#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_004E4A58 (src/levels/19_thran_asteroid_belt/L19_004E4A58.c): 0.54 -> 0.45 */
#include "vu0.h"

/* localdecomp:start func_L19_004E0548 */
extern u8 hero_us[];
extern vu0_q D_L19_001E8E70_004E0548[];
__asm__(".extern D_L19_001D677C_004E0548, 4");
extern s32 D_L19_001D677C_004E0548;
extern void hero_apply_path_limit(void);
extern f32 func_00388730(void *, void *);
extern void func_003888C8(void *, void *, void *);
extern void hero_offset_up(void *, void *, f32);
extern void hero_point_local(void *, s32, f32, f32, f32);
extern s32 coll_sphere_push(f32, void *, s32, void *);
extern s32 hero_probe_capsule(f32, f32, void *, s32, void *);
extern s32 func_L01_003FBAF8(void *, s32, f32);
extern f32 func_00388770(void *);
extern void func_00388830(void *, void *, f32);

/* Probably moves the hero by a state-dependent offset and then pushes it out of collisions with
 * coll_sphere_push over 8 probe points; returns 1 early when the hero's field at 0x1F0 is nonzero. */
s32 hero_body_collide_thran_us(s32 arg)
{
    vu0_v4 saved;
    vu0_v4 d;
    vu0_v4 diff;
    u8 *h = hero_us;
    u8 *h2;
    u8 *h3;
    u8 *pos;
    u8 *c;
    s32 up;
    s32 st;
    s32 i;
    s32 r;
    f32 m;
    f32 len;
    u8 *hp;
    u8 *hc;

    if (*(s16 *)(h + 0x1F0) != 0) {
        return 1;
    }
    saved = *(vu0_v4 *)(h + 0x80);
    qzero(&d);
    if (*(s16 *)(h + 0x2886) != 0) {
        hero_apply_path_limit();
        *(s16 *)(h + 0x2886) = 0;
    }
    up = 0;
    if (-0.92f < func_00388730(h + 0x20, h + 0x2E0)) {
        up = 1;
    }
    switch (*(s32 *)(h + 0x25CC)) {
    case 0x11:
        break;
    case 0xF:
        qzero(&d);
        d.z = 0.8f;
        func_003888C8(&d, &d, *(u8 **)(h + 0x25C0) + 0xC0);
        break;
    default:
        if (h[0x25F4] != 0 || *(s16 *)(h + 0x218) != 0 || up != 0) {
            hc = hero_us;
            if (hc[0x25E4] == 2) {
                hero_offset_up(&d, &d, 5.0f);
            } else if (hc[0x25F4] == 1 || *(s16 *)(hc + 0x218) != 0) {
                hero_point_local(&d, 0, 0.0f, 0.0f, 0.6f);
            } else if (D_L19_001D677C_004E0548 != 0) {
                hero_offset_up(&d, &d, 0.77f);
            } else {
                hero_point_local(&d, 0, 0.0f, 0.0f, *(f32 *)(hc + 0x274));
            }
        } else {
            d.z = *(f32 *)(h + 0x274);
        }
        break;
    }
    vec_add_ab(hero_us + 0x80, hero_us + 0x80, &d);
    for (i = 0; i < 8; i++) {
        h2 = hero_us;
        if (*(s32 *)(h2 + 0x25CC) == 0xF) {
            if (coll_sphere_push(0.449999988f, h2 + 0x80, 0xD24, *(void **)(h2 + 0x25C0)) == 0) {
                break;
            }
        } else {
            if (h2[0x25F4] != 0 || up != 0) {
                pos = h2 + 0x80;
                r = coll_sphere_push(*(f32 *)(h2 + 0x284), pos, 0xD24, *(void **)(h2 + 0x25C0));
                if (*(s16 *)(h2 + 0x1E6) == 0) {
                    r |= func_L01_003FBAF8(pos, 0, *(f32 *)(h2 + 0x284));
                }
            } else {
                m = *(f32 *)(h2 + 0x270) - *(f32 *)(h2 + 0x274);
                if (m < 0.05f) {
                    m = 0.05f;
                }
                pos = h2 + 0x80;
                r = hero_probe_capsule(*(f32 *)(h2 + 0x284), m, pos, 0xD24, *(void **)(h2 + 0x25C0));
                if (*(s16 *)(h2 + 0x1E6) == 0) {
                    r |= func_L01_003FBAF8(pos, 0, *(f32 *)(h2 + 0x284));
                }
            }
            if (r == 0) {
                break;
            }
        }
        c = (u8 *)D_L19_001E8E70_004E0548;
        *(vu0_q *)(hero_us + 0x80) = *(vu0_q *)c;
        *(vu0_q *)(hero_us + 0x250) = *(vu0_q *)(c + 0x10);
        *(vu0_q *)(hero_us + 0x260) = *(vu0_q *)(c - 0x10);
        hp = hero_us;
        hp[0x2A7] = 1;
        *(s32 *)(hp + 0x28C) = *(s32 *)(c - 0x18);
    }
    vec_sub_ab(hero_us + 0x80, hero_us + 0x80, &d);
    vec_sub_ab(&diff, hero_us + 0x80, &saved);
    len = func_00388770(&diff);
    if (*(f32 *)(hero_us + 0x284) * 3.0f < len) {
    if (arg == 0xF) {
    if (diff.x > 512.0f) {
        diff.x = 512.0f;
    } else if (diff.x < -512.0f) {
        diff.x = -512.0f;
    }
    if (diff.y > 512.0f) {
        diff.y = 512.0f;
    } else if (diff.y < -512.0f) {
        diff.y = -512.0f;
    }
    if (diff.z > 512.0f) {
        diff.z = 512.0f;
    } else if (diff.z < -512.0f) {
        diff.z = -512.0f;
    }
    h3 = hero_us;
    func_00388830(&diff, &diff, *(f32 *)(h3 + 0x284));
    vec_add_ab(h3 + 0x80, &saved, &diff);
    }
    return -1;
    }
    return 1;
}
/* localdecomp:end func_L19_004E0548 */
