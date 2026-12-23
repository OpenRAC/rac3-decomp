#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/screen_sound_banks_load.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BBA08.c's earlier functions */
extern void wad_decompress(u8 *, u32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
void wad_decompress(u8 *, u32);
extern void wad_decompress();
extern void flush_cache_syscall();
extern void sound_bank_load_blocking(s32 a, s32 *p);

typedef struct { u8 pad0[8]; s32 f8; u8 pad1[0x90]; s32 tbl[1]; } TransitionDataHeader;
extern TransitionDataHeader *transition_data_header_003BC408[];
typedef struct { s32 a[1]; } A_3B6F28;
extern s32 transition_bank_slot_map[2];
extern s32 transition_bank_handles[2];
extern s32 D_001DA1F0_003BC408[2];
typedef struct { u8 pad[0xA4]; u32 fA4; } S_1A30B0_3B6F28;
extern S_1A30B0_3B6F28 sound_slots_base;
extern void flush_cache_syscall();
extern void snd_queue_command_08();
/* localdecomp:start func_003BC408 */
/* from boot_elf's func_003BC7C0 */
__asm__(".extern D_001DA218_003BC408, 16");
__asm__(".extern D_001DA240_003BC408, 16");
__asm__(".extern D_001DA1F0_003BC408, 16");
extern void sound_bank_load_blocking(s32, s32 *);
/* Loads count sound banks from the level data (those listed in selection, or the first count)
   and records which handle slot each one got. Before loading, it writes 0xC000 to two words of
   each bank's entry. */
void screen_sound_banks_load(s32 count, s32 *selection) {
    s32 identity[10];
    s32 invalid = -1;
    TransitionDataHeader *base = transition_data_header_003BC408[0];
    u8 *data = (u8 *)base + base->f8;
    s32 *handles = transition_bank_handles;
    s32 *bank_map = transition_bank_slot_map;
    s32 *indices = bank_map;
    s32 *result;
    s32 i;
    s32 *p;
    for (i = 9; i >= 0; i--) {
        *indices++ = invalid;
        *handles++ = invalid;
    }
    if (selection == 0) {
        for (i = 0; i < count; i++) identity[i] = i;
        selection = identity;
    }
    sound_slots_base.fA4 = 0xFFFFFFFFU;
    if (count > 0) {
    u8 *entryBase = data + 0x18;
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
    result = D_001DA1F0_003BC408;
    do {
        s32 index = *selection;
        s32 *output = result++;
        selection++;
        bank_map[index] = i;
        sound_bank_load_blocking((s32)(data + *(s32 *)((u8 *)table + (index << 2))), output);
        i++;
    } while(i < count);
    }
    snd_queue_command_08();
}
/* localdecomp:end func_003BC408 */

/* localdecomp:start func_003BC588 */
typedef struct { u8 p0[0xC]; s32 fC; } P_3B70A8;
extern P_3B70A8 *transition_data_header[];
extern s32 transition_message_block_table[];
extern void flush_cache_syscall();
/* Decompresses chunk index of a level data section to dest and writes the size to size_out. An
   index that is out of range or empty is replaced by 0. */
void screen_data_chunk_decompress(s32 index, s32 *size_out, s32 dest) {
    u8 *base;
    s32 count;
    s32 *offsets;
    s32 idx;
    base = (u8 *)transition_data_header[0] + transition_data_header[0]->fC;
    count = *(s32 *)base;
    offsets = (s32 *)(base + 0x10);
    if (index < 0x1E && (idx = transition_message_block_table[index]) != -1 && idx < count && offsets[idx] != 0) {
    } else {
        index = 0;
    }
    flush_cache_syscall(0);
    *size_out = ((s32 (*)(u8 *, u32))wad_decompress)(base + offsets[transition_message_block_table[index]], dest);
    flush_cache_syscall(0);
}
/* localdecomp:end func_003BC588 */

/* localdecomp:start func_003BC670 */
extern unsigned long texture_queue_upload(s32);
/* Queues the texture for upload and stores the returned register value in tex0_out. */
void screen_image_tex0_get(s32 texture, unsigned long *tex0_out) {
    *tex0_out = texture_queue_upload(texture);
}
/* localdecomp:end func_003BC670 */

/* PAL candidate for `screen_scene_data_setup` (frontbin).

   Retail reaches `packet_buffer_size` (0x1DA058) with `lui $a2, %hi(D)` +
   `lw $a2, %lo(D)($a2)`, not through $gp, and with the address and the
   loaded word in the same register: the assembler's expansion of a load
   from a global, not gcc's split (an unsized array alias splits into two
   pseudos and the load lands in a different register than the lui).
   The global is declared sized (so gcc leaves the access to the assembler as
   one `lui $at` / `%lo` macro, as for any small global), with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). The hint tells the assembler the global is not small data, so it expands the macro with `lui`,
   as SN's single-pass Ps2EeAs did for a global whose size it had not seen yet.
   The value is read into a local so it is loaded once, like retail.
   See docs/wiki/Matching-Patterns.md, "Globals: gp vs lui". */

/* localdecomp:start func_003BC698 */
typedef struct { s32 off; s32 sz; } SceneChunkEntry;
typedef struct { u8 pad0[0x68]; s32 f68; s32 f6C; u8 pad70[0x20]; s32 f90[0x44]; } SceneBlockPointers;
typedef struct { u8 pad0[8]; s32 f8; u8 pad1[0x60]; s32 tbl[1]; } SceneSetHeader;
typedef struct { u8 pad0[0xC]; s32 fC; s32 f10; u8 *f14; SceneSetHeader *f18; } PacketBufferHeader;
extern SceneBlockPointers moby_display_holder_003BC698;
extern PacketBufferHeader memory_regions;
extern s32 packet_buffer_size;
__asm__(".extern D_001DA058, 16");
extern void fill_words();
/* Clears the block at `moby_display_holder`, sets its two addresses for the current heap offset, and fills
   its pointer table from entry index of a level data table (up to 0x44 entries, stopping at an
   empty one). */
void screen_scene_data_setup(s32 index) {
    SceneSetHeader *h;
    u8 *e;
    SceneChunkEntry *p;
    s32 i;
    s32 b;
    s32 v;
    PacketBufferHeader *s;
    fill_words(&moby_display_holder_003BC698, 0, 0x1E0);
    v = packet_buffer_size;
    s = &memory_regions;
    moby_display_holder_003BC698.f68 = s->fC + v;
    moby_display_holder_003BC698.f6C = s->f10 + v;
    h = s->f18;
    e = (u8 *)h + h->f8 + h->tbl[index];
    b = (s32)e + 0x800;
    p = (SceneChunkEntry *)e;
    for (i = 0; i < 0x44 && p->sz != 0; i++, p++) {
        moby_display_holder_003BC698.f90[i] = b + p->off;
    }
}
/* localdecomp:end func_003BC698 */

/* localdecomp:start func_003BC768 */
extern void moby_remove(s32 p);
typedef struct { u8 p0[0x44]; s16 n; u8 p1[0x15A]; void *slot[1]; } SceneMobyList;
typedef struct { u8 p0[0xC]; u8 c; u8 p1[0x3B]; s32 q[1]; } SceneMobyClass;
typedef struct { u8 p0[0x24]; SceneMobyClass *in; } SceneListMoby;
extern SceneMobyList moby_display_holder;
/* Removes every moby held in the list at `moby_display_holder` and empties the list, also taking each out
   of its class's instance list (probably). */
void screen_mobys_remove(void) {
    s32 i;
    for (i = 0; i < moby_display_holder.n; i++) {
        SceneListMoby *moby = moby_display_holder.slot[i];
        if (moby != 0) {
            moby->in->c--;
            *(s32 *)((u8 *)moby->in + (moby->in->c << 2) + 0x48) = 0;
            moby_remove((s32)moby);
            moby_display_holder.slot[i] = 0;
        }
    }
}
/* localdecomp:end func_003BC768 */

/* localdecomp:start func_003BC800 */
extern void view_matrices_update(void);
extern void anim_pose_slots_update(void);
extern void queue_frame_setup(void);
extern void draw_save_spinner_and_fade(void);
extern void gfx_queue_fs_aa_resolve(void);
extern s32 loaded_vu1_program;
extern void (*screen_render_callback)(void);
/* Draws one frame of a transition screen: runs the render callback, if any, then the save
   spinner and fade overlay. */
void screen_render_frame(void) {
    void (*render)(void);
    view_matrices_update();
    anim_pose_slots_update();
    queue_frame_setup();
    render = screen_render_callback;
    loaded_vu1_program = -1;
    if (render != 0) render();
    draw_save_spinner_and_fade();
    gfx_queue_fs_aa_resolve();
}
/* localdecomp:end func_003BC800 */
