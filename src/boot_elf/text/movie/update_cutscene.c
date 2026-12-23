#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_003A7CB8(void);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
typedef int u128_t __attribute__((mode(TI)));
/* --- end of declarations from other files --- */

/* declarations of 3A56A8.c's earlier functions (tools/port_from_us.py) */
extern u8 D_001A30B0[];
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
extern s32 D_001D6E1C;
extern u8 D_1A3100[];
extern void func_13CA28(void);
extern s32 func_13B620(void);
extern void func_13C170(void);
extern s32 func_12C908(s32);
extern void func_003A5A20(void);
typedef struct { u8 x0; s8 x1; s8 x2; s8 x3; u16 x4; u16 x6; s32 x8; s32 xC; u32 x10; s32 x14; s32 x18; u8 pad[0x60-0x1C]; } S_3A0200;
extern S_3A0200 D_0022D430[];
extern s32 D_0022D8B0[];
extern void func_003C2C38(s32 p);
typedef struct O2_3A02D8 { u8 pad[8]; void *f8; } O2_3A02D8;
typedef struct { u8 pad[0x30]; u8 f30; u8 pad31; s16 f32; u16 f34; u8 pad36[0x63 - 0x36]; u8 f63; u8 pad64[4]; O2_3A02D8 *f68; } O_3A02D8;
typedef struct { O_3A02D8 *f0; u8 pad[0x40]; } S_16C580_3A02D8;
extern S_16C580_3A02D8 D_0016C580_003A5AF8;
extern u32 D_001D54D0;
extern s16 D_001D5BB0[4];
extern s16 D_001D5BB6;
extern s16 D_001D5BB8;
extern s16 D_001D5BBA;
extern s16 D_001D5BBC;
extern O_3A02D8 *func_003C2868_003A5AF8(s32, s32);
extern void func_003A5AA0(void);
typedef struct { u8 p0[0x20]; s16 f20; } S_16C580_3A0D58;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A0D58;
extern S_16C580_3A0D58 D_16C580_003A6578;
extern f32 func_00382918(void);
extern void func_003C4FD0(f32 *v, f32 r);
typedef struct { u8 pad[0x30]; s32 f30; u8 pad2[0x38]; s32 f6C; } S_225780;
typedef struct { s32 v[0x53]; } E_160C40;
typedef struct { u8 pad[0x1284]; s32 f1284; u8 pad2[0xB0]; E_160C40 e[1]; } S_160C40;
extern S_225780 D_00225700_003A6C08;
extern S_160C40 D_160C40;
extern s32 func_003A2998(s32, s32, s32);
extern s32 func_003A2B50(s32);

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A1438;
typedef struct {
    u8 pad[0x10]; V4_3A1438 f10; u8 pad20[0x40 - 0x20]; u8 f40; u8 f41; u8 pad42[2]; f32 f44;
    u8 pad48[0x61 - 0x48]; u8 f61; u8 pad62; u8 f63; u8 pad64[4]; u8 *f68; u8 pad6C[0xAA - 0x6C]; s16 fAA;
} O_3A1438;
typedef struct { u8 pad[0x20]; u8 f20; u8 pad21[0x34 - 0x21]; u16 f34; u8 pad36[0xAA - 0x36]; s16 fAA; u8 padAC[0x100 - 0xAC]; } E_3A1438;
typedef struct {
    u8 pad[0x34]; s32 f34; s32 f38; s32 f3C; s16 f40; u8 pad42[2]; s16 f44; u8 pad46[2]; s16 f48;
    u8 pad4A[0x60 - 0x4A]; s8 f60; u8 pad61[0x1A0 - 0x61]; O_3A1438 *f1A0[1];
} S_225780_3A1438;
typedef struct { u8 pad[0x1A0]; unsigned long f1A0; } Pad_3A1438;
typedef struct { u8 pad[0x25C0]; O_3A1438 *f25C0; } S_1A4BE0_3A1438;
extern S_225780_3A1438 D_00225700_003A6C90;
extern S_1A4BE0_3A1438 D_001A4BE0_003A6C90;
extern f32 D_001D9BD0_003A6C90;
extern s32 D_001D5B90_003A6C90;
extern Pad_3A1438 *D_001D52FC_003A6C90;
extern s32 D_00142690_003A6C90[];
extern s32 D_001D4D40_003A6C90;
extern s32 D_001D545C_003A6C90;
extern s32 D_00143950_003A6C90[];
extern s16 D_001CCFD4_003A6C90[];
extern O_3A1438 *D_001DA008;
extern s32 D_001D4B60_003A6C90;
extern E_3A1438 *D_001DA49C_003A6C90;
extern E_3A1438 *D_001DA4A4_003A6C90;
extern void func_003E58D8(void);
extern s32 func_003A1B98(void);
extern void func_003C2D68_003A6C90(O_3A1438 *);
extern void func_0038D200_003A6C90(void *, void *, f32);
extern void func_003A5CC0(O_3A1438 *, s32);
extern void func_0038A2F8_003A6C90(void (*)(), O_3A1438 *);
extern void func_003C7FF0_003A6C90(O_3A1438 *);
extern void func_00381C78(O_3A1438 *, s32);
extern void func_00381BA0(O_3A1438 *);
extern s32 func_00381BC0_003A6C90(void);
extern void func_003D0ED8(void);
extern void func_003A70C8(void);
extern s32 func_003A6C08(s32);
extern s32 func_003A2B50(s32);
extern void func_003E5970(void);
/* localdecomp:start func_003A6C90 */
#include "vu0.h"
extern f32 D_001D9BD0_003A6C90_003A6C90[1];
extern void func_003A8440(void);
extern s32 func_003E5A98(void);
extern void func_003A7EF8();
extern s32 func_003A4688(void);
/* Advances the running real-time cutscene by one frame: fades in, loads the next chunk when the
   current one runs out, poses every actor moby (positions are blended at half steps) and checks
   for a skip. Returns 1 when the player skips it. */
