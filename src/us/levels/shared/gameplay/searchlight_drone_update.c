#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_003AAEA0 (src/levels/shared/L19_003AAEA0.c) */
/* localdecomp:start func_L19_003A92C8 */
#include "vu0.h"

typedef struct SearchlightDroneMoby {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 p21[0x21];
    u8 b42;
    u8 b43;
    u8 p44[0x1C];
    u8 b60;
    u8 p61[7];
    void *w68;
    u8 p6C[0x29];
    u8 b95;
    u8 p96[0x14];
    s16 hAA;
} SearchlightDroneMoby;

typedef struct {
    u8 p0[0xA4];
    f32 fA4;
    u8 pA8[0x188];
    SearchlightDroneMoby *w230;
    s16 h234;
    u8 p236[0xA];
    s32 w240;
    s32 w244;
    f32 f248;
    s32 w24C;
    f32 f250;
    f32 f254;
    f32 f258;
    u8 p25C[8];
    s32 w264;
    s32 w268;
    f32 f26C;
    s32 w270;
    s32 w274;
    s32 w278;
    s32 w27C;
    u8 p280[8];
    f32 f288;
    u8 p28C[4];
    u8 x290[0x20];
    u8 x2B0[4];
} SearchlightDroneVars;

typedef struct {
    s32 n;
    s32 pad[3];
    vu0_v4 pt[1];
} SearchlightDronePath;

extern u8 sound_slots_base_us[];
extern SearchlightDronePath *D_L19_0021D500_003A92C8[];
extern s32 searchlight_drone_fire_interval_us;
extern s32 searchlight_drone_fire_anim_frame_us;
extern f32 searchlight_drone_shot_speed_us;
__asm__(".extern D_L19_001DE5A4, 4");
__asm__(".extern D_L19_001DE5A0, 4");
__asm__(".extern D_L19_001DE598, 4");

