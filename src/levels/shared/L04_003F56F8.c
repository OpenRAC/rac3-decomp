#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_003F56F8 */
typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x24 - 0x21];
    u8 *pclass;
    u8 pad28[0x2C - 0x28];
    f32 scale;
    u8 pad30;
    u8 f31;
    u8 pad32[0x34 - 0x32];
    u16 flags;
    u8 pad36[0x42 - 0x36];
    u8 f42;
    u8 f43;
    u8 pad44[0x48 - 0x44];
    f32 f48;
    u8 pad4C[0x60 - 0x4C];
    u8 f60;
    u8 pad61[0x68 - 0x61];
    void *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 oClass;
    u8 padAC[0xB0 - 0xAC];
    u8 fB0;
    u8 padB1[0xF0 - 0xB1];
    vu0_q rot;
} Moby_L04_003F56F8;

typedef struct {
    vu0_q pos;
    f32 f10;
    u8 pad14[0x1C - 0x14];
    s16 timer;
    u8 item;
    u8 f1F;
} Vars_L04_003F56F8;

typedef struct {
    u8 pad0[0x76];
    s16 f76;
    u8 pad78[0x98 - 0x78];
    s16 f98;
    u8 pad9A[0x9E - 0x9A];
    s16 f9E;
} G_L04_003F56F8;

