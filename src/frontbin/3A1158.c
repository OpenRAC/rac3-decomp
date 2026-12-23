#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_003A2598(s32, s32, s32);
extern void func_003A1F30();
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void func_003A11F0(s32 a, s32 idx);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003A2558(void);
extern void func_003A1C28(void);
extern s32 func_003A26F0(s32, s32, s32);
extern s32 func_003A2680();
extern void func_003A1198(void);
extern void func_003A1238(s32);
extern s32 func_003A2630();
extern s32 func_003A26F0();


/* localdecomp:start func_003A1158 */
extern s32 func_0013CA30(s32, s32, s32, s32);
/* Calls func_0013CA30 with 7, 0xA000, 0 and 1, probably a sound system setup command. */
void func_003A1158(void) {
    func_0013CA30(7, 0xA000, 0, 1);
}
/* localdecomp:end func_003A1158 */

/* localdecomp:start func_003A1180 */
/* Completion callback: stores value at the address carried in dest_addr. */
void func_003A1180(s32 value, long dest_addr) {

    s32 *dest = (s32 *)(u32)dest_addr;
    if (dest != 0) {
        *dest = value;
    }
}
/* localdecomp:end func_003A1180 */

/* localdecomp:start func_003A1198 */
extern s32 func_003A1180_003A1198();
extern void func_0013BAB8(s32, s32, void *, unsigned long, s32);
typedef struct { u8 p0[0x79A4]; s32 f79A4; u8 p1[0x10]; s32 f79B8; } S_C170a;
typedef struct { u8 p0[0x90]; u32 f90; } S_C170b;
extern S_C170a D_00160C40[];
extern S_C170b D_001A30B0_003A1198[];
/* Starts loading a sound bank from its disc location in the table of contents, storing the
   handle in the sound state when done. */
void func_003A1198(void) {
    D_001A30B0_003A1198[0].f90 = 0xFFFFFFFF;
    func_0013BAB8(D_00160C40[0].f79B8 + D_00160C40[0].f79A4, 0, &func_003A1180_003A1198, (unsigned long) ((long) &D_001A30B0_003A1198[0].f90 << 0x20) >> 0x20, D_00160C40[0].f79A4);
}
/* localdecomp:end func_003A1198 */

/* localdecomp:start func_003A11F0 */
typedef struct { u8 pad[0x90]; u32 a[1]; } S_39C1C8;
extern S_39C1C8 D_001A30B0_003A11F0[];
extern void func_003A1180();
extern void func_13BC30(s32, void *, unsigned long);
/* Starts loading a sound bank from a memory address into bank slot; the slot holds -1 until the
   load finishes. */
void func_003A11F0(s32 address, s32 slot) {
    S_39C1C8 *s = D_001A30B0_003A11F0;
    u32 *q = s->a;
    u32 *handle = q + slot;
    *handle = 0xFFFFFFFF;
    func_13BC30(address, func_003A1180, (u32)handle);
}
/* localdecomp:end func_003A11F0 */

/* localdecomp:start func_003A1238 */
typedef struct { u8 pad[0x90]; u32 a[1]; u32 b[1]; } S_39C210;
typedef struct { s32 v; s32 w; } E_39C210;
typedef struct { u8 pad0[0x79A4]; s32 f79A4; u8 pad1[0x79E8 - 0x79A8]; E_39C210 e[1]; } G_39C210;
extern S_39C210 D_001A30B0_003A1238[];
extern G_39C210 D_00160C40_003A1238[];
extern void func_003A1180();
extern void func_13BAB8(s32, s32, void *, unsigned long);
/* Starts loading entry index of the disc's sound bank list into bank slot index + 1, or clears
   the slot if the entry is empty. */
void func_003A1238(s32 index) {
    G_39C210 *g = D_00160C40_003A1238;
    s32 location = g->e[index].v;
    S_39C210 *s;
    u32 *q;
    if (location) {
        s = D_001A30B0_003A1238;
        q = s->b;
        s->a[index + 1] = 0xFFFFFFFF;
        func_13BAB8(location + g->f79A4, 0, func_003A1180, (u32)(q + index));
    } else {
        D_001A30B0_003A1238->a[index + 1] = 0;
    }
}
/* localdecomp:end func_003A1238 */

/* localdecomp:start func_003A12D0 */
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
extern void func_003A1158_003A12D0(void);
extern void func_003A1330(void);

/* Resets the stream state, sets up sound and installs the disc read callback. */
void func_003A12D0(void) {
    s32 minus_one = -1;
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
    D_1CCFD0_003A16D0.f24 = minus_one;
    D_1CCFD0_003A16D0.f3C = minus_one;
    func_003A1158_003A12D0();
    func_003A1330();
}
/* localdecomp:end func_003A12D0 */

/* localdecomp:start func_003A1330 */
extern void func_13CF40(void (*)());
extern void func_003A27F8();
 
/* Installs the disc drive's completion callback. */
void func_003A1330(void) {
    func_13CF40(func_003A27F8);
}
/* localdecomp:end func_003A1330 */

/* localdecomp:start func_003A1350 */
/* Sets *group to 6 for sound ids of 6000 and up and to 2 otherwise, probably the volume group to
   play them in. */
void func_003A1350(s32 sound_id, s32 *group) {
    if (sound_id >= 0x1770) {
        *group = 6;
    } else {
        *group = 2;
    }
}
/* localdecomp:end func_003A1350 */

/* localdecomp:start func_003A1370 */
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
extern S_160C40_39C2E8 D_160C40_003A1370;
extern R_39C2E8 D_1DBC0[];
extern R_39C2E8 D_169E60[];
extern R_39C2E8 D_169E64[];
extern R_39C2E8 D_1DBC4[];
extern S_143950_39C2E8 D_00143950_003A1370;
/* Looks up the disc location of streamed sound id in the table of contents, chosen by id range
   (one range per thousand) and in some ranges by language. Stores 0 when there is none; some ids
   also have a second file, returned in out2. */
void func_003A1370(s32 id, s32 *location, s32 *second_location) {
    *location = 0;
    *second_location = 0;
    if (id >= 7000) {
        s32 v;
        s32 l = D_00143950_003A1370.fB7;
        if (l) l--;
        v = *(D_160C40_003A1370.a.t[l] - 7000 + id);
        if (v) *location = v + D_160C40_003A1370.g.base;
    } else if (id >= 6000) {
        s32 v;
        s32 l = D_00143950_003A1370.fB7;
        if (l) l--;
        l -= 6000;
        v = D_160C40_003A1370.b.e[id + l].a;
        if (v) *location = D_160C40_003A1370.b.base + v;
    } else if (id >= 5000) {
        s32 v;
        v = D_160C40_003A1370.c.t[id - 5000].a;
        if (v) *location = D_160C40_003A1370.d.base + v;
    } else if (id >= 4000) {
        s32 v;
        v = *(s32 *)((u8 *)&D_1DBC0[id] + D_00143950_003A1370.fB7 * 8);
        if (v) {
            s32 w;
            *location = D_160C40_003A1370.d.base + v;
            w = D_1DBC4[id].l[D_00143950_003A1370.fB7].a;
            if (w) *second_location = D_160C40_003A1370.d.base + w;
        }
    } else if (id >= 3000) {
        s32 v;
        v = D_160C40_003A1370.b.e[id - 3000].a;
        if (v) *location = D_160C40_003A1370.b.base + v;
    } else if (id >= 2000) {
        s32 v;
        s32 l = D_00143950_003A1370.fB7;
        if (l) l--;
        l -= 2000;
        v = D_160C40_003A1370.b.e[id + l].a;
        if (v) *location = D_160C40_003A1370.b.base + v;
    } else if (id >= 1000) {
        s32 v;
        s32 l = D_00143950_003A1370.fB7;
        if (l) l--;
        l -= 1000;
        v = D_160C40_003A1370.g.t[id + l];
        if (v) *location = D_160C40_003A1370.g.base + v;
    } else {
        s32 v;
        v = *(s32 *)((u8 *)&D_169E60[id] + D_00143950_003A1370.fB7 * 8);
        if (v) {
            s32 w;
            *location = D_160C40_003A1370.h.base + v;
            w = D_169E64[id].l[D_00143950_003A1370.fB7].a;
            if (w) *second_location = D_160C40_003A1370.h.base + w;
        }
    }
}
/* localdecomp:end func_003A1370 */

