#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"


/* localdecomp:start func_L07_003BEE80 */
#include "vu0.h"


extern struct Hero hero;
extern void *sphere_hit_mobys[];
extern vu0_v4 homing_shot_up_vector __attribute__((section(".sdata")));

extern void arena_homing_shot_move_chain(struct Moby *, u8 *);
extern f32 angle_add(f32, f32);
extern s32 moby_state_entered(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void arena_homing_shot_animate(struct Moby *);
extern void arena_homing_shot_turn_toward(struct Moby *, u8 *, f32, void *);
extern s32 timer_tick_short(void *);
extern void arena_homing_shot_show_chain(void *);
extern f32 vec_distance_xy(void *, void *);
extern void class_sounds_stop(s32, void *);
extern void arena_homing_shot_remove_chain(void *);
extern void arena_homing_shot_emit_effects(void *);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 ball_damage_pushed(void *, void *, s32, s32, f32, f32, f32, s32, s32);
extern s32 sound_stream_queue_add(s32, s32, s32, s32);
extern s32 rand_below(s32);
extern void moby_set_triggered(void *, s32);

/* Update of the head of a homing shot chain: state 1 turns toward the target before launch;
   state 2 flies forward, homes, damages what it touches and is removed after a time or far from
   its owner. */
void arena_homing_shot_update(struct Moby *moby) {
    vu0_v4 step;
    struct ArenaHomingShotVars *vars = moby->pvar;
    struct Moby *owner;
    void **objects;
    s32 count;

    if (vars->unk_0E) return;
    arena_homing_shot_move_chain(moby, &vars->segment->bsphere);
    moby->rotation.y = angle_add(moby->rotation.y, 0.25132742f);
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby)) moby_play_sound(0, 4, moby);
        arena_homing_shot_animate(moby);
        arena_homing_shot_turn_toward(moby, vars->target, 0.0052359882f, 0);
        if (timer_tick_short(&vars->timer)) {
            moby->state = 2;
            vars->timer = 250;
            if (&vars->segment->bsphere) arena_homing_shot_show_chain(&vars->segment->bsphere);
        }
        break;
    case 2:
        if (timer_tick_short(&vars->timer) || vec_distance_xy(&moby->position, &moby->parent->position) > 100.0f) {
            class_sounds_stop(0, moby);
            arena_homing_shot_remove_chain(moby);
        } else {
            arena_homing_shot_emit_effects(moby);
            arena_homing_shot_animate(moby);
            vars->unk_08 += 0.120000005f;
            if (vars->unk_08 > 0.6f) vars->unk_08 = 0.6f;
            vec3_cross(&step, &homing_shot_up_vector, &moby->matrix[1]);
            vec_set_length(&step, &step, vars->unk_08);
            vec_add_ba(&moby->position, &moby->position, &step);
            arena_homing_shot_turn_toward(moby, vars->target, 0.020943953f, &step);
            count = ball_damage_pushed(moby, &moby->position, 1, 0, 1.0f, (f32)vars->push_strength, 1.0f, 1, 9);
            if (count > 0) {
                s32 remaining;
                objects = sphere_hit_mobys;
                remaining = count;
                do {
                    if (*objects == hero.body_moby) {
                        moby_play_sound(1, 0, moby);
                        owner = moby->parent;
                        if (owner && owner->oclass == 0x1A18) {
                            struct ArenaHomingShot2Vars *child = owner->pvar;
                            if (child->unk_66E == 0) {
                                sound_stream_queue_add(25, moby, 0, 100);
                                child->unk_66E = rand_below(125) + 250;
                            }
                            moby_set_triggered(moby->parent, 1);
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
/* localdecomp:end func_L07_003BEE80 */
