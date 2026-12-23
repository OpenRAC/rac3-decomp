#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L39_00644D08. */
/* localdecomp:start func_L39_006424D8 */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00644D08;

typedef union Buf_00644D08 {
    u8 b[8];
    u32 w[2];
} Buf_00644D08;

typedef struct MpPlayerCameraSettings {
    u8 pad0[0xA4];
    u8 bA4[4];
} MpPlayerCameraSettings;

extern MpPlayerCameraSettings mp_player_settings_us;
extern s32 camera_requested_mode_us[] __attribute__((section(".sdata")));
extern u8 hero_value_decode_table_us[];

extern void func_00388550(void *, void *, s32);
extern void func_003886E8(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern f32 func_003887A0(void *);
extern void func_00388830(void *, void *, f32);
extern void func_003888C8(void *, void *, void *);
extern f32 func_00388A28(f32, f32);
extern void func_00388B68(void *);
extern void func_00388BD0(void *, void *);
extern void func_00388E78(void *, void *);
extern void fps_cam_frame_matrix_on(u8 *);
extern void fps_cam_frame_matrix_off(u8 *);
extern void fps_cam_update_mp(void *, void *, void *, void *, void *, s32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern s32 hero_pad_button_for_mp_us(s32, s32);
extern s32 hero_camera_option_active_mp_us(void *);
extern void func_L39_00643980(u8 *);
extern void hero_eye_update_mp_us(void *);
extern void hero_camera_set_mp_us(u8 *, s32);

static __inline__ u32 Dec_00644D08(u8 *q) {
    Buf_00644D08 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

static __inline__ s32 DecEq_00644D08(u8 *q, s32 v) {
    return Dec_00644D08(q) == v;
}

static __inline__ s32 Busy_00644D08(u8 *a) {
    return DecEq_00644D08(a + 0x19E4, 1) || DecEq_00644D08(a + 0x19E4, 0x1D) ||
           a[0x24FE] != 0 || a[0x2500] != 0;
}

static __inline__ void Steer_00644D08(u8 *a, s32 v, f32 scale) {
    V4_00644D08 tmp;

    func_003886E8(&tmp, a + 0x1120, 0.7f);
    vec_add_ab(&tmp, &tmp, a + 0xA0);
    fps_cam_update_mp(a + 0x11A0, *(void **)(a + 0x2534), a + 0x1180, a + 0x1170, &tmp, v, scale);
}

void func_L39_006424D8(u8 *a) {
    s32 old;
    s32 c;
    s32 v;
    f32 scale;
    f32 ang;
    f32 t;
    u8 busy;

    if (DecEq_00644D08(a + 0x19E4, 0x31)) {
        return;
    }
    old = *(s32 *)(a + 0x1310);
    if (a[0x1A14] != 0) {
        if (DecEq_00644D08(a + 0x19E4, 0x76)) {
            if (mp_player_settings_us.bA4[*(s32 *)(a + 0x2544)] != 0) {
                mp_player_settings_us.bA4[*(s32 *)(a + 0x2544)] = 0;
                hero_camera_set_mp_us(a, 0);
                if (*(u8 **)(a + 0x2558) != 0) {
                    *(u16 *)(*(u8 **)(*(u8 **)(a + 0x2558) + 4) + 0x86) = 0;
                }
            }
        } else {
            if (camera_requested_mode_us[*(s32 *)(a + 0x2544)] != mp_player_settings_us.bA4[*(s32 *)(a + 0x2544)] &&
                !DecEq_00644D08(a + 0x19E6, 0x14) && !DecEq_00644D08(a + 0x19E4, 0x7A) &&
                !DecEq_00644D08(a + 0x19E4, 1) && !DecEq_00644D08(a + 0x19E4, 0x1D)) {
                mp_player_settings_us.bA4[*(s32 *)(a + 0x2544)] = camera_requested_mode_us[*(s32 *)(a + 0x2544)];
                hero_camera_set_mp_us(a, camera_requested_mode_us[*(s32 *)(a + 0x2544)]);
                if (*(u8 **)(a + 0x2558) != 0) {
                    *(u16 *)(*(u8 **)(*(u8 **)(a + 0x2558) + 4) + 0x86) =
                        camera_requested_mode_us[*(s32 *)(a + 0x2544)];
                }
            }
        }
    } else {
        if (mp_player_settings_us.bA4[*(s32 *)(a + 0x2544)] != *(u16 *)(*(u8 **)(*(u8 **)(a + 0x2558) + 4) + 0x86)) {
            camera_requested_mode_us[*(s32 *)(a + 0x2544)] = *(u16 *)(*(u8 **)(*(u8 **)(a + 0x2558) + 4) + 0x86);
            mp_player_settings_us.bA4[*(s32 *)(a + 0x2544)] = camera_requested_mode_us[*(s32 *)(a + 0x2544)];
            hero_camera_set_mp_us(a, camera_requested_mode_us[*(s32 *)(a + 0x2544)]);
        }
    }
    *(u16 *)(a + 0x1280) &= 0xFFF7;
    if (*(s32 *)(a + 0x1310) != 0) {
        c = *(u32 *)(*(u8 **)(a + 0x2534) + 0x1A0) & hero_pad_button_for_mp_us(4, *(s32 *)(a + 0x2544));
        if (c != 0 && *(s32 *)(a + 0x1310) == 1 && (busy = Busy_00644D08(a)) != 0) {
            hero_camera_set_mp_us(a, 2);
            *(u16 *)(a + 0x1280) |= 8;
        } else if (c == 0 && *(s32 *)(a + 0x1310) == 2 &&
                   mp_player_settings_us.bA4[*(s32 *)(a + 0x2544)] == 1) {
            hero_camera_set_mp_us(a, 1);
        }
    }
    if (a[0x1A14] != 0) {
        V4_00644D08 mtx[4];

        func_00388550(a + 0x1100, a + 0x20, 0x30);
        *(V4_00644D08 *)(a + 0x1120) = *(V4_00644D08 *)(*(u8 **)(a + 0x2530) + 0x80);
        func_00388830(a + 0x1120, a + 0x1120, 1.0f);
        func_00388758(a + 0x1110, a + 0x1100, a + 0x1120);
        func_00388830(a + 0x1110, a + 0x1110, 1.0f);
        func_00388758(a + 0x1100, a + 0x1120, a + 0x1110);
        func_00388830(a + 0x1100, a + 0x1100, 1.0f);
        func_00388B68(mtx);
        func_00388E78(mtx, a + 0x1100);
        func_00388550(a + 0x1130, mtx, 0x30);
    }
    if (*(s32 *)(a + 0x1310) != 0) {
        if (a[0x1A14] != 0) {
            scale = 1.0f;
            if (DecEq_00644D08(a + 0x19E6, 0x14)) {
                scale = 2.5f;
            }
            *(u16 *)(a + 0x1282) = *(u16 *)(a + 0x2548);
            if (*(f32 *)(a + 0x48) > 0.99999f || DecEq_00644D08(a + 0x19E4, 0x2B) ||
                DecEq_00644D08(a + 0x19E4, 0x2C)) {
                fps_cam_frame_matrix_off(a + 0x11A0);
            } else {
                fps_cam_frame_matrix_on(a + 0x11A0);
            }
            v = camera_requested_mode_us[*(s32 *)(a + 0x2544)];
            if (v == 0) {
                busy = Busy_00644D08(a);
                if (busy) {
                    *(u16 *)(a + 0x1280) |= 8;
                }
            }
            if (DecEq_00644D08(a + 0x19E6, 3) || DecEq_00644D08(a + 0x19E6, 0x14) ||
                DecEq_00644D08(a + 0x19E4, 0x7A)) {
                ang = 45.0f;
                if (DecEq_00644D08(a + 0x19E6, 0x14) || DecEq_00644D08(a + 0x19E4, 0x7A)) {
                    ang = -10.0f;
                }
                t = -(ang * 0.017453292f);
                if (*(f32 *)(a + 0x1258) != t) {
                    func_003BEBF8((f32 *)(a + 0x1258), t, 0.0349065885f);
                }
            } else {
                if (*(f32 *)(a + 0x1258) != -1.2217305f) {
                    func_003BEBF8((f32 *)(a + 0x1258), -1.2217305f, 0.0349065885f);
                }
            }
            Steer_00644D08(a, v, scale);
            hero_eye_update_mp_us(a);
        } else {
            hero_eye_update_mp_us(a);
            func_00388550(a + 0x11A0, a + 0x23C0, 0x30);
            *(f32 *)(a + 0x1200) = *(f32 *)(a + 0x23B4);
            *(f32 *)(a + 0x11E0) = *(f32 *)(a + 0x23B8);
            func_0037E4B8(a + 0x1290, 1.0f, *(f32 *)(a + 0x23B8), -*(f32 *)(a + 0x23B4));
            if (*(f32 *)(a + 0x48) > 0.99999f || DecEq_00644D08(a + 0x19E4, 0x2B) ||
                DecEq_00644D08(a + 0x19E4, 0x2C)) {
                *(u16 *)(a + 0x1280) |= 2;
            } else {
                *(u16 *)(a + 0x1280) &= 0xFFFD;
            }
            if (*(s32 *)(a + 0x1288) != 0 && !(*(u16 *)(a + 0x1280) & 2)) {
                V4_00644D08 tmp;

                func_003888C8(&tmp, a + 0x1290, *(void **)(a + 0x128C));
                *(f32 *)(a + 0x11E0) = func_00388A28(tmp.x, tmp.y);
                *(f32 *)(a + 0x1200) = -func_00388A28(func_003887A0(&tmp), tmp.z);
            }
            func_00388830(a + 0x12B0, a + 0x11A0, *(f32 *)(a + 0x12C0));
            vec_add_ab(a + 0x12B0, a + 0x12B0, a + 0x1180);
        }
        if (mp_player_settings_us.bA4[*(s32 *)(a + 0x2544)] == 0) {
            *(s16 *)(a + 0x3E4) = 0;
        } else if (*(s32 *)(a + 0x1310) == 2) {
            *(s16 *)(a + 0x3E4) = 2;
        } else if (*(s32 *)(a + 0x478) == 10) {
            *(s16 *)(a + 0x3E4) = 0;
        } else {
            *(s16 *)(a + 0x3E4) = 2;
        }
    } else {
        *(f32 *)(a + 0x1200) = *(f32 *)(a + 0x23B4);
        *(f32 *)(a + 0x11E0) = *(f32 *)(a + 0x23B8);
        func_00388BD0(a + 0x11A0, a + 0x23B0);
        *(V4_00644D08 *)(a + 0x1290) = *(V4_00644D08 *)(a + 0x11A0);
        func_00388830(a + 0x11D0, a + 0x40, *(f32 *)(a + 0x132C));
        vec_add_ab(a + 0x11D0, a + 0x11D0, a + 0xA0);
        if (mp_player_settings_us.bA4[*(s32 *)(a + 0x2544)] == 1) {
            V4_00644D08 tmp;

            func_00388830(&tmp, a + 0x1260, *(f32 *)(a + 0x12C4));
            func_003888C8(&tmp, &tmp, a + 0x11A0);
            vec_add_ab(a + 0x11D0, a + 0x11D0, &tmp);
        }
    }
    if (hero_camera_option_active_mp_us(a) != 0 ||
        ((busy = Busy_00644D08(a)) != 0 &&
         ((a[0x1A0A] != 0 && a[0x1A14] != 0) || (a[0x1A14] == 0 && *(s32 *)(a + 0x2F0) >= 11)))) {
        if (*(s32 *)(a + 0x1310) == 0) {
            *(s32 *)(a + 0x1310) = mp_player_settings_us.bA4[*(s32 *)(a + 0x2544)] != 0 ? mp_player_settings_us.bA4[*(s32 *)(a + 0x2544)] : 2;
            *(s32 *)(a + 0x1308) = 0;
            *(s32 *)(a + 0x130C) = 0;
            *(s32 *)(a + 0x131C) = 0;
        }
    } else if ((busy = Busy_00644D08(a)) == 0 && *(s32 *)(a + 0x1310) != 0) {
        *(s32 *)(a + 0x1310) = mp_player_settings_us.bA4[*(s32 *)(a + 0x2544)];
        if (!DecEq_00644D08(a + 0x19E4, 0x90)) {
            *(u16 *)(*(u8 **)(a + 0x424) + 0x34) &= 0xFFFE;
            a[0x1A0A] = 0;
        }
    }
    if (old == 2 && a[0x1A14] != 0) {
        func_L39_00643980(a);
    }
}
/* localdecomp:end func_L39_006424D8 */
