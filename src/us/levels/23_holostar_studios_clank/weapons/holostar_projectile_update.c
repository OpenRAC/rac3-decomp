#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ vu0_v4 pos;
} HolostarProjectileVars;

extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern s32 explosion_spawn_us(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 frame_counter_holostar;
__asm__(".extern D_L23_001DECC0, 16");

/* localdecomp:start func_L23_003AF120 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero_us;
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void math_lerp_vec4_us(void *, void *, void *, f32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern s32 ball_damage_us(void *, f32, s32, void *, void *);
extern void moby_remove_us(void *);
extern void draw_callback2_add(void *, void *);
void holostar_projectile_draw_us(u8 *o);

/* Updates the projectile: a homing one bends its velocity towards the hero, more strongly the
   older it is. Explodes on hitting something or the hero; otherwise moves, removes itself once
   its expiry frame has passed, or queues its draw callback. */
void holostar_projectile_update_us(struct Moby *o)
{
    HolostarProjectileVars *v = o->pvar;
    vu0_v4 d;
    vu0_v4 n;
    HolostarShotDamage hit;
    f32 t;
    vu0_v4 *pos;

    if (v->unk_0C != 0) {
        vec_sub_ba(&d, &hero_us.pickup_point, &o->position);
        vec_set_length_us(&d, &d, vec_length_us(&v->pos));
        t = (f32)o->state_time / 60.0f;
        n = v->pos;
        math_lerp_vec4_us(&v->pos, &n, &d, 0.5f < t ? 0.5f : t);
    }
    pos = &o->position;
    d = *pos;
    vec_add_ab(&n, &d, &v->pos);
    damage_info_fill_unpushed(&hit, o, 0x10003, v->unk_0C != 0 ? 10.0f : 5.0f);
    hit.unk_18 = 3;
    hit.unk_19 = 3;
    hit.oclass = o->oclass;
    hit.unk_20 = 0;
    if (coll_line_us(&d, &n, 0, v->unk_04, &hit) != 0 ||
        ball_damage_us(&n, 0.2f, 0, v->unk_04, &hit) != 0) {
        explosion_spawn_us(pos, v->unk_0C != 0 ? 1.0f : 0.2f, 1, 2, 0x14, 2, 0x14, 0x14, (s16)(v->unk_0C * 8), 0.0f, 0.0f, 2.0f,
                          (s16)v->unk_0C, (s16)v->unk_0C, (s16)v->unk_0C, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove_us(o);
        return;
    }
    *(vu0_q *)pos = *(vu0_q *)&n;
    o->state_time++;
    if (v->unk_08 < frame_counter_holostar)
        moby_remove_us(o);
    else
        draw_callback2_add(holostar_projectile_draw_us, o);
}
/* localdecomp:end func_L23_003AF120 */
