#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l19_001df800.h"
#include "names/levels/single/d_l19_001e2100.h"
#include "names/variants/levels/shared/gameplay/gadgebot_update.h"

typedef struct { u8 pad[0x330]; s32 ids[8]; } GadgebotSocketGroups;

typedef struct {
    u8 pad[0x330];
    s32 ids[8];
} GadgebotMountGroups;

typedef struct {
    u8 pad[0x330];
    s32 ids[8];
} GadgebotLiftGroups;

typedef struct {
    u8 pad[0x330];
    s32 ids[8];
} GadgebotDeviceGroups;

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) t1v;
typedef t1v t0v;

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00332360;
typedef struct {
    u8 pad0[0x350];
    s32 w350;
    u8 pad354[4];
    u8 *p358;
    u8 pad35C[4];
    s32 command_cooldown;
} GadgebotCommandVars;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0xF];
    unsigned long d30;
    u8 pad38[0x30];
    GadgebotCommandVars *p68;
    u8 pad6C[0x29];
    u8 b95;
    u8 pad96[2];
    s32 w98;
    u8 pad9C[0xE];
    s16 hAA;
} GadgebotCommandMoby;
typedef struct {
    u8 pad0[0x25C0];
    s32 w25C0;
    u8 pad25C4[0x286C - 0x25C4];
    s32 w286C;
} GadgebotHero;

/* localdecomp:start func_L19_00331380 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    u8 b10;
} GadgebotSequence;

typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x44 - 0x14];
    u16 h44;
    u8 pad46[0x48 - 0x46];
    GadgebotSequence *a48;
    u8 pad4C[0x50 - 0x4C];
    GadgebotSequence *a50;
    GadgebotSequence *a54;
} GadgebotClass;

typedef struct GadgebotMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    GadgebotClass *cls;
    u8 pad28[0x34 - 0x28];
    u16 h34;
    u8 pad36[0x42 - 0x36];
    u8 b42;
    u8 b43;
    u8 pad44[0x60 - 0x44];
    u8 b60;
    u8 pad61[0x68 - 0x61];
    void *pv;
    u8 pad6C[0x95 - 0x6C];
    u8 command;
    u16 state_timer;
    s32 w98;
    u8 pad9C[0xAA - 0x9C];
    s16 class_id;
    u8 padAC[0xC0 - 0xAC];
    f32 mtx[12];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} GadgebotMoby;

typedef struct {
    u8 pad0[0x80];
    u8 b80[0x140 - 0x80];
    f32 f140;
    f32 f144;
    u8 pad148[0x164 - 0x148];
    f32 f164;
    u8 pad168[0x170 - 0x168];
    f32 f170;
    f32 f174;
    u8 pad178[0x1C0 - 0x178];
    s32 w1C0;
    u8 pad1C4[0x1C8 - 0x1C4];
    s32 w1C8;
    u8 pad1CC[0x1D4 - 0x1CC];
    s32 w1D4;
    u8 pad1D8[0x1E0 - 0x1D8];
    vu0_v4 velocity;
    u8 pad1F0[0x218 - 0x1F0];
    s32 w218;
    u8 pad21C[0x354 - 0x21C];
    GadgebotMoby *pod;
    GadgebotMoby *target;
    u8 pad35C[0x364 - 0x35C];
    f32 f364;
    u8 pad368[0x36C - 0x368];
    u8 t36C[4];
    s32 w370;
    s32 w374;
    s32 w378;
    s32 w37C;
    u8 pad380[0x384 - 0x380];
    f32 f384;
    f32 f388;
    u8 b38C[0x3A0 - 0x38C];
    f32 f3A0;
    u8 pad3A4[0x3C0 - 0x3A4];
    vu0_v4 move_target;
} GadgebotVars;

extern GadgebotHero hero;
extern u8 hero_position_short[];
extern s32 level_current;
extern s32 D_001A80A8[];
extern s32 frame_counter;
extern s32 gadgebot_next_respawn_frame;
extern s32 coll_hit_moby[];
extern s32 level_chunk_is_current_at(void *);
extern void gadgebot_status_update(void *);
extern void help_show(s32, s32);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 enemy_knockback_update(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove(void *);
extern s32 moby_is_triggered(void *);
extern void moby_set_triggered(void *, s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void gadgebot_idle(u8 *);
extern void gadgebot_set_move_target(u8 *, vu0_v4);
extern f32 dist2_xy(u8 *, u8 *);
extern void gadgebot_walk(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern s32 timer_tick(void *);
extern void gadgebot_socket_front_point(void *, void *);
extern f32 angle_between(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern int gadgebot_is_closest(u8 *, u8 *);
extern s32 gadgebot_socket_bots_needed(u8 *);
extern void gadgebot_socket_accept_bot(void *, void *);
extern void vec_to_moby_space(u8 *, float *, float *, int);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern u8 *gadgebot_find_enemy(u8 *);
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 anim_frame_reached(void *, f32);
extern void ball_damage_pushed_at_joint(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 walker_step_in_place(void *);
extern void moby_get_end_points(u8 *, void *, void *);
extern f32 moby_anim_frame_number(void *);
extern f32 vec_move_towards(f32, u8 *, u8 *);
extern s32 gadgebot_target_occupied(u8 *);
extern s32 moby_cuboid_has_point(u8 *, u8 *);
extern void gadgebot_dismount(u8 *);
extern void vec_clamp_length(void *, f32);
extern void gadgebot_side_point(void *, void *, void *);
extern void moby_point_position(void *, s32, void *);
extern void gadgebot_set_target_height(void *, f32);
extern void moby_front_point_2(void *, void *);
extern void moby_front_point(void *, void *);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern u8 *gadgebot_find_respawn();
extern s32 class_9bb_call_first_handler(void *, void *, void *, s32, s32);
extern void gadgebot_frame_end(u8 *);
extern void moby_env_transition_apply(void *);

#define HERO_00331380 ((u8 *)&D_1A4BE0)

/* Main update of a Gadgebot. It runs only while the hero is in one of the two bodies that
   command them (classes 0x57 and 0x18B2), handles the current command and state (following,
   waiting, fighting, filling sockets, riding, lifting, operating, being thrown, respawning),
   then does the common per-frame work. */
