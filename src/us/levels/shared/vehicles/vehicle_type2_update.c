#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/sound.h"
#include "structs/globals_movie.h"
#include "structs/vehicles_types.h"

/* declared by functions of L39_0052BCA8.c, which this file was cut from */
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L39_0052B850 */
#include "vu0.h"
__asm__(".extern D_L39_002412A0, 16");
__asm__(".extern D_L39_0024ABC0, 8");
__asm__(".extern D_L39_0024ABD0, 8");
__asm__(".extern D_L39_0024ABE0, 4");
extern s32 *mp_local_player_count_us;
extern u8 hero_value_decode_table_us[];
__asm__(".extern D_L39_0024AC00, 16");
__asm__(".extern D_L39_0024AC10, 16");
__asm__(".extern D_L39_00242AB0, 16");
extern vu0_v4 D_L39_0024AC00 __attribute__((section(".sdata")));
extern vu0_v4 D_L39_0024AC10 __attribute__((section(".sdata")));
extern vu0_v4 zero_vector_mp_us __attribute__((section(".sdata")));
extern u8 vehicle_type2_camera_eye_offset_us[] __attribute__((section(".sdata")));
extern vu0_v4 D_L39_0024ABD0[] __attribute__((section(".sdata")));
extern f32 vehicle_type0_bolt_lifetime;
extern struct MpPlayerSettings mp_player_settings_us;
typedef struct {
    s32 collector_uid;
    u8 unk_04[0x10];
    VehicleType2UpdateHeroVtable *vtable;
    u8 unk_18[0x88];
    vu0_v4 position;
    vu0_v4 rotation;
    u8 unk_C0[0x11C2];
    u16 unk_1282;
    u8 unk_1284[0x760];
    u8 state;
    u8 unk_19E5[0x1];
    u8 unk_19E6;
    u8 unk_19E7[0x2D];
    u8 is_local;
    u8 unk_1A15[0xAB4];
    u8 player_index;
    u8 unk_24CA[0x66];
    VehicleType2UpdateHeroCamera *own_camera;
    u8 unk_2534[0x10];
    s32 unk_2544;
} Type2Driver;
typedef struct {
    u8 unk_00[0xB0];
    vu0_v4 target;
    u8 unk_C0[0x144];
    f32 target_z;
    f32 target2;
    u8 unk_20C[0x24];
    vu0_v4 position;
    u8 unk_240[0x4];
    f32 unk_244;
    f32 rotation_z;
    u8 unk_24C[0x4];
    vu0_v4 position2;
    vu0_v4 rotation;
    u8 unk_270[0x18];
    u8 rate[16];
    f32 unk_298;
    u8 unk_29C[0x34];
    VehicleType2UpdateView *unk_2D0;
    u8 unk_2D4[0x4];
    Type2Driver *ratchet;
    u8 unk_2DC[0x1C];
    u32 unk_2F8;
} Type2Vehicle;
typedef struct {
    u8 pad0;
    u8 active;
    u8 pad2[0xE];
    vu0_v4 transform;
    vu0_v4 scale;
    u8 pad30[0x10];
    vu0_v4 rotation;
    vu0_v4 speed;
    vu0_v4 target;
    f32 factor;
    u8 pad74[4];
    void *owner;
} JointState;

/* The camera initializer writes this complete 0x150-byte record. */
typedef struct {
    u8 pad0[0x30];
    vu0_v4 position;
    u8 pad40[0x4C];
    s32 moby;
    u8 pad90[0x20];
    f32 f2B0;
    f32 f2B4;
    f32 f2B8;
    u8 padBC[4];
    vu0_v4 v2C0;
    vu0_v4 v2D0;
    s16 s2E0;
    s16 s2E2;
    void (*f2E4)(void *);
    u8 padE8[0x38];
    f32 f320;
    f32 length;
    u8 pad128[4];
    s32 f32C;
    u8 pad130[8];
    s32 f338;
    u8 pad13C[4];
    vu0_v4 position140;
} CameraState;

