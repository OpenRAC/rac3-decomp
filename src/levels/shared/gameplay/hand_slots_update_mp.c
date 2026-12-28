#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_weapons.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* declared by functions of L39_0063EE68.c, which this file was cut from */
extern void hand_slots_update_mp(struct MpHero *);

/* localdecomp:start func_L39_006439E0 */
/* same code as `hand_slots_update` (src/levels/shared/hero/hero_joint_and_point_effects.c), the single-player levels' copy */
typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ u8 unk_0C;
} HandItemClassView;
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[3];
    /* 0x24 */ HandItemClassView *pclass;
    /* 0x28 */ u8 unk_28[0x1B];
    /* 0x43 */ u8 cur_seq;
    /* 0x44 */ u8 unk_44[0x1C];
    /* 0x60 */ u8 anim_flags;
    /* 0x61 */ u8 unk_61[3];
    /* 0x64 */ void (*unk_64)(void *);
} HandSlotsUpdateHandItemMoby;
typedef struct {
    /* 0x00 */ u8 unk_00[0x3C];
    /* 0x3C */ void (*unk_3C)(void *, s32);
} HandSlotsHeroVtable;
typedef struct {
    /* 0x000 */ u8 unk_00[0x450];
    /* 0x450 */ HandSlotsUpdateHandItemMoby *obj;
    /* 0x454 */ u8 unk_454[0x17];
    /* 0x46B */ u8 unk_46B;
    /* 0x46C */ u8 unk_46C[4];
    /* 0x470 */ s32 unk_470;
    /* 0x474 */ s32 unk_474;
    /* 0x478 */ s32 unk_478;
} HeroSlotUpdateView;
typedef struct {
    /* 0x0000 */ u8 unk_00[0x14];
    /* 0x0014 */ HandSlotsHeroVtable *vt;
    /* 0x0018 */ u8 unk_18[0x12F8];
    /* 0x1310 */ s32 unk_1310;
    /* 0x1314 */ u8 unk_1314[0x700];
    /* 0x1A14 */ u8 unk_1A14;
} HandSlotsHeroView;
extern s32 mp_menu_frame_count;
extern void hero_item_switch_mp(void *, s32);
extern void hero_item_slot_remove_mp(u8 *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Multiplayer form of hand_slots_update: runs the six item slots (0x50 bytes each from +0x450).
   An equipped slot is updated and may start its moby's animation blend, a leaving slot is
   removed, and then the moby's own update is called, except for slot 5 and hidden or dead mobys. */
void hand_slots_update_mp(struct MpHero *ratchet) {
    HandSlotsHeroView *self = (HandSlotsHeroView *)ratchet;
    s32 i;
    for (i = 0; i < 6; i++) {
        HeroSlotUpdateView *slot = (HeroSlotUpdateView *)((u8 *)self + i * 0x50);
        HandSlotsUpdateHandItemMoby *item = slot->obj;
        if (item != 0) {
            switch (slot->unk_474) {
            case 2:
                slot->unk_470++;
                hero_item_switch_mp(self, i);
                if ((item->anim_flags & 2) && item->cur_seq == 0 && item->pclass->unk_0C >= 2)
                    moby_anim_blend(item, 1, 0, 2);
                break;
            case 3:
                slot->unk_46B++;
                if ((item->anim_flags & 2) || i == 1 || i == 0)
                    hero_item_slot_remove_mp((u8 *)self, i, mp_menu_frame_count + 2);
                break;
            }
            self->vt->unk_3C(self, i);
            if (self->unk_1310 == 2 && self->unk_1A14 != 0 && i == 0 && ((HeroSlotUpdateView *)self)->unk_478 != 10)
                continue;
            if (item != 0 && item->state != 0xFE && item->state != 0xFD && i != 5 && item->unk_64 != 0)
                item->unk_64(item);
        } else {
            hero_item_switch_mp(self, i);
        }
    }
}
/* localdecomp:end func_L39_006439E0 */

/* localdecomp:start func_L39_00643B98 */

extern u8 hero_value_decode_table[];
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void particle_spawn_on_moby(void *, s32, s32, s32, s32, s32, f32, f32, s32, s32, f32, s32, s32);

/* Decodes the protected 32-bit value whose one-byte handle is at handle: gathers eight bytes
   from the table and removes the XOR mask made from the handle's address. An empty handle gives
   0. */
static __inline__ s32 Dec_00643B98(u8 *handle) {
    ItemGlowScrambleBuf buf;
    
    u8 *d;
    long t;
    s32 x = 0;
    s32 n;
    s32 m;
    s32 k;
    s32 i;

    t = *handle;
    if (t != 0) {
        n = *handle;
        m = n + 1;
        k = ((s32)handle - n) & 7;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        buf.w[0] ^= (u32)handle;
        buf.w[1] ^= buf.w[0];
        x = buf.w[1];
    }
    return x;
}

/* Returns whether the protected value at handle equals value. */
static __inline__ s32 DecEq_00643B98(u8 *handle, s32 value) {
    return Dec_00643B98(handle) == value;
}

/* Pulses the glow color of the moby in item slot 0 and adds glow particles to it, with colors
   and rates that depend on the item id. It fades in from slot time 0x13 and does nothing in hero
   state 0x63. */
void hero_item_glow_mp(struct HeroEquipItemsRecord *hero_data) {
    HeroItemGlowView *ratchet = (HeroItemGlowView *)hero_data;
    GlowItemMoby *item;
    s32 alpha;

    if (ratchet->obj != 0 && !DecEq_00643B98(&ratchet->state, 0x63)) {
        item = ratchet->obj;
        if ((item->unk_34 ^ 1) & 1) {
            if (ratchet->unk_470 >= 0x13) {
                vu0_v4 offset;
                vu0_v4 unused;
                alpha = ratchet->unk_470 - 12;
                if (alpha > 0x40) alpha = 0x40;
                if (alpha < 0) alpha = 0;
                alpha = (alpha << 24) | 0xFFFFFF;
                switch (ratchet->item_in_hand) {
                case 5:
                    ratchet->unk_47C = angle_add(ratchet->unk_47C, 0.06283186f);
                    item->color = colour_lerp(0xFF00FFFF, 0xFF104080, fast_sin(ratchet->unk_47C) * 0.5f + 0.5f);
                    *(vu0_q *)&offset = 0;
                    offset.x = 0.333f;
                    offset.y = -0.05f;
                    particle_spawn_on_moby(&offset, (s32)item, item->color & 0x35FFFFFF, -1, 1, 2, 73500.0f, 0.15f, 0, -1, 1.0f, 0, 0);
                    break;
                case 1:
                    *(vu0_q *)&offset = 0;
                    offset.x = 0.195f;
                    offset.y = -0.317f;
                    if (ratchet->firing != 0) {
                        s32 r, m;
                        ratchet->unk_47C = angle_add(ratchet->unk_47C, 0.13962635f);
                        r = colour_lerp(item->color, colour_lerp(0xFF0040FF, 0xFF10BEBE, fast_sin(ratchet->unk_47C) * 0.5f + 0.5f), 0.264f);
                        item->color = r;
                        m = 0x32FFFFFF;
                        if (alpha < m) m = alpha;
                        particle_spawn_on_moby(&offset, (s32)item, r & m, -1, 1, 2, 50400.0f, 0.15f, 0, -1, 1.0f, 0, 0);
                    } else {
                        s32 r, m;
                        ratchet->unk_47C = angle_add(ratchet->unk_47C, 0.048869222f);
                        r = colour_lerp(item->color, colour_lerp(0xFF0028C8, 0xFF10B4B4, fast_sin(ratchet->unk_47C) * 0.5f + 0.5f), 0.18f);
                        item->color = r;
                        m = 0x38FFFFFF;
                        if (alpha < m) m = alpha;
                        particle_spawn_on_moby(&offset, (s32)item, r & m, -1, 1, 2, 50400.0f, 0.15f, 0, -1, 1.0f, 0, 0);
                    }
                    break;
                case 2:
                    ratchet->unk_47C = angle_add(ratchet->unk_47C, 0.06981318f);
                    item->color = colour_lerp(0xFFDFDFDF, 0xFF20205F, fast_sin(ratchet->unk_47C) * 0.5f + 0.5f);
                    break;
                case 4:
                    break;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_00643B98 */

/* localdecomp:start func_L39_00643F50 */
#include "vu0.h"

typedef struct {
    vu0_q pos;
    vu0_v4 rot;
    u8 *obj[2];
    u8 pad28[0x3A - 0x28];
    u8 active;
    u8 pad3B[0x44 - 0x3B];
    s32 mode;
    s32 id;
    u8 pad4C[0x50 - 0x4C];
} HeroItemAttachSlot;
typedef struct {
    vu0_v4 r[4];
} ItemAttachMatrix;
typedef struct {
    u8 pad0[0x430];
    HeroItemAttachSlot slots[6];
    u8 pad610[0x640 - 0x610];
    ItemAttachMatrix mats[7];
} HeroItemPlaceView;

extern struct MpWeaponTable mp_weapon_table[];
extern s32 slot0_item_pose_joints_mp[];
extern s32 paired_item_first_joints_mp[];
extern s32 paired_item_second_joints_mp[];
extern void matrix_to_angles(void *, void *);
extern void moby_anim_advance(void *);
extern void moby_update_bounds(void *);
extern s32 hero_weapon_upgraded_mp(struct MpHero *, s32);
extern s32 hero_slot_has_paired_item_mp(char *, s32);
extern void copy_matrix_rows3(void *, void *);
extern void build_pose_frame_mp(s32, s32 *, void *, u8 *, s32);
typedef void (*Fn6445F8_00643F50)(s32, s32 *, void *, u8 *, s32, u8 *);
extern void hero_hand_smooth_mp(struct MpHero *, struct HeroHandSmoothRecord *, u8 *, s32);
extern void moby_joint_matrix(void *, s32, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern s32 hero_held_item_mp(void *);
extern void mat4_from_mat3(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} HandSlotsUpdateMpData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} MpHeroUnk251C;



/* Returns the item id of an equipped item slot, else -1. s is the hero for slot 0, or the hero
   plus 0x50 per slot. */
static __inline__ s32 Sub_00643F50(struct MpHero *slot) {
    if (slot->unk_474 == 2) {
        return slot->item_in_hand;
    }
    return -1;
}

/*
 * Places the mobys of the six item slots on the hero's attach matrices and animates them; target
 * defaults to the hero's moby. A detached slot only records its attach point, and the item of the
 * moby follows the hand in slot states 10 and 11.
 */
void hero_place_item_mobys_mp(struct MpHero *ratchet, u8 *target)
{
    vu0_v4 mat[4];
    struct HeroPlaceItemRecord *slot;
    struct HeroHandSmoothRecord *item;
    u8 *p;
    struct MpWeaponTable *weapon;
    s32 i;
    s32 part;
    s32 next_part;
    s32 matrix_index;
    s32 item_id;
    s32 t;
    s32 posing;
    s32 c;
    s32 two_handed_pose;
    s32 item_in_hand;
    s32 *joints_first = paired_item_first_joints_mp;
    s32 *joints_second = paired_item_second_joints_mp;

    if (target == 0) {
        target = (u8 *)ratchet->body_moby;
    }
    for (i = 0; i < 6; i++) {
        for (part = 0; part < 2 && (part < 1 || i == 1 || i == 3 || i == 4); part = next_part) {
            slot = (u8 *)ratchet + i * 0x50;
            item = slot->item_450;
            if (part == 1) {
                item = slot->item_454;
            }
            next_part = part + 1;
            if (item == 0) {
                goto next;
            }
            item->light = ratchet->body_moby->light;
            matrix_index = 0;
            if (i != 0) {
                matrix_index = next_part;
            }
            if (slot->unk_46A != 0) {
                *(vu0_q *)&slot->unk_430 = *(vu0_q *)&((HeroItemPlaceView *)ratchet)->mats[matrix_index].r[3];
                matrix_to_angles(&((HeroItemPlaceView *)ratchet)->mats[matrix_index], &((HeroItemPlaceView *)ratchet)->slots[i].rot);
                moby_anim_advance(item);
                moby_update_bounds(item);
                item->unk_34 &= 0xFEFB;
                goto tail;
            }
            *(vu0_q *)&item->unk_10 = *(vu0_q *)&((HeroItemPlaceView *)ratchet)->mats[matrix_index].r[3];
            if (ratchet->unk_24AC != 0) {
                item_id = slot->item_id;
                if (hero_weapon_upgraded_mp(ratchet, item_id)) {
                    struct MpWeaponTable *tab = mp_weapon_table;
                    weapon = &tab[tab[item_id].mp_weapon_index2];
                } else {
                    weapon = &mp_weapon_table[item_id];
                }
                if (weapon->tag != 0) {
                    goto special;
                }
            }
            posing = 0;
            if (i == 0) {
                t = Sub_00643F50(ratchet);
                if (t == 6 || t == 12) {
                    c = 1;
                } else {
                    c = 0;
                }
                if (c != 0) {
                    posing = 1;
                }
            }
            two_handed_pose = hero_slot_has_paired_item_mp((char *)ratchet, i);
            item->unk_34 |= 0x106;
            if (posing == 0 && two_handed_pose == 0) {
                moby_anim_advance(item);
            }
            copy_matrix_rows3(&item->unk_C0, &((HeroItemPlaceView *)ratchet)->mats[matrix_index]);
            moby_update_bounds(item);
            if ((u32)(ratchet->body_moby->prev_seq - 0x40) < 2) {
                item->unk_0C += 1800.0f;
            }
            if (posing != 0) {
                ((Fn6445F8_00643F50)build_pose_frame_mp)((s32)ratchet, slot0_item_pose_joints_mp, &ratchet->unk_257C[6020], item->unk_24, 0, target);
                item->unk_58 = &ratchet->unk_257C[6020];
                item->unk_5C = &ratchet->unk_257C[6020];
                item->unk_44 = 0;
                item->unk_40 = 0;
            } else if (two_handed_pose != 0) {
                if (part == 0) {
                    ((Fn6445F8_00643F50)build_pose_frame_mp)((s32)ratchet, joints_first, &ratchet->unk_257C[7044], item->unk_24, 0, target);
                    item->unk_58 = &ratchet->unk_257C[7044];
                    item->unk_5C = &ratchet->unk_257C[7044];
                } else {
                    ((Fn6445F8_00643F50)build_pose_frame_mp)((s32)ratchet, joints_second, &ratchet->unk_257C[7300], item->unk_24, 0, target);
                    item->unk_58 = &ratchet->unk_257C[7300];
                    item->unk_5C = &ratchet->unk_257C[7300];
                }
                item->unk_44 = 0;
                item->unk_40 = 0;
            }
            goto cam;
        special:
            moby_anim_advance(item);
            if (ratchet->unk_24AC == 0 || i != 0) {
                matrix_to_angles(&((HeroItemPlaceView *)ratchet)->mats[matrix_index], &item->rotation);
            } else {
                hero_hand_smooth_mp(ratchet, item, &((HeroItemPlaceView *)ratchet)->mats[matrix_index], 1);
            }
            moby_update_bounds(item);
            item->unk_34 |= 6;
        cam:
            p = (u8 *)ratchet->unk_251C;
            if (p != 0) {
                if (ratchet->vehicle == 0) {
                    u8 *q = (u8 *)ratchet + i * 0x50;
                    if (Sub_00643F50(q) == 10) {
                        ((HandSlotsUpdateMpData *)p)->unk_10 = *(vu0_q *)&((HeroItemPlaceView *)ratchet)->mats[matrix_index].r[3];
                        copy_matrix_rows3((u8 *)ratchet->unk_251C + 0xC0, &((HeroItemPlaceView *)ratchet)->mats[matrix_index]);
                        item->unk_34 |= 1;
                    } else if (Sub_00643F50(q) == 11) {
                        item_id = 10;
                        if (hero_weapon_upgraded_mp(ratchet, item_id)) {
                            weapon = &mp_weapon_table[mp_weapon_table[item_id].mp_weapon_index2];
                        } else {
                            weapon = &mp_weapon_table[item_id];
                        }
                        moby_joint_matrix(ratchet->body_moby, weapon->unk_0A, mat);
                        ((MpHeroUnk251C *)ratchet->unk_251C)->unk_10 = *(vu0_q *)&mat[3];
                        copy_matrix_rows3((u8 *)ratchet->unk_251C + 0xC0, mat);
                    }
                } else {
                    qzero(&mat[0]);
                    mat[0].y += -DEG_TO_RAD(90.0f);
                    mat3_from_euler_vu0(p + 0xC0, mat);
                    ((MpHeroUnk251C *)ratchet->unk_251C)->unk_10 = *(vu0_q *)&ratchet->position;
                }
                item_in_hand = hero_held_item_mp(ratchet);
                if ((u32)(item_in_hand - 10) >= 2 && item_in_hand != -1) {
                    c = 1;
                    ratchet->no_hold = c;
                }
            }
        tail:
            if (i == 0) {
                mat4_from_mat3(ratchet->unk_1380, &item->unk_C0);
                ratchet->unk_13B0 = item->unk_10;
            }
        next:;
        }
    }
}
/* localdecomp:end func_L39_00643F50 */
