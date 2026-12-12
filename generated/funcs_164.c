#include "recomp.h"
#include "funcs.h"

RECOMP_FUNC void func_8FF00020__rom_FEC1A830(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(540, 0X19D28)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x62D8
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(540, 0X19D28));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[540];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC9F00000u && jr_section_offset < 0x0001A5E0u) {
    jr_target_vram_8FF00034 = 0xC9F00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_F6C8A0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FEC34E10, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FEC34E10(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(541, 0X2CE70)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x3190
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(541, 0X2CE70));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[541];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCA000000u && jr_section_offset < 0x0002CE90u) {
    jr_target_vram_8FF00034 = 0xCA000000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_F87960_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FEC61CA0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FEC61CA0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(542, 0X25AFC)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x5AFC
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(542, 0X25AFC));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[542];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCA100000u && jr_section_offset < 0x00025B20u) {
    jr_target_vram_8FF00034 = 0xCA100000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_F9CB80_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FEC877C0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FEC877C0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(543, 0X38414)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x7BEC
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(543, 0X38414));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[543];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCA200000u && jr_section_offset < 0x00038430u) {
    jr_target_vram_8FF00034 = 0xCA200000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_FBF170_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FECBFBF0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FECBFBF0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(544, 0X141EC)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x41EC
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(544, 0X141EC));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[544];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCA300000u && jr_section_offset < 0x00014210u) {
    jr_target_vram_8FF00034 = 0xCA300000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_FC8CA0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FECD3E00, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FECD3E00(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(545, 0X1496C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x496C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(545, 0X1496C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[545];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCA400000u && jr_section_offset < 0x00014990u) {
    jr_target_vram_8FF00034 = 0xCA400000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_FD5970_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FECE8790, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FECE8790(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(546, 0X276E4)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x76E4
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(546, 0X276E4));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[546];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCA500000u && jr_section_offset < 0x00027700u) {
    jr_target_vram_8FF00034 = 0xCA500000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_FEBD70_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FED0FE90, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FED0FE90(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(547, 0X2401C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x401C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(547, 0X2401C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[547];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCA600000u && jr_section_offset < 0x00024040u) {
    jr_target_vram_8FF00034 = 0xCA600000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_1002CD0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FED33ED0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FED33ED0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(548, 0X12374)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x2374
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(548, 0X12374));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[548];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCA700000u && jr_section_offset < 0x00012390u) {
    jr_target_vram_8FF00034 = 0xCA700000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_1009D90_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FED46260, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FED46260(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(549, 0X1486C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x486C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(549, 0X1486C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[549];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCA800000u && jr_section_offset < 0x00014890u) {
    jr_target_vram_8FF00034 = 0xCA800000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_1012520_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FED5AAF0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FED5AAF0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(550, 0X10540)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x540
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(550, 0X10540));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[550];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCA900000u && jr_section_offset < 0x00011690u) {
    jr_target_vram_8FF00034 = 0xCA900000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_1019340_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FED6C180, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FED6C180(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(551, 0X20730)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x730
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(551, 0X20730));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[551];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCAA00000u && jr_section_offset < 0x00020750u) {
    jr_target_vram_8FF00034 = 0xCAA00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_102A190_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FED8C8D0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FED8C8D0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(552, 0X1A0D8)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x5F28
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(552, 0X1A0D8));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[552];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCAB00000u && jr_section_offset < 0x0001A100u) {
    jr_target_vram_8FF00034 = 0xCAB00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_10362F0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FEDA69D0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FEDA69D0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(553, 0X16FB0)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x6FB0
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(553, 0X16FB0));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[553];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCAC00000u && jr_section_offset < 0x00016FD0u) {
    jr_target_vram_8FF00034 = 0xCAC00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_1045300_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FEDBD9A0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FEDBD9A0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(554, 0X20754)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x754
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(554, 0X20754));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[554];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCAD00000u && jr_section_offset < 0x00020770u) {
    jr_target_vram_8FF00034 = 0xCAD00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_1057250_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FEDDE110, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FEDDE110(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(555, 0X35424)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x5424
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(555, 0X35424));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[555];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCAE00000u && jr_section_offset < 0x00035440u) {
    jr_target_vram_8FF00034 = 0xCAE00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_1076B60_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FEE13550, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FEE13550(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(556, 0X1442C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x442C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(556, 0X1442C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[556];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCAF00000u && jr_section_offset < 0x00014450u) {
    jr_target_vram_8FF00034 = 0xCAF00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_1082D60_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FEE279A0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FEE279A0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(557, 0X1B36C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x4C94
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(557, 0X1B36C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[557];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCB000000u && jr_section_offset < 0x0001B390u) {
    jr_target_vram_8FF00034 = 0xCB000000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_1093430_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FEE42D30, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FEE42D30(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(558, 0XB170)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x4E90
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(558, 0XB170));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[558];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCB100000u && jr_section_offset < 0x0000B1E0u) {
    jr_target_vram_8FF00034 = 0xCB100000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_1099090_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FEE4DF10, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FEE4DF10(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(559, 0X19224)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x6DDC
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(559, 0X19224));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[559];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCB200000u && jr_section_offset < 0x00019240u) {
    jr_target_vram_8FF00034 = 0xCB200000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_10A2530_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FEE67150, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FEE67150(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(560, 0X1F7C0)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x840
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(560, 0X1F7C0));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[560];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCB300000u && jr_section_offset < 0x0001F7E0u) {
    jr_target_vram_8FF00034 = 0xCB300000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_10AF650_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FEE86930, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FEE86930(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(561, 0X32304)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x2304
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(561, 0X32304));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[561];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCB400000u && jr_section_offset < 0x00032320u) {
    jr_target_vram_8FF00034 = 0xCB400000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_10D6D30_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FEEB8C50, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FEEB8C50(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(562, 0X2341C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x341C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(562, 0X2341C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[562];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCB500000u && jr_section_offset < 0x00023440u) {
    jr_target_vram_8FF00034 = 0xCB500000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_10E75D0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FEEDC090, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FEEDC090(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(563, 0X1E97C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x1684
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(563, 0X1E97C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[563];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCB600000u && jr_section_offset < 0x0001E9A0u) {
    jr_target_vram_8FF00034 = 0xCB600000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_10F6630_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FEEFAA30, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FEEFAA30(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(564, 0X1F9CC)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x634
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(564, 0X1F9CC));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[564];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xCB700000u && jr_section_offset < 0x0001F9F0u) {
    jr_target_vram_8FF00034 = 0xCB700000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_110A870_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FEF1A420, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
