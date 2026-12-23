#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    char pad0[0xC];
    void *buf;
    int used;
    char pad14[0x30 - 0x14];
} PointLightPieceList;
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 sphere[4];
} PointLight;

/* localdecomp:start func_L39_0059EA90 */
extern s32 *local_player_count_ptr;
__asm__(".extern D_00241120, 16");
extern PointLightPieceList point_light_piece_lists_mp[];
extern PointLight point_lights[];
extern char point_light_piece_buffers_mp[][0x400];
extern void zero_qwords(void *, s32);

/* Adds a point light at pos with the given radius, its color taken from the packed bytes of
   color (128 is 1.0). Returns the light's index, or -1 with more than one player or when all 8
   are in use. */
s32 point_light_add_rgb_mp(void *pos, s32 color, f32 radius, f32 intensity)
{
    s32 i;
    PointLight *light;
    PointLightPieceList *slot;

    if (*local_player_count_ptr >= 2)
        return -1;
    for (i = 0; i < 8; i++) {
        if (point_light_piece_lists_mp[i].used == 0)
            break;
    }
    if (i == 8)
        return -1;
    slot = &point_light_piece_lists_mp[i];
    light = &point_lights[i];
    *(u128_t *)light->sphere = *(u128_t *)pos;
    light->sphere[3] = radius;
    light->f0 = (f32)(color & 0xFF) / 128.0f;
    light->f4 = (f32)((color >> 8) & 0xFF) / 128.0f;
    light->f8 = (f32)((color >> 16) & 0xFF) / 128.0f;
    light->fC = intensity;
    zero_qwords(slot, 0x30);
    slot->used = 1;
    slot->buf = point_light_piece_buffers_mp[i];
    return i;
}
/* localdecomp:end func_L39_0059EA90 */

/* localdecomp:start func_L39_0059EBC8 */
extern s32 *local_player_count_ptr;
__asm__(".extern D_00241120, 16");
extern PointLightPieceList point_light_piece_lists_mp[];
extern PointLight point_lights[];
extern char point_light_piece_buffers_mp[][0x400];
extern void zero_qwords(void *, s32);

/* Adds a point light at pos with radius a and color components c, d and e. Returns the light's
   index, or -1 with more than one player or when all 8 are in use. */
s32 point_light_add_mp(void *pos, f32 radius, f32 intensity, f32 red, f32 green, f32 blue)
{
    s32 i;
    PointLight *light;
    PointLightPieceList *slot;

    if (*local_player_count_ptr >= 2)
        return -1;
    for (i = 0; i < 8; i++) {
        if (point_light_piece_lists_mp[i].used == 0)
            break;
    }
    if (i == 8)
        return -1;
    slot = &point_light_piece_lists_mp[i];
    light = &point_lights[i];
    *(u128_t *)light->sphere = *(u128_t *)pos;
    light->sphere[3] = radius;
    light->f0 = red;
    light->f4 = green;
    light->f8 = blue;
    light->fC = intensity;
    zero_qwords(slot, 0x30);
    slot->used = 1;
    slot->buf = point_light_piece_buffers_mp[i];
    return i;
}
/* localdecomp:end func_L39_0059EBC8 */
