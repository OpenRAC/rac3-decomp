#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L09_003BC288 (src/levels/09_tyhrranosis/L09_003B8580.c) */
#include "vu0.h"
#include "vu0.h"
extern u8 hero_us[];
extern u8 *moby_array_base_tyhrranosis_us;
extern void func_00399F90(void);
extern void func_003BD360(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_phase(u8 *, u8);
extern void boss_defeat(u8 *);
extern u8 *moby_array_base_tyhrranosis_us;
extern void func_00399F90(void);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_phase(u8 *, u8);
extern u8 *moby_array_base_tyhrranosis_us;

/* localdecomp:start func_L09_003BAA10 */
extern u8 *moby_array_base_tyhrranosis_us;
__asm__(".extern D_L09_001E011C, 16");
extern u8 hero_us[];
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern void func_003BD360(void *);
extern s32 func_L01_0032FE90_003BAA10(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00399F90(void);
extern void vendor_stock_add(s32);
extern void moby_set_triggered(void *, s32);
extern void progress_flag_set(s32);
extern void moby_killed_us(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_phase(u8 *, u8);

void boss_defeat(u8 *a0) {
    u8 *p = *(u8 **)(a0 + 0x68);
    u8 *e = moby_array_base_tyhrranosis_us + (*(s32 *)(p + 0xCD0) << 8);
    u8 *h;
    if (a0[0x7F] != 0) {
        return;
    }
    h = hero_us;
    if (*(s32 *)(h + 0x2850) > 0
        && *(s32 *)(h + 0x25C4) != 0x6A && *(s32 *)(h + 0x25C4) != 0x7D) {
        *(s16 *)(h + 0x1DC) = 0xB4;
        func_003BD360(e);
        func_L01_0032FE90_003BAA10(e + 0x10, 0, 5, 5, 5, 5, 10, 1, 1.3f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
            0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        tyhrranosis_boss_defeated_flag_us[0] = 1;
        func_00399F90();
        vendor_stock_add(0x67);
        moby_set_triggered(moby_array_base_tyhrranosis_us + (*(s32 *)(p + 0xD24) << 8), 1);
        progress_flag_set(*(s32 *)(p + 0xD5C));
        moby_killed_us(a0, 0, 3);
        moby_set_state(a0, 1, 9);
        moby_set_phase(a0, 0);
    }
}
/* localdecomp:end func_L09_003BAA10 */
