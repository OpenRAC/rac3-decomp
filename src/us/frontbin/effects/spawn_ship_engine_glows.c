#include "common.h"
#include "names/us/frontbin.h"
#include "structs/moby.h"

extern void spawn_ship_engine_glows_us(struct Moby *p);

/* localdecomp:start func_U_003BA850 */
/* Not carried: differs: did not build, or built to other bytes, in PAL. */


__asm__(".extern D_U_001D8E94_003BA850, 4");
__asm__(".extern D_U_001D8E98_003BA850, 4");
__asm__(".extern D_U_001D8E9C_003BA850, 4");
__asm__(".extern D_U_001D8EA0_003BA850, 4");
extern u8 *D_U_001DA39C_003BFD60_003BFD60[2];
extern u8 D_U_0037C0B0_003BA850[];
typedef struct {
    /* 0x00 */ u8 p[0x1C];
    /* 0x1C */ f32 unk_1C;
} ShipGlowTimerView;
extern u8 D_U_001DA398_003BA850[8];
extern f32 D_U_001D8E94_003BA850;
extern s32 D_U_001D8E98_003BA850;
extern f32 D_U_001D8E9C_003BA850;
extern f32 D_U_001D8EA0_003BA850;
extern u8 *func_U_003BA5B8_003BA850(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
/* Creates any missing engine glow particles of a moby, one at each of the six nozzle offsets at
   `engine_nozzle_offsets`, and sets the flame strength used by the flame drawing. */
void spawn_ship_engine_glows_us(struct Moby *a) {
    s32 i;
    u8 **p = D_U_001DA39C_003BFD60_003BFD60;
    u8 *e = D_U_0037C0B0_003BA850;
    u8 *r;
    for (i = 5; i >= 0; i--) {
        if (*p == 0) {
            r = func_U_003BA5B8_003BA850(e, (s32)a, D_U_001D8E98_003BA850, 0, 0, -1, 0, -1, 0, 0, D_U_001D8E9C_003BA850 * 210000.0f, D_U_001D8EA0_003BA850, 1.0f);
            *p = r;
            if (r != 0) r[3] = 0x44;
        }
        e += 0x10;
        p++;
    }
    { ShipGlowTimerView *q = (ShipGlowTimerView *)D_U_001DA398_003BA850; q->unk_1C = D_U_001D8E94_003BA850 * 0.0166666675f; }
}
/* localdecomp:end func_U_003BA850 */
