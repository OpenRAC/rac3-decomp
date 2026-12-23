#include "common.h"

typedef struct {
    char pad0[0x10];
    u8 count;
} Anim;
typedef struct {
    char pad0[0x48];
    Anim *anims[1];
} Class;
typedef struct {
    char pad0[0x24];
    Class *cls;
    char pad28[0x40 - 0x28];
    u8 unk40;
    u8 unk41;
    u8 unk42;
    u8 unk43;
    s32 unk44;
    char pad48[0x58 - 0x48];
    s32 unk58;
    s32 unk5C;
} Moby;
typedef struct {
    char data[0x600];
} Buf;
typedef struct {
    u8 pad0[0xC20];
    s32 xC20;
    s32 xC24;
    s32 xC28;
} D_001A4BE0_t;
typedef struct {
    u8 pad0[0x20];
    u8 b32;
    u8 pad21[0x34 - 0x21];
    u16 h52;
    u8 pad36[0xAA - 0x36];
    s16 h170;
} M_50C8E8;
typedef struct {
    M_50C8E8 *p[3];
    u8 padC[0x28 - 0xC];
    s32 w40;
    u8 pad2C[0x50 - 0x2C];
} E_50C8E8;
typedef struct {
    u8 pad0[0xBF8];
    M_50C8E8 *p3064;
    u8 padBFC[0x1200 - 0xBFC];
    E_50C8E8 e[1];
    u8 pad1250[0x12FC - 0x1250];
    M_50C8E8 *p4860;
    u8 pad1300[0x1A24 - 0x1300];
    M_50C8E8 *p6692;
    u8 pad1A28[0x25E4 - 0x1A28];
    u8 b9700;
} G_50C8E8;
typedef struct {
    u8 pad0[0x44];
    s16 h68;
    u8 pad46[0x1A0 - 0x46];
    M_50C8E8 *arr[1];
} H_50C8E8;
typedef struct {
    u8 pad0[0x20];
    s16 h32;
} K_50C8E8;
typedef struct {
    f32 m[16];
} M_0050D430;
typedef struct {
    f32 v[4];
} V_0050D430;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_50D4D8;
typedef struct {
    u8 pad0[64];
    Vec4_50D4D8 m;
    u8 pad50[9636];
    u8 b25F4;
} G_50D4D8;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 m0[64];
    u8 m40[9716 - 64];
    u8 mode;
} S_50D530;
typedef struct {
    f32 m0[4][4];
    f32 m1[4][4];
    u8 pad[0x25F4 - 0x80];
    u8 mode;
} Cam50D5B0;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_00511618;
typedef struct {
    u8 m0[64];
    u8 m40[9716 - 64];
    u8 mode;
} S_50D870;
typedef struct {
    u8 pad[138];
    u16 h8A;
    u8 pad2[240 - 140];
} S_50D8F8;
typedef struct {
    u8 pad0[0x8A];
    u16 h8A;
    u8 pad8C[0xF0 - 0x8C];
} S_50DA08;
typedef struct {
    u8 arr[0x40];
} S_50DA08a;
typedef struct {
    s32 arr[0x40];
} S_50DA08b;
typedef struct {
    u8 pad0[52];
    s32 x34;
} G_0050F828;

typedef struct {
    u8 pad0[0x78];
    s32 color78;
} Node_005124D8;
typedef struct {
    u8 pad0[0x1340];
    Node_005124D8 *p1340;
    Node_005124D8 *p1344;
    Node_005124D8 *p1348;
    u8 pad134C[0x1390 - 0x134C];
    Node_005124D8 *p1390;
    u8 pad1394[0x2890 - 0x1394];
    f32 f2890;
    f32 f2894;
    f32 f2898;
    f32 f289C;
} Glob_005124D8;

typedef struct Manip_00512A30 {
    u8 pad0;
    u8 initialized;
    u8 pad2[0x1E];
    f32 scale[3];
    u8 pad2C[0x14];
} Manip_00512A30;

/* declared by functions of L01_0050F9E8.c, which this file was cut from */
extern D_001A4BE0_t D_001A4BE0;
extern s32 D_L01_001D6694;
extern s32 func_L01_00513EF0(void);
extern s32 D_L01_001D673C;
extern int D_001A71A4[];

/* localdecomp:start func_L01_00514378 */
/* Returns 0. */
s32 func_L01_00514378(void) {
    return 0;
}
/* localdecomp:end func_L01_00514378 */