/* localdecomp:start func_003A15D0 */
#include "vu0.h"
typedef int u128_003A15D0 __attribute__((mode(TI)));
typedef struct {
    u32 f0; s16 h4; s16 h6; s16 h8; s16 hA; u8 pC[4]; s16 h10; u8 p12[2]; s32 f14; s32 f18; s32 f1C; s32 f20; s32 f24;
} S_003A15D0_ch;
typedef struct { u8 p0[0x1A]; u16 h1A; } S_003A15D0_X;
__asm__(".extern D_001D6DC0, 4");
extern S_003A15D0_X D_001D6DC0[] __attribute__((section(".sdata")));
extern u8 D_001A30B0[];
extern void func_003A1370(s32, s32 *, s32 *);
extern void func_003A1350(s32, s32 *);
extern s32 func_003A4F80(s32);
extern void func_003A28B8(s32, long);
extern void func_13CB20(long, long, s32, s32, s16, s32, s32, s32, s32, s32, void *, unsigned long);

/* Starts streaming sound sound_id on a channel, attached to moby (or unattached when 0) at the
   given volume: takes a sound slot, records the request and begins the disc stream. Does nothing
   if the channel is busy, the sound does not exist or no slot is free. */
void func_003A15D0(s32 sound_id, s32 flags, s32 moby, s32 *channel, s32 volume) {
    S_003A15D0_ch *voice = (S_003A15D0_ch *)channel;
    s32 location, second_location, group;
    s32 slot;
    s32 i;
    s32 v;
    u8 *e;
    u8 *e2;
    S_003A15D0_X *px;

    if (voice->f0 == 0) {
        func_003A1370(sound_id, &location, &second_location);
        func_003A1350(sound_id, &group);
        if (location == 0) return;
        slot = func_003A4F80(moby);
        if (slot == -1) return;
        voice->f0 = 0xFFFFFFFF;
        voice->hA = 1;
        voice->h4 = sound_id;
        voice->h8 = flags;
        voice->f14 = 10;
        voice->f18 = 0xBB80;
        voice->f24 = 0x258;
        voice->h6 = volume;
        voice->h10 = 0;
        voice->f1C = moby;
        voice->f20 = slot;
        i = voice->f20;
        px = D_001D6DC0;
        e = D_001A30B0 + (i << 7);
        *(s16 *)(e + 0xCA) = -1;
        *(s16 *)(e + 0xCC) = volume;
        *(u16 *)(e + 0xC8) = px->h1A;
        *(S_003A15D0_X **)(e + 0xC4) = px;
        *(s32 *)(e + 0xDC) = moby;
        *(s32 *)(e + 0x100) = 0;
        qzero(&D_001A30B0[(i << 7) + 0xF0]);
        v = 0;
        if (moby != 0) {
            *(u128_003A15D0 *)&D_001A30B0[(i << 7) + 0xE0] = *(u128_003A15D0 *)(moby + 0x10);
            *(f32 *)(e + 0xE8) += 1.0f;
        } else {
            v = 0x11;
            qzero(&D_001A30B0[(i << 7) + 0xE0]);
        }
        e2 = D_001A30B0 + (i << 7);
        *(s32 *)(e2 + 0x118) = v;
        *(u8 *)(e2 + 0xD0) = 8;
        *(s16 *)(e2 + 0xCE) = 0;
        *(s32 *)(e2 + 0xD4) = 0;
        *(u32 *)(e2 + 0xC0) = 0xFFFFFFFF;
        func_13CB20(location, second_location, 0, 0, voice->h6, 0, group, 0, 0, 1, func_003A28B8, (u32)channel);
    }
}
/* localdecomp:end func_003A15D0 */

/* localdecomp:start func_003A1798 */
extern void func_0038CB78(void *, s32, s32);
extern void func_0038CC88(u8 *, u8 *, s32);
extern void func_0013CC40(s32);
typedef struct {
    u8 pad0[0x6C];
    s32 play_handle;
    u8 pad1[0x76 - 0x70];
    s16 play_state;
    u8 pad2[0x94 - 0x78];
    s32 wait_handle;
    s16 f98;
    u8 pad3[0x9E - 0x9A];
    s16 wait_state;
    u8 pad4[0xB4 - 0xA0];
    s32 fB4;
} S_001CCFD0_0039C710;
extern S_001CCFD0_0039C710 D_001CCFD0_003A1798[];
/* Moves a preloaded voice from the waiting channel to the playing channel and starts it, if the
   playing channel is idle. Returns 1 if it started one. */
