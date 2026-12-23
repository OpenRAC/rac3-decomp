#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/mecha_tyhrranoid_hide.h"
#include "vu0.h"

typedef void (*fn_3A2780)(u8 *);

/* localdecomp:start func_L01_003A4708 */
/* Returns the constant 0.7. */
float func_L01_003A4708(void)
{
    return 0.7f;
}
/* localdecomp:end func_L01_003A4708 */

/* localdecomp:start func_L01_003A4720 */
extern void mecha_tyhrranoid_remove(u8 *a0, s32 a1);
extern void func_L01_003A4720(void *p);
extern void func_L01_003A4720(void *);

 
/* Ends a Mecha-Tyhrranoid's life through `mecha_tyhrranoid_remove`, without calling the second interface
   entry. */
void func_L01_003A4720(void *moby) {
    ((void (*)(void *, s32))mecha_tyhrranoid_remove)(moby, 0);
}
/* localdecomp:end func_L01_003A4720 */

/* localdecomp:start func_L01_003A4740 */
typedef int s128 __attribute__((mode(TI)));
extern void moby_set_state(u8 *, s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);

/* Returns a Mecha-Tyhrranoid to its spawn position and yaw at full size, restores its collision
   and drawing flags and puts it in state 7. */
void mecha_tyhrranoid_respawn(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *class_data;
    *(u8 *)(pvars + 0x5E) = 0;
    *(u8 *)(pvars + 0x60) = 0;
    *(u8 *)(pvars + 0x5F) = 0;
    qzero(moby + 0xF0);
    class_data = *(u8 **)(moby + 0x24);
    *(f32 *)(moby + 0x2C) = *(f32 *)(class_data + 0x24);
    *(s128 *)(moby + 0x10) = *(s128 *)(pvars + 0x380);
    *(f32 *)(moby + 0xF8) = *(f32 *)(pvars + 0x420);
    *(u16 *)(moby + 0x34) &= 0xFFBE;
    *(u16 *)(moby + 0x34) |= *(u16 *)(class_data + 0x44) & 0x1000;
    *(s32 *)(moby + 0x98) = *(s32 *)(class_data + 0x10);
    *(u16 *)(moby + 0x34) &= 0xFFFD;
    moby_set_state(moby, 7, 2);
    if (*(u8 *)(moby + 0x43) != 8) {
        moby_anim_blend(moby, 8, 0, 0);
    }
    if (*(s32 *)(pvars + 0x2EC) != -1) {
        moby_set_state(moby, 9, -1);
    }
}
/* localdecomp:end func_L01_003A4740 */

/* localdecomp:start func_L01_003A4810 */
typedef struct {
    f32 f0;
    s16 h4;
    u8 pad6[0x1];
    u8 b7;
    u8 b8;
    u8 b9;
    u8 pad_a[0x2E];
    s16 h38;
} S_003A4810;

extern S_003A4810 *func_L01_00443828(u8 *);
extern S_003A4810 *moby_reaction_vars(u8 *);
extern s32 enemy_find_target(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);
extern void moby_sounds_stop(u8 *, s32);
extern s32 sound_slot_active_for_moby(u8 *, s32);
extern void func_L01_004AA878(s32);
extern void moby_set_state(u8 *, s32, s32);

/* Puts a Mecha-Tyhrranoid into hiding: hides it, turns its collision off, stops its sounds and
   sets state 0x10. */
void mecha_tyhrranoid_hide(u8 *moby) {
    S_003A4810 *p;
    S_003A4810 *q;
    s32 i = 0;
    *(u8 *)(moby + 0x7F) = 0;
    p = func_L01_00443828(moby);
    p->f0 = p->h4;
    q = moby_reaction_vars(moby);
    q->h38 = 0;
    q->b7 = 0;
    q->b9 = 0;
    q->b8 = 0;
    enemy_find_target(moby, -1, 0, 0, 0, 0, 3, 0, 0.0f, 0.0f, 1.0f, 0, 0);
    *(s32 *)(moby + 0x98) = 0;
    *(u8 *)(moby + 0xA8) = 0xFF;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x43) & 0xEFFF;
    moby_sounds_stop(moby, 1);
    for (; i < 0x34; i++) {
        if (sound_slot_active_for_moby(moby, i) != 0) {
            func_L01_004AA878(i);
        }
    }
    moby_set_state(moby, 0x10, 6);
}
/* localdecomp:end func_L01_003A4810 */

/* localdecomp:start func_L01_003A4910 */
/* Returns 1 when the moby is in state 0x10 (hidden) with sub-state 6, else 0. */
long mecha_tyhrranoid_is_hidden(u8 *moby) {
    long result = 0;

    if (moby[0x95] == 6) {
        int hidden = moby[0x20] == 0x10;
        result = hidden;
    }
    return result;
}
/* localdecomp:end func_L01_003A4910 */