s32 func_003A6C90(void) {
    s32 skipped;
    s32 finished;
    f32 fade;
    if (D_00225700_003A6C90.f60 != 0) return 0;
    if (!(D_00225700_003A6C90.f34 + 1 < D_00225700_003A6C90.f40)) {
        D_001D5B90_003A6C90 = 0;
        D_00225700_003A6C90.f60 = 1;
        return 0;
    }
    func_003E58D8();
    func_003A8440();
    fade = D_001D9BD0_003A6C90_003A6C90[0] - 0.34f;
    D_00225700_003A6C90.f38++;
    D_00225700_003A6C90.f34++;
    D_001D9BD0_003A6C90_003A6C90[0] = fade;
    if (fade < 0.0f) D_001D9BD0_003A6C90_003A6C90[0] = 0.0f;
    if (!(D_00225700_003A6C90.f34 < D_00225700_003A6C90.f48)) func_003A1B98();
    skipped = 0;
    finished = !(D_00225700_003A6C90.f34 < D_00225700_003A6C90.f40);
    if (D_00225700_003A6C90.f34 >= 0xF && D_001D9BD0_003A6C90_003A6C90[0] == 0.0f) {
        if (((D_00142690_003A6C90[0] & 0xFFFF0000) != 0 || D_001D4D40_003A6C90 != 0 || D_001D545C_003A6C90 <= 0)
            && (((long)D_001D52FC_003A6C90->f1A0 >> 32) & 0x800)) {
            skipped = 1;
        } else if ((D_001D52FC_003A6C90->f1A0 & 0x8000000000FUL) == 0x8000000000FUL) {
            skipped = 1;
        }
    }
    if (skipped != 0 || finished) {
        D_00225700_003A6C90.f60 = 1;
        D_001D5B90_003A6C90 = 0;
    } else {
        s32 i;
        s32 full_blend;
        s32 chunk_frames = D_00143950_003A6C90[0] ? 0x50 : 0x60;
        if (D_00225700_003A6C90.f38 >= chunk_frames) {
            D_00225700_003A6C90.f3C++;
            if (D_001CCFD4_003A6C90[0] != 0) func_003A2B50(1);
            func_003A70C8();
            func_003A6C08(D_00225700_003A6C90.f3C + 1);
        }
        /* Each actor position is blended between two keys; the game advances one key every two
           frames. */
        full_blend = func_003E5A98();
        for (i = 0; i < D_00225700_003A6C90.f44; i++) {
            O_3A1438 *actor = D_00225700_003A6C90.f1A0[i];
            s32 key = D_00225700_003A6C90.f38 >> 1;
            u8 *key_positions;
            V4_3A1438 point_a, point_b;
            actor->f41 = key + 1;
            actor->f40 = key;
            func_003C2D68_003A6C90(actor);
            actor->f44 = (f32)(D_00225700_003A6C90.f38 & 1) * 0.5f;
            if (full_blend != 0 && (D_00225700_003A6C90.f38 & 1)) actor->f44 = 1.0f;
            key_positions = actor->f68;
            func_0038D200_003A6C90(&point_a, key_positions + actor->f40 * 16, 1.0f - actor->f44);
            func_0038D200_003A6C90(&point_b, key_positions + actor->f41 * 16, actor->f44);
            {
                vu0_q x, y;
                __asm__("lqc2 %0, %1" : "=j"(x) : "m"(point_a));
                __asm__("lqc2 %0, %1" : "=j"(y) : "m"(point_b));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                __asm__("sqc2 %1, %0" : "=m"(actor->f10) : "j"(x));
            }
            {
                s32 class_id = actor->fAA;
                if (class_id == 0xD54) {
                    actor->f63 = 8;
                    func_003A5CC0(actor, 0);
                    if (D_001DA008 == 0 || D_001DA008->fAA == class_id) func_0038A2F8_003A6C90(func_003A7EF8, actor);
                }
            }
            actor->f61 = 0xFF;
            func_003C7FF0_003A6C90(actor);
            if (actor->fAA == 0) {
                D_001A4BE0_003A6C90.f25C0 = actor;
                func_00381C78(actor, 1);
            }
            if (actor->fAA == 10) func_00381BA0(actor);
        }
        if (D_001D4B60_003A6C90 == 4 || func_00381BC0_003A6C90() > 0) {
            E_3A1438 *moby;
            for (moby = D_001DA49C_003A6C90; moby < D_001DA4A4_003A6C90; moby++) {
                if (moby->f20 < 0xFE && moby->fAA == 0x50A) moby->f34 |= 1;
            }
        }
    }
    func_003A4688();
    func_003D0ED8();
    func_003E5970();
    return skipped;
}
/* localdecomp:end func_003A6C90 */

