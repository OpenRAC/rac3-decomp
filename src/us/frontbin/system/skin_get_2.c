#include "common.h"
#include "version.h"
#include "names/us/frontbin.h"
#include "structs/boot_elf_records.h"
#include "structs/system_types.h"
#include "structs/ui_types.h"
#include "structs/movie_types.h"
#include "structs/stream.h"
#include "structs/globals_save.h"
#include "structs/pad.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"

/* Adapted from the NTSC decomp, src/frontbin/37D100.c (see THIRD_PARTY_NOTICES.md). */
/* localdecomp:start func_U_0037D200 */
typedef struct {
    /* 0x00 */ s32 off;
    /* 0x04 */ s32 size;
} H_37D200;

__asm__(".extern D_U_001D5750, 4");
__asm__(".extern D_U_001D574C, 4");
__asm__(".extern D_U_001D5758, 8");
__asm__(".extern D_U_001D5738, 8");
__asm__(".extern D_U_001D5680, 4");
__asm__(".extern D_U_001D5684, 4");
__asm__(".extern D_U_001D5688, 4");
__asm__(".extern D_U_001D568C, 4");
__asm__(".extern D_U_001D5690, 4");
__asm__(".extern D_U_001D5694, 4");

extern VramLayout D_001A1ED0;
extern FrontEndBuffers D_U_00227600;
extern StreamState D_001CCFD0;
extern SkinGetView D_0016C580;
extern struct DiscToc disc_toc_us;
extern struct GameSettings D_00143950;
extern FrontendRunBootView D_00142430;
extern struct TextTableHeader D_U_00318CC0;
extern u8 front_end_active_us;
extern s32 vram_alloc_base_us;
extern s32 vram_alloc_ptr_us;
extern s32 armor_buffer_us;
extern s32 D_001D4B60;
extern s32 wrench_current_look_us;
extern s32 clank_texture_state_us;
extern u32 D_001D4B4C[2];
extern s32 hero_health_us[];
extern s32 game_mode_pending_frontbin_us;
extern s32 game_mode_us;
extern s32 game_mode_previous_us;
extern s32 mode_frame_count_us;
extern s32 frame_counter_us;
extern s32 sound_def_count_us;
extern s32 sound_def_table_us;
extern u8 boot_sound_defs_us[];
extern void *text_table_us;
extern s32 boot_front_end_done_us;
extern unsigned long frame_timer_total_us;
extern s32 boot_level_select_row_us;
extern s32 boot_level_select_code_step_us;
extern LevelSelectEntry D_U_001D5758[] __attribute__((section(".sdata")));
extern s32 D_U_001D575C[] __attribute__((section(".sdata")));
extern s32 boot_level_select_code_us[] __attribute__((section(".sdata")));
extern void *hero_pad_us;
extern s32 boot_demo_combo_cooldown_us;
extern s32 boot_gui_screen_us;
extern s32 boot_idle_frames_us;
extern s32 boot_prompt_active_us;
extern s32 boot_prompt_step_us;
extern s32 boot_prompt_frames_us;
extern s32 boot_movie_queue_us[];
extern s32 D_001D4D40;
extern s32 D_00142BA4[];
extern s32 level_pending_us;
extern f32 frame_load_ratio_us;
extern u8 level_visited_us[8];

extern void reset_buffer_upload(void);
extern void disc_callback_install(void);
extern void packet_buffers_set_size(void);
extern void init_memory_slots(void);
extern void screen_params_init(void);
extern void packet_buffers_reset(void);
extern void install_packet_dma_handlers(void);
extern void gadget_buffers_init(void);
extern s32 disc_read_start(s32, s32, s32);
extern void gfx_set_fill_color(s32, long, long);
extern void gfx_put_draw_env(void);
extern void queue_clear_packet(s32);
extern void queue_frame_setup(void);
extern s32 sce_gs_sync_v(s32);
extern void display_env_apply(void);
extern s32 disc_read_update(s32);
extern void wad_decompress(u8 *, u32);
extern void load_level_sound_bank(s32 a, s32 idx);
extern void hud_load(void);
extern void screen_change_apply(void);
extern void hud_gui_create_us(void);
extern s32 gui_init(void);
extern void packet_buffer_kick(void);
extern void packet_buffer_swap(void);
extern void gfx_queue_second_draw_env(void);
extern void gfx_queue_display_copy(s32);
extern void update_all_pads(void);
extern void front_end_message_update_us(void);
extern s32 boot_screen_step_get(void);
extern void boot_screen_step_set(s32);
extern s32 popup_queue_push();
extern s32 popup_queue_show_next();
extern void font_select(s32);
extern void gui_update_sources(void);
extern void front_gui_update_context();
extern void packet_upload_texture(u8 *, s32, s32, s32);
extern void fill_screen_rgba(s32, s32, s32, s32);
extern void save_screen_request_close(void);
extern s32 gui_screen_get(s32 arg0, s32 *arg1);
extern s32 gui_screen_state();
extern s32 gui_screen_close(s32 a);
extern void *main_menu_screen();
extern void gui_screen_reset_state(void *);
extern s32 gui_screen_open(s32 arg0);
extern s32 front_sound_update_us(void);
extern void packet_set_gs_register(s32, unsigned long);
extern void begin_dma_section(s32);
extern void gui_run_deferred_calls(void);
extern void front_gui_draw_context(s32);
extern void gui_run_deferred_calls_2(void);
extern s32 text_get(s32);
extern void font_draw_string(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);
extern void dma_close_draw_section(void);
extern void run_movie_session(void);
extern void stream_update();
extern void card_screen_update(void);
extern void memcard_update(void);
extern void save_card_run_state(void);
extern void packet_wait_flags(s32);
extern void set_display_registers(void);
extern void level_change(void);

