#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_2.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vidcomic_2_records.h"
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
extern struct Hero hero;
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
void vidcomic_blob_common_update(struct Moby *moby) {
    vu0_v4 knockback;
    struct VidcomicBlobVars *pvars = moby->pvar;
    s32 size_index = 0x1761 - moby->oclass;
    struct VidcomicBlobHit *hit;
    struct Moby *source;
    u8 state;

    timer_tick(&pvars->timer_B0);
    timer_tick(&pvars->timer_74);
    state = moby->state;
    if (state != 0x42 && state != 2) {
        timer_tick(&pvars->timer_A8);
    }
    moby_colour_pulse_update(moby, &pvars->pulse);
    hit = (struct VidcomicBlobHit *)damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        f32 damage;
        moby->hit = 0xFF;
        damage = hit->damage;
        if (0.0f < damage) {
            source = hit->source;
            if (source == 0 || source->oclass != 0x174B) {
                state = moby->state;
                if (state != 0x42 && state != 2 && pvars->timer_74 <= 0) {
                    pvars->pulse.to[2] = 0;
                    pvars->pulse.to[1] = 0;
                    pvars->timer_74 = 0xC;
                    pvars->pulse.to[0] = 0xFF;
                    pvars->unk_00 = pvars->unk_00 - damage;
                    moby_hit_flash_start_front(moby, &pvars->pulse);
                    if (pvars->unk_00 <= 0.0f) {
                        source = hit->source;
                        if (source != 0 && source->oclass == 0x173F) {
                            vec_set_length(&knockback, &hit->unk_10, vidcomic_blob_class_173f_knockback);
                            pvars->timer_A8 = 1;
                        } else {
                            vec_set_length(&knockback, &hit->unk_10, rand_range(vidcomic_blob_death_knockback_min[size_index], vidcomic_blob_death_knockback_max[size_index]));
                        }
                        knockback.z += fabs_asm(knockback.x) / vidcomic_blob_death_lift_divisor[size_index];
                        vec_add_ab(&pvars->unk_60, &pvars->unk_60, &knockback);
                        vidcomic_blob_set_state(moby, 2);
                    } else {
                        vec_set_length(&knockback, &hit->unk_10, rand_range(vidcomic_blob_hurt_knockback_min[size_index], vidcomic_blob_hurt_knockback_max[size_index]));
                        knockback.z += fabs_asm(knockback.x) / vidcomic_blob_hurt_lift_divisor[size_index];
                        vec_add_ab(&pvars->unk_60, &pvars->unk_60, &knockback);
                        vidcomic_blob_set_state(moby, 4);
                    }
                }
            }
        }
    }
    *(s32 *)&pvars->unk_60.y = 0;

    state = moby->state;
    if (state != 7 && state != 8 && state != 0xF) {
        moby->position.y = hero.pos.y;
    }
    if (vec_distance(&hero.pos, &moby->position) < vidcomic_blob_hero_block_distance[size_index]) {
        state = moby->state;
        if (state == 0x42) goto end;
        if (state != 2) {
            struct Hero *ratchet = &hero;
            if (ratchet->pos.x < moby->position.x) {
                if (0.0f < ratchet->intended_vel.x) {
                    ratchet->carry_accum.x -= ratchet->intended_vel.x;
                }
            } else {
                if (ratchet->intended_vel.x < 0.0f) {
                    ratchet->carry_accum.x -= ratchet->intended_vel.x;
                }
            }
        }
    }
    state = moby->state;
    if (state != 0x42 && state != 0 && (pvars->unk_70 & 1)
        && vidcomic_point_in_view(&moby->position, vidcomic_blob_view_radius) == 0) {
        if (point_in_cuboid(&hero.pos, pvars->wake_cuboid, 0) == 0
            || point_in_cuboid(&moby->position, pvars->wake_cuboid, 0) == 0) {
            vidcomic_blob_budget_change(0, moby->oclass, 0);
            moby_remove(moby);
            return;
        }
    }
end:
    if (pvars->timer_A8 != 0) {
        particle_emitter_update(&vidcomic_blob_rising_emitter, moby);
    }
}
/* localdecomp:end func_L33_00352A08 */

/* localdecomp:start func_L33_00352E08 */
extern f32 raycast_down_height_front(void *, s32, s32, f32);

/* Returns 1 if the ground at the point where a blob would come to a stop (ahead at its top
   speed) is at least as far below it as that point is away, probably a ledge. With
   require_facing set it returns 0 unless the blob faces the hero. */
s32 vidcomic_blob_ledge_ahead(struct Moby *moby, s32 faces_left, s32 faces_hero, s32 require_facing) {
    struct VidcomicBlobVars *pvars = moby->pvar;
    vu0_v4 probe __attribute__((aligned(16)));
    f32 stop_distance;
    f32 ground_z;

    if (faces_hero == 0 && require_facing != 0) {
        return 0;
    }
    qzero(&probe);
    stop_distance = pvars->unk_B8 * (pvars->unk_B8 + pvars->unk_B4) / pvars->unk_B4;
    if (faces_left != 0) {
        stop_distance = -stop_distance;
    }
    probe.x = stop_distance;
    probe.z += 0.5f;
    vec_add_ba(&probe, &probe, &moby->position);
    ground_z = raycast_down_height_front(&probe, 0, 0, 0.5f);
    return fabs_asm(probe.x - moby->position.x) <= fabs_asm(ground_z - moby->position.z);
}
/* localdecomp:end func_L33_00352E08 */
