#include "common.h"

typedef struct {
    u32 handle;
    s16 track;
    s16 volume;
    s16 flags;
    s16 state;
    u8 pad8[4];
    s16 crossfade;
    u8 padE[2];
    s32 poll_interval;
    s32 sample_rate;
} Channel_005C1CB8;
typedef struct {
    u8 pad0[0xBC];
    Channel_005C1CB8 channel[1];
} Stream_005C1CB8;
typedef struct {
    s32 offset;
    s32 size;
} SoundEntry_005C1CB8;
typedef struct {
    u8 pad0[0x7A04];
    s32 base;
    SoundEntry_005C1CB8 entries[1];
} SoundTable_005C1CB8;

/* localdecomp:start func_L39_005C14A0 */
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
extern Cfg_005C14A0 D_L39_001A5810;
extern Big_005C14A0 D_001EC2E8;
extern int D_001F0A00[];
extern Row_005C14A0 D_L39_000AD980[];
extern Row_005C14A0 D_001F9C20[];
extern Row_005C14A0 D_001F9C24[];
extern Row_005C14A0 D_L39_000AD984[];

void func_L39_005C14A0(s32 idx, s32 *a1, s32 *a2) {
    *a1 = 0;
    *a2 = 0;
    if (idx >= 7000) {
        s32 b = D_L39_001A5810.fB7;
        if (b) b--;
        if (D_001EC2E8.w[b][idx]) *a1 = D_001EC2E8.w[b][idx] + D_001EC2E8.base;
    } else if (idx >= 6000) {
        Tab_005C14A0 *t = (Tab_005C14A0 *)D_001F0A00;
        s32 b = D_L39_001A5810.fB7;
        if (b) b--;
        if (t->e7A08[idx - 6000 + b].off) *a1 = t->base7A04 + t->e7A08[idx - 6000 + b].off;
    } else if (idx >= 5000) {
        Tab_005C14A0 *t = (Tab_005C14A0 *)D_001F0A00;
        if (t->e1E78[idx - 5000].off) *a1 = t->base1284 + t->e1E78[idx - 5000].off;
    } else if (idx >= 4000) {
        if ((D_L39_000AD980[idx].e + D_L39_001A5810.fB7)->off) {
            Tab_005C14A0 *t = (Tab_005C14A0 *)D_001F0A00;
            *a1 = t->base1284 + D_L39_000AD980[idx].e[D_L39_001A5810.fB7].off;
            if (D_L39_000AD984[idx].e[D_L39_001A5810.fB7].off) *a2 = t->base1284 + D_L39_000AD984[idx].e[D_L39_001A5810.fB7].off;
        }
    } else if (idx >= 3000) {
        Tab_005C14A0 *t = (Tab_005C14A0 *)D_001F0A00;
        if (t->e7A08[idx - 3000].off) *a1 = t->base7A04 + t->e7A08[idx - 3000].off;
    } else if (idx >= 2000) {
        Tab_005C14A0 *t = (Tab_005C14A0 *)D_001F0A00;
        s32 b = D_L39_001A5810.fB7;
        if (b) b--;
        if (t->e7A08[idx - 2000 + b].off) *a1 = t->base7A04 + t->e7A08[idx - 2000 + b].off;
    } else if (idx >= 1000) {
        Tab_005C14A0 *t = (Tab_005C14A0 *)D_001F0A00;
        s32 b = D_L39_001A5810.fB7;
        if (b) b--;
        if (t->w2250[idx - 1000 + b]) *a1 = t->base224C + t->w2250[idx - 1000 + b];
    } else {
        if ((D_001F9C20[idx].e + D_L39_001A5810.fB7)->off) {
            Tab_005C14A0 *t = (Tab_005C14A0 *)D_001F0A00;
            *a1 = t->base921C + D_001F9C20[idx].e[D_L39_001A5810.fB7].off;
            if (D_001F9C24[idx].e[D_L39_001A5810.fB7].off) *a2 = t->base921C + D_001F9C24[idx].e[D_L39_001A5810.fB7].off;
        }
    }
}
/* localdecomp:end func_L39_005C14A0 */

/* localdecomp:start func_L39_005C1700 */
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

extern Tab_005C1700 D_L39_001FE020;
extern s32 D_001D7D40_sda;
__asm__(".extern D_001D7D40_sda, 4");
extern void func_L39_005C14A0(s32 idx, s32 *a1, s32 *a2);
extern void func_003A1350(s32, s32 *);
extern s32 func_L39_005F30E0(u8 *);
extern void func_L39_005C2C78(void *, long);
extern s32 func_L39_00194768(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                       s32 a8, s32 a9, void *a10, long a11);

