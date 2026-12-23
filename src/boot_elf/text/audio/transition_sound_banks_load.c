#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/audio/transition_sound_banks_load.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void wad_decompress(u8 *, u32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
void wad_decompress(u8 *, u32);
extern void wad_decompress();
/* --- end of declarations from other files --- */

/* declarations of 3BBDC0.c's earlier functions */
extern void fill_words();
extern void flush_cache_syscall();
extern void sound_bank_load_blocking(s32 a, s32 *p);

typedef struct { u8 pad0[8]; s32 f8; u8 pad1[0x90]; s32 tbl[1]; } TransitionDataHeader;
extern TransitionDataHeader *transition_data_header_003BC7C0[];
typedef struct { s32 a[1]; } A_3B6F28;
extern s32 transition_bank_slot_map[2];
extern s32 transition_bank_handles[2];
extern s32 transition_sound_bank[2];
typedef struct { u8 pad[0xA4]; u32 fA4; } S_1A30B0_3B6F28;
extern S_1A30B0_3B6F28 sound_slots_base;
extern void flush_cache_syscall();
extern void snd_queue_command_08();
/* localdecomp:start func_003BC7C0 */
__asm__(".extern D_001DA218_003BC7C0, 16");
__asm__(".extern D_001DA240_003BC7C0, 16");
__asm__(".extern D_001DA1F0_003BC7C0, 16");
/* Loads count sound banks for the transition: the ones listed in selection, or banks 0 to
   count-1 if selection is null, and records which slot holds which bank number. */
void screen_sound_banks_load(s32 count, s32 *selection) {
    extern void sound_bank_load_blocking(s32, s32 *);
    extern void flush_cache_syscall();
    extern void snd_queue_command_08();
    s32 all_banks[10];
    s32 invalid = -1;
    TransitionDataHeader *base = transition_data_header_003BC7C0[0];
    u8 *bank_data = (u8 *)base + base->f8;
    s32 *handles = transition_bank_handles;
    s32 *slot_of_bank = transition_bank_slot_map;
    s32 *indices = slot_of_bank;
    s32 *result;
    s32 i;
    s32 *p;
    for (i = 9; i >= 0; i--) {
        *indices++ = invalid;
        *handles++ = invalid;
    }
    if (selection == 0) {
        for (i = 0; i < count; i++) all_banks[i] = i;
        selection = all_banks;
    }
    sound_slots_base.fA4 = 0xFFFFFFFFU;
    if (count > 0) {
    u8 *entryBase = bank_data + 0x18;
    s32 *offsets = base->tbl;
    s32 flag = 0xC000;
    p = selection;
    i = count;
    do {
        u8 *entry = entryBase + *(s32 *)((u8 *)offsets + (*p++ << 2));
        *(s32 *)(entry + 0x2C) = flag;
        *(s32 *)(entry + 0x28) = flag;
    } while (--i != 0);
    }
    flush_cache_syscall(0);
    i = 0;
    if (count > 0) {
    s32 *table = base->tbl;
    result = transition_sound_bank;
    do {
        s32 index = *selection;
        s32 *output = result++;
        selection++;
        slot_of_bank[index] = i;
        sound_bank_load_blocking((s32)(bank_data + *(s32 *)((u8 *)table + (index << 2))), output);
        i++;
    } while(i < count);
    }
    snd_queue_command_08();
}
/* localdecomp:end func_003BC7C0 */

/* localdecomp:start func_003BC940 */
typedef struct { u8 p0[0xC]; s32 fC; } P_3B70A8;
extern P_3B70A8 *transition_data_header[];
extern s32 transition_message_block_table[];
extern void flush_cache_syscall();
/* Unpacks the data block for code a into c and stores the unpacked size in *out; an unknown or
   empty code uses code 0's entry. */
void screen_data_chunk_decompress(s32 code, s32 *size_out, s32 dest) {
    u8 *base;
    s32 block_count;
    s32 *offsets;
    s32 block;
    base = (u8 *)transition_data_header[0] + transition_data_header[0]->fC;
    block_count = *(s32 *)base;
    offsets = (s32 *)(base + 0x10);
    if (code < 0x1E && (block = transition_message_block_table[code]) != -1 && block < block_count && offsets[block] != 0) {
    } else {
        code = 0;
    }
    flush_cache_syscall(0);
    *size_out = ((s32 (*)(u8 *, u32))wad_decompress)(base + offsets[transition_message_block_table[code]], dest);
    flush_cache_syscall(0);
}
/* localdecomp:end func_003BC940 */

/* localdecomp:start func_003BCA28 */
extern unsigned long texture_queue_upload(s32);
/* Stores the texture register value `texture_queue_upload` returns for a in *out. */
void screen_image_tex0_get(s32 image, unsigned long *tex0_out) {
    *tex0_out = texture_queue_upload(image);
}
/* localdecomp:end func_003BCA28 */

