#include "common.h"

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0xB2 - 0x36];
    s16 fB2;
    u8 padB4[0x100 - 0xB4];
} Type_004A3A90;

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x4B90 - 0x4958];
    u8 f4B90[1];
    u8 pad2[0x6D28 - 0x4B91];
    u8 fX[1];
} S_func_0049A930;
typedef struct O_49A988 O_49A988;
typedef struct { u8 p0[0xC]; void (*fn)(O_49A988 *); } VT_49A988;
struct O_49A988 { s32 w0; VT_49A988 *vt; };
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 pad[3];
} Ent_0049AB20;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad[3];
} S_2EC7A8;
typedef struct { u8 b[16]; } V16_48DCD8;
typedef struct {
    s32 v[12][3];
} S_236B80;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 x14;
    u8 pad[3];
} E_49E5B8;
typedef struct {
    s32 offset;
    s32 data;
    u16 size;
    s16 kind;
    s16 arg1;
    s16 arg0;
} Entry_4A0270;
typedef struct {
    s32 count;
    Entry_4A0270 entries[1];
} Table_4A0270;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 fC;
    u8 pad[11];
} S_2EC760_0049E648;

/* localdecomp:start func_L01_004A1910 */
extern E_49E5B8 D_L01_002ED850[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];

/* Recomputes which rows of the menu titled with text 0x106 are unlocked: by one flag bit (types
   0 and 2), by all the bits in a list (type 1) or by a byte flag (type 3); other rows are always
   unlocked. */
void func_L01_004A1910(void) {
    s32 i = 0;
    s32 next_row;
    while (D_L01_002ED850[i].x0 != 0) {
        switch (D_L01_002ED850[i].x10) {
        case 1: {
            s32 k;
            D_L01_002ED850[i].x14 = 1;
            next_row = i + 1;
            for (k = 0; ((u32 *)D_L01_002ED850[i].xC)[k] != 0; k++) {
                D_L01_002ED850[i].x14 = D_L01_002ED850[i].x14 && (D_00142BA0[((u32 *)D_L01_002ED850[i].xC)[k] >> 2] & (1 << (((u32 *)D_L01_002ED850[i].xC)[k] & 31))) != 0;
            }
            break;
        }
        case 0:
        case 2: {
            E_49E5B8 *row = &D_L01_002ED850[i];
            next_row = i + 1;
            row->x14 = (D_00142BA0[(u32)D_L01_002ED850[i].xC >> 2] & (1 << ((u32)D_L01_002ED850[i].xC & 31))) != 0;
            break;
        }
        case 3: {
            E_49E5B8 *row = &D_L01_002ED850[i];
            next_row = i + 1;
            row->x14 = D_00142693[0] != 0;
            break;
        }
        case 4:
        default: {
            E_49E5B8 *row = &D_L01_002ED850[i];
            next_row = i + 1;
            row->x14 = 1;
            break;
        }
        }
        i = next_row;
    }
}
/* localdecomp:end func_L01_004A1910 */

/* localdecomp:start func_L01_004A1AC8 */
extern s32 func_L01_0049F168(s32);
extern s32 D_L01_001D9660;
extern E_49E5B8 D_L01_002ED850[];
extern u8 D_L01_001EA7C0[];
extern s32 func_00392B20(void *, s32);
extern s32 func_L01_004A2240(void);
extern void func_L01_004A0A78_004A1AC8(s32);
extern s32 func_L01_00517748(s32);
extern void func_L01_00516090_004A1AC8(s32);
extern s32 func_L01_00499C80(void);

/* Activates the selected row of the menu titled with text 0x106, if it is unlocked: types 0 and
   1 queue one entry or a list of entries; type 4 rows open the help log (label 0x1CF), the
   options menu (0x112) or the screen from func_L01_00499C80 (0x113). */
void func_L01_004A1AC8(s32 screen) {
    s32 k;
    if (!D_L01_002ED850[D_L01_001D9660].x14) return;
    switch (D_L01_002ED850[D_L01_001D9660].x10) {
    case 0:
        func_00392B20(D_L01_001EA7C0, D_L01_002ED850[D_L01_001D9660].xC);
        break;
    case 1:
        k = 0;
        if (((s32 *)D_L01_002ED850[D_L01_001D9660].xC)[0] != 0) {
            do {
                func_00392B20(D_L01_001EA7C0, ((s32 *)D_L01_002ED850[D_L01_001D9660].xC)[k]);
                k++;
            } while (((s32 *)D_L01_002ED850[D_L01_001D9660].xC)[k] != 0);
        }
        break;
    case 2:
    case 3:
        break;
    case 4:
    default:
        if (D_L01_002ED850[D_L01_001D9660].x14) {
            switch (D_L01_002ED850[D_L01_001D9660].x0) {
            case 0x1CF:
                func_L01_00517748(func_L01_004A2240());
                func_L01_00516090_004A1AC8(screen);
                break;
            case 0x112:
                func_L01_004A0A78_004A1AC8(1);
                func_L01_00517748(func_L01_0049F168(0));
                func_L01_00516090_004A1AC8(screen);
                break;
            case 0x113:
                func_L01_00517748(func_L01_00499C80());
                func_L01_00516090_004A1AC8(screen);
                break;
            }
        }
        break;
    }
}
/* localdecomp:end func_L01_004A1AC8 */

/* localdecomp:start func_L01_004A1CA8 */
extern s32 func_L01_0047EF58(s32);
extern s32 func_L01_00494160(s32);
extern void func_L01_00494390(s32, s32, s32, s32, void *);
extern s32 D_L01_001D9664;
extern s32 D_L01_001D9668;
extern u8 D_L01_00160C40[];

/* Takes two pooled buffers and gives them, with the level's disc table, to the image loader of
   this menu. */
void func_L01_004A1CA8(void) {
    u8 *disc_table;
    s32 loader;

    D_L01_001D9664 = func_L01_0047EF58(0);
    D_L01_001D9668 = func_L01_0047EF58(0);
    loader = func_L01_00494160(0);
    disc_table = D_L01_00160C40;
    func_L01_00494390(loader, D_L01_001D9664, D_L01_001D9668, *(s32 *)(disc_table + 0x4954), disc_table + 0x7070);
}
/* localdecomp:end func_L01_004A1CA8 */

/* localdecomp:start func_L01_004A1D00 */
extern void *D_L01_001D9664_004A1D00;
extern void *D_L01_001D9668_004A1D00;
extern void *func_L01_00494160_004A1D00(s32);
extern void func_L01_0047F018(s32);
/* Shuts down this menu's image loader and returns its two buffers to the pool. */
void func_L01_004A1D00(void) {
    O_49A988 *loader = ((O_49A988 * (*)(s32))func_L01_00494160_004A1D00)(0);
    loader->vt->fn(loader);
    func_L01_0047F018((*(s32 *)&D_L01_001D9664_004A1D00));
    func_L01_0047F018((*(s32 *)&D_L01_001D9668_004A1D00));
}
/* localdecomp:end func_L01_004A1D00 */
