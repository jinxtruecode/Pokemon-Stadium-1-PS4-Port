#include "recomp.h"
#include "funcs.h"

RECOMP_FUNC void func_86102F30(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x86102F5Cu: goto L_86102F5C;
        case 0x86102F68u: goto L_86102F68;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_86102F30:
    // 0x86102F30: addiu       $t6, $zero, 0xC
    ctx->r14 = ADD32(0, 0XC);
    // 0x86102F34: lui         $at, 0x8610
    ctx->r1 = S32(U32(RELOC_HI16(35, 0X5498)) << 16);
    // 0x86102F38: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x86102F3C: sw          $t6, 0x5498($at)
    MEM_W((int16_t)RELOC_LO16(35, 0X5498), ctx->r1) = ctx->r14;
    // 0x86102F40: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x86102F44: lui         $at, 0x8610
    ctx->r1 = S32(U32(RELOC_HI16(35, 0X549C)) << 16);
    // 0x86102F48: lui         $a0, 0x8610
    ctx->r4 = S32(U32(RELOC_HI16(35, 0X5BD0)) << 16);
    // 0x86102F4C: sw          $zero, 0x549C($at)
    MEM_W((int16_t)RELOC_LO16(35, 0X549C), ctx->r1) = 0;
    // 0x86102F50: addiu       $a0, $a0, 0x5BD0
    ctx->r4 = ADD32(ctx->r4, (int16_t)RELOC_LO16(35, 0X5BD0));
    // 0x86102F54: jal         0x8001BD04
    ctx->r31 = 0x86102F5Cu;
    // 0x86102F58: addiu       $a1, $zero, 0x4
    ctx->r5 = ADD32(0, 0X4);
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8001BD04(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x86102F5Cu) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_86102F5C;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x86102F5Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86102F5C;
            case 0x86102F68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86102F68;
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
    // 0x86102F58: addiu       $a1, $zero, 0x4
    ctx->r5 = ADD32(0, 0X4);
    after_0:
L_86102F5C:
    // 0x86102F5C: lui         $a0, 0x8610
    ctx->r4 = S32(U32(RELOC_HI16(35, 0X5BD0)) << 16);
    // 0x86102F60: jal         0x80017788
    ctx->r31 = 0x86102F68u;
    // 0x86102F64: addiu       $a0, $a0, 0x5BD0
    ctx->r4 = ADD32(ctx->r4, (int16_t)RELOC_LO16(35, 0X5BD0));
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80017788(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x86102F68u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_86102F68;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x86102F5Cu:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86102F5C;
            case 0x86102F68u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_86102F68;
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
    // 0x86102F64: addiu       $a0, $a0, 0x5BD0
    ctx->r4 = ADD32(ctx->r4, (int16_t)RELOC_LO16(35, 0X5BD0));
    after_1:
L_86102F68:
    // 0x86102F68: lui         $at, 0x8610
    ctx->r1 = S32(U32(RELOC_HI16(35, 0X5C18)) << 16);
    // 0x86102F6C: sw          $zero, 0x5C18($at)
    MEM_W((int16_t)RELOC_LO16(35, 0X5C18), ctx->r1) = 0;
    // 0x86102F70: lui         $t7, 0x8610
    ctx->r15 = S32(U32(RELOC_HI16(35, 0X54C0)) << 16);
    // 0x86102F74: lui         $v0, 0x8610
    ctx->r2 = S32(U32(RELOC_HI16(35, 0X5BC4)) << 16);
    // 0x86102F78: addiu       $t7, $t7, 0x54C0
    ctx->r15 = ADD32(ctx->r15, (int16_t)RELOC_LO16(35, 0X54C0));
    // 0x86102F7C: lui         $at, 0x8610
    ctx->r1 = S32(U32(RELOC_HI16(35, 0X5BC4)) << 16);
    // 0x86102F80: addiu       $v0, $v0, 0x5BC4
    ctx->r2 = ADD32(ctx->r2, (int16_t)RELOC_LO16(35, 0X5BC4));
    // 0x86102F84: sw          $t7, 0x5BC4($at)
    MEM_W((int16_t)RELOC_LO16(35, 0X5BC4), ctx->r1) = ctx->r15;
    // 0x86102F88: lw          $t8, 0x0($v0)
    ctx->r24 = MEM_W(ctx->r2, 0X0);
    // 0x86102F8C: lui         $t9, 0x8610
    ctx->r25 = S32(U32(RELOC_HI16(35, 0X5680)) << 16);
    // 0x86102F90: addiu       $t9, $t9, 0x5680
    ctx->r25 = ADD32(ctx->r25, (int16_t)RELOC_LO16(35, 0X5680));
    // 0x86102F94: sh          $zero, 0x1A6($t8)
    MEM_H(0X1A6, ctx->r24) = 0;
    // 0x86102F98: sw          $t9, 0x5BC4($at)
    MEM_W((int16_t)RELOC_LO16(35, 0X5BC4), ctx->r1) = ctx->r25;
    // 0x86102F9C: lw          $t0, 0x0($v0)
    ctx->r8 = MEM_W(ctx->r2, 0X0);
    // 0x86102FA0: lui         $t1, 0x8610
    ctx->r9 = S32(U32(RELOC_HI16(35, 0X5840)) << 16);
    // 0x86102FA4: addiu       $t1, $t1, 0x5840
    ctx->r9 = ADD32(ctx->r9, (int16_t)RELOC_LO16(35, 0X5840));
    // 0x86102FA8: sh          $zero, 0x1A6($t0)
    MEM_H(0X1A6, ctx->r8) = 0;
    // 0x86102FAC: sw          $t1, 0x5BC4($at)
    MEM_W((int16_t)RELOC_LO16(35, 0X5BC4), ctx->r1) = ctx->r9;
    // 0x86102FB0: lw          $t2, 0x0($v0)
    ctx->r10 = MEM_W(ctx->r2, 0X0);
    // 0x86102FB4: lui         $t3, 0x8610
    ctx->r11 = S32(U32(RELOC_HI16(35, 0X5A00)) << 16);
    // 0x86102FB8: addiu       $t3, $t3, 0x5A00
    ctx->r11 = ADD32(ctx->r11, (int16_t)RELOC_LO16(35, 0X5A00));
    // 0x86102FBC: sh          $zero, 0x1A6($t2)
    MEM_H(0X1A6, ctx->r10) = 0;
    // 0x86102FC0: sw          $t3, 0x5BC4($at)
    MEM_W((int16_t)RELOC_LO16(35, 0X5BC4), ctx->r1) = ctx->r11;
    // 0x86102FC4: lw          $t4, 0x0($v0)
    ctx->r12 = MEM_W(ctx->r2, 0X0);
    // 0x86102FC8: sh          $zero, 0x1A6($t4)
    MEM_H(0X1A6, ctx->r12) = 0;
    // 0x86102FCC: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x86102FD0: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x86102FD4: jr          $ra
    {
    gpr jr_target_86102FD4 = ctx->r31;
    // 0x86102FD8: nop

    uint32_t jr_target_vram_86102FD4 = U32(jr_target_86102FD4);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[35];
    uint32_t jr_section_offset = jr_target_vram_86102FD4 - jr_section_base;
    if (jr_section_base != 0x86100000u && jr_section_offset < 0x00005480u) {
    jr_target_vram_86102FD4 = 0x86100000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_86102FD4) {
    case 0x86102F5Cu: goto L_86102F5C;
    case 0x86102F68u: goto L_86102F68;
    default: break;
    }
    if (jr_target_vram_86102FD4 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_86102FD4);
        return;
    }
    return;
    }
    // 0x86102FD8: nop

;}
RECOMP_FUNC void func_885065E0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x885066A0u: goto L_885066A0;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_885065E0:
    // 0x885065E0: addiu       $sp, $sp, -0x60
    ctx->r29 = ADD32(ctx->r29, -0X60);
    // 0x885065E4: sw          $ra, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r31;
    // 0x885065E8: sw          $s0, 0x18($sp)
    MEM_W(0X18, ctx->r29) = ctx->r16;
    // 0x885065EC: sw          $a1, 0x64($sp)
    MEM_W(0X64, ctx->r29) = ctx->r5;
    // 0x885065F0: sw          $zero, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = 0;
    // 0x885065F4: lw          $v0, 0x2C($a0)
    ctx->r2 = MEM_W(ctx->r4, 0X2C);
    // 0x885065F8: or          $s0, $a0, $zero
    ctx->r16 = ctx->r4 | 0;
    // 0x885065FC: or          $t4, $zero, $zero
    ctx->r12 = 0 | 0;
    // 0x88506600: beq         $v0, $zero, L_88506614
    if (ctx->r2 == 0) {
        // 0x88506604: nop
    
            goto L_88506614;
    }
    // 0x88506604: nop

    // 0x88506608: lw          $v1, 0x8($v0)
    ctx->r3 = MEM_W(ctx->r2, 0X8);
    // 0x8850660C: bnel        $v1, $zero, L_88506620
    if (ctx->r3 != 0) {
        // 0x88506610: lh          $t0, 0x48($s0)
        ctx->r8 = MEM_H(ctx->r16, 0X48);
            goto L_88506620;
    }
    goto skip_0;
    // 0x88506610: lh          $t0, 0x48($s0)
    ctx->r8 = MEM_H(ctx->r16, 0X48);
    skip_0:
L_88506614:
    // 0x88506614: b           L_88506BE8
    // 0x88506618: or          $v0, $zero, $zero
        ctx->r2 = 0 | 0;
            goto L_88506BE8;
    // 0x88506618: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    // 0x8850661C: lh          $t0, 0x48($s0)
    ctx->r8 = MEM_H(ctx->r16, 0X48);
L_88506620:
    // 0x88506620: lw          $v0, 0x38($s0)
    ctx->r2 = MEM_W(ctx->r16, 0X38);
    // 0x88506624: sw          $t4, 0x34($sp)
    MEM_W(0X34, ctx->r29) = ctx->r12;
    // 0x88506628: addu        $t6, $v1, $t0
    ctx->r14 = ADD32(ctx->r3, ctx->r8);
    // 0x8850662C: addiu       $t7, $t6, -0x1
    ctx->r15 = ADD32(ctx->r14, -0X1);
    // 0x88506630: div         $zero, $t7, $t0
    lo = S32(S64(S32(ctx->r15)) / S64(S32(ctx->r8))); hi = S32(S64(S32(ctx->r15)) % S64(S32(ctx->r8)));
    // 0x88506634: mflo        $t2
    ctx->r10 = lo;
    // 0x88506638: sw          $t2, 0x48($sp)
    MEM_W(0X48, ctx->r29) = ctx->r10;
    // 0x8850663C: bne         $t0, $zero, L_88506648
    if (ctx->r8 != 0) {
        // 0x88506640: nop
    
            goto L_88506648;
    }
    // 0x88506640: nop

    // 0x88506644: break       7
    do_break(2286970436);
L_88506648:
    // 0x88506648: addiu       $at, $zero, -0x1
    ctx->r1 = ADD32(0, -0X1);
    // 0x8850664C: bne         $t0, $at, L_88506660
    if (ctx->r8 != ctx->r1) {
        // 0x88506650: lui         $at, 0x8000
        ctx->r1 = S32(U32(0X8000) << 16);
            goto L_88506660;
    }
    // 0x88506650: lui         $at, 0x8000
    ctx->r1 = S32(U32(0X8000) << 16);
    // 0x88506654: bne         $t7, $at, L_88506660
    if (ctx->r15 != ctx->r1) {
        // 0x88506658: nop
    
            goto L_88506660;
    }
    // 0x88506658: nop

    // 0x8850665C: break       6
    do_break(2286970460);
L_88506660:
    // 0x88506660: div         $zero, $v0, $t0
    lo = S32(S64(S32(ctx->r2)) / S64(S32(ctx->r8))); hi = S32(S64(S32(ctx->r2)) % S64(S32(ctx->r8)));
    // 0x88506664: mflo        $ra
    ctx->r31 = lo;
    // 0x88506668: mfhi        $t5
    ctx->r13 = hi;
    // 0x8850666C: sw          $ra, 0x54($sp)
    MEM_W(0X54, ctx->r29) = ctx->r31;
    // 0x88506670: bne         $t0, $zero, L_8850667C
    if (ctx->r8 != 0) {
        // 0x88506674: nop
    
            goto L_8850667C;
    }
    // 0x88506674: nop

    // 0x88506678: break       7
    do_break(2286970488);
L_8850667C:
    // 0x8850667C: addiu       $at, $zero, -0x1
    ctx->r1 = ADD32(0, -0X1);
    // 0x88506680: bne         $t0, $at, L_88506694
    if (ctx->r8 != ctx->r1) {
        // 0x88506684: lui         $at, 0x8000
        ctx->r1 = S32(U32(0X8000) << 16);
            goto L_88506694;
    }
    // 0x88506684: lui         $at, 0x8000
    ctx->r1 = S32(U32(0X8000) << 16);
    // 0x88506688: bne         $v0, $at, L_88506694
    if (ctx->r2 != ctx->r1) {
        // 0x8850668C: nop
    
            goto L_88506694;
    }
    // 0x8850668C: nop

    // 0x88506690: break       6
    do_break(2286970512);
