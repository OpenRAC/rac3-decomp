#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/gadget_install.h"

/* localdecomp:start func_L01_0042CE68 */
typedef struct { s32 sector; s32 count; } GadgetSectorRange;
/* The gadget WAD's table in the table of contents: 48 entries of 20 bytes */
typedef struct {
    s32 id;                /* the gadget's class */
    GadgetSectorRange file;   /* 0x4: its file, sectors from the WAD's first */
    GadgetSectorRange sounds; /* 0xC: its sound bank */
} GadgetTocEntry;
typedef struct {
    u8 pad0[0x4590];
    GadgetTocEntry gadgets[48];
} GadgetTocView;
/* A gadget's file: where its class and its textures are (offsets in bytes from the WAD's first
   sector), each a WAD */
typedef struct {
    s32 class_offset;
    s32 class_size;
    s32 texture_offset;
    s32 texture_size;
} GadgetFileHeader;
typedef struct {
    s32 slot;              /* 0x0 */
    u8 pad4[0xA - 0x4];
    u16 palette;           /* 0xA */
    u8 padC[0x10 - 0xC];
    s16 texture;           /* 0x10 */
    s16 class_slot;        /* 0x12 */
} GadgetState_0042CE68;
typedef struct { u8 pad0[0x60]; } __attribute__((aligned(16))) LoadImage_0042CE68;
/* A sound table entry of a moby class: +0x1C the bank (0 the level's, 4 a gun's own) */
typedef struct {
    u8 pad0[0x1C];
    s32 bank;
} MobyClassSound;
typedef struct {
    u8 pad0[0xD];
    u8 sound_count;              /* 0xD */
    u8 padE[0x28 - 0xE];
    MobyClassSound *sounds; /* 0x28 */
} MobyClassSoundView;
extern GadgetTocView disc_toc_0042CE68;
extern GadgetState_0042CE68 gadget_buffer_area_0042CE68;
extern s32 gadget_class_buffer[];
extern s32 gadget_texture_width[];
extern u8 gadget_texture_clut[];
extern u8 gadget_texture_pixels[];
extern s32 gs_buffer_addresses[];
extern s32 moby_class_slot_count;
extern u8 moby_class_slots_l01[];
extern MobyClassSoundView *moby_class_table[];
extern s32 D_L01_00200670[];
extern void flush_cache_syscall(s32);
extern void wad_decompress(u8 *, s32 *);
/* s32, as the core's: the result it leaves in $v0 changes how sched2 orders the next call's set-up */
extern s32 sceGsSetDefLoadImage(void *, s16, s16, s16, s16, s16, s16, s16);
extern void sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
extern void moby_class_register(s32 *, void *, void *, s32);

/* gadget_install: sends a gadget's texture to its GS slot, unpacks its class into the class
   buffer and registers it with that texture as its texture 0. */
void gadget_install(s32 class, s32 row, u8 *file) {
    /* the load-image packet, then the class's texture map (its texture 0 is the gadget's) */
    union {
        LoadImage_0042CE68 li;
        u8 textures[0x60];
    } stack;
    u8 *texture_data;
    u8 *class_data;
    s32 saved;
    MobyClassSoundView *moby_class;
    s32 i;
    s32 width;
    u8 *pixels;

    if (((GadgetFileHeader *)file)->texture_size != 0) {
        texture_data = file + ((GadgetFileHeader *)file)->texture_offset;
        texture_data -= disc_toc_0042CE68.gadgets[row].file.sector << 11;
        flush_cache_syscall(0);
        wad_decompress(texture_data, gadget_class_buffer);
        flush_cache_syscall(0);
        if (gadget_class_buffer[0] == 1) {
            sceGsSetDefLoadImage(&stack.li, gadget_buffer_area_0042CE68.palette + (gs_buffer_addresses[8] >> 8), 1, 0, 0, 0, 16, 16);
            flush_cache_syscall(0);
            sceGsExecLoadImage(&stack.li, gadget_texture_clut);
            WaitGsPathsIdle(0, 0);
            width = gadget_texture_width[0];
            pixels = gadget_texture_pixels;
            sceGsSetDefLoadImage(&stack.li, (gs_buffer_addresses[13] + gadget_buffer_area_0042CE68.slot * 4) >> 8,
                (width >> 6) > 0 ? (width >> 6) : 1, 0x1B, 0, 0, width, width);
            flush_cache_syscall(0);
            sceGsExecLoadImage(&stack.li, pixels);
            WaitGsPathsIdle(0, 0);
        }
    }
    class_data = file + ((GadgetFileHeader *)file)->class_offset;
    class_data -= disc_toc_0042CE68.gadgets[row].file.sector << 11;
    flush_cache_syscall(0);
    wad_decompress(class_data, gadget_class_buffer);
    flush_cache_syscall(0);
    stack.textures[0] = gadget_buffer_area_0042CE68.texture;
    saved = moby_class_slot_count;
    moby_class_slot_count = gadget_buffer_area_0042CE68.class_slot;
    moby_class_register(gadget_class_buffer, (u8 *)&gadget_buffer_area_0042CE68 - gadget_buffer_area_0042CE68.texture * 16, stack.textures, class);
    D_L01_00200670[gadget_buffer_area_0042CE68.class_slot] = 0xFFF00000;
    moby_class = moby_class_table[moby_class_slots_l01[class]];
    moby_class_slot_count = saved;
    for (i = 0; i < moby_class->sound_count; i++) {
        moby_class->sounds[i].bank = 4;
    }
}
/* localdecomp:end func_L01_0042CE68 */

