#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005F1130 */
typedef struct {
    u8 pad0[8];
    s32 far_volume;
    s32 near_volume;
    u8 pad10[9];
    u8 flags;
} SoundDistanceDef;
extern s32 mp_level_has_class_106a(void);

/* Returns a sound's volume at distance x: the definition's near volume up to near_distance, its
   far volume beyond far_distance, falling off in between quadratically (flag bit 0 or squared)
   or linearly. In some levels the far volume is 0. */
s32 sound_volume_at_distance(SoundDistanceDef *def, s32 squared, f32 distance, f32 near_distance, f32 far_distance) {
    s32 far_volume = def->far_volume;
    s32 volume;
    if (mp_level_has_class_106a()) {
        far_volume = 0;
    }
    if ((def->flags & 1) || squared) {
        if (distance <= near_distance) {
            volume = def->near_volume;
        } else if (far_distance <= distance) {
            volume = far_volume;
        } else {
            volume = far_volume + (s32)((far_distance - distance) * (far_distance - distance) * (f32)(def->near_volume - far_volume) / ((far_distance - near_distance) * (far_distance - near_distance)));
        }
    } else {
        if (distance <= near_distance) {
            volume = def->near_volume;
        } else if (far_distance <= distance) {
            volume = far_volume;
        } else {
            volume = far_volume + (s32)((far_distance - distance) * (f32)(def->near_volume - far_volume) / (far_distance - near_distance));
        }
    }
    return volume;
}
/* localdecomp:end func_L39_005F1130 */
