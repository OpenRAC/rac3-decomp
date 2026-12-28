#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "vu0.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_0052CF88 */

extern int rumble_start_id(s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern void *hero_aim_target_mp(void *, s32, s32, f32, f32, f32, f32, f32, s32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 vec_distance_us(void *, void *);
extern struct DamageRecord *moby_damage_record_us(u8 *);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern f32 vec_length_us(void *);
extern s32 moby_get_guber(void *);
extern u8 *vehicle_find_by_moby(s32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern u8 *laser_bolt_spawn_us(vu0_q *, vu0_q *, s32, s32, s32, s32, u32, f32, f32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 shot_event_send_us(struct VehicleRecord *, s32, s32, s32, s32);
extern s32 timer_tick_short_us(void *);
__asm__(".extern D_L39_0024AD00_0052D4E8, 4");
extern vu0_v4 D_L39_0024AD00_0052D4E8[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AC4C_0052D4E8, 4");
extern f32 D_L39_0024AC4C_0052D4E8;
__asm__(".extern D_L39_0024ACE4_0052D4E8, 4");
extern f32 D_L39_0024ACE4_0052D4E8;
__asm__(".extern D_L39_0024AC48_0052D4E8, 4");
extern s32 D_L39_0024AC48_0052D4E8;
__asm__(".extern D_L39_0024ACE0_0052D4E8, 2");
extern u16 D_L39_0024ACE0_0052D4E8;

typedef struct {
    /* 0x000 */ u8 pad_00[0x140];
    /* 0x140 */ vu0_q unk_140;
} VehicleType0DriverFireDataView;

typedef struct {
    /* 0x000 */ u8 pad_00[0x270];
    /* 0x270 */ vu0_q unk_270;
} VehicleType0DriverFireData;



/* The driver's gun: finds a target ahead, marks it, leads it by its velocity, and on a fire
   button spawns a bolt from one of two alternating gun points, then waits out the cooldown. */
void vehicle_type0_driver_fire_us(struct Moby *a0)
{
    struct VehicleType0Vars *g = a0->pvar;
    struct VehicleType0Record2 *c = g->vehicle;
    struct VehicleRecord *pl = c->driver;
    u8 *m;
    struct Moby *r;
    VehicleType0DriverFireDataView *t;
    struct Moby *hit;
    struct DamageRecord *h;
    u8 *e;
    s32 st;
    s32 id;
    s16 oc;
    f32 sc;
    f32 d;
    f32 a;
    s32 mask;
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;

    if (pl->unk_1A14 == 0) {
        return;
    }
    if (pl->unk_320 > 0) {
        return;
    }
    if (c->unk_308 <= 0.0f) {
        return;
    }
    st = a0->class_byte;
    if (st == 10) {
        return;
    }
    if (st == 11) {
        return;
    }
    if (st == 7) {
        return;
    }
    if (st == 8) {
        return;
    }
    ((struct Moby *)c->vehicle_moby)->collision = 0;
    v20 = ((struct Moby *)c->vehicle_moby)->matrix[0];
    vec_scale_us(&v0, (u8 *)c->vehicle_moby + 0xE0, 0.5f);
    vec_add_ab(&v0, &v0, (u8 *)c->vehicle_moby + 0x10);
    r = hero_aim_target_mp(pl, (s32)&v0, (s32)&v20, DEG_TO_RAD(5.0f), DEG_TO_RAD(10.0f), 70.0f, DEG_TO_RAD(40.0f), DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, 1);
    ((struct Moby *)c->vehicle_moby)->collision = ((struct MobyClass *)((struct Moby *)c->vehicle_moby)->pclass)->collision;
    vec_rotate_by_matrix_us(&v0, &D_L39_0024AD00_0052D4E8[c->unk_2FE], a0->matrix);
    vec_add_ab(&v0, &v0, &a0->position);
    if (r != 0) {
        sc = 0.1f;
        d = vec_distance_us(pl->camera, &r->position) / 150.0f;
        h = moby_damage_record_us(r);
        if (h != 0) {
            sc = h->aim_height;
        }
        vec_scale_us(&v30, &r->matrix[2], sc);
        vec_add_ab(&v30, &r->position, &v30);
        a = fabs_asm(0.9f - d * 0.65f);
        m = c->vehicle_moby;
        if (pl->unk_1A14 != 0) {
            reticle_marker_add(pl->player, m, 0xFF0FFF0F, &v30, 0x26, -1, 4,
                              a, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
        vec_sub_ab(&v10, &v30, &v0);
        sc = vec_length_us(&v10);
        qzero(&v40);
        e = (u8 *)moby_get_guber(r);
        t = 0;
        if (e != 0) {
            t = (e[3] & 0xF) ? 0 : e;
        }
        if (t != 0) {
            *(vu0_q *)&v40 = t->unk_140;
            v40.z += 0.015f;
        } else {
            oc = r->oclass;
            if (oc < 0x1080) {
                if (oc >= 0x107C) {
                    *(vu0_q *)&v40 = ((VehicleType0DriverFireData *)vehicle_find_by_moby((s32)r))->unk_270;
                }
            }
        }
        if (0.0f < sc) {
            vec_scale_us(&v40, &v40, D_L39_0024AC4C_0052D4E8 / sc);
            vec_scale_us(&v10, &v10, (c->speed + 1.5000001f) / sc);
        } else {
            vec_scale_us(&v40, &v40, D_L39_0024AC4C_0052D4E8);
            vec_scale_us(&v10, &v10, c->speed + 1.5000001f);
        }
        vec_add_ab(&v10, &v10, &v40);
    } else {
        dir_from_angles_us(&v10, c->speed + 1.5000001f, ((struct Moby *)c->vehicle_moby)->rotation.z, -(((struct Moby *)c->vehicle_moby)->rotation.y + 0.03f));
    }
    if ((((struct VehicleType0DriverFireRecord *)pl->unk_2534)->unk_1A0 & 0x28) && g->timer <= 0) {
        id = pl->controller;
        mask = 0x80000000;
        hit = laser_bolt_spawn_us((vu0_q *)&v0, (vu0_q *)&v10, (s32)a0, 1, (s32)&mask, id, 0xFFFFFFFF, 6.0f, D_L39_0024ACE4_0052D4E8);
        moby_play_sound_mp(3, 0, a0);
        rumble_start_id(D_L39_0024AC48_0052D4E8, (s32)pl->unk_2534);
        if (hit != 0) {
            hit->guber = pl->shooter;
            st = shot_event_send_us(pl, 6, (s32)hit, (s32)r, 0);
            ((struct VehicleType0DriverFireVars2 *)hit->pvar)->unk_44 = st;
            ((struct VehicleType0DriverFireVars2 *)hit->pvar)->unk_24 = 60;
            ((struct VehicleType0DriverFireVars2 *)hit->pvar)->unk_28 = NTSC_FRAME_TIME;
            c->unk_2FE ^= 1;
            g->timer = D_L39_0024ACE0_0052D4E8;
        }
    }
    timer_tick_short_us(&g->timer);
}
/* localdecomp:end func_L39_0052CF88 */
