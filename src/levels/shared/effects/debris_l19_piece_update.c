#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_00345E20 */
#include "vu0.h"
extern f32 debris_l19_piece_scale_factor;
__asm__(".extern D_L19_001DD2A8, 4");
extern f32 angle_add(f32, f32);
extern void moby_remove(void *);

/* Update of a flying piece: moves it by its velocity under gravity, spins it, and removes it
   when the counter at +0xBC runs out. */
void debris_l19_piece_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * debris_l19_piece_scale_factor;
    *(f32 *)(pvars + 8) = *(f32 *)(pvars + 8) - 0.006f;
    vec_add_ba(moby + 0x10, moby + 0x10, pvars);
    vec_add_ab(moby + 0xF0, moby + 0xF0, pvars + 0x10);
    *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), *(f32 *)(pvars + 0x10));
    *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), *(f32 *)(pvars + 0x14));
    *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0x18));
    moby[0xBC]--;
    if (moby[0xBC] == 0) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L19_00345E20 */
