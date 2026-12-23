#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/variants/levels/shared/ui/pause_menu_open.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[32];
    s32 saved_image;
    u8 pad36[96];
    s32 image_state;
} S_47A458;
typedef struct {
    s32 pad[3];
    s32 a[4];
} S_47A608;
typedef struct { s32 x0; s32 x4; s32 next; s32 arr[4]; } Struct002E9FD8;
typedef struct {
    s32 state;
    u8 pad4[24];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    u8 pad2C[68];
    u8 unk70;
} S_002E9FD8;
typedef struct {
    u8 pad0[112];
    u8 x70;
    u8 pad71[3];
    s32 x74;
} S_0047B230;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8[2];
} T_0047B230;

typedef struct {
    u8 pad0[0x1C0];
    s32 w1C0;
    s32 w1C4;
} MenuPadButtons;

typedef struct {
    u8 pad0[0x24];
    u32 key1;
    u32 key2;
} S_0047EDC0;
typedef struct {
    u32 address;
    s32 is_large;
} PauseMenuBufferSlot;

/* localdecomp:start func_L01_0047DBB0 */
typedef int Quad_0047DBB0 __attribute__((mode(TI)));
extern char pause_menu_state_0047DBB0[];
extern int frame_flip_count;
extern int screen_height;
extern int vram_alloc_base;
__asm__(".extern D_001D4BB4, 4");
/* Uploads the pause menu's saved image from RAM back into video memory, 16 KB at a time: to the
   address in `vram_alloc_base`, or against the top of video memory when from_end is set. Records which
   in the state word at +0x84. */
void pause_menu_image_upload(int from_end)
{
    extern void packet_wait_flags(int);
    extern int sce_gs_sync_v(int);
    extern void sceGsSetDefLoadImage(void *, short, int, int, int, int, int, int);
    extern void flush_cache_syscall(int);
    extern void sceGsExecLoadImage(void *, char *);
    extern void WaitGsPathsIdle(int, int);
    Quad_0047DBB0 load_packet[6];
    int remaining;
    int vram_addr;
    char *buffer;
    char *state = pause_menu_state_0047DBB0;

    *(int *)(state + 0x84) = from_end != 0 ? 2 : 1;
    packet_wait_flags(1);
    sce_gs_sync_v(0);
    frame_flip_count++;
    remaining = screen_height * 0x600;
    buffer = *(char **)(state + 0x20);
    vram_addr = vram_alloc_base;
    if (from_end != 0)
        vram_addr = 0x3FB000 - remaining;
    for (; remaining >= 0; remaining -= 0x4000) {
        sceGsSetDefLoadImage(&load_packet, vram_addr >> 8, 1, 0, 0, 0, 64, 64);
        vram_addr += 0x4000;
        flush_cache_syscall(0);
        sceGsExecLoadImage(&load_packet, buffer);
        buffer += 0x4000;
        WaitGsPathsIdle(0, 0);
    }
}
/* localdecomp:end func_L01_0047DBB0 */

/* localdecomp:start func_L01_0047DCB8 */


extern S_47A458 pause_menu_state;
extern s32 frame_flip_count;
extern s32 screen_height;
extern s32 vram_alloc_base;
extern void packet_wait_flags(s32);
extern void sce_gs_sync_v(s32);
extern void sceGsSetDefStoreImage(void *, s16, s32, s32, s32, s32, s32, s32);
extern void flush_cache_syscall(s32);
extern void func_0012CE48(void *, s32);
extern void WaitGsPathsIdle(s32, s32);

/* Copies the image that `pause_menu_image_upload` placed in video memory back into the RAM buffer, 16 KB
   at a time, then clears the state word at +0x84. */
void pause_menu_image_download(void) {
    s128 store_packet[7];
    s32 remaining;
    s32 vram_addr;
    s32 buffer;

    packet_wait_flags(1);
    sce_gs_sync_v(0);
    frame_flip_count++;
    remaining = screen_height * 1536;
    buffer = pause_menu_state.saved_image;
    vram_addr = vram_alloc_base;
    if (pause_menu_state.image_state >= 2) {
        vram_addr = 0x3FB000 - remaining;
    }
    for (; remaining >= 0; remaining -= 16384) {
        sceGsSetDefStoreImage(store_packet, vram_addr >> 8, 1, 0, 0, 0, 64, 64);
        vram_addr += 16384;
        flush_cache_syscall(0);
        func_0012CE48(store_packet, buffer);
        buffer += 16384;
        WaitGsPathsIdle(0, 0);
    }
    pause_menu_state.image_state = 0;
}
/* localdecomp:end func_L01_0047DCB8 */

LINKER_REMNANT("asm/levels", func_L01_0047DDC0);

/* localdecomp:start func_L01_0047DDC8 */
extern S_002E9FD8 pause_menu_state_0047DDC8;
extern void func_L01_003F1F10_0047DDC8(s32);
extern void func_L01_00459EF0(void);
extern void snd_queue_command_16(s32);
extern void music_Pause(s32);
extern void snd_Pump(void);
extern void *pause_menu_root_screen(void);
extern s32 gui_screen_open(void *);
extern void level_sound_play(s32, s32, s32);
extern void pad_reset_input(void *);
__asm__(".extern D_L01_001D8224_0047DDC8, 1");
extern u8 pause_menu_play_open_sound;
extern MenuPadButtons *hero_pad;

