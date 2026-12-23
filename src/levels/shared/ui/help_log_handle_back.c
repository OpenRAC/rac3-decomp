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

/* localdecomp:start func_L01_004A2840 */
/* Does nothing. */
void func_L01_004A2840(void) {

}
/* localdecomp:end func_L01_004A2840 */

/* localdecomp:start func_L01_004A2848 */
extern void *func_003B42F8(s32);
/* Shuts down image loader 1. */
void func_L01_004A2848(void) {
    void *loader = func_003B42F8(1);
    ((void (*)(void *))(*(void ***)((u8 *)loader + 0x4))[3])(loader);
}
/* localdecomp:end func_L01_004A2848 */

/* localdecomp:start func_L01_004A2878 */
extern char *D_001D52FC;
__asm__(".extern D_001D52FC, 16");
extern s32 func_L01_004A1128(void);
extern s32 func_L01_00517748(s32);
extern void func_L01_00516090_004A2878(s32);

/* On triangle, select or start, leaves the help log for the menu titled with text 0x106. */
void func_L01_004A2878(s32 screen) {
    if (*(s32 *)(D_001D52FC + 0x1C4) & 0x910) {
        func_L01_00517748(func_L01_004A1128());
        func_L01_00516090_004A2878(screen);
    }
}
/* localdecomp:end func_L01_004A2878 */
