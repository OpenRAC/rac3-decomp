#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"

/* localdecomp:start func_L03_00399278 */
extern f32 D_001DE350_sda; __asm__(".extern D_001DE350_sda, 4");
extern s32 moby_is_triggered(void *);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_sounds_stop(void *, s32);
/* Update of a moby that fades away when triggered: once faded out it loses collision, is hidden
   and its sounds stop. */
void fade_out_on_trigger_update(u8 *moby)
{
    s32 state = moby[0x20];
    f32 *opacity = *(f32 **)(moby + 0x68);
    f32 next_opacity;
    switch (state) {
    case 0:
        *(u16 *)(moby + 0x34) |= 0x2000;
        *opacity = 1.0f;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_is_triggered(moby)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        moby[0x23] = (s32)(*opacity * 128.0f);
        next_opacity = *opacity - D_001DE350_sda * 1.2f;
        *opacity = next_opacity;
        if (next_opacity <= 0.0f) {
            *opacity = 0.0f;
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            moby_set_state(moby, 3, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_00399278 */

/* localdecomp:start func_L03_003993A0 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x40];
    f32 f40;
    f32 f44;
    u8 f48[0x5C - 0x48];
    s32 i5C;
    s32 i60;
    u8 pad64[0x70 - 0x64];
    f32 f70;
    f32 f74;
    s16 h78;
    s16 h7A;
    u8 pad7C[4];
    u8 b80;
    u8 b81;
} ChallengeSpawnerVars;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 b20; u8 pad21[0x47]; ChallengeSpawnerVars *p68; u8 pad6C[0x95 - 0x6C]; u8 b95; } ChallengeSpawnerMoby;
extern void challenge_spawner_init(u8 *);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern void sound_stop(s32);
extern s32 class_sound_play(s32, s32, u8 *, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void challenge_spawner_flame(void *);
extern void challenge_spawner_glow(void *);
extern s32 timer_tick_short(void *);
extern void challenge_spawner_release(void *);
extern s32 rand_int(s32, s32);
extern void challenge_spawner_dust(void *);
extern void draw_callback3_add(void *, u8 *);
extern void challenge_spawner_draw(void *);
extern f32 angle_add(f32, f32);
extern s32 set_random_clear_bit(u8 *, s32);
extern f32 angle_wrap_front(f32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern f32 rand_range(f32, f32);
extern void spawn_blue_burst(void *);

/* Update of an enemy spawner platform: it sinks into the floor, is loaded, rises with the new
   enemies and shows electric arcs and flashes. */
void challenge_spawner_update(u8 *moby_bytes) {
    ChallengeSpawnerMoby *moby = (ChallengeSpawnerMoby *)moby_bytes;
    ChallengeSpawnerVars *pvars;
    challenge_spawner_init(moby_bytes);
    pvars = moby->p68;
    /* Byte 0x95 moves the platform (lower, load, rise); byte 0x20 below drives the effects. */
    switch (moby->b95) {
    case 1:
        break;
    case 2:
        approach_eased((f32 *)(moby_bytes + 0x18), pvars->f48, pvars->f44, 0.0032000002f, 0.0032000002f, 0.16000001f);
        if (*(f32 *)(moby_bytes + 0x18) <= pvars->f44) {
            sound_stop(pvars->i5C);
            pvars->b80 = 0;
            pvars->h78 = 100;
            pvars->i60 = class_sound_play(1, 4, moby_bytes, 0x18EC);
            moby_set_state(moby_bytes, 1, 3);
        }
        break;
    case 3:
        challenge_spawner_flame(moby_bytes);
        if (pvars->h78 < 0 && (pvars->h78 % 4) == 0) challenge_spawner_glow(moby_bytes);
        if (timer_tick_short(&pvars->h78)) {
            challenge_spawner_release(moby_bytes);
            pvars->b81 = 0;
            pvars->h78 = 100;
            pvars->h7A = ((rand_int(-3, 3) + 20) * 5 + 2) / 6;
            pvars->i5C = class_sound_play(0, 4, moby_bytes, 0x18EC);
            moby_set_state(moby_bytes, 2, 4);
        }
        break;
    case 4: {
        int finished = 1;
        timer_tick_short(&pvars->h78);
        if (pvars->h78 > 0) {
            challenge_spawner_dust(moby_bytes);
            finished = 0;
        }
        if (*(f32 *)(moby_bytes + 0x18) < pvars->f40) {
            approach_eased((f32 *)(moby_bytes + 0x18), pvars->f48, pvars->f40, 0.00040000002f, 0.00040000002f, 0.080000006f);
            finished = 0;
        }
        if (finished) {
            sound_stop(pvars->i60);
            pvars->i60 = -1;
            sound_stop(pvars->i5C);
            moby_set_state(moby_bytes, 0, 1);
        }
        break;
    }
    }
    switch (moby->b20) {
    case 0:
        break;
    case 1:
        draw_callback3_add(challenge_spawner_draw, moby_bytes);
        break;
    case 2:
        pvars->f74 = angle_add(pvars->f74, 0.06283186f);
        draw_callback3_add(challenge_spawner_draw, moby_bytes);
        if (timer_tick_short(&pvars->h7A)) {
            set_random_clear_bit(&pvars->b80, 4);
            if (pvars->b80 == 15) {
                pvars->h7A = ((rand_int(-3, 3) + 20) * 5 + 2) / 6;
                moby_set_state(moby_bytes, 3, -1);
            } else {
                pvars->h7A = ((rand_int(-3, 3) + 20) * 5 + 2) / 6;
            }
        }
        break;
    case 3:
        pvars->f74 = angle_add(pvars->f74, 0.06283186f);
        draw_callback3_add(challenge_spawner_draw, moby_bytes);
        if (timer_tick_short(&pvars->h7A)) {
            s32 r = set_random_clear_bit(&pvars->b81, 4);
            if (r != -1) {
                vu0_v4 position;
                vu0_v4 point;
                vu0_v4 offset;
                f32 angle = angle_wrap_front(pvars->f74 + (f32)r * 1.5707964f);
                position = moby->pos;
                *(vu0_q *)&offset = 0;
                position.z += 1.7f;
                offset.x = pvars->f70 * fast_sin(angle);
                offset.y = pvars->f70 * fast_cos(angle);
                point = offset;
                vec_add_ab(&point, &position, &point);
                point.z = rand_range(pvars->f44, position.z);
                spawn_blue_burst(&point);
            }
            if (pvars->b81 == 15) {
                pvars->h7A = ((rand_int(-3, 3) + 30) * 5 + 2) / 6;
                moby_set_state(moby_bytes, 4, -1);
            } else {
                pvars->h7A = ((rand_int(-3, 3) + 20) * 5 + 2) / 6;
            }
        }
        break;
    case 4:
        draw_callback3_add(challenge_spawner_draw, moby_bytes);
        if (timer_tick_short(&pvars->h7A)) {
            vu0_v4 position;
            position = moby->pos;
            position.z += 1.7f;
            spawn_blue_burst(&position);
            sound_stop(pvars->i60);
            pvars->i60 = -1;
            moby_set_state(moby_bytes, 0, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_003993A0 */

/* localdecomp:start func_L03_00399868 */
extern f32 rand_angle(void);
extern void func_L01_003F5E88(u8 *);
extern void moby_set_state(u8 *, s32, s32);

/* First-frame setup of a spawner: stores its raised height and the lowered one 6.8 units below
   and picks a random effect angle. */
void challenge_spawner_init(u8 *moby)
{
    u8 *pvars;

    if (moby[0x95] == 0) {
        pvars = *(u8 **)(moby + 0x68);
        *(f32 *)(pvars + 0x40) = *(f32 *)(moby + 0x18);
        *(f32 *)(pvars + 0x44) = *(f32 *)(moby + 0x18) - 6.8f;
        *(f32 *)(pvars + 0x74) = rand_angle();
        pvars[0x7F] = 15;
        func_L01_003F5E88(moby);
        moby_set_state(moby, 0, 1);
    }
}
/* localdecomp:end func_L03_00399868 */

/* localdecomp:start func_L03_003998E8 */
#include "vu0.h"
typedef struct { u8 pad0[4]; s32 i4; u8 pad8[0x18 - 8]; s16 h18; u8 pad1A[3]; u8 b1D; } ChallengeEnemyRecord;
typedef struct { u8 pad0[0x64]; s32 idx[3]; f32 f70; u8 pad74[0x7C - 0x74]; u8 cnt[3]; } S_003998E8;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x48]; S_003998E8 *p68; u8 pad6C[0xF8 - 0x6C]; f32 fF8; } A_003998E8;
extern u16 *moby_group_member_lists[];
extern u8 *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
extern s32 moby_group_last_index;
extern ChallengeEnemyRecord *challenge_enemy_record(void *);
extern void challenge_run_enemy_callback(s32, void *);

/* Places the loaded enemies on the spawner in growing rings and activates them. */
void challenge_spawner_release(void *moby_arg) {
    A_003998E8 *moby = moby_arg;
    S_003998E8 *pvars = moby->p68;
    int type;
    int in_ring = 0;
    int ring_size = 1;
    f32 radius = 0.0f;
    f32 angle_step = 1.0f;
    f32 angle = radius;
    for (type = 0; type < 3; type++) {
        s16 *entry;
        if (pvars->cnt[type] == 0) continue;
        entry = (s16 *)moby_group_member_lists[pvars->idx[type]];
        while ((pvars->idx[type] & 0xFF) != 0xFF && moby_group_last_index >= pvars->idx[type] && entry != 0 &&
               (entry[-1] >= 0 || entry == (s16 *)moby_group_member_lists[pvars->idx[type]])) {
            u8 *enemy = moby_array + ((*(u16 *)entry & 0x7FFF) << 8);
            if (enemy == 0) break;
            if (enemy[0x20] == 1) {
                ChallengeEnemyRecord *record = challenge_enemy_record(enemy);
                f32 offset[4];
                record->h18 = rand_int(-25, 25) + 100;
                record->b1D = type;
                enemy[0x23] = 0;
                qzero(offset);
                if (radius != 0.0f) {
                    offset[0] = radius * fast_sin(angle);
                    offset[1] = radius * fast_cos(angle);
                }
                vec_add_ab(enemy + 0x10, &moby->pos, offset);
                in_ring++;
                challenge_run_enemy_callback(record->i4, enemy);
                *(f32 *)(enemy + 0xF8) = moby->fF8;
                if (in_ring >= ring_size) {
                    ring_size += 3;
                    angle_step = 1.0f / (f32)ring_size;
                    in_ring = 0;
                    radius = radius + 1.05f;
                } else {
                    angle = angle_add(angle, angle_step * 6.2831855f);
                }
                pvars->cnt[type]--;
            }
            if (pvars->cnt[type] == 0) break;
            entry++;
        }
    }
    pvars->f70 = radius + 0.6f;
    if (in_ring == 0) pvars->f70 = pvars->f70 - 1.05f;
}
/* localdecomp:end func_L03_003998E8 */

/* localdecomp:start func_L03_00399BD8 */
extern s32 rand_int(s32, s32);

/* Sets a random one of the clear bits among the low n of the mask and returns its number, or -1
   if all are set. */
s32 set_random_clear_bit(u8 *mask, s32 bits) {
    s32 i;
    s32 first;
    s32 bit;

    first = rand_int(0, bits - 1);
    for (i = 0; i < bits; i++) {
        bit = (first + i) % bits;
        if ((((*mask >> bit) ^ 1) & 1)) {
            *mask |= 1 << bit;
            return bit;
        }
    }
    return -1;
}
/* localdecomp:end func_L03_00399BD8 */

/* localdecomp:start func_L03_00399C68 */
extern s32 class_sound_play(s32, s32, u8 *, s32);
extern void moby_set_state(u8 *, s32, s32);

/* Loads an idle spawner with the given numbers of the three enemy types and starts its cycle. */
void challenge_spawner_load(u8 *spawner, s32 count_a, s32 count_b, s32 count_c)
{
    if (spawner[0x95] == 1) {
        u8 *pvars = *(u8 **)(spawner + 0x68);
        pvars[0x7C] = count_a;
        pvars[0x7D] = count_b;
        pvars[0x7E] = count_c;
        *(s32 *)(pvars + 0x5C) = class_sound_play(0, 4, spawner, 0x18EC);
        moby_set_state(spawner, 0, 2);
    }
}
/* localdecomp:end func_L03_00399C68 */

/* localdecomp:start func_L03_00399CE0 */
/* Puts an initialized spawner back to its raised, idle state. */
void challenge_spawner_reset(u8 *spawner) {
    if (spawner[0x95] != 0) {
        u8 *pvars = *(u8 **)(spawner + 0x68);
        *(f32 *)(spawner + 0x18) = *(f32 *)(pvars + 0x40);
        pvars[0x7F] = 15;
        moby_set_state(spawner, 0, 1);
    }
}
/* localdecomp:end func_L03_00399CE0 */
