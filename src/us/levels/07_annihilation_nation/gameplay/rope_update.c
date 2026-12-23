#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L07_003DA1A8 */
void draw_callback2_add(void *, void *);
s32 moby_state_entered(void *);
void rope_simulate(void *);
void rope_hit_targets(void *);
extern s32 D_L07_001DE948_003DA1A8;
extern s32 rope_params_strike_us;
extern u8 rope_draw_callback_us[];

/* Per-frame update of a moby: in states 0 and 1 points its two data slots at a table when the
 * animation ends or after 0x15 frames, calls `rope_simulate`, adds draw_callback2_add, and
 * increments a saturating frame counter. */
void rope_update_us(void *arg0) {
    u16 temp_v1_2;
    u8 temp_v1;
    void *temp_s1;

    temp_v1 = *(u8 *)((u8 *)arg0 + 0x20);
    temp_s1 = *(void **)((u8 *)arg0 + 0x68);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (moby_state_entered(arg0) != 0) {
            *(void **)((u8 *)temp_s1 + 0x114) = &D_L07_001DE948_003DA1A8;
        }
        if ((u16) (*(u16 *)((u8 *)arg0 + 0x96)) >= 0x15U) {
            *(void **)((u8 *)temp_s1 + 0x110) = &D_L07_001DE948_003DA1A8;
        }
        break;
    case 1:
        if (moby_state_entered(arg0) != 0) {
            *(void **)((u8 *)temp_s1 + 0x114) = &rope_params_strike_us;
        }
        if ((u16) (*(u16 *)((u8 *)arg0 + 0x96)) >= 0x15U) {
            *(void **)((u8 *)temp_s1 + 0x110) = &rope_params_strike_us;
        }
        rope_hit_targets(arg0);
        break;
    }
    rope_simulate(arg0);
    draw_callback2_add(rope_draw_callback_us, arg0);
    temp_v1_2 = *(u16 *)((u8 *)arg0 + 0x96);
    if (temp_v1_2 <= 0xFFFEU) {
        *(u16 *)((u8 *)arg0 + 0x96) = (u16) (temp_v1_2 + 1);
    }
}
/* localdecomp:end func_L07_003DA1A8 */