typedef struct { u8 pad[6]; u8 f6; u8 pad7[5]; u8 fC; u8 padD[0x48 - 0xD]; void *f48[1]; } T_3A1870;
typedef struct { u8 pad[0x10]; u8 n; u8 pad11[0xB]; s32 a[1]; } E_3A1870;
typedef struct {
    u8 pad[0x24]; T_3A1870 *f24; u8 pad28[0x32 - 0x28]; s16 f32; u16 f34; u8 pad36[2];
    long f38; u8 pad40[2]; u8 f42; u8 f43; u8 pad44[0x62 - 0x44]; u8 f62; u8 f63; u8 pad64[4];
    u8 *f68; u8 pad6C[0x98 - 0x6C]; s32 f98; u8 pad9C[0xAA - 0x9C]; s16 fAA;
} O_3A1870;
typedef struct {
    u8 pad[0x38]; s32 f38; u8 pad3C[4]; s16 f40; u8 pad42[2]; s16 f44; u8 pad46[2]; s16 f48;
    u8 pad4A[0x54 - 0x4A]; O_3A1870 *f54; u8 pad58[0x64 - 0x58]; u8 *f64; u8 *f68; s32 f6C;
    u8 pad70[0x1A0 - 0x70]; O_3A1870 *f1A0[1];
} S_225780_3A1870;
/* localdecomp:start func_003A70C8 */
typedef struct { u8 pad[6]; u8 f6; u8 pad7[5]; u8 fC; u8 padD[0x48 - 0xD]; void *f48[1]; } T_3A1870_003A70C8;
typedef struct { u8 pad[0x10]; u8 n; u8 pad11[0xB]; s32 a[1]; } E_3A1870_003A70C8;
typedef struct {
    u8 pad[0x24]; T_3A1870_003A70C8 *f24; u8 pad28[0x32 - 0x28]; s16 f32; u16 f34; u8 pad36[2];
    long f38; u8 pad40[2]; u8 f42; u8 f43; u8 pad44[0x62 - 0x44]; u8 f62; u8 f63; u8 pad64[4];
    u8 *f68; u8 pad6C[0x98 - 0x6C]; s32 f98; u8 pad9C[0xAA - 0x9C]; s16 fAA;
} O_3A1870_003A70C8;
typedef struct {
    u8 pad[0x38]; s32 f38; u8 pad3C[4]; s16 f40; u8 pad42[2]; s16 f44; u8 pad46[2]; s16 f48;
    u8 pad4A[0x54 - 0x4A]; O_3A1870_003A70C8 *f54; u8 pad58[0x64 - 0x58]; u8 *f64; u8 *f68; s32 f6C;
    u8 pad70[0x1A0 - 0x70]; O_3A1870_003A70C8 *f1A0[1];
} S_225780_3A1870_003A70C8;
extern S_225780_3A1870_003A70C8 D_00225700_003A6F50;
extern O_3A1870_003A70C8 *D_001D9BCC;
extern void func_11F0A0(s32);
extern void func_003A0B60(u8 *, u32);
extern void func_003C2990(O_3A1870_003A70C8 *, s32);
extern O_3A1870_003A70C8 *func_003C2868_003A6F50(s32, s32);
/* Unpacks the chunk just read and sets up its actors: reads the frame counts from the header,
   creates any actor moby not yet present (class 0 reuses D_001D9BCC, class 0x215 becomes the
   ship, 0xD54), and hooks up each actor's animation sequence and position keys. */
void func_003A70C8(void) {
    s32 i;
    u8 *chunk;
    s32 *record_offsets;
    u8 *record;
    u8 *key_positions;
    s32 class_id;
    O_3A1870_003A70C8 *actor;
    s32 sequence_slot;
    s32 j;
    func_11F0A0(0);
    func_003A0B60((u8 *)D_00225700_003A6F50.f6C, (u32)D_00225700_003A6F50.f68);
    func_11F0A0(0);
    chunk = D_00225700_003A6F50.f68;
    D_00225700_003A6F50.f38 = 0;
    record_offsets = (s32 *)(chunk + 0x14);
    D_00225700_003A6F50.f40 = *(u16 *)(chunk + 0);
    D_00225700_003A6F50.f48 = *(u16 *)(chunk + 8);
    D_00225700_003A6F50.f44 = *(u16 *)(chunk + 0xC);
    D_00225700_003A6F50.f64 = chunk + *(s32 *)(chunk + 0x10);
    for (i = 0; i < D_00225700_003A6F50.f44; i++) {
        record = chunk + *record_offsets++;
        class_id = *(s32 *)record;
        record += 0xC;
        actor = D_00225700_003A6F50.f1A0[i];
        key_positions = chunk + *(s32 *)record;
        record += 4;
        if (class_id == 0x215) class_id = 0xD54;
        if (actor == 0) {
            if (class_id == 0) {
                actor = D_001D9BCC;
                func_003C2990(actor, 0);
            } else {
                actor = func_003C2868_003A6F50(class_id, 0x80);
            }
            actor->f32 = 0x1FF;
            actor->f34 |= 6;
            actor->f62 = 0xFF;
            actor->f38 = 0x20202000000000UL;
            actor->f98 = 0;
            if (actor->f24->f6 != 0) {
                if (actor->fAA == 0xD54) actor->f63 = 0;
                else actor->f63 = 8;
            }
            sequence_slot = actor->f24->fC;
            actor->f24->fC = sequence_slot + 1;
            actor->f42 = sequence_slot;
            actor->f43 = sequence_slot;
            D_00225700_003A6F50.f1A0[i] = actor;
            if (actor->fAA == 0xD54) D_00225700_003A6F50.f54 = actor;
        }
        actor->f68 = key_positions;
        actor->f24->f48[actor->f42] = record;
        for (j = 0; j < ((E_3A1870_003A70C8 *)record)->n; j++) {
            /* The sequence stores its frames as offsets from its own start; turn them into
               pointers. */
            ((E_3A1870_003A70C8 *)record)->a[j] = (s32)(record + ((E_3A1870_003A70C8 *)record)->a[j]);
        }
    }
}
/* localdecomp:end func_003A70C8 */

/* PAL candidate for func_003A72F8 (boot_elf, file 3A6C90.c).
   The C body is the US draft: it already produces retail's exact instruction
   sequence.  Only the address of the table differs: retail reaches
   D_001D6EF8 through $gp (addiu $a1, $gp, -0x59B8), while Ps2EeAs (this file's
   @ps2as assembler) expands gcc's `la` macro to lui/addiu unless it already
   knows the symbol is small.  The size hint below tells it, before the use;
   it declares a size only and creates no storage. */

