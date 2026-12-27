#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `transport_bob` in src/levels/shared/save/transport_passenger_slot.c.
 * Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667.
 */
#include "vu0.h"
extern f32 angle_add_us(f32, f32);
#include "vu0.h"

/* localdecomp:start func_L01_003C54B0 */
extern f32 D_L01_001DEC94;
__asm__(".extern D_L01_001DEC94, 4");
extern f32 transport_bob_height_us;
__asm__(".extern D_L01_001DEC98, 4");
extern f32 transport_bob_height_speed_us;
__asm__(".extern D_L01_001DEC9C, 4");
extern f32 transport_bob_extra_tilt_phase_us;
__asm__(".extern D_L01_001DECA0, 4");
extern f32 D_L01_001DECA4;
__asm__(".extern D_L01_001DECA4, 4");
extern f32 D_L01_001DECA8;
__asm__(".extern D_L01_001DECA8, 4");
extern f32 D_L01_001DECAC;
__asm__(".extern D_L01_001DECAC, 4");
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);

typedef struct {
    u8 pad0[0xB4];
    f32 angle;
    f32 angle2;
    f32 angle3;
} TransportBobVars;

/* Advances the transport's three bobbing phases and returns this frame's height offset and two
   tilt angles. */
void transport_bob_us(void *m, TransportBobVars *obj, f32 *p1, f32 *p2, f32 *p3) {
    obj->angle = angle_add_us(obj->angle, transport_bob_height_us * 0.017453292f * 0.0166666675f);
    *p1 = fast_sin_us(obj->angle) * D_L01_001DEC94;
    *p2 = D_L01_001DECA4 * fast_sin_us(obj->angle2) * fast_sin_us(obj->angle3) * 1.5f;
    *p3 = D_L01_001DECA4 * fast_sin_us(obj->angle2) * fast_cos_us(obj->angle3);
    obj->angle2 = angle_add_us(obj->angle2, D_L01_001DECA8 * 0.017453292f * 0.0166666675f);
    obj->angle3 = angle_add_us(obj->angle3, D_L01_001DECAC * 0.017453292f * 0.0166666675f);
    *p3 += fast_sin_us(obj->angle + transport_bob_height_speed_us) * transport_bob_extra_tilt_phase_us;
}
/* localdecomp:end func_L01_003C54B0 */
