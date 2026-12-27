#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/gameplay/triggered_hazard_update.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L07_003A70B0 */
s32 arena_controller_hero_in_area(s32, s32);
void moby_set_state(void *, s32, s32);

/* Update of a triggered arena object: it waits for its controller's trigger, initializes itself
   to state 1 and moves to state 2 once it has a key. */
void triggered_hazard_update(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct TriggeredHazardVars *vars = moby->pvar;
    s32 state;

    if (moby->state != 0) {
        if (vars->controller != 0) {
            if (arena_controller_hero_in_area(vars->controller, vars->key) == 0) {
                return;
            }
        }
    }
    state = moby->state;
    if (state != 1) {
        if (state >= 2) {
            return;
        }
        if (state != 0) {
            return;
        }
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x40;
        moby->in_view = 0;
        vars->controller = 0;
        vars->key = -1;
        moby_set_state(moby, 1, -1);
    } else {
        if (vars->key != -1) {
            moby_set_state(moby, 2, -1);
        }
    }
}
/* localdecomp:end func_L07_003A70B0 */

/* localdecomp:start func_L07_003A7178 */

/* Places an idle triggered object at a position and gives it its controller and key, saving
   where it was. Returns 0 if it is already in use. */
s32 triggered_hazard_activate(struct Moby *moby, vu0_q *position, s32 controller, s32 key) {
    struct TriggeredHazardVars *vars = moby->pvar;

    if (vars->key != -1) {
        return 0;
    }
    moby->update_dist = 0x40;
    moby->draw_dist = 0x40;
    moby->in_view = 1;
    moby->scale = moby->pclass->scale;
    vars->position = moby->position;
    *(vu0_q *)&moby->position = *position;
    vars->key = key;
    vars->controller = controller;
    vars->unk_6C |= 1;
    return 1;
}
/* localdecomp:end func_L07_003A7178 */

/* localdecomp:start func_L07_003A71E8 */
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern void moby_set_state(void *, s32, s32);
/* Switches a triggered object off: moves it back to its saved position, clears the key and
   returns it to state 0. */
void triggered_hazard_deactivate(struct Moby *moby) {
    struct TriggeredHazardVars *vars = moby->pvar;
    if (vars->key != -1) {
        moby->position = vars->position;
        *(vu0_q *)&vars->position = *(vu0_q *)zero_vector;
        vars->key = -1;
        moby_set_state(moby, 0, -1);
    }
}
/* localdecomp:end func_L07_003A71E8 */

/* localdecomp:start func_L07_003A7238 */
extern s32 timer_tick_short(void *);
extern void vec_scale(void *, void *, f32);
extern void whip_simulate(void *);
extern void draw_callback2_add(void *, void *);
extern void whip_draw(void *);
extern void whip_hit_check(void *);

/* Update of a whip-like rope moby: in state 3 eases its end point to the target it was given,
   blends between shape presets, simulates the rope, queues its drawing and runs a hit check when
   one was requested. */
void whip_update(struct Moby *moby) {
    struct WhipVars *vars = moby->pvar;
    vu0_v4 step;

    switch (moby->state) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        if (timer_tick_short(&vars->timer) != 0) {
            *(vu0_q *)&vars->unk_130 = *(vu0_q *)vars->unk_2B4;
        } else {
            vec_sub_ba(&step, vars->unk_2B4, &vars->unk_2A0);
            vec_scale(&step, &step, 1.0f / (f32)vars->timer);
            vec_add_ab(&vars->unk_2A0, &vars->unk_2A0, &step);
            vars->unk_130 = vars->unk_2A0;
        }
        break;
    }
    if (vars->current != (s32)vars->target) {
        (moby->state_time)++;
        if (1.0f <= (f32)moby->state_time * vars->unk_29C) {
            vars->current = (s32)vars->target;
        }
    }
    whip_simulate(moby);
    draw_callback2_add(whip_draw, moby);
    if (vars->unk_2BC != 0) {
        whip_hit_check(moby);
        vars->unk_2BC = 0;
    }
}
/* localdecomp:end func_L07_003A7238 */

/* localdecomp:start func_L07_003A7378 */
extern struct Moby *moby_spawn(s32, s32);
extern void moby_attach_to_joint(struct Moby *, struct Moby *, s32, s32);
extern void moby_update_bounds(void *);
extern void whip_init_rope(struct Moby *);
/* Spawns a whip (class 0x1980) on one of the owner's joints with a vector parameter, damage and
   a float parameter, and lays out its rope. Returns the moby, or 0 if none was free. */
