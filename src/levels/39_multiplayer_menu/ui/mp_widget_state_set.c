#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_widget_state_set.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"
#include "structs/globals_ui.h"

typedef struct S_0067EF00 {
    s32 unk_00;
    s32 state;
    s32 transition;
} S_0067EF00;

/* localdecomp:start func_L39_0067EF00 */
/*
 * Moves the widget into state v (stored at +4) and records in +8 which way it moved: from state 2
 * to 3 gives 1, 3 to 4 gives 2, 3 to 2 gives 6, 4 to 3 gives 5, 4 to 5 gives 3 and 5 to 4 gives 4.
 * Returns the previous state.
 */
s32 mp_widget_state_set(S_0067EF00 *widget, s32 state) {
    s32 old_state = widget->state;

    if (old_state == 2) {
        if (state == 3) {
            widget->transition = 1;
        }
    } else if (old_state == 3) {
        if (state == 4) {
            widget->transition = 2;
        } else if (state == 2) {
            widget->transition = 6;
        }
    } else if (old_state == 4) {
        if (state == 3) {
            widget->transition = 5;
        } else if (state == 5) {
            widget->transition = 3;
        }
    } else if (old_state == 5) {
        if (state == 4) {
            widget->transition = state;
        }
    }
    widget->state = state;
    return old_state;
}
/* localdecomp:end func_L39_0067EF00 */

/* localdecomp:start func_L39_0067EFA0 */
/*
 * Tells the widget when it can be selected from now on, or no longer. Returns the old state. It
 * does not store v.
 */
s32 mp_widget_state_notify(struct MpWidget *widget, s32 state) {
    s32 old_state = widget->state;

    if ((old_state >= 3 && state < 3) || (old_state < 3 && state >= 3) || state == 0 || old_state <= 0 || old_state >= 6) {
        ((void (*)(void *, s32))widget->vtable->on_state_change)(widget, state);
    }
    return old_state;
}
/* localdecomp:end func_L39_0067EFA0 */

/* localdecomp:start func_L39_0067F010 */
/* Stores x and y of the widget: its position (`mp_widget_get_position` adds it to the parent's). */
void mp_widget_set_position(struct MpWidgetSetPositionWidget *widget, f32 x, f32 y) { widget->unk_50 = x; widget->unk_54 = y; }
/* localdecomp:end func_L39_0067F010 */

/* localdecomp:start func_L39_0067F020 */
/* Stores the scale of the widget (1.0 from the constructors; `mp_widget_get_scale` reads it). */
void mp_widget_set_scale(struct MpWidgetSetScaleWidget *widget, f32 scale_x, f32 scale_y) { widget->scale_x = scale_x; widget->scale_y = scale_y; }
/* localdecomp:end func_L39_0067F020 */

/* localdecomp:start func_L39_0067F030 */
extern void *mp_menu_current_object;
void gui_context_select(void *);

/*
 * From rac4-decomp's func_L01_00446AC0 Remembers object as the current menu object
 * (`mp_menu_current_object`) and passes it to `gui_context_select`.
 */
void mp_menu_current_object_set(void *object) {
    mp_menu_current_object = object;
    gui_context_select(object);
}
/* localdecomp:end func_L39_0067F030 */

/* localdecomp:start func_L39_0067F050 */
extern s32 mp_block_movie_callback;
extern s32 mp_menu_current_slot;

/*
 * Starts the GUI slots of the menus at `first_slot`, with none in use. Sets the first GUI slot
 * number (`mp_menu_first_slot`) to arg0 and marks no slot as taken yet (`mp_menu_current_slot` =
 * -1). `mp_menu_slot_push` takes the next slot from it.
 */
void mp_menu_slot_reset(s32 first_slot) {
    mp_block_movie_callback = first_slot;
    mp_menu_current_slot = -1;
}
/* localdecomp:end func_L39_0067F050 */

/* localdecomp:start func_L39_0067F060 */
/* from rac2-decomp style; NOTE: callee `gui_slot_assign` declared s32 return (needed for $v1 choice) */
extern s32 mp_menu_row_slot;
extern s32 mp_menu_row_root_id;
extern s32 mp_menu_frame_container_id;
extern s32 mp_active_visibility_mask;

