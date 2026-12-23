#include "common.h"

/* localdecomp:start func_L01_00425978 */
extern s32 D_L01_001FD180[];
extern s32 D_L01_001EA9B8[];
extern s32 D_001D4B60;
extern u8 *D_001A5E80[];
extern u8 D_00142660[];
extern void func_00398808(s32);
extern void func_00398A88(s32);
extern void func_00399A08(s32, s32);

/* Changes the hero's armor: loads and installs its textures and mesh, attaches the mesh to the
   hero's class and records the armor number. It also rewrites the top bits of byte 0x7E of the
   moby at D_001A5E80, from the setting at D_00142660+0x78 when that is 1 to 3. */
void func_L01_00425978(s32 armor)
{
    u8 *moby;
    u8 *state;
    s32 flags;

    func_00398808(armor);
    func_00398A88(armor);
    func_00399A08(D_L01_001FD180[0], D_L01_001EA9B8[0]);
    D_001D4B60 = armor;
    moby = D_001A5E80[0];
    if (moby != 0) {
        state = D_00142660;
        flags = moby[126] & 0x8F;
        moby[126] = flags;
        if ((u32)(*(s32 *)(state + 120) - 1) < 3) {
            moby[126] = flags | ((*(s32 *)(state + 120) << 4) | 0x80);
        }
    }
}
/* localdecomp:end func_L01_00425978 */

/* localdecomp:start func_L01_00425A08 */
extern void func_00399A08(s32, s32);
extern s32 D_L01_001FD180[];
typedef int s128_422C60 __attribute__((mode(TI)));

extern u8 D_L01_001FFB0A[];
extern s32 D_L01_00200670[];
extern s128_422C60 D_L01_00200DF0[];
extern s32 D_L01_001EA9B8[];
extern void func_0038CB78(void *, s32, s32);

/* Switches the hero's look for Inferno Mode. When on, gives the hero class (slot 0) the packet
   table, packet counts and colors of class 0x1F3A; when off, attaches the armor mesh again. */
void func_L01_00425A08(s32 on) {
    u8 class_slot;

    if (on) {
        class_slot = D_L01_001FFB0A[0];
        *(s32 *)((u8 * *)&D_L01_001FD180)[0] = *(s32 *)((u8 * *)&D_L01_001FD180)[class_slot];
        ((u8 * *)&D_L01_001FD180)[0][4] = ((u8 * *)&D_L01_001FD180)[class_slot][4];
        ((u8 * *)&D_L01_001FD180)[0][5] = ((u8 * *)&D_L01_001FD180)[class_slot][5];
        ((u8 * *)&D_L01_001FD180)[0][6] = ((u8 * *)&D_L01_001FD180)[class_slot][6];
        ((u8 * *)&D_L01_001FD180)[0][7] = ((u8 * *)&D_L01_001FD180)[class_slot][7];
        *(s32 *)(((u8 * *)&D_L01_001FD180)[0] + 32) = *(s32 *)(((u8 * *)&D_L01_001FD180)[class_slot] + 32);
        D_L01_00200670[0] = D_L01_00200670[class_slot];
        D_L01_00200DF0[0] = D_L01_00200DF0[class_slot];
    } else {
        ((void (*)(u8 *, s32))func_00399A08)(((u8 * *)&D_L01_001FD180)[0], D_L01_001EA9B8[0]);
        D_L01_00200670[0] = 0xFFFC0000;
        func_0038CB78(D_L01_00200DF0, -1, 16);
    }
    ((u8 * *)&D_L01_001FD180)[0][9] = ((u8 * *)&D_L01_001FD180)[0][8];
}
/* localdecomp:end func_L01_00425A08 */

/* localdecomp:start func_L01_00425B18 */
#include "vu0.h"
typedef unsigned int U64_00425B18 __attribute__((mode(DI)));
typedef struct { s32 sector; s32 size; } WadPair_00425B18;
typedef struct {
    u8 pad0[0x1EB4];
    s32 base;
    u8 pad1EB8[0x1FB8 - 0x1EB8];
    WadPair_00425B18 armor[80];
} Wad_00425B18;
typedef struct { u8 pad0[0x60]; } __attribute__((aligned(16))) LoadImage_00425B18;
extern U64_00425B18 D_001D4B90_00425B18[] __attribute__((section(".sdata")));
extern void *D_L01_001EA9B4[];
extern Wad_00425B18 D_00160C40;
extern s32 D_001A1ED0[];
extern void func_003A92F0(s32);
extern void func_003A2750(s32);
extern void func_003A26F0(void *, s32, s32);
extern void func_0012C9A0(void *, s16, s16, s16, s32, s32, s16, s16);
extern void func_0011F0A0(s32);
extern void func_0012CCC8(void *, void *);
extern s32 func_0012A9F0(s32, s32);

