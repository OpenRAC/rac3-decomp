#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `sliding_segments_switch_update`: 60 frames for 50, speed 1/15 for 0.08,
 * timeout 121 for 101.
 */
/* localdecomp:start func_L19_003B86C0 */
#include "vu0.h"

extern u8 hero_position_us[];
extern s32 frame_counter_thran_us;
extern s32 moby_group_total_thran_us;
extern u8 *moby_array_base_thran_us;
__asm__(".extern D_L19_001DF71C, 16");
extern u8 *moby_groups_thran_us[];
extern void moby_set_state(void *, s32, s32);
extern s32 rand_below_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_spark_burst_us(void *, void *, void *, void *, void *, s32, s32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void sliding_segments_extend(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_remove_us(void *);


/* Update of a breakable switch. It pulses its color and throws sparks until hit, then bursts,
   extends the sliding segments and sets a flag on the other mobys in its group, hides, and is
   removed after 121 frames. */
void sliding_segments_switch_update_us(struct Moby *o) {
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    u16 *lst;
    struct Moby *obj;
    s32 cnt;
    s32 col;
    u16 t;
    u8 st;

    st = o->state;
    if (st == 0) {
        o->mode_flags |= 0x10;
        moby_set_state(o, 1, -1);
    } else if (st == 1) {
        if (o->in_view != 0 && rand_below_us(0x3C) == 0) {
            moby_play_sound_us(0, 0, o);
            *(vu0_q *)&v30 = 0;
            *(vu0_q *)&v10 = 0;
            *(vu0_q *)&v20 = 0;
            *(vu0_q *)&v40 = 0;
            v10.y = -0.4f;
            v10.z = 11.44f;
            v20.z = 15.67f;
            v30.x = -2.0f;
            v30.y = -3.5f;
            v10.w = 1.0f;
            v20.y = -0.5f;
            v20.w = 1.0f;
            v30.z = 2.0f;
            v30.w = 1.0f;
            v40.x = 2.0f;
            v40.y = -0.5f;
            v40.w = 1.0f;
            moby_spark_burst_us(o, &v10, &v20, &v30, &v40, 5, 0);
        }
        cnt = frame_counter_thran_us;
        col = colour_lerp_us(0xA0000080, 0x40000040, fast_sin_us((f32)(cnt % 60) / 60.0f * 6.2831855f - 3.1415927f) * 0.5f + 0.5f);
        o->glow_color = col;
        if (damage_queue_get(o, -1, 0) != 0) {
            moby_set_state(o, 2, -1);
        }
    } else if (st == 2) {
        if (moby_state_entered(o) != 0) {
            moby_play_sound_us(1, 0, o);
            t = o->mode_flags & 0xFFEF;
            *(vu0_q *)&v30 = 0;
            *(vu0_q *)&v40 = 0;
            *(vu0_q *)&v10 = 0;
            *(vu0_q *)&v20 = 0;
            o->mode_flags = t;
            v10.y = -0.4f;
            v10.z = 11.44f;
            v20.z = 15.67f;
            v30.x = -4.0f;
            v30.y = -7.0f;
            v10.w = 1.0f;
            v20.y = -0.5f;
            v20.w = 1.0f;
            v30.z = 4.0f;
            v30.w = 1.0f;
            v40.x = 4.0f;
            v40.y = -0.5f;
            v40.z = -1.0f;
            v40.w = 1.0f;
            moby_spark_burst_us(o, &v10, &v20, &v30, &v40, 0x28, 0);
            if (o->group != 0xFF) {
                lst = (u16 *)moby_groups_thran_us[o->group];
                while (o->group != 0xFF && moby_group_total_thran_us >= o->group && lst != 0 && (((s16 *)lst)[-1] >= 0 || lst == (u16 *)moby_groups_thran_us[o->group])) {
                    obj = moby_array_base_thran_us + ((*lst & 0x7FFF) << 8);
                    if (obj == 0) {
                        break;
                    }
                    if (obj->oclass == 0x1A8E) {
                        sliding_segments_extend(obj);
                        lst++;
                    } else {
                        lst++;
                        if (obj->oclass == 0x1A77) {
                            ((SlidingSegmentsSwitchUpdateVars *)obj->pvar)->unk_0C = 1;
                        }
                    }
                }
            }
            vec_sub_ba(&v10, &o->position, hero_position_us);
            vec_set_length_us(&v10, &v10, 0.06666667f);
            crate_debris_spawn_us(o, 0xFF, &v10, 1.0f, 2.0f, 0.5f, 1.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            o->mode_flags |= 0x41;
            o->collision = 0;
        }
        if (o->state_time >= 0x79) {
            moby_remove_us(o);
            return;
        }
    }
    o->state_time = o->state_time + 1;
}
/* localdecomp:end func_L19_003B86C0 */