void pause_three_row_panel_post_draw(s32);
s32 gui_slot_assign(s32, s32);

/*
 * Starts the element numbers of the rows at `first_id`, in the slot `container`. It stores them
 * (`mp_menu_row_slot`, `mp_menu_row_root_id`, `mp_menu_row_last_id`, `mp_menu_row_group_id`),
 * makes the element arg1 (`pause_three_row_panel_post_draw`) and attaches it to the container
 * (`gui_slot_assign`). mp_menu_row_id_next (`mp_menu_row_id_next`) hands out the following ids.
 */
void mp_menu_row_ids_begin(s32 container, s32 first_id) {
    mp_menu_row_slot = container;
    mp_menu_row_root_id = first_id;
    mp_active_visibility_mask = first_id;
    pause_three_row_panel_post_draw(first_id);
    gui_slot_assign(mp_menu_row_slot, mp_active_visibility_mask);
    mp_menu_frame_container_id = mp_active_visibility_mask;
}
/* localdecomp:end func_L39_0067F060 */

/* localdecomp:start func_L39_0067F0A0 */

void pause_three_row_panel_post_draw(s32);
void gui_container_add(s32, s32);

/*
 * Returns the next element number of the rows. Every 17th one is a new container. After every 17
 * ids it first makes a new element with the new id and attaches it to the first container
 * (`gui_container_add`), so ids come in groups of 17 chained into one another.
 */
s32 mp_menu_row_id_next(void) {
    if ((mp_active_visibility_mask - mp_menu_row_root_id) % 17 == 0) {
        mp_active_visibility_mask = mp_active_visibility_mask + 1;
        mp_menu_frame_container_id = mp_active_visibility_mask;
        pause_three_row_panel_post_draw(mp_active_visibility_mask);
        gui_container_add(mp_menu_row_root_id, mp_menu_frame_container_id);
    }
    mp_active_visibility_mask = mp_active_visibility_mask + 1;
    return mp_active_visibility_mask;
}
/* localdecomp:end func_L39_0067F0A0 */

/* localdecomp:start func_L39_0067F100 */
extern s32 mp_menu_slot_root_id;
extern s32 mp_menu_widget_container_id;
extern s32 mp_menu_slot_last_id;

void pause_three_row_panel_post_draw(s32);
s32 gui_slot_assign(s32, s32);

/*
 * Takes the next GUI slot for a menu whose element numbers start at `root_id`. Saves arg0 as the
 * slot's root element (`mp_menu_slot_root_id`, `mp_menu_slot_last_id`), makes it
 * (`pause_three_row_panel_post_draw`), attaches it (`gui_slot_assign`) and returns the slot.
 */
s32 mp_menu_slot_push(s32 root_id) {
    if (mp_menu_current_slot == -1) {
        mp_menu_current_slot = mp_block_movie_callback;
    } else if (mp_menu_current_slot == 4) {
        mp_menu_current_slot = 13;
    } else {
        mp_menu_current_slot++;
    }
    mp_menu_slot_root_id = root_id;
    mp_menu_slot_last_id = root_id;
    pause_three_row_panel_post_draw(root_id);
    gui_slot_assign(mp_menu_current_slot, mp_menu_slot_last_id);
    mp_menu_widget_container_id = mp_menu_slot_last_id;
    return mp_menu_current_slot;
}
/* localdecomp:end func_L39_0067F100 */

/* localdecomp:start func_L39_0067F168 */

void gui_slot_release_mp(s32);

/*
 * Gives back the GUI slot of the current menu and returns its number. Releases the current GUI
 * slot (`gui_slot_release_mp`) and steps back to the one before it (13 goes back to 4).
 */
s32 mp_menu_slot_pop(void) {
    s32 slot;

    slot = mp_menu_current_slot;
    gui_slot_release_mp(slot);
    if (mp_menu_current_slot == 13) {
        mp_menu_current_slot = 4;
    } else {
        mp_menu_current_slot = mp_menu_current_slot - 1;
    }
    return slot;
}
/* localdecomp:end func_L39_0067F168 */

/* localdecomp:start func_L39_0067F1B0 */

void pause_three_row_panel_post_draw(s32);
void gui_container_add(s32, s32);