s32 func_003A1798(void) {
    S_001CCFD0_0039C710 *stream = D_001CCFD0_003A1798;

    if (stream->play_state == 0 && stream->wait_state == 3) {
        if (stream->wait_handle != 0) {
            func_0038CC88((u8 *)&stream->play_handle, (u8 *)&stream->wait_handle, 0x28);
            func_0038CB78(&stream->wait_handle, 0, 0x28);
            stream->f98 = -1;
            stream->fB4 = -1;
            func_0013CC40(stream->play_handle);
            stream->play_state = 4;
            return 1;
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_003A1798 */

/* localdecomp:start func_003A1838 */
typedef struct { u8 pad0[0x44]; u32 f44; s16 f48; s16 f4A; s16 f4C; s16 f4E; u8 pad50[4]; s16 f54; u8 pad56[2]; s32 f58; s32 f5C; } S_1CCFD0_0039C7B0;
typedef struct { u8 pad[0x7A04]; s32 base; struct { s32 a; s32 b; } e[1]; } S_160C40_0039C7B0;
extern S_1CCFD0_0039C7B0 D_1CCFD0_003A1838;
extern S_160C40_0039C7B0 D_160C40_003A1838;
extern void func_003A2938(s32, long);
extern void func_13CB20(long,long,s32,s32,s16,s32,s32,s32,s32,s32,void*,unsigned long);
/* Starts music track on the music channel, if it is idle and the track exists. flags and volume
   are stored on the channel. */
void func_003A1838(s32 track, s32 flags, s32 volume) {
 long y4, y5;
 if (D_1CCFD0_003A1838.f44 == 0) {
 if (D_160C40_003A1838.e[track].a != 0) {
D_1CCFD0_003A1838.f44 = 0xFFFFFFFF;
D_1CCFD0_003A1838.f4E = 1;
D_1CCFD0_003A1838.f48 = track;
D_1CCFD0_003A1838.f4A = volume;
y5 = D_160C40_003A1838.e[track + 1].a + D_160C40_003A1838.base;
y4 = D_160C40_003A1838.e[track].a + D_160C40_003A1838.base;
D_1CCFD0_003A1838.f4C = flags;
D_1CCFD0_003A1838.f58 = 10;
D_1CCFD0_003A1838.f5C = 0xBB80;
D_1CCFD0_003A1838.f54 = 0;
func_13CB20((s32)y4, (s32)y5, 0, 0, (s16)volume, 0, 1, 0, 0, 1, func_003A2938, (u32)&D_1CCFD0_003A1838.f44);
}}}
/* localdecomp:end func_003A1838 */

/* localdecomp:start func_003A1930 */
typedef struct { u8 p0[0x44]; u32 f44; s16 f48; s16 f4A; s16 f4C; s16 f4E; u8 p50[4]; s16 f54; u8 p56[2]; s32 f58; s32 f5C; } S_CFD0_8A8;
typedef struct { u8 p0[0x7A04]; s32 f7A04; s32 t[1]; } S_160_8A8;
extern S_CFD0_8A8 D_1CCFD0_003A1930;
extern S_160_8A8 D_00160C40_003A1930;
extern void func_003A2A50();
extern void func_13CB20(long,long,s32,s32,s16,s32,s32,s32,s32,s32,void*,unsigned long);
/* Restarts music track on the idle music channel with the given flags and volume; used for
   tracks that loop. */
void func_003A1930(s32 track, s32 flags, s32 volume) {
 long first_location, next_location; s32 offset;
 if (track >= 0) { if (D_1CCFD0_003A1930.f44 == 0) { offset = D_00160C40_003A1930.t[track*2]; if (offset != 0) {
D_1CCFD0_003A1930.f48 = track;
first_location = offset + D_00160C40_003A1930.f7A04;
D_1CCFD0_003A1930.f44 = 0xFFFFFFFF;
D_1CCFD0_003A1930.f4E = 1;
D_1CCFD0_003A1930.f4C = flags;
D_1CCFD0_003A1930.f58 = 10;
D_1CCFD0_003A1930.f4A = volume;
D_1CCFD0_003A1930.f5C = 0xBB80;
D_1CCFD0_003A1930.f54 = 0;
next_location = D_00160C40_003A1930.t[(track+1)*2] + D_00160C40_003A1930.f7A04;
func_13CB20((s32)first_location, (s32)next_location, 0, 0, volume, 0, 1, 0, 0, 0, func_003A2A50, (unsigned long)((long)&D_1CCFD0_003A1930.f44 << 0x20) >> 0x20);
}}}}
/* localdecomp:end func_003A1930 */

/* localdecomp:start func_003A1A28 */
typedef struct { u8 p0[0x44]; u32 f44; s16 f48; s16 f4A; s16 f4C; s16 f4E; u8 p50[4]; s16 f54; u8 p56[2]; s32 f58; s32 f5C; } S_1CCFD0_39C9A0;
typedef struct { u8 p0[0x7A04]; s32 base; struct { s32 a; s32 b; } e[1]; } S_160C40_39C9A0;
extern S_1CCFD0_39C9A0 D_1CCFD0_003A1A28;
extern S_160C40_39C9A0 D_160C40_003A1A28;
extern void func_003A29F8();
extern void func_13CB20(long,long,s32,s32,s16,s32,s32,s32,s32,s32,void*,unsigned long);
/* Queues the following part of music track (its second pair of files) behind the stream that is
   playing, so that it continues without a gap. */
void func_003A1A28(s32 track, s32 flags, s32 volume) {
    u32 handle; long next_location, location;
    if (D_1CCFD0_003A1A28.f4E != 9) {
        handle = D_1CCFD0_003A1A28.f44;
        if (handle != 0) {
          if (handle != 0xFFFFFFFFu) {
            if (D_160C40_003A1A28.e[track + 1].a != 0) {
                D_1CCFD0_003A1A28.f48 = track;
                location = D_160C40_003A1A28.e[track + 2].a + D_160C40_003A1A28.base;
                D_1CCFD0_003A1A28.f4E = 9;
                next_location = D_160C40_003A1A28.e[track + 3].a + D_160C40_003A1A28.base;
                D_1CCFD0_003A1A28.f58 = 10;
                D_1CCFD0_003A1A28.f5C = 0xBB80;
                D_1CCFD0_003A1A28.f4A = volume;
                D_1CCFD0_003A1A28.f4C = flags;
                D_1CCFD0_003A1A28.f54 = 0;
                func_13CB20((s32)next_location, (s32)location, 0, 0, (s16)volume, 0, 1, handle, 0, (flags & 1) << 2, func_003A29F8, (u32)&D_1CCFD0_003A1A28.f44);
            }
          }
        }
    }
}
/* localdecomp:end func_003A1A28 */

/* localdecomp:start func_003A1B40 */
typedef struct { int offset, size; } SoundEntry;
typedef struct { char pad[0x7a04]; int base; SoundEntry entries[1]; } SoundTable;
typedef struct {
    unsigned int handle;
    short track, volume, flags, state, fade, unknown, crossfade, unknown2;
    int poll_interval, sample_rate;
    char tail[8];
} StreamChannel;
typedef struct { u8 pad[0x74]; StreamChannel channel[3]; } StreamState;
extern u8 D_001CCFD0_003A1B40[];
extern int func_0013CB20(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);
extern void func_003A29A8(int, long);

/* Starts the transition piece number index on its own channel, leading into music track track.
   Returns 1 if started, 0 if the channel is busy or the entry is empty. */
int func_003A1B40(int track, int index, int mode, int volume)
{
    StreamState *s = (StreamState *)D_001CCFD0_003A1B40;
    SoundTable *d;
    long first;
    int offset;
    if (s->channel[2].handle == 0) {
        d = (SoundTable *)D_00160C40;
        offset = d->entries[index].offset;
        if (offset) {
            s->channel[2].flags = mode;
            s->channel[2].handle = 0xffffffffU;
            s->channel[2].track = track;
            s->channel[2].poll_interval = 10;
            s->channel[2].sample_rate = 48000;
            s->channel[2].state = 1;
            s->channel[2].crossfade = 1;
            s->channel[2].volume = volume;
            first = offset + d->base;
            func_0013CB20(first, 0, 0, 0, (short)volume, 0, 1, 0, 0, 32,
                          func_003A29A8, (unsigned int)&s->channel[2]);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_003A1B40 */

typedef struct {
    u8 p0[0x2C]; s16 f2C; u8 p2E[0xE]; s16 f3C; s16 f3E; u8 p40[4];
    s32 f44; s16 f48; u8 p4A[2]; s16 f4C; s16 f4E; u8 p50[0x1C];
    s32 f6C; u8 p70[4]; s16 f74; s16 f76; u8 p78[0x1C];
    s32 f94; u8 p98[4]; s16 f9C; s16 f9E; u8 pA0[0x1C];
    s32 fBC; u8 pC0[4]; s16 fC4; s16 fC6;
} S_1CCFD0_39CBA0;
/* PAL candidate for func_003A1C28 (frontbin, src/frontbin/3A0C00.c).
   Retail reaches the counter D_001D9FF0 through $gp for the one-off store of
   0xB4 (it sits in a branch delay slot), but through lui/%hi + %lo for the
   loop load and store.  The file's own sized declaration (small data under
   -G8) gives the $gp store; the loop accesses use the counter's PAL address
   directly, which gcc splits into lui %hi / %lo like retail (and keeps the
   store's address in the assembler scratch $at, as retail does). */

/* localdecomp:start func_003A1C28 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 D_001D9FF0_003A1C28_lui;
__asm__(".extern D_001D9FF0_003A1C28_lui, 16");
typedef struct {
    u8 p0[0x2C]; s16 f2C; u8 p2E[0xE]; s16 f3C; s16 f3E; u8 p40[4];
    s32 f44; s16 f48; u8 p4A[2]; s16 f4C; s16 f4E; u8 p50[0x1C];
    s32 f6C; u8 p70[4]; s16 f74; s16 f76; u8 p78[0x1C];
    s32 f94; u8 p98[4]; s16 f9C; s16 f9E; u8 pA0[0x1C];
    s32 fBC; u8 pC0[4]; s16 fC4; s16 fC6;
} S_1CCFD0_39CBA0_003A1C28;
__asm__(".extern D_001D6DB8_003A1C28, 4");
extern S_1CCFD0_39CBA0_003A1C28 D_1CCFD0_003A1C28;
extern s32 D_001D6DB8_003A1C28;
extern s32 D_001D9FF0_003A1C28;
extern s32 func_13B620_003A1C28();
extern void func_13CA28(void);
extern void func_13CAE8();
extern s32 func_12C908(s32);
extern void func_13CD00();
/* Stops all streaming: waits up to 180 frames for the drive, then clears every channel. A queued
   music track is remembered as the current one. */
void func_003A1C28(void) {
    S_1CCFD0_39CBA0_003A1C28 *stream;
    s32 frames_left;
    D_001D6DB8_003A1C28 = 1;
    D_001D9FF0_003A1C28 = 0xB4;
    func_13CA28();
    func_13CAE8();
    while (func_13B620_003A1C28() != 0) {
        func_12C908(0);
        frames_left = D_001D9FF0_003A1C28_lui;
        if (frames_left == 0) {
            break;
        }
        D_001D9FF0_003A1C28_lui = frames_left - 1;
    }
    func_13CD00(1);
    stream = &D_1CCFD0_003A1C28;
    stream->f4E = 0;
    stream->f4C = 0;
    stream->f44 = 0;
    if (stream->f3C != -1) {
        stream->f48 = stream->f3C;
    }
    stream->f76 = 0;
    stream->f74 = 0;
    stream->f6C = 0;
    stream->f9E = 0;
    stream->f9C = 0;
    stream->f94 = 0;
    stream->fC6 = 0;
    stream->fC4 = 0;
    stream->fBC = 0;
    stream->f2C = 0;
    stream->f3C = -1;
    stream->f3E = -1;
    D_001D6DB8_003A1C28 = 0;
}
/* localdecomp:end func_003A1C28 */

LINKER_REMNANT("asm/remnants", func_003A1CF8);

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

/* localdecomp:start func_003A1D00 */

// Apply a single-zero address suffix identity here
extern S_1CCFD0 D_1CCFD0_003A1D00;

/* Writes 4 to the control word of the music, playing voice and transition channels, which lifts
   a pause. */
void func_003A1D00(void) {
    // Route assignments to point directly to the single-zero alias target
    D_1CCFD0_003A1D00.f50 = 4;
    D_1CCFD0_003A1D00.fc8 = 4;
    D_1CCFD0_003A1D00.f78 = 4;
}
/* localdecomp:end func_003A1D00 */

/* localdecomp:start func_003A1D20 */
typedef struct { u32 handle; s16 track; s16 f6; s16 f8; s16 state; s16 control; u8 fE[2]; } S_39CC98;
extern void func_13C118(s32);
extern void func_13CC10(s32);
extern void func_13CC40(s32);
extern void func_13CC70(s32, void *, unsigned long);
extern void func_13CCA0(s32, void *, unsigned long);
extern void func_13C200(s32, void *, unsigned long);
extern void func_13CCD0(s32, void *, unsigned long);
extern s32 func_0038CB00(void *);
extern void func_003A2AD0(s32, long);
extern void func_003A2AE8(s32, long);
extern void func_003A2A90(s32, long);
extern void func_003A2888(s32, long);
/* Per-frame update of one stream channel: handles stopping, pausing and resuming, and polls the
   sound driver for the stream's progress. */
void func_003A1D20(S_39CC98 *channel) {
    s32 handle;
    if (channel->state != 9 && channel->handle != 0 && channel->handle != 0xFFFFFFFF) {
        if (channel->state == 5) {
            if (channel->handle == 0) {
                channel->state = 0;
            } else {
                func_13C118(channel->handle);
                channel->state = 6;
            }
        } else if (channel->state == 6) {
            if (channel->handle == 0) channel->state = 0;
        }
        if (channel->handle != 0) {
            if (channel->control & 0x8000) {
                if (!(channel->state & 0x8000)) {
                    func_13CC10(channel->handle);
                    channel->state |= 0x8000;
                }
                if (func_0038CB00(channel->fE) == 2) channel->control = 4;
            } else if (channel->state & 0x8000) {
                func_13CC40(channel->handle);
                channel->state ^= 0x8000;
            }
            if (!(channel->state & 0x8000)) {
                if (channel->state == 1 || channel->state == 8 || channel->state == 9) {
                } else if (channel->state != 2 && channel->state != 3) {
                    handle = channel->handle;
                    channel->handle = 0xFFFFFFFF;
                    func_13CC70(handle, func_003A2AD0, (u32)channel);
                    func_13CCA0(handle, func_003A2AE8, (u32)channel);
                    func_13C200(handle, func_003A2A90, (u32)channel);
                } else if (channel->handle != 0xFFFFFFFF && channel->state == 2) {
                    func_13CCD0(channel->handle, func_003A2888, (u32)channel);
                }
            }
        }
    } else if (channel->state == 7 || channel->handle == 0) {
        channel->state = 0;
    }
    if (channel->state == 0) channel->track = -1;
}
/* localdecomp:end func_003A1D20 */

typedef struct {
    u32 h; s16 a; s16 b; s16 c; s16 st; s16 fl; u8 pE[2]; s16 f10; u8 p12[2]; s32 f14; s32 f18; u8 p1C[4]; s32 f20; s32 f24;
} E_39CEA8;
typedef struct {
    u8 p0[4]; s16 h4; u8 b6; u8 b7; s32 f8; u8 pC[4]; s32 f10; s32 f14;
    void (*f18)(s32, s32); s32 f1C; u8 p20[4]; s32 f24; s32 f28; s16 f2C; u8 p2E[2];
    s32 f30; s32 f34; s32 f38; s16 f3C; s16 f3E; u8 p40[4];
    E_39CEA8 e[4];
} S_39CEA8;
#define D (*(S_39CEA8 *)&D_1CCFD0_003A1838)
extern f32 D_001D6DB0;
extern f32 D_001D6DB4;
extern s32 func_0038CAD0(void *);
extern void func_003A15D0(s32, s32, s32, s32 *, s32);
extern s32 func_003A1B40(s32, s32, s32, s32);
extern void func_13C2C0(s32, s32, s32, s32, s32, s32, void *, long);
extern void func_13C2A0(s32, s32, s32, s32, s32, s32);
extern void func_13CC40(s32);
extern s32 func_003A53E8(u32, s32);
extern void func_13CDF0(s32);
#undef D
/* localdecomp:start func_003A1F30 */
/* from boot_elf func_003A2330 (twin) */
typedef struct {
    u32 h; s16 track; s16 volume; s16 flags; s16 state; s16 control; u8 pE[2]; s16 f10; u8 p12[2]; s32 f14; s32 time_left; u8 p1C[4]; s32 f20; s32 timeout;
} E_003A1F30;
typedef struct {
    u8 p0[4]; s16 read_status; u8 read_break; u8 suspended; s32 read_sector; u8 pC[4]; s32 read_count; s32 read_dest;
    void (*read_callback)(s32, s32); s32 read_callback_arg; u8 p20[4]; s32 voice_request; s32 voice_request_moby; s16 music_change_step; u8 p2E[2];
    s32 f30; s32 fade_length; s32 change_delay; s16 queued_track; s16 queued_transition; u8 p40[4];
    E_003A1F30 e[4];
} S_003A1F30;
extern S_003A1F30 D_1CCFD0_003A1F30;
__asm__(".extern D_001D6DB0, 4");
__asm__(".extern D_001D6DB4, 4");
extern f32 D_001D6DB0;
extern f32 D_001D6DB4;
extern s32 func_0038CAD0(void *);
extern void func_003A15D0(s32, s32, s32, s32 *, s32);
extern s32 func_0013C2C0(s32, s32, s32, s32, s32, s32, void *, long);
extern void func_0013C2A0(s32, s32, s32, s32, s32, s32);
extern s32 func_003A53E8(u32, s32);
extern s32 func_0013CDF0(s32);
/* Per-frame update of the sound streams: restarts or continues looping music, runs the change to
   a queued music track (fade, transition piece, new track), starts requested voices, sets
   volumes, updates each channel and retries a failed disc read. */
void func_003A1F30(void) {
    s32 x;
    s16 h;
    if (D_1CCFD0_003A1F30.suspended != 0) return;
    if (!(D_1CCFD0_003A1F30.e[0].control & 0x8000) && !(D_1CCFD0_003A1F30.e[0].state & 0x8000)) {
        if (D_1CCFD0_003A1F30.e[0].h == 0 && (D_1CCFD0_003A1F30.e[0].flags & 1) && D_1CCFD0_003A1F30.queued_track == -1) {
            func_003A1930(D_1CCFD0_003A1F30.e[0].track, D_1CCFD0_003A1F30.e[0].flags, D_1CCFD0_003A1F30.e[0].volume);
        } else if (D_1CCFD0_003A1F30.e[0].h != 0 && D_1CCFD0_003A1F30.e[0].h != 0xFFFFFFFF && D_1CCFD0_003A1F30.e[0].state == 8) {
            func_003A1A28(D_1CCFD0_003A1F30.e[0].track, D_1CCFD0_003A1F30.e[0].flags, D_1CCFD0_003A1F30.e[0].volume);
        }
    }
    if (func_0038CAD0(&D_1CCFD0_003A1F30.change_delay) != 0 && D_1CCFD0_003A1F30.queued_track != -1 && D_1CCFD0_003A1F30.music_change_step == 0) {
        if (D_1CCFD0_003A1F30.e[0].track != D_1CCFD0_003A1F30.queued_track) {
        if (D_1CCFD0_003A1F30.queued_transition == -1) {
            if (D_1CCFD0_003A1F30.e[0].state & 0x8000) {
                D_1CCFD0_003A1F30.music_change_step = 3;
                D_1CCFD0_003A1F30.e[0].state = 5;
            } else {
                D_1CCFD0_003A1F30.fade_length = 12;
                D_1CCFD0_003A1F30.e[3].time_left = 12;
                D_1CCFD0_003A1F30.music_change_step = 6;
            }
            D_1CCFD0_003A1F30.change_delay = 250;
        } else if (func_003A1B40(D_1CCFD0_003A1F30.queued_track, D_1CCFD0_003A1F30.queued_transition, D_1CCFD0_003A1F30.e[0].flags, D_1CCFD0_003A1F30.e[0].volume) != 0) {
            D_1CCFD0_003A1F30.change_delay = 0x15E;
        }
        } else D_1CCFD0_003A1F30.queued_track = -1;
    }
    if (D_1CCFD0_003A1F30.voice_request >= 0) {
        if (D_1CCFD0_003A1F30.e[2].h == 0) {
            func_003A15D0(D_1CCFD0_003A1F30.voice_request, 0, D_1CCFD0_003A1F30.voice_request_moby, (s32 *)&D_1CCFD0_003A1F30.e[2].h, 0x400);
            D_1CCFD0_003A1F30.voice_request_moby = 0;
            D_1CCFD0_003A1F30.voice_request = -1;
        } else if (D_1CCFD0_003A1F30.e[2].state != 6 && D_1CCFD0_003A1F30.e[2].state != 7) {
            D_1CCFD0_003A1F30.e[2].state = 5;
        }
    }
    if (D_1CCFD0_003A1F30.e[0].state != 9 && D_1CCFD0_003A1F30.e[0].h != 0xFFFFFFFF && !(D_1CCFD0_003A1F30.e[0].control & 0x8000) && !(D_1CCFD0_003A1F30.e[0].state & 0x8000)
        && (D_1CCFD0_003A1F30.queued_transition == -1 || (!(D_1CCFD0_003A1F30.e[3].control & 0x8000) && !(D_1CCFD0_003A1F30.e[3].state & 0x8000)))) {
        switch (D_1CCFD0_003A1F30.music_change_step) {
        case 6: {
            u32 old = D_1CCFD0_003A1F30.e[0].h;
            D_1CCFD0_003A1F30.e[0].h = 0xFFFFFFFF;
            func_0013C2C0(old, 5, D_1CCFD0_003A1F30.e[0].volume * D_1CCFD0_003A1F30.e[3].time_left / D_1CCFD0_003A1F30.fade_length, 0, 0, 0, func_003A2A90, (long)&D_1CCFD0_003A1F30.e[0].h);
            if (func_0038CAD0(&D_1CCFD0_003A1F30.e[3].time_left) != 0) {
                D_1CCFD0_003A1F30.music_change_step = 3;
                D_1CCFD0_003A1F30.e[0].state = 5;
            }
            break;
        }
        case 2: {
            s32 v = D_1CCFD0_003A1F30.e[0].volume * (D_1CCFD0_003A1F30.fade_length - (D_1CCFD0_003A1F30.f30 - D_1CCFD0_003A1F30.e[3].time_left)) / D_1CCFD0_003A1F30.fade_length;
            if (v <= 0 || !((D_1CCFD0_003A1F30.e[3].state == 4 && D_1CCFD0_003A1F30.e[3].f10 != 0) || D_1CCFD0_003A1F30.e[3].h != 0) || D_1CCFD0_003A1F30.e[0].h == 0) {
                D_1CCFD0_003A1F30.music_change_step = 3;
                D_1CCFD0_003A1F30.e[0].state = 5;
            } else if (D_1CCFD0_003A1F30.e[0].state != 9) {
                u32 old = D_1CCFD0_003A1F30.e[0].h;
                D_1CCFD0_003A1F30.e[0].h = 0xFFFFFFFF;
                func_0013C2C0(old, 5, v, 0, 0, 0, func_003A2A90, (long)&D_1CCFD0_003A1F30.e[0].h);
            }
            break;
        }
        case 3:
            if (D_1CCFD0_003A1F30.e[0].state == 0 && (D_1CCFD0_003A1F30.e[3].f10 != 0 || D_1CCFD0_003A1F30.e[3].h == 0)) {
                func_003A1838(D_1CCFD0_003A1F30.queued_track, D_1CCFD0_003A1F30.e[0].flags, D_1CCFD0_003A1F30.e[0].volume);
                D_1CCFD0_003A1F30.queued_track = -1;
                D_1CCFD0_003A1F30.music_change_step = 4;
            }
            break;
        case 4:
            if (D_1CCFD0_003A1F30.e[0].state == 3 && (D_1CCFD0_003A1F30.e[3].time_left < D_1CCFD0_003A1F30.fade_length || D_1CCFD0_003A1F30.e[3].state != 4 || (D_1CCFD0_003A1F30.e[3].f10 == 0 && D_1CCFD0_003A1F30.e[3].h == 0))) {
                func_0013CC40(D_1CCFD0_003A1F30.e[0].h);
                D_1CCFD0_003A1F30.e[0].state = 8;
                D_1CCFD0_003A1F30.music_change_step = 5;
            }
            break;
        case 5:
            if (D_1CCFD0_003A1F30.e[3].state != 4 || D_1CCFD0_003A1F30.e[3].f10 == 0) D_1CCFD0_003A1F30.music_change_step = 0;
            break;
        }
    }
    {
        E_003A1F30 *e;
        x = D_001D6DB0 * 1024.0f;
        e = &D_1CCFD0_003A1F30.e[0];
        if (e->state == 4 && D_1CCFD0_003A1F30.e->h != 0xFFFFFFFF) func_0013C2A0(D_1CCFD0_003A1F30.e->h, 1, x, 0, 0, 0);
        x = D_001D6DB4 * 1024.0f;
        e = &D_1CCFD0_003A1F30.e[1];
        if (e->state == 4 && e->h != 0xFFFFFFFF && e->f20 != -1) func_003A53E8(e->f20, x);
    }
    func_003A1D20((void *)&D_1CCFD0_003A1F30.e[0].h);
    func_003A1D20((void *)&D_1CCFD0_003A1F30.e[3].h);
    func_003A1D20((void *)&D_1CCFD0_003A1F30.e[1].h);
    func_003A1D20((void *)&D_1CCFD0_003A1F30.e[2].h);
    if (D_1CCFD0_003A1F30.e[2].state == 2 && D_1CCFD0_003A1F30.e[2].timeout < 0) {
        if (D_1CCFD0_003A1F30.e[1].state != 6 && D_1CCFD0_003A1F30.e[1].state != 7) D_1CCFD0_003A1F30.e[1].state = 5;
        if (D_1CCFD0_003A1F30.e[2].state != 6 && D_1CCFD0_003A1F30.e[2].state != 7) D_1CCFD0_003A1F30.e[2].state = 5;
    } else {
        D_1CCFD0_003A1F30.e[2].timeout--;
    }
    if (D_1CCFD0_003A1F30.read_break != 0) {
        if (func_0013CDF0(1) == 0) {
            D_1CCFD0_003A1F30.read_status = 0;
            D_1CCFD0_003A1F30.read_break = 0;
            if (D_1CCFD0_003A1F30.read_callback != 0) {
                void (*fn)(s32, s32) = D_1CCFD0_003A1F30.read_callback;
                s32 a = D_1CCFD0_003A1F30.read_callback_arg;
                D_1CCFD0_003A1F30.read_callback = 0;
                D_1CCFD0_003A1F30.read_callback_arg = 0;
                fn(a, 0);
            }
        }
    } else {
        h = D_1CCFD0_003A1F30.read_status;
        if (h == 2) {
            D_1CCFD0_003A1F30.read_status = 0;
            func_003A2598(D_1CCFD0_003A1F30.read_dest, D_1CCFD0_003A1F30.read_sector, D_1CCFD0_003A1F30.read_count);
            if (D_1CCFD0_003A1F30.read_status == 0) D_1CCFD0_003A1F30.read_status = h;
        }
    }
}
/* localdecomp:end func_003A1F30 */

/* localdecomp:start func_003A2558 */
typedef struct { u8 pad0[4]; s16 h4; u8 b6; } S_39D4D0;
extern S_39D4D0 D_001CCFD0_003A2558[];
extern s32 func_13CEB0(void);
/* If a disc read is in progress, asks the drive to break it off. */
void func_003A2558(void) {
    if (D_001CCFD0_003A2558->h4 != 0) {
        func_13CEB0();
        D_001CCFD0_003A2558->b6 = 1;
    }
}
/* localdecomp:end func_003A2558 */

/* localdecomp:start func_003A2598 */
s32 func_13CD28(s32, s32, s32, void *);             /* extern */
typedef struct { u8 pad0[0x4]; s16 f4; u8 pad6[0x2]; s32 f8; u8 padC[0x4]; s32 f10; s32 f14; s32 f18; s32 f1C; } S_001CCFD0_0039D510_0039D510;
extern S_001CCFD0_0039D510_0039D510 D_001CCFD0_003A2598[];

/* Starts an asynchronous disc read of a run of sectors, starting at sector, into dest, if no
   read is in progress. Returns the byte count, or 0 if nothing was started. */
s32 func_003A2598(s32 dest, s32 sector, s32 sectors) {
    if ((D_001CCFD0_003A2598->f4 == 0) && (sectors != 0)) {
        D_001CCFD0_003A2598->f18 = 0;
        D_001CCFD0_003A2598->f1C = 0;
        if (func_13CD28(sector, sectors, dest, (u8 *)D_001CCFD0_003A2598 + 0x40) != 0) {
            D_001CCFD0_003A2598->f14 = dest;
            D_001CCFD0_003A2598->f4 = 1;
            D_001CCFD0_003A2598->f8 = sector;
            D_001CCFD0_003A2598->f10 = sectors;
            return sectors << 0xB;
        }
    }
    return 0;
}
/* localdecomp:end func_003A2598 */

/* localdecomp:start func_003A2630 */
extern s32 func_003A2598(s32, s32, s32);
extern s32 D_001CCFD0_003A2630[];
/* Starts an asynchronous disc read and, if it started, sets the callback and its argument to be
   run when it ends. */
s32 func_003A2630(s32 dest, s32 sector, s32 sectors, s32 callback, s32 callback_arg) {
    s32 bytes = func_003A2598(dest, sector, sectors);
    if (bytes != 0) {
    D_001CCFD0_003A2630[6] = callback;
    D_001CCFD0_003A2630[7] = callback_arg;
    }
    return bytes;
}
/* localdecomp:end func_003A2630 */

typedef struct { u8 b[4]; } B4_0039D5F8;
extern B4_0039D5F8 D_001CD010[];
extern u8 D_001D52E0;
extern s32 D_001D4D00;
extern s32 D_001D4D04;
extern void func_0013CD28();
extern void func_0013CA28();
extern void func_0013B620();
/* localdecomp:start func_003A2680 */
typedef struct { u8 mode[4]; } __attribute__((packed)) CdMode_003A2680;
extern CdMode_003A2680 D_001CD010_003A2680[];
extern u8 D_001D52E0_003A2680;
__asm__(".extern D_001D52E0_003A2680, 16");
extern s32 D_001D4D00_003A2680;
__asm__(".extern D_001D4D00_003A2680, 16");
extern s32 D_001D4D04_003A2680;
__asm__(".extern D_001D4D04_003A2680, 4");
extern void func_0013CD28(s32, s32, s32, CdMode_003A2680 *);
extern void func_0013CA28(void);
extern void func_0013B620(void);

/* Reads sectors from a start sector into dest and waits for the drive to finish. Always returns
   1. */
s32 func_003A2680(s32 dest, s32 sector, s32 sectors)
{
    CdMode_003A2680 mode = D_001CD010_003A2680[0];
    mode.mode[1] = D_001D52E0_003A2680;
    D_001D4D00_003A2680 = 0;
    D_001D4D04_003A2680 = 0;
    func_0013CD28(sector, sectors, dest, &mode);
    func_0013CA28();
    func_0013B620();
    return 1;
}
/* localdecomp:end func_003A2680 */

/* localdecomp:start func_003A26F0 */
extern s32 func_003A2750(s32);
extern s32 func_003A2598(s32, s32, s32);
/* Reads sectors from a start sector into dest: finishes any pending read, starts this one and
   waits for it. Returns the byte count, or 0 if nothing was started. */
s32 func_003A26F0(s32 dest, s32 sector, s32 sectors) {
    s32 bytes;
    func_003A2750(1);
    bytes = func_003A2598(dest, sector, sectors);
    func_003A2750(1);
    return bytes;
}
/* localdecomp:end func_003A26F0 */

/* localdecomp:start func_003A2750 */
typedef struct { u8 pad[4]; s16 s; u8 pad2[0x10]; } S_39D6C8;
extern S_39D6C8 D_1CCFD0_003A2750;
extern void func_003A1F30();
extern void func_13CA28();
extern s32 func_13B620(void);
extern void func_13CA20();
extern void func_0038CB50();
/* Runs one update of the streams and disc requests; with a non-zero wait it repeats until the
   pending disc read is done. Returns the read status (0 when idle). */
s32 func_003A2750(s32 wait) {
    if (wait) {
        do {
            func_003A1F30();
            func_13CA28();
            func_13B620();
            func_13CA20();
            if (D_1CCFD0_003A2750.s == 0) break;
            func_0038CB50(0x2710);
        } while (D_1CCFD0_003A2750.s != 0);
    } else {
        func_003A1F30();
        func_13CA28();
        func_13B620();
        func_13CA20();
    }
    return D_1CCFD0_003A2750.s;
}
/* localdecomp:end func_003A2750 */

/* localdecomp:start func_003A27F8 */
s32 func_0011F0A0(s32);                       /* extern */
s32 func_13CEF8();                                  /* extern */
typedef struct { s32 x0; s16 h4; u8 b6; u8 b7; u8 pad[0x10]; void *f18; s32 f1C; } S_39D770;
extern S_39D770 D_001CCFD0_003A27F8[];

/* Disc drive callback for a finished read (event 1): marks it for retry on a drive error,
   otherwise runs the reader's callback with a flag that is 0 if the read was broken off. */
void func_003A27F8(s32 event) {
    s32 (*callback)(s32, s32);
    s32 callback_arg;
    s32 completed;

    if (event == 1) {
        if (D_001CCFD0_003A27F8->h4 == 0) {
            D_001CCFD0_003A27F8->f18 = 0;
            D_001CCFD0_003A27F8->f1C = 0;
            return;
        }
        if (func_13CEF8() != 0) {
            D_001CCFD0_003A27F8->h4 = 2;
            return;
        }
        func_0011F0A0(0);
        callback = (s32 (*)(s32, s32))D_001CCFD0_003A27F8->f18;
        D_001CCFD0_003A27F8->h4 = 0;
        completed = D_001CCFD0_003A27F8->b6 == 0;
        D_001CCFD0_003A27F8->b6 = 0U;
        if (callback != 0) {
            callback_arg = D_001CCFD0_003A27F8->f1C;
            D_001CCFD0_003A27F8->f18 = 0;
            D_001CCFD0_003A27F8->f1C = 0;
            callback(callback_arg, completed);
        }
    }
}
/* localdecomp:end func_003A27F8 */

/* localdecomp:start func_003A2888 */
/* Sound driver callback: moves a channel from state 2 to state 3 when result is non-zero. */
void func_003A2888(s32 result, long channel_addr) {
    s16 *channel = (s16 *)(u32)channel_addr;
    if (channel != 0 && result != 0 && channel[5] == 2) {
        channel[5] = 3;
    }
}
/* localdecomp:end func_003A2888 */

/* localdecomp:start func_003A28B8 */
typedef struct { u8 pad[0x48]; s16 f48, f4A, f4C; u8 pad2[0x46]; s32 f94; s16 f98, f9A, f9C; u8 pad3[0x12]; s32 fB0; } S_1CCFD0b;
extern S_1CCFD0b D_1CCFD0;
extern u8 D_001A30B0[];
extern void func_003A15D0(s32, s32, s32, s32 *, s32);
/* Callback for a voice stream start: stores the handle in the channel and its sound slot. If the
   start failed, the waiting voice is requested again. */
void func_003A28B8(s32 handle, long channel_addr) {
    u8 *channel = (u8 *)(s32)channel_addr;
    s32 slot;
    if (channel == 0) return;
    slot = *(s32 *)(channel + 0x20);
    *(s32 *)channel = handle;
    if (slot >= 0) { u8 *e = D_001A30B0 + (slot << 7); *(s32 *)(e + 0xC0) = handle; };
    if (handle != 0) {
        if (*(s16 *)(channel + 0xA) == 1) *(s16 *)(channel + 0xA) = 2;
    } else {
        func_003A15D0(D_1CCFD0.f98, D_1CCFD0.f9C, D_1CCFD0.fB0, &D_1CCFD0.f94, D_1CCFD0.f9A);
    }
}
/* localdecomp:end func_003A28B8 */

/* localdecomp:start func_003A2938 */
extern s32 D_001D6DB8;
extern void func_003A1838(s32, s32, s32);
/* Callback for a music stream start: stores the handle. On failure it tries the track again
   unless streaming is being shut down. */
void func_003A2938(s32 handle, long channel_addr) {
    u8 *channel = (u8 *)(s32)channel_addr;
    if (channel == 0) return;
    *(s32 *)channel = handle;
    if (handle != 0) {
        if (*(s16 *)(channel + 0xA) == 1) *(s16 *)(channel + 0xA) = 2;
    } else if (D_001D6DB8 == 0) {
        func_003A1838(D_1CCFD0.f48, D_1CCFD0.f4C, D_1CCFD0.f4A);
    } else {
        *(s16 *)(channel + 0xA) = 0;
    }
}
/* localdecomp:end func_003A2938 */

/* localdecomp:start func_003A29A8 */
extern s16 D_001CCFFC[];
/* Callback for a transition piece start: stores the handle and marks it playing, flagging the
   music change to begin when this piece crossfades. */
void func_003A29A8(s32 handle, long channel_addr) {
    u8 *channel = (u8 *)(s32)channel_addr;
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
/* localdecomp:end func_003A29A8 */

/* localdecomp:start func_003A29F8 */
typedef struct { s32 x0; s16 pad4; s16 pad6; s16 pad8; s16 hA; s16 padC; s16 padE; s16 h10; } S_39D970;
extern s16 D_001CCFFC[];
/* Callback for queuing the next part of a track: on success returns the channel from state 9 to
   playing, otherwise makes it idle. */
void func_003A29F8(s32 result, long channel_addr) {
    S_39D970 *channel = (S_39D970 *)(s32)channel_addr;
    if (channel) {
        if (result < 0) channel->x0 = result;
        if (result != 0) {
            if (channel->hA == 9) {
                channel->hA = 4;
                if (channel->h10) D_001CCFFC[0] = 1;
            }
        } else {
            channel->hA = 0;
        }
    }
}
/* localdecomp:end func_003A29F8 */

/* localdecomp:start func_003A2A50 */
/* Callback for a music restart: stores the handle and sets state 8, or idle if it failed. */
void func_003A2A50(s32 handle, long channel_addr) {
    u8 *channel = (u8 *)(s32)channel_addr;
    if (channel == 0) return;
    *(s32 *)channel = handle;
    if (handle != 0) {
        if (*(s16 *)(channel + 0xA) == 1) *(s16 *)(channel + 0xA) = 8;
    } else {
        *(s16 *)(channel + 0xA) = 0;
    }
}
/* localdecomp:end func_003A2A50 */

/* localdecomp:start func_003A2A90 */
/* Sound driver callback for a channel waiting on a reply (handle -1): restores the handle, and
   marks the stream ended if it is 0. */
void func_003A2A90(s32 handle, long channel_addr) {
    u8 *channel = (u8 *)(s32)channel_addr;
    if (channel == 0) return;
    if (*(u32 *)channel == 0xFFFFFFFF) {
        *(s32 *)channel = handle;
        if (handle == 0) *(s16 *)(channel + 0xA) = 7;
    }
}
/* localdecomp:end func_003A2A90 */

/* localdecomp:start func_003A2AD0 */
/* Sound driver callback: stores value at offset 0x14 of the channel. */
void func_003A2AD0(s32 value, long channel_addr) {

    s32 *channel = (s32 *)(u32)channel_addr;
    if (channel != 0) {
        channel[5] = value;
    }
}
/* localdecomp:end func_003A2AD0 */

/* localdecomp:start func_003A2AE8 */
typedef struct { u8 pad[0x10]; s16 h10; u8 pad2[6]; s32 x18; } S_39DA60;
typedef struct { u8 pad[0x2C]; s16 h2C; s16 pad2; s32 x30; s32 x34; } S2_39DA60;
extern S2_39DA60 D_001CCFD0_003A2AE8[];
/* Sound driver callback: stores the channel's time value. For a crossfading transition piece it
   also starts the music fade, lasting a quarter of that value. */
void func_003A2AE8(s32 time, long channel_addr) {
    S_39DA60 *channel = (S_39DA60 *)(s32)channel_addr;
    if (channel) {
        channel->x18 = time;
        if (channel->h10) {
            S2_39DA60 *stream = D_001CCFD0_003A2AE8;
            if (stream->h2C == 1 && time != 0) {
                stream->h2C = 2;
                stream->x30 = channel->x18;
                stream->x34 = channel->x18 / 4;
            }
        }
    }
}
/* localdecomp:end func_003A2AE8 */

LINKER_REMNANT("asm/remnants", func_003A2B58);

extern s32 D_001D6DE8[];
/* localdecomp:start func_003A2B68 */
typedef struct {
    u8 pad0[0x24];
    s32 f24;
    s32 f28;
} S_1CCFD0u;
extern S_1CCFD0u D_001CCFD0_003A2B68;
extern s32 D_001D6DE8_003A2B68;
/* Requests streamed voice sound sound_id attached to moby; the stream update starts it. Ignored
   while D_001D6DE8 is set. */
void func_003A2B68(s32 sound_id, s32 moby) {
    if (D_001D6DE8_003A2B68 == 0) {
        D_001CCFD0_003A2B68.f24 = sound_id;
        D_001CCFD0_003A2B68.f28 = moby;
    }
}
/* localdecomp:end func_003A2B68 */

LINKER_REMNANT("asm/remnants", func_003A2B88);

/* localdecomp:start func_003A2BC0 */
typedef struct {
    u8 pad0[0x198];
    s32 x198;
    u8 pad19C[0x54C - 0x19C];
    u8 x54C;
    u8 pad54D[3];
    u8 x550;
    u8 pad551[6];
    u8 x557;
    u8 pad558[0x56C - 0x558];
    s32 x56C;
    s32 x570;
    u8 pad574[0x5C0 - 0x574];
} S_005C32A0;
extern S_005C32A0 D_001CD0C0[];
extern S_005C32A0 *D_001D52FC;
extern S_005C32A0 *D_001D5300;
extern S_005C32A0 *D_001D5304;
__asm__(".extern D_001D52FC, 16");
__asm__(".extern D_001D5300, 16");
__asm__(".extern D_001D5304, 16");
extern void func_0012EA38(void);
extern void func_0012EC90(s32);
extern void func_0012EB40(s32);
extern s32 func_0012EBB8(s32);
extern s32 func_0012F0B8(s32, s32, S_005C32A0 *);
extern void func_003A2CD8();

/* Initializes controller input: opens the multitap ports and all eight pad ports and clears
   their state. */
void func_003A2BC0(void) {
    s32 i;
    s32 port;
    s32 slot;
    s32 multitap_state[2];
    func_0012EA38();
    func_0012EC90(0);
    func_0012EB40(0);
    multitap_state[0] = func_0012EBB8(0);
    func_0012EB40(1);
    multitap_state[1] = func_0012EBB8(1);
    i = 0;
    do {
        port = i > 3;
        slot = i % 4;
        func_003A2CD8(&D_001CD0C0[i]);
        func_0012F0B8(port, slot, &D_001CD0C0[i]);
        D_001CD0C0[i].x557 = slot;
        D_001CD0C0[i].x54C = port;
        D_001CD0C0[i].x198 = 0;
        D_001CD0C0[i].x550 = multitap_state[port];
        D_001CD0C0[i].x56C = 0;
        D_001CD0C0[i].x570 = 0;
        i++;
    } while (i < 8);
    D_001D52FC = D_001CD0C0;
    D_001D5304 = D_001D5300 = D_001CD0C0 + 4;
}
/* localdecomp:end func_003A2BC0 */

/* localdecomp:start func_003A2CD8 */
typedef struct {
    u8 pad0[0x100];
    f32 cur[16];
    f32 prev[16];
    u8 pad180[0x20];
    s32 x1A0;
    s32 x1A4;
    s32 x1A8;
    s32 x1AC;
    s32 x1B0;
    s32 x1B4;
    s32 x1B8;
    s32 x1BC;
    s32 x1C0;
    s32 x1C4;
    s32 x1C8;
    s32 x1CC;
    s32 x1D0;
    s32 x1D4;
    s32 x1D8;
    u8 pad1DC[0x34C - 0x1DC];
    s32 idx;
    s32 count;
    s32 btn[7];
    s32 btn2[7];
    f32 an[7][16];
} Pad_3A2F98;

/* Clears a pad's button and stick state, including the queued input frames. */
void func_003A2CD8(Pad_3A2F98 *pad) {
    s32 i, j, frame, n;

    for (i = 0; i < pad->count; i++) {
        frame = (pad->idx - i + 7) % 7;
        pad->btn[frame] = 0;
        pad->btn2[frame] = 0;
        for (j = 15; j >= 0; j--) pad->an[frame][j] = 0.0f;
    }
    pad->x1B0 = 0;
    pad->x1A0 = 0;
    pad->x1A4 = 0;
    pad->x1A8 = 0;
    pad->x1D0 = 1;
    pad->x1D4 = 1;
    pad->x1B4 = 0;
    pad->x1B8 = 0;
    pad->x1C0 = 0;
    pad->x1C4 = 0;
    pad->x1C8 = 0;
    pad->x1D8 = 0;
    for (n = 0; n < 16; n++) {
        pad->cur[n] = 0.0f;
        pad->prev[n] = 0.0f;
    }
}
/* localdecomp:end func_003A2CD8 */
