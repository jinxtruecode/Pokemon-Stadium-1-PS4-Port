// Pokémon Stadium Recomp — Phase 6.B: minimal compute shader for Gate B2.
//
// "store 1 float": writes 1.0f into element 0 of a RWStructuredBuffer. It exists
// to make vkCreateComputePipelines compile and link a real SPIR-V module through
// RT64's RHI (createShader + createComputePipeline) on the console.
//
// There is no glslangValidator in the orbis-sdk-v1 bundle nor on the build host,
// so this is HLSL compiled with the DXC that RT64 already vendors:
//
//   DXC=lib/rt64/src/contrib/dxc
//   LD_LIBRARY_PATH=$DXC/lib/x64 $DXC/bin/x64/dxc-linux \
//       -spirv -T cs_6_0 -E CSMain -fspv-target-env=vulkan1.1 \
//       -Fo store_comp.spv shaders/store.comp.hlsl
//   /tmp/rt64-ps4-build/host-tools/file_to_c \
//       store_comp.spv StoreCSBlobSPIRV shaders/store_comp_spv.c shaders/store_comp_spv.h
//
// Entry point is CSMain (see main.cpp), binding u0 -> set 0, binding 0.

RWStructuredBuffer<float> gOut : register(u0);

[numthreads(1, 1, 1)]
void CSMain(uint3 tid : SV_DispatchThreadID)
{
    gOut[0] = 1.0f;
}
