#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L03_00395788 */

extern u8 story_flag_08_us[];
extern u8 *moby_array_us;
extern u8 *map_path_table_phoenix_us[];
__asm__(".extern D_L03_001DFA1C, 16");

extern void moby_remove_us(void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void patroller_set_anim(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} PatrollerInit2Data;


/* Per-step update of a path-following moby: removes it and its partner when the level flag at
 * `story_flag_08_us` does not match its mode, else picks up its path from a table, sets its tuning floats
 * and state 2, or falls back to state 1. */
void patroller_init_us(struct Moby *self) {
    struct PatrollerVars *s = self->pvar;
    PatrollerInit2Data *e;
    s32 id;

    if (story_flag_08_us[0] == 0) {
        if (s->unk_17C == 1) {
            moby_remove_us(self);
            moby_remove_us(moby_array_us + (s->moby_index << 8));
            return;
        }
    } else {
        if (s->unk_17C == 2) {
            moby_remove_us(self);
            moby_remove_us(moby_array_us + (s->moby_index << 8));
            return;
        }
    }
    id = s->path_index;
    if (id != -1) {
        e = map_path_table_phoenix_us[id];
        if (*(s32 *)e >= 2) {
            s->unk_170 = 0;
            s->unk_15E = 1;
            s->unk_15C = 1;
            *(vu0_q *)&self->position = e->unk_10;
            self->position.z = raycast_down_height_us(&self->position, 0, 0, 0.5f);
            *(vu0_q *)&s->unk_120 = ((vu0_q *)e)[s->unk_15C + 1];
            s->walker.radius = 0.6f;
            s->walker.step_up = 1.0f;
            s->walker.clearance = 0.4f;
            s->walker.step_down = 1.0f;
            s->walker.accel = DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME;
            s->walker.max_slope = DEG_TO_RAD(85.0f);
            s->walker.turn_limit = DEG_TO_RAD(20.0f);
            s->walker.gravity = 0.0027222224f;
            s->walker.stop_distance = 0.01f;
            s->walker.max_speed = 0.041666668f;
            s->walker.max_turn_speed = DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME;
            s->walker.brake = DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME;
            patroller_set_anim(self, 2, 0, 0);
            moby_set_state(self, 2, -1);
        } else {
            moby_set_state(self, 1, -1);
        }
    } else {
        moby_set_state(self, 1, -1);
    }
}
/* localdecomp:end func_L03_00395788 */
