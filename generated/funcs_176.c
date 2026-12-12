#include "recomp.h"
#include "funcs.h"

RECOMP_FUNC void static_5_8005E80C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005E80C;
L_8005E790:
    // 0x8005E790: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x8005E794: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x8005E798: sw          $a0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r4;
    // 0x8005E79C: sw          $a1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r5;
    // 0x8005E7A0: jal         0x80062A90
    ctx->r31 = 0x8005E7A8u;
    // 0x8005E7A4: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E7A8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E7A8;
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
    // 0x8005E7A4: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_8005E7A8:
    // 0x8005E7A8: lw          $t6, 0x28($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X28);
    // 0x8005E7AC: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x8005E7B0: bne         $t6, $zero, L_8005E7C4
    if (ctx->r14 != 0) {
        // 0x8005E7B4: nop
    
            goto L_8005E7C4;
    }
    // 0x8005E7B4: nop

    // 0x8005E7B8: lui         $t7, 0x8008
    ctx->r15 = S32(U32(0X8008) << 16);
    // 0x8005E7BC: lw          $t7, -0x69D0($t7)
    ctx->r15 = MEM_W(ctx->r15, -0X69D0);
    // 0x8005E7C0: sw          $t7, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r15;
L_8005E7C4:
    // 0x8005E7C4: lw          $t8, 0x28($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X28);
    // 0x8005E7C8: lw          $t0, 0x2C($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X2C);
    // 0x8005E7CC: lw          $t9, 0x4($t8)
    ctx->r25 = MEM_W(ctx->r24, 0X4);
    // 0x8005E7D0: beq         $t9, $t0, L_8005E854
    if (ctx->r25 == ctx->r8) {
        // 0x8005E7D4: nop
    
            goto L_8005E854;
    }
    // 0x8005E7D4: nop

    // 0x8005E7D8: sw          $t0, 0x4($t8)
    MEM_W(0X4, ctx->r24) = ctx->r8;
    // 0x8005E7DC: lui         $t2, 0x8008
    ctx->r10 = S32(U32(0X8008) << 16);
    // 0x8005E7E0: lw          $t2, -0x69D0($t2)
    ctx->r10 = MEM_W(ctx->r10, -0X69D0);
    // 0x8005E7E4: lw          $t1, 0x28($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X28);
    // 0x8005E7E8: beq         $t1, $t2, L_8005E81C
    if (ctx->r9 == ctx->r10) {
        // 0x8005E7EC: nop
    
            goto L_8005E81C;
    }
    // 0x8005E7EC: nop

    // 0x8005E7F0: lhu         $t3, 0x10($t1)
    ctx->r11 = MEM_HU(ctx->r9, 0X10);
    // 0x8005E7F4: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8005E7F8: beq         $t3, $at, L_8005E81C
    if (ctx->r11 == ctx->r1) {
        // 0x8005E7FC: nop
    
            goto L_8005E81C;
    }
    // 0x8005E7FC: nop

    // 0x8005E800: lw          $a0, 0x8($t1)
    ctx->r4 = MEM_W(ctx->r9, 0X8);
    // 0x8005E804: jal         0x80056CB0
    ctx->r31 = 0x8005E80Cu;
    // 0x8005E808: or          $a1, $t1, $zero
    ctx->r5 = ctx->r9 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056CB0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E80Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E80C;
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
    // 0x8005E808: or          $a1, $t1, $zero
    ctx->r5 = ctx->r9 | 0;
    after_1:
L_8005E80C:
    // 0x8005E80C: lw          $t4, 0x28($sp)
    ctx->r12 = MEM_W(ctx->r29, 0X28);
    // 0x8005E810: lw          $a0, 0x8($t4)
    ctx->r4 = MEM_W(ctx->r12, 0X8);
    // 0x8005E814: jal         0x80057DEC
    ctx->r31 = 0x8005E81Cu;
    // 0x8005E818: or          $a1, $t4, $zero
    ctx->r5 = ctx->r12 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80057DEC)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E81Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E81C;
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
    // 0x8005E818: or          $a1, $t4, $zero
    ctx->r5 = ctx->r12 | 0;
    after_2:
L_8005E81C:
    // 0x8005E81C: lui         $t5, 0x8008
    ctx->r13 = S32(U32(0X8008) << 16);
    // 0x8005E820: lui         $t7, 0x8008
    ctx->r15 = S32(U32(0X8008) << 16);
    // 0x8005E824: lw          $t7, -0x69D8($t7)
    ctx->r15 = MEM_W(ctx->r15, -0X69D8);
    // 0x8005E828: lw          $t5, -0x69D0($t5)
    ctx->r13 = MEM_W(ctx->r13, -0X69D0);
    // 0x8005E82C: lw          $t9, 0x4($t7)
    ctx->r25 = MEM_W(ctx->r15, 0X4);
    // 0x8005E830: lw          $t6, 0x4($t5)
    ctx->r14 = MEM_W(ctx->r13, 0X4);
    // 0x8005E834: slt         $at, $t6, $t9
    ctx->r1 = SIGNED(ctx->r14) < SIGNED(ctx->r25) ? 1 : 0;
    // 0x8005E838: beq         $at, $zero, L_8005E854
    if (ctx->r1 == 0) {
        // 0x8005E83C: nop
    
            goto L_8005E854;
    }
    // 0x8005E83C: nop

    // 0x8005E840: addiu       $t0, $zero, 0x2
    ctx->r8 = ADD32(0, 0X2);
    // 0x8005E844: lui         $a0, 0x8008
    ctx->r4 = S32(U32(0X8008) << 16);
    // 0x8005E848: sh          $t0, 0x10($t5)
    MEM_H(0X10, ctx->r13) = ctx->r8;
    // 0x8005E84C: jal         0x80057CEC
    ctx->r31 = 0x8005E854u;
    // 0x8005E850: addiu       $a0, $a0, -0x69D8
    ctx->r4 = ADD32(ctx->r4, -0X69D8);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80057CEC)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E854u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E854;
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
    // 0x8005E850: addiu       $a0, $a0, -0x69D8
    ctx->r4 = ADD32(ctx->r4, -0X69D8);
    after_3:
L_8005E854:
    // 0x8005E854: jal         0x80062B00
    ctx->r31 = 0x8005E85Cu;
    // 0x8005E858: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E85Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E85C;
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
    // 0x8005E858: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
L_8005E85C:
    // 0x8005E85C: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x8005E860: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x8005E864: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x8005E868: jr          $ra
    {
    gpr jr_target_8005E868 = ctx->r31;
    // 0x8005E86C: nop

    uint32_t jr_target_vram_8005E868 = U32(jr_target_8005E868);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005E868 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005E868 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005E868) {
    case 0x8005E7A8u: goto L_8005E7A8;
    case 0x8005E7C4u: goto L_8005E7C4;
    case 0x8005E80Cu: goto L_8005E80C;
    case 0x8005E81Cu: goto L_8005E81C;
    case 0x8005E854u: goto L_8005E854;
    case 0x8005E85Cu: goto L_8005E85C;
    default: break;
    }
    if (jr_target_vram_8005E868 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005E868);
        return;
    }
    return;
    }
    // 0x8005E86C: nop

;}
RECOMP_FUNC void static_5_8005E81C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005E81C;
L_8005E790:
    // 0x8005E790: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x8005E794: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x8005E798: sw          $a0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r4;
    // 0x8005E79C: sw          $a1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r5;
    // 0x8005E7A0: jal         0x80062A90
    ctx->r31 = 0x8005E7A8u;
    // 0x8005E7A4: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E7A8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E7A8;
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
    // 0x8005E7A4: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_8005E7A8:
    // 0x8005E7A8: lw          $t6, 0x28($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X28);
    // 0x8005E7AC: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x8005E7B0: bne         $t6, $zero, L_8005E7C4
    if (ctx->r14 != 0) {
        // 0x8005E7B4: nop
    
            goto L_8005E7C4;
    }
    // 0x8005E7B4: nop

    // 0x8005E7B8: lui         $t7, 0x8008
    ctx->r15 = S32(U32(0X8008) << 16);
    // 0x8005E7BC: lw          $t7, -0x69D0($t7)
    ctx->r15 = MEM_W(ctx->r15, -0X69D0);
    // 0x8005E7C0: sw          $t7, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r15;
L_8005E7C4:
    // 0x8005E7C4: lw          $t8, 0x28($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X28);
    // 0x8005E7C8: lw          $t0, 0x2C($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X2C);
    // 0x8005E7CC: lw          $t9, 0x4($t8)
    ctx->r25 = MEM_W(ctx->r24, 0X4);
    // 0x8005E7D0: beq         $t9, $t0, L_8005E854
    if (ctx->r25 == ctx->r8) {
        // 0x8005E7D4: nop
    
            goto L_8005E854;
    }
    // 0x8005E7D4: nop

    // 0x8005E7D8: sw          $t0, 0x4($t8)
    MEM_W(0X4, ctx->r24) = ctx->r8;
    // 0x8005E7DC: lui         $t2, 0x8008
    ctx->r10 = S32(U32(0X8008) << 16);
    // 0x8005E7E0: lw          $t2, -0x69D0($t2)
    ctx->r10 = MEM_W(ctx->r10, -0X69D0);
    // 0x8005E7E4: lw          $t1, 0x28($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X28);
    // 0x8005E7E8: beq         $t1, $t2, L_8005E81C
    if (ctx->r9 == ctx->r10) {
        // 0x8005E7EC: nop
    
            goto L_8005E81C;
    }
    // 0x8005E7EC: nop

    // 0x8005E7F0: lhu         $t3, 0x10($t1)
    ctx->r11 = MEM_HU(ctx->r9, 0X10);
    // 0x8005E7F4: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8005E7F8: beq         $t3, $at, L_8005E81C
    if (ctx->r11 == ctx->r1) {
        // 0x8005E7FC: nop
    
            goto L_8005E81C;
    }
    // 0x8005E7FC: nop

    // 0x8005E800: lw          $a0, 0x8($t1)
    ctx->r4 = MEM_W(ctx->r9, 0X8);
    // 0x8005E804: jal         0x80056CB0
    ctx->r31 = 0x8005E80Cu;
    // 0x8005E808: or          $a1, $t1, $zero
    ctx->r5 = ctx->r9 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056CB0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E80Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E80C;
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
    // 0x8005E808: or          $a1, $t1, $zero
    ctx->r5 = ctx->r9 | 0;
    after_1:
L_8005E80C:
    // 0x8005E80C: lw          $t4, 0x28($sp)
    ctx->r12 = MEM_W(ctx->r29, 0X28);
    // 0x8005E810: lw          $a0, 0x8($t4)
    ctx->r4 = MEM_W(ctx->r12, 0X8);
    // 0x8005E814: jal         0x80057DEC
    ctx->r31 = 0x8005E81Cu;
    // 0x8005E818: or          $a1, $t4, $zero
    ctx->r5 = ctx->r12 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80057DEC)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E81Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E81C;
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
    // 0x8005E818: or          $a1, $t4, $zero
    ctx->r5 = ctx->r12 | 0;
    after_2:
L_8005E81C:
    // 0x8005E81C: lui         $t5, 0x8008
    ctx->r13 = S32(U32(0X8008) << 16);
    // 0x8005E820: lui         $t7, 0x8008
    ctx->r15 = S32(U32(0X8008) << 16);
    // 0x8005E824: lw          $t7, -0x69D8($t7)
    ctx->r15 = MEM_W(ctx->r15, -0X69D8);
    // 0x8005E828: lw          $t5, -0x69D0($t5)
    ctx->r13 = MEM_W(ctx->r13, -0X69D0);
    // 0x8005E82C: lw          $t9, 0x4($t7)
    ctx->r25 = MEM_W(ctx->r15, 0X4);
    // 0x8005E830: lw          $t6, 0x4($t5)
    ctx->r14 = MEM_W(ctx->r13, 0X4);
    // 0x8005E834: slt         $at, $t6, $t9
    ctx->r1 = SIGNED(ctx->r14) < SIGNED(ctx->r25) ? 1 : 0;
    // 0x8005E838: beq         $at, $zero, L_8005E854
    if (ctx->r1 == 0) {
        // 0x8005E83C: nop
    
            goto L_8005E854;
    }
    // 0x8005E83C: nop

    // 0x8005E840: addiu       $t0, $zero, 0x2
    ctx->r8 = ADD32(0, 0X2);
    // 0x8005E844: lui         $a0, 0x8008
    ctx->r4 = S32(U32(0X8008) << 16);
    // 0x8005E848: sh          $t0, 0x10($t5)
    MEM_H(0X10, ctx->r13) = ctx->r8;
    // 0x8005E84C: jal         0x80057CEC
    ctx->r31 = 0x8005E854u;
    // 0x8005E850: addiu       $a0, $a0, -0x69D8
    ctx->r4 = ADD32(ctx->r4, -0X69D8);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80057CEC)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E854u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E854;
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
    // 0x8005E850: addiu       $a0, $a0, -0x69D8
    ctx->r4 = ADD32(ctx->r4, -0X69D8);
    after_3:
L_8005E854:
    // 0x8005E854: jal         0x80062B00
    ctx->r31 = 0x8005E85Cu;
    // 0x8005E858: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E85Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E85C;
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
    // 0x8005E858: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
L_8005E85C:
    // 0x8005E85C: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x8005E860: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x8005E864: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x8005E868: jr          $ra
    {
    gpr jr_target_8005E868 = ctx->r31;
    // 0x8005E86C: nop

    uint32_t jr_target_vram_8005E868 = U32(jr_target_8005E868);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005E868 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005E868 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005E868) {
    case 0x8005E7A8u: goto L_8005E7A8;
    case 0x8005E7C4u: goto L_8005E7C4;
    case 0x8005E80Cu: goto L_8005E80C;
    case 0x8005E81Cu: goto L_8005E81C;
    case 0x8005E854u: goto L_8005E854;
    case 0x8005E85Cu: goto L_8005E85C;
    default: break;
    }
    if (jr_target_vram_8005E868 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005E868);
        return;
    }
    return;
    }
    // 0x8005E86C: nop

;}
RECOMP_FUNC void static_5_8005E854(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005E854;
L_8005E790:
    // 0x8005E790: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x8005E794: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x8005E798: sw          $a0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r4;
    // 0x8005E79C: sw          $a1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r5;
    // 0x8005E7A0: jal         0x80062A90
    ctx->r31 = 0x8005E7A8u;
    // 0x8005E7A4: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E7A8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E7A8;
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
    // 0x8005E7A4: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_8005E7A8:
    // 0x8005E7A8: lw          $t6, 0x28($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X28);
    // 0x8005E7AC: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x8005E7B0: bne         $t6, $zero, L_8005E7C4
    if (ctx->r14 != 0) {
        // 0x8005E7B4: nop
    
            goto L_8005E7C4;
    }
    // 0x8005E7B4: nop

    // 0x8005E7B8: lui         $t7, 0x8008
    ctx->r15 = S32(U32(0X8008) << 16);
    // 0x8005E7BC: lw          $t7, -0x69D0($t7)
    ctx->r15 = MEM_W(ctx->r15, -0X69D0);
    // 0x8005E7C0: sw          $t7, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r15;
L_8005E7C4:
    // 0x8005E7C4: lw          $t8, 0x28($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X28);
    // 0x8005E7C8: lw          $t0, 0x2C($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X2C);
    // 0x8005E7CC: lw          $t9, 0x4($t8)
    ctx->r25 = MEM_W(ctx->r24, 0X4);
    // 0x8005E7D0: beq         $t9, $t0, L_8005E854
    if (ctx->r25 == ctx->r8) {
        // 0x8005E7D4: nop
    
            goto L_8005E854;
    }
    // 0x8005E7D4: nop

    // 0x8005E7D8: sw          $t0, 0x4($t8)
    MEM_W(0X4, ctx->r24) = ctx->r8;
    // 0x8005E7DC: lui         $t2, 0x8008
    ctx->r10 = S32(U32(0X8008) << 16);
    // 0x8005E7E0: lw          $t2, -0x69D0($t2)
    ctx->r10 = MEM_W(ctx->r10, -0X69D0);
    // 0x8005E7E4: lw          $t1, 0x28($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X28);
    // 0x8005E7E8: beq         $t1, $t2, L_8005E81C
    if (ctx->r9 == ctx->r10) {
        // 0x8005E7EC: nop
    
            goto L_8005E81C;
    }
    // 0x8005E7EC: nop

    // 0x8005E7F0: lhu         $t3, 0x10($t1)
    ctx->r11 = MEM_HU(ctx->r9, 0X10);
    // 0x8005E7F4: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8005E7F8: beq         $t3, $at, L_8005E81C
    if (ctx->r11 == ctx->r1) {
        // 0x8005E7FC: nop
    
            goto L_8005E81C;
    }
    // 0x8005E7FC: nop

    // 0x8005E800: lw          $a0, 0x8($t1)
    ctx->r4 = MEM_W(ctx->r9, 0X8);
    // 0x8005E804: jal         0x80056CB0
    ctx->r31 = 0x8005E80Cu;
    // 0x8005E808: or          $a1, $t1, $zero
    ctx->r5 = ctx->r9 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056CB0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E80Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E80C;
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
    // 0x8005E808: or          $a1, $t1, $zero
    ctx->r5 = ctx->r9 | 0;
    after_1:
L_8005E80C:
    // 0x8005E80C: lw          $t4, 0x28($sp)
    ctx->r12 = MEM_W(ctx->r29, 0X28);
    // 0x8005E810: lw          $a0, 0x8($t4)
    ctx->r4 = MEM_W(ctx->r12, 0X8);
    // 0x8005E814: jal         0x80057DEC
    ctx->r31 = 0x8005E81Cu;
    // 0x8005E818: or          $a1, $t4, $zero
    ctx->r5 = ctx->r12 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80057DEC)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E81Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E81C;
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
    // 0x8005E818: or          $a1, $t4, $zero
    ctx->r5 = ctx->r12 | 0;
    after_2:
L_8005E81C:
    // 0x8005E81C: lui         $t5, 0x8008
    ctx->r13 = S32(U32(0X8008) << 16);
    // 0x8005E820: lui         $t7, 0x8008
    ctx->r15 = S32(U32(0X8008) << 16);
    // 0x8005E824: lw          $t7, -0x69D8($t7)
    ctx->r15 = MEM_W(ctx->r15, -0X69D8);
    // 0x8005E828: lw          $t5, -0x69D0($t5)
    ctx->r13 = MEM_W(ctx->r13, -0X69D0);
    // 0x8005E82C: lw          $t9, 0x4($t7)
    ctx->r25 = MEM_W(ctx->r15, 0X4);
    // 0x8005E830: lw          $t6, 0x4($t5)
    ctx->r14 = MEM_W(ctx->r13, 0X4);
    // 0x8005E834: slt         $at, $t6, $t9
    ctx->r1 = SIGNED(ctx->r14) < SIGNED(ctx->r25) ? 1 : 0;
    // 0x8005E838: beq         $at, $zero, L_8005E854
    if (ctx->r1 == 0) {
        // 0x8005E83C: nop
    
            goto L_8005E854;
    }
    // 0x8005E83C: nop

    // 0x8005E840: addiu       $t0, $zero, 0x2
    ctx->r8 = ADD32(0, 0X2);
    // 0x8005E844: lui         $a0, 0x8008
    ctx->r4 = S32(U32(0X8008) << 16);
    // 0x8005E848: sh          $t0, 0x10($t5)
    MEM_H(0X10, ctx->r13) = ctx->r8;
    // 0x8005E84C: jal         0x80057CEC
    ctx->r31 = 0x8005E854u;
    // 0x8005E850: addiu       $a0, $a0, -0x69D8
    ctx->r4 = ADD32(ctx->r4, -0X69D8);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80057CEC)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E854u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E854;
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
    // 0x8005E850: addiu       $a0, $a0, -0x69D8
    ctx->r4 = ADD32(ctx->r4, -0X69D8);
    after_3:
L_8005E854:
    // 0x8005E854: jal         0x80062B00
    ctx->r31 = 0x8005E85Cu;
    // 0x8005E858: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E85Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E85C;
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
    // 0x8005E858: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
L_8005E85C:
    // 0x8005E85C: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x8005E860: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x8005E864: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x8005E868: jr          $ra
    {
    gpr jr_target_8005E868 = ctx->r31;
    // 0x8005E86C: nop

    uint32_t jr_target_vram_8005E868 = U32(jr_target_8005E868);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005E868 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005E868 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005E868) {
    case 0x8005E7A8u: goto L_8005E7A8;
    case 0x8005E7C4u: goto L_8005E7C4;
    case 0x8005E80Cu: goto L_8005E80C;
    case 0x8005E81Cu: goto L_8005E81C;
    case 0x8005E854u: goto L_8005E854;
    case 0x8005E85Cu: goto L_8005E85C;
    default: break;
    }
    if (jr_target_vram_8005E868 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005E868);
        return;
    }
    return;
    }
    // 0x8005E86C: nop

;}
RECOMP_FUNC void static_5_8005E85C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005E85C;
L_8005E790:
    // 0x8005E790: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x8005E794: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x8005E798: sw          $a0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r4;
    // 0x8005E79C: sw          $a1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r5;
    // 0x8005E7A0: jal         0x80062A90
    ctx->r31 = 0x8005E7A8u;
    // 0x8005E7A4: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E7A8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E7A8;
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
    // 0x8005E7A4: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_8005E7A8:
    // 0x8005E7A8: lw          $t6, 0x28($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X28);
    // 0x8005E7AC: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x8005E7B0: bne         $t6, $zero, L_8005E7C4
    if (ctx->r14 != 0) {
        // 0x8005E7B4: nop
    
            goto L_8005E7C4;
    }
    // 0x8005E7B4: nop

    // 0x8005E7B8: lui         $t7, 0x8008
    ctx->r15 = S32(U32(0X8008) << 16);
    // 0x8005E7BC: lw          $t7, -0x69D0($t7)
    ctx->r15 = MEM_W(ctx->r15, -0X69D0);
    // 0x8005E7C0: sw          $t7, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r15;
L_8005E7C4:
    // 0x8005E7C4: lw          $t8, 0x28($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X28);
    // 0x8005E7C8: lw          $t0, 0x2C($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X2C);
    // 0x8005E7CC: lw          $t9, 0x4($t8)
    ctx->r25 = MEM_W(ctx->r24, 0X4);
    // 0x8005E7D0: beq         $t9, $t0, L_8005E854
    if (ctx->r25 == ctx->r8) {
        // 0x8005E7D4: nop
    
            goto L_8005E854;
    }
    // 0x8005E7D4: nop

    // 0x8005E7D8: sw          $t0, 0x4($t8)
    MEM_W(0X4, ctx->r24) = ctx->r8;
    // 0x8005E7DC: lui         $t2, 0x8008
    ctx->r10 = S32(U32(0X8008) << 16);
    // 0x8005E7E0: lw          $t2, -0x69D0($t2)
    ctx->r10 = MEM_W(ctx->r10, -0X69D0);
    // 0x8005E7E4: lw          $t1, 0x28($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X28);
    // 0x8005E7E8: beq         $t1, $t2, L_8005E81C
    if (ctx->r9 == ctx->r10) {
        // 0x8005E7EC: nop
    
            goto L_8005E81C;
    }
    // 0x8005E7EC: nop

    // 0x8005E7F0: lhu         $t3, 0x10($t1)
    ctx->r11 = MEM_HU(ctx->r9, 0X10);
    // 0x8005E7F4: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8005E7F8: beq         $t3, $at, L_8005E81C
    if (ctx->r11 == ctx->r1) {
        // 0x8005E7FC: nop
    
            goto L_8005E81C;
    }
    // 0x8005E7FC: nop

    // 0x8005E800: lw          $a0, 0x8($t1)
    ctx->r4 = MEM_W(ctx->r9, 0X8);
    // 0x8005E804: jal         0x80056CB0
    ctx->r31 = 0x8005E80Cu;
    // 0x8005E808: or          $a1, $t1, $zero
    ctx->r5 = ctx->r9 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056CB0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E80Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E80C;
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
    // 0x8005E808: or          $a1, $t1, $zero
    ctx->r5 = ctx->r9 | 0;
    after_1:
L_8005E80C:
    // 0x8005E80C: lw          $t4, 0x28($sp)
    ctx->r12 = MEM_W(ctx->r29, 0X28);
    // 0x8005E810: lw          $a0, 0x8($t4)
    ctx->r4 = MEM_W(ctx->r12, 0X8);
    // 0x8005E814: jal         0x80057DEC
    ctx->r31 = 0x8005E81Cu;
    // 0x8005E818: or          $a1, $t4, $zero
    ctx->r5 = ctx->r12 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80057DEC)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E81Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E81C;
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
    // 0x8005E818: or          $a1, $t4, $zero
    ctx->r5 = ctx->r12 | 0;
    after_2:
L_8005E81C:
    // 0x8005E81C: lui         $t5, 0x8008
    ctx->r13 = S32(U32(0X8008) << 16);
    // 0x8005E820: lui         $t7, 0x8008
    ctx->r15 = S32(U32(0X8008) << 16);
    // 0x8005E824: lw          $t7, -0x69D8($t7)
    ctx->r15 = MEM_W(ctx->r15, -0X69D8);
    // 0x8005E828: lw          $t5, -0x69D0($t5)
    ctx->r13 = MEM_W(ctx->r13, -0X69D0);
    // 0x8005E82C: lw          $t9, 0x4($t7)
    ctx->r25 = MEM_W(ctx->r15, 0X4);
    // 0x8005E830: lw          $t6, 0x4($t5)
    ctx->r14 = MEM_W(ctx->r13, 0X4);
    // 0x8005E834: slt         $at, $t6, $t9
    ctx->r1 = SIGNED(ctx->r14) < SIGNED(ctx->r25) ? 1 : 0;
    // 0x8005E838: beq         $at, $zero, L_8005E854
    if (ctx->r1 == 0) {
        // 0x8005E83C: nop
    
            goto L_8005E854;
    }
    // 0x8005E83C: nop

    // 0x8005E840: addiu       $t0, $zero, 0x2
    ctx->r8 = ADD32(0, 0X2);
    // 0x8005E844: lui         $a0, 0x8008
    ctx->r4 = S32(U32(0X8008) << 16);
    // 0x8005E848: sh          $t0, 0x10($t5)
    MEM_H(0X10, ctx->r13) = ctx->r8;
    // 0x8005E84C: jal         0x80057CEC
    ctx->r31 = 0x8005E854u;
    // 0x8005E850: addiu       $a0, $a0, -0x69D8
    ctx->r4 = ADD32(ctx->r4, -0X69D8);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80057CEC)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E854u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E854;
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
    // 0x8005E850: addiu       $a0, $a0, -0x69D8
    ctx->r4 = ADD32(ctx->r4, -0X69D8);
    after_3:
L_8005E854:
    // 0x8005E854: jal         0x80062B00
    ctx->r31 = 0x8005E85Cu;
    // 0x8005E858: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005E85Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005E85C;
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
    // 0x8005E858: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
L_8005E85C:
    // 0x8005E85C: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x8005E860: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x8005E864: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x8005E868: jr          $ra
    {
    gpr jr_target_8005E868 = ctx->r31;
    // 0x8005E86C: nop

    uint32_t jr_target_vram_8005E868 = U32(jr_target_8005E868);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005E868 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005E868 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005E868) {
    case 0x8005E7A8u: goto L_8005E7A8;
    case 0x8005E7C4u: goto L_8005E7C4;
    case 0x8005E80Cu: goto L_8005E80C;
    case 0x8005E81Cu: goto L_8005E81C;
    case 0x8005E854u: goto L_8005E854;
    case 0x8005E85Cu: goto L_8005E85C;
    default: break;
    }
    if (jr_target_vram_8005E868 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005E868);
        return;
    }
    return;
    }
    // 0x8005E86C: nop

;}
RECOMP_FUNC void static_5_8005EA00(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005EA00;
L_8005E9F0:
    // 0x8005E9F0: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x8005E9F4: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8005E9F8: jal         0x80062A90
    ctx->r31 = 0x8005EA00u;
    // 0x8005E9FC: sw          $a0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005EA00u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005EA00;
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
    // 0x8005E9FC: sw          $a0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r4;
    after_0:
L_8005EA00:
    // 0x8005EA00: lui         $t7, 0x8008
    ctx->r15 = S32(U32(0X8008) << 16);
    // 0x8005EA04: lw          $t7, -0x530C($t7)
    ctx->r15 = MEM_W(ctx->r15, -0X530C);
    // 0x8005EA08: lw          $t6, 0x20($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X20);
    // 0x8005EA0C: sw          $v0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r2;
    // 0x8005EA10: lui         $t8, 0x8008
    ctx->r24 = S32(U32(0X8008) << 16);
    // 0x8005EA14: sw          $t6, 0x4($t7)
    MEM_W(0X4, ctx->r15) = ctx->r14;
    // 0x8005EA18: lw          $t8, -0x530C($t8)
    ctx->r24 = MEM_W(ctx->r24, -0X530C);
    // 0x8005EA1C: lhu         $t9, 0x0($t8)
    ctx->r25 = MEM_HU(ctx->r24, 0X0);
    // 0x8005EA20: ori         $t0, $t9, 0x10
    ctx->r8 = ctx->r25 | 0X10;
    // 0x8005EA24: sh          $t0, 0x0($t8)
    MEM_H(0X0, ctx->r24) = ctx->r8;
    // 0x8005EA28: jal         0x80062B00
    ctx->r31 = 0x8005EA30u;
    // 0x8005EA2C: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005EA30u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005EA30;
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
    // 0x8005EA2C: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    after_1:
L_8005EA30:
    // 0x8005EA30: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8005EA34: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x8005EA38: jr          $ra
    {
    gpr jr_target_8005EA38 = ctx->r31;
    // 0x8005EA3C: nop

    uint32_t jr_target_vram_8005EA38 = U32(jr_target_8005EA38);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005EA38 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005EA38 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005EA38) {
    case 0x8005EA00u: goto L_8005EA00;
    case 0x8005EA30u: goto L_8005EA30;
    default: break;
    }
    if (jr_target_vram_8005EA38 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005EA38);
        return;
    }
    return;
    }
    // 0x8005EA3C: nop

;}
RECOMP_FUNC void static_5_8005EA30(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005EA30;
L_8005E9F0:
    // 0x8005E9F0: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x8005E9F4: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8005E9F8: jal         0x80062A90
    ctx->r31 = 0x8005EA00u;
    // 0x8005E9FC: sw          $a0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005EA00u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005EA00;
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
    // 0x8005E9FC: sw          $a0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r4;
    after_0:
L_8005EA00:
    // 0x8005EA00: lui         $t7, 0x8008
    ctx->r15 = S32(U32(0X8008) << 16);
    // 0x8005EA04: lw          $t7, -0x530C($t7)
    ctx->r15 = MEM_W(ctx->r15, -0X530C);
    // 0x8005EA08: lw          $t6, 0x20($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X20);
    // 0x8005EA0C: sw          $v0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r2;
    // 0x8005EA10: lui         $t8, 0x8008
    ctx->r24 = S32(U32(0X8008) << 16);
    // 0x8005EA14: sw          $t6, 0x4($t7)
    MEM_W(0X4, ctx->r15) = ctx->r14;
    // 0x8005EA18: lw          $t8, -0x530C($t8)
    ctx->r24 = MEM_W(ctx->r24, -0X530C);
    // 0x8005EA1C: lhu         $t9, 0x0($t8)
    ctx->r25 = MEM_HU(ctx->r24, 0X0);
    // 0x8005EA20: ori         $t0, $t9, 0x10
    ctx->r8 = ctx->r25 | 0X10;
    // 0x8005EA24: sh          $t0, 0x0($t8)
    MEM_H(0X0, ctx->r24) = ctx->r8;
    // 0x8005EA28: jal         0x80062B00
    ctx->r31 = 0x8005EA30u;
    // 0x8005EA2C: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005EA30u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005EA30;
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
    // 0x8005EA2C: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    after_1:
L_8005EA30:
    // 0x8005EA30: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8005EA34: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x8005EA38: jr          $ra
    {
    gpr jr_target_8005EA38 = ctx->r31;
    // 0x8005EA3C: nop

    uint32_t jr_target_vram_8005EA38 = U32(jr_target_8005EA38);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005EA38 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005EA38 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005EA38) {
    case 0x8005EA00u: goto L_8005EA00;
    case 0x8005EA30u: goto L_8005EA30;
    default: break;
    }
    if (jr_target_vram_8005EA38 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005EA38);
        return;
    }
    return;
    }
    // 0x8005EA3C: nop

;}
RECOMP_FUNC void static_5_8005EB98(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005EB98;
L_8005EA40:
    // 0x8005EA40: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x8005EA44: lui         $v1, 0xA460
    ctx->r3 = S32(U32(0XA460) << 16);
    // 0x8005EA48: ori         $v1, $v1, 0x10
    ctx->r3 = ctx->r3 | 0X10;
    // 0x8005EA4C: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x8005EA50: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x8005EA54: sw          $a2, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r6;
    // 0x8005EA58: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x8005EA5C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x8005EA60: andi        $t6, $v0, 0x3
    ctx->r14 = ctx->r2 & 0X3;
    // 0x8005EA64: beql        $t6, $zero, L_8005EA80
    if (ctx->r14 == 0) {
        // 0x8005EA68: lbu         $v0, 0x9($s0)
        ctx->r2 = MEM_BU(ctx->r16, 0X9);
            goto L_8005EA80;
    }
    goto skip_0;
    // 0x8005EA68: lbu         $v0, 0x9($s0)
    ctx->r2 = MEM_BU(ctx->r16, 0X9);
    skip_0:
    // 0x8005EA6C: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
L_8005EA70:
    // 0x8005EA70: andi        $t7, $v0, 0x3
    ctx->r15 = ctx->r2 & 0X3;
    // 0x8005EA74: bnel        $t7, $zero, L_8005EA70
    if (ctx->r15 != 0) {
        // 0x8005EA78: lw          $v0, 0x0($v1)
        ctx->r2 = MEM_W(ctx->r3, 0X0);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8005EA74u)
            goto L_8005EA70;
    }
    goto skip_1;
    // 0x8005EA78: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    skip_1:
    // 0x8005EA7C: lbu         $v0, 0x9($s0)
    ctx->r2 = MEM_BU(ctx->r16, 0X9);
L_8005EA80:
    // 0x8005EA80: lui         $a0, 0x8008
    ctx->r4 = S32(U32(0X8008) << 16);
    // 0x8005EA84: lbu         $t9, 0x4($s0)
    ctx->r25 = MEM_BU(ctx->r16, 0X4);
    // 0x8005EA88: sll         $t8, $v0, 2
    ctx->r24 = S32(ctx->r2 << 2);
    // 0x8005EA8C: addu        $a0, $a0, $t8
    ctx->r4 = ADD32(ctx->r4, ctx->r24);
    // 0x8005EA90: lw          $a0, -0x5780($a0)
    ctx->r4 = MEM_W(ctx->r4, -0X5780);
    // 0x8005EA94: lbu         $t0, 0x4($a0)
    ctx->r8 = MEM_BU(ctx->r4, 0X4);
    // 0x8005EA98: beql        $t9, $t0, L_8005EB90
    if (ctx->r25 == ctx->r8) {
        // 0x8005EA9C: or          $a0, $a3, $zero
        ctx->r4 = ctx->r7 | 0;
            goto L_8005EB90;
    }
    goto skip_2;
    // 0x8005EA9C: or          $a0, $a3, $zero
    ctx->r4 = ctx->r7 | 0;
    skip_2:
    // 0x8005EAA0: bne         $v0, $zero, L_8005EB08
    if (ctx->r2 != 0) {
        // 0x8005EAA4: or          $v1, $a0, $zero
        ctx->r3 = ctx->r4 | 0;
            goto L_8005EB08;
    }
    // 0x8005EAA4: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
    // 0x8005EAA8: lbu         $v0, 0x5($s0)
    ctx->r2 = MEM_BU(ctx->r16, 0X5);
    // 0x8005EAAC: lbu         $t1, 0x5($a0)
    ctx->r9 = MEM_BU(ctx->r4, 0X5);
    // 0x8005EAB0: lui         $t2, 0xA460
    ctx->r10 = S32(U32(0XA460) << 16);
    // 0x8005EAB4: lui         $t4, 0xA460
    ctx->r12 = S32(U32(0XA460) << 16);
    // 0x8005EAB8: beq         $v0, $t1, L_8005EAC4
    if (ctx->r2 == ctx->r9) {
        // 0x8005EABC: lui         $t6, 0xA460
        ctx->r14 = S32(U32(0XA460) << 16);
            goto L_8005EAC4;
    }
    // 0x8005EABC: lui         $t6, 0xA460
    ctx->r14 = S32(U32(0XA460) << 16);
    // 0x8005EAC0: sw          $v0, 0x14($t2)
    MEM_W(0X14, ctx->r10) = ctx->r2;
L_8005EAC4:
    // 0x8005EAC4: lbu         $v0, 0x6($s0)
    ctx->r2 = MEM_BU(ctx->r16, 0X6);
    // 0x8005EAC8: lbu         $t3, 0x6($v1)
    ctx->r11 = MEM_BU(ctx->r3, 0X6);
    // 0x8005EACC: lui         $t8, 0xA460
    ctx->r24 = S32(U32(0XA460) << 16);
    // 0x8005EAD0: beql        $v0, $t3, L_8005EAE0
    if (ctx->r2 == ctx->r11) {
        // 0x8005EAD4: lbu         $v0, 0x7($s0)
        ctx->r2 = MEM_BU(ctx->r16, 0X7);
            goto L_8005EAE0;
    }
    goto skip_3;
    // 0x8005EAD4: lbu         $v0, 0x7($s0)
    ctx->r2 = MEM_BU(ctx->r16, 0X7);
    skip_3:
    // 0x8005EAD8: sw          $v0, 0x1C($t4)
    MEM_W(0X1C, ctx->r12) = ctx->r2;
    // 0x8005EADC: lbu         $v0, 0x7($s0)
    ctx->r2 = MEM_BU(ctx->r16, 0X7);
L_8005EAE0:
    // 0x8005EAE0: lbu         $t5, 0x7($v1)
    ctx->r13 = MEM_BU(ctx->r3, 0X7);
    // 0x8005EAE4: beql        $v0, $t5, L_8005EAF4
    if (ctx->r2 == ctx->r13) {
        // 0x8005EAE8: lbu         $v0, 0x8($s0)
        ctx->r2 = MEM_BU(ctx->r16, 0X8);
            goto L_8005EAF4;
    }
    goto skip_4;
    // 0x8005EAE8: lbu         $v0, 0x8($s0)
    ctx->r2 = MEM_BU(ctx->r16, 0X8);
    skip_4:
    // 0x8005EAEC: sw          $v0, 0x20($t6)
    MEM_W(0X20, ctx->r14) = ctx->r2;
    // 0x8005EAF0: lbu         $v0, 0x8($s0)
    ctx->r2 = MEM_BU(ctx->r16, 0X8);
L_8005EAF4:
    // 0x8005EAF4: lbu         $t7, 0x8($v1)
    ctx->r15 = MEM_BU(ctx->r3, 0X8);
    // 0x8005EAF8: beql        $v0, $t7, L_8005EB68
    if (ctx->r2 == ctx->r15) {
        // 0x8005EAFC: lbu         $t7, 0x4($s0)
        ctx->r15 = MEM_BU(ctx->r16, 0X4);
            goto L_8005EB68;
    }
    goto skip_5;
    // 0x8005EAFC: lbu         $t7, 0x4($s0)
    ctx->r15 = MEM_BU(ctx->r16, 0X4);
    skip_5:
    // 0x8005EB00: b           L_8005EB64
    // 0x8005EB04: sw          $v0, 0x18($t8)
        MEM_W(0X18, ctx->r24) = ctx->r2;
            goto L_8005EB64;
    // 0x8005EB04: sw          $v0, 0x18($t8)
    MEM_W(0X18, ctx->r24) = ctx->r2;
L_8005EB08:
    // 0x8005EB08: lbu         $v0, 0x5($s0)
    ctx->r2 = MEM_BU(ctx->r16, 0X5);
    // 0x8005EB0C: lbu         $t9, 0x5($v1)
    ctx->r25 = MEM_BU(ctx->r3, 0X5);
    // 0x8005EB10: lui         $t0, 0xA460
    ctx->r8 = S32(U32(0XA460) << 16);
    // 0x8005EB14: lui         $t2, 0xA460
    ctx->r10 = S32(U32(0XA460) << 16);
    // 0x8005EB18: beq         $v0, $t9, L_8005EB24
    if (ctx->r2 == ctx->r25) {
        // 0x8005EB1C: lui         $t4, 0xA460
        ctx->r12 = S32(U32(0XA460) << 16);
            goto L_8005EB24;
    }
    // 0x8005EB1C: lui         $t4, 0xA460
    ctx->r12 = S32(U32(0XA460) << 16);
    // 0x8005EB20: sw          $v0, 0x24($t0)
    MEM_W(0X24, ctx->r8) = ctx->r2;
L_8005EB24:
    // 0x8005EB24: lbu         $v0, 0x6($s0)
    ctx->r2 = MEM_BU(ctx->r16, 0X6);
    // 0x8005EB28: lbu         $t1, 0x6($v1)
    ctx->r9 = MEM_BU(ctx->r3, 0X6);
    // 0x8005EB2C: lui         $t6, 0xA460
    ctx->r14 = S32(U32(0XA460) << 16);
    // 0x8005EB30: beql        $v0, $t1, L_8005EB40
    if (ctx->r2 == ctx->r9) {
        // 0x8005EB34: lbu         $v0, 0x7($s0)
        ctx->r2 = MEM_BU(ctx->r16, 0X7);
            goto L_8005EB40;
    }
    goto skip_6;
    // 0x8005EB34: lbu         $v0, 0x7($s0)
    ctx->r2 = MEM_BU(ctx->r16, 0X7);
    skip_6:
    // 0x8005EB38: sw          $v0, 0x2C($t2)
    MEM_W(0X2C, ctx->r10) = ctx->r2;
    // 0x8005EB3C: lbu         $v0, 0x7($s0)
    ctx->r2 = MEM_BU(ctx->r16, 0X7);
L_8005EB40:
    // 0x8005EB40: lbu         $t3, 0x7($v1)
    ctx->r11 = MEM_BU(ctx->r3, 0X7);
    // 0x8005EB44: beql        $v0, $t3, L_8005EB54
    if (ctx->r2 == ctx->r11) {
        // 0x8005EB48: lbu         $v0, 0x8($s0)
        ctx->r2 = MEM_BU(ctx->r16, 0X8);
            goto L_8005EB54;
    }
    goto skip_7;
    // 0x8005EB48: lbu         $v0, 0x8($s0)
    ctx->r2 = MEM_BU(ctx->r16, 0X8);
    skip_7:
    // 0x8005EB4C: sw          $v0, 0x30($t4)
    MEM_W(0X30, ctx->r12) = ctx->r2;
    // 0x8005EB50: lbu         $v0, 0x8($s0)
    ctx->r2 = MEM_BU(ctx->r16, 0X8);
L_8005EB54:
    // 0x8005EB54: lbu         $t5, 0x8($v1)
    ctx->r13 = MEM_BU(ctx->r3, 0X8);
    // 0x8005EB58: beql        $v0, $t5, L_8005EB68
    if (ctx->r2 == ctx->r13) {
        // 0x8005EB5C: lbu         $t7, 0x4($s0)
        ctx->r15 = MEM_BU(ctx->r16, 0X4);
            goto L_8005EB68;
    }
    goto skip_8;
    // 0x8005EB5C: lbu         $t7, 0x4($s0)
    ctx->r15 = MEM_BU(ctx->r16, 0X4);
    skip_8:
    // 0x8005EB60: sw          $v0, 0x28($t6)
    MEM_W(0X28, ctx->r14) = ctx->r2;
L_8005EB64:
    // 0x8005EB64: lbu         $t7, 0x4($s0)
    ctx->r15 = MEM_BU(ctx->r16, 0X4);
L_8005EB68:
    // 0x8005EB68: sb          $t7, 0x4($v1)
    MEM_B(0X4, ctx->r3) = ctx->r15;
    // 0x8005EB6C: lbu         $t8, 0x5($s0)
    ctx->r24 = MEM_BU(ctx->r16, 0X5);
    // 0x8005EB70: sb          $t8, 0x5($v1)
    MEM_B(0X5, ctx->r3) = ctx->r24;
    // 0x8005EB74: lbu         $t9, 0x6($s0)
    ctx->r25 = MEM_BU(ctx->r16, 0X6);
    // 0x8005EB78: sb          $t9, 0x6($v1)
    MEM_B(0X6, ctx->r3) = ctx->r25;
    // 0x8005EB7C: lbu         $t0, 0x7($s0)
    ctx->r8 = MEM_BU(ctx->r16, 0X7);
    // 0x8005EB80: sb          $t0, 0x7($v1)
    MEM_B(0X7, ctx->r3) = ctx->r8;
    // 0x8005EB84: lbu         $t1, 0x8($s0)
    ctx->r9 = MEM_BU(ctx->r16, 0X8);
    // 0x8005EB88: sb          $t1, 0x8($v1)
    MEM_B(0X8, ctx->r3) = ctx->r9;
    // 0x8005EB8C: or          $a0, $a3, $zero
    ctx->r4 = ctx->r7 | 0;
L_8005EB90:
    // 0x8005EB90: jal         0x80059090
    ctx->r31 = 0x8005EB98u;
    // 0x8005EB94: sw          $a1, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r5;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80059090)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005EB98u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005EB98;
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
    // 0x8005EB94: sw          $a1, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r5;
    after_0:
L_8005EB98:
    // 0x8005EB98: lw          $a1, 0x24($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X24);
    // 0x8005EB9C: lui         $t2, 0xA460
    ctx->r10 = S32(U32(0XA460) << 16);
    // 0x8005EBA0: sw          $v0, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r2;
    // 0x8005EBA4: lw          $t4, 0x28($sp)
    ctx->r12 = MEM_W(ctx->r29, 0X28);
    // 0x8005EBA8: lw          $t3, 0xC($s0)
    ctx->r11 = MEM_W(ctx->r16, 0XC);
    // 0x8005EBAC: lui         $at, 0x1FFF
    ctx->r1 = S32(U32(0X1FFF) << 16);
    // 0x8005EBB0: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x8005EBB4: or          $t5, $t3, $t4
    ctx->r13 = ctx->r11 | ctx->r12;
    // 0x8005EBB8: and         $t6, $t5, $at
    ctx->r14 = ctx->r13 & ctx->r1;
    // 0x8005EBBC: lui         $t7, 0xA460
    ctx->r15 = S32(U32(0XA460) << 16);
    // 0x8005EBC0: beq         $a1, $zero, L_8005EBDC
    if (ctx->r5 == 0) {
        // 0x8005EBC4: sw          $t6, 0x4($t7)
        MEM_W(0X4, ctx->r15) = ctx->r14;
            goto L_8005EBDC;
    }
    // 0x8005EBC4: sw          $t6, 0x4($t7)
    MEM_W(0X4, ctx->r15) = ctx->r14;
    // 0x8005EBC8: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8005EBCC: beq         $a1, $at, L_8005EBF0
    if (ctx->r5 == ctx->r1) {
        // 0x8005EBD0: lw          $t1, 0x30($sp)
        ctx->r9 = MEM_W(ctx->r29, 0X30);
            goto L_8005EBF0;
    }
    // 0x8005EBD0: lw          $t1, 0x30($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X30);
    // 0x8005EBD4: b           L_8005EC0C
    // 0x8005EBD8: addiu       $v0, $zero, -0x1
        ctx->r2 = ADD32(0, -0X1);
            goto L_8005EC0C;
    // 0x8005EBD8: addiu       $v0, $zero, -0x1
    ctx->r2 = ADD32(0, -0X1);
L_8005EBDC:
    // 0x8005EBDC: lw          $t8, 0x30($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X30);
    // 0x8005EBE0: lui         $t0, 0xA460
    ctx->r8 = S32(U32(0XA460) << 16);
    // 0x8005EBE4: addiu       $t9, $t8, -0x1
    ctx->r25 = ADD32(ctx->r24, -0X1);
    // 0x8005EBE8: b           L_8005EC08
    // 0x8005EBEC: sw          $t9, 0xC($t0)
        MEM_W(0XC, ctx->r8) = ctx->r25;
            goto L_8005EC08;
    // 0x8005EBEC: sw          $t9, 0xC($t0)
    MEM_W(0XC, ctx->r8) = ctx->r25;
L_8005EBF0:
    // 0x8005EBF0: addiu       $t2, $t1, -0x1
    ctx->r10 = ADD32(ctx->r9, -0X1);
    // 0x8005EBF4: lui         $t3, 0xA460
    ctx->r11 = S32(U32(0XA460) << 16);
    // 0x8005EBF8: b           L_8005EC08
    // 0x8005EBFC: sw          $t2, 0x8($t3)
        MEM_W(0X8, ctx->r11) = ctx->r10;
            goto L_8005EC08;
    // 0x8005EBFC: sw          $t2, 0x8($t3)
    MEM_W(0X8, ctx->r11) = ctx->r10;
    // 0x8005EC00: b           L_8005EC0C
    // 0x8005EC04: addiu       $v0, $zero, -0x1
        ctx->r2 = ADD32(0, -0X1);
            goto L_8005EC0C;
    // 0x8005EC04: addiu       $v0, $zero, -0x1
    ctx->r2 = ADD32(0, -0X1);
L_8005EC08:
    // 0x8005EC08: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8005EC0C:
    // 0x8005EC0C: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x8005EC10: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x8005EC14: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x8005EC18: jr          $ra
    {
    gpr jr_target_8005EC18 = ctx->r31;
    // 0x8005EC1C: nop

    uint32_t jr_target_vram_8005EC18 = U32(jr_target_8005EC18);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005EC18 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005EC18 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005EC18) {
    case 0x8005EA70u: goto L_8005EA70;
    case 0x8005EA80u: goto L_8005EA80;
    case 0x8005EAC4u: goto L_8005EAC4;
    case 0x8005EAE0u: goto L_8005EAE0;
    case 0x8005EAF4u: goto L_8005EAF4;
    case 0x8005EB08u: goto L_8005EB08;
    case 0x8005EB24u: goto L_8005EB24;
    case 0x8005EB40u: goto L_8005EB40;
    case 0x8005EB54u: goto L_8005EB54;
    case 0x8005EB64u: goto L_8005EB64;
    case 0x8005EB68u: goto L_8005EB68;
    case 0x8005EB90u: goto L_8005EB90;
    case 0x8005EB98u: goto L_8005EB98;
    case 0x8005EBDCu: goto L_8005EBDC;
    case 0x8005EBF0u: goto L_8005EBF0;
    case 0x8005EC08u: goto L_8005EC08;
    case 0x8005EC0Cu: goto L_8005EC0C;
    default: break;
    }
    if (jr_target_vram_8005EC18 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005EC18);
        return;
    }
    return;
    }
    // 0x8005EC1C: nop

;}
RECOMP_FUNC void static_5_8005EC30(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005EC30;
L_8005EC20:
    // 0x8005EC20: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x8005EC24: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8005EC28: jal         0x80064FA0
    ctx->r31 = 0x8005EC30u;
    // 0x8005EC2C: sw          $a0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80064FA0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005EC30u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005EC30;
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
    // 0x8005EC2C: sw          $a0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r4;
    after_0:
L_8005EC30:
    // 0x8005EC30: sw          $v0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r2;
    // 0x8005EC34: lw          $t6, 0x1C($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X1C);
    // 0x8005EC38: andi        $t7, $t6, 0x100
    ctx->r15 = ctx->r14 & 0X100;
    // 0x8005EC3C: beq         $t7, $zero, L_8005EC50
    if (ctx->r15 == 0) {
        // 0x8005EC40: nop
    
            goto L_8005EC50;
    }
    // 0x8005EC40: nop

    // 0x8005EC44: addiu       $t8, $zero, 0x1
    ctx->r24 = ADD32(0, 0X1);
    // 0x8005EC48: b           L_8005EC54
    // 0x8005EC4C: sw          $t8, 0x18($sp)
        MEM_W(0X18, ctx->r29) = ctx->r24;
            goto L_8005EC54;
    // 0x8005EC4C: sw          $t8, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r24;
L_8005EC50:
    // 0x8005EC50: sw          $zero, 0x18($sp)
    MEM_W(0X18, ctx->r29) = 0;
L_8005EC54:
    // 0x8005EC54: lw          $t9, 0x1C($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X1C);
    // 0x8005EC58: andi        $t0, $t9, 0x80
    ctx->r8 = ctx->r25 & 0X80;
    // 0x8005EC5C: beq         $t0, $zero, L_8005EC8C
    if (ctx->r8 == 0) {
        // 0x8005EC60: nop
    
            goto L_8005EC8C;
    }
    // 0x8005EC60: nop

    // 0x8005EC64: lw          $t1, 0x20($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X20);
    // 0x8005EC68: lw          $t3, 0x18($sp)
    ctx->r11 = MEM_W(ctx->r29, 0X18);
    // 0x8005EC6C: addiu       $at, $zero, -0x3
    ctx->r1 = ADD32(0, -0X3);
    // 0x8005EC70: lw          $t2, 0x4($t1)
    ctx->r10 = MEM_W(ctx->r9, 0X4);
    // 0x8005EC74: or          $t4, $t2, $t3
    ctx->r12 = ctx->r10 | ctx->r11;
    // 0x8005EC78: sw          $t4, 0x4($t1)
    MEM_W(0X4, ctx->r9) = ctx->r12;
    // 0x8005EC7C: lw          $t5, 0x20($sp)
    ctx->r13 = MEM_W(ctx->r29, 0X20);
    // 0x8005EC80: lw          $t6, 0x4($t5)
    ctx->r14 = MEM_W(ctx->r13, 0X4);
    // 0x8005EC84: and         $t7, $t6, $at
    ctx->r15 = ctx->r14 & ctx->r1;
    // 0x8005EC88: sw          $t7, 0x4($t5)
    MEM_W(0X4, ctx->r13) = ctx->r15;
L_8005EC8C:
    // 0x8005EC8C: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8005EC90: lw          $v0, 0x18($sp)
    ctx->r2 = MEM_W(ctx->r29, 0X18);
    // 0x8005EC94: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x8005EC98: jr          $ra
    {
    gpr jr_target_8005EC98 = ctx->r31;
    // 0x8005EC9C: nop

    uint32_t jr_target_vram_8005EC98 = U32(jr_target_8005EC98);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005EC98 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005EC98 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005EC98) {
    case 0x8005EC30u: goto L_8005EC30;
    case 0x8005EC50u: goto L_8005EC50;
    case 0x8005EC54u: goto L_8005EC54;
    case 0x8005EC8Cu: goto L_8005EC8C;
    default: break;
    }
    if (jr_target_vram_8005EC98 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005EC98);
        return;
    }
    return;
    }
    // 0x8005EC9C: nop

;}
RECOMP_FUNC void static_5_8005F160(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005F160;
L_8005F150:
    // 0x8005F150: addiu       $sp, $sp, -0x38
    ctx->r29 = ADD32(ctx->r29, -0X38);
    // 0x8005F154: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x8005F158: jal         0x80062A90
    ctx->r31 = 0x8005F160u;
    // 0x8005F15C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F160u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F160;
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
    // 0x8005F15C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_8005F160:
    // 0x8005F160: jal         0x8005BD00
    ctx->r31 = 0x8005F168u;
    // 0x8005F164: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005BD00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F168u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F168;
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
    // 0x8005F164: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    after_1:
L_8005F168:
    // 0x8005F168: sw          $v0, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r2;
    // 0x8005F16C: lui         $t7, 0x8010
    ctx->r15 = S32(U32(0X8010) << 16);
    // 0x8005F170: lw          $t7, 0x38B8($t7)
    ctx->r15 = MEM_W(ctx->r15, 0X38B8);
    // 0x8005F174: lw          $t6, 0x34($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X34);
    // 0x8005F178: lui         $t0, 0x8010
    ctx->r8 = S32(U32(0X8010) << 16);
    // 0x8005F17C: lui         $t1, 0x8010
    ctx->r9 = S32(U32(0X8010) << 16);
    // 0x8005F180: lw          $t1, 0x38B4($t1)
    ctx->r9 = MEM_W(ctx->r9, 0X38B4);
    // 0x8005F184: lw          $t0, 0x38B0($t0)
    ctx->r8 = MEM_W(ctx->r8, 0X38B0);
    // 0x8005F188: subu        $t8, $t6, $t7
    ctx->r24 = SUB32(ctx->r14, ctx->r15);
    // 0x8005F18C: sw          $t8, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r24;
    // 0x8005F190: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x8005F194: sw          $t1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r9;
    // 0x8005F198: jal         0x80062B00
    ctx->r31 = 0x8005F1A0u;
    // 0x8005F19C: sw          $t0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r8;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F1A0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F1A0;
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
    // 0x8005F19C: sw          $t0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r8;
    after_2:
L_8005F1A0:
    // 0x8005F1A0: lw          $t9, 0x30($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X30);
    // 0x8005F1A4: lw          $t5, 0x2C($sp)
    ctx->r13 = MEM_W(ctx->r29, 0X2C);
    // 0x8005F1A8: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x8005F1AC: or          $t3, $t9, $zero
    ctx->r11 = ctx->r25 | 0;
    // 0x8005F1B0: addu        $v1, $t3, $t5
    ctx->r3 = ADD32(ctx->r11, ctx->r13);
    // 0x8005F1B4: lw          $t4, 0x28($sp)
    ctx->r12 = MEM_W(ctx->r29, 0X28);
    // 0x8005F1B8: addiu       $t2, $zero, 0x0
    ctx->r10 = ADD32(0, 0X0);
    // 0x8005F1BC: sltu        $at, $v1, $t5
    ctx->r1 = ctx->r3 < ctx->r13 ? 1 : 0;
    // 0x8005F1C0: addu        $v0, $at, $t2
    ctx->r2 = ADD32(ctx->r1, ctx->r10);
    // 0x8005F1C4: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x8005F1C8: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
    // 0x8005F1CC: jr          $ra
    {
    gpr jr_target_8005F1CC = ctx->r31;
    // 0x8005F1D0: addu        $v0, $v0, $t4
    ctx->r2 = ADD32(ctx->r2, ctx->r12);
    uint32_t jr_target_vram_8005F1CC = U32(jr_target_8005F1CC);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005F1CC - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005F1CC = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005F1CC) {
    case 0x8005F160u: goto L_8005F160;
    case 0x8005F168u: goto L_8005F168;
    case 0x8005F1A0u: goto L_8005F1A0;
    default: break;
    }
    if (jr_target_vram_8005F1CC != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005F1CC);
        return;
    }
    return;
    }
    // 0x8005F1D0: addu        $v0, $v0, $t4
    ctx->r2 = ADD32(ctx->r2, ctx->r12);
;}
RECOMP_FUNC void static_5_8005F168(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005F168;
L_8005F150:
    // 0x8005F150: addiu       $sp, $sp, -0x38
    ctx->r29 = ADD32(ctx->r29, -0X38);
    // 0x8005F154: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x8005F158: jal         0x80062A90
    ctx->r31 = 0x8005F160u;
    // 0x8005F15C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F160u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F160;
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
    // 0x8005F15C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_8005F160:
    // 0x8005F160: jal         0x8005BD00
    ctx->r31 = 0x8005F168u;
    // 0x8005F164: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005BD00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F168u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F168;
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
    // 0x8005F164: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    after_1:
L_8005F168:
    // 0x8005F168: sw          $v0, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r2;
    // 0x8005F16C: lui         $t7, 0x8010
    ctx->r15 = S32(U32(0X8010) << 16);
    // 0x8005F170: lw          $t7, 0x38B8($t7)
    ctx->r15 = MEM_W(ctx->r15, 0X38B8);
    // 0x8005F174: lw          $t6, 0x34($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X34);
    // 0x8005F178: lui         $t0, 0x8010
    ctx->r8 = S32(U32(0X8010) << 16);
    // 0x8005F17C: lui         $t1, 0x8010
    ctx->r9 = S32(U32(0X8010) << 16);
    // 0x8005F180: lw          $t1, 0x38B4($t1)
    ctx->r9 = MEM_W(ctx->r9, 0X38B4);
    // 0x8005F184: lw          $t0, 0x38B0($t0)
    ctx->r8 = MEM_W(ctx->r8, 0X38B0);
    // 0x8005F188: subu        $t8, $t6, $t7
    ctx->r24 = SUB32(ctx->r14, ctx->r15);
    // 0x8005F18C: sw          $t8, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r24;
    // 0x8005F190: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x8005F194: sw          $t1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r9;
    // 0x8005F198: jal         0x80062B00
    ctx->r31 = 0x8005F1A0u;
    // 0x8005F19C: sw          $t0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r8;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F1A0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F1A0;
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
    // 0x8005F19C: sw          $t0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r8;
    after_2:
L_8005F1A0:
    // 0x8005F1A0: lw          $t9, 0x30($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X30);
    // 0x8005F1A4: lw          $t5, 0x2C($sp)
    ctx->r13 = MEM_W(ctx->r29, 0X2C);
    // 0x8005F1A8: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x8005F1AC: or          $t3, $t9, $zero
    ctx->r11 = ctx->r25 | 0;
    // 0x8005F1B0: addu        $v1, $t3, $t5
    ctx->r3 = ADD32(ctx->r11, ctx->r13);
    // 0x8005F1B4: lw          $t4, 0x28($sp)
    ctx->r12 = MEM_W(ctx->r29, 0X28);
    // 0x8005F1B8: addiu       $t2, $zero, 0x0
    ctx->r10 = ADD32(0, 0X0);
    // 0x8005F1BC: sltu        $at, $v1, $t5
    ctx->r1 = ctx->r3 < ctx->r13 ? 1 : 0;
    // 0x8005F1C0: addu        $v0, $at, $t2
    ctx->r2 = ADD32(ctx->r1, ctx->r10);
    // 0x8005F1C4: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x8005F1C8: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
    // 0x8005F1CC: jr          $ra
    {
    gpr jr_target_8005F1CC = ctx->r31;
    // 0x8005F1D0: addu        $v0, $v0, $t4
    ctx->r2 = ADD32(ctx->r2, ctx->r12);
    uint32_t jr_target_vram_8005F1CC = U32(jr_target_8005F1CC);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005F1CC - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005F1CC = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005F1CC) {
    case 0x8005F160u: goto L_8005F160;
    case 0x8005F168u: goto L_8005F168;
    case 0x8005F1A0u: goto L_8005F1A0;
    default: break;
    }
    if (jr_target_vram_8005F1CC != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005F1CC);
        return;
    }
    return;
    }
    // 0x8005F1D0: addu        $v0, $v0, $t4
    ctx->r2 = ADD32(ctx->r2, ctx->r12);
;}
RECOMP_FUNC void static_5_8005F1A0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005F1A0;
L_8005F150:
    // 0x8005F150: addiu       $sp, $sp, -0x38
    ctx->r29 = ADD32(ctx->r29, -0X38);
    // 0x8005F154: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x8005F158: jal         0x80062A90
    ctx->r31 = 0x8005F160u;
    // 0x8005F15C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F160u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F160;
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
    // 0x8005F15C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_8005F160:
    // 0x8005F160: jal         0x8005BD00
    ctx->r31 = 0x8005F168u;
    // 0x8005F164: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005BD00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F168u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F168;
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
    // 0x8005F164: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    after_1:
L_8005F168:
    // 0x8005F168: sw          $v0, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r2;
    // 0x8005F16C: lui         $t7, 0x8010
    ctx->r15 = S32(U32(0X8010) << 16);
    // 0x8005F170: lw          $t7, 0x38B8($t7)
    ctx->r15 = MEM_W(ctx->r15, 0X38B8);
    // 0x8005F174: lw          $t6, 0x34($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X34);
    // 0x8005F178: lui         $t0, 0x8010
    ctx->r8 = S32(U32(0X8010) << 16);
    // 0x8005F17C: lui         $t1, 0x8010
    ctx->r9 = S32(U32(0X8010) << 16);
    // 0x8005F180: lw          $t1, 0x38B4($t1)
    ctx->r9 = MEM_W(ctx->r9, 0X38B4);
    // 0x8005F184: lw          $t0, 0x38B0($t0)
    ctx->r8 = MEM_W(ctx->r8, 0X38B0);
    // 0x8005F188: subu        $t8, $t6, $t7
    ctx->r24 = SUB32(ctx->r14, ctx->r15);
    // 0x8005F18C: sw          $t8, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r24;
    // 0x8005F190: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x8005F194: sw          $t1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r9;
    // 0x8005F198: jal         0x80062B00
    ctx->r31 = 0x8005F1A0u;
    // 0x8005F19C: sw          $t0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r8;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F1A0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F1A0;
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
    // 0x8005F19C: sw          $t0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r8;
    after_2:
L_8005F1A0:
    // 0x8005F1A0: lw          $t9, 0x30($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X30);
    // 0x8005F1A4: lw          $t5, 0x2C($sp)
    ctx->r13 = MEM_W(ctx->r29, 0X2C);
    // 0x8005F1A8: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x8005F1AC: or          $t3, $t9, $zero
    ctx->r11 = ctx->r25 | 0;
    // 0x8005F1B0: addu        $v1, $t3, $t5
    ctx->r3 = ADD32(ctx->r11, ctx->r13);
    // 0x8005F1B4: lw          $t4, 0x28($sp)
    ctx->r12 = MEM_W(ctx->r29, 0X28);
    // 0x8005F1B8: addiu       $t2, $zero, 0x0
    ctx->r10 = ADD32(0, 0X0);
    // 0x8005F1BC: sltu        $at, $v1, $t5
    ctx->r1 = ctx->r3 < ctx->r13 ? 1 : 0;
    // 0x8005F1C0: addu        $v0, $at, $t2
    ctx->r2 = ADD32(ctx->r1, ctx->r10);
    // 0x8005F1C4: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x8005F1C8: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
    // 0x8005F1CC: jr          $ra
    {
    gpr jr_target_8005F1CC = ctx->r31;
    // 0x8005F1D0: addu        $v0, $v0, $t4
    ctx->r2 = ADD32(ctx->r2, ctx->r12);
    uint32_t jr_target_vram_8005F1CC = U32(jr_target_8005F1CC);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005F1CC - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005F1CC = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005F1CC) {
    case 0x8005F160u: goto L_8005F160;
    case 0x8005F168u: goto L_8005F168;
    case 0x8005F1A0u: goto L_8005F1A0;
    default: break;
    }
    if (jr_target_vram_8005F1CC != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005F1CC);
        return;
    }
    return;
    }
    // 0x8005F1D0: addu        $v0, $v0, $t4
    ctx->r2 = ADD32(ctx->r2, ctx->r12);
;}
RECOMP_FUNC void static_5_8005F2A4(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005F2A4;
L_8005F26C:
    // 0x8005F26C: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x8005F270: lw          $t6, -0x5650($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X5650);
    // 0x8005F274: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x8005F278: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8005F27C: lw          $t7, 0x0($t6)
    ctx->r15 = MEM_W(ctx->r14, 0X0);
    // 0x8005F280: beq         $t7, $t6, L_8005F3D4
    if (ctx->r15 == ctx->r14) {
        // 0x8005F284: nop
    
            goto L_8005F3D4;
    }
    // 0x8005F284: nop

L_8005F288:
    // 0x8005F288: lui         $t8, 0x8008
    ctx->r24 = S32(U32(0X8008) << 16);
    // 0x8005F28C: lw          $t8, -0x5650($t8)
    ctx->r24 = MEM_W(ctx->r24, -0X5650);
    // 0x8005F290: lw          $t9, 0x0($t8)
    ctx->r25 = MEM_W(ctx->r24, 0X0);
    // 0x8005F294: bne         $t9, $t8, L_8005F2B0
    if (ctx->r25 != ctx->r24) {
        // 0x8005F298: sw          $t9, 0x24($sp)
        MEM_W(0X24, ctx->r29) = ctx->r25;
            goto L_8005F2B0;
    }
    // 0x8005F298: sw          $t9, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r25;
    // 0x8005F29C: jal         0x800624B0
    ctx->r31 = 0x8005F2A4u;
    // 0x8005F2A0: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800624B0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F2A4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F2A4;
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
    // 0x8005F2A0: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    after_0:
L_8005F2A4:
    // 0x8005F2A4: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x8005F2A8: b           L_8005F3D4
    // 0x8005F2AC: sw          $zero, 0x38C0($at)
        MEM_W(0X38C0, ctx->r1) = 0;
            goto L_8005F3D4;
    // 0x8005F2AC: sw          $zero, 0x38C0($at)
    MEM_W(0X38C0, ctx->r1) = 0;
L_8005F2B0:
    // 0x8005F2B0: jal         0x8005BD00
    ctx->r31 = 0x8005F2B8u;
    // 0x8005F2B4: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005BD00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F2B8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F2B8;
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
    // 0x8005F2B4: nop

    after_1:
L_8005F2B8:
    // 0x8005F2B8: sw          $v0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r2;
    // 0x8005F2BC: lui         $t1, 0x8010
    ctx->r9 = S32(U32(0X8010) << 16);
    // 0x8005F2C0: lw          $t1, 0x38C0($t1)
    ctx->r9 = MEM_W(ctx->r9, 0X38C0);
    // 0x8005F2C4: lw          $t0, 0x20($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X20);
    // 0x8005F2C8: lw          $t7, 0x24($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X24);
    // 0x8005F2CC: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x8005F2D0: subu        $t2, $t0, $t1
    ctx->r10 = SUB32(ctx->r8, ctx->r9);
    // 0x8005F2D4: sw          $t2, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r10;
    // 0x8005F2D8: sw          $t0, 0x38C0($at)
    MEM_W(0X38C0, ctx->r1) = ctx->r8;
    // 0x8005F2DC: lw          $t6, 0x10($t7)
    ctx->r14 = MEM_W(ctx->r15, 0X10);
    // 0x8005F2E0: lw          $t3, 0x1C($sp)
    ctx->r11 = MEM_W(ctx->r29, 0X1C);
    // 0x8005F2E4: addiu       $t4, $zero, 0x0
    ctx->r12 = ADD32(0, 0X0);
    // 0x8005F2E8: or          $t9, $t7, $zero
    ctx->r25 = ctx->r15 | 0;
    // 0x8005F2EC: sltu        $at, $t6, $t4
    ctx->r1 = ctx->r14 < ctx->r12 ? 1 : 0;
    // 0x8005F2F0: lw          $t7, 0x14($t7)
    ctx->r15 = MEM_W(ctx->r15, 0X14);
    // 0x8005F2F4: bne         $at, $zero, L_8005F350
    if (ctx->r1 != 0) {
        // 0x8005F2F8: or          $t5, $t3, $zero
        ctx->r13 = ctx->r11 | 0;
            goto L_8005F350;
    }
    // 0x8005F2F8: or          $t5, $t3, $zero
    ctx->r13 = ctx->r11 | 0;
    // 0x8005F2FC: sltu        $at, $t4, $t6
    ctx->r1 = ctx->r12 < ctx->r14 ? 1 : 0;
    // 0x8005F300: bne         $at, $zero, L_8005F310
    if (ctx->r1 != 0) {
        // 0x8005F304: sltu        $at, $t5, $t7
        ctx->r1 = ctx->r13 < ctx->r15 ? 1 : 0;
            goto L_8005F310;
    }
    // 0x8005F304: sltu        $at, $t5, $t7
    ctx->r1 = ctx->r13 < ctx->r15 ? 1 : 0;
    // 0x8005F308: beq         $at, $zero, L_8005F350
    if (ctx->r1 == 0) {
        // 0x8005F30C: nop
    
            goto L_8005F350;
    }
    // 0x8005F30C: nop

L_8005F310:
    // 0x8005F310: addiu       $t8, $t9, 0x10
    ctx->r24 = ADD32(ctx->r25, 0X10);
    // 0x8005F314: sw          $t8, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r24;
    // 0x8005F318: lw          $t3, 0x14($t9)
    ctx->r11 = MEM_W(ctx->r25, 0X14);
    // 0x8005F31C: lw          $t2, 0x10($t9)
    ctx->r10 = MEM_W(ctx->r25, 0X10);
    // 0x8005F320: sltu        $at, $t3, $t5
    ctx->r1 = ctx->r11 < ctx->r13 ? 1 : 0;
    // 0x8005F324: subu        $t0, $t2, $t4
    ctx->r8 = SUB32(ctx->r10, ctx->r12);
    // 0x8005F328: subu        $t0, $t0, $at
    ctx->r8 = SUB32(ctx->r8, ctx->r1);
    // 0x8005F32C: subu        $t1, $t3, $t5
    ctx->r9 = SUB32(ctx->r11, ctx->r13);
    // 0x8005F330: sw          $t1, 0x14($t9)
    MEM_W(0X14, ctx->r25) = ctx->r9;
    // 0x8005F334: sw          $t0, 0x10($t9)
    MEM_W(0X10, ctx->r25) = ctx->r8;
    // 0x8005F338: lw          $t6, 0x24($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X24);
    // 0x8005F33C: lw          $a0, 0x10($t6)
    ctx->r4 = MEM_W(ctx->r14, 0X10);
    // 0x8005F340: jal         0x8005F3E4
    ctx->r31 = 0x8005F348u;
    // 0x8005F344: lw          $a1, 0x14($t6)
    ctx->r5 = MEM_W(ctx->r14, 0X14);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005F3E4)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F348u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F348;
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
    // 0x8005F344: lw          $a1, 0x14($t6)
    ctx->r5 = MEM_W(ctx->r14, 0X14);
    after_2:
L_8005F348:
    // 0x8005F348: b           L_8005F3D4
    // 0x8005F34C: nop
    
            goto L_8005F3D4;
    // 0x8005F34C: nop

L_8005F350:
    // 0x8005F350: lw          $t7, 0x24($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X24);
    // 0x8005F354: lw          $t8, 0x0($t7)
    ctx->r24 = MEM_W(ctx->r15, 0X0);
    // 0x8005F358: lw          $t2, 0x4($t7)
    ctx->r10 = MEM_W(ctx->r15, 0X4);
    // 0x8005F35C: sw          $t8, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r24;
    // 0x8005F360: lw          $t3, 0x24($sp)
    ctx->r11 = MEM_W(ctx->r29, 0X24);
    // 0x8005F364: lw          $t4, 0x4($t3)
    ctx->r12 = MEM_W(ctx->r11, 0X4);
    // 0x8005F368: lw          $t5, 0x0($t3)
    ctx->r13 = MEM_W(ctx->r11, 0X0);
    // 0x8005F36C: sw          $t4, 0x4($t5)
    MEM_W(0X4, ctx->r13) = ctx->r12;
    // 0x8005F370: lw          $t0, 0x24($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X24);
    // 0x8005F374: sw          $zero, 0x0($t0)
    MEM_W(0X0, ctx->r8) = 0;
    // 0x8005F378: lw          $t1, 0x24($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X24);
    // 0x8005F37C: sw          $zero, 0x4($t1)
    MEM_W(0X4, ctx->r9) = 0;
    // 0x8005F380: lw          $t9, 0x24($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X24);
    // 0x8005F384: lw          $t6, 0x18($t9)
    ctx->r14 = MEM_W(ctx->r25, 0X18);
    // 0x8005F388: beq         $t6, $zero, L_8005F3A0
    if (ctx->r14 == 0) {
        // 0x8005F38C: nop
    
            goto L_8005F3A0;
    }
    // 0x8005F38C: nop

    // 0x8005F390: or          $a0, $t6, $zero
    ctx->r4 = ctx->r14 | 0;
    // 0x8005F394: lw          $a1, 0x1C($t9)
    ctx->r5 = MEM_W(ctx->r25, 0X1C);
    // 0x8005F398: jal         0x800568C0
    ctx->r31 = 0x8005F3A0u;
    // 0x8005F39C: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800568C0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F3A0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F3A0;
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
    // 0x8005F39C: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    after_3:
L_8005F3A0:
    // 0x8005F3A0: lw          $t7, 0x24($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X24);
    // 0x8005F3A4: lw          $t8, 0x8($t7)
    ctx->r24 = MEM_W(ctx->r15, 0X8);
    // 0x8005F3A8: lw          $t9, 0xC($t7)
    ctx->r25 = MEM_W(ctx->r15, 0XC);
    // 0x8005F3AC: bne         $t8, $zero, L_8005F3BC
    if (ctx->r24 != 0) {
        // 0x8005F3B0: nop
    
            goto L_8005F3BC;
    }
    // 0x8005F3B0: nop

    // 0x8005F3B4: beq         $t9, $zero, L_8005F288
    if (ctx->r25 == 0) {
        // 0x8005F3B8: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8005F3B4u)
            goto L_8005F288;
    }
    // 0x8005F3B8: nop

L_8005F3BC:
    // 0x8005F3BC: sw          $t8, 0x10($t7)
    MEM_W(0X10, ctx->r15) = ctx->r24;
    // 0x8005F3C0: sw          $t9, 0x14($t7)
    MEM_W(0X14, ctx->r15) = ctx->r25;
    // 0x8005F3C4: jal         0x8005F458
    ctx->r31 = 0x8005F3CCu;
    // 0x8005F3C8: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005F458)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F3CCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F3CC;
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
    // 0x8005F3C8: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    after_4:
L_8005F3CC:
    // 0x8005F3CC: b           L_8005F288
    // 0x8005F3D0: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8005F3CCu)
            goto L_8005F288;
    // 0x8005F3D0: nop

L_8005F3D4:
    // 0x8005F3D4: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8005F3D8: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x8005F3DC: jr          $ra
    {
    gpr jr_target_8005F3DC = ctx->r31;
    // 0x8005F3E0: nop

    uint32_t jr_target_vram_8005F3DC = U32(jr_target_8005F3DC);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005F3DC - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005F3DC = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005F3DC) {
    case 0x8005F288u: goto L_8005F288;
    case 0x8005F2A4u: goto L_8005F2A4;
    case 0x8005F2B0u: goto L_8005F2B0;
    case 0x8005F2B8u: goto L_8005F2B8;
    case 0x8005F310u: goto L_8005F310;
    case 0x8005F348u: goto L_8005F348;
    case 0x8005F350u: goto L_8005F350;
    case 0x8005F3A0u: goto L_8005F3A0;
    case 0x8005F3BCu: goto L_8005F3BC;
    case 0x8005F3CCu: goto L_8005F3CC;
    case 0x8005F3D4u: goto L_8005F3D4;
    default: break;
    }
    if (jr_target_vram_8005F3DC != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005F3DC);
        return;
    }
    return;
    }
    // 0x8005F3E0: nop

;}
RECOMP_FUNC void static_5_8005F2B8(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005F2B8;
L_8005F26C:
    // 0x8005F26C: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x8005F270: lw          $t6, -0x5650($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X5650);
    // 0x8005F274: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x8005F278: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8005F27C: lw          $t7, 0x0($t6)
    ctx->r15 = MEM_W(ctx->r14, 0X0);
    // 0x8005F280: beq         $t7, $t6, L_8005F3D4
    if (ctx->r15 == ctx->r14) {
        // 0x8005F284: nop
    
            goto L_8005F3D4;
    }
    // 0x8005F284: nop

L_8005F288:
    // 0x8005F288: lui         $t8, 0x8008
    ctx->r24 = S32(U32(0X8008) << 16);
    // 0x8005F28C: lw          $t8, -0x5650($t8)
    ctx->r24 = MEM_W(ctx->r24, -0X5650);
    // 0x8005F290: lw          $t9, 0x0($t8)
    ctx->r25 = MEM_W(ctx->r24, 0X0);
    // 0x8005F294: bne         $t9, $t8, L_8005F2B0
    if (ctx->r25 != ctx->r24) {
        // 0x8005F298: sw          $t9, 0x24($sp)
        MEM_W(0X24, ctx->r29) = ctx->r25;
            goto L_8005F2B0;
    }
    // 0x8005F298: sw          $t9, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r25;
    // 0x8005F29C: jal         0x800624B0
    ctx->r31 = 0x8005F2A4u;
    // 0x8005F2A0: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800624B0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F2A4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F2A4;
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
    // 0x8005F2A0: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    after_0:
L_8005F2A4:
    // 0x8005F2A4: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x8005F2A8: b           L_8005F3D4
    // 0x8005F2AC: sw          $zero, 0x38C0($at)
        MEM_W(0X38C0, ctx->r1) = 0;
            goto L_8005F3D4;
    // 0x8005F2AC: sw          $zero, 0x38C0($at)
    MEM_W(0X38C0, ctx->r1) = 0;
L_8005F2B0:
    // 0x8005F2B0: jal         0x8005BD00
    ctx->r31 = 0x8005F2B8u;
    // 0x8005F2B4: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005BD00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F2B8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F2B8;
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
    // 0x8005F2B4: nop

    after_1:
L_8005F2B8:
    // 0x8005F2B8: sw          $v0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r2;
    // 0x8005F2BC: lui         $t1, 0x8010
    ctx->r9 = S32(U32(0X8010) << 16);
    // 0x8005F2C0: lw          $t1, 0x38C0($t1)
    ctx->r9 = MEM_W(ctx->r9, 0X38C0);
    // 0x8005F2C4: lw          $t0, 0x20($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X20);
    // 0x8005F2C8: lw          $t7, 0x24($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X24);
    // 0x8005F2CC: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x8005F2D0: subu        $t2, $t0, $t1
    ctx->r10 = SUB32(ctx->r8, ctx->r9);
    // 0x8005F2D4: sw          $t2, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r10;
    // 0x8005F2D8: sw          $t0, 0x38C0($at)
    MEM_W(0X38C0, ctx->r1) = ctx->r8;
    // 0x8005F2DC: lw          $t6, 0x10($t7)
    ctx->r14 = MEM_W(ctx->r15, 0X10);
    // 0x8005F2E0: lw          $t3, 0x1C($sp)
    ctx->r11 = MEM_W(ctx->r29, 0X1C);
    // 0x8005F2E4: addiu       $t4, $zero, 0x0
    ctx->r12 = ADD32(0, 0X0);
    // 0x8005F2E8: or          $t9, $t7, $zero
    ctx->r25 = ctx->r15 | 0;
    // 0x8005F2EC: sltu        $at, $t6, $t4
    ctx->r1 = ctx->r14 < ctx->r12 ? 1 : 0;
    // 0x8005F2F0: lw          $t7, 0x14($t7)
    ctx->r15 = MEM_W(ctx->r15, 0X14);
    // 0x8005F2F4: bne         $at, $zero, L_8005F350
    if (ctx->r1 != 0) {
        // 0x8005F2F8: or          $t5, $t3, $zero
        ctx->r13 = ctx->r11 | 0;
            goto L_8005F350;
    }
    // 0x8005F2F8: or          $t5, $t3, $zero
    ctx->r13 = ctx->r11 | 0;
    // 0x8005F2FC: sltu        $at, $t4, $t6
    ctx->r1 = ctx->r12 < ctx->r14 ? 1 : 0;
    // 0x8005F300: bne         $at, $zero, L_8005F310
    if (ctx->r1 != 0) {
        // 0x8005F304: sltu        $at, $t5, $t7
        ctx->r1 = ctx->r13 < ctx->r15 ? 1 : 0;
            goto L_8005F310;
    }
    // 0x8005F304: sltu        $at, $t5, $t7
    ctx->r1 = ctx->r13 < ctx->r15 ? 1 : 0;
    // 0x8005F308: beq         $at, $zero, L_8005F350
    if (ctx->r1 == 0) {
        // 0x8005F30C: nop
    
            goto L_8005F350;
    }
    // 0x8005F30C: nop

L_8005F310:
    // 0x8005F310: addiu       $t8, $t9, 0x10
    ctx->r24 = ADD32(ctx->r25, 0X10);
    // 0x8005F314: sw          $t8, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r24;
    // 0x8005F318: lw          $t3, 0x14($t9)
    ctx->r11 = MEM_W(ctx->r25, 0X14);
    // 0x8005F31C: lw          $t2, 0x10($t9)
    ctx->r10 = MEM_W(ctx->r25, 0X10);
    // 0x8005F320: sltu        $at, $t3, $t5
    ctx->r1 = ctx->r11 < ctx->r13 ? 1 : 0;
    // 0x8005F324: subu        $t0, $t2, $t4
    ctx->r8 = SUB32(ctx->r10, ctx->r12);
    // 0x8005F328: subu        $t0, $t0, $at
    ctx->r8 = SUB32(ctx->r8, ctx->r1);
    // 0x8005F32C: subu        $t1, $t3, $t5
    ctx->r9 = SUB32(ctx->r11, ctx->r13);
    // 0x8005F330: sw          $t1, 0x14($t9)
    MEM_W(0X14, ctx->r25) = ctx->r9;
    // 0x8005F334: sw          $t0, 0x10($t9)
    MEM_W(0X10, ctx->r25) = ctx->r8;
    // 0x8005F338: lw          $t6, 0x24($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X24);
    // 0x8005F33C: lw          $a0, 0x10($t6)
    ctx->r4 = MEM_W(ctx->r14, 0X10);
    // 0x8005F340: jal         0x8005F3E4
    ctx->r31 = 0x8005F348u;
    // 0x8005F344: lw          $a1, 0x14($t6)
    ctx->r5 = MEM_W(ctx->r14, 0X14);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005F3E4)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F348u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F348;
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
    // 0x8005F344: lw          $a1, 0x14($t6)
    ctx->r5 = MEM_W(ctx->r14, 0X14);
    after_2:
L_8005F348:
    // 0x8005F348: b           L_8005F3D4
    // 0x8005F34C: nop
    
            goto L_8005F3D4;
    // 0x8005F34C: nop

L_8005F350:
    // 0x8005F350: lw          $t7, 0x24($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X24);
    // 0x8005F354: lw          $t8, 0x0($t7)
    ctx->r24 = MEM_W(ctx->r15, 0X0);
    // 0x8005F358: lw          $t2, 0x4($t7)
    ctx->r10 = MEM_W(ctx->r15, 0X4);
    // 0x8005F35C: sw          $t8, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r24;
    // 0x8005F360: lw          $t3, 0x24($sp)
    ctx->r11 = MEM_W(ctx->r29, 0X24);
    // 0x8005F364: lw          $t4, 0x4($t3)
    ctx->r12 = MEM_W(ctx->r11, 0X4);
    // 0x8005F368: lw          $t5, 0x0($t3)
    ctx->r13 = MEM_W(ctx->r11, 0X0);
    // 0x8005F36C: sw          $t4, 0x4($t5)
    MEM_W(0X4, ctx->r13) = ctx->r12;
    // 0x8005F370: lw          $t0, 0x24($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X24);
    // 0x8005F374: sw          $zero, 0x0($t0)
    MEM_W(0X0, ctx->r8) = 0;
    // 0x8005F378: lw          $t1, 0x24($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X24);
    // 0x8005F37C: sw          $zero, 0x4($t1)
    MEM_W(0X4, ctx->r9) = 0;
    // 0x8005F380: lw          $t9, 0x24($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X24);
    // 0x8005F384: lw          $t6, 0x18($t9)
    ctx->r14 = MEM_W(ctx->r25, 0X18);
    // 0x8005F388: beq         $t6, $zero, L_8005F3A0
    if (ctx->r14 == 0) {
        // 0x8005F38C: nop
    
            goto L_8005F3A0;
    }
    // 0x8005F38C: nop

    // 0x8005F390: or          $a0, $t6, $zero
    ctx->r4 = ctx->r14 | 0;
    // 0x8005F394: lw          $a1, 0x1C($t9)
    ctx->r5 = MEM_W(ctx->r25, 0X1C);
    // 0x8005F398: jal         0x800568C0
    ctx->r31 = 0x8005F3A0u;
    // 0x8005F39C: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800568C0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F3A0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F3A0;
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
    // 0x8005F39C: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    after_3:
L_8005F3A0:
    // 0x8005F3A0: lw          $t7, 0x24($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X24);
    // 0x8005F3A4: lw          $t8, 0x8($t7)
    ctx->r24 = MEM_W(ctx->r15, 0X8);
    // 0x8005F3A8: lw          $t9, 0xC($t7)
    ctx->r25 = MEM_W(ctx->r15, 0XC);
    // 0x8005F3AC: bne         $t8, $zero, L_8005F3BC
    if (ctx->r24 != 0) {
        // 0x8005F3B0: nop
    
            goto L_8005F3BC;
    }
    // 0x8005F3B0: nop

    // 0x8005F3B4: beq         $t9, $zero, L_8005F288
    if (ctx->r25 == 0) {
        // 0x8005F3B8: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8005F3B4u)
            goto L_8005F288;
    }
    // 0x8005F3B8: nop

L_8005F3BC:
    // 0x8005F3BC: sw          $t8, 0x10($t7)
    MEM_W(0X10, ctx->r15) = ctx->r24;
    // 0x8005F3C0: sw          $t9, 0x14($t7)
    MEM_W(0X14, ctx->r15) = ctx->r25;
    // 0x8005F3C4: jal         0x8005F458
    ctx->r31 = 0x8005F3CCu;
    // 0x8005F3C8: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005F458)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F3CCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F3CC;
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
    // 0x8005F3C8: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    after_4:
L_8005F3CC:
    // 0x8005F3CC: b           L_8005F288
    // 0x8005F3D0: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8005F3CCu)
            goto L_8005F288;
    // 0x8005F3D0: nop

L_8005F3D4:
    // 0x8005F3D4: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8005F3D8: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x8005F3DC: jr          $ra
    {
    gpr jr_target_8005F3DC = ctx->r31;
    // 0x8005F3E0: nop

    uint32_t jr_target_vram_8005F3DC = U32(jr_target_8005F3DC);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005F3DC - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005F3DC = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005F3DC) {
    case 0x8005F288u: goto L_8005F288;
    case 0x8005F2A4u: goto L_8005F2A4;
    case 0x8005F2B0u: goto L_8005F2B0;
    case 0x8005F2B8u: goto L_8005F2B8;
    case 0x8005F310u: goto L_8005F310;
    case 0x8005F348u: goto L_8005F348;
    case 0x8005F350u: goto L_8005F350;
    case 0x8005F3A0u: goto L_8005F3A0;
    case 0x8005F3BCu: goto L_8005F3BC;
    case 0x8005F3CCu: goto L_8005F3CC;
    case 0x8005F3D4u: goto L_8005F3D4;
    default: break;
    }
    if (jr_target_vram_8005F3DC != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005F3DC);
        return;
    }
    return;
    }
    // 0x8005F3E0: nop

;}
RECOMP_FUNC void static_5_8005F348(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005F348;
L_8005F26C:
    // 0x8005F26C: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x8005F270: lw          $t6, -0x5650($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X5650);
    // 0x8005F274: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x8005F278: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8005F27C: lw          $t7, 0x0($t6)
    ctx->r15 = MEM_W(ctx->r14, 0X0);
    // 0x8005F280: beq         $t7, $t6, L_8005F3D4
    if (ctx->r15 == ctx->r14) {
        // 0x8005F284: nop
    
            goto L_8005F3D4;
    }
    // 0x8005F284: nop

L_8005F288:
    // 0x8005F288: lui         $t8, 0x8008
    ctx->r24 = S32(U32(0X8008) << 16);
    // 0x8005F28C: lw          $t8, -0x5650($t8)
    ctx->r24 = MEM_W(ctx->r24, -0X5650);
    // 0x8005F290: lw          $t9, 0x0($t8)
    ctx->r25 = MEM_W(ctx->r24, 0X0);
    // 0x8005F294: bne         $t9, $t8, L_8005F2B0
    if (ctx->r25 != ctx->r24) {
        // 0x8005F298: sw          $t9, 0x24($sp)
        MEM_W(0X24, ctx->r29) = ctx->r25;
            goto L_8005F2B0;
    }
    // 0x8005F298: sw          $t9, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r25;
    // 0x8005F29C: jal         0x800624B0
    ctx->r31 = 0x8005F2A4u;
    // 0x8005F2A0: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800624B0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F2A4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F2A4;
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
    // 0x8005F2A0: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    after_0:
L_8005F2A4:
    // 0x8005F2A4: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x8005F2A8: b           L_8005F3D4
    // 0x8005F2AC: sw          $zero, 0x38C0($at)
        MEM_W(0X38C0, ctx->r1) = 0;
            goto L_8005F3D4;
    // 0x8005F2AC: sw          $zero, 0x38C0($at)
    MEM_W(0X38C0, ctx->r1) = 0;
L_8005F2B0:
    // 0x8005F2B0: jal         0x8005BD00
    ctx->r31 = 0x8005F2B8u;
    // 0x8005F2B4: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005BD00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F2B8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F2B8;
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
    // 0x8005F2B4: nop

    after_1:
L_8005F2B8:
    // 0x8005F2B8: sw          $v0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r2;
    // 0x8005F2BC: lui         $t1, 0x8010
    ctx->r9 = S32(U32(0X8010) << 16);
    // 0x8005F2C0: lw          $t1, 0x38C0($t1)
    ctx->r9 = MEM_W(ctx->r9, 0X38C0);
    // 0x8005F2C4: lw          $t0, 0x20($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X20);
    // 0x8005F2C8: lw          $t7, 0x24($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X24);
    // 0x8005F2CC: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x8005F2D0: subu        $t2, $t0, $t1
    ctx->r10 = SUB32(ctx->r8, ctx->r9);
    // 0x8005F2D4: sw          $t2, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r10;
    // 0x8005F2D8: sw          $t0, 0x38C0($at)
    MEM_W(0X38C0, ctx->r1) = ctx->r8;
    // 0x8005F2DC: lw          $t6, 0x10($t7)
    ctx->r14 = MEM_W(ctx->r15, 0X10);
    // 0x8005F2E0: lw          $t3, 0x1C($sp)
    ctx->r11 = MEM_W(ctx->r29, 0X1C);
    // 0x8005F2E4: addiu       $t4, $zero, 0x0
    ctx->r12 = ADD32(0, 0X0);
    // 0x8005F2E8: or          $t9, $t7, $zero
    ctx->r25 = ctx->r15 | 0;
    // 0x8005F2EC: sltu        $at, $t6, $t4
    ctx->r1 = ctx->r14 < ctx->r12 ? 1 : 0;
    // 0x8005F2F0: lw          $t7, 0x14($t7)
    ctx->r15 = MEM_W(ctx->r15, 0X14);
    // 0x8005F2F4: bne         $at, $zero, L_8005F350
    if (ctx->r1 != 0) {
        // 0x8005F2F8: or          $t5, $t3, $zero
        ctx->r13 = ctx->r11 | 0;
            goto L_8005F350;
    }
    // 0x8005F2F8: or          $t5, $t3, $zero
    ctx->r13 = ctx->r11 | 0;
    // 0x8005F2FC: sltu        $at, $t4, $t6
    ctx->r1 = ctx->r12 < ctx->r14 ? 1 : 0;
    // 0x8005F300: bne         $at, $zero, L_8005F310
    if (ctx->r1 != 0) {
        // 0x8005F304: sltu        $at, $t5, $t7
        ctx->r1 = ctx->r13 < ctx->r15 ? 1 : 0;
            goto L_8005F310;
    }
    // 0x8005F304: sltu        $at, $t5, $t7
    ctx->r1 = ctx->r13 < ctx->r15 ? 1 : 0;
    // 0x8005F308: beq         $at, $zero, L_8005F350
    if (ctx->r1 == 0) {
        // 0x8005F30C: nop
    
            goto L_8005F350;
    }
    // 0x8005F30C: nop

L_8005F310:
    // 0x8005F310: addiu       $t8, $t9, 0x10
    ctx->r24 = ADD32(ctx->r25, 0X10);
    // 0x8005F314: sw          $t8, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r24;
    // 0x8005F318: lw          $t3, 0x14($t9)
    ctx->r11 = MEM_W(ctx->r25, 0X14);
    // 0x8005F31C: lw          $t2, 0x10($t9)
    ctx->r10 = MEM_W(ctx->r25, 0X10);
    // 0x8005F320: sltu        $at, $t3, $t5
    ctx->r1 = ctx->r11 < ctx->r13 ? 1 : 0;
    // 0x8005F324: subu        $t0, $t2, $t4
    ctx->r8 = SUB32(ctx->r10, ctx->r12);
    // 0x8005F328: subu        $t0, $t0, $at
    ctx->r8 = SUB32(ctx->r8, ctx->r1);
    // 0x8005F32C: subu        $t1, $t3, $t5
    ctx->r9 = SUB32(ctx->r11, ctx->r13);
    // 0x8005F330: sw          $t1, 0x14($t9)
    MEM_W(0X14, ctx->r25) = ctx->r9;
    // 0x8005F334: sw          $t0, 0x10($t9)
    MEM_W(0X10, ctx->r25) = ctx->r8;
    // 0x8005F338: lw          $t6, 0x24($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X24);
    // 0x8005F33C: lw          $a0, 0x10($t6)
    ctx->r4 = MEM_W(ctx->r14, 0X10);
    // 0x8005F340: jal         0x8005F3E4
    ctx->r31 = 0x8005F348u;
    // 0x8005F344: lw          $a1, 0x14($t6)
    ctx->r5 = MEM_W(ctx->r14, 0X14);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005F3E4)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F348u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F348;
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
    // 0x8005F344: lw          $a1, 0x14($t6)
    ctx->r5 = MEM_W(ctx->r14, 0X14);
    after_2:
L_8005F348:
    // 0x8005F348: b           L_8005F3D4
    // 0x8005F34C: nop
    
            goto L_8005F3D4;
    // 0x8005F34C: nop

L_8005F350:
    // 0x8005F350: lw          $t7, 0x24($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X24);
    // 0x8005F354: lw          $t8, 0x0($t7)
    ctx->r24 = MEM_W(ctx->r15, 0X0);
    // 0x8005F358: lw          $t2, 0x4($t7)
    ctx->r10 = MEM_W(ctx->r15, 0X4);
    // 0x8005F35C: sw          $t8, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r24;
    // 0x8005F360: lw          $t3, 0x24($sp)
    ctx->r11 = MEM_W(ctx->r29, 0X24);
    // 0x8005F364: lw          $t4, 0x4($t3)
    ctx->r12 = MEM_W(ctx->r11, 0X4);
    // 0x8005F368: lw          $t5, 0x0($t3)
    ctx->r13 = MEM_W(ctx->r11, 0X0);
    // 0x8005F36C: sw          $t4, 0x4($t5)
    MEM_W(0X4, ctx->r13) = ctx->r12;
    // 0x8005F370: lw          $t0, 0x24($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X24);
    // 0x8005F374: sw          $zero, 0x0($t0)
    MEM_W(0X0, ctx->r8) = 0;
    // 0x8005F378: lw          $t1, 0x24($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X24);
    // 0x8005F37C: sw          $zero, 0x4($t1)
    MEM_W(0X4, ctx->r9) = 0;
    // 0x8005F380: lw          $t9, 0x24($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X24);
    // 0x8005F384: lw          $t6, 0x18($t9)
    ctx->r14 = MEM_W(ctx->r25, 0X18);
    // 0x8005F388: beq         $t6, $zero, L_8005F3A0
    if (ctx->r14 == 0) {
        // 0x8005F38C: nop
    
            goto L_8005F3A0;
    }
    // 0x8005F38C: nop

    // 0x8005F390: or          $a0, $t6, $zero
    ctx->r4 = ctx->r14 | 0;
    // 0x8005F394: lw          $a1, 0x1C($t9)
    ctx->r5 = MEM_W(ctx->r25, 0X1C);
    // 0x8005F398: jal         0x800568C0
    ctx->r31 = 0x8005F3A0u;
    // 0x8005F39C: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800568C0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F3A0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F3A0;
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
    // 0x8005F39C: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    after_3:
L_8005F3A0:
    // 0x8005F3A0: lw          $t7, 0x24($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X24);
    // 0x8005F3A4: lw          $t8, 0x8($t7)
    ctx->r24 = MEM_W(ctx->r15, 0X8);
    // 0x8005F3A8: lw          $t9, 0xC($t7)
    ctx->r25 = MEM_W(ctx->r15, 0XC);
    // 0x8005F3AC: bne         $t8, $zero, L_8005F3BC
    if (ctx->r24 != 0) {
        // 0x8005F3B0: nop
    
            goto L_8005F3BC;
    }
    // 0x8005F3B0: nop

    // 0x8005F3B4: beq         $t9, $zero, L_8005F288
    if (ctx->r25 == 0) {
        // 0x8005F3B8: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8005F3B4u)
            goto L_8005F288;
    }
    // 0x8005F3B8: nop

L_8005F3BC:
    // 0x8005F3BC: sw          $t8, 0x10($t7)
    MEM_W(0X10, ctx->r15) = ctx->r24;
    // 0x8005F3C0: sw          $t9, 0x14($t7)
    MEM_W(0X14, ctx->r15) = ctx->r25;
    // 0x8005F3C4: jal         0x8005F458
    ctx->r31 = 0x8005F3CCu;
    // 0x8005F3C8: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005F458)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F3CCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F3CC;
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
    // 0x8005F3C8: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    after_4:
L_8005F3CC:
    // 0x8005F3CC: b           L_8005F288
    // 0x8005F3D0: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8005F3CCu)
            goto L_8005F288;
    // 0x8005F3D0: nop

L_8005F3D4:
    // 0x8005F3D4: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8005F3D8: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x8005F3DC: jr          $ra
    {
    gpr jr_target_8005F3DC = ctx->r31;
    // 0x8005F3E0: nop

    uint32_t jr_target_vram_8005F3DC = U32(jr_target_8005F3DC);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005F3DC - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005F3DC = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005F3DC) {
    case 0x8005F288u: goto L_8005F288;
    case 0x8005F2A4u: goto L_8005F2A4;
    case 0x8005F2B0u: goto L_8005F2B0;
    case 0x8005F2B8u: goto L_8005F2B8;
    case 0x8005F310u: goto L_8005F310;
    case 0x8005F348u: goto L_8005F348;
    case 0x8005F350u: goto L_8005F350;
    case 0x8005F3A0u: goto L_8005F3A0;
    case 0x8005F3BCu: goto L_8005F3BC;
    case 0x8005F3CCu: goto L_8005F3CC;
    case 0x8005F3D4u: goto L_8005F3D4;
    default: break;
    }
    if (jr_target_vram_8005F3DC != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005F3DC);
        return;
    }
    return;
    }
    // 0x8005F3E0: nop

;}
RECOMP_FUNC void static_5_8005F3A0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005F3A0;
L_8005F26C:
    // 0x8005F26C: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x8005F270: lw          $t6, -0x5650($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X5650);
    // 0x8005F274: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x8005F278: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8005F27C: lw          $t7, 0x0($t6)
    ctx->r15 = MEM_W(ctx->r14, 0X0);
    // 0x8005F280: beq         $t7, $t6, L_8005F3D4
    if (ctx->r15 == ctx->r14) {
        // 0x8005F284: nop
    
            goto L_8005F3D4;
    }
    // 0x8005F284: nop

L_8005F288:
    // 0x8005F288: lui         $t8, 0x8008
    ctx->r24 = S32(U32(0X8008) << 16);
    // 0x8005F28C: lw          $t8, -0x5650($t8)
    ctx->r24 = MEM_W(ctx->r24, -0X5650);
    // 0x8005F290: lw          $t9, 0x0($t8)
    ctx->r25 = MEM_W(ctx->r24, 0X0);
    // 0x8005F294: bne         $t9, $t8, L_8005F2B0
    if (ctx->r25 != ctx->r24) {
        // 0x8005F298: sw          $t9, 0x24($sp)
        MEM_W(0X24, ctx->r29) = ctx->r25;
            goto L_8005F2B0;
    }
    // 0x8005F298: sw          $t9, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r25;
    // 0x8005F29C: jal         0x800624B0
    ctx->r31 = 0x8005F2A4u;
    // 0x8005F2A0: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800624B0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F2A4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F2A4;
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
    // 0x8005F2A0: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    after_0:
L_8005F2A4:
    // 0x8005F2A4: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x8005F2A8: b           L_8005F3D4
    // 0x8005F2AC: sw          $zero, 0x38C0($at)
        MEM_W(0X38C0, ctx->r1) = 0;
            goto L_8005F3D4;
    // 0x8005F2AC: sw          $zero, 0x38C0($at)
    MEM_W(0X38C0, ctx->r1) = 0;
L_8005F2B0:
    // 0x8005F2B0: jal         0x8005BD00
    ctx->r31 = 0x8005F2B8u;
    // 0x8005F2B4: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005BD00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F2B8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F2B8;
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
    // 0x8005F2B4: nop

    after_1:
L_8005F2B8:
    // 0x8005F2B8: sw          $v0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r2;
    // 0x8005F2BC: lui         $t1, 0x8010
    ctx->r9 = S32(U32(0X8010) << 16);
    // 0x8005F2C0: lw          $t1, 0x38C0($t1)
    ctx->r9 = MEM_W(ctx->r9, 0X38C0);
    // 0x8005F2C4: lw          $t0, 0x20($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X20);
    // 0x8005F2C8: lw          $t7, 0x24($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X24);
    // 0x8005F2CC: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x8005F2D0: subu        $t2, $t0, $t1
    ctx->r10 = SUB32(ctx->r8, ctx->r9);
    // 0x8005F2D4: sw          $t2, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r10;
    // 0x8005F2D8: sw          $t0, 0x38C0($at)
    MEM_W(0X38C0, ctx->r1) = ctx->r8;
    // 0x8005F2DC: lw          $t6, 0x10($t7)
    ctx->r14 = MEM_W(ctx->r15, 0X10);
    // 0x8005F2E0: lw          $t3, 0x1C($sp)
    ctx->r11 = MEM_W(ctx->r29, 0X1C);
    // 0x8005F2E4: addiu       $t4, $zero, 0x0
    ctx->r12 = ADD32(0, 0X0);
    // 0x8005F2E8: or          $t9, $t7, $zero
    ctx->r25 = ctx->r15 | 0;
    // 0x8005F2EC: sltu        $at, $t6, $t4
    ctx->r1 = ctx->r14 < ctx->r12 ? 1 : 0;
    // 0x8005F2F0: lw          $t7, 0x14($t7)
    ctx->r15 = MEM_W(ctx->r15, 0X14);
    // 0x8005F2F4: bne         $at, $zero, L_8005F350
    if (ctx->r1 != 0) {
        // 0x8005F2F8: or          $t5, $t3, $zero
        ctx->r13 = ctx->r11 | 0;
            goto L_8005F350;
    }
    // 0x8005F2F8: or          $t5, $t3, $zero
    ctx->r13 = ctx->r11 | 0;
    // 0x8005F2FC: sltu        $at, $t4, $t6
    ctx->r1 = ctx->r12 < ctx->r14 ? 1 : 0;
    // 0x8005F300: bne         $at, $zero, L_8005F310
    if (ctx->r1 != 0) {
        // 0x8005F304: sltu        $at, $t5, $t7
        ctx->r1 = ctx->r13 < ctx->r15 ? 1 : 0;
            goto L_8005F310;
    }
    // 0x8005F304: sltu        $at, $t5, $t7
    ctx->r1 = ctx->r13 < ctx->r15 ? 1 : 0;
    // 0x8005F308: beq         $at, $zero, L_8005F350
    if (ctx->r1 == 0) {
        // 0x8005F30C: nop
    
            goto L_8005F350;
    }
    // 0x8005F30C: nop

L_8005F310:
    // 0x8005F310: addiu       $t8, $t9, 0x10
    ctx->r24 = ADD32(ctx->r25, 0X10);
    // 0x8005F314: sw          $t8, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r24;
    // 0x8005F318: lw          $t3, 0x14($t9)
    ctx->r11 = MEM_W(ctx->r25, 0X14);
    // 0x8005F31C: lw          $t2, 0x10($t9)
    ctx->r10 = MEM_W(ctx->r25, 0X10);
    // 0x8005F320: sltu        $at, $t3, $t5
    ctx->r1 = ctx->r11 < ctx->r13 ? 1 : 0;
    // 0x8005F324: subu        $t0, $t2, $t4
    ctx->r8 = SUB32(ctx->r10, ctx->r12);
    // 0x8005F328: subu        $t0, $t0, $at
    ctx->r8 = SUB32(ctx->r8, ctx->r1);
    // 0x8005F32C: subu        $t1, $t3, $t5
    ctx->r9 = SUB32(ctx->r11, ctx->r13);
    // 0x8005F330: sw          $t1, 0x14($t9)
    MEM_W(0X14, ctx->r25) = ctx->r9;
    // 0x8005F334: sw          $t0, 0x10($t9)
    MEM_W(0X10, ctx->r25) = ctx->r8;
    // 0x8005F338: lw          $t6, 0x24($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X24);
    // 0x8005F33C: lw          $a0, 0x10($t6)
    ctx->r4 = MEM_W(ctx->r14, 0X10);
    // 0x8005F340: jal         0x8005F3E4
    ctx->r31 = 0x8005F348u;
    // 0x8005F344: lw          $a1, 0x14($t6)
    ctx->r5 = MEM_W(ctx->r14, 0X14);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005F3E4)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F348u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F348;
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
    // 0x8005F344: lw          $a1, 0x14($t6)
    ctx->r5 = MEM_W(ctx->r14, 0X14);
    after_2:
L_8005F348:
    // 0x8005F348: b           L_8005F3D4
    // 0x8005F34C: nop
    
            goto L_8005F3D4;
    // 0x8005F34C: nop

L_8005F350:
    // 0x8005F350: lw          $t7, 0x24($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X24);
    // 0x8005F354: lw          $t8, 0x0($t7)
    ctx->r24 = MEM_W(ctx->r15, 0X0);
    // 0x8005F358: lw          $t2, 0x4($t7)
    ctx->r10 = MEM_W(ctx->r15, 0X4);
    // 0x8005F35C: sw          $t8, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r24;
    // 0x8005F360: lw          $t3, 0x24($sp)
    ctx->r11 = MEM_W(ctx->r29, 0X24);
    // 0x8005F364: lw          $t4, 0x4($t3)
    ctx->r12 = MEM_W(ctx->r11, 0X4);
    // 0x8005F368: lw          $t5, 0x0($t3)
    ctx->r13 = MEM_W(ctx->r11, 0X0);
    // 0x8005F36C: sw          $t4, 0x4($t5)
    MEM_W(0X4, ctx->r13) = ctx->r12;
    // 0x8005F370: lw          $t0, 0x24($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X24);
    // 0x8005F374: sw          $zero, 0x0($t0)
    MEM_W(0X0, ctx->r8) = 0;
    // 0x8005F378: lw          $t1, 0x24($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X24);
    // 0x8005F37C: sw          $zero, 0x4($t1)
    MEM_W(0X4, ctx->r9) = 0;
    // 0x8005F380: lw          $t9, 0x24($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X24);
    // 0x8005F384: lw          $t6, 0x18($t9)
    ctx->r14 = MEM_W(ctx->r25, 0X18);
    // 0x8005F388: beq         $t6, $zero, L_8005F3A0
    if (ctx->r14 == 0) {
        // 0x8005F38C: nop
    
            goto L_8005F3A0;
    }
    // 0x8005F38C: nop

    // 0x8005F390: or          $a0, $t6, $zero
    ctx->r4 = ctx->r14 | 0;
    // 0x8005F394: lw          $a1, 0x1C($t9)
    ctx->r5 = MEM_W(ctx->r25, 0X1C);
    // 0x8005F398: jal         0x800568C0
    ctx->r31 = 0x8005F3A0u;
    // 0x8005F39C: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800568C0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F3A0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F3A0;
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
    // 0x8005F39C: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    after_3:
L_8005F3A0:
    // 0x8005F3A0: lw          $t7, 0x24($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X24);
    // 0x8005F3A4: lw          $t8, 0x8($t7)
    ctx->r24 = MEM_W(ctx->r15, 0X8);
    // 0x8005F3A8: lw          $t9, 0xC($t7)
    ctx->r25 = MEM_W(ctx->r15, 0XC);
    // 0x8005F3AC: bne         $t8, $zero, L_8005F3BC
    if (ctx->r24 != 0) {
        // 0x8005F3B0: nop
    
            goto L_8005F3BC;
    }
    // 0x8005F3B0: nop

    // 0x8005F3B4: beq         $t9, $zero, L_8005F288
    if (ctx->r25 == 0) {
        // 0x8005F3B8: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8005F3B4u)
            goto L_8005F288;
    }
    // 0x8005F3B8: nop

L_8005F3BC:
    // 0x8005F3BC: sw          $t8, 0x10($t7)
    MEM_W(0X10, ctx->r15) = ctx->r24;
    // 0x8005F3C0: sw          $t9, 0x14($t7)
    MEM_W(0X14, ctx->r15) = ctx->r25;
    // 0x8005F3C4: jal         0x8005F458
    ctx->r31 = 0x8005F3CCu;
    // 0x8005F3C8: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005F458)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F3CCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F3CC;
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
    // 0x8005F3C8: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    after_4:
L_8005F3CC:
    // 0x8005F3CC: b           L_8005F288
    // 0x8005F3D0: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8005F3CCu)
            goto L_8005F288;
    // 0x8005F3D0: nop

L_8005F3D4:
    // 0x8005F3D4: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8005F3D8: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x8005F3DC: jr          $ra
    {
    gpr jr_target_8005F3DC = ctx->r31;
    // 0x8005F3E0: nop

    uint32_t jr_target_vram_8005F3DC = U32(jr_target_8005F3DC);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005F3DC - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005F3DC = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005F3DC) {
    case 0x8005F288u: goto L_8005F288;
    case 0x8005F2A4u: goto L_8005F2A4;
    case 0x8005F2B0u: goto L_8005F2B0;
    case 0x8005F2B8u: goto L_8005F2B8;
    case 0x8005F310u: goto L_8005F310;
    case 0x8005F348u: goto L_8005F348;
    case 0x8005F350u: goto L_8005F350;
    case 0x8005F3A0u: goto L_8005F3A0;
    case 0x8005F3BCu: goto L_8005F3BC;
    case 0x8005F3CCu: goto L_8005F3CC;
    case 0x8005F3D4u: goto L_8005F3D4;
    default: break;
    }
    if (jr_target_vram_8005F3DC != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005F3DC);
        return;
    }
    return;
    }
    // 0x8005F3E0: nop

;}
RECOMP_FUNC void static_5_8005F3CC(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005F3CC;
L_8005F26C:
    // 0x8005F26C: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x8005F270: lw          $t6, -0x5650($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X5650);
    // 0x8005F274: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x8005F278: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8005F27C: lw          $t7, 0x0($t6)
    ctx->r15 = MEM_W(ctx->r14, 0X0);
    // 0x8005F280: beq         $t7, $t6, L_8005F3D4
    if (ctx->r15 == ctx->r14) {
        // 0x8005F284: nop
    
            goto L_8005F3D4;
    }
    // 0x8005F284: nop

L_8005F288:
    // 0x8005F288: lui         $t8, 0x8008
    ctx->r24 = S32(U32(0X8008) << 16);
    // 0x8005F28C: lw          $t8, -0x5650($t8)
    ctx->r24 = MEM_W(ctx->r24, -0X5650);
    // 0x8005F290: lw          $t9, 0x0($t8)
    ctx->r25 = MEM_W(ctx->r24, 0X0);
    // 0x8005F294: bne         $t9, $t8, L_8005F2B0
    if (ctx->r25 != ctx->r24) {
        // 0x8005F298: sw          $t9, 0x24($sp)
        MEM_W(0X24, ctx->r29) = ctx->r25;
            goto L_8005F2B0;
    }
    // 0x8005F298: sw          $t9, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r25;
    // 0x8005F29C: jal         0x800624B0
    ctx->r31 = 0x8005F2A4u;
    // 0x8005F2A0: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800624B0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F2A4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F2A4;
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
    // 0x8005F2A0: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    after_0:
L_8005F2A4:
    // 0x8005F2A4: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x8005F2A8: b           L_8005F3D4
    // 0x8005F2AC: sw          $zero, 0x38C0($at)
        MEM_W(0X38C0, ctx->r1) = 0;
            goto L_8005F3D4;
    // 0x8005F2AC: sw          $zero, 0x38C0($at)
    MEM_W(0X38C0, ctx->r1) = 0;
L_8005F2B0:
    // 0x8005F2B0: jal         0x8005BD00
    ctx->r31 = 0x8005F2B8u;
    // 0x8005F2B4: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005BD00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F2B8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F2B8;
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
    // 0x8005F2B4: nop

    after_1:
L_8005F2B8:
    // 0x8005F2B8: sw          $v0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r2;
    // 0x8005F2BC: lui         $t1, 0x8010
    ctx->r9 = S32(U32(0X8010) << 16);
    // 0x8005F2C0: lw          $t1, 0x38C0($t1)
    ctx->r9 = MEM_W(ctx->r9, 0X38C0);
    // 0x8005F2C4: lw          $t0, 0x20($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X20);
    // 0x8005F2C8: lw          $t7, 0x24($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X24);
    // 0x8005F2CC: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x8005F2D0: subu        $t2, $t0, $t1
    ctx->r10 = SUB32(ctx->r8, ctx->r9);
    // 0x8005F2D4: sw          $t2, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r10;
    // 0x8005F2D8: sw          $t0, 0x38C0($at)
    MEM_W(0X38C0, ctx->r1) = ctx->r8;
    // 0x8005F2DC: lw          $t6, 0x10($t7)
    ctx->r14 = MEM_W(ctx->r15, 0X10);
    // 0x8005F2E0: lw          $t3, 0x1C($sp)
    ctx->r11 = MEM_W(ctx->r29, 0X1C);
    // 0x8005F2E4: addiu       $t4, $zero, 0x0
    ctx->r12 = ADD32(0, 0X0);
    // 0x8005F2E8: or          $t9, $t7, $zero
    ctx->r25 = ctx->r15 | 0;
    // 0x8005F2EC: sltu        $at, $t6, $t4
    ctx->r1 = ctx->r14 < ctx->r12 ? 1 : 0;
    // 0x8005F2F0: lw          $t7, 0x14($t7)
    ctx->r15 = MEM_W(ctx->r15, 0X14);
    // 0x8005F2F4: bne         $at, $zero, L_8005F350
    if (ctx->r1 != 0) {
        // 0x8005F2F8: or          $t5, $t3, $zero
        ctx->r13 = ctx->r11 | 0;
            goto L_8005F350;
    }
    // 0x8005F2F8: or          $t5, $t3, $zero
    ctx->r13 = ctx->r11 | 0;
    // 0x8005F2FC: sltu        $at, $t4, $t6
    ctx->r1 = ctx->r12 < ctx->r14 ? 1 : 0;
    // 0x8005F300: bne         $at, $zero, L_8005F310
    if (ctx->r1 != 0) {
        // 0x8005F304: sltu        $at, $t5, $t7
        ctx->r1 = ctx->r13 < ctx->r15 ? 1 : 0;
            goto L_8005F310;
    }
    // 0x8005F304: sltu        $at, $t5, $t7
    ctx->r1 = ctx->r13 < ctx->r15 ? 1 : 0;
    // 0x8005F308: beq         $at, $zero, L_8005F350
    if (ctx->r1 == 0) {
        // 0x8005F30C: nop
    
            goto L_8005F350;
    }
    // 0x8005F30C: nop

L_8005F310:
    // 0x8005F310: addiu       $t8, $t9, 0x10
    ctx->r24 = ADD32(ctx->r25, 0X10);
    // 0x8005F314: sw          $t8, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r24;
    // 0x8005F318: lw          $t3, 0x14($t9)
    ctx->r11 = MEM_W(ctx->r25, 0X14);
    // 0x8005F31C: lw          $t2, 0x10($t9)
    ctx->r10 = MEM_W(ctx->r25, 0X10);
    // 0x8005F320: sltu        $at, $t3, $t5
    ctx->r1 = ctx->r11 < ctx->r13 ? 1 : 0;
    // 0x8005F324: subu        $t0, $t2, $t4
    ctx->r8 = SUB32(ctx->r10, ctx->r12);
    // 0x8005F328: subu        $t0, $t0, $at
    ctx->r8 = SUB32(ctx->r8, ctx->r1);
    // 0x8005F32C: subu        $t1, $t3, $t5
    ctx->r9 = SUB32(ctx->r11, ctx->r13);
    // 0x8005F330: sw          $t1, 0x14($t9)
    MEM_W(0X14, ctx->r25) = ctx->r9;
    // 0x8005F334: sw          $t0, 0x10($t9)
    MEM_W(0X10, ctx->r25) = ctx->r8;
    // 0x8005F338: lw          $t6, 0x24($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X24);
    // 0x8005F33C: lw          $a0, 0x10($t6)
    ctx->r4 = MEM_W(ctx->r14, 0X10);
    // 0x8005F340: jal         0x8005F3E4
    ctx->r31 = 0x8005F348u;
    // 0x8005F344: lw          $a1, 0x14($t6)
    ctx->r5 = MEM_W(ctx->r14, 0X14);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005F3E4)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F348u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F348;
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
    // 0x8005F344: lw          $a1, 0x14($t6)
    ctx->r5 = MEM_W(ctx->r14, 0X14);
    after_2:
L_8005F348:
    // 0x8005F348: b           L_8005F3D4
    // 0x8005F34C: nop
    
            goto L_8005F3D4;
    // 0x8005F34C: nop

L_8005F350:
    // 0x8005F350: lw          $t7, 0x24($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X24);
    // 0x8005F354: lw          $t8, 0x0($t7)
    ctx->r24 = MEM_W(ctx->r15, 0X0);
    // 0x8005F358: lw          $t2, 0x4($t7)
    ctx->r10 = MEM_W(ctx->r15, 0X4);
    // 0x8005F35C: sw          $t8, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r24;
    // 0x8005F360: lw          $t3, 0x24($sp)
    ctx->r11 = MEM_W(ctx->r29, 0X24);
    // 0x8005F364: lw          $t4, 0x4($t3)
    ctx->r12 = MEM_W(ctx->r11, 0X4);
    // 0x8005F368: lw          $t5, 0x0($t3)
    ctx->r13 = MEM_W(ctx->r11, 0X0);
    // 0x8005F36C: sw          $t4, 0x4($t5)
    MEM_W(0X4, ctx->r13) = ctx->r12;
    // 0x8005F370: lw          $t0, 0x24($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X24);
    // 0x8005F374: sw          $zero, 0x0($t0)
    MEM_W(0X0, ctx->r8) = 0;
    // 0x8005F378: lw          $t1, 0x24($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X24);
    // 0x8005F37C: sw          $zero, 0x4($t1)
    MEM_W(0X4, ctx->r9) = 0;
    // 0x8005F380: lw          $t9, 0x24($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X24);
    // 0x8005F384: lw          $t6, 0x18($t9)
    ctx->r14 = MEM_W(ctx->r25, 0X18);
    // 0x8005F388: beq         $t6, $zero, L_8005F3A0
    if (ctx->r14 == 0) {
        // 0x8005F38C: nop
    
            goto L_8005F3A0;
    }
    // 0x8005F38C: nop

    // 0x8005F390: or          $a0, $t6, $zero
    ctx->r4 = ctx->r14 | 0;
    // 0x8005F394: lw          $a1, 0x1C($t9)
    ctx->r5 = MEM_W(ctx->r25, 0X1C);
    // 0x8005F398: jal         0x800568C0
    ctx->r31 = 0x8005F3A0u;
    // 0x8005F39C: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800568C0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F3A0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F3A0;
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
    // 0x8005F39C: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
    after_3:
L_8005F3A0:
    // 0x8005F3A0: lw          $t7, 0x24($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X24);
    // 0x8005F3A4: lw          $t8, 0x8($t7)
    ctx->r24 = MEM_W(ctx->r15, 0X8);
    // 0x8005F3A8: lw          $t9, 0xC($t7)
    ctx->r25 = MEM_W(ctx->r15, 0XC);
    // 0x8005F3AC: bne         $t8, $zero, L_8005F3BC
    if (ctx->r24 != 0) {
        // 0x8005F3B0: nop
    
            goto L_8005F3BC;
    }
    // 0x8005F3B0: nop

    // 0x8005F3B4: beq         $t9, $zero, L_8005F288
    if (ctx->r25 == 0) {
        // 0x8005F3B8: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8005F3B4u)
            goto L_8005F288;
    }
    // 0x8005F3B8: nop

L_8005F3BC:
    // 0x8005F3BC: sw          $t8, 0x10($t7)
    MEM_W(0X10, ctx->r15) = ctx->r24;
    // 0x8005F3C0: sw          $t9, 0x14($t7)
    MEM_W(0X14, ctx->r15) = ctx->r25;
    // 0x8005F3C4: jal         0x8005F458
    ctx->r31 = 0x8005F3CCu;
    // 0x8005F3C8: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005F458)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F3CCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F3CC;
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
    // 0x8005F3C8: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    after_4:
L_8005F3CC:
    // 0x8005F3CC: b           L_8005F288
    // 0x8005F3D0: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8005F3CCu)
            goto L_8005F288;
    // 0x8005F3D0: nop

L_8005F3D4:
    // 0x8005F3D4: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8005F3D8: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x8005F3DC: jr          $ra
    {
    gpr jr_target_8005F3DC = ctx->r31;
    // 0x8005F3E0: nop

    uint32_t jr_target_vram_8005F3DC = U32(jr_target_8005F3DC);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005F3DC - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005F3DC = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005F3DC) {
    case 0x8005F288u: goto L_8005F288;
    case 0x8005F2A4u: goto L_8005F2A4;
    case 0x8005F2B0u: goto L_8005F2B0;
    case 0x8005F2B8u: goto L_8005F2B8;
    case 0x8005F310u: goto L_8005F310;
    case 0x8005F348u: goto L_8005F348;
    case 0x8005F350u: goto L_8005F350;
    case 0x8005F3A0u: goto L_8005F3A0;
    case 0x8005F3BCu: goto L_8005F3BC;
    case 0x8005F3CCu: goto L_8005F3CC;
    case 0x8005F3D4u: goto L_8005F3D4;
    default: break;
    }
    if (jr_target_vram_8005F3DC != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005F3DC);
        return;
    }
    return;
    }
    // 0x8005F3E0: nop

;}
RECOMP_FUNC void static_5_8005F3F8(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005F3F8;
L_8005F3E4:
    // 0x8005F3E4: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x8005F3E8: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8005F3EC: sw          $a0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r4;
    // 0x8005F3F0: jal         0x80062A90
    ctx->r31 = 0x8005F3F8u;
    // 0x8005F3F4: sw          $a1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r5;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F3F8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F3F8;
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
    // 0x8005F3F4: sw          $a1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r5;
    after_0:
L_8005F3F8:
    // 0x8005F3F8: jal         0x8005BD00
    ctx->r31 = 0x8005F400u;
    // 0x8005F3FC: sw          $v0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r2;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005BD00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F400u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F400;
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
    // 0x8005F3FC: sw          $v0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r2;
    after_1:
L_8005F400:
    // 0x8005F400: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x8005F404: sw          $v0, 0x38C0($at)
    MEM_W(0X38C0, ctx->r1) = ctx->r2;
    // 0x8005F408: lui         $t6, 0x8010
    ctx->r14 = S32(U32(0X8010) << 16);
    // 0x8005F40C: lw          $t6, 0x38C0($t6)
    ctx->r14 = MEM_W(ctx->r14, 0X38C0);
    // 0x8005F410: lw          $t1, 0x2C($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X2C);
    // 0x8005F414: lw          $t0, 0x28($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X28);
    // 0x8005F418: or          $t9, $t6, $zero
    ctx->r25 = ctx->r14 | 0;
    // 0x8005F41C: addu        $t3, $t9, $t1
    ctx->r11 = ADD32(ctx->r25, ctx->r9);
    // 0x8005F420: addiu       $t8, $zero, 0x0
    ctx->r24 = ADD32(0, 0X0);
    // 0x8005F424: sltu        $at, $t3, $t1
    ctx->r1 = ctx->r11 < ctx->r9 ? 1 : 0;
    // 0x8005F428: addu        $t2, $at, $t8
    ctx->r10 = ADD32(ctx->r1, ctx->r24);
    // 0x8005F42C: addu        $t2, $t2, $t0
    ctx->r10 = ADD32(ctx->r10, ctx->r8);
    // 0x8005F430: sw          $t2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r10;
    // 0x8005F434: sw          $t3, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r11;
    // 0x8005F438: jal         0x800624B0
    ctx->r31 = 0x8005F440u;
    // 0x8005F43C: or          $a0, $t3, $zero
    ctx->r4 = ctx->r11 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800624B0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F440u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F440;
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
    // 0x8005F43C: or          $a0, $t3, $zero
    ctx->r4 = ctx->r11 | 0;
    after_2:
L_8005F440:
    // 0x8005F440: jal         0x80062B00
    ctx->r31 = 0x8005F448u;
    // 0x8005F444: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F448u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F448;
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
    // 0x8005F444: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    after_3:
L_8005F448:
    // 0x8005F448: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8005F44C: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x8005F450: jr          $ra
    {
    gpr jr_target_8005F450 = ctx->r31;
    // 0x8005F454: nop

    uint32_t jr_target_vram_8005F450 = U32(jr_target_8005F450);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005F450 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005F450 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005F450) {
    case 0x8005F3F8u: goto L_8005F3F8;
    case 0x8005F400u: goto L_8005F400;
    case 0x8005F440u: goto L_8005F440;
    case 0x8005F448u: goto L_8005F448;
    default: break;
    }
    if (jr_target_vram_8005F450 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005F450);
        return;
    }
    return;
    }
    // 0x8005F454: nop

;}
RECOMP_FUNC void static_5_8005F400(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005F400;
L_8005F3E4:
    // 0x8005F3E4: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x8005F3E8: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8005F3EC: sw          $a0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r4;
    // 0x8005F3F0: jal         0x80062A90
    ctx->r31 = 0x8005F3F8u;
    // 0x8005F3F4: sw          $a1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r5;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F3F8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F3F8;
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
    // 0x8005F3F4: sw          $a1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r5;
    after_0:
L_8005F3F8:
    // 0x8005F3F8: jal         0x8005BD00
    ctx->r31 = 0x8005F400u;
    // 0x8005F3FC: sw          $v0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r2;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005BD00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F400u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F400;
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
    // 0x8005F3FC: sw          $v0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r2;
    after_1:
L_8005F400:
    // 0x8005F400: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x8005F404: sw          $v0, 0x38C0($at)
    MEM_W(0X38C0, ctx->r1) = ctx->r2;
    // 0x8005F408: lui         $t6, 0x8010
    ctx->r14 = S32(U32(0X8010) << 16);
    // 0x8005F40C: lw          $t6, 0x38C0($t6)
    ctx->r14 = MEM_W(ctx->r14, 0X38C0);
    // 0x8005F410: lw          $t1, 0x2C($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X2C);
    // 0x8005F414: lw          $t0, 0x28($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X28);
    // 0x8005F418: or          $t9, $t6, $zero
    ctx->r25 = ctx->r14 | 0;
    // 0x8005F41C: addu        $t3, $t9, $t1
    ctx->r11 = ADD32(ctx->r25, ctx->r9);
    // 0x8005F420: addiu       $t8, $zero, 0x0
    ctx->r24 = ADD32(0, 0X0);
    // 0x8005F424: sltu        $at, $t3, $t1
    ctx->r1 = ctx->r11 < ctx->r9 ? 1 : 0;
    // 0x8005F428: addu        $t2, $at, $t8
    ctx->r10 = ADD32(ctx->r1, ctx->r24);
    // 0x8005F42C: addu        $t2, $t2, $t0
    ctx->r10 = ADD32(ctx->r10, ctx->r8);
    // 0x8005F430: sw          $t2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r10;
    // 0x8005F434: sw          $t3, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r11;
    // 0x8005F438: jal         0x800624B0
    ctx->r31 = 0x8005F440u;
    // 0x8005F43C: or          $a0, $t3, $zero
    ctx->r4 = ctx->r11 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800624B0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F440u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F440;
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
    // 0x8005F43C: or          $a0, $t3, $zero
    ctx->r4 = ctx->r11 | 0;
    after_2:
L_8005F440:
    // 0x8005F440: jal         0x80062B00
    ctx->r31 = 0x8005F448u;
    // 0x8005F444: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F448u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F448;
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
    // 0x8005F444: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    after_3:
L_8005F448:
    // 0x8005F448: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8005F44C: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x8005F450: jr          $ra
    {
    gpr jr_target_8005F450 = ctx->r31;
    // 0x8005F454: nop

    uint32_t jr_target_vram_8005F450 = U32(jr_target_8005F450);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005F450 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005F450 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005F450) {
    case 0x8005F3F8u: goto L_8005F3F8;
    case 0x8005F400u: goto L_8005F400;
    case 0x8005F440u: goto L_8005F440;
    case 0x8005F448u: goto L_8005F448;
    default: break;
    }
    if (jr_target_vram_8005F450 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005F450);
        return;
    }
    return;
    }
    // 0x8005F454: nop

;}
RECOMP_FUNC void static_5_8005F440(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005F440;
L_8005F3E4:
    // 0x8005F3E4: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x8005F3E8: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8005F3EC: sw          $a0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r4;
    // 0x8005F3F0: jal         0x80062A90
    ctx->r31 = 0x8005F3F8u;
    // 0x8005F3F4: sw          $a1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r5;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F3F8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F3F8;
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
    // 0x8005F3F4: sw          $a1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r5;
    after_0:
L_8005F3F8:
    // 0x8005F3F8: jal         0x8005BD00
    ctx->r31 = 0x8005F400u;
    // 0x8005F3FC: sw          $v0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r2;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005BD00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F400u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F400;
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
    // 0x8005F3FC: sw          $v0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r2;
    after_1:
L_8005F400:
    // 0x8005F400: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x8005F404: sw          $v0, 0x38C0($at)
    MEM_W(0X38C0, ctx->r1) = ctx->r2;
    // 0x8005F408: lui         $t6, 0x8010
    ctx->r14 = S32(U32(0X8010) << 16);
    // 0x8005F40C: lw          $t6, 0x38C0($t6)
    ctx->r14 = MEM_W(ctx->r14, 0X38C0);
    // 0x8005F410: lw          $t1, 0x2C($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X2C);
    // 0x8005F414: lw          $t0, 0x28($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X28);
    // 0x8005F418: or          $t9, $t6, $zero
    ctx->r25 = ctx->r14 | 0;
    // 0x8005F41C: addu        $t3, $t9, $t1
    ctx->r11 = ADD32(ctx->r25, ctx->r9);
    // 0x8005F420: addiu       $t8, $zero, 0x0
    ctx->r24 = ADD32(0, 0X0);
    // 0x8005F424: sltu        $at, $t3, $t1
    ctx->r1 = ctx->r11 < ctx->r9 ? 1 : 0;
    // 0x8005F428: addu        $t2, $at, $t8
    ctx->r10 = ADD32(ctx->r1, ctx->r24);
    // 0x8005F42C: addu        $t2, $t2, $t0
    ctx->r10 = ADD32(ctx->r10, ctx->r8);
    // 0x8005F430: sw          $t2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r10;
    // 0x8005F434: sw          $t3, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r11;
    // 0x8005F438: jal         0x800624B0
    ctx->r31 = 0x8005F440u;
    // 0x8005F43C: or          $a0, $t3, $zero
    ctx->r4 = ctx->r11 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800624B0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F440u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F440;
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
    // 0x8005F43C: or          $a0, $t3, $zero
    ctx->r4 = ctx->r11 | 0;
    after_2:
L_8005F440:
    // 0x8005F440: jal         0x80062B00
    ctx->r31 = 0x8005F448u;
    // 0x8005F444: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F448u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F448;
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
    // 0x8005F444: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    after_3:
L_8005F448:
    // 0x8005F448: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8005F44C: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x8005F450: jr          $ra
    {
    gpr jr_target_8005F450 = ctx->r31;
    // 0x8005F454: nop

    uint32_t jr_target_vram_8005F450 = U32(jr_target_8005F450);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005F450 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005F450 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005F450) {
    case 0x8005F3F8u: goto L_8005F3F8;
    case 0x8005F400u: goto L_8005F400;
    case 0x8005F440u: goto L_8005F440;
    case 0x8005F448u: goto L_8005F448;
    default: break;
    }
    if (jr_target_vram_8005F450 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005F450);
        return;
    }
    return;
    }
    // 0x8005F454: nop

;}
RECOMP_FUNC void static_5_8005F448(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005F448;
L_8005F3E4:
    // 0x8005F3E4: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x8005F3E8: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8005F3EC: sw          $a0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r4;
    // 0x8005F3F0: jal         0x80062A90
    ctx->r31 = 0x8005F3F8u;
    // 0x8005F3F4: sw          $a1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r5;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F3F8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F3F8;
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
    // 0x8005F3F4: sw          $a1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r5;
    after_0:
L_8005F3F8:
    // 0x8005F3F8: jal         0x8005BD00
    ctx->r31 = 0x8005F400u;
    // 0x8005F3FC: sw          $v0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r2;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005BD00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F400u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F400;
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
    // 0x8005F3FC: sw          $v0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r2;
    after_1:
L_8005F400:
    // 0x8005F400: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x8005F404: sw          $v0, 0x38C0($at)
    MEM_W(0X38C0, ctx->r1) = ctx->r2;
    // 0x8005F408: lui         $t6, 0x8010
    ctx->r14 = S32(U32(0X8010) << 16);
    // 0x8005F40C: lw          $t6, 0x38C0($t6)
    ctx->r14 = MEM_W(ctx->r14, 0X38C0);
    // 0x8005F410: lw          $t1, 0x2C($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X2C);
    // 0x8005F414: lw          $t0, 0x28($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X28);
    // 0x8005F418: or          $t9, $t6, $zero
    ctx->r25 = ctx->r14 | 0;
    // 0x8005F41C: addu        $t3, $t9, $t1
    ctx->r11 = ADD32(ctx->r25, ctx->r9);
    // 0x8005F420: addiu       $t8, $zero, 0x0
    ctx->r24 = ADD32(0, 0X0);
    // 0x8005F424: sltu        $at, $t3, $t1
    ctx->r1 = ctx->r11 < ctx->r9 ? 1 : 0;
    // 0x8005F428: addu        $t2, $at, $t8
    ctx->r10 = ADD32(ctx->r1, ctx->r24);
    // 0x8005F42C: addu        $t2, $t2, $t0
    ctx->r10 = ADD32(ctx->r10, ctx->r8);
    // 0x8005F430: sw          $t2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r10;
    // 0x8005F434: sw          $t3, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r11;
    // 0x8005F438: jal         0x800624B0
    ctx->r31 = 0x8005F440u;
    // 0x8005F43C: or          $a0, $t3, $zero
    ctx->r4 = ctx->r11 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x800624B0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F440u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F440;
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
    // 0x8005F43C: or          $a0, $t3, $zero
    ctx->r4 = ctx->r11 | 0;
    after_2:
L_8005F440:
    // 0x8005F440: jal         0x80062B00
    ctx->r31 = 0x8005F448u;
    // 0x8005F444: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F448u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F448;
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
    // 0x8005F444: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    after_3:
L_8005F448:
    // 0x8005F448: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8005F44C: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x8005F450: jr          $ra
    {
    gpr jr_target_8005F450 = ctx->r31;
    // 0x8005F454: nop

    uint32_t jr_target_vram_8005F450 = U32(jr_target_8005F450);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005F450 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005F450 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005F450) {
    case 0x8005F3F8u: goto L_8005F3F8;
    case 0x8005F400u: goto L_8005F400;
    case 0x8005F440u: goto L_8005F440;
    case 0x8005F448u: goto L_8005F448;
    default: break;
    }
    if (jr_target_vram_8005F450 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005F450);
        return;
    }
    return;
    }
    // 0x8005F454: nop

;}
RECOMP_FUNC void static_5_8005F468(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005F468;
L_8005F458:
    // 0x8005F458: addiu       $sp, $sp, -0x38
    ctx->r29 = ADD32(ctx->r29, -0X38);
    // 0x8005F45C: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8005F460: jal         0x80062A90
    ctx->r31 = 0x8005F468u;
    // 0x8005F464: sw          $a0, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F468u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F468;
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
    // 0x8005F464: sw          $a0, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r4;
    after_0:
L_8005F468:
    // 0x8005F468: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x8005F46C: lw          $t6, -0x5650($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X5650);
    // 0x8005F470: sw          $v0, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r2;
    // 0x8005F474: lw          $t8, 0x38($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X38);
    // 0x8005F478: lw          $t7, 0x0($t6)
    ctx->r15 = MEM_W(ctx->r14, 0X0);
    // 0x8005F47C: sw          $t7, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r15;
    // 0x8005F480: lw          $t1, 0x14($t8)
    ctx->r9 = MEM_W(ctx->r24, 0X14);
    // 0x8005F484: lw          $t0, 0x10($t8)
    ctx->r8 = MEM_W(ctx->r24, 0X10);
    // 0x8005F488: sw          $t1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r9;
    // 0x8005F48C: beq         $t7, $t6, L_8005F534
    if (ctx->r15 == ctx->r14) {
        // 0x8005F490: sw          $t0, 0x28($sp)
        MEM_W(0X28, ctx->r29) = ctx->r8;
            goto L_8005F534;
    }
    // 0x8005F490: sw          $t0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r8;
    // 0x8005F494: lw          $t2, 0x10($t7)
    ctx->r10 = MEM_W(ctx->r15, 0X10);
    // 0x8005F498: lw          $t3, 0x14($t7)
    ctx->r11 = MEM_W(ctx->r15, 0X14);
    // 0x8005F49C: sltu        $at, $t0, $t2
    ctx->r1 = ctx->r8 < ctx->r10 ? 1 : 0;
    // 0x8005F4A0: bne         $at, $zero, L_8005F534
    if (ctx->r1 != 0) {
        // 0x8005F4A4: sltu        $at, $t2, $t0
        ctx->r1 = ctx->r10 < ctx->r8 ? 1 : 0;
            goto L_8005F534;
    }
    // 0x8005F4A4: sltu        $at, $t2, $t0
    ctx->r1 = ctx->r10 < ctx->r8 ? 1 : 0;
    // 0x8005F4A8: bne         $at, $zero, L_8005F4B8
    if (ctx->r1 != 0) {
        // 0x8005F4AC: sltu        $at, $t3, $t1
        ctx->r1 = ctx->r11 < ctx->r9 ? 1 : 0;
            goto L_8005F4B8;
    }
    // 0x8005F4AC: sltu        $at, $t3, $t1
    ctx->r1 = ctx->r11 < ctx->r9 ? 1 : 0;
    // 0x8005F4B0: beq         $at, $zero, L_8005F534
    if (ctx->r1 == 0) {
        // 0x8005F4B4: nop
    
            goto L_8005F534;
    }
    // 0x8005F4B4: nop

L_8005F4B8:
    // 0x8005F4B8: addiu       $t9, $sp, 0x28
    ctx->r25 = ADD32(ctx->r29, 0X28);
    // 0x8005F4BC: lw          $t8, 0x34($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X34);
    // 0x8005F4C0: sw          $t9, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r25;
    // 0x8005F4C4: lw          $t5, 0x4($t9)
    ctx->r13 = MEM_W(ctx->r25, 0X4);
    // 0x8005F4C8: lw          $t4, 0x0($t9)
    ctx->r12 = MEM_W(ctx->r25, 0X0);
    // 0x8005F4CC: lw          $t7, 0x14($t8)
    ctx->r15 = MEM_W(ctx->r24, 0X14);
    // 0x8005F4D0: lw          $t6, 0x10($t8)
    ctx->r14 = MEM_W(ctx->r24, 0X10);
    // 0x8005F4D4: lui         $t8, 0x8008
    ctx->r24 = S32(U32(0X8008) << 16);
    // 0x8005F4D8: sltu        $at, $t5, $t7
    ctx->r1 = ctx->r13 < ctx->r15 ? 1 : 0;
    // 0x8005F4DC: subu        $t0, $t4, $t6
    ctx->r8 = SUB32(ctx->r12, ctx->r14);
    // 0x8005F4E0: subu        $t0, $t0, $at
    ctx->r8 = SUB32(ctx->r8, ctx->r1);
    // 0x8005F4E4: subu        $t1, $t5, $t7
    ctx->r9 = SUB32(ctx->r13, ctx->r15);
    // 0x8005F4E8: sw          $t1, 0x4($t9)
    MEM_W(0X4, ctx->r25) = ctx->r9;
    // 0x8005F4EC: sw          $t0, 0x0($t9)
    MEM_W(0X0, ctx->r25) = ctx->r8;
    // 0x8005F4F0: lw          $t2, 0x34($sp)
    ctx->r10 = MEM_W(ctx->r29, 0X34);
    // 0x8005F4F4: lw          $t8, -0x5650($t8)
    ctx->r24 = MEM_W(ctx->r24, -0X5650);
    // 0x8005F4F8: lw          $t3, 0x0($t2)
    ctx->r11 = MEM_W(ctx->r10, 0X0);
    // 0x8005F4FC: beq         $t3, $t8, L_8005F534
    if (ctx->r11 == ctx->r24) {
        // 0x8005F500: sw          $t3, 0x34($sp)
        MEM_W(0X34, ctx->r29) = ctx->r11;
            goto L_8005F534;
    }
    // 0x8005F500: sw          $t3, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r11;
    // 0x8005F504: lw          $t4, 0x28($sp)
    ctx->r12 = MEM_W(ctx->r29, 0X28);
    // 0x8005F508: lw          $t6, 0x10($t3)
    ctx->r14 = MEM_W(ctx->r11, 0X10);
    // 0x8005F50C: lw          $t5, 0x2C($sp)
    ctx->r13 = MEM_W(ctx->r29, 0X2C);
    // 0x8005F510: lw          $t7, 0x14($t3)
    ctx->r15 = MEM_W(ctx->r11, 0X14);
    // 0x8005F514: sltu        $at, $t6, $t4
    ctx->r1 = ctx->r14 < ctx->r12 ? 1 : 0;
    // 0x8005F518: bne         $at, $zero, L_8005F4B8
    if (ctx->r1 != 0) {
        // 0x8005F51C: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8005F518u)
            goto L_8005F4B8;
    }
    // 0x8005F51C: nop

    // 0x8005F520: sltu        $at, $t4, $t6
    ctx->r1 = ctx->r12 < ctx->r14 ? 1 : 0;
    // 0x8005F524: bne         $at, $zero, L_8005F534
    if (ctx->r1 != 0) {
        // 0x8005F528: sltu        $at, $t7, $t5
        ctx->r1 = ctx->r15 < ctx->r13 ? 1 : 0;
            goto L_8005F534;
    }
    // 0x8005F528: sltu        $at, $t7, $t5
    ctx->r1 = ctx->r15 < ctx->r13 ? 1 : 0;
    // 0x8005F52C: bne         $at, $zero, L_8005F4B8
    if (ctx->r1 != 0) {
        // 0x8005F530: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8005F52Cu)
            goto L_8005F4B8;
    }
    // 0x8005F530: nop

L_8005F534:
    // 0x8005F534: lw          $t9, 0x38($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X38);
    // 0x8005F538: lw          $t0, 0x28($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X28);
    // 0x8005F53C: lw          $t1, 0x2C($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X2C);
    // 0x8005F540: lui         $t8, 0x8008
    ctx->r24 = S32(U32(0X8008) << 16);
    // 0x8005F544: sw          $t0, 0x10($t9)
    MEM_W(0X10, ctx->r25) = ctx->r8;
    // 0x8005F548: sw          $t1, 0x14($t9)
    MEM_W(0X14, ctx->r25) = ctx->r9;
    // 0x8005F54C: lw          $t8, -0x5650($t8)
    ctx->r24 = MEM_W(ctx->r24, -0X5650);
    // 0x8005F550: lw          $t2, 0x34($sp)
    ctx->r10 = MEM_W(ctx->r29, 0X34);
    // 0x8005F554: beq         $t2, $t8, L_8005F58C
    if (ctx->r10 == ctx->r24) {
        // 0x8005F558: nop
    
            goto L_8005F58C;
    }
    // 0x8005F558: nop

    // 0x8005F55C: addiu       $t3, $t2, 0x10
    ctx->r11 = ADD32(ctx->r10, 0X10);
    // 0x8005F560: sw          $t3, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r11;
    // 0x8005F564: lw          $t5, 0x14($t2)
    ctx->r13 = MEM_W(ctx->r10, 0X14);
    // 0x8005F568: lw          $t4, 0x10($t2)
    ctx->r12 = MEM_W(ctx->r10, 0X10);
    // 0x8005F56C: lw          $t6, 0x28($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X28);
    // 0x8005F570: lw          $t7, 0x2C($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X2C);
    // 0x8005F574: subu        $t0, $t4, $t6
    ctx->r8 = SUB32(ctx->r12, ctx->r14);
    // 0x8005F578: sltu        $at, $t5, $t7
    ctx->r1 = ctx->r13 < ctx->r15 ? 1 : 0;
    // 0x8005F57C: subu        $t0, $t0, $at
    ctx->r8 = SUB32(ctx->r8, ctx->r1);
    // 0x8005F580: subu        $t1, $t5, $t7
    ctx->r9 = SUB32(ctx->r13, ctx->r15);
    // 0x8005F584: sw          $t1, 0x14($t2)
    MEM_W(0X14, ctx->r10) = ctx->r9;
    // 0x8005F588: sw          $t0, 0x10($t2)
    MEM_W(0X10, ctx->r10) = ctx->r8;
L_8005F58C:
    // 0x8005F58C: lw          $t9, 0x34($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X34);
    // 0x8005F590: lw          $t8, 0x38($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X38);
    // 0x8005F594: sw          $t9, 0x0($t8)
    MEM_W(0X0, ctx->r24) = ctx->r25;
    // 0x8005F598: lw          $t3, 0x34($sp)
    ctx->r11 = MEM_W(ctx->r29, 0X34);
    // 0x8005F59C: lw          $t5, 0x38($sp)
    ctx->r13 = MEM_W(ctx->r29, 0X38);
    // 0x8005F5A0: lw          $t4, 0x4($t3)
    ctx->r12 = MEM_W(ctx->r11, 0X4);
    // 0x8005F5A4: sw          $t4, 0x4($t5)
    MEM_W(0X4, ctx->r13) = ctx->r12;
    // 0x8005F5A8: lw          $t7, 0x34($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X34);
    // 0x8005F5AC: lw          $t6, 0x38($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X38);
    // 0x8005F5B0: lw          $t0, 0x4($t7)
    ctx->r8 = MEM_W(ctx->r15, 0X4);
    // 0x8005F5B4: sw          $t6, 0x0($t0)
    MEM_W(0X0, ctx->r8) = ctx->r14;
    // 0x8005F5B8: lw          $t2, 0x34($sp)
    ctx->r10 = MEM_W(ctx->r29, 0X34);
    // 0x8005F5BC: lw          $t1, 0x38($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X38);
    // 0x8005F5C0: sw          $t1, 0x4($t2)
    MEM_W(0X4, ctx->r10) = ctx->r9;
    // 0x8005F5C4: jal         0x80062B00
    ctx->r31 = 0x8005F5CCu;
    // 0x8005F5C8: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F5CCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F5CC;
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
    // 0x8005F5C8: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    after_1:
L_8005F5CC:
    // 0x8005F5CC: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8005F5D0: lw          $v0, 0x28($sp)
    ctx->r2 = MEM_W(ctx->r29, 0X28);
    // 0x8005F5D4: lw          $v1, 0x2C($sp)
    ctx->r3 = MEM_W(ctx->r29, 0X2C);
    // 0x8005F5D8: jr          $ra
    {
    gpr jr_target_8005F5D8 = ctx->r31;
    // 0x8005F5DC: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
    uint32_t jr_target_vram_8005F5D8 = U32(jr_target_8005F5D8);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005F5D8 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005F5D8 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005F5D8) {
    case 0x8005F468u: goto L_8005F468;
    case 0x8005F4B8u: goto L_8005F4B8;
    case 0x8005F534u: goto L_8005F534;
    case 0x8005F58Cu: goto L_8005F58C;
    case 0x8005F5CCu: goto L_8005F5CC;
    default: break;
    }
    if (jr_target_vram_8005F5D8 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005F5D8);
        return;
    }
    return;
    }
    // 0x8005F5DC: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
;}
RECOMP_FUNC void static_5_8005F5CC(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8005F5CC;
L_8005F458:
    // 0x8005F458: addiu       $sp, $sp, -0x38
    ctx->r29 = ADD32(ctx->r29, -0X38);
    // 0x8005F45C: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8005F460: jal         0x80062A90
    ctx->r31 = 0x8005F468u;
    // 0x8005F464: sw          $a0, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F468u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F468;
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
    // 0x8005F464: sw          $a0, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r4;
    after_0:
L_8005F468:
    // 0x8005F468: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x8005F46C: lw          $t6, -0x5650($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X5650);
    // 0x8005F470: sw          $v0, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r2;
    // 0x8005F474: lw          $t8, 0x38($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X38);
    // 0x8005F478: lw          $t7, 0x0($t6)
    ctx->r15 = MEM_W(ctx->r14, 0X0);
    // 0x8005F47C: sw          $t7, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r15;
    // 0x8005F480: lw          $t1, 0x14($t8)
    ctx->r9 = MEM_W(ctx->r24, 0X14);
    // 0x8005F484: lw          $t0, 0x10($t8)
    ctx->r8 = MEM_W(ctx->r24, 0X10);
    // 0x8005F488: sw          $t1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r9;
    // 0x8005F48C: beq         $t7, $t6, L_8005F534
    if (ctx->r15 == ctx->r14) {
        // 0x8005F490: sw          $t0, 0x28($sp)
        MEM_W(0X28, ctx->r29) = ctx->r8;
            goto L_8005F534;
    }
    // 0x8005F490: sw          $t0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r8;
    // 0x8005F494: lw          $t2, 0x10($t7)
    ctx->r10 = MEM_W(ctx->r15, 0X10);
    // 0x8005F498: lw          $t3, 0x14($t7)
    ctx->r11 = MEM_W(ctx->r15, 0X14);
    // 0x8005F49C: sltu        $at, $t0, $t2
    ctx->r1 = ctx->r8 < ctx->r10 ? 1 : 0;
    // 0x8005F4A0: bne         $at, $zero, L_8005F534
    if (ctx->r1 != 0) {
        // 0x8005F4A4: sltu        $at, $t2, $t0
        ctx->r1 = ctx->r10 < ctx->r8 ? 1 : 0;
            goto L_8005F534;
    }
    // 0x8005F4A4: sltu        $at, $t2, $t0
    ctx->r1 = ctx->r10 < ctx->r8 ? 1 : 0;
    // 0x8005F4A8: bne         $at, $zero, L_8005F4B8
    if (ctx->r1 != 0) {
        // 0x8005F4AC: sltu        $at, $t3, $t1
        ctx->r1 = ctx->r11 < ctx->r9 ? 1 : 0;
            goto L_8005F4B8;
    }
    // 0x8005F4AC: sltu        $at, $t3, $t1
    ctx->r1 = ctx->r11 < ctx->r9 ? 1 : 0;
    // 0x8005F4B0: beq         $at, $zero, L_8005F534
    if (ctx->r1 == 0) {
        // 0x8005F4B4: nop
    
            goto L_8005F534;
    }
    // 0x8005F4B4: nop

L_8005F4B8:
    // 0x8005F4B8: addiu       $t9, $sp, 0x28
    ctx->r25 = ADD32(ctx->r29, 0X28);
    // 0x8005F4BC: lw          $t8, 0x34($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X34);
    // 0x8005F4C0: sw          $t9, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r25;
    // 0x8005F4C4: lw          $t5, 0x4($t9)
    ctx->r13 = MEM_W(ctx->r25, 0X4);
    // 0x8005F4C8: lw          $t4, 0x0($t9)
    ctx->r12 = MEM_W(ctx->r25, 0X0);
    // 0x8005F4CC: lw          $t7, 0x14($t8)
    ctx->r15 = MEM_W(ctx->r24, 0X14);
    // 0x8005F4D0: lw          $t6, 0x10($t8)
    ctx->r14 = MEM_W(ctx->r24, 0X10);
    // 0x8005F4D4: lui         $t8, 0x8008
    ctx->r24 = S32(U32(0X8008) << 16);
    // 0x8005F4D8: sltu        $at, $t5, $t7
    ctx->r1 = ctx->r13 < ctx->r15 ? 1 : 0;
    // 0x8005F4DC: subu        $t0, $t4, $t6
    ctx->r8 = SUB32(ctx->r12, ctx->r14);
    // 0x8005F4E0: subu        $t0, $t0, $at
    ctx->r8 = SUB32(ctx->r8, ctx->r1);
    // 0x8005F4E4: subu        $t1, $t5, $t7
    ctx->r9 = SUB32(ctx->r13, ctx->r15);
    // 0x8005F4E8: sw          $t1, 0x4($t9)
    MEM_W(0X4, ctx->r25) = ctx->r9;
    // 0x8005F4EC: sw          $t0, 0x0($t9)
    MEM_W(0X0, ctx->r25) = ctx->r8;
    // 0x8005F4F0: lw          $t2, 0x34($sp)
    ctx->r10 = MEM_W(ctx->r29, 0X34);
    // 0x8005F4F4: lw          $t8, -0x5650($t8)
    ctx->r24 = MEM_W(ctx->r24, -0X5650);
    // 0x8005F4F8: lw          $t3, 0x0($t2)
    ctx->r11 = MEM_W(ctx->r10, 0X0);
    // 0x8005F4FC: beq         $t3, $t8, L_8005F534
    if (ctx->r11 == ctx->r24) {
        // 0x8005F500: sw          $t3, 0x34($sp)
        MEM_W(0X34, ctx->r29) = ctx->r11;
            goto L_8005F534;
    }
    // 0x8005F500: sw          $t3, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r11;
    // 0x8005F504: lw          $t4, 0x28($sp)
    ctx->r12 = MEM_W(ctx->r29, 0X28);
    // 0x8005F508: lw          $t6, 0x10($t3)
    ctx->r14 = MEM_W(ctx->r11, 0X10);
    // 0x8005F50C: lw          $t5, 0x2C($sp)
    ctx->r13 = MEM_W(ctx->r29, 0X2C);
    // 0x8005F510: lw          $t7, 0x14($t3)
    ctx->r15 = MEM_W(ctx->r11, 0X14);
    // 0x8005F514: sltu        $at, $t6, $t4
    ctx->r1 = ctx->r14 < ctx->r12 ? 1 : 0;
    // 0x8005F518: bne         $at, $zero, L_8005F4B8
    if (ctx->r1 != 0) {
        // 0x8005F51C: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8005F518u)
            goto L_8005F4B8;
    }
    // 0x8005F51C: nop

    // 0x8005F520: sltu        $at, $t4, $t6
    ctx->r1 = ctx->r12 < ctx->r14 ? 1 : 0;
    // 0x8005F524: bne         $at, $zero, L_8005F534
    if (ctx->r1 != 0) {
        // 0x8005F528: sltu        $at, $t7, $t5
        ctx->r1 = ctx->r15 < ctx->r13 ? 1 : 0;
            goto L_8005F534;
    }
    // 0x8005F528: sltu        $at, $t7, $t5
    ctx->r1 = ctx->r15 < ctx->r13 ? 1 : 0;
    // 0x8005F52C: bne         $at, $zero, L_8005F4B8
    if (ctx->r1 != 0) {
        // 0x8005F530: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8005F52Cu)
            goto L_8005F4B8;
    }
    // 0x8005F530: nop

L_8005F534:
    // 0x8005F534: lw          $t9, 0x38($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X38);
    // 0x8005F538: lw          $t0, 0x28($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X28);
    // 0x8005F53C: lw          $t1, 0x2C($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X2C);
    // 0x8005F540: lui         $t8, 0x8008
    ctx->r24 = S32(U32(0X8008) << 16);
    // 0x8005F544: sw          $t0, 0x10($t9)
    MEM_W(0X10, ctx->r25) = ctx->r8;
    // 0x8005F548: sw          $t1, 0x14($t9)
    MEM_W(0X14, ctx->r25) = ctx->r9;
    // 0x8005F54C: lw          $t8, -0x5650($t8)
    ctx->r24 = MEM_W(ctx->r24, -0X5650);
    // 0x8005F550: lw          $t2, 0x34($sp)
    ctx->r10 = MEM_W(ctx->r29, 0X34);
    // 0x8005F554: beq         $t2, $t8, L_8005F58C
    if (ctx->r10 == ctx->r24) {
        // 0x8005F558: nop
    
            goto L_8005F58C;
    }
    // 0x8005F558: nop

    // 0x8005F55C: addiu       $t3, $t2, 0x10
    ctx->r11 = ADD32(ctx->r10, 0X10);
    // 0x8005F560: sw          $t3, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r11;
    // 0x8005F564: lw          $t5, 0x14($t2)
    ctx->r13 = MEM_W(ctx->r10, 0X14);
    // 0x8005F568: lw          $t4, 0x10($t2)
    ctx->r12 = MEM_W(ctx->r10, 0X10);
    // 0x8005F56C: lw          $t6, 0x28($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X28);
    // 0x8005F570: lw          $t7, 0x2C($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X2C);
    // 0x8005F574: subu        $t0, $t4, $t6
    ctx->r8 = SUB32(ctx->r12, ctx->r14);
    // 0x8005F578: sltu        $at, $t5, $t7
    ctx->r1 = ctx->r13 < ctx->r15 ? 1 : 0;
    // 0x8005F57C: subu        $t0, $t0, $at
    ctx->r8 = SUB32(ctx->r8, ctx->r1);
    // 0x8005F580: subu        $t1, $t5, $t7
    ctx->r9 = SUB32(ctx->r13, ctx->r15);
    // 0x8005F584: sw          $t1, 0x14($t2)
    MEM_W(0X14, ctx->r10) = ctx->r9;
    // 0x8005F588: sw          $t0, 0x10($t2)
    MEM_W(0X10, ctx->r10) = ctx->r8;
L_8005F58C:
    // 0x8005F58C: lw          $t9, 0x34($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X34);
    // 0x8005F590: lw          $t8, 0x38($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X38);
    // 0x8005F594: sw          $t9, 0x0($t8)
    MEM_W(0X0, ctx->r24) = ctx->r25;
    // 0x8005F598: lw          $t3, 0x34($sp)
    ctx->r11 = MEM_W(ctx->r29, 0X34);
    // 0x8005F59C: lw          $t5, 0x38($sp)
    ctx->r13 = MEM_W(ctx->r29, 0X38);
    // 0x8005F5A0: lw          $t4, 0x4($t3)
    ctx->r12 = MEM_W(ctx->r11, 0X4);
    // 0x8005F5A4: sw          $t4, 0x4($t5)
    MEM_W(0X4, ctx->r13) = ctx->r12;
    // 0x8005F5A8: lw          $t7, 0x34($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X34);
    // 0x8005F5AC: lw          $t6, 0x38($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X38);
    // 0x8005F5B0: lw          $t0, 0x4($t7)
    ctx->r8 = MEM_W(ctx->r15, 0X4);
    // 0x8005F5B4: sw          $t6, 0x0($t0)
    MEM_W(0X0, ctx->r8) = ctx->r14;
    // 0x8005F5B8: lw          $t2, 0x34($sp)
    ctx->r10 = MEM_W(ctx->r29, 0X34);
    // 0x8005F5BC: lw          $t1, 0x38($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X38);
    // 0x8005F5C0: sw          $t1, 0x4($t2)
    MEM_W(0X4, ctx->r10) = ctx->r9;
    // 0x8005F5C4: jal         0x80062B00
    ctx->r31 = 0x8005F5CCu;
    // 0x8005F5C8: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8005F5CCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8005F5CC;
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
    // 0x8005F5C8: lw          $a0, 0x24($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X24);
    after_1:
L_8005F5CC:
    // 0x8005F5CC: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8005F5D0: lw          $v0, 0x28($sp)
    ctx->r2 = MEM_W(ctx->r29, 0X28);
    // 0x8005F5D4: lw          $v1, 0x2C($sp)
    ctx->r3 = MEM_W(ctx->r29, 0X2C);
    // 0x8005F5D8: jr          $ra
    {
    gpr jr_target_8005F5D8 = ctx->r31;
    // 0x8005F5DC: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
    uint32_t jr_target_vram_8005F5D8 = U32(jr_target_8005F5D8);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005F5D8 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005F5D8 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005F5D8) {
    case 0x8005F468u: goto L_8005F468;
    case 0x8005F4B8u: goto L_8005F4B8;
    case 0x8005F534u: goto L_8005F534;
    case 0x8005F58Cu: goto L_8005F58C;
    case 0x8005F5CCu: goto L_8005F5CC;
    default: break;
    }
    if (jr_target_vram_8005F5D8 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005F5D8);
        return;
    }
    return;
    }
    // 0x8005F5DC: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
;}
RECOMP_FUNC void static_5_8005FB90(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8005FB90:
    // 0x8005FB90: lw          $t6, 0x44($a0)
    ctx->r14 = MEM_W(ctx->r4, 0X44);
    // 0x8005FB94: mtc1        $a1, $f4
    ctx->f4.u32l = ctx->r5;
    // 0x8005FB98: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x8005FB9C: mtc1        $t6, $f8
    ctx->f8.u32l = ctx->r14;
    // 0x8005FBA0: cvt.s.w     $f6, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    ctx->f6.fl = CVT_S_W(ctx->f4.u32l);
    // 0x8005FBA4: ldc1        $f4, -0x1B50($at)
    CHECK_FR(ctx, 4);
    ctx->f4.u64 = LD(ctx->r1, -0X1B50);
    // 0x8005FBA8: lui         $at, 0x3FE0
    ctx->r1 = S32(U32(0X3FE0) << 16);
    // 0x8005FBAC: mtc1        $at, $f7
    ctx->f_odd[(7 - 1) * 2] = ctx->r1;
    // 0x8005FBB0: cvt.s.w     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    ctx->f10.fl = CVT_S_W(ctx->f8.u32l);
    // 0x8005FBB4: mul.s       $f16, $f6, $f10
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f16.fl = MUL_S(ctx->f6.fl, ctx->f10.fl);
    // 0x8005FBB8: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x8005FBBC: cvt.d.s     $f18, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f16.fl); 
    ctx->f18.d = CVT_D_S(ctx->f16.fl);
    // 0x8005FBC0: div.d       $f8, $f18, $f4
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f18.d); NAN_CHECK(ctx->f4.d); 
    ctx->f8.d = DIV_D(ctx->f18.d, ctx->f4.d);
    // 0x8005FBC4: add.d       $f10, $f8, $f6
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f8.d); NAN_CHECK(ctx->f6.d); 
    ctx->f10.d = ctx->f8.d + ctx->f6.d;
    // 0x8005FBC8: cvt.s.d     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.d); 
    ctx->f0.fl = CVT_S_D(ctx->f10.d);
    // 0x8005FBCC: trunc.w.s   $f16, $f0
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    ctx->f16.u32l = TRUNC_W_S(ctx->f0.fl);
    // 0x8005FBD0: mfc1        $v0, $f16
    ctx->r2 = (int32_t)ctx->f16.u32l;
    // 0x8005FBD4: jr          $ra
    {
    gpr jr_target_8005FBD4 = ctx->r31;
    // 0x8005FBD8: nop

    uint32_t jr_target_vram_8005FBD4 = U32(jr_target_8005FBD4);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005FBD4 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005FBD4 = 0x80000400u + jr_section_offset;
    }
    }
    if (jr_target_vram_8005FBD4 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005FBD4);
        return;
    }
    return;
    }
    // 0x8005FBD8: nop

;}
RECOMP_FUNC void static_5_8005FC04(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8005FC04:
    // 0x8005FC04: sw          $zero, 0x0($a1)
    MEM_W(0X0, ctx->r5) = 0;
    // 0x8005FC08: lw          $v1, 0x0($a0)
    ctx->r3 = MEM_W(ctx->r4, 0X0);
    // 0x8005FC0C: lui         $v0, 0x7FFF
    ctx->r2 = S32(U32(0X7FFF) << 16);
    // 0x8005FC10: ori         $v0, $v0, 0xFFFF
    ctx->r2 = ctx->r2 | 0XFFFF;
    // 0x8005FC14: beql        $v1, $zero, L_8005FC54
    if (ctx->r3 == 0) {
        // 0x8005FC18: lw          $t9, 0x0($a1)
        ctx->r25 = MEM_W(ctx->r5, 0X0);
            goto L_8005FC54;
    }
    goto skip_0;
    // 0x8005FC18: lw          $t9, 0x0($a1)
    ctx->r25 = MEM_W(ctx->r5, 0X0);
    skip_0:
    // 0x8005FC1C: lw          $a2, 0x20($a0)
    ctx->r6 = MEM_W(ctx->r4, 0X20);
    // 0x8005FC20: lw          $t6, 0x10($v1)
    ctx->r14 = MEM_W(ctx->r3, 0X10);
L_8005FC24:
    // 0x8005FC24: subu        $t7, $t6, $a2
    ctx->r15 = SUB32(ctx->r14, ctx->r6);
    // 0x8005FC28: slt         $at, $t7, $v0
    ctx->r1 = SIGNED(ctx->r15) < SIGNED(ctx->r2) ? 1 : 0;
    // 0x8005FC2C: beql        $at, $zero, L_8005FC48
    if (ctx->r1 == 0) {
        // 0x8005FC30: lw          $v1, 0x0($v1)
        ctx->r3 = MEM_W(ctx->r3, 0X0);
            goto L_8005FC48;
    }
    goto skip_1;
    // 0x8005FC30: lw          $v1, 0x0($v1)
    ctx->r3 = MEM_W(ctx->r3, 0X0);
    skip_1:
    // 0x8005FC34: sw          $v1, 0x0($a1)
    MEM_W(0X0, ctx->r5) = ctx->r3;
    // 0x8005FC38: lw          $t8, 0x10($v1)
    ctx->r24 = MEM_W(ctx->r3, 0X10);
    // 0x8005FC3C: lw          $a2, 0x20($a0)
    ctx->r6 = MEM_W(ctx->r4, 0X20);
    // 0x8005FC40: subu        $v0, $t8, $a2
    ctx->r2 = SUB32(ctx->r24, ctx->r6);
    // 0x8005FC44: lw          $v1, 0x0($v1)
    ctx->r3 = MEM_W(ctx->r3, 0X0);
L_8005FC48:
    // 0x8005FC48: bnel        $v1, $zero, L_8005FC24
    if (ctx->r3 != 0) {
        // 0x8005FC4C: lw          $t6, 0x10($v1)
        ctx->r14 = MEM_W(ctx->r3, 0X10);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8005FC48u)
            goto L_8005FC24;
    }
    goto skip_2;
    // 0x8005FC4C: lw          $t6, 0x10($v1)
    ctx->r14 = MEM_W(ctx->r3, 0X10);
    skip_2:
    // 0x8005FC50: lw          $t9, 0x0($a1)
    ctx->r25 = MEM_W(ctx->r5, 0X0);
L_8005FC54:
    // 0x8005FC54: jr          $ra
    {
    gpr jr_target_8005FC54 = ctx->r31;
    // 0x8005FC58: lw          $v0, 0x10($t9)
    ctx->r2 = MEM_W(ctx->r25, 0X10);
    uint32_t jr_target_vram_8005FC54 = U32(jr_target_8005FC54);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8005FC54 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8005FC54 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8005FC54) {
    case 0x8005FC24u: goto L_8005FC24;
    case 0x8005FC48u: goto L_8005FC48;
    case 0x8005FC54u: goto L_8005FC54;
    default: break;
    }
    if (jr_target_vram_8005FC54 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8005FC54);
        return;
    }
    return;
    }
    // 0x8005FC58: lw          $v0, 0x10($t9)
    ctx->r2 = MEM_W(ctx->r25, 0X10);
;}
RECOMP_FUNC void static_5_80060C58(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_80060C58:
    // 0x80060C58: addiu       $sp, $sp, -0x60
    ctx->r29 = ADD32(ctx->r29, -0X60);
    // 0x80060C5C: sw          $ra, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r31;
    // 0x80060C60: sw          $s1, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r17;
    // 0x80060C64: sw          $s0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r16;
    // 0x80060C68: sw          $a1, 0x64($sp)
    MEM_W(0X64, ctx->r29) = ctx->r5;
    // 0x80060C6C: sw          $a2, 0x68($sp)
    MEM_W(0X68, ctx->r29) = ctx->r6;
    // 0x80060C70: sw          $a3, 0x6C($sp)
    MEM_W(0X6C, ctx->r29) = ctx->r7;
    // 0x80060C74: lw          $t6, 0x48($a0)
    ctx->r14 = MEM_W(ctx->r4, 0X48);
    // 0x80060C78: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x80060C7C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x80060C80: bne         $t6, $at, L_80060C90
    if (ctx->r14 != ctx->r1) {
        // 0x80060C84: lw          $s1, 0x0($a0)
        ctx->r17 = MEM_W(ctx->r4, 0X0);
            goto L_80060C90;
    }
    // 0x80060C84: lw          $s1, 0x0($a0)
    ctx->r17 = MEM_W(ctx->r4, 0X0);
    // 0x80060C88: bne         $a3, $zero, L_80060C98
    if (ctx->r7 != 0) {
        // 0x80060C8C: lw          $t8, 0x74($sp)
        ctx->r24 = MEM_W(ctx->r29, 0X74);
            goto L_80060C98;
    }
    // 0x80060C8C: lw          $t8, 0x74($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X74);
L_80060C90:
    // 0x80060C90: b           L_80060F2C
    // 0x80060C94: lw          $v0, 0x74($sp)
        ctx->r2 = MEM_W(ctx->r29, 0X74);
            goto L_80060F2C;
    // 0x80060C94: lw          $v0, 0x74($sp)
    ctx->r2 = MEM_W(ctx->r29, 0X74);
L_80060C98:
    // 0x80060C98: sw          $t8, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r24;
    // 0x80060C9C: lw          $t9, 0x4($s1)
    ctx->r25 = MEM_W(ctx->r17, 0X4);
    // 0x80060CA0: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    // 0x80060CA4: lw          $a1, 0x64($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X64);
    // 0x80060CA8: lw          $a2, 0x6C($sp)
    ctx->r6 = MEM_W(ctx->r29, 0X6C);
    // 0x80060CAC: jalr        $t9
    ctx->r31 = 0x80060CB4u;
    // 0x80060CB0: lw          $a3, 0x70($sp)
    ctx->r7 = MEM_W(ctx->r29, 0X70);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(ctx->r25)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80060CB4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80060CB4;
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
    // 0x80060CB0: lw          $a3, 0x70($sp)
    ctx->r7 = MEM_W(ctx->r29, 0X70);
    after_0:
L_80060CB4:
    // 0x80060CB4: lw          $t0, 0x64($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X64);
    // 0x80060CB8: lui         $at, 0x800
    ctx->r1 = S32(U32(0X800) << 16);
    // 0x80060CBC: lw          $a0, 0x68($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X68);
    // 0x80060CC0: lh          $t1, 0x0($t0)
    ctx->r9 = MEM_H(ctx->r8, 0X0);
    // 0x80060CC4: addiu       $s1, $v0, 0x10
    ctx->r17 = ADD32(ctx->r2, 0X10);
    // 0x80060CC8: andi        $t2, $t1, 0xFFFF
    ctx->r10 = ctx->r9 & 0XFFFF;
    // 0x80060CCC: or          $t3, $t2, $at
    ctx->r11 = ctx->r10 | ctx->r1;
    // 0x80060CD0: sw          $t3, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r11;
    // 0x80060CD4: lw          $t4, 0x6C($sp)
    ctx->r12 = MEM_W(ctx->r29, 0X6C);
    // 0x80060CD8: lui         $at, 0x808
    ctx->r1 = S32(U32(0X808) << 16);
    // 0x80060CDC: sll         $t5, $t4, 1
    ctx->r13 = S32(ctx->r12 << 1);
    // 0x80060CE0: sw          $t5, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r13;
    // 0x80060CE4: lh          $t6, 0x0($a0)
    ctx->r14 = MEM_H(ctx->r4, 0X0);
    // 0x80060CE8: andi        $t0, $t5, 0xFFFF
    ctx->r8 = ctx->r13 & 0XFFFF;
    // 0x80060CEC: addiu       $t8, $t6, 0x440
    ctx->r24 = ADD32(ctx->r14, 0X440);
    // 0x80060CF0: sll         $t9, $t8, 16
    ctx->r25 = S32(ctx->r24 << 16);
    // 0x80060CF4: or          $t1, $t9, $t0
    ctx->r9 = ctx->r25 | ctx->r8;
    // 0x80060CF8: sw          $t1, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r9;
    // 0x80060CFC: lh          $t2, 0x0($a0)
    ctx->r10 = MEM_H(ctx->r4, 0X0);
    // 0x80060D00: addiu       $t3, $t2, 0x580
    ctx->r11 = ADD32(ctx->r10, 0X580);
    // 0x80060D04: andi        $t4, $t3, 0xFFFF
    ctx->r12 = ctx->r11 & 0XFFFF;
    // 0x80060D08: or          $t6, $t4, $at
    ctx->r14 = ctx->r12 | ctx->r1;
    // 0x80060D0C: sw          $t6, 0x8($v0)
    MEM_W(0X8, ctx->r2) = ctx->r14;
    // 0x80060D10: lh          $v1, 0x0($a0)
    ctx->r3 = MEM_H(ctx->r4, 0X0);
    // 0x80060D14: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x80060D18: addiu       $t7, $v1, 0x800
    ctx->r15 = ADD32(ctx->r3, 0X800);
    // 0x80060D1C: addiu       $t9, $v1, 0x6C0
    ctx->r25 = ADD32(ctx->r3, 0X6C0);
    // 0x80060D20: sll         $t0, $t9, 16
    ctx->r8 = S32(ctx->r25 << 16);
    // 0x80060D24: andi        $t8, $t7, 0xFFFF
    ctx->r24 = ctx->r15 & 0XFFFF;
    // 0x80060D28: or          $t1, $t8, $t0
    ctx->r9 = ctx->r24 | ctx->r8;
    // 0x80060D2C: sw          $t1, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r9;
    // 0x80060D30: lw          $t2, 0x38($s0)
    ctx->r10 = MEM_W(ctx->r16, 0X38);
    // 0x80060D34: lui         $t7, 0x308
    ctx->r15 = S32(U32(0X308) << 16);
    // 0x80060D38: or          $v1, $s1, $zero
    ctx->r3 = ctx->r17 | 0;
    // 0x80060D3C: beql        $t2, $zero, L_80060EEC
    if (ctx->r10 == 0) {
        // 0x80060D40: sw          $t7, 0x0($v1)
        MEM_W(0X0, ctx->r3) = ctx->r15;
            goto L_80060EEC;
    }
    goto skip_0;
    // 0x80060D40: sw          $t7, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r15;
    skip_0:
    // 0x80060D44: lh          $t3, 0x18($s0)
    ctx->r11 = MEM_H(ctx->r16, 0X18);
    // 0x80060D48: sw          $zero, 0x38($s0)
    MEM_W(0X38, ctx->r16) = 0;
    // 0x80060D4C: lh          $t7, 0x1A($s0)
    ctx->r15 = MEM_H(ctx->r16, 0X1A);
    // 0x80060D50: sll         $t4, $t3, 1
    ctx->r12 = S32(ctx->r11 << 1);
    // 0x80060D54: addu        $t6, $t6, $t4
    ctx->r14 = ADD32(ctx->r14, ctx->r12);
    // 0x80060D58: lh          $t6, -0x54B0($t6)
    ctx->r14 = MEM_H(ctx->r14, -0X54B0);
    // 0x80060D5C: lh          $t8, 0x1C($s0)
    ctx->r24 = MEM_H(ctx->r16, 0X1C);
    // 0x80060D60: lw          $t1, 0x34($s0)
    ctx->r9 = MEM_W(ctx->r16, 0X34);
    // 0x80060D64: multu       $t6, $t7
    result = U64(U32(ctx->r14)) * U64(U32(ctx->r15)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x80060D68: mtc1        $t8, $f4
    ctx->f4.u32l = ctx->r24;
    // 0x80060D6C: addiu       $t2, $s0, 0x24
    ctx->r10 = ADD32(ctx->r16, 0X24);
    // 0x80060D70: cvt.d.w     $f12, $f4
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    ctx->f12.d = CVT_D_W(ctx->f4.u32l);
    // 0x80060D74: mflo        $t5
    ctx->r13 = lo;
    // 0x80060D78: sra         $t9, $t5, 15
    ctx->r25 = S32(SIGNED(ctx->r13) >> 15);
    // 0x80060D7C: sh          $t9, 0x28($s0)
    MEM_H(0X28, ctx->r16) = ctx->r25;
    // 0x80060D80: lh          $t0, 0x28($s0)
    ctx->r8 = MEM_H(ctx->r16, 0X28);
    // 0x80060D84: sw          $t2, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r10;
    // 0x80060D88: sw          $t1, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r9;
    // 0x80060D8C: mtc1        $t0, $f6
    ctx->f6.u32l = ctx->r8;
    // 0x80060D90: jal         0x80061054
    ctx->r31 = 0x80060D98u;
    // 0x80060D94: cvt.d.w     $f14, $f6
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 6);
    ctx->f14.d = CVT_D_W(ctx->f6.u32l);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    static_5_80061054(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80060D98u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80060D98;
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
    // 0x80060D94: cvt.d.w     $f14, $f6
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 6);
    ctx->f14.d = CVT_D_W(ctx->f6.u32l);
    after_1:
L_80060D98:
    // 0x80060D98: lh          $t3, 0x18($s0)
    ctx->r11 = MEM_H(ctx->r16, 0X18);
    // 0x80060D9C: lui         $t7, 0x8008
    ctx->r15 = S32(U32(0X8008) << 16);
    // 0x80060DA0: sh          $v0, 0x26($s0)
    MEM_H(0X26, ctx->r16) = ctx->r2;
    // 0x80060DA4: sll         $t4, $t3, 1
    ctx->r12 = S32(ctx->r11 << 1);
    // 0x80060DA8: negu        $t6, $t4
    ctx->r14 = SUB32(0, ctx->r12);
    // 0x80060DAC: addu        $t7, $t7, $t6
    ctx->r15 = ADD32(ctx->r15, ctx->r14);
    // 0x80060DB0: lh          $t7, -0x53B2($t7)
    ctx->r15 = MEM_H(ctx->r15, -0X53B2);
    // 0x80060DB4: lh          $t5, 0x1A($s0)
    ctx->r13 = MEM_H(ctx->r16, 0X1A);
    // 0x80060DB8: lh          $t0, 0x1E($s0)
    ctx->r8 = MEM_H(ctx->r16, 0X1E);
    // 0x80060DBC: lw          $t2, 0x34($s0)
    ctx->r10 = MEM_W(ctx->r16, 0X34);
    // 0x80060DC0: multu       $t7, $t5
    result = U64(U32(ctx->r15)) * U64(U32(ctx->r13)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x80060DC4: mtc1        $t0, $f8
    ctx->f8.u32l = ctx->r8;
    // 0x80060DC8: addiu       $t3, $s0, 0x2A
    ctx->r11 = ADD32(ctx->r16, 0X2A);
    // 0x80060DCC: cvt.d.w     $f12, $f8
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 8);
    ctx->f12.d = CVT_D_W(ctx->f8.u32l);
    // 0x80060DD0: mflo        $t9
    ctx->r25 = lo;
    // 0x80060DD4: sra         $t8, $t9, 15
    ctx->r24 = S32(SIGNED(ctx->r25) >> 15);
    // 0x80060DD8: sh          $t8, 0x2E($s0)
    MEM_H(0X2E, ctx->r16) = ctx->r24;
    // 0x80060DDC: lh          $t1, 0x2E($s0)
    ctx->r9 = MEM_H(ctx->r16, 0X2E);
    // 0x80060DE0: sw          $t3, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r11;
    // 0x80060DE4: sw          $t2, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r10;
    // 0x80060DE8: mtc1        $t1, $f10
    ctx->f10.u32l = ctx->r9;
    // 0x80060DEC: jal         0x80061054
    ctx->r31 = 0x80060DF4u;
    // 0x80060DF0: cvt.d.w     $f14, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    ctx->f14.d = CVT_D_W(ctx->f10.u32l);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    static_5_80061054(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80060DF4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80060DF4;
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
    // 0x80060DF0: cvt.d.w     $f14, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    ctx->f14.d = CVT_D_W(ctx->f10.u32l);
    after_2:
L_80060DF4:
    // 0x80060DF4: lh          $t4, 0x1C($s0)
    ctx->r12 = MEM_H(ctx->r16, 0X1C);
    // 0x80060DF8: sh          $v0, 0x2C($s0)
    MEM_H(0X2C, ctx->r16) = ctx->r2;
    // 0x80060DFC: or          $v1, $s1, $zero
    ctx->r3 = ctx->r17 | 0;
    // 0x80060E00: lui         $at, 0x906
    ctx->r1 = S32(U32(0X906) << 16);
    // 0x80060E04: andi        $t6, $t4, 0xFFFF
    ctx->r14 = ctx->r12 & 0XFFFF;
    // 0x80060E08: or          $t7, $t6, $at
    ctx->r15 = ctx->r14 | ctx->r1;
    // 0x80060E0C: sw          $t7, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r15;
    // 0x80060E10: sw          $zero, 0x4($v1)
    MEM_W(0X4, ctx->r3) = 0;
    // 0x80060E14: lh          $t5, 0x1E($s0)
    ctx->r13 = MEM_H(ctx->r16, 0X1E);
    // 0x80060E18: addiu       $s1, $s1, 0x8
    ctx->r17 = ADD32(ctx->r17, 0X8);
    // 0x80060E1C: or          $a0, $s1, $zero
    ctx->r4 = ctx->r17 | 0;
    // 0x80060E20: lui         $at, 0x904
    ctx->r1 = S32(U32(0X904) << 16);
    // 0x80060E24: andi        $t9, $t5, 0xFFFF
    ctx->r25 = ctx->r13 & 0XFFFF;
    // 0x80060E28: or          $t8, $t9, $at
    ctx->r24 = ctx->r25 | ctx->r1;
    // 0x80060E2C: sw          $t8, 0x0($a0)
    MEM_W(0X0, ctx->r4) = ctx->r24;
    // 0x80060E30: sw          $zero, 0x4($a0)
    MEM_W(0X4, ctx->r4) = 0;
    // 0x80060E34: lh          $t0, 0x28($s0)
    ctx->r8 = MEM_H(ctx->r16, 0X28);
    // 0x80060E38: addiu       $s1, $s1, 0x8
    ctx->r17 = ADD32(ctx->r17, 0X8);
    // 0x80060E3C: lui         $at, 0x902
    ctx->r1 = S32(U32(0X902) << 16);
    // 0x80060E40: andi        $t1, $t0, 0xFFFF
    ctx->r9 = ctx->r8 & 0XFFFF;
    // 0x80060E44: or          $t2, $t1, $at
    ctx->r10 = ctx->r9 | ctx->r1;
    // 0x80060E48: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80060E4C: sw          $t2, 0x0($a1)
    MEM_W(0X0, ctx->r5) = ctx->r10;
    // 0x80060E50: lh          $t4, 0x26($s0)
    ctx->r12 = MEM_H(ctx->r16, 0X26);
    // 0x80060E54: lhu         $t5, 0x24($s0)
    ctx->r13 = MEM_HU(ctx->r16, 0X24);
    // 0x80060E58: addiu       $s1, $s1, 0x8
    ctx->r17 = ADD32(ctx->r17, 0X8);
    // 0x80060E5C: sll         $t6, $t4, 16
    ctx->r14 = S32(ctx->r12 << 16);
    // 0x80060E60: or          $t9, $t6, $t5
    ctx->r25 = ctx->r14 | ctx->r13;
    // 0x80060E64: sw          $t9, 0x4($a1)
    MEM_W(0X4, ctx->r5) = ctx->r25;
    // 0x80060E68: lh          $t8, 0x2E($s0)
    ctx->r24 = MEM_H(ctx->r16, 0X2E);
    // 0x80060E6C: lui         $at, 0x900
    ctx->r1 = S32(U32(0X900) << 16);
    // 0x80060E70: or          $a2, $s1, $zero
    ctx->r6 = ctx->r17 | 0;
    // 0x80060E74: andi        $t0, $t8, 0xFFFF
    ctx->r8 = ctx->r24 & 0XFFFF;
    // 0x80060E78: or          $t1, $t0, $at
    ctx->r9 = ctx->r8 | ctx->r1;
    // 0x80060E7C: sw          $t1, 0x0($a2)
    MEM_W(0X0, ctx->r6) = ctx->r9;
    // 0x80060E80: lh          $t3, 0x2C($s0)
    ctx->r11 = MEM_H(ctx->r16, 0X2C);
    // 0x80060E84: lhu         $t6, 0x2A($s0)
    ctx->r14 = MEM_HU(ctx->r16, 0X2A);
    // 0x80060E88: addiu       $s1, $s1, 0x8
    ctx->r17 = ADD32(ctx->r17, 0X8);
    // 0x80060E8C: sll         $t4, $t3, 16
    ctx->r12 = S32(ctx->r11 << 16);
    // 0x80060E90: or          $t5, $t4, $t6
    ctx->r13 = ctx->r12 | ctx->r14;
    // 0x80060E94: sw          $t5, 0x4($a2)
    MEM_W(0X4, ctx->r6) = ctx->r13;
    // 0x80060E98: lh          $t9, 0x20($s0)
    ctx->r25 = MEM_H(ctx->r16, 0X20);
    // 0x80060E9C: lui         $at, 0x908
    ctx->r1 = S32(U32(0X908) << 16);
    // 0x80060EA0: or          $v0, $s1, $zero
    ctx->r2 = ctx->r17 | 0;
    // 0x80060EA4: andi        $t8, $t9, 0xFFFF
    ctx->r24 = ctx->r25 & 0XFFFF;
    // 0x80060EA8: or          $t0, $t8, $at
    ctx->r8 = ctx->r24 | ctx->r1;
    // 0x80060EAC: sw          $t0, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r8;
    // 0x80060EB0: lh          $t1, 0x22($s0)
    ctx->r9 = MEM_H(ctx->r16, 0X22);
    // 0x80060EB4: addiu       $s1, $s1, 0x8
    ctx->r17 = ADD32(ctx->r17, 0X8);
    // 0x80060EB8: or          $v1, $s1, $zero
    ctx->r3 = ctx->r17 | 0;
    // 0x80060EBC: andi        $t2, $t1, 0xFFFF
    ctx->r10 = ctx->r9 & 0XFFFF;
    // 0x80060EC0: sw          $t2, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r10;
    // 0x80060EC4: lui         $t3, 0x309
    ctx->r11 = S32(U32(0X309) << 16);
    // 0x80060EC8: sw          $t3, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r11;
    // 0x80060ECC: lw          $a0, 0x14($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X14);
    // 0x80060ED0: sw          $v1, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r3;
    // 0x80060ED4: jal         0x80059090
    ctx->r31 = 0x80060EDCu;
    // 0x80060ED8: addiu       $s1, $s1, 0x8
    ctx->r17 = ADD32(ctx->r17, 0X8);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80059090)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80060EDCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80060EDC;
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
    // 0x80060ED8: addiu       $s1, $s1, 0x8
    ctx->r17 = ADD32(ctx->r17, 0X8);
    after_3:
L_80060EDC:
    // 0x80060EDC: lw          $v1, 0x34($sp)
    ctx->r3 = MEM_W(ctx->r29, 0X34);
    // 0x80060EE0: b           L_80060F04
    // 0x80060EE4: sw          $v0, 0x4($v1)
        MEM_W(0X4, ctx->r3) = ctx->r2;
            goto L_80060F04;
    // 0x80060EE4: sw          $v0, 0x4($v1)
    MEM_W(0X4, ctx->r3) = ctx->r2;
    // 0x80060EE8: sw          $t7, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r15;
L_80060EEC:
    // 0x80060EEC: lw          $a0, 0x14($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X14);
    // 0x80060EF0: sw          $v1, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r3;
    // 0x80060EF4: jal         0x80059090
    ctx->r31 = 0x80060EFCu;
    // 0x80060EF8: addiu       $s1, $s1, 0x8
    ctx->r17 = ADD32(ctx->r17, 0X8);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80059090)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80060EFCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80060EFC;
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
    // 0x80060EF8: addiu       $s1, $s1, 0x8
    ctx->r17 = ADD32(ctx->r17, 0X8);
    after_4:
L_80060EFC:
    // 0x80060EFC: lw          $v1, 0x30($sp)
    ctx->r3 = MEM_W(ctx->r29, 0X30);
    // 0x80060F00: sw          $v0, 0x4($v1)
    MEM_W(0X4, ctx->r3) = ctx->r2;
L_80060F04:
    // 0x80060F04: lw          $t4, 0x64($sp)
    ctx->r12 = MEM_W(ctx->r29, 0X64);
    // 0x80060F08: lw          $t5, 0x2C($sp)
    ctx->r13 = MEM_W(ctx->r29, 0X2C);
    // 0x80060F0C: or          $v0, $s1, $zero
    ctx->r2 = ctx->r17 | 0;
    // 0x80060F10: lh          $t6, 0x0($t4)
    ctx->r14 = MEM_H(ctx->r12, 0X0);
    // 0x80060F14: addu        $t9, $t6, $t5
    ctx->r25 = ADD32(ctx->r14, ctx->r13);
    // 0x80060F18: sh          $t9, 0x0($t4)
    MEM_H(0X0, ctx->r12) = ctx->r25;
    // 0x80060F1C: lw          $t8, 0x30($s0)
    ctx->r24 = MEM_W(ctx->r16, 0X30);
    // 0x80060F20: lw          $t0, 0x6C($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X6C);
    // 0x80060F24: addu        $t1, $t8, $t0
    ctx->r9 = ADD32(ctx->r24, ctx->r8);
    // 0x80060F28: sw          $t1, 0x30($s0)
    MEM_W(0X30, ctx->r16) = ctx->r9;
L_80060F2C:
    // 0x80060F2C: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
    // 0x80060F30: lw          $s0, 0x1C($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X1C);
    // 0x80060F34: lw          $s1, 0x20($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X20);
    // 0x80060F38: jr          $ra
    {
    gpr jr_target_80060F38 = ctx->r31;
    // 0x80060F3C: addiu       $sp, $sp, 0x60
    ctx->r29 = ADD32(ctx->r29, 0X60);
    uint32_t jr_target_vram_80060F38 = U32(jr_target_80060F38);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80060F38 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80060F38 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80060F38) {
    case 0x80060C90u: goto L_80060C90;
    case 0x80060C98u: goto L_80060C98;
    case 0x80060CB4u: goto L_80060CB4;
    case 0x80060D98u: goto L_80060D98;
    case 0x80060DF4u: goto L_80060DF4;
    case 0x80060EDCu: goto L_80060EDC;
    case 0x80060EECu: goto L_80060EEC;
    case 0x80060EFCu: goto L_80060EFC;
    case 0x80060F04u: goto L_80060F04;
    case 0x80060F2Cu: goto L_80060F2C;
    default: break;
    }
    if (jr_target_vram_80060F38 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80060F38);
        return;
    }
    return;
    }
    // 0x80060F3C: addiu       $sp, $sp, 0x60
    ctx->r29 = ADD32(ctx->r29, 0X60);
;}
RECOMP_FUNC void static_5_80061238(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_80061238:
    // 0x80061238: sw          $a2, 0x8($sp)
    MEM_W(0X8, ctx->r29) = ctx->r6;
    // 0x8006123C: sll         $t6, $a2, 16
    ctx->r14 = S32(ctx->r6 << 16);
    // 0x80061240: sw          $a3, 0xC($sp)
    MEM_W(0XC, ctx->r29) = ctx->r7;
    // 0x80061244: andi        $t8, $a3, 0xFFFF
    ctx->r24 = ctx->r7 & 0XFFFF;
    // 0x80061248: sra         $t9, $a1, 3
    ctx->r25 = S32(SIGNED(ctx->r5) >> 3);
    // 0x8006124C: or          $a3, $t8, $zero
    ctx->r7 = ctx->r24 | 0;
    // 0x80061250: sra         $a2, $t6, 16
    ctx->r6 = S32(SIGNED(ctx->r14) >> 16);
    // 0x80061254: bne         $t9, $zero, L_80061264
    if (ctx->r25 != 0) {
        // 0x80061258: or          $a1, $t9, $zero
        ctx->r5 = ctx->r25 | 0;
            goto L_80061264;
    }
    // 0x80061258: or          $a1, $t9, $zero
    ctx->r5 = ctx->r25 | 0;
    // 0x8006125C: jr          $ra
    {
    gpr jr_target_8006125C = ctx->r31;
    // 0x80061260: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
    uint32_t jr_target_vram_8006125C = U32(jr_target_8006125C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8006125C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8006125C = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8006125C) {
    case 0x80061264u: goto L_80061264;
    case 0x80061290u: goto L_80061290;
    case 0x800612B0u: goto L_800612B0;
    case 0x800612C0u: goto L_800612C0;
    case 0x800612D8u: goto L_800612D8;
    default: break;
    }
    if (jr_target_vram_8006125C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8006125C);
        return;
    }
    return;
    }
    // 0x80061260: mov.s       $f0, $f12
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    ctx->f0.fl = ctx->f12.fl;
L_80061264:
    // 0x80061264: sll         $t0, $a2, 16
    ctx->r8 = S32(ctx->r6 << 16);
    // 0x80061268: mtc1        $t0, $f4
    ctx->f4.u32l = ctx->r8;
    // 0x8006126C: mtc1        $a3, $f8
    ctx->f8.u32l = ctx->r7;
    // 0x80061270: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    // 0x80061274: cvt.s.w     $f6, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    ctx->f6.fl = CVT_S_W(ctx->f4.u32l);
    // 0x80061278: bgez        $a3, L_80061290
    if (SIGNED(ctx->r7) >= 0) {
        // 0x8006127C: cvt.s.w     $f10, $f8
        CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    ctx->f10.fl = CVT_S_W(ctx->f8.u32l);
            goto L_80061290;
    }
    // 0x8006127C: cvt.s.w     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    ctx->f10.fl = CVT_S_W(ctx->f8.u32l);
    // 0x80061280: lui         $at, 0x4F80
    ctx->r1 = S32(U32(0X4F80) << 16);
    // 0x80061284: mtc1        $at, $f16
    ctx->f16.u32l = ctx->r1;
    // 0x80061288: nop

    // 0x8006128C: add.s       $f10, $f10, $f16
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f10.fl = ctx->f10.fl + ctx->f16.fl;
L_80061290:
    // 0x80061290: lui         $at, 0x4780
    ctx->r1 = S32(U32(0X4780) << 16);
    // 0x80061294: add.s       $f18, $f6, $f10
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f6.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f18.fl = ctx->f6.fl + ctx->f10.fl;
    // 0x80061298: mtc1        $at, $f4
    ctx->f4.u32l = ctx->r1;
    // 0x8006129C: lui         $at, 0x3F80
    ctx->r1 = S32(U32(0X3F80) << 16);
    // 0x800612A0: mtc1        $at, $f2
    ctx->f2.u32l = ctx->r1;
    // 0x800612A4: addiu       $v1, $zero, 0x20
    ctx->r3 = ADD32(0, 0X20);
    // 0x800612A8: div.s       $f0, $f18, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f4.fl); 
    ctx->f0.fl = DIV_S(ctx->f18.fl, ctx->f4.fl);
    // 0x800612AC: andi        $t1, $a1, 0x1
    ctx->r9 = ctx->r5 & 0X1;
L_800612B0:
    // 0x800612B0: beq         $t1, $zero, L_800612C0
    if (ctx->r9 == 0) {
        // 0x800612B4: sra         $t2, $a1, 1
        ctx->r10 = S32(SIGNED(ctx->r5) >> 1);
            goto L_800612C0;
    }
    // 0x800612B4: sra         $t2, $a1, 1
    ctx->r10 = S32(SIGNED(ctx->r5) >> 1);
    // 0x800612B8: mul.s       $f2, $f2, $f0
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f2.fl = MUL_S(ctx->f2.fl, ctx->f0.fl);
    // 0x800612BC: nop

L_800612C0:
    // 0x800612C0: beq         $t2, $zero, L_800612D8
    if (ctx->r10 == 0) {
        // 0x800612C4: or          $a1, $t2, $zero
        ctx->r5 = ctx->r10 | 0;
            goto L_800612D8;
    }
    // 0x800612C4: or          $a1, $t2, $zero
    ctx->r5 = ctx->r10 | 0;
    // 0x800612C8: addiu       $v0, $v0, 0x1
    ctx->r2 = ADD32(ctx->r2, 0X1);
    // 0x800612CC: mul.s       $f0, $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x800612D0: bnel        $v0, $v1, L_800612B0
    if (ctx->r2 != ctx->r3) {
        // 0x800612D4: andi        $t1, $a1, 0x1
        ctx->r9 = ctx->r5 & 0X1;
        RECOMP_LOOP_CHECKPOINT_VRAM(0x800612D0u)
            goto L_800612B0;
    }
    goto skip_0;
    // 0x800612D4: andi        $t1, $a1, 0x1
    ctx->r9 = ctx->r5 & 0X1;
    skip_0:
L_800612D8:
    // 0x800612D8: mul.s       $f0, $f12, $f2
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f12.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f0.fl = MUL_S(ctx->f12.fl, ctx->f2.fl);
    // 0x800612DC: nop

    // 0x800612E0: jr          $ra
    {
    gpr jr_target_800612E0 = ctx->r31;
    // 0x800612E4: nop

    uint32_t jr_target_vram_800612E0 = U32(jr_target_800612E0);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_800612E0 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_800612E0 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_800612E0) {
    case 0x80061264u: goto L_80061264;
    case 0x80061290u: goto L_80061290;
    case 0x800612B0u: goto L_800612B0;
    case 0x800612C0u: goto L_800612C0;
    case 0x800612D8u: goto L_800612D8;
    default: break;
    }
    if (jr_target_vram_800612E0 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_800612E0);
        return;
    }
    return;
    }
    // 0x800612E4: nop

;}
RECOMP_FUNC void static_5_80061B70(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_80061B70:
    // 0x80061B70: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80061B74: sw          $s3, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r19;
    // 0x80061B78: sw          $s5, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r21;
    // 0x80061B7C: sll         $t6, $s3, 16
    ctx->r14 = S32(ctx->r19 << 16);
    // 0x80061B80: sll         $t8, $s5, 16
    ctx->r24 = S32(ctx->r21 << 16);
    // 0x80061B84: sra         $s5, $t8, 16
    ctx->r21 = S32(SIGNED(ctx->r24) >> 16);
    // 0x80061B88: sra         $s3, $t6, 16
    ctx->r19 = S32(SIGNED(ctx->r14) >> 16);
    // 0x80061B8C: blez        $s1, L_80061BF8
    if (SIGNED(ctx->r17) <= 0) {
        // 0x80061B90: sw          $ra, 0x14($sp)
        MEM_W(0X14, ctx->r29) = ctx->r31;
            goto L_80061BF8;
    }
    // 0x80061B90: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80061B94: lw          $t9, 0x30($s2)
    ctx->r25 = MEM_W(ctx->r18, 0X30);
    // 0x80061B98: lw          $a0, 0x44($s2)
    ctx->r4 = MEM_W(ctx->r18, 0X44);
    // 0x80061B9C: or          $a1, $s1, $zero
    ctx->r5 = ctx->r17 | 0;
    // 0x80061BA0: jalr        $t9
    ctx->r31 = 0x80061BA8u;
    // 0x80061BA4: lw          $a2, 0x34($s2)
    ctx->r6 = MEM_W(ctx->r18, 0X34);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(ctx->r25)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80061BA8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80061BA8;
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
    // 0x80061BA4: lw          $a2, 0x34($s2)
    ctx->r6 = MEM_W(ctx->r18, 0X34);
    after_0:
L_80061BA8:
    // 0x80061BA8: andi        $a2, $v0, 0x7
    ctx->r6 = ctx->r2 & 0X7;
    // 0x80061BAC: addu        $s1, $s1, $a2
    ctx->r17 = ADD32(ctx->r17, ctx->r6);
    // 0x80061BB0: andi        $t6, $s3, 0xFFFF
    ctx->r14 = ctx->r19 & 0XFFFF;
    // 0x80061BB4: lui         $at, 0x800
    ctx->r1 = S32(U32(0X800) << 16);
    // 0x80061BB8: or          $t7, $t6, $at
    ctx->r15 = ctx->r14 | ctx->r1;
    // 0x80061BBC: andi        $t8, $s1, 0x7
    ctx->r24 = ctx->r17 & 0X7;
    // 0x80061BC0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80061BC4: subu        $t9, $s1, $t8
    ctx->r25 = SUB32(ctx->r17, ctx->r24);
    // 0x80061BC8: addiu       $t6, $t9, 0x8
    ctx->r14 = ADD32(ctx->r25, 0X8);
    // 0x80061BCC: sw          $t7, 0x0($a0)
    MEM_W(0X0, ctx->r4) = ctx->r15;
    // 0x80061BD0: addiu       $s0, $s0, 0x8
    ctx->r16 = ADD32(ctx->r16, 0X8);
    // 0x80061BD4: andi        $t7, $t6, 0xFFFF
    ctx->r15 = ctx->r14 & 0XFFFF;
    // 0x80061BD8: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x80061BDC: sw          $t7, 0x4($a0)
    MEM_W(0X4, ctx->r4) = ctx->r15;
    // 0x80061BE0: subu        $t9, $v0, $a2
    ctx->r25 = SUB32(ctx->r2, ctx->r6);
    // 0x80061BE4: lui         $t8, 0x400
    ctx->r24 = S32(U32(0X400) << 16);
    // 0x80061BE8: sw          $t8, 0x0($a1)
    MEM_W(0X0, ctx->r5) = ctx->r24;
    // 0x80061BEC: sw          $t9, 0x4($a1)
    MEM_W(0X4, ctx->r5) = ctx->r25;
    // 0x80061BF0: b           L_80061BFC
    // 0x80061BF4: addiu       $s0, $s0, 0x8
        ctx->r16 = ADD32(ctx->r16, 0X8);
            goto L_80061BFC;
    // 0x80061BF4: addiu       $s0, $s0, 0x8
    ctx->r16 = ADD32(ctx->r16, 0X8);
L_80061BF8:
    // 0x80061BF8: or          $a2, $zero, $zero
    ctx->r6 = 0 | 0;
L_80061BFC:
    // 0x80061BFC: andi        $t6, $s4, 0x2
    ctx->r14 = ctx->r20 & 0X2;
    // 0x80061C00: beq         $t6, $zero, L_80061C28
    if (ctx->r14 == 0) {
        // 0x80061C04: or          $v0, $s0, $zero
        ctx->r2 = ctx->r16 | 0;
            goto L_80061C28;
    }
    // 0x80061C04: or          $v0, $s0, $zero
    ctx->r2 = ctx->r16 | 0;
    // 0x80061C08: lui         $t7, 0xF00
    ctx->r15 = S32(U32(0XF00) << 16);
    // 0x80061C0C: sw          $t7, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r15;
    // 0x80061C10: lw          $t8, 0x18($s2)
    ctx->r24 = MEM_W(ctx->r18, 0X18);
    // 0x80061C14: lui         $at, 0x1FFF
    ctx->r1 = S32(U32(0X1FFF) << 16);
    // 0x80061C18: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80061C1C: and         $t9, $t8, $at
    ctx->r25 = ctx->r24 & ctx->r1;
    // 0x80061C20: sw          $t9, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r25;
    // 0x80061C24: addiu       $s0, $s0, 0x8
    ctx->r16 = ADD32(ctx->r16, 0X8);
L_80061C28:
    // 0x80061C28: addu        $t6, $s3, $a2
    ctx->r14 = ADD32(ctx->r19, ctx->r6);
    // 0x80061C2C: andi        $t7, $t6, 0xFFFF
    ctx->r15 = ctx->r14 & 0XFFFF;
    // 0x80061C30: lui         $at, 0x800
    ctx->r1 = S32(U32(0X800) << 16);
    // 0x80061C34: or          $t8, $t7, $at
    ctx->r24 = ctx->r15 | ctx->r1;
    // 0x80061C38: or          $v1, $s0, $zero
    ctx->r3 = ctx->r16 | 0;
    // 0x80061C3C: sw          $t8, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r24;
    // 0x80061C40: sll         $t7, $s6, 1
    ctx->r15 = S32(ctx->r22 << 1);
    // 0x80061C44: andi        $t8, $t7, 0xFFFF
    ctx->r24 = ctx->r15 & 0XFFFF;
    // 0x80061C48: sll         $t6, $s5, 16
    ctx->r14 = S32(ctx->r21 << 16);
    // 0x80061C4C: or          $t9, $t6, $t8
    ctx->r25 = ctx->r14 | ctx->r24;
    // 0x80061C50: andi        $t7, $s4, 0xFF
    ctx->r15 = ctx->r20 & 0XFF;
    // 0x80061C54: addiu       $s0, $s0, 0x8
    ctx->r16 = ADD32(ctx->r16, 0X8);
    // 0x80061C58: sll         $t6, $t7, 16
    ctx->r14 = S32(ctx->r15 << 16);
    // 0x80061C5C: lui         $at, 0x100
    ctx->r1 = S32(U32(0X100) << 16);
    // 0x80061C60: sw          $t9, 0x4($v1)
    MEM_W(0X4, ctx->r3) = ctx->r25;
    // 0x80061C64: or          $t8, $t6, $at
    ctx->r24 = ctx->r14 | ctx->r1;
    // 0x80061C68: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80061C6C: sw          $t8, 0x0($a0)
    MEM_W(0X0, ctx->r4) = ctx->r24;
    // 0x80061C70: lw          $t9, 0x14($s2)
    ctx->r25 = MEM_W(ctx->r18, 0X14);
    // 0x80061C74: lui         $at, 0x1FFF
    ctx->r1 = S32(U32(0X1FFF) << 16);
    // 0x80061C78: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x80061C7C: and         $t7, $t9, $at
    ctx->r15 = ctx->r25 & ctx->r1;
    // 0x80061C80: sw          $t7, 0x4($a0)
    MEM_W(0X4, ctx->r4) = ctx->r15;
    // 0x80061C84: sw          $zero, 0x40($s2)
    MEM_W(0X40, ctx->r18) = 0;
    // 0x80061C88: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80061C8C: addiu       $s0, $s0, 0x8
    ctx->r16 = ADD32(ctx->r16, 0X8);
    // 0x80061C90: or          $v0, $s0, $zero
    ctx->r2 = ctx->r16 | 0;
    // 0x80061C94: jr          $ra
    {
    gpr jr_target_80061C94 = ctx->r31;
    // 0x80061C98: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    uint32_t jr_target_vram_80061C94 = U32(jr_target_80061C94);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80061C94 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80061C94 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80061C94) {
    case 0x80061BA8u: goto L_80061BA8;
    case 0x80061BF8u: goto L_80061BF8;
    case 0x80061BFCu: goto L_80061BFC;
    case 0x80061C28u: goto L_80061C28;
    default: break;
    }
    if (jr_target_vram_80061C94 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80061C94);
        return;
    }
    return;
    }
    // 0x80061C98: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void static_5_80062234(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_80062234;
L_80062220:
    // 0x80062220: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x80062224: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80062228: sw          $a0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r4;
    // 0x8006222C: jal         0x80062A90
    ctx->r31 = 0x80062234u;
    // 0x80062230: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062234u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062234;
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
    // 0x80062230: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_80062234:
    // 0x80062234: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x80062238: lw          $t6, -0x6950($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X6950);
    // 0x8006223C: lw          $t7, 0x28($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X28);
    // 0x80062240: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x80062244: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x80062248: or          $t8, $t6, $t7
    ctx->r24 = ctx->r14 | ctx->r15;
    // 0x8006224C: sw          $t8, -0x6950($at)
    MEM_W(-0X6950, ctx->r1) = ctx->r24;
    // 0x80062250: jal         0x80062B00
    ctx->r31 = 0x80062258u;
    // 0x80062254: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062258u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062258;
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
    // 0x80062254: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_1:
L_80062258:
    // 0x80062258: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x8006225C: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80062260: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x80062264: jr          $ra
    {
    gpr jr_target_80062264 = ctx->r31;
    // 0x80062268: nop

    uint32_t jr_target_vram_80062264 = U32(jr_target_80062264);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80062264 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80062264 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80062264) {
    case 0x80062234u: goto L_80062234;
    case 0x80062258u: goto L_80062258;
    default: break;
    }
    if (jr_target_vram_80062264 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80062264);
        return;
    }
    return;
    }
    // 0x80062268: nop

;}
RECOMP_FUNC void static_5_80062258(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_80062258;
L_80062220:
    // 0x80062220: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x80062224: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80062228: sw          $a0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r4;
    // 0x8006222C: jal         0x80062A90
    ctx->r31 = 0x80062234u;
    // 0x80062230: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062234u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062234;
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
    // 0x80062230: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_80062234:
    // 0x80062234: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x80062238: lw          $t6, -0x6950($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X6950);
    // 0x8006223C: lw          $t7, 0x28($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X28);
    // 0x80062240: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x80062244: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x80062248: or          $t8, $t6, $t7
    ctx->r24 = ctx->r14 | ctx->r15;
    // 0x8006224C: sw          $t8, -0x6950($at)
    MEM_W(-0X6950, ctx->r1) = ctx->r24;
    // 0x80062250: jal         0x80062B00
    ctx->r31 = 0x80062258u;
    // 0x80062254: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062258u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062258;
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
    // 0x80062254: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_1:
L_80062258:
    // 0x80062258: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x8006225C: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80062260: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x80062264: jr          $ra
    {
    gpr jr_target_80062264 = ctx->r31;
    // 0x80062268: nop

    uint32_t jr_target_vram_80062264 = U32(jr_target_80062264);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80062264 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80062264 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80062264) {
    case 0x80062234u: goto L_80062234;
    case 0x80062258u: goto L_80062258;
    default: break;
    }
    if (jr_target_vram_80062264 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80062264);
        return;
    }
    return;
    }
    // 0x80062268: nop

;}
RECOMP_FUNC void static_5_80062884(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_80062884;
L_80062870:
    // 0x80062870: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x80062874: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80062878: sw          $a0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r4;
    // 0x8006287C: jal         0x80062A90
    ctx->r31 = 0x80062884u;
    // 0x80062880: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062884u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062884;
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
    // 0x80062880: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_80062884:
    // 0x80062884: lw          $t7, 0x28($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X28);
    // 0x80062888: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x8006288C: lw          $t6, -0x6950($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X6950);
    // 0x80062890: addiu       $at, $zero, -0x402
    ctx->r1 = ADD32(0, -0X402);
    // 0x80062894: and         $t8, $t7, $at
    ctx->r24 = ctx->r15 & ctx->r1;
    // 0x80062898: nor         $t9, $t8, $zero
    ctx->r25 = ~(ctx->r24 | 0);
    // 0x8006289C: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x800628A0: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x800628A4: and         $t0, $t6, $t9
    ctx->r8 = ctx->r14 & ctx->r25;
    // 0x800628A8: sw          $t0, -0x6950($at)
    MEM_W(-0X6950, ctx->r1) = ctx->r8;
    // 0x800628AC: jal         0x80062B00
    ctx->r31 = 0x800628B4u;
    // 0x800628B0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x800628B4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_800628B4;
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
    // 0x800628B0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_1:
L_800628B4:
    // 0x800628B4: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x800628B8: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x800628BC: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x800628C0: jr          $ra
    {
    gpr jr_target_800628C0 = ctx->r31;
    // 0x800628C4: nop

    uint32_t jr_target_vram_800628C0 = U32(jr_target_800628C0);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_800628C0 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_800628C0 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_800628C0) {
    case 0x80062884u: goto L_80062884;
    case 0x800628B4u: goto L_800628B4;
    default: break;
    }
    if (jr_target_vram_800628C0 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_800628C0);
        return;
    }
    return;
    }
    // 0x800628C4: nop

;}
RECOMP_FUNC void static_5_800628B4(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_800628B4;
L_80062870:
    // 0x80062870: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x80062874: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80062878: sw          $a0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r4;
    // 0x8006287C: jal         0x80062A90
    ctx->r31 = 0x80062884u;
    // 0x80062880: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062884u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062884;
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
    // 0x80062880: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_80062884:
    // 0x80062884: lw          $t7, 0x28($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X28);
    // 0x80062888: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x8006288C: lw          $t6, -0x6950($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X6950);
    // 0x80062890: addiu       $at, $zero, -0x402
    ctx->r1 = ADD32(0, -0X402);
    // 0x80062894: and         $t8, $t7, $at
    ctx->r24 = ctx->r15 & ctx->r1;
    // 0x80062898: nor         $t9, $t8, $zero
    ctx->r25 = ~(ctx->r24 | 0);
    // 0x8006289C: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x800628A0: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x800628A4: and         $t0, $t6, $t9
    ctx->r8 = ctx->r14 & ctx->r25;
    // 0x800628A8: sw          $t0, -0x6950($at)
    MEM_W(-0X6950, ctx->r1) = ctx->r8;
    // 0x800628AC: jal         0x80062B00
    ctx->r31 = 0x800628B4u;
    // 0x800628B0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x800628B4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_800628B4;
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
    // 0x800628B0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_1:
L_800628B4:
    // 0x800628B4: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x800628B8: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x800628BC: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x800628C0: jr          $ra
    {
    gpr jr_target_800628C0 = ctx->r31;
    // 0x800628C4: nop

    uint32_t jr_target_vram_800628C0 = U32(jr_target_800628C0);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_800628C0 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_800628C0 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_800628C0) {
    case 0x80062884u: goto L_80062884;
    case 0x800628B4u: goto L_800628B4;
    default: break;
    }
    if (jr_target_vram_800628C0 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_800628C0);
        return;
    }
    return;
    }
    // 0x800628C4: nop

;}
RECOMP_FUNC void static_5_80062B38(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_80062B38;
L_80062B20:
    // 0x80062B20: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80062B24: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80062B28: lui         $a0, 0x8008
    ctx->r4 = S32(U32(0X8008) << 16);
    // 0x80062B2C: addiu       $a0, $a0, -0x5370
    ctx->r4 = ADD32(ctx->r4, -0X5370);
    // 0x80062B30: jal         0x80057FD0
    ctx->r31 = 0x80062B38u;
    // 0x80062B34: addiu       $a1, $zero, 0x60
    ctx->r5 = ADD32(0, 0X60);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    _bzero(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062B38u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062B38;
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
    // 0x80062B34: addiu       $a1, $zero, 0x60
    ctx->r5 = ADD32(0, 0X60);
    after_0:
L_80062B38:
    // 0x80062B38: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x80062B3C: addiu       $t6, $t6, -0x5370
    ctx->r14 = ADD32(ctx->r14, -0X5370);
    // 0x80062B40: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x80062B44: sw          $t6, -0x5310($at)
    MEM_W(-0X5310, ctx->r1) = ctx->r14;
    // 0x80062B48: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x80062B4C: addiu       $t7, $t6, 0x30
    ctx->r15 = ADD32(ctx->r14, 0X30);
    // 0x80062B50: sw          $t7, -0x530C($at)
    MEM_W(-0X530C, ctx->r1) = ctx->r15;
    // 0x80062B54: addiu       $t8, $zero, 0x1
    ctx->r24 = ADD32(0, 0X1);
    // 0x80062B58: sh          $t8, 0x32($t6)
    MEM_H(0X32, ctx->r14) = ctx->r24;
    // 0x80062B5C: lui         $t0, 0x8008
    ctx->r8 = S32(U32(0X8008) << 16);
    // 0x80062B60: lw          $t0, -0x5310($t0)
    ctx->r8 = MEM_W(ctx->r8, -0X5310);
    // 0x80062B64: addiu       $t9, $zero, 0x1
    ctx->r25 = ADD32(0, 0X1);
    // 0x80062B68: lui         $t2, 0x8008
    ctx->r10 = S32(U32(0X8008) << 16);
    // 0x80062B6C: sh          $t9, 0x2($t0)
    MEM_H(0X2, ctx->r8) = ctx->r25;
    // 0x80062B70: lw          $t2, -0x530C($t2)
    ctx->r10 = MEM_W(ctx->r10, -0X530C);
    // 0x80062B74: lui         $t1, 0x8000
    ctx->r9 = S32(U32(0X8000) << 16);
    // 0x80062B78: lui         $t4, 0x8008
    ctx->r12 = S32(U32(0X8008) << 16);
    // 0x80062B7C: sw          $t1, 0x4($t2)
    MEM_W(0X4, ctx->r10) = ctx->r9;
    // 0x80062B80: lw          $t4, -0x5310($t4)
    ctx->r12 = MEM_W(ctx->r12, -0X5310);
    // 0x80062B84: lui         $t3, 0x8000
    ctx->r11 = S32(U32(0X8000) << 16);
    // 0x80062B88: lui         $t5, 0x8000
    ctx->r13 = S32(U32(0X8000) << 16);
    // 0x80062B8C: sw          $t3, 0x4($t4)
    MEM_W(0X4, ctx->r12) = ctx->r11;
    // 0x80062B90: lw          $t5, 0x300($t5)
    ctx->r13 = MEM_W(ctx->r13, 0X300);
    // 0x80062B94: bne         $t5, $zero, L_80062BB4
    if (ctx->r13 != 0) {
        // 0x80062B98: nop
    
            goto L_80062BB4;
    }
    // 0x80062B98: nop

    // 0x80062B9C: lui         $t8, 0x8008
    ctx->r24 = S32(U32(0X8008) << 16);
    // 0x80062BA0: lw          $t8, -0x530C($t8)
    ctx->r24 = MEM_W(ctx->r24, -0X530C);
    // 0x80062BA4: lui         $t7, 0x8008
    ctx->r15 = S32(U32(0X8008) << 16);
    // 0x80062BA8: addiu       $t7, $t7, -0x5300
    ctx->r15 = ADD32(ctx->r15, -0X5300);
    // 0x80062BAC: b           L_80062BF4
    // 0x80062BB0: sw          $t7, 0x8($t8)
        MEM_W(0X8, ctx->r24) = ctx->r15;
            goto L_80062BF4;
    // 0x80062BB0: sw          $t7, 0x8($t8)
    MEM_W(0X8, ctx->r24) = ctx->r15;
L_80062BB4:
    // 0x80062BB4: lui         $t6, 0x8000
    ctx->r14 = S32(U32(0X8000) << 16);
    // 0x80062BB8: lw          $t6, 0x300($t6)
    ctx->r14 = MEM_W(ctx->r14, 0X300);
    // 0x80062BBC: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80062BC0: bne         $t6, $at, L_80062BE0
    if (ctx->r14 != ctx->r1) {
        // 0x80062BC4: nop
    
            goto L_80062BE0;
    }
    // 0x80062BC4: nop

    // 0x80062BC8: lui         $t0, 0x8008
    ctx->r8 = S32(U32(0X8008) << 16);
    // 0x80062BCC: lw          $t0, -0x530C($t0)
    ctx->r8 = MEM_W(ctx->r8, -0X530C);
    // 0x80062BD0: lui         $t9, 0x8008
    ctx->r25 = S32(U32(0X8008) << 16);
    // 0x80062BD4: addiu       $t9, $t9, -0x5260
    ctx->r25 = ADD32(ctx->r25, -0X5260);
    // 0x80062BD8: b           L_80062BF4
    // 0x80062BDC: sw          $t9, 0x8($t0)
        MEM_W(0X8, ctx->r8) = ctx->r25;
            goto L_80062BF4;
    // 0x80062BDC: sw          $t9, 0x8($t0)
    MEM_W(0X8, ctx->r8) = ctx->r25;
L_80062BE0:
    // 0x80062BE0: lui         $t2, 0x8008
    ctx->r10 = S32(U32(0X8008) << 16);
    // 0x80062BE4: lw          $t2, -0x530C($t2)
    ctx->r10 = MEM_W(ctx->r10, -0X530C);
    // 0x80062BE8: lui         $t1, 0x8008
    ctx->r9 = S32(U32(0X8008) << 16);
    // 0x80062BEC: addiu       $t1, $t1, -0x52B0
    ctx->r9 = ADD32(ctx->r9, -0X52B0);
    // 0x80062BF0: sw          $t1, 0x8($t2)
    MEM_W(0X8, ctx->r10) = ctx->r9;
L_80062BF4:
    // 0x80062BF4: lui         $t4, 0x8008
    ctx->r12 = S32(U32(0X8008) << 16);
    // 0x80062BF8: lw          $t4, -0x530C($t4)
    ctx->r12 = MEM_W(ctx->r12, -0X530C);
    // 0x80062BFC: addiu       $t3, $zero, 0x20
    ctx->r11 = ADD32(0, 0X20);
    // 0x80062C00: lui         $t5, 0x8008
    ctx->r13 = S32(U32(0X8008) << 16);
    // 0x80062C04: sh          $t3, 0x0($t4)
    MEM_H(0X0, ctx->r12) = ctx->r11;
    // 0x80062C08: lw          $t5, -0x530C($t5)
    ctx->r13 = MEM_W(ctx->r13, -0X530C);
    // 0x80062C0C: lui         $t6, 0xA440
    ctx->r14 = S32(U32(0XA440) << 16);
    // 0x80062C10: lw          $t7, 0x8($t5)
    ctx->r15 = MEM_W(ctx->r13, 0X8);
    // 0x80062C14: lw          $t8, 0x4($t7)
    ctx->r24 = MEM_W(ctx->r15, 0X4);
    // 0x80062C18: sw          $t8, 0xC($t5)
    MEM_W(0XC, ctx->r13) = ctx->r24;
    // 0x80062C1C: lw          $t9, 0x10($t6)
    ctx->r25 = MEM_W(ctx->r14, 0X10);
    // 0x80062C20: sltiu       $at, $t9, 0xB
    ctx->r1 = ctx->r25 < 0XB ? 1 : 0;
    // 0x80062C24: bne         $at, $zero, L_80062C40
    if (ctx->r1 != 0) {
        // 0x80062C28: nop
    
            goto L_80062C40;
    }
    // 0x80062C28: nop

L_80062C2C:
    // 0x80062C2C: lui         $t0, 0xA440
    ctx->r8 = S32(U32(0XA440) << 16);
    // 0x80062C30: lw          $t1, 0x10($t0)
    ctx->r9 = MEM_W(ctx->r8, 0X10);
    // 0x80062C34: sltiu       $at, $t1, 0xB
    ctx->r1 = ctx->r9 < 0XB ? 1 : 0;
    // 0x80062C38: beq         $at, $zero, L_80062C2C
    if (ctx->r1 == 0) {
        // 0x80062C3C: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x80062C38u)
            goto L_80062C2C;
    }
    // 0x80062C3C: nop

L_80062C40:
    // 0x80062C40: lui         $t2, 0xA440
    ctx->r10 = S32(U32(0XA440) << 16);
    // 0x80062C44: jal         0x80062C60
    ctx->r31 = 0x80062C4Cu;
    // 0x80062C48: sw          $zero, 0x0($t2)
    MEM_W(0X0, ctx->r10) = 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062C60)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062C4Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062C4C;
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
    // 0x80062C48: sw          $zero, 0x0($t2)
    MEM_W(0X0, ctx->r10) = 0;
    after_1:
L_80062C4C:
    // 0x80062C4C: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80062C50: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x80062C54: jr          $ra
    {
    gpr jr_target_80062C54 = ctx->r31;
    // 0x80062C58: nop

    uint32_t jr_target_vram_80062C54 = U32(jr_target_80062C54);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80062C54 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80062C54 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80062C54) {
    case 0x80062B38u: goto L_80062B38;
    case 0x80062BB4u: goto L_80062BB4;
    case 0x80062BE0u: goto L_80062BE0;
    case 0x80062BF4u: goto L_80062BF4;
    case 0x80062C2Cu: goto L_80062C2C;
    case 0x80062C40u: goto L_80062C40;
    case 0x80062C4Cu: goto L_80062C4C;
    default: break;
    }
    if (jr_target_vram_80062C54 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80062C54);
        return;
    }
    return;
    }
    // 0x80062C58: nop

;}
RECOMP_FUNC void static_5_80062C4C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_80062C4C;
L_80062B20:
    // 0x80062B20: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80062B24: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80062B28: lui         $a0, 0x8008
    ctx->r4 = S32(U32(0X8008) << 16);
    // 0x80062B2C: addiu       $a0, $a0, -0x5370
    ctx->r4 = ADD32(ctx->r4, -0X5370);
    // 0x80062B30: jal         0x80057FD0
    ctx->r31 = 0x80062B38u;
    // 0x80062B34: addiu       $a1, $zero, 0x60
    ctx->r5 = ADD32(0, 0X60);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    _bzero(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062B38u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062B38;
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
    // 0x80062B34: addiu       $a1, $zero, 0x60
    ctx->r5 = ADD32(0, 0X60);
    after_0:
L_80062B38:
    // 0x80062B38: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x80062B3C: addiu       $t6, $t6, -0x5370
    ctx->r14 = ADD32(ctx->r14, -0X5370);
    // 0x80062B40: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x80062B44: sw          $t6, -0x5310($at)
    MEM_W(-0X5310, ctx->r1) = ctx->r14;
    // 0x80062B48: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x80062B4C: addiu       $t7, $t6, 0x30
    ctx->r15 = ADD32(ctx->r14, 0X30);
    // 0x80062B50: sw          $t7, -0x530C($at)
    MEM_W(-0X530C, ctx->r1) = ctx->r15;
    // 0x80062B54: addiu       $t8, $zero, 0x1
    ctx->r24 = ADD32(0, 0X1);
    // 0x80062B58: sh          $t8, 0x32($t6)
    MEM_H(0X32, ctx->r14) = ctx->r24;
    // 0x80062B5C: lui         $t0, 0x8008
    ctx->r8 = S32(U32(0X8008) << 16);
    // 0x80062B60: lw          $t0, -0x5310($t0)
    ctx->r8 = MEM_W(ctx->r8, -0X5310);
    // 0x80062B64: addiu       $t9, $zero, 0x1
    ctx->r25 = ADD32(0, 0X1);
    // 0x80062B68: lui         $t2, 0x8008
    ctx->r10 = S32(U32(0X8008) << 16);
    // 0x80062B6C: sh          $t9, 0x2($t0)
    MEM_H(0X2, ctx->r8) = ctx->r25;
    // 0x80062B70: lw          $t2, -0x530C($t2)
    ctx->r10 = MEM_W(ctx->r10, -0X530C);
    // 0x80062B74: lui         $t1, 0x8000
    ctx->r9 = S32(U32(0X8000) << 16);
    // 0x80062B78: lui         $t4, 0x8008
    ctx->r12 = S32(U32(0X8008) << 16);
    // 0x80062B7C: sw          $t1, 0x4($t2)
    MEM_W(0X4, ctx->r10) = ctx->r9;
    // 0x80062B80: lw          $t4, -0x5310($t4)
    ctx->r12 = MEM_W(ctx->r12, -0X5310);
    // 0x80062B84: lui         $t3, 0x8000
    ctx->r11 = S32(U32(0X8000) << 16);
    // 0x80062B88: lui         $t5, 0x8000
    ctx->r13 = S32(U32(0X8000) << 16);
    // 0x80062B8C: sw          $t3, 0x4($t4)
    MEM_W(0X4, ctx->r12) = ctx->r11;
    // 0x80062B90: lw          $t5, 0x300($t5)
    ctx->r13 = MEM_W(ctx->r13, 0X300);
    // 0x80062B94: bne         $t5, $zero, L_80062BB4
    if (ctx->r13 != 0) {
        // 0x80062B98: nop
    
            goto L_80062BB4;
    }
    // 0x80062B98: nop

    // 0x80062B9C: lui         $t8, 0x8008
    ctx->r24 = S32(U32(0X8008) << 16);
    // 0x80062BA0: lw          $t8, -0x530C($t8)
    ctx->r24 = MEM_W(ctx->r24, -0X530C);
    // 0x80062BA4: lui         $t7, 0x8008
    ctx->r15 = S32(U32(0X8008) << 16);
    // 0x80062BA8: addiu       $t7, $t7, -0x5300
    ctx->r15 = ADD32(ctx->r15, -0X5300);
    // 0x80062BAC: b           L_80062BF4
    // 0x80062BB0: sw          $t7, 0x8($t8)
        MEM_W(0X8, ctx->r24) = ctx->r15;
            goto L_80062BF4;
    // 0x80062BB0: sw          $t7, 0x8($t8)
    MEM_W(0X8, ctx->r24) = ctx->r15;
L_80062BB4:
    // 0x80062BB4: lui         $t6, 0x8000
    ctx->r14 = S32(U32(0X8000) << 16);
    // 0x80062BB8: lw          $t6, 0x300($t6)
    ctx->r14 = MEM_W(ctx->r14, 0X300);
    // 0x80062BBC: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x80062BC0: bne         $t6, $at, L_80062BE0
    if (ctx->r14 != ctx->r1) {
        // 0x80062BC4: nop
    
            goto L_80062BE0;
    }
    // 0x80062BC4: nop

    // 0x80062BC8: lui         $t0, 0x8008
    ctx->r8 = S32(U32(0X8008) << 16);
    // 0x80062BCC: lw          $t0, -0x530C($t0)
    ctx->r8 = MEM_W(ctx->r8, -0X530C);
    // 0x80062BD0: lui         $t9, 0x8008
    ctx->r25 = S32(U32(0X8008) << 16);
    // 0x80062BD4: addiu       $t9, $t9, -0x5260
    ctx->r25 = ADD32(ctx->r25, -0X5260);
    // 0x80062BD8: b           L_80062BF4
    // 0x80062BDC: sw          $t9, 0x8($t0)
        MEM_W(0X8, ctx->r8) = ctx->r25;
            goto L_80062BF4;
    // 0x80062BDC: sw          $t9, 0x8($t0)
    MEM_W(0X8, ctx->r8) = ctx->r25;
L_80062BE0:
    // 0x80062BE0: lui         $t2, 0x8008
    ctx->r10 = S32(U32(0X8008) << 16);
    // 0x80062BE4: lw          $t2, -0x530C($t2)
    ctx->r10 = MEM_W(ctx->r10, -0X530C);
    // 0x80062BE8: lui         $t1, 0x8008
    ctx->r9 = S32(U32(0X8008) << 16);
    // 0x80062BEC: addiu       $t1, $t1, -0x52B0
    ctx->r9 = ADD32(ctx->r9, -0X52B0);
    // 0x80062BF0: sw          $t1, 0x8($t2)
    MEM_W(0X8, ctx->r10) = ctx->r9;
L_80062BF4:
    // 0x80062BF4: lui         $t4, 0x8008
    ctx->r12 = S32(U32(0X8008) << 16);
    // 0x80062BF8: lw          $t4, -0x530C($t4)
    ctx->r12 = MEM_W(ctx->r12, -0X530C);
    // 0x80062BFC: addiu       $t3, $zero, 0x20
    ctx->r11 = ADD32(0, 0X20);
    // 0x80062C00: lui         $t5, 0x8008
    ctx->r13 = S32(U32(0X8008) << 16);
    // 0x80062C04: sh          $t3, 0x0($t4)
    MEM_H(0X0, ctx->r12) = ctx->r11;
    // 0x80062C08: lw          $t5, -0x530C($t5)
    ctx->r13 = MEM_W(ctx->r13, -0X530C);
    // 0x80062C0C: lui         $t6, 0xA440
    ctx->r14 = S32(U32(0XA440) << 16);
    // 0x80062C10: lw          $t7, 0x8($t5)
    ctx->r15 = MEM_W(ctx->r13, 0X8);
    // 0x80062C14: lw          $t8, 0x4($t7)
    ctx->r24 = MEM_W(ctx->r15, 0X4);
    // 0x80062C18: sw          $t8, 0xC($t5)
    MEM_W(0XC, ctx->r13) = ctx->r24;
    // 0x80062C1C: lw          $t9, 0x10($t6)
    ctx->r25 = MEM_W(ctx->r14, 0X10);
    // 0x80062C20: sltiu       $at, $t9, 0xB
    ctx->r1 = ctx->r25 < 0XB ? 1 : 0;
    // 0x80062C24: bne         $at, $zero, L_80062C40
    if (ctx->r1 != 0) {
        // 0x80062C28: nop
    
            goto L_80062C40;
    }
    // 0x80062C28: nop

L_80062C2C:
    // 0x80062C2C: lui         $t0, 0xA440
    ctx->r8 = S32(U32(0XA440) << 16);
    // 0x80062C30: lw          $t1, 0x10($t0)
    ctx->r9 = MEM_W(ctx->r8, 0X10);
    // 0x80062C34: sltiu       $at, $t1, 0xB
    ctx->r1 = ctx->r9 < 0XB ? 1 : 0;
    // 0x80062C38: beq         $at, $zero, L_80062C2C
    if (ctx->r1 == 0) {
        // 0x80062C3C: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x80062C38u)
            goto L_80062C2C;
    }
    // 0x80062C3C: nop

L_80062C40:
    // 0x80062C40: lui         $t2, 0xA440
    ctx->r10 = S32(U32(0XA440) << 16);
    // 0x80062C44: jal         0x80062C60
    ctx->r31 = 0x80062C4Cu;
    // 0x80062C48: sw          $zero, 0x0($t2)
    MEM_W(0X0, ctx->r10) = 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062C60)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062C4Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062C4C;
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
    // 0x80062C48: sw          $zero, 0x0($t2)
    MEM_W(0X0, ctx->r10) = 0;
    after_1:
L_80062C4C:
    // 0x80062C4C: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80062C50: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x80062C54: jr          $ra
    {
    gpr jr_target_80062C54 = ctx->r31;
    // 0x80062C58: nop

    uint32_t jr_target_vram_80062C54 = U32(jr_target_80062C54);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80062C54 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80062C54 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80062C54) {
    case 0x80062B38u: goto L_80062B38;
    case 0x80062BB4u: goto L_80062BB4;
    case 0x80062BE0u: goto L_80062BE0;
    case 0x80062BF4u: goto L_80062BF4;
    case 0x80062C2Cu: goto L_80062C2C;
    case 0x80062C40u: goto L_80062C40;
    case 0x80062C4Cu: goto L_80062C4C;
    default: break;
    }
    if (jr_target_vram_80062C54 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80062C54);
        return;
    }
    return;
    }
    // 0x80062C58: nop

;}
RECOMP_FUNC void static_5_80062C94(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_80062C94;
L_80062C60:
    // 0x80062C60: addiu       $sp, $sp, -0x48
    ctx->r29 = ADD32(ctx->r29, -0X48);
    // 0x80062C64: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x80062C68: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80062C6C: lui         $s0, 0x8008
    ctx->r16 = S32(U32(0X8008) << 16);
    // 0x80062C70: lui         $t6, 0xA440
    ctx->r14 = S32(U32(0XA440) << 16);
    // 0x80062C74: lw          $s0, -0x530C($s0)
    ctx->r16 = MEM_W(ctx->r16, -0X530C);
    // 0x80062C78: lw          $t7, 0x10($t6)
    ctx->r15 = MEM_W(ctx->r14, 0X10);
    // 0x80062C7C: lw          $a1, 0x8($s0)
    ctx->r5 = MEM_W(ctx->r16, 0X8);
    // 0x80062C80: andi        $t8, $t7, 0x1
    ctx->r24 = ctx->r15 & 0X1;
    // 0x80062C84: sw          $t8, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r24;
    // 0x80062C88: lw          $a0, 0x4($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X4);
    // 0x80062C8C: jal         0x80059090
    ctx->r31 = 0x80062C94u;
    // 0x80062C90: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80059090)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062C94u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062C94;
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
    // 0x80062C90: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    after_0:
L_80062C94:
    // 0x80062C94: lw          $t9, 0x2C($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X2C);
    // 0x80062C98: lw          $a1, 0x44($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X44);
    // 0x80062C9C: lhu         $t2, 0x0($s0)
    ctx->r10 = MEM_HU(ctx->r16, 0X0);
    // 0x80062CA0: sll         $t0, $t9, 2
    ctx->r8 = S32(ctx->r25 << 2);
    // 0x80062CA4: addu        $t0, $t0, $t9
    ctx->r8 = ADD32(ctx->r8, ctx->r25);
    // 0x80062CA8: sll         $t0, $t0, 2
    ctx->r8 = S32(ctx->r8 << 2);
    // 0x80062CAC: addu        $a2, $a1, $t0
    ctx->r6 = ADD32(ctx->r5, ctx->r8);
    // 0x80062CB0: lw          $t1, 0x28($a2)
    ctx->r9 = MEM_W(ctx->r6, 0X28);
    // 0x80062CB4: andi        $t3, $t2, 0x2
    ctx->r11 = ctx->r10 & 0X2;
    // 0x80062CB8: beq         $t3, $zero, L_80062CDC
    if (ctx->r11 == 0) {
        // 0x80062CBC: addu        $a0, $t1, $v0
        ctx->r4 = ADD32(ctx->r9, ctx->r2);
            goto L_80062CDC;
    }
    // 0x80062CBC: addu        $a0, $t1, $v0
    ctx->r4 = ADD32(ctx->r9, ctx->r2);
    // 0x80062CC0: lw          $t5, 0x20($a1)
    ctx->r13 = MEM_W(ctx->r5, 0X20);
    // 0x80062CC4: lw          $t4, 0x20($s0)
    ctx->r12 = MEM_W(ctx->r16, 0X20);
    // 0x80062CC8: addiu       $at, $zero, -0x1000
    ctx->r1 = ADD32(0, -0X1000);
    // 0x80062CCC: and         $t6, $t5, $at
    ctx->r14 = ctx->r13 & ctx->r1;
    // 0x80062CD0: or          $t7, $t4, $t6
    ctx->r15 = ctx->r12 | ctx->r14;
    // 0x80062CD4: b           L_80062CE4
    // 0x80062CD8: sw          $t7, 0x20($s0)
        MEM_W(0X20, ctx->r16) = ctx->r15;
            goto L_80062CE4;
    // 0x80062CD8: sw          $t7, 0x20($s0)
    MEM_W(0X20, ctx->r16) = ctx->r15;
L_80062CDC:
    // 0x80062CDC: lw          $t8, 0x20($a1)
    ctx->r24 = MEM_W(ctx->r5, 0X20);
    // 0x80062CE0: sw          $t8, 0x20($s0)
    MEM_W(0X20, ctx->r16) = ctx->r24;
L_80062CE4:
    // 0x80062CE4: lhu         $t9, 0x0($s0)
    ctx->r25 = MEM_HU(ctx->r16, 0X0);
    // 0x80062CE8: andi        $t0, $t9, 0x4
    ctx->r8 = ctx->r25 & 0X4;
    // 0x80062CEC: beql        $t0, $zero, L_80062DC4
    if (ctx->r8 == 0) {
        // 0x80062CF0: lw          $t6, 0x2C($a2)
        ctx->r14 = MEM_W(ctx->r6, 0X2C);
            goto L_80062DC4;
    }
    goto skip_0;
    // 0x80062CF0: lw          $t6, 0x2C($a2)
    ctx->r14 = MEM_W(ctx->r6, 0X2C);
    skip_0:
    // 0x80062CF4: lw          $v1, 0x2C($a2)
    ctx->r3 = MEM_W(ctx->r6, 0X2C);
    // 0x80062CF8: lwc1        $f4, 0x24($s0)
    ctx->f4.u32l = MEM_W(ctx->r16, 0X24);
    // 0x80062CFC: lui         $at, 0x4F80
    ctx->r1 = S32(U32(0X4F80) << 16);
    // 0x80062D00: andi        $t1, $v1, 0xFFF
    ctx->r9 = ctx->r3 & 0XFFF;
    // 0x80062D04: mtc1        $t1, $f6
    ctx->f6.u32l = ctx->r9;
    // 0x80062D08: bgez        $t1, L_80062D1C
    if (SIGNED(ctx->r9) >= 0) {
        // 0x80062D0C: cvt.s.w     $f8, $f6
        CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.fl = CVT_S_W(ctx->f6.u32l);
            goto L_80062D1C;
    }
    // 0x80062D0C: cvt.s.w     $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.fl = CVT_S_W(ctx->f6.u32l);
    // 0x80062D10: mtc1        $at, $f10
    ctx->f10.u32l = ctx->r1;
    // 0x80062D14: nop

    // 0x80062D18: add.s       $f8, $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f10.fl;
L_80062D1C:
    // 0x80062D1C: mul.s       $f16, $f4, $f8
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f16.fl = MUL_S(ctx->f4.fl, ctx->f8.fl);
    // 0x80062D20: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80062D24: lui         $at, 0x4F00
    ctx->r1 = S32(U32(0X4F00) << 16);
    // 0x80062D28: cfc1        $t2, $FpcCsr
    ctx->r10 = get_cop1_cs();
    // 0x80062D2C: ctc1        $v0, $FpcCsr
    set_cop1_cs(ctx->r2);
    // 0x80062D30: nop

    // 0x80062D34: cvt.w.s     $f18, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    ctx->f18.u32l = CVT_W_S(ctx->f16.fl);
    // 0x80062D38: cfc1        $v0, $FpcCsr
    ctx->r2 = get_cop1_cs();
    // 0x80062D3C: nop

    // 0x80062D40: andi        $v0, $v0, 0x78
    ctx->r2 = ctx->r2 & 0X78;
    // 0x80062D44: beql        $v0, $zero, L_80062D94
    if (ctx->r2 == 0) {
        // 0x80062D48: mfc1        $v0, $f18
        ctx->r2 = (int32_t)ctx->f18.u32l;
            goto L_80062D94;
    }
    goto skip_1;
    // 0x80062D48: mfc1        $v0, $f18
    ctx->r2 = (int32_t)ctx->f18.u32l;
    skip_1:
    // 0x80062D4C: mtc1        $at, $f18
    ctx->f18.u32l = ctx->r1;
    // 0x80062D50: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80062D54: sub.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = ctx->f16.fl - ctx->f18.fl;
    // 0x80062D58: ctc1        $v0, $FpcCsr
    set_cop1_cs(ctx->r2);
    // 0x80062D5C: nop

    // 0x80062D60: cvt.w.s     $f18, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    ctx->f18.u32l = CVT_W_S(ctx->f18.fl);
    // 0x80062D64: cfc1        $v0, $FpcCsr
    ctx->r2 = get_cop1_cs();
    // 0x80062D68: nop

    // 0x80062D6C: andi        $v0, $v0, 0x78
    ctx->r2 = ctx->r2 & 0X78;
    // 0x80062D70: bne         $v0, $zero, L_80062D88
    if (ctx->r2 != 0) {
        // 0x80062D74: nop
    
            goto L_80062D88;
    }
    // 0x80062D74: nop

    // 0x80062D78: mfc1        $v0, $f18
    ctx->r2 = (int32_t)ctx->f18.u32l;
    // 0x80062D7C: lui         $at, 0x8000
    ctx->r1 = S32(U32(0X8000) << 16);
    // 0x80062D80: b           L_80062DA0
    // 0x80062D84: or          $v0, $v0, $at
        ctx->r2 = ctx->r2 | ctx->r1;
            goto L_80062DA0;
    // 0x80062D84: or          $v0, $v0, $at
    ctx->r2 = ctx->r2 | ctx->r1;
L_80062D88:
    // 0x80062D88: b           L_80062DA0
    // 0x80062D8C: addiu       $v0, $zero, -0x1
        ctx->r2 = ADD32(0, -0X1);
            goto L_80062DA0;
    // 0x80062D8C: addiu       $v0, $zero, -0x1
    ctx->r2 = ADD32(0, -0X1);
    // 0x80062D90: mfc1        $v0, $f18
    ctx->r2 = (int32_t)ctx->f18.u32l;
L_80062D94:
    // 0x80062D94: nop

    // 0x80062D98: bltz        $v0, L_80062D88
    if (SIGNED(ctx->r2) < 0) {
        // 0x80062D9C: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x80062D98u)
            goto L_80062D88;
    }
    // 0x80062D9C: nop

L_80062DA0:
    // 0x80062DA0: sw          $v0, 0x2C($s0)
    MEM_W(0X2C, ctx->r16) = ctx->r2;
    // 0x80062DA4: lw          $t3, 0x2C($a2)
    ctx->r11 = MEM_W(ctx->r6, 0X2C);
    // 0x80062DA8: addiu       $at, $zero, -0x1000
    ctx->r1 = ADD32(0, -0X1000);
    // 0x80062DAC: ctc1        $t2, $FpcCsr
    set_cop1_cs(ctx->r10);
    // 0x80062DB0: and         $t5, $t3, $at
    ctx->r13 = ctx->r11 & ctx->r1;
    // 0x80062DB4: or          $t4, $v0, $t5
    ctx->r12 = ctx->r2 | ctx->r13;
    // 0x80062DB8: b           L_80062DC8
    // 0x80062DBC: sw          $t4, 0x2C($s0)
        MEM_W(0X2C, ctx->r16) = ctx->r12;
            goto L_80062DC8;
    // 0x80062DBC: sw          $t4, 0x2C($s0)
    MEM_W(0X2C, ctx->r16) = ctx->r12;
    // 0x80062DC0: lw          $t6, 0x2C($a2)
    ctx->r14 = MEM_W(ctx->r6, 0X2C);
L_80062DC4:
    // 0x80062DC4: sw          $t6, 0x2C($s0)
    MEM_W(0X2C, ctx->r16) = ctx->r14;
L_80062DC8:
    // 0x80062DC8: lui         $v0, 0x8008
    ctx->r2 = S32(U32(0X8008) << 16);
    // 0x80062DCC: lw          $v0, -0x5154($v0)
    ctx->r2 = MEM_W(ctx->r2, -0X5154);
    // 0x80062DD0: lw          $t7, 0x30($a2)
    ctx->r15 = MEM_W(ctx->r6, 0X30);
    // 0x80062DD4: sll         $t8, $v0, 16
    ctx->r24 = S32(ctx->r2 << 16);
    // 0x80062DD8: subu        $t9, $t7, $t8
    ctx->r25 = SUB32(ctx->r15, ctx->r24);
    // 0x80062DDC: addu        $t0, $t9, $v0
    ctx->r8 = ADD32(ctx->r25, ctx->r2);
    // 0x80062DE0: sw          $t0, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r8;
    // 0x80062DE4: lhu         $v1, 0x0($s0)
    ctx->r3 = MEM_HU(ctx->r16, 0X0);
    // 0x80062DE8: lw          $a3, 0x1C($a1)
    ctx->r7 = MEM_W(ctx->r5, 0X1C);
    // 0x80062DEC: andi        $t1, $v1, 0x20
    ctx->r9 = ctx->r3 & 0X20;
    // 0x80062DF0: beq         $t1, $zero, L_80062DFC
    if (ctx->r9 == 0) {
        // 0x80062DF4: andi        $t2, $v1, 0x40
        ctx->r10 = ctx->r3 & 0X40;
            goto L_80062DFC;
    }
    // 0x80062DF4: andi        $t2, $v1, 0x40
    ctx->r10 = ctx->r3 & 0X40;
    // 0x80062DF8: or          $a3, $zero, $zero
    ctx->r7 = 0 | 0;
L_80062DFC:
    // 0x80062DFC: beql        $t2, $zero, L_80062E34
    if (ctx->r10 == 0) {
        // 0x80062E00: andi        $t3, $v1, 0x80
        ctx->r11 = ctx->r3 & 0X80;
            goto L_80062E34;
    }
    goto skip_2;
    // 0x80062E00: andi        $t3, $v1, 0x80
    ctx->r11 = ctx->r3 & 0X80;
    skip_2:
    // 0x80062E04: sw          $zero, 0x2C($s0)
    MEM_W(0X2C, ctx->r16) = 0;
    // 0x80062E08: lw          $a0, 0x4($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X4);
    // 0x80062E0C: sw          $a3, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r7;
    // 0x80062E10: sw          $a2, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r6;
    // 0x80062E14: jal         0x80059090
    ctx->r31 = 0x80062E1Cu;
    // 0x80062E18: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80059090)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062E1Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062E1C;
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
    // 0x80062E18: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    after_1:
L_80062E1C:
    // 0x80062E1C: lw          $a1, 0x44($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X44);
    // 0x80062E20: lw          $a2, 0x24($sp)
    ctx->r6 = MEM_W(ctx->r29, 0X24);
    // 0x80062E24: lw          $a3, 0x38($sp)
    ctx->r7 = MEM_W(ctx->r29, 0X38);
    // 0x80062E28: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x80062E2C: lhu         $v1, 0x0($s0)
    ctx->r3 = MEM_HU(ctx->r16, 0X0);
    // 0x80062E30: andi        $t3, $v1, 0x80
    ctx->r11 = ctx->r3 & 0X80;
L_80062E34:
    // 0x80062E34: beql        $t3, $zero, L_80062E78
    if (ctx->r11 == 0) {
        // 0x80062E38: lui         $t7, 0xA440
        ctx->r15 = S32(U32(0XA440) << 16);
            goto L_80062E78;
    }
    goto skip_3;
    // 0x80062E38: lui         $t7, 0xA440
    ctx->r15 = S32(U32(0XA440) << 16);
    skip_3:
    // 0x80062E3C: lhu         $t5, 0x28($s0)
    ctx->r13 = MEM_HU(ctx->r16, 0X28);
    // 0x80062E40: lui         $at, 0x3FF
    ctx->r1 = S32(U32(0X3FF) << 16);
    // 0x80062E44: lw          $a0, 0x4($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X4);
    // 0x80062E48: sll         $t4, $t5, 16
    ctx->r12 = S32(ctx->r13 << 16);
    // 0x80062E4C: and         $t6, $t4, $at
    ctx->r14 = ctx->r12 & ctx->r1;
    // 0x80062E50: sw          $t6, 0x2C($s0)
    MEM_W(0X2C, ctx->r16) = ctx->r14;
    // 0x80062E54: sw          $a3, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r7;
    // 0x80062E58: sw          $a2, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r6;
    // 0x80062E5C: jal         0x80059090
    ctx->r31 = 0x80062E64u;
    // 0x80062E60: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80059090)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062E64u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062E64;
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
    // 0x80062E60: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    after_2:
L_80062E64:
    // 0x80062E64: lw          $a1, 0x44($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X44);
    // 0x80062E68: lw          $a2, 0x24($sp)
    ctx->r6 = MEM_W(ctx->r29, 0X24);
    // 0x80062E6C: lw          $a3, 0x38($sp)
    ctx->r7 = MEM_W(ctx->r29, 0X38);
    // 0x80062E70: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x80062E74: lui         $t7, 0xA440
    ctx->r15 = S32(U32(0XA440) << 16);
L_80062E78:
    // 0x80062E78: sw          $a0, 0x4($t7)
    MEM_W(0X4, ctx->r15) = ctx->r4;
    // 0x80062E7C: lw          $t8, 0x8($a1)
    ctx->r24 = MEM_W(ctx->r5, 0X8);
    // 0x80062E80: lui         $t9, 0xA440
    ctx->r25 = S32(U32(0XA440) << 16);
    // 0x80062E84: lui         $t1, 0xA440
    ctx->r9 = S32(U32(0XA440) << 16);
    // 0x80062E88: sw          $t8, 0x8($t9)
    MEM_W(0X8, ctx->r25) = ctx->r24;
    // 0x80062E8C: lw          $t0, 0xC($a1)
    ctx->r8 = MEM_W(ctx->r5, 0XC);
    // 0x80062E90: lui         $t3, 0xA440
    ctx->r11 = S32(U32(0XA440) << 16);
    // 0x80062E94: lui         $t4, 0xA440
    ctx->r12 = S32(U32(0XA440) << 16);
    // 0x80062E98: sw          $t0, 0x14($t1)
    MEM_W(0X14, ctx->r9) = ctx->r8;
    // 0x80062E9C: lw          $t2, 0x10($a1)
    ctx->r10 = MEM_W(ctx->r5, 0X10);
    // 0x80062EA0: lui         $t8, 0xA440
    ctx->r24 = S32(U32(0XA440) << 16);
    // 0x80062EA4: lui         $t0, 0xA440
    ctx->r8 = S32(U32(0XA440) << 16);
    // 0x80062EA8: sw          $t2, 0x18($t3)
    MEM_W(0X18, ctx->r11) = ctx->r10;
    // 0x80062EAC: lw          $t5, 0x14($a1)
    ctx->r13 = MEM_W(ctx->r5, 0X14);
    // 0x80062EB0: lui         $t2, 0xA440
    ctx->r10 = S32(U32(0XA440) << 16);
    // 0x80062EB4: lui         $v0, 0x8008
    ctx->r2 = S32(U32(0X8008) << 16);
    // 0x80062EB8: sw          $t5, 0x1C($t4)
    MEM_W(0X1C, ctx->r12) = ctx->r13;
    // 0x80062EBC: lw          $t6, 0x18($a1)
    ctx->r14 = MEM_W(ctx->r5, 0X18);
    // 0x80062EC0: lui         $t5, 0xA440
    ctx->r13 = S32(U32(0XA440) << 16);
    // 0x80062EC4: addiu       $v0, $v0, -0x5310
    ctx->r2 = ADD32(ctx->r2, -0X5310);
    // 0x80062EC8: sw          $t6, 0x20($t7)
    MEM_W(0X20, ctx->r15) = ctx->r14;
    // 0x80062ECC: sw          $a3, 0x24($t8)
    MEM_W(0X24, ctx->r24) = ctx->r7;
    // 0x80062ED0: lw          $t9, 0x34($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X34);
    // 0x80062ED4: lui         $t6, 0xA440
    ctx->r14 = S32(U32(0XA440) << 16);
    // 0x80062ED8: lui         $v1, 0x8008
    ctx->r3 = S32(U32(0X8008) << 16);
    // 0x80062EDC: sw          $t9, 0x28($t0)
    MEM_W(0X28, ctx->r8) = ctx->r25;
    // 0x80062EE0: lw          $t1, 0x34($a2)
    ctx->r9 = MEM_W(ctx->r6, 0X34);
    // 0x80062EE4: addiu       $v1, $v1, -0x530C
    ctx->r3 = ADD32(ctx->r3, -0X530C);
    // 0x80062EE8: sw          $t1, 0x2C($t2)
    MEM_W(0X2C, ctx->r10) = ctx->r9;
    // 0x80062EEC: lw          $t3, 0x38($a2)
    ctx->r11 = MEM_W(ctx->r6, 0X38);
    // 0x80062EF0: sw          $t3, 0xC($t5)
    MEM_W(0XC, ctx->r13) = ctx->r11;
    // 0x80062EF4: lw          $t4, 0x20($s0)
    ctx->r12 = MEM_W(ctx->r16, 0X20);
    // 0x80062EF8: or          $t3, $s0, $zero
    ctx->r11 = ctx->r16 | 0;
    // 0x80062EFC: sw          $t4, 0x30($t6)
    MEM_W(0X30, ctx->r14) = ctx->r12;
    // 0x80062F00: lw          $t7, 0x2C($s0)
    ctx->r15 = MEM_W(ctx->r16, 0X2C);
    // 0x80062F04: addiu       $t4, $s0, 0x30
    ctx->r12 = ADD32(ctx->r16, 0X30);
    // 0x80062F08: sw          $t7, 0x34($t8)
    MEM_W(0X34, ctx->r24) = ctx->r15;
    // 0x80062F0C: lw          $t9, 0xC($s0)
    ctx->r25 = MEM_W(ctx->r16, 0XC);
    // 0x80062F10: sw          $t9, 0x0($t0)
    MEM_W(0X0, ctx->r8) = ctx->r25;
    // 0x80062F14: lw          $t2, 0x0($v0)
    ctx->r10 = MEM_W(ctx->r2, 0X0);
    // 0x80062F18: sw          $s0, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r16;
    // 0x80062F1C: sw          $t2, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r10;
L_80062F20:
    // 0x80062F20: lw          $at, 0x0($t3)
    ctx->r1 = MEM_W(ctx->r11, 0X0);
    // 0x80062F24: addiu       $t3, $t3, 0xC
    ctx->r11 = ADD32(ctx->r11, 0XC);
    // 0x80062F28: addiu       $t2, $t2, 0xC
    ctx->r10 = ADD32(ctx->r10, 0XC);
    // 0x80062F2C: sw          $at, -0xC($t2)
    MEM_W(-0XC, ctx->r10) = ctx->r1;
    // 0x80062F30: lw          $at, -0x8($t3)
    ctx->r1 = MEM_W(ctx->r11, -0X8);
    // 0x80062F34: sw          $at, -0x8($t2)
    MEM_W(-0X8, ctx->r10) = ctx->r1;
    // 0x80062F38: lw          $at, -0x4($t3)
    ctx->r1 = MEM_W(ctx->r11, -0X4);
    // 0x80062F3C: bne         $t3, $t4, L_80062F20
    if (ctx->r11 != ctx->r12) {
        // 0x80062F40: sw          $at, -0x4($t2)
        MEM_W(-0X4, ctx->r10) = ctx->r1;
        RECOMP_LOOP_CHECKPOINT_VRAM(0x80062F3Cu)
            goto L_80062F20;
    }
    // 0x80062F40: sw          $at, -0x4($t2)
    MEM_W(-0X4, ctx->r10) = ctx->r1;
    // 0x80062F44: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80062F48: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80062F4C: addiu       $sp, $sp, 0x48
    ctx->r29 = ADD32(ctx->r29, 0X48);
    // 0x80062F50: jr          $ra
    {
    gpr jr_target_80062F50 = ctx->r31;
    // 0x80062F54: nop

    uint32_t jr_target_vram_80062F50 = U32(jr_target_80062F50);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80062F50 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80062F50 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80062F50) {
    case 0x80062C94u: goto L_80062C94;
    case 0x80062CDCu: goto L_80062CDC;
    case 0x80062CE4u: goto L_80062CE4;
    case 0x80062D1Cu: goto L_80062D1C;
    case 0x80062D88u: goto L_80062D88;
    case 0x80062D94u: goto L_80062D94;
    case 0x80062DA0u: goto L_80062DA0;
    case 0x80062DC4u: goto L_80062DC4;
    case 0x80062DC8u: goto L_80062DC8;
    case 0x80062DFCu: goto L_80062DFC;
    case 0x80062E1Cu: goto L_80062E1C;
    case 0x80062E34u: goto L_80062E34;
    case 0x80062E64u: goto L_80062E64;
    case 0x80062E78u: goto L_80062E78;
    case 0x80062F20u: goto L_80062F20;
    default: break;
    }
    if (jr_target_vram_80062F50 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80062F50);
        return;
    }
    return;
    }
    // 0x80062F54: nop

;}
RECOMP_FUNC void static_5_80062E1C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_80062E1C;
L_80062C60:
    // 0x80062C60: addiu       $sp, $sp, -0x48
    ctx->r29 = ADD32(ctx->r29, -0X48);
    // 0x80062C64: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x80062C68: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80062C6C: lui         $s0, 0x8008
    ctx->r16 = S32(U32(0X8008) << 16);
    // 0x80062C70: lui         $t6, 0xA440
    ctx->r14 = S32(U32(0XA440) << 16);
    // 0x80062C74: lw          $s0, -0x530C($s0)
    ctx->r16 = MEM_W(ctx->r16, -0X530C);
    // 0x80062C78: lw          $t7, 0x10($t6)
    ctx->r15 = MEM_W(ctx->r14, 0X10);
    // 0x80062C7C: lw          $a1, 0x8($s0)
    ctx->r5 = MEM_W(ctx->r16, 0X8);
    // 0x80062C80: andi        $t8, $t7, 0x1
    ctx->r24 = ctx->r15 & 0X1;
    // 0x80062C84: sw          $t8, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r24;
    // 0x80062C88: lw          $a0, 0x4($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X4);
    // 0x80062C8C: jal         0x80059090
    ctx->r31 = 0x80062C94u;
    // 0x80062C90: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80059090)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062C94u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062C94;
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
    // 0x80062C90: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    after_0:
L_80062C94:
    // 0x80062C94: lw          $t9, 0x2C($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X2C);
    // 0x80062C98: lw          $a1, 0x44($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X44);
    // 0x80062C9C: lhu         $t2, 0x0($s0)
    ctx->r10 = MEM_HU(ctx->r16, 0X0);
    // 0x80062CA0: sll         $t0, $t9, 2
    ctx->r8 = S32(ctx->r25 << 2);
    // 0x80062CA4: addu        $t0, $t0, $t9
    ctx->r8 = ADD32(ctx->r8, ctx->r25);
    // 0x80062CA8: sll         $t0, $t0, 2
    ctx->r8 = S32(ctx->r8 << 2);
    // 0x80062CAC: addu        $a2, $a1, $t0
    ctx->r6 = ADD32(ctx->r5, ctx->r8);
    // 0x80062CB0: lw          $t1, 0x28($a2)
    ctx->r9 = MEM_W(ctx->r6, 0X28);
    // 0x80062CB4: andi        $t3, $t2, 0x2
    ctx->r11 = ctx->r10 & 0X2;
    // 0x80062CB8: beq         $t3, $zero, L_80062CDC
    if (ctx->r11 == 0) {
        // 0x80062CBC: addu        $a0, $t1, $v0
        ctx->r4 = ADD32(ctx->r9, ctx->r2);
            goto L_80062CDC;
    }
    // 0x80062CBC: addu        $a0, $t1, $v0
    ctx->r4 = ADD32(ctx->r9, ctx->r2);
    // 0x80062CC0: lw          $t5, 0x20($a1)
    ctx->r13 = MEM_W(ctx->r5, 0X20);
    // 0x80062CC4: lw          $t4, 0x20($s0)
    ctx->r12 = MEM_W(ctx->r16, 0X20);
    // 0x80062CC8: addiu       $at, $zero, -0x1000
    ctx->r1 = ADD32(0, -0X1000);
    // 0x80062CCC: and         $t6, $t5, $at
    ctx->r14 = ctx->r13 & ctx->r1;
    // 0x80062CD0: or          $t7, $t4, $t6
    ctx->r15 = ctx->r12 | ctx->r14;
    // 0x80062CD4: b           L_80062CE4
    // 0x80062CD8: sw          $t7, 0x20($s0)
        MEM_W(0X20, ctx->r16) = ctx->r15;
            goto L_80062CE4;
    // 0x80062CD8: sw          $t7, 0x20($s0)
    MEM_W(0X20, ctx->r16) = ctx->r15;
L_80062CDC:
    // 0x80062CDC: lw          $t8, 0x20($a1)
    ctx->r24 = MEM_W(ctx->r5, 0X20);
    // 0x80062CE0: sw          $t8, 0x20($s0)
    MEM_W(0X20, ctx->r16) = ctx->r24;
L_80062CE4:
    // 0x80062CE4: lhu         $t9, 0x0($s0)
    ctx->r25 = MEM_HU(ctx->r16, 0X0);
    // 0x80062CE8: andi        $t0, $t9, 0x4
    ctx->r8 = ctx->r25 & 0X4;
    // 0x80062CEC: beql        $t0, $zero, L_80062DC4
    if (ctx->r8 == 0) {
        // 0x80062CF0: lw          $t6, 0x2C($a2)
        ctx->r14 = MEM_W(ctx->r6, 0X2C);
            goto L_80062DC4;
    }
    goto skip_0;
    // 0x80062CF0: lw          $t6, 0x2C($a2)
    ctx->r14 = MEM_W(ctx->r6, 0X2C);
    skip_0:
    // 0x80062CF4: lw          $v1, 0x2C($a2)
    ctx->r3 = MEM_W(ctx->r6, 0X2C);
    // 0x80062CF8: lwc1        $f4, 0x24($s0)
    ctx->f4.u32l = MEM_W(ctx->r16, 0X24);
    // 0x80062CFC: lui         $at, 0x4F80
    ctx->r1 = S32(U32(0X4F80) << 16);
    // 0x80062D00: andi        $t1, $v1, 0xFFF
    ctx->r9 = ctx->r3 & 0XFFF;
    // 0x80062D04: mtc1        $t1, $f6
    ctx->f6.u32l = ctx->r9;
    // 0x80062D08: bgez        $t1, L_80062D1C
    if (SIGNED(ctx->r9) >= 0) {
        // 0x80062D0C: cvt.s.w     $f8, $f6
        CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.fl = CVT_S_W(ctx->f6.u32l);
            goto L_80062D1C;
    }
    // 0x80062D0C: cvt.s.w     $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.fl = CVT_S_W(ctx->f6.u32l);
    // 0x80062D10: mtc1        $at, $f10
    ctx->f10.u32l = ctx->r1;
    // 0x80062D14: nop

    // 0x80062D18: add.s       $f8, $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f10.fl;
L_80062D1C:
    // 0x80062D1C: mul.s       $f16, $f4, $f8
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f16.fl = MUL_S(ctx->f4.fl, ctx->f8.fl);
    // 0x80062D20: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80062D24: lui         $at, 0x4F00
    ctx->r1 = S32(U32(0X4F00) << 16);
    // 0x80062D28: cfc1        $t2, $FpcCsr
    ctx->r10 = get_cop1_cs();
    // 0x80062D2C: ctc1        $v0, $FpcCsr
    set_cop1_cs(ctx->r2);
    // 0x80062D30: nop

    // 0x80062D34: cvt.w.s     $f18, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    ctx->f18.u32l = CVT_W_S(ctx->f16.fl);
    // 0x80062D38: cfc1        $v0, $FpcCsr
    ctx->r2 = get_cop1_cs();
    // 0x80062D3C: nop

    // 0x80062D40: andi        $v0, $v0, 0x78
    ctx->r2 = ctx->r2 & 0X78;
    // 0x80062D44: beql        $v0, $zero, L_80062D94
    if (ctx->r2 == 0) {
        // 0x80062D48: mfc1        $v0, $f18
        ctx->r2 = (int32_t)ctx->f18.u32l;
            goto L_80062D94;
    }
    goto skip_1;
    // 0x80062D48: mfc1        $v0, $f18
    ctx->r2 = (int32_t)ctx->f18.u32l;
    skip_1:
    // 0x80062D4C: mtc1        $at, $f18
    ctx->f18.u32l = ctx->r1;
    // 0x80062D50: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80062D54: sub.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = ctx->f16.fl - ctx->f18.fl;
    // 0x80062D58: ctc1        $v0, $FpcCsr
    set_cop1_cs(ctx->r2);
    // 0x80062D5C: nop

    // 0x80062D60: cvt.w.s     $f18, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    ctx->f18.u32l = CVT_W_S(ctx->f18.fl);
    // 0x80062D64: cfc1        $v0, $FpcCsr
    ctx->r2 = get_cop1_cs();
    // 0x80062D68: nop

    // 0x80062D6C: andi        $v0, $v0, 0x78
    ctx->r2 = ctx->r2 & 0X78;
    // 0x80062D70: bne         $v0, $zero, L_80062D88
    if (ctx->r2 != 0) {
        // 0x80062D74: nop
    
            goto L_80062D88;
    }
    // 0x80062D74: nop

    // 0x80062D78: mfc1        $v0, $f18
    ctx->r2 = (int32_t)ctx->f18.u32l;
    // 0x80062D7C: lui         $at, 0x8000
    ctx->r1 = S32(U32(0X8000) << 16);
    // 0x80062D80: b           L_80062DA0
    // 0x80062D84: or          $v0, $v0, $at
        ctx->r2 = ctx->r2 | ctx->r1;
            goto L_80062DA0;
    // 0x80062D84: or          $v0, $v0, $at
    ctx->r2 = ctx->r2 | ctx->r1;
L_80062D88:
    // 0x80062D88: b           L_80062DA0
    // 0x80062D8C: addiu       $v0, $zero, -0x1
        ctx->r2 = ADD32(0, -0X1);
            goto L_80062DA0;
    // 0x80062D8C: addiu       $v0, $zero, -0x1
    ctx->r2 = ADD32(0, -0X1);
    // 0x80062D90: mfc1        $v0, $f18
    ctx->r2 = (int32_t)ctx->f18.u32l;
L_80062D94:
    // 0x80062D94: nop

    // 0x80062D98: bltz        $v0, L_80062D88
    if (SIGNED(ctx->r2) < 0) {
        // 0x80062D9C: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x80062D98u)
            goto L_80062D88;
    }
    // 0x80062D9C: nop

L_80062DA0:
    // 0x80062DA0: sw          $v0, 0x2C($s0)
    MEM_W(0X2C, ctx->r16) = ctx->r2;
    // 0x80062DA4: lw          $t3, 0x2C($a2)
    ctx->r11 = MEM_W(ctx->r6, 0X2C);
    // 0x80062DA8: addiu       $at, $zero, -0x1000
    ctx->r1 = ADD32(0, -0X1000);
    // 0x80062DAC: ctc1        $t2, $FpcCsr
    set_cop1_cs(ctx->r10);
    // 0x80062DB0: and         $t5, $t3, $at
    ctx->r13 = ctx->r11 & ctx->r1;
    // 0x80062DB4: or          $t4, $v0, $t5
    ctx->r12 = ctx->r2 | ctx->r13;
    // 0x80062DB8: b           L_80062DC8
    // 0x80062DBC: sw          $t4, 0x2C($s0)
        MEM_W(0X2C, ctx->r16) = ctx->r12;
            goto L_80062DC8;
    // 0x80062DBC: sw          $t4, 0x2C($s0)
    MEM_W(0X2C, ctx->r16) = ctx->r12;
    // 0x80062DC0: lw          $t6, 0x2C($a2)
    ctx->r14 = MEM_W(ctx->r6, 0X2C);
L_80062DC4:
    // 0x80062DC4: sw          $t6, 0x2C($s0)
    MEM_W(0X2C, ctx->r16) = ctx->r14;
L_80062DC8:
    // 0x80062DC8: lui         $v0, 0x8008
    ctx->r2 = S32(U32(0X8008) << 16);
    // 0x80062DCC: lw          $v0, -0x5154($v0)
    ctx->r2 = MEM_W(ctx->r2, -0X5154);
    // 0x80062DD0: lw          $t7, 0x30($a2)
    ctx->r15 = MEM_W(ctx->r6, 0X30);
    // 0x80062DD4: sll         $t8, $v0, 16
    ctx->r24 = S32(ctx->r2 << 16);
    // 0x80062DD8: subu        $t9, $t7, $t8
    ctx->r25 = SUB32(ctx->r15, ctx->r24);
    // 0x80062DDC: addu        $t0, $t9, $v0
    ctx->r8 = ADD32(ctx->r25, ctx->r2);
    // 0x80062DE0: sw          $t0, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r8;
    // 0x80062DE4: lhu         $v1, 0x0($s0)
    ctx->r3 = MEM_HU(ctx->r16, 0X0);
    // 0x80062DE8: lw          $a3, 0x1C($a1)
    ctx->r7 = MEM_W(ctx->r5, 0X1C);
    // 0x80062DEC: andi        $t1, $v1, 0x20
    ctx->r9 = ctx->r3 & 0X20;
    // 0x80062DF0: beq         $t1, $zero, L_80062DFC
    if (ctx->r9 == 0) {
        // 0x80062DF4: andi        $t2, $v1, 0x40
        ctx->r10 = ctx->r3 & 0X40;
            goto L_80062DFC;
    }
    // 0x80062DF4: andi        $t2, $v1, 0x40
    ctx->r10 = ctx->r3 & 0X40;
    // 0x80062DF8: or          $a3, $zero, $zero
    ctx->r7 = 0 | 0;
L_80062DFC:
    // 0x80062DFC: beql        $t2, $zero, L_80062E34
    if (ctx->r10 == 0) {
        // 0x80062E00: andi        $t3, $v1, 0x80
        ctx->r11 = ctx->r3 & 0X80;
            goto L_80062E34;
    }
    goto skip_2;
    // 0x80062E00: andi        $t3, $v1, 0x80
    ctx->r11 = ctx->r3 & 0X80;
    skip_2:
    // 0x80062E04: sw          $zero, 0x2C($s0)
    MEM_W(0X2C, ctx->r16) = 0;
    // 0x80062E08: lw          $a0, 0x4($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X4);
    // 0x80062E0C: sw          $a3, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r7;
    // 0x80062E10: sw          $a2, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r6;
    // 0x80062E14: jal         0x80059090
    ctx->r31 = 0x80062E1Cu;
    // 0x80062E18: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80059090)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062E1Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062E1C;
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
    // 0x80062E18: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    after_1:
L_80062E1C:
    // 0x80062E1C: lw          $a1, 0x44($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X44);
    // 0x80062E20: lw          $a2, 0x24($sp)
    ctx->r6 = MEM_W(ctx->r29, 0X24);
    // 0x80062E24: lw          $a3, 0x38($sp)
    ctx->r7 = MEM_W(ctx->r29, 0X38);
    // 0x80062E28: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x80062E2C: lhu         $v1, 0x0($s0)
    ctx->r3 = MEM_HU(ctx->r16, 0X0);
    // 0x80062E30: andi        $t3, $v1, 0x80
    ctx->r11 = ctx->r3 & 0X80;
L_80062E34:
    // 0x80062E34: beql        $t3, $zero, L_80062E78
    if (ctx->r11 == 0) {
        // 0x80062E38: lui         $t7, 0xA440
        ctx->r15 = S32(U32(0XA440) << 16);
            goto L_80062E78;
    }
    goto skip_3;
    // 0x80062E38: lui         $t7, 0xA440
    ctx->r15 = S32(U32(0XA440) << 16);
    skip_3:
    // 0x80062E3C: lhu         $t5, 0x28($s0)
    ctx->r13 = MEM_HU(ctx->r16, 0X28);
    // 0x80062E40: lui         $at, 0x3FF
    ctx->r1 = S32(U32(0X3FF) << 16);
    // 0x80062E44: lw          $a0, 0x4($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X4);
    // 0x80062E48: sll         $t4, $t5, 16
    ctx->r12 = S32(ctx->r13 << 16);
    // 0x80062E4C: and         $t6, $t4, $at
    ctx->r14 = ctx->r12 & ctx->r1;
    // 0x80062E50: sw          $t6, 0x2C($s0)
    MEM_W(0X2C, ctx->r16) = ctx->r14;
    // 0x80062E54: sw          $a3, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r7;
    // 0x80062E58: sw          $a2, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r6;
    // 0x80062E5C: jal         0x80059090
    ctx->r31 = 0x80062E64u;
    // 0x80062E60: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80059090)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062E64u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062E64;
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
    // 0x80062E60: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    after_2:
L_80062E64:
    // 0x80062E64: lw          $a1, 0x44($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X44);
    // 0x80062E68: lw          $a2, 0x24($sp)
    ctx->r6 = MEM_W(ctx->r29, 0X24);
    // 0x80062E6C: lw          $a3, 0x38($sp)
    ctx->r7 = MEM_W(ctx->r29, 0X38);
    // 0x80062E70: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x80062E74: lui         $t7, 0xA440
    ctx->r15 = S32(U32(0XA440) << 16);
L_80062E78:
    // 0x80062E78: sw          $a0, 0x4($t7)
    MEM_W(0X4, ctx->r15) = ctx->r4;
    // 0x80062E7C: lw          $t8, 0x8($a1)
    ctx->r24 = MEM_W(ctx->r5, 0X8);
    // 0x80062E80: lui         $t9, 0xA440
    ctx->r25 = S32(U32(0XA440) << 16);
    // 0x80062E84: lui         $t1, 0xA440
    ctx->r9 = S32(U32(0XA440) << 16);
    // 0x80062E88: sw          $t8, 0x8($t9)
    MEM_W(0X8, ctx->r25) = ctx->r24;
    // 0x80062E8C: lw          $t0, 0xC($a1)
    ctx->r8 = MEM_W(ctx->r5, 0XC);
    // 0x80062E90: lui         $t3, 0xA440
    ctx->r11 = S32(U32(0XA440) << 16);
    // 0x80062E94: lui         $t4, 0xA440
    ctx->r12 = S32(U32(0XA440) << 16);
    // 0x80062E98: sw          $t0, 0x14($t1)
    MEM_W(0X14, ctx->r9) = ctx->r8;
    // 0x80062E9C: lw          $t2, 0x10($a1)
    ctx->r10 = MEM_W(ctx->r5, 0X10);
    // 0x80062EA0: lui         $t8, 0xA440
    ctx->r24 = S32(U32(0XA440) << 16);
    // 0x80062EA4: lui         $t0, 0xA440
    ctx->r8 = S32(U32(0XA440) << 16);
    // 0x80062EA8: sw          $t2, 0x18($t3)
    MEM_W(0X18, ctx->r11) = ctx->r10;
    // 0x80062EAC: lw          $t5, 0x14($a1)
    ctx->r13 = MEM_W(ctx->r5, 0X14);
    // 0x80062EB0: lui         $t2, 0xA440
    ctx->r10 = S32(U32(0XA440) << 16);
    // 0x80062EB4: lui         $v0, 0x8008
    ctx->r2 = S32(U32(0X8008) << 16);
    // 0x80062EB8: sw          $t5, 0x1C($t4)
    MEM_W(0X1C, ctx->r12) = ctx->r13;
    // 0x80062EBC: lw          $t6, 0x18($a1)
    ctx->r14 = MEM_W(ctx->r5, 0X18);
    // 0x80062EC0: lui         $t5, 0xA440
    ctx->r13 = S32(U32(0XA440) << 16);
    // 0x80062EC4: addiu       $v0, $v0, -0x5310
    ctx->r2 = ADD32(ctx->r2, -0X5310);
    // 0x80062EC8: sw          $t6, 0x20($t7)
    MEM_W(0X20, ctx->r15) = ctx->r14;
    // 0x80062ECC: sw          $a3, 0x24($t8)
    MEM_W(0X24, ctx->r24) = ctx->r7;
    // 0x80062ED0: lw          $t9, 0x34($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X34);
    // 0x80062ED4: lui         $t6, 0xA440
    ctx->r14 = S32(U32(0XA440) << 16);
    // 0x80062ED8: lui         $v1, 0x8008
    ctx->r3 = S32(U32(0X8008) << 16);
    // 0x80062EDC: sw          $t9, 0x28($t0)
    MEM_W(0X28, ctx->r8) = ctx->r25;
    // 0x80062EE0: lw          $t1, 0x34($a2)
    ctx->r9 = MEM_W(ctx->r6, 0X34);
    // 0x80062EE4: addiu       $v1, $v1, -0x530C
    ctx->r3 = ADD32(ctx->r3, -0X530C);
    // 0x80062EE8: sw          $t1, 0x2C($t2)
    MEM_W(0X2C, ctx->r10) = ctx->r9;
    // 0x80062EEC: lw          $t3, 0x38($a2)
    ctx->r11 = MEM_W(ctx->r6, 0X38);
    // 0x80062EF0: sw          $t3, 0xC($t5)
    MEM_W(0XC, ctx->r13) = ctx->r11;
    // 0x80062EF4: lw          $t4, 0x20($s0)
    ctx->r12 = MEM_W(ctx->r16, 0X20);
    // 0x80062EF8: or          $t3, $s0, $zero
    ctx->r11 = ctx->r16 | 0;
    // 0x80062EFC: sw          $t4, 0x30($t6)
    MEM_W(0X30, ctx->r14) = ctx->r12;
    // 0x80062F00: lw          $t7, 0x2C($s0)
    ctx->r15 = MEM_W(ctx->r16, 0X2C);
    // 0x80062F04: addiu       $t4, $s0, 0x30
    ctx->r12 = ADD32(ctx->r16, 0X30);
    // 0x80062F08: sw          $t7, 0x34($t8)
    MEM_W(0X34, ctx->r24) = ctx->r15;
    // 0x80062F0C: lw          $t9, 0xC($s0)
    ctx->r25 = MEM_W(ctx->r16, 0XC);
    // 0x80062F10: sw          $t9, 0x0($t0)
    MEM_W(0X0, ctx->r8) = ctx->r25;
    // 0x80062F14: lw          $t2, 0x0($v0)
    ctx->r10 = MEM_W(ctx->r2, 0X0);
    // 0x80062F18: sw          $s0, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r16;
    // 0x80062F1C: sw          $t2, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r10;
L_80062F20:
    // 0x80062F20: lw          $at, 0x0($t3)
    ctx->r1 = MEM_W(ctx->r11, 0X0);
    // 0x80062F24: addiu       $t3, $t3, 0xC
    ctx->r11 = ADD32(ctx->r11, 0XC);
    // 0x80062F28: addiu       $t2, $t2, 0xC
    ctx->r10 = ADD32(ctx->r10, 0XC);
    // 0x80062F2C: sw          $at, -0xC($t2)
    MEM_W(-0XC, ctx->r10) = ctx->r1;
    // 0x80062F30: lw          $at, -0x8($t3)
    ctx->r1 = MEM_W(ctx->r11, -0X8);
    // 0x80062F34: sw          $at, -0x8($t2)
    MEM_W(-0X8, ctx->r10) = ctx->r1;
    // 0x80062F38: lw          $at, -0x4($t3)
    ctx->r1 = MEM_W(ctx->r11, -0X4);
    // 0x80062F3C: bne         $t3, $t4, L_80062F20
    if (ctx->r11 != ctx->r12) {
        // 0x80062F40: sw          $at, -0x4($t2)
        MEM_W(-0X4, ctx->r10) = ctx->r1;
        RECOMP_LOOP_CHECKPOINT_VRAM(0x80062F3Cu)
            goto L_80062F20;
    }
    // 0x80062F40: sw          $at, -0x4($t2)
    MEM_W(-0X4, ctx->r10) = ctx->r1;
    // 0x80062F44: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80062F48: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80062F4C: addiu       $sp, $sp, 0x48
    ctx->r29 = ADD32(ctx->r29, 0X48);
    // 0x80062F50: jr          $ra
    {
    gpr jr_target_80062F50 = ctx->r31;
    // 0x80062F54: nop

    uint32_t jr_target_vram_80062F50 = U32(jr_target_80062F50);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80062F50 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80062F50 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80062F50) {
    case 0x80062C94u: goto L_80062C94;
    case 0x80062CDCu: goto L_80062CDC;
    case 0x80062CE4u: goto L_80062CE4;
    case 0x80062D1Cu: goto L_80062D1C;
    case 0x80062D88u: goto L_80062D88;
    case 0x80062D94u: goto L_80062D94;
    case 0x80062DA0u: goto L_80062DA0;
    case 0x80062DC4u: goto L_80062DC4;
    case 0x80062DC8u: goto L_80062DC8;
    case 0x80062DFCu: goto L_80062DFC;
    case 0x80062E1Cu: goto L_80062E1C;
    case 0x80062E34u: goto L_80062E34;
    case 0x80062E64u: goto L_80062E64;
    case 0x80062E78u: goto L_80062E78;
    case 0x80062F20u: goto L_80062F20;
    default: break;
    }
    if (jr_target_vram_80062F50 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80062F50);
        return;
    }
    return;
    }
    // 0x80062F54: nop

;}
RECOMP_FUNC void static_5_80062E64(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_80062E64;
L_80062C60:
    // 0x80062C60: addiu       $sp, $sp, -0x48
    ctx->r29 = ADD32(ctx->r29, -0X48);
    // 0x80062C64: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x80062C68: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80062C6C: lui         $s0, 0x8008
    ctx->r16 = S32(U32(0X8008) << 16);
    // 0x80062C70: lui         $t6, 0xA440
    ctx->r14 = S32(U32(0XA440) << 16);
    // 0x80062C74: lw          $s0, -0x530C($s0)
    ctx->r16 = MEM_W(ctx->r16, -0X530C);
    // 0x80062C78: lw          $t7, 0x10($t6)
    ctx->r15 = MEM_W(ctx->r14, 0X10);
    // 0x80062C7C: lw          $a1, 0x8($s0)
    ctx->r5 = MEM_W(ctx->r16, 0X8);
    // 0x80062C80: andi        $t8, $t7, 0x1
    ctx->r24 = ctx->r15 & 0X1;
    // 0x80062C84: sw          $t8, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r24;
    // 0x80062C88: lw          $a0, 0x4($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X4);
    // 0x80062C8C: jal         0x80059090
    ctx->r31 = 0x80062C94u;
    // 0x80062C90: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80059090)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062C94u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062C94;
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
    // 0x80062C90: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    after_0:
L_80062C94:
    // 0x80062C94: lw          $t9, 0x2C($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X2C);
    // 0x80062C98: lw          $a1, 0x44($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X44);
    // 0x80062C9C: lhu         $t2, 0x0($s0)
    ctx->r10 = MEM_HU(ctx->r16, 0X0);
    // 0x80062CA0: sll         $t0, $t9, 2
    ctx->r8 = S32(ctx->r25 << 2);
    // 0x80062CA4: addu        $t0, $t0, $t9
    ctx->r8 = ADD32(ctx->r8, ctx->r25);
    // 0x80062CA8: sll         $t0, $t0, 2
    ctx->r8 = S32(ctx->r8 << 2);
    // 0x80062CAC: addu        $a2, $a1, $t0
    ctx->r6 = ADD32(ctx->r5, ctx->r8);
    // 0x80062CB0: lw          $t1, 0x28($a2)
    ctx->r9 = MEM_W(ctx->r6, 0X28);
    // 0x80062CB4: andi        $t3, $t2, 0x2
    ctx->r11 = ctx->r10 & 0X2;
    // 0x80062CB8: beq         $t3, $zero, L_80062CDC
    if (ctx->r11 == 0) {
        // 0x80062CBC: addu        $a0, $t1, $v0
        ctx->r4 = ADD32(ctx->r9, ctx->r2);
            goto L_80062CDC;
    }
    // 0x80062CBC: addu        $a0, $t1, $v0
    ctx->r4 = ADD32(ctx->r9, ctx->r2);
    // 0x80062CC0: lw          $t5, 0x20($a1)
    ctx->r13 = MEM_W(ctx->r5, 0X20);
    // 0x80062CC4: lw          $t4, 0x20($s0)
    ctx->r12 = MEM_W(ctx->r16, 0X20);
    // 0x80062CC8: addiu       $at, $zero, -0x1000
    ctx->r1 = ADD32(0, -0X1000);
    // 0x80062CCC: and         $t6, $t5, $at
    ctx->r14 = ctx->r13 & ctx->r1;
    // 0x80062CD0: or          $t7, $t4, $t6
    ctx->r15 = ctx->r12 | ctx->r14;
    // 0x80062CD4: b           L_80062CE4
    // 0x80062CD8: sw          $t7, 0x20($s0)
        MEM_W(0X20, ctx->r16) = ctx->r15;
            goto L_80062CE4;
    // 0x80062CD8: sw          $t7, 0x20($s0)
    MEM_W(0X20, ctx->r16) = ctx->r15;
L_80062CDC:
    // 0x80062CDC: lw          $t8, 0x20($a1)
    ctx->r24 = MEM_W(ctx->r5, 0X20);
    // 0x80062CE0: sw          $t8, 0x20($s0)
    MEM_W(0X20, ctx->r16) = ctx->r24;
L_80062CE4:
    // 0x80062CE4: lhu         $t9, 0x0($s0)
    ctx->r25 = MEM_HU(ctx->r16, 0X0);
    // 0x80062CE8: andi        $t0, $t9, 0x4
    ctx->r8 = ctx->r25 & 0X4;
    // 0x80062CEC: beql        $t0, $zero, L_80062DC4
    if (ctx->r8 == 0) {
        // 0x80062CF0: lw          $t6, 0x2C($a2)
        ctx->r14 = MEM_W(ctx->r6, 0X2C);
            goto L_80062DC4;
    }
    goto skip_0;
    // 0x80062CF0: lw          $t6, 0x2C($a2)
    ctx->r14 = MEM_W(ctx->r6, 0X2C);
    skip_0:
    // 0x80062CF4: lw          $v1, 0x2C($a2)
    ctx->r3 = MEM_W(ctx->r6, 0X2C);
    // 0x80062CF8: lwc1        $f4, 0x24($s0)
    ctx->f4.u32l = MEM_W(ctx->r16, 0X24);
    // 0x80062CFC: lui         $at, 0x4F80
    ctx->r1 = S32(U32(0X4F80) << 16);
    // 0x80062D00: andi        $t1, $v1, 0xFFF
    ctx->r9 = ctx->r3 & 0XFFF;
    // 0x80062D04: mtc1        $t1, $f6
    ctx->f6.u32l = ctx->r9;
    // 0x80062D08: bgez        $t1, L_80062D1C
    if (SIGNED(ctx->r9) >= 0) {
        // 0x80062D0C: cvt.s.w     $f8, $f6
        CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.fl = CVT_S_W(ctx->f6.u32l);
            goto L_80062D1C;
    }
    // 0x80062D0C: cvt.s.w     $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.fl = CVT_S_W(ctx->f6.u32l);
    // 0x80062D10: mtc1        $at, $f10
    ctx->f10.u32l = ctx->r1;
    // 0x80062D14: nop

    // 0x80062D18: add.s       $f8, $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f8.fl = ctx->f8.fl + ctx->f10.fl;
L_80062D1C:
    // 0x80062D1C: mul.s       $f16, $f4, $f8
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f16.fl = MUL_S(ctx->f4.fl, ctx->f8.fl);
    // 0x80062D20: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80062D24: lui         $at, 0x4F00
    ctx->r1 = S32(U32(0X4F00) << 16);
    // 0x80062D28: cfc1        $t2, $FpcCsr
    ctx->r10 = get_cop1_cs();
    // 0x80062D2C: ctc1        $v0, $FpcCsr
    set_cop1_cs(ctx->r2);
    // 0x80062D30: nop

    // 0x80062D34: cvt.w.s     $f18, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    ctx->f18.u32l = CVT_W_S(ctx->f16.fl);
    // 0x80062D38: cfc1        $v0, $FpcCsr
    ctx->r2 = get_cop1_cs();
    // 0x80062D3C: nop

    // 0x80062D40: andi        $v0, $v0, 0x78
    ctx->r2 = ctx->r2 & 0X78;
    // 0x80062D44: beql        $v0, $zero, L_80062D94
    if (ctx->r2 == 0) {
        // 0x80062D48: mfc1        $v0, $f18
        ctx->r2 = (int32_t)ctx->f18.u32l;
            goto L_80062D94;
    }
    goto skip_1;
    // 0x80062D48: mfc1        $v0, $f18
    ctx->r2 = (int32_t)ctx->f18.u32l;
    skip_1:
    // 0x80062D4C: mtc1        $at, $f18
    ctx->f18.u32l = ctx->r1;
    // 0x80062D50: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x80062D54: sub.s       $f18, $f16, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f18.fl = ctx->f16.fl - ctx->f18.fl;
    // 0x80062D58: ctc1        $v0, $FpcCsr
    set_cop1_cs(ctx->r2);
    // 0x80062D5C: nop

    // 0x80062D60: cvt.w.s     $f18, $f18
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    ctx->f18.u32l = CVT_W_S(ctx->f18.fl);
    // 0x80062D64: cfc1        $v0, $FpcCsr
    ctx->r2 = get_cop1_cs();
    // 0x80062D68: nop

    // 0x80062D6C: andi        $v0, $v0, 0x78
    ctx->r2 = ctx->r2 & 0X78;
    // 0x80062D70: bne         $v0, $zero, L_80062D88
    if (ctx->r2 != 0) {
        // 0x80062D74: nop
    
            goto L_80062D88;
    }
    // 0x80062D74: nop

    // 0x80062D78: mfc1        $v0, $f18
    ctx->r2 = (int32_t)ctx->f18.u32l;
    // 0x80062D7C: lui         $at, 0x8000
    ctx->r1 = S32(U32(0X8000) << 16);
    // 0x80062D80: b           L_80062DA0
    // 0x80062D84: or          $v0, $v0, $at
        ctx->r2 = ctx->r2 | ctx->r1;
            goto L_80062DA0;
    // 0x80062D84: or          $v0, $v0, $at
    ctx->r2 = ctx->r2 | ctx->r1;
L_80062D88:
    // 0x80062D88: b           L_80062DA0
    // 0x80062D8C: addiu       $v0, $zero, -0x1
        ctx->r2 = ADD32(0, -0X1);
            goto L_80062DA0;
    // 0x80062D8C: addiu       $v0, $zero, -0x1
    ctx->r2 = ADD32(0, -0X1);
    // 0x80062D90: mfc1        $v0, $f18
    ctx->r2 = (int32_t)ctx->f18.u32l;
L_80062D94:
    // 0x80062D94: nop

    // 0x80062D98: bltz        $v0, L_80062D88
    if (SIGNED(ctx->r2) < 0) {
        // 0x80062D9C: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x80062D98u)
            goto L_80062D88;
    }
    // 0x80062D9C: nop

L_80062DA0:
    // 0x80062DA0: sw          $v0, 0x2C($s0)
    MEM_W(0X2C, ctx->r16) = ctx->r2;
    // 0x80062DA4: lw          $t3, 0x2C($a2)
    ctx->r11 = MEM_W(ctx->r6, 0X2C);
    // 0x80062DA8: addiu       $at, $zero, -0x1000
    ctx->r1 = ADD32(0, -0X1000);
    // 0x80062DAC: ctc1        $t2, $FpcCsr
    set_cop1_cs(ctx->r10);
    // 0x80062DB0: and         $t5, $t3, $at
    ctx->r13 = ctx->r11 & ctx->r1;
    // 0x80062DB4: or          $t4, $v0, $t5
    ctx->r12 = ctx->r2 | ctx->r13;
    // 0x80062DB8: b           L_80062DC8
    // 0x80062DBC: sw          $t4, 0x2C($s0)
        MEM_W(0X2C, ctx->r16) = ctx->r12;
            goto L_80062DC8;
    // 0x80062DBC: sw          $t4, 0x2C($s0)
    MEM_W(0X2C, ctx->r16) = ctx->r12;
    // 0x80062DC0: lw          $t6, 0x2C($a2)
    ctx->r14 = MEM_W(ctx->r6, 0X2C);
L_80062DC4:
    // 0x80062DC4: sw          $t6, 0x2C($s0)
    MEM_W(0X2C, ctx->r16) = ctx->r14;
L_80062DC8:
    // 0x80062DC8: lui         $v0, 0x8008
    ctx->r2 = S32(U32(0X8008) << 16);
    // 0x80062DCC: lw          $v0, -0x5154($v0)
    ctx->r2 = MEM_W(ctx->r2, -0X5154);
    // 0x80062DD0: lw          $t7, 0x30($a2)
    ctx->r15 = MEM_W(ctx->r6, 0X30);
    // 0x80062DD4: sll         $t8, $v0, 16
    ctx->r24 = S32(ctx->r2 << 16);
    // 0x80062DD8: subu        $t9, $t7, $t8
    ctx->r25 = SUB32(ctx->r15, ctx->r24);
    // 0x80062DDC: addu        $t0, $t9, $v0
    ctx->r8 = ADD32(ctx->r25, ctx->r2);
    // 0x80062DE0: sw          $t0, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r8;
    // 0x80062DE4: lhu         $v1, 0x0($s0)
    ctx->r3 = MEM_HU(ctx->r16, 0X0);
    // 0x80062DE8: lw          $a3, 0x1C($a1)
    ctx->r7 = MEM_W(ctx->r5, 0X1C);
    // 0x80062DEC: andi        $t1, $v1, 0x20
    ctx->r9 = ctx->r3 & 0X20;
    // 0x80062DF0: beq         $t1, $zero, L_80062DFC
    if (ctx->r9 == 0) {
        // 0x80062DF4: andi        $t2, $v1, 0x40
        ctx->r10 = ctx->r3 & 0X40;
            goto L_80062DFC;
    }
    // 0x80062DF4: andi        $t2, $v1, 0x40
    ctx->r10 = ctx->r3 & 0X40;
    // 0x80062DF8: or          $a3, $zero, $zero
    ctx->r7 = 0 | 0;
L_80062DFC:
    // 0x80062DFC: beql        $t2, $zero, L_80062E34
    if (ctx->r10 == 0) {
        // 0x80062E00: andi        $t3, $v1, 0x80
        ctx->r11 = ctx->r3 & 0X80;
            goto L_80062E34;
    }
    goto skip_2;
    // 0x80062E00: andi        $t3, $v1, 0x80
    ctx->r11 = ctx->r3 & 0X80;
    skip_2:
    // 0x80062E04: sw          $zero, 0x2C($s0)
    MEM_W(0X2C, ctx->r16) = 0;
    // 0x80062E08: lw          $a0, 0x4($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X4);
    // 0x80062E0C: sw          $a3, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r7;
    // 0x80062E10: sw          $a2, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r6;
    // 0x80062E14: jal         0x80059090
    ctx->r31 = 0x80062E1Cu;
    // 0x80062E18: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80059090)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062E1Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062E1C;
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
    // 0x80062E18: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    after_1:
L_80062E1C:
    // 0x80062E1C: lw          $a1, 0x44($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X44);
    // 0x80062E20: lw          $a2, 0x24($sp)
    ctx->r6 = MEM_W(ctx->r29, 0X24);
    // 0x80062E24: lw          $a3, 0x38($sp)
    ctx->r7 = MEM_W(ctx->r29, 0X38);
    // 0x80062E28: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x80062E2C: lhu         $v1, 0x0($s0)
    ctx->r3 = MEM_HU(ctx->r16, 0X0);
    // 0x80062E30: andi        $t3, $v1, 0x80
    ctx->r11 = ctx->r3 & 0X80;
L_80062E34:
    // 0x80062E34: beql        $t3, $zero, L_80062E78
    if (ctx->r11 == 0) {
        // 0x80062E38: lui         $t7, 0xA440
        ctx->r15 = S32(U32(0XA440) << 16);
            goto L_80062E78;
    }
    goto skip_3;
    // 0x80062E38: lui         $t7, 0xA440
    ctx->r15 = S32(U32(0XA440) << 16);
    skip_3:
    // 0x80062E3C: lhu         $t5, 0x28($s0)
    ctx->r13 = MEM_HU(ctx->r16, 0X28);
    // 0x80062E40: lui         $at, 0x3FF
    ctx->r1 = S32(U32(0X3FF) << 16);
    // 0x80062E44: lw          $a0, 0x4($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X4);
    // 0x80062E48: sll         $t4, $t5, 16
    ctx->r12 = S32(ctx->r13 << 16);
    // 0x80062E4C: and         $t6, $t4, $at
    ctx->r14 = ctx->r12 & ctx->r1;
    // 0x80062E50: sw          $t6, 0x2C($s0)
    MEM_W(0X2C, ctx->r16) = ctx->r14;
    // 0x80062E54: sw          $a3, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r7;
    // 0x80062E58: sw          $a2, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r6;
    // 0x80062E5C: jal         0x80059090
    ctx->r31 = 0x80062E64u;
    // 0x80062E60: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80059090)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80062E64u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80062E64;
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
    // 0x80062E60: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    after_2:
L_80062E64:
    // 0x80062E64: lw          $a1, 0x44($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X44);
    // 0x80062E68: lw          $a2, 0x24($sp)
    ctx->r6 = MEM_W(ctx->r29, 0X24);
    // 0x80062E6C: lw          $a3, 0x38($sp)
    ctx->r7 = MEM_W(ctx->r29, 0X38);
    // 0x80062E70: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x80062E74: lui         $t7, 0xA440
    ctx->r15 = S32(U32(0XA440) << 16);
L_80062E78:
    // 0x80062E78: sw          $a0, 0x4($t7)
    MEM_W(0X4, ctx->r15) = ctx->r4;
    // 0x80062E7C: lw          $t8, 0x8($a1)
    ctx->r24 = MEM_W(ctx->r5, 0X8);
    // 0x80062E80: lui         $t9, 0xA440
    ctx->r25 = S32(U32(0XA440) << 16);
    // 0x80062E84: lui         $t1, 0xA440
    ctx->r9 = S32(U32(0XA440) << 16);
    // 0x80062E88: sw          $t8, 0x8($t9)
    MEM_W(0X8, ctx->r25) = ctx->r24;
    // 0x80062E8C: lw          $t0, 0xC($a1)
    ctx->r8 = MEM_W(ctx->r5, 0XC);
    // 0x80062E90: lui         $t3, 0xA440
    ctx->r11 = S32(U32(0XA440) << 16);
    // 0x80062E94: lui         $t4, 0xA440
    ctx->r12 = S32(U32(0XA440) << 16);
    // 0x80062E98: sw          $t0, 0x14($t1)
    MEM_W(0X14, ctx->r9) = ctx->r8;
    // 0x80062E9C: lw          $t2, 0x10($a1)
    ctx->r10 = MEM_W(ctx->r5, 0X10);
    // 0x80062EA0: lui         $t8, 0xA440
    ctx->r24 = S32(U32(0XA440) << 16);
    // 0x80062EA4: lui         $t0, 0xA440
    ctx->r8 = S32(U32(0XA440) << 16);
    // 0x80062EA8: sw          $t2, 0x18($t3)
    MEM_W(0X18, ctx->r11) = ctx->r10;
    // 0x80062EAC: lw          $t5, 0x14($a1)
    ctx->r13 = MEM_W(ctx->r5, 0X14);
    // 0x80062EB0: lui         $t2, 0xA440
    ctx->r10 = S32(U32(0XA440) << 16);
    // 0x80062EB4: lui         $v0, 0x8008
    ctx->r2 = S32(U32(0X8008) << 16);
    // 0x80062EB8: sw          $t5, 0x1C($t4)
    MEM_W(0X1C, ctx->r12) = ctx->r13;
    // 0x80062EBC: lw          $t6, 0x18($a1)
    ctx->r14 = MEM_W(ctx->r5, 0X18);
    // 0x80062EC0: lui         $t5, 0xA440
    ctx->r13 = S32(U32(0XA440) << 16);
    // 0x80062EC4: addiu       $v0, $v0, -0x5310
    ctx->r2 = ADD32(ctx->r2, -0X5310);
    // 0x80062EC8: sw          $t6, 0x20($t7)
    MEM_W(0X20, ctx->r15) = ctx->r14;
    // 0x80062ECC: sw          $a3, 0x24($t8)
    MEM_W(0X24, ctx->r24) = ctx->r7;
    // 0x80062ED0: lw          $t9, 0x34($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X34);
    // 0x80062ED4: lui         $t6, 0xA440
    ctx->r14 = S32(U32(0XA440) << 16);
    // 0x80062ED8: lui         $v1, 0x8008
    ctx->r3 = S32(U32(0X8008) << 16);
    // 0x80062EDC: sw          $t9, 0x28($t0)
    MEM_W(0X28, ctx->r8) = ctx->r25;
    // 0x80062EE0: lw          $t1, 0x34($a2)
    ctx->r9 = MEM_W(ctx->r6, 0X34);
    // 0x80062EE4: addiu       $v1, $v1, -0x530C
    ctx->r3 = ADD32(ctx->r3, -0X530C);
    // 0x80062EE8: sw          $t1, 0x2C($t2)
    MEM_W(0X2C, ctx->r10) = ctx->r9;
    // 0x80062EEC: lw          $t3, 0x38($a2)
    ctx->r11 = MEM_W(ctx->r6, 0X38);
    // 0x80062EF0: sw          $t3, 0xC($t5)
    MEM_W(0XC, ctx->r13) = ctx->r11;
    // 0x80062EF4: lw          $t4, 0x20($s0)
    ctx->r12 = MEM_W(ctx->r16, 0X20);
    // 0x80062EF8: or          $t3, $s0, $zero
    ctx->r11 = ctx->r16 | 0;
    // 0x80062EFC: sw          $t4, 0x30($t6)
    MEM_W(0X30, ctx->r14) = ctx->r12;
    // 0x80062F00: lw          $t7, 0x2C($s0)
    ctx->r15 = MEM_W(ctx->r16, 0X2C);
    // 0x80062F04: addiu       $t4, $s0, 0x30
    ctx->r12 = ADD32(ctx->r16, 0X30);
    // 0x80062F08: sw          $t7, 0x34($t8)
    MEM_W(0X34, ctx->r24) = ctx->r15;
    // 0x80062F0C: lw          $t9, 0xC($s0)
    ctx->r25 = MEM_W(ctx->r16, 0XC);
    // 0x80062F10: sw          $t9, 0x0($t0)
    MEM_W(0X0, ctx->r8) = ctx->r25;
    // 0x80062F14: lw          $t2, 0x0($v0)
    ctx->r10 = MEM_W(ctx->r2, 0X0);
    // 0x80062F18: sw          $s0, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r16;
    // 0x80062F1C: sw          $t2, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r10;
L_80062F20:
    // 0x80062F20: lw          $at, 0x0($t3)
    ctx->r1 = MEM_W(ctx->r11, 0X0);
    // 0x80062F24: addiu       $t3, $t3, 0xC
    ctx->r11 = ADD32(ctx->r11, 0XC);
    // 0x80062F28: addiu       $t2, $t2, 0xC
    ctx->r10 = ADD32(ctx->r10, 0XC);
    // 0x80062F2C: sw          $at, -0xC($t2)
    MEM_W(-0XC, ctx->r10) = ctx->r1;
    // 0x80062F30: lw          $at, -0x8($t3)
    ctx->r1 = MEM_W(ctx->r11, -0X8);
    // 0x80062F34: sw          $at, -0x8($t2)
    MEM_W(-0X8, ctx->r10) = ctx->r1;
    // 0x80062F38: lw          $at, -0x4($t3)
    ctx->r1 = MEM_W(ctx->r11, -0X4);
    // 0x80062F3C: bne         $t3, $t4, L_80062F20
    if (ctx->r11 != ctx->r12) {
        // 0x80062F40: sw          $at, -0x4($t2)
        MEM_W(-0X4, ctx->r10) = ctx->r1;
        RECOMP_LOOP_CHECKPOINT_VRAM(0x80062F3Cu)
            goto L_80062F20;
    }
    // 0x80062F40: sw          $at, -0x4($t2)
    MEM_W(-0X4, ctx->r10) = ctx->r1;
    // 0x80062F44: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80062F48: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80062F4C: addiu       $sp, $sp, 0x48
    ctx->r29 = ADD32(ctx->r29, 0X48);
    // 0x80062F50: jr          $ra
    {
    gpr jr_target_80062F50 = ctx->r31;
    // 0x80062F54: nop

    uint32_t jr_target_vram_80062F50 = U32(jr_target_80062F50);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80062F50 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80062F50 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80062F50) {
    case 0x80062C94u: goto L_80062C94;
    case 0x80062CDCu: goto L_80062CDC;
    case 0x80062CE4u: goto L_80062CE4;
    case 0x80062D1Cu: goto L_80062D1C;
    case 0x80062D88u: goto L_80062D88;
    case 0x80062D94u: goto L_80062D94;
    case 0x80062DA0u: goto L_80062DA0;
    case 0x80062DC4u: goto L_80062DC4;
    case 0x80062DC8u: goto L_80062DC8;
    case 0x80062DFCu: goto L_80062DFC;
    case 0x80062E1Cu: goto L_80062E1C;
    case 0x80062E34u: goto L_80062E34;
    case 0x80062E64u: goto L_80062E64;
    case 0x80062E78u: goto L_80062E78;
    case 0x80062F20u: goto L_80062F20;
    default: break;
    }
    if (jr_target_vram_80062F50 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80062F50);
        return;
    }
    return;
    }
    // 0x80062F54: nop

;}
RECOMP_FUNC void static_5_80063118(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_80063118;
L_80063100:
    // 0x80063100: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80063104: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80063108: sw          $a0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r4;
    // 0x8006310C: sw          $a1, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r5;
    // 0x80063110: jal         0x80056840
    ctx->r31 = 0x80063118u;
    // 0x80063114: sw          $a2, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r6;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056840)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063118u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063118;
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
    // 0x80063114: sw          $a2, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r6;
    after_0:
L_80063118:
    // 0x80063118: lw          $a0, 0x20($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X20);
    // 0x8006311C: lw          $a1, 0x24($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X24);
    // 0x80063120: jal         0x8005E890
    ctx->r31 = 0x80063128u;
    // 0x80063124: lw          $a2, 0x28($sp)
    ctx->r6 = MEM_W(ctx->r29, 0X28);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005E890)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063128u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063128;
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
    // 0x80063124: lw          $a2, 0x28($sp)
    ctx->r6 = MEM_W(ctx->r29, 0X28);
    after_1:
L_80063128:
    // 0x80063128: jal         0x80056884
    ctx->r31 = 0x80063130u;
    // 0x8006312C: sw          $v0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r2;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056884)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063130u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063130;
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
    // 0x8006312C: sw          $v0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r2;
    after_2:
L_80063130:
    // 0x80063130: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80063134: lw          $v0, 0x1C($sp)
    ctx->r2 = MEM_W(ctx->r29, 0X1C);
    // 0x80063138: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x8006313C: jr          $ra
    {
    gpr jr_target_8006313C = ctx->r31;
    // 0x80063140: nop

    uint32_t jr_target_vram_8006313C = U32(jr_target_8006313C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8006313C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8006313C = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8006313C) {
    case 0x80063118u: goto L_80063118;
    case 0x80063128u: goto L_80063128;
    case 0x80063130u: goto L_80063130;
    default: break;
    }
    if (jr_target_vram_8006313C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8006313C);
        return;
    }
    return;
    }
    // 0x80063140: nop

;}
RECOMP_FUNC void static_5_80063128(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_80063128;
L_80063100:
    // 0x80063100: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80063104: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80063108: sw          $a0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r4;
    // 0x8006310C: sw          $a1, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r5;
    // 0x80063110: jal         0x80056840
    ctx->r31 = 0x80063118u;
    // 0x80063114: sw          $a2, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r6;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056840)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063118u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063118;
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
    // 0x80063114: sw          $a2, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r6;
    after_0:
L_80063118:
    // 0x80063118: lw          $a0, 0x20($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X20);
    // 0x8006311C: lw          $a1, 0x24($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X24);
    // 0x80063120: jal         0x8005E890
    ctx->r31 = 0x80063128u;
    // 0x80063124: lw          $a2, 0x28($sp)
    ctx->r6 = MEM_W(ctx->r29, 0X28);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005E890)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063128u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063128;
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
    // 0x80063124: lw          $a2, 0x28($sp)
    ctx->r6 = MEM_W(ctx->r29, 0X28);
    after_1:
L_80063128:
    // 0x80063128: jal         0x80056884
    ctx->r31 = 0x80063130u;
    // 0x8006312C: sw          $v0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r2;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056884)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063130u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063130;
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
    // 0x8006312C: sw          $v0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r2;
    after_2:
L_80063130:
    // 0x80063130: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80063134: lw          $v0, 0x1C($sp)
    ctx->r2 = MEM_W(ctx->r29, 0X1C);
    // 0x80063138: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x8006313C: jr          $ra
    {
    gpr jr_target_8006313C = ctx->r31;
    // 0x80063140: nop

    uint32_t jr_target_vram_8006313C = U32(jr_target_8006313C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8006313C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8006313C = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8006313C) {
    case 0x80063118u: goto L_80063118;
    case 0x80063128u: goto L_80063128;
    case 0x80063130u: goto L_80063130;
    default: break;
    }
    if (jr_target_vram_8006313C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8006313C);
        return;
    }
    return;
    }
    // 0x80063140: nop

;}
RECOMP_FUNC void static_5_80063130(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_80063130;
L_80063100:
    // 0x80063100: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80063104: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80063108: sw          $a0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r4;
    // 0x8006310C: sw          $a1, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r5;
    // 0x80063110: jal         0x80056840
    ctx->r31 = 0x80063118u;
    // 0x80063114: sw          $a2, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r6;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056840)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063118u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063118;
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
    // 0x80063114: sw          $a2, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r6;
    after_0:
L_80063118:
    // 0x80063118: lw          $a0, 0x20($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X20);
    // 0x8006311C: lw          $a1, 0x24($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X24);
    // 0x80063120: jal         0x8005E890
    ctx->r31 = 0x80063128u;
    // 0x80063124: lw          $a2, 0x28($sp)
    ctx->r6 = MEM_W(ctx->r29, 0X28);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005E890)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063128u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063128;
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
    // 0x80063124: lw          $a2, 0x28($sp)
    ctx->r6 = MEM_W(ctx->r29, 0X28);
    after_1:
L_80063128:
    // 0x80063128: jal         0x80056884
    ctx->r31 = 0x80063130u;
    // 0x8006312C: sw          $v0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r2;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056884)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063130u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063130;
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
    // 0x8006312C: sw          $v0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r2;
    after_2:
L_80063130:
    // 0x80063130: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80063134: lw          $v0, 0x1C($sp)
    ctx->r2 = MEM_W(ctx->r29, 0X1C);
    // 0x80063138: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x8006313C: jr          $ra
    {
    gpr jr_target_8006313C = ctx->r31;
    // 0x80063140: nop

    uint32_t jr_target_vram_8006313C = U32(jr_target_8006313C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8006313C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8006313C = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8006313C) {
    case 0x80063118u: goto L_80063118;
    case 0x80063128u: goto L_80063128;
    case 0x80063130u: goto L_80063130;
    default: break;
    }
    if (jr_target_vram_8006313C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8006313C);
        return;
    }
    return;
    }
    // 0x80063140: nop

;}
RECOMP_FUNC void static_5_80063160(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_80063160;
L_80063150:
    // 0x80063150: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80063154: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80063158: jal         0x80062A90
    ctx->r31 = 0x80063160u;
    // 0x8006315C: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063160u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063160;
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
    // 0x8006315C: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    after_0:
L_80063160:
    // 0x80063160: lw          $a0, 0x18($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X18);
    // 0x80063164: or          $a1, $v0, $zero
    ctx->r5 = ctx->r2 | 0;
    // 0x80063168: lui         $v1, 0x8008
    ctx->r3 = S32(U32(0X8008) << 16);
    // 0x8006316C: andi        $t6, $a0, 0x1
    ctx->r14 = ctx->r4 & 0X1;
    // 0x80063170: beq         $t6, $zero, L_8006318C
    if (ctx->r14 == 0) {
        // 0x80063174: andi        $t9, $a0, 0x2
        ctx->r25 = ctx->r4 & 0X2;
            goto L_8006318C;
    }
    // 0x80063174: andi        $t9, $a0, 0x2
    ctx->r25 = ctx->r4 & 0X2;
    // 0x80063178: addiu       $v1, $v1, -0x530C
    ctx->r3 = ADD32(ctx->r3, -0X530C);
    // 0x8006317C: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x80063180: lw          $t7, 0xC($v0)
    ctx->r15 = MEM_W(ctx->r2, 0XC);
    // 0x80063184: ori         $t8, $t7, 0x8
    ctx->r24 = ctx->r15 | 0X8;
    // 0x80063188: sw          $t8, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r24;
L_8006318C:
    // 0x8006318C: lui         $v1, 0x8008
    ctx->r3 = S32(U32(0X8008) << 16);
    // 0x80063190: beq         $t9, $zero, L_800631AC
    if (ctx->r25 == 0) {
        // 0x80063194: addiu       $v1, $v1, -0x530C
        ctx->r3 = ADD32(ctx->r3, -0X530C);
            goto L_800631AC;
    }
    // 0x80063194: addiu       $v1, $v1, -0x530C
    ctx->r3 = ADD32(ctx->r3, -0X530C);
    // 0x80063198: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x8006319C: addiu       $at, $zero, -0x9
    ctx->r1 = ADD32(0, -0X9);
    // 0x800631A0: lw          $t0, 0xC($v0)
    ctx->r8 = MEM_W(ctx->r2, 0XC);
    // 0x800631A4: and         $t1, $t0, $at
    ctx->r9 = ctx->r8 & ctx->r1;
    // 0x800631A8: sw          $t1, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r9;
L_800631AC:
    // 0x800631AC: andi        $t2, $a0, 0x4
    ctx->r10 = ctx->r4 & 0X4;
    // 0x800631B0: beq         $t2, $zero, L_800631C8
    if (ctx->r10 == 0) {
        // 0x800631B4: andi        $t5, $a0, 0x8
        ctx->r13 = ctx->r4 & 0X8;
            goto L_800631C8;
    }
    // 0x800631B4: andi        $t5, $a0, 0x8
    ctx->r13 = ctx->r4 & 0X8;
    // 0x800631B8: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x800631BC: lw          $t3, 0xC($v0)
    ctx->r11 = MEM_W(ctx->r2, 0XC);
    // 0x800631C0: ori         $t4, $t3, 0x4
    ctx->r12 = ctx->r11 | 0X4;
    // 0x800631C4: sw          $t4, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r12;
L_800631C8:
    // 0x800631C8: beq         $t5, $zero, L_800631E4
    if (ctx->r13 == 0) {
        // 0x800631CC: andi        $t8, $a0, 0x10
        ctx->r24 = ctx->r4 & 0X10;
            goto L_800631E4;
    }
    // 0x800631CC: andi        $t8, $a0, 0x10
    ctx->r24 = ctx->r4 & 0X10;
    // 0x800631D0: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x800631D4: addiu       $at, $zero, -0x5
    ctx->r1 = ADD32(0, -0X5);
    // 0x800631D8: lw          $t6, 0xC($v0)
    ctx->r14 = MEM_W(ctx->r2, 0XC);
    // 0x800631DC: and         $t7, $t6, $at
    ctx->r15 = ctx->r14 & ctx->r1;
    // 0x800631E0: sw          $t7, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r15;
L_800631E4:
    // 0x800631E4: beq         $t8, $zero, L_800631FC
    if (ctx->r24 == 0) {
        // 0x800631E8: andi        $t1, $a0, 0x20
        ctx->r9 = ctx->r4 & 0X20;
            goto L_800631FC;
    }
    // 0x800631E8: andi        $t1, $a0, 0x20
    ctx->r9 = ctx->r4 & 0X20;
    // 0x800631EC: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x800631F0: lw          $t9, 0xC($v0)
    ctx->r25 = MEM_W(ctx->r2, 0XC);
    // 0x800631F4: ori         $t0, $t9, 0x10
    ctx->r8 = ctx->r25 | 0X10;
    // 0x800631F8: sw          $t0, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r8;
L_800631FC:
    // 0x800631FC: beq         $t1, $zero, L_80063218
    if (ctx->r9 == 0) {
        // 0x80063200: andi        $t4, $a0, 0x40
        ctx->r12 = ctx->r4 & 0X40;
            goto L_80063218;
    }
    // 0x80063200: andi        $t4, $a0, 0x40
    ctx->r12 = ctx->r4 & 0X40;
    // 0x80063204: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x80063208: addiu       $at, $zero, -0x11
    ctx->r1 = ADD32(0, -0X11);
    // 0x8006320C: lw          $t2, 0xC($v0)
    ctx->r10 = MEM_W(ctx->r2, 0XC);
    // 0x80063210: and         $t3, $t2, $at
    ctx->r11 = ctx->r10 & ctx->r1;
    // 0x80063214: sw          $t3, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r11;
L_80063218:
    // 0x80063218: beq         $t4, $zero, L_80063248
    if (ctx->r12 == 0) {
        // 0x8006321C: andi        $t9, $a0, 0x80
        ctx->r25 = ctx->r4 & 0X80;
            goto L_80063248;
    }
    // 0x8006321C: andi        $t9, $a0, 0x80
    ctx->r25 = ctx->r4 & 0X80;
    // 0x80063220: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x80063224: lui         $at, 0x1
    ctx->r1 = S32(U32(0X1) << 16);
    // 0x80063228: lw          $t5, 0xC($v0)
    ctx->r13 = MEM_W(ctx->r2, 0XC);
    // 0x8006322C: or          $t6, $t5, $at
    ctx->r14 = ctx->r13 | ctx->r1;
    // 0x80063230: sw          $t6, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r14;
    // 0x80063234: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x80063238: addiu       $at, $zero, -0x301
    ctx->r1 = ADD32(0, -0X301);
    // 0x8006323C: lw          $t7, 0xC($v0)
    ctx->r15 = MEM_W(ctx->r2, 0XC);
    // 0x80063240: and         $t8, $t7, $at
    ctx->r24 = ctx->r15 & ctx->r1;
    // 0x80063244: sw          $t8, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r24;
L_80063248:
    // 0x80063248: beql        $t9, $zero, L_80063288
    if (ctx->r25 == 0) {
        // 0x8006324C: lw          $v0, 0x0($v1)
        ctx->r2 = MEM_W(ctx->r3, 0X0);
            goto L_80063288;
    }
    goto skip_0;
    // 0x8006324C: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    skip_0:
    // 0x80063250: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x80063254: lui         $at, 0xFFFE
    ctx->r1 = S32(U32(0XFFFE) << 16);
    // 0x80063258: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x8006325C: lw          $t0, 0xC($v0)
    ctx->r8 = MEM_W(ctx->r2, 0XC);
    // 0x80063260: and         $t1, $t0, $at
    ctx->r9 = ctx->r8 & ctx->r1;
    // 0x80063264: sw          $t1, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r9;
    // 0x80063268: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x8006326C: lw          $t3, 0x8($v0)
    ctx->r11 = MEM_W(ctx->r2, 0X8);
    // 0x80063270: lw          $t2, 0xC($v0)
    ctx->r10 = MEM_W(ctx->r2, 0XC);
    // 0x80063274: lw          $t4, 0x4($t3)
    ctx->r12 = MEM_W(ctx->r11, 0X4);
    // 0x80063278: andi        $t5, $t4, 0x300
    ctx->r13 = ctx->r12 & 0X300;
    // 0x8006327C: or          $t6, $t2, $t5
    ctx->r14 = ctx->r10 | ctx->r13;
    // 0x80063280: sw          $t6, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r14;
    // 0x80063284: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
L_80063288:
    // 0x80063288: or          $a0, $a1, $zero
    ctx->r4 = ctx->r5 | 0;
    // 0x8006328C: lhu         $t7, 0x0($v0)
    ctx->r15 = MEM_HU(ctx->r2, 0X0);
    // 0x80063290: ori         $t8, $t7, 0x8
    ctx->r24 = ctx->r15 | 0X8;
    // 0x80063294: jal         0x80062B00
    ctx->r31 = 0x8006329Cu;
    // 0x80063298: sh          $t8, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r24;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8006329Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8006329C;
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
    // 0x80063298: sh          $t8, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r24;
    after_1:
L_8006329C:
    // 0x8006329C: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x800632A0: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x800632A4: jr          $ra
    {
    gpr jr_target_800632A4 = ctx->r31;
    // 0x800632A8: nop

    uint32_t jr_target_vram_800632A4 = U32(jr_target_800632A4);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_800632A4 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_800632A4 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_800632A4) {
    case 0x80063160u: goto L_80063160;
    case 0x8006318Cu: goto L_8006318C;
    case 0x800631ACu: goto L_800631AC;
    case 0x800631C8u: goto L_800631C8;
    case 0x800631E4u: goto L_800631E4;
    case 0x800631FCu: goto L_800631FC;
    case 0x80063218u: goto L_80063218;
    case 0x80063248u: goto L_80063248;
    case 0x80063288u: goto L_80063288;
    case 0x8006329Cu: goto L_8006329C;
    default: break;
    }
    if (jr_target_vram_800632A4 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_800632A4);
        return;
    }
    return;
    }
    // 0x800632A8: nop

;}
RECOMP_FUNC void static_5_8006329C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8006329C;
L_80063150:
    // 0x80063150: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x80063154: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80063158: jal         0x80062A90
    ctx->r31 = 0x80063160u;
    // 0x8006315C: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063160u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063160;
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
    // 0x8006315C: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    after_0:
L_80063160:
    // 0x80063160: lw          $a0, 0x18($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X18);
    // 0x80063164: or          $a1, $v0, $zero
    ctx->r5 = ctx->r2 | 0;
    // 0x80063168: lui         $v1, 0x8008
    ctx->r3 = S32(U32(0X8008) << 16);
    // 0x8006316C: andi        $t6, $a0, 0x1
    ctx->r14 = ctx->r4 & 0X1;
    // 0x80063170: beq         $t6, $zero, L_8006318C
    if (ctx->r14 == 0) {
        // 0x80063174: andi        $t9, $a0, 0x2
        ctx->r25 = ctx->r4 & 0X2;
            goto L_8006318C;
    }
    // 0x80063174: andi        $t9, $a0, 0x2
    ctx->r25 = ctx->r4 & 0X2;
    // 0x80063178: addiu       $v1, $v1, -0x530C
    ctx->r3 = ADD32(ctx->r3, -0X530C);
    // 0x8006317C: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x80063180: lw          $t7, 0xC($v0)
    ctx->r15 = MEM_W(ctx->r2, 0XC);
    // 0x80063184: ori         $t8, $t7, 0x8
    ctx->r24 = ctx->r15 | 0X8;
    // 0x80063188: sw          $t8, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r24;
L_8006318C:
    // 0x8006318C: lui         $v1, 0x8008
    ctx->r3 = S32(U32(0X8008) << 16);
    // 0x80063190: beq         $t9, $zero, L_800631AC
    if (ctx->r25 == 0) {
        // 0x80063194: addiu       $v1, $v1, -0x530C
        ctx->r3 = ADD32(ctx->r3, -0X530C);
            goto L_800631AC;
    }
    // 0x80063194: addiu       $v1, $v1, -0x530C
    ctx->r3 = ADD32(ctx->r3, -0X530C);
    // 0x80063198: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x8006319C: addiu       $at, $zero, -0x9
    ctx->r1 = ADD32(0, -0X9);
    // 0x800631A0: lw          $t0, 0xC($v0)
    ctx->r8 = MEM_W(ctx->r2, 0XC);
    // 0x800631A4: and         $t1, $t0, $at
    ctx->r9 = ctx->r8 & ctx->r1;
    // 0x800631A8: sw          $t1, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r9;
L_800631AC:
    // 0x800631AC: andi        $t2, $a0, 0x4
    ctx->r10 = ctx->r4 & 0X4;
    // 0x800631B0: beq         $t2, $zero, L_800631C8
    if (ctx->r10 == 0) {
        // 0x800631B4: andi        $t5, $a0, 0x8
        ctx->r13 = ctx->r4 & 0X8;
            goto L_800631C8;
    }
    // 0x800631B4: andi        $t5, $a0, 0x8
    ctx->r13 = ctx->r4 & 0X8;
    // 0x800631B8: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x800631BC: lw          $t3, 0xC($v0)
    ctx->r11 = MEM_W(ctx->r2, 0XC);
    // 0x800631C0: ori         $t4, $t3, 0x4
    ctx->r12 = ctx->r11 | 0X4;
    // 0x800631C4: sw          $t4, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r12;
L_800631C8:
    // 0x800631C8: beq         $t5, $zero, L_800631E4
    if (ctx->r13 == 0) {
        // 0x800631CC: andi        $t8, $a0, 0x10
        ctx->r24 = ctx->r4 & 0X10;
            goto L_800631E4;
    }
    // 0x800631CC: andi        $t8, $a0, 0x10
    ctx->r24 = ctx->r4 & 0X10;
    // 0x800631D0: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x800631D4: addiu       $at, $zero, -0x5
    ctx->r1 = ADD32(0, -0X5);
    // 0x800631D8: lw          $t6, 0xC($v0)
    ctx->r14 = MEM_W(ctx->r2, 0XC);
    // 0x800631DC: and         $t7, $t6, $at
    ctx->r15 = ctx->r14 & ctx->r1;
    // 0x800631E0: sw          $t7, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r15;
L_800631E4:
    // 0x800631E4: beq         $t8, $zero, L_800631FC
    if (ctx->r24 == 0) {
        // 0x800631E8: andi        $t1, $a0, 0x20
        ctx->r9 = ctx->r4 & 0X20;
            goto L_800631FC;
    }
    // 0x800631E8: andi        $t1, $a0, 0x20
    ctx->r9 = ctx->r4 & 0X20;
    // 0x800631EC: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x800631F0: lw          $t9, 0xC($v0)
    ctx->r25 = MEM_W(ctx->r2, 0XC);
    // 0x800631F4: ori         $t0, $t9, 0x10
    ctx->r8 = ctx->r25 | 0X10;
    // 0x800631F8: sw          $t0, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r8;
L_800631FC:
    // 0x800631FC: beq         $t1, $zero, L_80063218
    if (ctx->r9 == 0) {
        // 0x80063200: andi        $t4, $a0, 0x40
        ctx->r12 = ctx->r4 & 0X40;
            goto L_80063218;
    }
    // 0x80063200: andi        $t4, $a0, 0x40
    ctx->r12 = ctx->r4 & 0X40;
    // 0x80063204: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x80063208: addiu       $at, $zero, -0x11
    ctx->r1 = ADD32(0, -0X11);
    // 0x8006320C: lw          $t2, 0xC($v0)
    ctx->r10 = MEM_W(ctx->r2, 0XC);
    // 0x80063210: and         $t3, $t2, $at
    ctx->r11 = ctx->r10 & ctx->r1;
    // 0x80063214: sw          $t3, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r11;
L_80063218:
    // 0x80063218: beq         $t4, $zero, L_80063248
    if (ctx->r12 == 0) {
        // 0x8006321C: andi        $t9, $a0, 0x80
        ctx->r25 = ctx->r4 & 0X80;
            goto L_80063248;
    }
    // 0x8006321C: andi        $t9, $a0, 0x80
    ctx->r25 = ctx->r4 & 0X80;
    // 0x80063220: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x80063224: lui         $at, 0x1
    ctx->r1 = S32(U32(0X1) << 16);
    // 0x80063228: lw          $t5, 0xC($v0)
    ctx->r13 = MEM_W(ctx->r2, 0XC);
    // 0x8006322C: or          $t6, $t5, $at
    ctx->r14 = ctx->r13 | ctx->r1;
    // 0x80063230: sw          $t6, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r14;
    // 0x80063234: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x80063238: addiu       $at, $zero, -0x301
    ctx->r1 = ADD32(0, -0X301);
    // 0x8006323C: lw          $t7, 0xC($v0)
    ctx->r15 = MEM_W(ctx->r2, 0XC);
    // 0x80063240: and         $t8, $t7, $at
    ctx->r24 = ctx->r15 & ctx->r1;
    // 0x80063244: sw          $t8, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r24;
L_80063248:
    // 0x80063248: beql        $t9, $zero, L_80063288
    if (ctx->r25 == 0) {
        // 0x8006324C: lw          $v0, 0x0($v1)
        ctx->r2 = MEM_W(ctx->r3, 0X0);
            goto L_80063288;
    }
    goto skip_0;
    // 0x8006324C: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    skip_0:
    // 0x80063250: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x80063254: lui         $at, 0xFFFE
    ctx->r1 = S32(U32(0XFFFE) << 16);
    // 0x80063258: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x8006325C: lw          $t0, 0xC($v0)
    ctx->r8 = MEM_W(ctx->r2, 0XC);
    // 0x80063260: and         $t1, $t0, $at
    ctx->r9 = ctx->r8 & ctx->r1;
    // 0x80063264: sw          $t1, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r9;
    // 0x80063268: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x8006326C: lw          $t3, 0x8($v0)
    ctx->r11 = MEM_W(ctx->r2, 0X8);
    // 0x80063270: lw          $t2, 0xC($v0)
    ctx->r10 = MEM_W(ctx->r2, 0XC);
    // 0x80063274: lw          $t4, 0x4($t3)
    ctx->r12 = MEM_W(ctx->r11, 0X4);
    // 0x80063278: andi        $t5, $t4, 0x300
    ctx->r13 = ctx->r12 & 0X300;
    // 0x8006327C: or          $t6, $t2, $t5
    ctx->r14 = ctx->r10 | ctx->r13;
    // 0x80063280: sw          $t6, 0xC($v0)
    MEM_W(0XC, ctx->r2) = ctx->r14;
    // 0x80063284: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
L_80063288:
    // 0x80063288: or          $a0, $a1, $zero
    ctx->r4 = ctx->r5 | 0;
    // 0x8006328C: lhu         $t7, 0x0($v0)
    ctx->r15 = MEM_HU(ctx->r2, 0X0);
    // 0x80063290: ori         $t8, $t7, 0x8
    ctx->r24 = ctx->r15 | 0X8;
    // 0x80063294: jal         0x80062B00
    ctx->r31 = 0x8006329Cu;
    // 0x80063298: sh          $t8, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r24;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8006329Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8006329C;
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
    // 0x80063298: sh          $t8, 0x0($v0)
    MEM_H(0X0, ctx->r2) = ctx->r24;
    after_1:
L_8006329C:
    // 0x8006329C: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x800632A0: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x800632A4: jr          $ra
    {
    gpr jr_target_800632A4 = ctx->r31;
    // 0x800632A8: nop

    uint32_t jr_target_vram_800632A4 = U32(jr_target_800632A4);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_800632A4 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_800632A4 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_800632A4) {
    case 0x80063160u: goto L_80063160;
    case 0x8006318Cu: goto L_8006318C;
    case 0x800631ACu: goto L_800631AC;
    case 0x800631C8u: goto L_800631C8;
    case 0x800631E4u: goto L_800631E4;
    case 0x800631FCu: goto L_800631FC;
    case 0x80063218u: goto L_80063218;
    case 0x80063248u: goto L_80063248;
    case 0x80063288u: goto L_80063288;
    case 0x8006329Cu: goto L_8006329C;
    default: break;
    }
    if (jr_target_vram_800632A4 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_800632A4);
        return;
    }
    return;
    }
    // 0x800632A8: nop

;}
RECOMP_FUNC void static_5_800632FC(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_800632FC;
L_800632E0:
    // 0x800632E0: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x800632E4: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x800632E8: sw          $a0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r4;
    // 0x800632EC: sw          $a1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r5;
    // 0x800632F0: sw          $a2, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r6;
    // 0x800632F4: jal         0x80062A90
    ctx->r31 = 0x800632FCu;
    // 0x800632F8: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x800632FCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_800632FC;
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
    // 0x800632F8: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_800632FC:
    // 0x800632FC: lui         $t7, 0x8008
    ctx->r15 = S32(U32(0X8008) << 16);
    // 0x80063300: lw          $t7, -0x530C($t7)
    ctx->r15 = MEM_W(ctx->r15, -0X530C);
    // 0x80063304: lw          $t6, 0x28($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X28);
    // 0x80063308: lui         $t9, 0x8008
    ctx->r25 = S32(U32(0X8008) << 16);
    // 0x8006330C: lui         $t1, 0x8008
    ctx->r9 = S32(U32(0X8008) << 16);
    // 0x80063310: sw          $t6, 0x10($t7)
    MEM_W(0X10, ctx->r15) = ctx->r14;
    // 0x80063314: lw          $t9, -0x530C($t9)
    ctx->r25 = MEM_W(ctx->r25, -0X530C);
    // 0x80063318: lw          $t8, 0x2C($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X2C);
    // 0x8006331C: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x80063320: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80063324: sw          $t8, 0x14($t9)
    MEM_W(0X14, ctx->r25) = ctx->r24;
    // 0x80063328: lw          $t1, -0x530C($t1)
    ctx->r9 = MEM_W(ctx->r9, -0X530C);
    // 0x8006332C: lw          $t0, 0x30($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X30);
    // 0x80063330: jal         0x80062B00
    ctx->r31 = 0x80063338u;
    // 0x80063334: sh          $t0, 0x2($t1)
    MEM_H(0X2, ctx->r9) = ctx->r8;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063338u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063338;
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
    // 0x80063334: sh          $t0, 0x2($t1)
    MEM_H(0X2, ctx->r9) = ctx->r8;
    after_1:
L_80063338:
    // 0x80063338: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x8006333C: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80063340: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x80063344: jr          $ra
    {
    gpr jr_target_80063344 = ctx->r31;
    // 0x80063348: nop

    uint32_t jr_target_vram_80063344 = U32(jr_target_80063344);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80063344 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80063344 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80063344) {
    case 0x800632FCu: goto L_800632FC;
    case 0x80063338u: goto L_80063338;
    default: break;
    }
    if (jr_target_vram_80063344 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80063344);
        return;
    }
    return;
    }
    // 0x80063348: nop

;}
RECOMP_FUNC void static_5_80063338(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_80063338;
L_800632E0:
    // 0x800632E0: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x800632E4: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x800632E8: sw          $a0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r4;
    // 0x800632EC: sw          $a1, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r5;
    // 0x800632F0: sw          $a2, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r6;
    // 0x800632F4: jal         0x80062A90
    ctx->r31 = 0x800632FCu;
    // 0x800632F8: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x800632FCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_800632FC;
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
    // 0x800632F8: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_800632FC:
    // 0x800632FC: lui         $t7, 0x8008
    ctx->r15 = S32(U32(0X8008) << 16);
    // 0x80063300: lw          $t7, -0x530C($t7)
    ctx->r15 = MEM_W(ctx->r15, -0X530C);
    // 0x80063304: lw          $t6, 0x28($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X28);
    // 0x80063308: lui         $t9, 0x8008
    ctx->r25 = S32(U32(0X8008) << 16);
    // 0x8006330C: lui         $t1, 0x8008
    ctx->r9 = S32(U32(0X8008) << 16);
    // 0x80063310: sw          $t6, 0x10($t7)
    MEM_W(0X10, ctx->r15) = ctx->r14;
    // 0x80063314: lw          $t9, -0x530C($t9)
    ctx->r25 = MEM_W(ctx->r25, -0X530C);
    // 0x80063318: lw          $t8, 0x2C($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X2C);
    // 0x8006331C: or          $s0, $v0, $zero
    ctx->r16 = ctx->r2 | 0;
    // 0x80063320: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x80063324: sw          $t8, 0x14($t9)
    MEM_W(0X14, ctx->r25) = ctx->r24;
    // 0x80063328: lw          $t1, -0x530C($t1)
    ctx->r9 = MEM_W(ctx->r9, -0X530C);
    // 0x8006332C: lw          $t0, 0x30($sp)
    ctx->r8 = MEM_W(ctx->r29, 0X30);
    // 0x80063330: jal         0x80062B00
    ctx->r31 = 0x80063338u;
    // 0x80063334: sh          $t0, 0x2($t1)
    MEM_H(0X2, ctx->r9) = ctx->r8;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063338u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063338;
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
    // 0x80063334: sh          $t0, 0x2($t1)
    MEM_H(0X2, ctx->r9) = ctx->r8;
    after_1:
L_80063338:
    // 0x80063338: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x8006333C: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80063340: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x80063344: jr          $ra
    {
    gpr jr_target_80063344 = ctx->r31;
    // 0x80063348: nop

    uint32_t jr_target_vram_80063344 = U32(jr_target_80063344);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80063344 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80063344 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80063344) {
    case 0x800632FCu: goto L_800632FC;
    case 0x80063338u: goto L_80063338;
    default: break;
    }
    if (jr_target_vram_80063344 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80063344);
        return;
    }
    return;
    }
    // 0x80063348: nop

;}
RECOMP_FUNC void static_5_80063520(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_80063520;
L_80063510:
    // 0x80063510: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80063514: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80063518: jal         0x80056840
    ctx->r31 = 0x80063520u;
    // 0x8006351C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056840)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063520u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063520;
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
    // 0x8006351C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_80063520:
    // 0x80063520: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x80063524: lw          $t6, -0x51C0($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X51C0);
    // 0x80063528: lui         $s0, 0x8010
    ctx->r16 = S32(U32(0X8010) << 16);
    // 0x8006352C: addiu       $s0, $s0, 0x38D0
    ctx->r16 = ADD32(ctx->r16, 0X38D0);
    // 0x80063530: bne         $t6, $zero, L_8006354C
    if (ctx->r14 != 0) {
        // 0x80063534: lui         $at, 0x8008
        ctx->r1 = S32(U32(0X8008) << 16);
            goto L_8006354C;
    }
    // 0x80063534: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x80063538: jal         0x80056884
    ctx->r31 = 0x80063540u;
    // 0x8006353C: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056884)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063540u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063540;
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
    // 0x8006353C: nop

    after_1:
L_80063540:
    // 0x80063540: lui         $s0, 0x8010
    ctx->r16 = S32(U32(0X8010) << 16);
    // 0x80063544: b           L_80063650
    // 0x80063548: addiu       $v0, $s0, 0x38D0
        ctx->r2 = ADD32(ctx->r16, 0X38D0);
            goto L_80063650;
    // 0x80063548: addiu       $v0, $s0, 0x38D0
    ctx->r2 = ADD32(ctx->r16, 0X38D0);
L_8006354C:
    // 0x8006354C: sw          $zero, -0x51C0($at)
    MEM_W(-0X51C0, ctx->r1) = 0;
    // 0x80063550: lui         $t7, 0xB000
    ctx->r15 = S32(U32(0XB000) << 16);
    // 0x80063554: lui         $a0, 0x8010
    ctx->r4 = S32(U32(0X8010) << 16);
    // 0x80063558: sb          $zero, 0x4($s0)
    MEM_B(0X4, ctx->r16) = 0;
    // 0x8006355C: sw          $t7, 0xC($s0)
    MEM_W(0XC, ctx->r16) = ctx->r15;
    // 0x80063560: sb          $zero, 0x9($s0)
    MEM_B(0X9, ctx->r16) = 0;
    // 0x80063564: sw          $zero, 0x10($s0)
    MEM_W(0X10, ctx->r16) = 0;
    // 0x80063568: addiu       $a0, $a0, 0x38E4
    ctx->r4 = ADD32(ctx->r4, 0X38E4);
    // 0x8006356C: jal         0x80057FD0
    ctx->r31 = 0x80063574u;
    // 0x80063570: addiu       $a1, $zero, 0x60
    ctx->r5 = ADD32(0, 0X60);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    _bzero(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063574u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063574;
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
    // 0x80063570: addiu       $a1, $zero, 0x60
    ctx->r5 = ADD32(0, 0X60);
    after_2:
L_80063574:
    // 0x80063574: lui         $v1, 0xA460
    ctx->r3 = S32(U32(0XA460) << 16);
    // 0x80063578: ori         $v1, $v1, 0x10
    ctx->r3 = ctx->r3 | 0X10;
    // 0x8006357C: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x80063580: lui         $a3, 0xA460
    ctx->r7 = S32(U32(0XA460) << 16);
    // 0x80063584: ori         $a3, $a3, 0x14
    ctx->r7 = ctx->r7 | 0X14;
    // 0x80063588: andi        $t8, $v0, 0x3
    ctx->r24 = ctx->r2 & 0X3;
    // 0x8006358C: beq         $t8, $zero, L_800635A4
    if (ctx->r24 == 0) {
        // 0x80063590: lui         $t0, 0xA460
        ctx->r8 = S32(U32(0XA460) << 16);
            goto L_800635A4;
    }
    // 0x80063590: lui         $t0, 0xA460
    ctx->r8 = S32(U32(0XA460) << 16);
    // 0x80063594: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
L_80063598:
    // 0x80063598: andi        $t9, $v0, 0x3
    ctx->r25 = ctx->r2 & 0X3;
    // 0x8006359C: bnel        $t9, $zero, L_80063598
    if (ctx->r25 != 0) {
        // 0x800635A0: lw          $v0, 0x0($v1)
        ctx->r2 = MEM_W(ctx->r3, 0X0);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8006359Cu)
            goto L_80063598;
    }
    goto skip_0;
    // 0x800635A0: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    skip_0:
L_800635A4:
    // 0x800635A4: lw          $v1, 0x0($a3)
    ctx->r3 = MEM_W(ctx->r7, 0X0);
    // 0x800635A8: ori         $t0, $t0, 0x1C
    ctx->r8 = ctx->r8 | 0X1C;
    // 0x800635AC: lui         $t1, 0xA460
    ctx->r9 = S32(U32(0XA460) << 16);
    // 0x800635B0: lw          $a0, 0x0($t0)
    ctx->r4 = MEM_W(ctx->r8, 0X0);
    // 0x800635B4: ori         $t1, $t1, 0x20
    ctx->r9 = ctx->r9 | 0X20;
    // 0x800635B8: lui         $t2, 0xA460
    ctx->r10 = S32(U32(0XA460) << 16);
    // 0x800635BC: lw          $a1, 0x0($t1)
    ctx->r5 = MEM_W(ctx->r9, 0X0);
    // 0x800635C0: ori         $t2, $t2, 0x18
    ctx->r10 = ctx->r10 | 0X18;
    // 0x800635C4: lw          $a2, 0x0($t2)
    ctx->r6 = MEM_W(ctx->r10, 0X0);
    // 0x800635C8: addiu       $t3, $zero, 0xFF
    ctx->r11 = ADD32(0, 0XFF);
    // 0x800635CC: sw          $t3, 0x0($a3)
    MEM_W(0X0, ctx->r7) = ctx->r11;
    // 0x800635D0: sw          $zero, 0x0($t0)
    MEM_W(0X0, ctx->r8) = 0;
    // 0x800635D4: addiu       $t4, $zero, 0x3
    ctx->r12 = ADD32(0, 0X3);
    // 0x800635D8: sw          $t4, 0x0($t1)
    MEM_W(0X0, ctx->r9) = ctx->r12;
    // 0x800635DC: sw          $t3, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r11;
    // 0x800635E0: lw          $t5, 0xC($s0)
    ctx->r13 = MEM_W(ctx->r16, 0XC);
    // 0x800635E4: lui         $at, 0xA000
    ctx->r1 = S32(U32(0XA000) << 16);
    // 0x800635E8: or          $t6, $t5, $at
    ctx->r14 = ctx->r13 | ctx->r1;
    // 0x800635EC: lw          $v0, 0x0($t6)
    ctx->r2 = MEM_W(ctx->r14, 0X0);
    // 0x800635F0: srl         $t8, $v0, 16
    ctx->r24 = S32(U32(ctx->r2) >> 16);
    // 0x800635F4: srl         $t4, $v0, 20
    ctx->r12 = S32(U32(ctx->r2) >> 20);
    // 0x800635F8: andi        $t9, $t8, 0xF
    ctx->r25 = ctx->r24 & 0XF;
    // 0x800635FC: andi        $t5, $t4, 0xF
    ctx->r13 = ctx->r12 & 0XF;
    // 0x80063600: srl         $t7, $v0, 8
    ctx->r15 = S32(U32(ctx->r2) >> 8);
    // 0x80063604: sb          $t9, 0x6($s0)
    MEM_B(0X6, ctx->r16) = ctx->r25;
    // 0x80063608: sb          $t5, 0x7($s0)
    MEM_B(0X7, ctx->r16) = ctx->r13;
    // 0x8006360C: sb          $t7, 0x8($s0)
    MEM_B(0X8, ctx->r16) = ctx->r15;
    // 0x80063610: sb          $v0, 0x5($s0)
    MEM_B(0X5, ctx->r16) = ctx->r2;
    // 0x80063614: sw          $v1, 0x0($a3)
    MEM_W(0X0, ctx->r7) = ctx->r3;
    // 0x80063618: sw          $a0, 0x0($t0)
    MEM_W(0X0, ctx->r8) = ctx->r4;
    // 0x8006361C: sw          $a1, 0x0($t1)
    MEM_W(0X0, ctx->r9) = ctx->r5;
    // 0x80063620: jal         0x80062A90
    ctx->r31 = 0x80063628u;
    // 0x80063624: sw          $a2, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r6;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063628u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063628;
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
    // 0x80063624: sw          $a2, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r6;
    after_3:
L_80063628:
    // 0x80063628: lui         $v1, 0x8008
    ctx->r3 = S32(U32(0X8008) << 16);
    // 0x8006362C: addiu       $v1, $v1, -0x5784
    ctx->r3 = ADD32(ctx->r3, -0X5784);
    // 0x80063630: lw          $t8, 0x0($v1)
    ctx->r24 = MEM_W(ctx->r3, 0X0);
    // 0x80063634: sw          $s0, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r16;
    // 0x80063638: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x8006363C: jal         0x80062B00
    ctx->r31 = 0x80063644u;
    // 0x80063640: sw          $t8, 0x0($s0)
    MEM_W(0X0, ctx->r16) = ctx->r24;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063644u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063644;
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
    // 0x80063640: sw          $t8, 0x0($s0)
    MEM_W(0X0, ctx->r16) = ctx->r24;
    after_4:
L_80063644:
    // 0x80063644: jal         0x80056884
    ctx->r31 = 0x8006364Cu;
    // 0x80063648: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056884)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8006364Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8006364C;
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
    // 0x80063648: nop

    after_5:
L_8006364C:
    // 0x8006364C: or          $v0, $s0, $zero
    ctx->r2 = ctx->r16 | 0;
L_80063650:
    // 0x80063650: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80063654: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80063658: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x8006365C: jr          $ra
    {
    gpr jr_target_8006365C = ctx->r31;
    // 0x80063660: nop

    uint32_t jr_target_vram_8006365C = U32(jr_target_8006365C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8006365C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8006365C = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8006365C) {
    case 0x80063520u: goto L_80063520;
    case 0x80063540u: goto L_80063540;
    case 0x8006354Cu: goto L_8006354C;
    case 0x80063574u: goto L_80063574;
    case 0x80063598u: goto L_80063598;
    case 0x800635A4u: goto L_800635A4;
    case 0x80063628u: goto L_80063628;
    case 0x80063644u: goto L_80063644;
    case 0x8006364Cu: goto L_8006364C;
    case 0x80063650u: goto L_80063650;
    default: break;
    }
    if (jr_target_vram_8006365C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8006365C);
        return;
    }
    return;
    }
    // 0x80063660: nop

;}
RECOMP_FUNC void static_5_80063540(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_80063540;
L_80063510:
    // 0x80063510: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80063514: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80063518: jal         0x80056840
    ctx->r31 = 0x80063520u;
    // 0x8006351C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056840)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063520u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063520;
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
    // 0x8006351C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_80063520:
    // 0x80063520: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x80063524: lw          $t6, -0x51C0($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X51C0);
    // 0x80063528: lui         $s0, 0x8010
    ctx->r16 = S32(U32(0X8010) << 16);
    // 0x8006352C: addiu       $s0, $s0, 0x38D0
    ctx->r16 = ADD32(ctx->r16, 0X38D0);
    // 0x80063530: bne         $t6, $zero, L_8006354C
    if (ctx->r14 != 0) {
        // 0x80063534: lui         $at, 0x8008
        ctx->r1 = S32(U32(0X8008) << 16);
            goto L_8006354C;
    }
    // 0x80063534: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x80063538: jal         0x80056884
    ctx->r31 = 0x80063540u;
    // 0x8006353C: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056884)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063540u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063540;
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
    // 0x8006353C: nop

    after_1:
L_80063540:
    // 0x80063540: lui         $s0, 0x8010
    ctx->r16 = S32(U32(0X8010) << 16);
    // 0x80063544: b           L_80063650
    // 0x80063548: addiu       $v0, $s0, 0x38D0
        ctx->r2 = ADD32(ctx->r16, 0X38D0);
            goto L_80063650;
    // 0x80063548: addiu       $v0, $s0, 0x38D0
    ctx->r2 = ADD32(ctx->r16, 0X38D0);
L_8006354C:
    // 0x8006354C: sw          $zero, -0x51C0($at)
    MEM_W(-0X51C0, ctx->r1) = 0;
    // 0x80063550: lui         $t7, 0xB000
    ctx->r15 = S32(U32(0XB000) << 16);
    // 0x80063554: lui         $a0, 0x8010
    ctx->r4 = S32(U32(0X8010) << 16);
    // 0x80063558: sb          $zero, 0x4($s0)
    MEM_B(0X4, ctx->r16) = 0;
    // 0x8006355C: sw          $t7, 0xC($s0)
    MEM_W(0XC, ctx->r16) = ctx->r15;
    // 0x80063560: sb          $zero, 0x9($s0)
    MEM_B(0X9, ctx->r16) = 0;
    // 0x80063564: sw          $zero, 0x10($s0)
    MEM_W(0X10, ctx->r16) = 0;
    // 0x80063568: addiu       $a0, $a0, 0x38E4
    ctx->r4 = ADD32(ctx->r4, 0X38E4);
    // 0x8006356C: jal         0x80057FD0
    ctx->r31 = 0x80063574u;
    // 0x80063570: addiu       $a1, $zero, 0x60
    ctx->r5 = ADD32(0, 0X60);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    _bzero(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063574u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063574;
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
    // 0x80063570: addiu       $a1, $zero, 0x60
    ctx->r5 = ADD32(0, 0X60);
    after_2:
L_80063574:
    // 0x80063574: lui         $v1, 0xA460
    ctx->r3 = S32(U32(0XA460) << 16);
    // 0x80063578: ori         $v1, $v1, 0x10
    ctx->r3 = ctx->r3 | 0X10;
    // 0x8006357C: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x80063580: lui         $a3, 0xA460
    ctx->r7 = S32(U32(0XA460) << 16);
    // 0x80063584: ori         $a3, $a3, 0x14
    ctx->r7 = ctx->r7 | 0X14;
    // 0x80063588: andi        $t8, $v0, 0x3
    ctx->r24 = ctx->r2 & 0X3;
    // 0x8006358C: beq         $t8, $zero, L_800635A4
    if (ctx->r24 == 0) {
        // 0x80063590: lui         $t0, 0xA460
        ctx->r8 = S32(U32(0XA460) << 16);
            goto L_800635A4;
    }
    // 0x80063590: lui         $t0, 0xA460
    ctx->r8 = S32(U32(0XA460) << 16);
    // 0x80063594: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
L_80063598:
    // 0x80063598: andi        $t9, $v0, 0x3
    ctx->r25 = ctx->r2 & 0X3;
    // 0x8006359C: bnel        $t9, $zero, L_80063598
    if (ctx->r25 != 0) {
        // 0x800635A0: lw          $v0, 0x0($v1)
        ctx->r2 = MEM_W(ctx->r3, 0X0);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8006359Cu)
            goto L_80063598;
    }
    goto skip_0;
    // 0x800635A0: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    skip_0:
L_800635A4:
    // 0x800635A4: lw          $v1, 0x0($a3)
    ctx->r3 = MEM_W(ctx->r7, 0X0);
    // 0x800635A8: ori         $t0, $t0, 0x1C
    ctx->r8 = ctx->r8 | 0X1C;
    // 0x800635AC: lui         $t1, 0xA460
    ctx->r9 = S32(U32(0XA460) << 16);
    // 0x800635B0: lw          $a0, 0x0($t0)
    ctx->r4 = MEM_W(ctx->r8, 0X0);
    // 0x800635B4: ori         $t1, $t1, 0x20
    ctx->r9 = ctx->r9 | 0X20;
    // 0x800635B8: lui         $t2, 0xA460
    ctx->r10 = S32(U32(0XA460) << 16);
    // 0x800635BC: lw          $a1, 0x0($t1)
    ctx->r5 = MEM_W(ctx->r9, 0X0);
    // 0x800635C0: ori         $t2, $t2, 0x18
    ctx->r10 = ctx->r10 | 0X18;
    // 0x800635C4: lw          $a2, 0x0($t2)
    ctx->r6 = MEM_W(ctx->r10, 0X0);
    // 0x800635C8: addiu       $t3, $zero, 0xFF
    ctx->r11 = ADD32(0, 0XFF);
    // 0x800635CC: sw          $t3, 0x0($a3)
    MEM_W(0X0, ctx->r7) = ctx->r11;
    // 0x800635D0: sw          $zero, 0x0($t0)
    MEM_W(0X0, ctx->r8) = 0;
    // 0x800635D4: addiu       $t4, $zero, 0x3
    ctx->r12 = ADD32(0, 0X3);
    // 0x800635D8: sw          $t4, 0x0($t1)
    MEM_W(0X0, ctx->r9) = ctx->r12;
    // 0x800635DC: sw          $t3, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r11;
    // 0x800635E0: lw          $t5, 0xC($s0)
    ctx->r13 = MEM_W(ctx->r16, 0XC);
    // 0x800635E4: lui         $at, 0xA000
    ctx->r1 = S32(U32(0XA000) << 16);
    // 0x800635E8: or          $t6, $t5, $at
    ctx->r14 = ctx->r13 | ctx->r1;
    // 0x800635EC: lw          $v0, 0x0($t6)
    ctx->r2 = MEM_W(ctx->r14, 0X0);
    // 0x800635F0: srl         $t8, $v0, 16
    ctx->r24 = S32(U32(ctx->r2) >> 16);
    // 0x800635F4: srl         $t4, $v0, 20
    ctx->r12 = S32(U32(ctx->r2) >> 20);
    // 0x800635F8: andi        $t9, $t8, 0xF
    ctx->r25 = ctx->r24 & 0XF;
    // 0x800635FC: andi        $t5, $t4, 0xF
    ctx->r13 = ctx->r12 & 0XF;
    // 0x80063600: srl         $t7, $v0, 8
    ctx->r15 = S32(U32(ctx->r2) >> 8);
    // 0x80063604: sb          $t9, 0x6($s0)
    MEM_B(0X6, ctx->r16) = ctx->r25;
    // 0x80063608: sb          $t5, 0x7($s0)
    MEM_B(0X7, ctx->r16) = ctx->r13;
    // 0x8006360C: sb          $t7, 0x8($s0)
    MEM_B(0X8, ctx->r16) = ctx->r15;
    // 0x80063610: sb          $v0, 0x5($s0)
    MEM_B(0X5, ctx->r16) = ctx->r2;
    // 0x80063614: sw          $v1, 0x0($a3)
    MEM_W(0X0, ctx->r7) = ctx->r3;
    // 0x80063618: sw          $a0, 0x0($t0)
    MEM_W(0X0, ctx->r8) = ctx->r4;
    // 0x8006361C: sw          $a1, 0x0($t1)
    MEM_W(0X0, ctx->r9) = ctx->r5;
    // 0x80063620: jal         0x80062A90
    ctx->r31 = 0x80063628u;
    // 0x80063624: sw          $a2, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r6;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063628u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063628;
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
    // 0x80063624: sw          $a2, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r6;
    after_3:
L_80063628:
    // 0x80063628: lui         $v1, 0x8008
    ctx->r3 = S32(U32(0X8008) << 16);
    // 0x8006362C: addiu       $v1, $v1, -0x5784
    ctx->r3 = ADD32(ctx->r3, -0X5784);
    // 0x80063630: lw          $t8, 0x0($v1)
    ctx->r24 = MEM_W(ctx->r3, 0X0);
    // 0x80063634: sw          $s0, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r16;
    // 0x80063638: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x8006363C: jal         0x80062B00
    ctx->r31 = 0x80063644u;
    // 0x80063640: sw          $t8, 0x0($s0)
    MEM_W(0X0, ctx->r16) = ctx->r24;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063644u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063644;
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
    // 0x80063640: sw          $t8, 0x0($s0)
    MEM_W(0X0, ctx->r16) = ctx->r24;
    after_4:
L_80063644:
    // 0x80063644: jal         0x80056884
    ctx->r31 = 0x8006364Cu;
    // 0x80063648: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056884)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8006364Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8006364C;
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
    // 0x80063648: nop

    after_5:
L_8006364C:
    // 0x8006364C: or          $v0, $s0, $zero
    ctx->r2 = ctx->r16 | 0;
L_80063650:
    // 0x80063650: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80063654: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80063658: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x8006365C: jr          $ra
    {
    gpr jr_target_8006365C = ctx->r31;
    // 0x80063660: nop

    uint32_t jr_target_vram_8006365C = U32(jr_target_8006365C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8006365C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8006365C = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8006365C) {
    case 0x80063520u: goto L_80063520;
    case 0x80063540u: goto L_80063540;
    case 0x8006354Cu: goto L_8006354C;
    case 0x80063574u: goto L_80063574;
    case 0x80063598u: goto L_80063598;
    case 0x800635A4u: goto L_800635A4;
    case 0x80063628u: goto L_80063628;
    case 0x80063644u: goto L_80063644;
    case 0x8006364Cu: goto L_8006364C;
    case 0x80063650u: goto L_80063650;
    default: break;
    }
    if (jr_target_vram_8006365C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8006365C);
        return;
    }
    return;
    }
    // 0x80063660: nop

;}
RECOMP_FUNC void static_5_80063574(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_80063574;
L_80063510:
    // 0x80063510: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80063514: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80063518: jal         0x80056840
    ctx->r31 = 0x80063520u;
    // 0x8006351C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056840)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063520u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063520;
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
    // 0x8006351C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_80063520:
    // 0x80063520: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x80063524: lw          $t6, -0x51C0($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X51C0);
    // 0x80063528: lui         $s0, 0x8010
    ctx->r16 = S32(U32(0X8010) << 16);
    // 0x8006352C: addiu       $s0, $s0, 0x38D0
    ctx->r16 = ADD32(ctx->r16, 0X38D0);
    // 0x80063530: bne         $t6, $zero, L_8006354C
    if (ctx->r14 != 0) {
        // 0x80063534: lui         $at, 0x8008
        ctx->r1 = S32(U32(0X8008) << 16);
            goto L_8006354C;
    }
    // 0x80063534: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x80063538: jal         0x80056884
    ctx->r31 = 0x80063540u;
    // 0x8006353C: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056884)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063540u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063540;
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
    // 0x8006353C: nop

    after_1:
L_80063540:
    // 0x80063540: lui         $s0, 0x8010
    ctx->r16 = S32(U32(0X8010) << 16);
    // 0x80063544: b           L_80063650
    // 0x80063548: addiu       $v0, $s0, 0x38D0
        ctx->r2 = ADD32(ctx->r16, 0X38D0);
            goto L_80063650;
    // 0x80063548: addiu       $v0, $s0, 0x38D0
    ctx->r2 = ADD32(ctx->r16, 0X38D0);
L_8006354C:
    // 0x8006354C: sw          $zero, -0x51C0($at)
    MEM_W(-0X51C0, ctx->r1) = 0;
    // 0x80063550: lui         $t7, 0xB000
    ctx->r15 = S32(U32(0XB000) << 16);
    // 0x80063554: lui         $a0, 0x8010
    ctx->r4 = S32(U32(0X8010) << 16);
    // 0x80063558: sb          $zero, 0x4($s0)
    MEM_B(0X4, ctx->r16) = 0;
    // 0x8006355C: sw          $t7, 0xC($s0)
    MEM_W(0XC, ctx->r16) = ctx->r15;
    // 0x80063560: sb          $zero, 0x9($s0)
    MEM_B(0X9, ctx->r16) = 0;
    // 0x80063564: sw          $zero, 0x10($s0)
    MEM_W(0X10, ctx->r16) = 0;
    // 0x80063568: addiu       $a0, $a0, 0x38E4
    ctx->r4 = ADD32(ctx->r4, 0X38E4);
    // 0x8006356C: jal         0x80057FD0
    ctx->r31 = 0x80063574u;
    // 0x80063570: addiu       $a1, $zero, 0x60
    ctx->r5 = ADD32(0, 0X60);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    _bzero(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063574u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063574;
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
    // 0x80063570: addiu       $a1, $zero, 0x60
    ctx->r5 = ADD32(0, 0X60);
    after_2:
L_80063574:
    // 0x80063574: lui         $v1, 0xA460
    ctx->r3 = S32(U32(0XA460) << 16);
    // 0x80063578: ori         $v1, $v1, 0x10
    ctx->r3 = ctx->r3 | 0X10;
    // 0x8006357C: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x80063580: lui         $a3, 0xA460
    ctx->r7 = S32(U32(0XA460) << 16);
    // 0x80063584: ori         $a3, $a3, 0x14
    ctx->r7 = ctx->r7 | 0X14;
    // 0x80063588: andi        $t8, $v0, 0x3
    ctx->r24 = ctx->r2 & 0X3;
    // 0x8006358C: beq         $t8, $zero, L_800635A4
    if (ctx->r24 == 0) {
        // 0x80063590: lui         $t0, 0xA460
        ctx->r8 = S32(U32(0XA460) << 16);
            goto L_800635A4;
    }
    // 0x80063590: lui         $t0, 0xA460
    ctx->r8 = S32(U32(0XA460) << 16);
    // 0x80063594: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
L_80063598:
    // 0x80063598: andi        $t9, $v0, 0x3
    ctx->r25 = ctx->r2 & 0X3;
    // 0x8006359C: bnel        $t9, $zero, L_80063598
    if (ctx->r25 != 0) {
        // 0x800635A0: lw          $v0, 0x0($v1)
        ctx->r2 = MEM_W(ctx->r3, 0X0);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8006359Cu)
            goto L_80063598;
    }
    goto skip_0;
    // 0x800635A0: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    skip_0:
L_800635A4:
    // 0x800635A4: lw          $v1, 0x0($a3)
    ctx->r3 = MEM_W(ctx->r7, 0X0);
    // 0x800635A8: ori         $t0, $t0, 0x1C
    ctx->r8 = ctx->r8 | 0X1C;
    // 0x800635AC: lui         $t1, 0xA460
    ctx->r9 = S32(U32(0XA460) << 16);
    // 0x800635B0: lw          $a0, 0x0($t0)
    ctx->r4 = MEM_W(ctx->r8, 0X0);
    // 0x800635B4: ori         $t1, $t1, 0x20
    ctx->r9 = ctx->r9 | 0X20;
    // 0x800635B8: lui         $t2, 0xA460
    ctx->r10 = S32(U32(0XA460) << 16);
    // 0x800635BC: lw          $a1, 0x0($t1)
    ctx->r5 = MEM_W(ctx->r9, 0X0);
    // 0x800635C0: ori         $t2, $t2, 0x18
    ctx->r10 = ctx->r10 | 0X18;
    // 0x800635C4: lw          $a2, 0x0($t2)
    ctx->r6 = MEM_W(ctx->r10, 0X0);
    // 0x800635C8: addiu       $t3, $zero, 0xFF
    ctx->r11 = ADD32(0, 0XFF);
    // 0x800635CC: sw          $t3, 0x0($a3)
    MEM_W(0X0, ctx->r7) = ctx->r11;
    // 0x800635D0: sw          $zero, 0x0($t0)
    MEM_W(0X0, ctx->r8) = 0;
    // 0x800635D4: addiu       $t4, $zero, 0x3
    ctx->r12 = ADD32(0, 0X3);
    // 0x800635D8: sw          $t4, 0x0($t1)
    MEM_W(0X0, ctx->r9) = ctx->r12;
    // 0x800635DC: sw          $t3, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r11;
    // 0x800635E0: lw          $t5, 0xC($s0)
    ctx->r13 = MEM_W(ctx->r16, 0XC);
    // 0x800635E4: lui         $at, 0xA000
    ctx->r1 = S32(U32(0XA000) << 16);
    // 0x800635E8: or          $t6, $t5, $at
    ctx->r14 = ctx->r13 | ctx->r1;
    // 0x800635EC: lw          $v0, 0x0($t6)
    ctx->r2 = MEM_W(ctx->r14, 0X0);
    // 0x800635F0: srl         $t8, $v0, 16
    ctx->r24 = S32(U32(ctx->r2) >> 16);
    // 0x800635F4: srl         $t4, $v0, 20
    ctx->r12 = S32(U32(ctx->r2) >> 20);
    // 0x800635F8: andi        $t9, $t8, 0xF
    ctx->r25 = ctx->r24 & 0XF;
    // 0x800635FC: andi        $t5, $t4, 0xF
    ctx->r13 = ctx->r12 & 0XF;
    // 0x80063600: srl         $t7, $v0, 8
    ctx->r15 = S32(U32(ctx->r2) >> 8);
    // 0x80063604: sb          $t9, 0x6($s0)
    MEM_B(0X6, ctx->r16) = ctx->r25;
    // 0x80063608: sb          $t5, 0x7($s0)
    MEM_B(0X7, ctx->r16) = ctx->r13;
    // 0x8006360C: sb          $t7, 0x8($s0)
    MEM_B(0X8, ctx->r16) = ctx->r15;
    // 0x80063610: sb          $v0, 0x5($s0)
    MEM_B(0X5, ctx->r16) = ctx->r2;
    // 0x80063614: sw          $v1, 0x0($a3)
    MEM_W(0X0, ctx->r7) = ctx->r3;
    // 0x80063618: sw          $a0, 0x0($t0)
    MEM_W(0X0, ctx->r8) = ctx->r4;
    // 0x8006361C: sw          $a1, 0x0($t1)
    MEM_W(0X0, ctx->r9) = ctx->r5;
    // 0x80063620: jal         0x80062A90
    ctx->r31 = 0x80063628u;
    // 0x80063624: sw          $a2, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r6;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063628u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063628;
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
    // 0x80063624: sw          $a2, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r6;
    after_3:
L_80063628:
    // 0x80063628: lui         $v1, 0x8008
    ctx->r3 = S32(U32(0X8008) << 16);
    // 0x8006362C: addiu       $v1, $v1, -0x5784
    ctx->r3 = ADD32(ctx->r3, -0X5784);
    // 0x80063630: lw          $t8, 0x0($v1)
    ctx->r24 = MEM_W(ctx->r3, 0X0);
    // 0x80063634: sw          $s0, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r16;
    // 0x80063638: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x8006363C: jal         0x80062B00
    ctx->r31 = 0x80063644u;
    // 0x80063640: sw          $t8, 0x0($s0)
    MEM_W(0X0, ctx->r16) = ctx->r24;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063644u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063644;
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
    // 0x80063640: sw          $t8, 0x0($s0)
    MEM_W(0X0, ctx->r16) = ctx->r24;
    after_4:
L_80063644:
    // 0x80063644: jal         0x80056884
    ctx->r31 = 0x8006364Cu;
    // 0x80063648: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056884)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8006364Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8006364C;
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
    // 0x80063648: nop

    after_5:
L_8006364C:
    // 0x8006364C: or          $v0, $s0, $zero
    ctx->r2 = ctx->r16 | 0;
L_80063650:
    // 0x80063650: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80063654: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80063658: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x8006365C: jr          $ra
    {
    gpr jr_target_8006365C = ctx->r31;
    // 0x80063660: nop

    uint32_t jr_target_vram_8006365C = U32(jr_target_8006365C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8006365C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8006365C = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8006365C) {
    case 0x80063520u: goto L_80063520;
    case 0x80063540u: goto L_80063540;
    case 0x8006354Cu: goto L_8006354C;
    case 0x80063574u: goto L_80063574;
    case 0x80063598u: goto L_80063598;
    case 0x800635A4u: goto L_800635A4;
    case 0x80063628u: goto L_80063628;
    case 0x80063644u: goto L_80063644;
    case 0x8006364Cu: goto L_8006364C;
    case 0x80063650u: goto L_80063650;
    default: break;
    }
    if (jr_target_vram_8006365C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8006365C);
        return;
    }
    return;
    }
    // 0x80063660: nop

;}
RECOMP_FUNC void static_5_80063628(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_80063628;
L_80063510:
    // 0x80063510: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80063514: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80063518: jal         0x80056840
    ctx->r31 = 0x80063520u;
    // 0x8006351C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056840)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063520u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063520;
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
    // 0x8006351C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_80063520:
    // 0x80063520: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x80063524: lw          $t6, -0x51C0($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X51C0);
    // 0x80063528: lui         $s0, 0x8010
    ctx->r16 = S32(U32(0X8010) << 16);
    // 0x8006352C: addiu       $s0, $s0, 0x38D0
    ctx->r16 = ADD32(ctx->r16, 0X38D0);
    // 0x80063530: bne         $t6, $zero, L_8006354C
    if (ctx->r14 != 0) {
        // 0x80063534: lui         $at, 0x8008
        ctx->r1 = S32(U32(0X8008) << 16);
            goto L_8006354C;
    }
    // 0x80063534: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x80063538: jal         0x80056884
    ctx->r31 = 0x80063540u;
    // 0x8006353C: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056884)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063540u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063540;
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
    // 0x8006353C: nop

    after_1:
L_80063540:
    // 0x80063540: lui         $s0, 0x8010
    ctx->r16 = S32(U32(0X8010) << 16);
    // 0x80063544: b           L_80063650
    // 0x80063548: addiu       $v0, $s0, 0x38D0
        ctx->r2 = ADD32(ctx->r16, 0X38D0);
            goto L_80063650;
    // 0x80063548: addiu       $v0, $s0, 0x38D0
    ctx->r2 = ADD32(ctx->r16, 0X38D0);
L_8006354C:
    // 0x8006354C: sw          $zero, -0x51C0($at)
    MEM_W(-0X51C0, ctx->r1) = 0;
    // 0x80063550: lui         $t7, 0xB000
    ctx->r15 = S32(U32(0XB000) << 16);
    // 0x80063554: lui         $a0, 0x8010
    ctx->r4 = S32(U32(0X8010) << 16);
    // 0x80063558: sb          $zero, 0x4($s0)
    MEM_B(0X4, ctx->r16) = 0;
    // 0x8006355C: sw          $t7, 0xC($s0)
    MEM_W(0XC, ctx->r16) = ctx->r15;
    // 0x80063560: sb          $zero, 0x9($s0)
    MEM_B(0X9, ctx->r16) = 0;
    // 0x80063564: sw          $zero, 0x10($s0)
    MEM_W(0X10, ctx->r16) = 0;
    // 0x80063568: addiu       $a0, $a0, 0x38E4
    ctx->r4 = ADD32(ctx->r4, 0X38E4);
    // 0x8006356C: jal         0x80057FD0
    ctx->r31 = 0x80063574u;
    // 0x80063570: addiu       $a1, $zero, 0x60
    ctx->r5 = ADD32(0, 0X60);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    _bzero(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063574u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063574;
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
    // 0x80063570: addiu       $a1, $zero, 0x60
    ctx->r5 = ADD32(0, 0X60);
    after_2:
L_80063574:
    // 0x80063574: lui         $v1, 0xA460
    ctx->r3 = S32(U32(0XA460) << 16);
    // 0x80063578: ori         $v1, $v1, 0x10
    ctx->r3 = ctx->r3 | 0X10;
    // 0x8006357C: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x80063580: lui         $a3, 0xA460
    ctx->r7 = S32(U32(0XA460) << 16);
    // 0x80063584: ori         $a3, $a3, 0x14
    ctx->r7 = ctx->r7 | 0X14;
    // 0x80063588: andi        $t8, $v0, 0x3
    ctx->r24 = ctx->r2 & 0X3;
    // 0x8006358C: beq         $t8, $zero, L_800635A4
    if (ctx->r24 == 0) {
        // 0x80063590: lui         $t0, 0xA460
        ctx->r8 = S32(U32(0XA460) << 16);
            goto L_800635A4;
    }
    // 0x80063590: lui         $t0, 0xA460
    ctx->r8 = S32(U32(0XA460) << 16);
    // 0x80063594: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
L_80063598:
    // 0x80063598: andi        $t9, $v0, 0x3
    ctx->r25 = ctx->r2 & 0X3;
    // 0x8006359C: bnel        $t9, $zero, L_80063598
    if (ctx->r25 != 0) {
        // 0x800635A0: lw          $v0, 0x0($v1)
        ctx->r2 = MEM_W(ctx->r3, 0X0);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8006359Cu)
            goto L_80063598;
    }
    goto skip_0;
    // 0x800635A0: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    skip_0:
L_800635A4:
    // 0x800635A4: lw          $v1, 0x0($a3)
    ctx->r3 = MEM_W(ctx->r7, 0X0);
    // 0x800635A8: ori         $t0, $t0, 0x1C
    ctx->r8 = ctx->r8 | 0X1C;
    // 0x800635AC: lui         $t1, 0xA460
    ctx->r9 = S32(U32(0XA460) << 16);
    // 0x800635B0: lw          $a0, 0x0($t0)
    ctx->r4 = MEM_W(ctx->r8, 0X0);
    // 0x800635B4: ori         $t1, $t1, 0x20
    ctx->r9 = ctx->r9 | 0X20;
    // 0x800635B8: lui         $t2, 0xA460
    ctx->r10 = S32(U32(0XA460) << 16);
    // 0x800635BC: lw          $a1, 0x0($t1)
    ctx->r5 = MEM_W(ctx->r9, 0X0);
    // 0x800635C0: ori         $t2, $t2, 0x18
    ctx->r10 = ctx->r10 | 0X18;
    // 0x800635C4: lw          $a2, 0x0($t2)
    ctx->r6 = MEM_W(ctx->r10, 0X0);
    // 0x800635C8: addiu       $t3, $zero, 0xFF
    ctx->r11 = ADD32(0, 0XFF);
    // 0x800635CC: sw          $t3, 0x0($a3)
    MEM_W(0X0, ctx->r7) = ctx->r11;
    // 0x800635D0: sw          $zero, 0x0($t0)
    MEM_W(0X0, ctx->r8) = 0;
    // 0x800635D4: addiu       $t4, $zero, 0x3
    ctx->r12 = ADD32(0, 0X3);
    // 0x800635D8: sw          $t4, 0x0($t1)
    MEM_W(0X0, ctx->r9) = ctx->r12;
    // 0x800635DC: sw          $t3, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r11;
    // 0x800635E0: lw          $t5, 0xC($s0)
    ctx->r13 = MEM_W(ctx->r16, 0XC);
    // 0x800635E4: lui         $at, 0xA000
    ctx->r1 = S32(U32(0XA000) << 16);
    // 0x800635E8: or          $t6, $t5, $at
    ctx->r14 = ctx->r13 | ctx->r1;
    // 0x800635EC: lw          $v0, 0x0($t6)
    ctx->r2 = MEM_W(ctx->r14, 0X0);
    // 0x800635F0: srl         $t8, $v0, 16
    ctx->r24 = S32(U32(ctx->r2) >> 16);
    // 0x800635F4: srl         $t4, $v0, 20
    ctx->r12 = S32(U32(ctx->r2) >> 20);
    // 0x800635F8: andi        $t9, $t8, 0xF
    ctx->r25 = ctx->r24 & 0XF;
    // 0x800635FC: andi        $t5, $t4, 0xF
    ctx->r13 = ctx->r12 & 0XF;
    // 0x80063600: srl         $t7, $v0, 8
    ctx->r15 = S32(U32(ctx->r2) >> 8);
    // 0x80063604: sb          $t9, 0x6($s0)
    MEM_B(0X6, ctx->r16) = ctx->r25;
    // 0x80063608: sb          $t5, 0x7($s0)
    MEM_B(0X7, ctx->r16) = ctx->r13;
    // 0x8006360C: sb          $t7, 0x8($s0)
    MEM_B(0X8, ctx->r16) = ctx->r15;
    // 0x80063610: sb          $v0, 0x5($s0)
    MEM_B(0X5, ctx->r16) = ctx->r2;
    // 0x80063614: sw          $v1, 0x0($a3)
    MEM_W(0X0, ctx->r7) = ctx->r3;
    // 0x80063618: sw          $a0, 0x0($t0)
    MEM_W(0X0, ctx->r8) = ctx->r4;
    // 0x8006361C: sw          $a1, 0x0($t1)
    MEM_W(0X0, ctx->r9) = ctx->r5;
    // 0x80063620: jal         0x80062A90
    ctx->r31 = 0x80063628u;
    // 0x80063624: sw          $a2, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r6;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063628u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063628;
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
    // 0x80063624: sw          $a2, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r6;
    after_3:
L_80063628:
    // 0x80063628: lui         $v1, 0x8008
    ctx->r3 = S32(U32(0X8008) << 16);
    // 0x8006362C: addiu       $v1, $v1, -0x5784
    ctx->r3 = ADD32(ctx->r3, -0X5784);
    // 0x80063630: lw          $t8, 0x0($v1)
    ctx->r24 = MEM_W(ctx->r3, 0X0);
    // 0x80063634: sw          $s0, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r16;
    // 0x80063638: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x8006363C: jal         0x80062B00
    ctx->r31 = 0x80063644u;
    // 0x80063640: sw          $t8, 0x0($s0)
    MEM_W(0X0, ctx->r16) = ctx->r24;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063644u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063644;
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
    // 0x80063640: sw          $t8, 0x0($s0)
    MEM_W(0X0, ctx->r16) = ctx->r24;
    after_4:
L_80063644:
    // 0x80063644: jal         0x80056884
    ctx->r31 = 0x8006364Cu;
    // 0x80063648: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056884)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8006364Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8006364C;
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
    // 0x80063648: nop

    after_5:
L_8006364C:
    // 0x8006364C: or          $v0, $s0, $zero
    ctx->r2 = ctx->r16 | 0;
L_80063650:
    // 0x80063650: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80063654: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80063658: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x8006365C: jr          $ra
    {
    gpr jr_target_8006365C = ctx->r31;
    // 0x80063660: nop

    uint32_t jr_target_vram_8006365C = U32(jr_target_8006365C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8006365C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8006365C = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8006365C) {
    case 0x80063520u: goto L_80063520;
    case 0x80063540u: goto L_80063540;
    case 0x8006354Cu: goto L_8006354C;
    case 0x80063574u: goto L_80063574;
    case 0x80063598u: goto L_80063598;
    case 0x800635A4u: goto L_800635A4;
    case 0x80063628u: goto L_80063628;
    case 0x80063644u: goto L_80063644;
    case 0x8006364Cu: goto L_8006364C;
    case 0x80063650u: goto L_80063650;
    default: break;
    }
    if (jr_target_vram_8006365C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8006365C);
        return;
    }
    return;
    }
    // 0x80063660: nop

;}
RECOMP_FUNC void static_5_80063644(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_80063644;
L_80063510:
    // 0x80063510: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80063514: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80063518: jal         0x80056840
    ctx->r31 = 0x80063520u;
    // 0x8006351C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056840)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063520u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063520;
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
    // 0x8006351C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_80063520:
    // 0x80063520: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x80063524: lw          $t6, -0x51C0($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X51C0);
    // 0x80063528: lui         $s0, 0x8010
    ctx->r16 = S32(U32(0X8010) << 16);
    // 0x8006352C: addiu       $s0, $s0, 0x38D0
    ctx->r16 = ADD32(ctx->r16, 0X38D0);
    // 0x80063530: bne         $t6, $zero, L_8006354C
    if (ctx->r14 != 0) {
        // 0x80063534: lui         $at, 0x8008
        ctx->r1 = S32(U32(0X8008) << 16);
            goto L_8006354C;
    }
    // 0x80063534: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x80063538: jal         0x80056884
    ctx->r31 = 0x80063540u;
    // 0x8006353C: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056884)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063540u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063540;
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
    // 0x8006353C: nop

    after_1:
L_80063540:
    // 0x80063540: lui         $s0, 0x8010
    ctx->r16 = S32(U32(0X8010) << 16);
    // 0x80063544: b           L_80063650
    // 0x80063548: addiu       $v0, $s0, 0x38D0
        ctx->r2 = ADD32(ctx->r16, 0X38D0);
            goto L_80063650;
    // 0x80063548: addiu       $v0, $s0, 0x38D0
    ctx->r2 = ADD32(ctx->r16, 0X38D0);
L_8006354C:
    // 0x8006354C: sw          $zero, -0x51C0($at)
    MEM_W(-0X51C0, ctx->r1) = 0;
    // 0x80063550: lui         $t7, 0xB000
    ctx->r15 = S32(U32(0XB000) << 16);
    // 0x80063554: lui         $a0, 0x8010
    ctx->r4 = S32(U32(0X8010) << 16);
    // 0x80063558: sb          $zero, 0x4($s0)
    MEM_B(0X4, ctx->r16) = 0;
    // 0x8006355C: sw          $t7, 0xC($s0)
    MEM_W(0XC, ctx->r16) = ctx->r15;
    // 0x80063560: sb          $zero, 0x9($s0)
    MEM_B(0X9, ctx->r16) = 0;
    // 0x80063564: sw          $zero, 0x10($s0)
    MEM_W(0X10, ctx->r16) = 0;
    // 0x80063568: addiu       $a0, $a0, 0x38E4
    ctx->r4 = ADD32(ctx->r4, 0X38E4);
    // 0x8006356C: jal         0x80057FD0
    ctx->r31 = 0x80063574u;
    // 0x80063570: addiu       $a1, $zero, 0x60
    ctx->r5 = ADD32(0, 0X60);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    _bzero(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063574u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063574;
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
    // 0x80063570: addiu       $a1, $zero, 0x60
    ctx->r5 = ADD32(0, 0X60);
    after_2:
L_80063574:
    // 0x80063574: lui         $v1, 0xA460
    ctx->r3 = S32(U32(0XA460) << 16);
    // 0x80063578: ori         $v1, $v1, 0x10
    ctx->r3 = ctx->r3 | 0X10;
    // 0x8006357C: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x80063580: lui         $a3, 0xA460
    ctx->r7 = S32(U32(0XA460) << 16);
    // 0x80063584: ori         $a3, $a3, 0x14
    ctx->r7 = ctx->r7 | 0X14;
    // 0x80063588: andi        $t8, $v0, 0x3
    ctx->r24 = ctx->r2 & 0X3;
    // 0x8006358C: beq         $t8, $zero, L_800635A4
    if (ctx->r24 == 0) {
        // 0x80063590: lui         $t0, 0xA460
        ctx->r8 = S32(U32(0XA460) << 16);
            goto L_800635A4;
    }
    // 0x80063590: lui         $t0, 0xA460
    ctx->r8 = S32(U32(0XA460) << 16);
    // 0x80063594: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
L_80063598:
    // 0x80063598: andi        $t9, $v0, 0x3
    ctx->r25 = ctx->r2 & 0X3;
    // 0x8006359C: bnel        $t9, $zero, L_80063598
    if (ctx->r25 != 0) {
        // 0x800635A0: lw          $v0, 0x0($v1)
        ctx->r2 = MEM_W(ctx->r3, 0X0);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8006359Cu)
            goto L_80063598;
    }
    goto skip_0;
    // 0x800635A0: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    skip_0:
L_800635A4:
    // 0x800635A4: lw          $v1, 0x0($a3)
    ctx->r3 = MEM_W(ctx->r7, 0X0);
    // 0x800635A8: ori         $t0, $t0, 0x1C
    ctx->r8 = ctx->r8 | 0X1C;
    // 0x800635AC: lui         $t1, 0xA460
    ctx->r9 = S32(U32(0XA460) << 16);
    // 0x800635B0: lw          $a0, 0x0($t0)
    ctx->r4 = MEM_W(ctx->r8, 0X0);
    // 0x800635B4: ori         $t1, $t1, 0x20
    ctx->r9 = ctx->r9 | 0X20;
    // 0x800635B8: lui         $t2, 0xA460
    ctx->r10 = S32(U32(0XA460) << 16);
    // 0x800635BC: lw          $a1, 0x0($t1)
    ctx->r5 = MEM_W(ctx->r9, 0X0);
    // 0x800635C0: ori         $t2, $t2, 0x18
    ctx->r10 = ctx->r10 | 0X18;
    // 0x800635C4: lw          $a2, 0x0($t2)
    ctx->r6 = MEM_W(ctx->r10, 0X0);
    // 0x800635C8: addiu       $t3, $zero, 0xFF
    ctx->r11 = ADD32(0, 0XFF);
    // 0x800635CC: sw          $t3, 0x0($a3)
    MEM_W(0X0, ctx->r7) = ctx->r11;
    // 0x800635D0: sw          $zero, 0x0($t0)
    MEM_W(0X0, ctx->r8) = 0;
    // 0x800635D4: addiu       $t4, $zero, 0x3
    ctx->r12 = ADD32(0, 0X3);
    // 0x800635D8: sw          $t4, 0x0($t1)
    MEM_W(0X0, ctx->r9) = ctx->r12;
    // 0x800635DC: sw          $t3, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r11;
    // 0x800635E0: lw          $t5, 0xC($s0)
    ctx->r13 = MEM_W(ctx->r16, 0XC);
    // 0x800635E4: lui         $at, 0xA000
    ctx->r1 = S32(U32(0XA000) << 16);
    // 0x800635E8: or          $t6, $t5, $at
    ctx->r14 = ctx->r13 | ctx->r1;
    // 0x800635EC: lw          $v0, 0x0($t6)
    ctx->r2 = MEM_W(ctx->r14, 0X0);
    // 0x800635F0: srl         $t8, $v0, 16
    ctx->r24 = S32(U32(ctx->r2) >> 16);
    // 0x800635F4: srl         $t4, $v0, 20
    ctx->r12 = S32(U32(ctx->r2) >> 20);
    // 0x800635F8: andi        $t9, $t8, 0xF
    ctx->r25 = ctx->r24 & 0XF;
    // 0x800635FC: andi        $t5, $t4, 0xF
    ctx->r13 = ctx->r12 & 0XF;
    // 0x80063600: srl         $t7, $v0, 8
    ctx->r15 = S32(U32(ctx->r2) >> 8);
    // 0x80063604: sb          $t9, 0x6($s0)
    MEM_B(0X6, ctx->r16) = ctx->r25;
    // 0x80063608: sb          $t5, 0x7($s0)
    MEM_B(0X7, ctx->r16) = ctx->r13;
    // 0x8006360C: sb          $t7, 0x8($s0)
    MEM_B(0X8, ctx->r16) = ctx->r15;
    // 0x80063610: sb          $v0, 0x5($s0)
    MEM_B(0X5, ctx->r16) = ctx->r2;
    // 0x80063614: sw          $v1, 0x0($a3)
    MEM_W(0X0, ctx->r7) = ctx->r3;
    // 0x80063618: sw          $a0, 0x0($t0)
    MEM_W(0X0, ctx->r8) = ctx->r4;
    // 0x8006361C: sw          $a1, 0x0($t1)
    MEM_W(0X0, ctx->r9) = ctx->r5;
    // 0x80063620: jal         0x80062A90
    ctx->r31 = 0x80063628u;
    // 0x80063624: sw          $a2, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r6;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063628u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063628;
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
    // 0x80063624: sw          $a2, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r6;
    after_3:
L_80063628:
    // 0x80063628: lui         $v1, 0x8008
    ctx->r3 = S32(U32(0X8008) << 16);
    // 0x8006362C: addiu       $v1, $v1, -0x5784
    ctx->r3 = ADD32(ctx->r3, -0X5784);
    // 0x80063630: lw          $t8, 0x0($v1)
    ctx->r24 = MEM_W(ctx->r3, 0X0);
    // 0x80063634: sw          $s0, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r16;
    // 0x80063638: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x8006363C: jal         0x80062B00
    ctx->r31 = 0x80063644u;
    // 0x80063640: sw          $t8, 0x0($s0)
    MEM_W(0X0, ctx->r16) = ctx->r24;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063644u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063644;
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
    // 0x80063640: sw          $t8, 0x0($s0)
    MEM_W(0X0, ctx->r16) = ctx->r24;
    after_4:
L_80063644:
    // 0x80063644: jal         0x80056884
    ctx->r31 = 0x8006364Cu;
    // 0x80063648: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056884)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8006364Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8006364C;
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
    // 0x80063648: nop

    after_5:
L_8006364C:
    // 0x8006364C: or          $v0, $s0, $zero
    ctx->r2 = ctx->r16 | 0;
L_80063650:
    // 0x80063650: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80063654: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80063658: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x8006365C: jr          $ra
    {
    gpr jr_target_8006365C = ctx->r31;
    // 0x80063660: nop

    uint32_t jr_target_vram_8006365C = U32(jr_target_8006365C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8006365C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8006365C = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8006365C) {
    case 0x80063520u: goto L_80063520;
    case 0x80063540u: goto L_80063540;
    case 0x8006354Cu: goto L_8006354C;
    case 0x80063574u: goto L_80063574;
    case 0x80063598u: goto L_80063598;
    case 0x800635A4u: goto L_800635A4;
    case 0x80063628u: goto L_80063628;
    case 0x80063644u: goto L_80063644;
    case 0x8006364Cu: goto L_8006364C;
    case 0x80063650u: goto L_80063650;
    default: break;
    }
    if (jr_target_vram_8006365C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8006365C);
        return;
    }
    return;
    }
    // 0x80063660: nop

;}
RECOMP_FUNC void static_5_8006364C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_8006364C;
L_80063510:
    // 0x80063510: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80063514: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80063518: jal         0x80056840
    ctx->r31 = 0x80063520u;
    // 0x8006351C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056840)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063520u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063520;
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
    // 0x8006351C: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    after_0:
L_80063520:
    // 0x80063520: lui         $t6, 0x8008
    ctx->r14 = S32(U32(0X8008) << 16);
    // 0x80063524: lw          $t6, -0x51C0($t6)
    ctx->r14 = MEM_W(ctx->r14, -0X51C0);
    // 0x80063528: lui         $s0, 0x8010
    ctx->r16 = S32(U32(0X8010) << 16);
    // 0x8006352C: addiu       $s0, $s0, 0x38D0
    ctx->r16 = ADD32(ctx->r16, 0X38D0);
    // 0x80063530: bne         $t6, $zero, L_8006354C
    if (ctx->r14 != 0) {
        // 0x80063534: lui         $at, 0x8008
        ctx->r1 = S32(U32(0X8008) << 16);
            goto L_8006354C;
    }
    // 0x80063534: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x80063538: jal         0x80056884
    ctx->r31 = 0x80063540u;
    // 0x8006353C: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056884)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063540u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063540;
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
    // 0x8006353C: nop

    after_1:
L_80063540:
    // 0x80063540: lui         $s0, 0x8010
    ctx->r16 = S32(U32(0X8010) << 16);
    // 0x80063544: b           L_80063650
    // 0x80063548: addiu       $v0, $s0, 0x38D0
        ctx->r2 = ADD32(ctx->r16, 0X38D0);
            goto L_80063650;
    // 0x80063548: addiu       $v0, $s0, 0x38D0
    ctx->r2 = ADD32(ctx->r16, 0X38D0);
L_8006354C:
    // 0x8006354C: sw          $zero, -0x51C0($at)
    MEM_W(-0X51C0, ctx->r1) = 0;
    // 0x80063550: lui         $t7, 0xB000
    ctx->r15 = S32(U32(0XB000) << 16);
    // 0x80063554: lui         $a0, 0x8010
    ctx->r4 = S32(U32(0X8010) << 16);
    // 0x80063558: sb          $zero, 0x4($s0)
    MEM_B(0X4, ctx->r16) = 0;
    // 0x8006355C: sw          $t7, 0xC($s0)
    MEM_W(0XC, ctx->r16) = ctx->r15;
    // 0x80063560: sb          $zero, 0x9($s0)
    MEM_B(0X9, ctx->r16) = 0;
    // 0x80063564: sw          $zero, 0x10($s0)
    MEM_W(0X10, ctx->r16) = 0;
    // 0x80063568: addiu       $a0, $a0, 0x38E4
    ctx->r4 = ADD32(ctx->r4, 0X38E4);
    // 0x8006356C: jal         0x80057FD0
    ctx->r31 = 0x80063574u;
    // 0x80063570: addiu       $a1, $zero, 0x60
    ctx->r5 = ADD32(0, 0X60);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    _bzero(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063574u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063574;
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
    // 0x80063570: addiu       $a1, $zero, 0x60
    ctx->r5 = ADD32(0, 0X60);
    after_2:
L_80063574:
    // 0x80063574: lui         $v1, 0xA460
    ctx->r3 = S32(U32(0XA460) << 16);
    // 0x80063578: ori         $v1, $v1, 0x10
    ctx->r3 = ctx->r3 | 0X10;
    // 0x8006357C: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x80063580: lui         $a3, 0xA460
    ctx->r7 = S32(U32(0XA460) << 16);
    // 0x80063584: ori         $a3, $a3, 0x14
    ctx->r7 = ctx->r7 | 0X14;
    // 0x80063588: andi        $t8, $v0, 0x3
    ctx->r24 = ctx->r2 & 0X3;
    // 0x8006358C: beq         $t8, $zero, L_800635A4
    if (ctx->r24 == 0) {
        // 0x80063590: lui         $t0, 0xA460
        ctx->r8 = S32(U32(0XA460) << 16);
            goto L_800635A4;
    }
    // 0x80063590: lui         $t0, 0xA460
    ctx->r8 = S32(U32(0XA460) << 16);
    // 0x80063594: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
L_80063598:
    // 0x80063598: andi        $t9, $v0, 0x3
    ctx->r25 = ctx->r2 & 0X3;
    // 0x8006359C: bnel        $t9, $zero, L_80063598
    if (ctx->r25 != 0) {
        // 0x800635A0: lw          $v0, 0x0($v1)
        ctx->r2 = MEM_W(ctx->r3, 0X0);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8006359Cu)
            goto L_80063598;
    }
    goto skip_0;
    // 0x800635A0: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    skip_0:
L_800635A4:
    // 0x800635A4: lw          $v1, 0x0($a3)
    ctx->r3 = MEM_W(ctx->r7, 0X0);
    // 0x800635A8: ori         $t0, $t0, 0x1C
    ctx->r8 = ctx->r8 | 0X1C;
    // 0x800635AC: lui         $t1, 0xA460
    ctx->r9 = S32(U32(0XA460) << 16);
    // 0x800635B0: lw          $a0, 0x0($t0)
    ctx->r4 = MEM_W(ctx->r8, 0X0);
    // 0x800635B4: ori         $t1, $t1, 0x20
    ctx->r9 = ctx->r9 | 0X20;
    // 0x800635B8: lui         $t2, 0xA460
    ctx->r10 = S32(U32(0XA460) << 16);
    // 0x800635BC: lw          $a1, 0x0($t1)
    ctx->r5 = MEM_W(ctx->r9, 0X0);
    // 0x800635C0: ori         $t2, $t2, 0x18
    ctx->r10 = ctx->r10 | 0X18;
    // 0x800635C4: lw          $a2, 0x0($t2)
    ctx->r6 = MEM_W(ctx->r10, 0X0);
    // 0x800635C8: addiu       $t3, $zero, 0xFF
    ctx->r11 = ADD32(0, 0XFF);
    // 0x800635CC: sw          $t3, 0x0($a3)
    MEM_W(0X0, ctx->r7) = ctx->r11;
    // 0x800635D0: sw          $zero, 0x0($t0)
    MEM_W(0X0, ctx->r8) = 0;
    // 0x800635D4: addiu       $t4, $zero, 0x3
    ctx->r12 = ADD32(0, 0X3);
    // 0x800635D8: sw          $t4, 0x0($t1)
    MEM_W(0X0, ctx->r9) = ctx->r12;
    // 0x800635DC: sw          $t3, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r11;
    // 0x800635E0: lw          $t5, 0xC($s0)
    ctx->r13 = MEM_W(ctx->r16, 0XC);
    // 0x800635E4: lui         $at, 0xA000
    ctx->r1 = S32(U32(0XA000) << 16);
    // 0x800635E8: or          $t6, $t5, $at
    ctx->r14 = ctx->r13 | ctx->r1;
    // 0x800635EC: lw          $v0, 0x0($t6)
    ctx->r2 = MEM_W(ctx->r14, 0X0);
    // 0x800635F0: srl         $t8, $v0, 16
    ctx->r24 = S32(U32(ctx->r2) >> 16);
    // 0x800635F4: srl         $t4, $v0, 20
    ctx->r12 = S32(U32(ctx->r2) >> 20);
    // 0x800635F8: andi        $t9, $t8, 0xF
    ctx->r25 = ctx->r24 & 0XF;
    // 0x800635FC: andi        $t5, $t4, 0xF
    ctx->r13 = ctx->r12 & 0XF;
    // 0x80063600: srl         $t7, $v0, 8
    ctx->r15 = S32(U32(ctx->r2) >> 8);
    // 0x80063604: sb          $t9, 0x6($s0)
    MEM_B(0X6, ctx->r16) = ctx->r25;
    // 0x80063608: sb          $t5, 0x7($s0)
    MEM_B(0X7, ctx->r16) = ctx->r13;
    // 0x8006360C: sb          $t7, 0x8($s0)
    MEM_B(0X8, ctx->r16) = ctx->r15;
    // 0x80063610: sb          $v0, 0x5($s0)
    MEM_B(0X5, ctx->r16) = ctx->r2;
    // 0x80063614: sw          $v1, 0x0($a3)
    MEM_W(0X0, ctx->r7) = ctx->r3;
    // 0x80063618: sw          $a0, 0x0($t0)
    MEM_W(0X0, ctx->r8) = ctx->r4;
    // 0x8006361C: sw          $a1, 0x0($t1)
    MEM_W(0X0, ctx->r9) = ctx->r5;
    // 0x80063620: jal         0x80062A90
    ctx->r31 = 0x80063628u;
    // 0x80063624: sw          $a2, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r6;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062A90)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063628u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063628;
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
    // 0x80063624: sw          $a2, 0x0($t2)
    MEM_W(0X0, ctx->r10) = ctx->r6;
    after_3:
L_80063628:
    // 0x80063628: lui         $v1, 0x8008
    ctx->r3 = S32(U32(0X8008) << 16);
    // 0x8006362C: addiu       $v1, $v1, -0x5784
    ctx->r3 = ADD32(ctx->r3, -0X5784);
    // 0x80063630: lw          $t8, 0x0($v1)
    ctx->r24 = MEM_W(ctx->r3, 0X0);
    // 0x80063634: sw          $s0, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r16;
    // 0x80063638: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x8006363C: jal         0x80062B00
    ctx->r31 = 0x80063644u;
    // 0x80063640: sw          $t8, 0x0($s0)
    MEM_W(0X0, ctx->r16) = ctx->r24;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80062B00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80063644u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80063644;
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
    // 0x80063640: sw          $t8, 0x0($s0)
    MEM_W(0X0, ctx->r16) = ctx->r24;
    after_4:
L_80063644:
    // 0x80063644: jal         0x80056884
    ctx->r31 = 0x8006364Cu;
    // 0x80063648: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056884)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8006364Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8006364C;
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
    // 0x80063648: nop

    after_5:
L_8006364C:
    // 0x8006364C: or          $v0, $s0, $zero
    ctx->r2 = ctx->r16 | 0;
L_80063650:
    // 0x80063650: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80063654: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x80063658: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x8006365C: jr          $ra
    {
    gpr jr_target_8006365C = ctx->r31;
    // 0x80063660: nop

    uint32_t jr_target_vram_8006365C = U32(jr_target_8006365C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8006365C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8006365C = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8006365C) {
    case 0x80063520u: goto L_80063520;
    case 0x80063540u: goto L_80063540;
    case 0x8006354Cu: goto L_8006354C;
    case 0x80063574u: goto L_80063574;
    case 0x80063598u: goto L_80063598;
    case 0x800635A4u: goto L_800635A4;
    case 0x80063628u: goto L_80063628;
    case 0x80063644u: goto L_80063644;
    case 0x8006364Cu: goto L_8006364C;
    case 0x80063650u: goto L_80063650;
    default: break;
    }
    if (jr_target_vram_8006365C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8006365C);
        return;
    }
    return;
    }
    // 0x80063660: nop

;}
RECOMP_FUNC void static_5_800636C4(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    goto L_800636C4;
L_80063670:
    // 0x80063670: addiu       $sp, $sp, -0x58
    ctx->r29 = ADD32(ctx->r29, -0X58);
    // 0x80063674: sw          $s0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r16;
    // 0x80063678: andi        $s0, $a1, 0xFF
    ctx->r16 = ctx->r5 & 0XFF;
    // 0x8006367C: sw          $ra, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r31;
    // 0x80063680: sw          $a0, 0x58($sp)
    MEM_W(0X58, ctx->r29) = ctx->r4;
    // 0x80063684: sw          $a1, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = ctx->r5;
    // 0x80063688: addiu       $v0, $sp, 0x38
    ctx->r2 = ADD32(ctx->r29, 0X38);
    // 0x8006368C: addiu       $v1, $sp, 0x58
    ctx->r3 = ADD32(ctx->r29, 0X58);
L_80063690:
    // 0x80063690: addiu       $v0, $v0, 0x4
    ctx->r2 = ADD32(ctx->r2, 0X4);
    // 0x80063694: sb          $s0, -0x3($v0)
    MEM_B(-0X3, ctx->r2) = ctx->r16;
    // 0x80063698: sb          $s0, -0x2($v0)
    MEM_B(-0X2, ctx->r2) = ctx->r16;
    // 0x8006369C: sb          $s0, -0x1($v0)
    MEM_B(-0X1, ctx->r2) = ctx->r16;
    // 0x800636A0: bne         $v0, $v1, L_80063690
    if (ctx->r2 != ctx->r3) {
        // 0x800636A4: sb          $s0, -0x4($v0)
        MEM_B(-0X4, ctx->r2) = ctx->r16;
        RECOMP_LOOP_CHECKPOINT_VRAM(0x800636A0u)
            goto L_80063690;
    }
    // 0x800636A4: sb          $s0, -0x4($v0)
    MEM_B(-0X4, ctx->r2) = ctx->r16;
    // 0x800636A8: lw          $t6, 0x58($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X58);
    // 0x800636AC: addiu       $a2, $zero, 0x400
    ctx->r6 = ADD32(0, 0X400);
    // 0x800636B0: addiu       $a3, $sp, 0x38
    ctx->r7 = ADD32(ctx->r29, 0X38);
    // 0x800636B4: lw          $a0, 0x4($t6)
    ctx->r4 = MEM_W(ctx->r14, 0X4);
    // 0x800636B8: lw          $a1, 0x8($t6)
    ctx->r5 = MEM_W(ctx->r14, 0X8);
    // 0x800636BC: jal         0x80063810
    ctx->r31 = 0x800636C4u;
    // 0x800636C0: sw          $zero, 0x10($sp)
    MEM_W(0X10, ctx->r29) = 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80063810)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x800636C4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_800636C4;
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
    // 0x800636C0: sw          $zero, 0x10($sp)
    MEM_W(0X10, ctx->r29) = 0;
    after_0:
L_800636C4:
    // 0x800636C4: bne         $v0, $zero, L_800636D4
    if (ctx->r2 != 0) {
        // 0x800636C8: or          $v1, $v0, $zero
        ctx->r3 = ctx->r2 | 0;
            goto L_800636D4;
    }
    // 0x800636C8: or          $v1, $v0, $zero
    ctx->r3 = ctx->r2 | 0;
    // 0x800636CC: lw          $t7, 0x58($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X58);
    // 0x800636D0: sb          $s0, 0x65($t7)
    MEM_B(0X65, ctx->r15) = ctx->r16;
L_800636D4:
    // 0x800636D4: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
    // 0x800636D8: lw          $s0, 0x20($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X20);
    // 0x800636DC: addiu       $sp, $sp, 0x58
    ctx->r29 = ADD32(ctx->r29, 0X58);
    // 0x800636E0: jr          $ra
    {
    gpr jr_target_800636E0 = ctx->r31;
    // 0x800636E4: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_800636E0 = U32(jr_target_800636E0);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_800636E0 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_800636E0 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_800636E0) {
    case 0x80063690u: goto L_80063690;
    case 0x800636C4u: goto L_800636C4;
    case 0x800636D4u: goto L_800636D4;
    default: break;
    }
    if (jr_target_vram_800636E0 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_800636E0);
        return;
    }
    return;
    }
    // 0x800636E4: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
