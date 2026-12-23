#include "common.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L34_00351B58 (src/levels/34_vidcomic_3/L34_003515A0.c): 0.0288 -> 0.02; 0.432 -> 0.3 */
/* localdecomp:start func_L34_00350E38 */
extern s32 damage_queue_get(void *, s32, s32);
extern void func_003A4F28(s32);
extern void vidcomic_gunship_explode(void *);
extern void func_003C2880(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern u8 sound_slots_base_us[];

/* Updates a moby: when `damage_queue_get` reports a hit it stops its sound, calls `vidcomic_gunship_explode`
 * and func_003C2880; otherwise drives its joint layer with joint_layer_drive. */
void vidcomic_gunship_upkeep_us(u8 *a0) {
    u8 *s1 = *(u8 **)(a0 + 0x68);
    s32 idx;

    if (damage_queue_get(a0, 0x10000, 0) != 0) {
        idx = *(s32 *)(s1 + 0x18C);
        if (idx != -1) {
            u8 *e = sound_slots_base_us + (idx << 7);
            if (*(u8 **)(e + 0xDC) == a0 && e[0xD0] != 0) {
                func_003A4F28(idx);
            }
        }
        *(s32 *)(s1 + 0x18C) = -1;
        vidcomic_gunship_explode(a0);
        func_003C2880(a0);
    } else {
        joint_layer_drive(a0, s1, 3, 0.0199999996f, 0.300000012f);
    }
}
/* localdecomp:end func_L34_00350E38 */