struct Moby *whip_spawn(struct Moby *owner, u8 joint, vu0_v4 *vector, u8 damage, f32 scale) {
    vu0_v4 copy = *vector;
    struct Moby *whip = moby_spawn(0x1980, 0x2C0);
    struct WhipVars *vars;
    if (whip) {
        struct MobyClass *moby_class = whip->pclass;
        whip->update_dist = 0xFF;
        whip->draw_dist = owner->draw_dist;
        whip->scale = moby_class->scale * 0.3f;
        whip->mode_flags |= 0x100;
        vars = whip->pvar;
        moby_set_state(whip, 0, 0);
        whip->parent = owner;
        moby_attach_to_joint(owner, whip, joint, 0);
        whip->mode_flags &= ~2;
        vars->damage = damage;
        vars->joint = joint;
        vars->unk_2BC = 0;
        *(vu0_v4 *)&vars->vector = copy;
        vars->scale = scale;
        moby_update_bounds(whip);
        whip_init_rope(whip);
    }
    return whip;
}
/* localdecomp:end func_L07_003A7378 */

/* localdecomp:start func_L07_003A7488 */
extern s32 D_L07_001DE350_sda;
extern s32 D_L07_001DE370_sda;
extern s32 D_L07_001DE390_sda;
extern s32 D_L07_001DE3B0_sda;
__asm__(".extern D_L07_001DE350_sda, 4");
__asm__(".extern D_L07_001DE370_sda, 4");
__asm__(".extern D_L07_001DE390_sda, 4");
__asm__(".extern D_L07_001DE3B0_sda, 4");

typedef struct {
    /* 0x000 */ u8 pad_00[0x2BC];
    /* 0x2BC */ s8 unk_2BC;
} WhipRequestHitVarsView;


/* Changes the whip's state, and so its shape preset, blending to it over the given number of
   frames. Does nothing if it is already in that state. */