L_88506694:
    // 0x88506694: sw          $t5, 0x58($sp)
    MEM_W(0X58, ctx->r29) = ctx->r13;
    // 0x88506698: jal         0x8001F750
    ctx->r31 = 0x885066A0u;
    // 0x8850669C: nop

    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_8001F750(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x885066A0u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_885066A0;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x885066A0u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_885066A0;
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
    // 0x8850669C: nop

    after_0:
L_885066A0:
    // 0x885066A0: andi        $t8, $v0, 0xFFFF
    ctx->r24 = ctx->r2 & 0XFFFF;
    // 0x885066A4: addiu       $at, $zero, 0x800
    ctx->r1 = ADD32(0, 0X800);
    // 0x885066A8: lw          $t2, 0x48($sp)
    ctx->r10 = MEM_W(ctx->r29, 0X48);
    // 0x885066AC: lw          $t4, 0x34($sp)
    ctx->r12 = MEM_W(ctx->r29, 0X34);
    // 0x885066B0: lw          $t5, 0x58($sp)
    ctx->r13 = MEM_W(ctx->r29, 0X58);
    // 0x885066B4: lw          $ra, 0x54($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X54);
    // 0x885066B8: sw          $t8, 0x24($sp)
    MEM_W(0X24, ctx->r29) = ctx->r24;
    // 0x885066BC: bne         $t8, $at, L_885067C8
    if (ctx->r24 != ctx->r1) {
        // 0x885066C0: or          $t9, $t8, $zero
        ctx->r25 = ctx->r24 | 0;
            goto L_885067C8;
    }
    // 0x885066C0: or          $t9, $t8, $zero
    ctx->r25 = ctx->r24 | 0;
    // 0x885066C4: addiu       $t3, $t2, -0x1
    ctx->r11 = ADD32(ctx->r10, -0X1);
    // 0x885066C8: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    // 0x885066CC: blez        $t3, L_88506788
    if (SIGNED(ctx->r11) <= 0) {
        // 0x885066D0: or          $t1, $ra, $zero
        ctx->r9 = ctx->r31 | 0;
            goto L_88506788;
    }
    // 0x885066D0: or          $t1, $ra, $zero
    ctx->r9 = ctx->r31 | 0;
    // 0x885066D4: lh          $t0, 0x48($s0)
    ctx->r8 = MEM_H(ctx->r16, 0X48);
    // 0x885066D8: lh          $t5, 0x4C($s0)
    ctx->r13 = MEM_H(ctx->r16, 0X4C);
    // 0x885066DC: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
L_885066E0:
    // 0x885066E0: bne         $t1, $zero, L_885066F0
    if (ctx->r9 != 0) {
        // 0x885066E4: or          $a3, $t5, $zero
        ctx->r7 = ctx->r13 | 0;
            goto L_885066F0;
    }
    // 0x885066E4: or          $a3, $t5, $zero
    ctx->r7 = ctx->r13 | 0;
    // 0x885066E8: b           L_885066F4
    // 0x885066EC: or          $v0, $t2, $zero
        ctx->r2 = ctx->r10 | 0;
            goto L_885066F4;
    // 0x885066EC: or          $v0, $t2, $zero
    ctx->r2 = ctx->r10 | 0;
L_885066F0:
    // 0x885066F0: or          $v0, $t1, $zero
    ctx->r2 = ctx->r9 | 0;
L_885066F4:
    // 0x885066F4: blez        $t0, L_88506768
    if (SIGNED(ctx->r8) <= 0) {
        // 0x885066F8: addiu       $t1, $v0, -0x1
        ctx->r9 = ADD32(ctx->r2, -0X1);
            goto L_88506768;
    }
    // 0x885066F8: addiu       $t1, $v0, -0x1
    ctx->r9 = ADD32(ctx->r2, -0X1);
    // 0x885066FC: multu       $t0, $t1
    result = U64(U32(ctx->r8)) * U64(U32(ctx->r9)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x88506700: lw          $t6, 0x2C($s0)
    ctx->r14 = MEM_W(ctx->r16, 0X2C);
    // 0x88506704: lw          $v1, 0x8($t6)
    ctx->r3 = MEM_W(ctx->r14, 0X8);
    // 0x88506708: mflo        $a2
    ctx->r6 = lo;
    // 0x8850670C: nop

    // 0x88506710: nop

L_88506714:
    // 0x88506714: addu        $v0, $a2, $a3
    ctx->r2 = ADD32(ctx->r6, ctx->r7);
    // 0x88506718: slt         $at, $v0, $v1
    ctx->r1 = SIGNED(ctx->r2) < SIGNED(ctx->r3) ? 1 : 0;
    // 0x8850671C: beq         $at, $zero, L_88506748
    if (ctx->r1 == 0) {
        // 0x88506720: nop
    
            goto L_88506748;
    }
    // 0x88506720: nop

    // 0x88506724: lw          $t7, 0x34($s0)
    ctx->r15 = MEM_W(ctx->r16, 0X34);
    // 0x88506728: sll         $t8, $v0, 1
    ctx->r24 = S32(ctx->r2 << 1);
    // 0x8850672C: addu        $t9, $t7, $t8
    ctx->r25 = ADD32(ctx->r15, ctx->r24);
    // 0x88506730: lhu         $t6, 0x0($t9)
    ctx->r14 = MEM_HU(ctx->r25, 0X0);
    // 0x88506734: andi        $t7, $t6, 0x4
    ctx->r15 = ctx->r14 & 0X4;
    // 0x88506738: bne         $t7, $zero, L_88506748
    if (ctx->r15 != 0) {
        // 0x8850673C: nop
    
            goto L_88506748;
    }
    // 0x8850673C: nop

    // 0x88506740: b           L_88506768
    // 0x88506744: addiu       $t4, $zero, 0x1
        ctx->r12 = ADD32(0, 0X1);
            goto L_88506768;
    // 0x88506744: addiu       $t4, $zero, 0x1
    ctx->r12 = ADD32(0, 0X1);
L_88506748:
    // 0x88506748: bne         $a3, $zero, L_88506758
    if (ctx->r7 != 0) {
        // 0x8850674C: addiu       $a1, $a1, 0x1
        ctx->r5 = ADD32(ctx->r5, 0X1);
            goto L_88506758;
    }
    // 0x8850674C: addiu       $a1, $a1, 0x1
    ctx->r5 = ADD32(ctx->r5, 0X1);
    // 0x88506750: b           L_8850675C
    // 0x88506754: or          $v0, $t0, $zero
        ctx->r2 = ctx->r8 | 0;
            goto L_8850675C;
    // 0x88506754: or          $v0, $t0, $zero
    ctx->r2 = ctx->r8 | 0;
L_88506758:
    // 0x88506758: or          $v0, $a3, $zero
    ctx->r2 = ctx->r7 | 0;
L_8850675C:
    // 0x8850675C: slt         $at, $a1, $t0
    ctx->r1 = SIGNED(ctx->r5) < SIGNED(ctx->r8) ? 1 : 0;
    // 0x88506760: bne         $at, $zero, L_88506714
    if (ctx->r1 != 0) {
        // 0x88506764: addiu       $a3, $v0, -0x1
        ctx->r7 = ADD32(ctx->r2, -0X1);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x88506760u)
            goto L_88506714;
    }
    // 0x88506764: addiu       $a3, $v0, -0x1
    ctx->r7 = ADD32(ctx->r2, -0X1);
L_88506768:
    // 0x88506768: beql        $t4, $zero, L_8850677C
    if (ctx->r12 == 0) {
        // 0x8850676C: addiu       $a0, $a0, 0x1
        ctx->r4 = ADD32(ctx->r4, 0X1);
            goto L_8850677C;
    }
    goto skip_1;
    // 0x8850676C: addiu       $a0, $a0, 0x1
    ctx->r4 = ADD32(ctx->r4, 0X1);
    skip_1:
    // 0x88506770: b           L_88506788
    // 0x88506774: sw          $a3, 0x50($sp)
        MEM_W(0X50, ctx->r29) = ctx->r7;
            goto L_88506788;
    // 0x88506774: sw          $a3, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r7;
    // 0x88506778: addiu       $a0, $a0, 0x1
    ctx->r4 = ADD32(ctx->r4, 0X1);
L_8850677C:
    // 0x8850677C: bnel        $a0, $t3, L_885066E0
    if (ctx->r4 != ctx->r11) {
        // 0x88506780: or          $a1, $zero, $zero
        ctx->r5 = 0 | 0;
        RECOMP_LOOP_CHECKPOINT_VRAM(0x8850677Cu)
            goto L_885066E0;
    }
    goto skip_2;
    // 0x88506780: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
    skip_2:
    // 0x88506784: sw          $a3, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r7;
L_88506788:
    // 0x88506788: lhu         $t8, 0x28($s0)
    ctx->r24 = MEM_HU(ctx->r16, 0X28);
    // 0x8850678C: lw          $a3, 0x50($sp)
    ctx->r7 = MEM_W(ctx->r29, 0X50);
    // 0x88506790: andi        $t9, $t8, 0x200
    ctx->r25 = ctx->r24 & 0X200;
    // 0x88506794: beql        $t9, $zero, L_885067C0
    if (ctx->r25 == 0) {
        // 0x88506798: sw          $a3, 0x50($sp)
        MEM_W(0X50, ctx->r29) = ctx->r7;
            goto L_885067C0;
    }
    goto skip_3;
    // 0x88506798: sw          $a3, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r7;
    skip_3:
    // 0x8850679C: beql        $t4, $zero, L_885067B4
    if (ctx->r12 == 0) {
        // 0x885067A0: addiu       $t6, $zero, 0x8
        ctx->r14 = ADD32(0, 0X8);
            goto L_885067B4;
    }
    goto skip_4;
    // 0x885067A0: addiu       $t6, $zero, 0x8
    ctx->r14 = ADD32(0, 0X8);
    skip_4:
    // 0x885067A4: slt         $at, $ra, $t1
    ctx->r1 = SIGNED(ctx->r31) < SIGNED(ctx->r9) ? 1 : 0;
    // 0x885067A8: beql        $at, $zero, L_885067C0
    if (ctx->r1 == 0) {
        // 0x885067AC: sw          $a3, 0x50($sp)
        MEM_W(0X50, ctx->r29) = ctx->r7;
            goto L_885067C0;
    }
    goto skip_5;
    // 0x885067AC: sw          $a3, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r7;
    skip_5:
    // 0x885067B0: addiu       $t6, $zero, 0x8
    ctx->r14 = ADD32(0, 0X8);
L_885067B4:
    // 0x885067B4: sw          $t6, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = ctx->r14;
    // 0x885067B8: or          $t4, $zero, $zero
    ctx->r12 = 0 | 0;
    // 0x885067BC: sw          $a3, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r7;
L_885067C0:
    // 0x885067C0: b           L_88506AFC
    // 0x885067C4: sw          $t1, 0x4C($sp)
        MEM_W(0X4C, ctx->r29) = ctx->r9;
            goto L_88506AFC;
    // 0x885067C4: sw          $t1, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->r9;
L_885067C8:
    // 0x885067C8: lw          $t7, 0x24($sp)
    ctx->r15 = MEM_W(ctx->r29, 0X24);
    // 0x885067CC: addiu       $at, $zero, 0x400
    ctx->r1 = ADD32(0, 0X400);
    // 0x885067D0: or          $t1, $ra, $zero
    ctx->r9 = ctx->r31 | 0;
    // 0x885067D4: bnel        $t7, $at, L_885068E0
    if (ctx->r15 != ctx->r1) {
        // 0x885067D8: lw          $t9, 0x24($sp)
        ctx->r25 = MEM_W(ctx->r29, 0X24);
            goto L_885068E0;
    }
    goto skip_6;
    // 0x885067D8: lw          $t9, 0x24($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X24);
    skip_6:
    // 0x885067DC: addiu       $t3, $t2, -0x1
    ctx->r11 = ADD32(ctx->r10, -0X1);
    // 0x885067E0: blez        $t3, L_8850689C
    if (SIGNED(ctx->r11) <= 0) {
        // 0x885067E4: or          $a0, $zero, $zero
        ctx->r4 = 0 | 0;
            goto L_8850689C;
    }
    // 0x885067E4: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    // 0x885067E8: lh          $t0, 0x48($s0)
    ctx->r8 = MEM_H(ctx->r16, 0X48);
    // 0x885067EC: lh          $t5, 0x4C($s0)
    ctx->r13 = MEM_H(ctx->r16, 0X4C);
    // 0x885067F0: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
L_885067F4:
    // 0x885067F4: bne         $t1, $t3, L_88506804
    if (ctx->r9 != ctx->r11) {
        // 0x885067F8: or          $a3, $t5, $zero
        ctx->r7 = ctx->r13 | 0;
            goto L_88506804;
    }
    // 0x885067F8: or          $a3, $t5, $zero
    ctx->r7 = ctx->r13 | 0;
    // 0x885067FC: b           L_88506808
    // 0x88506800: or          $t1, $zero, $zero
        ctx->r9 = 0 | 0;
            goto L_88506808;
    // 0x88506800: or          $t1, $zero, $zero
    ctx->r9 = 0 | 0;
L_88506804:
    // 0x88506804: addiu       $t1, $t1, 0x1
    ctx->r9 = ADD32(ctx->r9, 0X1);
L_88506808:
    // 0x88506808: blez        $t0, L_8850687C
    if (SIGNED(ctx->r8) <= 0) {
        // 0x8850680C: nop
    
            goto L_8850687C;
    }
    // 0x8850680C: nop

    // 0x88506810: multu       $t0, $t1
    result = U64(U32(ctx->r8)) * U64(U32(ctx->r9)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x88506814: lw          $t8, 0x2C($s0)
    ctx->r24 = MEM_W(ctx->r16, 0X2C);
    // 0x88506818: lw          $v1, 0x8($t8)
    ctx->r3 = MEM_W(ctx->r24, 0X8);
    // 0x8850681C: mflo        $a2
    ctx->r6 = lo;
    // 0x88506820: nop

    // 0x88506824: nop

L_88506828:
    // 0x88506828: addu        $v0, $a2, $a3
    ctx->r2 = ADD32(ctx->r6, ctx->r7);
    // 0x8850682C: slt         $at, $v0, $v1
    ctx->r1 = SIGNED(ctx->r2) < SIGNED(ctx->r3) ? 1 : 0;
    // 0x88506830: beq         $at, $zero, L_8850685C
    if (ctx->r1 == 0) {
        // 0x88506834: nop
    
            goto L_8850685C;
    }
    // 0x88506834: nop

    // 0x88506838: lw          $t9, 0x34($s0)
    ctx->r25 = MEM_W(ctx->r16, 0X34);
    // 0x8850683C: sll         $t6, $v0, 1
    ctx->r14 = S32(ctx->r2 << 1);
    // 0x88506840: addu        $t7, $t9, $t6
    ctx->r15 = ADD32(ctx->r25, ctx->r14);
    // 0x88506844: lhu         $t8, 0x0($t7)
    ctx->r24 = MEM_HU(ctx->r15, 0X0);
    // 0x88506848: andi        $t9, $t8, 0x4
    ctx->r25 = ctx->r24 & 0X4;
    // 0x8850684C: bne         $t9, $zero, L_8850685C
    if (ctx->r25 != 0) {
        // 0x88506850: nop
    
            goto L_8850685C;
    }
    // 0x88506850: nop

    // 0x88506854: b           L_8850687C
    // 0x88506858: addiu       $t4, $zero, 0x1
        ctx->r12 = ADD32(0, 0X1);
            goto L_8850687C;
    // 0x88506858: addiu       $t4, $zero, 0x1
    ctx->r12 = ADD32(0, 0X1);
L_8850685C:
    // 0x8850685C: bne         $a3, $zero, L_8850686C
    if (ctx->r7 != 0) {
        // 0x88506860: addiu       $a1, $a1, 0x1
        ctx->r5 = ADD32(ctx->r5, 0X1);
            goto L_8850686C;
    }
    // 0x88506860: addiu       $a1, $a1, 0x1
    ctx->r5 = ADD32(ctx->r5, 0X1);
    // 0x88506864: b           L_88506870
    // 0x88506868: or          $v0, $t0, $zero
        ctx->r2 = ctx->r8 | 0;
            goto L_88506870;
    // 0x88506868: or          $v0, $t0, $zero
    ctx->r2 = ctx->r8 | 0;
L_8850686C:
    // 0x8850686C: or          $v0, $a3, $zero
    ctx->r2 = ctx->r7 | 0;
L_88506870:
    // 0x88506870: slt         $at, $a1, $t0
    ctx->r1 = SIGNED(ctx->r5) < SIGNED(ctx->r8) ? 1 : 0;
    // 0x88506874: bne         $at, $zero, L_88506828
    if (ctx->r1 != 0) {
        // 0x88506878: addiu       $a3, $v0, -0x1
        ctx->r7 = ADD32(ctx->r2, -0X1);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x88506874u)
            goto L_88506828;
    }
    // 0x88506878: addiu       $a3, $v0, -0x1
    ctx->r7 = ADD32(ctx->r2, -0X1);
L_8850687C:
    // 0x8850687C: beql        $t4, $zero, L_88506890
    if (ctx->r12 == 0) {
        // 0x88506880: addiu       $a0, $a0, 0x1
        ctx->r4 = ADD32(ctx->r4, 0X1);
            goto L_88506890;
    }
    goto skip_7;
    // 0x88506880: addiu       $a0, $a0, 0x1
    ctx->r4 = ADD32(ctx->r4, 0X1);
    skip_7:
    // 0x88506884: b           L_8850689C
    // 0x88506888: sw          $a3, 0x50($sp)
        MEM_W(0X50, ctx->r29) = ctx->r7;
            goto L_8850689C;
    // 0x88506888: sw          $a3, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r7;
    // 0x8850688C: addiu       $a0, $a0, 0x1
    ctx->r4 = ADD32(ctx->r4, 0X1);
L_88506890:
    // 0x88506890: bnel        $a0, $t3, L_885067F4
    if (ctx->r4 != ctx->r11) {
        // 0x88506894: or          $a1, $zero, $zero
        ctx->r5 = 0 | 0;
        RECOMP_LOOP_CHECKPOINT_VRAM(0x88506890u)
            goto L_885067F4;
    }
    goto skip_8;
    // 0x88506894: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
    skip_8:
    // 0x88506898: sw          $a3, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r7;
L_8850689C:
    // 0x8850689C: lhu         $t6, 0x28($s0)
    ctx->r14 = MEM_HU(ctx->r16, 0X28);
    // 0x885068A0: lw          $a3, 0x50($sp)
    ctx->r7 = MEM_W(ctx->r29, 0X50);
    // 0x885068A4: andi        $t7, $t6, 0x200
    ctx->r15 = ctx->r14 & 0X200;
    // 0x885068A8: beql        $t7, $zero, L_885068D4
    if (ctx->r15 == 0) {
        // 0x885068AC: sw          $a3, 0x50($sp)
        MEM_W(0X50, ctx->r29) = ctx->r7;
            goto L_885068D4;
    }
    goto skip_9;
    // 0x885068AC: sw          $a3, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r7;
    skip_9:
    // 0x885068B0: beql        $t4, $zero, L_885068C8
    if (ctx->r12 == 0) {
        // 0x885068B4: addiu       $t8, $zero, 0x8
        ctx->r24 = ADD32(0, 0X8);
            goto L_885068C8;
    }
    goto skip_10;
    // 0x885068B4: addiu       $t8, $zero, 0x8
    ctx->r24 = ADD32(0, 0X8);
    skip_10:
    // 0x885068B8: slt         $at, $t1, $ra
    ctx->r1 = SIGNED(ctx->r9) < SIGNED(ctx->r31) ? 1 : 0;
    // 0x885068BC: beql        $at, $zero, L_885068D4
    if (ctx->r1 == 0) {
        // 0x885068C0: sw          $a3, 0x50($sp)
        MEM_W(0X50, ctx->r29) = ctx->r7;
            goto L_885068D4;
    }
    goto skip_11;
    // 0x885068C0: sw          $a3, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r7;
    skip_11:
    // 0x885068C4: addiu       $t8, $zero, 0x8
    ctx->r24 = ADD32(0, 0X8);
L_885068C8:
    // 0x885068C8: sw          $t8, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = ctx->r24;
    // 0x885068CC: or          $t4, $zero, $zero
    ctx->r12 = 0 | 0;
    // 0x885068D0: sw          $a3, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r7;
L_885068D4:
    // 0x885068D4: b           L_88506AFC
    // 0x885068D8: sw          $t1, 0x4C($sp)
        MEM_W(0X4C, ctx->r29) = ctx->r9;
            goto L_88506AFC;
    // 0x885068D8: sw          $t1, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->r9;
    // 0x885068DC: lw          $t9, 0x24($sp)
    ctx->r25 = MEM_W(ctx->r29, 0X24);
L_885068E0:
    // 0x885068E0: addiu       $at, $zero, 0x100
    ctx->r1 = ADD32(0, 0X100);
    // 0x885068E4: bnel        $t9, $at, L_885069EC
    if (ctx->r25 != ctx->r1) {
        // 0x885068E8: lw          $t8, 0x24($sp)
        ctx->r24 = MEM_W(ctx->r29, 0X24);
            goto L_885069EC;
    }
    goto skip_12;
    // 0x885068E8: lw          $t8, 0x24($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X24);
    skip_12:
    // 0x885068EC: lh          $t0, 0x48($s0)
    ctx->r8 = MEM_H(ctx->r16, 0X48);
    // 0x885068F0: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
    // 0x885068F4: or          $a3, $t5, $zero
    ctx->r7 = ctx->r13 | 0;
    // 0x885068F8: addiu       $a2, $t0, -0x1
    ctx->r6 = ADD32(ctx->r8, -0X1);
    // 0x885068FC: blezl       $a2, L_885069B0
    if (SIGNED(ctx->r6) <= 0) {
        // 0x88506900: lhu         $t9, 0x28($s0)
        ctx->r25 = MEM_HU(ctx->r16, 0X28);
            goto L_885069B0;
    }
    goto skip_13;
    // 0x88506900: lhu         $t9, 0x28($s0)
    ctx->r25 = MEM_HU(ctx->r16, 0X28);
    skip_13:
    // 0x88506904: lh          $t3, 0x4E($s0)
    ctx->r11 = MEM_H(ctx->r16, 0X4E);
    // 0x88506908: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
L_8850690C:
    // 0x8850690C: bne         $a3, $a2, L_8850691C
    if (ctx->r7 != ctx->r6) {
        // 0x88506910: or          $t1, $t3, $zero
        ctx->r9 = ctx->r11 | 0;
            goto L_8850691C;
    }
    // 0x88506910: or          $t1, $t3, $zero
    ctx->r9 = ctx->r11 | 0;
    // 0x88506914: b           L_88506920
    // 0x88506918: or          $a3, $zero, $zero
        ctx->r7 = 0 | 0;
            goto L_88506920;
    // 0x88506918: or          $a3, $zero, $zero
    ctx->r7 = 0 | 0;
L_8850691C:
    // 0x8850691C: addiu       $a3, $a3, 0x1
    ctx->r7 = ADD32(ctx->r7, 0X1);
L_88506920:
    // 0x88506920: blez        $t2, L_88506988
    if (SIGNED(ctx->r10) <= 0) {
        // 0x88506924: nop
    
            goto L_88506988;
    }
    // 0x88506924: nop

    // 0x88506928: lw          $t6, 0x2C($s0)
    ctx->r14 = MEM_W(ctx->r16, 0X2C);
    // 0x8850692C: lw          $v1, 0x8($t6)
    ctx->r3 = MEM_W(ctx->r14, 0X8);
L_88506930:
    // 0x88506930: multu       $t0, $t1
    result = U64(U32(ctx->r8)) * U64(U32(ctx->r9)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x88506934: mflo        $t7
    ctx->r15 = lo;
    // 0x88506938: addu        $v0, $t7, $a3
    ctx->r2 = ADD32(ctx->r15, ctx->r7);
    // 0x8850693C: slt         $at, $v0, $v1
    ctx->r1 = SIGNED(ctx->r2) < SIGNED(ctx->r3) ? 1 : 0;
    // 0x88506940: beq         $at, $zero, L_8850696C
    if (ctx->r1 == 0) {
        // 0x88506944: nop
    
            goto L_8850696C;
    }
    // 0x88506944: nop

    // 0x88506948: lw          $t8, 0x34($s0)
    ctx->r24 = MEM_W(ctx->r16, 0X34);
    // 0x8850694C: sll         $t9, $v0, 1
    ctx->r25 = S32(ctx->r2 << 1);
    // 0x88506950: addu        $t6, $t8, $t9
    ctx->r14 = ADD32(ctx->r24, ctx->r25);
    // 0x88506954: lhu         $t7, 0x0($t6)
    ctx->r15 = MEM_HU(ctx->r14, 0X0);
    // 0x88506958: andi        $t8, $t7, 0x4
    ctx->r24 = ctx->r15 & 0X4;
    // 0x8850695C: bne         $t8, $zero, L_8850696C
    if (ctx->r24 != 0) {
        // 0x88506960: nop
    
            goto L_8850696C;
    }
    // 0x88506960: nop

    // 0x88506964: b           L_88506988
    // 0x88506968: addiu       $t4, $zero, 0x1
        ctx->r12 = ADD32(0, 0X1);
            goto L_88506988;
    // 0x88506968: addiu       $t4, $zero, 0x1
    ctx->r12 = ADD32(0, 0X1);
L_8850696C:
    // 0x8850696C: bne         $t1, $zero, L_8850697C
    if (ctx->r9 != 0) {
        // 0x88506970: addiu       $a0, $a0, 0x1
        ctx->r4 = ADD32(ctx->r4, 0X1);
            goto L_8850697C;
    }
    // 0x88506970: addiu       $a0, $a0, 0x1
    ctx->r4 = ADD32(ctx->r4, 0X1);
    // 0x88506974: b           L_88506980
    // 0x88506978: or          $v0, $t2, $zero
        ctx->r2 = ctx->r10 | 0;
            goto L_88506980;
    // 0x88506978: or          $v0, $t2, $zero
    ctx->r2 = ctx->r10 | 0;
L_8850697C:
    // 0x8850697C: or          $v0, $t1, $zero
    ctx->r2 = ctx->r9 | 0;
L_88506980:
    // 0x88506980: bne         $a0, $t2, L_88506930
    if (ctx->r4 != ctx->r10) {
        // 0x88506984: addiu       $t1, $v0, -0x1
        ctx->r9 = ADD32(ctx->r2, -0X1);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x88506980u)
            goto L_88506930;
    }
    // 0x88506984: addiu       $t1, $v0, -0x1
    ctx->r9 = ADD32(ctx->r2, -0X1);
L_88506988:
    // 0x88506988: beql        $t4, $zero, L_8850699C
    if (ctx->r12 == 0) {
        // 0x8850698C: addiu       $a1, $a1, 0x1
        ctx->r5 = ADD32(ctx->r5, 0X1);
            goto L_8850699C;
    }
    goto skip_14;
    // 0x8850698C: addiu       $a1, $a1, 0x1
    ctx->r5 = ADD32(ctx->r5, 0X1);
    skip_14:
    // 0x88506990: b           L_885069AC
    // 0x88506994: sw          $t1, 0x4C($sp)
        MEM_W(0X4C, ctx->r29) = ctx->r9;
            goto L_885069AC;
    // 0x88506994: sw          $t1, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->r9;
    // 0x88506998: addiu       $a1, $a1, 0x1
    ctx->r5 = ADD32(ctx->r5, 0X1);
L_8850699C:
    // 0x8850699C: slt         $at, $a1, $a2
    ctx->r1 = SIGNED(ctx->r5) < SIGNED(ctx->r6) ? 1 : 0;
    // 0x885069A0: bnel        $at, $zero, L_8850690C
    if (ctx->r1 != 0) {
        // 0x885069A4: or          $a0, $zero, $zero
        ctx->r4 = 0 | 0;
        RECOMP_LOOP_CHECKPOINT_VRAM(0x885069A0u)
            goto L_8850690C;
    }
    goto skip_15;
    // 0x885069A4: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    skip_15:
    // 0x885069A8: sw          $t1, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->r9;
L_885069AC:
    // 0x885069AC: lhu         $t9, 0x28($s0)
    ctx->r25 = MEM_HU(ctx->r16, 0X28);
L_885069B0:
    // 0x885069B0: lw          $t1, 0x4C($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X4C);
    // 0x885069B4: andi        $t6, $t9, 0x100
    ctx->r14 = ctx->r25 & 0X100;
    // 0x885069B8: beql        $t6, $zero, L_885069E0
    if (ctx->r14 == 0) {
        // 0x885069BC: sw          $a3, 0x50($sp)
        MEM_W(0X50, ctx->r29) = ctx->r7;
            goto L_885069E0;
    }
    goto skip_16;
    // 0x885069BC: sw          $a3, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r7;
    skip_16:
    // 0x885069C0: beq         $t4, $zero, L_885069D4
    if (ctx->r12 == 0) {
        // 0x885069C4: addiu       $t7, $zero, 0x8
        ctx->r15 = ADD32(0, 0X8);
            goto L_885069D4;
    }
    // 0x885069C4: addiu       $t7, $zero, 0x8
    ctx->r15 = ADD32(0, 0X8);
    // 0x885069C8: slt         $at, $a3, $t5
    ctx->r1 = SIGNED(ctx->r7) < SIGNED(ctx->r13) ? 1 : 0;
    // 0x885069CC: beql        $at, $zero, L_885069E0
    if (ctx->r1 == 0) {
        // 0x885069D0: sw          $a3, 0x50($sp)
        MEM_W(0X50, ctx->r29) = ctx->r7;
            goto L_885069E0;
    }
    goto skip_17;
    // 0x885069D0: sw          $a3, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r7;
    skip_17:
L_885069D4:
    // 0x885069D4: sw          $t7, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = ctx->r15;
    // 0x885069D8: or          $t4, $zero, $zero
    ctx->r12 = 0 | 0;
    // 0x885069DC: sw          $a3, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r7;
L_885069E0:
    // 0x885069E0: b           L_88506AFC
    // 0x885069E4: sw          $t1, 0x4C($sp)
        MEM_W(0X4C, ctx->r29) = ctx->r9;
            goto L_88506AFC;
    // 0x885069E4: sw          $t1, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->r9;
    // 0x885069E8: lw          $t8, 0x24($sp)
    ctx->r24 = MEM_W(ctx->r29, 0X24);
L_885069EC:
    // 0x885069EC: addiu       $at, $zero, 0x200
    ctx->r1 = ADD32(0, 0X200);
    // 0x885069F0: bnel        $t8, $at, L_88506B00
    if (ctx->r24 != ctx->r1) {
        // 0x885069F4: lw          $a3, 0x50($sp)
        ctx->r7 = MEM_W(ctx->r29, 0X50);
            goto L_88506B00;
    }
    goto skip_18;
    // 0x885069F4: lw          $a3, 0x50($sp)
    ctx->r7 = MEM_W(ctx->r29, 0X50);
    skip_18:
    // 0x885069F8: lh          $t0, 0x48($s0)
    ctx->r8 = MEM_H(ctx->r16, 0X48);
    // 0x885069FC: or          $a1, $zero, $zero
    ctx->r5 = 0 | 0;
    // 0x88506A00: or          $a3, $t5, $zero
    ctx->r7 = ctx->r13 | 0;
    // 0x88506A04: addiu       $a2, $t0, -0x1
    ctx->r6 = ADD32(ctx->r8, -0X1);
    // 0x88506A08: blezl       $a2, L_88506ABC
    if (SIGNED(ctx->r6) <= 0) {
        // 0x88506A0C: sw          $a3, 0x50($sp)
        MEM_W(0X50, ctx->r29) = ctx->r7;
            goto L_88506ABC;
    }
    goto skip_19;
    // 0x88506A0C: sw          $a3, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r7;
    skip_19:
    // 0x88506A10: lh          $t3, 0x4E($s0)
    ctx->r11 = MEM_H(ctx->r16, 0X4E);
    // 0x88506A14: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
L_88506A18:
    // 0x88506A18: bne         $a3, $zero, L_88506A28
    if (ctx->r7 != 0) {
        // 0x88506A1C: or          $t1, $t3, $zero
        ctx->r9 = ctx->r11 | 0;
            goto L_88506A28;
    }
    // 0x88506A1C: or          $t1, $t3, $zero
    ctx->r9 = ctx->r11 | 0;
    // 0x88506A20: b           L_88506A2C
    // 0x88506A24: or          $v0, $t0, $zero
        ctx->r2 = ctx->r8 | 0;
            goto L_88506A2C;
    // 0x88506A24: or          $v0, $t0, $zero
    ctx->r2 = ctx->r8 | 0;
L_88506A28:
    // 0x88506A28: or          $v0, $a3, $zero
    ctx->r2 = ctx->r7 | 0;
L_88506A2C:
    // 0x88506A2C: blez        $t2, L_88506A94
    if (SIGNED(ctx->r10) <= 0) {
        // 0x88506A30: addiu       $a3, $v0, -0x1
        ctx->r7 = ADD32(ctx->r2, -0X1);
            goto L_88506A94;
    }
    // 0x88506A30: addiu       $a3, $v0, -0x1
    ctx->r7 = ADD32(ctx->r2, -0X1);
    // 0x88506A34: lw          $t9, 0x2C($s0)
    ctx->r25 = MEM_W(ctx->r16, 0X2C);
    // 0x88506A38: lw          $v1, 0x8($t9)
    ctx->r3 = MEM_W(ctx->r25, 0X8);
L_88506A3C:
    // 0x88506A3C: multu       $t0, $t1
    result = U64(U32(ctx->r8)) * U64(U32(ctx->r9)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x88506A40: mflo        $t6
    ctx->r14 = lo;
    // 0x88506A44: addu        $v0, $t6, $a3
    ctx->r2 = ADD32(ctx->r14, ctx->r7);
    // 0x88506A48: slt         $at, $v0, $v1
    ctx->r1 = SIGNED(ctx->r2) < SIGNED(ctx->r3) ? 1 : 0;
    // 0x88506A4C: beq         $at, $zero, L_88506A78
    if (ctx->r1 == 0) {
        // 0x88506A50: nop
    
            goto L_88506A78;
    }
    // 0x88506A50: nop

    // 0x88506A54: lw          $t7, 0x34($s0)
    ctx->r15 = MEM_W(ctx->r16, 0X34);
    // 0x88506A58: sll         $t8, $v0, 1
    ctx->r24 = S32(ctx->r2 << 1);
    // 0x88506A5C: addu        $t9, $t7, $t8
    ctx->r25 = ADD32(ctx->r15, ctx->r24);
    // 0x88506A60: lhu         $t6, 0x0($t9)
    ctx->r14 = MEM_HU(ctx->r25, 0X0);
    // 0x88506A64: andi        $t7, $t6, 0x4
    ctx->r15 = ctx->r14 & 0X4;
    // 0x88506A68: bne         $t7, $zero, L_88506A78
    if (ctx->r15 != 0) {
        // 0x88506A6C: nop
    
            goto L_88506A78;
    }
    // 0x88506A6C: nop

    // 0x88506A70: b           L_88506A94
    // 0x88506A74: addiu       $t4, $zero, 0x1
        ctx->r12 = ADD32(0, 0X1);
            goto L_88506A94;
    // 0x88506A74: addiu       $t4, $zero, 0x1
    ctx->r12 = ADD32(0, 0X1);
L_88506A78:
    // 0x88506A78: bne         $t1, $zero, L_88506A88
    if (ctx->r9 != 0) {
        // 0x88506A7C: addiu       $a0, $a0, 0x1
        ctx->r4 = ADD32(ctx->r4, 0X1);
            goto L_88506A88;
    }
    // 0x88506A7C: addiu       $a0, $a0, 0x1
    ctx->r4 = ADD32(ctx->r4, 0X1);
    // 0x88506A80: b           L_88506A8C
    // 0x88506A84: or          $v0, $t2, $zero
        ctx->r2 = ctx->r10 | 0;
            goto L_88506A8C;
    // 0x88506A84: or          $v0, $t2, $zero
    ctx->r2 = ctx->r10 | 0;
L_88506A88:
    // 0x88506A88: or          $v0, $t1, $zero
    ctx->r2 = ctx->r9 | 0;
L_88506A8C:
    // 0x88506A8C: bne         $a0, $t2, L_88506A3C
    if (ctx->r4 != ctx->r10) {
        // 0x88506A90: addiu       $t1, $v0, -0x1
        ctx->r9 = ADD32(ctx->r2, -0X1);
        RECOMP_LOOP_CHECKPOINT_VRAM(0x88506A8Cu)
            goto L_88506A3C;
    }
    // 0x88506A90: addiu       $t1, $v0, -0x1
    ctx->r9 = ADD32(ctx->r2, -0X1);
L_88506A94:
    // 0x88506A94: beql        $t4, $zero, L_88506AA8
    if (ctx->r12 == 0) {
        // 0x88506A98: addiu       $a1, $a1, 0x1
        ctx->r5 = ADD32(ctx->r5, 0X1);
            goto L_88506AA8;
    }
    goto skip_20;
    // 0x88506A98: addiu       $a1, $a1, 0x1
    ctx->r5 = ADD32(ctx->r5, 0X1);
    skip_20:
    // 0x88506A9C: b           L_88506AB8
    // 0x88506AA0: sw          $t1, 0x4C($sp)
        MEM_W(0X4C, ctx->r29) = ctx->r9;
            goto L_88506AB8;
    // 0x88506AA0: sw          $t1, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->r9;
    // 0x88506AA4: addiu       $a1, $a1, 0x1
    ctx->r5 = ADD32(ctx->r5, 0X1);
L_88506AA8:
    // 0x88506AA8: slt         $at, $a1, $a2
    ctx->r1 = SIGNED(ctx->r5) < SIGNED(ctx->r6) ? 1 : 0;
    // 0x88506AAC: bnel        $at, $zero, L_88506A18
    if (ctx->r1 != 0) {
        // 0x88506AB0: or          $a0, $zero, $zero
        ctx->r4 = 0 | 0;
        RECOMP_LOOP_CHECKPOINT_VRAM(0x88506AACu)
            goto L_88506A18;
    }
    goto skip_21;
    // 0x88506AB0: or          $a0, $zero, $zero
    ctx->r4 = 0 | 0;
    skip_21:
    // 0x88506AB4: sw          $t1, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->r9;
L_88506AB8:
    // 0x88506AB8: sw          $a3, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r7;
L_88506ABC:
    // 0x88506ABC: lhu         $t8, 0x28($s0)
    ctx->r24 = MEM_HU(ctx->r16, 0X28);
    // 0x88506AC0: lw          $t1, 0x4C($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X4C);
    // 0x88506AC4: andi        $t9, $t8, 0x100
    ctx->r25 = ctx->r24 & 0X100;
    // 0x88506AC8: beql        $t9, $zero, L_88506B00
    if (ctx->r25 == 0) {
        // 0x88506ACC: lw          $a3, 0x50($sp)
        ctx->r7 = MEM_W(ctx->r29, 0X50);
            goto L_88506B00;
    }
    goto skip_22;
    // 0x88506ACC: lw          $a3, 0x50($sp)
    ctx->r7 = MEM_W(ctx->r29, 0X50);
    skip_22:
    // 0x88506AD0: beql        $t4, $zero, L_88506AEC
    if (ctx->r12 == 0) {
        // 0x88506AD4: addiu       $t6, $zero, 0x8
        ctx->r14 = ADD32(0, 0X8);
            goto L_88506AEC;
    }
    goto skip_23;
    // 0x88506AD4: addiu       $t6, $zero, 0x8
    ctx->r14 = ADD32(0, 0X8);
    skip_23:
    // 0x88506AD8: slt         $at, $t5, $a3
    ctx->r1 = SIGNED(ctx->r13) < SIGNED(ctx->r7) ? 1 : 0;
    // 0x88506ADC: sw          $a3, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r7;
    // 0x88506AE0: beq         $at, $zero, L_88506AFC
    if (ctx->r1 == 0) {
        // 0x88506AE4: sw          $t1, 0x4C($sp)
        MEM_W(0X4C, ctx->r29) = ctx->r9;
            goto L_88506AFC;
    }
    // 0x88506AE4: sw          $t1, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->r9;
    // 0x88506AE8: addiu       $t6, $zero, 0x8
    ctx->r14 = ADD32(0, 0X8);
L_88506AEC:
    // 0x88506AEC: sw          $t6, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = ctx->r14;
    // 0x88506AF0: or          $t4, $zero, $zero
    ctx->r12 = 0 | 0;
    // 0x88506AF4: sw          $a3, 0x50($sp)
    MEM_W(0X50, ctx->r29) = ctx->r7;
    // 0x88506AF8: sw          $t1, 0x4C($sp)
    MEM_W(0X4C, ctx->r29) = ctx->r9;
L_88506AFC:
    // 0x88506AFC: lw          $a3, 0x50($sp)
    ctx->r7 = MEM_W(ctx->r29, 0X50);
L_88506B00:
    // 0x88506B00: beq         $t4, $zero, L_88506BE4
    if (ctx->r12 == 0) {
        // 0x88506B04: lw          $t1, 0x4C($sp)
        ctx->r9 = MEM_W(ctx->r29, 0X4C);
            goto L_88506BE4;
    }
    // 0x88506B04: lw          $t1, 0x4C($sp)
    ctx->r9 = MEM_W(ctx->r29, 0X4C);
    // 0x88506B08: lh          $t0, 0x48($s0)
    ctx->r8 = MEM_H(ctx->r16, 0X48);
    // 0x88506B0C: lh          $t9, 0x3C($s0)
    ctx->r25 = MEM_H(ctx->r16, 0X3C);
    // 0x88506B10: multu       $t0, $t1
    result = U64(U32(ctx->r8)) * U64(U32(ctx->r9)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x88506B14: mflo        $t7
    ctx->r15 = lo;
    // 0x88506B18: addu        $v0, $t7, $a3
    ctx->r2 = ADD32(ctx->r15, ctx->r7);
    // 0x88506B1C: lh          $t7, 0x50($s0)
    ctx->r15 = MEM_H(ctx->r16, 0X50);
    // 0x88506B20: div         $zero, $v0, $t0
    lo = S32(S64(S32(ctx->r2)) / S64(S32(ctx->r8))); hi = S32(S64(S32(ctx->r2)) % S64(S32(ctx->r8)));
    // 0x88506B24: mfhi        $t8
    ctx->r24 = hi;
    // 0x88506B28: sw          $v0, 0x38($s0)
    MEM_W(0X38, ctx->r16) = ctx->r2;
    // 0x88506B2C: bne         $t0, $zero, L_88506B38
    if (ctx->r8 != 0) {
        // 0x88506B30: nop
    
            goto L_88506B38;
    }
    // 0x88506B30: nop

    // 0x88506B34: break       7
    do_break(2286971700);
L_88506B38:
    // 0x88506B38: addiu       $at, $zero, -0x1
    ctx->r1 = ADD32(0, -0X1);
    // 0x88506B3C: bne         $t0, $at, L_88506B50
    if (ctx->r8 != ctx->r1) {
        // 0x88506B40: lui         $at, 0x8000
        ctx->r1 = S32(U32(0X8000) << 16);
            goto L_88506B50;
    }
    // 0x88506B40: lui         $at, 0x8000
    ctx->r1 = S32(U32(0X8000) << 16);
    // 0x88506B44: bne         $v0, $at, L_88506B50
    if (ctx->r2 != ctx->r1) {
        // 0x88506B48: nop
    
            goto L_88506B50;
    }
    // 0x88506B48: nop

    // 0x88506B4C: break       6
    do_break(2286971724);
L_88506B50:
    // 0x88506B50: multu       $t8, $t9
    result = U64(U32(ctx->r24)) * U64(U32(ctx->r25)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x88506B54: lw          $t9, 0x44($s0)
    ctx->r25 = MEM_W(ctx->r16, 0X44);
    // 0x88506B58: mflo        $t6
    ctx->r14 = lo;
    // 0x88506B5C: addu        $t8, $t6, $t7
    ctx->r24 = ADD32(ctx->r14, ctx->r15);
    // 0x88506B60: sh          $t8, 0x10($t9)
    MEM_H(0X10, ctx->r25) = ctx->r24;
    // 0x88506B64: lh          $t7, 0x48($s0)
    ctx->r15 = MEM_H(ctx->r16, 0X48);
    // 0x88506B68: lw          $t6, 0x38($s0)
    ctx->r14 = MEM_W(ctx->r16, 0X38);
    // 0x88506B6C: lh          $t9, 0x3E($s0)
    ctx->r25 = MEM_H(ctx->r16, 0X3E);
    // 0x88506B70: div         $zero, $t6, $t7
    lo = S32(S64(S32(ctx->r14)) / S64(S32(ctx->r15))); hi = S32(S64(S32(ctx->r14)) % S64(S32(ctx->r15)));
    // 0x88506B74: mflo        $t8
    ctx->r24 = lo;
    // 0x88506B78: bne         $t7, $zero, L_88506B84
    if (ctx->r15 != 0) {
        // 0x88506B7C: nop
    
            goto L_88506B84;
    }
    // 0x88506B7C: nop

    // 0x88506B80: break       7
    do_break(2286971776);
L_88506B84:
    // 0x88506B84: addiu       $at, $zero, -0x1
    ctx->r1 = ADD32(0, -0X1);
    // 0x88506B88: bne         $t7, $at, L_88506B9C
    if (ctx->r15 != ctx->r1) {
        // 0x88506B8C: lui         $at, 0x8000
        ctx->r1 = S32(U32(0X8000) << 16);
            goto L_88506B9C;
    }
    // 0x88506B8C: lui         $at, 0x8000
    ctx->r1 = S32(U32(0X8000) << 16);
    // 0x88506B90: bne         $t6, $at, L_88506B9C
    if (ctx->r14 != ctx->r1) {
        // 0x88506B94: nop
    
            goto L_88506B9C;
    }
    // 0x88506B94: nop

    // 0x88506B98: break       6
    do_break(2286971800);
L_88506B9C:
    // 0x88506B9C: multu       $t8, $t9
    result = U64(U32(ctx->r24)) * U64(U32(ctx->r25)); lo = S32(result >> 0); hi = S32(result >> 32);
    // 0x88506BA0: lh          $t7, 0x52($s0)
    ctx->r15 = MEM_H(ctx->r16, 0X52);
    // 0x88506BA4: lw          $t9, 0x44($s0)
    ctx->r25 = MEM_W(ctx->r16, 0X44);
    // 0x88506BA8: addiu       $at, $zero, 0x800
    ctx->r1 = ADD32(0, 0X800);
    // 0x88506BAC: mflo        $t6
    ctx->r14 = lo;
    // 0x88506BB0: addu        $t8, $t6, $t7
    ctx->r24 = ADD32(ctx->r14, ctx->r15);
    // 0x88506BB4: sh          $t8, 0x12($t9)
    MEM_H(0X12, ctx->r25) = ctx->r24;
    // 0x88506BB8: lw          $t6, 0x24($sp)
    ctx->r14 = MEM_W(ctx->r29, 0X24);
    // 0x88506BBC: lui         $t7, 0x8000
    ctx->r15 = S32(U32(0X8000) << 16);
    // 0x88506BC0: ori         $t7, $t7, 0x9
    ctx->r15 = ctx->r15 | 0X9;
    // 0x88506BC4: beq         $t6, $at, L_88506BD4
    if (ctx->r14 == ctx->r1) {
        // 0x88506BC8: addiu       $at, $zero, 0x400
        ctx->r1 = ADD32(0, 0X400);
            goto L_88506BD4;
    }
    // 0x88506BC8: addiu       $at, $zero, 0x400
    ctx->r1 = ADD32(0, 0X400);
    // 0x88506BCC: bnel        $t6, $at, L_88506BE0
    if (ctx->r14 != ctx->r1) {
        // 0x88506BD0: sh          $a3, 0x4C($s0)
        MEM_H(0X4C, ctx->r16) = ctx->r7;
            goto L_88506BE0;
    }
    goto skip_24;
    // 0x88506BD0: sh          $a3, 0x4C($s0)
    MEM_H(0X4C, ctx->r16) = ctx->r7;
    skip_24:
L_88506BD4:
    // 0x88506BD4: b           L_88506BE0
    // 0x88506BD8: sh          $t1, 0x4E($s0)
        MEM_H(0X4E, ctx->r16) = ctx->r9;
            goto L_88506BE0;
    // 0x88506BD8: sh          $t1, 0x4E($s0)
    MEM_H(0X4E, ctx->r16) = ctx->r9;
    // 0x88506BDC: sh          $a3, 0x4C($s0)
    MEM_H(0X4C, ctx->r16) = ctx->r7;
L_88506BE0:
    // 0x88506BE0: sw          $t7, 0x5C($sp)
    MEM_W(0X5C, ctx->r29) = ctx->r15;
L_88506BE4:
    // 0x88506BE4: lw          $v0, 0x5C($sp)
    ctx->r2 = MEM_W(ctx->r29, 0X5C);
L_88506BE8:
    // 0x88506BE8: lw          $ra, 0x1C($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X1C);
    // 0x88506BEC: lw          $s0, 0x18($sp)
    ctx->r16 = MEM_W(ctx->r29, 0X18);
    // 0x88506BF0: addiu       $sp, $sp, 0x60
    ctx->r29 = ADD32(ctx->r29, 0X60);
    // 0x88506BF4: jr          $ra
    {
    gpr jr_target_88506BF4 = ctx->r31;
    // 0x88506BF8: nop

    uint32_t jr_target_vram_88506BF4 = U32(jr_target_88506BF4);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[111];
    uint32_t jr_section_offset = jr_target_vram_88506BF4 - jr_section_base;
    if (jr_section_base != 0x88500000u && jr_section_offset < 0x0000CFE0u) {
    jr_target_vram_88506BF4 = 0x88500000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_88506BF4) {
    case 0x88506614u: goto L_88506614;
    case 0x88506620u: goto L_88506620;
    case 0x88506648u: goto L_88506648;
    case 0x88506660u: goto L_88506660;
    case 0x8850667Cu: goto L_8850667C;
    case 0x88506694u: goto L_88506694;
    case 0x885066A0u: goto L_885066A0;
    case 0x885066E0u: goto L_885066E0;
    case 0x885066F0u: goto L_885066F0;
    case 0x885066F4u: goto L_885066F4;
    case 0x88506714u: goto L_88506714;
    case 0x88506748u: goto L_88506748;
    case 0x88506758u: goto L_88506758;
    case 0x8850675Cu: goto L_8850675C;
    case 0x88506768u: goto L_88506768;
    case 0x8850677Cu: goto L_8850677C;
    case 0x88506788u: goto L_88506788;
    case 0x885067B4u: goto L_885067B4;
    case 0x885067C0u: goto L_885067C0;
    case 0x885067C8u: goto L_885067C8;
    case 0x885067F4u: goto L_885067F4;
    case 0x88506804u: goto L_88506804;
    case 0x88506808u: goto L_88506808;
    case 0x88506828u: goto L_88506828;
    case 0x8850685Cu: goto L_8850685C;
    case 0x8850686Cu: goto L_8850686C;
    case 0x88506870u: goto L_88506870;
    case 0x8850687Cu: goto L_8850687C;
    case 0x88506890u: goto L_88506890;
    case 0x8850689Cu: goto L_8850689C;
    case 0x885068C8u: goto L_885068C8;
    case 0x885068D4u: goto L_885068D4;
    case 0x885068E0u: goto L_885068E0;
    case 0x8850690Cu: goto L_8850690C;
    case 0x8850691Cu: goto L_8850691C;
    case 0x88506920u: goto L_88506920;
    case 0x88506930u: goto L_88506930;
    case 0x8850696Cu: goto L_8850696C;
    case 0x8850697Cu: goto L_8850697C;
    case 0x88506980u: goto L_88506980;
    case 0x88506988u: goto L_88506988;
    case 0x8850699Cu: goto L_8850699C;
    case 0x885069ACu: goto L_885069AC;
    case 0x885069B0u: goto L_885069B0;
    case 0x885069D4u: goto L_885069D4;
    case 0x885069E0u: goto L_885069E0;
    case 0x885069ECu: goto L_885069EC;
    case 0x88506A18u: goto L_88506A18;
    case 0x88506A28u: goto L_88506A28;
    case 0x88506A2Cu: goto L_88506A2C;
    case 0x88506A3Cu: goto L_88506A3C;
    case 0x88506A78u: goto L_88506A78;
    case 0x88506A88u: goto L_88506A88;
    case 0x88506A8Cu: goto L_88506A8C;
    case 0x88506A94u: goto L_88506A94;
    case 0x88506AA8u: goto L_88506AA8;
    case 0x88506AB8u: goto L_88506AB8;
    case 0x88506ABCu: goto L_88506ABC;
    case 0x88506AECu: goto L_88506AEC;
    case 0x88506AFCu: goto L_88506AFC;
    case 0x88506B00u: goto L_88506B00;
    case 0x88506B38u: goto L_88506B38;
    case 0x88506B50u: goto L_88506B50;
    case 0x88506B84u: goto L_88506B84;
    case 0x88506B9Cu: goto L_88506B9C;
    case 0x88506BD4u: goto L_88506BD4;
    case 0x88506BE0u: goto L_88506BE0;
    case 0x88506BE4u: goto L_88506BE4;
    case 0x88506BE8u: goto L_88506BE8;
    default: break;
    }
    if (jr_target_vram_88506BF4 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_88506BF4);
        return;
    }
    return;
    }
    // 0x88506BF8: nop

;}
RECOMP_FUNC void func_82D018AC(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    if (ctx->dispatch_entry_target != 0) {
        uint32_t recomp_dispatch_entry = ctx->dispatch_entry_target;
        ctx->dispatch_entry_target = 0;
        switch (recomp_dispatch_entry) {
        case 0x82D01938u: goto L_82D01938;
        default:
            ctx->dispatch_entry_rejected = 1;
            ctx->dispatch_entry_rejected_target = recomp_dispatch_entry;
            return;
        }
    }
L_82D018AC:
    // 0x82D018AC: addiu       $sp, $sp, -0x18
    ctx->r29 = ADD32(ctx->r29, -0X18);
    // 0x82D018B0: addiu       $at, $zero, 0x5
    ctx->r1 = ADD32(0, 0X5);
    // 0x82D018B4: sw          $ra, 0x14($sp)
    MEM_W(0X14, ctx->r29) = ctx->r31;
    // 0x82D018B8: bne         $a0, $at, L_82D01938
    if (ctx->r4 != ctx->r1) {
        // 0x82D018BC: sw          $a1, 0x1C($sp)
        MEM_W(0X1C, ctx->r29) = ctx->r5;
            goto L_82D01938;
    }
    // 0x82D018BC: sw          $a1, 0x1C($sp)
    MEM_W(0X1C, ctx->r29) = ctx->r5;
    // 0x82D018C0: lui         $v1, 0x800A
    ctx->r3 = S32(U32(0X800A) << 16);
    // 0x82D018C4: addiu       $v1, $v1, 0x7420
    ctx->r3 = ADD32(ctx->r3, 0X7420);
    // 0x82D018C8: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82D018CC: lui         $t7, 0xE700
    ctx->r15 = S32(U32(0XE700) << 16);
    // 0x82D018D0: lui         $t9, 0xDB06
    ctx->r25 = S32(U32(0XDB06) << 16);
    // 0x82D018D4: addiu       $t6, $v0, 0x8
    ctx->r14 = ADD32(ctx->r2, 0X8);
    // 0x82D018D8: sw          $t6, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r14;
    // 0x82D018DC: sw          $zero, 0x4($v0)
    MEM_W(0X4, ctx->r2) = 0;
    // 0x82D018E0: sw          $t7, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r15;
    // 0x82D018E4: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82D018E8: ori         $t9, $t9, 0x3C
    ctx->r25 = ctx->r25 | 0X3C;
    // 0x82D018EC: lui         $t0, 0x82D1
    ctx->r8 = S32(U32(RELOC_HI16(239, 0XABCC)) << 16);
    // 0x82D018F0: addiu       $t8, $v0, 0x8
    ctx->r24 = ADD32(ctx->r2, 0X8);
    // 0x82D018F4: sw          $t8, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r24;
    // 0x82D018F8: sw          $t9, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r25;
    // 0x82D018FC: lw          $t0, -0x5434($t0)
    ctx->r8 = MEM_W(ctx->r8, (int16_t)RELOC_LO16(239, 0XABCC));
    // 0x82D01900: lui         $at, 0x1FFF
    ctx->r1 = S32(U32(0X1FFF) << 16);
    // 0x82D01904: ori         $at, $at, 0xFFFF
    ctx->r1 = ctx->r1 | 0XFFFF;
    // 0x82D01908: lw          $t1, 0x8($t0)
    ctx->r9 = MEM_W(ctx->r8, 0X8);
    // 0x82D0190C: lui         $t5, 0x82D1
    ctx->r13 = S32(U32(RELOC_HI16(239, 0X8740)) << 16);
    // 0x82D01910: addiu       $t5, $t5, -0x78C0
    ctx->r13 = ADD32(ctx->r13, (int16_t)RELOC_LO16(239, 0X8740));
    // 0x82D01914: and         $t2, $t1, $at
    ctx->r10 = ctx->r9 & ctx->r1;
    // 0x82D01918: sw          $t2, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r10;
    // 0x82D0191C: lw          $v0, 0x0($v1)
    ctx->r2 = MEM_W(ctx->r3, 0X0);
    // 0x82D01920: lui         $t4, 0xDE00
    ctx->r12 = S32(U32(0XDE00) << 16);
    // 0x82D01924: addiu       $t3, $v0, 0x8
    ctx->r11 = ADD32(ctx->r2, 0X8);
    // 0x82D01928: sw          $t3, 0x0($v1)
    MEM_W(0X0, ctx->r3) = ctx->r11;
    // 0x82D0192C: sw          $t5, 0x4($v0)
    MEM_W(0X4, ctx->r2) = ctx->r13;
    // 0x82D01930: jal         0x80015684
    ctx->r31 = 0x82D01938u;
    // 0x82D01934: sw          $t4, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r12;
    {
    gpr recomp_call_sp = ctx->r29;
    uint32_t recomp_prev_host_return = ctx->host_return_target;
    uint32_t recomp_call_host_return = (uint32_t)ctx->r31;
    ctx->host_return_target = recomp_call_host_return;
    func_80015684(rdram, ctx);
    if (ctx->tailcall_pending) {
        if (ctx->tailcall_target == 0x82D01938u) {
            recomp_cf_note("call-return-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
            ctx->tailcall_pending = 0;
            ctx->tailcall_target = 0;
            ctx->tailcall_func = 0;
            ctx->host_return_target = recomp_prev_host_return;
            if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
            goto L_82D01938;
        }
        if (ctx->tailcall_target != 0) {
            switch ((uint32_t)ctx->tailcall_target) {
            case 0x82D01938u:
                recomp_cf_note("call-local-tailcall", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx);
                ctx->tailcall_pending = 0;
                ctx->tailcall_target = 0;
                ctx->tailcall_func = 0;
                ctx->host_return_target = recomp_prev_host_return;
                if (ctx->r29 != recomp_call_sp) { recomp_cf_note("call-sp-mismatch", (uint32_t)recomp_call_sp, recomp_prev_host_return, recomp_call_host_return, ctx); return; }
                goto L_82D01938;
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
    // 0x82D01934: sw          $t4, 0x0($v0)
    MEM_W(0X0, ctx->r2) = ctx->r12;
    after_0:
L_82D01938:
    // 0x82D01938: lw          $ra, 0x14($sp)
    ctx->r31 = MEM_W(ctx->r29, 0X14);
    // 0x82D0193C: addiu       $sp, $sp, 0x18
    ctx->r29 = ADD32(ctx->r29, 0X18);
    // 0x82D01940: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    // 0x82D01944: jr          $ra
    {
    gpr jr_target_82D01944 = ctx->r31;
    // 0x82D01948: nop

    uint32_t jr_target_vram_82D01944 = U32(jr_target_82D01944);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[239];
    uint32_t jr_section_offset = jr_target_vram_82D01944 - jr_section_base;
    if (jr_section_base != 0x82D00000u && jr_section_offset < 0x00009FF0u) {
    jr_target_vram_82D01944 = 0x82D00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_82D01944) {
    case 0x82D01938u: goto L_82D01938;
    default: break;
    }
    if (jr_target_vram_82D01944 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_82D01944);
        return;
    }
    return;
    }
    // 0x82D01948: nop

;}
RECOMP_FUNC void frag_8D000000_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8D000000:
    // 0x8D000000: j           L_8D000020
    // 0x8D000004: nop

    if (0x8D000020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, static_380_8D000020, 0x8D000020u);
    return;
    // 0x8D000004: nop

;}
RECOMP_FUNC void frag_8FF00000__rom_56E900_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE000020, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE000020(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: sltiu       $at, $a0, 0x5
    ctx->r1 = ctx->r4 < 0X5 ? 1 : 0;
    // 0x8FF00024: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00028: beq         $at, $zero, L_8FF0007C
    if (ctx->r1 == 0) {
        // 0x8FF0002C: or          $v1, $zero, $zero
        ctx->r3 = 0 | 0;
            goto L_8FF0007C;
    }
    // 0x8FF0002C: or          $v1, $zero, $zero
    ctx->r3 = 0 | 0;
    // 0x8FF00030: sll         $t6, $a0, 2
    ctx->r14 = S32(ctx->r4 << 2);
    // 0x8FF00034: lui         $at, 0x8FF1
    ctx->r1 = S32(U32(RELOC_HI16(381, 0XC300)) << 16);
    // 0x8FF00038: addu        $at, $at, $t6
    gpr jr_addend_8FF00040 = ctx->r14;
    ctx->r1 = ADD32(ctx->r1, ctx->r14);
    // 0x8FF0003C: lw          $t6, -0x3D00($at)
    ctx->r14 = ADD32(ctx->r1, (int16_t)RELOC_LO16(381, 0XC300));
    // 0x8FF00040: jr          $t6
    // 0x8FF00044: nop

    switch (jr_addend_8FF00040 >> 2) {
        case 0: goto L_8FF00048; break;
        case 1: goto L_8FF00054; break;
        case 2: goto L_8FF00060; break;
        case 3: goto L_8FF00068; break;
        case 4: goto L_8FF00074; break;
        default: switch_error(__func__, 0x8FF00040, 0x8FF0C300);
    }
    // 0x8FF00044: nop

L_8FF00048:
    // 0x8FF00048: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(381, 0XC234)) << 16);
    // 0x8FF0004C: jr          $ra
    {
    gpr jr_target_8FF0004C = ctx->r31;
    // 0x8FF00050: addiu       $v0, $v1, -0x3DCC
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(381, 0XC234));
    uint32_t jr_target_vram_8FF0004C = U32(jr_target_8FF0004C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[381];
    uint32_t jr_section_offset = jr_target_vram_8FF0004C - jr_section_base;
    if (jr_section_base != 0xC0000000u && jr_section_offset < 0x0000C320u) {
    jr_target_vram_8FF0004C = 0xC0000000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF0004C) {
    case 0x8FF00048u: goto L_8FF00048;
    case 0x8FF00054u: goto L_8FF00054;
    case 0x8FF00060u: goto L_8FF00060;
    case 0x8FF00068u: goto L_8FF00068;
    case 0x8FF00074u: goto L_8FF00074;
    case 0x8FF0007Cu: goto L_8FF0007C;
    default: break;
    }
    if (jr_target_vram_8FF0004C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF0004C);
        return;
    }
    return;
    }
    // 0x8FF00050: addiu       $v0, $v1, -0x3DCC
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(381, 0XC234));
L_8FF00054:
    // 0x8FF00054: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(381, 0XC274)) << 16);
    // 0x8FF00058: jr          $ra
    {
    gpr jr_target_8FF00058 = ctx->r31;
    // 0x8FF0005C: addiu       $v0, $v1, -0x3D8C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(381, 0XC274));
    uint32_t jr_target_vram_8FF00058 = U32(jr_target_8FF00058);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[381];
    uint32_t jr_section_offset = jr_target_vram_8FF00058 - jr_section_base;
    if (jr_section_base != 0xC0000000u && jr_section_offset < 0x0000C320u) {
    jr_target_vram_8FF00058 = 0xC0000000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00058) {
    case 0x8FF00048u: goto L_8FF00048;
    case 0x8FF00054u: goto L_8FF00054;
    case 0x8FF00060u: goto L_8FF00060;
    case 0x8FF00068u: goto L_8FF00068;
    case 0x8FF00074u: goto L_8FF00074;
    case 0x8FF0007Cu: goto L_8FF0007C;
    default: break;
    }
    if (jr_target_vram_8FF00058 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00058);
        return;
    }
    return;
    }
    // 0x8FF0005C: addiu       $v0, $v1, -0x3D8C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(381, 0XC274));
L_8FF00060:
    // 0x8FF00060: jr          $ra
    {
    gpr jr_target_8FF00060 = ctx->r31;
    // 0x8FF00064: addiu       $v0, $zero, 0x56BF
    ctx->r2 = ADD32(0, 0X56BF);
    uint32_t jr_target_vram_8FF00060 = U32(jr_target_8FF00060);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[381];
    uint32_t jr_section_offset = jr_target_vram_8FF00060 - jr_section_base;
    if (jr_section_base != 0xC0000000u && jr_section_offset < 0x0000C320u) {
    jr_target_vram_8FF00060 = 0xC0000000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00060) {
    case 0x8FF00048u: goto L_8FF00048;
    case 0x8FF00054u: goto L_8FF00054;
    case 0x8FF00060u: goto L_8FF00060;
    case 0x8FF00068u: goto L_8FF00068;
    case 0x8FF00074u: goto L_8FF00074;
    case 0x8FF0007Cu: goto L_8FF0007C;
    default: break;
    }
    if (jr_target_vram_8FF00060 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00060);
        return;
    }
    return;
    }
    // 0x8FF00064: addiu       $v0, $zero, 0x56BF
    ctx->r2 = ADD32(0, 0X56BF);
L_8FF00068:
    // 0x8FF00068: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(381, 0XC2B4)) << 16);
    // 0x8FF0006C: jr          $ra
    {
    gpr jr_target_8FF0006C = ctx->r31;
    // 0x8FF00070: addiu       $v0, $v1, -0x3D4C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(381, 0XC2B4));
    uint32_t jr_target_vram_8FF0006C = U32(jr_target_8FF0006C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[381];
    uint32_t jr_section_offset = jr_target_vram_8FF0006C - jr_section_base;
    if (jr_section_base != 0xC0000000u && jr_section_offset < 0x0000C320u) {
    jr_target_vram_8FF0006C = 0xC0000000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF0006C) {
    case 0x8FF00048u: goto L_8FF00048;
    case 0x8FF00054u: goto L_8FF00054;
    case 0x8FF00060u: goto L_8FF00060;
    case 0x8FF00068u: goto L_8FF00068;
    case 0x8FF00074u: goto L_8FF00074;
    case 0x8FF0007Cu: goto L_8FF0007C;
    default: break;
    }
    if (jr_target_vram_8FF0006C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF0006C);
        return;
    }
    return;
    }
    // 0x8FF00070: addiu       $v0, $v1, -0x3D4C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(381, 0XC2B4));
L_8FF00074:
    // 0x8FF00074: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(381, 0XC2F4)) << 16);
    // 0x8FF00078: addiu       $v1, $v1, -0x3D0C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(381, 0XC2F4));
L_8FF0007C:
    // 0x8FF0007C: jr          $ra
    {
    gpr jr_target_8FF0007C = ctx->r31;
    // 0x8FF00080: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF0007C = U32(jr_target_8FF0007C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[381];
    uint32_t jr_section_offset = jr_target_vram_8FF0007C - jr_section_base;
    if (jr_section_base != 0xC0000000u && jr_section_offset < 0x0000C320u) {
    jr_target_vram_8FF0007C = 0xC0000000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF0007C) {
    case 0x8FF00048u: goto L_8FF00048;
    case 0x8FF00054u: goto L_8FF00054;
    case 0x8FF00060u: goto L_8FF00060;
    case 0x8FF00068u: goto L_8FF00068;
    case 0x8FF00074u: goto L_8FF00074;
    case 0x8FF0007Cu: goto L_8FF0007C;
    default: break;
    }
    if (jr_target_vram_8FF0007C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF0007C);
        return;
    }
    return;
    }
    // 0x8FF00080: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void func_8FF00060(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00060:
    // 0x8FF00060: jr          $ra
    {
    gpr jr_target_8FF00060 = ctx->r31;
    // 0x8FF00064: addiu       $v0, $zero, 0x56BF
    ctx->r2 = ADD32(0, 0X56BF);
    uint32_t jr_target_vram_8FF00060 = U32(jr_target_8FF00060);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[381];
    uint32_t jr_section_offset = jr_target_vram_8FF00060 - jr_section_base;
    if (jr_section_base != 0xC0000000u && jr_section_offset < 0x0000C320u) {
    jr_target_vram_8FF00060 = 0xC0000000u + jr_section_offset;
    }
    }
    if (jr_target_vram_8FF00060 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00060);
        return;
    }
    return;
    }
    // 0x8FF00064: addiu       $v0, $zero, 0x56BF
    ctx->r2 = ADD32(0, 0X56BF);
