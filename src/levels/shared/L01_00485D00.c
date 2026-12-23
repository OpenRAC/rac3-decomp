#include "common.h"

typedef struct {
    int f0;
    char pad[64];
} S_002EA318;
typedef struct {
    s32 idx;
    u8 pad[0x40];
} S_482AE0;
typedef struct Obj Obj;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj *);
} ObjVt;
struct Obj {
    s32 pad;
    ObjVt *vt;
};
typedef struct {
    u8 pad0[56];
    u16 x38;
    u8 pad3A[182];
} Entry_00483CD8;
typedef struct Obj_484598 Obj_484598;
typedef struct {
    u8 pad[12];
    void (*fn)(Obj_484598 *);
} Vt_484598;
struct Obj_484598 {
    u8 pad[4];
    Vt_484598 *vt;
};
typedef struct { u8 pad[0x38]; u16 h38; u8 pad3A[0xF0 - 0x3A]; } E_4848A8;
typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[0x82];
    u16 x8A;
    u8 pad8C[0x64];
} E_4858E8;
typedef struct {
    u8 pad[56];
    u16 unk38;
    u8 pad2[182];
} S_002C5640;
typedef struct {
    u8 pad0[56];
    u16 f56;
    u8 pad58[182];
} Entry_00485FF8;
typedef struct {
    s32 id;
    u8 flag;
    u8 pad[0xAB];
} Ent4876B0;
typedef struct {
    s32 obj;
    u8 pad[81];
    char name[91];
} Slot_00487740;
typedef struct VObj_487AC0 VObj_487AC0;
typedef struct {
    u8 pad[12];
    void (*fn)(VObj_487AC0 *self);
} VTbl_487AC0;
struct VObj_487AC0 {
    s32 pad;
    VTbl_487AC0 *vtbl;
};

/* declared by functions of L01_004838A0.c, which this file was cut from */
extern u8 D_001425C0[];
extern s32 D_L01_001D8560;
extern s32 D_L01_001D855C;

/* localdecomp:start func_L01_00485D00 */
typedef struct {
    u8 x0;
    u8 level;
    u8 pad2[2];
    s32 name_text_id;
    u8 pad8[0x60];
    s32 xp_to_leave;
    u8 pad6C[0x1E];
    u16 max_ammo;
    u8 pad8C[0x64];
} E_00485D00;
typedef struct {
    s32 x0;
    s32 level_text_ids[16];
} T_00485D00;

__asm__(".extern D_L01_001D855C, 4");
__asm__(".extern D_L01_001D8560, 4");
extern E_00485D00 D_L01_002C5600_00485D00[];
extern T_00485D00 D_L01_002EA2D8_00485D00[];
extern s32 D_L01_001D855C;
extern s32 D_L01_001D8560;
extern u8 D_001425C0[];
extern u8 D_00142CA0[];
extern s32 D_00142DE0[];
extern s32 D_001427F0[];
extern char D_L01_00233C58[];
extern char D_L01_00233CD8[];
extern char D_L01_001E07D0[] __attribute__((section(".sdata")));
extern char D_L01_001E07E8[] __attribute__((section(".sdata")));
extern char D_L01_001E07F0[] __attribute__((section(".sdata")));
extern char D_L01_001E0810[] __attribute__((section(".sdata")));
extern char D_L01_001D8648[];
extern char D_L01_001D8650[];
extern char D_L01_001D8660[];
extern char D_L01_001D8668[];
extern char D_L01_001D8670[];
extern char D_L01_001D8680[];
extern char D_L01_001D8688[];
extern char D_L01_001D8698[];
extern char D_L01_001D86A8[];
extern char D_L01_001D86B0[];
extern char D_L01_001D86B8[];

extern int func_L01_00485A38(int, int);
extern s32 func_L01_00485A60(s32, s32);
extern s32 func_L01_00516D60(s32, s32);
extern s32 func_L01_00418DE0(s32, s32);
extern s32 func_L01_00485B68(s32);
extern s32 func_00381FF0(s32);
extern s32 func_0011B2E8(char *, char *, ...);
extern s32 func_L01_00517538(s32, f32, f32);

