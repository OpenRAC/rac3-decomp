#ifndef STRUCTS_WEAPON_H
#define STRUCTS_WEAPON_H

/*
 * A row of the weapon table: 0xF0 bytes per item and level (V1 to Omega), static data in each
 * story level's program (on NTSC-U Veldin at 0x2C5640). item_weapon_rows (D_001425C0) holds each
 * item's current row; levelling up follows next_row.
 *
 * From open-rac-engine (GPL-3.0-or-later; THIRD_PARTY_NOTICES.md), docs/research/weapons.md at
 * c9306a5, "The weapon row": read in UYA NTSC-U's code and data. R&C3 and UYA are one game, so the
 * layout holds for PAL. Only the fields it names; gaps are pad_*.
 */

#include "common.h"

struct WeaponRow {
    /* 0x000 */ u8 is_weapon; /* 1 for a weapon */
    /* 0x001 */ u8 level; /* 0-7, V1 ... Omega */
    /* 0x002 */ u8 unk_02[2]; /* not read */
    /* 0x004 */ u32 name_text; /* text number of the name */
    /* 0x008 */ u32 slot; /* 0 hand, 1 feet, 3 back, 4 body, 6 a camera option */
    /* 0x00C */ s32 matrix_slot; /* hero matrix its moby goes on: 6 Miniturret Glove, else 0 */
    /* 0x010 */ s32 moby_class[2]; /* classes spawned for it in hand, -1 none */
    /* 0x018 */ u8 hold_type; /* 0 none, 1 one hand, 2 both hands */
    /* 0x019 */ u8 unk_19[0xB];
    /* 0x024 */ s32 fire_anim; /* firing animation, whole body */
    /* 0x028 */ s32 fire_anim_arms; /* arms only */
    /* 0x02C */ s32 fire_anim_arms_crouch; /* arms only, in state type HERO_TYPE_CROUCH */
    /* 0x030 */ u8 firing_held; /* copied to the hero's firing_held when firing */
    /* 0x031 */ u8 unk_31[3];
    /* 0x034 */ u16 ammo_text_many; /* "Got %d ... ammo" for several rounds */
    /* 0x036 */ u16 ammo_text_one; /* the same for one round */
    /* 0x038 */ u16 icon; /* icon on the HUD and the quick-select ring, 0 none */
    /* 0x03A */ u16 ammo_model; /* a placed ammo pickup of this class fills the gun */
    /* 0x03C */ u8 unk_3C[2];
    /* 0x03E */ u16 vendor_text; /* vendor description */
    /* 0x040 */ u8 unk_40[4];
    /* 0x044 */ u16 tier_text; /* name of the tier (V1-V4 share one, V5 and up another) */
    /* 0x046 */ s16 next_row; /* next level's row, 0 at the end */
    /* 0x048 */ s16 prev_row; /* previous level's row, 0 at the start */
    /* 0x04A */ u8 unk_4A[2];
    /* 0x04C */ f32 shot_speed; /* projectile speed in units per second */
    /* 0x050 */ f32 shots_per_second; /* for the guns whose code reads it */
    /* 0x054 */ u8 unk_54[0x14];
    /* 0x068 */ s32 xp_next; /* total XP at which it leaves this level, 0 none */
    /* 0x06C */ f32 damage; /* read by every weapon's code */
    /* 0x070 */ f32 damage_more[3]; /* further damages, per weapon (the wrench's jump attack) */
    /* 0x07C */ s32 price; /* in bolts, on the V1 row (the Mega upgrade's on its row) */
    /* 0x080 */ u8 unk_80[4];
    /* 0x084 */ u16 round_price; /* one round at the vendor */
    /* 0x086 */ u16 round_price_kind4; /* the same at vendor kind 4 */
    /* 0x088 */ u16 pickup_rounds; /* rounds in each pickup an ammo crate throws out */
    /* 0x08A */ u16 max_ammo; /* 0 means no ammo used */
    /* 0x08C */ u8 unk_8C[2];
    /* 0x08E */ u16 start_ammo; /* ammo when first given */
    /* 0x090 */ u8 unk_90[0x40];
    /* 0x0D0 */ s32 level_up_text; /* message on reaching this level */
    /* 0x0D4 */ u8 unk_D4[0x1C];
};

#endif /* STRUCTS_WEAPON_H */
