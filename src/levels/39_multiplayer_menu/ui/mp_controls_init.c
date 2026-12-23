#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0069D2D8 */
typedef struct ControlsItem {
    s32 type;
    char text[0x34];
    f32 x, y, width, height;
} ControlsItem;

typedef struct ControlsChoice {
    ControlsItem base;
    s32 choiceCount;
    s32 *choices;
    s32 selection;
    u8 pad54[0x70 - 0x54];
} ControlsChoice;

typedef struct ControlsLabel {
    ControlsItem base;
    s32 textMode;
    s32 imageIndex;
} ControlsLabel;

typedef struct ControlsLabel4 {
    ControlsItem base;
    u8 textMode;
    u8 pad49[3];
    s32 imageIndex;
} ControlsLabel4;

typedef struct ControlsSlider {
    ControlsItem base;
    s32 minimum;
    s32 maximum;
    s32 step;
    s32 increment;
    u8 pad58[8];
} ControlsSlider;

typedef struct ControlsPage {
    ControlsItem base;
    s32 pageId;
    s32 itemCount;
    void *items[0x60];
} ControlsPage;

typedef struct ControlsAlignmentData {
    f32 x;
    f32 y;
    s32 alignment;
} ControlsAlignmentData;

extern u8 mp_controls_methods[];
extern u8 mp_controls_image_text[];
extern u8 mp_controls_empty_text[];
extern ControlsAlignmentData mp_control_label_positions[];
void *mp_menu_init(void *);
void mp_menu_item_init(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
s32 text_get(s32);
void mp_menu_build_items(void *, void *);

/* lab_0069D2D8: (item, text, x, y, width, height) Prepare the base item description. */
static __inline__ void lab_0069D2D8(ControlsItem *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    item->type = 0;
    mp_menu_item_init((u8 *)item, text, x, y, width, height);
}

/* S_init_0069D2D8: (item, text, x, y, width, height, count, values) Prepare the choice list
 * description. */
static __inline__ void S_init_0069D2D8(ControlsChoice *item, s32 text, f32 x, f32 y, f32 width, f32 height, s32 count, s32 *values) {
    lab_0069D2D8(&item->base, text, x, y, width, height);
    item->base.type = 3;
    item->choiceCount = count;
    item->choices = values;
    item->selection = 0;
}

/* A_init_0069D2D8: (item, text, x, y, width, height) Prepare the label description. */
static __inline__ void A_init_0069D2D8(ControlsLabel *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    lab_0069D2D8(&item->base, text, x, y, width, height);
    item->base.type = 1;
}

/* C_init_0069D2D8: (item, text, x, y, width, height) Prepare the check box description. */
static __inline__ void C_init_0069D2D8(ControlsLabel *item, s32 text, f32 x, f32 y, f32 width, f32 height) {
    lab_0069D2D8(&item->base, text, x, y, width, height);
    item->base.type = 2;
}

/* B_init_0069D2D8: (item, text, x, y, width, height, limit) Prepare the image panel
 * description. */
static __inline__ void B_init_0069D2D8(ControlsLabel4 *item, s32 text, f32 x, f32 y, f32 width, f32 height, s32 limit) {
    lab_0069D2D8(&item->base, text, x, y, width, height);
    item->base.type = 4;
    item->imageIndex = limit;
    item->textMode = 0;
}

/* N_init_0069D2D8: (item, text, x, y, width, height, value, minimum, maximum) Prepare the
 * slider description. */
static __inline__ void N_init_0069D2D8(ControlsSlider *item, s32 text, f32 x, f32 y, f32 width, f32 height, s32 value, s32 minimum, s32 maximum) {
    lab_0069D2D8(&item->base, text, x, y, width, height);
    item->base.type = 10;
    item->minimum = 0;
    item->maximum = value;
    item->step = minimum;
    item->increment = maximum;
}

/* I_init_0069D2D8: (item, x, y, value) Prepare the controller label description. */
static __inline__ void I_init_0069D2D8(ControlsLabel *item, f32 x, f32 y, s32 value) {
    lab_0069D2D8(&item->base, (s32)mp_controls_empty_text, x, y, 1.0f, 1.0f);
    item->base.type = 0xB;
    item->textMode = value;
}

/* D_init_0069D2D8: (page) Prepare the page description. */
static __inline__ void D_init_0069D2D8(ControlsPage *page) {
    lab_0069D2D8(&page->base, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    page->pageId = 0x2E;
    page->itemCount = 0;
    page->base.x = 0;
    page->base.y = 0;
    page->base.width = 1.0f;
    page->base.height = 1.0f;
}

/* mp_controls_init: (screen) Screen 42 (Controls and Camera). Build the control scheme
 * selector, camera options and twelve controller labels. Return the initialized screen. */
void *mp_controls_init(u8 *const screen)
{
    mp_menu_init(screen);
    *(void **)(screen + 0x60) = mp_controls_methods;
    *(void **)(screen + 0x2A4) = screen + 0x2CC;
    {
        s32 layouts[3] = { text_get(0xF2A), text_get(0xF2B), text_get(0xF29) };
        s32 secondAxisChoices[2] = { text_get(0xF2D), text_get(0xF2C) };
        s32 firstAxisChoices[2] = { text_get(0xF2C), text_get(0xF2D) };
        ControlsChoice layout, axisOne, axisTwo;
        ControlsLabel sensitivityLabel, toggle;
        ControlsLabel4 diagram;
        ControlsSlider sensitivity;
        ControlsLabel diagramLabels[12];
        ControlsPage page;

        S_init_0069D2D8(&layout, text_get(0x18C9), 0.11f, 0.598f, 0.78f, 0.04f, 3, layouts);
        S_init_0069D2D8(&axisOne, text_get(0x191), 0.11f, 0.654f, 0.78f, 0.04f, 2, firstAxisChoices);
        S_init_0069D2D8(&axisTwo, text_get(0x190), 0.11f, 0.71f, 0.78f, 0.04f, 2, secondAxisChoices);
        A_init_0069D2D8(&sensitivityLabel, text_get(0x18CA), 0.11f, 0.766f, 0.78f, 0.04f);
        C_init_0069D2D8(&toggle, text_get(0x149), 0.11f, 0.82199997f, 0.78f, 0.04f);
        B_init_0069D2D8(&diagram, (s32)mp_controls_image_text, 0.5f, 0.346f, 0.8f, 0.39f, 0x47);
        N_init_0069D2D8(&sensitivity, text_get(0x18CA), 0.7875f, 0.766f, 0.195f, 0.04f, 100, 5, 5);
        I_init_0069D2D8(&diagramLabels[0], mp_control_label_positions[0].x, mp_control_label_positions[0].y, mp_control_label_positions[0].alignment);
        I_init_0069D2D8(&diagramLabels[1], mp_control_label_positions[1].x, mp_control_label_positions[1].y, mp_control_label_positions[1].alignment);
        I_init_0069D2D8(&diagramLabels[2], mp_control_label_positions[2].x, mp_control_label_positions[2].y, mp_control_label_positions[2].alignment);
        I_init_0069D2D8(&diagramLabels[3], mp_control_label_positions[3].x, mp_control_label_positions[3].y, mp_control_label_positions[3].alignment);
        I_init_0069D2D8(&diagramLabels[4], mp_control_label_positions[4].x, mp_control_label_positions[4].y, mp_control_label_positions[4].alignment);
        I_init_0069D2D8(&diagramLabels[5], mp_control_label_positions[5].x, mp_control_label_positions[5].y, mp_control_label_positions[5].alignment);
        I_init_0069D2D8(&diagramLabels[6], mp_control_label_positions[6].x, mp_control_label_positions[6].y, mp_control_label_positions[6].alignment);
        I_init_0069D2D8(&diagramLabels[7], mp_control_label_positions[7].x, mp_control_label_positions[7].y, mp_control_label_positions[7].alignment);
        I_init_0069D2D8(&diagramLabels[8], mp_control_label_positions[8].x, mp_control_label_positions[8].y, mp_control_label_positions[8].alignment);
        I_init_0069D2D8(&diagramLabels[9], mp_control_label_positions[9].x, mp_control_label_positions[9].y, mp_control_label_positions[9].alignment);
        I_init_0069D2D8(&diagramLabels[10], mp_control_label_positions[10].x, mp_control_label_positions[10].y, mp_control_label_positions[10].alignment);
        I_init_0069D2D8(&diagramLabels[11], mp_control_label_positions[11].x, mp_control_label_positions[11].y, mp_control_label_positions[11].alignment);
        D_init_0069D2D8(&page);
        page.itemCount = 19;
        page.items[0] = &layout;
        page.items[1] = &axisOne;
        page.items[2] = &axisTwo;
        page.items[3] = &sensitivity;
        page.items[4] = &sensitivityLabel;
        page.items[5] = &toggle;
        page.items[6] = &diagram;
        page.items[7] = &diagramLabels[0];
        page.items[8] = &diagramLabels[1];
        page.items[9] = &diagramLabels[2];
        page.items[10] = &diagramLabels[3];
        page.items[11] = &diagramLabels[4];
        page.items[12] = &diagramLabels[5];
        page.items[13] = &diagramLabels[6];
        page.items[14] = &diagramLabels[7];
        page.items[15] = &diagramLabels[8];
        page.items[16] = &diagramLabels[9];
        page.items[17] = &diagramLabels[10];
        page.items[18] = &diagramLabels[11];
        mp_menu_build_items(screen, &page);
    }
    return screen;
}
/* localdecomp:end func_L39_0069D2D8 */

LINKER_REMNANT("asm/levels", func_L39_0069DA30);
