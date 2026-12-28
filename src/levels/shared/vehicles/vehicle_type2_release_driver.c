#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/vehicles_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_0052CB90 */

typedef struct VehicleType2ReleasedHero {
    u8 padA0_[0xA0];
    u8 seat_pos[0x10];
    u8 seat_rot[0x10];
    u8 pad0C0[0x19E4 - 0xC0];
    u8 unk_19E4;
    u8 pad19E5;
    u8 unk_19E6;
} VehicleType2ReleasedHero;

typedef struct VehicleType2ReleasePvars {
    u8 pad0[0xC0];
    VehicleType2ReleasedHero *driver;
    u8 padC4[0x1F0 - 0xC4];
    s32 unk_1F0;
    u8 pad1F4[8];
    s32 unk_1FC;
} VehicleType2ReleasePvars;


extern u8 hero_value_decode_table[];
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern void camera_end_current(s32, s32);
extern void hero_place_mp(void *, void *, void *, s32, s32, s32, s32);

/* Releases the driver from the vehicle: ends the zoomed field of view and the vehicle camera
   and, unless the driver's scrambled field at 0x19E6 decodes to 0x14, puts the driver back into
   the world at the seat position. */
void vehicle_type2_release_driver(struct Moby *moby) {
    VehicleType2ReleasePvars *pvars = *(struct VehicleType2ReleasePvars **)&moby->pvar;

    if (pvars->unk_1F0 != 0) {
        pvars->unk_1F0 = 0;
        camera_fov_set(pvars->unk_1FC, 0, 0, DEG_TO_RAD(63.6f), 0.005f, 0.2f, 0.0f);
    }
    camera_end_current(pvars->unk_1FC, 0);
    if (pvars->driver != 0) {
        u32 driver_state;
        {
            VehicleType2ReleaseDriverScrambledValueBuffer decode_buf;
            u32 a;
            u32 b;
            s32 n;
            s32 k;
            s32 m;
            s32 i;
            u8 *d;
            u8 *field = &pvars->driver->unk_19E6;

            if (*field == 0) {
                driver_state = 0;
            } else {
                n = *field;
                k = ((u32)field - n) & 7;
                m = n + 1;
                d = decode_buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                }
                a = decode_buf.w[0] ^ (u32)field;
                b = decode_buf.w[1] ^ a;
                decode_buf.w[0] = a;
                decode_buf.w[1] = b;
                driver_state = b;
            }
        }
        if ((driver_state ^ 0x14) == 0) {
            pvars->driver = 0;
        } else {
            VehicleType2ReleasedHero *driver = pvars->driver;
            u8 *seat_pos = driver->seat_pos;
            u8 *seat_rot = driver->seat_rot;
            u32 ratchet_state;
            {
                VehicleType2ReleaseDriverScrambledValueBuffer decode_buf;
                u32 a;
                u32 b;
                s32 n;
                s32 k;
                s32 m;
                s32 i;
                u8 *d;
                u8 *field = &driver->unk_19E4;

                if (*field == 0) {
                    ratchet_state = 0;
                } else {
                    n = *field;
                    k = ((u32)field - n) & 7;
                    m = n + 1;
                    d = decode_buf.b;
                    for (i = 0; i < 40; i += 5) {
                        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
                    }
                    a = decode_buf.w[0] ^ (u32)field;
                    b = decode_buf.w[1] ^ a;
                    decode_buf.w[0] = a;
                    decode_buf.w[1] = b;
                    ratchet_state = b;
                }
            }
            hero_place_mp(pvars->driver, seat_pos, seat_rot, ratchet_state, 0, 1, 0);
            pvars->driver = 0;
        }
    }
}
/* localdecomp:end func_L39_0052CB90 */
