#include "common.h"

/* localdecomp:start func_L39_005A4058 */
typedef struct {
    u8 pad0[0x79A4];
    s32 f79A4;
    u8 pad79A8[0x79B0 - 0x79A8];
    s32 f79B0;
    s32 f79B4;
    u8 pad79B8[0x79C0 - 0x79B8];
    s32 f79C0;
    s32 f79C4;
} S_005A4058;

extern S_005A4058 D_L39_001F0A00;
extern u32 D_L39_001FE0B0[];
extern u32 D_L39_001FE0B4[];
typedef struct {
    s32 stage;
    s32 busy;
    s32 archive0;
    s32 archive1;
} Load_005A4058;

extern Load_005A4058 D_L39_00240288 __attribute__((section(".sdata")));
extern s32 D_L39_00240428;
extern s32 D_L39_0024042C;
extern s32 D_L39_002410E4;
extern s32 D_L39_0025F6EC[];

extern void func_L39_00194670(void);
extern s32 func_L39_00193590(void);
extern s32 func_L39_00194A38(s32);
extern s32 func_L39_00194AF8(void);
extern s32 func_00139048(void);
extern void func_L39_00193B50(void);
extern s32 func_L39_005C2A40(s32, s32, s32);
extern void func_L39_005F16F0(void);
extern void func_L39_005C1310(void);
extern void func_L39_005C1368(s32);

/* from rac2-decomp's func_00293A60 */
s32 func_L39_005A4058(void) {
    /* Advances the background load of the level's two archives by one step: reads both from disc
       into buffers, then waits for the follow-up sound and data work. Returns 1 when everything
       is done, otherwise 0; a disc error or a stalled drive steps back to repeat the read. */
    func_L39_00194670();
    func_L39_00193590();
    if (func_L39_00194A38(1) != 0) {
        D_L39_00240428++;
        if (D_L39_002410E4 != 1) {
            return 0;
        }
        if (D_L39_00240428 < 0x2D1) {
            return 0;
        }
        D_L39_0024042C = D_L39_002410E4;
        D_L39_002410E4 = 0;
        if (D_L39_00240288.stage < 3) {
            D_L39_00240288.stage--;
        }
        func_L39_00194AF8();
        return 0;
    }
    if (func_00139048() != 0 && D_L39_0024042C == 0) {
        D_L39_0024042C = 1;
        D_L39_002410E4 = 0;
        if (D_L39_00240288.stage < 3) {
            D_L39_00240288.stage--;
        }
    }
    switch (D_L39_00240288.stage) {
    case 0: {
        u32 bytes;

        bytes = ((D_L39_001F0A00.f79C4 << 11) + 4095) & 0xFFFFF000;
        D_L39_00240288.archive1 = D_L39_0025F6EC[0] - bytes;
        bytes = ((D_L39_001F0A00.f79B4 << 11) + 4095) & 0xFFFFF000;
        D_L39_00240288.archive0 = D_L39_00240288.archive1 - bytes;
        func_L39_005C2A40(D_L39_00240288.archive0, D_L39_001F0A00.f79B0 + D_L39_001F0A00.f79A4, D_L39_001F0A00.f79B4);
        D_L39_00240288.stage++;
        break;
    }
    case 1:
        func_L39_005C2A40(D_L39_00240288.archive1, D_L39_001F0A00.f79C0 + D_L39_001F0A00.f79A4, D_L39_001F0A00.f79C4);
        D_L39_00240288.stage++;
        break;
    case 2:
        if (D_L39_00240288.busy != 0) {
            return 0;
        }
        func_L39_005F16F0();
        func_L39_005C1310();
        D_L39_00240288.stage++;
        break;
    case 3:
        func_L39_00193590();
        if (D_L39_001FE0B0[0] != 0xFFFFFFFF) {
            D_L39_00240288.stage++;
        }
        break;
    case 4:
        func_L39_005C1368(0);
        D_L39_00240288.stage++;
        break;
    case 5:
        func_L39_00193590();
        if (D_L39_001FE0B4[0] != 0xFFFFFFFF) {
            func_L39_00193B50();
            return 1;
        }
        break;
    }
    return 0;
}
/* localdecomp:end func_L39_005A4058 */

/* localdecomp:start func_L39_005A4290 */
#include "vu0.h"

