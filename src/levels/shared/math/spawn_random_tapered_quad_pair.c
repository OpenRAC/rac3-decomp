#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "pvars/shared_audio.h"
#include "structs/moby.h"
#include "structs/shared_math_records.h"
#include "vu0.h"

/* localdecomp:start func_L39_00524380 */
extern void fx_quad_init_upright(void *);
extern f32 rand_range_mp(f32, f32);
extern s32 mp_rand();

/* Starts a splat in the first free one of the weapon's 10 slots: stores normal and the vector
   a3, and sets up two layers of quads with random sizes, positions around point and texture
   scroll speeds. Does nothing when all slots are in use. */
void spawn_random_tapered_quad_pair(struct Moby *moby, f32 *point, void *normal, void *a3) {
    s32 i, j, off;
    struct SpawnRandomTaperedRecord2 *splat;
    struct SpawnRandomTaperedRecord *sub;
    struct LavaStreamVars *data = moby->pvar;
    f32 f, g;
    f32 *vec, *scroll_speed, *scroll;
    s32 *flip;

    for (i = 0; i < 10; i++) {
        splat = (struct SpawnRandomTaperedRecord2 *)(i * 0x530 + (s32)data->unk_60);
        if (splat->unk_514 != 0)
            continue;
        flip = (s32 *)&splat->unk_20[1216];
        scroll = (f32 *)&splat->unk_20[1248];
        scroll_speed = (f32 *)&splat->unk_20[1232];
        vec = (f32 *)splat;
        for (j = 0; j < 2; j++) {
            off = j * 0x90;
            sub = (u8 *)splat + off;
            fx_quad_init_upright((u8 *)splat + (off + 0x2A0));
            fx_quad_init_upright((u8 *)splat + (off + 0x60));
            f = rand_range_mp(0.3f, 0.5f);
            sub->unk_64 *= f;
            sub->unk_74 *= f;
            sub->unk_84 *= f;
            sub->unk_94 *= f;
            g = rand_range_mp(0.9f, 1.0f);
            sub->unk_78 *= g;
            sub->unk_98 *= g;
            sub->unk_74 *= 0.4f;
            sub->unk_94 *= 0.4f;
            vec[0x20 / 4 + j * 4] = point[0] + rand_range_mp(-0.1f, 0.1f);
            vec[0x24 / 4 + j * 4] = point[1] + rand_range_mp(-0.1f, 0.1f);
            vec[0x28 / 4 + j * 4] = point[2];
            vec[0x2C / 4 + j * 4] = 1.0f;
            scroll_speed[j] = rand_range_mp(-0.02f, -0.01f);
            scroll[j] = rand_range_mp(-7.99f, 0.0f);
            flip[j] = mp_rand() % 2;
        }
        splat->unk_510 = 0;
        splat->unk_514 = 1;
        splat->unk_518 = 0;
        splat->unk_51C = 0;
        *(vu0_q *)&splat->unk_10 = *(vu0_q *)a3;
        *(vu0_q *)&splat->unk_00 = *(vu0_q *)normal;
        return;
    }
}
/* localdecomp:end func_L39_00524380 */

/* localdecomp:start func_L39_00524610 */
extern f32 game_spring(f32 *, f32, f32 *, f32, f32, f32);
extern s32 timer_tick(void *);

/* Updates the weapon's active splats: scrolls their textures, raises the opacity to 0.5 on a
   spring, holds it for 50 frames, then fades it out and frees the slot. */
void lava_splats_update(struct Moby *moby)
{
    s32 i, axis;
    struct LavaSplatsRecord *splat;
    f32 *scroll_speed, *scroll, v;
    struct LavaStreamVars *data = moby->pvar;

    for (i = 0; i < 10; i++) {
        splat = (struct LavaSplatsRecord *)(i * 0x530 + (s32)(void *)data->unk_60);
        if (splat->unk_514 != 1)
            continue;
        scroll_speed = (f32 *)&splat->unk_00[1264];
        scroll = (f32 *)&splat->unk_00[1280];
        for (axis = 0; axis < 2; axis++) {
            v = scroll[axis] + scroll_speed[axis];
            scroll[axis] = v;
            if (v <= -8.0f)
                scroll[axis] = v + 8.0f;
        }
        if (splat->unk_518 == 0) {
            game_spring(&splat->unk_510, 0.5f, (f32 *)splat->unk_51C, 0.0024f, 0.00024000001f, 0.024f);
            if (splat->unk_510 == 0.5f) {
                splat->unk_518 = 2;
                splat->timer = 50;
            }
        } else if (splat->unk_518 == 1) {
            game_spring(&splat->unk_510, 0.0f, (f32 *)splat->unk_51C, 0.0024f, 0.00024000001f, 0.024f);
            if (splat->unk_510 == 0.0f)
                splat->unk_514 = 0;
        } else if (timer_tick(&splat->timer)) {
            splat->unk_518 = 1;
        }
    }
}
/* localdecomp:end func_L39_00524610 */
