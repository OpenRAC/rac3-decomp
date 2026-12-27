#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L40_0041B820 */
/* scramble shaped after `wrench_sync_anim_mp` in L39_005598D8.c (same 0x19E4 check-byte scramble) */
extern u8 *mp_player_table[8] __attribute__((section(".sdata")));
__asm__(".extern D_L40_00249330, 32");
extern u8 scramble_table[];
extern void moby_set_state(void *, s32, s32);
extern void camera_end_current(s32, s32);
extern void crank_event_send_progress(void *moby, s32 type, s32 val, f32 f);


/*
 * Lets the player gripping the crank go: clears its flag, puts it back in its normal state unless
 * it is already in the vehicle state (decoded value 0x31), returns the crank to state 1, restores
 * the local camera, and, with announce set on a local player, sends crank_event_send_progress (and
 * a second one when the crank is the held kind).
 * @param crank the crank moby
 * @param announce non-zero to send the progress events.
 */
void crank_release_player(struct Moby *crank, s32 announce) {
    struct CrankVars *crank_vars;
    struct CrankReleasePlayerRecord *player;
    struct Moby *player_moby;
    s16 in_vehicle;
    long t;
    s32 player_state;
    s32 i;

    crank_vars = crank->pvar;
    player = 0;
    if (crank_vars->mp_player_index >= 0) {
        player = mp_player_table[crank_vars->mp_player_index];
    }
    if (player != 0) {
        player_moby = player->player_moby;
        player_moby->mode_flags &= 0x7FFF;
        if ((u8 *)player->unk_2530 != 0 && ((u8 *)player->unk_2530)[0x27B] != 0) {
            u32 decoded[2];
            u8 *b;
            u8 *scrambled_state;
            in_vehicle = 0;
            scrambled_state = &player->unk_00[6628];
            t = *scrambled_state;
            player_state = 0;
            if (t != 0) {
                s32 m;
                s32 k;
                s32 n = *scrambled_state;
                m = n + 1;
                k = ((s32)scrambled_state - n) & 7;
                b = (u8 *)decoded;
                for (i = 0; i < 40; i += 5) {
                    *b++ = scramble_table[m + ((k + i) & 7) * 255];
                }
                decoded[0] ^= (u32)scrambled_state;
                decoded[1] ^= decoded[0];
                player_state = decoded[1];
            }
            if ((player_state ^ 0x31) == 0) {
                in_vehicle++;
            }
        } else {
            in_vehicle = 0;
        }
        if (!(u8)in_vehicle) {
            (*(void (**)(void *, s32, s32, s32, s32))(*(u8 **)&player->unk_00[20] + 0x34))(player, 0, 1, 0, 1);
        }
        moby_set_state(crank, 1, -1);
        if (player->unk_1A14 != 0) {
            camera_end_current(player->player, 2);
        }
        if (announce != 0 && player->unk_1A14 != 0) {
            ((void (*)(void *, s32, s32, s32, f32))crank_event_send_progress)(crank, 1, 1, 250, crank_vars->unk_00);
            if (crank_vars->unk_34 != 0) {
                ((void (*)(void *, s32, s32, s32, f32))crank_event_send_progress)(crank, 1, 1, crank_vars->unk_38 * 1000, 0.0f);
            }
        }
    }
    crank_vars->counter = 0;
    crank_vars->mp_player_index = -1;
}
/* localdecomp:end func_L40_0041B820 */

/* localdecomp:start func_L40_0041B9F0 */
#include "vu0.h"


typedef struct {
    f32 progress;
    f32 unk_04;
    u8 pad8[4];
    s32 unk_0C;
    u8 pad10[4];
    u32 counter;
    f32 turned_angle;
    f32 crank_speed;
    u8 pad20[4];
    f32 fall_speed;
    u8 pad28[0x30 - 0x28];
    f32 turns_needed;
    s32 unk_34;
    u8 pad38[4];
    f32 rest_z;
    vu0_v4 dir;
    s32 player_index;
    f32 back_speed;
    f32 unk_58;
    s32 unk_5C;
} CrankVars;


