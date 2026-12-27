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
    st->reaction.start_animation = 8;
    st->reaction.unk_16 = 8;
    st->reaction.repel = 0.15000001f;
    st->reaction.finish_frame = 0xFF;
    st->reaction.probe_range = 0.5f;
    st->reaction.probe_offset = 0.5f;
    st->reaction.unk_77 = 1;
    st->reaction.unk_78 = 0;
    st->reaction.unk_79 = 0;
    st->reaction.unk_7A = 0;
    st->position_z = a0->position.z;
    a0->scale = a0->pclass->scale * 1.25f;
    st->unk_70 = 2.6f;
    st->unk_74 = 0.5f;
    st->unk_78 = 0.5f;
    st->unk_7C = 1.0f;
    st->unk_80 = 0.7853982f;
    st->unk_A0 = 0.34906584f;
    st->unk_9C = 0.00272222236f;
    walker_set_params(a0, 0.0111111114f, 0.100000009f, 0.00698131742f, 0.209439531f);
    st->damage.unk_28 = 0x14;
    st->damage.unk_2A = 0xE;
    if (st->damage.max_health == 0) {
        st->damage.max_health = 0x14;
        st->damage.health = 20.0f;
    }
    st->damage.unk_09 = 1;
    st->damage.life_state = 1;
    st->damage.unk_34 = 0;
    st->damage.unk_0F = 0;
    st->damage.aim_height = 2.0f;
    moby_set_state(a0, 1, 0);
    if (st->unk_300 != -1 || st->unk_318 != -1) {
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
    if (st->unk_300 != -1) {
        m = moby_table_base_aquatos_sewers_us_l28;
        m += st->unk_300 << 8;
        moby_killed_us(m, 0, 3);
        moby_remove_us(m);
    }
    if (st->unk_318 != -1) {
        m = moby_table_base_aquatos_sewers_us_l28;
        m += st->unk_318 << 8;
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