/* localdecomp:start func_003A72F8 */
__asm__(".extern D_001D6EF8, 8");
extern s32 D_001D6EF8[2];
/* Returns the slot (0 or 1) of the given id in the table of real-time cutscenes, or -1 if it is
   not one of them. */
s32 func_003A72F8(s32 cutscene_id) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (D_001D6EF8[i] == cutscene_id) return i;
    }
    return -1;
}
/* localdecomp:end func_003A72F8 */

typedef struct {
    u8 pad[0x30]; s32 f30; s32 f34; u8 pad38[4]; s32 f3C; u8 pad40[8]; s16 f48; u8 pad4A[2]; s32 f4C;
    u8 pad50[8]; s32 f58; u8 pad5C[0x68 - 0x5C]; s32 f68; s32 f6C; u8 pad70[0x1E0 - 0x70];
} S_225780_3A1AD0;
typedef struct { u8 pad[8]; s32 f8; s32 fC; u8 pad10[0x14C - 0x10]; } R_3A1AD0;
typedef struct { u8 pad[0x1284]; s32 f1284; u8 pad1288[0x1300 - 0x1288]; R_3A1AD0 r[1]; } S_160C40_3A1AD0;
typedef struct { u8 pad[4]; s16 f4; u8 pad6[0x76 - 6]; s16 f76; u8 pad78[0x98 - 0x78]; s16 f98; u8 pad9A[4]; s16 f9E; } S_1CCFD0_3A1AD0;
typedef struct { u8 pad[6]; u8 f6; u8 pad7[9]; } S_143950_3A1AD0;
extern S_225780_3A1AD0 D_00225700_003A7328;
extern S_160C40_3A1AD0 D_160C40_003A7328;
extern S_1CCFD0_3A1AD0 D_1CCFD0_003A7328;
extern S_143950_3A1AD0 D_00143950_003A7328;
extern u32 D_142BA0[];
extern s32 D_002275EC[];
extern u8 D_1A5DC0[];
extern u8 D_001D9960[8];
extern u8 D_001D98A0[8];
extern u8 D_001E2240[];
extern u8 D_001D98E0[8];
extern u8 D_001D9920[8];
extern f32 D_001D5BC8;
extern s32 D_001D5BCC;
extern s32 D_001D5B94;
extern s32 D_001D9BDC_003A7328;
extern s32 D_001D9BE0_003A7328;
extern f32 D_001D9BD0_003A7328[1];
extern s32 D_001D9BD8_003A7328[1];
extern void func_0038CF58(void *, s32, s32);
extern s32 func_003A72F8(s32);
extern void func_0038A618(s32);
extern s32 func_003A6C08(s32);
extern void func_003A70C8(void);
extern void func_003A83E8(void);
extern void func_003A2F68(s32, s32);
extern s32 func_12C908(s32);
extern s32 func_003A1B98(void);
/* localdecomp:start func_003A7328 */
/* from the US decomp's func_003A71B0 (nonmatching/boot_elf draft) */
extern s32 func_003A4688(void);
__asm__(".extern D_001D9BE0_003A7328, 4");
/* Loads real-time cutscene lvl: marks its id as seen, clears the cutscene state and buffers,
   reads its extra data and first chunk, starts its audio stream and waits until that is ready.
   Returns 0 if the id has no cutscene, else 1. */
s32 func_003A7328(s32 cutscene_id) {
    s32 slot;
    s32 memory_top;
    s32 i;
    s32 extra_buffer;
    s32 extra_sectors;
    s32 extra_sector;
    S_143950_3A1AD0 *options;
    if (cutscene_id >= 0) { u32 *seen_word = &D_142BA0[(u32)cutscene_id >> 2]; *seen_word |= 1 << (cutscene_id & 0x1F); }
    slot = func_003A72F8(cutscene_id);
    if (slot < 0) return 0;
    func_0038CF58(D_1A5DC0, 0, 0x230);
    func_0038CF58(&D_00225700_003A7328, 0, 0x1E0);
    func_0038CF58(D_001D9960, 0, 0x40);
    func_0038CF58(D_001D98A0, 0, 0x40);
    func_0038CF58(D_001E2240, 0, 0x40);
    func_0038CF58(D_001E2240 + 0x40, 0, 0x40);
    func_0038CF58(D_001D98E0, 0, 0x40);
    func_0038CF58(D_001D9920, 0, 0x40);
    memory_top = D_002275EC[0];
    D_00225700_003A7328.f30 = slot;
    D_00225700_003A7328.f68 = memory_top - 0x82000;
    D_00225700_003A7328.f6C = memory_top - 0x102000;
    D_001D5BC8 = 1.0f;
    D_001D5BCC = 0;
    D_00225700_003A7328.f34 = 0;
    D_00225700_003A7328.f3C = 0;
    D_00225700_003A7328.f58 = memory_top - 0x90000;
    { s32 j; for (j = 0; j < 1; j++) { D_001D9BD0_003A7328[j] = 1.0f; D_001D9BD8_003A7328[j] = 0; } }
    D_001D5B94 = 2;
    D_001D9BDC_003A7328 = 1;
    D_001D9BE0_003A7328 = 0x34;
    options = &D_00143950_003A7328;
    if (options->f6 != 0) {
        D_00225700_003A7328.f4C = 0;
        extra_buffer = D_00225700_003A7328.f58 + 0x8E000;
        extra_sectors = D_160C40_003A7328.r[D_00225700_003A7328.f30].fC;
        extra_sector = D_160C40_003A7328.r[D_00225700_003A7328.f30].f8;
        if (extra_sectors > 0) {
            func_003A2998(extra_buffer, extra_sector + D_160C40_003A7328.f1284, extra_sectors);
            func_003A2B50(1);
            D_00225700_003A7328.f4C = extra_buffer;
        }
    }
    if (D_1CCFD0_003A7328.f4 != 0) {
        func_0038A618(5);
        func_003A2B50(1);
        func_003A6C08(0);
    } else {
        func_003A6C08(0);
        func_0038A618(5);
    }
    if (D_1CCFD0_003A7328.f4 != 0) func_003A2B50(1);
    func_003A70C8();
    func_003A83E8();
    func_003A2F68(D_00225700_003A7328.f30 + 4000, 0);
    while (D_1CCFD0_003A7328.f76 != 0 || D_1CCFD0_003A7328.f9E != 3 || D_1CCFD0_003A7328.f98 >= 7000) {
        func_003A4688();
        func_12C908(0);
    }
    D_00225700_003A7328.f48 = -3;
    func_003A1B98();
    func_003A6C08(1);
    for (i = 0; D_00225700_003A7328.f48 < i; i--) func_12C908(0);
    return 1;
}
/* localdecomp:end func_003A7328 */

