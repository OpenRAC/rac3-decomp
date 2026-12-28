#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L09_003E7100 */
#include "vu0.h"

extern u8 *moby_array_base_tyhrranosis_us;
extern void collapsing_platform_take_damage(u8 *);
extern void collapsing_platform_trigger_us(void *, s32);
extern void moby_set_state(s32, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 timer_tick_us(void *);
extern void vec_random_direction_length(void *, f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void moby_remove_us(void *);


/* Update for a collapsing platform. After a delay it sets off up to four neighbouring pieces
   (each with 8 frames less delay), shakes for 90 frames, then drops while tilting and is removed
   after 200 frames. A linked moby is carried along. */
void collapsing_l09_platform_update_us(struct Moby *a0) {
    struct CollapsingPlatformVars *st;
    vu0_v4 tmp;
    u8 *m;

    st = a0->pvar;
    collapsing_platform_take_damage(a0);
    switch (a0->state) {
    case 0:
        a0->draw_dist = 200;
        a0->update_dist = 200;
        a0->collision = a0->pclass->collision;
        st->delay = 0x96;
        moby_set_state((s32)a0, 1, -1);
        break;
    case 2:
        if (moby_state_entered(a0)) {
            st->timer = st->delay;
        }
        if (timer_tick_us(&st->timer)) {
            moby_set_state((s32)a0, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(a0)) {
            s32 i;
            for (i = 0; i < 4; i++) {
                s32 h = ((s32 *)st->unk_40)[i];
                if (h != -1) {
                    collapsing_platform_trigger_us(moby_array_base_tyhrranosis_us + (h << 8), st->delay - 10);
                }
            }
            if (st->moby_index != -1) {
                struct Moby *e = (struct Moby *)(moby_array_base_tyhrranosis_us + (st->moby_index << 8));
                struct Moby *e2 = (struct Moby *)(moby_array_base_tyhrranosis_us + (**(s32 **)&e->pvar << 8));
                *(s32 *)&((struct SoundSlot *)e2->pvar)->owner = 8;
            }
            st->timer = 0x5A;
        }
        if (timer_tick_us(&st->timer)) {
            moby_set_state((s32)a0, 4, -1);
            break;
        }
        if (st->unk_66 != 0) {
            st->position = a0->position;
            vec_random_direction_length(&tmp, 0.0f, 0.1f);
            vec_add_ab(&a0->position, &a0->position, &tmp);
            if (st->moby_index != -1) {
                m = moby_array_base_tyhrranosis_us + (st->moby_index << 8);
                vec_add_ba(m + 0x10, m + 0x10, &tmp);
            }
            st->unk_66 = 0;
        } else {
            vec_sub_ab(&tmp, &st->position, &a0->position);
            a0->position = st->position;
            if (st->moby_index != -1) {
                m = moby_array_base_tyhrranosis_us + (st->moby_index << 8);
                vec_add_ba(m + 0x10, m + 0x10, &tmp);
            }
            st->unk_66 = 1;
        }
        break;
    case 4:
        if (moby_state_entered(a0)) {
            vec_sub_ab(&tmp, &st->position, &a0->position);
            a0->position = st->position;
            if (st->moby_index != -1) {
                u8 *o = moby_array_base_tyhrranosis_us + (st->moby_index << 8);
                vec_add_ba(o + 0x10, o + 0x10, &tmp);
            }
            st->unk_66 = 1;
            st->angle = rand_range_signed_us(0.1f, 0.5f) * DEG_TO_RAD(1.0f);
            st->angle2 = rand_range_signed_us(0.1f, 0.5f) * DEG_TO_RAD(1.0f);
            st->timer = 240;
        }
        {
            f32 lim = -0.16333334147930145f;
            st->fall_speed = st->fall_speed + -0.0027222223579883575f;
            if (lim < st->fall_speed) {
                st->fall_speed = lim;
            }
        }
        a0->position.z = a0->position.z + st->fall_speed;
        a0->rotation.x = angle_add_us(a0->rotation.x, st->angle);
        a0->rotation.y = angle_add_us(a0->rotation.y, st->angle2);
        if (st->moby_index != -1) {
            u8 *o = moby_array_base_tyhrranosis_us + (st->moby_index << 8);
            ((CollapsingL09PlatformUpdateData *)o)->unk_18 = ((CollapsingL09PlatformUpdateData *)o)->unk_18 + st->fall_speed;
        }
        if (timer_tick_us(&st->timer)) {
            moby_remove_us(a0);
        }
        break;
    }
}
/* localdecomp:end func_L09_003E7100 */