typedef struct {
    f32 *unk_00;
    u8 unk_04[0x6C];
    f32 health;
    s16 max_health;
    u8 unk_76[0x8];
    u8 life_state;
    u8 unk_7F[0x1];
    f32 aim_height;
    u8 unk_84[0x1E];
    u8 unk_A2;
    u8 unk_A3[0x1D];
    Type2Driver *driver;
    u8 unk_C4[0xC];
    JointState jointD0;
    JointState joint150;
    u8 pad1D0[0x10];
    f32 unk_1E0;
    u8 unk_1E4[0x4];
    f32 vel_x;
    u8 unk_1EC[0x8];
    s32 slot;
    Type2Vehicle *vehicle;
    s32 player;
    CameraState camera;
} Type2VehiclePvars;


static __inline__ u32 Dec_0052BDB8(u8 *q, VehicleType2UpdateHeroValueBuf *buf) {
    u32 r;
    s32 n;
    s32 m;
    s32 k;
    s32 i;
    u8 *d;

    if (*q == 0) {
        r = 0;
    } else {
        n = *q;
        m = n + 1;
        k = ((s32)q - n) & 7;
        d = buf->b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        buf->w[0] ^= (u32)q;
        buf->w[1] ^= buf->w[0];
        r = buf->w[1];
    }
    return r;
}