extern u8 D_001A4BE0[];
extern u8 D_001A4C60[];
extern u8 D_001D5530[];
extern u8 D_001BBC40[][16];
extern s32 D_001D545C;
extern G_L04_003F56F8 D_001CCFD0_003F56F8;
typedef struct {
    s32 f0;
    s32 f4;
} T_L04_003F56F8;
__asm__(".extern D_L04_001DFB34, 16");
extern T_L04_003F56F8 D_L04_001DFB34;
extern s32 D_L04_001DF75C;
extern void func_L01_00445F40(void *, s32);
extern s32 func_L01_00446058(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_00456250(void *);
extern void func_L01_0043B510(s32);
extern void func_003C2880(void *);
extern f32 func_0038DAB8(f32, f32);
extern u8 func_L04_003F5AF8(u8 *);
extern void func_L04_003F5B78(u8 *);
extern void func_003A1798(void);
extern void func_L04_003F5E38(u8 *);
extern void func_L01_0050FB40(s32, s32, f32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_0038CB00(void *);
extern void func_L01_0044CCC8(s32);
extern void func_0039EF28(void);
extern void func_L01_0044FC48(s32, s32);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_L01_003EB5E0(s32, s32);
extern void func_0039EC28(s32, s32);

/* Update for a collectible that gives an item, chosen by class (0x1F4B to 0x1F4F). It hovers
   until the hero reaches it, plays a short pickup scene, then grants the item and shows its
   message. Removes itself if the item is already owned. */
void func_L04_003F56F8(Moby_L04_003F56F8 *moby) {
    Vars_L04_003F56F8 *pvars = moby->vars;
    s32 class_id;
    u8 *hero_data;

    if (moby->state == 0) {
        switch (moby->oClass) {
        case 0x1F4B:
            pvars->item = 0x21;
            break;
        case 0x1F4C:
            pvars->item = 0x1F;
            break;
        case 0x1F4D:
            pvars->item = 0x22;
            break;
        case 0x1F4E:
            pvars->item = 0x20;
            break;
        case 0x1F4F:
            pvars->item = 0x23;
            break;
        default:
            pvars->item = 0xFF;
            break;
        }
        if (pvars->item == 0xFF || *(D_001D5530 + pvars->item) != 0) {
            func_003C2880(moby);
            return;
        }
        class_id = moby->oClass;
        if (class_id != 0x1F4B) {
            func_L01_00445F40(moby, 0x1F4B);
            func_L01_00446058(moby, class_id, 0x1F4B);
            moby->flags &= ~0x40;
            moby->f48 = 1.0f;
        }
        pvars->pos = moby->pos;
        pvars->f10 = ((f32 *)&moby->rot)[2];
        ((f32 *)&moby->rot)[1] = -1.5707964f;
        ((f32 *)&moby->pos)[2] += 1.0f;
        moby->scale = *(f32 *)(moby->pclass + 0x24) * 3.0f;
        if (pvars->f1F != 0) {
            moby->f31 = 0;
            moby->flags |= 1;
            func_L01_004450F0(moby, 1, -1);
        } else {
            func_L01_004450F0(moby, 2, -1);
        }
    }
    switch (moby->state) {
    case 1:
        if (func_L01_00456250(moby) == 0) {
            if (moby->fB0 == 0xFF) {
                return;
            }
            if (!(D_001BBC40[D_001D545C][moby->fB0] & 0x80)) {
                return;
            }
        }
        if (moby->fB0 != 0xFF) {
            func_L01_0043B510(moby->fB0);
        }
        moby->f31 = 1;
        moby->flags &= ~1;
        func_L01_004450F0(moby, 2, -1);
        break;
    case 2:
        if (D_001D5530[pvars->item] != 0) {
            func_003C2880(moby);
            return;
        }
        ((f32 *)&moby->rot)[0] = func_0038DAB8(((f32 *)&moby->rot)[0], 0.0837758109f);
        if (func_L04_003F5AF8((u8 *)moby)) {
            func_L04_003F5B78((u8 *)moby);
        }
        break;
    case 3:
        if (D_001CCFD0_003F56F8.f76 == 0 && D_001CCFD0_003F56F8.f9E == 3 && D_001CCFD0_003F56F8.f98 < 7000) {
            func_003A1798();
        }
        hero_data = D_001A4BE0;
        *(s16 *)(hero_data + 0x1DC) = 3;
        D_L04_001DFB34.f4 = 1;
        func_L04_003F5E38((u8 *)moby);
        moby->pos = *(vu0_q *)(hero_data + 0x80);
        moby->rot = *(vu0_q *)(hero_data + 0x90);
        if (*(s32 *)(hero_data + 0xC08) & 2) {
            func_L01_0050FB40(0, 0, 25.0f);
        }
        if (moby->f42 != 1) {
            return;
        }
        if (!(moby->f60 & 2)) {
            return;
        }
        if (moby->f43 != 0) {
            func_003C3A10(moby, 0, 0, 0);
        }
        moby->f31 = 0;
        moby->flags |= 1;
        func_L01_004450F0(moby, 4, -1);
        break;
    case 4:
        if (func_0038CB00(&pvars->timer) == 0) {
            return;
        }
        if (pvars->item != 0xFF) {
            func_L01_0044CCC8(pvars->item);
            func_0039EF28();
            func_L01_0044FC48(pvars->item, 0);
        }
        D_L04_001DF75C = 0;
        func_L01_004F50C8(D_001A4C60, D_001A4C60 + 0x10, 0, 0);
        func_L01_003EB5E0(0, 0);
        func_0039EC28(0, -1);
        func_003C2880(moby);
        break;
    }
}
/* localdecomp:end func_L04_003F56F8 */

/* localdecomp:start func_L04_003F5AF8 */
extern u8 D_001A4BE0[];
extern s32 func_00382380(void *, s32, s32);
extern f32 func_L01_0040E548(void *, void *);

/* Tests whether the grounded hero has reached the pickup: inside the cuboid at pvar +0x14, or
   else within the radius at +0x18. */
u8 func_L04_003F5AF8(u8 *moby) {
    u8 *hero_data = D_001A4BE0;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 cuboid;

    if (*(s32 *)(hero_data + 0x360) == 0) {
        return 0;
    }
    cuboid = *(s32 *)(pvars + 0x14);
    if (cuboid != -1) {
        return func_00382380(hero_data + 0x80, cuboid, 0);
    }
    return func_L01_0040E548(moby + 0x10, hero_data + 0x80) < *(f32 *)(pvars + 0x18) * *(f32 *)(pvars + 0x18);
}
/* localdecomp:end func_L04_003F5AF8 */

/* localdecomp:start func_L04_003F5B78 */
typedef int u128_003F5B78 __attribute__((mode(TI)));
typedef struct { u8 pad[0x24]; s32 i24; u8 pad28[0x6C - 0x28]; s32 i6C; u8 pad70[0x94 - 0x70]; s32 i94; } G_003F5B78;
extern u8 D_001D5469;
extern s32 D_L04_001DF75C_003F5B78;
extern G_003F5B78 D_001CCFD0;
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_0038A238(s32);
extern void func_L01_004ED658_003F5B78(s32);
extern void func_L01_004F50C8_003F5B78(void *, void *, s32, s32);
extern void func_L01_003EB438_003F5B78(s32, void *, void *, s32, s32, s32);
extern void func_L01_003EB350_003F5B78(s32, void *);
extern void func_L01_003EB3C0_003F5B78(s32, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_0050FB40_003F5B78(s32, s32, f32);
extern void func_003A2B68(s32, s32);
extern void func_L01_004450F0_003F5B78(void *, s32, s32);

/* Starts the pickup scene: fades, moves the hero and camera to spots beside the pickup, moves
   the pickup to the hero, and requests a voice line. */
void func_L04_003F5B78(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 hero_pos[4];
    f32 hero_angles[4];
    f32 camera_pos[4];
    f32 camera_angles[4];
    u8 *hero_data;
    *(f32 *)(moby + 0x2C) = (*(f32 **)(moby + 0x24))[0x24/4];
    hero_pos[0] = func_0038D098(*(f32 *)(pvars + 0x10)) * 2.5f;
    hero_pos[1] = func_0038D0B0(*(f32 *)(pvars + 0x10)) * 2.5f;
    hero_pos[2] = 0.0f;
    vec_add_ab(hero_pos, hero_pos, pvars);
    qzero(hero_angles);
    hero_angles[2] = func_0038DAB8(*(f32 *)(pvars + 0x10), 3.1415927f);
    func_0038A238(8);
    hero_data = D_001A4BE0;
    if (hero_data[0x25E4] == 3) {
        func_L01_004ED658_003F5B78(0);
    }
    func_L01_004F50C8_003F5B78(hero_pos, hero_angles, 0x74, 0);
    camera_pos[0] = func_0038D098(*(f32 *)(pvars + 0x10)) * 1.25f;
    camera_pos[1] = func_0038D0B0(*(f32 *)(pvars + 0x10)) * 1.25f;
    camera_pos[2] = 0.0f;
    camera_pos[0] = camera_pos[0] + func_0038D098(func_0038DAB8(*(f32 *)(pvars + 0x10), 1.5707964f)) * 4.0f;
    camera_pos[1] = camera_pos[1] + func_0038D0B0(func_0038DAB8(*(f32 *)(pvars + 0x10), 1.5707964f)) * 4.0f;
    vec_add_ab(camera_pos, camera_pos, pvars);
    camera_pos[2] = camera_pos[2] + 1.0f;
    qzero(camera_angles);
    camera_angles[2] = func_0038DB00(*(f32 *)(pvars + 0x10), 1.5707964f);
    func_L01_003EB438_003F5B78(0, camera_pos, camera_angles, 1, 0, 0);
    func_L01_003EB350_003F5B78(0, camera_pos);
    func_L01_003EB3C0_003F5B78(0, camera_angles);
    *(u128_003F5B78 *)(moby + 0x10) = *(u128_003F5B78 *)(hero_data + 0x80);
    *(u128_003F5B78 *)(moby + 0xF0) = *(u128_003F5B78 *)(hero_data + 0x90);
    if (moby[0x43] != 1) {
        func_003C3A10(moby, 1, 0, 0);
    }
    func_L01_0050FB40_003F5B78(0x66, 0, 0.0f);
    if (D_001D5469 != 0) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    hero_data[0x25F0] = 1;
    D_L04_001DF75C_003F5B78 = 1;
    *(s16 *)(pvars + 0x1C) = 0x32;
    if (D_001CCFD0.i6C == 0) {
        if (D_001CCFD0.i24 == -1 && D_001CCFD0.i94 == 0) {
            func_003A2B68(0xEB8, 0);
        }
    }
    func_L01_004450F0_003F5B78(moby, 3, -1);
}
/* localdecomp:end func_L04_003F5B78 */

/* localdecomp:start func_L04_003F5E38 */
extern f32 func_L01_004395E0(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_003EB3C0(s32, void *);
extern u8 D_001A4BE0[];

/* Places the scripted camera 5 units from the hero and 1 up, facing back at him, sweeping around
   him as the moby's animation runs from frame 0 to 170. */
void func_L04_003F5E38(u8 *moby) {
    vu0_v4 camera_pos;
    vu0_v4 camera_angles;
    f32 progress;
    f32 frame;
    f32 yaw;
    u8 *hero_data;

    if (moby[0x42] == 1) {
        frame = func_L01_004395E0(moby);
    } else {
        frame = 170.0f;
    }
    progress = frame / 170.0f;
    hero_data = D_001A4BE0;
    yaw = func_0038DAB8(progress * 0.69813168f - 0.34906584f, *(f32 *)(hero_data + 0x98));
    camera_pos.x = func_0038D098(yaw) * 5.0f;
    camera_pos.y = func_0038D0B0(yaw) * 5.0f;
    camera_pos.z = 0.0f;
    vec_add_ba(&camera_pos, &camera_pos, hero_data + 0x80);
    camera_pos.z += 1.0f;
    qzero(&camera_angles);
    camera_angles.z = func_0038DAB8(yaw, 3.14159012f);
    camera_angles.y = progress * -0.17f;
    func_L01_003EB350(0, &camera_pos);
    func_L01_003EB3C0(0, &camera_angles);
}
/* localdecomp:end func_L04_003F5E38 */
