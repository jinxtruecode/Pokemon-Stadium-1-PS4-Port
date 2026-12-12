// ==============================================================================
// ps4_thread_wrap.cpp — wrappers de pthread_create/pthread_once do ps4_game
// ==============================================================================
//
// Por que existem (padroes provados no Conker-PS4, mesma pilha N64Recomp+RT64+RADV):
//
// 1. AFINIDADE HERDADA. Uma thread PS4 herda a afinidade de CPU do criador. Uma
//    thread criada por uma thread que estava num nucleo ocupado nasce presa a
//    esse nucleo e pode passar fome — que e exatamente o "No runnable threads
//    remain!" (todas as threads convidadas estacionadas) deste port. O Conker
//    resolve no trampolino da thread nova: scePthreadSetaffinity(self, 0x7F),
//    os 7 nucleos que o app recebe.
//
// 2. STACK MINIMO. O default desta plataforma e 65536 B (medido no console pela
//    orbis-compat: attr novo reporta 65536, a thread principal 2097152). Aqui o
//    piso de 2 MiB e aplicado numa COPIA da attr do chamador (a attr dele pode
//    ser reutilizada para outras threads) e so quando ele nao pediu mais.
//    ⚠ O orbis-compat JA interpoe pthread_create com o mesmo piso (ele eleva
//    para o stack da thread principal, medido, e respeita ORBIS_THREAD_STACK=0).
//    Este wrap NAO o substitui: o --wrap redireciona a referencia e
//    __real_pthread_create cai no interposer do orbis-compat. A dupla funcao
//    aqui e (a) garantir o piso mesmo com ORBIS_THREAD_STACK=0, e (b) a
//    afinidade, que o orbis-compat NAO faz.
//
// 3. pthread_once. O kernel trata o flag como struct de 16 bytes (FreeBSD),
//    enquanto os headers/libc do OpenOrbis usam int de 4 bytes. O wrapper troca
//    a chamada por um CAS de 4 bytes (0=nao rodou, 1=rodando, 2=feito) com
//    espera por sched_yield, i.e. os mesmos tres estados que a implementacao
//    FreeBSD-derived do kernel usa.
//    ⚠ MEDICAO CONTRARIA DESTE PROPRIO BUNDLE (orbis-compat/README.md §2.1):
//    no hardware o pthread_once da Sony tocou UM byte, e o interposer que esse
//    repositorio planejava foi RETIRADO por desnecessario. O wrapper fica
//    porque e pedido e porque e auto-consistente (todas as referencias do link
//    passam por ele), mas nao ha medicao nossa que o justifique — ver relatorio.
//
// ⚠ Este arquivo e do EXECUTAVEL PS4 (linkado so em ps4_game), nunca do
// desktop: o --wrap e do link do jogo.
// ⚠ Nenhum static local com inicializacao dinamica: um guard (__cxa_guard_*)
// nesta libc++abi aborta quando adquirido pela primeira vez numa pthread nova
// (ver ultramodern/ps4_trace.hpp). Todos os estados abaixo sao constant-init.
// ==============================================================================

#include <pthread.h>
#include <sched.h>
#include <stdint.h>
#include <stdlib.h>

#include "ultramodern/ps4_trace.hpp"

// ------------------------------------------------------------------ simbolos do SDK
// Os tres existem no import library que este link usa
// (orbis-sdk-v1/sdk/lib/libkernel.so — conferido com llvm-nm-18):
//   scePthreadGetaffinity  0xef9a, scePthreadSetaffinity 0xf1f2, scePthreadSetprio 0xf238.
// Nenhum NID e inventado.
//
// Declarados via alias asm, nao com um prototipo paralelo, por um motivo
// concreto: o <orbis/libkernel.h> do bundle chega a este TU indiretamente (o
// <atomic> do ps4_trace.hpp -> c++/v1/__threading_support o inclui) e la o setter
// e declarado como `void scePthreadSetaffinity();` — em C++ isso significa
// `(void)`, o que impede chama-lo com argumentos. O alias abaixo da um nome C++
// proprio para o MESMO simbolo do linker, sem redeclarar o do header (mesma
// tecnica de ps4_shims.cpp para __libcpp_atomic_wait).
// O getter NAO precisa disso: o header traz o prototipo real
// `void scePthreadGetaffinity(OrbisPthread, uint64_t*)`, e e o que confirma o
// tipo da mascara (uint64_t), nao uma suposicao.
// O retorno int do setter e o da API real; o header do bundle o declara void
// porque nao recuperou a assinatura ("// Empty Comment" acima da linha).
extern "C" int psr_scePthreadSetaffinity(pthread_t thread, uint64_t cpuset)
    __asm__("scePthreadSetaffinity");

