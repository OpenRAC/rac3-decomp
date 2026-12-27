#include "common.h"
#include "structs/mp_core_records.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"
#include "structs/globals_movie.h"
#include "structs/mp_level_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_emit_startup_sprite */
typedef unsigned int U128_0027B100 __attribute__((mode(TI)));
extern struct MpPacketCursor *mp_packet_cursor_0027B100;
extern u8 *mp_packet_cursor;
__asm__(".extern mp_packet_cursor_0027B100, 16");
extern U128_0027B100 mp_startup_sprite_tag;

/*
 * Append a three-quadword DIRECT transfer to the frame chain. It draws a fixed sprite before the
 * loading text.
 */
void mp_emit_startup_sprite(void) {
    *(u32 *)&mp_packet_cursor_0027B100->unk_00 = 0x10000003;
    *(u32 *)&mp_packet_cursor_0027B100->mp_packet_cursor_00292_ff0 = 0;
    *(u32 *)&mp_packet_cursor_0027B100->unk_08 = 0;
    *(u32 *)&mp_packet_cursor_0027B100->unk_0C = 0x50000003;
    { struct MpPacketCursor *cursor = mp_packet_cursor_0027B100; mp_packet_cursor_0027B100 = (struct MpPacketCursor *)&cursor->mp_font_print_tag; *(vu0_q *)&cursor->mp_font_print_tag = mp_startup_sprite_tag; }
    { struct MpPacketCursor *cursor = mp_packet_cursor_0027B100; struct MpEmitStartupVertices *vertices = &cursor->mp_font_print_tag; mp_packet_cursor_0027B100 = (struct MpPacketCursor *)vertices;
    *(unsigned long *)&cursor->mp_font_print_tag = 0x101;
    *(unsigned long *)&vertices->unk_08 = 0x80000000UL;
    *(unsigned long *)&vertices->unk_10 = 0x8FE86FF8UL;
    *(unsigned long *)&vertices->unk_18 = 0x8FE88FF8UL;
    }
    mp_packet_cursor = mp_packet_cursor_0027B100->mp_packet_cursor;
}
/* localdecomp:end mp_emit_startup_sprite */
/* localdecomp:start mp_front_end_loop */
extern u8 mp_front_end_card_prompts;
__asm__(".extern mp_front_end_card_prompts, 1");
extern s32 mp_frame_number;
__asm__(".extern mp_frame_number, 4");
extern s32 mp_frame_number_0027B1C0;
__asm__(".extern mp_frame_number_0027B1C0, 16");
extern s32 mp_card_prompt_active;
__asm__(".extern mp_card_prompt_active, 4");
extern u8 mp_loading_message_frames;
__asm__(".extern mp_loading_message_frames, 1");
extern s32 mp_texture_cursor;
__asm__(".extern mp_texture_cursor, 4");
extern s32 mp_requested_level;
__asm__(".extern mp_requested_level, 4");
extern s32 mp_level_change_requested;
__asm__(".extern mp_level_change_requested, 16");
extern u8 mp_launch_flag_count;
__asm__(".extern mp_launch_flag_count, 16");
extern unsigned long mp_frame_clock;
__asm__(".extern mp_frame_clock, 16");
extern s32 mp_screen_height;
__asm__(".extern mp_screen_height, 16");
extern s32 mp_screen_width;
__asm__(".extern mp_screen_width, 16");
extern char *mp_loading_strings[] __attribute__((section(".sdata")));
extern struct MpPlayerSettings mp_player_settings;
extern s32 mp_vram_layout[];
extern void mp_initialize_front_end(void);
extern void mp_emit_draw_environment(void);
extern s16 mp_poll_disc_read(s32);
extern void mp_load_front_end_assets(void);
extern void mp_reset_dma_allocations(void);
extern void mp_fade_out(s32);
extern s32 mp_sce_gs_sync_v(s32);
extern void mp_apply_display_environment(void);
extern void mp_submit_draw_packets(void);
extern void mp_swap_packet_buffers(void);
extern void mp_queue_copy_environment(void);
extern void mp_queue_display_copy(s32);
extern void mp_emit_startup_sprite(void);
extern void mp_apply_draw_environment(void);
extern void mp_queue_clear(s32);
extern void mp_poll_controllers(void);
extern void mp_update_startup_card_prompt(void);
extern void mp_draw_centered_text(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, f32 p);
extern void mp_update_memory_cards(void);
extern void mp_update_card_dialog(void);
extern void mp_wait_for_draw_packets(s32 a);
extern void mp_apply_display_registers(void);
extern s32 sce_sif_alloc_iop_heap(s32 a0, s32 a1, s32 a2);
extern s32 mp_net_modules(s32, s32);
extern s32 net_config_init(void);
extern s32 net_control_init(void);
extern s32 iop_free(s32 value);
extern void mp_run_level_transition(void);

/*
 * Run the executable's front end. Poll the card and pads while drawing the loading screen, then
 * request the level 39 lobby and return to main.
 */
