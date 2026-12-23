#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L04_00365438 (src/levels/shared/L04_00362CE0.c). */
#include "common.h"
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern u8 *shape_group_table_marcadia_us;
extern s32 func_0037E208(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern u8 *shape_group_table_marcadia_us;
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern u8 *shape_group_table_marcadia_us;
extern void alert_group_e81e0(s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern u8 *shape_group_table_marcadia_us;
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern u8 *shape_group_table_marcadia_us;
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern u8 *shape_group_table_marcadia_us;
extern u8 *shape_group_table_marcadia_us;
extern s32 moby_state_entered();
extern s32 func_0037E208(s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern void alert_group_e81e0(s32, s32);
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);


/* localdecomp:start func_L04_00364350 */
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern void tyhrranoid_three_eyed_volley_fire_us(u8 *, u8 *, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern s32 func_0037E1D8(s32);
__asm__(".extern D_L04_001DD728, 4");
extern f32 tyhrranoid_three_eyed_volley_shot_frames_us[] __attribute__((section(".sdata")));
extern u8 *shape_group_table_marcadia_us;

s32 tyhrranoid_three_eyed_volley(u8 *a0) {
    u8 *pv = *(u8 **)(a0 + 0x68);
    s32 i;
    u8 *row;
    if (moby_state_entered(a0) != 0) {
        if (a0[0x43] != 6) {
            func_003BE4F0(a0, 6, 0, (func_0037E208(4, 10)));
        }
        *(s32 *)(pv + 0x368) = -1;
        do { } while (0); /* an empty (compiled-out) macro */
    }
    for (i = *(s32 *)(pv + 0x368); i < 4; i++) {
        if (anim_frame_reached_us(a0, tyhrranoid_three_eyed_volley_shot_frames_us[i]) != 0 && a0[0x42] == 6) {
            *(s32 *)(pv + 0x368) = i;
            tyhrranoid_three_eyed_volley_fire_us(a0, pv, i, 4);
        }
    }
    if (a0[0x60] & 2) {
        if (a0[0x21] != 0xFF) {
            alert_group_e81e0(a0[0x21], 0);
        }
        if (*(s32 *)(pv + 0x38C) != -1 && (row = shape_group_table_marcadia_us + *(s32 *)(pv + 0x38C) * 0x30, *(s16 *)(row + 0x32) != 0)) {
            moby_set_state(a0, 10, -1);
        }
        if (a0[0x95] == 4) {
            moby_set_state(a0, 10, -1);
        }
        if (func_0037E1D8(3) != 0 || *(s32 *)(pv + 0x38C) == -1) {
            moby_set_state(a0, 0x11, -1);
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00364350 */
