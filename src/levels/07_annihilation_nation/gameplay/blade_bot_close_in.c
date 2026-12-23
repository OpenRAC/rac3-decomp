#include "common.h"

typedef struct {
    f32 f0;
    s32 f4;
} S_003CD938;

/* declared by functions of L07_003CC2B0.c, which this file was cut from */
void func_L07_003CD2E8(void *, s32);

/* localdecomp:start func_L07_003CD6A8 */
extern S_003CD938 D_L07_001DE6F4_sdata[] __attribute__((section(".sdata")));
void func_L07_003CD610(void *);
f32 func_L07_003CE2F8(void *);
s32 func_L07_003CE858(void *);
s32 func_L07_003CEA38(void *);
void func_L07_003CD2E8(void *, s32);

/* Circles toward the target and, once within the chosen attack's range, joins the group's queue
   and attacks when first. A positive margin starts the attack directly and makes the robot
   switch to state 9 if the target gets that much farther out; otherwise it goes through state 11
   first. */
void func_L07_003CD6A8(void *moby, f32 margin) {
    void *vars = *(void **)((u8 *)moby + 0x68);
    f32 distance;

    func_L07_003CD610(moby);
    distance = func_L07_003CE2F8(moby);
    if (0.0f < margin) {
        if (distance < D_L07_001DE6F4_sdata[*(u8 *)((u8 *)vars + 0x404)].f0) {
            if (*(s32 *)((u8 *)vars + 0x418) == -1) {
                *(s32 *)((u8 *)vars + 0x418) = func_L07_003CE858(moby);
            }
            if (func_L07_003CEA38(moby)) {
                func_L07_003CD2E8(moby, *(u8 *)((u8 *)vars + 0x404) + 0xC);
            }
        } else if (margin + D_L07_001DE6F4_sdata[*(u8 *)((u8 *)vars + 0x404)].f0 < distance) {
            func_L07_003CD2E8(moby, 9);
        }
    } else {
        if (distance < D_L07_001DE6F4_sdata[*(u8 *)((u8 *)vars + 0x404)].f0) {
            if (*(s32 *)((u8 *)vars + 0x418) == -1) {
                *(s32 *)((u8 *)vars + 0x418) = func_L07_003CE858(moby);
            }
            if (func_L07_003CEA38(moby)) {
                func_L07_003CD2E8(moby, 0xB);
            }
        }
    }
}
/* localdecomp:end func_L07_003CD6A8 */
