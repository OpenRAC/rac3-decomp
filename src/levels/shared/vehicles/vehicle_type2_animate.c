#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0052D1C0 */
#include "vu0.h"

typedef struct VehicleType2AnimPvars {
    u8 pad0[0x30];
    u8 b30[1];
    u8 pad31[0xD0 - 0x31];
    u8 bD0[1];
    u8 padD1[0x138 - 0xD1];
    f32 f138;
    u8 pad13C[0x150 - 0x13C];
    u8 b150[1];
    u8 pad151[0x1B8 - 0x151];
    f32 f1B8;
    u8 pad1BC[0x1D0 - 0x1BC];
    f32 f1D0;
    f32 f1D4;
    u8 pad1D8[0x1E0 - 0x1D8];
    f32 f1E0;
    u8 pad1E4[0x1F4 - 0x1E4];
    s32 w1F4;
    u8 pad1F8[0x240 - 0x1F8];
    f32 f240;
    u8 pad244[0x260 - 0x244];
    f32 f260;
} VehicleType2AnimPvars;

typedef struct VehicleType2SoundSlot {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0xB];
    void *wDC;
} VehicleType2SoundSlot;

typedef struct VehicleType2AnimMoby {
    u8 pad0[0x10];
    vu0_q q10;
    u8 pad20[0x68 - 0x20];
    VehicleType2AnimPvars *p68;
    u8 pad6C[0xF0 - 0x6C];
    vu0_q qF0;
    f32 fF8_;
} VehicleType2AnimMoby;

extern u8 mp_sound_state[];
extern u8 zero_vector[8];
__asm__(".extern D_L39_00242930, 16");
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void sound_stop_mp(s32);
extern void moby_record_motion(void *, void *, void *, void *);

/* Applies the driven vehicle's yaw and animation values to the moby and its two joint layers,
   keeps a looping sound running while either of the pvars values at 0x1D0 and 0x1D4 is non-zero,
   and updates the state at pvars+0x30 from the old and new rotation. */
void vehicle_type2_animate(VehicleType2AnimMoby *moby) {
    VehicleType2AnimPvars *pvars;
    struct {
        vu0_q a;
        vu0_q b;
        vu0_q c;
    } prev;

    prev.b = moby->qF0;
    prev.a = moby->q10;
    pvars = moby->p68;
    *(f32 *)((u8 *)moby + 0xF8) = pvars->f240;
    pvars->f1E0 = pvars->f260;
    pvars->f138 = pvars->f260;
    pvars->f1B8 = pvars->f260;
    joint_layer_drive(moby, pvars->bD0, 2, 1.0f, 0.0f);
    joint_layer_drive(moby, pvars->b150, 3, 1.0f, 0.0f);
    if (fabs_asm(pvars->f1D0) > 0.0f || fabs_asm(pvars->f1D4) > 0.0f) {
        s32 sound_slot = pvars->w1F4;
        if (sound_slot == -1 || ((VehicleType2SoundSlot *)(mp_sound_state + (sound_slot << 7)))->wDC != moby || ((VehicleType2SoundSlot *)(mp_sound_state + (sound_slot << 7)))->bD0 == 0) {
            pvars->w1F4 = moby_play_sound_mp(4, 4, moby);
        }
    } else {
        s32 old_sound_slot = pvars->w1F4;
        if (old_sound_slot != -1 && ((VehicleType2SoundSlot *)(mp_sound_state + (old_sound_slot << 7)))->wDC == moby && ((VehicleType2SoundSlot *)(mp_sound_state + (old_sound_slot << 7)))->bD0 != 0) {
            sound_stop_mp(old_sound_slot);
        }
        pvars->w1F4 = -1;
    }
    vec_sub_ba(&prev.c, &moby->q10, &prev.a);
    moby_record_motion(pvars->b30, zero_vector, &prev.b, &moby->qF0);
}
/* localdecomp:end func_L39_0052D1C0 */