/* localdecomp:start func_L01_0042D110 */
typedef struct {
    s32 id;              /* the gadget's class */
    u8 pad4[0x10 - 0x4];
    s32 sound_bank;      /* 0x10 */
} Gadget_0042D110;
typedef struct {
    u8 pad0[0x4590];
    Gadget_0042D110 gadgets[48];
} Gadgets_0042D110;
typedef struct {
    u8 pad0[0x14];
    s16 current;         /* 0x14: row of the gadget out */
    s16 slot;            /* 0x16: its buffer */
    u8 pad18[0x30 - 0x18];
    s32 sound;           /* 0x30 */
    s32 slots[3];        /* 0x34: the row in each buffer */
    u8 buffers[3][0xC800]; /* 0x40 */
} GadgetBufferArea;
typedef struct {
    u8 pad0[0x1C];
    s32 x1C;
} Effect_0042D110;
typedef struct {
    u8 pad0[0x20];
    s32 sound;           /* 0x20 */
    u8 pad24[0x44 - 0x24];
    Effect_0042D110 *effect; /* 0x44 */
    u8 pad48[0x80 - 0x48];
} SoundSlot;
extern Gadgets_0042D110 disc_toc_0042D110;
extern GadgetBufferArea gadget_buffer_area;
typedef struct {
    SoundSlot slots[53];
} SoundSlotTable;
extern SoundSlotTable sound_slots_base;
__asm__(".extern D_L01_001D6DF0, 8");
extern s32 gadget_unloaded_sound_def[2];
extern u8 *dma_packet_buffers_veldin[];
extern s32 dma_packet_buffer_size_veldin; /* a plain small scalar: Ps2EeAs expands its load in place, as retail */
extern u8 *gadget_sound_bank_iop_base;
extern void packet_wait_flags(s32);
extern void func_L01_0042CD88(s32, s32);
extern void func_L01_004369B8(u8 *, u8 *, s32);
extern void snd_queue_command_06(s32);
extern s32 snd_Pump(void);
extern s32 func_0013BD58(u8 *);
extern void snd_queue_command_08(void);
extern void gadget_install(s32, s32, u8 *);

/* gadget_select: makes the gadget of a class the one out: finds its buffer or loads it into
   buffer 0, re-points the effects that used the old one and installs it. */
void gadget_select(s32 class) {
    s32 row;
    s32 slot;
    s32 i;
    u8 *buffer;
    u8 *copy;
    SoundSlot *s;

    for (row = 0; row < 48; row++) {
        if (disc_toc_0042D110.gadgets[row].id == class) {
            break;
        }
    }
    if (row == 48 || row == gadget_buffer_area.current) {
        return;
    }
    gadget_buffer_area.current = row;
    for (slot = 0; slot < 3; slot++) {
        if (gadget_buffer_area.slots[slot] == row) {
            break;
        }
    }
    packet_wait_flags(1);
    if (slot == 3) {
        slot = 0;
        func_L01_0042CD88(class, 0);
    }
    gadget_buffer_area.slot = slot;
    buffer = gadget_buffer_area.buffers[slot];
    if ((s32)buffer <= 0xFFFFF) {
        copy = dma_packet_buffers_veldin[0] + dma_packet_buffer_size_veldin - 0xC800;
        func_L01_004369B8(copy, buffer, 0xC80);
        buffer = copy;
    }
    for (i = 0; i < 52; i++) {
        s = &sound_slots_base.slots[i];
        if (s[1].effect != 0 && s[1].effect->x1C == 4) {
            s[1].effect = (Effect_0042D110 *)gadget_unloaded_sound_def;
        }
    }
    if (gadget_buffer_area.sound != 0) {
        snd_queue_command_06(gadget_buffer_area.sound);
        while (snd_Pump() != 0) {
        }
    }
    if (disc_toc_0042D110.gadgets[row].sound_bank != 0) {
        gadget_buffer_area.sound = sound_slots_base.slots[1].sound = func_0013BD58(gadget_sound_bank_iop_base + slot * 0xC800);
    } else {
        gadget_buffer_area.sound = 0;
    }
    snd_queue_command_08();
    gadget_install(class, row, buffer);
}
/* localdecomp:end func_L01_0042D110 */

