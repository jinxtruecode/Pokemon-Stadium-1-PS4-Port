#include "recomp.h"
#include "funcs.h"

RECOMP_FUNC void func_81405024(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x81405064u: goto L_81405064;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_81405024:
    // 0x81405024: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x81405028: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x8140502C: sw          $a1, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r5;
    // 0x81405030: sw          $a2, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r6;
    // 0x81405034: sw          $a3, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r7;
    // 0x81405038: addiu       $t6, $sp, 0x24
    ctx->r14 = ADD32(ctx->r29, 0X24);
    // 0x8140503C: lw          $t8, 0x0($t6)
    ctx->r24 = MEM_W(ctx->r14, 0X0);
    // 0x81405040: lwc1        $f4, 0x30($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X30);
    // 0x81405044: sw          $t8, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r24;
    // 0x81405048: lw          $a2, 0x4($t6)
    ctx->r6 = MEM_W(ctx->r14, 0X4);
    // 0x8140504C: lw          $a1, 0x4($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X4);
    // 0x81405050: sw          $a2, 0x8($sp)
    MEM_W(0X8, ctx->r29) = ctx->r6;
    // 0x81405054: lw          $a3, 0x8($t6)
    ctx->r7 = MEM_W(ctx->r14, 0X8);
    // 0x81405058: swc1        $f4, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->f4.u32l;
    // 0x8140505C: jal         0x8140213C
    ctx->r31 = 0x81405064u;
    // 0x81405060: sw          $a3, 0xC($sp)
    MEM_W(0XC, ctx->r29) = ctx->r7;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8140213C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x81405064u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_81405064;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x81405064u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_81405064;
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
    // 0x81405060: sw          $a3, 0xC($sp)
    MEM_W(0XC, ctx->r29) = ctx->r7;
    after_0:
L_81405064:
    // 0x81405064: lui         $a1, 0x800A
    ctx->r5 = S32(U32(0X800A) << 16);
    // 0x81405068: addiu       $a1, $a1, 0x7420
    ctx->r5 = ADD32(ctx->r5, 0X7420);
    // 0x8140506C: lw          $v0, 0x0($a1)
    ctx->r2 = MEM_W(ctx->r5, 0X0);
    // 0x81405070: lui         $t0, 0x100
    ctx->r8 = S32(U32(0X100) << 16);
    // 0x81405074: ori         $t0, $t0, 0x3006
    ctx->r8 = ctx->r8 | 0X3006;
    // 0x81405078: addiu       $t9, $v0, 0x8
    ctx->r25 = ADD32(ctx->r2, 0X8);
    // 0x8140507C: sw          $t9, 0x0($a1)
    MEM_W(0X0, ctx->r5) = ctx->r25;
    // 0x81405080: sw          $t0, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r8;
    // 0x81405084: lw          $t1, 0x34($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X34);
    // 0x81405088: lui         $t4, 0x8141
    ctx->r12 = S32(U32(RELOC_HI16(147, 0XE3F8)) << 16);
    // 0x8140508C: addiu       $t4, $t4, -0x1C08
    ctx->r12 = ADD32(ctx->r12, (int16_t)RELOC_LO16(147, 0XE3F8));
    // 0x81405090: sw          $t1, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r9;
    // 0x81405094: lw          $v0, 0x0($a1)
    ctx->r2 = MEM_W(ctx->r5, 0X0);
    // 0x81405098: lui         $t3, 0xDE00
    ctx->r11 = S32(U32(0XDE00) << 16);
    // 0x8140509C: addiu       $t2, $v0, 0x8
    ctx->r10 = ADD32(ctx->r2, 0X8);
    // 0x814050A0: sw          $t2, 0x0($a1)
    MEM_W(0X0, ctx->r5) = ctx->r10;
    // 0x814050A4: sw          $t4, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r12;
    // 0x814050A8: sw          $t3, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r11;
    // 0x814050AC: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x814050B0: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x814050B4: jr          $ra
    {
    gpr jr_target_814050B4 = ctx->r31;
    // 0x814050B8: nop

    uint32_t jr_target_vram_814050B4 = U32(jr_target_814050B4);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[147];
    uint32_t jr_section_offset = jr_target_vram_814050B4 - jr_section_base;
    if (jr_section_base != 0x81400000u && jr_section_offset < 0x0000E620u) {
    jr_target_vram_814050B4 = 0x81400000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_814050B4) {
    case 0x81405064u: goto L_81405064;
    default: break;
    }
    if (jr_target_vram_814050B4 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_814050B4);
        return;
    }
    return;
    }
    // 0x814050B8: nop

;}
RECOMP_FUNC void func_80026C0C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x80026CCCu: goto L_80026CCC;
        case 0x80026D14u: goto L_80026D14;
        case 0x80026D50u: goto L_80026D50;
        case 0x80026D7Cu: goto L_80026D7C;
        case 0x80026DACu: goto L_80026DAC;
        case 0x80026DD8u: goto L_80026DD8;
        case 0x80026DFCu: goto L_80026DFC;
        case 0x80026E2Cu: goto L_80026E2C;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_80026C0C:
    // 0x80026C0C: lui         $v0, 0x800B
    ctx->r2 = S32(U32(0X800B) << 16);
    // 0x80026C10: lh          $v0, -0x1B20($v0)
    ctx->r2 = MEM_H(ctx->r2, -0X1B20);
    // 0x80026C14: addiu       $t6, $a0, -0x10
    ctx->r14 = ADD32(ctx->r4, -0X10);
    // 0x80026C18: addiu       $sp, $sp, -0x40
    ctx->r29 = ADD32(ctx->r29, -0X40);
    // 0x80026C1C: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80026C20: or          $a3, $a1, $zero
    ctx->r7 = ctx->r5 | 0;
    // 0x80026C24: bgez        $v0, L_80026C34
    if (SIGNED(ctx->r2) >= 0) {
        // 0x80026C28: sra         $a2, $v0, 2
        ctx->r6 = S32(SIGNED(ctx->r2) >> 2);
            goto L_80026C34;
    }
    // 0x80026C28: sra         $a2, $v0, 2
    ctx->r6 = S32(SIGNED(ctx->r2) >> 2);
    // 0x80026C2C: addiu       $at, $v0, 0x3
    ctx->r1 = ADD32(ctx->r2, 0X3);
    // 0x80026C30: sra         $a2, $at, 2
    ctx->r6 = S32(SIGNED(ctx->r1) >> 2);
L_80026C34:
    // 0x80026C34: sll         $a2, $a2, 16
    ctx->r6 = S32(ctx->r6 << 16);
    // 0x80026C38: sltiu       $at, $t6, 0x8
    ctx->r1 = ctx->r14 < 0X8 ? 1 : 0;
    // 0x80026C3C: sra         $a2, $a2, 16
    ctx->r6 = S32(SIGNED(ctx->r6) >> 16);
    // 0x80026C40: bgez        $v0, L_80026C54
    if (SIGNED(ctx->r2) >= 0) {
        // 0x80026C44: andi        $v1, $v0, 0x3
        ctx->r3 = ctx->r2 & 0X3;
            goto L_80026C54;
    }
    // 0x80026C44: andi        $v1, $v0, 0x3
    ctx->r3 = ctx->r2 & 0X3;
    // 0x80026C48: beq         $v1, $zero, L_80026C54
    if (ctx->r3 == 0) {
        // 0x80026C4C: nop
    
            goto L_80026C54;
    }
    // 0x80026C4C: nop

    // 0x80026C50: addiu       $v1, $v1, -0x4
    ctx->r3 = ADD32(ctx->r3, -0X4);
L_80026C54:
    // 0x80026C54: sll         $v1, $v1, 16
    ctx->r3 = S32(ctx->r3 << 16);
    // 0x80026C58: beq         $at, $zero, L_80026E3C
    if (ctx->r1 == 0) {
        // 0x80026C5C: sra         $v1, $v1, 16
        ctx->r3 = S32(SIGNED(ctx->r3) >> 16);
            goto L_80026E3C;
    }
    // 0x80026C5C: sra         $v1, $v1, 16
    ctx->r3 = S32(SIGNED(ctx->r3) >> 16);
    // 0x80026C60: sll         $t6, $t6, 2
    ctx->r14 = S32(ctx->r14 << 2);
    // 0x80026C64: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x80026C68: addu        $at, $at, $t6
    gpr jr_addend_80026C70 = ctx->r14;
    ctx->r1 = ADD32(ctx->r1, ctx->r14);
    // 0x80026C6C: lw          $t6, -0x3E00($at)
    ctx->r14 = ADD32(ctx->r1, -0X3E00);
    // 0x80026C70: jr          $t6
    // 0x80026C74: nop

    switch (jr_addend_80026C70 >> 2) {
        case 0: goto L_80026C78; break;
        case 1: goto L_80026CDC; break;
        case 2: goto L_80026D24; break;
        case 3: goto L_80026D60; break;
        case 4: goto L_80026D90; break;
        case 5: goto L_80026DC0; break;
        case 6: goto L_80026DE0; break;
        case 7: goto L_80026E10; break;
        default: switch_error(__func__, 0x80026C70, 0x8007C200);
    }
    // 0x80026C74: nop

L_80026C78:
    // 0x80026C78: sll         $t7, $a2, 2
    ctx->r15 = S32(ctx->r6 << 2);
    // 0x80026C7C: subu        $t7, $t7, $a2
    ctx->r15 = SUB32(ctx->r15, ctx->r6);
    // 0x80026C80: sll         $t7, $t7, 2
    ctx->r15 = S32(ctx->r15 << 2);
    // 0x80026C84: lui         $t8, 0x800B
    ctx->r24 = S32(U32(0X800B) << 16);
    // 0x80026C88: sll         $t9, $v1, 3
    ctx->r25 = S32(ctx->r3 << 3);
    // 0x80026C8C: subu        $t9, $t9, $v1
    ctx->r25 = SUB32(ctx->r25, ctx->r3);
    // 0x80026C90: addu        $t8, $t8, $t7
    ctx->r24 = ADD32(ctx->r24, ctx->r15);
    // 0x80026C94: sll         $t1, $a3, 2
    ctx->r9 = S32(ctx->r7 << 2);
    // 0x80026C98: lw          $t8, -0x1B14($t8)
    ctx->r24 = MEM_W(ctx->r24, -0X1B14);
    // 0x80026C9C: subu        $t1, $t1, $a3
    ctx->r9 = SUB32(ctx->r9, ctx->r7);
    // 0x80026CA0: sll         $t9, $t9, 3
    ctx->r25 = S32(ctx->r25 << 3);
    // 0x80026CA4: subu        $t9, $t9, $v1
    ctx->r25 = SUB32(ctx->r25, ctx->r3);
    // 0x80026CA8: sll         $t1, $t1, 2
    ctx->r9 = S32(ctx->r9 << 2);
    // 0x80026CAC: subu        $t1, $t1, $a3
    ctx->r9 = SUB32(ctx->r9, ctx->r7);
    // 0x80026CB0: sll         $t9, $t9, 6
    ctx->r25 = S32(ctx->r25 << 6);
    // 0x80026CB4: sll         $t1, $t1, 5
    ctx->r9 = S32(ctx->r9 << 5);
    // 0x80026CB8: addu        $t0, $t8, $t9
    ctx->r8 = ADD32(ctx->r24, ctx->r25);
    // 0x80026CBC: addu        $a0, $t0, $t1
    ctx->r4 = ADD32(ctx->r8, ctx->r9);
    // 0x80026CC0: sw          $a0, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r4;
    // 0x80026CC4: jal         0x80025EF8
    ctx->r31 = 0x80026CCCu;
    // 0x80026CC8: addiu       $a1, $zero, 0x160
    ctx->r5 = ADD32(0, 0X160);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80025EF8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80026CCCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80026CCC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80026CCCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026CCC;
            case 0x80026D14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D14;
            case 0x80026D50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D50;
            case 0x80026D7Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D7C;
            case 0x80026DACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DAC;
            case 0x80026DD8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DD8;
            case 0x80026DFCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DFC;
            case 0x80026E2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026E2C;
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
    // 0x80026CC8: addiu       $a1, $zero, 0x160
    ctx->r5 = ADD32(0, 0X160);
    after_0:
L_80026CCC:
    // 0x80026CCC: lw          $a0, 0x38($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X38);
    // 0x80026CD0: addiu       $t2, $zero, 0x50
    ctx->r10 = ADD32(0, 0X50);
    // 0x80026CD4: b           L_80026E3C
    // 0x80026CD8: sb          $t2, 0x1($a0)
        MEM_B(0X1, ctx->r4) = ctx->r10;
            goto L_80026E3C;
    // 0x80026CD8: sb          $t2, 0x1($a0)
    MEM_B(0X1, ctx->r4) = ctx->r10;
L_80026CDC:
    // 0x80026CDC: sll         $t4, $a3, 3
    ctx->r12 = S32(ctx->r7 << 3);
    // 0x80026CE0: addu        $t4, $t4, $a3
    ctx->r12 = ADD32(ctx->r12, ctx->r7);
    // 0x80026CE4: sll         $t4, $t4, 2
    ctx->r12 = S32(ctx->r12 << 2);
    // 0x80026CE8: subu        $t4, $t4, $a3
    ctx->r12 = SUB32(ctx->r12, ctx->r7);
    // 0x80026CEC: lui         $t3, 0x800B
    ctx->r11 = S32(U32(0X800B) << 16);
    // 0x80026CF0: lw          $t3, -0x1AF0($t3)
    ctx->r11 = MEM_W(ctx->r11, -0X1AF0);
    // 0x80026CF4: sll         $t4, $t4, 2
    ctx->r12 = S32(ctx->r12 << 2);
    // 0x80026CF8: addu        $t4, $t4, $a3
    ctx->r12 = ADD32(ctx->r12, ctx->r7);
    // 0x80026CFC: sll         $t4, $t4, 3
    ctx->r12 = S32(ctx->r12 << 3);
    // 0x80026D00: addu        $a0, $t3, $t4
    ctx->r4 = ADD32(ctx->r11, ctx->r12);
    // 0x80026D04: sw          $a0, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r4;
    // 0x80026D08: addiu       $a1, $zero, 0x468
    ctx->r5 = ADD32(0, 0X468);
    // 0x80026D0C: jal         0x80025EF8
    ctx->r31 = 0x80026D14u;
    // 0x80026D10: addiu       $a2, $zero, 0x3
    ctx->r6 = ADD32(0, 0X3);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80025EF8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80026D14u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80026D14;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80026CCCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026CCC;
            case 0x80026D14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D14;
            case 0x80026D50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D50;
            case 0x80026D7Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D7C;
            case 0x80026DACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DAC;
            case 0x80026DD8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DD8;
            case 0x80026DFCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DFC;
            case 0x80026E2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026E2C;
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
    // 0x80026D10: addiu       $a2, $zero, 0x3
    ctx->r6 = ADD32(0, 0X3);
    after_1:
L_80026D14:
    // 0x80026D14: lw          $a0, 0x34($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X34);
    // 0x80026D18: addiu       $t5, $zero, 0x50
    ctx->r13 = ADD32(0, 0X50);
    // 0x80026D1C: b           L_80026E3C
    // 0x80026D20: sb          $t5, 0x1($a0)
        MEM_B(0X1, ctx->r4) = ctx->r13;
            goto L_80026E3C;
    // 0x80026D20: sb          $t5, 0x1($a0)
    MEM_B(0X1, ctx->r4) = ctx->r13;
L_80026D24:
    // 0x80026D24: lui         $t6, 0x800B
    ctx->r14 = S32(U32(0X800B) << 16);
    // 0x80026D28: lw          $t6, -0x1AF0($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X1AF0);
    // 0x80026D2C: sll         $t7, $a3, 3
    ctx->r15 = S32(ctx->r7 << 3);
    // 0x80026D30: subu        $t7, $t7, $a3
    ctx->r15 = SUB32(ctx->r15, ctx->r7);
    // 0x80026D34: sll         $t7, $t7, 5
    ctx->r15 = S32(ctx->r15 << 5);
    // 0x80026D38: addu        $a0, $t6, $t7
    ctx->r4 = ADD32(ctx->r14, ctx->r15);
    // 0x80026D3C: addiu       $a0, $a0, 0x34E0
    ctx->r4 = ADD32(ctx->r4, 0X34E0);
    // 0x80026D40: sw          $a0, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r4;
    // 0x80026D44: addiu       $a1, $zero, 0xE0
    ctx->r5 = ADD32(0, 0XE0);
    // 0x80026D48: jal         0x80025EF8
    ctx->r31 = 0x80026D50u;
    // 0x80026D4C: addiu       $a2, $zero, 0x3
    ctx->r6 = ADD32(0, 0X3);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80025EF8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80026D50u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80026D50;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80026CCCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026CCC;
            case 0x80026D14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D14;
            case 0x80026D50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D50;
            case 0x80026D7Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D7C;
            case 0x80026DACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DAC;
            case 0x80026DD8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DD8;
            case 0x80026DFCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DFC;
            case 0x80026E2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026E2C;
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
    // 0x80026D4C: addiu       $a2, $zero, 0x3
    ctx->r6 = ADD32(0, 0X3);
    after_2:
L_80026D50:
    // 0x80026D50: lw          $a0, 0x30($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X30);
    // 0x80026D54: addiu       $t8, $zero, 0x50
    ctx->r24 = ADD32(0, 0X50);
    // 0x80026D58: b           L_80026E3C
    // 0x80026D5C: sb          $t8, 0x1($a0)
        MEM_B(0X1, ctx->r4) = ctx->r24;
            goto L_80026E3C;
    // 0x80026D5C: sb          $t8, 0x1($a0)
    MEM_B(0X1, ctx->r4) = ctx->r24;
L_80026D60:
    // 0x80026D60: lui         $a0, 0x800B
    ctx->r4 = S32(U32(0X800B) << 16);
    // 0x80026D64: lw          $a0, -0x1AFC($a0)
    ctx->r4 = MEM_W(ctx->r4, -0X1AFC);
    // 0x80026D68: addiu       $a1, $zero, 0xF60
    ctx->r5 = ADD32(0, 0XF60);
    // 0x80026D6C: addiu       $a2, $zero, 0x2
    ctx->r6 = ADD32(0, 0X2);
    // 0x80026D70: addiu       $a0, $a0, 0xDC0
    ctx->r4 = ADD32(ctx->r4, 0XDC0);
    // 0x80026D74: jal         0x80025EF8
    ctx->r31 = 0x80026D7Cu;
    // 0x80026D78: sw          $a0, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80025EF8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80026D7Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80026D7C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80026CCCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026CCC;
            case 0x80026D14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D14;
            case 0x80026D50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D50;
            case 0x80026D7Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D7C;
            case 0x80026DACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DAC;
            case 0x80026DD8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DD8;
            case 0x80026DFCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DFC;
            case 0x80026E2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026E2C;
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
    // 0x80026D78: sw          $a0, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r4;
    after_3:
L_80026D7C:
    // 0x80026D7C: lw          $a0, 0x2C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X2C);
    // 0x80026D80: lbu         $t9, 0x0($a0)
    ctx->r25 = MEM_BU(ctx->r4, 0X0);
    // 0x80026D84: ori         $t0, $t9, 0x1
    ctx->r8 = ctx->r25 | 0X1;
    // 0x80026D88: b           L_80026E3C
    // 0x80026D8C: sb          $t0, 0x0($a0)
        MEM_B(0X0, ctx->r4) = ctx->r8;
            goto L_80026E3C;
    // 0x80026D8C: sb          $t0, 0x0($a0)
    MEM_B(0X0, ctx->r4) = ctx->r8;
L_80026D90:
    // 0x80026D90: lui         $a0, 0x800B
    ctx->r4 = S32(U32(0X800B) << 16);
    // 0x80026D94: lw          $a0, -0x1AFC($a0)
    ctx->r4 = MEM_W(ctx->r4, -0X1AFC);
    // 0x80026D98: addiu       $a1, $zero, 0x28
    ctx->r5 = ADD32(0, 0X28);
    // 0x80026D9C: addiu       $a2, $zero, 0x2
    ctx->r6 = ADD32(0, 0X2);
    // 0x80026DA0: addiu       $a0, $a0, 0x1EA0
    ctx->r4 = ADD32(ctx->r4, 0X1EA0);
    // 0x80026DA4: jal         0x80025EF8
    ctx->r31 = 0x80026DACu;
    // 0x80026DA8: sw          $a0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80025EF8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80026DACu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80026DAC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80026CCCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026CCC;
            case 0x80026D14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D14;
            case 0x80026D50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D50;
            case 0x80026D7Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D7C;
            case 0x80026DACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DAC;
            case 0x80026DD8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DD8;
            case 0x80026DFCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DFC;
            case 0x80026E2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026E2C;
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
    // 0x80026DA8: sw          $a0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r4;
    after_4:
L_80026DAC:
    // 0x80026DAC: lw          $a0, 0x28($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X28);
    // 0x80026DB0: lbu         $t1, 0x0($a0)
    ctx->r9 = MEM_BU(ctx->r4, 0X0);
    // 0x80026DB4: ori         $t2, $t1, 0x1
    ctx->r10 = ctx->r9 | 0X1;
    // 0x80026DB8: b           L_80026E3C
    // 0x80026DBC: sb          $t2, 0x0($a0)
        MEM_B(0X0, ctx->r4) = ctx->r10;
            goto L_80026E3C;
    // 0x80026DBC: sb          $t2, 0x0($a0)
    MEM_B(0X0, ctx->r4) = ctx->r10;
L_80026DC0:
    // 0x80026DC0: lui         $a0, 0x800B
    ctx->r4 = S32(U32(0X800B) << 16);
    // 0x80026DC4: lw          $a0, -0x1AFC($a0)
    ctx->r4 = MEM_W(ctx->r4, -0X1AFC);
    // 0x80026DC8: addiu       $a1, $zero, 0x180
    ctx->r5 = ADD32(0, 0X180);
    // 0x80026DCC: addiu       $a2, $zero, 0x2
    ctx->r6 = ADD32(0, 0X2);
    // 0x80026DD0: jal         0x80025EF8
    ctx->r31 = 0x80026DD8u;
    // 0x80026DD4: addiu       $a0, $a0, 0x1D20
    ctx->r4 = ADD32(ctx->r4, 0X1D20);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80025EF8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80026DD8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80026DD8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80026CCCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026CCC;
            case 0x80026D14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D14;
            case 0x80026D50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D50;
            case 0x80026D7Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D7C;
            case 0x80026DACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DAC;
            case 0x80026DD8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DD8;
            case 0x80026DFCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DFC;
            case 0x80026E2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026E2C;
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
    // 0x80026DD4: addiu       $a0, $a0, 0x1D20
    ctx->r4 = ADD32(ctx->r4, 0X1D20);
    after_5:
L_80026DD8:
    // 0x80026DD8: b           L_80026E40
    // 0x80026DDC: lw          $ra, 0x14($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X14);
            goto L_80026E40;
    // 0x80026DDC: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_80026DE0:
    // 0x80026DE0: lui         $a0, 0x800B
    ctx->r4 = S32(U32(0X800B) << 16);
    // 0x80026DE4: lw          $a0, -0x1AFC($a0)
    ctx->r4 = MEM_W(ctx->r4, -0X1AFC);
    // 0x80026DE8: addiu       $a1, $zero, 0x13B8
    ctx->r5 = ADD32(0, 0X13B8);
    // 0x80026DEC: addiu       $a2, $zero, 0x2
    ctx->r6 = ADD32(0, 0X2);
    // 0x80026DF0: addiu       $a0, $a0, 0x1EC8
    ctx->r4 = ADD32(ctx->r4, 0X1EC8);
    // 0x80026DF4: jal         0x80025EF8
    ctx->r31 = 0x80026DFCu;
    // 0x80026DF8: sw          $a0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80025EF8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80026DFCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80026DFC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80026CCCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026CCC;
            case 0x80026D14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D14;
            case 0x80026D50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D50;
            case 0x80026D7Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D7C;
            case 0x80026DACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DAC;
            case 0x80026DD8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DD8;
            case 0x80026DFCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DFC;
            case 0x80026E2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026E2C;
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
        goto after_6;
    // 0x80026DF8: sw          $a0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r4;
    after_6:
L_80026DFC:
    // 0x80026DFC: lw          $a0, 0x20($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X20);
    // 0x80026E00: lbu         $t3, 0x0($a0)
    ctx->r11 = MEM_BU(ctx->r4, 0X0);
    // 0x80026E04: ori         $t4, $t3, 0x1
    ctx->r12 = ctx->r11 | 0X1;
    // 0x80026E08: b           L_80026E3C
    // 0x80026E0C: sb          $t4, 0x0($a0)
        MEM_B(0X0, ctx->r4) = ctx->r12;
            goto L_80026E3C;
    // 0x80026E0C: sb          $t4, 0x0($a0)
    MEM_B(0X0, ctx->r4) = ctx->r12;
L_80026E10:
    // 0x80026E10: lui         $a0, 0x800B
    ctx->r4 = S32(U32(0X800B) << 16);
    // 0x80026E14: lw          $a0, -0x1AFC($a0)
    ctx->r4 = MEM_W(ctx->r4, -0X1AFC);
    // 0x80026E18: addiu       $a1, $zero, 0xB84
    ctx->r5 = ADD32(0, 0XB84);
    // 0x80026E1C: addiu       $a2, $zero, 0x2
    ctx->r6 = ADD32(0, 0X2);
    // 0x80026E20: addiu       $a0, $a0, 0x3280
    ctx->r4 = ADD32(ctx->r4, 0X3280);
    // 0x80026E24: jal         0x80025EF8
    ctx->r31 = 0x80026E2Cu;
    // 0x80026E28: sw          $a0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80025EF8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80026E2Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80026E2C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80026CCCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026CCC;
            case 0x80026D14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D14;
            case 0x80026D50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D50;
            case 0x80026D7Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026D7C;
            case 0x80026DACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DAC;
            case 0x80026DD8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DD8;
            case 0x80026DFCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026DFC;
            case 0x80026E2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80026E2C;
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
        goto after_7;
    // 0x80026E28: sw          $a0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r4;
    after_7:
L_80026E2C:
    // 0x80026E2C: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    // 0x80026E30: lbu         $t5, 0x0($a0)
    ctx->r13 = MEM_BU(ctx->r4, 0X0);
    // 0x80026E34: ori         $t6, $t5, 0x1
    ctx->r14 = ctx->r13 | 0X1;
    // 0x80026E38: sb          $t6, 0x0($a0)
    MEM_B(0X0, ctx->r4) = ctx->r14;
L_80026E3C:
    // 0x80026E3C: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_80026E40:
    // 0x80026E40: addiu       $sp, $sp, 0x40
    ctx->r29 = ADD32(ctx->r29, 0X40);
    // 0x80026E44: jr          $ra
    {
    gpr jr_target_80026E44 = ctx->r31;
    // 0x80026E48: nop

    uint32_t jr_target_vram_80026E44 = U32(jr_target_80026E44);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80026E44 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80026E44 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80026E44) {
    case 0x80026C34u: goto L_80026C34;
    case 0x80026C54u: goto L_80026C54;
    case 0x80026C78u: goto L_80026C78;
    case 0x80026CCCu: goto L_80026CCC;
    case 0x80026CDCu: goto L_80026CDC;
    case 0x80026D14u: goto L_80026D14;
    case 0x80026D24u: goto L_80026D24;
    case 0x80026D50u: goto L_80026D50;
    case 0x80026D60u: goto L_80026D60;
    case 0x80026D7Cu: goto L_80026D7C;
    case 0x80026D90u: goto L_80026D90;
    case 0x80026DACu: goto L_80026DAC;
    case 0x80026DC0u: goto L_80026DC0;
    case 0x80026DD8u: goto L_80026DD8;
    case 0x80026DE0u: goto L_80026DE0;
    case 0x80026DFCu: goto L_80026DFC;
    case 0x80026E10u: goto L_80026E10;
    case 0x80026E2Cu: goto L_80026E2C;
    case 0x80026E3Cu: goto L_80026E3C;
    case 0x80026E40u: goto L_80026E40;
    default: break;
    }
    if (jr_target_vram_80026E44 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80026E44);
        return;
    }
    return;
    }
    // 0x80026E48: nop

;}
RECOMP_FUNC void func_8000B6B4(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8000B6C4u: goto L_8000B6C4;
        case 0x8000B6E0u: goto L_8000B6E0;
        case 0x8000B6E8u: goto L_8000B6E8;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8000B6B4:
    // 0x8000B6B4: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x8000B6B8: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8000B6BC: jal         0x80005D1C
    ctx->r31 = 0x8000B6C4u;
    // 0x8000B6C0: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    Cont_BlockEepromQueue(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8000B6C4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8000B6C4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8000B6C4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B6C4;
            case 0x8000B6E0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B6E0;
            case 0x8000B6E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B6E8;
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
    // 0x8000B6C0: nop

    after_0:
L_8000B6C4:
    // 0x8000B6C4: lui         $a0, 0x800A
    ctx->r4 = S32(U32(0X800A) << 16);
    // 0x8000B6C8: lui         $a3, 0x800B
    ctx->r7 = S32(U32(0X800B) << 16);
    // 0x8000B6CC: addiu       $a3, $a3, -0x7D50
    ctx->r7 = ADD32(ctx->r7, -0X7D50);
    // 0x8000B6D0: addiu       $a0, $a0, 0x73B0
    ctx->r4 = ADD32(ctx->r4, 0X73B0);
    // 0x8000B6D4: addiu       $a1, $zero, 0x3
    ctx->r5 = ADD32(0, 0X3);
    // 0x8000B6D8: jal         0x80063A60
    ctx->r31 = 0x8000B6E0u;
    // 0x8000B6DC: addiu       $a2, $zero, 0x600
    ctx->r6 = ADD32(0, 0X600);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80063A60)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8000B6E0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8000B6E0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8000B6C4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B6C4;
            case 0x8000B6E0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B6E0;
            case 0x8000B6E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B6E8;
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
    // 0x8000B6DC: addiu       $a2, $zero, 0x600
    ctx->r6 = ADD32(0, 0X600);
    after_1:
L_8000B6E0:
    // 0x8000B6E0: jal         0x80005D48
    ctx->r31 = 0x8000B6E8u;
    // 0x8000B6E4: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    Cont_NoBlockEepromQueue(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8000B6E8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8000B6E8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8000B6C4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B6C4;
            case 0x8000B6E0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B6E0;
            case 0x8000B6E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B6E8;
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
    // 0x8000B6E4: nop

    after_2:
L_8000B6E8:
    // 0x8000B6E8: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8000B6EC: lui         $v0, 0x800B
    ctx->r2 = S32(U32(0X800B) << 16);
    // 0x8000B6F0: lbu         $v0, -0x7D31($v0)
    ctx->r2 = MEM_BU(ctx->r2, -0X7D31);
    // 0x8000B6F4: jr          $ra
    {
    gpr jr_target_8000B6F4 = ctx->r31;
    // 0x8000B6F8: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    uint32_t jr_target_vram_8000B6F4 = U32(jr_target_8000B6F4);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8000B6F4 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8000B6F4 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8000B6F4) {
    case 0x8000B6C4u: goto L_8000B6C4;
    case 0x8000B6E0u: goto L_8000B6E0;
    case 0x8000B6E8u: goto L_8000B6E8;
    default: break;
    }
    if (jr_target_vram_8000B6F4 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8000B6F4);
        return;
    }
    return;
    }
    // 0x8000B6F8: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_8140D78C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8140D7A0u: goto L_8140D7A0;
        case 0x8140D7B8u: goto L_8140D7B8;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8140D78C:
    // 0x8140D78C: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x8140D790: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8140D794: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    // 0x8140D798: jal         0x81400A78
    ctx->r31 = 0x8140D7A0u;
    // 0x8140D79C: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_81400A78(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8140D7A0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8140D7A0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8140D7A0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8140D7A0;
            case 0x8140D7B8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8140D7B8;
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
    // 0x8140D79C: addiu       $a0, $zero, 0x5
    ctx->r4 = ADD32(0, 0X5);
    after_0:
L_8140D7A0:
    // 0x8140D7A0: andi        $t6, $v0, 0xFF
    ctx->r14 = ctx->r2 & 0XFF;
    // 0x8140D7A4: lui         $a1, 0x8141
    ctx->r5 = S32(U32(RELOC_HI16(147, 0XE548)) << 16);
    // 0x8140D7A8: addu        $a1, $a1, $t6
    ctx->r5 = ADD32(ctx->r5, ctx->r14);
    // 0x8140D7AC: lbu         $a1, -0x1AB8($a1)
    ctx->r5 = MEM_BU(ctx->r5, (int16_t)RELOC_LO16(147, 0XE548));
    // 0x8140D7B0: jal         0x8140D568
    ctx->r31 = 0x8140D7B8u;
    // 0x8140D7B4: lw          $a0, 0x18($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X18);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8140D568(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8140D7B8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8140D7B8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8140D7A0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8140D7A0;
            case 0x8140D7B8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8140D7B8;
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
    // 0x8140D7B4: lw          $a0, 0x18($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X18);
    after_1:
L_8140D7B8:
    // 0x8140D7B8: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8140D7BC: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x8140D7C0: jr          $ra
    {
    gpr jr_target_8140D7C0 = ctx->r31;
    // 0x8140D7C4: nop

    uint32_t jr_target_vram_8140D7C0 = U32(jr_target_8140D7C0);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[147];
    uint32_t jr_section_offset = jr_target_vram_8140D7C0 - jr_section_base;
    if (jr_section_base != 0x81400000u && jr_section_offset < 0x0000E620u) {
    jr_target_vram_8140D7C0 = 0x81400000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8140D7C0) {
    case 0x8140D7A0u: goto L_8140D7A0;
    case 0x8140D7B8u: goto L_8140D7B8;
    default: break;
    }
    if (jr_target_vram_8140D7C0 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8140D7C0);
        return;
    }
    return;
    }
    // 0x8140D7C4: nop

;}
RECOMP_FUNC void func_8820399C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x882039C0u: goto L_882039C0;
        case 0x882039CCu: goto L_882039CC;
        case 0x882039F0u: goto L_882039F0;
        case 0x882039F8u: goto L_882039F8;
        case 0x88203A00u: goto L_88203A00;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8820399C:
    // 0x8820399C: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x882039A0: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x882039A4: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x882039A8: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x882039AC: lui         $a0, 0x8850
    ctx->r4 = S32(U32(RELOC_HI16(111, 0X7CC)) << 16);
    // 0x882039B0: sw          $a1, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r5;
    // 0x882039B4: sw          $a2, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r6;
    // 0x882039B8: jal         0x800020E0
    ctx->r31 = 0x882039C0u;
    // 0x882039BC: addiu       $a0, $a0, 0x7CC
    ctx->r4 = ADD32(ctx->r4, (int16_t)RELOC_LO16(111, 0X7CC));
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    Memmap_GetFragmentVaddr(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x882039C0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_882039C0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x882039C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039C0;
            case 0x882039CCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039CC;
            case 0x882039F0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039F0;
            case 0x882039F8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039F8;
            case 0x88203A00u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_88203A00;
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
    // 0x882039BC: addiu       $a0, $a0, 0x7CC
    ctx->r4 = ADD32(ctx->r4, (int16_t)RELOC_LO16(111, 0X7CC));
    after_0:
L_882039C0:
    // 0x882039C0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x882039C4: jalr        $v0
    ctx->r31 = 0x882039CCu;
    // 0x882039C8: addiu       $a1, $zero, 0x34
    ctx->r5 = ADD32(0, 0X34);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(ctx->r2)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x882039CCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_882039CC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x882039C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039C0;
            case 0x882039CCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039CC;
            case 0x882039F0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039F0;
            case 0x882039F8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039F8;
            case 0x88203A00u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_88203A00;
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
    // 0x882039C8: addiu       $a1, $zero, 0x34
    ctx->r5 = ADD32(0, 0X34);
    after_1:
L_882039CC:
    // 0x882039CC: lw          $v0, 0x28($sp)
    ctx->r2 = MEM_W(ctx->r29, 0X28);
    // 0x882039D0: lui         $t6, 0x8820
    ctx->r14 = S32(U32(RELOC_HI16(99, 0X3A20)) << 16);
    // 0x882039D4: addiu       $t6, $t6, 0x3A20
    ctx->r14 = ADD32(ctx->r14, (int16_t)RELOC_LO16(99, 0X3A20));
    // 0x882039D8: sw          $t6, 0x18($s0)
    MEM_W(0X18, ctx->r16) = ctx->r14;
    // 0x882039DC: lh          $t7, 0x14($v0)
    ctx->r15 = MEM_H(ctx->r2, 0X14);
    // 0x882039E0: sh          $t7, 0x14($s0)
    MEM_H(0X14, ctx->r16) = ctx->r15;
    // 0x882039E4: lh          $t8, 0x16($v0)
    ctx->r24 = MEM_H(ctx->r2, 0X16);
    // 0x882039E8: jal         0x80029080
    ctx->r31 = 0x882039F0u;
    // 0x882039EC: sh          $t8, 0x16($s0)
    MEM_H(0X16, ctx->r16) = ctx->r24;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80029080(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x882039F0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_882039F0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x882039C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039C0;
            case 0x882039CCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039CC;
            case 0x882039F0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039F0;
            case 0x882039F8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039F8;
            case 0x88203A00u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_88203A00;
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
    // 0x882039EC: sh          $t8, 0x16($s0)
    MEM_H(0X16, ctx->r16) = ctx->r24;
    after_2:
L_882039F0:
    // 0x882039F0: jal         0x80024F68
    ctx->r31 = 0x882039F8u;
    // 0x882039F4: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80024F68(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x882039F8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_882039F8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x882039C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039C0;
            case 0x882039CCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039CC;
            case 0x882039F0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039F0;
            case 0x882039F8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039F8;
            case 0x88203A00u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_88203A00;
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
    // 0x882039F4: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    after_3:
L_882039F8:
    // 0x882039F8: jal         0x8002EC08
    ctx->r31 = 0x88203A00u;
    // 0x882039FC: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8002EC08(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x88203A00u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_88203A00;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x882039C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039C0;
            case 0x882039CCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039CC;
            case 0x882039F0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039F0;
            case 0x882039F8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882039F8;
            case 0x88203A00u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_88203A00;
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
    // 0x882039FC: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    after_4:
L_88203A00:
    // 0x88203A00: sw          $v0, 0x2C($s0)
    MEM_W(0X2C, ctx->r16) = ctx->r2;
    // 0x88203A04: lw          $t9, 0x24($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X24);
    // 0x88203A08: sw          $t9, 0x30($s0)
    MEM_W(0X30, ctx->r16) = ctx->r25;
    // 0x88203A0C: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x88203A10: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x88203A14: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x88203A18: jr          $ra
    {
    gpr jr_target_88203A18 = ctx->r31;
    // 0x88203A1C: nop

    uint32_t jr_target_vram_88203A18 = U32(jr_target_88203A18);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[99];
    uint32_t jr_section_offset = jr_target_vram_88203A18 - jr_section_base;
    if (jr_section_base != 0x88200000u && jr_section_offset < 0x00024F90u) {
    jr_target_vram_88203A18 = 0x88200000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_88203A18) {
    case 0x882039C0u: goto L_882039C0;
    case 0x882039CCu: goto L_882039CC;
    case 0x882039F0u: goto L_882039F0;
    case 0x882039F8u: goto L_882039F8;
    case 0x88203A00u: goto L_88203A00;
    default: break;
    }
    if (jr_target_vram_88203A18 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_88203A18);
        return;
    }
    return;
    }
    // 0x88203A1C: nop

;}
RECOMP_FUNC void func_84355498(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x843554ACu: goto L_843554AC;
        case 0x843554C0u: goto L_843554C0;
        case 0x843554CCu: goto L_843554CC;
        case 0x843554D8u: goto L_843554D8;
        case 0x843554E4u: goto L_843554E4;
        case 0x843554ECu: goto L_843554EC;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_84355498:
    // 0x84355498: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x8435549C: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x843554A0: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x843554A4: jal         0x8140C058
    ctx->r31 = 0x843554ACu;
    // 0x843554A8: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8140C058(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x843554ACu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_843554AC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x843554ACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554AC;
            case 0x843554C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554C0;
            case 0x843554CCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554CC;
            case 0x843554D8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554D8;
            case 0x843554E4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554E4;
            case 0x843554ECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554EC;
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
    // 0x843554A8: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
L_843554AC:
    // 0x843554AC: lui         $a1, 0x3E4C
    ctx->r5 = S32(U32(0X3E4C) << 16);
    // 0x843554B0: sh          $v0, 0x26($sp)
    MEM_H(0X26, ctx->r29) = ctx->r2;
    // 0x843554B4: ori         $a1, $a1, 0xCCCD
    ctx->r5 = ctx->r5 | 0XCCCD;
    // 0x843554B8: jal         0x8140B938
    ctx->r31 = 0x843554C0u;
    // 0x843554BC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8140B938(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x843554C0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_843554C0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x843554ACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554AC;
            case 0x843554C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554C0;
            case 0x843554CCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554CC;
            case 0x843554D8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554D8;
            case 0x843554E4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554E4;
            case 0x843554ECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554EC;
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
    // 0x843554BC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_1:
L_843554C0:
    // 0x843554C0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x843554C4: jal         0x81408E90
    ctx->r31 = 0x843554CCu;
    // 0x843554C8: lui         $a1, 0x40A0
    ctx->r5 = S32(U32(0X40A0) << 16);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_81408E90(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x843554CCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_843554CC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x843554ACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554AC;
            case 0x843554C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554C0;
            case 0x843554CCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554CC;
            case 0x843554D8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554D8;
            case 0x843554E4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554E4;
            case 0x843554ECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554EC;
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
    // 0x843554C8: lui         $a1, 0x40A0
    ctx->r5 = S32(U32(0X40A0) << 16);
    after_2:
L_843554CC:
    // 0x843554CC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x843554D0: jal         0x8140D5A0
    ctx->r31 = 0x843554D8u;
    // 0x843554D4: lhu         $a1, 0x26($sp)
    ctx->r5 = MEM_HU(ctx->r29, 0X26);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8140D5A0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x843554D8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_843554D8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x843554ACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554AC;
            case 0x843554C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554C0;
            case 0x843554CCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554CC;
            case 0x843554D8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554D8;
            case 0x843554E4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554E4;
            case 0x843554ECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554EC;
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
    // 0x843554D4: lhu         $a1, 0x26($sp)
    ctx->r5 = MEM_HU(ctx->r29, 0X26);
    after_3:
L_843554D8:
    // 0x843554D8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x843554DC: jal         0x8140BC20
    ctx->r31 = 0x843554E4u;
    // 0x843554E0: addiu       $a1, $zero, 0x40
    ctx->r5 = ADD32(0, 0X40);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8140BC20(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x843554E4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_843554E4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x843554ACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554AC;
            case 0x843554C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554C0;
            case 0x843554CCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554CC;
            case 0x843554D8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554D8;
            case 0x843554E4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554E4;
            case 0x843554ECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554EC;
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
    // 0x843554E0: addiu       $a1, $zero, 0x40
    ctx->r5 = ADD32(0, 0X40);
    after_4:
L_843554E4:
    // 0x843554E4: jal         0x814081BC
    ctx->r31 = 0x843554ECu;
    // 0x843554E8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_814081BC(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x843554ECu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_843554EC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x843554ACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554AC;
            case 0x843554C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554C0;
            case 0x843554CCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554CC;
            case 0x843554D8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554D8;
            case 0x843554E4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554E4;
            case 0x843554ECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843554EC;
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
    // 0x843554E8: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_5:
L_843554EC:
    // 0x843554EC: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x843554F0: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x843554F4: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x843554F8: jr          $ra
    {
    gpr jr_target_843554F8 = ctx->r31;
    // 0x843554FC: nop

    uint32_t jr_target_vram_843554F8 = U32(jr_target_843554F8);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_843554F8 - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_843554F8 = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_843554F8) {
    case 0x843554ACu: goto L_843554AC;
    case 0x843554C0u: goto L_843554C0;
    case 0x843554CCu: goto L_843554CC;
    case 0x843554D8u: goto L_843554D8;
    case 0x843554E4u: goto L_843554E4;
    case 0x843554ECu: goto L_843554EC;
    default: break;
    }
    if (jr_target_vram_843554F8 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_843554F8);
        return;
    }
    return;
    }
    // 0x843554FC: nop

;}
RECOMP_FUNC void func_868063C4(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x868063E4u: goto L_868063E4;
        case 0x86806430u: goto L_86806430;
        case 0x86806470u: goto L_86806470;
        case 0x86806478u: goto L_86806478;
        case 0x8680648Cu: goto L_8680648C;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_868063C4:
    // 0x868063C4: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x868063C8: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x868063CC: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x868063D0: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x868063D4: lh          $a0, 0x0($a0)
    ctx->r4 = MEM_H(ctx->r4, 0X0);
    // 0x868063D8: addiu       $a1, $s0, 0xC
    ctx->r5 = ADD32(ctx->r16, 0XC);
    // 0x868063DC: jal         0x86805D50
    ctx->r31 = 0x868063E4u;
    // 0x868063E0: sw          $a1, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r5;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_86805D50(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x868063E4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_868063E4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x868063E4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_868063E4;
            case 0x86806430u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86806430;
            case 0x86806470u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86806470;
            case 0x86806478u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86806478;
            case 0x8680648Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8680648C;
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
    // 0x868063E0: sw          $a1, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r5;
    after_0:
L_868063E4:
    // 0x868063E4: lui         $t6, 0x8781
    ctx->r14 = S32(U32(RELOC_HI16(14, 0XFC94)) << 16);
    // 0x868063E8: lhu         $t6, -0x36C($t6)
    ctx->r14 = MEM_HU(ctx->r14, (int16_t)RELOC_LO16(14, 0XFC94));
    // 0x868063EC: bnel        $t6, $zero, L_86806490
    if (ctx->r14 != 0) {
        // 0x868063F0: lw          $t7, 0x20($sp)
        ctx->r15 = MEM_W(ctx->r29, 0X20);
            goto L_86806490;
    }
    goto skip_0;
    // 0x868063F0: lw          $t7, 0x20($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X20);
    skip_0:
    // 0x868063F4: lw          $t7, 0x8($s0)
    ctx->r15 = MEM_W(ctx->r16, 0X8);
    // 0x868063F8: bnel        $t7, $zero, L_86806490
    if (ctx->r15 != 0) {
        // 0x868063FC: lw          $t7, 0x20($sp)
        ctx->r15 = MEM_W(ctx->r29, 0X20);
            goto L_86806490;
    }
    goto skip_1;
    // 0x868063FC: lw          $t7, 0x20($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X20);
    skip_1:
    // 0x86806400: lhu         $t8, 0x4($s0)
    ctx->r24 = MEM_HU(ctx->r16, 0X4);
    // 0x86806404: andi        $t9, $t8, 0x1
    ctx->r25 = ctx->r24 & 0X1;
    // 0x86806408: beql        $t9, $zero, L_86806490
    if (ctx->r25 == 0) {
        // 0x8680640C: lw          $t7, 0x20($sp)
        ctx->r15 = MEM_W(ctx->r29, 0X20);
            goto L_86806490;
    }
    goto skip_2;
    // 0x8680640C: lw          $t7, 0x20($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X20);
    skip_2:
    // 0x86806410: lh          $t0, 0x2($s0)
    ctx->r8 = MEM_H(ctx->r16, 0X2);
    // 0x86806414: addiu       $t1, $t0, -0x1
    ctx->r9 = ADD32(ctx->r8, -0X1);
    // 0x86806418: sh          $t1, 0x2($s0)
    MEM_H(0X2, ctx->r16) = ctx->r9;
    // 0x8680641C: lh          $t2, 0x2($s0)
    ctx->r10 = MEM_H(ctx->r16, 0X2);
    // 0x86806420: bgtzl       $t2, L_86806490
    if (SIGNED(ctx->r10) > 0) {
        // 0x86806424: lw          $t7, 0x20($sp)
        ctx->r15 = MEM_W(ctx->r29, 0X20);
            goto L_86806490;
    }
    goto skip_3;
    // 0x86806424: lw          $t7, 0x20($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X20);
    skip_3:
    // 0x86806428: jal         0x86806388
    ctx->r31 = 0x86806430u;
    // 0x8680642C: sh          $zero, 0x2($s0)
    MEM_H(0X2, ctx->r16) = 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_86806388(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x86806430u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_86806430;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x868063E4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_868063E4;
            case 0x86806430u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86806430;
            case 0x86806470u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86806470;
            case 0x86806478u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86806478;
            case 0x8680648Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8680648C;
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
    // 0x8680642C: sh          $zero, 0x2($s0)
    MEM_H(0X2, ctx->r16) = 0;
    after_1:
L_86806430:
    // 0x86806430: beq         $v0, $zero, L_8680648C
    if (ctx->r2 == 0) {
        // 0x86806434: sw          $v0, 0x24($sp)
        MEM_W(0X24, ctx->r29) = ctx->r2;
            goto L_8680648C;
    }
    // 0x86806434: sw          $v0, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r2;
    // 0x86806438: lh          $t3, 0x6($s0)
    ctx->r11 = MEM_H(ctx->r16, 0X6);
    // 0x8680643C: lui         $v0, 0x8681
    ctx->r2 = S32(U32(RELOC_HI16(63, 0X84D0)) << 16);
    // 0x86806440: addiu       $v0, $v0, -0x7B30
    ctx->r2 = ADD32(ctx->r2, (int16_t)RELOC_LO16(63, 0X84D0));
    // 0x86806444: addiu       $t4, $t3, 0x1
    ctx->r12 = ADD32(ctx->r11, 0X1);
    // 0x86806448: sh          $t4, 0x6($s0)
    MEM_H(0X6, ctx->r16) = ctx->r12;
    // 0x8680644C: lw          $t5, 0x0($v0)
    ctx->r13 = MEM_W(ctx->r2, 0X0);
    // 0x86806450: lui         $a0, 0x5
    ctx->r4 = S32(U32(0X5) << 16);
    // 0x86806454: addiu       $t6, $zero, 0x1
    ctx->r14 = ADD32(0, 0X1);
    // 0x86806458: bne         $t5, $zero, L_86806478
    if (ctx->r13 != 0) {
        // 0x8680645C: ori         $a0, $a0, 0x3
        ctx->r4 = ctx->r4 | 0X3;
            goto L_86806478;
    }
    // 0x8680645C: ori         $a0, $a0, 0x3
    ctx->r4 = ctx->r4 | 0X3;
    // 0x86806460: sw          $t6, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r14;
    // 0x86806464: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
    // 0x86806468: jal         0x8004D9B0
    ctx->r31 = 0x86806470u;
    // 0x8680646C: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8004D9B0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x86806470u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_86806470;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x868063E4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_868063E4;
            case 0x86806430u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86806430;
            case 0x86806470u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86806470;
            case 0x86806478u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86806478;
            case 0x8680648Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8680648C;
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
    // 0x8680646C: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    after_2:
L_86806470:
    // 0x86806470: jal         0x8004B1CC
    ctx->r31 = 0x86806478u;
    // 0x86806474: addiu       $a0, $zero, 0x17
    ctx->r4 = ADD32(0, 0X17);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8004B1CC(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x86806478u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_86806478;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x868063E4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_868063E4;
            case 0x86806430u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86806430;
            case 0x86806470u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86806470;
            case 0x86806478u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86806478;
            case 0x8680648Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8680648C;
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
    // 0x86806474: addiu       $a0, $zero, 0x17
    ctx->r4 = ADD32(0, 0X17);
    after_3:
L_86806478:
    // 0x86806478: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x8680647C: lw          $a1, 0x24($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X24);
    // 0x86806480: addiu       $a2, $zero, -0x1
    ctx->r6 = ADD32(0, -0X1);
    // 0x86806484: jal         0x868061E8
    ctx->r31 = 0x8680648Cu;
    // 0x86806488: or          $a3, $s0, $zero
    ctx->r7 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_868061E8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8680648Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8680648C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x868063E4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_868063E4;
            case 0x86806430u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86806430;
            case 0x86806470u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86806470;
            case 0x86806478u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86806478;
            case 0x8680648Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8680648C;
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
    // 0x86806488: or          $a3, $s0, $zero
    ctx->r7 = ctx->r16 | 0;
    after_4:
L_8680648C:
    // 0x8680648C: lw          $t7, 0x20($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X20);
L_86806490:
    // 0x86806490: lw          $t9, 0x0($t7)
    ctx->r25 = MEM_W(ctx->r15, 0X0);
    // 0x86806494: sw          $t9, 0x3C($s0)
    MEM_W(0X3C, ctx->r16) = ctx->r25;
    // 0x86806498: lw          $t8, 0x4($t7)
    ctx->r24 = MEM_W(ctx->r15, 0X4);
    // 0x8680649C: sw          $t8, 0x40($s0)
    MEM_W(0X40, ctx->r16) = ctx->r24;
    // 0x868064A0: lw          $t9, 0x8($t7)
    ctx->r25 = MEM_W(ctx->r15, 0X8);
    // 0x868064A4: sw          $t9, 0x44($s0)
    MEM_W(0X44, ctx->r16) = ctx->r25;
    // 0x868064A8: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x868064AC: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x868064B0: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x868064B4: jr          $ra
    {
    gpr jr_target_868064B4 = ctx->r31;
    // 0x868064B8: nop

    uint32_t jr_target_vram_868064B4 = U32(jr_target_868064B4);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[63];
    uint32_t jr_section_offset = jr_target_vram_868064B4 - jr_section_base;
    if (jr_section_base != 0x86800000u && jr_section_offset < 0x00007500u) {
    jr_target_vram_868064B4 = 0x86800000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_868064B4) {
    case 0x868063E4u: goto L_868063E4;
    case 0x86806430u: goto L_86806430;
    case 0x86806470u: goto L_86806470;
    case 0x86806478u: goto L_86806478;
    case 0x8680648Cu: goto L_8680648C;
    case 0x86806490u: goto L_86806490;
    default: break;
    }
    if (jr_target_vram_868064B4 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_868064B4);
        return;
    }
    return;
    }
    // 0x868064B8: nop

;}
RECOMP_FUNC void func_84204934(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x84204A10u: goto L_84204A10;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_84204934:
    // 0x84204934: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x84204938: sw          $a0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r4;
    // 0x8420493C: mtc1        $a1, $f14
    ctx->f14.u32l = ctx->r5;
    // 0x84204940: lh          $a1, 0x2A($sp)
    ctx->r5 = MEM_H(ctx->r29, 0X2A);
    // 0x84204944: lui         $t6, 0x8424
    ctx->r14 = S32(U32(RELOC_HI16(255, 0X3E568)) << 16);
    // 0x84204948: lh          $t6, -0x1A98($t6)
    ctx->r14 = MEM_H(ctx->r14, (int16_t)RELOC_LO16(255, 0X3E568));
    // 0x8420494C: sll         $t9, $a1, 3
    ctx->r25 = S32(ctx->r5 << 3);
    // 0x84204950: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x84204954: bne         $a1, $t6, L_8420496C
    if (ctx->r5 != ctx->r14) {
        // 0x84204958: subu        $t9, $t9, $a1
        ctx->r25 = SUB32(ctx->r25, ctx->r5);
            goto L_8420496C;
    }
    // 0x84204958: subu        $t9, $t9, $a1
    ctx->r25 = SUB32(ctx->r25, ctx->r5);
    // 0x8420495C: lui         $at, 0x8421
    ctx->r1 = S32(U32(RELOC_HI16(255, 0X11918)) << 16);
    // 0x84204960: lwc1        $f12, 0x1918($at)
    ctx->f12.u32l = MEM_W(ctx->r1, (int16_t)RELOC_LO16(255, 0X11918));
    // 0x84204964: b           L_84204978
    // 0x84204968: addiu       $a2, $zero, 0x3000
        ctx->r6 = ADD32(0, 0X3000);
            goto L_84204978;
    // 0x84204968: addiu       $a2, $zero, 0x3000
    ctx->r6 = ADD32(0, 0X3000);
L_8420496C:
    // 0x8420496C: lui         $at, 0x8421
    ctx->r1 = S32(U32(RELOC_HI16(255, 0X1191C)) << 16);
    // 0x84204970: lwc1        $f12, 0x191C($at)
    ctx->f12.u32l = MEM_W(ctx->r1, (int16_t)RELOC_LO16(255, 0X1191C));
    // 0x84204974: addiu       $a2, $zero, 0x2000
    ctx->r6 = ADD32(0, 0X2000);
L_84204978:
    // 0x84204978: lui         $t0, 0x8421
    ctx->r8 = S32(U32(RELOC_HI16(255, 0X10DA0)) << 16);
    // 0x8420497C: addiu       $t0, $t0, 0xDA0
    ctx->r8 = ADD32(ctx->r8, (int16_t)RELOC_LO16(255, 0X10DA0));
    // 0x84204980: sll         $t9, $t9, 1
    ctx->r25 = S32(ctx->r25 << 1);
    // 0x84204984: addu        $a0, $t9, $t0
    ctx->r4 = ADD32(ctx->r25, ctx->r8);
    // 0x84204988: lhu         $v1, 0xA($a0)
    ctx->r3 = MEM_HU(ctx->r4, 0XA);
    // 0x8420498C: lui         $at, 0x3F80
    ctx->r1 = S32(U32(0X3F80) << 16);
    // 0x84204990: mtc1        $at, $f16
    ctx->f16.u32l = ctx->r1;
    // 0x84204994: sra         $v1, $v1, 4
    ctx->r3 = S32(SIGNED(ctx->r3) >> 4);
    // 0x84204998: sll         $v1, $v1, 2
    ctx->r3 = S32(ctx->r3 << 2);
    // 0x8420499C: lui         $at, 0x8007
    ctx->r1 = S32(U32(0X8007) << 16);
    // 0x842049A0: addu        $at, $at, $v1
    ctx->r1 = ADD32(ctx->r1, ctx->r3);
    // 0x842049A4: lwc1        $f4, -0x6810($at)
    ctx->f4.u32l = MEM_W(ctx->r1, -0X6810);
    // 0x842049A8: sll         $t7, $a1, 2
    ctx->r15 = S32(ctx->r5 << 2);
    // 0x842049AC: subu        $t7, $t7, $a1
    ctx->r15 = SUB32(ctx->r15, ctx->r5);
    // 0x842049B0: mul.s       $f6, $f4, $f12
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f6.fl = MUL_S(ctx->f4.fl, ctx->f12.fl);
    // 0x842049B4: sll         $t7, $t7, 2
    ctx->r15 = S32(ctx->r15 << 2);
    // 0x842049B8: subu        $t7, $t7, $a1
    ctx->r15 = SUB32(ctx->r15, ctx->r5);
    // 0x842049BC: sll         $t7, $t7, 2
    ctx->r15 = S32(ctx->r15 << 2);
    // 0x842049C0: addu        $t7, $t7, $a1
    ctx->r15 = ADD32(ctx->r15, ctx->r5);
    // 0x842049C4: lui         $t8, 0x8424
    ctx->r24 = S32(U32(RELOC_HI16(255, 0X3D408)) << 16);
    // 0x842049C8: addiu       $t8, $t8, -0x2BF8
    ctx->r24 = ADD32(ctx->r24, (int16_t)RELOC_LO16(255, 0X3D408));
    // 0x842049CC: add.s       $f8, $f6, $f16
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f8.fl = ctx->f6.fl + ctx->f16.fl;
    // 0x842049D0: sll         $t7, $t7, 3
    ctx->r15 = S32(ctx->r15 << 3);
    // 0x842049D4: addu        $v0, $t7, $t8
    ctx->r2 = ADD32(ctx->r15, ctx->r24);
    // 0x842049D8: lui         $at, 0x8007
    ctx->r1 = S32(U32(0X8007) << 16);
    // 0x842049DC: mul.s       $f0, $f8, $f14
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f0.fl = MUL_S(ctx->f8.fl, ctx->f14.fl);
    // 0x842049E0: addu        $at, $at, $v1
    ctx->r1 = ADD32(ctx->r1, ctx->r3);
    // 0x842049E4: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    // 0x842049E8: sh          $a2, 0x26($sp)
    MEM_H(0X26, ctx->r29) = ctx->r6;
    // 0x842049EC: swc1        $f0, 0x30($v0)
    MEM_W(0X30, ctx->r2) = ctx->f0.u32l;
    // 0x842049F0: lwc1        $f10, -0x5810($at)
    ctx->f10.u32l = MEM_W(ctx->r1, -0X5810);
    // 0x842049F4: swc1        $f0, 0x8A0($v0)
    MEM_W(0X8A0, ctx->r2) = ctx->f0.u32l;
    // 0x842049F8: mul.s       $f18, $f10, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
    // 0x842049FC: add.s       $f4, $f18, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f4.fl = ctx->f18.fl + ctx->f16.fl;
    // 0x84204A00: mul.s       $f2, $f4, $f14
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f2.fl = MUL_S(ctx->f4.fl, ctx->f14.fl);
    // 0x84204A04: swc1        $f2, 0x34($v0)
    MEM_W(0X34, ctx->r2) = ctx->f2.u32l;
    // 0x84204A08: jal         0x8000A4D4
    ctx->r31 = 0x84204A10u;
    // 0x84204A0C: swc1        $f2, 0x8A4($v0)
    MEM_W(0X8A4, ctx->r2) = ctx->f2.u32l;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    MathUtil_Random16(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84204A10u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84204A10;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84204A10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84204A10;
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
    // 0x84204A0C: swc1        $f2, 0x8A4($v0)
    MEM_W(0X8A4, ctx->r2) = ctx->f2.u32l;
    after_0:
L_84204A10:
    // 0x84204A10: lw          $a0, 0x18($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X18);
    // 0x84204A14: lh          $a2, 0x26($sp)
    ctx->r6 = MEM_H(ctx->r29, 0X26);
    // 0x84204A18: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x84204A1C: lh          $t1, 0xA($a0)
    ctx->r9 = MEM_H(ctx->r4, 0XA);
    // 0x84204A20: andi        $t3, $v0, 0xF
    ctx->r11 = ctx->r2 & 0XF;
    // 0x84204A24: sll         $t4, $t3, 4
    ctx->r12 = S32(ctx->r11 << 4);
    // 0x84204A28: addu        $t2, $t1, $a2
    ctx->r10 = ADD32(ctx->r9, ctx->r6);
    // 0x84204A2C: addu        $t5, $t2, $t4
    ctx->r13 = ADD32(ctx->r10, ctx->r12);
    // 0x84204A30: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x84204A34: jr          $ra
    {
    gpr jr_target_84204A34 = ctx->r31;
    // 0x84204A38: sh          $t5, 0xA($a0)
    MEM_H(0XA, ctx->r4) = ctx->r13;
    uint32_t jr_target_vram_84204A34 = U32(jr_target_84204A34);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[255];
    uint32_t jr_section_offset = jr_target_vram_84204A34 - jr_section_base;
    if (jr_section_base != 0x84200000u && jr_section_offset < 0x00011B30u) {
    jr_target_vram_84204A34 = 0x84200000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_84204A34) {
    case 0x8420496Cu: goto L_8420496C;
    case 0x84204978u: goto L_84204978;
    case 0x84204A10u: goto L_84204A10;
    default: break;
    }
    if (jr_target_vram_84204A34 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_84204A34);
        return;
    }
    return;
    }
    // 0x84204A38: sh          $t5, 0xA($a0)
    MEM_H(0XA, ctx->r4) = ctx->r13;
;}
RECOMP_FUNC void func_83801190(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x838011B0u: goto L_838011B0;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_83801190:
    // 0x83801190: lui         $t6, 0x8380
    ctx->r14 = S32(U32(RELOC_HI16(199, 0X67D8)) << 16);
    // 0x83801194: lw          $t6, 0x67D8($t6)
    ctx->r14 = MEM_W(ctx->r14, (int16_t)RELOC_LO16(199, 0X67D8));
    // 0x83801198: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x8380119C: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x838011A0: bne         $t6, $zero, L_83801238
    if (ctx->r14 != 0) {
        // 0x838011A4: or          $v0, $zero, $zero
        ctx->r2 = 0 | 0;
            goto L_83801238;
    }
    // 0x838011A4: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    // 0x838011A8: jal         0x8380101C
    ctx->r31 = 0x838011B0u;
    // 0x838011AC: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8380101C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x838011B0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_838011B0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x838011B0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_838011B0;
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
    // 0x838011AC: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    after_0:
L_838011B0:
    // 0x838011B0: lw          $a0, 0x18($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X18);
    // 0x838011B4: lui         $v1, 0x8380
    ctx->r3 = S32(U32(RELOC_HI16(199, 0X67E0)) << 16);
    // 0x838011B8: addiu       $v1, $v1, 0x67E0
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(199, 0X67E0));
    // 0x838011BC: bgez        $a0, L_8380121C
    if (SIGNED(ctx->r4) >= 0) {
        // 0x838011C0: addiu       $t1, $zero, 0x1
        ctx->r9 = ADD32(0, 0X1);
            goto L_8380121C;
    }
    // 0x838011C0: addiu       $t1, $zero, 0x1
    ctx->r9 = ADD32(0, 0X1);
    // 0x838011C4: lui         $v1, 0x8380
    ctx->r3 = S32(U32(RELOC_HI16(199, 0X67E0)) << 16);
    // 0x838011C8: addiu       $v1, $v1, 0x67E0
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(199, 0X67E0));
    // 0x838011CC: slti        $at, $zero, 0x5
    ctx->r1 = SIGNED(0) < 0X5 ? 1 : 0;
    // 0x838011D0: sw          $zero, 0x0($v1)
    MEM_W(0X0, ctx->r3) = 0;
    // 0x838011D4: beq         $at, $zero, L_83801220
    if (ctx->r1 == 0) {
        // 0x838011D8: or          $v0, $zero, $zero
        ctx->r2 = 0 | 0;
            goto L_83801220;
    }
    // 0x838011D8: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    // 0x838011DC: lui         $a0, 0x8380
    ctx->r4 = S32(U32(RELOC_HI16(199, 0X548C)) << 16);
    // 0x838011E0: addiu       $a0, $a0, 0x548C
    ctx->r4 = ADD32(ctx->r4, (int16_t)RELOC_LO16(199, 0X548C));
    // 0x838011E4: addiu       $a1, $zero, 0xE
    ctx->r5 = ADD32(0, 0XE);
L_838011E8:
    // 0x838011E8: multu       $v0, $a1
    result = U64(U32(ctx->r2)) * U64(U32(ctx->r5)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x838011EC: addiu       $t0, $v0, 0x1
    ctx->r8 = ADD32(ctx->r2, 0X1);
    // 0x838011F0: or          $v0, $t0, $zero
    ctx->r2 = ctx->r8 | 0;
    // 0x838011F4: slti        $at, $t0, 0x5
    ctx->r1 = SIGNED(ctx->r8) < 0X5 ? 1 : 0;
    // 0x838011F8: mflo        $t7
    ctx->r15 = lo;
    // 0x838011FC: addu        $t8, $a0, $t7
    ctx->r24 = ADD32(ctx->r4, ctx->r15);
    // 0x83801200: lbu         $t9, 0x0($t8)
    ctx->r25 = MEM_BU(ctx->r24, 0X0);
    // 0x83801204: bne         $t9, $zero, L_83801220
    if (ctx->r25 != 0) {
        // 0x83801208: nop
    
            goto L_83801220;
    }
    // 0x83801208: nop

    // 0x8380120C: bne         $at, $zero, L_838011E8
    if (ctx->r1 != 0) {
        // 0x83801210: sw          $t0, 0x0($v1)
        MEM_W(0X0, ctx->r3) = ctx->r8;
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8380120Cu)
            goto L_838011E8;
    }
    // 0x83801210: sw          $t0, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r8;
    // 0x83801214: b           L_83801220
    // 0x83801218: nop
    
            goto L_83801220;
    // 0x83801218: nop

L_8380121C:
    // 0x8380121C: sw          $a0, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r4;
L_83801220:
    // 0x83801220: lui         $at, 0x8380
    ctx->r1 = S32(U32(RELOC_HI16(199, 0X67D8)) << 16);
    // 0x83801224: sw          $t1, 0x67D8($at)
    MEM_W((int16_t)RELOC_LO16(199, 0X67D8), ctx->r1) = ctx->r9;
    // 0x83801228: lui         $at, 0x8380
    ctx->r1 = S32(U32(RELOC_HI16(199, 0X67DC)) << 16);
    // 0x8380122C: sw          $zero, 0x67DC($at)
    MEM_W((int16_t)RELOC_LO16(199, 0X67DC), ctx->r1) = 0;
    // 0x83801230: b           L_83801238
    // 0x83801234: addiu       $v0, $zero, 0x1
        ctx->r2 = ADD32(0, 0X1);
            goto L_83801238;
    // 0x83801234: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_83801238:
    // 0x83801238: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8380123C: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x83801240: jr          $ra
    {
    gpr jr_target_83801240 = ctx->r31;
    // 0x83801244: nop

    uint32_t jr_target_vram_83801240 = U32(jr_target_83801240);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[199];
    uint32_t jr_section_offset = jr_target_vram_83801240 - jr_section_base;
    if (jr_section_base != 0x83800000u && jr_section_offset < 0x00005650u) {
    jr_target_vram_83801240 = 0x83800000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_83801240) {
    case 0x838011B0u: goto L_838011B0;
    case 0x838011E8u: goto L_838011E8;
    case 0x8380121Cu: goto L_8380121C;
    case 0x83801220u: goto L_83801220;
    case 0x83801238u: goto L_83801238;
    default: break;
    }
    if (jr_target_vram_83801240 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_83801240);
        return;
    }
    return;
    }
    // 0x83801244: nop

;}
RECOMP_FUNC void func_800049D4(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x80004A00u: goto L_80004A00;
        case 0x80004A08u: goto L_80004A08;
        case 0x80004A54u: goto L_80004A54;
        case 0x80004A64u: goto L_80004A64;
        case 0x80004A74u: goto L_80004A74;
        case 0x80004A8Cu: goto L_80004A8C;
        case 0x80004A94u: goto L_80004A94;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_800049D4:
    // 0x800049D4: addiu       $sp, $sp, -0x30
    ctx->r29 = ADD32(ctx->r29, -0X30);
    // 0x800049D8: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x800049DC: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x800049E0: lhu         $v0, 0x1C($a0)
    ctx->r2 = MEM_HU(ctx->r4, 0X1C);
    // 0x800049E4: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x800049E8: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x800049EC: bne         $v0, $at, L_80004A18
    if (ctx->r2 != ctx->r1) {
        // 0x800049F0: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_80004A18;
    }
    // 0x800049F0: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x800049F4: addiu       $a0, $a0, 0x20
    ctx->r4 = ADD32(ctx->r4, 0X20);
    // 0x800049F8: jal         0x8005712C
    ctx->r31 = 0x80004A00u;
    // 0x800049FC: sw          $a0, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005712C)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80004A00u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80004A00;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80004A00u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A00;
            case 0x80004A08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A08;
            case 0x80004A54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A54;
            case 0x80004A64u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A64;
            case 0x80004A74u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A74;
            case 0x80004A8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A8C;
            case 0x80004A94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A94;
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
    // 0x800049FC: sw          $a0, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r4;
    after_0:
L_80004A00:
    // 0x80004A00: jal         0x800572BC
    ctx->r31 = 0x80004A08u;
    // 0x80004A04: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800572BC)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80004A08u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80004A08;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80004A00u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A00;
            case 0x80004A08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A08;
            case 0x80004A54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A54;
            case 0x80004A64u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A64;
            case 0x80004A74u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A74;
            case 0x80004A8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A8C;
            case 0x80004A94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A94;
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
    // 0x80004A04: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    after_1:
L_80004A08:
    // 0x80004A08: addiu       $t6, $zero, 0x1
    ctx->r14 = ADD32(0, 0X1);
    // 0x80004A0C: sh          $t6, 0x1C($s0)
    MEM_H(0X1C, ctx->r16) = ctx->r14;
    // 0x80004A10: b           L_80004AA0
    // 0x80004A14: addiu       $v1, $zero, 0x1
        ctx->r3 = ADD32(0, 0X1);
            goto L_80004AA0;
    // 0x80004A14: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_80004A18:
    // 0x80004A18: bnel        $v0, $zero, L_80004AA4
    if (ctx->r2 != 0) {
        // 0x80004A1C: lw          $ra, 0x1C($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X1C);
            goto L_80004AA4;
    }
    goto skip_0;
    // 0x80004A1C: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    skip_0:
    // 0x80004A20: lw          $v0, 0x20($s0)
    ctx->r2 = MEM_W(ctx->r16, 0X20);
    // 0x80004A24: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x80004A28: addiu       $v1, $zero, 0x2
    ctx->r3 = ADD32(0, 0X2);
    // 0x80004A2C: beq         $v0, $at, L_80004A5C
    if (ctx->r2 == ctx->r1) {
        // 0x80004A30: nop
    
            goto L_80004A5C;
    }
    // 0x80004A30: nop

    // 0x80004A34: beq         $v0, $v1, L_80004A4C
    if (ctx->r2 == ctx->r3) {
        // 0x80004A38: addiu       $at, $zero, 0x4
        ctx->r1 = ADD32(0, 0X4);
            goto L_80004A4C;
    }
    // 0x80004A38: addiu       $at, $zero, 0x4
    ctx->r1 = ADD32(0, 0X4);
    // 0x80004A3C: beql        $v0, $at, L_80004A80
    if (ctx->r2 == ctx->r1) {
        // 0x80004A40: sh          $v1, 0x1E($s0)
        MEM_H(0X1E, ctx->r16) = ctx->r3;
            goto L_80004A80;
    }
    goto skip_1;
    // 0x80004A40: sh          $v1, 0x1E($s0)
    MEM_H(0X1E, ctx->r16) = ctx->r3;
    skip_1:
    // 0x80004A44: b           L_80004A84
    // 0x80004A48: addiu       $a0, $s0, 0x20
        ctx->r4 = ADD32(ctx->r16, 0X20);
            goto L_80004A84;
    // 0x80004A48: addiu       $a0, $s0, 0x20
    ctx->r4 = ADD32(ctx->r16, 0X20);
L_80004A4C:
    // 0x80004A4C: jal         0x8000932C
    ctx->r31 = 0x80004A54u;
    // 0x80004A50: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    profiler_log_vblank_time(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80004A54u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80004A54;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80004A00u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A00;
            case 0x80004A08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A08;
            case 0x80004A54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A54;
            case 0x80004A64u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A64;
            case 0x80004A74u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A74;
            case 0x80004A8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A8C;
            case 0x80004A94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A94;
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
    // 0x80004A50: nop

    after_2:
L_80004A54:
    // 0x80004A54: b           L_80004A84
    // 0x80004A58: addiu       $a0, $s0, 0x20
        ctx->r4 = ADD32(ctx->r16, 0X20);
            goto L_80004A84;
    // 0x80004A58: addiu       $a0, $s0, 0x20
    ctx->r4 = ADD32(ctx->r16, 0X20);
L_80004A5C:
    // 0x80004A5C: jal         0x80009288
    ctx->r31 = 0x80004A64u;
    // 0x80004A60: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    profiler_log_gfx_time(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80004A64u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80004A64;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80004A00u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A00;
            case 0x80004A08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A08;
            case 0x80004A54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A54;
            case 0x80004A64u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A64;
            case 0x80004A74u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A74;
            case 0x80004A8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A8C;
            case 0x80004A94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A94;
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
    // 0x80004A60: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    after_3:
L_80004A64:
    // 0x80004A64: addiu       $t7, $zero, 0x1
    ctx->r15 = ADD32(0, 0X1);
    // 0x80004A68: sh          $t7, 0x1E($s0)
    MEM_H(0X1E, ctx->r16) = ctx->r15;
    // 0x80004A6C: jal         0x800624D0
    ctx->r31 = 0x80004A74u;
    // 0x80004A70: addiu       $a0, $zero, 0x3C0
    ctx->r4 = ADD32(0, 0X3C0);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800624D0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80004A74u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80004A74;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80004A00u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A00;
            case 0x80004A08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A08;
            case 0x80004A54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A54;
            case 0x80004A64u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A64;
            case 0x80004A74u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A74;
            case 0x80004A8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A8C;
            case 0x80004A94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A94;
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
    // 0x80004A70: addiu       $a0, $zero, 0x3C0
    ctx->r4 = ADD32(0, 0X3C0);
    after_4:
L_80004A74:
    // 0x80004A74: b           L_80004A84
    // 0x80004A78: addiu       $a0, $s0, 0x20
        ctx->r4 = ADD32(ctx->r16, 0X20);
            goto L_80004A84;
    // 0x80004A78: addiu       $a0, $s0, 0x20
    ctx->r4 = ADD32(ctx->r16, 0X20);
    // 0x80004A7C: sh          $v1, 0x1E($s0)
    MEM_H(0X1E, ctx->r16) = ctx->r3;
L_80004A80:
    // 0x80004A80: addiu       $a0, $s0, 0x20
    ctx->r4 = ADD32(ctx->r16, 0X20);
L_80004A84:
    // 0x80004A84: jal         0x8005712C
    ctx->r31 = 0x80004A8Cu;
    // 0x80004A88: sw          $a0, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005712C)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80004A8Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80004A8C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80004A00u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A00;
            case 0x80004A08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A08;
            case 0x80004A54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A54;
            case 0x80004A64u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A64;
            case 0x80004A74u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A74;
            case 0x80004A8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A8C;
            case 0x80004A94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A94;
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
    // 0x80004A88: sw          $a0, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r4;
    after_5:
L_80004A8C:
    // 0x80004A8C: jal         0x800572BC
    ctx->r31 = 0x80004A94u;
    // 0x80004A90: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800572BC)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80004A94u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80004A94;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80004A00u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A00;
            case 0x80004A08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A08;
            case 0x80004A54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A54;
            case 0x80004A64u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A64;
            case 0x80004A74u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A74;
            case 0x80004A8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A8C;
            case 0x80004A94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80004A94;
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
        goto after_6;
    // 0x80004A90: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    after_6:
L_80004A94:
    // 0x80004A94: addiu       $t8, $zero, 0x1
    ctx->r24 = ADD32(0, 0X1);
    // 0x80004A98: sh          $t8, 0x1C($s0)
    MEM_H(0X1C, ctx->r16) = ctx->r24;
    // 0x80004A9C: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_80004AA0:
    // 0x80004AA0: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
L_80004AA4:
    // 0x80004AA4: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80004AA8: addiu       $sp, $sp, 0x30
    ctx->r29 = ADD32(ctx->r29, 0X30);
    // 0x80004AAC: jr          $ra
    {
    gpr jr_target_80004AAC = ctx->r31;
    // 0x80004AB0: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_80004AAC = U32(jr_target_80004AAC);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80004AAC - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80004AAC = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80004AAC) {
    case 0x80004A00u: goto L_80004A00;
    case 0x80004A08u: goto L_80004A08;
    case 0x80004A18u: goto L_80004A18;
    case 0x80004A4Cu: goto L_80004A4C;
    case 0x80004A54u: goto L_80004A54;
    case 0x80004A5Cu: goto L_80004A5C;
    case 0x80004A64u: goto L_80004A64;
    case 0x80004A74u: goto L_80004A74;
    case 0x80004A80u: goto L_80004A80;
    case 0x80004A84u: goto L_80004A84;
    case 0x80004A8Cu: goto L_80004A8C;
    case 0x80004A94u: goto L_80004A94;
    case 0x80004AA0u: goto L_80004AA0;
    case 0x80004AA4u: goto L_80004AA4;
    default: break;
    }
    if (jr_target_vram_80004AAC != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80004AAC);
        return;
    }
    return;
    }
    // 0x80004AB0: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void func_84358FF8(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_84358FF8:
    // 0x84358FF8: jr          $ra
    {
    gpr jr_target_84358FF8 = ctx->r31;
    // 0x84358FFC: nop

    uint32_t jr_target_vram_84358FF8 = U32(jr_target_84358FF8);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_84358FF8 - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_84358FF8 = 0x84300000u + jr_section_offset;
    }
    }
    if (jr_target_vram_84358FF8 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_84358FF8);
        return;
    }
    return;
    }
    // 0x84358FFC: nop

;}
RECOMP_FUNC void func_88316F68(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_88316F68:
    // 0x88316F68: lw          $t6, 0x8($a0)
    ctx->r14 = MEM_W(ctx->r4, 0X8);
    // 0x88316F6C: lw          $t7, 0x8($a1)
    ctx->r15 = MEM_W(ctx->r5, 0X8);
    // 0x88316F70: subu        $v0, $t6, $t7
    ctx->r2 = SUB32(ctx->r14, ctx->r15);
    // 0x88316F74: beql        $v0, $zero, L_88316F88
    if (ctx->r2 == 0) {
        // 0x88316F78: lw          $t8, 0xC($a0)
        ctx->r24 = MEM_W(ctx->r4, 0XC);
            goto L_88316F88;
    }
    goto skip_0;
    // 0x88316F78: lw          $t8, 0xC($a0)
    ctx->r24 = MEM_W(ctx->r4, 0XC);
    skip_0:
    // 0x88316F7C: jr          $ra
    {
    gpr jr_target_88316F7C = ctx->r31;
    // 0x88316F80: nop

    uint32_t jr_target_vram_88316F7C = U32(jr_target_88316F7C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[103];
    uint32_t jr_section_offset = jr_target_vram_88316F7C - jr_section_base;
    if (jr_section_base != 0x88300000u && jr_section_offset < 0x0001A4C0u) {
    jr_target_vram_88316F7C = 0x88300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_88316F7C) {
    case 0x88316F88u: goto L_88316F88;
    default: break;
    }
    if (jr_target_vram_88316F7C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_88316F7C);
        return;
    }
    return;
    }
    // 0x88316F80: nop

    // 0x88316F84: lw          $t8, 0xC($a0)
    ctx->r24 = MEM_W(ctx->r4, 0XC);
L_88316F88:
    // 0x88316F88: lw          $t9, 0xC($a1)
    ctx->r25 = MEM_W(ctx->r5, 0XC);
    // 0x88316F8C: subu        $v1, $t8, $t9
    ctx->r3 = SUB32(ctx->r24, ctx->r25);
    // 0x88316F90: jr          $ra
    {
    gpr jr_target_88316F90 = ctx->r31;
    // 0x88316F94: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_88316F90 = U32(jr_target_88316F90);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[103];
    uint32_t jr_section_offset = jr_target_vram_88316F90 - jr_section_base;
    if (jr_section_base != 0x88300000u && jr_section_offset < 0x0001A4C0u) {
    jr_target_vram_88316F90 = 0x88300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_88316F90) {
    case 0x88316F88u: goto L_88316F88;
    default: break;
    }
    if (jr_target_vram_88316F90 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_88316F90);
        return;
    }
    return;
    }
    // 0x88316F94: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void func_8002AF38(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8002AF4Cu: goto L_8002AF4C;
        case 0x8002AF84u: goto L_8002AF84;
        case 0x8002AFB8u: goto L_8002AFB8;
        case 0x8002AFC4u: goto L_8002AFC4;
        case 0x8002AFF0u: goto L_8002AFF0;
        case 0x8002B02Cu: goto L_8002B02C;
        case 0x8002B038u: goto L_8002B038;
        case 0x8002B058u: goto L_8002B058;
        case 0x8002B064u: goto L_8002B064;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8002AF38:
    // 0x8002AF38: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x8002AF3C: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x8002AF40: lui         $a0, 0x4556
    ctx->r4 = S32(U32(0X4556) << 16);
    // 0x8002AF44: jal         0x80002784
    ctx->r31 = 0x8002AF4Cu;
    // 0x8002AF48: ori         $a0, $a0, 0x4E54
    ctx->r4 = ctx->r4 | 0X4E54;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    main_pool_push_state(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8002AF4Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8002AF4C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8002AF4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AF4C;
            case 0x8002AF84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AF84;
            case 0x8002AFB8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFB8;
            case 0x8002AFC4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFC4;
            case 0x8002AFF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFF0;
            case 0x8002B02Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B02C;
            case 0x8002B038u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B038;
            case 0x8002B058u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B058;
            case 0x8002B064u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B064;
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
    // 0x8002AF48: ori         $a0, $a0, 0x4E54
    ctx->r4 = ctx->r4 | 0X4E54;
    after_0:
L_8002AF4C:
    // 0x8002AF4C: lui         $a0, 0x84B0
    ctx->r4 = S32(U32(0X84B0) << 16);
    // 0x8002AF50: addiu       $a0, $a0, 0x0
    ctx->r4 = ADD32(ctx->r4, 0X0);
    // 0x8002AF54: lui         $at, 0xFF0
    ctx->r1 = S32(U32(0XFF0) << 16);
    // 0x8002AF58: and         $a0, $a0, $at
    ctx->r4 = ctx->r4 & ctx->r1;
    // 0x8002AF5C: srl         $a0, $a0, 20
    ctx->r4 = S32(U32(ctx->r4) >> 20);
    // 0x8002AF60: addiu       $a0, $a0, -0x10
    ctx->r4 = ADD32(ctx->r4, -0X10);
    // 0x8002AF64: lui         $a1, 0x39
    ctx->r5 = S32(U32(0X39) << 16);
    // 0x8002AF68: lui         $a2, 0x3B
    ctx->r6 = S32(U32(0X3B) << 16);
    // 0x8002AF6C: addiu       $a2, $a2, -0x11B0
    ctx->r6 = ADD32(ctx->r6, -0X11B0);
    // 0x8002AF70: addiu       $a1, $a1, 0x4100
    ctx->r5 = ADD32(ctx->r5, 0X4100);
    // 0x8002AF74: sw          $a0, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r4;
    // 0x8002AF78: or          $a3, $zero, $zero
    ctx->r7 = 0 | 0;
    // 0x8002AF7C: jal         0x80029008
    ctx->r31 = 0x8002AF84u;
    // 0x8002AF80: sw          $zero, 0x10($sp)
    MEM_W(0X10, ctx->r29) = 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80029008(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8002AF84u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8002AF84;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8002AF4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AF4C;
            case 0x8002AF84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AF84;
            case 0x8002AFB8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFB8;
            case 0x8002AFC4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFC4;
            case 0x8002AFF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFF0;
            case 0x8002B02Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B02C;
            case 0x8002B038u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B038;
            case 0x8002B058u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B058;
            case 0x8002B064u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B064;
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
    // 0x8002AF80: sw          $zero, 0x10($sp)
    MEM_W(0X10, ctx->r29) = 0;
    after_1:
L_8002AF84:
    // 0x8002AF84: lui         $a0, 0x8480
    ctx->r4 = S32(U32(0X8480) << 16);
    // 0x8002AF88: addiu       $a0, $a0, 0x0
    ctx->r4 = ADD32(ctx->r4, 0X0);
    // 0x8002AF8C: lui         $at, 0xFF0
    ctx->r1 = S32(U32(0XFF0) << 16);
    // 0x8002AF90: and         $a0, $a0, $at
    ctx->r4 = ctx->r4 & ctx->r1;
    // 0x8002AF94: srl         $a0, $a0, 20
    ctx->r4 = S32(U32(ctx->r4) >> 20);
    // 0x8002AF98: lui         $a1, 0x3B
    ctx->r5 = S32(U32(0X3B) << 16);
    // 0x8002AF9C: lui         $a2, 0x3B
    ctx->r6 = S32(U32(0X3B) << 16);
    // 0x8002AFA0: addiu       $a2, $a2, 0x2AE0
    ctx->r6 = ADD32(ctx->r6, 0X2AE0);
    // 0x8002AFA4: addiu       $a1, $a1, -0x11B0
    ctx->r5 = ADD32(ctx->r5, -0X11B0);
    // 0x8002AFA8: addiu       $a0, $a0, -0x10
    ctx->r4 = ADD32(ctx->r4, -0X10);
    // 0x8002AFAC: or          $a3, $zero, $zero
    ctx->r7 = 0 | 0;
    // 0x8002AFB0: jal         0x80029008
    ctx->r31 = 0x8002AFB8u;
    // 0x8002AFB4: sw          $zero, 0x10($sp)
    MEM_W(0X10, ctx->r29) = 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80029008(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8002AFB8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8002AFB8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8002AF4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AF4C;
            case 0x8002AF84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AF84;
            case 0x8002AFB8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFB8;
            case 0x8002AFC4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFC4;
            case 0x8002AFF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFF0;
            case 0x8002B02Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B02C;
            case 0x8002B038u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B038;
            case 0x8002B058u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B058;
            case 0x8002B064u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B064;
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
    // 0x8002AFB4: sw          $zero, 0x10($sp)
    MEM_W(0X10, ctx->r29) = 0;
    after_2:
L_8002AFB8:
    // 0x8002AFB8: lui         $a0, 0x4649
    ctx->r4 = S32(U32(0X4649) << 16);
    // 0x8002AFBC: jal         0x80002784
    ctx->r31 = 0x8002AFC4u;
    // 0x8002AFC0: ori         $a0, $a0, 0x4754
    ctx->r4 = ctx->r4 | 0X4754;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    main_pool_push_state(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8002AFC4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8002AFC4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8002AF4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AF4C;
            case 0x8002AF84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AF84;
            case 0x8002AFB8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFB8;
            case 0x8002AFC4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFC4;
            case 0x8002AFF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFF0;
            case 0x8002B02Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B02C;
            case 0x8002B038u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B038;
            case 0x8002B058u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B058;
            case 0x8002B064u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B064;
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
    // 0x8002AFC0: ori         $a0, $a0, 0x4754
    ctx->r4 = ctx->r4 | 0X4754;
    after_3:
L_8002AFC4:
    // 0x8002AFC4: lui         $a0, 0x8140
    ctx->r4 = S32(U32(0X8140) << 16);
    // 0x8002AFC8: addiu       $a0, $a0, 0x0
    ctx->r4 = ADD32(ctx->r4, 0X0);
    // 0x8002AFCC: lui         $at, 0xFF0
    ctx->r1 = S32(U32(0XFF0) << 16);
    // 0x8002AFD0: and         $a0, $a0, $at
    ctx->r4 = ctx->r4 & ctx->r1;
    // 0x8002AFD4: srl         $a0, $a0, 20
    ctx->r4 = S32(U32(ctx->r4) >> 20);
    // 0x8002AFD8: lui         $a1, 0x26
    ctx->r5 = S32(U32(0X26) << 16);
    // 0x8002AFDC: lui         $a2, 0x27
    ctx->r6 = S32(U32(0X27) << 16);
    // 0x8002AFE0: addiu       $a2, $a2, 0x1260
    ctx->r6 = ADD32(ctx->r6, 0X1260);
    // 0x8002AFE4: addiu       $a1, $a1, 0x1F70
    ctx->r5 = ADD32(ctx->r5, 0X1F70);
    // 0x8002AFE8: jal         0x80004454
    ctx->r31 = 0x8002AFF0u;
    // 0x8002AFEC: addiu       $a0, $a0, -0x10
    ctx->r4 = ADD32(ctx->r4, -0X10);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80004454(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8002AFF0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8002AFF0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8002AF4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AF4C;
            case 0x8002AF84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AF84;
            case 0x8002AFB8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFB8;
            case 0x8002AFC4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFC4;
            case 0x8002AFF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFF0;
            case 0x8002B02Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B02C;
            case 0x8002B038u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B038;
            case 0x8002B058u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B058;
            case 0x8002B064u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B064;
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
    // 0x8002AFEC: addiu       $a0, $a0, -0x10
    ctx->r4 = ADD32(ctx->r4, -0X10);
    after_4:
L_8002AFF0:
    // 0x8002AFF0: lui         $a0, 0x8430
    ctx->r4 = S32(U32(0X8430) << 16);
    // 0x8002AFF4: addiu       $a0, $a0, 0x0
    ctx->r4 = ADD32(ctx->r4, 0X0);
    // 0x8002AFF8: lui         $at, 0xFF0
    ctx->r1 = S32(U32(0XFF0) << 16);
    // 0x8002AFFC: and         $a0, $a0, $at
    ctx->r4 = ctx->r4 & ctx->r1;
    // 0x8002B000: lui         $t6, 0x800B
    ctx->r14 = S32(U32(0X800B) << 16);
    // 0x8002B004: addiu       $t6, $t6, -0x1AC0
    ctx->r14 = ADD32(ctx->r14, -0X1AC0);
    // 0x8002B008: srl         $a0, $a0, 20
    ctx->r4 = S32(U32(ctx->r4) >> 20);
    // 0x8002B00C: lui         $a1, 0x2F
    ctx->r5 = S32(U32(0X2F) << 16);
    // 0x8002B010: lui         $a2, 0x39
    ctx->r6 = S32(U32(0X39) << 16);
    // 0x8002B014: addiu       $a2, $a2, 0x4100
    ctx->r6 = ADD32(ctx->r6, 0X4100);
    // 0x8002B018: addiu       $a1, $a1, -0x5740
    ctx->r5 = ADD32(ctx->r5, -0X5740);
    // 0x8002B01C: addiu       $a0, $a0, -0x10
    ctx->r4 = ADD32(ctx->r4, -0X10);
    // 0x8002B020: sw          $t6, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r14;
    // 0x8002B024: jal         0x80029008
    ctx->r31 = 0x8002B02Cu;
    // 0x8002B028: or          $a3, $zero, $zero
    ctx->r7 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80029008(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8002B02Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8002B02C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8002AF4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AF4C;
            case 0x8002AF84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AF84;
            case 0x8002AFB8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFB8;
            case 0x8002AFC4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFC4;
            case 0x8002AFF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFF0;
            case 0x8002B02Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B02C;
            case 0x8002B038u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B038;
            case 0x8002B058u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B058;
            case 0x8002B064u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B064;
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
    // 0x8002B028: or          $a3, $zero, $zero
    ctx->r7 = 0 | 0;
    after_5:
L_8002B02C:
    // 0x8002B02C: lui         $a0, 0x4649
    ctx->r4 = S32(U32(0X4649) << 16);
    // 0x8002B030: jal         0x80002838
    ctx->r31 = 0x8002B038u;
    // 0x8002B034: ori         $a0, $a0, 0x4754
    ctx->r4 = ctx->r4 | 0X4754;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    main_pool_pop_state(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8002B038u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8002B038;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8002AF4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AF4C;
            case 0x8002AF84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AF84;
            case 0x8002AFB8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFB8;
            case 0x8002AFC4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFC4;
            case 0x8002AFF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFF0;
            case 0x8002B02Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B02C;
            case 0x8002B038u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B038;
            case 0x8002B058u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B058;
            case 0x8002B064u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B064;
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
        goto after_6;
    // 0x8002B034: ori         $a0, $a0, 0x4754
    ctx->r4 = ctx->r4 | 0X4754;
    after_6:
L_8002B038:
    // 0x8002B038: lui         $a1, 0x39
    ctx->r5 = S32(U32(0X39) << 16);
    // 0x8002B03C: lui         $a2, 0x3B
    ctx->r6 = S32(U32(0X3B) << 16);
    // 0x8002B040: addiu       $a2, $a2, -0x11B0
    ctx->r6 = ADD32(ctx->r6, -0X11B0);
    // 0x8002B044: addiu       $a1, $a1, 0x4100
    ctx->r5 = ADD32(ctx->r5, 0X4100);
    // 0x8002B048: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    // 0x8002B04C: addiu       $a3, $zero, 0x2
    ctx->r7 = ADD32(0, 0X2);
    // 0x8002B050: jal         0x80029008
    ctx->r31 = 0x8002B058u;
    // 0x8002B054: sw          $zero, 0x10($sp)
    MEM_W(0X10, ctx->r29) = 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80029008(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8002B058u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8002B058;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8002AF4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AF4C;
            case 0x8002AF84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AF84;
            case 0x8002AFB8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFB8;
            case 0x8002AFC4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFC4;
            case 0x8002AFF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFF0;
            case 0x8002B02Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B02C;
            case 0x8002B038u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B038;
            case 0x8002B058u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B058;
            case 0x8002B064u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B064;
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
        goto after_7;
    // 0x8002B054: sw          $zero, 0x10($sp)
    MEM_W(0X10, ctx->r29) = 0;
    after_7:
L_8002B058:
    // 0x8002B058: lui         $a0, 0x4556
    ctx->r4 = S32(U32(0X4556) << 16);
    // 0x8002B05C: jal         0x80002838
    ctx->r31 = 0x8002B064u;
    // 0x8002B060: ori         $a0, $a0, 0x4E54
    ctx->r4 = ctx->r4 | 0X4E54;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    main_pool_pop_state(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8002B064u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8002B064;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8002AF4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AF4C;
            case 0x8002AF84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AF84;
            case 0x8002AFB8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFB8;
            case 0x8002AFC4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFC4;
            case 0x8002AFF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002AFF0;
            case 0x8002B02Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B02C;
            case 0x8002B038u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B038;
            case 0x8002B058u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B058;
            case 0x8002B064u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8002B064;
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
        goto after_8;
    // 0x8002B060: ori         $a0, $a0, 0x4E54
    ctx->r4 = ctx->r4 | 0X4E54;
    after_8:
L_8002B064:
    // 0x8002B064: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x8002B068: addiu       $t7, $zero, 0x12
    ctx->r15 = ADD32(0, 0X12);
    // 0x8002B06C: lui         $at, 0x8007
    ctx->r1 = S32(U32(0X8007) << 16);
    // 0x8002B070: sw          $t7, 0x5668($at)
    MEM_W(0X5668, ctx->r1) = ctx->r15;
    // 0x8002B074: jr          $ra
    {
    gpr jr_target_8002B074 = ctx->r31;
    // 0x8002B078: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    uint32_t jr_target_vram_8002B074 = U32(jr_target_8002B074);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8002B074 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8002B074 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8002B074) {
    case 0x8002AF4Cu: goto L_8002AF4C;
    case 0x8002AF84u: goto L_8002AF84;
    case 0x8002AFB8u: goto L_8002AFB8;
    case 0x8002AFC4u: goto L_8002AFC4;
    case 0x8002AFF0u: goto L_8002AFF0;
    case 0x8002B02Cu: goto L_8002B02C;
    case 0x8002B038u: goto L_8002B038;
    case 0x8002B058u: goto L_8002B058;
    case 0x8002B064u: goto L_8002B064;
    default: break;
    }
    if (jr_target_vram_8002B074 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8002B074);
        return;
    }
    return;
    }
    // 0x8002B078: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
;}
RECOMP_FUNC void func_84308548(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x84308568u: goto L_84308568;
        case 0x84308578u: goto L_84308578;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_84308548:
    // 0x84308548: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x8430854C: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x84308550: lw          $t6, 0x4B4($a0)
    ctx->r14 = MEM_W(ctx->r4, 0X4B4);
    // 0x84308554: addiu       $at, $zero, 0x10
    ctx->r1 = ADD32(0, 0X10);
    // 0x84308558: bne         $t6, $at, L_84308570
    if (ctx->r14 != ctx->r1) {
        // 0x8430855C: nop
    
            goto L_84308570;
    }
    // 0x8430855C: nop

    // 0x84308560: jal         0x84307C04
    ctx->r31 = 0x84308568u;
    // 0x84308564: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_84307C04(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84308568u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84308568;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84308568u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84308568;
            case 0x84308578u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84308578;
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
    // 0x84308564: nop

    after_0:
L_84308568:
    // 0x84308568: b           L_8430858C
    // 0x8430856C: lw          $ra, 0x14($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X14);
            goto L_8430858C;
    // 0x8430856C: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_84308570:
    // 0x84308570: jal         0x84307C04
    ctx->r31 = 0x84308578u;
    // 0x84308574: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_84307C04(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84308578u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84308578;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84308568u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84308568;
            case 0x84308578u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84308578;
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
    // 0x84308574: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    after_1:
L_84308578:
    // 0x84308578: lw          $a0, 0x18($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X18);
    // 0x8430857C: lwc1        $f4, 0x34($a0)
    ctx->f4.u32l = MEM_W(ctx->r4, 0X34);
    // 0x84308580: mul.s       $f0, $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x84308584: nop

    // 0x84308588: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_8430858C:
    // 0x8430858C: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x84308590: jr          $ra
    {
    gpr jr_target_84308590 = ctx->r31;
    // 0x84308594: nop

    uint32_t jr_target_vram_84308590 = U32(jr_target_84308590);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_84308590 - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_84308590 = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_84308590) {
    case 0x84308568u: goto L_84308568;
    case 0x84308570u: goto L_84308570;
    case 0x84308578u: goto L_84308578;
    case 0x8430858Cu: goto L_8430858C;
    default: break;
    }
    if (jr_target_vram_84308590 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_84308590);
        return;
    }
    return;
    }
    // 0x84308594: nop

;}
RECOMP_FUNC void func_8431FF70(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8431FF70:
    // 0x8431FF70: lui         $at, 0x41F0
    ctx->r1 = S32(U32(0X41F0) << 16);
    // 0x8431FF74: mtc1        $at, $f0
    ctx->f0.u32l = ctx->r1;
    // 0x8431FF78: lui         $t6, 0x8439
    ctx->r14 = S32(U32(RELOC_HI16(259, 0X90240)) << 16);
    // 0x8431FF7C: swc1        $f0, 0x2C($a0)
    MEM_W(0X2C, ctx->r4) = ctx->f0.u32l;
    // 0x8431FF80: lw          $t6, 0x240($t6)
    ctx->r14 = MEM_W(ctx->r14, (int16_t)RELOC_LO16(259, 0X90240));
    // 0x8431FF84: jr          $ra
    {
    gpr jr_target_8431FF84 = ctx->r31;
    // 0x8431FF88: swc1        $f0, 0x60($t6)
    MEM_W(0X60, ctx->r14) = ctx->f0.u32l;
    uint32_t jr_target_vram_8431FF84 = U32(jr_target_8431FF84);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_8431FF84 - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_8431FF84 = 0x84300000u + jr_section_offset;
    }
    }
    if (jr_target_vram_8431FF84 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8431FF84);
        return;
    }
    return;
    }
    // 0x8431FF88: swc1        $f0, 0x60($t6)
    MEM_W(0X60, ctx->r14) = ctx->f0.u32l;
;}
RECOMP_FUNC void func_8001D12C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8001D338u: goto L_8001D338;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8001D12C:
    // 0x8001D12C: lui         $v1, 0x800A
    ctx->r3 = S32(U32(0X800A) << 16);
    // 0x8001D130: addiu       $v1, $v1, 0x7420
    ctx->r3 = ADD32(ctx->r3, 0X7420);
    // 0x8001D134: addiu       $sp, $sp, -0x40
    ctx->r29 = ADD32(ctx->r29, -0X40);
    // 0x8001D138: lw          $t0, 0x0($v1)
    ctx->r8 = MEM_W(ctx->r3, 0X0);
    // 0x8001D13C: sw          $ra, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r31;
    // 0x8001D140: sw          $a0, 0x40($sp)
    MEM_W(0X40, ctx->r29) = ctx->r4;
    // 0x8001D144: addiu       $t6, $t0, 0x8
    ctx->r14 = ADD32(ctx->r8, 0X8);
    // 0x8001D148: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    // 0x8001D14C: sw          $a2, 0x48($sp)
    MEM_W(0X48, ctx->r29) = ctx->r6;
    // 0x8001D150: sw          $a3, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->r7;
    // 0x8001D154: sw          $t6, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r14;
    // 0x8001D158: lui         $t7, 0xFD90
    ctx->r15 = S32(U32(0XFD90) << 16);
    // 0x8001D15C: sw          $t7, 0x0($t0)
    MEM_W(0X0, ctx->r8) = ctx->r15;
    // 0x8001D160: lw          $t8, 0x50($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X50);
    // 0x8001D164: lui         $t7, 0x708
    ctx->r15 = S32(U32(0X708) << 16);
    // 0x8001D168: ori         $t7, $t7, 0x200
    ctx->r15 = ctx->r15 | 0X200;
    // 0x8001D16C: sw          $t8, 0x4($t0)
    MEM_W(0X4, ctx->r8) = ctx->r24;
    // 0x8001D170: lw          $t1, 0x0($v1)
    ctx->r9 = MEM_W(ctx->r3, 0X0);
    // 0x8001D174: lui         $t6, 0xF590
    ctx->r14 = S32(U32(0XF590) << 16);
    // 0x8001D178: sll         $a3, $a3, 16
    ctx->r7 = S32(ctx->r7 << 16);
    // 0x8001D17C: addiu       $t9, $t1, 0x8
    ctx->r25 = ADD32(ctx->r9, 0X8);
    // 0x8001D180: sw          $t9, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r25;
    // 0x8001D184: sw          $t7, 0x4($t1)
    MEM_W(0X4, ctx->r9) = ctx->r15;
    // 0x8001D188: sw          $t6, 0x0($t1)
    MEM_W(0X0, ctx->r9) = ctx->r14;
    // 0x8001D18C: lw          $t2, 0x0($v1)
    ctx->r10 = MEM_W(ctx->r3, 0X0);
    // 0x8001D190: lui         $t9, 0xE600
    ctx->r25 = S32(U32(0XE600) << 16);
    // 0x8001D194: lui         $t7, 0xF300
    ctx->r15 = S32(U32(0XF300) << 16);
    // 0x8001D198: addiu       $t8, $t2, 0x8
    ctx->r24 = ADD32(ctx->r10, 0X8);
    // 0x8001D19C: sw          $t8, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r24;
    // 0x8001D1A0: sw          $zero, 0x4($t2)
    MEM_W(0X4, ctx->r10) = 0;
    // 0x8001D1A4: sw          $t9, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r25;
    // 0x8001D1A8: lw          $t8, 0x0($v1)
    ctx->r24 = MEM_W(ctx->r3, 0X0);
    // 0x8001D1AC: sra         $a3, $a3, 16
    ctx->r7 = S32(SIGNED(ctx->r7) >> 16);
    // 0x8001D1B0: sll         $a2, $a2, 16
    ctx->r6 = S32(ctx->r6 << 16);
    // 0x8001D1B4: addiu       $t6, $t8, 0x8
    ctx->r14 = ADD32(ctx->r24, 0X8);
    // 0x8001D1B8: sw          $t6, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r14;
    // 0x8001D1BC: sw          $t8, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r24;
    // 0x8001D1C0: sw          $t7, 0x0($t8)
    MEM_W(0X0, ctx->r24) = ctx->r15;
    // 0x8001D1C4: lh          $t9, 0x56($sp)
    ctx->r25 = MEM_H(ctx->r29, 0X56);
    // 0x8001D1C8: sll         $a1, $a1, 16
    ctx->r5 = S32(ctx->r5 << 16);
    // 0x8001D1CC: sll         $a0, $a0, 16
    ctx->r4 = S32(ctx->r4 << 16);
    // 0x8001D1D0: multu       $t9, $a3
    result = U64(U32(ctx->r25)) * U64(U32(ctx->r7)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x8001D1D4: sra         $a0, $a0, 16
    ctx->r4 = S32(SIGNED(ctx->r4) >> 16);
    // 0x8001D1D8: sra         $a1, $a1, 16
    ctx->r5 = S32(SIGNED(ctx->r5) >> 16);
    // 0x8001D1DC: sra         $a2, $a2, 16
    ctx->r6 = S32(SIGNED(ctx->r6) >> 16);
    // 0x8001D1E0: lh          $t5, 0x56($sp)
    ctx->r13 = MEM_H(ctx->r29, 0X56);
    // 0x8001D1E4: addiu       $t4, $zero, 0x7FF
    ctx->r12 = ADD32(0, 0X7FF);
    // 0x8001D1E8: mflo        $t3
    ctx->r11 = lo;
    // 0x8001D1EC: addiu       $t3, $t3, 0x1
    ctx->r11 = ADD32(ctx->r11, 0X1);
    // 0x8001D1F0: sra         $t3, $t3, 1
    ctx->r11 = S32(SIGNED(ctx->r11) >> 1);
    // 0x8001D1F4: addiu       $t3, $t3, -0x1
    ctx->r11 = ADD32(ctx->r11, -0X1);
    // 0x8001D1F8: slti        $at, $t3, 0x7FF
    ctx->r1 = SIGNED(ctx->r11) < 0X7FF ? 1 : 0;
    // 0x8001D1FC: beq         $at, $zero, L_8001D20C
    if (ctx->r1 == 0) {
        // 0x8001D200: nop
    
            goto L_8001D20C;
    }
    // 0x8001D200: nop

    // 0x8001D204: b           L_8001D20C
    // 0x8001D208: or          $t4, $t3, $zero
        ctx->r12 = ctx->r11 | 0;
            goto L_8001D20C;
    // 0x8001D208: or          $t4, $t3, $zero
    ctx->r12 = ctx->r11 | 0;
L_8001D20C:
    // 0x8001D20C: bgez        $t5, L_8001D21C
    if (SIGNED(ctx->r13) >= 0) {
        // 0x8001D210: sra         $v0, $t5, 3
        ctx->r2 = S32(SIGNED(ctx->r13) >> 3);
            goto L_8001D21C;
    }
    // 0x8001D210: sra         $v0, $t5, 3
    ctx->r2 = S32(SIGNED(ctx->r13) >> 3);
    // 0x8001D214: addiu       $at, $t5, 0x7
    ctx->r1 = ADD32(ctx->r13, 0X7);
    // 0x8001D218: sra         $v0, $at, 3
    ctx->r2 = S32(SIGNED(ctx->r1) >> 3);
L_8001D21C:
    // 0x8001D21C: bgtz        $v0, L_8001D22C
    if (SIGNED(ctx->r2) > 0) {
        // 0x8001D220: or          $ra, $v0, $zero
        ctx->r31 = ctx->r2 | 0;
            goto L_8001D22C;
    }
    // 0x8001D220: or          $ra, $v0, $zero
    ctx->r31 = ctx->r2 | 0;
    // 0x8001D224: b           L_8001D22C
    // 0x8001D228: addiu       $ra, $zero, 0x1
        ctx->r31 = ADD32(0, 0X1);
            goto L_8001D22C;
    // 0x8001D228: addiu       $ra, $zero, 0x1
    ctx->r31 = ADD32(0, 0X1);
L_8001D22C:
    // 0x8001D22C: bgtz        $v0, L_8001D23C
    if (SIGNED(ctx->r2) > 0) {
        // 0x8001D230: addiu       $t6, $ra, 0x7FF
        ctx->r14 = ADD32(ctx->r31, 0X7FF);
            goto L_8001D23C;
    }
    // 0x8001D230: addiu       $t6, $ra, 0x7FF
    ctx->r14 = ADD32(ctx->r31, 0X7FF);
    // 0x8001D234: b           L_8001D240
    // 0x8001D238: addiu       $t3, $zero, 0x1
        ctx->r11 = ADD32(0, 0X1);
            goto L_8001D240;
    // 0x8001D238: addiu       $t3, $zero, 0x1
    ctx->r11 = ADD32(0, 0X1);
L_8001D23C:
    // 0x8001D23C: or          $t3, $v0, $zero
    ctx->r11 = ctx->r2 | 0;
L_8001D240:
    // 0x8001D240: div         $zero, $t6, $t3
    lo = S32(S64(S32(ctx->r14)) / S64(S32(ctx->r11))); hi = S32(S64(S32(ctx->r14)) % S64(S32(ctx->r11)));
    // 0x8001D244: bne         $t3, $zero, L_8001D250
    if (ctx->r11 != 0) {
        // 0x8001D248: nop
    
            goto L_8001D250;
    }
    // 0x8001D248: nop

    // 0x8001D24C: break       7
    do_break(2147603020);
L_8001D250:
    // 0x8001D250: addiu       $at, $zero, -0x1
    ctx->r1 = ADD32(0, -0X1);
    // 0x8001D254: bne         $t3, $at, L_8001D268
    if (ctx->r11 != ctx->r1) {
        // 0x8001D258: lui         $at, 0x8000
        ctx->r1 = S32(U32(0X8000) << 16);
            goto L_8001D268;
    }
    // 0x8001D258: lui         $at, 0x8000
    ctx->r1 = S32(U32(0X8000) << 16);
    // 0x8001D25C: bne         $t6, $at, L_8001D268
    if (ctx->r14 != ctx->r1) {
        // 0x8001D260: nop
    
            goto L_8001D268;
    }
    // 0x8001D260: nop

    // 0x8001D264: break       6
    do_break(2147603044);
L_8001D268:
    // 0x8001D268: mflo        $t7
    ctx->r15 = lo;
    // 0x8001D26C: andi        $t8, $t7, 0xFFF
    ctx->r24 = ctx->r15 & 0XFFF;
    // 0x8001D270: andi        $t6, $t4, 0xFFF
    ctx->r14 = ctx->r12 & 0XFFF;
    // 0x8001D274: sll         $t7, $t6, 12
    ctx->r15 = S32(ctx->r14 << 12);
    // 0x8001D278: lw          $t6, 0x30($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X30);
    // 0x8001D27C: lui         $at, 0x700
    ctx->r1 = S32(U32(0X700) << 16);
    // 0x8001D280: or          $t9, $t8, $at
    ctx->r25 = ctx->r24 | ctx->r1;
    // 0x8001D284: or          $t8, $t9, $t7
    ctx->r24 = ctx->r25 | ctx->r15;
    // 0x8001D288: sw          $t8, 0x4($t6)
    MEM_W(0X4, ctx->r14) = ctx->r24;
    // 0x8001D28C: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x8001D290: lui         $t7, 0xE700
    ctx->r15 = S32(U32(0XE700) << 16);
    // 0x8001D294: addiu       $t6, $t5, 0x7
    ctx->r14 = ADD32(ctx->r13, 0X7);
    // 0x8001D298: addiu       $t9, $v0, 0x8
    ctx->r25 = ADD32(ctx->r2, 0X8);
    // 0x8001D29C: sw          $t9, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r25;
    // 0x8001D2A0: sw          $zero, 0x4($v0)
    MEM_W(0X4, ctx->r2) = 0;
    // 0x8001D2A4: sw          $t7, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r15;
    // 0x8001D2A8: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x8001D2AC: sra         $t9, $t6, 3
    ctx->r25 = S32(SIGNED(ctx->r14) >> 3);
    // 0x8001D2B0: andi        $t7, $t9, 0x1FF
    ctx->r15 = ctx->r25 & 0X1FF;
    // 0x8001D2B4: addiu       $t8, $v0, 0x8
    ctx->r24 = ADD32(ctx->r2, 0X8);
    // 0x8001D2B8: sw          $t8, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r24;
    // 0x8001D2BC: sll         $t8, $t7, 9
    ctx->r24 = S32(ctx->r15 << 9);
    // 0x8001D2C0: lui         $t9, 0x8
    ctx->r25 = S32(U32(0X8) << 16);
    // 0x8001D2C4: lui         $at, 0xF588
    ctx->r1 = S32(U32(0XF588) << 16);
    // 0x8001D2C8: or          $t6, $t8, $at
    ctx->r14 = ctx->r24 | ctx->r1;
    // 0x8001D2CC: ori         $t9, $t9, 0x200
    ctx->r25 = ctx->r25 | 0X200;
    // 0x8001D2D0: sw          $t9, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r25;
    // 0x8001D2D4: sw          $t6, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r14;
    // 0x8001D2D8: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x8001D2DC: lui         $t8, 0xF200
    ctx->r24 = S32(U32(0XF200) << 16);
    // 0x8001D2E0: addiu       $t7, $v0, 0x8
    ctx->r15 = ADD32(ctx->r2, 0X8);
    // 0x8001D2E4: sw          $t7, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r15;
    // 0x8001D2E8: sw          $t8, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r24;
    // 0x8001D2EC: lh          $t6, 0x56($sp)
    ctx->r14 = MEM_H(ctx->r29, 0X56);
    // 0x8001D2F0: addiu       $t9, $t6, -0x1
    ctx->r25 = ADD32(ctx->r14, -0X1);
    // 0x8001D2F4: sll         $t7, $t9, 2
    ctx->r15 = S32(ctx->r25 << 2);
    // 0x8001D2F8: andi        $t8, $t7, 0xFFF
    ctx->r24 = ctx->r15 & 0XFFF;
    // 0x8001D2FC: addiu       $t9, $a3, -0x1
    ctx->r25 = ADD32(ctx->r7, -0X1);
    // 0x8001D300: sll         $t7, $t9, 2
    ctx->r15 = S32(ctx->r25 << 2);
    // 0x8001D304: sll         $t6, $t8, 12
    ctx->r14 = S32(ctx->r24 << 12);
    // 0x8001D308: andi        $t8, $t7, 0xFFF
    ctx->r24 = ctx->r15 & 0XFFF;
    // 0x8001D30C: or          $t9, $t6, $t8
    ctx->r25 = ctx->r14 | ctx->r24;
    // 0x8001D310: sw          $t9, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r25;
    // 0x8001D314: lw          $t8, 0x58($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X58);
    // 0x8001D318: addiu       $t6, $zero, 0x400
    ctx->r14 = ADD32(0, 0X400);
    // 0x8001D31C: addiu       $t7, $zero, 0x400
    ctx->r15 = ADD32(0, 0X400);
    // 0x8001D320: sw          $t7, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r15;
    // 0x8001D324: sw          $t6, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r14;
    // 0x8001D328: sw          $zero, 0x14($sp)
    MEM_W(0X14, ctx->r29) = 0;
    // 0x8001D32C: sw          $zero, 0x10($sp)
    MEM_W(0X10, ctx->r29) = 0;
    // 0x8001D330: jal         0x8001C330
    ctx->r31 = 0x8001D338u;
    // 0x8001D334: sw          $t8, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r24;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8001C330(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8001D338u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8001D338;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8001D338u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8001D338;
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
    // 0x8001D334: sw          $t8, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r24;
    after_0:
L_8001D338:
    // 0x8001D338: lw          $ra, 0x2C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X2C);
    // 0x8001D33C: addiu       $sp, $sp, 0x40
    ctx->r29 = ADD32(ctx->r29, 0X40);
    // 0x8001D340: jr          $ra
    {
    gpr jr_target_8001D340 = ctx->r31;
    // 0x8001D344: nop

    uint32_t jr_target_vram_8001D340 = U32(jr_target_8001D340);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8001D340 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8001D340 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8001D340) {
    case 0x8001D20Cu: goto L_8001D20C;
    case 0x8001D21Cu: goto L_8001D21C;
    case 0x8001D22Cu: goto L_8001D22C;
    case 0x8001D23Cu: goto L_8001D23C;
    case 0x8001D240u: goto L_8001D240;
    case 0x8001D250u: goto L_8001D250;
    case 0x8001D268u: goto L_8001D268;
    case 0x8001D338u: goto L_8001D338;
    default: break;
    }
    if (jr_target_vram_8001D340 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8001D340);
        return;
    }
    return;
    }
    // 0x8001D344: nop

;}
RECOMP_FUNC void mem_pool_free(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x80002BFCu: goto L_80002BFC;
        case 0x80002D00u: goto L_80002D00;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_80002BD0:
    // 0x80002BD0: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x80002BD4: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80002BD8: sw          $a1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r5;
    // 0x80002BDC: beq         $a1, $zero, L_80002D00
    if (ctx->r5 == 0) {
        // 0x80002BE0: or          $a3, $a0, $zero
        ctx->r7 = ctx->r4 | 0;
            goto L_80002D00;
    }
    // 0x80002BE0: or          $a3, $a0, $zero
    ctx->r7 = ctx->r4 | 0;
    // 0x80002BE4: addiu       $a0, $a0, 0x4
    ctx->r4 = ADD32(ctx->r4, 0X4);
    // 0x80002BE8: sw          $a0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r4;
    // 0x80002BEC: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
    // 0x80002BF0: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    // 0x80002BF4: jal         0x80056AD0
    ctx->r31 = 0x80002BFCu;
    // 0x80002BF8: sw          $a3, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r7;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056AD0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80002BFCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80002BFC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80002BFCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80002BFC;
            case 0x80002D00u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80002D00;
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
    // 0x80002BF8: sw          $a3, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r7;
    after_0:
L_80002BFC:
    // 0x80002BFC: lw          $a3, 0x28($sp)
    ctx->r7 = MEM_W(ctx->r29, 0X28);
    // 0x80002C00: lw          $a0, 0x2C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X2C);
    // 0x80002C04: lw          $v0, 0x24($a3)
    ctx->r2 = MEM_W(ctx->r7, 0X24);
    // 0x80002C08: addiu       $a0, $a0, -0x8
    ctx->r4 = ADD32(ctx->r4, -0X8);
    // 0x80002C0C: or          $a2, $a0, $zero
    ctx->r6 = ctx->r4 | 0;
    // 0x80002C10: bne         $v0, $zero, L_80002C24
    if (ctx->r2 != 0) {
        // 0x80002C14: or          $v1, $v0, $zero
        ctx->r3 = ctx->r2 | 0;
            goto L_80002C24;
    }
    // 0x80002C14: or          $v1, $v0, $zero
    ctx->r3 = ctx->r2 | 0;
    // 0x80002C18: sw          $a0, 0x24($a3)
    MEM_W(0X24, ctx->r7) = ctx->r4;
    // 0x80002C1C: b           L_80002CF0
    // 0x80002C20: sw          $zero, 0x0($a0)
        MEM_W(0X0, ctx->r4) = 0;
            goto L_80002CF0;
    // 0x80002C20: sw          $zero, 0x0($a0)
    MEM_W(0X0, ctx->r4) = 0;
L_80002C24:
    // 0x80002C24: sltu        $at, $a0, $v0
    ctx->r1 = ctx->r4 < ctx->r2 ? 1 : 0;
    // 0x80002C28: beql        $at, $zero, L_80002C6C
    if (ctx->r1 == 0) {
        // 0x80002C2C: lw          $v0, 0x0($v1)
        ctx->r2 = MEM_W(ctx->r3, 0X0);
            goto L_80002C6C;
    }
    goto skip_0;
    // 0x80002C2C: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    skip_0:
    // 0x80002C30: lw          $a1, 0x4($a0)
    ctx->r5 = MEM_W(ctx->r4, 0X4);
    // 0x80002C34: addu        $t7, $a0, $a1
    ctx->r15 = ADD32(ctx->r4, ctx->r5);
    // 0x80002C38: bnel        $t7, $v0, L_80002C60
    if (ctx->r15 != ctx->r2) {
        // 0x80002C3C: sw          $v0, 0x0($a0)
        MEM_W(0X0, ctx->r4) = ctx->r2;
            goto L_80002C60;
    }
    goto skip_1;
    // 0x80002C3C: sw          $v0, 0x0($a0)
    MEM_W(0X0, ctx->r4) = ctx->r2;
    skip_1:
    // 0x80002C40: lw          $t8, 0x4($v1)
    ctx->r24 = MEM_W(ctx->r3, 0X4);
    // 0x80002C44: addu        $t9, $a1, $t8
    ctx->r25 = ADD32(ctx->r5, ctx->r24);
    // 0x80002C48: sw          $t9, 0x4($a0)
    MEM_W(0X4, ctx->r4) = ctx->r25;
    // 0x80002C4C: lw          $t0, 0x0($v1)
    ctx->r8 = MEM_W(ctx->r3, 0X0);
    // 0x80002C50: sw          $t0, 0x0($a0)
    MEM_W(0X0, ctx->r4) = ctx->r8;
    // 0x80002C54: b           L_80002CF0
    // 0x80002C58: sw          $a0, 0x24($a3)
        MEM_W(0X24, ctx->r7) = ctx->r4;
            goto L_80002CF0;
    // 0x80002C58: sw          $a0, 0x24($a3)
    MEM_W(0X24, ctx->r7) = ctx->r4;
    // 0x80002C5C: sw          $v0, 0x0($a0)
    MEM_W(0X0, ctx->r4) = ctx->r2;
L_80002C60:
    // 0x80002C60: b           L_80002CF0
    // 0x80002C64: sw          $a0, 0x24($a3)
        MEM_W(0X24, ctx->r7) = ctx->r4;
            goto L_80002CF0;
    // 0x80002C64: sw          $a0, 0x24($a3)
    MEM_W(0X24, ctx->r7) = ctx->r4;
    // 0x80002C68: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
L_80002C6C:
    // 0x80002C6C: beq         $v0, $zero, L_80002C94
    if (ctx->r2 == 0) {
        // 0x80002C70: sltu        $at, $v1, $a0
        ctx->r1 = ctx->r3 < ctx->r4 ? 1 : 0;
            goto L_80002C94;
    }
    // 0x80002C70: sltu        $at, $v1, $a0
    ctx->r1 = ctx->r3 < ctx->r4 ? 1 : 0;
L_80002C74:
    // 0x80002C74: beq         $at, $zero, L_80002C84
    if (ctx->r1 == 0) {
        // 0x80002C78: sltu        $at, $a0, $v0
        ctx->r1 = ctx->r4 < ctx->r2 ? 1 : 0;
            goto L_80002C84;
    }
    // 0x80002C78: sltu        $at, $a0, $v0
    ctx->r1 = ctx->r4 < ctx->r2 ? 1 : 0;
    // 0x80002C7C: bnel        $at, $zero, L_80002C98
    if (ctx->r1 != 0) {
        // 0x80002C80: lw          $a1, 0x4($v1)
        ctx->r5 = MEM_W(ctx->r3, 0X4);
            goto L_80002C98;
    }
    goto skip_2;
    // 0x80002C80: lw          $a1, 0x4($v1)
    ctx->r5 = MEM_W(ctx->r3, 0X4);
    skip_2:
L_80002C84:
    // 0x80002C84: or          $v1, $v0, $zero
    ctx->r3 = ctx->r2 | 0;
    // 0x80002C88: lw          $v0, 0x0($v0)
    ctx->r2 = MEM_W(ctx->r2, 0X0);
    // 0x80002C8C: bnel        $v0, $zero, L_80002C74
    if (ctx->r2 != 0) {
        // 0x80002C90: sltu        $at, $v1, $a0
        ctx->r1 = ctx->r3 < ctx->r4 ? 1 : 0;
        RECOMP_LOOP_CHECKPOINT_VRAM(0x80002C8Cu)
            goto L_80002C74;
    }
    goto skip_3;
    // 0x80002C90: sltu        $at, $v1, $a0
    ctx->r1 = ctx->r3 < ctx->r4 ? 1 : 0;
    skip_3:
L_80002C94:
    // 0x80002C94: lw          $a1, 0x4($v1)
    ctx->r5 = MEM_W(ctx->r3, 0X4);
L_80002C98:
    // 0x80002C98: addu        $t1, $v1, $a1
    ctx->r9 = ADD32(ctx->r3, ctx->r5);
    // 0x80002C9C: bnel        $a0, $t1, L_80002CBC
    if (ctx->r4 != ctx->r9) {
        // 0x80002CA0: sw          $v0, 0x0($a0)
        MEM_W(0X0, ctx->r4) = ctx->r2;
            goto L_80002CBC;
    }
    goto skip_4;
    // 0x80002CA0: sw          $v0, 0x0($a0)
    MEM_W(0X0, ctx->r4) = ctx->r2;
    skip_4:
    // 0x80002CA4: lw          $t2, 0x4($a0)
    ctx->r10 = MEM_W(ctx->r4, 0X4);
    // 0x80002CA8: or          $a2, $v1, $zero
    ctx->r6 = ctx->r3 | 0;
    // 0x80002CAC: addu        $t3, $a1, $t2
    ctx->r11 = ADD32(ctx->r5, ctx->r10);
    // 0x80002CB0: b           L_80002CC0
    // 0x80002CB4: sw          $t3, 0x4($v1)
        MEM_W(0X4, ctx->r3) = ctx->r11;
            goto L_80002CC0;
    // 0x80002CB4: sw          $t3, 0x4($v1)
    MEM_W(0X4, ctx->r3) = ctx->r11;
    // 0x80002CB8: sw          $v0, 0x0($a0)
    MEM_W(0X0, ctx->r4) = ctx->r2;
L_80002CBC:
    // 0x80002CBC: sw          $a0, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r4;
L_80002CC0:
    // 0x80002CC0: lw          $v0, 0x0($a2)
    ctx->r2 = MEM_W(ctx->r6, 0X0);
    // 0x80002CC4: beql        $v0, $zero, L_80002CF4
    if (ctx->r2 == 0) {
        // 0x80002CC8: lw          $a0, 0x1C($sp)
        ctx->r4 = MEM_W(ctx->r29, 0X1C);
            goto L_80002CF4;
    }
    goto skip_5;
    // 0x80002CC8: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    skip_5:
    // 0x80002CCC: lw          $v1, 0x4($a2)
    ctx->r3 = MEM_W(ctx->r6, 0X4);
    // 0x80002CD0: addu        $t4, $a2, $v1
    ctx->r12 = ADD32(ctx->r6, ctx->r3);
    // 0x80002CD4: bnel        $t4, $v0, L_80002CF4
    if (ctx->r12 != ctx->r2) {
        // 0x80002CD8: lw          $a0, 0x1C($sp)
        ctx->r4 = MEM_W(ctx->r29, 0X1C);
            goto L_80002CF4;
    }
    goto skip_6;
    // 0x80002CD8: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    skip_6:
    // 0x80002CDC: lw          $t5, 0x4($v0)
    ctx->r13 = MEM_W(ctx->r2, 0X4);
    // 0x80002CE0: addu        $t6, $v1, $t5
    ctx->r14 = ADD32(ctx->r3, ctx->r13);
    // 0x80002CE4: sw          $t6, 0x4($a2)
    MEM_W(0X4, ctx->r6) = ctx->r14;
    // 0x80002CE8: lw          $t7, 0x0($v0)
    ctx->r15 = MEM_W(ctx->r2, 0X0);
    // 0x80002CEC: sw          $t7, 0x0($a2)
    MEM_W(0X0, ctx->r6) = ctx->r15;
L_80002CF0:
    // 0x80002CF0: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
L_80002CF4:
    // 0x80002CF4: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
    // 0x80002CF8: jal         0x800568C0
    ctx->r31 = 0x80002D00u;
    // 0x80002CFC: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800568C0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80002D00u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80002D00;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80002BFCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80002BFC;
            case 0x80002D00u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80002D00;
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
    // 0x80002CFC: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    after_1:
L_80002D00:
    // 0x80002D00: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80002D04: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x80002D08: jr          $ra
    {
    gpr jr_target_80002D08 = ctx->r31;
    // 0x80002D0C: nop

    uint32_t jr_target_vram_80002D08 = U32(jr_target_80002D08);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80002D08 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80002D08 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80002D08) {
    case 0x80002BFCu: goto L_80002BFC;
    case 0x80002C24u: goto L_80002C24;
    case 0x80002C60u: goto L_80002C60;
    case 0x80002C6Cu: goto L_80002C6C;
    case 0x80002C74u: goto L_80002C74;
    case 0x80002C84u: goto L_80002C84;
    case 0x80002C94u: goto L_80002C94;
    case 0x80002C98u: goto L_80002C98;
    case 0x80002CBCu: goto L_80002CBC;
    case 0x80002CC0u: goto L_80002CC0;
    case 0x80002CF0u: goto L_80002CF0;
    case 0x80002CF4u: goto L_80002CF4;
    case 0x80002D00u: goto L_80002D00;
    default: break;
    }
    if (jr_target_vram_80002D08 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80002D08);
        return;
    }
    return;
    }
    // 0x80002D0C: nop

;}
RECOMP_FUNC void func_80039D58(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x80039D8Cu: goto L_80039D8C;
        case 0x80039DA0u: goto L_80039DA0;
        case 0x80039DB4u: goto L_80039DB4;
        case 0x80039DF8u: goto L_80039DF8;
        case 0x80039E08u: goto L_80039E08;
        case 0x80039E18u: goto L_80039E18;
        case 0x80039E28u: goto L_80039E28;
        case 0x80039E68u: goto L_80039E68;
        case 0x80039E88u: goto L_80039E88;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_80039D58:
    // 0x80039D58: addiu       $sp, $sp, -0x50
    ctx->r29 = ADD32(ctx->r29, -0X50);
    // 0x80039D5C: sw          $ra, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->r31;
    // 0x80039D60: sw          $fp, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r30;
    // 0x80039D64: sw          $s7, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r23;
    // 0x80039D68: sw          $s6, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r22;
    // 0x80039D6C: sw          $s5, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r21;
    // 0x80039D70: sw          $s4, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r20;
    // 0x80039D74: sw          $s3, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r19;
    // 0x80039D78: sw          $s2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r18;
    // 0x80039D7C: sw          $s1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r17;
    // 0x80039D80: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x80039D84: jal         0x80039C84
    ctx->r31 = 0x80039D8Cu;
    // 0x80039D88: sw          $a0, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80039C84(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80039D8Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80039D8C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80039D8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039D8C;
            case 0x80039DA0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DA0;
            case 0x80039DB4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DB4;
            case 0x80039DF8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DF8;
            case 0x80039E08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E08;
            case 0x80039E18u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E18;
            case 0x80039E28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E28;
            case 0x80039E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E68;
            case 0x80039E88u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E88;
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
    // 0x80039D88: sw          $a0, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r4;
    after_0:
L_80039D8C:
    // 0x80039D8C: lw          $a0, 0x50($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X50);
    // 0x80039D90: sw          $v0, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r2;
    // 0x80039D94: addiu       $a0, $a0, 0x4
    ctx->r4 = ADD32(ctx->r4, 0X4);
    // 0x80039D98: jal         0x80039C84
    ctx->r31 = 0x80039DA0u;
    // 0x80039D9C: sw          $a0, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80039C84(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80039DA0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80039DA0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80039D8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039D8C;
            case 0x80039DA0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DA0;
            case 0x80039DB4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DB4;
            case 0x80039DF8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DF8;
            case 0x80039E08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E08;
            case 0x80039E18u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E18;
            case 0x80039E28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E28;
            case 0x80039E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E68;
            case 0x80039E88u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E88;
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
    // 0x80039D9C: sw          $a0, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r4;
    after_1:
L_80039DA0:
    // 0x80039DA0: lw          $a0, 0x50($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X50);
    // 0x80039DA4: or          $s2, $v0, $zero
    ctx->r18 = ctx->r2 | 0;
    // 0x80039DA8: addiu       $a0, $a0, 0x4
    ctx->r4 = ADD32(ctx->r4, 0X4);
    // 0x80039DAC: jal         0x80039C84
    ctx->r31 = 0x80039DB4u;
    // 0x80039DB0: sw          $a0, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80039C84(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80039DB4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80039DB4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80039D8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039D8C;
            case 0x80039DA0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DA0;
            case 0x80039DB4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DB4;
            case 0x80039DF8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DF8;
            case 0x80039E08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E08;
            case 0x80039E18u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E18;
            case 0x80039E28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E28;
            case 0x80039E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E68;
            case 0x80039E88u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E88;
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
    // 0x80039DB0: sw          $a0, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r4;
    after_2:
L_80039DB4:
    // 0x80039DB4: lui         $v1, 0x8010
    ctx->r3 = S32(U32(0X8010) << 16);
    // 0x80039DB8: addiu       $v1, $v1, -0x3814
    ctx->r3 = ADD32(ctx->r3, -0X3814);
    // 0x80039DBC: lw          $t6, 0x50($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X50);
    // 0x80039DC0: lw          $t8, 0x0($v1)
    ctx->r24 = MEM_W(ctx->r3, 0X0);
    // 0x80039DC4: sw          $v0, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->r2;
    // 0x80039DC8: addiu       $t7, $t6, 0x4
    ctx->r15 = ADD32(ctx->r14, 0X4);
    // 0x80039DCC: addiu       $t9, $t8, -0xC
    ctx->r25 = ADD32(ctx->r24, -0XC);
    // 0x80039DD0: sw          $t7, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r15;
    // 0x80039DD4: sw          $t9, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r25;
    // 0x80039DD8: lw          $t0, 0x4($s2)
    ctx->r8 = MEM_W(ctx->r18, 0X4);
    // 0x80039DDC: lw          $fp, 0x0($s2)
    ctx->r30 = MEM_W(ctx->r18, 0X0);
    // 0x80039DE0: addiu       $a0, $s2, 0x4
    ctx->r4 = ADD32(ctx->r18, 0X4);
    // 0x80039DE4: sltiu       $at, $t0, 0x400
    ctx->r1 = ctx->r8 < 0X400 ? 1 : 0;
    // 0x80039DE8: beq         $at, $zero, L_80039E28
    if (ctx->r1 == 0) {
        // 0x80039DEC: or          $a1, $s2, $zero
        ctx->r5 = ctx->r18 | 0;
            goto L_80039E28;
    }
    // 0x80039DEC: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    // 0x80039DF0: jal         0x8003C204
    ctx->r31 = 0x80039DF8u;
    // 0x80039DF4: addiu       $a2, $zero, 0x5
    ctx->r6 = ADD32(0, 0X5);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8003C204(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80039DF8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80039DF8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80039D8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039D8C;
            case 0x80039DA0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DA0;
            case 0x80039DB4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DB4;
            case 0x80039DF8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DF8;
            case 0x80039E08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E08;
            case 0x80039E18u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E18;
            case 0x80039E28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E28;
            case 0x80039E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E68;
            case 0x80039E88u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E88;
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
    // 0x80039DF4: addiu       $a2, $zero, 0x5
    ctx->r6 = ADD32(0, 0X5);
    after_3:
L_80039DF8:
    // 0x80039DF8: lw          $a0, 0x4($s2)
    ctx->r4 = MEM_W(ctx->r18, 0X4);
    // 0x80039DFC: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    // 0x80039E00: jal         0x8003C204
    ctx->r31 = 0x80039E08u;
    // 0x80039E04: or          $a2, $fp, $zero
    ctx->r6 = ctx->r30 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8003C204(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80039E08u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80039E08;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80039D8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039D8C;
            case 0x80039DA0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DA0;
            case 0x80039DB4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DB4;
            case 0x80039DF8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DF8;
            case 0x80039E08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E08;
            case 0x80039E18u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E18;
            case 0x80039E28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E28;
            case 0x80039E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E68;
            case 0x80039E88u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E88;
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
    // 0x80039E04: or          $a2, $fp, $zero
    ctx->r6 = ctx->r30 | 0;
    after_4:
L_80039E08:
    // 0x80039E08: lw          $a0, 0x8($s2)
    ctx->r4 = MEM_W(ctx->r18, 0X8);
    // 0x80039E0C: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    // 0x80039E10: jal         0x8003C204
    ctx->r31 = 0x80039E18u;
    // 0x80039E14: or          $a2, $fp, $zero
    ctx->r6 = ctx->r30 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8003C204(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80039E18u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80039E18;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80039D8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039D8C;
            case 0x80039DA0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DA0;
            case 0x80039DB4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DB4;
            case 0x80039DF8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DF8;
            case 0x80039E08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E08;
            case 0x80039E18u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E18;
            case 0x80039E28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E28;
            case 0x80039E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E68;
            case 0x80039E88u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E88;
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
    // 0x80039E14: or          $a2, $fp, $zero
    ctx->r6 = ctx->r30 | 0;
    after_5:
L_80039E18:
    // 0x80039E18: lw          $a0, 0xC($s2)
    ctx->r4 = MEM_W(ctx->r18, 0XC);
    // 0x80039E1C: or          $a1, $s2, $zero
    ctx->r5 = ctx->r18 | 0;
    // 0x80039E20: jal         0x8003C204
    ctx->r31 = 0x80039E28u;
    // 0x80039E24: or          $a2, $fp, $zero
    ctx->r6 = ctx->r30 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8003C204(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80039E28u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80039E28;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80039D8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039D8C;
            case 0x80039DA0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DA0;
            case 0x80039DB4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DB4;
            case 0x80039DF8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DF8;
            case 0x80039E08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E08;
            case 0x80039E18u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E18;
            case 0x80039E28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E28;
            case 0x80039E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E68;
            case 0x80039E88u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E88;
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
        goto after_6;
    // 0x80039E24: or          $a2, $fp, $zero
    ctx->r6 = ctx->r30 | 0;
    after_6:
L_80039E28:
    // 0x80039E28: beq         $fp, $zero, L_80039EE8
    if (ctx->r30 == 0) {
        // 0x80039E2C: or          $s3, $zero, $zero
        ctx->r19 = 0 | 0;
            goto L_80039EE8;
    }
    // 0x80039E2C: or          $s3, $zero, $zero
    ctx->r19 = 0 | 0;
    // 0x80039E30: lui         $s6, 0x8010
    ctx->r22 = S32(U32(0X8010) << 16);
    // 0x80039E34: addiu       $s6, $s6, -0x3830
    ctx->r22 = ADD32(ctx->r22, -0X3830);
    // 0x80039E38: or          $s1, $zero, $zero
    ctx->r17 = 0 | 0;
    // 0x80039E3C: addiu       $s7, $zero, 0x3C
    ctx->r23 = ADD32(0, 0X3C);
    // 0x80039E40: addiu       $s5, $zero, 0x150
    ctx->r21 = ADD32(0, 0X150);
    // 0x80039E44: addiu       $s4, $zero, -0x1
    ctx->r20 = ADD32(0, -0X1);
L_80039E48:
    // 0x80039E48: lw          $t1, 0x4($s2)
    ctx->r9 = MEM_W(ctx->r18, 0X4);
    // 0x80039E4C: or          $a0, $s2, $zero
    ctx->r4 = ctx->r18 | 0;
    // 0x80039E50: addu        $t2, $t1, $s1
    ctx->r10 = ADD32(ctx->r9, ctx->r17);
    // 0x80039E54: lw          $t3, 0x0($t2)
    ctx->r11 = MEM_W(ctx->r10, 0X0);
    // 0x80039E58: beql        $t3, $zero, L_80039EE0
    if (ctx->r11 == 0) {
        // 0x80039E5C: addiu       $s3, $s3, 0x1
        ctx->r19 = ADD32(ctx->r19, 0X1);
            goto L_80039EE0;
    }
    goto skip_0;
    // 0x80039E5C: addiu       $s3, $s3, 0x1
    ctx->r19 = ADD32(ctx->r19, 0X1);
    skip_0:
    // 0x80039E60: jal         0x8003C180
    ctx->r31 = 0x80039E68u;
    // 0x80039E64: or          $a1, $s3, $zero
    ctx->r5 = ctx->r19 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8003C180(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80039E68u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80039E68;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80039D8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039D8C;
            case 0x80039DA0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DA0;
            case 0x80039DB4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DB4;
            case 0x80039DF8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DF8;
            case 0x80039E08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E08;
            case 0x80039E18u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E18;
            case 0x80039E28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E28;
            case 0x80039E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E68;
            case 0x80039E88u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E88;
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
        goto after_7;
    // 0x80039E64: or          $a1, $s3, $zero
    ctx->r5 = ctx->r19 | 0;
    after_7:
L_80039E68:
    // 0x80039E68: beql        $v0, $s4, L_80039EE0
    if (ctx->r2 == ctx->r20) {
        // 0x80039E6C: addiu       $s3, $s3, 0x1
        ctx->r19 = ADD32(ctx->r19, 0X1);
            goto L_80039EE0;
    }
    goto skip_1;
    // 0x80039E6C: addiu       $s3, $s3, 0x1
    ctx->r19 = ADD32(ctx->r19, 0X1);
    skip_1:
    // 0x80039E70: multu       $v0, $s5
    result = U64(U32(ctx->r2)) * U64(U32(ctx->r21)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x80039E74: lw          $t5, 0x0($s6)
    ctx->r13 = MEM_W(ctx->r22, 0X0);
    // 0x80039E78: mflo        $t4
    ctx->r12 = lo;
    // 0x80039E7C: addu        $s0, $t4, $t5
    ctx->r16 = ADD32(ctx->r12, ctx->r13);
    // 0x80039E80: jal         0x8003BFF4
    ctx->r31 = 0x80039E88u;
    // 0x80039E84: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8003BFF4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80039E88u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80039E88;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80039D8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039D8C;
            case 0x80039DA0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DA0;
            case 0x80039DB4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DB4;
            case 0x80039DF8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039DF8;
            case 0x80039E08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E08;
            case 0x80039E18u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E18;
            case 0x80039E28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E28;
            case 0x80039E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E68;
            case 0x80039E88u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039E88;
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
        goto after_8;
    // 0x80039E84: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_8:
L_80039E88:
    // 0x80039E88: sw          $s2, 0x8C($s0)
    MEM_W(0X8C, ctx->r16) = ctx->r18;
    // 0x80039E8C: lw          $t6, 0x44($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X44);
    // 0x80039E90: sw          $t6, 0x90($s0)
    MEM_W(0X90, ctx->r16) = ctx->r14;
    // 0x80039E94: lw          $t7, 0x8($s2)
    ctx->r15 = MEM_W(ctx->r18, 0X8);
    // 0x80039E98: addu        $t8, $t7, $s1
    ctx->r24 = ADD32(ctx->r15, ctx->r17);
    // 0x80039E9C: lw          $v0, 0x0($t8)
    ctx->r2 = MEM_W(ctx->r24, 0X0);
    // 0x80039EA0: sw          $v0, 0xA0($s0)
    MEM_W(0XA0, ctx->r16) = ctx->r2;
    // 0x80039EA4: sw          $v0, 0x60($s0)
    MEM_W(0X60, ctx->r16) = ctx->r2;
    // 0x80039EA8: lw          $t9, 0xC($s2)
    ctx->r25 = MEM_W(ctx->r18, 0XC);
    // 0x80039EAC: addu        $t0, $t9, $s1
    ctx->r8 = ADD32(ctx->r25, ctx->r17);
    // 0x80039EB0: lw          $v0, 0x0($t0)
    ctx->r2 = MEM_W(ctx->r8, 0X0);
    // 0x80039EB4: sw          $v0, 0x9C($s0)
    MEM_W(0X9C, ctx->r16) = ctx->r2;
    // 0x80039EB8: sw          $v0, 0x5C($s0)
    MEM_W(0X5C, ctx->r16) = ctx->r2;
    // 0x80039EBC: lw          $t1, 0x4($s2)
    ctx->r9 = MEM_W(ctx->r18, 0X4);
    // 0x80039EC0: addu        $t2, $t1, $s1
    ctx->r10 = ADD32(ctx->r9, ctx->r17);
    // 0x80039EC4: lw          $v0, 0x0($t2)
    ctx->r2 = MEM_W(ctx->r10, 0X0);
    // 0x80039EC8: sw          $v0, 0x94($s0)
    MEM_W(0X94, ctx->r16) = ctx->r2;
    // 0x80039ECC: sw          $v0, 0x38($s0)
    MEM_W(0X38, ctx->r16) = ctx->r2;
    // 0x80039ED0: lw          $t3, 0x4C($sp)
    ctx->r11 = MEM_W(ctx->r29, 0X4C);
    // 0x80039ED4: sw          $s7, 0x68($s0)
    MEM_W(0X68, ctx->r16) = ctx->r23;
    // 0x80039ED8: sw          $t3, 0x64($s0)
    MEM_W(0X64, ctx->r16) = ctx->r11;
    // 0x80039EDC: addiu       $s3, $s3, 0x1
    ctx->r19 = ADD32(ctx->r19, 0X1);
L_80039EE0:
    // 0x80039EE0: bne         $s3, $fp, L_80039E48
    if (ctx->r19 != ctx->r30) {
        // 0x80039EE4: addiu       $s1, $s1, 0x4
        ctx->r17 = ADD32(ctx->r17, 0X4);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x80039EE0u)
            goto L_80039E48;
    }
    // 0x80039EE4: addiu       $s1, $s1, 0x4
    ctx->r17 = ADD32(ctx->r17, 0X4);
L_80039EE8:
    // 0x80039EE8: lw          $ra, 0x3C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X3C);
    // 0x80039EEC: addiu       $t4, $zero, -0x1
    ctx->r12 = ADD32(0, -0X1);
    // 0x80039EF0: lui         $at, 0x8007
    ctx->r1 = S32(U32(0X8007) << 16);
    // 0x80039EF4: lw          $v0, 0x50($sp)
    ctx->r2 = MEM_W(ctx->r29, 0X50);
    // 0x80039EF8: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80039EFC: lw          $s1, 0x1C($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X1C);
    // 0x80039F00: lw          $s2, 0x20($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X20);
    // 0x80039F04: lw          $s3, 0x24($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X24);
    // 0x80039F08: lw          $s4, 0x28($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X28);
    // 0x80039F0C: lw          $s5, 0x2C($sp)
    ctx->r21 = MEM_W(ctx->r29, 0X2C);
    // 0x80039F10: lw          $s6, 0x30($sp)
    ctx->r22 = MEM_W(ctx->r29, 0X30);
    // 0x80039F14: lw          $s7, 0x34($sp)
    ctx->r23 = MEM_W(ctx->r29, 0X34);
    // 0x80039F18: lw          $fp, 0x38($sp)
    ctx->r30 = MEM_W(ctx->r29, 0X38);
    // 0x80039F1C: sw          $t4, 0x7C90($at)
    MEM_W(0X7C90, ctx->r1) = ctx->r12;
    // 0x80039F20: jr          $ra
    {
    gpr jr_target_80039F20 = ctx->r31;
    // 0x80039F24: addiu       $sp, $sp, 0x50
    ctx->r29 = ADD32(ctx->r29, 0X50);
    uint32_t jr_target_vram_80039F20 = U32(jr_target_80039F20);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80039F20 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80039F20 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80039F20) {
    case 0x80039D8Cu: goto L_80039D8C;
    case 0x80039DA0u: goto L_80039DA0;
    case 0x80039DB4u: goto L_80039DB4;
    case 0x80039DF8u: goto L_80039DF8;
    case 0x80039E08u: goto L_80039E08;
    case 0x80039E18u: goto L_80039E18;
    case 0x80039E28u: goto L_80039E28;
    case 0x80039E48u: goto L_80039E48;
    case 0x80039E68u: goto L_80039E68;
    case 0x80039E88u: goto L_80039E88;
    case 0x80039EE0u: goto L_80039EE0;
    case 0x80039EE8u: goto L_80039EE8;
    default: break;
    }
    if (jr_target_vram_80039F20 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80039F20);
        return;
    }
    return;
    }
    // 0x80039F24: addiu       $sp, $sp, 0x50
    ctx->r29 = ADD32(ctx->r29, 0X50);
;}
RECOMP_FUNC void func_8433209C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8433209C:
    // 0x8433209C: jr          $ra
    {
    gpr jr_target_8433209C = ctx->r31;
    // 0x843320A0: nop

    uint32_t jr_target_vram_8433209C = U32(jr_target_8433209C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_8433209C - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_8433209C = 0x84300000u + jr_section_offset;
    }
    }
    if (jr_target_vram_8433209C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8433209C);
        return;
    }
    return;
    }
    // 0x843320A0: nop

;}
RECOMP_FUNC void func_8432F538(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8432F5A8u: goto L_8432F5A8;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8432F538:
    // 0x8432F538: addiu       $sp, $sp, -0x38
    ctx->r29 = ADD32(ctx->r29, -0X38);
    // 0x8432F53C: sw          $a1, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->r5;
    // 0x8432F540: sw          $a2, 0x40($sp)
    MEM_W(0X40, ctx->r29) = ctx->r6;
    // 0x8432F544: sw          $a3, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r7;
    // 0x8432F548: lui         $t7, 0x8439
    ctx->r15 = S32(U32(RELOC_HI16(259, 0X902E8)) << 16);
    // 0x8432F54C: lw          $t7, 0x2E8($t7)
    ctx->r15 = MEM_W(ctx->r15, (int16_t)RELOC_LO16(259, 0X902E8));
    // 0x8432F550: lh          $t9, 0x46($sp)
    ctx->r25 = MEM_H(ctx->r29, 0X46);
    // 0x8432F554: lh          $t1, 0x42($sp)
    ctx->r9 = MEM_H(ctx->r29, 0X42);
    // 0x8432F558: lh          $t2, 0x3E($sp)
    ctx->r10 = MEM_H(ctx->r29, 0X3E);
    // 0x8432F55C: lh          $t8, 0x4A($sp)
    ctx->r24 = MEM_H(ctx->r29, 0X4A);
    // 0x8432F560: lh          $t3, 0x4E($sp)
    ctx->r11 = MEM_H(ctx->r29, 0X4E);
    // 0x8432F564: lui         $t6, 0x8141
    ctx->r14 = S32(U32(RELOC_HI16(147, 0XE460)) << 16);
    // 0x8432F568: sw          $ra, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r31;
    // 0x8432F56C: addiu       $t6, $t6, -0x1BA0
    ctx->r14 = ADD32(ctx->r14, (int16_t)RELOC_LO16(147, 0XE460));
    // 0x8432F570: lui         $a3, 0x8433
    ctx->r7 = S32(U32(RELOC_HI16(259, 0X323BC)) << 16);
    // 0x8432F574: addiu       $t0, $zero, 0x1A
    ctx->r8 = ADD32(0, 0X1A);
    // 0x8432F578: sw          $t0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r8;
    // 0x8432F57C: addiu       $a3, $a3, 0x23BC
    ctx->r7 = ADD32(ctx->r7, (int16_t)RELOC_LO16(259, 0X323BC));
    // 0x8432F580: sw          $t6, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r14;
    // 0x8432F584: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    // 0x8432F588: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
    // 0x8432F58C: sw          $t7, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r15;
    // 0x8432F590: sw          $t9, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r25;
    // 0x8432F594: sw          $t1, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r9;
    // 0x8432F598: sw          $t2, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r10;
    // 0x8432F59C: sw          $t8, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r24;
    // 0x8432F5A0: jal         0x8432EB64
    ctx->r31 = 0x8432F5A8u;
    // 0x8432F5A4: sw          $t3, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r11;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8432EB64(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8432F5A8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8432F5A8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8432F5A8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432F5A8;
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
    // 0x8432F5A4: sw          $t3, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r11;
    after_0:
L_8432F5A8:
    // 0x8432F5A8: lw          $ra, 0x34($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X34);
    // 0x8432F5AC: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
    // 0x8432F5B0: jr          $ra
    {
    gpr jr_target_8432F5B0 = ctx->r31;
    // 0x8432F5B4: nop

    uint32_t jr_target_vram_8432F5B0 = U32(jr_target_8432F5B0);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_8432F5B0 - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_8432F5B0 = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8432F5B0) {
    case 0x8432F5A8u: goto L_8432F5A8;
    default: break;
    }
    if (jr_target_vram_8432F5B0 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8432F5B0);
        return;
    }
    return;
    }
    // 0x8432F5B4: nop

;}
RECOMP_FUNC void func_86400184(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_86400184:
    // 0x86400184: sw          $a2, 0x8($sp)
    MEM_W(0X8, ctx->r29) = ctx->r6;
    // 0x86400188: sw          $a1, 0x18($a0)
    MEM_W(0X18, ctx->r4) = ctx->r5;
    // 0x8640018C: sb          $a2, 0x1C($a0)
    MEM_B(0X1C, ctx->r4) = ctx->r6;
    // 0x86400190: sw          $a3, 0x20($a0)
    MEM_W(0X20, ctx->r4) = ctx->r7;
    // 0x86400194: lbu         $t6, 0x13($sp)
    ctx->r14 = MEM_BU(ctx->r29, 0X13);
    // 0x86400198: jr          $ra
    {
    gpr jr_target_86400198 = ctx->r31;
    // 0x8640019C: sb          $t6, 0x24($a0)
    MEM_B(0X24, ctx->r4) = ctx->r14;
    uint32_t jr_target_vram_86400198 = U32(jr_target_86400198);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[47];
    uint32_t jr_section_offset = jr_target_vram_86400198 - jr_section_base;
    if (jr_section_base != 0x86400000u && jr_section_offset < 0x00004070u) {
    jr_target_vram_86400198 = 0x86400000u + jr_section_offset;
    }
    }
    if (jr_target_vram_86400198 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_86400198);
        return;
    }
    return;
    }
    // 0x8640019C: sb          $t6, 0x24($a0)
    MEM_B(0X24, ctx->r4) = ctx->r14;
;}
RECOMP_FUNC void func_81002260(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x810022E0u: goto L_810022E0;
        case 0x810022F8u: goto L_810022F8;
        case 0x8100236Cu: goto L_8100236C;
        case 0x8100239Cu: goto L_8100239C;
        case 0x810023B8u: goto L_810023B8;
        case 0x810023D4u: goto L_810023D4;
        case 0x810023E4u: goto L_810023E4;
        case 0x810023ECu: goto L_810023EC;
        case 0x810023FCu: goto L_810023FC;
        case 0x81002418u: goto L_81002418;
        case 0x81002420u: goto L_81002420;
        case 0x8100246Cu: goto L_8100246C;
        case 0x81002484u: goto L_81002484;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_81002260:
    // 0x81002260: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x81002264: sdc1        $f20, 0x0($sp)
    CHECK_FR(ctx, 20);
    SD(ctx->f20.u64, 0X0, ctx->r29);
    // 0x81002268: lui         $at, 0x8100
    ctx->r1 = S32(U32(RELOC_HI16(134, 0X46A8)) << 16);
    // 0x8100226C: lwc1        $f20, 0x46A8($at)
    ctx->f20.u32l = MEM_W(ctx->r1, (int16_t)RELOC_LO16(134, 0X46A8));
    // 0x81002270: lui         $at, 0x41A0
    ctx->r1 = S32(U32(0X41A0) << 16);
    // 0x81002274: mtc1        $at, $f18
    ctx->f18.u32l = ctx->r1;
    // 0x81002278: lui         $at, 0x3F80
    ctx->r1 = S32(U32(0X3F80) << 16);
    // 0x8100227C: mtc1        $at, $f16
    ctx->f16.u32l = ctx->r1;
    // 0x81002280: lui         $at, 0x4120
    ctx->r1 = S32(U32(0X4120) << 16);
    // 0x81002284: mtc1        $at, $f14
    ctx->f14.u32l = ctx->r1;
    // 0x81002288: lui         $at, 0x8100
    ctx->r1 = S32(U32(RELOC_HI16(134, 0X46AC)) << 16);
    // 0x8100228C: lwc1        $f12, 0x46AC($at)
    ctx->f12.u32l = MEM_W(ctx->r1, (int16_t)RELOC_LO16(134, 0X46AC));
    // 0x81002290: sw          $s2, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r18;
    // 0x81002294: sw          $s1, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r17;
    // 0x81002298: sw          $s0, 0xC($sp)
    MEM_W(0XC, ctx->r29) = ctx->r16;
    // 0x8100229C: lui         $at, 0x8100
    ctx->r1 = S32(U32(RELOC_HI16(134, 0X46B0)) << 16);
    // 0x810022A0: lui         $v1, 0x8100
    ctx->r3 = S32(U32(RELOC_HI16(134, 0X47E0)) << 16);
    // 0x810022A4: lui         $t5, 0x8100
    ctx->r13 = S32(U32(RELOC_HI16(134, 0X40DC)) << 16);
    // 0x810022A8: lui         $t4, 0x8100
    ctx->r12 = S32(U32(RELOC_HI16(134, 0X4998)) << 16);
    // 0x810022AC: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x810022B0: addiu       $t4, $t4, 0x4998
    ctx->r12 = ADD32(ctx->r12, (int16_t)RELOC_LO16(134, 0X4998));
    // 0x810022B4: addiu       $t5, $t5, 0x40DC
    ctx->r13 = ADD32(ctx->r13, (int16_t)RELOC_LO16(134, 0X40DC));
    // 0x810022B8: addiu       $v1, $v1, 0x47E0
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(134, 0X47E0));
    // 0x810022BC: lwc1        $f2, 0x46B0($at)
    ctx->f2.u32l = MEM_W(ctx->r1, (int16_t)RELOC_LO16(134, 0X46B0));
    // 0x810022C0: addiu       $s1, $zero, 0xC
    ctx->r17 = ADD32(0, 0XC);
    // 0x810022C4: addiu       $s2, $zero, 0x1
    ctx->r18 = ADD32(0, 0X1);
L_810022C8:
    // 0x810022C8: lbu         $a3, 0x0($a1)
    ctx->r7 = MEM_BU(ctx->r5, 0X0);
    // 0x810022CC: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    // 0x810022D0: addiu       $a1, $a1, 0x1
    ctx->r5 = ADD32(ctx->r5, 0X1);
    // 0x810022D4: andi        $a0, $a3, 0x80
    ctx->r4 = ctx->r7 & 0X80;
    // 0x810022D8: bne         $a0, $zero, L_810022F8
    if (ctx->r4 != 0) {
        // 0x810022DC: andi        $a3, $a3, 0x7F
        ctx->r7 = ctx->r7 & 0X7F;
            goto L_810022F8;
    }
    // 0x810022DC: andi        $a3, $a3, 0x7F
    ctx->r7 = ctx->r7 & 0X7F;
L_810022E0:
    // 0x810022E0: sh          $zero, 0x0($v1)
    MEM_H(0X0, ctx->r3) = 0;
    // 0x810022E4: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    // 0x810022E8: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    // 0x810022EC: or          $t0, $zero, $zero
    ctx->r8 = 0 | 0;
    // 0x810022F0: b           L_81002354
    // 0x810022F4: addiu       $a1, $a1, 0x6
        ctx->r5 = ADD32(ctx->r5, 0X6);
            goto L_81002354;
    // 0x810022F4: addiu       $a1, $a1, 0x6
    ctx->r5 = ADD32(ctx->r5, 0X6);
L_810022F8:
    // 0x810022F8: sh          $s2, 0x0($v1)
    MEM_H(0X0, ctx->r3) = ctx->r18;
    // 0x810022FC: lbu         $t6, 0x1($a1)
    ctx->r14 = MEM_BU(ctx->r5, 0X1);
    // 0x81002300: lbu         $t1, 0x0($a1)
    ctx->r9 = MEM_BU(ctx->r5, 0X0);
    // 0x81002304: lbu         $t8, 0x3($a1)
    ctx->r24 = MEM_BU(ctx->r5, 0X3);
    // 0x81002308: sll         $t7, $t6, 8
    ctx->r15 = S32(ctx->r14 << 8);
    // 0x8100230C: lbu         $t6, 0x5($a1)
    ctx->r14 = MEM_BU(ctx->r5, 0X5);
    // 0x81002310: lbu         $t2, 0x2($a1)
    ctx->r10 = MEM_BU(ctx->r5, 0X2);
    // 0x81002314: lbu         $t3, 0x4($a1)
    ctx->r11 = MEM_BU(ctx->r5, 0X4);
    // 0x81002318: or          $t1, $t1, $t7
    ctx->r9 = ctx->r9 | ctx->r15;
    // 0x8100231C: sll         $t9, $t8, 8
    ctx->r25 = S32(ctx->r24 << 8);
    // 0x81002320: sll         $t7, $t6, 8
    ctx->r15 = S32(ctx->r14 << 8);
    // 0x81002324: or          $t2, $t2, $t9
    ctx->r10 = ctx->r10 | ctx->r25;
    // 0x81002328: or          $t3, $t3, $t7
    ctx->r11 = ctx->r11 | ctx->r15;
    // 0x8100232C: andi        $t1, $t1, 0xFFFF
    ctx->r9 = ctx->r9 & 0XFFFF;
    // 0x81002330: andi        $t2, $t2, 0xFFFF
    ctx->r10 = ctx->r10 & 0XFFFF;
    // 0x81002334: andi        $t3, $t3, 0xFFFF
    ctx->r11 = ctx->r11 & 0XFFFF;
    // 0x81002338: sll         $a0, $t1, 16
    ctx->r4 = S32(ctx->r9 << 16);
    // 0x8100233C: sll         $a2, $t2, 16
    ctx->r6 = S32(ctx->r10 << 16);
    // 0x81002340: sll         $t0, $t3, 16
    ctx->r8 = S32(ctx->r11 << 16);
    // 0x81002344: addiu       $a1, $a1, 0x6
    ctx->r5 = ADD32(ctx->r5, 0X6);
    // 0x81002348: sra         $a0, $a0, 16
    ctx->r4 = S32(SIGNED(ctx->r4) >> 16);
    // 0x8100234C: sra         $a2, $a2, 16
    ctx->r6 = S32(SIGNED(ctx->r6) >> 16);
    // 0x81002350: sra         $t0, $t0, 16
    ctx->r8 = S32(SIGNED(ctx->r8) >> 16);
L_81002354:
    // 0x81002354: sh          $a3, 0x28($v1)
    MEM_H(0X28, ctx->r3) = ctx->r7;
    // 0x81002358: lh          $t8, 0x1A($s0)
    ctx->r24 = MEM_H(ctx->r16, 0X1A);
    // 0x8100235C: addiu       $t9, $t8, -0x4D
    ctx->r25 = ADD32(ctx->r24, -0X4D);
    // 0x81002360: sltiu       $at, $t9, 0x46
    ctx->r1 = ctx->r25 < 0X46 ? 1 : 0;
    // 0x81002364: beq         $at, $zero, L_81002420
    if (ctx->r1 == 0) {
        // 0x81002368: sll         $t9, $t9, 2
        ctx->r25 = S32(ctx->r25 << 2);
            goto L_81002420;
    }
    // 0x81002368: sll         $t9, $t9, 2
    ctx->r25 = S32(ctx->r25 << 2);
L_8100236C:
    // 0x8100236C: lui         $at, 0x8100
    ctx->r1 = S32(U32(RELOC_HI16(134, 0X46B4)) << 16);
    // 0x81002370: addu        $at, $at, $t9
    gpr jr_addend_81002378 = ctx->r25;
    ctx->r1 = ADD32(ctx->r1, ctx->r25);
    // 0x81002374: lw          $t9, 0x46B4($at)
    ctx->r25 = ADD32(ctx->r1, (int16_t)RELOC_LO16(134, 0X46B4));
    // 0x81002378: jr          $t9
    // 0x8100237C: nop

    switch (jr_addend_81002378 >> 2) {
        case 0: goto L_8100239C; break;
        case 1: goto L_8100239C; break;
        case 2: goto L_81002420; break;
        case 3: goto L_81002420; break;
        case 4: goto L_81002420; break;
        case 5: goto L_81002420; break;
        case 6: goto L_81002420; break;
        case 7: goto L_81002420; break;
        case 8: goto L_81002420; break;
        case 9: goto L_81002420; break;
        case 10: goto L_81002420; break;
        case 11: goto L_81002420; break;
        case 12: goto L_81002420; break;
        case 13: goto L_81002420; break;
        case 14: goto L_81002420; break;
        case 15: goto L_81002418; break;
        case 16: goto L_81002420; break;
        case 17: goto L_81002420; break;
        case 18: goto L_81002420; break;
        case 19: goto L_81002420; break;
        case 20: goto L_81002420; break;
        case 21: goto L_81002420; break;
        case 22: goto L_81002420; break;
        case 23: goto L_81002420; break;
        case 24: goto L_81002420; break;
        case 25: goto L_81002420; break;
        case 26: goto L_81002420; break;
        case 27: goto L_81002420; break;
        case 28: goto L_81002420; break;
        case 29: goto L_81002420; break;
        case 30: goto L_81002420; break;
        case 31: goto L_81002420; break;
        case 32: goto L_810023FC; break;
        case 33: goto L_810023FC; break;
        case 34: goto L_81002420; break;
        case 35: goto L_81002420; break;
        case 36: goto L_81002420; break;
        case 37: goto L_81002420; break;
        case 38: goto L_81002420; break;
        case 39: goto L_81002420; break;
        case 40: goto L_81002420; break;
        case 41: goto L_81002420; break;
        case 42: goto L_81002420; break;
        case 43: goto L_81002420; break;
        case 44: goto L_81002420; break;
        case 45: goto L_81002420; break;
        case 46: goto L_81002420; break;
        case 47: goto L_81002420; break;
        case 48: goto L_81002420; break;
        case 49: goto L_81002420; break;
        case 50: goto L_81002420; break;
        case 51: goto L_81002420; break;
        case 52: goto L_81002420; break;
        case 53: goto L_81002420; break;
        case 54: goto L_81002420; break;
        case 55: goto L_81002420; break;
        case 56: goto L_81002420; break;
        case 57: goto L_810023B8; break;
        case 58: goto L_81002420; break;
        case 59: goto L_81002420; break;
        case 60: goto L_81002420; break;
        case 61: goto L_81002420; break;
        case 62: goto L_81002420; break;
        case 63: goto L_81002420; break;
        case 64: goto L_81002420; break;
        case 65: goto L_81002420; break;
        case 66: goto L_81002420; break;
        case 67: goto L_810023B8; break;
        case 68: goto L_81002420; break;
        case 69: goto L_81002380; break;
        default: switch_error(__func__, 0x81002378, 0x810046B4);
    }
    // 0x8100237C: nop

L_81002380:
    // 0x81002380: lh          $t6, 0x28($v1)
    ctx->r14 = MEM_H(ctx->r3, 0X28);
    // 0x81002384: mtc1        $t6, $f4
    ctx->f4.u32l = ctx->r14;
    // 0x81002388: nop

    // 0x8100238C: cvt.s.w     $f6, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    ctx->f6.fl = CVT_S_W(ctx->f4.u32l);
    // 0x81002390: mul.s       $f8, $f6, $f2
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f8.fl = MUL_S(ctx->f6.fl, ctx->f2.fl);
    // 0x81002394: b           L_81002424
    // 0x81002398: add.s       $f0, $f8, $f12
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = ctx->f8.fl + ctx->f12.fl;
            goto L_81002424;
    // 0x81002398: add.s       $f0, $f8, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f0.fl = ctx->f8.fl + ctx->f12.fl;
L_8100239C:
    // 0x8100239C: lh          $t7, 0x28($v1)
    ctx->r15 = MEM_H(ctx->r3, 0X28);
    // 0x810023A0: mtc1        $t7, $f10
    ctx->f10.u32l = ctx->r15;
    // 0x810023A4: nop

    // 0x810023A8: cvt.s.w     $f4, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    ctx->f4.fl = CVT_S_W(ctx->f10.u32l);
    // 0x810023AC: mul.s       $f6, $f4, $f2
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f6.fl = MUL_S(ctx->f4.fl, ctx->f2.fl);
    // 0x810023B0: b           L_81002424
    // 0x810023B4: add.s       $f0, $f6, $f20
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = ctx->f6.fl + ctx->f20.fl;
            goto L_81002424;
    // 0x810023B4: add.s       $f0, $f6, $f20
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 20);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f20.fl); 
    ctx->f0.fl = ctx->f6.fl + ctx->f20.fl;
L_810023B8:
    // 0x810023B8: lh          $t8, 0x28($v1)
    ctx->r24 = MEM_H(ctx->r3, 0X28);
    // 0x810023BC: div         $zero, $t8, $s1
    lo = S32(S64(S32(ctx->r24)) / S64(S32(ctx->r17))); hi = S32(S64(S32(ctx->r24)) % S64(S32(ctx->r17)));
    // 0x810023C0: mfhi        $t9
    ctx->r25 = hi;
    // 0x810023C4: sll         $t6, $t9, 2
    ctx->r14 = S32(ctx->r25 << 2);
    // 0x810023C8: addu        $t7, $t5, $t6
    ctx->r15 = ADD32(ctx->r13, ctx->r14);
    // 0x810023CC: bne         $s1, $zero, L_810023D8
    if (ctx->r17 != 0) {
        // 0x810023D0: nop
    
            goto L_810023D8;
    }
    // 0x810023D0: nop

L_810023D4:
    // 0x810023D4: break       7
    do_break(2164270036);
L_810023D8:
    // 0x810023D8: addiu       $at, $zero, -0x1
    ctx->r1 = ADD32(0, -0X1);
    // 0x810023DC: bne         $s1, $at, L_810023F0
    if (ctx->r17 != ctx->r1) {
        // 0x810023E0: lui         $at, 0x8000
        ctx->r1 = S32(U32(0X8000) << 16);
            goto L_810023F0;
    }
    // 0x810023E0: lui         $at, 0x8000
    ctx->r1 = S32(U32(0X8000) << 16);
L_810023E4:
    // 0x810023E4: bne         $t8, $at, L_810023F0
    if (ctx->r24 != ctx->r1) {
        // 0x810023E8: nop
    
            goto L_810023F0;
    }
    // 0x810023E8: nop

L_810023EC:
    // 0x810023EC: break       6
    do_break(2164270060);
L_810023F0:
    // 0x810023F0: lwc1        $f0, 0x0($t7)
    ctx->f0.u32l = MEM_W(ctx->r15, 0X0);
    // 0x810023F4: b           L_81002428
    // 0x810023F8: mtc1        $a0, $f6
        ctx->f6.u32l = ctx->r4;
            goto L_81002428;
    // 0x810023F8: mtc1        $a0, $f6
    ctx->f6.u32l = ctx->r4;
L_810023FC:
    // 0x810023FC: lh          $t8, 0x28($v1)
    ctx->r24 = MEM_H(ctx->r3, 0X28);
    // 0x81002400: mtc1        $t8, $f8
    ctx->f8.u32l = ctx->r24;
    // 0x81002404: nop

    // 0x81002408: cvt.s.w     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    ctx->f10.fl = CVT_S_W(ctx->f8.u32l);
    // 0x8100240C: mul.s       $f4, $f10, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f4.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
    // 0x81002410: b           L_81002424
    // 0x81002414: add.s       $f0, $f4, $f16
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f0.fl = ctx->f4.fl + ctx->f16.fl;
            goto L_81002424;
    // 0x81002414: add.s       $f0, $f4, $f16
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f0.fl = ctx->f4.fl + ctx->f16.fl;
L_81002418:
    // 0x81002418: b           L_81002424
    // 0x8100241C: mov.s       $f0, $f18
        CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    ctx->f0.fl = ctx->f18.fl;
            goto L_81002424;
    // 0x8100241C: mov.s       $f0, $f18
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    ctx->f0.fl = ctx->f18.fl;
L_81002420:
    // 0x81002420: mov.s       $f0, $f16
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    ctx->f0.fl = ctx->f16.fl;
L_81002424:
    // 0x81002424: mtc1        $a0, $f6
    ctx->f6.u32l = ctx->r4;
L_81002428:
    // 0x81002428: mtc1        $a2, $f4
    ctx->f4.u32l = ctx->r6;
    // 0x8100242C: addiu       $v1, $v1, 0x2C
    ctx->r3 = ADD32(ctx->r3, 0X2C);
    // 0x81002430: cvt.s.w     $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.fl = CVT_S_W(ctx->f6.u32l);
    // 0x81002434: swc1        $f0, 0x1C($v0)
    MEM_W(0X1C, ctx->r2) = ctx->f0.u32l;
    // 0x81002438: swc1        $f0, 0x20($v0)
    MEM_W(0X20, ctx->r2) = ctx->f0.u32l;
    // 0x8100243C: swc1        $f0, 0x24($v0)
    MEM_W(0X24, ctx->r2) = ctx->f0.u32l;
    // 0x81002440: cvt.s.w     $f6, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    ctx->f6.fl = CVT_S_W(ctx->f4.u32l);
    // 0x81002444: div.s       $f10, $f8, $f14
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f10.fl = DIV_S(ctx->f8.fl, ctx->f14.fl);
    // 0x81002448: div.s       $f8, $f6, $f14
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f8.fl = DIV_S(ctx->f6.fl, ctx->f14.fl);
    // 0x8100244C: swc1        $f10, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->f10.u32l;
    // 0x81002450: mtc1        $t0, $f10
    ctx->f10.u32l = ctx->r8;
    // 0x81002454: nop

    // 0x81002458: cvt.s.w     $f4, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    ctx->f4.fl = CVT_S_W(ctx->f10.u32l);
    // 0x8100245C: div.s       $f6, $f4, $f14
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f14.fl); 
    ctx->f6.fl = DIV_S(ctx->f4.fl, ctx->f14.fl);
    // 0x81002460: swc1        $f8, 0x8($v0)
    MEM_W(0X8, ctx->r2) = ctx->f8.u32l;
    // 0x81002464: bne         $v1, $t4, L_810022C8
    if (ctx->r3 != ctx->r12) {
        // 0x81002468: swc1        $f6, 0xC($v0)
        MEM_W(0XC, ctx->r2) = ctx->f6.u32l;
        RECOMP_LOOP_CHECKPOINT_VRAM(0x81002464u)
            goto L_810022C8;
    }
    // 0x81002468: swc1        $f6, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->f6.u32l;
L_8100246C:
    // 0x8100246C: ldc1        $f20, 0x0($sp)
    CHECK_FR(ctx, 20);
    ctx->f20.u64 = LD(ctx->r29, 0X0);
    // 0x81002470: lw          $s0, 0xC($sp)
    ctx->r16 = MEM_W(ctx->r29, 0XC);
    // 0x81002474: lw          $s1, 0x10($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X10);
    // 0x81002478: lw          $s2, 0x14($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X14);
    // 0x8100247C: jr          $ra
    {
    gpr jr_target_8100247C = ctx->r31;
    // 0x81002480: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    uint32_t jr_target_vram_8100247C = U32(jr_target_8100247C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[134];
    uint32_t jr_section_offset = jr_target_vram_8100247C - jr_section_base;
    if (jr_section_base != 0x81000000u && jr_section_offset < 0x000047E0u) {
    jr_target_vram_8100247C = 0x81000000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8100247C) {
    case 0x810022C8u: goto L_810022C8;
    case 0x810022E0u: goto L_810022E0;
    case 0x810022F8u: goto L_810022F8;
    case 0x81002354u: goto L_81002354;
    case 0x8100236Cu: goto L_8100236C;
    case 0x81002380u: goto L_81002380;
    case 0x8100239Cu: goto L_8100239C;
    case 0x810023B8u: goto L_810023B8;
    case 0x810023D4u: goto L_810023D4;
    case 0x810023D8u: goto L_810023D8;
    case 0x810023E4u: goto L_810023E4;
    case 0x810023ECu: goto L_810023EC;
    case 0x810023F0u: goto L_810023F0;
    case 0x810023FCu: goto L_810023FC;
    case 0x81002418u: goto L_81002418;
    case 0x81002420u: goto L_81002420;
    case 0x81002424u: goto L_81002424;
    case 0x81002428u: goto L_81002428;
    case 0x8100246Cu: goto L_8100246C;
    case 0x81002484u: goto L_81002484;
    default: break;
    }
    if (jr_target_vram_8100247C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8100247C);
        return;
    }
    return;
    }
    // 0x81002480: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
L_81002484:
    // 0x81002484: nop

    // 0x81002488: nop

    // 0x8100248C: nop

    if (0x81002490u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_81002490, 0x81002490u);
    return;
;}
RECOMP_FUNC void func_8120BA60(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8120BA68u: goto L_8120BA68;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8120BA60:
    // 0x8120BA60: jal         0x8120A6A0
    ctx->r31 = 0x8120BA68u;
    // 0x8120BA64: addiu       $t0, $s6, -0x1
    ctx->r8 = ADD32(ctx->r22, -0X1);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8120A6A0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8120BA68u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8120BA68;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8120BA68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8120BA68;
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
    // 0x8120BA64: addiu       $t0, $s6, -0x1
    ctx->r8 = ADD32(ctx->r22, -0X1);
    after_0:
L_8120BA68:
    // 0x8120BA68: and         $s0, $s0, $t0
    ctx->r16 = ctx->r16 & ctx->r8;
    // 0x8120BA6C: j           L_8120A73C
    // 0x8120BA70: ori         $fp, $s0, 0x200
    ctx->r30 = ctx->r16 | 0X200;
    if (0x8120A73Cu == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, static_9_8120A73C, 0x8120A73Cu);
    return;
    // 0x8120BA70: ori         $fp, $s0, 0x200
    ctx->r30 = ctx->r16 | 0X200;
;}
RECOMP_FUNC void func_8120B900(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8120B900:
    // 0x8120B900: xor         $s0, $s0, $s0
    ctx->r16 = ctx->r16 ^ ctx->r16;
    // 0x8120B904: j           L_8120A73C
    // 0x8120B908: andi        $fp, $s0, 0xFF
    ctx->r30 = ctx->r16 & 0XFF;
    if (0x8120A73Cu == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, static_9_8120A73C, 0x8120A73Cu);
    return;
    // 0x8120B908: andi        $fp, $s0, 0xFF
    ctx->r30 = ctx->r16 & 0XFF;
;}
RECOMP_FUNC void func_84B07058(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x84B070DCu: goto L_84B070DC;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_84B07058:
    // 0x84B07058: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x84B0705C: sw          $a1, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r5;
    // 0x84B07060: lh          $t6, 0x26($sp)
    ctx->r14 = MEM_H(ctx->r29, 0X26);
    // 0x84B07064: addiu       $t7, $zero, 0x10
    ctx->r15 = ADD32(0, 0X10);
    // 0x84B07068: lui         $at, 0x4140
    ctx->r1 = S32(U32(0X4140) << 16);
    // 0x84B0706C: subu        $t8, $t7, $t6
    ctx->r24 = SUB32(ctx->r15, ctx->r14);
    // 0x84B07070: mtc1        $t8, $f4
    ctx->f4.u32l = ctx->r24;
    // 0x84B07074: mtc1        $at, $f8
    ctx->f8.u32l = ctx->r1;
    // 0x84B07078: sll         $t9, $t6, 14
    ctx->r25 = S32(ctx->r14 << 14);
    // 0x84B0707C: cvt.s.w     $f6, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    ctx->f6.fl = CVT_S_W(ctx->f4.u32l);
    // 0x84B07080: andi        $t0, $t9, 0xFFFF
    ctx->r8 = ctx->r25 & 0XFFFF;
    // 0x84B07084: sra         $t1, $t0, 4
    ctx->r9 = S32(SIGNED(ctx->r8) >> 4);
    // 0x84B07088: sll         $t2, $t1, 2
    ctx->r10 = S32(ctx->r9 << 2);
    // 0x84B0708C: lui         $at, 0x8007
    ctx->r1 = S32(U32(0X8007) << 16);
    // 0x84B07090: addu        $at, $at, $t2
    ctx->r1 = ADD32(ctx->r1, ctx->r10);
    // 0x84B07094: div.s       $f0, $f6, $f8
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f0.fl = DIV_S(ctx->f6.fl, ctx->f8.fl);
    // 0x84B07098: lwc1        $f10, -0x6810($at)
    ctx->f10.u32l = MEM_W(ctx->r1, -0X6810);
    // 0x84B0709C: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x84B070A0: sw          $a0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r4;
    // 0x84B070A4: lw          $t4, 0x8($a0)
    ctx->r12 = MEM_W(ctx->r4, 0X8);
    // 0x84B070A8: lui         $a2, 0x4390
    ctx->r6 = S32(U32(0X4390) << 16);
    // 0x84B070AC: ori         $a2, $a2, 0x8000
    ctx->r6 = ctx->r6 | 0X8000;
    // 0x84B070B0: or          $a3, $zero, $zero
    ctx->r7 = 0 | 0;
    // 0x84B070B4: mul.s       $f16, $f0, $f0
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f16.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x84B070B8: nop

    // 0x84B070BC: mul.s       $f18, $f10, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f18.fl = MUL_S(ctx->f10.fl, ctx->f16.fl);
    // 0x84B070C0: swc1        $f18, 0xB8($t4)
    MEM_W(0XB8, ctx->r12) = ctx->f18.u32l;
    // 0x84B070C4: lw          $t5, 0x20($sp)
    ctx->r13 = MEM_W(ctx->r29, 0X20);
    // 0x84B070C8: lw          $v0, 0x8($t5)
    ctx->r2 = MEM_W(ctx->r13, 0X8);
    // 0x84B070CC: sw          $zero, 0x10($sp)
    MEM_W(0X10, ctx->r29) = 0;
    // 0x84B070D0: addiu       $a0, $v0, 0xB4
    ctx->r4 = ADD32(ctx->r2, 0XB4);
    // 0x84B070D4: jal         0x80010354
    ctx->r31 = 0x84B070DCu;
    // 0x84B070D8: addiu       $a1, $v0, 0xA8
    ctx->r5 = ADD32(ctx->r2, 0XA8);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80010354(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84B070DCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84B070DC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84B070DCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84B070DC;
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
    // 0x84B070D8: addiu       $a1, $v0, 0xA8
    ctx->r5 = ADD32(ctx->r2, 0XA8);
    after_0:
L_84B070DC:
    // 0x84B070DC: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x84B070E0: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x84B070E4: jr          $ra
    {
    gpr jr_target_84B070E4 = ctx->r31;
    // 0x84B070E8: nop

    uint32_t jr_target_vram_84B070E4 = U32(jr_target_84B070E4);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[263];
    uint32_t jr_section_offset = jr_target_vram_84B070E4 - jr_section_base;
    if (jr_section_base != 0x84B00000u && jr_section_offset < 0x00019910u) {
    jr_target_vram_84B070E4 = 0x84B00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_84B070E4) {
    case 0x84B070DCu: goto L_84B070DC;
    default: break;
    }
    if (jr_target_vram_84B070E4 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_84B070E4);
        return;
    }
    return;
    }
    // 0x84B070E8: nop

;}
RECOMP_FUNC void func_8004B094(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8004B0B4u: goto L_8004B0B4;
        case 0x8004B144u: goto L_8004B144;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8004B094:
    // 0x8004B094: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x8004B098: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8004B09C: bne         $a0, $zero, L_8004B0A8
    if (ctx->r4 != 0) {
        // 0x8004B0A0: or          $a1, $a0, $zero
        ctx->r5 = ctx->r4 | 0;
            goto L_8004B0A8;
    }
    // 0x8004B0A0: or          $a1, $a0, $zero
    ctx->r5 = ctx->r4 | 0;
    // 0x8004B0A4: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
L_8004B0A8:
    // 0x8004B0A8: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x8004B0AC: jal         0x80056C10
    ctx->r31 = 0x8004B0B4u;
    // 0x8004B0B0: sw          $a1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r5;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056C10)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8004B0B4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8004B0B4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004B0B4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004B0B4;
            case 0x8004B144u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004B144;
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
    // 0x8004B0B0: sw          $a1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r5;
    after_0:
L_8004B0B4:
    // 0x8004B0B4: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x8004B0B8: lw          $t6, -0x71A0($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X71A0);
    // 0x8004B0BC: lui         $v1, 0x8007
    ctx->r3 = S32(U32(0X8007) << 16);
    // 0x8004B0C0: addiu       $v1, $v1, 0x7DD4
    ctx->r3 = ADD32(ctx->r3, 0X7DD4);
    // 0x8004B0C4: mtc1        $t6, $f4
    ctx->f4.u32l = ctx->r14;
    // 0x8004B0C8: lui         $t7, 0x8008
    ctx->r15 = S32(U32(0X8008) << 16);
    // 0x8004B0CC: lw          $a1, 0x18($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X18);
    // 0x8004B0D0: cvt.s.w     $f6, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    ctx->f6.fl = CVT_S_W(ctx->f4.u32l);
    // 0x8004B0D4: lui         $a2, 0x8007
    ctx->r6 = S32(U32(0X8007) << 16);
    // 0x8004B0D8: mtc1        $a1, $f16
    ctx->f16.u32l = ctx->r5;
    // 0x8004B0DC: addiu       $a2, $a2, 0x7DDC
    ctx->r6 = ADD32(ctx->r6, 0X7DDC);
    // 0x8004B0E0: lui         $at, 0x4F80
    ctx->r1 = S32(U32(0X4F80) << 16);
    // 0x8004B0E4: cvt.s.w     $f0, $f16
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    ctx->f0.fl = CVT_S_W(ctx->f16.u32l);
    // 0x8004B0E8: swc1        $f6, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->f6.u32l;
    // 0x8004B0EC: lw          $t7, -0x719C($t7)
    ctx->r15 = MEM_W(ctx->r15, -0X719C);
    // 0x8004B0F0: mtc1        $t7, $f8
    ctx->f8.u32l = ctx->r15;
    // 0x8004B0F4: nop

    // 0x8004B0F8: cvt.s.w     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    ctx->f10.fl = CVT_S_W(ctx->f8.u32l);
    // 0x8004B0FC: bgez        $a1, L_8004B110
    if (SIGNED(ctx->r5) >= 0) {
        // 0x8004B100: swc1        $f10, 0x0($a2)
        MEM_W(0X0, ctx->r6) = ctx->f10.u32l;
            goto L_8004B110;
    }
    // 0x8004B100: swc1        $f10, 0x0($a2)
    MEM_W(0X0, ctx->r6) = ctx->f10.u32l;
    // 0x8004B104: mtc1        $at, $f18
    ctx->f18.u32l = ctx->r1;
    // 0x8004B108: nop

    // 0x8004B10C: add.s       $f0, $f0, $f18
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f0.fl = ctx->f0.fl + ctx->f18.fl;
L_8004B110:
    // 0x8004B110: lwc1        $f4, 0x0($v1)
    ctx->f4.u32l = MEM_W(ctx->r3, 0X0);
    // 0x8004B114: lui         $at, 0x8007
    ctx->r1 = S32(U32(0X8007) << 16);
    // 0x8004B118: addiu       $t8, $zero, 0x1
    ctx->r24 = ADD32(0, 0X1);
    // 0x8004B11C: div.s       $f6, $f4, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = DIV_S(ctx->f4.fl, ctx->f0.fl);
    // 0x8004B120: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x8004B124: swc1        $f6, 0x7DD8($at)
    MEM_W(0X7DD8, ctx->r1) = ctx->f6.u32l;
    // 0x8004B128: lwc1        $f8, 0x0($a2)
    ctx->f8.u32l = MEM_W(ctx->r6, 0X0);
    // 0x8004B12C: lui         $at, 0x8007
    ctx->r1 = S32(U32(0X8007) << 16);
    // 0x8004B130: div.s       $f10, $f8, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = DIV_S(ctx->f8.fl, ctx->f0.fl);
    // 0x8004B134: swc1        $f10, 0x7DE0($at)
    MEM_W(0X7DE0, ctx->r1) = ctx->f10.u32l;
    // 0x8004B138: lui         $at, 0x8007
    ctx->r1 = S32(U32(0X8007) << 16);
    // 0x8004B13C: jal         0x80056C10
    ctx->r31 = 0x8004B144u;
    // 0x8004B140: sb          $t8, 0x7DE4($at)
    MEM_B(0X7DE4, ctx->r1) = ctx->r24;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056C10)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8004B144u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8004B144;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004B0B4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004B0B4;
            case 0x8004B144u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004B144;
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
    // 0x8004B140: sb          $t8, 0x7DE4($at)
    MEM_B(0X7DE4, ctx->r1) = ctx->r24;
    after_1:
L_8004B144:
    // 0x8004B144: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8004B148: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x8004B14C: jr          $ra
    {
    gpr jr_target_8004B14C = ctx->r31;
    // 0x8004B150: nop

    uint32_t jr_target_vram_8004B14C = U32(jr_target_8004B14C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8004B14C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8004B14C = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8004B14C) {
    case 0x8004B0A8u: goto L_8004B0A8;
    case 0x8004B0B4u: goto L_8004B0B4;
    case 0x8004B110u: goto L_8004B110;
    case 0x8004B144u: goto L_8004B144;
    default: break;
    }
    if (jr_target_vram_8004B14C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8004B14C);
        return;
    }
    return;
    }
    // 0x8004B150: nop

;}
RECOMP_FUNC void func_810002DC(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x81000300u: goto L_81000300;
        case 0x81000320u: goto L_81000320;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_810002DC:
    // 0x810002DC: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x810002E0: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x810002E4: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x810002E8: bne         $a0, $at, L_81000320
    if (ctx->r4 != ctx->r1) {
        // 0x810002EC: sw          $a1, 0x24($sp)
        MEM_W(0X24, ctx->r29) = ctx->r5;
            goto L_81000320;
    }
    // 0x810002EC: sw          $a1, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r5;
    // 0x810002F0: lw          $t7, 0x14($a1)
    ctx->r15 = MEM_W(ctx->r5, 0X14);
    // 0x810002F4: addiu       $a0, $zero, 0x50
    ctx->r4 = ADD32(0, 0X50);
    // 0x810002F8: jal         0x80005F5C
    ctx->r31 = 0x81000300u;
    // 0x810002FC: sw          $t7, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r15;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80005F5C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x81000300u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_81000300;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x81000300u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_81000300;
            case 0x81000320u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_81000320;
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
    // 0x810002FC: sw          $t7, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r15;
    after_0:
L_81000300:
    // 0x81000300: lw          $t8, 0x24($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X24);
    // 0x81000304: lui         $a2, 0x8007
    ctx->r6 = S32(U32(0X8007) << 16);
    // 0x81000308: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x8100030C: sw          $v0, 0x18($t8)
    MEM_W(0X18, ctx->r24) = ctx->r2;
    // 0x81000310: lhu         $a2, -0xF7C($a2)
    ctx->r6 = MEM_HU(ctx->r6, -0XF7C);
    // 0x81000314: lw          $a1, 0x18($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X18);
    // 0x81000318: jal         0x81000200
    ctx->r31 = 0x81000320u;
    // 0x8100031C: andi        $a2, $a2, 0x7
    ctx->r6 = ctx->r6 & 0X7;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_81000200(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x81000320u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_81000320;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x81000300u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_81000300;
            case 0x81000320u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_81000320;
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
    // 0x8100031C: andi        $a2, $a2, 0x7
    ctx->r6 = ctx->r6 & 0X7;
    after_1:
L_81000320:
    // 0x81000320: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x81000324: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x81000328: jr          $ra
    {
    gpr jr_target_81000328 = ctx->r31;
    // 0x8100032C: nop

    uint32_t jr_target_vram_81000328 = U32(jr_target_81000328);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[134];
    uint32_t jr_section_offset = jr_target_vram_81000328 - jr_section_base;
    if (jr_section_base != 0x81000000u && jr_section_offset < 0x000047E0u) {
    jr_target_vram_81000328 = 0x81000000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_81000328) {
    case 0x81000300u: goto L_81000300;
    case 0x81000320u: goto L_81000320;
    default: break;
    }
    if (jr_target_vram_81000328 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_81000328);
        return;
    }
    return;
    }
    // 0x8100032C: nop

;}
RECOMP_FUNC void func_81201FBC(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8120202Cu: goto L_8120202C;
        case 0x81202068u: goto L_81202068;
        case 0x8120209Cu: goto L_8120209C;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_81201FBC:
    // 0x81201FBC: addiu       $sp, $sp, -0x38
    ctx->r29 = ADD32(ctx->r29, -0X38);
    // 0x81201FC0: addiu       $v0, $a2, -0x8
    ctx->r2 = ADD32(ctx->r6, -0X8);
    // 0x81201FC4: sw          $s5, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r21;
    // 0x81201FC8: slti        $at, $v0, 0x9
    ctx->r1 = SIGNED(ctx->r2) < 0X9 ? 1 : 0;
    // 0x81201FCC: or          $s5, $a1, $zero
    ctx->r21 = ctx->r5 | 0;
    // 0x81201FD0: sw          $ra, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r31;
    // 0x81201FD4: sw          $s4, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r20;
    // 0x81201FD8: sw          $s3, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r19;
    // 0x81201FDC: sw          $s2, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r18;
    // 0x81201FE0: sw          $s1, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r17;
    // 0x81201FE4: sw          $s0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r16;
    // 0x81201FE8: sw          $a0, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r4;
    // 0x81201FEC: bne         $at, $zero, L_8120203C
    if (ctx->r1 != 0) {
        // 0x81201FF0: sw          $a2, 0x40($sp)
        MEM_W(0X40, ctx->r29) = ctx->r6;
            goto L_8120203C;
    }
    // 0x81201FF0: sw          $a2, 0x40($sp)
    MEM_W(0X40, ctx->r29) = ctx->r6;
    // 0x81201FF4: lui         $s3, 0x8123
    ctx->r19 = S32(U32(RELOC_HI16(9, 0X2C748)) << 16);
    // 0x81201FF8: addiu       $s3, $s3, -0x38B8
    ctx->r19 = ADD32(ctx->r19, (int16_t)RELOC_LO16(9, 0X2C748));
    // 0x81201FFC: addiu       $s0, $zero, 0x10
    ctx->r16 = ADD32(0, 0X10);
    // 0x81202000: addiu       $s1, $a0, 0x10
    ctx->r17 = ADD32(ctx->r4, 0X10);
    // 0x81202004: sll         $s2, $v0, 1
    ctx->r18 = S32(ctx->r2 << 1);
    // 0x81202008: ori         $s4, $zero, 0x9890
    ctx->r20 = 0 | 0X9890;
L_8120200C:
    // 0x8120200C: lw          $t6, 0x0($s3)
    ctx->r14 = MEM_W(ctx->r19, 0X0);
    // 0x81202010: addiu       $t7, $zero, 0x10
    ctx->r15 = ADD32(0, 0X10);
    // 0x81202014: sw          $t7, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r15;
    // 0x81202018: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    // 0x8120201C: or          $a2, $s5, $zero
    ctx->r6 = ctx->r21 | 0;
    // 0x81202020: addiu       $a3, $zero, 0x8
    ctx->r7 = ADD32(0, 0X8);
    // 0x81202024: jal         0x812018C0
    ctx->r31 = 0x8120202Cu;
    // 0x81202028: addu        $a1, $t6, $s4
    ctx->r5 = ADD32(ctx->r14, ctx->r20);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_812018C0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8120202Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8120202C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8120202Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8120202C;
            case 0x81202068u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_81202068;
            case 0x8120209Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8120209C;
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
    // 0x81202028: addu        $a1, $t6, $s4
    ctx->r5 = ADD32(ctx->r14, ctx->r20);
    after_0:
L_8120202C:
    // 0x8120202C: addiu       $s0, $s0, 0x10
    ctx->r16 = ADD32(ctx->r16, 0X10);
    // 0x81202030: slt         $at, $s0, $s2
    ctx->r1 = SIGNED(ctx->r16) < SIGNED(ctx->r18) ? 1 : 0;
    // 0x81202034: bne         $at, $zero, L_8120200C
    if (ctx->r1 != 0) {
        // 0x81202038: addiu       $s1, $s1, 0x10
        ctx->r17 = ADD32(ctx->r17, 0X10);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x81202034u)
            goto L_8120200C;
    }
    // 0x81202038: addiu       $s1, $s1, 0x10
    ctx->r17 = ADD32(ctx->r17, 0X10);
L_8120203C:
    // 0x8120203C: lui         $s3, 0x8123
    ctx->r19 = S32(U32(RELOC_HI16(9, 0X2C748)) << 16);
    // 0x81202040: addiu       $s3, $s3, -0x38B8
    ctx->r19 = ADD32(ctx->r19, (int16_t)RELOC_LO16(9, 0X2C748));
    // 0x81202044: lw          $a1, 0x0($s3)
    ctx->r5 = MEM_W(ctx->r19, 0X0);
    // 0x81202048: ori         $at, $zero, 0x9790
    ctx->r1 = 0 | 0X9790;
    // 0x8120204C: addiu       $t8, $zero, 0x10
    ctx->r24 = ADD32(0, 0X10);
    // 0x81202050: sw          $t8, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r24;
    // 0x81202054: lw          $a0, 0x38($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X38);
    // 0x81202058: or          $a2, $s5, $zero
    ctx->r6 = ctx->r21 | 0;
    // 0x8120205C: addiu       $a3, $zero, 0x8
    ctx->r7 = ADD32(0, 0X8);
    // 0x81202060: jal         0x812018C0
    ctx->r31 = 0x81202068u;
    // 0x81202064: addu        $a1, $a1, $at
    ctx->r5 = ADD32(ctx->r5, ctx->r1);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_812018C0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x81202068u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_81202068;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8120202Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8120202C;
            case 0x81202068u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_81202068;
            case 0x8120209Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8120209C;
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
    // 0x81202064: addu        $a1, $a1, $at
    ctx->r5 = ADD32(ctx->r5, ctx->r1);
    after_1:
L_81202068:
    // 0x81202068: lw          $t9, 0x40($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X40);
    // 0x8120206C: lw          $t1, 0x38($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X38);
    // 0x81202070: lw          $a1, 0x0($s3)
    ctx->r5 = MEM_W(ctx->r19, 0X0);
    // 0x81202074: sll         $t0, $t9, 1
    ctx->r8 = S32(ctx->r25 << 1);
    // 0x81202078: ori         $at, $zero, 0x9990
    ctx->r1 = 0 | 0X9990;
    // 0x8120207C: addiu       $t2, $zero, 0x10
    ctx->r10 = ADD32(0, 0X10);
    // 0x81202080: addu        $a0, $t0, $t1
    ctx->r4 = ADD32(ctx->r8, ctx->r9);
    // 0x81202084: addiu       $a0, $a0, -0x10
    ctx->r4 = ADD32(ctx->r4, -0X10);
    // 0x81202088: sw          $t2, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r10;
    // 0x8120208C: or          $a2, $s5, $zero
    ctx->r6 = ctx->r21 | 0;
    // 0x81202090: addiu       $a3, $zero, 0x8
    ctx->r7 = ADD32(0, 0X8);
    // 0x81202094: jal         0x812018C0
    ctx->r31 = 0x8120209Cu;
    // 0x81202098: addu        $a1, $a1, $at
    ctx->r5 = ADD32(ctx->r5, ctx->r1);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_812018C0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8120209Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8120209C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8120202Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8120202C;
            case 0x81202068u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_81202068;
            case 0x8120209Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8120209C;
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
    // 0x81202098: addu        $a1, $a1, $at
    ctx->r5 = ADD32(ctx->r5, ctx->r1);
    after_2:
L_8120209C:
    // 0x8120209C: lw          $ra, 0x34($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X34);
    // 0x812020A0: lw          $s0, 0x1C($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X1C);
    // 0x812020A4: lw          $s1, 0x20($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X20);
    // 0x812020A8: lw          $s2, 0x24($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X24);
    // 0x812020AC: lw          $s3, 0x28($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X28);
    // 0x812020B0: lw          $s4, 0x2C($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X2C);
    // 0x812020B4: lw          $s5, 0x30($sp)
    ctx->r21 = MEM_W(ctx->r29, 0X30);
    // 0x812020B8: jr          $ra
    {
    gpr jr_target_812020B8 = ctx->r31;
    // 0x812020BC: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
    uint32_t jr_target_vram_812020B8 = U32(jr_target_812020B8);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[9];
    uint32_t jr_section_offset = jr_target_vram_812020B8 - jr_section_base;
    if (jr_section_base != 0x81200000u && jr_section_offset < 0x0002B1E0u) {
    jr_target_vram_812020B8 = 0x81200000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_812020B8) {
    case 0x8120200Cu: goto L_8120200C;
    case 0x8120202Cu: goto L_8120202C;
    case 0x8120203Cu: goto L_8120203C;
    case 0x81202068u: goto L_81202068;
    case 0x8120209Cu: goto L_8120209C;
    default: break;
    }
    if (jr_target_vram_812020B8 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_812020B8);
        return;
    }
    return;
    }
    // 0x812020BC: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
;}
RECOMP_FUNC void func_84356148(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x84356190u: goto L_84356190;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_84356148:
    // 0x84356148: addiu       $sp, $sp, -0x30
    ctx->r29 = ADD32(ctx->r29, -0X30);
    // 0x8435614C: sw          $ra, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r31;
    // 0x84356150: lui         $a1, 0x8435
    ctx->r5 = S32(U32(RELOC_HI16(259, 0X53098)) << 16);
    // 0x84356154: lui         $a2, 0x8438
    ctx->r6 = S32(U32(RELOC_HI16(259, 0X86370)) << 16);
    // 0x84356158: addiu       $t6, $zero, 0x1
    ctx->r14 = ADD32(0, 0X1);
    // 0x8435615C: addiu       $t7, $zero, 0x11
    ctx->r15 = ADD32(0, 0X11);
    // 0x84356160: addiu       $t8, $zero, 0x9
    ctx->r24 = ADD32(0, 0X9);
    // 0x84356164: addiu       $t9, $zero, 0x3
    ctx->r25 = ADD32(0, 0X3);
    // 0x84356168: sw          $t9, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r25;
    // 0x8435616C: sw          $t8, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r24;
    // 0x84356170: sw          $t7, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r15;
    // 0x84356174: sw          $t6, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r14;
    // 0x84356178: addiu       $a2, $a2, 0x6370
    ctx->r6 = ADD32(ctx->r6, (int16_t)RELOC_LO16(259, 0X86370));
    // 0x8435617C: addiu       $a1, $a1, 0x3098
    ctx->r5 = ADD32(ctx->r5, (int16_t)RELOC_LO16(259, 0X53098));
    // 0x84356180: sw          $zero, 0x20($sp)
    MEM_W(0X20, ctx->r29) = 0;
    // 0x84356184: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    // 0x84356188: jal         0x8432EC28
    ctx->r31 = 0x84356190u;
    // 0x8435618C: or          $a3, $zero, $zero
    ctx->r7 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8432EC28(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84356190u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84356190;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84356190u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84356190;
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
    // 0x8435618C: or          $a3, $zero, $zero
    ctx->r7 = 0 | 0;
    after_0:
L_84356190:
    // 0x84356190: lw          $ra, 0x2C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X2C);
    // 0x84356194: addiu       $sp, $sp, 0x30
    ctx->r29 = ADD32(ctx->r29, 0X30);
    // 0x84356198: jr          $ra
    {
    gpr jr_target_84356198 = ctx->r31;
    // 0x8435619C: nop

    uint32_t jr_target_vram_84356198 = U32(jr_target_84356198);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_84356198 - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_84356198 = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_84356198) {
    case 0x84356190u: goto L_84356190;
    default: break;
    }
    if (jr_target_vram_84356198 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_84356198);
        return;
    }
    return;
    }
    // 0x8435619C: nop

;}
RECOMP_FUNC void func_80042A2C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x80042A58u: goto L_80042A58;
        case 0x80042A90u: goto L_80042A90;
        case 0x80042AA0u: goto L_80042AA0;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_80042A2C:
    // 0x80042A2C: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80042A30: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    // 0x80042A34: andi        $a0, $a0, 0xFF
    ctx->r4 = ctx->r4 & 0XFF;
    // 0x80042A38: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x80042A3C: sb          $a0, -0x314C($at)
    MEM_B(-0X314C, ctx->r1) = ctx->r4;
    // 0x80042A40: addiu       $at, $zero, 0xFF
    ctx->r1 = ADD32(0, 0XFF);
    // 0x80042A44: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80042A48: bne         $a0, $at, L_80042A60
    if (ctx->r4 != ctx->r1) {
        // 0x80042A4C: or          $v0, $a0, $zero
        ctx->r2 = ctx->r4 | 0;
            goto L_80042A60;
    }
    // 0x80042A4C: or          $v0, $a0, $zero
    ctx->r2 = ctx->r4 | 0;
    // 0x80042A50: jal         0x8004473C
    ctx->r31 = 0x80042A58u;
    // 0x80042A54: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8004473C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80042A58u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80042A58;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80042A58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80042A58;
            case 0x80042A90u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80042A90;
            case 0x80042AA0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80042AA0;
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
    // 0x80042A54: nop

    after_0:
L_80042A58:
    // 0x80042A58: b           L_80042AA4
    // 0x80042A5C: lw          $ra, 0x14($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X14);
            goto L_80042AA4;
    // 0x80042A5C: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_80042A60:
    // 0x80042A60: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x80042A64: lbu         $t6, -0x7A58($t6)
    ctx->r14 = MEM_BU(ctx->r14, -0X7A58);
    // 0x80042A68: lui         $t7, 0x8008
    ctx->r15 = S32(U32(0X8008) << 16);
    // 0x80042A6C: slt         $at, $t6, $v0
    ctx->r1 = SIGNED(ctx->r14) < SIGNED(ctx->r2) ? 1 : 0;
    // 0x80042A70: beq         $at, $zero, L_80042A88
    if (ctx->r1 == 0) {
        // 0x80042A74: nop
    
            goto L_80042A88;
    }
    // 0x80042A74: nop

    // 0x80042A78: lbu         $t7, -0x7A54($t7)
    ctx->r15 = MEM_BU(ctx->r15, -0X7A54);
    // 0x80042A7C: slt         $at, $t7, $v0
    ctx->r1 = SIGNED(ctx->r15) < SIGNED(ctx->r2) ? 1 : 0;
    // 0x80042A80: beq         $at, $zero, L_80042A98
    if (ctx->r1 == 0) {
        // 0x80042A84: nop
    
            goto L_80042A98;
    }
    // 0x80042A84: nop

L_80042A88:
    // 0x80042A88: jal         0x80044568
    ctx->r31 = 0x80042A90u;
    // 0x80042A8C: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80044568(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80042A90u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80042A90;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80042A58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80042A58;
            case 0x80042A90u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80042A90;
            case 0x80042AA0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80042AA0;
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
    // 0x80042A8C: nop

    after_1:
L_80042A90:
    // 0x80042A90: b           L_80042AA4
    // 0x80042A94: lw          $ra, 0x14($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X14);
            goto L_80042AA4;
    // 0x80042A94: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_80042A98:
    // 0x80042A98: jal         0x80044278
    ctx->r31 = 0x80042AA0u;
    // 0x80042A9C: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80044278(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80042AA0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80042AA0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80042A58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80042A58;
            case 0x80042A90u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80042A90;
            case 0x80042AA0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80042AA0;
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
    // 0x80042A9C: nop

    after_2:
L_80042AA0:
    // 0x80042AA0: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_80042AA4:
    // 0x80042AA4: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x80042AA8: jr          $ra
    {
    gpr jr_target_80042AA8 = ctx->r31;
    // 0x80042AAC: nop

    uint32_t jr_target_vram_80042AA8 = U32(jr_target_80042AA8);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80042AA8 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80042AA8 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80042AA8) {
    case 0x80042A58u: goto L_80042A58;
    case 0x80042A60u: goto L_80042A60;
    case 0x80042A88u: goto L_80042A88;
    case 0x80042A90u: goto L_80042A90;
    case 0x80042A98u: goto L_80042A98;
    case 0x80042AA0u: goto L_80042AA0;
    case 0x80042AA4u: goto L_80042AA4;
    default: break;
    }
    if (jr_target_vram_80042AA8 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80042AA8);
        return;
    }
    return;
    }
    // 0x80042AAC: nop

;}
RECOMP_FUNC void func_8431995C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x84319970u: goto L_84319970;
        case 0x84319980u: goto L_84319980;
        case 0x843199C8u: goto L_843199C8;
        case 0x84319A14u: goto L_84319A14;
        case 0x84319A58u: goto L_84319A58;
        case 0x84319AA4u: goto L_84319AA4;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8431995C:
    // 0x8431995C: addiu       $sp, $sp, -0x30
    ctx->r29 = ADD32(ctx->r29, -0X30);
    // 0x84319960: sw          $ra, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r31;
    // 0x84319964: sw          $s0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r16;
    // 0x84319968: jal         0x8431AE5C
    ctx->r31 = 0x84319970u;
    // 0x8431996C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8431AE5C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84319970u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84319970;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84319970u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319970;
            case 0x84319980u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319980;
            case 0x843199C8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843199C8;
            case 0x84319A14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319A14;
            case 0x84319A58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319A58;
            case 0x84319AA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319AA4;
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
    // 0x8431996C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
L_84319970:
    // 0x84319970: lui         $at, 0x4248
    ctx->r1 = S32(U32(0X4248) << 16);
    // 0x84319974: mtc1        $at, $f4
    ctx->f4.u32l = ctx->r1;
    // 0x84319978: jal         0x843197A0
    ctx->r31 = 0x84319980u;
    // 0x8431997C: swc1        $f4, 0x2C($s0)
    MEM_W(0X2C, ctx->r16) = ctx->f4.u32l;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_843197A0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84319980u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84319980;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84319970u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319970;
            case 0x84319980u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319980;
            case 0x843199C8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843199C8;
            case 0x84319A14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319A14;
            case 0x84319A58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319A58;
            case 0x84319AA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319AA4;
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
    // 0x8431997C: swc1        $f4, 0x2C($s0)
    MEM_W(0X2C, ctx->r16) = ctx->f4.u32l;
    after_1:
L_84319980:
    // 0x84319980: beq         $v0, $zero, L_84319A1C
    if (ctx->r2 == 0) {
        // 0x84319984: lui         $t3, 0x8438
        ctx->r11 = S32(U32(RELOC_HI16(259, 0X85B90)) << 16);
            goto L_84319A1C;
    }
    // 0x84319984: lui         $t3, 0x8438
    ctx->r11 = S32(U32(RELOC_HI16(259, 0X85B90)) << 16);
    // 0x84319988: lui         $t6, 0x8438
    ctx->r14 = S32(U32(RELOC_HI16(259, 0X85B9C)) << 16);
    // 0x8431998C: addiu       $t6, $t6, 0x5B9C
    ctx->r14 = ADD32(ctx->r14, (int16_t)RELOC_LO16(259, 0X85B9C));
    // 0x84319990: lw          $t8, 0x0($t6)
    ctx->r24 = MEM_W(ctx->r14, 0X0);
    // 0x84319994: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x84319998: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x8431999C: sw          $t8, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r24;
    // 0x843199A0: lw          $a2, 0x4($t6)
    ctx->r6 = MEM_W(ctx->r14, 0X4);
    // 0x843199A4: lw          $a1, 0x4($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X4);
    // 0x843199A8: sw          $a2, 0x8($sp)
    MEM_W(0X8, ctx->r29) = ctx->r6;
    // 0x843199AC: lw          $a3, 0x8($t6)
    ctx->r7 = MEM_W(ctx->r14, 0X8);
    // 0x843199B0: sw          $zero, 0x14($sp)
    MEM_W(0X14, ctx->r29) = 0;
    // 0x843199B4: sw          $zero, 0x10($sp)
    MEM_W(0X10, ctx->r29) = 0;
    // 0x843199B8: swc1        $f0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->f0.u32l;
    // 0x843199BC: swc1        $f0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->f0.u32l;
    // 0x843199C0: jal         0x8431BB24
    ctx->r31 = 0x843199C8u;
    // 0x843199C4: sw          $a3, 0xC($sp)
    MEM_W(0XC, ctx->r29) = ctx->r7;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8431BB24(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x843199C8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_843199C8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84319970u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319970;
            case 0x84319980u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319980;
            case 0x843199C8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843199C8;
            case 0x84319A14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319A14;
            case 0x84319A58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319A58;
            case 0x84319AA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319AA4;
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
    // 0x843199C4: sw          $a3, 0xC($sp)
    MEM_W(0XC, ctx->r29) = ctx->r7;
    after_2:
L_843199C8:
    // 0x843199C8: lui         $t9, 0x8438
    ctx->r25 = S32(U32(RELOC_HI16(259, 0X85B9C)) << 16);
    // 0x843199CC: addiu       $t9, $t9, 0x5B9C
    ctx->r25 = ADD32(ctx->r25, (int16_t)RELOC_LO16(259, 0X85B9C));
    // 0x843199D0: lw          $t1, 0x0($t9)
    ctx->r9 = MEM_W(ctx->r25, 0X0);
    // 0x843199D4: lui         $at, 0x8439
    ctx->r1 = S32(U32(RELOC_HI16(259, 0X8B490)) << 16);
    // 0x843199D8: lwc1        $f6, -0x4B70($at)
    ctx->f6.u32l = MEM_W(ctx->r1, (int16_t)RELOC_LO16(259, 0X8B490));
    // 0x843199DC: sw          $t1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r9;
    // 0x843199E0: lw          $a2, 0x4($t9)
    ctx->r6 = MEM_W(ctx->r25, 0X4);
    // 0x843199E4: mtc1        $zero, $f8
    ctx->f8.u32l = 0;
    // 0x843199E8: addiu       $t2, $zero, 0x5B0
    ctx->r10 = ADD32(0, 0X5B0);
    // 0x843199EC: sw          $a2, 0x8($sp)
    MEM_W(0X8, ctx->r29) = ctx->r6;
    // 0x843199F0: lw          $a3, 0x8($t9)
    ctx->r7 = MEM_W(ctx->r25, 0X8);
    // 0x843199F4: sw          $zero, 0x14($sp)
    MEM_W(0X14, ctx->r29) = 0;
    // 0x843199F8: sw          $t2, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r10;
    // 0x843199FC: lw          $a1, 0x4($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X4);
    // 0x84319A00: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x84319A04: swc1        $f6, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->f6.u32l;
    // 0x84319A08: swc1        $f8, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->f8.u32l;
    // 0x84319A0C: jal         0x8431BC38
    ctx->r31 = 0x84319A14u;
    // 0x84319A10: sw          $a3, 0xC($sp)
    MEM_W(0XC, ctx->r29) = ctx->r7;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8431BC38(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84319A14u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84319A14;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84319970u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319970;
            case 0x84319980u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319980;
            case 0x843199C8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843199C8;
            case 0x84319A14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319A14;
            case 0x84319A58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319A58;
            case 0x84319AA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319AA4;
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
    // 0x84319A10: sw          $a3, 0xC($sp)
    MEM_W(0XC, ctx->r29) = ctx->r7;
    after_3:
L_84319A14:
    // 0x84319A14: b           L_84319AA8
    // 0x84319A18: lwc1        $f18, 0xB0($s0)
        ctx->f18.u32l = MEM_W(ctx->r16, 0XB0);
            goto L_84319AA8;
    // 0x84319A18: lwc1        $f18, 0xB0($s0)
    ctx->f18.u32l = MEM_W(ctx->r16, 0XB0);
L_84319A1C:
    // 0x84319A1C: addiu       $t3, $t3, 0x5B90
    ctx->r11 = ADD32(ctx->r11, (int16_t)RELOC_LO16(259, 0X85B90));
    // 0x84319A20: lw          $t5, 0x0($t3)
    ctx->r13 = MEM_W(ctx->r11, 0X0);
    // 0x84319A24: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x84319A28: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x84319A2C: sw          $t5, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r13;
    // 0x84319A30: lw          $a2, 0x4($t3)
    ctx->r6 = MEM_W(ctx->r11, 0X4);
    // 0x84319A34: lw          $a1, 0x4($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X4);
    // 0x84319A38: sw          $a2, 0x8($sp)
    MEM_W(0X8, ctx->r29) = ctx->r6;
    // 0x84319A3C: lw          $a3, 0x8($t3)
    ctx->r7 = MEM_W(ctx->r11, 0X8);
    // 0x84319A40: sw          $zero, 0x14($sp)
    MEM_W(0X14, ctx->r29) = 0;
    // 0x84319A44: sw          $zero, 0x10($sp)
    MEM_W(0X10, ctx->r29) = 0;
    // 0x84319A48: swc1        $f0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->f0.u32l;
    // 0x84319A4C: swc1        $f0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->f0.u32l;
    // 0x84319A50: jal         0x8431BB24
    ctx->r31 = 0x84319A58u;
    // 0x84319A54: sw          $a3, 0xC($sp)
    MEM_W(0XC, ctx->r29) = ctx->r7;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8431BB24(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84319A58u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84319A58;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84319970u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319970;
            case 0x84319980u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319980;
            case 0x843199C8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843199C8;
            case 0x84319A14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319A14;
            case 0x84319A58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319A58;
            case 0x84319AA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319AA4;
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
    // 0x84319A54: sw          $a3, 0xC($sp)
    MEM_W(0XC, ctx->r29) = ctx->r7;
    after_4:
L_84319A58:
    // 0x84319A58: lui         $t6, 0x8438
    ctx->r14 = S32(U32(RELOC_HI16(259, 0X85B90)) << 16);
    // 0x84319A5C: addiu       $t6, $t6, 0x5B90
    ctx->r14 = ADD32(ctx->r14, (int16_t)RELOC_LO16(259, 0X85B90));
    // 0x84319A60: lw          $t8, 0x0($t6)
    ctx->r24 = MEM_W(ctx->r14, 0X0);
    // 0x84319A64: lui         $at, 0x8439
    ctx->r1 = S32(U32(RELOC_HI16(259, 0X8B494)) << 16);
    // 0x84319A68: lwc1        $f10, -0x4B6C($at)
    ctx->f10.u32l = MEM_W(ctx->r1, (int16_t)RELOC_LO16(259, 0X8B494));
    // 0x84319A6C: sw          $t8, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r24;
    // 0x84319A70: lw          $a2, 0x4($t6)
    ctx->r6 = MEM_W(ctx->r14, 0X4);
    // 0x84319A74: mtc1        $zero, $f16
    ctx->f16.u32l = 0;
    // 0x84319A78: addiu       $t9, $zero, 0x5B0
    ctx->r25 = ADD32(0, 0X5B0);
    // 0x84319A7C: sw          $a2, 0x8($sp)
    MEM_W(0X8, ctx->r29) = ctx->r6;
    // 0x84319A80: lw          $a3, 0x8($t6)
    ctx->r7 = MEM_W(ctx->r14, 0X8);
    // 0x84319A84: sw          $zero, 0x14($sp)
    MEM_W(0X14, ctx->r29) = 0;
    // 0x84319A88: sw          $t9, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r25;
    // 0x84319A8C: lw          $a1, 0x4($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X4);
    // 0x84319A90: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x84319A94: swc1        $f10, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->f10.u32l;
    // 0x84319A98: swc1        $f16, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->f16.u32l;
    // 0x84319A9C: jal         0x8431BC38
    ctx->r31 = 0x84319AA4u;
    // 0x84319AA0: sw          $a3, 0xC($sp)
    MEM_W(0XC, ctx->r29) = ctx->r7;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8431BC38(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84319AA4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84319AA4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84319970u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319970;
            case 0x84319980u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319980;
            case 0x843199C8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843199C8;
            case 0x84319A14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319A14;
            case 0x84319A58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319A58;
            case 0x84319AA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319AA4;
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
    // 0x84319AA0: sw          $a3, 0xC($sp)
    MEM_W(0XC, ctx->r29) = ctx->r7;
    after_5:
L_84319AA4:
    // 0x84319AA4: lwc1        $f18, 0xB0($s0)
    ctx->f18.u32l = MEM_W(ctx->r16, 0XB0);
L_84319AA8:
    // 0x84319AA8: lui         $at, 0x8439
    ctx->r1 = S32(U32(RELOC_HI16(259, 0X8B498)) << 16);
    // 0x84319AAC: ldc1        $f6, -0x4B68($at)
    CHECK_FR(ctx, 6);
    ctx->f6.u64 = LD(ctx->r1, (int16_t)RELOC_LO16(259, 0X8B498));
    // 0x84319AB0: cvt.d.s     $f4, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f18.fl); 
    ctx->f4.d = CVT_D_S(ctx->f18.fl);
    // 0x84319AB4: lui         $v0, 0x8439
    ctx->r2 = S32(U32(RELOC_HI16(259, 0X90240)) << 16);
    // 0x84319AB8: mul.d       $f8, $f4, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.d); NAN_CHECK(ctx->f6.d); 
    ctx->f8.d = MUL_D(ctx->f4.d, ctx->f6.d);
    // 0x84319ABC: cvt.s.d     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.d); 
    ctx->f10.fl = CVT_S_D(ctx->f8.d);
    // 0x84319AC0: swc1        $f10, 0xB0($s0)
    MEM_W(0XB0, ctx->r16) = ctx->f10.u32l;
    // 0x84319AC4: lw          $v0, 0x240($v0)
    ctx->r2 = MEM_W(ctx->r2, (int16_t)RELOC_LO16(259, 0X90240));
    // 0x84319AC8: lw          $t0, 0x20($v0)
    ctx->r8 = MEM_W(ctx->r2, 0X20);
    // 0x84319ACC: addiu       $t1, $t0, 0x1
    ctx->r9 = ADD32(ctx->r8, 0X1);
    // 0x84319AD0: sw          $t1, 0x20($v0)
    MEM_W(0X20, ctx->r2) = ctx->r9;
    // 0x84319AD4: lw          $ra, 0x2C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X2C);
    // 0x84319AD8: lw          $s0, 0x28($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X28);
    // 0x84319ADC: addiu       $sp, $sp, 0x30
    ctx->r29 = ADD32(ctx->r29, 0X30);
    // 0x84319AE0: jr          $ra
    {
    gpr jr_target_84319AE0 = ctx->r31;
    // 0x84319AE4: nop

    uint32_t jr_target_vram_84319AE0 = U32(jr_target_84319AE0);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_84319AE0 - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_84319AE0 = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_84319AE0) {
    case 0x84319970u: goto L_84319970;
    case 0x84319980u: goto L_84319980;
    case 0x843199C8u: goto L_843199C8;
    case 0x84319A14u: goto L_84319A14;
    case 0x84319A1Cu: goto L_84319A1C;
    case 0x84319A58u: goto L_84319A58;
    case 0x84319AA4u: goto L_84319AA4;
    case 0x84319AA8u: goto L_84319AA8;
    default: break;
    }
    if (jr_target_vram_84319AE0 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_84319AE0);
        return;
    }
    return;
    }
    // 0x84319AE4: nop

;}
RECOMP_FUNC void func_81400020(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_81400020:
    // 0x81400020: lw          $t6, 0x0($a0)
    ctx->r14 = MEM_W(ctx->r4, 0X0);
    // 0x81400024: or          $t7, $t6, $a1
    ctx->r15 = ctx->r14 | ctx->r5;
    // 0x81400028: jr          $ra
    {
    gpr jr_target_81400028 = ctx->r31;
    // 0x8140002C: sw          $t7, 0x0($a0)
    MEM_W(0X0, ctx->r4) = ctx->r15;
    uint32_t jr_target_vram_81400028 = U32(jr_target_81400028);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[147];
    uint32_t jr_section_offset = jr_target_vram_81400028 - jr_section_base;
    if (jr_section_base != 0x81400000u && jr_section_offset < 0x0000E620u) {
    jr_target_vram_81400028 = 0x81400000u + jr_section_offset;
    }
    }
    if (jr_target_vram_81400028 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_81400028);
        return;
    }
    return;
    }
    // 0x8140002C: sw          $t7, 0x0($a0)
    MEM_W(0X0, ctx->r4) = ctx->r15;
;}
RECOMP_FUNC void func_8880261C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8880261C:
    // 0x8880261C: jr          $ra
    {
    gpr jr_target_8880261C = ctx->r31;
    // 0x88802620: sw          $a1, 0x2C($a0)
    MEM_W(0X2C, ctx->r4) = ctx->r5;
    uint32_t jr_target_vram_8880261C = U32(jr_target_8880261C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[119];
    uint32_t jr_section_offset = jr_target_vram_8880261C - jr_section_base;
    if (jr_section_base != 0x88800000u && jr_section_offset < 0x000267A0u) {
    jr_target_vram_8880261C = 0x88800000u + jr_section_offset;
    }
    }
    if (jr_target_vram_8880261C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8880261C);
        return;
    }
    return;
    }
    // 0x88802620: sw          $a1, 0x2C($a0)
    MEM_W(0X2C, ctx->r4) = ctx->r5;
;}
RECOMP_FUNC void func_8850A3CC(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8850A3DCu: goto L_8850A3DC;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8850A3CC:
    // 0x8850A3CC: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x8850A3D0: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8850A3D4: jal         0x8850A30C
    ctx->r31 = 0x8850A3DCu;
    // 0x8850A3D8: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8850A30C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8850A3DCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8850A3DC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8850A3DCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8850A3DC;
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
    // 0x8850A3D8: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    after_0:
L_8850A3DC:
    // 0x8850A3DC: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8850A3E0: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x8850A3E4: jr          $ra
    {
    gpr jr_target_8850A3E4 = ctx->r31;
    // 0x8850A3E8: nop

    uint32_t jr_target_vram_8850A3E4 = U32(jr_target_8850A3E4);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[111];
    uint32_t jr_section_offset = jr_target_vram_8850A3E4 - jr_section_base;
    if (jr_section_base != 0x88500000u && jr_section_offset < 0x0000CFE0u) {
    jr_target_vram_8850A3E4 = 0x88500000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8850A3E4) {
    case 0x8850A3DCu: goto L_8850A3DC;
    default: break;
    }
    if (jr_target_vram_8850A3E4 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8850A3E4);
        return;
    }
    return;
    }
    // 0x8850A3E8: nop

;}
RECOMP_FUNC void func_8432E9D8(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8432E9E8u: goto L_8432E9E8;
        case 0x8432EA10u: goto L_8432EA10;
        case 0x8432EA18u: goto L_8432EA18;
        case 0x8432EA28u: goto L_8432EA28;
        case 0x8432EA38u: goto L_8432EA38;
        case 0x8432EA40u: goto L_8432EA40;
        case 0x8432EA48u: goto L_8432EA48;
        case 0x8432EA50u: goto L_8432EA50;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8432E9D8:
    // 0x8432E9D8: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x8432E9DC: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8432E9E0: jal         0x8432EB14
    ctx->r31 = 0x8432E9E8u;
    // 0x8432E9E4: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8432EB14(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8432E9E8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8432E9E8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8432E9E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432E9E8;
            case 0x8432EA10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA10;
            case 0x8432EA18u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA18;
            case 0x8432EA28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA28;
            case 0x8432EA38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA38;
            case 0x8432EA40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA40;
            case 0x8432EA48u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA48;
            case 0x8432EA50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA50;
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
    // 0x8432E9E4: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    after_0:
L_8432E9E8:
    // 0x8432E9E8: lw          $v0, 0x18($sp)
    ctx->r2 = MEM_W(ctx->r29, 0X18);
    // 0x8432E9EC: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8432E9F0: beq         $v0, $at, L_8432EA08
    if (ctx->r2 == ctx->r1) {
        // 0x8432E9F4: addiu       $at, $zero, 0x2
        ctx->r1 = ADD32(0, 0X2);
            goto L_8432EA08;
    }
    // 0x8432E9F4: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8432E9F8: beq         $v0, $at, L_8432EA30
    if (ctx->r2 == ctx->r1) {
        // 0x8432E9FC: nop
    
            goto L_8432EA30;
    }
    // 0x8432E9FC: nop

    // 0x8432EA00: b           L_8432EA54
    // 0x8432EA04: lw          $ra, 0x14($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X14);
            goto L_8432EA54;
    // 0x8432EA04: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_8432EA08:
    // 0x8432EA08: jal         0x8432E6B4
    ctx->r31 = 0x8432EA10u;
    // 0x8432EA0C: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8432E6B4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8432EA10u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8432EA10;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8432E9E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432E9E8;
            case 0x8432EA10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA10;
            case 0x8432EA18u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA18;
            case 0x8432EA28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA28;
            case 0x8432EA38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA38;
            case 0x8432EA40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA40;
            case 0x8432EA48u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA48;
            case 0x8432EA50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA50;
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
    // 0x8432EA0C: nop

    after_1:
L_8432EA10:
    // 0x8432EA10: jal         0x8432E97C
    ctx->r31 = 0x8432EA18u;
    // 0x8432EA14: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8432E97C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8432EA18u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8432EA18;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8432E9E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432E9E8;
            case 0x8432EA10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA10;
            case 0x8432EA18u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA18;
            case 0x8432EA28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA28;
            case 0x8432EA38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA38;
            case 0x8432EA40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA40;
            case 0x8432EA48u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA48;
            case 0x8432EA50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA50;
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
    // 0x8432EA14: nop

    after_2:
L_8432EA18:
    // 0x8432EA18: beql        $v0, $zero, L_8432EA54
    if (ctx->r2 == 0) {
        // 0x8432EA1C: lw          $ra, 0x14($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X14);
            goto L_8432EA54;
    }
    goto skip_0;
    // 0x8432EA1C: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    skip_0:
    // 0x8432EA20: jal         0x8432E8EC
    ctx->r31 = 0x8432EA28u;
    // 0x8432EA24: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8432E8EC(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8432EA28u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8432EA28;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8432E9E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432E9E8;
            case 0x8432EA10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA10;
            case 0x8432EA18u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA18;
            case 0x8432EA28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA28;
            case 0x8432EA38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA38;
            case 0x8432EA40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA40;
            case 0x8432EA48u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA48;
            case 0x8432EA50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA50;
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
    // 0x8432EA24: nop

    after_3:
L_8432EA28:
    // 0x8432EA28: b           L_8432EA54
    // 0x8432EA2C: lw          $ra, 0x14($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X14);
            goto L_8432EA54;
    // 0x8432EA2C: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_8432EA30:
    // 0x8432EA30: jal         0x8432E784
    ctx->r31 = 0x8432EA38u;
    // 0x8432EA34: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8432E784(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8432EA38u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8432EA38;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8432E9E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432E9E8;
            case 0x8432EA10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA10;
            case 0x8432EA18u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA18;
            case 0x8432EA28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA28;
            case 0x8432EA38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA38;
            case 0x8432EA40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA40;
            case 0x8432EA48u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA48;
            case 0x8432EA50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA50;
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
    // 0x8432EA34: nop

    after_4:
L_8432EA38:
    // 0x8432EA38: jal         0x8432E8EC
    ctx->r31 = 0x8432EA40u;
    // 0x8432EA3C: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8432E8EC(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8432EA40u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8432EA40;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8432E9E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432E9E8;
            case 0x8432EA10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA10;
            case 0x8432EA18u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA18;
            case 0x8432EA28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA28;
            case 0x8432EA38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA38;
            case 0x8432EA40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA40;
            case 0x8432EA48u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA48;
            case 0x8432EA50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA50;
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
    // 0x8432EA3C: nop

    after_5:
L_8432EA40:
    // 0x8432EA40: jal         0x8432E9AC
    ctx->r31 = 0x8432EA48u;
    // 0x8432EA44: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8432E9AC(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8432EA48u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8432EA48;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8432E9E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432E9E8;
            case 0x8432EA10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA10;
            case 0x8432EA18u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA18;
            case 0x8432EA28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA28;
            case 0x8432EA38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA38;
            case 0x8432EA40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA40;
            case 0x8432EA48u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA48;
            case 0x8432EA50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA50;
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
        goto after_6;
    // 0x8432EA44: nop

    after_6:
L_8432EA48:
    // 0x8432EA48: jal         0x84359380
    ctx->r31 = 0x8432EA50u;
    // 0x8432EA4C: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_84359380(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8432EA50u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8432EA50;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8432E9E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432E9E8;
            case 0x8432EA10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA10;
            case 0x8432EA18u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA18;
            case 0x8432EA28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA28;
            case 0x8432EA38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA38;
            case 0x8432EA40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA40;
            case 0x8432EA48u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA48;
            case 0x8432EA50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8432EA50;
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
        goto after_7;
    // 0x8432EA4C: nop

    after_7:
L_8432EA50:
    // 0x8432EA50: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_8432EA54:
    // 0x8432EA54: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x8432EA58: jr          $ra
    {
    gpr jr_target_8432EA58 = ctx->r31;
    // 0x8432EA5C: nop

    uint32_t jr_target_vram_8432EA58 = U32(jr_target_8432EA58);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_8432EA58 - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_8432EA58 = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8432EA58) {
    case 0x8432E9E8u: goto L_8432E9E8;
    case 0x8432EA08u: goto L_8432EA08;
    case 0x8432EA10u: goto L_8432EA10;
    case 0x8432EA18u: goto L_8432EA18;
    case 0x8432EA28u: goto L_8432EA28;
    case 0x8432EA30u: goto L_8432EA30;
    case 0x8432EA38u: goto L_8432EA38;
    case 0x8432EA40u: goto L_8432EA40;
    case 0x8432EA48u: goto L_8432EA48;
    case 0x8432EA50u: goto L_8432EA50;
    case 0x8432EA54u: goto L_8432EA54;
    default: break;
    }
    if (jr_target_vram_8432EA58 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8432EA58);
        return;
    }
    return;
    }
    // 0x8432EA5C: nop

;}
RECOMP_FUNC void func_86B06394(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_86B06394:
    // 0x86B06394: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x86B06398: sw          $a2, 0x8($sp)
    MEM_W(0X8, ctx->r29) = ctx->r6;
    // 0x86B0639C: lh          $v0, 0x20($a0)
    ctx->r2 = MEM_H(ctx->r4, 0X20);
    // 0x86B063A0: sll         $a2, $a2, 16
    ctx->r6 = S32(ctx->r6 << 16);
    // 0x86B063A4: sra         $a2, $a2, 16
    ctx->r6 = S32(SIGNED(ctx->r6) >> 16);
    // 0x86B063A8: addiu       $at, $zero, 0xB6
    ctx->r1 = ADD32(0, 0XB6);
    // 0x86B063AC: subu        $v1, $v0, $a2
    ctx->r3 = SUB32(ctx->r2, ctx->r6);
    // 0x86B063B0: div         $zero, $v1, $at
    lo = S32(S64(S32(ctx->r3)) / S64(S32(ctx->r1))); hi = S32(S64(S32(ctx->r3)) % S64(S32(ctx->r1)));
    // 0x86B063B4: mflo        $a3
    ctx->r7 = lo;
    // 0x86B063B8: sll         $a1, $a1, 16
    ctx->r5 = S32(ctx->r5 << 16);
    // 0x86B063BC: slti        $at, $a3, 0x3D
    ctx->r1 = SIGNED(ctx->r7) < 0X3D ? 1 : 0;
    // 0x86B063C0: beq         $at, $zero, L_86B063E0
    if (ctx->r1 == 0) {
        // 0x86B063C4: sra         $a1, $a1, 16
        ctx->r5 = S32(SIGNED(ctx->r5) >> 16);
            goto L_86B063E0;
    }
    // 0x86B063C4: sra         $a1, $a1, 16
    ctx->r5 = S32(SIGNED(ctx->r5) >> 16);
    // 0x86B063C8: bltz        $a3, L_86B063E0
    if (SIGNED(ctx->r7) < 0) {
        // 0x86B063CC: addiu       $at, $zero, 0x9
        ctx->r1 = ADD32(0, 0X9);
            goto L_86B063E0;
    }
    // 0x86B063CC: addiu       $at, $zero, 0x9
    ctx->r1 = ADD32(0, 0X9);
    // 0x86B063D0: div         $zero, $v1, $at
    lo = S32(S64(S32(ctx->r3)) / S64(S32(ctx->r1))); hi = S32(S64(S32(ctx->r3)) % S64(S32(ctx->r1)));
    // 0x86B063D4: mflo        $a1
    ctx->r5 = lo;
    // 0x86B063D8: sll         $a1, $a1, 16
    ctx->r5 = S32(ctx->r5 << 16);
    // 0x86B063DC: sra         $a1, $a1, 16
    ctx->r5 = S32(SIGNED(ctx->r5) >> 16);
L_86B063E0:
    // 0x86B063E0: subu        $t6, $v0, $a1
    ctx->r14 = SUB32(ctx->r2, ctx->r5);
    // 0x86B063E4: blez        $a1, L_86B06410
    if (SIGNED(ctx->r5) <= 0) {
        // 0x86B063E8: sh          $t6, 0x20($a0)
        MEM_H(0X20, ctx->r4) = ctx->r14;
            goto L_86B06410;
    }
    // 0x86B063E8: sh          $t6, 0x20($a0)
    MEM_H(0X20, ctx->r4) = ctx->r14;
    // 0x86B063EC: lh          $v0, 0x20($a0)
    ctx->r2 = MEM_H(ctx->r4, 0X20);
    // 0x86B063F0: subu        $t7, $a2, $a1
    ctx->r15 = SUB32(ctx->r6, ctx->r5);
    // 0x86B063F4: slt         $at, $a2, $v0
    ctx->r1 = SIGNED(ctx->r6) < SIGNED(ctx->r2) ? 1 : 0;
    // 0x86B063F8: bne         $at, $zero, L_86B06434
    if (ctx->r1 != 0) {
        // 0x86B063FC: slt         $at, $v0, $t7
        ctx->r1 = SIGNED(ctx->r2) < SIGNED(ctx->r15) ? 1 : 0;
            goto L_86B06434;
    }
    // 0x86B063FC: slt         $at, $v0, $t7
    ctx->r1 = SIGNED(ctx->r2) < SIGNED(ctx->r15) ? 1 : 0;
    // 0x86B06400: bne         $at, $zero, L_86B06434
    if (ctx->r1 != 0) {
        // 0x86B06404: addiu       $v0, $zero, 0x1
        ctx->r2 = ADD32(0, 0X1);
            goto L_86B06434;
    }
    // 0x86B06404: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x86B06408: jr          $ra
    {
    gpr jr_target_86B06408 = ctx->r31;
    // 0x86B0640C: sh          $a2, 0x20($a0)
    MEM_H(0X20, ctx->r4) = ctx->r6;
    uint32_t jr_target_vram_86B06408 = U32(jr_target_86B06408);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[75];
    uint32_t jr_section_offset = jr_target_vram_86B06408 - jr_section_base;
    if (jr_section_base != 0x86B00000u && jr_section_offset < 0x0000E5D0u) {
    jr_target_vram_86B06408 = 0x86B00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_86B06408) {
    case 0x86B063E0u: goto L_86B063E0;
    case 0x86B06410u: goto L_86B06410;
    case 0x86B06434u: goto L_86B06434;
    default: break;
    }
    if (jr_target_vram_86B06408 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_86B06408);
        return;
    }
    return;
    }
    // 0x86B0640C: sh          $a2, 0x20($a0)
    MEM_H(0X20, ctx->r4) = ctx->r6;
L_86B06410:
    // 0x86B06410: lh          $v0, 0x20($a0)
    ctx->r2 = MEM_H(ctx->r4, 0X20);
    // 0x86B06414: subu        $t8, $a2, $a1
    ctx->r24 = SUB32(ctx->r6, ctx->r5);
    // 0x86B06418: slt         $at, $v0, $a2
    ctx->r1 = SIGNED(ctx->r2) < SIGNED(ctx->r6) ? 1 : 0;
    // 0x86B0641C: bne         $at, $zero, L_86B06434
    if (ctx->r1 != 0) {
        // 0x86B06420: slt         $at, $t8, $v0
        ctx->r1 = SIGNED(ctx->r24) < SIGNED(ctx->r2) ? 1 : 0;
            goto L_86B06434;
    }
    // 0x86B06420: slt         $at, $t8, $v0
    ctx->r1 = SIGNED(ctx->r24) < SIGNED(ctx->r2) ? 1 : 0;
    // 0x86B06424: bne         $at, $zero, L_86B06434
    if (ctx->r1 != 0) {
        // 0x86B06428: addiu       $v0, $zero, 0x1
        ctx->r2 = ADD32(0, 0X1);
            goto L_86B06434;
    }
    // 0x86B06428: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x86B0642C: jr          $ra
    {
    gpr jr_target_86B0642C = ctx->r31;
    // 0x86B06430: sh          $a2, 0x20($a0)
    MEM_H(0X20, ctx->r4) = ctx->r6;
    uint32_t jr_target_vram_86B0642C = U32(jr_target_86B0642C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[75];
    uint32_t jr_section_offset = jr_target_vram_86B0642C - jr_section_base;
    if (jr_section_base != 0x86B00000u && jr_section_offset < 0x0000E5D0u) {
    jr_target_vram_86B0642C = 0x86B00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_86B0642C) {
    case 0x86B063E0u: goto L_86B063E0;
    case 0x86B06410u: goto L_86B06410;
    case 0x86B06434u: goto L_86B06434;
    default: break;
    }
    if (jr_target_vram_86B0642C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_86B0642C);
        return;
    }
    return;
    }
    // 0x86B06430: sh          $a2, 0x20($a0)
    MEM_H(0X20, ctx->r4) = ctx->r6;
L_86B06434:
    // 0x86B06434: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    // 0x86B06438: jr          $ra
    {
    gpr jr_target_86B06438 = ctx->r31;
    // 0x86B0643C: nop

    uint32_t jr_target_vram_86B06438 = U32(jr_target_86B06438);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[75];
    uint32_t jr_section_offset = jr_target_vram_86B06438 - jr_section_base;
    if (jr_section_base != 0x86B00000u && jr_section_offset < 0x0000E5D0u) {
    jr_target_vram_86B06438 = 0x86B00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_86B06438) {
    case 0x86B063E0u: goto L_86B063E0;
    case 0x86B06410u: goto L_86B06410;
    case 0x86B06434u: goto L_86B06434;
    default: break;
    }
    if (jr_target_vram_86B06438 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_86B06438);
        return;
    }
    return;
    }
    // 0x86B0643C: nop

;}
RECOMP_FUNC void func_8004DDA4(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8004DDF4u: goto L_8004DDF4;
        case 0x8004DE08u: goto L_8004DE08;
        case 0x8004DE28u: goto L_8004DE28;
        case 0x8004DE40u: goto L_8004DE40;
        case 0x8004DE4Cu: goto L_8004DE4C;
        case 0x8004DE6Cu: goto L_8004DE6C;
        case 0x8004DE84u: goto L_8004DE84;
        case 0x8004DE9Cu: goto L_8004DE9C;
        case 0x8004DF08u: goto L_8004DF08;
        case 0x8004DF38u: goto L_8004DF38;
        case 0x8004DF68u: goto L_8004DF68;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8004DDA4:
    // 0x8004DDA4: addiu       $sp, $sp, -0x50
    ctx->r29 = ADD32(ctx->r29, -0X50);
    // 0x8004DDA8: lui         $t7, 0x8008
    ctx->r15 = S32(U32(0X8008) << 16);
    // 0x8004DDAC: lw          $t7, -0x6FEC($t7)
    ctx->r15 = MEM_W(ctx->r15, -0X6FEC);
    // 0x8004DDB0: lui         $at, 0xFFFF
    ctx->r1 = S32(U32(0XFFFF) << 16);
    // 0x8004DDB4: sw          $s0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r16;
    // 0x8004DDB8: and         $t6, $a0, $at
    ctx->r14 = ctx->r4 & ctx->r1;
    // 0x8004DDBC: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x8004DDC0: sw          $ra, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r31;
    // 0x8004DDC4: sw          $a1, 0x54($sp)
    MEM_W(0X54, ctx->r29) = ctx->r5;
    // 0x8004DDC8: sw          $a2, 0x58($sp)
    MEM_W(0X58, ctx->r29) = ctx->r6;
    // 0x8004DDCC: beq         $t7, $t6, L_8004DE9C
    if (ctx->r15 == ctx->r14) {
        // 0x8004DDD0: sw          $t6, 0x28($sp)
        MEM_W(0X28, ctx->r29) = ctx->r14;
            goto L_8004DE9C;
    }
    // 0x8004DDD0: sw          $t6, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r14;
    // 0x8004DDD4: lui         $t9, 0x8010
    ctx->r25 = S32(U32(0X8010) << 16);
    // 0x8004DDD8: lw          $t9, -0x390C($t9)
    ctx->r25 = MEM_W(ctx->r25, -0X390C);
    // 0x8004DDDC: lui         $a1, 0x8010
    ctx->r5 = S32(U32(0X8010) << 16);
    // 0x8004DDE0: lw          $a1, -0x3868($a1)
    ctx->r5 = MEM_W(ctx->r5, -0X3868);
    // 0x8004DDE4: lw          $a0, 0x14($t9)
    ctx->r4 = MEM_W(ctx->r25, 0X14);
    // 0x8004DDE8: addiu       $a2, $zero, 0xC
    ctx->r6 = ADD32(0, 0XC);
    // 0x8004DDEC: jal         0x8004ADB0
    ctx->r31 = 0x8004DDF4u;
    // 0x8004DDF0: sw          $a0, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8004ADB0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8004DDF4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8004DDF4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004DDF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DDF4;
            case 0x8004DE08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE08;
            case 0x8004DE28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE28;
            case 0x8004DE40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE40;
            case 0x8004DE4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE4C;
            case 0x8004DE6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE6C;
            case 0x8004DE84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE84;
            case 0x8004DE9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE9C;
            case 0x8004DF08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF08;
            case 0x8004DF38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF38;
            case 0x8004DF68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF68;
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
    // 0x8004DDF0: sw          $a0, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r4;
    after_0:
L_8004DDF4:
    // 0x8004DDF4: lui         $a0, 0x8010
    ctx->r4 = S32(U32(0X8010) << 16);
    // 0x8004DDF8: lw          $a1, 0x34($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X34);
    // 0x8004DDFC: lw          $a0, -0x3868($a0)
    ctx->r4 = MEM_W(ctx->r4, -0X3868);
    // 0x8004DE00: jal         0x80037360
    ctx->r31 = 0x8004DE08u;
    // 0x8004DE04: addiu       $a2, $zero, 0x3
    ctx->r6 = ADD32(0, 0X3);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80037360(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8004DE08u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8004DE08;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004DDF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DDF4;
            case 0x8004DE08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE08;
            case 0x8004DE28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE28;
            case 0x8004DE40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE40;
            case 0x8004DE4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE4C;
            case 0x8004DE6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE6C;
            case 0x8004DE84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE84;
            case 0x8004DE9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE9C;
            case 0x8004DF08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF08;
            case 0x8004DF38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF38;
            case 0x8004DF68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF68;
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
    // 0x8004DE04: addiu       $a2, $zero, 0x3
    ctx->r6 = ADD32(0, 0X3);
    after_1:
L_8004DE08:
    // 0x8004DE08: lui         $v0, 0x8010
    ctx->r2 = S32(U32(0X8010) << 16);
    // 0x8004DE0C: lw          $v0, -0x3868($v0)
    ctx->r2 = MEM_W(ctx->r2, -0X3868);
    // 0x8004DE10: lui         $a1, 0x8010
    ctx->r5 = S32(U32(0X8010) << 16);
    // 0x8004DE14: lw          $a1, -0x3924($a1)
    ctx->r5 = MEM_W(ctx->r5, -0X3924);
    // 0x8004DE18: lw          $a0, 0x0($v0)
    ctx->r4 = MEM_W(ctx->r2, 0X0);
    // 0x8004DE1C: lw          $t0, 0x4($v0)
    ctx->r8 = MEM_W(ctx->r2, 0X4);
    // 0x8004DE20: jal         0x8004ADB0
    ctx->r31 = 0x8004DE28u;
    // 0x8004DE24: subu        $a2, $t0, $a0
    ctx->r6 = SUB32(ctx->r8, ctx->r4);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8004ADB0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8004DE28u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8004DE28;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004DDF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DDF4;
            case 0x8004DE08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE08;
            case 0x8004DE28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE28;
            case 0x8004DE40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE40;
            case 0x8004DE4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE4C;
            case 0x8004DE6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE6C;
            case 0x8004DE84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE84;
            case 0x8004DE9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE9C;
            case 0x8004DF08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF08;
            case 0x8004DF38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF38;
            case 0x8004DF68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF68;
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
    // 0x8004DE24: subu        $a2, $t0, $a0
    ctx->r6 = SUB32(ctx->r8, ctx->r4);
    after_2:
L_8004DE28:
    // 0x8004DE28: lui         $a0, 0x8010
    ctx->r4 = S32(U32(0X8010) << 16);
    // 0x8004DE2C: lui         $a1, 0x8010
    ctx->r5 = S32(U32(0X8010) << 16);
    // 0x8004DE30: lw          $a1, -0x3958($a1)
    ctx->r5 = MEM_W(ctx->r5, -0X3958);
    // 0x8004DE34: lw          $a0, -0x3924($a0)
    ctx->r4 = MEM_W(ctx->r4, -0X3924);
    // 0x8004DE38: jal         0x80050B40
    ctx->r31 = 0x8004DE40u;
    // 0x8004DE3C: addiu       $a2, $zero, 0xBB8
    ctx->r6 = ADD32(0, 0XBB8);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80050B40(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8004DE40u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8004DE40;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004DDF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DDF4;
            case 0x8004DE08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE08;
            case 0x8004DE28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE28;
            case 0x8004DE40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE40;
            case 0x8004DE4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE4C;
            case 0x8004DE6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE6C;
            case 0x8004DE84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE84;
            case 0x8004DE9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE9C;
            case 0x8004DF08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF08;
            case 0x8004DF38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF38;
            case 0x8004DF68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF68;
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
    // 0x8004DE3C: addiu       $a2, $zero, 0xBB8
    ctx->r6 = ADD32(0, 0XBB8);
    after_3:
L_8004DE40:
    // 0x8004DE40: lui         $a0, 0x8010
    ctx->r4 = S32(U32(0X8010) << 16);
    // 0x8004DE44: jal         0x800397BC
    ctx->r31 = 0x8004DE4Cu;
    // 0x8004DE48: lw          $a0, -0x3958($a0)
    ctx->r4 = MEM_W(ctx->r4, -0X3958);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_800397BC(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8004DE4Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8004DE4C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004DDF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DDF4;
            case 0x8004DE08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE08;
            case 0x8004DE28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE28;
            case 0x8004DE40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE40;
            case 0x8004DE4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE4C;
            case 0x8004DE6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE6C;
            case 0x8004DE84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE84;
            case 0x8004DE9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE9C;
            case 0x8004DF08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF08;
            case 0x8004DF38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF38;
            case 0x8004DF68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF68;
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
    // 0x8004DE48: lw          $a0, -0x3958($a0)
    ctx->r4 = MEM_W(ctx->r4, -0X3958);
    after_4:
L_8004DE4C:
    // 0x8004DE4C: lui         $v0, 0x8010
    ctx->r2 = S32(U32(0X8010) << 16);
    // 0x8004DE50: lw          $v0, -0x3868($v0)
    ctx->r2 = MEM_W(ctx->r2, -0X3868);
    // 0x8004DE54: lui         $a1, 0x8010
    ctx->r5 = S32(U32(0X8010) << 16);
    // 0x8004DE58: lw          $a1, -0x3924($a1)
    ctx->r5 = MEM_W(ctx->r5, -0X3924);
    // 0x8004DE5C: lw          $a0, 0x4($v0)
    ctx->r4 = MEM_W(ctx->r2, 0X4);
    // 0x8004DE60: lw          $t1, 0x8($v0)
    ctx->r9 = MEM_W(ctx->r2, 0X8);
    // 0x8004DE64: jal         0x8004ADB0
    ctx->r31 = 0x8004DE6Cu;
    // 0x8004DE68: subu        $a2, $t1, $a0
    ctx->r6 = SUB32(ctx->r9, ctx->r4);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8004ADB0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8004DE6Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8004DE6C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004DDF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DDF4;
            case 0x8004DE08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE08;
            case 0x8004DE28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE28;
            case 0x8004DE40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE40;
            case 0x8004DE4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE4C;
            case 0x8004DE6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE6C;
            case 0x8004DE84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE84;
            case 0x8004DE9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE9C;
            case 0x8004DF08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF08;
            case 0x8004DF38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF38;
            case 0x8004DF68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF68;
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
    // 0x8004DE68: subu        $a2, $t1, $a0
    ctx->r6 = SUB32(ctx->r9, ctx->r4);
    after_5:
L_8004DE6C:
    // 0x8004DE6C: lui         $a0, 0x8010
    ctx->r4 = S32(U32(0X8010) << 16);
    // 0x8004DE70: lui         $a1, 0x8010
    ctx->r5 = S32(U32(0X8010) << 16);
    // 0x8004DE74: lw          $a1, -0x395C($a1)
    ctx->r5 = MEM_W(ctx->r5, -0X395C);
    // 0x8004DE78: lw          $a0, -0x3924($a0)
    ctx->r4 = MEM_W(ctx->r4, -0X3924);
    // 0x8004DE7C: jal         0x80050B40
    ctx->r31 = 0x8004DE84u;
    // 0x8004DE80: addiu       $a2, $zero, 0x1388
    ctx->r6 = ADD32(0, 0X1388);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80050B40(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8004DE84u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8004DE84;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004DDF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DDF4;
            case 0x8004DE08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE08;
            case 0x8004DE28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE28;
            case 0x8004DE40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE40;
            case 0x8004DE4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE4C;
            case 0x8004DE6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE6C;
            case 0x8004DE84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE84;
            case 0x8004DE9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE9C;
            case 0x8004DF08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF08;
            case 0x8004DF38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF38;
            case 0x8004DF68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF68;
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
        goto after_6;
    // 0x8004DE80: addiu       $a2, $zero, 0x1388
    ctx->r6 = ADD32(0, 0X1388);
    after_6:
L_8004DE84:
    // 0x8004DE84: lui         $t2, 0x8010
    ctx->r10 = S32(U32(0X8010) << 16);
    // 0x8004DE88: lw          $t2, -0x3868($t2)
    ctx->r10 = MEM_W(ctx->r10, -0X3868);
    // 0x8004DE8C: lui         $a0, 0x8010
    ctx->r4 = S32(U32(0X8010) << 16);
    // 0x8004DE90: lw          $a0, -0x395C($a0)
    ctx->r4 = MEM_W(ctx->r4, -0X395C);
    // 0x8004DE94: jal         0x8003979C
    ctx->r31 = 0x8004DE9Cu;
    // 0x8004DE98: lw          $a1, 0x8($t2)
    ctx->r5 = MEM_W(ctx->r10, 0X8);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8003979C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8004DE9Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8004DE9C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004DDF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DDF4;
            case 0x8004DE08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE08;
            case 0x8004DE28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE28;
            case 0x8004DE40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE40;
            case 0x8004DE4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE4C;
            case 0x8004DE6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE6C;
            case 0x8004DE84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE84;
            case 0x8004DE9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE9C;
            case 0x8004DF08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF08;
            case 0x8004DF38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF38;
            case 0x8004DF68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF68;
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
        goto after_7;
    // 0x8004DE98: lw          $a1, 0x8($t2)
    ctx->r5 = MEM_W(ctx->r10, 0X8);
    after_7:
L_8004DE9C:
    // 0x8004DE9C: lw          $t3, 0x28($sp)
    ctx->r11 = MEM_W(ctx->r29, 0X28);
    // 0x8004DEA0: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x8004DEA4: lui         $a0, 0x8010
    ctx->r4 = S32(U32(0X8010) << 16);
    // 0x8004DEA8: sw          $t3, -0x6FEC($at)
    MEM_W(-0X6FEC, ctx->r1) = ctx->r11;
    // 0x8004DEAC: lui         $at, 0x100
    ctx->r1 = S32(U32(0X100) << 16);
    // 0x8004DEB0: ori         $at, $at, 0x1
    ctx->r1 = ctx->r1 | 0X1;
    // 0x8004DEB4: beq         $s0, $at, L_8004DEE4
    if (ctx->r16 == ctx->r1) {
        // 0x8004DEB8: lui         $a1, 0x8010
        ctx->r5 = S32(U32(0X8010) << 16);
            goto L_8004DEE4;
    }
    // 0x8004DEB8: lui         $a1, 0x8010
    ctx->r5 = S32(U32(0X8010) << 16);
    // 0x8004DEBC: lui         $at, 0x100
    ctx->r1 = S32(U32(0X100) << 16);
    // 0x8004DEC0: ori         $at, $at, 0x2
    ctx->r1 = ctx->r1 | 0X2;
    // 0x8004DEC4: beq         $s0, $at, L_8004DF10
    if (ctx->r16 == ctx->r1) {
        // 0x8004DEC8: lui         $a0, 0x8010
        ctx->r4 = S32(U32(0X8010) << 16);
            goto L_8004DF10;
    }
    // 0x8004DEC8: lui         $a0, 0x8010
    ctx->r4 = S32(U32(0X8010) << 16);
    // 0x8004DECC: lui         $at, 0x100
    ctx->r1 = S32(U32(0X100) << 16);
    // 0x8004DED0: ori         $at, $at, 0x3
    ctx->r1 = ctx->r1 | 0X3;
    // 0x8004DED4: beq         $s0, $at, L_8004DF40
    if (ctx->r16 == ctx->r1) {
        // 0x8004DED8: lui         $a0, 0x8010
        ctx->r4 = S32(U32(0X8010) << 16);
            goto L_8004DF40;
    }
    // 0x8004DED8: lui         $a0, 0x8010
    ctx->r4 = S32(U32(0X8010) << 16);
    // 0x8004DEDC: b           L_8004DF80
    // 0x8004DEE0: or          $v0, $zero, $zero
        ctx->r2 = 0 | 0;
            goto L_8004DF80;
    // 0x8004DEE0: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8004DEE4:
    // 0x8004DEE4: addiu       $t4, $zero, 0x80
    ctx->r12 = ADD32(0, 0X80);
    // 0x8004DEE8: addiu       $t5, $zero, -0x1
    ctx->r13 = ADD32(0, -0X1);
    // 0x8004DEEC: sw          $t5, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r13;
    // 0x8004DEF0: sw          $t4, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r12;
    // 0x8004DEF4: lw          $a0, -0x395C($a0)
    ctx->r4 = MEM_W(ctx->r4, -0X395C);
    // 0x8004DEF8: lw          $a1, -0x3958($a1)
    ctx->r5 = MEM_W(ctx->r5, -0X3958);
    // 0x8004DEFC: andi        $a2, $s0, 0xFFFF
    ctx->r6 = ctx->r16 & 0XFFFF;
    // 0x8004DF00: jal         0x80039024
    ctx->r31 = 0x8004DF08u;
    // 0x8004DF04: addiu       $a3, $zero, 0x80
    ctx->r7 = ADD32(0, 0X80);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80039024(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8004DF08u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8004DF08;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004DDF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DDF4;
            case 0x8004DE08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE08;
            case 0x8004DE28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE28;
            case 0x8004DE40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE40;
            case 0x8004DE4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE4C;
            case 0x8004DE6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE6C;
            case 0x8004DE84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE84;
            case 0x8004DE9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE9C;
            case 0x8004DF08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF08;
            case 0x8004DF38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF38;
            case 0x8004DF68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF68;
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
        goto after_8;
    // 0x8004DF04: addiu       $a3, $zero, 0x80
    ctx->r7 = ADD32(0, 0X80);
    after_8:
L_8004DF08:
    // 0x8004DF08: b           L_8004DF78
    // 0x8004DF0C: nop
    
            goto L_8004DF78;
    // 0x8004DF0C: nop

L_8004DF10:
    // 0x8004DF10: lui         $a1, 0x8010
    ctx->r5 = S32(U32(0X8010) << 16);
    // 0x8004DF14: addiu       $t6, $zero, 0x80
    ctx->r14 = ADD32(0, 0X80);
    // 0x8004DF18: addiu       $t7, $zero, -0x1
    ctx->r15 = ADD32(0, -0X1);
    // 0x8004DF1C: sw          $t7, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r15;
    // 0x8004DF20: sw          $t6, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r14;
    // 0x8004DF24: lw          $a1, -0x3958($a1)
    ctx->r5 = MEM_W(ctx->r5, -0X3958);
    // 0x8004DF28: lw          $a0, -0x395C($a0)
    ctx->r4 = MEM_W(ctx->r4, -0X395C);
    // 0x8004DF2C: andi        $a2, $s0, 0xFFFF
    ctx->r6 = ctx->r16 & 0XFFFF;
    // 0x8004DF30: jal         0x80039024
    ctx->r31 = 0x8004DF38u;
    // 0x8004DF34: addiu       $a3, $zero, 0xA0
    ctx->r7 = ADD32(0, 0XA0);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80039024(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8004DF38u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8004DF38;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004DDF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DDF4;
            case 0x8004DE08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE08;
            case 0x8004DE28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE28;
            case 0x8004DE40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE40;
            case 0x8004DE4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE4C;
            case 0x8004DE6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE6C;
            case 0x8004DE84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE84;
            case 0x8004DE9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE9C;
            case 0x8004DF08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF08;
            case 0x8004DF38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF38;
            case 0x8004DF68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF68;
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
        goto after_9;
    // 0x8004DF34: addiu       $a3, $zero, 0xA0
    ctx->r7 = ADD32(0, 0XA0);
    after_9:
L_8004DF38:
    // 0x8004DF38: b           L_8004DF78
    // 0x8004DF3C: nop
    
            goto L_8004DF78;
    // 0x8004DF3C: nop

L_8004DF40:
    // 0x8004DF40: lui         $a1, 0x8010
    ctx->r5 = S32(U32(0X8010) << 16);
    // 0x8004DF44: addiu       $t8, $zero, 0x80
    ctx->r24 = ADD32(0, 0X80);
    // 0x8004DF48: addiu       $t9, $zero, -0x1
    ctx->r25 = ADD32(0, -0X1);
    // 0x8004DF4C: sw          $t9, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r25;
    // 0x8004DF50: sw          $t8, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r24;
    // 0x8004DF54: lw          $a1, -0x3958($a1)
    ctx->r5 = MEM_W(ctx->r5, -0X3958);
    // 0x8004DF58: lw          $a0, -0x397C($a0)
    ctx->r4 = MEM_W(ctx->r4, -0X397C);
    // 0x8004DF5C: andi        $a2, $s0, 0xFFFF
    ctx->r6 = ctx->r16 & 0XFFFF;
    // 0x8004DF60: jal         0x80039024
    ctx->r31 = 0x8004DF68u;
    // 0x8004DF64: addiu       $a3, $zero, 0xA0
    ctx->r7 = ADD32(0, 0XA0);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80039024(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8004DF68u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8004DF68;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004DDF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DDF4;
            case 0x8004DE08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE08;
            case 0x8004DE28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE28;
            case 0x8004DE40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE40;
            case 0x8004DE4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE4C;
            case 0x8004DE6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE6C;
            case 0x8004DE84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE84;
            case 0x8004DE9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DE9C;
            case 0x8004DF08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF08;
            case 0x8004DF38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF38;
            case 0x8004DF68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004DF68;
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
        goto after_10;
    // 0x8004DF64: addiu       $a3, $zero, 0xA0
    ctx->r7 = ADD32(0, 0XA0);
    after_10:
L_8004DF68:
    // 0x8004DF68: b           L_8004DF78
    // 0x8004DF6C: nop
    
            goto L_8004DF78;
    // 0x8004DF6C: nop

    // 0x8004DF70: b           L_8004DF80
    // 0x8004DF74: or          $v0, $zero, $zero
        ctx->r2 = 0 | 0;
            goto L_8004DF80;
    // 0x8004DF74: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8004DF78:
    // 0x8004DF78: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x8004DF7C: sw          $v0, -0x6FE8($at)
    MEM_W(-0X6FE8, ctx->r1) = ctx->r2;
L_8004DF80:
    // 0x8004DF80: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
    // 0x8004DF84: lw          $s0, 0x20($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X20);
    // 0x8004DF88: addiu       $sp, $sp, 0x50
    ctx->r29 = ADD32(ctx->r29, 0X50);
    // 0x8004DF8C: jr          $ra
    {
    gpr jr_target_8004DF8C = ctx->r31;
    // 0x8004DF90: nop

    uint32_t jr_target_vram_8004DF8C = U32(jr_target_8004DF8C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8004DF8C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8004DF8C = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8004DF8C) {
    case 0x8004DDF4u: goto L_8004DDF4;
    case 0x8004DE08u: goto L_8004DE08;
    case 0x8004DE28u: goto L_8004DE28;
    case 0x8004DE40u: goto L_8004DE40;
    case 0x8004DE4Cu: goto L_8004DE4C;
    case 0x8004DE6Cu: goto L_8004DE6C;
    case 0x8004DE84u: goto L_8004DE84;
    case 0x8004DE9Cu: goto L_8004DE9C;
    case 0x8004DEE4u: goto L_8004DEE4;
    case 0x8004DF08u: goto L_8004DF08;
    case 0x8004DF10u: goto L_8004DF10;
    case 0x8004DF38u: goto L_8004DF38;
    case 0x8004DF40u: goto L_8004DF40;
    case 0x8004DF68u: goto L_8004DF68;
    case 0x8004DF78u: goto L_8004DF78;
    case 0x8004DF80u: goto L_8004DF80;
    default: break;
    }
    if (jr_target_vram_8004DF8C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8004DF8C);
        return;
    }
    return;
    }
    // 0x8004DF90: nop

;}
RECOMP_FUNC void func_866005B8(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x866005DCu: goto L_866005DC;
        case 0x866005E8u: goto L_866005E8;
        case 0x866005F0u: goto L_866005F0;
        case 0x86600600u: goto L_86600600;
        case 0x86600608u: goto L_86600608;
        case 0x86600610u: goto L_86600610;
        case 0x86600620u: goto L_86600620;
        case 0x86600630u: goto L_86600630;
        case 0x86600638u: goto L_86600638;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_866005B8:
    // 0x866005B8: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x866005BC: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x866005C0: lui         $s0, 0x8660
    ctx->r16 = S32(U32(RELOC_HI16(55, 0X950)) << 16);
    // 0x866005C4: addiu       $s0, $s0, 0x950
    ctx->r16 = ADD32(ctx->r16, (int16_t)RELOC_LO16(55, 0X950));
    // 0x866005C8: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x866005CC: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x866005D0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x866005D4: jal         0x8001BD04
    ctx->r31 = 0x866005DCu;
    // 0x866005D8: addiu       $a1, $zero, 0xB
    ctx->r5 = ADD32(0, 0XB);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8001BD04(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x866005DCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_866005DC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x866005DCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005DC;
            case 0x866005E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005E8;
            case 0x866005F0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005F0;
            case 0x86600600u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600600;
            case 0x86600608u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600608;
            case 0x86600610u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600610;
            case 0x86600620u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600620;
            case 0x86600630u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600630;
            case 0x86600638u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600638;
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
    // 0x866005D8: addiu       $a1, $zero, 0xB
    ctx->r5 = ADD32(0, 0XB);
    after_0:
L_866005DC:
    // 0x866005DC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x866005E0: jal         0x8001BD9C
    ctx->r31 = 0x866005E8u;
    // 0x866005E4: addiu       $a1, $zero, 0xB
    ctx->r5 = ADD32(0, 0XB);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8001BD9C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x866005E8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_866005E8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x866005DCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005DC;
            case 0x866005E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005E8;
            case 0x866005F0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005F0;
            case 0x86600600u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600600;
            case 0x86600608u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600608;
            case 0x86600610u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600610;
            case 0x86600620u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600620;
            case 0x86600630u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600630;
            case 0x86600638u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600638;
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
    // 0x866005E4: addiu       $a1, $zero, 0xB
    ctx->r5 = ADD32(0, 0XB);
    after_1:
L_866005E8:
    // 0x866005E8: jal         0x80017514
    ctx->r31 = 0x866005F0u;
    // 0x866005EC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80017514(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x866005F0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_866005F0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x866005DCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005DC;
            case 0x866005E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005E8;
            case 0x866005F0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005F0;
            case 0x86600600u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600600;
            case 0x86600608u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600608;
            case 0x86600610u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600610;
            case 0x86600620u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600620;
            case 0x86600630u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600630;
            case 0x86600638u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600638;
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
    // 0x866005EC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_2:
L_866005F0:
    // 0x866005F0: bne         $v0, $zero, L_86600618
    if (ctx->r2 != 0) {
        // 0x866005F4: nop
    
            goto L_86600618;
    }
    // 0x866005F4: nop

L_866005F8:
    // 0x866005F8: jal         0x86600020
    ctx->r31 = 0x86600600u;
    // 0x866005FC: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_86600020(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x86600600u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_86600600;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x866005DCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005DC;
            case 0x866005E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005E8;
            case 0x866005F0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005F0;
            case 0x86600600u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600600;
            case 0x86600608u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600608;
            case 0x86600610u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600610;
            case 0x86600620u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600620;
            case 0x86600630u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600630;
            case 0x86600638u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600638;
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
    // 0x866005FC: nop

    after_3:
L_86600600:
    // 0x86600600: jal         0x86600438
    ctx->r31 = 0x86600608u;
    // 0x86600604: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_86600438(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x86600608u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_86600608;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x866005DCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005DC;
            case 0x866005E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005E8;
            case 0x866005F0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005F0;
            case 0x86600600u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600600;
            case 0x86600608u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600608;
            case 0x86600610u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600610;
            case 0x86600620u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600620;
            case 0x86600630u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600630;
            case 0x86600638u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600638;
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
    // 0x86600604: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_4:
L_86600608:
    // 0x86600608: jal         0x80017514
    ctx->r31 = 0x86600610u;
    // 0x8660060C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80017514(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x86600610u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_86600610;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x866005DCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005DC;
            case 0x866005E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005E8;
            case 0x866005F0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005F0;
            case 0x86600600u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600600;
            case 0x86600608u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600608;
            case 0x86600610u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600610;
            case 0x86600620u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600620;
            case 0x86600630u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600630;
            case 0x86600638u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600638;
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
    // 0x8660060C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_5:
L_86600610:
    // 0x86600610: beq         $v0, $zero, L_866005F8
    if (ctx->r2 == 0) {
        // 0x86600614: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x86600610u)
            goto L_866005F8;
    }
    // 0x86600614: nop

L_86600618:
    // 0x86600618: jal         0x80006CB4
    ctx->r31 = 0x86600620u;
    // 0x8660061C: addiu       $a0, $zero, 0x1E
    ctx->r4 = ADD32(0, 0X1E);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80006CB4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x86600620u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_86600620;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x866005DCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005DC;
            case 0x866005E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005E8;
            case 0x866005F0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005F0;
            case 0x86600600u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600600;
            case 0x86600608u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600608;
            case 0x86600610u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600610;
            case 0x86600620u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600620;
            case 0x86600630u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600630;
            case 0x86600638u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600638;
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
        goto after_6;
    // 0x8660061C: addiu       $a0, $zero, 0x1E
    ctx->r4 = ADD32(0, 0X1E);
    after_6:
L_86600620:
    // 0x86600620: or          $s0, $zero, $zero
    ctx->r16 = 0 | 0;
    // 0x86600624: addiu       $s1, $zero, 0x1E
    ctx->r17 = ADD32(0, 0X1E);
L_86600628:
    // 0x86600628: jal         0x86600020
    ctx->r31 = 0x86600630u;
    // 0x8660062C: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_86600020(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x86600630u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_86600630;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x866005DCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005DC;
            case 0x866005E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005E8;
            case 0x866005F0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005F0;
            case 0x86600600u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600600;
            case 0x86600608u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600608;
            case 0x86600610u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600610;
            case 0x86600620u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600620;
            case 0x86600630u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600630;
            case 0x86600638u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600638;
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
        goto after_7;
    // 0x8660062C: nop

    after_7:
L_86600630:
    // 0x86600630: jal         0x86600438
    ctx->r31 = 0x86600638u;
    // 0x86600634: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_86600438(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x86600638u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_86600638;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x866005DCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005DC;
            case 0x866005E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005E8;
            case 0x866005F0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_866005F0;
            case 0x86600600u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600600;
            case 0x86600608u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600608;
            case 0x86600610u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600610;
            case 0x86600620u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600620;
            case 0x86600630u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600630;
            case 0x86600638u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86600638;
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
        goto after_8;
    // 0x86600634: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_8:
L_86600638:
    // 0x86600638: addiu       $s0, $s0, 0x1
    ctx->r16 = ADD32(ctx->r16, 0X1);
    // 0x8660063C: bne         $s0, $s1, L_86600628
    if (ctx->r16 != ctx->r17) {
        // 0x86600640: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8660063Cu)
            goto L_86600628;
    }
    // 0x86600640: nop

    // 0x86600644: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x86600648: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x8660064C: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x86600650: jr          $ra
    {
    gpr jr_target_86600650 = ctx->r31;
    // 0x86600654: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    uint32_t jr_target_vram_86600650 = U32(jr_target_86600650);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[55];
    uint32_t jr_section_offset = jr_target_vram_86600650 - jr_section_base;
    if (jr_section_base != 0x86600000u && jr_section_offset < 0x00000940u) {
    jr_target_vram_86600650 = 0x86600000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_86600650) {
    case 0x866005DCu: goto L_866005DC;
    case 0x866005E8u: goto L_866005E8;
    case 0x866005F0u: goto L_866005F0;
    case 0x866005F8u: goto L_866005F8;
    case 0x86600600u: goto L_86600600;
    case 0x86600608u: goto L_86600608;
    case 0x86600610u: goto L_86600610;
    case 0x86600618u: goto L_86600618;
    case 0x86600620u: goto L_86600620;
    case 0x86600628u: goto L_86600628;
    case 0x86600630u: goto L_86600630;
    case 0x86600638u: goto L_86600638;
    default: break;
    }
    if (jr_target_vram_86600650 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_86600650);
        return;
    }
    return;
    }
    // 0x86600654: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_831011D4(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_831011D4:
    // 0x831011D4: sw          $a0, 0x0($sp)
    MEM_W(0X0, ctx->r29) = ctx->r4;
    // 0x831011D8: sw          $a2, 0x8($sp)
    MEM_W(0X8, ctx->r29) = ctx->r6;
    // 0x831011DC: sll         $a2, $a2, 16
    ctx->r6 = S32(ctx->r6 << 16);
    // 0x831011E0: sll         $a0, $a0, 16
    ctx->r4 = S32(ctx->r4 << 16);
    // 0x831011E4: sra         $a0, $a0, 16
    ctx->r4 = S32(SIGNED(ctx->r4) >> 16);
    // 0x831011E8: sra         $a2, $a2, 16
    ctx->r6 = S32(SIGNED(ctx->r6) >> 16);
    // 0x831011EC: lui         $v0, 0x800A
    ctx->r2 = S32(U32(0X800A) << 16);
    // 0x831011F0: addiu       $v0, $v0, 0x7420
    ctx->r2 = ADD32(ctx->r2, 0X7420);
    // 0x831011F4: addu        $v1, $a0, $a2
    ctx->r3 = ADD32(ctx->r4, ctx->r6);
    // 0x831011F8: lw          $t0, 0x0($v0)
    ctx->r8 = MEM_W(ctx->r2, 0X0);
    // 0x831011FC: addiu       $v1, $v1, -0x1
    ctx->r3 = ADD32(ctx->r3, -0X1);
    // 0x83101200: sll         $v1, $v1, 2
    ctx->r3 = S32(ctx->r3 << 2);
    // 0x83101204: sw          $a3, 0xC($sp)
    MEM_W(0XC, ctx->r29) = ctx->r7;
    // 0x83101208: sll         $v1, $v1, 16
    ctx->r3 = S32(ctx->r3 << 16);
    // 0x8310120C: sll         $a3, $a3, 16
    ctx->r7 = S32(ctx->r7 << 16);
    // 0x83101210: sra         $v1, $v1, 16
    ctx->r3 = S32(SIGNED(ctx->r3) >> 16);
    // 0x83101214: addiu       $t6, $t0, 0x8
    ctx->r14 = ADD32(ctx->r8, 0X8);
    // 0x83101218: sra         $a3, $a3, 16
    ctx->r7 = S32(SIGNED(ctx->r7) >> 16);
    // 0x8310121C: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x83101220: blez        $v1, L_83101230
    if (SIGNED(ctx->r3) <= 0) {
        // 0x83101224: sw          $t6, 0x0($v0)
        MEM_W(0X0, ctx->r2) = ctx->r14;
            goto L_83101230;
    }
    // 0x83101224: sw          $t6, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r14;
    // 0x83101228: b           L_83101234
    // 0x8310122C: or          $a1, $v1, $zero
        ctx->r5 = ctx->r3 | 0;
            goto L_83101234;
    // 0x8310122C: or          $a1, $v1, $zero
    ctx->r5 = ctx->r3 | 0;
L_83101230:
    // 0x83101230: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
L_83101234:
    // 0x83101234: lh          $t7, 0x6($sp)
    ctx->r15 = MEM_H(ctx->r29, 0X6);
    // 0x83101238: andi        $t3, $a1, 0xFFF
    ctx->r11 = ctx->r5 & 0XFFF;
    // 0x8310123C: sll         $t4, $t3, 12
    ctx->r12 = S32(ctx->r11 << 12);
    // 0x83101240: addu        $v1, $t7, $a3
    ctx->r3 = ADD32(ctx->r15, ctx->r7);
    // 0x83101244: addiu       $v1, $v1, -0x1
    ctx->r3 = ADD32(ctx->r3, -0X1);
    // 0x83101248: sll         $v1, $v1, 2
    ctx->r3 = S32(ctx->r3 << 2);
    // 0x8310124C: sll         $v1, $v1, 16
    ctx->r3 = S32(ctx->r3 << 16);
    // 0x83101250: sra         $v1, $v1, 16
    ctx->r3 = S32(SIGNED(ctx->r3) >> 16);
    // 0x83101254: blez        $v1, L_83101264
    if (SIGNED(ctx->r3) <= 0) {
        // 0x83101258: lui         $at, 0xE400
        ctx->r1 = S32(U32(0XE400) << 16);
            goto L_83101264;
    }
    // 0x83101258: lui         $at, 0xE400
    ctx->r1 = S32(U32(0XE400) << 16);
    // 0x8310125C: b           L_83101268
    // 0x83101260: or          $a2, $v1, $zero
        ctx->r6 = ctx->r3 | 0;
            goto L_83101268;
    // 0x83101260: or          $a2, $v1, $zero
    ctx->r6 = ctx->r3 | 0;
L_83101264:
    // 0x83101264: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
L_83101268:
    // 0x83101268: andi        $t8, $a2, 0xFFF
    ctx->r24 = ctx->r6 & 0XFFF;
    // 0x8310126C: or          $a3, $a0, $zero
    ctx->r7 = ctx->r4 | 0;
    // 0x83101270: sll         $a3, $a3, 18
    ctx->r7 = S32(ctx->r7 << 18);
    // 0x83101274: or          $t9, $t8, $at
    ctx->r25 = ctx->r24 | ctx->r1;
    // 0x83101278: or          $t5, $t9, $t4
    ctx->r13 = ctx->r25 | ctx->r12;
    // 0x8310127C: sra         $a3, $a3, 16
    ctx->r7 = S32(SIGNED(ctx->r7) >> 16);
    // 0x83101280: blez        $a3, L_83101290
    if (SIGNED(ctx->r7) <= 0) {
        // 0x83101284: sw          $t5, 0x0($t0)
        MEM_W(0X0, ctx->r8) = ctx->r13;
            goto L_83101290;
    }
    // 0x83101284: sw          $t5, 0x0($t0)
    MEM_W(0X0, ctx->r8) = ctx->r13;
    // 0x83101288: b           L_83101294
    // 0x8310128C: or          $a1, $a3, $zero
        ctx->r5 = ctx->r7 | 0;
            goto L_83101294;
    // 0x8310128C: or          $a1, $a3, $zero
    ctx->r5 = ctx->r7 | 0;
L_83101290:
    // 0x83101290: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
L_83101294:
    // 0x83101294: lh          $a0, 0x6($sp)
    ctx->r4 = MEM_H(ctx->r29, 0X6);
    // 0x83101298: andi        $t7, $a1, 0xFFF
    ctx->r15 = ctx->r5 & 0XFFF;
    // 0x8310129C: sll         $t8, $t7, 12
    ctx->r24 = S32(ctx->r15 << 12);
    // 0x831012A0: sll         $a0, $a0, 2
    ctx->r4 = S32(ctx->r4 << 2);
    // 0x831012A4: sll         $t2, $a0, 16
    ctx->r10 = S32(ctx->r4 << 16);
    // 0x831012A8: sra         $t2, $t2, 16
    ctx->r10 = S32(SIGNED(ctx->r10) >> 16);
    // 0x831012AC: blez        $t2, L_831012BC
    if (SIGNED(ctx->r10) <= 0) {
        // 0x831012B0: or          $a2, $zero, $zero
        ctx->r6 = 0 | 0;
            goto L_831012BC;
    }
    // 0x831012B0: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    // 0x831012B4: b           L_831012BC
    // 0x831012B8: or          $a2, $t2, $zero
        ctx->r6 = ctx->r10 | 0;
            goto L_831012BC;
    // 0x831012B8: or          $a2, $t2, $zero
    ctx->r6 = ctx->r10 | 0;
L_831012BC:
    // 0x831012BC: andi        $t6, $a2, 0xFFF
    ctx->r14 = ctx->r6 & 0XFFF;
    // 0x831012C0: or          $t3, $t6, $t8
    ctx->r11 = ctx->r14 | ctx->r24;
    // 0x831012C4: sw          $t3, 0x4($t0)
    MEM_W(0X4, ctx->r8) = ctx->r11;
    // 0x831012C8: lw          $v1, 0x0($v0)
    ctx->r3 = MEM_W(ctx->r2, 0X0);
    // 0x831012CC: lui         $t4, 0xE100
    ctx->r12 = S32(U32(0XE100) << 16);
    // 0x831012D0: addiu       $t9, $v1, 0x8
    ctx->r25 = ADD32(ctx->r3, 0X8);
    // 0x831012D4: sw          $t9, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r25;
    // 0x831012D8: bgez        $a3, L_83101340
    if (SIGNED(ctx->r7) >= 0) {
        // 0x831012DC: sw          $t4, 0x0($v1)
        MEM_W(0X0, ctx->r3) = ctx->r12;
            goto L_83101340;
    }
    // 0x831012DC: sw          $t4, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r12;
    // 0x831012E0: lh          $t0, 0x1A($sp)
    ctx->r8 = MEM_H(ctx->r29, 0X1A);
    // 0x831012E4: bgez        $t0, L_83101314
    if (SIGNED(ctx->r8) >= 0) {
        // 0x831012E8: nop
    
            goto L_83101314;
    }
    // 0x831012E8: nop

    // 0x831012EC: multu       $a3, $t0
    result = U64(U32(ctx->r7)) * U64(U32(ctx->r8)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x831012F0: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    // 0x831012F4: mflo        $a1
    ctx->r5 = lo;
    // 0x831012F8: sra         $a1, $a1, 7
    ctx->r5 = S32(SIGNED(ctx->r5) >> 7);
    // 0x831012FC: blez        $a1, L_8310130C
    if (SIGNED(ctx->r5) <= 0) {
        // 0x83101300: nop
    
            goto L_8310130C;
    }
    // 0x83101300: nop

    // 0x83101304: b           L_83101348
    // 0x83101308: or          $a3, $a1, $zero
        ctx->r7 = ctx->r5 | 0;
            goto L_83101348;
    // 0x83101308: or          $a3, $a1, $zero
    ctx->r7 = ctx->r5 | 0;
L_8310130C:
    // 0x8310130C: b           L_83101348
    // 0x83101310: or          $a3, $a2, $zero
        ctx->r7 = ctx->r6 | 0;
            goto L_83101348;
    // 0x83101310: or          $a3, $a2, $zero
    ctx->r7 = ctx->r6 | 0;
L_83101314:
    // 0x83101314: multu       $a3, $t0
    result = U64(U32(ctx->r7)) * U64(U32(ctx->r8)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x83101318: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    // 0x8310131C: mflo        $a1
    ctx->r5 = lo;
    // 0x83101320: sra         $a1, $a1, 7
    ctx->r5 = S32(SIGNED(ctx->r5) >> 7);
    // 0x83101324: bgez        $a1, L_83101334
    if (SIGNED(ctx->r5) >= 0) {
        // 0x83101328: nop
    
            goto L_83101334;
    }
    // 0x83101328: nop

    // 0x8310132C: b           L_83101334
    // 0x83101330: or          $a2, $a1, $zero
        ctx->r6 = ctx->r5 | 0;
            goto L_83101334;
    // 0x83101330: or          $a2, $a1, $zero
    ctx->r6 = ctx->r5 | 0;
L_83101334:
    // 0x83101334: or          $a1, $a2, $zero
    ctx->r5 = ctx->r6 | 0;
    // 0x83101338: b           L_83101348
    // 0x8310133C: or          $a3, $a1, $zero
        ctx->r7 = ctx->r5 | 0;
            goto L_83101348;
    // 0x8310133C: or          $a3, $a1, $zero
    ctx->r7 = ctx->r5 | 0;
L_83101340:
    // 0x83101340: or          $a3, $zero, $zero
    ctx->r7 = 0 | 0;
    // 0x83101344: lh          $t0, 0x1A($sp)
    ctx->r8 = MEM_H(ctx->r29, 0X1A);
L_83101348:
    // 0x83101348: bgez        $a0, L_831013B0
    if (SIGNED(ctx->r4) >= 0) {
        // 0x8310134C: lh          $t5, 0x16($sp)
        ctx->r13 = MEM_H(ctx->r29, 0X16);
            goto L_831013B0;
    }
    // 0x8310134C: lh          $t5, 0x16($sp)
    ctx->r13 = MEM_H(ctx->r29, 0X16);
    // 0x83101350: lh          $a0, 0x1E($sp)
    ctx->r4 = MEM_H(ctx->r29, 0X1E);
    // 0x83101354: bgez        $a0, L_83101384
    if (SIGNED(ctx->r4) >= 0) {
        // 0x83101358: nop
    
            goto L_83101384;
    }
    // 0x83101358: nop

    // 0x8310135C: multu       $t2, $a0
    result = U64(U32(ctx->r10)) * U64(U32(ctx->r4)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x83101360: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    // 0x83101364: mflo        $a1
    ctx->r5 = lo;
    // 0x83101368: sra         $a1, $a1, 7
    ctx->r5 = S32(SIGNED(ctx->r5) >> 7);
    // 0x8310136C: blez        $a1, L_8310137C
    if (SIGNED(ctx->r5) <= 0) {
        // 0x83101370: nop
    
            goto L_8310137C;
    }
    // 0x83101370: nop

    // 0x83101374: b           L_831013B8
    // 0x83101378: or          $a2, $a1, $zero
        ctx->r6 = ctx->r5 | 0;
            goto L_831013B8;
    // 0x83101378: or          $a2, $a1, $zero
    ctx->r6 = ctx->r5 | 0;
L_8310137C:
    // 0x8310137C: b           L_831013BC
    // 0x83101380: lh          $t8, 0x12($sp)
        ctx->r24 = MEM_H(ctx->r29, 0X12);
            goto L_831013BC;
    // 0x83101380: lh          $t8, 0x12($sp)
    ctx->r24 = MEM_H(ctx->r29, 0X12);
L_83101384:
    // 0x83101384: multu       $t2, $a0
    result = U64(U32(ctx->r10)) * U64(U32(ctx->r4)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x83101388: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    // 0x8310138C: mflo        $a1
    ctx->r5 = lo;
    // 0x83101390: sra         $a1, $a1, 7
    ctx->r5 = S32(SIGNED(ctx->r5) >> 7);
    // 0x83101394: bgez        $a1, L_831013A4
    if (SIGNED(ctx->r5) >= 0) {
        // 0x83101398: nop
    
            goto L_831013A4;
    }
    // 0x83101398: nop

    // 0x8310139C: b           L_831013A4
    // 0x831013A0: or          $a2, $a1, $zero
        ctx->r6 = ctx->r5 | 0;
            goto L_831013A4;
    // 0x831013A0: or          $a2, $a1, $zero
    ctx->r6 = ctx->r5 | 0;
L_831013A4:
    // 0x831013A4: or          $a1, $a2, $zero
    ctx->r5 = ctx->r6 | 0;
    // 0x831013A8: b           L_831013B8
    // 0x831013AC: or          $a2, $a1, $zero
        ctx->r6 = ctx->r5 | 0;
            goto L_831013B8;
    // 0x831013AC: or          $a2, $a1, $zero
    ctx->r6 = ctx->r5 | 0;
L_831013B0:
    // 0x831013B0: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    // 0x831013B4: lh          $a0, 0x1E($sp)
    ctx->r4 = MEM_H(ctx->r29, 0X1E);
L_831013B8:
    // 0x831013B8: lh          $t8, 0x12($sp)
    ctx->r24 = MEM_H(ctx->r29, 0X12);
L_831013BC:
    // 0x831013BC: subu        $t7, $t5, $a2
    ctx->r15 = SUB32(ctx->r13, ctx->r6);
    // 0x831013C0: andi        $t6, $t7, 0xFFFF
    ctx->r14 = ctx->r15 & 0XFFFF;
    // 0x831013C4: subu        $t3, $t8, $a3
    ctx->r11 = SUB32(ctx->r24, ctx->r7);
    // 0x831013C8: sll         $t4, $t3, 16
    ctx->r12 = S32(ctx->r11 << 16);
    // 0x831013CC: or          $t5, $t6, $t4
    ctx->r13 = ctx->r14 | ctx->r12;
    // 0x831013D0: sw          $t5, 0x4($v1)
    MEM_W(0X4, ctx->r3) = ctx->r13;
    // 0x831013D4: lw          $t1, 0x0($v0)
    ctx->r9 = MEM_W(ctx->r2, 0X0);
    // 0x831013D8: andi        $t6, $a0, 0xFFFF
    ctx->r14 = ctx->r4 & 0XFFFF;
    // 0x831013DC: sll         $t9, $t0, 16
    ctx->r25 = S32(ctx->r8 << 16);
    // 0x831013E0: addiu       $t7, $t1, 0x8
    ctx->r15 = ADD32(ctx->r9, 0X8);
    // 0x831013E4: sw          $t7, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r15;
    // 0x831013E8: or          $t4, $t9, $t6
    ctx->r12 = ctx->r25 | ctx->r14;
    // 0x831013EC: lui         $t8, 0xF100
    ctx->r24 = S32(U32(0XF100) << 16);
    // 0x831013F0: sw          $t8, 0x0($t1)
    MEM_W(0X0, ctx->r9) = ctx->r24;
    // 0x831013F4: jr          $ra
    {
    gpr jr_target_831013F4 = ctx->r31;
    // 0x831013F8: sw          $t4, 0x4($t1)
    MEM_W(0X4, ctx->r9) = ctx->r12;
    uint32_t jr_target_vram_831013F4 = U32(jr_target_831013F4);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[171];
    uint32_t jr_section_offset = jr_target_vram_831013F4 - jr_section_base;
    if (jr_section_base != 0x83100000u && jr_section_offset < 0x00001EE0u) {
    jr_target_vram_831013F4 = 0x83100000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_831013F4) {
    case 0x83101230u: goto L_83101230;
    case 0x83101234u: goto L_83101234;
    case 0x83101264u: goto L_83101264;
    case 0x83101268u: goto L_83101268;
    case 0x83101290u: goto L_83101290;
    case 0x83101294u: goto L_83101294;
    case 0x831012BCu: goto L_831012BC;
    case 0x8310130Cu: goto L_8310130C;
    case 0x83101314u: goto L_83101314;
    case 0x83101334u: goto L_83101334;
    case 0x83101340u: goto L_83101340;
    case 0x83101348u: goto L_83101348;
    case 0x8310137Cu: goto L_8310137C;
    case 0x83101384u: goto L_83101384;
    case 0x831013A4u: goto L_831013A4;
    case 0x831013B0u: goto L_831013B0;
    case 0x831013B8u: goto L_831013B8;
    case 0x831013BCu: goto L_831013BC;
    default: break;
    }
    if (jr_target_vram_831013F4 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_831013F4);
        return;
    }
    return;
    }
    // 0x831013F8: sw          $t4, 0x4($t1)
    MEM_W(0X4, ctx->r9) = ctx->r12;
;}
RECOMP_FUNC void func_8140A37C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8140A37C:
    // 0x8140A37C: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8140A380: lh          $t6, 0x4($sp)
    ctx->r14 = MEM_H(ctx->r29, 0X4);
    // 0x8140A384: sw          $a2, 0x8($sp)
    MEM_W(0X8, ctx->r29) = ctx->r6;
    // 0x8140A388: sh          $t6, 0x9A($a0)
    MEM_H(0X9A, ctx->r4) = ctx->r14;
    // 0x8140A38C: lh          $t7, 0x6($sp)
    ctx->r15 = MEM_H(ctx->r29, 0X6);
    // 0x8140A390: sh          $t7, 0x9C($a0)
    MEM_H(0X9C, ctx->r4) = ctx->r15;
    // 0x8140A394: lh          $t8, 0x8($sp)
    ctx->r24 = MEM_H(ctx->r29, 0X8);
    // 0x8140A398: jr          $ra
    {
    gpr jr_target_8140A398 = ctx->r31;
    // 0x8140A39C: sh          $t8, 0x9E($a0)
    MEM_H(0X9E, ctx->r4) = ctx->r24;
    uint32_t jr_target_vram_8140A398 = U32(jr_target_8140A398);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[147];
    uint32_t jr_section_offset = jr_target_vram_8140A398 - jr_section_base;
    if (jr_section_base != 0x81400000u && jr_section_offset < 0x0000E620u) {
    jr_target_vram_8140A398 = 0x81400000u + jr_section_offset;
    }
    }
    if (jr_target_vram_8140A398 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8140A398);
        return;
    }
    return;
    }
    // 0x8140A39C: sh          $t8, 0x9E($a0)
    MEM_H(0X9E, ctx->r4) = ctx->r24;
;}
RECOMP_FUNC void Memmap_GetSegmentVaddr(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_80001D10:
    // 0x80001D10: srl         $t6, $a0, 28
    ctx->r14 = S32(U32(ctx->r4) >> 28);
    // 0x80001D14: bne         $t6, $zero, L_80001D58
    if (ctx->r14 != 0) {
        // 0x80001D18: lui         $a2, 0x800A
        ctx->r6 = S32(U32(0X800A) << 16);
            goto L_80001D58;
    }
    // 0x80001D18: lui         $a2, 0x800A
    ctx->r6 = S32(U32(0X800A) << 16);
    // 0x80001D1C: lui         $at, 0xF00
    ctx->r1 = S32(U32(0XF00) << 16);
    // 0x80001D20: and         $v1, $a0, $at
    ctx->r3 = ctx->r4 & ctx->r1;
    // 0x80001D24: srl         $v1, $v1, 24
    ctx->r3 = S32(U32(ctx->r3) >> 24);
    // 0x80001D28: addiu       $a2, $a2, 0x5870
    ctx->r6 = ADD32(ctx->r6, 0X5870);
    // 0x80001D2C: sll         $t7, $v1, 3
    ctx->r15 = S32(ctx->r3 << 3);
    // 0x80001D30: addu        $t8, $a2, $t7
    ctx->r24 = ADD32(ctx->r6, ctx->r15);
    // 0x80001D34: lw          $t9, 0x0($t8)
    ctx->r25 = MEM_W(ctx->r24, 0X0);
    // 0x80001D38: lui         $at, 0xFF
    ctx->r1 = S32(U32(0XFF) << 16);
    // 0x80001D3C: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80001D40: beq         $t9, $zero, L_80001D58
    if (ctx->r25 == 0) {
        // 0x80001D44: and         $a1, $a0, $at
        ctx->r5 = ctx->r4 & ctx->r1;
            goto L_80001D58;
    }
    // 0x80001D44: and         $a1, $a0, $at
    ctx->r5 = ctx->r4 & ctx->r1;
    // 0x80001D48: sll         $t0, $v1, 3
    ctx->r8 = S32(ctx->r3 << 3);
    // 0x80001D4C: addu        $t1, $a2, $t0
    ctx->r9 = ADD32(ctx->r6, ctx->r8);
    // 0x80001D50: lw          $t2, 0x0($t1)
    ctx->r10 = MEM_W(ctx->r9, 0X0);
    // 0x80001D54: addu        $a0, $t2, $a1
    ctx->r4 = ADD32(ctx->r10, ctx->r5);
L_80001D58:
    // 0x80001D58: jr          $ra
    {
    gpr jr_target_80001D58 = ctx->r31;
    // 0x80001D5C: or          $v0, $a0, $zero
    ctx->r2 = ctx->r4 | 0;
    uint32_t jr_target_vram_80001D58 = U32(jr_target_80001D58);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80001D58 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80001D58 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80001D58) {
    case 0x80001D58u: goto L_80001D58;
    default: break;
    }
    if (jr_target_vram_80001D58 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80001D58);
        return;
    }
    return;
    }
    // 0x80001D5C: or          $v0, $a0, $zero
    ctx->r2 = ctx->r4 | 0;
;}
RECOMP_FUNC void func_88315CD0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_88315CD0:
    // 0x88315CD0: bne         $a0, $a1, L_88315CE0
    if (ctx->r4 != ctx->r5) {
        // 0x88315CD4: sltu        $at, $a0, $a1
        ctx->r1 = ctx->r4 < ctx->r5 ? 1 : 0;
            goto L_88315CE0;
    }
    // 0x88315CD4: sltu        $at, $a0, $a1
    ctx->r1 = ctx->r4 < ctx->r5 ? 1 : 0;
    // 0x88315CD8: jr          $ra
    {
    gpr jr_target_88315CD8 = ctx->r31;
    // 0x88315CDC: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    uint32_t jr_target_vram_88315CD8 = U32(jr_target_88315CD8);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[103];
    uint32_t jr_section_offset = jr_target_vram_88315CD8 - jr_section_base;
    if (jr_section_base != 0x88300000u && jr_section_offset < 0x0001A4C0u) {
    jr_target_vram_88315CD8 = 0x88300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_88315CD8) {
    case 0x88315CE0u: goto L_88315CE0;
    case 0x88315CF0u: goto L_88315CF0;
    default: break;
    }
    if (jr_target_vram_88315CD8 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_88315CD8);
        return;
    }
    return;
    }
    // 0x88315CDC: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_88315CE0:
    // 0x88315CE0: beq         $at, $zero, L_88315CF0
    if (ctx->r1 == 0) {
        // 0x88315CE4: addiu       $v0, $zero, 0x1
        ctx->r2 = ADD32(0, 0X1);
            goto L_88315CF0;
    }
    // 0x88315CE4: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x88315CE8: b           L_88315CF0
    // 0x88315CEC: addiu       $v0, $zero, -0x1
        ctx->r2 = ADD32(0, -0X1);
            goto L_88315CF0;
    // 0x88315CEC: addiu       $v0, $zero, -0x1
    ctx->r2 = ADD32(0, -0X1);
L_88315CF0:
    // 0x88315CF0: or          $v1, $v0, $zero
    ctx->r3 = ctx->r2 | 0;
    // 0x88315CF4: jr          $ra
    {
    gpr jr_target_88315CF4 = ctx->r31;
    // 0x88315CF8: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_88315CF4 = U32(jr_target_88315CF4);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[103];
    uint32_t jr_section_offset = jr_target_vram_88315CF4 - jr_section_base;
    if (jr_section_base != 0x88300000u && jr_section_offset < 0x0001A4C0u) {
    jr_target_vram_88315CF4 = 0x88300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_88315CF4) {
    case 0x88315CE0u: goto L_88315CE0;
    case 0x88315CF0u: goto L_88315CF0;
    default: break;
    }
    if (jr_target_vram_88315CF4 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_88315CF4);
        return;
    }
    return;
    }
    // 0x88315CF8: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void func_80019420(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x80019458u: goto L_80019458;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_80019420:
    // 0x80019420: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x80019424: sw          $ra, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r31;
    // 0x80019428: sw          $s2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r18;
    // 0x8001942C: sw          $s1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r17;
    // 0x80019430: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x80019434: lb          $v0, 0x0($a1)
    ctx->r2 = MEM_B(ctx->r5, 0X0);
    // 0x80019438: or          $s0, $a1, $zero
    ctx->r16 = ctx->r5 | 0;
    // 0x8001943C: or          $s2, $a0, $zero
    ctx->r18 = ctx->r4 | 0;
    // 0x80019440: beq         $v0, $zero, L_8001946C
    if (ctx->r2 == 0) {
        // 0x80019444: addiu       $s1, $zero, 0x3
        ctx->r17 = ADD32(0, 0X3);
            goto L_8001946C;
    }
    // 0x80019444: addiu       $s1, $zero, 0x3
    ctx->r17 = ADD32(0, 0X3);
L_80019448:
    // 0x80019448: bne         $s1, $v0, L_8001945C
    if (ctx->r17 != ctx->r2) {
        // 0x8001944C: or          $a0, $s2, $zero
        ctx->r4 = ctx->r18 | 0;
            goto L_8001945C;
    }
    // 0x8001944C: or          $a0, $s2, $zero
    ctx->r4 = ctx->r18 | 0;
    // 0x80019450: jal         0x80018B70
    ctx->r31 = 0x80019458u;
    // 0x80019454: lw          $a1, 0x4($s0)
    ctx->r5 = MEM_W(ctx->r16, 0X4);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    process_geo_layout(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80019458u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80019458;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80019458u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80019458;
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
    // 0x80019454: lw          $a1, 0x4($s0)
    ctx->r5 = MEM_W(ctx->r16, 0X4);
    after_0:
L_80019458:
    // 0x80019458: sw          $v0, 0x4($s0)
    MEM_W(0X4, ctx->r16) = ctx->r2;
L_8001945C:
    // 0x8001945C: lb          $v0, 0x8($s0)
    ctx->r2 = MEM_B(ctx->r16, 0X8);
    // 0x80019460: addiu       $s0, $s0, 0x8
    ctx->r16 = ADD32(ctx->r16, 0X8);
    // 0x80019464: bne         $v0, $zero, L_80019448
    if (ctx->r2 != 0) {
        // 0x80019468: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x80019464u)
            goto L_80019448;
    }
    // 0x80019468: nop

L_8001946C:
    // 0x8001946C: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
    // 0x80019470: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80019474: lw          $s1, 0x1C($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X1C);
    // 0x80019478: lw          $s2, 0x20($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X20);
    // 0x8001947C: jr          $ra
    {
    gpr jr_target_8001947C = ctx->r31;
    // 0x80019480: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    uint32_t jr_target_vram_8001947C = U32(jr_target_8001947C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8001947C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8001947C = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8001947C) {
    case 0x80019448u: goto L_80019448;
    case 0x80019458u: goto L_80019458;
    case 0x8001945Cu: goto L_8001945C;
    case 0x8001946Cu: goto L_8001946C;
    default: break;
    }
    if (jr_target_vram_8001947C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8001947C);
        return;
    }
    return;
    }
    // 0x80019480: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
;}
RECOMP_FUNC void func_8002FF20(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8002FF20:
    // 0x8002FF20: lui         $at, 0x8007
    ctx->r1 = S32(U32(0X8007) << 16);
    // 0x8002FF24: jr          $ra
    {
    gpr jr_target_8002FF24 = ctx->r31;
    // 0x8002FF28: sw          $zero, 0x5F90($at)
    MEM_W(0X5F90, ctx->r1) = 0;
    uint32_t jr_target_vram_8002FF24 = U32(jr_target_8002FF24);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8002FF24 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8002FF24 = 0x80000400u + jr_section_offset;
    }
    }
    if (jr_target_vram_8002FF24 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8002FF24);
        return;
    }
    return;
    }
    // 0x8002FF28: sw          $zero, 0x5F90($at)
    MEM_W(0X5F90, ctx->r1) = 0;
;}
RECOMP_FUNC void func_84334808(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x84334858u: goto L_84334858;
        case 0x84334868u: goto L_84334868;
        case 0x8433488Cu: goto L_8433488C;
        case 0x84334894u: goto L_84334894;
        case 0x843348A4u: goto L_843348A4;
        case 0x843348B8u: goto L_843348B8;
        case 0x843348C8u: goto L_843348C8;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_84334808:
    // 0x84334808: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x8433480C: sw          $ra, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r31;
    // 0x84334810: sw          $s0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r16;
    // 0x84334814: lh          $v0, 0xB2($a0)
    ctx->r2 = MEM_H(ctx->r4, 0XB2);
    // 0x84334818: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8433481C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x84334820: beq         $v0, $at, L_84334850
    if (ctx->r2 == ctx->r1) {
        // 0x84334824: addiu       $at, $zero, 0x2
        ctx->r1 = ADD32(0, 0X2);
            goto L_84334850;
    }
    // 0x84334824: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x84334828: beq         $v0, $at, L_84334860
    if (ctx->r2 == ctx->r1) {
        // 0x8433482C: or          $a0, $s0, $zero
        ctx->r4 = ctx->r16 | 0;
            goto L_84334860;
    }
    // 0x8433482C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x84334830: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x84334834: beq         $v0, $at, L_84334870
    if (ctx->r2 == ctx->r1) {
        // 0x84334838: or          $a0, $s0, $zero
        ctx->r4 = ctx->r16 | 0;
            goto L_84334870;
    }
    // 0x84334838: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x8433483C: addiu       $at, $zero, 0x4
    ctx->r1 = ADD32(0, 0X4);
    // 0x84334840: beq         $v0, $at, L_843348C0
    if (ctx->r2 == ctx->r1) {
        // 0x84334844: nop
    
            goto L_843348C0;
    }
    // 0x84334844: nop

    // 0x84334848: b           L_843348CC
    // 0x8433484C: lw          $ra, 0x24($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X24);
            goto L_843348CC;
    // 0x8433484C: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
L_84334850:
    // 0x84334850: jal         0x843347A4
    ctx->r31 = 0x84334858u;
    // 0x84334854: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_843347A4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84334858u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84334858;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84334858u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334858;
            case 0x84334868u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334868;
            case 0x8433488Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8433488C;
            case 0x84334894u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334894;
            case 0x843348A4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348A4;
            case 0x843348B8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348B8;
            case 0x843348C8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348C8;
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
    // 0x84334854: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_0:
L_84334858:
    // 0x84334858: b           L_843348CC
    // 0x8433485C: lw          $ra, 0x24($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X24);
            goto L_843348CC;
    // 0x8433485C: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
L_84334860:
    // 0x84334860: jal         0x8140826C
    ctx->r31 = 0x84334868u;
    // 0x84334864: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8140826C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84334868u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84334868;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84334858u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334858;
            case 0x84334868u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334868;
            case 0x8433488Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8433488C;
            case 0x84334894u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334894;
            case 0x843348A4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348A4;
            case 0x843348B8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348B8;
            case 0x843348C8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348C8;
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
    // 0x84334864: addiu       $a1, $zero, 0x1
    ctx->r5 = ADD32(0, 0X1);
    after_1:
L_84334868:
    // 0x84334868: b           L_843348CC
    // 0x8433486C: lw          $ra, 0x24($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X24);
            goto L_843348CC;
    // 0x8433486C: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
L_84334870:
    // 0x84334870: addiu       $t6, $zero, 0x2
    ctx->r14 = ADD32(0, 0X2);
    // 0x84334874: sw          $t6, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r14;
    // 0x84334878: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
    // 0x8433487C: addiu       $a2, $zero, 0x3
    ctx->r6 = ADD32(0, 0X3);
    // 0x84334880: addiu       $a3, $zero, 0x1
    ctx->r7 = ADD32(0, 0X1);
    // 0x84334884: jal         0x814084D8
    ctx->r31 = 0x8433488Cu;
    // 0x84334888: sw          $zero, 0x14($sp)
    MEM_W(0X14, ctx->r29) = 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_814084D8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8433488Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8433488C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84334858u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334858;
            case 0x84334868u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334868;
            case 0x8433488Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8433488C;
            case 0x84334894u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334894;
            case 0x843348A4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348A4;
            case 0x843348B8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348B8;
            case 0x843348C8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348C8;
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
    // 0x84334888: sw          $zero, 0x14($sp)
    MEM_W(0X14, ctx->r29) = 0;
    after_2:
L_8433488C:
    // 0x8433488C: jal         0x81409EA0
    ctx->r31 = 0x84334894u;
    // 0x84334890: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_81409EA0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84334894u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84334894;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84334858u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334858;
            case 0x84334868u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334868;
            case 0x8433488Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8433488C;
            case 0x84334894u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334894;
            case 0x843348A4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348A4;
            case 0x843348B8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348B8;
            case 0x843348C8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348C8;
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
    // 0x84334890: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_3:
L_84334894:
    // 0x84334894: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x84334898: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
    // 0x8433489C: jal         0x8140D908
    ctx->r31 = 0x843348A4u;
    // 0x843348A0: addiu       $a2, $zero, 0x20
    ctx->r6 = ADD32(0, 0X20);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8140D908(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x843348A4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_843348A4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84334858u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334858;
            case 0x84334868u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334868;
            case 0x8433488Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8433488C;
            case 0x84334894u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334894;
            case 0x843348A4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348A4;
            case 0x843348B8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348B8;
            case 0x843348C8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348C8;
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
    // 0x843348A0: addiu       $a2, $zero, 0x20
    ctx->r6 = ADD32(0, 0X20);
    after_4:
L_843348A4:
    // 0x843348A4: lui         $a2, 0x3DCC
    ctx->r6 = S32(U32(0X3DCC) << 16);
    // 0x843348A8: ori         $a2, $a2, 0xCCCD
    ctx->r6 = ctx->r6 | 0XCCCD;
    // 0x843348AC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x843348B0: jal         0x8140B98C
    ctx->r31 = 0x843348B8u;
    // 0x843348B4: lui         $a1, 0x3FC0
    ctx->r5 = S32(U32(0X3FC0) << 16);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8140B98C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x843348B8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_843348B8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84334858u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334858;
            case 0x84334868u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334868;
            case 0x8433488Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8433488C;
            case 0x84334894u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334894;
            case 0x843348A4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348A4;
            case 0x843348B8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348B8;
            case 0x843348C8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348C8;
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
    // 0x843348B4: lui         $a1, 0x3FC0
    ctx->r5 = S32(U32(0X3FC0) << 16);
    after_5:
L_843348B8:
    // 0x843348B8: b           L_843348CC
    // 0x843348BC: lw          $ra, 0x24($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X24);
            goto L_843348CC;
    // 0x843348BC: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
L_843348C0:
    // 0x843348C0: jal         0x81408150
    ctx->r31 = 0x843348C8u;
    // 0x843348C4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_81408150(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x843348C8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_843348C8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84334858u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334858;
            case 0x84334868u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334868;
            case 0x8433488Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8433488C;
            case 0x84334894u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84334894;
            case 0x843348A4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348A4;
            case 0x843348B8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348B8;
            case 0x843348C8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843348C8;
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
        goto after_6;
    // 0x843348C4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_6:
L_843348C8:
    // 0x843348C8: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
L_843348CC:
    // 0x843348CC: lw          $s0, 0x20($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X20);
    // 0x843348D0: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x843348D4: jr          $ra
    {
    gpr jr_target_843348D4 = ctx->r31;
    // 0x843348D8: nop

    uint32_t jr_target_vram_843348D4 = U32(jr_target_843348D4);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_843348D4 - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_843348D4 = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_843348D4) {
    case 0x84334850u: goto L_84334850;
    case 0x84334858u: goto L_84334858;
    case 0x84334860u: goto L_84334860;
    case 0x84334868u: goto L_84334868;
    case 0x84334870u: goto L_84334870;
    case 0x8433488Cu: goto L_8433488C;
    case 0x84334894u: goto L_84334894;
    case 0x843348A4u: goto L_843348A4;
    case 0x843348B8u: goto L_843348B8;
    case 0x843348C0u: goto L_843348C0;
    case 0x843348C8u: goto L_843348C8;
    case 0x843348CCu: goto L_843348CC;
    default: break;
    }
    if (jr_target_vram_843348D4 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_843348D4);
        return;
    }
    return;
    }
    // 0x843348D8: nop

;}
RECOMP_FUNC void func_814060D4(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_814060D4:
    // 0x814060D4: lui         $t3, 0x8141
    ctx->r11 = S32(U32(0X8141) << 16);
    // 0x814060D8: addiu       $t3, $t3, -0x1948
    ctx->r11 = ADD32(ctx->r11, -0X1948);
    // 0x814060DC: lw          $t0, 0x0($t3)
    ctx->r8 = MEM_W(ctx->r11, 0X0);
    // 0x814060E0: negu        $t1, $a1
    ctx->r9 = SUB32(0, ctx->r5);
    // 0x814060E4: lui         $t2, 0x800A
    ctx->r10 = S32(U32(0X800A) << 16);
    // 0x814060E8: multu       $a0, $t0
    result = U64(U32(ctx->r4)) * U64(U32(ctx->r8)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x814060EC: addiu       $t2, $t2, 0x7420
    ctx->r10 = ADD32(ctx->r10, 0X7420);
    // 0x814060F0: lw          $v1, 0x0($t2)
    ctx->r3 = MEM_W(ctx->r10, 0X0);
    // 0x814060F4: lui         $at, 0xF200
    ctx->r1 = S32(U32(0XF200) << 16);
    // 0x814060F8: addiu       $t6, $v1, 0x8
    ctx->r14 = ADD32(ctx->r3, 0X8);
    // 0x814060FC: sw          $t6, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r14;
    // 0x81406100: mflo        $t7
    ctx->r15 = lo;
    // 0x81406104: andi        $t8, $t7, 0xFFF
    ctx->r24 = ctx->r15 & 0XFFF;
    // 0x81406108: sll         $t9, $t8, 12
    ctx->r25 = S32(ctx->r24 << 12);
    // 0x8140610C: multu       $t1, $t0
    result = U64(U32(ctx->r9)) * U64(U32(ctx->r8)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x81406110: or          $t4, $t9, $at
    ctx->r12 = ctx->r25 | ctx->r1;
    // 0x81406114: mflo        $t5
    ctx->r13 = lo;
    // 0x81406118: andi        $t6, $t5, 0xFFF
    ctx->r14 = ctx->r13 & 0XFFF;
    // 0x8140611C: or          $t7, $t4, $t6
    ctx->r15 = ctx->r12 | ctx->r14;
    // 0x81406120: sw          $t7, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r15;
    // 0x81406124: lw          $t0, 0x0($t3)
    ctx->r8 = MEM_W(ctx->r11, 0X0);
    // 0x81406128: multu       $a0, $t0
    result = U64(U32(ctx->r4)) * U64(U32(ctx->r8)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x8140612C: mflo        $t8
    ctx->r24 = lo;
    // 0x81406130: addu        $t9, $t8, $a2
    ctx->r25 = ADD32(ctx->r24, ctx->r6);
    // 0x81406134: addiu       $t5, $t9, -0x1
    ctx->r13 = ADD32(ctx->r25, -0X1);
    // 0x81406138: multu       $t1, $t0
    result = U64(U32(ctx->r9)) * U64(U32(ctx->r8)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x8140613C: sll         $t4, $t5, 2
    ctx->r12 = S32(ctx->r13 << 2);
    // 0x81406140: andi        $t6, $t4, 0xFFF
    ctx->r14 = ctx->r12 & 0XFFF;
    // 0x81406144: sll         $t7, $t6, 12
    ctx->r15 = S32(ctx->r14 << 12);
    // 0x81406148: mflo        $t8
    ctx->r24 = lo;
    // 0x8140614C: addu        $t9, $t8, $a3
    ctx->r25 = ADD32(ctx->r24, ctx->r7);
    // 0x81406150: addiu       $t5, $t9, -0x1
    ctx->r13 = ADD32(ctx->r25, -0X1);
    // 0x81406154: sll         $t4, $t5, 2
    ctx->r12 = S32(ctx->r13 << 2);
    // 0x81406158: andi        $t6, $t4, 0xFFF
    ctx->r14 = ctx->r12 & 0XFFF;
    // 0x8140615C: or          $t8, $t7, $t6
    ctx->r24 = ctx->r15 | ctx->r14;
    // 0x81406160: jr          $ra
    {
    gpr jr_target_81406160 = ctx->r31;
    // 0x81406164: sw          $t8, 0x4($v1)
    MEM_W(0X4, ctx->r3) = ctx->r24;
    uint32_t jr_target_vram_81406160 = U32(jr_target_81406160);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[147];
    uint32_t jr_section_offset = jr_target_vram_81406160 - jr_section_base;
    if (jr_section_base != 0x81400000u && jr_section_offset < 0x0000E620u) {
    jr_target_vram_81406160 = 0x81400000u + jr_section_offset;
    }
    }
    if (jr_target_vram_81406160 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_81406160);
        return;
    }
    return;
    }
    // 0x81406164: sw          $t8, 0x4($v1)
    MEM_W(0X4, ctx->r3) = ctx->r24;
;}
RECOMP_FUNC void n_alSynStartVoiceParams(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8004FF6Cu: goto L_8004FF6C;
        case 0x8004FFE4u: goto L_8004FFE4;
        case 0x80050004u: goto L_80050004;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8004FF40:
    // 0x8004FF40: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x8004FF44: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8004FF48: sw          $a0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r4;
    // 0x8004FF4C: sw          $a1, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r5;
    // 0x8004FF50: sw          $a2, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r6;
    // 0x8004FF54: sw          $a3, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r7;
    // 0x8004FF58: lw          $t7, 0x8($a0)
    ctx->r15 = MEM_W(ctx->r4, 0X8);
    // 0x8004FF5C: beql        $t7, $zero, L_80050008
    if (ctx->r15 == 0) {
        // 0x8004FF60: lw          $ra, 0x14($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X14);
            goto L_80050008;
    }
    goto skip_0;
    // 0x8004FF60: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    skip_0:
    // 0x8004FF64: jal         0x800495F8
    ctx->r31 = 0x8004FF6Cu;
    // 0x8004FF68: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    __n_allocParam(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8004FF6Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8004FF6C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004FF6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004FF6C;
            case 0x8004FFE4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004FFE4;
            case 0x80050004u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80050004;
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
    // 0x8004FF68: nop

    after_0:
L_8004FF6C:
    // 0x8004FF6C: beq         $v0, $zero, L_80050004
    if (ctx->r2 == 0) {
        // 0x8004FF70: or          $a2, $v0, $zero
        ctx->r6 = ctx->r2 | 0;
            goto L_80050004;
    }
    // 0x8004FF70: or          $a2, $v0, $zero
    ctx->r6 = ctx->r2 | 0;
    // 0x8004FF74: lbu         $v0, 0x37($sp)
    ctx->r2 = MEM_BU(ctx->r29, 0X37);
    // 0x8004FF78: lw          $v1, 0x20($sp)
    ctx->r3 = MEM_W(ctx->r29, 0X20);
    // 0x8004FF7C: lui         $t8, 0x8008
    ctx->r24 = S32(U32(0X8008) << 16);
    // 0x8004FF80: slti        $at, $v0, 0x80
    ctx->r1 = SIGNED(ctx->r2) < 0X80 ? 1 : 0;
    // 0x8004FF84: bne         $at, $zero, L_8004FF90
    if (ctx->r1 != 0) {
        // 0x8004FF88: nop
    
            goto L_8004FF90;
    }
    // 0x8004FF88: nop

    // 0x8004FF8C: addiu       $v0, $zero, 0x7F
    ctx->r2 = ADD32(0, 0X7F);
L_8004FF90:
    // 0x8004FF90: lw          $t8, -0x7A7C($t8)
    ctx->r24 = MEM_W(ctx->r24, -0X7A7C);
    // 0x8004FF94: lw          $t0, 0x8($v1)
    ctx->r8 = MEM_W(ctx->r3, 0X8);
    // 0x8004FF98: addiu       $t3, $zero, 0xD
    ctx->r11 = ADD32(0, 0XD);
    // 0x8004FF9C: lw          $t9, 0x1C($t8)
    ctx->r25 = MEM_W(ctx->r24, 0X1C);
    // 0x8004FFA0: lw          $t1, 0x88($t0)
    ctx->r9 = MEM_W(ctx->r8, 0X88);
    // 0x8004FFA4: sw          $zero, 0x0($a2)
    MEM_W(0X0, ctx->r6) = 0;
    // 0x8004FFA8: sh          $t3, 0x8($a2)
    MEM_H(0X8, ctx->r6) = ctx->r11;
    // 0x8004FFAC: addu        $t2, $t9, $t1
    ctx->r10 = ADD32(ctx->r25, ctx->r9);
    // 0x8004FFB0: sw          $t2, 0x4($a2)
    MEM_W(0X4, ctx->r6) = ctx->r10;
    // 0x8004FFB4: lh          $t4, 0x1A($v1)
    ctx->r12 = MEM_H(ctx->r3, 0X1A);
    // 0x8004FFB8: sh          $t4, 0xA($a2)
    MEM_H(0XA, ctx->r6) = ctx->r12;
    // 0x8004FFBC: lbu         $t5, 0x33($sp)
    ctx->r13 = MEM_BU(ctx->r29, 0X33);
    // 0x8004FFC0: sb          $t5, 0x12($a2)
    MEM_B(0X12, ctx->r6) = ctx->r13;
    // 0x8004FFC4: lh          $t6, 0x2E($sp)
    ctx->r14 = MEM_H(ctx->r29, 0X2E);
    // 0x8004FFC8: sb          $v0, 0x13($a2)
    MEM_B(0X13, ctx->r6) = ctx->r2;
    // 0x8004FFCC: sh          $t6, 0x10($a2)
    MEM_H(0X10, ctx->r6) = ctx->r14;
    // 0x8004FFD0: lwc1        $f4, 0x28($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X28);
    // 0x8004FFD4: swc1        $f4, 0xC($a2)
    MEM_W(0XC, ctx->r6) = ctx->f4.u32l;
    // 0x8004FFD8: sw          $a2, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r6;
    // 0x8004FFDC: jal         0x80049734
    ctx->r31 = 0x8004FFE4u;
    // 0x8004FFE0: lw          $a0, 0x38($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X38);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    _n_timeToSamples(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8004FFE4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8004FFE4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004FF6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004FF6C;
            case 0x8004FFE4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004FFE4;
            case 0x80050004u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80050004;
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
    // 0x8004FFE0: lw          $a0, 0x38($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X38);
    after_1:
L_8004FFE4:
    // 0x8004FFE4: lw          $a2, 0x1C($sp)
    ctx->r6 = MEM_W(ctx->r29, 0X1C);
    // 0x8004FFE8: addiu       $a1, $zero, 0x3
    ctx->r5 = ADD32(0, 0X3);
    // 0x8004FFEC: sw          $v0, 0x14($a2)
    MEM_W(0X14, ctx->r6) = ctx->r2;
    // 0x8004FFF0: lw          $t7, 0x24($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X24);
    // 0x8004FFF4: sw          $t7, 0x18($a2)
    MEM_W(0X18, ctx->r6) = ctx->r15;
    // 0x8004FFF8: lw          $t8, 0x20($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X20);
    // 0x8004FFFC: jal         0x80047500
    ctx->r31 = 0x80050004u;
    // 0x80050000: lw          $a0, 0x8($t8)
    ctx->r4 = MEM_W(ctx->r24, 0X8);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    n_alEnvmixerParam(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80050004u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80050004;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004FF6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004FF6C;
            case 0x8004FFE4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004FFE4;
            case 0x80050004u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80050004;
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
    // 0x80050000: lw          $a0, 0x8($t8)
    ctx->r4 = MEM_W(ctx->r24, 0X8);
    after_2:
L_80050004:
    // 0x80050004: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_80050008:
    // 0x80050008: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x8005000C: jr          $ra
    {
    gpr jr_target_8005000C = ctx->r31;
    // 0x80050010: nop

    uint32_t jr_target_vram_8005000C = U32(jr_target_8005000C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005000C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005000C = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005000C) {
    case 0x8004FF6Cu: goto L_8004FF6C;
    case 0x8004FF90u: goto L_8004FF90;
    case 0x8004FFE4u: goto L_8004FFE4;
    case 0x80050004u: goto L_80050004;
    case 0x80050008u: goto L_80050008;
    default: break;
    }
    if (jr_target_vram_8005000C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005000C);
        return;
    }
    return;
    }
    // 0x80050010: nop

;}
RECOMP_FUNC void func_84341830(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x84341850u: goto L_84341850;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_84341830:
    // 0x84341830: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x84341834: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x84341838: lh          $t6, 0xB2($a0)
    ctx->r14 = MEM_H(ctx->r4, 0XB2);
    // 0x8434183C: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x84341840: bnel        $t6, $at, L_84341854
    if (ctx->r14 != ctx->r1) {
        // 0x84341844: lw          $ra, 0x14($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X14);
            goto L_84341854;
    }
    goto skip_0;
    // 0x84341844: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    skip_0:
    // 0x84341848: jal         0x84340E40
    ctx->r31 = 0x84341850u;
    // 0x8434184C: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_84340E40(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84341850u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84341850;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84341850u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84341850;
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
    // 0x8434184C: addiu       $a1, $zero, 0x2
    ctx->r5 = ADD32(0, 0X2);
    after_0:
L_84341850:
    // 0x84341850: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_84341854:
    // 0x84341854: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x84341858: jr          $ra
    {
    gpr jr_target_84341858 = ctx->r31;
    // 0x8434185C: nop

    uint32_t jr_target_vram_84341858 = U32(jr_target_84341858);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_84341858 - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_84341858 = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_84341858) {
    case 0x84341850u: goto L_84341850;
    case 0x84341854u: goto L_84341854;
    default: break;
    }
    if (jr_target_vram_84341858 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_84341858);
        return;
    }
    return;
    }
    // 0x8434185C: nop

;}
RECOMP_FUNC void func_8432C524(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8432C524:
    // 0x8432C524: sw          $a0, 0x0($sp)
    MEM_W(0X0, ctx->r29) = ctx->r4;
    // 0x8432C528: andi        $a0, $a0, 0xFF
    ctx->r4 = ctx->r4 & 0XFF;
    // 0x8432C52C: lui         $at, 0x8439
    ctx->r1 = S32(U32(RELOC_HI16(259, 0X902C4)) << 16);
    // 0x8432C530: jr          $ra
    {
    gpr jr_target_8432C530 = ctx->r31;
    // 0x8432C534: sw          $a0, 0x2C4($at)
    MEM_W((int16_t)RELOC_LO16(259, 0X902C4), ctx->r1) = ctx->r4;
    uint32_t jr_target_vram_8432C530 = U32(jr_target_8432C530);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_8432C530 - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_8432C530 = 0x84300000u + jr_section_offset;
    }
    }
    if (jr_target_vram_8432C530 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8432C530);
        return;
    }
    return;
    }
    // 0x8432C534: sw          $a0, 0x2C4($at)
    MEM_W((int16_t)RELOC_LO16(259, 0X902C4), ctx->r1) = ctx->r4;
;}
RECOMP_FUNC void func_82F0DD90(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x82F0E4E0u: goto L_82F0E4E0;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_82F0DD90:
    // 0x82F0DD90: lui         $v1, 0x800A
    ctx->r3 = S32(U32(0X800A) << 16);
    // 0x82F0DD94: addiu       $v1, $v1, 0x7420
    ctx->r3 = ADD32(ctx->r3, 0X7420);
    // 0x82F0DD98: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82F0DD9C: addiu       $sp, $sp, -0x70
    ctx->r29 = ADD32(ctx->r29, -0X70);
    // 0x82F0DDA0: sw          $a2, 0x78($sp)
    MEM_W(0X78, ctx->r29) = ctx->r6;
    // 0x82F0DDA4: addiu       $t6, $v0, 0x8
    ctx->r14 = ADD32(ctx->r2, 0X8);
    // 0x82F0DDA8: sll         $a2, $a2, 16
    ctx->r6 = S32(ctx->r6 << 16);
    // 0x82F0DDAC: sw          $ra, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r31;
    // 0x82F0DDB0: sw          $a0, 0x70($sp)
    MEM_W(0X70, ctx->r29) = ctx->r4;
    // 0x82F0DDB4: sw          $a1, 0x74($sp)
    MEM_W(0X74, ctx->r29) = ctx->r5;
    // 0x82F0DDB8: sw          $t6, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r14;
    // 0x82F0DDBC: lui         $t7, 0xDE00
    ctx->r15 = S32(U32(0XDE00) << 16);
    // 0x82F0DDC0: sra         $a2, $a2, 16
    ctx->r6 = S32(SIGNED(ctx->r6) >> 16);
    // 0x82F0DDC4: sw          $t7, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r15;
    // 0x82F0DDC8: sll         $t7, $a2, 7
    ctx->r15 = S32(ctx->r6 << 7);
    // 0x82F0DDCC: addiu       $at, $zero, 0xFF
    ctx->r1 = ADD32(0, 0XFF);
    // 0x82F0DDD0: div         $zero, $t7, $at
    lo = S32(S64(S32(ctx->r15)) / S64(S32(ctx->r1))); hi = S32(S64(S32(ctx->r15)) % S64(S32(ctx->r1)));
    // 0x82F0DDD4: lui         $t8, 0x82F1
    ctx->r24 = S32(U32(RELOC_HI16(175, 0X13F90)) << 16);
    // 0x82F0DDD8: addiu       $t8, $t8, 0x3F90
    ctx->r24 = ADD32(ctx->r24, (int16_t)RELOC_LO16(175, 0X13F90));
    // 0x82F0DDDC: sw          $t8, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r24;
    // 0x82F0DDE0: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82F0DDE4: mflo        $t8
    ctx->r24 = lo;
    // 0x82F0DDE8: lui         $t6, 0xFB00
    ctx->r14 = S32(U32(0XFB00) << 16);
    // 0x82F0DDEC: addiu       $t9, $v0, 0x8
    ctx->r25 = ADD32(ctx->r2, 0X8);
    // 0x82F0DDF0: sw          $t9, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r25;
    // 0x82F0DDF4: andi        $t9, $t8, 0xFF
    ctx->r25 = ctx->r24 & 0XFF;
    // 0x82F0DDF8: sw          $t6, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r14;
    // 0x82F0DDFC: ori         $t6, $t9, 0x3200
    ctx->r14 = ctx->r25 | 0X3200;
    // 0x82F0DE00: sw          $t6, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r14;
    // 0x82F0DE04: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82F0DE08: lui         $t9, 0x302
    ctx->r25 = S32(U32(0X302) << 16);
    // 0x82F0DE0C: addiu       $t9, $t9, 0x6368
    ctx->r25 = ADD32(ctx->r25, 0X6368);
    // 0x82F0DE10: addiu       $t7, $v0, 0x8
    ctx->r15 = ADD32(ctx->r2, 0X8);
    // 0x82F0DE14: sw          $t7, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r15;
    // 0x82F0DE18: lui         $t8, 0xFD90
    ctx->r24 = S32(U32(0XFD90) << 16);
    // 0x82F0DE1C: sw          $t8, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r24;
    // 0x82F0DE20: sw          $t9, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r25;
    // 0x82F0DE24: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82F0DE28: lui         $t8, 0x701
    ctx->r24 = S32(U32(0X701) << 16);
    // 0x82F0DE2C: lui         $t7, 0xF590
    ctx->r15 = S32(U32(0XF590) << 16);
    // 0x82F0DE30: addiu       $t6, $v0, 0x8
    ctx->r14 = ADD32(ctx->r2, 0X8);
    // 0x82F0DE34: sw          $t6, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r14;
    // 0x82F0DE38: ori         $t7, $t7, 0x100
    ctx->r15 = ctx->r15 | 0X100;
    // 0x82F0DE3C: ori         $t8, $t8, 0x4051
    ctx->r24 = ctx->r24 | 0X4051;
    // 0x82F0DE40: sw          $t8, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r24;
    // 0x82F0DE44: sw          $t7, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r15;
    // 0x82F0DE48: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82F0DE4C: lui         $t6, 0xE600
    ctx->r14 = S32(U32(0XE600) << 16);
    // 0x82F0DE50: lui         $t8, 0xF300
    ctx->r24 = S32(U32(0XF300) << 16);
    // 0x82F0DE54: addiu       $t9, $v0, 0x8
    ctx->r25 = ADD32(ctx->r2, 0X8);
    // 0x82F0DE58: sw          $t9, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r25;
    // 0x82F0DE5C: sw          $t6, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r14;
    // 0x82F0DE60: sw          $zero, 0x4($v0)
    MEM_W(0X4, ctx->r2) = 0;
    // 0x82F0DE64: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82F0DE68: lui         $t9, 0x70F
    ctx->r25 = S32(U32(0X70F) << 16);
    // 0x82F0DE6C: ori         $t9, $t9, 0xF400
    ctx->r25 = ctx->r25 | 0XF400;
    // 0x82F0DE70: addiu       $t7, $v0, 0x8
    ctx->r15 = ADD32(ctx->r2, 0X8);
    // 0x82F0DE74: sw          $t7, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r15;
    // 0x82F0DE78: sw          $t8, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r24;
    // 0x82F0DE7C: sw          $t9, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r25;
    // 0x82F0DE80: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82F0DE84: lui         $t7, 0xE700
    ctx->r15 = S32(U32(0XE700) << 16);
    // 0x82F0DE88: lui         $t9, 0xF580
    ctx->r25 = S32(U32(0XF580) << 16);
    // 0x82F0DE8C: addiu       $t6, $v0, 0x8
    ctx->r14 = ADD32(ctx->r2, 0X8);
    // 0x82F0DE90: sw          $t6, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r14;
    // 0x82F0DE94: sw          $t7, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r15;
    // 0x82F0DE98: sw          $zero, 0x4($v0)
    MEM_W(0X4, ctx->r2) = 0;
    // 0x82F0DE9C: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82F0DEA0: lui         $t6, 0x101
    ctx->r14 = S32(U32(0X101) << 16);
    // 0x82F0DEA4: ori         $t6, $t6, 0x4051
    ctx->r14 = ctx->r14 | 0X4051;
    // 0x82F0DEA8: addiu       $t8, $v0, 0x8
    ctx->r24 = ADD32(ctx->r2, 0X8);
    // 0x82F0DEAC: sw          $t8, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r24;
    // 0x82F0DEB0: ori         $t9, $t9, 0x500
    ctx->r25 = ctx->r25 | 0X500;
    // 0x82F0DEB4: sw          $t9, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r25;
    // 0x82F0DEB8: sw          $t6, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r14;
    // 0x82F0DEBC: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82F0DEC0: lui         $t8, 0xF200
    ctx->r24 = S32(U32(0XF200) << 16);
    // 0x82F0DEC4: lui         $t6, 0x107
    ctx->r14 = S32(U32(0X107) << 16);
    // 0x82F0DEC8: addiu       $t7, $v0, 0x8
    ctx->r15 = ADD32(ctx->r2, 0X8);
    // 0x82F0DECC: sw          $t7, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r15;
    // 0x82F0DED0: sw          $v0, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r2;
    // 0x82F0DED4: sw          $t8, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r24;
    // 0x82F0DED8: lw          $t7, 0x34($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X34);
    // 0x82F0DEDC: lui         $at, 0x4080
    ctx->r1 = S32(U32(0X4080) << 16);
    // 0x82F0DEE0: mtc1        $at, $f0
    ctx->f0.u32l = ctx->r1;
    // 0x82F0DEE4: ori         $t6, $t6, 0xC07C
    ctx->r14 = ctx->r14 | 0XC07C;
    // 0x82F0DEE8: lui         $at, 0x82F1
    ctx->r1 = S32(U32(RELOC_HI16(175, 0X13FC0)) << 16);
    // 0x82F0DEEC: sw          $t6, 0x4($t7)
    MEM_W(0X4, ctx->r15) = ctx->r14;
    // 0x82F0DEF0: lwc1        $f2, 0x3FC0($at)
    ctx->f2.u32l = MEM_W(ctx->r1, (int16_t)RELOC_LO16(175, 0X13FC0));
    // 0x82F0DEF4: addiu       $t6, $zero, 0x1
    ctx->r14 = ADD32(0, 0X1);
    // 0x82F0DEF8: lw          $a0, 0x0($v1)
    ctx->r4 = MEM_W(ctx->r3, 0X0);
    // 0x82F0DEFC: mul.s       $f4, $f2, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f4.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x82F0DF00: lui         $at, 0x41F8
    ctx->r1 = S32(U32(0X41F8) << 16);
    // 0x82F0DF04: mtc1        $at, $f12
    ctx->f12.u32l = ctx->r1;
    // 0x82F0DF08: lui         $at, 0x82F1
    ctx->r1 = S32(U32(RELOC_HI16(175, 0X13FC4)) << 16);
    // 0x82F0DF0C: lwc1        $f14, 0x3FC4($at)
    ctx->f14.u32l = MEM_W(ctx->r1, (int16_t)RELOC_LO16(175, 0X13FC4));
    // 0x82F0DF10: addiu       $t8, $a0, 0x8
    ctx->r24 = ADD32(ctx->r4, 0X8);
    // 0x82F0DF14: lui         $t4, 0xF200
    ctx->r12 = S32(U32(0XF200) << 16);
    // 0x82F0DF18: cfc1        $t9, $FpcCsr
    ctx->r25 = get_cop1_cs();
    // 0x82F0DF1C: ctc1        $t6, $FpcCsr
    set_cop1_cs(ctx->r14);
    // 0x82F0DF20: sw          $t8, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r24;
    // 0x82F0DF24: addiu       $a2, $zero, 0xC0
    ctx->r6 = ADD32(0, 0XC0);
    // 0x82F0DF28: cvt.w.s     $f6, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    ctx->f6.u32l = CVT_W_S(ctx->f4.fl);
    // 0x82F0DF2C: addiu       $a3, $zero, 0xC0
    ctx->r7 = ADD32(0, 0XC0);
    // 0x82F0DF30: cfc1        $t6, $FpcCsr
    ctx->r14 = get_cop1_cs();
    // 0x82F0DF34: nop

    // 0x82F0DF38: andi        $t6, $t6, 0x78
    ctx->r14 = ctx->r14 & 0X78;
    // 0x82F0DF3C: beq         $t6, $zero, L_82F0DF88
    if (ctx->r14 == 0) {
        // 0x82F0DF40: lui         $at, 0x4F00
        ctx->r1 = S32(U32(0X4F00) << 16);
            goto L_82F0DF88;
    }
    // 0x82F0DF40: lui         $at, 0x4F00
    ctx->r1 = S32(U32(0X4F00) << 16);
    // 0x82F0DF44: mtc1        $at, $f6
    ctx->f6.u32l = ctx->r1;
    // 0x82F0DF48: addiu       $t6, $zero, 0x1
    ctx->r14 = ADD32(0, 0X1);
    // 0x82F0DF4C: sub.s       $f6, $f4, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f4.fl - ctx->f6.fl;
    // 0x82F0DF50: ctc1        $t6, $FpcCsr
    set_cop1_cs(ctx->r14);
    // 0x82F0DF54: nop

    // 0x82F0DF58: cvt.w.s     $f6, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    ctx->f6.u32l = CVT_W_S(ctx->f6.fl);
    // 0x82F0DF5C: cfc1        $t6, $FpcCsr
    ctx->r14 = get_cop1_cs();
    // 0x82F0DF60: nop

    // 0x82F0DF64: andi        $t6, $t6, 0x78
    ctx->r14 = ctx->r14 & 0X78;
    // 0x82F0DF68: bne         $t6, $zero, L_82F0DF80
    if (ctx->r14 != 0) {
        // 0x82F0DF6C: nop
    
            goto L_82F0DF80;
    }
    // 0x82F0DF6C: nop

    // 0x82F0DF70: mfc1        $t6, $f6
    ctx->r14 = (int32_t)ctx->f6.u32l;
    // 0x82F0DF74: lui         $at, 0x8000
    ctx->r1 = S32(U32(0X8000) << 16);
    // 0x82F0DF78: b           L_82F0DF98
    // 0x82F0DF7C: or          $t6, $t6, $at
        ctx->r14 = ctx->r14 | ctx->r1;
            goto L_82F0DF98;
    // 0x82F0DF7C: or          $t6, $t6, $at
    ctx->r14 = ctx->r14 | ctx->r1;
L_82F0DF80:
    // 0x82F0DF80: b           L_82F0DF98
    // 0x82F0DF84: addiu       $t6, $zero, -0x1
        ctx->r14 = ADD32(0, -0X1);
            goto L_82F0DF98;
    // 0x82F0DF84: addiu       $t6, $zero, -0x1
    ctx->r14 = ADD32(0, -0X1);
L_82F0DF88:
    // 0x82F0DF88: mfc1        $t6, $f6
    ctx->r14 = (int32_t)ctx->f6.u32l;
    // 0x82F0DF8C: nop

    // 0x82F0DF90: bltz        $t6, L_82F0DF80
    if (SIGNED(ctx->r14) < 0) {
        // 0x82F0DF94: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x82F0DF90u)
            goto L_82F0DF80;
    }
    // 0x82F0DF94: nop

L_82F0DF98:
    // 0x82F0DF98: ctc1        $t9, $FpcCsr
    set_cop1_cs(ctx->r25);
    // 0x82F0DF9C: andi        $t7, $t6, 0xFFF
    ctx->r15 = ctx->r14 & 0XFFF;
    // 0x82F0DFA0: sll         $t8, $t7, 12
    ctx->r24 = S32(ctx->r15 << 12);
    // 0x82F0DFA4: mul.s       $f8, $f14, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f8.fl = MUL_S(ctx->f14.fl, ctx->f0.fl);
    // 0x82F0DFA8: addiu       $t7, $zero, 0x1
    ctx->r15 = ADD32(0, 0X1);
    // 0x82F0DFAC: or          $t9, $t8, $t4
    ctx->r25 = ctx->r24 | ctx->r12;
    // 0x82F0DFB0: cfc1        $t6, $FpcCsr
    ctx->r14 = get_cop1_cs();
    // 0x82F0DFB4: ctc1        $t7, $FpcCsr
    set_cop1_cs(ctx->r15);
    // 0x82F0DFB8: nop

    // 0x82F0DFBC: cvt.w.s     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    ctx->f10.u32l = CVT_W_S(ctx->f8.fl);
    // 0x82F0DFC0: cfc1        $t7, $FpcCsr
    ctx->r15 = get_cop1_cs();
    // 0x82F0DFC4: nop

    // 0x82F0DFC8: andi        $t7, $t7, 0x78
    ctx->r15 = ctx->r15 & 0X78;
    // 0x82F0DFCC: beq         $t7, $zero, L_82F0E018
    if (ctx->r15 == 0) {
        // 0x82F0DFD0: lui         $at, 0x4F00
        ctx->r1 = S32(U32(0X4F00) << 16);
            goto L_82F0E018;
    }
    // 0x82F0DFD0: lui         $at, 0x4F00
    ctx->r1 = S32(U32(0X4F00) << 16);
    // 0x82F0DFD4: mtc1        $at, $f10
    ctx->f10.u32l = ctx->r1;
    // 0x82F0DFD8: addiu       $t7, $zero, 0x1
    ctx->r15 = ADD32(0, 0X1);
    // 0x82F0DFDC: sub.s       $f10, $f8, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f8.fl - ctx->f10.fl;
    // 0x82F0DFE0: ctc1        $t7, $FpcCsr
    set_cop1_cs(ctx->r15);
    // 0x82F0DFE4: nop

    // 0x82F0DFE8: cvt.w.s     $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    ctx->f10.u32l = CVT_W_S(ctx->f10.fl);
    // 0x82F0DFEC: cfc1        $t7, $FpcCsr
    ctx->r15 = get_cop1_cs();
    // 0x82F0DFF0: nop

    // 0x82F0DFF4: andi        $t7, $t7, 0x78
    ctx->r15 = ctx->r15 & 0X78;
    // 0x82F0DFF8: bne         $t7, $zero, L_82F0E010
    if (ctx->r15 != 0) {
        // 0x82F0DFFC: nop
    
            goto L_82F0E010;
    }
    // 0x82F0DFFC: nop

    // 0x82F0E000: mfc1        $t7, $f10
    ctx->r15 = (int32_t)ctx->f10.u32l;
    // 0x82F0E004: lui         $at, 0x8000
    ctx->r1 = S32(U32(0X8000) << 16);
    // 0x82F0E008: b           L_82F0E028
    // 0x82F0E00C: or          $t7, $t7, $at
        ctx->r15 = ctx->r15 | ctx->r1;
            goto L_82F0E028;
    // 0x82F0E00C: or          $t7, $t7, $at
    ctx->r15 = ctx->r15 | ctx->r1;
L_82F0E010:
    // 0x82F0E010: b           L_82F0E028
    // 0x82F0E014: addiu       $t7, $zero, -0x1
        ctx->r15 = ADD32(0, -0X1);
            goto L_82F0E028;
    // 0x82F0E014: addiu       $t7, $zero, -0x1
    ctx->r15 = ADD32(0, -0X1);
L_82F0E018:
    // 0x82F0E018: mfc1        $t7, $f10
    ctx->r15 = (int32_t)ctx->f10.u32l;
    // 0x82F0E01C: nop

    // 0x82F0E020: bltz        $t7, L_82F0E010
    if (SIGNED(ctx->r15) < 0) {
        // 0x82F0E024: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x82F0E020u)
            goto L_82F0E010;
    }
    // 0x82F0E024: nop

L_82F0E028:
    // 0x82F0E028: ctc1        $t6, $FpcCsr
    set_cop1_cs(ctx->r14);
    // 0x82F0E02C: andi        $t8, $t7, 0xFFF
    ctx->r24 = ctx->r15 & 0XFFF;
    // 0x82F0E030: or          $t6, $t9, $t8
    ctx->r14 = ctx->r25 | ctx->r24;
    // 0x82F0E034: add.s       $f4, $f2, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f4.fl = ctx->f2.fl + ctx->f12.fl;
    // 0x82F0E038: addiu       $t9, $zero, 0x1
    ctx->r25 = ADD32(0, 0X1);
    // 0x82F0E03C: sw          $t6, 0x0($a0)
    MEM_W(0X0, ctx->r4) = ctx->r14;
    // 0x82F0E040: mul.s       $f6, $f4, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = MUL_S(ctx->f4.fl, ctx->f0.fl);
    // 0x82F0E044: cfc1        $t7, $FpcCsr
    ctx->r15 = get_cop1_cs();
    // 0x82F0E048: ctc1        $t9, $FpcCsr
    set_cop1_cs(ctx->r25);
    // 0x82F0E04C: nop

    // 0x82F0E050: cvt.w.s     $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.u32l = CVT_W_S(ctx->f6.fl);
    // 0x82F0E054: cfc1        $t9, $FpcCsr
    ctx->r25 = get_cop1_cs();
    // 0x82F0E058: nop

    // 0x82F0E05C: andi        $t9, $t9, 0x78
    ctx->r25 = ctx->r25 & 0X78;
    // 0x82F0E060: beq         $t9, $zero, L_82F0E0AC
    if (ctx->r25 == 0) {
        // 0x82F0E064: lui         $at, 0x4F00
        ctx->r1 = S32(U32(0X4F00) << 16);
            goto L_82F0E0AC;
    }
    // 0x82F0E064: lui         $at, 0x4F00
    ctx->r1 = S32(U32(0X4F00) << 16);
    // 0x82F0E068: mtc1        $at, $f8
    ctx->f8.u32l = ctx->r1;
    // 0x82F0E06C: addiu       $t9, $zero, 0x1
    ctx->r25 = ADD32(0, 0X1);
    // 0x82F0E070: sub.s       $f8, $f6, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f8.fl = ctx->f6.fl - ctx->f8.fl;
    // 0x82F0E074: ctc1        $t9, $FpcCsr
    set_cop1_cs(ctx->r25);
    // 0x82F0E078: nop

    // 0x82F0E07C: cvt.w.s     $f8, $f8
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    ctx->f8.u32l = CVT_W_S(ctx->f8.fl);
    // 0x82F0E080: cfc1        $t9, $FpcCsr
    ctx->r25 = get_cop1_cs();
    // 0x82F0E084: nop

    // 0x82F0E088: andi        $t9, $t9, 0x78
    ctx->r25 = ctx->r25 & 0X78;
    // 0x82F0E08C: bne         $t9, $zero, L_82F0E0A4
    if (ctx->r25 != 0) {
        // 0x82F0E090: nop
    
            goto L_82F0E0A4;
    }
    // 0x82F0E090: nop

    // 0x82F0E094: mfc1        $t9, $f8
    ctx->r25 = (int32_t)ctx->f8.u32l;
    // 0x82F0E098: lui         $at, 0x8000
    ctx->r1 = S32(U32(0X8000) << 16);
    // 0x82F0E09C: b           L_82F0E0BC
    // 0x82F0E0A0: or          $t9, $t9, $at
        ctx->r25 = ctx->r25 | ctx->r1;
            goto L_82F0E0BC;
    // 0x82F0E0A0: or          $t9, $t9, $at
    ctx->r25 = ctx->r25 | ctx->r1;
L_82F0E0A4:
    // 0x82F0E0A4: b           L_82F0E0BC
    // 0x82F0E0A8: addiu       $t9, $zero, -0x1
        ctx->r25 = ADD32(0, -0X1);
            goto L_82F0E0BC;
    // 0x82F0E0A8: addiu       $t9, $zero, -0x1
    ctx->r25 = ADD32(0, -0X1);
L_82F0E0AC:
    // 0x82F0E0AC: mfc1        $t9, $f8
    ctx->r25 = (int32_t)ctx->f8.u32l;
    // 0x82F0E0B0: nop

    // 0x82F0E0B4: bltz        $t9, L_82F0E0A4
    if (SIGNED(ctx->r25) < 0) {
        // 0x82F0E0B8: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x82F0E0B4u)
            goto L_82F0E0A4;
    }
    // 0x82F0E0B8: nop

L_82F0E0BC:
    // 0x82F0E0BC: ctc1        $t7, $FpcCsr
    set_cop1_cs(ctx->r15);
    // 0x82F0E0C0: andi        $t8, $t9, 0xFFF
    ctx->r24 = ctx->r25 & 0XFFF;
    // 0x82F0E0C4: sll         $t6, $t8, 12
    ctx->r14 = S32(ctx->r24 << 12);
    // 0x82F0E0C8: add.s       $f10, $f14, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f10.fl = ctx->f14.fl + ctx->f12.fl;
    // 0x82F0E0CC: addiu       $t8, $zero, 0x1
    ctx->r24 = ADD32(0, 0X1);
    // 0x82F0E0D0: lui         $at, 0x100
    ctx->r1 = S32(U32(0X100) << 16);
    // 0x82F0E0D4: or          $t7, $t6, $at
    ctx->r15 = ctx->r14 | ctx->r1;
    // 0x82F0E0D8: mul.s       $f4, $f10, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f4.fl = MUL_S(ctx->f10.fl, ctx->f0.fl);
    // 0x82F0E0DC: cfc1        $t9, $FpcCsr
    ctx->r25 = get_cop1_cs();
    // 0x82F0E0E0: ctc1        $t8, $FpcCsr
    set_cop1_cs(ctx->r24);
    // 0x82F0E0E4: nop

    // 0x82F0E0E8: cvt.w.s     $f6, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    ctx->f6.u32l = CVT_W_S(ctx->f4.fl);
    // 0x82F0E0EC: cfc1        $t8, $FpcCsr
    ctx->r24 = get_cop1_cs();
    // 0x82F0E0F0: nop

    // 0x82F0E0F4: andi        $t8, $t8, 0x78
    ctx->r24 = ctx->r24 & 0X78;
    // 0x82F0E0F8: beq         $t8, $zero, L_82F0E144
    if (ctx->r24 == 0) {
        // 0x82F0E0FC: lui         $at, 0x4F00
        ctx->r1 = S32(U32(0X4F00) << 16);
            goto L_82F0E144;
    }
    // 0x82F0E0FC: lui         $at, 0x4F00
    ctx->r1 = S32(U32(0X4F00) << 16);
    // 0x82F0E100: mtc1        $at, $f6
    ctx->f6.u32l = ctx->r1;
    // 0x82F0E104: addiu       $t8, $zero, 0x1
    ctx->r24 = ADD32(0, 0X1);
    // 0x82F0E108: sub.s       $f6, $f4, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f4.fl - ctx->f6.fl;
    // 0x82F0E10C: ctc1        $t8, $FpcCsr
    set_cop1_cs(ctx->r24);
    // 0x82F0E110: nop

    // 0x82F0E114: cvt.w.s     $f6, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    ctx->f6.u32l = CVT_W_S(ctx->f6.fl);
    // 0x82F0E118: cfc1        $t8, $FpcCsr
    ctx->r24 = get_cop1_cs();
    // 0x82F0E11C: nop

    // 0x82F0E120: andi        $t8, $t8, 0x78
    ctx->r24 = ctx->r24 & 0X78;
    // 0x82F0E124: bne         $t8, $zero, L_82F0E13C
    if (ctx->r24 != 0) {
        // 0x82F0E128: nop
    
            goto L_82F0E13C;
    }
    // 0x82F0E128: nop

    // 0x82F0E12C: mfc1        $t8, $f6
    ctx->r24 = (int32_t)ctx->f6.u32l;
    // 0x82F0E130: lui         $at, 0x8000
    ctx->r1 = S32(U32(0X8000) << 16);
    // 0x82F0E134: b           L_82F0E154
    // 0x82F0E138: or          $t8, $t8, $at
        ctx->r24 = ctx->r24 | ctx->r1;
            goto L_82F0E154;
    // 0x82F0E138: or          $t8, $t8, $at
    ctx->r24 = ctx->r24 | ctx->r1;
L_82F0E13C:
    // 0x82F0E13C: b           L_82F0E154
    // 0x82F0E140: addiu       $t8, $zero, -0x1
        ctx->r24 = ADD32(0, -0X1);
            goto L_82F0E154;
    // 0x82F0E140: addiu       $t8, $zero, -0x1
    ctx->r24 = ADD32(0, -0X1);
L_82F0E144:
    // 0x82F0E144: mfc1        $t8, $f6
    ctx->r24 = (int32_t)ctx->f6.u32l;
    // 0x82F0E148: nop

    // 0x82F0E14C: bltz        $t8, L_82F0E13C
    if (SIGNED(ctx->r24) < 0) {
        // 0x82F0E150: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x82F0E14Cu)
            goto L_82F0E13C;
    }
    // 0x82F0E150: nop

L_82F0E154:
    // 0x82F0E154: ctc1        $t9, $FpcCsr
    set_cop1_cs(ctx->r25);
    // 0x82F0E158: andi        $t6, $t8, 0xFFF
    ctx->r14 = ctx->r24 & 0XFFF;
    // 0x82F0E15C: or          $t9, $t7, $t6
    ctx->r25 = ctx->r15 | ctx->r14;
    // 0x82F0E160: sw          $t9, 0x4($a0)
    MEM_W(0X4, ctx->r4) = ctx->r25;
    // 0x82F0E164: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82F0E168: lui         $t6, 0x302
    ctx->r14 = S32(U32(0X302) << 16);
    // 0x82F0E16C: addiu       $t6, $t6, 0x6168
    ctx->r14 = ADD32(ctx->r14, 0X6168);
    // 0x82F0E170: addiu       $t8, $v0, 0x8
    ctx->r24 = ADD32(ctx->r2, 0X8);
    // 0x82F0E174: sw          $t8, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r24;
    // 0x82F0E178: lui         $t7, 0xFD90
    ctx->r15 = S32(U32(0XFD90) << 16);
    // 0x82F0E17C: sw          $t7, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r15;
    // 0x82F0E180: sw          $t6, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r14;
    // 0x82F0E184: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82F0E188: lui         $t7, 0x701
    ctx->r15 = S32(U32(0X701) << 16);
    // 0x82F0E18C: ori         $t7, $t7, 0x4450
    ctx->r15 = ctx->r15 | 0X4450;
    // 0x82F0E190: addiu       $t9, $v0, 0x8
    ctx->r25 = ADD32(ctx->r2, 0X8);
    // 0x82F0E194: sw          $t9, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r25;
    // 0x82F0E198: lui         $t8, 0xF590
    ctx->r24 = S32(U32(0XF590) << 16);
    // 0x82F0E19C: sw          $t8, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r24;
    // 0x82F0E1A0: sw          $t7, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r15;
    // 0x82F0E1A4: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82F0E1A8: lui         $t9, 0xE600
    ctx->r25 = S32(U32(0XE600) << 16);
    // 0x82F0E1AC: lui         $t7, 0xF300
    ctx->r15 = S32(U32(0XF300) << 16);
    // 0x82F0E1B0: addiu       $t6, $v0, 0x8
    ctx->r14 = ADD32(ctx->r2, 0X8);
    // 0x82F0E1B4: sw          $t6, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r14;
    // 0x82F0E1B8: sw          $zero, 0x4($v0)
    MEM_W(0X4, ctx->r2) = 0;
    // 0x82F0E1BC: sw          $t9, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r25;
    // 0x82F0E1C0: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82F0E1C4: lui         $t6, 0x70F
    ctx->r14 = S32(U32(0X70F) << 16);
    // 0x82F0E1C8: ori         $t6, $t6, 0xF400
    ctx->r14 = ctx->r14 | 0XF400;
    // 0x82F0E1CC: addiu       $t8, $v0, 0x8
    ctx->r24 = ADD32(ctx->r2, 0X8);
    // 0x82F0E1D0: sw          $t8, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r24;
    // 0x82F0E1D4: sw          $t6, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r14;
    // 0x82F0E1D8: sw          $t7, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r15;
    // 0x82F0E1DC: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82F0E1E0: lui         $t8, 0xE700
    ctx->r24 = S32(U32(0XE700) << 16);
    // 0x82F0E1E4: lui         $t6, 0xF580
    ctx->r14 = S32(U32(0XF580) << 16);
    // 0x82F0E1E8: addiu       $t9, $v0, 0x8
    ctx->r25 = ADD32(ctx->r2, 0X8);
    // 0x82F0E1EC: sw          $t9, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r25;
    // 0x82F0E1F0: sw          $zero, 0x4($v0)
    MEM_W(0X4, ctx->r2) = 0;
    // 0x82F0E1F4: sw          $t8, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r24;
    // 0x82F0E1F8: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82F0E1FC: lui         $t9, 0x1
    ctx->r25 = S32(U32(0X1) << 16);
    // 0x82F0E200: ori         $t9, $t9, 0x4450
    ctx->r25 = ctx->r25 | 0X4450;
    // 0x82F0E204: addiu       $t7, $v0, 0x8
    ctx->r15 = ADD32(ctx->r2, 0X8);
    // 0x82F0E208: sw          $t7, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r15;
    // 0x82F0E20C: ori         $t6, $t6, 0x400
    ctx->r14 = ctx->r14 | 0X400;
    // 0x82F0E210: sw          $t6, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r14;
    // 0x82F0E214: sw          $t9, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r25;
    // 0x82F0E218: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82F0E21C: lui         $t7, 0x7
    ctx->r15 = S32(U32(0X7) << 16);
    // 0x82F0E220: ori         $t7, $t7, 0xC07C
    ctx->r15 = ctx->r15 | 0XC07C;
    // 0x82F0E224: addiu       $t8, $v0, 0x8
    ctx->r24 = ADD32(ctx->r2, 0X8);
    // 0x82F0E228: sw          $t8, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r24;
    // 0x82F0E22C: lui         $at, 0x82F1
    ctx->r1 = S32(U32(RELOC_HI16(175, 0X13FC8)) << 16);
    // 0x82F0E230: sw          $t7, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r15;
    // 0x82F0E234: sw          $t4, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r12;
    // 0x82F0E238: lwc1        $f16, 0x3FC8($at)
    ctx->f16.u32l = MEM_W(ctx->r1, (int16_t)RELOC_LO16(175, 0X13FC8));
    // 0x82F0E23C: addiu       $t8, $zero, 0x1
    ctx->r24 = ADD32(0, 0X1);
    // 0x82F0E240: lw          $t0, 0x0($v1)
    ctx->r8 = MEM_W(ctx->r3, 0X0);
    // 0x82F0E244: mul.s       $f8, $f16, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f8.fl = MUL_S(ctx->f16.fl, ctx->f0.fl);
    // 0x82F0E248: lui         $at, 0x82F1
    ctx->r1 = S32(U32(RELOC_HI16(175, 0X13FCC)) << 16);
    // 0x82F0E24C: lwc1        $f18, 0x3FCC($at)
    ctx->f18.u32l = MEM_W(ctx->r1, (int16_t)RELOC_LO16(175, 0X13FCC));
    // 0x82F0E250: addiu       $t6, $t0, 0x8
    ctx->r14 = ADD32(ctx->r8, 0X8);
    // 0x82F0E254: sw          $t6, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r14;
    // 0x82F0E258: lui         $at, 0x4F00
    ctx->r1 = S32(U32(0X4F00) << 16);
    // 0x82F0E25C: cfc1        $t9, $FpcCsr
    ctx->r25 = get_cop1_cs();
    // 0x82F0E260: ctc1        $t8, $FpcCsr
    set_cop1_cs(ctx->r24);
    // 0x82F0E264: nop

    // 0x82F0E268: cvt.w.s     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    ctx->f10.u32l = CVT_W_S(ctx->f8.fl);
    // 0x82F0E26C: cfc1        $t8, $FpcCsr
    ctx->r24 = get_cop1_cs();
    // 0x82F0E270: nop

    // 0x82F0E274: andi        $t8, $t8, 0x78
    ctx->r24 = ctx->r24 & 0X78;
    // 0x82F0E278: beql        $t8, $zero, L_82F0E2C8
    if (ctx->r24 == 0) {
        // 0x82F0E27C: mfc1        $t8, $f10
        ctx->r24 = (int32_t)ctx->f10.u32l;
            goto L_82F0E2C8;
    }
    goto skip_0;
    // 0x82F0E27C: mfc1        $t8, $f10
    ctx->r24 = (int32_t)ctx->f10.u32l;
    skip_0:
    // 0x82F0E280: mtc1        $at, $f10
    ctx->f10.u32l = ctx->r1;
    // 0x82F0E284: addiu       $t8, $zero, 0x1
    ctx->r24 = ADD32(0, 0X1);
    // 0x82F0E288: sub.s       $f10, $f8, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f8.fl - ctx->f10.fl;
    // 0x82F0E28C: ctc1        $t8, $FpcCsr
    set_cop1_cs(ctx->r24);
    // 0x82F0E290: nop

    // 0x82F0E294: cvt.w.s     $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    ctx->f10.u32l = CVT_W_S(ctx->f10.fl);
    // 0x82F0E298: cfc1        $t8, $FpcCsr
    ctx->r24 = get_cop1_cs();
    // 0x82F0E29C: nop

    // 0x82F0E2A0: andi        $t8, $t8, 0x78
    ctx->r24 = ctx->r24 & 0X78;
    // 0x82F0E2A4: bne         $t8, $zero, L_82F0E2BC
    if (ctx->r24 != 0) {
        // 0x82F0E2A8: nop
    
            goto L_82F0E2BC;
    }
    // 0x82F0E2A8: nop

    // 0x82F0E2AC: mfc1        $t8, $f10
    ctx->r24 = (int32_t)ctx->f10.u32l;
    // 0x82F0E2B0: lui         $at, 0x8000
    ctx->r1 = S32(U32(0X8000) << 16);
    // 0x82F0E2B4: b           L_82F0E2D4
    // 0x82F0E2B8: or          $t8, $t8, $at
        ctx->r24 = ctx->r24 | ctx->r1;
            goto L_82F0E2D4;
    // 0x82F0E2B8: or          $t8, $t8, $at
    ctx->r24 = ctx->r24 | ctx->r1;
L_82F0E2BC:
    // 0x82F0E2BC: b           L_82F0E2D4
    // 0x82F0E2C0: addiu       $t8, $zero, -0x1
        ctx->r24 = ADD32(0, -0X1);
            goto L_82F0E2D4;
    // 0x82F0E2C0: addiu       $t8, $zero, -0x1
    ctx->r24 = ADD32(0, -0X1);
    // 0x82F0E2C4: mfc1        $t8, $f10
    ctx->r24 = (int32_t)ctx->f10.u32l;
L_82F0E2C8:
    // 0x82F0E2C8: nop

    // 0x82F0E2CC: bltz        $t8, L_82F0E2BC
    if (SIGNED(ctx->r24) < 0) {
        // 0x82F0E2D0: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x82F0E2CCu)
            goto L_82F0E2BC;
    }
    // 0x82F0E2D0: nop

L_82F0E2D4:
    // 0x82F0E2D4: ctc1        $t9, $FpcCsr
    set_cop1_cs(ctx->r25);
    // 0x82F0E2D8: andi        $t7, $t8, 0xFFF
    ctx->r15 = ctx->r24 & 0XFFF;
    // 0x82F0E2DC: sll         $t6, $t7, 12
    ctx->r14 = S32(ctx->r15 << 12);
    // 0x82F0E2E0: mul.s       $f4, $f18, $f0
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f4.fl = MUL_S(ctx->f18.fl, ctx->f0.fl);
    // 0x82F0E2E4: addiu       $t7, $zero, 0x1
    ctx->r15 = ADD32(0, 0X1);
    // 0x82F0E2E8: or          $t9, $t6, $t4
    ctx->r25 = ctx->r14 | ctx->r12;
    // 0x82F0E2EC: lui         $at, 0x4F00
    ctx->r1 = S32(U32(0X4F00) << 16);
    // 0x82F0E2F0: cfc1        $t8, $FpcCsr
    ctx->r24 = get_cop1_cs();
    // 0x82F0E2F4: ctc1        $t7, $FpcCsr
    set_cop1_cs(ctx->r15);
    // 0x82F0E2F8: nop

    // 0x82F0E2FC: cvt.w.s     $f6, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    ctx->f6.u32l = CVT_W_S(ctx->f4.fl);
    // 0x82F0E300: cfc1        $t7, $FpcCsr
    ctx->r15 = get_cop1_cs();
    // 0x82F0E304: nop

    // 0x82F0E308: andi        $t7, $t7, 0x78
    ctx->r15 = ctx->r15 & 0X78;
    // 0x82F0E30C: beql        $t7, $zero, L_82F0E35C
    if (ctx->r15 == 0) {
        // 0x82F0E310: mfc1        $t7, $f6
        ctx->r15 = (int32_t)ctx->f6.u32l;
            goto L_82F0E35C;
    }
    goto skip_1;
    // 0x82F0E310: mfc1        $t7, $f6
    ctx->r15 = (int32_t)ctx->f6.u32l;
    skip_1:
    // 0x82F0E314: mtc1        $at, $f6
    ctx->f6.u32l = ctx->r1;
    // 0x82F0E318: addiu       $t7, $zero, 0x1
    ctx->r15 = ADD32(0, 0X1);
    // 0x82F0E31C: sub.s       $f6, $f4, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f6.fl = ctx->f4.fl - ctx->f6.fl;
    // 0x82F0E320: ctc1        $t7, $FpcCsr
    set_cop1_cs(ctx->r15);
    // 0x82F0E324: nop

    // 0x82F0E328: cvt.w.s     $f6, $f6
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 6);
    ctx->f6.u32l = CVT_W_S(ctx->f6.fl);
    // 0x82F0E32C: cfc1        $t7, $FpcCsr
    ctx->r15 = get_cop1_cs();
    // 0x82F0E330: nop

    // 0x82F0E334: andi        $t7, $t7, 0x78
    ctx->r15 = ctx->r15 & 0X78;
    // 0x82F0E338: bne         $t7, $zero, L_82F0E350
    if (ctx->r15 != 0) {
        // 0x82F0E33C: nop
    
            goto L_82F0E350;
    }
    // 0x82F0E33C: nop

    // 0x82F0E340: mfc1        $t7, $f6
    ctx->r15 = (int32_t)ctx->f6.u32l;
    // 0x82F0E344: lui         $at, 0x8000
    ctx->r1 = S32(U32(0X8000) << 16);
    // 0x82F0E348: b           L_82F0E368
    // 0x82F0E34C: or          $t7, $t7, $at
        ctx->r15 = ctx->r15 | ctx->r1;
            goto L_82F0E368;
    // 0x82F0E34C: or          $t7, $t7, $at
    ctx->r15 = ctx->r15 | ctx->r1;
L_82F0E350:
    // 0x82F0E350: b           L_82F0E368
    // 0x82F0E354: addiu       $t7, $zero, -0x1
        ctx->r15 = ADD32(0, -0X1);
            goto L_82F0E368;
    // 0x82F0E354: addiu       $t7, $zero, -0x1
    ctx->r15 = ADD32(0, -0X1);
    // 0x82F0E358: mfc1        $t7, $f6
    ctx->r15 = (int32_t)ctx->f6.u32l;
L_82F0E35C:
    // 0x82F0E35C: nop

    // 0x82F0E360: bltz        $t7, L_82F0E350
    if (SIGNED(ctx->r15) < 0) {
        // 0x82F0E364: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x82F0E360u)
            goto L_82F0E350;
    }
    // 0x82F0E364: nop

L_82F0E368:
    // 0x82F0E368: ctc1        $t8, $FpcCsr
    set_cop1_cs(ctx->r24);
    // 0x82F0E36C: andi        $t6, $t7, 0xFFF
    ctx->r14 = ctx->r15 & 0XFFF;
    // 0x82F0E370: or          $t8, $t9, $t6
    ctx->r24 = ctx->r25 | ctx->r14;
    // 0x82F0E374: add.s       $f8, $f16, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f8.fl = ctx->f16.fl + ctx->f12.fl;
    // 0x82F0E378: addiu       $t9, $zero, 0x1
    ctx->r25 = ADD32(0, 0X1);
    // 0x82F0E37C: sw          $t8, 0x0($t0)
    MEM_W(0X0, ctx->r8) = ctx->r24;
    // 0x82F0E380: lui         $at, 0x4F00
    ctx->r1 = S32(U32(0X4F00) << 16);
    // 0x82F0E384: mul.s       $f10, $f8, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = MUL_S(ctx->f8.fl, ctx->f0.fl);
    // 0x82F0E388: cfc1        $t7, $FpcCsr
    ctx->r15 = get_cop1_cs();
    // 0x82F0E38C: ctc1        $t9, $FpcCsr
    set_cop1_cs(ctx->r25);
    // 0x82F0E390: nop

    // 0x82F0E394: cvt.w.s     $f4, $f10
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    ctx->f4.u32l = CVT_W_S(ctx->f10.fl);
    // 0x82F0E398: cfc1        $t9, $FpcCsr
    ctx->r25 = get_cop1_cs();
    // 0x82F0E39C: nop

    // 0x82F0E3A0: andi        $t9, $t9, 0x78
    ctx->r25 = ctx->r25 & 0X78;
    // 0x82F0E3A4: beql        $t9, $zero, L_82F0E3F4
    if (ctx->r25 == 0) {
        // 0x82F0E3A8: mfc1        $t9, $f4
        ctx->r25 = (int32_t)ctx->f4.u32l;
            goto L_82F0E3F4;
    }
    goto skip_2;
    // 0x82F0E3A8: mfc1        $t9, $f4
    ctx->r25 = (int32_t)ctx->f4.u32l;
    skip_2:
    // 0x82F0E3AC: mtc1        $at, $f4
    ctx->f4.u32l = ctx->r1;
    // 0x82F0E3B0: addiu       $t9, $zero, 0x1
    ctx->r25 = ADD32(0, 0X1);
    // 0x82F0E3B4: sub.s       $f4, $f10, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f4.fl = ctx->f10.fl - ctx->f4.fl;
    // 0x82F0E3B8: ctc1        $t9, $FpcCsr
    set_cop1_cs(ctx->r25);
    // 0x82F0E3BC: nop

    // 0x82F0E3C0: cvt.w.s     $f4, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    ctx->f4.u32l = CVT_W_S(ctx->f4.fl);
    // 0x82F0E3C4: cfc1        $t9, $FpcCsr
    ctx->r25 = get_cop1_cs();
    // 0x82F0E3C8: nop

    // 0x82F0E3CC: andi        $t9, $t9, 0x78
    ctx->r25 = ctx->r25 & 0X78;
    // 0x82F0E3D0: bne         $t9, $zero, L_82F0E3E8
    if (ctx->r25 != 0) {
        // 0x82F0E3D4: nop
    
            goto L_82F0E3E8;
    }
    // 0x82F0E3D4: nop

    // 0x82F0E3D8: mfc1        $t9, $f4
    ctx->r25 = (int32_t)ctx->f4.u32l;
    // 0x82F0E3DC: lui         $at, 0x8000
    ctx->r1 = S32(U32(0X8000) << 16);
    // 0x82F0E3E0: b           L_82F0E400
    // 0x82F0E3E4: or          $t9, $t9, $at
        ctx->r25 = ctx->r25 | ctx->r1;
            goto L_82F0E400;
    // 0x82F0E3E4: or          $t9, $t9, $at
    ctx->r25 = ctx->r25 | ctx->r1;
L_82F0E3E8:
    // 0x82F0E3E8: b           L_82F0E400
    // 0x82F0E3EC: addiu       $t9, $zero, -0x1
        ctx->r25 = ADD32(0, -0X1);
            goto L_82F0E400;
    // 0x82F0E3EC: addiu       $t9, $zero, -0x1
    ctx->r25 = ADD32(0, -0X1);
    // 0x82F0E3F0: mfc1        $t9, $f4
    ctx->r25 = (int32_t)ctx->f4.u32l;
L_82F0E3F4:
    // 0x82F0E3F4: nop

    // 0x82F0E3F8: bltz        $t9, L_82F0E3E8
    if (SIGNED(ctx->r25) < 0) {
        // 0x82F0E3FC: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x82F0E3F8u)
            goto L_82F0E3E8;
    }
    // 0x82F0E3FC: nop

L_82F0E400:
    // 0x82F0E400: ctc1        $t7, $FpcCsr
    set_cop1_cs(ctx->r15);
    // 0x82F0E404: andi        $t6, $t9, 0xFFF
    ctx->r14 = ctx->r25 & 0XFFF;
    // 0x82F0E408: addiu       $t9, $zero, 0x1
    ctx->r25 = ADD32(0, 0X1);
    // 0x82F0E40C: add.s       $f6, $f18, $f12
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f6.fl = ctx->f18.fl + ctx->f12.fl;
    // 0x82F0E410: sll         $t8, $t6, 12
    ctx->r24 = S32(ctx->r14 << 12);
    // 0x82F0E414: lui         $at, 0x4F00
    ctx->r1 = S32(U32(0X4F00) << 16);
    // 0x82F0E418: mul.s       $f8, $f6, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f8.fl = MUL_S(ctx->f6.fl, ctx->f0.fl);
    // 0x82F0E41C: cfc1        $t7, $FpcCsr
    ctx->r15 = get_cop1_cs();
    // 0x82F0E420: ctc1        $t9, $FpcCsr
    set_cop1_cs(ctx->r25);
    // 0x82F0E424: nop

    // 0x82F0E428: cvt.w.s     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    ctx->f10.u32l = CVT_W_S(ctx->f8.fl);
    // 0x82F0E42C: cfc1        $t9, $FpcCsr
    ctx->r25 = get_cop1_cs();
    // 0x82F0E430: nop

    // 0x82F0E434: andi        $t9, $t9, 0x78
    ctx->r25 = ctx->r25 & 0X78;
    // 0x82F0E438: beql        $t9, $zero, L_82F0E488
    if (ctx->r25 == 0) {
        // 0x82F0E43C: mfc1        $t9, $f10
        ctx->r25 = (int32_t)ctx->f10.u32l;
            goto L_82F0E488;
    }
    goto skip_3;
    // 0x82F0E43C: mfc1        $t9, $f10
    ctx->r25 = (int32_t)ctx->f10.u32l;
    skip_3:
    // 0x82F0E440: mtc1        $at, $f10
    ctx->f10.u32l = ctx->r1;
    // 0x82F0E444: addiu       $t9, $zero, 0x1
    ctx->r25 = ADD32(0, 0X1);
    // 0x82F0E448: sub.s       $f10, $f8, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f10.fl = ctx->f8.fl - ctx->f10.fl;
    // 0x82F0E44C: ctc1        $t9, $FpcCsr
    set_cop1_cs(ctx->r25);
    // 0x82F0E450: nop

    // 0x82F0E454: cvt.w.s     $f10, $f10
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    ctx->f10.u32l = CVT_W_S(ctx->f10.fl);
    // 0x82F0E458: cfc1        $t9, $FpcCsr
    ctx->r25 = get_cop1_cs();
    // 0x82F0E45C: nop

    // 0x82F0E460: andi        $t9, $t9, 0x78
    ctx->r25 = ctx->r25 & 0X78;
    // 0x82F0E464: bne         $t9, $zero, L_82F0E47C
    if (ctx->r25 != 0) {
        // 0x82F0E468: nop
    
            goto L_82F0E47C;
    }
    // 0x82F0E468: nop

    // 0x82F0E46C: mfc1        $t9, $f10
    ctx->r25 = (int32_t)ctx->f10.u32l;
    // 0x82F0E470: lui         $at, 0x8000
    ctx->r1 = S32(U32(0X8000) << 16);
    // 0x82F0E474: b           L_82F0E494
    // 0x82F0E478: or          $t9, $t9, $at
        ctx->r25 = ctx->r25 | ctx->r1;
            goto L_82F0E494;
    // 0x82F0E478: or          $t9, $t9, $at
    ctx->r25 = ctx->r25 | ctx->r1;
L_82F0E47C:
    // 0x82F0E47C: b           L_82F0E494
    // 0x82F0E480: addiu       $t9, $zero, -0x1
        ctx->r25 = ADD32(0, -0X1);
            goto L_82F0E494;
    // 0x82F0E480: addiu       $t9, $zero, -0x1
    ctx->r25 = ADD32(0, -0X1);
    // 0x82F0E484: mfc1        $t9, $f10
    ctx->r25 = (int32_t)ctx->f10.u32l;
L_82F0E488:
    // 0x82F0E488: nop

    // 0x82F0E48C: bltz        $t9, L_82F0E47C
    if (SIGNED(ctx->r25) < 0) {
        // 0x82F0E490: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x82F0E48Cu)
            goto L_82F0E47C;
    }
    // 0x82F0E490: nop

L_82F0E494:
    // 0x82F0E494: ctc1        $t7, $FpcCsr
    set_cop1_cs(ctx->r15);
    // 0x82F0E498: andi        $t6, $t9, 0xFFF
    ctx->r14 = ctx->r25 & 0XFFF;
    // 0x82F0E49C: or          $t7, $t8, $t6
    ctx->r15 = ctx->r24 | ctx->r14;
    // 0x82F0E4A0: sw          $t7, 0x4($t0)
    MEM_W(0X4, ctx->r8) = ctx->r15;
    // 0x82F0E4A4: lui         $at, 0x82F1
    ctx->r1 = S32(U32(RELOC_HI16(175, 0X13FC0)) << 16);
    // 0x82F0E4A8: swc1        $f2, 0x3FC0($at)
    MEM_W((int16_t)RELOC_LO16(175, 0X13FC0), ctx->r1) = ctx->f2.u32l;
    // 0x82F0E4AC: lui         $at, 0x82F1
    ctx->r1 = S32(U32(RELOC_HI16(175, 0X13FC4)) << 16);
    // 0x82F0E4B0: lui         $t6, 0x10
    ctx->r14 = S32(U32(0X10) << 16);
    // 0x82F0E4B4: addiu       $t8, $zero, 0xAB
    ctx->r24 = ADD32(0, 0XAB);
    // 0x82F0E4B8: addiu       $t9, $zero, 0xAB
    ctx->r25 = ADD32(0, 0XAB);
    // 0x82F0E4BC: sw          $t9, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r25;
    // 0x82F0E4C0: sw          $t8, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r24;
    // 0x82F0E4C4: sw          $t6, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r14;
    // 0x82F0E4C8: swc1        $f14, 0x3FC4($at)
    MEM_W((int16_t)RELOC_LO16(175, 0X13FC4), ctx->r1) = ctx->f14.u32l;
    // 0x82F0E4CC: sw          $zero, 0x14($sp)
    MEM_W(0X14, ctx->r29) = 0;
    // 0x82F0E4D0: sw          $zero, 0x10($sp)
    MEM_W(0X10, ctx->r29) = 0;
    // 0x82F0E4D4: lh          $a1, 0x76($sp)
    ctx->r5 = MEM_H(ctx->r29, 0X76);
    // 0x82F0E4D8: jal         0x82F0C410
    ctx->r31 = 0x82F0E4E0u;
    // 0x82F0E4DC: lh          $a0, 0x72($sp)
    ctx->r4 = MEM_H(ctx->r29, 0X72);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_82F0C410(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x82F0E4E0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_82F0E4E0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x82F0E4E0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_82F0E4E0;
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
    // 0x82F0E4DC: lh          $a0, 0x72($sp)
    ctx->r4 = MEM_H(ctx->r29, 0X72);
    after_0:
L_82F0E4E0:
    // 0x82F0E4E0: lui         $at, 0x3E80
    ctx->r1 = S32(U32(0X3E80) << 16);
    // 0x82F0E4E4: mtc1        $at, $f0
    ctx->f0.u32l = ctx->r1;
    // 0x82F0E4E8: lui         $at, 0x82F1
    ctx->r1 = S32(U32(RELOC_HI16(175, 0X13FC0)) << 16);
    // 0x82F0E4EC: lwc1        $f2, 0x3FC0($at)
    ctx->f2.u32l = MEM_W(ctx->r1, (int16_t)RELOC_LO16(175, 0X13FC0));
    // 0x82F0E4F0: mtc1        $zero, $f4
    ctx->f4.u32l = 0;
    // 0x82F0E4F4: lui         $at, 0x82F1
    ctx->r1 = S32(U32(RELOC_HI16(175, 0X13FC4)) << 16);
    // 0x82F0E4F8: sub.s       $f2, $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = ctx->f2.fl - ctx->f0.fl;
    // 0x82F0E4FC: lwc1        $f14, 0x3FC4($at)
    ctx->f14.u32l = MEM_W(ctx->r1, (int16_t)RELOC_LO16(175, 0X13FC4));
    // 0x82F0E500: lui         $at, 0x82F1
    ctx->r1 = S32(U32(RELOC_HI16(175, 0X13FC8)) << 16);
    // 0x82F0E504: lwc1        $f16, 0x3FC8($at)
    ctx->f16.u32l = MEM_W(ctx->r1, (int16_t)RELOC_LO16(175, 0X13FC8));
    // 0x82F0E508: c.lt.s      $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f2.fl < ctx->f4.fl;
    // 0x82F0E50C: lui         $at, 0x82F1
    ctx->r1 = S32(U32(RELOC_HI16(175, 0X13FCC)) << 16);
    // 0x82F0E510: lwc1        $f18, 0x3FCC($at)
    ctx->f18.u32l = MEM_W(ctx->r1, (int16_t)RELOC_LO16(175, 0X13FCC));
    // 0x82F0E514: lui         $at, 0x82F1
    ctx->r1 = S32(U32(RELOC_HI16(175, 0X13FC0)) << 16);
    // 0x82F0E518: bc1f        L_82F0E534
    if (!c1cs) {
        // 0x82F0E51C: swc1        $f2, 0x3FC0($at)
        MEM_W((int16_t)RELOC_LO16(175, 0X13FC0), ctx->r1) = ctx->f2.u32l;
            goto L_82F0E534;
    }
    // 0x82F0E51C: swc1        $f2, 0x3FC0($at)
    MEM_W((int16_t)RELOC_LO16(175, 0X13FC0), ctx->r1) = ctx->f2.u32l;
    // 0x82F0E520: lui         $at, 0x4200
    ctx->r1 = S32(U32(0X4200) << 16);
    // 0x82F0E524: mtc1        $at, $f12
    ctx->f12.u32l = ctx->r1;
    // 0x82F0E528: lui         $at, 0x82F1
    ctx->r1 = S32(U32(RELOC_HI16(175, 0X13FC0)) << 16);
    // 0x82F0E52C: add.s       $f2, $f2, $f12
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f2.fl = ctx->f2.fl + ctx->f12.fl;
    // 0x82F0E530: swc1        $f2, 0x3FC0($at)
    MEM_W((int16_t)RELOC_LO16(175, 0X13FC0), ctx->r1) = ctx->f2.u32l;
L_82F0E534:
    // 0x82F0E534: sub.s       $f14, $f14, $f0
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f14.fl = ctx->f14.fl - ctx->f0.fl;
    // 0x82F0E538: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x82F0E53C: lui         $at, 0x4200
    ctx->r1 = S32(U32(0X4200) << 16);
    // 0x82F0E540: mtc1        $at, $f12
    ctx->f12.u32l = ctx->r1;
    // 0x82F0E544: c.lt.s      $f14, $f6
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 6);
    c1cs = ctx->f14.fl < ctx->f6.fl;
    // 0x82F0E548: lui         $at, 0x82F1
    ctx->r1 = S32(U32(RELOC_HI16(175, 0X13FC4)) << 16);
    // 0x82F0E54C: swc1        $f14, 0x3FC4($at)
    MEM_W((int16_t)RELOC_LO16(175, 0X13FC4), ctx->r1) = ctx->f14.u32l;
    // 0x82F0E550: add.s       $f16, $f16, $f0
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f16.fl = ctx->f16.fl + ctx->f0.fl;
    // 0x82F0E554: bc1fl       L_82F0E56C
    if (!c1cs) {
        // 0x82F0E558: c.le.s      $f12, $f16
        CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f12.fl <= ctx->f16.fl;
            goto L_82F0E56C;
    }
    goto skip_4;
    // 0x82F0E558: c.le.s      $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f12.fl <= ctx->f16.fl;
    skip_4:
    // 0x82F0E55C: add.s       $f14, $f14, $f12
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f14.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f14.fl = ctx->f14.fl + ctx->f12.fl;
    // 0x82F0E560: lui         $at, 0x82F1
    ctx->r1 = S32(U32(RELOC_HI16(175, 0X13FC4)) << 16);
    // 0x82F0E564: swc1        $f14, 0x3FC4($at)
    MEM_W((int16_t)RELOC_LO16(175, 0X13FC4), ctx->r1) = ctx->f14.u32l;
    // 0x82F0E568: c.le.s      $f12, $f16
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    c1cs = ctx->f12.fl <= ctx->f16.fl;
L_82F0E56C:
    // 0x82F0E56C: lui         $at, 0x82F1
    ctx->r1 = S32(U32(RELOC_HI16(175, 0X13FC8)) << 16);
    // 0x82F0E570: swc1        $f16, 0x3FC8($at)
    MEM_W((int16_t)RELOC_LO16(175, 0X13FC8), ctx->r1) = ctx->f16.u32l;
    // 0x82F0E574: bc1fl       L_82F0E58C
    if (!c1cs) {
        // 0x82F0E578: lui         $at, 0x3F00
        ctx->r1 = S32(U32(0X3F00) << 16);
            goto L_82F0E58C;
    }
    goto skip_5;
    // 0x82F0E578: lui         $at, 0x3F00
    ctx->r1 = S32(U32(0X3F00) << 16);
    skip_5:
    // 0x82F0E57C: sub.s       $f16, $f16, $f12
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f16.fl = ctx->f16.fl - ctx->f12.fl;
    // 0x82F0E580: lui         $at, 0x82F1
    ctx->r1 = S32(U32(RELOC_HI16(175, 0X13FC8)) << 16);
    // 0x82F0E584: swc1        $f16, 0x3FC8($at)
    MEM_W((int16_t)RELOC_LO16(175, 0X13FC8), ctx->r1) = ctx->f16.u32l;
    // 0x82F0E588: lui         $at, 0x3F00
    ctx->r1 = S32(U32(0X3F00) << 16);
L_82F0E58C:
    // 0x82F0E58C: mtc1        $at, $f8
    ctx->f8.u32l = ctx->r1;
    // 0x82F0E590: mtc1        $zero, $f10
    ctx->f10.u32l = 0;
    // 0x82F0E594: lui         $at, 0x82F1
    ctx->r1 = S32(U32(RELOC_HI16(175, 0X13FCC)) << 16);
    // 0x82F0E598: sub.s       $f18, $f18, $f8
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f18.fl = ctx->f18.fl - ctx->f8.fl;
    // 0x82F0E59C: c.lt.s      $f18, $f10
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    c1cs = ctx->f18.fl < ctx->f10.fl;
    // 0x82F0E5A0: swc1        $f18, 0x3FCC($at)
    MEM_W((int16_t)RELOC_LO16(175, 0X13FCC), ctx->r1) = ctx->f18.u32l;
    // 0x82F0E5A4: bc1fl       L_82F0E5BC
    if (!c1cs) {
        // 0x82F0E5A8: lw          $ra, 0x2C($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X2C);
            goto L_82F0E5BC;
    }
    goto skip_6;
    // 0x82F0E5A8: lw          $ra, 0x2C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X2C);
    skip_6:
    // 0x82F0E5AC: add.s       $f18, $f18, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f12.fl); 
    ctx->f18.fl = ctx->f18.fl + ctx->f12.fl;
    // 0x82F0E5B0: lui         $at, 0x82F1
    ctx->r1 = S32(U32(RELOC_HI16(175, 0X13FCC)) << 16);
    // 0x82F0E5B4: swc1        $f18, 0x3FCC($at)
    MEM_W((int16_t)RELOC_LO16(175, 0X13FCC), ctx->r1) = ctx->f18.u32l;
    // 0x82F0E5B8: lw          $ra, 0x2C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X2C);
L_82F0E5BC:
    // 0x82F0E5BC: addiu       $sp, $sp, 0x70
    ctx->r29 = ADD32(ctx->r29, 0X70);
    // 0x82F0E5C0: jr          $ra
    {
    gpr jr_target_82F0E5C0 = ctx->r31;
    // 0x82F0E5C4: nop

    uint32_t jr_target_vram_82F0E5C0 = U32(jr_target_82F0E5C0);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[175];
    uint32_t jr_section_offset = jr_target_vram_82F0E5C0 - jr_section_base;
    if (jr_section_base != 0x82F00000u && jr_section_offset < 0x00014420u) {
    jr_target_vram_82F0E5C0 = 0x82F00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_82F0E5C0) {
    case 0x82F0DF80u: goto L_82F0DF80;
    case 0x82F0DF88u: goto L_82F0DF88;
    case 0x82F0DF98u: goto L_82F0DF98;
    case 0x82F0E010u: goto L_82F0E010;
    case 0x82F0E018u: goto L_82F0E018;
    case 0x82F0E028u: goto L_82F0E028;
    case 0x82F0E0A4u: goto L_82F0E0A4;
    case 0x82F0E0ACu: goto L_82F0E0AC;
    case 0x82F0E0BCu: goto L_82F0E0BC;
    case 0x82F0E13Cu: goto L_82F0E13C;
    case 0x82F0E144u: goto L_82F0E144;
    case 0x82F0E154u: goto L_82F0E154;
    case 0x82F0E2BCu: goto L_82F0E2BC;
    case 0x82F0E2C8u: goto L_82F0E2C8;
    case 0x82F0E2D4u: goto L_82F0E2D4;
    case 0x82F0E350u: goto L_82F0E350;
    case 0x82F0E35Cu: goto L_82F0E35C;
    case 0x82F0E368u: goto L_82F0E368;
    case 0x82F0E3E8u: goto L_82F0E3E8;
    case 0x82F0E3F4u: goto L_82F0E3F4;
    case 0x82F0E400u: goto L_82F0E400;
    case 0x82F0E47Cu: goto L_82F0E47C;
    case 0x82F0E488u: goto L_82F0E488;
    case 0x82F0E494u: goto L_82F0E494;
    case 0x82F0E4E0u: goto L_82F0E4E0;
    case 0x82F0E534u: goto L_82F0E534;
    case 0x82F0E56Cu: goto L_82F0E56C;
    case 0x82F0E58Cu: goto L_82F0E58C;
    case 0x82F0E5BCu: goto L_82F0E5BC;
    default: break;
    }
    if (jr_target_vram_82F0E5C0 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_82F0E5C0);
        return;
    }
    return;
    }
    // 0x82F0E5C4: nop

;}
