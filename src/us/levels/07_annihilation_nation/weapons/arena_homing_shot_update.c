#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003BD538 */
#include "vu0.h"


extern struct Hero hero_us;
extern void *D_L07_001ECC80_003BD538[];
extern vu0_v4 world_up_vector_l07_us __attribute__((section(".sdata")));

extern void func_L07_003BD9D0_003BD538(struct Moby *, u8 *);
extern f32 angle_add_us(f32, f32);
extern s32 moby_state_entered(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void arena_homing_shot_animate_us(struct Moby *);
extern void arena_homing_shot_turn_toward(struct Moby *, u8 *, f32, void *);
extern s32 timer_tick_short_us(void *);
extern void arena_homing_shot_show_chain(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void class_sounds_stop(s32, void *);
extern void arena_homing_shot_remove_chain(void *);
extern void arena_homing_shot_emit_effects_us(void *);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 ball_damage_pushed(void *, void *, s32, s32, f32, f32, f32, s32, s32);
extern s32 sound_stream_queue_add(s32, s32, s32, s32);
extern s32 rand_below_us(s32);
extern void moby_set_triggered(void *, s32);

/* Update of the head of a homing shot chain: state 1 turns toward the target before launch; state
   2 flies forward, homes, damages what it touches and is removed after a time or far from its
   owner. */
void arena_homing_shot_update_us(struct Moby *obj) {
    vu0_v4 direction;
    struct ArenaHomingShotVars *d = obj->pvar;
    struct Moby *target;
    void **objects;
    s32 count;

    if (d->unk_0E) return;
    func_L07_003BD9D0_003BD538(obj, &d->segment->bsphere);
    obj->rotation.y = angle_add_us(obj->rotation.y, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    switch (obj->state) {
    case 1:
        if (moby_state_entered(obj)) moby_play_sound_us(0, 4, obj);
        arena_homing_shot_animate_us(obj);
        arena_homing_shot_turn_toward(obj, d->target, DEG_TO_RAD(15.0f) * NTSC_FRAME_TIME, 0);
        if (timer_tick_short_us(&d->timer)) {
            obj->state = 2;
            d->timer = 300;
            if (&d->segment->bsphere) arena_homing_shot_show_chain(&d->segment->bsphere);
        }
        break;
    case 2:
        if (timer_tick_short_us(&d->timer) || vec_distance_xy_us(&obj->position, &obj->parent->position) > 100.0f) {
            class_sounds_stop(0, obj);
            arena_homing_shot_remove_chain(obj);
        } else {
            arena_homing_shot_emit_effects_us(obj);
            arena_homing_shot_animate_us(obj);
            d->unk_08 += 0.083333336f;
            if (d->unk_08 > 0.5f) d->unk_08 = 0.5f;
            vec3_cross_us(&direction, &world_up_vector_l07_us, &obj->matrix[1]);
            vec_set_length_us(&direction, &direction, d->unk_08);
            vec_add_ba(&obj->position, &obj->position, &direction);
            arena_homing_shot_turn_toward(obj, d->target, DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME, &direction);
            count = ball_damage_pushed(obj, &obj->position, 1, 0, 1.0f, (f32)d->push_strength, 1.0f, 1, 9);
            if (count > 0) {
                s32 remaining;
                objects = D_L07_001ECC80_003BD538;
                remaining = count;
                do {
                    if (*objects == hero_us.body_moby) {
                        moby_play_sound_us(1, 0, obj);
                        target = obj->parent;
                        if (target && target->oclass == 0x1A18) {
                            struct ArenaHomingShot2Vars *child = target->pvar;
                            if (child->unk_66E == 0) {
                                sound_stream_queue_add(25, obj, 0, 120);
                                child->unk_66E = rand_below_us(150) + 300;
                            }
                            moby_set_triggered(obj->parent, 1);
                        }
                    }
                    remaining--;
                    objects++;
                } while (remaining);
            }
        }
        break;
    }
}
/* localdecomp:end func_L07_003BD538 */
