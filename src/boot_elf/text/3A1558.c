#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_003A2998(s32, s32, s32);
extern void func_003A15F0(s32 a, s32 idx);
extern void func_003A2330();
extern s32 func_003A2AF0(s32, s32, s32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003A2958(void);
extern void func_003A2028(void);
extern void func_003A16D0(void);
extern s32 func_003A2A80();
extern void func_003A1598(void);
extern void func_003A1638(s32);
extern s32 func_003A2A30();
extern s32 func_003A2AF0();
/* --- end of declarations from other files --- */

/* declarations of 3A0EC0.c's earlier functions (tools/port_from_us.py) */
extern s32 D_001D5B94_003A1148;
extern s32 D_001D5B90_003A1148;
extern s32 D_001D5B8C;
extern s32 D_001D6D98;
extern s32 D_001D6D9C_003A1148;
extern s32 D_001D6DA0_003A1148;
extern u8 *D_001D6DA8_003A1148;
extern f32 D_002259B0[];
extern void func_003A8E10(void);
extern void func_00382BF0(s32, s32, s32, f32, f32, f32, f32);
extern void func_003877A0();
extern void func_003A8C70();
extern void func_003B35D0();
extern s32 D_001D6D98;
extern s32 D_001D5B90[];
extern s32 D_001D5B90[];
extern s32 D_001D5B94[];
extern s32 D_001D4CEC[];
extern u8  D_001D5B78[];
extern s32 D_001D9FD0[];
extern s32 D_001A7430[];
extern s32 D_001D6DA4[];
extern s32 D_001D6D9C[];
extern s32 D_001D6DA0[];
extern s32 D_001D6DA8[];
extern s32 D_001D5B90[];
extern s32 D_001D5B94[];
extern s32 D_001D4CEC[];
extern u8  D_001D5B78[];
extern s32 D_001D9FD0[];
extern s32 D_001A7430[];
extern s32 D_001D6DA4[];
extern s32 D_001D6D9C[];
extern s32 D_001D6DA0[];
extern s32 D_001D6DA8[];
extern u8 D_001D5B78[];
extern s32 D_001A7430[];
extern s32 D_001D9FD0_003A12C0[1];
extern s32 D_001D5B90_003A12C0;
extern s32 D_001D5B94_003A12C0;
extern s32 D_001D4CEC_003A12C0;
extern s32 D_001D6DA4_003A12C0;
extern s32 D_001D6D9C_003A12C0;
extern s32 D_001D6DA0_003A12C0;
extern s32 D_001D6DA8_003A12C0;
extern s32 D_001D5B90_003A1398;
extern s32 D_001D5B94_003A1398;
extern s32 D_001A7430_003A1398[];
extern s32 D_001D9FD0_003A1398[1];
extern s32 D_001D6DA4_003A1398;
extern s32 D_001D6D9C_003A1398;
extern s32 D_001D6DA0_003A1398;
extern s32 D_001D6DA8_003A1398;
extern u32 *D_001DA050_003A1428;
extern u32 *D_001DA050_0039C02A;
extern s32 D_00227400_003A1428[];
extern s32 D_00225700_003A1428[];
extern u32 D_001D4CF8_003A1428;
extern u8 D_001D0560[];
extern void func_0038A798();

/* localdecomp:start func_003A1558 */
extern s32 func_0013CA30(s32, s32, s32, s32);
/* Calls func_0013CA30 with (7, 0xA000, 0, 1) as part of starting up the sound and streaming
   system. */
void func_003A1558(void) {
    func_0013CA30(7, 0xA000, 0, 1);
}
/* localdecomp:end func_003A1558 */

/* localdecomp:start func_003A1580 */
/* Load-completion callback: stores result at the address passed as user data, if there is one. */
void func_003A1580(s32 result, long user_data) {

    s32 *dest = (s32 *)(u32)user_data;
    if (dest != 0) {
        *dest = result;
    }
}
/* localdecomp:end func_003A1580 */

/* localdecomp:start func_003A1598 */
extern s32 func_003A1580_003A1598();
extern void func_0013BAB8(s32, s32, void *, unsigned long, s32);
typedef struct { u8 p0[0x79A4]; s32 f79A4; u8 p1[0x10]; s32 f79B8; } S_C170a;
typedef struct { u8 p0[0x90]; u32 f90; } S_C170b;
extern S_C170a D_00160C40[];
extern S_C170b D_001A30B0_003A1598[];
/* Starts loading the first sound bank from disc into bank slot 0, which reads -1 until the load
   finishes. */
void func_003A1598(void) {
    D_001A30B0_003A1598[0].f90 = 0xFFFFFFFF;
    func_0013BAB8(D_00160C40[0].f79B8 + D_00160C40[0].f79A4, 0, &func_003A1580_003A1598, (unsigned long) ((long) &D_001A30B0_003A1598[0].f90 << 0x20) >> 0x20, D_00160C40[0].f79A4);
}
/* localdecomp:end func_003A1598 */

/* localdecomp:start func_003A15F0 */
typedef struct { u8 pad[0x90]; u32 a[1]; } S_39C1C8;
extern S_39C1C8 D_001A30B0_003A15F0[];
extern void func_003A1580();
extern void func_13BC30(s32, void *, unsigned long);
/* Starts loading a sound bank from the given address into bank slot slot, which reads -1 until
   the load finishes. */
void func_003A15F0(s32 bank_data, s32 slot) {
    S_39C1C8 *sound = D_001A30B0_003A15F0;
    u32 *slots = sound->a;
    u32 *bank_slot = slots + slot;
    *bank_slot = 0xFFFFFFFF;
    func_13BC30(bank_data, func_003A1580, (u32)bank_slot);
}
/* localdecomp:end func_003A15F0 */

/* localdecomp:start func_003A1638 */
typedef struct { u8 pad[0x90]; u32 a[1]; u32 b[1]; } S_3A14F8;
typedef struct { s32 v; s32 w; } E_3A14F8;
typedef struct { u8 pad0[0x79A4]; s32 f79A4; u8 pad1[0x79E8 - 0x79A8]; E_3A14F8 e[1]; } G_3A14F8;
extern S_3A14F8 D_001A30B0_003A1638[];
extern G_3A14F8 D_00160C40_003A1638[];
extern void func_003A1580();
/* Starts loading sound bank idx from disc into bank slot idx + 1, or clears that slot if the
   table of contents has no such bank. */
void func_003A1638(s32 bank) {
    G_3A14F8 *toc = D_00160C40_003A1638;
    s32 sector = toc->e[bank].v;
    S_3A14F8 *sound;
    u32 *slots;
    if (sector) {
        sound = D_001A30B0_003A1638;
        slots = sound->b;
        sound->a[bank + 1] = 0xFFFFFFFF;
        ((void (*)(s32, s32, void *, unsigned long))func_0013BAB8)(sector + toc->f79A4, 0, func_003A1580, (u32)(slots + bank));
    } else {
        D_001A30B0_003A1638->a[bank + 1] = 0;
    }
}
/* localdecomp:end func_003A1638 */

/* localdecomp:start func_003A16D0 */
typedef struct {
    u8 p0[0x24];
    s32 f24;
    u8 p28[0x3C - 0x28];
    s16 f3C;
    u8 p3E[2];
    u8 f40;
    u8 f41;
    u8 f42;
    u8 f43;
    s32 f44;
    u8 p48[0x4E - 0x48];
    s16 f4E;
    u8 p50[0x6C - 0x50];
    s32 f6C;
    u8 p70[0x76 - 0x70];
    s16 f76;
    u8 p78[0xBC - 0x78];
    s32 fBC;
    u8 pC0[0xC6 - 0xC0];
    s16 fC6;
} S_1CCFD0_003A1590;
extern S_1CCFD0_003A1590 D_1CCFD0_003A16D0;
extern void func_003A1558(void);
extern void func_003A1730(void);

/* Resets the sound and streaming state, with no music track or stream sound queued, then runs
   the low-level set-up and installs the disc read callback. */
void func_003A16D0(void) {
    s32 none = -1;
    D_1CCFD0_003A16D0.f40 = 0x20;
    D_1CCFD0_003A16D0.f41 = 0;
    D_1CCFD0_003A16D0.f42 = 0;
    D_1CCFD0_003A16D0.f43 = 0;
    D_1CCFD0_003A16D0.f44 = 0;
    D_1CCFD0_003A16D0.f4E = 0;
    D_1CCFD0_003A16D0.f6C = 0;
    D_1CCFD0_003A16D0.f76 = 0;
    D_1CCFD0_003A16D0.fBC = 0;
    D_1CCFD0_003A16D0.fC6 = 0;
    D_1CCFD0_003A16D0.f24 = none;
    D_1CCFD0_003A16D0.f3C = none;
    func_003A1558();
    func_003A1730();
}
/* localdecomp:end func_003A16D0 */

/* localdecomp:start func_003A1730 */
extern void func_13CF40(void (*)());
extern void func_003A2BF8();
 
/* Installs func_003A2BF8 as the disc drive's completion callback. */
void func_003A1730(void) {
    func_13CF40(func_003A2BF8);
}
/* localdecomp:end func_003A1730 */

/* localdecomp:start func_003A1750 */
/* Writes the volume group for a stream sound to group: 6 for sound ids from 6000 up, otherwise
   2. */
void func_003A1750(s32 sound_id, s32 *group) {
    if (sound_id >= 0x1770) {
        *group = 6;
    } else {
        *group = 2;
    }
}
/* localdecomp:end func_003A1750 */

/* localdecomp:start func_003A1770 */
typedef struct { s32 a, b; } P_39C2E8;
typedef struct { P_39C2E8 l[0x29]; s32 pad; } R_39C2E8;
typedef union {
    struct { u8 p[0x1284]; s32 base; } d;
    struct { u8 p[0x1E78]; P_39C2E8 t[1]; } c;
    struct { u8 p[0x224C]; s32 base; s32 t[1]; } g;
    struct { u8 p[0x2648]; s32 t[1][400]; } a;
    struct { u8 p[0x7A04]; s32 base; P_39C2E8 e[1]; } b;
    struct { u8 p[0x921C]; s32 base; } h;
} S_160C40_39C2E8;
typedef struct { u8 p[0xB7]; u8 fB7; } S_143950_39C2E8;
extern S_160C40_39C2E8 D_160C40_003A1770;
extern R_39C2E8 D_1DBC0[];
extern R_39C2E8 D_169E60[];
extern R_39C2E8 D_169E64[];
extern R_39C2E8 D_1DBC4[];
extern S_143950_39C2E8 D_00143950_003A1770;
/* Looks up where stream sound id lies on disc. The id's thousands pick the table, and some
   tables depend on the byte at D_00143950+0xB7 (probably the language); main_sector and
   second_sector are left 0 when there is no such stream. */
void func_003A1770(s32 sound_id, s32 *main_sector, s32 *second_sector) {
    *main_sector = 0;
    *second_sector = 0;
    if (sound_id >= 7000) {
        s32 offset;
        s32 language = D_00143950_003A1770.fB7;
        if (language) language--;
        offset = *(D_160C40_003A1770.a.t[language] - 7000 + sound_id);
        if (offset) *main_sector = offset + D_160C40_003A1770.g.base;
    } else if (sound_id >= 6000) {
        s32 offset;
        s32 language = D_00143950_003A1770.fB7;
        if (language) language--;
        language -= 6000;
        offset = D_160C40_003A1770.b.e[sound_id + language].a;
        if (offset) *main_sector = D_160C40_003A1770.b.base + offset;
    } else if (sound_id >= 5000) {
        s32 offset;
        offset = D_160C40_003A1770.c.t[sound_id - 5000].a;
        if (offset) *main_sector = D_160C40_003A1770.d.base + offset;
    } else if (sound_id >= 4000) {
        s32 offset;
        offset = *(s32 *)((u8 *)&D_1DBC0[sound_id] + D_00143950_003A1770.fB7 * 8);
        if (offset) {
            s32 second_offset;
            *main_sector = D_160C40_003A1770.d.base + offset;
            second_offset = D_1DBC4[sound_id].l[D_00143950_003A1770.fB7].a;
            if (second_offset) *second_sector = D_160C40_003A1770.d.base + second_offset;
        }
    } else if (sound_id >= 3000) {
        s32 offset;
        offset = D_160C40_003A1770.b.e[sound_id - 3000].a;
        if (offset) *main_sector = D_160C40_003A1770.b.base + offset;
    } else if (sound_id >= 2000) {
        s32 offset;
        s32 language = D_00143950_003A1770.fB7;
        if (language) language--;
        language -= 2000;
        offset = D_160C40_003A1770.b.e[sound_id + language].a;
        if (offset) *main_sector = D_160C40_003A1770.b.base + offset;
    } else if (sound_id >= 1000) {
        s32 offset;
        s32 language = D_00143950_003A1770.fB7;
        if (language) language--;
        language -= 1000;
        offset = D_160C40_003A1770.g.t[sound_id + language];
        if (offset) *main_sector = D_160C40_003A1770.g.base + offset;
    } else {
        s32 offset;
        offset = *(s32 *)((u8 *)&D_169E60[sound_id] + D_00143950_003A1770.fB7 * 8);
        if (offset) {
            s32 second_offset;
            *main_sector = D_160C40_003A1770.h.base + offset;
            second_offset = D_169E64[sound_id].l[D_00143950_003A1770.fB7].a;
            if (second_offset) *second_sector = D_160C40_003A1770.h.base + second_offset;
        }
    }
}
/* localdecomp:end func_003A1770 */

/* localdecomp:start func_003A19D0 */
#include "vu0.h"
typedef int Q_003A19D0 __attribute__((mode(TI)));
typedef union { Q_003A19D0 q; f32 f[4]; } V_003A19D0;
typedef struct {
    u32 h; void *p4; s16 f8; s16 fA; s16 fC; s16 fE; u8 f10; u8 p11[3]; s32 f14; u8 p18[4]; s32 f1C;
    V_003A19D0 v20; Q_003A19D0 q30; s32 f40; u8 p44[0x14]; s32 f58; u8 p5C[0x24];
} R_003A19D0;
typedef struct { u8 pad[0xC0]; R_003A19D0 r[1]; } S_1A30B0_003A19D0;
typedef struct {
    u32 h; s16 f4; s16 f6; s16 f8; s16 fA; s16 p0C; s16 p0E; s16 f10; s16 p12; s32 f14; s32 f18; s32 f1C; s32 f20; s32 f24;
} P_003A19D0;
typedef struct { u8 p[0x1A]; s16 f1A; } G_003A19D0;
extern S_1A30B0_003A19D0 D_001A30B0_003A19D0;
__asm__(".extern D_001D6DC0_003A19D0, 8");
extern G_003A19D0 D_001D6DC0_003A19D0[] __attribute__((section(".sdata")));
extern void func_003A1770(s32, s32 *, s32 *);
extern void func_003A1750(s32, s32 *);
extern s32 func_003A5380(s32);
extern void func_003A2CB8(s32, long);
extern void func_13CB20(long,long,s32,s32,s16,s32,s32,s32,s32,s32,void*,unsigned long);
/* Starts stream sound sound_id into the given channel: takes a free sound slot, places it at the
   source moby (1 unit up) if there is one, and asks for the stream. Does nothing if the channel
   is busy, the sound has no data or no slot is free. */
void func_003A19D0(s32 sound_id, s32 flags, s32 moby, s32 *channel_words, s32 volume) {
    P_003A19D0 *channel = (P_003A19D0 *)channel_words;
    s32 main_sector, second_sector, volume_group;
    s32 slot, j, n;
    G_003A19D0 *entry;
    /* A non-zero handle means the channel is in use; -1 marks a request that has not come back
       yet. */
    if (channel->h != 0) return;
    func_003A1770(sound_id, &main_sector, &second_sector);
    func_003A1750(sound_id, &volume_group);
    if (main_sector == 0) return;
    slot = func_003A5380(moby);
    if (slot == -1) return;
    j = slot;
    channel->h = 0xFFFFFFFF;
    channel->f4 = sound_id;
    channel->fA = 1;
    channel->f14 = 10;
    channel->f18 = 0xBB80;
    channel->f24 = 0x258;
    channel->f8 = flags;
    channel->f6 = volume;
    channel->f10 = 0;
    channel->f1C = moby;
    entry = D_001D6DC0_003A19D0;
    channel->f20 = slot;
    D_001A30B0_003A19D0.r[slot].fA = -1;
    D_001A30B0_003A19D0.r[slot].fC = volume;
    D_001A30B0_003A19D0.r[slot].f8 = entry->f1A;
    D_001A30B0_003A19D0.r[slot].p4 = entry;
    D_001A30B0_003A19D0.r[slot].f1C = moby;
    D_001A30B0_003A19D0.r[slot].f40 = 0;
    qzero(&D_001A30B0_003A19D0.r[slot].q30);
    n = 0;
    if (moby != 0) {
        D_001A30B0_003A19D0.r[slot].v20.q = *(Q_003A19D0 *)(moby + 0x10);
        D_001A30B0_003A19D0.r[slot].v20.f[2] += 1.0f;
    } else {
        n = 0x11;
        qzero(&D_001A30B0_003A19D0.r[slot].v20.q);
    }
    D_001A30B0_003A19D0.r[j].f58 = n;
    D_001A30B0_003A19D0.r[j].f10 = 8;
    D_001A30B0_003A19D0.r[j].fE = 0;
    D_001A30B0_003A19D0.r[j].f14 = 0;
    D_001A30B0_003A19D0.r[j].h = 0xFFFFFFFF;
    func_13CB20(main_sector, second_sector, 0, 0, channel->f6, 0, volume_group, 0, 0, 1, func_003A2CB8, (u32)channel);
}
/* localdecomp:end func_003A19D0 */

/* localdecomp:start func_003A1B98 */
extern void func_0038CF58(void *, s32, s32);
extern void func_0038D068(u8 *, u8 *, s32);
extern void func_0013CC40(s32);
typedef struct {
    u8 pad0[0x6C];
    s32 f6C;
    u8 pad1[0x76 - 0x70];
    s16 f76;
    u8 pad2[0x94 - 0x78];
    s32 f94;
    s16 f98;
    u8 pad3[0x9E - 0x9A];
    s16 f9E;
    u8 pad4[0xB4 - 0xA0];
    s32 fB4;
} S_001CCFD0_0039C710;
extern S_001CCFD0_0039C710 D_001CCFD0_003A1B98[];
/* If the dialogue channel is idle and the queued one is ready, moves the queued channel into it
   and starts playback. Returns 1 if it did. */
s32 func_003A1B98(void) {
    S_001CCFD0_0039C710 *sound = D_001CCFD0_003A1B98;

    if (sound->f76 == 0 && sound->f9E == 3) {
        if (sound->f94 != 0) {
            func_0038D068((u8 *)&sound->f6C, (u8 *)&sound->f94, 0x28);
            func_0038CF58(&sound->f94, 0, 0x28);
            sound->f98 = -1;
            sound->fB4 = -1;
            func_0013CC40(sound->f6C);
            sound->f76 = 4;
            return 1;
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_003A1B98 */

/* localdecomp:start func_003A1C38 */
typedef struct { u8 pad0[0x44]; u32 f44; s16 f48; s16 f4A; s16 f4C; s16 f4E; u8 pad50[4]; s16 f54; u8 pad56[2]; s32 f58; s32 f5C; } S_1CCFD0_0039C7B0;
typedef struct { u8 pad[0x7A04]; s32 base; struct { s32 a; s32 b; } e[1]; } S_160C40_0039C7B0;
extern S_1CCFD0_0039C7B0 D_1CCFD0_003A1C38;
extern S_160C40_0039C7B0 D_160C40_003A1C38;
extern void func_003A2D38(s32, long);
extern void func_13CB20(long,long,s32,s32,s16,s32,s32,s32,s32,s32,void*,unsigned long);
/* Starts preparing music track track on the main music channel, reading the track's two disc
   locations from the table of contents; the channel is ready when the callback comes. Does
   nothing if the channel is busy or the track has no data. */
void func_003A1C38(s32 track, s32 flags, s32 volume) {
 long first_sector, second_sector;
 if (D_1CCFD0_003A1C38.f44 == 0) {
 if (D_160C40_003A1C38.e[track].a != 0) {
D_1CCFD0_003A1C38.f44 = 0xFFFFFFFF;
D_1CCFD0_003A1C38.f4E = 1;
D_1CCFD0_003A1C38.f48 = track;
D_1CCFD0_003A1C38.f4A = volume;
second_sector = D_160C40_003A1C38.e[track + 1].a + D_160C40_003A1C38.base;
first_sector = D_160C40_003A1C38.e[track].a + D_160C40_003A1C38.base;
D_1CCFD0_003A1C38.f4C = flags;
D_1CCFD0_003A1C38.f58 = 10;
D_1CCFD0_003A1C38.f5C = 0xBB80;
D_1CCFD0_003A1C38.f54 = 0;
func_13CB20((s32)first_sector, (s32)second_sector, 0, 0, (s16)volume, 0, 1, 0, 0, 1, func_003A2D38, (u32)&D_1CCFD0_003A1C38.f44);
}}}
/* localdecomp:end func_003A1C38 */

/* localdecomp:start func_003A1D30 */
typedef struct { u8 p0[0x44]; u32 f44; s16 f48; s16 f4A; s16 f4C; s16 f4E; u8 p50[4]; s16 f54; u8 p56[2]; s32 f58; s32 f5C; } S_CFD0_8A8;
typedef struct { u8 p0[0x7A04]; s32 f7A04; s32 t[1]; } S_160_8A8;
extern S_CFD0_8A8 D_1CCFD0_003A1D30;
extern S_160_8A8 D_00160C40_003A1D30;
extern void func_003A2E50();
extern void func_13CB20(long,long,s32,s32,s16,s32,s32,s32,s32,s32,void*,unsigned long);
/* Starts music track track on the main music channel. Does nothing if track is negative, the
   channel is busy or the track has no data. */
void func_003A1D30(s32 track, s32 flags, s32 volume) {
 long first_sector, second_sector; s32 offset;
 if (track >= 0) { if (D_1CCFD0_003A1D30.f44 == 0) { offset = D_00160C40_003A1D30.t[track*2]; if (offset != 0) {
D_1CCFD0_003A1D30.f48 = track;
first_sector = offset + D_00160C40_003A1D30.f7A04;
D_1CCFD0_003A1D30.f44 = 0xFFFFFFFF;
D_1CCFD0_003A1D30.f4E = 1;
D_1CCFD0_003A1D30.f4C = flags;
D_1CCFD0_003A1D30.f58 = 10;
D_1CCFD0_003A1D30.f4A = volume;
D_1CCFD0_003A1D30.f5C = 0xBB80;
D_1CCFD0_003A1D30.f54 = 0;
second_sector = D_00160C40_003A1D30.t[(track+1)*2] + D_00160C40_003A1D30.f7A04;
func_13CB20((s32)first_sector, (s32)second_sector, 0, 0, volume, 0, 1, 0, 0, 0, func_003A2E50, (unsigned long)((long)&D_1CCFD0_003A1D30.f44 << 0x20) >> 0x20);
}}}}
/* localdecomp:end func_003A1D30 */

/* localdecomp:start func_003A1E28 */
typedef struct { u8 p0[0x44]; u32 f44; s16 f48; s16 f4A; s16 f4C; s16 f4E; u8 p50[4]; s16 f54; u8 p56[2]; s32 f58; s32 f5C; } S_1CCFD0_39C9A0;
typedef struct { u8 p0[0x7A04]; s32 base; struct { s32 a; s32 b; } e[1]; } S_160C40_39C9A0;
extern S_1CCFD0_39C9A0 D_1CCFD0_003A1E28;
extern S_160C40_39C9A0 D_160C40_003A1E28;
extern void func_003A2DF8();
extern void func_13CB20(long,long,s32,s32,s16,s32,s32,s32,s32,s32,void*,unsigned long);
/* Asks for track track to take over from the music now playing on the main channel, passing the
   current handle so the stream follows it. Does nothing if that channel is empty, still waiting
   or already being replaced. */
void func_003A1E28(s32 track, s32 flags, s32 volume) {
    u32 handle; long first_sector, second_sector;
    if (D_1CCFD0_003A1E28.f4E != 9) {
        handle = D_1CCFD0_003A1E28.f44;
        if (handle != 0) {
          if (handle != 0xFFFFFFFFu) {
            if (D_160C40_003A1E28.e[track + 1].a != 0) {
                D_1CCFD0_003A1E28.f48 = track;
                second_sector = D_160C40_003A1E28.e[track + 2].a + D_160C40_003A1E28.base;
                D_1CCFD0_003A1E28.f4E = 9;
                first_sector = D_160C40_003A1E28.e[track + 3].a + D_160C40_003A1E28.base;
                D_1CCFD0_003A1E28.f58 = 10;
                D_1CCFD0_003A1E28.f5C = 0xBB80;
                D_1CCFD0_003A1E28.f4A = volume;
                D_1CCFD0_003A1E28.f4C = flags;
                D_1CCFD0_003A1E28.f54 = 0;
                func_13CB20((s32)first_sector, (s32)second_sector, 0, 0, (s16)volume, 0, 1, handle, 0, (flags & 1) << 2, func_003A2DF8, (u32)&D_1CCFD0_003A1E28.f44);
            }
          }
        }
    }
}
/* localdecomp:end func_003A1E28 */

/* localdecomp:start func_003A1F40 */
typedef struct { int offset, size; } SoundEntry;
typedef struct { char pad[0x7a04]; int base; SoundEntry entries[1]; } SoundTable;
typedef struct {
    unsigned int handle;
    short track, volume, flags, state, fade, unknown, crossfade, unknown2;
    int poll_interval, sample_rate;
    char tail[8];
} StreamChannel;
typedef struct { u8 pad[0x74]; StreamChannel channel[3]; } StreamState;
extern u8 D_001CCFD0_003A1F40[];
extern int func_0013CB20(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);
extern void func_003A2DA8(int, long);

/* Starts the single stream at table entry index on the second music channel, used for the
   transition between tracks, and records track as its track number. Returns 1 if started, 0 if
   the channel is busy or there is no data. */
int func_003A1F40(int track, int index, int flags, int volume)
{
    StreamState *sound = (StreamState *)D_001CCFD0_003A1F40;
    SoundTable *toc;
    long sector;
    int offset;
    if (sound->channel[2].handle == 0) {
        toc = (SoundTable *)D_00160C40;
        offset = toc->entries[index].offset;
        if (offset) {
            sound->channel[2].flags = flags;
            sound->channel[2].handle = 0xffffffffU;
            sound->channel[2].track = track;
            sound->channel[2].poll_interval = 10;
            sound->channel[2].sample_rate = 48000;
            sound->channel[2].state = 1;
            sound->channel[2].crossfade = 1;
            sound->channel[2].volume = volume;
            sector = offset + toc->base;
            func_0013CB20(sector, 0, 0, 0, (short)volume, 0, 1, 0, 0, 32,
                          func_003A2DA8, (unsigned int)&sound->channel[2]);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_003A1F40 */

typedef struct {
    u8 p0[0x2C]; s16 f2C; u8 p2E[0xE]; s16 f3C; s16 f3E; u8 p40[4];
    s32 f44; s16 f48; u8 p4A[2]; s16 f4C; s16 f4E; u8 p50[0x1C];
    s32 f6C; u8 p70[4]; s16 f74; s16 f76; u8 p78[0x1C];
    s32 f94; u8 p98[4]; s16 f9C; s16 f9E; u8 pA0[0x1C];
    s32 fBC; u8 pC0[4]; s16 fC4; s16 fC6;
} S_1CCFD0_39CBA0;
extern S_1CCFD0_39CBA0 D_1CCFD0_003A2028;
extern s32 D_001D6DB8_003A2028;
extern s32 D_001D9FF0_003A2028;
extern s32 func_13B620_003A2028();
extern void func_13CA28(void);
extern void func_13CAE8();
extern s32 func_12C908(s32);
extern void func_13CD00();
/* localdecomp:start func_003A2028 */
/* from frontbin's func_003A1C28 (its twin); the struct, D_1CCFD0_003A2028, D_001D6DB8_003A2028,
   D_001D9FF0_003A2028 and the callees are declared by the source file right above the marker. */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro). */
extern s32 D_001D9FF0_003A2028_lui;
__asm__(".extern D_001D9FF0_003A2028_lui, 16");
__asm__(".extern D_001D6DB8_003A2028, 4");
/* Stops all streaming: waits up to 180 vblanks for the sound library to finish, stops the
   streams and clears every channel. A queued music track is kept as the main channel's track
   number. */
void func_003A2028(void) {
    S_1CCFD0_39CBA0 *sound;
    s32 frames_left;
    D_001D6DB8_003A2028 = 1;
    D_001D9FF0_003A2028 = 0xB4;
    func_13CA28();
    func_13CAE8();
    while (func_13B620_003A2028() != 0) {
        func_12C908(0);
        frames_left = D_001D9FF0_003A2028_lui;
        if (frames_left == 0) {
            break;
        }
        D_001D9FF0_003A2028_lui = frames_left - 1;
    }
    func_13CD00(1);
    sound = &D_1CCFD0_003A2028;
    sound->f4E = 0;
    sound->f4C = 0;
    sound->f44 = 0;
    if (sound->f3C != -1) {
        sound->f48 = sound->f3C;
    }
    sound->f76 = 0;
    sound->f74 = 0;
    sound->f6C = 0;
    sound->f9E = 0;
    sound->f9C = 0;
    sound->f94 = 0;
    sound->fC6 = 0;
    sound->fC4 = 0;
    sound->fBC = 0;
    sound->f2C = 0;
    sound->f3C = -1;
    sound->f3E = -1;
    D_001D6DB8_003A2028 = 0;
}
/* localdecomp:end func_003A2028 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A20F8);

typedef struct {
    u8 pad0[0x24];
    s32 f24;
    s32 f28;
    u8 pad1[0x24];
    u16 f50;
    u8 pad2[0x78 - 0x52];
    u16 f78;
    u8 pad3[0xc8 - 0x7a];
    u16 fc8;
} S_1CCFD0;
extern S_1CCFD0 D_001CCFD0;

/* localdecomp:start func_003A2100 */

// Apply a single-zero address suffix identity here
extern S_1CCFD0 D_1CCFD0_003A2100;

/* Sets the pause word of the two music channels and the dialogue channel to 4, which clears a
   pause so the channel update resumes them. */
void func_003A2100(void) {
    // Route assignments to point directly to the single-zero alias target
    D_1CCFD0_003A2100.f50 = 4;
    D_1CCFD0_003A2100.fc8 = 4;
    D_1CCFD0_003A2100.f78 = 4;
}
/* localdecomp:end func_003A2100 */

/* localdecomp:start func_003A2120 */
typedef struct { u32 f0; s16 f4; s16 f6; s16 f8; s16 fA; s16 fC; u8 fE[2]; } S_39CC98;
extern void func_13C118(s32);
extern void func_13CC10(s32);
extern void func_13CC40(s32);
extern void func_13CC70(s32, void *, unsigned long);
extern void func_13CCA0(s32, void *, unsigned long);
extern void func_13C200(s32, void *, unsigned long);
extern void func_13CCD0(s32, void *, unsigned long);
extern s32 func_0038CEE0(void *);
extern void func_003A2ED0(s32, long);
extern void func_003A2EE8(s32, long);
extern void func_003A2E90(s32, long);
extern void func_003A2C88(s32, long);
/* Per-frame update of one stream channel: carries out a requested stop, pauses or resumes it
   from the 0x8000 bit of its pause word, and otherwise asks the sound library for its position,
   remaining time and whether it is still alive. */
void func_003A2120(S_39CC98 *channel) {
    s32 handle;
    if (channel->fA != 9 && channel->f0 != 0 && channel->f0 != 0xFFFFFFFF) {
        if (channel->fA == 5) {
            if (channel->f0 == 0) {
                channel->fA = 0;
            } else {
                func_13C118(channel->f0);
                channel->fA = 6;
            }
        } else if (channel->fA == 6) {
            if (channel->f0 == 0) channel->fA = 0;
        }
        if (channel->f0 != 0) {
            if (channel->fC & 0x8000) {
                if (!(channel->fA & 0x8000)) {
                    func_13CC10(channel->f0);
                    channel->fA |= 0x8000;
                }
                if (func_0038CEE0(channel->fE) == 2) channel->fC = 4;
            } else if (channel->fA & 0x8000) {
                func_13CC40(channel->f0);
                channel->fA ^= 0x8000;
            }
            if (!(channel->fA & 0x8000)) {
                if (channel->fA == 1 || channel->fA == 8 || channel->fA == 9) {
                } else if (channel->fA != 2 && channel->fA != 3) {
                    handle = channel->f0;
                    channel->f0 = 0xFFFFFFFF;
                    func_13CC70(handle, func_003A2ED0, (u32)channel);
                    func_13CCA0(handle, func_003A2EE8, (u32)channel);
                    func_13C200(handle, func_003A2E90, (u32)channel);
                } else if (channel->f0 != 0xFFFFFFFF && channel->fA == 2) {
                    func_13CCD0(channel->f0, func_003A2C88, (u32)channel);
                }
            }
        }
    } else if (channel->fA == 7 || channel->f0 == 0) {
        channel->fA = 0;
    }
    if (channel->fA == 0) channel->f4 = -1;
}
/* localdecomp:end func_003A2120 */

/* localdecomp:start func_003A2330 */
/* from the NTSC decomp's func_0039CEA8 (nonmatching/frontbin/func_003A1F30.c), PAL names */
typedef struct {
    u32 h; s16 a; s16 b; s16 c; s16 st; s16 fl; u8 pE[2]; s16 f10; u8 p12[2]; s32 f14; s32 f18; u8 p1C[4]; s32 f20; s32 f24;
} E_003A2330;
typedef struct {
    u8 p0[4]; s16 h4; u8 b6; u8 b7; s32 f8; u8 pC[4]; s32 f10; s32 f14;
    void (*f18)(s32, s32); s32 f1C; u8 p20[4]; s32 f24; s32 f28; s16 f2C; u8 p2E[2];
    s32 f30; s32 f34; s32 f38; s16 f3C; s16 f3E; u8 p40[4];
    E_003A2330 e[4];
} S_003A2330;
extern S_003A2330 D_1CCFD0_003A2330;
__asm__(".extern D_001D6DB0, 4");
__asm__(".extern D_001D6DB4, 4");
extern f32 D_001D6DB0;
extern f32 D_001D6DB4;
extern s32 func_0038CEB0(void *);
extern void func_003A19D0(s32, s32, s32, s32 *, s32);
extern s32 func_0013C2C0(s32, s32, s32, s32, s32, s32, void *, long);
extern void func_0013C2A0(s32, s32, s32, s32, s32, s32);
extern s32 func_003A57E8(u32, s32);
extern s32 func_0013CDF0(s32);
/* Per-frame update of music and stream sounds: starts or replaces the main music, steps the
   crossfade to a queued track, starts a requested stream sound, applies the volume settings,
   updates the four channels and handles finished or failed disc reads. */
void func_003A2330(void) {
    s32 volume;
    s16 read_state;
    if (D_1CCFD0_003A2330.b7 != 0) return;
    if (!(D_1CCFD0_003A2330.e[0].fl & 0x8000) && !(D_1CCFD0_003A2330.e[0].st & 0x8000)) {
        if (D_1CCFD0_003A2330.e[0].h == 0 && (D_1CCFD0_003A2330.e[0].c & 1) && D_1CCFD0_003A2330.f3C == -1) {
            func_003A1D30(D_1CCFD0_003A2330.e[0].a, D_1CCFD0_003A2330.e[0].c, D_1CCFD0_003A2330.e[0].b);
        } else if (D_1CCFD0_003A2330.e[0].h != 0 && D_1CCFD0_003A2330.e[0].h != 0xFFFFFFFF && D_1CCFD0_003A2330.e[0].st == 8) {
            func_003A1E28(D_1CCFD0_003A2330.e[0].a, D_1CCFD0_003A2330.e[0].c, D_1CCFD0_003A2330.e[0].b);
        }
    }
    if (func_0038CEB0(&D_1CCFD0_003A2330.f38) != 0 && D_1CCFD0_003A2330.f3C != -1 && D_1CCFD0_003A2330.f2C == 0) {
        if (D_1CCFD0_003A2330.e[0].a != D_1CCFD0_003A2330.f3C) {
        if (D_1CCFD0_003A2330.f3E == -1) {
            if (D_1CCFD0_003A2330.e[0].st & 0x8000) {
                D_1CCFD0_003A2330.f2C = 3;
                D_1CCFD0_003A2330.e[0].st = 5;
            } else {
                D_1CCFD0_003A2330.f34 = 12;
                D_1CCFD0_003A2330.e[3].f18 = 12;
                D_1CCFD0_003A2330.f2C = 6;
            }
            D_1CCFD0_003A2330.f38 = 250;
        } else if (func_003A1F40(D_1CCFD0_003A2330.f3C, D_1CCFD0_003A2330.f3E, D_1CCFD0_003A2330.e[0].c, D_1CCFD0_003A2330.e[0].b) != 0) {
            D_1CCFD0_003A2330.f38 = 0x15E;
        }
        } else D_1CCFD0_003A2330.f3C = -1;
    }
    if (D_1CCFD0_003A2330.f24 >= 0) {
        if (D_1CCFD0_003A2330.e[2].h == 0) {
            func_003A19D0(D_1CCFD0_003A2330.f24, 0, D_1CCFD0_003A2330.f28, (s32 *)&D_1CCFD0_003A2330.e[2].h, 0x400);
            D_1CCFD0_003A2330.f28 = 0;
            D_1CCFD0_003A2330.f24 = -1;
        } else if (D_1CCFD0_003A2330.e[2].st != 6 && D_1CCFD0_003A2330.e[2].st != 7) {
            D_1CCFD0_003A2330.e[2].st = 5;
        }
    }
    if (D_1CCFD0_003A2330.e[0].st != 9 && D_1CCFD0_003A2330.e[0].h != 0xFFFFFFFF && !(D_1CCFD0_003A2330.e[0].fl & 0x8000) && !(D_1CCFD0_003A2330.e[0].st & 0x8000)
        && (D_1CCFD0_003A2330.f3E == -1 || (!(D_1CCFD0_003A2330.e[3].fl & 0x8000) && !(D_1CCFD0_003A2330.e[3].st & 0x8000)))) {
        /* Crossfade phase: 6 and 2 fade the main track out, 3 loads the queued one, 4 and 5 wait
           for the transition track to end. */
        switch (D_1CCFD0_003A2330.f2C) {
        case 6: {
            u32 handle = D_1CCFD0_003A2330.e[0].h;
            D_1CCFD0_003A2330.e[0].h = 0xFFFFFFFF;
            func_0013C2C0(handle, 5, D_1CCFD0_003A2330.e[0].b * D_1CCFD0_003A2330.e[3].f18 / D_1CCFD0_003A2330.f34, 0, 0, 0, func_003A2E90, (long)&D_1CCFD0_003A2330.e[0].h);
            if (func_0038CEB0(&D_1CCFD0_003A2330.e[3].f18) != 0) {
                D_1CCFD0_003A2330.f2C = 3;
                D_1CCFD0_003A2330.e[0].st = 5;
            }
            break;
        }
        case 2: {
            s32 faded_volume = D_1CCFD0_003A2330.e[0].b * (D_1CCFD0_003A2330.f34 - (D_1CCFD0_003A2330.f30 - D_1CCFD0_003A2330.e[3].f18)) / D_1CCFD0_003A2330.f34;
            if (faded_volume <= 0 || !((D_1CCFD0_003A2330.e[3].st == 4 && D_1CCFD0_003A2330.e[3].f10 != 0) || D_1CCFD0_003A2330.e[3].h != 0) || D_1CCFD0_003A2330.e[0].h == 0) {
                D_1CCFD0_003A2330.f2C = 3;
                D_1CCFD0_003A2330.e[0].st = 5;
            } else if (D_1CCFD0_003A2330.e[0].st != 9) {
                u32 handle = D_1CCFD0_003A2330.e[0].h;
                D_1CCFD0_003A2330.e[0].h = 0xFFFFFFFF;
                func_0013C2C0(handle, 5, faded_volume, 0, 0, 0, func_003A2E90, (long)&D_1CCFD0_003A2330.e[0].h);
            }
            break;
        }
        case 3:
            if (D_1CCFD0_003A2330.e[0].st == 0 && (D_1CCFD0_003A2330.e[3].f10 != 0 || D_1CCFD0_003A2330.e[3].h == 0)) {
                func_003A1C38(D_1CCFD0_003A2330.f3C, D_1CCFD0_003A2330.e[0].c, D_1CCFD0_003A2330.e[0].b);
                D_1CCFD0_003A2330.f3C = -1;
                D_1CCFD0_003A2330.f2C = 4;
            }
            break;
        case 4:
            if (D_1CCFD0_003A2330.e[0].st == 3 && (D_1CCFD0_003A2330.e[3].f18 < D_1CCFD0_003A2330.f34 || D_1CCFD0_003A2330.e[3].st != 4 || (D_1CCFD0_003A2330.e[3].f10 == 0 && D_1CCFD0_003A2330.e[3].h == 0))) {
                func_0013CC40(D_1CCFD0_003A2330.e[0].h);
                D_1CCFD0_003A2330.e[0].st = 8;
                D_1CCFD0_003A2330.f2C = 5;
            }
            break;
        case 5:
            if (D_1CCFD0_003A2330.e[3].st != 4 || D_1CCFD0_003A2330.e[3].f10 == 0) D_1CCFD0_003A2330.f2C = 0;
            break;
        }
    }
    {
        E_003A2330 *channel;
        volume = D_001D6DB0 * 1024.0f;
        channel = &D_1CCFD0_003A2330.e[0];
        if (channel->st == 4 && D_1CCFD0_003A2330.e->h != 0xFFFFFFFF) func_0013C2A0(D_1CCFD0_003A2330.e->h, 1, volume, 0, 0, 0);
        volume = D_001D6DB4 * 1024.0f;
        channel = &D_1CCFD0_003A2330.e[1];
        if (channel->st == 4 && channel->h != 0xFFFFFFFF && channel->f20 != -1) func_003A57E8(channel->f20, volume);
    }
    func_003A2120((void *)&D_1CCFD0_003A2330.e[0].h);
    func_003A2120((void *)&D_1CCFD0_003A2330.e[3].h);
    func_003A2120((void *)&D_1CCFD0_003A2330.e[1].h);
    func_003A2120((void *)&D_1CCFD0_003A2330.e[2].h);
    if (D_1CCFD0_003A2330.e[2].st == 2 && D_1CCFD0_003A2330.e[2].f24 < 0) {
        if (D_1CCFD0_003A2330.e[1].st != 6 && D_1CCFD0_003A2330.e[1].st != 7) D_1CCFD0_003A2330.e[1].st = 5;
        if (D_1CCFD0_003A2330.e[2].st != 6 && D_1CCFD0_003A2330.e[2].st != 7) D_1CCFD0_003A2330.e[2].st = 5;
    } else {
        D_1CCFD0_003A2330.e[2].f24--;
    }
    if (D_1CCFD0_003A2330.b6 != 0) {
        if (func_0013CDF0(1) == 0) {
            D_1CCFD0_003A2330.h4 = 0;
            D_1CCFD0_003A2330.b6 = 0;
            if (D_1CCFD0_003A2330.f18 != 0) {
                void (*callback_fn)(s32, s32) = D_1CCFD0_003A2330.f18;
                s32 a = D_1CCFD0_003A2330.f1C;
                D_1CCFD0_003A2330.f18 = 0;
                D_1CCFD0_003A2330.f1C = 0;
                callback_fn(a, 0);
            }
        }
    } else {
        read_state = D_1CCFD0_003A2330.h4;
        if (read_state == 2) {
            D_1CCFD0_003A2330.h4 = 0;
            func_003A2998(D_1CCFD0_003A2330.f14, D_1CCFD0_003A2330.f8, D_1CCFD0_003A2330.f10);
            if (D_1CCFD0_003A2330.h4 == 0) D_1CCFD0_003A2330.h4 = read_state;
        }
    }
}
/* localdecomp:end func_003A2330 */

/* localdecomp:start func_003A2958 */
typedef struct { u8 pad0[4]; s16 h4; u8 b6; } S_39D4D0;
extern S_39D4D0 D_001CCFD0_003A2958[];
extern s32 func_13CEB0(void);
/* If a disc read is under way, asks the drive to stop it and marks the read as aborted. */
void func_003A2958(void) {
    if (D_001CCFD0_003A2958->h4 != 0) {
        func_13CEB0();
        D_001CCFD0_003A2958->b6 = 1;
    }
}
/* localdecomp:end func_003A2958 */

/* localdecomp:start func_003A2998 */
s32 func_13CD28(s32, s32, s32, void *);             /* extern */
typedef struct { u8 pad0[0x4]; s16 f4; u8 pad6[0x2]; s32 f8; u8 padC[0x4]; s32 f10; s32 f14; s32 f18; s32 f1C; } S_001CCFD0_0039D510_0039D510;
extern S_001CCFD0_0039D510_0039D510 D_001CCFD0_003A2998[];

/* Starts reading count sectors from sector into buffer without waiting. Returns the size in
   bytes, or 0 if a read is already under way, count is 0 or the drive refuses. */
s32 func_003A2998(s32 buffer, s32 sector, s32 count) {
    if ((D_001CCFD0_003A2998->f4 == 0) && (count != 0)) {
        D_001CCFD0_003A2998->f18 = 0;
        D_001CCFD0_003A2998->f1C = 0;
        if (func_13CD28(sector, count, buffer, (u8 *)D_001CCFD0_003A2998 + 0x40) != 0) {
            D_001CCFD0_003A2998->f14 = buffer;
            D_001CCFD0_003A2998->f4 = 1;
            D_001CCFD0_003A2998->f8 = sector;
            D_001CCFD0_003A2998->f10 = count;
            return count << 0xB;
        }
    }
    return 0;
}
/* localdecomp:end func_003A2998 */

/* localdecomp:start func_003A2A30 */
extern s32 func_003A2998(s32, s32, s32);
extern s32 D_001CCFD0_003A2A30[];
/* Starts an asynchronous disc read like func_003A2998 and, if it started, records a completion
   callback and its argument. Returns the size in bytes, or 0. */
s32 func_003A2A30(s32 buffer, s32 sector, s32 count, s32 callback_fn, s32 callback_arg) {
    s32 size = func_003A2998(buffer, sector, count);
    if (size != 0) {
    D_001CCFD0_003A2A30[6] = callback_fn;
    D_001CCFD0_003A2A30[7] = callback_arg;
    }
    return size;
}
/* localdecomp:end func_003A2A30 */

typedef struct { u8 b[4]; } B4_0039D5F8;
extern B4_0039D5F8 D_001CD010[];
extern u8 D_001D52E0;
extern s32 D_001D4D00;
extern s32 D_001D4D04;
extern void func_0013CD28();
extern void func_0013CA28();
extern void func_0013B620();
/* localdecomp:start func_003A2A80 */
typedef struct { u8 mode[4]; } __attribute__((packed)) CdMode_003A2A80;
extern CdMode_003A2A80 D_001CD010_003A2A80[];
extern u8 D_001D52E0_003A2A80;
__asm__(".extern D_001D52E0_003A2A80, 16");
extern s32 D_001D4D00_003A2A80;
__asm__(".extern D_001D4D00_003A2A80, 16");
extern s32 D_001D4D04_003A2A80;
__asm__(".extern D_001D4D04_003A2A80, 4");
extern void func_0013CD28(s32, s32, s32, CdMode_003A2A80 *);
extern void func_0013CA28(void);
extern void func_0013B620(void);

/* Reads count sectors from sector into buffer and pumps the sound library once, using the
   default read mode with the speed byte from D_001D52E0. Returns 1. */
s32 func_003A2A80(s32 buffer, s32 sector, s32 count)
{
    CdMode_003A2A80 mode = D_001CD010_003A2A80[0];
    mode.mode[1] = D_001D52E0_003A2A80;
    D_001D4D00_003A2A80 = 0;
    D_001D4D04_003A2A80 = 0;
    func_0013CD28(sector, count, buffer, &mode);
    func_0013CA28();
    func_0013B620();
    return 1;
}
/* localdecomp:end func_003A2A80 */

/* localdecomp:start func_003A2AF0 */
extern s32 func_003A2B50(s32);
extern s32 func_003A2998(s32, s32, s32);
/* Reads count sectors from sector into buffer, waiting both for any earlier read and for this
   one. Returns what func_003A2998 returned. */
s32 func_003A2AF0(s32 buffer, s32 sector, s32 count) {
    s32 size;
    func_003A2B50(1);
    size = func_003A2998(buffer, sector, count);
    func_003A2B50(1);
    return size;
}
/* localdecomp:end func_003A2AF0 */

/* localdecomp:start func_003A2B50 */
typedef struct { u8 pad[4]; s16 s; u8 pad2[0x10]; } S_39D6C8;
extern S_39D6C8 D_1CCFD0_003A2B50;
extern void func_003A2330();
extern void func_13CA28();
extern s32 func_13B620(void);
extern void func_13CA20();
extern void func_0038CF30();
/* Runs the stream update and pumps the sound library once; with wait non-zero it repeats until
   no disc read is under way. Returns the read state. */
s32 func_003A2B50(s32 wait) {
    if (wait) {
        do {
            func_003A2330();
            func_13CA28();
            func_13B620();
            func_13CA20();
            if (D_1CCFD0_003A2B50.s == 0) break;
            func_0038CF30(0x2710);
        } while (D_1CCFD0_003A2B50.s != 0);
    } else {
        func_003A2330();
        func_13CA28();
        func_13B620();
        func_13CA20();
    }
    return D_1CCFD0_003A2B50.s;
}
/* localdecomp:end func_003A2B50 */

/* localdecomp:start func_003A2BF8 */
s32 func_0011F0A0(s32);                       /* extern */
s32 func_13CEF8();                                  /* extern */
typedef struct { s32 x0; s16 h4; u8 b6; u8 b7; u8 pad[0x10]; void *f18; s32 f1C; } S_39D770;
extern S_39D770 D_001CCFD0_003A2BF8[];

/* Disc drive callback; acts only when reason is 1 (a read finished). On a drive error it marks
   the read for retry, otherwise it ends the read and calls the recorded callback with its
   argument and 1, or 0 if the read was aborted. */
void func_003A2BF8(s32 reason) {
    s32 (*callback_fn)(s32, s32);
    s32 callback_arg;
    s32 succeeded;

    if (reason == 1) {
        if (D_001CCFD0_003A2BF8->h4 == 0) {
            D_001CCFD0_003A2BF8->f18 = 0;
            D_001CCFD0_003A2BF8->f1C = 0;
            return;
        }
        if (func_13CEF8() != 0) {
            D_001CCFD0_003A2BF8->h4 = 2;
            return;
        }
        func_0011F0A0(0);
        callback_fn = (s32 (*)(s32, s32))D_001CCFD0_003A2BF8->f18;
        D_001CCFD0_003A2BF8->h4 = 0;
        succeeded = D_001CCFD0_003A2BF8->b6 == 0;
        D_001CCFD0_003A2BF8->b6 = 0U;
        if (callback_fn != 0) {
            callback_arg = D_001CCFD0_003A2BF8->f1C;
            D_001CCFD0_003A2BF8->f18 = 0;
            D_001CCFD0_003A2BF8->f1C = 0;
            callback_fn(callback_arg, succeeded);
        }
    }
}
/* localdecomp:end func_003A2BF8 */

/* localdecomp:start func_003A2C88 */
/* Sound library callback for a channel: moves its state from 2 to 3 (ready) when the result is
   non-zero. */
void func_003A2C88(s32 result, long user_data) {
    s16 *channel = (s16 *)(u32)user_data;
    if (channel != 0 && result != 0 && channel[5] == 2) {
        channel[5] = 3;
    }
}
/* localdecomp:end func_003A2C88 */

/* localdecomp:start func_003A2CB8 */
typedef struct { u8 pad[0x48]; s16 f48, f4A, f4C; u8 pad2[0x46]; s32 f94; s16 f98, f9A, f9C; u8 pad3[0x12]; s32 fB0; } S_1CCFD0b;
extern S_1CCFD0b D_1CCFD0;
extern u8 D_001A30B0[];
extern void func_003A19D0(s32, s32, s32, s32 *, s32);
/* Completion callback for a stream sound: stores the handle in the channel and its sound slot
   and moves the state from 1 to 2. If the stream failed, it requests the queued sound again. */
void func_003A2CB8(s32 handle, long user_data) {
    u8 *channel = (u8 *)(s32)user_data;
    s32 slot;
    if (channel == 0) return;
    slot = *(s32 *)(channel + 0x20);
    *(s32 *)channel = handle;
    if (slot >= 0) { u8 *sound_slot = D_001A30B0 + (slot << 7); *(s32 *)(sound_slot + 0xC0) = handle; };
    if (handle != 0) {
        if (*(s16 *)(channel + 0xA) == 1) *(s16 *)(channel + 0xA) = 2;
    } else {
        func_003A19D0(D_1CCFD0.f98, D_1CCFD0.f9C, D_1CCFD0.fB0, &D_1CCFD0.f94, D_1CCFD0.f9A);
    }
}
/* localdecomp:end func_003A2CB8 */

/* localdecomp:start func_003A2D38 */
extern s32 D_001D6DB8;
extern void func_003A1C38(s32, s32, s32);
/* Completion callback for preparing a music track: stores the handle and moves the state from 1
   to 2. If it failed, it tries again, unless streams are being stopped. */
void func_003A2D38(s32 handle, long user_data) {
    u8 *channel = (u8 *)(s32)user_data;
    if (channel == 0) return;
    *(s32 *)channel = handle;
    if (handle != 0) {
        if (*(s16 *)(channel + 0xA) == 1) *(s16 *)(channel + 0xA) = 2;
    } else if (D_001D6DB8 == 0) {
        func_003A1C38(D_1CCFD0.f48, D_1CCFD0.f4C, D_1CCFD0.f4A);
    } else {
        *(s16 *)(channel + 0xA) = 0;
    }
}
/* localdecomp:end func_003A2D38 */

/* localdecomp:start func_003A2DA8 */
extern s16 D_001CCFFC[];
/* Completion callback for the transition track: stores the handle and moves the state from 1 to
   4, starting the crossfade if the channel asks for one. A zero handle idles the channel. */
void func_003A2DA8(s32 handle, long user_data) {
    u8 *channel = (u8 *)(s32)user_data;
    if (channel != 0) {
        *(s32 *)channel = handle;
        if (handle != 0) {
            if (*(s16 *)(channel + 0xA) == 1) {
                *(s16 *)(channel + 0xA) = 4;
                if (*(s16 *)(channel + 0x10) != 0) {
                    D_001CCFFC[0] = 1;
                }
            }
        } else {
            *(s16 *)(channel + 0xA) = 0;
        }
    }
}
/* localdecomp:end func_003A2DA8 */

/* localdecomp:start func_003A2DF8 */
typedef struct { s32 x0; s16 pad4; s16 pad6; s16 pad8; s16 hA; s16 padC; s16 padE; s16 h10; } S_39D970;
extern s16 D_001CCFFC[];
/* Completion callback for replacing the main track: moves the state from 9 to 4 and starts the
   crossfade if asked. The handle is stored only when its top bit is set; a zero result idles the
   channel. */
void func_003A2DF8(s32 handle, long user_data) {
    S_39D970 *channel = (S_39D970 *)(s32)user_data;
    if (channel) {
        if (handle < 0) channel->x0 = handle;
        if (handle != 0) {
            if (channel->hA == 9) {
                channel->hA = 4;
                if (channel->h10) D_001CCFFC[0] = 1;
            }
        } else {
            channel->hA = 0;
        }
    }
}
/* localdecomp:end func_003A2DF8 */

/* localdecomp:start func_003A2E50 */
/* Completion callback for starting the main track: stores the handle and moves the state from 1
   to 8, or idles the channel if the handle is 0. */
void func_003A2E50(s32 handle, long user_data) {
    u8 *channel = (u8 *)(s32)user_data;
    if (channel == 0) return;
    *(s32 *)channel = handle;
    if (handle != 0) {
        if (*(s16 *)(channel + 0xA) == 1) *(s16 *)(channel + 0xA) = 8;
    } else {
        *(s16 *)(channel + 0xA) = 0;
    }
}
/* localdecomp:end func_003A2E50 */

/* localdecomp:start func_003A2E90 */
/* Status callback: if the channel is still waiting (handle -1), stores the returned handle; a
   zero handle puts the channel in state 7 (finished). */
void func_003A2E90(s32 handle, long user_data) {
    u8 *channel = (u8 *)(s32)user_data;
    if (channel == 0) return;
    if (*(u32 *)channel == 0xFFFFFFFF) {
        *(s32 *)channel = handle;
        if (handle == 0) *(s16 *)(channel + 0xA) = 7;
    }
}
/* localdecomp:end func_003A2E90 */

/* localdecomp:start func_003A2ED0 */
/* Sound library callback that stores the value returned (probably the play position) in the word
   at offset 0x14 of the channel. */
void func_003A2ED0(s32 value, long user_data) {

    s32 *channel = (s32 *)(u32)user_data;
    if (channel != 0) {
        channel[5] = value;
    }
}
/* localdecomp:end func_003A2ED0 */

/* localdecomp:start func_003A2EE8 */
typedef struct { u8 pad[0x10]; s16 h10; u8 pad2[6]; s32 x18; } S_39DA60;
typedef struct { u8 pad[0x2C]; s16 h2C; s16 pad2; s32 x30; s32 x34; } S2_39DA60;
extern S2_39DA60 D_001CCFD0_003A2EE8[];
/* Stores a stream's remaining time in its channel. When a crossfade is waiting to start on a
   channel that asks for one, it begins the fade over that time, with a length of a quarter of
   it. */
void func_003A2EE8(s32 time_left, long user_data) {
    S_39DA60 *channel = (S_39DA60 *)(s32)user_data;
    if (channel) {
        channel->x18 = time_left;
        if (channel->h10) {
            S2_39DA60 *sound = D_001CCFD0_003A2EE8;
            if (sound->h2C == 1 && time_left != 0) {
                sound->h2C = 2;
                sound->x30 = channel->x18;
                sound->x34 = channel->x18 / 4;
            }
        }
    }
}
/* localdecomp:end func_003A2EE8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A2F58);

extern s32 D_001D6DE8[];

/* localdecomp:start func_003A2F68 */
typedef struct {
    u8 pad0[0x24];
    s32 f24;
    s32 f28;
} S_1CCFD0u;
extern S_1CCFD0u D_001CCFD0_003A2F68;
extern s32 D_001D6DE8_003A2F68;
/* Queues stream sound sound_id, coming from moby, to be started by the next stream update.
   Ignored while D_001D6DE8 is non-zero. */
void func_003A2F68(s32 sound_id, s32 moby) {
    if (D_001D6DE8_003A2F68 == 0) {
        D_001CCFD0_003A2F68.f24 = sound_id;
        D_001CCFD0_003A2F68.f28 = moby;
    }
}
/* localdecomp:end func_003A2F68 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A2F88);