/* localdecomp:start func_L01_00514380 */
extern void func_L01_005143C0_00514380();

/* Runs the vehicle-kind test func_L01_005143C0 for kind 0. Declared void: the answer stays in
   the return register. */
void func_L01_00514380(void) {
    func_L01_005143C0_00514380(0);
}
/* localdecomp:end func_L01_00514380 */

/* localdecomp:start func_L01_005143A0 */
s32 func_L01_005143C0(s32);

/* Runs the vehicle-kind test func_L01_005143C0 for kind 3. Declared void: the answer stays in
   the return register. */
void func_L01_005143A0(void) {
    func_L01_005143C0(3);
}
/* localdecomp:end func_L01_005143A0 */

/* localdecomp:start func_L01_005143C0 */
/* The hero object at D_001A4BE0, as this function sees it. */
typedef struct {
    u8 pad0[0x35C];
    u8 *other;
    u8 pad360[0x19E0 - 0x360];
    u8 *vehicle;
    u8 pad19E4[0x25C4 - 0x19E4];
    s32 state;
} Hero_005143C0;

extern s32 D_001D545C;

/* Vehicle-type test for the hero's current state. PAL's jump table
 * jtbl_002BE6B0 lists case 4 first, then 0, 1, 5, 2, 3, so the switch body
 * keeps that order; the cases' values are those the table points at. */
s32 func_L01_005143C0(s32 kind)
{
    Hero_005143C0 *hero = (Hero_005143C0 *)&D_001A4BE0;
    u8 *vehicle = hero->vehicle;
    u8 *other = hero->other;
    s32 result = 0;

    if (hero->state == 0x31) {
        if (vehicle != 0) {
            switch (kind) {
            case 4: {
                s32 is_mode = D_001D545C == 9;
                result = (*(s16 *)(vehicle + 0xAA) == 0x1A17) & is_mode;
                break;
            }
            case 0:
                result = *(s16 *)(vehicle + 0xAA) == 0xFBF;
                break;
            case 1:
                result = *(s16 *)(vehicle + 0xAA) == 0x905;
                break;
            case 5:
                result = *(s16 *)(vehicle + 0xAA) == 0x107E;
                break;
            case 2:
                result = *(s16 *)(vehicle + 0xAA) == 0xEEF;
                break;
            case 3:
                result = *(s16 *)(vehicle + 0xAA) == 0x1AD5;
                break;
            }
        } else if (other != 0 && kind == 3) {
            result = *(s16 *)(other + 0xAA) == 0xC20;
        }
    }
    return result;
}
/* localdecomp:end func_L01_005143C0 */

/* localdecomp:start func_L01_00514490 */
extern s32 D_001D545C;
extern int D_001A71A4[];
/* Returns 1 when the hero is in state 49 on level 4 or 11 and the kind 3 vehicle test is false. */
int func_L01_00514490(void)
{
    extern void func_L01_005143A0(void);
    int result = 0;
    int level;
    if (((int (*)(void))func_L01_005143A0)() != 0) goto out;
    if (D_001A71A4[0] != 49) goto out;
    level = D_001D545C;
    if (level != 4 && level != 11) goto out;
    result = 1;
out:
    return result;
}
/* localdecomp:end func_L01_00514490 */

LINKER_REMNANT("asm/levels", func_L01_005144F8);

/* localdecomp:start func_L01_00514508 */
#include "vu0.h"
typedef struct {
    u8 pad[0x15F4];
    f32 maxAngle, minAngle;
    u8 pad15FC[4];
    u128_t zero0, zero1;
    u16 flags;
    u8 pad1622[0x42];
    f32 offset;
    u8 pad1668[0x48];
    s32 mode;
    u8 pad16B4[0x18];
    f32 scale;
    u8 pad16D0[0xF14];
    u8 character;
} Hero_00514508;
extern vu0_q D_001A61E0[];
extern u8 D_001A6110[];
extern f32 D_L01_001DBD58;
__asm__(".extern D_L01_001DBD58, 4");
extern f32 D_L01_001DBD5C;
extern u8 D_L01_001E2DC0[];
/* Sets the hero camera mode (0 off, 1 lock-strafe, 2 first person) with its eye height, view
   offset and pitch limits. */
