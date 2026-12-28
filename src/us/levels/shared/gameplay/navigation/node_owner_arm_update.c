#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_43.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L43_0041D068 */
extern u8 *D_001DCCCC_sda_0041D068;
extern NodeOwnerTable *team_code_table_l43_us __attribute__((section(".data")));
extern void moby_set_state(void *, s32, s32);
extern f32 angle_add_us(f32, f32);


/* Update of a pivoting arm that shows who owns a node: pVar +0x0 is the node moby, +0x4 the team
   this arm stands for; the node's index (its pVar +0x2C) looks the owner up in the table
   `team_code_table`, and the arm tilts (rotation +0xF0, 0.1 degree a frame) to -25 degrees when
   its team owns the node and back to 0 otherwise. @param moby the arm */
void node_owner_arm_update_us(struct Moby *a0) {
    struct NodeOwnerArmVars *obj = a0->pvar;
    s32 i;
    s32 j;
    s32 k;
    f32 target;
    f32 cur;

    switch (a0->state) {
    case 0:
        a0->update_dist = 0xFF;
        if (obj->unk_08 != 0) {
            a0->rotation.x = -DEG_TO_RAD(25.0f);
        }
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        i = obj->unk_00;
        if (i < 0) {
            break;
        }
        j = ((NodeOwnerArmUpdateSda *)(((NodeOwnerArmUpdateSdaView2 *)(D_001DCCCC_sda_0041D068 + (i << 8)))->unk_68))->unk_2C;
        if (j < 0) {
            break;
        }
        k = team_code_table_l43_us->a[j];
        target = 0.0f;
        if (obj->unk_04 == k) {
            target = -DEG_TO_RAD(25.0f);
        }
        if (k == -1) {
            break;
        }
        cur = a0->rotation.x;
        if (cur == target) {
            break;
        }
        if (cur < target) {
            a0->rotation.x = angle_add_us(cur, DEG_TO_RAD(5.0f) * NTSC_FRAME_TIME);
        } else {
            a0->rotation.x = angle_add_us(cur, -(DEG_TO_RAD(5.0f) * NTSC_FRAME_TIME));
        }
        if (a0->rotation.x > 0.0f) {
            a0->rotation.x = 0.0f;
        }
        if (a0->rotation.x < -DEG_TO_RAD(25.0f)) {
            a0->rotation.x = -DEG_TO_RAD(25.0f);
        }
        break;
    }
}
/* localdecomp:end func_L43_0041D068 */
