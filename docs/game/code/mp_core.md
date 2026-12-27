# Code index: mp_core

Every file with functions of this system, with one line about the main function of each. How the system works is in
[network.md](../network.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/mp_core/camera/`

| File | Functions | What it has |
|---|---:|---|
| `camera.c` | 3 | Set a camera's field of view. |
| `visibility.c` | 5 | Choose the normal or alternate fog colour, distance limits and intensities for cameraIndex. |

## `src/mp_core/card/`

| File | Functions | What it has |
|---|---:|---|
| `clear_card_result.c` | 2 | Clear the first card result and return the dialog to state 4. |
| `close_card_load_message.c` | 1 | Run and clear the load completion callback and leave the dialog once the message bit clears. |
| `dialog.c` | 11 | Clear the queued command and target card, then enter the format check in state 6. |
| `dismiss_format_notice.c` | 10 | Consume either response and return to the format prompt, or go back to card detection on removal. |
| `dispatch_card_action.c` | 2 | Run one step of the action chosen on entry to mode 18. |
| `finish_card_dialog.c` | 2 | Run and clear the optional completion callback. |
| `finish_card_load.c` | 1 | Consume the load request. |
| `finish_card_rescan.c` | 1 | Check the scan and available space, restore a saved slot selection when requested, then run the one-shot scan callback. |
| `finish_card_save.c` | 2 | Clear the save request and wait for idle. |
| `invalidate_card_caches.c` | 1 | Mark five cached indices invalid after the memory card worker changes saved data. |
| `mode.c` | 10 | Request a rescan, select the load prompts and switch to mode 4 before clearing the action. |
| `monitor_card_presence.c` | 1 | Return to state 4 when the first port no longer reports a type 2 card. |
| `paths.c` | 1 | Extract the disc identifier from the boot sector and copy the resulting 13-byte save directory prefix into each file path. |
| `prompt.c` | 2 | Choose localized text for the card worker's current state. |
| `request_settings_save.c` | 1 | Pack multiplayer settings for the selected card when saving is enabled and the worker is free. |
| `route_card_request.c` | 1 | Select a load, save or rescan state. |
| `save.c` | 7 | Start the memory card RPC service before the first card poll. |
| `save_settings_callback.c` | 2 | Start writing multiplayer settings when the slot save invokes its callback. |
| `start_card_mode.c` | 1 | Set the requested card action and rewind its step counter when entering mode 18. |
| `update.c` | 2 | Return without updating the card screen. |
| `update_card_dialog.c` | 1 | Handle pending dialog requests, dispatch the current card handler and count frames in that state. |
| `wait_card_acknowledgement.c` | 1 | Resume state 4 once the active card notification has been acknowledged. |
| `wait_card_message.c` | 2 | Stay in the current dialog until the message bit clears, then resume card detection. |
| `wait_create_prompt.c` | 6 | Check that the card remains present. |

## `src/mp_core/cdvd/`

| File | Functions | What it has |
|---|---:|---|
| `cd_dispatch_power_event.c` | 1 | Invoke the power handler with its argument and saved global pointer unless registration is in progress. |
| `cd_get_error.c` | 3 | Fetch the drive error through special command 4. |
| `cd_mmode.c` | 2 | Set the drive media mode using the configured special command. |
| `cd_read.c` | 1 | Start an asynchronous read of sectors from firstSector into buffer using mode. |
| `cd_set_callback.c` | 4 | Replace the disc completion callback and save its global pointer. |
| `cd_set_power_handler.c` | 1 | Register handler and argument for console power events and return the previous handler. |
| `cd_shutdown_semaphores.c` | 1 | Signal the disc worker to exit, delete the command semaphores and unregister SIF command 0x80000012. |
| `cdvd.c` | 9 | Install the power event dispatcher for SIF command 0x80000012 while suppressing callbacks. |

## `src/mp_core/debug/`

| File | Functions | What it has |
|---|---:|---|
| `buffer_character.c` | 1 | Append character to the debug line. |
| `buffer_emit.c` | 7 | Append character through cursor and decrement remaining. |
| `console_open.c` | 1 | Open DECI2 protocol 0x210, initialize both packet buffers and create the input ring. |
| `serial_console.c` | 1 | Decode format and arguments for the debug console or a bounded buffer. |
| `serial_put_char.c` | 3 | Send character through the serial port, adding a carriage return before a newline. |
| `serial_write_byte.c` | 1 | Poll the serial transmitter until it has room. |

## `src/mp_core/deci2/`

| File | Functions | What it has |
|---|---:|---|
| `console.c` | 3 | Handle a DECI2 event for channel. |
| `console_ring_init.c` | 3 | Reset both cursors and the count of the shared console input ring. |
| `deci2.c` | 7 | Open a debug channel for protocol with callback and context. |

## `src/mp_core/dma/`

| File | Functions | What it has |
|---|---:|---|
| `dma.c` | 3 | Wait for the start bit in the channel control register to clear. |
| `get_channel.c` | 1 | Return the DMA register block for channel index or null for an index of ten or more. |
| `reset.c` | 4 | Reset the selected DMA channels and apply an empty environment. |

## `src/mp_core/dme/`

| File | Functions | What it has |
|---|---:|---|
| `advance_cycle_clock.c` | 1 | Accumulate the counter delta at 294912000 cycles per second. |
| `api.c` | 29 | Clear config and set version 1, port 3658 and an unset address. |
| `block_pool.c` | 18 | Free the packet pool's storage and clear its cursor if initialized. |
| `block_pool_create.c` | 1 | Allocate a packet pool of the requested size and install an empty block. |
| `clear_interfaces.c` | 1 | Clear all service interface pointers after shutdown. |
| `client_info.c` | 9 | Allocate and clear the 256 client slots, reset the session count and return the table. |
| `clock.c` | 15 | Write runtime milliseconds to out and return the timer status. |
| `collect_seed_words.c` | 1 | Combine seed and four hardware counters with the platform words and initialize the generator from the 64-word array. |
| `connection.c` | 86 | Empty startup hook called before installing allocator callbacks. |
| `dispatch.c` | 15 | Clear ownership and create a semaphore for lock. |
| `endpoint.c` | 29 | Install the endpoint operations used by peer services at network startup. |
| `get_peer_enabled.c` | 4 | Report through out whether connection has flag 8 and its peer slot is enabled. |
| `handlers.c` | 4 | Reset all fragment slots at startup. |
| `handshake.c` | 18 | Replace the first queued record if it is a handshake. |
| `keys.c` | 4 | Copy key into the slot selected by index or clear it for null. |
| `lan_query.c` | 2 | Read the LAN query in payload and send room details and optional application data as message 26. |
| `object.c` | 27 | Return the indexed stream slot, allocating the 2048-entry table on first use. |
| `object_at.c` | 2 | Return the record indexed by object ID or null outside the 4096-entry table. |
| `object_layout.c` | 7 | Clear the field list for the next object type. |
| `object_type.c` | 11 | Reset the pending field list before registering a network object type. |
| `pack_ipv4.c` | 2 | Return a packed IPv4 address from dotted text, first octet low. |
| `packet.c` | 16 | Clear and return the first inactive entry in the endpoint pool, or null when full. |
| `peer.c` | 13 | Send the given data, size and flags to one peer index or to all connected peers for target -1. |
| `peer_key_mode.c` | 2 | Check once for a session key in slot -1. |
| `peer_lookup.c` | 15 | Write the service index matching the key's address and port or -2 if absent. |
| `peer_on_disconnect.c` | 1 | Forward transport event 9 with the service, remote and reason to the peer departure handler. |
| `peer_stream.c` | 12 | Allocate a group for connectionId with capacity clients. |
| `peer_update.c` | 1 | Pump the service endpoint, deliver incoming messages, complete joins and send keep-alives. |
| `poll_peer_streams.c` | 1 | Save status for connection and poll its peer service. |
| `register_peer_services.c` | 17 | Publish both the high-level peer interface and its endpoint transport at network startup. |
| `ring.c` | 16 | Allocate capacity bytes for ring and retain scratch for compaction. |
| `select_peer_channel.c` | 4 | Select the key at index for connection. |
| `send_stream_close.c` | 1 | Send the low byte of streamId to target in message 5. |
| `server_messages.c` | 12 | Copy name into the connection's 16-byte name field. |
| `session.c` | 18 | Return the result of sending the changed fields of objectId with no extra flags or forced refresh. |
| `session_receive.c` | 11 | Return the first free run of count stream slots or -1 if the search fails. |
| `session_slot.c` | 6 | Return the current session connection slot or -1 if there is no active connection. |
| `stop_peer_stream.c` | 1 | Translate streamCode and stop that stream on connection. |
| `stream.c` | 2 | Write the writable bytes of streamId to out. |
| `stream_at.c` | 1 | Return the stream slot for this ID or null if its table cannot be allocated or the ID is out of range. |
| `translate_service_error.c` | 2 | Map a service code to the corresponding DME result. |
| `util.c` | 20 | Allocate size bytes into out using the installed hook or runtime heap. |

## `src/mp_core/font/`

| File | Functions | What it has |
|---|---:|---|
| `draw_glyph_quad.c` | 1 | Draw a textured rectangle at x and y with the given size, UV origin and span, colour and tex0. |
| `draw_glyph_quad_float.c` | 1 | Map the integer UV rectangle to a floating-point screen rectangle. |
| `draw_turned_glyph_quad.c` | 1 | Rotate a screen rectangle about its centre by angle. |
| `fonts.c` | 4 | Bind the font data and counted glyph table to slot. |
| `glyph_draw.c` | 3 | Emit a font quad from the UV rectangle at the given screen position and size. |
| `invalidate.c` | 1 | Backdate the upload stamp so the next text draw reloads both fonts. |
| `print.c` | 2 | Draw up to len bytes of str at x and y with independent scales, colour and alignment. |
| `select.c` | 1 | Select the font by index and point the renderer at its glyphs, kerning pairs and VRAM block tables. |
| `text_height.c` | 2 | Return the tallest scaled glyph extent in str, stopping at NUL or the byte limit len. |

## `src/mp_core/fx/`

| File | Functions | What it has |
|---|---:|---|
| `attached_particle.c` | 1 | Place the particle relative to a moby or joint, adjust its opacity for facing and apply spin and scale. |

## `src/mp_core/gfx/`

| File | Functions | What it has |
|---|---:|---|
| `advance_vram_cursor.c` | 3 | Round the cursor up to an 8 KiB page and advance it by bytes. |
| `apply_display_environment.c` | 1 | Install the active display environment directly during video or loading screen setup. |
| `apply_display_registers.c` | 1 | Program both GS display circuits from the saved video mode at the end of a loading frame. |
| `apply_draw_environment.c` | 5 | Submit the draw environment's nine quadwords. |
| `blend_four_samples.c` | 1 | Append four UV rectangles from source over one target rectangle. |
| `blur.c` | 5 | Prepare a 256-pixel copy of the frame and filter it twice. |
| `boot_texture.c` | 2 | Upload the image palette and pixels to the supplied VRAM byte addresses. |
| `box.c` | 1 | Draw a solid strip in colour between the top, bottom, left and right pixel edges. |
| `build_scaled_copy.c` | 1 | Prepare a sixteen-strip copy of the draw buffer. |
| `clear_effect_rectangle.c` | 1 | Append a solid RGBA rectangle between the given corners. |
| `configure_video_mode.c` | 1 | Reset the graphics system and select PAL, NTSC or progressive output. |
| `darken_picture.c` | 1 | Blend the supplied red, green, blue and alpha over the display. |
| `depth.c` | 2 | Append a rectangle over the depth buffer using the supplied scissor size, buffer width and corners. |
| `display_env.c` | 1 | Pack red, green and blue into the clear packet with a fixed alpha of 0x80. |
| `draw_callbacks.c` | 2 | Invoke the first list of view callbacks in order, passing each its saved argument. |
| `draw_env.c` | 1 | Append the GS setup and frame packets, both scissor rectangles and the current fog colour to the frame chain. |
| `effect_strips.c` | 1 | Append a full-screen composite from the source address and dimensions. |
| `emit_depth_rectangle.c` | 1 | Append a depth pass with the given screen bounds, stride and rectangle corners. |
| `emit_texture_copy.c` | 1 | Append a copy from the UV rectangle to the target XY rectangle. |
| `fade.c` | 1 | Darken the display over the requested number of frames. |
| `geometry_projection.c` | 1 | Convert three geometry distance thresholds to fixed point and build projection coefficients for the two intervals. |
| `glow.c` | 5 | Reserve VRAM for filtered scene copies. |
| `init_video_buffers.c` | 1 | Lay out frame, depth and texture storage for the video mode. |
| `kick_vif0_chain.c` | 1 | Wait for VIF0 DMA to idle, start the chain at the supplied address and wait for it to finish. |
| `link_texture_chain.c` | 1 | Patch DMA NEXT tags so the setup appended after the draw commands executes first, then skips over itself on the way out. |
| `pack_display_window.c` | 1 | Rebuild the GS DISPLAY register from the saved offsets, magnification and output dimensions. |
| `packet_buffers.c` | 6 | Append one packed A+D write to the command stream. |
| `picture_tex.c` | 2 | Reserve VRAM for an indexed picture, queue its palette and pixels if space remains, and return the packed TEX0 word. |
| `reset_view_state.c` | 1 | Clear the per-view counters and overrides, including the visibility fallback mode, before rendering a new scene. |
| `select_packet_buffer_size.c` | 1 | Choose the draw packet budget for the current level. |
| `set_packet_limits.c` | 3 | Round the active packet end down to an 8 KiB boundary and reserve space at the top for the secondary regions. |
| `shaded_box.c` | 2 | Emit four packed vertices in strip order 0, 2, 1, 3. |
| `submit_draw_packets.c` | 2 | Track peak packet usage, append an END tag and submit the active chain. |
| `tex0.c` | 4 | Return the GS texture word for an effect index. |
| `texture_chain.c` | 1 | Reserve a DMA link, reset texture allocation and clear cached effect bindings. |
| `texture_filter.c` | 5 | Append a scaled copy between the source and target buffers using their pixel dimensions. |
| `video_mode.c` | 1 | Configure draw and display buffers for the requested image and storage sizes, horizontal offset and vertical offset. |
| `viewport.c` | 2 | Derive the viewport edges from the display size. |

## `src/mp_core/gs/`

| File | Functions | What it has |
|---|---:|---|
| `check_rom_date.c` | 2 | Read the version string and test whether its trailing date is later than 20010608. |
| `depth_buffer_page.c` | 2 | Compute the first depth buffer page after the color buffers. |
| `graph.c` | 1 | Read the image described by packet into destination through VIF1. |
| `gs_exec_load_image.c` | 1 | Send the six quadword upload packet through GIF DMA, then start the pixels transfer. |
| `gs_put_disp_env.c` | 1 | Write the display environment to the GS. |
| `gs_put_draw_env.c` | 2 | Submit the draw environment at tag through GIF DMA. |
| `gs_reset_graph.c` | 2 | Reset the graphics system and set interlace, outputMode and frameMode for mode zero. |
| `gs_set_def_load_image.c` | 1 | Build an image upload packet for a rectangle at x and y of the given width and height, destination base, bufferWidth and format. |
| `gs_set_def_store_image.c` | 1 | Build a GS readback packet for the source base, bufferWidth and format. |
| `gs_sync_v_callback.c` | 1 | Replace the vertical blank callback on interrupt 2 or remove it for a null callback. |
| `path.c` | 2 | Empty entry before graphics path reset. |

## `src/mp_core/headset/`

| File | Functions | What it has |
|---|---:|---|
| `headset.c` | 18 | Open device with the stream formats in config. |

## `src/mp_core/hud/`

| File | Functions | What it has |
|---|---:|---|
| `find_hud_key.c` | 3 | Scan eight-byte records for key or the 0xFFFF terminator. |
| `hud.c` | 3 | Return TEX0 for a HUD frame index. |
| `hud_alloc.c` | 1 | Its callers (2865F8.c) also pass a flag, a source file name and a line, unused here. |
| `hud_frame_index.c` | 1 | Look up the frame of the animation selected by key. |
| `upload_hud_bank.c` | 2 | Resolve bank against base if needed. |

## `src/mp_core/input/`

| File | Functions | What it has |
|---|---:|---|
| `controller.c` | 1 | Decode length bytes of controller data for pad. |
| `init_controllers.c` | 2 | Open both controller ports and four slots per port. |
| `keyboard_is_modifier.c` | 5 | Return 1 if the key in event matches one of the eight modifier codes. |
| `keyboard_lookup_key.c` | 4 | Search the sorted table of entryCount keys. |
| `keyboard_open.c` | 4 | Open the assigned keyboard with this id and write its one-based port to out. |
| `multitap.c` | 3 | Discard the format string and optional arguments from the multitap RPC error paths. |
| `multitap_end.c` | 1 | Detach the shared multitap buffer when the game shuts down controller input. |
| `multitap_port.c` | 4 | Query the multitap status shared by all four slots on port. |
| `pad.c` | 23 | Bind both controller RPC services and pass mode to slot setup. |
| `poll_controller.c` | 2 | Advance setup for one pad, read and filter its report when ready and send the two motor settings. |
| `resume_polling.c` | 5 | Resume the input thread when the lobby begins keyboard polling. |
| `timer.c` | 2 | Install the interrupt handler for timer 0 and start counting for the default keyboard repeat clock. |
| `timer_milliseconds.c` | 1 | Return the default key repeat clock. |
| `usb_hid.c` | 16 | Reserve a keyboard slot for device and clear its key history and queue. |

## `src/mp_core/kernel/`

| File | Functions | What it has |
|---|---:|---|
| `alarm.c` | 3 | Schedule callback with argument after delay ticks. |
| `alarm_init.c` | 2 | Link all 64 alarm records into the free list and return zero. |
| `cache_range_align.c` | 1 | Round start and end down to 64 byte cache lines for the pad buffer cache operation. |
| `clock.c` | 10 | Convert the low byte of value to packed decimal. |
| `console_has_daylight_saving.c` | 1 | Return the hour adjustment flag for local time. |
| `console_info.c` | 3 | Read up to 14 bytes of version data on first use. |
| `console_io.c` | 13 | Forget the open debug console after IOP synchronization so the next read or write reopens it. |
| `display_mode.c` | 2 | Return the two display mode bits used by level 39 or the fallback mode on T versions. |
| `exec.c` | 2 | Copy whole words from source to destination for the execution support code. |
| `exec_copy_bytes.c` | 5 | Copy exactly bytes from source to destination for argument storage and return zero. |
| `interrupt.c` | 1 | Wait for requests in queue and wake a thread, rotate a ready queue or suspend a thread. |
| `iop_reset_events.c` | 4 | Clear the 32 built in reset event slots and detach any user table. |
| `osd_copy_words.c` | 3 | Copy the whole words of the console settings block from source to destination. |
| `runtime_init.c` | 5 | Create two initially available binary semaphores for the runtime. |
| `thread.c` | 2 | Create the worker semaphore and stack backed thread, start it with the empty queue and raise the caller's priority. |
| `timer.c` | 17 | Set the hardware counter used as the runtime clock to count. |
| `timer_copy_words.c` | 2 | Copy the whole words of the timer support block from source to destination. |
| `timer_ticks_from_time.c` | 1 | Return seconds plus microseconds in EE bus clock ticks at 147456000 ticks per second. |
| `tlb.c` | 1 | Select the translation table initializer for 32 MiB of memory or use the kernel initializer for other sizes. |

## `src/mp_core/level/`

| File | Functions | What it has |
|---|---:|---|
| `load_hud_resources.c` | 1 | Copy the HUD directory from the multiplayer archive and resolve its arrays. |
| `relocate.c` | 7 | Write GS texture state to packet from the descriptor, LOD bias, filter, wrap modes and texture index. |
| `relocate_level_resources.c` | 2 | Copy the data area from header and relocate its directory. |
| `unpack_hud_group.c` | 1 | Unpack group into the aligned destination if present. |

## `src/mp_core/libc/`

| File | Functions | What it has |
|---|---:|---|
| `abort.c` | 2 | abort: Raise signal 6 (SIGABRT) and terminate with status 1 if the handler returns. |
| `atexit.c` | 4 | atexit: Register handler for normal exit. |
| `bcopy.c` | 3 | bcopy: Pass destination before source to the overlapping copy helper. |
| `calloc_r.c` | 1 | Use context to allocate count elements of elementSize bytes. |
| `close_r.c` | 1 | Close descriptor and return the system result. |
| `context_slot.c` | 1 | Return the address of the active runtime pointer. |
| `copysignf_scalbnf.c` | 2 | copysignf: Return the magnitude of the first float with the sign bit of signSource. |
| `dtoa.c` | 4 | Format value into digits owned by context. |
| `exit.c` | 1 | exit: Run exit handlers in reverse registration order, clean up the streams and terminate with status. |
| `fclose.c` | 2 | fclose: Flush and close stream. |
| `fgets.c` | 1 | fgets: Read through a newline or up to size minus one bytes from stream. |
| `findfp.c` | 5 | Set up a standard stream with flags, descriptor and context. |
| `fiprintf.c` | 1 | fiprintf: Format the trailing arguments on stream with the integer formatter. |
| `fprintf.c` | 1 | fprintf: Write format and its trailing arguments to stream with floating point support. |
| `fread.c` | 1 | fread: Copy up to count elements of size bytes from stream into buffer. |
| `free.c` | 2 | Return memory to the heap for context. |
| `fseek.c` | 1 | fseek: Seek stream by displacement from the origin selected by whence. |
| `fstat_r.c` | 1 | Request status for descriptor. |
| `ftell.c` | 1 | ftell: Return the logical byte position in stream or -1 on failure. |
| `fwrite.c` | 1 | fwrite: Submit count elements of size bytes from data as one vector to stream. |
| `getenv.c` | 2 | getenv: Look up name in the current environment and return its value string or null. |
| `isinf.c` | 2 | isinf: Return one for either infinity and zero otherwise. |
| `kill_getpid.c` | 2 | Send signalNumber to process. |
| `localeconv.c` | 2 | Return the fixed locale record used by formatted output. |
| `lseek_makebuf.c` | 2 | Seek descriptor by offset relative to whence. |
| `mbtowc_memcmp.c` | 1 | Widen one input byte into optional output. |
| `memalign.c` | 1 | memalign: Allocate size bytes at the requested alignment under the heap lock. |
| `memalign_r.c` | 7 | Allocate bytes from heap with the requested alignment. |
| `mlock.c` | 2 | Take the heap semaphore unless this thread already owns it. |
| `mprec.c` | 16 | Return a cleared integer header with capacity for two to the power sizeClass words. |
| `mstats_printf.c` | 3 | mallinfo: Return a snapshot of the current heap's allocation and free space statistics. |
| `qsort.c` | 3 | Exchange bytes between left and right. |
| `read_r.c` | 2 | Read up to bytes from descriptor into buffer. |
| `realloc_r.c` | 1 | Resize memory in context, preserving its contents. |
| `refill.c` | 3 | Flush file if open for line buffered output before a blocking read. |
| `sbrk_r.c` | 1 | Move the program break by increment bytes. |
| `scalbn.c` | 1 | scalbn: Return value times two raised to power. |
| `signal_raise.c` | 3 | Allocate 32 signal handler slots in context on first use. |
| `snprintf_sscanf.c` | 4 | snprintf: Format the trailing arguments into destination. |
| `stdio_parse_mode.c` | 3 | Translate mode into descriptor flags at openFlags and return the stream flags. |
| `stdio_strchr.c` | 5 | Read up to bytes into buffer from the stream in cookie. |
| `stdio_write_vectors.c` | 2 | Write the request vectors to stream, reducing the remaining byte count after each transfer. |
| `strstr.c` | 1 | strstr: Return the first match of pattern in text or null. |
| `strtod_r.c` | 2 | Parse text into a double, storing the first unconsumed character through optional end. |
| `strtok.c` | 4 | strtok: Split text in place at delimiters. |
| `strtoul_r.c` | 2 | Read an unsigned long from text in base, detecting prefixes for base zero. |
| `ungetc.c` | 2 | Grow the pushback area of stream, moving pending bytes to the high end. |
| `vfiprintf.c` | 4 | Write the integer formatter's pending vectors to stream and reset batch. |
| `vfprintf.c` | 6 | Write pending vectors in batch to stream. |
| `vfscanf.c` | 2 | vfscanf: Match stream against formatString and store conversions through arguments. |
| `vsprintf_write.c` | 3 | vsprintf: Format arguments into destination with no practical size limit. |

## `src/mp_core/libgcc/`

| File | Functions | What it has |
|---|---:|---|
| `_divdi3.c` | 1 | __divdi3 |
| `_eh.c` | 22 | __default_terminate |
| `_fixdfdi.c` | 1 | Not described yet. |
| `_fixunsdfdi.c` | 1 | __fixunsdfdi |
| `_floatdidf.c` | 1 | __floatdidf |
| `_main.c` | 2 | __do_global_ctors |
| `_moddi3.c` | 1 | __moddi3 |
| `_muldi3.c` | 1 | __muldi3 |
| `_pure.c` | 1 | __pure_virtual |
| `_udivdi3.c` | 1 | __udivdi3 |
| `_umoddi3.c` | 1 | __umoddi3 |
| `dp-bit.c` | 14 | pack_d (__pack_d) |
| `fp-bit.c` | 5 | pack_d (__pack_f) |
| `frame.c` | 12 | decode_uleb128 |

## `src/mp_core/libm/`

| File | Functions | What it has |
|---|---:|---|
| `asinf_expf_logf.c` | 9 | asinf: Return the inverse sine of value in radians. |
| `asinf_wrapper.c` | 1 | Return the inverse sine of value in radians through the single precision implementation. |
| `cosine_floor_f.c` | 3 | cosf: Return the cosine of angle in radians. |
| `expf_wrapper.c` | 1 | Return the single precision exponential of value through the math library entry. |
| `fmod_pow_sqrt.c` | 3 | fmod: Return the signed remainder of dividend divided by divisor. |
| `fmod_wrapper.c` | 1 | Forward to the double remainder routine and return its result. |
| `log10f_wrapper.c` | 1 | Return the single precision base ten logarithm of value. |
| `logf_wrapper.c` | 1 | Return the natural logarithm of value through the single precision implementation. |
| `pow_wrapper.c` | 1 | Forward to the power routine. |
| `powf_wrapper.c` | 1 | Return base raised to power through the single precision implementation. |
| `sine_floor_f.c` | 3 | Return the sine polynomial for a reduced angle. |
| `sqrt_wrapper.c` | 1 | Forward to the square root routine. |
| `sqrtf_wrapper.c` | 1 | Return the single precision square root of value. |

## `src/mp_core/loading/`

| File | Functions | What it has |
|---|---:|---|
| `draw_match_loading_screen.c` | 1 | Set up the preview camera. |
| `match_screen.c` | 12 | Pulse the alpha of the centered loading message between 32 and 128. |
| `splash.c` | 2 | Run the opening fade, hold and closing delay. |
| `start_loading_splash.c` | 1 | Save the scene argument, choose a background texture and load the splash scene. |
| `weapon_enabled.c` | 1 | Read the selected weapon bit at settings offset 0x199. |
| `weapon_mask.c` | 1 | Map a weapon ID to its bit index in the room's weapon list. |

## `src/mp_core/math/`

| File | Functions | What it has |
|---|---:|---|
| `identity.c` | 2 | Write the three unit axes to matrix, leaving its translation row alone. |
| `misc.c` | 4 | Transform point into the indexed volume's local space and optionally store it in localOut. |
| `scale_matrix.c` | 2 | Write a matrix with scale on the xyz diagonal and one in the homogeneous component. |
| `vector.c` | 4 | Store src in out with xyz multiplied by scale. |

## `src/mp_core/mc/`

| File | Functions | What it has |
|---|---:|---|
| `mc.c` | 17 | Create the command lock and completion event, then bind to the memory card server. |

## `src/mp_core/medius/`

| File | Functions | What it has |
|---|---:|---|
| `clan.c` | 25 | Send the clan create in request (1/0x54, 0x4C bytes). |
| `config.c` | 1 | Copy the two 64-byte network strings to name and domain for DME setup. |
| `connection.c` | 9 | Install five notice handlers and register lobby messages. |
| `connection_event.c` | 5 | Save the connection from event, restore the channel filter on a successful reconnect and notify the registered listener. |
| `dispatch.c` | 267 | Pass reply for the server error notice (1/0x4A) to callback 0 with its saved context. |
| `format_message_id.c` | 3 | Write the session key and sequence into dst using the lobby format. |
| `register.c` | 1 | Register the 267 class 1 and class 4 handlers by wire type. |
| `send.c` | 54 | Send the presence update in request (1/0x49, 0x18 bytes). |
| `store_login_endpoint.c` | 11 | Cache the 24 bytes at data from a successful login for address discovery. |

## `src/mp_core/menu/`

| File | Functions | What it has |
|---|---:|---|
| `archive.c` | 2 | Advance the level 39 loader by one step. |
| `read_menu_archive.c` | 1 | Reserve a page-rounded buffer below high memory and read the menu archive after its 0x60-byte header. |

## `src/mp_core/moby/`

| File | Functions | What it has |
|---|---:|---|
| `animation_frames.c` | 3 | Play the moby's sound cues from the start of the chosen sequence through the requested frame. |
| `class.c` | 2 | Return 1 if the class ID occurs before the -1 sentinel in the registration table. |
| `joint_matrix.c` | 1 | Write a joint's world matrix to the output. |
| `moby_team.c` | 1 | Return the moby's fixed team or look up the moby and its parent among the players and team classes. |
| `pack_scaled_vector.c` | 1 | Write a vector and its scale as a single packed word. |
| `pick_reaction_sequence.c` | 1 | Choose a random sequence on the moby with the requested reaction type. |
| `reaction.c` | 2 | Set the output axis to the default vertical direction when the alternate basis is disabled. |
| `read_reaction_sequence.c` | 1 | Read the named sequence on a moby's model. |
| `state.c` | 4 | Select a sequence and starting frame on the moby without a blend. |
| `steer_reaction_direction.c` | 1 | Search ahead of the moby using the given radius and angle limit. |
| `transform_moby_direction.c` | 2 | Transform the input direction into the output vector. |

## `src/mp_core/movie/`

| File | Functions | What it has |
|---|---:|---|
| `movie.c` | 2 | Silence the scene and save the music track for later. |
| `select_movie.c` | 1 | Mark a movie ID seen and prepare its disc record for the current language. |

## `src/mp_core/mp/`

| File | Functions | What it has |
|---|---:|---|
| `directory.c` | 4 | Copy length bytes from source to destination for the disc directory cache. |
| `event_ring.c` | 2 | Walk the ring from the read cursor to the write cursor and set the corresponding bits for nonnegative entries. |
| `exit.c` | 1 | Forward status to the program termination routine. |
| `first_level.c` | 1 | Set the return and save flags and request a change to level 1. |
| `front_end.c` | 5 | Append a three-quadword DIRECT transfer to the frame chain. |
| `init.c` | 2 | Start video, disc, IOP and frame services. |
| `init_memory_slots.c` | 2 | Clear the slot map and partition memory into two packet buffers, a one MiB workspace and high memory reservations. |
| `iop_services.c` | 1 | Transfer pixels to a GS block using format and log2 dimensions. |
| `level_request.c` | 2 | Save the current level and request the destination. |
| `mode.c` | 3 | Issue the processor synchronization barrier before continuing execution. |
| `request_mode.c` | 2 | Queue mode, its two entry arguments and an optional completion byte. |
| `startup.c` | 4 | Copy consecutive records with the same entry point to their destinations. |
| `strings.c` | 2 | Return the first directory index matching key, or -1 when the language table has no such entry. |
| `sync_iop_services.c` | 2 | Issue RPC operations 7 and 6 in sequence during startup. |
| `system.c` | 3 | Store value for the menu transition. |
| `use_zero_far_value.c` | 1 | Return the cached choice of zero as the far attenuation value. |

## `src/mp_core/mpeg/`

| File | Functions | What it has |
|---|---:|---|
| `arena.c` | 6 | Set the arena base and byte size and start both allocation cursors at the base. |
| `convert_large_picture.c` | 2 | Convert macroblocks to destination in chunks of up to 1023. |
| `decode_picture_data.c` | 1 | Decode the selected frame or field on decoder. |
| `decode_rgb.c` | 1 | Select the uncached destination and capacity in macroblocks, enable color conversion and decode the next picture on handle. |
| `decoder.c` | 7 | Discard decoder lookahead, stop both IPU channels and the scratchpad input channel, and reset the IPU. |
| `headers.c` | 9 | Walk the decoder's extension and user data sections. |
| `init_block_buffers.c` | 2 | Set up alternating decoder blocks and prediction storage in scratchpad or uncached memory according to buffer mode. |
| `ipu.c` | 3 | Stop both IPU DMA channels, clear their counts and reset the IPU after a decode failure. |
| `libmpeg.c` | 1 | Read the decoder's picture size, bit rate and buffer limits. |
| `macroblock.c` | 24 | Combine the motion vector and coded delta to produce opposite-field predictions. |
| `output.c` | 9 | Copy picture columns through scratchpad to the decoder output. |
| `process_picture.c` | 2 | Select frame or paired field decoding on handle. |
| `read_coding_extension.c` | 3 | Read motion ranges and field order for the decoder. |
| `read_group_header.c` | 6 | Advance the decoder's picture number base for a new group. |
| `report_error.c` | 9 | Send message through decoder callback zero or print it by default. |
| `reset_decoder.c` | 6 | Reset playback counters and the IPU for a new stream on handle. |
| `start_ipu_output.c` | 3 | Start DMA from the IPU to destination for bytes divided by 16 quadwords. |
| `system_stream.c` | 5 | Skip the fixed 96 bits and each 24-bit stream entry in bs. |

## `src/mp_core/net/`

| File | Functions | What it has |
|---|---:|---|
| `channels.c` | 16 | Stamp the last message time for a valid client slot. |
| `clan_stats.c` | 2 | Send the session key and 256 bytes of stats for clan. |
| `client_event.c` | 3 | Apply a DME join or leave from payload. |
| `dme_heap.c` | 2 | Account for size against the 0xC4000-byte heap budget, asserting on excess. |
| `dme_start.c` | 4 | Initialize transport and stream services, install the allocator hooks and configure the server and receive callback. |
| `events.c` | 70 | Copy message and up to 1024 payload bytes to the network state for later processing. |
| `finish_join.c` | 1 | Record the local client and determine who hosts this session. |
| `game_settings.c` | 10 | Look up the new settings object by id. |
| `interface.c` | 4 | List interfaces through client and packet and set interfaceId to the first with flag 2. |
| `join.c` | 2 | Open an eight-client DME connection to target and poll for completion. |
| `ladder.c` | 8 | Submit 100 ladder values in stats for account. |
| `ladder_reply.c` | 1 | Complete the read by copying all 100 values from response to the saved destination and recording the reply status. context is unused. |
| `leave.c` | 2 | Check the join result in status. |
| `load_adaptor.c` | 1 | Retry loading DEV9, then look up the adaptor module. |
| `load_iop_module.c` | 2 | Transfer size bytes from source to the IOP destination and start the module with args of length argSize. |
| `modules.c` | 1 | Load the network and input modules from package using scratch as the IOP destination. |
| `netcnf.c` | 12 | Find the network configuration module and bind its RPC service. |
| `objects.c` | 1 | Register the replicated player and game settings fields, their lifecycle callbacks and the four room message handlers. |
| `options.c` | 2 | Copy the 22 default option bytes to the active game settings before editing a room. |
| `player_data.c` | 1 | Create data for slot with position, rotation, spawn kind, health, team and the word at player offset 0x478. |
| `player_state.c` | 2 | Insert the snapshot in payload into the 16-entry queue for player. |
| `pop_endpoint.c` | 1 | Pop a queued endpoint from context if present. |
| `power.c` | 6 | Record the main thread and start a priority 1 worker with an 8 KiB stack. |
| `power_off_thread.c` | 2 | Wait for a power request and suspend the main thread. |
| `prepare_world_report.c` | 2 | Initialize a one-player world report for name and copy the eight lobby options in wire order. |
| `queue_socket_create.c` | 1 | Allocate a socket ID, queue params on the network ring and link the node returned in out. |
| `queue_socket_open.c` | 4 | Queue command 2 with the socket ID from result. |
| `reply.c` | 6 | Drain both rings before and after client shutdown command 0x38 using packet. |
| `report.c` | 6 | Save the latest Medius submission or update status for the polling loops. |
| `reservation.c` | 8 | Install the menu callback that looks up an account's slot reservation. |
| `ring.c` | 3 | Submit pending ring data and its new tail to the IOP using one of five DMA slots. |
| `ring_alloc.c` | 4 | Allocate size bytes through the runtime allocator into out. |
| `ring_create.c` | 3 | Allocate a ring and aligned storage using config, reset both shared cursors and set out. |
| `ring_destroy.c` | 3 | Delete the semaphore and release storage and handle. |
| `ring_pump.c` | 2 | Flush sends and drain incoming records by command. |
| `room_callbacks.c` | 4 | As host, use the word in payload to set or clear the talking bit for a known client. |
| `rpc.c` | 13 | Round sendSize and recvSize up to 64 bytes. |
| `rpc_bind.c` | 1 | Bind channel to network service 0x80001201 with size, bufferSize and options. |
| `rpc_unbind.c` | 5 | Poll func_00192960 on channel until it reports 1. |
| `select_interface_address.c` | 1 | Use client and packet to resolve address and ids for count slots. |
| `send_world_report.c` | 1 | If world reporting is active, refresh the game report and record time in milliseconds. |
| `session.c` | 3 | Initialize voice, clear the eight slot requests and start DME. |
| `set_player_attach.c` | 5 | Set the callback used to attach a network player to the level. |
| `slots.c` | 2 | Clear the local settings copy, player data pointers, report timers and stall count. |
| `socket.c` | 7 | Queue size bytes of data for context as command 9 with offset set to zero. |
| `status.c` | 8 | Install the lobby's localized tables for errors, details and interface states. |
| `update.c` | 2 | Process one network frame. |
| `voice.c` | 21 | Return the next block for six mixed frames and advance the producer in the 16-block ring. |
| `world.c` | 2 | Store worldId for game reports. |
| `world_state.c` | 22 | Clear world state and the four names, set minPlayers, maxPlayers and option, and use -1 for unset IDs. |
| `world_status.c` | 2 | Save status for the next game report. |

## `src/mp_core/peer/`

| File | Functions | What it has |
|---|---:|---|
| `allocate_member.c` | 8 | Allocate a self-linked member for context and return it or null. |
| `allocate_member_link.c` | 2 | Return a new circular link for owner with four empty exclusions, or null. |
| `api.c` | 18 | Allocate the peer returned in out and initialize its transport from params. |
| `channel.c` | 10 | Return the current channel of peer if active or ready to carry audio, otherwise null. |
| `codec.c` | 14 | Send id the current channel of peer as a two-byte discovery message. |
| `deliver_image.c` | 2 | Pass size and data to the image callback for handle if enabled. |
| `dme_enable_peer_slot.c` | 2 | Enable the slot for handle and send configuration to all active recipients still waiting. |
| `media_pool.c` | 31 | Return the media resource pool held by state. |
| `member.c` | 7 | Link node to room. |
| `member_register.c` | 8 | Copy the local record of peer to out if index names a known member. |
| `pool.c` | 11 | Remove id from chain, repair its head and decrement the count. |
| `queue_audio.c` | 1 | Store size bytes of data with sequence and codecType in ring. |
| `read_audio.c` | 1 | Copy whole packets from source into buffer up to capacity. |
| `read_counter.c` | 7 | Read the processor count and synchronize before returning the sample. |
| `receive.c` | 3 | Relay the size-byte packet from peer to eligible room members. |
| `request_image.c` | 1 | Pass three image planes to the query callback for handle when enabled. |
| `ring.c` | 5 | Allocate 64 image fragment slots and clear their sequence and size words. |
| `room.c` | 18 | Return a 15-bit draw for choosing a member to replace in a full room. |
| `room_audio.c` | 7 | Recompute audio availability in state. |
| `state.c` | 10 | Save the starting tick for one media operation. |
| `stream_api.c` | 1 | Publish the peer connection, polling, channel and client callbacks in the DME stream API table at D_001A1B68. |
| `stream_type.c` | 9 | Return the transport type for local stream code 0 through 4, or 0 for an unknown code. |
| `unlink_member.c` | 5 | Remove and free id in the member ring, advancing head if necessary. |

## `src/mp_core/rt/`

| File | Functions | What it has |
|---|---:|---|
| `add_block.c` | 1 | Add src to dst in the integer workspace and copy the low 64 bytes back to dst. |
| `bignum.c` | 12 | Retain only the bits of words below bit and clear higher words. |
| `blocks.c` | 1 | Copy both default 64-byte blocks from the key store into first and second. |
| `client.c` | 2 | Install the client library entry points at network startup. |
| `close_platform_socket.c` | 1 | Queue a close for a nonnegative platform handle while the network is running. |
| `connection.c` | 16 | Allocate the connection from the supplied parameters, copy callbacks and payload, open the selected sockets and write its ID. |
| `dns.c` | 11 | Start a single asynchronous lookup using the requested name, server and callback. |
| `frame.c` | 27 | Stage the typed payload and size for the peer and destination. |
| `hash.c` | 6 | Set out to one if the mode marker's high byte is 0x23 or zero otherwise. |
| `integer_init.c` | 8 | Clear a 32-word integer and put value in its low word. |
| `iop_status.c` | 10 | Install the empty handler func_0016A480 first for each INTC cause from 0 through 10. |
| `keys.c` | 32 | Return 1 for a null key or 64 zero bytes, otherwise zero. |
| `message_api.c` | 34 | Fill the message client table for server connections, address queries and RT message delivery. |
| `network.c` | 5 | Clear the address record and store the IPv4 address with the high byte first. |
| `open_platform_socket.c` | 1 | Create a platform handle for the address, port and mode settings. |
| `platform_socket.c` | 16 | Queue up to size bytes from the buffer on the stream handle. |
| `sample_traffic_counter.c` | 1 | Convert the counter total to a rate per second over the elapsed milliseconds. |
| `send_public_key.c` | 4 | Queue the 64-byte public key from slot zero on this session as RT type 18. |
| `send_udp_hello.c` | 1 | Check that the UDP channel belongs to this connection, queue its type 22 hello and restart the retry timer. |
| `socket.c` | 22 | Register the platform socket services and return their operation table. |
| `traffic.c` | 3 | Clear packet and byte rates and peaks in both directions. |

## `src/mp_core/sif/`

| File | Functions | What it has |
|---|---:|---|
| `command.c` | 3 | Send packetSize bytes for command, optionally preceded by bytes from source to destination. |
| `exit_commands.c` | 3 | Mask DMA channel 5, remove the receive handler and allow command initialization to run again. |
| `iop_free_wrapper.c` | 1 | Forward to the IOP free routine. |
| `iop_heap.c` | 4 | Bind IOP heap service 0x80000003, retrying until the server appears. |
| `iop_heap_rpc.c` | 2 | Request heap statistic 6 after query 7 during startup. |
| `iop_reboot.c` | 4 | Stop SIF DMA, build reset command 0x80000003 with arguments and mode and submit it to the IOP. |
| `module_load_buffer.c` | 1 | Forward to the module buffer loader. |
| `module_load_path.c` | 2 | Request loader command for path and up to 252 bytes of arguments from length. |
| `module_loader.c` | 8 | Bind loader service 0x80000006 if needed and fetch its four byte tag with operation 255. |
| `ring_rpc.c` | 9 | Set up the uncached packet pool once. |
| `rpc.c` | 17 | Reserve a free packet in pool with interrupts disabled. |
| `set_register_command.c` | 5 | Apply the register index and value from a system command packet to the software register table in state. |

## `src/mp_core/sky/`

| File | Functions | What it has |
|---|---:|---|
| `begin_sky_chain.c` | 1 | Reserve a DMA link for the sky uploads and clear each cached sky texture word for this pass. |
| `draw_sky_layers.c` | 1 | Advance and draw every sky layer in order. |
| `finish_sky_chain.c` | 2 | Patch the reserved links to run texture setup before sky drawing and restore the texture cursor for the scene. |
| `rotate_sky_layer.c` | 1 | Advance the indexed sky layer by ticks and build its rotation from the three fixed-point angles. |
| `sky.c` | 2 | Cull the supplied sky layer's batches and transform visible vertices in scratchpad. |

## `src/mp_core/sound/`

| File | Functions | What it has |
|---|---:|---|
| `after_pump_stub.c` | 4 | Empty hook called after the sound pump in the music and effect update loops. |
| `attenuate_sound.c` | 2 | Return the sound volume at distance, clamped at the near and far limits. |
| `bank.c` | 6 | Request a bank from address in EE memory with command 0x57. |
| `command.c` | 2 | Send command with length bytes of data after pending work completes. |
| `commit_command.c` | 1 | Increment the count in the active batch after writing a command. |
| `disc.c` | 4 | Check the current disc read. |
| `init.c` | 1 | Set up two command buffers and their callback and result arrays. |
| `load_bank_async.c` | 1 | Request a bank at source with count through command 3. |
| `play_vag_parts.c` | 1 | Queue a two-part stream with first and second sources, packed offsets and playback settings. |
| `pump.c` | 1 | Dispatch completed sound replies, flush queued commands when allowed and poll a pending disc request. |
| `reply_ready.c` | 2 | Return 1 if idle or if the server finished and wrote both reply markers. |
| `reset_sound_properties.c` | 1 | Initialize twelve auxiliary sound records. |
| `reset_sounds.c` | 2 | Request a stop and wait up to 180 polls. |
| `reverb_movie.c` | 11 | Queue command 0x50 with core, effect type, depth and two effect parameters. |
| `slots.c` | 7 | Snapshot the old channel volumes, derive six new levels from the sound settings and flag each channel that changed. |
| `submit_batch.c` | 1 | Send the populated buffer to the sound server and switch to the other buffer for new commands. |
| `vag.c` | 7 | Pause stream handle with command 0x2D. |
| `voice.c` | 10 | Assign voices first through last to group with command 0x4E. |

## `src/mp_core/storage/`

| File | Functions | What it has |
|---|---:|---|
| `fio.c` | 6 | Open path on the IOP with flags and the trailing mode argument. |
| `fio_support.c` | 12 | Create binary semaphores for descriptor allocation and asynchronous completion tracking on first use. |

## `src/mp_core/stream/`

| File | Functions | What it has |
|---|---:|---|
| `banks.c` | 8 | Request four 0x8000-byte stream buffers during audio setup. |
| `disc_read.c` | 6 | Store handle in the channel at context. |
| `disc_read_callback.c` | 2 | Handle event 1 from the disc service. |
| `music.c` | 12 | Translate track into primary and optional secondary disc sectors. |
| `object_stream_callback.c` | 2 | Install handle in the channel at context and its sound slot. |
| `poll_disc_read.c` | 1 | Pump the stream and disc services once or until idle when wait is set. |
| `start_disc_read.c` | 3 | Request sectors into destination starting at sector. |

## `src/mp_core/transition/`

| File | Functions | What it has |
|---|---:|---|
| `bind_front_end_rpc.c` | 1 | Bind IOP service 0x11, retrying until its server pointer is ready. |
| `buffer_ready.c` | 1 | Return 1 when the first load buffer is set and the menu loader has reached state 2 or later. |
| `control.c` | 3 | Choose the scene and callbacks for the current level pair. |
| `draw_fade.c` | 6 | Cover the transition with black. |
| `draw_frame.c` | 1 | Set up the view, call the current transition's draw hook and apply the fade before queuing the display copy. |
| `queue_transition_movie.c` | 6 | Match source and destination levels, allowing -1 as a wildcard. |
| `reset_dma_allocations.c` | 5 | Reset the transfer arena cursor and clear the addresses and sizes of its 64 allocation records. |
| `run_level_transition.c` | 1 | Try the animated transition first. |
| `scene.c` | 1 | Load the selected scene into the menu arena. |
| `update_transition_fade.c` | 2 | Compute black opacity for the given frame of a sequence. |

## `src/mp_core/ui/`

| File | Functions | What it has |
|---|---:|---|
| `draw_text_box.c` | 7 | Draw up to length bytes of text in colour inside the rectangle at x and y using font 1. |
| `text_box.c` | 2 | Store the four bounds, anchor position, line height and flags in box. |
| `widget.c` | 7 | Return 1 if the widget's flag word at offset 0xC contains any requested mask bit. |

## `src/mp_core/upnp/`

| File | Functions | What it has |
|---|---:|---|
| `action_text.c` | 6 | Append the open element name and length bytes of text to the parser's SOAP field list. |
| `advance.c` | 9 | Start the next session operation. |
| `control.c` | 15 | Allocate a discovery session and transfer block for socket and port. |
| `discovery.c` | 13 | Check the session's SSDP reply against the requested service. |
| `parser.c` | 9 | Set the XML memory budget in bytes on record. |
| `service_text.c` | 7 | Validate version fields and record action names from length bytes of text under the current parser element. |
| `update.c` | 1 | Poll the session's pending operation or deliver cached discovery results. |
| `url.c` | 9 | tolower: Return the lowercase ASCII equivalent of ch or the original byte outside A through Z. |

## `src/mp_core/voice/`

| File | Functions | What it has |
|---|---:|---|
| `activity.c` | 14 | Update activity from energy and confidence. |
| `analysis.c` | 6 | Release the encoder and analysis buffers referenced by out. |
| `analyze_frame.c` | 2 | Analyze 160 input samples into frame using encoder history and update speech activity. |
| `create_filter.c` | 2 | Allocate a filter with factor and zero memory in out. |
| `create_synths.c` | 1 | Allocate three synthesizers in outA, outB and outC with one shared workspace. |
| `decode_three_frames.c` | 1 | Unpack 17 codes for each of three decoders. |
| `decoder.c` | 6 | Fill info for the 3200 bit/s mono codec. |
| `decoder_queue.c` | 3 | Return the first decoder with no queued packets or remaining hold time. |
| `dma_to_scratch.c` | 3 | Start a scratchpad DMA from source to address using the whole quadwords in size. |
| `encoder.c` | 3 | Validate encoder handle and buffer cursors, analyze a frame and pack its codes. |
| `fft.c` | 21 | Split count alternating samples into real and imag. |
| `levels.c` | 2 | Shape the 64 bins in out using the reflection coefficients and gain. |
| `lpc.c` | 22 | Apply a Hamming window to samples with normalization two over length. |
| `memory.c` | 6 | In mode 4, upload the first VU program and stage its scratchpad tables. |
| `network.c` | 9 | Empty completion hook paired with the voice program reset before a DME poll. |
| `pack_frame.c` | 1 | Pack 17 codes including mode into size bytes at the circular position and bit cursors. |
| `period_tracking.c` | 16 | Search near period twice using count weights and distances. |
| `pitch.c` | 14 | Test positions from start to end by step. |
| `quantize_gain.c` | 4 | Return the index of the nearest of 64 gain levels to value. |
| `quantize_pair.c` | 9 | Choose the closest reconstruction of point from the two codebooks. |
| `rank_periods.c` | 8 | Score pitch periods from count energy bins and peakCount indices. |
| `release_synths.c` | 2 | Release synthesis resources for the three slots and return 0. |
| `spectrum.c` | 5 | Keep peaks among count energy bins above both the prediction floor and a fraction of peak. |
| `synthesis.c` | 18 | Reconstruct 65 levels and phases in work from gain and the angles in src. |
| `write_bits.c` | 1 | Pack count low bits of value into writer, continuing at the start when the byte cursor wraps. |

## `src/mp_core/vu0/`

| File | Functions | What it has |
|---|---:|---|
| `vu0.c` | 3 | Use VU0 to divide the source XYZ vector by its length. |

## `src/mp_core/xml/`

| File | Functions | What it has |
|---|---:|---|
| `parse.c` | 13 | Reserve size cleared bytes in out against heap capacity and track the block in one of 4096 slots. |
| `session.c` | 8 | Create a session in out for encoding zero and check that capacity bytes can be allocated. |
