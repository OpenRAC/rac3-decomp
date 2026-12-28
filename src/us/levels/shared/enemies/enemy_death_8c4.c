#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `two_post_enemy_init`. Constants changed from PAL to NTSC-U: 0.00392 ->
 * 0.00272222; 0.016 -> 0.0111111; 0.12 -> 0.1; 0.0100531 -> 0.00698132; 0.251327 -> 0.20944; 8 ->
 * 10.
 */
#include "vu0.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"
extern s32 two_post_enemy_init_us(struct Moby *);

/* localdecomp:start func_L08_003A1780 */
typedef struct {
    /* 0x000 */ u8 pad[0x464];
    /* 0x464 */ u8 spent[1];
} CheckpointSpentView;
extern CheckpointSpentView D_L08_00235280_003A1780;
extern u8 moby_kill_counts_us[];
extern s32 level_current_us;
extern u8 *D_L08_001DF21C_003A1780;
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void moby_killed_us(u8 *, s32, s32);
extern void moby_remove_us(u8 *);

/* Sets up this enemy's damage record, walking limits and animation; one with a linked moby starts
   hidden. Returns 1 if it was already killed (after removing the linked mobys), else 0 after
   saving its starting position. */
s32 two_post_enemy_init_us(struct Moby *arg) {
    struct Moby *m = (struct Moby *)arg;
    TwoPostEnemyVars *p = (TwoPostEnemyVars *)m->pvar;
    s32 id;
    s32 b;

    p->reaction.state = 10;
    p->reaction.behavior = 2;
    p->reaction.light_hit_sequence = 7;
    p->reaction.death_sequence = 7;
    p->reaction.repel = 0.15f;
    p->reaction.no_flinch = 1;
    p->reaction.finish_frame = 0xFF;
    p->reaction.probe_range = 0.5f;
    p->reaction.probe_offset = 0.5f;
    p->reaction.light_hit_key = 0;
    p->reaction.heavy_hit_key = 0;
    p->reaction.death_key = 0;
    p->reaction.unk_B8 = 1;
    m->scale = m->pclass->scale * 1.25f;
    p->walker.radius = 2.6f;
    p->walker.clearance = 0.5f;
    p->walker.step_up = 0.5f;
    p->walker.step_down = 1.0f;
    p->walker.max_slope = DEG_TO_RAD(45.0f);
    p->walker.turn_limit = DEG_TO_RAD(20.0f);
    p->walker.gravity = 0.00272222236f;
    walker_set_params(m, 0.0111111114f, 0.100000009f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    p->damage.look_distance = 0x14;
    p->damage.look_height = 0xE;
    if (p->damage.max_health == 0) {
        p->damage.max_health = 20;
        p->damage.health = 20.0f;
    }
    p->damage.aim_height = 2.0f;
    p->damage.hit_sound = 1;
    p->damage.suckable = 0;
    p->damage.riftable = 0;
    p->damage.life_state = 1;
    moby_set_state(m, 1, 0);
    if (m->cur_seq != 1) moby_anim_blend_us(m, 1, 0, 10);
    if (p->moby_index != -1 || p->moby_index2 != -1) {
        moby_set_state(m, 11, 3);
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
    }
    id = m->uid;
    if (D_L08_00235280_003A1780.spent[(s16)id] || (b = moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)], (id & 1) ? (b >> 4) & 7 : b & 7)) {
        if (p->moby_index != -1) {
            u8 *o = D_L08_001DF21C_003A1780 + (p->moby_index << 8);
            moby_killed_us(o, 0, 3);
            moby_remove_us(o);
        }
        if (p->moby_index2 != -1) {
            u8 *o = D_L08_001DF21C_003A1780 + (p->moby_index2 << 8);
            moby_killed_us(o, 0, 3);
            moby_remove_us(o);
        }
        return 1;
    }
    p->pos = m->position;
    p->unk_320 = 0;
    p->unk_324 = 0;
    return 0;
}
/* localdecomp:end func_L08_003A1780 */
