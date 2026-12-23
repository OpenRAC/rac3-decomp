#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0066A398 (src/levels/shared/L39_00668620.c): 25 -> 30 */
/* localdecomp:start func_L39_00667AC0 */
typedef struct { u8 p0[0x1A0A]; u8 b1A0A; } S_0066A398x;
typedef struct { u8 p0[0x18]; f32 f18; u8 p1C[0x34 - 0x1C]; u16 w34; u8 p36[0x98 - 0x36]; s32 w98; u8 p9C[0xBC - 0x9C]; u8 bBC; } VehicleFallMoby;
typedef struct {
    u8 p0[0x298]; f32 f298; u8 p29C[0x2D0 - 0x29C];
    VehicleFallMoby *a2D0; u8 p2D4[4]; S_0066A398x *x2D8; S_0066A398x *x2DC;
    u8 p2E0[0x2F0 - 0x2E0]; s32 w2F0;
} VehicleFallView;
extern f32 level_death_height_l39_us;
extern s32 hero_local_index(void *);
extern void vehicle_remove_driver_us(void *, void *, s32);
extern void vehicle_remove_gunner_us(void *, void *, s32);
extern void tyhrranoid_two_eyed_release(void *);

/* When the owner's value plus arg drops under its limit, runs the setup and update calls for two
 * sub-objects with mark byte 2 then 1, and sets flags on the owner. */
void vehicle_check_fallen(VehicleFallView *self, f32 arg) {
    S_0066A398x *x;
    f32 v = self->a2D0->f18;
    if (v + arg < self->f298 || v < level_death_height_l39_us) {
        if (hero_local_index(self->x2D8) >= 0) {
            x = self->x2D8;
            x->b1A0A = 2;
            vehicle_remove_driver_us(self, self->x2D8, 0);
            tyhrranoid_two_eyed_release(x);
            x->b1A0A = 1;
        }
        if (hero_local_index(self->x2DC) >= 0) {
            x = self->x2DC;
            x->b1A0A = 2;
            vehicle_remove_gunner_us(self, self->x2DC, 1);
            tyhrranoid_two_eyed_release(x);
            x->b1A0A = 1;
        }
        self->a2D0->w98 = 0;
        self->a2D0->w34 |= 0x41;
        self->a2D0->bBC = 7;
        self->w2F0 = 30;
    }
}
/* localdecomp:end func_L39_00667AC0 */
