#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L19_003C6708 */
typedef struct { u8 pad0[0x24]; u8 *f24; u8 pad28[0xC]; u16 f34; u8 pad36[0x32]; u8 *f68; u8 pad6C[0x2C]; s32 f98; u8 pad9C[0x64]; } M_003C6708;

typedef struct { u8 pad0[0x30]; f32 x30, x34, x38; u8 pad3C[0x44]; } P_003C6708;

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    struct { f32 x, y, z; } *marker;
    s16 f44;
    s16 f46;
    s32 f48;
    s32 f4C;
} V_003C6708;

extern s32 D_L19_001D66D4;
extern s32 D_L19_001D66D0;
extern s32 D_L19_001E6470[];
extern u8 *D_L19_001DF71C_003C6708;
extern u8 *D_L19_001DF800_003C6708;
extern u8 D_001A4C60[];
extern u8 D_001A4BE0[];
extern u8 D_0014270B[];
extern u8 D_0014270C[];
extern u8 D_001A71C4[];
extern u32 D_00142C54[];
extern s32 D_001A8000[];
extern s32 D_001D545C;
extern u8 D_001BBC40[];
extern u8 D_L19_001E2080[];
extern u16 D_L19_001DF42C[] __attribute__((section(".sdata")));
extern s16 *D_L19_0021C260[];
extern s32 D_L19_001DF758;
extern f32 D_L19_001DF050;
__asm__(".extern D_L19_001DEA34, 4");
__asm__(".extern D_L19_001DEA38, 4");
__asm__(".extern D_L19_001DEA3C, 4");
__asm__(".extern D_L19_001DEA40, 4");
__asm__(".extern D_L19_001DEA44, 4");
extern f32 D_L19_001DEA34;
extern f32 D_L19_001DEA38;
extern f32 D_L19_001DEA3C;
extern f32 D_L19_001DEA40;
extern s32 D_L19_001DEA44;

