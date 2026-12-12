#ifndef __TCC_RECOMPILER_STUB_H__
#define __TCC_RECOMPILER_STUB_H__

// PS4 (Orbis) stand-in for N64Recomp's in-process libtcc recompilation backend.
//
// librecomp/src/overlays.cpp includes "recompiler/tcc_recompiler.h" to offer a
// runtime-JIT tier that compiles a discovered function with a bundled libtcc
// (a Windows DLL). That backend ships in the N64Recomp tool checkout, not in the
// runtime submodule, and it cannot run on the console (no libtcc, no dlopen of a
// PE). This header exposes the same API surface so the runtime compiles
// unchanged, and the implementation reports the backend as unavailable: callers
// fall back to the interpreter floor, which is the honest behaviour on PS4.
//
// Keep this in sync with n64recomp/include/recompiler/tcc_recompiler.h.

#include <string>
#include <vector>

#include "recompiler/context.h"
#include "recomp.h"

namespace N64Recomp {
    struct TccSymbol {
        std::string name;
        const void* addr;
    };

    struct TccToolchain {
        std::string toolchain_dir;
    };

    class TccRecompOutput {
    public:
        TccRecompOutput() = default;
        ~TccRecompOutput();
        TccRecompOutput(const TccRecompOutput&) = delete;
        TccRecompOutput& operator=(const TccRecompOutput&) = delete;
        TccRecompOutput(TccRecompOutput&& rhs) noexcept { *this = std::move(rhs); }
        TccRecompOutput& operator=(TccRecompOutput&& rhs) noexcept;

        bool good() const { return func != nullptr; }

        recomp_func_t* func = nullptr;
        std::string error;
        std::string source;
        size_t code_size = 0;
    };

    bool tcc_backend_available(const TccToolchain& toolchain);

    bool emit_function_c_source(const Context& context, size_t function_index,
                                const std::vector<int32_t>& section_addresses,
                                std::string& source_out, std::string& func_name_out);

    TccRecompOutput recompile_function_tcc(const Context& context, size_t function_index,
                                           const std::vector<TccSymbol>& symbols,
                                           const std::vector<int32_t>& section_addresses,
                                           const TccToolchain& toolchain);
}

#endif
