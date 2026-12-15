/* 2026-12-15: rac3-decomp #268 put this draft, unchanged, in src/. The full build at d1b82739 with stock wibo
 * 1.2.0 (box2) gave 20 different words in it at level 39, PAL (+0x3B8) and NTSC-U, so it is a draft again. */
/* k9 b13 retake4 (2026-12-10, released; draft unchanged, 20 under stock wibo): why no C spelling can fix this, read
 * from the 2.9-ee loop.c (~/RACSwarm/permute-rac2/cwork/src/gcc/loop.c, 2.9-ee-991111b). scan_loop sizes
 * reg_single_usage once per loop: nregs = max_reg_num () + loop_mems_idx + 16 (line 750), zeroed, filled by
 * count_loop_regs_set. strength_reduce's biv-increment conversion (lines 4163-4200) then makes one gen_reg_rtx per
 * converted increment and grows set_in_loop / n_times_set / may_not_optimize but NOT reg_single_usage. Those new
 * registers are the DEST_REG givs that combine_givs (line 6922) tests: `single_use = reg_single_usage[REGNO
 * (g1->dest_reg)]; if (single_use && single_use != const0_rtx) continue;`. In bounds the entry is always 0 (the new
 * reg was never counted), so g1 may combine: that is what stock wibo gives for the overflowing ones too. Retail
 * skipped them, which only a non-zero read past the array does (Windows HeapAlloc: the next block's header). The
 * main loop's inner body converts 16 data++ and 4 p++ increments (about 20 new regs) against a slack of
 * loop_mems_idx + 16 (loop_mems_idx is small: (mem:QI data) and (mem:DI p)), so the last few overflow.
 * Consequences: (1) making the array bigger (more loop MEMs, fewer conversions) only brings the giv in bounds and
 * reads 0, the wibo result; (2) no source pseudo plays that role, since the givs are loop.c's own registers;
 * (3) a host-independent result would need the varray (16 + 4 * nregs bytes) in the CRT small-block heap
 * (<= 1016 bytes, nregs <= 250), far below this function's pseudo count. So this stays toolchain work
 * (a HeapAlloc-faithful wibo, or a wrapper that pads calloc'd blocks with non-zero bytes), as a3/b2 said. */
/* c9 (2026-12-07): compiled inside its owner file (src/levels/39_multiplayer_menu/L39_004ECE38.c with this draft in
 * place of the INCLUDE_ASM, so the functions before it run through the same cc1 first), wibo gives the same assembly
 * as for the draft alone (labels renumbered): the heap left by the earlier functions does not change the result. */
/* c7 (2026-12-06): this draft, unchanged, is MATCH when the 2.9-ee driver runs on Windows itself or under Wine, and 20
 * under stock wibo 1.2.0. tools/check.py with the file's line (@ee29 @eeas): the driver and cc1 run natively on Windows 10
 * (WSL interop; the assembly then assembled as usual) give MATCH in three runs of three; UYA_EE29_RUNNER=wine gives
 * MATCH; wibo gives 20. Every other remaining draft compiles to the same bytes natively and under wibo (with its file's
 * line, or with -mvu0-use-vf0-vf2 @ps2as for the 18 that need it; the two @ee296 drafts were not compared), so this is
 * the only one whose bytes depend on the heap under the compiler. */
/* r2g (2026-11-30, stock wibo, no closer): the main block loop through a block-scoped `pp = p` walker with c->block(c, p, 64) (211), and p[0..3] stores with one `p += 4` per pass (139); the draft stays 20. Still toolchain work (the HeapAlloc-faithful wibo). */
#include "common.h"

/* func_L39_004ED888 (PR #169, gelatinous-bullion, 2026-11-28): OpenSSL 0.9.x SHA1_Update, the public
   source with `p[sw] = l; sw++;` in place of `p[sw++] = l;`. It MATCHES only when the compiler runs
   under a wibo whose HeapAlloc leaves non-zero bytes after each block (#169's patch: heapAllocFromRecord
   rounds the request to 8 and fills 16 bytes of 0x5A after it); with the stock wibo everyone builds with
   it is 20 diff (tools/check.py, the file's @ee29 @eeas line, 2026-11-28, under LC_ALL=C and C.UTF-8).
   Why: the 2.9-ee cc1 does not grow reg_single_usage when loop.c's biv-increment conversion makes more
   than 16 new registers, and combine_givs' "single-use DEST_REG" test reads past the array. Arrays of up
   to 1016 bytes come from the static CRT's small-block heap (the same everywhere); larger ones from
   HeapAlloc, where on Windows the bytes past the block are the next block's header (non-zero) and under
   wibo's mimalloc are zero, so another giv wins the main loop's tie. The draft moves to src/ if the
   project adopts a HeapAlloc-faithful wibo (a fidelity fix for decompals/wibo).

   The closest form under the stock wibo is the earlier draft's, 2 diff, notes below: */