void mp_front_end_loop(void) {
    s32 finished = 0;
    s32 scratch;

    mp_front_end_card_prompts = 1;
    mp_initialize_front_end();
    mp_emit_draw_environment();
    mp_poll_disc_read(1);
    mp_load_front_end_assets();
    mp_reset_dma_allocations();
    mp_fade_out(2);
    mp_frame_number = 0;
    mp_sce_gs_sync_v(0);
    mp_apply_display_environment();
    if (mp_launch_flag_count < 2) {
        mp_card_prompt_active = 0;
    }
    do {
        /* Accumulate timer 1 before starting the next frame. */
        mp_frame_clock += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        mp_submit_draw_packets();
        mp_swap_packet_buffers();
        mp_queue_copy_environment();
        mp_queue_display_copy(1);
        mp_emit_startup_sprite();
        mp_apply_draw_environment();
        mp_queue_clear(0);
        mp_texture_cursor = mp_vram_layout[3];
        mp_poll_controllers();
        if (mp_card_prompt_active != 0) {
            mp_update_startup_card_prompt();
        } else {
            /* The colour as a 64-bit value, as func_00282470 takes it: an SImode constant is
               split into lui/ori before scheduling, retail's DImode one stays one li issued last. */
            ((void (*)(s32, s32, long, s32, s32, f32))mp_draw_centered_text)(mp_screen_width >> 1, (s32)((f32)mp_screen_height * 0.61f), (s32)0x8066CCFF,
                          (s32)mp_loading_strings[mp_player_settings.language], -1, 1.2f);
            if ((u8)++mp_loading_message_frames >= 5) {
                finished = 1;
            }
        }
        mp_update_memory_cards();
        mp_update_card_dialog();
        mp_wait_for_draw_packets(1);
        mp_apply_display_registers();
        mp_frame_number = mp_frame_number_0027B1C0 + 1;
        mp_sce_gs_sync_v(0);
    } while (finished == 0);
    scratch = sce_sif_alloc_iop_heap(0, 0x26000, 0);
    mp_net_modules(0x1000000, scratch);
    net_config_init();
    net_control_init();
    iop_free(scratch);
    mp_level_change_requested = 1;
    /* Level 0x27 contains the online menus. */
    mp_requested_level = 0x27;
    mp_run_level_transition();
}
/* localdecomp:end mp_front_end_loop */

/* localdecomp:start mp_frame_hook_stub */
/* Do nothing. The frame update still calls this hook. */
void mp_frame_hook_stub(void) {
}
/* localdecomp:end mp_frame_hook_stub */

