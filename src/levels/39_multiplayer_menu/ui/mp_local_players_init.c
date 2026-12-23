#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_006AC860.c, which this file was cut from */
extern s32 text_get(s32);

/* localdecomp:start func_L39_006ACEA8 */
typedef struct LocalPlayersItem {
    s32 type;
    char text[0x34];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
} LocalPlayersItem;
typedef struct LocalPlayersLabel {
    LocalPlayersItem base;
    s32 textMode;
    s32 imageIndex;
} LocalPlayersLabel;
typedef struct LocalPlayersLabel3 {
    LocalPlayersItem base;
    u8 textMode;
    s32 imageIndex;
} LocalPlayersLabel3;
typedef struct LocalPlayersChoice {
    LocalPlayersItem base;
    f32 u0;
    f32 u1;
    f32 v0;
    f32 v1;
    s32 imageId;
    s32 color;
} LocalPlayersChoice;
typedef struct LocalPlayersPage {
    LocalPlayersItem base;
    s32 pageId;
    s32 itemCount;
    void *items[0x60];
} LocalPlayersPage;
typedef struct LocalPlayersWidget {
    u8 pad[0x60];
    u8 *methods;
    u8 pad64[0x2A4 - 0x64];
    u8 *storage;
    u8 pad2A8[0x3C4 - 0x2A8];
    u8 itemData[1];
} LocalPlayersWidget;
extern void *mp_menu_init(void *);
extern void mp_menu_item_init(u8 *, s32, f32, f32, f32, f32);
extern void mp_menu_build_items(void *, void *);
extern s32 text_get(s32);
extern u8 mp_local_players_methods[];
extern char mp_local_players_blank_text[];
extern f32 mp_local_players_team_column_x;
extern f32 mp_local_players_skin_column_x;
extern f32 mp_local_players_team_column_width;
extern f32 mp_local_players_skin_column_width;
extern f32 D_001DD3F4_sda;
extern f32 D_001DD3F8_sda;
extern f32 D_001DD3FC_sda;
extern f32 D_001DD400_sda;
extern f32 D_001DD404_sda;
extern f32 D_001DD408_sda;
extern f32 D_001DD410_sda;
extern f32 D_001DD414_sda;
extern f32 D_001DD418_sda;
extern f32 D_001DD41C_sda;
extern f32 D_001DD420_sda;
extern f32 D_001DD424_sda;
extern f32 D_001DD428_sda;
extern f32 D_001DD42C_sda;
extern f32 D_001DD430_sda;
extern f32 D_001DD438_sda;
extern f32 D_001DD440_sda;
extern f32 D_001DD444_sda;
extern f32 D_001DD450_sda;
extern f32 D_001DD460_sda;
extern f32 D_001DD46C_sda;
extern f32 D_001DD470_sda;

__asm__(".extern D_001DD3F4_sda, 4");
__asm__(".extern D_001DD3F8_sda, 4");
__asm__(".extern D_001DD3FC_sda, 4");
__asm__(".extern D_001DD400_sda, 4");
__asm__(".extern D_001DD404_sda, 4");
__asm__(".extern D_001DD408_sda, 4");
__asm__(".extern D_001DD410_sda, 4");
__asm__(".extern D_001DD414_sda, 4");
__asm__(".extern D_001DD418_sda, 4");
__asm__(".extern D_001DD41C_sda, 4");
__asm__(".extern D_001DD420_sda, 4");
__asm__(".extern D_001DD424_sda, 4");
__asm__(".extern D_001DD428_sda, 4");
__asm__(".extern D_001DD42C_sda, 4");
__asm__(".extern D_001DD430_sda, 4");
__asm__(".extern D_001DD438_sda, 4");
__asm__(".extern D_001DD440_sda, 4");
__asm__(".extern D_001DD444_sda, 4");
__asm__(".extern D_001DD450_sda, 4");
__asm__(".extern D_001DD460_sda, 4");
__asm__(".extern D_001DD46C_sda, 4");
__asm__(".extern D_001DD470_sda, 4");



