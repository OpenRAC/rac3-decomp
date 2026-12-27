#include "common.h"
#include "structs/mp_core_records.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_rotate_sky_layer */
typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ s16 *layers[1];
} SkyLayers;
extern SkyLayers *mp_sky_header_00292DC8;
extern s32 mp_sky_rotation[2];
extern void func_00280690(void *, void *);
/* the same code as boot_elf's `sky_shell_rotate` */
/*
 * Advance the indexed sky layer by ticks and build its rotation from the three fixed-point angles.
 * The caller uses the matrix. There is no explicit return value.
 */
s32 mp_rotate_sky_layer(s32 index, s32 ticks) {
    f32 angles[4] __attribute__((aligned(16)));
    struct MpRotateSkyRecord *layer = mp_sky_header_00292DC8->layers[index];
    if (ticks > 0) {
        s32 dx = (u16)layer->unk_0A, dy = (u16)layer->unk_0C, dz = (u16)layer->unk_0E;
        s32 nextX, nextY, nextZ;
        s32 x = (u16)layer->next_x, y = (u16)layer->next_y, z = (u16)layer->next_z;
        do {
            nextX = x + dx;
            nextY = y + dy;
            nextZ = z + dz;
            x = nextX;
            y = nextY;
            z = nextZ;
        } while (--ticks);
        layer->next_z = nextZ;
        layer->next_y = nextY;
        layer->next_x = nextX;
    }
    /* One turn occupies 65536 angle units. */
    qzero(angles);
    if (layer->next_x != 0) angles[0] = layer->next_x * 9.58738019107841e-05f;
    if (layer->next_y != 0) angles[1] = layer->next_y * 9.58738019107841e-05f;
    if (layer->next_z != 0) angles[2] = layer->next_z * 9.58738019107841e-05f;
    func_00280690(mp_sky_rotation, angles);
}
/* localdecomp:end mp_rotate_sky_layer */
