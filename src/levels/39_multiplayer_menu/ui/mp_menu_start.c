#include "common.h"

typedef struct { int a, b, c; } T;

/* localdecomp:start func_L39_0067C408 */
/*
 * mp_menu_start: Starts the multiplayer menu program after it is loaded. D_L39_00241440 holds
 * the entry mode (it is reset to -1 here); the function frees the loading arena
 * (func_L39_006D78B8 with 0xC8000 bytes), starts the scene and the screen manager's memory
 * (func_L39_00685E30) and then picks the first screen by writing its id to the screen manager's
 * +0x284 (D_L39_00247914): mode 0 is a fresh start (screen 0x18, the ONLINE PLAY / LOCAL PLAY
 * menu), mode 1 a return with the profile already chosen (screen 0, the profiles), mode 2 a
 * plain return, modes 3 to 6 and 9 come back from a match (screen 0x12, the game over screen,
 * or 0x19 online play, or 0x15 the local game setup, according to the mode and the player
 * count), modes 7 and 8 return to the profiles (0x1D). It also copies the chosen profile's name
 * and flags (D_001A5CD0) into the player record and sets the frame function (func_L39_0067CA48,
 * func_L39_0067CAC0 or func_L39_0067CCB0) with func_001953B8 and func_001953D0. For modes 4 to
 * 9 it first runs the per-player GUI setup (func_L39_005DA820, func_L39_005E0450,
 * func_L39_005D7360, func_L39_006774C8, func_L39_005D8DB8) unless D_L39_002412DC is 0x27.
 */
typedef struct G_0067C408 {
    u8 _p0[0x11];
    u8 name[0x83];
    s32 f94;
    u8 b98;
    u8 _p1[4];
    u8 b9D;
} G_0067C408;
typedef struct P_0067C408 {
    u8 _p0[0x70];
    s32 w70;
    u8 _p1[4];
    s32 w78;
    u8 _p2[0xF4];
    s32 w170;
    s32 w174;
    u8 _p3[8];
    u8 b180;
    u8 _p4;
    u8 name[0x142];
    s32 w2C4;
    u8 _p5[0x1C];
    u8 b2E4;
    u8 b2E5;
} P_0067C408;
typedef struct R_0067C408 {
    u8 _p0[0x30];
    u8 *f30;
    u8 _p1[8];
    s32 f3C;
    u8 _p2[0xC];
    s32 *f4C;
    G_0067C408 *f50;
} R_0067C408;
typedef struct Q_0067C408 {
    u8 _p0[0x284];
    s32 f284;
} Q_0067C408;

extern s32 D_L39_0024027C;
__asm__(".extern D_L39_0024027C, 16");
extern s32 D_L39_00240280;
__asm__(".extern D_L39_00240280, 16");
extern s32 D_L39_00241440;
__asm__(".extern D_L39_00241440, 16");
extern s32 D_L39_002412DC;
__asm__(".extern D_L39_002412DC, 16");
extern s32 *D_L39_00241120;
__asm__(".extern D_L39_00241120, 16");
extern void *D_L39_00241640;
__asm__(".extern D_L39_00241640, 16");
extern u8 D_L39_002359E0[];
extern Q_0067C408 *D_L39_00247914;
extern R_0067C408 *D_L39_0024D760;
__asm__(".extern D_L39_0024D760, 16");
extern P_0067C408 D_001A5CD0;
extern R_0067C408 *D_001E2050_sda;
void func_L39_0067EC00(void);
void func_00392260(s32, s32, s32);
void func_L39_006D78B8(s32, s32);
void func_L39_006813F8(void);
void func_L39_00685E30(s32, s32);
void func_L01_00480B10(s32);
void func_L39_0067CCB0(void);
void func_L39_0067CA48(void);
void func_L39_0067CAC0(void);
void func_001953B8(void *);
s32 func_001953D0(void *);
void func_L39_006D8D80(R_0067C408 *);
s32 func_L39_0067CE40(G_0067C408 *);
void func_L39_006DCC80(G_0067C408 *);
void func_L39_005DA820(s32);
void func_L39_005E0450(s32);
void func_L39_005D7360(s32);
void func_L39_006774C8(void);
void func_L39_005D8DB8(void);
void func_L39_00686048(void);
void func_L39_006A7928(void);
void func_00199050(void);
void func_L39_006D40B0(s32);
void *func_001206F4(void *, void *);

