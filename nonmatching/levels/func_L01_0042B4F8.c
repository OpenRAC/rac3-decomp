/* func_L01_0042B4F8 (Claude wave 14 r62, 2026-11-28). First draft kept here. */
/* PAL near miss (wave 14 r62, first draft of a fresh entry): func_L01_0042B4F8, the level loader's setup
 * (GS register packets for the level textures, the texture address tables, object lists). Written from
 * nonmatching/functional/func_L01_0042B4F8.c inside one block: 824 differences with the file's line
 * (tools/check.py / p10 check, first placement), 790 words against retail's 831.
 * Changed against the functional C: the texture-address helper is a static __inline__ using vu0.h's
 * plzcw_asm, `base + off + ((30 - plzcw(w)) << 28)`, as retail computes it (plzcw, subu from 0x1E, sll 28),
 * instead of a bit loop and a separate static function.
 * Left: nearly everything below the prologue: register allocation and the 64-bit GS packet constants
 * (retail builds them with ori/dsll/dsll32 chains in t1..t4), the order of the packet stores, and about 40
 * missing words.
 *
 * w7b (2026-11-30): retail's 64-bit constant chains (ori 0x8000; dsll 0x14; ori 0x8000; dsll 0x13; ori 0x4000
 * for 0x0040000400004000) are Ps2EeAs's dli expansion, not GNU as's (lui/ori/dsll32/ori): with @ps2as added to
 * L01_0042B4F8.c's line ('-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as') this draft is 821 words against
 * 831, 396 masked rows (was 792 words, 440), and the file's five C functions (0042C1F8, 0042C278, 0042C370,
 * 0042C3C0, 0042C458) all still MATCH under that line at level 01. D_001D4B50 and D_001D545C as unsized
 * arrays read [0] (retail loads both with lui). Left: retail keeps flag and arg2 in their stack homes (sw a0,
 * 0($sp); lw v0, 0($sp) before each test), the loader state pointer in s1 (here s7), the order of the packet
 * stores (retail [0], [2], [1] for D_L01_001DFE90, then [2], [1], [0] for D_L01_001DFEA8).
 *
 * w10c (2026-12-02): 812 -> 483 diff (check.py, '... @ps2as' line; 274 lines by an aligned diff, 832 words vs
 * 831), the same 483 at all 34 places; 788 under the file's current line without @ps2as. What closed it:
 * - D_L01_001EA940 read/written directly (no `L` pointer): retail rematerializes its address per block.
 * - `base = D.w18` between the two `if (flag)` tests (stops jump threading, base read in the beqz slot).
 * - The four texture loops: entries as a 16-byte struct indexed, bound = the $gp count just stored
 *   (loop reversal, a0..a3 temps); loop 1 reads D.w2C too (cse gives base + w60). D_0016C690.q copy via an
 *   aligned(16) struct (lq/sq).
 * - `base + size` written only inside the align (gcse PRE hoists it to after loop 1 and spills it, as retail);
 *   no tabEnd variable. `base` is the running load pointer: reused for the aligned tails (retail s3 both).
 * - TEX0 packet words written field by field (tbp | tbw<<14 | psm<<20 | tw<<26 | th<<30 | tcc<<34 | cbp<<37
 *   | cld<<61), the stores [0],[1],[2] for both packets.
 * - Loop A: scoped `addr` for the first argument (a0, movn) -> the 64-bit constants are hoisted (fp, s7).
 *   D_L01_001D6D10_sda[4] + .extern 4 (gp address).
 * - `D_0016C580[7] = D_L01_001E0000++` then each use reads D_0016C580[7] again (retail's lw + lbu reloads).
 * - D_00142660 as a struct (h40, b32): its address hoisted to s1 like retail. D_001D4B90[] in .sdata
 *   ([1] = 4B94: symbol+4 stays out of the delay slot). boot = (&D_001D4B4C)[1] (precedent
 *   src/boot_elf/text/381250.c). D_L01_0021F5E0[] (lui). ~0x3FU masks (lui/ori). qzero() for the four
 *   quads, declared .sdata (la stays out of the beql slot, so D_L01_001DFF00 = 0 fills it).
 * - wA8/wB0/wB8 as if/else stores (not ?: -> movz). wB4 table: local count/data, indexed entries.
 * - The final block: Ent {s16 off, n} walking pointer + byte base copy (retail s1/s4), own loop counter `m`.
 * Left (about 30 lines of real difference, the rest register names):
 * - First copy (F3F40[4]): retail adds `base += n` before the jal (n in v0); here after (n in s0). sched1
 *   ranks the call (p=7) over the add (p=4); no C form tried moved it (dst copy, `end` var, store order).
 * - `if (D_L01_0023C500)`: retail beql filled from the target, here beqz filled from the fallthrough.
 * - Tex loop 1/2 register choice (count copy into a1 vs coalesced), the 0x1BBC40 call's arg order,
 *   reload/local registers after func_L01_00428098 (a1 vs a0/v0), loop A's F3DC0 base (s3/s5 vs s4/s5).
 */
