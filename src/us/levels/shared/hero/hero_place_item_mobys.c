#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_004EBDA8 (src/levels/shared/L01_004E8EE0.c): the glow's period is
 * 120 counts of D_L01_001DFBC0 where PAL's is 100 (random_range and the float range_f, PAL's
 * `hundred`), the same time at 60 Hz as PAL's at 50 Hz */
/* localdecomp:start func_L01_004E7FD8 */
typedef int s128 __attribute__((mode(TI)));
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 pad0[0x18];
    s32 category;
    u8 pad1C[0x24 - 0x1C];
    s32 primary;
    s32 held;
    s32 alternate;
    s32 flags;
    u8 pad34[0xF0 - 0x34];
    /* size 0xF0 */
} HeroWeaponRow;
extern u8 hero_us[];
extern u8 *hero_moby[];
extern u8 item_weapon_rows_us[];
extern HeroWeaponRow weapon_table_l01_us[];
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
typedef struct H_4EBDA8_mtx {
    s128 row[4];
} H_4EBDA8_mtx;
extern H_4EBDA8_mtx hero_attach_mats[];
typedef struct H_4EBDA8_slot {
    s128 pos;
    s128 rot;
    u8 *moby[3];
    u8 *pack;
    u8 pad_30[0x3A - 0x30];
    u8 thrown;
    u8 pad_3B[0x48 - 0x3B];
    s32 item;
    u8 pad_4C[0x50 - 0x4C];
} H_4EBDA8_slot;
typedef struct H_4EBDA8_hero {
    u8 pad_0[0x80];
    s128 w80;
    s128 w90;
    u8 pad_A0[0xC30 - 0xA0];
    H_4EBDA8_mtx joint[16];
    u8 pad_1030[0x11E0 - 0x1030];
    H_4EBDA8_slot slot[7];
    u8 pad_1410[0x22C0 - 0x1410];
    s128 w22C0;
    u8 pad_22D0[0x25C0 - 0x22D0];
    u8 *moby;
} H_4EBDA8_hero;
typedef struct H_4EBDA8_row {
    u8 pad_0[0x0C];
    s32 attach;
    u8 pad_10[0x18 - 0x10];
    s32 hold;
    u8 pad_1C[0xF0 - 0x1C];
} H_4EBDA8_row;
typedef struct H_4EBDA8_moby {
    u8 pad_0[0x10];
    s128 pos;
    u8 pad_20[0x24 - 0x20];
    s32 w24;
    u8 pad_28[0x2C - 0x28];
    f32 scale;
    u8 pad_30[0x34 - 0x30];
    u16 h34;
    u8 pad_36[0x40 - 0x36];
    s32 w40;
    s32 w44;
    u8 pad_48[0x58 - 0x48];
    u8 *p58;
    u8 *p5C;
    u8 pad_60[0x78 - 0x60];
    s32 w78;
    u8 pad_7C[0xC0 - 0x7C];
    u8 pad_C0[0xF0 - 0xC0];
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
} H_4EBDA8_moby;

extern void fe_func_003C6FE0(u8 *);
extern void fe_func_003C7C38(u8 *);
extern void fe_func_003C7DD8(u8 *);
extern void fe_func_0038D590(void *, void *);
extern void fe_func_0038D000(void *, void *, void *);
extern f32 fe_func_0038CED8(void *);
extern f32 fe_func_0038D160(f32, f32);
extern f32 fe_func_0038D0B0(f32);
extern void fe_func_003C48A8(Vec4 *, Vec4 *);
/* retail passes k in a0 to these three (defined above without a parameter) */
extern s32 func_L01_004E54A8_004E7FD8(s32) __asm__("func_L01_004E54A8");
extern s32 func_L01_004E54D0_004E7FD8(s32) __asm__("func_L01_004E54D0");
extern s32 func_L01_004E54F8_004E7FD8(s32) __asm__("func_L01_004E54F8");
extern void fe_func_003C2EC0(u8 *, s32, void *);
extern void *fe_func_003C24B0(s32, s32);
extern void mat3_normalize_columns(void *);
extern void hero_queue_glow_draw(void);
extern void build_pose_frame(void *, void *, s32, s32, s32);
extern void func_L01_004E7BA8(u8 *, void *, s32);

/* hero_place_item_mobys: puts each item slot's moby on its attach matrix (his joints), and
   the slot's own position and angles from it; the back's Clank and pack are made here.
   Ported from rac2's update_hero_item_mobys_pal (rac2 src/pal/levels/shared/L00_002B0860-cc-g8.c):
   random_range is its function-wide int, the 128-bit copies go through a qcopy helper at rac2's qcopy
   sites (a plain C copy here: retail's lq/sq are scheduled apart), the glow colour has its own local. */
static __inline__ void qcopy_4EBDA8(void *dst, const void *src) {
    *(s128 *)dst = *(const s128 *)src;
}