extern s32 boot_demo_movie_wanted;
__asm__(".extern boot_demo_movie_wanted, 4");

typedef struct {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
} SkinGet2DataEntry;


/* Runs the boot front end: loads its data and the text for the selected language, then draws
   frames until `boot_front_end_done` is set. A button sequence opens a hidden list, probably a
   level select, whose choice is stored on exit. */
void frontend_run_boot_us(void) {
    struct FrontendRunBootImg *base;
    u8 *buf;
    s32 cur;
    s32 obj;

    front_end_active_us = 1;
    reset_buffer_upload();
    disc_callback_install();
    packet_buffers_set_size();
    init_memory_slots();
    vram_alloc_ptr_us = D_001A1ED0.vram_alloc;
    D_001A1ED0.unk_24 = 0;
    D_001D4B60 = -1;
    wrench_current_look_us = -1;
    vram_alloc_base_us = D_001A1ED0.vram_alloc;
    D_001A1ED0.unk_28 = 0x60000;
    clank_texture_state_us = -1;
    D_0016C580.unk_30 = -1;
    D_001CCFD0.unk_40[1] = 0;
    D_001CCFD0.unk_40[2] = 0;
    D_001A1ED0.unk_2C = 0x70000;
    D_001A1ED0.unk_30 = 0xB0000;
    D_001CCFD0.voice_request = -1;
    D_001A1ED0.unk_34 = 0xF0000;
    D_001A1ED0.unk_38 = 0x160000;
    D_001A1ED0.unk_3C = 0x1D0000;
    D_001CCFD0.unk_40[3] = 0;
    D_001CCFD0.channels[0].handle = 0;
    armor_buffer_us = D_U_00227600.unk_78;
    D_0016C580.unk_18 = -1;
    D_001CCFD0.channels[0].state = 0;
    D_001CCFD0.channels[1].handle = 0;
    D_001CCFD0.queued_track = -1;
    D_001CCFD0.unk_40[0] = 0x20;
    D_001CCFD0.channels[1].state = 0;
    D_001A1ED0.unk_40 = 0x1E0000;
    D_001CCFD0.channels[3].handle = 0;
    D_001CCFD0.channels[3].state = 0;
    screen_params_init();
    packet_buffers_reset();
    install_packet_dma_handlers();
    gadget_buffers_init();
    base = D_U_00227600.texts + 0x400000;
    disc_read_start((s32)base, disc_toc_us.unk_688 + disc_toc_us.base_64C, disc_toc_us.unk_68C);
    buf = base->unk_200000;
    gfx_set_fill_color(0, 0, 0);
    gfx_put_draw_env();
    queue_clear_packet(0);
    queue_frame_setup();
    hero_health_us[0] = 1;
    D_001CCFD0.suspended = 0;
    game_mode_pending_frontbin_us = -2;
    game_mode_us = 0;
    game_mode_previous_us = 0;
    mode_frame_count_us = 0;
    frame_counter_us = 0;
    sce_gs_sync_v(0);
    display_env_apply();
    frame_counter_us = 0;
    sce_gs_sync_v(0);
    display_env_apply();
    disc_read_update(1);
    wad_decompress((u8 *)base + base->unk_60, (u32)buf);
    load_level_sound_bank((s32)buf, 0);
    sound_def_count_us = 0x13;
    sound_def_table_us = (s32)boot_sound_defs_us;
    buf += 0x32000;
    wad_decompress((u8 *)base + base->unk_58, (u32)buf);
    {
        s32 i;
        for (i = 5; i < 11; i++) {
            ((H_37D200 *)base)[i].off -= 0x10;
        }
    }
    D_001D4B4C[1] = (u32)(&base->unk_10);
    hud_load();
    {
        u8 *p = 0;
        switch (D_00143950.language) {
        case 0:
        case 1:
            p = (u8 *)base + BY_VERSION(base->buffer, base->buffer, base->unk_08);
            break;
        case 2:
            p = (u8 *)base + base->unk_08;
            break;
        case 3:
            p = (u8 *)base + base->unk_10;
            break;
        case 4:
            p = (u8 *)base + base->unk_18;
            break;
        case 5:
            p = (u8 *)base + base->unk_20;
            break;
        }
        wad_decompress(p, (u32)D_U_00227600.texts);
    }
    {
        u8 *q = D_U_00227600.texts;
        s32 i;
        u32 n = *(u32 *)q >> 4;
        text_table_us = q;
        D_U_00318CC0.unk_2C = n;
        for (i = 0; i < D_U_00318CC0.unk_2C; i++) {
            ((SkinGet2DataEntry *)q)[i].unk_00 += (u32)q;
        }
    }
    screen_change_apply();
    hud_gui_create_us();
    gui_init();
    while (boot_front_end_done_us == 0) {
        frame_timer_total_us += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        packet_buffer_kick();
        packet_buffer_swap();
        gfx_queue_second_draw_env();
        gfx_queue_display_copy(1);
        gfx_put_draw_env();
        queue_clear_packet(0);
        cur = game_mode_us;
        obj = 0;
        vram_alloc_ptr_us = D_001A1ED0.vram_alloc;
        switch (cur) {
        case -1:
        case 0:
            update_all_pads();
            if (boot_level_select_row_us >= 0) {
                if (boot_level_select_row_us > 0 && (((struct Pad *)hero_pad_us)->pressed & 4)) {
                    boot_level_select_row_us = boot_level_select_row_us - 1;
                } else {
                    s32 n = boot_level_select_row_us + 1;
                    if (D_U_001D5758[n].a > 0 && (((struct Pad *)hero_pad_us)->pressed & 8)) {
                        boot_level_select_row_us = n;
                    }
                }
            } else {
                struct Pad *pad = hero_pad_us;
                if ((pad->held & 0x600) == 0x600) {
                    if (pad->pressed != 0) {
                        s32 k = boot_level_select_code_step_us;
                        if ((pad->pressed & boot_level_select_code_us[k]) == boot_level_select_code_us[k]) {
                            boot_level_select_code_step_us = k + 1;
                            if (boot_level_select_code_us[k + 1] == -1) {
                                boot_level_select_row_us = 0;
                            }
                        } else {
                            boot_level_select_code_step_us = 0;
                        }
                    }
                } else {
                    boot_level_select_code_step_us = 0;
                }
            }
            if (((struct Pad *)hero_pad_us)->held != 0 || D_00142430.unk_15C >= 3 || D_00142430.unk_164 >= 0) {
                boot_idle_frames_us = 0;
            }
            if (boot_prompt_active_us != 0) {
                front_end_message_update_us();
            } else {
#ifndef VERSION_KR
                s32 t = boot_demo_combo_cooldown_us;
                if (t < 0) t = 0;
                t = t - 1;
                boot_demo_combo_cooldown_us = t;
                if (t <= 0 && (((struct Pad *)hero_pad_us)->held & 0xF) == 0xF) {
#ifdef VERSION_JP
                    /* Holding all four shoulder buttons plays movie 0x20 at once. */
                    boot_demo_combo_cooldown_us = 180;
                    boot_demo_movie_wanted = 1;
                    boot_screen_step_set(5);
#else
                    boot_prompt_active_us = 1;
                    boot_prompt_step_us = 9;
                    boot_demo_combo_cooldown_us = 0;
                    boot_prompt_frames_us = 0;
#endif
                } else
#endif
                {
                    s32 st;
                    if (boot_screen_step_get() == 7) {
                        boot_screen_step_set(5);
                        D_001D4D40 = 1;
#ifdef VERSION_JP
                        if (boot_demo_movie_wanted != 0) {
                            boot_demo_movie_wanted = 0;
                            boot_movie_queue_us[0] = 0;
                            popup_queue_push(boot_movie_queue_us, 0x20);
                        } else {
                            boot_movie_queue_us[0] = 1;
                            popup_queue_push(boot_movie_queue_us, 0);
                        }
#else
                        boot_movie_queue_us[0] = 1;
                        popup_queue_push(boot_movie_queue_us, 0);
#endif
                        popup_queue_show_next(boot_movie_queue_us);
                        boot_screen_step_set(9);
                        boot_idle_frames_us = 0;
#ifdef VERSION_JP
                        boot_demo_combo_cooldown_us = 180;
#endif
                    } else if (boot_idle_frames_us++ > 0x1C20 && boot_screen_step_get() == 0) {
                        boot_screen_step_set(5);
                    }
                    st = boot_screen_step_get();
                    font_select(0);
                    gui_update_sources();
                    front_gui_update_context(0);
                    switch (st) {
                    case 0:
                        packet_upload_texture(buf + 0x10, D_001A1ED0.unk_04, 0x200, 0x1A0);
                        fill_screen_rgba(0, 0, 0, 0x60);
                        break;
                    case 1:
                        boot_screen_step_set(2);
                        break;
                    case 3:
                        {
                            unsigned long t = D_00142BA4[0];
                            if (!((t >> 6) & 1)) break;
                        }
                    case 2:
                        boot_screen_step_set(4);
                        break;
                    case 4:
                        boot_front_end_done_us = 1;
                        level_pending_us = 1;
                        boot_screen_step_set(0);
                        break;
                    case 5:
                        save_screen_request_close();
                        boot_screen_step_set(6);
                        break;
                    case 6:
                        packet_upload_texture(buf + 0x10, D_001A1ED0.unk_04, 0x200, 0x1A0);
                        fill_screen_rgba(0, 0, 0, 0x60);
                        gui_screen_get(boot_gui_screen_us, &obj);
                        if (obj == 0 || gui_screen_state(obj) == 0) {
                            boot_screen_step_set(7);
                        }
                        break;
                    case 10:
                        gui_screen_get(boot_gui_screen_us, &obj);
                        if (obj != 0 && gui_screen_state(obj) != 0) {
                            gui_screen_close(boot_gui_screen_us);
                        }
                        boot_screen_step_set(8);
                        break;
                    case 8:
                        gui_screen_get(boot_gui_screen_us, &obj);
                        if (obj == 0 || gui_screen_state(obj) == 0) {
                            gui_screen_reset_state(main_menu_screen());
                            boot_gui_screen_us = gui_screen_open((s32)main_menu_screen());
                            boot_screen_step_set(0);
                        }
                        boot_idle_frames_us = 0;
#ifdef VERSION_JP
                        boot_demo_combo_cooldown_us = 180;
#endif
                        break;
                    case 9:
                        boot_idle_frames_us = 0;
#ifdef VERSION_JP
                        boot_demo_combo_cooldown_us = 180;
#endif
                        boot_screen_step_set(10);
                        break;
                    case 7:
                        break;
                    }
                }
            }
            front_sound_update_us();
            if (boot_prompt_active_us == 0 || boot_prompt_step_us != 9) {
                queue_frame_setup();
                packet_set_gs_register(0x47, 0x33001);
                begin_dma_section(0);
                gui_run_deferred_calls();
                front_gui_draw_context(0);
                gui_run_deferred_calls_2();
                if (boot_level_select_row_us >= 0) {
                    f32 s = 32.0f;
                    s32 r = text_get(D_U_001D575C[boot_level_select_row_us * 2]);
                    font_draw_string(s, s, 1.0f, 0x80808080, r, -1, 1.0f, 0, 0, 0x80000000, 0.0f, 0.0f);
                }
                dma_close_draw_section();
            }
            break;
        case 1:
            run_movie_session();
            break;
        case 3:
        case 4:
        case 18:
            update_all_pads();
            disc_read_update(0);
            stream_update();
            card_screen_update();
            break;
        }
        mode_frame_count_us++;
        front_sound_update_us();
        memcard_update();
        save_card_run_state();
        packet_wait_flags(1);
        {
            frame_load_ratio_us = (f32)*(volatile u32 *)0x10000800 / (D_00143950.pal != 0 ? 11520.0f : 9600.0f);
        }
        set_display_registers();
        screen_change_apply();
        if (game_mode_us != cur) {
            mode_frame_count_us = 0;
        }
        frame_counter_us++;
        sce_gs_sync_v(0);
    }
    if (boot_level_select_row_us >= 0) {
        s32 v = D_U_001D5758[boot_level_select_row_us].a;
        if (level_visited_us[v] != 0) {
            level_pending_us = v;
        }
    }
    level_change();
}
/* localdecomp:end func_U_0037D200 */
