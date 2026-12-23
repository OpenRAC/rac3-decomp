#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_00424920. */
/* localdecomp:start func_L40_00424050 */
#include "vu0.h"
extern s32 moby_has_attachment(u8 *);
extern s32 moby_is_class_1f1e(u8 *);
extern void func_003886E8(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern s32 func_003894A0(f32, s32, s32);
extern u8 *particle_spawn_still_mp(void *, s32, u8, s32, s32, s32, s32, u8 *, f32);
typedef struct { s32 a, b; } StructureSparkleColours;
extern StructureSparkleColours structure_sparkle_colours_us[];
extern s32 frame_counter_l40_us;
extern f32 structure_sparkle_size_us;
extern f32 structure_sparkle_size_step_us;
extern s32 D_L40_002478C8;
extern s32 D_L40_002478CC;
__asm__(".extern D_L40_002478C0, 4");
__asm__(".extern D_L40_002478C4, 4");
__asm__(".extern D_L40_002478C8, 4");
__asm__(".extern D_L40_002478CC, 4");

void structure_draw_sparkles(u8 *a0) {
    u8 *p = *(u8 **)(a0 + 0x68);
    vu0_v4 v;
    vu0_v4 w;
    s32 i;
    s32 x;
    s32 a;
    f32 d;
    StructureSparkleColours *tbl;

    if (moby_has_attachment(a0)) {
        tbl = &structure_sparkle_colours_us[*(s32 *)(p + 0x7C)];
    } else {
        if (!moby_is_class_1f1e(a0)) {
            return;
        }
        tbl = &structure_sparkle_colours_us[*(s32 *)(p + 0x80)];
    }
    if (*(void **)(p + 0x78) != 0) {
        func_003886E8(&v, *(void **)(p + 0x78), 0.0009765625f);
    } else {
        w = *(vu0_v4 *)(a0 + 0xE0);
        func_00388830(&w, &w, 0.75f);
        vec_add_ba(&v, a0 + 0x10, &w);
    }
    for (i = 0; i < 4; i++) {
        s32 col;
        x = (frame_counter_l40_us + i * 0x14) & 0xFF;
        d = 0.5f - (f32)(0xFF - x) / 255.0f;
        d = fabs_asm(d);
        col = func_003894A0(d, tbl->a, tbl->b);
        a = (u8)frame_counter_l40_us;
        if (i & 2) {
            a = a << 1;
        }
        if (i & 1) {
            a = 0xFF - a;
        }
        particle_spawn_still_mp(&v, col, a, D_L40_002478CC, D_L40_002478C8, 2, 0, 0,
                          (structure_sparkle_size_us + (f32)i * structure_sparkle_size_step_us) * (*(f32 *)(a0 + 0x2C) / *(f32 *)(*(u8 **)(a0 + 0x24) + 0x24)));
    }
}
/* localdecomp:end func_L40_00424050 */