;}
RECOMP_FUNC void frag_8FF00000__rom_574A50_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE00C340, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE00C340(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: beq         $a0, $zero, L_8FF00050
    if (ctx->r4 == 0) {
        // 0x8FF00024: sw          $a1, 0x4($sp)
        MEM_W(0X4, ctx->r29) = ctx->r5;
            goto L_8FF00050;
    }
    // 0x8FF00024: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00028: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8FF0002C: beq         $a0, $at, L_8FF0005C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00030: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(382, 0XA1B4)) << 16);
            goto L_8FF0005C;
    }
    // 0x8FF00030: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(382, 0XA1B4)) << 16);
    // 0x8FF00034: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8FF00038: beq         $a0, $at, L_8FF00064
    if (ctx->r4 == ctx->r1) {
        // 0x8FF0003C: addiu       $at, $zero, 0x3
        ctx->r1 = ADD32(0, 0X3);
            goto L_8FF00064;
    }
    // 0x8FF0003C: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x8FF00040: beq         $a0, $at, L_8FF0006C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00044: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(382, 0XA1F4)) << 16);
            goto L_8FF0006C;
    }
    // 0x8FF00044: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(382, 0XA1F4)) << 16);
    // 0x8FF00048: jr          $ra
    {
    gpr jr_target_8FF00048 = ctx->r31;
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    uint32_t jr_target_vram_8FF00048 = U32(jr_target_8FF00048);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[382];
    uint32_t jr_section_offset = jr_target_vram_8FF00048 - jr_section_base;
    if (jr_section_base != 0xC0100000u && jr_section_offset < 0x0000A240u) {
    jr_target_vram_8FF00048 = 0xC0100000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00048) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00048 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00048);
        return;
    }
    return;
    }
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8FF00050:
    // 0x8FF00050: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(382, 0XA174)) << 16);
    // 0x8FF00054: jr          $ra
    {
    gpr jr_target_8FF00054 = ctx->r31;
    // 0x8FF00058: addiu       $v0, $v1, -0x5E8C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(382, 0XA174));
    uint32_t jr_target_vram_8FF00054 = U32(jr_target_8FF00054);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[382];
    uint32_t jr_section_offset = jr_target_vram_8FF00054 - jr_section_base;
    if (jr_section_base != 0xC0100000u && jr_section_offset < 0x0000A240u) {
    jr_target_vram_8FF00054 = 0xC0100000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00054) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00054 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00054);
        return;
    }
    return;
    }
    // 0x8FF00058: addiu       $v0, $v1, -0x5E8C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(382, 0XA174));
