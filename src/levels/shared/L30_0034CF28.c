#include "common.h"

typedef struct {
    u8 pad[0x25C0];
    u8 *p25C0;
    s32 w25C4;
} S_1A4BE0_0034CE78;

/* localdecomp:start func_L30_0034CF28 */
typedef int q_0034CF28 __attribute__((mode(TI)));


extern s32 D_L30_001DF2C0;
extern u8 D_L30_001F0140[];

extern int func_L30_0034D8D8(void *, float);
extern s32 func_L01_00424B88(void *, f32, s32, f32);
extern void func_L30_0034DAC0(void *);

/* Keeps a dynamic light on an object: in view it allocates the light if needed and updates its
   position, size and color; out of view it frees it. Does nothing but clear the handle in the
   first 5 frames. */
void func_L30_0034CF28(void *position, s32 *light_handle, s32 color, f32 size, f32 extra) {
    s32 old_handle;
    u8 *light;

    if (D_L30_001DF2C0 < 5) {
        *light_handle = -1;
        return;
    }
    if (func_L30_0034D8D8(position, 1.05f) != 0) {
        old_handle = *light_handle;
        if (old_handle == -1) {
            *light_handle = func_L01_00424B88(position, size, color, extra);
            if (*light_handle == old_handle) {
                return;
            }
        }
        light = D_L30_001F0140 + *light_handle * 32;
        *(q_0034CF28 *)(light + 0x10) = *(q_0034CF28 *)position;
        *(f32 *)(light + 0x1C) = size;
        *(f32 *)(light + 0x0) = (color & 0xFF) * 0.0078125f;
        *(f32 *)(light + 0x4) = ((color >> 8) & 0xFF) * 0.0078125f;
        *(f32 *)(light + 0x8) = ((color >> 16) & 0xFF) * 0.0078125f;
    } else {
        func_L30_0034DAC0(light_handle);
    }
}
/* localdecomp:end func_L30_0034CF28 */

LINKER_REMNANT("asm/levels", func_L30_0034D068);

/* localdecomp:start func_L30_0034D088 */
typedef struct {
    u8 pad00[0x238];
    s32 w238;
    u8 pad23C[0x1B38 - 0x23C];
    s32 w1B38;
    u8 pad1B3C[0x25F2 - 0x1B3C];
    u8 b25F2;
} G_0034D088;

typedef struct {
    u8 pad00[0x60];
    s32 w60[4];
    s16 h70;
    s16 h72;
    u8 b74;
    u8 b75;
    u8 b76;
    u8 b77;
} S_142660_0034D088;

extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern u8 D_001426E0[];
extern u8 D_001D55B0[] __attribute__((section(".sdata")));
extern u16 D_001D55A0[] __attribute__((section(".sdata")));
extern G_0034D088 D_001A4BE0;
extern S_142660_0034D088 D_00142660;
extern void func_00392DF0(s32, s32);
extern void func_0038A238(s32);

/* Finishes a vid-comic level: keeps the best amount for the level, and when record is set adds
   it to a capped running total and keeps the lowest time; then clears the run's counters and
   goes to the next level, or fades out when none is queued. */
void func_L30_0034D088(s32 record, s32 amount, s32 time) {
    s32 level_slot = D_001D545C + 0x2C;
    s32 comic_index = D_001D545C - 0x1E;
    u8 *best;
    u8 *total;
    u16 *best_time;
    s32 i;
    if ((u32)comic_index < 6) {
        best = &D_001426E0[level_slot];
        if (*best < amount) {
            *best = amount;
        }
    }
    if (record != 0) {
        total = &D_001D55B0[comic_index];
        amount += *total;
        if (amount >= 0xFF) {
            *total = 0xFF;
        } else {
            *total = amount;
        }
        best_time = &D_001D55A0[comic_index];
        if (*best_time < 10) {
            *best_time = 35999;
        }
        if (time < *best_time) {
            *best_time = time;
        }
    }
    D_001426E0[0x52] = 0;
    D_00142660.h72 = 0;
    D_00142660.h70 = 0;
    D_00142660.b74 = 0;
    D_00142660.b76 = 0;
    D_00142660.b75 = 0;
    D_00142660.b77 = 0;
    D_001A4BE0.w1B38 = 0;
    D_001A4BE0.w238 = 0;
    for (i = 3; i >= 0; i--) {
        D_00142660.w60[i] = 0;
    }
    if (D_001426E0[0x50] != 0) {
        if (D_001426E0[0x50] != 0xFF) {
            func_00392DF0(D_001426E0[0x50], 1);
        } else {
            func_00392DF0(-1, 1);
        }
    } else {
        func_0038A238(0xD);
        D_001A4BE0.b25F2 = 1;
    }
}
/* localdecomp:end func_L30_0034D088 */
