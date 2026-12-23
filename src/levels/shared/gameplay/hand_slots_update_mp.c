#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0063EE68.c, which this file was cut from */
extern void hand_slots_update_mp(u8 *);

/* localdecomp:start func_L39_006439E0 */
/* same code as `hand_slots_update` (src/levels/shared/L01_004E7338.c), the single-player levels' copy */
typedef struct { u8 p0[0xC]; u8 bC; } HandItemClassView;
typedef struct { u8 p0[0x20]; u8 b20; u8 p21[3]; HandItemClassView *w24; u8 p28[0x1B]; u8 b43; u8 p44[0x1C]; u8 b60; u8 p61[3]; void (*w64)(void *); } HandItemMoby;
typedef struct { u8 p0[0x3C]; void (*f3C)(void *, s32); } HandSlotsHeroVtable;
typedef struct { u8 p0[0x450]; HandItemMoby *obj; u8 p454[0x17]; u8 b46B; u8 p46C[4]; s32 w470; s32 w474; s32 w478; } HeroSlotUpdateView;
typedef struct { u8 p0[0x14]; HandSlotsHeroVtable *vt; u8 p18[0x12F8]; s32 w1310; u8 p1314[0x700]; u8 b1A14; } HandSlotsHeroView;
extern s32 mp_menu_frame_count;
extern void hero_item_switch_mp(void *, s32);
extern void hero_item_slot_remove_mp(u8 *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Multiplayer form of hand_slots_update: runs the six item slots (0x50 bytes each from +0x450).
   An equipped slot is updated and may start its moby's animation blend, a leaving slot is
   removed, and then the moby's own update is called, except for slot 5 and hidden or dead mobys. */
void hand_slots_update_mp(u8 *ratchet) {
    HandSlotsHeroView *self = (HandSlotsHeroView *)ratchet;
    s32 i;
    for (i = 0; i < 6; i++) {
        HeroSlotUpdateView *slot = (HeroSlotUpdateView *)((u8 *)self + i * 0x50);
        HandItemMoby *item = slot->obj;
        if (item != 0) {
            switch (slot->w474) {
            case 2:
                slot->w470++;
                hero_item_switch_mp(self, i);
                if ((item->b60 & 2) && item->b43 == 0 && item->w24->bC >= 2)
                    moby_anim_blend(item, 1, 0, 2);
                break;
            case 3:
                slot->b46B++;
                if ((item->b60 & 2) || i == 1 || i == 0)
                    hero_item_slot_remove_mp((u8 *)self, i, mp_menu_frame_count + 2);
                break;
            }
            self->vt->f3C(self, i);
            if (self->w1310 == 2 && self->b1A14 != 0 && i == 0 && ((HeroSlotUpdateView *)self)->w478 != 10)
                continue;
            if (item != 0 && item->b20 != 0xFE && item->b20 != 0xFD && i != 5 && item->w64 != 0)
                item->w64(item);
        } else {
            hero_item_switch_mp(self, i);
        }
    }
}
/* localdecomp:end func_L39_006439E0 */

/* localdecomp:start func_L39_00643B98 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00643B98;
typedef union { u8 b[8]; u32 w[2]; } ItemGlowScrambleBuf;
typedef struct {
    u8 pad0[0x34];
    u8 f34;
    u8 pad35[0x78 - 0x35];
    s32 f78;
} GlowItemMoby;
typedef struct {
    u8 pad0[0x450];
    GlowItemMoby *obj;
    u8 pad454[0x470 - 0x454];
    s32 f470;
    u8 pad474[4];
    s32 f478;
    f32 f47C;
    u8 pad480[0x19E4 - 0x480];
    u8 b19E4;
    u8 pad19E5[0x1A07 - 0x19E5];
    u8 b1A07;
} HeroItemGlowView;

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
void hero_item_glow_mp(u8 *hero_data) {
    HeroItemGlowView *ratchet = (HeroItemGlowView *)hero_data;
    GlowItemMoby *item;
    s32 alpha;

    if (ratchet->obj != 0 && !DecEq_00643B98(&ratchet->b19E4, 0x63)) {
        item = ratchet->obj;
        if ((item->f34 ^ 1) & 1) {
            if (ratchet->f470 >= 0x13) {
                V4_00643B98 offset;
                V4_00643B98 unused;
                alpha = ratchet->f470 - 12;
                if (alpha > 0x40) alpha = 0x40;
                if (alpha < 0) alpha = 0;
                alpha = (alpha << 24) | 0xFFFFFF;
                switch (ratchet->f478) {
                case 5:
                    ratchet->f47C = angle_add(ratchet->f47C, 0.06283186f);
                    item->f78 = colour_lerp(0xFF00FFFF, 0xFF104080, fast_sin(ratchet->f47C) * 0.5f + 0.5f);
                    *(u128_t *)&offset = 0;
                    offset.x = 0.333f;
                    offset.y = -0.05f;
                    particle_spawn_on_moby(&offset, (s32)item, item->f78 & 0x35FFFFFF, -1, 1, 2, 73500.0f, 0.15f, 0, -1, 1.0f, 0, 0);
                    break;
                case 1:
                    *(u128_t *)&offset = 0;
                    offset.x = 0.195f;
                    offset.y = -0.317f;
                    if (ratchet->b1A07 != 0) {
                        s32 r, m;
                        ratchet->f47C = angle_add(ratchet->f47C, 0.13962635f);
                        r = colour_lerp(item->f78, colour_lerp(0xFF0040FF, 0xFF10BEBE, fast_sin(ratchet->f47C) * 0.5f + 0.5f), 0.264f);
                        item->f78 = r;
                        m = 0x32FFFFFF;
                        if (alpha < m) m = alpha;
                        particle_spawn_on_moby(&offset, (s32)item, r & m, -1, 1, 2, 50400.0f, 0.15f, 0, -1, 1.0f, 0, 0);
                    } else {
                        s32 r, m;
                        ratchet->f47C = angle_add(ratchet->f47C, 0.048869222f);
                        r = colour_lerp(item->f78, colour_lerp(0xFF0028C8, 0xFF10B4B4, fast_sin(ratchet->f47C) * 0.5f + 0.5f), 0.18f);
                        item->f78 = r;
                        m = 0x38FFFFFF;
                        if (alpha < m) m = alpha;
                        particle_spawn_on_moby(&offset, (s32)item, r & m, -1, 1, 2, 50400.0f, 0.15f, 0, -1, 1.0f, 0, 0);
                    }
                    break;
                case 2:
                    ratchet->f47C = angle_add(ratchet->f47C, 0.06981318f);
                    item->f78 = colour_lerp(0xFFDFDFDF, 0xFF20205F, fast_sin(ratchet->f47C) * 0.5f + 0.5f);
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

typedef int Q_00643F50 __attribute__((mode(TI)));
typedef struct {
    Q_00643F50 pos;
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
typedef struct {
    u8 pad0[0xA];
    s8 b0A;
    s8 b0B;
    u8 pad1[0x21 - 0xC];
    s8 b21;
    u8 pad2[0x80 - 0x22];
} MpWeaponRow;

extern MpWeaponRow mp_weapon_table[];
extern s32 slot0_item_pose_joints_mp[];
extern s32 paired_item_first_joints_mp[];
extern s32 paired_item_second_joints_mp[];
extern void matrix_to_angles(void *, void *);
extern void moby_anim_advance(void *);
extern void moby_update_bounds(void *);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern s32 hero_slot_has_paired_item_mp(char *, s32);
extern void copy_matrix_rows3(void *, void *);
extern void build_pose_frame_mp(s32, s32 *, void *, u8 *, s32);
typedef void (*Fn6445F8_00643F50)(s32, s32 *, void *, u8 *, s32, u8 *);
extern void hero_hand_smooth_mp(u8 *, u8 *, u8 *, s32);
extern void moby_joint_matrix(void *, s32, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern s32 hero_held_item_mp(void *);
extern void mat4_from_mat3(void *, void *);

/* Returns the item id of an equipped item slot, else -1. s is the hero for slot 0, or the hero
   plus 0x50 per slot. */
static __inline__ s32 Sub_00643F50(u8 *slot) {
    if (*(s32 *)(slot + 0x474) == 2) {
        return *(s32 *)(slot + 0x478);
    }
    return -1;
}

/* Places the mobys of the six item slots on the hero's attach matrices and animates them; target
   defaults to the hero's moby. A detached slot (+0x46A) only records its attach point, and the
   item of the moby at +0x251C follows the hand in slot states 10 and 11. */
void hero_place_item_mobys_mp(u8 *ratchet, u8 *target)
{
    vu0_v4 mat[4];
    u8 *slot;
    u8 *item;
    u8 *p;
    MpWeaponRow *weapon;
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
        target = *(u8 **)(ratchet + 0x2524);
    }
    for (i = 0; i < 6; i++) {
        for (part = 0; part < 2 && (part < 1 || i == 1 || i == 3 || i == 4); part = next_part) {
            slot = ratchet + i * 0x50;
            item = *(u8 **)(slot + 0x450);
            if (part == 1) {
                item = *(u8 **)(slot + 0x454);
            }
            next_part = part + 1;
            if (item == 0) {
                goto next;
            }
            *(long *)(item + 0x38) = *(long *)(*(u8 **)(ratchet + 0x2524) + 0x38);
            matrix_index = 0;
            if (i != 0) {
                matrix_index = next_part;
            }
            if (slot[0x46A] != 0) {
                *(Q_00643F50 *)(slot + 0x430) = *(Q_00643F50 *)&((HeroItemPlaceView *)ratchet)->mats[matrix_index].r[3];
                matrix_to_angles(&((HeroItemPlaceView *)ratchet)->mats[matrix_index], &((HeroItemPlaceView *)ratchet)->slots[i].rot);
                moby_anim_advance(item);
                moby_update_bounds(item);
                *(u16 *)(item + 0x34) &= 0xFEFB;
                goto tail;
            }
            *(Q_00643F50 *)(item + 0x10) = *(Q_00643F50 *)&((HeroItemPlaceView *)ratchet)->mats[matrix_index].r[3];
            if (*(s32 *)(ratchet + 0x24AC) != 0) {
                item_id = *(s32 *)(slot + 0x478);
                if (hero_weapon_upgraded_mp(ratchet, item_id)) {
                    MpWeaponRow *tab = mp_weapon_table;
                    weapon = &tab[tab[item_id].b21];
                } else {
                    weapon = &mp_weapon_table[item_id];
                }
                if (weapon->b0B != 0) {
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
            *(u16 *)(item + 0x34) |= 0x106;
            if (posing == 0 && two_handed_pose == 0) {
                moby_anim_advance(item);
            }
            copy_matrix_rows3(item + 0xC0, &((HeroItemPlaceView *)ratchet)->mats[matrix_index]);
            moby_update_bounds(item);
            if ((u32)((*(u8 **)(ratchet + 0x2524))[0x42] - 0x40) < 2) {
                *(f32 *)(item + 0xC) += 1800.0f;
            }
            if (posing != 0) {
                ((Fn6445F8_00643F50)build_pose_frame_mp)((s32)ratchet, slot0_item_pose_joints_mp, ratchet + 0x3D00, *(u8 **)(item + 0x24), 0, target);
                *(u8 **)(item + 0x58) = ratchet + 0x3D00;
                *(u8 **)(item + 0x5C) = ratchet + 0x3D00;
                *(s32 *)(item + 0x44) = 0;
                *(s32 *)(item + 0x40) = 0;
            } else if (two_handed_pose != 0) {
                if (part == 0) {
                    ((Fn6445F8_00643F50)build_pose_frame_mp)((s32)ratchet, joints_first, ratchet + 0x4100, *(u8 **)(item + 0x24), 0, target);
                    *(u8 **)(item + 0x58) = ratchet + 0x4100;
                    *(u8 **)(item + 0x5C) = ratchet + 0x4100;
                } else {
                    ((Fn6445F8_00643F50)build_pose_frame_mp)((s32)ratchet, joints_second, ratchet + 0x4200, *(u8 **)(item + 0x24), 0, target);
                    *(u8 **)(item + 0x58) = ratchet + 0x4200;
                    *(u8 **)(item + 0x5C) = ratchet + 0x4200;
                }
                *(s32 *)(item + 0x44) = 0;
                *(s32 *)(item + 0x40) = 0;
            }
            goto cam;
        special:
            moby_anim_advance(item);
            if (*(s32 *)(ratchet + 0x24AC) == 0 || i != 0) {
                matrix_to_angles(&((HeroItemPlaceView *)ratchet)->mats[matrix_index], item + 0xF0);
            } else {
                hero_hand_smooth_mp(ratchet, item, &((HeroItemPlaceView *)ratchet)->mats[matrix_index], 1);
            }
            moby_update_bounds(item);
            *(u16 *)(item + 0x34) |= 6;
        cam:
            p = *(u8 **)(ratchet + 0x251C);
            if (p != 0) {
                if (*(s32 *)(ratchet + 0x2528) == 0) {
                    u8 *q = ratchet + i * 0x50;
                    if (Sub_00643F50(q) == 10) {
                        *(Q_00643F50 *)(p + 0x10) = *(Q_00643F50 *)&((HeroItemPlaceView *)ratchet)->mats[matrix_index].r[3];
                        copy_matrix_rows3(*(u8 **)(ratchet + 0x251C) + 0xC0, &((HeroItemPlaceView *)ratchet)->mats[matrix_index]);
                        *(u16 *)(item + 0x34) |= 1;
                    } else if (Sub_00643F50(q) == 11) {
                        item_id = 10;
                        if (hero_weapon_upgraded_mp(ratchet, item_id)) {
                            weapon = &mp_weapon_table[mp_weapon_table[item_id].b21];
                        } else {
                            weapon = &mp_weapon_table[item_id];
                        }
                        moby_joint_matrix(*(u8 **)(ratchet + 0x2524), weapon->b0A, mat);
                        *(Q_00643F50 *)(*(u8 **)(ratchet + 0x251C) + 0x10) = *(Q_00643F50 *)&mat[3];
                        copy_matrix_rows3(*(u8 **)(ratchet + 0x251C) + 0xC0, mat);
                    }
                } else {
                    qzero(&mat[0]);
                    mat[0].y += -1.5707964f;
                    mat3_from_euler_vu0(p + 0xC0, mat);
                    *(Q_00643F50 *)(*(u8 **)(ratchet + 0x251C) + 0x10) = *(Q_00643F50 *)(ratchet + 0xA0);
                }
                item_in_hand = hero_held_item_mp(ratchet);
                if ((u32)(item_in_hand - 10) >= 2 && item_in_hand != -1) {
                    c = 1;
                    ratchet[0x1A0E] = c;
                }
            }
        tail:
            if (i == 0) {
                mat4_from_mat3(ratchet + 0x1380, item + 0xC0);
                *(Q_00643F50 *)(ratchet + 0x13B0) = *(Q_00643F50 *)(item + 0x10);
            }
        next:;
        }
    }
}
/* localdecomp:end func_L39_00643F50 */