#include "common.h"

/* localdecomp:start func_L01_0042B4F8 */
#include "vu0.h"
typedef struct { s32 w[4]; } __attribute__((aligned(16))) Q_0042B4F8;
typedef int u128_0042B4F8 __attribute__((mode(TI)));
typedef struct { s32 off; u16 w; u16 h; s32 pad[2]; } Tex_0042B4F8;
/* level file header: word fields named by their hex offset */
typedef struct {
    s32 w00, w04, w08, w0C, w10, w14, w18, w1C, w20, w24, w28, w2C, w30, w34, w38, w3C;
    s32 w40, w44, w48, w4C, w50, w54, w58, w5C, w60, w64, w68, w6C, w70, w74, w78, w7C;
    s32 w80, w84, w88, w8C, w90, w94, w98, w9C, wA0, wA4, wA8, wAC, wB0, wB4, wB8;
} Hdr_0042B4F8;
/* loader state at D_L01_001EA940 */
typedef struct {
    s32 w00, w04, w08, w0C, w10, w14, w18, w1C, w20, w24, w28, w2C, w30, w34, w38, w3C;
    s32 w40, w44, w48, w4C, w50, w54, w58, w5C, w60, w64, w68, w6C, w70, w74, w78;
} Ld_0042B4F8;
typedef struct {
    u8 *p0;
    u8 pad4[2];
    u8 b6, b7;
    u8 pad8[4];
    u8 bC, bD;
    u8 padE[0x1A];
    u8 *p28;
    u8 pad2C[0x1C];
    s32 w48[1];
} Obj_0042B4F8;
typedef struct { s16 off; s16 n; } Ent_0042B4F8;
typedef struct {
    Q_0042B4F8 q;
    s16 f10, f12, f14;
} P_0042B4F8;

extern Ld_0042B4F8 D_L01_001EA940;
extern s32 D_001D4B4C;
extern s32 D_L01_001F3F40[];
extern u8 D_L01_001DFE80[];
extern Q_0042B4F8 D_001BBC40[];
extern unsigned long D_L01_001DFE90[];
extern unsigned long D_L01_001DFEA8[];
extern s32 D_001A1ED0[];
extern s32 D_001D545C;
extern s32 D_L01_001E0E98;
extern s32 D_L01_001E000C;
extern s32 D_L01_001E0F10;
extern s32 D_L01_001E0DDC;
extern s32 D_L01_0023B700[];
extern s32 D_L01_001FFE70[];
extern s32 D_L01_00243000[];
extern s32 D_L01_002395F0[];
extern P_0042B4F8 D_0016C690;
extern s32 D_0016C580[];
extern unsigned long D_001D4BA8;
extern u8 D_L01_001D6D10_sda[4];
__asm__(".extern D_L01_001D6D10_sda, 4");
extern unsigned long D_L01_001F3DC0[];
extern s32 D_L01_001E0000;
extern s32 D_L01_00200670[];
extern Obj_0042B4F8 *D_L01_001FD180[];
extern u8 D_L01_001FDBD0[];
extern s16 D_L01_001FD9F0[];
typedef struct { u8 pad0[0x32]; u8 b32; u8 pad33[0xD]; s16 h40; } G_0042B4F8;
extern G_0042B4F8 D_00142660;
extern s32 D_L01_0021F5E0[];
extern s32 D_001D4B60;
extern s32 D_001D4B90[] __attribute__((section(".sdata")));
extern s32 D_L01_0023C500;
extern s32 D_L01_00238470;
extern s32 D_L01_001DF984;
extern u128_0042B4F8 D_L01_001DFEC0 __attribute__((section(".sdata")));
extern u128_0042B4F8 D_L01_001DFED0 __attribute__((section(".sdata")));
extern u128_0042B4F8 D_L01_001DFEE0 __attribute__((section(".sdata")));
extern u128_0042B4F8 D_L01_001DFEF0 __attribute__((section(".sdata")));
extern s32 D_L01_001DFF00;
extern s32 D_L01_001DFB80, D_L01_001DFB84, D_L01_001DFB88, D_L01_001DFB8C;
extern s32 D_L01_001D66A0, D_L01_001DFC8C;
extern s32 D_L01_001E0E94;
extern s32 D_L01_001DFB6C, D_L01_001DFB68;
extern s32 D_L01_001DFC20;
extern u8 *D_L01_001E001C;
extern u8 *D_L01_001E0020;
extern s32 D_L01_001E1078;
extern s32 D_L01_001E0DF0;

