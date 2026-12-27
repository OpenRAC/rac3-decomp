#include "common.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L09_003E8DF8 */
#include "vu0.h"

extern u8 *moby_array;
extern void collapsing_platform_take_damage(u8 *);
extern void collapsing_platform_trigger(void *, s32);
extern void moby_set_state(s32, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 timer_tick(void *);
extern void vec_random_direction_length(void *, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern void moby_remove(void *);


/* Update for a collapsing platform. After a delay it sets off up to four neighbouring pieces
   (each with 8 frames less delay), shakes for 75 frames, then drops while tilting and is removed
   after 200 frames. A linked moby is carried along. */
void collapsing_l09_platform_update(struct Moby *moby) {
    struct CollapsingPlatformVars *pvars;
    vu0_v4 offset;
    u8 *carried;

    pvars = moby->pvar;
    collapsing_platform_take_damage(moby);
    switch (moby->state) {
    case 0:
        moby->draw_dist = 200;
        moby->update_dist = 200;
        moby->collision = moby->pclass->collision;
        pvars->delay = 0x7D;
        moby_set_state((s32)moby, 1, -1);
        break;
    case 2:
        if (moby_state_entered(moby)) {
            pvars->timer = pvars->delay;
        }
        if (timer_tick(&pvars->timer)) {
            moby_set_state((s32)moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            s32 i;
            for (i = 0; i < 4; i++) {
                s32 neighbour_index = ((s32 *)pvars->unk_40)[i];
                if (neighbour_index != -1) {
                    collapsing_platform_trigger(moby_array + (neighbour_index << 8), pvars->delay - 8);
                }
            }
            if (pvars->moby_index != -1) {
                struct Moby *e = (struct Moby *)(moby_array + (pvars->moby_index << 8));
                struct Moby *e2 = (struct Moby *)(moby_array + (**(s32 **)&e->pvar << 8));
                *(s32 *)&((struct SoundSlot *)e2->pvar)->owner = 8;
            }
            pvars->timer = 0x4B;
        }
        if (timer_tick(&pvars->timer)) {
            moby_set_state((s32)moby, 4, -1);
            break;
        }
        if (pvars->unk_66 != 0) {
            pvars->position = moby->position;
            vec_random_direction_length(&offset, 0.0f, 0.1f);
            vec_add_ab(&moby->position, &moby->position, &offset);
            if (pvars->moby_index != -1) {
                carried = moby_array + (pvars->moby_index << 8);
                vec_add_ba(carried + 0x10, carried + 0x10, &offset);
            }
            pvars->unk_66 = 0;
        } else {
            vec_sub_ab(&offset, &pvars->position, &moby->position);
            moby->position = pvars->position;
            if (pvars->moby_index != -1) {
                carried = moby_array + (pvars->moby_index << 8);
                vec_add_ba(carried + 0x10, carried + 0x10, &offset);
            }
            pvars->unk_66 = 1;
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            vec_sub_ab(&offset, &pvars->position, &moby->position);
            moby->position = pvars->position;
            if (pvars->moby_index != -1) {
                u8 *o = moby_array + (pvars->moby_index << 8);
                vec_add_ba(o + 0x10, o + 0x10, &offset);
            }
            pvars->unk_66 = 1;
            pvars->angle = rand_range_signed(0.1f, 0.5f) * 0.017453292f;
            pvars->angle2 = rand_range_signed(0.1f, 0.5f) * 0.017453292f;
            pvars->timer = 200;
        }
        {
            /* The test below sets the vertical speed to this on the first frame, so the piece
               falls at a constant rate. */
            f32 fall_speed = -0.19600002f;
            pvars->fall_speed = pvars->fall_speed + -0.00392f;
            if (fall_speed < pvars->fall_speed) {
                pvars->fall_speed = fall_speed;
            }
        }
        moby->position.z = moby->position.z + pvars->fall_speed;
        moby->rotation.x = angle_add(moby->rotation.x, pvars->angle);
        moby->rotation.y = angle_add(moby->rotation.y, pvars->angle2);
        if (pvars->moby_index != -1) {
            u8 *o = moby_array + (pvars->moby_index << 8);
            ((CollapsingL09PlatformUpdateData *)o)->unk_18 = ((CollapsingL09PlatformUpdateData *)o)->unk_18 + pvars->fall_speed;
        }
        if (timer_tick(&pvars->timer)) {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L09_003E8DF8 */
