#include "recomp.h"
#include "funcs.h"

RECOMP_FUNC void func_8FF00020__rom_FF678670(uint8_t* rdram, recomp_context* ctx) {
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
    // 0x8FF0002C: lui         $v1, 0x8FF0
    ctx->r3 = S32(U32(RELOC_HI16(640, 0X1C7C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x1C7C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(640, 0X1C7C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[640];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD0300000u && jr_section_offset < 0x00001CA0u) {
    jr_target_vram_8FF00034 = 0xD0300000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_152FC30_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF67A310, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF67A310(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(641, 0XF9B0)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x650
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(641, 0XF9B0));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[641];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD0400000u && jr_section_offset < 0x00032E60u) {
    jr_target_vram_8FF00034 = 0xD0400000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_155B3D0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF6AD170, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF6AD170(uint8_t* rdram, recomp_context* ctx) {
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
    // 0x8FF0002C: lui         $v1, 0x8FF0
    ctx->r3 = S32(U32(RELOC_HI16(642, 0X3E48)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x3E48
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(642, 0X3E48));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[642];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD0500000u && jr_section_offset < 0x00003E70u) {
    jr_target_vram_8FF00034 = 0xD0500000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_155D350_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF6B0FE0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF6B0FE0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(643, 0X1A758)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x58A8
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(643, 0X1A758));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[643];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD0600000u && jr_section_offset < 0x0001A780u) {
    jr_target_vram_8FF00034 = 0xD0600000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_156BF70_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF6CB760, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF6CB760(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(644, 0X193D8)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x6C28
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(644, 0X193D8));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[644];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD0700000u && jr_section_offset < 0x00019400u) {
    jr_target_vram_8FF00034 = 0xD0700000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_1574AF0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF6E4B60, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF6E4B60(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(645, 0X9318)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x6CE8
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(645, 0X9318));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[645];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD0800000u && jr_section_offset < 0x00009340u) {
    jr_target_vram_8FF00034 = 0xD0800000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_15786D0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF6EDEA0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF6EDEA0(uint8_t* rdram, recomp_context* ctx) {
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
    // 0x8FF0002C: lui         $v1, 0x8FF0
    ctx->r3 = S32(U32(RELOC_HI16(646, 0X4304)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x4304
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(646, 0X4304));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[646];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD0900000u && jr_section_offset < 0x00004320u) {
    jr_target_vram_8FF00034 = 0xD0900000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_157A240_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF6F21C0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF6F21C0(uint8_t* rdram, recomp_context* ctx) {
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
    // 0x8FF0002C: lui         $v1, 0x8FF0
    ctx->r3 = S32(U32(RELOC_HI16(647, 0X4868)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x4868
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(647, 0X4868));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[647];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD0A00000u && jr_section_offset < 0x00004890u) {
    jr_target_vram_8FF00034 = 0xD0A00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_157B600_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF6F6A50, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF6F6A50(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(648, 0XCDA8)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x3258
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(648, 0XCDA8));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[648];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD0B00000u && jr_section_offset < 0x0000CDD0u) {
    jr_target_vram_8FF00034 = 0xD0B00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_157FE80_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF703820, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF703820(uint8_t* rdram, recomp_context* ctx) {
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
    // 0x8FF0002C: lui         $v1, 0x8FF0
    ctx->r3 = S32(U32(RELOC_HI16(649, 0X1958)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x1958
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(649, 0X1958));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[649];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD0C00000u && jr_section_offset < 0x00001980u) {
    jr_target_vram_8FF00034 = 0xD0C00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_1580820_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF7051A0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF7051A0(uint8_t* rdram, recomp_context* ctx) {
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
    // 0x8FF0002C: lui         $v1, 0x8FF0
    ctx->r3 = S32(U32(RELOC_HI16(650, 0X1958)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x1958
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(650, 0X1958));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[650];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD0D00000u && jr_section_offset < 0x00001980u) {
    jr_target_vram_8FF00034 = 0xD0D00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_1581240_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF706B20, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF706B20(uint8_t* rdram, recomp_context* ctx) {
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
    // 0x8FF0002C: lui         $v1, 0x8FF0
    ctx->r3 = S32(U32(RELOC_HI16(651, 0X1958)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x1958
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(651, 0X1958));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[651];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD0E00000u && jr_section_offset < 0x00001980u) {
    jr_target_vram_8FF00034 = 0xD0E00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_1581C70_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF7084A0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF7084A0(uint8_t* rdram, recomp_context* ctx) {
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
    // 0x8FF0002C: lui         $v1, 0x8FF0
    ctx->r3 = S32(U32(RELOC_HI16(652, 0X1958)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x1958
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(652, 0X1958));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[652];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD0F00000u && jr_section_offset < 0x00001980u) {
    jr_target_vram_8FF00034 = 0xD0F00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_1582610_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF709E20, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF709E20(uint8_t* rdram, recomp_context* ctx) {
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
    // 0x8FF0002C: lui         $v1, 0x8FF0
    ctx->r3 = S32(U32(RELOC_HI16(653, 0X6E58)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x6E58
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(653, 0X6E58));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[653];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD1000000u && jr_section_offset < 0x00006E80u) {
    jr_target_vram_8FF00034 = 0xD1000000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_15851B0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF710CA0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF710CA0(uint8_t* rdram, recomp_context* ctx) {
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
    // 0x8FF0002C: lui         $v1, 0x8FF0
    ctx->r3 = S32(U32(RELOC_HI16(654, 0X6DA8)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x6DA8
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(654, 0X6DA8));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[654];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD1100000u && jr_section_offset < 0x00006DD0u) {
    jr_target_vram_8FF00034 = 0xD1100000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_158A970_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF717A70, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF717A70(uint8_t* rdram, recomp_context* ctx) {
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
    // 0x8FF0002C: lui         $v1, 0x8FF0
    ctx->r3 = S32(U32(RELOC_HI16(655, 0X6E28)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x6E28
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(655, 0X6E28));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[655];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD1200000u && jr_section_offset < 0x00006E50u) {
    jr_target_vram_8FF00034 = 0xD1200000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_158D580_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF71E8C0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF71E8C0(uint8_t* rdram, recomp_context* ctx) {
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
    // 0x8FF0002C: lui         $v1, 0x8FF0
    ctx->r3 = S32(U32(RELOC_HI16(656, 0X914)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x914
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(656, 0X914));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[656];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD1300000u && jr_section_offset < 0x00000930u) {
    jr_target_vram_8FF00034 = 0xD1300000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_158D9E0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF71F1F0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF71F1F0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(657, 0XDAC8)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x2538
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(657, 0XDAC8));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[657];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD1400000u && jr_section_offset < 0x0000DAF0u) {
    jr_target_vram_8FF00034 = 0xD1400000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_1592EC0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF72CCE0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF72CCE0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(658, 0XAAD8)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x5528
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(658, 0XAAD8));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[658];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD1500000u && jr_section_offset < 0x0000AB00u) {
    jr_target_vram_8FF00034 = 0xD1500000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_1597040_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF7377E0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF7377E0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(659, 0XB9B8)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x4648
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(659, 0XB9B8));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[659];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD1600000u && jr_section_offset < 0x0000B9E0u) {
    jr_target_vram_8FF00034 = 0xD1600000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_159B290_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF7431C0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF7431C0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(660, 0X12C00)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x2C00
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(660, 0X12C00));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[660];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD1700000u && jr_section_offset < 0x00012C20u) {
    jr_target_vram_8FF00034 = 0xD1700000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_15A3C40_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FF755DE0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FF755DE0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(661, 0X473B8)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x73B8
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(661, 0X473B8));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[661];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xD1800000u && jr_section_offset < 0x000473E0u) {
    jr_target_vram_8FF00034 = 0xD1800000u + jr_section_offset;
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
RECOMP_FUNC void func_80000530(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_80000530:
    // 0x80000530: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80000534: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80000538: jal         0x800591A0
    ctx->r31 = 0x80000540u;
    // 0x8000053C: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800591A0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80000540u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80000540;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80000540u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000540;
            case 0x80000548u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000548;
            case 0x80000550u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000550;
            case 0x80000558u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000558;
            case 0x80000588u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000588;
            case 0x80000594u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000594;
            default: break;
            }
        }
        if (ctx->tailcall_dispatching >= 64u) {
            recomp_cf_note("call-bubble-dispatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->host_return_target = recomp_prev_host_return;
            return;
        }
        recomp_handle_tailcalls(rdram, ctx);
    }
    ctx->host_return_target = recomp_prev_host_return;
    if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
}
        goto after_0;
    // 0x8000053C: nop

    after_0:
L_80000540:
    // 0x80000540: jal         0x80063510
    ctx->r31 = 0x80000548u;
    // 0x80000544: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80063510)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80000548u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80000548;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80000540u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000540;
            case 0x80000548u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000548;
            case 0x80000550u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000550;
            case 0x80000558u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000558;
            case 0x80000588u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000588;
            case 0x80000594u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000594;
            default: break;
            }
        }
        if (ctx->tailcall_dispatching >= 64u) {
            recomp_cf_note("call-bubble-dispatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->host_return_target = recomp_prev_host_return;
            return;
        }
        recomp_handle_tailcalls(rdram, ctx);
    }
    ctx->host_return_target = recomp_prev_host_return;
    if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
}
        goto after_1;
    // 0x80000544: nop

    after_1:
L_80000548:
    // 0x80000548: jal         0x8000B7D0
    ctx->r31 = 0x80000550u;
    // 0x8000054C: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    set_watch_lohi(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80000550u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80000550;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80000540u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000540;
            case 0x80000548u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000548;
            case 0x80000550u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000550;
            case 0x80000558u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000558;
            case 0x80000588u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000588;
            case 0x80000594u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000594;
            default: break;
            }
        }
        if (ctx->tailcall_dispatching >= 64u) {
            recomp_cf_note("call-bubble-dispatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->host_return_target = recomp_prev_host_return;
            return;
        }
        recomp_handle_tailcalls(rdram, ctx);
    }
    ctx->host_return_target = recomp_prev_host_return;
    if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
}
        goto after_2;
    // 0x8000054C: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    after_2:
L_80000550:
    // 0x80000550: jal         0x80002F58
    ctx->r31 = 0x80000558u;
    // 0x80000554: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    Util_InitMainPools(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80000558u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80000558;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80000540u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000540;
            case 0x80000548u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000548;
            case 0x80000550u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000550;
            case 0x80000558u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000558;
            case 0x80000588u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000588;
            case 0x80000594u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000594;
            default: break;
            }
        }
        if (ctx->tailcall_dispatching >= 64u) {
            recomp_cf_note("call-bubble-dispatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->host_return_target = recomp_prev_host_return;
            return;
        }
        recomp_handle_tailcalls(rdram, ctx);
    }
    ctx->host_return_target = recomp_prev_host_return;
    if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
}
        goto after_3;
    // 0x80000554: nop

    after_3:
L_80000558:
    // 0x80000558: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x8000055C: addiu       $t6, $t6, -0x8D0
    ctx->r14 = ADD32(ctx->r14, -0X8D0);
    // 0x80000560: lui         $a0, 0x8008
    ctx->r4 = S32(U32(0X8008) << 16);
    // 0x80000564: lui         $a2, 0x8000
    ctx->r6 = S32(U32(0X8000) << 16);
    // 0x80000568: addiu       $t7, $zero, 0x64
    ctx->r15 = ADD32(0, 0X64);
    // 0x8000056C: sw          $t7, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r15;
    // 0x80000570: addiu       $a2, $a2, 0x460
    ctx->r6 = ADD32(ctx->r6, 0X460);
    // 0x80000574: addiu       $a0, $a0, -0xE80
    ctx->r4 = ADD32(ctx->r4, -0XE80);
    // 0x80000578: sw          $t6, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r14;
    // 0x8000057C: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    // 0x80000580: jal         0x80058CC0
    ctx->r31 = 0x80000588u;
    // 0x80000584: or          $a3, $zero, $zero
    ctx->r7 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80058CC0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80000588u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80000588;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80000540u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000540;
            case 0x80000548u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000548;
            case 0x80000550u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000550;
            case 0x80000558u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000558;
            case 0x80000588u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000588;
            case 0x80000594u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000594;
            default: break;
            }
        }
        if (ctx->tailcall_dispatching >= 64u) {
            recomp_cf_note("call-bubble-dispatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->host_return_target = recomp_prev_host_return;
            return;
        }
        recomp_handle_tailcalls(rdram, ctx);
    }
    ctx->host_return_target = recomp_prev_host_return;
    if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
}
        goto after_4;
    // 0x80000584: or          $a3, $zero, $zero
    ctx->r7 = 0 | 0;
    after_4:
L_80000588:
    // 0x80000588: lui         $a0, 0x8008
    ctx->r4 = S32(U32(0X8008) << 16);
    // 0x8000058C: jal         0x80065370
    ctx->r31 = 0x80000594u;
    // 0x80000590: addiu       $a0, $a0, -0xE80
    ctx->r4 = ADD32(ctx->r4, -0XE80);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80065370)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80000594u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80000594;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80000540u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000540;
            case 0x80000548u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000548;
            case 0x80000550u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000550;
            case 0x80000558u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000558;
            case 0x80000588u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000588;
            case 0x80000594u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80000594;
            default: break;
            }
        }
        if (ctx->tailcall_dispatching >= 64u) {
            recomp_cf_note("call-bubble-dispatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->host_return_target = recomp_prev_host_return;
            return;
        }
        recomp_handle_tailcalls(rdram, ctx);
    }
    ctx->host_return_target = recomp_prev_host_return;
    if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
}
        goto after_5;
    // 0x80000590: addiu       $a0, $a0, -0xE80
    ctx->r4 = ADD32(ctx->r4, -0XE80);
    after_5:
L_80000594:
    // 0x80000594: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80000598: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x8000059C: jr          $ra
    {
    gpr jr_target_8000059C = ctx->r31;
    // 0x800005A0: nop

    uint32_t jr_target_vram_8000059C = U32(jr_target_8000059C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8000059C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8000059C = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8000059C) {
    case 0x80000540u: goto L_80000540;
    case 0x80000548u: goto L_80000548;
    case 0x80000550u: goto L_80000550;
    case 0x80000558u: goto L_80000558;
    case 0x80000588u: goto L_80000588;
    case 0x80000594u: goto L_80000594;
    default: break;
    }
    if (jr_target_vram_8000059C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8000059C);
        return;
    }
    return;
    }
    // 0x800005A0: nop

    // 0x800005A4: nop

    // 0x800005A8: nop

    // 0x800005AC: nop

    // 0x800005B0: nop

    // 0x800005B4: nop

    // 0x800005B8: nop

    // 0x800005BC: nop

    if (0x800005C0u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_800005C0, 0x800005C0u);
    return;
;}
RECOMP_FUNC void proutSprintf(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8005E030u: goto L_8005E030;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8005E020:
    // 0x8005E020: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x8005E024: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8005E028: jal         0x8005E250
    ctx->r31 = 0x8005E030u;
    // 0x8005E02C: sw          $a2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r6;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    memcpy_recomp(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E030u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E030;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8005E030u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8005E030;
            default: break;
            }
        }
        if (ctx->tailcall_dispatching >= 64u) {
            recomp_cf_note("call-bubble-dispatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->host_return_target = recomp_prev_host_return;
            return;
        }
        recomp_handle_tailcalls(rdram, ctx);
    }
    ctx->host_return_target = recomp_prev_host_return;
    if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
}
        goto after_0;
    // 0x8005E02C: sw          $a2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r6;
    after_0:
L_8005E030:
    // 0x8005E030: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8005E034: lw          $t6, 0x20($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X20);
    // 0x8005E038: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x8005E03C: jr          $ra
    {
    gpr jr_target_8005E03C = ctx->r31;
    // 0x8005E040: addu        $v0, $v0, $t6
    ctx->r2 = ADD32(ctx->r2, ctx->r14);
    uint32_t jr_target_vram_8005E03C = U32(jr_target_8005E03C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005E03C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005E03C = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005E03C) {
    case 0x8005E030u: goto L_8005E030;
    default: break;
    }
    if (jr_target_vram_8005E03C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005E03C);
        return;
    }
    return;
    }
    // 0x8005E040: addu        $v0, $v0, $t6
    ctx->r2 = ADD32(ctx->r2, ctx->r14);
;}
RECOMP_FUNC void fragment1_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_81200000:
    // 0x81200000: j           L_81200020
    // 0x81200004: nop

    if (0x81200020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_81200020, 0x81200020u);
    return;
    // 0x81200004: nop

;}
RECOMP_FUNC void fragment2_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_87800000:
    // 0x87800000: j           L_87800020
    // 0x87800004: nop

    if (0x87800020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_87800020, 0x87800020u);
    return;
    // 0x87800004: nop

;}
RECOMP_FUNC void fragment3_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_87900000:
    // 0x87900000: j           L_87900020
    // 0x87900004: nop

    if (0x87900020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_87900020, 0x87900020u);
    return;
    // 0x87900004: nop

;}
RECOMP_FUNC void fragment4_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_87A00000:
    // 0x87A00000: j           L_87A00020
    // 0x87A00004: nop

    if (0x87A00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_87A00020, 0x87A00020u);
    return;
    // 0x87A00004: nop

;}
RECOMP_FUNC void fragment5_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_87B00000:
    // 0x87B00000: j           L_87B00020
    // 0x87B00004: nop

    if (0x87B00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_87B00020, 0x87B00020u);
    return;
    // 0x87B00004: nop

;}
