#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_004BB4E0 */
#include "vu0.h"
typedef int Q_004BB4E0 __attribute__((mode(TI)));
typedef struct {
    s32 id;
    u8 b4;
    u8 pad5[15];
} Slot_004BB4E0;
typedef struct {
    s32 f0;
    u8 pad4[4];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 pad18[4];
    s32 f1C;
    u8 pad20[8];
    u8 *obj;
    u8 pad2C[0x38 - 0x2C];
    s32 f38;
    u8 pad3C[8];
    s32 f44;
    u8 pad48[4];
    s32 f4C;
    s32 mode;
    u8 pad54[8];
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
    u8 pad6C[0x78 - 0x6C];
    s32 f78;
    s32 f7C;
    s32 cur;
    s32 f84;
    u8 b88;
    u8 b89;
    u8 pad8A[0x9C - 0x8A];
    s32 f9C;
    s32 fA0;
    u8 padA4[0xB0 - 0xA4];
    s32 fB0;
    s32 fB4;
    f32 fB8;
    u8 padBC[0xD0 - 0xBC];
    vu0_v4 pos;
    vu0_v4 rot;
    u8 padF0[0x140 - 0xF0];
    Slot_004BB4E0 slots[76];
    u8 pad730[0x10];
    s32 count;
    s32 f744;
    u8 pad748[0x758 - 0x748];
    u8 b758;
    u8 pad759[7];
    s32 f760;
    s32 f764;
    u8 pad768[0x790 - 0x768];
} T_004BB4E0;
extern T_004BB4E0 D_L01_002446C0_004BB4E0;
extern u32 D_001D54D0;
__asm__(".extern D_001D54D0, 16");
extern void func_L01_004BB330(void);
extern u8 D_00143950[];
extern s16 D_001426A0[];
extern u8 D_001D5470[8];
extern s32 D_001D4BC0[2];
extern s16 D_0016C690[];
extern u8 D_001426E0[];
extern u8 D_00142CA0[];
extern s32 D_001427F0[];
extern u8 D_001425C0[];
extern u8 D_L01_002C5600[][240];
extern f32 D_L01_001E0FD0;
extern s32 D_L01_001E0FE0;
extern s32 D_L01_001E0FE4;
extern s32 D_L01_001E0FE8;
extern s32 D_L01_001E0F84;
extern s32 D_L01_001E0F90;
extern s32 D_L01_001E0F94;
extern s32 D_L01_001E0FD4;
extern s32 D_L01_001E0FD8;
extern s32 D_L01_001E0FDC;
extern s32 D_L01_001DAC50;
extern f32 D_L01_001DAC54;
extern f32 D_L01_001DAC58;
extern s32 D_L01_001DABA4;
extern s32 D_L01_001DABA8;
extern s32 D_L01_001DABD4;
extern s32 D_L01_001DABE0;
extern s32 D_L01_001D7BE0;
extern s32 D_L01_001D673C;
extern s32 D_L01_001D6694;
extern s32 D_L01_001DF950;
extern s32 D_L01_001DF958;
__asm__(".extern D_L01_001E0FDC, 4");
__asm__(".extern D_L01_001DAC50, 4");
__asm__(".extern D_L01_001DAC54, 4");
__asm__(".extern D_L01_001DAC58, 4");
__asm__(".extern D_L01_001DABA4, 4");
__asm__(".extern D_L01_001DABA8, 4");
__asm__(".extern D_L01_001DABD4, 4");
__asm__(".extern D_L01_001DABE0, 4");
__asm__(".extern D_L01_001DF958, 4");
extern u8 D_L01_001DAC00[] __attribute__((section(".sdata")));
extern u8 D_L01_001DAC10[] __attribute__((section(".sdata")));
extern u8 D_L01_001DAC30[] __attribute__((section(".sdata")));
extern u8 D_L01_001DAC40[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAC00, 8");
__asm__(".extern D_L01_001DAC10, 8");
__asm__(".extern D_L01_001DAC30, 8");
__asm__(".extern D_L01_001DAC40, 8");
extern vu0_v4 D_L01_001E29C0;
extern u8 D_L01_001E2A40[];
extern s32 D_L01_001EA940[];
extern u8 D_L01_001F1AC0[0x40];
extern u8 D_001A4BE0[];
extern void func_0038CB78(void *, s32, s32);
extern u8 *func_003C24B0(s32, s32);
extern void func_003C7C38(u8 *);
extern void func_L01_004C2548(void);
extern void func_L01_004C4380(void);
extern void func_L01_004C3910(void);
extern void func_L01_004C4FE8(void);
extern void func_0013C1A0(s32);
extern void func_L01_0045F328(s32);
extern void func_0013B620(void);
extern void func_L01_004BAA20(s32);
extern void func_L01_004BAFB8(void);
extern void func_L01_004BB140(void);
extern void func_L01_0041FE30(void);
extern void func_003E54E0(s32);
extern void func_L01_0047B798(s32, s32);
extern void func_L01_0047B820(s32, s32);
extern void func_L01_0047B9B8(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_0041A6E0(void);
extern void func_L01_005108C0(s32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_003C5180(void *, void *, s32);
extern void func_L01_004515D8(void *, void *, s32);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_003C48A8(void *, void *);
extern void func_L01_003EB438(s32, void *, void *, s32, s32, s32);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_003EB3C0(s32, void *);
extern void func_00384D88(void);

/* Opens the vendor menu. The argument is either a menu kind below 7, for which a temporary
   vendor is spawned, or the vendor moby that was used; sets the screen mode (0 weapons, 2 Ship
   Upgrades, 3 armor, 5 skins), builds that list, restores the selection when reopening, and
   places the hero and scripted camera in front of the vendor. */
void func_L01_004BB4E0(s32 kind_or_moby) {
    vu0_v4 vec;
    vu0_v4 mtx_forward;
    vu0_v4 mtx_side;
    vu0_v4 mtx_up;
    u8 *vendor;
    u8 *weapon_row;
    u8 was_reopen;
    s32 reopen_item;
    s32 sel;
    s32 mode;
    s32 row_count;
    s32 vis;
    T_004BB4E0 *menu;
    s32 buffer_base;
    s32 i;
    s32 id;
    s32 v;
    s32 level_index;
    Q_004BB4E0 q;

    was_reopen = D_L01_002446C0_004BB4E0.b758;
    reopen_item = D_L01_002446C0_004BB4E0.f760;
    func_0038CB78(&D_L01_002446C0_004BB4E0, 0, 0x790);
    if (*(s32 *)D_00143950 != 0) {
        D_L01_001E0FD0 = 1.0769230f;
    } else {
        D_L01_001E0FD0 = 1.0f;
    }
    D_L01_001DABA4 = D_001D5470[7];
    D_L01_001DABD4 = D_001426A0[0];
    D_L01_002446C0_004BB4E0.f60 = 0;
    D_001D5470[7] = 0;
    sel = kind_or_moby;
    if ((u32)kind_or_moby < 7) {
        D_L01_002446C0_004BB4E0.f60 = 1;
        if (kind_or_moby == 4) {
            D_L01_002446C0_004BB4E0.f5C = 1;
            sel = 0;
        }
        kind_or_moby = (s32)func_003C24B0(0xB, 0x80);
        *(s16 *)(((u8 *)kind_or_moby) + 0x32) = 0x40;
        *(u16 *)(((u8 *)kind_or_moby) + 0x34) |= 0x80;
        if (D_00143950[0xAD] != 0) {
            *(Q_004BB4E0 *)&vec = *(Q_004BB4E0 *)D_L01_001DAC10;
        } else {
            *(Q_004BB4E0 *)&vec = *(Q_004BB4E0 *)D_L01_001DAC00;
        }
        vec.z = -vec.z;
        vec_add_ab(((u8 *)kind_or_moby) + 0x10, &D_L01_001E29C0, &vec);
        qzero(((u8 *)kind_or_moby) + 0xF0);
        *(f32 *)(((u8 *)kind_or_moby) + 0xF8) = 3.1415927f;
        func_003C7C38(((u8 *)kind_or_moby));
        D_L01_002446C0_004BB4E0.f60 = 1;
        D_L01_002446C0_004BB4E0.f744 = 0;
        ((u8 *)kind_or_moby)[0x20] = 3;
        switch (sel) {
        case 0:
            D_L01_002446C0_004BB4E0.f744 = 0;
            D_L01_002446C0_004BB4E0.mode = 0;
            func_L01_004C2548();
            break;
        case 2:
            D_L01_002446C0_004BB4E0.mode = 2;
            D_L01_002446C0_004BB4E0.fB8 = -1.5707964f;
            D_L01_002446C0_004BB4E0.fB0 = 0;
            D_L01_002446C0_004BB4E0.fB4 = 0;
            D_L01_002446C0_004BB4E0.fA0 = 0;
            func_L01_004C4380();
            break;
        case 3:
            D_L01_002446C0_004BB4E0.mode = 3;
            func_L01_004C3910();
            break;
        case 5:
            D_L01_002446C0_004BB4E0.mode = 5;
            D_L01_001DABA8 = D_L01_001D7BE0;
            func_L01_004C4FE8();
            break;
        case 6:
            D_L01_002446C0_004BB4E0.f744 = 1;
            D_L01_002446C0_004BB4E0.mode = 0;
            func_L01_004C2548();
            break;
        }
    } else {
        if (*(s16 *)(((u8 *)kind_or_moby) + 0xAA) == 0xB) {
            v = *(s32 *)(*(u8 **)(((u8 *)kind_or_moby) + 0x68) + 0x94);
            if (v == 0) {
                D_L01_002446C0_004BB4E0.mode = 0;
                func_L01_004C2548();
            } else if (v == 4) {
                D_L01_002446C0_004BB4E0.mode = 2;
                func_L01_004C4380();
            } else if (v == 2) {
                D_L01_002446C0_004BB4E0.mode = 3;
                func_L01_004C3910();
            } else if (v == 5) {
                D_L01_002446C0_004BB4E0.mode = 5;
                func_L01_004C4FE8();
            } else if (v == 3) {
                D_L01_002446C0_004BB4E0.mode = 0;
                D_L01_002446C0_004BB4E0.f744 = 1;
                func_L01_004C2548();
            }
        } else if (*(s16 *)(((u8 *)kind_or_moby) + 0xAA) == 0x1D99) {
            D_L01_002446C0_004BB4E0.obj = ((u8 *)kind_or_moby);
            D_L01_002446C0_004BB4E0.mode = 2;
            func_L01_004C4380();
        }
    }
    if (D_L01_001DABE0 != -1) {
        D_L01_002446C0_004BB4E0.mode = D_L01_001DABE0;
    }
    level_index = D_00143950[0xB7] - 1;
    D_L01_002446C0_004BB4E0.b88 = 0;
    D_L01_002446C0_004BB4E0.b89 = 0;
    D_L01_002446C0_004BB4E0.f38 = (D_L01_002446C0_004BB4E0.mode == 0) ? 2 : 6;
    D_L01_002446C0_004BB4E0.f44 = level_index;
    if (level_index < 0) {
        D_L01_002446C0_004BB4E0.f44 = 0;
    }
    D_L01_002446C0_004BB4E0.f78 = -1;
    D_L01_002446C0_004BB4E0.f7C = -1;
    D_L01_002446C0_004BB4E0.f68 = -1;
    D_L01_001DAC54 = 0.8f;
    D_L01_001DAC58 = 1.0f;
    D_L01_001E0FE0 = 0x41;
    D_L01_001E0FE4 = 0x60;
    D_L01_001E0FE8 = 0x46;
    D_L01_002446C0_004BB4E0.f64 = 0;
    D_L01_002446C0_004BB4E0.cur = 0;
    D_L01_001E0F90 = 0;
    D_L01_002446C0_004BB4E0.f84 = 0;
    D_L01_001E0F94 = 0;
    D_L01_001E0F84 = 0;
    D_L01_001DAC50 = 0;
    D_L01_001E0FD4 = 0;
    D_L01_001E0FD8 = 0;
    D_L01_001E0FDC = 0;
    func_0013C1A0(0x4D);
    func_L01_0045F328(0);
    func_0013B620();
    mode = D_L01_002446C0_004BB4E0.mode;
    if (mode == 0) {
        func_L01_004BAA20(0);
    } else if (mode == 3) {
        func_L01_004BAFB8();
        D_001426E0[0x75] |= D_001426E0[0x3E];
    } else if (mode == 2) {
        func_L01_004BB330();
    } else if (mode == 5) {
        func_L01_004BB140();
    }
    row_count = D_L01_002446C0_004BB4E0.count;
    /* RAC2 OpenVendorMenu computes this visible-row limit before selecting the cursor
       and uses it for scrolling (src/game/002F5220-open-g8.c). RAC3 retains the calculation. */
    vis = row_count / 2;
    if (row_count < 3) vis = 1;
    if (was_reopen != 0) {
        D_L01_002446C0_004BB4E0.cur = 0;
        for (i = 0; i < D_L01_002446C0_004BB4E0.count; i++) {
            if (D_L01_002446C0_004BB4E0.slots[i].id == reopen_item) {
                D_L01_002446C0_004BB4E0.cur = i;
                break;
            }
        }
    } else {
        mode = D_L01_002446C0_004BB4E0.mode;
        if (mode == 3 || mode == 5) {
            D_L01_002446C0_004BB4E0.cur = 0;
        } else if (D_L01_002446C0_004BB4E0.f744 == 0) {
            s32 k = 0;
            while (k < row_count && D_L01_002446C0_004BB4E0.slots[k].b4 == 0) {
                D_L01_002446C0_004BB4E0.cur = k;
                k++;
            }
        } else {
            D_L01_002446C0_004BB4E0.cur = row_count / 2;
        }
    }
    menu = &D_L01_002446C0_004BB4E0;
    func_L01_0041FE30();
    func_003E54E0(0);
    if (menu->mode == 0) {
        if (menu->slots[menu->cur].b4 == 1) {
            id = menu->slots[menu->cur].id;
            weapon_row = D_L01_002C5600[D_001425C0[id]];
            if (weapon_row[0] != 0 && D_00142CA0[id] != 0) {
                func_L01_0047B798(*(u16 *)(weapon_row + 0x38), 0);
                func_L01_0047B820(D_001427F0[id], *(u16 *)(D_L01_002C5600[D_001425C0[id]] + 0x8A));
                func_L01_0047B9B8(id);
            }
        }
    }
    buffer_base = D_L01_001EA940[4] + 0x60000;
    D_L01_002446C0_004BB4E0.f764 = D_L01_001E2A40[0x27D];
    D_L01_002446C0_004BB4E0.f0 = 0;
    D_L01_002446C0_004BB4E0.f8 = 0;
    D_L01_002446C0_004BB4E0.fC = 1;
    D_L01_002446C0_004BB4E0.f10 = buffer_base;
    D_L01_002446C0_004BB4E0.obj = ((u8 *)kind_or_moby);
    D_L01_002446C0_004BB4E0.f14 = D_L01_001EA940[3] + 0x60000;
    D_L01_002446C0_004BB4E0.f1C = buffer_base + D_001D4BC0[0] * D_001D4BC0[1] * 4;
    func_003A52A0(3, 0x11, ((u8 *)kind_or_moby));
    D_L01_002446C0_004BB4E0.f4C = D_001D54D0;
    D_L01_002446C0_004BB4E0.f9C = D_0016C690[10];
    func_L01_0041A6E0();
    D_L01_001D6694 = 5;
    D_L01_001DF950 = 0;
    D_L01_001DF958 = 0;
    if (D_L01_002446C0_004BB4E0.f5C == 0) {
        if (D_L01_002446C0_004BB4E0.f60 == 0) {
            D_001A4BE0[0x25ED] = 1;
            D_001A4BE0[0x25E5] = 1;
            func_L01_005108C0(0);
        }
    }
    if (D_L01_002446C0_004BB4E0.f60 == 0) {
        if (D_00143950[0xAD] != 0) {
            func_0038D000(&D_L01_002446C0_004BB4E0.pos, D_L01_001DAC10, D_L01_002446C0_004BB4E0.obj + 0xC0);
        } else {
            func_0038D000(&D_L01_002446C0_004BB4E0.pos, D_L01_001DAC00, D_L01_002446C0_004BB4E0.obj + 0xC0);
        }
        vec_add_ab(&D_L01_002446C0_004BB4E0.pos, &D_L01_002446C0_004BB4E0.pos, D_L01_002446C0_004BB4E0.obj + 0x10);
        D_L01_002446C0_004BB4E0.rot.z = func_0038DAB8(*(f32 *)(D_L01_002446C0_004BB4E0.obj + 0xF8), 3.1415927f);
        if (D_L01_001D673C != 0) {
            vendor = D_L01_002446C0_004BB4E0.obj;
            *(Q_004BB4E0 *)&mtx_forward = *(Q_004BB4E0 *)(vendor + 0xC0);
            *(Q_004BB4E0 *)&mtx_side = *(Q_004BB4E0 *)(vendor + 0xD0);
            *(Q_004BB4E0 *)&mtx_up = *(Q_004BB4E0 *)(vendor + 0xE0);
            func_003C5180(&D_L01_002446C0_004BB4E0.pos, &vec, 1);
            func_L01_004515D8(&mtx_forward, &vec, 0);
            func_0038D890(&mtx_forward, &mtx_forward, &mtx_up, 3.1415927f);
            func_0038D890(&mtx_side, &mtx_side, &mtx_up, 3.1415927f);
            func_003C48A8(&mtx_forward, &D_L01_002446C0_004BB4E0.rot);
        }
        func_L01_003EB438(0, &D_L01_002446C0_004BB4E0.pos, &D_L01_002446C0_004BB4E0.rot, 1, 0, 0);
        vec = D_L01_002446C0_004BB4E0.pos;
        if (D_L01_002446C0_004BB4E0.mode == 2) {
            vec.y += 5.0f;
        }
        func_L01_003EB350(0, &vec);
        func_L01_003EB3C0(0, &D_L01_002446C0_004BB4E0.rot);
        D_L01_001E2A40[0x27D] = 0;
        func_00384D88();
    }
    func_0038D000((D_L01_001F1AC0 + 0x10), D_L01_001DAC30, D_L01_002446C0_004BB4E0.obj + 0xC0);
    q = *(Q_004BB4E0 *)D_L01_001DAC40;
    qzero((D_L01_001F1AC0 + 0x10) + 0x10);
    qzero((D_L01_001F1AC0 + 0x10) + 0x20);
    *(Q_004BB4E0 *)(D_L01_001F1AC0) = q;
}
/* localdecomp:end func_L01_004BB4E0 */