typedef int TI128 __attribute__((mode(TI)));
typedef union { unsigned char b[0x400]; short h[0x200]; unsigned short uh[0x200]; int i[0x100];
                char *p[0x100]; unsigned long d[0x80]; TI128 q[0x40]; } Blk;
typedef struct { int i[0x40]; } Hdr;
typedef struct { unsigned char pad0[0x1A]; short h1A; int i1C; } Slot32;
typedef struct {
    unsigned char pad0[0xD];
    unsigned char bD;
    unsigned char padE[0x28 - 0xE];
    Slot32 *slots;
} Bank;
typedef struct { int offset; unsigned short kind; unsigned short pad6; int pad8[2]; } TexRef;
typedef struct { short off; short count; } Span;
typedef struct { int a; int off; int c; int d; } RelEnt;
typedef struct { int count; int reloff; RelEnt e[1]; } RelTab;


extern Blk D_L39_0025F680;
extern Blk D_L39_00268BC0;
extern int D_L39_002412DC;
extern unsigned char D_L39_0024BDE0[] __attribute__((section(".sdata")));
extern unsigned char D_L39_002142D0[];
extern int D_L39_001FC450[];
extern unsigned long D_L39_0024BDF0[3];
extern unsigned long D_L39_0024BE08[3];
extern int D_L39_002B9640[];
extern int D_L39_00274830[];
extern int D_L39_002C0F40[];
extern int D_L39_002B7BA0[];
extern int D_L39_0024C9A8;
extern int D_L39_0024BF4C;
extern int D_L39_0024CA28;
extern int D_L39_0024C90C;
extern int D_L39_0024BB80;
extern int D_L39_0024C920;
extern Bank *D_L39_00271B40[];
extern int D_L39_00293A60[];
extern unsigned char D_L39_00272590[];
extern int D_L39_00275030[];
extern short D_L39_002723B0[];
extern int D_L39_002BA440[];
extern int D_L39_002B6A20[];
extern int D_L39_0024BA04;
extern int D_L39_0024BE60;
extern TI128 D_L39_0024BE20 __attribute__((section(".sdata"))), D_L39_0024BE30 __attribute__((section(".sdata"))), D_L39_0024BE40 __attribute__((section(".sdata"))), D_L39_0024BE50 __attribute__((section(".sdata")));
extern int D_L39_0024BB84;
extern int D_L39_0024BB88;
extern int D_L39_0024BB8C;
extern int D_L39_0024291C;
extern RelEnt *D_L39_0024BC8C;
extern int D_L39_0024C9A4;
extern Slot32 *D_L39_0024BB6C;
extern int D_L39_0024BB68;
extern int D_L39_0024BC20;
extern int D_L39_0024CAE0;
extern int func_L39_005A12B8(int);
extern int log2dim_5A4290(int);
extern void func_L39_0059F5F8(void);
extern void func_L01_004B32E8(void);
extern void func_0038CD28(void *, void *, int);
extern void func_0038CC88(void *, void *, int);
extern void func_L39_0059FC80(void *, int, int, void *);
extern void func_001264E0(int);
extern int func_003A0760(void *, void *);
extern void func_L39_005A0DB0(void *, void *);
extern void func_00398668(void *);
extern void func_L01_00427E58(void *);
extern void func_00399D68(void *, void *, void *, int);
extern void func_L01_00427F18(void *, int, void *);
extern void func_L39_0057CCC0(void);
extern void func_L39_005A0440(void *, void *, void *, int);
extern void func_L01_003EDD80(void *, int);
extern void func_L39_005A0818(void *, void *, void *, void *, int);
extern void func_003985B8(void *, int);
extern void func_L01_00425218(void *);
extern void func_00398498(void *, void *, void *, int);
extern int func_L39_005A12B8(int);
extern void func_L01_0042AE30(void);
extern void func_L01_0042AF50(int);
extern void func_L01_003F1E98(int);

/* Sets up the level from its loaded archive. When load is non-zero it unpacks the header,
   textures, collision, moby, tie and shrub classes and animation slots; it then loads the level
   data image. resume is not used. Returns 0. */
