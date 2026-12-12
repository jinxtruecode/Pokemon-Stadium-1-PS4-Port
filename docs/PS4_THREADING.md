# PS4 threading

The runtime already uses C++ standard threads, mutexes, condition variables,
and the existing concurrent queues. The PS4 target keeps those contracts and
links the OpenOrbis `pthread` library; it does not add a parallel threading
abstraction. The timer, VI, graphics-task, and game threads continue to use
the runtime's existing `std::thread` and synchronization code.

Thread names use the `pthread_set_name_np()` declaration in the OpenOrbis
sysroot. The PS4 target enables `_GNU_SOURCE` for that SDK declaration. A
thread-name failure is logged. Native thread priority remains a no-op, as it
is on the existing Linux implementation; no PS4 priority behavior is claimed.
The Win32-only source is only added to the Windows target.

The host test creates and joins a thread, synchronizes through a condition
variable, and checks shared data. The PS4 runtime service ELF links the runtime
and pthread-backed service code. The existing OpenOrbis platform probe also
compiles and links `pthread_create`, `pthread_join`, and mutex use. No PS4
hardware scheduling or priority test has been performed.
