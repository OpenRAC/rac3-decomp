#include "common.h"

typedef int Q_003CAE68 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0xB];
    void *pDC;
} Slot_003CAE68;
typedef struct {
    u8 pad0[0xC0];
    f32 v270[4];
    u8 padD0[0x58];
    s16 h128;
} Obj_003CAE68;
typedef struct {
    u8 pad0[0x6B0];
    f32 f6B0[4];
    u8 pad6C0[0x10];
    Obj_003CAE68 *p6D0;
    u8 pad6D4[0x78];
    f32 f74C;
    u8 pad750[0x28];
    s32 drive_sound;
    s32 engine_sound;
    s32 idle_sound;
    s32 skid_sound;
    s32 sound_state;
    s16 h78C;
    u8 pad78E[2];
    f32 prev_probe_depth[4];
    s16 engine_pitch;
    s16 spin_down_timer;
} Sub_003CAE68;
typedef struct {
    u8 pad0[0x68];
    Sub_003CAE68 *sub;
    u8 pad6C[0x50];
    u8 bBC;
    u8 padBD[0x3B];
    f32 fF8;
} Self_003CAE68;

/* localdecomp:start func_L09_003CAC70 */
extern u8 D_001A4BE0[];
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");

/* Seats the hero in the vehicle: records it as the ridden vehicle, requests camera mode 0x1D and
   removes his moby's collision. */
void func_L09_003CAC70(u8 *vehicle) {
    u8 *hero_data = D_001A4BE0;

    *(s32 *)(hero_data + 0x280C) = 0x1D;
    hero_data[0x25ED] = 1;
    if (D_001D545C == 0x18) {
        hero_data[0x25E5] = 1;
    }
    *(s32 *)(*(u8 **)(hero_data + 0x25C0) + 0x98) = 0;
    *(u8 **)(hero_data + 0x19E0) = vehicle;
    hero_data[0x25F3] = 1;
}
/* localdecomp:end func_L09_003CAC70 */

/* localdecomp:start func_L09_003CACB0 */
extern u8 D_001A4BE0[];
extern s32 D_L09_001DFBC0;
extern s32 D_L09_001DFBC8;
extern f32 D_L09_001DF9D0;
__asm__(".extern D_L09_001DFBC0, 16");
__asm__(".extern D_L09_001DFBC8, 16");
__asm__(".extern D_L09_001DF9D0, 16");
extern s32 D_L09_002D1E30[];
extern s32 D_L09_001D6694[];
extern s32 D_L09_001D6694_003CACB0;
extern s32 D_L09_001D6690;
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_L09_003C7B78(u8 *);
extern void func_L09_005164C0(s32, s32);
extern void func_L09_003CAC70(u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);

/* While the hero stands near a usable vehicle, shows the prompt, and on the button press resets
   the vehicle, seats the hero and switches the vehicle to its driven state. */
void func_L09_003CACB0(u8 *vehicle) {
    s32 message_state;
    f32 dist_sq;
    u8 *pvars;
    u8 *hero_data;

    dist_sq = func_L01_0040E548(D_001A4BE0 + 0x80, vehicle + 0x10);
    pvars = *(u8 **)(vehicle + 0x68);
    if (dist_sq < 12.0f) {
        if (D_L09_001DFBC0 < 4 || D_L09_001DFBC8 < 4) {
            return;
        }
        hero_data = D_001A4BE0;
        if (*(s32 *)(hero_data + 0x25CC) != 0x1F
            && *(f32 *)(pvars + 0x30) > 0.0f && hero_data[0x25E4] == 0 && D_L09_001DF9D0 == 0.0f) {
            s32 state = *(s32 *)(hero_data + 0x25C4);
            if (state == 0x1D || state == 0x74 || state == 1) {
                return;
            }
            if (D_L09_002D1E30[0] != 4) {
                if (D_L09_002D1E30[0] != 0) {
                    return;
                }
                message_state = D_L09_001D6694[0];
            } else {
                message_state = D_L09_001D6694_003CACB0;
            }
            if (message_state == 2 || D_L09_001D6690 == 2) {
                return;
            }
            if (*(s16 *)(hero_data + 0x288C) == 0) {
                func_L01_00452560(0, 4, 0x8C2, 1, 0, 0, 0);
                if (*(u32 *)(*(u8 **)0x1D52FC + 0x1A4) & 0x10) {
                    func_L09_003C7B78(vehicle);
                    func_L09_005164C0(0x31, 1);
                    func_L09_003CAC70(vehicle);
                    func_L01_004450F0(vehicle, 2, -1);
                    *(u16 *)(*(u8 **)(vehicle + 0x68) + 0x710) |= 4;
                }
            }
        }
    }
}
/* localdecomp:end func_L09_003CACB0 */