typedef struct { u8 p0[0x24]; s32 f24; u8 p28[0x44]; s32 f6C; u8 p70[6]; u16 f76; u8 p78[0x1C]; s32 f94; u8 p98[6]; u16 f9E; } S_3A1E48a;
typedef struct { u8 p0[0xC]; u8 bC; u8 pD[0x3B]; s32 f48[1]; } S_3A1E48c;
typedef struct { u8 p0[0x24]; S_3A1E48c *f24; } S_3A1E48d;
typedef struct { u8 p0[0x44]; s16 n44; u8 p46[0x15A]; S_3A1E48d *e[1]; } S_3A1E48b;
typedef struct { u8 p0[0x34]; u16 h34; } S_3A1E48e;
extern S_3A1E48a D_001CCFD0_003A76A0;
extern u8 D_00225900_003A76A0[];
extern S_3A1E48b D_00225700_003A76A0;
extern u8 D_001A4BE0_003A76A0[];
extern S_3A1E48e *D_001D9DD8;
extern s32 D_001D9BDC;
extern s32 D_001D9BE0;
extern s32 D_001D9BD0[1];
extern void func_0038A618(s32);
extern s32 func_12C908(s32);
extern void func_13B620_003A76A0(void);
extern void func_003877A0();
extern void func_003C2C38(s32 p);
/* localdecomp:start func_003A76A0 */
/* Same source as its frontbin twin func_003A72A0, in src/frontbin/3A6890.c. */
extern S_3A1E48e *D_001D9DD4_003A76A0[2];
/* Ends a real-time cutscene: stops its audio, waits for disc and sound work to finish, removes
   the actor mobys it created and resets the fade values. */
void func_003A76A0(void) {
    s32 i;
    if ((u16)(D_001CCFD0_003A76A0.f76 - 6) >= 2) D_001CCFD0_003A76A0.f76 = 5;
    if ((u16)(D_001CCFD0_003A76A0.f9E - 6) >= 2) D_001CCFD0_003A76A0.f9E = 5;
    func_0038A618(0xC);
    while (D_001CCFD0_003A76A0.f6C != 0 || D_001CCFD0_003A76A0.f24 != -1 || D_001CCFD0_003A76A0.f94 != 0) {
        func_003A4688();
        func_12C908(0);
    }
    while (func_13B620() != 0) {
    }
    {
        s32 j;
        D_001D9BDC = 0;
        D_001D9BE0 = 0;
        for (j = 0; j >= 0; j--) D_001D9BD0[j] = 0;
    }
    {
        u8 *q = D_00225900_003A76A0;
        *(f32 *)(q + 0xB0) = 0.63f;
    }
    func_003877A0();
    for (i = 0; i < D_00225700_003A76A0.n44; i++) {
        S_3A1E48d *actor = D_00225700_003A76A0.e[i];
        if (actor) {
            actor->f24->bC--;
            actor->f24->f48[actor->f24->bC] = 0;
            func_003C2C38((s32)actor);
            D_00225700_003A76A0.e[i] = 0;
        }
    }
    {
        u8 *q = D_001A4BE0_003A76A0;
        if (*(s32 *)(q + 0x12A0)) {
            func_003C2C38(*(s32 *)(q + 0x12A0));
            *(s32 *)(q + 0x12A0) = 0;
        }
    }
    if (D_001D9DD4_003A76A0[1]) D_001D9DD4_003A76A0[1]->h34 &= ~1;
}
/* localdecomp:end func_003A76A0 */

/* PAL candidate for func_003A7880 (boot_elf): the US draft
   (rac3-uya-decomp func_003A7708) with the missing declaration of
   func_003A7328_003A7880 added, so it builds with the flags of
   src/boot_elf/text/3A6C90.c. */

/* localdecomp:start func_003A7880 */
typedef struct { u8 pad[0x44]; s16 h44; u8 pad2[0x15A]; s32 tbl[1]; } S_225780_3A2028;
typedef struct { u8 pad[0x28]; s32 f28; } E_3A2028;
extern S_225780_3A2028 D_00225700_3A7708;
extern E_3A2028 *D_001DA49C_3A7708;
extern s32 D_001D5B94;
extern s32 D_001D5B90;
extern s32 D_001D9BC4;
extern s32 D_001D9BC8;
extern s32 D_001D9D1C;
extern void func_003A9588();
extern void func_003A9508();
extern void func_003927B0();
extern void func_00392B28();
extern void func_00392698();
extern void func_0039C7F0();
extern void func_003865D0();
extern void func_003C3178();
extern void func_00388348();
extern void func_003A3F70();
extern s32 func_003A6C90();
extern void func_00392730();
extern void func_00388ED8();
extern void func_003A96A8();
extern void func_003A76A0();
extern s32 func_003A7328_003A7880();
/* Loads and plays a whole real-time cutscene, running its own frame loop until the game state
   leaves 2, then unloads it. Returns 1 if the cutscene could not be loaded or the player skipped
   it, else 0. */
