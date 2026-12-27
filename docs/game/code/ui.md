# Code index: ui

Every file with functions of this system, with one line about the main function of each. How the system works is in
[ui.md](../ui.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/ui/`

| File | Functions | What it has |
|---|---:|---|
| `agent_pod_list_full.c` | 1 | Returns 1 when all 12 slots of the live agent pod list are taken, 0 otherwise. |
| `agent_pod_list_remove.c` | 9 | Takes a pod out of the 12-slot list of live agent pods: clears the first slot that holds it. |
| `append_screen_rect_packet.c` | 6 | Appends a flat, alpha-blended screen rectangle from (a0, a1) to (a2, a3) in the color p4 to the display list. |
| `block_pool_destroy_l01.c` | 1 | Destructor: sets the object's vtable to `block_pool_vtable_l01` and, when bit 0 of the flags is set, frees the object. |
| `box_frame_draw_mp.c` | 2 | Draws the decorative frame of a box from screen row p0 to p1 and column p2 to p3 using the models kept in obj, with the given alpha and color. |
| `cheats_menu_start.c` | 2 | The options screen's setup; `cheats_menu_update` below is its update (both use `cheats_menu_rows` and `cheat_option_values`). |
| `cheats_menu_stop.c` | 5 | Stop callback of the options list screen: releases its slots, list, image loader and buffer, and reloads Clank's textures if the option at `cheat_clank_texture_on` changed. |
| `code_entry_screen_update.c` | 1 | Updates the museum's code-entry screen: builds it on first use, lets the pad move between eight letter slots and cycle each through blank and A to Z, and on Start checks the entry. |
| `container_widget_get_bounds_mp.c` | 1 | Computes a widget's rectangle (left, top, right, bottom) inside parent_rect: its position is a fraction of the parent and its size is taken as is, centered on the position unless use_alignment lets the widget's alignment bits choose an edge. |
| `death_fade_update.c` | 2 | Registers itself for `death_fade_start`; when that sets state 2, fades to black, ends Inferno Mode if it is running, marks the hero's death as reported and returns to state 1. |
| `death_list_update.c` | 66 | Updates every entry of the death list: counts its value down from 1, tints and draws the dying moby according to the entry's kind (0-7) each frame, and once the value reaches 0 passes the moby to the entry's callback or removes it. |
| `detail_screen_description_layout.c` | 4 | Draws an outline around the rectangle and lays out a heading (`detail_screen_heading_create`) above a text box (`detail_screen_textbox_create`) inside it. |
| `detail_screen_frame_and_content_create.c` | 1 | Builds the standard frame and footer under root 0x470001, then lays out the screen's content below container a0 inside rect. |
| `detail_screen_gui_create.c` | 1 | Creates the root container 0x470000, builds the screen's layout inside the rectangle from `detail_screen_rect` and puts the root in GUI slot 0xE. |
| `detail_screen_heading_create.c` | 1 | Creates the heading text, shrunk to fit the width, with a divider sprite below it, and adds both to the parent. |
| `detail_screen_icon_row_create.c` | 1 | Creates an outline with three equal-width sprites side by side inside it. |
| `detail_screen_picture_create.c` | 1 | Creates an outline with the picture sprite (element 0x47001C) inside it, offset and resized by tunable pixel amounts. |
| `detail_screen_preview_layout.c` | 1 | Splits the area into a picture (`detail_screen_picture_create`) above and a footer row (`detail_screen_footer_create`) below. |
| `detail_screen_text_pair_create.c` | 1 | Creates an outline with two empty texts stacked above and below its center. |
| `detail_screen_textbox_create.c` | 2 | Shrinks the rectangle by a margin and creates a scrolling text box filling it. |
| `disc_read_menu_mp.c` | 1 | Reads sectors from disc with the menu's read mode (spindle byte from `disc_read_mode_mp`) and clears the retry counters. |
| `display_list_add_draw_env.c` | 1 | Appends to the display list a reference to the draw environment packet, then an inline copy of the scissor packet. |
| `display_list_add_image_upload.c` | 2 | Appends to the display list the transfer of a w by h 32-bit image from src to GS memory at dst, in strips of 32 rows, and returns the matching TEX0 value. |
| `display_list_send.c` | 1 | Ends the frame's display list and sends it to VIF1 by DMA, tracking the largest size used. |
| `display_list_tail_reserve_mp.c` | 1 | from rac2-decomp's func_00288970, renamed |
| `draw_env_put_mp.c` | 1 | Sends the display environment at `draw_env_block_mp`[0] to the GS. |
| `draw_hud_sprite_subpixel.c` | 1 | Draws a HUD sprite as a textured rectangle with subpixel (1/16 pixel) position and size, tinted by col with alpha a. |
| `draw_screen_overlay.c` | 1 | Draws a full-screen overlay: one texture (0x42) mirrored into the four quarters of the screen, then a second texture stretched over the whole of it. |
| `floor_button_update.c` | 1 | Update for a floor button: it rests until pressed, sinks, alerts its group while down, then rises again unless set to stay down. |
| `frame_widget_get_bounds_alt_mp.c` | 1 | Computes a widget's rectangle (left, top, right, bottom) inside parent_rect: its position is a fraction of the parent and its size is taken as is, centered on the position unless use_alignment lets the widget's alignment bits choose an edge. |
| `frame_widget_get_bounds_mp.c` | 1 | Computes a widget's rectangle (left, top, right, bottom) inside parent_rect: its position is a fraction of the parent and its size is taken as is, centered on the position unless use_alignment lets the widget's alignment bits choose an edge. |
| `galaxy_map_animate.c` | 3 | Advances the planet map's animation one frame: applies the zoom and pan steps, then runs the state machine that zooms out, pans to the newly selected planet, waits for its image and zooms back in. |
| `galaxy_map_list_build.c` | 2 | Fills the planet table `galaxy_map_entries` from the levels listed in `galaxy_map_level_list`, leaving some level numbers out, then sets up the list widget and writes each entry's name into it. |
| `galaxy_map_list_input.c` | 7 | Handles the planet list's input: cross chooses the entry, square opens another screen, and start, select or triangle leave. |
| `galaxy_map_menu_build.c` | 1 | Builds the pause menu's planet map page: first finds the widest planet title to size the list text, then creates the list, the map image with its marker, the detail texts and the image loaders, and selects the first visitable planet or the one asked for beforehand. |
| `galaxy_map_preselect.c` | 6 | Asks the planet map to start with a level selected. |
| `galaxy_map_travel.c` | 5 | Called when a planet is chosen: unless it is level 0 or 1, the current level, or level 3 while on level 6, requests travel to that level and leaves the menu. |
| `get_frame_texture.c` | 1 | Returns the GS TEX0 register value for a HUD texture. |
| `gui_button_label_frame_layout.c` | 3 | Lays out the frame behind button label number p: sizes it to the label's text and alignment, placing the panel, its inner panel and a drop shadow. |
| `gui_container_add_eight.c` | 2 | Adds eight elements to a container's child list. |
| `gui_container_add_three.c` | 1 | Adds three elements to a container's child list. |
| `gui_container_set_flags.c` | 1 | Sets or clears mask bits in a container element's block flags (bit 1 clips children to its rectangle). |
| `gui_container_set_flags_and_gui_textbox_set_flags.c` | 2 | Sets the two mode bits of a text block element from two 0/1 arguments: bit 1 follows mode_a, bit 2 is the inverse of mode_b. |
| `gui_context_index.c` | 1 | Returns the index of the GUI manager's current context (-1 without one), setting the manager up first if needed. |
| `gui_create_from_table.c` | 1 | Creates the GUI elements described by a table ending in id 0: containers, models, sprites, outlines, shadowed texts and text boxes, with optional alignment, hiding and parent for each. |
| `gui_element_set_bar_width.c` | 9 | Sizes a GUI bar element by value / max (at most 1, and 0 for a negative max) times its full width. |
| `gui_element_set_flags.c` | 3 | Finds a GUI element by id and passes two values to its type's handler from the table `gui_model_handlers_l01`. |
| `gui_elements_build_from_table.c` | 1 | Builds or adjusts GUI elements from a table that ends at a zero id. |
| `gui_frame_build_default_footer.c` | 1 | Builds a GUI frame with gui_frame_build using the fixed footer strings 0x124 (left) and 0x177 (right). |
| `gui_frame_build_mp.c` | 1 | Multiplayer copy of the GUI frame builder: creates four models, a panel, a title, a border, up to two footer texts and four small decoration panels under root_id, and puts the root in a GUI slot. |
| `gui_l01_container_create.c` | 1 | Calls `gui_container_create` and nothing else. |
| `gui_l01_container_set_flags.c` | 9 | Sets or clears mask bits in the element's flags word if it is a container element. |
| `gui_l01_element_get_bounds.c` | 4 | Gets a GUI element's bounds: finds element_id in the GUI manager and calls its type's handler with four output pointers (left, top, right, bottom). |
| `gui_l01_frame_calc_bounds.c` | 1 | Computes an element's rectangle (left, top, right, bottom) inside its parent's from its relative position, size and alignment, widened to take in the drop shadow when flag 0x40 is set. |
| `gui_l01_frame_center_in.c` | 1 | Sets the element's position to the center of a rectangle given as left, top, right, bottom. |
| `gui_l01_frame_destroy.c` | 1 | Destructor of a GUI element class: restores the base class's vtable (`gui_l01_element_vtable`) and, when bit 0 of the flags is set, frees the object. |
| `gui_l01_frame_get_alignment.c` | 4 | Reads the element's horizontal and vertical alignment into the two outputs if it is an element of type `gui_l01_frame_type_id`. |
| `gui_l01_frame_get_bounds.c` | 1 | Computes the element's bounds with `gui_root_rect_l01` as the parent rectangle and writes left, top, right and bottom to the four outputs if it is an element of type `gui_l01_frame_type_id`. |
| `gui_l01_frame_is_type.c` | 2 | Type test of the class with type id `gui_l01_frame_type_id`: returns 1 for its own id, else asks the base element class (`gui_element_is_kind_front`). |
| `gui_l01_frame_set_shadow_offset.c` | 1 | Sets the element's drop shadow offset if it is an element of type `gui_l01_frame_type_id`. |
| `gui_l01_handlers_add_corner_colors.c` | 1 | Adds a handler under a key to the 8-entry table that `gui_l01_handlers_find_corner_colors` searches, in the first empty or removed slot of the probe sequence. |
| `gui_l01_handlers_add_f32.c` | 4 | Adds a handler under a key to the 8-entry table that `gui_l01_handlers_find_f32` searches, in the first empty or removed slot of the probe sequence. |
| `gui_l01_handlers_add_f32x4.c` | 1 | Adds a handler under a key to the 8-entry table that `gui_handler_table_find_b` searches, in the first empty or removed slot of the probe sequence. |
| `gui_l01_handlers_add_model.c` | 6 | Adds a handler under a key to the 8-entry table that `gui_handler_table_find_a` searches, in the first empty or removed slot of the probe sequence. |
| `gui_l01_handlers_find_small_value.c` | 19 | Looks a key up in a 3-entry open-addressed handler table and returns its handler, or 0. |
| `gui_l01_model_center_in.c` | 1 | Sets the element's position to the center of a rectangle given as left, top, right, bottom. |
| `gui_l01_model_destroy.c` | 2 | Destructor of a GUI element class: restores the base class's vtable (`gui_l01_element_vtable`) and, when bit 0 of the flags is set, frees the object. |
| `gui_l01_model_get_bounds.c` | 1 | Computes the element's bounds with `gui_root_rect_l01` as the parent rectangle and writes left, top, right and bottom to the four outputs if it is an element of type `gui_l01_model_type_id`. |
| `gui_l01_model_get_position.c` | 3 | Reads the element's position into the two outputs if it is an element of type `gui_l01_model_type_id`. |
| `gui_l01_model_is_type.c` | 2 | Type test of the class with type id `gui_l01_model_type_id`: returns 1 for its own id, else asks the base element class (`gui_element_is_kind_front`). |
| `gui_l01_sprite_calc_bounds.c` | 1 | Computes an element's rectangle (left, top, right, bottom) inside its parent's from its relative position, size and alignment, widened to take in the drop shadow when flag 0x40 is set. |
| `gui_l01_sprite_center_in.c` | 1 | Sets the element's position to the center of a rectangle given as left, top, right, bottom. |
| `gui_l01_sprite_destroy.c` | 2 | Destructor of a GUI element class: restores the base class's vtable (`gui_l01_element_vtable`) and, when bit 0 of the flags is set, frees the object. |
| `gui_l01_text_box_calc_bounds.c` | 1 | Computes an element's rectangle (left, top, right, bottom) inside its parent's from its relative position, size and alignment, widened to take in the drop shadow when flag 0x40 is set. |
| `gui_l01_text_center_in.c` | 1 | Sets the element's position to the center of a rectangle given as left, top, right, bottom. |
| `gui_l01_text_destroy.c` | 1 | Destructor of a GUI element class: restores the base class's vtable (`gui_l01_element_vtable`) and, when bit 0 of the flags is set, frees the object. |
| `gui_l01_text_update.c` | 1 | Calls the callback of the object, if it has one, with the second argument. |
| `gui_layout_child.c` | 7 | Computes a child rectangle inside rect from per-axis anchors (0 start, 1 center, 2 end) and size fractions, optionally inset by a margin, and passes it with the parent id to build. |
| `gui_manager_add_callback.c` | 1 | Appends a callback to the GUI manager's list of at most four. |
| `gui_manager_context_index.c` | 1 | Returns the GUI manager's current context index, or -1 when the manager has no data. |
| `gui_memory_map_construct_mp.c` | 1 | Constructs the multiplayer GUI in the buffer obj: clears its memory, constructs the pool and widgets, loads the 3D widget archive, initializes the GUI and loads further images from disc for the level. |
| `gui_object_draw_mp.c` | 1 | The interface object's per-frame draw: runs the registered draw callbacks and, when none returns nonzero and the game mode is 0, 5 or 17, draws the main view with view field 44 temporarily set to 0.62. |
| `gui_page_get_mp.c` | 1 | Returns GUI page idx, constructing all five pages (empty root slots and element tables) and registering their exit handler on first use. |
| `gui_page_release_slot_mp.c` | 1 | Releases the object in root slot idx (0 to 34) of the GUI page, clears the slot and runs the page's element sweep 16 times. |
| `gui_pool_get_mp.c` | 1 | Returns GUI memory pool n, constructing both pools and registering their exit handler on first use. |
| `gui_screen_cancel.c` | 3 | Cancels the given screen place on the GUI manager's current page (flags it and drops its queued screen). |
| `gui_screen_get_state.c` | 1 | Returns a GUI screen's state: its first word. |
| `gui_screen_pause.c` | 3 | If the screen is running (state 1), sets state 2, probably paused. |
| `gui_screen_set_next.c` | 1 | Queues a screen to run next in the place currently being run on the GUI manager's page. |
| `gui_screen_state_clear.c` | 1 | Calls `gui_screen_set_state` with p and 0. |
| `gui_set_screen_size.c` | 15 | Stores two floats, probably the screen width and height, and recomputes the GUI's scale factors. |
| `gui_set_screen_size_forward.c` | 1 | Forwards to `gui_set_screen_size`, which stores the two floats left in the argument registers (probably the screen size) and rescales the GUI. |
| `gui_set_screen_size_forward_marcadia.c` | 1 | Calls `gui_set_screen_size` with its arguments passed through unchanged. |
| `gui_set_screen_size_only.c` | 1 | Calls `gui_set_screen_size` and does nothing else. |
| `gui_slot_get_visible.c` | 2 | Writes to visible_out whether the element in a GUI page slot (below 35) is visible. |
| `gui_sprite_get_bounds.c` | 1 | Computes the element's bounds with `gui_root_rect_l01` as the parent rectangle and writes left, top, right and bottom to the four outputs if it is a sprite element. |
| `gui_sprite_is_type.c` | 2 | Type test of the class with type id `gui_sprite_type_id_l01`: returns 1 for its own id, else asks the base element class (`gui_element_is_kind_front`). |
| `gui_sprite_set_flags.c` | 4 | Sets or clears mask bits in the element's flags word if it is a sprite element. |
| `gui_sprite_set_position.c` | 13 | Sets the element's position if it is a sprite element. |
| `gui_sprite_set_shadow_offset.c` | 1 | Sets the element's drop shadow offset if it is a sprite element. |
| `gui_table_create.c` | 1 | Creates the GUI elements listed in a table ended by id 0. |
| `gui_table_create_pause.c` | 1 | Creates the GUI elements listed in a table ended by a zero id: by type a container (0), model (1), sprite (2), outline (3), shadowed text (4) or text box (5). |
| `gui_table_set_alpha.c` | 1 | Fades a GUI element table: each entry with a nonzero type gets its color combined with `alpha` (0 to 128), and text elements have flag 0x40 set only while alpha is above 64. |
| `gui_text_get_bounds.c` | 2 | Computes the element's bounds with `gui_root_rect_l01` as the parent rectangle and writes left, top, right and bottom to the four outputs if it is a text element. |
| `gui_text_set_flags.c` | 8 | Sets or clears mask bits in the element's flags word if it is a text element. |
| `gui_text_set_position.c` | 4 | Sets the element's position if it is a text element. |
| `gui_text_set_shadow_offset.c` | 1 | Sets the element's drop shadow offset if it is a text element. |
| `gui_text_set_shrink_to_fit.c` | 2 | Turns shrink-to-fit on or off for a text element: when on, text wider than its width is scaled down. |
| `gui_text_set_size.c` | 2 | Sets the element's width and height if it is a text element. |
| `gui_textbox_get_bounds.c` | 1 | Computes the element's bounds with `gui_root_rect_l01` as the parent rectangle and writes left, top, right and bottom to the four outputs if it is a text block element. |
| `gui_textbox_set_options.c` | 3 | Sets five option bits of a text block element (type `gui_textbox_type_id`) from the flags: mask 4 from option_4, 8 from option_8, 16 from option_16, 32 from option_32 and 64 from option_64. |
| `gui_textbox_set_position.c` | 4 | Sets the element's position if it is a text block element. |
| `gui_textbox_set_size.c` | 8 | Sets the element's width and height if it is a text block element. |
| `gui_title_fit_by_text_id.c` | 1 | Looks up string number a and fits it as a frame title, writing the text scale and frame angle. |
| `gui_title_fit_text.c` | 1 | Sizes a menu title from the width of its string (the text number, at scale 1.2): returns the text scale, reduced if the title is too wide, and a value from 6 to 11 that grows with the width, probably the size of the title frame. |
| `gui_title_fit_text_and_model_viewer_start.c` | 3 | Fits a title string: writes its text scale (1.2, reduced if the title would be wider than 0.49 of the screen) and a value from 6 to 11 that grows with the width, probably the frame angle. |
| `guise_talk_gui_create.c` | 4 | Creates the GUI elements of the button conversation under one root group: the text panel, two time-line backgrounds, the center markers and two rows of 16 note slots (the pattern to play and the player's own input). |
| `guise_talk_gui_update.c` | 2 | Shows and hides the conversation GUI elements to suit the creature's current state and puts that state's text into the wrapped text buffer. |
| `guise_talk_read_button.c` | 1 | Turns the held pad buttons into a conversation button code (1 triangle, 2 circle, 3 cross, 4 square, 5 up, 7 down, 6 and 8 left and right, swapped by `mirror_mode_active`; 0 for none) and, when it differs from the last one, plays the matching hero animation. |
| `height_map_header_set.c` | 1 | Copies four quadwords from data into the globals at `height_map_origin` to `height_map_cell_size` and keeps the address just past them in D_L01_GP_3650. |
| `help_box_draw_mp.c` | 1 | Draws the help message box according to the help state: a small box while waiting, one growing while opening, the full box with its text and optional icon while shown, and a shrinking, fading one while closing. |
| `help_box_open_mp.c` | 2 | Opens the help box for the current row: plays the help sound if enabled, measures the text to size the box for the current screen layout, sets how long it stays up from the text length and keeps it on screen. |
| `help_box_set_y_offset.c` | 1 | Stores a and b + 1 of `help_state` (probably a vertical offset for the help message box and how long it applies). |
| `help_hold.c` | 11 | Puts the help system on hold: dismisses the current message and, if none is up, moves to the waiting state (8). |
| `help_log_add_mp.c` | 1 | Moves id to the end of the list `help_history_mp` (`help_history_count_mp` entries), adding it if it is not there. |
| `help_log_get_screen.c` | 5 | Returns the help log's screen record, constructing it with its enter, exit, update, pre-draw and post-draw callbacks on first use. |
| `help_log_handle_back.c` | 3 | On triangle, select or start, leaves the help log for the menu titled with text 0x106. |
| `help_log_layout_build.c` | 1 | Builds or adjusts GUI elements from a table that ends at a zero id. |
| `help_log_post_draw.c` | 1 | Post-draw callback of the help log: runs the shared post-draw hook, then draws a picture chosen by the selected message's value (probably who is speaking). |
| `help_log_show_selected.c` | 4 | Refreshes the selected help message: formats its number (newest is highest) and, when the selection changes, sets the text box, narrowed to make room if the message has a picture. |
| `help_show_throttled.c` | 1 | Shows one of four help messages unless `hero_camera_allowed` returns nonzero (it asks about the hero camera) or no more than min_interval frames (at 50 Hz) have passed since the last one; records the count, time and level. |
| `help_voice_table_mp.c` | 1 | Returns the table for the current language (`mp_menu_language_index`); the help message code checks a row's voice line against it. |
| `hit_counter_draw.c` | 1 | Draw callback for the object: a box-like ring of four textured quads turned with the camera's yaw, with a scrolling texture, plus one quad that grows and fades out in a loop. |
| `hit_counter_update.c` | 1 | Update of a counted-hit object. |
| `holo_masked_strip.c` | 2 | Draws a two-pass masked quad in a moby's plane: the first pass writes the mask texture's alpha into the frame, the second draws the other texture weighted by it. mask_zoom and texture_zoom scale the texture coordinates, texture_turn rotates the second pass's, and a nonzero mode mixes it instead of adding it. |
| `holo_pulse_beam_draw.c` | 5 | Draws a pulse as two camera-facing textured beams between the points at pvars+0 and pvars+0x10, a wide one in a global color and a narrow grey one, with random width that shrinks after 32 frames. |
| `holo_quad.c` | 1 | Draws one textured quad in the plane of a moby's matrix at a position, rolled by angle, pushed along the first axis by length and scaled by size; mode is the blend passed to the quad setup. |
| `holo_shield_fold.c` | 9 | Makes a Holo Shield start folding away: resets its frame counter and puts it in state 5. |
| `holo_shield_slot_add.c` | 3 | Records a Holo Shield in the first free of the four shield slots; does nothing when all are taken. |
| `holo_shield_update.c` | 1 | Updates a Holo Shield in the world. |
| `holo_unfold_sparks.c` | 1 | Emits the Holo Shield's particles: embers every 0.1 units between its old and new positions and, in its first 50 frames, an occasional fire puff. |
| `hud_anim_rewind.c` | 2 | Returns a HUD animation's time, then rewinds it to 0 and marks it as playing. |
| `hud_anim_update.c` | 1 | Steps a HUD keyframe animation forward or backward, finds the pair of keys around the new time, and applies the interpolated value to its target. |
| `hud_bolts_start.c` | 4 | Start callback of the bolt HUD screen: creates the model, text and sprite elements, places, sizes and colors them, adds them to container 0x10000 in root slot 5 and draws the first values. |
| `hud_bolts_tally_element.c` | 9 | Returns the GUI element id of bolt tally 0 (0x10005) or tally 1 (0x10006). |
| `hud_box_frame_draw.c` | 5 | If the object at `hud_object` (probably the HUD) exists, passes the two words and the four edges to `draw_box_frame` on its panel. |
| `hud_draw.c` | 1 | Draws the HUD with the view's field of view set to 0.62, then restores it: the player's panel, the quick select ring (unless `message_slots` is set) with the alpha of the panel's color, and the message box. |
| `hud_draw_callback_set.c` | 1 | Stores the pair (arg, callback) in slot 0 to 3 of the table of the HUD object. |
| `hud_gui_construct_mp.c` | 2 | Constructor of the multiplayer in-game GUI: four sets of 26 bar widgets, one more bar, four weapon panels and five message boxes. |
| `hud_gui_create_mp.c` | 2 | Creates the interface object: clears pad 0's button words, applies the GUI aspect flag, allocates and constructs the 0x24EE0-byte object and installs its two main hooks (a different pair when `current_level_mp` is 0x1F5). |
| `hud_gui_run_frame_hooks_mp.c` | 1 | The interface object's per-frame update: runs its own hook and then the registered update callbacks; if none of them returns nonzero, calls the main update and the per-player one. |
| `hud_gui_set_hook_mp.c` | 2 | Registers a pair of callbacks in slot i (0-2) of the interface object's second callback table. |
| `hud_gui_update_message_box_mp.c` | 2 | Updates message box i of the GUI. |
| `hud_gui_update_message_boxes_mp.c` | 1 | Calls `hud_gui_update_message_box_mp` on the interface object's block once for each local player. |
| `hud_gui_update_mp.c` | 1 | Except on level 39, updates each local player's quick select menu and message box. |
| `hud_health_dismiss.c` | 3 | If the health HUD is built, hides its container and moves its screen from state 1 to 2. |
| `hud_health_screen.c` | 1 | Returns the health HUD screen record for index idx, constructing the four records with their start, stop and update callbacks on first use. |
| `hud_l01_health_gauge_show.c` | 1 | Shows the first on-screen gauge (`hud_l01_gauge_show`, gauge 0) with the given icon. |
| `hud_l01_label_show.c` | 4 | Shows a single-line text label at (x, y) for the given number of frames: measures the text in the chosen font (0 or 1) and sets the label's scale or opacity to 1. |
| `hud_label_show_text_id.c` | 6 | Shows HUD text label i with localized string id formatted with arg, for color frames (100 when -1). |
| `hud_load_mp.c` | 1 | Loads the HUD from the archive header: rounds the five bank sizes up to 64 bytes, copies the HUD directory into the HUD heap, sets the pointers to its tables, and unpacks and uploads the first texture bank and the second if present. |
| `hud_message_show_holding_slot.c` | 1 | Passes a to `hud_message_show` with 1, then holds message slot 0 for one frame under owner 14 with no text. |
| `hud_panel_update.c` | 12 | Calls `hud_update` on the HUD panel of `hud_object`, if that object exists. |
| `hud_player_panel_alpha.c` | 1 | Returns the alpha byte, still in the top 8 bits, of the color of the widget. |
| `hud_quad_draw_rotated.c` | 1 | Draws a rotated textured quad centered on (x, y): w and h are half sizes, angle is in radians and q holds the four corner colors. |
| `hud_reset_begin.c` | 2 | Resets the HUD widget slots and sets `hud_reset_countdown` to 1, D_L01_001D6A00 to -1 and D_L01_001D69FC to 0. |
| `hud_reset_elements.c` | 1 | Resets all 13 HUD widget slots and applies the empty settings at once. |
| `hud_send_resident_bank.c` | 1 | Uploads every image page of HUD texture bank `bank` to video memory and records where each one went. |
| `hud_update.c` | 3 | Unless the level number is -2, updates the player's part of the HUD (one player here) and its message box, then the message box of the HUD. |
| `hud_weapon_icon_set.c` | 19 | Sets the sprite of weapon HUD icon slot a1 (0-2) and hides the element when the sprite is 0. |
| `hud_widget_place.c` | 2 | Places widget `index` of row `row` (26 widgets a row): sets its position to (x, y) and its corner and tint alpha to `alpha`, then calls the method at +8 of its vtable (probably draw). |
| `hud_widget_set_alpha_high_pair.c` | 2 | Sets the alpha byte of the third and fourth of a widget's four colors (the array). |
| `hud_widget_set_tint.c` | 1 | Stores a value of a widget. |
| `hud_widgets_update_mp.c` | 1 | Updates the 13 HUD widgets: counts down each one's hold time, fades it in or out, and applies pending settings once it is fully hidden. |
| `items_screen_start.c` | 1 | Builds the pause menu page with the collection counters and the ten item slots (two rows of five), then fills it. |
| `layered_water_uses_third_draw_list.c` | 1 | Returns 1 when bit 7 of byte 3 of the block is set and the word is zero, else 0. |
| `list_highlight_pulse_step.c` | 1 | Once per frame, moves a value back and forth between 0 and 1 (probably the pulse of the list highlight), reversing direction at each end. |
| `list_l39_widget_set_row_state.c` | 1 | Sets the state of every column's cell in one row of a list widget. |
| `list_widget_create_elements.c` | 1 | Creates a list widget's GUI elements: the root and highlight containers, one container per column, a shadowed text element for each column and visible row plus two spare rows for scrolling, and the highlight sprite; then puts the root in the list's GUI slot. |
| `list_widget_fit_columns.c` | 1 | Fits the list's text into total_width: finds for each row the scale at which its cells together fill the width, takes the smallest and returns it, adjusted. widths gets each row's widest cell, of which only the first column_count entries are cleared, summed and rescaled (probably meant to be one per column). |
| `list_widget_handle_input_mp.c` | 1 | Moves the list cursor on Up or Down, skipping rows whose first cell has state 4 and scrolling when the cursor would leave the visible rows, then places the highlight on the cursor. |
| `list_widget_init.c` | 2 | Initializes a list widget from a parameter block: row and column counts, positions and cell buffer, creates its elements, clears the cell states and sets the four state colors. |
| `list_widget_select_row.c` | 1 | Selects a row of a list widget, scrolling so it sits near the middle of the visible rows. |
| `list_widget_set_column_font.c` | 1 | Sets the font of one column's text elements in every visible row of a list widget. |
| `list_widget_set_highlight_with_offset.c` | 1 | Stores a list widget's highlight layout like list_widget_set_highlight, and also sets its vertical offset. |
| `list_widget_set_overlay_visible.c` | 1 | Sets the list widget's byte, which its update uses to show or hide element 0x4F00B3. |
| `list_widget_set_row_state.c` | 3 | Sets the state word of every cell in one row of a list widget; the state picks the cell's color. |
| `list_widget_set_text_size.c` | 1 | Sets the size of the text element of one list widget cell; the list, column and row pass straight through to the element lookup. |
| `list_widget_update_mp.c` | 1 | Per-frame update of a list widget: animates and applies scrolling, refreshes positions, texts and panels, pulses the highlight, handles up and down when no scroll is in progress, and places the list and highlight elements. |
| `load_stashed_hud_banks.c` | 2 | Reads the stashed HUD banks into buffer, unpacks each to dest one after another and links it. mode picks the optional ones: bank 3 for 0 or 2, bank 4 for 1 or 2. |
| `map_draw_class_markers.c` | 2 | Draws a pulsing marker on the map for each live moby whose class is in the list at `map_marker_class_ids`, inside the map rectangle. |
| `map_empty_hook.c` | 1 | Does nothing; an empty hook that the map code still calls. |
| `map_explored_save_exists.c` | 27 | Returns bit `bit` of the bit array at 0x142720 (`story_flags`+0x40). |
| `map_fog_restore.c` | 3 | Restores a level's saved exploration into the fog mask, using the compressed or the plain low-resolution form according to the first byte of the save. |
| `map_icon_label.c` | 2 | Writes the label text of map icon `icon` to `out`, filling a `%` escape: `%b` becomes the amount from the item's weapon-table row. |
| `map_icons_setup.c` | 1 | Sets up level `level`'s map icons: picks its icon list, centers the view on the hero when `center` is set and this is the current level, then places every icon (fixed spots for the negative ids, otherwise the matching moby's position) and marks which are shown. |
| `map_path_start_by_index.c` | 1 | Calls `walker_set_path` with entry a1 of the table `map_path_table`; returns 0 for -1 or an empty entry. |
| `map_screen_start.c` | 2 | Start callback of the map screen: builds the frame, button legends, planet name, map image and outlines, and gives an image loader its buffers for the planet picture. |
| `map_screen_update_map.c` | 5 | Per-frame work of the map screen: shows the planet's image and names, steps through the level list with L1 and R1, unpacks a newly selected level's map into textures, and streams other maps from disc into free slots. |
| `map_transform_get.c` | 2 | Computes level `level`'s world-to-map transform from two matching pairs of corner points: out gets the x offset, x scale, y offset and y scale. |
| `marcadia_gui_screen_state_clear.c` | 1 | Sets the GUI screen's state word to 0. |
| `megaturret_list_pick_nearest.c` | 1 | Activates the deployed upgraded turrets nearest the hero. |
| `menu_106_activate_row.c` | 4 | Activates the selected row of the menu titled with text 0x106, if it is unlocked: types 0 and 1 queue one entry or a list of entries; type 4 rows open the help log (label 0x1CF), the options menu (0x112) or the screen from `camera_help_screen_get` (0x113). |
| `menu_106_gui_create_from_table.c` | 1 | Builds or adjusts GUI elements from a table that ends at a zero id. |
| `menu_106_handle_input.c` | 1 | Input handling of the menu titled with text 0x106: cross activates the row; triangle, select or start goes to the pause menu's main screen; L2 and R2 switch to other menu screens. |
| `menu_106_list_create.c` | 1 | Creates the list widget of the menu titled with text 0x106 with a line per table row; locked rows are disabled and show text 0x1C8. |
| `menu_106_show_selection.c` | 1 | Follows the list selection: shows the row's label and description, or a locked placeholder, and after 30 frames on the same row shows its picture (hidden when locked). |
| `menu_19e1_screen.c` | 4 | Stop callback of the class 0x19E1 screen: releases GUI slots 13, 14 and 20 and the image loader, waits for the disc and returns the pooled buffer. |
| `menu_19e1_screen_start.c` | 14 | Start callback of the class 0x19E1 screen: builds its frame, title, model view, name texts, scrolling description box, picture and footer row, fills the list and gives the picture half of a pooled buffer to load into. |
| `menu_19e1_screen_update.c` | 1 | Per-frame update of the class 0x19E1 screen. |
| `menu_1c3_gui_table_create.c` | 1 | Builds or adjusts GUI elements from a table that ends at a zero id. |
| `menu_1c3_list_create.c` | 8 | Counts the unlocked rows and, if there are any, creates the list widget with one line per unlocked row, recording which table row each line stands for. |
| `menu_1c3_screen_get.c` | 1 | Returns the screen record of the menu titled with text 0x1C3, constructing it with its enter, exit, update, pre-draw and post-draw callbacks on first use. |
| `menu_1c3_start.c` | 1 | Enter callback of the menu titled with text 0x1C3: builds the frame (shrinking a title that is too wide), the layout and the list of unlocked rows, selects a first row and restores the list position saved on the last visit. |
| `menu_1c3_update.c` | 4 | Update callback of the menu titled with text 0x1C3: passes the pad's newly pressed buttons to the list, follows the selection and handles confirm and back. |
| `menu_1c4_activate_row.c` | 3 | Activates the selected row of the menu titled with text 0x1C4, if it is unlocked: queues and starts its one entry (type 0) or list of entries (type 1); the row with label 0x1C2 opens the menu titled with text 0x1C3 instead. |
| `menu_1c4_gui_table_create.c` | 1 | Builds or adjusts GUI elements from a table that ends at a zero id. |
| `menu_1c4_handle_input.c` | 1 | Input handling of the menu titled with text 0x1C4: left or L1 and right or R1 step to the previous or next row, skipping locked rows unless `menu_1c4_locked_rows_browsable` is set; cross activates the row; triangle, select or start goes back. |
| `menu_1c4_load_previous_picture.c` | 2 | Finds the nearest row before the selected one that can be shown and gives its picture to the previous-picture element. |
| `menu_1c4_show_selected_row.c` | 1 | Shows the description and picture of the selected row. |
| `menu_1c4_slide_to_previous.c` | 3 | Moves the current and previous pictures one step right, stopping the previous one at the center. |
| `menu_1c4_start.c` | 1 | Enter callback of the menu titled with text 0x1C4: formats the two side prompts, builds the frame (shrinking a title that is too wide), layout and image widgets, selects the first unlocked row (or row 0 if locked rows can be browsed) and loads the pictures of the neighboring rows. |
| `menu_1c4_update.c` | 4 | Update callback of the menu titled with text 0x1C4. |
| `menu_read_buttons_repeat.c` | 1 | Returns the buttons pressed this frame on the current context's controller, with auto-repeat: while the same buttons stay held, those in the repeat mask are reported again after a first delay and then every repeat period. |
| `message_screen_moby_queue_draw.c` | 1 | Queues `message_screen_moby_draw` as a draw callback for the moby. |
| `morph_creature_list_add.c` | 1 | Adds the creature to the creature list and counts it. |
| `morph_creature_list_clear.c` | 3 | Empties the list of 16 morphed creatures. |
| `morphed_critter_list_add.c` | 1 | Adds a moby to the critter list; when the list is full, bursts a random one and takes its slot. |
| `morphed_critter_list_clear.c` | 3 | Empties the 16-slot list of morphed animals that were not players, from the last slot down. |
| `mp_boot_image_load.c` | 1 | from rac2-decomp's func_0026FE48 |
| `mp_frame_counter_tick.c` | 1 | While D_L39_002429AE is 0, advances the frame counter `frame_counter_60hz`; when `mp_player_settings` is nonzero it adds 10 extra every 50 calls, probably so that 50 Hz video counts in 60ths. |
| `mp_gui_setup.c` | 2 | Sets up the multiplayer GUI: registers the element types, creates five contexts and their buffer objects and allocates two pools. |
| `mp_gui_slot_6_release.c` | 1 | Clears the current player's byte in D_L39_00243660 and releases GUI slot 6. |
| `mp_health_readout_disable.c` | 1 | Marks the current player's health panel as disabled and releases GUI slot 7. |
| `mp_health_readout_frame.c` | 2 | Per-frame update of the health readout: while its timer runs, sets the bar width from the health fraction of the hero's attached object (+0x2528, probably a vehicle) or else of the hero, showing the digits only in the latter case; then hides the panel. |
| `mp_health_readout_show.c` | 1 | If the health panel of `ratchet` is enabled, shows it for `frames` frames for that hero. |
| `mp_health_readout_start.c` | 2 | Opens the health readout HUD screen for the current player: creates its elements, lays them out for one or two views, colors them and links them to the screen. |
| `mp_hud_button_prompt_show.c` | 1 | Sets the text of HUD prompt 0x20016 to `text_id`, places its two button icons to suit that text, and shows each icon when its flag is set. |
| `mp_hud_flash_colour.c` | 2 | Advances a team's flash effect: while flash frames remain the output color blends from white towards the given color in a repeating cycle, afterwards it is the color itself. |
| `mp_hud_node_layout.c` | 2 | Returns the match HUD's node-marker layout: the marker count, the first y position, marker height and spacing for that count, and how many of the eight entries of the match table belong to team 0 and to team 1. |
| `mp_hud_text_line_set.c` | 1 | Sets one of the HUD's three text lines: `text_id` is the text (0 hides the line), `highlight` picks the highlight color, `line` the line and `player` the player. |
| `mp_hud_update.c` | 7 | Per-frame HUD update for the local players: weapon, ammo and quick select lines or vehicle lines, help timers, the radar or map toggle, and the team bars and match timer. |
| `mp_hud_weapon_layout_two.c` | 4 | Places and sizes all the player HUD's elements for the two-view layout, from tunable globals. |
| `mp_hud_weapon_upgrade_gauge_set.c` | 7 | Updates player `item`'s HUD gauge and label for an item: if the item's bit is set in the flags it shows text 0x18B9 and a full gauge, otherwise text 0x18B8 and the item's level out of 3 (probably a weapon upgrade). |
| `mp_id_is_listed.c` | 1 | Returns 1 if id is listed in the table D_L39_004B2500, which ends at id -1. |
| `mp_map_moby_position.c` | 7 | Gives the map screen position of the moby with the given index. |
| `mp_map_move_selection.c` | 7 | Moves the hero's map selection with the direction buttons: picks the team-owned node, or the team's base, that lies best in the pressed direction, scoring by distance weighted with the angle off that direction. |
| `mp_map_project_position.c` | 1 | Converts a world x, y position into map screen coordinates between 0 and 1, using the bounding box of the current level (one of the first seven entries of the table). |
| `mp_map_screen_hide.c` | 8 | Hides the multiplayer map screen's six containers (0x50000 to 0x50005) in the given GUI context, -1 meaning the current one. |
| `mp_map_screen_stop.c` | 1 | Stop callback of the multiplayer map screen: clears its open flag and releases GUI slot 23. |
| `mp_menu_open.c` | 1 | Opens the menu for a player unless one is already open or the screen is busy. |
| `mp_morph_list_add.c` | 1 | Adds a moby to the live morph creature list. |
| `mp_morph_list_clear.c` | 3 | Clears the 16 slots of the live morph creature list (`mp_morph_moby_list`). |
| `mp_options_handle_buttons.c` | 3 | Handles buttons on the options screen: left, right and cross go to the selected row's handler, start or select closes the menu and triangle returns to the pause options menu. |
| `mp_options_list_layout.c` | 1 | Sets up and lays out the current player's option list, placed according to the number of players. |
| `mp_options_screen_start.c` | 3 | Start callback of the multiplayer options screen: creates the panel, the option list and two slider rows with their bars and knobs. |
| `mp_pause_list_setup.c` | 1 | Sets up the option list of the menu for one to four players: lays out the list and its highlight according to the number of local players and writes each option's text and enabled state into its row. |
| `mp_pause_menu_show_confirm.c` | 3 | Switches the pause menu to its confirmation prompt: shows the items with ids 0xD0013 to 0xD0015, hides the others and the highlight bar. |
| `mp_pause_menu_start.c` | 2 | Creates the multiplayer pause menu: its panel, highlight bar and six text items (three choices and a confirmation prompt with two answers), with a 10 frame input delay. |
| `mp_radar_keep_alive.c` | 1 | Keeps the player's radar up for the given number of frames, while the radar screen is in state 1. |
| `mp_radar_start.c` | 1 | Start callback of the multiplayer radar: creates its frame models, eight blips, the two team bars and their labels and the other elements around them, and places them for the number of players. |
| `mp_radar_stop.c` | 3 | Stop callback of the multiplayer radar: clears the current context's open flag and releases GUI slot 21. |
| `mp_radar_update.c` | 1 | Update callback of the multiplayer radar: runs its visibility timer and places a blip for each nearby hero (within 35 units), colored by team, faded with distance and turned to the hero's heading. |
| `mp_radial_menu_draw.c` | 1 | Draws up to eight widgets of one row in a ring around a point, spaced by 360 degrees / `mp_radial_menu_slot_count` (probably the quick select wheel); nothing when that count is 0. |
| `mp_scoreboard_start.c` | 3 | Start callback of the multiplayer scoreboard: creates the column headings, sixteen rows of three texts and the respawn message, then hides it. |
| `mp_scoreboard_stop.c` | 2 | Stop callback of the multiplayer scoreboard: clears its open flag and releases GUI slot 24. |
| `mp_screen_fade_update.c` | 3 | Fades a black screen overlay for the local hero: the alpha rises by 2 per frame up to 96 while his flag is set, falls back to 0 otherwise, and the overlay is drawn while it is above 0. |
| `mp_weapon_fill_shot_message.c` | 1 | Moby message handler: for message 8, writes the hero's vector (the aim) to msg+0x18 and the guber UID of the hero's target to msg+8, or -1 without one. |
| `mp_weapon_hud_keep_alive.c` | 1 | If `gui_screen_get_state_mp` reports 1 for the screen from `hud_health_screen`, selects context `player`, records `value` for that player, clears its byte in `mp_weapon_hud_expired` and shows HUD element 0x20001. |
| `options_menu_apply.c` | 20 | Changes the selected options row: steps its value forward, wrapping within its range (not for row 3, nor row 0 while `hero_body_kind` is 1), then writes all values back to the settings (camera setting, camera invert and speed, and the two other toggles). |
| `options_menu_layout_build.c` | 1 | Builds or adjusts GUI elements from a table that ends at a zero id. |
| `options_screen_create_elements.c` | 2 | Creates the GUI elements listed in a table ended by a zero id (the options screen's): by type a container (0), model (1), sprite (2), outline (3), shadowed text (4) or text box (5). |
| `options_screen_get.c` | 1 | Returns the options screen record of a GUI context (0 to 3), constructing all four on first use. |
| `options_screen_handle_input.c` | 4 | Handles the options list's buttons: left, right or Cross run the row's handler, Triangle returns to the pause options menu, Start or Select closes the pause menu. |
| `options_screen_place_sliders.c` | 1 | Places the two slider knobs along their bars from the settings (0 to 1024, probably volumes). |
| `options_screen_start.c` | 3 | Start callback of the options screen: creates the image loader buffers and elements, the titled frame, the option list and the two slider bars with their knobs. |
| `options_screen_stop.c` | 3 | Stop callback of the options screen: releases GUI slots 16, 17 and 20, releases the image loader's buffers and waits for disc work. |
| `pause_list_menu_buttons.c` | 4 | Handles the `pause_list_menu_rows` menu's buttons: Cross runs the selected row's action if enabled, Triangle, Start or Select goes to the pause main screen, L2 to another screen. |
| `pause_list_menu_exit_action_5.c` | 4 | Menu row action: stores 5 through `pause_menu_set_exit_action`, switches to the pause menu's exit screen, closes this menu and plays a sound. |
| `pause_list_menu_list_create.c` | 1 | Sets up the `pause_list_menu_rows` menu's list and writes its rows. |
| `pause_list_menu_start.c` | 1 | same shape as `menu_1c4_start` in L01_0049D5E8.c |
| `pause_list_menu_stop.c` | 3 | Stop callback of the `pause_list_menu_rows` list menu: releases GUI slots 16, 17 and 20 and the image loader's buffers, and waits for disc work. |
| `pause_list_menu_update.c` | 1 | Update callback of the `pause_list_menu_rows` list menu: runs the list and its buttons, or waits for a popup in state 1. |
| `pause_list_track_selection.c` | 2 | Records the selected row of the current context's option list, and starts a 30 frame countdown when it changes. |
| `pause_menu_action_vidcomic_request_3.c` | 3 | Menu action: sets the byte at `vidcomic_level_request` to 3 and leaves the pause menu. |
| `pause_menu_create_elements.c` | 1 | Creates the GUI elements listed in a table ended by a zero id: by type a container (0), model (1), sprite (2), outline (3), shadowed text (4) or text box (5). |
| `pause_menu_list_buffer_size.c` | 1 | Returns 8192, used as the size in bytes of the list cell buffer (four 2 KB blocks). |
| `pause_menu_main_screen.c` | 17 | Returns the main page's screen record, setting up its callbacks on the first call. |
| `pause_menu_main_start.c` | 2 | Start callback of the pause menu's main page: picks the option list for the current level (some levels add an extra row), then builds the panel, one text row per option with separators between them, and the side decorations. |
| `pause_menu_open.c` | 32 | Opens the pause menu on the given screen: pauses sound and music, stores the screen number (unless the menu is being re-entered), queues the root menu screen and clears the pad input. |
| `pause_menu_open_options.c` | 1 | Menu action: plays sound 4, queues the current context's options menu screen and resets its pause options screen. |
| `pause_menu_open_weapons.c` | 10 | Menu action: queues the weapon menu screen. |
| `pause_menu_request_close.c` | 4 | Raises the request to close the menu (`pause_menu_close_request`). |
| `pause_menu_screen.c` | 2 | Returns the pause menu's current screen number (the first word of its state). |
| `pause_menu_set_exit_action.c` | 1 | Sets what the pause menu does once it has closed (the action word of its state). |
| `pause_menu_set_exit_action_11.c` | 1 | Sets the pause menu's exit action to 11. |
| `pause_menu_vidcomic_screen.c` | 10 | Returns the five-entry selection screen record, setting it up with its five callbacks on first use. |
| `pause_option_menu_start.c` | 1 | Start callback of a three-option menu: builds four corner pieces, a panel and a center piece, then the three option texts (the third with control byte 0x12 and colons removed) stacked vertically. |
| `pause_option_menu_update.c` | 1 | Update callback of the three-option menu: moves the selection past disabled options, runs the chosen one on Cross, leaves the menu on Triangle, Select or Start, and places the highlight. |
| `pause_options_handle_buttons.c` | 4 | Handles the pause options menu's buttons: Cross runs the selected row's action if enabled, Triangle goes to the pause main screen, Start or Select closes the menu, L2 and R2 switch to other screens. |
| `pause_options_menu_list_create.c` | 1 | layout as frontbin's `options_build_list` (same menu setup) |
| `pause_options_start.c` | 1 | Start callback of the pause options menu: creates its image loader, fits the title, builds the frame, elements and list, and restores this context's selected row. |
| `pause_options_stop.c` | 3 | Stop callback of the pause options menu: remembers the selected row for this context, releases GUI slots and the image loader, waits for disc work and resets the popup. |
| `pause_options_update.c` | 1 | Update callback of the pause options menu. |
| `pause_quit_confirm_open.c` | 7 | Menu row action: opens the confirm popup whose acceptance leaves the game (probably quit), and puts the menu in its waiting state. |
| `pause_screen_start_mp.c` | 1 | Start callback of a multiplayer menu (probably the in-game pause menu): clears its state, builds the titled frame with the title scale and angle fitted to the text width, creates the menu's elements and fills its option list with the last selected row. |
| `pause_screen_update_mp.c` | 1 | Update callback of the same menu: in state 0 it moves the option list with the player's buttons and handles the choice; in state 1 it waits for the open popup to close and may then request level -1 (leaving the game, probably). |
| `pause_three_row_panel_screen.c` | 4 | Returns the three-row panel's screen record, setting up its callbacks on the first call. |
| `pause_three_row_panel_start.c` | 5 | Start callback of a panel with three label and value rows: computes the row layout on first use, builds the icons and texts and resets the panel's animation step. |
| `pause_three_row_panel_update.c` | 1 | Update callback of the three-row panel: sets the values to zero, fades it in, holds it (Cross skips the wait), fades it out and then leaves the pause menu. |
| `playing_scene_frame_get.c` | 2 | Returns the word at `playing_scene_frame`, which other code reads as a frame count. |
| `popup_answer_get.c` | 2 | Returns `popup_answer`, probably the last popup's result; menus compare it with 2 after their popup closes. |
| `popup_close.c` | 2 | Returns 1 when the popup box is idle. |
| `popup_init.c` | 1 | Sets up the popup box: records the GUI ids of its text, button prompt and frame pieces and the frame's padding, and puts it in the idle state (1). |
| `popup_queue_mark_seen_mp.c` | 1 | Sets the bit in the bit set `mp_seen_movies` for every id still waiting in the queue, probably marking those messages as seen. |
| `popup_queue_reset_veldin.c` | 1 | Forwards to `popup_queue_reset`. |
| `popup_queue_show_next_mp.c` | 1 | Takes the next entry off the pop-up queue and asks for the game mode that shows it (1 for kind 0, 2 for kind 1). |
| `popup_show.c` | 1 | Opens the popup box with the given text, size and buttons, if it is idle. |
| `popup_unlock_list_refresh_any_phoenix_attack.c` | 1 | Recomputes the flag of every entry in the table `popup_unlock_entries_any_phoenix_attack`: set by a bit of `popup_seen_bits` (kinds 0 and 2), by any bit of a zero-ended list (kind 1), or by D_00142693 (others). |
| `popup_unlock_list_refresh_forced_phoenix_attack.c` | 1 | Recomputes the flag of every entry in the table `popup_unlock_entries_forced_phoenix_attack`: a bit of `popup_seen_bits` (kinds 0 and 2), all bits of a zero-ended list (kind 1), D_00142693 (kind 3) or always (others). |
| `popup_update.c` | 1 | Runs the popup box for one frame: fades it open (state 2), waits for one of its buttons (state 3), fades it shut (state 4) and lays out its elements. |
| `quadratic_fit_derivatives_mid.c` | 2 | Fits a parabola through three timed points and writes the velocity and acceleration at the middle one, with the same special cases as `quadratic_fit_derivatives` for a still or missing step. |
| `quick_l39_select_draw_mp.c` | 5 | Draws one player's quick select menu, but only while the word for that player's slot in `mp_request_slots` is 0: sets the model colors, draws the large models twice with positions negated in between, colors the eight slot models from their items, then draws the slots and labels. |
| `quick_select_assign.c` | 16 | Puts the item under the grid cursor into the current slot of the ring being edited, removing any other copy of it from that ring, and advances the ring cursor. |
| `quick_select_cancel_mp.c` | 7 | Flags that the player's pending quick select should be dropped. |
| `quick_select_hold_update.c` | 5 | The ring's hold check. |
| `quick_select_init_mp.c` | 1 | Builds one player's radial selection menu: its models, text, sprites, eight slots placed around a circle and the tweens that animate them. |
| `quick_select_item_colors.c` | 1 | Gives an item's quick select colors: a color chosen by its weapon level, plus two highlight colors that are nonzero only when its row's first byte is set and `weapon_max_level` is positive for it. |
| `quick_select_layout_mp.c` | 2 | Positions, sizes and colors the eight ring sprites of the radial menu, with a smaller layout when three or more players share the screen. |
| `quick_select_menu_build.c` | 1 | Builds the pause menu's quick select page: the 5 by 4 weapon grid, the 4 by 2 gadget grid, the description panel and the eight-slot ring, which starts as a copy of the player's two quick select rings. |
| `quick_select_page_cursor_move.c` | 2 | Moves the quick select page's cursor over the selected cell, showing the cursor element of the current grid and hiding the other. |
| `quick_select_player_block.c` | 1 | Returns the address of player b's block in the table at a (1560 bytes a block); the third argument is unused. |
| `quick_select_ring_place.c` | 1 | Places eight widgets of a row on an ellipse of radius 74 (scaled per axis) around (cx, cy), probably the quick select ring; the angle step is a full turn over `quick_select_ring_slot_count`, and the widget numbered `quick_select_ring_drop_slot` is moved down by `quick_select_ring_drop_pixels`. |
| `quick_select_slot_pages_reset_mp.c` | 1 | Sets the first word of `quick_select_slot_count_mp` to 8, points the first entry of `mp_quick_select_slot_pages` at `quick_select_first_slot_page_mp` and clears D_L39_00242AD8. |
| `quick_select_stat_line_update.c` | 1 | Fills the quick select page's extra stat line (text 0x1604 and the figure from `weapon_menu_damage_stat`) and draws the progress bar of the selected weapon; both are left blank or hidden for gadgets and items not owned. |
| `quick_select_tap_set.c` | 4 | Records a quick-select button tap (`quick_select_tap_flag`). |
| `quick_select_update.c` | 2 | Updates player idx's quick select ring: fills the eight slots with their weapons' icons, colors and ammo and XP bars, shows the selected item, and hides the ring when its timer runs out. |
| `quick_select_update_mp.c` | 5 | Per-frame update of a player's quick select ring, a HUD item: the left stick or the d-pad moves the highlighted slot, the pad mapped to page two swaps the set of entries, and releasing triangle applies the chosen entry (equips the item, or for entries -1 to -4 sets a mode byte) and closes the ring. |
| `radar_draw_blip.c` | 2 | Draws one radar marker for a moby: its offset from the hero, flattened to the camera plane, clamped in range and drawn as a textured square. |
| `ring_blocker_update.c` | 6 | Update of a ring blocker (class 0x1C06): rises into its lane, travels along it oriented to the ring, then sinks and is removed at the end. |
| `ring_cover_update.c` | 2 | Update of the ring's cover (class 0x1C4F): creates four segments and follows the ring; once triggered it opens them one at a time, three by swinging and the last by sliding out, then removes them. |
| `ring_entry_add.c` | 2 | Adds an entry to the 16-slot ring `check_cache_table`: reads two words, a short and a byte from the source (`check_range_is_new`), stores them and returns the 16-bit id (slot / counter << 6), or 0 when the source gives nothing. @return the entry id, or 0. |
| `ring_game_draw_fail_tint.c` | 3 | Draw callback for the failed state: passes a pulsing color to `fill_screen_rgba`, probably to tint the screen, then sets the GS test register. |
| `ring_game_draw_hits_gauge.c` | 4 | Draws gauge 3 filled with the fraction of hits the round still needs, its color pulsing when fewer than two remain. |
| `ring_game_draw_prompt.c` | 1 | Draw callback that draws text 0x16C3 in the box described by `ring_game_prompt_box`. |
| `ring_game_tint_round.c` | 18 | Shows the moby (clears bit 0x80 of its flags) and tints it with the entry of the color table `ring_game_round_colours` for the given round. |
| `ring_game_update.c` | 11 | Update of the controller of the ring minigame: waits for the hero, runs the intro, plays each round (spawning hazards and pickups around the ring), and handles round changes, pausing, winning, failing and teardown. |
| `ring_game_update_hit_text.c` | 2 | Writes the hit counter, hits so far out of the number the current round needs, into the HUD text buffer `ring_game_hit_text`. |
| `ring_projectile_draw.c` | 1 | Draw callback of a ring projectile: emits its particles and draws its two counter-spinning billboards, pulsing in size for kind 6, then advances the spin. |
| `ring_projectile_particle_update.c` | 2 | Particle update for a ring projectile's sparks: places a new particle near the projectile, then each frame fades it, grows it for kinds 0, 3 and 6, and moves it along with the projectile. |
| `ring_projectile_update.c` | 2 | Update of a ring projectile (class 0x1C04): moves it from the inner joint toward its lane joint, failing the round if a hazard arrives, and bursting on arrival. |
| `ring_shot_emit_sparkle.c` | 10 | Spawns one sparkle particle at the moby, of random size and spin direction. |
| `ring_shot_update.c` | 2 | Update of a player shot (class 0x1C16): flies it down its lane, bursting on a projectile (counting wrong hits on pickups and blockers for the hints) and vanishing at the end. |
| `scene_chunk_start_actors_mp.c` | 2 | Unpacks the scene chunk just read (probably a cinematic) and prepares its actors: spawns any moby not yet created, gives it an animation slot and points its animation sequences and pvars into the chunk. |
| `screen_copy_regions_process_mp.c` | 2 | Processes the pending screen copy regions from the highest slot down: reads each region back from the frame into one of two buffers while the one read before is handled. |
| `screen_fade_in_start.c` | 1 | Sets the player's fade level (`screen_fade_level`) to 1, stores 1 / frames as its rate at camera +0x128 and clears +0x12C; probably starts a fade from black that lasts that many frames. |
| `screen_mobys_reset_a.c` | 1 | Resets three words of state (`level_load_words_reset`), then removes every moby held in the list that `screen_mobys_remove` empties. |
| `screen_mobys_reset_b.c` | 1 | Resets three words of state (`level_load_words_reset`), then removes every moby held in the list that `screen_mobys_remove` empties. |
| `screen_overlay_draw_mp.c` | 2 | Draws a full-screen rectangle from a settings block: the color at +4 (nothing if its alpha is zero) with the blend register value at +8, and depth writes off. |
| `screen_request_set_3.c` | 1 | Sets D_L01_001D6560 to 3. |
| `screen_save_to_memory.c` | 1 | Waits for drawing and the vertical sync, counts the frame, then passes source, `gs_frame_buffer_address` and the screen height times 2048 to `gs_memory_save`. |
| `shadow_direction_update_mp.c` | 1 | Writes the vector `mp_shadow_direction` from local hero 0's moby light direction: its heading at a length of 0.14 in x and y, with z fixed at -0.99. |
| `shield_list_build.c` | 5 | Rebuilds the linked list of shields (class 0x1E6F) that have the flag at pvars +0x62 set, linked through pvars +0x64. |
| `skill_points_screen_start.c` | 1 | Start callback of the screen from `skill_points_screen`: builds a titled frame with outlined panels for an image, two text areas, a text line and a list, and sets up image loader 0 and the list widget. |
| `skill_points_screen_update.c` | 6 | Per-frame update of the skill points screen. |
| `skin_list.c` | 1 | Builds the vendor's skin list from the ten-entry skin table and sets up the list widget that shows it. |
| `spline_sample_map_path.c` | 1 | Passes spline i to the spline sampler `spline_sample` and returns 0; returns -1 when i is -1 or has no spline. |
| `split_screen_loop_mp.c` | 1 | The split-screen main loop, running while the game mode is 0 and there is more than one view: each frame renders the views in the order `split_screen_view_order` returns (probably by recorded render time), draws the divider bars, and paces the frame against the hardware timer. |
| `split_screen_view_render_mp.c` | 1 | Renders one split-screen view: runs the layout's setup callback, saves the view's packet buffer pointers, records how long it took, and restores view 0's pointers afterwards. is_first and is_last mark the first and last view of a frame. |
| `tie_instance_update_bounds.c` | 2 | Recomputes the world bounding sphere of static instance `index` from its class sphere and matrix, and stores the inverse length of each matrix row in the row's fourth word. |
| `transition_draw_frame_mp.c` | 1 | Builds the transition frame's draw list: view matrices and setup, the transition's render callback if set, then the screen overlay. |
| `tweak_menu_update.c` | 4 | Updates the museum's tweak menu: up and down move the selection and scroll, left and right change the selected value within its limits (faster with a shoulder button held), and Triangle or Square closes it. |
| `unlink_hud_bank.c` | 1 | Unlinks HUD bank n: turns the pointers in its two sets of 8-byte records back into offsets marked with the top bit and forgets the bank's base. |
| `unlock_menu_activate_entry.c` | 6 | Activates the selected entry if it is unlocked, by its kind: queue one popup or a list of them, leave with exit code 9, or act on its title number (open another screen, or queue popup 2 and leave with code 8). |
| `unlock_menu_create_elements.c` | 1 | Creates the GUI elements described by a table ending in id 0: containers, models, sprites, outlines, shadowed texts and text boxes, with optional alignment, hiding and parent for each. |
| `unlock_menu_list_create.c` | 1 | Sets up the list widget of the unlockable-entries menu: one row per entry, with locked ones greyed and named by string 0x1C8. |
| `unlock_menu_refresh_entries_phoenix_attack.c` | 1 | Recomputes the flag of every entry in the table `unlock_menu_entries` (ends at id 0). |
| `unlock_menu_start.c` | 1 | Start callback of the unlockable-entries menu: loads buffers, builds the frame and elements, fills the list and shows the picture of the first unlocked entry. |
| `unlock_menu_update.c` | 4 | Per-frame update of the unlockable-entries menu: updates the list (without up and down while any entry is locked), the details and the buttons, and leaves when a close has been requested. |
| `uses_scoreboard_screen_mp.c` | 1 | Returns 1 when the match mode is 2 (probably deathmatch) or the level number is 0x2E to 0x31. |
| `vo_buf_commit_frame_mp.c` | 1 | Commits the frame just decoded: marks it ready (status 2), then advances the write index and count with interrupts off. |
| `widget_base_destroy.c` | 1 | Destructor of the base widget class: restores its vtable and frees the memory when bit 0 of flags is set. |

## `src/boot_elf/text/ui/`

| File | Functions | What it has |
|---|---:|---|
| `bar_widget_set_value.c` | 4 | Sets a bar widget's value to `value`, capped at the maximum, by setting the filled width in proportion to the full width. |
| `container_widget_set_flag.c` | 9 | Sets or clears the bits of mask in the container's own option byte (+0x4C of its block). |
| `downsample_map_coverage.c` | 1 | Builds the 0x800-byte, one-bit map coverage mask in out from the 4-bit coverage image behind `map_coverage_image`: each output bit is set when four source rows add up to at least 8 at that column. |
| `draw_box_frame.c` | 1 | Draws the border of a box from the GUI's widget models: four corner pieces and four edges stretched to fit the rectangle (top, bottom, left, right), tinted `alpha`/`rgb`. |
| `draw_screen_glint.c` | 2 | Draws a textured band across the surface spanned by the four corners, lifted slightly towards the camera, and slides it along by the object's speed; probably a glint sweeping over a screen. |
| `exec_boot_program.c` | 1 | Builds a two-entry argument list (a buffer, and a copy of the 6 bytes at `exec_boot_option_prefix` that `encode_boot_options` extends from offset 5) and hands it with the path `exec_program_path` to `shutdown_and_exec`, probably to launch another executable. |
| `frame_widget_center_on.c` | 1 | from frontbin twin `frame_widget_center_on` |
| `front_gui_draw.c` | 1 | Draws GUI page `page` of the front end. |
| `front_gui_init.c` | 1 | Sets up the front-end GUI: registers the element methods, sets the screen metrics, registers page 0 and ten static objects in the manager's slots, creates two memory pools and selects page 0. |
| `front_gui_update_slots.c` | 4 | Calls the update method of every object registered in the GUI manager's twelve slots. |
| `frontend_run_boot.c` | 1 | Runs the boot front end: loads its data and the text for the selected language, then draws frames until `boot_front_end_done` is set. |
| `gui_alloc_size_set_boot.c` | 69 | Records the byte size of the next GUI allocation. |
| `gui_behavior_destroy.c` | 1 | Base destructor of a GUI behavior: restores the base vtable and frees the object when bit 0 of `flags` is set. |
| `gui_behavior_lerp_weights.c` | 1 | Writes four weights for parameter `t` into `out`: t, t/2, 1-t and (1-t)/2. |
| `gui_container_add_element_by_id.c` | 1 | Adds the element with id element_id to a container. |
| `gui_container_construct.c` | 1 | Constructs a container element: a base element with an empty 16-slot child block, the whole of its rectangle as inner rectangle, and clipping off. |
| `gui_container_destroy.c` | 2 | Destructor of a container: releases its layout object and children, frees the child block, and frees the container itself when bit 0 of flags is set. |
| `gui_container_release_children.c` | 1 | Releases the reference to each of a container's children and clears their slots. |
| `gui_container_set_inner_rect.c` | 13 | If the element is a container, sets the part of its rectangle that it lays its contents out in and clips to, as fractions: left, right, top, bottom. |
| `gui_context_release_slot_boot.c` | 10 | Releases the element in the given root slot (under 35) and empties the slot, then runs four full passes of the context's element sweep so that elements left without references are destroyed. |
| `gui_context_set_slot_boot.c` | 1 | Puts the element with the given id into empty root slot number slot (under 35) of the context and takes a reference on it. |
| `gui_draw_begin_boot.c` | 2 | Begins GUI drawing: saves the view field (probably the field of view) and sets it to 0.62, rebuilds the view, sets the pixel tests and remembers the current font. |
| `gui_draw_framed_message.c` | 1 | Draws a message in a frame, if the GUI is there. |
| `gui_draw_section_begin_boot.c` | 5 | Opens a DMA chain section with argument 0. |
| `gui_element_has_flags.c` | 14 | Sets the bits of mask in the element's flags word when set is nonzero, and clears them otherwise. |
| `gui_element_init.c` | 1 | Constructs a GUI element with the defaults: visible, centered in its parent at full size, alignment 3 on both axes, and a translucent black drop shadow offset by 0.005 that starts switched off. |
| `gui_element_sweep_bucket_boot.c` | 5 | Sweep step for one element table bucket of a context: if the element in the bucket has no references left, removes it from the table, destroys it and returns its memory to GUI heap 1. |
| `gui_element_sweeper_get_boot.c` | 3 | Returns the element sweep cursor at the given index from a four-entry table, building the five static cursors on first use (each covers all 0x400 buckets of one context). |
| `gui_element_table_find_boot.c` | 11 | Looks up id key in a 0x400-entry open-addressed hash table with double hashing. |
| `gui_frame_construct.c` | 1 | Constructs a frame element (a rectangle outline): a base element, half the parent's size, with bars 0.01 thick in color 0x80F00000 and no update callback. |
| `gui_frame_draw.c` | 11 | Returns a color set with all four corners equal to color. |
| `gui_frame_get_bounds.c` | 1 | If the element is a frame, asks it for its aligned rectangle within `gui_root_rect` (probably the whole screen) and writes the four edges out. |
| `gui_frame_is_type.c` | 2 | Returns whether the element is a frame for type_id (`gui_outline_type_id`), falling back on the plain element's test. |
| `gui_frame_set_thickness.c` | 13 | If the element is a frame, sets how thick its bars are: the side bars' width and the top and bottom bars' height. |
| `gui_get_aspect_mode.c` | 30 | Returns the GUI aspect mode flag. |
| `gui_handlers_add_corner_colors.c` | 13 | Registers handler for an element type in an 8-slot open-addressed hash table of four-color handlers. |
| `gui_handlers_add_f32x2.c` | 17 | Registers handler for an element type in an 8-slot open-addressed hash table of two-float (position, size, shadow offset) handlers. |
| `gui_handlers_add_get_bounds.c` | 15 | Registers handler for an element type in an 8-slot open-addressed hash table of get-bounds handlers. |
| `gui_layout_build.c` | 1 | Builds GUI elements from a table that ends at a zero id. |
| `gui_manager_get_heap_boot.c` | 24 | Returns GUI heap number index from the manager's data. |
| `gui_manager_init_boot.c` | 1 | Initializes the GUI manager: points it at its static data block, clears the context table, heap slots, object table and both callback lists, and returns the manager. |
| `gui_model_center_in.c` | 7 | Moves the element to the center of rect (left, top, right, bottom). |
| `gui_model_get_bounds.c` | 1 | If the element is a model, asks it for its aligned rectangle within `gui_root_rect` (probably the whole screen) and writes the four edges out. |
| `gui_set_aspect_mode.c` | 1 | Turns the GUI's aspect adjustment on or off (probably for wide screen): stores the flag and sets the horizontal factor to 14/13 and the vertical factor to 0.9, or both to 1. |
| `gui_set_scissor.c` | 1 | Sets the drawing scissor to a rectangle given in fractions of the screen. |
| `gui_sprite_center_on_rect.c` | 12 | from frontbin's twin (already C) |
| `gui_sprite_destroy.c` | 6 | Destructor of a sprite: puts back the root object's vtable and frees the memory when bit 0 of the flags argument is set. |
| `gui_sprite_get_edges_handler.c` | 1 | If the element is a sprite, asks it for its aligned rectangle within `gui_root_rect` (probably the whole screen) and writes the four edges out. |
| `gui_text_box_destroy.c` | 18 | Destructor of the text box element: returns the text block to the allocator, restores the base virtual table and frees the element when bit 0 of flags is set. |
| `gui_text_box_draw.c` | 3 | Prints the text box's cursor string into the rectangle, all given as screen fractions. |
| `gui_text_box_get_bounds.c` | 1 | If the element is a text box, asks it for its aligned rectangle within `gui_root_rect` (probably the whole screen) and writes the four edges out. |
| `gui_text_center_on_rect.c` | 2 | Moves the element to the center of a rectangle. |
| `gui_text_get_edges_handler.c` | 1 | Not described yet. |
| `gui_textbox_set_scroll.c` | 20 | If the element is a text box, sets the offset its text is drawn at (the scroll position) and restarts its scrolling. |
| `gui_update_hooks.c` | 4 | Per-frame update of the object at `hud_gui`: does nothing while `front_gui_hidden` is set, its veto callback returns nonzero or any registered hook returns nonzero (or in state 4 unless `overlay_state_get` returns 7). |
| `gui_update_message_boxes.c` | 1 | Updates the one element of the array in the object at `hud_gui` (probably the HUD manager), if that object exists. |
| `hud_alloc_mem.c` | 1 | Takes size bytes, rounded up to 16, from the HUD memory pool, setting the pool up first if needed. |
| `hud_ammo_item.c` | 3 | Returns the hero's current item (at hero+0x1228) if the row of its current level has a nonzero field and the hero byte is zero, otherwise 0. |
| `hud_anim_find.c` | 3 | Looks up key in the HUD's animation table (8-byte entries ending with 0xFFFF) and returns its index; a missing key gives the index of the terminator. |
| `hud_anim_frame.c` | 1 | Picks the current frame of a HUD icon animation and stores it at +4. |
| `hud_apply_anchor.c` | 1 | Turns a widget's anchor point into its top left corner according to its alignment flags: centered by default, with bit 0 or 1 keeping the top edge, bit 2 the left edge and bit 3 aligning the right edge. |
| `hud_apply_slide.c` | 2 | Offsets a widget's position for its slide animation. |
| `hud_arc.c` | 2 | Draws part of a textured ring centered on (x, y) between two radii, as 16 quads stepping (end_angle - start_angle) / n radians each. a4 and a5 are per-corner attribute arrays passed on to each quad; col selects the texture. |
| `hud_bar_draw.c` | 3 | Draws a counter as a bar: a background, a fill proportional to the shown number over the maximum, and a small icon hidden when D_001A666A is 0. |
| `hud_counter_init.c` | 3 | Initializes a number counter widget: reads the starting value (capped at the maximum at +8, or 99999 when there is no value pointer) and widens the widget to fit the digits of the maximum. |
| `hud_draw_sprite.c` | 1 | Draws a whole HUD texture as a w by h sprite with its top-left corner at (x, y), with the given alpha. |
| `hud_draw_sprite_gradient.c` | 2 | Draws a whole HUD texture as a w by h quad at (x, y), with a separate color for each corner: top left, top right, bottom left, bottom right. |
| `hud_draw_sprite_rotated.c` | 1 | Draws a whole HUD texture as a quad centered on (x, y) and rotated by ang radians, with a color per corner. h is the half-size along the direction of ang and w the half-size across it. |
| `hud_get_texture.c` | 1 | Looks up icon key in the HUD texture directory and returns the texture index of its frame n, or 0 if there is no such frame or either of its images has the top bit set in its first word. |
| `hud_gui_construct.c` | 5 | Constructor of the whole in-game GUI: four sets of 26 bar widgets, one more bar, four weapon panels, a sprite and five message boxes. |
| `hud_health_draw.c` | 4 | Updates the health HUD: splits the bar by health over maximum (or a vehicle's health when the hero drives one), sets the digit glyphs and the maximum text, lays them out, and makes them pulse red while health is under 15%. |
| `hud_health_refresh_layout.c` | 1 | When ownership of item 0x20 has changed since the last call, swaps the two health HUD models to the matching pair (0x8E/0x8F when owned, 0x8C/0x8D otherwise) and moves elements 0x9000C and 0x90007 to suit. |
| `hud_health_screen_update_boot.c` | 8 | Update callback of the health HUD screen: while its timer runs and it is not disabled, counts the timer down and refreshes the display; otherwise hides element 0x90000. |
| `hud_health_show_boot.c` | 1 | While the health HUD's screen is up and not disabled (`hud_health_disabled`), sets its stay-on timer to the given number of frames, shows element 0x90000 if that is non-zero and runs one update. |
| `hud_init_mem_pool.c` | 1 | Sets up the HUD memory pool: the start pointer and an end 0x64000 bytes above it. |
| `hud_load.c` | 1 | Probably loads the HUD: copies the header block out of the HUD archive, sets the pointers to its tables, then loads the five banks, decompressing the first two and copying the others to IOP memory. |
| `hud_sprite_draw.c` | 2 | Draws one queued HUD sprite record at screen position (x, y). |
| `hud_sprites_draw.c` | 3 | Draws the reticle, then the queued HUD sprites that belong to view a and whose owner object is still alive; each is placed either at a projected world position or at a fraction of the screen size. |
| `hud_texture_tex0.c` | 1 | Returns the GS TEX0 register value for a HUD texture. |
| `hud_upload_bank.c` | 1 | Uploads every image page of a HUD texture bank to GS memory and records where each one went. |
| `hud_widget_configure_boot.c` | 1 | Configures the HUD widget slot given by the low four bits of slot_flags with its callbacks and settings, unless they are unchanged, and returns the slot's id. |
| `hud_widget_set_anim.c` | 1 | Gives a widget the HUD animation named by key, falling back to the first entry if the key is not found. |
| `hud_widget_start.c` | 1 | Starts a widget with its pending settings: sets its animation, copies the pending values and callbacks into the live ones and runs the init callback. |
| `hud_widgets_update.c` | 1 | Ticks the 13 HUD widget slots: counts down each slot's hold timer, moves its fade level up (to 30) while the timer runs and down (to -6) after, and applies pending contents once a slot is fully hidden. |
| `icon_source_set.c` | 5 | Looks up entry (key, n) with `hud_get_texture`, stores it at +8 and returns whether it was found. |
| `list_menu_get.c` | 29 | Returns list menu idx (0 to 3), initializing all four on the first call. |
| `list_menu_init.c` | 1 | Initializes a scrolling list menu: clears its rows and columns and sets the default panel, highlight and row bar placement. |
| `map_calibration_for_level.c` | 2 | Returns the 32-byte map calibration record (probably two world points and their two positions on the map) for a level. sub selects a sub-area, -1 meaning the current one; some levels pick a different record by sub-area or by where the hero is. |
| `map_record_pack.c` | 1 | Writes the current level's 2 KB map record (probably the explored map) to out, when the map object is active: zeroes if it has no data, otherwise a compressed copy, or a 128x128 bit mask if compressing returns -1. |
| `menu_panel_build.c` | 1 | Builds a framed panel under parent: four frame images, a backing box, a title string (its scale fitted to the text width), optional left and right button labels and four more boxes from the table at `menu_panel_bar_x`, all added to panel. |
| `menu_screen_enter.c` | 2 | Enter callback of the five-item menu screen: creates its background panels and highlight, adds one text item per entry of `menu_screen_entries` (string 0x169C gets its own style and position), lays them out vertically and adds the animated corner quads. |
| `options_apply_display_mode.c` | 1 | Waits for pending graphics work and reapplies the video mode, with a wider frame buffer when progressive scan is on. |
| `options_list_setup.c` | 6 | Sets up the two-column option list widget: up to six visible rows, its layout, colors and column alignment, and the label of each row from the `options_list_rows` table. |
| `options_preview_init.c` | 4 | Takes menu buffers 0 and 2 and hands them, with disc data from `disc_toc`, to the first preview player. |
| `options_reload_language.c` | 1 | Unpacks the string table of the current language, turns its offsets into pointers, then refreshes the screen's title and footer texts and refits the title to its width. |
| `options_screen_enter.c` | 1 | Enter callback of the options screen: resets the selection and popup state, sets up the preview player, builds the frame and layout, shrinks the title if text 0x107 is too wide, then fills the option list. |
| `options_screen_exit.c` | 4 | Exit callback of the options screen: releases GUI slots 16, 17 and 20, shuts the preview player down, waits for pending disc work and dismisses any popup. |
| `pause_menu_screen_exit.c` | 8 | Exit callback of the screen made by `main_menu_screen`: releases GUI slots 16 and 17. |
| `popup_draw.c` | 1 | Draws the open prompt: a box with the body text and, for style 0, confirm and cancel labels (style 1: confirm only). |
| `project_to_screen.c` | 1 | Projects a world position to the screen through the camera and stores its horizontal and vertical position as fractions of the screen size. |
| `queue_frame_setup.c` | 3 | Appends the commands that start a frame's drawing to the DMA chain: the data at `gfx_frame_start_packet`, the draw environment at `draw_env_packet`, the view's scissor rectangle for both drawing contexts and the view's fog color. |
| `quick_select_fill_slots.c` | 1 | Fills the eight quick-select slots from one of the two item rings (the second if ring is nonzero), with each item's icon from its weapon table row, and selects the first page. |
| `quick_select_pause_close.c` | 5 | If the overlay is the quick-select pause and at its first step, moves it to the closing step. |
| `quick_select_ring_draw.c` | 1 | Draws the quick-select ring: the slots and, for the selected weapon, its ammo, XP bar, name (split over two lines at a hyphen or space) and level. |
| `quick_select_ring_init_boot.c` | 1 | Initializes the quick-select ring widget: loads the first ring and sets its size, position flags and fade state. |
| `quick_select_ring_update.c` | 2 | Updates the quick-select ring: reads the stick and d-pad to choose a slot, preloads the chosen weapon and, once the button is released, equips it and closes the widget. |
| `remove_hud_item.c` | 1 | the copy of `remove_hud_item` |
| `results_screen_draw.c` | 1 | Draws the panel at `results_screen_state`. |
| `results_screen_init.c` | 5 | Sets up the panel state at `results_screen_state`, probably an end-of-challenge results screen: loads its three label strings and copies the time and two totals from the hero data. title is the panel image index; show_tally selects the full results panel rather than the emblem animation. |
| `screen_bottom_line_draw.c` | 6 | Appends a short drawing packet to the display list at `packet_write_ptr_short`: the GIF tag at `screen_bottom_line_giftag` and two vertices 512 pixels apart on one line (x 0x6FF8 and 0x8FF8, y 0x8FE8 in GS 1/16 pixel units). |
| `screen_fade_update.c` | 2 | Sets the screen fade for a frame of a timed sequence: fully black outside it, ramping from black over the first fade_in frames and back to black over the last fade_out frames, and clear in between. |
| `set_screen_message.c` | 5 | Sets the text of the message screen in advance and flags it so that entering the screen keeps it. |
| `travel_screen_init.c` | 1 | Init callback of a travel scene screen, with two variants selected by the argument. |
| `travel_screen_update.c` | 3 | Per-frame update of a front-end screen that plays background scenes: advances the current scene and, when it ends, removes its mobys and starts a random next one, or the closing scene chosen by `travel_screen_exit_choice` if the caller asked to leave. |
| `widget_set_pulse_color.c` | 1 | Colors widget a with a blend of two fixed colors at the current pulse value (`highlight_pulse_value`). |

## `src/frontbin/ui/`

| File | Functions | What it has |
|---|---:|---|
| `container_widget_set_flag.c` | 2 | Returns a four-corner color set with every corner set to c. |
| `gui_outline_set_thickness.c` | 1 | Empty: does nothing and returns no defined value. |
| `gui_page_release_root.c` | 4 | Not described yet. |
| `hud_apply_slide.c` | 1 | Returns v, or 0 if it is negative. |
| `icon_source_set.c` | 1 | Calls the source object's virtual method at vtable +0x1C with arg and 0. |
| `quick_select_ring_update.c` | 1 | from rac2-decomp's InfoOf (func_0028BE00): an item's entry in the `weapon_table` table |
| `widget_set_height.c` | 1 | Stores `value` of a bar widget (the bars here are given 1). |
