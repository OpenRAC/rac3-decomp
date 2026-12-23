#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} TakeoverClassVtable;

/* localdecomp:start func_L13_003AE880 */
extern void moby_set_state(u8 *, s32, s32);
extern void tyhrranoid_start_attack(u8 *);
/* Enters state 8 if the path at pvars +0x380 exists, else starts an attack. */
void tyhrranoid_path_or_attack(u8 *moby) {
    if (*(s32 *)(*(u8 **)(moby + 104) + 896) != -1) {
        moby_set_state(moby, 8, -1);
    } else {
        tyhrranoid_start_attack(moby);
    }
}
/* localdecomp:end func_L13_003AE880 */

/* localdecomp:start func_L13_003AE8C8 */
/* PAL port of the NTSC-U match src/us/levels/func_L13_003ACAE0.c */
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);

/* Starts the next attack: state 16 if the flag at pvars +0x3AE is set, else state 10 (move to a
   spot) if there is an area at pvars +0x390, else state 13. */
void tyhrranoid_start_attack(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (pvars[0x3AE] != 0) {
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, 3);
        }
        moby_set_state(moby, 0x10, -1);
    } else {
        s32 area_index = *(s32 *)(pvars + 0x390);
        if (area_index != -1) {
            if (moby[0x43] != 0x18) {
                moby_anim_blend(moby, 0x18, 0, 3);
            }
            moby_set_state(moby, 0xA, -1);
        } else {
            if (moby[0x43] != 0x1A) {
                moby_anim_blend(moby, 0x1A, 0, 7);
            }
            moby_set_state(moby, 0xD, -1);
        }
    }
}
/* localdecomp:end func_L13_003AE8C8 */

/* localdecomp:start func_L13_003AE990 */
extern void tyhrranoid_start_engage(u8 *arg0);
extern void tyhrranoid_start_move_seq2(void *);
extern void tyhrranoid_start_move_seq3(void *);
extern void moby_set_state(u8 *, s32, s32);

/* One on foot with a path at pvars +0x380 sets off along it (state 19); otherwise it goes on to
   engage the target. */
void tyhrranoid_path_or_engage(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (pvars[0x3AB] == 0 && *(s32 *)(pvars + 0x380) != -1) {
        if (pvars[0x3AA] != 0) {
            tyhrranoid_start_move_seq2(moby);
        } else {
            tyhrranoid_start_move_seq3(moby);
        }
        moby_set_state(moby, 0x13, -1);
    } else {
        tyhrranoid_start_engage(moby);
    }
}
/* localdecomp:end func_L13_003AE990 */

/* localdecomp:start func_L13_003AEA10 */
extern void tyhrranoid_start_move_seq2(void *);
extern void tyhrranoid_start_move_seq3(void *);
extern void moby_set_state(u8 *, s32, s32);

/* Chooses how to engage: state 23 with an area at pvars +0x38C, else state 21 with one at
   +0x394, else state 22. */
void tyhrranoid_start_engage(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 104);

    if (*(s32 *)(pvars + 908) != -1) {
        ((void (*)(u8 *))tyhrranoid_start_move_seq3)(moby);
        moby_set_state(moby, 23, -1);
    } else if (*(s32 *)(pvars + 916) != -1) {
        ((void (*)(u8 *))tyhrranoid_start_move_seq3)(moby);
        moby_set_state(moby, 21, -1);
    } else {
        ((void (*)(u8 *))tyhrranoid_start_move_seq2)(moby);
        moby_set_state(moby, 22, -1);
    }
}
/* localdecomp:end func_L13_003AEA10 */

/* localdecomp:start func_L13_003AEA98 */
extern void moby_set_state(u8 *, s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern f32 dist2_xy(u8 *, u8 *);
extern f32 tyhrranoid_melee_range;

/* Picks the attack by horizontal distance to the target: melee (state 33) when close, else
   shooting (state 28). */
void tyhrranoid_choose_attack(u8 *moby) {
    f32 distance_squared = dist2_xy(moby + 0x10, *(u8 **)(moby + 0x68) + 0x130);

    if (distance_squared < tyhrranoid_melee_range * tyhrranoid_melee_range) {
        if (moby[0x43] != 13) {
            moby_anim_blend(moby, 13, 0, 3);
        }
        moby_set_state(moby, 33, -1);
    } else {
        if (moby[0x43] != 9) {
            moby_anim_blend(moby, 9, 3, 13);
        }
        moby_set_state(moby, 28, -1);
    }
}
/* localdecomp:end func_L13_003AEA98 */
