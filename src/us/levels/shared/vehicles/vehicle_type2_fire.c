#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vehicles_types.h"
#include "structs/mp_match.h"

extern VehicleType2BoltSpawnResult *energy_bolt_spawn_us(f32, void *, s32, void *, s32, s32, s32, s32);

/* localdecomp:start func_L39_0052CA10 */
#include "vu0.h"


typedef struct VehicleType2FirePvars {
    u8 pad0[0x1D8];
    s32 muzzle_index;
    s32 fire_cooldown;
    u8 pad1E0[0x1F8 - 0x1E0];
    VehicleType2FireSeat *unk_1F8;
    u8 pad1FC[4];
    u8 unk_200[0x10];
    u8 pad210[0x28C - 0x210];
    s32 moby;
    u8 pad290[0x2A0 - 0x290];
    f32 unk_2A0[4];
    f32 lock_progress;
    u8 pad2B4[0x310 - 0x2B4];
    vu0_q aim_point;
} VehicleType2FirePvars;


extern struct MpMatchSettings *D_001D5F30_sda_0052CA10;
/* per-function alias: the file declares D_L39_0024AAE0 without a section, which this function reads through $gp */
extern f32 D_L39_0024ABF0_0052CA10 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024ABF0_0052CA10, 4");
extern s32 timer_tick_us(void *);
extern void moby_joint_matrix_us(void *, s32, void *);
extern f32 vec_distance_us(void *, void *);
extern void moby_aim_point_mp(s32, void *, s32);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rumble_start_id(s32, void *);
extern s32 shot_event_send_us(void *, s32, void *, s32, void *);

/*
 * Fires the driver's twin guns while a fire button is held: aims from the current muzzle at the
 * aim point (leading towards the locked target once the lock is at least 0.9), spawns the
 * projectile with rumble, sends the shot event, then switches muzzle and waits 7 frames. 0xA :
 * 0xB' (movn), the u32 -1 argument, sda float with section(".sdata") + .extern 4.
 */
void vehicle_type2_fire_us(struct Moby *self) {
    VehicleType2FirePvars *o = *(struct VehicleType2FirePvars **)&self->pvar;
    VehicleType2FireDriver *m = o->unk_1F8->driver;
    struct {
        u8 m[0x30];
        vu0_q v30;
        vu0_q v40;
        vu0_q v50;
        vu0_q v60;
    } L;
    f32 f20;
    f32 d;
    struct Moby *r;
    struct MpMatchSettings *g;
    s32 k;

    timer_tick_us(&o->fire_cooldown);
    if (o->fire_cooldown > 0) {
        return;
    }
    if (m->unk_320 > 0) {
        return;
    }
    if ((m->unk_2534->unk_1A0 & 0xA8) == 0) {
        return;
    }
    moby_joint_matrix_us(self, o->muzzle_index, &L);
    if (o->lock_progress >= 0.9f) {
        f32 f21;
#ifdef VERSION_KR
        f32 reach;
#endif

        f20 = (o->lock_progress - 0.9f) / 0.100000024f;
#ifdef VERSION_KR
        f21 = vec_distance_us(&L.v30, &o->aim_point);
        reach = 1.2500001192092896f;
        f21 = f21 / reach;
#else
        f21 = vec_distance_us(&L.v30, &o->aim_point) / 1.2500001192092896f;
#endif
        moby_aim_point_mp(o->moby, &L.v50, 0);
        vec_scale_us(&L.v60, o->unk_2A0, f21 * f20);
        vec_add_ab(&L.v50, &L.v50, &L.v60);
    } else {
        L.v50 = o->aim_point;
    }
    vec_sub_ab(&L.v40, &L.v50, &L.v30);
    d = vec3_dot_us(&L.v40, &L);
    if (d > 0.0f) {
        vec_set_length_us(&L.v40, &L.v40, 1.2500001192092896f);
    } else {
        vec_set_length_us(&L.v40, o->unk_200, 1.2500001192092896f);
    }
    g = D_001D5F30_sda_0052CA10;
    k = m->team;
    if (*(s32 *)&g->mode == 2) {
        k = 0;
    }
    r = ((struct Moby *(*)(f32, void *, void *, void *, s32, u32, s32, s32))energy_bolt_spawn_us)(D_L39_0024ABF0_0052CA10, self, &L.v40, &L.v30, 0, -1, 1, k);
    rumble_start_id(0x1B, m->unk_2534);
    if (r != 0) {
        r->guber = m->guber;
        ((VehicleType2BoltPvars *)r->pvar)->unk_30 = shot_event_send_us(m, o->muzzle_index == 0 ? 0xA : 0xB, r, 0, &L.v40);
    }
    o->muzzle_index = (o->muzzle_index + 1) & 1;
    o->fire_cooldown = 8;
}
/* localdecomp:end func_L39_0052CA10 */
