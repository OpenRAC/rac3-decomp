#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_41.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/effects/destructible_burst_effects.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/globals_effects.h"
#include "structs/effects_types.h"

typedef struct {
    /* 0x00 */ u8 bytes[8];
} __attribute__((packed)) B8_0041C778;


/* the moby table pointer at 0x24865C in level 41, read here both through $gp (this alias:
   gp + 0x69C in levels 41 and 51, gp + 0x59C in levels 42, 45 and 52, where the variable
   is at 0x24855C) and with %hi/%lo (`moby_array`) */
extern struct Moby *moby_array_0041C778;
__asm__(".extern D_L41_0024865C_0041C778, 4");

/* localdecomp:start func_L41_0041C568 */
#include "vu0.h"

extern s32 mp_current_level_0041C568;
__asm__(".extern D_002412DC_0041C568, 16");
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern s32 destructible_burst_count;
__asm__(".extern D_L41_002477BC, 4");
extern f32 destructible_burst_smoke_size_min;
__asm__(".extern D_L41_002477C4, 4");
extern f32 destructible_burst_smoke_size_max;
__asm__(".extern D_L41_002477C8, 4");
extern f32 destructible_burst_smoke_speed_min;
__asm__(".extern D_L41_002477CC, 4");
extern f32 destructible_burst_smoke_speed_max;
__asm__(".extern D_L41_002477D0, 4");
extern f32 destructible_burst_smoke_rise_min;
__asm__(".extern D_L41_002477D4, 4");
extern f32 destructible_burst_smoke_rise_max;
__asm__(".extern D_L41_002477D8, 4");
extern f32 destructible_burst_height;
__asm__(".extern D_L41_002477DC, 4");