/* Fills the weapon menu's info panel for the selected cell: name, ammo, level, strength,
   experience towards the next level and the description for that level. An item not owned gets
   placeholder text. */
void func_L01_00485D00(void) {
    s32 item;
    s32 level_xp;
    s32 level;
    s32 xp_into_level;
    E_00485D00 *row;

    level_xp = 0;
    item = func_L01_00485A38(D_L01_001D855C, D_L01_001D8560);
    func_L01_00516D60(0xE0058, 0);
    func_L01_00516D60(0xE0059, 0);
    func_L01_00516D60(0xE005A, 0);
    if (D_00142CA0[item] != 0) {
        if ((&D_L01_002C5600_00485D00[D_001425C0[item]])->xp_to_leave > 0) {
            level = (&D_L01_002C5600_00485D00[D_001425C0[item]])->level;
            if (level > 0) {
                /* Temporarily drops the weapon a level to read the previous level's experience
                   total. */
                func_L01_00418DE0(item, level - 1);
                level_xp = (&D_L01_002C5600_00485D00[D_001425C0[item]])->xp_to_leave;
                func_L01_00418DE0(item, level);
                if (level_xp < 0) {
                    level_xp = 0;
                }
            }
        }
        switch ((&D_L01_002C5600_00485D00[D_001425C0[item]])->level) {
        case 6:
            func_L01_00516D60(0xE0059, 1);
            break;
        case 5:
            func_L01_00516D60(0xE0058, 1);
            break;
        case 7:
            func_L01_00516D60(0xE005A, 1);
            break;
        }
        xp_into_level = (D_00142DE0[item] >> 5) - level_xp;
        level_xp = (&D_L01_002C5600_00485D00[D_001425C0[item]])->xp_to_leave - level_xp;
        func_0011B2E8(D_L01_00233C58, D_L01_001D8648, func_00381FF0((&D_L01_002C5600_00485D00[D_001425C0[item]])->name_text_id));
        func_0011B2E8(D_L01_001E07D0, D_L01_001D8650, func_00381FF0(0x178), D_001427F0[item], (&D_L01_002C5600_00485D00[D_001425C0[item]])->max_ammo);
        func_0011B2E8(D_L01_001E07E8, D_L01_001D8660, func_00381FF0(0xBF5), (&D_L01_002C5600_00485D00[D_001425C0[item]])->level + 1);
        func_0011B2E8(D_L01_001E07F0, D_L01_001D8668, func_00381FF0(0x1604), func_L01_00485B68(item));
        if (level_xp > 0) {
            if (level_xp >= 10000) {
                func_L01_00517538(0xE0007, 0.9f, 1.0f);
            } else {
                func_L01_00517538(0xE0007, 1.0f, 1.0f);
            }
            func_0011B2E8(D_L01_001E0810, D_L01_001D8670, func_00381FF0(0x1605), xp_into_level, level_xp);
        } else {
            func_0011B2E8(D_L01_001E0810, D_L01_001D8680, func_00381FF0(0x1605), func_00381FF0(0x1606));
        }
        row = &D_L01_002C5600_00485D00[D_001425C0[item]];
        func_0011B2E8(D_L01_00233CD8, D_L01_001D8648, func_00381FF0(D_L01_002EA2D8_00485D00[func_L01_00485A60(D_L01_001D855C, D_L01_001D8560)].level_text_ids[row->level]));
    } else {
        func_0011B2E8(D_L01_00233C58, D_L01_001D8688);
        func_0011B2E8(D_L01_001E07D0, D_L01_001D8698, func_00381FF0(0x178));
        func_0011B2E8(D_L01_001E07E8, D_L01_001D86A8, func_00381FF0(0xBF5));
        func_0011B2E8(D_L01_001E07F0, D_L01_001D86B0, func_00381FF0(0x1604));
        func_0011B2E8(D_L01_001E0810, D_L01_001D86B8, func_00381FF0(0x1605));
        D_L01_00233CD8[0] = 0;
    }
}
/* localdecomp:end func_L01_00485D00 */
