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

/* localdecomp:start func_L01_004A32E0 */
extern s32 func_00381FF0(s32);
extern f32 D_L01_001DC0E8_004A32E0;
__asm__(".extern D_L01_001DC0E8_004A32E0, 16");
extern void *func_0011A264(void *, s32, s32);
extern s32 func_0011B868(u8 *);
extern s32 func_0038E548(u8 *, s32, f32);

/* Copies the localized string `text_id` into `buf` (at most 63 characters plus the terminator).
   While it draws wider than `max_width` at `scale`, it is cut after an earlier space and ended
   with "...". */
void func_L01_004A32E0(s32 text_id, u8 *buf, f32 scale, f32 max_width) {
    u8 spaces[0x40];
    u8 *text;
    s32 space_count;
    s32 len;
    s32 i;
    s32 cut;
    f32 width;

    func_0011A264(spaces, 0, 0x40);
    space_count = 0;
    text = (u8 *)func_00381FF0(text_id);
    len = func_0011B868(text);
    if (len > 0x3F) len = 0x3F;
    for (i = 0; i <= len; i++) {
        buf[i] = text[i];
        if (i > 0 && buf[i] == 0x20 && (buf[i - 1] & 0x80) == 0) {
            spaces[space_count++] = i;
        }
    }
    cut = space_count - 1;
    if (cut < 0) cut = 0;
    while (cut > 0 && spaces[cut] >= 0x3C) cut--;
    width = (f32)func_0038E548(buf, -1, scale) / D_L01_001DC0E8_004A32E0;
    while (cut >= 0 && max_width < width) {
        buf[spaces[cut] + 1] = 0x2E;
        buf[spaces[cut] + 2] = 0x2E;
        buf[spaces[cut] + 3] = 0x2E;
        buf[spaces[cut] + 4] = 0;
        cut--;
        width = (f32)func_0038E548(buf, -1, scale) / D_L01_001DC0E8_004A32E0;
    }
}
/* localdecomp:end func_L01_004A32E0 */

/* localdecomp:start func_L01_004A34A8 */
typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0x100 - 0x36];
} Ent_004A34A8;
extern s32 D_L01_001D9730_004A34A8;
extern s32 D_L01_001D9734_004A34A8;
extern s32 D_L01_001DF988_004A34A8;
__asm__(".extern D_L01_001DF988_004A34A8, 16");
extern Ent_004A34A8 *D_L01_001E001C_004A34A8;
__asm__(".extern D_L01_001E001C_004A34A8, 16");
extern Ent_004A34A8 *D_L01_001E0024_004A34A8;
__asm__(".extern D_L01_001E0024_004A34A8, 16");
extern void func_003A0EC0(s32, s32, s32, s32, s32);
extern s32 func_00392260(s32, s32, s32);

/* Enters game mode 7: stores the two arguments (the first is the object whose callback
   func_L01_004B96E8 runs each frame), sets the background to black and sets flag 0x80 (probably
   hidden) on every moby. */
void func_L01_004A34A8(s32 handler, s32 handler_arg) {
    Ent_004A34A8 *moby;
    func_003A0EC0(7, 1, 0, 0, 0);
    D_L01_001D9734_004A34A8 = handler_arg;
    D_L01_001D9730_004A34A8 = handler;
    D_L01_001DF988_004A34A8 = 0;
    func_00392260(0, 0, 0);
    for (moby = D_L01_001E001C_004A34A8; moby < D_L01_001E0024_004A34A8; moby++) {
        moby->f34 |= 0x80;
    }
}
/* localdecomp:end func_L01_004A34A8 */

/* localdecomp:start func_L01_004A3548 */
typedef struct {
    u8 pad0[0x25C];
    s32 w25C;
    s32 w260;
    s32 w264;
} S_4A3548;
extern S_4A3548 D_L01_001E7580;
extern Type_004A3A90 *D_L01_001E001C;
extern Type_004A3A90 *D_L01_001E0024;
__asm__(".extern D_L01_001E001C, 16");
__asm__(".extern D_L01_001E0024, 16");
extern s32 func_003A0F98(s32, s32);
extern s32 func_00392260(s32, s32, s32);

/* Leaves the mode entered by func_L01_004A34A8: pops the game mode, restores the background
   color and clears flag 0x80 on every moby. */
void func_L01_004A3548(void) {
    Type_004A3A90 *moby;

    func_003A0F98(0, 0);
    func_00392260(D_L01_001E7580.w25C, D_L01_001E7580.w260, D_L01_001E7580.w264);
    for (moby = D_L01_001E001C; moby < D_L01_001E0024; moby++) {
        moby->f34 &= 0xFF7F;
    }
}
/* localdecomp:end func_L01_004A3548 */

/* localdecomp:start func_L01_004A35C0 */
extern void func_0038CB78(unsigned int *dst, unsigned int val, int size);
extern char D_L01_00236B90[];
extern char D_L01_00237800[];
extern char D_L01_001E0D30[] __attribute__((section(".sdata")));

/* from rac2-decomp's func_L00_003588A8, renamed */
void func_L01_004A35C0(void)
{
    func_0038CB78((unsigned int *)D_L01_00236B90, 0, 0xC70);
    func_0038CB78((unsigned int *)D_L01_00237800, 0, 0xC70);
    func_0038CB78((unsigned int *)D_L01_001E0D30, 0, 0x40);
}
/* localdecomp:end func_L01_004A35C0 */