extern s32 point_in_view(f32 *, f32);
extern f32 rand_range_mp(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void smoke_puff_burst(void *, s32, f32, f32, f32, f32, f32, f32, f32);
extern void spark_burst_emit_fixed(void *);
extern void destructible_spark_burst(struct Moby *);

/*
 * When the machine is on screen (`point_in_view`, 64) throws a ring of sparks and smoke above it
 * (z 1.9 for level 0x2D, else the table value) and makes the two linked parts (pVar +0x8 and +0xC)
 * with health left spark as well.
 * @param moby the machine.
 */
void destructible_burst_effects(struct Moby *moby) {
    struct DestructibleBurstEffectsMachineVars *machine_vars = moby->pvar;
    f32 z;
    f32 rangeA;
    f32 rangeB;
    s32 i;
    s32 id;
    struct Moby *part;

    if (point_in_view((&moby->position), 64.0f) != 0) {
        if (mp_current_level_0041C568 == 0x2D) {
            z = 1.9f;
            rangeA = 3.0f;
            rangeB = 7.5f;
        } else {
            z = destructible_burst_height;
            rangeA = 2.8f;
            rangeB = 8.5f;
        }
        for (i = 0; i < destructible_burst_count; i++) {
            vu0_v4 out;
            vu0_v4 off;
            vu0_v4 tmp;

            vec_scale(&tmp, moby->matrix, rand_range_mp(-rangeA, rangeA));
            vec_add_ba(&off, &tmp, zero_vector);
            vec_scale(&tmp, &moby->matrix[1], rand_range_mp(-rangeB, rangeB));
            vec_add_ab(&off, &tmp, &off);
            off.z = z;
            vec_add_ba(&out, (&moby->position), &off);
            smoke_puff_burst(&out, 3, 16.0f, destructible_burst_smoke_size_min, destructible_burst_smoke_size_max, destructible_burst_smoke_speed_min,
                              destructible_burst_smoke_speed_max, destructible_burst_smoke_rise_min, destructible_burst_smoke_rise_max);
            spark_burst_emit_fixed(&out);
        }
        id = machine_vars->unk_08;
        part = id < 0 ? 0 : &moby_array_0041C778[id];
        if (part != 0 && 0.0f < *(f32 *)&((DestructibleUpdateDestructibleVars *)part->pvar)->other) {
            destructible_spark_burst(part);
        }
        id = machine_vars->unk_0C;
        part = id < 0 ? 0 : &moby_array_0041C778[id];
        if (part != 0 && 0.0f < *(f32 *)&((DestructibleUpdateDestructibleVars *)part->pvar)->other) {
            destructible_spark_burst(part);
        }
    }
}
/* localdecomp:end func_L41_0041C568 */

/* localdecomp:start func_L41_0041C778 */
extern struct Moby *moby_array;
extern B8_0041C778 destructible_debris_life_range[];
extern B8_0041C778 destructible_debris_size_range[];
extern DestructibleUpdateView destructible_debris_speed_range;
extern struct CameraShakeRecord camera_shake_record_l41;
extern s32 net_time[];
extern s32 mp_current_level;
__asm__(".extern D_002412DC, 16");

extern void tie_show_nearest(struct Moby *, s32);
extern void tie_hide_nearest(struct Moby *, s32);
extern DestructibleHit *destructible_hit_get(struct Moby *);
extern s32 mem_equal(void *, void *, s32);
extern void smoke_plume_emit(void *, s32, u32, f32);
extern void linked_pair_trigger_ready(struct Moby *, s32);
extern void unit_send_timer_message(struct Moby *, s32);
extern void moby_burst_debris(struct Moby *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void moby_bangle_sphere(struct Moby *, s32, f32 *);
extern void debris_and_smoke_burst(f32 *, s32, f32, f32, f32);
extern void moby_class_bangles(struct Moby *, s32 *, s32 *);
extern void ambient_sound_start(s32, s32, struct Moby *, s32);
extern void moby_remove(struct Moby *);

/*
 * Update of a destructible machine (a level building with a damage model): state 0 hides it and
 * hooks the linked part's light; state 1 takes the hits the linked part queues
 * (destructible_hit_get), one every 25 frames, takes the damage off the health (pVar +0x14,
 * maximum +0x10), bursts effects at 60 % and 30 % and at 0 starts the break
 * (`unit_send_timer_message` and `linked_pair_trigger_ready`). After the break timer it plays the
 * level's break sound, throws debris from the part's bangles (`moby_burst_debris`), shakes the
 * screen, swaps in the broken collision and removes the part.
 * @param moby the machine.
 */
void destructible_update(struct Moby *moby) {
    B8_0041C778 mask_a;
    B8_0041C778 range_b;
    DestructibleUpdateView speed_b;
    f32 pos[4] __attribute__((aligned(16)));
    s32 n1;
    s32 n2;
    DestructibleUpdateDestructibleVars *machine_vars = moby->pvar;
    struct Moby *part;
    DestructibleHit *hit_block;
    s32 dead;
    s32 sound;
    f32 old;
    f32 low;
    f32 mid;

    if (moby->state == 0) {
        machine_vars->delay = 0;
        machine_vars->index = -1;
        moby->state = 1;
        moby->update_dist = 255;
        moby->draw_dist = 255;
        if (machine_vars->other >= 0) {
            struct Moby *initOther;

            initOther = &moby_array_0041C778[machine_vars->other];
            initOther->draw_dist = 255;
            initOther->mode_flags |= 0x4041;
            tie_show_nearest(initOther, machine_vars->otherArg);
        }
        moby->collision = 0;
        moby->mode_flags |= 0x41;
        tie_hide_nearest(moby, machine_vars->ownArg);
        machine_vars->max = machine_vars->health;
    }
    if (moby->state == 1) {
        if (machine_vars->index == -1) {
            dead = 0;
            if (machine_vars->other >= 0) {
                part = &moby_array[machine_vars->other];
                hit_block = destructible_hit_get(part);
                if (machine_vars->delay > 0) {
                    machine_vars->delay--;
                }
                if (hit_block && machine_vars->delay == 0) {
                    machine_vars->delay = 25;
                    if (!mem_equal(zero_vector, hit_block, 16)) {
                        if (hit_block->damage >= 8.0f) {
                            destructible_burst_effects(moby);
                        }
                        smoke_plume_emit(hit_block, 20, 0x80555E6A, 1.0f);
                    }
                    old = machine_vars->health;
                    mid = machine_vars->max * 0.6f;
                    low = machine_vars->max * 0.3f;
                    machine_vars->health = old - hit_block->damage;
                    if (old > mid && machine_vars->health <= mid) {
                        linked_pair_trigger_ready(moby, 500);
                    }
                    if (old > low && machine_vars->health <= low) {
                        linked_pair_trigger_ready(moby, 500);
                    }
                    if (machine_vars->health <= 0.0f) {
                        machine_vars->health = 0.0f;
                        dead = 1;
                    }
                }
                part->hit = 255;
            }
            if (dead) {
                unit_send_timer_message(moby, 250);
                linked_pair_trigger_ready(moby, 500);
                linked_pair_trigger_ready(moby, 1000);
            }
        }
        if (machine_vars->index >= 0 && machine_vars->index < net_time[0] && machine_vars->other >= 0) {
            part = &moby_array_0041C778[machine_vars->other];
            if (point_in_view(((f32 *)&moby->position), 64.0f)) {
                mask_a = destructible_debris_life_range[0];
                range_b = destructible_debris_size_range[0];
                speed_b = destructible_debris_speed_range;
                moby_burst_debris(part, &speed_b, &range_b, &mask_a, 65535, -1, -1, 1, 65535, 255, 0);
                moby_bangle_sphere(part, 0, pos);
                debris_and_smoke_burst(pos, 5, 1.0f, 6.0f, 12.0f);
                smoke_plume_emit(pos, 20, 0x80555E6A, 1.5f);
                moby_class_bangles(moby, &n1, &n2);
                if (n2 >= 2) {
                    moby_bangle_sphere(part, 1, pos);
                    smoke_plume_emit(pos, 25, 0x80555E6A, 2.0f);
                }
                if (n2 >= 5) {
                    moby_bangle_sphere(part, 4, pos);
                    debris_and_smoke_burst(pos, 5, 1.0f, 8.0f, 12.0f);
                    smoke_plume_emit(pos, 20, 0x80555E6A, 1.5f);
                }
                if (n2 >= 8) {
                    moby_bangle_sphere(part, 7, pos);
                    debris_and_smoke_burst(pos, 5, 1.0f, 6.0f, 12.0f);
                    smoke_plume_emit(pos, 20, 0x80555E6A, 1.5f);
                }
                camera_shake_record_l41.scale = 0.15f;
                camera_shake_record_l41.duration = 50;
                camera_shake_record_l41.timer = 0;
            }
            sound = -1;
            switch (mp_current_level) {
            case 41:
            case 51:
                sound = 19;
                break;
            case 42:
            case 52:
                sound = 18;
                break;
            case 45:
            case 55:
                sound = 17;
                break;
            }
            if (sound != -1) {
                ambient_sound_start(sound, 0, moby, 0);
            }
            moby->state = 2;
            tie_show_nearest(moby, machine_vars->ownArg);
            if (machine_vars->other >= 0) {
                tie_hide_nearest(&moby_array_0041C778[machine_vars->other], machine_vars->otherArg);
            }
            *(void **)&moby->collision = ((DestructibleClass *)moby->pclass)->collision;
            moby_remove(part);
        }
    }
}
/* localdecomp:end func_L41_0041C778 */

LINKER_REMNANT("asm/levels", func_L41_0041CCE0);
