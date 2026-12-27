#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_hero_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_hero.h"
#include "structs/weapon.h"
#include "structs/hero_types.h"

/*
 * NTSC-U version of `hero_place_item_mobys` in src/levels/shared/hero/hero_find_rail.c: the glow's
 * period is 120 counts of D_L01_001DFBC0 where PAL's is 100 (random_range and the float range_f,
 * PAL's `hundred`), the same time at 60 Hz as PAL's at 50 Hz.
 */
/* localdecomp:start func_L01_004E7FD8 */
extern struct Hero hero_us;
extern u8 *hero_moby[];
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern s32 game_mode_current_us;
extern s32 D_L01_001DFBC0_004E7FD8;
__asm__(".extern D_L01_001DBD70_004E7FD8, 4");
extern s32 D_L01_001DBD70_004E7FD8;
extern u8 D_L01_002F4530[];
extern u8 D_L01_00251500[];
extern u8 hero_prop_pose_buffer_1_us[];
extern u8 hero_prop_pose_buffer_2_us[];
extern u8 hero_prop_pose_buffer_3_us[];
extern u8 D_L01_001DBDA0_004E7FD8[];
extern u8 D_L01_001DBDB0[];
extern u8 D_L01_001DBDC8[];
typedef int s64_X __attribute__((mode(DI)));
extern struct HeroAttachMats hero_attach_mats[];
typedef struct H_4EBDA8_row {
    u8 pad_0[0x0C];
    s32 attach;
    u8 pad_10[0x18 - 0x10];
    s32 hold;
    u8 pad_1C[0xF0 - 0x1C];
} H_4EBDA8_row;
typedef struct H_4EBDA8_moby {
    u8 pad_0[0x10];
    vu0_q pos;
    u8 pad_20[0x24 - 0x20];
    s32 moby_class;
    u8 pad_28[0x2C - 0x28];
    f32 scale;
    u8 pad_30[0x34 - 0x30];
    u16 unk_34;
    u8 pad_36[0x40 - 0x36];
    s32 unk_40;
    s32 unk_44;
    u8 pad_48[0x58 - 0x48];
    u8 *unk_58;
    u8 *unk_5C;
    u8 pad_60[0x78 - 0x60];
    s32 unk_78;
    u8 pad_7C[0xC0 - 0x7C];
    u8 pad_C0[0xF0 - 0xC0];
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
} H_4EBDA8_moby;

