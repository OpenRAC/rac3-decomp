#include "common.h"
#include "names/levels/data_43.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L43_0041D990 */
extern u8 *D_001DCCCC_sda;
extern NodeOwnerTable *team_code_table __attribute__((section(".data")));
extern void moby_set_state(void *, s32, s32);
extern f32 angle_add(f32, f32);


/*
 * Update of a pivoting arm that shows who owns a node: pVar +0x0 is the node moby, +0x4 the team
 * this arm stands for; the node's index (its pVar +0x2C) looks the owner up in the table
 * `team_code_table`, and the arm tilts (rotation +0xF0, 0.1 degree a frame) to -25 degrees when
 * its team owns the node and back to 0 otherwise.
 * @param moby the arm.
 */
void node_owner_arm_update(struct Moby *moby) {
    struct NodeOwnerArmVars *vars = moby->pvar;
    s32 i;
    s32 j;
    s32 k;
    f32 target;
    f32 cur;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        if (vars->unk_08 != 0) {
            moby->rotation.x = -0.43633232f;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        i = vars->unk_00;
        if (i < 0) {
            break;
        }
        j = ((NodeOwnerArmUpdateSda *)(((NodeOwnerArmUpdateSdaView2 *)(D_001DCCCC_sda + (i << 8)))->unk_68))->unk_2C;
        if (j < 0) {
            break;
        }
        k = team_code_table->a[j];
        target = 0.0f;
        if (vars->unk_04 == k) {
            target = -0.43633232f;
        }
        if (k == -1) {
            break;
        }
        cur = moby->rotation.x;
        if (cur == target) {
            break;
        }
        if (cur < target) {
            moby->rotation.x = angle_add(cur, 0.0017453294f);
        } else {
            moby->rotation.x = angle_add(cur, -0.0017453294f);
        }
        if (moby->rotation.x > 0.0f) {
            moby->rotation.x = 0.0f;
        }
        if (moby->rotation.x < -0.43633232f) {
            moby->rotation.x = -0.43633232f;
        }
        break;
    }
}
/* localdecomp:end func_L43_0041D990 */