extern vu0_v4 coll_line_hit_point;
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length_xy(void *);
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void matrix_from_angles(void *, void *);
extern void divide_vector_xyz(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void game_spring(f32 *, f32, f32, f32, f32, f32 *);
extern void StepAngleTowardTarget(void *, f32, f32, s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern s32 moby_make_guber(void *, s32, s32);
extern s32 pickup_contents_event_pending(void *);
extern void crank_event_send_grab(void *, s32);
extern void crank_release_player(struct Moby *, s32);

/* Unscrambles one of the values the game keeps hidden in the player struct: returns 0 when the
   check byte at q is 0, else gathers 8 bytes from the table `scramble_table`, XORs them with the
   address and each other, and returns the second word. */
static inline u32 Dec_0041B9F0(u8 *scrambled) {
    CrankReleasePlayerProtectedValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*scrambled == 0) {
        return 0;
    }
    n = *scrambled;
    k = ((u32)scrambled - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = scramble_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)scrambled;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

#define Out_0041B9F0(g) ({ \
    s16 r_; \
    if ((g)->h != 0 && (g)->h->unk_27B != 0) { \
        r_ = 0; \
        if ((Dec_0041B9F0(&(g)->unk_19E4) ^ 0x31) == 0) { \
            r_++; \
        } \
    } else { \
        r_ = 0; \
    } \
    r_; })

/*
 * Update of a Siege node's capture crank (a wheel the player grips and turns; node_crank_poll
 * reads its progress). State 0 snaps it to the ground. State 1 waits and, when a local player
 * within 3, facing it, on the button and with no enemy within 4.5 uses it, sends
 * crank_event_send_grab. States 3 and 4 (turning one way or the other) walk the player around the
 * wheel from the stick, set its walk animation, add the angle turned to the progress (pVar +0x0 =
 * angle turned / (turns needed, pVar +0x30, * 2 pi), clamped 0..1) and let go when the player
 * moves away, hits the cancel button or the progress is held full too long. State 5 holds it at
 * full. The player's own vtable +0x30 is called each frame.
 * @param moby the crank.
 */
