#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L24_003552F8 (src/levels/24_insomniac_museum/L24_003552F8.c): 26 -> 31 */
/* localdecomp:start func_L24_003542C0 */
extern s32 func_0038CAD0(void *);
extern s32 func_0038CB00(void *);
extern void damage_queue_add_unpushed(u8 *, u8 *, s32, u8 *, f32);
extern void joint_layer_target_scale_by_flag_us(u8 *, void *, s32, s32, f32);
extern void moby_ground_probe(void *);
extern f32 vec_distance_squared(void *, void *);
extern u8 D_L24_001E2200_003542C0[];

/* Per-frame update for a moby: ticks its counters and age, hits an attached object of class 0x1F4
 * when its timer passes 30, calls `joint_layer_target_scale_by_flag_us`, and removes itself when within 24 units of the
 * hero global. */
void walker_thrower_post_update_us(u8 *obj) {
    u8 *s = *(u8 **)(obj + 0x68);
    u8 *p;

    func_0038CAD0(s + 0x2D0);
    func_0038CB00(s + 0x2D4);
    if (*(u16 *)(obj + 0x96) <= 0xFFFE) {
        *(u16 *)(obj + 0x96) = *(u16 *)(obj + 0x96) + 1;
    }
    if (*(s32 *)(s + 0xF0) >= 0x1F) {
        p = *(u8 **)(s + 0xF4);
        if (p != 0) {
            if (*(s16 *)(p + 0xAA) == 0x1F4) {
                damage_queue_add_unpushed(p, obj, 0x10000, p + 0x10, 10.0f);
            }
        }
    }
    joint_layer_target_scale_by_flag_us(obj, s + 0x240, 2, 1, 2.5f);
    if (obj[0x31] != 0) {
        if (vec_distance_squared(D_L24_001E2200_003542C0, obj + 0x10) < 576.0f) {
            moby_ground_probe(obj);
            obj[0x6F] = 0x16;
        }
    }
}
/* localdecomp:end func_L24_003542C0 */
