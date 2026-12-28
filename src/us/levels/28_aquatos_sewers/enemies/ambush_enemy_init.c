#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos_sewers.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L28_00392800 */
__asm__(".extern D_L28_001DEC9C, 4");
extern u8 *moby_table_base_aquatos_sewers_us_l28;
__asm__(".extern D_001D545C, 16");
extern s32 level_current_us;
typedef struct {
    /* 0x000 */ u8 pad[0x464];
    /* 0x464 */ u8 arr[1];
} T_392800;
extern T_392800 D_L28_00234A80_00392800;
extern u8 moby_kill_counts_us[];
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void moby_killed_us(u8 *, s32, s32);
extern void moby_remove_us(void *);
/* Sets up the enemy's pvars (reaction block, walker speeds, health) and starting state. If it has
   been killed before, removes its linked props and returns 1; otherwise remembers its home
   position and returns 0. */
s32 ambush_enemy_init_us(void *arg) {
    struct Moby *a0 = arg;
    struct AmbushEnemyVars *st = a0->pvar;
    u8 *m;
    u16 h;
    s32 v;
    st->reaction.state = 0xB;
    st->reaction.behavior = 2;
    st->reaction.light_hit_sequence = 8;
    st->reaction.death_sequence = 8;
    st->reaction.repel = 0.15000001f;
    st->reaction.finish_frame = 0xFF;
    st->reaction.probe_range = 0.5f;
    st->reaction.probe_offset = 0.5f;
    st->reaction.no_flinch = 1;
    st->reaction.light_hit_key = 0;
    st->reaction.heavy_hit_key = 0;
    st->reaction.death_key = 0;
    st->position_z = a0->position.z;
    a0->scale = a0->pclass->scale * 1.25f;
    st->walker.radius = 2.6f;
    st->walker.clearance = 0.5f;
    st->walker.step_up = 0.5f;
    st->walker.step_down = 1.0f;
    st->walker.max_slope = DEG_TO_RAD(45.0f);
    st->walker.turn_limit = DEG_TO_RAD(20.0f);
    st->walker.gravity = 0.00272222236f;
    walker_set_params(a0, 0.0111111114f, 0.100000009f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    st->damage.look_distance = 0x14;
    st->damage.look_height = 0xE;
    if (st->damage.max_health == 0) {
        st->damage.max_health = 0x14;
        st->damage.health = 20.0f;
    }
    st->damage.hit_sound = 1;
    st->damage.life_state = 1;
    st->damage.riftable = 0;
    st->damage.suckable = 0;
    st->damage.aim_height = 2.0f;
    moby_set_state(a0, 1, 0);
    if (st->moby_index != -1 || st->moby_index2 != -1) {
        moby_set_state(a0, 0xC, 3);
        a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
        a0->collision = 0;
        moby_sounds_stop(a0, 1);
    }
    if (st->unk_330 != 0) {
        moby_set_state(a0, 0xC, 4);
        a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
        a0->collision = 0;
        moby_sounds_stop(a0, 1);
    }
    h = a0->uid;
    if (D_L28_00234A80_00392800.arr[(s16)h] == 0) {
        v = moby_kill_counts_us[((s16)h >> 1) + (level_current_us << 10)];
        if ((((h & 1) ? v >> 4 : v) & 7) == 0) goto zero;
    }
    if (st->moby_index != -1) {
        m = moby_table_base_aquatos_sewers_us_l28;
        m += st->moby_index << 8;
        moby_killed_us(m, 0, 3);
        moby_remove_us(m);
    }
    if (st->moby_index2 != -1) {
        m = moby_table_base_aquatos_sewers_us_l28;
        m += st->moby_index2 << 8;
        moby_killed_us(m, 0, 3);
        moby_remove_us(m);
    }
    return 1;
zero:
    st->position = a0->position;
    st->unk_340 = 0;
    st->unk_344 = 0;
    return 0;
}
/* localdecomp:end func_L28_00392800 */
