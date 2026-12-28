#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"
#include "structs/enemies_types.h"
#include "structs/particle.h"

extern void moby_point_position_us(struct Moby *a0, s32 a1, u8 *a2);

/* localdecomp:start func_L13_003C3CE0 */
#include "vu0.h"


extern u8 D_L13_001D66B0_003C3CE0[8] __attribute__((section(".sdata")));
extern u8 *D_L13_0021EFF4[];
extern u8 *coll_result_holostar_ratchet_us[];
extern void moby_point_position_us(struct Moby *, s32, u8 *);
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void math_lerp_vec4_us(void *, void *, void *, f32);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line_us(void *, void *, s32, s32, s32);
extern void func_L01_0032FE90_003C3CE0(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);
extern void func_L01_004026A0_003C3CE0(void *, void *);
extern void tyhrranoid_missile_trail_draw(u8 *);


static __inline__ void steer_003C5EA8(struct SteerRecord *s) {
    vu0_v4 a;
    vu0_v4 b;
    a = s->unk_00;
    b = s->unk_10;
    math_lerp_vec4_us(s, &a, &b, 0.005f);
    if (0.5f < vec_length_us(s)) {
        vec_set_length_us(s, s, 0.5f);
    }
    if (s->unk_20 == 1) {
        vec_set_length_us(s, s, 0.5f);
    }
}

/* Update of a homing projectile. It leaves embers, after 60 frames steers towards the wanted
   velocity, turns to face its motion and moves. It explodes when it hits something or after 100
   frames, and keeps a short history of nose positions for its trail. */
void tyhrranoid_missile_update_us(struct Moby *o) {
    vu0_v4 v90;
    struct TyhrranoidMissileVars *s;
    struct Particle *r;
    s32 n;
    s32 hit;
    s32 owner;
    f32 rnd;
    s32 i;
    u8 *p;

    s = o->pvar;
    if (o->state_time >= 0x79) {
        func_L01_0032FE90_003C3CE0(&o->position, 0, 6, 6, 6, 6, 10, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove_us(o);
        return;
    }
    moby_point_position_us(o, 0, (u8 *)&v90);
    n = rand_below_us(0x28);
    rnd = rand_range_us(500.0f, 1500.0f);
    r = particle_spawn_ember_us(&v90, D_L13_001D66B0_003C3CE0, 0x14, 0x60, 0x101010, n, 252000.016f, rnd, 1.0f, 0.0f, 0.0f);
    if (r != 0) {
        r->texture = *D_L13_0021EFF4[0];
        r->blend = 0x44;
    }
    if (o->state_time >= 0x3D) {
        if (s->unk_20 != 0) {
            steer_003C5EA8(s);
        }
    }
    {
        vu0_v4 a;
        u8 *pos;
        a = o->position;
        pos = &o->position;
        vec_rotate_axis_us(s, s, &s->unk_10, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
        o->rotation.y = -fast_atan2_us(vec_length_xy_us(s), s->unk_00.z);
        o->rotation.z = fast_atan2_us(s->unk_00.x, s->unk_00.y);
        o->rotation.x = angle_add_us(o->rotation.x, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
        vec_add_ba(&o->position, &o->position, s);
        owner = (s32)o->parent;
        moby_list_coll_on();
        hit = coll_line_us(&a, pos, 0, owner, 0);
    }
    if (hit != 0) {
        struct Moby *g = coll_result_holostar_ratchet_us[0x18 / 4];
        if (g != 0 && g->oclass == 0x186D && g->state != 2 && g->state != 5) {
            g->state = 4;
        }
    }
    moby_list_coll_off();
    if (hit != 0) {
        struct Moby *g = coll_result_holostar_ratchet_us[0x18 / 4];
        if (g == 0 || (u32)((u16)g->oclass - 0x199A) >= 3) {
            func_L01_0032FE90_003C3CE0(&coll_result_holostar_ratchet_us[0x20 / 4], 0, 6, 6, 6, 6, 10, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove_us(o);
            return;
        }
    }
    {
        vu0_v4 b;
        b = v90;
        i = 3;
        p = s->unk_50;
        for (; i > 0; i--) {
            ((TyhrranoidMissileUpdateTrailPoint *)p)->unk_10 = *(vu0_q *)p;
            p -= 0x10;
        }
        s->pts = b;
    }
    s->unk_24 = s->unk_24 + 1;
    if (s->unk_24 >= 4) {
        func_L01_004026A0_003C3CE0(tyhrranoid_missile_trail_draw, o);
    }
    o->state_time = o->state_time + 1;
}
/* localdecomp:end func_L13_003C3CE0 */
