#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/render_types.h"

/* localdecomp:start func_L39_0059F0B8 */
typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 *unk_0C;
    /* 0x10 */ u8 pad10[0x30 - 0x10];
} PointLightPieceListsMp;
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
    if (lists->unk_0C) {
        light_pieces_release_ties(lists->unk_0C + lists->unk_00, lists->unk_0C + lists->unk_00 + lists->unk_02, light_index);
        if (*mp_local_player_count >= 2) {
            for (i = 1; i < *mp_local_player_count; i++) {
                s16 *p = lists->unk_0C + lists->unk_00;
                LitTieBoundsMp *dst = tie_bounds_views[i];
                for (j = 0; j < lists->unk_02; j++) {
                    dst[*p].unk_1A = tie_bounds[*p].unk_1A;
                    p++;
                }
            }
        }
        lists->unk_00 = 0;
        lists->unk_02 = 0;
        light_pieces_release_shrubs(lists->unk_0C + lists->unk_04, lists->unk_0C + lists->unk_04 + lists->unk_06, light_index);
        lists->unk_04 = 0;
        lists->unk_06 = 0;
        light_pieces_release_tfrags(lists->unk_0C + lists->unk_08, lists->unk_0C + lists->unk_08 + lists->unk_0A, light_index);
        lists->unk_08 = 0;
        lists->unk_0A = 0;
    }
}
/* localdecomp:end func_L39_0059F0B8 */
