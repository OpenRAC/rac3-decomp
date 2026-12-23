#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L33_00352A08 */
extern s32 timer_tick(void *);
extern void moby_colour_pulse_update(void *, void *);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern f32 vec_distance(void *, void *);
extern s32 vidcomic_point_in_view(void *, f32);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 vidcomic_blob_budget_change(s32, s32, s32);
extern void moby_remove(void *);
extern void particle_emitter_update(void *, void *);
extern void vidcomic_blob_set_state(void *, s32);
extern u8 hero[];
extern s32 vidcomic_blob_rising_emitter;
__asm__(".extern D_L33_001E1878, 16");
extern f32 vidcomic_blob_death_lift_divisor[2];
__asm__(".extern D_L33_001DD8F0, 8");
extern f32 vidcomic_blob_death_knockback_max[2];
__asm__(".extern D_L33_001DD910, 8");
extern f32 vidcomic_blob_death_knockback_min[2];
__asm__(".extern D_L33_001DD920, 8");
extern f32 vidcomic_blob_hurt_lift_divisor[2];
__asm__(".extern D_L33_001DD9C0, 8");
extern f32 vidcomic_blob_hurt_knockback_max[2];
__asm__(".extern D_L33_001DD9F0, 8");
extern f32 vidcomic_blob_hurt_knockback_min[2];
__asm__(".extern D_L33_001DDA00, 8");
extern f32 vidcomic_blob_hero_block_distance[2];
__asm__(".extern D_L33_001DDB08, 8");
extern f32 vidcomic_blob_class_173f_knockback;
__asm__(".extern D_L33_001DDA0C, 4");
extern f32 vidcomic_blob_view_radius;
__asm__(".extern D_L33_001DDACC, 4");

/* Per-frame upkeep of a splitting blob: timers, hits (damage, knockback, hit or death state;
   globs do no harm), keeping on the hero's depth, stopping the hero walking into it, and removal
   once off screen and no longer needed. */
void vidcomic_blob_common_update(u8 *moby) {
    vu0_v4 knockback;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 size_index = 0x1761 - *(s16 *)(moby + 0xAA);
    u8 *hit;
    u8 *source;
    u8 state;

    timer_tick(pvars + 0xB0);
    timer_tick(pvars + 0x74);
    state = moby[0x20];
    if (state != 0x42 && state != 2) {
        timer_tick(pvars + 0xA8);
    }
    moby_colour_pulse_update(moby, pvars + 0x40);
    hit = (u8 *)damage_queue_get(moby, 0x10000, 0);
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
                    moby_hit_flash_start_front(moby, pvars + 0x40);
                    if (*(f32 *)pvars <= 0.0f) {
                        source = *(u8 **)(hit + 0x20);
                        if (source != 0 && *(s16 *)(source + 0xAA) == 0x173F) {
                            vec_set_length(&knockback, hit + 0x10, vidcomic_blob_class_173f_knockback);
                            *(s32 *)(pvars + 0xA8) = 1;
                        } else {
                            vec_set_length(&knockback, hit + 0x10, rand_range(vidcomic_blob_death_knockback_min[size_index], vidcomic_blob_death_knockback_max[size_index]));
                        }
                        knockback.z += fabs_asm(knockback.x) / vidcomic_blob_death_lift_divisor[size_index];
                        vec_add_ab(pvars + 0x60, pvars + 0x60, &knockback);
                        vidcomic_blob_set_state(moby, 2);
                    } else {
                        vec_set_length(&knockback, hit + 0x10, rand_range(vidcomic_blob_hurt_knockback_min[size_index], vidcomic_blob_hurt_knockback_max[size_index]));
                        knockback.z += fabs_asm(knockback.x) / vidcomic_blob_hurt_lift_divisor[size_index];
                        vec_add_ab(pvars + 0x60, pvars + 0x60, &knockback);
                        vidcomic_blob_set_state(moby, 4);
                    }
                }
            }
        }
    }
    *(s32 *)(pvars + 0x64) = 0;

    state = moby[0x20];
    if (state != 7 && state != 8 && state != 0xF) {
        *(f32 *)(moby + 0x14) = *(f32 *)(hero + 0x84);
    }
    if (vec_distance(hero + 0x80, moby + 0x10) < vidcomic_blob_hero_block_distance[size_index]) {
        state = moby[0x20];
        if (state == 0x42) goto end;
        if (state != 2) {
            u8 *ratchet = hero;
            if (*(f32 *)(ratchet + 0x80) < *(f32 *)(moby + 0x10)) {
                if (0.0f < *(f32 *)(ratchet + 0xF0)) {
                    *(f32 *)(ratchet + 0x100) -= *(f32 *)(ratchet + 0xF0);
                }
            } else {
                if (*(f32 *)(ratchet + 0xF0) < 0.0f) {
                    *(f32 *)(ratchet + 0x100) -= *(f32 *)(ratchet + 0xF0);
                }
            }
        }
    }
    state = moby[0x20];
    if (state != 0x42 && state != 0 && (*(s32 *)(pvars + 0x70) & 1)
        && vidcomic_point_in_view(moby + 0x10, vidcomic_blob_view_radius) == 0) {
        if (point_in_cuboid(hero + 0x80, *(s32 *)(pvars + 0xA0), 0) == 0
            || point_in_cuboid(moby + 0x10, *(s32 *)(pvars + 0xA0), 0) == 0) {
            vidcomic_blob_budget_change(0, *(s16 *)(moby + 0xAA), 0);
            moby_remove(moby);
            return;
        }
    }
end:
    if (*(s32 *)(pvars + 0xA8) != 0) {
        particle_emitter_update(&vidcomic_blob_rising_emitter, moby);
    }
}
/* localdecomp:end func_L33_00352A08 */

/* localdecomp:start func_L33_00352E08 */
extern f32 raycast_down_height_front(void *, s32, s32, f32);

/* Returns 1 if the ground at the point where a blob would come to a stop (ahead at its top
   speed) is at least as far below it as that point is away, probably a ledge. With
   require_facing set it returns 0 unless the blob faces the hero. */
s32 vidcomic_blob_ledge_ahead(u8 *moby, s32 faces_left, s32 faces_hero, s32 require_facing) {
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
    ground_z = raycast_down_height_front(&probe, 0, 0, 0.5f);
    return fabs_asm(probe.x - *(f32 *)(moby + 0x10)) <= fabs_asm(ground_z - *(f32 *)(moby + 0x18));
}
/* localdecomp:end func_L33_00352E08 */
