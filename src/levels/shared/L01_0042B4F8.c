#include "common.h"

typedef struct {
    u8 pad0[0x30];
    s32 n;
    u8 pad1[0x18];
    s32 x4C;
    u8 pad2[0x8];
    s32 x58;
} S_0042C3C0;
typedef struct { s32 v[83]; } Row004296B0;
typedef struct {
    u8 pad[37404];
    s32 base;
    u8 pad2[56];
    Row004296B0 rows[1];
} Big004296B0;
typedef struct {
    s32 v[83];
} Row_0042C3C0;
typedef struct {
    u8 pad[0x921C];
    s32 base;
    u8 pad2[8];
    Row_0042C3C0 rows[1];
} Big_0042C3C0;

typedef struct {
    u8 pad0[0x58];
    s32 x58;
    s16 x5C;
    u8 pad5E[0x68 - 0x5E];
    s32 x68;
} S_004294D0;

extern S_004294D0 D_L01_001E6D80;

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
typedef struct { u8 pad0[0x1A]; s16 h1A; s32 i1C; } Slot_0042B4F8;

typedef struct {
    Q_0042B4F8 q;
    s16 f10, f12, f14;
} P_0042B4F8;

extern Ld_0042B4F8 D_L01_001EA940;
extern s32 D_001D4B4C;
extern s32 D_L01_001F3F40[];
extern u8 D_L01_001DFE80[] __attribute__((section(".sdata")));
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
/* g_hero_moby_default in rac2: read as its doubleword 0x38 and its word 0x1C, as rac2 does */
typedef union { s32 i[0x40]; unsigned long d[0x20]; } Hero_0042B4F8;
extern Hero_0042B4F8 D_0016C580;
extern unsigned long D_001D4BA8[];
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
extern s32 D_L01_0023C500[];
extern s32 D_L01_00238470[];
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

/* Loads the level core: when fresh_load is set, unpacks the core data, sets up textures and
   collision, registers every moby, tie and shrub class and reads the other tables of the core
   header. It then loads the gameplay data and finishes level start-up. Always returns 0. */
