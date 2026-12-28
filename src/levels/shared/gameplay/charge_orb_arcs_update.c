#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

typedef void (*Fn_33CA98)(u8 *);

/* localdecomp:start func_L01_00340248 */
extern s16 charge_orb_arc_countdowns[];
extern s16 D_L01_001E18E0[];
extern s16 D_L01_001E18E8[];
extern f32 charge_orb_arcs_fade[];
extern s32 D_L01_001E18F0[];
extern s32 D_L01_001DD158;
extern s32 D_L01_001DD15C;
extern s32 D_L01_001E18F4;

/* Resets the state of the four lightning arcs: their rebuild countdowns, widths, overall opacity
   and two timers. */
void charge_orb_arcs_reset(void) {
    s32 i;
    s32 two = 2;
    s32 one = 1;
    s16 *r = D_L01_001E18E8;
    s16 *q = D_L01_001E18E0;
    s16 *p = charge_orb_arc_countdowns;

    for (i = 3; i >= 0; i--) {
        *p++ = two;
        *q++ = two;
        *r++ = one;
    }
    charge_orb_arcs_fade[0] = 1.0f;
    D_L01_001E18F0[0] = (D_L01_001DD158 * 5 + 2) / 6;
    D_L01_001E18F4 = (D_L01_001DD15C * 5 + 2) / 6;
}
/* localdecomp:end func_L01_00340248 */

/* localdecomp:start func_L01_003402E8 */

extern s16 charge_orb_arc_alphas[];
extern struct ChargeOrbArcs charge_orb_arcs[];
extern vu0_v4 camera_position;
extern f32 D_L01_001DD154;
__asm__(".extern D_L01_001DD154, 4");
__asm__(".extern D_L01_001DD154_003402E8, 4");

/* FAKEMATCH: asm body: whole function (coordinator-approved last resort, as `quick_select_panel_update_mp`). The C version
 * under #if 0 is at 34 diffs: the loop-top schedule (sll/lui, move s5/addu a1, lh/addiu fp), the build
 * branch's p[0] mult + mtlo/madd preheader and its s1/s2 swap, the else branch's preheader order, and the
 * outer latch's bnel (retail fills its delay slot with the loop top's sll). Retail's instructions, with symbol
 * names (config/levels/functions.tsv: 00443C30 = fe_func_00382580, 004439C0 = fe_func_003824E0,
 * 0040F1D0 = fe_func_0038D890, 00443A18 = `rand_range_signed`; D_00278E10 = `charge_orb_arcs`-16); the short-loop
 * branch stays a raw .word so ee-as can't pad it. */
#if 0 /* C version (34 diffs) */
/* Animates the four five-point lightning arcs around the moby. When an arc's countdown expires
   it is rebuilt as a new random zigzag starting at the moby; on other frames its segments are
   jittered and it is re-anchored there. */
