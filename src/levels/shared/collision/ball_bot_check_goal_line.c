#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L40_003ED820 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003ED820;
extern u8 *coll_hit_moby[];
extern f32 vec_distance(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);

/* ball_bot_check_goal_line: if the Ball Bot has a clear line to its goal (pVar +0x270; under 30 away), or is chasing the visible target (+0x230), makes the goal its next and following waypoints (+0x260, +0x280).
 * @param moby the Ball Bot */
void ball_bot_check_goal_line(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    V_003ED820 a;
    V_003ED820 b;

    a = *(V_003ED820 *)(moby + 0x10);
    b = *(V_003ED820 *)(vars + 0x270);
    a.z += *(f32 *)(vars + 0x78);
    b.z += *(f32 *)(vars + 0x78);
    if (vec_distance(&a, &b) < 30.0f && coll_line(&a, &b, 0x10, moby, 0) == 0) {
        *(u128_t *)(vars + 0x260) = *(u128_t *)(vars + 0x270);
        *(u128_t *)(vars + 0x280) = *(u128_t *)(vars + 0x270);
        return;
    }
    if (coll_hit_moby[0] != 0 && coll_hit_moby[0] == *(u8 **)(vars + 0x230)) {
        *(u128_t *)(vars + 0x260) = *(u128_t *)(vars + 0x270);
        *(u128_t *)(vars + 0x280) = *(u128_t *)(vars + 0x270);
    }
}
/* localdecomp:end func_L40_003ED820 */

/* localdecomp:start func_L40_003ED8F8 */
extern s32 mp_local_player_index_l40;
extern s32 mp_last_local_player_index;
extern void message_show(s32, s32, s32);

/* local_player_message_show: shows the on-screen message text 2250 (2244 when alternate is set) when the player at moby +0x90 (its local index is at +0x24C9) is the
 * one at `mp_local_player_index_l40`; skips it otherwise. The 4-frame message line is the local index when `mp_last_local_player_index` is set.
 * @return 0 */
s32 local_player_message_show(u8 *moby, s32 alternate) {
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
        if (local_index != mp_local_player_index_l40) {
            return 0;
        }
        if (mp_last_local_player_index == 0) {
            message_show(text_id, 4, 0);
        } else {
            message_show(text_id, 4, local_index);
        }
    }
    return 0;
}
/* localdecomp:end func_L40_003ED8F8 */
