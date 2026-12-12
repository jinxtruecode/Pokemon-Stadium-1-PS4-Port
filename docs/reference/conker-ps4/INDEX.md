# Conker-PS4 — base de referência (mesma pilha: N64Recomp + N64ModernRuntime + RT64 + RADV)

Fonte: https://github.com/iHaiDeeZ/Conker-PS4 (MIT/GPL, créditos em CREDITS.md lá).
Port da MESMA pilha do nosso projeto, JOGÁVEL no PS4 (30 fps estável, GoldHEN).
Todo o conhecimento aqui foi verificado em hardware real pelo autor do Conker.

## Mapa dos arquivos

| Arquivo | O que resolve | Status para nós |
|---|---|---|
| `port/ps4_runtime.cpp` | **HEAP**: o malloc do OpenOrbis tenta mapear 2,5 GiB de flexible memory e FALHA em retail → dlmalloc em pool dedicado + arenas por thread + overflow em direct memory | Vigiar (nosso heap funciona até agora) |
| `port/ps4_runtime.cpp` | **pthread_create wrap**: thread PS4 herda afinidade do criador → trampolino seta 0x7F + stack ≥ 2 MiB | ✅ Já adotado (fae897a) |
| `port/ps4_runtime.cpp` | **pthread_once wrap**: kernel FreeBSD trata pthread_once_t como 16 bytes, headers/libc usam 4 → overflow → CAS de 4 bytes | ✅ Adotado (fae897a); nosso README relata 1 byte medido — QA avaliou como seguro nos 2 cenários |
| `port/ps4_runtime.cpp` | **clock_gettime wrap**: CLOCK_MONOTONIC via TSC (syscall do kernel custa 6-9% de thread no desktop) | Pendente (perf) |
| `port/ps4_fileat.cpp` | ***at shims**: fstatat/unlinkat/fchmodat/utimensat na libc OpenOrbis são STUBS ENOSYS — e o std::filesystem/Boost.Filesystem passam por eles → "Vita3K died at its first create_directories" | 🔴 **PROVÁVEL RAIZ do nosso EINVAL em create_directories("saves") e do `mods loaded (mod_ram_used=0)`** |
| `port/ps4_crashlog.cpp` | **Crash handler próprio**: terminate handler que registra TIPO + what() da exceção; _exit(128+sig) em vez de re-raise (coredump do sistema em FW 13.52 TRAVA o console e é cifrado); readable() via pipe (scan de pilha sem fault); boot-trace com timestamps e rotação .prev | 🔴 **Adotar**: mata o "abort silencioso" e o risco do re-raise |
| `port/ps4_crashlog.cpp` | **__wrap_open**: o kernel PS4 RECUSA caminhos relativos (EINVAL) → resolve contra o cwd | Confirma nosso EINVAL; shim resolve |
| `ps4/ps4_platform.cpp` | **Prioridades de thread**: kernel agenda 256..767, threads nascem em 700; VI=620, timer=640, jogo=660, background=767 (núcleos 4-6) | ✅ Adotado (7ca96af) |
| `ps4/ps4_platform.cpp` | **RDRAM**: reservar 4 GiB virtual com hints (0x2000000000...) + commit 2 MiB por vez em direct memory, zerado | Diferença de design documentada (nós alocamos 1 GiB direto de uma vez) |
| `patches/n64modernruntime-ps4.patch` | O que o Conker mudou no MESMO runtime que usamos: RDRAM via ps4_vm_reserve/commit, WindowHandle PS4, perf marks, backtrace via _Unwind (para save states) | O scheduler NÃO foi mexido — prova que funciona no PS4 quando a plataforma se comporta |
| `patches/rt64-ps4.patch` + `patches/plume-ps4.patch` | RT64 no RADV/PS4: WSI headless + VideoOut; **semáforos do WSI derrubam o device → todas as filas na única graphics queue**; pipeline cache persistente | 🔴 Para a fase de renderização (próximo degrau depois do scheduler) |
| `toolchain/ps4-love-style.cmake` | Os --wrap de link (malloc family, pthread_once, mmap, clock_gettime, pthread_create, *at funcs) + **link.x patcheado**: .init_array.NNN e .data.<nome> viravam órfãos zerados no console (PacBrew) | Nosso bundle coleta as seções corretamente (verificado por readelf) |
| `toolchain/runtime/ps4_malloc.c` + `port/ps4_crt1.S` | Substituição do malloc do sistema (módulos Sony também) + heap do sistema 12,7 MiB default | Vigiar: RADV pode esgotar o heap do sistema |

## Fatos de hardware que já validamos contra o nosso trace

1. `creator_affinity=0x3F` (6 núcleos) + `setaffinity(0x7F) EINVAL` → SFO ATTRIBUTE precisa do bit 0x10000 (Conker usa 0x20814016 com gde; nós só adicionamos o bit).
2. `__cxa_guard_acquire` aborta em static-local dinâmico disputado entre threads (libc++abi do nosso bundle + kernel FreeBSD) → zero statics dinâmicos no caminho de trace/thread.
3. stdio (fprintf/fputs) silenciosamente não entrega quando redirecionado — os logs do Conker usam write() cru (boot-trace com writeAll). Nosso trace: open+write+close por linha.
4. klog compartilhado morre; coredump cifrado; /data/<Titulo>/ é o canal de dados do app (saves, settings, logs).

## Como usar nos próximos lotes

- Qualquer bug novo de filesystem/EINVAL → ver `port/ps4_fileat.cpp` primeiro.
- Qualquer abort silencioso → `port/ps4_crashlog.cpp` (terminate handler registra a exceção).
- Qualquer problema de renderização RT64 → `ps4/ps4_wsi.cpp` + `patches/rt64-ps4.patch` + `patches/plume-ps4.patch`.
- Congelamento após ~85 s → história do heap spin-lock no `docs/DEVELOPMENT.md` (dlmalloc spin vs mutex).