void crank_update(struct Moby *moby) {
    CrankVars *crank_vars = moby->pvar;
    CrankPlayer *player;

    if (crank_vars == 0) {
        moby->rotation.z = angle_add(moby->rotation.z, 0.12566371f);
        return;
    }
    player = 0;
    if (crank_vars->player_index >= 0) {
        player = (CrankPlayer *)mp_player_table[crank_vars->player_index];
    }
    if (player != 0) {
        if ((Dec_0041B9F0(&player->unk_19E4) ^ 0x37) != 0) {
            crank_release_player((u8 *)moby, 1);
            return;
        }
        if ((u8)Out_0041B9F0(player)) {
            crank_release_player((u8 *)moby, 1);
            return;
        }
    }
    if (player != 0 && player->unk_1A14 != 0) {
        s32 a = crank_vars->unk_58 * 10.0f;
        s32 b = crank_vars->progress * 10.0f;
        if ((u32)(moby->state - 3) < 2 && a != b) {
            ((void (*)(void *, s32, s32, s32, f32))crank_event_send_progress)(moby, 0, 0, 250, crank_vars->progress);
        }
    }
    crank_vars->unk_58 = crank_vars->progress;
    if (player == 0 && crank_vars->player_index >= 0) {
        crank_vars->player_index = -1;
        if ((u32)(moby->state - 3) < 2) {
            moby_set_state(moby, 1, -1);
        }
    }
    switch (moby->state) {
    case 0:
        moby_make_guber(moby, -1, 1);
        {
            vu0_v4 a;
            vu0_v4 b;
            a = moby->position;
            b = moby->position;
            a.z += 0.5f;
            b.z -= 0.5f;
            if (coll_line(&a, &b, 0x12, moby, 0)) {
                moby->position = coll_line_hit_point;
                moby->position.z -= 0.3f;
            }
        }
        crank_vars->rest_z = moby->position.z;
        moby->position.z = crank_vars->rest_z;
        crank_vars->unk_0C = 0;
        crank_vars->unk_04 = crank_vars->progress;
        moby_set_state(moby, 1, -1);
        qzero(&crank_vars->dir);
        crank_vars->unk_5C = -1;
        crank_vars->player_index = -1;
        break;
    case 1: {
        s32 i;
        if (moby->position.z < crank_vars->rest_z) {
            moby->position.z = moby->position.z + 0.060000002f;
        }
        if (moby->position.z > crank_vars->rest_z) {
            moby->position.z = crank_vars->rest_z;
        }
        for (i = 0; i < 8; i++) {
            f32 ang;
            f32 dz;
            f32 dist;
            s32 button_pressed;
            player = (CrankPlayer *)mp_player_table[i];
            if (player == 0 || player->unk_1A14 == 0) {
                continue;
            }
            if ((Dec_0041B9F0(&player->unk_19E4) ^ 0x31) == 0 || player->seat_state != 0) {
                continue;
            }
            if ((Dec_0041B9F0(&player->unk_19E6) ^ 0x14) == 0 || player->unk_251C != 0) {
                continue;
            }
            ang = angle_between(player->angle_x, fast_atan2(moby->position.x - player->pos.x, moby->position.y - player->pos.y));
            dz = fabs_asm(player->pos.z - 0.3f - moby->position.z);
            button_pressed = pad_pressed_within(0x80, 10, 0, player->unk_2534);
            dist = vec_distance_xy(&moby->position, &player->pos);
            if (dist < 3.0f && player->unk_46A == 0) {
                if (ang < 1.9198622f && dz < 0.2f && crank_vars->counter >= 0x4C && player->unk_478 == 10 && player->unk_450 != 0 &&
                    button_pressed != 0 && moby->position.z == crank_vars->rest_z) {
                    s32 clear = 1;
                    s32 j;
                    crank_vars->back_speed = 0.0f;
                    for (j = 0; j < 8; j++) {
                        CrankPlayer *other_player = (CrankPlayer *)mp_player_table[j];
                        if (other_player == 0 || other_player == player || other_player->team == player->team) {
                            continue;
                        }
                        if ((Dec_0041B9F0(&other_player->unk_19E6) ^ 0x14) == 0) {
                            continue;
                        }
                        if (vec_distance(&moby->position, &other_player->pos) < 4.5f) {
                            clear = 0;
                            break;
                        }
                    }
                    if (clear) {
                        if (pickup_contents_event_pending(moby) == 0) {
                            crank_event_send_grab(moby, i);
                        }
                        break;
                    }
                } else {
                    if (dist < 3.0f && ang < 1.9198622f && dz < 0.2f) {
                    }
                    if (dist < 3.0f && ang < 1.9198622f) {
                    }
                }
            }
        }
        if (crank_vars->player_index == -1) {
            crank_vars->counter++;
        }
        break;
    }
    case 3: {
        if (player->unk_1A14 == 0) {
            if ((Dec_0041B9F0(&player->unk_19E4) ^ 0x37) != 0) {
                player->vt->fn34(player, 0x37, 1, 0, 1);
            }
        }
        {
            vu0_v4 dir;
            vu0_v4 step;
            f32 mat[16] __attribute__((aligned(16)));
            vu0_v4 fwd;
            vu0_v4 rot;
            f32 back_distance;
            f32 yaw;
            f32 ang;
            f32 z;
            f32 len;
            f32 speed_change;
            f32 t;
            s32 k;

            player->w->mode_flags |= 0x8000;
            rot = (vu0_v4){0.0f, 0.0f, player->unk_23B8, 0.0f};
            qzero(&dir);
            if (player->unk_1A14 != 0) {
                rot.z = player->h->unk_18;
            }
            yaw = fast_atan2(moby->position.x - player->pos.x, moby->position.y - player->pos.y);
            if ((pad_pressed_within(0x80, 6, 0, player->unk_2534) && player->unk_2F0 >= 0x33) ||
                vec_distance_xy(&moby->position, &player->pos) >= 4.0f || (u8)Out_0041B9F0(player)) {
                if (player->unk_1A14 != 0) {
                    crank_release_player((u8 *)moby, 1);
                    if (crank_vars->unk_34 != 0 && crank_vars->progress == 1.0f) {
                        moby_set_state(moby, 5, -1);
                    } else {
                        moby_set_state(moby, 1, -1);
                    }
                    return;
                }
            }
            if (crank_vars->progress != 1.0f) {
                dir.x = -player->unk_110;
                dir.y = -player->unk_114;
            }
            len = vec_length_xy(&dir);
            if (1.0f < len) {
                divide_vector_xyz(&dir, &dir, len);
            }
            matrix_from_angles(mat, &rot);
            vec4_transform(&dir, &dir, mat);
            fwd.x = fast_cos(player->w->rotation.z);
            fwd.y = fast_sin(player->w->rotation.z);
            fwd.z = 0.0f;
            speed_change = vec3_dot(&crank_vars->dir, &dir) - crank_vars->crank_speed;
            if (0.0022f < speed_change) {
                speed_change = 0.0022f;
            }
            if (speed_change < -0.0022f) {
                speed_change = -0.0022f;
            }
            crank_vars->dir = dir;
            crank_vars->crank_speed = crank_vars->crank_speed + speed_change;
            if (0.07400001f < crank_vars->crank_speed) {
                crank_vars->crank_speed = 0.07400001f;
            }
            if (crank_vars->crank_speed < 0.0f) {
                crank_vars->crank_speed = 0.0f;
            }
            if (fabs_asm(crank_vars->crank_speed) < 0.00055f) {
                crank_vars->crank_speed = 0.0f;
            }
            vec_set_length(&step, &fwd, crank_vars->crank_speed);
            if (player->rail_transfer_frames & 2) {
                if (player->w->cur_seq == 0x33) {
                    hero_anim_set_mp(player, 0x2F, 0, 0, 6.0f);
                }
            }
            if (player->w->cur_seq != 0x33 && player->grind_pose == 0) {
                if (player->w->prev_seq == 0x30 && fabs_asm(crank_vars->crank_speed) == 0.0f) {
                    hero_anim_set_mp(player, 0x2F, 0, 0, 12.0f);
                } else if (player->w->prev_seq == 0x2F) {
                    if (0.0f < crank_vars->crank_speed && crank_vars->progress != 1.0f) {
                        hero_anim_set_mp(player, 0x30, 0, 0, 12.0f);
                    }
                } else if (player->w->prev_seq == 0x30 && 0.044400007f < crank_vars->crank_speed) {
                    hero_anim_set_mp(player, 0x31, 0, 0, 12.0f);
                } else if (player->w->prev_seq == 0x31 && crank_vars->crank_speed < 0.029600004f) {
                    hero_anim_set_mp(player, 0x30, 0, 0, 13.0f);
                } else if (crank_vars->progress == 1.0f) {
                    hero_anim_set_mp(player, 0x2F, 0, 0, 12.0f);
                }
            }
            z = player->pos.z;
            vec_add_ba(&player->pos, &player->pos, &step);
            ang = fast_atan2(moby->position.x - player->pos.x, moby->position.y - player->pos.y);
            step.x = fast_cos(ang) * -1.05f;
            step.y = fast_sin(ang) * -1.05f;
            step.z = 0.0f;
            {
                vu0_v4 tgt;
                vu0_v4 off;
                vec_add_ab(&tgt, &moby->position, &step);
                vec_sub_ab(&off, &tgt, &player->pos);
                off.z = 0.0f;
                back_distance = -vec_length_xy(&off);
                game_spring(&back_distance, 0.0f, 0.0216f, 0.43200004f, 0.14000002f, &crank_vars->back_speed);
                vec_set_length(&off, &off, crank_vars->back_speed);
                vec_add_ba(&player->pos, &player->pos, &off);
            }
            player->pos.z = z;
            player->unk_FD0 = angle_add(1.5707964f, ang);
            StepAngleTowardTarget(&player->angle_x, player->unk_FD0, 0.12566371f, 0);
            crank_vars->fall_speed = crank_vars->fall_speed + 0.00392f;
            player->pos.z = player->pos.z - (crank_vars->fall_speed - 2.0f);
            {
                f32 floor_z = raycast_down_height_front(&player->pos, 0, 0, 0.5f);
                player->pos.z = player->pos.z - 2.0f;
                if (player->pos.z < floor_z) {
                    player->pos.z = floor_z;
                    crank_vars->fall_speed = 0.0f;
                }
            }
            if (player->w->cur_seq != 0x33) {
                t = angle_add(-0.2617994f, ang);
                StepAngleTowardTarget(&moby->rotation.z, t, 0.06283186f, 0);
                if (1.0471976f < angle_sub(moby->rotation.z, t)) {
                    moby->rotation.z = angle_sub(moby->rotation.z, 1.0471976f);
                } else if (angle_sub(moby->rotation.z, t) < -1.0471976f) {
                    moby->rotation.z = angle_add(moby->rotation.z, 1.0471976f);
                }
            }
            crank_vars->turned_angle = crank_vars->turned_angle + angle_between(ang, yaw);
            crank_vars->progress = crank_vars->turned_angle / (crank_vars->turns_needed * 6.2831855f);
            if (1.0f < crank_vars->progress) {
                crank_vars->progress = 1.0f;
            }
            if (crank_vars->progress < 0.0f) {
                crank_vars->progress = 0.0f;
            }
            if (player->unk_1A14 == 0) {
                if (crank_vars->progress == 1.0f) {
                    crank_vars->progress = 0.999f;
                } else if (crank_vars->progress == 0.0f) {
                    crank_vars->progress = 0.001f;
                }
            }
            player->vt->fn30(player);
            if (crank_vars->progress == 1.0f) {
                crank_vars->unk_5C = crank_vars->player_index;
                moby->state_time++;
                k = 0x78;
                if (crank_vars->unk_34 == 0) {
                    k = 0;
                }
                if (((k + 0x3C) * 5 + 2) / 6 < moby->state_time && player->unk_1A14 != 0) {
                    crank_release_player((u8 *)moby, 1);
                    if (crank_vars->unk_34 != 0) {
                        moby_set_state(moby, 5, -1);
                    } else {
                        moby_set_state(moby, 1, -1);
                    }
                }
            }
        }
        break;
    }
    case 4: {
        if (player->unk_1A14 == 0) {
            if ((Dec_0041B9F0(&player->unk_19E4) ^ 0x37) != 0) {
                player->vt->fn34(player, 0x37, 1, 0, 1);
            }
        }
        {
            f32 mat[16] __attribute__((aligned(16)));
            vu0_v4 dir;
            vu0_v4 step;
            vu0_v4 fwd;
            vu0_v4 rot;
            f32 back_distance;
            f32 yaw;
            f32 ang;
            f32 z;
            f32 len;
            f32 speed_change;
            f32 t;
            s32 k;

            rot = (vu0_v4){0.0f, 0.0f, player->unk_23B8, 0.0f};
            qzero(&dir);
            if (player->unk_1A14 != 0) {
                rot.z = player->h->unk_18;
            }
            yaw = angle_add(fast_atan2(moby->position.x - player->pos.x, moby->position.y - player->pos.y), 3.1415927f);
            if ((pad_pressed_within(0x80, 6, 0, player->unk_2534) && player->unk_2F0 >= 0x33) ||
                vec_distance_xy(&moby->position, &player->pos) >= 4.0f || (u8)Out_0041B9F0(player)) {
                if (player->unk_1A14 != 0) {
                    crank_release_player((u8 *)moby, 1);
                    moby_set_state(moby, 1, -1);
                    return;
                }
            }
            if (0.0f < crank_vars->progress) {
                dir.x = player->unk_110;
                dir.y = player->unk_114;
            }
            len = vec_length_xy(&dir);
            if (1.0f < len) {
                divide_vector_xyz(&dir, &dir, len);
            }
            matrix_from_angles(mat, &rot);
            vec4_transform(&dir, &dir, mat);
            fwd.x = fast_cos(player->w->rotation.z);
            fwd.y = fast_sin(player->w->rotation.z);
            fwd.z = 0.0f;
            speed_change = vec3_dot(&crank_vars->dir, &dir) - crank_vars->crank_speed;
            if (0.0022f < speed_change) {
                speed_change = 0.0022f;
            }
            if (speed_change < -0.0022f) {
                speed_change = -0.0022f;
            }
            crank_vars->dir = dir;
            crank_vars->crank_speed = crank_vars->crank_speed + speed_change;
            if (0.07400001f < crank_vars->crank_speed) {
                crank_vars->crank_speed = 0.07400001f;
            }
            if (crank_vars->crank_speed < 0.0f) {
                crank_vars->crank_speed = 0.0f;
            }
            if (fabs_asm(crank_vars->crank_speed) < 0.00055f) {
                crank_vars->crank_speed = 0.0f;
            }
            vec_set_length(&step, &fwd, crank_vars->crank_speed);
            if (player->rail_transfer_frames & 2) {
                if (player->w->cur_seq == 0x33) {
                    hero_anim_set_mp(player, 0x2F, 0, 0, 6.0f);
                }
            }
            if (player->w->cur_seq != 0x33 && player->grind_pose == 0) {
                if (player->w->prev_seq == 0x30 && fabs_asm(crank_vars->crank_speed) == 0.0f) {
                    hero_anim_set_mp(player, 0x2F, 0, 0, 12.0f);
                } else if (player->w->prev_seq == 0x2F) {
                    if (0.0f < crank_vars->crank_speed && 0.0f < crank_vars->progress) {
                        hero_anim_set_mp(player, 0x30, 0, 0, 12.0f);
                    }
                } else if (player->w->prev_seq == 0x30 && 0.044400007f < crank_vars->crank_speed) {
                    hero_anim_set_mp(player, 0x31, 0, 0, 12.0f);
                } else if (player->w->prev_seq == 0x31 && crank_vars->crank_speed < 0.029600004f) {
                    hero_anim_set_mp(player, 0x30, 0, 0, 13.0f);
                } else if (crank_vars->progress == 0.0f) {
                    hero_anim_set_mp(player, 0x2F, 0, 0, 12.0f);
                }
            }
            z = player->pos.z;
            vec_add_ba(&player->pos, &player->pos, &step);
            ang = angle_add(fast_atan2(moby->position.x - player->pos.x, moby->position.y - player->pos.y), 3.1415927f);
            step.x = fast_cos(ang) * 1.05f;
            step.y = fast_sin(ang) * 1.05f;
            step.z = 0.0f;
            {
                vu0_v4 tgt;
                vu0_v4 off;
                vec_add_ab(&tgt, &moby->position, &step);
                vec_sub_ab(&off, &tgt, &player->pos);
                off.z = 0.0f;
                back_distance = -vec_length_xy(&off);
                game_spring(&back_distance, 0.0f, 0.0216f, 0.43200004f, 0.14000002f, &crank_vars->back_speed);
                vec_set_length(&off, &off, crank_vars->back_speed);
                vec_add_ba(&player->pos, &player->pos, &off);
            }
            player->pos.z = z;
            player->unk_FD0 = angle_add(1.5707964f, ang);
            StepAngleTowardTarget(&player->angle_x, player->unk_FD0, 0.12566371f, 0);
            crank_vars->fall_speed = crank_vars->fall_speed + 0.00392f;
            player->pos.z = player->pos.z - (crank_vars->fall_speed - 2.0f);
            {
                f32 floor_z = raycast_down_height_front(&player->pos, 0, 0, 0.5f);
                player->pos.z = player->pos.z - 2.0f;
                if (player->pos.z < floor_z) {
                    player->pos.z = floor_z;
                    crank_vars->fall_speed = 0.0f;
                }
            }
            if (player->w->cur_seq != 0x33) {
                t = angle_add(0.2617994f, ang);
                StepAngleTowardTarget(&moby->rotation.z, t, 0.06283186f, 0);
                if (1.0471976f < angle_sub(moby->rotation.z, t)) {
                    moby->rotation.z = angle_sub(moby->rotation.z, 1.0471976f);
                } else if (angle_sub(moby->rotation.z, t) < -1.0471976f) {
                    moby->rotation.z = angle_add(moby->rotation.z, 1.0471976f);
                }
            }
            crank_vars->turned_angle = crank_vars->turned_angle - angle_between(ang, yaw);
            crank_vars->progress = crank_vars->turned_angle / (crank_vars->turns_needed * 6.2831855f);
            if (1.0f < crank_vars->progress) {
                crank_vars->progress = 1.0f;
            }
            if (crank_vars->progress < 0.0f) {
                crank_vars->progress = 0.0f;
            }
            if (player->unk_1A14 == 0) {
                if (crank_vars->progress == 1.0f) {
                    crank_vars->progress = 0.999f;
                } else if (crank_vars->progress == 0.0f) {
                    crank_vars->progress = 0.001f;
                }
            }
            player->vt->fn30(player);
            if (crank_vars->progress == 0.0f) {
                moby->state_time++;
                k = 0x78;
                if (crank_vars->unk_34 == 0) {
                    k = 0;
                }
                crank_vars->unk_5C = crank_vars->player_index;
                if (moby->state_time >= ((k + 0x3C) * 5 + 2) / 6 && player->unk_1A14 != 0) {
                    crank_release_player((u8 *)moby, 1);
                    moby_set_state(moby, 1, -1);
                }
            }
        }
        break;
    }
    case 5: {
        f32 lo = crank_vars->rest_z - 0.5f;
        if (lo < moby->position.z) {
            moby->position.z = moby->position.z - 0.060000002f;
        }
        if (moby->position.z < lo) {
            moby->position.z = lo;
        }
        crank_release_player((u8 *)moby, 0);
        break;
    }
    }
}
/* localdecomp:end func_L40_0041B9F0 */
