#include "common.h"

/* localdecomp:start func_L39_00531668 */
typedef int Q_00531668 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0xB];
    void *pDC;
} Slot_00531668;

typedef struct {
    u8 pad0[0x270];
    f32 v270[4];
    u8 pad280[0x80];
    u8 airborne;
} Obj_00531668;

typedef struct {
    u8 pad0[0x6B0];
    f32 f6B0[4];
    u8 pad6C0[0x10];
    Obj_00531668 *p6D0;
    u8 pad6D4[0x78];
    f32 f74C;
    u8 pad750[0x28];
    s32 h778;
    s32 h77C;
    s32 h780;
    s32 h784;
    s32 sound_state;
    s16 h78C;
    u8 pad78E[2];
    f32 f790[4];
    s16 h7A0;
    s16 h7A2;
} Sub_00531668;

typedef struct {
    u8 pad0[0x68];
    Sub_00531668 *sub;
    u8 pad6C[0x50];
    u8 state;
    u8 padBD[0x3B];
    f32 fF8;
} Self_00531668;

extern u8 D_001FE020[];
extern s32 func_L39_00531640(s32 a0);
extern s32 func_L39_005F33E0(s32, s32, void *);
extern void func_L39_005F3088(s32);
extern void func_L39_005F3788(s32, s32);
extern void func_L39_005F3760(s32, s32);
extern s32 func_0038CB00(s16 *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);

/* Runs the vehicle's sounds as a three-state machine (unoccupied, driven, wrecked): engine,
   boost, skid and suspension-bump sounds, with pitch and volume following speed and the start
   and stop fades. */
