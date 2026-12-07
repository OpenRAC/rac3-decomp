/* p13 (2026-12-07): MATCH in plain C (the dead third test is gone from this draft) when two things hold:
 * the file's line has @ps2as, and another function is compiled before this one in the same translation unit.
 * Cause (SN ee-gcc 2.95.3 combine.c): mem_last_set is a static that combine_instructions resets only before
 * its second walk, so the first walk (the one that collects reg_nonzero_bits) starts with the previous
 * function's last store/call cuid. The first read of the state byte comes before any store or call here, so
 * with a stale mem_last_set get_last_value() rejects its MEM, the gcse copy of the byte gets unknown upper
 * bits, and the `== 2` test keeps its andi, as retail. Compiled first in its unit (this single-function file)
 * mem_last_set is 0, the bits are known 0xFF and combine drops the andi (184 raw).
 * Checked: tools/match.py --flags=@ps2as with any earlier function whose last store or call has a cuid above
 * the state read's (eight plain stores are enough; six calls are not) gives MATCH here; alone 184.
 * func_L03_003C5968 and func_L02_003B5268 (same family) matched this way in files that hold their
 * neighbours. This file is the estimate's split between src/levels/shared/ and src/levels/03_starship_phoenix/
 * (L03_003C3FE0.c holds the functions that came before it in retail's unit); it needs the maintainers' decision on
 * the layout, not a C change. */
/* s7 (2026-12-01): 7 aligned rows under '-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as' (the file needs @ps2as). From -dl / -dg (pseudos as in func_L03_003C0DD8): the first zero-extension (124) lives only in the == 0 test and chain 1's == 1 test and conflicts only with $v0, the saved user variables, 153 and the gcse copy 271; 271 (the raw byte, QImode, made by gcse) also conflicts with $v1 through chain 2's li $v1,1. Allocation order 116 119 174 124 176 271 ...: 174 (the == 2 zext) takes $v1 without overlapping 124, so 124 takes $v1 and 271 $a0. find_reg / prune_preferences cannot give retail's $a0 / $a1: retail needs something in $v1 while 124 lives, and nothing in retail's blocks shows it, so it was deleted after allocation (a dead test jump2 removes) or 174 is live early on an uninitialised path. Tried: D_001D545C_sda re-tests in three places (7), dead tests with dead-store bodies (110-290: any extra arm kills the gcse copy), one != 3 test per chain (287), chain 1's == 1 as a separate if (164), the D_00142791 test inverted (7). Form note: the goto kill is not needed, `if (D_00142791[0] != 0) { func_003C2880(o); return; }` gives the same bytes (jump2 merges the two calls). */
/* w4c (2026-11-30, nobetter): under @ps2as, the second o[0x20] chain as a switch (case 1/case 2/default return: 278) and a state local (u8 or s32) for the first chain's two tests (274); the draft's 7 stays best. */
/* func_L03_003C4A58 (Claude wave 14 r68, 2026-11-28). Replaces the earlier draft of this function (PAL C (Flavius's `nonmatching/functional/func_L03_003C4A58.c` with an `s32` `func_0039EC28`, FAM-3); before 2026-11-23 the NTSC-U draft of `func_L03_003C2C08` (in git at 115d087a)). */
/* wave 14 r68 (2026-11-28): the k6-a3 draft unchanged (vu0.h include moved inside the block). With the file's line 207 differences; with @ps2as on the line (-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as, a line text_parts.txt already has; single-function file, so the whole file takes it, no cut) 7 differences, all the register pair of the masked o[0x20] state and its raw copy (retail a0/a1, this v1/a0). RTL dumps (-dlg): global-alloc gives the masked state (pseudo 125) v1 because it does not conflict with the join's masked copy (pseudo 173, v1); retail's allocation (125 a0, copy a1, join v1) needs the join's zero_extend computed before chain 1's == 1 branch (as a gcse PRE insertion at the end of that block would), then dbr moves it into the bne delay slot as retail shows. */
#include "common.h"