extern void func_00398E50(void);
extern void func_L01_004B32E8(void);
extern void func_0038CD28(void *, void *, s32);
extern void func_0038CC88(void *, void *, s32);
extern void func_003995A0(u8 *, s32, s32, s32 *);
extern void func_0011F0A0(s32);
extern s32 func_003A0760(s32, s32);
extern void func_00399E80(s32, s32);
extern void func_00398668(s32);
extern void func_L01_00427E58(s32);
extern void func_00399D68(s32, s32, s32, s32);
extern void func_L01_00427F18(s32 *, s32, s32 *);
extern void func_00398A88(s32);
extern void func_00399A08(s32, s32);
extern s32 func_L01_00419F70(void);
extern void func_L01_00425CD0(s32);
extern void func_L01_00426B60(Obj_0042B4F8 *, s32);
extern void func_L01_00427220(s32, s32, s32, s32);
extern void func_L01_00428090(s32, s32);
extern void func_L01_004275F8(s32, s32, s32, s32, s32);
extern void func_003985B8(s32, s32);
extern void func_L01_00425218(s32);
extern void func_00398498(s32, s32, s32, s32);
extern s32 func_L01_00428098(s32);
extern void func_L01_0042AE30(void);
extern void func_L01_0042AF50(s32);
extern void func_L01_004A3848(void);
extern void func_L01_004A35C0(void);
extern void func_L01_004004F8(u8 *);
extern void func_L01_003F1E98(s32);

/* base + offset + (index of the highest set bit of w) << 28; plzcw in retail */
static __inline__ s32 TexAddr_0042B4F8(s32 base, s32 off, u32 w) {
    return base + off + ((30 - plzcw_asm(w)) << 28);
}

