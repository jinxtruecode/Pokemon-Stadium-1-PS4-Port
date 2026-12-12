// Shims de link do ps4_game (Orbis):
//
// 1. __libcpp_atomic_wait(void const volatile*, long):
//    A libc++.a do bundle foi precompilada com __cxx_contention_t = int, mas
//    os headers c++/v1 do mesmo bundle declaram a variante com long (deriva
//    de versao interna). O SEGUNDO parametro e o VALOR DE CONTENCAO esperado
//    (o valor que o objeto precisa ter para bloquear), NAO a order de memoria;
//    a order esta embutida na implementacao. Encaminhamos para a variante int
//    da propria lib; os valores de contencao em uso (0/1/2) cabem em int, mas
//    um valor acima de INT_MAX seria truncado (o wait acordaria de imediato).
//
// 2. __cxa_thread_atexit_impl: esperado pela libc++abi; resolvido pelo stub
//    oficial do bundle (orbis_thread_atexit_stub.c, ja linkado pelo CMake).
//
// 3. psr_post_mortem_dump: diagnostico desktop (post_mortem.cpp nao compila
//    para PS4); no-op aqui. Os chamadores sao os caminhos de erro do
//    ultramodern/overlays, que continuam funcionando sem o dump.

extern "C" void psr_post_mortem_dump(const char* reason, void* fault_info) {
    (void)reason;
    (void)fault_info;
    // no-op: sem coredump de post-mortem no PS4 (o klog + gate_log cobrem o diagnostico)
}

// Encaminhamento para a variante int presente em libc++.a (via asm label para
// cravar o mangled exato).
extern "C" void __libcxx_atomic_wait_int(void const volatile*, int)
    __asm__("_ZNSt3__120__libcpp_atomic_waitEPVKvi");

namespace std {
inline namespace __1 {
void __libcpp_atomic_wait(void const volatile* obj, long order) {
    __libcxx_atomic_wait_int(obj, static_cast<int>(order));
}
} // namespace __1
} // namespace std