void gadgebot_update(GadgebotMoby *moby) {
    GadgebotVars *pvars;

    if (level_chunk_is_current_at(&moby->pos) == 0) {
        return;
    }
    pvars = moby->pv;
    gadgebot_status_update(moby);
    {
        u8 *ratchet = HERO_00331380;
        GadgebotMoby *h = *(GadgebotMoby **)(ratchet + 0x25C0);
        if (h->class_id != 0x57 && h->class_id != 0x18B2) {
            return;
        }
    }
    switch (moby->command) {
    case 0:
        break;
    case 1:
        if (level_current == 0x1B || level_current == 8) {
            s32 t = D_001A80A8[0];
            s32 k = 1 << level_current;
            if ((t & k) == 0) {
                help_show(0xB93, 0x36);
            }
        }
        if (moby_substate_entered(moby)) {
            walker_set_params(moby, 0.0024f, 0.060000002f, 0.0050265486f, 0.12566371f);
            pvars->f164 = 0.008f;
            pvars->f174 = 0.5f;
        }
        break;
    case 2:
        if (moby_substate_entered(moby)) {
            walker_set_params(moby, 0.004f, 0.10000001f, 0.010053097f, 0.25132743f);
            pvars->f164 = 0.008f;
            pvars->f174 = 0.0f;
        }
        break;
    case 3:
        if (moby_substate_entered(moby)) {
            walker_set_params(moby, 0.0024f, 0.060000002f, 0.010053097f, 0.25132743f);
            pvars->f164 = 0.008f;
            pvars->f174 = 0.1f;
        }
        break;
    case 4:
        if (moby_substate_entered(moby)) {
            walker_set_params(moby, 0.0024f, 0.060000002f, 0.0050265486f, 0.12566371f);
            pvars->f164 = 0.0024f;
            pvars->f174 = 0.4f;
        }
        break;
    case 5:
        if (moby_substate_entered(moby)) {
            walker_set_params(moby, 0.0024f, 0.060000002f, 0.0050265486f, 0.12566371f);
            pvars->f164 = 0.0024f;
            pvars->f174 = 0.05f;
        }
        break;
    case 6:
        if (moby_substate_entered(moby)) {
            walker_set_params(moby, 0.0024f, 0.060000002f, 0.010053097f, 0.25132743f);
            pvars->f164 = 0.0072000003f;
            pvars->f174 = 0.05f;
        }
        break;
    case 8: {
        s32 r = enemy_knockback_update(moby, pvars->b80);
        if (r & 1) {
            moby_remove(moby);
            return;
        }
        if (r & 2) {
            moby_set_state((u8 *)moby, 2, 0);
        }
        break;
    }
    }
    /* States: 1 in its pod, 2 and 4 idle near the hero, 3 following, 5 stepping aside, 6
       answering, 8 to 10 attacking, 11 and 12 entering a socket, 13 to 16 riding a mount, 17 to
       20 working a device, 21 falling, 23 destroyed until it respawns. */
    switch (moby->state) {
    case 1:
        if (pvars->pod != 0 && moby_is_triggered(pvars->pod)) {
            moby_set_state((u8 *)moby, 4, 1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            if (moby->b43 != 0) {
                moby_anim_blend((u8 *)moby, 0, rand_below(moby->cls->a48->b10), 0xC);
            }
            pvars->w370 = 2;
            pvars->f174 = 0.5f;
            pvars->w374 = (rand_int(0x3C, 0x78) * 5 + 2) / 6;
            pvars->w378 = 0;
            pvars->w37C = 0;
        }
        gadgebot_idle((u8 *)moby);
        break;
    case 4:
        if (moby_state_entered(moby)) {
            if (moby->b43 != 0) {
                moby_anim_blend((u8 *)moby, 0, rand_below(moby->cls->a48->b10), 0xC);
            }
            pvars->w370 = 2;
            pvars->f174 = 0.5f;
            {
                u8 *ratchet = HERO_00331380;
                pvars->target = *(GadgebotMoby **)(ratchet + 0x25C0);
            }
        }
        {
            {
                vu0_v4 cam = *(vu0_v4 *)hero_position_short;
                gadgebot_set_move_target((u8 *)moby, cam);
            }
        }
        if (dist2_xy((u8 *)&pvars->move_target, (u8 *)&moby->pos) > 9.0f) {
            moby_set_state((u8 *)moby, 3, -1);
            break;
        }
        gadgebot_idle((u8 *)moby);
        break;
    case 3: {
        f32 d;
        if (moby_state_entered(moby)) {
            if (moby->b43 != 2) {
                moby_anim_blend((u8 *)moby, 2, rand_below(moby->cls->a50->b10), 8);
            }
            pvars->f174 = 0.5f;
            {
                u8 *ratchet = HERO_00331380;
                pvars->target = *(GadgebotMoby **)(ratchet + 0x25C0);
            }
        }
        {
            {
                vu0_v4 cam = *(vu0_v4 *)hero_position_short;
                gadgebot_set_move_target((u8 *)moby, cam);
            }
        }
        gadgebot_walk(moby);
        d = dist2_xy((u8 *)&pvars->move_target, (u8 *)&moby->pos);
        if (d < 1.0f || (pvars->w1C0 >= 0x65 && d < 9.0f)) {
            moby_set_state((u8 *)moby, 4, -1);
        }
        break;
    }
    case 5:
        if (moby_state_entered(moby)) {
            if (moby->b43 != 2) {
                moby_anim_blend((u8 *)moby, 2, rand_below(moby->cls->a50->b10), 0x11);
            }
            pvars->f174 = 0.1f;
            pvars->move_target.x = fast_cos(pvars->f364);
            pvars->move_target.y = fast_sin(pvars->f364);
            pvars->move_target.z = 0.0f;
            vec_add_ab(&pvars->move_target, &pvars->move_target, &moby->pos);
        }
        gadgebot_walk(moby);
        if (moby->state_timer >= 0x1A) {
            moby_set_state((u8 *)moby, 4, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby)) {
            switch (moby->class_id) {
            case 0x93C:
            case 0x940:
                if (moby->b43 != 3) {
                    moby_anim_blend((u8 *)moby, 3, 0, 0x11);
                }
                break;
            case 0xA59:
                if (moby->b43 != 3) {
                    moby_anim_blend((u8 *)moby, 3, 0, 0x11);
                }
                break;
            }
        }
        {
            u8 *ratchet = HERO_00331380;
            walker_turn_towards(moby, fast_atan2(*(f32 *)(ratchet + 0x80) - moby->pos.x, *(f32 *)(ratchet + 0x84) - moby->pos.y));
        }
        if (moby->b60 & 2) {
            moby_set_state((u8 *)moby, 4, -1);
        }
        break;
    case 7:
        if (moby_state_entered(moby)) {
            pvars->f174 = 0.1f;
        }
        if (pvars->f174 < vec_distance_xy(&moby->pos, &pvars->move_target)) {
            if (moby->b43 != 2) {
                moby_anim_blend((u8 *)moby, 2, rand_below(moby->cls->a50->b10), 8);
            }
            gadgebot_walk(moby);
        } else {
            if (moby->b43 != 0) {
                moby_anim_blend((u8 *)moby, 0, rand_below(moby->cls->a48->b10), 0x11);
            }
        }
        if (timer_tick(pvars->t36C)) {
            moby_set_state((u8 *)moby, 4, -1);
        }
        break;
    case 11: {
        {
            vu0_v4 v;
            f32 a;
            GadgebotMoby *t;
            if (moby_state_entered(moby)) {
                if (moby->b43 != 2) {
                    moby_anim_blend((u8 *)moby, 2, rand_below(moby->cls->a50->b10), 8);
                }
            }
            gadgebot_socket_front_point(pvars->target, &v);
            t = pvars->target;
            a = angle_between(t->fF8, fast_atan2(moby->pos.x - t->pos.x, moby->pos.y - t->pos.y));
            if (fabs_asm(a) > 1.0471976f) {
                f32 d = vec_distance_xy(&pvars->target->pos, &v);
                f32 h = a * 0.5f;
                pvars->move_target.x = fast_cos(angle_add(pvars->target->fF8, h)) * d;
                pvars->move_target.y = fast_sin(angle_add(pvars->target->fF8, h)) * d;
                pvars->move_target.z = 0.0f;
                vec_add_ba(&pvars->move_target, &pvars->move_target, &pvars->target->pos);
            } else {
                pvars->move_target = v;
            }
            if ((frame_counter & 3) == (((s32)moby >> 8) & 3)) {
                if (gadgebot_is_closest((u8 *)moby, (u8 *)&v)) {
                    pvars->f140 = 0.05f;
                } else {
                    pvars->f140 = 0.1f;
                }
            }
            gadgebot_walk(moby);
            if (!gadgebot_socket_bots_needed((u8 *)pvars->target) || pvars->w1C0 >= 0x65) {
                pvars->f140 = 0.1f;
                moby_set_state((u8 *)moby, 4, 1);
            } else if (dist2_xy((u8 *)&moby->pos, (u8 *)&v) <= pvars->f174 * pvars->f174) {
                moby_set_state((u8 *)moby, 0xC, -1);
            }
        }
        break;
    }
    case 12:
        if (moby_state_entered(moby)) {
            gadgebot_socket_accept_bot(pvars->target, moby);
            pvars->f170 = 0.17453292f;
            pvars->f174 = 0.0f;
            vec_to_moby_space((u8 *)pvars->target, (float *)&pvars->velocity, (float *)&pvars->velocity, 0);
            pvars->velocity.y = 0.0f;
            vec_rotate_by_matrix(&pvars->velocity, &pvars->velocity, pvars->target->mtx);
            pvars->f140 = 0.0f;
            pvars->f144 = 0.0f;
        }
        pvars->move_target = pvars->target->pos;
        gadgebot_walk(moby);
        if (vec_distance_xy(&moby->pos, &pvars->target->pos) < 0.1f) {
            moby_remove(moby);
            return;
        }
        break;
    case 8: {
        GadgebotMoby *t;
        if (moby_state_entered(moby)) {
            if (moby->b43 != 3) {
                moby_anim_blend((u8 *)moby, 3, rand_below(moby->cls->a54->b10), 8);
            }
        }
        t = pvars->target;
        if (t == 0 || t->state == 0xFE || t->state == 0xFD || (frame_counter & 7) == (((s32)moby >> 8) & 7)) {
            pvars->target = (GadgebotMoby *)gadgebot_find_enemy((u8 *)moby);
            if (pvars->target == 0) {
                moby_set_state((u8 *)moby, 0xA, -1);
                break;
            }
        }
        pvars->move_target = pvars->target->pos;
        gadgebot_walk(moby);
        if ((frame_counter & 3) == (((s32)moby >> 8) & 3)) {
            vu0_v4 a;
            vu0_v4 b;
            a = moby->pos;
            a.z = a.z + 0.2f;
            vec_scale(&b, moby->mtx, 0.4f);
            vec_add_ab(&b, &b, &moby->pos);
            b.z = b.z + 0.2f;
            if (coll_line(&a, &b, 0, moby, 0) && coll_hit_moby[0] == (s32)pvars->target) {
                moby_set_state((u8 *)moby, 9, -1);
            }
        }
        break;
    }
    case 9:
        if (moby_state_entered(moby)) {
            if (moby->b43 != 4) {
                moby_anim_blend((u8 *)moby, 4, 0, 8);
            }
        } else if (anim_frame_reached(moby, 14.0f)) {
            ball_damage_pushed_at_joint((u8 *)moby, 1, 0.4f, 0x10000, 4.0f, 1.0f, 0, 1, 0);
        } else if (moby->b60 & 2) {
            pvars->target = (GadgebotMoby *)gadgebot_find_enemy((u8 *)moby);
            if (pvars->target != 0) {
                moby_set_state((u8 *)moby, 8, -1);
            } else {
                moby_set_state((u8 *)moby, 0xA, -1);
            }
        } else {
            walker_step_in_place(moby);
        }
        break;
    case 10:
        if (moby_state_entered(moby)) {
            if (moby->b43 != 0) {
                moby_anim_blend((u8 *)moby, 0, rand_below(moby->cls->a48->b10), 0xC);
            }
        }
        if ((frame_counter & 7) == (((s32)moby >> 8) & 7)) {
            pvars->target = (GadgebotMoby *)gadgebot_find_enemy((u8 *)moby);
        }
        gadgebot_idle((u8 *)moby);
        if (pvars->target != 0) {
            moby_set_state((u8 *)moby, 8, -1);
        } else if (moby->state_timer >= 0xFB) {
            moby_set_state((u8 *)moby, 4, 1);
        }
        break;
    case 13: {
        {
            vu0_v4 a;
            vu0_v4 b;
            f32 d;
            if (moby_state_entered(moby)) {
                if (moby->b43 != 2) {
                    moby_anim_blend((u8 *)moby, 2, rand_below(moby->cls->a50->b10), 8);
                }
            }
            moby_get_end_points((u8 *)pvars->target, &a, &b);
            d = dist2_xy((u8 *)&moby->pos, (u8 *)&a);
            if (d < dist2_xy((u8 *)&moby->pos, (u8 *)&b)) {
                pvars->move_target = a;
            } else {
                pvars->move_target = b;
            }
            gadgebot_walk(moby);
            if (pvars->w1D4 & 0x80) {
                moby_set_state((u8 *)moby, 0xE, -1);
            }
        }
        break;
    }
    case 14:
        if (moby_state_entered(moby)) {
            if (moby->b43 != 4) {
                moby_anim_blend((u8 *)moby, 4, 0, 8);
            }
            moby->w98 = 0;
            vec_sub_ab(&pvars->move_target, &pvars->move_target, &pvars->target->pos);
            vec_to_moby_space((u8 *)pvars->target, (float *)&pvars->move_target, (float *)&pvars->move_target, 0);
            pvars->move_target.y = 0.0f;
            if (pvars->move_target.x < pvars->move_target.y) {
                pvars->move_target.x = -3.8f;
            } else {
                pvars->move_target.x = 3.8f;
            }
            vec_rotate_by_matrix(&pvars->move_target, &pvars->move_target, pvars->target->mtx);
            vec_add_ab(&pvars->move_target, &pvars->move_target, &pvars->target->pos);
        }
        {
            GadgebotMoby *t = pvars->target;
            walker_turn_towards(moby, fast_atan2(t->pos.x - moby->pos.x, t->pos.y - moby->pos.y));
        }
        if (moby_anim_frame_number(moby) > 11.0f) {
            vec_move_towards(0.16000001f, (u8 *)&moby->pos, (u8 *)&pvars->move_target);
        }
        if (moby->b60 & 2) {
            moby_set_state((u8 *)moby, 0xF, -1);
            if (moby->b43 != 5) {
                moby_anim_blend((u8 *)moby, 5, 0, 5);
            }
            moby_set_triggered(pvars->target, 1);
        }
        break;
    case 15:
        if (moby_state_entered(moby)) {
            pvars->w1C8 = 0;
        }
        if (dist2_xy(hero_position_short, (u8 *)&pvars->target->pos) > 144.0f) {
            if (!gadgebot_target_occupied((u8 *)moby) && !moby_cuboid_has_point((u8 *)pvars->target, hero_position_short)) {
                gadgebot_dismount((u8 *)moby);
            }
        }
        break;
    case 16: {
        {
            vu0_v4 d;
            vec_sub_ba(&d, &pvars->move_target, &moby->pos);
            vec_clamp_length(&d, 0.50000006f);
            vec_add_ab(&moby->pos, &moby->pos, &d);
            if (moby->b42 == moby->b43) {
                moby->pos = pvars->move_target;
                moby_set_state((u8 *)moby, 6, 1);
            }
        }
        break;
    }
    case 17:
        if (moby_state_entered(moby)) {
            if (moby->b43 != 2) {
                moby_anim_blend((u8 *)moby, 2, rand_below(moby->cls->a50->b10), 8);
            }
        }
        gadgebot_side_point(pvars->target, &moby->pos, &pvars->move_target);
        gadgebot_walk(moby);
        if (pvars->w1D4 & 0x80) {
            moby_set_state((u8 *)moby, 0x12, -1);
            moby_set_triggered(pvars->target, 1);
        }
        break;
    case 18:
        if (moby_state_entered(moby)) {
            if (moby->b43 != 4) {
                moby_anim_blend((u8 *)moby, 4, 0, 8);
            }
        }
        {
            GadgebotMoby *t = pvars->target;
            walker_turn_towards(moby, fast_atan2(t->pos.x - moby->pos.x, t->pos.y - moby->pos.y));
        }
        if (moby->b42 == moby->b43) {
            if (moby_anim_frame_number(moby) >= 10.0f) {
                vu0_v4 a;
                moby_point_position(moby, 2, &a);
                gadgebot_set_target_height(pvars->target, a.z - moby->pos.z);
            }
            if (moby->b60 & 2) {
                moby_set_state((u8 *)moby, 6, 1);
                moby_set_triggered(pvars->target, 0);
            }
        }
        break;
    case 19:
        if (moby_state_entered(moby)) {
            if (moby->b43 != 2) {
                moby_anim_blend((u8 *)moby, 2, rand_below(moby->cls->a50->b10), 8);
            }
        }
        switch (pvars->target->class_id) {
        case 0xB10:
            moby_front_point_2(pvars->target, &pvars->move_target);
            break;
        case 0xF4D:
            moby_front_point(pvars->target, &pvars->move_target);
            break;
        }
        gadgebot_walk(moby);
        if (pvars->w1D4 & 0x80) {
            moby_set_state((u8 *)moby, 0x14, -1);
        }
        break;
    case 20:
        if (moby_state_entered(moby)) {
            if (moby->b43 != 5) {
                moby_anim_blend((u8 *)moby, 5, 0, 8);
            }
        }
        {
            GadgebotMoby *t = pvars->target;
            walker_turn_towards(moby, fast_atan2(t->pos.x - moby->pos.x, t->pos.y - moby->pos.y));
        }
        if (moby->b60 & 2) {
            moby_set_state((u8 *)moby, 6, 1);
        } else if (anim_frame_reached(moby, 20.0f)) {
            moby_set_triggered(pvars->target, 1);
        }
        break;
    case 21: {
        {
            vu0_v4 a;
            vu0_v4 b;
            vu0_v4 c;
            f32 h;
            vec_add_ba(&moby->pos, &moby->pos, &pvars->velocity);
            qzero(&a);
            qzero(&b);
            switch (moby->class_id) {
            case 0x940:
                b.z = 0.8f;
                a.z = 0.8f;
                break;
            case 0x964:
                b.z = 0.3f;
                a.z = 0.3f;
                break;
            case 0x93C:
            default:
                b.z = 0.8f;
                a.z = 0.8f;
                break;
            }
            vec_rotate_by_matrix(&a, &a, moby->mtx);
            if (pvars->velocity.z < 0.0f) {
                pvars->velocity.z = pvars->velocity.z - pvars->f388;
                if (0.0f < moby->fF4) {
                    approach_eased(&moby->fF4, pvars->b38C, 0.0f, 0.010053097f, 0.010053097f, 0.50265485f);
                } else {
                    moby->fF4 = angle_sub(moby->fF4, 0.50265485f);
                }
                if (moby->pos.z < pvars->f3A0) {
                    f32 g = raycast_down_height_front(&moby->pos, 0, 0, 0.5f);
                    if (moby->pos.z <= g) {
                        moby->pos.z = g;
                        moby_set_state((u8 *)moby, 4, 1);
                    }
                }
            } else {
                pvars->velocity.z = pvars->velocity.z - pvars->f384;
                moby->fF4 = angle_sub(moby->fF4, 0.50265485f);
            }
            mat3_from_euler_vu0(moby->mtx, &moby->fF0);
            vec_rotate_by_matrix(&b, &b, moby->mtx);
            vec_sub_ba(&c, &a, &b);
            vec_add_ab(&moby->pos, &moby->pos, &c);
        }
        break;
    }
    case 23:
        if ((frame_counter & 0x3F) == (((s32)moby >> 8) & 0x3F) && gadgebot_next_respawn_frame < frame_counter) {
            vu0_v4 a;
            vu0_v4 b;
            GadgebotMoby *t = (GadgebotMoby *)gadgebot_find_respawn(moby, &a, &b);
            if (t != 0) {
                moby->h34 &= 0xFFBE;
                moby->h34 |= moby->cls->h44 & 0x1000;
                moby->w98 = moby->cls->w10;
                qzero(&pvars->velocity);
                pvars->w218 = -1;
                gadgebot_next_respawn_frame = frame_counter + 0x32;
                if (t->class_id == 0x1BB2) {
                    moby_set_state((u8 *)moby, 1, 0);
                    moby_set_triggered(t, 0);
                    pvars->pod = t;
                    moby->pos = t->pos;
                    *(GadgebotMoby **)t->pv = moby;
                } else {
                    moby_set_state((u8 *)moby, 4, 1);
                    class_9bb_call_first_handler(moby, &a, &b, 0, 0);
                }
            }
        }
        break;
    }
    gadgebot_frame_end((u8 *)moby);
    moby_env_transition_apply(moby);
}
/* localdecomp:end func_L19_00331380 */

/* localdecomp:start func_L19_00332948 */
extern s32 frame_counter_00332948;
__asm__(".extern D_L19_001DF240_00332948, 4");
extern s32 gadgebot_last_destroy_frame, gadgebot_destroy_interval;
__asm__(".extern D_L19_001DCBD4, 4");
__asm__(".extern D_L19_001DCBD8, 4");
extern u8 game_cameras[];
extern u8 hero_position_short[];
extern u16 D_L19_001DF42A_00332948[4];
__asm__(".extern D_L19_001DF42A_00332948, 16");
extern u16 D_L19_001DF430_00332948[4];
__asm__(".extern D_L19_001DF430_00332948, 16");
extern void gadgebot_init(u8 *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(u8 *);
extern void gadgebot_list_add(u8 *);
extern s32 damage_queue_get(void *, s32, s32);
extern void explosion_l04_spawn(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern f32 vec_distance_xy(void *, void *);
extern void gadgebot_apply_command(GadgebotCommandMoby *);

/* Per-frame checks for a Gadgebot: sets it up on its first frame, destroys it when it is hit or
   falls below its kill height, counts nearby bots by class, and then applies the hero's command. */
void gadgebot_status_update(void *moby_arg) {
    u8 *moby = (u8 *)moby_arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    s32 frames_since_last;

    if (moby[0x20] == 0) {
        gadgebot_init(moby);
    }
    if (moby[0x20] != 0x17 && (*(unsigned long *)(moby + 0x30) & 0x104100000000ul) == 0x4100000000ul && *(s32 *)(moby + 0x98) == 0) {
        u8 *def = *(u8 **)(moby + 0x24);
        u16 f = *(u16 *)(moby + 0x34) & 0xFFBE;
        *(u16 *)(moby + 0x34) = f;
        *(u16 *)(moby + 0x34) = f | (*(u16 *)(def + 0x44) & 0x1000);
        *(s32 *)(moby + 0x98) = *(s32 *)(def + 0x10);
    }
    if (moby[0x31] != 0) {
        if (vec_distance_squared(game_cameras, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
    if (moby[0x20] >= 2 && moby[0x95] != 4 && moby[0x20] != 1) {
        gadgebot_list_add(moby);
    }
    hit = (u8 *)damage_queue_get(moby, 1, 0);
    if (hit == 0 && !(*(f32 *)(moby + 0x18) <= *(f32 *)(pvars + 0x3BC))) {
        goto after;
    }
    if ((*(unsigned long *)(moby + 0x30) & 0x104100000000ul) == 0x4100000000ul && *(s32 *)(moby + 0x98) == 0) {
        goto after;
    }
    if (!(*(f32 *)(moby + 0x18) <= *(f32 *)(pvars + 0x3BC))) {
        u8 *other;
        if (hit == 0 || (other = *(u8 **)(hit + 0x20)) == 0 || *(s16 *)(other + 0xAA) != 0x1A8E) {
            frames_since_last = abs_asm(gadgebot_last_destroy_frame - frame_counter_00332948);
            if (!(gadgebot_destroy_interval < frames_since_last)) {
                moby[0xA8] = 0xFF;
                goto after;
            }
        }
    }
    gadgebot_last_destroy_frame = frame_counter_00332948;
    explosion_l04_spawn(moby + 0x10, 0, 5, 5, 5, 10, 20, 0, 1, 0, 0, 0, 0.25f, 20.0f);
    if (*(s16 *)(moby + 0xAA) == 0x964) {
        func_L01_00451FE0(moby, 15, pvars + 0x1E0, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35,
                          1.0f, 1.0f, 0, 3);
    }
    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
    moby_sounds_stop(moby, 1);
    moby_set_state(moby, 0x17, 0);
    moby[0xA8] = 0xFF;
after:
    if (moby[0x95] == 4) {
        D_L19_001DF42A_00332948[2]++;
    }
    if (!((*(unsigned long *)(moby + 0x30) & 0x104100000000ul) == 0x4100000000ul && *(s32 *)(moby + 0x98) == 0) && moby[0x20] != 1) {
        if (vec_distance_xy(moby + 0x10, hero_position_short) < 16.0f) {
            D_L19_001DF42A_00332948[1]++;
            switch (*(s16 *)(moby + 0xAA)) {
            case 0x940:
                D_L19_001DF42A_00332948[3]++;
                break;
            case 0x93C:
                D_L19_001DF430_00332948[1]++;
                break;
            case 0xA59:
                D_L19_001DF430_00332948[2]++;
                break;
            }
        }
    }
    gadgebot_apply_command((GadgebotCommandMoby *)moby);
}
/* localdecomp:end func_L19_00332948 */

/* localdecomp:start func_L19_00332D38 */
/* PAL port of the NTSC-U match src/us/levels/func_L19_00332360.c */


extern GadgebotHero hero;
extern s32 coll_hit_moby[];
extern f32 dist2_xy(u8 *, u8 *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern u8 *gadgebot_find_socket(u8 *);
extern u8 *gadgebot_find_mount(u8 *a0);
extern u8 *gadgebot_find_liftable(u8 *arg0);
extern u8 *gadgebot_find_device(u8 *a0);
extern s32 gadgebot_target_occupied(u8 *a0);
extern void gadgebot_dismount(u8 *obj);

/* Applies the command the hero is giving (hero +0x286C) to a Gadgebot that is free to take it,
   switching its state and, for the special kinds, finding the object to work on. */
void gadgebot_apply_command(GadgebotCommandMoby *moby) {
    GadgebotCommandVars *pvars;
    s32 command;
    f32 dist_sq;
    u8 *target;
    V4_00332360 from;
    V4_00332360 to;

    command = hero.w286C;
    pvars = moby->p68;
    if (command == 0) {
        return;
    }
    if (moby->b20 == 0xC) {
        return;
    }
    if (moby->b95 == 7) {
        return;
    }
    if ((moby->d30 & 0x104100000000ul) == 0x4100000000ul) {
        if (moby->w98 == 0) {
            return;
        }
    }
    if (pvars->command_cooldown != 0) {
        return;
    }
    if (moby->b95 == 4 && command != 6) {
        return;
    }
    if (moby->b95 == 5 && command != 5) {
        return;
    }
    if (moby->b20 == 1) {
        if (pvars->w350 == 0) {
            return;
        }
        if (command != 1) {
            return;
        }
        dist_sq = dist2_xy((u8 *)&hero + 0x80, (u8 *)moby + 0x10);
        if (dist_sq < 144.0f) {
            from = *(V4_00332360 *)((u8 *)moby + 0x10);
            to = *(V4_00332360 *)((u8 *)&hero + 0x80);
            from.z = from.z + 1.0f;
            to.z = to.z + 1.0f;
            if (coll_line(&from, &to, 0, moby, 0) == 0 || coll_hit_moby[0] == hero.w25C0) {
                moby_set_state(moby, 4, 1);
            }
        }
        return;
    }
    switch (command) {
    case 1:
        if (moby->b95 != 1) {
            moby_set_state(moby, 3, 1);
        } else if (moby->b20 != 3) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby->b95 != 2 && moby->hAA == 0x964) {
            moby_set_state(moby, 10, 2);
        }
        break;
    case 2:
        if (moby->b95 != 0) {
            moby_set_state(moby, 2, 0);
        }
        break;
    case 4:
        if (moby->hAA == 0x964) {
            pvars->command_cooldown = 25;
            if (moby->b95 != 3) {
                target = gadgebot_find_socket((u8 *)moby);
                pvars->p358 = target;
                if (target != 0) {
                    moby_set_state(moby, 11, 3);
                }
            }
        }
        break;
    case 6:
        if (moby->hAA == 0x940) {
            pvars->command_cooldown = 25;
            if (moby->b95 != 4) {
                target = gadgebot_find_mount((u8 *)moby);
                pvars->p358 = target;
                if (target != 0) {
                    moby_set_state(moby, 13, 4);
                }
            } else if (moby->b20 == 0xD) {
                moby_set_state(moby, 4, 1);
            } else if (moby->b20 == 0xF) {
                if (gadgebot_target_occupied((u8 *)moby) == 0) {
                    gadgebot_dismount((u8 *)moby);
                }
            }
        }
        break;
    case 5:
        if (moby->hAA == 0x93C) {
            pvars->command_cooldown = 25;
            if (moby->b95 != 5) {
                target = gadgebot_find_liftable((u8 *)moby);
                pvars->p358 = target;
                if (target != 0) {
                    moby_set_state(moby, 17, 5);
                }
            } else if (moby->b20 != 0x12) {
                moby_set_triggered(pvars->p358, 0);
                pvars->p358 = 0;
                moby_set_state(moby, 4, 1);
            }
        }
        break;
    case 7:
        if (moby->hAA == 0xA59) {
            pvars->command_cooldown = 25;
            if (moby->b95 != 6) {
                target = gadgebot_find_device((u8 *)moby);
                pvars->p358 = target;
                if (target != 0) {
                    moby_set_state(moby, 19, 6);
                }
            } else if (moby->b20 != 0x14) {
                moby_set_triggered(pvars->p358, 0);
                pvars->p358 = 0;
                moby_set_state(moby, 4, 1);
            }
        }
        break;
    case 8:
        if (moby->hAA == 0x964) {
            if (moby->b95 != 1) {
                moby_set_state(moby, 4, 1);
            }
        } else {
            moby_set_state(moby, 6, 1);
        }
        break;
    }
}
/* localdecomp:end func_L19_00332D38 */

/* localdecomp:start func_L19_00333160 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[2];
    u8 b38;
    u8 pad39[0x140 - 0x39];
    f32 f140;
    f32 f144;
    f32 f148;
    f32 f14C;
    f32 f150;
    u8 pad154[0x16C - 0x154];
    f32 f16C;
    f32 f170;
    f32 f174;
    u8 pad178[0x188 - 0x178];
    u8 *p188;
    u8 *p18C;
    u8 pad190[0x230 - 0x190];
    u8 a230[0x80];
    u8 a2B0[0xA0];
    s32 w350;
    u8 pad354[4];
    s32 w358[14];
    u8 pad390[0x10];
    s32 w3A0;
    f32 f3A4;
    s32 w3A8;
    u8 pad3AC[4];
    s32 w3B0;
    s32 w3B4;
    u8 pad3B8[4];
    f32 f3BC;
    vu0_v4 v3C0;
    vu0_v4 v3D0;
} GadgebotInitVars;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[4];
    u8 *p24;
    u8 pad28[0xC];
    u16 h34;
    u8 pad36[0xD];
    u8 b43;
    u8 pad44[0x24];
    GadgebotInitVars *s;
    u8 pad6C[0x12];
    u8 b7E;
    u8 pad7F[0x2B];
    s16 hAA;
    u8 padAC[0x14];
    vu0_v4 vC0;
} GadgebotInitMoby;

extern s32 gadgebot_next_respawn_frame __attribute__((section(".sdata")));
extern s32 gadgebot_last_destroy_frame __attribute__((section(".sdata")));
extern s32 gadgebot_spawn_serial __attribute__((section(".sdata")));
__asm__(".extern D_L19_001DCBE0, 4");
__asm__(".extern D_L19_001DCBD4, 4");
__asm__(".extern D_L19_001DCBD0, 4");
extern s32 rand_below(s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void gadgebot_spawn_attachment(u8 *);
extern void vec_set_length(void *, void *, f32);
extern void moby_anim_blend(u8 *, s32, s32, s32);

/* Sets up a Gadgebot: snaps it to the ground, spawns its attached moby, sets walker values and
   per-class speed and height, clears its pvars and puts it in state 1. */
void gadgebot_init(u8 *moby_arg) {
    GadgebotInitMoby *moby = (GadgebotInitMoby *)moby_arg;
    GadgebotInitVars *pvars = moby->s;
    vu0_v4 v;
    f32 height;

    if (rand_below(2)) {
        moby->h34 |= 0x8000;
    } else {
        moby->h34 &= 0x7FFF;
    }
    moby->b7E |= 1;
    gadgebot_next_respawn_frame = 0;
    gadgebot_last_destroy_frame = 0;
    moby->pos.z = raycast_down_height_front(&moby->pos, 0, 0, 0.5f);
    if (pvars->w350 == 0) {
        gadgebot_spawn_attachment(moby_arg);
    }
    pvars->f30 = 1.0f;
    pvars->h34 = 1;
    pvars->b38 = 3;
    pvars->f174 = 0.5f;
    pvars->f140 = 0.1f;
    pvars->f144 = 0.1f;
    pvars->f148 = 0.5f;
    pvars->f14C = 0.5f;
    pvars->f150 = 1.5882496f;
    pvars->f170 = 0.5235988f;
    pvars->p188 = pvars->a230;
    pvars->p18C = pvars->a2B0;
    pvars->f16C = 0.008f;
    switch (moby->hAA) {
    case 0x93C:
        pvars->f140 = 0.42f;
        moby->pos.z += 0.089f;
        break;
    case 0x940:
        pvars->f140 = 0.39f;
        moby->pos.z += 0.089f;
        vec_set_length(&v, &moby->vC0, -0.2f);
        vec_add_ba(&moby->pos, &v, &moby->pos);
        break;
    case 0xA59:
        pvars->f140 = 0.42f;
        moby->pos.z += 0.089f;
        break;
    default:
        pvars->f140 = 0.1f;
        moby->pos.z += 0.089f;
        break;
    }
    pvars->w358[0] = 0;
    pvars->w358[1] = 0;
    pvars->w358[2] = 0;
    pvars->w358[3] = 0;
    pvars->w358[4] = 0;
    pvars->w358[5] = 0;
    pvars->w358[6] = 0;
    pvars->w358[7] = 0;
    pvars->w358[8] = 0;
    pvars->w358[9] = 0;
    pvars->w358[10] = 0;
    pvars->w358[11] = 0;
    pvars->w358[12] = 0;
    pvars->w358[13] = 0;
    pvars->w3A0 = 0;
    height = moby->pos.z;
    pvars->f3A4 = height;
    pvars->w3A8 = -1;
    pvars->w3B0 = gadgebot_spawn_serial++;
    pvars->w3B4 = 0;
    if (pvars->f3BC <= -999.0f) {
        pvars->f3BC = height - 10.0f;
    }
    qzero(&pvars->v3C0);
    qzero(&pvars->v3D0);
    moby_set_state(moby_arg, 1, 0);
    if (moby->hAA == 0xA59) {
        if (moby->b43 != 6) {
            moby_anim_blend(moby_arg, 6, 0, 0);
        }
    } else if (moby->b43 != 0) {
        moby_anim_blend(moby_arg, 0, rand_below(*(u8 *)(*(u8 **)(moby->p24 + 0x48) + 0x10)), 0);
    }
}
/* localdecomp:end func_L19_00333160 */

/* localdecomp:start func_L19_00333468 */
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern u16 D_L19_001DCBDC;
__asm__(".extern D_L19_001DCBDC, 2");

/* Spawns the moby that goes with a Gadgebot, according to its class: for class 0x964 a pod that
   points back at the bot (or class 0x972), for the others class 0xD75. */
void gadgebot_spawn_attachment(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (*(s16 *)(moby + 0xAA) == 0x964) {
        if (*(s32 *)(pvars + 0x3B8) != 0) {
            *(u8 **)(pvars + 0x354) = moby_spawn(0x1BB2, 0x80);
            if (*(u8 **)(pvars + 0x354) != 0) {
                moby_follow_parent(*(u8 **)(pvars + 0x354), moby);
                *(s16 *)(*(u8 **)(pvars + 0x354) + 0x32) = 0x30;
                **(u8 ***)(*(u8 **)(pvars + 0x354) + 0x68) = moby;
            }
        } else {
            *(u8 **)(pvars + 0x354) = moby_spawn(0x972, 0x80);
            if (*(u8 **)(pvars + 0x354) != 0) {
                moby_follow_parent(*(u8 **)(pvars + 0x354), moby);
                *(s16 *)(*(u8 **)(pvars + 0x354) + 0x32) = 0x30;
            }
        }
    } else {
        *(u8 **)(pvars + 0x354) = moby_spawn(0xD75, 0x80);
        if (*(u8 **)(pvars + 0x354) != 0) {
            moby_follow_parent(*(u8 **)(pvars + 0x354), moby);
            *(u16 *)(*(u8 **)(pvars + 0x354) + 0x7C) = D_L19_001DCBDC;
            *(s16 *)(*(u8 **)(pvars + 0x354) + 0x32) = 0x30;
            if (*(s16 *)(moby + 0xAA) == 0x93C) {
                u8 *m = *(u8 **)(pvars + 0x354);
                *(f32 *)(m + 0x2C) = *(f32 *)(*(u8 **)(m + 0x24) + 0x24) * 1.2f;
            }
        }
    }
}
/* localdecomp:end func_L19_00333468 */

/* localdecomp:start func_L19_00333580 */
typedef int u128_t __attribute__((mode(TI)));


extern s32 point_in_cuboid(void *, s32, s32);
extern u16 *moby_groups[];
extern u8 *moby_array;
extern u8 *cuboids;
extern s32 moby_group_total __attribute__((section(".sdata")));

/* Sets where a Gadgebot should walk. Starts from the given point, then checks the redirect mobys
   of its group: if one's cuboids hold the point (and the bot), the target becomes that moby's
   waypoint when it is at about the bot's height. */
void gadgebot_set_move_target(u8 *moby, vu0_v4 point) {
    u8 *pvars;
    u16 *entry;
    s32 group;
    s32 start;
    u8 *redirect;
    u8 *redirect_pvars;
    u8 *cuboid;

    pvars = *(u8 **)(moby + 104);
    *(vu0_v4 *)(pvars + 960) = point;
    start = *(s32 *)(pvars + 912);
    if (start < 0) {
        return;
    }
    for (entry = moby_groups[start];
         (group = *(s32 *)(pvars + 912), (group & 0xFF) != 255) && moby_group_total >= group && entry != 0 &&
         ((s16)entry[-1] >= 0 || entry == moby_groups[group]);
         entry++) {
        redirect = moby_array + ((*entry & 0x7FFF) << 8);
        if (redirect == 0) {
            return;
        }
        redirect_pvars = *(u8 **)(redirect + 104);
        if (point_in_cuboid(pvars + 960, *(s32 *)redirect_pvars, 0) != 0) {
            if (*(s32 *)(redirect_pvars + 8) < 0 || point_in_cuboid(moby + 16, *(s32 *)(redirect_pvars + 8), 0) != 0) {
                cuboid = (u8 *)((*(s32 *)(redirect_pvars + 4) << 7) + (s32)cuboids);
                if (fabs_asm(*(f32 *)(cuboid + 56) - *(f32 *)(moby + 24)) < 2.5f) {
                    *(u128_t *)(pvars + 960) = *(u128_t *)(cuboid + 48);
                    return;
                }
            }
        }
    }
}
/* localdecomp:end func_L19_00333580 */

/* localdecomp:start func_L19_003336E0 */
extern s32 waypoint_steer(u8 *, s32, vu0_v4 *, vu0_v4 *, s32 *, s32, s32);
extern s32 walker_step_facing_point(void *, void *);
extern void gadgebot_push_aside(u8 *a0, float a1);

/* Walks a Gadgebot one frame toward its move target, going round obstacles by way of waypoints,
   and pushes other bots out of the way when it bumps into something. */
void gadgebot_walk(void *moby_arg) {
    u8 *moby = moby_arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u128_t target;
    u8 *bumped;
    u8 *tg;
    f32 heading;

    target = *(u128_t *)(pvars + 0x3C0);
    waypoint_steer(moby, *(s32 *)(pvars + 0x3AC), (vu0_v4 *)&target, (vu0_v4 *)(pvars + 0x3D0), (s32 *)(pvars + 0x3A8), *(s32 *)(pvars + 0x358), 0);
    walker_step_facing_point(moby, &target);
    if (*(u8 **)(pvars + 0x1C4) == 0) {
        return;
    }
    bumped = *(u8 **)(pvars + 0x1C8);
    if (bumped != 0 && *(s16 *)(bumped + 0xAA) == 0x97A) {
        heading = *(f32 *)(moby + 0xF8);
    } else {
        bumped = *(u8 **)(pvars + 0x1C4);
        heading = fast_atan2(*(f32 *)(bumped + 0x10) - *(f32 *)(moby + 0x10), *(f32 *)(bumped + 0x14) - *(f32 *)(moby + 0x14));
        {
            f32 turn = angle_sub(heading, *(f32 *)(moby + 0xF8));
            f32 side = 1.5707964f;
            if (turn < 0.0f) {
                side = -1.5707964f;
            }
            heading = angle_add(side, *(f32 *)(moby + 0xF8));
        }
    }
    gadgebot_push_aside(moby, heading);
}
/* localdecomp:end func_L19_003336E0 */

/* localdecomp:start func_L19_003337D8 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x12];
    s16 count;
    u8 pad14[0xC];
    s32 *ids;
    u8 pad24[0xC];
} WaypointSet;

typedef struct {
    s32 count;
    u8 pad4[0x1C];
    WaypointSet e[1];
} WaypointSetTable;

extern WaypointSetTable *area_table;
extern s32 coll_hit_moby[];
extern u8 *cuboids;
extern f32 dist2_xy(u8 *, u8 *);
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 point_in_cuboid(void *, s32, s32);

/* Chooses the point to walk to. When the line to the target is clear (or only the allowed moby
   is in the way) it is kept; otherwise the visible waypoint of the set nearest the target is
   taken. Returns 0 when no new point can be found and the target has not moved. */
s32 waypoint_steer(u8 *moby, s32 set_index, vu0_v4 *target, vu0_v4 *last_target, s32 *current_node, s32 ignore_moby, s32 skip_line_check) {
    WaypointSet *set;
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 delta;
    f32 dist_sq;
    f32 node_dist_sq;
    f32 best_dist_sq;
    s32 best;
    s32 i;
    s32 id;
    u8 *node_pos;

    if (set_index < 0 || set_index >= area_table->count) {
        return 1;
    }
    set = &area_table->e[set_index];
    from = *(vu0_v4 *)(moby + 0x10);
    to = *target;
    from.z = from.z + 0.4f;
    to.z = to.z + 0.4f;
    dist_sq = dist2_xy((u8 *)&from, (u8 *)&to);
    vec_sub_ab(&delta, &to, &from);
    vec_scale(&delta, &delta, sqrt_asm(dist_sq));
    if (skip_line_check == 0) {
        if (coll_line(&from, &to, 2, moby, 0) == 0 || (coll_hit_moby[0] == ignore_moby && ignore_moby != 0)) {
            *current_node = -1;
            *last_target = *target;
            return 1;
        }
    }
    best = -1;
    best_dist_sq = dist_sq * 4.0f + 100.0f;
    for (i = 0; i < set->count; i++) {
        id = set->ids[i];
        node_pos = cuboids + (id << 7);
        if (id == *current_node) {
            continue;
        }
        if (point_in_cuboid(&from, id, 0) != 0) {
            *current_node = set->ids[i];
            continue;
        }
        node_pos += 0x30;
        node_dist_sq = dist2_xy((u8 *)&to, node_pos);
        if (best_dist_sq < node_dist_sq) {
            continue;
        }
        if (coll_line(&from, node_pos, 2, moby, 0) == 0) {
            best_dist_sq = node_dist_sq;
            best = i;
        }
    }
    if (best < 0) {
        if (dist2_xy((u8 *)target, (u8 *)last_target) > 0.25f) {
            *target = *last_target;
        } else {
            return 0;
        }
    } else {
        *target = *(vu0_v4 *)((u8 *)((set->ids[best] << 7) + (s32)cuboids) + 0x30);
    }
    return 1;
}
/* localdecomp:end func_L19_003337D8 */

/* localdecomp:start func_L19_00333A80 */
#include "vu0.h"
extern void matrix_transpose_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
/* Turns a Gadgebot's head toward a point: computes yaw and pitch in the bot's own space, clamps
   and halves them, and writes them to both joint layers. */
void gadgebot_look_at(void *moby_arg, void *point) {
    u8 *moby = (u8 *)moby_arg;
    u8 *pvars;
    vu0_v4 offset;
    vu0_v4 inverse[4];
    f32 yaw;
    f32 pitch;
    if (*(s16 *)(moby + 0xAA) == 0x93C && moby[0x43] == 1) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    vec_sub_ab(&offset, point, moby + 0x10);
    matrix_transpose_rotation(inverse, moby + 0xC0);
    vec_rotate_by_matrix(&offset, &offset, inverse);
    switch (*(s16 *)(moby + 0xAA)) {
    case 0x964:
        offset.z -= 0.1f;
        break;
    case 0x93C:
    case 0x940:
    case 0xA59:
        offset.z -= 0.8f;
        break;
    }
    yaw = fast_atan2(offset.x, offset.y);
    if (yaw > 1.5707964f) {
        yaw = 1.5707964f;
    } else if (yaw < -1.5707964f) {
        yaw = -1.5707964f;
    }
    yaw *= 0.5f;
    pitch = -fast_atan2(vec_length_xy(&offset), offset.z);
    if (pitch > 0.7853982f) {
        pitch = 0.7853982f;
    } else if (pitch < -0.7853982f) {
        pitch = -0.7853982f;
    }
    pitch *= 0.5f;
    *(f32 *)(pvars + 0x298) = yaw;
    *(f32 *)(pvars + 0x318) = yaw;
    *(f32 *)(pvars + 0x294) = pitch;
    *(f32 *)(pvars + 0x314) = pitch;
}
/* localdecomp:end func_L19_00333A80 */

/* localdecomp:start func_L19_00333C60 */
extern s32 walker_step_in_place(void *);
extern s32 timer_tick(void *);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern void gadgebot_look_at(void *, void *);
extern s32 hero_pickup_point[];

/* Idle behavior: the Gadgebot steps in place and, when on screen, every so often chooses a
   random direction to look in or a spell of watching the point at hero +0xE0. */
void gadgebot_idle(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    walker_step_in_place(moby);
    if (moby[0x31] == 0) {
        return;
    }
    if (timer_tick(pvars + 0x374) != 0) {
        if (moby[0x95] == 2) {
            *(f32 *)(pvars + 0x378) = rand_range_signed(0.08726646f, 1.0471976f);
            *(f32 *)(pvars + 0x37C) = rand_range(-0.34906584f, 0.0f);
            *(s32 *)(pvars + 0x374) = rand_int(25, 37);
            *(s32 *)(pvars + 0x380) = 0;
        } else if (rand_below(4) == 0) {
            *(s32 *)(pvars + 0x380) = 1;
            *(s32 *)(pvars + 0x374) = rand_int(150, 250);
        } else {
            *(f32 *)(pvars + 0x378) = rand_range_signed(0.08726646f, 0.34906584f);
            *(f32 *)(pvars + 0x37C) = rand_range(-0.2617994f, 0.08726646f);
            *(s32 *)(pvars + 0x374) = rand_int(50, 100);
            *(s32 *)(pvars + 0x380) = 0;
        }
    }
    if (*(s32 *)(pvars + 0x380) != 0) {
        gadgebot_look_at(moby, hero_pickup_point);
    } else {
        f32 pitch = *(f32 *)(pvars + 0x37C);
        f32 yaw = *(f32 *)(pvars + 0x378);
        *(f32 *)(pvars + 0x314) = pitch;
        *(f32 *)(pvars + 0x318) = yaw;
        *(f32 *)(pvars + 0x294) = pitch;
        *(f32 *)(pvars + 0x298) = yaw;
    }
}
/* localdecomp:end func_L19_00333C60 */

/* localdecomp:start func_L19_00333DC0 */
/* modelled on `gadgebot_find_socket` in the same file */
extern f32 dist2_xy(u8 *, u8 *);

/* Returns the nearest enemy moby (type 5) within 15 units and about the same height in the
   groups listed in the Gadgebot's pvars, or 0. */
u8 *gadgebot_find_enemy(u8 *moby) {
    GadgebotSocketGroups *pvars = *(GadgebotSocketGroups **)(moby + 0x68);
    u16 *entry;
    u8 *other;
    u8 *best = 0;
    f32 best_dist_sq = 225.0f;
    f32 dist_sq;
    s32 i;

    for (i = 0; i < 8; i++) {
        for (entry = moby_groups[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= moby_group_total && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == moby_groups[pvars->ids[i]]);
             entry++) {
            other = moby_array + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (other[0x20] == 0xFE)
                continue;
            if (other[0x20] == 0xFD)
                continue;
            if ((*(u16 *)(other + 0x34) & 0x1000) && (*(u8 **)(other + 0x24))[0x46] == 5 &&
                fabs_asm(*(f32 *)(moby + 0x18) - *(f32 *)(other + 0x18)) < 1.5f) {
                dist_sq = dist2_xy(moby + 0x10, other + 0x10);
                if (dist_sq < best_dist_sq) {
                    best_dist_sq = dist_sq;
                    best = other;
                }
            }
        }
    }
    return best;
}
/* localdecomp:end func_L19_00333DC0 */

/* localdecomp:start func_L19_00333FC0 */
extern void moby_colour_pulse_update(void *a, void *b);
extern s32 timer_tick(void *a);
extern void gadgebot_glow_update(void *a);
extern void joint_layer_drive(void *a, void *b, s32 c, f32 d, f32 e);
extern u8 cheat_big_clank;
__asm__(".extern D_001D5470, 16");

/* Common end-of-frame work for a Gadgebot: color pulse, state counter, glow, and the two joint
   layers. */
void gadgebot_frame_end(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    moby_colour_pulse_update(moby, pvars + 0x70);
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
    }
    timer_tick(pvars + 0x360);
    gadgebot_glow_update(moby);
    if (cheat_big_clank != 0 && moby[0x20] != 1) {
        *(f32 *)(pvars + 0x2A0) = 1.75f;
    }
    joint_layer_drive(moby, pvars + 0x230, 1, 0.0432f, 0.43200004f);
    joint_layer_drive(moby, pvars + 0x2B0, 0, 0.0432f, 0.43200004f);
}
/* localdecomp:end func_L19_00333FC0 */

/* localdecomp:start func_L19_003340A0 */
typedef struct { s32 a, b; } GadgebotGlowColours;
typedef struct { u8 pad[0x78]; s32 f78; } GadgebotGlowMoby;
extern f32 gadgebot_idle_glow_pulse_speed;
__asm__(".extern D_L19_001DCC28, 4");
extern f32 gadgebot_command_glow_pulse_speed;
__asm__(".extern D_L19_001DCC2C, 4");
extern f32 gadgebot_follow_glow_pulse_speed;
__asm__(".extern D_L19_001DCC30, 4");
extern f32 gadgebot_mode8_glow_pulse_speed;
__asm__(".extern D_L19_001DCC34, 4");
extern s32 gadgebot_idle_glow_colours[2];
__asm__(".extern D_L19_001DCBE8, 8");
extern s32 gadgebot_follow_glow_colours[2];
__asm__(".extern D_L19_001DCBF0, 8");
extern s32 gadgebot_attack_glow_colours[2];
__asm__(".extern D_L19_001DCBF8, 8");
extern s32 gadgebot_device_glow_colours[2];
__asm__(".extern D_L19_001DCC00, 8");
extern s32 gadgebot_socket_glow_colours[2];
__asm__(".extern D_L19_001DCC10, 8");
extern s32 gadgebot_lift_glow_colours[2];
__asm__(".extern D_L19_001DCC18, 8");
extern s32 gadgebot_mount_glow_colours[2];
__asm__(".extern D_L19_001DCC20, 8");
extern s32 frame_counter;
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void draw_callback2_add(void *, void *);
extern void gadgebot_group_glow_draw(u8 *);

/* Pulses a visible Gadgebot's glow color, with colors and speed chosen by its command, and once
   a frame registers one glow draw for its whole group. */
void gadgebot_glow_update(void *moby_arg) {
    u8 *moby = moby_arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    GadgebotGlowColours colors;
    f32 speed;
    u16 *entry;
    u8 *other;

    if (moby[0x31] == 0) {
        return;
    }
    switch (moby[0x95]) {
    case 1:
    case 7:
        colors.a = gadgebot_follow_glow_colours[0];
        colors.b = gadgebot_follow_glow_colours[1];
        speed = gadgebot_follow_glow_pulse_speed * 0.017453292f * 0.020000001f;
        break;
    case 8:
        colors.a = gadgebot_attack_glow_colours[0];
        colors.b = gadgebot_attack_glow_colours[1];
        speed = gadgebot_mode8_glow_pulse_speed * 0.017453292f * 0.020000001f;
        break;
    case 2:
        colors.a = gadgebot_attack_glow_colours[0];
        colors.b = gadgebot_attack_glow_colours[1];
        speed = gadgebot_command_glow_pulse_speed * 0.017453292f * 0.020000001f;
        break;
    case 3:
        colors.a = gadgebot_socket_glow_colours[0];
        colors.b = gadgebot_socket_glow_colours[1];
        speed = gadgebot_command_glow_pulse_speed * 0.017453292f * 0.020000001f;
        break;
    case 4:
        colors.a = gadgebot_mount_glow_colours[0];
        colors.b = gadgebot_mount_glow_colours[1];
        speed = gadgebot_command_glow_pulse_speed * 0.017453292f * 0.020000001f;
        break;
    case 5:
        colors.a = gadgebot_lift_glow_colours[0];
        colors.b = gadgebot_lift_glow_colours[1];
        speed = gadgebot_command_glow_pulse_speed * 0.017453292f * 0.020000001f;
        break;
    case 6:
        colors.a = gadgebot_device_glow_colours[0];
        colors.b = gadgebot_device_glow_colours[1];
        speed = gadgebot_command_glow_pulse_speed * 0.017453292f * 0.020000001f;
        break;
    case 0:
    default:
        colors.a = gadgebot_idle_glow_colours[0];
        colors.b = gadgebot_idle_glow_colours[1];
        speed = gadgebot_idle_glow_pulse_speed * 0.017453292f * 0.020000001f;
        break;
    }
    *(f32 *)(pvars + 0x35C) = angle_add(*(f32 *)(pvars + 0x35C), speed);
    ((GadgebotGlowMoby *)moby)->f78 = colour_lerp(colors.a, colors.b, fast_sin(*(f32 *)(pvars + 0x35C)) * 0.5f + 0.5f);
    if (*(s32 *)(pvars + 0x368) != frame_counter) {
        for (entry = moby_groups[moby[0x21]];
             moby[0x21] != 0xFF && moby[0x21] <= moby_group_total && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == moby_groups[moby[0x21]]);
             entry++) {
            other = moby_array + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            *(s32 *)(*(u8 **)(other + 0x68) + 0x368) = frame_counter;
        }
        draw_callback2_add(gadgebot_group_glow_draw, moby);
    }
}
/* localdecomp:end func_L19_003340A0 */

/* localdecomp:start func_L19_003343A8 */
extern s32 gadgebot_glow_joints_964[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCC38, 4");
extern s32 gadgebot_glow_joints_93c[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCC50, 4");
extern s32 gadgebot_glow_joints_940[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCC60, 4");
extern s32 gadgebot_glow_joints_default[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCC70, 4");
extern t1v gadgebot_glow_offsets_93c[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCC80, 4");
extern t1v gadgebot_glow_offsets_940[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCCB0, 4");
extern t1v gadgebot_glow_offsets_default[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCCE0, 4");
extern t1v gadgebot_glow_offsets_964[];
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern void fx_billboard_draw(void *, s32, f32, f32);

/* Draw callback: draws the glows of every live, on-screen Gadgebot in a group at the joints and
   offsets that go with its class. */
void gadgebot_group_glow_draw(u8 *moby) {
    u16 *entry;
    u8 *bot;
    s32 *joints;
    t1v *offsets;
    s32 glow_count;
    s32 i;
    f32 size;
    u8 joint_matrix[0x40];
    t1v point;

    for (entry = moby_groups[moby[0x21]];
         moby[0x21] != 0xFF && moby[0x21] <= moby_group_total && entry != 0 &&
         ((s16)entry[-1] >= 0 || entry == moby_groups[moby[0x21]]);
         entry++) {
        bot = moby_array + ((*entry & 0x7FFF) << 8);
        if (bot == 0)
            return;
        if (bot[0x31] == 0)
            continue;
        if (bot[0x20] == 0xFE)
            continue;
        if (bot[0x20] == 0xFD)
            continue;
        switch (*(s16 *)(bot + 0xAA)) {
        case 0x940:
            joints = gadgebot_glow_joints_940;
            offsets = gadgebot_glow_offsets_940;
            glow_count = 3;
            break;
        case 0x93C:
            joints = gadgebot_glow_joints_93c;
            offsets = gadgebot_glow_offsets_93c;
            glow_count = 3;
            break;
        case 0x964:
            joints = gadgebot_glow_joints_964;
            offsets = gadgebot_glow_offsets_964;
            glow_count = 5;
            break;
        default:
            joints = gadgebot_glow_joints_default;
            offsets = gadgebot_glow_offsets_default;
            glow_count = 3;
            break;
        }
        for (i = 0; i < glow_count; i++) {
            moby_joint_matrix(bot, joints[i], joint_matrix);
            point = offsets[i];
            size = point.w * *(f32 *)(bot + 0x2C) / *(f32 *)(*(u8 **)(bot + 0x24) + 0x24);
            point.w = 1.0f;
            vec4_transform(&point, &point, joint_matrix);
            fx_billboard_draw(&point, *(s32 *)(bot + 0x78), size, 0.08f);
        }
    }
}
/* localdecomp:end func_L19_003343A8 */

/* localdecomp:start func_L19_003345D0 */
extern u16 *moby_groups[];
extern u8 *moby_array;
extern s32 moby_group_total __attribute__((section(".sdata")));
extern s32 gadgebot_socket_bots_needed(u8 *);
extern f32 dist2_xy(u8 *, u8 *);

/* Returns the nearest socket (class 0xEF9) within 15 units that is ready to take a Gadgebot, or
   0. */
u8 *gadgebot_find_socket(u8 *moby) {
    GadgebotSocketGroups *pvars = *(GadgebotSocketGroups **)(moby + 0x68);
    u16 *entry;
    u8 *other;
    u8 *best = 0;
    f32 best_dist_sq = 225.0f;
    f32 dist_sq;
    s32 i;

    for (i = 0; i < 8; i++) {
        for (entry = moby_groups[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= moby_group_total && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == moby_groups[pvars->ids[i]]);
             entry++) {
            other = moby_array + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (fabs_asm(*(f32 *)(moby + 0x18) - *(f32 *)(other + 0x18)) < 2.0f) {
                if (*(s16 *)(other + 0xAA) == 0xEF9) {
                    if (gadgebot_socket_bots_needed(other)) {
                        dist_sq = dist2_xy(moby + 0x10, other + 0x10);
                        if (dist_sq < best_dist_sq) {
                            best_dist_sq = dist_sq;
                            best = other;
                        }
                    }
                }
            }
        }
    }
    return best;
}
/* localdecomp:end func_L19_003345D0 */

/* localdecomp:start func_L19_003347B0 */
extern s32 moby_cuboid_has_point(u8 *, u8 *);
extern u8 hero_position_short[];


/* Returns the first class 0x97A moby in the listed groups whose cuboid holds the Gadgebot or the
   hero, or 0. */
u8 *gadgebot_find_mount(u8 *moby) {
    GadgebotMountGroups *pvars = *(GadgebotMountGroups **)(moby + 0x68);
    u16 *entry;
    u8 *other;
    s32 i = 0;

    while (i < 8) {
        u16 **groups = moby_groups;
        for (entry = groups[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF &&
             pvars->ids[i] <= moby_group_total && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == groups[pvars->ids[i]]);
             entry++) {
            other = moby_array + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (*(s16 *)(other + 0xAA) == 0x97A) {
                if (moby_cuboid_has_point(other, moby + 0x10))
                    return other;
                if (moby_cuboid_has_point(other, hero_position_short))
                    return other;
            }
        }
        i++;
    }
    return 0;
}
/* localdecomp:end func_L19_003347B0 */

/* localdecomp:start func_L19_00334958 */
extern s32 arena_blade_enemy_is_inactive(void *);
extern f32 dist2_xy(u8 *, u8 *);
extern u16 *moby_groups[];
extern u8 *moby_array;
extern s32 moby_group_total __attribute__((section(".sdata")));


/* Returns the nearest class 0xE87 or 0xE88 moby in state 1 within 14 units, or 0. */
u8 *gadgebot_find_liftable(u8 *moby) {
    GadgebotLiftGroups *pvars = *(GadgebotLiftGroups **)(moby + 0x68);
    u16 *entry;
    u8 *other;
    u8 *best = 0;
    f32 best_dist_sq = 196.0f;
    f32 dist_sq;
    s32 i;

    for (i = 0; i < 8; i++) {
        for (entry = moby_groups[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= moby_group_total && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == moby_groups[pvars->ids[i]]);
             entry++) {
            other = moby_array + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (*(u16 *)(other + 0xAA) == 0xE87 || *(u16 *)(other + 0xAA) == 0xE88) {
                if (arena_blade_enemy_is_inactive(other)) {
                    dist_sq = dist2_xy(moby + 0x10, other + 0x10);
                    if (dist_sq < best_dist_sq) {
                        best_dist_sq = dist_sq;
                        best = other;
                    }
                }
            }
        }
    }
    return best;
}
/* localdecomp:end func_L19_00334958 */

/* localdecomp:start func_L19_00334B10 */
extern s32 arena_hover_enemy_is_inactive(void *);
extern f32 dist2_xy(u8 *, u8 *);


/* Returns the nearest class 0xB10 moby, or class 0xF4D moby in state 1, within 10 units, or 0. */
u8 *gadgebot_find_device(u8 *moby) {
    GadgebotDeviceGroups *pvars = *(GadgebotDeviceGroups **)(moby + 0x68);
    u16 *entry;
    u8 *other;
    u8 *best = 0;
    f32 best_dist_sq = 100.0f;
    f32 dist_sq;
    s32 class_id;
    s32 i;

    for (i = 0; i < 8; i++) {
        for (entry = moby_groups[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= moby_group_total && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == moby_groups[pvars->ids[i]]);
             entry++) {
            other = moby_array + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (other[0x20] == 0xFE)
                continue;
            if (other[0x20] == 0xFD)
                continue;
            class_id = *(s16 *)(other + 0xAA);
            if (class_id == 0xB10 || class_id == 0xF4D) {
                if (class_id == 0xF4D && arena_hover_enemy_is_inactive(other) == 0)
                    continue;
                dist_sq = dist2_xy(moby + 0x10, other + 0x10);
                if (dist_sq < best_dist_sq) {
                    best_dist_sq = dist_sq;
                    best = other;
                }
            }
        }
    }
    return best;
}
/* localdecomp:end func_L19_00334B10 */

/* localdecomp:start func_L19_00334CF0 */
/* log: written from the sibling loops of L19_00331380.c */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00334CF0;
typedef struct {
    u8 pad[0x330];
    s32 ids[8];
    u8 pad350[4];
    u8 *target;
} GadgebotRespawnVars;
extern f32 vec_distance_squared(void *, void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);

/* Finds the nearest place to respawn a destroyed Gadgebot: its current one, a class 0x972 moby
   with a clear spot above it, or a class 0x1BB2 moby in state 3. Writes that moby's position (on
   the ground) and rotation, and returns it, or 0. */
u8 *gadgebot_find_respawn(u8 *moby, V4_00334CF0 *pos_out, V4_00334CF0 *rot_out) {
    GadgebotRespawnVars *pvars = *(GadgebotRespawnVars **)(moby + 0x68);
    u16 *entry;
    u8 *other;
    u8 *best;
    f32 best_dist_sq;
    f32 dist_sq;
    s32 i;
    V4_00334CF0 above;

    if (pvars->target != 0) {
        best_dist_sq = vec_distance_squared(moby + 0x10, pvars->target + 0x10);
    } else {
        best_dist_sq = 1000000.0f;
    }
    best = pvars->target;
    for (i = 0; i < 8; i++) {
        for (entry = moby_groups[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= moby_group_total && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == moby_groups[pvars->ids[i]]);
             entry++) {
            other = moby_array + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (*(s16 *)(other + 0xAA) == 0x972) {
                dist_sq = vec_distance_squared(moby + 0x10, other + 0x10);
                if (dist_sq < best_dist_sq) {
                    above = *(V4_00334CF0 *)(other + 0x10);
                    above.z += 1.0f;
                    if (coll_sphere_push(&above, 0, moby, 0.5f) == 0) {
                        best_dist_sq = dist_sq;
                        best = other;
                    }
                }
            } else if (*(s16 *)(other + 0xAA) == 0x1BB2 && other[0x20] == 3) {
                f32 pod_dist_sq = vec_distance_squared(moby + 0x10, other + 0x10);
                if (pod_dist_sq < best_dist_sq) {
                    best_dist_sq = pod_dist_sq;
                    best = other;
                }
            }
        }
    }
    if (best != 0) {
        *rot_out = *(V4_00334CF0 *)(best + 0xF0);
        *pos_out = *(V4_00334CF0 *)(best + 0x10);
        pos_out->z = raycast_down_height_front(pos_out, 0, 0, 0.5f);
    }
    return best;
}
/* localdecomp:end func_L19_00334CF0 */

/* localdecomp:start func_L19_00334F80 */
#include "vu0.h"
extern void vec_to_moby_space(u8 *, float *, float *, int);

/* Tells idle bots of the same group that stand just ahead of this one to step aside in the given
   heading (state 5). */
void gadgebot_push_aside(u8 *moby, float heading) {
    vu0_v4 offset;
    unsigned short *entry;
    u8 *other;
    u8 *other_pvars;
    if (moby[0x21] == 0xFF)
        return;
    for (entry = moby_groups[moby[0x21]];
         moby[0x21] != 0xFF && moby[0x21] <= moby_group_total && entry != 0 &&
         ((entry != 0 && (short)entry[-1] >= 0) || entry == moby_groups[moby[0x21]]);
         entry++) {
        other = moby_array + ((*entry & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (other[0x20] == 1)
            continue;
        if (other[0x95] < 2) {
            vec_sub_ab(&offset, other + 0x10, moby + 0x10);
            vec_to_moby_space(moby, &offset.x, &offset.x, 0);
            if (offset.x > 0.0f && offset.x < 1.0f && fabs_asm(offset.y) < 0.7f && fabs_asm(offset.z) < 0.5f) {
                other_pvars = *(u8 **)(other + 0x68);
                moby_set_state(other, 5, 1);
                *(float *)(other_pvars + 0x364) = heading;
                *(short *)(other + 0x96) = 0;
            }
        }
    }
}
/* localdecomp:end func_L19_00334F80 */

/* localdecomp:start func_L19_00335130 */
extern s32 hero_ground_moby[];

/* Returns 1 if the hero, or any Gadgebot of the group, is standing on this bot's target moby. */
s32 gadgebot_target_occupied(u8 *moby) {
    u8 *pvars;
    u16 *entry;
    u8 *other;

    if (hero_ground_moby[0] == *(s32 *)(*(u8 **)(moby + 0x68) + 0x358))
        return 1;
    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x21] == 0xFF)
        return 0;
    for (entry = moby_groups[moby[0x21]];
         moby[0x21] != 0xFF && moby[0x21] <= moby_group_total && entry != 0 &&
         ((entry != 0 && (s16)entry[-1] >= 0) || entry == moby_groups[moby[0x21]]);
         entry++) {
        other = moby_array + ((*entry & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (*(s32 *)(*(u8 **)(other + 0x68) + 0x1C8) == *(s32 *)(pvars + 0x358))
            return 1;
    }
    return 0;
}
/* localdecomp:end func_L19_00335130 */

/* localdecomp:start func_L19_00335210 */
extern f32 dist2_xy(u8 *, u8 *);
extern u16 *moby_groups[];
extern u8 *moby_array;
extern s32 moby_group_total __attribute__((section(".sdata")));

/* Returns 1 unless another Gadgebot of the group with the same target is closer to the point
   than this one. */
int gadgebot_is_closest(u8 *moby, u8 *point) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 dist_sq;
    u16 *entry;
    u8 *other;

    dist_sq = dist2_xy(moby + 0x10, point);
    for (entry = moby_groups[moby[0x21]];
         moby[0x21] != 0xFF && moby[0x21] <= moby_group_total && entry != 0 &&
         ((entry != 0 && (s16)entry[-1] >= 0) || entry == moby_groups[moby[0x21]]);
         entry++) {
        other = moby_array + ((*entry & 0x7FFF) << 8);
        if (other == 0)
            return 1;
        if (other == moby)
            continue;
        if (*(s32 *)(*(u8 **)(other + 0x68) + 0x358) == *(s32 *)(pvars + 0x358) &&
            dist2_xy(other + 0x10, point) < dist_sq)
            return 0;
    }
    return 1;
}
/* localdecomp:end func_L19_00335210 */

/* localdecomp:start func_L19_00335330 */
extern void moby_pick_end_point(void *, void *, void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void moby_set_triggered(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern char hero_position[];


/* Takes a Gadgebot off what it is riding: picks an end point beside it and, if the way there is
   clear, clears the mount's triggered flag and hops down (state 16). */
void gadgebot_dismount(u8 *moby) {
    t0v exit_point;
    t1v probe;
    u8 *pvars = *(u8 **)(moby + 0x68);
    moby_pick_end_point(*(void **)(pvars + 0x358), hero_position, &exit_point);
    probe = exit_point;
    probe.z += *(f32 *)(pvars + 0x140) + *(f32 *)(pvars + 0x144);
    if (coll_sphere_push(&probe, 0, moby, *(f32 *)(pvars + 0x140)) == 0) {
        *(t0v *)(pvars + 0x3C0) = exit_point;
        moby_set_triggered(*(void **)(pvars + 0x358), 0);
        *(s32 *)(pvars + 0x358) = 0;
        *(s32 *)(moby + 0x98) = (*(s32 **)(moby + 0x24))[4];
        moby_set_state(moby, 0x10, 4);
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, 0x11);
        }
    }
}
/* localdecomp:end func_L19_00335330 */