typedef struct { s32 off; s32 sz; } E_3B71B8;
typedef struct { u8 pad0[0x68]; s32 f68; s32 f6C; u8 pad70[0x20]; s32 f90[0x44]; } S_225780_3B71B8;
typedef struct { u8 pad0[8]; s32 f8; u8 pad1[0x60]; s32 tbl[1]; } H_3B71B8;
typedef struct { u8 pad0[0xC]; s32 fC; s32 f10; u8 *f14; H_3B71B8 *f18; } S_227600_3B71B8;
extern S_225780_3B71B8 moby_display_holder_003BCA50;
extern S_227600_3B71B8 packet_buffer_info;
extern s32 packet_buffer_size;
extern void fill_words();
/* localdecomp:start func_003BCA50 */
/* PAL candidate for `screen_scene_data_setup` (frontbin).

   Retail reaches `packet_buffer_size_003BCA50` (0x1DA058) with `lui $a2, %hi(D)` +
   `lw $a2, %lo(D)($a2)`, not through $gp, and with the address and the
   loaded word in the same register: the assembler's expansion of a load
   from a global, not gcc's split (an unsized array alias splits into two
   pseudos and the load lands in a different register than the lui).
   The global is declared sized (so gcc leaves the access to the assembler as
   one `lui $at` / `%lo` macro, as for any small global), with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). The hint tells the assembler the global is not small data, so it expands the macro with `lui`,
   as SN's single-pass Ps2EeAs did for a global whose size it had not seen yet.
   The value is read into a local so it is loaded once, like retail.
   See docs/wiki/Matching-Patterns.md, "Globals: gp vs lui". */

typedef struct { s32 off; s32 sz; } SceneChunkEntry;
typedef struct { u8 pad0[0x68]; s32 f68; s32 f6C; u8 pad70[0x20]; s32 f90[0x44]; } SceneBlockPointers;
typedef struct { u8 pad0[8]; s32 f8; u8 pad1[0x60]; s32 tbl[1]; } SceneSetHeader;
typedef struct { u8 pad0[0xC]; s32 fC; s32 f10; u8 *f14; SceneSetHeader *f18; } PacketBufferHeader;
extern SceneBlockPointers moby_display_holder_003BCA50_003BCA50;
extern PacketBufferHeader packet_buffer_info_003BCA50;
extern s32 packet_buffer_size_003BCA50;
__asm__(".extern D_001DA058_003BCA50, 16");
extern void fill_words_003BCA50();
/* Clears the scene block at `moby_display_holder` and fills its pointers: two buffer addresses and up to
   0x44 chunk addresses of set a from the scene header. */
void screen_scene_data_setup(s32 set) {
    SceneSetHeader *header;
    u8 *table;
    SceneChunkEntry *chunk;
    s32 i;
    s32 chunk_base;
    s32 base_offset;
    PacketBufferHeader *s;
    fill_words_003BCA50(&moby_display_holder_003BCA50_003BCA50, 0, 0x1E0);
    base_offset = packet_buffer_size_003BCA50;
    s = &packet_buffer_info_003BCA50;
    moby_display_holder_003BCA50_003BCA50.f68 = s->fC + base_offset;
    moby_display_holder_003BCA50_003BCA50.f6C = s->f10 + base_offset;
    header = s->f18;
    table = (u8 *)header + header->f8 + header->tbl[set];
    chunk_base = (s32)table + 0x800;
    chunk = (SceneChunkEntry *)table;
    for (i = 0; i < 0x44 && chunk->sz != 0; i++, chunk++) {
        moby_display_holder_003BCA50_003BCA50.f90[i] = chunk_base + chunk->off;
    }
}
/* localdecomp:end func_003BCA50 */

/* localdecomp:start func_003BCB20 */
extern void moby_remove(s32 p);
typedef struct { u8 p0[0x44]; s16 n; u8 p1[0x15A]; void *slot[1]; } SceneMobyList;
typedef struct { u8 p0[0xC]; u8 c; u8 p1[0x3B]; s32 q[1]; } SceneMobyClass;
typedef struct { u8 p0[0x24]; SceneMobyClass *in; } SceneListMoby;
extern SceneMobyList moby_display_holder;
/* Releases every moby listed in the scene block at `moby_display_holder`: removes it from its class's
   instance list, frees it and clears the slot. */
void screen_mobys_remove(void) {
    s32 slot;
    for (slot = 0; slot < moby_display_holder.n; slot++) {
        SceneListMoby *moby = moby_display_holder.slot[slot];
        if (moby != 0) {
            moby->in->c--;
            *(s32 *)((u8 *)moby->in + (moby->in->c << 2) + 0x48) = 0;
            moby_remove((s32)moby);
            moby_display_holder.slot[slot] = 0;
        }
    }
}
/* localdecomp:end func_003BCB20 */

/* localdecomp:start func_003BCBB8 */
extern void view_matrices_update(void);
extern void anim_pose_slots_update(void);
extern void queue_frame_setup(void);
extern void draw_save_spinner_and_fade(void);
extern void gfx_queue_fs_aa_resolve(void);
extern s32 vu1_loaded_program;
extern void (*transition_render_callback)(void);
/* Builds the frame's draw list: camera and animation setup, the transition's render callback if
   set, then the screen overlay. */
void screen_render_frame(void) {
    void (*render)(void);
    view_matrices_update();
    anim_pose_slots_update();
    queue_frame_setup();
    render = transition_render_callback;
    vu1_loaded_program = -1;
    if (render != 0) render();
    draw_save_spinner_and_fade();
    gfx_queue_fs_aa_resolve();
}
/* localdecomp:end func_003BCBB8 */