/* func_L39_004ED888 (first draft, fresh entry; wave 13b r31): OpenSSL 0.9.x SHA1_Update with the block
   function taken from c->block (the file's SHA1_Init func_L39_004ED820 sets it, SHA1_Final func_L39_004EE378
   calls it). 2 diff under the file's line (p10/check.py): the 4-word inner loop of the while (len >= 64)
   body. Written as OpenSSL's for (sw = SHA_LBLOCK/4; sw; sw--), ee29 keeps retail's counter (4, -1, bnez)
   but strength-reduces data differently (two data+1 givs, 20 diff). Written counting up,
   for (sw = 0; sw < 4; sw++), loop.c reverses the counter first and then picks retail's data givs
   (a3 = data+12, a2 = data+1 recomputed): everything matches except the reversed counter itself,
   "addiu t1,zero,3" and "bgez t1" where retail has "addiu t1,zero,4" and "bnez t1" (check_dbra_loop's
   GE form; retail looks like its NE form). Tried: sw <= 3, sw != 4 (370), sw += 4 to 16 (3), counter update at
   the top of the body (2), down-count forms sw > 0 / sw >= 1 / sw-- > 0 / while (sw--) / do-while / sw = 3
   down to >= 0 (20-159), comma-expression c2nl, register, declaration orders, len -= 64 moved, p[i] stores,
   data[i] reads, p = c->data moved.
   w3a (2026-11-30, macOS, stock wibo): the draft is 20 and r31's form (git show 483c9839) is now 21, not 2: its 2 depended on the same read past reg_single_usage, so no stock-wibo C form is known to be close; the up-count r31 loop with `p[sw++] = l` kept elsewhere gives 21 too. Not C work: needs the HeapAlloc-faithful wibo. */

/* localdecomp:start func_L39_004ED888 */
/* OpenSSL 0.9.x SHA1_Update (sha_dgst.c, public source); ULONG is u64.
   The main block loop's pointer choice depends on the 2.9-ee cc1 reading past the end of
   reg_single_usage (loop.c combine_givs): on Windows the bytes after a HeapAlloc block are the next
   block's header, so it needs a wibo whose HeapAlloc leaves non-zero bytes there (stock wibo's
   mimalloc gives zeros, 20 words differ). Where that array ends depends on the function's pseudo
   count: `p[sw] = l; sw++;` (two fewer temporaries than `p[sw++] = l;`) puts it where retail's was. */
typedef struct {
    u64 h0, h1, h2, h3, h4;
    u64 Nl, Nh;
    u64 data[16];
    s32 num;
    void (*block)();
} S_004ED888;

#define c2nl_004ED888(c, l) (l = (((u64)(*((c)++))) << 24), \
                             l |= (((u64)(*((c)++))) << 16), \
                             l |= (((u64)(*((c)++))) << 8), \
                             l |= (((u64)(*((c)++)))))

void func_L39_004ED888(S_004ED888 *c, u8 *data, u64 len) {
    u64 *p;
    s32 ew, ec, sw, sc;
    u64 l;

    if (len == 0)
        return;

    l = (c->Nl + (len << 3)) & 0xffffffff;
    if (l < c->Nl)
        c->Nh++;
    c->Nh += (len >> 29);
    c->Nl = l;

    if (c->num != 0) {
        p = c->data;
        sw = c->num >> 2;
        sc = c->num & 0x03;

        if ((c->num + len) >= 64) {
            l = p[sw];
            switch (sc) {
            case 0: l = ((u64)(*(data++))) << 24;
            case 1: l |= ((u64)(*(data++))) << 16;
            case 2: l |= ((u64)(*(data++))) << 8;
            case 3: l |= ((u64)(*(data++)));
            }
            p[sw] = l;
            sw++;
            for (; sw < 16; sw++) {
                c2nl_004ED888(data, l);
                p[sw] = l;
            }
            len -= (64 - c->num);

            c->block(c, p, 64);
            c->num = 0;
        } else {
            c->num += (s32)len;
            if ((sc + len) < 4) {
                l = p[sw];
                switch (sc) {
                case 0: l = ((u64)(*(data++))) << 24;
                    if (--len == 0) break;
                case 1: l |= ((u64)(*(data++))) << 16;
                    if (--len == 0) break;
                case 2: l |= ((u64)(*(data++))) << 8;
                }
                p[sw] = l;
            } else {
                ew = (c->num >> 2);
                ec = (c->num & 0x03);
                l = p[sw];
                switch (sc) {
                case 0: l = ((u64)(*(data++))) << 24;
                case 1: l |= ((u64)(*(data++))) << 16;
                case 2: l |= ((u64)(*(data++))) << 8;
                case 3: l |= ((u64)(*(data++)));
                }
                p[sw] = l;
                sw++;
                for (; sw < ew; sw++) {
                    c2nl_004ED888(data, l);
                    p[sw] = l;
                }
                if (ec) {
                    l = 0;
                    data += ec;
                    switch (ec) {
                    case 3: l = ((u64)(*(--data))) << 8;
                    case 2: l |= ((u64)(*(--data))) << 16;
                    case 1: l |= ((u64)(*(--data))) << 24;
                    }
                    p[sw] = l;
                }
            }
            return;
        }
    }

    p = c->data;
    while (len >= 64) {
        for (sw = 16 / 4; sw; sw--) {
            c2nl_004ED888(data, l); *(p++) = l;
            c2nl_004ED888(data, l); *(p++) = l;
            c2nl_004ED888(data, l); *(p++) = l;
            c2nl_004ED888(data, l); *(p++) = l;
        }
        p = c->data;
        c->block(c, p, 64);
        len -= 64;
    }
    ec = (s32)len;
    c->num = ec;
    ew = (ec >> 2);
    ec &= 0x03;

    for (sw = 0; sw < ew; sw++) {
        c2nl_004ED888(data, l);
        p[sw] = l;
    }
    l = 0;
    data += ec;
    switch (ec) {
    case 3: l = ((u64)(*(--data))) << 8;
    case 2: l |= ((u64)(*(--data))) << 16;
    case 1: l |= ((u64)(*(--data))) << 24;
    }
    p[sw] = l;
}
/* localdecomp:end func_L39_004ED888 */
