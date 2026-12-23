#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/armor_change.h"

/* localdecomp:start func_L01_00425978 */
extern s32 moby_class_table[];
extern s32 hero_armor_buffer[];
extern s32 D_001D4B60;
extern u8 *D_001A5E80[];
extern u8 player_bolts[];
extern void armor_load(s32);
extern void armor_install(s32);
extern void armor_attach(s32, s32);

/* Changes the hero's armor: loads and installs its textures and mesh, attaches the mesh to the
   hero's class and records the armor number. It also rewrites the top bits of byte 0x7E of the
   moby at D_001A5E80, from the setting at `player_bolts`+0x78 when that is 1 to 3. */
void armor_change(s32 armor)
{
    u8 *moby;
    u8 *state;
    s32 flags;

    armor_load(armor);
    armor_install(armor);
    armor_attach(moby_class_table[0], hero_armor_buffer[0]);
    D_001D4B60 = armor;
    moby = D_001A5E80[0];
    if (moby != 0) {
        state = player_bolts;
        flags = moby[126] & 0x8F;
        moby[126] = flags;
        if ((u32)(*(s32 *)(state + 120) - 1) < 3) {
            moby[126] = flags | ((*(s32 *)(state + 120) << 4) | 0x80);
        }
    }
}
/* localdecomp:end func_L01_00425978 */

/* localdecomp:start func_L01_00425A08 */
extern void armor_attach(s32, s32);
extern s32 moby_class_table[];
typedef int s128_422C60 __attribute__((mode(TI)));

extern u8 inferno_hero_class_slot[];
extern s32 D_L01_00200670[];
extern s128_422C60 moby_class_slot_texture_indices[];
extern s32 hero_armor_buffer[];
extern void fill_words(void *, s32, s32);

/* Switches the hero's look for Inferno Mode. When on, gives the hero class (slot 0) the packet
   table, packet counts and colors of class 0x1F3A; when off, attaches the armor mesh again. */
void hero_mesh_swap(s32 on) {
    u8 class_slot;

    if (on) {
        class_slot = inferno_hero_class_slot[0];
        *(s32 *)((u8 * *)&moby_class_table)[0] = *(s32 *)((u8 * *)&moby_class_table)[class_slot];
        ((u8 * *)&moby_class_table)[0][4] = ((u8 * *)&moby_class_table)[class_slot][4];
        ((u8 * *)&moby_class_table)[0][5] = ((u8 * *)&moby_class_table)[class_slot][5];
        ((u8 * *)&moby_class_table)[0][6] = ((u8 * *)&moby_class_table)[class_slot][6];
        ((u8 * *)&moby_class_table)[0][7] = ((u8 * *)&moby_class_table)[class_slot][7];
        *(s32 *)(((u8 * *)&moby_class_table)[0] + 32) = *(s32 *)(((u8 * *)&moby_class_table)[class_slot] + 32);
        D_L01_00200670[0] = D_L01_00200670[class_slot];
        moby_class_slot_texture_indices[0] = moby_class_slot_texture_indices[class_slot];
    } else {
        ((void (*)(u8 *, s32))armor_attach)(((u8 * *)&moby_class_table)[0], hero_armor_buffer[0]);
        D_L01_00200670[0] = 0xFFFC0000;
        fill_words(moby_class_slot_texture_indices, -1, 16);
    }
    ((u8 * *)&moby_class_table)[0][9] = ((u8 * *)&moby_class_table)[0][8];
}
/* localdecomp:end func_L01_00425A08 */

/* localdecomp:start func_L01_00425B18 */
#include "vu0.h"
typedef unsigned int U64_00425B18 __attribute__((mode(DI)));
typedef struct { s32 sector; s32 size; } ArmorWadEntry;
typedef struct {
    u8 pad0[0x1EB4];
    s32 base;
    u8 pad1EB8[0x1FB8 - 0x1EB8];
    ArmorWadEntry armor[80];
} ArmorWadToc;
typedef struct { u8 pad0[0x60]; } __attribute__((aligned(16))) LoadImage_00425B18;
extern U64_00425B18 wrench_current_look_00425B18[] __attribute__((section(".sdata")));
extern void *wrench_model_buffer[];
extern ArmorWadToc disc_toc;
extern s32 gs_buffer_addresses[];
extern void packet_wait_flags(s32);
extern void disc_read_update(s32);
extern void disc_read(void *, s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s16, s16, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern void sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);