L_8FF0005C:
    // 0x8FF0005C: jr          $ra
    {
    gpr jr_target_8FF0005C = ctx->r31;
    // 0x8FF00060: addiu       $v0, $v1, -0x5E4C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(382, 0XA1B4));
    uint32_t jr_target_vram_8FF0005C = U32(jr_target_8FF0005C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[382];
    uint32_t jr_section_offset = jr_target_vram_8FF0005C - jr_section_base;
    if (jr_section_base != 0xC0100000u && jr_section_offset < 0x0000A240u) {
    jr_target_vram_8FF0005C = 0xC0100000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF0005C) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF0005C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF0005C);
        return;
    }
    return;
    }
    // 0x8FF00060: addiu       $v0, $v1, -0x5E4C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(382, 0XA1B4));
L_8FF00064:
    // 0x8FF00064: jr          $ra
    {
    gpr jr_target_8FF00064 = ctx->r31;
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    uint32_t jr_target_vram_8FF00064 = U32(jr_target_8FF00064);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[382];
    uint32_t jr_section_offset = jr_target_vram_8FF00064 - jr_section_base;
    if (jr_section_base != 0xC0100000u && jr_section_offset < 0x0000A240u) {
    jr_target_vram_8FF00064 = 0xC0100000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00064) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00064 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00064);
        return;
    }
    return;
    }
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_8FF0006C:
    // 0x8FF0006C: addiu       $v1, $v1, -0x5E0C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(382, 0XA1F4));
    // 0x8FF00070: jr          $ra
    {
    gpr jr_target_8FF00070 = ctx->r31;
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00070 = U32(jr_target_8FF00070);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[382];
    uint32_t jr_section_offset = jr_target_vram_8FF00070 - jr_section_base;
    if (jr_section_base != 0xC0100000u && jr_section_offset < 0x0000A240u) {
    jr_target_vram_8FF00070 = 0xC0100000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00070) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00070 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00070);
        return;
    }
    return;
    }
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_579610_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE016580, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE016580(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: beq         $a0, $zero, L_8FF00050
    if (ctx->r4 == 0) {
        // 0x8FF00024: sw          $a1, 0x4($sp)
        MEM_W(0X4, ctx->r29) = ctx->r5;
            goto L_8FF00050;
    }
    // 0x8FF00024: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00028: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8FF0002C: beq         $a0, $at, L_8FF0005C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00030: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(383, 0X98C0)) << 16);
            goto L_8FF0005C;
    }
    // 0x8FF00030: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(383, 0X98C0)) << 16);
    // 0x8FF00034: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8FF00038: beq         $a0, $at, L_8FF00064
    if (ctx->r4 == ctx->r1) {
        // 0x8FF0003C: addiu       $at, $zero, 0x3
        ctx->r1 = ADD32(0, 0X3);
            goto L_8FF00064;
    }
    // 0x8FF0003C: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x8FF00040: beq         $a0, $at, L_8FF0006C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00044: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(383, 0X9900)) << 16);
            goto L_8FF0006C;
    }
    // 0x8FF00044: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(383, 0X9900)) << 16);
    // 0x8FF00048: jr          $ra
    {
    gpr jr_target_8FF00048 = ctx->r31;
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    uint32_t jr_target_vram_8FF00048 = U32(jr_target_8FF00048);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[383];
    uint32_t jr_section_offset = jr_target_vram_8FF00048 - jr_section_base;
    if (jr_section_base != 0xC0200000u && jr_section_offset < 0x00009940u) {
    jr_target_vram_8FF00048 = 0xC0200000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00048) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00048 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00048);
        return;
    }
    return;
    }
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8FF00050:
    // 0x8FF00050: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(383, 0X9880)) << 16);
    // 0x8FF00054: jr          $ra
    {
    gpr jr_target_8FF00054 = ctx->r31;
    // 0x8FF00058: addiu       $v0, $v1, -0x6780
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(383, 0X9880));
    uint32_t jr_target_vram_8FF00054 = U32(jr_target_8FF00054);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[383];
    uint32_t jr_section_offset = jr_target_vram_8FF00054 - jr_section_base;
    if (jr_section_base != 0xC0200000u && jr_section_offset < 0x00009940u) {
    jr_target_vram_8FF00054 = 0xC0200000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00054) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00054 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00054);
        return;
    }
    return;
    }
    // 0x8FF00058: addiu       $v0, $v1, -0x6780
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(383, 0X9880));
L_8FF0005C:
    // 0x8FF0005C: jr          $ra
    {
    gpr jr_target_8FF0005C = ctx->r31;
    // 0x8FF00060: addiu       $v0, $v1, -0x6740
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(383, 0X98C0));
    uint32_t jr_target_vram_8FF0005C = U32(jr_target_8FF0005C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[383];
    uint32_t jr_section_offset = jr_target_vram_8FF0005C - jr_section_base;
    if (jr_section_base != 0xC0200000u && jr_section_offset < 0x00009940u) {
    jr_target_vram_8FF0005C = 0xC0200000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF0005C) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF0005C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF0005C);
        return;
    }
    return;
    }
    // 0x8FF00060: addiu       $v0, $v1, -0x6740
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(383, 0X98C0));
L_8FF00064:
    // 0x8FF00064: jr          $ra
    {
    gpr jr_target_8FF00064 = ctx->r31;
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    uint32_t jr_target_vram_8FF00064 = U32(jr_target_8FF00064);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[383];
    uint32_t jr_section_offset = jr_target_vram_8FF00064 - jr_section_base;
    if (jr_section_base != 0xC0200000u && jr_section_offset < 0x00009940u) {
    jr_target_vram_8FF00064 = 0xC0200000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00064) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00064 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00064);
        return;
    }
    return;
    }
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_8FF0006C:
    // 0x8FF0006C: addiu       $v1, $v1, -0x6700
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(383, 0X9900));
    // 0x8FF00070: jr          $ra
    {
    gpr jr_target_8FF00070 = ctx->r31;
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00070 = U32(jr_target_8FF00070);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[383];
    uint32_t jr_section_offset = jr_target_vram_8FF00070 - jr_section_base;
    if (jr_section_base != 0xC0200000u && jr_section_offset < 0x00009940u) {
    jr_target_vram_8FF00070 = 0xC0200000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00070) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00070 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00070);
        return;
    }
    return;
    }
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_57DE90_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE01FEC0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE01FEC0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: beq         $a0, $zero, L_8FF00050
    if (ctx->r4 == 0) {
        // 0x8FF00024: sw          $a1, 0x4($sp)
        MEM_W(0X4, ctx->r29) = ctx->r5;
            goto L_8FF00050;
    }
    // 0x8FF00024: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00028: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8FF0002C: beq         $a0, $at, L_8FF0005C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00030: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(384, 0XB14C)) << 16);
            goto L_8FF0005C;
    }
    // 0x8FF00030: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(384, 0XB14C)) << 16);
    // 0x8FF00034: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8FF00038: beq         $a0, $at, L_8FF00064
    if (ctx->r4 == ctx->r1) {
        // 0x8FF0003C: addiu       $at, $zero, 0x3
        ctx->r1 = ADD32(0, 0X3);
            goto L_8FF00064;
    }
    // 0x8FF0003C: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x8FF00040: beq         $a0, $at, L_8FF0006C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00044: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(384, 0XB18C)) << 16);
            goto L_8FF0006C;
    }
    // 0x8FF00044: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(384, 0XB18C)) << 16);
    // 0x8FF00048: jr          $ra
    {
    gpr jr_target_8FF00048 = ctx->r31;
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    uint32_t jr_target_vram_8FF00048 = U32(jr_target_8FF00048);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[384];
    uint32_t jr_section_offset = jr_target_vram_8FF00048 - jr_section_base;
    if (jr_section_base != 0xC0300000u && jr_section_offset < 0x0000B1D0u) {
    jr_target_vram_8FF00048 = 0xC0300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00048) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00048 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00048);
        return;
    }
    return;
    }
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8FF00050:
    // 0x8FF00050: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(384, 0XB10C)) << 16);
    // 0x8FF00054: jr          $ra
    {
    gpr jr_target_8FF00054 = ctx->r31;
    // 0x8FF00058: addiu       $v0, $v1, -0x4EF4
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(384, 0XB10C));
    uint32_t jr_target_vram_8FF00054 = U32(jr_target_8FF00054);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[384];
    uint32_t jr_section_offset = jr_target_vram_8FF00054 - jr_section_base;
    if (jr_section_base != 0xC0300000u && jr_section_offset < 0x0000B1D0u) {
    jr_target_vram_8FF00054 = 0xC0300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00054) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00054 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00054);
        return;
    }
    return;
    }
    // 0x8FF00058: addiu       $v0, $v1, -0x4EF4
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(384, 0XB10C));
L_8FF0005C:
    // 0x8FF0005C: jr          $ra
    {
    gpr jr_target_8FF0005C = ctx->r31;
    // 0x8FF00060: addiu       $v0, $v1, -0x4EB4
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(384, 0XB14C));
    uint32_t jr_target_vram_8FF0005C = U32(jr_target_8FF0005C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[384];
    uint32_t jr_section_offset = jr_target_vram_8FF0005C - jr_section_base;
    if (jr_section_base != 0xC0300000u && jr_section_offset < 0x0000B1D0u) {
    jr_target_vram_8FF0005C = 0xC0300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF0005C) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF0005C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF0005C);
        return;
    }
    return;
    }
    // 0x8FF00060: addiu       $v0, $v1, -0x4EB4
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(384, 0XB14C));
L_8FF00064:
    // 0x8FF00064: jr          $ra
    {
    gpr jr_target_8FF00064 = ctx->r31;
    // 0x8FF00068: ori         $v0, $zero, 0xFFFF
    ctx->r2 = 0 | 0XFFFF;
    uint32_t jr_target_vram_8FF00064 = U32(jr_target_8FF00064);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[384];
    uint32_t jr_section_offset = jr_target_vram_8FF00064 - jr_section_base;
    if (jr_section_base != 0xC0300000u && jr_section_offset < 0x0000B1D0u) {
    jr_target_vram_8FF00064 = 0xC0300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00064) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00064 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00064);
        return;
    }
    return;
    }
    // 0x8FF00068: ori         $v0, $zero, 0xFFFF
    ctx->r2 = 0 | 0XFFFF;