s32 func_L01_0042B4F8(s32 flag, s32 arg2) {
    Hdr_0042B4F8 *h = (Hdr_0042B4F8 *)D_L01_001EA940.w0C;
    u8 *hb = (u8 *)h;
    s32 *boot = (s32 *)(&D_001D4B4C)[1]; /* D_001D4B50, as the word after D_001D4B4C (src/boot_elf/text/381250.c) */
    s32 base;
    s32 size, i, j, k, n, slot, t;
    Tex_0042B4F8 *tex;
    s32 *e;
    u8 *eb;
    if (flag != 0) func_00398E50();
    base = D_L01_001EA940.w18;
    if (flag != 0) {
        func_L01_004B32E8();
        D_L01_001F3F40[0] = 0;
        func_0038CD28(h, (void *)(boot[2] + (s32)boot), boot[3]);
        func_0038CC88(D_L01_001DFE80, &D_001BBC40[D_001D545C], 16);
        func_003995A0((u8 *)(boot[4] + (s32)boot), h->w00, h->w84, (s32 *)(hb + h->w04));
        func_0011F0A0(0);
        size = func_003A0760(boot[0x12] + (s32)boot, base);
        D_L01_001EA940.w2C = base + h->w60;
        D_L01_001DFE90[0] = (unsigned long)((D_001A1ED0[13] + h->w90 * 4) >> 8) | ((unsigned long)2 << 14)
            | ((unsigned long)0x1B << 20) | ((unsigned long)7 << 26) | ((unsigned long)7 << 30)
            | ((unsigned long)1 << 34) | ((unsigned long)((D_001A1ED0[8] + h->w94) >> 8) << 37)
            | ((unsigned long)4 << 61);
        D_L01_001DFE90[1] = 0xFFA0000000E0ULL;
        D_L01_001DFE90[2] = 0x0040000400004000ULL;
        D_L01_001DFEA8[0] = (unsigned long)((D_001A1ED0[13] + h->w98 * 4) >> 8) | ((unsigned long)1 << 14)
            | ((unsigned long)0x1B << 20) | ((unsigned long)6 << 26) | ((unsigned long)6 << 30)
            | ((unsigned long)1 << 34) | ((unsigned long)((D_001A1ED0[8] + h->w9C) >> 8) << 37)
            | ((unsigned long)4 << 61);
        D_L01_001DFEA8[1] = 0xFFA0000000E0ULL;
        D_L01_001DFEA8[2] = 0x0040000400004000ULL;
        tex = (Tex_0042B4F8 *)(hb + h->w34);
        D_L01_001E0E98 = h->w30;
        for (t = 0; t < D_L01_001E0E98; t++)
            D_L01_0023B700[t] = TexAddr_0042B4F8(D_L01_001EA940.w2C, tex[t].off, tex[t].w);
        tex = (Tex_0042B4F8 *)(hb + h->w3C);
        D_L01_001E000C = h->w38;
        for (t = 0; t < D_L01_001E000C; t++)
            D_L01_001FFE70[t] = TexAddr_0042B4F8(D_L01_001EA940.w2C, tex[t].off, tex[t].w);
        D_0016C690.q = ((Q_0042B4F8 *)tex)[h->w80];
        D_0016C690.f10 = h->w80;
        tex = (Tex_0042B4F8 *)(hb + h->w44);
        D_L01_001E0F10 = h->w40;
        for (t = 0; t < D_L01_001E0F10; t++)
            D_L01_00243000[t] = TexAddr_0042B4F8(D_L01_001EA940.w2C, tex[t].off, tex[t].w);
        tex = (Tex_0042B4F8 *)(hb + h->w4C);
        D_L01_001E0DDC = h->w48;
        for (t = 0; t < D_L01_001E0DDC; t++)
            D_L01_002395F0[t] = TexAddr_0042B4F8(D_L01_001EA940.w2C, tex[t].off, tex[t].w);
        D_L01_001EA940.w1C = base + h->w08;
        func_00399E80(D_L01_001EA940.w1C, (s32)(hb + h->w34));
        D_L01_001F3F40[2] = D_L01_001EA940.w1C;
        if (h->w0C != 0) {
            D_L01_001EA940.w20 = base + h->w0C;
            D_L01_001DFB80 = D_L01_001EA940.w20;
        } else {
            D_L01_001EA940.w20 = 0;
            D_L01_001DFB80 = 0;
        }
        if (h->w10 != 0) {
            D_L01_001EA940.w24 = base + h->w10;
            func_00398668(D_L01_001EA940.w24);
        } else {
            D_L01_001E0DF0 = 0;
            D_L01_001EA940.w24 = 0;
        }
        D_L01_001EA940.w28 = base + h->w14;
        func_L01_00427E58(D_L01_001EA940.w28);
        D_L01_001F3F40[1] = D_L01_001EA940.w28;
        eb = hb + h->w1C;
        for (i = 0; i < h->w18; i++, eb += 0x20) {
            s32 addr;
            e = (s32 *)eb;
            addr = 0;
            if (e[0] != 0) addr = base + e[0];
            if (e[2] != 0) {
                D_L01_001F3DC0[0] = (e[2] == 1) ? *(unsigned long *)((u8 *)D_0016C580 + 0x38) : D_001D4BA8;
                D_L01_001F3DC0[1] = 0xFFA0000000E0ULL;
                D_L01_001F3DC0[2] = 0x0040000400004000ULL;
                func_00399D68(addr, 0, (s32)D_L01_001D6D10_sda, e[1]);
                D_L01_00200670[D_L01_001E0000 - 1] = 0xFFFC0000;
            } else {
                func_00399D68(addr, (s32)(hb + h->w3C), (s32)(eb + 0x10), e[1]);
            }
        }
        D_L01_001EA940.w38 = (s32)D_L01_001FD180[0];
        func_L01_00427F18((s32 *)(hb + h->w1C), h->w18, (s32 *)(hb + h->w24));
        D_0016C580[7] = D_L01_001E0000++;
        D_L01_001FD9F0[D_0016C580[7]] = 0xD54;
        D_L01_001FD180[D_0016C580[7]] = (Obj_0042B4F8 *)D_L01_001EA940.w70;
        D_L01_00200670[D_0016C580[7]] = 0xFFFC0000;
        D_L01_001FDBD0[0xD54] = D_0016C580[7];
        D_0016C690.f12 = D_L01_001E0000++;
        D_L01_0021F5E0[0] = 0;
        if (D_001D4B60 != D_00142660.h40) {
            func_00398A88(D_00142660.h40);
            D_001D4B60 = D_00142660.h40;
        }
        func_00399A08((s32)D_L01_001FD180[0], D_L01_001EA940.w78);
        D_L01_00200670[0] = 0xFFFC0000;
        slot = D_L01_001FDBD0[0xD54];
        if (slot != 0xFF) {
            Obj_0042B4F8 *o = D_L01_001FD180[slot];
            if (o->b6 != 0) {
                s32 *t = (s32 *)(o->p0 + o->b7 * 16);
                u8 *end = (u8 *)t[0] + t[1] * 16;
                *(unsigned long *)(end - 0x20) = D_L01_001DFEA8[0];
                *(unsigned long *)(end - 0x10) = D_L01_001DFEA8[2];
            }
        }
        {
            s32 id = func_L01_00419F70();
            if (D_001D4B90[0] != id) func_L01_00425CD0(id);
        }
        D_001D4B90[1] = D_L01_001FDBD0[0x47];
        if (D_001D4B90[1] != 0xFF) {
            func_00399A08((s32)D_L01_001FD180[D_001D4B90[1]], D_L01_001EA940.w74);
            D_L01_00200670[D_001D4B90[1]] = 0xFFFC0000;
        }
        {
            s16 *sp = (s16 *)(hb + h->wAC);
            while (*sp >= 0) {
                if (D_L01_001FDBD0[*sp] != 0xFF) D_L01_00200670[D_L01_001FDBD0[*sp]] = 0xFFF00000;
                sp++;
            }
        }
        e = (s32 *)(hb + h->w78);
        for (k = 0; k < D_L01_001FD180[0]->bC; k++, e++) {
            if (*e != 0) {
                D_L01_001FD180[0]->w48[k] = base + *e;
                func_L01_00426B60(D_L01_001FD180[0], k);
            }
        }
        D_L01_001EA940.w44 = D_L01_001FD180[0]->w48[0];
        eb = hb + h->w24;
        for (i = 0; i < h->w20; i++, eb += 0x20)
            func_L01_00427220(base + *(s32 *)eb, (s32)(hb + h->w44), (s32)(eb + 0x10), *(s32 *)(eb + 4));
        if (D_L01_0023C500 != 0) D_L01_001EA940.w3C = D_L01_0023C500;
        func_L01_00428090((s32)(hb + h->w24), h->w20);
        eb = hb + h->w2C;
        for (i = 0; i < h->w28; i++, eb += 0x30)
            func_L01_004275F8(base + *(s32 *)eb, (s32)(hb + h->w4C), (s32)(eb + 0x10), (s32)(eb + 0x20), *(s32 *)(eb + 4));
        if (D_L01_00238470 != 0) D_L01_001EA940.w40 = D_L01_00238470;
        D_L01_001EA940.w34 = base + h->w68;
        D_L01_001DF984 = D_L01_001EA940.w34;
        func_003985B8((s32)(hb + h->w5C), h->w58);
        if (h->wA4 != 0) {
            func_L01_00425218(base + h->wA4);
        } else {
            D_L01_001DFF00 = 0;
            qzero(&D_L01_001DFEC0);
            qzero(&D_L01_001DFED0);
            qzero(&D_L01_001DFEE0);
            qzero(&D_L01_001DFEF0);
        }
        if (h->wA8 != 0) D_L01_001DFB84 = base + h->wA8;
        else D_L01_001DFB84 = 0;
        if (h->wB0 != 0) D_L01_001DFB88 = base + h->wB0;
        else D_L01_001DFB88 = 0;
        if (h->wB8 != 0) D_L01_001DFB8C = base + h->wB8;
        else D_L01_001DFB8C = 0;
        if (h->wB4 != 0) {
            s32 *p = (s32 *)(base + h->wB4);
            Q_0042B4F8 *q = (Q_0042B4F8 *)(p + 2);
            s32 cnt = p[0];
            s32 data, c;
            D_L01_001D66A0 = cnt;
            data = (s32)p + p[1];
            D_L01_001DFC8C = (s32)q;
            for (c = 0; c < cnt; c++) q[c].w[1] += data;
        } else {
            D_L01_001DFC8C = 0;
        }
        D_L01_001EA940.w30 = base + h->w64;
        func_00398498((s32)(hb + h->w6C), D_L01_001EA940.w30, (s32)(hb + h->w54), h->w50);
        base = (base + size + 0x3F) & ~0x3FU;
        if (D_L01_001E0E94 != D_L01_001F3F40[6]) {
            D_L01_001F3F40[4] = base;
            n = h->w30 << 4;
            func_0038CD28((void *)base, hb + h->w34, n);
            base += n;
            D_L01_001F3F40[5] = base;
            base = (base + D_L01_001F3F40[6] * 2 + 0x7F) & ~0x3FU;
        }
        {
            Ent_0042B4F8 *ent = (Ent_0042B4F8 *)(hb + h->w70);
            u8 *blk = (u8 *)ent;
            u8 *map;
            u8 *r;
            s32 m;
            n = ent->n << 5;
            D_L01_001DFB6C = base;
            D_L01_001DFB68 = ent->n;
            func_0038CC88((void *)base, blk + ent->off, n);
            ent++;
            base += n;
            map = blk + ent->off;
            r = (u8 *)D_L01_001DFB6C;
            for (k = D_L01_001DFB68; k > 0; k--, r += 0x20) {
                if (*(s16 *)(r + 0x1A) < ent->n) *(u16 *)(r + 0x1A) = *(u16 *)(map + *(s16 *)(r + 0x1A) * 4);
                else *(s16 *)(r + 0x1A) = -1;
                *(s32 *)(r + 0x1C) = 0;
            }
            eb = hb + h->w1C;
            ent++;
            for (m = 0; m < h->w18; m++, eb += 0x20, ent++) {
                s32 key = *(s32 *)(eb + 4);
                Obj_0042B4F8 *o;
                u8 *q;
                slot = D_L01_001FDBD0[key];
                if (D_L01_001FD9F0[slot] != key) continue;
                o = D_L01_001FD180[slot];
                q = blk + ent->off;
                if (o->bD == 0) continue;
                n = *(s32 *)q;
                q += 4;
                for (j = 0; j < D_L01_001FD180[slot]->bD; j++, q += 4) {
                    *(u16 *)(D_L01_001FD180[slot]->p28 + j * 0x20 + 0x1A) = *(u16 *)q;
                    *(s32 *)(D_L01_001FD180[slot]->p28 + j * 0x20 + 0x1C) = n + 1;
                }
            }
        }
        base = (base + 0x3F) & ~0x3FU;
        D_L01_001EA940.w48 = base;
    }
    D_L01_001EA940.w68 = func_L01_00428098(flag);
    if (flag != 0) D_0016C690.f14 = -1;
    if (D_L01_001F3F40[3] != 0) {
        if (flag != 0) func_L01_0042AE30();
        func_L01_0042AF50(D_L01_001F3F40[0]);
    }
    if (arg2 != 0) func_L01_004A3848();
    else func_L01_004A35C0();
    D_L01_001DFC20 = 0;
    if (D_00142660.b32 != 0) {
        u8 *p = D_L01_001E001C;
        if (p != D_L01_001E0020) {
            do {
                func_L01_004004F8(p);
                p += 0x100;
            } while (p != D_L01_001E0020);
        }
    }
    D_L01_001E1078 = 0;
    func_L01_003F1E98(1);
    return 0;
}
/* localdecomp:end func_L01_0042B4F8 */
