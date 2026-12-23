#include "common.h"

/* localdecomp:start func_L09_003C5DB0 */
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern u8 D_L09_001E2B80[];

/* Sets up the enemy data of a moby with 1 health and, when it is drawn and near the camera,
   probes the ground under it. */
void func_L09_003C5DB0(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    *(s8 *)((u8 *)pvars + 0x3E) = 3;
    *(f32 *)((u8 *)pvars + 0x30) = 1.0f;
    *(s16 *)((u8 *)pvars + 0x34) = 1;
    *(s32 *)((u8 *)pvars + 0x40) = 0;
    *(s8 *)((u8 *)pvars + 0x3F) = 0;
    *(s8 *)((u8 *)pvars + 0x64) = 0;
    if (*(u8 *)((u8 *)moby + 0x31) != 0) {
        if (func_L01_0040E548(D_L09_001E2B80, (u8 *)moby + 0x10) < 1024.0f) {
            func_L01_004472C0(moby);
            *(s8 *)((u8 *)moby + 0x6F) = 0x1E;
        }
    }
    *(s8 *)((u8 *)pvars + 0x58) = 0x28;
    *(s8 *)((u8 *)pvars + 0x5A) = 0x60;
}
/* localdecomp:end func_L09_003C5DB0 */
