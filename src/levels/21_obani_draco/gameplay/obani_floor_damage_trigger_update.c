#include "common.h"

/* localdecomp:start func_L21_003B0E90 */
extern u8 D_001A4BE0[];
extern u8 D_001D66B0;
void func_L01_00446A70(s32, s32, s32, s32, s32, f32);

/* Update of an invisible hazard: hides itself on the first frame, and while the hero's +0x35C
   points at it and the hero's +0x360 is set (probably standing on it) queues damage to the hero. */
void func_L21_003B0E90(void *moby) {
    u8 *hero;
    s32 damage_flag = 1;

    if (*(u8 *)((u8 *)moby + 0x20) == 0) {
        *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) | 0x41);
        *(u8 *)((u8 *)moby + 0x20) = 1;
    }
    hero = D_001A4BE0;
    if (*(void **)(hero + 0x35C) == moby) {
        if (*(s32 *)(hero + 0x360) != 0) {
            func_L01_00446A70(*(s32 *)(hero + 0x25C0), (s32) moby, damage_flag, (s32) (hero + 0x80), (s32) &D_001D66B0, 1.0f);
        }
    }
}
/* localdecomp:end func_L21_003B0E90 */
