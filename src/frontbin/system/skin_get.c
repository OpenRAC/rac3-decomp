#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/skin_get.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00381140 */
extern void exec_disc_program(s32, s32);

/* Calls `exec_disc_program` with both arguments zero. */
void func_00381140(void) {
    exec_disc_program(0, 0);
}
/* localdecomp:end func_00381140 */

/* localdecomp:start func_00381160 */
extern void func_003BB7B0(s32);
extern void card_set_buffer(void *);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern u8 front_end_card_buffer[];

/* Calls func_003BB7B0(1), passes `front_end_card_buffer` to `card_set_buffer`, then asks for game mode 0x12 with
   argument 7, keeping the current mode on the mode stack. */
void func_00381160(void) {
    func_003BB7B0(1);
    card_set_buffer(front_end_card_buffer);
    game_mode_push(0x12, 1, 7, 0, 0);
}
/* localdecomp:end func_00381160 */

/* localdecomp:start func_003811A0 */
extern void func_003BB7B0(s32);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);

/* Calls func_003BB7B0(1), then asks for game mode 0x12 with argument 8, keeping the current mode
   on the mode stack. */
void func_003811A0(void) {
    func_003BB7B0(1);
    game_mode_push(0x12, 1, 8, 0, 0);
}
/* localdecomp:end func_003811A0 */

/* localdecomp:start func_003811D8 */
/* Empty function. */
s32 func_003811D8(void) {
}
/* localdecomp:end func_003811D8 */

LINKER_REMNANT("asm/remnants", func_003811E0);

/* localdecomp:start func_003811E8 */
typedef struct {
    u8 pad[0x84];
    s32 f84;
} PacketBufferInfo;
extern PacketBufferInfo memory_regions;
extern s32 gui_memory_map;
extern s32 game_settings_003811E8[];
extern s32 func_0011A264(s32, s32, s32);
extern s32 operator_new_placement(s32, s32);
extern void * gui_memory_map_construct();
extern void gui_set_aspect_mode(s32);
/* Fills the 256 KB buffer at `memory_regions`+0x84 with 0xCD, has `gui_memory_map_construct` set up its structure
   in it and stores the result in `gui_memory_map`, then passes the first word of `game_settings` (probably
   the 50 Hz flag) to `gui_set_aspect_mode`, which sets screen scale factors. */
void front_end_gui_memory_init(void) {
    func_0011A264(memory_regions.f84, 0xCD, 0x40000);
    gui_memory_map = (s32)gui_memory_map_construct(operator_new_placement(0x24F10, memory_regions.f84), 0x40000);
    gui_set_aspect_mode(game_settings_003811E8[0]);
}
/* localdecomp:end func_003811E8 */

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

extern VramLayout front_vram_layout_00381250;
extern FrontEndBuffers memory_regions_00381250;
extern S_1CCFD0_00381250 stream_state_00381250;
extern S_16C580_00381250 D_0016C580_00381250;
extern DiscToc disc_toc_00381250;
extern GameSettings game_settings_00381250;
extern S_142430_00381250 memory_card_state_00381250;
extern TextTableHeader text_table_header_00381250;
extern u8 front_end_active;
extern s32 front_vram_free_start;
extern s32 front_vram_next_free;
extern s32 armor_buffer;
extern s32 D_001D4B60;
extern s32 wrench_current_look;
extern s32 clank_texture_state;
extern s32 transition_load_started;
extern s32 hero_health[];
extern s32 game_mode_pending;
extern s32 game_mode;
extern s32 front_game_mode_previous;
extern s32 mode_frame_count;
extern s32 frame_counter;
extern s32 level_sound_count;
extern s32 sound_def_table;
extern u8 D_0031CCD0[];
extern void *text_table;
extern s32 front_end_exit_requested;
extern unsigned long timer_ticks_total;
extern s32 level_select_row;
extern s32 level_select_code_position;
extern s32 level_select_code_buttons[2];
extern LevelSelectEntry level_select_entries_00381250[1];
extern FrontEndPad *pad_player_00381250;
extern s32 front_end_combo_cooldown;
extern s32 front_end_menu_screen;
extern s32 front_end_idle_frames;
extern s32 front_end_message_active;
extern s32 front_end_message_step;
extern s32 front_end_message_frames;
extern s32 popup_queue[];
extern s32 movie_play_flags;
extern s32 D_00142BA4[];
extern s32 level_requested;
extern f32 frame_time_fraction;
extern u8 level_visited_flags[8];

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
extern void front_end_gui_memory_init(void);
extern s32 gui_init(void);
extern void packet_buffer_kick(void);
extern void packet_buffer_swap(void);
extern void gfx_queue_second_draw_env(void);
extern void gfx_queue_display_copy(s32);
extern void front_screen_bottom_line_draw(void);
extern void update_all_pads(void);
extern void front_end_message_update(void);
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
extern void font_draw_string_00381250(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);
extern void dma_close_draw_section(void);
extern void run_movie_session(void);
extern void stream_update();
extern void card_screen_update(void);
extern void memcard_update(void);
extern void save_card_run_state(void);
extern void packet_wait_flags(s32);
extern void set_display_registers(void);
extern void level_change(void);