/* Opens the pause menu on the given screen: pauses sound and music, stores the screen number
   (unless the menu is being re-entered), queues the root menu screen and clears the pad input. */
void pause_menu_open(s32 screen_id) {
    func_L01_003F1F10_0047DDC8(screen_id);
    func_L01_00459EF0();
    snd_queue_command_16(0x4D);
    music_Pause(0);
    snd_Pump();
    if (pause_menu_state_0047DDC8.unk70 == 0) {
        pause_menu_state_0047DDC8.state = screen_id;
    }
    gui_screen_open(pause_menu_root_screen());
    if (pause_menu_play_open_sound != 0) {
        pause_menu_play_open_sound = 0;
        level_sound_play(0x12, 0, 0);
    }
    if (hero_pad != 0) {
        pad_reset_input(hero_pad);
    }
}
/* localdecomp:end func_L01_0047DDC8 */

/* localdecomp:start func_L01_0047DE68 */
extern S_47A458 pause_menu_state;
extern void fill_words(s32, s32, s32);
/* Zeroes the pause menu's four 2 KB text buffers. */
void pause_menu_text_buffers_clear(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        fill_words((*(S_47A608 *)&pause_menu_state).a[i], 0, 2048);
    }
}
/* localdecomp:end func_L01_0047DE68 */

/* localdecomp:start func_L01_0047DEC0 */
extern S_47A458 pause_menu_state;
extern void pause_menu_text_buffers_clear(void);
/* Carves four 2 KB buffers out of the pause menu's allocation pointer at +0x8 and zeroes them. */
void pause_menu_text_buffers_alloc(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        (*(Struct002E9FD8 *)&pause_menu_state).arr[i] = (*(Struct002E9FD8 *)&pause_menu_state).next;
        (*(Struct002E9FD8 *)&pause_menu_state).next += 2048;
    }
    pause_menu_text_buffers_clear();
}
/* localdecomp:end func_L01_0047DEC0 */

/* localdecomp:start func_L01_0047DF10 */
extern S_47A458 pause_menu_state;
/* Forgets the pause menu's four 2 KB buffers. */
void pause_menu_text_buffers_release(void) {
    s32 i;
    for (i = 3; i >= 0; i--) {
        (*(Struct002E9FD8 *)&pause_menu_state).arr[i] = 0;
    }
}
/* localdecomp:end func_L01_0047DF10 */

/* localdecomp:start func_L01_0047DF40 */
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 padC[0x10];
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
    u8 x2C[35];
    u8 pad4F;
    s32 x50[4];
    s32 x60[4];
    u8 x70;
    u8 x71;
    u8 x72;
    u8 pad73;
    s32 x74;
    u8 pad78[8];
    s32 x80;
} PauseMenuState;
typedef struct {
    u8 pad0[0xC];
    s32 xC;
    s32 x10;
} H_0047DF40;
typedef struct {
    u8 pad0[0x42C];
    s32 x42C;
    s32 x430;
    s32 x434[4];
} PauseMenuVramAddresses;
typedef struct {
    s32 x0;
    s32 x4;
} B_0047DF40;

extern PauseMenuState pause_menu_state_0047DF40;
extern H_0047DF40 level_load_context;
extern PauseMenuVramAddresses map_state;
extern B_0047DF40 gs_buffer_addresses __attribute__((section(".data")));
extern s32 dma_packet_buffer_size_veldin;
extern s32 D_L01_001D66A4;
extern T_0047B230 gui_manager_l01;
extern T_0047B230 *gui_manager_init(void);
extern void *gui_manager_current_page(T_0047B230 *);
extern void gui_slot_set_visible(void *, s32, s32);
extern s32 hud_bolts_dismiss(void);
extern s32 hud_health_dismiss(void);
extern s32 hud_weapon_dismiss(void);
extern void equipped_items_get(s32 *);
extern s32 gui_slot_get_visible(void *, s32, u8 *);
extern void mission_screen_set_mode(s32, s32);
extern void buffer_l01_pool_init(s32);
extern void pause_menu_text_buffers_alloc(void);
extern void pause_menu_image_download(void);
extern void packet_buffers_reset(void);
extern void objectives_refresh_all(void);
extern void map_screen_buffers_setup(s32 *, s32 *);
extern void unlink_hud_bank(s32);
extern void func_L01_0041C170(s32, u8 *, void *);
extern void gs_memory_save(s32, s32, s32);
extern void gui_screen_set_state(s32, s32);

/* Start callback of the pause menu's root screen. Unless the menu is being re-entered it hides
   the HUD, notes the equipped items, lays out the menu's memory buffers (screen 2 gets a
   different layout), loads the HUD banks and sets up video memory addresses; it then marks the
   screen as started. */
