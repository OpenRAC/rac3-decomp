#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/globals_render.h"

/* localdecomp:start func_L01_00425198 */

extern struct LightPieceLists light_piece_lists[];
extern void light_pieces_release_tfrags(u16 *, u16 *, s32);

/* For each of the 8 point lights that has a piece list buffer, removes the light from the pieces
   on its third list and empties that list. */
void light_third_lists_release(void) {
    struct LightPieceLists *light = light_piece_lists;
    s32 i;

    for (i = 0; i < 8; i++, light++) {
        if (light->unk_10 != 0 && light->unk_0C != 0) {
            u16 *list = (u16 *)light->unk_0C + light->unk_08;
            light_pieces_release_tfrags(list, list + light->unk_0A, i);
            light->unk_08 = 0;
            light->unk_0A = 0;
        }
    }
}
/* localdecomp:end func_L01_00425198 */
