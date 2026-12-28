#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

extern s32 splitter_large_init_us(void *);

/* localdecomp:start func_L08_0039A7F0 */
#include "vu0.h"
extern s32 level_current_us;
extern f32 rand_angle_us(void);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);

/* Initializes the large splitting enemy's pvars. It starts hidden when it waits for another moby,
   or sunk into the ground when flagged to emerge (pvars +0x314). Always returns 0. */
s32 splitter_large_init_us(void *arg) {
    struct Moby *m = arg;
    SplitterLargeUpkeepSplitterLargeVars *p = m->pvar;
    f32 h;
    f32 z;

    p->position = m->position;
    p->angle = rand_angle_us();
    p->reaction.state = 8;
    p->reaction.behavior = 3;
    p->reaction.repel = 0.15f;
    p->reaction.probe_range = 0.5f;
    p->reaction.finish_frame = 0xFF;
    p->reaction.probe_offset = 0.5f;
    p->reaction.no_flinch = 1;
    p->reaction.light_hit_key = 0;
    p->reaction.heavy_hit_key = 0;
    p->reaction.death_key = 0;
    p->reaction.ground_snap = 1.0f;
    p->walker.radius = 0.5f;
    p->walker.clearance = 0.25f;
    p->walker.step_up = 1.0f;
    p->walker.step_down = 1.25f;
    p->walker.max_slope = DEG_TO_RAD(95.0f);
    p->walker.turn_limit = DEG_TO_RAD(20.0f);
    p->walker.gravity = 0.0027222223579883575f;
    walker_set_params(m, 0.004444444552063942f, 0.06666667014360428f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    p->damage.look_distance = 0x14;
    p->damage.look_height = 0xE;
    if (p->damage.max_health == 0) {
        p->damage.max_health = 1;
        p->damage.health = 1.0f;
    }
    p->damage.aim_height = 1.0f;
    p->damage.hit_sound = 1;
    p->damage.life_state = 1;
    p->damage.suckable = 0;
    moby_set_state(m, 1, 0);
    if (m->cur_seq != 3) moby_anim_blend_us(m, 3, 0, 0);
    if ((p->unk_300 != -1 || p->unk_308 != -1) && level_current_us != 8) {
        moby_set_state(m, 9, 4);
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
    }
    if (p->unk_314 != 0) {
        h = raycast_down_height_us(&m->position, 0, 0, 0.5f);
        z = m->position.z;
        if (z - h > 3.0f) h = z;
        m->position.z = h - 1.0f;
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
    }
    return 0;
}
/* localdecomp:end func_L08_0039A7F0 */
