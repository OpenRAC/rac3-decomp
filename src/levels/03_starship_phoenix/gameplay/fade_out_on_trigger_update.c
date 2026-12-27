#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L03_00399278 */
extern f32 D_001DE350_sda; __asm__(".extern D_001DE350_sda, 4");
extern s32 moby_is_triggered(void *);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_sounds_stop(void *, s32);
/* Update of a moby that fades away when triggered: once faded out it loses collision, is hidden
   and its sounds stop. */
void fade_out_on_trigger_update(struct Moby *moby)
{
    s32 state = moby->state;
    struct FadeOutOnTriggerVars *opacity = moby->pvar;
    f32 next_opacity;
    switch (state) {
    case 0:
        moby->mode_flags |= 0x2000;
        opacity->next_opacity = 1.0f;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_is_triggered(moby)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        moby->opacity = (s32)(opacity->next_opacity * 128.0f);
        next_opacity = opacity->next_opacity - D_001DE350_sda * 1.2f;
        opacity->next_opacity = next_opacity;
        if (next_opacity <= 0.0f) {
            opacity->next_opacity = 0.0f;
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            moby_set_state(moby, 3, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_00399278 */

/* localdecomp:start func_L03_003993A0 */
#include "vu0.h"
extern void challenge_spawner_init(struct Moby *);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern void sound_stop(s32);
extern s32 class_sound_play(s32, s32, struct Moby *, s32);
extern void challenge_spawner_flame(void *);
extern void challenge_spawner_glow(void *);
extern s32 timer_tick_short(void *);
extern void challenge_spawner_release(void *);
extern s32 rand_int(s32, s32);
extern void challenge_spawner_dust(void *);
extern void draw_callback3_add(void *, struct Moby *);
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
void challenge_spawner_update(struct Moby *moby_bytes) {
    struct Moby *moby = moby_bytes;
    FadeOutOnTriggerUpdateChallengeSpawnerVars *pvars;
    challenge_spawner_init(moby_bytes);
    pvars = moby->pvar;
    /* Byte 0x95 moves the platform (lower, load, rise); byte 0x20 below drives the effects. */
    switch (moby->behavior) {
    case 1:
        break;
    case 2:
        approach_eased(&moby_bytes->position.z, pvars->vel, pvars->target2, 0.0032000002f, 0.0032000002f, 0.16000001f);
        if (moby_bytes->position.z <= pvars->target2) {
            sound_stop(pvars->sound_slot);
            pvars->mask = 0;
            pvars->timer = 100;
            pvars->sound_slot2 = class_sound_play(1, 4, moby_bytes, 0x18EC);
            moby_set_state(moby_bytes, 1, 3);
        }
        break;
    case 3:
        challenge_spawner_flame(moby_bytes);
        if (pvars->timer < 0 && (pvars->timer % 4) == 0) challenge_spawner_glow(moby_bytes);
        if (timer_tick_short(&pvars->timer)) {
            challenge_spawner_release(moby_bytes);
            pvars->mask2 = 0;
            pvars->timer = 100;
            pvars->timer2 = ((rand_int(-3, 3) + 20) * 5 + 2) / 6;
            pvars->sound_slot = class_sound_play(0, 4, moby_bytes, 0x18EC);
            moby_set_state(moby_bytes, 2, 4);
        }
        break;
    case 4: {
        int finished = 1;
        timer_tick_short(&pvars->timer);
        if (pvars->timer > 0) {
            challenge_spawner_dust(moby_bytes);
            finished = 0;
        }
        if (moby_bytes->position.z < pvars->target) {
            approach_eased(&moby_bytes->position.z, pvars->vel, pvars->target, 0.00040000002f, 0.00040000002f, 0.080000006f);
            finished = 0;
        }
        if (finished) {
            sound_stop(pvars->sound_slot2);
            pvars->sound_slot2 = -1;
            sound_stop(pvars->sound_slot);
            moby_set_state(moby_bytes, 0, 1);
        }
        break;
    }
    }
    switch (moby->state) {
    case 0:
        break;
    case 1:
        draw_callback3_add(challenge_spawner_draw, moby_bytes);
        break;
    case 2:
        pvars->angle = angle_add(pvars->angle, 0.06283186f);
        draw_callback3_add(challenge_spawner_draw, moby_bytes);
        if (timer_tick_short(&pvars->timer2)) {
            set_random_clear_bit(&pvars->mask, 4);
            if (pvars->mask == 15) {
                pvars->timer2 = ((rand_int(-3, 3) + 20) * 5 + 2) / 6;
                moby_set_state(moby_bytes, 3, -1);
            } else {
                pvars->timer2 = ((rand_int(-3, 3) + 20) * 5 + 2) / 6;
            }
        }
        break;
    case 3:
        pvars->angle = angle_add(pvars->angle, 0.06283186f);
        draw_callback3_add(challenge_spawner_draw, moby_bytes);
        if (timer_tick_short(&pvars->timer2)) {
            s32 r = set_random_clear_bit(&pvars->mask2, 4);
            if (r != -1) {
                vu0_v4 position;
                vu0_v4 point;
                vu0_v4 offset;
                f32 angle = angle_wrap_front(pvars->angle + (f32)r * 1.5707964f);
                position = moby->position;
                *(vu0_q *)&offset = 0;
                position.z += 1.7f;
                offset.x = pvars->unk_70 * fast_sin(angle);
                offset.y = pvars->unk_70 * fast_cos(angle);
                point = offset;
                vec_add_ab(&point, &position, &point);
                point.z = rand_range(pvars->target2, position.z);
                spawn_blue_burst(&point);
            }
            if (pvars->mask2 == 15) {
                pvars->timer2 = ((rand_int(-3, 3) + 30) * 5 + 2) / 6;
                moby_set_state(moby_bytes, 4, -1);
            } else {
                pvars->timer2 = ((rand_int(-3, 3) + 20) * 5 + 2) / 6;
            }
        }
        break;
    case 4:
        draw_callback3_add(challenge_spawner_draw, moby_bytes);
        if (timer_tick_short(&pvars->timer2)) {
            vu0_v4 position;
            position = moby->position;
            position.z += 1.7f;
            spawn_blue_burst(&position);
            sound_stop(pvars->sound_slot2);
            pvars->sound_slot2 = -1;
            moby_set_state(moby_bytes, 0, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_003993A0 */

/* localdecomp:start func_L03_00399868 */
extern f32 rand_angle(void);
extern void camera_pointer_list_add(struct Moby *);

/* First-frame setup of a spawner: stores its raised height and the lowered one 6.8 units below
   and picks a random effect angle. */
void challenge_spawner_init(struct Moby *moby)
{
    struct ChallengeSpawnerVars *pvars;

    if (moby->behavior == 0) {
        pvars = moby->pvar;
        pvars->position_z = moby->position.z;
        pvars->unk_44 = moby->position.z - 6.8f;
        pvars->angle = rand_angle();
        pvars->unk_7F = 15;
        camera_pointer_list_add(moby);
        moby_set_state(moby, 0, 1);
    }
}
/* localdecomp:end func_L03_00399868 */

/* localdecomp:start func_L03_003998E8 */
#include "vu0.h"
extern u16 *moby_group_member_lists[];
extern u8 *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
extern s32 moby_group_last_index;
extern ChallengeEnemyRecord *challenge_enemy_record(void *);
extern void challenge_run_enemy_callback(s32, void *);

/* Places the loaded enemies on the spawner in growing rings and activates them. */
void challenge_spawner_release(void *moby_arg) {
    struct Moby *moby = moby_arg;
    FadeOutOnTriggerUpdateView *pvars = moby->pvar;
    int type;
    int in_ring = 0;
    int ring_size = 1;
    f32 radius = 0.0f;
    f32 angle_step = 1.0f;
    f32 angle = radius;
    for (type = 0; type < 3; type++) {
        s16 *entry;
        if (pvars->cnt[type] == 0) continue;
        entry = moby_group_member_lists[pvars->idx[type]];
        while ((pvars->idx[type] & 0xFF) != 0xFF && moby_group_last_index >= pvars->idx[type] && entry != 0 &&
               (entry[-1] >= 0 || entry == (s16 *)moby_group_member_lists[pvars->idx[type]])) {
            struct Moby *enemy = moby_array + ((*(u16 *)entry & 0x7FFF) << 8);
            if (enemy == 0) break;
            if (enemy->state == 1) {
                ChallengeEnemyRecord *record = challenge_enemy_record(enemy);
                f32 offset[4];
                record->unk_18 = rand_int(-25, 25) + 100;
                record->type = type;
                enemy->opacity = 0;
                qzero(offset);
                if (radius != 0.0f) {
                    offset[0] = radius * fast_sin(angle);
                    offset[1] = radius * fast_cos(angle);
                }
                vec_add_ab(&enemy->position, &moby->position, offset);
                in_ring++;
                challenge_run_enemy_callback(record->spawn_callback, enemy);
                enemy->rotation.z = moby->rotation.z;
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
    pvars->unk_70 = radius + 0.6f;
    if (in_ring == 0) pvars->unk_70 = pvars->unk_70 - 1.05f;
}
/* localdecomp:end func_L03_003998E8 */

/* localdecomp:start func_L03_00399BD8 */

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

/* Loads an idle spawner with the given numbers of the three enemy types and starts its cycle. */
void challenge_spawner_load(struct Moby *spawner, s32 count_a, s32 count_b, s32 count_c)
{
    if (spawner->behavior == 1) {
        struct ChallengeSpawnerLoadVars *pvars = spawner->pvar;
        pvars->count_a = count_a;
        pvars->count_b = count_b;
        pvars->count_c = count_c;
        pvars->sound = class_sound_play(0, 4, spawner, 0x18EC);
        moby_set_state(spawner, 0, 2);
    }
}
/* localdecomp:end func_L03_00399C68 */

/* localdecomp:start func_L03_00399CE0 */
/* Puts an initialized spawner back to its raised, idle state. */
void challenge_spawner_reset(struct Moby *spawner) {
    if (spawner->behavior != 0) {
        struct ChallengeSpawnerResetVars *pvars = spawner->pvar;
        spawner->position.z = pvars->position_z;
        pvars->unk_7F = 15;
        moby_set_state(spawner, 0, 1);
    }
}
/* localdecomp:end func_L03_00399CE0 */
