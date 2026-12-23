#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00524380 */
typedef int u128_t_00524380 __attribute__((mode(TI)));
extern void fx_quad_init_upright(void *);
extern f32 rand_range_mp(f32, f32);
extern s32 mp_rand();

/* Starts a splat in the first free one of the weapon's 10 slots: stores normal and the vector
   a3, and sets up two layers of quads with random sizes, positions around point and texture
   scroll speeds. Does nothing when all slots are in use. */
void func_L39_00524380(u8 *moby, f32 *point, void *normal, void *a3) {
    s32 i, j, off;
    u8 *splat;
    u8 *sub;
    u8 *data = *(u8 **)(moby + 0x68);
    f32 f, g;
    f32 *vec, *scroll_speed, *scroll;
    s32 *flip;

    for (i = 0; i < 10; i++) {
        splat = (u8 *)(i * 0x530 + *(s32 *)(data + 0x60));
        if (*(s32 *)(splat + 0x514) != 0)
            continue;
        flip = (s32 *)(splat + 0x4E0);
        scroll = (f32 *)(splat + 0x500);
        scroll_speed = (f32 *)(splat + 0x4F0);
        vec = (f32 *)splat;
        for (j = 0; j < 2; j++) {
            off = j * 0x90;
            sub = splat + off;
            fx_quad_init_upright(splat + (off + 0x2A0));
            fx_quad_init_upright(splat + (off + 0x60));
            f = rand_range_mp(0.3f, 0.5f);
            *(f32 *)(sub + 0x64) *= f;
            *(f32 *)(sub + 0x74) *= f;
            *(f32 *)(sub + 0x84) *= f;
            *(f32 *)(sub + 0x94) *= f;
            g = rand_range_mp(0.9f, 1.0f);
            *(f32 *)(sub + 0x78) *= g;
            *(f32 *)(sub + 0x98) *= g;
            *(f32 *)(sub + 0x74) *= 0.4f;
            *(f32 *)(sub + 0x94) *= 0.4f;
            vec[0x20 / 4 + j * 4] = point[0] + rand_range_mp(-0.1f, 0.1f);
            vec[0x24 / 4 + j * 4] = point[1] + rand_range_mp(-0.1f, 0.1f);
            vec[0x28 / 4 + j * 4] = point[2];
            vec[0x2C / 4 + j * 4] = 1.0f;
            scroll_speed[j] = rand_range_mp(-0.02f, -0.01f);
            scroll[j] = rand_range_mp(-7.99f, 0.0f);
            flip[j] = mp_rand() % 2;
        }
        *(s32 *)(splat + 0x510) = 0;
        *(s32 *)(splat + 0x514) = 1;
        *(s32 *)(splat + 0x518) = 0;
        *(s32 *)(splat + 0x51C) = 0;
        *(u128_t_00524380 *)(splat + 0x10) = *(u128_t_00524380 *)a3;
        *(u128_t_00524380 *)splat = *(u128_t_00524380 *)normal;
        return;
    }
}
/* localdecomp:end func_L39_00524380 */

/* localdecomp:start func_L39_00524610 */
extern f32 game_spring(f32 *, f32, f32 *, f32, f32, f32);
extern s32 timer_tick(void *);

/* Updates the weapon's active splats: scrolls their textures, raises the opacity to 0.5 on a
   spring, holds it for 50 frames, then fades it out and frees the slot. */
void lava_splats_update(u8 *moby)
{
    s32 i, axis;
    u8 *splat;
    f32 *scroll_speed, *scroll, v;
    u8 *data = *(u8 **)(moby + 0x68);

    for (i = 0; i < 10; i++) {
        splat = (u8 *)(i * 0x530 + *(s32 *)(data + 0x60));
        if (*(s32 *)(splat + 0x514) != 1)
            continue;
        scroll_speed = (f32 *)(splat + 0x4F0);
        scroll = (f32 *)(splat + 0x500);
        for (axis = 0; axis < 2; axis++) {
            v = scroll[axis] + scroll_speed[axis];
            scroll[axis] = v;
            if (v <= -8.0f)
                scroll[axis] = v + 8.0f;
        }
        if (*(s32 *)(splat + 0x518) == 0) {
            game_spring((f32 *)(splat + 0x510), 0.5f, (f32 *)(splat + 0x51C), 0.0024f, 0.00024000001f, 0.024f);
            if (*(f32 *)(splat + 0x510) == 0.5f) {
                *(s32 *)(splat + 0x518) = 2;
                *(s32 *)(splat + 0x520) = 50;
            }
        } else if (*(s32 *)(splat + 0x518) == 1) {
            game_spring((f32 *)(splat + 0x510), 0.0f, (f32 *)(splat + 0x51C), 0.0024f, 0.00024000001f, 0.024f);
            if (*(f32 *)(splat + 0x510) == 0.0f)
                *(s32 *)(splat + 0x514) = 0;
        } else if (timer_tick(splat + 0x520)) {
            *(s32 *)(splat + 0x518) = 1;
        }
    }
}
/* localdecomp:end func_L39_00524610 */
