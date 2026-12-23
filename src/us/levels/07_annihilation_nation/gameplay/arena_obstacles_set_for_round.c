#include "common.h"
#include "names/us/levels/level_07.h"

/* NTSC-U counterpart of func_L07_003323F8; retail voice calls use 120, not PAL's 100. */
/* localdecomp:start func_L07_00331CB8 */
typedef struct { u8 pad[4]; u8 *rows; u8 gap[8]; } ArenaChallengeObstacleRounds;
typedef struct { u8 pad[0x44]; s32 groups[3]; u8 gap[0x4E]; u8 mode, index; } ArenaObstacleRoundVars;
extern ArenaChallengeObstacleRounds D_L07_002B0D40[];
extern u8 arena_obstacle_layouts_us;
__asm__(".extern D_L07_001DCEF8, 1");
extern u16 *annihilation_group_members_us[];
extern s32 annihilation_last_group_id_us;
extern u8 *annihilation_moby_base_us;
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern void sound_stream_queue_add(u8, void *, s32, s32);
extern u8 *arena_obstacle_block(u8 *);
void arena_obstacles_set_for_round_us(u8 *self) {
    ArenaObstacleRoundVars *v = *(ArenaObstacleRoundVars **)(self + 0x68);
    u8 *row = D_L07_002B0D40[v->mode].rows + v->index * 12;
    u8 *values = &arena_obstacle_layouts_us + row[1] * 3;
    s32 said = 0;
    s32 i;
    for (i = 0; i < 3; i++) {
        u16 *p;
        if (v->index && values[i] != 1) {
            u8 *previous = &arena_obstacle_layouts_us + (D_L07_002B0D40[v->mode].rows + v->index * 12)[-11] * 3;
            if (values[i] != previous[i] && !said && func_0037E1D8(2)) {
                switch (i) {
                    case 0:
                        if (values[0] == 2)
                            sound_stream_queue_add(func_0037E208(35,36), self, 0,120);
                        else
                            sound_stream_queue_add(func_0037E208(29,30), self, 0,120);
                        break;
                    case 1:
                        sound_stream_queue_add(func_0037E208(31,32), self, 0,120);
                        break;
                    case 2:
                        sound_stream_queue_add(func_0037E208(33,34), self, 0,120);
                        break;
                }
                said = 1;
            }
        }
        for (p = annihilation_group_members_us[v->groups[i]];
             (v->groups[i] & 255) != 255 && v->groups[i] <= annihilation_last_group_id_us && p;
             p++) {
            u8 *obj;
            u8 *r;
            if (((s16 *)p)[-1] < 0 && p != annihilation_group_members_us[v->groups[i]]) break;
            obj = annihilation_moby_base_us + ((*p & 0x7FFF) << 8);
            if (!obj) break;
            r = (u8 *)arena_obstacle_block(obj);
            r[8] = values[i];
        }
    }
}
/* localdecomp:end func_L07_00331CB8 */
