#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0059EEB8 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t q;
} V_0059EEB8;
typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    s16 *buf;
    s32 used;
    char pad14[0x30 - 0x14];
} PointLightPieceListsMp;
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    V_0059EEB8 v10;
} PointLightMp;
typedef struct {
    u8 pad0[0x1A];
    u16 h1A;
    u8 pad1C[4];
} LitTieBoundsMp;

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

    pv = &light->v10;
    v[0] = *pv;
    cursor = lists->buf;
    end = cursor + 0x200;
    if (cursor < end) {
        lists->h0 = 0;
        cursor = light_pieces_gather_ties(cursor, end, light_index, &light->v10);
        lists->h2 = (cursor - lists->buf);
        if (*local_player_count_ptr >= 2) {
            for (i = 1; i < *local_player_count_ptr; i++) {
                LitTieBoundsMp *dst = tie_bounds_views[i];
                s16 *p = lists->buf + lists->h0;
                for (j = 0; j < lists->h2; j++) {
                    s16 k = *p++;
                    dst[k].h1A = tie_bounds[k].h1A;
                }
            }
        }
        if (cursor < end) {
            lists->h4 = (cursor - lists->buf);
            cursor = light_pieces_gather_shrubs(cursor, end, light_index, &light->v10);
            lists->h6 = (cursor - lists->buf) - lists->h4;
            if (cursor < end) {
                lists->h8 = (cursor - lists->buf);
                cursor = light_pieces_gather_tfrags(cursor, end, light_index, &light->v10);
                lists->hA = (cursor - lists->buf) - lists->h8;
            }
        }
    }
}
/* localdecomp:end func_L39_0059EEB8 */
