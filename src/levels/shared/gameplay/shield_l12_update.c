#include "common.h"
#include "names/levels/data_12.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/shield_l12_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L12_003E5CA8 */


extern s32 shield_init_003E5CA8(u8 *, void *);
extern void shield_l12_remove(u8 *m, s32 b);
extern void shield_l12_draw(void *);
extern s32 moby_is_triggered(void *);
extern void moby_set_state(void *, s32, s32);
extern void draw_callback_add(void *, void *);
extern void moby_update_bounds(void *);
extern struct Obj_003E6790 *moby_array;
__asm__(".extern D_L12_001DFD1C, 16");
extern struct Moby *moby_array_003E5CA8;
__asm__(".extern D_L12_001DFD1C_003E5CA8, 4");
extern f32 shield_l12_grow_speed;
__asm__(".extern D_L12_001DF2E0, 4");
extern f32 shield_l12_shrink_speed;
__asm__(".extern D_L12_001DF2E4, 4");
extern f32 shield_l12_solid_grow_threshold;
__asm__(".extern D_L12_001DF2E8, 4");
extern f32 shield_l12_solid_shrink_threshold;
__asm__(".extern D_L12_001DF2EC, 4");

/* Update of the shield (class 0x1E6F). It grows when switched on, stays up until its off switch
   says otherwise, then shrinks; it is solid only while large enough. */
void shield_l12_update(struct Moby *moby) {
    struct Shield2Vars *pvars = moby->pvar;

    if (moby->state == 0) {
        if (shield_init_003E5CA8(moby, pvars) == 0) {
            return;
        }
    }
    switch (moby->state) {
    /* State 1: off. 2: growing. 3: shrinking. 4: fully on. */
    case 1:
        if (moby_is_triggered((struct Moby *)moby_array + pvars->unk_54)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        pvars->unk_5C += shield_l12_grow_speed * 0.020000001f;
        if (1.0f <= pvars->unk_5C) {
            pvars->unk_5C = 1.0f;
            moby_set_state(moby, 4, -1);
        }
        if (pvars->unk_5C > shield_l12_solid_grow_threshold) {
            pvars->unk_60 = 1;
            if (pvars->unk_62 == 0) {
                moby->collision = moby->pclass->collision;
            }
        }
        draw_callback_add(shield_l12_draw, moby);
        break;
    case 3:
        pvars->unk_5C -= shield_l12_shrink_speed * 0.020000001f;
        if (pvars->unk_5C <= 0.0f) {
            pvars->unk_5C = 0.0f;
            moby_set_state(moby, 1, -1);
            if (pvars->unk_61 == 0) {
                shield_l12_remove(moby, 1);
                return;
            }
        }
        if (pvars->unk_5C < shield_l12_solid_shrink_threshold) {
            pvars->unk_60 = 0;
            if (pvars->unk_62 == 0) {
                moby->collision = 0;
            }
        }
        if (moby->state != 1) {
            draw_callback_add(shield_l12_draw, moby);
        }
        break;
    case 4:
        if (pvars->off_switch != -1) {
            if (pvars->unk_54 == pvars->off_switch) {
                if (!moby_is_triggered(moby_array_003E5CA8 + pvars->off_switch)) {
                    moby_set_state(moby, 3, -1);
                }
            } else {
                if (moby_is_triggered(moby_array_003E5CA8 + pvars->off_switch)) {
                    moby_set_state(moby, 3, -1);
                }
            }
        }
        draw_callback_add(shield_l12_draw, moby);
        break;
    }
    if (pvars->unk_60) {
        moby->collision = moby->pclass->collision;
        moby_update_bounds(moby);
        moby->collision = 0;
    }
}
/* localdecomp:end func_L12_003E5CA8 */

/* localdecomp:start func_L12_003E5F28 */
extern ShieldL12RemoveClass19E1Interface *class_vtable_get_kind0(s32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_scale(void *, void *, f32);

typedef struct {
    u8 pad00[0x30];
    s32 count;
    u8 pad34[0x40 - 0x34];
    f32 x;
    f32 y;
    f32 z;
    f32 max;
    u8 pad50[0x54 - 0x50];
    s32 unk_54;
    u8 pad58[0x5C - 0x58];
    f32 unk_5C;
    u8 unk_60;
    u8 pad61;
    u8 unk_62;
} ShieldVars;

/* Sets up a shield: applies its three-axis scale to the moby and its matrix, then starts it off
   if it has a switch moby, else fully on. Returns 0 if class 0x19E1's routine takes the moby
   over instead. */
s32 shield_init(struct Moby *moby, ShieldVars *pvars) {
    f32 max_scale;

    if (pvars->count > 0) {
        ShieldL12RemoveClass19E1Interface *handlers = class_vtable_get_kind0(6625, 108);
        pvars->count = -1;
        handlers->unk_00(moby);
        return 0;
    }
    moby->in_view = 0;
    moby->mode_flags |= 1;
    if (pvars->x == 0.0f) {
        pvars->x = 1.0f;
    }
    if (pvars->y == 0.0f) {
        pvars->y = 1.0f;
    }
    if (pvars->z == 0.0f) {
        pvars->z = 1.0f;
    }
    max_scale = ((pvars->x > pvars->y ? pvars->x : pvars->y) > pvars->z) ? (pvars->x > pvars->y ? pvars->x : pvars->y) : pvars->z;
    pvars->max = max_scale;
    moby->scale = moby->pclass->scale * max_scale;
    moby->collision = moby->pclass->collision;
    moby_update_bounds(moby);
    moby->collision = 0;
    moby->mode_flags |= 0x144;
    mat3_from_euler_vu0(&moby->matrix[0], &moby->rotation);
    vec_scale(&moby->matrix[0], &moby->matrix[0], pvars->x / pvars->max);
    vec_scale(&moby->matrix[1], &moby->matrix[1], pvars->y / pvars->max);
    vec_scale(&moby->matrix[2], &moby->matrix[2], pvars->z / pvars->max);
    if (pvars->unk_54 != -1) {
        pvars->unk_60 = 0;
        pvars->unk_5C = 0;
        moby_set_state(moby, 1, -1);
    } else {
        pvars->unk_60 = 1;
        if (pvars->unk_62 == 0) {
            moby->collision = moby->pclass->collision;
        }
        pvars->unk_5C = 1.0f;
        moby_set_state(moby, 4, -1);
    }
    return 1;
}
/* localdecomp:end func_L12_003E5F28 */
