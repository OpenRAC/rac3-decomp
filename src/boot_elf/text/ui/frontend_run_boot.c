#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/frontend_run_boot.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00381250 */
typedef struct { u8 p0[4]; s32 f4; u8 p8[4]; s32 fC; u8 p10[0x14]; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C; s32 f40; } VramLayout;
typedef struct { u8 p0[0x18]; u8 *f18; u8 p1C[0x5C]; s32 f78; } FrontEndBuffers;
typedef struct { u8 p0[7]; u8 f7; u8 p8[0x1C]; s32 f24; u8 p28[0x14]; s16 f3C; u8 p3E[2]; u8 f40; u8 f41; u8 f42; u8 f43; s32 f44; u8 p48[6]; s16 f4E; u8 p50[0x1C]; s32 f6C; u8 p70[6]; s16 f76; u8 p78[0x44]; s32 fBC; u8 pC0[6]; s16 fC6; } S_1CCFD0_00381250;
typedef struct { u8 p0[0x18]; s32 f18; u8 p1C[0x14]; s32 f30; } S_16C580_00381250;
typedef struct { u8 p0[0x64C]; s32 f64C; u8 p650[0x38]; s32 f688; s32 f68C; } DiscToc;
typedef struct { s32 f0; u8 p4[0xB3]; u8 fB7; } GameSettings;
typedef struct { u8 p0[0x15C]; s32 f15C; u8 p160[4]; s32 f164; } S_142430_00381250;
typedef struct { u8 p0[0x2C]; s32 f2C; } TextTableHeader;
typedef struct { u8 p0[0x1A0]; s32 f1A0; s32 f1A4; } FrontEndPad;
typedef struct { s32 a; s32 b; } LevelSelectEntry;

extern VramLayout gs_buffer_addresses;
extern FrontEndBuffers packet_buffer_info;
extern S_1CCFD0_00381250 sound_stream_state;
extern S_16C580_00381250 D_0016C580_00381250;
extern DiscToc disc_toc;
extern GameSettings display_is_50hz;
extern S_142430_00381250 memory_card_state;
extern TextTableHeader text_table_info;
extern u8 front_end_active;
extern s32 vram_alloc_base;
extern s32 vram_alloc_ptr;
extern s32 armor_buffer;
extern s32 D_001D4B60;
extern s32 wrench_current_look;
extern s32 clank_texture_state;
extern s32 transition_load_started;
extern s32 hero_health[];
extern s32 game_mode_pending;
extern s32 game_mode;
extern s32 game_mode_previous;
extern s32 mode_frame_count;
extern s32 frame_counter_total;
extern s32 sound_def_count;
extern s32 sound_def_table;
extern u8 boot_sound_defs[];
extern void *text_table;
extern s32 boot_front_end_done;
extern unsigned long frame_timer_total;
extern s32 boot_level_select_row;
extern s32 boot_level_select_code_step;
extern s32 boot_level_select_code[2];
extern LevelSelectEntry boot_level_select_entries[1];
extern FrontEndPad *hero_pad;
extern s32 boot_demo_combo_cooldown;
extern s32 boot_gui_screen;
extern s32 boot_idle_frames;
extern s32 boot_prompt_active;
extern s32 boot_prompt_step;
extern s32 boot_prompt_frames;
extern s32 boot_movie_queue[];
extern s32 movie_play_flags;
extern s32 D_00142BA4[];
extern s32 level_pending;
extern f32 frame_load_ratio;
extern u8 level_visited[8];

/* Ps2EeAs reaches these through $gp only if it knows their size before the use. */
__asm__(".extern D_001D5750, 4");
__asm__(".extern D_001D574C, 4");
__asm__(".extern D_001D5738, 8");
__asm__(".extern D_001D5758_00381250, 8");
__asm__(".extern D_001D5680, 4");
__asm__(".extern D_001D5684, 4");
__asm__(".extern D_001D5688, 4");
__asm__(".extern D_001D568C, 4");
__asm__(".extern D_001D5690, 4");

extern void func_003A8630(void);
extern void func_003A1330(void);
extern void func_003A9050(void);
extern void boot_init(void);
extern void func_00387268(void);
extern void func_003A9108(void);
extern void func_003A9A40(void);
extern void func_0039A6E0(void);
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
extern void front_end_gui_memory_init(void);
extern s32 gui_init(void);
extern void packet_buffer_kick(void);
extern void packet_buffer_swap(void);
extern void gfx_queue_second_draw_env(void);
extern void gfx_queue_display_copy(s32);
extern void front_screen_bottom_line_draw(void);
extern void update_all_pads(void);
extern void update_boot_card_check(void);
extern s32 boot_screen_step_get(void);
extern void boot_screen_step_set(s32);
extern s32 popup_queue_push();
extern s32 popup_queue_show_next();
extern void font_select(s32);
extern void gui_update_sources(void);
extern void front_gui_update_context();
extern long packet_upload_texture(s32 src, s32 dst, s32 w, s32 h);
extern void fill_screen_rgba(s32, s32, s32, s32);
extern void save_screen_request_close(void);
extern s32 gui_screen_get(s32, s32 *);
extern s32 gui_screen_state();
extern s32 gui_screen_close(s32);
extern void *main_menu_screen();
extern void gui_screen_reset_state(void *);
extern s32 gui_screen_open(s32 arg0);
extern s32 front_sound_update(void);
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

