#include "common.h"

/* localdecomp:start func_L39_005DC338 */
typedef struct { f32 f[4]; } V_005DC338 __attribute__((aligned(16)));
typedef struct { V_005DC338 lo, hi; } S_005DC338;
extern S_005DC338 D_L39_0049A020[];
extern s32 D_L39_002412DC;

/* Converts a world x, y position into map screen coordinates between 0 and 1, using the bounding
   box of the current level (one of the first seven entries of the table). */
void func_L39_005DC338(f32 *position, f32 *out_x, f32 *out_y) {
    V_005DC338 lo, hi;
    s32 level_index = D_L39_002412DC % 10;
    if (level_index >= 7) level_index = 0;
    lo = *(V_005DC338 *)((u8 *)D_L39_0049A020 + level_index * 32);
    hi = ((V_005DC338 *)((u8 *)D_L39_0049A020 + level_index * 32))[1];
    *out_x = (position[0] - lo.f[0]) / (hi.f[0] - lo.f[0]);
    *out_y = (position[1] - lo.f[1]) / (hi.f[1] - lo.f[1]);
    *out_x = *out_x * 0.8f;
    *out_y = (0.35f - *out_y * 0.7f) + 0.35f;
    *out_x = *out_x + 0.0999999940f;
    *out_y = *out_y + 0.169999987f;
    if (*out_x > 1.0f) *out_x = 1.0f;
    if (*out_x < 0.0f) *out_x = 0.0f;
    if (*out_y > 1.0f) *out_y = 1.0f;
    if (*out_y < 0.0f) *out_y = 0.0f;
}
/* localdecomp:end func_L39_005DC338 */