/* localdecomp:start func_L01_004A3610 */
typedef int u128_3610 __attribute__((mode(TI)));
typedef struct {
    s32 valid;
    u8 pad04[0xC];
    u128_3610 q10;
    u128_3610 q20;
    s32 w30;
    s32 w34;
    s32 w38;
    u8 b3C, b3D, b3E, b3F, b40, b41;
    u8 pad42[2];
    f32 f44, f48, f4C, f50;
    s32 w54;
    s32 w58;
    s32 w5C;
    u8 data60[0x404];
    u8 vis[0x800];
    s32 wC64;
    s32 wC68;
    u8 padC6C[4];
} Ckpt_3610;
typedef struct {
    u8 pad0[0x25C0];
    u8 *p25C0;
    u8 pad25C4[0x25E4 - 0x25C4];
    u8 b25E4;
    u8 pad25E5[0x287A - 0x25E5];
    s16 h287A;
} Hero_3610;
typedef struct {
    u8 pad0[0x40];
    u8 b40, b41, b42, b43;
    u8 pad44[0xB4 - 0x44];
    s32 wB4;
} Tab_3610;
typedef struct {
    u8 pad0[0x48];
    s16 h48;
} Flg_3610;

extern Hero_3610 D_001A4BE0;
extern char D_L01_00236B90[];
extern char D_L01_00237800[];
extern Tab_3610 D_001A30B0;
extern Flg_3610 D_001CCFD0;
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern u8 D_001BBC40[][16];
extern u8 D_001BBE90[][0x400];
extern s32 D_L01_001F3F40[];
extern u8 D_L01_001DF9E4;
__asm__(".extern D_L01_001DF9E4, 16");
extern u8 D_L01_001DF9E5;
__asm__(".extern D_L01_001DF9E5, 16");
extern u8 D_L01_001DF9E6;
__asm__(".extern D_L01_001DF9E6, 16");
extern f32 D_L01_001DF9E8;
__asm__(".extern D_L01_001DF9E8, 16");
extern f32 D_L01_001DF9EC;
__asm__(".extern D_L01_001DF9EC, 16");
extern f32 D_L01_001DF9F0;
__asm__(".extern D_L01_001DF9F0, 16");
extern f32 D_L01_001DF9F4;
__asm__(".extern D_L01_001DF9F4, 16");
extern void func_0038CC88(void *, void *, s32);
extern s32 func_0039EC28(s32, s32);

/* Saves a checkpoint: the hero's position and rotation, several hero, camera and level settings,
   and the per-object flags of the level. Flagged objects also bump a 3-bit count in the level's
   kill-count table. Does nothing while the hero's byte 0x25E4 is 4. */
void func_L01_004A3610(u128_3610 *position, u128_3610 *rotation) {
    s32 i;
    s32 level;
    u8 *count_byte;
    Ckpt_3610 *saved;
    u8 *live_flag;

    if (D_001A4BE0.b25E4 == 4) {
        return;
    }
    func_0038CC88(((Ckpt_3610 *)D_L01_00237800)->data60, ((Ckpt_3610 *)D_L01_00236B90)->data60, 0x404);
    level = D_001D545C;
    live_flag = ((Ckpt_3610 *)D_L01_00236B90)->vis;
    for (i = 0; i < 0x800 - 1; i++, live_flag++) {
        if (*live_flag == 0) {
            continue;
        }
        if (*live_flag != 1 && !(D_001BBC40[level][*live_flag - 2] & 0x80)) {
            continue;
        }
        ((Ckpt_3610 *)D_L01_00237800)->vis[i] = *live_flag;
        if (i & 1) {
            count_byte = &D_001BBE90[0][(i >> 1) + (level << 10)];
            if (((*count_byte >> 4) & 7) != 7) {
                *count_byte += 0x10;
            }
        } else {
            count_byte = &D_001BBE90[0][(i >> 1) + (level << 10)];
            if ((*count_byte & 7) != 7) {
                *count_byte += 1;
            }
        }
    }
    saved = (Ckpt_3610 *)D_L01_00237800;
    saved->valid = 1;
    *(u128_3610 *)((u8 *)saved + 0x10) = *position;
    *(u128_3610 *)((u8 *)saved + 0x20) = *rotation;
    saved->w30 = *(s32 *)(D_001A4BE0.p25C0 + 0x38);
    saved->w34 = *(s32 *)(D_001A4BE0.p25C0 + 0x3C);
    saved->w54 = D_001A4BE0.b25E4;
    saved->w58 = (s32)D_001A4BE0.p25C0;
    saved->w5C = D_001A4BE0.h287A;
    saved->w38 = D_001A30B0.wB4;
    saved->b3C = D_001A30B0.b40;
    saved->b3D = D_001A30B0.b41;
    saved->b3E = D_001A30B0.b42;
    saved->wC64 = D_001CCFD0.h48;
    saved->wC68 = D_L01_001F3F40[0];
    saved->b3F = D_L01_001DF9E4;
    saved->b40 = D_L01_001DF9E5;
    saved->b41 = D_L01_001DF9E6;
    saved->f44 = D_L01_001DF9E8;
    saved->f48 = D_L01_001DF9EC;
    saved->f4C = D_L01_001DF9F0;
    saved->f50 = D_L01_001DF9F4;
    func_0039EC28(0, -1);
}
/* localdecomp:end func_L01_004A3610 */
