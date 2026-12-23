#include "common.h"

typedef struct { u8 pad[0x60]; u8 x60; } V_3D6A28;
typedef struct { u8 pad[0x68]; V_3D6A28 *x68; } M_3D6A28;
typedef struct { u8 pad[0x70]; u8 x70[0x100]; s32 x170; u8 pad174[0x18C - 0x174]; M_3D6A28 *x18C; } B_3D6A28;
typedef struct { u8 pad[0xA8]; u8 xA8; } O_3D6A28;

typedef struct { s32 x0; f32 x4; s32 x8; f32 xC; u8 pad10[0x20 - 0x10]; s32 x20; s32 x24; u8 pad28[0x3C - 0x28]; s32 x3C; u8 pad40[0x54 - 0x40]; s32 x54; } Src_003D9000;
typedef struct { u8 pad[0x68]; Src_003D9000 *x68; } Req_003D9000;
typedef struct { u8 pad[0x160]; f32 x160; s32 x164; f32 x168; s32 x16C; s32 x170; s32 x174; u8 pad178[0x180 - 0x178]; s32 x180; s32 x184; } Dst_003D9000;
typedef struct { u8 pad[0x68]; Dst_003D9000 *x68; } Obj_003D9000;

/* localdecomp:start func_L12_003D7BE8 */
#include "vu0.h"

typedef int u128_003D7BE8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003D7BE8;
typedef struct { V4_003D7BE8 r[4]; } M4_003D7BE8;
typedef struct {
    u8 pad0[0x130];
    V4_003D7BE8 x130;
    u8 pad140[0x14C - 0x140];
    s16 x14C;
    u8 pad14E[0x174 - 0x14E];
    s32 x174;
    u8 pad178[0x17C - 0x178];
    s32 x17C;
    u8 pad180[0x190 - 0x180];
    f32 x190;
    f32 x194;
    s32 x198;
    f32 x19C;
    u8 pad1A0[0x220 - 0x1A0];
    u8 x220[0x284 - 0x220];
    f32 x284;
} Vars_003D7BE8;
typedef struct {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[0x43 - 0x21];
    u8 x43;
    u8 pad44[0x60 - 0x44];
    u8 x60;
    u8 pad61[0x68 - 0x61];
    Vars_003D7BE8 *x68;
    u8 pad6C[0x96 - 0x6C];
    u16 x96;
} Moby_003D7BE8;
typedef struct {
    u8 pad0[0xD0];
    u8 xD0;
    u8 padD1[0xDC - 0xD1];
    void *xDC;
} Ent_003D7BE8;

extern u8 D_001A30B0[];
extern u8 D_L12_001D6700[] __attribute__((section(".sdata")));
extern f32 D_L12_001DF018;
extern f32 D_L12_001DF01C;
extern f32 D_L12_001DF020;
extern s32 D_L12_001DF094;
extern s32 D_L12_001DF098;
extern s32 D_L12_001DF09C;
extern s32 D_L12_001DF0A0;
extern s32 D_L12_001DF0A4;
extern s32 D_L12_001DF0A8;
extern s32 D_L12_001DF0AC;
extern f32 D_L12_001DF0B0;
extern s32 D_L12_001DF0B4;
extern s32 D_L12_001DF0B8;
extern f32 D_L12_001DF0BC;
extern f32 D_L12_001DF0C0;
extern f32 D_L12_001DF0C4;
extern f32 D_L12_001DF0C8;
extern f32 D_L12_001DF0CC;
extern f32 D_L12_001DF0D0;
extern f32 D_L12_001DF0D4;
extern f32 D_L12_001DF0D8;
extern s32 D_L12_001DF840;
__asm__(".extern D_L12_001DF018, 4");
__asm__(".extern D_L12_001DF01C, 4");
__asm__(".extern D_L12_001DF020, 4");
__asm__(".extern D_L12_001DF094, 4");
__asm__(".extern D_L12_001DF098, 4");
__asm__(".extern D_L12_001DF09C, 4");
__asm__(".extern D_L12_001DF0A0, 4");
__asm__(".extern D_L12_001DF0A4, 4");
__asm__(".extern D_L12_001DF0A8, 4");
__asm__(".extern D_L12_001DF0AC, 4");
__asm__(".extern D_L12_001DF0B0, 4");
__asm__(".extern D_L12_001DF0B4, 4");
__asm__(".extern D_L12_001DF0B8, 4");
__asm__(".extern D_L12_001DF0BC, 4");
__asm__(".extern D_L12_001DF0C0, 4");
__asm__(".extern D_L12_001DF0C4, 4");
__asm__(".extern D_L12_001DF0C8, 4");
__asm__(".extern D_L12_001DF0CC, 4");
__asm__(".extern D_L12_001DF0D0, 4");
__asm__(".extern D_L12_001DF0D4, 4");
__asm__(".extern D_L12_001DF0D8, 4");

