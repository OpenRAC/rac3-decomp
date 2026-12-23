#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L23_003A7908 (src/levels/23_holostar_studios_clank/L23_003A6688.c) */
typedef int u128_t __attribute__((mode(TI)));
#include "vu0.h"
extern f32 func_00388770(void *);
#include "vu0.h"
extern f32 func_00388770(void *);

/* localdecomp:start func_L23_003A6150 */
#include "vu0.h"
extern s16 shrub_class_ids_holostar_us[];
extern s32 shrub_debris_colour_us;
__asm__(".extern D_L23_001DE160, 4");
extern s32 shrub_debris_source_class_1bd6_us;
__asm__(".extern D_L23_001DE164, 4");
extern s32 shrub_debris_source_class_1bd7_us;
__asm__(".extern D_L23_001DE168, 4");
extern u8 *func_003BCFB0(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void moby_set_colour_packed(void *, s32);
extern f32 func_00388770(void *);
extern void func_00388BD0(void *, void *);
extern void func_003C2868(void *);
extern f32 func_00388978(f32);
extern void vec_random_direction_length(f32 *, f32, f32);
extern void debris_init(u8 *, s32, s32, s32, f32 *, s32, s32, f32);
extern void drop_piece_update(u8 *);

/* Spawns a moby of class 0x1BD6 or 0x1BD7 depending on a table lookup of src, places it at pos with
 * a scale from pos+0x20, sets its flags and a callback, and returns it (or 0 if the lookup matches
 * neither). */
u8 *shrub_debris_spawn(u8 *src, u8 *pos, s32 arg)
{
    s32 cls = -1;
    s16 id = shrub_class_ids_holostar_us[src[0x1A]];
    u8 *m;
    f32 s;
    f32 q[4];

    if (id == shrub_debris_source_class_1bd6_us) {
        cls = 0x1BD6;
    }
    if (id == shrub_debris_source_class_1bd7_us) {
        cls = 0x1BD7;
    }
    if (cls < 0) {
        return 0;
    }
    m = func_003BCFB0(cls, 0x80);
    if (m != 0) {
        moby_follow_parent(m, 0);
        moby_set_colour_packed(m, shrub_debris_colour_us);
        *(f32 *)(m + 0x2C) *= func_00388770(pos + 0x20);
        *(u128_t *)(m + 0x10) = *(u128_t *)(pos + 0x30);
        func_00388BD0(m + 0xC0, m + 0xF0);
        func_003C2868(m);
        *(u16 *)(m + 0x34) = (*(u16 *)(m + 0x34) | 0x100) & ~0x30;
        *(void (**)(u8 *))(m + 0x64) = drop_piece_update;
        *(s32 *)(m + 0x98) = 0;
        *(s32 *)(*(u8 **)(m + 0x68) + 0x54) = 0;
        s = func_00388978(0.0058177644f);
        vec_random_direction_length(q, s, s);
        q[3] = sqrt_asm(1.0f - s * s);
        debris_init(m, 2, 0, arg, q, 0xFF, 0xB4, 15.0f);
        *(u16 *)(m + 0x34) &= ~2;
    }
    return m;
}
/* localdecomp:end func_L23_003A6150 */