void pause_menu_root_start(s32 screen) {
    s32 i;
    s32 is_screen_2;

    if (pause_menu_state_0047DF40.x70 == 0 || pause_menu_state_0047DF40.x71 != 0) {
        hud_bolts_dismiss();
        hud_health_dismiss();
        hud_weapon_dismiss();
        equipped_items_get(pause_menu_state_0047DF40.x60);
        equipped_items_get(pause_menu_state_0047DF40.x50);
        if (pause_menu_state_0047DF40.x70 == 0 && pause_menu_state_0047DF40.x74 != 5) {
            u8 visible;
            void *page;
            T_0047B230 *manager;

            visible = 0;
            if (gui_manager_l01.x4 != 0) {
                manager = &gui_manager_l01;
            } else {
                manager = gui_manager_init();
            }
            page = gui_manager_current_page(manager);
            for (i = 0; i < 35; i++) {
                pause_menu_state_0047DF40.x2C[i] = 0;
                if (page != 0) {
                    gui_slot_get_visible(page, i, &visible);
                    pause_menu_state_0047DF40.x2C[i] = visible;
                    gui_slot_set_visible(page, i, 0);
                }
            }
        }
        packet_wait_flags(1);
        ((s32 (*)(s32))sce_gs_sync_v)(0);
        frame_flip_count++;
        pause_menu_state_0047DF40.x80 = vram_alloc_base;
        mission_screen_set_mode(0, -1);
        is_screen_2 = pause_menu_state_0047DF40.x0 == 2;
        if (is_screen_2) {
            dma_packet_buffer_size_veldin = 0x30000;
            pause_menu_state_0047DF40.x4 = level_load_context.xC + 0x30000;
            pause_menu_state_0047DF40.x8 = level_load_context.x10 + 0x30000;
            pause_menu_text_buffers_alloc();
            pause_menu_state_0047DF40.x1C = pause_menu_state_0047DF40.x4;
            pause_menu_state_0047DF40.x4 += 0x3C000;
            pause_menu_state_0047DF40.x20 = pause_menu_state_0047DF40.x8;
            pause_menu_state_0047DF40.x8 += 0xE0000;
            pause_menu_state_0047DF40.x24 = pause_menu_state_0047DF40.x4;
            pause_menu_state_0047DF40.x4 += 0x12C00;
            pause_menu_state_0047DF40.x28 = pause_menu_state_0047DF40.x8;
            pause_menu_state_0047DF40.x8 += 0x12C00;
            buffer_l01_pool_init(0);
        } else {
            dma_packet_buffer_size_veldin = 0x30000;
            pause_menu_state_0047DF40.x4 = level_load_context.xC + 0x30000;
            pause_menu_state_0047DF40.x8 = level_load_context.x10 + 0x30000;
            pause_menu_text_buffers_alloc();
            pause_menu_state_0047DF40.x4 += 0xC000;
            pause_menu_state_0047DF40.x8 += 0xC000;
            pause_menu_state_0047DF40.x1C = pause_menu_state_0047DF40.x4;
            pause_menu_state_0047DF40.x4 += 0x30000;
            pause_menu_state_0047DF40.x20 = pause_menu_state_0047DF40.x8;
            pause_menu_state_0047DF40.x8 += 0xE0000;
            pause_menu_state_0047DF40.x24 = pause_menu_state_0047DF40.x4;
            pause_menu_state_0047DF40.x4 += 0xD6400;
            pause_menu_state_0047DF40.x28 = pause_menu_state_0047DF40.x8;
            pause_menu_state_0047DF40.x8 += 0x61C00;
            buffer_l01_pool_init(1);
        }
        D_L01_001D66A4 = 0x2000;
        packet_buffers_reset();
        if (is_screen_2) {
            objectives_refresh_all();
            map_screen_buffers_setup(&pause_menu_state_0047DF40.x4, &pause_menu_state_0047DF40.x8);
        }
        unlink_hud_bank(0);
        if (is_screen_2) {
            func_L01_0041C170(1, (u8 *)pause_menu_state_0047DF40.x1C, (void *)pause_menu_state_0047DF40.x20);
        } else {
            func_L01_0041C170(0, (u8 *)pause_menu_state_0047DF40.x1C, (void *)pause_menu_state_0047DF40.x20);
        }
        gs_memory_save(pause_menu_state_0047DF40.x20, gs_buffer_addresses.x4, screen_height << 11);
        if (is_screen_2) {
            s32 j;
            map_state.x42C = vram_alloc_base;
            vram_alloc_base += 0x40000;
            map_state.x430 = vram_alloc_base;
            vram_alloc_base += 0x400;
            for (j = 0; j < 4; j++) {
                map_state.x434[j] = vram_alloc_base;
                vram_alloc_base += 0x4000;
            }
        } else {
            s32 k;
            map_state.x42C = 0;
            map_state.x430 = 0;
            for (k = 3; k >= 0; k--) {
                map_state.x434[k] = 0;
            }
        }
    }
    if (pause_menu_state_0047DF40.x70 != 0 && (u32)(pause_menu_state_0047DF40.x0 - 20) < 2) {
        pause_menu_image_download();
    }
    pause_menu_state_0047DF40.x72 = 0;
    pause_menu_state_0047DF40.x70 = 0;
    pause_menu_state_0047DF40.x71 = 0;
    pause_menu_state_0047DF40.x74 = 0;
    gui_screen_set_state(screen, 1);
}
/* localdecomp:end func_L01_0047DF40 */

/* localdecomp:start func_L01_0047E330 */
extern void *pause_menu_exit_screen(void);
extern void *menu_19e1_screen(void);
extern void *pause_menu_vidcomic_screen(void);
extern void *pause_menu_main_screen(void);
extern void *pause_option_menu_screen(void);
extern void *pause_three_row_panel_screen(void);
extern void *map_screen_get(void);
extern void *pause_menu_galaxy_map_screen(void);
extern void *func_L01_00496868(void);
extern void *model_viewer_screen(void);
extern void *pause_menu_save_prompt_screen(void);
extern void *menu_1c3_screen_get(void);
extern void *unlock_menu_screen_get(void);
extern void *pause_list_menu_get(void);
extern void gui_screen_set_next(void *);
extern void gui_screen_set_stopped_0047E330(s32);
extern S_002E9FD8 pause_menu_state_0047E330;

