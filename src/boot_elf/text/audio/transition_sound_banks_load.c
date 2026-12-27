#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/audio/transition_sound_banks_load.h"
#include "structs/globals_movie.h"
#include "structs/moby.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_system.h"
#include "structs/system_types.h"
#include "structs/ui_types.h"
#include "structs/cutscene.h"
#include "structs/sound.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void wad_decompress(u8 *, u32);
void wad_decompress(u8 *, u32);
extern void wad_decompress();
/* --- end of declarations from other files --- */

/* declarations of 3BBDC0.c's earlier functions */
extern void flush_cache_syscall();
extern void sound_bank_load_blocking(s32 a, s32 *p);

extern struct TransitionDataHeader *transition_data_header_003BC7C0[];
extern s32 transition_bank_slot_map[2];
extern s32 transition_bank_handles[2];
extern s32 transition_sound_bank[2];
extern struct SoundSlot sound_slots_base;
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
    struct TransitionDataHeader *base = transition_data_header_003BC7C0[0];
    u8 *bank_data = (u8 *)base + base->unk_08;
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
    sound_slots_base.unk_A4 = 0xFFFFFFFFU;
    if (count > 0) {
    u8 *entryBase = bank_data + 0x18;
    s32 *offsets = base->tbl;
    s32 flag = 0xC000;
    p = selection;
    i = count;
    do {
        struct ScreenSoundBanksLoadEntry *entry = entryBase + *(s32 *)((u8 *)offsets + (*p++ << 2));
        entry->flag2 = flag;
        entry->flag = flag;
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
extern struct TransitionDataHeader *transition_data_header[];
extern s32 transition_message_block_table[];
/* Unpacks the data block for code a into c and stores the unpacked size in *out; an unknown or
   empty code uses code 0's entry. */
void screen_data_chunk_decompress(s32 code, s32 *size_out, s32 dest) {
    u8 *base;
    s32 block_count;
    s32 *offsets;
    s32 block;
    base = (u8 *)transition_data_header[0] + transition_data_header[0]->unk_0C;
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

/* localdecomp:start func_003BCA50 */
/*
 * Retail reaches `packet_buffer_size` (0x1DA058) with `lui $a2, %hi(D)` + `lw $a2,
 * %lo(D)($a2)`, not through $gp, and with the address and the loaded word in the same register:
 * the assembler's expansion of a load from a global, not gcc's split (an unsized array alias
 * splits into two pseudos and the load lands in a different register than the lui). The global is
 * declared sized (so gcc leaves the access to the assembler as one `lui $at` / `%lo` macro, as for
 * any small global), with an `.extern X, 16` hint before its first use
 * (docs/wiki/Matching-Patterns.md). The hint tells the assembler the global is not small data, so
 * it expands the macro with `lui`, as SN's single-pass Ps2EeAs did for a global whose size it had
 * not seen yet. The value is read into a local so it is loaded once, like retail. See
 * docs/wiki/Matching-Patterns.md, "Globals: gp vs lui".
 */

extern CutscenePlayback cutscene_playback_003BCA50_003BCA50;
extern PacketBufferHeader packet_buffer_info;
extern s32 packet_buffer_size;
__asm__(".extern D_001DA058_003BCA50, 16");
extern void fill_words();
/* Clears the scene block at `cutscene_playback` and fills its pointers: two buffer addresses and up to
   0x44 chunk addresses of set a from the scene header. */
void screen_scene_data_setup(s32 set) {
    SceneSetHeader *header;
    u8 *table;
    SceneChunkEntry *chunk;
    s32 i;
    s32 chunk_base;
    s32 base_offset;
    PacketBufferHeader *s;
    fill_words(&cutscene_playback_003BCA50_003BCA50, 0, 0x1E0);
    base_offset = packet_buffer_size;
    s = &packet_buffer_info;
    cutscene_playback_003BCA50_003BCA50.chunk_data = s->unk_0C + base_offset;
    cutscene_playback_003BCA50_003BCA50.chunk_packed = s->unk_10 + base_offset;
    header = s->header;
    table = (u8 *)header + header->unk_08 + header->tbl[set];
    chunk_base = (s32)table + 0x800;
    chunk = (SceneChunkEntry *)table;
    for (i = 0; i < 0x44 && chunk->sz != 0; i++, chunk++) {
        cutscene_playback_003BCA50_003BCA50.chunk_sources[i] = chunk_base + chunk->off;
    }
}
/* localdecomp:end func_003BCA50 */

/* localdecomp:start func_003BCB20 */
extern void moby_remove(s32 p);
extern CutscenePlayback cutscene_playback;

typedef struct {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ s32 unk_48;
} TransitionSoundBanksLoadMoby;

/* Releases every moby listed in the scene block at `cutscene_playback`: removes it from its class's
   instance list, frees it and clears the slot. */
void screen_mobys_remove(void) {
    s32 slot;
    for (slot = 0; slot < cutscene_playback.actor_count; slot++) {
        struct Moby *moby = cutscene_playback.actors[slot];
        if (moby != 0) {
            ((SceneMobyClass *)moby->pclass)->timer--;
            ((TransitionSoundBanksLoadMoby *)((u8 *)moby->pclass + (((SceneMobyClass *)moby->pclass)->timer << 2)))->unk_48 = 0;
            moby_remove((s32)moby);
            cutscene_playback.actors[slot] = 0;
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
