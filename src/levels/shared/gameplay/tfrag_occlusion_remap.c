#include "common.h"

typedef struct {
    s32 sector;
    s32 size;
} Entry_0042B068;
typedef struct {
    u8 pad0[0x79A4];
    s32 base;
    u8 pad79A8[0x28];
    Entry_0042B068 entries[1];
} Table_0042B068;

/* localdecomp:start func_L01_0042AE30 */
typedef struct {
    u8 pad0[0x3A];
    s16 h3A;
    u8 pad3C[4];
} S_42AE30e;
typedef struct {
    s32 cur;
    u8 pad4[8];
    s32 count;
    u8 pad10[4];
    u16 *p14;
    u8 pad18[4];
    s32 w1C;
    u8 entries[1][16];
} Struct_001F3FC0;
extern Struct_001F3FC0 D_L01_001F3F40;
extern u8 *D_L01_001E0E90;
extern s32 D_L01_001E0E94;

/* Sets each terrain fragment's occlusion index: translates it through the occlusion state's
   table, or, when the state's flag at +0x1C is clear, sets every fragment to 0x7F80 (probably
   always visible). */
void func_L01_0042AE30(void) {
    s32 count;
    s32 i;
    S_42AE30e *tfrag;
    s16 *index;

    if (D_L01_001F3F40.w1C == 0) {
        count = D_L01_001E0E94;
        if (count > 0) {
            index = (s16 *)(D_L01_001E0E90 + 0x3A);
            do {
                *index = 0x7F80;
                index += 0x20;
            } while (--count);
        }
    } else {
        count = D_L01_001E0E94;
        tfrag = (S_42AE30e *)D_L01_001E0E90;
        for (i = 0; i < count; i++) {
            tfrag->h3A = D_L01_001F3F40.p14[tfrag->h3A];
            tfrag++;
        }
    }
}
/* localdecomp:end func_L01_0042AE30 */

/* localdecomp:start func_L01_0042AEC0 */
extern s32 func_L01_0040F5B8(s32, void *, void *);

/* Returns which level chunk a position is in: the number of the last chunk plane it passes,
   counting from 1, or 0 when it passes none. */
