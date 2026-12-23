#include "common.h"

/* localdecomp:start func_L39_00644D08 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00644D08;

typedef union Buf_00644D08 {
    u8 b[8];
    u32 w[2];
} Buf_00644D08;

typedef struct Glob_00644D08 {
    u8 pad0[0xA4];
    u8 bA4[4];
} Glob_00644D08;

extern Glob_00644D08 D_001A5810;
extern s32 D_L39_002410F8[] __attribute__((section(".sdata")));
extern u8 D_L39_004997E0[];

extern void func_0038CC88(void *, void *, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CED8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038D160(f32, f32);
extern void func_0038D2A0(void *);
extern void func_0038D308(void *, void *);
extern void func_0038D5B0(void *, void *);
extern void func_L01_004130C0(u8 *);
extern void func_L01_004130D0(u8 *);
extern void func_L39_00595C18(void *, void *, void *, void *, void *, s32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern f32 func_003C4138(f32 *, f32, f32);
extern s32 func_L39_005C42E8(s32, s32);
extern s32 func_L39_00639D90(void *);
extern void func_L39_006461B0(u8 *);
extern void func_L39_00646B98(void *);
extern void func_L39_00647150(u8 *, s32);

/* Decodes the protected 32-bit value whose one-byte handle is at handle: gathers eight bytes
   from the table and removes the XOR mask made from the handle's address. An empty handle gives
   0. */