/* Update callback of the pause menu's root screen: queues the screen that matches the menu's
   screen number (the exit screen by default) and resets this one. */
void pause_menu_root_update(s32 screen) {
    switch (pause_menu_state_0047E330.state) {
    case 16:
        gui_screen_set_next(pause_menu_exit_screen());
        break;
    case 14:
        gui_screen_set_next(menu_19e1_screen());
        break;
    case 15:
        gui_screen_set_next(pause_menu_vidcomic_screen());
        break;
    case 1:
        gui_screen_set_next(pause_menu_main_screen());
        break;
    case 5:
        gui_screen_set_next(pause_option_menu_screen());
        break;
    case 6:
        gui_screen_set_next(pause_three_row_panel_screen());
        break;
    case 2:
        gui_screen_set_next(map_screen_get());
        break;
    case 4:
        gui_screen_set_next(pause_menu_galaxy_map_screen());
        break;
    case 17:
        gui_screen_set_next(func_L01_00496868());
        break;
    case 18:
        gui_screen_set_next(pause_menu_exit_screen());
        break;
    case 19:
        gui_screen_set_next(model_viewer_screen());
        break;
    case 7:
        gui_screen_set_next(pause_menu_save_prompt_screen());
        break;
    case 20:
        gui_screen_set_next(menu_1c3_screen_get());
        break;
    case 21:
        gui_screen_set_next(unlock_menu_screen_get());
        break;
    case 22:
        gui_screen_set_next(pause_list_menu_get());
        break;
    default:
        gui_screen_set_next(pause_menu_exit_screen());
        break;
    }
    gui_screen_set_stopped_0047E330(screen);
}
/* localdecomp:end func_L01_0047E330 */

/* localdecomp:start func_L01_0047E490 */
extern u8 D_L01_002EA00A[];

/* Sets the pause menu flag at +0x72. */
void func_L01_0047E490(void) {
    D_L01_002EA00A[0] = 1;
}
/* localdecomp:end func_L01_0047E490 */

/* localdecomp:start func_L01_0047E4A0 */
extern u8 D_L01_002EA00A[];
/* Returns the pause menu flag at +0x72. */
u8 func_L01_0047E4A0(void) {
    return D_L01_002EA00A[0];
}
/* localdecomp:end func_L01_0047E4A0 */

/* localdecomp:start func_L01_0047E4B0 */
/* Does nothing; the empty stop callback of the pause menu's root screen. */
void pause_menu_root_stop(void) {

}
/* localdecomp:end func_L01_0047E4B0 */

/* localdecomp:start func_L01_0047E4B8 */
/* Does nothing; used as an empty draw callback by the menu screens. */
void pause_menu_screen_draw_empty(void) {

}
/* localdecomp:end func_L01_0047E4B8 */

/* localdecomp:start func_L01_0047E4C0 */
extern void *pause_menu_saved_image[];
extern s32 game_mode_current;
extern s32 gs_frame_buffer_address[];
extern s32 screen_height;
extern void gs_memory_restore(void *a0, s32 a1, s32 a2);
extern void fill_screen_rgba(s32 a0, s32 a1, s32 a2, s32 a3);
/* In game mode 3, draws the image saved when the pause menu opened and darkens it with a
   translucent black layer. */
void pause_menu_draw_background(void) {
    void *image = pause_menu_saved_image[0];
    if (image != 0 && game_mode_current == 3) {
        gs_memory_restore(image, gs_frame_buffer_address[0], screen_height << 11);
        fill_screen_rgba(0, 0, 0, 96);
    }
}
/* localdecomp:end func_L01_0047E4C0 */

/* localdecomp:start func_L01_0047E520 */
extern void popup_draw();
extern void func_L01_0047EDB8_0047E520();

 
/* Second draw callback of the menu screens: draws the open popup, if any. */
void pause_menu_screen_post_draw(void) {
    func_L01_0047EDB8_0047E520();
    popup_draw();
}
/* localdecomp:end func_L01_0047E520 */

/* localdecomp:start func_L01_0047E548 */
extern void pause_menu_screen_draw_empty_0047E548();
 
/* First draw callback of the pause menu's screens; only calls an empty function. */
void pause_menu_screen_pre_draw(void) {
    pause_menu_screen_draw_empty_0047E548();
}
/* localdecomp:end func_L01_0047E548 */

/* localdecomp:start func_L01_0047E568 */
extern S_47A458 pause_menu_state;

extern s32 game_mode_requested;
extern s32 game_mode_current;
extern u8 pause_menu_idle_timed_out;
extern void pause_menu_image_upload(s32);
extern void packet_buffers_set_size(void);
extern void pause_menu_text_buffers_release(void);
extern void snd_queue_command_17(s32);
extern s32 func_L01_0041A4C0(void);
extern void stream_resume(void);
extern void snd_Pump(void);
extern s32 front_sound_update(void);
extern void pad_history_clear(s32);
extern void func_L01_0041A008(s32);
extern void level_sound_play(s32, s32, s32);
extern void pause_menu_clear_close_request(void);

