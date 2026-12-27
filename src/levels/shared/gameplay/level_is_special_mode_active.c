#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/variants/levels/shared/gameplay/level_is_special_mode_active.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/hero_types.h"


/* declared by functions of L01_0050F9E8.c, which this file was cut from */
extern struct Hero hero;
extern s32 level_custom_gravity;
extern int hero_state[];

/* localdecomp:start func_L01_00514378 */
/* Returns 0. */
s32 func_L01_00514378(void) {
    return 0;
}
/* localdecomp:end func_L01_00514378 */

/* localdecomp:start func_L01_00514380 */
extern void hero_riding_vehicle_of_kind_00514380();

/* Runs the vehicle-kind test `hero_riding_vehicle_of_kind` for kind 0. Declared void: the answer stays in
   the return register. */
void hero_riding_vehicle_kind_0(void) {
    hero_riding_vehicle_of_kind_00514380(0);
}
/* localdecomp:end func_L01_00514380 */

/* localdecomp:start func_L01_005143A0 */
s32 hero_riding_vehicle_of_kind(s32);

/* Runs the vehicle-kind test `hero_riding_vehicle_of_kind` for kind 3. Declared void: the answer stays in
   the return register. */
void hero_riding_vehicle_kind_3(void) {
    hero_riding_vehicle_of_kind(3);
}
/* localdecomp:end func_L01_005143A0 */

/* localdecomp:start func_L01_005143C0 */

extern s32 level_current;

/*
 * Vehicle-type test for the hero's current state. PAL's jump table jtbl_002BE6B0 lists case 4
 * first, then 0, 1, 5, 2, 3, so the switch body keeps that order; the cases' values are those the
 * table points at. The hero object at `hero`, as this function sees it.
 */
s32 hero_riding_vehicle_of_kind(s32 kind)
{
    struct Hero *ratchet = (struct Hero *)&hero;
    struct Moby *vehicle = ratchet->vehicle_moby;
    struct Moby *other = ratchet->ground_moby;
    s32 result = 0;

    if (ratchet->state == 0x31) {
        if (vehicle != 0) {
            switch (kind) {
            case 4: {
                s32 is_mode = level_current == 9;
                result = (vehicle->oclass == 0x1A17) & is_mode;
                break;
            }
            case 0:
                result = vehicle->oclass == 0xFBF;
                break;
            case 1:
                result = vehicle->oclass == 0x905;
                break;
            case 5:
                result = vehicle->oclass == 0x107E;
                break;
            case 2:
                result = vehicle->oclass == 0xEEF;
                break;
            case 3:
                result = vehicle->oclass == 0x1AD5;
                break;
            }
        } else if (other != 0 && kind == 3) {
            result = other->oclass == 0xC20;
        }
    }
    return result;
}
/* localdecomp:end func_L01_005143C0 */

/* localdecomp:start func_L01_00514490 */
/* Returns 1 when the hero is in state 49 on level 4 or 11 and the kind 3 vehicle test is false. */
int hero_is_in_ride_state_49(void)
{
    extern void hero_riding_vehicle_kind_3(void);
    int result = 0;
    int level;
    if (((int (*)(void))hero_riding_vehicle_kind_3)() != 0) goto out;
    if (hero_state[0] != 49) goto out;
    level = level_current;
    if (level != 4 && level != 11) goto out;
    result = 1;
out:
    return result;
}
/* localdecomp:end func_L01_00514490 */

LINKER_REMNANT("asm/levels", func_L01_005144F8);

/* localdecomp:start func_L01_00514508 */
#include "vu0.h"
typedef struct {
    u8 pad[0x15F4];
    f32 maxAngle, minAngle;
    u8 pad15FC[4];
    vu0_q zero0, zero1;
    u16 flags;
    u8 pad1622[0x42];
    f32 offset;
    u8 pad1668[0x48];
    s32 mode;
    u8 pad16B4[0x18];
    f32 scale;
    u8 pad16D0[0xF14];
    u8 character;
} HeroLookFields;
extern vu0_q fps_offset[];
extern u8 hero_look_direction[];
extern f32 hero_look_eye_height_body2;
__asm__(".extern D_L01_001DBD58, 4");
extern f32 hero_look_side_offset_body2;
extern u8 camera_matrix[];
/* Sets the hero camera mode (0 off, 1 lock-strafe, 2 first person) with its eye height, view
   offset and pitch limits. */
