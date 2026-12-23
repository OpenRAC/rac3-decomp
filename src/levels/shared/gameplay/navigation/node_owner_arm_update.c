#include "common.h"

/* localdecomp:start func_L43_0041D990 */
extern u8 *D_001DCCCC_sda;
typedef struct { u8 pad[0xA8]; s32 a[1]; } T_0041D990;
extern T_0041D990 *D_L43_0034F32C __attribute__((section(".data")));
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_0038DAB8(f32, f32);

/* node_owner_arm_update: update of a pivoting arm that shows who owns a node: pVar +0x0 is the node moby, +0x4 the team this arm stands for; the node's index (its pVar +0x2C) looks the owner up in the table D_L43_0034F32C,
 * and the arm tilts (rotation +0xF0, 0.1 degree a frame) to -25 degrees when its team owns the node and back to 0 otherwise.
 * @param moby the arm */
void func_L43_0041D990(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 i;
    s32 j;
    s32 k;
    f32 target;
    f32 cur;

    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        *(u8 *)(moby + 0x30) = 0xFF;
        if (*(s32 *)(vars + 8) != 0) {
            *(f32 *)(moby + 0xF0) = -0.43633232f;
        }
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        i = *(s32 *)vars;
        if (i < 0) {
            break;
        }
        j = *(s32 *)(*(u8 **)(D_001DCCCC_sda + (i << 8) + 0x68) + 0x2C);
        if (j < 0) {
            break;
        }
        k = D_L43_0034F32C->a[j];
        target = 0.0f;
        if (*(s32 *)(vars + 4) == k) {
            target = -0.43633232f;
        }
        if (k == -1) {
            break;
        }
        cur = *(f32 *)(moby + 0xF0);
        if (cur == target) {
            break;
        }
        if (cur < target) {
            *(f32 *)(moby + 0xF0) = func_0038DAB8(cur, 0.0017453294f);
        } else {
            *(f32 *)(moby + 0xF0) = func_0038DAB8(cur, -0.0017453294f);
        }
        if (*(f32 *)(moby + 0xF0) > 0.0f) {
            *(f32 *)(moby + 0xF0) = 0.0f;
        }
        if (*(f32 *)(moby + 0xF0) < -0.43633232f) {
            *(f32 *)(moby + 0xF0) = -0.43633232f;
        }
        break;
    }
}
/* localdecomp:end func_L43_0041D990 */
