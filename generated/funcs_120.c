#include "recomp.h"
#include "funcs.h"

RECOMP_FUNC void func_8820B0A0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8820B0C0u: goto L_8820B0C0;
        case 0x8820B0D0u: goto L_8820B0D0;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8820B0A0:
    // 0x8820B0A0: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x8820B0A4: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8820B0A8: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    // 0x8820B0AC: sw          $a1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r5;
    // 0x8820B0B0: sh          $a1, 0x2A($a0)
    MEM_H(0X2A, ctx->r4) = ctx->r5;
    // 0x8820B0B4: lui         $a0, 0x8851
    ctx->r4 = S32(U32(RELOC_HI16(111, 0XBF60)) << 16);
    // 0x8820B0B8: jal         0x800020E0
    ctx->r31 = 0x8820B0C0u;
    // 0x8820B0BC: addiu       $a0, $a0, -0x40A0
    ctx->r4 = ADD32(ctx->r4, (int16_t)RELOC_LO16(111, 0XBF60));
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    Memmap_GetFragmentVaddr(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8820B0C0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8820B0C0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8820B0C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8820B0C0;
            case 0x8820B0D0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8820B0D0;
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
    // 0x8820B0BC: addiu       $a0, $a0, -0x40A0
    ctx->r4 = ADD32(ctx->r4, (int16_t)RELOC_LO16(111, 0XBF60));
    after_0:
L_8820B0C0:
    // 0x8820B0C0: lw          $t8, 0x18($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X18);
    // 0x8820B0C4: lw          $a1, 0x1C($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X1C);
    // 0x8820B0C8: jalr        $v0
    ctx->r31 = 0x8820B0D0u;
    // 0x8820B0CC: lw          $a0, 0x74($t8)
    ctx->r4 = MEM_W(ctx->r24, 0X74);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(ctx->r2)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8820B0D0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8820B0D0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8820B0C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8820B0C0;
            case 0x8820B0D0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8820B0D0;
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
    // 0x8820B0CC: lw          $a0, 0x74($t8)
    ctx->r4 = MEM_W(ctx->r24, 0X74);
    after_1:
L_8820B0D0:
    // 0x8820B0D0: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8820B0D4: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x8820B0D8: jr          $ra
    {
    gpr jr_target_8820B0D8 = ctx->r31;
    // 0x8820B0DC: nop

    uint32_t jr_target_vram_8820B0D8 = U32(jr_target_8820B0D8);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[99];
    uint32_t jr_section_offset = jr_target_vram_8820B0D8 - jr_section_base;
    if (jr_section_base != 0x88200000u && jr_section_offset < 0x00024F90u) {
    jr_target_vram_8820B0D8 = 0x88200000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8820B0D8) {
    case 0x8820B0C0u: goto L_8820B0C0;
    case 0x8820B0D0u: goto L_8820B0D0;
    default: break;
    }
    if (jr_target_vram_8820B0D8 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8820B0D8);
        return;
    }
    return;
    }
    // 0x8820B0DC: nop

;}
RECOMP_FUNC void func_883094CC(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x883094E8u: goto L_883094E8;
        case 0x883095D0u: goto L_883095D0;
        case 0x883095DCu: goto L_883095DC;
        case 0x883095E8u: goto L_883095E8;
        case 0x883095F4u: goto L_883095F4;
        case 0x88309600u: goto L_88309600;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_883094CC:
    // 0x883094CC: addiu       $sp, $sp, -0x40
    ctx->r29 = ADD32(ctx->r29, -0X40);
    // 0x883094D0: sw          $s0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r16;
    // 0x883094D4: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x883094D8: sw          $ra, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r31;
    // 0x883094DC: sw          $a1, 0x44($sp)
    MEM_W(0X44, ctx->r29) = ctx->r5;
    // 0x883094E0: jal         0x8002ECDC
    ctx->r31 = 0x883094E8u;
    // 0x883094E4: or          $a0, $a1, $zero
    ctx->r4 = ctx->r5 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8002ECDC(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x883094E8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_883094E8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x883094E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883094E8;
            case 0x883095D0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095D0;
            case 0x883095DCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095DC;
            case 0x883095E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095E8;
            case 0x883095F4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095F4;
            case 0x88309600u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_88309600;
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
    // 0x883094E4: or          $a0, $a1, $zero
    ctx->r4 = ctx->r5 | 0;
    after_0:
L_883094E8:
    // 0x883094E8: lw          $t6, 0x30($s0)
    ctx->r14 = MEM_W(ctx->r16, 0X30);
    // 0x883094EC: addiu       $v1, $v0, -0x1
    ctx->r3 = ADD32(ctx->r2, -0X1);
    // 0x883094F0: lw          $t1, 0x44($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X44);
    // 0x883094F4: lw          $a0, 0x38($t6)
    ctx->r4 = MEM_W(ctx->r14, 0X38);
    // 0x883094F8: or          $t0, $v0, $zero
    ctx->r8 = ctx->r2 | 0;
    // 0x883094FC: andi        $a3, $v0, 0x3
    ctx->r7 = ctx->r2 & 0X3;
    // 0x88309500: slt         $at, $v1, $a0
    ctx->r1 = SIGNED(ctx->r3) < SIGNED(ctx->r4) ? 1 : 0;
    // 0x88309504: bnel        $at, $zero, L_88309518
    if (ctx->r1 != 0) {
        // 0x88309508: sw          $v1, 0x34($sp)
        MEM_W(0X34, ctx->r29) = ctx->r3;
            goto L_88309518;
    }
    goto skip_0;
    // 0x88309508: sw          $v1, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r3;
    skip_0:
    // 0x8830950C: b           L_88309518
    // 0x88309510: sw          $a0, 0x34($sp)
        MEM_W(0X34, ctx->r29) = ctx->r4;
            goto L_88309518;
    // 0x88309510: sw          $a0, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r4;
    // 0x88309514: sw          $v1, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r3;
L_88309518:
    // 0x88309518: blez        $v0, L_883095B4
    if (SIGNED(ctx->r2) <= 0) {
        // 0x8830951C: or          $a1, $zero, $zero
        ctx->r5 = 0 | 0;
            goto L_883095B4;
    }
    // 0x8830951C: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
    // 0x88309520: beq         $a3, $zero, L_88309558
    if (ctx->r7 == 0) {
        // 0x88309524: or          $a2, $a3, $zero
        ctx->r6 = ctx->r7 | 0;
            goto L_88309558;
    }
    // 0x88309524: or          $a2, $a3, $zero
    ctx->r6 = ctx->r7 | 0;
    // 0x88309528: sll         $t7, $zero, 3
    ctx->r15 = S32(0 << 3);
    // 0x8830952C: addu        $a0, $s0, $t7
    ctx->r4 = ADD32(ctx->r16, ctx->r15);
    // 0x88309530: addu        $v1, $t1, $zero
    ctx->r3 = ADD32(ctx->r9, 0);
L_88309534:
    // 0x88309534: lbu         $t8, 0x9($v1)
    ctx->r24 = MEM_BU(ctx->r3, 0X9);
    // 0x88309538: addiu       $a1, $a1, 0x1
    ctx->r5 = ADD32(ctx->r5, 0X1);
    // 0x8830953C: addiu       $a0, $a0, 0x8
    ctx->r4 = ADD32(ctx->r4, 0X8);
    // 0x88309540: sw          $t8, 0x3C($a0)
    MEM_W(0X3C, ctx->r4) = ctx->r24;
    // 0x88309544: lbu         $t9, 0x20($v1)
    ctx->r25 = MEM_BU(ctx->r3, 0X20);
    // 0x88309548: addiu       $v1, $v1, 0x1
    ctx->r3 = ADD32(ctx->r3, 0X1);
    // 0x8830954C: bne         $a2, $a1, L_88309534
    if (ctx->r6 != ctx->r5) {
        // 0x88309550: sw          $t9, 0x40($a0)
        MEM_W(0X40, ctx->r4) = ctx->r25;
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8830954Cu)
            goto L_88309534;
    }
    // 0x88309550: sw          $t9, 0x40($a0)
    MEM_W(0X40, ctx->r4) = ctx->r25;
    // 0x88309554: beq         $a1, $v0, L_883095B4
    if (ctx->r5 == ctx->r2) {
        // 0x88309558: sll         $t2, $a1, 3
        ctx->r10 = S32(ctx->r5 << 3);
            goto L_883095B4;
    }
L_88309558:
    // 0x88309558: sll         $t2, $a1, 3
    ctx->r10 = S32(ctx->r5 << 3);
    // 0x8830955C: addu        $a0, $s0, $t2
    ctx->r4 = ADD32(ctx->r16, ctx->r10);
    // 0x88309560: addu        $v1, $t1, $a1
    ctx->r3 = ADD32(ctx->r9, ctx->r5);
    // 0x88309564: addu        $v0, $t0, $t1
    ctx->r2 = ADD32(ctx->r8, ctx->r9);
L_88309568:
    // 0x88309568: lbu         $t3, 0x9($v1)
    ctx->r11 = MEM_BU(ctx->r3, 0X9);
    // 0x8830956C: addiu       $v1, $v1, 0x4
    ctx->r3 = ADD32(ctx->r3, 0X4);
    // 0x88309570: addiu       $a0, $a0, 0x20
    ctx->r4 = ADD32(ctx->r4, 0X20);
    // 0x88309574: sw          $t3, 0x24($a0)
    MEM_W(0X24, ctx->r4) = ctx->r11;
    // 0x88309578: lbu         $t4, 0x1C($v1)
    ctx->r12 = MEM_BU(ctx->r3, 0X1C);
    // 0x8830957C: sw          $t4, 0x28($a0)
    MEM_W(0X28, ctx->r4) = ctx->r12;
    // 0x88309580: lbu         $t5, 0x6($v1)
    ctx->r13 = MEM_BU(ctx->r3, 0X6);
    // 0x88309584: sw          $t5, 0x2C($a0)
    MEM_W(0X2C, ctx->r4) = ctx->r13;
    // 0x88309588: lbu         $t6, 0x1D($v1)
    ctx->r14 = MEM_BU(ctx->r3, 0X1D);
    // 0x8830958C: sw          $t6, 0x30($a0)
    MEM_W(0X30, ctx->r4) = ctx->r14;
    // 0x88309590: lbu         $t7, 0x7($v1)
    ctx->r15 = MEM_BU(ctx->r3, 0X7);
    // 0x88309594: sw          $t7, 0x34($a0)
    MEM_W(0X34, ctx->r4) = ctx->r15;
    // 0x88309598: lbu         $t8, 0x1E($v1)
    ctx->r24 = MEM_BU(ctx->r3, 0X1E);
    // 0x8830959C: sw          $t8, 0x38($a0)
    MEM_W(0X38, ctx->r4) = ctx->r24;
    // 0x883095A0: lbu         $t9, 0x8($v1)
    ctx->r25 = MEM_BU(ctx->r3, 0X8);
    // 0x883095A4: sw          $t9, 0x3C($a0)
    MEM_W(0X3C, ctx->r4) = ctx->r25;
    // 0x883095A8: lbu         $t2, 0x1F($v1)
    ctx->r10 = MEM_BU(ctx->r3, 0X1F);
    // 0x883095AC: bne         $v1, $v0, L_88309568
    if (ctx->r3 != ctx->r2) {
        // 0x883095B0: sw          $t2, 0x40($a0)
        MEM_W(0X40, ctx->r4) = ctx->r10;
        RECOMP_LOOP_CHECKPOINT_VRAM(0x883095ACu)
            goto L_88309568;
    }
    // 0x883095B0: sw          $t2, 0x40($a0)
    MEM_W(0X40, ctx->r4) = ctx->r10;
L_883095B4:
    // 0x883095B4: addiu       $a0, $s0, 0x34
    ctx->r4 = ADD32(ctx->r16, 0X34);
    // 0x883095B8: sw          $a0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r4;
    // 0x883095BC: addiu       $a1, $s0, 0x44
    ctx->r5 = ADD32(ctx->r16, 0X44);
    // 0x883095C0: addiu       $a2, $zero, 0x8
    ctx->r6 = ADD32(0, 0X8);
    // 0x883095C4: addiu       $a3, $zero, 0x4
    ctx->r7 = ADD32(0, 0X4);
    // 0x883095C8: jal         0x8002C740
    ctx->r31 = 0x883095D0u;
    // 0x883095CC: sw          $t0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r8;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8002C740(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x883095D0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_883095D0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x883094E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883094E8;
            case 0x883095D0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095D0;
            case 0x883095DCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095DC;
            case 0x883095E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095E8;
            case 0x883095F4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095F4;
            case 0x88309600u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_88309600;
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
    // 0x883095CC: sw          $t0, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r8;
    after_1:
L_883095D0:
    // 0x883095D0: lui         $a0, 0x8850
    ctx->r4 = S32(U32(RELOC_HI16(111, 0X63B8)) << 16);
    // 0x883095D4: jal         0x800020E0
    ctx->r31 = 0x883095DCu;
    // 0x883095D8: addiu       $a0, $a0, 0x63B8
    ctx->r4 = ADD32(ctx->r4, (int16_t)RELOC_LO16(111, 0X63B8));
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    Memmap_GetFragmentVaddr(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x883095DCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_883095DC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x883094E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883094E8;
            case 0x883095D0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095D0;
            case 0x883095DCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095DC;
            case 0x883095E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095E8;
            case 0x883095F4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095F4;
            case 0x88309600u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_88309600;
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
    // 0x883095D8: addiu       $a0, $a0, 0x63B8
    ctx->r4 = ADD32(ctx->r4, (int16_t)RELOC_LO16(111, 0X63B8));
    after_2:
L_883095DC:
    // 0x883095DC: lw          $a0, 0x30($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X30);
    // 0x883095E0: jalr        $v0
    ctx->r31 = 0x883095E8u;
    // 0x883095E4: lw          $a1, 0x28($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X28);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(ctx->r2)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x883095E8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_883095E8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x883094E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883094E8;
            case 0x883095D0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095D0;
            case 0x883095DCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095DC;
            case 0x883095E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095E8;
            case 0x883095F4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095F4;
            case 0x88309600u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_88309600;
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
    // 0x883095E4: lw          $a1, 0x28($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X28);
    after_3:
L_883095E8:
    // 0x883095E8: lui         $a0, 0x8850
    ctx->r4 = S32(U32(RELOC_HI16(111, 0X6BFC)) << 16);
    // 0x883095EC: jal         0x800020E0
    ctx->r31 = 0x883095F4u;
    // 0x883095F0: addiu       $a0, $a0, 0x6BFC
    ctx->r4 = ADD32(ctx->r4, (int16_t)RELOC_LO16(111, 0X6BFC));
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    Memmap_GetFragmentVaddr(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x883095F4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_883095F4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x883094E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883094E8;
            case 0x883095D0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095D0;
            case 0x883095DCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095DC;
            case 0x883095E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095E8;
            case 0x883095F4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095F4;
            case 0x88309600u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_88309600;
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
    // 0x883095F0: addiu       $a0, $a0, 0x6BFC
    ctx->r4 = ADD32(ctx->r4, (int16_t)RELOC_LO16(111, 0X6BFC));
    after_4:
L_883095F4:
    // 0x883095F4: lw          $a0, 0x30($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X30);
    // 0x883095F8: jalr        $v0
    ctx->r31 = 0x88309600u;
    // 0x883095FC: lw          $a1, 0x34($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X34);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(ctx->r2)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x88309600u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_88309600;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x883094E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883094E8;
            case 0x883095D0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095D0;
            case 0x883095DCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095DC;
            case 0x883095E8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095E8;
            case 0x883095F4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_883095F4;
            case 0x88309600u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_88309600;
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
    // 0x883095FC: lw          $a1, 0x34($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X34);
    after_5:
L_88309600:
    // 0x88309600: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
    // 0x88309604: lw          $s0, 0x20($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X20);
    // 0x88309608: addiu       $sp, $sp, 0x40
    ctx->r29 = ADD32(ctx->r29, 0X40);
    // 0x8830960C: jr          $ra
    {
    gpr jr_target_8830960C = ctx->r31;
    // 0x88309610: nop

    uint32_t jr_target_vram_8830960C = U32(jr_target_8830960C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[103];
    uint32_t jr_section_offset = jr_target_vram_8830960C - jr_section_base;
    if (jr_section_base != 0x88300000u && jr_section_offset < 0x0001A4C0u) {
    jr_target_vram_8830960C = 0x88300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8830960C) {
    case 0x883094E8u: goto L_883094E8;
    case 0x88309518u: goto L_88309518;
    case 0x88309534u: goto L_88309534;
    case 0x88309558u: goto L_88309558;
    case 0x88309568u: goto L_88309568;
    case 0x883095B4u: goto L_883095B4;
    case 0x883095D0u: goto L_883095D0;
    case 0x883095DCu: goto L_883095DC;
    case 0x883095E8u: goto L_883095E8;
    case 0x883095F4u: goto L_883095F4;
    case 0x88309600u: goto L_88309600;
    default: break;
    }
    if (jr_target_vram_8830960C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8830960C);
        return;
    }
    return;
    }
    // 0x88309610: nop

;}
RECOMP_FUNC void fsin(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_80056D90:
    // 0x80056D90: swc1        $f12, 0x0($sp)
    MEM_W(0X0, ctx->r29) = ctx->f12.u32l;
    // 0x80056D94: lw          $v0, 0x0($sp)
    ctx->r2 = MEM_W(ctx->r29, 0X0);
    // 0x80056D98: lwc1        $f4, 0x0($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X0);
    // 0x80056D9C: sra         $v1, $v0, 22
    ctx->r3 = S32(SIGNED(ctx->r2) >> 22);
    // 0x80056DA0: andi        $t6, $v1, 0x1FF
    ctx->r14 = ctx->r3 & 0X1FF;
    // 0x80056DA4: slti        $at, $t6, 0xFF
    ctx->r1 = SIGNED(ctx->r14) < 0XFF ? 1 : 0;
    // 0x80056DA8: beq         $at, $zero, L_80056E10
    if (ctx->r1 == 0) {
        // 0x80056DAC: or          $v1, $t6, $zero
        ctx->r3 = ctx->r14 | 0;
            goto L_80056E10;
    }
    // 0x80056DAC: or          $v1, $t6, $zero
    ctx->r3 = ctx->r14 | 0;
    // 0x80056DB0: slti        $at, $t6, 0xE6
    ctx->r1 = SIGNED(ctx->r14) < 0XE6 ? 1 : 0;
    // 0x80056DB4: bne         $at, $zero, L_80056E08
    if (ctx->r1 != 0) {
        // 0x80056DB8: cvt.d.s     $f2, $f4
        CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); 
    ctx->f2.d = CVT_D_S(ctx->f4.fl);
            goto L_80056E08;
    }
    // 0x80056DB8: cvt.d.s     $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.fl); 
    ctx->f2.d = CVT_D_S(ctx->f4.fl);
    // 0x80056DBC: mul.d       $f12, $f2, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.d); NAN_CHECK(ctx->f2.d); 
    ctx->f12.d = MUL_D(ctx->f2.d, ctx->f2.d);
    // 0x80056DC0: lui         $v1, 0x8008
    ctx->r3 = S32(U32(0X8008) << 16);
    // 0x80056DC4: addiu       $v1, $v1, -0x1D70
    ctx->r3 = ADD32(ctx->r3, -0X1D70);
    // 0x80056DC8: ldc1        $f6, 0x20($v1)
    CHECK_FR(ctx, 6);
    ctx->f6.u64 = LD(ctx->r3, 0X20);
    // 0x80056DCC: ldc1        $f10, 0x18($v1)
    CHECK_FR(ctx, 10);
    ctx->f10.u64 = LD(ctx->r3, 0X18);
    // 0x80056DD0: ldc1        $f4, 0x10($v1)
    CHECK_FR(ctx, 4);
    ctx->f4.u64 = LD(ctx->r3, 0X10);
    // 0x80056DD4: mul.d       $f8, $f6, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f6.d); NAN_CHECK(ctx->f12.d); 
    ctx->f8.d = MUL_D(ctx->f6.d, ctx->f12.d);
    // 0x80056DD8: add.d       $f16, $f8, $f10
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.d); NAN_CHECK(ctx->f10.d); 
    ctx->f16.d = ctx->f8.d + ctx->f10.d;
    // 0x80056DDC: ldc1        $f10, 0x8($v1)
    CHECK_FR(ctx, 10);
    ctx->f10.u64 = LD(ctx->r3, 0X8);
    // 0x80056DE0: mul.d       $f18, $f16, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f16.d); NAN_CHECK(ctx->f12.d); 
    ctx->f18.d = MUL_D(ctx->f16.d, ctx->f12.d);
    // 0x80056DE4: add.d       $f6, $f18, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f18.d); NAN_CHECK(ctx->f4.d); 
    ctx->f6.d = ctx->f18.d + ctx->f4.d;
    // 0x80056DE8: mul.d       $f8, $f6, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f6.d); NAN_CHECK(ctx->f12.d); 
    ctx->f8.d = MUL_D(ctx->f6.d, ctx->f12.d);
    // 0x80056DEC: add.d       $f14, $f10, $f8
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f10.d); NAN_CHECK(ctx->f8.d); 
    ctx->f14.d = ctx->f10.d + ctx->f8.d;
    // 0x80056DF0: mul.d       $f16, $f2, $f12
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f2.d); NAN_CHECK(ctx->f12.d); 
    ctx->f16.d = MUL_D(ctx->f2.d, ctx->f12.d);
    // 0x80056DF4: nop

    // 0x80056DF8: mul.d       $f18, $f16, $f14
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f16.d); NAN_CHECK(ctx->f14.d); 
    ctx->f18.d = MUL_D(ctx->f16.d, ctx->f14.d);
    // 0x80056DFC: add.d       $f4, $f18, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f18.d); NAN_CHECK(ctx->f2.d); 
    ctx->f4.d = ctx->f18.d + ctx->f2.d;
    // 0x80056E00: jr          $ra
    {
    gpr jr_target_80056E00 = ctx->r31;
    // 0x80056E04: cvt.s.d     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.d); 
    ctx->f0.fl = CVT_S_D(ctx->f4.d);
    uint32_t jr_target_vram_80056E00 = U32(jr_target_80056E00);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80056E00 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80056E00 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80056E00) {
    case 0x80056E08u: goto L_80056E08;
    case 0x80056E10u: goto L_80056E10;
    case 0x80056E74u: goto L_80056E74;
    case 0x80056E90u: goto L_80056E90;
    case 0x80056F0Cu: goto L_80056F0C;
    case 0x80056F28u: goto L_80056F28;
    case 0x80056F44u: goto L_80056F44;
    default: break;
    }
    if (jr_target_vram_80056E00 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80056E00);
        return;
    }
    return;
    }
    // 0x80056E04: cvt.s.d     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f4.d); 
    ctx->f0.fl = CVT_S_D(ctx->f4.d);
L_80056E08:
    // 0x80056E08: jr          $ra
    {
    gpr jr_target_80056E08 = ctx->r31;
    // 0x80056E0C: lwc1        $f0, 0x0($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X0);
    uint32_t jr_target_vram_80056E08 = U32(jr_target_80056E08);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80056E08 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80056E08 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80056E08) {
    case 0x80056E08u: goto L_80056E08;
    case 0x80056E10u: goto L_80056E10;
    case 0x80056E74u: goto L_80056E74;
    case 0x80056E90u: goto L_80056E90;
    case 0x80056F0Cu: goto L_80056F0C;
    case 0x80056F28u: goto L_80056F28;
    case 0x80056F44u: goto L_80056F44;
    default: break;
    }
    if (jr_target_vram_80056E08 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80056E08);
        return;
    }
    return;
    }
    // 0x80056E0C: lwc1        $f0, 0x0($sp)
    ctx->f0.u32l = MEM_W(ctx->r29, 0X0);
L_80056E10:
    // 0x80056E10: slti        $at, $v1, 0x136
    ctx->r1 = SIGNED(ctx->r3) < 0X136 ? 1 : 0;
    // 0x80056E14: beq         $at, $zero, L_80056F28
    if (ctx->r1 == 0) {
        // 0x80056E18: lwc1        $f4, 0x0($sp)
        ctx->f4.u32l = MEM_W(ctx->r29, 0X0);
            goto L_80056F28;
    }
    // 0x80056E18: lwc1        $f4, 0x0($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X0);
    // 0x80056E1C: lwc1        $f6, 0x0($sp)
    ctx->f6.u32l = MEM_W(ctx->r29, 0X0);
    // 0x80056E20: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x80056E24: ldc1        $f10, -0x1D48($at)
    CHECK_FR(ctx, 10);
    ctx->f10.u64 = LD(ctx->r1, -0X1D48);
    // 0x80056E28: cvt.d.s     $f2, $f6
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f6.fl); 
    ctx->f2.d = CVT_D_S(ctx->f6.fl);
    // 0x80056E2C: mtc1        $zero, $f9
    ctx->f_odd[(9 - 1) * 2] = 0;
    // 0x80056E30: mul.d       $f0, $f2, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.d); NAN_CHECK(ctx->f10.d); 
    ctx->f0.d = MUL_D(ctx->f2.d, ctx->f10.d);
    // 0x80056E34: mtc1        $zero, $f8
    ctx->f8.u32l = 0;
    // 0x80056E38: lui         $at, 0x3FE0
    ctx->r1 = S32(U32(0X3FE0) << 16);
    // 0x80056E3C: c.le.d      $f8, $f0
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f8.d <= ctx->f0.d;
    // 0x80056E40: nop

    // 0x80056E44: bc1fl       L_80056E74
    if (!c1cs) {
        // 0x80056E48: mtc1        $at, $f7
        ctx->f_odd[(7 - 1) * 2] = ctx->r1;
            goto L_80056E74;
    }
    goto skip_0;
    // 0x80056E48: mtc1        $at, $f7
    ctx->f_odd[(7 - 1) * 2] = ctx->r1;
    skip_0:
    // 0x80056E4C: lui         $at, 0x3FE0
    ctx->r1 = S32(U32(0X3FE0) << 16);
    // 0x80056E50: mtc1        $at, $f17
    ctx->f_odd[(17 - 1) * 2] = ctx->r1;
    // 0x80056E54: mtc1        $zero, $f16
    ctx->f16.u32l = 0;
    // 0x80056E58: nop

    // 0x80056E5C: add.d       $f18, $f0, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f0.d); NAN_CHECK(ctx->f16.d); 
    ctx->f18.d = ctx->f0.d + ctx->f16.d;
    // 0x80056E60: trunc.w.d   $f4, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    ctx->f4.u32l = TRUNC_W_D(ctx->f18.d);
    // 0x80056E64: mfc1        $v0, $f4
    ctx->r2 = (int32_t)ctx->f4.u32l;
    // 0x80056E68: b           L_80056E90
    // 0x80056E6C: mtc1        $v0, $f16
        ctx->f16.u32l = ctx->r2;
            goto L_80056E90;
    // 0x80056E6C: mtc1        $v0, $f16
    ctx->f16.u32l = ctx->r2;
    // 0x80056E70: mtc1        $at, $f7
    ctx->f_odd[(7 - 1) * 2] = ctx->r1;
L_80056E74:
    // 0x80056E74: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x80056E78: nop

    // 0x80056E7C: sub.d       $f10, $f0, $f6
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f0.d); NAN_CHECK(ctx->f6.d); 
    ctx->f10.d = ctx->f0.d - ctx->f6.d;
    // 0x80056E80: trunc.w.d   $f8, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    ctx->f8.u32l = TRUNC_W_D(ctx->f10.d);
    // 0x80056E84: mfc1        $v0, $f8
    ctx->r2 = (int32_t)ctx->f8.u32l;
    // 0x80056E88: nop

    // 0x80056E8C: mtc1        $v0, $f16
    ctx->f16.u32l = ctx->r2;
L_80056E90:
    // 0x80056E90: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x80056E94: ldc1        $f18, -0x1D40($at)
    CHECK_FR(ctx, 18);
    ctx->f18.u64 = LD(ctx->r1, -0X1D40);
    // 0x80056E98: cvt.d.w     $f0, $f16
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    ctx->f0.d = CVT_D_W(ctx->f16.u32l);
    // 0x80056E9C: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x80056EA0: ldc1        $f6, -0x1D38($at)
    CHECK_FR(ctx, 6);
    ctx->f6.u64 = LD(ctx->r1, -0X1D38);
    // 0x80056EA4: lui         $v1, 0x8008
    ctx->r3 = S32(U32(0X8008) << 16);
    // 0x80056EA8: addiu       $v1, $v1, -0x1D70
    ctx->r3 = ADD32(ctx->r3, -0X1D70);
    // 0x80056EAC: mul.d       $f4, $f0, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f0.d); NAN_CHECK(ctx->f18.d); 
    ctx->f4.d = MUL_D(ctx->f0.d, ctx->f18.d);
    // 0x80056EB0: ldc1        $f8, 0x20($v1)
    CHECK_FR(ctx, 8);
    ctx->f8.u64 = LD(ctx->r3, 0X20);
    // 0x80056EB4: ldc1        $f18, 0x18($v1)
    CHECK_FR(ctx, 18);
    ctx->f18.u64 = LD(ctx->r3, 0X18);
    // 0x80056EB8: andi        $t9, $v0, 0x1
    ctx->r25 = ctx->r2 & 0X1;
    // 0x80056EBC: mul.d       $f10, $f0, $f6
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f0.d); NAN_CHECK(ctx->f6.d); 
    ctx->f10.d = MUL_D(ctx->f0.d, ctx->f6.d);
    // 0x80056EC0: sub.d       $f2, $f2, $f4
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 4);
    NAN_CHECK(ctx->f2.d); NAN_CHECK(ctx->f4.d); 
    ctx->f2.d = ctx->f2.d - ctx->f4.d;
    // 0x80056EC4: sub.d       $f2, $f2, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f2.d); NAN_CHECK(ctx->f10.d); 
    ctx->f2.d = ctx->f2.d - ctx->f10.d;
    // 0x80056EC8: ldc1        $f10, 0x10($v1)
    CHECK_FR(ctx, 10);
    ctx->f10.u64 = LD(ctx->r3, 0X10);
    // 0x80056ECC: mul.d       $f12, $f2, $f2
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.d); NAN_CHECK(ctx->f2.d); 
    ctx->f12.d = MUL_D(ctx->f2.d, ctx->f2.d);
    // 0x80056ED0: nop

    // 0x80056ED4: mul.d       $f16, $f8, $f12
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f8.d); NAN_CHECK(ctx->f12.d); 
    ctx->f16.d = MUL_D(ctx->f8.d, ctx->f12.d);
    // 0x80056ED8: add.d       $f4, $f16, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.d); NAN_CHECK(ctx->f18.d); 
    ctx->f4.d = ctx->f16.d + ctx->f18.d;
    // 0x80056EDC: ldc1        $f18, 0x8($v1)
    CHECK_FR(ctx, 18);
    ctx->f18.u64 = LD(ctx->r3, 0X8);
    // 0x80056EE0: mul.d       $f6, $f4, $f12
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f4.d); NAN_CHECK(ctx->f12.d); 
    ctx->f6.d = MUL_D(ctx->f4.d, ctx->f12.d);
    // 0x80056EE4: add.d       $f8, $f6, $f10
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f6.d); NAN_CHECK(ctx->f10.d); 
    ctx->f8.d = ctx->f6.d + ctx->f10.d;
    // 0x80056EE8: mul.d       $f16, $f8, $f12
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f8.d); NAN_CHECK(ctx->f12.d); 
    ctx->f16.d = MUL_D(ctx->f8.d, ctx->f12.d);
    // 0x80056EEC: bne         $t9, $zero, L_80056F0C
    if (ctx->r25 != 0) {
        // 0x80056EF0: add.d       $f14, $f18, $f16
        CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f18.d); NAN_CHECK(ctx->f16.d); 
    ctx->f14.d = ctx->f18.d + ctx->f16.d;
            goto L_80056F0C;
    }
    // 0x80056EF0: add.d       $f14, $f18, $f16
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f18.d); NAN_CHECK(ctx->f16.d); 
    ctx->f14.d = ctx->f18.d + ctx->f16.d;
    // 0x80056EF4: mul.d       $f4, $f2, $f12
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f2.d); NAN_CHECK(ctx->f12.d); 
    ctx->f4.d = MUL_D(ctx->f2.d, ctx->f12.d);
    // 0x80056EF8: nop

    // 0x80056EFC: mul.d       $f6, $f4, $f14
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f4.d); NAN_CHECK(ctx->f14.d); 
    ctx->f6.d = MUL_D(ctx->f4.d, ctx->f14.d);
    // 0x80056F00: add.d       $f10, $f6, $f2
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f6.d); NAN_CHECK(ctx->f2.d); 
    ctx->f10.d = ctx->f6.d + ctx->f2.d;
    // 0x80056F04: jr          $ra
    {
    gpr jr_target_80056F04 = ctx->r31;
    // 0x80056F08: cvt.s.d     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.d); 
    ctx->f0.fl = CVT_S_D(ctx->f10.d);
    uint32_t jr_target_vram_80056F04 = U32(jr_target_80056F04);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80056F04 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80056F04 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80056F04) {
    case 0x80056E08u: goto L_80056E08;
    case 0x80056E10u: goto L_80056E10;
    case 0x80056E74u: goto L_80056E74;
    case 0x80056E90u: goto L_80056E90;
    case 0x80056F0Cu: goto L_80056F0C;
    case 0x80056F28u: goto L_80056F28;
    case 0x80056F44u: goto L_80056F44;
    default: break;
    }
    if (jr_target_vram_80056F04 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80056F04);
        return;
    }
    return;
    }
    // 0x80056F08: cvt.s.d     $f0, $f10
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f10.d); 
    ctx->f0.fl = CVT_S_D(ctx->f10.d);
L_80056F0C:
    // 0x80056F0C: mul.d       $f8, $f2, $f12
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 12);
    NAN_CHECK(ctx->f2.d); NAN_CHECK(ctx->f12.d); 
    ctx->f8.d = MUL_D(ctx->f2.d, ctx->f12.d);
    // 0x80056F10: nop

    // 0x80056F14: mul.d       $f18, $f8, $f14
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 14);
    NAN_CHECK(ctx->f8.d); NAN_CHECK(ctx->f14.d); 
    ctx->f18.d = MUL_D(ctx->f8.d, ctx->f14.d);
    // 0x80056F18: add.d       $f16, $f18, $f2
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f18.d); NAN_CHECK(ctx->f2.d); 
    ctx->f16.d = ctx->f18.d + ctx->f2.d;
    // 0x80056F1C: cvt.s.d     $f0, $f16
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f16.d); 
    ctx->f0.fl = CVT_S_D(ctx->f16.d);
    // 0x80056F20: jr          $ra
    {
    gpr jr_target_80056F20 = ctx->r31;
    // 0x80056F24: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
    uint32_t jr_target_vram_80056F20 = U32(jr_target_80056F20);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80056F20 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80056F20 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80056F20) {
    case 0x80056E08u: goto L_80056E08;
    case 0x80056E10u: goto L_80056E10;
    case 0x80056E74u: goto L_80056E74;
    case 0x80056E90u: goto L_80056E90;
    case 0x80056F0Cu: goto L_80056F0C;
    case 0x80056F28u: goto L_80056F28;
    case 0x80056F44u: goto L_80056F44;
    default: break;
    }
    if (jr_target_vram_80056F20 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80056F20);
        return;
    }
    return;
    }
    // 0x80056F24: neg.s       $f0, $f0
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f0.fl = -ctx->f0.fl;
L_80056F28:
    // 0x80056F28: c.eq.s      $f4, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    c1cs = ctx->f4.fl == ctx->f4.fl;
    // 0x80056F2C: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x80056F30: bc1t        L_80056F44
    if (c1cs) {
        // 0x80056F34: nop
    
            goto L_80056F44;
    }
    // 0x80056F34: nop

    // 0x80056F38: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x80056F3C: jr          $ra
    {
    gpr jr_target_80056F3C = ctx->r31;
    // 0x80056F40: lwc1        $f0, -0x1A30($at)
    ctx->f0.u32l = MEM_W(ctx->r1, -0X1A30);
    uint32_t jr_target_vram_80056F3C = U32(jr_target_80056F3C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80056F3C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80056F3C = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80056F3C) {
    case 0x80056E08u: goto L_80056E08;
    case 0x80056E10u: goto L_80056E10;
    case 0x80056E74u: goto L_80056E74;
    case 0x80056E90u: goto L_80056E90;
    case 0x80056F0Cu: goto L_80056F0C;
    case 0x80056F28u: goto L_80056F28;
    case 0x80056F44u: goto L_80056F44;
    default: break;
    }
    if (jr_target_vram_80056F3C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80056F3C);
        return;
    }
    return;
    }
    // 0x80056F40: lwc1        $f0, -0x1A30($at)
    ctx->f0.u32l = MEM_W(ctx->r1, -0X1A30);
L_80056F44:
    // 0x80056F44: lwc1        $f0, -0x1D30($at)
    ctx->f0.u32l = MEM_W(ctx->r1, -0X1D30);
    // 0x80056F48: jr          $ra
    {
    gpr jr_target_80056F48 = ctx->r31;
    // 0x80056F4C: nop

    uint32_t jr_target_vram_80056F48 = U32(jr_target_80056F48);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80056F48 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80056F48 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80056F48) {
    case 0x80056E08u: goto L_80056E08;
    case 0x80056E10u: goto L_80056E10;
    case 0x80056E74u: goto L_80056E74;
    case 0x80056E90u: goto L_80056E90;
    case 0x80056F0Cu: goto L_80056F0C;
    case 0x80056F28u: goto L_80056F28;
    case 0x80056F44u: goto L_80056F44;
    default: break;
    }
    if (jr_target_vram_80056F48 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80056F48);
        return;
    }
    return;
    }
    // 0x80056F4C: nop

;}
RECOMP_FUNC void func_8431CEF0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8431CF10u: goto L_8431CF10;
        case 0x8431CF24u: goto L_8431CF24;
        case 0x8431CF48u: goto L_8431CF48;
        case 0x8431CF64u: goto L_8431CF64;
        case 0x8431CF94u: goto L_8431CF94;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8431CEF0:
    // 0x8431CEF0: addiu       $sp, $sp, -0x60
    ctx->r29 = ADD32(ctx->r29, -0X60);
    // 0x8431CEF4: sw          $a0, 0x60($sp)
    MEM_W(0X60, ctx->r29) = ctx->r4;
    // 0x8431CEF8: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x8431CEFC: sw          $a1, 0x64($sp)
    MEM_W(0X64, ctx->r29) = ctx->r5;
    // 0x8431CF00: or          $a0, $a1, $zero
    ctx->r4 = ctx->r5 | 0;
    // 0x8431CF04: sw          $a2, 0x68($sp)
    MEM_W(0X68, ctx->r29) = ctx->r6;
    // 0x8431CF08: jal         0x8431AED8
    ctx->r31 = 0x8431CF10u;
    // 0x8431CF0C: addiu       $a1, $sp, 0x50
    ctx->r5 = ADD32(ctx->r29, 0X50);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8431AED8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8431CF10u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8431CF10;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8431CF10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF10;
            case 0x8431CF24u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF24;
            case 0x8431CF48u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF48;
            case 0x8431CF64u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF64;
            case 0x8431CF94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF94;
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
    // 0x8431CF0C: addiu       $a1, $sp, 0x50
    ctx->r5 = ADD32(ctx->r29, 0X50);
    after_0:
L_8431CF10:
    // 0x8431CF10: lw          $a1, 0x60($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X60);
    // 0x8431CF14: addiu       $a0, $sp, 0x38
    ctx->r4 = ADD32(ctx->r29, 0X38);
    // 0x8431CF18: addiu       $a1, $a1, 0xB4
    ctx->r5 = ADD32(ctx->r5, 0XB4);
    // 0x8431CF1C: jal         0x8430C1E4
    ctx->r31 = 0x8431CF24u;
    // 0x8431CF20: sw          $a1, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r5;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8430C1E4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8431CF24u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8431CF24;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8431CF10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF10;
            case 0x8431CF24u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF24;
            case 0x8431CF48u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF48;
            case 0x8431CF64u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF64;
            case 0x8431CF94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF94;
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
    // 0x8431CF20: sw          $a1, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r5;
    after_1:
L_8431CF24:
    // 0x8431CF24: lw          $v0, 0x64($sp)
    ctx->r2 = MEM_W(ctx->r29, 0X64);
    // 0x8431CF28: addiu       $a0, $sp, 0x50
    ctx->r4 = ADD32(ctx->r29, 0X50);
    // 0x8431CF2C: addiu       $a1, $sp, 0x44
    ctx->r5 = ADD32(ctx->r29, 0X44);
    // 0x8431CF30: lh          $t6, 0x48E($v0)
    ctx->r14 = MEM_H(ctx->r2, 0X48E);
    // 0x8431CF34: lh          $a3, 0x48C($v0)
    ctx->r7 = MEM_H(ctx->r2, 0X48C);
    // 0x8431CF38: lw          $a2, 0x494($v0)
    ctx->r6 = MEM_W(ctx->r2, 0X494);
    // 0x8431CF3C: addiu       $v0, $v0, 0x448
    ctx->r2 = ADD32(ctx->r2, 0X448);
    // 0x8431CF40: jal         0x80010354
    ctx->r31 = 0x8431CF48u;
    // 0x8431CF44: sw          $t6, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r14;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80010354(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8431CF48u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8431CF48;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8431CF10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF10;
            case 0x8431CF24u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF24;
            case 0x8431CF48u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF48;
            case 0x8431CF64u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF64;
            case 0x8431CF94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF94;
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
    // 0x8431CF44: sw          $t6, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r14;
    after_2:
L_8431CF48:
    // 0x8431CF48: addiu       $t7, $sp, 0x30
    ctx->r15 = ADD32(ctx->r29, 0X30);
    // 0x8431CF4C: sw          $t7, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r15;
    // 0x8431CF50: addiu       $a0, $sp, 0x38
    ctx->r4 = ADD32(ctx->r29, 0X38);
    // 0x8431CF54: addiu       $a1, $sp, 0x44
    ctx->r5 = ADD32(ctx->r29, 0X44);
    // 0x8431CF58: addiu       $a2, $sp, 0x34
    ctx->r6 = ADD32(ctx->r29, 0X34);
    // 0x8431CF5C: jal         0x8430C070
    ctx->r31 = 0x8431CF64u;
    // 0x8431CF60: addiu       $a3, $sp, 0x32
    ctx->r7 = ADD32(ctx->r29, 0X32);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8430C070(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8431CF64u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8431CF64;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8431CF10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF10;
            case 0x8431CF24u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF24;
            case 0x8431CF48u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF48;
            case 0x8431CF64u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF64;
            case 0x8431CF94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF94;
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
    // 0x8431CF60: addiu       $a3, $sp, 0x32
    ctx->r7 = ADD32(ctx->r29, 0X32);
    after_3:
L_8431CF64:
    // 0x8431CF64: lui         $at, 0x8439
    ctx->r1 = S32(U32(RELOC_HI16(259, 0X8B7BC)) << 16);
    // 0x8431CF68: lwc1        $f6, -0x4844($at)
    ctx->f6.u32l = MEM_W(ctx->r1, (int16_t)RELOC_LO16(259, 0X8B7BC));
    // 0x8431CF6C: lwc1        $f4, 0x34($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X34);
    // 0x8431CF70: lh          $t8, 0x30($sp)
    ctx->r24 = MEM_H(ctx->r29, 0X30);
    // 0x8431CF74: addiu       $a0, $sp, 0x38
    ctx->r4 = ADD32(ctx->r29, 0X38);
    // 0x8431CF78: mul.s       $f8, $f4, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = MUL_S(ctx->f4.fl, ctx->f6.fl);
    // 0x8431CF7C: lw          $a1, 0x28($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X28);
    // 0x8431CF80: lh          $a3, 0x32($sp)
    ctx->r7 = MEM_H(ctx->r29, 0X32);
    // 0x8431CF84: sw          $t8, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r24;
    // 0x8431CF88: mfc1        $a2, $f8
    ctx->r6 = (int32_t)ctx->f8.u32l;
    // 0x8431CF8C: jal         0x80010354
    ctx->r31 = 0x8431CF94u;
    // 0x8431CF90: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80010354(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8431CF94u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8431CF94;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8431CF10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF10;
            case 0x8431CF24u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF24;
            case 0x8431CF48u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF48;
            case 0x8431CF64u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF64;
            case 0x8431CF94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8431CF94;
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
    // 0x8431CF90: nop

    after_4:
L_8431CF94:
    // 0x8431CF94: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x8431CF98: addiu       $sp, $sp, 0x60
    ctx->r29 = ADD32(ctx->r29, 0X60);
    // 0x8431CF9C: jr          $ra
    {
    gpr jr_target_8431CF9C = ctx->r31;
    // 0x8431CFA0: nop

    uint32_t jr_target_vram_8431CF9C = U32(jr_target_8431CF9C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_8431CF9C - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_8431CF9C = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8431CF9C) {
    case 0x8431CF10u: goto L_8431CF10;
    case 0x8431CF24u: goto L_8431CF24;
    case 0x8431CF48u: goto L_8431CF48;
    case 0x8431CF64u: goto L_8431CF64;
    case 0x8431CF94u: goto L_8431CF94;
    default: break;
    }
    if (jr_target_vram_8431CF9C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8431CF9C);
        return;
    }
    return;
    }
    // 0x8431CFA0: nop

;}
RECOMP_FUNC void func_882000E4(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x882000F4u: goto L_882000F4;
        case 0x88200100u: goto L_88200100;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_882000E4:
    // 0x882000E4: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x882000E8: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x882000EC: jal         0x8000771C
    ctx->r31 = 0x882000F4u;
    // 0x882000F0: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8000771C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x882000F4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_882000F4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x882000F4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882000F4;
            case 0x88200100u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_88200100;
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
    // 0x882000F0: nop

    after_0:
L_882000F4:
    // 0x882000F4: lui         $a0, 0x5445
    ctx->r4 = S32(U32(0X5445) << 16);
    // 0x882000F8: jal         0x80002838
    ctx->r31 = 0x88200100u;
    // 0x882000FC: ori         $a0, $a0, 0x524D
    ctx->r4 = ctx->r4 | 0X524D;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    main_pool_pop_state(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x88200100u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_88200100;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x882000F4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_882000F4;
            case 0x88200100u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_88200100;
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
    // 0x882000FC: ori         $a0, $a0, 0x524D
    ctx->r4 = ctx->r4 | 0X524D;
    after_1:
L_88200100:
    // 0x88200100: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x88200104: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x88200108: jr          $ra
    {
    gpr jr_target_88200108 = ctx->r31;
    // 0x8820010C: nop

    uint32_t jr_target_vram_88200108 = U32(jr_target_88200108);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[99];
    uint32_t jr_section_offset = jr_target_vram_88200108 - jr_section_base;
    if (jr_section_base != 0x88200000u && jr_section_offset < 0x00024F90u) {
    jr_target_vram_88200108 = 0x88200000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_88200108) {
    case 0x882000F4u: goto L_882000F4;
    case 0x88200100u: goto L_88200100;
    default: break;
    }
    if (jr_target_vram_88200108 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_88200108);
        return;
    }
    return;
    }
    // 0x8820010C: nop

;}
RECOMP_FUNC void func_8120C974(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8120C974:
    // 0x8120C974: j           L_8120C924
    // 0x8120C978: andi        $t0, $s1, 0x40
    ctx->r8 = ctx->r17 & 0X40;
    if (0x8120C924u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, static_9_8120C924, 0x8120C924u);
    return;
    // 0x8120C978: andi        $t0, $s1, 0x40
    ctx->r8 = ctx->r17 & 0X40;
;}
RECOMP_FUNC void minigameActorLocalOriginToZero(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_87900594:
    // 0x87900594: mtc1        $zero, $f0
    ctx->f0.u32l = 0;
    // 0x87900598: nop

    // 0x8790059C: swc1        $f0, 0x1A8($a0)
    MEM_W(0X1A8, ctx->r4) = ctx->f0.u32l;
    // 0x879005A0: swc1        $f0, 0x1AC($a0)
    MEM_W(0X1AC, ctx->r4) = ctx->f0.u32l;
    // 0x879005A4: jr          $ra
    {
    gpr jr_target_879005A4 = ctx->r31;
    // 0x879005A8: swc1        $f0, 0x1B0($a0)
    MEM_W(0X1B0, ctx->r4) = ctx->f0.u32l;
    uint32_t jr_target_vram_879005A4 = U32(jr_target_879005A4);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[18];
    uint32_t jr_section_offset = jr_target_vram_879005A4 - jr_section_base;
    if (jr_section_base != 0x87900000u && jr_section_offset < 0x00006040u) {
    jr_target_vram_879005A4 = 0x87900000u + jr_section_offset;
    }
    }
    if (jr_target_vram_879005A4 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_879005A4);
        return;
    }
    return;
    }
    // 0x879005A8: swc1        $f0, 0x1B0($a0)
    MEM_W(0X1B0, ctx->r4) = ctx->f0.u32l;
;}
RECOMP_FUNC void func_8140033C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8140033C:
    // 0x8140033C: lw          $v0, 0x0($a0)
    ctx->r2 = MEM_W(ctx->r4, 0X0);
    // 0x81400340: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x81400344: slt         $at, $v0, $a1
    ctx->r1 = SIGNED(ctx->r2) < SIGNED(ctx->r5) ? 1 : 0;
    // 0x81400348: beq         $at, $zero, L_8140036C
    if (ctx->r1 == 0) {
        // 0x8140034C: nop
    
            goto L_8140036C;
    }
    // 0x8140034C: nop

    // 0x81400350: lw          $t6, 0x0($a2)
    ctx->r14 = MEM_W(ctx->r6, 0X0);
    // 0x81400354: addu        $t7, $v0, $t6
    ctx->r15 = ADD32(ctx->r2, ctx->r14);
    // 0x81400358: slt         $at, $t7, $a1
    ctx->r1 = SIGNED(ctx->r15) < SIGNED(ctx->r5) ? 1 : 0;
    // 0x8140035C: bne         $at, $zero, L_8140036C
    if (ctx->r1 != 0) {
        // 0x81400360: sw          $t7, 0x0($a0)
        MEM_W(0X0, ctx->r4) = ctx->r15;
            goto L_8140036C;
    }
    // 0x81400360: sw          $t7, 0x0($a0)
    MEM_W(0X0, ctx->r4) = ctx->r15;
    // 0x81400364: sw          $a1, 0x0($a0)
    MEM_W(0X0, ctx->r4) = ctx->r5;
    // 0x81400368: addiu       $v1, $zero, 0x1
    ctx->r3 = ADD32(0, 0X1);
L_8140036C:
    // 0x8140036C: jr          $ra
    {
    gpr jr_target_8140036C = ctx->r31;
    // 0x81400370: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8140036C = U32(jr_target_8140036C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[147];
    uint32_t jr_section_offset = jr_target_vram_8140036C - jr_section_base;
    if (jr_section_base != 0x81400000u && jr_section_offset < 0x0000E620u) {
    jr_target_vram_8140036C = 0x81400000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8140036C) {
    case 0x8140036Cu: goto L_8140036C;
    default: break;
    }
    if (jr_target_vram_8140036C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8140036C);
        return;
    }
    return;
    }
    // 0x81400370: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void func_88501314(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_88501314:
    // 0x88501314: lui         $t5, 0x800A
    ctx->r13 = S32(U32(0X800A) << 16);
    // 0x88501318: addiu       $t5, $t5, 0x7420
    ctx->r13 = ADD32(ctx->r13, 0X7420);
    // 0x8850131C: lw          $v1, 0x0($t5)
    ctx->r3 = MEM_W(ctx->r13, 0X0);
    // 0x88501320: lui         $t7, 0xE700
    ctx->r15 = S32(U32(0XE700) << 16);
    // 0x88501324: lui         $t9, 0xE300
    ctx->r25 = S32(U32(0XE300) << 16);
    // 0x88501328: addiu       $t6, $v1, 0x8
    ctx->r14 = ADD32(ctx->r3, 0X8);
    // 0x8850132C: sw          $t6, 0x0($t5)
    MEM_W(0X0, ctx->r13) = ctx->r14;
    // 0x88501330: sw          $zero, 0x4($v1)
    MEM_W(0X4, ctx->r3) = 0;
    // 0x88501334: sw          $t7, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r15;
    // 0x88501338: lw          $v1, 0x0($t5)
    ctx->r3 = MEM_W(ctx->r13, 0X0);
    // 0x8850133C: lui         $t6, 0x30
    ctx->r14 = S32(U32(0X30) << 16);
    // 0x88501340: ori         $t9, $t9, 0xA01
    ctx->r25 = ctx->r25 | 0XA01;
    // 0x88501344: addiu       $t8, $v1, 0x8
    ctx->r24 = ADD32(ctx->r3, 0X8);
    // 0x88501348: sw          $t8, 0x0($t5)
    MEM_W(0X0, ctx->r13) = ctx->r24;
    // 0x8850134C: sw          $t6, 0x4($v1)
    MEM_W(0X4, ctx->r3) = ctx->r14;
    // 0x88501350: sw          $t9, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r25;
    // 0x88501354: lw          $v1, 0x0($t5)
    ctx->r3 = MEM_W(ctx->r13, 0X0);
    // 0x88501358: lui         $t8, 0xE200
    ctx->r24 = S32(U32(0XE200) << 16);
    // 0x8850135C: ori         $t8, $t8, 0x1C
    ctx->r24 = ctx->r24 | 0X1C;
    // 0x88501360: addiu       $t7, $v1, 0x8
    ctx->r15 = ADD32(ctx->r3, 0X8);
    // 0x88501364: sw          $t7, 0x0($t5)
    MEM_W(0X0, ctx->r13) = ctx->r15;
    // 0x88501368: sw          $zero, 0x4($v1)
    MEM_W(0X4, ctx->r3) = 0;
    // 0x8850136C: sw          $t8, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r24;
    // 0x88501370: lbu         $t9, 0x2C($a0)
    ctx->r25 = MEM_BU(ctx->r4, 0X2C);
    // 0x88501374: lbu         $t8, 0x2D($a0)
    ctx->r24 = MEM_BU(ctx->r4, 0X2D);
    // 0x88501378: lw          $v1, 0x0($t5)
    ctx->r3 = MEM_W(ctx->r13, 0X0);
    // 0x8850137C: sll         $t6, $t9, 8
    ctx->r14 = S32(ctx->r25 << 8);
    // 0x88501380: andi        $t7, $t6, 0xF800
    ctx->r15 = ctx->r14 & 0XF800;
    // 0x88501384: sll         $t9, $t8, 3
    ctx->r25 = S32(ctx->r24 << 3);
    // 0x88501388: andi        $t6, $t9, 0x7C0
    ctx->r14 = ctx->r25 & 0X7C0;
    // 0x8850138C: lbu         $t9, 0x2E($a0)
    ctx->r25 = MEM_BU(ctx->r4, 0X2E);
    // 0x88501390: or          $t8, $t7, $t6
    ctx->r24 = ctx->r15 | ctx->r14;
    // 0x88501394: lui         $at, 0xF600
    ctx->r1 = S32(U32(0XF600) << 16);
    // 0x88501398: sra         $t7, $t9, 2
    ctx->r15 = S32(SIGNED(ctx->r25) >> 2);
    // 0x8850139C: addiu       $t9, $v1, 0x8
    ctx->r25 = ADD32(ctx->r3, 0X8);
    // 0x885013A0: sw          $t9, 0x0($t5)
    MEM_W(0X0, ctx->r13) = ctx->r25;
    // 0x885013A4: andi        $t6, $t7, 0x3E
    ctx->r14 = ctx->r15 & 0X3E;
    // 0x885013A8: lui         $t7, 0xE700
    ctx->r15 = S32(U32(0XE700) << 16);
    // 0x885013AC: sw          $t7, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r15;
    // 0x885013B0: sw          $zero, 0x4($v1)
    MEM_W(0X4, ctx->r3) = 0;
    // 0x885013B4: lw          $v1, 0x0($t5)
    ctx->r3 = MEM_W(ctx->r13, 0X0);
    // 0x885013B8: or          $t1, $t8, $t6
    ctx->r9 = ctx->r24 | ctx->r14;
    // 0x885013BC: ori         $t1, $t1, 0x1
    ctx->r9 = ctx->r9 | 0X1;
    // 0x885013C0: addiu       $t8, $v1, 0x8
    ctx->r24 = ADD32(ctx->r3, 0X8);
    // 0x885013C4: sw          $t8, 0x0($t5)
    MEM_W(0X0, ctx->r13) = ctx->r24;
    // 0x885013C8: sll         $t9, $t1, 16
    ctx->r25 = S32(ctx->r9 << 16);
    // 0x885013CC: or          $t7, $t9, $t1
    ctx->r15 = ctx->r25 | ctx->r9;
    // 0x885013D0: lui         $t6, 0xF700
    ctx->r14 = S32(U32(0XF700) << 16);
    // 0x885013D4: sw          $t6, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r14;
    // 0x885013D8: sw          $t7, 0x4($v1)
    MEM_W(0X4, ctx->r3) = ctx->r15;
    // 0x885013DC: lw          $v1, 0x0($t5)
    ctx->r3 = MEM_W(ctx->r13, 0X0);
    // 0x885013E0: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    // 0x885013E4: addiu       $t8, $v1, 0x8
    ctx->r24 = ADD32(ctx->r3, 0X8);
    // 0x885013E8: sw          $t8, 0x0($t5)
    MEM_W(0X0, ctx->r13) = ctx->r24;
    // 0x885013EC: lh          $t6, 0x14($a0)
    ctx->r14 = MEM_H(ctx->r4, 0X14);
    // 0x885013F0: addu        $t9, $t6, $a1
    ctx->r25 = ADD32(ctx->r14, ctx->r5);
    // 0x885013F4: addiu       $t7, $t9, -0x1
    ctx->r15 = ADD32(ctx->r25, -0X1);
    // 0x885013F8: andi        $t8, $t7, 0x3FF
    ctx->r24 = ctx->r15 & 0X3FF;
    // 0x885013FC: lh          $t7, 0x16($a0)
    ctx->r15 = MEM_H(ctx->r4, 0X16);
    // 0x88501400: sll         $t6, $t8, 14
    ctx->r14 = S32(ctx->r24 << 14);
    // 0x88501404: or          $t9, $t6, $at
    ctx->r25 = ctx->r14 | ctx->r1;
    // 0x88501408: addu        $t8, $a2, $t7
    ctx->r24 = ADD32(ctx->r6, ctx->r15);
    // 0x8850140C: addiu       $t6, $t8, -0x1
    ctx->r14 = ADD32(ctx->r24, -0X1);
    // 0x88501410: andi        $t7, $t6, 0x3FF
    ctx->r15 = ctx->r14 & 0X3FF;
    // 0x88501414: sll         $t8, $t7, 2
    ctx->r24 = S32(ctx->r15 << 2);
    // 0x88501418: or          $t6, $t9, $t8
    ctx->r14 = ctx->r25 | ctx->r24;
    // 0x8850141C: andi        $t8, $a2, 0x3FF
    ctx->r24 = ctx->r6 & 0X3FF;
    // 0x88501420: andi        $t7, $a1, 0x3FF
    ctx->r15 = ctx->r5 & 0X3FF;
    // 0x88501424: sw          $t6, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r14;
    // 0x88501428: sll         $t6, $t8, 2
    ctx->r14 = S32(ctx->r24 << 2);
    // 0x8850142C: sll         $t9, $t7, 14
    ctx->r25 = S32(ctx->r15 << 14);
    // 0x88501430: or          $t7, $t9, $t6
    ctx->r15 = ctx->r25 | ctx->r14;
    // 0x88501434: jr          $ra
    {
    gpr jr_target_88501434 = ctx->r31;
    // 0x88501438: sw          $t7, 0x4($v1)
    MEM_W(0X4, ctx->r3) = ctx->r15;
    uint32_t jr_target_vram_88501434 = U32(jr_target_88501434);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[111];
    uint32_t jr_section_offset = jr_target_vram_88501434 - jr_section_base;
    if (jr_section_base != 0x88500000u && jr_section_offset < 0x0000CFE0u) {
    jr_target_vram_88501434 = 0x88500000u + jr_section_offset;
    }
    }
    if (jr_target_vram_88501434 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_88501434);
        return;
    }
    return;
    }
    // 0x88501438: sw          $t7, 0x4($v1)
    MEM_W(0X4, ctx->r3) = ctx->r15;
;}
RECOMP_FUNC void func_8420FC0C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8420FC3Cu: goto L_8420FC3C;
        case 0x8420FCBCu: goto L_8420FCBC;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8420FC0C:
    // 0x8420FC0C: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x8420FC10: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8420FC14: lh          $t6, 0xA($a0)
    ctx->r14 = MEM_H(ctx->r4, 0XA);
    // 0x8420FC18: or          $a2, $a0, $zero
    ctx->r6 = ctx->r4 | 0;
    // 0x8420FC1C: bgtzl       $t6, L_8420FCC0
    if (SIGNED(ctx->r14) > 0) {
        // 0x8420FC20: lw          $ra, 0x14($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X14);
            goto L_8420FCC0;
    }
    goto skip_0;
    // 0x8420FC20: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    skip_0:
    // 0x8420FC24: lbu         $t7, 0xD($a2)
    ctx->r15 = MEM_BU(ctx->r6, 0XD);
    // 0x8420FC28: lbu         $t8, 0xC($a2)
    ctx->r24 = MEM_BU(ctx->r6, 0XC);
    // 0x8420FC2C: lw          $a0, 0x24($a0)
    ctx->r4 = MEM_W(ctx->r4, 0X24);
    // 0x8420FC30: sw          $a2, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r6;
    // 0x8420FC34: jal         0x8420F1E0
    ctx->r31 = 0x8420FC3Cu;
    // 0x8420FC38: subu        $a1, $t7, $t8
    ctx->r5 = SUB32(ctx->r15, ctx->r24);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8420F1E0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8420FC3Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8420FC3C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8420FC3Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8420FC3C;
            case 0x8420FCBCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8420FCBC;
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
    // 0x8420FC38: subu        $a1, $t7, $t8
    ctx->r5 = SUB32(ctx->r15, ctx->r24);
    after_0:
L_8420FC3C:
    // 0x8420FC3C: lw          $a2, 0x18($sp)
    ctx->r6 = MEM_W(ctx->r29, 0X18);
    // 0x8420FC40: addiu       $t5, $zero, 0x1
    ctx->r13 = ADD32(0, 0X1);
    // 0x8420FC44: addiu       $t6, $zero, 0x4
    ctx->r14 = ADD32(0, 0X4);
    // 0x8420FC48: lh          $a1, 0xA($a2)
    ctx->r5 = MEM_H(ctx->r6, 0XA);
    // 0x8420FC4C: lh          $t0, 0x8($a2)
    ctx->r8 = MEM_H(ctx->r6, 0X8);
    // 0x8420FC50: addiu       $t7, $zero, 0x8
    ctx->r15 = ADD32(0, 0X8);
    // 0x8420FC54: sll         $t9, $a1, 2
    ctx->r25 = S32(ctx->r5 << 2);
    // 0x8420FC58: subu        $t9, $t9, $a1
    ctx->r25 = SUB32(ctx->r25, ctx->r5);
    // 0x8420FC5C: addu        $v1, $t9, $t0
    ctx->r3 = ADD32(ctx->r25, ctx->r8);
    // 0x8420FC60: addiu       $v1, $v1, 0x3
    ctx->r3 = ADD32(ctx->r3, 0X3);
    // 0x8420FC64: sll         $t1, $v1, 2
    ctx->r9 = S32(ctx->r3 << 2);
    // 0x8420FC68: subu        $t1, $t1, $v1
    ctx->r9 = SUB32(ctx->r9, ctx->r3);
    // 0x8420FC6C: sll         $t1, $t1, 2
    ctx->r9 = S32(ctx->r9 << 2);
    // 0x8420FC70: addu        $t1, $t1, $v1
    ctx->r9 = ADD32(ctx->r9, ctx->r3);
    // 0x8420FC74: sll         $t1, $t1, 3
    ctx->r9 = S32(ctx->r9 << 3);
    // 0x8420FC78: subu        $t1, $t1, $v1
    ctx->r9 = SUB32(ctx->r9, ctx->r3);
    // 0x8420FC7C: sll         $t1, $t1, 2
    ctx->r9 = S32(ctx->r9 << 2);
    // 0x8420FC80: subu        $t1, $t1, $v1
    ctx->r9 = SUB32(ctx->r9, ctx->r3);
    // 0x8420FC84: sll         $t1, $t1, 3
    ctx->r9 = S32(ctx->r9 << 3);
    // 0x8420FC88: addu        $t2, $v0, $t1
    ctx->r10 = ADD32(ctx->r2, ctx->r9);
    // 0x8420FC8C: lbu         $t3, 0x4($t2)
    ctx->r11 = MEM_BU(ctx->r10, 0X4);
    // 0x8420FC90: addiu       $t8, $zero, 0xA
    ctx->r24 = ADD32(0, 0XA);
    // 0x8420FC94: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    // 0x8420FC98: beq         $t3, $zero, L_8420FCBC
    if (ctx->r11 == 0) {
        // 0x8420FC9C: addiu       $t4, $a1, 0x1
        ctx->r12 = ADD32(ctx->r5, 0X1);
            goto L_8420FCBC;
    }
    // 0x8420FC9C: addiu       $t4, $a1, 0x1
    ctx->r12 = ADD32(ctx->r5, 0X1);
    // 0x8420FCA0: sh          $t4, 0xA($a2)
    MEM_H(0XA, ctx->r6) = ctx->r12;
    // 0x8420FCA4: sh          $t5, 0x18($a2)
    MEM_H(0X18, ctx->r6) = ctx->r13;
    // 0x8420FCA8: sh          $t6, 0x1A($a2)
    MEM_H(0X1A, ctx->r6) = ctx->r14;
    // 0x8420FCAC: sh          $zero, 0x6($a2)
    MEM_H(0X6, ctx->r6) = 0;
    // 0x8420FCB0: sb          $t7, 0x2($a2)
    MEM_B(0X2, ctx->r6) = ctx->r15;
    // 0x8420FCB4: jal         0x80048B90
    ctx->r31 = 0x8420FCBCu;
    // 0x8420FCB8: sb          $t8, 0x1($a2)
    MEM_B(0X1, ctx->r6) = ctx->r24;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80048B90(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8420FCBCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8420FCBC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8420FC3Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8420FC3C;
            case 0x8420FCBCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8420FCBC;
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
    // 0x8420FCB8: sb          $t8, 0x1($a2)
    MEM_B(0X1, ctx->r6) = ctx->r24;
    after_1:
L_8420FCBC:
    // 0x8420FCBC: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_8420FCC0:
    // 0x8420FCC0: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x8420FCC4: jr          $ra
    {
    gpr jr_target_8420FCC4 = ctx->r31;
    // 0x8420FCC8: nop

    uint32_t jr_target_vram_8420FCC4 = U32(jr_target_8420FCC4);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[255];
    uint32_t jr_section_offset = jr_target_vram_8420FCC4 - jr_section_base;
    if (jr_section_base != 0x84200000u && jr_section_offset < 0x00011B30u) {
    jr_target_vram_8420FCC4 = 0x84200000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8420FCC4) {
    case 0x8420FC3Cu: goto L_8420FC3C;
    case 0x8420FCBCu: goto L_8420FCBC;
    case 0x8420FCC0u: goto L_8420FCC0;
    default: break;
    }
    if (jr_target_vram_8420FCC4 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8420FCC4);
        return;
    }
    return;
    }
    // 0x8420FCC8: nop

;}
RECOMP_FUNC void func_88801030(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_88801030:
    // 0x88801030: lw          $t6, 0x2C($a0)
    ctx->r14 = MEM_W(ctx->r4, 0X2C);
    // 0x88801034: lw          $t8, 0x38($a0)
    ctx->r24 = MEM_W(ctx->r4, 0X38);
    // 0x88801038: lw          $t7, 0x0($t6)
    ctx->r15 = MEM_W(ctx->r14, 0X0);
    // 0x8880103C: sll         $t9, $t8, 2
    ctx->r25 = S32(ctx->r24 << 2);
    // 0x88801040: addu        $t0, $t7, $t9
    ctx->r8 = ADD32(ctx->r15, ctx->r25);
    // 0x88801044: lw          $t1, 0x0($t0)
    ctx->r9 = MEM_W(ctx->r8, 0X0);
    // 0x88801048: lbu         $v0, 0x0($t1)
    ctx->r2 = MEM_BU(ctx->r9, 0X0);
    // 0x8880104C: jr          $ra
    {
    gpr jr_target_8880104C = ctx->r31;
    // 0x88801050: addiu       $v0, $v0, -0x1
    ctx->r2 = ADD32(ctx->r2, -0X1);
    uint32_t jr_target_vram_8880104C = U32(jr_target_8880104C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[119];
    uint32_t jr_section_offset = jr_target_vram_8880104C - jr_section_base;
    if (jr_section_base != 0x88800000u && jr_section_offset < 0x000267A0u) {
    jr_target_vram_8880104C = 0x88800000u + jr_section_offset;
    }
    }
    if (jr_target_vram_8880104C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8880104C);
        return;
    }
    return;
    }
    // 0x88801050: addiu       $v0, $v0, -0x1
    ctx->r2 = ADD32(ctx->r2, -0X1);
;}
RECOMP_FUNC void func_84307A14(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x84307A38u: goto L_84307A38;
        case 0x84307A40u: goto L_84307A40;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_84307A14:
    // 0x84307A14: lui         $t6, 0x800B
    ctx->r14 = S32(U32(0X800B) << 16);
    // 0x84307A18: lb          $t6, -0x1AC0($t6)
    ctx->r14 = MEM_B(ctx->r14, -0X1AC0);
    // 0x84307A1C: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x84307A20: addiu       $at, $zero, 0x10
    ctx->r1 = ADD32(0, 0X10);
    // 0x84307A24: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x84307A28: beq         $t6, $at, L_84307A40
    if (ctx->r14 == ctx->r1) {
        // 0x84307A2C: sw          $a1, 0x1C($sp)
        MEM_W(0X1C, ctx->r29) = ctx->r5;
            goto L_84307A40;
    }
    // 0x84307A2C: sw          $a1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r5;
    // 0x84307A30: jal         0x843079C4
    ctx->r31 = 0x84307A38u;
    // 0x84307A34: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_843079C4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84307A38u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84307A38;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84307A38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84307A38;
            case 0x84307A40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84307A40;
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
    // 0x84307A34: nop

    after_0:
L_84307A38:
    // 0x84307A38: jal         0x843079C4
    ctx->r31 = 0x84307A40u;
    // 0x84307A3C: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_843079C4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84307A40u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84307A40;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84307A38u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84307A38;
            case 0x84307A40u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84307A40;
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
    // 0x84307A3C: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    after_1:
L_84307A40:
    // 0x84307A40: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x84307A44: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x84307A48: jr          $ra
    {
    gpr jr_target_84307A48 = ctx->r31;
    // 0x84307A4C: nop

    uint32_t jr_target_vram_84307A48 = U32(jr_target_84307A48);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_84307A48 - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_84307A48 = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_84307A48) {
    case 0x84307A38u: goto L_84307A38;
    case 0x84307A40u: goto L_84307A40;
    default: break;
    }
    if (jr_target_vram_84307A48 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_84307A48);
        return;
    }
    return;
    }
    // 0x84307A4C: nop

;}
RECOMP_FUNC void func_80028A74(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x80028A90u: goto L_80028A90;
        case 0x80028AA4u: goto L_80028AA4;
        case 0x80028AC8u: goto L_80028AC8;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_80028A74:
    // 0x80028A74: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x80028A78: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x80028A7C: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x80028A80: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80028A84: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    // 0x80028A88: jal         0x8002873C
    ctx->r31 = 0x80028A90u;
    // 0x80028A8C: addiu       $a1, $zero, 0x3880
    ctx->r5 = ADD32(0, 0X3880);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8002873C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80028A90u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80028A90;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80028A90u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80028A90;
            case 0x80028AA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80028AA4;
            case 0x80028AC8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80028AC8;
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
    // 0x80028A8C: addiu       $a1, $zero, 0x3880
    ctx->r5 = ADD32(0, 0X3880);
    after_0:
L_80028A90:
    // 0x80028A90: beq         $v0, $zero, L_80028AE8
    if (ctx->r2 == 0) {
        // 0x80028A94: or          $s0, $zero, $zero
        ctx->r16 = 0 | 0;
            goto L_80028AE8;
    }
    // 0x80028A94: or          $s0, $zero, $zero
    ctx->r16 = 0 | 0;
    // 0x80028A98: addiu       $a0, $zero, 0x11
    ctx->r4 = ADD32(0, 0X11);
L_80028A9C:
    // 0x80028A9C: jal         0x80025F50
    ctx->r31 = 0x80028AA4u;
    // 0x80028AA0: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80025F50(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80028AA4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80028AA4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80028A90u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80028A90;
            case 0x80028AA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80028AA4;
            case 0x80028AC8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80028AC8;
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
    // 0x80028AA0: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_1:
L_80028AA4:
    // 0x80028AA4: addiu       $s0, $s0, 0x1
    ctx->r16 = ADD32(ctx->r16, 0X1);
    // 0x80028AA8: slti        $at, $s0, 0xC
    ctx->r1 = SIGNED(ctx->r16) < 0XC ? 1 : 0;
    // 0x80028AAC: bnel        $at, $zero, L_80028A9C
    if (ctx->r1 != 0) {
        // 0x80028AB0: addiu       $a0, $zero, 0x11
        ctx->r4 = ADD32(0, 0X11);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x80028AACu)
            goto L_80028A9C;
    }
    goto skip_0;
    // 0x80028AB0: addiu       $a0, $zero, 0x11
    ctx->r4 = ADD32(0, 0X11);
    skip_0:
    // 0x80028AB4: or          $s0, $zero, $zero
    ctx->r16 = 0 | 0;
    // 0x80028AB8: addiu       $s1, $zero, 0x4
    ctx->r17 = ADD32(0, 0X4);
    // 0x80028ABC: addiu       $a0, $zero, 0x12
    ctx->r4 = ADD32(0, 0X12);
L_80028AC0:
    // 0x80028AC0: jal         0x80025F50
    ctx->r31 = 0x80028AC8u;
    // 0x80028AC4: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80025F50(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80028AC8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80028AC8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80028A90u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80028A90;
            case 0x80028AA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80028AA4;
            case 0x80028AC8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80028AC8;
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
    // 0x80028AC4: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    after_2:
L_80028AC8:
    // 0x80028AC8: addiu       $s0, $s0, 0x1
    ctx->r16 = ADD32(ctx->r16, 0X1);
    // 0x80028ACC: bnel        $s0, $s1, L_80028AC0
    if (ctx->r16 != ctx->r17) {
        // 0x80028AD0: addiu       $a0, $zero, 0x12
        ctx->r4 = ADD32(0, 0X12);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x80028ACCu)
            goto L_80028AC0;
    }
    goto skip_1;
    // 0x80028AD0: addiu       $a0, $zero, 0x12
    ctx->r4 = ADD32(0, 0X12);
    skip_1:
    // 0x80028AD4: lui         $v0, 0x800B
    ctx->r2 = S32(U32(0X800B) << 16);
    // 0x80028AD8: addiu       $v0, $v0, -0x1B18
    ctx->r2 = ADD32(ctx->r2, -0X1B18);
    // 0x80028ADC: lw          $t6, 0x24($v0)
    ctx->r14 = MEM_W(ctx->r2, 0X24);
    // 0x80028AE0: ori         $t7, $t6, 0x1
    ctx->r15 = ctx->r14 | 0X1;
    // 0x80028AE4: sw          $t7, 0x24($v0)
    MEM_W(0X24, ctx->r2) = ctx->r15;
L_80028AE8:
    // 0x80028AE8: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x80028AEC: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80028AF0: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80028AF4: jr          $ra
    {
    gpr jr_target_80028AF4 = ctx->r31;
    // 0x80028AF8: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    uint32_t jr_target_vram_80028AF4 = U32(jr_target_80028AF4);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80028AF4 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80028AF4 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80028AF4) {
    case 0x80028A90u: goto L_80028A90;
    case 0x80028A9Cu: goto L_80028A9C;
    case 0x80028AA4u: goto L_80028AA4;
    case 0x80028AC0u: goto L_80028AC0;
    case 0x80028AC8u: goto L_80028AC8;
    case 0x80028AE8u: goto L_80028AE8;
    default: break;
    }
    if (jr_target_vram_80028AF4 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80028AF4);
        return;
    }
    return;
    }
    // 0x80028AF8: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
;}
RECOMP_FUNC void func_8000B430(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8000B444u: goto L_8000B444;
        case 0x8000B45Cu: goto L_8000B45C;
        case 0x8000B470u: goto L_8000B470;
        case 0x8000B484u: goto L_8000B484;
        case 0x8000B490u: goto L_8000B490;
        case 0x8000B4A4u: goto L_8000B4A4;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8000B430:
    // 0x8000B430: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x8000B434: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x8000B438: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x8000B43C: jal         0x8005BD00
    ctx->r31 = 0x8000B444u;
    // 0x8000B440: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005BD00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8000B444u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8000B444;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8000B444u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B444;
            case 0x8000B45Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B45C;
            case 0x8000B470u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B470;
            case 0x8000B484u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B484;
            case 0x8000B490u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B490;
            case 0x8000B4A4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B4A4;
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
    // 0x8000B440: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    after_0:
L_8000B444:
    // 0x8000B444: sw          $v0, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r2;
    // 0x8000B448: or          $a1, $s0, $zero
    ctx->r5 = ctx->r16 | 0;
    // 0x8000B44C: sra         $a0, $s0, 31
    ctx->r4 = S32(SIGNED(ctx->r16) >> 31);
    // 0x8000B450: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    // 0x8000B454: jal         0x80057578
    ctx->r31 = 0x8000B45Cu;
    // 0x8000B458: addiu       $a3, $zero, 0x3E8
    ctx->r7 = ADD32(0, 0X3E8);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80057578)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8000B45Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8000B45C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8000B444u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B444;
            case 0x8000B45Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B45C;
            case 0x8000B470u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B470;
            case 0x8000B484u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B484;
            case 0x8000B490u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B490;
            case 0x8000B4A4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B4A4;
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
    // 0x8000B458: addiu       $a3, $zero, 0x3E8
    ctx->r7 = ADD32(0, 0X3E8);
    after_1:
L_8000B45C:
    // 0x8000B45C: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x8000B460: or          $a1, $v1, $zero
    ctx->r5 = ctx->r3 | 0;
    // 0x8000B464: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    // 0x8000B468: jal         0x80057578
    ctx->r31 = 0x8000B470u;
    // 0x8000B46C: addiu       $a3, $zero, 0xBB8
    ctx->r7 = ADD32(0, 0XBB8);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80057578)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8000B470u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8000B470;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8000B444u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B444;
            case 0x8000B45Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B45C;
            case 0x8000B470u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B470;
            case 0x8000B484u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B484;
            case 0x8000B490u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B490;
            case 0x8000B4A4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B4A4;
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
    // 0x8000B46C: addiu       $a3, $zero, 0xBB8
    ctx->r7 = ADD32(0, 0XBB8);
    after_2:
L_8000B470:
    // 0x8000B470: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x8000B474: or          $a1, $v1, $zero
    ctx->r5 = ctx->r3 | 0;
    // 0x8000B478: addiu       $a2, $zero, 0x0
    ctx->r6 = ADD32(0, 0X0);
    // 0x8000B47C: jal         0x80057478
    ctx->r31 = 0x8000B484u;
    // 0x8000B480: addiu       $a3, $zero, 0x40
    ctx->r7 = ADD32(0, 0X40);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80057478)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8000B484u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8000B484;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8000B444u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B444;
            case 0x8000B45Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B45C;
            case 0x8000B470u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B470;
            case 0x8000B484u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B484;
            case 0x8000B490u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B490;
            case 0x8000B4A4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B4A4;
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
    // 0x8000B480: addiu       $a3, $zero, 0x40
    ctx->r7 = ADD32(0, 0X40);
    after_3:
L_8000B484:
    // 0x8000B484: lw          $t6, 0x24($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X24);
    // 0x8000B488: jal         0x8005BD00
    ctx->r31 = 0x8000B490u;
    // 0x8000B48C: addu        $s0, $v1, $t6
    ctx->r16 = ADD32(ctx->r3, ctx->r14);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005BD00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8000B490u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8000B490;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8000B444u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B444;
            case 0x8000B45Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B45C;
            case 0x8000B470u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B470;
            case 0x8000B484u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B484;
            case 0x8000B490u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B490;
            case 0x8000B4A4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B4A4;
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
    // 0x8000B48C: addu        $s0, $v1, $t6
    ctx->r16 = ADD32(ctx->r3, ctx->r14);
    after_4:
L_8000B490:
    // 0x8000B490: sltu        $at, $v0, $s0
    ctx->r1 = ctx->r2 < ctx->r16 ? 1 : 0;
    // 0x8000B494: beql        $at, $zero, L_8000B4B4
    if (ctx->r1 == 0) {
        // 0x8000B498: lw          $ra, 0x1C($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X1C);
            goto L_8000B4B4;
    }
    goto skip_0;
    // 0x8000B498: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    skip_0:
L_8000B49C:
    // 0x8000B49C: jal         0x8005BD00
    ctx->r31 = 0x8000B4A4u;
    // 0x8000B4A0: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005BD00)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8000B4A4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8000B4A4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8000B444u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B444;
            case 0x8000B45Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B45C;
            case 0x8000B470u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B470;
            case 0x8000B484u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B484;
            case 0x8000B490u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B490;
            case 0x8000B4A4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8000B4A4;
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
    // 0x8000B4A0: nop

    after_5:
L_8000B4A4:
    // 0x8000B4A4: sltu        $at, $v0, $s0
    ctx->r1 = ctx->r2 < ctx->r16 ? 1 : 0;
    // 0x8000B4A8: bne         $at, $zero, L_8000B49C
    if (ctx->r1 != 0) {
        // 0x8000B4AC: nop
    
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8000B4A8u)
            goto L_8000B49C;
    }
    // 0x8000B4AC: nop

    // 0x8000B4B0: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
L_8000B4B4:
    // 0x8000B4B4: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x8000B4B8: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x8000B4BC: jr          $ra
    {
    gpr jr_target_8000B4BC = ctx->r31;
    // 0x8000B4C0: nop

    uint32_t jr_target_vram_8000B4BC = U32(jr_target_8000B4BC);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8000B4BC - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8000B4BC = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8000B4BC) {
    case 0x8000B444u: goto L_8000B444;
    case 0x8000B45Cu: goto L_8000B45C;
    case 0x8000B470u: goto L_8000B470;
    case 0x8000B484u: goto L_8000B484;
    case 0x8000B490u: goto L_8000B490;
    case 0x8000B49Cu: goto L_8000B49C;
    case 0x8000B4A4u: goto L_8000B4A4;
    case 0x8000B4B4u: goto L_8000B4B4;
    default: break;
    }
    if (jr_target_vram_8000B4BC != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8000B4BC);
        return;
    }
    return;
    }
    // 0x8000B4C0: nop

;}
RECOMP_FUNC void func_868004F4(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x86800564u: goto L_86800564;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_868004F4:
    // 0x868004F4: addiu       $sp, $sp, -0x38
    ctx->r29 = ADD32(ctx->r29, -0X38);
    // 0x868004F8: sw          $s4, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r20;
    // 0x868004FC: sw          $s3, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r19;
    // 0x86800500: sw          $s2, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r18;
    // 0x86800504: sw          $s1, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r17;
    // 0x86800508: sw          $s5, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r21;
    // 0x8680050C: sw          $s0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r16;
    // 0x86800510: lui         $s4, 0x800A
    ctx->r20 = S32(U32(0X800A) << 16);
    // 0x86800514: lui         $s1, 0x8680
    ctx->r17 = S32(U32(RELOC_HI16(63, 0X7558)) << 16);
    // 0x86800518: lui         $s2, 0x8680
    ctx->r18 = S32(U32(RELOC_HI16(63, 0X6D78)) << 16);
    // 0x8680051C: lui         $s3, 0x8680
    ctx->r19 = S32(U32(RELOC_HI16(63, 0X6D80)) << 16);
    // 0x86800520: sw          $ra, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r31;
    // 0x86800524: lw          $s4, 0x7420($s4)
    ctx->r20 = MEM_W(ctx->r20, 0X7420);
    // 0x86800528: addiu       $s3, $s3, 0x6D80
    ctx->r19 = ADD32(ctx->r19, (int16_t)RELOC_LO16(63, 0X6D80));
    // 0x8680052C: addiu       $s2, $s2, 0x6D78
    ctx->r18 = ADD32(ctx->r18, (int16_t)RELOC_LO16(63, 0X6D78));
    // 0x86800530: addiu       $s1, $s1, 0x7558
    ctx->r17 = ADD32(ctx->r17, (int16_t)RELOC_LO16(63, 0X7558));
    // 0x86800534: or          $s0, $zero, $zero
    ctx->r16 = 0 | 0;
    // 0x86800538: addiu       $s5, $zero, 0x4
    ctx->r21 = ADD32(0, 0X4);
L_8680053C:
    // 0x8680053C: lh          $t6, 0x2A($s1)
    ctx->r14 = MEM_H(ctx->r17, 0X2A);
    // 0x86800540: or          $a0, $s4, $zero
    ctx->r4 = ctx->r20 | 0;
    // 0x86800544: bgez        $s0, L_86800554
    if (SIGNED(ctx->r16) >= 0) {
        // 0x86800548: sra         $a1, $s0, 1
        ctx->r5 = S32(SIGNED(ctx->r16) >> 1);
            goto L_86800554;
    }
    // 0x86800548: sra         $a1, $s0, 1
    ctx->r5 = S32(SIGNED(ctx->r16) >> 1);
    // 0x8680054C: addiu       $at, $s0, 0x1
    ctx->r1 = ADD32(ctx->r16, 0X1);
    // 0x86800550: sra         $a1, $at, 1
    ctx->r5 = S32(SIGNED(ctx->r1) >> 1);
L_86800554:
    // 0x86800554: lh          $a2, 0x0($s2)
    ctx->r6 = MEM_H(ctx->r18, 0X0);
    // 0x86800558: lh          $a3, 0x0($s3)
    ctx->r7 = MEM_H(ctx->r19, 0X0);
    // 0x8680055C: jal         0x868001A8
    ctx->r31 = 0x86800564u;
    // 0x86800560: sw          $t6, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r14;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_868001A8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x86800564u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_86800564;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x86800564u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86800564;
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
    // 0x86800560: sw          $t6, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r14;
    after_0:
L_86800564:
    // 0x86800564: addiu       $s0, $s0, 0x1
    ctx->r16 = ADD32(ctx->r16, 0X1);
    // 0x86800568: addiu       $s2, $s2, 0x2
    ctx->r18 = ADD32(ctx->r18, 0X2);
    // 0x8680056C: addiu       $s3, $s3, 0x2
    ctx->r19 = ADD32(ctx->r19, 0X2);
    // 0x86800570: addiu       $s1, $s1, 0x3B8
    ctx->r17 = ADD32(ctx->r17, 0X3B8);
    // 0x86800574: bne         $s0, $s5, L_8680053C
    if (ctx->r16 != ctx->r21) {
        // 0x86800578: or          $s4, $v0, $zero
        ctx->r20 = ctx->r2 | 0;
        RECOMP_LOOP_CHECKPOINT_VRAM(0x86800574u)
            goto L_8680053C;
    }
    // 0x86800578: or          $s4, $v0, $zero
    ctx->r20 = ctx->r2 | 0;
    // 0x8680057C: lw          $ra, 0x34($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X34);
    // 0x86800580: lui         $at, 0x800A
    ctx->r1 = S32(U32(0X800A) << 16);
    // 0x86800584: lw          $s0, 0x1C($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X1C);
    // 0x86800588: lw          $s1, 0x20($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X20);
    // 0x8680058C: lw          $s2, 0x24($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X24);
    // 0x86800590: lw          $s3, 0x28($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X28);
    // 0x86800594: lw          $s4, 0x2C($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X2C);
    // 0x86800598: lw          $s5, 0x30($sp)
    ctx->r21 = MEM_W(ctx->r29, 0X30);
    // 0x8680059C: sw          $v0, 0x7420($at)
    MEM_W(0X7420, ctx->r1) = ctx->r2;
    // 0x868005A0: jr          $ra
    {
    gpr jr_target_868005A0 = ctx->r31;
    // 0x868005A4: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
    uint32_t jr_target_vram_868005A0 = U32(jr_target_868005A0);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[63];
    uint32_t jr_section_offset = jr_target_vram_868005A0 - jr_section_base;
    if (jr_section_base != 0x86800000u && jr_section_offset < 0x00007500u) {
    jr_target_vram_868005A0 = 0x86800000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_868005A0) {
    case 0x8680053Cu: goto L_8680053C;
    case 0x86800554u: goto L_86800554;
    case 0x86800564u: goto L_86800564;
    default: break;
    }
    if (jr_target_vram_868005A0 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_868005A0);
        return;
    }
    return;
    }
    // 0x868005A4: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
;}
RECOMP_FUNC void func_825042A4(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8250433Cu: goto L_8250433C;
        case 0x82504358u: goto L_82504358;
        case 0x82504360u: goto L_82504360;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_825042A4:
    // 0x825042A4: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x825042A8: lui         $a1, 0x8781
    ctx->r5 = S32(U32(RELOC_HI16(14, 0XFA30)) << 16);
    // 0x825042AC: lui         $t0, 0x8251
    ctx->r8 = S32(U32(RELOC_HI16(167, 0X8B00)) << 16);
    // 0x825042B0: lui         $a2, 0x8781
    ctx->r6 = S32(U32(RELOC_HI16(14, 0XFA68)) << 16);
    // 0x825042B4: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x825042B8: addiu       $a2, $a2, -0x598
    ctx->r6 = ADD32(ctx->r6, (int16_t)RELOC_LO16(14, 0XFA68));
    // 0x825042BC: addiu       $t0, $t0, -0x7500
    ctx->r8 = ADD32(ctx->r8, (int16_t)RELOC_LO16(167, 0X8B00));
    // 0x825042C0: addiu       $a1, $a1, -0x5D0
    ctx->r5 = ADD32(ctx->r5, (int16_t)RELOC_LO16(14, 0XFA30));
    // 0x825042C4: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x825042C8: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    // 0x825042CC: addiu       $t3, $zero, 0x2
    ctx->r11 = ADD32(0, 0X2);
    // 0x825042D0: addiu       $t2, $zero, 0x1
    ctx->r10 = ADD32(0, 0X1);
    // 0x825042D4: addiu       $t1, $zero, 0xC
    ctx->r9 = ADD32(0, 0XC);
    // 0x825042D8: addiu       $a3, $zero, 0x4
    ctx->r7 = ADD32(0, 0X4);
L_825042DC:
    // 0x825042DC: lh          $t6, 0x0($a1)
    ctx->r14 = MEM_H(ctx->r5, 0X0);
    // 0x825042E0: addiu       $a1, $a1, 0x2
    ctx->r5 = ADD32(ctx->r5, 0X2);
    // 0x825042E4: bnel        $t6, $zero, L_82504324
    if (ctx->r14 != 0) {
        // 0x825042E8: addiu       $v1, $v1, 0x1
        ctx->r3 = ADD32(ctx->r3, 0X1);
            goto L_82504324;
    }
    goto skip_0;
    // 0x825042E8: addiu       $v1, $v1, 0x1
    ctx->r3 = ADD32(ctx->r3, 0X1);
    skip_0:
    // 0x825042EC: multu       $v1, $t1
    result = U64(U32(ctx->r3)) * U64(U32(ctx->r9)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x825042F0: addu        $t4, $a2, $a0
    ctx->r12 = ADD32(ctx->r6, ctx->r4);
    // 0x825042F4: mflo        $t7
    ctx->r15 = lo;
    // 0x825042F8: addu        $t8, $t0, $t7
    ctx->r24 = ADD32(ctx->r8, ctx->r15);
    // 0x825042FC: lhu         $v0, 0x2($t8)
    ctx->r2 = MEM_HU(ctx->r24, 0X2);
    // 0x82504300: andi        $t9, $v0, 0x20
    ctx->r25 = ctx->r2 & 0X20;
    // 0x82504304: beq         $t9, $zero, L_82504314
    if (ctx->r25 == 0) {
        // 0x82504308: andi        $t5, $v0, 0x10
        ctx->r13 = ctx->r2 & 0X10;
            goto L_82504314;
    }
    // 0x82504308: andi        $t5, $v0, 0x10
    ctx->r13 = ctx->r2 & 0X10;
    // 0x8250430C: b           L_82504320
    // 0x82504310: sh          $t2, 0x0($t4)
        MEM_H(0X0, ctx->r12) = ctx->r10;
            goto L_82504320;
    // 0x82504310: sh          $t2, 0x0($t4)
    MEM_H(0X0, ctx->r12) = ctx->r10;
L_82504314:
    // 0x82504314: beq         $t5, $zero, L_82504320
    if (ctx->r13 == 0) {
        // 0x82504318: addu        $t6, $a2, $a0
        ctx->r14 = ADD32(ctx->r6, ctx->r4);
            goto L_82504320;
    }
    // 0x82504318: addu        $t6, $a2, $a0
    ctx->r14 = ADD32(ctx->r6, ctx->r4);
    // 0x8250431C: sh          $t3, 0x0($t6)
    MEM_H(0X0, ctx->r14) = ctx->r11;
L_82504320:
    // 0x82504320: addiu       $v1, $v1, 0x1
    ctx->r3 = ADD32(ctx->r3, 0X1);
L_82504324:
    // 0x82504324: bne         $v1, $a3, L_825042DC
    if (ctx->r3 != ctx->r7) {
        // 0x82504328: addiu       $a0, $a0, 0x2
        ctx->r4 = ADD32(ctx->r4, 0X2);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x82504324u)
            goto L_825042DC;
    }
    // 0x82504328: addiu       $a0, $a0, 0x2
    ctx->r4 = ADD32(ctx->r4, 0X2);
    // 0x8250432C: lui         $a0, 0x8251
    ctx->r4 = S32(U32(RELOC_HI16(167, 0XA250)) << 16);
    // 0x82504330: lw          $a0, -0x5DB0($a0)
    ctx->r4 = MEM_W(ctx->r4, (int16_t)RELOC_LO16(167, 0XA250));
    // 0x82504334: jal         0x82501D70
    ctx->r31 = 0x8250433Cu;
    // 0x82504338: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_82501D70(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8250433Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8250433C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8250433Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8250433C;
            case 0x82504358u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_82504358;
            case 0x82504360u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_82504360;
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
    // 0x82504338: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
    after_0:
L_8250433C:
    // 0x8250433C: slti        $at, $v0, 0x3
    ctx->r1 = SIGNED(ctx->r2) < 0X3 ? 1 : 0;
    // 0x82504340: bne         $at, $zero, L_82504360
    if (ctx->r1 != 0) {
        // 0x82504344: addiu       $t7, $zero, 0x7
        ctx->r15 = ADD32(0, 0X7);
            goto L_82504360;
    }
    // 0x82504344: addiu       $t7, $zero, 0x7
    ctx->r15 = ADD32(0, 0X7);
    // 0x82504348: lui         $at, 0x8251
    ctx->r1 = S32(U32(RELOC_HI16(167, 0XA26C)) << 16);
    // 0x8250434C: sh          $t7, -0x5D94($at)
    MEM_H((int16_t)RELOC_LO16(167, 0XA26C), ctx->r1) = ctx->r15;
    // 0x82504350: jal         0x80007990
    ctx->r31 = 0x82504358u;
    // 0x82504354: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80007990(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x82504358u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_82504358;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8250433Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8250433C;
            case 0x82504358u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_82504358;
            case 0x82504360u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_82504360;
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
    // 0x82504354: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    after_1:
L_82504358:
    // 0x82504358: jal         0x80006CB4
    ctx->r31 = 0x82504360u;
    // 0x8250435C: addiu       $a0, $zero, 0xA
    ctx->r4 = ADD32(0, 0XA);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80006CB4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x82504360u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_82504360;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8250433Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8250433C;
            case 0x82504358u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_82504358;
            case 0x82504360u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_82504360;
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
    // 0x8250435C: addiu       $a0, $zero, 0xA
    ctx->r4 = ADD32(0, 0XA);
    after_2:
L_82504360:
    // 0x82504360: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x82504364: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x82504368: jr          $ra
    {
    gpr jr_target_82504368 = ctx->r31;
    // 0x8250436C: nop

    uint32_t jr_target_vram_82504368 = U32(jr_target_82504368);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[167];
    uint32_t jr_section_offset = jr_target_vram_82504368 - jr_section_base;
    if (jr_section_base != 0x82500000u && jr_section_offset < 0x00008AF0u) {
    jr_target_vram_82504368 = 0x82500000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_82504368) {
    case 0x825042DCu: goto L_825042DC;
    case 0x82504314u: goto L_82504314;
    case 0x82504320u: goto L_82504320;
    case 0x82504324u: goto L_82504324;
    case 0x8250433Cu: goto L_8250433C;
    case 0x82504358u: goto L_82504358;
    case 0x82504360u: goto L_82504360;
    default: break;
    }
    if (jr_target_vram_82504368 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_82504368);
        return;
    }
    return;
    }
    // 0x8250436C: nop

;}
RECOMP_FUNC void func_81401224(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x81401258u: goto L_81401258;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_81401224:
    // 0x81401224: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x81401228: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    // 0x8140122C: sw          $a1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r5;
    // 0x81401230: sw          $a3, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r7;
    // 0x81401234: lwc1        $f4, 0x24($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X24);
    // 0x81401238: lwc1        $f10, 0x1C($sp)
    ctx->f10.u32l = MEM_W(ctx->r29, 0X1C);
    // 0x8140123C: lwc1        $f6, 0x18($sp)
    ctx->f6.u32l = MEM_W(ctx->r29, 0X18);
    // 0x81401240: lwc1        $f8, 0x28($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X28);
    // 0x81401244: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x81401248: sw          $a2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r6;
    // 0x8140124C: sub.s       $f12, $f4, $f6
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f12.fl = ctx->f4.fl - ctx->f6.fl;
    // 0x81401250: jal         0x8000A360
    ctx->r31 = 0x81401258u;
    // 0x81401254: sub.s       $f14, $f8, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = ctx->f8.fl - ctx->f10.fl;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    MathUtil_Atan2s(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x81401258u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_81401258;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x81401258u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_81401258;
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
    // 0x81401254: sub.s       $f14, $f8, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f14.fl = ctx->f8.fl - ctx->f10.fl;
    after_0:
L_81401258:
    // 0x81401258: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8140125C: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x81401260: jr          $ra
    {
    gpr jr_target_81401260 = ctx->r31;
    // 0x81401264: nop

    uint32_t jr_target_vram_81401260 = U32(jr_target_81401260);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[147];
    uint32_t jr_section_offset = jr_target_vram_81401260 - jr_section_base;
    if (jr_section_base != 0x81400000u && jr_section_offset < 0x0000E620u) {
    jr_target_vram_81401260 = 0x81400000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_81401260) {
    case 0x81401258u: goto L_81401258;
    default: break;
    }
    if (jr_target_vram_81401260 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_81401260);
        return;
    }
    return;
    }
    // 0x81401264: nop

;}
RECOMP_FUNC void func_8430A558(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8430A558:
    // 0x8430A558: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8430A55C: sw          $a2, 0x8($sp)
    MEM_W(0X8, ctx->r29) = ctx->r6;
    // 0x8430A560: lh          $t6, 0x20($a0)
    ctx->r14 = MEM_H(ctx->r4, 0X20);
    // 0x8430A564: sll         $a1, $a1, 16
    ctx->r5 = S32(ctx->r5 << 16);
    // 0x8430A568: sra         $a1, $a1, 16
    ctx->r5 = S32(SIGNED(ctx->r5) >> 16);
    // 0x8430A56C: sll         $a2, $a2, 16
    ctx->r6 = S32(ctx->r6 << 16);
    // 0x8430A570: subu        $t7, $t6, $a1
    ctx->r15 = SUB32(ctx->r14, ctx->r5);
    // 0x8430A574: sra         $a2, $a2, 16
    ctx->r6 = S32(SIGNED(ctx->r6) >> 16);
    // 0x8430A578: blez        $a1, L_8430A5A4
    if (SIGNED(ctx->r5) <= 0) {
        // 0x8430A57C: sh          $t7, 0x20($a0)
        MEM_H(0X20, ctx->r4) = ctx->r15;
            goto L_8430A5A4;
    }
    // 0x8430A57C: sh          $t7, 0x20($a0)
    MEM_H(0X20, ctx->r4) = ctx->r15;
    // 0x8430A580: lh          $v0, 0x20($a0)
    ctx->r2 = MEM_H(ctx->r4, 0X20);
    // 0x8430A584: subu        $t8, $a2, $a1
    ctx->r24 = SUB32(ctx->r6, ctx->r5);
    // 0x8430A588: slt         $at, $a2, $v0
    ctx->r1 = SIGNED(ctx->r6) < SIGNED(ctx->r2) ? 1 : 0;
    // 0x8430A58C: bne         $at, $zero, L_8430A5C8
    if (ctx->r1 != 0) {
        // 0x8430A590: slt         $at, $t8, $v0
        ctx->r1 = SIGNED(ctx->r24) < SIGNED(ctx->r2) ? 1 : 0;
            goto L_8430A5C8;
    }
    // 0x8430A590: slt         $at, $t8, $v0
    ctx->r1 = SIGNED(ctx->r24) < SIGNED(ctx->r2) ? 1 : 0;
    // 0x8430A594: beql        $at, $zero, L_8430A5CC
    if (ctx->r1 == 0) {
        // 0x8430A598: or          $v0, $zero, $zero
        ctx->r2 = 0 | 0;
            goto L_8430A5CC;
    }
    goto skip_0;
    // 0x8430A598: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    skip_0:
    // 0x8430A59C: jr          $ra
    {
    gpr jr_target_8430A59C = ctx->r31;
    // 0x8430A5A0: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    uint32_t jr_target_vram_8430A59C = U32(jr_target_8430A59C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_8430A59C - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_8430A59C = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8430A59C) {
    case 0x8430A5A4u: goto L_8430A5A4;
    case 0x8430A5C8u: goto L_8430A5C8;
    case 0x8430A5CCu: goto L_8430A5CC;
    default: break;
    }
    if (jr_target_vram_8430A59C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8430A59C);
        return;
    }
    return;
    }
    // 0x8430A5A0: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_8430A5A4:
    // 0x8430A5A4: lh          $v0, 0x20($a0)
    ctx->r2 = MEM_H(ctx->r4, 0X20);
    // 0x8430A5A8: subu        $t9, $a2, $a1
    ctx->r25 = SUB32(ctx->r6, ctx->r5);
    // 0x8430A5AC: slt         $at, $v0, $a2
    ctx->r1 = SIGNED(ctx->r2) < SIGNED(ctx->r6) ? 1 : 0;
    // 0x8430A5B0: bne         $at, $zero, L_8430A5C8
    if (ctx->r1 != 0) {
        // 0x8430A5B4: slt         $at, $v0, $t9
        ctx->r1 = SIGNED(ctx->r2) < SIGNED(ctx->r25) ? 1 : 0;
            goto L_8430A5C8;
    }
    // 0x8430A5B4: slt         $at, $v0, $t9
    ctx->r1 = SIGNED(ctx->r2) < SIGNED(ctx->r25) ? 1 : 0;
    // 0x8430A5B8: beql        $at, $zero, L_8430A5CC
    if (ctx->r1 == 0) {
        // 0x8430A5BC: or          $v0, $zero, $zero
        ctx->r2 = 0 | 0;
            goto L_8430A5CC;
    }
    goto skip_1;
    // 0x8430A5BC: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    skip_1:
    // 0x8430A5C0: jr          $ra
    {
    gpr jr_target_8430A5C0 = ctx->r31;
    // 0x8430A5C4: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    uint32_t jr_target_vram_8430A5C0 = U32(jr_target_8430A5C0);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_8430A5C0 - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_8430A5C0 = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8430A5C0) {
    case 0x8430A5A4u: goto L_8430A5A4;
    case 0x8430A5C8u: goto L_8430A5C8;
    case 0x8430A5CCu: goto L_8430A5CC;
    default: break;
    }
    if (jr_target_vram_8430A5C0 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8430A5C0);
        return;
    }
    return;
    }
    // 0x8430A5C4: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_8430A5C8:
    // 0x8430A5C8: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8430A5CC:
    // 0x8430A5CC: jr          $ra
    {
    gpr jr_target_8430A5CC = ctx->r31;
    // 0x8430A5D0: nop

    uint32_t jr_target_vram_8430A5CC = U32(jr_target_8430A5CC);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_8430A5CC - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_8430A5CC = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8430A5CC) {
    case 0x8430A5A4u: goto L_8430A5A4;
    case 0x8430A5C8u: goto L_8430A5C8;
    case 0x8430A5CCu: goto L_8430A5CC;
    default: break;
    }
    if (jr_target_vram_8430A5CC != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8430A5CC);
        return;
    }
    return;
    }
    // 0x8430A5D0: nop

;}
RECOMP_FUNC void func_843020F4(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x84302104u: goto L_84302104;
        case 0x84302118u: goto L_84302118;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_843020F4:
    // 0x843020F4: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x843020F8: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x843020FC: jal         0x8430808C
    ctx->r31 = 0x84302104u;
    // 0x84302100: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8430808C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84302104u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84302104;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84302104u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84302104;
            case 0x84302118u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84302118;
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
    // 0x84302100: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    after_0:
L_84302104:
    // 0x84302104: lw          $t6, 0x18($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X18);
    // 0x84302108: sll         $a1, $v0, 16
    ctx->r5 = S32(ctx->r2 << 16);
    // 0x8430210C: sra         $a1, $a1, 16
    ctx->r5 = S32(SIGNED(ctx->r5) >> 16);
    // 0x84302110: jal         0x8432C958
    ctx->r31 = 0x84302118u;
    // 0x84302114: lw          $a0, 0x720($t6)
    ctx->r4 = MEM_W(ctx->r14, 0X720);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8432C958(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84302118u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84302118;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84302104u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84302104;
            case 0x84302118u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84302118;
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
    // 0x84302114: lw          $a0, 0x720($t6)
    ctx->r4 = MEM_W(ctx->r14, 0X720);
    after_1:
L_84302118:
    // 0x84302118: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8430211C: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x84302120: jr          $ra
    {
    gpr jr_target_84302120 = ctx->r31;
    // 0x84302124: nop

    uint32_t jr_target_vram_84302120 = U32(jr_target_84302120);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_84302120 - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_84302120 = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_84302120) {
    case 0x84302104u: goto L_84302104;
    case 0x84302118u: goto L_84302118;
    default: break;
    }
    if (jr_target_vram_84302120 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_84302120);
        return;
    }
    return;
    }
    // 0x84302124: nop

;}
RECOMP_FUNC void func_8003D32C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8003D37Cu: goto L_8003D37C;
        case 0x8003D388u: goto L_8003D388;
        case 0x8003D3ECu: goto L_8003D3EC;
        case 0x8003D43Cu: goto L_8003D43C;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8003D32C:
    // 0x8003D32C: lui         $t0, 0x8007
    ctx->r8 = S32(U32(0X8007) << 16);
    // 0x8003D330: addiu       $t0, $t0, 0x7D9C
    ctx->r8 = ADD32(ctx->r8, 0X7D9C);
    // 0x8003D334: lbu         $v0, 0x0($t0)
    ctx->r2 = MEM_BU(ctx->r8, 0X0);
    // 0x8003D338: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x8003D33C: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8003D340: addiu       $t6, $v0, -0x1
    ctx->r14 = ADD32(ctx->r2, -0X1);
    // 0x8003D344: sltiu       $at, $t6, 0x5
    ctx->r1 = ctx->r14 < 0X5 ? 1 : 0;
    // 0x8003D348: beq         $at, $zero, L_8003D484
    if (ctx->r1 == 0) {
        // 0x8003D34C: sll         $t6, $t6, 2
        ctx->r14 = S32(ctx->r14 << 2);
            goto L_8003D484;
    }
    // 0x8003D34C: sll         $t6, $t6, 2
    ctx->r14 = S32(ctx->r14 << 2);
    // 0x8003D350: lui         $at, 0x8008
    ctx->r1 = S32(U32(0X8008) << 16);
    // 0x8003D354: addu        $at, $at, $t6
    gpr jr_addend_8003D35C = ctx->r14;
    ctx->r1 = ADD32(ctx->r1, ctx->r14);
    // 0x8003D358: lw          $t6, -0x383C($at)
    ctx->r14 = ADD32(ctx->r1, -0X383C);
    // 0x8003D35C: jr          $t6
    // 0x8003D360: nop

    switch (jr_addend_8003D35C >> 2) {
        case 0: goto L_8003D364; break;
        case 1: goto L_8003D3AC; break;
        case 2: goto L_8003D3E4; break;
        case 3: goto L_8003D414; break;
        case 4: goto L_8003D470; break;
        default: switch_error(__func__, 0x8003D35C, 0x8007C7C4);
    }
    // 0x8003D360: nop

L_8003D364:
    // 0x8003D364: lui         $a0, 0x8008
    ctx->r4 = S32(U32(0X8008) << 16);
    // 0x8003D368: lw          $a0, -0x7190($a0)
    ctx->r4 = MEM_W(ctx->r4, -0X7190);
    // 0x8003D36C: addiu       $a1, $zero, 0x50
    ctx->r5 = ADD32(0, 0X50);
    // 0x8003D370: addiu       $a2, $zero, 0x18
    ctx->r6 = ADD32(0, 0X18);
    // 0x8003D374: jal         0x80039B88
    ctx->r31 = 0x8003D37Cu;
    // 0x8003D378: addiu       $a3, $zero, 0x3
    ctx->r7 = ADD32(0, 0X3);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80039B88(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8003D37Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8003D37C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8003D37Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8003D37C;
            case 0x8003D388u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8003D388;
            case 0x8003D3ECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8003D3EC;
            case 0x8003D43Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8003D43C;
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
    // 0x8003D378: addiu       $a3, $zero, 0x3
    ctx->r7 = ADD32(0, 0X3);
    after_0:
L_8003D37C:
    // 0x8003D37C: lui         $a0, 0x8007
    ctx->r4 = S32(U32(0X8007) << 16);
    // 0x8003D380: jal         0x80042AB0
    ctx->r31 = 0x8003D388u;
    // 0x8003D384: lhu         $a0, 0x7DA0($a0)
    ctx->r4 = MEM_HU(ctx->r4, 0X7DA0);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80042AB0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8003D388u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8003D388;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8003D37Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8003D37C;
            case 0x8003D388u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8003D388;
            case 0x8003D3ECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8003D3EC;
            case 0x8003D43Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8003D43C;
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
    // 0x8003D384: lhu         $a0, 0x7DA0($a0)
    ctx->r4 = MEM_HU(ctx->r4, 0X7DA0);
    after_1:
L_8003D388:
    // 0x8003D388: lui         $t0, 0x8007
    ctx->r8 = S32(U32(0X8007) << 16);
    // 0x8003D38C: addiu       $t0, $t0, 0x7D9C
    ctx->r8 = ADD32(ctx->r8, 0X7D9C);
    // 0x8003D390: lbu         $t7, 0x0($t0)
    ctx->r15 = MEM_BU(ctx->r8, 0X0);
    // 0x8003D394: lui         $t1, 0x8007
    ctx->r9 = S32(U32(0X8007) << 16);
    // 0x8003D398: addiu       $t1, $t1, 0x7DA4
    ctx->r9 = ADD32(ctx->r9, 0X7DA4);
    // 0x8003D39C: addiu       $t8, $t7, 0x1
    ctx->r24 = ADD32(ctx->r15, 0X1);
    // 0x8003D3A0: sb          $t8, 0x0($t0)
    MEM_B(0X0, ctx->r8) = ctx->r24;
    // 0x8003D3A4: b           L_8003D484
    // 0x8003D3A8: sw          $zero, 0x0($t1)
        MEM_W(0X0, ctx->r9) = 0;
            goto L_8003D484;
    // 0x8003D3A8: sw          $zero, 0x0($t1)
    MEM_W(0X0, ctx->r9) = 0;
L_8003D3AC:
    // 0x8003D3AC: lui         $t1, 0x8007
    ctx->r9 = S32(U32(0X8007) << 16);
    // 0x8003D3B0: addiu       $t1, $t1, 0x7DA4
    ctx->r9 = ADD32(ctx->r9, 0X7DA4);
    // 0x8003D3B4: lw          $t9, 0x0($t1)
    ctx->r25 = MEM_W(ctx->r9, 0X0);
    // 0x8003D3B8: addiu       $t4, $v0, 0x1
    ctx->r12 = ADD32(ctx->r2, 0X1);
    // 0x8003D3BC: addiu       $t5, $zero, 0x1
    ctx->r13 = ADD32(0, 0X1);
    // 0x8003D3C0: addiu       $t2, $t9, 0x1
    ctx->r10 = ADD32(ctx->r25, 0X1);
    // 0x8003D3C4: sltiu       $at, $t2, 0x2
    ctx->r1 = ctx->r10 < 0X2 ? 1 : 0;
    // 0x8003D3C8: bne         $at, $zero, L_8003D484
    if (ctx->r1 != 0) {
        // 0x8003D3CC: sw          $t2, 0x0($t1)
        MEM_W(0X0, ctx->r9) = ctx->r10;
            goto L_8003D484;
    }
    // 0x8003D3CC: sw          $t2, 0x0($t1)
    MEM_W(0X0, ctx->r9) = ctx->r10;
    // 0x8003D3D0: sw          $zero, 0x0($t1)
    MEM_W(0X0, ctx->r9) = 0;
    // 0x8003D3D4: sb          $t4, 0x0($t0)
    MEM_B(0X0, ctx->r8) = ctx->r12;
    // 0x8003D3D8: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x8003D3DC: b           L_8003D484
    // 0x8003D3E0: sb          $t5, -0x37DC($at)
        MEM_B(-0X37DC, ctx->r1) = ctx->r13;
            goto L_8003D484;
    // 0x8003D3E0: sb          $t5, -0x37DC($at)
    MEM_B(-0X37DC, ctx->r1) = ctx->r13;
L_8003D3E4:
    // 0x8003D3E4: jal         0x800449F8
    ctx->r31 = 0x8003D3ECu;
    // 0x8003D3E8: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_800449F8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8003D3ECu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8003D3EC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8003D37Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8003D37C;
            case 0x8003D388u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8003D388;
            case 0x8003D3ECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8003D3EC;
            case 0x8003D43Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8003D43C;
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
    // 0x8003D3E8: nop

    after_2:
L_8003D3EC:
    // 0x8003D3EC: lui         $t0, 0x8007
    ctx->r8 = S32(U32(0X8007) << 16);
    // 0x8003D3F0: bne         $v0, $zero, L_8003D484
    if (ctx->r2 != 0) {
        // 0x8003D3F4: addiu       $t0, $t0, 0x7D9C
        ctx->r8 = ADD32(ctx->r8, 0X7D9C);
            goto L_8003D484;
    }
    // 0x8003D3F4: addiu       $t0, $t0, 0x7D9C
    ctx->r8 = ADD32(ctx->r8, 0X7D9C);
    // 0x8003D3F8: lbu         $t6, 0x0($t0)
    ctx->r14 = MEM_BU(ctx->r8, 0X0);
    // 0x8003D3FC: lui         $t1, 0x8007
    ctx->r9 = S32(U32(0X8007) << 16);
    // 0x8003D400: addiu       $t1, $t1, 0x7DA4
    ctx->r9 = ADD32(ctx->r9, 0X7DA4);
    // 0x8003D404: addiu       $t7, $t6, 0x1
    ctx->r15 = ADD32(ctx->r14, 0X1);
    // 0x8003D408: sb          $t7, 0x0($t0)
    MEM_B(0X0, ctx->r8) = ctx->r15;
    // 0x8003D40C: b           L_8003D484
    // 0x8003D410: sw          $zero, 0x0($t1)
        MEM_W(0X0, ctx->r9) = 0;
            goto L_8003D484;
    // 0x8003D410: sw          $zero, 0x0($t1)
    MEM_W(0X0, ctx->r9) = 0;
L_8003D414:
    // 0x8003D414: lui         $t1, 0x8007
    ctx->r9 = S32(U32(0X8007) << 16);
    // 0x8003D418: addiu       $t1, $t1, 0x7DA4
    ctx->r9 = ADD32(ctx->r9, 0X7DA4);
    // 0x8003D41C: lw          $v1, 0x0($t1)
    ctx->r3 = MEM_W(ctx->r9, 0X0);
    // 0x8003D420: lui         $a0, 0x8008
    ctx->r4 = S32(U32(0X8008) << 16);
    // 0x8003D424: addiu       $a1, $zero, 0x18
    ctx->r5 = ADD32(0, 0X18);
    // 0x8003D428: bne         $v1, $zero, L_8003D450
    if (ctx->r3 != 0) {
        // 0x8003D42C: addiu       $a2, $zero, 0x50
        ctx->r6 = ADD32(0, 0X50);
            goto L_8003D450;
    }
    // 0x8003D42C: addiu       $a2, $zero, 0x50
    ctx->r6 = ADD32(0, 0X50);
    // 0x8003D430: lw          $a0, -0x7190($a0)
    ctx->r4 = MEM_W(ctx->r4, -0X7190);
    // 0x8003D434: jal         0x80039B88
    ctx->r31 = 0x8003D43Cu;
    // 0x8003D438: addiu       $a3, $zero, 0x14
    ctx->r7 = ADD32(0, 0X14);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80039B88(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8003D43Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8003D43C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8003D37Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8003D37C;
            case 0x8003D388u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8003D388;
            case 0x8003D3ECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8003D3EC;
            case 0x8003D43Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8003D43C;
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
    // 0x8003D438: addiu       $a3, $zero, 0x14
    ctx->r7 = ADD32(0, 0X14);
    after_3:
L_8003D43C:
    // 0x8003D43C: lui         $t1, 0x8007
    ctx->r9 = S32(U32(0X8007) << 16);
    // 0x8003D440: addiu       $t1, $t1, 0x7DA4
    ctx->r9 = ADD32(ctx->r9, 0X7DA4);
    // 0x8003D444: lui         $t0, 0x8007
    ctx->r8 = S32(U32(0X8007) << 16);
    // 0x8003D448: addiu       $t0, $t0, 0x7D9C
    ctx->r8 = ADD32(ctx->r8, 0X7D9C);
    // 0x8003D44C: lw          $v1, 0x0($t1)
    ctx->r3 = MEM_W(ctx->r9, 0X0);
L_8003D450:
    // 0x8003D450: sltiu       $at, $v1, 0x1F
    ctx->r1 = ctx->r3 < 0X1F ? 1 : 0;
    // 0x8003D454: bne         $at, $zero, L_8003D468
    if (ctx->r1 != 0) {
        // 0x8003D458: addiu       $t2, $v1, 0x1
        ctx->r10 = ADD32(ctx->r3, 0X1);
            goto L_8003D468;
    }
    // 0x8003D458: addiu       $t2, $v1, 0x1
    ctx->r10 = ADD32(ctx->r3, 0X1);
    // 0x8003D45C: lbu         $t8, 0x0($t0)
    ctx->r24 = MEM_BU(ctx->r8, 0X0);
    // 0x8003D460: addiu       $t9, $t8, 0x1
    ctx->r25 = ADD32(ctx->r24, 0X1);
    // 0x8003D464: sb          $t9, 0x0($t0)
    MEM_B(0X0, ctx->r8) = ctx->r25;
L_8003D468:
    // 0x8003D468: b           L_8003D484
    // 0x8003D46C: sw          $t2, 0x0($t1)
        MEM_W(0X0, ctx->r9) = ctx->r10;
            goto L_8003D484;
    // 0x8003D46C: sw          $t2, 0x0($t1)
    MEM_W(0X0, ctx->r9) = ctx->r10;
L_8003D470:
    // 0x8003D470: sb          $zero, 0x0($t0)
    MEM_B(0X0, ctx->r8) = 0;
    // 0x8003D474: lui         $at, 0x8007
    ctx->r1 = S32(U32(0X8007) << 16);
    // 0x8003D478: sb          $zero, 0x7D90($at)
    MEM_B(0X7D90, ctx->r1) = 0;
    // 0x8003D47C: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x8003D480: sb          $zero, -0x37DC($at)
    MEM_B(-0X37DC, ctx->r1) = 0;
L_8003D484:
    // 0x8003D484: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8003D488: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x8003D48C: jr          $ra
    {
    gpr jr_target_8003D48C = ctx->r31;
    // 0x8003D490: nop

    uint32_t jr_target_vram_8003D48C = U32(jr_target_8003D48C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8003D48C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8003D48C = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8003D48C) {
    case 0x8003D364u: goto L_8003D364;
    case 0x8003D37Cu: goto L_8003D37C;
    case 0x8003D388u: goto L_8003D388;
    case 0x8003D3ACu: goto L_8003D3AC;
    case 0x8003D3E4u: goto L_8003D3E4;
    case 0x8003D3ECu: goto L_8003D3EC;
    case 0x8003D414u: goto L_8003D414;
    case 0x8003D43Cu: goto L_8003D43C;
    case 0x8003D450u: goto L_8003D450;
    case 0x8003D468u: goto L_8003D468;
    case 0x8003D470u: goto L_8003D470;
    case 0x8003D484u: goto L_8003D484;
    default: break;
    }
    if (jr_target_vram_8003D48C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8003D48C);
        return;
    }
    return;
    }
    // 0x8003D490: nop

;}
RECOMP_FUNC void func_843206B8(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x843206C8u: goto L_843206C8;
        case 0x843206D0u: goto L_843206D0;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_843206B8:
    // 0x843206B8: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x843206BC: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x843206C0: jal         0x8431FF18
    ctx->r31 = 0x843206C8u;
    // 0x843206C4: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8431FF18(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x843206C8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_843206C8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x843206C8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843206C8;
            case 0x843206D0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843206D0;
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
    // 0x843206C4: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    after_0:
L_843206C8:
    // 0x843206C8: jal         0x8431AE5C
    ctx->r31 = 0x843206D0u;
    // 0x843206CC: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8431AE5C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x843206D0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_843206D0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x843206C8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843206C8;
            case 0x843206D0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_843206D0;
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
    // 0x843206CC: nop

    after_1:
L_843206D0:
    // 0x843206D0: lui         $v1, 0x8439
    ctx->r3 = S32(U32(RELOC_HI16(259, 0X90240)) << 16);
    // 0x843206D4: addiu       $v1, $v1, 0x240
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(259, 0X90240));
    // 0x843206D8: lw          $t6, 0x0($v1)
    ctx->r14 = MEM_W(ctx->r3, 0X0);
    // 0x843206DC: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    // 0x843206E0: sw          $zero, 0x4C($t6)
    MEM_W(0X4C, ctx->r14) = 0;
    // 0x843206E4: lw          $t7, 0x0($v1)
    ctx->r15 = MEM_W(ctx->r3, 0X0);
    // 0x843206E8: sw          $zero, 0x20($t7)
    MEM_W(0X20, ctx->r15) = 0;
    // 0x843206EC: lw          $t8, 0x0($v1)
    ctx->r24 = MEM_W(ctx->r3, 0X0);
    // 0x843206F0: sw          $zero, 0x14($t8)
    MEM_W(0X14, ctx->r24) = 0;
    // 0x843206F4: lw          $t0, 0x0($v1)
    ctx->r8 = MEM_W(ctx->r3, 0X0);
    // 0x843206F8: lw          $t9, 0x18($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X18);
    // 0x843206FC: sw          $t9, 0x38($t0)
    MEM_W(0X38, ctx->r8) = ctx->r25;
    // 0x84320700: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x84320704: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x84320708: jr          $ra
    {
    gpr jr_target_84320708 = ctx->r31;
    // 0x8432070C: nop

    uint32_t jr_target_vram_84320708 = U32(jr_target_84320708);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_84320708 - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_84320708 = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_84320708) {
    case 0x843206C8u: goto L_843206C8;
    case 0x843206D0u: goto L_843206D0;
    default: break;
    }
    if (jr_target_vram_84320708 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_84320708);
        return;
    }
    return;
    }
    // 0x8432070C: nop