/* Loads the wrench: reads armor-WAD entry 31, sends its texture and palette to GS memory, builds
   the texture register value kept at D_001D4B98, then reads entry 30 (the mesh) into the same
   buffer. */
void func_L01_00425B18(void) {
    LoadImage_00425B18 load_image;
    u8 *buffer;
    u8 *clut;
    s32 *tex;
    s32 buffer_width;
    s32 log2_width;
    U64_00425B18 value, term, term2;

    func_003A92F0(1);
    buffer = D_L01_001EA9B4[0];
    func_003A2750(1);
    clut = buffer + 0x30;
    tex = (s32 *)(buffer + 0x10);
    func_003A26F0(buffer, D_00160C40.armor[31].sector + D_00160C40.base, D_00160C40.armor[31].size);
    func_0012C9A0(&load_image, D_001A1ED0[5] >> 8, 1, 0, 0, 0, 16, 16);
    func_0011F0A0(0);
    func_0012CCC8(&load_image, clut);
    func_0012A9F0(0, 0);
    buffer_width = tex[2] >> 6;
    if (buffer_width <= 0) {
        buffer_width = 1;
    }
    log2_width = 30 - plzcw_asm(tex[2]);
    func_0012C9A0(&load_image, D_001A1ED0[10] >> 8, buffer_width, 0x1B, 0, 0, ((s16 *)tex)[4], ((s16 *)tex)[6]);
    func_0011F0A0(0);
    func_0012CCC8(&load_image, buffer + 0x430);
    func_0012A9F0(0, 0);
    term2 = (long)(D_001A1ED0[10] >> 8);
    term2 |= (U64_00425B18)buffer_width << 14;
    term = (U64_00425B18)log2_width << 26;
    term |= 0x1B00000;
    term2 |= term;
    term2 |= (U64_00425B18)log2_width << 30;
    value = (U64_00425B18)(D_001A1ED0[5] >> 8) << 37;
    value |= 0x400000000ULL;
    D_001D4B90_00425B18[1] = (term2 | value) | 0x8000000000000000ULL;
    func_003A26F0(buffer, D_00160C40.armor[30].sector + D_00160C40.base, D_00160C40.armor[30].size);
}
/* localdecomp:end func_L01_00425B18 */

/* localdecomp:start func_L01_00425CD0 */
typedef unsigned int U64_00425CD0 __attribute__((mode(DI)));
typedef struct {
    U64_00425CD0 data;
    U64_00425CD0 tag1;
    U64_00425CD0 tag2;
} Packet_00425CD0;
extern U64_00425CD0 D_001D4B98;
extern u32 D_001D4B90;
extern void *D_L01_001EA9B4[];
extern Packet_00425CD0 D_L01_001F3DC0[];
extern U64_00425CD0 D_L01_001D6D20 __attribute__((sda));
__asm__(".extern D_L01_001D6D20, 8");

/* Records value (probably which of the wrench's looks is wanted) in D_001D4B90, rebuilds the
   first texture entry from the wrench's texture register value and relocates the wrench mesh
   against it. */
void func_L01_00425CD0(unsigned int wrench_look)
{
    extern void func_00399928(void *, int, void *);
    D_001D4B90 = wrench_look;
    D_L01_001F3DC0[0].data = D_001D4B98;
    D_L01_001F3DC0[0].tag1 = 0x0000FFA0000000E0ULL;
    D_L01_001F3DC0[0].tag2 = 0x0040000400004000ULL;
    func_00399928(D_L01_001EA9B4[0], 0, &D_L01_001D6D20);
}
/* localdecomp:end func_L01_00425CD0 */

LINKER_REMNANT("asm/levels", func_L01_00425D40);