void func_L39_005C1700(s32 track, s32 flags, u8 *obj, Chan_005C1700 *ch, s32 volume) {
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
    func_L39_005C14A0(track, &first, &second);
    func_003A1350(track, &x);
    if (first == 0) {
        return;
    }
    slot = func_L39_005F30E0(obj);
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
    g = (G_005C1700 *)&D_001D7D40_sda;
    ch->slot = slot;
    j = slot;
    n = 0;
    D_L39_001FE020.e[slot].hA = -1;
    D_L39_001FE020.e[slot].hC = volume;
    D_L39_001FE020.e[slot].h8 = g->h1A;
    D_L39_001FE020.e[slot].p4 = g;
    D_L39_001FE020.e[slot].obj = obj;
    D_L39_001FE020.e[slot].w40 = 0;
    qzero(&D_L39_001FE020.e[slot].q30);
    if (obj != 0) {
        *(vu0_q *)&D_L39_001FE020.e[slot].v20 = *(vu0_q *)(obj + 0x10);
        D_L39_001FE020.e[slot].v20.z = D_L39_001FE020.e[slot].v20.z + 1.0f;
    } else {
        n = 0x11;
        qzero(&D_L39_001FE020.e[slot].v20);
    }
    type = 8;
    D_L39_001FE020.e[j].w0 = 0xFFFFFFFF;
    D_L39_001FE020.e[j].b10 = type;
    D_L39_001FE020.e[j].w58 = n;
    D_L39_001FE020.e[j].w14 = 0;
    D_L39_001FE020.e[j].hE = 0;
    func_L39_00194768(first, second, 0, 0, ch->volume, 0, x, 0, 0, 1, func_L39_005C2C78, (u32)ch);
}
/* localdecomp:end func_L39_005C1700 */

/* localdecomp:start func_L39_005C18C8 */
typedef struct {
    s32 handle;
    s16 track;
    s16 volume;
    s16 flags;
    s16 state;
    u8 padC[0x14];
    s32 f20;
    u8 pad24[4];
} Chan_005C18C8;
typedef struct {
    u8 pad0[0x6C];
    Chan_005C18C8 ch[2];
} State_005C18C8;
extern u8 D_00225660[];
extern void func_0038CC88(void *, void *, s32);
extern void func_0038CB78(void *, s32, s32);
extern void func_194888(s32);

s32 func_L39_005C18C8(void) {
    State_005C18C8 *s = (State_005C18C8 *)D_00225660;
    if (s->ch[0].state != 0) {
        return 0;
    }
    if (s->ch[1].state != 3) {
        return 0;
    }
    if (s->ch[1].handle == 0) {
        return 0;
    }
    func_0038CC88(&s->ch[0], &s->ch[1], 0x28);
    func_0038CB78(&s->ch[1], 0, 0x28);
    s->ch[1].track = -1;
    s->ch[1].f20 = -1;
    func_194888(s->ch[0].handle);
    s->ch[0].state = 4;
    return 1;
}
/* localdecomp:end func_L39_005C18C8 */

/* localdecomp:start func_L39_005C1968 */
extern u8 D_00225660[];
typedef struct { int offset, size; } SoundEntry_005C1968;
typedef struct { char pad[0x7a04]; int base; SoundEntry_005C1968 entries[1]; } SoundTable_005C1968;
typedef struct {
    unsigned int handle;
    short track, volume, flags, state, fade, unknown, crossfade, unknown2;
    int poll_interval, sample_rate;
    char tail[8];
} StreamChannel_005C1968;
typedef struct { u8 pad[0x44]; StreamChannel_005C1968 channel[3]; } StreamState_005C1968;
extern int D_001F0A00[];
extern int func_00194768(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);
extern void func_001325E8(int, void (*)(int, long), unsigned long);
extern void func_001336D0(void (*)(s32));
extern void func_003A2938(int, long);

/* from rac2-decomp's func_002B6D80 */
void func_L39_005C1968(int index, int mode, int volume)
{
    StreamState_005C1968 *s = (StreamState_005C1968 *)D_00225660;
    SoundTable_005C1968 *d;
    long first, second;
    int offset;
    if (s->channel[0].handle) return;
    d = (SoundTable_005C1968 *)D_001F0A00;
    offset = d->entries[index].offset;
    if (!offset) return;
    s->channel[0].handle = 0xffffffffU;
    s->channel[0].state = 1;
    s->channel[0].track = index;
    s->channel[0].flags = mode;
    s->channel[0].poll_interval = 10;
    s->channel[0].sample_rate = 48000;
    s->channel[0].volume = volume;
    s->channel[0].crossfade = 0;
    first = offset + d->base;
    second = d->entries[index + 1].offset + d->base;
    func_00194768(first, second, 0, 0, (short)volume, 0, 1, 0, 0, 1,
                  func_003A2938, (unsigned int)&s->channel[0]);
}
/* localdecomp:end func_L39_005C1968 */

/* localdecomp:start func_L39_005C1A60 */
extern s32 D_L39_00243478;
extern s32 D_L39_0024347C;
extern s16 D_L39_002256AE[];
extern s32 func_L39_005B43C8(s32 a0, s32 a1);
extern void func_L01_0045F1E8(s32 a0, s32 a1);
extern void func_L39_005C1AC0(s32 a0, s32 a1, s32 a2);

