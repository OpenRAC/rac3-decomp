#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"

extern struct CollisionResult collision_result_l18_us;
extern s32 vehicle_shot_l18_coll_line(s32, void *, void *, s32, void *, s32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void vec_reflect(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vehicle_shot_l18_explode(u8 *, void *, void *, f32, f32);
extern void moby_remove_us(void *);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ VehicleShotL18UpdateView *vars;
} M_00323518;

/* localdecomp:start func_L18_003230E8 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk_24;
} U_00323760;
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ u128_t unk_10;
    /* 0x20 */ u128_t pos;
    /* 0x30 */ struct Moby *moby;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ u8 pad48[0x5C - 0x48];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ s32 unk_60;
} VehicleShotUpdateVars;
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ u128_t pos;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ U_00323760 *pclass;
    /* 0x28 */ u8 pad28[4];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 pad30;
    /* 0x31 */ u8 in_view;
    /* 0x32 */ u8 pad32[0x68 - 0x32];
    /* 0x68 */ VehicleShotUpdateVars *pvar;
    /* 0x6C */ u8 pad6C[0xAA - 0x6C];
    /* 0xAA */ u16 oclass;
    /* 0xAC */ u8 padAC[0xF4 - 0xAC];
    /* 0xF4 */ f32 unk_F4;
    /* 0xF8 */ f32 unk_F8;
} VehicleShotUpdateMoby;
typedef struct {
    /* 0x00 */ u128_t unk_00;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 oclass;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad24[4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 pad2C[4];
} VehicleShotL18UpdateVehicleShotDamageInfo;
typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ struct Moby *unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u128_t unk_20;
    /* 0x30 */ u8 pad30[0x10];
    /* 0x40 */ u128_t unk_40;
} G_00323760;
__asm__(".extern D_L18_001DC7E4, 4");
__asm__(".extern D_L18_001DC7E8, 4");
__asm__(".extern D_L18_001DC7EC, 4");
__asm__(".extern D_L18_001DC7F0, 4");
extern f32 vehicle_shot_speed_us;
extern f32 vehicle_shot_turn_damping_us;
extern f32 vehicle_shot_turn_accel_us;
extern f32 vehicle_shot_turn_max_speed_us;
extern void vehicle_shot_l18_draw_glow(u8 *);
extern void draw_callback_add(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_spring_step(f32, f32, f32, f32, f32, f32 *);
extern f32 vec_length_xy_us(void *);
extern f32 vec_length_us(void *);
extern void set_vector_length_xy_us(void *, void *, f32);
extern s32 timer_tick_us(void *);

/* Update of the spiral shot: turns towards its aim point, advances, and tests the path with a
   damaging line check. It explodes when it hits something and is removed when it leaves the world
   or its time runs out. */
void vehicle_shot_l18_update_us(VehicleShotUpdateMoby *o) {
    VehicleShotUpdateVars *m;
    u128_t ray[2];
    vu0_v4 v;
    VehicleShotL18UpdateVehicleShotDamageInfo s;
    vu0_v4 w;
    s32 hit;
    struct Moby *t;
    struct Moby *t2;
    u128_t *src;
    vu0_v4 *pw;
    u128_t *pos;
    f32 k;

    if (o == 0 || (m = o->pvar) == 0) {
        return;
    }
    o->scale += (o->pclass->unk_24 - o->scale) * 0.05f;
    m->unk_38 += (vehicle_shot_speed_us - m->unk_38) * 0.1f;
    draw_callback_add(vehicle_shot_l18_draw_glow, o);
    vec_sub_ba(&v, &m->unk_10, &o->pos);
    o->unk_F8 = angle_spring_step(o->unk_F8, fast_atan2_us(v.x, v.y),
                               vehicle_shot_turn_accel_us, vehicle_shot_turn_damping_us, vehicle_shot_turn_max_speed_us, &m->unk_3C);
    o->unk_F4 = angle_spring_step(o->unk_F4, -fast_atan2_us(vec_length_xy_us(&v), v.z),
                               vehicle_shot_turn_accel_us, vehicle_shot_turn_damping_us, vehicle_shot_turn_max_speed_us, &m->unk_40);
    vec_sub_ab(&v, &m->unk_10, &m->pos);
    if (vec_length_us(&v) < 6.0f) {
        m->unk_44 *= vec_length_us(&v) / 6.0f;
    } else {
        m->unk_44 += 0.1f;
    }
    dir_from_angles_us(&ray[1], m->unk_38, o->unk_F8, -o->unk_F4);
    if (o->in_view != 0) {
        vehicle_shot_l18_emit_trail_us(o, &ray[1]);
    }
    pos = &o->pos;
    ray[0] = o->pos;
    vec_add_ab(&m->pos, &m->pos, &ray[1]);
    o->pos = m->pos;
    if (((f32 *)&o->pos)[0] < 0.0f || ((f32 *)&o->pos)[1] < 0.0f || ((f32 *)&o->pos)[2] < 0.0f) {
        moby_remove_us(o);
        return;
    }
    s.unk_10 = o;
    s.unk_14 = 0x1030001;
    s.unk_1C = m->unk_5C;
    s.unk_20 = 1;
    s.unk_00 = ray[1];
    set_vector_length_xy_us(&s, &s, 1.0f);
    ((f32 *)&s.unk_00)[2] = 1.0f;
    ((f32 *)&s.unk_00)[3] = 5627.9248f;
    s.unk_18 = 3;
    s.unk_19 = 3;
    s.oclass = o->oclass;
    s.unk_28 = m->unk_60;
    hit = vehicle_shot_l18_coll_line(-1, ray, pos, 0, m->moby, (s32)&s);
    if (hit != 0) {
        t = ((G_00323760 *)&collision_result_l18_us)->unk_18;
        if ((t != 0 && t != m->moby && t->oclass != 0x15A5) || ((G_00323760 *)&collision_result_l18_us)->unk_1C > 0) {
            src = &((G_00323760 *)&collision_result_l18_us)->unk_20;
            o->pos = *src;
            dir_from_angles_us(&ray[1], m->unk_38, o->unk_F8, -o->unk_F4);
            pw = &w;
            vec_reflect(pw, &ray[1], &((G_00323760 *)&collision_result_l18_us)->unk_40);
            vec_set_length_us(pw, pw, 0.033333335f);
            k = 1.5f;
            t2 = ((G_00323760 *)&collision_result_l18_us)->unk_18;
            if (t2 != 0 && t2 != m->moby && t2->oclass != 0x15A5) {
                k = 2.5f;
            }
            vehicle_shot_l18_explode((u8 *)m->moby, pw, pos, k, m->unk_5C);
            moby_remove_us(o);
            return;
        }
    }
    if (timer_tick_us(m->unk_34) != 0) {
        moby_remove_us(o);
    }
}
/* localdecomp:end func_L18_003230E8 */