L_8FF0006C:
    // 0x8FF0006C: addiu       $v1, $v1, -0x4E74
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(384, 0XB18C));
    // 0x8FF00070: jr          $ra
    {
    gpr jr_target_8FF00070 = ctx->r31;
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00070 = U32(jr_target_8FF00070);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[384];
    uint32_t jr_section_offset = jr_target_vram_8FF00070 - jr_section_base;
    if (jr_section_base != 0xC0300000u && jr_section_offset < 0x0000B1D0u) {
    jr_target_vram_8FF00070 = 0xC0300000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00070) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00070 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00070);
        return;
    }
    return;
    }
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_5822C0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE02B090, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE02B090(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: beq         $a0, $zero, L_8FF00050
    if (ctx->r4 == 0) {
        // 0x8FF00024: sw          $a1, 0x4($sp)
        MEM_W(0X4, ctx->r29) = ctx->r5;
            goto L_8FF00050;
    }
    // 0x8FF00024: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00028: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8FF0002C: beq         $a0, $at, L_8FF0005C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00030: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(385, 0X8B78)) << 16);
            goto L_8FF0005C;
    }
    // 0x8FF00030: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(385, 0X8B78)) << 16);
    // 0x8FF00034: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8FF00038: beq         $a0, $at, L_8FF00064
    if (ctx->r4 == ctx->r1) {
        // 0x8FF0003C: addiu       $at, $zero, 0x3
        ctx->r1 = ADD32(0, 0X3);
            goto L_8FF00064;
    }
    // 0x8FF0003C: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x8FF00040: beq         $a0, $at, L_8FF0006C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00044: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(385, 0X8BB8)) << 16);
            goto L_8FF0006C;
    }
    // 0x8FF00044: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(385, 0X8BB8)) << 16);
    // 0x8FF00048: jr          $ra
    {
    gpr jr_target_8FF00048 = ctx->r31;
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    uint32_t jr_target_vram_8FF00048 = U32(jr_target_8FF00048);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[385];
    uint32_t jr_section_offset = jr_target_vram_8FF00048 - jr_section_base;
    if (jr_section_base != 0xC0400000u && jr_section_offset < 0x00008C00u) {
    jr_target_vram_8FF00048 = 0xC0400000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00048) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00048 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00048);
        return;
    }
    return;
    }
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8FF00050:
    // 0x8FF00050: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(385, 0X8B38)) << 16);
    // 0x8FF00054: jr          $ra
    {
    gpr jr_target_8FF00054 = ctx->r31;
    // 0x8FF00058: addiu       $v0, $v1, -0x74C8
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(385, 0X8B38));
    uint32_t jr_target_vram_8FF00054 = U32(jr_target_8FF00054);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[385];
    uint32_t jr_section_offset = jr_target_vram_8FF00054 - jr_section_base;
    if (jr_section_base != 0xC0400000u && jr_section_offset < 0x00008C00u) {
    jr_target_vram_8FF00054 = 0xC0400000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00054) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00054 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00054);
        return;
    }
    return;
    }
    // 0x8FF00058: addiu       $v0, $v1, -0x74C8
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(385, 0X8B38));
L_8FF0005C:
    // 0x8FF0005C: jr          $ra
    {
    gpr jr_target_8FF0005C = ctx->r31;
    // 0x8FF00060: addiu       $v0, $v1, -0x7488
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(385, 0X8B78));
    uint32_t jr_target_vram_8FF0005C = U32(jr_target_8FF0005C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[385];
    uint32_t jr_section_offset = jr_target_vram_8FF0005C - jr_section_base;
    if (jr_section_base != 0xC0400000u && jr_section_offset < 0x00008C00u) {
    jr_target_vram_8FF0005C = 0xC0400000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF0005C) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF0005C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF0005C);
        return;
    }
    return;
    }
    // 0x8FF00060: addiu       $v0, $v1, -0x7488
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(385, 0X8B78));
L_8FF00064:
    // 0x8FF00064: jr          $ra
    {
    gpr jr_target_8FF00064 = ctx->r31;
    // 0x8FF00068: ori         $v0, $zero, 0xFFFF
    ctx->r2 = 0 | 0XFFFF;
    uint32_t jr_target_vram_8FF00064 = U32(jr_target_8FF00064);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[385];
    uint32_t jr_section_offset = jr_target_vram_8FF00064 - jr_section_base;
    if (jr_section_base != 0xC0400000u && jr_section_offset < 0x00008C00u) {
    jr_target_vram_8FF00064 = 0xC0400000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00064) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00064 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00064);
        return;
    }
    return;
    }
    // 0x8FF00068: ori         $v0, $zero, 0xFFFF
    ctx->r2 = 0 | 0XFFFF;
