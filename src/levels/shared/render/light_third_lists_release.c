#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00425198 */
typedef struct {
    u8 pad0[8];
    s16 x8;
    s16 xA;
    u16 *xC;
    s32 x10;
    u8 pad1[0x1C];
} PointLightPieceLists;

extern PointLightPieceLists light_piece_lists[];
extern void light_pieces_release_tfrags(u16 *, u16 *, s32);

/* For each of the 8 point lights that has a piece list buffer, removes the light from the pieces
   on its third list and empties that list. */
void light_third_lists_release(void) {
    PointLightPieceLists *light = light_piece_lists;
    s32 i;

    for (i = 0; i < 8; i++, light++) {
        if (light->x10 != 0 && light->xC != 0) {
            u16 *list = light->xC + light->x8;
            light_pieces_release_tfrags(list, list + light->xA, i);
            light->x8 = 0;
            light->xA = 0;
        }
    }
}
/* localdecomp:end func_L01_00425198 */