/*
 * Returns the next element number of the menu. Every 17th one is a new container. Returns the next
 * element id of the current slot, as mp_menu_row_id_next does for the other run: every 17th id
 * first makes a group element and chains it to the slot's root.
 */
s32 mp_menu_slot_next_id(void) {
    if ((mp_menu_slot_last_id - mp_menu_slot_root_id) % 17 == 0) {
        mp_menu_slot_last_id = mp_menu_slot_last_id + 1;
        mp_menu_widget_container_id = mp_menu_slot_last_id;
        pause_three_row_panel_post_draw(mp_menu_slot_last_id);
        gui_container_add(mp_menu_slot_root_id, mp_menu_widget_container_id);
    }
    mp_menu_slot_last_id = mp_menu_slot_last_id + 1;
    return mp_menu_slot_last_id;
}
/* localdecomp:end func_L39_0067F1B0 */

/* localdecomp:start func_L39_0067F210 */
typedef struct {
    u8 pad0[0x470];
    s32 unk_470;
    s32 unk_474;
    s32 unk_478;
    s32 unk_47C;
    s32 unk_480;
    u8 pad484[0x490 - 0x484];
    u8 unk_490;
} MpResultsScreen;
typedef struct {
    u8 pad0[0x18];
    s32 owner;
    char unk_1C[0x20];
    s32 unk_3C;
    char unk_40[1];
} MpChatMessage;

__asm__(".extern D_L39_00247914, 16");
extern struct MpMenuManager *mp_menu_manager;
extern u8 mp_chat_converted_text[];
extern char mp_chat_number_format[];
extern char mp_chat_line_format[];
extern char mp_chat_notice_format[];
__asm__(".extern D_L39_0024D764, 16");
extern u8 mp_chat_text_enabled;
__asm__(".extern D_L39_0024D765, 16");
extern u8 mp_chat_notice_enabled;
extern s32 mp_strlen(char *);
extern void text_from_utf8_n(u8 *, char *, s32);
extern void mp_memset(void *, s32, s32);
extern s32 mp_sprintf(void *, char *, ...);
extern s32 mp_sscanf(void *, char *, ...);
extern char *mp_strcpy(void *, void *);
extern void mp_chat_text_add(s32, char *);
extern void mp_notice_queue_add(s32, char *);

/*
 * Shows a chat message that has come in. Handles one received text message (this, a message object
 * with the sender name, the owner, the kind and the UTF-8 text). The text is converted to the game
 * code page (text_from_utf8_n).
 */
void mp_chat_message_handle(MpChatMessage *msg) {
    char line[0x70];
    s32 num_a;
    s32 num_b;
    s32 num_c;

    text_from_utf8_n(mp_chat_converted_text, msg->unk_40, mp_strlen(msg->unk_40));
    if (msg->unk_3C == 0 && mp_chat_text_enabled != 0) {
        mp_memset(line, 0, 0x70);
        mp_sprintf(line, mp_chat_line_format, msg->unk_1C, mp_chat_converted_text);
        mp_chat_text_add(msg->owner, line);
    } else if (msg->unk_3C == 1 && mp_chat_notice_enabled != 0) {
        if (mp_chat_converted_text[0] == 'V' || mp_chat_converted_text[0] == 'C') {
            mp_strcpy(line, mp_chat_converted_text);
        } else if (mp_chat_converted_text[0] == 'N') {
            MpResultsScreen *player;
            s32 x;
            s32 y;
            mp_sscanf(mp_chat_converted_text + 1, mp_chat_number_format, &num_a);
            mp_sscanf(mp_chat_converted_text + 9, mp_chat_number_format, &num_b);
            x = num_a;
            y = num_b;
            player = mp_menu_manager->screens[18];
            player->unk_478 = x;
            player->unk_480 = y;
            return;
        } else if (mp_chat_converted_text[0] == 'R') {
            MpResultsScreen *player = mp_menu_manager->screens[18];
            mp_sscanf(mp_chat_converted_text + 1, mp_chat_number_format, &num_c);
            player->unk_470 = num_c;
            player->unk_490 = 1;
            return;
        } else {
            mp_sprintf(line, mp_chat_notice_format, 'M', msg->unk_1C, mp_chat_converted_text + 1);
        }
        mp_notice_queue_add(msg->owner, line);
    }
}
/* localdecomp:end func_L39_0067F210 */
