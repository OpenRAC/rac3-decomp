#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/detail_screen_gui_create.h"
#include "structs/ui_types.h"

typedef struct Obj_4917A0 Obj_4917A0;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj_4917A0 *);
} Vt_4917A0;
struct Obj_4917A0 {
    s32 pad;
    Vt_4917A0 *vt;
};

/* localdecomp:start func_L01_00496B00 */
extern GuiRect detail_screen_rect;
extern s32 gui_l01_container_create(s32);
extern void detail_screen_frame_and_content_create(s32, GuiRect *);
extern void gui_slot_assign(s32, s32);

/* Creates the root container 0x470000, builds the screen's layout inside the rectangle from
   `detail_screen_rect` and puts the root in GUI slot 0xE. */
void detail_screen_gui_create(void) {
    GuiRect rect;

    gui_l01_container_create(0x470000);
    rect = detail_screen_rect;
    detail_screen_frame_and_content_create(0x470000, &rect);
    gui_slot_assign(0xE, 0x470000);
}
/* localdecomp:end func_L01_00496B00 */
