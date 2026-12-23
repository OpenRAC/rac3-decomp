#include "common.h"

/* localdecomp:start func_L24_0043C3B0 */
typedef int q_0043C3B0 __attribute__((mode(TI)));

typedef struct M_0043C3B0 {
    u8 pad0[0x10];
    q_0043C3B0 q10;
    u8 b20;
    u8 pad21[0x34 - 0x21];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    u8 *p68;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} M_0043C3B0;

typedef struct T_0043C3B0 {
    q_0043C3B0 point;
    M_0043C3B0 *target;
    s16 found;
    u8 pad16[0x1C - 0x16];
    s16 kind;
} T_0043C3B0;

typedef struct H_0043C3B0 {
    u8 pad0[0xD0];
    q_0043C3B0 qD0;
    u8 padE0[0x25C0 - 0xE0];
    M_0043C3B0 *x25C0;
    s32 x25C4;
} H_0043C3B0;

typedef struct D_0043C3B0 {
    u8 pad0[0x10];
    f32 f10;
} D_0043C3B0;

extern H_0043C3B0 D_001A4BE0;
extern s32 D_L24_001D6694;
extern s32 D_L24_001D673C;
extern s32 D_L24_001D6774;
extern u8 *D_L24_001DF51C;
extern s16 D_L24_001DF680[2];
extern s16 D_L24_001DF6C0[2];
extern M_0043C3B0 *D_L24_001EE528[];

extern M_0043C3B0 *func_L01_00456910(M_0043C3B0 *m, s32 a1, s32 *out, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 scale);
extern int func_L01_00456B40(u8 *p, u8 *q, f32 f12, f32 f13);
extern f32 func_L01_004566F8(M_0043C3B0 *a, M_0043C3B0 *b, s32 c, s32 d, s32 e, s32 g, f32 scale);
extern D_0043C3B0 *func_00382348(M_0043C3B0 *m);
extern void func_L01_00450E48(void *, void *, f32, f32, f32);

/* from rac2-decomp's func_002B3BA8 */
/* Chooses what a shooter aims at and records it in the target block its pvars point to. With
   mode -1 it takes the nearest of four kinds within range and height (the hero, class 0xCB
   mobys, listed mobys, class 0x1BC3 mobys); otherwise it asks for a target in its zone. Returns
   non-zero when there is one. */
s32 func_L24_0043C3B0(M_0043C3B0 *moby, f32 range, f32 height, s32 mode, q_0043C3B0 *pos, s32 force) {
    f32 at[4] __attribute__((aligned(16)));
    s32 kind;
    T_0043C3B0 *aim;
    M_0043C3B0 *candidate;
    M_0043C3B0 *best;
    s32 best_kind;
    f32 best_dist;
    f32 score;
    s32 i;
    D_0043C3B0 *dmg;

    if (!(moby->h34 & 0x20)) {
        return 0;
    }
    aim = *(T_0043C3B0 **)(moby->p68 + 0xC);
    if (pos != 0) {
        *(q_0043C3B0 *)at = *pos;
    } else {
        *(q_0043C3B0 *)at = moby->q10;
    }
    aim->target = D_001A4BE0.x25C0;
    aim->point = D_001A4BE0.qD0;
    aim->kind = 0;
    aim->found = 0;
    if (force == 0) {
        if (D_L24_001D6694 != 0) {
            return 0;
        }
        if (D_001A4BE0.x25C4 == 0x74) {
            return 0;
        }
    }
    if (mode != -1) {
        candidate = func_L01_00456910(moby, mode, &kind, 0, 0, 0, 0, 0, 1.0f);
        if (candidate == 0) {
            return aim->found;
        }
        aim->target = candidate;
        aim->found = 1;
        aim->kind = kind;
        if (candidate != D_001A4BE0.x25C0) {
            aim->point = candidate->q10;
            dmg = func_00382348(candidate);
            if (dmg != 0) {
                if (D_L24_001D673C == 0) {
                    *(f32 *)((u8 *)aim + 8) += dmg->f10;
                } else {
                    func_L01_00450E48(candidate, aim, 0.0f, 0.0f, dmg->f10);
                }
            }
        }
        return aim->found;
    }

    best_dist = 9999999.0f;
    best = 0;
    best_kind = 0;
    candidate = D_001A4BE0.x25C0;
    if (func_L01_00456B40((u8 *)candidate, (u8 *)at, range, height)) {
        score = func_L01_004566F8(moby, candidate, 0, 0, 0, 0, 1.0f);
        if (score < best_dist) {
            best = candidate;
            best_dist = score;
            best_kind = 1;
        }
    }
    for (i = 1; i <= D_L24_001DF680[0]; i++) {
        candidate = (M_0043C3B0 *)(D_L24_001DF51C + (D_L24_001DF680[i] << 8));
        if (candidate != 0 && candidate->hAA == 0xCB && candidate->b20 != 0xFE && candidate->b20 != 0xFD && candidate->b20 == 3) {
            if (func_L01_00456B40((u8 *)candidate, (u8 *)at, range, height)) {
                score = func_L01_004566F8(moby, candidate, 0, 0, 0, 0, 1.0f);
                if (score < best_dist) {
                    best = candidate;
                    best_dist = score;
                    best_kind = 2;
                }
            }
        }
    }
    for (i = 0; i < D_L24_001D6774; i++) {
        candidate = D_L24_001EE528[i];
        if (func_L01_00456B40((u8 *)candidate, (u8 *)at, range, height)) {
            if (candidate != 0 && candidate->b20 != 0xFE && candidate->b20 != 0xFD && candidate != moby) {
                score = func_L01_004566F8(moby, candidate, 0, 0, 0, 0, 1.0f);
                if (score < best_dist) {
                    best = candidate;
                    best_dist = score;
                    best_kind = 3;
                }
            }
        }
    }
    for (i = 1; i <= D_L24_001DF6C0[0]; i++) {
        candidate = (M_0043C3B0 *)(D_L24_001DF51C + (D_L24_001DF6C0[i] << 8));
        if (candidate != 0 && candidate->hAA == 0x1BC3 && candidate->b20 != 0xFE && candidate->b20 != 0xFD) {
            if (func_L01_00456B40((u8 *)candidate, (u8 *)at, range, height)) {
                score = func_L01_004566F8(moby, candidate, 0, 0, 0, 0, 1.0f);
                if (score < best_dist) {
                    best = candidate;
                    best_dist = score;
                    best_kind = 4;
                }
            }
        }
    }
    if (best != 0) {
        aim->kind = best_kind;
        aim->found = 1;
        aim->target = best;
        if (best == D_001A4BE0.x25C0) {
            aim->point = D_001A4BE0.qD0;
        } else {
            aim->point = best->q10;
            dmg = func_00382348(best);
            if (dmg != 0) {
                if (D_L24_001D673C != 0) {
                    func_L01_00450E48(best, aim, 0.0f, 0.0f, dmg->f10);
                } else {
                    *(f32 *)((u8 *)aim + 8) += dmg->f10;
                }
            }
        }
    }
    return aim->found;
}
/* localdecomp:end func_L24_0043C3B0 */
