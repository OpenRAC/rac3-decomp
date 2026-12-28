#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/gatling_turret_think.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_weapons_records.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"
#include "structs/mp_match.h"

/* declared by functions of L40_00424920.c, which this file was cut from */
extern s32 gatling_link_is_base_light(void *arg0);
extern u8 *moby_array;
extern void moby_set_state(struct Moby *, s32, s32);

/* localdecomp:start func_L40_004255A0 */
typedef struct {
    /* 0x00 */ u32 target;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 state;
} GatlingNetVars;
typedef struct {
    u8 pad[0x1C];
    u8 (*unk_1C)(void *, s32);
} GatlingAttackerVtable;
typedef struct {
    u8 pad[3];
    u8 type;
    u8 unk_04[0x14 - 4];
    GatlingAttackerVtable *vt;
    u8 unk_18[0x2544 - 0x18];
    s32 unk_2544;
} GatlingAttackerGuber;

__asm__(".extern D_L40_0024845C, 16");
extern s32 frame_counter[] __attribute__((section(".sdata")));
extern struct SiegeMatchState siege_match_state;
extern u8 ranger_debris_pieces[8];
__asm__(".extern D_001D5F30_sda, 4");
extern struct MpMatchSettings *mp_match_settings_l40;

extern s32 rand_below_mp(s32);
extern s32 gatling_recheck_target(struct Moby *);
extern s32 gatling_choose_target(struct Moby *, s32);
extern s32 damage_queue_get(void *, s32, s32);
extern f32 moby_hit_damage(void *, s32);
extern GatlingAttackerGuber *moby_owner_guber(void *);
extern void fill_words(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_break_apart(void *m, s32 a, void *b, s32 c, s32 d, f32 x0, f32 x1, f32 x2,
                              f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 f, s32 g);
extern void moby_guber_event_write_value(struct Moby *, void *, f32);
extern s32 gatling_event_pending_kind0(s32 a0);
extern void gatling_event_send_set_target(s32 a0, s32 a1);
extern f32 moby_guber_event_read_value(s32 a0, void *a1);
extern s32 gatling_event_pending_kind1(s32 a0);
extern void gatling_event_send_destroyed(s32 id, s32 value);

/*
 * The gatling turret's think (it does nothing when skip is set). In state 0, every few frames, it
 * re-checks its target (gatling_recheck_target) or chooses one (gatling_choose_target) and sends
 * gatling_event_send_set_target when it changed; it then takes the damage queued on it (hit mask
 * 0x10000), reduced by the team's node share (`siege_match_state` +0x1F8), credits the attacking
 * player, and when the health reaches 0 explodes and sends gatling_event_send_destroyed.
 * @param turret the turret moby
 * @return 0.
 */
s32 gatling_turret_think(struct Moby *turret, s32 skip) {
    struct MobyGuberEventWriteValueVars *vars = turret->pvar;
    GatlingNetVars *net_vars = &vars->target;
    s32 hit;
    s32 target_uid;
    s32 frame;
    f32 damage;
    f32 queued_damage;
    f32 health_left;
    f32 new_health;
    GatlingAttackerGuber *attacker_guber;
    GatlingAttackerGuber *attacker_player;
    u8 damage_by_player[8];
    GatlingVec4 blast_sphere;
    u8 ok;
    u8 *turret_pos;

    if (skip != 0) {
        return 0;
    }
    switch (net_vars->state) {
    case 0:
        frame = frame_counter[0];
        if (vars->unk_234 < frame && (frame & 7) == (((s32)turret >> 8) & 7)) {
            vars->unk_234 = frame_counter[0] + 30 + rand_below_mp(15);
            if (gatling_event_pending_kind0((s32)turret) == 0) {
                if (vars->target != 0xFFFFFFFF) {
                    target_uid = gatling_recheck_target(turret);
                    if (target_uid != vars->target) {
                        gatling_event_send_set_target((s32)turret, target_uid);
                    }
                } else {
                    target_uid = gatling_choose_target(turret, 0);
                    if (target_uid != vars->target) {
                        gatling_event_send_set_target((s32)turret, target_uid);
                    }
                }
            }
        }
        hit = damage_queue_get(turret, 0x10000, 0);
#ifdef VERSION_KR
        {
            f32 full = moby_hit_damage(turret, hit);
            f32 part = siege_match_state.unk_1F8[vars->unk_27C] * 0.5f;
            damage = full - full * part;
        }
#else
        damage = moby_hit_damage(turret, hit);
        damage = damage - damage * (siege_match_state.unk_1F8[vars->unk_27C] * 0.5f);
#endif
        if (hit != 0 && ((struct SmallBlastPos *)hit)->moby != 0 && mp_match_settings_l40->options.unk_06 == 0) {
            attacker_player = 0;
            attacker_guber = moby_owner_guber(((struct SmallBlastPos *)hit)->moby);
            ok = vars->unk_230 != 0 && vars->unk_2A0 == 0;
            if (ok) {
                if (attacker_guber != 0) {
                    ok = attacker_guber->vt->unk_1C(attacker_guber, vars->unk_27C) ^ 1;
                }
            }
            if (ok) {
                if (attacker_guber != 0 && (attacker_guber->type & 0xF) == 0) {
                    attacker_player = attacker_guber;
                }
                fill_words(damage_by_player, 0, 8);
                queued_damage = moby_guber_event_read_value((s32)turret, damage_by_player);
                moby_hit_flash_start_front(turret, &vars->unk_36[58]);
                if (attacker_player != 0) {
                    damage_by_player[attacker_player->unk_2544] += (s32)damage;
                }
                damage = damage + queued_damage;
                health_left = vars->unk_30 - damage;
                new_health = health_left > 0.0f ? health_left : 0.0f;
                if (new_health == 0.0f) {
                    moby_set_state(turret, 5, -1);
                    turret_pos = &turret->position;
                    vars->unk_228 = 1;
                    blast_sphere.q = *(vu0_q *)&turret->position;
                    blast_sphere.f[3] = 3.5f;
                    if (sphere_in_view_mp(&blast_sphere, 0, (f32)turret->update_dist) != -1) {
                        moby_play_sound_mp(1, 0, turret);
                        explosion_spawn(turret_pos, 1, 25, 20, 20, 20, 45, 2, 2.0f, 0.0f, 0.0f, 2.0f,
                                          1, 1, 1, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                                          0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                        moby_break_apart(turret, 0x1FF, ranger_debris_pieces, 1, 0x23, -1.0f, 3.0f, 7.0f, 6.0f, 12.0f,
                                          0xFF, -1.0f, -1.0f, 0xB4, 0);
                    }
                    if (gatling_event_pending_kind1((s32)turret) == 0) {
                        gatling_event_send_destroyed((s32)turret, (s32)damage_by_player);
                    }
                } else {
                    moby_guber_event_write_value(turret, damage_by_player, damage);
                }
            }
        }
        turret->hit = 0xFF;
        break;
    case 1:
        gatling_link_is_base_light(moby_array + (vars->moby_index << 8));
        break;
    }
    return 0;
}
/* localdecomp:end func_L40_004255A0 */
