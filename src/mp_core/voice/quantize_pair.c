#include "common.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern f32 voice_level_at(f32 *, s32, s32);
extern void voice_quantize_pair(s32 *, f32 *, s32, s32, const f32 *, const f32 *, s32,
                          const f32 *, const f32 *, s32, const s32 *);
/* --- end of declarations from other files --- */

extern void voice_read_pair(u32, const f32 *, u32, f32 *);
extern void voice_rotate_residual(const f32 *in, const f32 *table, s32 index, f32 *out);
extern s32 voice_is_special_center(const s32 *list, s32 length, s32 value);
extern s32 voice_nearest_pair(const f32 *, const f32 *, s32);
extern void voice_unrotate_residual(const f32 *in, const f32 *table, s32 index, f32 *out);
void voice_nearest_pairs(const f32 *point, const f32 *table, s32 count, s32 *nearest, s32 k);
extern const f32 voice_pair_error_limit __attribute__((section(".data")));
extern const f32 voice_nearest_error_limit __attribute__((section(".data")));

/* localdecomp:start voice_quantize_pair */
/* voice_quantize_pair: Choose the closest reconstruction of point from the two codebooks. Try the
 * nearest candidates among coarseCount entries in coarse. Use rotation to align each residual and
 * list to select special or regular, with specialCount or fineCount entries. Write both indices
 * to codes and replace point with the reconstruction. */
void voice_quantize_pair(s32 *codes, f32 *point, s32 candidates, s32 coarseCount, const f32 *coarse,
                   const f32 *rotation, s32 fineCount, const f32 *regular, const f32 *special,
                   s32 specialCount, const s32 *list)
{
    s32 nearest[4];
    f32 center[2];
    f32 offset[2];
    f32 local[4];
    f32 bestCenter[2];
    f32 best = voice_pair_error_limit;
    const f32 *fine;
    s32 candidate;
    s32 coarseCode;
    s32 fineCode;
    f32 distance;

    voice_nearest_pairs(point, coarse, coarseCount, nearest, candidates);
    for (candidate = 0; candidate < candidates; candidate++) {
        coarseCode = nearest[candidate];
        voice_read_pair(coarseCode, coarse, coarseCount, center);
        offset[0] = point[0] - center[0];
        offset[1] = point[1] - center[1];
        voice_rotate_residual(offset, rotation, coarseCode, local);
        fine = voice_is_special_center(list, specialCount, coarseCode) == 1 ? special : regular;
        fineCode = voice_nearest_pair(local, fine, fineCount);
        voice_read_pair(fineCode, fine, fineCount, local);
        voice_unrotate_residual(local, rotation, coarseCode, offset);
        center[0] += offset[0];
        center[1] += offset[1];
        distance = dist2_asm(point, center);
        if (distance < best) {
            best = distance;
            codes[0] = coarseCode;
            codes[1] = fineCode;
            bestCenter[0] = center[0];
            bestCenter[1] = center[1];
        }
    }
    point[0] = bestCenter[0];
    point[1] = bestCenter[1];
}
/* localdecomp:end voice_quantize_pair */
LINKER_REMNANT("asm/mp_core/remnants", func_00186C60);
/* localdecomp:start voice_nearest_pairs */
/* voice_nearest_pairs: Rank count pairs in table by squared distance to point. Write the k
 * closest indices to nearest in order, up to four. */
void voice_nearest_pairs(const f32 *point, const f32 *table, s32 count, s32 *nearest, s32 k)
{
    f32 distances[4];
    s32 pairIndex;
    s32 rank;
    f32 distance;

    for (pairIndex = 0; pairIndex < k; pairIndex++) {
        nearest[pairIndex] = 0;
        distances[pairIndex] = voice_nearest_error_limit;
    }
    for (pairIndex = 0; pairIndex < count; pairIndex++) {
        distance = dist2_asm(point, table);
        table += 2;
        if (distance < distances[k - 1]) {
            rank = k - 1;
            while (rank > 0 && distance <= distances[rank - 1]) {
                distances[rank] = distances[rank - 1];
                nearest[rank] = nearest[rank - 1];
                rank--;
            }
            distances[rank] = distance;
            nearest[rank] = pairIndex;
        }
    }
}
/* localdecomp:end voice_nearest_pairs */

