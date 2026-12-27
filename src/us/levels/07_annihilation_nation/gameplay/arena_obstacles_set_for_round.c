#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `arena_obstacles_set_for_round` in
 * src/levels/07_annihilation_nation/gameplay/arena_items_dispense.c; retail voice calls use 120,
 * not PAL's 100.
 */
/* localdecomp:start func_L07_00331CB8 */
typedef struct {
    /* 0x00 */ u8 pad[4];
    /* 0x04 */ u8 *rows;
    /* 0x08 */ u8 gap[8];
} ArenaChallengeObstacleRounds;
extern ArenaChallengeObstacleRounds D_L07_002B0D40[];
extern u8 arena_obstacle_layouts_us;
__asm__(".extern D_L07_001DCEF8, 1");
extern u16 *annihilation_group_members_us[];
extern s32 annihilation_last_group_id_us;
extern u8 *annihilation_moby_base_us;
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern void sound_stream_queue_add(u8, void *, s32, s32);
extern u8 *arena_obstacle_block(u8 *);
/* Sets the wanted state of the three obstacle groups from the layout in the round's record. When
   a later round changes a group, the announcer may mention it (one line per round, half the
   time). */
void arena_obstacles_set_for_round_us(struct Moby *self) {
    ArenaObstacleRoundVars *v = self->pvar;
    u8 *row = D_L07_002B0D40[v->mode].rows + v->index * 12;
    u8 *values = &arena_obstacle_layouts_us + row[1] * 3;
    s32 said = 0;
    s32 i;
    for (i = 0; i < 3; i++) {
        u16 *p;
        if (v->index && values[i] != 1) {
            u8 *previous = &arena_obstacle_layouts_us + (D_L07_002B0D40[v->mode].rows + v->index * 12)[-11] * 3;
            if (values[i] != previous[i] && !said && rand_below_us(2)) {
                switch (i) {
                    case 0:
                        if (values[0] == 2)
                            sound_stream_queue_add(rand_int_us(35,36), self, 0,120);
                        else
                            sound_stream_queue_add(rand_int_us(29,30), self, 0,120);
                        break;
                    case 1:
                        sound_stream_queue_add(rand_int_us(31,32), self, 0,120);
                        break;
                    case 2:
                        sound_stream_queue_add(rand_int_us(33,34), self, 0,120);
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
            r = arena_obstacle_block(obj);
            r[8] = values[i];
        }
    }
}
/* localdecomp:end func_L07_00331CB8 */
