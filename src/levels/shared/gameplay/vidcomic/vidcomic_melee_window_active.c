#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_melee_window_active.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"


extern struct Hero hero;
extern struct Moby *moby_spawn(s32, s32);
extern void hero_anim_set(s32, s32, f32);


/* localdecomp:start func_L30_004E5370 */
typedef struct {
    u8 pad0[0xBDC];
    s16 attack_record;
    u8 pad1[0xC0C - 0xBDE];
    s32 anim_changing;
    u8 pad2[0xC18 - 0xC10];
    f32 anim_frame;
    u8 pad3[0x1AC0 - 0xC1C];
    u8 *unk_1AC0;
    u8 pad4[0x1ACC - 0x1AC4];
    f32 unk_1ACC;
    u8 pad5[0x25C4 - 0x1AD0];
    s32 state;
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

    if (((VidcomicHeroHitWindowView *)&(*(struct Hero *)&hero))->unk_1AC0 != 0) {
        holding_item = ((VidcomicHeroHitWindowView *)&(*(struct Hero *)&hero))->unk_1AC0[0x23] == 0x21;
    }
    if (hero.state != 0x9D && !holding_item) {
        return 0;
    }
    anim_frame = hero.anim_frame;
    if (holding_item) {
        anim_frame = hero.anim_layers[1].anim_frame;
    }
    if (hero.anim_changing == 0) {
        s32 strike_row = hero.attack_record;
        if (D_001DBF80_sda[strike_row] <= anim_frame && anim_frame <= D_001DBF90_sda[strike_row]) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L30_004E5370 */

/* localdecomp:start func_L30_004E5410 */
#include "vu0.h"


extern struct Pad *hero_pad;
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

    if ((hero.stick_mag < 0.2f && !(hero_pad->held & 0x20))
        || hero.vidcomic_weapon_moby == 0) {
        if (((VidcomicAimBody *)hero.body_moby)->current_sequence != 0x10) {
            hero_anim_set(0x10, 0, 6.0f);
        }
        return;
    }
    sequence = 0x17;
    stick[0] = fabs_asm(hero.stick_x);
    stick[1] = hero.stick_y;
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
    current_sequence = ((VidcomicAimBody *)hero.body_moby)->current_sequence;
    if (current_sequence == sequence) {
        return;
    }
    if (!(hero.anim_flags & 2) && (u32)(current_sequence - 0x11) < 0xF) {
        return;
    }
    hero_anim_set(sequence, 0, blend_ticks);
}
/* localdecomp:end func_L30_004E5410 */

/* localdecomp:start func_L30_004E5598 */
#include "vu0.h"

extern void hero_local_tilt_angles(void *, void *);
extern void hero_velocity_along(f32);

/* While the vid-comic hero is in state 0x9D, drives him forward in the direction he faces for
   the first 6 frames of the state (speed 0.22 x 1.7), then stops him. */
void vidcomic_melee_lunge(void) {
    f32 step;
    f32 facing;
    s32 lunge_frames;
    f32 ground_pos[4];

    if (hero.state != 0x9D) {
        return;
    }
    facing = 1.0f;
    if (hero.body_moby->mode_flags & 0x8000) {
        facing = -1.0f;
    }
    step = 0.0f;
    lunge_frames = 0;
    switch (hero.attack_record) {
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
    hero_local_tilt_angles(&hero.ground_normal, ground_pos);
    hero.ground_pitch = ground_pos[1];
    if (hero.state_timer < lunge_frames) {
        hero.speed = fabs_asm(step * facing);
        if (facing > 0.0f) {
            hero_velocity_along(0.0f);
        } else {
            hero_velocity_along(3.1415927f);
        }
    } else {
        hero.speed = 0.0f;
    }
}
/* localdecomp:end func_L30_004E5598 */

/* localdecomp:start func_L30_004E56D0 */
/*
 * Spawns the moby for the vid-comic hero's current weapon type and stores it at hero +0x1B24,
 * copying the hero moby's lighting word.
 */
void vidcomic_spawn_weapon(void) {
    struct Moby *weapon = 0;

    switch (hero.vidcomic_weapon) {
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
        hero.vidcomic_weapon_moby = weapon;
        weapon->draw_dist = 0xFF;
        weapon->in_view = 1;
        weapon->light = hero.body_moby->light;
    }
}
/* localdecomp:end func_L30_004E56D0 */

/* localdecomp:start func_L30_004E5788 */
typedef struct {
    u8 pad0[0x2708];
    s32 ring[16];
    s32 idx;
} VidcomicHeroButtonCodeView;

typedef struct {
    u8 pad[7];
    u8 enabled;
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
    s32 pressed = hero_pad->pressed;
    s32 i;
    s32 j;
    s32 ring_pos;
    s32 code_length;
    s32 enabled;

    if (pressed == 0) {
        return 0;
    }
    ((VidcomicHeroButtonCodeView *)&(*(struct Hero *)&hero))->ring[((VidcomicHeroButtonCodeView *)&(*(struct Hero *)&hero))->idx] = pressed;
    ((VidcomicHeroButtonCodeView *)&(*(struct Hero *)&hero))->idx++;
    for (i = 0; i < 1; i++) {
        code_length = 0;
        while (vidcomic_costume_button_code[code_length] != 0) {
            code_length++;
        }
        if (code_length == 0) {
            continue;
        }
        ring_pos = ((VidcomicHeroButtonCodeView *)&(*(struct Hero *)&hero))->idx - code_length;
        if (ring_pos < 0) {
            ring_pos += 16;
        }
        for (j = 0; j < code_length; j++) {
            if (((VidcomicHeroButtonCodeView *)&(*(struct Hero *)&hero))->ring[ring_pos] != vidcomic_costume_button_code[j]) {
                j = -1;
                break;
            }
            ring_pos++;
            if (ring_pos >= 16) {
                ring_pos -= 16;
            }
        }
        if (j == code_length) {
            D_001D5498_004E5788.enabled = 1;
            enabled = !cheat_option_values.enabled;
            cheat_option_values.enabled = enabled;
            vidcomic_swap_hero_costume(enabled);
            break;
        }
    }
    if (((VidcomicHeroButtonCodeView *)&(*(struct Hero *)&hero))->idx >= 16) {
        ((VidcomicHeroButtonCodeView *)&(*(struct Hero *)&hero))->idx = 0;
    }
    return 0;
}
/* localdecomp:end func_L30_004E5788 */

/* localdecomp:start func_L30_004E58F8 */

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
    struct Moby *weapon;
    s32 max_ammo;

    if (hero.vidcomic_weapon != 0 && hero.vidcomic_ammo != 0 && hero.vidcomic_weapon_moby == 0) {
        vidcomic_spawn_weapon();
    }
    if (hero.vidcomic_weapon == 0) {
        if (hero.vidcomic_weapon_moby != 0) {
            moby_remove(hero.vidcomic_weapon_moby);
        }
        hero.vidcomic_weapon_moby = 0;
    }
    weapon = hero.vidcomic_weapon_moby;
    if (weapon != 0) {
        if (!((((u8 *)weapon->pclass))[0xC] < 2) && weapon->cur_seq != 0) {
            if (weapon->anim_flags & 2) {
                moby_anim_blend(weapon, 0, 0, 4);
            }
        }
        if (hero.vidcomic_weapon_moby != 0) {
            moby_attach_to_joint(hero.body_moby, (s32)(&hero)->vidcomic_weapon_moby, 4, 0);
        }
    }
    if (hero.vidcomic_weapon != 0) {
        max_ammo = vidcomic_weapon_max_ammo[hero.vidcomic_weapon];
        if (level_current == 0x22) {
            max_ammo = 0x32;
        }
        if (max_ammo < hero.vidcomic_ammo) {
            hero.vidcomic_ammo = max_ammo;
        }
    }
    if (hero.state_type != 0x14 && hero.state_type != 6 && hero.state_type != 9 && hero.state_type != 0x24 && hero.state_type != 3) {
        if (pad_pressed_within(0x20, 3, 0, 0) != 0) {
            if (hero.vidcomic_weapon != 0 && hero.vidcomic_ammo > 0
                && (hero.vidcomic_last_shot_frame == -1 || hero.vidcomic_last_shot_frame + vidcomic_weapon_cooldown_frames[hero.vidcomic_weapon] < frame_counter)) {
                if (hero.vidcomic_weapon_moby == 0) {
                    vidcomic_spawn_weapon();
                }
                vidcomic_weapon_fire(0);
                hero.vidcomic_ammo = hero.vidcomic_ammo - 1;
                hero.vidcomic_last_shot_frame = frame_counter;
            } else if (hero.vidcomic_weapon != 0 && hero.vidcomic_ammo <= 0
                       && (hero.vidcomic_last_shot_frame == -1 || hero.vidcomic_last_shot_frame + vidcomic_weapon_cooldown_frames[hero.vidcomic_weapon] < frame_counter)) {
                hero_play_sound(0xD, 0);
            }
        }
    }
    if (hero.vidcomic_flamethrower != 0) {
        if (hero.vidcomic_weapon != 4 || hero.vidcomic_ammo <= 0 || hero.state_type == 0x14 || hero.state_type == 6 || hero.state_type == 9
            || hero.state_type == 0x24 || hero.state_type == 3 || hero.vidcomic_last_shot_frame < 0
            || !(hero_pad->held & 0x20)) {
            vidcomic_flamethrower_remove(hero.vidcomic_flamethrower);
            hero.vidcomic_flamethrower = 0;
            hero.vidcomic_last_shot_frame = -1;
        } else if (frame_counter_004E58F8 % vidcomic_flamethrower_drain_interval == 0) {
            hero.vidcomic_ammo = hero.vidcomic_ammo - 1;
        }
    }
}
/* localdecomp:end func_L30_004E58F8 */

/* localdecomp:start func_L30_004E5BF0 */
extern struct Hero hero_short;
#include "vu0.h"
#include "vu0.h"

extern struct VidcomicFidgetSlots vidcomic_fidget_slots[];
__asm__(".extern D_L30_002F2BF0, 16");
extern f32 rand_range(f32, f32);

/* Picks a random event from the four slots of `vidcomic_fidget_slots`: each idle slot with a non-zero
   rate has a chance of one in (rate x 50) per call. Writes the chosen index to out and returns
   1, or returns 0 (also while the hero's fidget gap runs or he holds 0x20 with ammo). */
s32 vidcomic_pick_fidget(s32 *out) {
    s32 ready[20];
    struct VidcomicFidgetSlots *slot;
    s32 count = 0;
    s32 i;
    f32 total_chance;
    f32 roll;
    struct Hero *vidcomic_hero = &hero_short;

    if (vidcomic_hero->fidget_cooldown != 0) {
        return 0;
    }
    if ((hero_pad->held & 0x20) && vidcomic_hero->vidcomic_ammo != 0) {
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
        struct VidcomicFidgetSlots *q = &vidcomic_fidget_slots[ready[i]];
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


extern struct CollResult coll_result;
extern s32 hero_wall_probe(f32 *out, f32 scale, f32 amount);
extern s32 hero_was_in_state_within(s32, s32);
extern f32 angle_between(f32, f32);

/* Returns 1 when the vid-comic hero is at least 0.5 above the ground and has a wall close ahead
   that faces him (probably the test for a wall jump); the probe reaches farther just after state
   0xA7 or 0xA9. */
s32 vidcomic_wall_jump_ready(void) {
    f32 distance[4];
    f32 reach;

    if (hero.ground_clearance < 0.5f) {
        return 0;
    }
    if (!hero_wall_probe(distance, 0.3f, 2.0f)) {
        return 0;
    }
    reach = 4.0f;
    if (hero.state == 0xA7 || hero_was_in_state_within(0xA7, 0x4B)) {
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
    if (angle_between(fast_atan2(coll_result.normal.x, coll_result.normal.y), hero.rot.z) < 1.5707964f) {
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

typedef struct VidcomicHeroZipLineView {
    u8 pad0[0x204];
    s16 zipline_lockout;
    u8 pad1[0x670 - 0x206];
    vu0_v4 zip_found_point;
    u8 pad1b[0x690 - 0x680];
    s32 zip_spline;
    s32 zip_segment;
    f32 zip_position;
    s32 zipline_found;
    u8 pad2[0x6AC - 0x6A0];
    s32 zip_rail_flags;
    u8 pad3[0x25CC - 0x6B0];
    s32 state_type;
} VidcomicHeroZipLineView;

extern s32 rail_nearest(vu0_v4 *, s32 *, vu0_v4 *, s32 *, f32 *, s32 *, s32, s32, s32);

/* While the hero is falling or jumping and the zip line timer is clear, looks for a rail near
   the point above his head and, if it is within about 1 unit in height, records it as the found
   zip line. */
void vidcomic_find_zipline(void) {
    vu0_v4 head_pos;
    vu0_v4 rail_pos;
    s32 rail_index;
    s32 rail_segment;
    f32 rail_param;
    s32 rail_flags;
    f32 height_gap;

    ((VidcomicHeroZipLineView *)&(*(struct Hero *)&hero))->zipline_found = 0;
    if (hero.zipline_lockout != 0) {
        return;
    }
    hero_point_local((s32)&head_pos, 0.0f, 0.0f, 2.3f, 1);
    if (hero.state_type == 4 || hero.state_type == 2) {
        if (rail_nearest(&head_pos, &rail_index, &rail_pos, &rail_segment, &rail_param, &rail_flags, 0, 0, 1) != 0) {
            height_gap = head_pos.z - rail_pos.z;
            if (-1.1f < height_gap && height_gap < 1.0f) {
                *(vu0_v4 *)&hero.zip_found_point = rail_pos;
                *(s32 *)&hero.zip_spline = rail_index;
                hero.zip_segment = rail_segment;
                hero.zip_position = rail_param;
                ((VidcomicHeroZipLineView *)&(*(struct Hero *)&hero))->zip_rail_flags = rail_flags;
                ((VidcomicHeroZipLineView *)&(*(struct Hero *)&hero))->zipline_found = 1;
            }
        }
    }
}
/* localdecomp:end func_L30_004E5F58 */

/* localdecomp:start func_L30_004E6068 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    f32 unk_80;
    u8 pad84[4];
    f32 unk_88;
    u8 pad8C[0x1E0 - 0x8C];
    s16 land_lockout;
    u8 pad1E2[0x25C4 - 0x1E2];
    s32 state;
    u8 pad25C8[0x2840 - 0x25C8];
    f32 unk_2840;
} VidcomicHeroPathView;
extern s32 level_rail_count;
extern LevelRail *level_rails;

/* In states 0x9A to 0x9C and 0xA2, returns the upright path (first and last point at the same x)
   that the hero stands against: x within 0.8, height between its ends, and his yaw within 30
   degrees of pi/2. Returns 0 otherwise. */
struct LevelRailsSpline *vidcomic_find_climb_path(void) {
    s32 i;
    s32 last;
    struct LevelRailsSpline *path;
    Vec4f *last_base;

    if (hero.land_lockout != 0) return 0;
    if ((u32)(hero.state - 0x9A) >= 2 && hero.state != 0xA2 && hero.state != 0x9C) return 0;
    for (i = 0; i < level_rail_count; i++) {
        path = level_rails[i].data;
        if (path->unk_00 == 0) continue;
        last = path->unk_00 - 1;
        last_base = (Vec4f *)path + last;
        if (1.0f < fabs_asm(path->x - last_base[1].x)) continue;
        if (fabs_asm(path->x - hero.pos.x) < 0.8f) {
            if (hero.pos.z < last_base[1].z - 0.5f) {
                if (path->z - 0.5f < hero.pos.z) {
                    if (angle_between(((VidcomicHeroPathView *)&(*(struct Hero *)&hero))->unk_2840, DEG_TO_RAD(90.0f)) < DEG_TO_RAD(30.0f)) return path;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L30_004E6068 */