/* localdecomp:start voice_rotate_residual */
/* voice_rotate_residual: Use the coefficient pair at index in table to map in to local
 * coordinates in out. */
void voice_rotate_residual(const f32 *in, const f32 *table, s32 index, f32 *out)
{
    const f32 *pair = table + index * 2;

    out[0] = pair[0] * in[0] + pair[1] * in[1];
    out[1] = -pair[1] * in[0] + pair[0] * in[1];
}
/* localdecomp:end voice_rotate_residual */

/* localdecomp:start voice_unrotate_residual */
/* voice_unrotate_residual: Invert the scaled rotation at index in table and write the
 * reconstructed offset from in to out. */
void voice_unrotate_residual(const f32 *in, const f32 *table, s32 index, f32 *out)
{
    const f32 *pair = table + index * 2;
    f32 scale = pair[0] * pair[0] + pair[1] * pair[1];

    scale = 1.0f / scale;

    out[0] = scale * (in[0] * pair[0] - in[1] * pair[1]);
    out[1] = scale * (in[1] * pair[0] + in[0] * pair[1]);
}
/* localdecomp:end voice_unrotate_residual */

/* localdecomp:start voice_is_special_center */
/* voice_is_special_center: Return 1 if value occurs among length indices in list, otherwise 0. */
s32 voice_is_special_center(const s32 *list, s32 length, s32 value)
{
    s32 i;
    s32 found = 0;

    for (i = 0; i < length; i++) {
        if (list[i] == value) {
            found = 1;
            break;
        }
    }
    return found;
}
/* localdecomp:end voice_is_special_center */

LINKER_REMNANT("asm/mp_core/remnants", func_00186EA0);

/* localdecomp:start voice_level_at */
/* voice_level_at: Return values at index, substituting entry zero when index reaches count. */
f32 voice_level_at(f32 *values, s32 count, s32 index) {
    if (index >= count) {
        index = 0;
    }
    return values[index];
}
/* localdecomp:end voice_level_at */

extern f32 voice_pair_search_limit __attribute__((section(".data")));

/* localdecomp:start voice_nearest_pair */
/* voice_nearest_pair: Return the index of the nearest of count pairs in table to point by squared
 * distance. */
s32 voice_nearest_pair(const f32 *point, const f32 *table, s32 count)
{
    f32 minimum = voice_pair_search_limit;
    s32 i;
    s32 best = 0;
    f32 delta;
    f32 distance;

    for (i = 0; i < count; i++) {
        delta = *table++ - point[0];
        distance = delta * delta;
        delta = *table++ - point[1];
        distance += delta * delta;
        if (distance < minimum) {
            minimum = distance;
            best = i;
        }
    }
    return best;
}
/* localdecomp:end voice_nearest_pair */

/* localdecomp:start voice_read_pair */
/* voice_read_pair: Copy pair index from table to out or use pair zero for an index outside count. */
void voice_read_pair(u32 index, const f32 *table, u32 count, f32 *out)
{
    if (index >= count) {
        index = 0;
    }
    table += index * 2;
    out[0] = table[0];
    out[1] = table[1];
}
/* localdecomp:end voice_read_pair */

/* localdecomp:start voice_window_symmetric */
/* voice_window_symmetric: Multiply length samples of src into dst using weights mirrored about
 * the center. */
void voice_window_symmetric(const f32 *src, const f32 *weights, f32 *dst, s32 length)
{
    const f32 *tail = src + (length - 1);
    f32 *end = dst + (length - 1);
    s32 pairs = length >> 1;

    while (pairs-- > 0) {
        *dst++ = *src++ * *weights;
        *end-- = *tail-- * *weights++;
    }
    if (length & 1) {
        *dst = *src * *weights;
    }
}
/* localdecomp:end voice_window_symmetric */
