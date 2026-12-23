#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_widget_state_set.h"

typedef struct S_0067EF00 {
    s32 f0;
    s32 state;
    s32 transition;
} S_0067EF00;

/* localdecomp:start func_L39_0067EF00 */
/*
 * mp_widget_state_set: Moves the widget into state v (stored at +4) and records in +8 which way
 * it moved: from state 2 to 3 gives 1, 3 to 4 gives 2, 3 to 2 gives 6, 4 to 3 gives 5, 4 to 5
 * gives 3 and 5 to 4 gives 4. Returns the previous state.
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
 * mp_widget_state_notify: Calls the widget class's state-change method (vtable +0x1C) with the
 * state v when the widget crosses between the states below 3 and 3 and above, when v is 0, or
 * when the old state is outside 1 to 5. Returns the old state (+4). It does not store v.
 */
typedef struct MpWidgetVtable {
    u8 pad0[0x1c];
    void (*on_state_change)(void *, s32);
} MpWidgetVtable;

typedef struct MpWidget {
    s32 f0;
    s32 state;
    u8 pad8[0x58];
    MpWidgetVtable *vtable;
} MpWidget;

s32 mp_widget_state_notify(MpWidget *widget, s32 state) {
    s32 old_state = widget->state;

    if ((old_state >= 3 && state < 3) || (old_state < 3 && state >= 3) || state == 0 || old_state <= 0 || old_state >= 6) {
        widget->vtable->on_state_change(widget, state);
    }
    return old_state;
}
/* localdecomp:end func_L39_0067EFA0 */

/* localdecomp:start func_L39_0067F010 */
/* Stores x and y at +0x50 and +0x54 of the widget: its position (`mp_widget_get_position` adds it to
   the parent's). */
void mp_widget_set_position(u8 *widget, f32 x, f32 y) { *(f32 *)(widget + 0x50) = x; *(f32 *)(widget + 0x54) = y; }
/* localdecomp:end func_L39_0067F010 */

/* localdecomp:start func_L39_0067F020 */
/* Stores the scale at +0x58 and +0x5C of the widget (1.0 from the constructors;
   `mp_widget_get_scale` reads it). */
void mp_widget_set_scale(u8 *widget, f32 scale_x, f32 scale_y) { *(f32 *)(widget + 0x58) = scale_x; *(f32 *)(widget + 0x5c) = scale_y; }
/* localdecomp:end func_L39_0067F020 */

/* localdecomp:start func_L39_0067F030 */
/*
 * Remembers object as the current menu object (`mp_menu_current_object`) and passes it to `gui_context_select`.
 */
extern void *mp_menu_current_object;
void gui_context_select(void *);

/* from rac4-decomp's func_L01_00446AC0 */
void mp_menu_current_object_set(void *object) {
    mp_menu_current_object = object;
    gui_context_select(object);
}
/* localdecomp:end func_L39_0067F030 */

/* localdecomp:start func_L39_0067F050 */
/*
 * Sets the first GUI slot number (`mp_menu_first_slot`) to arg0 and marks no slot as taken yet
 * (`mp_menu_current_slot` = -1). `mp_menu_slot_push` takes the next slot from it.
 */
extern s32 mp_block_movie_callback;
extern s32 mp_menu_current_slot;

void mp_menu_slot_reset(s32 first_slot) {
    mp_block_movie_callback = first_slot;
    mp_menu_current_slot = -1;
}
/* localdecomp:end func_L39_0067F050 */

/* localdecomp:start func_L39_0067F060 */
/*
 * mp_menu_row_ids_begin: Starts a run of element ids: arg0 is the container and arg1 the first
 * id. It stores them (`mp_menu_row_slot`, `mp_menu_row_root_id`, `mp_menu_row_last_id`, `mp_menu_row_group_id`), makes the element arg1
 * (`pause_three_row_panel_post_draw`) and attaches it to the container (`gui_slot_assign`). mp_menu_row_id_next
 * (`mp_menu_row_id_next`) hands out the following ids.
 */
/* from rac2-decomp style; NOTE: callee `gui_slot_assign` declared s32 return (needed for $v1 choice) */
extern s32 mp_menu_row_slot;
extern s32 mp_menu_row_root_id;
extern s32 mp_menu_frame_container_id;
extern s32 mp_active_visibility_mask;

void pause_three_row_panel_post_draw(s32);
s32 gui_slot_assign(s32, s32);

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
/*
 * mp_menu_row_id_next: Returns the next element id of the run begun by mp_menu_row_ids_begin.
 * After every 17 ids it first makes a new element with the new id and attaches it to the first
 * container (`gui_container_add`), so ids come in groups of 17 chained into one another.
 */
