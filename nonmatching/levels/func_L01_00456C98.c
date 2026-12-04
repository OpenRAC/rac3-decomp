/* func_L01_00456C98 (w13g, 2026-12-03): 42 diff at all 27 places with the cut line
 * -O2 -G8 -mno-check-zero-division @ps2as -mvu0-use-vf0-vf2 + sq_ra row (74 with the file's -fopt-stack line; was 308/325).
 * Changes vs the wave-14 draft:
 * - func_L01_004566F8 called as (a, b, f32 scale, c, d, e, g): fixes the arg order at all four calls. The definition
 *   matches with scale 3rd too, and func_L01_00456910 then matches calling it directly (no cast). Proper fix: change the
 *   definition's order; here a per-caller name func_L01_004566F8_00456C98.
 * - func_L01_00456910 called with scale first (any position 0-6 gives the same bytes; definition matches with scale first).
 *   Per-caller name func_L01_00456910_00456C98. This also makes scale's live length tie height's (207/207).
 * - like the matched sibling func_L24_0043C3B0: the id path ends with its own `return out->valid;`, its two D_673C tests are
 *   `if (!D) add; else call;`, the best-target test `if (D) call; else add;`: the best tail now matches (own call kept).
 * - mode == 0 arm stores in order valid, kind, kind, target (best of all 72 store orders of both arms).
 * Left: $f21/$f22 height/scale swap (12 lines; priorities tie 3*9/207, lower pseudo = height wins; retail needs scale
 *   strictly ahead; else-path statement order, param order with ints in between, -fno-gcse: no help);
 *   mode == 0 arm local regs (kind2 v1 vs v0, hero load v0 vs v1, sw target late) and so the mode != 0 call merges into
 *   the best call's tail instead of fully into the mode == 0 call (retail). A `return out->valid;` at the end of the mode != 0 arm
 *   over-merges (376 insns) until those arm regs match. */
#include "common.h"

/* localdecomp:start func_L01_00456C98 */
typedef int Q_00456C98 __attribute__((mode(TI)));
typedef struct { Q_00456C98 pos; u8 *target; s16 valid; u8 pad16[6]; s16 kind; } Target_00456C98;
typedef struct {
    u8 pad0[0xD0];
    Q_00456C98 pos;                /* 0xD0 */
    u8 padE0[0x25C0 - 0xE0];
    u8 *moby;                      /* 0x25C0 */
    s32 state;                     /* 0x25C4 */
} H_00456C98;
extern s32 D_L01_001D6694;
extern void func_L01_00450E48(void *, void *, f32, f32, f32);
extern M_453408 *func_L01_00456910(M_453408 *source, s32 index, s32 *out, s32 team, s32 c, s32 d, s32 check, s32 g, f32 scale);
extern f32 func_L01_004566F8_00456C98(M_453408 *a, M_453408 *b, f32 scale, s32 c, s32 d, s32 e, s32 g);
extern M_453408 *func_L01_00456910_00456C98(f32 scale, M_453408 *source, s32 index, s32 *out, s32 team, s32 c, s32 d, s32 check, s32 g);
extern int func_L01_00456B40(u8 *p, u8 *q, f32 f12, f32 f13);

