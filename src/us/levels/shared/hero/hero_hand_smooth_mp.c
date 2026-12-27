#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_hero_records.h"
#include "vu0.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_00642048 */

extern u8 hero_value_decode_table_us[];
extern void copy_matrix_rows3_us(void *, void *);
extern void mat3_normalize_columns(void *);
extern void vec_scale_us(void *, void *, f32);
extern void matrix_to_angles_us(void *, void *);
extern f32 matrix3_difference_sum(void *a0, f32 *a, f32 *b);


/*
 * Smooths a held item's orientation: pushes attach_matrix into a 16-entry history and, when apply
 * is set, writes to the moby's angles the average of the last few entries, leaving out outliers.
 * The number of entries eases towards 5 or 11.
 */
void hero_hand_smooth_mp_us(struct ClassL39_00642048Record *g, struct HeroHandSmoothRecord *a1, void *a2, s32 a3)
{
    vu0_q acc[4];
    u32 buf[2];
    f32 score[16];
    u8 *p;
    s32 x;
    s32 n;
    s32 i, j;
    s32 k;
    s32 cnt;
    f32 max;
    long t;

    copy_matrix_rows3_us((u8 *)&g->unk_1A08[1592] + g->item_history_next * 0x30, a2);
    mat3_normalize_columns((u8 *)&g->unk_1A08[1592] + g->item_history_next * 0x30);
    g->item_history_next = (g->item_history_next + 1) % 16;
    g->unk_2354 += 1;
    if (g->unk_2354 > 16) {
        g->unk_2354 = 16;
    }
    if (a3 == 0) {
        return;
    }
    for (j = 0; j < 3; j++) {
        qzero(&acc[j]);
    }
    p = &g->unk_310[5844];
    x = 0;
    t = *p;
    if (t != 0) {
        s32 m;
        s32 kk;
        s32 nn = *p;
        u8 *b;
        s32 q;
        m = nn + 1;
        kk = ((s32)p - nn) & 7;
        b = (u8 *)buf;
        for (q = 0; q < 40; q += 5) {
            *b++ = hero_value_decode_table_us[m + ((kk + q) & 7) * 255];
        }
        buf[0] ^= (u32)p;
        buf[1] ^= buf[0];
        x = buf[1];
    }
    if ((x ^ 2) == 0) {
        g->unk_24B4 = 5;
    } else {
        g->unk_24B4 = 11;
    }
    if (g->unk_24B4 > g->unk_24B0) {
        g->unk_24B0 = g->unk_24B0 + 1;
    } else if (g->unk_24B4 < g->unk_24B0) {
        g->unk_24B0 = g->unk_24B0 - 1;
    }
    n = g->unk_24B0;
    if (n < 2) {
        n = 2;
    }
    if (g->firing != 0 && g->unk_30C < 10) {
        if (n > 3) {
            n = 3;
        }
    }
    if (g->unk_2354 < n) {
        return;
    }
    k = 0;
    for (i = 0; i < n; i++) {
        s32 r = (g->item_history_next + 15 - i) % 16;
        for (j = 0; j < n; j++) {
            if (i != j) {
                s32 r2 = (g->item_history_next + 15 - j) % 16;
                score[i] += matrix3_difference_sum(g, (f32 *)&((HeroHandHistoryView *)g)->ring[r], (f32 *)&((HeroHandHistoryView *)g)->ring[r2]);
            }
        }
    }
    max = 0.0f;
    for (i = 0; i < n; i++) {
        if (max < score[i]) {
            max = score[i];
        }
    }
    for (i = 0; i < n; i++) {
        if (max * 0.2f < score[i]) {
            k++;
        }
    }
    cnt = 0;
    for (i = 0; i < n; i++) {
        if (!(max * 0.2f < score[i]) || k <= 0 || k >= 3) {
            s32 r = (g->item_history_next + 15 - i) % 16;
            cnt++;
            for (j = 0; j < 3; j++) {
                vec_add_ab(&acc[j], &acc[j], &((HeroHandHistoryView *)g)->ring[r].row[j]);
            }
        }
    }
    for (j = 0; j < 3; j++) {
        vec_scale_us(&acc[j], &acc[j], 1.0f / (f32)cnt);
    }
    matrix_to_angles_us(acc, &a1->rotation);
}
/* localdecomp:end func_L39_00642048 */