extern s32 func_L01_0044C108(void *);
extern void func_003C2880(void *);
extern void func_L19_003C6F18(); /* defined later in this file with an H_6F18 * parameter */
extern s32 func_00382380(void *, s32, s32);
extern void func_0039EF28(void);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L19_003C6F30(void *);
extern void func_L19_003BED90(void *, void *, void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L01_0041A5B0(s32, s32);
extern void *func_L01_003F2A50(s32, s32);
extern void func_L16_00402D30(s32, void *);
extern void func_L01_003F2AF8(s32, void *);
extern s32 func_L01_00456250(void *);
extern void func_L01_003EB438(s32, void *, void *, s32, s32, s32);
extern void func_L01_003EB350(s32, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern void func_L01_003EB3C0(s32, void *);
extern void func_L01_003EB5E0(s32, s32);
extern void func_L01_00511A40(void *, s32, f32);
extern f32 func_003C4138(void *, f32, f32);
extern void func_L01_0043B510(s32);
extern void func_L19_003C7058(void *);

/* Update of the controller of what is probably a Clank section. It waits for the hero to enter a
   cuboid, switches him to Clank, then drives a barrier moby, a camera volume, a scripted camera
   over a moby group and a progress flag, and finally switches back. */
void func_L19_003C6708(u8 *moby) {
    vu0_v4 group_center;
    vu0_v4 camera_angles;
    V_003C6708 *pvars;
    u8 *m;
    u8 *p;
    s16 *group_entry;
    f32 count;
    s32 all_in_state_2;

    pvars = *(V_003C6708 **)(moby + 0x68);
    if (!func_L01_0044C108(moby + 0x10)) {
        return;
    }
    if ((u32)(D_L19_001D66D4 - 1) < 2 || D_L19_001D66D0 == 1 || D_L19_001D66D0 == 2) {
        if (D_L19_001E6470[0] == 1) {
            m = D_L19_001DF71C_003C6708 + (pvars->f4C << 8);
            if (m) {
                func_003C2880(m);
            }
        }
        return;
    }
    switch (moby[0x20]) {
    case 0:
        func_L19_003C6F18(moby);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_00382380(D_001A4C60, pvars->f14, 0) || D_001A4C60[0x2564] == 1) {
            D_0014270B[0] = 1;
            func_0039EF28();
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if (D_001A71C4[0] != 1) {
            func_L19_003C6F30(moby);
        }
        func_L19_003BED90(D_L19_001DF71C_003C6708 + (pvars->f04 << 8), D_L19_001DF800_003C6708 + (pvars->f0C << 7) + 0x30, D_L19_001DF800_003C6708 + (pvars->f0C << 7) + 0x70);
        func_L01_004450F0(moby, 3, -1);
        break;
    case 3:
        if (D_00142C54[0] & 0x800000) {
            if ((*(unsigned long *)((u8 *)&((M_003C6708 *)D_L19_001DF71C_003C6708)[pvars->f04] + 0x30) & ((unsigned long)0x8208 << 29)) == ((unsigned long)0x8200 << 23)
                && ((M_003C6708 *)D_L19_001DF71C_003C6708)[pvars->f04].f98 == 0) {
                ((M_003C6708 *)D_L19_001DF71C_003C6708)[pvars->f04].f34 &= 0xFFBE;
                ((M_003C6708 *)D_L19_001DF71C_003C6708)[pvars->f04].f34 |= *(u16 *)(((M_003C6708 *)D_L19_001DF71C_003C6708)[pvars->f04].f24 + 0x44) & 0x1000;
                ((M_003C6708 *)D_L19_001DF71C_003C6708)[pvars->f04].f98 = *(s32 *)(((M_003C6708 *)D_L19_001DF71C_003C6708)[pvars->f04].f24 + 0x10);
                ((M_003C6708 *)D_L19_001DF71C_003C6708)[pvars->f04].f34 &= 0xFFFD;
            }
            m = D_L19_001DF71C_003C6708 + (pvars->f4C << 8);
            if (m && m[0x20] != 0xFE && m[0x20] != 0xFD) {
                func_003C2880(m);
            }
        } else {
            if ((*(unsigned long *)((u8 *)&((M_003C6708 *)D_L19_001DF71C_003C6708)[pvars->f04] + 0x30) & ((unsigned long)0x8208 << 29)) != ((unsigned long)0x8200 << 23)
                || ((M_003C6708 *)D_L19_001DF71C_003C6708)[pvars->f04].f98 != 0) {
                ((M_003C6708 *)D_L19_001DF71C_003C6708)[pvars->f04].f34 |= 0x41;
                ((M_003C6708 *)D_L19_001DF71C_003C6708)[pvars->f04].f34 &= 0xEFFF;
                ((M_003C6708 *)D_L19_001DF71C_003C6708)[pvars->f04].f98 = 0;
                func_L01_004AA7E8(&((M_003C6708 *)D_L19_001DF71C_003C6708)[pvars->f04], 1);
                ((M_003C6708 *)D_L19_001DF71C_003C6708)[pvars->f04].f34 |= 2;
            }
        }
        if (func_00382380(D_001A4C60, pvars->f38, 0)) {
            if (++pvars->f46 > 1000) {
                if (D_001A8000[0] >= 0) {
                    func_L01_0041A5B0(0xB85, 0x28);
                }
                pvars->f46 = 0;
            }
            if (pvars->marker == 0) {
                pvars->marker = func_L01_003F2A50(0, 5);
            }
            if (pvars->marker != 0) {
                pvars->marker->z = D_L19_001DEA34;
                pvars->marker->y = D_L19_001DEA38;
                pvars->marker->x = D_L19_001DEA3C;
                func_L16_00402D30(0, pvars->marker);
            }
        } else if (pvars->marker) {
            func_L01_003F2AF8(0, pvars->marker);
            pvars->marker = 0;
        }
        if (func_00382380(D_001A4C60, pvars->f3C, 0)) {
            *(f32 *)(D_001A4C60 + 0x19DC) = D_L19_001DEA40;
        } else {
            *(f32 *)(D_001A4C60 + 0x19DC) = 0.0f;
        }
        *(s32 *)(((M_003C6708 *)D_L19_001DF71C_003C6708)[pvars->f28].f68 + 0xC) = func_L01_00456250(D_L19_001DF71C_003C6708 + (pvars->f2C << 8));
        D_L19_001DF42C[0]++;
        if (pvars->f24 >= 0 && func_00382380(D_001A4C60, pvars->f24, 0)) {
            if (!D_L19_001DEA44) {
                if (++pvars->f44 > 25) {
                    func_L01_003EB438(0, D_L19_001E2080, D_L19_001E2080 + 0x10, 0, 0, 0);
                    func_L01_003EB350(0, D_L19_001DF800_003C6708 + (pvars->f34 << 7) + 0x30);
                    D_L19_001DEA44 = 1;
                    pvars->f24 = -1;
                }
            } else {
                pvars->f30 = -1;
                pvars->f24 = -1;
            }
        }
        if (D_L19_001DEA44 && pvars->f30 >= 0) {
            qzero(&group_center);
            count = 0.0f;
            all_in_state_2 = 1;
            group_entry = D_L19_0021C260[pvars->f30];
            while ((pvars->f30 & 0xFF) != 0xFF && pvars->f30 <= D_L19_001DF758 && group_entry
                   && (group_entry[-1] >= 0 || group_entry == D_L19_0021C260[pvars->f30])) {
                u8 *member = D_L19_001DF71C_003C6708 + ((*(u16 *)group_entry & 0x7FFF) << 8);
                if (!member) {
                    break;
                }
                vec_add_ab(&group_center, &group_center, member + 0x10);
                count += 1.0f;
                group_entry++;
                if (member[0x20] != 2) {
                    all_in_state_2 = 0;
                }
            }
            func_0038CE20(&group_center, &group_center, 1.0f / count);
            camera_angles.x = 0.0f;
            camera_angles.y = -func_0038D160(func_0038CF38(D_L19_001DF800_003C6708 + (pvars->f34 << 7) + 0x30, &group_center),
                                   group_center.z - ((P_003C6708 *)D_L19_001DF800_003C6708)[pvars->f34].x38);
            camera_angles.z = func_0038D160(group_center.x - ((P_003C6708 *)D_L19_001DF800_003C6708)[pvars->f34].x30, group_center.y - ((P_003C6708 *)D_L19_001DF800_003C6708)[pvars->f34].x34);
            func_L01_003EB3C0(0, &camera_angles);
            if (all_in_state_2) {
                u8 *hero = D_001A4BE0;
                *(f32 *)(hero + 0x98) = func_0038D160(group_center.x - *(f32 *)(hero + 0x80), group_center.y - *(f32 *)(hero + 0x84));
                func_L01_003EB5E0(0, 2);
                pvars->f30 = -1;
            }
        }
        if (func_L01_00456250(D_L19_001DF71C_003C6708 + (pvars->f20 << 8))) {
            func_L01_004450F0(moby, 4, -1);
        }
        if ((D_001BBC40[pvars->f10 + (D_001D545C << 4)] & 0x80) && func_00382380(D_001A4C60, pvars->f18, 0)) {
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 4:
        if (*(u16 *)(moby + 0x96) == 50) {
            func_L01_00511A40(D_L19_001DF800_003C6708 + (pvars->f48 << 7) + 0x30, 0, *(f32 *)(D_L19_001DF800_003C6708 + (pvars->f48 << 7) + 0x78));
        }
        if (*(u16 *)(moby + 0x96) >= 101) {
            func_003C4138(&D_L19_001DF050, 1.0f, 0.35f);
        }
        if (*(u16 *)(moby + 0x96) >= 151) {
            func_L01_0043B510(pvars->f10);
            D_0014270C[0] = 1;
            func_0039EF28();
            func_L19_003C7058(moby);
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        ++*(u16 *)(moby + 0x96);
    }
}
/* localdecomp:end func_L19_003C6708 */

/* localdecomp:start func_L19_003C6F18 */
typedef struct { u8 pad[0x40]; s32 f40; s16 f44; s16 f46; } S_6F18;
typedef struct { u8 pad[0x68]; S_6F18 *f68; } H_6F18;

/* Clears the camera volume pointer and the two timers in the controller's pvars. */
void func_L19_003C6F18(H_6F18 *moby) {
    S_6F18 *pvars = moby->f68;
    pvars->f40 = 0;
    pvars->f44 = 0;
    pvars->f46 = 0;
}
/* localdecomp:end func_L19_003C6F18 */

/* localdecomp:start func_L19_003C6F30 */
#include "vu0.h"

s32 func_L01_004F50C8_003C6F30(s32, s32, s32, s32);  /* extern */
extern s32 D_L19_001DF800_003C6F30;
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
__asm__(".extern D_L19_001DF71C_003C6F30, 16");
extern u8 *D_L19_001DF71C_003C6F30;
extern void func_L01_004ED3F8_003C6F30(s32, s32, void *);
extern void func_L01_00456230_003C6F30(void *, s32);
extern void func_L01_00511A40_003C6F30(void *, s32, f32);
extern u32 D_00142C54[];
extern s32 D_L19_001DBC94_003C6F30;

/* Starts the section: makes the hero Clank at the moby in pvars+0, teleports him to the cuboid
   in pvars+8, clears the trigger on the moby in pvars+0x20 and sends him one unit forward along
   the cuboid's yaw. */
void func_L19_003C6F30(void *moby) {
    s32 *pvars = *(s32 **)((u8 *)moby + 0x68);
    s32 cuboid;
    u32 flag_bit;
    vu0_v4 goal;

    func_L01_004ED3F8_003C6F30(1, 0x3F, D_L19_001DF71C_003C6F30 + (pvars[0] << 8));
    cuboid = D_L19_001DF800_003C6F30 + (pvars[2] << 7);
    func_L01_004F50C8_003C6F30(cuboid + 0x30, cuboid + 0x70, -1, 1);
    func_L01_00456230_003C6F30(D_L19_001DF71C_003C6F30 + (pvars[8] << 8), 0);
    goal.x = func_0038D098(*(f32 *)((pvars[2] << 7) + D_L19_001DF800_003C6F30 + 0x78));
    goal.y = func_0038D0B0(*(f32 *)((pvars[2] << 7) + D_L19_001DF800_003C6F30 + 0x78));
    goal.z = 0;
    vec_add_ab(&goal, &goal, (void *)((pvars[2] << 7) + D_L19_001DF800_003C6F30 + 0x30));
    func_L01_00511A40_003C6F30(&goal, 1, *(f32 *)((pvars[2] << 7) + D_L19_001DF800_003C6F30 + 0x78));
    flag_bit = D_00142C54[0] & 0x800000;
    D_L19_001DBC94_003C6F30 = flag_bit != 0;
}
/* localdecomp:end func_L19_003C6F30 */

/* localdecomp:start func_L19_003C7058 */
/* m2c3 */
s32 func_L01_0042B068(s32, s32);            /* extern */
s32 func_L01_004ED658(s32);                     /* extern */
s32 func_L01_004F50C8(s32, s32, s32, s32);  /* extern */
s32 func_L01_00504E38(s32);                     /* extern */
extern s32 D_001DF800;

/* Ends the section: restores the hero's character, loads level chunk 0, teleports him to the
   cuboid in pvars+0x1C and puts him in his idle state. */
void func_L19_003C7058(void *moby) {
    s32 cuboid;
    void *pvars;

    pvars = (*(void **)((u8 *)(moby) + 0x68));
    func_L01_004ED658(0);
    func_L01_0042B068(0, 0);
    cuboid = D_001DF800 + ((*(s32 *)((u8 *)(pvars) + 0x1C)) << 7);
    func_L01_004F50C8(cuboid + 0x30, cuboid + 0x70, -1, 1);
    func_L01_00504E38(0);
}
/* localdecomp:end func_L19_003C7058 */

/* localdecomp:start func_L19_003C70C0 */
typedef struct {
    u8 pad0[0x70];
    f32 f70;
    f32 f74;
    s32 w78;
    s32 w7C;
    f32 f80;
    s32 w84;
    s32 w88;
    s32 w8C;
} S_3C70C0;
typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 w28;
    s32 w2C;
} G_3C70C0;
extern s32 func_L01_0044C108(void *);
extern s32 func_L01_004561B8(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038CAD0(void *);
extern void func_003A52A0(s32, s32, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_00382380(void *, s32, s32);
extern void func_L01_00439880(void *, u16 *, s32 *);
extern u8 *func_L01_003F79D8(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_L13_0044DB78(void *, s32, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern u8 *func_L01_0046ADE0(void *, void *, f32);
extern f32 func_003C41A0(void *, void *, f32, f32, f32, f32);
extern void func_003C4DA8(void *, void *, void *, void *);
extern void func_L19_003D6240(u8 *);
extern u8 D_001A4C60[];
extern s32 D_001A4F3C[];
extern u8 D_001D66F0[8];
extern s32 D_L19_001DF240;
extern f32 D_L19_001E8E68[];
extern G_3C70C0 D_L19_001E2100;
__asm__(".extern D_L19_001DEA48, 4");
__asm__(".extern D_L19_001DEA4C, 4");
__asm__(".extern D_L19_001DEA50, 4");
__asm__(".extern D_L19_001DEA54, 4");
__asm__(".extern D_L19_001DEA58, 4");
__asm__(".extern D_L19_001DEA5C, 4");
__asm__(".extern D_L19_001DEA60, 4");
__asm__(".extern D_L19_001DEA64, 4");
__asm__(".extern D_L19_001DEA68, 4");
__asm__(".extern D_L19_001DEA6C, 4");
extern f32 D_L19_001DEA48;
extern f32 D_L19_001DEA4C;
extern f32 D_L19_001DEA50;
extern f32 D_L19_001DEA54;
extern f32 D_L19_001DEA58;
extern f32 D_L19_001DEA5C;
extern s32 D_L19_001DEA60;
extern f32 D_L19_001DEA64;
extern f32 D_L19_001DEA68;
extern s32 D_L19_001DEA6C;

/* Update of what is probably a floating platform that hangs from supports. Once the hero enters
   its trigger cuboid the supports break off one by one, then it drops to its rest height,
   splashing where it crosses the height in pvars+0x74, and from then on bobs there, sitting
   lower while the hero stands on it. Its movement is passed to func_003C4DA8 (probably to carry
   riders). */
void func_L19_003C70C0(u8 *moby) {
    vu0_v4 old_pos;
    vu0_v4 point;
    vu0_v4 velocity;
    vu0_v4 velocity2;
    u16 bangle_mask;
    s32 bangle_count;
    S_3C70C0 *pvars;
    G_3C70C0 *shake;
    u8 *spawned;
    s32 under_water;
    s32 i;
    s32 j;
    s32 k;
    s32 was_under_water;
    s32 was_stood_on;
    s32 entered;
    f32 angle;
    f32 radius;
    f32 speed;
    f32 yaw;

    if (func_L01_0044C108(moby + 0x10) == 0) {
        return;
    }
    *(vu0_q *)&old_pos = *(vu0_q *)(moby + 0x10);
    pvars = *(S_3C70C0 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        pvars->w84 = -1;
        pvars->f70 = 0.0f;
        pvars->w88 = 0;
        *(f32 *)(moby + 0xF8) = func_00382538();
        *(s16 *)(moby + 0x7C) = 0;
        pvars->w7C = (pvars->w7C * 5 + 2) / 6;
        if (pvars->w78 >= 0) {
            func_L01_004450F0(moby, 1, -1);
        } else {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            *(vu0_q *)&velocity = *(vu0_q *)(moby + 0x10);
            *(s16 *)(moby + 0x7C) = 0xFF;
            *(vu0_q *)&point = *(vu0_q *)(moby + 0x10);
            velocity.z = velocity.z + 100.0f;
            if (func_003D3CB0(&point, &velocity, 2, moby, 0) != 0) {
                *(f32 *)(moby + 0x18) = D_L19_001E8E68[0] + D_L19_001DEA54;
            }
        }
        if (pvars->w88 == 0) {
            if (pvars->w84 < 0) {
                if ((D_L19_001DF240 & 7) == (((s32)moby >> 8) & 7)) {
                    if (func_00382380(D_001A4C60, pvars->w78, 0) != 0) {
                        pvars->w84 = pvars->w7C;
                        shake = &D_L19_001E2100;
                        if (shake->w28 < pvars->w84) {
                            shake->f20 = D_L19_001DEA68;
                            shake->w28 = pvars->w84;
                            shake->w2C = 0;
                        }
                    }
                }
            }
            if (pvars->w84 > 0) {
                func_L01_00439880(moby, &bangle_mask, &bangle_count);
                for (i = 0; i < bangle_count; i++) {
                    if (pvars->w84 - 1 == pvars->w7C * i / bangle_count) {
                        spawned = func_L01_003F79D8(moby, 1, *(s16 *)(moby + 0xAA), i, moby + 0x10, moby + 0xF0, D_001D66F0, 0xFF, 0.0f, 10.0f, 0xB4, 0, 0x80);
                        *(void (**)(u8 *))(spawned + 0x64) = func_L19_003D6240;
                        *(u16 *)(moby + 0x7C) = *(u16 *)(moby + 0x7C) & ~(1 << i);
                    }
                }
                j = 0;
                while (j < D_L19_001DEA6C) {
                    j++;
                    yaw = func_00382538();
                    func_00382760(&point, 1.0f, yaw, func_00382538());
                    vec_add_ab(&point, &point, moby + 0x10);
                    qzero(&velocity);
                    velocity.z = -0.020000001f;
                    velocity.w = 1.0f;
                    func_L13_0044DB78(&point, 0, &velocity, 10.0f);
                }
                func_0038CAD0(&pvars->w84);
            }
            if (pvars->w84 == 0) {
                func_003A52A0(0, 0, moby);
                pvars->w88 = 1;
                pvars->f80 = pvars->f74 - D_L19_001DEA48;
            }
        } else {
            was_under_water = *(f32 *)(moby + 0x18) + D_L19_001DEA58 < pvars->f74;
            func_003C41A0(moby + 0x18, (u8 *)pvars + 0x70, pvars->f80, 0.004f, 0.008f, 2.0000002f);
            under_water = *(f32 *)(moby + 0x18) + D_L19_001DEA58 < pvars->f74;
            if (under_water != 0) {
                if (was_under_water == 0) {
                    func_003A52A0(1, 0, moby);
                }
                for (k = 0; k < D_L19_001DEA60; k++) {
                    angle = func_00382538();
                    radius = func_003824E0(D_L19_001DEA64 * 0.5f, D_L19_001DEA64);
                    point.x = func_0038D098(angle) * radius;
                    point.y = func_0038D0B0(angle) * radius;
                    point.z = 0.0f;
                    vec_add_ab(&point, &point, moby + 0x10);
                    point.z = pvars->f74;
                    angle = angle + func_003824E0(-0.17453292f, 0.17453292f);
                    speed = -pvars->f70 * func_003824E0(0.2f, 0.5f);
                    velocity.x = func_0038D098(angle) * speed;
                    velocity.y = func_0038D0B0(angle) * speed;
                    velocity.z = 0.0f;
                    velocity.z = -pvars->f70 * func_003824E0(0.2f, 0.5f);
                    velocity.w = 0.5f;
                    func_0038CE20(&velocity2, &velocity, 0.5f);
                    velocity2.z = 0.0f;
                    velocity2.w = 0.75f;
                    spawned = func_L01_0046ADE0(&point, &velocity, func_003824E0(0.25f, 0.75f));
                    if (spawned != 0) {
                        *(s32 *)(spawned + 4) = 0x50908080;
                    }
                }
            }
            if (fabs_asm(*(f32 *)(moby + 0x18) - pvars->f80) < 0.0001f) {
                func_L01_004450F0(moby, 2, -1);
            }
        }
        break;
    case 2:
        was_stood_on = pvars->w8C;
        pvars->w8C = D_001A4F3C[0] == (s32)moby;
        was_stood_on = was_stood_on != 0;
        entered = func_L01_004561B8(moby);
        if (entered != 0 || pvars->w8C != was_stood_on || fabs_asm(*(f32 *)(moby + 0x18) - pvars->f80) < 0.0001f) {
            pvars->f80 = pvars->f74 - (pvars->w8C != 0 ? D_L19_001DEA4C : D_L19_001DEA48);
            pvars->f80 = pvars->f80 + func_003824E0(-D_L19_001DEA50, D_L19_001DEA50);
        }
        func_003C41A0(moby + 0x18, (u8 *)pvars + 0x70, pvars->f80, 0.00012000001f, 0.00012000001f, 0.20000002f);
        if (*(f32 *)(moby + 0x18) < pvars->f80 - D_L19_001DEA5C) {
            if (pvars->f70 < 0.0f) {
                pvars->f70 = 0.0f;
            }
        }
        break;
    }
    vec_sub_ab(&point, moby + 0x10, &old_pos);
    func_003C4DA8((u8 *)pvars + 0x30, &point, moby + 0xF0, moby + 0xF0);
}
/* localdecomp:end func_L19_003C70C0 */
