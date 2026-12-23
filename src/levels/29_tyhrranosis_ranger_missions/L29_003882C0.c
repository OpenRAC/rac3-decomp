#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L29_003882C0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3882C0;
__asm__(".extern D_L29_001DD880, 4");
__asm__(".extern D_L29_001DD884, 4");
__asm__(".extern D_L29_001D6790, 4");
extern f32 D_L29_001DD880;
extern f32 D_L29_001DD884;
extern s32 D_L29_001D6790;
extern s32 D_L29_001D678C;
extern V4_3882C0 D_L29_001EA560;
extern u8 *D_L29_001EA558[];
extern u8 *D_L29_0021E3A0[];
typedef struct {
    u8 pad0[0x80];
    f32 x80;
    f32 x84;
    u8 pad88[0x344 - 0x88];
    f32 x344;
    u8 pad348[0x368 - 0x348];
    s16 x368;
    u8 pad36A[0x25C0 - 0x36A];
    u8 *x25C0;
} H_3882C0;
extern H_3882C0 D_001A4BE0;
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern u8 *func_00382348(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D0C8(f32);
extern void func_00382760(void *, f32, f32, f32);

/* Picks a target to aim at from the level's target list: a moby within 2.5 units and roughly in
   front of the hero, else the nearest one in line of sight inside a narrow cone around the given
   yaw and pitch (probably weapon auto-aim). Returns it and writes the yaw and pitch towards it,
   or returns 0. */
u8 *func_L29_003882C0(u8 *shooter, V4_3882C0 *origin, f32 *yaw, f32 *pitch) {
    V4_3882C0 pos;
    V4_3882C0 *pp = &pos;
    V4_3882C0 dir;
    V4_3882C0 eye;
    u8 *hidden[128];
    V4_3882C0 target_pos;
    V4_3882C0 o;
    V4_3882C0 ray_from;
    V4_3882C0 w;
    u8 *pvars;
    u8 *best;
    u8 *target;
    u8 *record;
    s32 i;
    s32 tries;
    s32 hidden_count;
    s32 state;
    s32 visible;
    f32 best_dist;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_off;
    f32 dist;
    f32 f;
    f32 angle;
    f32 g;

    best_dist = D_L29_001DD884;
    *pp = *origin;
    pvars = *(u8 **)(shooter + 0x68);
    best = 0;
    func_0038CE20(&dir, D_001A4BE0.x25C0 + 0xE0, 0.5f);
    vec_add_ba(&eye, D_001A4BE0.x25C0 + 0x10, &dir);
    if (func_003D3CB0(&eye, pp, 6, D_001A4BE0.x25C0, 0) != 0) {
        *pp = D_L29_001EA560;
        return 0;
    }
    hidden_count = 0;
    for (i = 0; (target = D_L29_0021E3A0[i]) != 0; i++) {
        V4_3882C0 *z = &D_L29_001EA560;

        state = target[0x20];
        if (state == 0xFE) {
            continue;
        }
        if (state == 0xFD) {
            continue;
        }
        if (*(s16 *)(target + 0xAA) == 0x1BC3 || *(s16 *)(target + 0xAA) == 0x189B || *(s16 *)(target + 0xAA) == 0x1D3E ||
            *(s16 *)(target + 0xAA) == 0x1A90) {
            continue;
        }
        target_pos = *(V4_3882C0 *)(target + 0x10);
        record = func_00382348(target);
        if (record == 0 || record[0xE] == 3) {
            continue;
        }
        func_0038CE20(&o, target + 0xE0, *(f32 *)(record + 0x10));
        vec_add_ab(&target_pos, &target_pos, &o);
        if (target == 0 || *(u8 **)(target + 0x24) == 0 || (*(u8 **)(target + 0x24))[0x46] != 5) {
            continue;
        }
        visible = 0;
        target_yaw = func_0038D160(target_pos.x - pp->x, target_pos.y - pp->y);
        target_pitch = func_0038D160(func_0038CF38(pp, &target_pos), target_pos.z - pp->z);
        yaw_off = func_0038DBA0(*yaw, target_yaw);
        dist = func_0038CF00(pp, &target_pos);
        if (D_L29_001D678C != 0 || D_001A4BE0.x368 != 0 || D_L29_001D6790 != 0) {
            if (dist < 2.5f) {
                f32 d0;
                vec_sub_ab(&ray_from, target + 0x10, D_001A4BE0.x25C0 + 0x10);
                d0 = func_0038CE68(&ray_from, D_001A4BE0.x25C0 + 0xE0);
                if (__builtin_fabsf(d0) < 2.0f) {
                    func_0038CE20(&w, D_001A4BE0.x25C0 + 0xE0, d0);
                    vec_sub_ab(&ray_from, &ray_from, &w);
                    f = func_0038CE68(&ray_from, D_001A4BE0.x25C0 + 0xC0);
                    {
                        f32 d1 = func_0038CEA8(&ray_from);
                        if (d1 != 0.0f && 1.5707964f - func_0038D0C8(f / d1) < 1.0471976f) {
                            visible = 1;
                        }
                    }
                }
            }
        } else if (dist < 2.5f) {
            u8 *c = D_001A4BE0.x25C0;
            angle = func_0038D160(*(f32 *)(target + 0x10) - D_001A4BE0.x80, *(f32 *)(target + 0x14) - D_001A4BE0.x84);
            if (func_0038DBA0(*(f32 *)(c + 0xF8), angle) < 1.0471976f && __builtin_fabsf(pp->z - target_pos.z) < 2.0f) {
                visible = 1;
            }
        }
        if (visible != 0 && func_003D3CB0(pp, &target_pos, 6, D_001A4BE0.x25C0, 0) == 0) {
            best = target;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        if (best_dist < dist && target != *(u8 **)(pvars + 0x10)) {
            continue;
        }
        if (D_L29_001DD884 < dist) {
            continue;
        }
        func_00382760(&o, dist, *yaw, *pitch + D_001A4BE0.x344 * 0.5f);
        vec_add_ab(&o, &o, pp);
        angle = func_0038D0C8(func_0038CF00(&o, &target_pos) / (dist + dist));
        angle = angle + angle;
        if (D_L29_001DD880 * 0.017453292f < angle) {
            record = func_00382348(target);
            if (record != 0) {
                f = (f32)record[0xA];
                f = f * 0.125f;
                g = func_0038D0C8(f / dist);
                if (f < dist) {
                    angle = angle - g;
                    if (angle < 0.0f) {
                        angle = 0.0f;
                    }
                }
            }
        }
        if (angle < D_L29_001DD880 * 0.017453292f) {
            visible = 1;
            ray_from = *pp;
            for (tries = 0; func_003D3CB0(&ray_from, &target_pos, 6, shooter, 0) != 0; ) {
                if (++tries >= 7) {
                    break;
                }
                record = D_L29_001EA558[0];
                if (record != 0) {
                    if (*(s16 *)(record + 0xAA) == 0x1BC3 || *(s16 *)(record + 0xAA) == 0x189B || *(s16 *)(record + 0xAA) == 0x1D3E) {
                        hidden[hidden_count++] = record;
                        *(s32 *)(record + 0x98) = 0;
                        if (hidden_count >= 0x80) {
                            break;
                        }
                        ray_from = *z;
                        continue;
                    }
                    if (record == target) {
                        break;
                    }
                }
                visible = 0;
                break;
            }
            if (visible != 0) {
                *pitch = -target_pitch;
                best_dist = dist;
                if (yaw_off < 0.17453292f) {
                    *yaw = target_yaw;
                }
                best = target;
                /* The previous target is taken at once; this return skips restoring the
                   collision of the mobys in the hidden list. */
                if (target == *(u8 **)(pvars + 0x10)) {
                    return best;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < hidden_count; k++) {
            *(s32 *)(hidden[k] + 0x98) = *(s32 *)(*(u8 **)(hidden[k] + 0x24) + 0x10);
        }
    }
    return best;
}
/* localdecomp:end func_L29_003882C0 */
