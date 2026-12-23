#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00656DB0 */
typedef struct {
    u8 p0[0xA0];
    u8 position[0x1A14 - 0xA0];
    u8 is_local;
    u8 p1A15[0x24C9 - 0x1A15];
    u8 b24C9;
    u8 p24CA[0x2548 - 0x24CA];
    s32 team;
} CrouchStatHero;
typedef struct {
    u8 p0[0x200];
    s32 w200;
    s32 w204;
    s32 w208;
} CrouchStatCounters;
extern CrouchStatHero *mp_player_objects[2];
__asm__(".extern D_L39_0024CE20, 16");
extern CrouchStatCounters mp_score_table;
extern f32 vec_distance_squared(void *, void *);

/* Run when a multiplayer hero crouches, against every other player. For opponents it bumps one
   counter when the other one is the local player in slot 0 and within 2.25 units, else another
   when this hero is that player and within 1.5 units; a third counts the second case with a
   teammate within 2.5 units. Probably statistics for crouching next to opponents. */
void hero_count_crouch_near_players_mp(CrouchStatHero *ratchet) {
    s32 i;
    s32 teammates_near = 0;
    s32 near_opponent = 0;
    for (i = 0; i < 8; i++) {
        CrouchStatHero *other = mp_player_objects[i];
        f32 dist_sq;
        if (other == 0) {
            continue;
        }
        if (other != ratchet) {
            dist_sq = vec_distance_squared(&ratchet->position[0], &other->position[0]);
            if (mp_player_objects[i]->team != ratchet->team) {
                if (other->is_local != 0 && other->b24C9 == 0 && dist_sq < 5.0625f) {
                    mp_score_table.w204++;
                } else if (ratchet->is_local != 0 && ratchet->b24C9 == 0 && dist_sq < 2.25f) {
                    mp_score_table.w200++;
                    near_opponent = 1;
                }
            } else if (dist_sq < 6.25f) {
                teammates_near++;
            }
        }
    }
    if (near_opponent != 0 && teammates_near > 0) {
        mp_score_table.w208++;
    }
}
/* localdecomp:end func_L39_00656DB0 */
