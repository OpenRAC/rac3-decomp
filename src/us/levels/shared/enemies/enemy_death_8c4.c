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

    p->unk_170 = 10;
    p->unk_1A8 = 2;
    p->unk_171 = 7;
    p->unk_176 = 7;
    p->unk_19C = 0.15f;
    p->unk_1D7 = 1;
    p->unk_1DB = 0xFF;
    p->unk_190 = 0.5f;
    p->unk_194 = 0.5f;
    p->unk_1D8 = 0;
    p->unk_1D9 = 0;
    p->unk_1DA = 0;
    p->unk_218 = 1;
    m->scale = *(f32 *)&((struct Moby *)m->pclass)->pclass * 1.25f;
    p->unk_70 = 2.6f;
    p->unk_74 = 0.5f;
    p->unk_78 = 0.5f;
    p->unk_7C = 1.0f;
    p->unk_80 = 0.7853982f;
    p->unk_A0 = 0.34906584f;
    p->unk_9C = 0.00272222236f;
    walker_set_params(m, 0.0111111114f, 0.100000009f, 0.00698131742f, 0.209439531f);
    p->unk_58 = 0x14;
    p->unk_5A = 0xE;
    if (p->unk_34 == 0) {
        p->unk_34 = 20;
        p->unk_30 = 20.0f;
    }
    p->unk_40 = 2.0f;
    p->unk_39 = 1;
    p->unk_3F = 0;
    p->unk_64 = 0;
    p->unk_3E = 1;
    moby_set_state(m, 1, 0);
    if (m->cur_seq != 1) moby_anim_blend_us(m, 1, 0, 10);
    if (p->unk_2E0 != -1 || p->unk_2F8 != -1) {
        moby_set_state(m, 11, 3);
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
    }
    id = m->uid;
    if (D_L08_00235280_003A1780.spent[(s16)id] || (b = moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)], (id & 1) ? (b >> 4) & 7 : b & 7)) {
        if (p->unk_2E0 != -1) {
            u8 *o = D_L08_001DF21C_003A1780 + (p->unk_2E0 << 8);
            moby_killed_us(o, 0, 3);
            moby_remove_us(o);
        }
        if (p->unk_2F8 != -1) {
            u8 *o = D_L08_001DF21C_003A1780 + (p->unk_2F8 << 8);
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
