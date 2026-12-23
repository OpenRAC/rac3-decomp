#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L07_003BEE80 */
#include "vu0.h"

typedef struct {
    u8 pad_0[0x25C0];
    void *moby; /* 0x25C0 */
} S_003BEE80_HERO;

extern S_003BEE80_HERO hero;
extern void *sphere_hit_mobys[];
extern vu0_v4 homing_shot_up_vector __attribute__((section(".sdata")));

extern void arena_homing_shot_move_chain(u8 *, u8 *);
extern f32 angle_add(f32, f32);
extern s32 moby_state_entered(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void arena_homing_shot_animate(u8 *);
extern void arena_homing_shot_turn_toward(u8 *, u8 *, f32, void *);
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
void arena_homing_shot_update(u8 *moby) {
    vu0_v4 step;
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *owner;
    void **objects;
    s32 count;

    if (vars[0xE]) return;
    arena_homing_shot_move_chain(moby, *(u8 **)vars);
    *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), 0.25132742f);
    switch (moby[0x20]) {
    case 1:
        if (moby_state_entered(moby)) moby_play_sound(0, 4, moby);
        arena_homing_shot_animate(moby);
        arena_homing_shot_turn_toward(moby, *(u8 **)(vars + 4), 0.0052359882f, 0);
        if (timer_tick_short(vars + 0xC)) {
            moby[0x20] = 2;
            *(s16 *)(vars + 0xC) = 250;
            if (*(u8 **)vars) arena_homing_shot_show_chain(*(u8 **)vars);
        }
        break;
    case 2:
        if (timer_tick_short(vars + 0xC) || vec_distance_xy(moby + 0x10, *(u8 **)(moby + 0xB8) + 0x10) > 100.0f) {
            class_sounds_stop(0, moby);
            arena_homing_shot_remove_chain(moby);
        } else {
            arena_homing_shot_emit_effects(moby);
            arena_homing_shot_animate(moby);
            *(f32 *)(vars + 8) += 0.120000005f;
            if (*(f32 *)(vars + 8) > 0.6f) *(f32 *)(vars + 8) = 0.6f;
            vec3_cross(&step, &homing_shot_up_vector, moby + 0xD0);
            vec_set_length(&step, &step, *(f32 *)(vars + 8));
            vec_add_ba(moby + 0x10, moby + 0x10, &step);
            arena_homing_shot_turn_toward(moby, *(u8 **)(vars + 4), 0.020943953f, &step);
            count = ball_damage_pushed(moby, moby + 0x10, 1, 0, 1.0f, (f32)vars[0xF], 1.0f, 1, 9);
            if (count > 0) {
                s32 remaining;
                objects = sphere_hit_mobys;
                remaining = count;
                do {
                    if (*objects == hero.moby) {
                        moby_play_sound(1, 0, moby);
                        owner = *(u8 **)(moby + 0xB8);
                        if (owner && *(s16 *)(owner + 0xAA) == 0x1A18) {
                            u8 *child = *(u8 **)(owner + 0x68);
                            if (*(s16 *)(child + 0x66E) == 0) {
                                sound_stream_queue_add(25, (s32)moby, 0, 100);
                                *(s16 *)(child + 0x66E) = rand_below(125) + 250;
                            }
                            moby_set_triggered(*(u8 **)(moby + 0xB8), 1);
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
