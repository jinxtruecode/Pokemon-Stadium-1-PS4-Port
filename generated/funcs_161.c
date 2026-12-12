#include "recomp.h"
#include "funcs.h"

RECOMP_FUNC void func_8FF00020__rom_FE263200(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(465, 0X1E374)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x1C8C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(465, 0X1E374));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[465];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC5400000u && jr_section_offset < 0x0001E390u) {
    jr_target_vram_8FF00034 = 0xC5400000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_9CDD50_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE281590, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE281590(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(466, 0X2A000)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x6000
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(466, 0X2A000));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[466];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC5500000u && jr_section_offset < 0x0002A020u) {
    jr_target_vram_8FF00034 = 0xC5500000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_9E93F0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE2AB5B0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE2AB5B0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(467, 0X24E1C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x4E1C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(467, 0X24E1C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[467];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC5600000u && jr_section_offset < 0x00024E40u) {
    jr_target_vram_8FF00034 = 0xC5600000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_9FEE50_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE2D03F0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE2D03F0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(468, 0XC7B8)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x3848
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(468, 0XC7B8));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[468];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC5700000u && jr_section_offset < 0x0000C7E0u) {
    jr_target_vram_8FF00034 = 0xC5700000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_A059B0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE2DCBD0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE2DCBD0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(469, 0XE8AC)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x1754
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(469, 0XE8AC));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[469];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC5800000u && jr_section_offset < 0x0000E8D0u) {
    jr_target_vram_8FF00034 = 0xC5800000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_A0ACE0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE2EB4A0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE2EB4A0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(470, 0X14F0C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x4F0C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(470, 0X14F0C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[470];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC5900000u && jr_section_offset < 0x00014F30u) {
    jr_target_vram_8FF00034 = 0xC5900000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_A17640_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE3003D0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE3003D0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(471, 0XD9DC)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x2624
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(471, 0XD9DC));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[471];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC5A00000u && jr_section_offset < 0x0000DA50u) {
    jr_target_vram_8FF00034 = 0xC5A00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_A202A0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE30DE20, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE30DE20(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(472, 0X92F8)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x6D08
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(472, 0X92F8));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[472];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC5B00000u && jr_section_offset < 0x00009320u) {
    jr_target_vram_8FF00034 = 0xC5B00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_A24100_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE317140, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE317140(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(473, 0X1C9E8)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x3618
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(473, 0X1C9E8));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[473];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC5C00000u && jr_section_offset < 0x0001CA10u) {
    jr_target_vram_8FF00034 = 0xC5C00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_A34630_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE333B50, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE333B50(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(474, 0X2ECB0)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x1350
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(474, 0X2ECB0));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[474];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC5D00000u && jr_section_offset < 0x0002ECD0u) {
    jr_target_vram_8FF00034 = 0xC5D00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_A543F0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE362820, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE362820(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(475, 0X37ED0)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x7ED0
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(475, 0X37ED0));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[475];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC5E00000u && jr_section_offset < 0x00037EF0u) {
    jr_target_vram_8FF00034 = 0xC5E00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_A7B4B0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE39A710, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE39A710(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(476, 0X36B50)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x6B50
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(476, 0X36B50));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[476];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC5F00000u && jr_section_offset < 0x00036B70u) {
    jr_target_vram_8FF00034 = 0xC5F00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_AA1A00_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE3D1280, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE3D1280(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(477, 0X26BDC)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x6BDC
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(477, 0X26BDC));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[477];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC6000000u && jr_section_offset < 0x00026C00u) {
    jr_target_vram_8FF00034 = 0xC6000000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_ABC950_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE3F7E80, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE3F7E80(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(478, 0X1AFCC)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x5034
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(478, 0X1AFCC));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[478];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC6100000u && jr_section_offset < 0x0001AFF0u) {
    jr_target_vram_8FF00034 = 0xC6100000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_ACBDA0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE412E70, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE412E70(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(479, 0X2AD08)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x52F8
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(479, 0X2AD08));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[479];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC6200000u && jr_section_offset < 0x0002AD30u) {
    jr_target_vram_8FF00034 = 0xC6200000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_AEAB40_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE43DBA0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE43DBA0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(480, 0X33414)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x3414
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(480, 0X33414));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[480];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC6300000u && jr_section_offset < 0x00033430u) {
    jr_target_vram_8FF00034 = 0xC6300000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_B0F250_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE470FD0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE470FD0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(481, 0X1FDF4)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x20C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(481, 0X1FDF4));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[481];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC6400000u && jr_section_offset < 0x0001FE10u) {
    jr_target_vram_8FF00034 = 0xC6400000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_B20970_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE490DE0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE490DE0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(482, 0X19AD0)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x6530
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(482, 0X19AD0));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[482];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC6500000u && jr_section_offset < 0x00019AF0u) {
    jr_target_vram_8FF00034 = 0xC6500000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_B2EB30_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE4AA8D0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE4AA8D0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(483, 0X36B0C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x6B0C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(483, 0X36B0C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[483];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC6600000u && jr_section_offset < 0x00036B30u) {
    jr_target_vram_8FF00034 = 0xC6600000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_B481B0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE4E1400, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE4E1400(uint8_t* rdram, recomp_context* ctx) {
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
    // 0x8FF0002C: lui         $v1, 0x8FF4
    ctx->r3 = S32(U32(RELOC_HI16(484, 0X39B48)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x64B8
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(484, 0X39B48));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[484];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC6700000u && jr_section_offset < 0x00039B70u) {
    jr_target_vram_8FF00034 = 0xC6700000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_B6D510_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE51AF70, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE51AF70(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(485, 0X1B57C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x4A84
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(485, 0X1B57C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[485];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC6800000u && jr_section_offset < 0x0001B5A0u) {
    jr_target_vram_8FF00034 = 0xC6800000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_B7D5F0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE536510, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE536510(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(486, 0X32EB0)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x2EB0
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(486, 0X32EB0));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[486];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC6900000u && jr_section_offset < 0x00032ED0u) {
    jr_target_vram_8FF00034 = 0xC6900000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_BA1AA0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE5693E0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE5693E0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(487, 0X1D55C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x2AA4
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(487, 0X1D55C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[487];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC6A00000u && jr_section_offset < 0x0001D580u) {
    jr_target_vram_8FF00034 = 0xC6A00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_BAF690_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE586960, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE586960(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(488, 0X1E420)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x1BE0
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(488, 0X1E420));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[488];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC6B00000u && jr_section_offset < 0x0001E440u) {
    jr_target_vram_8FF00034 = 0xC6B00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_BBF0C0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE5A4DA0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE5A4DA0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(489, 0X312AC)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x12AC
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(489, 0X312AC));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[489];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC6C00000u && jr_section_offset < 0x000312D0u) {
    jr_target_vram_8FF00034 = 0xC6C00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_BD6970_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE5D6070, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
