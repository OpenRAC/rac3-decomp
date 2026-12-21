#include "common.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_rotate_sky_layer */
typedef struct { u8 pad[0x20]; s16 *layers[1]; } SkyLayers;
extern SkyLayers *mp_sky_header_00292DC8;
extern s32 mp_sky_rotation[2];
extern void func_00280690(void *, void *);
/* the same code as boot_elf's func_003CE450 */
/* mp_rotate_sky_layer: Advance the indexed sky layer by ticks and build its rotation from the
   three fixed-point angles. The caller uses the matrix. There is no explicit return value. */
s32 mp_rotate_sky_layer(s32 index, s32 ticks) {
    f32 angles[4] __attribute__((aligned(16)));
    s16 *layer = mp_sky_header_00292DC8->layers[index];
    if (ticks > 0) {
        s32 dx = (u16)layer[5], dy = (u16)layer[6], dz = (u16)layer[7];
        s32 nextX, nextY, nextZ;
        s32 x = (u16)layer[2], y = (u16)layer[3], z = (u16)layer[4];
        do {
            nextX = x + dx;
            nextY = y + dy;
            nextZ = z + dz;
            x = nextX;
            y = nextY;
            z = nextZ;
        } while (--ticks);
        layer[4] = nextZ;
        layer[3] = nextY;
        layer[2] = nextX;
    }
    /* One turn occupies 65536 angle units. */
    qzero(angles);
    if (layer[2] != 0) angles[0] = layer[2] * 9.58738019107841e-05f;
    if (layer[3] != 0) angles[1] = layer[3] * 9.58738019107841e-05f;
    if (layer[4] != 0) angles[2] = layer[4] * 9.58738019107841e-05f;
    func_00280690(mp_sky_rotation, angles);
}
/* localdecomp:end mp_rotate_sky_layer */
