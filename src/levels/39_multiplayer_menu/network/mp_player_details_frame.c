#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_camera.h"

LINKER_REMNANT("asm/levels", func_L39_006B32A8);

/* localdecomp:start func_L39_006B32B0 */
extern void mp_menu_elements_create(void *a0, void *p1, void *p2, void *p3, void *p4, void *p5, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);

/* Create the shared frame and highlight elements for Player Details. */
void mp_player_details_frame(void *screen)
{
    s32 elementIds[4];
    mp_menu_elements_create(screen, elementIds, elementIds, elementIds, elementIds, elementIds, 0.5f, 0.3f, 1.0f, 1.0f, 0.0f);
}
/* localdecomp:end func_L39_006B32B0 */

LINKER_REMNANT("asm/levels", func_L39_006B3300);

/* localdecomp:start func_L39_006B3308 */
typedef struct PlayerDetailsItem {
    s32 type;
    char name[0x34];
    f32 x;
    f32 y;
    f32 width;
    f32 height;
} PlayerDetailsItem;
typedef struct PlayerDetailsLabel {
    PlayerDetailsItem base;
    u8 textMode;
    s32 imageIndex;
} PlayerDetailsLabel;
typedef struct PlayerDetailsLabel3 {
    PlayerDetailsItem base;
    char text[0x50];
    u8 pad98[0x8];
} PlayerDetailsLabel3;
typedef struct PlayerDetailsChoice {
    PlayerDetailsItem base;
    f32 u0;
    f32 u1;
    f32 v0;
    f32 v1;
    s32 imageId;
    s32 color;
} PlayerDetailsChoice;
typedef struct PlayerDetailsPage {
    PlayerDetailsItem base;
    s32 pageId;
    s32 itemCount;
    void *items[0x60];
} PlayerDetailsPage;

extern char mp_details_image_item_name[];
extern char mp_details_empty_text[];
extern u8 mp_player_details_methods[];
extern void *mp_menu_init(void *);
extern s32 rand_int_mp(s32, s32);
extern void mp_menu_item_init(u8 *, s32, f32, f32, f32, f32);
extern void mp_strncpy(s32, s32, s32);
extern s32 text_get(s32);
extern void mp_menu_build_items(void *, void *);
__asm__(".extern D_001DD854_sda, 4");
extern f32 D_001DD854_sda;
__asm__(".extern D_001DD858_sda, 4");
extern f32 D_001DD858_sda;
__asm__(".extern D_001DD85C_sda, 4");
extern f32 D_001DD85C_sda;
__asm__(".extern D_001DD860_sda, 4");
extern f32 D_001DD860_sda;
__asm__(".extern D_001DD864_sda, 4");
extern f32 D_001DD864_sda;
__asm__(".extern D_001DD868_sda, 4");
extern f32 D_001DD868_sda;
__asm__(".extern D_001DD86C_sda, 4");
extern f32 D_001DD86C_sda;
__asm__(".extern D_001DD870_sda, 4");
extern f32 D_001DD870_sda;
__asm__(".extern D_001DD874_sda, 4");
extern f32 D_001DD874_sda;
__asm__(".extern D_001DD878_sda, 4");
extern f32 D_001DD878_sda;
__asm__(".extern D_001DD87C_sda, 4");
extern f32 D_001DD87C_sda;
__asm__(".extern D_001DD880_sda, 4");
extern f32 D_001DD880_sda;
__asm__(".extern D_001DD884_sda, 4");
extern f32 D_001DD884_sda;
__asm__(".extern D_001DD888_sda, 4");
extern f32 D_001DD888_sda;
__asm__(".extern D_001DD88C_sda, 4");
extern f32 D_001DD88C_sda;
__asm__(".extern D_001DD890_sda, 4");
extern f32 D_001DD890_sda;
__asm__(".extern D_001DD894_sda, 4");
extern f32 D_001DD894_sda;
__asm__(".extern D_001DD898_sda, 4");
extern f32 D_001DD898_sda;
__asm__(".extern D_001DD89C_sda, 4");
extern f32 D_001DD89C_sda;
__asm__(".extern D_001DD8A0_sda, 4");
extern f32 D_001DD8A0_sda;
__asm__(".extern D_001DD8A4_sda, 4");
extern f32 D_001DD8A4_sda;

