#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L33_00352A08 */
extern s32 func_0038CAD0(void *);
extern void func_L01_0044ABD0(void *, void *);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003C4A40(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038CF00(void *, void *);
extern s32 func_L30_0034D8D8(void *, f32);
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L33_00352760(s32, s32, s32);
extern void func_003C2880(void *);
extern void func_L30_0034C8A8(void *, void *);
extern void func_L33_00352ED0(void *, s32);
extern u8 D_001A4BE0[];
extern s32 D_L33_001E1878;
__asm__(".extern D_L33_001E1878, 16");
extern f32 D_L33_001DD8F0[2];
__asm__(".extern D_L33_001DD8F0, 8");
extern f32 D_L33_001DD910[2];
__asm__(".extern D_L33_001DD910, 8");
extern f32 D_L33_001DD920[2];
__asm__(".extern D_L33_001DD920, 8");
extern f32 D_L33_001DD9C0[2];
__asm__(".extern D_L33_001DD9C0, 8");
extern f32 D_L33_001DD9F0[2];
__asm__(".extern D_L33_001DD9F0, 8");
extern f32 D_L33_001DDA00[2];
__asm__(".extern D_L33_001DDA00, 8");
extern f32 D_L33_001DDB08[2];
__asm__(".extern D_L33_001DDB08, 8");
extern f32 D_L33_001DDA0C;
__asm__(".extern D_L33_001DDA0C, 4");
extern f32 D_L33_001DDACC;
__asm__(".extern D_L33_001DDACC, 4");

/* Per-frame upkeep of a splitting blob: timers, hits (damage, knockback, hit or death state;
   globs do no harm), keeping on the hero's depth, stopping the hero walking into it, and removal
   once off screen and no longer needed. */
void func_L33_00352A08(u8 *moby) {
    vu0_v4 knockback;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 size_index = 0x1761 - *(s16 *)(moby + 0xAA);
    u8 *hit;
    u8 *source;
    u8 state;

    func_0038CAD0(pvars + 0xB0);
    func_0038CAD0(pvars + 0x74);
    state = moby[0x20];
    if (state != 0x42 && state != 2) {
        func_0038CAD0(pvars + 0xA8);
    }
    func_L01_0044ABD0(moby, pvars + 0x40);
    hit = (u8 *)func_L01_00447490(moby, 0x10000, 0);
    if (hit != 0) {
        f32 damage;
        moby[0xA8] = 0xFF;
        damage = *(f32 *)(hit + 0x2C);
        if (0.0f < damage) {
            source = *(u8 **)(hit + 0x20);
            if (source == 0 || *(s16 *)(source + 0xAA) != 0x174B) {
                state = moby[0x20];
                if (state != 0x42 && state != 2 && *(s32 *)(pvars + 0x74) <= 0) {
                    pvars[0x49] = 0;
                    pvars[0x48] = 0;
                    *(s32 *)(pvars + 0x74) = 0xC;
                    pvars[0x47] = 0xFF;
                    *(f32 *)pvars = *(f32 *)pvars - damage;
                    func_003C4A40(moby, pvars + 0x40);
                    if (*(f32 *)pvars <= 0.0f) {
                        source = *(u8 **)(hit + 0x20);
                        if (source != 0 && *(s16 *)(source + 0xAA) == 0x173F) {
                            func_0038CF68(&knockback, hit + 0x10, D_L33_001DDA0C);
                            *(s32 *)(pvars + 0xA8) = 1;
                        } else {
                            func_0038CF68(&knockback, hit + 0x10, func_003824E0(D_L33_001DD920[size_index], D_L33_001DD910[size_index]));
                        }
                        knockback.z += fabs_asm(knockback.x) / D_L33_001DD8F0[size_index];
                        vec_add_ab(pvars + 0x60, pvars + 0x60, &knockback);
                        func_L33_00352ED0(moby, 2);
                    } else {
                        func_0038CF68(&knockback, hit + 0x10, func_003824E0(D_L33_001DDA00[size_index], D_L33_001DD9F0[size_index]));
                        knockback.z += fabs_asm(knockback.x) / D_L33_001DD9C0[size_index];
                        vec_add_ab(pvars + 0x60, pvars + 0x60, &knockback);
                        func_L33_00352ED0(moby, 4);
                    }
                }
            }
        }
    }
    *(s32 *)(pvars + 0x64) = 0;

    state = moby[0x20];
    if (state != 7 && state != 8 && state != 0xF) {
        *(f32 *)(moby + 0x14) = *(f32 *)(D_001A4BE0 + 0x84);
    }
    if (func_0038CF00(D_001A4BE0 + 0x80, moby + 0x10) < D_L33_001DDB08[size_index]) {
        state = moby[0x20];
        if (state == 0x42) goto end;
        if (state != 2) {
            u8 *hero = D_001A4BE0;
            if (*(f32 *)(hero + 0x80) < *(f32 *)(moby + 0x10)) {
                if (0.0f < *(f32 *)(hero + 0xF0)) {
                    *(f32 *)(hero + 0x100) -= *(f32 *)(hero + 0xF0);
                }
            } else {
                if (*(f32 *)(hero + 0xF0) < 0.0f) {
                    *(f32 *)(hero + 0x100) -= *(f32 *)(hero + 0xF0);
                }
            }
        }
    }
    state = moby[0x20];
    if (state != 0x42 && state != 0 && (*(s32 *)(pvars + 0x70) & 1)
        && func_L30_0034D8D8(moby + 0x10, D_L33_001DDACC) == 0) {
        if (func_00382380(D_001A4BE0 + 0x80, *(s32 *)(pvars + 0xA0), 0) == 0
            || func_00382380(moby + 0x10, *(s32 *)(pvars + 0xA0), 0) == 0) {
            func_L33_00352760(0, *(s16 *)(moby + 0xAA), 0);
            func_003C2880(moby);
            return;
        }
    }
end:
    if (*(s32 *)(pvars + 0xA8) != 0) {
        func_L30_0034C8A8(&D_L33_001E1878, moby);
    }
}
/* localdecomp:end func_L33_00352A08 */

/* localdecomp:start func_L33_00352E08 */
extern f32 func_003C3D30(void *, s32, s32, f32);

/* Returns 1 if the ground at the point where a blob would come to a stop (ahead at its top
   speed) is at least as far below it as that point is away, probably a ledge. With
   require_facing set it returns 0 unless the blob faces the hero. */
s32 func_L33_00352E08(u8 *moby, s32 faces_left, s32 faces_hero, s32 require_facing) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 probe __attribute__((aligned(16)));
    f32 stop_distance;
    f32 ground_z;

    if (faces_hero == 0 && require_facing != 0) {
        return 0;
    }
    qzero(&probe);
    stop_distance = *(f32 *)(pvars + 0xB8) * (*(f32 *)(pvars + 0xB8) + *(f32 *)(pvars + 0xB4)) / *(f32 *)(pvars + 0xB4);
    if (faces_left != 0) {
        stop_distance = -stop_distance;
    }
    probe.x = stop_distance;
    probe.z += 0.5f;
    vec_add_ba(&probe, &probe, moby + 0x10);
    ground_z = func_003C3D30(&probe, 0, 0, 0.5f);
    return fabs_asm(probe.x - *(f32 *)(moby + 0x10)) <= fabs_asm(ground_z - *(f32 *)(moby + 0x18));
}
/* localdecomp:end func_L33_00352E08 */