/* Closes the pause menu: restores the saved image where needed, releases the menu's buffers,
   resumes sound and music unless game mode 5 is current or requested, and clears the close
   request. */
void pause_menu_close(void)
{
    if ((u32)(((S_002E9FD8 *)&pause_menu_state)[0].state - 20) < 2) {
        pause_menu_image_upload(1);
    }
    packet_buffers_set_size();
    ((S_002E9FD8 *)&pause_menu_state)[0].unk24 = 0;
    ((S_002E9FD8 *)&pause_menu_state)[0].unk28 = 0;
    pause_menu_text_buffers_release();
    ((S_002E9FD8 *)&pause_menu_state)[0].unk1C = 0;
    if (((S_002E9FD8 *)&pause_menu_state)[0].unk70 == 0 || (u32)(((S_002E9FD8 *)&pause_menu_state)[0].state - 20) >= 2) {
        ((S_002E9FD8 *)&pause_menu_state)[0].unk20 = 0;
    }
    if (game_mode_requested != 5 && game_mode_current != 5) {
        snd_queue_command_17(77);
    }
    if (func_L01_0041A4C0() == 0 && game_mode_requested != 5 && game_mode_current != 5) {
        stream_resume();
    }
    snd_Pump();
    front_sound_update();
    pad_history_clear(0);
    pause_menu_idle_timed_out = 0;
    func_L01_0041A008(0);
    if (game_mode_requested == 0) {
        level_sound_play(20, 0, 0);
    }
    pause_menu_clear_close_request();
}
/* localdecomp:end func_L01_0047E568 */

/* localdecomp:start func_L01_0047E680 */
__asm__(".extern D_L01_001E05E4, 4");
__asm__(".extern D_L01_001E05E0, 4");
__asm__(".extern D_L01_001E05EC, 4");
__asm__(".extern D_L01_001E05E8, 4");
__asm__(".extern D_L01_001D826C, 4");
__asm__(".extern D_L01_001D8264, 4");
__asm__(".extern D_L01_001D8268, 4");
extern MenuPadButtons *hero_pad;
extern s32 D_L01_001E05E4;
extern s32 menu_repeat_timer;
extern s32 D_L01_001E05EC;
extern s32 menu_repeat_held_buttons;
extern s32 menu_repeat_first_delay;
extern s32 menu_repeat_button_mask;
extern s32 menu_repeat_period;

/* Button auto-repeat for menus: while the same buttons stay held, it re-reports the directions
   in mask `menu_repeat_button_mask` as newly pressed after a first delay and then at a shorter period. */
void pad_menu_repeat(void) {
    s32 held;
    s32 frames_left;

    if (D_L01_001E05E4 == 0) {
        D_L01_001E05E4 = 1;
        menu_repeat_timer = menu_repeat_first_delay;
    }
    if (D_L01_001E05EC == 0) {
        D_L01_001E05EC = 1;
        menu_repeat_held_buttons = hero_pad->w1C0 & menu_repeat_button_mask;
    }
    held = hero_pad->w1C0;
    if (held != 0 && held == menu_repeat_held_buttons) {
        frames_left = menu_repeat_timer - 1;
        menu_repeat_timer = frames_left;
        if (frames_left == 0 || frames_left == 0xFF) {
            menu_repeat_timer = menu_repeat_period;
            hero_pad->w1C4 = held & menu_repeat_button_mask;
        }
    } else {
        menu_repeat_timer = menu_repeat_first_delay;
    }
    menu_repeat_held_buttons = hero_pad->w1C0;
}
/* localdecomp:end func_L01_0047E680 */

/* localdecomp:start func_L01_0047E738 */
extern void gui_sources_update(void);
extern void hud_weapon_fill(s32);
extern s32 front_sound_update(void);
extern void pause_menu_request_close(void);
extern MenuPadButtons *hero_pad;
extern s32 pause_menu_idle_countdown;
extern u8 pause_menu_idle_timed_out_0047E738;
extern u8 pause_menu_idle_timed_out;
extern u32 save_screen_flags;
__asm__(".extern D_L01_001D8220, 4");
__asm__(".extern D_L01_001D672E_0047E738, 4");

/* Per-frame menu housekeeping: button repeat, GUI and HUD updates, sound, and an idle countdown
   of 1500 frames that any activity in the pad word at +0x1A0 restarts. */
void pause_menu_frame_update(void) {
    s32 n;

    pad_menu_repeat();
    gui_sources_update();
    hud_weapon_fill(0);
    front_sound_update();
    n = *(s32 *)((u8 *)hero_pad + 0x1A0);
    if (n != 0) {
        n = 0x5DC;
        pause_menu_idle_countdown = n;
    }
    pause_menu_idle_countdown--;
    if (pause_menu_idle_countdown <= 0) {
        pause_menu_idle_countdown = 0;
        pause_menu_idle_timed_out_0047E738 = 1;
    } else {
        pause_menu_idle_timed_out = 0;
    }
    /* This bit raises the request to close the menu. */
    if (save_screen_flags & 1) {
        pause_menu_request_close();
    }
}
/* localdecomp:end func_L01_0047E738 */

/* localdecomp:start func_L01_0047E7C8 */
/* Does nothing; the empty start callback of the pause menu's exit screen. */
void pause_menu_exit_start(void) {

}
/* localdecomp:end func_L01_0047E7C8 */