void charge_orb_arcs_update(struct Moby *self) {
    extern f32 rand_range(f32, f32);
    extern void rand_direction(void *, f32, f32);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    vu0_v4 q;
    vu0_v4 dir;
    vu0_v4 t;
    vu0_v4 d[5];
    f32 sign;
    s32 i;
    vu0_v4 *dp = d;
    /* FAKEMATCH: the element size 80 as one register (retail s7) shared by every i*80, so it stays hoisted
     * once the build branch computes the loop product itself */
    s32 c80 = 80;

    q = self->position;
    /* FAKEMATCH: opaque c80 so cse cannot fold i * c80 back to a constant multiply */
    __asm__("" : "+r"(c80));
    for (i = 0; i < 4; i++) {
        if (charge_orb_arc_countdowns[i] != 0) {
            charge_orb_arc_countdowns[i] = charge_orb_arc_countdowns[i] - 1;
            if (charge_orb_arc_countdowns[i] < 0) {
                charge_orb_arc_countdowns[i] = 0;
            }
            if (charge_orb_arc_countdowns[i] == 0) {
                s32 j;
                s32 k;
                s32 g;
                f32 sv;

                /* FAKEMATCH: the 4 pinned to $3 (retail v1) and the 0x40 to $4 (retail a0), so these locals stop
                 * taking v0 here; that shifts reload's spill choices (else lw a3, lui v0/move a1,v0 at the end) */
                /* FAKEMATCH: volatile "+r" asm on the pinned 4 after the sv load: a sched barrier so lwc1 $f12
                 * issues first, as retail */
                {
                    register s32 h __asm__("$3") = 4;

                    sv = D_L01_001DD154;
                    __asm__ volatile("" : "+r"(h));
                    charge_orb_arc_countdowns[i] = h;
                }
                /* FAKEMATCH: `charge_orb_arc_alphas` tied into $2 through a matching "0" operand, so reload builds it with
                 * lui/addiu in v0, the addu output, as retail */
                ({ register s16 *h2 __asm__("$2"); __asm__("" : "=r"(h2) : "0"(charge_orb_arc_alphas)); h2; })[i] = ({ register s32 h4 __asm__("$4") = 0x40; __asm__("" : "+r"(h4)); h4; });
                /* FAKEMATCH: the do-while(0) loop notes end at the call; p[0] and the giv setup stay outside it so
                 * sched1 can interleave them with the inner loop preheader (29C0 high in s5) */
                do {
                /* FAKEMATCH: f13 tied by a matching "0" operand so the mov.s issues before the call and
                 * addiu a0 fills the delay slot, as retail */
                rand_direction(&dir, sv, ({ register f32 f13 __asm__("$f13"); __asm__("" : "=f"(f13) : "0"(sv)); f13; }));
                sign = 1.0f;
                } while (0);
                /* the build loop indexes from g = i*80 (retail mult a0 / addu a0 giv init) */
                g = i * c80;
                k = i;
                /* FAKEMATCH: k is an opaque copy of i (i dies here, so no move); p[0] uses k, so cse2 cannot share
                 * its k*80 with g and combine forms retail's mtlo/madd for p[0] */
                __asm__("" : "+r"(k));
                ((struct ChargeOrbArcs *)((u8 *)charge_orb_arcs + k * c80))->unk_00 = q;
                for (j = 1; j < 5; j++) {
                    vec_sub_ab(&t, &((vu0_v4 *)((u8 *)charge_orb_arcs + g))[j - 1], &camera_position);
                    vec_rotate_axis(&dir, &dir, &t, rand_range(DEG_TO_RAD(10.0f), DEG_TO_RAD(45.0f)) * sign);
                    sign = -sign;
                    vec_add_ab(&((vu0_v4 *)((u8 *)charge_orb_arcs + g))[j], &((vu0_v4 *)((u8 *)charge_orb_arcs + g))[j - 1], &dir);
                }
            } else {
                /* FAKEMATCH: alpha tied into $22 through a matching "0" operand: lui s6 / addiu s6,s6 as retail
                 * (it also replaces the earlier "+r" asm on alpha) */
                s16 *alpha = ({ register s16 *h6 __asm__("$22"); __asm__("" : "=r"(h6) : "0"(charge_orb_arc_alphas)); h6; });
                s32 j;


                for (j = 1; j < 5; j++) {
                    vec_sub_ab(&d[j], &((vu0_v4 *)&((struct ChargeOrbArcs *)((u8 *)charge_orb_arcs + i * c80))->unk_00)[j], &((vu0_v4 *)&((struct ChargeOrbArcs *)((u8 *)charge_orb_arcs + i * c80))->unk_00)[j - 1]);
                    dp[j].x += rand_range_signed(0.0f, 0.1f);
                    dp[j].y += rand_range_signed(0.0f, 0.1f);
                    dp[j].z += rand_range_signed(0.0f, 0.1f);
                }
                ((struct ChargeOrbArcs *)((u8 *)charge_orb_arcs + i * c80))->unk_00 = q;
                for (j = 1; j < 5; j++) {
                    vec_add_ab(&((vu0_v4 *)&((struct ChargeOrbArcs *)((u8 *)charge_orb_arcs + i * c80))->unk_00)[j], &((vu0_v4 *)&((struct ChargeOrbArcs *)((u8 *)charge_orb_arcs + i * c80))->unk_00)[j - 1], &d[j]);
                }
                if (charge_orb_arc_countdowns[i] > 0) {
                    alpha[i] = 0x20;
                } else {
                    alpha[i] = 0;
                }
            }
        }
    }
}
#endif
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_L01_003402E8\n"
    ".ent func_L01_003402E8\n"
    "func_L01_003402E8:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0xF0\n"
    "	sd $20, 0xB0($sp)\n"
    "	sd $23, 0xC8($sp)\n"
    "	daddu $20, $0, $0\n"
    "	sd $16, 0x90($sp)\n"
    "	addiu $23, $0, 0x50\n"
    "	sd $17, 0x98($sp)\n"
    "	sd $18, 0xA0($sp)\n"
    "	sd $19, 0xA8($sp)\n"
    "	sd $21, 0xB8($sp)\n"
    "	sd $22, 0xC0($sp)\n"
    "	sd $fp, 0xD0($sp)\n"
    "	sd $31, 0xD8($sp)\n"
    "	swc1 $f21, 0xE8($sp)\n"
    "	swc1 $f20, 0xE0($sp)\n"
    "	lq $2, 0x10($4)\n"
    "	sq $2, 0x0($sp)\n"
    "	addiu $2, $sp, 0x30\n"
    "	sw $2, 0x80($sp)\n"
    "	sll $2, $20, 1\n"
    ".L00340338:\n"
    "	lui $3, %hi(D_L01_001E18D0_003402E8)\n"
    "	addiu $3, $3, %lo(D_L01_001E18D0_003402E8)\n"
    "	addu $5, $2, $3\n"
    "	daddu $21, $2, $0\n"
    "	lh $2, 0x0($5)\n"
    "	addiu $fp, $20, 0x1\n"
    "	beqz $2, .L0034056C\n"
    "	lhu $3, 0x0($5)\n"
    "	addiu $2, $3, -0x1\n"
    "	sll $3, $2, 16\n"
    "	bgez $3, .L0034036C\n"
    "	sh $2, 0x0($5)\n"
    "	sh $0, 0x0($5)\n"
    ".L0034036C:\n"
    "	lh $2, 0x0($5)\n"
    "	bnez $2, .L00340450\n"
    "	mult $2, $20, $23\n"
    "	lwc1 $f12, D_L01_001DD154_003402E8\n"
    "	addiu $3, $0, 0x4\n"
    "	lui $2, %hi(D_L01_001E18D8_003402E8)\n"
    "	addiu $2, $2, %lo(D_L01_001E18D8_003402E8)\n"
    "	sh $3, 0x0($5)\n"
    "	addu $2, $21, $2\n"
    "	addiu $4, $0, 0x40\n"
    "	sh $4, 0x0($2)\n"
    "	mov.s $f13, $f12\n"
    "	lui $at, 0x3F80\n"
    "	mtc1 $at, $f20\n"
    "	jal fe_func_00382580\n"
    "	addiu $4, $sp, 0x10\n"
    "	lui $21, %hi(D_L01_001E29C0_003402E8)\n"
    "	lui $2, %hi(D_L01_00278E20_003402E8)\n"
    "	mult $4, $20, $23\n"
    "	addiu $2, $2, %lo(D_L01_00278E20_003402E8)\n"
    "	lq $3, 0x0($sp)\n"
    "	mtlo $2\n"
    "	addiu $19, $sp, 0x20\n"
    "	madd $5, $20, $23\n"
    "	lui $2, %hi(D_L01_00278E20_003402E8-16)\n"
    "	addiu $2, $2, %lo(D_L01_00278E20_003402E8-16)\n"
    "	addiu $18, $sp, 0x10\n"
    "	addu $4, $4, $2\n"
    "	addiu $17, $0, 0x3\n"
    "	addiu $16, $4, 0x10\n"
    "	sq $3, 0x0($5)\n"
    ".L003403E8:\n"
    "	lqc2 vf2, 0x0($16)\n"
    "	lqc2 vf1, %lo(D_L01_001E29C0_003402E8)($21)\n"
    "	vsub.xyz vf2, vf2, vf1\n"
    "	lui $at, 0x3E32\n"
