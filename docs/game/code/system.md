# Code index: system

Every file with functions of this system, with one line about the main function of each. How the system works is in
[system.md](../system.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/system/`

| File | Functions | What it has |
|---|---:|---|
| `debug_line_draw.c` | 3 | Draws a thick line between two points as three textured quads (start cap, body, end cap). |
| `droid_spawner_find_free_slot.c` | 1 | Finds a free droid slot of a spawner: the slot arrays at pVar +0x310 (droid) and +0x328 (unit) hold up to pVar +0x468 entries; a slot is free when its unit is gone, inactive, no longer a Shock Droid (class 0x1A1B) or not the recorded moby. @return the slot index, or -1 when all are used. |
| `iop_module_load_buffer_mp.c` | 5 | Copies an IOP module of size bytes from EE memory at ee_data to IOP memory at iop_address, waits for the transfer and starts it with the argument block args of length args_length. |
| `mpeg_copy_split_buffer.c` | 1 | Copies two input spans into two output spans, as into a ring buffer that may wrap. |
| `mpeg_copy_split_buffer_2.c` | 1 | Copies two input spans into two output spans, as into a ring buffer that may wrap. |
| `mpeg_copy_split_buffer_3.c` | 1 | from rac2-decomp's func_00350460, renamed |
| `mpeg_copy_split_buffer_4.c` | 1 | from rac2-decomp's func_00350460, renamed |
| `pad_buttons_latest_mp.c` | 4 | Returns the newest button word in a pad's 7-entry history; a null pad means pad 0. |
| `pad_history_clear.c` | 6 | Empties a pad's frame history (pad 0 when none is given). |
| `pad_linked_light_enabled.c` | 1 | Returns whether the Base Light linked to this pad (moby index in pVar +0x50) lets it work (base_light_targetable); 0 when it has no link. @param a0 the pad moby. |
| `pad_process_report_mp.c` | 1 | Turns a raw controller report of n bytes into the pad record's state: buttons and history, stick and pressure values, mirrored controls, input delay, pressed and released masks, input locks, stick flicks (button bit 0x10000) and auto-repeat. |
| `pad_reprocess_report_mp.c` | 2 | Clears a pad's buttons, keeping the previous ones, and processes the last report again if the pad is connected and the report is valid. |
| `pad_rumble_update_mp.c` | 1 | Updates controller vibration for all eight pads: advances each pad's rumble steps, turns the small motor's strength into an on/off pulse train by accumulating it, and copies the large motor's strength. |
| `pads_rumble_update_mp.c` | 1 | Small update run while split-screen drawing waits: reads the controllers of all connected players (or runs a single shared update when a flag is set), then advances two more subsystems, including rumble. |
| `pool_l39_alloc.c` | 1 | Returns a free element of the pool, taken from the free list first and then from unused space, and counts it; returns 0 and asserts when the pool is full. |
| `put_draw_buffer_large.c` | 1 | from rac2-decomp's func_00284EA8 |
| `put_draw_buffer_large_thunk.c` | 1 | Calls `gfx_put_draw_env`. |
| `store_result_callback.c` | 1 | Completion callback that writes the result to the address passed as user data, if it is not 0. |
| `unit_group_alloc.c` | 11 | Returns the index of a free unit group: an empty one, or one whose first member is no longer an active unit (which is then cleared). -1 when all 40 are in use. |
| `unit_send_timer_message.c` | 1 | Stores a time (the network frame plus a delay) in the unit's pVar and, unless the console is a client of another (w170 is 0), sends it to every console as a DME application message with the unit's moby index. @param a0_ the unit moby. @param a1 the delay in frames. |
| `word_clear_and_return.c` | 1 | Clears the word at p and returns p. |
| `x509_lookup_file.c` | 1 | Returns the address of the table at `x509_file_lookup_method`, which callers pass to the certificate store to add a lookup method (probably the file lookup). |

## `src/boot_elf/text/system/`

| File | Functions | What it has |
|---|---:|---|
| `append_fullscreen_setup_strips.c` | 3 | Appends GS data that draws a row of 32-pixel-wide sprites over the whole screen with ALPHA 0x64 and TEST 0x35001. |
| `archive_chunk_decompress.c` | 1 | Decompresses entry index + 1 of the level archive to dest, rounded up to 16 bytes (skipped when dest is 0), and clears the word kept for that index. |
| `autosave_request.c` | 1 | Queues an autosave to the memory card. |
| `bank_load_store_callback.c` | 36 | Calls `snd_init_streaming` with (7, 0xA000, 0, 1) as part of starting up the sound and streaming system. |
| `block_pool_destroy.c` | 9 | Destructor of the class with virtual table `block_pool_vtable`, probably the pool's base class: restores the table and frees the object when bit 0 of flags is set. |
| `bloom_init.c` | 7 | Sets up the screen blur effect (probably bloom): allocates its buffers in graphics memory, takes the frame buffer address from `gs_frame_buffer_address`, builds both fixed DMA packets and sets bit 0 of `screen_effect_ready_flags`. |
| `blur_copy_four_taps.c` | 1 | Draws one buffer into another four times with four texture rectangles and additive blending at alpha 0x32 each, the first pass overwriting: a four-tap blur when the rectangles differ by a texel. |
| `buffer_pool_init.c` | 3 | Lays out the table of seven reusable buffers: small ones (0x12C00 bytes) and large ones (0x4F000 bytes), taken from `buffer_pool_memory` and from a second region starting at address 0. |
| `buffer_pool_size.c` | 1 | Returns the size of the pool buffer at the given address (0x4F000 or 0x12C00), or -1 if it is not one. |
| `clamp_f32_boot.c` | 11 | Clamps *p to the range lo to hi. |
| `copy_buffer_scaled.c` | 5 | Copies the buffer at src, scaled, into the buffer at dest: derives the texture size exponents and draws it with copy_buffer_rect from a 9.5-pixel origin. |
| `copy_to_ring_areas.c` | 34 | Copies two source spans into two destination spans (the two halves of a ring buffer's free space). |
| `cpu_sync_pipeline.c` | 4 | Waits for the CPU pipeline to drain (the sync.p instruction). |
| `display_apply_placement.c` | 2 | Packs the six display placement values (x, y, horizontal and vertical magnification, width, height) into the GS DISPLAY word of the current display environment. |
| `display_mode_apply.c` | 2 | Reapplies the display setup after a mode change: resets the GS, sets up the anti-aliasing buffers 640 or 512 pixels wide depending on `video_wide_buffer`, and reinitialises the screen blur effects. |
| `draw_buffer_to_screen.c` | 1 | Draws the buffer at tex_address (width by height) over the whole screen, then restores state. |
| `emit_depth_tested_alpha_clear.c` | 1 | Writes only the frame's alpha channel over a rectangle, on the pixels that pass a depth test against z (ZTST greater), then restores state. |
| `emit_thruster_flame_pair.c` | 2 | Runs the flame emitter for the moby's points 1 and 2, without the special setting. |
| `fill_buffer_rect.c` | 2 | Draws a flat rectangle of color (r, g, b, a) into the frame buffer at address dest: sets the scissor and frame registers, draws one sprite from (x0, y0) to (x1, y1) and flushes the texture cache. |
| `fonts_upload.c` | 1 | Uploads both fonts' palettes and textures and records their handles, then reselects the current font. |
| `free_ship_engine_glows.c` | 1 | Frees the six engine glow particles and clears their slots. |
| `front_task_set.c` | 3 | Selects the front-end task run by `card_screen_update` (0 means none) and restarts it at step 0. |
| `gravity_up_dir.c` | 1 | Writes the local up direction at pos to out, or the down direction when flag is 0. |
| `gravity_up_dir_cylinder.c` | 1 | Writes the unit horizontal direction from pos towards the point in `gravity_axis_point`, or the opposite direction when up is 0. |
| `hermite_interpolate.c` | 1 | Cubic Hermite interpolation at t between p0 and p1 with tangents m0 and m1. |
| `init_memory_slots.c` | 6 | Fills the table of memory region addresses: the areas after the program image (two level-sized buffers and a 1 MiB block) and the reservations counted down from the top of memory. |
| `keyframe_track_sample.c` | 13 | Samples a keyframe track at `time` into the four floats of `out`, interpolating linearly between the neighboring keys (track modes 0 and 1; mode 2 writes nothing). |
| `knockback_aim_at_targets.c` | 1 | Bends a knockback direction toward nearby crates and similar targets: looks around a point a units along v and, among targets within lim radians of v, turns out to the median heading. |
| `mat3_identity.c` | 2 | Writes a three-row identity matrix (rows of four floats) to the first argument. |
| `mat4_scale_uniform.c` | 9 | Writes a 4x4 uniform scale matrix to the first argument: the float argument on the x, y and z diagonal, last row (0, 0, 0, 1). |
| `occlusion_cell_lookup.c` | 1 | Looks up cell (x, y, z) in the sparse three-level grid at `occlusion_grid` (z first, then y, then x). |
| `occlusion_cell_lookup_pair.c` | 1 | Looks up two grid cells, trying first (x0, y0, z0) if frac is below 0.5 and (x1, y1, z1) otherwise, and the other one if that is empty. |
| `occlusion_mask_update.c` | 3 | Fills the visibility mask at `occlusion_mask` for the camera position, using the grid cell (4 units per side) that holds it. |
| `pads_init.c` | 20 | Sets up the pad library and both multitaps, then opens all eight controller ports and resets their state. |
| `point_lights_update.c` | 3 | Per-frame update of the point lights: copies the quadword at D_001D9310 and a direction turned 0.8 radians from the camera's yaw into `scene_light_table` (probably a camera-following light), then regathers the pieces of each of the 8 lights that moved or changed radius by more than 1. |
| `prompt_clear_result.c` | 7 | Clears the yes/no prompt's result. |
| `pulse_step.c` | 1 | Advances the highlight pulse: moves `highlight_pulse_value` between 0 and 1 by 0.05 times `highlight_pulse_speed` each call, reversing direction at either end. |
| `savegame_pack_all.c` | 6 | Packs the whole game state into the save image at save_data: the sizes of the global and per-level blocks, then the global block and the 37 level blocks. |
| `scene_pool_set.c` | 2 | Sets the list of up to 10 scenes that `scene_pool_pick_random` picks from, marks them all unused, and records the list length and an index to leave out of the all-used test. |
| `scene_start.c` | 5 | Loads a scene and makes it current: resets the word of the state and uploads the scene's first set. |
| `scene_update_mobys.c` | 2 | Poses every moby in the scene for the current scene frame. |
| `shutdown_and_exec.c` | 3 | Shuts down sound and other subsystems and then calls `load_exec_ps2` with the three arguments, which are probably the path, argument count and argument list of another executable to run. |
| `sky_relocate.c` | 5 | Prepares a loaded sky: turns its offsets into pointers, rewrites each 16-byte texture entry (two words shifted down by 4, then the log2 of two sizes) with its cached TEX0 cleared, and relocates every layer and the layer's batches. |
| `sky_shell_rotate.c` | 1 | Advances the three rotation angles of entry idx by n steps of their speeds (65536 to a turn) and builds its rotation matrix at `sky_shell_rotation_matrix`; probably a sky shell. |
| `surface_height_at.c` | 1 | Returns the surface height at pos: that of the flat circular surface around `flat_surface_center` (probably water) when pos is within 0.5 of it, else pos's own height. |
| `temp_buffer_get.c` | 3 | Gives the address of a temporary buffer for size bytes through result: the override set by `temp_buffer_set_override` if there is one and `front_end_active` is 0, else size bytes below the end of the area starting at `temp_buffer_base`. |
| `transition_scene_load.c` | 1 | Loads and sets up the level transition scene: unpacks its data block, registers textures, classes and animations, creates the scene's mobys plus 0x41 spare slots, and applies its fog and view settings. reload_ship also reloads the ship paint and hull if the configuration changed. |
| `transition_scene_step.c` | 1 | Step callback of a transition screen: advances the scene and remembers whether it finished. |
| `tween_construct.c` | 13 | Tween constructor: zeroes the four quadwords of key values and returns the object. |
| `widget3d_archive_find.c` | 7 | Returns the model stored under id `model_id` in a widget archive, or 0 when there is none. |
| `widget3d_archive_parse.c` | 1 | Parses a loaded 3D widget archive: turns each entry's offset into a pointer, prepares that model and counts it in `widget3d_archive_model_count`, logging before and after. |
| `widget3d_measure.c` | 3 | Measures how large a widget model appears on screen: projects every vertex, posed at animation time `time` with scale (`scale_x`, `scale_y`), and returns the width and height of the bounding box. |
| `widget3d_set_aspect_correction.c` | 4 | Sets the flag that makes 3D widgets scale themselves by the aspect correction factors (1.18 horizontally, 1.126 vertically). |

## `src/frontbin/system/`

| File | Functions | What it has |
|---|---:|---|
| `cpu_sync_pipeline.c` | 1 | Empty function: it sets no return value. |
| `init_mem_slots.c` | 1 | Calls func_12BD50 with 2. |
| `objectives_changed.c` | 1 | Not described yet. |
| `skin_get.c` | 16 | Runs the front end: loads its data and the text for the selected language, then updates and draws one frame at a time until `front_end_exit_requested` is set, and changes level on the way out. |