/* localdecomp:start func_L01_0047E7D0 */
typedef struct {
    u8 pad0[0x50];
    s32 a50;
    u8 pad54[0xC];
    s32 a60;
    u8 pad64[0x1C];
    s32 a80;
} S_0047E7D0;
typedef struct {
    u8 pad0[0x74];
    s32 x74;
    u8 pad78[8];
    s32 x80;
    s32 x84;
} T_0047E7D0;
typedef struct {
    u8 pad0[0x10];
    s32 x10;
    u8 pad14[0xDC];
} E_0047E7D0;

extern S_0047E7D0 pause_menu_state_0047E7D0;
extern u8 item_weapon_rows[];
extern E_0047E7D0 weapon_table_l01_0047E7D0[];
extern T_0047E7D0 *hud_bank_header;
extern int vram_alloc_base;
__asm__(".extern D_001D4BB4, 4");
extern void disc_read_update(s32);
extern void gadget_prefetch(s32);
extern void recent_guns_push(s32);
extern void packet_wait_flags(s32);
extern void packet_buffers_reset(void);
extern void hud_upload_bank(s32, s32, s32);
extern void unlink_hud_bank_0047E7D0(s32);
extern void packet_buffer_kick(void);
extern void gui_screen_get_place(s32 *);
extern void gui_screen_cancel(s32);
extern void gui_screen_set_stopped_0047E7D0(s32);

/* Update callback of the exit screen: preloads the gadget of a newly chosen item, restores the
   video memory address saved on opening, reloads the HUD texture banks, cancels the screen's
   place and resets the screen. */
void pause_menu_exit_update(s32 screen) {
    s32 place;

    if (pause_menu_state_0047E7D0.a50 != 0 && pause_menu_state_0047E7D0.a60 != pause_menu_state_0047E7D0.a50) {
        disc_read_update(1);
        gadget_prefetch(((E_0047E7D0 *)((u8 *)weapon_table_l01_0047E7D0 + item_weapon_rows[pause_menu_state_0047E7D0.a50] * 0xF0))->x10);
        recent_guns_push(pause_menu_state_0047E7D0.a50);
        disc_read_update(1);
    }
    packet_wait_flags(1);
    packet_buffers_reset();
    vram_alloc_base = pause_menu_state_0047E7D0.a80;
    hud_upload_bank(0, hud_bank_header->x74, 0);
    unlink_hud_bank_0047E7D0(2);
    if (hud_bank_header->x80 != 0) {
        unlink_hud_bank_0047E7D0(3);
    }
    if (hud_bank_header->x84 != 0) {
        unlink_hud_bank_0047E7D0(4);
    }
    packet_buffer_kick();
    packet_wait_flags(1);
    place = 0;
    gui_screen_get_place(&place);
    gui_screen_cancel(place);
    gui_screen_set_stopped_0047E7D0(screen);
}
/* localdecomp:end func_L01_0047E7D0 */

/* localdecomp:start func_L01_0047E908 */
typedef struct {
    s32 x0;
    u8 pad4[0x6C];
    u8 x70;
    u8 x71;
    u8 pad72[2];
    s32 x74;
    s32 x78;
    s32 x7C;
} S_0047E908;

extern S_0047E908 pause_menu_state_0047E908;
extern u8 popup_queue[];
extern void request_level_1(void);
extern void request_level_change(s32, s32);
extern s32 game_mode_pop(s32, s32);
extern void vendor_set_close_argument(s32);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern s32 popup_queue_show_next(void *);

/* Carries out the action chosen for after the pause menu (+0x74): for example changing level,
   switching to another screen or reopening the menu on a given screen. */
void pause_menu_run_exit_action(void) {
    switch (pause_menu_state_0047E908.x74) {
    case 7:
        request_level_1();
        game_mode_pop(0, 0);
        break;
    case 3:
        game_mode_push(4, 1, 11, 0, 0);
        break;
    case 1:
        request_level_change(pause_menu_state_0047E908.x78, 0);
        game_mode_pop(0, 0);
        break;
    case 0:
        game_mode_pop(0, 0);
        break;
    case 2:
        vendor_set_close_argument(pause_menu_state_0047E908.x0);
        game_mode_push(5, 1, 0, 0, 0);
        break;
    case 4:
        vendor_set_close_argument(pause_menu_state_0047E908.x0);
        game_mode_push(5, 1, 0, 0, 0);
        break;
    case 11:
        vendor_set_close_argument(7);
        game_mode_push(4, 1, 1, 0, 0);
        break;
    case 5:
        vendor_set_close_argument(22);
        game_mode_push(5, 1, 5, 0, 0);
        break;
    case 6:
        pause_menu_state_0047E908.x0 = 18;
        pause_menu_state_0047E908.x70 = 1;
        pause_menu_state_0047E908.x71 = 0;
        game_mode_push(18, 1, pause_menu_state_0047E908.x7C, 0, 0);
        break;
    case 8:
        pause_menu_state_0047E908.x0 = 20;
        pause_menu_state_0047E908.x71 = 1;
        pause_menu_state_0047E908.x70 = 1;
        popup_queue_show_next(popup_queue);
        break;
    case 9:
        pause_menu_state_0047E908.x0 = 21;
        pause_menu_state_0047E908.x71 = 1;
        pause_menu_state_0047E908.x70 = 1;
        game_mode_push(9, 1, 0, 0, 0);
        break;
    case 10:
        game_mode_pop(0, 0);
        break;
    }
}
/* localdecomp:end func_L01_0047E908 */

