#include "recomp.h"
#include "funcs.h"

RECOMP_FUNC void func_8FF00020__rom_FE5D6070(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF2
    ctx->r3 = S32(U32(RELOC_HI16(490, 0X1A88C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x5774
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(490, 0X1A88C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[490];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC6D00000u && jr_section_offset < 0x0001A8B0u) {
    jr_target_vram_8FF00034 = 0xC6D00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_BE3F00_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE5F0920, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE5F0920(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF2
    ctx->r3 = S32(U32(RELOC_HI16(491, 0X20E7C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0xE7C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(491, 0X20E7C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[491];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC6E00000u && jr_section_offset < 0x00020EA0u) {
    jr_target_vram_8FF00034 = 0xC6E00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_BF3680_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE6117C0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE6117C0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF2
    ctx->r3 = S32(U32(RELOC_HI16(492, 0X221E0)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x21E0
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(492, 0X221E0));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[492];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC6F00000u && jr_section_offset < 0x00022200u) {
    jr_target_vram_8FF00034 = 0xC6F00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_C09690_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE6339C0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE6339C0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF2
    ctx->r3 = S32(U32(RELOC_HI16(493, 0X20A0C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0xA0C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(493, 0X20A0C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[493];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC7000000u && jr_section_offset < 0x00020A30u) {
    jr_target_vram_8FF00034 = 0xC7000000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_C1A780_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE6543F0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE6543F0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF2
    ctx->r3 = S32(U32(RELOC_HI16(494, 0X1EF20)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x10E0
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(494, 0X1EF20));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[494];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC7100000u && jr_section_offset < 0x0001EF40u) {
    jr_target_vram_8FF00034 = 0xC7100000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_C29D00_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE673330, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE673330(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF2
    ctx->r3 = S32(U32(RELOC_HI16(495, 0X2329C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x329C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(495, 0X2329C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[495];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC7200000u && jr_section_offset < 0x000232C0u) {
    jr_target_vram_8FF00034 = 0xC7200000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_C41E50_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE6965F0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE6965F0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF3
    ctx->r3 = S32(U32(RELOC_HI16(496, 0X2EB50)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x14B0
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(496, 0X2EB50));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[496];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC7300000u && jr_section_offset < 0x0002EB70u) {
    jr_target_vram_8FF00034 = 0xC7300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_C60E10_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE6C5160, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE6C5160(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(497, 0X1242C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x242C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(497, 0X1242C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[497];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC7400000u && jr_section_offset < 0x00012450u) {
    jr_target_vram_8FF00034 = 0xC7400000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_C6B880_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE6D75B0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE6D75B0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF2
    ctx->r3 = S32(U32(RELOC_HI16(498, 0X18BF0)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x7410
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(498, 0X18BF0));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[498];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC7500000u && jr_section_offset < 0x00018C10u) {
    jr_target_vram_8FF00034 = 0xC7500000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_C7A2C0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE6F01C0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE6F01C0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(499, 0X132C8)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x32C8
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(499, 0X132C8));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[499];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC7600000u && jr_section_offset < 0x000132F0u) {
    jr_target_vram_8FF00034 = 0xC7600000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_C855C0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE7034B0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE7034B0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF2
    ctx->r3 = S32(U32(RELOC_HI16(500, 0X1FC44)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x3BC
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(500, 0X1FC44));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[500];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC7700000u && jr_section_offset < 0x0001FC60u) {
    jr_target_vram_8FF00034 = 0xC7700000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_C95260_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE723110, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE723110(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF2
    ctx->r3 = S32(U32(RELOC_HI16(501, 0X2354C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x354C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(501, 0X2354C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[501];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC7800000u && jr_section_offset < 0x00023570u) {
    jr_target_vram_8FF00034 = 0xC7800000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_CAA0A0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE746680, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE746680(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF3
    ctx->r3 = S32(U32(RELOC_HI16(502, 0X28950)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x76B0
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(502, 0X28950));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[502];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC7900000u && jr_section_offset < 0x00028970u) {
    jr_target_vram_8FF00034 = 0xC7900000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_CC3A10_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE76EFF0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE76EFF0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF2
    ctx->r3 = S32(U32(RELOC_HI16(503, 0X1A6CC)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x5934
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(503, 0X1A6CC));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[503];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC7A00000u && jr_section_offset < 0x0001A6F0u) {
    jr_target_vram_8FF00034 = 0xC7A00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_CCE8E0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE7896E0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE7896E0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(504, 0X12BC8)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x2BC8
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(504, 0X12BC8));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[504];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC7B00000u && jr_section_offset < 0x00012BF0u) {
    jr_target_vram_8FF00034 = 0xC7B00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_CD7F30_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE79C2D0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE79C2D0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(505, 0X10708)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x708
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(505, 0X10708));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[505];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC7C00000u && jr_section_offset < 0x00010730u) {
    jr_target_vram_8FF00034 = 0xC7C00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_CE0E40_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE7ACA00, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE7ACA00(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF2
    ctx->r3 = S32(U32(RELOC_HI16(506, 0X23568)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x3568
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(506, 0X23568));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[506];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC7D00000u && jr_section_offset < 0x00023590u) {
    jr_target_vram_8FF00034 = 0xC7D00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_CF76E0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE7CFF90, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE7CFF90(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(507, 0X15E18)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x5E18
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(507, 0X15E18));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[507];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC7E00000u && jr_section_offset < 0x00015E40u) {
    jr_target_vram_8FF00034 = 0xC7E00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_D01590_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE7E5DD0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE7E5DD0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(508, 0XCBC4)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x343C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(508, 0XCBC4));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[508];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC7F00000u && jr_section_offset < 0x0000CC30u) {
    jr_target_vram_8FF00034 = 0xC7F00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_D06F10_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE7F2A00, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE7F2A00(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(509, 0X1500C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x500C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(509, 0X1500C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[509];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC8000000u && jr_section_offset < 0x00015080u) {
    jr_target_vram_8FF00034 = 0xC8000000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_D10810_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE807A80, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE807A80(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF2
    ctx->r3 = S32(U32(RELOC_HI16(510, 0X25818)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x5818
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(510, 0X25818));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[510];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC8100000u && jr_section_offset < 0x00025840u) {
    jr_target_vram_8FF00034 = 0xC8100000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_D211D0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE82D2C0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE82D2C0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF2
    ctx->r3 = S32(U32(RELOC_HI16(511, 0X27E64)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x7E64
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(511, 0X27E64));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[511];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC8200000u && jr_section_offset < 0x00027E80u) {
    jr_target_vram_8FF00034 = 0xC8200000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_D39EB0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE855140, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE855140(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF2
    ctx->r3 = S32(U32(RELOC_HI16(512, 0X20088)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x88
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(512, 0X20088));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[512];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC8300000u && jr_section_offset < 0x000200B0u) {
    jr_target_vram_8FF00034 = 0xC8300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_D4A3F0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE8751F0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE8751F0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF2
    ctx->r3 = S32(U32(RELOC_HI16(513, 0X20E84)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0xE84
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(513, 0X20E84));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[513];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC8400000u && jr_section_offset < 0x00020EA0u) {
    jr_target_vram_8FF00034 = 0xC8400000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_D5EB50_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE896090, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE896090(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00024: bne         $a0, $zero, L_8FF00034
    if (ctx->r4 != 0) {
        // 0x8FF00028: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF00034;
    }
    // 0x8FF00028: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF0002C: lui         $v1, 0x8FF3
    ctx->r3 = S32(U32(RELOC_HI16(514, 0X291A8)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x6E58
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(514, 0X291A8));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[514];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC8500000u && jr_section_offset < 0x000291D0u) {
    jr_target_vram_8FF00034 = 0xC8500000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00034) {
    case 0x8FF00034u: goto L_8FF00034;
    default: break;
    }
    if (jr_target_vram_8FF00034 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00034);
        return;
    }
    return;
    }
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_D75A50_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE8BF260, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
