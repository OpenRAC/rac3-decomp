#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_collision.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L40_003EBEC8 */


typedef struct {
    u8 pad00[0x30];
    f32 unk_30;
    u8 pad34[0x114];
    s32 unk_148;
    u8 pad14C[0x14];
    u8 unk_160[0xC0];
    vu0_v4 unk_220;
    u8 *unk_230;
    s16 unk_234;
    u8 pad236[0x1A];
    s32 unk_250;
    u8 pad254[2];
    u8 unk_256[2];
    s32 unk_258;
    u8 pad25C[4];
    vu0_v4 unk_260;
    vu0_v4 unk_270;
    vu0_v4 unk_280;
    u8 pad290[0x14];
    s32 unk_2A4;
    u8 pad2A8[4];
    s32 unk_2AC;
    u8 pad2B0[8];
    s32 unk_2B8;
    f32 unk_2BC;
    vu0_v4 unk_2C0;
    f32 unk_2D0;
    f32 unk_2D4;
    f32 unk_2D8;
    s32 unk_2DC;
} BallBotVars;

extern struct TeamCodeTable *team_code_table_us[];
extern u8 ranger_debris_pieces_us;
__asm__(".extern D_L40_00242AB0, 16");
extern f32 D_001DB620_sda;
__asm__(".extern D_001DB620_sda, 4");
extern s32 D_001DB624_sda;
__asm__(".extern D_001DB624_sda, 4");

