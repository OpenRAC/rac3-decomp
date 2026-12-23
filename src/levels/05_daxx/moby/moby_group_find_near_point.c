#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "names/variants/levels/05_daxx/moby/moby_group_find_near_point.h"
#include "vu0.h"

/* localdecomp:start func_L05_003B1BD0 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L05_001DFB9C, 16");
extern s32 moby_group_total;
__asm__(".extern D_001DFBD8_sda, 4");
extern s32 moby_is_triggered(u8 *);
extern f32 dist2_xy(u8 *, void *);

/* Walks the moby group named in the boss's pvars and returns the first member that exists, is
   not dead or triggered and lies within 2.2 units of the point horizontally, or 0. */
u8 *moby_group_find_near_point(u8 *moby, void *point) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u16 *member = moby_groups[*(s32 *)(pvars + 0x2AC)];
    u8 *other;
    while ((*(s32 *)(pvars + 0x2AC) & 0xFF) != 0xFF
        && moby_group_total >= *(s32 *)(pvars + 0x2AC)
        && member != 0
        && ((s16)member[-1] >= 0 || member == moby_groups[*(s32 *)(pvars + 0x2AC)])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) return 0;
        if (other[0x20] != 0xFE) {
            if (other[0x20] == 0xFD) {
                member++;
                continue;
            }
            if (moby_is_triggered(other) != 0) {
                member++;
                continue;
            }
            if (dist2_xy(other + 0x10, point) < 4.84f) {
                return other;
            }
        }
        member++;
    }
    return 0;
}
/* localdecomp:end func_L05_003B1BD0 */

/* localdecomp:start func_L05_003B1CF8 */
typedef struct {
    char pad0[0x18];
    u8 *f18;
} BeamCollisionResult;
extern BeamCollisionResult coll_result;
extern vu0_q collision_hit_point;
extern vu0_q orbit_boss_beam_ends[] __attribute__((section(".sdata")));
extern s32 orbit_boss_joint_index(s32, s32);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void damage_queue_add_unpushed(void *, void *, s32, void *, f32);

/* For each of the boss's two beams that is switched on, casts a 30-unit line from the joint,
   stops it at what it hits, damages the hit moby if it is shown on screen, and stores the end
   point for drawing. */
void orbit_boss_beams_trace(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;
    vu0_v4 joint_matrix[4];
    vu0_v4 end;
    s32 hit;
    u8 *struck;

    for (i = 0; i < 2; i++) {
        if ((pvars[0x2BB] >> i) & 1) {
            moby_joint_matrix(moby, orbit_boss_joint_index(i, 1), joint_matrix);
            vec_set_length(&end, joint_matrix, 30.0f);
            vec_add_ab(&end, &joint_matrix[3], &end);
            moby_list_coll_on();
            hit = coll_line(&joint_matrix[3], &end, 0, moby, 0);
            if (hit != 0) {
                struck = coll_result.f18;
                if (struck != 0 && *(s16 *)(struck + 0xAA) == 0x186D && struck[0x20] != 2 && struck[0x20] != 5) {
                    struck[0x20] = 4;
                }
            }
            moby_list_coll_off();
            if (hit != 0) {
                *(vu0_q *)&end = collision_hit_point;
                struck = coll_result.f18;
                if (struck != 0 && (*(u16 *)(struck + 0x34) & 0x4000) != 0) {
                    damage_queue_add_unpushed(struck, moby, 0x10001, &collision_hit_point, (f32)pvars[0x45]);
                }
            }
            orbit_boss_beam_ends[i] = *(vu0_q *)&end;
        }
    }
}
/* localdecomp:end func_L05_003B1CF8 */

/* localdecomp:start func_L05_003B1E80 */
/* Returns the joint index for one of the boss's sides (0 or 1) and a joint kind: kind * 2 +
   side. */
s32 orbit_boss_joint_index(s32 side, s32 kind) {
    return (kind * 2) + side;
}
/* localdecomp:end func_L05_003B1E80 */

/* localdecomp:start func_L05_003B1E90 */
typedef struct {
    vu0_v4 pos;
    u8 pad[0x134];
    u8 *f144;
    s32 f148;
} OrbitBossWarpCamera;
extern OrbitBossWarpCamera camera_position;
extern f32 fast_cos(f32);
extern void moby_sounds_stop(void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 angle_add(f32, f32);
extern void fx_warp_disc(void *, s32, s32, s32, s32, s32, s32, f32, f32);

/* Draw callback for the boss's warp shimmer: a distortion disc that fades in and out over the
   timer. Past the middle it shows or hides the boss, according to the warp direction at pvars
   +0x2B9. */
void orbit_boss_warp_draw(u8 *moby) {
    vu0_v4 corners[4];
    vu0_v4 back;
    u8 *pvars;
    f32 strength;
    f32 size;
    s32 midpoint;
    s32 alpha;
    s32 color;

    pvars = *(u8 **)(moby + 0x68);
    strength = 1.0f - __builtin_fabsf(1.0f - (f32)(*(s16 *)(pvars + 0x2B4) - 1) * 2.0f / (f32)(*(s16 *)(pvars + 0x2B6) - 2));
    if (strength < 0.0f) {
        return;
    }
    strength = (1.0f - fast_cos(strength * 3.1415927f)) * 0.5f;
    midpoint = (f32)(*(s16 *)(pvars + 0x2B6) - 2) * 0.5f;
    size = strength * 0.6f;
    if (pvars[0x2B9] != 0 && midpoint >= *(s16 *)(pvars + 0x2B4)) {
        if (pvars[0x2B9] == 2) {
            *(u16 *)(moby + 0x34) &= 0xFFBE;
            *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            if (camera_position.f144 == 0) {
                camera_position.f144 = moby;
                camera_position.f148 = 0;
            }
        } else {
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            if (camera_position.f144 == moby) {
                camera_position.f144 = 0;
            }
        }
        pvars[0x2B9] = 0;
    }
    vec_sub_ab(&corners[0], &camera_position.pos, moby + 0x10);
    vec_set_length(&corners[0], &corners[0], *(f32 *)(moby + 0x2C) * 15.5f + 2.0f);
    vec_set_length(&corners[2], moby + 0xE0, *(f32 *)(moby + 0x2C) * 12.0f + 2.0f);
    vec3_cross(&corners[1], &corners[2], &corners[0]);
    vec_set_length(&corners[1], &corners[1], *(f32 *)(moby + 0x2C) * 26.0f + 2.0f);
    vec_set_length(&back, &corners[2], -1.8f);
    vec_add_ba(&corners[3], moby + 0x10, &back);
    vec_scale(&corners[0], &corners[0], 0.5f);
    vec_add_ab(&corners[3], &corners[3], &corners[0]);
    *(f32 *)(pvars + 0x298) = angle_add(*(f32 *)(pvars + 0x298), 0.013962635f);
    if (strength < 0.05f) {
        alpha = (u8)(s32)(strength * 20.0f * 127.0f);
    } else {
        alpha = 0x7F;
    }
    color = (alpha << 24) | 0x808080;
    fx_warp_disc(corners, 0x40, color, color, color, 0x4D, -1, size, *(f32 *)(pvars + 0x298));
}
/* localdecomp:end func_L05_003B1E90 */
