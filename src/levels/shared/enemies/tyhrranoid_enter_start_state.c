#include "common.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} TakeoverClassVtable;

/* declared by functions of L13_003ADA98.c, which this file was cut from */
extern void tyhrranoid_enter_start_state(u8 *a);

/* localdecomp:start func_L13_003AE698 */
typedef int u128_t __attribute__((mode(TI)));
__asm__(".extern D_L13_001DE66C, 4");
__asm__(".extern D_L13_001DE670, 4");
__asm__(".extern D_L13_001DE674, 4");
__asm__(".extern D_L13_001DE690, 4");
__asm__(".extern D_L13_001DE694, 4");
__asm__(".extern D_L13_001DE698, 4");
extern f32 tyhrranoid_flying_turn_rate;
extern f32 tyhrranoid_flying_turn_acceleration;
extern f32 tyhrranoid_flying_turn_deceleration;
extern f32 tyhrranoid_foot_turn_rate;
extern f32 tyhrranoid_foot_turn_acceleration;
extern f32 tyhrranoid_foot_turn_deceleration;
extern u8 *path_table[];
extern void walker_set_turn_params(void *, f32, f32, f32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void tyhrranoid_start_move_seq2(void *);

/* Puts the Tyhrranoid in its starting state. Flying ones follow their path if they have one,
   else wait; ones on foot are placed on the ground at the start of their path if they have one. */
void tyhrranoid_enter_start_state(u8 *moby) {
    u8 *pvars;
    u8 *path;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x95] == 0) {
        walker_set_turn_params(pvars + 0x150, tyhrranoid_flying_turn_rate * 0.017453292f * 0.020000001f, tyhrranoid_flying_turn_acceleration * 0.017453292f * 0.00040000002f, tyhrranoid_flying_turn_deceleration * 0.017453292f * 0.00040000002f);
        *(s32 *)(pvars + 0x188) |= 0x414;
        if (*(s32 *)(pvars + 0x384) != -1) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
            moby_set_state(moby, 2, -1);
        } else {
            if (moby[0x43] != 0x18) {
                moby_anim_blend(moby, 0x18, 0, 0);
            }
            moby_set_state(moby, 1, -1);
        }
    } else {
        walker_set_turn_params(pvars + 0x150, tyhrranoid_foot_turn_rate * 0.017453292f * 0.020000001f, tyhrranoid_foot_turn_acceleration * 0.017453292f * 0.00040000002f, tyhrranoid_foot_turn_deceleration * 0.017453292f * 0.00040000002f);
        if (*(s32 *)(pvars + 0x384) != -1) {
            path = path_table[*(s32 *)(pvars + 0x384)];
            *(s16 *)(pvars + 0x218) = 0;
            *(u8 **)(pvars + 0x214) = path;
            *(s16 *)(pvars + 0x21A) = *(u16 *)path - 1;
            *(u128_t *)(moby + 0x10) = *(u128_t *)(path + 0x10);
            *(f32 *)(moby + 0x18) = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
            tyhrranoid_start_move_seq2(moby);
            moby_set_state(moby, 5, -1);
        } else {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
            moby_set_state(moby, 4, -1);
        }
    }
}
/* localdecomp:end func_L13_003AE698 */