extern s32 level_chunk_is_current_at(void *);
extern s32 searchlight_drone_common_step();
extern void func_003BD360(void *);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_0039FB08(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void func_00389018(void *, s32, f32);
extern u8 *func_0037E0B8(void *);
extern void walker_step_facing_point(void *, void *);
extern f32 func_003887A0(void *);
extern void func_003BEC60(f32 *, f32, f32 *, f32, f32, f32);
extern void func_00388830(void *, void *, f32);
extern void walker_move_by(void *, void *);
extern f32 func_00388A28(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 func_00388800(void *, void *);
extern void walker_step(void *, void *, f32);
extern void func_003BDA38(void *, s32, void *);
extern s32 func_00388398(void *);
extern f32 moby_anim_frame_number(void *);
extern void func_003BD9A0(void *, s32, void *);
extern void func_003886E8(void *, void *, f32);
extern char *drone_shot_spawn(s32, void *, void *, s32, s32, s32);
extern f32 func_0037E250(f32, f32);
extern void draw_callback2_add(void *, void *);
extern void searchlight_drone_draw(void *);
extern void searchlight_drone_colour_update(void *);

void searchlight_drone_update(SearchlightDroneMoby *m) {
    SearchlightDroneVars *v;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 mtx[4];
    vu0_v4 c;
    f32 speed;
    u8 *e;
    s32 h;

    if (level_chunk_is_current_at(&m->pos) == 0) {
        return;
    }
    v = m->w68;
    if (searchlight_drone_common_step(m) != 0) {
        func_003BD360(m);
        return;
    }
    switch (m->b95) {
    case 1:
        if (moby_substate_entered(m) != 0) {
            if (m->b43 != 0) {
                func_003BE4F0(m, 0, 0, 6);
            }
            h = v->w278;
            if (h != -1) {
                e = sound_slots_base_us + (h << 7);
                if (*(void **)(e + 0xDC) == m && e[0xD0] != 0) {
                    func_0039FB08(h);
                }
            }
            v->w278 = -1;
        }
        {
            s32 h2 = v->w278;
            u8 *e2;
            if (h2 == -1 || (e2 = sound_slots_base_us + (h2 << 7), *(void **)(e2 + 0xDC) != m) || e2[0xD0] == 0) {
                v->w278 = func_0039FE80(0, 4, m);
            }
        }
        if (v->w27C > 0) {
            v->h234 = 0;
            v->w230 = 0;
        }
        if (v->h234 == 1) {
            v->w27C = 600;
            moby_set_state(m, 3, 2);
        }
        angle_approach(&v->f254, 1.5707964f, &v->f250, 0.00043633234f, 0.00043633234f, 0.026179942f, 0);
        func_00389018(v->x2B0, 1, v->f254);
        break;
    case 2:
        if (moby_substate_entered(m) != 0) {
            h = v->w278;
            if (h != -1) {
                e = sound_slots_base_us + (h << 7);
                if (*(void **)(e + 0xDC) == m && e[0xD0] != 0) {
                    func_0039FB08(h);
                }
            }
            v->w278 = -1;
        }
        {
            s32 h2 = v->w278;
            u8 *e2;
            if (h2 == -1 || (e2 = sound_slots_base_us + (h2 << 7), *(void **)(e2 + 0xDC) != m) || e2[0xD0] == 0) {
                v->w278 = func_0039FE80(2, 4, m);
            }
        }
        if (v->w230 != 0) {
            u8 *p = func_0037E0B8(v->w230);
            if (p != 0) {
                p[0x31] = 0xFF;
            }
        }
        if (v->h234 == 0 || v->w27C == 0) {
            v->w27C = 600;
            moby_set_state(m, 4, 1);
        }
        break;
    case 3:
        break;
    }

    switch (m->b20) {
    case 1:
        moby_state_entered(m);
        if (v->w244 >= 0) {
            moby_set_state(m, 2, -1);
        } else {
            walker_step_facing_point(m, v->x290);
        }
        break;
    case 2: {
        SearchlightDronePath *path = D_L19_0021D500_003A92C8[v->w244];
        s32 dir = (v->w264 < v->w268) ? -1 : 1;
        s32 next = v->w268 + dir;
        f32 len;
        a = *(path->pt + next);
        vec_sub_ba(&b, &a, &m->pos);
        len = func_003887A0(&b);
        speed = 0.0f;
        func_003BEC60(&speed, len, &v->f26C, 0.0016666667f, 0.0016666667f, 0.050000004f);
        func_00388830(&b, &b, speed);
        walker_move_by(m, &b);
        walker_turn_towards(m, func_00388A28(b.x, b.y));
        vec_sub_ba(&b, &m->pos, &a);
        if (len < speed || func_003887A0(&b) < v->fA4) {
            v->w268 = next;
            if ((dir > 0 && next >= path->n - 1) || (dir < 0 && next <= 0)) {
                speed = 0.0f;
                v->w264 = (dir > 0) ? 0 : path->n - 1;
            }
        }
        break;
    }
    case 3:
        if (moby_state_entered(m) != 0) {
            v->w274 = 1;
            if (m->b43 != 1) {
                func_003BE4F0(m, 1, 0, 6);
            }
        } else if (m->b60 & 2) {
            v->w240 = 1;
            moby_set_state(m, 5, -1);
        }
        break;
    case 4:
        if (moby_state_entered(m) != 0) {
            v->w274 = 0;
            if (m->b43 != 5) {
                func_003BE4F0(m, 5, 0, 6);
            }
        } else if (m->b60 & 2) {
            v->w240 = 0;
            moby_set_state(m, 1, 1);
        }
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            if (m->b43 != 2) {
                func_003BE4F0(m, 2, 0, 6);
            }
            v->w270 = searchlight_drone_fire_interval_us;
        }
        if (func_00388800(&m->pos, &v->w230->pos) > 8.0f) {
            moby_set_state(m, 6, -1);
        }
        walker_step(m, &m->pos, func_00388A28(v->w230->pos.x - m->pos.x, v->w230->pos.y - m->pos.y));
        func_003BDA38(m, 0, &a);
        {
            f32 d = func_00388800(&a, &v->w230->pos);
            f32 ang = -func_00388A28(d, v->w230->pos.z - a.z);
            angle_approach(&v->f254, ang, &v->f250, 0.00043633234f, 0.00043633234f, 0.026179942f, 0);
        }
        func_00389018(v->x2B0, 1, v->f254);
        if (func_00388398(&v->w270) != 0) {
            func_003BE4F0(m, 3, 0, 6);
            v->w24C = 1;
            v->w270 = searchlight_drone_fire_interval_us;
        }
        if (v->w24C != 0 && moby_anim_frame_number(m) > (f32)searchlight_drone_fire_anim_frame_us) {
            s32 i;
            v->w24C = 0;
            for (i = 6; i < 8; i++) {
                s32 t;
                s32 k;
                func_003BD9A0(m, i, mtx);
                vec_sub_ba(&a, &v->w230->pos, &m->pos);
                func_003886E8(&a, &a, 1.1f);
                vec_add_ba(&b, &m->pos, &a);
                b.z += 0.3f;
                vec_sub_ab(&c, &b, &mtx[3]);
                func_00388830(&c, &c, searchlight_drone_shot_speed_us);
                t = v->w230->hAA;
                k = 0;
                if (t == 0x57) {
                    k = 1;
                }
                if (t == 0x1AA0) {
                    k = 2;
                }
                if (t == 0x1BD3) {
                    k = 2;
                }
                drone_shot_spawn((s32)m, &mtx[3], &c, (s32)v->w230, 120, k);
            }
        }
        if (m->b42 == 3 && (m->b60 & 2) && m->b43 != 2) {
            func_003BE4F0(m, 2, 0, 6);
        }
        break;
    case 6:
        walker_step_facing_point(m, &v->w230->pos);
        if (func_00388800(&m->pos, &v->w230->pos) < 8.0f) {
            moby_set_state(m, 5, -1);
        }
        break;
    case 7:
        break;
    }

    a = m->pos;
    func_003BEC60(&a.z, v->f288 + v->f258 + func_0037E250(-0.1f, 0.1f), &v->f248, 0.0011111111f, 0.0011111111f, 0.033333335f);
    vec_sub_ab(&b, &a, &m->pos);
    walker_move_by(m, &b);
    draw_callback2_add(searchlight_drone_draw, m);
    searchlight_drone_colour_update(m);
}
/* localdecomp:end func_L19_003A92C8 */