;}
RECOMP_FUNC void func_82602AD4(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x82602AE4u: goto L_82602AE4;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_82602AD4:
    // 0x82602AD4: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x82602AD8: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x82602ADC: jal         0x80048B90
    ctx->r31 = 0x82602AE4u;
    // 0x82602AE0: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80048B90(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x82602AE4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_82602AE4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x82602AE4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_82602AE4;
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
    // 0x82602AE0: addiu       $a0, $zero, 0x3
    ctx->r4 = ADD32(0, 0X3);
    after_0:
L_82602AE4:
    // 0x82602AE4: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x82602AE8: lui         $at, 0x8261
    ctx->r1 = S32(U32(RELOC_HI16(211, 0X8542)) << 16);
    // 0x82602AEC: sh          $zero, -0x7ABE($at)
    MEM_H((int16_t)RELOC_LO16(211, 0X8542), ctx->r1) = 0;
    // 0x82602AF0: lui         $at, 0x8261
    ctx->r1 = S32(U32(RELOC_HI16(211, 0X8544)) << 16);
    // 0x82602AF4: sh          $zero, -0x7ABC($at)
    MEM_H((int16_t)RELOC_LO16(211, 0X8544), ctx->r1) = 0;
    // 0x82602AF8: jr          $ra
    {
    gpr jr_target_82602AF8 = ctx->r31;
    // 0x82602AFC: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    uint32_t jr_target_vram_82602AF8 = U32(jr_target_82602AF8);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[211];
    uint32_t jr_section_offset = jr_target_vram_82602AF8 - jr_section_base;
    if (jr_section_base != 0x82600000u && jr_section_offset < 0x00007410u) {
    jr_target_vram_82602AF8 = 0x82600000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_82602AF8) {
    case 0x82602AE4u: goto L_82602AE4;
    default: break;
    }
    if (jr_target_vram_82602AF8 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_82602AF8);
        return;
    }
    return;
    }
    // 0x82602AFC: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
;}
RECOMP_FUNC void func_843194A0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x84319540u: goto L_84319540;
        case 0x84319550u: goto L_84319550;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_843194A0:
    // 0x843194A0: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x843194A4: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x843194A8: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x843194AC: lw          $t1, 0x8C8($a0)
    ctx->r9 = MEM_W(ctx->r4, 0X8C8);
    // 0x843194B0: lbu         $t7, 0x680($a0)
    ctx->r15 = MEM_BU(ctx->r4, 0X680);
    // 0x843194B4: lw          $t6, 0x720($a0)
    ctx->r14 = MEM_W(ctx->r4, 0X720);
    // 0x843194B8: addu        $v0, $a0, $t1
    ctx->r2 = ADD32(ctx->r4, ctx->r9);
    // 0x843194BC: lb          $v1, 0x90C($v0)
    ctx->r3 = MEM_B(ctx->r2, 0X90C);
    // 0x843194C0: sll         $t8, $t7, 2
    ctx->r24 = S32(ctx->r15 << 2);
    // 0x843194C4: addu        $t9, $t6, $t8
    ctx->r25 = ADD32(ctx->r14, ctx->r24);
    // 0x843194C8: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x843194CC: beq         $v1, $zero, L_843194EC
    if (ctx->r3 == 0) {
        // 0x843194D0: lw          $t0, 0x8($t9)
        ctx->r8 = MEM_W(ctx->r25, 0X8);
            goto L_843194EC;
    }
    // 0x843194D0: lw          $t0, 0x8($t9)
    ctx->r8 = MEM_W(ctx->r25, 0X8);
    // 0x843194D4: sb          $v1, 0x8CC($v0)
    MEM_B(0X8CC, ctx->r2) = ctx->r3;
    // 0x843194D8: lw          $t2, 0x8C8($a0)
    ctx->r10 = MEM_W(ctx->r4, 0X8C8);
    // 0x843194DC: addiu       $t3, $t2, 0x1
    ctx->r11 = ADD32(ctx->r10, 0X1);
    // 0x843194E0: sw          $t3, 0x8C8($a0)
    MEM_W(0X8C8, ctx->r4) = ctx->r11;
    // 0x843194E4: addu        $v0, $a0, $t3
    ctx->r2 = ADD32(ctx->r4, ctx->r11);
    // 0x843194E8: lb          $v1, 0x90C($v0)
    ctx->r3 = MEM_B(ctx->r2, 0X90C);
L_843194EC:
    // 0x843194EC: beq         $v1, $zero, L_84319508
    if (ctx->r3 == 0) {
        // 0x843194F0: lui         $t9, 0x8439
        ctx->r25 = S32(U32(RELOC_HI16(259, 0X90018)) << 16);
            goto L_84319508;
    }
    // 0x843194F0: lui         $t9, 0x8439
    ctx->r25 = S32(U32(RELOC_HI16(259, 0X90018)) << 16);
    // 0x843194F4: sb          $v1, 0x8CC($v0)
    MEM_B(0X8CC, ctx->r2) = ctx->r3;
    // 0x843194F8: lw          $t5, 0x8C8($s0)
    ctx->r13 = MEM_W(ctx->r16, 0X8C8);
    // 0x843194FC: addiu       $t7, $t5, 0x1
    ctx->r15 = ADD32(ctx->r13, 0X1);
    // 0x84319500: sw          $t7, 0x8C8($s0)
    MEM_W(0X8C8, ctx->r16) = ctx->r15;
    // 0x84319504: addu        $v0, $s0, $t7
    ctx->r2 = ADD32(ctx->r16, ctx->r15);
L_84319508:
    // 0x84319508: sb          $zero, 0x8CC($v0)
    MEM_B(0X8CC, ctx->r2) = 0;
    // 0x8431950C: lb          $t8, 0x90C($s0)
    ctx->r24 = MEM_B(ctx->r16, 0X90C);
    // 0x84319510: beql        $t8, $zero, L_84319554
    if (ctx->r24 == 0) {
        // 0x84319514: lw          $ra, 0x1C($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X1C);
            goto L_84319554;
    }
    goto skip_0;
    // 0x84319514: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    skip_0:
    // 0x84319518: lw          $t9, 0x18($t9)
    ctx->r25 = MEM_W(ctx->r25, (int16_t)RELOC_LO16(259, 0X90018));
    // 0x8431951C: addiu       $a1, $zero, 0x17
    ctx->r5 = ADD32(0, 0X17);
    // 0x84319520: addiu       $a2, $zero, 0xBB
    ctx->r6 = ADD32(0, 0XBB);
    // 0x84319524: bne         $s0, $t9, L_84319548
    if (ctx->r16 != ctx->r25) {
        // 0x84319528: addiu       $a3, $s0, 0x8CC
        ctx->r7 = ADD32(ctx->r16, 0X8CC);
            goto L_84319548;
    }
    // 0x84319528: addiu       $a3, $s0, 0x8CC
    ctx->r7 = ADD32(ctx->r16, 0X8CC);
    // 0x8431952C: lbu         $a0, 0x1($t0)
    ctx->r4 = MEM_BU(ctx->r8, 0X1);
    // 0x84319530: addiu       $a1, $zero, 0x5F
    ctx->r5 = ADD32(0, 0X5F);
    // 0x84319534: addiu       $a2, $zero, 0xE
    ctx->r6 = ADD32(0, 0XE);
    // 0x84319538: jal         0x843162E4
    ctx->r31 = 0x84319540u;
    // 0x8431953C: addiu       $a3, $s0, 0x8CC
    ctx->r7 = ADD32(ctx->r16, 0X8CC);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_843162E4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84319540u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84319540;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84319540u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319540;
            case 0x84319550u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319550;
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
    // 0x8431953C: addiu       $a3, $s0, 0x8CC
    ctx->r7 = ADD32(ctx->r16, 0X8CC);
    after_0:
L_84319540:
    // 0x84319540: b           L_84319554
    // 0x84319544: lw          $ra, 0x1C($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X1C);
            goto L_84319554;
    // 0x84319544: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
L_84319548:
    // 0x84319548: jal         0x843162E4
    ctx->r31 = 0x84319550u;
    // 0x8431954C: lbu         $a0, 0x1($t0)
    ctx->r4 = MEM_BU(ctx->r8, 0X1);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_843162E4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84319550u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84319550;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84319540u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319540;
            case 0x84319550u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84319550;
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
    // 0x8431954C: lbu         $a0, 0x1($t0)
    ctx->r4 = MEM_BU(ctx->r8, 0X1);
    after_1:
L_84319550:
    // 0x84319550: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
L_84319554:
    // 0x84319554: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x84319558: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x8431955C: jr          $ra
    {
    gpr jr_target_8431955C = ctx->r31;
    // 0x84319560: nop

    uint32_t jr_target_vram_8431955C = U32(jr_target_8431955C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_8431955C - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_8431955C = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8431955C) {
    case 0x843194ECu: goto L_843194EC;
    case 0x84319508u: goto L_84319508;
    case 0x84319540u: goto L_84319540;
    case 0x84319548u: goto L_84319548;
    case 0x84319550u: goto L_84319550;
    case 0x84319554u: goto L_84319554;
    default: break;
    }
    if (jr_target_vram_8431955C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8431955C);
        return;
    }
    return;
    }
    // 0x84319560: nop

;}
RECOMP_FUNC void func_80039940(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x80039968u: goto L_80039968;
        case 0x800399C0u: goto L_800399C0;
        case 0x80039A10u: goto L_80039A10;
        case 0x80039A20u: goto L_80039A20;
        case 0x80039A28u: goto L_80039A28;
        case 0x80039A58u: goto L_80039A58;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_80039940:
    // 0x80039940: addiu       $sp, $sp, -0x48
    ctx->r29 = ADD32(ctx->r29, -0X48);
    // 0x80039944: sw          $ra, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r31;
    // 0x80039948: sw          $s5, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r21;
    // 0x8003994C: sw          $s4, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r20;
    // 0x80039950: sw          $s3, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r19;
    // 0x80039954: sw          $s2, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r18;
    // 0x80039958: sw          $s1, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r17;
    // 0x8003995C: sw          $s0, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r16;
    // 0x80039960: jal         0x80056C10
    ctx->r31 = 0x80039968u;
    // 0x80039964: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056C10)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80039968u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80039968;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80039968u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039968;
            case 0x800399C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_800399C0;
            case 0x80039A10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A10;
            case 0x80039A20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A20;
            case 0x80039A28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A28;
            case 0x80039A58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A58;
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
    // 0x80039964: addiu       $a0, $zero, 0x1
    ctx->r4 = ADD32(0, 0X1);
    after_0:
L_80039968:
    // 0x80039968: lui         $v1, 0x8010
    ctx->r3 = S32(U32(0X8010) << 16);
    // 0x8003996C: lw          $v1, -0x3834($v1)
    ctx->r3 = MEM_W(ctx->r3, -0X3834);
    // 0x80039970: lui         $s0, 0x8010
    ctx->r16 = S32(U32(0X8010) << 16);
    // 0x80039974: sw          $v0, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r2;
    // 0x80039978: lw          $s0, -0x3830($s0)
    ctx->r16 = MEM_W(ctx->r16, -0X3830);
    // 0x8003997C: beq         $v1, $zero, L_80039A50
    if (ctx->r3 == 0) {
        // 0x80039980: or          $s1, $zero, $zero
        ctx->r17 = 0 | 0;
            goto L_80039A50;
    }
    // 0x80039980: or          $s1, $zero, $zero
    ctx->r17 = 0 | 0;
    // 0x80039984: lui         $s4, 0x8010
    ctx->r20 = S32(U32(0X8010) << 16);
    // 0x80039988: lui         $s3, 0x8010
    ctx->r19 = S32(U32(0X8010) << 16);
    // 0x8003998C: addiu       $s3, $s3, -0x3808
    ctx->r19 = ADD32(ctx->r19, -0X3808);
    // 0x80039990: addiu       $s4, $s4, -0x3828
    ctx->r20 = ADD32(ctx->r20, -0X3828);
    // 0x80039994: addiu       $s5, $zero, 0x1
    ctx->r21 = ADD32(0, 0X1);
    // 0x80039998: addiu       $s2, $zero, 0x4
    ctx->r18 = ADD32(0, 0X4);
L_8003999C:
    // 0x8003999C: lhu         $t6, 0xBA($s0)
    ctx->r14 = MEM_HU(ctx->r16, 0XBA);
    // 0x800399A0: bnel        $t6, $zero, L_80039A44
    if (ctx->r14 != 0) {
        // 0x800399A4: addiu       $s1, $s1, 0x1
        ctx->r17 = ADD32(ctx->r17, 0X1);
            goto L_80039A44;
    }
    goto skip_0;
    // 0x800399A4: addiu       $s1, $s1, 0x1
    ctx->r17 = ADD32(ctx->r17, 0X1);
    skip_0:
    // 0x800399A8: lw          $t7, 0x38($s0)
    ctx->r15 = MEM_W(ctx->r16, 0X38);
    // 0x800399AC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x800399B0: beql        $t7, $zero, L_80039A44
    if (ctx->r15 == 0) {
        // 0x800399B4: addiu       $s1, $s1, 0x1
        ctx->r17 = ADD32(ctx->r17, 0X1);
            goto L_80039A44;
    }
    goto skip_1;
    // 0x800399B4: addiu       $s1, $s1, 0x1
    ctx->r17 = ADD32(ctx->r17, 0X1);
    skip_1:
    // 0x800399B8: jal         0x80037FB0
    ctx->r31 = 0x800399C0u;
    // 0x800399BC: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80037FB0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x800399C0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_800399C0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80039968u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039968;
            case 0x800399C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_800399C0;
            case 0x80039A10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A10;
            case 0x80039A20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A20;
            case 0x80039A28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A28;
            case 0x80039A58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A58;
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
    // 0x800399BC: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
    after_1:
L_800399C0:
    // 0x800399C0: lbu         $t8, 0xE1($s0)
    ctx->r24 = MEM_BU(ctx->r16, 0XE1);
    // 0x800399C4: sw          $v0, 0x38($s0)
    MEM_W(0X38, ctx->r16) = ctx->r2;
    // 0x800399C8: lui         $v1, 0x8010
    ctx->r3 = S32(U32(0X8010) << 16);
    // 0x800399CC: bnel        $t8, $zero, L_800399E4
    if (ctx->r24 != 0) {
        // 0x800399D0: lw          $t9, 0x148($s0)
        ctx->r25 = MEM_W(ctx->r16, 0X148);
            goto L_800399E4;
    }
    goto skip_2;
    // 0x800399D0: lw          $t9, 0x148($s0)
    ctx->r25 = MEM_W(ctx->r16, 0X148);
    skip_2:
    // 0x800399D4: sw          $zero, 0x3C($s0)
    MEM_W(0X3C, ctx->r16) = 0;
    // 0x800399D8: b           L_80039A40
    // 0x800399DC: lw          $v1, -0x3834($v1)
        ctx->r3 = MEM_W(ctx->r3, -0X3834);
            goto L_80039A40;
    // 0x800399DC: lw          $v1, -0x3834($v1)
    ctx->r3 = MEM_W(ctx->r3, -0X3834);
    // 0x800399E0: lw          $t9, 0x148($s0)
    ctx->r25 = MEM_W(ctx->r16, 0X148);
L_800399E4:
    // 0x800399E4: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
    // 0x800399E8: sb          $s2, 0x2A($t9)
    MEM_B(0X2A, ctx->r25) = ctx->r18;
    // 0x800399EC: lw          $t0, 0x0($s3)
    ctx->r8 = MEM_W(ctx->r19, 0X0);
    // 0x800399F0: lw          $t2, 0x148($s0)
    ctx->r10 = MEM_W(ctx->r16, 0X148);
    // 0x800399F4: addiu       $t1, $t0, 0x2
    ctx->r9 = ADD32(ctx->r8, 0X2);
    // 0x800399F8: sw          $t1, 0x24($t2)
    MEM_W(0X24, ctx->r10) = ctx->r9;
    // 0x800399FC: lw          $a2, 0x0($s4)
    ctx->r6 = MEM_W(ctx->r20, 0X0);
    // 0x80039A00: lw          $a0, 0x148($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X148);
    // 0x80039A04: sll         $a2, $a2, 1
    ctx->r6 = S32(ctx->r6 << 1);
    // 0x80039A08: jal         0x80050F20
    ctx->r31 = 0x80039A10u;
    // 0x80039A0C: addiu       $a0, $a0, 0x8
    ctx->r4 = ADD32(ctx->r4, 0X8);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    n_alSynSetVol(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80039A10u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80039A10;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80039968u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039968;
            case 0x800399C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_800399C0;
            case 0x80039A10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A10;
            case 0x80039A20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A20;
            case 0x80039A28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A28;
            case 0x80039A58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A58;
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
    // 0x80039A0C: addiu       $a0, $a0, 0x8
    ctx->r4 = ADD32(ctx->r4, 0X8);
    after_2:
L_80039A10:
    // 0x80039A10: lw          $a0, 0x148($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X148);
    // 0x80039A14: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
    // 0x80039A18: jal         0x800429B0
    ctx->r31 = 0x80039A20u;
    // 0x80039A1C: addiu       $a0, $a0, 0x8
    ctx->r4 = ADD32(ctx->r4, 0X8);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    n_alSynSetPriority(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80039A20u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80039A20;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80039968u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039968;
            case 0x800399C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_800399C0;
            case 0x80039A10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A10;
            case 0x80039A20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A20;
            case 0x80039A28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A28;
            case 0x80039A58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A58;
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
    // 0x80039A1C: addiu       $a0, $a0, 0x8
    ctx->r4 = ADD32(ctx->r4, 0X8);
    after_3:
L_80039A20:
    // 0x80039A20: jal         0x8003C3A0
    ctx->r31 = 0x80039A28u;
    // 0x80039A24: lw          $a0, 0x148($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X148);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8003C3A0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80039A28u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80039A28;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80039968u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039968;
            case 0x800399C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_800399C0;
            case 0x80039A10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A10;
            case 0x80039A20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A20;
            case 0x80039A28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A28;
            case 0x80039A58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A58;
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
    // 0x80039A24: lw          $a0, 0x148($s0)
    ctx->r4 = MEM_W(ctx->r16, 0X148);
    after_4:
L_80039A28:
    // 0x80039A28: lui         $v1, 0x8010
    ctx->r3 = S32(U32(0X8010) << 16);
    // 0x80039A2C: sw          $zero, 0x148($s0)
    MEM_W(0X148, ctx->r16) = 0;
    // 0x80039A30: sw          $s5, 0xDC($s0)
    MEM_W(0XDC, ctx->r16) = ctx->r21;
    // 0x80039A34: sb          $zero, 0xE1($s0)
    MEM_B(0XE1, ctx->r16) = 0;
    // 0x80039A38: sw          $zero, 0x3C($s0)
    MEM_W(0X3C, ctx->r16) = 0;
    // 0x80039A3C: lw          $v1, -0x3834($v1)
    ctx->r3 = MEM_W(ctx->r3, -0X3834);
L_80039A40:
    // 0x80039A40: addiu       $s1, $s1, 0x1
    ctx->r17 = ADD32(ctx->r17, 0X1);
L_80039A44:
    // 0x80039A44: sltu        $at, $s1, $v1
    ctx->r1 = ctx->r17 < ctx->r3 ? 1 : 0;
    // 0x80039A48: bne         $at, $zero, L_8003999C
    if (ctx->r1 != 0) {
        // 0x80039A4C: addiu       $s0, $s0, 0x150
        ctx->r16 = ADD32(ctx->r16, 0X150);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x80039A48u)
            goto L_8003999C;
    }
    // 0x80039A4C: addiu       $s0, $s0, 0x150
    ctx->r16 = ADD32(ctx->r16, 0X150);
L_80039A50:
    // 0x80039A50: jal         0x80056C10
    ctx->r31 = 0x80039A58u;
    // 0x80039A54: lw          $a0, 0x34($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X34);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80056C10)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80039A58u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80039A58;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80039968u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039968;
            case 0x800399C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_800399C0;
            case 0x80039A10u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A10;
            case 0x80039A20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A20;
            case 0x80039A28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A28;
            case 0x80039A58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80039A58;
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
    // 0x80039A54: lw          $a0, 0x34($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X34);
    after_5:
L_80039A58:
    // 0x80039A58: lw          $ra, 0x2C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X2C);
    // 0x80039A5C: lw          $s0, 0x14($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X14);
    // 0x80039A60: lw          $s1, 0x18($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X18);
    // 0x80039A64: lw          $s2, 0x1C($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X1C);
    // 0x80039A68: lw          $s3, 0x20($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X20);
    // 0x80039A6C: lw          $s4, 0x24($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X24);
    // 0x80039A70: lw          $s5, 0x28($sp)
    ctx->r21 = MEM_W(ctx->r29, 0X28);
    // 0x80039A74: jr          $ra
    {
    gpr jr_target_80039A74 = ctx->r31;
    // 0x80039A78: addiu       $sp, $sp, 0x48
    ctx->r29 = ADD32(ctx->r29, 0X48);
    uint32_t jr_target_vram_80039A74 = U32(jr_target_80039A74);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80039A74 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80039A74 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80039A74) {
    case 0x80039968u: goto L_80039968;
    case 0x8003999Cu: goto L_8003999C;
    case 0x800399C0u: goto L_800399C0;
    case 0x800399E4u: goto L_800399E4;
    case 0x80039A10u: goto L_80039A10;
    case 0x80039A20u: goto L_80039A20;
    case 0x80039A28u: goto L_80039A28;
    case 0x80039A40u: goto L_80039A40;
    case 0x80039A44u: goto L_80039A44;
    case 0x80039A50u: goto L_80039A50;
    case 0x80039A58u: goto L_80039A58;
    default: break;
    }
    if (jr_target_vram_80039A74 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80039A74);
        return;
    }
    return;
    }
    // 0x80039A78: addiu       $sp, $sp, 0x48
    ctx->r29 = ADD32(ctx->r29, 0X48);
;}
RECOMP_FUNC void func_8000E990(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8000E990:
    // 0x8000E990: lh          $t6, 0x0($a1)
    ctx->r14 = MEM_H(ctx->r5, 0X0);
    // 0x8000E994: or          $v0, $a0, $zero
    ctx->r2 = ctx->r4 | 0;
    // 0x8000E998: mtc1        $t6, $f4
    ctx->f4.u32l = ctx->r14;
    // 0x8000E99C: nop

    // 0x8000E9A0: cvt.s.w     $f6, $f4
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    ctx->f6.fl = CVT_S_W(ctx->f4.u32l);
    // 0x8000E9A4: swc1        $f6, 0x0($a0)
    MEM_W(0X0, ctx->r4) = ctx->f6.u32l;
    // 0x8000E9A8: lh          $t7, 0x2($a1)
    ctx->r15 = MEM_H(ctx->r5, 0X2);
    // 0x8000E9AC: mtc1        $t7, $f8
    ctx->f8.u32l = ctx->r15;
    // 0x8000E9B0: nop

    // 0x8000E9B4: cvt.s.w     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    ctx->f10.fl = CVT_S_W(ctx->f8.u32l);
    // 0x8000E9B8: swc1        $f10, 0x4($a0)
    MEM_W(0X4, ctx->r4) = ctx->f10.u32l;
    // 0x8000E9BC: lh          $t8, 0x4($a1)
    ctx->r24 = MEM_H(ctx->r5, 0X4);
    // 0x8000E9C0: mtc1        $t8, $f16
    ctx->f16.u32l = ctx->r24;
    // 0x8000E9C4: nop

    // 0x8000E9C8: cvt.s.w     $f18, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 16);
    ctx->f18.fl = CVT_S_W(ctx->f16.u32l);
    // 0x8000E9CC: jr          $ra
    {
    gpr jr_target_8000E9CC = ctx->r31;
    // 0x8000E9D0: swc1        $f18, 0x8($a0)
    MEM_W(0X8, ctx->r4) = ctx->f18.u32l;
    uint32_t jr_target_vram_8000E9CC = U32(jr_target_8000E9CC);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8000E9CC - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8000E9CC = 0x80000400u + jr_section_offset;
    }
    }
    if (jr_target_vram_8000E9CC != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8000E9CC);
        return;
    }
    return;
    }
    // 0x8000E9D0: swc1        $f18, 0x8($a0)
    MEM_W(0X8, ctx->r4) = ctx->f18.u32l;
;}
RECOMP_FUNC void func_84343B9C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x84343BB4u: goto L_84343BB4;
        case 0x84343BBCu: goto L_84343BBC;
        case 0x84343D08u: goto L_84343D08;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_84343B9C:
    // 0x84343B9C: addiu       $sp, $sp, -0x38
    ctx->r29 = ADD32(ctx->r29, -0X38);
    // 0x84343BA0: sw          $ra, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r31;
    // 0x84343BA4: sw          $a1, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->r5;
    // 0x84343BA8: sw          $a2, 0x40($sp)
    MEM_W(0X40, ctx->r29) = ctx->r6;
    // 0x84343BAC: jal         0x84340DC0
    ctx->r31 = 0x84343BB4u;
    // 0x84343BB0: sw          $a0, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_84340DC0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84343BB4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84343BB4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84343BB4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84343BB4;
            case 0x84343BBCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84343BBC;
            case 0x84343D08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84343D08;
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
    // 0x84343BB0: sw          $a0, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r4;
    after_0:
L_84343BB4:
    // 0x84343BB4: jal         0x8432C544
    ctx->r31 = 0x84343BBCu;
    // 0x84343BB8: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8432C544(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84343BBCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84343BBC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84343BB4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84343BB4;
            case 0x84343BBCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84343BBC;
            case 0x84343D08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84343D08;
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
    // 0x84343BB8: nop

    after_1:
L_84343BBC:
    // 0x84343BBC: addiu       $at, $zero, 0x70
    ctx->r1 = ADD32(0, 0X70);
    // 0x84343BC0: beq         $v0, $at, L_84343BE8
    if (ctx->r2 == ctx->r1) {
        // 0x84343BC4: lw          $a0, 0x38($sp)
        ctx->r4 = MEM_W(ctx->r29, 0X38);
            goto L_84343BE8;
    }
    // 0x84343BC4: lw          $a0, 0x38($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X38);
    // 0x84343BC8: addiu       $at, $zero, 0x71
    ctx->r1 = ADD32(0, 0X71);
    // 0x84343BCC: beq         $v0, $at, L_84343C38
    if (ctx->r2 == ctx->r1) {
        // 0x84343BD0: lui         $t1, 0xE700
        ctx->r9 = S32(U32(0XE700) << 16);
            goto L_84343C38;
    }
    // 0x84343BD0: lui         $t1, 0xE700
    ctx->r9 = S32(U32(0XE700) << 16);
    // 0x84343BD4: addiu       $at, $zero, 0x73
    ctx->r1 = ADD32(0, 0X73);
    // 0x84343BD8: beq         $v0, $at, L_84343C84
    if (ctx->r2 == ctx->r1) {
        // 0x84343BDC: lui         $t6, 0xE700
        ctx->r14 = S32(U32(0XE700) << 16);
            goto L_84343C84;
    }
    // 0x84343BDC: lui         $t6, 0xE700
    ctx->r14 = S32(U32(0XE700) << 16);
    // 0x84343BE0: b           L_84343CD4
    // 0x84343BE4: addiu       $t1, $zero, 0x2
        ctx->r9 = ADD32(0, 0X2);
            goto L_84343CD4;
    // 0x84343BE4: addiu       $t1, $zero, 0x2
    ctx->r9 = ADD32(0, 0X2);
L_84343BE8:
    // 0x84343BE8: or          $v0, $a0, $zero
    ctx->r2 = ctx->r4 | 0;
    // 0x84343BEC: addiu       $a0, $a0, 0x8
    ctx->r4 = ADD32(ctx->r4, 0X8);
    // 0x84343BF0: lui         $t6, 0xE700
    ctx->r14 = S32(U32(0XE700) << 16);
    // 0x84343BF4: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
    // 0x84343BF8: sw          $t6, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r14;
    // 0x84343BFC: sw          $zero, 0x4($v0)
    MEM_W(0X4, ctx->r2) = 0;
    // 0x84343C00: addiu       $a0, $a0, 0x8
    ctx->r4 = ADD32(ctx->r4, 0X8);
    // 0x84343C04: lui         $t7, 0xFA00
    ctx->r15 = S32(U32(0XFA00) << 16);
    // 0x84343C08: ori         $t7, $t7, 0x80
    ctx->r15 = ctx->r15 | 0X80;
    // 0x84343C0C: addiu       $t8, $zero, -0x1
    ctx->r24 = ADD32(0, -0X1);
    // 0x84343C10: or          $a1, $a0, $zero
    ctx->r5 = ctx->r4 | 0;
    // 0x84343C14: lui         $t0, 0x9BFF
    ctx->r8 = S32(U32(0X9BFF) << 16);
    // 0x84343C18: sw          $t8, 0x4($v1)
    MEM_W(0X4, ctx->r3) = ctx->r24;
    // 0x84343C1C: sw          $t7, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r15;
    // 0x84343C20: ori         $t0, $t0, 0xFFFF
    ctx->r8 = ctx->r8 | 0XFFFF;
    // 0x84343C24: lui         $t9, 0xFB00
    ctx->r25 = S32(U32(0XFB00) << 16);
    // 0x84343C28: sw          $t9, 0x0($a1)
    MEM_W(0X0, ctx->r5) = ctx->r25;
    // 0x84343C2C: sw          $t0, 0x4($a1)
    MEM_W(0X4, ctx->r5) = ctx->r8;
    // 0x84343C30: b           L_84343CD0
    // 0x84343C34: addiu       $a0, $a0, 0x8
        ctx->r4 = ADD32(ctx->r4, 0X8);
            goto L_84343CD0;
    // 0x84343C34: addiu       $a0, $a0, 0x8
    ctx->r4 = ADD32(ctx->r4, 0X8);
L_84343C38:
    // 0x84343C38: or          $v0, $a0, $zero
    ctx->r2 = ctx->r4 | 0;
    // 0x84343C3C: addiu       $a0, $a0, 0x8
    ctx->r4 = ADD32(ctx->r4, 0X8);
    // 0x84343C40: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
    // 0x84343C44: sw          $t1, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r9;
    // 0x84343C48: sw          $zero, 0x4($v0)
    MEM_W(0X4, ctx->r2) = 0;
    // 0x84343C4C: addiu       $a0, $a0, 0x8
    ctx->r4 = ADD32(ctx->r4, 0X8);
    // 0x84343C50: lui         $t2, 0xFA00
    ctx->r10 = S32(U32(0XFA00) << 16);
    // 0x84343C54: ori         $t2, $t2, 0x80
    ctx->r10 = ctx->r10 | 0X80;
    // 0x84343C58: addiu       $t3, $zero, -0x1
    ctx->r11 = ADD32(0, -0X1);
    // 0x84343C5C: or          $a1, $a0, $zero
    ctx->r5 = ctx->r4 | 0;
    // 0x84343C60: lui         $t5, 0xFFFF
    ctx->r13 = S32(U32(0XFFFF) << 16);
    // 0x84343C64: sw          $t3, 0x4($v1)
    MEM_W(0X4, ctx->r3) = ctx->r11;
    // 0x84343C68: sw          $t2, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r10;
    // 0x84343C6C: ori         $t5, $t5, 0x64FF
    ctx->r13 = ctx->r13 | 0X64FF;
    // 0x84343C70: lui         $t4, 0xFB00
    ctx->r12 = S32(U32(0XFB00) << 16);
    // 0x84343C74: sw          $t4, 0x0($a1)
    MEM_W(0X0, ctx->r5) = ctx->r12;
    // 0x84343C78: sw          $t5, 0x4($a1)
    MEM_W(0X4, ctx->r5) = ctx->r13;
    // 0x84343C7C: b           L_84343CD0
    // 0x84343C80: addiu       $a0, $a0, 0x8
        ctx->r4 = ADD32(ctx->r4, 0X8);
            goto L_84343CD0;
    // 0x84343C80: addiu       $a0, $a0, 0x8
    ctx->r4 = ADD32(ctx->r4, 0X8);
