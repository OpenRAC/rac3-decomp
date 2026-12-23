#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_0041B2D0 (src/levels/shared/L40_0041B2D0.c): 150 -> 180 */
/* localdecomp:start func_L40_0041AA98 */
typedef struct {
    u8 pad0[0x34];
    void (*fn34)(void *, s32, s32, s32, s32);
} SVt_0041B2D0;

typedef struct {
    u8 pad0[0x40];
    s32 w40;
} SC_0041B2D0;

typedef struct {
    u8 pad0[4];
    SC_0041B2D0 *c;
} SB_0041B2D0;

typedef struct {
    u8 pad0[0x14];
    SVt_0041B2D0 *vt;
    u8 pad18[0x1A14 - 0x18];
    u8 b1A14;
    u8 pad1A15[0x24C9 - 0x1A15];
    u8 b24C9;
    u8 pad24CA[0x2544 - 0x24CA];
    s32 w2544;
    u8 pad2548[0x10];
    SB_0041B2D0 *p2558;
} CrankPlayer;

typedef struct {
    f32 f0;
    f32 f4;
    s32 w8;
    s32 wC;
    u8 pad10[4];
    s32 w14;
    f32 f18;
    u8 pad1C[4];
    s32 w20;
    s32 w24;
    f32 f28;
    f32 f2C;
    f32 f30;
    s32 w34;
    u8 pad38[0x18];
    s32 w50;
    u8 pad54[8];
    s32 w5C;
} CrankVars;

typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0xF];
    u8 b30;
    u8 pad31[0x37];
    CrankVars *vars;
} CrankMoby;

typedef struct {
    u32 w0;
    s32 w4;
} SMsg_0041B2D0;

extern CrankPlayer *mp_player_table_us[8] __attribute__((section(".sdata")));
extern u8 mp_game_cameras_l40_us[];
extern u8 *level_cuboids_l40_us;
extern void guber_event_read(void *, void *, s32);
extern void crank_release_player(void *, s32);
extern void camera_scripted_set_mp(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set_position(s32, void *);
extern void func_L04_003FB828(s32, f32, f32);
extern void moby_set_state(void *, s32, s32);

/* Handles a received network message for a moby: for kind 1 it reads two values, decides whether
 * the new sender takes over (by the larger value, then the lower id) and sets up the player's
 * camera and state with moby_set_state. */
void crank_net_event(CrankMoby *m, SMsg_0041B2D0 *msg) {
    CrankVars *vars;
    s32 kind;
    CrankPlayer *p;
    s32 doit;
    u8 reset;
    s32 a;
    s32 b;
    f32 f;
    s32 g;
    s32 h;

    kind = msg->w0 & 0xF;
    vars = m->vars;
    switch (kind) {
    case 1:
        guber_event_read(msg, &a, 4);
        guber_event_read(msg, &b, 4);
        if (a == -1) {
            if (b > vars->wC) {
                vars->wC = b;
                crank_release_player(m, 0);
            }
            break;
        }
        doit = 0;
        if (vars->w50 == -1) {
            doit = 1;
        } else if (vars->w50 != a) {
            if (b > vars->wC) {
                doit = 1;
            } else if (b == vars->wC && a < vars->w50) {
                doit = 1;
            }
            if (doit) {
                crank_release_player(m, 0);
            }
        }
        p = mp_player_table_us[a];
        if (doit && p != 0) {
            vars->wC = b;
            vars->w14 = 0;
            vars->w50 = p->w2544;
            p->vt->fn34(p, 0x37, 1, 1, 1);
            m->b30 = 0xFF;
            if (p->b1A14) {
                camera_scripted_set_mp(p->b24C9, mp_game_cameras_l40_us + p->b24C9 * 0x460, mp_game_cameras_l40_us + p->b24C9 * 0x460 + 0x10, 3, 0xB4, 0);
                camera_scripted_set_angles(p->b24C9, level_cuboids_l40_us + vars->w20 * 128 + 0x70);
                camera_scripted_set_position(p->b24C9, level_cuboids_l40_us + vars->w20 * 128 + 0x30);
                func_L04_003FB828(p->b24C9, vars->f28, vars->f2C);
            }
            if (vars->w34 == 0) {
                moby_set_state(m, 3, -1);
                if (p->p2558->c->w40 == 0) {
                    moby_set_state(m, 4, -1);
                }
            } else {
                moby_set_state(m, 3, -1);
            }
            vars->w24 = 0;
            vars->f18 = vars->f0 * (vars->f30 * 6.28318548f);
        } else {
            m->b30 = 0x20;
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
        if (vars->w8 < (s32)(msg->w4 + (msg->w0 >> 13))) {
            CrankPlayer *q = 0;
            if (vars->w50 >= 0) {
                q = mp_player_table_us[vars->w50];
            }
            if (g != 0 || q == 0 || q->b1A14 == 0) {
                vars->f0 = f;
            }
            vars->w8 = msg->w4 + (msg->w0 >> 13);
            vars->f4 = f;
            if (vars->f0 == 0.0f || vars->f0 == 1.0f) {
                vars->w5C = h;
            }
            if (vars->w34 != 0 && g != 0) {
                if (vars->f0 == 1.0f) {
                    moby_set_state(m, 5, -1);
                } else if (m->b20 == 5) {
                    moby_set_state(m, 1, -1);
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L40_0041AA98 */