s32 func_L01_0042AEC0(s32 position)
{
    s32 i;

    for (i = D_L01_001F3F40.count - 1; i >= 0; i--) {
        if (func_L01_0040F5B8(position, D_L01_001F3F40.entries[i], D_L01_001F3F40.entries[i + 2])) {
            return i + 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0042AEC0 */

/* localdecomp:start func_L01_0042AF50 */
extern unsigned char *D_L01_001E0ED4;
extern unsigned char *D_L01_001E0ED8;
extern unsigned char *D_L01_001E0DC8;
extern unsigned char *D_L01_001E0DCC;
extern unsigned char *D_L01_001E001C;
extern unsigned char *D_L01_001E0020;

/* from rac2-decomp's func_L00_00303418, renamed */
/* Hides the ties, shrubs and mobys that are outside the given chunk and unhides those inside it,
   by setting or clearing a flag on each. */
void func_L01_0042AF50(int chunk)
{
    unsigned char *entry;
    for (entry = D_L01_001E0ED4; entry != D_L01_001E0ED8; entry += 0x20) {
        if (func_L01_0042AEC0((s32)entry) != chunk)
            entry[0x1E] |= 4;
        else
            entry[0x1E] &= 0xFB;
    }
    for (entry = D_L01_001E0DC8; entry != D_L01_001E0DCC; entry += 0x20) {
        if (func_L01_0042AEC0((s32)entry) != chunk)
            entry[0x16] |= 1;
        else
            entry[0x16] &= 0xFE;
    }
    for (entry = D_L01_001E001C; entry != D_L01_001E0020; entry += 0x100) {
        if (*(s16 *)(entry + 0xAA) != 0) {
            if (func_L01_0042AEC0((s32)(entry + 0x10)) != chunk)
                *(u16 *)(entry + 0x34) |= 0x80;
            else
                *(u16 *)(entry + 0x34) &= 0xFF7F;
        }
    }
}
/* localdecomp:end func_L01_0042AF50 */

/* localdecomp:start func_L01_0042B068 */
extern Table_0042B068 D_00160C40;
extern f32 D_L01_001DF950;
extern s32 D_L01_001E1060[];
extern s32 D_L01_001E1068;
extern s32 D_L01_001E1074;

extern void func_L01_004AB188(s32, s32, s32, s32, s32);
extern void func_003A5430(void);
extern void func_003A1C28(void);
extern void func_0038A238(s32);
extern void func_003A92F0(s32);
extern void func_L01_00425198(void);
extern void func_003A26F0(s32 *, s32, s32);
extern void func_11F0A0(s32);
extern void func_003A0760(s32 *, s32);
extern void func_00399E80(s32, s32);
extern void func_L01_00427E58(s32);
extern void func_003D0180(void *);
extern void func_003D9DA8(void);
extern void func_L01_0042AE30(void);
extern void func_L01_0045E798(s32);
extern void func_L01_0042AF50(s32);
extern void func_003A1930(s32, s32, s32);
extern s32 func_003A0EA8(s32);
extern void func_L01_0045F328(s32);

/* Switches to another level chunk unless it is already current: fades out, reads the chunk from
   disc, unpacks its terrain and collision, rebuilds the terrain and occlusion state and updates
   which objects are hidden. */
void func_L01_0042B068(s32 chunk, s32 argument)
{
    s32 *chunk_state;
    s32 *chunk_data, *terrain_data, *collision_data;
    s32 i;

    if (D_L01_001F3F40.cur == chunk) {
        return;
    }
    func_L01_004AB188(0, 0, 0, 0, 0);
    func_003A5430();
    func_003A1C28();
    if (D_L01_001DF950 >= 0.75f) {
        func_0038A238(2);
    } else {
        func_003A92F0(1);
    }
    D_L01_001F3F40.cur = chunk;
    chunk_state = (s32 *)&D_L01_001F3F40;
    chunk_data = (s32 *)D_L01_001E1060[0];
    D_L01_001E1068 = D_L01_001E1060[D_L01_001E1074];
    func_L01_00425198();
    func_003A26F0(chunk_data, D_00160C40.entries[chunk].sector + D_00160C40.base, D_00160C40.entries[chunk].size);
    terrain_data = (s32 *)((u8 *)chunk_data + chunk_data[0]);
    collision_data = (s32 *)((u8 *)chunk_data + chunk_data[1]);
    func_11F0A0(0);
    func_003A0760(terrain_data, chunk_state[2]);
    func_003A0760(collision_data, chunk_state[1]);
    func_11F0A0(0);
    func_00399E80(chunk_state[2], chunk_state[4]);
    func_L01_00427E58(chunk_state[1]);
    {
        s32 count = D_L01_001E0E94;
        if (count > 0) {
            u16 *p = (u16 *)(D_L01_001E0E90 + 0x36);
            do {
                *p = 0xffff;
                p += 32;
            } while (--count);
        }
    }
    i = 0;
    while (i < D_L01_001E0E94) {
        u16 *p = (u16 *)0x70003000;
        s32 n = 0;
        while (n < 1023 && i < D_L01_001E0E94) {
            *p++ = i;
            n++;
            i++;
        }
        *p = 0xffff;
        func_003D0180((void *)0x70003000);
    }
    func_003D9DA8();
    func_L01_0042AE30();
    func_L01_0045E798(chunk);
    func_L01_0042AF50(chunk);
    func_003A1930(argument, 1, 1024);
    if (func_003A0EA8(2)) {
        func_L01_0045F328(0);
    }
}
/* localdecomp:end func_L01_0042B068 */