void func_L39_005C1A60(s32 a0, s32 a1) {
    s32 x;
    D_L39_00243478 = a0;
    D_L39_0024347C = a1 - a0 + 1;
    x = func_L39_005B43C8(a0, a1) * 2;
    if (D_L39_002256AE[0] == 4) {
        func_L01_0045F1E8(x, -1);
    } else {
        func_L39_005C1AC0(x, 1, 1024);
    }
}
/* localdecomp:end func_L39_005C1A60 */

/* localdecomp:start func_L39_005C1AC0 */
extern u8 D_00225660[];
typedef struct { int offset, size; } SoundEntry;
typedef struct { char pad[0x7a04]; int base; SoundEntry entries[1]; } SoundTable;
typedef struct {
    unsigned int handle;
    short track, volume, flags, state, fade, unknown, crossfade, unknown2;
    int poll_interval, sample_rate;
    char tail[8];
} StreamChannel;
typedef struct { u8 pad[0x44]; StreamChannel channel[3]; } StreamState;
extern int D_001F0A00[];
extern int func_00194768(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);
extern void func_001325E8(int, void (*)(int, long), unsigned long);
extern void func_001336D0(void (*)(s32));
extern void func_003A2A50(int, long);

/* from rac2-decomp's func_002B6E78 */
void func_L39_005C1AC0(int index, int mode, int volume)
{
    StreamState *s;
    SoundTable *d;
    long first, second;
    int offset;
    if (index < 0) return;
    s = (StreamState *)D_00225660;
    if (s->channel[0].handle) return;
    d = (SoundTable *)D_001F0A00;
    offset = d->entries[index].offset;
    if (!offset) return;
    s->channel[0].handle = 0xffffffffU;
    s->channel[0].state = 1;
    s->channel[0].poll_interval = 10;
    s->channel[0].sample_rate = 48000;
    s->channel[0].track = index;
    s->channel[0].flags = mode;
    s->channel[0].volume = volume;
    s->channel[0].crossfade = 0;
    first = offset + d->base;
    second = d->entries[index + 1].offset + d->base;
    func_00194768(first, second, 0, 0, (short)volume, 0, 1, 0, 0, 0,
                  func_003A2A50, (unsigned int)&s->channel[0]);
}
/* localdecomp:end func_L39_005C1AC0 */

/* localdecomp:start func_L39_005C1BB8 */
extern void func_003A29F8(int, long);

/* from rac2-decomp's func_002B6D80 */
void func_L39_005C1BB8(int index, int mode, int volume)
{
    StreamState *s = (StreamState *)D_00225660;
    SoundTable *d;
    long first, second;
    int offset;

    if (s->channel[0].state == 9) return;
    if (s->channel[0].handle == 0 || s->channel[0].handle == 0xffffffffU) return;
    d = (SoundTable *)D_001F0A00;
    offset = d->entries[index + 1].offset;
    if (!offset) return;
    s->channel[0].track = index;
    s->channel[0].state = 9;
    s->channel[0].flags = mode;
    s->channel[0].poll_interval = 10;
    s->channel[0].sample_rate = 48000;
    s->channel[0].volume = volume;
    s->channel[0].crossfade = 0;
    first = offset + d->base;
    second = d->entries[index].offset + d->base;
    func_00194768(first, second, 0, 0, (short)volume, 0, 1, s->channel[0].handle, 0, 8,
                  func_003A29F8, (unsigned int)&s->channel[0]);
}
/* localdecomp:end func_L39_005C1BB8 */

/* localdecomp:start func_L39_005C1CB8 */
extern Stream_005C1CB8 D_225660;
extern SoundTable_005C1CB8 D_1F0A00;
extern void func_003A29A8(s32 a0, long a1);
extern s32 func_194768(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                       s32 a8, s32 a9, void *a10, long a11);

s32 func_L39_005C1CB8(s32 track, s32 index, s32 mode, s32 volume) {
    Stream_005C1CB8 *st = &D_225660;
    SoundTable_005C1CB8 *d;
    long first;
    s32 offset;

    if (st->channel[0].handle == 0) {
        d = &D_1F0A00;
        offset = d->entries[index].offset;
        if (offset) {
            st->channel[0].flags = mode;
            st->channel[0].handle = 0xFFFFFFFFU;
            st->channel[0].track = track;
            st->channel[0].poll_interval = 10;
            st->channel[0].sample_rate = 48000;
            st->channel[0].state = 1;
            st->channel[0].crossfade = 1;
            st->channel[0].volume = volume;
            first = offset + d->base;
            func_194768(first, 0, 0, 0, (s16)volume, 0, 1, 0, 0, 32,
                        func_003A29A8, (u32)&st->channel[0]);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_005C1CB8 */
