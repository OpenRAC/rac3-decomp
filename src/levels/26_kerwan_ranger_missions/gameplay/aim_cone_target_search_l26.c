#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L26_003877A8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3877A8;
__asm__(".extern D_L26_001DDC00, 4");
__asm__(".extern D_L26_001DDC04, 4");
__asm__(".extern D_L26_001D6790, 4");
extern f32 D_L26_001DDC00;
extern f32 D_L26_001DDC04;
extern s32 D_L26_001D6790;
extern s32 D_L26_001D678C;
extern V4_3877A8 D_L26_001EA820;
extern u8 *D_L26_001EA818[];
extern u8 *D_L26_0021E660[];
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
} H_3877A8;
extern H_3877A8 D_001A4BE0;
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

/* Picks the moby to aim at from a point: a targetable one (class category 5) either right in
   front of the hero within 2.5 units, or else the nearest within range and within a cone around
   the given yaw and pitch, with a clear line. Writes the pitch, and the yaw when close to it,
   and returns the moby, or 0 (moving the start point to the obstruction if the line from the
   hero's body to it is blocked). */
u8 *func_L26_003877A8(u8 *shooter, V4_3877A8 *from, f32 *yaw, f32 *pitch) {
    V4_3877A8 pos;
    V4_3877A8 *pp = &pos;
    V4_3877A8 dir;
    V4_3877A8 eye;
    u8 *skipped[128];
    V4_3877A8 target_pos;
    V4_3877A8 o;
    V4_3877A8 u;
    V4_3877A8 w;
    u8 *pvars;
    u8 *target;
    u8 *moby;
    u8 *info;
    s32 i;
    s32 n;
    s32 skipped_count;
    s32 state;
    s32 ok;
    f32 best_dist;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_offset;
    f32 dist;
    f32 f;
    f32 a;
    f32 g;

    best_dist = D_L26_001DDC04;
    *pp = *from;
    pvars = *(u8 **)(shooter + 0x68);
    target = 0;
    func_0038CE20(&dir, D_001A4BE0.x25C0 + 0xE0, 0.5f);
    vec_add_ba(&eye, D_001A4BE0.x25C0 + 0x10, &dir);
    if (func_003D3CB0(&eye, pp, 6, D_001A4BE0.x25C0, 0) != 0) {
        *pp = D_L26_001EA820;
        return 0;
    }
    skipped_count = 0;
    for (i = 0; (moby = D_L26_0021E660[i]) != 0; i++) {
        V4_3877A8 *z = &D_L26_001EA820;

        state = moby[0x20];
        if (state == 0xFE) {
            continue;
        }
        if (state == 0xFD) {
            continue;
        }
        if (*(s16 *)(moby + 0xAA) == 0x1BC3 || *(s16 *)(moby + 0xAA) == 0x189B || *(s16 *)(moby + 0xAA) == 0x1D3E ||
            *(s16 *)(moby + 0xAA) == 0x1A90) {
            continue;
        }
        target_pos = *(V4_3877A8 *)(moby + 0x10);
        info = func_00382348(moby);
        if (info == 0 || info[0xE] == 3) {
            continue;
        }
        func_0038CE20(&o, moby + 0xE0, *(f32 *)(info + 0x10));
        vec_add_ab(&target_pos, &target_pos, &o);
        if (moby == 0 || *(u8 **)(moby + 0x24) == 0 || (*(u8 **)(moby + 0x24))[0x46] != 5) {
            continue;
        }
        ok = 0;
        target_yaw = func_0038D160(target_pos.x - pp->x, target_pos.y - pp->y);
        target_pitch = func_0038D160(func_0038CF38(pp, &target_pos), target_pos.z - pp->z);
        yaw_offset = func_0038DBA0(*yaw, target_yaw);
        dist = func_0038CF00(pp, &target_pos);
        if (D_L26_001D678C != 0 || D_001A4BE0.x368 != 0 || D_L26_001D6790 != 0) {
            if (dist < 2.5f) {
                f32 d0;
                vec_sub_ab(&u, moby + 0x10, D_001A4BE0.x25C0 + 0x10);
                d0 = func_0038CE68(&u, D_001A4BE0.x25C0 + 0xE0);
                if (__builtin_fabsf(d0) < 2.0f) {
                    func_0038CE20(&w, D_001A4BE0.x25C0 + 0xE0, d0);
                    vec_sub_ab(&u, &u, &w);
                    f = func_0038CE68(&u, D_001A4BE0.x25C0 + 0xC0);
                    {
                        f32 d1 = func_0038CEA8(&u);
                        if (d1 != 0.0f && 1.5707964f - func_0038D0C8(f / d1) < 1.0471976f) {
                            ok = 1;
                        }
                    }
                }
            }
        } else if (dist < 2.5f) {
            u8 *c = D_001A4BE0.x25C0;
            a = func_0038D160(*(f32 *)(moby + 0x10) - D_001A4BE0.x80, *(f32 *)(moby + 0x14) - D_001A4BE0.x84);
            if (func_0038DBA0(*(f32 *)(c + 0xF8), a) < 1.0471976f && __builtin_fabsf(pp->z - target_pos.z) < 2.0f) {
                ok = 1;
            }
        }
        if (ok != 0 && func_003D3CB0(pp, &target_pos, 6, D_001A4BE0.x25C0, 0) == 0) {
            target = moby;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        if (best_dist < dist && moby != *(u8 **)(pvars + 0x10)) {
            continue;
        }
        if (D_L26_001DDC04 < dist) {
            continue;
        }
        func_00382760(&o, dist, *yaw, *pitch + D_001A4BE0.x344 * 0.5f);
        vec_add_ab(&o, &o, pp);
        a = func_0038D0C8(func_0038CF00(&o, &target_pos) / (dist + dist));
        a = a + a;
        if (D_L26_001DDC00 * 0.017453292f < a) {
            info = func_00382348(moby);
            if (info != 0) {
                f = (f32)info[0xA];
                f = f * 0.125f;
                g = func_0038D0C8(f / dist);
                if (f < dist) {
                    a = a - g;
                    if (a < 0.0f) {
                        a = 0.0f;
                    }
                }
            }
        }
        if (a < D_L26_001DDC00 * 0.017453292f) {
            ok = 1;
            u = *pp;
            for (n = 0; func_003D3CB0(&u, &target_pos, 6, shooter, 0) != 0; ) {
                if (++n >= 7) {
                    break;
                }
                info = D_L26_001EA818[0];
                if (info != 0) {
                    if (*(s16 *)(info + 0xAA) == 0x1BC3 || *(s16 *)(info + 0xAA) == 0x189B || *(s16 *)(info + 0xAA) == 0x1D3E) {
                        skipped[skipped_count++] = info;
                        *(s32 *)(info + 0x98) = 0;
                        if (skipped_count >= 0x80) {
                            break;
                        }
                        u = *z;
                        continue;
                    }
                    if (info == moby) {
                        break;
                    }
                }
                ok = 0;
                break;
            }
            if (ok != 0) {
                *pitch = -target_pitch;
                best_dist = dist;
                if (yaw_offset < 0.17453292f) {
                    *yaw = target_yaw;
                }
                target = moby;
                if (moby == *(u8 **)(pvars + 0x10)) {
                    return target;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < skipped_count; k++) {
            *(s32 *)(skipped[k] + 0x98) = *(s32 *)(*(u8 **)(skipped[k] + 0x24) + 0x10);
        }
    }
    return target;
}
/* localdecomp:end func_L26_003877A8 */