void whip_set_state(struct Moby *moby, s32 state, s32 frames) {
    struct WhipVars *vars;

    if (state == moby->state) {
        return;
    }
    vars = moby->pvar;
    vars->unk_29C = 1.0f / (f32)frames;
    switch (state) {
    case 0:
        vars->target = &D_L07_001DE350_sda;
        break;
    case 1:
        vars->target = &D_L07_001DE370_sda;
        break;
    case 2:
        vars->target = &D_L07_001DE390_sda;
        break;
    case 4:
        vars->target = &D_L07_001DE3B0_sda;
        break;
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L07_003A7488 */

/* localdecomp:start func_L07_003A7540 */
/* Asks the whip to check for hits on its next update. */
void whip_request_hit(struct Moby *moby) {
    if (moby != 0) {
        ((WhipRequestHitVarsView *)moby->pvar)->unk_2BC = 1;
    }
}
/* localdecomp:end func_L07_003A7540 */

/* localdecomp:start func_L07_003A7558 */
typedef struct {
    vu0_q points[20];
    vu0_q previous[20];
    u8 pad280[0x10];
    f32 *current;
    f32 *target;
    u8 pad298[0x22];
    u8 joint;
} WhipVars;
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
__asm__(".extern D_L07_001DE350_sda, 4");
/* Lays the whip's 20 rope points out straight from its owner's joint, with no velocity, using
   the first shape preset. */
void whip_init_rope(struct Moby *moby) {
    vu0_q matrix[4];
    vu0_q segment;
    vu0_q origin;
    struct WhipVars *vars = moby->pvar;
    vu0_q *point;
    s32 count;
    moby_joint_matrix(moby->parent, vars->joint, matrix);
    origin = matrix[3];
    *(vu0_q *)&vars->points = origin;
    *(vu0_q *)&vars->previous = origin;
    vec_set_length(&segment, matrix, *(f32 *)&D_L07_001DE350_sda);
    point = vars->point;
    count = 18;
    do {
        vec_add_ab(point, point - 1, &segment);
        count--;
        point[20] = *point;
        point++;
    } while (count >= 0);
    vars->target = &D_L07_001DE350_sda;
    *(f32 * *)&vars->current = (f32 *)&D_L07_001DE350_sda;
}
/* localdecomp:end func_L07_003A7558 */

/* localdecomp:start func_L07_003A75E0 */
extern s32 D_L07_001DE3D0_sda;
__asm__(".extern D_L07_001DE3D0_sda, 4");
extern f32 D_L07_001DE3D8_sda;
__asm__(".extern D_L07_001DE3D8_sda, 4");
extern void whip_shape_lerp(WhipShape *, f32, void *, void *);
extern void whip_constrain_points_003A75E0(void *, void *, s32, s32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 lensq_cc2e8(void *);

/* Simulates one frame of the rope: holds the first points rigid along the joint, moves the rest
   with damping and gravity, keeps neighbors at segment length and keeps points off the floor and
   away from the owner. */
void whip_simulate(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct WhipSimulateVars *vars = moby->pvar;
    WhipShape shape;
    vu0_v4 gravity;
    vu0_v4 t;
    vu0_v4 p;
    vu0_v4 d;
    vu0_v4 e;
    u8 *pp;
    u8 *w;
    s32 a;
    s32 i;
    s32 j;
    s32 jj;
    s32 k;
    s32 m;
    f32 distance_squared;
    f32 f20;
    f32 x;
    vu0_v4 *q;
    vu0_v4 *q2;
    vu0_v4 *p3;

    whip_shape_lerp(&shape, (f32)moby->state_time * vars->unk_29C, vars->unk_290, vars->unk_294);
    if (moby->state_time < (D_L07_001DE3D0_sda * 5 + 2) / 6) {
        shape.scale = D_L07_001DE3D8_sda;
    }
    *(vu0_q *)&t = 0;
    t.z = shape.unk_04;
    w = &vars->unk_150[304];
    gravity = t;
    moby_attach_to_joint(moby->parent, moby_ptr, vars->joint, 0);
    moby->mode_flags = moby->mode_flags & 0xFFFD;
    vars->position = moby->position;
    vars->position2 = moby->position;
    vec_set_length(&t, moby->matrix, shape.unk_00);
    pp = (u8 *)&p;
    for (a = 1; a < shape.unk_15; a++) {
        vec_add_ab((u8 *)vars + a * 16, (u8 *)vars + a * 16 - 16, &t);
        ((vu0_q *)vars)[a + 20] = ((vu0_q *)vars)[a];
    }
    q = (vu0_v4 *)vars + shape.unk_15;
    q2 = (vu0_v4 *)vars + (shape.unk_15 + 20);
    for (j = shape.unk_15; j < 20; j++, q++, q2++) {
        p = *q;
        vec_sub_ba(&d, q, q2);
        vec_scale(&d, &d, shape.scale);
        vec_add_ab(q, q, &d);
        vec_add_ab(q, q, &gravity);
        *(vu0_q *)q2 = *(vu0_q *)&p;
    }
    for (k = 0; k < shape.unk_14; k++) {
        for (p3 = (vu0_v4 *)vars, jj = 0; jj < 19; p3++, jj++) {
            m = 1;
            if (shape.unk_17 != 0 && jj + 1 < 20) {
                for (;;) {
                    s32 ok;
                    f32 dist = (f32)m * shape.unk_00;
                    whip_constrain_points_003A75E0(p3, p3 + m, jj >= shape.unk_15, jj + m >= shape.unk_15, dist * dist);
                    m++;
                    ok = (jj + m < 20);
                    if (m > shape.unk_17 || !ok) {
                        break;
                    }
                }
            }
        }
    }
    vec_rotate_by_matrix(pp, w, moby->parent->matrix);
    vec_add_ab(&p, &p, &moby->parent->position);
    for (q = (vu0_v4 *)vars, i = 0; i < 20; i++, q++) {
        f32 minz = shape.unk_0C + vars->unk_298;
        if (q->z < minz) {
            q->z = minz;
        }
        if (i < shape.unk_16) {
            continue;
        }
        vec_sub_ab(&d, &p, q);
        f20 = shape.unk_10 * shape.unk_10;
        distance_squared = lensq_cc2e8(&d);
        x = f20 / (distance_squared + f20) - 0.5f;
        if (0.0f < x) {
            vec_scale(&e, &d, x + x);
            vec_sub_ab(q, q, &e);
        }
        if (!(q->z < p.z)) {
            continue;
        }
        d.z = 0.0f;
        distance_squared = lensq_cc2e8(&d);
        x = f20 / (distance_squared + f20) - 0.5f;
        if (0.0f < x) {
            vec_scale(&e, &d, x + x);
            vec_sub_ab(q, q, &e);
        }
    }
}
/* localdecomp:end func_L07_003A75E0 */

/* localdecomp:start func_L07_003A79F0 */

/* Pulls two rope points towards the given squared rest length, moving whichever ends are marked
   as free. */
void whip_constrain_points(vu0_v4 *first, vu0_v4 *second, s32 move_first, s32 move_second, f32 rest_squared) {
    vu0_v4 delta;

    vec_sub_ab(&delta, second, first);
    rest_squared = rest_squared / (lensq_cc2e8(&delta) + rest_squared);
    vec_scale(&delta, &delta, rest_squared - 0.5f);
    if (move_first != 0) {
        vec_sub_ab(first, first, &delta);
    }
    if (move_second != 0) {
        vec_add_ab(second, second, &delta);
    }
}
/* localdecomp:end func_L07_003A79F0 */