/* Runs the boot front end: loads its data and the text for the selected language, then draws
   frames until `boot_front_end_done` is set. A button sequence opens a hidden list, probably a level
   select, whose choice is stored on exit. */
void frontend_run_boot(void) {
    u8 *data;
    u8 *dst;
    u8 *section;
    u8 *texts;
    s32 *word;
    s32 i;
    s32 state;
    s32 idx;
    s32 cooldown;
    s32 step;
    s32 handle;

    front_end_active = 1;
    boot_init();

    data = packet_buffer_info.f18 + 0x400000;
    disc_read_start((s32)data, disc_toc.f688 + disc_toc.f64C, disc_toc.f68C);
    dst = data + 0x200000;
    gfx_set_fill_color(0, 0, 0);
    gfx_put_draw_env();
    queue_clear_packet(0);
    queue_frame_setup();
    hero_health[0] = 1;
    sound_stream_state.f7 = 0;
    game_mode_pending = -2;
    game_mode = 0;
    game_mode_previous = 0;
    mode_frame_count = 0;
    frame_counter_total = 0;
    sce_gs_sync_v(0);
    display_env_apply();
    frame_counter_total = 0;
    sce_gs_sync_v(0);
    display_env_apply();
    disc_read_update(1);
    wad_decompress(data + *(s32 *)(data + 0x60), (u32)dst);
    load_level_sound_bank((s32)dst, 0);
    section = data + *(s32 *)(data + 0x58);
    sound_def_count = 0x13;
    sound_def_table = (s32)boot_sound_defs;
    dst += 0x32000;
    wad_decompress(section, (u32)dst);
    word = (s32 *)(data + 0x28);
    for (i = 5; i >= 0; i--) {
        *word -= 0x10;
        word += 2;
    }
    /* `hud_archive`, as the word after `transition_load_started`: a declared scalar goes into the jal's delay slot */
    (&transition_load_started)[1] = (s32)(data + 0x10);
    hud_load();

    section = 0;
    switch (display_is_50hz.fB7) {
    case 0:
    case 1:
        section = data + *(s32 *)(data + 0x00);
        break;
    case 2:
        section = data + *(s32 *)(data + 0x08);
        break;
    case 3:
        section = data + *(s32 *)(data + 0x10);
        break;
    case 4:
        section = data + *(s32 *)(data + 0x18);
        break;
    case 5:
        section = data + *(s32 *)(data + 0x20);
        break;
    }
    wad_decompress(section, (u32)packet_buffer_info.f18);

    texts = packet_buffer_info.f18;
    text_table_info.f2C = *(u32 *)texts >> 4;
    text_table = texts;
    for (i = 0; i < text_table_info.f2C; i++) {
        *(s32 *)(texts + i * 16) += (s32)texts;
    }
    screen_change_apply();
    front_end_gui_memory_init();
    gui_init();

    while (boot_front_end_done == 0) {
        frame_timer_total += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        packet_buffer_kick();
        packet_buffer_swap();
        gfx_queue_second_draw_env();
        gfx_queue_display_copy(1);
        front_screen_bottom_line_draw();
        gfx_put_draw_env();
        queue_clear_packet(0);
        state = game_mode;
        handle = 0;
        vram_alloc_ptr = gs_buffer_addresses.fC;
        switch (state + 1) {
        case 0:
        case 1:
            update_all_pads();
            /* `boot_level_select_row` is the highlighted row of the hidden list, negative while it is closed. */
            if (boot_level_select_row >= 0) {
                if (boot_level_select_row > 0 && (hero_pad->f1A4 & 4)) {
                    boot_level_select_row--;
                } else {
                    idx = boot_level_select_row + 1;
                    if (boot_level_select_entries[idx].a > 0 && (hero_pad->f1A4 & 8)) {
                        boot_level_select_row = idx;
                    }
                }
            } else {
                if ((hero_pad->f1A0 & 0x600) != 0x600) {
                    boot_level_select_code_step = 0;
                } else if (hero_pad->f1A4 != 0) {
                    if ((hero_pad->f1A4 & boot_level_select_code[boot_level_select_code_step]) == boot_level_select_code[boot_level_select_code_step]) {
                        boot_level_select_code_step++;
                        if (boot_level_select_code[boot_level_select_code_step] == -1) {
                            boot_level_select_row = 0;
                        }
                    } else {
                        boot_level_select_code_step = 0;
                    }
                }
            }
            if (hero_pad->f1A0 != 0 || memory_card_state.f15C >= 3 || memory_card_state.f164 >= 0) {
                boot_idle_frames = 0;
            }
            if (boot_prompt_active != 0) {
                update_boot_card_check();
            } else {
                cooldown = boot_demo_combo_cooldown;
                if (cooldown < 0) {
                    cooldown = 0;
                }
                boot_demo_combo_cooldown = --cooldown;
                if (cooldown <= 0 && (hero_pad->f1A0 & 0xF) == 0xF) {
                    boot_prompt_active = 1;
                    boot_prompt_step = 9;
                    boot_demo_combo_cooldown = 0;
                    boot_prompt_frames = 0;
                } else {
                    if (boot_screen_step_get() == 7) {
                        boot_screen_step_set(5);
                        movie_play_flags = 1;
                        boot_movie_queue[0] = 1;
                        popup_queue_push(boot_movie_queue, 0);
                        popup_queue_show_next(boot_movie_queue);
                        boot_screen_step_set(9);
                        boot_idle_frames = 0;
                    } else if (boot_idle_frames++ > 6000) {
                        if (boot_screen_step_get() == 0) {
                            boot_screen_step_set(5);
                        }
                    }
                    step = boot_screen_step_get();
                    font_select(0);
                    gui_update_sources();
                    front_gui_update_context(0);
                    switch (step) {
                    case 0:
                        packet_upload_texture((s32)(dst + 0x10), gs_buffer_addresses.f4, 0x200, 0x1A0);
                        fill_screen_rgba(0, 0, 0, 0x60);
                        break;
                    case 1:
                        boot_screen_step_set(2);
                        break;
                    case 3: {
                        unsigned long t = D_00142BA4[0];
                        if (!((t >> 6) & 1)) {
                            break;
                        }
                    }
                    case 2:
                        boot_screen_step_set(4);
                        break;
                    case 4:
                        boot_front_end_done = 1;
                        level_pending = 1;
                        boot_screen_step_set(0);
                        break;
                    case 5:
                        save_screen_request_close();
                        boot_screen_step_set(6);
                        break;
                    case 6:
                        packet_upload_texture((s32)(dst + 0x10), gs_buffer_addresses.f4, 0x200, 0x1A0);
                        fill_screen_rgba(0, 0, 0, 0x60);
                        gui_screen_get(boot_gui_screen, &handle);
                        if (handle == 0 || gui_screen_state(handle) == 0) {
                            boot_screen_step_set(7);
                        }
                        break;
                    case 7:
                        break;
                    case 10:
                        gui_screen_get(boot_gui_screen, &handle);
                        if (handle != 0 && gui_screen_state(handle) != 0) {
                            gui_screen_close(boot_gui_screen);
                        }
                        boot_screen_step_set(8);
                        break;
                    case 8:
                        gui_screen_get(boot_gui_screen, &handle);
                        if (handle == 0 || gui_screen_state(handle) == 0) {
                            gui_screen_reset_state(main_menu_screen());
                            boot_gui_screen = gui_screen_open((s32)main_menu_screen());
                            boot_screen_step_set(0);
                        }
                        boot_idle_frames = 0;
                        break;
                    case 9:
                        boot_idle_frames = 0;
                        boot_screen_step_set(10);
                        break;
                    }
                }
            }
            front_sound_update();
            if (boot_prompt_active == 0 || boot_prompt_step != 9) {
                queue_frame_setup();
                packet_set_gs_register(0x47, 0x33001);
                begin_dma_section(0);
                gui_run_deferred_calls();
                front_gui_draw_context(0);
                gui_run_deferred_calls_2();
                if (boot_level_select_row >= 0) {
                    f32 size = 32.0f;
                    s32 text = text_get(boot_level_select_entries[boot_level_select_row].b);
                    font_draw_string(size, size, 1.0f, 0x80808080, text, -1, 1.0f, 0, 0, 0x80000000, 0.0f, 0.0f);
                }
                dma_close_draw_section();
            }
            break;
        case 2:
            run_movie_session();
            break;
        case 4:
        case 5:
        case 19:
            update_all_pads();
            disc_read_update(0);
            stream_update();
            card_screen_update();
            break;
        }

        mode_frame_count++;
        front_sound_update();
        memcard_update();
        save_card_run_state();
        packet_wait_flags(1);
        frame_load_ratio = (f32)*(volatile u32 *)0x10000800 / (display_is_50hz.f0 != 0 ? 11520.0f : 9600.0f);
        set_display_registers();
        screen_change_apply();
        if (game_mode != state) {
            mode_frame_count = 0;
        }
        frame_counter_total++;
        sce_gs_sync_v(0);
    }

    if (boot_level_select_row >= 0) {
        s32 n = boot_level_select_entries[boot_level_select_row].a;
        if (level_visited[n] != 0) {
            level_pending = n;
        }
    }
    level_change();
}
/* localdecomp:end func_00381250 */
