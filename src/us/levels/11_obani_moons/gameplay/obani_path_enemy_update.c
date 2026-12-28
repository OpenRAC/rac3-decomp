#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/moby.h"

#include "vu0.h"
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L11_003A75F8 */
extern u8 *D_L11_0021CB80_003A75F8[];

extern s32 obani_path_enemy_common_update(struct Moby *);
extern void obani_path_enemy_die(struct Moby *);
extern void obani_path_enemy_tick_timers(void *);
extern void func_L01_0032FE90_003A75F8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32);
extern void moby_remove_us(struct Moby *);
extern s32 moby_substate_entered(struct Moby *);
extern s32 rand_int_us(s32, s32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern s32 timer_tick_short_us(void *);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern s32 enemy_knockback_update(struct Moby *, u8 *);
extern void death_list_add(struct Moby *, s32, s32);
extern s32 moby_state_entered(struct Moby *);
extern f32 vec_distance_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);

/* Update of an enemy that follows a path. It dies with an explosion at zero health; otherwise it
   runs its alert states, walks towards the nearest path point and advances along the path. */
void obani_path_enemy_update_us(struct Moby *a0)
{
    struct ObaniPathEnemyVars *v = a0->pvar;
    vu0_v4 d;
    u8 *e;
    u8 *p;
    f32 best;
    s32 i;
    s32 r;

    if (obani_path_enemy_common_update(a0) != 0) {
        moby_remove_us(a0);
        return;
    }
    if (v->damage.health <= 0.0f) {
        obani_path_enemy_die(a0);
        func_L01_0032FE90_003A75F8(&a0->position, 1, 0x28, 0x28, 0x28, 0x28, 0x41, 0, 3.0f, 0.0f, 0.0f, 2.0f,
                          0, 1, 1, 1, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove_us(a0);
        return;
    }
    switch (a0->behavior) {
    case 0:
        if (moby_substate_entered(a0) != 0) {
            v->react_delay = rand_int_us(0, 0x1E);
        }
        vec_rotate_axis_us(&a0->matrix[1], &a0->matrix[1], &a0->matrix[2], DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
        vec_rotate_axis_us(a0->matrix, a0->matrix, &a0->matrix[2], DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
        if (v->target_info.valid == 1) {
            if (timer_tick_short_us(&v->react_delay) != 0) {
                break;
            }
        }
        if (v->alerted == 0) {
            break;
        }
        if (timer_tick_short_us(&v->react_delay) == 0) {
            break;
        }
        v->alerted = 0;
        if (v->give_up_timer < 300) {
            v->give_up_timer = rand_int_us(0x1E0, 0x258);
        }
        break;
    case 1:
        if (v->target_info.valid == 1) {
            moby_set_state(a0, 3, 2);
        } else if (v->give_up_timer == 0) {
            moby_set_state(a0, 1, 0);
        }
        break;
    case 2:
        if (a0->prev_seq == 2) {
            if (a0->state != 4 && a0->cur_seq != 3) {
                moby_anim_blend_us(a0, 3, 0, 3);
            }
        }
        if (a0->prev_seq == 3 && (a0->anim_flags & 2) != 0 && a0->cur_seq != 0) {
            moby_anim_blend_us(a0, 0, 0, 2);
        }
        if (v->target_info.valid != 1) {
            moby_substate_entered(a0);
        }
        break;
    case 3:
        r = enemy_knockback_update(a0, &v->reaction);
        if (r & 1) {
            obani_path_enemy_die(a0);
            death_list_add(a0, 0, 0);
            return;
        }
        if (r & 2) {
            if (v->target_info.valid == 1) {
                moby_set_state(a0, 3, 2);
            } else {
                moby_set_state(a0, 2, 1);
                v->give_up_timer = rand_int_us(0x244, 0x258);
            }
        }
        break;
    }
    switch (a0->state) {
    case 1:
        break;
    case 2:
        break;
    case 3:
        if (moby_state_entered(a0) != 0 && a0->prev_state != 4) {
            e = D_L11_0021CB80_003A75F8[v->map_path_index];
            best = 1.0e9f;
            for (i = 0; i < *(s32 *)e - 1; i++) {
                if (vec_distance_us(&a0->position, e + 0x10 + i * 0x10) < best) {
                    best = vec_distance_us(&a0->position, e + 0x10 + i * 0x10);
                    v->counter = i;
                }
            }
        }
        if (v->map_path_index != -1) {
            p = D_L11_0021CB80_003A75F8[v->map_path_index];
            vec_sub_ba(&d, p + 0x10 + v->counter * 0x10, &a0->position);
            vec_set_length_us(&d, &d, v->map_path_index * NTSC_FRAME_TIME);
            if (vec_distance_us(&a0->position, p + 0x10 + v->counter * 0x10) < 1.0f) {
                v->counter += 1;
                if (v->counter >= *(s32 *)p) {
                    v->counter = 0;
                }
            }
        }
        if (a0->state_time >= 0xF1) {
            moby_set_state(a0, 4, -1);
            if (a0->cur_seq != 1) {
                moby_anim_blend_us(a0, 1, 0, 10);
            }
        }
        break;
    case 4:
        if (a0->prev_seq == 1 && (a0->anim_flags & 2) != 0 && a0->cur_seq != 2) {
            moby_anim_blend_us(a0, 2, 0, 3);
        }
        vec_rotate_axis_us(&a0->matrix[1], &a0->matrix[1], &a0->matrix[2], DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
        vec_rotate_axis_us(a0->matrix, a0->matrix, &a0->matrix[2], DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
        if (a0->state_time >= 0x3D) {
            moby_set_state(a0, 3, -1);
        }
        break;
    case 5:
        break;
    }
    obani_path_enemy_tick_timers(a0);
}
/* localdecomp:end func_L11_003A75F8 */