L_84343C84:
    // 0x84343C84: or          $v0, $a0, $zero
    ctx->r2 = ctx->r4 | 0;
    // 0x84343C88: addiu       $a0, $a0, 0x8
    ctx->r4 = ADD32(ctx->r4, 0X8);
    // 0x84343C8C: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
    // 0x84343C90: sw          $t6, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r14;
    // 0x84343C94: sw          $zero, 0x4($v0)
    MEM_W(0X4, ctx->r2) = 0;
    // 0x84343C98: addiu       $a0, $a0, 0x8
    ctx->r4 = ADD32(ctx->r4, 0X8);
    // 0x84343C9C: lui         $t7, 0xFA00
    ctx->r15 = S32(U32(0XFA00) << 16);
    // 0x84343CA0: lui         $t8, 0xFFFF
    ctx->r24 = S32(U32(0XFFFF) << 16);
    // 0x84343CA4: ori         $t8, $t8, 0x64FF
    ctx->r24 = ctx->r24 | 0X64FF;
    // 0x84343CA8: ori         $t7, $t7, 0x80
    ctx->r15 = ctx->r15 | 0X80;
    // 0x84343CAC: or          $a1, $a0, $zero
    ctx->r5 = ctx->r4 | 0;
    // 0x84343CB0: sw          $t7, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r15;
    // 0x84343CB4: sw          $t8, 0x4($v1)
    MEM_W(0X4, ctx->r3) = ctx->r24;
    // 0x84343CB8: lui         $t0, 0xFF64
    ctx->r8 = S32(U32(0XFF64) << 16);
    // 0x84343CBC: ori         $t0, $t0, 0xFF
    ctx->r8 = ctx->r8 | 0XFF;
    // 0x84343CC0: lui         $t9, 0xFB00
    ctx->r25 = S32(U32(0XFB00) << 16);
    // 0x84343CC4: sw          $t9, 0x0($a1)
    MEM_W(0X0, ctx->r5) = ctx->r25;
    // 0x84343CC8: sw          $t0, 0x4($a1)
    MEM_W(0X4, ctx->r5) = ctx->r8;
    // 0x84343CCC: addiu       $a0, $a0, 0x8
    ctx->r4 = ADD32(ctx->r4, 0X8);
L_84343CD0:
    // 0x84343CD0: addiu       $t1, $zero, 0x2
    ctx->r9 = ADD32(0, 0X2);
L_84343CD4:
    // 0x84343CD4: addiu       $t2, $zero, 0x1
    ctx->r10 = ADD32(0, 0X1);
    // 0x84343CD8: sw          $t2, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r10;
    // 0x84343CDC: sw          $t1, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r9;
    // 0x84343CE0: lw          $a1, 0x3C($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X3C);
    // 0x84343CE4: addiu       $a2, $zero, 0x20
    ctx->r6 = ADD32(0, 0X20);
    // 0x84343CE8: addiu       $a3, $zero, 0x5
    ctx->r7 = ADD32(0, 0X5);
    // 0x84343CEC: sw          $zero, 0x10($sp)
    MEM_W(0X10, ctx->r29) = 0;
    // 0x84343CF0: sw          $zero, 0x18($sp)
    MEM_W(0X18, ctx->r29) = 0;
    // 0x84343CF4: sw          $zero, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = 0;
    // 0x84343CF8: sw          $zero, 0x20($sp)
    MEM_W(0X20, ctx->r29) = 0;
    // 0x84343CFC: sw          $zero, 0x28($sp)
    MEM_W(0X28, ctx->r29) = 0;
    // 0x84343D00: jal         0x843418C0
    ctx->r31 = 0x84343D08u;
    // 0x84343D04: sw          $zero, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_843418C0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84343D08u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84343D08;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84343BB4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84343BB4;
            case 0x84343BBCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84343BBC;
            case 0x84343D08u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84343D08;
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
    // 0x84343D04: sw          $zero, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = 0;
    after_2:
L_84343D08:
    // 0x84343D08: lui         $t3, 0xDF00
    ctx->r11 = S32(U32(0XDF00) << 16);
    // 0x84343D0C: sw          $t3, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r11;
    // 0x84343D10: sw          $zero, 0x4($v0)
    MEM_W(0X4, ctx->r2) = 0;
    // 0x84343D14: lw          $ra, 0x34($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X34);
    // 0x84343D18: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
    // 0x84343D1C: jr          $ra
    {
    gpr jr_target_84343D1C = ctx->r31;
    // 0x84343D20: nop

    uint32_t jr_target_vram_84343D1C = U32(jr_target_84343D1C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_84343D1C - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_84343D1C = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_84343D1C) {
    case 0x84343BB4u: goto L_84343BB4;
    case 0x84343BBCu: goto L_84343BBC;
    case 0x84343BE8u: goto L_84343BE8;
    case 0x84343C38u: goto L_84343C38;
    case 0x84343C84u: goto L_84343C84;
    case 0x84343CD0u: goto L_84343CD0;
    case 0x84343CD4u: goto L_84343CD4;
    case 0x84343D08u: goto L_84343D08;
    default: break;
    }
    if (jr_target_vram_84343D1C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_84343D1C);
        return;
    }
    return;
    }
    // 0x84343D20: nop

;}
RECOMP_FUNC void func_87901958(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x879019B0u: goto L_879019B0;
        case 0x879019BCu: goto L_879019BC;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_87901958:
    // 0x87901958: addiu       $sp, $sp, -0x30
    ctx->r29 = ADD32(ctx->r29, -0X30);
    // 0x8790195C: sw          $s2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r18;
    // 0x87901960: sll         $s2, $a2, 16
    ctx->r18 = S32(ctx->r6 << 16);
    // 0x87901964: sw          $s1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r17;
    // 0x87901968: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x8790196C: addiu       $at, $zero, -0x1
    ctx->r1 = ADD32(0, -0X1);
    // 0x87901970: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x87901974: or          $s1, $a1, $zero
    ctx->r17 = ctx->r5 | 0;
    // 0x87901978: sra         $s2, $s2, 16
    ctx->r18 = S32(SIGNED(ctx->r18) >> 16);
    // 0x8790197C: sw          $ra, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r31;
    // 0x87901980: sw          $s4, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r20;
    // 0x87901984: sw          $s3, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r19;
    // 0x87901988: beq         $a0, $at, L_87901A08
    if (ctx->r4 == ctx->r1) {
        // 0x8790198C: sw          $a2, 0x38($sp)
        MEM_W(0X38, ctx->r29) = ctx->r6;
            goto L_87901A08;
    }
    // 0x8790198C: sw          $a2, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r6;
    // 0x87901990: beq         $a0, $zero, L_87901A08
    if (ctx->r4 == 0) {
        // 0x87901994: addiu       $s3, $a1, 0x4
        ctx->r19 = ADD32(ctx->r5, 0X4);
            goto L_87901A08;
    }
    // 0x87901994: addiu       $s3, $a1, 0x4
    ctx->r19 = ADD32(ctx->r5, 0X4);
    // 0x87901998: addiu       $s4, $a1, 0x10
    ctx->r20 = ADD32(ctx->r5, 0X10);
    // 0x8790199C: lwc1        $f4, 0x0($s1)
    ctx->f4.u32l = MEM_W(ctx->r17, 0X0);
L_879019A0:
    // 0x879019A0: addiu       $a0, $s0, 0x68
    ctx->r4 = ADD32(ctx->r16, 0X68);
    // 0x879019A4: or          $a1, $s3, $zero
    ctx->r5 = ctx->r19 | 0;
    // 0x879019A8: jal         0x81400930
    ctx->r31 = 0x879019B0u;
    // 0x879019AC: swc1        $f4, 0x28($s0)
    MEM_W(0X28, ctx->r16) = ctx->f4.u32l;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_81400930(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x879019B0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_879019B0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x879019B0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_879019B0;
            case 0x879019BCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_879019BC;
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
    // 0x879019AC: swc1        $f4, 0x28($s0)
    MEM_W(0X28, ctx->r16) = ctx->f4.u32l;
    after_0:
L_879019B0:
    // 0x879019B0: addiu       $a0, $s0, 0x94
    ctx->r4 = ADD32(ctx->r16, 0X94);
    // 0x879019B4: jal         0x8140094C
    ctx->r31 = 0x879019BCu;
    // 0x879019B8: or          $a1, $s4, $zero
    ctx->r5 = ctx->r20 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8140094C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x879019BCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_879019BC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x879019B0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_879019B0;
            case 0x879019BCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_879019BC;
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
    // 0x879019B8: or          $a1, $s4, $zero
    ctx->r5 = ctx->r20 | 0;
    after_1:
L_879019BC:
    // 0x879019BC: sh          $s2, 0xAC($s0)
    MEM_H(0XAC, ctx->r16) = ctx->r18;
    // 0x879019C0: lw          $t6, 0x18($s1)
    ctx->r14 = MEM_W(ctx->r17, 0X18);
    // 0x879019C4: addiu       $s2, $s2, 0x1
    ctx->r18 = ADD32(ctx->r18, 0X1);
    // 0x879019C8: sll         $s2, $s2, 16
    ctx->r18 = S32(ctx->r18 << 16);
    // 0x879019CC: sw          $t6, 0x8($s0)
    MEM_W(0X8, ctx->r16) = ctx->r14;
    // 0x879019D0: lw          $t7, 0x1C($s1)
    ctx->r15 = MEM_W(ctx->r17, 0X1C);
    // 0x879019D4: sra         $s2, $s2, 16
    ctx->r18 = S32(SIGNED(ctx->r18) >> 16);
    // 0x879019D8: sw          $t7, 0xC($s0)
    MEM_W(0XC, ctx->r16) = ctx->r15;
    // 0x879019DC: lbu         $t8, 0x2F($s1)
    ctx->r24 = MEM_BU(ctx->r17, 0X2F);
    // 0x879019E0: sb          $t8, 0xCD($s0)
    MEM_B(0XCD, ctx->r16) = ctx->r24;
    // 0x879019E4: lbu         $t9, 0x2D($s1)
    ctx->r25 = MEM_BU(ctx->r17, 0X2D);
    // 0x879019E8: sb          $t9, 0xCE($s0)
    MEM_B(0XCE, ctx->r16) = ctx->r25;
    // 0x879019EC: lhu         $t0, 0x24($s1)
    ctx->r8 = MEM_HU(ctx->r17, 0X24);
    // 0x879019F0: sh          $t0, 0xAA($s0)
    MEM_H(0XAA, ctx->r16) = ctx->r8;
    // 0x879019F4: lbu         $t1, 0x2E($s1)
    ctx->r9 = MEM_BU(ctx->r17, 0X2E);
    // 0x879019F8: sb          $t1, 0xCF($s0)
    MEM_B(0XCF, ctx->r16) = ctx->r9;
    // 0x879019FC: lw          $s0, 0x0($s0)
    ctx->r16 = MEM_W(ctx->r16, 0X0);
    // 0x87901A00: bnel        $s0, $zero, L_879019A0
    if (ctx->r16 != 0) {
        // 0x87901A04: lwc1        $f4, 0x0($s1)
        ctx->f4.u32l = MEM_W(ctx->r17, 0X0);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x87901A00u)
            goto L_879019A0;
    }
    goto skip_0;
    // 0x87901A04: lwc1        $f4, 0x0($s1)
    ctx->f4.u32l = MEM_W(ctx->r17, 0X0);
    skip_0:
L_87901A08:
    // 0x87901A08: lw          $ra, 0x2C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X2C);
    // 0x87901A0C: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x87901A10: lw          $s1, 0x1C($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X1C);
    // 0x87901A14: lw          $s2, 0x20($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X20);
    // 0x87901A18: lw          $s3, 0x24($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X24);
    // 0x87901A1C: lw          $s4, 0x28($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X28);
    // 0x87901A20: jr          $ra
    {
    gpr jr_target_87901A20 = ctx->r31;
    // 0x87901A24: addiu       $sp, $sp, 0x30
    ctx->r29 = ADD32(ctx->r29, 0X30);
    uint32_t jr_target_vram_87901A20 = U32(jr_target_87901A20);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[18];
    uint32_t jr_section_offset = jr_target_vram_87901A20 - jr_section_base;
    if (jr_section_base != 0x87900000u && jr_section_offset < 0x00006040u) {
    jr_target_vram_87901A20 = 0x87900000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_87901A20) {
    case 0x879019A0u: goto L_879019A0;
    case 0x879019B0u: goto L_879019B0;
    case 0x879019BCu: goto L_879019BC;
    case 0x87901A08u: goto L_87901A08;
    default: break;
    }
    if (jr_target_vram_87901A20 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_87901A20);
        return;
    }
    return;
    }
    // 0x87901A24: addiu       $sp, $sp, 0x30
    ctx->r29 = ADD32(ctx->r29, 0X30);
;}
RECOMP_FUNC void func_88600A04(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x88600A28u: goto L_88600A28;
        case 0x88600A34u: goto L_88600A34;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_88600A04:
    // 0x88600A04: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x88600A08: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    // 0x88600A0C: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x88600A10: lui         $a0, 0x8850
    ctx->r4 = S32(U32(RELOC_HI16(111, 0X7CC)) << 16);
    // 0x88600A14: sw          $a1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r5;
    // 0x88600A18: sw          $a2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r6;
    // 0x88600A1C: sw          $a3, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r7;
    // 0x88600A20: jal         0x800020E0
    ctx->r31 = 0x88600A28u;
    // 0x88600A24: addiu       $a0, $a0, 0x7CC
    ctx->r4 = ADD32(ctx->r4, (int16_t)RELOC_LO16(111, 0X7CC));
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    Memmap_GetFragmentVaddr(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x88600A28u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_88600A28;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x88600A28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_88600A28;
            case 0x88600A34u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_88600A34;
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
    // 0x88600A24: addiu       $a0, $a0, 0x7CC
    ctx->r4 = ADD32(ctx->r4, (int16_t)RELOC_LO16(111, 0X7CC));
    after_0:
L_88600A28:
    // 0x88600A28: lw          $a0, 0x18($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X18);
    // 0x88600A2C: jalr        $v0
    ctx->r31 = 0x88600A34u;
    // 0x88600A30: addiu       $a1, $zero, 0x2C
    ctx->r5 = ADD32(0, 0X2C);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(ctx->r2)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x88600A34u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_88600A34;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x88600A28u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_88600A28;
            case 0x88600A34u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_88600A34;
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
    // 0x88600A30: addiu       $a1, $zero, 0x2C
    ctx->r5 = ADD32(0, 0X2C);
    after_1:
L_88600A34:
    // 0x88600A34: lw          $a0, 0x18($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X18);
    // 0x88600A38: lui         $t6, 0x8860
    ctx->r14 = S32(U32(RELOC_HI16(115, 0XA64)) << 16);
    // 0x88600A3C: addiu       $t6, $t6, 0xA64
    ctx->r14 = ADD32(ctx->r14, (int16_t)RELOC_LO16(115, 0XA64));
    // 0x88600A40: sw          $t6, 0x18($a0)
    MEM_W(0X18, ctx->r4) = ctx->r14;
    // 0x88600A44: lw          $t7, 0x1C($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X1C);
    // 0x88600A48: sh          $t7, 0x10($a0)
    MEM_H(0X10, ctx->r4) = ctx->r15;
    // 0x88600A4C: lw          $t8, 0x20($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X20);
    // 0x88600A50: sh          $t8, 0x12($a0)
    MEM_H(0X12, ctx->r4) = ctx->r24;
    // 0x88600A54: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x88600A58: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x88600A5C: jr          $ra
    {
    gpr jr_target_88600A5C = ctx->r31;
    // 0x88600A60: nop

    uint32_t jr_target_vram_88600A5C = U32(jr_target_88600A5C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[115];
    uint32_t jr_section_offset = jr_target_vram_88600A5C - jr_section_base;
    if (jr_section_base != 0x88600000u && jr_section_offset < 0x0001C510u) {
    jr_target_vram_88600A5C = 0x88600000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_88600A5C) {
    case 0x88600A28u: goto L_88600A28;
    case 0x88600A34u: goto L_88600A34;
    default: break;
    }
    if (jr_target_vram_88600A5C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_88600A5C);
        return;
    }
    return;
    }
    // 0x88600A60: nop

;}
RECOMP_FUNC void func_869009E8(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_869009E8:
    // 0x869009E8: lhu         $t6, 0x8($a1)
    ctx->r14 = MEM_HU(ctx->r5, 0X8);
    // 0x869009EC: sh          $t6, 0x8($a0)
    MEM_H(0X8, ctx->r4) = ctx->r14;
    // 0x869009F0: lhu         $t7, 0x6($a1)
    ctx->r15 = MEM_HU(ctx->r5, 0X6);
    // 0x869009F4: sh          $t7, 0x6($a0)
    MEM_H(0X6, ctx->r4) = ctx->r15;
    // 0x869009F8: lwc1        $f4, 0x14($a1)
    ctx->f4.u32l = MEM_W(ctx->r5, 0X14);
    // 0x869009FC: swc1        $f4, 0x14($a0)
    MEM_W(0X14, ctx->r4) = ctx->f4.u32l;
    // 0x86900A00: lwc1        $f6, 0x18($a1)
    ctx->f6.u32l = MEM_W(ctx->r5, 0X18);
    // 0x86900A04: swc1        $f6, 0x18($a0)
    MEM_W(0X18, ctx->r4) = ctx->f6.u32l;
    // 0x86900A08: lwc1        $f8, 0x10($a1)
    ctx->f8.u32l = MEM_W(ctx->r5, 0X10);
    // 0x86900A0C: jr          $ra
    {
    gpr jr_target_86900A0C = ctx->r31;
    // 0x86900A10: swc1        $f8, 0x10($a0)
    MEM_W(0X10, ctx->r4) = ctx->f8.u32l;
    uint32_t jr_target_vram_86900A0C = U32(jr_target_86900A0C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[67];
    uint32_t jr_section_offset = jr_target_vram_86900A0C - jr_section_base;
    if (jr_section_base != 0x86900000u && jr_section_offset < 0x0000A610u) {
    jr_target_vram_86900A0C = 0x86900000u + jr_section_offset;
    }
    }
    if (jr_target_vram_86900A0C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_86900A0C);
        return;
    }
    return;
    }
    // 0x86900A10: swc1        $f8, 0x10($a0)
    MEM_W(0X10, ctx->r4) = ctx->f8.u32l;
;}
RECOMP_FUNC void func_84B0D194(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x84B0D264u: goto L_84B0D264;
        case 0x84B0D288u: goto L_84B0D288;
        case 0x84B0D2C0u: goto L_84B0D2C0;
        case 0x84B0D2F0u: goto L_84B0D2F0;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_84B0D194:
    // 0x84B0D194: addiu       $sp, $sp, -0x38
    ctx->r29 = ADD32(ctx->r29, -0X38);
    // 0x84B0D198: sw          $ra, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r31;
    // 0x84B0D19C: sw          $s6, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r22;
    // 0x84B0D1A0: sw          $s5, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r21;
    // 0x84B0D1A4: sw          $s4, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r20;
    // 0x84B0D1A8: sw          $s3, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r19;
    // 0x84B0D1AC: sw          $s2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r18;
    // 0x84B0D1B0: sw          $s1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r17;
    // 0x84B0D1B4: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x84B0D1B8: lb          $t6, 0x5A1($a0)
    ctx->r14 = MEM_B(ctx->r4, 0X5A1);
    // 0x84B0D1BC: or          $s3, $a0, $zero
    ctx->r19 = ctx->r4 | 0;
    // 0x84B0D1C0: addiu       $t7, $t6, 0x1
    ctx->r15 = ADD32(ctx->r14, 0X1);
    // 0x84B0D1C4: sb          $t7, 0x5A1($a0)
    MEM_B(0X5A1, ctx->r4) = ctx->r15;
    // 0x84B0D1C8: lb          $t8, 0x5A1($a0)
    ctx->r24 = MEM_B(ctx->r4, 0X5A1);
    // 0x84B0D1CC: slti        $at, $t8, 0x4
    ctx->r1 = SIGNED(ctx->r24) < 0X4 ? 1 : 0;
    // 0x84B0D1D0: bnel        $at, $zero, L_84B0D2F8
    if (ctx->r1 != 0) {
        // 0x84B0D1D4: lw          $ra, 0x34($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X34);
            goto L_84B0D2F8;
    }
    goto skip_0;
    // 0x84B0D1D4: lw          $ra, 0x34($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X34);
    skip_0:
    // 0x84B0D1D8: lw          $v0, 0x5A8($a0)
    ctx->r2 = MEM_W(ctx->r4, 0X5A8);
    // 0x84B0D1DC: lwc1        $f6, 0x5A4($a0)
    ctx->f6.u32l = MEM_W(ctx->r4, 0X5A4);
    // 0x84B0D1E0: lui         $at, 0x3F00
    ctx->r1 = S32(U32(0X3F00) << 16);
    // 0x84B0D1E4: lwc1        $f4, 0x28($v0)
    ctx->f4.u32l = MEM_W(ctx->r2, 0X28);
    // 0x84B0D1E8: mtc1        $at, $f16
    ctx->f16.u32l = ctx->r1;
    // 0x84B0D1EC: lui         $at, 0x41A0
    ctx->r1 = S32(U32(0X41A0) << 16);
    // 0x84B0D1F0: add.s       $f8, $f4, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = ctx->f4.fl + ctx->f6.fl;
    // 0x84B0D1F4: mtc1        $at, $f6
    ctx->f6.u32l = ctx->r1;
    // 0x84B0D1F8: or          $s1, $zero, $zero
    ctx->r17 = 0 | 0;
    // 0x84B0D1FC: addiu       $s0, $zero, 0x40
    ctx->r16 = ADD32(0, 0X40);
    // 0x84B0D200: swc1        $f8, 0x28($v0)
    MEM_W(0X28, ctx->r2) = ctx->f8.u32l;
    // 0x84B0D204: lwc1        $f10, 0x5A4($a0)
    ctx->f10.u32l = MEM_W(ctx->r4, 0X5A4);
    // 0x84B0D208: lw          $v0, 0x5A8($a0)
    ctx->r2 = MEM_W(ctx->r4, 0X5A8);
    // 0x84B0D20C: sub.s       $f18, $f10, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f18.fl = ctx->f10.fl - ctx->f16.fl;
    // 0x84B0D210: swc1        $f18, 0x5A4($a0)
    MEM_W(0X5A4, ctx->r4) = ctx->f18.u32l;
    // 0x84B0D214: lwc1        $f4, 0x24($v0)
    ctx->f4.u32l = MEM_W(ctx->r2, 0X24);
    // 0x84B0D218: sub.s       $f8, $f4, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = ctx->f4.fl - ctx->f6.fl;
    // 0x84B0D21C: swc1        $f8, 0x24($v0)
    MEM_W(0X24, ctx->r2) = ctx->f8.u32l;
    // 0x84B0D220: lw          $v0, 0x5A8($a0)
    ctx->r2 = MEM_W(ctx->r4, 0X5A8);
    // 0x84B0D224: lh          $t9, 0x22($v0)
    ctx->r25 = MEM_H(ctx->r2, 0X22);
    // 0x84B0D228: addiu       $t0, $t9, 0x400
    ctx->r8 = ADD32(ctx->r25, 0X400);
    // 0x84B0D22C: sh          $t0, 0x22($v0)
    MEM_H(0X22, ctx->r2) = ctx->r8;
    // 0x84B0D230: lb          $t1, 0x5A1($a0)
    ctx->r9 = MEM_B(ctx->r4, 0X5A1);
    // 0x84B0D234: slti        $at, $t1, 0xE
    ctx->r1 = SIGNED(ctx->r9) < 0XE ? 1 : 0;
    // 0x84B0D238: beql        $at, $zero, L_84B0D298
    if (ctx->r1 == 0) {
        // 0x84B0D23C: or          $s4, $zero, $zero
        ctx->r20 = 0 | 0;
            goto L_84B0D298;
    }
    goto skip_1;
    // 0x84B0D23C: or          $s4, $zero, $zero
    ctx->r20 = 0 | 0;
    skip_1:
    // 0x84B0D240: lb          $t2, 0x5A1($s3)
    ctx->r10 = MEM_B(ctx->r19, 0X5A1);
L_84B0D244:
    // 0x84B0D244: lw          $a2, 0x5A8($s3)
    ctx->r6 = MEM_W(ctx->r19, 0X5A8);
    // 0x84B0D248: lw          $a1, 0x5B8($s3)
    ctx->r5 = MEM_W(ctx->r19, 0X5B8);
    // 0x84B0D24C: sll         $t3, $t2, 7
    ctx->r11 = S32(ctx->r10 << 7);
    // 0x84B0D250: addu        $t4, $s3, $t3
    ctx->r12 = ADD32(ctx->r19, ctx->r11);
    // 0x84B0D254: addu        $a0, $t4, $s1
    ctx->r4 = ADD32(ctx->r12, ctx->r17);
    // 0x84B0D258: addiu       $a0, $a0, -0x160
    ctx->r4 = ADD32(ctx->r4, -0X160);
    // 0x84B0D25C: jal         0x84B0C6B4
    ctx->r31 = 0x84B0D264u;
    // 0x84B0D260: addiu       $a2, $a2, 0x24
    ctx->r6 = ADD32(ctx->r6, 0X24);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_84B0C6B4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84B0D264u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84B0D264;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84B0D264u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84B0D264;
            case 0x84B0D288u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84B0D288;
            case 0x84B0D2C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84B0D2C0;
            case 0x84B0D2F0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84B0D2F0;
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
    // 0x84B0D260: addiu       $a2, $a2, 0x24
    ctx->r6 = ADD32(ctx->r6, 0X24);
    after_0:
L_84B0D264:
    // 0x84B0D264: lb          $t5, 0x5A1($s3)
    ctx->r13 = MEM_B(ctx->r19, 0X5A1);
    // 0x84B0D268: lw          $a2, 0x5A8($s3)
    ctx->r6 = MEM_W(ctx->r19, 0X5A8);
    // 0x84B0D26C: lw          $a1, 0x5B8($s3)
    ctx->r5 = MEM_W(ctx->r19, 0X5B8);
    // 0x84B0D270: sll         $t6, $t5, 7
    ctx->r14 = S32(ctx->r13 << 7);
    // 0x84B0D274: addu        $t7, $s3, $t6
    ctx->r15 = ADD32(ctx->r19, ctx->r14);
    // 0x84B0D278: addu        $a0, $t7, $s1
    ctx->r4 = ADD32(ctx->r15, ctx->r17);
    // 0x84B0D27C: addiu       $a0, $a0, -0x120
    ctx->r4 = ADD32(ctx->r4, -0X120);
    // 0x84B0D280: jal         0x84B0C6B4
    ctx->r31 = 0x84B0D288u;
    // 0x84B0D284: addiu       $a2, $a2, 0x24
    ctx->r6 = ADD32(ctx->r6, 0X24);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_84B0C6B4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84B0D288u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84B0D288;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84B0D264u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84B0D264;
            case 0x84B0D288u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84B0D288;
            case 0x84B0D2C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84B0D2C0;
            case 0x84B0D2F0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84B0D2F0;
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
    // 0x84B0D284: addiu       $a2, $a2, 0x24
    ctx->r6 = ADD32(ctx->r6, 0X24);
    after_1:
L_84B0D288:
    // 0x84B0D288: addiu       $s1, $s1, 0x10
    ctx->r17 = ADD32(ctx->r17, 0X10);
    // 0x84B0D28C: bnel        $s1, $s0, L_84B0D244
    if (ctx->r17 != ctx->r16) {
        // 0x84B0D290: lb          $t2, 0x5A1($s3)
        ctx->r10 = MEM_B(ctx->r19, 0X5A1);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x84B0D28Cu)
            goto L_84B0D244;
    }
    goto skip_2;
    // 0x84B0D290: lb          $t2, 0x5A1($s3)
    ctx->r10 = MEM_B(ctx->r19, 0X5A1);
    skip_2:
    // 0x84B0D294: or          $s4, $zero, $zero
    ctx->r20 = 0 | 0;
L_84B0D298:
    // 0x84B0D298: or          $s5, $s3, $zero
    ctx->r21 = ctx->r19 | 0;
    // 0x84B0D29C: addiu       $s6, $zero, 0xA
    ctx->r22 = ADD32(0, 0XA);
    // 0x84B0D2A0: addiu       $s2, $zero, 0x80
    ctx->r18 = ADD32(0, 0X80);
L_84B0D2A4:
    // 0x84B0D2A4: or          $s1, $zero, $zero
    ctx->r17 = 0 | 0;
    // 0x84B0D2A8: or          $s0, $s5, $zero
    ctx->r16 = ctx->r21 | 0;
L_84B0D2AC:
    // 0x84B0D2AC: lh          $t8, 0xA6($s0)
    ctx->r24 = MEM_H(ctx->r16, 0XA6);
    // 0x84B0D2B0: bltzl       $t8, L_84B0D2C4
    if (SIGNED(ctx->r24) < 0) {
        // 0x84B0D2B4: addiu       $s1, $s1, 0x10
        ctx->r17 = ADD32(ctx->r17, 0X10);
            goto L_84B0D2C4;
    }
    goto skip_3;
    // 0x84B0D2B4: addiu       $s1, $s1, 0x10
    ctx->r17 = ADD32(ctx->r17, 0X10);
    skip_3:
    // 0x84B0D2B8: jal         0x84B0CC7C
    ctx->r31 = 0x84B0D2C0u;
    // 0x84B0D2BC: addiu       $a0, $s0, 0xA0
    ctx->r4 = ADD32(ctx->r16, 0XA0);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_84B0CC7C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84B0D2C0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84B0D2C0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84B0D264u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84B0D264;
            case 0x84B0D288u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84B0D288;
            case 0x84B0D2C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84B0D2C0;
            case 0x84B0D2F0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84B0D2F0;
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
    // 0x84B0D2BC: addiu       $a0, $s0, 0xA0
    ctx->r4 = ADD32(ctx->r16, 0XA0);
    after_2:
L_84B0D2C0:
    // 0x84B0D2C0: addiu       $s1, $s1, 0x10
    ctx->r17 = ADD32(ctx->r17, 0X10);
L_84B0D2C4:
    // 0x84B0D2C4: bne         $s1, $s2, L_84B0D2AC
    if (ctx->r17 != ctx->r18) {
        // 0x84B0D2C8: addiu       $s0, $s0, 0x10
        ctx->r16 = ADD32(ctx->r16, 0X10);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x84B0D2C4u)
            goto L_84B0D2AC;
    }
    // 0x84B0D2C8: addiu       $s0, $s0, 0x10
    ctx->r16 = ADD32(ctx->r16, 0X10);
    // 0x84B0D2CC: addiu       $s4, $s4, 0x1
    ctx->r20 = ADD32(ctx->r20, 0X1);
    // 0x84B0D2D0: bne         $s4, $s6, L_84B0D2A4
    if (ctx->r20 != ctx->r22) {
        // 0x84B0D2D4: addiu       $s5, $s5, 0x80
        ctx->r21 = ADD32(ctx->r21, 0X80);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x84B0D2D0u)
            goto L_84B0D2A4;
    }
    // 0x84B0D2D4: addiu       $s5, $s5, 0x80
    ctx->r21 = ADD32(ctx->r21, 0X80);
    // 0x84B0D2D8: lb          $v0, 0x5A1($s3)
    ctx->r2 = MEM_B(ctx->r19, 0X5A1);
    // 0x84B0D2DC: addiu       $at, $zero, 0x22
    ctx->r1 = ADD32(0, 0X22);
    // 0x84B0D2E0: bnel        $v0, $at, L_84B0D2F8
    if (ctx->r2 != ctx->r1) {
        // 0x84B0D2E4: lw          $ra, 0x34($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X34);
            goto L_84B0D2F8;
    }
    goto skip_4;
    // 0x84B0D2E4: lw          $ra, 0x34($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X34);
    skip_4:
    // 0x84B0D2E8: jal         0x84B00404
    ctx->r31 = 0x84B0D2F0u;
    // 0x84B0D2EC: lw          $a0, 0x5A8($s3)
    ctx->r4 = MEM_W(ctx->r19, 0X5A8);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_84B00404(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84B0D2F0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84B0D2F0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84B0D264u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84B0D264;
            case 0x84B0D288u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84B0D288;
            case 0x84B0D2C0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84B0D2C0;
            case 0x84B0D2F0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84B0D2F0;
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
    // 0x84B0D2EC: lw          $a0, 0x5A8($s3)
    ctx->r4 = MEM_W(ctx->r19, 0X5A8);
    after_3:
L_84B0D2F0:
    // 0x84B0D2F0: sb          $zero, 0x5A0($s3)
    MEM_B(0X5A0, ctx->r19) = 0;
    // 0x84B0D2F4: lw          $ra, 0x34($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X34);
L_84B0D2F8:
    // 0x84B0D2F8: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x84B0D2FC: lw          $s1, 0x1C($sp)
    ctx->r17 = MEM_W(ctx->r29, 0X1C);
    // 0x84B0D300: lw          $s2, 0x20($sp)
    ctx->r18 = MEM_W(ctx->r29, 0X20);
    // 0x84B0D304: lw          $s3, 0x24($sp)
    ctx->r19 = MEM_W(ctx->r29, 0X24);
    // 0x84B0D308: lw          $s4, 0x28($sp)
    ctx->r20 = MEM_W(ctx->r29, 0X28);
    // 0x84B0D30C: lw          $s5, 0x2C($sp)
    ctx->r21 = MEM_W(ctx->r29, 0X2C);
    // 0x84B0D310: lw          $s6, 0x30($sp)
    ctx->r22 = MEM_W(ctx->r29, 0X30);
    // 0x84B0D314: jr          $ra
    {
    gpr jr_target_84B0D314 = ctx->r31;
    // 0x84B0D318: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
    uint32_t jr_target_vram_84B0D314 = U32(jr_target_84B0D314);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[263];
    uint32_t jr_section_offset = jr_target_vram_84B0D314 - jr_section_base;
    if (jr_section_base != 0x84B00000u && jr_section_offset < 0x00019910u) {
    jr_target_vram_84B0D314 = 0x84B00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_84B0D314) {
    case 0x84B0D244u: goto L_84B0D244;
    case 0x84B0D264u: goto L_84B0D264;
    case 0x84B0D288u: goto L_84B0D288;
    case 0x84B0D298u: goto L_84B0D298;
    case 0x84B0D2A4u: goto L_84B0D2A4;
    case 0x84B0D2ACu: goto L_84B0D2AC;
    case 0x84B0D2C0u: goto L_84B0D2C0;
    case 0x84B0D2C4u: goto L_84B0D2C4;
    case 0x84B0D2F0u: goto L_84B0D2F0;
    case 0x84B0D2F8u: goto L_84B0D2F8;
    default: break;
    }
    if (jr_target_vram_84B0D314 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_84B0D314);
        return;
    }
    return;
    }
    // 0x84B0D318: addiu       $sp, $sp, 0x38
    ctx->r29 = ADD32(ctx->r29, 0X38);
;}
RECOMP_FUNC void func_8002ED78(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8002ED78:
    // 0x8002ED78: lbu         $v0, 0x0($a0)
    ctx->r2 = MEM_BU(ctx->r4, 0X0);
    // 0x8002ED7C: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8002ED80: bne         $a1, $at, L_8002EDC4
    if (ctx->r5 != ctx->r1) {
        // 0x8002ED84: addiu       $v0, $v0, -0x1
        ctx->r2 = ADD32(ctx->r2, -0X1);
            goto L_8002EDC4;
    }
    // 0x8002ED84: addiu       $v0, $v0, -0x1
    ctx->r2 = ADD32(ctx->r2, -0X1);
    // 0x8002ED88: sll         $t6, $v0, 2
    ctx->r14 = S32(ctx->r2 << 2);
    // 0x8002ED8C: subu        $t6, $t6, $v0
    ctx->r14 = SUB32(ctx->r14, ctx->r2);
    // 0x8002ED90: sll         $t6, $t6, 3
    ctx->r14 = S32(ctx->r14 << 3);
    // 0x8002ED94: lui         $t7, 0x8007
    ctx->r15 = S32(U32(0X8007) << 16);
    // 0x8002ED98: addiu       $t7, $t7, 0xFA0
    ctx->r15 = ADD32(ctx->r15, 0XFA0);
    // 0x8002ED9C: subu        $t6, $t6, $v0
    ctx->r14 = SUB32(ctx->r14, ctx->r2);
    // 0x8002EDA0: addu        $v1, $t6, $t7
    ctx->r3 = ADD32(ctx->r14, ctx->r15);
    // 0x8002EDA4: lbu         $a0, 0x7($v1)
    ctx->r4 = MEM_BU(ctx->r3, 0X7);
    // 0x8002EDA8: lbu         $t8, 0x6($v1)
    ctx->r24 = MEM_BU(ctx->r3, 0X6);
    // 0x8002EDAC: bne         $t8, $a0, L_8002EDBC
    if (ctx->r24 != ctx->r4) {
        // 0x8002EDB0: nop
    
            goto L_8002EDBC;
    }
    // 0x8002EDB0: nop

    // 0x8002EDB4: jr          $ra
    {
    gpr jr_target_8002EDB4 = ctx->r31;
    // 0x8002EDB8: addiu       $v0, $zero, -0x1
    ctx->r2 = ADD32(0, -0X1);
    uint32_t jr_target_vram_8002EDB4 = U32(jr_target_8002EDB4);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8002EDB4 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8002EDB4 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8002EDB4) {
    case 0x8002EDBCu: goto L_8002EDBC;
    case 0x8002EDC4u: goto L_8002EDC4;
    case 0x8002EDE0u: goto L_8002EDE0;
    default: break;
    }
    if (jr_target_vram_8002EDB4 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8002EDB4);
        return;
    }
    return;
    }
    // 0x8002EDB8: addiu       $v0, $zero, -0x1
    ctx->r2 = ADD32(0, -0X1);
L_8002EDBC:
    // 0x8002EDBC: b           L_8002EDE0
    // 0x8002EDC0: or          $v1, $a0, $zero
        ctx->r3 = ctx->r4 | 0;
            goto L_8002EDE0;
    // 0x8002EDC0: or          $v1, $a0, $zero
    ctx->r3 = ctx->r4 | 0;
L_8002EDC4:
    // 0x8002EDC4: sll         $t9, $v0, 2
    ctx->r25 = S32(ctx->r2 << 2);
    // 0x8002EDC8: subu        $t9, $t9, $v0
    ctx->r25 = SUB32(ctx->r25, ctx->r2);
    // 0x8002EDCC: sll         $t9, $t9, 3
    ctx->r25 = S32(ctx->r25 << 3);
    // 0x8002EDD0: subu        $t9, $t9, $v0
    ctx->r25 = SUB32(ctx->r25, ctx->r2);
    // 0x8002EDD4: lui         $v1, 0x8007
    ctx->r3 = S32(U32(0X8007) << 16);
    // 0x8002EDD8: addu        $v1, $v1, $t9
    ctx->r3 = ADD32(ctx->r3, ctx->r25);
    // 0x8002EDDC: lbu         $v1, 0xFA6($v1)
    ctx->r3 = MEM_BU(ctx->r3, 0XFA6);
L_8002EDE0:
    // 0x8002EDE0: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    // 0x8002EDE4: jr          $ra
    {
    gpr jr_target_8002EDE4 = ctx->r31;
    // 0x8002EDE8: nop

    uint32_t jr_target_vram_8002EDE4 = U32(jr_target_8002EDE4);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8002EDE4 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8002EDE4 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8002EDE4) {
    case 0x8002EDBCu: goto L_8002EDBC;
    case 0x8002EDC4u: goto L_8002EDC4;
    case 0x8002EDE0u: goto L_8002EDE0;
    default: break;
    }
    if (jr_target_vram_8002EDE4 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8002EDE4);
        return;
    }
    return;
    }
    // 0x8002EDE8: nop

