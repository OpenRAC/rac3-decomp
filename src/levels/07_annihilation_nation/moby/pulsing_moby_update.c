#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_003D2AB8 */
typedef int Q_003D2AB8 __attribute__((mode(TI)));
extern void moby_set_state(void *, s32, s32);
extern void moby_record_motion(void *, void *, void *, void *);
extern u8 zero_vector[] __attribute__((section(".sdata")));

/* Update of a moby that feeds the change in its rotation to `moby_record_motion`, probably so that part
   of it sways as it turns. */
void moby_turn_motion_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    if (moby[0x20] == 0) {
        *(Q_003D2AB8 *)(vars + 0x70) = *(Q_003D2AB8 *)(moby + 0xF0);
        *(s32 *)(vars + 0x6C) |= 0x10;
        moby_set_state(moby, 1, -1);
    }
    moby_record_motion(vars + 0x30, zero_vector, vars + 0x70, moby + 0xF0);
    *(Q_003D2AB8 *)(vars + 0x70) = *(Q_003D2AB8 *)(moby + 0xF0);
}
/* localdecomp:end func_L07_003D2AB8 */

/* localdecomp:start func_L07_003D2B30 */
void moby_init_disabled(void *arg0);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);

/* Update of a hidden moby that pulses in color; initializes it on the first frame. */
void pulsing_moby_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    if (*(u8 *)(moby + 0x20) == 0) {
        moby_init_disabled(moby);
    }
    moby_colour_pulse(moby, vars + 8, 0x7FC81414, 0x7FC81460, 0.0942477882f);
}
/* localdecomp:end func_L07_003D2B30 */

/* localdecomp:start func_L07_003D2B98 */
/* If byte i of the moby's private data is set, unhides the moby and restores its collision. */
void moby_enable_if_flagged(u8 *moby, s32 slot) {
    if ((*(u8 **)(moby + 0x68))[slot] != 0) {
        u8 *moby_class = *(u8 **)(moby + 0x24);
        *(u16 *)(moby + 0x34) &= 0xFFBC;
        *(u16 *)(moby + 0x34) |= *(u16 *)(moby_class + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
    }
}
/* localdecomp:end func_L07_003D2B98 */

/* localdecomp:start func_L07_003D2BE0 */
void moby_sounds_stop(s32, s32);
void moby_set_state(void *, s32, s32);

/* Initializes the moby as disabled: no collision, hidden flags set and sounds stopped, then
   state 1. */
void moby_init_disabled(void *moby) {
    *(s32 *)((u8 *)moby + 0x98) = 0;
    *(u16 *)((u8 *)moby + 0x34) = (u16) (((*(u16 *)((u8 *)moby + 0x34)) | 0x43) & 0xEFFF);
    moby_sounds_stop((s32) moby, 1);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L07_003D2BE0 */
