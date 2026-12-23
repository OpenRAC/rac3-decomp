#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_00399278 (src/levels/03_starship_phoenix/L03_00399278.c) */
/* localdecomp:start func_L03_00397BF8 */
extern f32 D_001DE390_sda_00397BF8; __asm__(".extern D_001DE390_sda_00397BF8, 4");
extern s32 moby_is_triggered(void *);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* Steps a fade-out moby: state 0 sets a flag and starts state 1, state 2 fades its alpha byte down
 * from 1.0, and at zero it clears the flags, stops its sounds and moves to state 3. */
void fade_out_on_trigger_update(u8 *self)
{
    s32 s = self[0x20];
    f32 *p = *(f32 **)(self + 0x68);
    f32 v;
    switch (s) {
    case 0:
        *(u16 *)(self + 0x34) |= 0x2000;
        *p = 1.0f;
        moby_set_state(self, 1, -1);
        break;
    case 1:
        if (moby_is_triggered(self)) {
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        self[0x23] = (s32)(*p * 128.0f);
        v = *p - D_001DE390_sda_00397BF8;
        *p = v;
        if (v <= 0.0f) {
            *p = 0.0f;
            *(s32 *)(self + 0x98) = 0;
            *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(self, 1);
            moby_set_state(self, 3, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_00397BF8 */
