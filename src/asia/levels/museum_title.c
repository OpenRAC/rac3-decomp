#include "common.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ void (*before_draw[4])(void);
    /* 0x60 */ s32 before_draw_count;
} GuiManagerData;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ GuiManagerData *data;
} GuiManagerAsia;

struct Moby;

extern s32 gui_manager_asia[];
extern GuiManagerAsia *gui_manager_init(void);
extern struct Moby *museum_info_title_moby;
__asm__(".extern museum_info_title_moby, 4");
extern void museum_info_title_draw(void);
s32 gui_manager_queue_before_draw(GuiManagerAsia *manager, void (*callback)(void));

/* Draws the title of the museum's info point MOBY in this frame, before the GUI. */
void museum_info_title_queue(struct Moby *moby) {
    GuiManagerAsia *manager;
    GuiManagerAsia *ready_manager;

    museum_info_title_moby = moby;
    manager = &gui_manager_asia;
    if (manager->data != 0) ready_manager = manager;
    else ready_manager = gui_manager_init();
    gui_manager_queue_before_draw(ready_manager, museum_info_title_draw);
}

/* Queues CALLBACK for this frame, before the GUI is drawn. At most four fit: returns 1, or 0 without room. */
s32 gui_manager_queue_before_draw(GuiManagerAsia *manager, void (*callback)(void)) {
    if (manager->data->before_draw_count >= 4) {
        return 0;
    }
    manager->data->before_draw[manager->data->before_draw_count] = callback;
    manager->data->before_draw_count++;
    return 1;
}
