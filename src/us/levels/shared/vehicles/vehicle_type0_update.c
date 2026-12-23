#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00531FB0 (src/levels/shared/L39_00531FB0.c) */
/* localdecomp:start func_L39_00531968 */
#include "vu0.h"

typedef int u128_00531FB0 __attribute__((mode(TI)));

typedef struct {
    u8 *f0;
    u8 pad4[0x2C];
    f32 f30;
    s16 f34;
    u8 pad36[0x8];
    u8 f3E;
    u8 pad3F;
    f32 f40;
    u8 pad44[0x1E];
    u8 f62;
    u8 pad63[0x17D];
    u8 f1E0[0x390];
    u8 f570[0x40];
    u128_00531FB0 f5B0;
    u8 pad5C0[0x30];
    u128_00531FB0 f5F0;
    u8 pad600[0xD0];
    u8 *f6D0;
    u8 pad6D4[0x8];
    f32 f6DC;
    u8 pad6E0[0x35];
    u8 f715;
    u8 pad716[0xA];
    u8 *f720;
    f32 f724;
    f32 f728;
    s32 f72C;
    s32 f730;
    f32 f734;
    f32 f738;
    f32 f73C;
    u8 pad740[0x8];
    s32 f748;
    u8 pad74C[0x10];
    s32 f75C;
    u8 pad760[0x18];
    s32 f778[4];
    s32 f788;
    s32 f78C;
    s32 f790[4];
    u8 pad7A0[0x14];
    s32 f7B4[7];
} VehicleType0Vars;

extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_0024C05C, 4");
extern u8 *mp_moby_instances_us;
extern s32 current_level_mp_us;
extern f32 D_L39_0024AC40_00531968;
extern f32 vehicle_type0_max_health_map18_us;
extern u8 *mp_match_settings_ptr_us;
extern u8 vehicle_type0_handling_alt_maps_us[];
extern u8 vehicle_type0_handling_default_us[];
extern u8 mp_game_cameras_us[];