// Com --wrap=pthread_create a referencia __real_* volta para o pthread_create
// verdadeiro (o do orbis-compat, force-loaded no link).
extern "C" int __real_pthread_create(pthread_t* thread, const pthread_attr_t* attr,
                                     void* (*start)(void*), void* arg);

namespace {

// Os 7 nucleos que o app recebe (Conker: 0x7F). BACKGROUND no Conker usa 0x70
// (nucleos 4-6), mas este enum de prioridade nao tem Background - ver relatorio.
constexpr uint64_t kAllCores = 0x7F;

// O tamanho da thread principal nesta plataforma, medido no console (orbis-compat).
constexpr size_t kStackFloor = 2u * 1024u * 1024u;

// Estados do pthread_once (mesma codificacao da implementacao FreeBSD-derived).
constexpr int kOnceNever = 0;
constexpr int kOnceRunning = 1;
constexpr int kOnceDone = 2;

struct ThreadStart {
    void* (*start)(void*);
    void* arg;
};

// constant-init: sem guard, sem __cxa_guard_acquire.
int g_first_create_traced = 0;
int g_affinity_enabled = -1;  // -1 = ainda nao lido, 0 = desligado, 1 = ligado

bool affinity_enabled() {
    int v = __atomic_load_n(&g_affinity_enabled, __ATOMIC_RELAXED);
    if (v < 0) {
        // Escotilha de saida para hardware: PSR_THREAD_PIN=0 desliga so a afinidade.
        const char* e = getenv("PSR_THREAD_PIN");
        v = (e != nullptr && e[0] == '0' && e[1] == '\0') ? 0 : 1;
        __atomic_store_n(&g_affinity_enabled, v, __ATOMIC_RELAXED);
    }
    return v != 0;
}

void trace_first_create(const pthread_attr_t* attr) {
    if (__atomic_exchange_n(&g_first_create_traced, 1, __ATOMIC_RELAXED) != 0) {
        return;
    }

    uint64_t creator_mask = 0;
    scePthreadGetaffinity(pthread_self(), &creator_mask);

    // O default da plataforma (65536 medido) e o que o chamador pediu, para o log
    // mostrar de onde o piso de 2 MiB partiu.
    size_t platform_default = 0;
    pthread_attr_t probe;
    if (pthread_attr_init(&probe) == 0) {
        (void)pthread_attr_getstacksize(&probe, &platform_default);
        pthread_attr_destroy(&probe);
    }

    size_t asked = 0;
    if (attr != nullptr) {
        (void)pthread_attr_getstacksize(attr, &asked);
    }

    psr_trace("[thrw] first create: creator_affinity=0x%llX default_stack=%llu "
              "asked_stack=%llu floor=%llu pin=%d",
              (unsigned long long)creator_mask,
              (unsigned long long)platform_default,
              (unsigned long long)asked,
              (unsigned long long)kStackFloor,
              affinity_enabled() ? 1 : 0);
}

void* thread_entry(void* p) {
    ThreadStart* ts = static_cast<ThreadStart*>(p);
    void* (*start)(void*) = ts->start;
    void* arg = ts->arg;
    free(ts);

    // A correcao do Conker: a thread nova nao fica presa ao nucleo do criador.
    //
    // Boot test #7 (hardware): 0x7F came back 0x80020001 (EINVAL) on EVERY thread
    // because the pkg's param.sfo had ATTRIBUTE=0, so the process only had 6 cores
    // (creator_affinity=0x3F in the trace) and bit 0x40 does not exist for it.
    // Widening to 0x7F is now paired with the SFO fix, but the fallback below is
    // what keeps a future SFO regression from pinning every thread to one core:
    // on failure, read the mask the thread actually has and re-apply THAT (a
    // guaranteed no-op when inheritance is all we can get), logging the real mask
    // so the trace states what the process was granted.
    if (affinity_enabled()) {
        const int rc = psr_scePthreadSetaffinity(pthread_self(), kAllCores);
        if (rc != 0) {
            uint64_t real_mask = 0;
            scePthreadGetaffinity(pthread_self(), &real_mask);
            // QA C2: re-applying an EMPTY mask is worse than doing nothing (the
            // kernel rejects it and the thread keeps whatever it had, but a
            // reviewer reading the trace would believe a mask was applied). The
            // SDK declares the getter as `void`, so a failure is only visible as
            // "no bits came back" — that is exactly the case handled here.
            if (real_mask == 0) {
                psr_trace("[thrw] setaffinity(0x7F) failed: 0x%X; Getaffinity returned no mask "
                          "(0) - NOT reapplying", (unsigned)rc);
            }
            else {
                const int rc_apply = psr_scePthreadSetaffinity(pthread_self(), real_mask);
                psr_trace("[thrw] setaffinity(0x7F) failed: 0x%X; real_mask=0x%llX reapply rc=0x%X",
                          (unsigned)rc, (unsigned long long)real_mask, (unsigned)rc_apply);
            }
        }
    }

    return start(arg);
}

}  // namespace

