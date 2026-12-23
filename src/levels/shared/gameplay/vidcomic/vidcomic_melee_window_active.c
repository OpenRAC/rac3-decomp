#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_melee_window_active.h"

typedef struct VidcomicHeroWeaponView {
    u8 pad0[0x1B04];
    s32 x1B04;
    u8 pad1[0x1B24 - 0x1B08];
    u8 *x1B24;
    u8 pad2[0x25C0 - 0x1B28];
    u8 *x25C0;
} VidcomicHeroWeaponView;

typedef struct {
    u8 pad0[0x25C0];
    u8 *p25C0;
    s32 w25C4;
} VidcomicHeroStateView;

extern VidcomicHeroStateView hero;
extern u8 *moby_spawn(s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void hero_change_state_vidcomic(s32, s32);

typedef struct {
    u8 pad0[0x43];
    u8 b43;
} VidcomicRecoilBody;
typedef struct {
    u8 pad0[0xC08];
    s32 w_C08;
    u8 pad1[0x1AC0 - 0xC0C];
    s32 w_1AC0;
    u8 pad2[0x25C0 - 0x1AC4];
    VidcomicRecoilBody *p_25C0;
    s32 w_25C4;
    u8 pad3[0x25CC - 0x25C8];
    s32 w_25CC;
    u8 pad4[0x25E9 - 0x25D0];
    u8 b_25E9;
    u8 pad5[0x25EB - 0x25EA];
    u8 b_25EB;
} VidcomicHeroRecoilView;

typedef struct VidcomicFidgetHeroView {
    u8 pad0[0x208];
    s16 h208;
    u8 pad20A[0x1B08 - 0x20A];
    s32 w1B08;
} VidcomicFidgetHeroView;
typedef struct VidcomicFidgetSlot {
    u8 pad0[0x58];
    f32 rate;
    u8 pad5C[4];
    s32 busy;
    u8 pad64[0xC];
} VidcomicFidgetSlot;

/* localdecomp:start func_L30_004E5370 */
typedef struct {
    u8 pad0[0xBDC];
    s16 hBDC;
    u8 pad1[0xC0C - 0xBDE];
    s32 wC0C;
    u8 pad2[0xC18 - 0xC10];
    f32 fC18;
    u8 pad3[0x1AC0 - 0xC1C];
    u8 *p1AC0;
    u8 pad4[0x1ACC - 0x1AC4];
    f32 f1ACC;
    u8 pad5[0x25C4 - 0x1AD0];
    s32 w25C4;
} VidcomicHeroHitWindowView;

extern f32 D_001DBF80_sda[] __attribute__((section(".sdata")));
extern f32 D_001DBF90_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DBF80_sda, 8");
__asm__(".extern D_001DBF90_sda, 8");

/* Returns 1 while the vid-comic hero's melee attack (state 0x9D, or the object at hero +0x1AC0
   in mode 0x21) is inside the hit window of its attack row, else 0. */
s32 vidcomic_melee_window_active(void) {
    s32 holding_item = 0;
    f32 anim_frame;

    if (((VidcomicHeroHitWindowView *)&hero)->p1AC0 != 0) {
        holding_item = ((VidcomicHeroHitWindowView *)&hero)->p1AC0[0x23] == 0x21;
    }
    if (((VidcomicHeroHitWindowView *)&hero)->w25C4 != 0x9D && !holding_item) {
        return 0;
    }
    anim_frame = ((VidcomicHeroHitWindowView *)&hero)->fC18;
    if (holding_item) {
        anim_frame = ((VidcomicHeroHitWindowView *)&hero)->f1ACC;
    }
    if (((VidcomicHeroHitWindowView *)&hero)->wC0C == 0) {
        s32 strike_row = ((VidcomicHeroHitWindowView *)&hero)->hBDC;
        if (D_001DBF80_sda[strike_row] <= anim_frame && anim_frame <= D_001DBF90_sda[strike_row]) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L30_004E5370 */

/* localdecomp:start func_L30_004E5410 */
#include "vu0.h"
/* log: (s32)`round_to_places`(...) switch; -4 passed through an s32 local (retail converts it
 * at run time with cvt.s.w; a literal folds to lui 0xc080); fabs_asm (not __builtin_fabsf)
 * fixes the f2260/f2264 load order -> MATCH. */
typedef struct {
    u8 pad0[0x43];
    u8 b43;
} VidcomicAimBody;

typedef struct {
    u8 pad0[0xC08];
    s32 wC08;
    u8 pad1[0x1B24 - 0xC0C];
    void *p1B24;
    u8 pad2[0x2260 - 0x1B28];
    f32 f2260;
    f32 f2264;
    u8 pad3[0x25C0 - 0x2268];
    VidcomicAimBody *p25C0;
    u8 pad4[0x2838 - 0x25C4];
    f32 f2838;
} VidcomicHeroAimView;

extern u8 *hero_pad;
extern f32 fast_atan2(f32, f32);
extern f32 round_to_places(s32, f32);

/* Chooses the vid-comic hero's aiming animation from the stick direction (eight-way, sequences
   0x11 to 0x1D). With a small stick and the 0x20 button not held, or no weapon moby, it plays
   sequence 0x10 instead. */
void vidcomic_update_aim_pose(void) {
    f32 stick[2];
    s32 sequence;
    s32 current_sequence;
    s32 blend_ticks = -4;

    if ((((VidcomicHeroAimView *)&hero)->f2838 < 0.2f && !(*(s32 *)(hero_pad + 0x1A0) & 0x20))
        || ((VidcomicHeroAimView *)&hero)->p1B24 == 0) {
        if (((VidcomicHeroAimView *)&hero)->p25C0->b43 != 0x10) {
            hero_anim_set(0x10, 0, 6.0f);
        }
        return;
    }
    sequence = 0x17;
    stick[0] = fabs_asm(((VidcomicHeroAimView *)&hero)->f2260);
    stick[1] = ((VidcomicHeroAimView *)&hero)->f2264;
    switch ((s32)round_to_places(0, fast_atan2(stick[0], stick[1]) / 0.7853982f)) {
    case -1:
        sequence = 0x1A;
        break;
    case 1:
        sequence = 0x14;
        break;
    case 2:
        sequence = 0x11;
        break;
    case -2:
        sequence = 0x1D;
        break;
    }
    current_sequence = ((VidcomicHeroAimView *)&hero)->p25C0->b43;
    if (current_sequence == sequence) {
        return;
    }
    if (!(((VidcomicHeroAimView *)&hero)->wC08 & 2) && (u32)(current_sequence - 0x11) < 0xF) {
        return;
    }
    hero_anim_set(sequence, 0, blend_ticks);
}
/* localdecomp:end func_L30_004E5410 */

/* localdecomp:start func_L30_004E5598 */
#include "vu0.h"
/* log: switch with three separate (identical) case bodies gives retail's 1/<2/0/2 decision tree
 * (a merged case 0..2 gives a range check); fabs_asm (as `vidcomic_update_aim_pose`) schedules abs.s after
 * c.lt.s where __builtin_fabsf put it before -> MATCH. 0x3E6147AF is 0.22000001f. */
typedef struct {
    u8 pad0[0x1B4];
    f32 f1B4;
    s32 w1B8;
    u8 pad1[0x344 - 0x1BC];
    f32 f344;
    u8 pad2[0xBDC - 0x348];
    s16 hBDC;
    u8 pad3[0x25C0 - 0xBDE];
    u8 *p25C0;
    s32 w25C4;
} VidcomicHeroLungeView;

extern void hero_local_tilt_angles(void *, void *);
extern void hero_velocity_along(f32);

/* While the vid-comic hero is in state 0x9D, drives him forward in the direction he faces for
   the first 6 frames of the state (speed 0.22 x 1.7), then stops him. */
void vidcomic_melee_lunge(void) {
    f32 step;
    f32 facing;
    s32 lunge_frames;
    f32 ground_pos[4];

    if (((VidcomicHeroLungeView *)&hero)->w25C4 != 0x9D) {
        return;
    }
    facing = 1.0f;
    if (*(u16 *)(((VidcomicHeroLungeView *)&hero)->p25C0 + 0x34) & 0x8000) {
        facing = -1.0f;
    }
    step = 0.0f;
    lunge_frames = 0;
    switch (((VidcomicHeroLungeView *)&hero)->hBDC) {
    case 0:
        step = 0.22000001f;
        lunge_frames = 6;
        break;
    case 1:
        step = 0.22000001f;
        lunge_frames = 6;
        break;
    case 2:
        step = 0.22000001f;
        lunge_frames = 6;
        break;
    }
    facing *= 1.7f;
    hero_local_tilt_angles((u8 *)&hero + 0x2C0, ground_pos);
    ((VidcomicHeroLungeView *)&hero)->f344 = ground_pos[1];
    if (((VidcomicHeroLungeView *)&hero)->w1B8 < lunge_frames) {
        ((VidcomicHeroLungeView *)&hero)->f1B4 = fabs_asm(step * facing);
        if (facing > 0.0f) {
            hero_velocity_along(0.0f);
        } else {
            hero_velocity_along(3.1415927f);
        }
    } else {
        ((VidcomicHeroLungeView *)&hero)->f1B4 = 0.0f;
    }
}
/* localdecomp:end func_L30_004E5598 */

/* localdecomp:start func_L30_004E56D0 */
/* Spawns the moby for the vid-comic hero's current weapon type (+0x1B04) and stores it at hero
   +0x1B24, copying the hero moby's lighting word. */
void vidcomic_spawn_weapon(void) {
    u8 *weapon = 0;

    switch (((VidcomicHeroWeaponView *)&hero)->x1B04) {
    case 1:
        weapon = moby_spawn(0x15D5, 0x80);
        break;
    case 2:
        weapon = moby_spawn(0x1C7D, 0x80);
        break;
    case 4:
        weapon = moby_spawn(0x1C7E, 0x80);
        break;
    case 3:
    case 5:
        weapon = moby_spawn(0x1C7C, 0x80);
        break;
    default:
        break;
    }

    if (weapon != 0) {
        ((VidcomicHeroWeaponView *)&hero)->x1B24 = weapon;
        *(s16 *)(weapon + 0x32) = 0xFF;
        weapon[0x31] = 1;
        *(long *)(weapon + 0x38) = *(long *)(((VidcomicHeroWeaponView *)&hero)->x25C0 + 0x38);
    }
}
/* localdecomp:end func_L30_004E56D0 */

/* localdecomp:start func_L30_004E5788 */
typedef struct {
    u8 pad0[0x2708];
    s32 ring[16];
    s32 idx;
} VidcomicHeroButtonCodeView;

extern u8 *hero_pad;
typedef struct {
    u8 pad[7];
    u8 b7;
} VidcomicCostumeFlag;
extern VidcomicCostumeFlag cheat_option_values;
extern VidcomicCostumeFlag D_001D5498_004E5788;
__asm__(".extern D_001D5468_004E5788, 16");
__asm__(".extern D_001D5498_004E5788, 16");
extern s32 vidcomic_costume_button_code[] __attribute__((section(".sdata")));
__asm__(".extern D_001DBFA0_sda, 8");
extern void vidcomic_swap_hero_costume(s32);

/* Records each newly pressed pad button in a 16-entry ring and, when the latest presses match
   the button sequence in `vidcomic_costume_button_code`, toggles a flag and swaps the hero's costume moby to
   match. Always returns 0. */
s32 vidcomic_check_costume_code(void) {
    s32 pressed = *(s32 *)(hero_pad + 0x1A4);
    s32 i;
    s32 j;
    s32 ring_pos;
    s32 code_length;
    s32 enabled;

    if (pressed == 0) {
        return 0;
    }
    ((VidcomicHeroButtonCodeView *)&hero)->ring[((VidcomicHeroButtonCodeView *)&hero)->idx] = pressed;
    ((VidcomicHeroButtonCodeView *)&hero)->idx++;
    for (i = 0; i < 1; i++) {
        code_length = 0;
        while (vidcomic_costume_button_code[code_length] != 0) {
            code_length++;
        }
        if (code_length == 0) {
            continue;
        }
        ring_pos = ((VidcomicHeroButtonCodeView *)&hero)->idx - code_length;
        if (ring_pos < 0) {
            ring_pos += 16;
        }
        for (j = 0; j < code_length; j++) {
            if (((VidcomicHeroButtonCodeView *)&hero)->ring[ring_pos] != vidcomic_costume_button_code[j]) {
                j = -1;
                break;
            }
            ring_pos++;
            if (ring_pos >= 16) {
                ring_pos -= 16;
            }
        }
        if (j == code_length) {
            D_001D5498_004E5788.b7 = 1;
            enabled = !cheat_option_values.b7;
            cheat_option_values.b7 = enabled;
            vidcomic_swap_hero_costume(enabled);
            break;
        }
    }
    if (((VidcomicHeroButtonCodeView *)&hero)->idx >= 16) {
        ((VidcomicHeroButtonCodeView *)&hero)->idx = 0;
    }
    return 0;
}
/* localdecomp:end func_L30_004E5788 */

/* localdecomp:start func_L30_004E58F8 */
typedef struct VidcomicHeroAmmoView {
    u8 pad0[0x1B04];
    s32 x1B04;
    s32 x1B08;
    u8 pad1[0x1B10 - 0x1B0C];
    s32 x1B10;
    u8 pad2[0x1B24 - 0x1B14];
    u8 *x1B24;
    u8 pad3[0x1B34 - 0x1B28];
    s32 x1B34;
    u8 pad4[0x25C0 - 0x1B38];
    u8 *x25C0;
    u8 pad5[0x25CC - 0x25C4];
    s32 x25CC;
} VidcomicHeroAmmoView;

extern s32 vidcomic_weapon_max_ammo[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DBE38, 8");
extern s32 vidcomic_weapon_cooldown_frames[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DBE50, 8");
extern s32 vidcomic_flamethrower_drain_interval;
__asm__(".extern D_L30_001DBE68, 4");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern s32 frame_counter;
__asm__(".extern D_L30_001DF2C0, 16");
extern s32 frame_counter_004E58F8;
__asm__(".extern D_L30_001DF2C0_004E58F8, 4");
extern u8 *hero_pad;
extern void moby_remove(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void vidcomic_flamethrower_remove(s32);
extern void vidcomic_spawn_weapon(void);
extern void vidcomic_weapon_fire(s32);

/* Per-frame update of the vid-comic hero's weapon: creates or removes the held moby, caps the
   ammo by weapon type, fires when the 0x20 button was pressed recently and the cooldown has
   passed (sound 0xD when out of ammo), and drains ammo for the continuous type 4 effect. */
void vidcomic_weapon_update(void) {
    u8 *weapon;
    s32 max_ammo;

    if (((VidcomicHeroAmmoView *)&hero)->x1B04 != 0 && ((VidcomicHeroAmmoView *)&hero)->x1B08 != 0 && ((VidcomicHeroAmmoView *)&hero)->x1B24 == 0) {
        vidcomic_spawn_weapon();
    }
    if (((VidcomicHeroAmmoView *)&hero)->x1B04 == 0) {
        if (((VidcomicHeroAmmoView *)&hero)->x1B24 != 0) {
            moby_remove(((VidcomicHeroAmmoView *)&hero)->x1B24);
        }
        ((VidcomicHeroAmmoView *)&hero)->x1B24 = 0;
    }
    weapon = ((VidcomicHeroAmmoView *)&hero)->x1B24;
    if (weapon != 0) {
        if (!((*(u8 **)(weapon + 0x24))[0xC] < 2) && weapon[0x43] != 0) {
            if (weapon[0x60] & 2) {
                moby_anim_blend(weapon, 0, 0, 4);
            }
        }
        if (((VidcomicHeroAmmoView *)&hero)->x1B24 != 0) {
            moby_attach_to_joint(((VidcomicHeroAmmoView *)&hero)->x25C0, (s32)((VidcomicHeroAmmoView *)&hero)->x1B24, 4, 0);
        }
    }
    if (((VidcomicHeroAmmoView *)&hero)->x1B04 != 0) {
        max_ammo = vidcomic_weapon_max_ammo[((VidcomicHeroAmmoView *)&hero)->x1B04];
        if (level_current == 0x22) {
            max_ammo = 0x32;
        }
        if (max_ammo < ((VidcomicHeroAmmoView *)&hero)->x1B08) {
            ((VidcomicHeroAmmoView *)&hero)->x1B08 = max_ammo;
        }
    }
    if (((VidcomicHeroAmmoView *)&hero)->x25CC != 0x14 && ((VidcomicHeroAmmoView *)&hero)->x25CC != 6 && ((VidcomicHeroAmmoView *)&hero)->x25CC != 9 && ((VidcomicHeroAmmoView *)&hero)->x25CC != 0x24 && ((VidcomicHeroAmmoView *)&hero)->x25CC != 3) {
        if (pad_pressed_within(0x20, 3, 0, 0) != 0) {
            if (((VidcomicHeroAmmoView *)&hero)->x1B04 != 0 && ((VidcomicHeroAmmoView *)&hero)->x1B08 > 0
                && (((VidcomicHeroAmmoView *)&hero)->x1B34 == -1 || ((VidcomicHeroAmmoView *)&hero)->x1B34 + vidcomic_weapon_cooldown_frames[((VidcomicHeroAmmoView *)&hero)->x1B04] < frame_counter)) {
                if (((VidcomicHeroAmmoView *)&hero)->x1B24 == 0) {
                    vidcomic_spawn_weapon();
                }
                vidcomic_weapon_fire(0);
                ((VidcomicHeroAmmoView *)&hero)->x1B08 = ((VidcomicHeroAmmoView *)&hero)->x1B08 - 1;
                ((VidcomicHeroAmmoView *)&hero)->x1B34 = frame_counter;
            } else if (((VidcomicHeroAmmoView *)&hero)->x1B04 != 0 && ((VidcomicHeroAmmoView *)&hero)->x1B08 <= 0
                       && (((VidcomicHeroAmmoView *)&hero)->x1B34 == -1 || ((VidcomicHeroAmmoView *)&hero)->x1B34 + vidcomic_weapon_cooldown_frames[((VidcomicHeroAmmoView *)&hero)->x1B04] < frame_counter)) {
                hero_play_sound(0xD, 0);
            }
        }
    }
    if (((VidcomicHeroAmmoView *)&hero)->x1B10 != 0) {
        if (((VidcomicHeroAmmoView *)&hero)->x1B04 != 4 || ((VidcomicHeroAmmoView *)&hero)->x1B08 <= 0 || ((VidcomicHeroAmmoView *)&hero)->x25CC == 0x14 || ((VidcomicHeroAmmoView *)&hero)->x25CC == 6 || ((VidcomicHeroAmmoView *)&hero)->x25CC == 9
            || ((VidcomicHeroAmmoView *)&hero)->x25CC == 0x24 || ((VidcomicHeroAmmoView *)&hero)->x25CC == 3 || ((VidcomicHeroAmmoView *)&hero)->x1B34 < 0
            || !(*(s32 *)(hero_pad + 0x1A0) & 0x20)) {
            vidcomic_flamethrower_remove(((VidcomicHeroAmmoView *)&hero)->x1B10);
            ((VidcomicHeroAmmoView *)&hero)->x1B10 = 0;
            ((VidcomicHeroAmmoView *)&hero)->x1B34 = -1;
        } else if (frame_counter_004E58F8 % vidcomic_flamethrower_drain_interval == 0) {
            ((VidcomicHeroAmmoView *)&hero)->x1B08 = ((VidcomicHeroAmmoView *)&hero)->x1B08 - 1;
        }
    }
}
/* localdecomp:end func_L30_004E58F8 */

/* localdecomp:start func_L30_004E5BF0 */
/* PAL port of the NTSC-U match src/us/levels/func_L30_004E1CF0.c */

extern VidcomicHeroStateView hero_short;
#include "vu0.h"
extern u8 *hero_pad;
#include "vu0.h"
extern u8 *hero_pad;
extern u8 *hero_pad;

extern u8 *hero_pad;
extern VidcomicFidgetSlot vidcomic_fidget_slots[];
__asm__(".extern D_L30_002F2BF0, 16");
extern f32 rand_range(f32, f32);

/* Picks a random event from the four slots of `vidcomic_fidget_slots`: each idle slot with a non-zero
   rate has a chance of one in (rate x 50) per call. Writes the chosen index to out and returns
   1, or returns 0 (also while the hero's fidget gap runs or he holds 0x20 with ammo). */
s32 vidcomic_pick_fidget(s32 *out) {
    s32 ready[20];
    VidcomicFidgetSlot *slot;
    s32 count = 0;
    s32 i;
    f32 total_chance;
    f32 roll;
    VidcomicFidgetHeroView *vidcomic_hero = (VidcomicFidgetHeroView *)&hero_short;

    if (vidcomic_hero->h208 != 0) {
        return 0;
    }
    if ((*(s32 *)(hero_pad + 0x1A0) & 0x20) && vidcomic_hero->w1B08 != 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        slot = &vidcomic_fidget_slots[i];
        if (slot->busy == 0 && slot->rate != 0.0f) {
            ready[count++] = i;
        }
    }
    if (count == 0) {
        return 0;
    }
    total_chance = 0.0f;
    for (i = 0; i < count; i++) {
        VidcomicFidgetSlot *q = &vidcomic_fidget_slots[ready[i]];
        total_chance += 1.0f / (f32)(s32)(q->rate * 5e+01f);
    }
    roll = rand_range(0.0f, 1.0f);
    if (roll < total_chance) {
        for (i = 0; i < count; i++) {
            *out = ready[i];
            slot = &vidcomic_fidget_slots[ready[i]];
            total_chance -= 1.0f / (f32)(s32)(slot->rate * 5e+01f);
            if (total_chance < roll) {
                break;
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L30_004E5BF0 */

/* localdecomp:start func_L30_004E5DD8 */
typedef struct {
    u8 pad0[0x98];
    f32 f98;
    u8 pad1[0x33C - 0x9C];
    f32 f33C;
    u8 pad2[0x25C4 - 0x340];
    s32 w25C4;
} VidcomicHeroWallView;

typedef struct {
    u8 pad0[0x40];
    f32 f40;
    f32 f44;
} VidcomicCollNormalView;

extern VidcomicCollNormalView coll_result;
extern s32 hero_wall_probe(f32 *out, f32 scale, f32 amount);
extern s32 hero_was_in_state_within(s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);

/* Returns 1 when the vid-comic hero is at least 0.5 above the ground and has a wall close ahead
   that faces him (probably the test for a wall jump); the probe reaches farther just after state
   0xA7 or 0xA9. */
s32 vidcomic_wall_jump_ready(void) {
    f32 distance[4];
    f32 reach;

    if (((VidcomicHeroWallView *)&hero)->f33C < 0.5f) {
        return 0;
    }
    if (!hero_wall_probe(distance, 0.3f, 2.0f)) {
        return 0;
    }
    reach = 4.0f;
    if (((VidcomicHeroWallView *)&hero)->w25C4 == 0xA7 || hero_was_in_state_within(0xA7, 0x4B)) {
        reach = 2.0f;
    }
    if (hero_was_in_state_within(0xA9, 8)) {
        reach = 2.0f;
    }
    if (!hero_wall_probe(distance, reach, 2.0f)) {
        return 0;
    }
    if (0.1f < distance[0]) {
        return 0;
    }
    if (angle_between(fast_atan2(coll_result.f40, coll_result.f44), ((VidcomicHeroWallView *)&hero)->f98) < 1.5707964f) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L30_004E5DD8 */

/* localdecomp:start func_L30_004E5F28 */
extern void hero_point_local(s32, f32, f32, f32, s32);

/* Writes to the given vector the point 2.3 units above the hero, in his own frame. */
void vidcomic_hero_overhead_point(s32 out) {
    hero_point_local(out, 0.0f, 0.0f, 2.3f, 1);
}
/* localdecomp:end func_L30_004E5F28 */

/* localdecomp:start func_L30_004E5F58 */
typedef struct VidcomicZipLinePoint {
    f32 x, y, z, w;
} __attribute__((aligned(16))) VidcomicZipLinePoint;

typedef struct VidcomicHeroZipLineView {
    u8 pad0[0x204];
    s16 x204;
    u8 pad1[0x670 - 0x206];
    VidcomicZipLinePoint x670;
    u8 pad1b[0x690 - 0x680];
    s32 x690;
    s32 x694;
    f32 x698;
    s32 x69C;
    u8 pad2[0x6AC - 0x6A0];
    s32 x6AC;
    u8 pad3[0x25CC - 0x6B0];
    s32 x25CC;
} VidcomicHeroZipLineView;

extern s32 rail_nearest(VidcomicZipLinePoint *, s32 *, VidcomicZipLinePoint *, s32 *, f32 *, s32 *, s32, s32, s32);

/* While the hero is falling or jumping and the zip line timer is clear, looks for a rail near
   the point above his head and, if it is within about 1 unit in height, records it as the found
   zip line. */
void vidcomic_find_zipline(void) {
    VidcomicZipLinePoint head_pos;
    VidcomicZipLinePoint rail_pos;
    s32 rail_index;
    s32 rail_segment;
    f32 rail_param;
    s32 rail_flags;
    f32 height_gap;

    ((VidcomicHeroZipLineView *)&hero)->x69C = 0;
    if (((VidcomicHeroZipLineView *)&hero)->x204 != 0) {
        return;
    }
    hero_point_local((s32)&head_pos, 0.0f, 0.0f, 2.3f, 1);
    if (((VidcomicHeroZipLineView *)&hero)->x25CC == 4 || ((VidcomicHeroZipLineView *)&hero)->x25CC == 2) {
        if (rail_nearest(&head_pos, &rail_index, &rail_pos, &rail_segment, &rail_param, &rail_flags, 0, 0, 1) != 0) {
            height_gap = head_pos.z - rail_pos.z;
            if (-1.1f < height_gap && height_gap < 1.0f) {
                ((VidcomicHeroZipLineView *)&hero)->x670 = rail_pos;
                ((VidcomicHeroZipLineView *)&hero)->x690 = rail_index;
                ((VidcomicHeroZipLineView *)&hero)->x694 = rail_segment;
                ((VidcomicHeroZipLineView *)&hero)->x698 = rail_param;
                ((VidcomicHeroZipLineView *)&hero)->x6AC = rail_flags;
                ((VidcomicHeroZipLineView *)&hero)->x69C = 1;
            }
        }
    }
}
/* localdecomp:end func_L30_004E5F58 */

/* localdecomp:start func_L30_004E6068 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    f32 f80;
    u8 pad84[4];
    f32 f88;
    u8 pad8C[0x1E0 - 0x8C];
    s16 h1E0;
    u8 pad1E2[0x25C4 - 0x1E2];
    s32 w25C4;
    u8 pad25C8[0x2840 - 0x25C8];
    f32 f2840;
} VidcomicHeroPathView;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} VidcomicPathPoint;
typedef struct {
    s32 n;
    u8 pad4[0xC];
    VidcomicPathPoint pts[1];
} VidcomicUprightPath;
typedef struct {
    u8 pad0[0x10];
    VidcomicUprightPath *path;
    u8 pad14[0xC];
} VidcomicRailEntry;
extern s32 level_rail_count;
extern VidcomicRailEntry *level_rails;
extern f32 angle_between(f32, f32);

/* In states 0x9A to 0x9C and 0xA2, returns the upright path (first and last point at the same x)
   that the hero stands against: x within 0.8, height between its ends, and his yaw within 30
   degrees of pi/2. Returns 0 otherwise. */
VidcomicUprightPath *vidcomic_find_climb_path(void) {
    s32 i;
    s32 last;
    VidcomicUprightPath *path;
    VidcomicPathPoint *last_base;

    if (((VidcomicHeroPathView *)&hero)->h1E0 != 0) return 0;
    if ((u32)(((VidcomicHeroPathView *)&hero)->w25C4 - 0x9A) >= 2 && ((VidcomicHeroPathView *)&hero)->w25C4 != 0xA2 && ((VidcomicHeroPathView *)&hero)->w25C4 != 0x9C) return 0;
    for (i = 0; i < level_rail_count; i++) {
        path = level_rails[i].path;
        if (path->n == 0) continue;
        last = path->n - 1;
        last_base = (VidcomicPathPoint *)path + last;
        if (1.0f < fabs_asm(path->pts[0].x - last_base[1].x)) continue;
        if (!(fabs_asm(path->pts[0].x - ((VidcomicHeroPathView *)&hero)->f80) < 0.8f)) continue;
        if (!(((VidcomicHeroPathView *)&hero)->f88 < last_base[1].z - 0.5f)) continue;
        if (!(path->pts[0].z - 0.5f < ((VidcomicHeroPathView *)&hero)->f88)) continue;
        if (angle_between(((VidcomicHeroPathView *)&hero)->f2840, 1.5707964f) < 0.5235988f) return path;
    }
    return 0;
}
/* localdecomp:end func_L30_004E6068 */
