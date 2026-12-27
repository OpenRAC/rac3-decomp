#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/save_types.h"

extern struct Moby *open_rifts;

/* localdecomp:start func_L01_003778D0 */
/* Records a rift in the first free of the six open-rift slots; does nothing when all are taken. */
void rift_slot_add(struct Moby *rift) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if ((&open_rifts)[i] == 0) {
            (&open_rifts)[i] = rift;
            return;
        }
    }
}
/* localdecomp:end func_L01_003778D0 */

/* localdecomp:start func_L01_00377908 */
/* Returns 1 when all six open-rift slots are in use, else 0. */
s32 rift_slots_full(void) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if (((s32 *)&open_rifts)[i] == 0) return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_00377908 */

/* localdecomp:start func_L01_00377940 */
extern s32 rand_below(s32 a0);
/* Closes one open rift to free a slot: a random one of the first four, or else the first
   occupied of all six. The rift is put into state 3. Returns 1 if one was closed, 0 if the slots
   were empty. */
s32 rift_slot_evict(void) {
    s32 i;
    u8 *rift;
    i = rand_below(4);
    rift = ((u8 * *)&open_rifts)[i];
    if (rift != 0) {
        rift[32] = 3;
        ((u8 * *)&open_rifts)[i] = 0;
        return 1;
    }
    for (i = 0; i < 6; i++) {
        rift = ((u8 * *)&open_rifts)[i];
        if (rift != 0) {
            rift[32] = 3;
            ((u8 * *)&open_rifts)[i] = 0;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00377940 */

/* localdecomp:start func_L01_003779C8 */
/* Removes a rift from the open-rift slots. Returns 1 if it was there, else 0. */
int rift_slot_remove(int rift)
{
    int i;
    for (i = 0; i < 6; i++) {
        if (((int *)&open_rifts)[i] == rift) {
            ((int *)&open_rifts)[i] = 0;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003779C8 */

LINKER_REMNANT("asm/levels", func_L01_00377A08);

/* localdecomp:start func_L01_00377A10 */


extern struct Moby *moby_spawn(s32, s32);
extern f32 rand_angle(void);
extern void vec_set_length(f32, void *, void *);
extern s32 projectile_curve_acquire(void *, f32, f32, f32, s32);
extern s32 shield_frames_per_second;
extern s32 level_current;
extern f32 challenge_damage_scales[];
extern u8 item_weapon_rows[];
extern struct Hero hero; /* the hero, as rift_spawn above declares it */

/* Make the shield (class 0x186D) as it leaves the glove. */
HoloShieldMoby *holo_shield_spawn(void *owner, vu0_q *pos, vu0_q *dir, f32 size) {
    struct Moby *shield = moby_spawn(0x186D, 0x900);
    HoloShieldSpawnVars *vars;
    vu0_q *up_row;

    if (shield != 0) {
        shield->state = 0;
        shield->draw_dist = 0xFF;
        shield->update_dist = 0xFF;
        vars = shield->pvar;
        *(vu0_q *)&shield->position = *pos;
        vars->dir_pos = *dir;
        vars->angle = rand_angle();
        vars->unk_28 = -1;
        vars->size = size;
        vars->unk_30 = 25;
        vars->unk_14 = 0;
        vars->width = 0.05f;
        vars->height = 0.05f;
        if (item_weapon_rows[0xD2] != 0) {
            vars->life = (s16)((f32)shield_frames_per_second * 0.75f * challenge_damage_scales[level_current]);
        } else {
            vars->life = (s16)((f32)shield_frames_per_second * 0.75f);
        }
        vars->unk_54 = 1;
        if (vars->life == 0) {
            vars->life = 4;
        }
        vars->owner = owner;
        vars->unk_20 = 0x25;
        vars->unk_64 = 150;
        vars->unk_24 = 0;
        up_row = &shield->matrix[2];
        shield->scale = ((HoloShieldMobyClass *)shield->pclass)->scale * 3.25f;
        shield->opacity = 0x14;
        shield->mode_flags |= 0x100;
        *(vu0_q *)&shield->rotation = *(vu0_q *)&hero.body_moby->rotation;
        *(vu0_q *)&shield->matrix[0] = *(vu0_q *)&hero.body_moby->matrix[0];
        *(vu0_q *)&shield->matrix[1] = *(vu0_q *)&hero.body_moby->matrix[1];
        *(vu0_q *)&shield->matrix[2] = *(vu0_q *)&hero.body_moby->matrix[2];
        vec_set_length(vars->width, &shield->matrix[1], &shield->matrix[1]);
        vec_set_length(vars->height, up_row, up_row);
        vars->curve = projectile_curve_acquire(shield, 1.0f, 1.0f, 1.0f, 0);
        shield->collision = 0;
        shield->mode_flags |= 4;
    }
    return shield;
}
/* localdecomp:end func_L01_00377A10 */