/* localdecomp:start func_L01_0047EA90 */
extern S_47A458 pause_menu_state;


extern u8 pause_menu_hud_visibility[];
extern u8 pause_menu_chosen_items[];
extern T_0047B230 gui_manager_l01;

extern T_0047B230 *gui_manager_init(void);
extern void *gui_manager_current_page(T_0047B230 *);
extern void gui_slot_set_visible(void *, s32, s32);
extern void hud_bolts_resume(void);
extern void hud_health_resume(void);
extern void hud_weapon_resume(void);
extern void equipped_items_request(void *);
extern void pause_menu_run_exit_action(void);

/* Stop callback of the exit screen: restores which HUD slots were visible and the HUD pieces,
   applies the equipped item changes to the hero and runs the exit action. */
void pause_menu_exit_stop(void) {
    void *page;
    s32 i;

    if ((*(S_0047B230 *)&pause_menu_state).x70 == 0 && (*(S_0047B230 *)&pause_menu_state).x74 != 5) {
        page = gui_manager_current_page(gui_manager_l01.x4 != 0 ? &gui_manager_l01 : gui_manager_init());
        for (i = 0; i < 35; i++) {
            if (page != 0) {
                gui_slot_set_visible(page, i, pause_menu_hud_visibility[i]);
            }
        }
        if ((*(S_0047B230 *)&pause_menu_state).x74 != 10) {
            hud_bolts_resume();
            hud_health_resume();
            hud_weapon_resume();
        }
    }
    equipped_items_request(pause_menu_chosen_items);
    pause_menu_run_exit_action();
}
/* localdecomp:end func_L01_0047EA90 */

/* localdecomp:start func_L01_0047EB88 */
__asm__(".extern D_L01_001E05F0, 8");
__asm__(".extern D_L01_001E0608, 4");
extern s32 pause_menu_root_record;
extern s32 pause_menu_root_record_ready;
extern s32 D_L01_0047DF40[];
extern s32 D_L01_0047E4B0[];
extern s32 D_L01_0047E330[];
extern s32 D_L01_0047E548[];
s32 func_L01_00515FB8_0047EB88(void *a0, void *a1, void *a2, void *a3, void *a4, s32 a5);

/* Returns the pause menu's root screen record, setting up its callbacks on the first call. */
void *pause_menu_root_screen(void) {
    if (pause_menu_root_record_ready == 0) {
        func_L01_00515FB8_0047EB88(&pause_menu_root_record, D_L01_0047DF40, D_L01_0047E4B0, D_L01_0047E330, D_L01_0047E548, 0);
        pause_menu_root_record_ready = 1;
    }
    return &pause_menu_root_record;
}
/* localdecomp:end func_L01_0047EB88 */

/* localdecomp:start func_L01_0047EBE0 */
__asm__(".extern D_L01_001E0610_0047EBE0, 8");
__asm__(".extern D_L01_001E0628_0047EBE0, 4");
extern s32 D_L01_001E0610_0047EBE0;
extern s32 D_L01_001E0628_0047EBE0;
extern void pause_menu_exit_update(s32);
extern void pause_menu_exit_start_0047EBE0(void);
extern void pause_menu_exit_stop(void);
extern void pause_menu_screen_pre_draw_0047EBE0(void);
s32 func_L01_00515FB8_0047EBE0(void *a0, void *a1, void *a2, void *a3, void *a4, s32 a5);

/* Returns the pause menu's exit screen record, setting up its callbacks on the first call.
   Queuing it leaves the menu. */
void *pause_menu_exit_screen(void) {
    if (D_L01_001E0628_0047EBE0 == 0) {
        func_L01_00515FB8_0047EBE0(&D_L01_001E0610_0047EBE0, pause_menu_exit_start_0047EBE0, pause_menu_exit_stop, pause_menu_exit_update, pause_menu_screen_pre_draw_0047EBE0, 0);
        D_L01_001E0628_0047EBE0 = 1;
    }
    return &D_L01_001E0610_0047EBE0;
}
/* localdecomp:end func_L01_0047EBE0 */

/* localdecomp:start func_L01_0047EC38 */
typedef struct {
    u8 pad0[0x50];
    s32 a50[8];
} S_0047EC38;
typedef struct {
    u8 pad0[8];
    s32 x8;
    u8 padC[0xF0 - 0xC];
} WeaponEquipSlotRow;
extern S_0047EC38 pause_menu_state_0047EC38;
extern WeaponEquipSlotRow weapon_table_l01_0047EC38[];
extern u8 item_weapon_rows[];

/* Records item as the one chosen for its equip slot (from its weapon table row); 0 is ignored.
   It is equipped when the menu closes. */
void pause_menu_select_item(s32 item) {
    if (item != 0) {
        pause_menu_state_0047EC38.a50[((WeaponEquipSlotRow *)((u8 *)weapon_table_l01_0047EC38 + item_weapon_rows[item] * 0xF0))->x8] = item;
    }
}
/* localdecomp:end func_L01_0047EC38 */

