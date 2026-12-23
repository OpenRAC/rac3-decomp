#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* declared by functions of L30_00343398.c, which this file was cut from */
extern u8 hero_position[];

/* localdecomp:start func_L30_00343CD0 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00343CD0;

extern u8 hero_position[];

extern void platform_apply_transform(u8 *);
extern void platform_box_get(u8 *, V4_00343CD0 *, f32 *, f32 *);
extern void moby_sway_update(void *, void *, s32);
extern s32 hero_is_on_moby(u8 *);

/* Common per-frame update of a vid-comic platform: applies its transform, fires the one-shot
   trigger at pvars+0x19C once the hero stands on it, clears or sets bit 0 of pvars+0x6C from the
   hero's x relative to the platform's two edges, and records whether the hero is on it
   (pvars+0x1B8). */
void vidcomic_platform_post_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_00343CD0 pos;
    f32 half_width;
    f32 half_height;

    platform_apply_transform(moby);
    platform_box_get(moby, &pos, &half_width, &half_height);
    if (pvars[0x1B0] == 0 && moby[0x20] != 8 && moby[0x20] != 10) {
        *(V4_00343CD0 *)(pvars + 0x80) = pos;
        moby_sway_update(moby, pvars + 0x70, 0);
    }
    if (pvars[0x1B1] != 0 && *(s32 *)(pvars + 0x19C) == 0) {
        if (hero_is_on_moby(moby) != 0) {
            *(s32 *)(pvars + 0x19C) = 1;
        }
    }
    if (pvars[0x1B3] == 0 && *(f32 *)(pvars + 0x130) + half_width > *(f32 *)hero_position) {
        *(s32 *)(pvars + 0x6C) &= ~1;
    } else if (pvars[0x1B4] == 0 && *(f32 *)(pvars + 0x130) - half_width < *(f32 *)hero_position) {
        *(s32 *)(pvars + 0x6C) &= ~1;
    } else {
        *(s32 *)(pvars + 0x6C) |= 1;
    }
    pvars[0x1B8] = hero_is_on_moby(moby);
}
/* localdecomp:end func_L30_00343CD0 */