static __inline__ u32 Dec_00644D08(u8 *handle) {
    Buf_00644D08 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Returns whether the protected value at handle equals value. */
static __inline__ s32 DecEq_00644D08(u8 *handle, s32 value) {
    return Dec_00644D08(handle) == value;
}

/* Returns whether the hero is in state 1 or 0x1D, or either flag at +0x24FE and +0x2500 is set. */
static __inline__ s32 Busy_00644D08(u8 *hero) {
    return DecEq_00644D08(hero + 0x19E4, 1) || DecEq_00644D08(hero + 0x19E4, 0x1D) ||
           hero[0x24FE] != 0 || hero[0x2500] != 0;
}

/* Runs the camera steering for the camera setting, aimed from a point at the hero's position
   plus 0.7 of the camera's vector at +0x1120. */
static __inline__ void Steer_00644D08(u8 *hero, s32 setting, f32 turn_scale) {
    V4_00644D08 point;

    func_0038CE20(&point, hero + 0x1120, 0.7f);
    vec_add_ab(&point, &point, hero + 0xA0);
    func_L39_00595C18(hero + 0x11A0, *(void **)(hero + 0x2534), hero + 0x1180, hero + 0x1170, &point, setting, turn_scale);
}

/* Multiplayer hero camera update. A local player applies and publishes the chosen camera setting
   and a remote one takes it from its net data; then, in lock-strafe or first person, it steers
   the camera matrix at +0x11A0 and places the hand item, and it enters or leaves that camera
   mode (+0x1310) from input. */
void func_L39_00644D08(u8 *hero) {
    s32 previous_mode;
    s32 button;
    s32 setting;
    f32 turn_scale;
    f32 pitch_degrees;
    f32 pitch_target;
    u8 busy;

    if (DecEq_00644D08(hero + 0x19E4, 0x31)) {
        return;
    }
    previous_mode = *(s32 *)(hero + 0x1310);
    if (hero[0x1A14] != 0) {
        if (DecEq_00644D08(hero + 0x19E4, 0x76)) {
            if (D_001A5810.bA4[*(s32 *)(hero + 0x2544)] != 0) {
                D_001A5810.bA4[*(s32 *)(hero + 0x2544)] = 0;
                func_L39_00647150(hero, 0);
                if (*(u8 **)(hero + 0x2558) != 0) {
                    *(u16 *)(*(u8 **)(*(u8 **)(hero + 0x2558) + 4) + 0x86) = 0;
                }
            }
        } else {
            if (D_L39_002410F8[*(s32 *)(hero + 0x2544)] != D_001A5810.bA4[*(s32 *)(hero + 0x2544)] &&
                !DecEq_00644D08(hero + 0x19E6, 0x14) && !DecEq_00644D08(hero + 0x19E4, 0x7A) &&
                !DecEq_00644D08(hero + 0x19E4, 1) && !DecEq_00644D08(hero + 0x19E4, 0x1D)) {
                D_001A5810.bA4[*(s32 *)(hero + 0x2544)] = D_L39_002410F8[*(s32 *)(hero + 0x2544)];
                func_L39_00647150(hero, D_L39_002410F8[*(s32 *)(hero + 0x2544)]);
                if (*(u8 **)(hero + 0x2558) != 0) {
                    *(u16 *)(*(u8 **)(*(u8 **)(hero + 0x2558) + 4) + 0x86) =
                        D_L39_002410F8[*(s32 *)(hero + 0x2544)];
                }
            }
        }
    } else {
        if (D_001A5810.bA4[*(s32 *)(hero + 0x2544)] != *(u16 *)(*(u8 **)(*(u8 **)(hero + 0x2558) + 4) + 0x86)) {
            D_L39_002410F8[*(s32 *)(hero + 0x2544)] = *(u16 *)(*(u8 **)(*(u8 **)(hero + 0x2558) + 4) + 0x86);
            D_001A5810.bA4[*(s32 *)(hero + 0x2544)] = D_L39_002410F8[*(s32 *)(hero + 0x2544)];
            func_L39_00647150(hero, D_L39_002410F8[*(s32 *)(hero + 0x2544)]);
        }
    }
    *(u16 *)(hero + 0x1280) &= 0xFFF7;
    if (*(s32 *)(hero + 0x1310) != 0) {
        button = *(u32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) & func_L39_005C42E8(4, *(s32 *)(hero + 0x2544));
        if (button != 0 && *(s32 *)(hero + 0x1310) == 1 && (busy = Busy_00644D08(hero)) != 0) {
            func_L39_00647150(hero, 2);
            *(u16 *)(hero + 0x1280) |= 8;
        } else if (button == 0 && *(s32 *)(hero + 0x1310) == 2 &&
                   D_001A5810.bA4[*(s32 *)(hero + 0x2544)] == 1) {
            func_L39_00647150(hero, 1);
        }
    }
    if (hero[0x1A14] != 0) {
        V4_00644D08 mtx[4];

        func_0038CC88(hero + 0x1100, hero + 0x20, 0x30);
        *(V4_00644D08 *)(hero + 0x1120) = *(V4_00644D08 *)(*(u8 **)(hero + 0x2530) + 0x80);
        func_0038CF68(hero + 0x1120, hero + 0x1120, 1.0f);
        func_0038CE90(hero + 0x1110, hero + 0x1100, hero + 0x1120);
        func_0038CF68(hero + 0x1110, hero + 0x1110, 1.0f);
        func_0038CE90(hero + 0x1100, hero + 0x1120, hero + 0x1110);
        func_0038CF68(hero + 0x1100, hero + 0x1100, 1.0f);
        func_0038D2A0(mtx);
        func_0038D5B0(mtx, hero + 0x1100);
        func_0038CC88(hero + 0x1130, mtx, 0x30);
    }
    if (*(s32 *)(hero + 0x1310) != 0) {
        if (hero[0x1A14] != 0) {
            turn_scale = 1.0f;
            if (DecEq_00644D08(hero + 0x19E6, 0x14)) {
                turn_scale = 2.5f;
            }
            *(u16 *)(hero + 0x1282) = *(u16 *)(hero + 0x2548);
            if (*(f32 *)(hero + 0x48) > 0.99999f || DecEq_00644D08(hero + 0x19E4, 0x2B) ||
                DecEq_00644D08(hero + 0x19E4, 0x2C)) {
                func_L01_004130D0(hero + 0x11A0);
            } else {
                func_L01_004130C0(hero + 0x11A0);
            }
            setting = D_L39_002410F8[*(s32 *)(hero + 0x2544)];
            if (setting == 0) {
                busy = Busy_00644D08(hero);
                if (busy) {
                    *(u16 *)(hero + 0x1280) |= 8;
                }
            }
            if (DecEq_00644D08(hero + 0x19E6, 3) || DecEq_00644D08(hero + 0x19E6, 0x14) ||
                DecEq_00644D08(hero + 0x19E4, 0x7A)) {
                pitch_degrees = 45.0f;
                if (DecEq_00644D08(hero + 0x19E6, 0x14) || DecEq_00644D08(hero + 0x19E4, 0x7A)) {
                    pitch_degrees = -10.0f;
                }
                pitch_target = -(pitch_degrees * 0.017453292f);
                if (*(f32 *)(hero + 0x1258) != pitch_target) {
                    func_003C4138((f32 *)(hero + 0x1258), pitch_target, 0.041887905f);
                }
            } else {
                if (*(f32 *)(hero + 0x1258) != -1.2217305f) {
                    func_003C4138((f32 *)(hero + 0x1258), -1.2217305f, 0.041887905f);
                }
            }
            Steer_00644D08(hero, setting, turn_scale);
            func_L39_00646B98(hero);
        } else {
            func_L39_00646B98(hero);
            func_0038CC88(hero + 0x11A0, hero + 0x23C0, 0x30);
            *(f32 *)(hero + 0x1200) = *(f32 *)(hero + 0x23B4);
            *(f32 *)(hero + 0x11E0) = *(f32 *)(hero + 0x23B8);
            func_00382760(hero + 0x1290, 1.0f, *(f32 *)(hero + 0x23B8), -*(f32 *)(hero + 0x23B4));
            if (*(f32 *)(hero + 0x48) > 0.99999f || DecEq_00644D08(hero + 0x19E4, 0x2B) ||
                DecEq_00644D08(hero + 0x19E4, 0x2C)) {
                *(u16 *)(hero + 0x1280) |= 2;
            } else {
                *(u16 *)(hero + 0x1280) &= 0xFFFD;
            }
            if (*(s32 *)(hero + 0x1288) != 0 && !(*(u16 *)(hero + 0x1280) & 2)) {
                V4_00644D08 tmp;

                func_0038D000(&tmp, hero + 0x1290, *(void **)(hero + 0x128C));
                *(f32 *)(hero + 0x11E0) = func_0038D160(tmp.x, tmp.y);
                *(f32 *)(hero + 0x1200) = -func_0038D160(func_0038CED8(&tmp), tmp.z);
            }
            func_0038CF68(hero + 0x12B0, hero + 0x11A0, *(f32 *)(hero + 0x12C0));
            vec_add_ab(hero + 0x12B0, hero + 0x12B0, hero + 0x1180);
        }
        if (D_001A5810.bA4[*(s32 *)(hero + 0x2544)] == 0) {
            *(s16 *)(hero + 0x3E4) = 0;
        } else if (*(s32 *)(hero + 0x1310) == 2) {
            *(s16 *)(hero + 0x3E4) = 2;
        } else if (*(s32 *)(hero + 0x478) == 10) {
            *(s16 *)(hero + 0x3E4) = 0;
        } else {
            *(s16 *)(hero + 0x3E4) = 2;
        }
    } else {
        *(f32 *)(hero + 0x1200) = *(f32 *)(hero + 0x23B4);
        *(f32 *)(hero + 0x11E0) = *(f32 *)(hero + 0x23B8);
        func_0038D308(hero + 0x11A0, hero + 0x23B0);
        *(V4_00644D08 *)(hero + 0x1290) = *(V4_00644D08 *)(hero + 0x11A0);
        func_0038CF68(hero + 0x11D0, hero + 0x40, *(f32 *)(hero + 0x132C));
        vec_add_ab(hero + 0x11D0, hero + 0x11D0, hero + 0xA0);
        if (D_001A5810.bA4[*(s32 *)(hero + 0x2544)] == 1) {
            V4_00644D08 tmp;

            func_0038CF68(&tmp, hero + 0x1260, *(f32 *)(hero + 0x12C4));
            func_0038D000(&tmp, &tmp, hero + 0x11A0);
            vec_add_ab(hero + 0x11D0, hero + 0x11D0, &tmp);
        }
    }
    if (func_L39_00639D90(hero) != 0 ||
        ((busy = Busy_00644D08(hero)) != 0 &&
         ((hero[0x1A0A] != 0 && hero[0x1A14] != 0) || (hero[0x1A14] == 0 && *(s32 *)(hero + 0x2F0) >= 9)))) {
        if (*(s32 *)(hero + 0x1310) == 0) {
            *(s32 *)(hero + 0x1310) = D_001A5810.bA4[*(s32 *)(hero + 0x2544)] != 0 ? D_001A5810.bA4[*(s32 *)(hero + 0x2544)] : 2;
            *(s32 *)(hero + 0x1308) = 0;
            *(s32 *)(hero + 0x130C) = 0;
            *(s32 *)(hero + 0x131C) = 0;
        }
    } else if ((busy = Busy_00644D08(hero)) == 0 && *(s32 *)(hero + 0x1310) != 0) {
        *(s32 *)(hero + 0x1310) = D_001A5810.bA4[*(s32 *)(hero + 0x2544)];
        if (!DecEq_00644D08(hero + 0x19E4, 0x90)) {
            *(u16 *)(*(u8 **)(hero + 0x424) + 0x34) &= 0xFFFE;
            hero[0x1A0A] = 0;
        }
    }
    if (previous_mode == 2 && hero[0x1A14] != 0) {
        func_L39_006461B0(hero);
    }
}
/* localdecomp:end func_L39_00644D08 */

/* localdecomp:start func_L39_006461B0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_006461B0;

extern s32 D_001A5CDC __attribute__((section(".data")));
extern const f32 D_001DAA30_sda;
extern f32 D_L39_00246144;
extern s32 D_L39_0024112C;
extern u8 D_L39_0049C8D0[];
extern u8 D_L39_0025F760[];

extern void func_L39_006468F0(u8 *a, u8 *b);
extern s32 func_L39_00639D90(void *);
extern void func_003C7C38(void *);
extern void func_0038D570(void *, void *);
extern void func_0038D590(void *, void *);
extern f32 func_003C4138(f32 *, f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern void func_0038D028(void *, void *, void *);
extern void func_0038D328(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_003C48A8(void *, void *);
extern void func_003C3FC0(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_0038CF00(void *, void *);
extern void func_003C41A0(f32 *, f32 *, f32, f32, f32, f32);
extern void func_0038CE90(void *, void *, void *);

/* Places the item moby of slot 0 in front of the first-person camera from the weapon's offsets,
   with a small bob, and pulls it back when a ray finds something in the way. Also saves the
   camera and item transforms; in other camera modes it only updates the moby. */
void func_L39_006461B0(u8 *hero) {
    u8 *item = *(u8 **)(hero + 0x450);
    s32 held_item;
    s32 posing;
    u8 *weapon_offsets;
    f32 drop;
    f32 bob_rate;
    V4_006461B0 camera_matrix[4];
    V4_006461B0 rot[4];
    V4_006461B0 pos;
    V4_006461B0 tip_start;
    V4_006461B0 tip_end;

    if (item == 0) {
        return;
    }
    if (*(s16 *)(item + 0xAA) == 0x18AB) {
        func_L39_006468F0(hero, item);
        return;
    }
    held_item = -1;
    if (*(s32 *)(hero + 0x474) == 2) {
        held_item = *(s32 *)(hero + 0x478);
    }
    if (held_item == 6 || held_item == 12) {
        posing = 1;
    } else {
        posing = 0;
    }
    if (posing) {
        *(u16 *)(item + 0x34) |= 1;
        item[0x31] = 0;
        if (*(void (**)(void *))(item + 0x64)) {
            (*(void (**)(void *))(item + 0x64))(item);
        }
        func_003C7C38(item);
        return;
    }
    if (*(s32 *)(hero + 0x1310) != 2) {
        if (*(void (**)(void *))(item + 0x64)) {
            (*(void (**)(void *))(item + 0x64))(item);
        }
        func_003C7C38(item);
        return;
    }
    weapon_offsets = D_L39_0049C8D0 + *(s32 *)(hero + 0x478) * 128;
    drop = 0.15f;
    if (D_001A5CDC == 2) {
        drop = 0.1f;
    }
    func_0038D570(camera_matrix, hero + 0x11A0);
    camera_matrix[3] = *(V4_006461B0 *)(hero + 0x11D0);
    camera_matrix[3].w = 1.0f;
    pos = *(V4_006461B0 *)weapon_offsets;
    pos.x += *(f32 *)(hero + 0x1318);
    pos.z -= drop;
    pos.y += 0.05f;
    bob_rate = (0.02f < *(f32 *)(hero + 0x1A4) ? D_L39_00246144 : D_001DAA30_sda) * 0.017453292f * 0.020000001f;
    func_003C4138((f32 *)(hero + 0x1324), bob_rate, 0.010053097f);
    *(f32 *)(hero + 0x1320) = func_0038DAB8(*(f32 *)(hero + 0x1320), *(f32 *)(hero + 0x1324));
    pos.z += func_0038D0B0(*(f32 *)(hero + 0x1320)) * 0.02f;
    func_0038D028(item + 0x10, &pos, camera_matrix);
    if (func_L39_00639D90(hero) == 0) {
        vec_add_ab(item + 0x10, item + 0x10, hero + 0x180);
    }
    func_0038D328(rot, weapon_offsets + 0x10);
    func_0038D5F0(item + 0xC0, camera_matrix, rot);
    func_003C48A8(item + 0xC0, item + 0xF0);
    func_003C3FC0(hero + 0x1160, item + 0xF0);
    *(f32 *)(item + 0xCC) = *(f32 *)(item + 0xDC) = *(f32 *)(item + 0xEC) = 0.0f;
    if (hero[0x1A0B]) {
        item[0x31] = 0;
        *(u16 *)(item + 0x34) |= 1;
    } else {
        item[0x31] = 1;
        *(u16 *)(item + 0x34) &= 0xFFFE;
    }
    func_003C7C38(item);
    if (((u8)D_L39_0024112C ^ 1) & 1) {
        f32 s = 0.0009765625f;
        f32 reach = *(f32 *)(item + 0xC) * s;

        func_0038CE20(&tip_start, item, s);
        func_0038CF68(&tip_end, item + 0xD0, reach * -1.2f);
        vec_add_ab(&tip_end, &tip_end, &tip_start);
        if (func_003D3CB0(*(void **)(hero + 0x2530), &tip_end, 0, *(void **)(hero + 0x2524), 0)) {
            *(f32 *)(hero + 0x131C) = *(f32 *)(hero + 0x1318) - reach + func_0038CF00(D_L39_0025F760, &tip_start);
            if (*(f32 *)(hero + 0x131C) > 0.0f) {
                *(f32 *)(hero + 0x131C) = 0.0f;
            } else if (*(f32 *)(hero + 0x131C) < -1.5f) {
                *(f32 *)(hero + 0x131C) = -1.5f;
            }
        } else {
            *(f32 *)(hero + 0x131C) = 0.0f;
        }
    }
    func_003C41A0((f32 *)(hero + 0x1318), (f32 *)(hero + 0x1314), *(f32 *)(hero + 0x131C), 0.006f, 0.006f, 0.10000001f);
    if (*(s32 *)(hero + 0x1310) == 2) {
        func_0038D590(hero + 0x380, camera_matrix);
        *(V4_006461B0 *)(hero + 0x3B0) = camera_matrix[0];
        *(V4_006461B0 *)(hero + 0x3C0) = *(V4_006461B0 *)(*(u8 **)(hero + 0x2530) + 0x10);
    } else {
        vu0_q qu;

        vec_sub_ba(hero + 0x380, hero + 0x12B0, hero + 0x1180);
        __asm__("vmr32.xyzw %0, $vf0" : "=j"(qu));
        __asm__("sqc2 %1, %0" : "=m"(tip_start) : "j"(qu));
        func_0038CF68(hero + 0x380, hero + 0x380, 1.0f);
        func_0038CE90(hero + 0x390, hero + 0x380, &tip_start);
        func_0038CF68(hero + 0x390, hero + 0x390, 1.0f);
        func_0038CE90(hero + 0x3A0, hero + 0x390, hero + 0x380);
        func_003C48A8(hero + 0x380, hero + 0x3C0);
        *(V4_006461B0 *)(hero + 0x3B0) = *(V4_006461B0 *)(hero + 0x380);
    }
    if (*(void (**)(void *))(item + 0x64)) {
        (*(void (**)(void *))(item + 0x64))(item);
    }
    func_0038D570(hero + 0x1340, item + 0xC0);
    *(V4_006461B0 *)(hero + 0x1370) = *(V4_006461B0 *)(item + 0x10);
}
/* localdecomp:end func_L39_006461B0 */

/* localdecomp:start func_L39_00646660 */
#include "vu0.h"

extern s32 *D_001D5A10_sda;
extern void func_L39_006468F0(u8 *a, u8 *b);
extern void func_0038D590(void *, void *);
extern void func_0038D278(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_003C7DD8(void *);

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00646660;

/* Puts the item moby of slot 0 back on a saved transform: the first-person one (+0x1340) when
   first_person is set, else the third-person one (+0x1380), there also following the hero's
   squash scale. The wrench (class 0x18AB, probably) is only shown or updated instead. */
void func_L39_00646660(u8 *hero, s32 first_person) {
    u8 *item = *(u8 **)(hero + 0x450);
    u8 *saved;
    s32 held_item;
    s32 posing;

    if (item == 0) {
        return;
    }
    held_item = -1;
    if (*(s32 *)(hero + 0x474) == 2) {
        held_item = *(s32 *)(hero + 0x478);
    }
    if (held_item == 6 || held_item == 12) {
        posing = 1;
    } else {
        posing = 0;
    }
    if (posing) {
        return;
    }
    if (*(s16 *)(item + 0xAA) == 0x18AB) {
        if (first_person) {
            func_L39_006468F0(hero, item);
            if (item[0x42] == item[0x43] && item[0x42] == 6) {
                return;
            }
            if (*D_001D5A10_sda < 2) {
                *(f32 *)(item + 0x18) += 0.6f;
            } else {
                *(f32 *)(item + 0x18) += 0.2f;
            }
        } else {
            item[0x31] = 1;
            *(u16 *)(item + 0x34) &= 0xFFFE;
        }
        return;
    }
    saved = first_person ? hero + 0x1340 : hero + 0x1380;
    func_0038D590(item + 0xC0, saved);
    *(V4_00646660 *)(item + 0x10) = *(V4_00646660 *)(saved + 0x30);
    if (*(s16 *)(hero + 0x2488) != 0 && first_person == 0) {
        V4_00646660 rot[3];
        V4_00646660 scale;
        V4_00646660 mtx[3];
        V4_00646660 rel;

        func_0038D278(rot);
        scale = *(V4_00646660 *)(hero + 0xF0);
        if (scale.x < 0.0f) {
            scale.x = 0.0f;
        }
        if (scale.y < 0.0f) {
            scale.y = 0.0f;
        }
        if (scale.z < 0.0f) {
            scale.z = 0.0f;
        }
        func_0038CF68(&rot[0], &rot[0], scale.x);
        func_0038CF68(&rot[1], &rot[1], scale.y);
        func_0038CF68(&rot[2], &rot[2], scale.z);
        func_0038D5F0(mtx, rot, hero + 0x60);
        func_0038D5F0(mtx, hero + 0x20, mtx);
        func_0038D5F0(item + 0xC0, mtx, item + 0xC0);
        vec_sub_ba(&rel, item + 0x10, hero + 0xA0);
        func_0038D000(&rel, &rel, mtx);
        vec_add_ab(item + 0x10, &rel, hero + 0xA0);
        if (*(f32 *)(hero + 0xF0) < 0.1f) {
            *(u16 *)(item + 0x34) |= 0x41;
        }
    }
    func_003C7DD8(item);
    if ((u32)((*(u8 **)(hero + 0x2524))[0x42] - 0x40) < 2) {
        *(f32 *)(item + 0xC) += 1800.0f;
    }
}
/* localdecomp:end func_L39_00646660 */