void func_L01_00514508(s32 mode) {
    extern void func_0038CF68(void *, void *, f32);
    if (mode == 0) {
        Hero_00514508 *hero = (Hero_00514508 *)&D_001A4BE0;
        hero->flags |= 1;
        hero->mode = 0;
        if (hero->character == 1) hero->scale = 1.1f;
        else if (hero->character == 2) hero->scale = D_L01_001DBD58;
        else hero->scale = 1.75f;
        qzero(&D_001A61E0[0]);
        qzero(&D_001A61E0[1]);
        ((Hero_00514508 *)((u8 *)D_001A61E0 - 0x1600))->maxAngle = 1.5533430576324463f;
        ((Hero_00514508 *)((u8 *)D_001A61E0 - 0x1600))->minAngle = -1.5533430576324463f;
    } else {
        Hero_00514508 *hero;
        f32 offset;
        func_0038CF68(D_001A6110, D_L01_001E2DC0, 1.0f);
        hero = (Hero_00514508 *)(D_001A6110 - 0x1530);
        qzero(&hero->zero0);
        qzero(&hero->zero1);
        hero->flags &= ~1;
        switch (mode) {
        case 2:
            hero->mode = 2;
            if (hero->character == 1) hero->scale = 1.1f;
            else if (hero->character == 2) hero->scale = D_L01_001DBD58;
            else hero->scale = 1.75f;
            if (D_L01_001D673C) {
                ((Hero_00514508 *)&D_001A4BE0)->maxAngle = 1.2217304706573486f;
                ((Hero_00514508 *)&D_001A4BE0)->minAngle = -1.2217304706573486f;
            } else {
                ((Hero_00514508 *)&D_001A4BE0)->maxAngle = 1.5533430576324463f;
                ((Hero_00514508 *)&D_001A4BE0)->minAngle = -1.5533430576324463f;
            }
            break;        case 1:
            hero->mode = 1;
            if (hero->character == 1) hero->scale = 1.1f;
            else if (hero->character == 2) {
                offset = D_L01_001DBD5C;
                hero->scale = D_L01_001DBD58;
                *(f32 *)&hero->zero0 = offset;
                hero->offset = -offset;
            } else {
                hero->scale = 1.75f;
                *(f32 *)&hero->zero0 = -6.0f;
                hero->offset = 6.0f;
            }
            ((Hero_00514508 *)&D_001A4BE0)->maxAngle = 1.2217304706573486f;
            ((Hero_00514508 *)&D_001A4BE0)->minAngle = -1.0471975803375244f;
            ((s32 *)&((Hero_00514508 *)&D_001A4BE0)->zero0)[2] = 0;
            break;

        }
    }
}
/* localdecomp:end func_L01_00514508 */

/* localdecomp:start func_L01_00514720 */
extern s32 D_001D4C40;

/* Copies the four equipped item slots (gun, boots, suit, back) to slots_out. */
void func_L01_00514720(s32 *slots_out) {
    s32 *equipped = &D_001D4C40;
    s32 i;
    for (i = 0; i < 4; i++) {
        slots_out[i] = equipped[i];
    }
}
/* localdecomp:end func_L01_00514720 */

/* localdecomp:start func_L01_00514750 */
extern s32 D_001D4C40;
typedef struct {
    u8 pad0[0x25F8];
    s32 slot_requests[4];
} Hero_00514750;
/* For each of the four item slots whose wanted item differs from the equipped one, stores the
   wanted item in the hero's request array (0xCC for none). Returns 1 if any differed. */
s32 func_L01_00514750(s32 *wanted) {
    s32 changed = 0;
    Hero_00514750 *hero = (Hero_00514750 *)&D_001A4BE0;
    s32 i;
    for (i = 0; i < 4; i++) {
        if ((&D_001D4C40)[i] != wanted[i]) {
            changed = 1;
            hero->slot_requests[i] = wanted[i] ? wanted[i] : 0xCC;
        }
    }
    return changed;
}
/* localdecomp:end func_L01_00514750 */

/* localdecomp:start func_L01_005147A8 */
extern u8 D_001427AB[];
/* Sets the worn skin (-1 means none, 0). Returns 1 if the value fits in a byte, else 0. */
s32 func_L01_005147A8(s32 skin) {
    s32 ok;
    if (skin == -1) skin = 0;
    ok = 0;
    if ((u32)skin < 256) {
        ok = 1;
        D_001427AB[0] = skin;
    }
    return ok;
}
/* localdecomp:end func_L01_005147A8 */
