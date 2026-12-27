#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/annihilation_nation_records.h"

/* NTSC-U version of `arena_spectator_update`. Constants changed from PAL to NTSC-U: 8 -> 10. */
/* localdecomp:start func_L07_00326DD0 */
extern float D_L07_001DCA48;
__asm__(".extern D_L07_001DCA48, 4");
extern float D_L07_001DCA4C;
__asm__(".extern D_L07_001DCA4C, 4");
extern float D_L07_001DCA50;
__asm__(".extern D_L07_001DCA50, 4");
extern s32 arena_spectator_wave_period_us;
__asm__(".extern D_L07_001DCA54, 4");
extern float arena_spectator_wave_half_width_us;
__asm__(".extern D_L07_001DCA58, 4");
extern s32 D_L07_001DEF40_00326DD0;
__asm__(".extern D_L07_001DEF40_00326DD0, 16");
extern s32 moby_state_entered(struct ArenaSpectatorRecord *);
extern s32 func_00382468(s32);
extern void moby_anim_blend_us(struct ArenaSpectatorRecord *, s32, s32, s32);
extern void moby_set_state(struct ArenaSpectatorRecord *, s32, s32);
extern float vec3_scale_in_place_us(float, float);
extern float angle_between_us(float, float);
extern float angle_add_us(float, float);

/* Steps a wandering moby: in states 1 and 2 it picks a random walk anim and switches state after
 * random chances based on distances, and in state 3 it turns toward a rotating heading around a
 * fixed point, playing anim 4 when aligned. */
void arena_spectator_update_us(struct ArenaSpectatorRecord *obj) {
    float v[4];
    float angle, heading, y;
    s32 anim;
    u8 prev;
    float k = 2.5f;

    switch (obj->state) {
    case 1:
        if (moby_state_entered(obj) != 0) {
            prev = obj->cur_seq;
            if (prev != func_00382468(2)) {
                anim = func_00382468(2);
                moby_anim_blend_us(obj, anim, 0, 10);
            }
        }
        if (D_L07_001DCA50 < k && func_00382468(60) == 0) {
            moby_set_state(obj, 2, -1);
        } else if (k < D_L07_001DCA48 && func_00382468(60) == 0) {
            moby_set_state(obj, 3, -1);
        }
        break;
    case 2:
        if (moby_state_entered(obj) != 0) {
            prev = obj->cur_seq;
            if (prev != func_00382468(2) + 2) {
                anim = func_00382468(2);
                moby_anim_blend_us(obj, anim + 2, 0, 10);
            }
        } else if (k < D_L07_001DCA4C && func_00382468(60) == 0) {
            moby_set_state(obj, 1, -1);
        }
        break;
    case 3:
        v[3] = 1.0f;
        v[0] = 500.0f;
        v[1] = 600.0f;
        v[2] = 500.0f;
        angle = ((float)(D_L07_001DEF40_00326DD0 % arena_spectator_wave_period_us) * -6.2831855f) / (float)arena_spectator_wave_period_us + 3.1415927f;
        heading = vec3_scale_in_place_us(obj->unk_10 - v[0], obj->unk_14 - v[1]);
        if (angle_between_us(heading, angle) < arena_spectator_wave_half_width_us
            || angle_between_us(heading, angle_add_us(angle, 3.1415927f)) < arena_spectator_wave_half_width_us) {
            if (obj->cur_seq != 4) {
                moby_anim_blend_us(obj, 4, 0, 10);
            }
        } else if (obj->anim_flags & 2) {
            prev = obj->cur_seq;
            if (prev != func_00382468(2)) {
                anim = func_00382468(2);
                moby_anim_blend_us(obj, anim, 0, 10);
            }
        }
        if (D_L07_001DCA4C < k && func_00382468(60) == 0) {
            moby_set_state(obj, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L07_00326DD0 */