/* lab_006ACEA8: (item, text, x, y, width, height) Prepare the label description. */
static __inline__ void lab_006ACEA8(LocalPlayersLabel *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    item->base.type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
    item->base.type = 1;
}
/* chk_006ACEA8: (item, x, y, width, height) Prepare the item description. */
static __inline__ void chk_006ACEA8(LocalPlayersChoice *item, f32 x, f32 y, f32 width, f32 height) {
    item->base.type = 0;
    mp_menu_item_init((u8 *)item, (s32)mp_local_players_blank_text, x, y, width, height);
    item->base.type = 0xC;
    item->imageId = 0xED3D;
    item->u0 = 0.0f;
    item->v0 = 0.0f;
    item->u1 = 1.0f;
    item->v1 = 1.0f;
    item->color = 0x706EC8FF;
}
/* sld_006ACEA8: (item, text, x, y, width, height, max) Prepare the image panel description. */
static __inline__ void sld_006ACEA8(LocalPlayersLabel3 *item, s32 text, f32 x, f32 y, f32 width, f32 height, s32 max) {
    item->base.type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
    item->base.type = 4;
    item->imageIndex = max;
    item->textMode = 0;
}
/* list_006ACEA8: (page) Prepare the page description. */
static __inline__ void list_006ACEA8(LocalPlayersPage *page) {
    page->base.type = 0;
    mp_menu_item_init((u8 *)page, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->base.x = 0.0f;
    page->itemCount = 0;
    page->base.y = 0.0f;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
}

/* mp_local_players_init: (screen) Screen 23 (local staging). Build the match summary and four
 * rows of local player controls. Return the initialized screen. */
void *mp_local_players_init(LocalPlayersWidget *const screen) {
    LocalPlayersLabel mapLabel;
    LocalPlayersLabel modeLabel;
    LocalPlayersLabel timeLabel;
    LocalPlayersLabel start;
    LocalPlayersLabel3 preview;
    LocalPlayersLabel playerHeading;
    LocalPlayersLabel teamHeading;
    LocalPlayersLabel skinHeading;
    LocalPlayersLabel name1;
    LocalPlayersChoice teamIcon1;
    LocalPlayersLabel skin1;
    LocalPlayersChoice status1;
    LocalPlayersLabel name2;
    LocalPlayersChoice teamIcon2;
    LocalPlayersLabel skin2;
    LocalPlayersChoice status2;
    LocalPlayersLabel name3;
    LocalPlayersChoice teamIcon3;
    LocalPlayersLabel skin3;
    LocalPlayersChoice status3;
    LocalPlayersLabel name4;
    LocalPlayersChoice teamIcon4;
    LocalPlayersLabel skin4;
    LocalPlayersChoice status4;
    LocalPlayersPage list;

    mp_menu_init(screen);
    screen->methods = mp_local_players_methods;
    screen->storage = screen->itemData;
    lab_006ACEA8(&mapLabel, (s32)mp_local_players_blank_text, D_001DD3F4_sda, D_001DD3F8_sda, D_001DD3FC_sda, D_001DD400_sda);
    lab_006ACEA8(&modeLabel, (s32)mp_local_players_blank_text, D_001DD404_sda, D_001DD408_sda + (D_001DD410_sda - D_001DD444_sda) * -0.5f * 0.5f, D_001DD41C_sda - D_001DD444_sda, D_001DD41C_sda - D_001DD444_sda);
    lab_006ACEA8(&timeLabel, (s32)mp_local_players_blank_text, D_001DD404_sda, D_001DD408_sda + (D_001DD410_sda - D_001DD444_sda) * 0.5f * 0.5f, D_001DD41C_sda - D_001DD444_sda, D_001DD41C_sda - D_001DD444_sda);
    lab_006ACEA8(&start, text_get(0xFF9), D_001DD414_sda, D_001DD418_sda + (D_001DD420_sda - D_001DD444_sda) * 0.0f * 0.5f, D_001DD41C_sda - D_001DD444_sda, 0.05f);
    sld_006ACEA8(&preview, (s32)mp_local_players_blank_text, D_001DD424_sda, D_001DD428_sda, D_001DD42C_sda - D_001DD444_sda, D_001DD430_sda - D_001DD444_sda, 0x25);
    lab_006ACEA8(&playerHeading, text_get(0x1332), D_001DD450_sda, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * -2.0f / 5.0f, D_001DD460_sda, 0.05f);
    lab_006ACEA8(&teamHeading, text_get(0x1631), mp_local_players_team_column_x, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * -2.0f / 5.0f, mp_local_players_team_column_width, 0.05f);
    lab_006ACEA8(&skinHeading, text_get(0x1632), mp_local_players_skin_column_x, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * -2.0f / 5.0f, mp_local_players_skin_column_width, 0.05f);
    lab_006ACEA8(&name1, (s32)mp_local_players_blank_text, D_001DD450_sda, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * -1.0f / 5.0f, D_001DD460_sda, 0.05f);
    chk_006ACEA8(&teamIcon1, mp_local_players_team_column_x, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * -1.0f / 5.0f, D_001DD46C_sda * 0.7f, D_001DD470_sda * 0.7f);
    lab_006ACEA8(&skin1, (s32)mp_local_players_blank_text, mp_local_players_skin_column_x, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * -1.0f / 5.0f, mp_local_players_skin_column_width, 0.05f);
    chk_006ACEA8(&status1, mp_local_players_team_column_x, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * -1.0f / 5.0f, D_001DD46C_sda, D_001DD470_sda);
    lab_006ACEA8(&name2, (s32)mp_local_players_blank_text, D_001DD450_sda, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * 0.0f / 5.0f, D_001DD460_sda, 0.05f);
    chk_006ACEA8(&teamIcon2, mp_local_players_team_column_x, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * 0.0f / 5.0f, D_001DD46C_sda * 0.7f, D_001DD470_sda * 0.7f);
    lab_006ACEA8(&skin2, (s32)mp_local_players_blank_text, mp_local_players_skin_column_x, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * 0.0f / 5.0f, mp_local_players_skin_column_width, 0.05f);
    chk_006ACEA8(&status2, mp_local_players_team_column_x, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * 0.0f / 5.0f, D_001DD46C_sda, D_001DD470_sda);
    lab_006ACEA8(&name3, (s32)mp_local_players_blank_text, D_001DD450_sda, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * 1.0f / 5.0f, D_001DD460_sda, 0.05f);
    chk_006ACEA8(&teamIcon3, mp_local_players_team_column_x, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * 1.0f / 5.0f, D_001DD46C_sda * 0.7f, D_001DD470_sda * 0.7f);
    lab_006ACEA8(&skin3, (s32)mp_local_players_blank_text, mp_local_players_skin_column_x, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * 1.0f / 5.0f, mp_local_players_skin_column_width, 0.05f);
    chk_006ACEA8(&status3, mp_local_players_team_column_x, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * 1.0f / 5.0f, D_001DD46C_sda, D_001DD470_sda);
    lab_006ACEA8(&name4, (s32)mp_local_players_blank_text, D_001DD450_sda, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * 2.0f / 5.0f, D_001DD460_sda, 0.05f);
    chk_006ACEA8(&teamIcon4, mp_local_players_team_column_x, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * 2.0f / 5.0f, D_001DD46C_sda * 0.7f, D_001DD470_sda * 0.7f);
    lab_006ACEA8(&skin4, (s32)mp_local_players_blank_text, mp_local_players_skin_column_x, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * 2.0f / 5.0f, mp_local_players_skin_column_width, 0.05f);
    chk_006ACEA8(&status4, mp_local_players_team_column_x, D_001DD438_sda + (D_001DD440_sda - D_001DD444_sda) * 2.0f / 5.0f, D_001DD46C_sda, D_001DD470_sda);
    list_006ACEA8(&list);
    list.itemCount = 24;
    list.items[0] = &mapLabel;
    list.items[1] = &modeLabel;
    list.items[2] = &timeLabel;
    list.items[3] = &start;
    list.items[4] = &preview;
    list.items[5] = &playerHeading;
    list.items[6] = &teamHeading;
    list.items[7] = &skinHeading;
    list.items[8] = &name1;
    list.items[16] = &teamIcon1;
    list.items[20] = &skin1;
    list.items[12] = &status1;
    list.items[9] = &name2;
    list.items[17] = &teamIcon2;
    list.items[21] = &skin2;
    list.items[13] = &status2;
    list.items[10] = &name3;
    list.items[18] = &teamIcon3;
    list.items[22] = &skin3;
    list.items[14] = &status3;
    list.items[11] = &name4;
    list.items[19] = &teamIcon4;
    list.items[23] = &skin4;
    list.items[15] = &status4;
    mp_menu_build_items(screen, &list);
    return screen;
}
/* localdecomp:end func_L39_006ACEA8 */

LINKER_REMNANT("asm/levels", func_L39_006AD970);