int func_L39_005A4290(int load, int resume)
{
    Hdr *header = (Hdr *)D_L39_0025F680.p[0xC / 4];
    int *file_table = (int *)D_L39_00240288.archive0;
    char *dest;
    char *end;
    int unpacked_size;
    int i;
    int c1, c2, c3, c4;
    int tex_base_x;
    int tex_base_y;
    char *e;
    TexRef *t1, *tex, *t3, *t4;
    char *tab;
    Span *span;
    unsigned short *class_ids;
    char *q2, *q;
    int slot_index, class_index, k, j;

    if (load)
        func_L39_0059F5F8();
    dest = D_L39_0025F680.p[0x18 / 4];
    if (load) {
        func_L01_004B32E8();
        D_L39_00268BC0.i[0] = 0;
        func_0038CD28(header, (char *)(file_table[2] + (int)file_table), file_table[3]);
        func_0038CC88(D_L39_0024BDE0, D_L39_002142D0 + D_L39_002412DC * 16, 16);
        func_L39_0059FC80((char *)(file_table[4] + (int)file_table), header->i[0], header->i[0x84 / 4], (char *)header + header->i[1]);
        func_001264E0(0);
        unpacked_size = func_003A0760((char *)(file_table[0x12] + (int)file_table), dest);
        D_L39_0025F680.p[0x2C / 4] = dest + header->i[0x60 / 4];
        tex_base_x = D_L39_001FC450[0x20 / 4];
        tex_base_y = D_L39_001FC450[0x34 / 4];
        D_L39_0024BDF0[0] = (int)((tex_base_y + header->i[0x90 / 4] * 4) >> 8) | 0x1DB08000 | ((long)0xB800 << 19) |
            ((long)((tex_base_x + header->i[0x94 / 4]) >> 8) << 37) | 0x8000000000000000L;
        D_L39_0024BDF0[1] = 0xFFA0000000E0UL;
        D_L39_0024BDF0[2] = 0x40000400004000UL;
        D_L39_0024BE08[0] = (int)((tex_base_y + header->i[0x98 / 4] * 4) >> 8) | 0x19B04000 | ((long)0xB000 << 19) |
            ((long)((tex_base_x + header->i[0x9C / 4]) >> 8) << 37) | 0x8000000000000000L;
        D_L39_0024BE08[1] = 0xFFA0000000E0UL;
        D_L39_0024BE08[2] = 0x40000400004000UL;

        t1 = (TexRef *)((char *)header + header->i[0x34 / 4]);
        D_L39_0024C9A8 = header->i[0x30 / 4];
        for (c1 = 0; c1 < D_L39_0024C9A8; c1++)
            D_L39_002B9640[c1] = D_L39_0025F680.i[0x2C / 4] + t1[c1].offset + ((30 - plzcw_asm(t1[c1].kind)) << 28);
        tex = (TexRef *)((char *)header + header->i[0x3C / 4]);
        D_L39_0024BF4C = header->i[0x38 / 4];
        for (c2 = 0; c2 < D_L39_0024BF4C; c2++) {
            int value = D_L39_0025F680.i[0x2C / 4] + tex[c2].offset + ((30 - plzcw_asm(tex[c2].kind)) << 28);
            D_L39_00274830[c2] = value;
        }
        t3 = (TexRef *)((char *)header + header->i[0x44 / 4]);
        D_L39_0024CA28 = header->i[0x40 / 4];
        for (c3 = 0; c3 < D_L39_0024CA28; c3++) {
            int value = D_L39_0025F680.i[0x2C / 4] + t3[c3].offset + ((30 - plzcw_asm(t3[c3].kind)) << 28);
            D_L39_002C0F40[c3] = value;
        }
        t4 = (TexRef *)((char *)header + header->i[0x4C / 4]);
        D_L39_0024C90C = header->i[0x48 / 4];
        for (c4 = 0; c4 < D_L39_0024C90C; c4++) {
            int value = D_L39_0025F680.i[0x2C / 4] + t4[c4].offset + ((30 - plzcw_asm(t4[c4].kind)) << 28);
            D_L39_002B7BA0[c4] = value;
        }
        D_L39_0025F680.p[0x1C / 4] = dest + header->i[0x8 / 4];
        func_L39_005A0DB0(D_L39_0025F680.p[0x1C / 4], (char *)header + header->i[0x34 / 4]);
        D_L39_00268BC0.p[0x8 / 4] = D_L39_0025F680.p[0x1C / 4];
        if (header->i[0xC / 4] != 0) {
            char *p = dest + header->i[0xC / 4];
            D_L39_0025F680.p[0x20 / 4] = p;
            D_L39_0024BB80 = (int)p;
        } else {
            D_L39_0025F680.p[0x20 / 4] = 0;
            D_L39_0024BB80 = 0;
        }
        if (header->i[0x10 / 4] != 0) {
            char *p = dest + header->i[0x10 / 4];
            D_L39_0025F680.p[0x24 / 4] = p;
            func_00398668(p);
        } else {
            D_L39_0024C920 = 0;
            D_L39_0025F680.p[0x24 / 4] = 0;
        }
        {
            char *p = dest + header->i[0x14 / 4];
            D_L39_0025F680.p[0x28 / 4] = p;
            func_L01_00427E58(p);
        }
        D_L39_00268BC0.p[0x4 / 4] = D_L39_0025F680.p[0x28 / 4];
        for (i = 0, q2 = (char *)header + header->i[0x1C / 4]; i < header->i[0x18 / 4]; i++, q2 += 0x20) {
            char *p = *(int *)q2 != 0 ? dest + *(int *)q2 : 0;
            func_00399D68(p, (char *)header + header->i[0x3C / 4], q2 + 0x10, *(int *)(q2 + 4));
        }
        D_L39_0025F680.p[0x38 / 4] = (char *)D_L39_00271B40[0];
        func_L01_00427F18((char *)header + header->i[0x1C / 4], header->i[0x18 / 4], (char *)header + header->i[0x24 / 4]);
        func_L39_0057CCC0();
        D_L39_00293A60[0] = 0;
        class_ids = (unsigned short *)((char *)header + header->i[0xAC / 4]);
        while ((short)*class_ids >= 0) {
            int slot = D_L39_00272590[(short)*class_ids];
            if (slot != 0xFF)
                D_L39_00275030[slot] = 0xFFF00000;
            class_ids++;
        }
        for (i = 0, q2 = (char *)header + header->i[0x24 / 4]; i < header->i[0x20 / 4]; i++, q2 += 0x20)
            func_L39_005A0440(dest + *(int *)q2, (char *)header + header->i[0x44 / 4], q2 + 0x10, *(int *)(q2 + 4));
        if (D_L39_002BA440[0] != 0)
            D_L39_0025F680.i[0x3C / 4] = D_L39_002BA440[0];
        func_L01_003EDD80((char *)header + header->i[0x24 / 4], header->i[0x20 / 4]);
        for (i = 0, q2 = (char *)header + header->i[0x2C / 4]; i < header->i[0x28 / 4]; i++, q2 += 0x30)
            func_L39_005A0818(dest + *(int *)q2, (char *)header + header->i[0x4C / 4], q2 + 0x10, q2 + 0x20, *(int *)(q2 + 4));
        if (D_L39_002B6A20[0] != 0)
            D_L39_0025F680.i[0x40 / 4] = D_L39_002B6A20[0];
        {
            char *p = dest + header->i[0x68 / 4];
            D_L39_0025F680.p[0x34 / 4] = p;
            D_L39_0024BA04 = (int)p;
        }
        func_003985B8((char *)header + header->i[0x5C / 4], header->i[0x58 / 4]);
        if (header->i[0xA4 / 4] != 0) {
            func_L01_00425218(dest + header->i[0xA4 / 4]);
        } else {
            D_L39_0024BE60 = 0;
            qzero(&D_L39_0024BE20);
            qzero(&D_L39_0024BE30);
            qzero(&D_L39_0024BE40);
            qzero(&D_L39_0024BE50);
        }
        if (header->i[0xA8 / 4] != 0)
            D_L39_0024BB84 = (int)(dest + header->i[0xA8 / 4]);
        else
            D_L39_0024BB84 = 0;
        if (header->i[0xB0 / 4] != 0)
            D_L39_0024BB88 = (int)(dest + header->i[0xB0 / 4]);
        else
            D_L39_0024BB88 = 0;
        if (header->i[0xB8 / 4] != 0)
            D_L39_0024BB8C = (int)(dest + header->i[0xB8 / 4]);
        else
            D_L39_0024BB8C = 0;
        if (header->i[0xB4 / 4] != 0) {
            int *t = (int *)(dest + header->i[0xB4 / 4]);
            int n = t[0];
            char *rel;
            RelEnt *ent = (RelEnt *)(t + 2);
            D_L39_0024291C = n;
            rel = (char *)t + t[1];
            D_L39_0024BC8C = ent;
            for (j = 0; j < n; j++)
                ent[j].off += (int)rel;
        } else {
            D_L39_0024BC8C = 0;
        }
        {
            char *x1 = dest + header->i[0x64 / 4];
            char *x2;
            D_L39_0025F680.p[0x30 / 4] = x1;
            x2 = (char *)header + header->i[0x54 / 4];
            func_00398498((char *)header + header->i[0x6C / 4], x1, x2, header->i[0x50 / 4]);
        }
        dest = (char *)((unsigned int)(dest + unpacked_size + 0x3F) & ~0x3F);
        if (D_L39_0024C9A4 != D_L39_00268BC0.i[0x18 / 4]) {
            char *dst;
            int size;
            /* do-while(0) as in rac2's LoadLevelArchiveResources_pal
             * (rac2 src/pal/levels/shared/L00_00305570-cc.c), the same block of the same loader */
            do {
                D_L39_00268BC0.p[0x10 / 4] = dest;
                size = header->i[0x30 / 4];
            } while (0);
            dst = dest;
            size *= 16;
            dest += size;
            func_0038CD28(dst, (char *)header + header->i[0x34 / 4], size);
            D_L39_00268BC0.p[0x14 / 4] = dest;
            dest = (char *)(((unsigned int)(dest + D_L39_00268BC0.i[0x18 / 4] * 2) + 0x7F) & ~0x3F);
        }
        tab = (char *)header + header->i[0x70 / 4];
        span = (Span *)tab;
        {
            int slot_count = span->count;
            D_L39_0024BB6C = (Slot32 *)dest;
            D_L39_0024BB68 = slot_count;
            func_0038CC88(dest, tab + span->off, slot_count * 32);
            span++;
            dest += slot_count * 32;
        }
        e = tab + span->off;
        for (slot_index = 0; slot_index < D_L39_0024BB68; slot_index++) {
            if (D_L39_0024BB6C[slot_index].h1A >= span->count) {
                D_L39_0024BB6C[slot_index].h1A = -1;
            } else {
                D_L39_0024BB6C[slot_index].h1A = *(unsigned short *)(e + D_L39_0024BB6C[slot_index].h1A * 4);
            }
            D_L39_0024BB6C[slot_index].i1C = 0;
        }
        end = dest + 0x3F;
        span++;
        for (class_index = 0, q = (char *)header + header->i[0x1C / 4]; class_index < header->i[0x18 / 4]; class_index++, span++, q += 0x20) {
            int cls = D_L39_00272590[*(int *)(q + 4)];
            if (D_L39_002723B0[cls] == *(int *)(q + 4)) {
                int first;
                /* rac2's span check (L00_00305570-cc.c), whose STUB_printf of the class id and
                 * the two counts is an empty (compiled-out) macro in this build */
                if ((span->count != 0 || D_L39_00271B40[cls]->bD != 0) && span->count - 1 != D_L39_00271B40[cls]->bD)
                    do { } while (0);
                e = tab + span->off;
                first = *(int *)e;
                e += 4;
                for (k = 0; k < D_L39_00271B40[cls]->bD; k++, e += 4) {
                    D_L39_00271B40[cls]->slots[k].h1A = *(unsigned short *)e;
                    D_L39_00271B40[cls]->slots[k].i1C = first + 1;
                }
            }
        }
        dest = (char *)((unsigned int)end & ~0x3F);
        D_L39_0025F680.p[0x48 / 4] = dest;
    }
    D_L39_0025F680.i[0x68 / 4] = func_L39_005A12B8(load);
    if (D_L39_00268BC0.i[0xC / 4] != 0) {
        if (load)
            func_L01_0042AE30();
        func_L01_0042AF50(D_L39_00268BC0.i[0]);
    }
    D_L39_0024BC20 = 0;
    D_L39_0024CAE0 = 0;
    func_L01_003F1E98(1);
    return 0;
}
/* localdecomp:end func_L39_005A4290 */