/* localdecomp:start mp_update_startup_card_prompt */
extern struct MpMemcardBlock mp_memcard_block_0027B410;
extern struct MpPrimaryPad *mp_primary_pad_0027B410;
__asm__(".extern mp_primary_pad_0027B410, 16");
extern s32 mp_card_prompt_state;
__asm__(".extern mp_card_prompt_state, 4");
extern s32 mp_card_prompt_frames;
__asm__(".extern mp_card_prompt_frames, 4");
extern char mp_startup_warning_text[];
extern char mp_startup_warning_format[];
extern void mp_select_font(s32);
extern s32 mp_get_string(s32 id);
extern s32 func_00120048(char *dst, const char *format, ...);
extern void mp_init_prompt_box(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void mp_layout_text_box(void *arg, f32 sx, f32 sy, long color, char *text, s32 len, unsigned long arg6);

/*
 * Check the first memory card before entering the lobby. Show a localized warning for a missing
 * card or insufficient space and allow the player to dismiss it.
 */
void mp_update_startup_card_prompt(void) {
    s16 textBox[16];
    s32 fade;
    s32 warning;

    if (mp_card_prompt_frames < 0x4B) {
        fade = (mp_card_prompt_frames - 0xC) * 0xE0 / 0x19;
    } else {
        fade = (0x8A - mp_card_prompt_frames) * 0xE0 / 0x19;
    }
    if (fade < 0) fade = 0;
    if (fade > 0xE0) fade = 0xE0;
    mp_card_prompt_frames++;
    mp_select_font(1);
    switch (mp_card_prompt_state) {
    case 0:
        mp_card_prompt_active = 1;
        if (mp_memcard_block_0027B410.state != 2 || mp_memcard_block_0027B410.request >= 0) {
            mp_card_prompt_state = 1;
        }
        break;
    /* The card service is idle in state 2 with no pending request. */
    case 1:
    case 2:
    case 3:
        mp_card_prompt_active = 1;
        if (mp_memcard_block_0027B410.state == 2 && mp_memcard_block_0027B410.request < 0) {
            if (mp_memcard_block_0027B410.type != 2 || (mp_memcard_block_0027B410.formatted != 0 && mp_memcard_block_0027B410.file_status < -1 && mp_memcard_block_0027B410.free_clusters < 600)) {
                if (mp_memcard_block_0027B410.type != 2) {
                    mp_card_prompt_state = 2;
                } else if (mp_memcard_block_0027B410.file_status != -4) {
                    mp_card_prompt_state = 3;
                }
                mp_memcard_block_0027B410.result = 0;
                if (mp_memcard_block_0027B410.request < 0) {
                    mp_memcard_block_0027B410.request_card = 0;
                    mp_memcard_block_0027B410.request = 7;
                }
            } else {
                mp_memcard_block_0027B410.result = 0;
                if (mp_memcard_block_0027B410.request < 0) {
                    mp_memcard_block_0027B410.request_card = 0;
                    mp_memcard_block_0027B410.request = 7;
                }
                mp_card_prompt_active = 0;
                mp_card_prompt_frames = 0;
            }
        }
    check:
        /* Ignore input for the first 76 frames. */
        if (mp_card_prompt_frames >= 0x4C && (mp_primary_pad_0027B410->buttons & 0xFFFF0FFF)) {
            mp_memcard_block_0027B410.result = 0;
            if (mp_memcard_block_0027B410.request < 0) {
                mp_memcard_block_0027B410.request_card = 0;
                mp_memcard_block_0027B410.request = 7;
            }
            mp_card_prompt_active = 0;
            mp_card_prompt_frames = 0;
        }
        warning = mp_card_prompt_state;
        if (warning == 2) {
            func_00120048(mp_startup_warning_text, mp_startup_warning_format, mp_get_string(0x19E), mp_get_string(0x24F));
            mp_init_prompt_box(textBox, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, 0x10, 3);
            mp_layout_text_box(textBox, 1.0f, 1.0f, 0x80B0B0B0UL, mp_startup_warning_text, -1, 0x80000000UL);
        } else if (warning == 3) {
            func_00120048(mp_startup_warning_text, mp_startup_warning_format, mp_get_string(0x199), mp_get_string(0x24F));
            mp_init_prompt_box(textBox, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, 0x10, 3);
            mp_layout_text_box(textBox, 1.0f, 1.0f, 0x80B0B0B0UL, mp_startup_warning_text, -1, 0x80000000UL);
        }
        break;
    }
}
/* localdecomp:end mp_update_startup_card_prompt */
/* localdecomp:start mp_load_front_end_assets */
extern struct MpMemorySlots mp_memory_slots;
extern struct MpDiscDirectory mp_disc_directory;
extern struct MpStringTableInfo mp_string_table_info;
extern u8 D_00278ED0[];
extern s32 D_00241D68;
__asm__(".extern D_00241D68, 16");
extern void *D_002442EC;
/* The multiplayer header pointer is the third word of a small-data run at 0x00240288; as a field
   at an offset its store stays out of the call's delay slot (docs/build/globals.md). */
typedef struct {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 step;
    /* 0x08 */ u8 *header;
} MenuLoadState;
extern MenuLoadState mp_menu_load_state_0027B6F8 __attribute__((section(".sdata")));
extern s32 *mp_string_directory;
__asm__(".extern mp_string_directory, 16");
extern s32 mp_start_disc_read(s32, s32, s32);
extern void func_0028BBE0(u8 *, u32);
extern void mp_load_bank_from_memory(s32, s32);
extern void mp_load_hud_resources(void);

/*
 * Read the multiplayer archive, unpack the font resources and select a string table by language.
 * Relocate each text pointer in place. The loaded multiplayer data: a table of { offset, size }
 * parts at its start.
 */
void mp_load_front_end_assets(void) {
    u8 *archive;
    u8 *workspace;
    u8 *languagePart;
    s32 *strings;
    s32 index;
    ArchivePart *parts;

    archive = mp_memory_slots.selected_slot + 0x400000;
    mp_start_disc_read((s32)archive, mp_disc_directory.archive_sector + mp_disc_directory.base_64C, mp_disc_directory.archive_sectors);
    workspace = archive + 0x200000;
    mp_poll_disc_read(1);
    parts = (ArchivePart *)archive;
    func_0028BBE0(archive + parts[12].offset, (u32)workspace);
    mp_load_bank_from_memory((s32)workspace, 0);
    D_00241D68 = 0x13;
    D_002442EC = D_00278ED0;
    func_0028BBE0(archive + parts[11].offset, (u32)(workspace + 0x32000));
    /* These entries will be relative to the header 16 bytes into the archive. */
    for (index = 5; index < 11; index++) {
        parts[index].offset -= 0x10;
    }
    mp_menu_load_state_0027B6F8.header = archive + 0x10;
    mp_load_hud_resources();
    languagePart = 0;
    switch (mp_player_settings.language) {
    case 0:
    case 1:
        languagePart = archive + parts[0].offset;
        break;
    case 2:
        languagePart = archive + parts[1].offset;
        break;
    case 3:
        languagePart = archive + parts[2].offset;
        break;
    case 4:
        languagePart = archive + parts[3].offset;
        break;
    case 5:
        languagePart = archive + parts[4].offset;
        break;
    }
    func_0028BBE0(languagePart, (u32)mp_memory_slots.selected_slot);
    strings = (s32 *)mp_memory_slots.selected_slot;
    /* The first string starts just after the 16-byte directory entries. */
    mp_string_table_info.count = (u32)strings[0] >> 4;
    mp_string_directory = strings;
    for (index = 0; index < mp_string_table_info.count; index++) {
        strings[index * 4] += (s32)strings;
    }
}
/* localdecomp:end mp_load_front_end_assets */
