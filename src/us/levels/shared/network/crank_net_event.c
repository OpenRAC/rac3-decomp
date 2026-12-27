#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"

/* NTSC-U version of `crank_net_event`. Constants changed from PAL to NTSC-U: 150 -> 180. */
/* localdecomp:start func_L40_0041AA98 */


typedef struct {
    f32 progress;
    f32 unk_04;
    s32 progress_time;
    s32 claim_progress;
    u8 pad10[4];
    s32 unk_14;
    f32 turned_angle;
    u8 pad1C[4];
    s32 cuboid_index;
    s32 fall_speed;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
    s32 unk_34;
    u8 pad38[0x18];
    s32 mp_player_index;
    u8 pad54[8];
    s32 unk_5C;
} CrankVars;


extern struct MpPlayerTable *mp_player_table_us[8] __attribute__((section(".sdata")));
extern u8 mp_game_cameras_l40_us[];
extern u8 *level_cuboids_l40_us;
extern void guber_event_read(void *, void *, s32);
extern void crank_release_player(void *, s32);
extern void camera_scripted_set_mp(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set_position(s32, void *);
extern void camera_class5_set_floats(s32, f32, f32);
extern void moby_set_state(void *, s32, s32);

/* Handles a received network message for a moby: for kind 1 it reads two values, decides whether
 * the new sender takes over (by the larger value, then the lower id) and sets up the player's
 * camera and state with moby_set_state. */
void crank_net_event_us(struct Moby *m, SMsg *msg) {
    CrankVars *vars;
    s32 kind;
    struct MpPlayerTable *p;
    s32 doit;
    u8 reset;
    s32 a;
    s32 b;
    f32 f;
    s32 g;
    s32 h;

    kind = msg->unk_00 & 0xF;
    vars = m->pvar;
    switch (kind) {
    case 1:
        guber_event_read(msg, &a, 4);
        guber_event_read(msg, &b, 4);
        if (a == -1) {
            if (b > vars->claim_progress) {
                vars->claim_progress = b;
                crank_release_player(m, 0);
            }
            break;
        }
        doit = 0;
        if (vars->mp_player_index == -1) {
            doit = 1;
        } else if (vars->mp_player_index != a) {
            if (b > vars->claim_progress) {
                doit = 1;
            } else if (b == vars->claim_progress && a < vars->mp_player_index) {
                doit = 1;
            }
            if (doit) {
                crank_release_player(m, 0);
            }
        }
        p = mp_player_table_us[a];
        if (doit && p != 0) {
            vars->claim_progress = b;
            vars->unk_14 = 0;
            vars->mp_player_index = p->unk_2544;
            ((CrankNetEventView *)p->unk_14)->fn34(p, 0x37, 1, 1, 1);
            m->update_dist = 0xFF;
            if (p->unk_1A14) {
                camera_scripted_set_mp(p->player, mp_game_cameras_l40_us + p->player * 0x460, mp_game_cameras_l40_us + p->player * 0x460 + 0x10, 3, 0xB4, 0);
                camera_scripted_set_angles(p->player, level_cuboids_l40_us + vars->cuboid_index * 128 + 0x70);
                camera_scripted_set_position(p->player, level_cuboids_l40_us + vars->cuboid_index * 128 + 0x30);
                camera_class5_set_floats(p->player, vars->unk_28, vars->unk_2C);
            }
            if (vars->unk_34 == 0) {
                moby_set_state(m, 3, -1);
                if (p->unk_2558->unk_04->unk_40 == 0) {
                    moby_set_state(m, 4, -1);
                }
            } else {
                moby_set_state(m, 3, -1);
            }
            vars->fall_speed = 0;
            vars->turned_angle = vars->progress * (vars->unk_30 * 6.28318548f);
        } else {
            m->update_dist = 0x20;
        }
        break;
    case 0:
        guber_event_read(msg, &f, 4);
        guber_event_read(msg, &g, 4);
        guber_event_read(msg, &h, 4);
        guber_event_read(msg, &reset, 1);
        if (reset) {
            crank_release_player(m, 0);
        }
        if (vars->progress_time < (s32)(msg->unk_04 + (msg->unk_00 >> 13))) {
            struct MpPlayerTable *q = 0;
            if (vars->mp_player_index >= 0) {
                q = mp_player_table_us[vars->mp_player_index];
            }
            if (g != 0 || q == 0 || q->unk_1A14 == 0) {
                vars->progress = f;
            }
            vars->progress_time = msg->unk_04 + (msg->unk_00 >> 13);
            vars->unk_04 = f;
            if (vars->progress == 0.0f || vars->progress == 1.0f) {
                vars->unk_5C = h;
            }
            if (vars->unk_34 != 0 && g != 0) {
                if (vars->progress == 1.0f) {
                    moby_set_state(m, 5, -1);
                } else if (m->state == 5) {
                    moby_set_state(m, 1, -1);
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L40_0041AA98 */