;}
RECOMP_FUNC void func_84373A30(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x84373AF0u: goto L_84373AF0;
        case 0x84373B1Cu: goto L_84373B1C;
        case 0x84373B4Cu: goto L_84373B4C;
        case 0x84373B80u: goto L_84373B80;
        case 0x84373B8Cu: goto L_84373B8C;
        case 0x84373B98u: goto L_84373B98;
        case 0x84373C14u: goto L_84373C14;
        case 0x84373C20u: goto L_84373C20;
        case 0x84373C2Cu: goto L_84373C2C;
        case 0x84373C54u: goto L_84373C54;
        case 0x84373C60u: goto L_84373C60;
        case 0x84373C6Cu: goto L_84373C6C;
        case 0x84373CDCu: goto L_84373CDC;
        case 0x84373CE8u: goto L_84373CE8;
        case 0x84373CF4u: goto L_84373CF4;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_84373A30:
    // 0x84373A30: lui         $a0, 0x8439
    ctx->r4 = S32(U32(RELOC_HI16(259, 0X901A0)) << 16);
    // 0x84373A34: addiu       $a0, $a0, 0x1A0
    ctx->r4 = ADD32(ctx->r4, (int16_t)RELOC_LO16(259, 0X901A0));
    // 0x84373A38: lw          $v1, 0x0($a0)
    ctx->r3 = MEM_W(ctx->r4, 0X0);
    // 0x84373A3C: lui         $v0, 0x843C
    ctx->r2 = S32(U32(RELOC_HI16(259, 0XC523C)) << 16);
    // 0x84373A40: lw          $v0, 0x523C($v0)
    ctx->r2 = MEM_W(ctx->r2, (int16_t)RELOC_LO16(259, 0XC523C));
    // 0x84373A44: addiu       $sp, $sp, -0x20
    ctx->r29 = ADD32(ctx->r29, -0X20);
    // 0x84373A48: addiu       $t6, $v1, 0x88
    ctx->r14 = ADD32(ctx->r3, 0X88);
    // 0x84373A4C: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x84373A50: sw          $t6, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r14;
    // 0x84373A54: lbu         $t7, 0x4D($v0)
    ctx->r15 = MEM_BU(ctx->r2, 0X4D);
    // 0x84373A58: andi        $t8, $t7, 0x10
    ctx->r24 = ctx->r15 & 0X10;
    // 0x84373A5C: bne         $t8, $zero, L_84373C74
    if (ctx->r24 != 0) {
        // 0x84373A60: lui         $t7, 0x843C
        ctx->r15 = S32(U32(RELOC_HI16(259, 0XC5238)) << 16);
            goto L_84373C74;
    }
    // 0x84373A60: lui         $t7, 0x843C
    ctx->r15 = S32(U32(RELOC_HI16(259, 0XC5238)) << 16);
    // 0x84373A64: lbu         $t9, 0x15($v0)
    ctx->r25 = MEM_BU(ctx->r2, 0X15);
    // 0x84373A68: bne         $t9, $zero, L_84373C74
    if (ctx->r25 != 0) {
        // 0x84373A6C: nop
    
            goto L_84373C74;
    }
    // 0x84373A6C: nop

    // 0x84373A70: lbu         $t0, 0x1C($v0)
    ctx->r8 = MEM_BU(ctx->r2, 0X1C);
    // 0x84373A74: addiu       $a1, $zero, 0x3
    ctx->r5 = ADD32(0, 0X3);
    // 0x84373A78: beq         $a1, $t0, L_84373C74
    if (ctx->r5 == ctx->r8) {
        // 0x84373A7C: nop
    
            goto L_84373C74;
    }
    // 0x84373A7C: nop

    // 0x84373A80: lbu         $t1, 0x1D($v0)
    ctx->r9 = MEM_BU(ctx->r2, 0X1D);
    // 0x84373A84: lui         $t2, 0x843C
    ctx->r10 = S32(U32(RELOC_HI16(259, 0XC5238)) << 16);
    // 0x84373A88: beq         $a1, $t1, L_84373C74
    if (ctx->r5 == ctx->r9) {
        // 0x84373A8C: nop
    
            goto L_84373C74;
    }
    // 0x84373A8C: nop

    // 0x84373A90: lw          $t2, 0x5238($t2)
    ctx->r10 = MEM_W(ctx->r10, (int16_t)RELOC_LO16(259, 0XC5238));
    // 0x84373A94: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x84373A98: lbu         $v0, 0x45($t2)
    ctx->r2 = MEM_BU(ctx->r10, 0X45);
    // 0x84373A9C: beq         $v0, $at, L_84373AB4
    if (ctx->r2 == ctx->r1) {
        // 0x84373AA0: addiu       $at, $zero, 0x21
        ctx->r1 = ADD32(0, 0X21);
            goto L_84373AB4;
    }
    // 0x84373AA0: addiu       $at, $zero, 0x21
    ctx->r1 = ADD32(0, 0X21);
    // 0x84373AA4: beq         $v0, $at, L_84373B04
    if (ctx->r2 == ctx->r1) {
        // 0x84373AA8: lui         $t7, 0x8439
        ctx->r15 = S32(U32(RELOC_HI16(259, 0X90240)) << 16);
            goto L_84373B04;
    }
    // 0x84373AA8: lui         $t7, 0x8439
    ctx->r15 = S32(U32(RELOC_HI16(259, 0X90240)) << 16);
    // 0x84373AAC: b           L_84373B30
    // 0x84373AB0: addiu       $t0, $zero, 0x16
        ctx->r8 = ADD32(0, 0X16);
            goto L_84373B30;
    // 0x84373AB0: addiu       $t0, $zero, 0x16
    ctx->r8 = ADD32(0, 0X16);
L_84373AB4:
    // 0x84373AB4: lui         $v0, 0x8439
    ctx->r2 = S32(U32(RELOC_HI16(259, 0X90240)) << 16);
    // 0x84373AB8: lw          $v0, 0x240($v0)
    ctx->r2 = MEM_W(ctx->r2, (int16_t)RELOC_LO16(259, 0X90240));
    // 0x84373ABC: addiu       $at, $zero, 0x18
    ctx->r1 = ADD32(0, 0X18);
    // 0x84373AC0: lw          $t3, 0x48($v0)
    ctx->r11 = MEM_W(ctx->r2, 0X48);
    // 0x84373AC4: beql        $t3, $at, L_84373AE4
    if (ctx->r11 == ctx->r1) {
        // 0x84373AC8: addiu       $t6, $v1, 0x308
        ctx->r14 = ADD32(ctx->r3, 0X308);
            goto L_84373AE4;
    }
    goto skip_0;
    // 0x84373AC8: addiu       $t6, $v1, 0x308
    ctx->r14 = ADD32(ctx->r3, 0X308);
    skip_0:
    // 0x84373ACC: sw          $zero, 0x48($v0)
    MEM_W(0X48, ctx->r2) = 0;
    // 0x84373AD0: lw          $t4, 0x0($a0)
    ctx->r12 = MEM_W(ctx->r4, 0X0);
    // 0x84373AD4: addiu       $t5, $t4, 0x208
    ctx->r13 = ADD32(ctx->r12, 0X208);
    // 0x84373AD8: b           L_84373AE8
    // 0x84373ADC: sw          $t5, 0x1C($sp)
        MEM_W(0X1C, ctx->r29) = ctx->r13;
            goto L_84373AE8;
    // 0x84373ADC: sw          $t5, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r13;
    // 0x84373AE0: addiu       $t6, $v1, 0x308
    ctx->r14 = ADD32(ctx->r3, 0X308);
L_84373AE4:
    // 0x84373AE4: sw          $t6, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r14;
L_84373AE8:
    // 0x84373AE8: jal         0x8436F6D8
    ctx->r31 = 0x84373AF0u;
    // 0x84373AEC: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8436F6D8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84373AF0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84373AF0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84373AF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373AF0;
            case 0x84373B1Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B1C;
            case 0x84373B4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B4C;
            case 0x84373B80u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B80;
            case 0x84373B8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B8C;
            case 0x84373B98u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B98;
            case 0x84373C14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C14;
            case 0x84373C20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C20;
            case 0x84373C2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C2C;
            case 0x84373C54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C54;
            case 0x84373C60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C60;
            case 0x84373C6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C6C;
            case 0x84373CDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CDC;
            case 0x84373CE8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CE8;
            case 0x84373CF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CF4;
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
    // 0x84373AEC: nop

    after_0:
L_84373AF0:
    // 0x84373AF0: slti        $at, $v0, 0x34
    ctx->r1 = SIGNED(ctx->r2) < 0X34 ? 1 : 0;
    // 0x84373AF4: bne         $at, $zero, L_84373BA0
    if (ctx->r1 != 0) {
        // 0x84373AF8: nop
    
            goto L_84373BA0;
    }
    // 0x84373AF8: nop

    // 0x84373AFC: b           L_84373CF8
    // 0x84373B00: lw          $ra, 0x14($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X14);
            goto L_84373CF8;
    // 0x84373B00: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_84373B04:
    // 0x84373B04: lw          $t7, 0x240($t7)
    ctx->r15 = MEM_W(ctx->r15, (int16_t)RELOC_LO16(259, 0X90240));
    // 0x84373B08: sw          $zero, 0x48($t7)
    MEM_W(0X48, ctx->r15) = 0;
    // 0x84373B0C: lw          $t8, 0x0($a0)
    ctx->r24 = MEM_W(ctx->r4, 0X0);
    // 0x84373B10: addiu       $t9, $t8, 0x208
    ctx->r25 = ADD32(ctx->r24, 0X208);
    // 0x84373B14: jal         0x8436F6D8
    ctx->r31 = 0x84373B1Cu;
    // 0x84373B18: sw          $t9, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r25;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8436F6D8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84373B1Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84373B1C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84373AF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373AF0;
            case 0x84373B1Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B1C;
            case 0x84373B4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B4C;
            case 0x84373B80u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B80;
            case 0x84373B8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B8C;
            case 0x84373B98u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B98;
            case 0x84373C14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C14;
            case 0x84373C20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C20;
            case 0x84373C2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C2C;
            case 0x84373C54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C54;
            case 0x84373C60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C60;
            case 0x84373C6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C6C;
            case 0x84373CDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CDC;
            case 0x84373CE8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CE8;
            case 0x84373CF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CF4;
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
    // 0x84373B18: sw          $t9, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r25;
    after_1:
L_84373B1C:
    // 0x84373B1C: slti        $at, $v0, 0x67
    ctx->r1 = SIGNED(ctx->r2) < 0X67 ? 1 : 0;
    // 0x84373B20: bne         $at, $zero, L_84373BA0
    if (ctx->r1 != 0) {
        // 0x84373B24: nop
    
            goto L_84373BA0;
    }
    // 0x84373B24: nop

    // 0x84373B28: b           L_84373CF8
    // 0x84373B2C: lw          $ra, 0x14($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X14);
            goto L_84373CF8;
    // 0x84373B2C: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_84373B30:
    // 0x84373B30: lui         $t1, 0x8439
    ctx->r9 = S32(U32(RELOC_HI16(259, 0X90240)) << 16);
    // 0x84373B34: lw          $t1, 0x240($t1)
    ctx->r9 = MEM_W(ctx->r9, (int16_t)RELOC_LO16(259, 0X90240));
    // 0x84373B38: addiu       $t2, $zero, 0xA
    ctx->r10 = ADD32(0, 0XA);
    // 0x84373B3C: lui         $at, 0x843C
    ctx->r1 = S32(U32(RELOC_HI16(259, 0XC4DEC)) << 16);
    // 0x84373B40: sw          $t0, 0x48($t1)
    MEM_W(0X48, ctx->r9) = ctx->r8;
    // 0x84373B44: jal         0x843708CC
    ctx->r31 = 0x84373B4Cu;
    // 0x84373B48: sw          $t2, 0x4DEC($at)
    MEM_W((int16_t)RELOC_LO16(259, 0XC4DEC), ctx->r1) = ctx->r10;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_843708CC(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84373B4Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84373B4C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84373AF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373AF0;
            case 0x84373B1Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B1C;
            case 0x84373B4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B4C;
            case 0x84373B80u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B80;
            case 0x84373B8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B8C;
            case 0x84373B98u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B98;
            case 0x84373C14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C14;
            case 0x84373C20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C20;
            case 0x84373C2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C2C;
            case 0x84373C54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C54;
            case 0x84373C60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C60;
            case 0x84373C6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C6C;
            case 0x84373CDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CDC;
            case 0x84373CE8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CE8;
            case 0x84373CF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CF4;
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
    // 0x84373B48: sw          $t2, 0x4DEC($at)
    MEM_W((int16_t)RELOC_LO16(259, 0XC4DEC), ctx->r1) = ctx->r10;
    after_2:
L_84373B4C:
    // 0x84373B4C: lui         $t3, 0x843C
    ctx->r11 = S32(U32(RELOC_HI16(259, 0XC4DA4)) << 16);
    // 0x84373B50: lbu         $t3, 0x4DA4($t3)
    ctx->r11 = MEM_BU(ctx->r11, (int16_t)RELOC_LO16(259, 0XC4DA4));
    // 0x84373B54: lui         $t4, 0x8439
    ctx->r12 = S32(U32(RELOC_HI16(259, 0X90240)) << 16);
    // 0x84373B58: beq         $t3, $zero, L_84373BA0
    if (ctx->r11 == 0) {
        // 0x84373B5C: nop
    
            goto L_84373BA0;
    }
    // 0x84373B5C: nop

    // 0x84373B60: lw          $t4, 0x240($t4)
    ctx->r12 = MEM_W(ctx->r12, (int16_t)RELOC_LO16(259, 0X90240));
    // 0x84373B64: lui         $a0, 0x8439
    ctx->r4 = S32(U32(RELOC_HI16(259, 0X90010)) << 16);
    // 0x84373B68: lhu         $v1, 0x2C($t4)
    ctx->r3 = MEM_HU(ctx->r12, 0X2C);
    // 0x84373B6C: sltiu       $v1, $v1, 0x1
    ctx->r3 = ctx->r3 < 0X1 ? 1 : 0;
    // 0x84373B70: sll         $t5, $v1, 2
    ctx->r13 = S32(ctx->r3 << 2);
    // 0x84373B74: addu        $a0, $a0, $t5
    ctx->r4 = ADD32(ctx->r4, ctx->r13);
    // 0x84373B78: jal         0x8430862C
    ctx->r31 = 0x84373B80u;
    // 0x84373B7C: lw          $a0, 0x10($a0)
    ctx->r4 = MEM_W(ctx->r4, (int16_t)RELOC_LO16(259, 0X90010));
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8430862C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84373B80u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84373B80;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84373AF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373AF0;
            case 0x84373B1Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B1C;
            case 0x84373B4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B4C;
            case 0x84373B80u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B80;
            case 0x84373B8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B8C;
            case 0x84373B98u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B98;
            case 0x84373C14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C14;
            case 0x84373C20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C20;
            case 0x84373C2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C2C;
            case 0x84373C54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C54;
            case 0x84373C60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C60;
            case 0x84373C6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C6C;
            case 0x84373CDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CDC;
            case 0x84373CE8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CE8;
            case 0x84373CF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CF4;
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
    // 0x84373B7C: lw          $a0, 0x10($a0)
    ctx->r4 = MEM_W(ctx->r4, (int16_t)RELOC_LO16(259, 0X90010));
    after_3:
L_84373B80:
    // 0x84373B80: addiu       $a0, $zero, 0x19
    ctx->r4 = ADD32(0, 0X19);
    // 0x84373B84: jal         0x8002D5D4
    ctx->r31 = 0x84373B8Cu;
    // 0x84373B88: or          $a1, $v0, $zero
    ctx->r5 = ctx->r2 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8002D5D4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84373B8Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84373B8C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84373AF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373AF0;
            case 0x84373B1Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B1C;
            case 0x84373B4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B4C;
            case 0x84373B80u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B80;
            case 0x84373B8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B8C;
            case 0x84373B98u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B98;
            case 0x84373C14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C14;
            case 0x84373C20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C20;
            case 0x84373C2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C2C;
            case 0x84373C54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C54;
            case 0x84373C60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C60;
            case 0x84373C6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C6C;
            case 0x84373CDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CDC;
            case 0x84373CE8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CE8;
            case 0x84373CF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CF4;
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
    // 0x84373B88: or          $a1, $v0, $zero
    ctx->r5 = ctx->r2 | 0;
    after_4:
L_84373B8C:
    // 0x84373B8C: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    // 0x84373B90: jal         0x843179F4
    ctx->r31 = 0x84373B98u;
    // 0x84373B94: addiu       $a1, $zero, -0x7D
    ctx->r5 = ADD32(0, -0X7D);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_843179F4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84373B98u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84373B98;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84373AF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373AF0;
            case 0x84373B1Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B1C;
            case 0x84373B4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B4C;
            case 0x84373B80u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B80;
            case 0x84373B8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B8C;
            case 0x84373B98u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B98;
            case 0x84373C14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C14;
            case 0x84373C20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C20;
            case 0x84373C2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C2C;
            case 0x84373C54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C54;
            case 0x84373C60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C60;
            case 0x84373C6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C6C;
            case 0x84373CDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CDC;
            case 0x84373CE8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CE8;
            case 0x84373CF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CF4;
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
    // 0x84373B94: addiu       $a1, $zero, -0x7D
    ctx->r5 = ADD32(0, -0X7D);
    after_5:
L_84373B98:
    // 0x84373B98: b           L_84373CF8
    // 0x84373B9C: lw          $ra, 0x14($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X14);
            goto L_84373CF8;
    // 0x84373B9C: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_84373BA0:
    // 0x84373BA0: lui         $v0, 0x843C
    ctx->r2 = S32(U32(RELOC_HI16(259, 0XC523C)) << 16);
    // 0x84373BA4: lw          $v0, 0x523C($v0)
    ctx->r2 = MEM_W(ctx->r2, (int16_t)RELOC_LO16(259, 0XC523C));
    // 0x84373BA8: lui         $t8, 0x843C
    ctx->r24 = S32(U32(RELOC_HI16(259, 0XC5238)) << 16);
    // 0x84373BAC: addiu       $at, $zero, 0x5C
    ctx->r1 = ADD32(0, 0X5C);
    // 0x84373BB0: lbu         $t6, 0x15($v0)
    ctx->r14 = MEM_BU(ctx->r2, 0X15);
    // 0x84373BB4: lui         $t5, 0x8439
    ctx->r13 = S32(U32(RELOC_HI16(259, 0X90240)) << 16);
    // 0x84373BB8: ori         $t7, $t6, 0x8
    ctx->r15 = ctx->r14 | 0X8;
    // 0x84373BBC: sb          $t7, 0x15($v0)
    MEM_B(0X15, ctx->r2) = ctx->r15;
    // 0x84373BC0: lw          $t8, 0x5238($t8)
    ctx->r24 = MEM_W(ctx->r24, (int16_t)RELOC_LO16(259, 0XC5238));
    // 0x84373BC4: lui         $v0, 0x843C
    ctx->r2 = S32(U32(RELOC_HI16(259, 0XC523C)) << 16);
    // 0x84373BC8: lbu         $t9, 0x44($t8)
    ctx->r25 = MEM_BU(ctx->r24, 0X44);
    // 0x84373BCC: bne         $t9, $at, L_84373C34
    if (ctx->r25 != ctx->r1) {
        // 0x84373BD0: nop
    
            goto L_84373C34;
    }
    // 0x84373BD0: nop

    // 0x84373BD4: lw          $v0, 0x523C($v0)
    ctx->r2 = MEM_W(ctx->r2, (int16_t)RELOC_LO16(259, 0XC523C));
    // 0x84373BD8: lui         $t2, 0x843C
    ctx->r10 = S32(U32(RELOC_HI16(259, 0XC523C)) << 16);
    // 0x84373BDC: lui         $t3, 0x8439
    ctx->r11 = S32(U32(RELOC_HI16(259, 0X90240)) << 16);
    // 0x84373BE0: lbu         $t0, 0x4E($v0)
    ctx->r8 = MEM_BU(ctx->r2, 0X4E);
    // 0x84373BE4: lui         $a0, 0x8439
    ctx->r4 = S32(U32(RELOC_HI16(259, 0X90010)) << 16);
    // 0x84373BE8: ori         $t1, $t0, 0x1
    ctx->r9 = ctx->r8 | 0X1;
    // 0x84373BEC: sb          $t1, 0x4E($v0)
    MEM_B(0X4E, ctx->r2) = ctx->r9;
    // 0x84373BF0: lw          $t2, 0x523C($t2)
    ctx->r10 = MEM_W(ctx->r10, (int16_t)RELOC_LO16(259, 0XC523C));
    // 0x84373BF4: sb          $zero, 0x51($t2)
    MEM_B(0X51, ctx->r10) = 0;
    // 0x84373BF8: lw          $t3, 0x240($t3)
    ctx->r11 = MEM_W(ctx->r11, (int16_t)RELOC_LO16(259, 0X90240));
    // 0x84373BFC: lhu         $v1, 0x2C($t3)
    ctx->r3 = MEM_HU(ctx->r11, 0X2C);
    // 0x84373C00: sltiu       $v1, $v1, 0x1
    ctx->r3 = ctx->r3 < 0X1 ? 1 : 0;
    // 0x84373C04: sll         $t4, $v1, 2
    ctx->r12 = S32(ctx->r3 << 2);
    // 0x84373C08: addu        $a0, $a0, $t4
    ctx->r4 = ADD32(ctx->r4, ctx->r12);
    // 0x84373C0C: jal         0x8430862C
    ctx->r31 = 0x84373C14u;
    // 0x84373C10: lw          $a0, 0x10($a0)
    ctx->r4 = MEM_W(ctx->r4, (int16_t)RELOC_LO16(259, 0X90010));
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8430862C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84373C14u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84373C14;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84373AF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373AF0;
            case 0x84373B1Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B1C;
            case 0x84373B4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B4C;
            case 0x84373B80u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B80;
            case 0x84373B8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B8C;
            case 0x84373B98u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B98;
            case 0x84373C14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C14;
            case 0x84373C20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C20;
            case 0x84373C2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C2C;
            case 0x84373C54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C54;
            case 0x84373C60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C60;
            case 0x84373C6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C6C;
            case 0x84373CDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CDC;
            case 0x84373CE8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CE8;
            case 0x84373CF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CF4;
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
    // 0x84373C10: lw          $a0, 0x10($a0)
    ctx->r4 = MEM_W(ctx->r4, (int16_t)RELOC_LO16(259, 0X90010));
    after_6:
L_84373C14:
    // 0x84373C14: addiu       $a0, $zero, 0x19
    ctx->r4 = ADD32(0, 0X19);
    // 0x84373C18: jal         0x8002D5D4
    ctx->r31 = 0x84373C20u;
    // 0x84373C1C: or          $a1, $v0, $zero
    ctx->r5 = ctx->r2 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8002D5D4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84373C20u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84373C20;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84373AF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373AF0;
            case 0x84373B1Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B1C;
            case 0x84373B4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B4C;
            case 0x84373B80u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B80;
            case 0x84373B8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B8C;
            case 0x84373B98u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B98;
            case 0x84373C14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C14;
            case 0x84373C20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C20;
            case 0x84373C2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C2C;
            case 0x84373C54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C54;
            case 0x84373C60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C60;
            case 0x84373C6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C6C;
            case 0x84373CDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CDC;
            case 0x84373CE8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CE8;
            case 0x84373CF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CF4;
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
    // 0x84373C1C: or          $a1, $v0, $zero
    ctx->r5 = ctx->r2 | 0;
    after_7:
L_84373C20:
    // 0x84373C20: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    // 0x84373C24: jal         0x843179F4
    ctx->r31 = 0x84373C2Cu;
    // 0x84373C28: addiu       $a1, $zero, -0x7C
    ctx->r5 = ADD32(0, -0X7C);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_843179F4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84373C2Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84373C2C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84373AF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373AF0;
            case 0x84373B1Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B1C;
            case 0x84373B4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B4C;
            case 0x84373B80u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B80;
            case 0x84373B8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B8C;
            case 0x84373B98u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B98;
            case 0x84373C14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C14;
            case 0x84373C20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C20;
            case 0x84373C2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C2C;
            case 0x84373C54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C54;
            case 0x84373C60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C60;
            case 0x84373C6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C6C;
            case 0x84373CDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CDC;
            case 0x84373CE8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CE8;
            case 0x84373CF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CF4;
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
    // 0x84373C28: addiu       $a1, $zero, -0x7C
    ctx->r5 = ADD32(0, -0X7C);
    after_8:
L_84373C2C:
    // 0x84373C2C: b           L_84373CF8
    // 0x84373C30: lw          $ra, 0x14($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X14);
            goto L_84373CF8;
    // 0x84373C30: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_84373C34:
    // 0x84373C34: lw          $t5, 0x240($t5)
    ctx->r13 = MEM_W(ctx->r13, (int16_t)RELOC_LO16(259, 0X90240));
    // 0x84373C38: lui         $a0, 0x8439
    ctx->r4 = S32(U32(RELOC_HI16(259, 0X90010)) << 16);
    // 0x84373C3C: lhu         $v1, 0x2C($t5)
    ctx->r3 = MEM_HU(ctx->r13, 0X2C);
    // 0x84373C40: sltiu       $v1, $v1, 0x1
    ctx->r3 = ctx->r3 < 0X1 ? 1 : 0;
    // 0x84373C44: sll         $t6, $v1, 2
    ctx->r14 = S32(ctx->r3 << 2);
    // 0x84373C48: addu        $a0, $a0, $t6
    ctx->r4 = ADD32(ctx->r4, ctx->r14);
    // 0x84373C4C: jal         0x8430862C
    ctx->r31 = 0x84373C54u;
    // 0x84373C50: lw          $a0, 0x10($a0)
    ctx->r4 = MEM_W(ctx->r4, (int16_t)RELOC_LO16(259, 0X90010));
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8430862C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84373C54u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84373C54;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84373AF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373AF0;
            case 0x84373B1Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B1C;
            case 0x84373B4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B4C;
            case 0x84373B80u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B80;
            case 0x84373B8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B8C;
            case 0x84373B98u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B98;
            case 0x84373C14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C14;
            case 0x84373C20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C20;
            case 0x84373C2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C2C;
            case 0x84373C54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C54;
            case 0x84373C60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C60;
            case 0x84373C6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C6C;
            case 0x84373CDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CDC;
            case 0x84373CE8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CE8;
            case 0x84373CF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CF4;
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
    // 0x84373C50: lw          $a0, 0x10($a0)
    ctx->r4 = MEM_W(ctx->r4, (int16_t)RELOC_LO16(259, 0X90010));
    after_9:
L_84373C54:
    // 0x84373C54: addiu       $a0, $zero, 0x19
    ctx->r4 = ADD32(0, 0X19);
    // 0x84373C58: jal         0x8002D5D4
    ctx->r31 = 0x84373C60u;
    // 0x84373C5C: or          $a1, $v0, $zero
    ctx->r5 = ctx->r2 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8002D5D4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84373C60u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84373C60;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84373AF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373AF0;
            case 0x84373B1Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B1C;
            case 0x84373B4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B4C;
            case 0x84373B80u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B80;
            case 0x84373B8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B8C;
            case 0x84373B98u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B98;
            case 0x84373C14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C14;
            case 0x84373C20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C20;
            case 0x84373C2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C2C;
            case 0x84373C54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C54;
            case 0x84373C60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C60;
            case 0x84373C6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C6C;
            case 0x84373CDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CDC;
            case 0x84373CE8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CE8;
            case 0x84373CF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CF4;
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
    // 0x84373C5C: or          $a1, $v0, $zero
    ctx->r5 = ctx->r2 | 0;
    after_10:
L_84373C60:
    // 0x84373C60: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    // 0x84373C64: jal         0x843179F4
    ctx->r31 = 0x84373C6Cu;
    // 0x84373C68: addiu       $a1, $zero, -0x7B
    ctx->r5 = ADD32(0, -0X7B);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_843179F4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84373C6Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84373C6C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84373AF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373AF0;
            case 0x84373B1Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B1C;
            case 0x84373B4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B4C;
            case 0x84373B80u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B80;
            case 0x84373B8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B8C;
            case 0x84373B98u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B98;
            case 0x84373C14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C14;
            case 0x84373C20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C20;
            case 0x84373C2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C2C;
            case 0x84373C54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C54;
            case 0x84373C60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C60;
            case 0x84373C6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C6C;
            case 0x84373CDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CDC;
            case 0x84373CE8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CE8;
            case 0x84373CF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CF4;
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
        goto after_11;
    // 0x84373C68: addiu       $a1, $zero, -0x7B
    ctx->r5 = ADD32(0, -0X7B);
    after_11:
L_84373C6C:
    // 0x84373C6C: b           L_84373CF8
    // 0x84373C70: lw          $ra, 0x14($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X14);
            goto L_84373CF8;
    // 0x84373C70: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_84373C74:
    // 0x84373C74: lw          $t7, 0x5238($t7)
    ctx->r15 = MEM_W(ctx->r15, (int16_t)RELOC_LO16(259, 0XC5238));
    // 0x84373C78: addiu       $at, $zero, 0x42
    ctx->r1 = ADD32(0, 0X42);
    // 0x84373C7C: lui         $v0, 0x8439
    ctx->r2 = S32(U32(RELOC_HI16(259, 0X90240)) << 16);
    // 0x84373C80: lbu         $t8, 0x45($t7)
    ctx->r24 = MEM_BU(ctx->r15, 0X45);
    // 0x84373C84: bnel        $t8, $at, L_84373CF8
    if (ctx->r24 != ctx->r1) {
        // 0x84373C88: lw          $ra, 0x14($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X14);
            goto L_84373CF8;
    }
    goto skip_1;
    // 0x84373C88: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    skip_1:
    // 0x84373C8C: lw          $v0, 0x240($v0)
    ctx->r2 = MEM_W(ctx->r2, (int16_t)RELOC_LO16(259, 0X90240));
    // 0x84373C90: addiu       $at, $zero, 0x18
    ctx->r1 = ADD32(0, 0X18);
    // 0x84373C94: addiu       $t0, $zero, 0x1
    ctx->r8 = ADD32(0, 0X1);
    // 0x84373C98: lw          $t9, 0x48($v0)
    ctx->r25 = MEM_W(ctx->r2, 0X48);
    // 0x84373C9C: addiu       $t1, $zero, 0x16
    ctx->r9 = ADD32(0, 0X16);
    // 0x84373CA0: beq         $t9, $at, L_84373CC0
    if (ctx->r25 == ctx->r1) {
        // 0x84373CA4: lui         $at, 0x843C
        ctx->r1 = S32(U32(RELOC_HI16(259, 0XC4DA4)) << 16);
            goto L_84373CC0;
    }
    // 0x84373CA4: lui         $at, 0x843C
    ctx->r1 = S32(U32(RELOC_HI16(259, 0XC4DA4)) << 16);
    // 0x84373CA8: sb          $t0, 0x4DA4($at)
    MEM_B((int16_t)RELOC_LO16(259, 0XC4DA4), ctx->r1) = ctx->r8;
    // 0x84373CAC: sw          $t1, 0x48($v0)
    MEM_W(0X48, ctx->r2) = ctx->r9;
    // 0x84373CB0: lui         $v0, 0x8439
    ctx->r2 = S32(U32(RELOC_HI16(259, 0X90240)) << 16);
    // 0x84373CB4: lui         $at, 0x843C
    ctx->r1 = S32(U32(RELOC_HI16(259, 0XC4E44)) << 16);
    // 0x84373CB8: sb          $zero, 0x4E44($at)
    MEM_B((int16_t)RELOC_LO16(259, 0XC4E44), ctx->r1) = 0;
    // 0x84373CBC: lw          $v0, 0x240($v0)
    ctx->r2 = MEM_W(ctx->r2, (int16_t)RELOC_LO16(259, 0X90240));
L_84373CC0:
    // 0x84373CC0: lhu         $v1, 0x2C($v0)
    ctx->r3 = MEM_HU(ctx->r2, 0X2C);
    // 0x84373CC4: lui         $a0, 0x8439
    ctx->r4 = S32(U32(RELOC_HI16(259, 0X90010)) << 16);
    // 0x84373CC8: sltiu       $v1, $v1, 0x1
    ctx->r3 = ctx->r3 < 0X1 ? 1 : 0;
    // 0x84373CCC: sll         $t2, $v1, 2
    ctx->r10 = S32(ctx->r3 << 2);
    // 0x84373CD0: addu        $a0, $a0, $t2
    ctx->r4 = ADD32(ctx->r4, ctx->r10);
    // 0x84373CD4: jal         0x8430862C
    ctx->r31 = 0x84373CDCu;
    // 0x84373CD8: lw          $a0, 0x10($a0)
    ctx->r4 = MEM_W(ctx->r4, (int16_t)RELOC_LO16(259, 0X90010));
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8430862C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84373CDCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84373CDC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84373AF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373AF0;
            case 0x84373B1Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B1C;
            case 0x84373B4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B4C;
            case 0x84373B80u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B80;
            case 0x84373B8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B8C;
            case 0x84373B98u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B98;
            case 0x84373C14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C14;
            case 0x84373C20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C20;
            case 0x84373C2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C2C;
            case 0x84373C54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C54;
            case 0x84373C60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C60;
            case 0x84373C6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C6C;
            case 0x84373CDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CDC;
            case 0x84373CE8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CE8;
            case 0x84373CF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CF4;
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
        goto after_12;
    // 0x84373CD8: lw          $a0, 0x10($a0)
    ctx->r4 = MEM_W(ctx->r4, (int16_t)RELOC_LO16(259, 0X90010));
    after_12:
L_84373CDC:
    // 0x84373CDC: addiu       $a0, $zero, 0x19
    ctx->r4 = ADD32(0, 0X19);
    // 0x84373CE0: jal         0x8002D5D4
    ctx->r31 = 0x84373CE8u;
    // 0x84373CE4: or          $a1, $v0, $zero
    ctx->r5 = ctx->r2 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8002D5D4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84373CE8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84373CE8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84373AF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373AF0;
            case 0x84373B1Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B1C;
            case 0x84373B4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B4C;
            case 0x84373B80u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B80;
            case 0x84373B8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B8C;
            case 0x84373B98u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B98;
            case 0x84373C14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C14;
            case 0x84373C20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C20;
            case 0x84373C2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C2C;
            case 0x84373C54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C54;
            case 0x84373C60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C60;
            case 0x84373C6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C6C;
            case 0x84373CDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CDC;
            case 0x84373CE8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CE8;
            case 0x84373CF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CF4;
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
        goto after_13;
    // 0x84373CE4: or          $a1, $v0, $zero
    ctx->r5 = ctx->r2 | 0;
    after_13:
L_84373CE8:
    // 0x84373CE8: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    // 0x84373CEC: jal         0x843179F4
    ctx->r31 = 0x84373CF4u;
    // 0x84373CF0: addiu       $a1, $zero, -0x7A
    ctx->r5 = ADD32(0, -0X7A);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_843179F4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84373CF4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84373CF4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84373AF0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373AF0;
            case 0x84373B1Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B1C;
            case 0x84373B4Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B4C;
            case 0x84373B80u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B80;
            case 0x84373B8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B8C;
            case 0x84373B98u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373B98;
            case 0x84373C14u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C14;
            case 0x84373C20u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C20;
            case 0x84373C2Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C2C;
            case 0x84373C54u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C54;
            case 0x84373C60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C60;
            case 0x84373C6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373C6C;
            case 0x84373CDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CDC;
            case 0x84373CE8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CE8;
            case 0x84373CF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84373CF4;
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
        goto after_14;
    // 0x84373CF0: addiu       $a1, $zero, -0x7A
    ctx->r5 = ADD32(0, -0X7A);
    after_14:
L_84373CF4:
    // 0x84373CF4: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
L_84373CF8:
    // 0x84373CF8: addiu       $sp, $sp, 0x20
    ctx->r29 = ADD32(ctx->r29, 0X20);
    // 0x84373CFC: jr          $ra
    {
    gpr jr_target_84373CFC = ctx->r31;
    // 0x84373D00: nop

    uint32_t jr_target_vram_84373CFC = U32(jr_target_84373CFC);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_84373CFC - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_84373CFC = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_84373CFC) {
    case 0x84373AB4u: goto L_84373AB4;
    case 0x84373AE4u: goto L_84373AE4;
    case 0x84373AE8u: goto L_84373AE8;
    case 0x84373AF0u: goto L_84373AF0;
    case 0x84373B04u: goto L_84373B04;
    case 0x84373B1Cu: goto L_84373B1C;
    case 0x84373B30u: goto L_84373B30;
    case 0x84373B4Cu: goto L_84373B4C;
    case 0x84373B80u: goto L_84373B80;
    case 0x84373B8Cu: goto L_84373B8C;
    case 0x84373B98u: goto L_84373B98;
    case 0x84373BA0u: goto L_84373BA0;
    case 0x84373C14u: goto L_84373C14;
    case 0x84373C20u: goto L_84373C20;
    case 0x84373C2Cu: goto L_84373C2C;
    case 0x84373C34u: goto L_84373C34;
    case 0x84373C54u: goto L_84373C54;
    case 0x84373C60u: goto L_84373C60;
    case 0x84373C6Cu: goto L_84373C6C;
    case 0x84373C74u: goto L_84373C74;
    case 0x84373CC0u: goto L_84373CC0;
    case 0x84373CDCu: goto L_84373CDC;
    case 0x84373CE8u: goto L_84373CE8;
    case 0x84373CF4u: goto L_84373CF4;
    case 0x84373CF8u: goto L_84373CF8;
    default: break;
    }
    if (jr_target_vram_84373CFC != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_84373CFC);
        return;
    }
    return;
    }
    // 0x84373D00: nop

;}
RECOMP_FUNC void func_8434A18C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8434A1A8u: goto L_8434A1A8;
        case 0x8434A1C4u: goto L_8434A1C4;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8434A18C:
    // 0x8434A18C: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x8434A190: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8434A194: bne         $a0, $at, L_8434A1C4
    if (ctx->r4 != ctx->r1) {
        // 0x8434A198: sw          $ra, 0x14($sp)
        MEM_W(0X14, ctx->r29) = ctx->r31;
            goto L_8434A1C4;
    }
    // 0x8434A198: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8434A19C: addiu       $a0, $zero, 0xF0
    ctx->r4 = ADD32(0, 0XF0);
    // 0x8434A1A0: jal         0x80005F5C
    ctx->r31 = 0x8434A1A8u;
    // 0x8434A1A4: sw          $a1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r5;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80005F5C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8434A1A8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8434A1A8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8434A1A8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8434A1A8;
            case 0x8434A1C4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8434A1C4;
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
    // 0x8434A1A4: sw          $a1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r5;
    after_0:
L_8434A1A8:
    // 0x8434A1A8: lw          $a3, 0x1C($sp)
    ctx->r7 = MEM_W(ctx->r29, 0X1C);
    // 0x8434A1AC: lui         $a2, 0x8007
    ctx->r6 = S32(U32(0X8007) << 16);
    // 0x8434A1B0: or          $a0, $v0, $zero
    ctx->r4 = ctx->r2 | 0;
    // 0x8434A1B4: sw          $v0, 0x18($a3)
    MEM_W(0X18, ctx->r7) = ctx->r2;
    // 0x8434A1B8: lhu         $a2, -0xF7C($a2)
    ctx->r6 = MEM_HU(ctx->r6, -0XF7C);
    // 0x8434A1BC: jal         0x84349FC8
    ctx->r31 = 0x8434A1C4u;
    // 0x8434A1C0: lw          $a1, 0x14($a3)
    ctx->r5 = MEM_W(ctx->r7, 0X14);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_84349FC8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8434A1C4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8434A1C4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8434A1A8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8434A1A8;
            case 0x8434A1C4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8434A1C4;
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
    // 0x8434A1C0: lw          $a1, 0x14($a3)
    ctx->r5 = MEM_W(ctx->r7, 0X14);
    after_1:
L_8434A1C4:
    // 0x8434A1C4: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8434A1C8: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x8434A1CC: jr          $ra
    {
    gpr jr_target_8434A1CC = ctx->r31;
    // 0x8434A1D0: nop

    uint32_t jr_target_vram_8434A1CC = U32(jr_target_8434A1CC);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_8434A1CC - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_8434A1CC = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8434A1CC) {
    case 0x8434A1A8u: goto L_8434A1A8;
    case 0x8434A1C4u: goto L_8434A1C4;
    default: break;
    }
    if (jr_target_vram_8434A1CC != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8434A1CC);
        return;
    }
    return;
    }
    // 0x8434A1D0: nop

;}
RECOMP_FUNC void func_8120C344(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8120C34Cu: goto L_8120C34C;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8120C344:
    // 0x8120C344: jal         0x8120A6A0
    ctx->r31 = 0x8120C34Cu;
    // 0x8120C348: andi        $t0, $s5, 0xFFFF
    ctx->r8 = ctx->r21 & 0XFFFF;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8120A6A0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8120C34Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8120C34C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8120C34Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8120C34C;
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
    // 0x8120C348: andi        $t0, $s5, 0xFFFF
    ctx->r8 = ctx->r21 & 0XFFFF;
    after_0:
L_8120C34C:
    // 0x8120C34C: sll         $fp, $t0, 1
    ctx->r30 = S32(ctx->r8 << 1);
    // 0x8120C350: srl         $at, $fp, 8
    ctx->r1 = S32(U32(ctx->r30) >> 8);
    // 0x8120C354: or          $fp, $fp, $at
    ctx->r30 = ctx->r30 | ctx->r1;
    // 0x8120C358: andi        $a0, $s5, 0xFFFF
    ctx->r4 = ctx->r21 & 0XFFFF;
    // 0x8120C35C: j           L_8120A640
    // 0x8120C360: andi        $a1, $fp, 0xFF
    ctx->r5 = ctx->r30 & 0XFF;
    if (0x8120A640u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, static_9_8120A640, 0x8120A640u);
    return;
    // 0x8120C360: andi        $a1, $fp, 0xFF
    ctx->r5 = ctx->r30 & 0XFF;
;}
RECOMP_FUNC void func_8430748C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8430748C:
    // 0x8430748C: jr          $ra
    {
    gpr jr_target_8430748C = ctx->r31;
    // 0x84307490: sw          $a0, 0x0($sp)
    MEM_W(0X0, ctx->r29) = ctx->r4;
    uint32_t jr_target_vram_8430748C = U32(jr_target_8430748C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_8430748C - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_8430748C = 0x84300000u + jr_section_offset;
    }
    }
    if (jr_target_vram_8430748C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8430748C);
        return;
    }
    return;
    }
    // 0x84307490: sw          $a0, 0x0($sp)
    MEM_W(0X0, ctx->r29) = ctx->r4;
;}
RECOMP_FUNC void func_81409CBC(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x81409CCCu: goto L_81409CCC;
        case 0x81409CD4u: goto L_81409CD4;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_81409CBC:
    // 0x81409CBC: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x81409CC0: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x81409CC4: jal         0x8140B278
    ctx->r31 = 0x81409CCCu;
    // 0x81409CC8: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8140B278(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x81409CCCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_81409CCC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x81409CCCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_81409CCC;
            case 0x81409CD4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_81409CD4;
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
    // 0x81409CC8: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    after_0:
L_81409CCC:
    // 0x81409CCC: jal         0x81409C10
    ctx->r31 = 0x81409CD4u;
    // 0x81409CD0: lw          $a0, 0x18($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X18);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_81409C10(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x81409CD4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_81409CD4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x81409CCCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_81409CCC;
            case 0x81409CD4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_81409CD4;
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
    // 0x81409CD0: lw          $a0, 0x18($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X18);
    after_1:
L_81409CD4:
    // 0x81409CD4: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x81409CD8: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x81409CDC: jr          $ra
    {
    gpr jr_target_81409CDC = ctx->r31;
    // 0x81409CE0: nop

    uint32_t jr_target_vram_81409CDC = U32(jr_target_81409CDC);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[147];
    uint32_t jr_section_offset = jr_target_vram_81409CDC - jr_section_base;
    if (jr_section_base != 0x81400000u && jr_section_offset < 0x0000E620u) {
    jr_target_vram_81409CDC = 0x81400000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_81409CDC) {
    case 0x81409CCCu: goto L_81409CCC;
    case 0x81409CD4u: goto L_81409CD4;
    default: break;
    }
    if (jr_target_vram_81409CDC != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_81409CDC);
        return;
    }
    return;
    }
    // 0x81409CE0: nop

;}
RECOMP_FUNC void func_8140CC04(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8140CC44u: goto L_8140CC44;
        case 0x8140CC7Cu: goto L_8140CC7C;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8140CC04:
    // 0x8140CC04: addiu       $sp, $sp, -0x30
    ctx->r29 = ADD32(ctx->r29, -0X30);
    // 0x8140CC08: sw          $s0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->r16;
    // 0x8140CC0C: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x8140CC10: sw          $ra, 0x2C($sp)
    MEM_W(0X2C, ctx->r29) = ctx->r31;
    // 0x8140CC14: sw          $a1, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r5;
    // 0x8140CC18: lbu         $t6, 0xC2($s0)
    ctx->r14 = MEM_BU(ctx->r16, 0XC2);
    // 0x8140CC1C: lbu         $a3, 0xC1($s0)
    ctx->r7 = MEM_BU(ctx->r16, 0XC1);
    // 0x8140CC20: lbu         $a2, 0xC0($s0)
    ctx->r6 = MEM_BU(ctx->r16, 0XC0);
    // 0x8140CC24: lbu         $a1, 0xBF($s0)
    ctx->r5 = MEM_BU(ctx->r16, 0XBF);
    // 0x8140CC28: lbu         $a0, 0xBE($a0)
    ctx->r4 = MEM_BU(ctx->r4, 0XBE);
    // 0x8140CC2C: sw          $t6, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r14;
    // 0x8140CC30: lbu         $t7, 0xC3($s0)
    ctx->r15 = MEM_BU(ctx->r16, 0XC3);
    // 0x8140CC34: sw          $t7, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r15;
    // 0x8140CC38: lbu         $t8, 0xC4($s0)
    ctx->r24 = MEM_BU(ctx->r16, 0XC4);
    // 0x8140CC3C: jal         0x81405C70
    ctx->r31 = 0x8140CC44u;
    // 0x8140CC40: sw          $t8, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r24;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_81405C70(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8140CC44u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8140CC44;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8140CC44u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8140CC44;
            case 0x8140CC7Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8140CC7C;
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
    // 0x8140CC40: sw          $t8, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r24;
    after_0:
L_8140CC44:
    // 0x8140CC44: lw          $t0, 0x2C($s0)
    ctx->r8 = MEM_W(ctx->r16, 0X2C);
    // 0x8140CC48: lui         $t1, 0x8141
    ctx->r9 = S32(U32(RELOC_HI16(147, 0XDFD8)) << 16);
    // 0x8140CC4C: addiu       $t1, $t1, -0x2028
    ctx->r9 = ADD32(ctx->r9, (int16_t)RELOC_LO16(147, 0XDFD8));
    // 0x8140CC50: sw          $t0, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r8;
    // 0x8140CC54: lw          $a2, 0x30($s0)
    ctx->r6 = MEM_W(ctx->r16, 0X30);
    // 0x8140CC58: lw          $a1, 0x4($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X4);
    // 0x8140CC5C: lw          $a0, 0x34($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X34);
    // 0x8140CC60: sw          $a2, 0x8($sp)
    MEM_W(0X8, ctx->r29) = ctx->r6;
    // 0x8140CC64: lw          $a3, 0x34($s0)
    ctx->r7 = MEM_W(ctx->r16, 0X34);
    // 0x8140CC68: sw          $a3, 0xC($sp)
    MEM_W(0XC, ctx->r29) = ctx->r7;
    // 0x8140CC6C: lwc1        $f4, 0x1C($s0)
    ctx->f4.u32l = MEM_W(ctx->r16, 0X1C);
    // 0x8140CC70: sw          $t1, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r9;
    // 0x8140CC74: jal         0x81404DB4
    ctx->r31 = 0x8140CC7Cu;
    // 0x8140CC78: swc1        $f4, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->f4.u32l;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_81404DB4(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8140CC7Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8140CC7C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8140CC44u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8140CC44;
            case 0x8140CC7Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8140CC7C;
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
    // 0x8140CC78: swc1        $f4, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->f4.u32l;
    after_1:
L_8140CC7C:
    // 0x8140CC7C: lw          $ra, 0x2C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X2C);
    // 0x8140CC80: lw          $s0, 0x28($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X28);
    // 0x8140CC84: addiu       $sp, $sp, 0x30
    ctx->r29 = ADD32(ctx->r29, 0X30);
    // 0x8140CC88: jr          $ra
    {
    gpr jr_target_8140CC88 = ctx->r31;
    // 0x8140CC8C: nop

    uint32_t jr_target_vram_8140CC88 = U32(jr_target_8140CC88);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[147];
    uint32_t jr_section_offset = jr_target_vram_8140CC88 - jr_section_base;
    if (jr_section_base != 0x81400000u && jr_section_offset < 0x0000E620u) {
    jr_target_vram_8140CC88 = 0x81400000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8140CC88) {
    case 0x8140CC44u: goto L_8140CC44;
    case 0x8140CC7Cu: goto L_8140CC7C;
    default: break;
    }
    if (jr_target_vram_8140CC88 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8140CC88);
        return;
    }
    return;
    }
    // 0x8140CC8C: nop

;}
RECOMP_FUNC void func_84374E08(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x84374E74u: goto L_84374E74;
        case 0x84374E90u: goto L_84374E90;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_84374E08:
    // 0x84374E08: lui         $a1, 0x843C
    ctx->r5 = S32(U32(RELOC_HI16(259, 0XC5238)) << 16);
    // 0x84374E0C: addiu       $a1, $a1, 0x5238
    ctx->r5 = ADD32(ctx->r5, (int16_t)RELOC_LO16(259, 0XC5238));
    // 0x84374E10: lw          $v0, 0x0($a1)
    ctx->r2 = MEM_W(ctx->r5, 0X0);
    // 0x84374E14: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x84374E18: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x84374E1C: lbu         $v1, 0x4C($v0)
    ctx->r3 = MEM_BU(ctx->r2, 0X4C);
    // 0x84374E20: andi        $t6, $v1, 0x4
    ctx->r14 = ctx->r3 & 0X4;
    // 0x84374E24: bne         $t6, $zero, L_84374ED4
    if (ctx->r14 != 0) {
        // 0x84374E28: ori         $t7, $v1, 0x4
        ctx->r15 = ctx->r3 | 0X4;
            goto L_84374ED4;
    }
    // 0x84374E28: ori         $t7, $v1, 0x4
    ctx->r15 = ctx->r3 | 0X4;
    // 0x84374E2C: sb          $t7, 0x4C($v0)
    MEM_B(0X4C, ctx->r2) = ctx->r15;
    // 0x84374E30: lw          $v0, 0x0($a1)
    ctx->r2 = MEM_W(ctx->r5, 0X0);
    // 0x84374E34: addiu       $at, $zero, 0x2C
    ctx->r1 = ADD32(0, 0X2C);
    // 0x84374E38: addiu       $t9, $zero, 0x2
    ctx->r25 = ADD32(0, 0X2);
    // 0x84374E3C: lbu         $a0, 0x45($v0)
    ctx->r4 = MEM_BU(ctx->r2, 0X45);
    // 0x84374E40: beq         $a0, $at, L_84374E58
    if (ctx->r4 == ctx->r1) {
        // 0x84374E44: addiu       $at, $zero, 0x4D
        ctx->r1 = ADD32(0, 0X4D);
            goto L_84374E58;
    }
    // 0x84374E44: addiu       $at, $zero, 0x4D
    ctx->r1 = ADD32(0, 0X4D);
    // 0x84374E48: bne         $a0, $at, L_84374E6C
    if (ctx->r4 != ctx->r1) {
        // 0x84374E4C: addiu       $t8, $zero, 0x2
        ctx->r24 = ADD32(0, 0X2);
            goto L_84374E6C;
    }
    // 0x84374E4C: addiu       $t8, $zero, 0x2
    ctx->r24 = ADD32(0, 0X2);
    // 0x84374E50: sb          $t8, 0x45($v0)
    MEM_B(0X45, ctx->r2) = ctx->r24;
    // 0x84374E54: lw          $v0, 0x0($a1)
    ctx->r2 = MEM_W(ctx->r5, 0X0);
L_84374E58:
    // 0x84374E58: sh          $t9, 0x54($v0)
    MEM_H(0X54, ctx->r2) = ctx->r25;
    // 0x84374E5C: lw          $v0, 0x0($a1)
    ctx->r2 = MEM_W(ctx->r5, 0X0);
    // 0x84374E60: lhu         $t0, 0x54($v0)
    ctx->r8 = MEM_HU(ctx->r2, 0X54);
    // 0x84374E64: b           L_84374EB0
    // 0x84374E68: sb          $t0, 0x4F($v0)
        MEM_B(0X4F, ctx->r2) = ctx->r8;
            goto L_84374EB0;
    // 0x84374E68: sb          $t0, 0x4F($v0)
    MEM_B(0X4F, ctx->r2) = ctx->r8;
L_84374E6C:
    // 0x84374E6C: jal         0x8436F6D8
    ctx->r31 = 0x84374E74u;
    // 0x84374E70: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8436F6D8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84374E74u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84374E74;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84374E74u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84374E74;
            case 0x84374E90u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84374E90;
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
    // 0x84374E70: nop

    after_0:
L_84374E74:
    // 0x84374E74: andi        $v1, $v0, 0x3
    ctx->r3 = ctx->r2 & 0X3;
    // 0x84374E78: lui         $a1, 0x843C
    ctx->r5 = S32(U32(RELOC_HI16(259, 0XC5238)) << 16);
    // 0x84374E7C: slti        $at, $v1, 0x2
    ctx->r1 = SIGNED(ctx->r3) < 0X2 ? 1 : 0;
    // 0x84374E80: bne         $at, $zero, L_84374E9C
    if (ctx->r1 != 0) {
        // 0x84374E84: addiu       $a1, $a1, 0x5238
        ctx->r5 = ADD32(ctx->r5, (int16_t)RELOC_LO16(259, 0XC5238));
            goto L_84374E9C;
    }
    // 0x84374E84: addiu       $a1, $a1, 0x5238
    ctx->r5 = ADD32(ctx->r5, (int16_t)RELOC_LO16(259, 0XC5238));
    // 0x84374E88: jal         0x8436F6D8
    ctx->r31 = 0x84374E90u;
    // 0x84374E8C: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8436F6D8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84374E90u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84374E90;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84374E74u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84374E74;
            case 0x84374E90u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84374E90;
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
    // 0x84374E8C: nop

    after_1:
L_84374E90:
    // 0x84374E90: lui         $a1, 0x843C
    ctx->r5 = S32(U32(RELOC_HI16(259, 0XC5238)) << 16);
    // 0x84374E94: addiu       $a1, $a1, 0x5238
    ctx->r5 = ADD32(ctx->r5, (int16_t)RELOC_LO16(259, 0XC5238));
    // 0x84374E98: andi        $v1, $v0, 0x3
    ctx->r3 = ctx->r2 & 0X3;
L_84374E9C:
    // 0x84374E9C: lw          $t1, 0x0($a1)
    ctx->r9 = MEM_W(ctx->r5, 0X0);
    // 0x84374EA0: addiu       $t2, $v1, 0x2
    ctx->r10 = ADD32(ctx->r3, 0X2);
    // 0x84374EA4: sh          $t2, 0x54($t1)
    MEM_H(0X54, ctx->r9) = ctx->r10;
    // 0x84374EA8: lw          $t3, 0x0($a1)
    ctx->r11 = MEM_W(ctx->r5, 0X0);
    // 0x84374EAC: sb          $t2, 0x4F($t3)
    MEM_B(0X4F, ctx->r11) = ctx->r10;
L_84374EB0:
    // 0x84374EB0: lw          $t4, 0x0($a1)
    ctx->r12 = MEM_W(ctx->r5, 0X0);
    // 0x84374EB4: lui         $t8, 0x8439
    ctx->r24 = S32(U32(RELOC_HI16(259, 0X90240)) << 16);
    // 0x84374EB8: lw          $t8, 0x240($t8)
    ctx->r24 = MEM_W(ctx->r24, (int16_t)RELOC_LO16(259, 0X90240));
    // 0x84374EBC: lhu         $t5, 0x54($t4)
    ctx->r13 = MEM_HU(ctx->r12, 0X54);
    // 0x84374EC0: lui         $at, 0x8439
    ctx->r1 = S32(U32(RELOC_HI16(259, 0X9022C)) << 16);
    // 0x84374EC4: addiu       $t7, $zero, 0x18
    ctx->r15 = ADD32(0, 0X18);
    // 0x84374EC8: addiu       $t6, $t5, -0x1
    ctx->r14 = ADD32(ctx->r13, -0X1);
    // 0x84374ECC: sw          $t6, 0x22C($at)
    MEM_W((int16_t)RELOC_LO16(259, 0X9022C), ctx->r1) = ctx->r14;
    // 0x84374ED0: sw          $t7, 0x48($t8)
    MEM_W(0X48, ctx->r24) = ctx->r15;
L_84374ED4:
    // 0x84374ED4: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x84374ED8: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x84374EDC: jr          $ra
    {
    gpr jr_target_84374EDC = ctx->r31;
    // 0x84374EE0: nop

    uint32_t jr_target_vram_84374EDC = U32(jr_target_84374EDC);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_84374EDC - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_84374EDC = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_84374EDC) {
    case 0x84374E58u: goto L_84374E58;
    case 0x84374E6Cu: goto L_84374E6C;
    case 0x84374E74u: goto L_84374E74;
    case 0x84374E90u: goto L_84374E90;
    case 0x84374E9Cu: goto L_84374E9C;
    case 0x84374EB0u: goto L_84374EB0;
    case 0x84374ED4u: goto L_84374ED4;
    default: break;
    }
    if (jr_target_vram_84374EDC != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_84374EDC);
        return;
    }
    return;
    }
    // 0x84374EE0: nop

;}
RECOMP_FUNC void func_8004AD40(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8004AD6Cu: goto L_8004AD6C;
        case 0x8004AD80u: goto L_8004AD80;
        case 0x8004ADA0u: goto L_8004ADA0;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_8004AD40:
    // 0x8004AD40: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x8004AD44: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8004AD48: beq         $a0, $at, L_8004AD64
    if (ctx->r4 == ctx->r1) {
        // 0x8004AD4C: sw          $ra, 0x14($sp)
        MEM_W(0X14, ctx->r29) = ctx->r31;
            goto L_8004AD64;
    }
    // 0x8004AD4C: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8004AD50: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8004AD54: beq         $a0, $at, L_8004AD78
    if (ctx->r4 == ctx->r1) {
        // 0x8004AD58: nop
    
            goto L_8004AD78;
    }
    // 0x8004AD58: nop

    // 0x8004AD5C: b           L_8004AD78
    // 0x8004AD60: nop
    
            goto L_8004AD78;
    // 0x8004AD60: nop

L_8004AD64:
    // 0x8004AD64: jal         0x80052860
    ctx->r31 = 0x8004AD6Cu;
    // 0x8004AD68: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    osDriveRomInit(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8004AD6Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8004AD6C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004AD6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004AD6C;
            case 0x8004AD80u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004AD80;
            case 0x8004ADA0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004ADA0;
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
    // 0x8004AD68: nop

    after_0:
L_8004AD6C:
    // 0x8004AD6C: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x8004AD70: b           L_8004AD88
    // 0x8004AD74: sw          $v0, -0x658($at)
        MEM_W(-0X658, ctx->r1) = ctx->r2;
            goto L_8004AD88;
    // 0x8004AD74: sw          $v0, -0x658($at)
    MEM_W(-0X658, ctx->r1) = ctx->r2;
L_8004AD78:
    // 0x8004AD78: jal         0x80063510
    ctx->r31 = 0x8004AD80u;
    // 0x8004AD7C: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x80063510)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8004AD80u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8004AD80;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004AD6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004AD6C;
            case 0x8004AD80u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004AD80;
            case 0x8004ADA0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004ADA0;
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
    // 0x8004AD7C: nop

    after_1:
L_8004AD80:
    // 0x8004AD80: lui         $at, 0x8010
    ctx->r1 = S32(U32(0X8010) << 16);
    // 0x8004AD84: sw          $v0, -0x658($at)
    MEM_W(-0X658, ctx->r1) = ctx->r2;
L_8004AD88:
    // 0x8004AD88: lui         $a0, 0x8010
    ctx->r4 = S32(U32(0X8010) << 16);
    // 0x8004AD8C: lui         $a1, 0x8010
    ctx->r5 = S32(U32(0X8010) << 16);
    // 0x8004AD90: addiu       $a1, $a1, -0x654
    ctx->r5 = ADD32(ctx->r5, -0X654);
    // 0x8004AD94: addiu       $a0, $a0, -0x670
    ctx->r4 = ADD32(ctx->r4, -0X670);
    // 0x8004AD98: jal         0x8005E3A0
    ctx->r31 = 0x8004ADA0u;
    // 0x8004AD9C: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    LOOKUP_FUNC(0x8005E3A0)(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8004ADA0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8004ADA0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8004AD6Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004AD6C;
            case 0x8004AD80u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004AD80;
            case 0x8004ADA0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8004ADA0;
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
    // 0x8004AD9C: addiu       $a2, $zero, 0x1
    ctx->r6 = ADD32(0, 0X1);
    after_2:
L_8004ADA0:
    // 0x8004ADA0: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x8004ADA4: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x8004ADA8: jr          $ra
    {
    gpr jr_target_8004ADA8 = ctx->r31;
    // 0x8004ADAC: nop

    uint32_t jr_target_vram_8004ADA8 = U32(jr_target_8004ADA8);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8004ADA8 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8004ADA8 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8004ADA8) {
    case 0x8004AD64u: goto L_8004AD64;
    case 0x8004AD6Cu: goto L_8004AD6C;
    case 0x8004AD78u: goto L_8004AD78;
    case 0x8004AD80u: goto L_8004AD80;
    case 0x8004AD88u: goto L_8004AD88;
    case 0x8004ADA0u: goto L_8004ADA0;
    default: break;
    }
    if (jr_target_vram_8004ADA8 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8004ADA8);
        return;
    }
    return;
    }
    // 0x8004ADAC: nop

;}
RECOMP_FUNC void func_80011EB4(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x80011EFCu: goto L_80011EFC;
        case 0x80011F50u: goto L_80011F50;
        case 0x80011F68u: goto L_80011F68;
        case 0x80011FB8u: goto L_80011FB8;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_80011EB4:
    // 0x80011EB4: addiu       $sp, $sp, -0x30
    ctx->r29 = ADD32(ctx->r29, -0X30);
    // 0x80011EB8: sw          $a1, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r5;
    // 0x80011EBC: lwc1        $f6, 0x34($sp)
    ctx->f6.u32l = MEM_W(ctx->r29, 0X34);
    // 0x80011EC0: lwc1        $f4, 0x40($sp)
    ctx->f4.u32l = MEM_W(ctx->r29, 0X40);
    // 0x80011EC4: sw          $a3, 0x3C($sp)
    MEM_W(0X3C, ctx->r29) = ctx->r7;
    // 0x80011EC8: lwc1        $f10, 0x3C($sp)
    ctx->f10.u32l = MEM_W(ctx->r29, 0X3C);
    // 0x80011ECC: sub.s       $f0, $f4, $f6
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f0.fl = ctx->f4.fl - ctx->f6.fl;
    // 0x80011ED0: lwc1        $f8, 0x48($sp)
    ctx->f8.u32l = MEM_W(ctx->r29, 0X48);
    // 0x80011ED4: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x80011ED8: sw          $a0, 0x30($sp)
    MEM_W(0X30, ctx->r29) = ctx->r4;
    // 0x80011EDC: sub.s       $f2, $f8, $f10
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 10);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f10.fl); 
    ctx->f2.fl = ctx->f8.fl - ctx->f10.fl;
    // 0x80011EE0: mul.s       $f16, $f0, $f0
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f16.fl = MUL_S(ctx->f0.fl, ctx->f0.fl);
    // 0x80011EE4: sw          $a2, 0x38($sp)
    MEM_W(0X38, ctx->r29) = ctx->r6;
    // 0x80011EE8: swc1        $f0, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f0.u32l;
    // 0x80011EEC: mul.s       $f18, $f2, $f2
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f2.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f18.fl = MUL_S(ctx->f2.fl, ctx->f2.fl);
    // 0x80011EF0: swc1        $f2, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f2.u32l;
    // 0x80011EF4: jal         0x8005CEB0
    ctx->r31 = 0x80011EFCu;
    // 0x80011EF8: add.s       $f12, $f16, $f18
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f12.fl = ctx->f16.fl + ctx->f18.fl;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    sqrtf_recomp(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80011EFCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80011EFC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80011EFCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80011EFC;
            case 0x80011F50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80011F50;
            case 0x80011F68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80011F68;
            case 0x80011FB8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80011FB8;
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
    // 0x80011EF8: add.s       $f12, $f16, $f18
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f12.fl = ctx->f16.fl + ctx->f18.fl;
    after_0:
L_80011EFC:
    // 0x80011EFC: lui         $at, 0xBFF0
    ctx->r1 = S32(U32(0XBFF0) << 16);
    // 0x80011F00: mtc1        $at, $f5
    ctx->f_odd[(5 - 1) * 2] = ctx->r1;
    // 0x80011F04: mtc1        $zero, $f4
    ctx->f4.u32l = 0;
    // 0x80011F08: cvt.d.s     $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f6.d = CVT_D_S(ctx->f0.fl);
    // 0x80011F0C: lwc1        $f10, 0x28($sp)
    ctx->f10.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80011F10: div.d       $f8, $f4, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f4.d); NAN_CHECK(ctx->f6.d); 
    ctx->f8.d = DIV_D(ctx->f4.d, ctx->f6.d);
    // 0x80011F14: lwc1        $f18, 0x24($sp)
    ctx->f18.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80011F18: lw          $v0, 0x30($sp)
    ctx->r2 = MEM_W(ctx->r29, 0X30);
    // 0x80011F1C: lw          $a1, 0x34($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X34);
    // 0x80011F20: lw          $a2, 0x38($sp)
    ctx->r6 = MEM_W(ctx->r29, 0X38);
    // 0x80011F24: addiu       $v0, $v0, 0x60
    ctx->r2 = ADD32(ctx->r2, 0X60);
    // 0x80011F28: addiu       $a0, $v0, 0x48
    ctx->r4 = ADD32(ctx->r2, 0X48);
    // 0x80011F2C: sw          $v0, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r2;
    // 0x80011F30: lw          $a3, 0x3C($sp)
    ctx->r7 = MEM_W(ctx->r29, 0X3C);
    // 0x80011F34: cvt.s.d     $f2, $f8
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f8.d); 
    ctx->f2.fl = CVT_S_D(ctx->f8.d);
    // 0x80011F38: mul.s       $f16, $f10, $f2
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f16.fl = MUL_S(ctx->f10.fl, ctx->f2.fl);
    // 0x80011F3C: nop

    // 0x80011F40: mul.s       $f4, $f18, $f2
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 2);
    NAN_CHECK(ctx->f18.fl); NAN_CHECK(ctx->f2.fl); 
    ctx->f4.fl = MUL_S(ctx->f18.fl, ctx->f2.fl);
    // 0x80011F44: swc1        $f16, 0x28($sp)
    MEM_W(0X28, ctx->r29) = ctx->f16.u32l;
    // 0x80011F48: jal         0x8000E88C
    ctx->r31 = 0x80011F50u;
    // 0x80011F4C: swc1        $f4, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f4.u32l;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8000E88C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80011F50u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80011F50;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80011EFCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80011EFC;
            case 0x80011F50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80011F50;
            case 0x80011F68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80011F68;
            case 0x80011FB8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80011FB8;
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
    // 0x80011F4C: swc1        $f4, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->f4.u32l;
    after_1:
L_80011F50:
    // 0x80011F50: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    // 0x80011F54: lw          $a1, 0x40($sp)
    ctx->r5 = MEM_W(ctx->r29, 0X40);
    // 0x80011F58: lw          $a2, 0x44($sp)
    ctx->r6 = MEM_W(ctx->r29, 0X44);
    // 0x80011F5C: lw          $a3, 0x48($sp)
    ctx->r7 = MEM_W(ctx->r29, 0X48);
    // 0x80011F60: jal         0x8000E88C
    ctx->r31 = 0x80011F68u;
    // 0x80011F64: addiu       $a0, $a0, 0x54
    ctx->r4 = ADD32(ctx->r4, 0X54);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8000E88C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80011F68u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80011F68;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80011EFCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80011EFC;
            case 0x80011F50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80011F50;
            case 0x80011F68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80011F68;
            case 0x80011FB8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80011FB8;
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
    // 0x80011F64: addiu       $a0, $a0, 0x54
    ctx->r4 = ADD32(ctx->r4, 0X54);
    after_2:
L_80011F68:
    // 0x80011F68: lhu         $v0, 0x4E($sp)
    ctx->r2 = MEM_HU(ctx->r29, 0X4E);
    // 0x80011F6C: lui         $at, 0x8007
    ctx->r1 = S32(U32(0X8007) << 16);
    // 0x80011F70: lwc1        $f6, 0x24($sp)
    ctx->f6.u32l = MEM_W(ctx->r29, 0X24);
    // 0x80011F74: sra         $v0, $v0, 4
    ctx->r2 = S32(SIGNED(ctx->r2) >> 4);
    // 0x80011F78: sll         $v0, $v0, 2
    ctx->r2 = S32(ctx->r2 << 2);
    // 0x80011F7C: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x80011F80: lwc1        $f0, -0x6810($at)
    ctx->f0.u32l = MEM_W(ctx->r1, -0X6810);
    // 0x80011F84: lwc1        $f16, 0x28($sp)
    ctx->f16.u32l = MEM_W(ctx->r29, 0X28);
    // 0x80011F88: lw          $a0, 0x1C($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X1C);
    // 0x80011F8C: mul.s       $f8, $f0, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 6);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f6.fl); 
    ctx->f8.fl = MUL_S(ctx->f0.fl, ctx->f6.fl);
    // 0x80011F90: neg.s       $f10, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = -ctx->f0.fl;
    // 0x80011F94: lui         $a2, 0x8007
    ctx->r6 = S32(U32(0X8007) << 16);
    // 0x80011F98: mul.s       $f18, $f10, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f18.fl = MUL_S(ctx->f10.fl, ctx->f16.fl);
    // 0x80011F9C: addu        $a2, $a2, $v0
    ctx->r6 = ADD32(ctx->r6, ctx->r2);
    // 0x80011FA0: lw          $a2, -0x5810($a2)
    ctx->r6 = MEM_W(ctx->r6, -0X5810);
    // 0x80011FA4: addiu       $a0, $a0, 0x60
    ctx->r4 = ADD32(ctx->r4, 0X60);
    // 0x80011FA8: mfc1        $a1, $f8
    ctx->r5 = (int32_t)ctx->f8.u32l;
    // 0x80011FAC: mfc1        $a3, $f18
    ctx->r7 = (int32_t)ctx->f18.u32l;
    // 0x80011FB0: jal         0x8000E88C
    ctx->r31 = 0x80011FB8u;
    // 0x80011FB4: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8000E88C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x80011FB8u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_80011FB8;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x80011EFCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80011EFC;
            case 0x80011F50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80011F50;
            case 0x80011F68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80011F68;
            case 0x80011FB8u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_80011FB8;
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
    // 0x80011FB4: nop

    after_3:
L_80011FB8:
    // 0x80011FB8: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x80011FBC: addiu       $sp, $sp, 0x30
    ctx->r29 = ADD32(ctx->r29, 0X30);
    // 0x80011FC0: jr          $ra
    {
    gpr jr_target_80011FC0 = ctx->r31;
    // 0x80011FC4: nop

    uint32_t jr_target_vram_80011FC0 = U32(jr_target_80011FC0);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_80011FC0 - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_80011FC0 = 0x80000400u + jr_section_offset;
    }
    }
    switch (jr_target_vram_80011FC0) {
    case 0x80011EFCu: goto L_80011EFC;
    case 0x80011F50u: goto L_80011F50;
    case 0x80011F68u: goto L_80011F68;
    case 0x80011FB8u: goto L_80011FB8;
    default: break;
    }
    if (jr_target_vram_80011FC0 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_80011FC0);
        return;
    }
    return;
    }
    // 0x80011FC4: nop

;}
RECOMP_FUNC void func_86806950(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_86806950:
    // 0x86806950: sll         $t6, $a0, 1
    ctx->r14 = S32(ctx->r4 << 1);
    // 0x86806954: lui         $v0, 0x8681
    ctx->r2 = S32(U32(RELOC_HI16(63, 0X9A10)) << 16);
    // 0x86806958: addu        $v0, $v0, $t6
    ctx->r2 = ADD32(ctx->r2, ctx->r14);
    // 0x8680695C: jr          $ra
    {
    gpr jr_target_8680695C = ctx->r31;
    // 0x86806960: lh          $v0, -0x65F0($v0)
    ctx->r2 = MEM_H(ctx->r2, (int16_t)RELOC_LO16(63, 0X9A10));
    uint32_t jr_target_vram_8680695C = U32(jr_target_8680695C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[63];
    uint32_t jr_section_offset = jr_target_vram_8680695C - jr_section_base;
    if (jr_section_base != 0x86800000u && jr_section_offset < 0x00007500u) {
    jr_target_vram_8680695C = 0x86800000u + jr_section_offset;
    }
    }
    if (jr_target_vram_8680695C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8680695C);
        return;
    }
    return;
    }
    // 0x86806960: lh          $v0, -0x65F0($v0)
    ctx->r2 = MEM_H(ctx->r2, (int16_t)RELOC_LO16(63, 0X9A10));