s32 func_003A7880(void) {
    E_3A2028 *list_head;
    E_3A2028 *actor;
    s32 i;
    s32 skipped;
    s32 next_state;
    if (func_003A7328_003A7880() == 0) return 1;
    list_head = D_001DA49C_3A7708;
    /* Chain the actors through +0x28 in front of the level's first moby. */
    for (i = 0; i < D_00225700_3A7708.h44; i++) {
        do { actor = (E_3A2028 *)D_00225700_3A7708.tbl[i]; } while (0);
        if (actor != 0 && list_head != actor) {
            do { actor->f28 = (s32)list_head; list_head = actor; } while (0);
        }
    }
    D_001D5B94 = 2;
    do {
        func_003A9588();
        func_003A9508();
        func_003927B0();
        func_00392B28(1);
        func_00392698();
        func_0039C7F0();
        func_003865D0();
        func_003C3178();
        func_00388348();
        D_001D9D1C = -1;
        func_003A3F70();
        skipped = func_003A6C90();
        func_00392730(0);
        D_001D9BC4 = 0x131;
        func_00388ED8(0);
        next_state = D_001D5B90;
        if (next_state != -2) {
            D_001D5B94 = next_state;
            D_001D5B90 = -2;
        }
        func_003A96A8(1);
        func_12C908(0);
        D_001D9BC8 = D_001D9BC8 + 1;
    } while (D_001D5B94 == 2);
    D_001D5B94 = 0;
    func_003A76A0();
    return skipped;
}
/* localdecomp:end func_003A7880 */

/* localdecomp:start func_003A7A18 */
typedef struct { u8 p0[0x34]; s32 f34; u8 p38[0x14]; s32 f4C; } S_225780_3A21C0;
extern S_225780_3A21C0 D_00225700_003A7A18;
extern u8 D_00160C40_003A8C70[];
extern u8 D_00142BA0[];
extern u8 D_001A30B0[];
extern u8 D_00143A07[];
extern u8 D_001D52E0;
extern u8 D_13D208[];
extern s32 D_002275EC[];
extern s32 D_001D4BB0;
extern s32 D_001D4BB4;
extern s32 D_001D5B94;
extern s32 D_001D9BC8;
extern void func_003A2028(void);
extern s32 func_003A8B28(s32);
extern void func_13CF80(s32, s32, s32, s32, s32);
extern void func_0038A618(s32);
extern void func_003A96A8(s32);
extern s32 func_12C908(s32);
extern void func_00388348();
extern void func_003916C8(void);
extern void func_003A9588();
extern void func_003A9508();
extern void func_11F0A0(s32);
extern void func_003A5830(void);
extern long func_13CDF0_003A7A18(s32);
extern s32 func_13CD28(s32, s32, s32, void *);
extern void func_003A8B90(s32, s32, s32, s32);
extern u32 func_003A8BE8(s32, u32);
extern s32 func_003AFC48(s32, s32, s32 (*)(s32, s32), s32, s32);
extern s32 func_12A9F0(s32, s32);
extern void func_12D4D8(u8 *);
extern void func_003A94C0(void);
/* Plays full-screen movie movie_id from disc: marks it as seen, stops sound, reads its 16-sector
   side file (probably subtitles) if it has one, sets up the stream buffers and runs the movie
   player in the current language. Returns 1 if the player returns nonzero. */
s32 func_003A7A18(s32 movie_id) {
    s32 movie_index;
    u8 *disc_toc;
    s32 movie_table;
    s32 entry_offset;
    s32 movie_sector;
    s32 movie_size;
    s32 *subtitle_sector;
    s32 buffer_a;
    s32 buffer_b;
    s32 subtitle_buffer;
    u8 read_mode[4];
    s32 one;
    D_001D4BB0 = D_001D4BB4;
    one = 1;
    func_003A2028();
    D_001D5B94 = one;
    if (movie_id >= 0) {
        u32 *seen_word = (u32 *)(D_00142BA0 + (((u32)movie_id >> 2) << 2));
        *seen_word |= one << (movie_id & 0x1F);
    }
    movie_index = func_003A8B28(movie_id);
    disc_toc = D_00160C40_003A8C70;
    movie_table = (s32)disc_toc + 8;
    entry_offset = (movie_index * 4 + 2) << 2;
    D_001A30B0[0x43] |= 8;
    movie_sector = *(s32 *)(entry_offset + movie_table) + *(s32 *)(disc_toc + 4);
    movie_size = *(s32 *)(D_00160C40_003A8C70 + entry_offset + 0xC);
    D_00225700_003A7A18.f4C = 0;
    D_00225700_003A7A18.f34 = 0;
    func_13CF80(2, 0, 0, 0, 0);
    func_0038A618(4);
    func_003A96A8(1);
    func_12C908(0);
    D_001D9BC8 = D_001D9BC8 + 1;
    func_00388348();
    func_003916C8();
    func_003A9588();
    func_003A9508();
    func_11F0A0(0);
    func_003A5830();
    func_003A2028();
    func_11F0A0(0);
    func_003A5830();
    func_003A2028();
    func_13CDF0_003A7A18(0);
    subtitle_sector = (s32 *)((movie_index << 4) + movie_table);
    buffer_a = D_002275EC[0] - 0x2C0000;
    buffer_b = buffer_a - 0x1E0000;
    subtitle_buffer = buffer_b - 0x8000;
    if (*subtitle_sector != 0) {
        read_mode[0] = 100;
        read_mode[1] = D_001D52E0;
        read_mode[2] = 0;
        func_13CDF0_003A7A18(0);
        func_13CD28(*subtitle_sector + *(s32 *)(disc_toc + 4), 0x10, subtitle_buffer, read_mode);
        func_13CDF0_003A7A18(0);
        D_00225700_003A7A18.f4C = subtitle_buffer;
    } else {
        D_00225700_003A7A18.f4C = 0;
    }
    D_00225700_003A7A18.f34 = 0;
    func_003A8B90(buffer_a, 0x2C0000, buffer_b, 0x1E0000);
    one = func_003AFC48(movie_sector, movie_size, (s32 (*)(s32, s32))func_003A8BE8, D_00143A07[0], 0) != 0;
    func_12C908(0);
    func_12A9F0(0, 0);
    func_12D4D8(D_13D208);
    func_003A94C0();
    func_0038A618(4);
    D_001D5B94 = 6;
    D_001A30B0[0x43] |= 0x10;
    return one;
}
/* localdecomp:end func_003A7A18 */