/* Runs the front end: loads its data and the text for the selected language, then updates and
   draws one frame at a time until `front_end_exit_requested` is set, and changes level on the way out. Holding
   two buttons and entering a sequence opens a hidden list, probably a level select, and holding
   all four shoulder buttons starts the message screen of `front_end_message_update`. */
void front_end_run(void) {
    u8 *data;
    u8 *work;
    u8 *section;
    u8 *texts;
    s32 *word;
    s32 i;
    s32 mode_at_start;
    s32 next_row;
    s32 cooldown;
    s32 step;
    s32 entry;

    front_end_active = 1;
    reset_buffer_upload();
    disc_callback_install();
    packet_buffers_set_size();
    init_memory_slots();

    front_vram_next_free = front_vram_layout_00381250.fC;
    front_vram_free_start = front_vram_layout_00381250.fC;
    front_vram_layout_00381250.f28 = 0x60000;
    front_vram_layout_00381250.f2C = 0x70000;
    front_vram_layout_00381250.f30 = 0xB0000;
    front_vram_layout_00381250.f34 = 0xF0000;
    front_vram_layout_00381250.f38 = 0x160000;
    front_vram_layout_00381250.f3C = 0x1D0000;
    front_vram_layout_00381250.f24 = 0;
    clank_texture_state = wrench_current_look = D_001D4B60 = -1;
    D_0016C580_00381250.f30 = -1;
    armor_buffer = memory_regions_00381250.f78;
    D_0016C580_00381250.f18 = -1;
    stream_state_00381250.f24 = -1;
    stream_state_00381250.f3C = -1;
    stream_state_00381250.f41 = 0;
    stream_state_00381250.f42 = 0;
    stream_state_00381250.f43 = 0;
    stream_state_00381250.f44 = 0;
    stream_state_00381250.f4E = 0;
    stream_state_00381250.f6C = 0;
    stream_state_00381250.f76 = 0;
    stream_state_00381250.fBC = 0;
    stream_state_00381250.fC6 = 0;
    front_vram_layout_00381250.f40 = 0x1E0000;
    stream_state_00381250.f40 = 0x20;
    screen_params_init();
    packet_buffers_reset();
    install_packet_dma_handlers();
    gadget_buffers_init();

    data = memory_regions_00381250.f18 + 0x400000;
    disc_read_start((s32)data, disc_toc_00381250.f688 + disc_toc_00381250.f64C, disc_toc_00381250.f68C);
    work = data + 0x200000;
    gfx_set_fill_color(0, 0, 0);
    gfx_put_draw_env();
    queue_clear_packet(0);
    queue_frame_setup();
    hero_health[0] = 1;
    stream_state_00381250.f7 = 0;
    game_mode_pending = -2;
    game_mode = 0;
    front_game_mode_previous = 0;
    mode_frame_count = 0;
    frame_counter = 0;
    sce_gs_sync_v(0);
    display_env_apply();
    frame_counter = 0;
    sce_gs_sync_v(0);
    display_env_apply();
    disc_read_update(1);
    wad_decompress(data + *(s32 *)(data + 0x60), (u32)work);
    load_level_sound_bank((s32)work, 0);
    section = data + *(s32 *)(data + 0x58);
    level_sound_count = 0x13;
    sound_def_table = (s32)D_0031CCD0;
    work += 0x32000;
    wad_decompress(section, (u32)work);
    word = (s32 *)(data + 0x28);
    for (i = 5; i >= 0; i--) {
        *word -= 0x10;
        word += 2;
    }
    /* `front_level_archive`, as the word after `transition_load_started`: a declared scalar goes into the jal's delay slot */
    (&transition_load_started)[1] = (s32)(data + 0x10);
    hud_load();

    section = 0;
    switch (game_settings_00381250.fB7) {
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
    wad_decompress(section, (u32)memory_regions_00381250.f18);

    texts = memory_regions_00381250.f18;
    text_table_header_00381250.f2C = *(u32 *)texts >> 4;
    text_table = texts;
    for (i = 0; i < text_table_header_00381250.f2C; i++) {
        *(s32 *)(texts + i * 16) += (s32)texts;
    }
    screen_change_apply();
    front_end_gui_memory_init();
    gui_init();

    while (front_end_exit_requested == 0) {
        timer_ticks_total += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        packet_buffer_kick();
        packet_buffer_swap();
        gfx_queue_second_draw_env();
        gfx_queue_display_copy(1);
        front_screen_bottom_line_draw();
        gfx_put_draw_env();
        queue_clear_packet(0);
        mode_at_start = game_mode;
        entry = 0;
        front_vram_next_free = front_vram_layout_00381250.fC;
        switch (mode_at_start + 1) {
        case 0:
        case 1:
            update_all_pads();
            /* `level_select_row` is the highlighted row of the hidden list, negative while it is closed. */
            if (level_select_row >= 0) {
                if (level_select_row > 0 && (pad_player_00381250->f1A4 & 4)) {
                    level_select_row--;
                } else {
                    next_row = level_select_row + 1;
                    if (level_select_entries_00381250[next_row].a > 0 && (pad_player_00381250->f1A4 & 8)) {
                        level_select_row = next_row;
                    }
                }
            } else {
                if ((pad_player_00381250->f1A0 & 0x600) != 0x600) {
                    level_select_code_position = 0;
                } else if (pad_player_00381250->f1A4 != 0) {
                    if ((pad_player_00381250->f1A4 & level_select_code_buttons[level_select_code_position]) == level_select_code_buttons[level_select_code_position]) {
                        level_select_code_position++;
                        if (level_select_code_buttons[level_select_code_position] == -1) {
                            level_select_row = 0;
                        }
                    } else {
                        level_select_code_position = 0;
                    }
                }
            }
            if (pad_player_00381250->f1A0 != 0 || memory_card_state_00381250.f15C >= 3 || memory_card_state_00381250.f164 >= 0) {
                front_end_idle_frames = 0;
            }
            if (front_end_message_active != 0) {
                front_end_message_update();
            } else {
                cooldown = front_end_combo_cooldown;
                if (cooldown < 0) {
                    cooldown = 0;
                }
                front_end_combo_cooldown = --cooldown;
                if (cooldown <= 0 && (pad_player_00381250->f1A0 & 0xF) == 0xF) {
                    front_end_message_active = 1;
                    front_end_message_step = 9;
                    front_end_combo_cooldown = 0;
                    front_end_message_frames = 0;
                } else {
                    if (boot_screen_step_get() == 7) {
                        boot_screen_step_set(5);
                        movie_play_flags = 1;
                        popup_queue[0] = 1;
                        popup_queue_push(popup_queue, 0);
                        popup_queue_show_next(popup_queue);
                        boot_screen_step_set(9);
                        front_end_idle_frames = 0;
                    } else if (front_end_idle_frames++ > 6000) {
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
                        packet_upload_texture((s32)(work + 0x10), front_vram_layout_00381250.f4, 0x200, 0x1A0);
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
                        front_end_exit_requested = 1;
                        level_requested = 1;
                        boot_screen_step_set(0);
                        break;
                    case 5:
                        save_screen_request_close();
                        boot_screen_step_set(6);
                        break;
                    case 6:
                        packet_upload_texture((s32)(work + 0x10), front_vram_layout_00381250.f4, 0x200, 0x1A0);
                        fill_screen_rgba(0, 0, 0, 0x60);
                        gui_screen_get(front_end_menu_screen, &entry);
                        if (entry == 0 || gui_screen_state(entry) == 0) {
                            boot_screen_step_set(7);
                        }
                        break;
                    case 7:
                        break;
                    case 10:
                        gui_screen_get(front_end_menu_screen, &entry);
                        if (entry != 0 && gui_screen_state(entry) != 0) {
                            gui_screen_close(front_end_menu_screen);
                        }
                        boot_screen_step_set(8);
                        break;
                    case 8:
                        gui_screen_get(front_end_menu_screen, &entry);
                        if (entry == 0 || gui_screen_state(entry) == 0) {
                            gui_screen_reset_state(main_menu_screen());
                            front_end_menu_screen = gui_screen_open((s32)main_menu_screen());
                            boot_screen_step_set(0);
                        }
                        front_end_idle_frames = 0;
                        break;
                    case 9:
                        front_end_idle_frames = 0;
                        boot_screen_step_set(10);
                        break;
                    }
                }
            }
            front_sound_update();
            if (front_end_message_active == 0 || front_end_message_step != 9) {
                queue_frame_setup();
                packet_set_gs_register(0x47, 0x33001);
                begin_dma_section(0);
                gui_run_deferred_calls();
                front_gui_draw_context(0);
                gui_run_deferred_calls_2();
                if (level_select_row >= 0) {
                    f32 size = 32.0f;
                    s32 text = text_get(level_select_entries_00381250[level_select_row].b);
                    font_draw_string_00381250(size, size, 1.0f, 0x80808080, text, -1, 1.0f, 0, 0, 0x80000000, 0.0f, 0.0f);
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
        /* The timer count as a fraction of one frame; the two divisors are probably the 50 Hz
           and 60 Hz frame lengths. */
        frame_time_fraction = (f32)*(volatile u32 *)0x10000800 / (game_settings_00381250.f0 != 0 ? 11520.0f : 9600.0f);
        set_display_registers();
        screen_change_apply();
        if (game_mode != mode_at_start) {
            mode_frame_count = 0;
        }
        frame_counter++;
        sce_gs_sync_v(0);
    }

    if (level_select_row >= 0) {
        s32 choice = level_select_entries_00381250[level_select_row].a;
        if (level_visited_flags[choice] != 0) {
            level_requested = choice;
        }
    }
    level_change();
}
/* localdecomp:end func_00381250 */

extern s32 func_0011A264(s32, s32, s32);
extern s32 operator_new_placement(s32, s32);
extern void * gui_memory_map_construct();
extern s32 gui_memory_map;
extern PacketBufferInfo memory_regions;
extern s32 memory_regions_0037D1A8[];
extern s32 gui_memory_map_0037D1A8[];
extern void func_11A264(s32, s32, s32);
extern s32 operator_new_placement(s32, s32);
extern void * gui_memory_map_construct();
typedef struct { u8 p0[4]; s32 f4; u8 p8[4]; s32 fC; u8 p10[0x14]; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C; s32 f40; } BootGsBufferLayout;
typedef struct { u8 p0[0x18]; u8 *f18; u8 p1C[0x5C]; s32 f78; } BootMemoryBuffers;
typedef struct { u8 p0[7]; u8 f7; u8 p8[0x1C]; s32 f24; u8 p28[0x14]; s16 f3C; u8 p3E[2]; u8 f40; u8 f41; u8 f42; u8 f43; s32 f44; u8 p48[6]; s16 f4E; u8 p50[0x1C]; s32 f6C; u8 p70[6]; s16 f76; u8 p78[0x44]; s32 fBC; u8 pC0[6]; s16 fC6; } BootMusicState;
typedef struct { u8 p0[0x18]; s32 f18; u8 p1C[0x14]; s32 f30; } S_16C580_37D200;
typedef struct { u8 p0[0x64C]; s32 f64C; u8 p650[0x38]; s32 f688; s32 f68C; } BootDiscToc;
typedef struct { s32 f0; u8 p4[0xB3]; u8 fB7; } BootRegionSettings;
typedef struct { u8 p0[0x15C]; s32 f15C; u8 p160[4]; s32 f164; } S_142430_37D200;
typedef struct { u8 p0[0x2C]; s32 f2C; } TextTableInfo;
typedef struct { u8 p0[0x1A0]; s32 f1A0; s32 f1A4; } BootPadButtons;
typedef struct { s32 a; s32 b; } BootLevelSelectEntry;
typedef struct { s32 off; s32 size; } H_37D200;
extern BootGsBufferLayout front_vram_layout;
extern BootMemoryBuffers memory_regions_0037D200;
extern BootMusicState stream_state;
extern S_16C580_37D200 D_0016C580;
extern BootDiscToc disc_toc;
extern BootRegionSettings game_settings;
extern S_142430_37D200 memory_card_state;
extern TextTableInfo text_table_header_0037D200;
extern u8 front_end_active;
extern s32 front_vram_free_start;
extern s32 front_vram_next_free;
extern s32 armor_buffer;
extern s32 D_001D4B60;
extern s32 wrench_current_look;
extern s32 clank_texture_state;
extern void *front_level_archive;
extern s32 hero_health[];
extern s32 game_mode_pending;
extern s32 game_mode;
extern s32 front_game_mode_previous;
extern s32 mode_frame_count;
extern s32 frame_counter;
extern s32 level_sound_count;
extern s32 sound_def_table;
extern u8 D_0031CCD0[];
extern void *text_table;
extern s32 front_end_exit_requested;
extern unsigned long timer_ticks_total;
extern s32 level_select_row;
extern s32 level_select_code_position;
extern BootLevelSelectEntry level_select_entries[1];
extern s32 D_001D575C[2];
extern s32 level_select_code_buttons[2];
extern void *pad_player;
extern s32 front_end_combo_cooldown;
extern s32 front_end_menu_screen;
extern s32 front_end_idle_frames;
extern s32 front_end_message_active;
extern s32 front_end_message_step;
extern s32 front_end_message_frames;
extern s32 popup_queue[];
extern s32 movie_play_flags;
extern s32 D_00142BA4[];
extern s32 level_requested;
extern f32 frame_time_fraction;
extern u8 level_visited_flags[8];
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
extern void packet_buffer_kick(void);
extern void packet_buffer_swap(void);
extern void gfx_queue_second_draw_env(void);
extern void gfx_queue_display_copy(s32);
extern void update_all_pads(void);
extern void front_end_message_update(void);
extern s32 boot_screen_step_get(void);
extern void boot_screen_step_set(s32);
extern s32 popup_queue_push();
extern s32 popup_queue_show_next();
extern void font_select(s32);
extern void gui_update_sources(void);
extern void front_gui_update_context();
extern void packet_upload_texture_0037D200(u8 *, s32, s32, s32);
extern void fill_screen_rgba(s32, s32, s32, s32);
extern void save_screen_request_close(void);
extern s32 gui_screen_get(s32 arg0, s32 *arg1);
extern s32 gui_screen_state();
extern s32 gui_screen_close(s32 a);
extern void *main_menu_screen();
extern void gui_screen_reset_state(void *);
extern s32 gui_screen_open(s32 arg0);
extern void packet_set_gs_register(s32, unsigned long);
extern void begin_dma_section(s32);
extern void gui_run_deferred_calls(void);
extern void front_gui_draw_context(s32);
extern void gui_run_deferred_calls_2(void);
extern s32 text_get(s32);
extern void font_draw_string_0037D200(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);
extern void dma_close_draw_section(void);
extern void run_movie_session(void);
extern void stream_update();
extern void card_screen_update(void);
extern void memcard_update(void);
extern void save_card_run_state(void);
extern void packet_wait_flags(s32);
extern void set_display_registers(void);

/* localdecomp:start func_00381C88 */
/* Returns 0. */
s32 func_00381C88(void) {
    return 0;
}
/* localdecomp:end func_00381C88 */

/* localdecomp:start func_00381C90 */
/* Empty function. */
s32 func_00381C90(void) {
}
/* localdecomp:end func_00381C90 */

/* localdecomp:start func_00381C98 */
/* Empty function. */
s32 func_00381C98(void) {
}
/* localdecomp:end func_00381C98 */

/* localdecomp:start func_00381CA0 */
/* Empty function. */
s32 func_00381CA0(void) {
}
/* localdecomp:end func_00381CA0 */

/* localdecomp:start func_00381CA8 */
/* Empty function. */
s32 func_00381CA8(void) {
}
/* localdecomp:end func_00381CA8 */

/* localdecomp:start func_00381CB0 */
extern u8 skin_worn[];
/* Returns the byte at `skin_worn`: the worn armor skin, 0 for none. */
u8 skin_get(void) {
    return skin_worn[0];
}
/* localdecomp:end func_00381CB0 */

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
/* localdecomp:start func_00381CC0 */
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
__asm__(".extern D_001D9898, 4");
__asm__(".extern D_001D9880, 8");
extern s32 gui_empty_screen_ready;
extern s32 gui_empty_screen[2];
/* Returns the object at `gui_empty_screen`, initializing it with `gui_screen_init` (no callbacks) on the
   first call. */
s32 *gui_empty_screen_get(void) {
    if (gui_empty_screen_ready == 0) {
        gui_screen_init(gui_empty_screen, 0, 0, 0, 0, 0);
        gui_empty_screen_ready = 1;
    }
    return gui_empty_screen;
}
/* localdecomp:end func_00381CC0 */

/* localdecomp:start func_00381D08 */
extern s32 * gui_empty_screen_get();
/* Makes sure the object at `gui_empty_screen` is initialized. */
void gui_empty_screen_ensure(void) {
    gui_empty_screen_get();
}
/* localdecomp:end func_00381D08 */

LINKER_REMNANT("asm/remnants", func_00381D28);

/* localdecomp:start func_00381D30 */
/* Empty function. */
s32 func_00381D30(void) {
}
/* localdecomp:end func_00381D30 */

/* localdecomp:start func_00381D38 */
/* Empty function. */
s32 func_00381D38(void) {
}
/* localdecomp:end func_00381D38 */

/* localdecomp:start func_00381D40 */
/* Empty function. */
s32 func_00381D40(void) {
}
/* localdecomp:end func_00381D40 */

/* localdecomp:start func_00381D48 */
/* Returns 0. */
s32 func_00381D48(void) {
    return 0;
}
/* localdecomp:end func_00381D48 */

/* localdecomp:start func_00381D50 */
/* Returns 0. */
s32 func_00381D50(void) {
    return 0;
}
/* localdecomp:end func_00381D50 */

/* localdecomp:start func_00381D58 */
/* Empty function. */
s32 func_00381D58(void) {
}
/* localdecomp:end func_00381D58 */

/* localdecomp:start func_00381D60 */
/* Empty function. */
s32 func_00381D60(void) {
}
/* localdecomp:end func_00381D60 */

/* localdecomp:start func_00381D68 */
/* Empty function. */
s32 func_00381D68(void) {
}
/* localdecomp:end func_00381D68 */

/* localdecomp:start func_00381D70 */
/* Empty function. */
s32 func_00381D70(void) {
}
/* localdecomp:end func_00381D70 */

/* localdecomp:start func_00381D78 */
/* Returns 0. */
s32 func_00381D78(void) {
    return 0;
}
/* localdecomp:end func_00381D78 */

/* localdecomp:start func_00381D80 */
/* Returns 1. */
s32 func_00381D80(void) {
    return 1;
}
/* localdecomp:end func_00381D80 */

typedef struct { u8 p0[0xAD]; u8 bAD; } S_143950_37DD30;
typedef struct { u8 p0[0x15C]; s32 f15C; u8 p160[4]; s32 f164; s32 f168; } S_142430_37DD30;
extern S_143950_37DD30 game_settings_00381D88;
extern S_142430_37DD30 memory_card_state_00381D88;
extern s32 front_end_message_active;
extern s32 front_end_message_step;
extern s32 front_end_message_frames;
extern s32 popup_queue[];
extern s32 movie_play_flags;
extern void font_select(s32);
extern void boot_screen_step_set(s32);
extern s32 popup_queue_push();
extern s32 popup_queue_show_next();
extern s32 text_get(s32);
extern void font_set_window_forward(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
/* localdecomp:start func_00381D88 */
__asm__(".extern D_001D568C, 4");
__asm__(".extern D_001D5690, 4");
__asm__(".extern D_001D5694, 4");
extern void front_end_exec_program(void);
extern void text_box_draw(s32, long, s32, s32, unsigned long, s32, f32, f32);
/* Updates one frame of a message screen, stepped by `front_end_message_step`. In step 9 it draws text 0x1700,
   fading in and out on a frame counter, and after 150 frames calls `front_end_exec_program`, which probably
   starts another program; steps 7 and 8 queue a message and then leave the screen. */
void front_end_message_update(void) {
    s16 text_box[16];
    s32 color;
    if (front_end_message_frames < 0x4B) color = (front_end_message_frames - 0xC) * 0xE0 / 0x19;
    else color = (0x8A - front_end_message_frames) * 0xE0 / 0x19;
    if (color < 0) color = 0;
    if (color > 0xE0) color = 0xE0;
    front_end_message_frames++;
    color = (color | (((color << 16) | 0x80000000) | (color << 8)));
    font_select(1);
    switch (front_end_message_step) {
    case 7:
        movie_play_flags = 0;
        if (game_settings_00381D88.bAD != 0) popup_queue_push(popup_queue, 0x1D);
        else popup_queue_push(popup_queue, 0x1F);
        popup_queue[0] = 4;
        popup_queue_show_next(popup_queue);
        front_end_message_frames = 0;
        front_end_message_step = 8;
        break;
    case 8:
        front_end_message_active = 0;
        boot_screen_step_set(10);
        if (memory_card_state_00381D88.f15C == 2 && memory_card_state_00381D88.f164 < 0) {
            memory_card_state_00381D88.f168 = 0;
            memory_card_state_00381D88.f164 = 0x18;
        }
        break;
    case 9:
        front_end_message_active = 1;
        font_set_window_forward(text_box, 0, 0x1E0, 0x20, 0x1E0, 0x100, 0xC8, 0x10, 3);
        ((void (*)(s16 *, s32, s32, s32, unsigned long, f32, f32))text_box_draw)(text_box, color, text_get(0x1700), -1, 0x80000000UL, 1.0f, 1.0f);
        if (front_end_message_frames >= 0x97) front_end_exec_program();
        break;
    }
}
/* localdecomp:end func_00381D88 */

LINKER_REMNANT("asm/remnants", func_00381F78);

extern void *text_table;
typedef struct { u8 pad0[0x2C]; s32 f2C; } S_00318CC0_0037DF28;
extern S_00318CC0_0037DF28 text_table_header[];
/* localdecomp:start func_00381F80 */
__asm__(".extern D_001D99A0, 16");
typedef struct { s32 unk00; s32 key; s32 unk08; s32 unk0C; } TextEntry;

/* Returns the index of the text table entry with the given id, or -1. */
s32 text_find(s32 key)
{
    s32 index = -1;
    s32 i;
    for (i = 0; i < text_table_header[0].f2C; i++) {
        if (((TextEntry *)text_table)[i].key == key) {
            index = i;
            break;
        }
    }
    return index;
}
/* localdecomp:end func_00381F80 */

extern s32 text_find(s32);
/* localdecomp:start func_00381FF0 */
extern u8 text_missing_string;
__asm__(".extern D_001D5788, 1");
/* Returns the string for a text id, or the error string at `text_missing_string` if the table has no such
   id. */
s32 text_get(s32 key) {
    s32 index = text_find(key);
    if (index >= 0) {
        return ((TextEntry *)text_table)[index].unk00;
    }
    return (s32)&text_missing_string;
}
/* localdecomp:end func_00381FF0 */

/* localdecomp:start func_00382030 */
__asm__(".extern D_001D99A0, 16");
__asm__(".extern D_001D52FC, 16");
extern void *pad_player;
/* Returns the text id to use for a given id: the entry's alternate id (the halfword at +0xC)
   when it has one and the byte at `pad_player`+0x550 is set, otherwise the id itself. */
s32 text_id_resolve_alternate(id)
s32 id;
{
    s32 index = text_find(id);
    register s32 alternate __asm__("$4") = *(s16 *)((u8 *)text_table + (index * 0x10) + 0xC);
    register s32 chosen __asm__("$2") = id;
    if (alternate > 0) {
        register u8 use_alternate __asm__("$3");
        chosen = (s32)pad_player;
        use_alternate = *(volatile u8 *)(chosen + 0x550);
        chosen = alternate;
        __asm__ volatile("" : "+r"(chosen));
        if (use_alternate == 0) {
            chosen = id;
        }
    }
    return chosen;
}
/* localdecomp:end func_00382030 */

/* localdecomp:start func_00382088 */
extern s32 text_id_resolve_alternate();
/* Looks up the string for the id that `text_id_resolve_alternate` chooses; the id is passed through in a0. */
void text_get_alternate(void) {
    text_get(text_id_resolve_alternate());
}
/* localdecomp:end func_00382088 */

/* localdecomp:start func_003820B0 */
extern s32 front_end_idle_frames;
/* Resets the frame counter at `front_end_idle_frames`, which the front end uses to time out while waiting. */
void front_end_idle_reset(void) { front_end_idle_frames = 0; }
/* localdecomp:end func_003820B0 */

/* US draft of `front_end_combo_cooldown_start` (rac3-uya-decomp func_0037E060, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


extern s32 front_end_combo_cooldown;
/* localdecomp:start func_003820B8 */
extern s32 front_end_combo_cooldown;
/* Sets an 8-frame cooldown before the front end reacts to its four-button combination again. */
void front_end_combo_cooldown_start(void) { front_end_combo_cooldown = 8; }
/* localdecomp:end func_003820B8 */

/* localdecomp:start func_003820C8 */
extern void shutdown_and_exec();
extern u8 front_end_exec_path[];
 
/* Calls `shutdown_and_exec` with the string or record at `front_end_exec_path` (probably a program path) and two
   zeros, which shuts subsystems down and hands over to it. */
void front_end_exec_program(void) {
    shutdown_and_exec(front_end_exec_path, 0, 0);
}
/* localdecomp:end func_003820C8 */

/* localdecomp:start func_003820F0 */
#include "vu0.h"
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; u8 pE[6]; s32 f14; } PifImage;
typedef struct {
    u8 *f0; u8 *f4; u8 p8[0xC]; s32 f14; s32 f18; u8 p1C[0x10]; s32 f2C; u8 p30[0xC]; s32 f3C;
    u8 p40[0xC]; s32 f4C; s32 f50;
} PifUploadInfo;
extern void fill_words(void *, s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s16, s16, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern void sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
/* Uploads a paletted image (size at +8 and +0xC, palette format at +0x14, palette at +0x20,
   pixels after it) to GS memory at the given texture and palette addresses and writes the
   texture register values for it to tex_regs. */
void load_pif_as_psmt8h(PifImage *img, unsigned long *tex_regs, s32 texture_addr, s32 palette_addr) {
    PifUploadInfo tex;
    u8 packet[0x60];
    s32 width, height, width_zeros, height_zeros, palette_block;
    fill_words(&tex, 0, sizeof(tex));
    tex.f0 = (u8 *)img + 0x20;
    if (img->f14 == 0) tex.f14 = 0x400; else tex.f14 = 0x200;
    width = *(s32 *)((u8 *)img + 8);
    height = *(s32 *)((u8 *)img + 0xC);
    width_zeros = plzcw_asm(width);
    tex.f4C = 30 - width_zeros;
    height_zeros = plzcw_asm(height);
    tex.f50 = 30 - height_zeros;
    tex.f4 = (u8 *)img + (tex.f14 + 0x20);
    tex.f18 = width * height;
    palette_block = palette_addr >> 8;
    sceGsSetDefLoadImage(packet, palette_block, 1, img->f14, 0, 0, 0x10, 0x10);
    flush_cache_syscall(0);
    sceGsExecLoadImage(packet, tex.f0);
    WaitGsPathsIdle(0, 0);
    tex.f3C = *(s32 *)((u8 *)img + 8) >> 6;
    if (tex.f3C <= 0) tex.f3C = 1;
    tex.f2C = texture_addr >> 8;
    sceGsSetDefLoadImage(packet, tex.f2C, tex.f3C, 0x1B, 0, 0, img->h8, img->hC);
    flush_cache_syscall(0);
    sceGsExecLoadImage(packet, tex.f4);
    WaitGsPathsIdle(0, 0);
    tex_regs[0] = ((unsigned long)tex.f2C << 0) | ((unsigned long)tex.f3C << 14) | ((unsigned long)0x1B << 20)
        | ((unsigned long)tex.f4C << 26) | ((unsigned long)tex.f50 << 30) | ((unsigned long)1 << 34)
        | ((unsigned long)0 << 35) | ((unsigned long)palette_block << 37) | ((unsigned long)img->f14 << 51)
        | ((unsigned long)0 << 55) | ((unsigned long)0 << 56) | ((unsigned long)4 << 61);
    tex_regs[1] = 1;
    tex_regs[2] = 0;
}
/* localdecomp:end func_003820F0 */

/* localdecomp:start func_003822C8 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern unsigned long front_end_image_tex0;
__asm__(".extern D_001D4D38_003822C8, 16");
typedef struct { u8 p0[0x64C]; s32 f64C; s32 f650; s32 f654; } S_160C40_3826C8;
extern S_160C40_3826C8 disc_toc_003826A8;
extern u8 front_end_image_buffer[];
extern s32 D_1A1F0C[];
extern s32 disc_read(s32, s32, s32);
extern void load_pif_as_psmt8h_003822C8(void *, unsigned long *, s32, s32);
/* Reads an image from disc into `front_end_image_buffer`, uploads it to GS memory and stores its texture
   register value in `front_end_image_tex0`. */
void front_end_image_load(void) {
    unsigned long tex_regs[4];
    S_160C40_3826C8 *toc = &disc_toc_003826A8;
    disc_read((s32)front_end_image_buffer, toc->f650 + toc->f64C, toc->f654);
    load_pif_as_psmt8h_003822C8(front_end_image_buffer, tex_regs, D_1A1F0C[0], 0x3FFC00);
    front_end_image_tex0 = tex_regs[0];
}
/* localdecomp:end func_003822C8 */

LINKER_REMNANT("asm/remnants", func_00382338);

/* localdecomp:start func_00382348 */
/* Returns a moby's damage record, the first word of its pvars, when its flags at +0x34 have bit
   0x20 set; returns 0 for no moby, no pvars or no such flag. */
s32 moby_damage_record(u8 *moby) {
    s32 *pvars;
    if (moby == 0 || (pvars = *(s32 **)(moby + 0x68)) == 0 || !(*(u16 *)(moby + 0x34) & 0x20)) {
        return 0;
    }
    return *pvars;
}
/* localdecomp:end func_00382348 */