L_8FF0006C:
    // 0x8FF0006C: addiu       $v1, $v1, -0x7448
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(385, 0X8BB8));
    // 0x8FF00070: jr          $ra
    {
    gpr jr_target_8FF00070 = ctx->r31;
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00070 = U32(jr_target_8FF00070);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[385];
    uint32_t jr_section_offset = jr_target_vram_8FF00070 - jr_section_base;
    if (jr_section_base != 0xC0400000u && jr_section_offset < 0x00008C00u) {
    jr_target_vram_8FF00070 = 0xC0400000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00070) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00070 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00070);
        return;
    }
    return;
    }
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_584DD0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE033C90, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE033C90(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: beq         $a0, $zero, L_8FF00050
    if (ctx->r4 == 0) {
        // 0x8FF00024: sw          $a1, 0x4($sp)
        MEM_W(0X4, ctx->r29) = ctx->r5;
            goto L_8FF00050;
    }
    // 0x8FF00024: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00028: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8FF0002C: beq         $a0, $at, L_8FF0005C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00030: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(386, 0XA510)) << 16);
            goto L_8FF0005C;
    }
    // 0x8FF00030: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(386, 0XA510)) << 16);
    // 0x8FF00034: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8FF00038: beq         $a0, $at, L_8FF00064
    if (ctx->r4 == ctx->r1) {
        // 0x8FF0003C: addiu       $at, $zero, 0x3
        ctx->r1 = ADD32(0, 0X3);
            goto L_8FF00064;
    }
    // 0x8FF0003C: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x8FF00040: beq         $a0, $at, L_8FF0006C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00044: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(386, 0XA550)) << 16);
            goto L_8FF0006C;
    }
    // 0x8FF00044: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(386, 0XA550)) << 16);
    // 0x8FF00048: jr          $ra
    {
    gpr jr_target_8FF00048 = ctx->r31;
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    uint32_t jr_target_vram_8FF00048 = U32(jr_target_8FF00048);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[386];
    uint32_t jr_section_offset = jr_target_vram_8FF00048 - jr_section_base;
    if (jr_section_base != 0xC0500000u && jr_section_offset < 0x0000A590u) {
    jr_target_vram_8FF00048 = 0xC0500000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00048) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00048 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00048);
        return;
    }
    return;
    }
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8FF00050:
    // 0x8FF00050: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(386, 0XA4D0)) << 16);
    // 0x8FF00054: jr          $ra
    {
    gpr jr_target_8FF00054 = ctx->r31;
    // 0x8FF00058: addiu       $v0, $v1, -0x5B30
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(386, 0XA4D0));
    uint32_t jr_target_vram_8FF00054 = U32(jr_target_8FF00054);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[386];
    uint32_t jr_section_offset = jr_target_vram_8FF00054 - jr_section_base;
    if (jr_section_base != 0xC0500000u && jr_section_offset < 0x0000A590u) {
    jr_target_vram_8FF00054 = 0xC0500000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00054) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00054 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00054);
        return;
    }
    return;
    }
    // 0x8FF00058: addiu       $v0, $v1, -0x5B30
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(386, 0XA4D0));
L_8FF0005C:
    // 0x8FF0005C: jr          $ra
    {
    gpr jr_target_8FF0005C = ctx->r31;
    // 0x8FF00060: addiu       $v0, $v1, -0x5AF0
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(386, 0XA510));
    uint32_t jr_target_vram_8FF0005C = U32(jr_target_8FF0005C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[386];
    uint32_t jr_section_offset = jr_target_vram_8FF0005C - jr_section_base;
    if (jr_section_base != 0xC0500000u && jr_section_offset < 0x0000A590u) {
    jr_target_vram_8FF0005C = 0xC0500000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF0005C) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF0005C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF0005C);
        return;
    }
    return;
    }
    // 0x8FF00060: addiu       $v0, $v1, -0x5AF0
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(386, 0XA510));
L_8FF00064:
    // 0x8FF00064: jr          $ra
    {
    gpr jr_target_8FF00064 = ctx->r31;
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    uint32_t jr_target_vram_8FF00064 = U32(jr_target_8FF00064);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[386];
    uint32_t jr_section_offset = jr_target_vram_8FF00064 - jr_section_base;
    if (jr_section_base != 0xC0500000u && jr_section_offset < 0x0000A590u) {
    jr_target_vram_8FF00064 = 0xC0500000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00064) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00064 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00064);
        return;
    }
    return;
    }
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_8FF0006C:
    // 0x8FF0006C: addiu       $v1, $v1, -0x5AB0
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(386, 0XA550));
    // 0x8FF00070: jr          $ra
    {
    gpr jr_target_8FF00070 = ctx->r31;
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00070 = U32(jr_target_8FF00070);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[386];
    uint32_t jr_section_offset = jr_target_vram_8FF00070 - jr_section_base;
    if (jr_section_base != 0xC0500000u && jr_section_offset < 0x0000A590u) {
    jr_target_vram_8FF00070 = 0xC0500000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00070) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00070 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00070);
        return;
    }
    return;
    }
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_5886C0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE03E220, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE03E220(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: beq         $a0, $zero, L_8FF00050
    if (ctx->r4 == 0) {
        // 0x8FF00024: sw          $a1, 0x4($sp)
        MEM_W(0X4, ctx->r29) = ctx->r5;
            goto L_8FF00050;
    }
    // 0x8FF00024: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00028: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8FF0002C: beq         $a0, $at, L_8FF0005C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00030: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(387, 0XBA5C)) << 16);
            goto L_8FF0005C;
    }
    // 0x8FF00030: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(387, 0XBA5C)) << 16);
    // 0x8FF00034: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8FF00038: beq         $a0, $at, L_8FF00064
    if (ctx->r4 == ctx->r1) {
        // 0x8FF0003C: addiu       $at, $zero, 0x3
        ctx->r1 = ADD32(0, 0X3);
            goto L_8FF00064;
    }
    // 0x8FF0003C: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x8FF00040: beq         $a0, $at, L_8FF0006C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00044: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(387, 0XBA9C)) << 16);
            goto L_8FF0006C;
    }
    // 0x8FF00044: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(387, 0XBA9C)) << 16);
    // 0x8FF00048: jr          $ra
    {
    gpr jr_target_8FF00048 = ctx->r31;
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    uint32_t jr_target_vram_8FF00048 = U32(jr_target_8FF00048);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[387];
    uint32_t jr_section_offset = jr_target_vram_8FF00048 - jr_section_base;
    if (jr_section_base != 0xC0600000u && jr_section_offset < 0x0000BAE0u) {
    jr_target_vram_8FF00048 = 0xC0600000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00048) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00048 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00048);
        return;
    }
    return;
    }
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8FF00050:
    // 0x8FF00050: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(387, 0XBA1C)) << 16);
    // 0x8FF00054: jr          $ra
    {
    gpr jr_target_8FF00054 = ctx->r31;
    // 0x8FF00058: addiu       $v0, $v1, -0x45E4
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(387, 0XBA1C));
    uint32_t jr_target_vram_8FF00054 = U32(jr_target_8FF00054);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[387];
    uint32_t jr_section_offset = jr_target_vram_8FF00054 - jr_section_base;
    if (jr_section_base != 0xC0600000u && jr_section_offset < 0x0000BAE0u) {
    jr_target_vram_8FF00054 = 0xC0600000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00054) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00054 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00054);
        return;
    }
    return;
    }
    // 0x8FF00058: addiu       $v0, $v1, -0x45E4
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(387, 0XBA1C));
L_8FF0005C:
    // 0x8FF0005C: jr          $ra
    {
    gpr jr_target_8FF0005C = ctx->r31;
    // 0x8FF00060: addiu       $v0, $v1, -0x45A4
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(387, 0XBA5C));
    uint32_t jr_target_vram_8FF0005C = U32(jr_target_8FF0005C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[387];
    uint32_t jr_section_offset = jr_target_vram_8FF0005C - jr_section_base;
    if (jr_section_base != 0xC0600000u && jr_section_offset < 0x0000BAE0u) {
    jr_target_vram_8FF0005C = 0xC0600000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF0005C) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF0005C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF0005C);
        return;
    }
    return;
    }
    // 0x8FF00060: addiu       $v0, $v1, -0x45A4
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(387, 0XBA5C));
L_8FF00064:
    // 0x8FF00064: jr          $ra
    {
    gpr jr_target_8FF00064 = ctx->r31;
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    uint32_t jr_target_vram_8FF00064 = U32(jr_target_8FF00064);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[387];
    uint32_t jr_section_offset = jr_target_vram_8FF00064 - jr_section_base;
    if (jr_section_base != 0xC0600000u && jr_section_offset < 0x0000BAE0u) {
    jr_target_vram_8FF00064 = 0xC0600000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00064) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00064 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00064);
        return;
    }
    return;
    }
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_8FF0006C:
    // 0x8FF0006C: addiu       $v1, $v1, -0x4564
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(387, 0XBA9C));
    // 0x8FF00070: jr          $ra
    {
    gpr jr_target_8FF00070 = ctx->r31;
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00070 = U32(jr_target_8FF00070);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[387];
    uint32_t jr_section_offset = jr_target_vram_8FF00070 - jr_section_base;
    if (jr_section_base != 0xC0600000u && jr_section_offset < 0x0000BAE0u) {
    jr_target_vram_8FF00070 = 0xC0600000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00070) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00070 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00070);
        return;
    }
    return;
    }
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_58EF10_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE049D00, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE049D00(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: beq         $a0, $zero, L_8FF00050
    if (ctx->r4 == 0) {
        // 0x8FF00024: sw          $a1, 0x4($sp)
        MEM_W(0X4, ctx->r29) = ctx->r5;
            goto L_8FF00050;
    }
    // 0x8FF00024: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00028: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8FF0002C: beq         $a0, $at, L_8FF0005C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00030: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(388, 0XC394)) << 16);
            goto L_8FF0005C;
    }
    // 0x8FF00030: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(388, 0XC394)) << 16);
    // 0x8FF00034: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8FF00038: beq         $a0, $at, L_8FF00064
    if (ctx->r4 == ctx->r1) {
        // 0x8FF0003C: addiu       $at, $zero, 0x3
        ctx->r1 = ADD32(0, 0X3);
            goto L_8FF00064;
    }
    // 0x8FF0003C: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x8FF00040: beq         $a0, $at, L_8FF0006C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00044: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(388, 0XC3D4)) << 16);
            goto L_8FF0006C;
    }
    // 0x8FF00044: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(388, 0XC3D4)) << 16);
    // 0x8FF00048: jr          $ra
    {
    gpr jr_target_8FF00048 = ctx->r31;
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    uint32_t jr_target_vram_8FF00048 = U32(jr_target_8FF00048);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[388];
    uint32_t jr_section_offset = jr_target_vram_8FF00048 - jr_section_base;
    if (jr_section_base != 0xC0700000u && jr_section_offset < 0x0000C420u) {
    jr_target_vram_8FF00048 = 0xC0700000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00048) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00048 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00048);
        return;
    }
    return;
    }
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8FF00050:
    // 0x8FF00050: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(388, 0XC354)) << 16);
    // 0x8FF00054: jr          $ra
    {
    gpr jr_target_8FF00054 = ctx->r31;
    // 0x8FF00058: addiu       $v0, $v1, -0x3CAC
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(388, 0XC354));
    uint32_t jr_target_vram_8FF00054 = U32(jr_target_8FF00054);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[388];
    uint32_t jr_section_offset = jr_target_vram_8FF00054 - jr_section_base;
    if (jr_section_base != 0xC0700000u && jr_section_offset < 0x0000C420u) {
    jr_target_vram_8FF00054 = 0xC0700000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00054) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00054 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00054);
        return;
    }
    return;
    }
    // 0x8FF00058: addiu       $v0, $v1, -0x3CAC
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(388, 0XC354));
L_8FF0005C:
    // 0x8FF0005C: jr          $ra
    {
    gpr jr_target_8FF0005C = ctx->r31;
    // 0x8FF00060: addiu       $v0, $v1, -0x3C6C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(388, 0XC394));
    uint32_t jr_target_vram_8FF0005C = U32(jr_target_8FF0005C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[388];
    uint32_t jr_section_offset = jr_target_vram_8FF0005C - jr_section_base;
    if (jr_section_base != 0xC0700000u && jr_section_offset < 0x0000C420u) {
    jr_target_vram_8FF0005C = 0xC0700000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF0005C) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF0005C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF0005C);
        return;
    }
    return;
    }
    // 0x8FF00060: addiu       $v0, $v1, -0x3C6C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(388, 0XC394));
L_8FF00064:
    // 0x8FF00064: jr          $ra
    {
    gpr jr_target_8FF00064 = ctx->r31;
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    uint32_t jr_target_vram_8FF00064 = U32(jr_target_8FF00064);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[388];
    uint32_t jr_section_offset = jr_target_vram_8FF00064 - jr_section_base;
    if (jr_section_base != 0xC0700000u && jr_section_offset < 0x0000C420u) {
    jr_target_vram_8FF00064 = 0xC0700000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00064) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00064 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00064);
        return;
    }
    return;
    }
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_8FF0006C:
    // 0x8FF0006C: addiu       $v1, $v1, -0x3C2C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(388, 0XC3D4));
    // 0x8FF00070: jr          $ra
    {
    gpr jr_target_8FF00070 = ctx->r31;
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00070 = U32(jr_target_8FF00070);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[388];
    uint32_t jr_section_offset = jr_target_vram_8FF00070 - jr_section_base;
    if (jr_section_base != 0xC0700000u && jr_section_offset < 0x0000C420u) {
    jr_target_vram_8FF00070 = 0xC0700000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00070) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00070 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00070);
        return;
    }
    return;
    }
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_595C80_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE056120, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE056120(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: beq         $a0, $zero, L_8FF00050
    if (ctx->r4 == 0) {
        // 0x8FF00024: sw          $a1, 0x4($sp)
        MEM_W(0X4, ctx->r29) = ctx->r5;
            goto L_8FF00050;
    }
    // 0x8FF00024: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00028: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8FF0002C: beq         $a0, $at, L_8FF0005C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00030: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(389, 0XB0F4)) << 16);
            goto L_8FF0005C;
    }
    // 0x8FF00030: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(389, 0XB0F4)) << 16);
    // 0x8FF00034: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8FF00038: beq         $a0, $at, L_8FF00064
    if (ctx->r4 == ctx->r1) {
        // 0x8FF0003C: addiu       $at, $zero, 0x3
        ctx->r1 = ADD32(0, 0X3);
            goto L_8FF00064;
    }
    // 0x8FF0003C: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x8FF00040: beq         $a0, $at, L_8FF0006C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00044: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(389, 0XB134)) << 16);
            goto L_8FF0006C;
    }
    // 0x8FF00044: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(389, 0XB134)) << 16);
    // 0x8FF00048: jr          $ra
    {
    gpr jr_target_8FF00048 = ctx->r31;
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    uint32_t jr_target_vram_8FF00048 = U32(jr_target_8FF00048);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[389];
    uint32_t jr_section_offset = jr_target_vram_8FF00048 - jr_section_base;
    if (jr_section_base != 0xC0800000u && jr_section_offset < 0x0000B180u) {
    jr_target_vram_8FF00048 = 0xC0800000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00048) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00048 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00048);
        return;
    }
    return;
    }
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8FF00050:
    // 0x8FF00050: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(389, 0XB0B4)) << 16);
    // 0x8FF00054: jr          $ra
    {
    gpr jr_target_8FF00054 = ctx->r31;
    // 0x8FF00058: addiu       $v0, $v1, -0x4F4C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(389, 0XB0B4));
    uint32_t jr_target_vram_8FF00054 = U32(jr_target_8FF00054);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[389];
    uint32_t jr_section_offset = jr_target_vram_8FF00054 - jr_section_base;
    if (jr_section_base != 0xC0800000u && jr_section_offset < 0x0000B180u) {
    jr_target_vram_8FF00054 = 0xC0800000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00054) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00054 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00054);
        return;
    }
    return;
    }
    // 0x8FF00058: addiu       $v0, $v1, -0x4F4C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(389, 0XB0B4));
