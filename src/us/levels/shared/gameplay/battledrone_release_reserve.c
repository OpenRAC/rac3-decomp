#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L14_0035E470 */
extern s32 rand_below_us(s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* Initialises a walking enemy moby's state block: sets default speeds, angles and flags, calls
 * walker_set_params, then picks its starting state (1, 0xA or 0xC) from the preset fields; returns
 * 0. */
s32 battledrone_init_us(struct Moby *o) {
    struct BattledroneVars *st;
    s32 t;

    st = o->pvar;
    st->unk_2FC = 0x3C;
    st->unk_324 = rand_below_us(2);
    st->reaction.no_flinch = 1;
    st->walker.step_up = 1.0f;
    st->walker.step_down = 1.0f;
    st->reaction.state = 0xD;
    st->reaction.behavior = 3;
    st->reaction.probe_range = 0.5f;
    st->reaction.probe_offset = 0.5f;
    st->reaction.repel = 0.15f;
    st->walker.flags = 0x101;
    st->walker.radius = 0.9f;
    st->walker.clearance = 0.1f;
    st->walker.max_slope = DEG_TO_RAD(85.0f);
    st->walker.turn_limit = DEG_TO_RAD(20.0f);
    st->walker.gravity = 0.0024444444570690393f;
    walker_set_params(o, 0.004999999888241291f, 0.10000000894069672f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    st->damage.look_distance = 0x14;
    st->damage.look_height = 0xE;
    if (st->damage.max_health == 0) {
        st->damage.health = 1.0f;
        st->damage.max_health = 1;
    }
    t = st->unk_2E4;
    st->damage.aim_height = 1.0f;
    st->damage.life_state = 1;
    st->damage.hit_sound = 0;
    if (t >= 2) {
        st->unk_2E4 = t * 2;
    }
    if (o->cur_seq != 0) {
        moby_anim_blend_us(o, 0, 0, 0);
    }
    t = st->unk_2D0;
    if (t != 0) {
        if (t >= 2) {
            st->unk_2D0 = 1;
        } else if (t < 0) {
            st->unk_2D0 = 0;
        }
        moby_set_state(o, 1, 4);
        o->mode_flags = (o->mode_flags | 0x41) & 0xEFFF;
        o->collision = 0;
        moby_sounds_stop(o, 1);
    } else if (st->unk_320 != -1) {
        moby_set_state(o, 0xA, 6);
        o->mode_flags = (o->mode_flags | 0x41) & 0xEFFF;
        o->collision = 0;
        moby_sounds_stop(o, 1);
    } else {
        moby_set_state(o, 1, 0);
    }
    if (st->unk_328 != 0) {
        moby_set_state(o, 0xC, 7);
        o->mode_flags = (o->mode_flags | 0x41) & 0xEFFF;
        o->collision = 0;
        moby_sounds_stop(o, 1);
        o->mode_flags |= 2;
    }
    st->unk_330 = 0;
    return 0;
}
/* localdecomp:end func_L14_0035E470 */
