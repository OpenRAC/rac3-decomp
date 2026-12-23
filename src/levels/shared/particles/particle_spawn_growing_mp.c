#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005C8CA8 */
/* from rac2-decomp's func_002BDBC0 (via the draft in nonmatching/levels) */
typedef int Q_005C8CA8 __attribute__((mode(TI)));
extern void *part_alloc(s32);
extern s32 mp_rand(void);
extern u8 *particle_type_22_textures_mp[];

/* Spawns a type 22 particle that starts at a fifth of `size` and is given the per-frame step
   that grows it to `size` over `frames` frames. */
void particle_spawn_growing_mp(void *pos, void *velocity, s32 color, s32 flags, s32 frames, f32 size) {
    u8 *particle;
    u8 *data;
    f32 size_gain;

    particle = part_alloc(0x16);
    if (particle != 0) {
        *(s32 *)(particle + 4) = color;
        *(f32 *)(particle + 0xC) = size * 0.2f;
        particle[1] = 0;
        particle[9] = 0x74;
        particle[3] = 0x44;
        particle[8] = mp_rand();
        data = particle + 0x20;
        particle[2] = *particle_type_22_textures_mp[0];
        *(s16 *)(particle + 0xA) = frames;
        *(s16 *)(data + 0x18) = frames;
        size_gain = size - *(f32 *)(particle + 0xC);
        *(s32 *)(data + 0x10) = color;
        *(s32 *)(data + 0x14) = flags;
        *(f32 *)(data + 0x1C) = size_gain / (f32)frames;
        *(Q_005C8CA8 *)data = *(Q_005C8CA8 *)velocity;
        *(Q_005C8CA8 *)(particle + 0x10) = *(Q_005C8CA8 *)pos;
        *(f32 *)(data + 0xC) = 0.00049600005f;
    }
}
/* localdecomp:end func_L39_005C8CA8 */