void func_L39_00531668(Self_00531668 *moby) {
    Sub_00531668 *pvars = moby->sub;
    s32 pitch;
    s32 volume;
    f32 fade;
    f32 speed;
    f32 forward_dot;
    f32 heading[4] __attribute__((aligned(16)));
    f32 move_dir[4] __attribute__((aligned(16)));
    s32 i;

    if (pvars->sound_state == 1) {
        if (func_L39_00531640((s32)moby)) {
            func_L39_005F33E0(4, 0, moby);
            {
                s32 sound_slot = pvars->h77C;
                if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                    func_L39_005F3088(sound_slot);
                }
            }
            pvars->sound_state = 0;
            pvars->h77C = -1;
            return;
        }
        if (moby->state == 10) {
            func_L39_005F33E0(9, 0, moby);
            {
                s32 sound_slot = pvars->h778;
                if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                    func_L39_005F3088(sound_slot);
                }
            }
            pvars->h778 = -1;
            {
                s32 sound_slot = pvars->h77C;
                if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                    func_L39_005F3088(sound_slot);
                }
            }
            pvars->h77C = -1;
            {
                s32 sound_slot = pvars->h780;
                if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                    func_L39_005F3088(sound_slot);
                }
            }
            pvars->h780 = -1;
            {
                s32 sound_slot = pvars->h784;
                if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                    func_L39_005F3088(sound_slot);
                }
            }
            pvars->h784 = -1;
            pvars->sound_state = 2;
            return;
        }
        {
            s32 sound_slot = pvars->h780;
            if (!(sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0)) {
                pvars->h780 = func_L39_005F33E0(5, 4, moby);
            }
        }
        if (func_0038CB00(&pvars->h7A2) == 0) {
            fade = (f32)pvars->h7A2 * 0.016666668f;
            pitch = (s32)(fade * (f32)(pvars->h7A0 + 0x17D)) - 0x17D;
            volume = (s32)(fade * 1024.0f);
            {
                s32 sound_slot = pvars->h77C;
                if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                    func_L39_005F3788(sound_slot, pitch);
                    func_L39_005F3760(pvars->h77C, volume);
                }
            }
            {
                s32 sound_slot = pvars->h780;
                if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                    func_L39_005F3760(sound_slot, 0x400 - volume);
                }
            }
            return;
        }
        {
            s32 sound_slot = pvars->h77C;
            if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                func_L39_005F3088(sound_slot);
            }
        }
        pvars->h77C = -1;
        return;
    }
    if (pvars->sound_state == 0) {
        if (func_L39_00531640((s32)moby) == 0) {
            pvars->h7A2 = 0x3C;
            {
                s32 sound_slot = pvars->h778;
                if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                    func_L39_005F3088(sound_slot);
                }
            }
            pvars->h778 = -1;
            {
                s32 sound_slot = pvars->h784;
                if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                    func_L39_005F3088(sound_slot);
                }
            }
            pvars->h784 = -1;
            pvars->sound_state = 1;
            return;
        }
        if (moby->state == 10) {
            func_L39_005F33E0(9, 0, moby);
            {
                s32 sound_slot = pvars->h778;
                if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                    func_L39_005F3088(sound_slot);
                }
            }
            pvars->h778 = -1;
            {
                s32 sound_slot = pvars->h77C;
                if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                    func_L39_005F3088(sound_slot);
                }
            }
            pvars->h77C = -1;
            {
                s32 sound_slot = pvars->h780;
                if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                    func_L39_005F3088(sound_slot);
                }
            }
            pvars->h780 = -1;
            {
                s32 sound_slot = pvars->h784;
                if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                    func_L39_005F3088(sound_slot);
                }
            }
            pvars->h784 = -1;
            pvars->sound_state = 2;
            return;
        }
        {
            s32 sound_slot = pvars->h780;
            if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                func_L39_005F3088(sound_slot);
            }
        }
        pvars->h780 = -1;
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
                s32 sound_slot = pvars->h778;
                if (!(sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0)) {
                    pvars->h778 = func_L39_005F33E0(7, 4, moby);
                }
            }
            {
                s32 sound_slot = pvars->h778;
                if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                    func_L39_005F3788(sound_slot, volume);
                    func_L39_005F3760(pvars->h778, 400);
                }
            }
        } else {
            {
                s32 sound_slot = pvars->h778;
                if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                    func_L39_005F3088(sound_slot);
                }
            }
            pvars->h778 = -1;
        }
        speed = func_0038CEA8(pvars->p6D0->v270);
        {
            s32 sound_slot = pvars->h77C;
            if (!(sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0)) {
                pvars->h77C = func_L39_005F33E0(6, 4, moby);
            }
        }
        if (pvars->p6D0->airborne == 0) {
            pvars->h7A0 = (s32)(speed * 3429.0f) - 0x17D;
        }
        {
            s32 sound_slot = pvars->h77C;
            if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                func_L39_005F3788(sound_slot, pvars->h7A0);
            }
        }
        func_00382760(heading, 1.0f, func_0038DAB8(moby->fF8, pvars->f74C), 0.0f);
        func_0038CF68(move_dir, pvars->p6D0->v270, 1.0f);
        forward_dot = __builtin_fabsf(func_0038CE68(heading, move_dir));
        if (speed > 0.1f && pvars->p6D0->airborne == 0 && forward_dot < 0.5f) {
            {
                s32 sound_slot = pvars->h784;
                if (!(sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0)) {
                    s32 new_slot = func_L39_005F33E0(8, 4, moby);
                    pvars->h784 = new_slot;
                    if (new_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (new_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (new_slot << 7)))->bD0 != 0) {
                        func_L39_005F3788(new_slot, -0x3F8);
                    }
                }
            }
        } else {
            {
                s32 sound_slot = pvars->h784;
                if (sound_slot != -1 && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->pDC == moby && ((Slot_00531668 *)(D_001FE020 + (sound_slot << 7)))->bD0 != 0) {
                    func_L39_005F3088(sound_slot);
                }
            }
            pvars->h784 = -1;
        }
        for (i = 0; i < 4; i++) {
            if (__builtin_fabsf(pvars->f6B0[i] - pvars->f790[i]) > 0.25f) {
                func_L39_005F33E0(1, 0, moby);
                break;
            }
        }
        *(Q_00531668 *)pvars->f790 = *(Q_00531668 *)pvars->f6B0;
        return;
    }
    if (pvars->sound_state == 2) {
        if (moby->state != 10 && moby->state != 7 && moby->state != 8) {
            pvars->sound_state = 1;
        }
    }
}
/* localdecomp:end func_L39_00531668 */