extern s32 func_L12_003D84A0(void *, void *);
extern void func_L12_003D89F8(void *, s32);
extern void func_L12_003D8B20(void *, void *, s32);
extern void func_L12_003D8C30(void *);
extern void func_L12_003D8DB8(void *);
extern s32 func_L01_004561B8(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
extern void func_L01_00404A10(void *, void *);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern u8 *func_L01_004637C8(void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_003C2EC0(void *, s32, void *);
extern void func_L07_003CAE10(void *, void *, void *, s32, void *, s32, u32, f32, f32);
extern void func_L01_0046B458(void *, f32, s32, f32, s32, s32, s32, void *, f32, s32);
extern void func_L01_00470C78(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_00446780(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern void func_L01_00456230(void *, s32);

/* Update of what is probably a gun turret. It tracks a target, spins up, then fires from joint 3
   every ninth frame with a muzzle flash and particles, and spins down once the target is lost. */
void func_L12_003D7BE8(Moby_003D7BE8 *moby) {
    Vars_003D7BE8 *pvars = moby->x68;
    Ent_003D7BE8 *slot;
    s32 slot_index;
    f32 radius_squared;
    s32 i;
    V4_003D7BE8 muzzle_pos;
    V4_003D7BE8 velocity;
    V4_003D7BE8 random_offset;
    M4_003D7BE8 joint_matrix;
    V4_003D7BE8 aim_point;
    V4_003D7BE8 shot_start;
    V4_003D7BE8 flash_pos;

    if (moby->x20 == 0 && func_L12_003D84A0(moby, pvars) == 0) {
        return;
    }
    if (func_L12_003D8808((O_3D6A28 *)moby, (B_3D6A28 *)pvars) == 0) {
        func_L12_003D89F8(moby, 1);
        return;
    }
    switch (moby->x20) {
    /* State 1: idle. 2: found a target. 3: spinning up. 4: spinning down. 5: firing. */
    case 1:
        if (func_L01_004561B8(moby)) {
            func_003C3A10(moby, 1, 0, 12);
        }
        slot_index = pvars->x17C;
        if (slot_index != -1) {
            slot = (Ent_003D7BE8 *)(D_001A30B0 + slot_index * 0x80);
            if (slot->xDC == moby && slot->xD0 != 0) {
                func_003A4F28(slot_index);
            }
        }
        pvars->x17C = -1;
        func_L12_003D8B20(moby, pvars, 0);
        func_L12_003D8C30(moby);
        if (pvars->x14C != 0) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            func_003C3A10(moby, 2, 0, 4);
        }
        func_L12_003D8B20(moby, pvars, 1);
        if (moby->x60 & 2) {
            func_003C3A10(moby, 3, 0, 4);
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            if (pvars->x17C == -1 || ((Ent_003D7BE8 *)(D_001A30B0 + pvars->x17C * 0x80))->xDC != moby
                || ((Ent_003D7BE8 *)(D_001A30B0 + pvars->x17C * 0x80))->xD0 == 0) {
                pvars->x17C = func_003A52A0(0, 4, moby);
            }
        }
        if (moby->x43 != 3) {
            func_003C3A10(moby, 3, 0, 10);
        }
        func_L12_003D8B20(moby, pvars, 1);
        func_L12_003D8C30(moby);
        pvars->x190 += D_L12_001DF01C;
        if (D_L12_001DF018 <= pvars->x190) {
            pvars->x190 = D_L12_001DF018;
            func_L01_004450F0(moby, 5, -1);
        }
        pvars->x284 = pvars->x194 = func_0038DAB8(pvars->x194, pvars->x190);
        func_L01_0044E850(moby, pvars->x220, 2, 0.043200001f, 0.43200004f);
        if (pvars->x14C == 0) {
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            func_003C3A10(moby, 1, 0, 12);
        }
        func_L12_003D8B20(moby, pvars, 1);
        func_L12_003D8C30(moby);
        pvars->x190 -= D_L12_001DF020;
        if (pvars->x190 <= 0.0f) {
            pvars->x190 = 0.0f;
            func_L01_004450F0(moby, 1, -1);
        }
        pvars->x284 = pvars->x194 = func_0038DAB8(pvars->x194, pvars->x190);
        func_L01_0044E850(moby, pvars->x220, 2, 0.043200001f, 0.43200004f);
        slot_index = pvars->x17C;
        if (slot_index != -1) {
            slot = (Ent_003D7BE8 *)(D_001A30B0 + slot_index * 0x80);
            if (slot->xDC == moby && slot->xD0 != 0) {
                func_003A4F28(slot_index);
            }
        }
        pvars->x17C = -1;
        if (pvars->x14C != 0) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 5:
        moby->x96++;
        if (moby->x43 != 3) {
            func_003C3A10(moby, 3, 0, 10);
        }
        func_L12_003D8B20(moby, pvars, 1);
        func_L12_003D8C30(moby);
        pvars->x284 = pvars->x194 = func_0038DAB8(pvars->x194, pvars->x190);
        func_L01_0044E850(moby, pvars->x220, 2, 0.043200001f, 0.43200004f);
        if (pvars->x198 != 0) {
            func_L01_00404A10(func_L12_003D8DB8, moby);
        }
        if (pvars->x14C == 0) {
            func_L01_004450F0(moby, 4, -1);
        } else {
            func_003C2F58(moby, 3, &muzzle_pos);
            for (i = 0; i < D_L12_001DF0B4; i++) {
                *(u128_003D7BE8 *)&random_offset = 0;
                random_offset.x = func_003824E0(D_L12_001DF0BC, D_L12_001DF0C0);
                random_offset.y = func_003824E0(D_L12_001DF0BC, D_L12_001DF0C0);
                random_offset.z = func_003824E0(D_L12_001DF0C4, D_L12_001DF0C8);
                velocity = random_offset;
                func_0038CF68(&velocity, &velocity, D_L12_001DF0B0 * 0.020000001f);
                func_L01_004637C8(&muzzle_pos, &velocity,
                                  (D_L12_001DF0A0 << 24) | (D_L12_001DF09C << 16) | (D_L12_001DF098 << 8) | D_L12_001DF094,
                                  (D_L12_001DF09C << 16) | (D_L12_001DF098 << 8) | D_L12_001DF094,
                                  D_L12_001DF0A4, D_L12_001DF0A8, D_L12_001DF0AC, D_L12_001DF0B8);
            }
            if (moby->x96 >= 9) {
                pvars->x198 = 4;
                moby->x96 = 0;
                func_003C2EC0(moby, 3, &joint_matrix);
                velocity = joint_matrix.r[1];
                random_offset = joint_matrix.r[3];
                func_0038CF68(&velocity, &velocity, D_L12_001DF0CC * 0.020000001f);
                shot_start = joint_matrix.r[3];
                flash_pos = joint_matrix.r[3];
                vec_add_ab(&aim_point, &shot_start, &velocity);
                func_L07_003CAE10(&shot_start, &velocity, moby, 0, 0, -1, 0xFFFFFFFF, D_L12_001DF0D0, pvars->x19C);
                func_L01_0046B458(&flash_pos, D_L12_001DF0D4 * 7.0f, 7, 0.1f, 0xBF204080, 2, 1, D_L12_001D6700, 0.0f, 1);
                func_L01_0046B458(&flash_pos, D_L12_001DF0D4 * 5.0f, 7, 0.1f, 0xBF2040A0, 2, -1, D_L12_001D6700, 0.0f, 1);
                func_L01_0046B458(&flash_pos, D_L12_001DF0D4 * 3.5f, 7, 0.1f, 0xC0FFFFFF, 2, 1, D_L12_001D6700, 0.0f, 1);
                func_L01_0046B458(&flash_pos, D_L12_001DF0D4 * 2.5f, 7, 0.1f, 0xB0FFFFFF, 2, -1, D_L12_001D6700, 0.0f, 1);
                func_L01_00470C78(&flash_pos, 6, 1.08f, 0.84000003f, 0x46787878, 2, 2, D_L12_001D6700, 0, 2, 6, 1);
                func_L01_00470C78(&flash_pos, 8, 2.0400002f, 0.84000003f, 0x46787878, 2, -1, D_L12_001D6700, 1, 2, 6, 1);
                func_L01_00470C78(&flash_pos, 8, 2.4f, 1.8000001f, 0x2D787878, 2, 1, D_L12_001D6700, 1, 2, 6, 1);
            }
            /* Each moby runs this damage test only on some frames, chosen by its address. */
            if ((D_L12_001DF840 & 0xC) == (((s32)moby >> 8) & 0xC)) {
                radius_squared = D_L12_001DF0D8 * D_L12_001DF0D8;
                if (func_L01_0040E548(&muzzle_pos, &pvars->x130) < radius_squared) {
                    func_L01_00446780((u8 *)moby, (u8 *)&pvars->x130, 0x10001, 1, 1, 0, 0.5f, pvars->x19C * 3.0f, 1.0f);
                }
            }
        }
        break;
    }
    if (pvars->x14C == 0 || pvars->x174 != 0) {
        func_L01_00456230(moby, 1);
    } else {
        func_L01_00456230(moby, 0);
    }
}
/* localdecomp:end func_L12_003D7BE8 */

/* localdecomp:start func_L12_003D84A0 */
typedef int u128_003D84A0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003D84A0;

typedef struct {
    u8 pad0[0x10]; u128_003D84A0 x10; u8 pad20[0x38 - 0x20]; unsigned long x38; u8 pad40[0x100 - 0x40];
} Moby_003D84A0;

typedef struct {
    u8 pad0[0x10]; u128_003D84A0 x10; u8 x20; u8 pad21[0x30 - 0x21];
    u8 x30; u8 x31; s16 x32; u16 x34; u8 pad36[0x38 - 0x36]; unsigned long x38;
    u8 pad40[0xC0 - 0x40]; u8 xC0[0x30]; V4_003D84A0 xF0;
} Part_003D84A0;

typedef struct {
    u8 pad0[0x40]; f32 x40; f32 x44; f32 x48; u8 pad4C[0x50 - 0x4C];
    s32 x50; s32 x54; s32 x58; u8 pad5C[0x61 - 0x5C]; u8 x61; u8 x62;
} Fx_003D84A0;

typedef struct S18C_003D84A0 {
    u8 pad0[0x10]; u128_003D84A0 x10; u8 pad20[0x30 - 0x20]; u8 x30; u8 pad31; s16 x32;
    u8 pad34[0x64 - 0x34]; void (*x64)(struct S18C_003D84A0 *); Fx_003D84A0 *x68;
} S18C_003D84A0;

typedef struct {
    u8 pad0[0x30]; u128_003D84A0 x30; u8 pad40[0x70 - 0x40]; V4_003D84A0 x70;
} Path_003D84A0;

typedef struct { u8 pad0[0x70]; f32 x70; u8 pad74[0x80 - 0x74]; } Blk_003D84A0;

typedef struct {
    u8 pad0[0x30]; f32 x30; s16 x34; u8 pad36[2]; u8 x38; u8 x39; u8 x3A; u8 pad3B[3];
    u8 x3E; u8 x3F; s32 x40; u8 x44; u8 pad45[0x58 - 0x45]; u8 x58; u8 x59;
    u8 pad5A[0x64 - 0x5A]; u8 x64; u8 pad65[0x81 - 0x65]; u8 x81; u8 pad82[0xB8 - 0x82];
    u8 xB8; u8 padB9[0xE7 - 0xB9]; u8 xE7; u8 padE8[0x150 - 0xE8];
    s32 x150; u8 pad154[0x15E - 0x154]; u8 x15E; u8 pad15F[0x17C - 0x15F];
    s32 x17C; s32 x180; s32 x184; s32 x188; S18C_003D84A0 *x18C; s32 x190; s32 x194; s32 x198;
    f32 x19C; Blk_003D84A0 x1A0; Blk_003D84A0 x220;
} Obj_003D84A0;

typedef void (*Fn_003D84A0)(Moby_003D84A0 *);

extern Fn_003D84A0 *func_L01_0043B548(s32, s32);
extern void func_0038CB78(void *, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern Part_003D84A0 *func_003C24B0(s32, s32);
extern s32 func_L01_0043B618(Part_003D84A0 *);
extern void func_L01_0043B750(s32, Part_003D84A0 *);
extern void func_0038D308(void *, void *);
extern void func_003C7C38(Part_003D84A0 *);
extern void func_003C3938(Moby_003D84A0 *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);

extern Path_003D84A0 *D_L12_001DFE00;
extern Moby_003D84A0 *D_L12_001DFD1C;
extern s32 D_L12_001DF030[] __attribute__((section(".sdata"))); __asm__(".extern D_L12_001DF030, 4");
extern f32 D_L12_001DF03C; __asm__(".extern D_L12_001DF03C, 4");
extern f32 D_L12_001DF040; __asm__(".extern D_L12_001DF040, 4");
extern f32 D_L12_001DF044; __asm__(".extern D_L12_001DF044, 4");

/* Sets up the turret on its first update: health, collision and joint layers, three extra mobys
   on its cuboid and a class 0x1E6F shield around it. Returns 0 if class 0x19E1's routine takes
   the moby over instead, else 1. */
s32 func_L12_003D84A0(void *moby_arg, void *pvars_arg) {
    Moby_003D84A0 *moby = moby_arg;
    Obj_003D84A0 *pvars = pvars_arg;
    Path_003D84A0 *cuboid;
    V4_003D84A0 rotation;
    Part_003D84A0 *part;
    S18C_003D84A0 *shield;
    Fx_003D84A0 *shield_pvars;
    s32 i;
    s32 moby_index;

    if (pvars->x150 > 0) {
        Fn_003D84A0 *f = func_L01_0043B548(0x19E1, 0x6C);
        pvars->x150 = -1;
        pvars->x15E = 6;
        (*f)(moby);
        return 0;
    }
    pvars->xB8 = 0xFF;
    pvars->xE7 = 1;
    pvars->x81 = 0xFF;
    pvars->x38 = 2;
    pvars->x3A = 0x20;
    pvars->x58 = 8;
    pvars->x59 = 1;
    pvars->x3E = 3;
    pvars->x40 = 0;
    pvars->x39 = 0;
    pvars->x3F = 0;
    pvars->x64 = 0;
    if (pvars->x34 == 0) {
        pvars->x34 = 500;
    }
    pvars->x17C = -1;
    pvars->x190 = 0;
    pvars->x194 = 0;
    pvars->x30 = pvars->x34;
    pvars->x198 = 0;
    if (pvars->x44 != 0) {
        pvars->x19C = pvars->x44;
    } else {
        pvars->x19C = 1.0f;
    }
    func_0038CB78(&pvars->x1A0, 0, 0x80);
    func_0038CB78(&pvars->x220, 0, 0x80);
    pvars->x1A0.x70 = 1.0f;
    pvars->x220.x70 = 1.0f;
    cuboid = &D_L12_001DFE00[pvars->x180];
    rotation = cuboid->x70;
    if (pvars->x184 != 0) {
        rotation.z = func_0038DAB8(rotation.z, 1.5707964f);
    } else {
        rotation.z = func_0038DB00(rotation.z, 1.5707964f);
    }
    if (pvars->x180 != -1) {
        pvars->x188 = -1;
        for (i = 0; i < 3; i++) {
            part = func_003C24B0(D_L12_001DF030[i], 0);
            if (i == 0) {
                pvars->x188 = func_L01_0043B618(part);
            } else {
                func_L01_0043B750(pvars->x188, part);
            }
            part->x10 = cuboid->x30;
            part->xF0 = rotation;
            func_0038D308(part->xC0, &part->xF0);
            if (pvars->x184 != 0) {
                part->x34 |= 0x8000;
            }
            part->x20 = 1;
            part->x30 = 0xFF;
            part->x34 &= ~1;
            part->x32 = 0xFF;
            part->x31 = 1;
            part->x38 = moby->x38;
            func_003C7C38(part);
            part->x34 |= 0x146;
        }
    }
    shield = (S18C_003D84A0 *)func_003C24B0(0x1E6F, 0xA0);
    pvars->x18C = shield;
    if (shield != 0) {
        shield->x10 = moby->x10;
        shield_pvars = shield->x68;
        pvars->x18C->x30 = 0xC0;
        pvars->x18C->x32 = 0x80;
        func_0038CB78(shield_pvars, 0, 0xA0);
        shield_pvars->x40 = D_L12_001DF03C;
        shield_pvars->x44 = D_L12_001DF040;
        shield_pvars->x48 = D_L12_001DF044;
        shield_pvars->x50 = -10;
        moby_index = moby - D_L12_001DFD1C;
        shield_pvars->x54 = moby_index;
        shield_pvars->x58 = moby_index;
        shield_pvars->x61 = 1;
        shield_pvars->x62 = 0;
        pvars->x18C->x64(pvars->x18C);
    }
    func_003C3938(moby, 1, 0);
    func_L01_004450F0(moby, 1, -1);
    return 1;
}
/* localdecomp:end func_L12_003D84A0 */