void hero_place_item_mobys_us(s32 moby_arg)
{
    f32 vec[4];
    s128 scratch[4];
    f32 f;
    u8 *ratchet_moby;
    s32 k;
    s32 fp;
    s32 mode;
    f32 range_f;
    u8 *slot;
    H_4EBDA8_moby *moby;
    s32 mslot;
    s32 a, b, c;
    s32 random_range = 120;
    u8 *joint_mtx;
    u8 *pack;

    ratchet_moby = (u8 *)moby_arg;
    if (ratchet_moby == 0) {
        ratchet_moby = hero_moby[0];
    }
    range_f = 120.0f;
    for (k = 0; k < 7; k++) {
        mode = game_mode_current_us;
        if (mode == 2 || mode == 6) {
            if (!((k == 2 && (*(H_4EBDA8_hero *)&hero_us).slot[2].item == 0x17) || k == 1 || k == 5 || k == 4)) {
                continue;
            }
        }
        joint_mtx = (u8 *)hero_attach_mats;
        for (fp = 0; fp < 3; fp++) {
            if (fp > 0 && !(k == 1 || k == 3 || k == 4)) {
                break;
            }
            slot = (u8 *)&hero_us + k * 0x50;
            moby = (H_4EBDA8_moby *)*(u8 **)(slot + 0x1200);
            if (fp == 1) {
                moby = (H_4EBDA8_moby *)*(u8 **)(slot + 0x1204);
            } else if (fp == 2) {
                moby = (H_4EBDA8_moby *)*(u8 **)(slot + 0x1208);
            }
            if (moby != 0) {
                *(s64_X *)((u8 *)moby + 0x38) = *(s64_X *)((*(H_4EBDA8_hero *)&hero_us).moby + 0x38);
                mslot = ((H_4EBDA8_row *)&weapon_table_l01_us[item_weapon_rows_us[(*(H_4EBDA8_hero *)&hero_us).slot[k].item]])->attach;
                if (k == 1 && fp == 1) {
                    mslot = 3;
                }
                if ((*(H_4EBDA8_hero *)&hero_us).slot[k].thrown != 0) {
                    qcopy_4EBDA8(&(*(H_4EBDA8_hero *)&hero_us).slot[k].pos, &(*(H_4EBDA8_hero *)&hero_us).joint[mslot].row[3]);
                    fe_func_003C48A8((Vec4 *)(H_4EBDA8_mtx *)(mslot * 0x40 + (s32)joint_mtx), (Vec4 *)&(*(H_4EBDA8_hero *)&hero_us).slot[k].rot);
                    fe_func_003C6FE0((u8 *)moby);
                    fe_func_003C7C38((u8 *)moby);
                    moby->h34 &= ~4;
                } else {
                    qcopy_4EBDA8((u8 *)moby + 0x10, &(*(H_4EBDA8_hero *)&hero_us).joint[mslot].row[3]);
                    if (D_L01_001DBD70_004E7FD8 == 0 || ((H_4EBDA8_row *)&weapon_table_l01_us[item_weapon_rows_us[(*(H_4EBDA8_hero *)&hero_us).slot[k].item]])->hold == 0) {
                        if (k == 0) {
                            func_L01_004E7BA8((u8 *)moby, (H_4EBDA8_mtx *)(mslot * 0x40 + (s32)joint_mtx), 0);
                        }
                        a = func_L01_004E54A8_004E7FD8(k);
                        b = func_L01_004E54D0_004E7FD8(k);
                        c = func_L01_004E54F8_004E7FD8(k);
                        if (!a && !b && !c) {
                            fe_func_003C6FE0((u8 *)moby);
                        }
                        fe_func_003C7C38((u8 *)moby);
                        fe_func_0038D590((u8 *)moby + 0xC0, (H_4EBDA8_mtx *)(mslot * 0x40 + (s32)joint_mtx));
                        if (!a && !b && !c) {
                            mat3_normalize_columns((u8 *)moby + 0xC0);
                        }
                        vec[0] = 1.0f;
                        vec[1] = 0.0f;
                        vec[2] = 0.0f;
                        fe_func_0038D000(vec, vec, (u8 *)moby + 0xC0);
                        f = fe_func_0038CED8(vec);
                        moby->rot_y = -fe_func_0038D160(f, vec[2]);
                        moby->rot_z = fe_func_0038D160(vec[0], vec[1]);
                        fe_func_003C7DD8((u8 *)moby);
                        moby->h34 |= 6;
                        if (a) {
                            build_pose_frame(D_L01_002F4530, D_L01_00251500, moby->w24, 0, (s32)ratchet_moby);
                            moby->w44 = 0;
                            moby->w40 = 0;
                            moby->p58 = D_L01_00251500;
                            moby->p5C = D_L01_00251500;
                        } else if (b) {
                            build_pose_frame(D_L01_001DBDA0_004E7FD8, hero_prop_pose_buffer_1_us, moby->w24, 0, (s32)ratchet_moby);
                            moby->w44 = 0;
                            moby->w40 = 0;
                            moby->p58 = hero_prop_pose_buffer_1_us;
                            moby->p5C = hero_prop_pose_buffer_1_us;
                        } else if (c) {
                            if (fp == 0) {
                                build_pose_frame(D_L01_001DBDB0, hero_prop_pose_buffer_2_us, moby->w24, 0, (s32)ratchet_moby);
                                moby->p58 = hero_prop_pose_buffer_2_us;
                                moby->p5C = hero_prop_pose_buffer_2_us;
                            } else {
                                build_pose_frame(D_L01_001DBDC8, hero_prop_pose_buffer_3_us, moby->w24, 0, (s32)ratchet_moby);
                                moby->p58 = hero_prop_pose_buffer_3_us;
                                moby->p5C = hero_prop_pose_buffer_3_us;
                            }
                            moby->w44 = 0;
                            moby->w40 = 0;
                        }
                    } else {
                        fe_func_003C6FE0((u8 *)moby);
                        if (D_L01_001DBD70_004E7FD8 == 0 || k != 0) {
                            fe_func_003C48A8((Vec4 *)(H_4EBDA8_mtx *)(mslot * 0x40 + (s32)joint_mtx), (Vec4 *)((u8 *)moby + 0xF0));
                        } else {
                            func_L01_004E7BA8((u8 *)moby, (H_4EBDA8_mtx *)(mslot * 0x40 + (s32)joint_mtx), 1);
                        }
                        fe_func_003C7C38((u8 *)moby);
                        fe_func_003C7DD8((u8 *)moby);
                        moby->h34 |= 6;
                    }
                }
            }
            if (k == 3 && fp == 1 && moby != 0) {
                if ((*(H_4EBDA8_hero *)&hero_us).slot[3].pack == 0) {
                    (*(H_4EBDA8_hero *)&hero_us).slot[3].pack = fe_func_003C24B0(0x4B4, 0x80);
                    if ((*(H_4EBDA8_hero *)&hero_us).slot[3].pack == 0) {
                        continue;
                    }
                    ((H_4EBDA8_moby *)(*(H_4EBDA8_hero *)&hero_us).slot[3].pack)->w78 = (s32)0x801432D7;
                    qcopy_4EBDA8((*(H_4EBDA8_hero *)&hero_us).slot[3].pack + 0x10, &(*(H_4EBDA8_hero *)&hero_us).w80);
                    qcopy_4EBDA8((*(H_4EBDA8_hero *)&hero_us).slot[3].pack + 0xF0, &(*(H_4EBDA8_hero *)&hero_us).w90);
                    *(u16 *)((*(H_4EBDA8_hero *)&hero_us).slot[3].pack + 0x32) = 0x40;
                    (*(H_4EBDA8_hero *)&hero_us).slot[3].pack[0x31] = 1;
                    (*(H_4EBDA8_hero *)&hero_us).slot[3].pack[0x30] = 0;
                    *(u16 *)((*(H_4EBDA8_hero *)&hero_us).slot[3].pack + 0x34) = 0;
                    ((H_4EBDA8_moby *)(*(H_4EBDA8_hero *)&hero_us).slot[3].pack)->scale = ((H_4EBDA8_moby *)(*(H_4EBDA8_hero *)&hero_us).slot[3].pack)->scale * 1.3f;
                    fe_func_003C7C38((*(H_4EBDA8_hero *)&hero_us).slot[3].pack);
                    if ((*(H_4EBDA8_hero *)&hero_us).slot[3].pack == 0) {
                        continue;
                    }
                }
                pack = (*(H_4EBDA8_hero *)&hero_us).slot[3].pack;
                if ((pack[0x34] ^ 1) & 1) {
                    fe_func_003C2EC0((u8 *)moby, 8, scratch);
                    qcopy_4EBDA8(&(*(H_4EBDA8_hero *)&hero_us).w22C0, &scratch[3]);
                    hero_queue_glow_draw();
                    qcopy_4EBDA8(pack + 0x10, &scratch[3]);
                    fe_func_0038D590(pack + 0xC0, scratch);
                    fe_func_003C7C38(pack);
                    {
                        f32 s;
                        s32 red, green, blue, color_red, color;
                        s32 rem = D_L01_001DFBC0_004E7FD8 % random_range;
                    *(s64_X *)(pack + 0x38) = *(s64_X *)((*(H_4EBDA8_hero *)&hero_us).moby + 0x38);
                        s = fe_func_0038D0B0((((f32)rem / range_f) * 2.0f) * 3.14159274f + (-3.14159274f));
                        color_red = (s32)(s * 90.0f);
                        green = (s32)(s * 50.0f);
                        blue = (s32)(s * 10.0f);
                        color = ((blue + 20) << 16) | 0x80000000;
                        red = color_red + 215;
                        if (red > 255)
                            red = 255;
                        *(u16 *)(pack + 0x34) |= 16;
                        ((H_4EBDA8_moby *)pack)->w78 = color | ((green + 50) << 8) | red;
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L01_004E7FD8 */
