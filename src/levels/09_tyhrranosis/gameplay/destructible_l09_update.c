#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"
#include "structs/tyhrranosis_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L09_003D9E60 */
extern void destructible_take_damage(struct Moby *);
extern s32 challenge_mode_active(void);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
extern void objectives_refresh_all(void);
extern void objective_count_add(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 moby_debris_throw(void *, s32, void *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern void moby_killed(void *, s32, s32);
extern void turret_trigger_destruction(void *, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern u8 *moby_array;
extern f32 destructible_challenge_health_scale_tyhrranosis __attribute__((section(".data")));
extern u8 story_flags[];
extern s32 zero_vector[2];


/* Update for a destructible object with health in its pvars (scaled up in challenge mode). While
   drawn it wobbles with a squash and stretch; when destroyed it awards a flag, notifies linked
   mobys, explodes and removes itself. */
void destructible_l09_update(struct Moby *moby) {
    struct DestructibleVars *pvars;
    struct Moby *linked;
    destructible_take_damage(moby);
    moby->mode_flags &= ~0x100;
    pvars = moby->pvar;
    switch (moby->state) {
    case 0: {
        u16 health;
        moby->collision = moby->pclass->collision;
        pvars->health_8A = pvars->health_88;
        if (challenge_mode_active() != 0) {
            pvars->health_8A = pvars->health_8A * (s32)destructible_challenge_health_scale_tyhrranosis;
        }
        health = pvars->health_8A;
        pvars->damage.team = 1;
        pvars->damage.hit_sound = 0;
        pvars->damage.suckable = 0;
        pvars->damage.riftable = 0;
        pvars->damage.aim_height = 0.5f;
        pvars->damage.life_state = 3;
        pvars->damage.health = (f32)(s16)health;
        pvars->damage.look_distance = 0x14;
        pvars->damage.look_height = 0xE;
        pvars->damage.max_health = health;
        moby_set_state(moby, 1, -1);
        break;
    }
    case 1:
        if (moby_state_entered(moby) != 0) {
            break;
        }
        if (moby->in_view != 0) {
            f32 f;
            f32 stretch;
            moby->mode_flags |= 0x100;
            mat3_from_euler_vu0(&moby->matrix[0], &moby->rotation);
            f = angle_add(pvars->angle, pvars->angle2);
            pvars->angle = f;
            pvars->angle2 = (pvars->angle2 - 0.13962635f) * 0.97600001f + 0.13962635f;
            stretch = fast_sin(f) * 0.02f + 0.99f;
            vec_set_length(&moby->matrix[0], &moby->matrix[0], stretch);
            vec_set_length(&moby->matrix[1], &moby->matrix[1], stretch);
            vec_set_length(&moby->matrix[2], &moby->matrix[2], 1.0f / (stretch * stretch));
        }
        if (pvars->moby_index != -1) {
            linked = moby_array + (pvars->moby_index << 8);
            if (linked->oclass == 0x1A77) {
                ((DestructibleL09UpdateVars *)linked->pvar)->unk_0C = 0;
            }
        }
        break;
    case 2: {
        s16 award_index = pvars->award_index;
        if (award_index < 2) {
            s32 i = award_index + 0x1A;
            if (story_flags[i] == 0) {
                story_flags[i] = 1;
                objectives_refresh_all();
            }
        }
        if (pvars->moby_index2 != -1) {
            struct Moby *linked_other = moby_array + (pvars->moby_index2 << 8);
            if (linked_other->oclass == 0xC2B) {
                objective_count_add(linked_other);
            }
        }
        moby_play_sound(0, 0, moby);
        moby_debris_throw(moby, 0x1FFF, zero_vector, 2, 3, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 1.0f);
        moby_killed(moby, 0, 3);
        if (pvars->moby_index != -1) {
            s16 linked_class;
            linked = moby_array + (pvars->moby_index << 8);
            linked_class = linked->oclass;
            if (linked_class == 0x1A77) {
                ((DestructibleL09UpdateVars *)linked->pvar)->unk_0C = 1;
            } else if (linked_class == 0x1A19) {
                turret_trigger_destruction(linked, pvars->award_index + 0x1A);
            }
        }
        explosion_spawn(&moby->position, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
            0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove(moby);
        return;
    }
    }
    if (moby->in_view != 0) {
        moby_colour_pulse(moby, pvars->phase, 0x8A909090, 0x8A303030, 0.12566371f);
    }
}
/* localdecomp:end func_L09_003D9E60 */

/* localdecomp:start func_L09_003DA2A8 */
extern f32 hero_position[];
extern void moby_colour_pulse_update(void *, void *);
extern s32 timer_tick_short(void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
/* Takes a pending hit on the destructible: ignores attackers of class 0xABC and 0x1A17 and hits
   while the object is 10 units or more above the hero, subtracts the damage, flashes it and
   moves it to state 2 when health runs out. */
void destructible_take_damage(struct Moby *moby) {
    struct DestructibleVars *pvars;
    struct MobyHit *hit;
    struct Moby *attacker;
    if (moby->state == 0) {
        return;
    }
    pvars = moby->pvar;
    moby_colour_pulse_update(moby, &pvars->pulse);
    if (timer_tick_short(&pvars->timer) != 0 && moby->position.z - hero_position[2] < 10.0f) {
        hit = damage_queue_get(moby, 0x30000, 0);
        if (hit != 0 && (attacker = hit->attacker) != 0 && attacker->oclass != 0xABC && attacker->oclass != 0x1A17) {
            f32 damage = hit->damage;
            pvars->timer = 10;
            pvars->pulse.to[0] = 0xFF;
            pvars->health_8A -= (s32)damage;
            moby_hit_flash_start_front(moby, &pvars->pulse);
            pvars->angle2 = 0.31415927f;
            if (pvars->health_8A <= 0) {
                moby_set_state(moby, 2, -1);
            } else {
                moby_play_sound(1, 0, moby);
            }
        }
    }
    moby->hit = 0xFF;
    pvars->damage.health = (f32)pvars->health_8A;
}
/* localdecomp:end func_L09_003DA2A8 */