s32 func_L01_00456C98(u8 *obj, s32 id, void *position, s32 force, s32 mode, s32 same, s32 team, s32 option, f32 radius, f32 height, f32 scale, u8 ray, u8 extra) {
    Q_00456C98 origin[1];
    s32 kind;
    Target_00456C98 *out;
    u8 *item;
    u8 *best;
    s32 best_kind;
    s32 i;
    f32 score, distance;
    V_453408 *vars;

    if (!(*(u16 *)(obj + 0x34) & 0x20)) return 0;
    out = *(Target_00456C98 **)(*(u8 **)(obj + 0x68) + 0xC);
    if (position) origin[0] = *(Q_00456C98 *)position;
    else origin[0] = *(Q_00456C98 *)(obj + 0x10);
    out->target = ((H_00456C98 *)&D_001A4BE0)->moby;
    out->pos = ((H_00456C98 *)&D_001A4BE0)->pos;
    out->kind = 0;
    out->valid = 0;
    if (!force) {
        if (D_L01_001D6694) return 0;
        if (((H_00456C98 *)&D_001A4BE0)->state == 116) return 0;
    }
    if (id != -1) {
        item = (u8 *)func_L01_00456910_00456C98(scale, (M_453408 *)obj, id, &kind, team, mode, option, ray, extra);
        if (item) {
            if (mode) {
                if (item != ((H_00456C98 *)&D_001A4BE0)->moby
                    && !(same && *(s16 *)(item + 0xAA) == *(s16 *)(obj + 0xAA))) {
                    out->target = item;
                    out->valid = 1;
                    out->kind = *(u16 *)&kind;
                    if (item != ((H_00456C98 *)&D_001A4BE0)->moby) {
                        out->pos = *(Q_00456C98 *)(item + 0x10);
                        vars = func_00382348((M_453408 *)item);
                        if (vars) {
                            if (!D_L01_001D673C_004566F8) *(f32 *)((u8 *)out + 8) += *(f32 *)((u8 *)vars + 0x10);
                            else func_L01_00450E48(item, out, 0.0f, 0.0f, *(f32 *)((u8 *)vars + 0x10));
                        }
                    }
                }
            } else {
                if (!(same && *(s16 *)(item + 0xAA) == *(s16 *)(obj + 0xAA))) {
                    out->valid = 1;
                    out->kind = *(u16 *)&kind;
                    out->kind = *(u16 *)&kind;
                    out->target = item;
                    if (item != ((H_00456C98 *)&D_001A4BE0)->moby) {
                        out->pos = *(Q_00456C98 *)(item + 0x10);
                        vars = func_00382348((M_453408 *)item);
                        if (vars) {
                            if (!D_L01_001D673C_004566F8) *(f32 *)((u8 *)out + 8) += *(f32 *)((u8 *)vars + 0x10);
                            else func_L01_00450E48(item, out, 0.0f, 0.0f, *(f32 *)((u8 *)vars + 0x10));
                        }
                    }
                }
            }
        }
        return out->valid;
    } else {
        if (((H_00456C98 *)&D_001A4BE0)->state == 49) height = 60.0f;
        distance = 9999999.0f;
        best = 0;
        best_kind = 0;
        if (!mode) {
            item = ((H_00456C98 *)&D_001A4BE0)->moby;
            if (func_L01_00456B40(item, (u8 *)origin, radius, height)) {
                score = func_L01_004566F8_00456C98((M_453408 *)obj, (M_453408 *)item, scale, 0, 0, ray, extra);
                if (score < distance) { best = item; best_kind = 1; distance = score; }
            }
        }
        if (!mode) {
            for (i = 1; i <= D_L01_001E0180_00456270[0]; i++) {
                item = D_L01_001E001C + (D_L01_001E0180_00456270[i] << 8);
                if (item && *(s16 *)(item + 0xAA) == 203 && item[0x20] != 254 && item[0x20] != 253 && item[0x20] == 3) {
                    if (func_L01_00456B40(item, (u8 *)origin, radius, height)) {
                        score = func_L01_004566F8_00456C98((M_453408 *)obj, (M_453408 *)item, scale, mode, 0, ray, extra);
                        if (score < distance) { best = item; best_kind = 2; distance = score; }
                    }
                }
            }
        }
        for (i = 0; i < D_L01_001D6774; i++) {
            item = D_L01_001EFFE8[i];
            if (same && *(s16 *)(item + 0xAA) == *(s16 *)(obj + 0xAA)) continue;
            if (func_L01_00456B40(item, (u8 *)origin, radius, height) && item && item[0x20] != 254 && item[0x20] != 253 && item != obj) {
                score = func_L01_004566F8_00456C98((M_453408 *)obj, (M_453408 *)item, scale, mode, 0, ray, extra);
                if (score < distance) {
                    if (team) {
                        if (D_L01_001F01E8[i] != team) continue;
                        best = item; best_kind = D_L01_001F01E8[i]; distance = score;
                    } else { best = item; best_kind = 3; distance = score; }
                }
            }
        }
        if (!mode) {
            for (i = 1; i <= D_L01_001E01C0[0]; i++) {
                item = D_L01_001E001C + (D_L01_001E01C0[i] << 8);
                if (item && *(s16 *)(item + 0xAA) == 7107 && item[0x20] != 254 && item[0x20] != 253) {
                    if (func_L01_00456B40(item, (u8 *)origin, radius, height)) {
                        score = func_L01_004566F8_00456C98((M_453408 *)obj, (M_453408 *)item, scale, mode, 0, ray, extra);
                        if (score < distance) { best = item; best_kind = 4; distance = score; }
                    }
                }
            }
        }
        if (best) {
            out->valid = 1; out->kind = best_kind; out->target = best;
            if (best == ((H_00456C98 *)&D_001A4BE0)->moby) out->pos = ((H_00456C98 *)&D_001A4BE0)->pos;
            else {
                out->pos = *(Q_00456C98 *)(best + 0x10);
                vars = func_00382348((M_453408 *)best);
                if (vars) {
                    if (D_L01_001D673C_004566F8) func_L01_00450E48(best, out, 0.0f, 0.0f, *(f32 *)((u8 *)vars + 0x10));
                    else *(f32 *)((u8 *)out + 8) += *(f32 *)((u8 *)vars + 0x10);
                }
            }
        }
    }
    return out->valid;
}
/* localdecomp:end func_L01_00456C98 */