s32 func_L01_0042B4F8(s32 fresh_load, s32 arg2) {
    Hdr_0042B4F8 *header = (Hdr_0042B4F8 *)D_L01_001EA940.w0C;
    u8 *header_bytes = (u8 *)header;
    s32 *boot = (s32 *)(&D_001D4B4C)[1]; /* D_001D4B50, as the word after D_001D4B4C (src/boot_elf/text/381250.c) */
    s32 base;
    s32 size, i, j, k, n, slot, t;
    Tex_0042B4F8 *tex;
    s32 *e;
    u8 *eb;
    if (fresh_load != 0) func_00398E50();
    base = D_L01_001EA940.w18;
    if (fresh_load != 0) {
        func_L01_004B32E8();
        D_L01_001F3F40[0] = 0;
        func_0038CD28(header, (void *)(boot[2] + (s32)boot), boot[3]);
        func_0038CC88(D_L01_001DFE80, &D_001BBC40[D_001D545C], 16);
        func_003995A0((u8 *)(boot[4] + (s32)boot), header->w00, header->w84, (s32 *)(header_bytes + header->w04));
        func_0011F0A0(0);
        size = func_003A0760(boot[0x12] + (s32)boot, base);
        D_L01_001EA940.w2C = base + header->w60;
        D_L01_001DFE90[0] = (unsigned long)((D_001A1ED0[13] + header->w90 * 4) >> 8) | ((unsigned long)2 << 14)
            | ((unsigned long)0x1B << 20) | ((unsigned long)7 << 26) | ((unsigned long)7 << 30)
            | ((unsigned long)1 << 34) | ((unsigned long)((D_001A1ED0[8] + header->w94) >> 8) << 37)
            | ((unsigned long)4 << 61);
        D_L01_001DFE90[1] = 0xFFA0000000E0ULL;
        D_L01_001DFE90[2] = 0x0040000400004000ULL;
        D_L01_001DFEA8[0] = (unsigned long)((D_001A1ED0[13] + header->w98 * 4) >> 8) | ((unsigned long)1 << 14)
            | ((unsigned long)0x1B << 20) | ((unsigned long)6 << 26) | ((unsigned long)6 << 30)
            | ((unsigned long)1 << 34) | ((unsigned long)((D_001A1ED0[8] + header->w9C) >> 8) << 37)
            | ((unsigned long)4 << 61);
        D_L01_001DFEA8[1] = 0xFFA0000000E0ULL;
        D_L01_001DFEA8[2] = 0x0040000400004000ULL;
        {
            Tex_0042B4F8 *tx = (Tex_0042B4F8 *)(header_bytes + header->w34);
            D_L01_001E0E98 = header->w30;
            for (t = 0; t < D_L01_001E0E98; t++)
                D_L01_0023B700[t] = TexAddr_0042B4F8(D_L01_001EA940.w2C, tx[t].off, tx[t].w);
        }
        tex = (Tex_0042B4F8 *)(header_bytes + header->w3C);
        D_L01_001E000C = header->w38;
        for (t = 0; t < D_L01_001E000C; t++)
            D_L01_001FFE70[t] = TexAddr_0042B4F8(D_L01_001EA940.w2C, tex[t].off, tex[t].w);
        D_0016C690.q = ((Q_0042B4F8 *)tex)[header->w80];
        D_0016C690.f10 = header->w80;
        {
            Tex_0042B4F8 *tx = (Tex_0042B4F8 *)(header_bytes + header->w44);
            D_L01_001E0F10 = header->w40;
            for (t = 0; t < D_L01_001E0F10; t++)
                D_L01_00243000[t] = TexAddr_0042B4F8(D_L01_001EA940.w2C, tx[t].off, tx[t].w);
        }
        {
            Tex_0042B4F8 *tx = (Tex_0042B4F8 *)(header_bytes + header->w4C);
            D_L01_001E0DDC = header->w48;
            for (t = 0; t < D_L01_001E0DDC; t++)
                D_L01_002395F0[t] = TexAddr_0042B4F8(D_L01_001EA940.w2C, tx[t].off, tx[t].w);
        }
        D_L01_001EA940.w1C = base + header->w08;
        func_00399E80(D_L01_001EA940.w1C, (s32)(header_bytes + header->w34));
        D_L01_001F3F40[2] = D_L01_001EA940.w1C;
        if (header->w0C != 0) {
            D_L01_001EA940.w20 = base + header->w0C;
            D_L01_001DFB80 = D_L01_001EA940.w20;
        } else {
            D_L01_001EA940.w20 = 0;
            D_L01_001DFB80 = 0;
        }
        if (header->w10 != 0) {
            D_L01_001EA940.w24 = base + header->w10;
            func_00398668(D_L01_001EA940.w24);
        } else {
            D_L01_001E0DF0 = 0;
            D_L01_001EA940.w24 = 0;
        }
        D_L01_001EA940.w28 = base + header->w14;
        func_L01_00427E58(D_L01_001EA940.w28);
        D_L01_001F3F40[1] = D_L01_001EA940.w28;
        eb = header_bytes + header->w1C;
        for (i = 0; i < header->w18; i++, eb += 0x20) {
            s32 addr;
            e = (s32 *)eb;
            addr = 0;
            if (e[0] != 0) addr = base + e[0];
            if (e[2] != 0) {
                if (e[2] == 1) D_L01_001F3DC0[0] = D_0016C580.d[0x38 / 8];
                else D_L01_001F3DC0[0] = ((unsigned long *)D_001D4B90)[3]; /* D_001D4BA8: the .sdata block's +0x18 doubleword, symbol+offset (out of delay slots, lui/ld) */
                D_L01_001F3DC0[1] = 0xFFA0000000E0ULL;
                D_L01_001F3DC0[2] = 0x0040000400004000ULL;
                func_00399D68(addr, 0, (s32)D_L01_001D6D10_sda, e[1]);
                D_L01_00200670[D_L01_001E0000 - 1] = 0xFFFC0000;
            } else {
                func_00399D68(addr, (s32)(header_bytes + header->w3C), (s32)(eb + 0x10), e[1]);
            }
        }
        D_L01_001EA940.w38 = (s32)D_L01_001FD180[0];
        func_L01_00427F18((s32 *)(header_bytes + header->w1C), header->w18, (s32 *)(header_bytes + header->w24));
        D_0016C580.i[0x1C / 4] = D_L01_001E0000++;
        D_L01_00200670[D_0016C580.i[0x1C / 4]] = 0xFFFC0000;
        D_L01_001FD9F0[D_0016C580.i[0x1C / 4]] = 0xD54;
        D_L01_001FD180[D_0016C580.i[0x1C / 4]] = (Obj_0042B4F8 *)D_L01_001EA940.w70;
        D_L01_001FDBD0[0xD54] = D_0016C580.i[0x1C / 4];
        D_0016C690.f12 = D_L01_001E0000++;
        D_L01_0021F5E0[0] = 0;
        if (D_001D4B60 != D_00142660.h40) {
            func_00398A88(D_00142660.h40);
            D_001D4B60 = D_00142660.h40;
        }
        func_00399A08((s32)D_L01_001FD180[0], D_L01_001EA940.w78);
        D_L01_00200670[0] = 0xFFFC0000;
        {
        s32 slot = D_L01_001FDBD0[0xD54];
        if (slot != 0xFF) {
            Obj_0042B4F8 *o = D_L01_001FD180[slot];
            if (o->b6 != 0) {
                s32 *t = (s32 *)(o->p0 + o->b7 * 16);
                u8 *end = (u8 *)t[0] + t[1] * 16;
                *(unsigned long *)(end - 0x20) = D_L01_001DFEA8[0];
                *(unsigned long *)(end - 0x10) = D_L01_001DFEA8[2];
            }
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
            s16 *sp = (s16 *)(header_bytes + header->wAC);
            while (*sp >= 0) {
                { s32 s = D_L01_001FDBD0[*sp]; if (s != 0xFF) D_L01_00200670[s] = 0xFFF00000; }
                sp++;
            }
        }
        e = (s32 *)(header_bytes + header->w78);
        for (k = 0; k < D_L01_001FD180[0]->bC; k++, e++) {
            if (*e != 0) {
                D_L01_001FD180[0]->w48[k] = base + *e;
                func_L01_00426B60(D_L01_001FD180[0], k);
            }
        }
        D_L01_001EA940.w44 = D_L01_001FD180[0]->w48[0];
        eb = header_bytes + header->w24;
        for (i = 0; i < header->w20; i++, eb += 0x20)
            func_L01_00427220(base + *(s32 *)eb, (s32)(header_bytes + header->w44), (s32)(eb + 0x10), *(s32 *)(eb + 4));
        if (D_L01_0023C500[0] != 0) D_L01_001EA940.w3C = D_L01_0023C500[0];
        func_L01_00428090((s32)(header_bytes + header->w24), header->w20);
        eb = header_bytes + header->w2C;
        for (i = 0; i < header->w28; i++, eb += 0x30)
            func_L01_004275F8(base + *(s32 *)eb, (s32)(header_bytes + header->w4C), (s32)(eb + 0x10), (s32)(eb + 0x20), *(s32 *)(eb + 4));
        if (D_L01_00238470[0] != 0) D_L01_001EA940.w40 = D_L01_00238470[0];
        D_L01_001EA940.w34 = base + header->w68;
        D_L01_001DF984 = D_L01_001EA940.w34;
        func_003985B8((s32)(header_bytes + header->w5C), header->w58);
        if (header->wA4 != 0) {
            func_L01_00425218(base + header->wA4);
        } else {
            D_L01_001DFF00 = 0;
            qzero(&D_L01_001DFEC0);
            qzero(&D_L01_001DFED0);
            qzero(&D_L01_001DFEE0);
            qzero(&D_L01_001DFEF0);
        }
        if (header->wA8 != 0) D_L01_001DFB84 = base + header->wA8;
        else D_L01_001DFB84 = 0;
        if (header->wB0 != 0) D_L01_001DFB88 = base + header->wB0;
        else D_L01_001DFB88 = 0;
        if (header->wB8 != 0) D_L01_001DFB8C = base + header->wB8;
        else D_L01_001DFB8C = 0;
        if (header->wB4 != 0) {
            s32 *p = (s32 *)(base + header->wB4);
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
        {
            /* x1/x2 as in rac2's LoadLevelArchiveResources_pal */
            s32 x1 = base + header->w64;
            s32 x2;
            D_L01_001EA940.w30 = x1;
            x2 = (s32)(header_bytes + header->w54);
            func_00398498((s32)(header_bytes + header->w6C), x1, x2, header->w50);
        }
        base = (base + size + 0x3F) & ~0x3FU;
        if (D_L01_001E0E94 != D_L01_001F3F40[6]) {
            s32 sz;
            D_L01_001F3F40[4] = base;
            sz = header->w30 << 4;
            base += sz;
            func_0038CD28((void *)D_L01_001F3F40[4], header_bytes + header->w34, sz);
            D_L01_001F3F40[5] = base;
            base = (base + D_L01_001F3F40[6] * 2 + 0x7F) & ~0x3FU;
        }
        {
            Ent_0042B4F8 *ent = (Ent_0042B4F8 *)(header_bytes + header->w70);
            u8 *blk = (u8 *)ent;
            u8 *map;
            u8 *r;
            s32 m;
            D_L01_001DFB68 = ent->n;
            D_L01_001DFB6C = base;
            n = ent->n << 5;
            func_0038CC88((void *)base, blk + ent->off, n);
            ent++;
            base += n;
            map = blk + ent->off;
            {
            s32 a3;
            for (a3 = 0; a3 < D_L01_001DFB68; a3++) {
                if (((Slot_0042B4F8 *)D_L01_001DFB6C)[a3].h1A >= ent->n) {
                    ((Slot_0042B4F8 *)D_L01_001DFB6C)[a3].h1A = -1;
                } else {
                    ((Slot_0042B4F8 *)D_L01_001DFB6C)[a3].h1A = *(u16 *)(map + ((Slot_0042B4F8 *)D_L01_001DFB6C)[a3].h1A * 4);
                }
                ((Slot_0042B4F8 *)D_L01_001DFB6C)[a3].i1C = 0;
            }
            }
            {
            u8 *ob = header_bytes + header->w1C;
            ent++;
            for (m = 0; m < header->w18; ent++, ob += 0x20, m++) {
                s32 key = *(s32 *)(ob + 4);
                Obj_0042B4F8 *o;
                s32 n;
                slot = D_L01_001FDBD0[key];
                if (D_L01_001FD9F0[slot] != key) continue;
                /* rac2's span check (src/pal/levels/shared/L00_00305570-cc.c, the same loader), whose
                 * STUB_printf of the class id and the two counts is an empty (compiled-out) macro here */
                if ((ent->n != 0 || D_L01_001FD180[slot]->bD != 0) && ent->n - 1 != D_L01_001FD180[slot]->bD)
                    do { } while (0);
                map = blk + ent->off;
                n = *(s32 *)map;
                map += 4;
                for (j = 0; j < D_L01_001FD180[slot]->bD; j++, map += 4) {
                    *(u16 *)(D_L01_001FD180[slot]->p28 + j * 0x20 + 0x1A) = *(u16 *)map;
                    *(s32 *)(D_L01_001FD180[slot]->p28 + j * 0x20 + 0x1C) = n + 1;
                }
            }
            }
        }
        base = (base + 0x3F) & ~0x3FU;
        D_L01_001EA940.w48 = base;
    }
    D_L01_001EA940.w68 = func_L01_00428098(fresh_load);
    if (fresh_load != 0) D_0016C690.f14 = -1;
    if (D_L01_001F3F40[3] != 0) {
        if (fresh_load != 0) func_L01_0042AE30();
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

/* localdecomp:start func_L01_0042C1F8 */
typedef struct { u8 pad0[0x30]; s32 n; u8 pad34[0x68 - 0x34]; s32 x68; } S_0042C1F8;
extern Big004296B0 D_00160C40;
extern void func_003A2598(s32, s32, s32);
extern void func_0038A238(s32);
extern void func_003A2750(s32);

/* Reads the current cutscene's file named by words 10 and 11 of its table row (start sector and
   sector count) into the cutscene buffer and waits for it. Returns 1, or 0 when the cutscene has
   no such file. */
s32 func_L01_0042C1F8(void) {
    S_0042C1F8 *cutscene = (S_0042C1F8 *)&D_L01_001E6D80;
    Big_0042C3C0 *toc = (Big_0042C3C0 *)&D_00160C40;
    s32 buffer = cutscene->x68;
    s32 sector = toc->rows[cutscene->n].v[10];
    s32 sector_count = toc->rows[cutscene->n].v[11];

    if (sector_count > 0) {
        func_003A2598(buffer, sector + toc->base, sector_count);
        func_0038A238(2);
        func_003A2750(1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0042C1F8 */

/* localdecomp:start func_L01_0042C278 */
extern s32 D_L01_0021F5E0[];

extern void func_0011F0A0(s32);
extern s32 func_003A0760(s32, s32);
extern void func_L01_0040E2B0(s32, s32, s32);
extern void func_L01_0042D3A8(s32, s32, s32);

/* Unpacks the cutscene's class bundle, moves it to the end of its 0x8E000-byte area and loads
   each moby class listed in it, keeping the number added so they can be removed later. */
void func_L01_0042C278(void) {
    s32 size, spare, new_start, loaded_before;
    s32 *entry;
    s32 class_id, textures_offset, class_offset, textures;

    func_0011F0A0(0);
    size = func_003A0760(D_L01_001E6D80.x68, D_L01_001E6D80.x58);
    func_0011F0A0(0);
    spare = 0x8E000 - size;
    if (spare > 16) {
        new_start = D_L01_001E6D80.x58 + spare;
        func_L01_0040E2B0(new_start, D_L01_001E6D80.x58, size);
        D_L01_001E6D80.x58 = new_start;
    }
    loaded_before = D_L01_0021F5E0[0];
    entry = (s32 *)D_L01_001E6D80.x58;
    while ((class_id = *entry++) >= 0) {
        textures_offset = *entry++;
        class_offset = *entry;
        entry += 2;
        textures = 0;
        if (textures_offset != 0) {
            textures = D_L01_001E6D80.x58 + textures_offset;
        }
        func_L01_0042D3A8(class_id, D_L01_001E6D80.x58 + class_offset, textures);
    }
    D_L01_001E6D80.x5C = D_L01_0021F5E0[0] - loaded_before;
}
/* localdecomp:end func_L01_0042C278 */

/* localdecomp:start func_L01_0042C370 */
extern S_004294D0 D_L01_001E6D80;
typedef struct {
    u8 pad[92];
    s16 count;
} State_004295C8;

extern void func_L01_0042D798(void);

/* Removes every moby class that was loaded for the cutscene, newest first. */
void func_L01_0042C370(void) {
    while (((State_004295C8 *)&D_L01_001E6D80)[0].count > 0) {
        func_L01_0042D798();
        ((State_004295C8 *)&D_L01_001E6D80)[0].count--;
    }
}
/* localdecomp:end func_L01_0042C370 */

/* localdecomp:start func_L01_0042C3C0 */
extern Big004296B0 D_00160C40;
extern void func_003A2598(s32, s32, s32);
extern void func_003A2750(s32);

/* Reads the current cutscene's file named by words 0 and 1 of its table row (start sector and
   sector count) to 0x8E000 past the start of the class buffer and waits for it. Returns 1 and
   remembers the address, or 0 when there is no such file. */
s32 func_L01_0042C3C0(void) {
    S_0042C3C0 *cutscene = (S_0042C3C0 *)&D_L01_001E6D80;
    Big_0042C3C0 *toc = (Big_0042C3C0 *)&D_00160C40;
    s32 buffer = cutscene->x58 + 0x8E000;
    s32 sector, sector_count;

    cutscene->x4C = 0;
    sector = toc->rows[cutscene->n].v[0];
    sector_count = toc->rows[cutscene->n].v[1];
    if (sector_count > 0) {
        func_003A2598(buffer, sector + toc->base, sector_count);
        func_003A2750(1);
        cutscene->x4C = buffer;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0042C3C0 */

/* localdecomp:start func_L01_0042C458 */
extern S_004294D0 D_L01_001E6D80;
typedef struct {
    u8 pad[48];
    s32 n;
    u8 pad2[56];
    s32 h;
} Cur004296B0;
extern Big004296B0 D_00160C40;
extern void func_003A2598(s32, s32, s32);
extern void func_003A2750(s32);
/* Starts reading chunk i of the current cutscene into the cutscene buffer without waiting; a
   chunk runs from sector offset i to offset i + 1 of the cutscene's table row. Always returns 1. */
s32 func_L01_0042C458(s32 chunk) {
    Cur004296B0 *cutscene = &(*(Cur004296B0 *)&D_L01_001E6D80);
    Big004296B0 *toc = &D_00160C40;
    s32 buffer = cutscene->h;
    s32 sector = toc->rows[cutscene->n].v[chunk];
    s32 sector_count = toc->rows[cutscene->n].v[chunk + 1] - sector;
    if (sector_count > 0) {
        func_003A2598(buffer, sector + toc->base, sector_count);
        func_003A2750(0);
    }
    return 1;
}
/* localdecomp:end func_L01_0042C458 */
