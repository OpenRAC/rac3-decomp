#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028C658 */
typedef struct { s32 off; s32 size; } E_005C14A0;
typedef struct { E_005C14A0 e[41]; s32 pad; } Row_005C14A0;
typedef struct {
    u8 pad0[0x1284];
    s32 base1284;
    u8 pad1288[0x1E78 - 0x1288];
    E_005C14A0 e1E78[1];
    u8 pad1E80[0x224C - 0x1E80];
    s32 base224C;
    s32 w2250[1];
    u8 pad2254[0x7A04 - 0x2254];
    s32 base7A04;
    E_005C14A0 e7A08[1];
    u8 pad7A10[0x921C - 0x7A10];
    s32 base921C;
} Tab_005C14A0;
typedef struct { u8 pad0[0xB7]; u8 fB7; } Cfg_005C14A0;
typedef struct { s32 w[16][400]; u8 pad6400[0x564]; s32 base; } Big_005C14A0;
extern Cfg_005C14A0 D_001A5810;
extern Big_005C14A0 D_001EC2E8;
extern int D_001F0A00[];
extern Row_005C14A0 D_000AD980[];
extern Row_005C14A0 D_001F9C20[];
extern Row_005C14A0 D_001F9C24[];
extern Row_005C14A0 D_000AD984[];

void func_0028C658(s32 idx, s32 *a1, s32 *a2) {
    *a1 = 0;
    *a2 = 0;
    if (idx >= 7000) {
        s32 b = D_001A5810.fB7;
        if (b) b--;
        if (D_001EC2E8.w[b][idx]) *a1 = D_001EC2E8.w[b][idx] + D_001EC2E8.base;
    } else if (idx >= 6000) {
        Tab_005C14A0 *t = (Tab_005C14A0 *)D_001F0A00;
        s32 b = D_001A5810.fB7;
        if (b) b--;
        if (t->e7A08[idx - 6000 + b].off) *a1 = t->base7A04 + t->e7A08[idx - 6000 + b].off;
    } else if (idx >= 5000) {
        Tab_005C14A0 *t = (Tab_005C14A0 *)D_001F0A00;
        if (t->e1E78[idx - 5000].off) *a1 = t->base1284 + t->e1E78[idx - 5000].off;
    } else if (idx >= 4000) {
        if ((D_000AD980[idx].e + D_001A5810.fB7)->off) {
            Tab_005C14A0 *t = (Tab_005C14A0 *)D_001F0A00;
            *a1 = t->base1284 + D_000AD980[idx].e[D_001A5810.fB7].off;
            if (D_000AD984[idx].e[D_001A5810.fB7].off) *a2 = t->base1284 + D_000AD984[idx].e[D_001A5810.fB7].off;
        }
    } else if (idx >= 3000) {
        Tab_005C14A0 *t = (Tab_005C14A0 *)D_001F0A00;
        if (t->e7A08[idx - 3000].off) *a1 = t->base7A04 + t->e7A08[idx - 3000].off;
    } else if (idx >= 2000) {
        Tab_005C14A0 *t = (Tab_005C14A0 *)D_001F0A00;
        s32 b = D_001A5810.fB7;
        if (b) b--;
        if (t->e7A08[idx - 2000 + b].off) *a1 = t->base7A04 + t->e7A08[idx - 2000 + b].off;
    } else if (idx >= 1000) {
        Tab_005C14A0 *t = (Tab_005C14A0 *)D_001F0A00;
        s32 b = D_001A5810.fB7;
        if (b) b--;
        if (t->w2250[idx - 1000 + b]) *a1 = t->base224C + t->w2250[idx - 1000 + b];
    } else {
        if ((D_001F9C20[idx].e + D_001A5810.fB7)->off) {
            Tab_005C14A0 *t = (Tab_005C14A0 *)D_001F0A00;
            *a1 = t->base921C + D_001F9C20[idx].e[D_001A5810.fB7].off;
            if (D_001F9C24[idx].e[D_001A5810.fB7].off) *a2 = t->base921C + D_001F9C24[idx].e[D_001A5810.fB7].off;
        }
    }
}
/* localdecomp:end func_0028C658 */

