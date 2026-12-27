#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "names/variants/levels/05_daxx/moby/moby_group_find_near_point.h"
#include "pvars/daxx.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_enemies.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L05_003B1BD0 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L05_001DFB9C, 16");
extern s32 moby_group_total;
__asm__(".extern D_001DFBD8_sda, 4");
extern s32 moby_is_triggered(struct Moby *);
extern f32 dist2_xy(u8 *, void *);

/* Walks the moby group named in the boss's pvars and returns the first member that exists, is
   not dead or triggered and lies within 2.2 units of the point horizontally, or 0. */
struct Moby *moby_group_find_near_point(struct Moby *moby, void *point) {
    struct OrbitBossVars *pvars = moby->pvar;
    u16 *member = moby_groups[pvars->moby_group_index];
    struct Moby *other;
    while ((pvars->moby_group_index & 0xFF) != 0xFF
        && moby_group_total >= pvars->moby_group_index
        && member != 0
        && ((s16)member[-1] >= 0 || member == moby_groups[pvars->moby_group_index])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) return 0;
        if (other->state != 0xFE) {
            if (other->state == 0xFD) {
                member++;
                continue;
            }
            if (moby_is_triggered(other) != 0) {
                member++;
                continue;
            }
            if (dist2_xy(&other->position, point) < 4.84f) {
                return other;
            }
        }
        member++;
    }
    return 0;
}
/* localdecomp:end func_L05_003B1BD0 */

/* localdecomp:start func_L05_003B1CF8 */
extern struct CollResult coll_result;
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
void orbit_boss_beams_trace(struct Moby *moby) {
    struct OrbitBossVars *pvars = moby->pvar;
    s32 i;
    vu0_v4 joint_matrix[4];
    vu0_v4 end;
    s32 hit;
    struct Moby *struck;

    for (i = 0; i < 2; i++) {
        if ((pvars->unk_2BB >> i) & 1) {
            moby_joint_matrix(moby, orbit_boss_joint_index(i, 1), joint_matrix);
            vec_set_length(&end, joint_matrix, 30.0f);
            vec_add_ab(&end, &joint_matrix[3], &end);
            moby_list_coll_on();
            hit = coll_line(&joint_matrix[3], &end, 0, moby, 0);
            if (hit != 0) {
                struck = coll_result.moby;
                if (struck != 0 && struck->oclass == 0x186D && struck->state != 2 && struck->state != 5) {
                    struck->state = 4;
                }
            }
            moby_list_coll_off();
            if (hit != 0) {
                *(vu0_q *)&end = collision_hit_point;
                struck = coll_result.moby;
                if (struck != 0 && (struck->mode_flags & 0x4000) != 0) {
                    damage_queue_add_unpushed(struck, moby, 0x10001, &collision_hit_point, (f32)pvars->damage.damage2);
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
extern struct CameraPosition camera_position;
extern f32 fast_cos(f32);
extern void moby_sounds_stop(void *, s32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 angle_add(f32, f32);
extern void fx_warp_disc(void *, s32, s32, s32, s32, s32, s32, f32, f32);

/* Draw callback for the boss's warp shimmer: a distortion disc that fades in and out over the
   timer. Past the middle it shows or hides the boss, according to the warp direction at pvars
   +0x2B9. */
void orbit_boss_warp_draw(struct Moby *moby) {
    vu0_v4 corners[4];
    vu0_v4 back;
    struct OrbitBossWarpVars *pvars;
    f32 strength;
    f32 size;
    s32 midpoint;
    s32 alpha;
    s32 color;

    pvars = moby->pvar;
    strength = 1.0f - __builtin_fabsf(1.0f - (f32)(pvars->unk_2B4 - 1) * 2.0f / (f32)(pvars->unk_2B6 - 2));
    if (strength < 0.0f) {
        return;
    }
    strength = (1.0f - fast_cos(strength * 3.1415927f)) * 0.5f;
    midpoint = (f32)(pvars->unk_2B6 - 2) * 0.5f;
    size = strength * 0.6f;
    if (pvars->unk_2B9 != 0 && midpoint >= pvars->unk_2B4) {
        if (pvars->unk_2B9 == 2) {
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
            moby->collision = moby->pclass->collision;
            if (camera_position.unk_144 == 0) {
                camera_position.unk_144 = moby;
                camera_position.unk_148 = 0;
            }
        } else {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            if (camera_position.unk_144 == moby) {
                camera_position.unk_144 = 0;
            }
        }
        pvars->unk_2B9 = 0;
    }
    vec_sub_ab(&corners[0], &camera_position.pos, &moby->position);
    vec_set_length(&corners[0], &corners[0], moby->scale * 15.5f + 2.0f);
    vec_set_length(&corners[2], &moby->matrix[2], moby->scale * 12.0f + 2.0f);
    vec3_cross(&corners[1], &corners[2], &corners[0]);
    vec_set_length(&corners[1], &corners[1], moby->scale * 26.0f + 2.0f);
    vec_set_length(&back, &corners[2], -1.8f);
    vec_add_ba(&corners[3], &moby->position, &back);
    vec_scale(&corners[0], &corners[0], 0.5f);
    vec_add_ab(&corners[3], &corners[3], &corners[0]);
    pvars->warp_texture = angle_add(pvars->warp_texture, 0.013962635f);
    if (strength < 0.05f) {
        alpha = (u8)(s32)(strength * 20.0f * 127.0f);
    } else {
        alpha = 0x7F;
    }
    color = (alpha << 24) | 0x808080;
    fx_warp_disc(corners, 0x40, color, color, color, 0x4D, -1, size, pvars->warp_texture);
}
/* localdecomp:end func_L05_003B1E90 */
