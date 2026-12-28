#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* declared by functions of L39_006A29D0.c, which this file was cut from */
extern void *text_get(s32);

/* localdecomp:start func_L39_006A3690 */
typedef struct GameInfoWidgetMethods {
    u8 pad0[0x1C];
    void (*setState)(void *, s32, s32);
    u8 pad20[0xC];
    void (*setScale)(void *, f32, f32);
    u8 pad30[0x14];
    void (*setTextOffset)(void *, f32, f32, s32);
    u8 pad48[0x4C];
    void (*setTextScale)(void *, f32);
    u8 pad98[0x4C];
    void (*setListWidth)(void *, f32);
} GameInfoWidgetMethods;
typedef struct GameInfoWidget {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ GameInfoWidgetMethods *methods;
} GameInfoWidget;
typedef struct GameInfoScreen {
    u8 pad0[0x110];
    GameInfoWidget *items[21];
    GameInfoWidget *roster;
    u8 pad168[0x2C8 - 0x168];
    s32 level;
    u8 pad2CC[0x318 - 0x2CC];
    u8 weapons[8];
} GameInfoScreen;

__asm__(".extern D_L39_002486A4, 16");
extern f32 mp_game_info_frame0_y;
__asm__(".extern D_L39_002486A8, 16");
extern f32 mp_game_info_frame0_width;
__asm__(".extern D_L39_002486AC, 16");
extern f32 mp_game_info_frame0_height;
__asm__(".extern D_L39_002486C4, 16");
extern f32 mp_game_info_frame1_y;
__asm__(".extern D_L39_002486C8, 16");
extern f32 mp_game_info_frame1_width;
__asm__(".extern D_L39_002486CC, 16");
extern f32 mp_game_info_frame1_height;
__asm__(".extern D_L39_002486E4, 16");
extern f32 mp_game_info_rows1_x;
__asm__(".extern D_L39_002486E8, 16");
extern f32 mp_game_info_rows1_y;
__asm__(".extern D_L39_002486EC, 16");
extern f32 mp_game_info_rows1_row_step;
__asm__(".extern D_L39_002486F0, 16");
extern f32 mp_game_info_rows1_width;
__asm__(".extern D_L39_00248704, 16");
extern f32 mp_game_info_frame2_y;
__asm__(".extern D_L39_00248708, 16");
extern f32 mp_game_info_frame2_width;
__asm__(".extern D_L39_0024870C, 16");
extern f32 mp_game_info_frame2_height;
__asm__(".extern D_L39_00248724, 16");
extern f32 mp_game_info_rows3_x;
__asm__(".extern D_L39_00248728, 16");
extern f32 mp_game_info_rows3_y;
__asm__(".extern D_L39_0024872C, 16");
extern f32 mp_game_info_rows3_row_step;
__asm__(".extern D_L39_00248730, 16");
extern f32 mp_game_info_rows3_width;
__asm__(".extern D_L39_0024873C, 16");
extern f32 mp_game_info_rows5_x;
__asm__(".extern D_L39_00248740, 16");
extern f32 mp_game_info_rows5_y;
__asm__(".extern D_L39_00248744, 16");
extern f32 mp_game_info_rows5_row_step;
__asm__(".extern D_L39_00248748, 16");
extern f32 mp_game_info_rows5_width;
__asm__(".extern D_L39_00248754, 16");
extern f32 mp_game_info_frame3_y;
__asm__(".extern D_L39_00248758, 16");
extern f32 mp_game_info_frame3_width;
__asm__(".extern D_L39_0024875C, 16");
extern f32 mp_game_info_frame3_height;
__asm__(".extern D_001DCF90_sda, 4");
extern f32 D_001DCF90_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DCFB0_sda, 4");
extern f32 D_001DCFB0_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DCFD0_sda, 4");
extern f32 D_001DCFD0_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DCFE4_sda, 4");
extern f32 D_001DCFE4_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DCFF0_sda, 4");
extern f32 D_001DCFF0_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DD010_sda, 4");
extern f32 D_001DD010_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DD028_sda, 4");
extern f32 D_001DD028_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DD040_sda, 4");
extern f32 D_001DD040_sda __attribute__((section(".sdata")));
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern void mp_menu_set_title(void *, void *);
extern void mp_menu_set_footer_left(void *, void *);
extern void mp_menu_set_footer_right(void *, void *);
extern void mp_menu_status_line_hide(void *);
extern void *mp_memset(void *, s32, s32);
extern void mp_game_info_refresh(void *, s32);
extern void mp_menu_enter(void *);
extern void mp_menu_scroll_arrow_set(void *, s32, u32, f32, f32, f32, f32);
extern void mp_menu_row_bars_set(void *, s32, s32, u32, f32, f32, f32, f32);
extern void mp_game_info_layout(void *);

