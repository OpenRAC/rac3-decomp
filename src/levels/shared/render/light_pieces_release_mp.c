#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0059F0B8 */
typedef struct { s16 f0; s16 f2; s16 f4; s16 f6; s16 f8; s16 fA; s16 *fC; u8 pad10[0x30 - 0x10]; } PointLightPieceListsMp;
typedef struct { u8 pad0[0x1A]; u16 f1A; u8 pad1C[4]; } LitTieBoundsMp;
extern PointLightPieceListsMp point_light_piece_lists_mp[];
__asm__(".extern D_L39_00241120, 16");
__asm__(".extern D_L39_0024C9E4, 16");
extern s32 *mp_local_player_count;
extern LitTieBoundsMp *tie_bounds;
extern LitTieBoundsMp *tie_bounds_views[];
extern s32 light_pieces_release_ties(s16 *, s16 *, s32);
extern s32 light_pieces_release_shrubs(s16 *, s16 *, s32);
extern void light_pieces_release_tfrags(s16 *, s16 *, s32);

/* Calls the removal routine of each kind on a point light's three piece lists, then empties the
   lists. Does nothing without a buffer. */
void light_pieces_release_mp(s32 light_index) {
    PointLightPieceListsMp *lists = &point_light_piece_lists_mp[light_index];
    s32 i;
    s32 j;
    if (lists->fC) {
        light_pieces_release_ties(lists->fC + lists->f0, lists->fC + lists->f0 + lists->f2, light_index);
        if (*mp_local_player_count >= 2) {
            for (i = 1; i < *mp_local_player_count; i++) {
                s16 *p = lists->fC + lists->f0;
                LitTieBoundsMp *dst = tie_bounds_views[i];
                for (j = 0; j < lists->f2; j++) {
                    dst[*p].f1A = tie_bounds[*p].f1A;
                    p++;
                }
            }
        }
        lists->f0 = 0;
        lists->f2 = 0;
        light_pieces_release_shrubs(lists->fC + lists->f4, lists->fC + lists->f4 + lists->f6, light_index);
        lists->f4 = 0;
        lists->f6 = 0;
        light_pieces_release_tfrags(lists->fC + lists->f8, lists->fC + lists->f8 + lists->fA, light_index);
        lists->f8 = 0;
        lists->fA = 0;
    }
}
/* localdecomp:end func_L39_0059F0B8 */