/* localdecomp:start func_003A7CB8 */
extern s32 D_001D9D04;
extern s32 D_001D4B48;
extern s32 D_001D9D2C;
extern s32 D_001D545C_003A6C90;
extern u8 D_001CCFD0_003A7CB8[];
extern u8 D_00225900_003A7CB8[];
extern u8 D_002D2100[];
typedef struct { u8 pad[0x90]; s32 slot[6]; } S_003A7CB8;
extern S_003A7CB8 D_001A30B0_003A7CB8;
__asm__(".extern D_001A30B0_003A7CB8, 16");

extern u8 D_001D9C44, D_001D9C45, D_001D9C46;
extern f32 D_001D9C48, D_001D9C4C, D_001D9C50, D_001D9C54;
extern s32 func_003BD870(void);
extern void func_0038A618(s32);
extern void func_11F0A0(s32);
extern void func_13CF80(s32,s32,s32,s32,s32);
extern void func_13CA28(void);
extern s32 func_13B620(void);
extern void func_003A5830(void);
extern void func_003A2028(void);
extern void func_0013BF00(s32);
extern void func_0013BED0(void);
extern void func_00392640(s32,long,long);
extern void func_0013D310(s32,void *);
extern s32 func_12C908(s32);
extern void func_0039C7F0();
extern void func_0039B1C0(void);
extern s32 func_0039A5C0(void);
extern void func_0013CF40(s32);
extern long func_13CDF0_003A7A18(s32);
extern void func_003A9E88(void);
/* Switches to the pending level (D_001D9D04), unless func_003BD870 returns nonzero: stops sound
   and the six sound slots, resets what are probably the fog settings, loads the level's table of
   contents and runs the loading loop until it reports done. */
void func_003A7CB8(void)
{
    s32 i;
    u8 *settings;
    if (func_003BD870()) return;
    func_0038A618(5);
    D_001D4B48=0;
    D_001D545C_003A6C90=D_001D9D04;
    func_11F0A0(0);
    func_13CF80(2,0,0,0,0);
    func_13CA28();
    func_13B620();
    func_003A5830();
    func_003A2028();
    D_001CCFD0_003A7CB8[7]=1;
    for(i=0;i<6;i++) {
        if (D_001A30B0_003A7CB8.slot[i]) {
            func_0013BF00(D_001A30B0_003A7CB8.slot[i]);
            func_0013BED0();
            D_001D9D2C=0;
            D_001A30B0_003A7CB8.slot[i]=0;
        }
    }
    settings=D_00225900_003A7CB8;
    *(s32 *)(settings+0x258)=16;
    *(s32 *)(settings+0x250)=0;
    *(s32 *)(settings+0x254)=0;
    *(s32 *)(settings+0x228)=0;
    *(f32 *)(settings+0x22c)=524288.0f;
    *(f32 *)(settings+0x238)=255.0f;
    *(f32 *)(settings+0x23c)=128.0f;
    D_001D9C44=settings[0x250];
    D_001D9C45=settings[0x254];
    D_001D9C46=settings[0x258];
    D_001D9C48=*(f32 *)(settings+0x228);
    D_001D9C4C=524288.0f;
    D_001D9C50=255.0f;
    D_001D9C54=128.0f;
    func_00392640(0,0,0);
    func_0013D310(D_001D545C_003A6C90,D_002D2100);
    D_001CCFD0_003A7CB8[7]=1;
    do {
        func_11F0A0(0);
        func_12C908(0);
        func_0039C7F0();
        func_0039B1C0();
    } while(!func_0039A5C0());
    func_11F0A0(0);
    func_12C908(0);
    func_0039C7F0();
    func_0039B1C0();
    while(func_13B620()) {}
    func_0013BED0();
    func_0013CF40(0);
    func_13CDF0_003A7A18(0);
    func_13CDF0_003A7A18(0);
    D_001CCFD0_003A7CB8[7]=0;
    func_003A9E88();
}
/* localdecomp:end func_003A7CB8 */

