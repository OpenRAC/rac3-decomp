#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_0034E420 */
extern void moby_point_position(void *, s32, void *);
/* Writes the world position of a pickup's glow point, which model point being chosen by its type
   (pvars+0x14). */
void vidcomic_pickup_glow_point(void *moby, void *out) {
    u8 *pvars = *(u8 **)((u8 *)moby + 104);
    if (*(s32 *)(pvars + 20) == 1) {
        moby_point_position(moby, 0, out);
    }
    if (*(s32 *)(pvars + 20) == 4) {
        moby_point_position(moby, 0, out);
    }
    if (*(s32 *)(pvars + 20) == 3) {
        moby_point_position(moby, 1, out);
    }
    if (*(s32 *)(pvars + 20) == 2) {
        moby_point_position(moby, 1, out);
    }
}
/* localdecomp:end func_L30_0034E420 */

/* localdecomp:start func_L30_0034E4D0 */
extern s32 vidcomic_pickup_colors_type_1[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD4F0, 4");
extern s32 vidcomic_pickup_colors_type_4[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD500, 4");
extern s32 vidcomic_pickup_colors_type_3[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD510, 4");
extern s32 vidcomic_pickup_colors_type_2[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD520, 4");
/* Returns color number index (0-2) for a pickup's type, or 0 for an unknown type or index. */
s32 vidcomic_pickup_color(void *moby, u32 index) {
    u8 *pvars = *(u8 **)((u8 *)moby + 104);
    if (index >= 3) {
        return 0;
    }
    if (*(s32 *)(pvars + 20) == 1) {
        return vidcomic_pickup_colors_type_1[index];
    }
    if (*(s32 *)(pvars + 20) == 4) {
        return vidcomic_pickup_colors_type_4[index];
    }
    if (*(s32 *)(pvars + 20) == 3) {
        return vidcomic_pickup_colors_type_3[index];
    }
    if (*(s32 *)(pvars + 20) == 2) {
        return vidcomic_pickup_colors_type_2[index];
    }
    return 0;
}
/* localdecomp:end func_L30_0034E4D0 */