#ifdef VERSION_KR
    "	ori $at, $at, 0xB8C4\n"
#else
    "	ori $at, $at, 0xB8C2\n"
#endif
    "	mtc1 $at, $f12\n"
    "	lui $at, 0x3F49\n"
#ifdef VERSION_KR
    "	ori $at, $at, 0x0FDC\n"
#else
    "	ori $at, $at, 0x0FDB\n"
#endif
    "	mtc1 $at, $f13\n"
    "	sqc2 vf2, 0x20($sp)\n"
    "	jal fe_func_003824E0\n"
    "	addiu $17, $17, -0x1\n"
    "	mul.s $f12, $f0, $f20\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $18, $0\n"
    "	daddu $6, $19, $0\n"
    "	jal fe_func_0038D890\n"
    "	neg.s $f20, $f20\n"
    "	lqc2 vf1, 0x0($16)\n"
    "	lqc2 vf2, 0x10($sp)\n"
    "	vadd.xyz vf1, vf1, vf2\n"
    "	sqc2 vf1, 0x10($16)\n"
    "	bgez $17, .L003403E8\n"
    "	addiu $16, $16, 0x10\n"
    "	b .L00340570\n"
    "	daddu $20, $fp, $0\n"
    ".L00340450:\n"
    "	lui $4, %hi(D_L01_00278E20_003402E8)\n"
    "	addiu $3, $4, %lo(D_L01_00278E20_003402E8)\n"
    "	lw $7, 0x80($sp)\n"
    "	mtc1 $0, $f21\n"
    "	lui $22, %hi(D_L01_001E18D8_003402E8)\n"
    "	addiu $22, $22, %lo(D_L01_001E18D8_003402E8)\n"
    "	lui $at, 0x3DCC\n"
    "	ori $at, $at, 0xCCCD\n"
    "	mtc1 $at, $f20\n"
    "	addiu $16, $7, 0x10\n"
    "	addu $2, $2, $3\n"
    "	addiu $18, $sp, 0x40\n"
    "	addiu $19, $0, 0x3\n"
    "	addiu $17, $2, 0x10\n"
    ".L00340488:\n"
    "	lqc2 vf1, -0x10($17)\n"
    "	lqc2 vf2, 0x0($17)\n"
    "	vsub.xyz vf2, vf2, vf1\n"
    "	mov.s $f12, $f21\n"
    "	sqc2 vf2, 0x0($18)\n"
    "	jal func_L01_00443A18\n"
    "	mov.s $f13, $f20\n"
    "	addiu $17, $17, 0x10\n"
    "	lwc1 $f1, 0x0($16)\n"
    "	mov.s $f12, $f21\n"
    "	mov.s $f13, $f20\n"
    "	addiu $18, $18, 0x10\n"
    "	add.s $f1, $f1, $f0\n"
    "	addiu $19, $19, -0x1\n"
    "	jal func_L01_00443A18\n"
    "	swc1 $f1, 0x0($16)\n"
    "	lwc1 $f1, 0x4($16)\n"
    "	mov.s $f12, $f21\n"
    "	mov.s $f13, $f20\n"
    "	add.s $f1, $f1, $f0\n"
    "	jal func_L01_00443A18\n"
    "	swc1 $f1, 0x4($16)\n"
    "	lwc1 $f1, 0x8($16)\n"
    "	add.s $f1, $f1, $f0\n"
    "	swc1 $f1, 0x8($16)\n"
    "	bgez $19, .L00340488\n"
    "	addiu $16, $16, 0x10\n"
    "	mult $3, $20, $23\n"
    "	lui $2, %hi(D_L01_00278E20_003402E8)\n"
    "	daddu $5, $2, $0\n"
    "	lq $4, 0x0($sp)\n"
    "	addiu $5, $5, %lo(D_L01_00278E20_003402E8)\n"
    "	addiu $6, $sp, 0x40\n"
    "	addiu $19, $0, 0x3\n"
    "	addu $2, $3, $5\n"
    "	daddu $3, $2, $0\n"
    "	sq $4, 0x0($2)\n"
    "	addiu $2, $3, 0x10\n"
    ".L00340520:\n"
    "	lqc2 vf2, -0x10($2)\n"
    "	lqc2 vf1, 0x0($6)\n"
    "	vadd.xyz vf2, vf2, vf1\n"
    "	addiu $6, $6, 0x10\n"
    "	sqc2 vf2, 0x0($2)\n"
    "	addiu $19, $19, -0x1\n"
    "	.word 0x0661FFF9\n"
    "	addiu $2, $2, 0x10\n"
    "	lui $3, %hi(D_L01_001E18D0_003402E8)\n"
    "	addiu $3, $3, %lo(D_L01_001E18D0_003402E8)\n"
    "	addu $2, $21, $3\n"
    "	lh $3, 0x0($2)\n"
    "	blez $3, .L00340564\n"
    "	addu $3, $21, $22\n"
    "	addiu $2, $0, 0x20\n"
    "	b .L0034056C\n"
    "	sh $2, 0x0($3)\n"
    ".L00340564:\n"
    "	addu $2, $21, $22\n"
    "	sh $0, 0x0($2)\n"
    ".L0034056C:\n"
    "	daddu $20, $fp, $0\n"
    ".L00340570:\n"
    "	slti $2, $20, 0x4\n"
    "	bnel $2, $0, .L00340338\n"
    "	sll $2, $20, 1\n"
    "	ld $16, 0x90($sp)\n"
    "	ld $17, 0x98($sp)\n"
    "	ld $18, 0xA0($sp)\n"
    "	ld $19, 0xA8($sp)\n"
    "	ld $20, 0xB0($sp)\n"
    "	ld $21, 0xB8($sp)\n"
    "	ld $22, 0xC0($sp)\n"
    "	ld $23, 0xC8($sp)\n"
    "	ld $fp, 0xD0($sp)\n"
    "	ld $31, 0xD8($sp)\n"
    "	lwc1 $f21, 0xE8($sp)\n"
    "	lwc1 $f20, 0xE0($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0xF0\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_L01_003402E8\n"
);
/* localdecomp:end func_L01_003402E8 */
