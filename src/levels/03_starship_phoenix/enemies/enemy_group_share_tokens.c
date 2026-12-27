#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"


/* declared by functions of L03_0032CED0.c, which this file was cut from */
extern s32 enemy_group_share_tokens(struct Moby *p, s32 i);

/* localdecomp:start func_L03_0032D348 */
typedef struct S_0032D348 {
    char pad[0xA8];
    s32 idx[3];
    s32 cnt[16];
} S_0032D348;
extern u16 *moby_group_member_lists[];
extern u8 *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
extern s32 moby_group_last_index;
extern char hero_position_phoenix[];
void *challenge_enemy_record();
f32 vec_distance_xy();
void enemy_group_token_give_back(void *arg0, void *arg1);
s32 enemy_l03_group_token_take(void *arg0, u8 *arg1);

/* Hands attack tokens of one enemy group to the member nearest the hero, taking the token from
   the farthest holder when none is free. Returns 1 if the group has a member in moby state 4 or
   higher. */
s32 enemy_group_share_tokens(struct Moby *controller, s32 group) {
    S_0032D348 *vars = controller->pvar;
    s32 none_free = vars->cnt[group] < 1;
    s32 any_left = 0;
    u8 *farthest_holder = 0, *nearest = 0;
    f32 farthest_distance = -1.0f, nearest_distance = 10000000.0f;
    u16 *member = moby_group_member_lists[vars->idx[group]];
    while ((vars->idx[group] & 0xFF) != 0xFF && moby_group_last_index >= vars->idx[group] && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_group_member_lists[vars->idx[group]])) {
        u8 *member_moby = moby_array + ((*member & 0x7FFF) << 8);
        ChallengeEnemyRecord *block;
        f32 distance;
        if (member_moby == 0) break;
        if (member_moby[0x20] >= 4) {
            block = challenge_enemy_record(member_moby);
            if (block->type == group) {
                any_left = 1;
                if (block->token_state != 3) {
                    distance = vec_distance_xy(member_moby + 0x10, hero_position_phoenix);
                    if (distance < nearest_distance) { nearest = member_moby; nearest_distance = distance; }
                    if (none_free && block->token_state == any_left && farthest_distance < distance) { farthest_holder = member_moby; farthest_distance = distance; }
                }
            }
        }
        member++;
    }
    if (nearest != 0) {
        ChallengeEnemyRecord *block = challenge_enemy_record(nearest);
        if (block->token_state != 1) {
            if (farthest_holder != 0) enemy_group_token_give_back(controller, farthest_holder);
            enemy_l03_group_token_take(controller, nearest);
        }
    }
    return any_left;
}
/* localdecomp:end func_L03_0032D348 */