/* Prepare the base item description and return its address. */
static __inline__ struct MpMenuItemRecord *item_006B3308(struct MpMenuItemRecord *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    item->item = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
    return item;
}

/* Prepare the label description. */
static __inline__ void plain_006B3308(PlayerDetailsLabel *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    item_006B3308(item, text, x, y, width, height);
    item->base.type = 1;
}

/* Prepare the text display description. */
static __inline__ void text_006B3308(PlayerDetailsLabel3 *item, s32 text, f32 x, f32 y, f32 width, f32 height, char *initialText) {
    item_006B3308(item, text, x, y, width, height);
    item->base.type = 7;
    if (initialText != 0) {
        mp_strncpy((s32)item->text, (s32)initialText, 0x4F);
        item->text[0x4F] = 0;
    } else {
        item->text[0] = 0;
    }
}

/*
 * Screen 27 (Player Details). Build 26 items for player identity, presence, career statistics and
 * account actions. Return the initialized screen.
 */
void *mp_player_details_init(struct MpStatsScreen *screen) {
    PlayerDetailsLabel item0;
    PlayerDetailsLabel3 item1;
    PlayerDetailsLabel item2, item3, item4, item5, item6, item7, item8, item9, item10;
    PlayerDetailsLabel3 item11, item12, item13, item14, item15, item16, item17, item18, item19, item20, item21;
    PlayerDetailsChoice actionOne, actionTwo, actionThree, actionFour;
    PlayerDetailsPage menu;
    PlayerDetailsChoice *actionOnePtr, *actionTwoPtr, *actionThreePtr, *actionFourPtr;
    PlayerDetailsPage *page;
    s32 frame;

    mp_menu_init(screen);
    screen->unk_2A4 = screen->unk_2F4;
    screen->unk_60 = mp_player_details_methods;
    frame = rand_int_mp(0x39, 0x40);

    item_006B3308(&item0, (s32)mp_details_image_item_name, D_001DD854_sda, D_001DD858_sda, D_001DD85C_sda - D_001DD8A4_sda, D_001DD860_sda - D_001DD8A4_sda);
    item0.base.type = 4;
    item0.imageIndex = frame;
    item0.textMode = 0;

    text_006B3308(&item1, (s32)mp_details_empty_text, D_001DD864_sda, D_001DD868_sda, D_001DD86C_sda, D_001DD870_sda, mp_details_empty_text);

    plain_006B3308(&item2, text_get(0x15D7), D_001DD894_sda, D_001DD898_sda + (D_001DD8A0_sda - D_001DD8A4_sda) * -2.0f / 5.0f, D_001DD89C_sda - D_001DD8A4_sda, 0.05f);
    plain_006B3308(&item3, text_get(0xF8D), D_001DD894_sda, D_001DD898_sda + BY_VERSION(-(D_001DD8A0_sda - D_001DD8A4_sda) / 5.0f, -(D_001DD8A0_sda - D_001DD8A4_sda) / 5.0f, (D_001DD8A0_sda - D_001DD8A4_sda) * -0.2f), D_001DD89C_sda - D_001DD8A4_sda, 0.05f);
    plain_006B3308(&item4, text_get(0x15CD), D_001DD894_sda, D_001DD898_sda + (D_001DD8A0_sda - D_001DD8A4_sda) * 0.0f / 5.0f, D_001DD89C_sda - D_001DD8A4_sda, 0.05f);
    plain_006B3308(&item5, text_get(0xF8F), D_001DD894_sda, D_001DD898_sda + (D_001DD8A0_sda - D_001DD8A4_sda) * 0.0f / 5.0f, D_001DD89C_sda - D_001DD8A4_sda, 0.05f);
    plain_006B3308(&item6, text_get(0xF90), D_001DD894_sda, D_001DD898_sda + (D_001DD8A0_sda - D_001DD8A4_sda) / 5.0f, D_001DD89C_sda - D_001DD8A4_sda, 0.05f);
    plain_006B3308(&item7, text_get(0xF91), D_001DD894_sda, D_001DD898_sda + (D_001DD8A0_sda - D_001DD8A4_sda) / 5.0f, D_001DD89C_sda - D_001DD8A4_sda, 0.05f);
    plain_006B3308(&item8, text_get(0xF92), D_001DD894_sda, D_001DD898_sda + (D_001DD8A0_sda - D_001DD8A4_sda) * 2.0f / 5.0f, D_001DD89C_sda - D_001DD8A4_sda, 0.05f);
    plain_006B3308(&item9, text_get(0xF93), D_001DD894_sda, D_001DD898_sda + (D_001DD8A0_sda - D_001DD8A4_sda) * 2.0f / 5.0f, D_001DD89C_sda - D_001DD8A4_sda, 0.05f);
    plain_006B3308(&item10, text_get(0xF94), D_001DD894_sda, D_001DD898_sda + (D_001DD8A0_sda - D_001DD8A4_sda) * 2.0f / 5.0f, D_001DD89C_sda - D_001DD8A4_sda, 0.05f);

    text_006B3308(&item11, text_get(0xF8A), D_001DD874_sda - D_001DD87C_sda * 0.5f + D_001DD8A4_sda, D_001DD878_sda + BY_VERSION(-(D_001DD880_sda - D_001DD8A4_sda) / 3.0f, -(D_001DD880_sda - D_001DD8A4_sda) / 3.0f, (D_001DD880_sda - D_001DD8A4_sda) * -0.33333334f), 0.2f, 0.05f, mp_details_empty_text);
    text_006B3308(&item12, text_get(0x10FC), D_001DD874_sda - D_001DD87C_sda * 0.5f + D_001DD8A4_sda, D_001DD878_sda + (D_001DD880_sda - D_001DD8A4_sda) * 0.0f / 3.0f, 0.2f, 0.05f, mp_details_empty_text);
    text_006B3308(&item13, text_get(0xF67), D_001DD874_sda - D_001DD87C_sda * 0.5f + D_001DD8A4_sda, D_001DD878_sda + (D_001DD880_sda - D_001DD8A4_sda) / 3.0f, 0.2f, 0.05f, mp_details_empty_text);

    text_006B3308(&item14, text_get(0x1101), D_001DD884_sda - D_001DD88C_sda * 0.5f + D_001DD8A4_sda, D_001DD888_sda + (D_001DD890_sda - D_001DD8A4_sda) * -3.5f * 0.125f, 0.2f, 0.05f, mp_details_empty_text);
    text_006B3308(&item15, text_get(0x160B), D_001DD884_sda - D_001DD88C_sda * 0.5f + D_001DD8A4_sda, D_001DD888_sda + (D_001DD890_sda - D_001DD8A4_sda) * -2.5f * 0.125f, 0.2f, 0.15f, mp_details_empty_text);
    text_006B3308(&item16, text_get(0x12A4), D_001DD884_sda - D_001DD88C_sda * 0.5f + D_001DD8A4_sda, D_001DD888_sda + (D_001DD890_sda - D_001DD8A4_sda) * -1.5f * 0.125f, 0.2f, 0.05f, mp_details_empty_text);
    text_006B3308(&item17, text_get(0x1334), D_001DD884_sda - D_001DD88C_sda * 0.5f + D_001DD8A4_sda, D_001DD888_sda + (D_001DD890_sda - D_001DD8A4_sda) * -0.5f * 0.125f, 0.2f, 0.05f, mp_details_empty_text);
    text_006B3308(&item18, text_get(0x1335), D_001DD884_sda - D_001DD88C_sda * 0.5f + D_001DD8A4_sda, D_001DD888_sda + (D_001DD890_sda - D_001DD8A4_sda) * 0.5f * 0.125f, 0.2f, 0.05f, mp_details_empty_text);
    text_006B3308(&item19, text_get(0x1336), D_001DD884_sda - D_001DD88C_sda * 0.5f + D_001DD8A4_sda, D_001DD888_sda + (D_001DD890_sda - D_001DD8A4_sda) * 1.5f * 0.125f, 0.2f, 0.05f, mp_details_empty_text);
    text_006B3308(&item20, text_get(0x1337), D_001DD884_sda - D_001DD88C_sda * 0.5f + D_001DD8A4_sda, D_001DD888_sda + (D_001DD890_sda - D_001DD8A4_sda) * 2.5f * 0.125f, 0.2f, 0.05f, mp_details_empty_text);
    text_006B3308(&item21, text_get(0x133E), D_001DD884_sda - D_001DD88C_sda * 0.5f + D_001DD8A4_sda, D_001DD888_sda + (D_001DD890_sda - D_001DD8A4_sda) * 3.5f * 0.125f, 0.2f, 0.05f, mp_details_empty_text);

    actionOnePtr = &actionOne;
    item_006B3308(actionOnePtr, (s32)mp_details_empty_text, D_001DD884_sda + (D_001DD88C_sda * 0.5f - D_001DD8A4_sda - 0.015f) - 0.0f, D_001DD888_sda + (D_001DD890_sda - D_001DD8A4_sda) * -2.5f * 0.125f, 0.03f, 0.04f);
    actionOne.base.type = 12;
    actionOnePtr->imageId = 0xED26;
    actionOne.u0 = 0.0f;
    actionOne.v0 = 0.0f;
    actionOnePtr->u1 = 1.0f;
    actionOnePtr->v1 = 1.0f;
    actionOnePtr->color = 0x706EC8FF;
    actionTwoPtr = &actionTwo;
    item_006B3308(actionTwoPtr, (s32)mp_details_empty_text, D_001DD884_sda + (D_001DD88C_sda * 0.5f - D_001DD8A4_sda - 0.015f) - 0.04f, D_001DD888_sda + (D_001DD890_sda - D_001DD8A4_sda) * -2.5f * 0.125f, 0.03f, 0.04f);
    actionTwo.base.type = 12;
    actionTwoPtr->imageId = 0xED26;
    actionTwo.u0 = 0.0f;
    actionTwo.v0 = 0.0f;
    actionTwoPtr->u1 = 1.0f;
    actionTwoPtr->v1 = 1.0f;
    actionTwoPtr->color = 0x706EC8FF;
    actionThreePtr = &actionThree;
    item_006B3308(actionThreePtr, (s32)mp_details_empty_text, D_001DD884_sda + (D_001DD88C_sda * 0.5f - D_001DD8A4_sda - 0.015f) - 0.08f, D_001DD888_sda + (D_001DD890_sda - D_001DD8A4_sda) * -2.5f * 0.125f, 0.03f, 0.04f);
    actionThree.base.type = 12;
    actionThreePtr->imageId = 0xED26;
    actionThree.u0 = 0.0f;
    actionThree.v0 = 0.0f;
    actionThreePtr->u1 = 1.0f;
    actionThreePtr->v1 = 1.0f;
    actionThreePtr->color = 0x706EC8FF;
    actionFourPtr = &actionFour;
    item_006B3308(actionFourPtr, (s32)mp_details_empty_text, D_001DD884_sda + (D_001DD88C_sda * 0.5f - D_001DD8A4_sda - 0.015f) - 0.12f, D_001DD888_sda + (D_001DD890_sda - D_001DD8A4_sda) * -2.5f * 0.125f, 0.03f, 0.04f);
    actionFour.base.type = 12;
    actionFourPtr->imageId = 0xED26;
    actionFour.u0 = 0.0f;
    actionFour.v0 = 0.0f;
    actionFourPtr->u1 = 1.0f;
    actionFourPtr->v1 = 1.0f;
    actionFourPtr->color = 0x706EC8FF;

    page = &menu;
    item_006B3308(page, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    menu.itemCount = 0;
    menu.base.x = 0;
    menu.base.y = 0;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
    menu.itemCount = 26;
    menu.items[0] = &item0;
    menu.items[1] = &item1;
    menu.items[2] = &item2;
    menu.items[3] = &item3;
    menu.items[4] = &item4;
    menu.items[5] = &item5;
    menu.items[6] = &item6;
    menu.items[7] = &item7;
    menu.items[8] = &item8;
    menu.items[9] = &item9;
    menu.items[10] = &item10;
    menu.items[11] = &item11;
    menu.items[12] = &item12;
    menu.items[18] = &item16;
    menu.items[17] = &item21;
    menu.items[19] = &item14;
    menu.items[20] = &item13;
    menu.items[13] = &item17;
    menu.items[14] = &item18;
    menu.items[15] = &item19;
    menu.items[16] = &item20;
    menu.items[21] = &item15;
    menu.items[22] = actionOnePtr;
    menu.items[23] = actionTwoPtr;
    menu.items[24] = actionThreePtr;
    menu.items[25] = actionFourPtr;
    mp_menu_build_items(screen, page);
    return screen;
}
/* localdecomp:end func_L39_006B3308 */

LINKER_REMNANT("asm/levels", func_L39_006B41E0);