/* localdecomp:start func_L01_0047EC88 */
extern void func_L01_0047ECB8_0047EC88();
extern void func_L01_0047ECB0_0047EC88();

 
/* Calls two empty functions. */
void func_L01_0047EC88(void) {
    func_L01_0047ECB0_0047EC88();
    func_L01_0047ECB8_0047EC88();
}
/* localdecomp:end func_L01_0047EC88 */

/* localdecomp:start func_L01_0047ECB0 */
/* Does nothing. */
void func_L01_0047ECB0(void) {

}
/* localdecomp:end func_L01_0047ECB0 */

/* localdecomp:start func_L01_0047ECB8 */
/* Does nothing. */
void func_L01_0047ECB8(void) {

}
/* localdecomp:end func_L01_0047ECB8 */

/* localdecomp:start func_L01_0047ECC0 */
extern MenuPadButtons *hero_pad;
extern s32 D_L01_001D82B4_0047ECC0;
__asm__(".extern D_L01_001D82B4_0047ECC0, 4");
__asm__(".extern D_L01_001D8290_0047ECC0, 4");
extern s32 pause_menu_cheat_sequence[] __attribute__((section(".sdata")));
extern u8 story_flags[];
extern u8 cheat_big_clank[10] __attribute__((section(".sdata")));
extern void objectives_refresh_all(void);
extern void level_sound_play(s32, s32, s32);
extern void *pause_menu_exit_screen_0047ECC0(void);
extern void *pause_menu_main_screen_0047ECC0(void);
extern void gui_screen_set_next_0047ECC0(void *);
extern void gui_screen_set_stopped_0047ECC0(void *);

/* Watches for a button-sequence cheat code on the main menu (the list at `pause_menu_cheat_sequence`, ended
   by -1). Entering it toggles the flag at `story_flags`+0xC1, plays a sound and reopens the menu. */
void pause_menu_check_cheat_code(void) {
    s32 pressed = hero_pad->w1C4;

    if (pressed & 0xF0A0) {
        if (pressed == pause_menu_cheat_sequence[D_L01_001D82B4_0047ECC0]) {
            D_L01_001D82B4_0047ECC0++;
            if (pause_menu_cheat_sequence[D_L01_001D82B4_0047ECC0] == -1) {
                if (story_flags[0xC1] != 0) {
                    story_flags[0xC1] = 0;
                    objectives_refresh_all();
                    cheat_big_clank[9] = 0;
                } else {
                    story_flags[0xC1] = 1;
                    objectives_refresh_all();
                    cheat_big_clank[9] = 1;
                }
                level_sound_play(4, 0, 0);
                D_L01_001D82B4_0047ECC0 = 0;
                gui_screen_set_next_0047ECC0(pause_menu_exit_screen_0047ECC0());
                gui_screen_set_stopped_0047ECC0(pause_menu_main_screen_0047ECC0());
            }
        } else {
            D_L01_001D82B4_0047ECC0 = 0;
            if (pressed == pause_menu_cheat_sequence[0]) {
                D_L01_001D82B4_0047ECC0 = 1;
            }
        }
    }
}
/* localdecomp:end func_L01_0047ECC0 */

/* localdecomp:start func_L01_0047EDB0 */
/* Does nothing. */
void func_L01_0047EDB0(void) {

}
/* localdecomp:end func_L01_0047EDB0 */

/* localdecomp:start func_L01_0047EDB8 */
/* Does nothing. */
void func_L01_0047EDB8(void) {

}
/* localdecomp:end func_L01_0047EDB8 */

/* localdecomp:start func_L01_0047EDC0 */
extern PauseMenuBufferSlot pause_menu_buffer_slots[1];

/* Fills the seven-entry buffer pool from the menu's two buffer areas. The full layout has three
   small buffers in the first area and one in the second, then two large ones in the first and
   one in the second; otherwise there is just one small buffer in each. is_large marks the large
   ones. */
void buffer_l01_pool_init(s32 full_layout)
{
    u32 next_a = (*(S_0047EDC0 *)&pause_menu_state).key1;
    u32 next_b = (*(S_0047EDC0 *)&pause_menu_state).key2;
    s32 i, end;
    s32 small_count, large_a_count, large_b_count;

    if (!full_layout) {
        small_count = 1;
        large_a_count = 0;
        large_b_count = 0;
    } else {
        small_count = 3;
        large_a_count = 2;
        large_b_count = 1;
    }
    i = 0;
    end = small_count;
    while (i < end) {
        pause_menu_buffer_slots[i].is_large = 0;
        pause_menu_buffer_slots[i].address = next_a;
        next_a += 0x12C00;
        i++;
    }
    end += 1;
    while (i < end) {
        pause_menu_buffer_slots[i].is_large = 0;
        pause_menu_buffer_slots[i].address = next_b;
        next_b += 0x12C00;
        i++;
    }
    end += large_a_count;
    while (i < end) {
        pause_menu_buffer_slots[i].address = next_a;
        pause_menu_buffer_slots[i].is_large = 1;
        next_a += 0x4F000;
        i++;
    }
    end += large_b_count;
    while (i < end) {
        pause_menu_buffer_slots[i].address = next_b;
        pause_menu_buffer_slots[i].is_large = 1;
        next_b += 0x4F000;
        i++;
    }
    while (i < 7) {
        pause_menu_buffer_slots[i].is_large = 0;
        pause_menu_buffer_slots[i].address = 0;
        i++;
    }
}
/* localdecomp:end func_L01_0047EDC0 */
