#include "common.h"

/* localdecomp:start func_L30_004BE980 */
#include "vu0.h"

extern u8 D_001A4BE0[];
extern vu0_q D_L30_001E9030[];
__asm__(".extern D_L30_001D673C, 4");
extern s32 D_L30_001D673C;
extern void func_L01_00512490(void);
extern f32 func_0038CE68(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_L01_00511280(void *, void *, f32);
extern void func_L01_005110E8(void *, s32, f32, f32, f32);
extern s32 func_L01_003FB640(f32, void *, s32, void *);
extern s32 func_L01_003FC480(f32, f32, void *, s32, void *);
extern s32 func_L01_003FDCA0(void *, s32, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);

/* from func_L19_004E4A58 (src/levels/19_thran_asteroid_belt/L19_004E4A58.c) */
s32 func_L30_004BE980(s32 mode)
{
    vu0_v4 old_pos;
    vu0_v4 offset;
    vu0_v4 move;
    u8 *h = D_001A4BE0;
    u8 *h2;
    u8 *h3;
    u8 *pos;
    u8 *contact;
    s32 tilted;
    s32 i;
    s32 hit;
    f32 rig_length;
    f32 distance;
    u8 *hp;
    u8 *hc;
    u8 *hd;

    /* Pushes the hero out of the world: moves him up by an offset that depends on his state,
       runs up to 8 sphere collision passes and moves him back. Returns -1 when he was pushed
       more than three radii (clamping the move when arg is 0xF), otherwise 1. */
    if (*(s16 *)(h + 0x1F0) != 0) {
        return 1;
    }
    old_pos = *(vu0_v4 *)(h + 0x80);
    qzero(&offset);
    if (*(s16 *)(h + 0x2886) != 0) {
        func_L01_00512490();
        *(s16 *)(h + 0x2886) = 0;
    }
    tilted = 0;
    if (-0.92f < func_0038CE68(h + 0x20, h + 0x2E0)) {
        tilted = 1;
    }
    switch (*(s32 *)(h + 0x25CC)) {
    case 0x11:
        break;
    case 0xF:
        qzero(&offset);
        offset.z = 0.8f;
        func_0038D000(&offset, &offset, *(u8 **)(h + 0x25C0) + 0xC0);
        break;
    case 0x23:
        offset.z = 0.5f;
        break;
    default:
        hd = D_001A4BE0;
        if (hd[0x25F4] != 0 || *(s16 *)(hd + 0x218) != 0 || tilted != 0) {
            hc = D_001A4BE0;
            if (hc[0x25E4] == 2) {
                func_L01_00511280(&offset, &offset, 5.0f);
            } else if (hc[0x25F4] == 1 || *(s16 *)(hc + 0x218) != 0) {
                func_L01_005110E8(&offset, 0, 0.0f, 0.0f, 0.6f);
            } else if (D_L30_001D673C != 0) {
                func_L01_00511280(&offset, &offset, 0.77f);
            } else {
                func_L01_005110E8(&offset, 0, 0.0f, 0.0f, *(f32 *)(hc + 0x274));
            }
        } else {
            offset.z = *(f32 *)(hd + 0x274);
        }
        break;
    }
    vec_add_ba(D_001A4BE0 + 0x80, D_001A4BE0 + 0x80, &offset);
    for (i = 0; i < 8; i++) {
        h2 = D_001A4BE0;
        if (*(s32 *)(h2 + 0x25CC) == 0x11) {
            if (func_L01_003FB640(0.6f, h2 + 0x80, 0x24, *(void **)(h2 + 0x25C0)) == 0) {
                break;
            }
        } else if (*(s32 *)(h2 + 0x25C4) == 0xA6 || *(s32 *)(h2 + 0x25C4) == 0xA3) {
            if (func_L01_003FB640(0.4875f, h2 + 0x80, 0x24, *(void **)(h2 + 0x25C0)) == 0) {
                break;
            }
        } else if (*(s32 *)(h2 + 0x25CC) == 0xF) {
            if (func_L01_003FB640(0.54f, h2 + 0x80, 0x24, *(void **)(h2 + 0x25C0)) == 0) {
                break;
            }
        } else {
            if (h2[0x25F4] != 0 || tilted != 0) {
                pos = h2 + 0x80;
                hit = func_L01_003FB640(*(f32 *)(h2 + 0x284), pos, 0x24, *(void **)(h2 + 0x25C0));
                if (*(s16 *)(h2 + 0x1E6) == 0) {
                    hit |= func_L01_003FDCA0(pos, 0, *(f32 *)(h2 + 0x284));
                }
            } else {
                rig_length = *(f32 *)(h2 + 0x270) - *(f32 *)(h2 + 0x274);
                if (rig_length < 0.05f) {
                    rig_length = 0.05f;
                }
                pos = h2 + 0x80;
                hit = func_L01_003FC480(*(f32 *)(h2 + 0x284), rig_length, pos, 0x24, *(void **)(h2 + 0x25C0));
                if (*(s16 *)(h2 + 0x1E6) == 0) {
                    hit |= func_L01_003FDCA0(pos, 0, *(f32 *)(h2 + 0x284));
                }
            }
            if (hit == 0) {
                break;
            }
        }
        contact = (u8 *)D_L30_001E9030;
        *(vu0_q *)(D_001A4BE0 + 0x80) = *(vu0_q *)contact;
        *(vu0_q *)(D_001A4BE0 + 0x250) = *(vu0_q *)(contact + 0x10);
        *(vu0_q *)(D_001A4BE0 + 0x260) = *(vu0_q *)(contact - 0x10);
        hp = D_001A4BE0;
        hp[0x2A7] = 1;
        *(s32 *)(hp + 0x28C) = *(s32 *)(contact - 0x18);
    }
    vec_sub_ba(D_001A4BE0 + 0x80, D_001A4BE0 + 0x80, &offset);
    vec_sub_ba(&move, D_001A4BE0 + 0x80, &old_pos);
    distance = func_0038CEA8(&move);
    if (*(f32 *)(D_001A4BE0 + 0x284) * 3.0f < distance) {
        if (mode == 0xF) {
            if (move.x > 512.0f) {
                move.x = 512.0f;
            } else if (move.x < -512.0f) {
                move.x = -512.0f;
            }
            if (move.y > 512.0f) {
                move.y = 512.0f;
            } else if (move.y < -512.0f) {
                move.y = -512.0f;
            }
            if (move.z > 512.0f) {
                move.z = 512.0f;
            } else if (move.z < -512.0f) {
                move.z = -512.0f;
            }
            h3 = D_001A4BE0;
            func_0038CF68(&move, &move, *(f32 *)(h3 + 0x284));
            vec_add_ab(h3 + 0x80, &old_pos, &move);
        }
        return -1;
    }
    return 1;
}
/* localdecomp:end func_L30_004BE980 */
