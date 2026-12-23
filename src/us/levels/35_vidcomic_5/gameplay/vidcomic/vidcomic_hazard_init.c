#include "common.h"
#include "names/us/levels/level_35.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L35_003A5F00 (src/levels/35_vidcomic_5/L35_003A5F00.c) */
/* localdecomp:start func_L35_003A45E8 */
typedef struct {
    u8 pad0[0x31];
    u8 active;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0xCA];
} VidcomicHazardLinkedMoby;
extern VidcomicHazardLinkedMoby *vidcomic_moby_base_l35_us;
extern u8 *cuboid_table_vidcomic_l35_us;
__asm__(".extern D_L35_001DFA00, 4");
extern s32 vidcomic_spline_table_l35_us[];
extern void moby_set_state(void *, s32, s32);

void vidcomic_hazard_init_us(u8 *a0) {
    u8 *v;
    f32 *p;
    s32 i;
    VidcomicHazardLinkedMoby *m;
    f32 f;

    a0[0x30] = 0xFF;
    v = *(u8 **)(a0 + 0x68);
    *(s16 *)(a0 + 0x32) = 0;
    p = (f32 *)(v + 0x10);
    for (i = 3; i >= 0; i--) {
        *p = *p * 0.0166666675f;
        p++;
    }
    f = *(f32 *)(v + 0x54);
    m = &vidcomic_moby_base_l35_us[*(s32 *)(v + 0x6C)];
    *(f32 *)(v + 0x48) = f;
    *(s32 *)(v + 0x58) = 0;
    m->active = 1;
    m->flags &= ~1;
    if (*(s32 *)(v + 0x5C) != -1) {
        *(u8 **)(v + 0x60) = cuboid_table_vidcomic_l35_us + *(s32 *)(v + 0x5C) * 0x80;
    }
    if (*(s32 *)(v + 0x64) != -1) {
        *(s32 *)(v + 0x68) = vidcomic_spline_table_l35_us[*(s32 *)(v + 0x64)];
    }
    moby_set_state(a0, 1, -1);
}
/* localdecomp:end func_L35_003A45E8 */