void hero_camera_set(s32 mode) {
    extern void vec_set_length(void *, void *, f32);
    if (mode == 0) {
        HeroLookFields *ratchet = (HeroLookFields *)&hero;
        ratchet->flags |= 1;
        ratchet->mode = 0;
        if (ratchet->character == 1) ratchet->scale = 1.1f;
        else if (ratchet->character == 2) ratchet->scale = hero_look_eye_height_body2;
        else ratchet->scale = 1.75f;
        qzero(&fps_offset[0]);
        qzero(&fps_offset[1]);
        ((HeroLookFields *)((u8 *)fps_offset - 0x1600))->maxAngle = 1.5533430576324463f;
        ((HeroLookFields *)((u8 *)fps_offset - 0x1600))->minAngle = -1.5533430576324463f;
    } else {
        HeroLookFields *ratchet;
        f32 offset;
        vec_set_length(hero_look_direction, camera_matrix, 1.0f);
        ratchet = (HeroLookFields *)(hero_look_direction - 0x1530);
        qzero(&ratchet->zero0);
        qzero(&ratchet->zero1);
        ratchet->flags &= ~1;
        switch (mode) {
        case 2:
            ratchet->mode = 2;
            if (ratchet->character == 1) ratchet->scale = 1.1f;
            else if (ratchet->character == 2) ratchet->scale = hero_look_eye_height_body2;
            else ratchet->scale = 1.75f;
            if (level_custom_gravity) {
                hero.look_cam_limit_down = 1.2217304706573486f;
                hero.look_cam_limit_up = -1.2217304706573486f;
            } else {
                hero.look_cam_limit_down = 1.5533430576324463f;
                hero.look_cam_limit_up = -1.5533430576324463f;
            }
            break;        case 1:
            ratchet->mode = 1;
            if (ratchet->character == 1) ratchet->scale = 1.1f;
            else if (ratchet->character == 2) {
                offset = hero_look_side_offset_body2;
                ratchet->scale = hero_look_eye_height_body2;
                *(f32 *)&ratchet->zero0 = offset;
                ratchet->offset = -offset;
            } else {
                ratchet->scale = 1.75f;
                *(f32 *)&ratchet->zero0 = -6.0f;
                ratchet->offset = 6.0f;
            }
            hero.look_cam_limit_down = 1.2217304706573486f;
            hero.look_cam_limit_up = -1.0471975803375244f;
            ((s32 *)&((HeroLookFields *)&(*(struct Hero *)&hero))->zero0)[2] = 0;
            break;

        }
    }
}
/* localdecomp:end func_L01_00514508 */

/* localdecomp:start func_L01_00514720 */
extern s32 equipped_gun;

/* Copies the four equipped item slots (gun, boots, suit, back) to slots_out. */
void equipped_items_get(s32 *slots_out) {
    s32 *equipped = &equipped_gun;
    s32 i;
    for (i = 0; i < 4; i++) {
        slots_out[i] = equipped[i];
    }
}
/* localdecomp:end func_L01_00514720 */

/* localdecomp:start func_L01_00514750 */
typedef struct {
    u8 pad0[0x25F8];
    s32 slot_requests[4];
} HeroEquipRequest;
/* For each of the four item slots whose wanted item differs from the equipped one, stores the
   wanted item in the hero's request array (0xCC for none). Returns 1 if any differed. */
s32 equipped_items_request(s32 *wanted) {
    s32 changed = 0;
    HeroEquipRequest *ratchet = (HeroEquipRequest *)&hero;
    s32 i;
    for (i = 0; i < 4; i++) {
        if ((&equipped_gun)[i] != wanted[i]) {
            changed = 1;
            ratchet->slot_requests[i] = wanted[i] ? wanted[i] : 0xCC;
        }
    }
    return changed;
}
/* localdecomp:end func_L01_00514750 */

/* localdecomp:start func_L01_005147A8 */
extern u8 skin_worn[];
/* Sets the worn skin (-1 means none, 0). Returns 1 if the value fits in a byte, else 0. */
s32 skin_set(s32 skin) {
    s32 ok;
    if (skin == -1) skin = 0;
    ok = 0;
    if ((u32)skin < 256) {
        ok = 1;
        skin_worn[0] = skin;
    }
    return ok;
}
/* localdecomp:end func_L01_005147A8 */