/* Loads the wrench: reads armor-WAD entry 31, sends its texture and palette to GS memory, builds
   the texture register value kept at `wrench_texture_register`, then reads entry 30 (the mesh) into the same
   buffer. */
void wrench_load(void) {
    LoadImage_00425B18 load_image;
    u8 *buffer;
    u8 *clut;
    s32 *tex;
    s32 buffer_width;
    s32 log2_width;
    U64_00425B18 value, term, term2;

    packet_wait_flags(1);
    buffer = wrench_model_buffer[0];
    disc_read_update(1);
    clut = buffer + 0x30;
    tex = (s32 *)(buffer + 0x10);
    disc_read(buffer, disc_toc.armor[31].sector + disc_toc.base, disc_toc.armor[31].size);
    sceGsSetDefLoadImage(&load_image, gs_buffer_addresses[5] >> 8, 1, 0, 0, 0, 16, 16);
    flush_cache_syscall(0);
    sceGsExecLoadImage(&load_image, clut);
    WaitGsPathsIdle(0, 0);
    buffer_width = tex[2] >> 6;
    if (buffer_width <= 0) {
        buffer_width = 1;
    }
    log2_width = 30 - plzcw_asm(tex[2]);
    sceGsSetDefLoadImage(&load_image, gs_buffer_addresses[10] >> 8, buffer_width, 0x1B, 0, 0, ((s16 *)tex)[4], ((s16 *)tex)[6]);
    flush_cache_syscall(0);
    sceGsExecLoadImage(&load_image, buffer + 0x430);
    WaitGsPathsIdle(0, 0);
    term2 = (long)(gs_buffer_addresses[10] >> 8);
    term2 |= (U64_00425B18)buffer_width << 14;
    term = (U64_00425B18)log2_width << 26;
    term |= 0x1B00000;
    term2 |= term;
    term2 |= (U64_00425B18)log2_width << 30;
    value = (U64_00425B18)(gs_buffer_addresses[5] >> 8) << 37;
    value |= 0x400000000ULL;
    wrench_current_look_00425B18[1] = (term2 | value) | 0x8000000000000000ULL;
    disc_read(buffer, disc_toc.armor[30].sector + disc_toc.base, disc_toc.armor[30].size);
}
/* localdecomp:end func_L01_00425B18 */

/* localdecomp:start func_L01_00425CD0 */
typedef unsigned int U64_00425CD0 __attribute__((mode(DI)));
typedef struct {
    U64_00425CD0 data;
    U64_00425CD0 tag1;
    U64_00425CD0 tag2;
} WrenchTexturePacket;
extern U64_00425CD0 wrench_texture_register;
extern u32 wrench_current_look;
extern void *wrench_model_buffer[];
extern WrenchTexturePacket class_texture_gs_regs[];
extern U64_00425CD0 wrench_texture_remap __attribute__((sda));
__asm__(".extern D_L01_001D6D20, 8");

/* Records value (probably which of the wrench's looks is wanted) in `wrench_current_look`, rebuilds the
   first texture entry from the wrench's texture register value and relocates the wrench mesh
   against it. */
void wrench_mesh_relocate(unsigned int wrench_look)
{
    extern void armor_relocate(void *, int, void *);
    wrench_current_look = wrench_look;
    class_texture_gs_regs[0].data = wrench_texture_register;
    class_texture_gs_regs[0].tag1 = 0x0000FFA0000000E0ULL;
    class_texture_gs_regs[0].tag2 = 0x0040000400004000ULL;
    armor_relocate(wrench_model_buffer[0], 0, &wrench_texture_remap);
}
/* localdecomp:end func_L01_00425CD0 */

LINKER_REMNANT("asm/levels", func_L01_00425D40);
