#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L19_00349880 */
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_is_triggered(u8 *);
extern f32 approach_eased(void *, void *, f32, f32, f32, f32);

/* Update of an object that Gadgebots lift. While triggered its height follows the lift amount at
   pvar +0xB0 above the start position; once released it eases up to 2.8 above the start and then
   sets bit 2 of its flags. */
void gadgebot_liftable_update(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.2f;
        *(u32 *)(pvars + 0x6C) |= 1;
        *(u128_t *)(pvars + 0xA0) = *(u128_t *)(moby + 0x10);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_is_triggered(moby) != 0)
            moby_set_state(moby, 2, -1);
        break;
    case 2:
        *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0xB0) + *(f32 *)(pvars + 0xA8);
        if (moby_is_triggered(moby) == 0) {
            *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0xB0) + *(f32 *)(pvars + 0xA8);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        approach_eased(moby + 0x18, pvars + 0xB4, *(f32 *)(pvars + 0xA8) + 2.8f,
                      0.0006000000284984708f, 0.0006000000284984708f,
                      0.06000000238418579f);
        if (*(f32 *)(pvars + 0xA8) + 2.8f <= *(f32 *)(moby + 0x18))
            *(u16 *)(moby + 0x34) |= 2;
        break;
    }
}
/* localdecomp:end func_L19_00349880 */