extern void moby_anim_advance_us(u8 *);
extern void fe_func_003C7C38(void *);
extern void refresh_moby_spatial_bounds_from_basis_us(u8 *);
extern void copy_matrix_rows3_us(void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 vec_length_xy_us(void *);
extern f32 fe_func_0038D160(f32, f32);
extern f32 fast_sin_us(f32);
extern void matrix_to_angles_us(GatlingVec4 *, GatlingVec4 *);
/* retail passes k in a0 to these three (defined above without a parameter) */
extern s32 hero_slot_holds_item_30_004E7FD8(s32) __asm__("func_L01_004E54A8");
extern s32 hero_slot_holds_item_23_004E7FD8(s32) __asm__("func_L01_004E54D0");
extern s32 hero_slot_holds_hacker_item_004E7FD8(s32) __asm__("func_L01_004E54F8");
extern void moby_joint_matrix_us(u8 *, s32, void *);
extern void *moby_spawn_us(s32, s32);
extern void mat3_normalize_columns(void *);
extern void hero_queue_glow_draw(void);
extern void build_pose_frame(void *, void *, s32, s32, s32);
extern void hero_hand_smooth_us(u8 *, void *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 unk_38;
} HeroPlaceItemMobysMoby;


/* hero_place_item_mobys: puts each item slot's moby on its attach matrix (his joints), and
   the slot's own position and angles from it; the back's Clank and pack are made here.
   Ported from rac2's update_hero_item_mobys_pal (rac2 src/pal/levels/shared/L00_002B0860-cc-g8.c):
   random_range is its function-wide int, the 128-bit copies go through a qcopy helper at rac2's qcopy
   sites (a plain C copy here: retail's lq/sq are scheduled apart), the glow colour has its own local. */
static __inline__ void qcopy_4EBDA8(void *dst, const void *src) {
    *(vu0_q *)dst = *(const vu0_q *)src;
}

/* Puts the mobys of the items that the hero wears or holds on their joints. */
void hero_place_item_mobys_us(s32 moby_arg)
{
    f32 vec[4];
    vu0_q scratch[4];
    f32 f;
    u8 *ratchet_moby;
    s32 k;
    s32 fp;
    s32 mode;
    f32 range_f;
    struct HeroPlaceItemMobysSlot *slot;
    H_4EBDA8_moby *moby;
    s32 mslot;
    s32 a, b, c;
    s32 random_range = 120;
    u8 *joint_mtx;
    struct HeroPlaceItemPack *pack;

    ratchet_moby = (u8 *)moby_arg;
    if (ratchet_moby == 0) {
        ratchet_moby = hero_moby[0];
    }
    range_f = 120.0f;
    for (k = 0; k < 7; k++) {
        mode = game_mode_current_us;
        if (mode == 2 || mode == 6) {
            if (!((k == 2 && hero_us.item_slots[2].item == 0x17) || k == 1 || k == 5 || k == 4)) {
                continue;
            }
        }
        joint_mtx = (u8 *)hero_attach_mats;
        for (fp = 0; fp < 3; fp++) {
            if (fp > 0 && !(k == 1 || k == 3 || k == 4)) {
                break;
            }
            slot = (struct HeroPlaceItemMobysSlot *)((u8 *)&hero_us + k * 0x50);
            moby = slot->unk_1200;
            if (fp == 1) {
                moby = slot->unk_1204;
            } else if (fp == 2) {
                moby = slot->unk_1208;
            }
            if (moby != 0) {
                *(s64_X *)&((HeroPlaceItemMobysMoby *)moby)->unk_38 = *(s64_X *)&hero_us.body_moby->light;
                mslot = ((H_4EBDA8_row *)&weapon_table_l01_us[item_weapon_rows_us[(*(HeroFindRailView *)&hero_us).slot[k].item]])->attach;
                if (k == 1 && fp == 1) {
                    mslot = 3;
                }
                if ((*(HeroFindRailView *)&hero_us).slot[k].thrown != 0) {
                    qcopy_4EBDA8(&(*(HeroFindRailView *)&hero_us).slot[k].pos, &(*(HeroFindRailView *)&hero_us).joint[mslot].unk_30);
                    matrix_to_angles_us((GatlingVec4 *)(mslot * 0x40 + (s32)joint_mtx), (GatlingVec4 *)&(*(HeroFindRailView *)&hero_us).slot[k].rot);
                    moby_anim_advance_us((u8 *)moby);
                    fe_func_003C7C38(moby);
                    moby->unk_34 &= ~4;
                } else {
                    qcopy_4EBDA8((u8 *)moby + 0x10, &(*(HeroFindRailView *)&hero_us).joint[mslot].unk_30);
                    if (D_L01_001DBD70_004E7FD8 == 0 || ((H_4EBDA8_row *)&weapon_table_l01_us[item_weapon_rows_us[(*(HeroFindRailView *)&hero_us).slot[k].item]])->hold == 0) {
                        if (k == 0) {
                            hero_hand_smooth_us((u8 *)moby, (struct HeroAttachMats *)(mslot * 0x40 + (s32)joint_mtx), 0);
                        }
                        a = hero_slot_holds_item_30_004E7FD8(k);
                        b = hero_slot_holds_item_23_004E7FD8(k);
                        c = hero_slot_holds_hacker_item_004E7FD8(k);
                        if (!a && !b && !c) {
                            moby_anim_advance_us((u8 *)moby);
                        }
                        fe_func_003C7C38(moby);
                        copy_matrix_rows3_us((u8 *)moby + 0xC0, (struct HeroAttachMats *)(mslot * 0x40 + (s32)joint_mtx));
                        if (!a && !b && !c) {
                            mat3_normalize_columns((u8 *)moby + 0xC0);
                        }
                        vec[0] = 1.0f;
                        vec[1] = 0.0f;
                        vec[2] = 0.0f;
                        vec_rotate_by_matrix_us(vec, vec, (u8 *)moby + 0xC0);
                        f = vec_length_xy_us(vec);
                        moby->rot_y = -fe_func_0038D160(f, vec[2]);
                        moby->rot_z = fe_func_0038D160(vec[0], vec[1]);
                        refresh_moby_spatial_bounds_from_basis_us((u8 *)moby);
                        moby->unk_34 |= 6;
                        if (a) {
                            build_pose_frame(D_L01_002F4530, D_L01_00251500, moby->moby_class, 0, (s32)ratchet_moby);
                            moby->unk_44 = 0;
                            moby->unk_40 = 0;
                            moby->unk_58 = D_L01_00251500;
                            moby->unk_5C = D_L01_00251500;
                        } else if (b) {
                            build_pose_frame(D_L01_001DBDA0_004E7FD8, hero_prop_pose_buffer_1_us, moby->moby_class, 0, (s32)ratchet_moby);
                            moby->unk_44 = 0;
                            moby->unk_40 = 0;
                            moby->unk_58 = hero_prop_pose_buffer_1_us;
                            moby->unk_5C = hero_prop_pose_buffer_1_us;
                        } else if (c) {
                            if (fp == 0) {
                                build_pose_frame(D_L01_001DBDB0, hero_prop_pose_buffer_2_us, moby->moby_class, 0, (s32)ratchet_moby);
                                moby->unk_58 = hero_prop_pose_buffer_2_us;
                                moby->unk_5C = hero_prop_pose_buffer_2_us;
                            } else {
                                build_pose_frame(D_L01_001DBDC8, hero_prop_pose_buffer_3_us, moby->moby_class, 0, (s32)ratchet_moby);
                                moby->unk_58 = hero_prop_pose_buffer_3_us;
                                moby->unk_5C = hero_prop_pose_buffer_3_us;
                            }
                            moby->unk_44 = 0;
                            moby->unk_40 = 0;
                        }
                    } else {
                        moby_anim_advance_us((u8 *)moby);
                        if (D_L01_001DBD70_004E7FD8 == 0 || k != 0) {
                            matrix_to_angles_us((GatlingVec4 *)(mslot * 0x40 + (s32)joint_mtx), (GatlingVec4 *)((u8 *)moby + 0xF0));
                        } else {
                            hero_hand_smooth_us((u8 *)moby, (struct HeroAttachMats *)(mslot * 0x40 + (s32)joint_mtx), 1);
                        }
                        fe_func_003C7C38(moby);
                        refresh_moby_spatial_bounds_from_basis_us((u8 *)moby);
                        moby->unk_34 |= 6;
                    }
                }
            }
            if (k == 3 && fp == 1 && moby != 0) {
                if ((*(HeroFindRailView *)&hero_us).slot[3].pack == 0) {
                    (*(HeroFindRailView *)&hero_us).slot[3].pack = moby_spawn_us(0x4B4, 0x80);
                    if ((*(HeroFindRailView *)&hero_us).slot[3].pack == 0) {
                        continue;
                    }
                    ((H_4EBDA8_moby *)(*(HeroFindRailView *)&hero_us).slot[3].pack)->unk_78 = (s32)0x801432D7;
                    qcopy_4EBDA8((*(HeroFindRailView *)&hero_us).slot[3].pack + 0x10, &*(vu0_q *)&hero_us.pos);
                    qcopy_4EBDA8((*(HeroFindRailView *)&hero_us).slot[3].pack + 0xF0, &*(vu0_q *)&hero_us.rot);
                    ((struct HeroPlaceItemMobysPack *)(*(HeroFindRailView *)&hero_us).slot[3].pack)->unk_32 = 0x40;
                    (*(HeroFindRailView *)&hero_us).slot[3].pack[0x31] = 1;
                    (*(HeroFindRailView *)&hero_us).slot[3].pack[0x30] = 0;
                    ((struct HeroPlaceItemMobysPack *)(*(HeroFindRailView *)&hero_us).slot[3].pack)->unk_34 = 0;
                    ((H_4EBDA8_moby *)(*(HeroFindRailView *)&hero_us).slot[3].pack)->scale = ((H_4EBDA8_moby *)(*(HeroFindRailView *)&hero_us).slot[3].pack)->scale * 1.3f;
                    fe_func_003C7C38((*(HeroFindRailView *)&hero_us).slot[3].pack);
                    if ((*(HeroFindRailView *)&hero_us).slot[3].pack == 0) {
                        continue;
                    }
                }
                pack = (*(HeroFindRailView *)&hero_us).slot[3].pack;
                if ((pack->unk_34 ^ 1) & 1) {
                    moby_joint_matrix_us((u8 *)moby, 8, scratch);
                    qcopy_4EBDA8(&*(vu0_q *)&hero_us.glow_pos, &scratch[3]);
                    hero_queue_glow_draw();
                    qcopy_4EBDA8(pack->unk_10, &scratch[3]);
                    copy_matrix_rows3_us((u8 *)pack + 0xC0, scratch);
                    fe_func_003C7C38(pack);
                    {
                        f32 s;
                        s32 red, green, blue, color_red, color;
                        s32 rem = D_L01_001DFBC0_004E7FD8 % random_range;
                    *(s64_X *)&pack->unk_38 = *(s64_X *)&hero_us.body_moby->light;
                        s = fast_sin_us((((f32)rem / range_f) * 2.0f) * 3.14159274f + (-3.14159274f));
                        color_red = (s32)(s * 90.0f);
                        green = (s32)(s * 50.0f);
                        blue = (s32)(s * 10.0f);
                        color = ((blue + 20) << 16) | 0x80000000;
                        red = color_red + 215;
                        if (red > 255)
                            red = 255;
                        *(u16 *)&pack->unk_34 |= 16;
                        pack->unk_78 = color | ((green + 50) << 8) | red;
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L01_004E7FD8 */
