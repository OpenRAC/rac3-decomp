#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L40_003ED820 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003ED820;
extern u8 *D_L40_0025B998[];
extern f32 func_0038CF00(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

/* ball_bot_check_goal_line: if the Ball Bot has a clear line to its goal (pVar +0x270; under 30 away), or is chasing the visible target (+0x230), makes the goal its next and following waypoints (+0x260, +0x280).
 * @param moby the Ball Bot */
void func_L40_003ED820(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    V_003ED820 a;
    V_003ED820 b;

    a = *(V_003ED820 *)(moby + 0x10);
    b = *(V_003ED820 *)(vars + 0x270);
    a.z += *(f32 *)(vars + 0x78);
    b.z += *(f32 *)(vars + 0x78);
    if (func_0038CF00(&a, &b) < 30.0f && func_003D3CB0(&a, &b, 0x10, moby, 0) == 0) {
        *(u128_t *)(vars + 0x260) = *(u128_t *)(vars + 0x270);
        *(u128_t *)(vars + 0x280) = *(u128_t *)(vars + 0x270);
        return;
    }
    if (D_L40_0025B998[0] != 0 && D_L40_0025B998[0] == *(u8 **)(vars + 0x230)) {
        *(u128_t *)(vars + 0x260) = *(u128_t *)(vars + 0x270);
        *(u128_t *)(vars + 0x280) = *(u128_t *)(vars + 0x270);
    }
}
/* localdecomp:end func_L40_003ED820 */

/* localdecomp:start func_L40_003ED8F8 */
extern s32 D_L40_00241118;
extern s32 D_L40_00242914;
extern void func_L01_00451F60(s32, s32, s32);

/* local_player_message_show: shows the on-screen message text 2250 (2244 when alternate is set) when the player at moby +0x90 (its local index is at +0x24C9) is the
 * one at D_L40_00241118; skips it otherwise. The 4-frame message line is the local index when D_L40_00242914 is set.
 * @return 0 */
s32 func_L40_003ED8F8(u8 *moby, s32 alternate) {
    s32 text_id;
    u8 *player;
    s32 local_index;

    player = *(u8 **)(moby + 144);
    text_id = 2250;
    if (alternate != 0) {
        text_id = 2244;
    }
    if (player != 0) {
        local_index = player[9417];
        if (local_index != D_L40_00241118) {
            return 0;
        }
        if (D_L40_00242914 == 0) {
            func_L01_00451F60(text_id, 4, 0);
        } else {
            func_L01_00451F60(text_id, 4, local_index);
        }
    }
    return 0;
}
/* localdecomp:end func_L40_003ED8F8 */