void func_L39_0067C408(void) {
    s32 entry_mode;
    s32 rest_size;
    s32 flags_1;
    s32 flags_7;
    s32 flags_8;
    s32 word_78;
    s32 word_70;
    s32 arena_size;
    s32 arena_base;
    s32 player;
    P_0067C408 *profile;
    P_0067C408 *profile_1;
    P_0067C408 *profile_7;
    P_0067C408 *profile_8;
    G_0067C408 *slot;
    R_0067C408 *menu_obj;
    u8 byte_180;
    u8 byte_180_1;

    arena_size = 0xC8000;
    func_L39_0067EC00();
    func_00392260(0, 0, 0);
    arena_base = D_L39_0024027C;
    rest_size = D_L39_00240280 - arena_base;
    rest_size -= arena_size;
    entry_mode = D_L39_00241440;
    D_L39_00241440 = -1;
    func_L39_006D78B8(arena_base, 0xC8000);
    func_L39_006813F8();
    func_L39_00685E30(D_L39_0024027C + arena_size, rest_size);
    func_L01_00480B10(10);
    switch (entry_mode) {
    case 0:
        D_L39_00247914->f284 = 0x18;
        func_001953B8(func_L39_0067CCB0);
        func_001953D0(func_L39_0067CCB0);
        break;
    case 1:
        D_L39_00247914->f284 = 0;
        func_001953B8(func_L39_0067CA48);
        func_001953D0(func_L39_0067CA48);
        profile_1 = &D_001A5CD0;
        if (profile_1->w174 == 0) {
            if (profile_1->b2E4 == 0) {
                func_L39_006D8D80(D_001E2050_sda);
            }
            if (profile_1->b2E5 != 0) {
                slot = D_001E2050_sda->f50;
                byte_180_1 = profile_1->b180;
                flags_1 = profile_1->w2C4;
                slot->b9D = profile_1->b2E5;
                slot->b98 = byte_180_1;
                func_001206F4(slot->name, (char *)profile_1->name);
                slot->f94 = flags_1;
                if (func_L39_0067CE40(slot)) {
                    func_L39_006DCC80(slot);
                }
            }
            func_001953B8(func_L39_0067CAC0);
            func_001953D0(func_L39_0067CAC0);
        } else {
            func_001953B8(func_L39_0067CCB0);
            func_001953D0(func_L39_0067CCB0);
        }
        break;
    case 2:
        D_L39_00247914->f284 = 0;
        func_001953B8(func_L39_0067CAC0);
        func_001953D0(func_L39_0067CAC0);
        break;
    case 4:
    case 6:
    case 9:
        if (D_L39_002412DC != 0x27) {
            for (player = 0; player < *D_L39_00241120; player++) {
                func_L39_005DA820(player);
                func_L39_005E0450(player);
                func_L39_005D7360(player);
            }
            func_L39_006774C8();
            func_L39_005D8DB8();
        }
        if (entry_mode == 4) {
            D_L39_00247914->f284 = 0x12;
        }
        if (entry_mode == 9) {
            D_L39_00247914->f284 = 0x19;
        }
        profile = &D_001A5CD0;
        func_001953B8(func_L39_0067CA48);
        func_001953D0(func_L39_0067CA48);
        func_L39_00686048();
        profile->w170 = 0;
        if (D_L39_00241640 == D_L39_002359E0) {
            D_L39_00241640 = 0;
        }
        func_001953B8(func_L39_0067CAC0);
        func_001953D0(func_L39_0067CAC0);
        if (entry_mode == 6) {
            menu_obj = D_001E2050_sda;
            word_78 = profile->w78;
            *menu_obj->f4C = word_78;
            profile->w78 = word_78;
            word_70 = profile->w70;
            *(s32 *)(menu_obj->f30 + 0x28) = word_70;
            profile->w70 = word_70;
            func_L39_006A7928();
            return;
        }
        if (entry_mode == 4) {
            return;
        }
        func_00199050();
        if (profile->w174 != 0) {
            D_L39_00247914->f284 = 0x15;
        } else {
            func_L39_006D40B0(D_L39_0024D760->f3C);
        }
        return;
    case 3:
    case 5:
        if (D_L39_002412DC != 0x27) {
            for (player = 0; player < *D_L39_00241120; player++) {
                func_L39_005DA820(player);
                func_L39_005E0450(player);
                func_L39_005D7360(player);
            }
            func_L39_006774C8();
            func_L39_005D8DB8();
        }
        if (entry_mode == 5) {
            func_L39_006A7928();
        } else {
            D_L39_00247914->f284 = 0x12;
        }
        func_001953B8(func_L39_0067CCB0);
        func_001953D0(func_L39_0067CCB0);
        break;
    case 8:
        profile_8 = &D_001A5CD0;
        slot = D_L39_0024D760->f50;
        byte_180 = profile_8->b180;
        flags_8 = profile_8->w2C4;
        slot->b9D = profile_8->b2E5;
        slot->b98 = byte_180;
        func_001206F4(slot->name, (char *)profile_8->name);
        slot->f94 = flags_8;
        if (func_L39_0067CE40(slot)) {
            func_L39_006DCC80(slot);
        }
        D_L39_00247914->f284 = 0x1D;
        func_001953B8(func_L39_0067CAC0);
        func_001953D0(func_L39_0067CAC0);
        break;
    case 7:
        profile_7 = &D_001A5CD0;
        slot = D_L39_0024D760->f50;
        byte_180 = profile_7->b180;
        flags_7 = profile_7->w2C4;
        slot->b9D = profile_7->b2E5;
        slot->b98 = byte_180;
        func_001206F4(slot->name, (char *)profile_7->name);
        slot->f94 = flags_7;
        if (func_L39_0067CE40(slot)) {
            func_L39_006DCC80(slot);
        }
        D_L39_00247914->f284 = 0x1D;
        func_001953B8(func_L39_0067CCB0);
        func_001953D0(func_L39_0067CCB0);
        return;
    default:
        return;
    }
}
/* localdecomp:end func_L39_0067C408 */
