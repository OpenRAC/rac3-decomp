#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/enemies_types.h"

/*
 * NTSC-U version of `tyhrranoid_enter_start_state`. Constants changed from PAL to NTSC-U: 0.0004
 * -> 0.000277778; 0.02 -> 0.0166667.
 */
extern void tyhrranoid_enter_start_state_us(struct Moby *a);

/* localdecomp:start func_L13_003AC8B0 */
__asm__(".extern D_L13_001DE69C_003AC8B0, 4");
__asm__(".extern D_L13_001DE6A0_003AC8B0, 4");
__asm__(".extern D_L13_001DE6A4, 4");
__asm__(".extern D_L13_001DE6C0, 4");
__asm__(".extern D_L13_001DE6C4, 4");
__asm__(".extern D_L13_001DE6C8, 4");
extern f32 D_L13_001DE69C_003AC8B0;
extern f32 D_L13_001DE6A0_003AC8B0;
extern f32 tyhrranoid_flying_turn_deceleration_us;
extern f32 D_L13_001DE6C0;
extern f32 D_L13_001DE6C4;
extern f32 D_L13_001DE6C8;
extern u8 *path_table_kerwan_us[];
extern void walker_set_turn_params(void *, f32, f32, f32);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void tyhrranoid_start_move_seq2_us(void *);


/* Puts the Tyhrranoid in its starting state. Flying ones follow their path if they have one, else
   wait; ones on foot are placed on the ground at the start of their path if they have one. */
void tyhrranoid_enter_start_state_us(struct Moby *a) {
    struct TyhrranoidVars *s1;
    TyhrranoidEnterStartStatePath *t;

    s1 = a->pvar;
    if (a->behavior == 0) {
        walker_set_turn_params(&s1->walker_record.radius, D_L13_001DE69C_003AC8B0 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, D_L13_001DE6A0_003AC8B0 * DEG_TO_RAD(1.0f) * 0.000277777785f, tyhrranoid_flying_turn_deceleration_us * DEG_TO_RAD(1.0f) * 0.000277777785f);
        s1->walker_record.flags |= 0x414;
        if (s1->path_index != -1) {
            if (a->cur_seq != 0) {
                moby_anim_blend_us(a, 0, 0, 0);
            }
            moby_set_state(a, 2, -1);
        } else {
            if (a->cur_seq != 0x18) {
                moby_anim_blend_us(a, 0x18, 0, 0);
            }
            moby_set_state(a, 1, -1);
        }
    } else {
        walker_set_turn_params(&s1->walker_record.radius, D_L13_001DE6C0 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, D_L13_001DE6C4 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L13_001DE6C8 * DEG_TO_RAD(1.0f) * 0.000277777785f);
        if (s1->path_index != -1) {
            t = path_table_kerwan_us[s1->path_index];
            s1->walker_record.path_point = 0;
            s1->walker_record.path = t;
            s1->walker_record.path_end_point = *(u16 *)t - 1;
            *(vu0_q *)&a->position = t->unk_10;
            a->position.z = raycast_down_height_us(&a->position, 0, 0, 0.5f);
            tyhrranoid_start_move_seq2_us(a);
            moby_set_state(a, 5, -1);
        } else {
            if (a->cur_seq != 0) {
                moby_anim_blend_us(a, 0, 0, 0);
            }
            moby_set_state(a, 4, -1);
        }
    }
}
/* localdecomp:end func_L13_003AC8B0 */