extern s32 ball_bot_update_prelude(s32, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_short_us(void *);
extern s32 rand_int_mp_us(s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_guber_kind(void *);
extern void ball_bot_explode_effects(void *);
extern u8 *explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_guber_destroy_us(void *);
extern void net_msg_send_destroy_us(s32);
extern void autoaim_table_remove(void *);
extern void moby_sounds_stop_mp(void *, s32);
extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern void crate_debris_spawn_us(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 moby_state_entered(void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void ball_bot_pick_waypoint(void *);
extern void ball_bot_check_goal_line(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 walker_step_facing_point(void *, void *);
extern f32 dist2_xy(void *, void *);
extern void ball_bot_tick_timers(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xB8];
    /* 0xB8 */ s32 unk_B8;
} BallBotNetUpdateData;


/* Per-frame update of a networked moby with a state switch on its mode: sets its team bits, moves
 * it along its path and enters its states (1, 2, 3) through moby_set_state, using timers and random
 * delays. */
void ball_bot_net_update_us(struct Moby *obj) {
    struct BallBotVars *v;
    struct GuberRecord *net;
    s32 uid;
    s32 hit;
    u8 *q;
    s32 st;
    s32 t;
    BallBotNetUpdateData *r;
    f32 f;
    vu0_v4 tmp;
    vu0_v4 tmp2;

    if (obj == 0) {
        return;
    }
    v = obj->pvar;
    net = obj->guber;
    uid = net->guber_uid;
    if (v->team_index != -1) {
        v->team_code = team_code_table_us[0]->tbl[v->team_index];
        net->team_code = v->team_code;
    }
    t = v->team_code;
    if ((u32)t >= 2) {
        t = 0;
    }
    obj->armor_tint = ((obj->armor_tint | 0x80) & 0x8F) | (t << 4);
    if (ball_bot_update_prelude(uid, obj) != 0) {
        goto range;
    }
    if ((u8)(obj->state + 3) < 2) {
        goto range;
    }
    switch (obj->behavior) {
    case 4:
        obj->scale = obj->scale + v->grow_step;
        if (v->full_scale <= obj->scale) {
            moby_set_state(obj, 1, 0);
            *(vu0_v4 *)&v->home_pos = *(vu0_v4 *)&obj->position;
        }
        obj->position.z = obj->position.z + 0.025000002f;
        break;
    case 0:
        if (v->has_target == 1) {
            if (obj->cur_seq != 1) {
                moby_anim_blend_us(obj, 1, 0, 10);
            }
            moby_set_state(obj, 3, 2);
            goto sw2;
        }
        if (v->unk_258 != 0 && timer_tick_short_us(&v->unk_254[2]) != 0) {
            moby_set_state(obj, 2, 1);
            v->unk_258 = 0;
            if (v->unk_250 < 0x12C) {
                v->unk_250 = rand_int_mp_us(0x1E0, 0x258);
            }
        }
        break;
    case 1:
        if (v->has_target == 1) {
            moby_set_state(obj, 3, 2);
            goto sw2;
        }
        if (v->unk_250 == 0) {
            moby_set_state(obj, 1, 0);
        }
        goto sw2;
    case 2:
        break;
    case 3:
        hit = enemy_knockback_update(obj, v->hit_block);
        if (v->health <= 0.0f && moby_guber_kind(obj) != 0) {
            ball_bot_explode_effects(obj);
            /* BUG: both branches do the same. */
            if (moby_guber_kind(obj) != 0) {
                r = explosion_spawn_us(&obj->position, 0, 10, 4, 5, 5, 10, 0, 0.8f, 3.0f, 2.0f, 2.0f,
                                      0, 1, 0, 0, 1, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            } else {
                r = explosion_spawn_us(&obj->position, 0, 10, 4, 5, 5, 10, 0, 0.8f, 3.0f, 2.0f, 2.0f,
                                      0, 1, 0, 0, 1, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
            if (r != 0) {
                r->unk_B8 = (s32)obj;
            }
            moby_guber_destroy_us(obj);
            moby_set_state(obj, 0x25, -1);
            obj->collision = 0;
            obj->mode_flags = (obj->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(obj, 1);
            return;
        }
        if ((hit & 2) != 0) {
            if (v->has_target == 1) {
                moby_set_state(obj, 3, 2);
                goto sw2;
            }
            moby_set_state(obj, 2, 1);
            v->unk_250 = rand_int_mp_us(0x244, 0x258);
        }
        break;
    }
sw2:
    st = obj->state;
    switch (st) {
    case 1:
        if (moby_state_entered(obj) != 0) {
            f = raycast_down_height_us(&obj->position, 0, 0, 0.5f);
            v->bob_height = obj->position.z - f - 0.5f;
        }
        v->bob_phase = angle_add_us(v->bob_phase, 0.008726646f);
        obj->position.z = v->home_pos.z + v->bob_height * fast_sin_us(v->bob_phase);
        goto post;
    case 2:
        goto post;
    case 3:
        if (moby_state_entered(obj) != 0) {
            walker_set_params(obj, 0.0125f, 0.3166667f, 0.0069813174f, 0.20943953f);
            *(vu0_v4 *)&v->goal = *(vu0_v4 *)&v->target_position;
            *(vu0_v4 *)&v->waypoint = *(vu0_v4 *)&v->target_position;
            *(vu0_v4 *)&v->goal2 = *(vu0_v4 *)&v->target_position;
            ball_bot_pick_waypoint(obj);
        }
        ball_bot_check_goal_line(obj);
        q = (u8 *)&v->target_position;
        tmp = *(vu0_v4 *)q;
        if (vec_distance_xy_us(&v->goal2, &tmp) > 1.0f) {
            *(vu0_v4 *)&v->waypoint = *(vu0_v4 *)&v->target_position;
            *(vu0_v4 *)&v->goal2 = *(vu0_v4 *)&v->target_position;
            ball_bot_pick_waypoint(obj);
            v->unk_2A4 = 0;
        }
        *(vu0_v4 *)&v->goal = *(vu0_v4 *)&v->target_position;
        if (v->unk_2A4 >= 6) {
            *(vu0_v4 *)&v->waypoint = *(vu0_v4 *)&v->target_position;
            *(vu0_v4 *)&v->goal2 = *(vu0_v4 *)&v->target_position;
            ball_bot_pick_waypoint(obj);
            v->unk_2A4 = 0;
        }
        walker_step_facing_point(obj, &v->waypoint);
        v->chase_frames = v->chase_frames + 1;
        if (moby_guber_kind(obj) != 0) {
            f = vec_distance_xy_us(&obj->position, q);
            if (f <= 1.4f || v->home_pos.z + 6.0f <= obj->position.z || v->chase_frames > D_001DB624_sda || v->unk_148 == 0) {
                r = explosion_spawn_us(&obj->position, 0, 10, 4, 5, 5, 10, 0, 0.8f, 3.0f, 2.0f, 2.0f,
                                      0, 1, 0, 0, 1, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                if (r != 0) {
                    r->unk_B8 = (s32)obj;
                }
                class_sound_play_mp(4, 0, obj, 0x109A);
                crate_debris_spawn_us(obj, 0x3F, &ranger_debris_pieces_us, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                moby_guber_destroy_us(obj);
                moby_set_state(obj, 0x25, -1);
                obj->collision = 0;
                obj->mode_flags = (obj->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop_mp(obj, 1);
                return;
            } else {
                tmp2 = *(vu0_v4 *)&obj->position;
                tmp2.z = tmp2.z + 0.5f;
                if (&v->target_moby->bsphere == 0) {
                    goto post;
                }
                if (v->target_moby->oclass != 0x107C && v->target_moby->oclass != 0x107E) {
                    goto post;
                }
                if (!(dist2_xy(&obj->position, &v->target_moby->position) < D_001DB620_sda)) {
                    goto post;
                }
                r = explosion_spawn_us(&obj->position, 0, 10, 4, 5, 5, 10, 0, 0.8f, 3.0f, 2.0f, 2.0f,
                                      0, 1, 0, 0, 1, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                if (r != 0) {
                    r->unk_B8 = (s32)obj;
                }
                class_sound_play_mp(4, 0, obj, 0x109A);
                crate_debris_spawn_us(obj, 0x3F, &ranger_debris_pieces_us, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                autoaim_table_remove(obj);
                moby_guber_destroy_us(obj);
                moby_set_state(obj, 0x25, -1);
                obj->collision = 0;
                obj->mode_flags = (obj->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop_mp(obj, 1);
                return;
            }
        } else {
            f = vec_distance_xy_us(&obj->position, q);
            if (f <= 1.1f || v->home_pos.z + 6.0f <= obj->position.z || (f32)D_001DB624_sda * 1.5f < (f32)v->chase_frames) {
                r = explosion_spawn_us(&obj->position, 0, 10, 4, 5, 5, 10, 0, 0.8f, 3.0f, 2.0f, 2.0f,
                                      0, 1, 0, 0, 1, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                if (r != 0) {
                    r->unk_B8 = (s32)obj;
                }
                class_sound_play_mp(4, 0, obj, 0x109A);
                crate_debris_spawn_us(obj, 0x3F, &ranger_debris_pieces_us, 3.0f, 7.0f, 4.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                moby_guber_destroy_us(obj);
                net_msg_send_destroy_us(uid);
                moby_set_state(obj, 0x25, -1);
                obj->collision = 0;
                obj->mode_flags = (obj->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop_mp(obj, 1);
                return;
            }
        }
        goto post;
    }
post:
    ball_bot_tick_timers(obj);
range:
    if (obj->position.x < 2.0f || 1021.0f < obj->position.x || obj->position.y < 2.0f || 1021.0f < obj->position.y ||
        obj->position.z < 2.0f || 1021.0f < obj->position.z) {
        moby_guber_destroy_us(obj);
        net_msg_send_destroy_us(uid);
        moby_set_state(obj, 0x25, -1);
        obj->collision = 0;
        obj->mode_flags = (obj->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(obj, 1);
    }
    return;
}
/* localdecomp:end func_L40_003EBEC8 */
