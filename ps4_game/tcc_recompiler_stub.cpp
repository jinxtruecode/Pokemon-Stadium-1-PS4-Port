// PS4 (Orbis) stub implementation of N64Recomp's libtcc backend.
// See tcc_stub/recompiler/tcc_recompiler.h for why this exists.

#include "recompiler/tcc_recompiler.h"

namespace N64Recomp {

TccRecompOutput::~TccRecompOutput() = default;

TccRecompOutput& TccRecompOutput::operator=(TccRecompOutput&& rhs) noexcept {
    if (this != &rhs) {
        func = rhs.func;
        error = std::move(rhs.error);
        source = std::move(rhs.source);
        code_size = rhs.code_size;
        rhs.func = nullptr;
        rhs.code_size = 0;
    }
    return *this;
}

bool tcc_backend_available(const TccToolchain&) {
    return false;
}

bool emit_function_c_source(const Context&, size_t, const std::vector<int32_t>&,
                            std::string&, std::string&) {
    return false;
}

TccRecompOutput recompile_function_tcc(const Context&, size_t,
                                       const std::vector<TccSymbol>&,
                                       const std::vector<int32_t>&,
                                       const TccToolchain&) {
    TccRecompOutput out;
    out.error = "libtcc backend is not available on this build (PS4)";
    return out;
}

} // namespace N64Recomp
