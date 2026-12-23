#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0xB2 - 0x36];
    s16 fB2;
    u8 padB4[0x100 - 0xB4];
} GameModeHandlerLeaveMoby;

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x4B90 - 0x4958];
    u8 f4B90[1];
    u8 pad2[0x6D28 - 0x4B91];
    u8 fX[1];
} MenuDiscTableView;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 pad[3];
} Menu1c4RowText;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad[3];
} Menu1c4RowView;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;
typedef struct {
    s32 v[12][3];
} OptionsButtonLabels;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 x14;
    u8 pad[3];
} UnlockMenuRow;
typedef struct {
    s32 offset;
    s32 data;
    u16 size;
    s16 kind;
    s16 arg1;
    s16 arg0;
} GuiLayoutEntry;
typedef struct {
    s32 count;
    GuiLayoutEntry entries[1];
} GuiLayoutTable;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 fC;
    u8 pad[11];
} Menu1c4RowPictureView;

/* declared by functions of L01_0049E000.c, which this file was cut from */
extern s32 menu_1c4_current_picture_id;

/* localdecomp:start func_L01_0049E408 */
extern s32 menu_1c4_current_picture_id;
extern s32 menu_1c4_next_picture_id;
extern f32 menu_1c4_slide_step;
__asm__(".extern D_L01_001D94CC, 4");
__asm__(".extern D_L01_001D94D4, 4");
__asm__(".extern D_L01_001D94E4, 4");
extern s32 gui_element_get_position(s32, f32 *, f32 *);
extern s32 gui_element_set_position(s32, f32, f32);

/* Moves the current and next pictures one step left, stopping the next one at the center.
   Returns 1 while still sliding, 0 once it has arrived. */
s32 menu_1c4_slide_to_next(void) {
    f32 incoming_y, incoming_x, current_y, current_x;
    f32 z = 0.0f;
    f32 step;
    s32 sliding;

    current_x = z;
    current_y = z;
    incoming_x = z;
    incoming_y = z;
    sliding = 1;
    gui_element_get_position(menu_1c4_current_picture_id, &current_x, &current_y);
    gui_element_get_position(menu_1c4_next_picture_id, &incoming_x, &incoming_y);
    step = menu_1c4_slide_step;
    incoming_x -= step;
    current_x -= step;
    if (incoming_x < 0.5f) {
        incoming_x = 0.5f;
        sliding = 0;
    }
    gui_element_set_position(menu_1c4_current_picture_id, current_x, current_y);
    gui_element_set_position(menu_1c4_next_picture_id, incoming_x, incoming_y);
    return sliding;
}
/* localdecomp:end func_L01_0049E408 */

/* localdecomp:start func_L01_0049E4B0 */
extern s32 menu_1c4_current_picture_id;
extern s32 menu_1c4_previous_picture_id;
extern f32 menu_1c4_slide_step;
__asm__(".extern D_L01_001D94CC, 4");
__asm__(".extern D_L01_001D94D0, 4");
__asm__(".extern D_L01_001D94E4, 4");
extern s32 gui_element_get_position(s32, f32 *, f32 *);
extern s32 gui_element_set_position(s32, f32, f32);

/* Moves the current and previous pictures one step right, stopping the previous one at the
   center. Returns 1 while still sliding, 0 once it has arrived. */
s32 menu_1c4_slide_to_previous(void) {
    f32 incoming_y, incoming_x, current_y, current_x;
    f32 z = 0.0f;
    f32 step;
    s32 sliding;

    current_x = z;
    current_y = z;
    incoming_x = z;
    incoming_y = z;
    sliding = 1;
    gui_element_get_position(menu_1c4_current_picture_id, &current_x, &current_y);
    gui_element_get_position(menu_1c4_previous_picture_id, &incoming_x, &incoming_y);
    step = menu_1c4_slide_step;
    incoming_x += step;
    current_x += step;
    if (0.5f < incoming_x) {
        incoming_x = 0.5f;
        sliding = 0;
    }
    gui_element_set_position(menu_1c4_current_picture_id, current_x, current_y);
    gui_element_set_position(menu_1c4_previous_picture_id, incoming_x, incoming_y);
    return sliding;
}
/* localdecomp:end func_L01_0049E4B0 */

/* localdecomp:start func_L01_0049E558 */
extern s32 menu_1c4_current_picture_id;
extern s32 menu_1c4_previous_picture_id;
extern s32 menu_1c4_next_picture_id;
__asm__(".extern D_L01_001D94CC, 4");
__asm__(".extern D_L01_001D94D0, 4");
__asm__(".extern D_L01_001D94D4, 4");
extern s32 gui_element_set_position(s32, f32, f32);

/* Puts the three picture elements back in place: the current one at the center, the previous one
   off to the left and the next one off to the right. */
void menu_1c4_place_pictures(void) {
    f32 y = 0.47836399f;

    gui_element_set_position(menu_1c4_current_picture_id, 0.5f, y);
    gui_element_set_position(menu_1c4_previous_picture_id, -0.5f, y);
    gui_element_set_position(menu_1c4_next_picture_id, 1.5f, y);
}
/* localdecomp:end func_L01_0049E558 */