;}
RECOMP_FUNC void func_84353E10(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x84353E34u: goto L_84353E34;
        case 0x84353E50u: goto L_84353E50;
        case 0x84353E58u: goto L_84353E58;
        case 0x84353E60u: goto L_84353E60;
        case 0x84353E68u: goto L_84353E68;
        case 0x84353E70u: goto L_84353E70;
        case 0x84353E84u: goto L_84353E84;
        case 0x84353E8Cu: goto L_84353E8C;
        case 0x84353E94u: goto L_84353E94;
        case 0x84353E9Cu: goto L_84353E9C;
        case 0x84353EA4u: goto L_84353EA4;
        case 0x84353EACu: goto L_84353EAC;
        case 0x84353ECCu: goto L_84353ECC;
        case 0x84353EDCu: goto L_84353EDC;
        case 0x84353EE4u: goto L_84353EE4;
        case 0x84353EECu: goto L_84353EEC;
        case 0x84353EF4u: goto L_84353EF4;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_84353E10:
    // 0x84353E10: addiu       $sp, $sp, -0x28
    ctx->r29 = ADD32(ctx->r29, -0X28);
    // 0x84353E14: sw          $ra, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r31;
    // 0x84353E18: sw          $s0, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r16;
    // 0x84353E1C: lh          $t6, 0xB2($a0)
    ctx->r14 = MEM_H(ctx->r4, 0XB2);
    // 0x84353E20: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x84353E24: addiu       $t7, $t6, -0x1
    ctx->r15 = ADD32(ctx->r14, -0X1);
    // 0x84353E28: sltiu       $at, $t7, 0x5
    ctx->r1 = ctx->r15 < 0X5 ? 1 : 0;
    // 0x84353E2C: beq         $at, $zero, L_84353EF4
    if (ctx->r1 == 0) {
        // 0x84353E30: sll         $t7, $t7, 2
        ctx->r15 = S32(ctx->r15 << 2);
            goto L_84353EF4;
    }
    // 0x84353E30: sll         $t7, $t7, 2
    ctx->r15 = S32(ctx->r15 << 2);
L_84353E34:
    // 0x84353E34: lui         $at, 0x8439
    ctx->r1 = S32(U32(RELOC_HI16(259, 0X8D1F8)) << 16);
    // 0x84353E38: addu        $at, $at, $t7
    gpr jr_addend_84353E40 = ctx->r15;
    ctx->r1 = ADD32(ctx->r1, ctx->r15);
    // 0x84353E3C: lw          $t7, -0x2E08($at)
    ctx->r15 = ADD32(ctx->r1, (int16_t)RELOC_LO16(259, 0X8D1F8));
    // 0x84353E40: jr          $t7
    // 0x84353E44: nop

    switch (jr_addend_84353E40 >> 2) {
        case 0: goto L_84353E48; break;
        case 1: goto L_84353E58; break;
        case 2: goto L_84353E94; break;
        case 3: goto L_84353EAC; break;
        case 4: goto L_84353EEC; break;
        default: switch_error(__func__, 0x84353E40, 0x8438D1F8);
    }
    // 0x84353E44: nop

L_84353E48:
    // 0x84353E48: jal         0x84353D30
    ctx->r31 = 0x84353E50u;
    // 0x84353E4C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_84353D30(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84353E50u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84353E50;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84353E34u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E34;
            case 0x84353E50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E50;
            case 0x84353E58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E58;
            case 0x84353E60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E60;
            case 0x84353E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E68;
            case 0x84353E70u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E70;
            case 0x84353E84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E84;
            case 0x84353E8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E8C;
            case 0x84353E94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E94;
            case 0x84353E9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E9C;
            case 0x84353EA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EA4;
            case 0x84353EACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EAC;
            case 0x84353ECCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353ECC;
            case 0x84353EDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EDC;
            case 0x84353EE4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EE4;
            case 0x84353EECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EEC;
            case 0x84353EF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EF4;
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
    // 0x84353E4C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_0:
L_84353E50:
    // 0x84353E50: b           L_84353EF8
    // 0x84353E54: lw          $ra, 0x24($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X24);
            goto L_84353EF8;
    // 0x84353E54: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
L_84353E58:
    // 0x84353E58: jal         0x8140BDD0
    ctx->r31 = 0x84353E60u;
    // 0x84353E5C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8140BDD0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84353E60u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84353E60;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84353E34u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E34;
            case 0x84353E50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E50;
            case 0x84353E58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E58;
            case 0x84353E60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E60;
            case 0x84353E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E68;
            case 0x84353E70u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E70;
            case 0x84353E84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E84;
            case 0x84353E8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E8C;
            case 0x84353E94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E94;
            case 0x84353E9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E9C;
            case 0x84353EA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EA4;
            case 0x84353EACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EAC;
            case 0x84353ECCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353ECC;
            case 0x84353EDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EDC;
            case 0x84353EE4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EE4;
            case 0x84353EECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EEC;
            case 0x84353EF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EF4;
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
    // 0x84353E5C: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_1:
L_84353E60:
    // 0x84353E60: beql        $v0, $zero, L_84353EF8
    if (ctx->r2 == 0) {
        // 0x84353E64: lw          $ra, 0x24($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X24);
            goto L_84353EF8;
    }
    goto skip_0;
    // 0x84353E64: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
    skip_0:
L_84353E68:
    // 0x84353E68: jal         0x81400A78
    ctx->r31 = 0x84353E70u;
    // 0x84353E6C: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_81400A78(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84353E70u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84353E70;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84353E34u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E34;
            case 0x84353E50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E50;
            case 0x84353E58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E58;
            case 0x84353E60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E60;
            case 0x84353E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E68;
            case 0x84353E70u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E70;
            case 0x84353E84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E84;
            case 0x84353E8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E8C;
            case 0x84353E94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E94;
            case 0x84353E9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E9C;
            case 0x84353EA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EA4;
            case 0x84353EACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EAC;
            case 0x84353ECCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353ECC;
            case 0x84353EDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EDC;
            case 0x84353EE4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EE4;
            case 0x84353EECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EEC;
            case 0x84353EF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EF4;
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
    // 0x84353E6C: addiu       $a0, $zero, 0x4
    ctx->r4 = ADD32(0, 0X4);
    after_2:
L_84353E70:
    // 0x84353E70: addiu       $a1, $v0, 0x4
    ctx->r5 = ADD32(ctx->r2, 0X4);
    // 0x84353E74: sll         $a1, $a1, 16
    ctx->r5 = S32(ctx->r5 << 16);
    // 0x84353E78: sra         $a1, $a1, 16
    ctx->r5 = S32(SIGNED(ctx->r5) >> 16);
    // 0x84353E7C: jal         0x8140BCA8
    ctx->r31 = 0x84353E84u;
    // 0x84353E80: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8140BCA8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84353E84u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84353E84;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84353E34u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E34;
            case 0x84353E50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E50;
            case 0x84353E58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E58;
            case 0x84353E60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E60;
            case 0x84353E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E68;
            case 0x84353E70u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E70;
            case 0x84353E84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E84;
            case 0x84353E8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E8C;
            case 0x84353E94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E94;
            case 0x84353E9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E9C;
            case 0x84353EA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EA4;
            case 0x84353EACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EAC;
            case 0x84353ECCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353ECC;
            case 0x84353EDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EDC;
            case 0x84353EE4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EE4;
            case 0x84353EECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EEC;
            case 0x84353EF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EF4;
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
    // 0x84353E80: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_3:
L_84353E84:
    // 0x84353E84: jal         0x81408328
    ctx->r31 = 0x84353E8Cu;
    // 0x84353E88: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_81408328(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84353E8Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84353E8C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84353E34u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E34;
            case 0x84353E50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E50;
            case 0x84353E58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E58;
            case 0x84353E60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E60;
            case 0x84353E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E68;
            case 0x84353E70u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E70;
            case 0x84353E84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E84;
            case 0x84353E8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E8C;
            case 0x84353E94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E94;
            case 0x84353E9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E9C;
            case 0x84353EA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EA4;
            case 0x84353EACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EAC;
            case 0x84353ECCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353ECC;
            case 0x84353EDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EDC;
            case 0x84353EE4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EE4;
            case 0x84353EECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EEC;
            case 0x84353EF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EF4;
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
    // 0x84353E88: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_4:
L_84353E8C:
    // 0x84353E8C: b           L_84353EF8
    // 0x84353E90: lw          $ra, 0x24($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X24);
            goto L_84353EF8;
    // 0x84353E90: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
L_84353E94:
    // 0x84353E94: jal         0x8140BDD0
    ctx->r31 = 0x84353E9Cu;
    // 0x84353E98: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8140BDD0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84353E9Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84353E9C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84353E34u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E34;
            case 0x84353E50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E50;
            case 0x84353E58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E58;
            case 0x84353E60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E60;
            case 0x84353E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E68;
            case 0x84353E70u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E70;
            case 0x84353E84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E84;
            case 0x84353E8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E8C;
            case 0x84353E94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E94;
            case 0x84353E9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E9C;
            case 0x84353EA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EA4;
            case 0x84353EACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EAC;
            case 0x84353ECCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353ECC;
            case 0x84353EDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EDC;
            case 0x84353EE4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EE4;
            case 0x84353EECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EEC;
            case 0x84353EF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EF4;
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
    // 0x84353E98: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_5:
L_84353E9C:
    // 0x84353E9C: jal         0x81409F60
    ctx->r31 = 0x84353EA4u;
    // 0x84353EA0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_81409F60(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84353EA4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84353EA4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84353E34u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E34;
            case 0x84353E50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E50;
            case 0x84353E58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E58;
            case 0x84353E60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E60;
            case 0x84353E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E68;
            case 0x84353E70u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E70;
            case 0x84353E84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E84;
            case 0x84353E8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E8C;
            case 0x84353E94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E94;
            case 0x84353E9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E9C;
            case 0x84353EA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EA4;
            case 0x84353EACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EAC;
            case 0x84353ECCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353ECC;
            case 0x84353EDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EDC;
            case 0x84353EE4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EE4;
            case 0x84353EECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EEC;
            case 0x84353EF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EF4;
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
    // 0x84353EA0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_6:
L_84353EA4:
    // 0x84353EA4: b           L_84353EF8
    // 0x84353EA8: lw          $ra, 0x24($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X24);
            goto L_84353EF8;
    // 0x84353EA8: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
L_84353EAC:
    // 0x84353EAC: addiu       $t8, $zero, 0x2
    ctx->r24 = ADD32(0, 0X2);
    // 0x84353EB0: sw          $t8, 0x10($sp)
    MEM_W(0X10, ctx->r29) = ctx->r24;
    // 0x84353EB4: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x84353EB8: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
    // 0x84353EBC: addiu       $a2, $zero, 0x7
    ctx->r6 = ADD32(0, 0X7);
    // 0x84353EC0: addiu       $a3, $zero, 0x1
    ctx->r7 = ADD32(0, 0X1);
    // 0x84353EC4: jal         0x814084D8
    ctx->r31 = 0x84353ECCu;
    // 0x84353EC8: sw          $zero, 0x14($sp)
    MEM_W(0X14, ctx->r29) = 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_814084D8(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84353ECCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84353ECC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84353E34u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E34;
            case 0x84353E50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E50;
            case 0x84353E58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E58;
            case 0x84353E60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E60;
            case 0x84353E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E68;
            case 0x84353E70u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E70;
            case 0x84353E84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E84;
            case 0x84353E8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E8C;
            case 0x84353E94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E94;
            case 0x84353E9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E9C;
            case 0x84353EA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EA4;
            case 0x84353EACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EAC;
            case 0x84353ECCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353ECC;
            case 0x84353EDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EDC;
            case 0x84353EE4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EE4;
            case 0x84353EECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EEC;
            case 0x84353EF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EF4;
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
    // 0x84353EC8: sw          $zero, 0x14($sp)
    MEM_W(0X14, ctx->r29) = 0;
    after_7:
L_84353ECC:
    // 0x84353ECC: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    // 0x84353ED0: addiu       $a1, $zero, 0x40
    ctx->r5 = ADD32(0, 0X40);
    // 0x84353ED4: jal         0x8140BC2C
    ctx->r31 = 0x84353EDCu;
    // 0x84353ED8: addiu       $a2, $zero, 0x4
    ctx->r6 = ADD32(0, 0X4);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8140BC2C(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84353EDCu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84353EDC;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84353E34u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E34;
            case 0x84353E50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E50;
            case 0x84353E58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E58;
            case 0x84353E60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E60;
            case 0x84353E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E68;
            case 0x84353E70u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E70;
            case 0x84353E84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E84;
            case 0x84353E8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E8C;
            case 0x84353E94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E94;
            case 0x84353E9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E9C;
            case 0x84353EA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EA4;
            case 0x84353EACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EAC;
            case 0x84353ECCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353ECC;
            case 0x84353EDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EDC;
            case 0x84353EE4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EE4;
            case 0x84353EECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EEC;
            case 0x84353EF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EF4;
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
    // 0x84353ED8: addiu       $a2, $zero, 0x4
    ctx->r6 = ADD32(0, 0X4);
    after_8:
L_84353EDC:
    // 0x84353EDC: jal         0x81409F60
    ctx->r31 = 0x84353EE4u;
    // 0x84353EE0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_81409F60(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84353EE4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84353EE4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84353E34u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E34;
            case 0x84353E50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E50;
            case 0x84353E58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E58;
            case 0x84353E60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E60;
            case 0x84353E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E68;
            case 0x84353E70u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E70;
            case 0x84353E84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E84;
            case 0x84353E8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E8C;
            case 0x84353E94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E94;
            case 0x84353E9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E9C;
            case 0x84353EA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EA4;
            case 0x84353EACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EAC;
            case 0x84353ECCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353ECC;
            case 0x84353EDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EDC;
            case 0x84353EE4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EE4;
            case 0x84353EECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EEC;
            case 0x84353EF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EF4;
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
    // 0x84353EE0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_9:
L_84353EE4:
    // 0x84353EE4: b           L_84353EF8
    // 0x84353EE8: lw          $ra, 0x24($sp)
        ctx->r31 = MEM_W(ctx->r29, 0X24);
            goto L_84353EF8;
    // 0x84353EE8: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
L_84353EEC:
    // 0x84353EEC: jal         0x81408150
    ctx->r31 = 0x84353EF4u;
    // 0x84353EF0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_81408150(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x84353EF4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_84353EF4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x84353E34u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E34;
            case 0x84353E50u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E50;
            case 0x84353E58u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E58;
            case 0x84353E60u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E60;
            case 0x84353E68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E68;
            case 0x84353E70u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E70;
            case 0x84353E84u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E84;
            case 0x84353E8Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E8C;
            case 0x84353E94u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E94;
            case 0x84353E9Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353E9C;
            case 0x84353EA4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EA4;
            case 0x84353EACu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EAC;
            case 0x84353ECCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353ECC;
            case 0x84353EDCu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EDC;
            case 0x84353EE4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EE4;
            case 0x84353EECu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EEC;
            case 0x84353EF4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_84353EF4;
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
    // 0x84353EF0: or          $a0, $s0, $zero
    ctx->r4 = ctx->r16 | 0;
    after_10:
L_84353EF4:
    // 0x84353EF4: lw          $ra, 0x24($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X24);
L_84353EF8:
    // 0x84353EF8: lw          $s0, 0x20($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X20);
    // 0x84353EFC: addiu       $sp, $sp, 0x28
    ctx->r29 = ADD32(ctx->r29, 0X28);
    // 0x84353F00: jr          $ra
    {
    gpr jr_target_84353F00 = ctx->r31;
    // 0x84353F04: nop

    uint32_t jr_target_vram_84353F00 = U32(jr_target_84353F00);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_84353F00 - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_84353F00 = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_84353F00) {
    case 0x84353E34u: goto L_84353E34;
    case 0x84353E48u: goto L_84353E48;
    case 0x84353E50u: goto L_84353E50;
    case 0x84353E58u: goto L_84353E58;
    case 0x84353E60u: goto L_84353E60;
    case 0x84353E68u: goto L_84353E68;
    case 0x84353E70u: goto L_84353E70;
    case 0x84353E84u: goto L_84353E84;
    case 0x84353E8Cu: goto L_84353E8C;
    case 0x84353E94u: goto L_84353E94;
    case 0x84353E9Cu: goto L_84353E9C;
    case 0x84353EA4u: goto L_84353EA4;
    case 0x84353EACu: goto L_84353EAC;
    case 0x84353ECCu: goto L_84353ECC;
    case 0x84353EDCu: goto L_84353EDC;
    case 0x84353EE4u: goto L_84353EE4;
    case 0x84353EECu: goto L_84353EEC;
    case 0x84353EF4u: goto L_84353EF4;
    case 0x84353EF8u: goto L_84353EF8;
    default: break;
    }
    if (jr_target_vram_84353F00 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_84353F00);
        return;
    }
    return;
    }
    // 0x84353F04: nop

;}
RECOMP_FUNC void func_88306F90(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_88306F90:
    // 0x88306F90: lw          $t6, 0x4C($a0)
    ctx->r14 = MEM_W(ctx->r4, 0X4C);
    // 0x88306F94: lw          $v1, 0x24($t6)
    ctx->r3 = MEM_W(ctx->r14, 0X24);
    // 0x88306F98: slti        $at, $v1, 0x2
    ctx->r1 = SIGNED(ctx->r3) < 0X2 ? 1 : 0;
    // 0x88306F9C: bne         $at, $zero, L_88306FDC
    if (ctx->r1 != 0) {
        // 0x88306FA0: nop
    
            goto L_88306FDC;
    }
    // 0x88306FA0: nop

    // 0x88306FA4: lw          $t7, 0x38($a0)
    ctx->r15 = MEM_W(ctx->r4, 0X38);
    // 0x88306FA8: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x88306FAC: lw          $v0, 0x2C($t7)
    ctx->r2 = MEM_W(ctx->r15, 0X2C);
    // 0x88306FB0: beq         $v0, $zero, L_88306FDC
    if (ctx->r2 == 0) {
        // 0x88306FB4: nop
    
            goto L_88306FDC;
    }
    // 0x88306FB4: nop

    // 0x88306FB8: beq         $v0, $at, L_88306FD0
    if (ctx->r2 == ctx->r1) {
        // 0x88306FBC: addiu       $at, $zero, 0x2
        ctx->r1 = ADD32(0, 0X2);
            goto L_88306FD0;
    }
    // 0x88306FBC: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x88306FC0: beql        $v0, $at, L_88306FDC
    if (ctx->r2 == ctx->r1) {
        // 0x88306FC4: addiu       $v1, $v1, 0x6
        ctx->r3 = ADD32(ctx->r3, 0X6);
            goto L_88306FDC;
    }
    goto skip_0;
    // 0x88306FC4: addiu       $v1, $v1, 0x6
    ctx->r3 = ADD32(ctx->r3, 0X6);
    skip_0:
    // 0x88306FC8: jr          $ra
    {
    gpr jr_target_88306FC8 = ctx->r31;
    // 0x88306FCC: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_88306FC8 = U32(jr_target_88306FC8);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[103];
    uint32_t jr_section_offset = jr_target_vram_88306FC8 - jr_section_base;
    if (jr_section_base != 0x88300000u && jr_section_offset < 0x0001A4C0u) {
    jr_target_vram_88306FC8 = 0x88300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_88306FC8) {
    case 0x88306FD0u: goto L_88306FD0;
    case 0x88306FDCu: goto L_88306FDC;
    default: break;
    }
    if (jr_target_vram_88306FC8 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_88306FC8);
        return;
    }
    return;
    }
    // 0x88306FCC: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
L_88306FD0:
    // 0x88306FD0: jr          $ra
    {
    gpr jr_target_88306FD0 = ctx->r31;
    // 0x88306FD4: addiu       $v0, $v1, 0x5
    ctx->r2 = ADD32(ctx->r3, 0X5);
    uint32_t jr_target_vram_88306FD0 = U32(jr_target_88306FD0);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[103];
    uint32_t jr_section_offset = jr_target_vram_88306FD0 - jr_section_base;
    if (jr_section_base != 0x88300000u && jr_section_offset < 0x0001A4C0u) {
    jr_target_vram_88306FD0 = 0x88300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_88306FD0) {
    case 0x88306FD0u: goto L_88306FD0;
    case 0x88306FDCu: goto L_88306FDC;
    default: break;
    }
    if (jr_target_vram_88306FD0 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_88306FD0);
        return;
    }
    return;
    }
    // 0x88306FD4: addiu       $v0, $v1, 0x5
    ctx->r2 = ADD32(ctx->r3, 0X5);
    // 0x88306FD8: addiu       $v1, $v1, 0x6
    ctx->r3 = ADD32(ctx->r3, 0X6);
L_88306FDC:
    // 0x88306FDC: jr          $ra
    {
    gpr jr_target_88306FDC = ctx->r31;
    // 0x88306FE0: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_88306FDC = U32(jr_target_88306FDC);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[103];
    uint32_t jr_section_offset = jr_target_vram_88306FDC - jr_section_base;
    if (jr_section_base != 0x88300000u && jr_section_offset < 0x0001A4C0u) {
    jr_target_vram_88306FDC = 0x88300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_88306FDC) {
    case 0x88306FD0u: goto L_88306FD0;
    case 0x88306FDCu: goto L_88306FDC;
    default: break;
    }
    if (jr_target_vram_88306FDC != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_88306FDC);
        return;
    }
    return;
    }
    // 0x88306FE0: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void func_81409E4C(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x81409E90u: goto L_81409E90;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_81409E4C:
    // 0x81409E4C: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x81409E50: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x81409E54: lhu         $v0, 0x96($a0)
    ctx->r2 = MEM_HU(ctx->r4, 0X96);
    // 0x81409E58: lui         $at, 0x8007
    ctx->r1 = S32(U32(0X8007) << 16);
    // 0x81409E5C: lwc1        $f0, 0x74($a0)
    ctx->f0.u32l = MEM_W(ctx->r4, 0X74);
    // 0x81409E60: sra         $v0, $v0, 4
    ctx->r2 = S32(SIGNED(ctx->r2) >> 4);
    // 0x81409E64: sll         $v0, $v0, 2
    ctx->r2 = S32(ctx->r2 << 2);
    // 0x81409E68: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x81409E6C: lwc1        $f4, -0x6810($at)
    ctx->f4.u32l = MEM_W(ctx->r1, -0X6810);
    // 0x81409E70: lui         $at, 0x8007
    ctx->r1 = S32(U32(0X8007) << 16);
    // 0x81409E74: addu        $at, $at, $v0
    ctx->r1 = ADD32(ctx->r1, ctx->r2);
    // 0x81409E78: mul.s       $f6, $f4, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f4.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f6.fl = MUL_S(ctx->f4.fl, ctx->f0.fl);
    // 0x81409E7C: swc1        $f6, 0x7C($a0)
    MEM_W(0X7C, ctx->r4) = ctx->f6.u32l;
    // 0x81409E80: lwc1        $f8, -0x5810($at)
    ctx->f8.u32l = MEM_W(ctx->r1, -0X5810);
    // 0x81409E84: mul.s       $f10, $f8, $f0
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f8.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f10.fl = MUL_S(ctx->f8.fl, ctx->f0.fl);
    // 0x81409E88: jal         0x81409C10
    ctx->r31 = 0x81409E90u;
    // 0x81409E8C: swc1        $f10, 0x84($a0)
    MEM_W(0X84, ctx->r4) = ctx->f10.u32l;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_81409C10(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x81409E90u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_81409E90;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x81409E90u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_81409E90;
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
    // 0x81409E8C: swc1        $f10, 0x84($a0)
    MEM_W(0X84, ctx->r4) = ctx->f10.u32l;
    after_0:
L_81409E90:
    // 0x81409E90: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x81409E94: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x81409E98: jr          $ra
    {
    gpr jr_target_81409E98 = ctx->r31;
    // 0x81409E9C: nop

    uint32_t jr_target_vram_81409E98 = U32(jr_target_81409E98);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[147];
    uint32_t jr_section_offset = jr_target_vram_81409E98 - jr_section_base;
    if (jr_section_base != 0x81400000u && jr_section_offset < 0x0000E620u) {
    jr_target_vram_81409E98 = 0x81400000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_81409E98) {
    case 0x81409E90u: goto L_81409E90;
    default: break;
    }
    if (jr_target_vram_81409E98 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_81409E98);
        return;
    }
    return;
    }
    // 0x81409E9C: nop

;}
RECOMP_FUNC void func_87A010D4(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x87A010F4u: goto L_87A010F4;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_87A010D4:
    // 0x87A010D4: lui         $t6, 0x8781
    ctx->r14 = S32(U32(RELOC_HI16(14, 0XFC92)) << 16);
    // 0x87A010D8: lhu         $t6, -0x36E($t6)
    ctx->r14 = MEM_HU(ctx->r14, (int16_t)RELOC_LO16(14, 0XFC92));
    // 0x87A010DC: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x87A010E0: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x87A010E4: bne         $t6, $zero, L_87A010F8
    if (ctx->r14 != 0) {
        // 0x87A010E8: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_87A010F8;
    }
    // 0x87A010E8: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x87A010EC: jal         0x8004D9B0
    ctx->r31 = 0x87A010F4u;
    // 0x87A010F0: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8004D9B0(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x87A010F4u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_87A010F4;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x87A010F4u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_87A010F4;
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
    // 0x87A010F0: nop

    after_0:
L_87A010F4:
    // 0x87A010F4: or          $v1, $v0, $zero
    ctx->r3 = ctx->r2 | 0;
L_87A010F8:
    // 0x87A010F8: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x87A010FC: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x87A01100: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    // 0x87A01104: jr          $ra
    {
    gpr jr_target_87A01104 = ctx->r31;
    // 0x87A01108: nop

    uint32_t jr_target_vram_87A01104 = U32(jr_target_87A01104);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[22];
    uint32_t jr_section_offset = jr_target_vram_87A01104 - jr_section_base;
    if (jr_section_base != 0x87A00000u && jr_section_offset < 0x00001300u) {
    jr_target_vram_87A01104 = 0x87A00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_87A01104) {
    case 0x87A010F4u: goto L_87A010F4;
    case 0x87A010F8u: goto L_87A010F8;
    default: break;
    }
    if (jr_target_vram_87A01104 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_87A01104);
        return;
    }
    return;
    }
    // 0x87A01108: nop

;}
RECOMP_FUNC void func_8436EF54(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8436EF54:
    // 0x8436EF54: lui         $a1, 0x843C
    ctx->r5 = S32(U32(RELOC_HI16(259, 0XC4D90)) << 16);
    // 0x8436EF58: addiu       $a1, $a1, 0x4D90
    ctx->r5 = ADD32(ctx->r5, (int16_t)RELOC_LO16(259, 0XC4D90));
    // 0x8436EF5C: lh          $v1, 0x0($a1)
    ctx->r3 = MEM_H(ctx->r5, 0X0);
    // 0x8436EF60: lui         $a0, 0x843C
    ctx->r4 = S32(U32(RELOC_HI16(259, 0XC4D92)) << 16);
    // 0x8436EF64: addiu       $a0, $a0, 0x4D92
    ctx->r4 = ADD32(ctx->r4, (int16_t)RELOC_LO16(259, 0XC4D92));
    // 0x8436EF68: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8436EF6C: beq         $v1, $at, L_8436EF88
    if (ctx->r3 == ctx->r1) {
        // 0x8436EF70: lh          $v0, 0x0($a0)
        ctx->r2 = MEM_H(ctx->r4, 0X0);
            goto L_8436EF88;
    }
    // 0x8436EF70: lh          $v0, 0x0($a0)
    ctx->r2 = MEM_H(ctx->r4, 0X0);
    // 0x8436EF74: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x8436EF78: beq         $v1, $at, L_8436EFB0
    if (ctx->r3 == ctx->r1) {
        // 0x8436EF7C: nop
    
            goto L_8436EFB0;
    }
    // 0x8436EF7C: nop

    // 0x8436EF80: b           L_8436EFE0
    // 0x8436EF84: nop
    
            goto L_8436EFE0;
    // 0x8436EF84: nop

L_8436EF88:
    // 0x8436EF88: slti        $at, $v0, 0x140
    ctx->r1 = SIGNED(ctx->r2) < 0X140 ? 1 : 0;
    // 0x8436EF8C: beq         $at, $zero, L_8436EFA8
    if (ctx->r1 == 0) {
        // 0x8436EF90: lui         $t6, 0x843C
        ctx->r14 = S32(U32(RELOC_HI16(259, 0XC4D94)) << 16);
            goto L_8436EFA8;
    }
    // 0x8436EF90: lui         $t6, 0x843C
    ctx->r14 = S32(U32(RELOC_HI16(259, 0XC4D94)) << 16);
    // 0x8436EF94: lh          $t6, 0x4D94($t6)
    ctx->r14 = MEM_H(ctx->r14, (int16_t)RELOC_LO16(259, 0XC4D94));
    // 0x8436EF98: addu        $v0, $v0, $t6
    ctx->r2 = ADD32(ctx->r2, ctx->r14);
    // 0x8436EF9C: sll         $v0, $v0, 16
    ctx->r2 = S32(ctx->r2 << 16);
    // 0x8436EFA0: b           L_8436EFE0
    // 0x8436EFA4: sra         $v0, $v0, 16
        ctx->r2 = S32(SIGNED(ctx->r2) >> 16);
            goto L_8436EFE0;
    // 0x8436EFA4: sra         $v0, $v0, 16
    ctx->r2 = S32(SIGNED(ctx->r2) >> 16);
L_8436EFA8:
    // 0x8436EFA8: b           L_8436EFE0
    // 0x8436EFAC: sh          $zero, 0x0($a1)
        MEM_H(0X0, ctx->r5) = 0;
            goto L_8436EFE0;
    // 0x8436EFAC: sh          $zero, 0x0($a1)
    MEM_H(0X0, ctx->r5) = 0;
L_8436EFB0:
    // 0x8436EFB0: blez        $v0, L_8436EFD0
    if (SIGNED(ctx->r2) <= 0) {
        // 0x8436EFB4: addiu       $t8, $zero, 0x1
        ctx->r24 = ADD32(0, 0X1);
            goto L_8436EFD0;
    }
    // 0x8436EFB4: addiu       $t8, $zero, 0x1
    ctx->r24 = ADD32(0, 0X1);
    // 0x8436EFB8: lui         $t7, 0x843C
    ctx->r15 = S32(U32(RELOC_HI16(259, 0XC4D94)) << 16);
    // 0x8436EFBC: lh          $t7, 0x4D94($t7)
    ctx->r15 = MEM_H(ctx->r15, (int16_t)RELOC_LO16(259, 0XC4D94));
    // 0x8436EFC0: subu        $v0, $v0, $t7
    ctx->r2 = SUB32(ctx->r2, ctx->r15);
    // 0x8436EFC4: sll         $v0, $v0, 16
    ctx->r2 = S32(ctx->r2 << 16);
    // 0x8436EFC8: b           L_8436EFD4
    // 0x8436EFCC: sra         $v0, $v0, 16
        ctx->r2 = S32(SIGNED(ctx->r2) >> 16);
            goto L_8436EFD4;
    // 0x8436EFCC: sra         $v0, $v0, 16
    ctx->r2 = S32(SIGNED(ctx->r2) >> 16);
L_8436EFD0:
    // 0x8436EFD0: sh          $t8, 0x0($a1)
    MEM_H(0X0, ctx->r5) = ctx->r24;
L_8436EFD4:
    // 0x8436EFD4: bgez        $v0, L_8436EFE0
    if (SIGNED(ctx->r2) >= 0) {
        // 0x8436EFD8: nop
    
            goto L_8436EFE0;
    }
    // 0x8436EFD8: nop

    // 0x8436EFDC: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8436EFE0:
    // 0x8436EFE0: jr          $ra
    {
    gpr jr_target_8436EFE0 = ctx->r31;
    // 0x8436EFE4: sh          $v0, 0x0($a0)
    MEM_H(0X0, ctx->r4) = ctx->r2;
    uint32_t jr_target_vram_8436EFE0 = U32(jr_target_8436EFE0);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[259];
    uint32_t jr_section_offset = jr_target_vram_8436EFE0 - jr_section_base;
    if (jr_section_base != 0x84300000u && jr_section_offset < 0x0008E440u) {
    jr_target_vram_8436EFE0 = 0x84300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8436EFE0) {
    case 0x8436EF88u: goto L_8436EF88;
    case 0x8436EFA8u: goto L_8436EFA8;
    case 0x8436EFB0u: goto L_8436EFB0;
    case 0x8436EFD0u: goto L_8436EFD0;
    case 0x8436EFD4u: goto L_8436EFD4;
    case 0x8436EFE0u: goto L_8436EFE0;
    default: break;
    }
    if (jr_target_vram_8436EFE0 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8436EFE0);
        return;
    }
    return;
    }
    // 0x8436EFE4: sh          $v0, 0x0($a0)
    MEM_H(0X0, ctx->r4) = ctx->r2;
;}
RECOMP_FUNC void func_885032E4(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_885032E4:
    // 0x885032E4: lw          $v0, 0x2C($a0)
    ctx->r2 = MEM_W(ctx->r4, 0X2C);
    // 0x885032E8: lhu         $t6, 0x28($v0)
    ctx->r14 = MEM_HU(ctx->r2, 0X28);
    // 0x885032EC: andi        $t7, $t6, 0x1
    ctx->r15 = ctx->r14 & 0X1;
    // 0x885032F0: bnel        $t7, $zero, L_88503304
    if (ctx->r15 != 0) {
        // 0x885032F4: lw          $t8, 0x30($v0)
        ctx->r24 = MEM_W(ctx->r2, 0X30);
            goto L_88503304;
    }
    goto skip_0;
    // 0x885032F4: lw          $t8, 0x30($v0)
    ctx->r24 = MEM_W(ctx->r2, 0X30);
    skip_0:
    // 0x885032F8: jr          $ra
    {
    gpr jr_target_885032F8 = ctx->r31;
    // 0x885032FC: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    uint32_t jr_target_vram_885032F8 = U32(jr_target_885032F8);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[111];
    uint32_t jr_section_offset = jr_target_vram_885032F8 - jr_section_base;
    if (jr_section_base != 0x88500000u && jr_section_offset < 0x0000CFE0u) {
    jr_target_vram_885032F8 = 0x88500000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_885032F8) {
    case 0x88503304u: goto L_88503304;
    case 0x88503328u: goto L_88503328;
    case 0x88503334u: goto L_88503334;
    default: break;
    }
    if (jr_target_vram_885032F8 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_885032F8);
        return;
    }
    return;
    }
    // 0x885032FC: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    // 0x88503300: lw          $t8, 0x30($v0)
    ctx->r24 = MEM_W(ctx->r2, 0X30);
L_88503304:
    // 0x88503304: andi        $t9, $t8, 0x2
    ctx->r25 = ctx->r24 & 0X2;
    // 0x88503308: beql        $t9, $zero, L_88503328
    if (ctx->r25 == 0) {
        // 0x8850330C: lw          $v0, 0x30($a0)
        ctx->r2 = MEM_W(ctx->r4, 0X30);
            goto L_88503328;
    }
    goto skip_1;
    // 0x8850330C: lw          $v0, 0x30($a0)
    ctx->r2 = MEM_W(ctx->r4, 0X30);
    skip_1:
    // 0x88503310: lw          $v0, 0x30($a0)
    ctx->r2 = MEM_W(ctx->r4, 0X30);
    // 0x88503314: lhu         $t0, 0x28($v0)
    ctx->r8 = MEM_HU(ctx->r2, 0X28);
    // 0x88503318: ori         $t1, $t0, 0x200
    ctx->r9 = ctx->r8 | 0X200;
    // 0x8850331C: b           L_88503334
    // 0x88503320: sh          $t1, 0x28($v0)
        MEM_H(0X28, ctx->r2) = ctx->r9;
            goto L_88503334;
    // 0x88503320: sh          $t1, 0x28($v0)
    MEM_H(0X28, ctx->r2) = ctx->r9;
    // 0x88503324: lw          $v0, 0x30($a0)
    ctx->r2 = MEM_W(ctx->r4, 0X30);
L_88503328:
    // 0x88503328: lhu         $t2, 0x28($v0)
    ctx->r10 = MEM_HU(ctx->r2, 0X28);
    // 0x8850332C: ori         $t3, $t2, 0x100
    ctx->r11 = ctx->r10 | 0X100;
    // 0x88503330: sh          $t3, 0x28($v0)
    MEM_H(0X28, ctx->r2) = ctx->r11;
L_88503334:
    // 0x88503334: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    // 0x88503338: jr          $ra
    {
    gpr jr_target_88503338 = ctx->r31;
    // 0x8850333C: nop

    uint32_t jr_target_vram_88503338 = U32(jr_target_88503338);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[111];
    uint32_t jr_section_offset = jr_target_vram_88503338 - jr_section_base;
    if (jr_section_base != 0x88500000u && jr_section_offset < 0x0000CFE0u) {
    jr_target_vram_88503338 = 0x88500000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_88503338) {
    case 0x88503304u: goto L_88503304;
    case 0x88503328u: goto L_88503328;
    case 0x88503334u: goto L_88503334;
    default: break;
    }
    if (jr_target_vram_88503338 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_88503338);
        return;
    }
    return;
    }
    // 0x8850333C: nop

;}
RECOMP_FUNC void func_80043514(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_80043514:
    // 0x80043514: lui         $t6, 0x8010
    ctx->r14 = S32(U32(0X8010) << 16);
    // 0x80043518: addiu       $t6, $t6, -0x32A0
    ctx->r14 = ADD32(ctx->r14, -0X32A0);
    // 0x8004351C: addu        $v1, $a0, $t6
    ctx->r3 = ADD32(ctx->r4, ctx->r14);
    // 0x80043520: lbu         $t7, 0x0($v1)
    ctx->r15 = MEM_BU(ctx->r3, 0X0);
    // 0x80043524: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    // 0x80043528: ori         $t8, $t7, 0x1
    ctx->r24 = ctx->r15 | 0X1;
    // 0x8004352C: jr          $ra
    {
    gpr jr_target_8004352C = ctx->r31;
    // 0x80043530: sb          $t8, 0x0($v1)
    MEM_B(0X0, ctx->r3) = ctx->r24;
    uint32_t jr_target_vram_8004352C = U32(jr_target_8004352C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[5];
    uint32_t jr_section_offset = jr_target_vram_8004352C - jr_section_base;
    if (jr_section_base != 0x80000400u && jr_section_offset < 0x0007E980u) {
    jr_target_vram_8004352C = 0x80000400u + jr_section_offset;
    }
    }
    if (jr_target_vram_8004352C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8004352C);
        return;
    }
    return;
    }
    // 0x80043530: sb          $t8, 0x0($v1)
    MEM_B(0X0, ctx->r3) = ctx->r24;
;}
RECOMP_FUNC void func_84001AD8(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_84001AD8:
    // 0x84001AD8: jr          $ra
    {
    gpr jr_target_84001AD8 = ctx->r31;
    // 0x84001ADC: nop

    uint32_t jr_target_vram_84001AD8 = U32(jr_target_84001AD8);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[243];
    uint32_t jr_section_offset = jr_target_vram_84001AD8 - jr_section_base;
    if (jr_section_base != 0x84000000u && jr_section_offset < 0x00002D00u) {
    jr_target_vram_84001AD8 = 0x84000000u + jr_section_offset;
    }
    }
    if (jr_target_vram_84001AD8 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_84001AD8);
        return;
    }
    return;
    }
    // 0x84001ADC: nop

;}
RECOMP_FUNC void func_81409404(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x8140941Cu: goto L_8140941C;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_81409404:
    // 0x81409404: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x81409408: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x8140940C: sw          $a0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r4;
    // 0x81409410: sw          $a2, 0x20($sp)
    MEM_W(0X20, ctx->r29) = ctx->r6;
    // 0x81409414: jal         0x81400B00
    ctx->r31 = 0x8140941Cu;
    // 0x81409418: or          $a0, $a1, $zero
    ctx->r4 = ctx->r5 | 0;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_81400B00(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x8140941Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_8140941C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x8140941Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_8140941C;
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
    // 0x81409418: or          $a0, $a1, $zero
    ctx->r4 = ctx->r5 | 0;
    after_0:
L_8140941C:
    // 0x8140941C: mtc1        $v0, $f4
    ctx->f4.u32l = ctx->r2;
    // 0x81409420: mtc1        $zero, $f6
    ctx->f6.u32l = 0;
    // 0x81409424: lw          $v1, 0x18($sp)
    ctx->r3 = MEM_W(ctx->r29, 0X18);
    // 0x81409428: cvt.s.w     $f0, $f4
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    ctx->f0.fl = CVT_S_W(ctx->f4.u32l);
    // 0x8140942C: lw          $a0, 0x20($sp)
    ctx->r4 = MEM_W(ctx->r29, 0X20);
    // 0x81409430: c.le.s      $f6, $f0
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 0);
    c1cs = ctx->f6.fl <= ctx->f0.fl;
    // 0x81409434: nop

    // 0x81409438: bc1fl       L_81409464
    if (!c1cs) {
        // 0x8140943C: mtc1        $a0, $f6
        ctx->f6.u32l = ctx->r4;
            goto L_81409464;
    }
    goto skip_0;
    // 0x8140943C: mtc1        $a0, $f6
    ctx->f6.u32l = ctx->r4;
    skip_0:
    // 0x81409440: mtc1        $a0, $f8
    ctx->f8.u32l = ctx->r4;
    // 0x81409444: lui         $at, 0x8141
    ctx->r1 = S32(U32(RELOC_HI16(147, 0XE62C)) << 16);
    // 0x81409448: lwc1        $f18, -0x19D4($at)
    ctx->f18.u32l = MEM_W(ctx->r1, (int16_t)RELOC_LO16(147, 0XE62C));
    // 0x8140944C: cvt.s.w     $f10, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 8);
    ctx->f10.fl = CVT_S_W(ctx->f8.u32l);
    // 0x81409450: add.s       $f16, $f10, $f0
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f0.fl); 
    ctx->f16.fl = ctx->f10.fl + ctx->f0.fl;
    // 0x81409454: mul.s       $f4, $f16, $f18
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 18);
    NAN_CHECK(ctx->f16.fl); NAN_CHECK(ctx->f18.fl); 
    ctx->f4.fl = MUL_S(ctx->f16.fl, ctx->f18.fl);
    // 0x81409458: b           L_8140947C
    // 0x8140945C: swc1        $f4, 0x38($v1)
        MEM_W(0X38, ctx->r3) = ctx->f4.u32l;
            goto L_8140947C;
    // 0x8140945C: swc1        $f4, 0x38($v1)
    MEM_W(0X38, ctx->r3) = ctx->f4.u32l;
    // 0x81409460: mtc1        $a0, $f6
    ctx->f6.u32l = ctx->r4;
L_81409464:
    // 0x81409464: lui         $at, 0x8141
    ctx->r1 = S32(U32(RELOC_HI16(147, 0XE62C)) << 16);
    // 0x81409468: lwc1        $f16, -0x19D4($at)
    ctx->f16.u32l = MEM_W(ctx->r1, (int16_t)RELOC_LO16(147, 0XE62C));
    // 0x8140946C: cvt.s.w     $f8, $f6
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 6);
    ctx->f8.fl = CVT_S_W(ctx->f6.u32l);
    // 0x81409470: sub.s       $f10, $f0, $f8
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    NAN_CHECK(ctx->f0.fl); NAN_CHECK(ctx->f8.fl); 
    ctx->f10.fl = ctx->f0.fl - ctx->f8.fl;
    // 0x81409474: mul.s       $f18, $f10, $f16
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 16);
    NAN_CHECK(ctx->f10.fl); NAN_CHECK(ctx->f16.fl); 
    ctx->f18.fl = MUL_S(ctx->f10.fl, ctx->f16.fl);
    // 0x81409478: swc1        $f18, 0x38($v1)
    MEM_W(0X38, ctx->r3) = ctx->f18.u32l;
L_8140947C:
    // 0x8140947C: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x81409480: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x81409484: jr          $ra
    {
    gpr jr_target_81409484 = ctx->r31;
    // 0x81409488: nop

    uint32_t jr_target_vram_81409484 = U32(jr_target_81409484);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[147];
    uint32_t jr_section_offset = jr_target_vram_81409484 - jr_section_base;
    if (jr_section_base != 0x81400000u && jr_section_offset < 0x0000E620u) {
    jr_target_vram_81409484 = 0x81400000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_81409484) {
    case 0x8140941Cu: goto L_8140941C;
    case 0x81409464u: goto L_81409464;
    case 0x8140947Cu: goto L_8140947C;
    default: break;
    }
    if (jr_target_vram_81409484 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_81409484);
        return;
    }
    return;
    }
    // 0x81409488: nop

;}