/* localdecomp:start func_L01_0042D330 */
typedef struct {
    s32 id;
    u8 pad[16];
} E_42A520;

typedef struct {
    u8 pad[17808];
    E_42A520 e[48];
} T_160C40;

extern T_160C40 disc_toc;
extern s16 D_0016C6A4[];
extern void gadget_read(s32, s32, s32, s32);

/* Finds the gadget of a class, makes it the current gadget and reads only its file into buffer,
   as for the vendor's preview. Does nothing when no gadget has that class. */
void func_L01_0042D330(s32 class_id, s32 buffer) {
    s32 i;
    for (i = 0; i < 48; i++) {
        if (disc_toc.e[i].id == class_id) {
            break;
        }
    }
    if (i != 48) {
        D_0016C6A4[0] = i;
        gadget_read(i, -1, buffer, 1);
    }
}
/* localdecomp:end func_L01_0042D330 */

LINKER_REMNANT("asm/levels", func_L01_0042D3A0);

/* localdecomp:start func_L01_0042D3A8 */
#include "vu0.h"
typedef struct {
    s32 count;
    s32 ids[8];
    s32 starts[8];
    s32 slots[8];
    s32 addresses[8];
    s32 flags[8];
} TempMobyClassStack;
typedef struct {
    s32 unused[2];
    s32 width;
    s32 height;
    s32 unused10[3];
    s32 format;
    u8 clut[0x400];
    u8 data[1];
} ClassTextureFile;
typedef struct {
    u32 unused;
    s16 width;
    s16 height;
    s16 format;
    s16 base;
    s16 palette;
    s16 unusedE;
} ClassTextureRecord;
typedef struct {
    u8 pad[0x20];
    s32 f20;
} Image_0042D3A8;
extern Image_0042D3A8 gs_buffer_addresses_0042D3A8;
extern s32 sceGsExecLoadImage_0042D3A8(void *, void *);
extern TempMobyClassStack temp_moby_class_stack_0042D3A8;
extern s32 moby_class_slot_count;
extern s32 moby_texture_count_l01;
extern s32 vram_alloc_base;
extern s32 vram_alloc_ptr;
extern unsigned long D_001D4BA8;
__asm__(".extern D_L01_001E0000, 16");
__asm__(".extern D_L01_001E000C, 16");
__asm__(".extern D_001D4BB4, 16");
__asm__(".extern D_001D4BB0, 16");
__asm__(".extern D_001D4BA8, 16");
extern unsigned long class_texture_gs_regs[];
extern u8 D_L01_001D6D10_sda[4];
__asm__(".extern D_L01_001D6D10_sda, 4");
extern u32 moby_texture_addresses_l01[];

/* Loads an extra moby class on top of the level's own, unless it is already loaded or 8 are in
   place: saves the state needed to undo it, uploads its textures when given and registers it.
   Class 10 uses a ready-made texture entry instead. */