/* localdecomp:start func_L03_003C4A58 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    vu0_v4 f80;
    vu0_v4 f90;
    u8 padA0[0x1DC - 0xA0];
    s16 f1DC;
    u8 pad1DE[0xC08 - 0x1DE];
    u32 fC08;
} Hero_3C4A08;

extern Hero_3C4A08 D_001A4BE0;
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern f32 D_001DED60_sda;
__asm__(".extern D_001DED60_sda, 4");
extern s32 D_001DF2DC_sda;
__asm__(".extern D_001DF2DC_sda, 4");
extern u8 D_00142795[];
__asm__(".extern D_00142795, 16");
extern f32 D_L03_001E9220[];
__asm__(".extern D_L03_001E9220, 16");
extern s32 D_L03_001DF6B8;
__asm__(".extern D_L03_001DF6B8, 16");
extern u8 D_001A4C60[];
typedef struct {
    u8 pad0[0x76];
    s16 f76;
    u8 pad78[0x98 - 0x78];
    s16 f98;
    u8 pad9A[0x9E - 0x9A];
    s16 f9E;
} S_001CCFD0;
extern S_001CCFD0 D_001CCFD0;
extern u16 D_001A7E18[];

extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern f32 func_00382538(void);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_0038CF00(void *, void *);
extern void func_L03_003C4558(u8 *);
extern f32 func_0038DAB8(f32, f32);
extern void func_L03_003C4288(u8 *);
extern void func_L01_0044EAE0(void *, void *, void *, f32, f32, f32);
extern void func_003A1798(void);
extern void func_L03_003C4850(u8 *);
extern s32 func_00382468(s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_0050FB40(s32, s32, f32);
extern s32 func_0038CAD0(void *);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_L01_003EB5E0(s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L03_003C4EE8(void *, s32);
extern void func_L01_00451F60(s32, s32, s32);
extern void func_0039EF28(void);
extern s32 func_0039EC28(s32, s32);
extern void func_L01_0041A5B0(s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern void func_003C2880(void *);

void func_L03_003C4A58(u8 *o) {
    u8 *st;
    u8 *sv;
    vu0_v4 v0;
    vu0_v4 v10;
    f32 k;
    s32 i;
    s32 one;

    st = *(u8 **)(o + 0x68);
    if (st != 0) {
        if (D_001D545C_sda != 3) {
            if (o[0x20] == 0) {
                if (D_00142795[0] != 0) {
                    goto kill;
                }
                k = 1.0f;
                *(vu0_v4 *)(st + 0x20) = *(vu0_v4 *)(o + 0x10);
                *(f32 *)(st + 0x2C) = *(f32 *)(o + 0xF8);
                v0 = *(vu0_v4 *)(o + 0x10);
                v10 = *(vu0_v4 *)(o + 0x10);
                v10.z += k;
                v0.z -= k;
                if (func_003D3CB0(&v10, &v0, 2, o, 0) != 0) {
                    *(f32 *)(o + 0x18) = D_L03_001E9220[2] + 0.5f;
                }
                *(f32 *)(o + 0xF0) = func_00382538();
                *(f32 *)(o + 0xF4) = func_00382538();
                *(f32 *)(o + 0xF8) = func_00382538();
                *(f32 *)(o + 0xFC) = func_00382538();
                *(f32 *)(st + 8) = *(f32 *)(o + 0x18);
                func_L01_004450F0(o, 1, -1);
            } else if (o[0x20] == 1) {
                if (func_0038CF00(D_001A4C60, o + 0x10) <= D_001DED60_sda) {
                    func_L03_003C4558(o);
                }
            }
            if (o[0x20] == 1) {
                *(f32 *)(o + 0xF0) = func_0038DAB8(*(f32 *)(o + 0xF0), 0.041887905f);
                *(f32 *)(o + 0xF4) = func_0038DAB8(*(f32 *)(o + 0xF4), 0.013962635f);
                *(f32 *)(o + 0xF8) = func_0038DAB8(*(f32 *)(o + 0xF8), 0.0069813174f);
                *(f32 *)(o + 0xFC) = func_0038DAB8(*(f32 *)(o + 0xFC), 0.03141593f);
                func_L03_003C4288(o);
                func_L01_0044EAE0(o, st, st + 4, 0.25f, 0.02792527f, *(f32 *)(st + 8));
                *(u16 *)(o + 0x96) = 0;
            } else if (o[0x20] == 2) {
                if (D_001CCFD0.f76 == 0 && D_001CCFD0.f9E == 3 && D_001CCFD0.f98 < 0x1B58) {
                    func_003A1798();
                }
                one = 1;
                D_L03_001DF6B8 = one;
                D_001A4BE0.f1DC = 3;
                func_L03_003C4850(o);
                *(vu0_v4 *)(o + 0x10) = D_001A4BE0.f80;
                *(vu0_v4 *)(o + 0xF0) = D_001A4BE0.f90;
                if (o[0x42] == one) {
                    if (o[0x60] & 2) {
                        if (o[0x43] != 0) {
                            func_003C3A10(o, 0, 0, 0);
                        }
                        o[0x31] = 0;
                        *(u16 *)(o + 0x34) |= 1;
                        for (i = 3; i >= 0; i--) {
                            func_L03_003C4288(o);
                        }
                    }
                }
                if (D_001A4BE0.fC08 & 2) {
                    func_L01_0050FB40(0, 0, 25.0f);
                }
                if (o[0x42] == 0) {
                    if (func_0038CAD0(st + 0x7C) != 0) {
                        D_001DF2DC_sda = 0;
                        func_L01_004F50C8(&D_001A4BE0.f80, &D_001A4BE0.f90, 0, 0);
                        func_L01_003EB5E0(0, 0);
                        func_003A52A0(0, 0, o);
                        func_L03_003C4EE8(o + 0x10, 10);
                        func_L01_00451F60(0x12AC, 417, 0);
                        D_00142795[0] = 1;
                        func_0039EF28();
                        func_0039EC28(0, -1);
                        sv = (u8 *)D_001A7E18;
                        if (*(u16 *)(sv + 0xC540) == 0) {
                            func_L01_0041A5B0(0x1070, 0xDF);
                        }
                        *(s32 *)(o + 0x98) = 0;
                        *(u16 *)(o + 0x34) = (*(u16 *)(o + 0x34) | 0x41) & 0xEFFF;
                        func_L01_004AA7E8(o, 1);
                    kill:
                        func_003C2880(o);
                    }
                }
            }
        } else if (o[0x20] == 0) {
            o[0x20] = 1;
            if (D_00142795[0] == 0) {
                *(s32 *)(o + 0x98) = 0;
                *(u16 *)(o + 0x34) = (*(u16 *)(o + 0x34) | 0x41) & 0xEFFF;
                func_L01_004AA7E8(o, 1);
            } else {
                *(f32 *)(o + 0xF4) = func_0038DAB8(*(f32 *)(o + 0xF4), 1.5707964f);
                *(f32 *)(o + 0x18) = *(f32 *)(o + 0x18) + 0.35f;
                *(u16 *)(o + 0x34) &= 0xFFBE;
                *(u16 *)(o + 0x34) |= *(u16 *)(*(u8 **)(o + 0x24) + 0x44) & 0x1000;
                *(s32 *)(o + 0x98) = *(s32 *)(*(u8 **)(o + 0x24) + 0x10);
            }
        }
    }
}
/* localdecomp:end func_L03_003C4A58 */