/* localdecomp:start func_003A7EF8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003A7EF8;
typedef union { u128_t q; V_003A7EF8 v; } Q_003A7EF8;
typedef struct { f32 u, v; } UV_003A7EF8;
typedef struct { Q_003A7EF8 v[4]; s32 col[4]; f32 uv[4][2]; long f70, f78, f80, f88; } P_003A7EF8;
typedef struct { s16 i; s16 pad; } I_003A7EF8;
typedef struct { u8 pad[0x140]; f32 x, y; } C_003A7EF8;
typedef struct { u8 pad[0x10]; f32 x, y; } O_003A7EF8;
__asm__(".extern D_001D5B94_003A7EF8, 16");
extern s32 D_001D5B94_003A7EF8;
__asm__(".extern D_001D6EE0, 4");
extern s32 D_001D6EE0;
__asm__(".extern D_001D6EE4, 4");
extern s32 D_001D6EE4;
__asm__(".extern D_001D6EE8, 4");
extern s32 D_001D6EE8;
extern s16 D_0016C5A0[];
extern C_003A7EF8 D_002222C0_003A7EF8;
extern V_003A7EF8 D_00222400_003A7EF8;
extern Q_003A7EF8 D_0022D9C0[];
extern UV_003A7EF8 D_0022DC70[];
extern UV_003A7EF8 D_0022DDC8[];
extern V_003A7EF8 D_003343D0[];
extern V_003A7EF8 D_003348E0[];
extern I_003A7EF8 D_00334680[][4];
extern long func_00389978(s32);
extern void func_003C3278(u8 *, s32, u8 *);
extern s32 func_0038CEB0(void *);
extern void func_0038D408(void *, void *, void *);
extern void func_0038D348(void *, void *, f32);
extern f32 func_0038D248(void *, void *);
extern void func_003D3158(void *, s32, s32);
/* Draw callback for the ship: draws a translucent 38-quad mesh over it with environment-mapped
   texture coordinates, giving a reflective sheen (probably the cockpit glass). When the ship is
   far from the camera the reflection freezes, and it blends back over 50 frames. */
void func_003A7EF8(void *ship) {
    P_003A7EF8 quad;
    V_003A7EF8 matrix[4];
    V_003A7EF8 world_normal;
    V_003A7EF8 reflection;
    V_003A7EF8 view_dir;
    V_003A7EF8 *vertices;
    V_003A7EF8 *normals;
    I_003A7EF8 (*quads)[4];
    s32 vertex_count;
    s32 quad_count;
    s32 color;
    s32 live_reflection;
    s32 i;
    s32 j;
    f32 blend;
    f32 sphere_scale;
    f32 u;
    long texture;

    vertex_count = 43;
    quad_count = 38;
    vertices = D_003343D0;
    normals = D_003348E0;
    quads = D_00334680;
    texture = func_00389978(0x15);
    color = 0x3CA5A281;
    if (D_001D5B94_003A7EF8 == 2) color = 0x28A5A281;
    quad.f80 = 0xFF9000000260UL;
    quad.f78 = texture;
    quad.f88 = 0x8000000044UL;
    quad.f70 = 0;
    quad.col[3] = color;
    quad.col[2] = color;
    quad.col[1] = color;
    quad.col[0] = color;
    func_003C3278(ship, 0, (u8 *)matrix);
    live_reflection = 0;
    if (D_001D5B94_003A7EF8 == 0 || D_001D5B94_003A7EF8 == 2) {
        if (fabs_asm(D_002222C0_003A7EF8.x - ((O_003A7EF8 *)ship)->x) < 16.0f
            && fabs_asm(D_002222C0_003A7EF8.y - ((O_003A7EF8 *)ship)->y) < 16.0f) live_reflection = 1;
    } else {
        live_reflection = 1;
    }
    if (D_001D5B94 == 6 && D_0016C5A0[0] == 2) live_reflection = 0;
    if (live_reflection || D_001D6EE0 == 1) {
        D_001D6EE4 = 1;
        func_0038CEB0(&D_001D6EE8);
        blend = (f32)D_001D6EE8 / 50.0f;
        for (i = 0; i < vertex_count; i++) {
            func_0038D408(&D_0022D9C0[i], &vertices[i], matrix);
            vec_sub_ab(&view_dir, &D_0022D9C0[i], &D_00222400_003A7EF8);
            func_0038D348(&view_dir, &view_dir, 1.0f);
            func_0038D408(&world_normal, &normals[i], matrix);
            func_0038D348(&world_normal, &world_normal, 0.1f);
            /* Reflect the view direction about the normal, then map it to texture coordinates as
               a sphere map. */
            func_0038D200_003A6C90(&reflection, &world_normal, func_0038D248(&world_normal, &view_dir) * 2.0f);
            vec_sub_ab(&reflection, &view_dir, &reflection);
            func_0038D348(&reflection, &reflection, 1.0f);
            reflection.z += 1.0f;
            sphere_scale = sqrt_asm(reflection.z + reflection.z) * 2.0f;
            if (D_001D6EE0 == 1 || D_001D6EE8 == 0) {
                D_0022DC70[i].u = reflection.x / sphere_scale + 0.5f;
                D_0022DC70[i].v = reflection.y / sphere_scale + 0.5f;
            } else {
                u = reflection.x / sphere_scale + 0.5f;
                D_0022DC70[i].u = u + (D_0022DDC8[i].u - u) * blend;
                u = reflection.y / sphere_scale + 0.5f;
                D_0022DC70[i].v = u + (D_0022DDC8[i].v - u) * blend;
            }
        }
        if (D_001D6EE0 == 1) D_001D6EE0 = 2;
    } else {
        if (D_001D6EE4 == 1) {
            D_001D6EE4 = 0;
            for (i = 0; i < vertex_count; i++) {
                D_0022DDC8[i].u = D_0022DC70[i].u;
                D_0022DDC8[i].v = D_0022DC70[i].v;
                func_0038D408(&D_0022D9C0[i], &vertices[i], matrix);
            }
        } else {
            for (i = 0; i < vertex_count; i++) {
                func_0038D408(&D_0022D9C0[i], &vertices[i], matrix);
            }
        }
        D_001D6EE8 = 50;
    }
    for (i = 0; i < quad_count; i++) {
        for (j = 0; j < 4; j++) {
            s32 k = quads[i][j].i;
            quad.v[j].q = D_0022D9C0[k].q;
            quad.uv[j][0] = D_0022DC70[k].u;
            quad.uv[j][1] = D_0022DC70[k].v;
        }
        func_003D3158(&quad, 0, 0);
    }
}
/* localdecomp:end func_003A7EF8 */