void temp_moby_class_load(s32 class_id, s32 *class_data, s32 *textures) {
    u8 head[16] __attribute__((aligned(16)));
    ClassTextureRecord rows[15];
    u8 packet[96];
    s32 *offsets;
    ClassTextureFile *tex;
    ClassTextureRecord *row;
    s32 i, count, slotBytes;

    if (moby_class_slots_l01[class_id] != 255) {
        return;
    }
    if (temp_moby_class_stack_0042D3A8.count >= 8) {
        return;
    }
    packet_wait_flags(1);
    qzero(head);
    temp_moby_class_stack_0042D3A8.ids[temp_moby_class_stack_0042D3A8.count] = class_id;
    temp_moby_class_stack_0042D3A8.starts[temp_moby_class_stack_0042D3A8.count] = moby_class_slot_count;
    temp_moby_class_stack_0042D3A8.slots[temp_moby_class_stack_0042D3A8.count] = moby_texture_count_l01;
    temp_moby_class_stack_0042D3A8.addresses[temp_moby_class_stack_0042D3A8.count] = vram_alloc_base;
    temp_moby_class_stack_0042D3A8.flags[temp_moby_class_stack_0042D3A8.count] = 0;
    temp_moby_class_stack_0042D3A8.count++;
    if ((class_id ^ 10) == 0) {
        class_texture_gs_regs[0] = D_001D4BA8;
        class_texture_gs_regs[1] = 0xFFA0000000E0UL;
        class_texture_gs_regs[2] = 0x40000400004000UL;
        moby_class_register(class_data, 0, D_L01_001D6D10_sda, class_id);
        D_L01_00200670[moby_class_slot_count - 1] = 0xFFFC0000;
        return;
    }
    slotBytes = moby_texture_count_l01 * 16;
    if (textures) {
        offsets = textures;
        count = *offsets++;
        for (i = 0; i < count; i++, offsets++) {
            s32 amount;
            row = &rows[i];
            tex = (ClassTextureFile *)((u8 *)textures + *offsets);
            head[i] = moby_texture_count_l01;
            moby_texture_addresses_l01[moby_texture_count_l01] = (u32)tex->data;
            moby_texture_addresses_l01[moby_texture_count_l01] += (30 - plzcw_asm(tex->width)) << 28;
            if (moby_texture_count_l01 < 256) {
                moby_texture_count_l01++;
            }
            row->width = tex->width;
            row->height = tex->height;
            row->format = tex->format;
            if (row->format >= 4) {
                row->format = 3;
            }
            sceGsSetDefLoadImage(packet, vram_alloc_base >> 8, 1, 0, 0, 0, 16, 16);
            flush_cache_syscall(0);
            sceGsExecLoadImage_0042D3A8(packet, tex->clut);
            WaitGsPathsIdle(0, 0);
            row->base = (vram_alloc_base - gs_buffer_addresses_0042D3A8.f20) >> 8;
            vram_alloc_base += 0x400;
            if (tex->format >= 3) {
                sceGsSetDefLoadImage(packet, vram_alloc_base >> 8, 1, 19, 0, 0, tex->width >> 2, tex->height >> 2);
                flush_cache_syscall(0);
                sceGsExecLoadImage_0042D3A8(packet, tex->data + ((tex->width * tex->height * 5) >> 2));
                WaitGsPathsIdle(0, 0);
                row->palette = (vram_alloc_base - gs_buffer_addresses_0042D3A8.f20) >> 8;
                row->unusedE = 0;
                amount = (tex->width * tex->height) >> 4;
                if (amount < 256) {
                    amount = 256;
                }
                vram_alloc_base += amount;
            }
        }
        vram_alloc_ptr = vram_alloc_base;
    }
    moby_class_register(class_data, (u8 *)rows - slotBytes, head, class_id);
}
/* localdecomp:end func_L01_0042D3A8 */

/* localdecomp:start func_L01_0042D798 */
typedef struct {
    s32 count;
    s32 ids[8];
    s32 values[8];
    s32 saved[8];
    s32 other[8];
    s32 tail[8];
} Stack_0042D798;
extern Stack_0042D798 temp_moby_class_stack;
extern s32 moby_class_slot_count;
extern s32 moby_texture_count_l01;
extern s32 vram_alloc_base;
extern u8 moby_class_slots_l01[];
extern s16 moby_class_slot_ids[];
extern s32 D_L01_00200670[];
extern u8 *moby_class_table_0042D798[];
__asm__(".extern D_L01_001E0000, 16");
__asm__(".extern D_L01_001E000C, 16");
__asm__(".extern D_001D4BB4, 16");
/* Removes the most recently added extra moby class and gives back its class slot, texture
   entries and GS memory. */
void temp_moby_class_unload(void) {
    s32 class_id, texture_count, vram_address, class_slot;
    if (temp_moby_class_stack.count != 0) {
        --temp_moby_class_stack.count;
        class_id = temp_moby_class_stack.ids[temp_moby_class_stack.count];
        texture_count = temp_moby_class_stack.saved[temp_moby_class_stack.count];
        vram_address = temp_moby_class_stack.other[temp_moby_class_stack.count];
        temp_moby_class_stack.ids[temp_moby_class_stack.count] = 0;
        class_slot = moby_class_slot_count - 1;
        temp_moby_class_stack.values[temp_moby_class_stack.count] = 0;
        temp_moby_class_stack.saved[temp_moby_class_stack.count] = 0;
        moby_class_slot_ids[class_slot] = -1;
        moby_class_slot_count = class_slot;
        moby_class_table_0042D798[class_slot] = 0;
        moby_class_slots_l01[class_id] = 255;
        D_L01_00200670[class_slot] = 0;
        temp_moby_class_stack.other[temp_moby_class_stack.count] = 0;
        moby_texture_count_l01 = texture_count;
        vram_alloc_base = vram_address;
        temp_moby_class_stack.tail[temp_moby_class_stack.count] = 0;
    }
}
/* localdecomp:end func_L01_0042D798 */
