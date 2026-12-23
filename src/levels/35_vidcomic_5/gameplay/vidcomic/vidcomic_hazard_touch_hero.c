#include "common.h"

/* declared by functions of L35_003A5780.c, which this file was cut from */
void func_L35_003A5E20(void *);

/* localdecomp:start func_L35_003A5E20 */
extern u8 D_001A4BE0[];
extern f32 D_L35_001DEAA8;
__asm__(".extern D_L35_001DEAA8, 4");
extern f32 D_L35_001DEAA4;
__asm__(".extern D_L35_001DEAA4, 4");
extern s32 D_L35_001DF440;
__asm__(".extern D_L35_001DF440, 4");
extern u8 D_L35_001D66B0[] __attribute__((section(".sdata")));
extern s32 func_L01_00456500(void *, s32);
extern void func_L30_004CF4B0(s32, s32);
extern void func_L30_0034CC28(void *, void *, void *, s32, s32, f32);
extern void func_L01_00446978(void *, void *);

/* When the hero is in the hazard's area: puts him into state 0xA0 if he is deep below the
   surface, or damages him if he is just below it. */
void func_L35_003A5E20(void *moby_addr) {
    u8 *moby = moby_addr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hero;
    u8 hit_record[0x30];

    if (func_L01_00456500(D_001A4BE0 + 0x80, *(s32 *)(pvars + 0x40)) != 0) {
        hero = D_001A4BE0;
        if (*(f32 *)(hero + 0x88) + D_L35_001DEAA8 < *(f32 *)(pvars + 0x48)) {
            if (*(s32 *)(hero + 0x25C4) != 0xA0) {
                *(s32 *)(pvars + 0x44) = D_L35_001DF440;
            }
            func_L30_004CF4B0(0xA0, 1);
        } else if (*(f32 *)(hero + 0x88) + D_L35_001DEAA4 < *(f32 *)(pvars + 0x48)) {
            func_L30_0034CC28(hit_record, moby, D_L35_001D66B0, 1, 0, 20.0f);
            func_L01_00446978(*(void **)(hero + 0x25C0), hit_record);
        }
    }
}
/* localdecomp:end func_L35_003A5E20 */
