/* NTSC-U counterpart of func_L01_005063E8 (src/levels/shared/L01_005063E8.c). */
#include "common.h"

/* localdecomp:start func_L01_005024B8 */
typedef struct { f32 start, end, reserved0, reserved1; } Range_005063E8;
__asm__(".extern D_L01_001DBD90, 4");
__asm__(".extern D_L01_001DBE40, 4");
__asm__(".extern D_L01_001DBE60, 4");
extern f32 D_L01_001DBD90;
extern Range_005063E8 D_L01_001DBE40[] __attribute__((section(".sdata")));
extern s32 D_L01_001DBE60[][2] __attribute__((section(".sdata")));
extern u8 D_001A4BE0[];
extern s32 func_L01_0045D358(s32, s32, s32, s32);
extern void func_L01_0050BB98(s32, s32, f32);

typedef struct {
    u8 pad0[0x170];
    f32 f170;                      /* 0x170 */
    u8 pad174[0x1B4 - 0x174];
    f32 speed;                     /* 0x1B4 */
    u8 pad1B8[0x1C0 - 0x1B8];
    s32 count_1C0;                 /* 0x1C0 */
    u8 pad1C4[0x3EE - 0x1C4];
    u8 b3EE;                       /* 0x3EE */
    u8 pad3EF[0xC00 - 0x3EF];
    f32 anim_scale;                /* 0xC00 */
    u8 padC04[0x1434 - 0xC04];
    s16 h1434;                     /* 0x1434 */
    u8 b1436;                      /* 0x1436 */
    u8 pad1437[0x16B0 - 0x1437];
    s32 camera_mode;               /* 0x16B0 */
    u8 pad16B4[0x25C0 - 0x16B4];
    u8 *moby;                      /* 0x25C0 */
    s32 state;                     /* 0x25C4 */
    s32 frame;                     /* 0x25C8 */
    u8 pad25CC[0x25E4 - 0x25CC];
    u8 mode;                       /* 0x25E4 */
} H_005063E8;

/* the moby class: its sequence table, each sequence's byte 0x10 its keyframe count */
typedef struct { u8 pad[0x48]; u8 *entry[1]; } Seqs_005063E8;

void func_L01_005024B8(void) {
    s32 old;
    if (((H_005063E8 *)D_001A4BE0)->mode == 3) {
        ((H_005063E8 *)D_001A4BE0)->anim_scale = ((H_005063E8 *)D_001A4BE0)->f170 * D_L01_001DBD90;
        if (((H_005063E8 *)D_001A4BE0)->anim_scale < 0.7f) ((H_005063E8 *)D_001A4BE0)->anim_scale = 0.7f;
        return;
    }
    if (((H_005063E8 *)D_001A4BE0)->mode == 1) {
        ((H_005063E8 *)D_001A4BE0)->anim_scale = ((H_005063E8 *)D_001A4BE0)->f170 * 90.0f;
        if (((H_005063E8 *)D_001A4BE0)->anim_scale < 0.5f) ((H_005063E8 *)D_001A4BE0)->anim_scale = 0.5f;
        return;
    }
    if (((H_005063E8 *)D_001A4BE0)->h1434 != 0 || (((H_005063E8 *)D_001A4BE0)->camera_mode == 1 && func_L01_0045D358(0x28, 2, 0, 0) != 0)) {
        if (((H_005063E8 *)D_001A4BE0)->b1436 != 0) {
            if (((H_005063E8 *)D_001A4BE0)->moby[0x43] != 20)
                func_L01_0050BB98(20, 0, 11.0f);
            ((H_005063E8 *)D_001A4BE0)->anim_scale = ((H_005063E8 *)D_001A4BE0)->speed * 25.0f;
            if (((H_005063E8 *)D_001A4BE0)->anim_scale < 0.7f) ((H_005063E8 *)D_001A4BE0)->anim_scale = 0.7f;
            if (2.2f < ((H_005063E8 *)D_001A4BE0)->anim_scale) ((H_005063E8 *)D_001A4BE0)->anim_scale = 2.2f;
            return;
        }
    }
    if (((H_005063E8 *)D_001A4BE0)->moby[0x43] == 20) {
        func_L01_0050BB98(((H_005063E8 *)D_001A4BE0)->frame + 3, 0, 7.0f);
    } else if (((H_005063E8 *)D_001A4BE0)->count_1C0 > 4 && ((H_005063E8 *)D_001A4BE0)->b3EE == 0) {
        f32 time = ((H_005063E8 *)D_001A4BE0)->speed;
        f32 start;
        s32 before_range;
        start = D_L01_001DBE40[((H_005063E8 *)D_001A4BE0)->frame].start * 0.0166666675f;
        before_range = time < start;
        if (before_range || D_L01_001DBE40[((H_005063E8 *)D_001A4BE0)->frame].end * 0.0166666675f < time) {
            old = ((H_005063E8 *)D_001A4BE0)->frame;
            if (before_range) {
                if (time < start) {
                    do {
                        --((H_005063E8 *)D_001A4BE0)->frame;
                    } while (time < D_L01_001DBE40[((H_005063E8 *)D_001A4BE0)->frame].start * 0.0166666675f);
                }
            } else {
                while (D_L01_001DBE40[((H_005063E8 *)D_001A4BE0)->frame].end * 0.0166666675f < time) ((H_005063E8 *)D_001A4BE0)->frame++;
            }
            if (((H_005063E8 *)D_001A4BE0)->frame < 0) ((H_005063E8 *)D_001A4BE0)->frame = 0;
            if (((H_005063E8 *)D_001A4BE0)->frame > 1) ((H_005063E8 *)D_001A4BE0)->frame = 1;
            if (old != ((H_005063E8 *)D_001A4BE0)->frame) {
                u8 *object = ((H_005063E8 *)D_001A4BE0)->moby;
                Seqs_005063E8 *frames = *(Seqs_005063E8 **)(object + 0x24);
                s32 before = frames->entry[old + 3][0x10];
                s32 after = frames->entry[((H_005063E8 *)D_001A4BE0)->frame + 3][0x10];
                s32 offset = D_L01_001DBE60[old][((H_005063E8 *)D_001A4BE0)->frame];
                func_L01_0050BB98(((H_005063E8 *)D_001A4BE0)->frame + 3, (object[0x41] * after / before + offset) % after, 8.0f);
            }
        }
    }
    switch (((H_005063E8 *)D_001A4BE0)->frame) {
    case 0:
        ((H_005063E8 *)D_001A4BE0)->anim_scale = ((H_005063E8 *)D_001A4BE0)->speed * 157.0f;
        if (((H_005063E8 *)D_001A4BE0)->anim_scale < 0.6f) ((H_005063E8 *)D_001A4BE0)->anim_scale = 0.6f;
        if (4.0f < ((H_005063E8 *)D_001A4BE0)->anim_scale) ((H_005063E8 *)D_001A4BE0)->anim_scale = 4.0f;
        break;
    case 1:
        ((H_005063E8 *)D_001A4BE0)->anim_scale = ((H_005063E8 *)D_001A4BE0)->speed * 13.0f;
        if (((H_005063E8 *)D_001A4BE0)->anim_scale < 0.6f) ((H_005063E8 *)D_001A4BE0)->anim_scale = 0.6f;
        if (2.2f < ((H_005063E8 *)D_001A4BE0)->anim_scale) ((H_005063E8 *)D_001A4BE0)->anim_scale = 2.2f;
        break;
    }
}
/* localdecomp:end func_L01_005024B8 */
