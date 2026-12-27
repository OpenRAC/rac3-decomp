#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `vehicle_update_gunner` in src/levels/shared/vehicles/vehicle_update_damage.c:
 * frame counter `net_time_us`, w2F0 threshold 0x1F (PAL 0x1A).
 */
/* localdecomp:start func_L39_00667750 */
typedef union Vec_00667750 {
    vu0_q q;
    f32 f[4];
} Vec_00667750;
typedef union Buf_00667750 {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} Buf_00667750;
typedef struct Ent_00667750 {
    s32 a, b, c, d, e;
    void (*f)(void *);
    s32 g;
} Ent_00667750;
typedef struct MpVehicleAimView {
    u8 pad0[0x210];
    Vec_00667750 unk_210;
    Vec_00667750 unk_220;
    u8 pad230[0x2D0 - 0x230];
    struct Moby *moby;
    u8 pad2D4[0x2E4 - 0x2D4];
    s32 aim_send_time;
    u8 pad2E8[0x2F8 - 0x2E8];
    s32 flags;
    s16 type;
    u8 pad2FE[0x328 - 0x2FE];
    s32 unk_328;
} MpVehicleAimView;
typedef struct Sub2530_00667750 {
    u8 pad0[0x27B];
    u8 unk_27B;
} Sub2530_00667750;
typedef struct Sub2534_00667750 {
    u8 pad0[0x1A4];
    s32 unk_1A4;
} Sub2534_00667750;
typedef struct VehicleGunnerHero {
    u8 pad0[0x20];
    vu0_q matrix_x;
    vu0_q matrix_y;
    vu0_q matrix_z;
    u8 pad50[0xA0 - 0x50];
    vu0_q position;
    vu0_q rotation;
    u8 padC0[0x2F0 - 0xC0];
    s32 state_timer;
    u8 pad2F4[0x19E4 - 0x2F4];
    u8 state;
    u8 pad19E5[0x1A14 - 0x19E5];
    u8 is_local;
    u8 pad1A15[0x2450 - 0x1A15];
    s32 camera_request;
    u8 pad2454[0x2476 - 0x2454];
    u8 unk_2476;
    u8 pad2477[0x24C9 - 0x2477];
    u8 local_player;
    u8 pad24CA[0x2528 - 0x24CA];
    MpVehicleAimView *vehicle;
    u8 pad252C[4];
    Sub2530_00667750 *own_camera;
    Sub2534_00667750 *unk_2534;
    u8 pad2538[0x254C - 0x2538];
    s32 seat_state;
} VehicleGunnerHero;

extern u8 hero_value_decode_table_us[];
extern s32 net_time_us[];
extern struct VehicleTypeCallbacks vehicle_type_callbacks_us[];
extern void hero_trail_reset_mp(void *);
extern void pad_history_clear(void *);
extern void vehicle_find_exit_position(void *, void *, s32);
extern void vehicle_remove_gunner_us(void *, void *, s32);
extern void hero_teleport_mp_us(void *, void *, void *, s32, s32);
extern f32 angle_between_us(f32, f32);
extern void vehicle_send_state_us(void *, s32, s32, s32, s32);

static __inline__ u32 DecU_00667750(u8 *q) {
    Buf_00667750 buf;
    u32 r;

    if (*q == 0) {
        r = 0;
    } else {
        u32 x;
        s32 n = *q;
        s32 k = ((u32)q - n) & 7;
        s32 m = n + 1;
        s32 i;
        u8 *d = buf.b;

        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        x = buf.w[0] ^ (u32)q;
        buf.w[0] = x;
        buf.w[1] ^= x;
        r = buf.w[1];
    }
    return r;
}

static __inline__ f32 DecF_00667750(u8 *q) {
    Buf_00667750 buf;
    u32 x;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0.0f;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    x = buf.w[0] ^ (u32)q;
    buf.w[0] = x;
    buf.w[1] ^= x;
    return buf.f[1];
}

static __inline__ s32 LeF_00667750(u8 *q, f32 v) {
    return DecF_00667750(q) <= v;
}

/* Per-frame update of a local hero in the gunner seat: runs the vehicle class's callback, holds
   the hero on the vehicle, lets him out (exit button, death or blocking state, unless done is
   set), and sends the aim vector when it has changed, at most every 0x39 frames. */
void vehicle_update_gunner_us(VehicleGunnerHero *a, s32 a1) {
    MpVehicleAimView *o;
    Vec_00667750 v;
    s32 cur;
    u8 host;

    if (a->seat_state != 6) {
        return;
    }
    o = a->vehicle;
    if (o == 0) {
        return;
    }
    if (vehicle_type_callbacks_us[o->type].unk_14 != 0) {
        ((Ent_00667750 *)vehicle_type_callbacks_us)[o->type].f(o->moby);
    }
    if (a->is_local == 0) {
        return;
    }
    cur = net_time_us[0];
    if (!(o->flags & 0x8000000)) {
        a->camera_request = 0x1D;
    }
    a->position = *(vu0_q *)&o->moby->position;
    a->rotation = *(vu0_q *)&o->moby->rotation;
    a->matrix_x = *(vu0_q *)&o->moby->matrix;
    a->matrix_y = *(vu0_q *)&o->moby->matrix[1];
    a->matrix_z = *(vu0_q *)&o->moby->matrix[2];
    hero_trail_reset_mp(a);
    if (a1 == 0 && o->moby->class_byte != 0xB) {
        if ((a->state_timer >= 0x1F && (a->unk_2534->unk_1A4 & 0x10)) || (u8)LeF_00667750(&a->unk_2476, 0.0f) || (host = (a->own_camera != 0 ? (a->own_camera->unk_27B != 0 && (DecU_00667750(&a->state) ^ 0x31) == 0) : 0))) {
            pad_history_clear(a->unk_2534);
            o->unk_328 = a->local_player + 1;
            vehicle_find_exit_position(o, &v, 0);
            vehicle_remove_gunner_us(o, a, 1);
            hero_teleport_mp_us(a, &v, &a->rotation, 1, 0);
        }
    }
    if (cur >= o->aim_send_time + 0x39) {
        if (angle_between_us(o->unk_220.f[0], o->unk_210.f[0]) > 0.03f ||
            angle_between_us(o->unk_220.f[1], o->unk_210.f[1]) > 0.03f ||
            angle_between_us(o->unk_220.f[2], o->unk_210.f[2]) > 0.03f) {
            o->aim_send_time = cur;
            vehicle_send_state_us(o, cur, 0, 0, 1);
            o->unk_220 = o->unk_210;
        }
    }
}
/* localdecomp:end func_L39_00667750 */