/* Screen 16 (Game Info). Request a fresh listing and lay out the two panels with Join focused. */
void mp_game_info_open(GameInfoScreen *screen) {
    s32 i;
    s32 j;

    screen->roster->methods->setListWidth(screen->roster, 0.4f);
    screen->roster->methods->setTextScale(screen->roster, 0.9f);
    for (i = 0; i < 24; i++) {
        screen->items[i]->methods->setState(screen->items[i], 2, 0);
    }
    for (i = 5; i < 13; i++) {
        screen->items[i]->methods->setScale(screen->items[i], 0.0f, 0.0f);
    }
    for (i = 0; i < 4; i++) {
        j = i + 1;
        screen->items[j]->methods->setScale(screen->items[j], 0.0f, 0.0f);
    }
    mp_menu_slot_push(0x310000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(screen, text_get(0xFF0));
    mp_menu_set_footer_left(screen, text_get(MP_FOOTER_TEXT));
    mp_menu_set_footer_right(screen, text_get(0xCD5));
    mp_menu_status_line_hide(screen);
    screen->level = -1;
    mp_memset(screen->weapons, 0, 8);
    mp_game_info_refresh(screen, 1);
    mp_menu_enter(screen);
    for (i = 13; i < 19; i++) {
        screen->items[i]->methods->setTextOffset(screen->items[i], mp_game_info_frame1_width - 0.02f, 0.0f, 1);
    }
    mp_menu_scroll_arrow_set(screen, 0, 0x332299DE, D_001DCF90_sda, mp_game_info_frame0_y, mp_game_info_frame0_width, mp_game_info_frame0_height);
    mp_menu_scroll_arrow_set(screen, 1, 0x332299DE, D_001DCFB0_sda, mp_game_info_frame1_y, mp_game_info_frame1_width, mp_game_info_frame1_height);
    mp_menu_row_bars_set(screen, 1, D_001DCFD0_sda, 0x332299DE, mp_game_info_rows1_x, mp_game_info_rows1_y, mp_game_info_rows1_row_step, mp_game_info_rows1_width);
    mp_menu_row_bars_set(screen, 2, 1, 0x332299DE, mp_game_info_rows1_x, D_001DCFE4_sda, mp_game_info_rows1_row_step, mp_game_info_rows1_width);
    mp_menu_scroll_arrow_set(screen, 2, 0x332299DE, D_001DCFF0_sda, mp_game_info_frame2_y, mp_game_info_frame2_width, mp_game_info_frame2_height);
    mp_menu_row_bars_set(screen, 3, D_001DD010_sda, 0x192299DE, mp_game_info_rows3_x, mp_game_info_rows3_y, mp_game_info_rows3_row_step, mp_game_info_rows3_width);
    mp_menu_row_bars_set(screen, 4, 1, 0x332299DE, mp_game_info_rows3_x, 0.3575f, mp_game_info_rows3_row_step, mp_game_info_rows3_width);
    mp_menu_scroll_arrow_set(screen, 3, 0x332299DE, D_001DD040_sda, mp_game_info_frame3_y, mp_game_info_frame3_width, mp_game_info_frame3_height);
    mp_menu_row_bars_set(screen, 5, D_001DD028_sda, 0x332299DE, mp_game_info_rows5_x, mp_game_info_rows5_y, mp_game_info_rows5_row_step, mp_game_info_rows5_width);
    mp_game_info_layout(screen);
}
/* localdecomp:end func_L39_006A3690 */