/* localdecomp:start func_L09_003CAE58 */
/* Returns whether the moby is in state 2, which for the hover vehicle means it is being driven. */
s32 func_L09_003CAE58(u8 *vehicle) {
    return vehicle[32] == 2;
}
/* localdecomp:end func_L09_003CAE58 */

/* localdecomp:start func_L09_003CAE68 */
extern u8 D_001A30B0[];

extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern void func_L04_004BA9F8(s32, s32);
extern void func_003A53E8(s32, s32);
extern s32 func_0038CB00(s16 *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);

/* Runs the hover vehicle's looping sounds: parked hum, engine pitched by speed, a second driving
   loop, a sideways-skid loop and suspension thumps, stopping them when it is wrecked. The sound
   state is 0 driven, 1 parked, 2 wrecked. */
void func_L09_003CAE68(Self_003CAE68 *vehicle) {
    Sub_003CAE68 *pvars = vehicle->sub;
    s32 pitch;
    s32 volume;
    f32 fade;
    f32 speed;
    f32 alignment;
    f32 heading[4] __attribute__((aligned(16)));
    f32 travel_dir[4] __attribute__((aligned(16)));
    s32 i;

    if (pvars->sound_state == 1) {
        if (func_L09_003CAE58((u8 *)vehicle)) {
            func_003A52A0(4, 0, vehicle);
            {
                s32 h = pvars->engine_sound;
                if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                    func_003A4F28(h);
                }
            }
            pvars->sound_state = 0;
            pvars->engine_sound = -1;
            return;
        }
        if (vehicle->bBC == 10) {
            func_003A52A0(9, 0, vehicle);
            {
                s32 h = pvars->drive_sound;
                if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                    func_003A4F28(h);
                }
            }
            pvars->drive_sound = -1;
            {
                s32 h = pvars->engine_sound;
                if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                    func_003A4F28(h);
                }
            }
            pvars->engine_sound = -1;
            {
                s32 h = pvars->idle_sound;
                if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                    func_003A4F28(h);
                }
            }
            pvars->idle_sound = -1;
            {
                s32 h = pvars->skid_sound;
                if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                    func_003A4F28(h);
                }
            }
            pvars->skid_sound = -1;
            pvars->sound_state = 2;
            return;
        }
        {
            s32 h = pvars->idle_sound;
            if (!(h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0)) {
                pvars->idle_sound = func_003A52A0(5, 4, vehicle);
            }
        }
        if (func_0038CB00(&pvars->spin_down_timer) == 0) {
            fade = (f32)pvars->spin_down_timer * 0.016666668f;
            pitch = (s32)(fade * (f32)(pvars->engine_pitch + 0x17D)) - 0x17D;
            volume = (s32)(fade * 1024.0f);
            {
                s32 h = pvars->engine_sound;
                if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                    func_L04_004BA9F8(h, pitch);
                    func_003A53E8(pvars->engine_sound, volume);
                }
            }
            {
                s32 h = pvars->idle_sound;
                if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                    func_003A53E8(h, 0x400 - volume);
                }
            }
            return;
        }
        {
            s32 h = pvars->engine_sound;
            if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                func_003A4F28(h);
            }
        }
        pvars->engine_sound = -1;
        return;
    }
    if (pvars->sound_state == 0) {
        if (func_L09_003CAE58((u8 *)vehicle) == 0) {
            pvars->spin_down_timer = 0x3C;
            {
                s32 h = pvars->drive_sound;
                if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                    func_003A4F28(h);
                }
            }
            pvars->drive_sound = -1;
            {
                s32 h = pvars->skid_sound;
                if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                    func_003A4F28(h);
                }
            }
            pvars->skid_sound = -1;
            pvars->sound_state = 1;
            return;
        }
        if (vehicle->bBC == 10) {
            func_003A52A0(9, 0, vehicle);
            {
                s32 h = pvars->drive_sound;
                if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                    func_003A4F28(h);
                }
            }
            pvars->drive_sound = -1;
            {
                s32 h = pvars->engine_sound;
                if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                    func_003A4F28(h);
                }
            }
            pvars->engine_sound = -1;
            {
                s32 h = pvars->idle_sound;
                if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                    func_003A4F28(h);
                }
            }
            pvars->idle_sound = -1;
            {
                s32 h = pvars->skid_sound;
                if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                    func_003A4F28(h);
                }
            }
            pvars->skid_sound = -1;
            pvars->sound_state = 2;
            return;
        }
        {
            s32 h = pvars->idle_sound;
            if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                func_003A4F28(h);
            }
        }
        pvars->idle_sound = -1;
        if (pvars->h78C > 20) {
            pvars->h78C = 20;
        }
        if (pvars->h78C < 0) {
            pvars->h78C = 0;
        }
        fade = (f32)pvars->h78C * 0.05f;
        fade = fade * fade;
        if (pvars->h78C != 0) {
            volume = (s32)(fade * 1016.0f) - 0xFE;
            {
                s32 h = pvars->drive_sound;
                if (!(h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0)) {
                    pvars->drive_sound = func_003A52A0(7, 4, vehicle);
                }
            }
            {
                s32 h = pvars->drive_sound;
                if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                    func_L04_004BA9F8(h, volume);
                    func_003A53E8(pvars->drive_sound, 400);
                }
            }
        } else {
            {
                s32 h = pvars->drive_sound;
                if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                    func_003A4F28(h);
                }
            }
            pvars->drive_sound = -1;
        }
        speed = func_0038CEA8(pvars->p6D0->v270);
        {
            s32 h = pvars->engine_sound;
            if (!(h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0)) {
                pvars->engine_sound = func_003A52A0(6, 4, vehicle);
            }
        }
        if (pvars->p6D0->h128 == 0) {
            pvars->engine_pitch = (s32)(speed * 3429.0f) - 0x17D;
        }
        {
            s32 h = pvars->engine_sound;
            if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                func_L04_004BA9F8(h, pvars->engine_pitch);
            }
        }
        func_00382760(heading, 1.0f, func_0038DAB8(vehicle->fF8, pvars->f74C), 0.0f);
        func_0038CF68(travel_dir, pvars->p6D0->v270, 1.0f);
        alignment = __builtin_fabsf(func_0038CE68(heading, travel_dir));
        if (speed > 0.1f && pvars->p6D0->h128 == 0 && alignment < 0.5f) {
            {
                s32 h = pvars->skid_sound;
                if (!(h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0)) {
                    s32 n = func_003A52A0(8, 4, vehicle);
                    pvars->skid_sound = n;
                    if (n != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (n << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (n << 7)))->bD0 != 0) {
                        func_L04_004BA9F8(n, -0x3F8);
                    }
                }
            }
        } else {
            {
                s32 h = pvars->skid_sound;
                if (h != -1 && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->pDC == vehicle && ((Slot_003CAE68 *)(D_001A30B0 + (h << 7)))->bD0 != 0) {
                    func_003A4F28(h);
                }
            }
            pvars->skid_sound = -1;
        }
        for (i = 0; i < 4; i++) {
            if (__builtin_fabsf(pvars->f6B0[i] - pvars->prev_probe_depth[i]) > 0.25f) {
                func_003A52A0(1, 0, vehicle);
                break;
            }
        }
        *(Q_003CAE68 *)pvars->prev_probe_depth = *(Q_003CAE68 *)pvars->f6B0;
        return;
    }
    if (pvars->sound_state == 2) {
        if (vehicle->bBC != 10 && vehicle->bBC != 7 && vehicle->bBC != 8) {
            pvars->sound_state = 1;
        }
    }
}
/* localdecomp:end func_L09_003CAE68 */
