#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/render_types.h"

/* localdecomp:start func_L39_0059EEB8 */
typedef struct {
    vu0_q q;
} V_0059EEB8;
typedef struct {
    s16 unk_00;
    s16 offset;
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
    s16 *buf;
    s32 used;
    char pad14[0x30 - 0x14];
} PointLightPieceListsMp;
typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    V_0059EEB8 unk_10;
} PointLightMp;

extern s32 *local_player_count_ptr;
__asm__(".extern D_00241120, 16");
extern PointLightPieceListsMp point_light_piece_lists_mp[];
extern PointLightMp point_lights[];
extern LitTieBoundsMp *tie_bounds_views[];
extern LitTieBoundsMp *tie_bounds;
__asm__(".extern D_L39_0024C9E4, 16");
extern s16 *light_pieces_gather_ties(s16 *, s16 *, s32, void *);
extern s16 *light_pieces_gather_shrubs(s16 *, s16 *, s32, void *);
extern s16 *light_pieces_gather_tfrags(s16 *, s16 *, s32, void *);

/* Lists the world pieces that point light idx reaches, for three kinds of piece, into the
   light's 0x400-byte buffer, recording each list's start and length in halfwords. With several
   players it also copies the first list's lighting value to the other players' tables. */
void light_pieces_gather_mp(s32 light_index)
{
    PointLightPieceListsMp *lists = &point_light_piece_lists_mp[light_index];
    PointLightMp *light = &point_lights[light_index];
    V_0059EEB8 v[1];
    V_0059EEB8 *pv;
    s16 *cursor;
    s16 *end;
    s32 i;
    s32 j;

    pv = &light->unk_10;
    v[0] = *pv;
    cursor = lists->buf;
    end = cursor + 0x200;
    if (cursor < end) {
        lists->unk_00 = 0;
        cursor = light_pieces_gather_ties(cursor, end, light_index, &light->unk_10);
        lists->offset = (cursor - lists->buf);
        if (*local_player_count_ptr >= 2) {
            for (i = 1; i < *local_player_count_ptr; i++) {
                LitTieBoundsMp *dst = tie_bounds_views[i];
                s16 *p = lists->buf + lists->unk_00;
                for (j = 0; j < lists->offset; j++) {
                    s16 k = *p++;
                    dst[k].unk_1A = tie_bounds[k].unk_1A;
                }
            }
        }
        if (cursor < end) {
            lists->unk_04 = (cursor - lists->buf);
            cursor = light_pieces_gather_shrubs(cursor, end, light_index, &light->unk_10);
            lists->unk_06 = (cursor - lists->buf) - lists->unk_04;
            if (cursor < end) {
                lists->unk_08 = (cursor - lists->buf);
                cursor = light_pieces_gather_tfrags(cursor, end, light_index, &light->unk_10);
                lists->unk_0A = (cursor - lists->buf) - lists->unk_08;
            }
        }
    }
}
/* localdecomp:end func_L39_0059EEB8 */