static __inline__ s32 IsState_0052BDB8(Type2Driver *p, u32 st, VehicleType2UpdateHeroValueBuf *buf) {
    u8 r;

    if (p->own_camera != 0) {
        r = 0;
        if (p->own_camera->unk_27B != 0 && (Dec_0052BDB8(&p->state, buf) ^ st) == 0) {
            r |= 1;
        }
    } else {
        r = 0;
    }
    return r;
}
extern void moby_remove_us(s32);
extern f32 height_above_ground(void *, void *, void *);
extern void autoaim_table_add(u32, s32);
extern void vehicle_type2_reset(void *);
extern void vehicle_class_register(s32, void (*)(void *), s32, s32, s32, s32, s32, s32);
extern Type2Vehicle *vehicle_create_us(s32, void *, u32, s32, s32, f32);
extern s32 hero_local_index(void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void fps_cam_init_us(CameraState *, vu0_q *, s32, f32, f32);
extern void camera_scripted_set_mp(s32, void *, void *, s32, s32, s32);
extern f32 vec_length_us(void *);
extern f32 approach_eased_us(f32 *, f32 *, f32, f32, f32, f32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 moby_state_entered(void *);
extern f32 vec_move_towards(f32, u8 *, u8 *);
extern f32 angle_spring(f32 *, f32 *, s32, f32, f32, f32, f32);
extern void joint_layer_drive(void *, JointState *, void *, f32, f32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, f32, f32, s32, s32, f32, f32, f32, f32, f32);
extern void moby_aim_point_mp(u8 *, u8 *, void *);
extern s32 colour_lerp_us(s32, s32, f32);
extern f32 vec_distance_us(void *, void *);
extern void vehicle_guber_event_new(void *, s32, u16, s32);
extern void vehicle_spawn_smoke_us(void *, void *);
extern void sound_stop_mp(s32);
extern void vehicle_type2_release_driver(void *);
/* Retail supplies a mode in a1. This callback only reads the object. */
extern void vehicle_type2_camera_update_us(void *, s32);
extern void vehicle_type2_animate(void *);
extern void vehicle_type2_fire_us(void *);
extern void vehicle_type2_seat_driver(void *);
extern void mp_auto_aim_search(void *);
extern u8 mp_sound_state_us[];

/* Update of a multiplayer vehicle (guber type 2). Sets it up, waits for a driver, rises to its
   riding height when a local driver boards, then drives it, follows the network state for a
   remote driver, draws the lock-on markers and releases the driver when they leave. */
void vehicle_type2_update_us(struct Moby *o) {
    Type2VehiclePvars *st = o->pvar;
    Type2Vehicle *g = st->vehicle;
    Type2Driver *p;
    vu0_v4 vc;
    VehicleType2UpdateHeroValueBuf tm;
    vu0_v4 vb;

    if (st->unk_A2 == 1) {
        moby_remove_us((s32)o);
        return;
    }
    p = 0;
    if (g != 0) {
        p = g->ratchet;
        if (p != 0) {
            st->driver = p;
        }
    }
    if (*mp_local_player_count_us >= 2) {
        o->lod_dist = 1;
    }
    switch (o->state) {
    case 0: {
        Type2VehiclePvars *t = o->pvar;
        t->unk_00 = &t->health;
        o->mode_flags |= 0x5020;
        t->max_health = 0x32;
        t->life_state = 3;
        t->health = 50.0f;
        t->aim_height = 2.0f;
        o->pclass->kind = 5;
        height_above_ground(&o->position, o, &o->position);
        o->pending_flags &= 0xE7;
        autoaim_table_add((u32)o, -1);
        vehicle_class_register(2, vehicle_type2_reset, 0, 0, 0, 0, 0, 0);
        g = vehicle_create_us(2, o, 0xFFFFFFFF, 3600, 0x17100008, 2.0f);
        t->vehicle = g;
        o->guber = g;
        o->draw_dist = 0x1FF;
        o->update_dist = 0xFF;
        vehicle_type2_reset(o);
        moby_set_state(o, 1, -1);
        break;
    }
    case 1:
    case 5:
        if (o->state == 1) {
            if (hero_local_index(g->ratchet) >= 0) {
                vec_rotate_by_matrix_us(&tm.v, &D_L39_0024AC00, o->matrix);
                vec_add_ab(&tm.v, &tm.v, &o->position);
                p->vtable->unk_34(p, 0x8F, 1, 0, 1);
                st->player = p->player_index;
                camera_scripted_set_mp(p->player_index, p->own_camera, &p->own_camera->facing, 3, 0x3C, 0);
                vec_rotate_by_matrix_us(&vb, vehicle_type2_camera_eye_offset_us, o->matrix);
                vec_add_ba(&vb, &vb, &o->position);
                fps_cam_init_us(&st->camera, (vu0_q *)&vb, (s32)o, o->rotation.z, 0.0f);
                st->camera.s2E0 = 1;
                if (ASIA_OR((u8)mp_player_settings_us.time[g->ratchet->unk_2544] < 2, mp_player_settings_us.time[g->ratchet->unk_2544] == 0)) {
                    st->camera.s2E0 = 9;
                }
                st->camera.f2B4 = DEG_TO_RAD(60.0f);
                st->camera.f2B8 = -DEG_TO_RAD(50.0f);
                st->camera.v2D0.y = vehicle_type0_bolt_lifetime * DEG_TO_RAD(1.0f);
                st->camera.f320 = 120.0f;
                st->camera.length = vec_length_us(D_L39_0024ABD0);
                st->camera.s2E2 = p->unk_1282;
                st->camera.f32C = p->player_index;
                st->camera.f338 = p->unk_2544;
                st->camera.f2E4 = mp_auto_aim_search;
                st->camera.v2C0 = D_L39_0024ABD0[0];
                st->camera.v2D0 = zero_vector_mp_us;
                moby_set_state(o, 2, -1);
                break;
            } else {
                if (g->ratchet != 0) {
                    g->position2 = o->position;
                    vec_rotate_by_matrix_us(&vc, &D_L39_0024AC10, o->matrix);
                    vec_add_ab(&g->position2, &g->position2, &vc);
                    g->rotation = o->rotation;
                    g->ratchet->vtable->unk_34(g->ratchet, 0x8F, 1, 0, 1);
                    moby_set_state(o, 3, -1);
                }
            }
        }
        if (fabs_asm(o->position.z - g->unk_298 + 1.0f) > 0.01f) {
            approach_eased_us(&o->position.z, &st->vel_x, g->unk_298 - 1.0f, 0.00055555557f, 0.00055555557f, 0.033333335f);
        }
        break;
    case 2:
        if (moby_state_entered(o) != 0) {
            moby_play_sound_mp(3, 0, o);
            st->unk_1E0 = 0;
        }
        approach_eased_us(&o->position.z, &st->vel_x, g->unk_298, 0.0016666667f, 0.0016666667f, 0.100000009f);
        if (g->ratchet == 0 || (u8)IsState_0052BDB8(g->ratchet, 0x31, &tm)) {
            if (g->ratchet != 0 && (u8)IsState_0052BDB8(g->ratchet, 0x31, &tm) && g->ratchet->is_local != 0) {
                vehicle_guber_event_new(g, g->ratchet->collector_uid, 4, -1);
            }
            vehicle_type2_release_driver(o);
            moby_set_state(o, 1, -1);
            if (st->slot != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(mp_sound_state_us + st->slot * 128);
                if (e->owner == o && e->state != 0) {
                    sound_stop_mp(st->slot);
                }
            }
            st->slot = -1;
        } else {
            vehicle_type2_camera_update_us(o, 0);
            vehicle_type2_animate(o);
            vehicle_type2_fire_us(o);
            vehicle_type2_seat_driver(o);
            if (fabs_asm(o->position.z - g->unk_298) <= st->vel_x) {
                moby_set_state(o, 4, -1);
            }
        }
        break;
    case 3:
        vec_move_towards(0.033333335f, (u8 *)&o->position, (u8 *)&g->target);
        angle_spring(&o->rotation.z, (f32 *)g->rate, 0, g->target2, 0.025f, 0.15f, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
        if (g->ratchet == 0) {
            moby_set_state(o, 1, -1);
        } else {
            vec_rotate_by_matrix_us(&tm.v, &D_L39_0024AC00, o->matrix);
            vec_add_ab(&tm.v, &tm.v, &o->position);
            g->position2 = tm.v;
            g->ratchet->position = tm.v;
            g->rotation = o->rotation;
            g->ratchet->rotation = o->rotation;
        }
        st->jointD0.target.z = g->target_z;
        st->joint150.target.z = g->target_z;
        joint_layer_drive(o, &st->jointD0, (void *)2, 0.01f, 0.15f);
        joint_layer_drive(o, &st->joint150, (void *)3, 0.01f, 0.15f);
        break;
    case 4:
        if (g->unk_2D0->unk_BC == 10) break;
        if (st->camera.f2B0 >= 0.9f) {
            f32 t;
            f32 f;
            u32 c;
            reticle_marker_add(st->player, o, 0x600F0FFF, 0, 0x21, 1.0f, 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            moby_aim_point_mp((u8 *)st->camera.moby, (u8 *)&tm.v, 0);
            t = (st->camera.f2B0 - 0.9f) / (1.0f - 0.9f);
            if (t > 1.0f) {
                t = 1.0f;
            } else if (t < 0.0f) {
                t = 0.0f;
            }
            c = colour_lerp_us(0xFF0FFFFF, 0xFF0F0FFF, t);
            f = vec_distance_us(&st->camera.position, &tm.v);
            reticle_marker_add(st->player, o, c, &tm.v, 0x26, fabs_asm(0.9f - f / 150.0f * 0.65f), 0.0f, -1, 4,
                              90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            reticle_marker_add(st->player, o, 0x600FFF0F, 0, 0x21, 1.0f, 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
        if (g->ratchet == 0 || (u8)IsState_0052BDB8(g->ratchet, 0x31, &tm) || (Dec_0052BDB8(&g->ratchet->unk_19E6, &tm) ^ 0x14) == 0) {
            if (g->ratchet != 0 && g->ratchet->is_local != 0 &&
                ((u8)IsState_0052BDB8(g->ratchet, 0x31, &tm) || (Dec_0052BDB8(&g->ratchet->unk_19E6, &tm) ^ 0x14) == 0)) {
                vehicle_guber_event_new(g, g->ratchet->collector_uid, 4, -1);
            }
            vehicle_type2_release_driver(o);
            moby_set_state(o, 1, -1);
            if (st->slot != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(mp_sound_state_us + st->slot * 128);
                if (e->owner == o && e->state != 0) {
                    sound_stop_mp(st->slot);
                }
            }
            st->slot = -1;
        } else {
            vehicle_type2_camera_update_us(o, 1);
            vehicle_type2_animate(o);
            vehicle_type2_fire_us(o);
            vehicle_type2_seat_driver(o);
            g->position = o->position;
            g->rotation_z = o->rotation.z;
            g->unk_244 = st->unk_1E0;
            g->unk_2F8 |= 0x800;
        }
        break;
    case 6:
    case 7:
        break;
    }
    vehicle_spawn_smoke_us(g, o);
}
/* localdecomp:end func_L39_0052B850 */
