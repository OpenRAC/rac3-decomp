#include "common.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00186A78(s32 *, f32 *, s32, s32, const f32 *, const f32 *, s32,
                          const f32 *, const f32 *, s32, const s32 *);
/* --- end of declarations from other files --- */

extern void func_00186F30(u32, const f32 *, u32, f32 *);
extern void func_00186D90(const f32 *in, const f32 *table, s32 index, f32 *out);
extern s32 func_00186E58(const s32 *list, s32 length, s32 value);
extern s32 func_00186EC0(const f32 *, const f32 *, s32);
extern void func_00186DE0(const f32 *in, const f32 *table, s32 index, f32 *out);
void func_00186C68(const f32 *point, const f32 *table, s32 count, s32 *nearest, s32 k);
extern const f32 D_00240960 __attribute__((section(".data")));
extern const f32 D_00240964 __attribute__((section(".data")));

/* localdecomp:start func_00186A78 */
/* Two-stage vector quantization of one 2D point: the `candidates` coarse entries nearest to it, each
 * refined by the fine codebook (the special one for coarse codes in `list`) in the frame its rotation
 * gives; keeps the coarse/fine pair whose reconstruction is nearest and writes that reconstruction
 * back into the point. */
void func_00186A78(s32 *codes, f32 *point, s32 candidates, s32 coarseCount, const f32 *coarse,
                   const f32 *rotation, s32 fineCount, const f32 *regular, const f32 *special,
                   s32 specialCount, const s32 *list)
{
    s32 nearest[4];
    f32 center[2];
    f32 offset[2];
    f32 local[4];
    f32 bestCenter[2];
    f32 best = D_00240960;
    const f32 *fine;
    s32 i;
    s32 code;
    s32 fineCode;
    f32 distance;

    func_00186C68(point, coarse, coarseCount, nearest, candidates);
    for (i = 0; i < candidates; i++) {
        code = nearest[i];
        func_00186F30(code, coarse, coarseCount, center);
        offset[0] = point[0] - center[0];
        offset[1] = point[1] - center[1];
        func_00186D90(offset, rotation, code, local);
        fine = func_00186E58(list, specialCount, code) == 1 ? special : regular;
        fineCode = func_00186EC0(local, fine, fineCount);
        func_00186F30(fineCode, fine, fineCount, local);
        func_00186DE0(local, rotation, code, offset);
        center[0] += offset[0];
        center[1] += offset[1];
        distance = dist2_asm(point, center);
        if (distance < best) {
            best = distance;
            codes[0] = code;
            codes[1] = fineCode;
            bestCenter[0] = center[0];
            bestCenter[1] = center[1];
        }
    }
    point[0] = bestCenter[0];
    point[1] = bestCenter[1];
}
/* localdecomp:end func_00186A78 */
LINKER_REMNANT("asm/mp_core/remnants", func_00186C60);
/* localdecomp:start func_00186C68 */
/* The indices of the k (at most 4) entries of `table` nearest to `point`, nearest first. */
void func_00186C68(const f32 *point, const f32 *table, s32 count, s32 *nearest, s32 k)
{
    f32 distances[4];
    s32 i;
    s32 j;
    f32 distance;

    for (i = 0; i < k; i++) {
        nearest[i] = 0;
        distances[i] = D_00240964;
    }
    for (i = 0; i < count; i++) {
        distance = dist2_asm(point, table);
        table += 2;
        if (distance < distances[k - 1]) {
            j = k - 1;
            while (j > 0 && distance <= distances[j - 1]) {
                distances[j] = distances[j - 1];
                nearest[j] = nearest[j - 1];
                j--;
            }
            distances[j] = distance;
            nearest[j] = i;
        }
    }
}
/* localdecomp:end func_00186C68 */
