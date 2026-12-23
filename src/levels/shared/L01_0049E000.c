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

/* localdecomp:start func_L01_0049E000 */
extern s32 D_L01_001D94C8;
extern E_49E5B8 D_L01_002EC758_0049E000[];
extern u8 D_L01_001EA7C0[];
extern s32 func_00392B20(void *, s32);
extern void func_00392C78(void *);
extern s32 func_L01_0049C630(void);
extern void func_L01_00517748(s32);
extern void func_L01_00516090_0049E000(void *);

/* Activates the selected row of the menu titled with text 0x1C4, if it is unlocked: queues and
   starts its one entry (type 0) or list of entries (type 1); the row with label 0x1C2 opens the
   menu titled with text 0x1C3 instead. */
void func_L01_0049E000(void *screen) {
    s32 i;

    if (!D_L01_002EC758_0049E000[D_L01_001D94C8].x14) {
        return;
    }
    switch (D_L01_002EC758_0049E000[D_L01_001D94C8].x10) {
    case 0:
        func_00392B20(D_L01_001EA7C0, D_L01_002EC758_0049E000[D_L01_001D94C8].xC);
        func_00392C78(D_L01_001EA7C0);
        return;
    case 1:
        for (i = 0; ((s32 *)D_L01_002EC758_0049E000[D_L01_001D94C8].xC)[i] != 0; i++) {
            func_00392B20(D_L01_001EA7C0, ((s32 *)D_L01_002EC758_0049E000[D_L01_001D94C8].xC)[i]);
        }
        func_00392C78(D_L01_001EA7C0);
        return;
    case 2:
    case 3:
        return;
    case 4:
    default:
        if (!D_L01_002EC758_0049E000[D_L01_001D94C8].x14) {
            return;
        }
        if (D_L01_002EC758_0049E000[D_L01_001D94C8].x0 == 0x1C2) {
            func_L01_00517748(func_L01_0049C630());
            func_L01_00516090_0049E000(screen);
        }
        return;
    }
}
/* localdecomp:end func_L01_0049E000 */

/* localdecomp:start func_L01_0049E190 */
extern S_func_0049A930 D_00160C40[];
extern void *D_L01_001D94DC;
extern void *D_L01_001D94E0;
extern void *func_003BB3A8(s32);
extern void *func_003B42F8(s32);
extern s32 func_003B4528(void *, s32, s32, s32, s32);
/* Takes two pooled buffers and gives them, with the level's disc table, to image loader 0. */
void func_L01_0049E190(void) {
    D_L01_001D94DC = func_003BB3A8(1);
    D_L01_001D94E0 = func_003BB3A8(1);
    func_003B4528(func_003B42F8(0), (s32)D_L01_001D94DC, (s32)D_L01_001D94E0, D_00160C40->f4954, (s32)D_00160C40->fX);
}
/* localdecomp:end func_L01_0049E190 */

/* localdecomp:start func_L01_0049E1E8 */
extern void *func_003B42F8(s32);
extern void *D_L01_001D94DC;
extern void *D_L01_001D94E0;
extern void func_003BB468(s32);
/* Shuts down image loader 0 and returns its two buffers to the pool. */
void func_L01_0049E1E8(void) {
    O_49A988 *loader = ((O_49A988 * (*)(s32))func_003B42F8)(0);
    loader->vt->fn(loader);
    func_003BB468((*(s32 *)&D_L01_001D94DC));
    func_003BB468((*(s32 *)&D_L01_001D94E0));
}
/* localdecomp:end func_L01_0049E1E8 */
