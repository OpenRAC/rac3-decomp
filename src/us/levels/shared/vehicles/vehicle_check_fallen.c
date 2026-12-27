#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/vehicles_types.h"

/* NTSC-U version of `vehicle_check_fallen`. Constants changed from PAL to NTSC-U: 25 -> 30. */
/* localdecomp:start func_L39_00667AC0 */
typedef struct {
    /* 0x000 */ u8 unk_00[0x298];
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ u8 unk_29C[0x2D0 - 0x29C];
    /* 0x2D0 */ struct Moby *unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[4];
    /* 0x2D8 */ VehicleCheckFallenView *ratchet;
    /* 0x2DC */ VehicleCheckFallenView *ratchet2;
    /* 0x2E0 */ u8 unk_2E0[0x2F0 - 0x2E0];
    /* 0x2F0 */ s32 unk_2F0;
} VehicleFallView;
extern f32 level_death_height_l39_us;
extern s32 hero_local_index(void *);
extern void vehicle_remove_driver_us(void *, void *, s32);
extern void vehicle_remove_gunner_us(void *, void *, s32);
extern void tyhrranoid_two_eyed_release(void *);

/* When the owner's value plus arg drops under its limit, runs the setup and update calls for two
 * sub-objects with mark byte 2 then 1, and sets flags on the owner. */
void vehicle_check_fallen_us(VehicleFallView *self, f32 arg) {
    VehicleCheckFallenView *x;
    f32 v = self->unk_2D0->position.z;
    if (v + arg < self->unk_298 || v < level_death_height_l39_us) {
        if (hero_local_index(self->ratchet) >= 0) {
            x = self->ratchet;
            x->unk_1A0A = 2;
            vehicle_remove_driver_us(self, self->ratchet, 0);
            tyhrranoid_two_eyed_release(x);
            x->unk_1A0A = 1;
        }
        if (hero_local_index(self->ratchet2) >= 0) {
            x = self->ratchet2;
            x->unk_1A0A = 2;
            vehicle_remove_gunner_us(self, self->ratchet2, 1);
            tyhrranoid_two_eyed_release(x);
            x->unk_1A0A = 1;
        }
        self->unk_2D0->collision = 0;
        self->unk_2D0->mode_flags |= 0x41;
        self->unk_2D0->class_byte = 7;
        self->unk_2F0 = 30;
    }
}
/* localdecomp:end func_L39_00667AC0 */