/* localdecomp:start func_0028C8B8 */
#include "vu0.h"

typedef struct {
    u32 handle;
    s16 track;
    s16 volume;
    s16 flags;
    s16 state;
    u8 padC[4];
    s16 f10;
    u8 pad12[2];
    s32 poll_interval;
    s32 sample_rate;
    u8 *obj;
    s32 slot;
    s32 f24;
} Chan_005C1700;

typedef struct {
    u32 w0;
    void *p4;
    u16 h8;
    s16 hA;
    s16 hC;
    s16 hE;
    u8 b10;
    u8 pad11[3];
    s32 w14;
    u8 pad18[4];
    u8 *obj;
    vu0_v4 v20;
    vu0_q q30;
    s32 w40;
    u8 pad44[0x14];
    u32 w58;
    u8 pad5C[0x24];
} Ent_005C1700;

typedef struct {
    u8 pad0[0xC0];
    Ent_005C1700 e[1];
} Tab_005C1700;

typedef struct {
    u8 pad0[0x1A];
    u16 h1A;
} G_005C1700;

extern Tab_005C1700 D_001FE020;
extern s32 D_002424D8;
__asm__(".extern D_002424D8, 4");
extern void func_0028C658(s32 idx, s32 *a1, s32 *a2);
extern void func_0028C638(s32, s32 *);
extern s32 func_00293F80_0028C658(u8 *);
extern void func_0028DC50(void *, long);
extern s32 func_00194768(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                       s32 a8, s32 a9, void *a10, long a11);

void func_0028C8B8(s32 track, s32 flags, u8 *obj, Chan_005C1700 *ch, s32 volume) {
    G_005C1700 *g;
    s32 first;
    s32 second;
    s32 x;
    s32 slot;
    s32 n;
    s32 j;
    s32 type;

    if (ch->handle != 0) {
        return;
    }
    func_0028C658(track, &first, &second);
    func_0028C638(track, &x);
    if (first == 0) {
        return;
    }
    slot = func_00293F80_0028C658(obj);
    if (slot == -1) {
        return;
    }
    ch->handle = 0xFFFFFFFF;
    ch->state = 1;
    ch->track = track;
    ch->poll_interval = 10;
    ch->sample_rate = 48000;
    ch->volume = volume;
    ch->f10 = 0;
    ch->flags = flags;
    ch->f24 = 600;
    ch->obj = obj;
    g = (G_005C1700 *)&D_002424D8;
    ch->slot = slot;
    j = slot;
    n = 0;
    D_001FE020.e[slot].hA = -1;
    D_001FE020.e[slot].hC = volume;
    D_001FE020.e[slot].h8 = g->h1A;
    D_001FE020.e[slot].p4 = g;
    D_001FE020.e[slot].obj = obj;
    D_001FE020.e[slot].w40 = 0;
    qzero(&D_001FE020.e[slot].q30);
    if (obj != 0) {
        *(vu0_q *)&D_001FE020.e[slot].v20 = *(vu0_q *)(obj + 0x10);
        D_001FE020.e[slot].v20.z = D_001FE020.e[slot].v20.z + 1.0f;
    } else {
        n = 0x11;
        qzero(&D_001FE020.e[slot].v20);
    }
    type = 8;
    D_001FE020.e[j].w0 = 0xFFFFFFFF;
    D_001FE020.e[j].b10 = type;
    D_001FE020.e[j].w58 = n;
    D_001FE020.e[j].w14 = 0;
    D_001FE020.e[j].hE = 0;
    func_00194768(first, second, 0, 0, ch->volume, 0, x, 0, 0, 1, func_0028DC50, (u32)ch);
}
/* localdecomp:end func_0028C8B8 */