extern s32 mp_menu_row_root_id;
extern s32 mp_menu_frame_container_id;
extern s32 mp_active_visibility_mask;

void pause_three_row_panel_post_draw(s32);
void gui_container_add(s32, s32);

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
/*
 * mp_menu_slot_push: Takes the next GUI slot: the first call takes the base slot `mp_menu_first_slot`,
 * then slot numbers go up by one (4 goes to 13). Saves arg0 as the slot's root element
 * (`mp_menu_slot_root_id`, `mp_menu_slot_last_id`), makes it (`pause_three_row_panel_post_draw`), attaches it (`gui_slot_assign`) and
 * returns the slot.
 */
extern s32 mp_block_movie_callback;
extern s32 mp_menu_slot_root_id;
extern s32 mp_menu_current_slot;
extern s32 mp_menu_widget_container_id;
extern s32 mp_menu_slot_last_id;

void pause_three_row_panel_post_draw(s32);
s32 gui_slot_assign(s32, s32);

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
/*
 * mp_menu_slot_pop: Releases the current GUI slot (`gui_slot_release_mp`) and steps back to the one
 * before it (13 goes back to 4). Returns the slot that was released.
 */
extern s32 mp_menu_current_slot;

void gui_slot_release_mp(s32);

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
/*
 * mp_menu_slot_next_id: Returns the next element id of the current slot, as mp_menu_row_id_next
 * does for the other run: every 17th id first makes a group element and chains it to the slot's
 * root.
 */
extern s32 mp_menu_slot_root_id;
extern s32 mp_menu_widget_container_id;
extern s32 mp_menu_slot_last_id;

void pause_three_row_panel_post_draw(s32);
void gui_container_add(s32, s32);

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
/*
 * mp_chat_message_handle: Handles one received text message (this, a message object with the
 * sender name at +0x1C, the owner at +0x18, the kind at +0x3C and the UTF-8 text at +0x40). The
 * text is converted to the game code page (text_from_utf8_n). Kind 0 (when `mp_chat_text_enabled`
 * allows it) is formatted with the sender name and added to the chat log with mp_chat_text_add.
 * Kind 1 (when `mp_chat_notice_enabled` allows it) depends on the first letter of the text: 'V' and 'C'
 * go on as they are, 'N' reads two numbers into the player record at +0x478 and +0x480, 'R'
 * reads one into +0x470 and sets +0x490, anything else is formatted with an 'M' and the sender
 * name. These (but not 'N' and 'R') go to the notice queue (mp_notice_queue_add).
 */
typedef struct {
    u8 pad0[0x470];
    s32 f470;
    s32 f474;
    s32 f478;
    s32 f47C;
    s32 f480;
    u8 pad484[0x490 - 0x484];
    u8 f490;
} MpResultsScreen;
typedef struct {
    u8 pad0[0xAC];
    MpResultsScreen *fAC;
} MpChatMenuManager;
typedef struct {
    u8 pad0[0x18];
    s32 f18;
    char f1C[0x20];
    s32 f3C;
    char f40[1];
} MpChatMessage;

__asm__(".extern D_L39_00247914, 16");
extern MpChatMenuManager *mp_menu_manager;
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

void mp_chat_message_handle(MpChatMessage *msg) {
    char line[0x70];
    s32 num_a;
    s32 num_b;
    s32 num_c;

    text_from_utf8_n(mp_chat_converted_text, msg->f40, mp_strlen(msg->f40));
    if (msg->f3C == 0 && mp_chat_text_enabled != 0) {
        mp_memset(line, 0, 0x70);
        mp_sprintf(line, mp_chat_line_format, msg->f1C, mp_chat_converted_text);
        mp_chat_text_add(msg->f18, line);
    } else if (msg->f3C == 1 && mp_chat_notice_enabled != 0) {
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
            player = mp_menu_manager->fAC;
            player->f478 = x;
            player->f480 = y;
            return;
        } else if (mp_chat_converted_text[0] == 'R') {
            MpResultsScreen *player = mp_menu_manager->fAC;
            mp_sscanf(mp_chat_converted_text + 1, mp_chat_number_format, &num_c);
            player->f470 = num_c;
            player->f490 = 1;
            return;
        } else {
            mp_sprintf(line, mp_chat_notice_format, 'M', msg->f1C, mp_chat_converted_text + 1);
        }
        mp_notice_queue_add(msg->f18, line);
    }
}
/* localdecomp:end func_L39_0067F210 */