L_8FF0005C:
    // 0x8FF0005C: jr          $ra
    {
    gpr jr_target_8FF0005C = ctx->r31;
    // 0x8FF00060: addiu       $v0, $v1, -0x4F0C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(389, 0XB0F4));
    uint32_t jr_target_vram_8FF0005C = U32(jr_target_8FF0005C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[389];
    uint32_t jr_section_offset = jr_target_vram_8FF0005C - jr_section_base;
    if (jr_section_base != 0xC0800000u && jr_section_offset < 0x0000B180u) {
    jr_target_vram_8FF0005C = 0xC0800000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF0005C) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF0005C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF0005C);
        return;
    }
    return;
    }
    // 0x8FF00060: addiu       $v0, $v1, -0x4F0C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(389, 0XB0F4));
L_8FF00064:
    // 0x8FF00064: jr          $ra
    {
    gpr jr_target_8FF00064 = ctx->r31;
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    uint32_t jr_target_vram_8FF00064 = U32(jr_target_8FF00064);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[389];
    uint32_t jr_section_offset = jr_target_vram_8FF00064 - jr_section_base;
    if (jr_section_base != 0xC0800000u && jr_section_offset < 0x0000B180u) {
    jr_target_vram_8FF00064 = 0xC0800000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00064) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00064 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00064);
        return;
    }
    return;
    }
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_8FF0006C:
    // 0x8FF0006C: addiu       $v1, $v1, -0x4ECC
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(389, 0XB134));
    // 0x8FF00070: jr          $ra
    {
    gpr jr_target_8FF00070 = ctx->r31;
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00070 = U32(jr_target_8FF00070);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[389];
    uint32_t jr_section_offset = jr_target_vram_8FF00070 - jr_section_base;
    if (jr_section_base != 0xC0800000u && jr_section_offset < 0x0000B180u) {
    jr_target_vram_8FF00070 = 0xC0800000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00070) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00070 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00070);
        return;
    }
    return;
    }
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_59C420_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE0612A0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE0612A0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: beq         $a0, $zero, L_8FF00050
    if (ctx->r4 == 0) {
        // 0x8FF00024: sw          $a1, 0x4($sp)
        MEM_W(0X4, ctx->r29) = ctx->r5;
            goto L_8FF00050;
    }
    // 0x8FF00024: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00028: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8FF0002C: beq         $a0, $at, L_8FF0005C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00030: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(390, 0XB0CC)) << 16);
            goto L_8FF0005C;
    }
    // 0x8FF00030: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(390, 0XB0CC)) << 16);
    // 0x8FF00034: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8FF00038: beq         $a0, $at, L_8FF00064
    if (ctx->r4 == ctx->r1) {
        // 0x8FF0003C: addiu       $at, $zero, 0x3
        ctx->r1 = ADD32(0, 0X3);
            goto L_8FF00064;
    }
    // 0x8FF0003C: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x8FF00040: beq         $a0, $at, L_8FF0006C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00044: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(390, 0XB10C)) << 16);
            goto L_8FF0006C;
    }
    // 0x8FF00044: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(390, 0XB10C)) << 16);
    // 0x8FF00048: jr          $ra
    {
    gpr jr_target_8FF00048 = ctx->r31;
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    uint32_t jr_target_vram_8FF00048 = U32(jr_target_8FF00048);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[390];
    uint32_t jr_section_offset = jr_target_vram_8FF00048 - jr_section_base;
    if (jr_section_base != 0xC0900000u && jr_section_offset < 0x0000B150u) {
    jr_target_vram_8FF00048 = 0xC0900000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00048) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00048 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00048);
        return;
    }
    return;
    }
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8FF00050:
    // 0x8FF00050: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(390, 0XB08C)) << 16);
    // 0x8FF00054: jr          $ra
    {
    gpr jr_target_8FF00054 = ctx->r31;
    // 0x8FF00058: addiu       $v0, $v1, -0x4F74
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(390, 0XB08C));
    uint32_t jr_target_vram_8FF00054 = U32(jr_target_8FF00054);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[390];
    uint32_t jr_section_offset = jr_target_vram_8FF00054 - jr_section_base;
    if (jr_section_base != 0xC0900000u && jr_section_offset < 0x0000B150u) {
    jr_target_vram_8FF00054 = 0xC0900000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00054) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00054 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00054);
        return;
    }
    return;
    }
    // 0x8FF00058: addiu       $v0, $v1, -0x4F74
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(390, 0XB08C));
L_8FF0005C:
    // 0x8FF0005C: jr          $ra
    {
    gpr jr_target_8FF0005C = ctx->r31;
    // 0x8FF00060: addiu       $v0, $v1, -0x4F34
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(390, 0XB0CC));
    uint32_t jr_target_vram_8FF0005C = U32(jr_target_8FF0005C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[390];
    uint32_t jr_section_offset = jr_target_vram_8FF0005C - jr_section_base;
    if (jr_section_base != 0xC0900000u && jr_section_offset < 0x0000B150u) {
    jr_target_vram_8FF0005C = 0xC0900000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF0005C) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF0005C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF0005C);
        return;
    }
    return;
    }
    // 0x8FF00060: addiu       $v0, $v1, -0x4F34
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(390, 0XB0CC));
L_8FF00064:
    // 0x8FF00064: jr          $ra
    {
    gpr jr_target_8FF00064 = ctx->r31;
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    uint32_t jr_target_vram_8FF00064 = U32(jr_target_8FF00064);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[390];
    uint32_t jr_section_offset = jr_target_vram_8FF00064 - jr_section_base;
    if (jr_section_base != 0xC0900000u && jr_section_offset < 0x0000B150u) {
    jr_target_vram_8FF00064 = 0xC0900000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00064) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00064 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00064);
        return;
    }
    return;
    }
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_8FF0006C:
    // 0x8FF0006C: addiu       $v1, $v1, -0x4EF4
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(390, 0XB10C));
    // 0x8FF00070: jr          $ra
    {
    gpr jr_target_8FF00070 = ctx->r31;
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00070 = U32(jr_target_8FF00070);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[390];
    uint32_t jr_section_offset = jr_target_vram_8FF00070 - jr_section_base;
    if (jr_section_base != 0xC0900000u && jr_section_offset < 0x0000B150u) {
    jr_target_vram_8FF00070 = 0xC0900000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00070) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00070 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00070);
        return;
    }
    return;
    }
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_5A3240_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE06C3F0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE06C3F0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: beq         $a0, $zero, L_8FF00050
    if (ctx->r4 == 0) {
        // 0x8FF00024: sw          $a1, 0x4($sp)
        MEM_W(0X4, ctx->r29) = ctx->r5;
            goto L_8FF00050;
    }
    // 0x8FF00024: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00028: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8FF0002C: beq         $a0, $at, L_8FF0005C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00030: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(391, 0XBA34)) << 16);
            goto L_8FF0005C;
    }
    // 0x8FF00030: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(391, 0XBA34)) << 16);
    // 0x8FF00034: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8FF00038: beq         $a0, $at, L_8FF00064
    if (ctx->r4 == ctx->r1) {
        // 0x8FF0003C: addiu       $at, $zero, 0x3
        ctx->r1 = ADD32(0, 0X3);
            goto L_8FF00064;
    }
    // 0x8FF0003C: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x8FF00040: beq         $a0, $at, L_8FF0006C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00044: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(391, 0XBA74)) << 16);
            goto L_8FF0006C;
    }
    // 0x8FF00044: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(391, 0XBA74)) << 16);
    // 0x8FF00048: jr          $ra
    {
    gpr jr_target_8FF00048 = ctx->r31;
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    uint32_t jr_target_vram_8FF00048 = U32(jr_target_8FF00048);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[391];
    uint32_t jr_section_offset = jr_target_vram_8FF00048 - jr_section_base;
    if (jr_section_base != 0xC0A00000u && jr_section_offset < 0x0000BAC0u) {
    jr_target_vram_8FF00048 = 0xC0A00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00048) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00048 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00048);
        return;
    }
    return;
    }
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8FF00050:
    // 0x8FF00050: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(391, 0XB9F4)) << 16);
    // 0x8FF00054: jr          $ra
    {
    gpr jr_target_8FF00054 = ctx->r31;
    // 0x8FF00058: addiu       $v0, $v1, -0x460C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(391, 0XB9F4));
    uint32_t jr_target_vram_8FF00054 = U32(jr_target_8FF00054);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[391];
    uint32_t jr_section_offset = jr_target_vram_8FF00054 - jr_section_base;
    if (jr_section_base != 0xC0A00000u && jr_section_offset < 0x0000BAC0u) {
    jr_target_vram_8FF00054 = 0xC0A00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00054) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00054 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00054);
        return;
    }
    return;
    }
    // 0x8FF00058: addiu       $v0, $v1, -0x460C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(391, 0XB9F4));
L_8FF0005C:
    // 0x8FF0005C: jr          $ra
    {
    gpr jr_target_8FF0005C = ctx->r31;
    // 0x8FF00060: addiu       $v0, $v1, -0x45CC
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(391, 0XBA34));
    uint32_t jr_target_vram_8FF0005C = U32(jr_target_8FF0005C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[391];
    uint32_t jr_section_offset = jr_target_vram_8FF0005C - jr_section_base;
    if (jr_section_base != 0xC0A00000u && jr_section_offset < 0x0000BAC0u) {
    jr_target_vram_8FF0005C = 0xC0A00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF0005C) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF0005C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF0005C);
        return;
    }
    return;
    }
    // 0x8FF00060: addiu       $v0, $v1, -0x45CC
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(391, 0XBA34));
L_8FF00064:
    // 0x8FF00064: jr          $ra
    {
    gpr jr_target_8FF00064 = ctx->r31;
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    uint32_t jr_target_vram_8FF00064 = U32(jr_target_8FF00064);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[391];
    uint32_t jr_section_offset = jr_target_vram_8FF00064 - jr_section_base;
    if (jr_section_base != 0xC0A00000u && jr_section_offset < 0x0000BAC0u) {
    jr_target_vram_8FF00064 = 0xC0A00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00064) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00064 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00064);
        return;
    }
    return;
    }
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_8FF0006C:
    // 0x8FF0006C: addiu       $v1, $v1, -0x458C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(391, 0XBA74));
    // 0x8FF00070: jr          $ra
    {
    gpr jr_target_8FF00070 = ctx->r31;
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00070 = U32(jr_target_8FF00070);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[391];
    uint32_t jr_section_offset = jr_target_vram_8FF00070 - jr_section_base;
    if (jr_section_base != 0xC0A00000u && jr_section_offset < 0x0000BAC0u) {
    jr_target_vram_8FF00070 = 0xC0A00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00070) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00070 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00070);
        return;
    }
    return;
    }
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_5A9DF0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE077EB0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE077EB0(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: beq         $a0, $zero, L_8FF00050
    if (ctx->r4 == 0) {
        // 0x8FF00024: sw          $a1, 0x4($sp)
        MEM_W(0X4, ctx->r29) = ctx->r5;
            goto L_8FF00050;
    }
    // 0x8FF00024: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00028: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8FF0002C: beq         $a0, $at, L_8FF0005C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00030: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(392, 0XB5C4)) << 16);
            goto L_8FF0005C;
    }
    // 0x8FF00030: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(392, 0XB5C4)) << 16);
    // 0x8FF00034: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8FF00038: beq         $a0, $at, L_8FF00064
    if (ctx->r4 == ctx->r1) {
        // 0x8FF0003C: addiu       $at, $zero, 0x3
        ctx->r1 = ADD32(0, 0X3);
            goto L_8FF00064;
    }
    // 0x8FF0003C: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x8FF00040: beq         $a0, $at, L_8FF0006C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00044: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(392, 0XB604)) << 16);
            goto L_8FF0006C;
    }
    // 0x8FF00044: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(392, 0XB604)) << 16);
    // 0x8FF00048: jr          $ra
    {
    gpr jr_target_8FF00048 = ctx->r31;
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    uint32_t jr_target_vram_8FF00048 = U32(jr_target_8FF00048);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[392];
    uint32_t jr_section_offset = jr_target_vram_8FF00048 - jr_section_base;
    if (jr_section_base != 0xC0B00000u && jr_section_offset < 0x0000B650u) {
    jr_target_vram_8FF00048 = 0xC0B00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00048) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00048 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00048);
        return;
    }
    return;
    }
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8FF00050:
    // 0x8FF00050: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(392, 0XB584)) << 16);
    // 0x8FF00054: jr          $ra
    {
    gpr jr_target_8FF00054 = ctx->r31;
    // 0x8FF00058: addiu       $v0, $v1, -0x4A7C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(392, 0XB584));
    uint32_t jr_target_vram_8FF00054 = U32(jr_target_8FF00054);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[392];
    uint32_t jr_section_offset = jr_target_vram_8FF00054 - jr_section_base;
    if (jr_section_base != 0xC0B00000u && jr_section_offset < 0x0000B650u) {
    jr_target_vram_8FF00054 = 0xC0B00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00054) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00054 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00054);
        return;
    }
    return;
    }
    // 0x8FF00058: addiu       $v0, $v1, -0x4A7C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(392, 0XB584));
L_8FF0005C:
    // 0x8FF0005C: jr          $ra
    {
    gpr jr_target_8FF0005C = ctx->r31;
    // 0x8FF00060: addiu       $v0, $v1, -0x4A3C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(392, 0XB5C4));
    uint32_t jr_target_vram_8FF0005C = U32(jr_target_8FF0005C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[392];
    uint32_t jr_section_offset = jr_target_vram_8FF0005C - jr_section_base;
    if (jr_section_base != 0xC0B00000u && jr_section_offset < 0x0000B650u) {
    jr_target_vram_8FF0005C = 0xC0B00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF0005C) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF0005C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF0005C);
        return;
    }
    return;
    }
    // 0x8FF00060: addiu       $v0, $v1, -0x4A3C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(392, 0XB5C4));
L_8FF00064:
    // 0x8FF00064: jr          $ra
    {
    gpr jr_target_8FF00064 = ctx->r31;
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    uint32_t jr_target_vram_8FF00064 = U32(jr_target_8FF00064);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[392];
    uint32_t jr_section_offset = jr_target_vram_8FF00064 - jr_section_base;
    if (jr_section_base != 0xC0B00000u && jr_section_offset < 0x0000B650u) {
    jr_target_vram_8FF00064 = 0xC0B00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00064) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00064 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00064);
        return;
    }
    return;
    }
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_8FF0006C:
    // 0x8FF0006C: addiu       $v1, $v1, -0x49FC
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(392, 0XB604));
    // 0x8FF00070: jr          $ra
    {
    gpr jr_target_8FF00070 = ctx->r31;
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00070 = U32(jr_target_8FF00070);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[392];
    uint32_t jr_section_offset = jr_target_vram_8FF00070 - jr_section_base;
    if (jr_section_base != 0xC0B00000u && jr_section_offset < 0x0000B650u) {
    jr_target_vram_8FF00070 = 0xC0B00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00070) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00070 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00070);
        return;
    }
    return;
    }
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_5B0740_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE083500, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE083500(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: beq         $a0, $zero, L_8FF00050
    if (ctx->r4 == 0) {
        // 0x8FF00024: sw          $a1, 0x4($sp)
        MEM_W(0X4, ctx->r29) = ctx->r5;
            goto L_8FF00050;
    }
    // 0x8FF00024: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00028: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8FF0002C: beq         $a0, $at, L_8FF0005C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00030: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(393, 0XB088)) << 16);
            goto L_8FF0005C;
    }
    // 0x8FF00030: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(393, 0XB088)) << 16);
    // 0x8FF00034: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8FF00038: beq         $a0, $at, L_8FF00064
    if (ctx->r4 == ctx->r1) {
        // 0x8FF0003C: addiu       $at, $zero, 0x3
        ctx->r1 = ADD32(0, 0X3);
            goto L_8FF00064;
    }
    // 0x8FF0003C: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x8FF00040: beq         $a0, $at, L_8FF0006C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00044: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(393, 0XB0C8)) << 16);
            goto L_8FF0006C;
    }
    // 0x8FF00044: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(393, 0XB0C8)) << 16);
    // 0x8FF00048: jr          $ra
    {
    gpr jr_target_8FF00048 = ctx->r31;
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    uint32_t jr_target_vram_8FF00048 = U32(jr_target_8FF00048);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[393];
    uint32_t jr_section_offset = jr_target_vram_8FF00048 - jr_section_base;
    if (jr_section_base != 0xC0C00000u && jr_section_offset < 0x0000B110u) {
    jr_target_vram_8FF00048 = 0xC0C00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00048) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00048 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00048);
        return;
    }
    return;
    }
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8FF00050:
    // 0x8FF00050: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(393, 0XB048)) << 16);
    // 0x8FF00054: jr          $ra
    {
    gpr jr_target_8FF00054 = ctx->r31;
    // 0x8FF00058: addiu       $v0, $v1, -0x4FB8
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(393, 0XB048));
    uint32_t jr_target_vram_8FF00054 = U32(jr_target_8FF00054);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[393];
    uint32_t jr_section_offset = jr_target_vram_8FF00054 - jr_section_base;
    if (jr_section_base != 0xC0C00000u && jr_section_offset < 0x0000B110u) {
    jr_target_vram_8FF00054 = 0xC0C00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00054) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00054 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00054);
        return;
    }
    return;
    }
    // 0x8FF00058: addiu       $v0, $v1, -0x4FB8
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(393, 0XB048));
L_8FF0005C:
    // 0x8FF0005C: jr          $ra
    {
    gpr jr_target_8FF0005C = ctx->r31;
    // 0x8FF00060: addiu       $v0, $v1, -0x4F78
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(393, 0XB088));
    uint32_t jr_target_vram_8FF0005C = U32(jr_target_8FF0005C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[393];
    uint32_t jr_section_offset = jr_target_vram_8FF0005C - jr_section_base;
    if (jr_section_base != 0xC0C00000u && jr_section_offset < 0x0000B110u) {
    jr_target_vram_8FF0005C = 0xC0C00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF0005C) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF0005C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF0005C);
        return;
    }
    return;
    }
    // 0x8FF00060: addiu       $v0, $v1, -0x4F78
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(393, 0XB088));
L_8FF00064:
    // 0x8FF00064: jr          $ra
    {
    gpr jr_target_8FF00064 = ctx->r31;
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    uint32_t jr_target_vram_8FF00064 = U32(jr_target_8FF00064);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[393];
    uint32_t jr_section_offset = jr_target_vram_8FF00064 - jr_section_base;
    if (jr_section_base != 0xC0C00000u && jr_section_offset < 0x0000B110u) {
    jr_target_vram_8FF00064 = 0xC0C00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00064) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00064 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00064);
        return;
    }
    return;
    }
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_8FF0006C:
    // 0x8FF0006C: addiu       $v1, $v1, -0x4F38
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(393, 0XB0C8));
    // 0x8FF00070: jr          $ra
    {
    gpr jr_target_8FF00070 = ctx->r31;
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00070 = U32(jr_target_8FF00070);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[393];
    uint32_t jr_section_offset = jr_target_vram_8FF00070 - jr_section_base;
    if (jr_section_base != 0xC0C00000u && jr_section_offset < 0x0000B110u) {
    jr_target_vram_8FF00070 = 0xC0C00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00070) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00070 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00070);
        return;
    }
    return;
    }
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_5B7390_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE08E610, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE08E610(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: beq         $a0, $zero, L_8FF00050
    if (ctx->r4 == 0) {
        // 0x8FF00024: sw          $a1, 0x4($sp)
        MEM_W(0X4, ctx->r29) = ctx->r5;
            goto L_8FF00050;
    }
    // 0x8FF00024: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00028: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8FF0002C: beq         $a0, $at, L_8FF0005C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00030: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(394, 0XB684)) << 16);
            goto L_8FF0005C;
    }
    // 0x8FF00030: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(394, 0XB684)) << 16);
    // 0x8FF00034: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8FF00038: beq         $a0, $at, L_8FF00064
    if (ctx->r4 == ctx->r1) {
        // 0x8FF0003C: addiu       $at, $zero, 0x3
        ctx->r1 = ADD32(0, 0X3);
            goto L_8FF00064;
    }
    // 0x8FF0003C: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x8FF00040: beq         $a0, $at, L_8FF0006C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00044: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(394, 0XB6C4)) << 16);
            goto L_8FF0006C;
    }
    // 0x8FF00044: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(394, 0XB6C4)) << 16);
    // 0x8FF00048: jr          $ra
    {
    gpr jr_target_8FF00048 = ctx->r31;
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    uint32_t jr_target_vram_8FF00048 = U32(jr_target_8FF00048);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[394];
    uint32_t jr_section_offset = jr_target_vram_8FF00048 - jr_section_base;
    if (jr_section_base != 0xC0D00000u && jr_section_offset < 0x0000B710u) {
    jr_target_vram_8FF00048 = 0xC0D00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00048) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00048 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00048);
        return;
    }
    return;
    }
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8FF00050:
    // 0x8FF00050: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(394, 0XB644)) << 16);
    // 0x8FF00054: jr          $ra
    {
    gpr jr_target_8FF00054 = ctx->r31;
    // 0x8FF00058: addiu       $v0, $v1, -0x49BC
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(394, 0XB644));
    uint32_t jr_target_vram_8FF00054 = U32(jr_target_8FF00054);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[394];
    uint32_t jr_section_offset = jr_target_vram_8FF00054 - jr_section_base;
    if (jr_section_base != 0xC0D00000u && jr_section_offset < 0x0000B710u) {
    jr_target_vram_8FF00054 = 0xC0D00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00054) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00054 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00054);
        return;
    }
    return;
    }
    // 0x8FF00058: addiu       $v0, $v1, -0x49BC
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(394, 0XB644));
L_8FF0005C:
    // 0x8FF0005C: jr          $ra
    {
    gpr jr_target_8FF0005C = ctx->r31;
    // 0x8FF00060: addiu       $v0, $v1, -0x497C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(394, 0XB684));
    uint32_t jr_target_vram_8FF0005C = U32(jr_target_8FF0005C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[394];
    uint32_t jr_section_offset = jr_target_vram_8FF0005C - jr_section_base;
    if (jr_section_base != 0xC0D00000u && jr_section_offset < 0x0000B710u) {
    jr_target_vram_8FF0005C = 0xC0D00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF0005C) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF0005C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF0005C);
        return;
    }
    return;
    }
    // 0x8FF00060: addiu       $v0, $v1, -0x497C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(394, 0XB684));