extern void func_003BD360(void *);
extern void func_L39_00619A68(void *, s32);
extern void position_snap_to_ground(void *, void *, f32);
extern void vehicle_type0_animate(void);
extern void vehicle_type0_passenger_turret(void);
extern void func_L39_0052CDE8(void);
extern void vehicle_type0_reset(void *);
extern void vehicle_type0_drive_us(void);
extern void vehicle_type0_drive_remote_us(void);
extern void func_L39_0052CF88(void);
extern void vehicle_class_register(s32, void *, void *, void *, void *, void *, void *, void *);
extern s32 vehicle_create(s32, void *, u32, s32, s32, f32);
extern void moby_align_to_ground(void *);
extern void joint_layer_hook(u8 *, s32, u8 *);
extern void moby_set_state(void *, s32, s32);
extern void camera_end_current(s32, s32);
extern f32 func_003893C8(f32, f32);
extern void func_00389018(void *, s32, f32);
extern f32 func_00389380(f32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void vehicle_type0_sound_update(void *);

void vehicle_type0_update(u8 *a0) {
    VehicleType0Vars *p = *(VehicleType0Vars **)(a0 + 0x68);
    u8 *q;
    s32 i;
    s32 n;
    s32 cnt;
    s32 m;
    f32 f;
    f32 v;
    f32 w;

    if (p->f62 == 1) {
        func_003BD360(a0);
        return;
    }
    q = p->f6D0;
    if (*mp_local_player_count_us >= 2) {
        a0[0x62] = 0x10;
    }
    switch (a0[0x20]) {
    case 0: {
        u8 *pos = a0 + 0x10;
        s32 *arr = p->f790;
        s32 *ids = p->f7B4;
        s32 j;

        u8 *ents = mp_moby_instances_us;
        s32 lvl;
        s32 h;
        s32 lvl2;

        for (i = 0; i < 7; i++) {
            if (ids[i] != -1) {
                u8 *e = ents + (ids[i] << 8);
                *(s32 *)(e + 0x98) = 0;
                *(u16 *)(e + 0x34) |= 0x41;
            }
        }
        lvl = current_level_mp_us;
        p->f0 = *(u8 **)(a0 + 0x68) + 0x30;
        *(u16 *)(a0 + 0x34) |= 0x5020;
        if (lvl == 0x12) {
            f32 t = vehicle_type0_max_health_map18_us;
            p->f30 = t;
            p->f34 = t;
        } else if (lvl == 0x14) {
            f32 t = 200.0f;
            p->f30 = t;
            p->f34 = t;
        } else {
            f32 t = D_L39_0024AC40_00531968;
            p->f30 = t;
            p->f34 = t;
        }
        p->f3E = 3;
        p->f40 = 0.95f;
        *(s16 *)(a0 + 0x32) = 0x1FF;
        a0[0x30] = 0xFF;
        a0[0xBE] &= 0xE7;
        func_L39_00619A68(a0, -1);
        position_snap_to_ground(a0, pos, 1.5f);
        vehicle_class_register(0, vehicle_type0_reset, vehicle_type0_drive_us, vehicle_type0_drive_remote_us, func_L39_0052CF88,
                          vehicle_type0_animate, vehicle_type0_passenger_turret, func_L39_0052CDE8);
        h = vehicle_create(0, a0, 0xFFFFFFFF, 0xE10, 0x8000000, 1.5f);
        p->f6D0 = (u8 *)h;
        *(s32 *)(a0 + 0x90) = h;
        p->f778[0] = -1;
        p->f778[1] = -1;
        p->f778[2] = -1;
        p->f778[3] = -1;
        p->f788 = 2;
        for (i = 3; i >= 0; i--) {
            arr[i] = 0;
        }
        p->f75C = 0;
        lvl2 = current_level_mp_us;
        p->f6DC = *(f32 *)(a0 + 0x18);
        if (lvl2 == 0x15CC || lvl2 == 0xBC2 || lvl2 == 0x18) {
            p->f715 = 0;
            p->f720 = vehicle_type0_handling_alt_maps_us;
        } else {
            p->f715 = 1;
            p->f720 = vehicle_type0_handling_default_us;
        }
        vehicle_type0_reset(a0);
        moby_align_to_ground(a0);
        *(u128_00531FB0 *)(p->f6D0 + 0x290) = *(u128_00531FB0 *)(a0 + 0x10);
        *(u128_00531FB0 *)(p->f6D0 + 0x2A0) = *(u128_00531FB0 *)(a0 + 0xF0);
        *(f32 *)(a0 + 0x2C) = *(f32 *)(*(u8 **)(a0 + 0x24) + 0x24) * 0.75f;
        for (j = 0; j < 17; j++) {
            if (((u8 *)p)[0x1E1 + j * 0x40] == 0) {
                joint_layer_hook(a0, j, (u8 *)p + 0x1E0 + j * 0x40);
            }
        }
        moby_set_state(a0, 1, -1);
        if (p->f748 != 0) {
            if (*(s8 *)(mp_match_settings_ptr_us + 0x188) == 0) {
                p->f748 = 0;
            }
            if (p->f748 != 0) {
                break;
            }
        }
        a0[0xBC] = 8;
        break;
    }
    case 1:
        if (*(s32 *)(q + 0x2DC) == 0) {
            n = p->f72C;
            if (n >= 0) {
                if (n != 0x63) {
                    camera_end_current(n, 0);
                }
                f = func_003893C8(p->f724, *(f32 *)(a0 + 0xF8));
                m = fabs_asm(f);
                p->f738 = f;
                p->f72C = -1;
                p->f730 = m;
                p->f734 = p->f728 / (f32)m;
                p->f73C = fabs_asm(f / (f32)m);
            }
        }
        cnt = p->f730;
        if (cnt >= 0) {
            p->f730 = cnt - 1;
            v = p->f728;
            if (v > 0.0f) {
                p->f728 = v - p->f734;
                if (p->f728 < 0.0f) {
                    p->f728 = 0.0f;
                }
            } else if (v < 0.0f) {
                p->f728 = v - p->f734;
                if (p->f728 > 0.0f) {
                    p->f728 = 0.0f;
                }
            }
            func_00389018(&p->f5B0, 1, p->f728);
            p->f5F0 = p->f5B0;
            p->f724 = func_00389380(*(f32 *)(a0 + 0xF8), p->f738);
            w = p->f738;
            if (w > 0.0f) {
                p->f738 = w - p->f73C;
                if (p->f738 < 0.0f) {
                    p->f738 = 0.0f;
                }
            } else if (w < 0.0f) {
                p->f738 = w + p->f73C;
                if (p->f738 > 0.0f) {
                    p->f738 = 0.0f;
                }
            }
            f = func_003893C8(p->f724, *(f32 *)(a0 + 0xF8));
            func_00389018(p->f570, 2, f);
        }
        break;
    }
    if (a0[0x31] != 0) {
        if (vec_distance_squared(mp_game_cameras_us, a0 + 0x10) < 484.0f) {
            moby_ground_probe(a0);
            a0[0x6F] = 0x14;
        }
    }
    vehicle_type0_sound_update(a0);
}
/* localdecomp:end func_L39_00531968 */
