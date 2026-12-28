#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_ui_records.h"
#include "structs/globals_gameplay.h"
#include "structs/ui_types.h"

extern u8 *mp_moby_instances_us;
extern void moby_level_up(u8 *, s32 *, s32 *);
extern struct TeamCodeTable *team_code_table_l39_us[];
typedef struct {
    u8 pad[0x20C];
    MpMapScreenUpdateView *unk_20C;
} S_005DD290_t;
extern S_005DD290_t D_L39_00352A40;
extern long mp_team_base_index(u8 *);

/* localdecomp:start func_L39_005DAE18 */
#include "vu0.h"


__asm__(".extern D_L39_0024C500_005DAE18, 16");
extern s32 D_L39_0024C500_005DAE18[2];
extern s32 func_L08_004EA298(s32);
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_asin_us(f32);
extern f32 vec_distance_squared(void *, void *);
extern void vec_set_length_us(void *, void *, f32);


/* Moves the hero's map selection with the direction buttons: picks the team-owned node, or the
   team's base, that lies best in the pressed direction, scoring by distance weighted with the
   angle off that direction. */
void mp_map_move_selection_us(struct MpMapRatchet *p)
{
    vu0_v4 dir;
    vu0_v4 pos;
    vu0_v4 tgt;
    vu0_v4 d;
    s32 flag;
    s32 i;
    s32 best;
    s32 alt;
    f32 bestScore;
    u32 b;

    qzero(&dir);
    b = ((MpMapRatchetUnk2534 *)p->unk_2534)->buttons;
    if (b & 0x4000) {
        dir.y = 1.0f;
    } else if (b & 0x1000) {
        dir.y = -1.0f;
    }
    b = ((MpMapRatchetUnk2534 *)p->unk_2534)->buttons;
    if (b & 0x8000) {
        dir.x = -1.0f;
    } else if (b & 0x2000) {
        dir.x = 1.0f;
    }
    flag = 0;
    if (dir.x != 0.0f || dir.y != 0.0f) {
        flag = 1;
    }
    qzero(&pos);
    mp_map_selection_position(p, &pos.x, &pos.y);
    if (flag) {
        D_L39_0024C500_005DAE18[p->unk_24C9] = 12;
    }
    if (!flag && func_L08_004EA298(((MpMapMoveSelectionView *)p->selection)->unk_C64) == 0) {
        return;
    }
    if (flag) {
        vec_set_length_us(&dir, &dir, 1.0f);
    }
    bestScore = 100000.0f;
    best = -1;
    alt = -1;
    for (i = 0; i < 8; i++) {
        MpMapScreenUpdateView *e;
        s32 k;
        u8 *m;
        if (i == ((MpMapMoveSelectionView *)p->selection)->unk_C64) {
            continue;
        }
        e = D_L39_00352A40.unk_20C;
        k = e->unk_60[i];
        if (k < 0) {
            continue;
        }
        if (e->unk_A8[i] != p->team) {
            continue;
        }
        m = mp_moby_instances_us + (k << 8);
        if (func_L08_004EA298(i) != 0) {
            continue;
        }
        qzero(&tgt);
        moby_level_up(m, (s32 *)&tgt.x, (s32 *)&tgt.y);
        vec_sub_ab(&d, &tgt, &pos);
        vec_set_length_us(&d, &d, 1.0f);
        {
            f32 dot = vec3_dot_us(&dir, &d);
            if (dot > 0.0f || !flag) {
                f32 a = fabs_asm(1.5707964f - fast_asin_us(dot));
                f32 dist = vec_distance_squared(&pos, &tgt);
                f32 score;
#ifdef VERSION_KR
                a *= 10000.0f;
                score = dist * 100.0f + dist * a;
#else
                dist *= 100.0f;
                a *= 100.0f;
                score = dist + dist * a;
#endif
                if (best == -1 || score < bestScore) {
                    bestScore = score;
                    best = i;
                }
            }
        }
    }
    if (((MpMapMoveSelectionView *)p->selection)->unk_C60 == -1) {
        s32 j = ((s32 (*)(u8 *))mp_team_base_index)(p);
        u8 *m = mp_moby_instances_us + (((MpMapScreenUpdateView *)team_code_table_l39_us[0])->unk_40[j] << 8);
        qzero(&tgt);
        moby_level_up(m, (s32 *)&tgt.x, (s32 *)&tgt.y);
        vec_sub_ab(&d, &tgt, &pos);
        vec_set_length_us(&d, &d, 1.0f);
        {
            f32 dot = vec3_dot_us(&dir, &d);
            if (dot > 0.0f) {
                f32 a = fabs_asm(1.5707964f - fast_asin_us(dot));
                f32 dist = vec_distance_squared(&pos, &tgt);
                f32 score;
#ifdef VERSION_KR
                a *= 10000.0f;
                score = dist * 100.0f + dist * a;
#else
                dist *= 100.0f;
                a *= 100.0f;
                score = dist + dist * a;
#endif
                if (best == -1 || score < bestScore) {
                    alt = j;
                    best = -1;
                }
            }
        }
    }
    if (func_L08_004EA298(((MpMapMoveSelectionView *)p->selection)->unk_C64) != 0) {
        ((MpMapMoveSelectionView *)p->selection)->unk_C64 = -1;
        ((MpMapMoveSelectionView *)p->selection)->unk_C60 = alt;
    }
    if (best != -1) {
        ((MpMapMoveSelectionView *)p->selection)->unk_C64 = best;
        ((MpMapMoveSelectionView *)p->selection)->unk_C60 = -1;
    } else if (alt != best) {
        ((MpMapMoveSelectionView *)p->selection)->unk_C64 = best;
        ((MpMapMoveSelectionView *)p->selection)->unk_C60 = alt;
    }
}
/* localdecomp:end func_L39_005DAE18 */
