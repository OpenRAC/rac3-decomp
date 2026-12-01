/* NTSC-U counterpart of func_L01_004E32A8 (src/levels/shared/L01_004E2988.c). */
#include "common.h"
typedef struct {
    u8 pad0[4688];
    s32 f1250;
    u8 pad1254[36];
    s32 f1278;
    u8 pad127C[4932];
    s32 f25C0;
} G_4DD4B0;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[8944];
    u128_t q[8];
    s32 i[8];
    f32 a[8];
    f32 b[8];
    s16 count;
} S_4DF808;
extern G_4DD4B0 D_001A4BE0;
extern s32 func_L01_004E5470(s32 slot);
#include "vu0.h"
extern G_4DD4B0 D_001A4BE0;
extern G_4DD4B0 D_001A4BE0;
extern G_4DD4B0 D_001A4BE0;

/* localdecomp:start func_L01_004DF4E0 */
extern s32 D_L01_001D6694;
extern u8 D_001D5464[] __attribute__((section(".sdata")));
extern u8 D_001A6EA0[];


extern void func_003BFEF0(void *, s32, f32, f32);
static inline void flush(void) {
    s32 i;
    for (i = 0; i < ((S_4DF808 *)&D_001A4BE0)->count; i++)
        func_003BFEF0(&((S_4DF808 *)&D_001A4BE0)->q[i], ((S_4DF808 *)&D_001A4BE0)->i[i],
                      ((S_4DF808 *)&D_001A4BE0)->a[i], ((S_4DF808 *)&D_001A4BE0)->b[i]);
}
void func_L01_004DF4E0(void) {
    extern void func_003BFEF0(void *, s32, f32, f32);
    extern f32 func_00388978(f32);
    extern void func_003866E8(s32, s32, s32, s32);
    extern void func_003A3EF0(s32, unsigned long);
    extern s32 func_L01_004E5470(s32);
    extern s32 func_003894A0(s32, s32, f32);
    extern void func_L01_004C3500(u8 *, u8 *, s32, s32, f32);
    extern f32 func_003BEBF8(f32 *, f32, f32);
    u8 *h;
    s32 i;
    f32 scale;
    if (D_L01_001D6694 == 2 || D_L01_001D6694 == 6) {
        flush();
    } else {
        h = (u8 *)&D_001A4BE0;
        if (*(s16 *)(h + 0x21C)) {
            func_003866E8(170, 0, 0, (s32)((func_00388978(*(s16 *)(h + 0x21C) * 3.1415927f / 18.0f) * 0.5f + 0.5f) * 80.0f));
            func_003A3EF0(71, 0x5360B);
        }
        if (h[0x25E4] == 0) {
            if ((func_L01_004E5470(3) == 3 || func_L01_004E5470(3) == 2) && !*(s16 *)(h + 0x2884)) {
                if (*(s16 *)(h + 0x2888)) {
                    scale = 1.0f;
                    if (scale < *(f32 *)(h + 0x22D0)) scale = *(f32 *)(h + 0x22D0);
                    if (scale < *(f32 *)(h + 0x22D4)) scale = *(f32 *)(h + 0x22D4);
                    if (scale < *(f32 *)(h + 0x22D8)) scale = *(f32 *)(h + 0x22D8);
                    func_003894A0(0xC0000028, 40, scale);
                }
                func_003BFEF0(D_001A6EA0, 0xC0000028, 0.057f, 0.08f);
            }
            flush();
        } else if (h[0x25E4] == 2) {
            func_003BFEF0(h + 0x22C0, 0x300000C0, 0.25f, 0.08f);
        } else if (h[0x25E4] == 1) {
            if (*(s32 *)(h + 0x1A54))
                func_L01_004C3500(h + 0x1A30, h + 0x1A40, 0, 1, 0.5f);
            scale = 0.07f;
            if (*(s16 *)(h + 0x28A8)) scale = 0.101500005f;
            if (D_001D5464[12]) scale *= 1.7f;
            func_003BEBF8((f32 *)(h + 0x1A2C), scale, 0.00300000003f);
            func_003BFEF0(h + 0x22C0, *(s32 *)(h + 0x28AC), *(f32 *)(h + 0x1A2C), 0.08f);
        }
    }
}
/* localdecomp:end func_L01_004DF4E0 */