L_8FF00064:
    // 0x8FF00064: jr          $ra
    {
    gpr jr_target_8FF00064 = ctx->r31;
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    uint32_t jr_target_vram_8FF00064 = U32(jr_target_8FF00064);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[394];
    uint32_t jr_section_offset = jr_target_vram_8FF00064 - jr_section_base;
    if (jr_section_base != 0xC0D00000u && jr_section_offset < 0x0000B710u) {
    jr_target_vram_8FF00064 = 0xC0D00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00064) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00064 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00064);
        return;
    }
    return;
    }
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_8FF0006C:
    // 0x8FF0006C: addiu       $v1, $v1, -0x493C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(394, 0XB6C4));
    // 0x8FF00070: jr          $ra
    {
    gpr jr_target_8FF00070 = ctx->r31;
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00070 = U32(jr_target_8FF00070);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[394];
    uint32_t jr_section_offset = jr_target_vram_8FF00070 - jr_section_base;
    if (jr_section_base != 0xC0D00000u && jr_section_offset < 0x0000B710u) {
    jr_target_vram_8FF00070 = 0xC0D00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00070) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00070 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00070);
        return;
    }
    return;
    }
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_5BE6F0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE099D20, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE099D20(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: beq         $a0, $zero, L_8FF00050
    if (ctx->r4 == 0) {
        // 0x8FF00024: sw          $a1, 0x4($sp)
        MEM_W(0X4, ctx->r29) = ctx->r5;
            goto L_8FF00050;
    }
    // 0x8FF00024: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00028: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8FF0002C: beq         $a0, $at, L_8FF0005C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00030: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(395, 0XAD74)) << 16);
            goto L_8FF0005C;
    }
    // 0x8FF00030: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(395, 0XAD74)) << 16);
    // 0x8FF00034: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8FF00038: beq         $a0, $at, L_8FF00064
    if (ctx->r4 == ctx->r1) {
        // 0x8FF0003C: addiu       $at, $zero, 0x3
        ctx->r1 = ADD32(0, 0X3);
            goto L_8FF00064;
    }
    // 0x8FF0003C: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x8FF00040: beq         $a0, $at, L_8FF0006C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00044: lui         $v1, 0x8FF1
        ctx->r3 = S32(U32(RELOC_HI16(395, 0XADB4)) << 16);
            goto L_8FF0006C;
    }
    // 0x8FF00044: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(395, 0XADB4)) << 16);
    // 0x8FF00048: jr          $ra
    {
    gpr jr_target_8FF00048 = ctx->r31;
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    uint32_t jr_target_vram_8FF00048 = U32(jr_target_8FF00048);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[395];
    uint32_t jr_section_offset = jr_target_vram_8FF00048 - jr_section_base;
    if (jr_section_base != 0xC0E00000u && jr_section_offset < 0x0000AE00u) {
    jr_target_vram_8FF00048 = 0xC0E00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00048) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00048 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00048);
        return;
    }
    return;
    }
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8FF00050:
    // 0x8FF00050: lui         $v1, 0x8FF1
    ctx->r3 = S32(U32(RELOC_HI16(395, 0XAD34)) << 16);
    // 0x8FF00054: jr          $ra
    {
    gpr jr_target_8FF00054 = ctx->r31;
    // 0x8FF00058: addiu       $v0, $v1, -0x52CC
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(395, 0XAD34));
    uint32_t jr_target_vram_8FF00054 = U32(jr_target_8FF00054);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[395];
    uint32_t jr_section_offset = jr_target_vram_8FF00054 - jr_section_base;
    if (jr_section_base != 0xC0E00000u && jr_section_offset < 0x0000AE00u) {
    jr_target_vram_8FF00054 = 0xC0E00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00054) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00054 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00054);
        return;
    }
    return;
    }
    // 0x8FF00058: addiu       $v0, $v1, -0x52CC
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(395, 0XAD34));
L_8FF0005C:
    // 0x8FF0005C: jr          $ra
    {
    gpr jr_target_8FF0005C = ctx->r31;
    // 0x8FF00060: addiu       $v0, $v1, -0x528C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(395, 0XAD74));
    uint32_t jr_target_vram_8FF0005C = U32(jr_target_8FF0005C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[395];
    uint32_t jr_section_offset = jr_target_vram_8FF0005C - jr_section_base;
    if (jr_section_base != 0xC0E00000u && jr_section_offset < 0x0000AE00u) {
    jr_target_vram_8FF0005C = 0xC0E00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF0005C) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF0005C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF0005C);
        return;
    }
    return;
    }
    // 0x8FF00060: addiu       $v0, $v1, -0x528C
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(395, 0XAD74));
L_8FF00064:
    // 0x8FF00064: jr          $ra
    {
    gpr jr_target_8FF00064 = ctx->r31;
    // 0x8FF00068: addiu       $v0, $zero, -0x1
    ctx->r2 = ADD32(0, -0X1);
    uint32_t jr_target_vram_8FF00064 = U32(jr_target_8FF00064);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[395];
    uint32_t jr_section_offset = jr_target_vram_8FF00064 - jr_section_base;
    if (jr_section_base != 0xC0E00000u && jr_section_offset < 0x0000AE00u) {
    jr_target_vram_8FF00064 = 0xC0E00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00064) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00064 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00064);
        return;
    }
    return;
    }
    // 0x8FF00068: addiu       $v0, $zero, -0x1
    ctx->r2 = ADD32(0, -0X1);
L_8FF0006C:
    // 0x8FF0006C: addiu       $v1, $v1, -0x524C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(395, 0XADB4));
    // 0x8FF00070: jr          $ra
    {
    gpr jr_target_8FF00070 = ctx->r31;
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00070 = U32(jr_target_8FF00070);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[395];
    uint32_t jr_section_offset = jr_target_vram_8FF00070 - jr_section_base;
    if (jr_section_base != 0xC0E00000u && jr_section_offset < 0x0000AE00u) {
    jr_target_vram_8FF00070 = 0xC0E00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00070) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00070 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00070);
        return;
    }
    return;
    }
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_5C50A0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE0A4B20, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE0A4B20(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00020:
    // 0x8FF00020: beq         $a0, $zero, L_8FF00050
    if (ctx->r4 == 0) {
        // 0x8FF00024: sw          $a1, 0x4($sp)
        MEM_W(0X4, ctx->r29) = ctx->r5;
            goto L_8FF00050;
    }
    // 0x8FF00024: sw          $a1, 0x4($sp)
    MEM_W(0X4, ctx->r29) = ctx->r5;
    // 0x8FF00028: addiu       $at, $zero, 0x1
    ctx->r1 = ADD32(0, 0X1);
    // 0x8FF0002C: beq         $a0, $at, L_8FF0005C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00030: lui         $v1, 0x8FF0
        ctx->r3 = S32(U32(RELOC_HI16(396, 0X6AD8)) << 16);
            goto L_8FF0005C;
    }
    // 0x8FF00030: lui         $v1, 0x8FF0
    ctx->r3 = S32(U32(RELOC_HI16(396, 0X6AD8)) << 16);
    // 0x8FF00034: addiu       $at, $zero, 0x2
    ctx->r1 = ADD32(0, 0X2);
    // 0x8FF00038: beq         $a0, $at, L_8FF00064
    if (ctx->r4 == ctx->r1) {
        // 0x8FF0003C: addiu       $at, $zero, 0x3
        ctx->r1 = ADD32(0, 0X3);
            goto L_8FF00064;
    }
    // 0x8FF0003C: addiu       $at, $zero, 0x3
    ctx->r1 = ADD32(0, 0X3);
    // 0x8FF00040: beq         $a0, $at, L_8FF0006C
    if (ctx->r4 == ctx->r1) {
        // 0x8FF00044: lui         $v1, 0x8FF0
        ctx->r3 = S32(U32(RELOC_HI16(396, 0X6B18)) << 16);
            goto L_8FF0006C;
    }
    // 0x8FF00044: lui         $v1, 0x8FF0
    ctx->r3 = S32(U32(RELOC_HI16(396, 0X6B18)) << 16);
    // 0x8FF00048: jr          $ra
    {
    gpr jr_target_8FF00048 = ctx->r31;
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
    uint32_t jr_target_vram_8FF00048 = U32(jr_target_8FF00048);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[396];
    uint32_t jr_section_offset = jr_target_vram_8FF00048 - jr_section_base;
    if (jr_section_base != 0xC0F00000u && jr_section_offset < 0x00006B60u) {
    jr_target_vram_8FF00048 = 0xC0F00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00048) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00048 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00048);
        return;
    }
    return;
    }
    // 0x8FF0004C: or          $v0, $zero, $zero
    ctx->r2 = 0 | 0;
L_8FF00050:
    // 0x8FF00050: lui         $v1, 0x8FF0
    ctx->r3 = S32(U32(RELOC_HI16(396, 0X6A98)) << 16);
    // 0x8FF00054: jr          $ra
    {
    gpr jr_target_8FF00054 = ctx->r31;
    // 0x8FF00058: addiu       $v0, $v1, 0x6A98
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(396, 0X6A98));
    uint32_t jr_target_vram_8FF00054 = U32(jr_target_8FF00054);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[396];
    uint32_t jr_section_offset = jr_target_vram_8FF00054 - jr_section_base;
    if (jr_section_base != 0xC0F00000u && jr_section_offset < 0x00006B60u) {
    jr_target_vram_8FF00054 = 0xC0F00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00054) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00054 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00054);
        return;
    }
    return;
    }
    // 0x8FF00058: addiu       $v0, $v1, 0x6A98
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(396, 0X6A98));
L_8FF0005C:
    // 0x8FF0005C: jr          $ra
    {
    gpr jr_target_8FF0005C = ctx->r31;
    // 0x8FF00060: addiu       $v0, $v1, 0x6AD8
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(396, 0X6AD8));
    uint32_t jr_target_vram_8FF0005C = U32(jr_target_8FF0005C);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[396];
    uint32_t jr_section_offset = jr_target_vram_8FF0005C - jr_section_base;
    if (jr_section_base != 0xC0F00000u && jr_section_offset < 0x00006B60u) {
    jr_target_vram_8FF0005C = 0xC0F00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF0005C) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF0005C != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF0005C);
        return;
    }
    return;
    }
    // 0x8FF00060: addiu       $v0, $v1, 0x6AD8
    ctx->r2 = ADD32(ctx->r3, (int16_t)RELOC_LO16(396, 0X6AD8));
L_8FF00064:
    // 0x8FF00064: jr          $ra
    {
    gpr jr_target_8FF00064 = ctx->r31;
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
    uint32_t jr_target_vram_8FF00064 = U32(jr_target_8FF00064);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[396];
    uint32_t jr_section_offset = jr_target_vram_8FF00064 - jr_section_base;
    if (jr_section_base != 0xC0F00000u && jr_section_offset < 0x00006B60u) {
    jr_target_vram_8FF00064 = 0xC0F00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00064) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00064 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00064);
        return;
    }
    return;
    }
    // 0x8FF00068: addiu       $v0, $zero, 0x1
    ctx->r2 = ADD32(0, 0X1);
L_8FF0006C:
    // 0x8FF0006C: addiu       $v1, $v1, 0x6B18
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(396, 0X6B18));
    // 0x8FF00070: jr          $ra
    {
    gpr jr_target_8FF00070 = ctx->r31;
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00070 = U32(jr_target_8FF00070);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[396];
    uint32_t jr_section_offset = jr_target_vram_8FF00070 - jr_section_base;
    if (jr_section_base != 0xC0F00000u && jr_section_offset < 0x00006B60u) {
    jr_target_vram_8FF00070 = 0xC0F00000u + jr_section_offset;
    }
    }
    switch (jr_target_vram_8FF00070) {
    case 0x8FF00050u: goto L_8FF00050;
    case 0x8FF0005Cu: goto L_8FF0005C;
    case 0x8FF00064u: goto L_8FF00064;
    case 0x8FF0006Cu: goto L_8FF0006C;
    default: break;
    }
    if (jr_target_vram_8FF00070 != ctx->host_return_target) {
        recomp_request_tailcall(ctx, (gpr)(int32_t)jr_target_vram_8FF00070);
        return;
    }
    return;
    }
    // 0x8FF00074: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
;}
RECOMP_FUNC void frag_8FF00000__rom_920D80_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE16D200, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE16D200(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(459, 0X18394)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x7C6C
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(459, 0X18394));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[459];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC4E00000u && jr_section_offset < 0x000183B0u) {
    jr_target_vram_8FF00034 = 0xC4E00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_92EC10_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE1855B0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE1855B0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(460, 0X33CE4)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x3CE4
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(460, 0X33CE4));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[460];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC4F00000u && jr_section_offset < 0x00033D00u) {
    jr_target_vram_8FF00034 = 0xC4F00000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_94FD50_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE1B92B0, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE1B92B0(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(461, 0X31EC4)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x1EC4
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(461, 0X31EC4));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[461];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC5000000u && jr_section_offset < 0x00031EE0u) {
    jr_target_vram_8FF00034 = 0xC5000000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_974DE0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE1EB190, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE1EB190(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(462, 0X25C28)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, 0x5C28
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(462, 0X25C28));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[462];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC5100000u && jr_section_offset < 0x00029CF0u) {
    jr_target_vram_8FF00034 = 0xC5100000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_98DB20_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE214E80, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE214E80(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(463, 0X1B92C)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x46D4
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(463, 0X1B92C));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[463];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC5200000u && jr_section_offset < 0x0001F9F0u) {
    jr_target_vram_8FF00034 = 0xC5200000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_9A1AC0_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE234870, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
RECOMP_FUNC void func_8FF00020__rom_FE234870(uint8_t* rdram, recomp_context* ctx) {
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
    ctx->r3 = S32(U32(RELOC_HI16(464, 0X2A8D0)) << 16);
    // 0x8FF00030: addiu       $v1, $v1, -0x5730
    ctx->r3 = ADD32(ctx->r3, (int16_t)RELOC_LO16(464, 0X2A8D0));
L_8FF00034:
    // 0x8FF00034: jr          $ra
    {
    gpr jr_target_8FF00034 = ctx->r31;
    // 0x8FF00038: or          $v0, $v1, $zero
    ctx->r2 = ctx->r3 | 0;
    uint32_t jr_target_vram_8FF00034 = U32(jr_target_8FF00034);
    {
    uint32_t jr_section_base = (uint32_t)section_addresses[464];
    uint32_t jr_section_offset = jr_target_vram_8FF00034 - jr_section_base;
    if (jr_section_base != 0xC5300000u && jr_section_offset < 0x0002E990u) {
    jr_target_vram_8FF00034 = 0xC5300000u + jr_section_offset;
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
RECOMP_FUNC void frag_8FF00000__rom_9BE820_entry(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
L_8FF00000:
    // 0x8FF00000: j           L_8FF00020
    // 0x8FF00004: nop

    if (0x8FF00020u == ctx->host_return_target) {
        return;
    }
    recomp_request_tailcall_func_target(ctx, func_8FF00020__rom_FE263200, 0x8FF00020u);
    return;
    // 0x8FF00004: nop

;}
