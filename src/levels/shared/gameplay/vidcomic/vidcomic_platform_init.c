#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_00344340 */
#include "vu0.h"

extern u8 *cuboid_table;
extern u8 *vidcomic_platform_list[];
extern s32 vidcomic_platform_count;
__asm__(".extern D_L30_001DCECC, 4");
extern s32 vidcomic_platform_emitters_ready;
__asm__(".extern D_L30_001DCEC0, 4");
extern s32 vidcomic_platform_second_max_life;
__asm__(".extern D_L30_001DCE9C, 4");
extern s32 vidcomic_platform_second_min_life;
__asm__(".extern D_L30_001DCEA0, 4");
extern f32 vidcomic_platform_second_rate;
__asm__(".extern D_L30_001DCEA4, 4");
extern s32 vidcomic_platform_second_texture;
__asm__(".extern D_L30_001DCEA8, 4");
extern s32 vidcomic_swirl_max_life;
__asm__(".extern D_L30_001DCEAC, 4");
extern s32 vidcomic_swirl_min_life;
__asm__(".extern D_L30_001DCEB0, 4");
extern f32 vidcomic_swirl_rate;
__asm__(".extern D_L30_001DCEB8, 4");
extern s32 vidcomic_swirl_texture;
__asm__(".extern D_L30_001DCEBC, 4");
typedef struct {
    u8 pad0[0x10];
    s32 f10;
} VidcomicEmitterRecord;

extern VidcomicEmitterRecord vidcomic_platform_second_emitter __attribute__((section(".sdata")));
extern VidcomicEmitterRecord vidcomic_swirl_emitter __attribute__((section(".sdata")));

extern void platform_box_get(u8 *, void *, s32, s32);
extern void front_moby_wobble_init(void *, void *, s32, s32, void *, s32, s32, s32, void *, void *, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void vidcomic_platform_particle_update();
extern void func_L01_0033D390(void);

/* Initialises a vid-comic platform: stores its start point and end point (the cuboid at
   pvars+0x16C), enters the first state for its kind (pvars+0x168), adds it to the platform list
   when pvars+0x1B2 is set, and sets up the two shared particle emitters once. */
void vidcomic_platform_init(u8 *moby)
{
    vu0_v4 center_offset;
    u8 *pvars;
    s32 already_listed;

    *(u16 *)(moby + 0x34) |= 0x100;
    pvars = *(u8 **)(moby + 0x68);
    *(s32 *)(pvars + 0x6C) |= 0x40;
    platform_box_get(moby, &center_offset, 0, 0);
    vec_add_ab(pvars + 0x130, moby + 0x10, &center_offset);
    *(vu0_q *)(pvars + 0x140) = *(vu0_q *)(pvars + 0x130);
    if (*(s32 *)(pvars + 0x16C) != -1) {
        vec_add_ab(pvars + 0x150, &center_offset, cuboid_table + *(s32 *)(pvars + 0x16C) * 0x80 + 0x30);
    } else {
        *(vu0_q *)(pvars + 0x150) = *(vu0_q *)(pvars + 0x130);
    }
    *(u16 *)(moby + 0x34) &= ~0x41;
    *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    front_moby_wobble_init(moby, pvars + 0x70, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    *(s32 *)(pvars + 0x1A0) = -1;
    *(f32 *)(pvars + 0x1A4) = 1.0f;
    *(f32 *)(pvars + 0x1A8) = 1.0f;
    *(s32 *)(pvars + 0x198) = 0;
    *(s32 *)(pvars + 0x19C) = 0;
    *(u8 *)(pvars + 0x1B8) = 0;
    switch (*(u32 *)(pvars + 0x168)) {
    case 0:
        moby_set_state(moby, 4, -1);
        break;
    case 1:
        moby_set_state(moby, 9, -1);
        break;
    case 2:
        moby_set_state(moby, 0xC, -1);
        break;
    case 4:
        moby_set_state(moby, 0xD, -1);
        break;
    case 5:
        moby_set_state(moby, 0x11, -1);
        break;
    case 6:
        moby_set_state(moby, 0x13, -1);
        break;
    }
    if (*(u8 *)(pvars + 0x1B2) != 0) {
        s32 i;

        already_listed = 0;
        for (i = 0; i < vidcomic_platform_count; i++) {
            already_listed |= (moby == vidcomic_platform_list[i]);
        }
        if (vidcomic_platform_count < 0x80 && !already_listed) {
            vidcomic_platform_list[vidcomic_platform_count++] = moby;
        }
    }
    if (vidcomic_platform_emitters_ready == 0) {
        vidcomic_platform_emitters_ready = 1;
        particle_emitter_init((u8 *)&vidcomic_swirl_emitter, vidcomic_swirl_max_life, vidcomic_swirl_min_life, vidcomic_swirl_rate, vidcomic_swirl_texture, (void *)vidcomic_platform_particle_update);
        vidcomic_swirl_emitter.f10 = 0x44;
        particle_emitter_init((u8 *)&vidcomic_platform_second_emitter, vidcomic_platform_second_max_life, vidcomic_platform_second_min_life, vidcomic_platform_second_rate, vidcomic_platform_second_texture, (void *)func_L01_0033D390);
    }
}
/* localdecomp:end func_L30_00344340 */
