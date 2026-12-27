#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_0033B530 */
typedef vu0_v4 V4;
extern s32 level_custom_gravity;
extern u8 coll_hit_point_l01[];
extern void **class_vtable_get_kind0(s32, s32);
extern s32 moby_is_class_500_to_540(s32);
extern void gravity_direction(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, struct Moby *, s32);
extern void crate_stack_settle(struct Moby *);
extern u8 *nanotech_holder_spawn(struct Moby *, s32, s32, s32, s32);
extern s32 upgrade_pickup_spawn(struct Moby *);

/* Sets up a crate: drops links to stack neighbors that no longer exist, snaps it to the ground
   along its up axis on curved-gravity levels (probably), settles its stack and prepares class
   extras such as the nanotech holder. */
void crate_init(struct Moby *moby) {
    vu0_q first_frame[4];
    V4 ray_start;
    V4 ray_end;
    vu0_q next_frame[4];
    struct CrateVars *vars = moby->pvar;
    void **vtable;
    s32 oclass;

    if (vars->unk_B0 > 0) {
        vtable = class_vtable_get_kind0(0x19E1, 0x6C);
        vars->unk_B0 = -1;
        vars->unk_BE = 7;
        ((void (*)(u8 *))vtable[0])(moby);
        return;
    }
    if (vars->moby != 0) {
        if (moby_is_class_500_to_540((s32)vars->moby) == 0) {
            vars->moby = 0;
        }
    }
    if (vars->member != 0) {
        if (moby_is_class_500_to_540(vars->member) == 0) {
            vars->member = 0;
        }
    }
    qzero(&vars->unk_C0);
    moby->state = 1;
    vars->unk_D8 = 0;
    if (moby->oclass == 0x1FF) {
        vars->unk_E4 = vars->unk_E4 + 1;
    }
    if (level_custom_gravity != 0) {
        moby->mode_flags |= 0x100;
        gravity_direction(&moby->position, first_frame, 0);
        matrix_align_to_down(moby->matrix, first_frame, first_frame + 1);
        vec_set_length(&ray_start, &moby->matrix[2], 0.5f);
        vec_set_length(&ray_end, &moby->matrix[2], -4.0f);
        vec_add_ba(&ray_start, &ray_start, &moby->position);
        vec_add_ba(&ray_end, &ray_end, &moby->position);
        if (coll_line(&ray_start, &ray_end, 2, moby, 0) != 0) {
            *(vu0_q *)&moby->position = *(vu0_q *)coll_hit_point_l01;
            gravity_direction(&moby->position, next_frame, 0);
            matrix_align_to_down(moby->matrix, next_frame, next_frame + 1);
        }
        vars->unk_FC = 1;
    }
    if (vars->unk_FC == 0) {
        vars->unk_DC = vars->unk_DC | 0x14;
        if ((((u8)vars->unk_DC ^ 1) & 1) != 0) {
            crate_stack_settle(moby);
        }
    }
    vars->linked = 0;
    oclass = moby->oclass;
    if (oclass == 0x1FF) {
        vars->unk_F6 = 0x64;
    } else if (oclass == 0x1F5) {
        vars->linked = nanotech_holder_spawn(moby, 0, vars->unk_134, vars->unk_138, vars->unk_13C);
    } else if (oclass == 0x200) {
        vars->linked = nanotech_holder_spawn(moby, 1, vars->unk_134, vars->unk_138, vars->unk_13C);
    } else if (oclass == 0x1FA) {
        *(s32 *)&vars->linked = upgrade_pickup_spawn(moby);
    }
}
/* localdecomp:end func_L01_0033B530 */