// ------------------------------------------------------------------ pthread_create
extern "C" int __wrap_pthread_create(pthread_t* thread, const pthread_attr_t* attr,
                                     void* (*start)(void*), void* arg);

extern "C" int __wrap_pthread_create(pthread_t* thread, const pthread_attr_t* attr,
                                     void* (*start)(void*), void* arg) {
    trace_first_create(attr);

    // Dois ponteiros nao cabem num so: payload no heap, liberado pela propria
    // thread no primeiro statement (ou aqui, se ela nunca nascer). Sem malloc,
    // cai no start do chamador sem o trampolino — o wrap degrada, nao falha.
    ThreadStart* ts = static_cast<ThreadStart*>(malloc(sizeof(ThreadStart)));
    void* (*entry)(void*) = start;
    void* entry_arg = arg;
    if (ts != nullptr) {
        ts->start = start;
        ts->arg = arg;
        entry = &thread_entry;
        entry_arg = ts;
    }

    // Piso de 2 MiB numa COPIA: a attr do chamador e const e pode ser reusada.
    pthread_attr_t raised;
    const pthread_attr_t* use = attr;
    bool local_valid = false;   // raised foi inicializada e precisa de destroy

    bool need_floor = (attr == nullptr);
    size_t want = 0;
    if (attr != nullptr) {
        if (pthread_attr_getstacksize(attr, &want) != 0 || want < kStackFloor) {
            need_floor = true;
        }
    }

    if (need_floor && pthread_attr_init(&raised) == 0) {
        // O pool de attrs deste console e o que esgota primeiro (orbis-compat), so
        // que qualquer saida abaixo TEM de destruir esta copia.
        local_valid = true;
        if (attr != nullptr) {
            // Carrega o que o chamador ESCOLHEU; o resto fica no default da
            // plataforma, que e o mesmo de uma attr nula.
            int detach = 0;
            size_t guard = 0;
            if (pthread_attr_getdetachstate(attr, &detach) == 0) {
                (void)pthread_attr_setdetachstate(&raised, detach);
            }
            if (pthread_attr_getguardsize(attr, &guard) == 0) {
                (void)pthread_attr_setguardsize(&raised, guard);
            }
        }
        if (pthread_attr_setstacksize(&raised, kStackFloor) == 0) {
            use = &raised;
        }
    }

    const int rc = __real_pthread_create(thread, use, entry, entry_arg);

    if (local_valid) {
        // O kernel copia a attr dentro do create; destruir depois dele e seguro.
        // E independente do piso ter colado: uma copia que nao pode receber o
        // piso tambem precisa ser devolvida ao pool (e o pool de attrs deste
        // console e o que esgota primeiro — orbis-compat).
        pthread_attr_destroy(&raised);
    }
    if (rc != 0 && ts != nullptr) {
        // A thread nao nasceu, entao ninguem vai liberar o payload.
        free(ts);
    }
    return rc;
}

// ------------------------------------------------------------------ pthread_once
extern "C" int __wrap_pthread_once(pthread_once_t* once, void (*init)(void));

// O flag do OpenOrbis e int (4 bytes) e o kernel escreve 16. O CAS de 4 bytes
// elimina o overrun sem depender da implementacao da libc.
static_assert(sizeof(pthread_once_t) == 4,
              "pthread_once_t deixou de ser o int de 4 bytes do OpenOrbis");

extern "C" int __wrap_pthread_once(pthread_once_t* once, void (*init)(void)) {
    int* flag = reinterpret_cast<int*>(once);

    if (__atomic_load_n(flag, __ATOMIC_ACQUIRE) == kOnceDone) {
        return 0;
    }

    int expected = kOnceNever;
    if (__atomic_compare_exchange_n(flag, &expected, kOnceRunning, false,
                                    __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
        // O done e gravado na saida do escopo, inclusive se init() lancar: sem
        // isso, uma excecao deixaria o flag em "rodando" e todo mundo esperaria
        // para sempre.
        struct MarkDone {
            int* f;
            ~MarkDone() { __atomic_store_n(f, kOnceDone, __ATOMIC_RELEASE); }
        } mark_done{flag};

        if (init != nullptr) {
            init();
        }
        return 0;
    }

    while (__atomic_load_n(flag, __ATOMIC_ACQUIRE) != kOnceDone) {
        sched_yield();
    }
    return 0;
}
