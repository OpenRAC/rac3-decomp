# Code index: core

Every file with functions of this system, with one line about the main function of each. How the system works is in
[system.md](../system.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/boot_elf/core/cdvd/`

| File | Functions | What it has |
|---|---:|---|
| `cd_create_semaphores.c` | 1 | Creates the four disc library semaphores unless the first three already exist, and clears the busy flag. |
| `cd_install_poweroff_handler.c` | 3 | Installs the handler for SIF command 0x80000012 with interrupts disabled, flagging the installation while it runs. |
| `cd_ncmd_callback.c` | 2 | Completion handler for a disc command: records the command number from the reply, releases the command semaphore and, if a callback thread and callback exist, wakes the thread. |
| `cd_read_callback.c` | 1 | Completion handler for a disc read: copies up to two short byte runs from the reply to their destinations, through both the cached and uncached addresses, then finishes the command. |
| `cd_scmd_sync.c` | 2 | Waits for or polls the disc S command RPC. |
| `cdvd_exit.c` | 2 | Shuts the disc library down: tells the callback thread to stop, deletes the four semaphores and removes the SIF command handler 0x80000012. |
| `sce_cd_disk_ready.c` | 2 | Asks the CD/DVD drive whether it is ready, over remote procedure call 0x8000059A, binding it on first use. |
| `sce_cd_get_error.c` | 3 | Returns the CD/DVD drive's last error code, or -1 if the request could not be sent. |
| `sce_cd_init.c` | 1 | Initializes the disc library, or shuts it down when mode is 5: binds the init server, sends mode and, except on shutdown, creates the semaphores and installs the poweroff handler. |
| `sce_cd_read.c` | 1 | Starts reading sectors from the disc, beginning at sector lsn, into buf. mode holds the retry count, spindle control and data pattern; the pattern sets the sector size (2048, 2328 or 2340 bytes). |
| `sce_cd_sync_s.c` | 1 | Waits for or polls the current disc command. |

## `src/boot_elf/core/gs/`

| File | Functions | What it has |
|---|---:|---|
| `reset_vif1_gif.c` | 1 | Busy-waits until the graphics paths are idle: the VIF1 and GIF DMA channels, VIF1, VU1 and the GIF. |
| `sce_gs_def_disp_env.c` | 1 | Fills disp with the default display registers for a w by h frame buffer of pixel format psm, shifted by dx and dy, according to the current video mode (2 is NTSC, 3 is PAL, 0x50 is 480p). |
| `sce_gs_exec_load_image.c` | 3 | Uploads an image to GS memory: sends the 6-quadword setup packet over DMA channel 2, then the pixel data, whose size comes from the packet. |
| `sce_gs_get_gparam.c` | 1 | Returns the address of the stored graphics settings (interlace, output mode, field/frame mode, GS revision and VSync callback). |
| `sce_gs_put_disp_env.c` | 5 | Writes a display environment to the GS display registers. |
| `sce_gs_reset_graph.c` | 2 | Reads the console's real-time clock into clock (8 bytes). |
| `sce_gs_set_def_load_image.c` | 2 | Builds the GIF packet that uploads a w by h image to GS memory at buffer dbp, position (x, y). |

## `src/boot_elf/core/kernel/`

| File | Functions | What it has |
|---|---:|---|
| `alarm_kcopy_words.c` | 1 | Copies n bytes from s to d a word at a time and returns 0. |
| `alloc_counter.c` | 4 | Allocates a timer counter with interrupts disabled. |
| `arena_init.c` | 6 | Sets up a bump allocator over `size` bytes at `base`: stores both, and puts the next free address and the saved mark at the base. |
| `check_model_version.c` | 1 | Reads the version string from a file (probably the console's ROM version) and returns 1 if the date near its end is later than 20010608, 0 if not, or -1 if the file cannot be opened. |
| `copy_exec_args_to_kernel.c` | 1 | Copies the program name and up to 15 arguments into the kernel argument area at `tlb_syscall3_entry`: a table of string pointers, then the strings from offset 0x40. |
| `cpr8.c` | 1 | Copies a decoded picture from the work buffer to the output buffer one macroblock column at a time, going through the scratchpad by DMA so the columns can be laid out at the output's height. |
| `create_system_semaphores.c` | 3 | Creates two semaphores, each with a count and maximum of 1, and stores their ids in `malloc_lock_semaphore` and `second_library_lock_semaphore`. |
| `dcache_writeback_aligned_range.c` | 1 | Writes back the data cache for the address range start to end, rounding both down to 64-byte lines. |
| `debug_print_stub.c` | 3 | Does nothing. |
| `deci2_putchar.c` | 1 | Adds a character to a line buffer and prints the buffer when a newline arrives or it is nearly full. |
| `deci2_putchar_output.c` | 3 | Character output callback for the formatter: sends c through `deci2Putchar` (the DECI2 putchar) unless it is 0. |
| `decode_bcd_time_fields.c` | 3 | Converts the second, minute, hour, day, month and year of a real-time clock reading from binary-coded decimal to binary, in place. |
| `dma_wait_channel.c` | 3 | Waits for a DMA channel to finish, given its control register. |
| `do_csc2.c` | 4 | Color-converts `mb_count` macroblocks with the IPU into the buffer at `out_addr`, in runs of 1023 macroblocks driven by the output DMA's interrupt handler, and runs callback 4 while it waits. |
| `dual_prime_vector.c` | 1 | Derives the two dual-prime motion vectors in dmv from the decoded vector (mvx, mvy) and the small offsets in dmvector (MPEG-2 video). |
| `exec_ps2_kcopy_words.c` | 1 | Copies n bytes from src to dst a word at a time, ignoring any remainder below 4 bytes. |
| `fs_call_sema_init.c` | 1 | Creates the file I/O semaphore (initial and maximum count 1) on first use and stores its id in `fs_call_sema`; does nothing once the id is no longer -1. |
| `fs_call_sema_wait.c` | 4 | Takes the file I/O semaphore, creating it first if needed. |
| `fs_init_semaphores.c` | 1 | Creates the two file I/O locks, semaphores with one token each, the first time it is called. |
| `fs_new_iob.c` | 1 | Takes the file table lock, claims the first unused entry of the 32 and returns it, or 0 if all are in use. |
| `fs_receive_handler.c` | 1 | Command handler for file I/O replies from the other processor. |
| `get_all_refs.c` | 1 | libmpeg form_predictions (MSSG recon.c shape); 2.9-ee-991111 |
| `group_of_pictures_header.c` | 5 | Parses a group-of-pictures header: skips the time code, keeps the closed-GOP and broken-link flags and sets the frame number the new group counts from. |
| `i_alloc_counter.c` | 1 | Takes a counter from the free list and returns its handle, which encodes the counter's address and a serial number. |
| `i_set_alarm.c` | 4 | Sets an alarm that calls a handler with its argument after the given time, for callers that already have interrupts disabled. |
| `init_alarm.c` | 1 | Installs the alarm system calls: copies their code into kernel memory and registers the handlers listed in `alarm_syscall_patches`. |
| `init_alarm_pool.c` | 3 | Builds the free list of 64 alarm records. |
| `init_callback_tables.c` | 2 | Clears the registered callback tables: forgets the extra table and its size and zeroes the built-in 32 entries. |
| `init_exec_ps2.c` | 1 | On kernels that need it, installs the patched system calls: copies 0x7A8 bytes of code to 0x80074000, flushes the caches and registers the handlers listed in `exec_ps2_syscall_patches`. |
| `init_system_call_table_address.c` | 1 | Finds the address of the kernel's system call table and stores it in `syscall_table_address`. |
| `init_system_libraries.c` | 1 | Initializes the kernel-side libraries in order: semaphores, system call table address, alarms, the timer system, threads, the ExecPS2 patch, the TLB calls and the callback table. |
| `init_timer_system.c` | 1 | Initializes the timer system: builds the free list of 128 counters and the alarm list, hooks the timer 2 interrupt and starts timer 2 with mode as its clock setting. |
| `init_tlb.c` | 1 | Sets up the TLB: uses the game's own 32 MB mapping when the machine reports 32 MB of memory, and the kernel's routine otherwise. |
| `init_tlb_functions.c` | 1 | Installs the TLB system calls: registers a copy call, copies 0x330 bytes of code to 0x80075000 in kernel memory, flushes the caches, registers the handlers listed in `tlb_syscall_table` and keeps the entry address of system call 3 in `tlb_syscall3_entry`. |
| `insert_timer_alarm.c` | 1 | Inserts a counter into the active alarm list, which is kept in order of deadline. |
| `kprintf_format.c` | 1 | Small printf formatter that sends characters to a callback. |
| `kprintf_string_putc.c` | 1 | Character callback that writes into a bounded string. |
| `ksnprintf.c` | 3 | Formats the trailing arguments according to the format in a2 into the buffer at a0, of size a1, and returns the formatter's count. |
| `lf_version_mismatch.c` | 1 | Compares the file server's 4-byte version with the two expected versions (`iop_library_version` and `iop_library_version_alt`). |
| `libc_glue_tty_reset.c` | 11 | Clears the flag that records that the debug console has been initialized, so the next read or write initializes it again. |
| `load_exec_ps2.c` | 2 | Loads and runs another program with the given arguments: copies them into kernel memory, resets the TLB and makes the load-and-execute system call. |
| `motion_comp0.c` | 1 | Prepares reconstruction of one macroblock: records where it goes in the current picture and, unless it is intra, queues its predictions and starts fetching the reference data. |
| `mtap_port_open.c` | 4 | Opens a multitap port through the IOP module. |
| `parse_bin.c` | 5 | Copies the sections of a loaded program image to their destination addresses and returns its entry point. |
| `patch_is_needed.c` | 1 | Returns whether the kernel needs patching: writes 1 into bits 13 to 15 of the system configuration word, reads it back and restores the original. |
| `remove_timer_alarm.c` | 1 | Unlinks a counter from the active alarm list and returns the one that followed it. |
| `reset_tlb.c` | 1 | Resets the TLB mapping. |
| `sce_deci2_open.c` | 10 | Passes its fourth argument to `interrupt_signal_sema_syscall`, synchronizes, enables interrupts and returns 0; the other arguments are unused. |
| `sce_dma_get_chan.c` | 1 | Returns the register base of DMA channel i, or 0 if i is not below 10. |
| `sce_dma_reset.c` | 2 | Resets the DMA controller: clears the registers of each channel in use and applies an all-zero environment, then enables DMA again if mode is 1. |
| `sce_dma_send.c` | 2 | Starts a source chain transfer on a DMA channel from the tag at tag_addr, after waiting for the channel to be idle. |
| `sce_fs_reset.c` | 1 | Marks the file system as not bound and clears the stored file server version, so the next file call initializes again. |
| `sce_lf_reset.c` | 1 | Marks the IOP module loader as not bound and clears its stored version, so the next module load binds again. |
| `sce_open.c` | 2 | Opens the file name on the IOP file server, initializing file I/O if needed; a third argument gives the mode. |
| `sce_read.c` | 2 | Reads up to size bytes from descriptor fd into buf through the file server. |
| `sce_scf_get_language.c` | 6 | Returns the system language setting. |
| `sce_scf_get_local_time_from_rtc.c` | 1 | Converts a clock reading in Japan time (UTC+9), as the real-time clock keeps it, into local time using the console's time zone and summer time settings. |
| `sce_tty_handler.c` | 3 | Event handler for the console's debug-link socket. |
| `sce_tty_init.c` | 2 | Sets up the debug console: opens its debug-link socket with the event handler, resets the write state, fills in the outgoing packet header and creates a 256-byte input ring. |
| `scf_sub_day.c` | 4 | Moves a binary clock time back by one day, borrowing from the month and the two-digit year (0 wraps to 99). |
| `schedule_timer_interrupt.c` | 1 | Programs timer 2 for the next alarm in the active list, given the current time now. |
| `sequence_display_extension.c` | 4 | Advances the video stream to the next byte boundary. |
| `serial_putchar.c` | 3 | Sends a character to the serial port, expanding a newline into CR LF. |
| `set_counter_handler.c` | 1 | Sets a counter's alarm handler with interrupts disabled and returns the result. |
| `set_timer2_count.c` | 3 | Writes value to timer 2's count register (0x10001000, addressed as 0xB0001000). |
| `skip_mb0.c` | 1 | Sets up a skipped macroblock: no residual, zero forward vectors in P pictures, and frame or same-parity field prediction. |
| `top_thread.c` | 2 | Thread body that serves a ring of deferred requests: waits on the semaphore, takes the next entry and calls one of three kernel routines on its id according to its type, reporting unknown types. |
| `vu0_subtract_vector.c` | 4 | VU0 routine that stores lhs - rhs, all four components, at out. |

## `src/boot_elf/core/libc/`

| File | Functions | What it has |
|---|---:|---|
| `assert_fail.c` | 2 | Reports a failed assertion on the current error stream (expression, file and line) and aborts. |
| `bigint_alloc.c` | 16 | Returns a zero-length big integer with room for 2^k words, reusing one from reent's free list for that size or allocating it. |
| `find_substring.c` | 1 | Returns the first occurrence of lookfor within searchee, or 0 if there is none. |
| `findfp_std.c` | 3 | Initialises stream fp with the given flags and file descriptor, the default read, write, seek and close callbacks, and data as its owning reentrancy structure. |
| `get_reent.c` | 1 | Returns the C library's state (`struct _reent`). |
| `init_signal_r.c` | 6 | Allocates reent's table of 32 signal handlers, all cleared, if it has none. |
| `libc_atoi.c` | 4 | Parses str as a base-10 integer and returns the low 32 bits of the result. |
| `libc_exit.c` | 1 | exit |
| `libc_fflush.c` | 1 | Writes out the buffered output of stream fp, or of every open stream when fp is 0. |
| `libc_fprintf.c` | 1 | Writes formatted text to stream fp and returns the result of the formatting routine. |
| `libc_free_r.c` | 2 | Frees the heap block at mem, merging it with free neighbors and filing the result in the matching free list. |
| `libc_fstat_r.c` | 1 | Gets the status of file descriptor fd into st. |
| `libc_sprint.c` | 4 | Writes out the pieces gathered in uio to the stream and empties the list. |
| `libc_sprint_float.c` | 6 | Writes out the pieces gathered in uio to the stream and empties the list; the floating-point formatter's copy of the same helper. |
| `libc_strtol_r.c` | 2 | Parses a signed 64-bit integer in the given base from the string, after leading whitespace and an optional sign; base 0 picks 8, 10 or 16 from the prefix. |
| `libc_vsprintf.c` | 1 | Formats into a caller's string with no length limit, using a temporary string stream, and appends the terminating zero. |
| `libc_write_r.c` | 2 | Writes n bytes from buf to file descriptor fd through the low-level write call. |
| `localeconv_r.c` | 2 | Returns the C locale, the only one there is. |
| `malloc_extend_top.c` | 5 | Grows the heap so the top block can satisfy a request of nb bytes, turning any discontiguous old top into a free block. |
| `malloc_lock.c` | 2 | Takes the recursive heap lock: waits on the semaphore unless the current thread already owns it, then counts one more level. |
| `quorem.c` | 3 | Divides big integer b by divisor, leaving the remainder in b and returning the quotient, which is expected to be a single decimal digit. |
| `sfvwrite.c` | 2 | Writes the list of memory segments in uio to stream fp, honoring unbuffered, fully buffered and line buffered modes. |
| `smakebuf.c` | 2 | Gives stream fp its buffer. |
| `sread.c` | 5 | Read callback for a file stream: reads up to n bytes into buf and advances the cached offset, or drops the offset-valid flag (0x1000) on failure. |

## `src/boot_elf/core/libgcc/`

| File | Functions | What it has |
|---|---:|---|
| `_divdi3.c` | 1 | __divdi3 |
| `_eh.c` | 23 | __default_terminate |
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
| `frame.c` | 12 | frame_init |

## `src/boot_elf/core/mc/`

| File | Functions | What it has |
|---|---:|---|
| `do_mc.c` | 19 | Run the two callbacks of each entry of buffer n, then hand it on. |
| `mc_close.c` | 2 | Starts an asynchronous close of a memory card file. |
| `mc_command_done.c` | 1 | Completion callback for memory card requests: signals the semaphore that `mc_sync` polls or waits on. |
| `mc_format.c` | 2 | Starts an asynchronous format of the memory card in a port and slot (probably; card command 0x10). |
| `mc_get_info_complete.c` | 1 | Completion callback for the card information request: copies the type, free space and format state from the reply block to whichever output pointers the caller gave, then signals completion. |
| `mc_init.c` | 1 | Initializes the memory card library: creates its semaphores, binds the I/O processor's card server and checks the module versions. |
| `mc_open.c` | 1 | Starts opening a file on a memory card without waiting for the result. |
| `mc_read.c` | 3 | Starts an asynchronous read of size bytes from a memory card file into buf; `mc_read_complete` finishes the copy when the reply arrives. |
| `mc_read_complete.c` | 1 | Completion callback for a memory card read. |
| `mc_unformat.c` | 1 | Starts an asynchronous unformat of the memory card in a port and slot (probably; card command 0x11). |
| `sce_mc_get_info.c` | 2 | Starts an asynchronous query of the card in a port and slot. |
| `sce_mc_mkdir.c` | 1 | Starts creating a directory on a memory card: an open request (`mc_open`) with flag 0x40, recorded as command 0xB. |

## `src/boot_elf/core/mpeg/`

| File | Functions | What it has |
|---|---:|---|
| `mpeg_abort_ipu_dma.c` | 1 | Aborts the IPU transfers: with interrupts off and DMA suspended, stops the IPU's two DMA channels, then clears their counts and resets the IPU. |
| `mpeg_add_stream_callback.c` | 8 | Registers a stream callback for a stream type and channel, replacing any with the same id, and saves $gp to call it with. |
| `mpeg_assign_work_buffers.c` | 1 | Marks the IPU as MPEG-1 and assigns the reference, IDCT and prediction buffers, either at fixed scratchpad addresses (type 0) or inside the decoder's work area through uncached addresses (type 1). |
| `mpeg_clear_each.c` | 7 | Resets the decoder's IPU state and stops the IPU and scratchpad DMA channels. |
| `mpeg_dec_picture.c` | 1 | Decodes one picture and, on success, marks the picture buffer for the current picture structure as decoded. |
| `mpeg_decode_or_skip.c` | 2 | Decodes the next picture, or passes over it, using the frame-picture path when the picture structure is 3 and the field-picture path otherwise. |
| `mpeg_error_format.c` | 5 | Formats fmt with one argument into a 256-byte buffer and reports the result as an MPEG error. |
| `mpeg_extension_and_user_data.c` | 2 | Consumes the extension and user data sections that follow a header, passing each extension to the handler chosen by its 4-bit identifier and ignoring user data. |
| `mpeg_ipu_sync.c` | 2 | Waits for the IPU only if it is busy and has not flagged an error code. |
| `mpeg_ipu_wait_if_busy.c` | 2 | Waits for the IPU only if it is busy and has not flagged an error code. |
| `mpeg_is_end.c` | 5 | Returns the first word of the decoder's work area, which the decode loop sets to 1 when the sequence has ended. |
| `mpeg_output_frame.c` | 5 | Outputs the picture that is next in display order: the current one for what is probably a B picture (coding type 3), otherwise the held reference. |
| `mpeg_output_frame_picture.c` | 3 | Outputs a decoded frame picture: fills in its timestamps, flags and display fields and, if it fits the output buffer, converts or copies it there and records the sequence's first frame number. |
| `mpeg_parse_pack_header.c` | 11 | Parses an MPEG-2 pack header into `ph` (the system clock reference and its extension), skips the stuffing bytes and any system header that follows. |
| `mpeg_read_headers_until_picture.c` | 1 | Parses headers up to the next picture and reports its time stamps through a callback. |
| `mpeg_recover_from_bdec_error.c` | 2 | Recovers from a video bitstream (BDEC) decoding error: reports it, runs the decoder's callbacks of type 2 and then 3, resets the IPU between them, and stops both IPU DMA channels. |
| `mpeg_reset.c` | 1 | Resets the MPEG decoder: clears the end, picture and frame counters in the handle and its work area, clears the decoder hardware state and sets bit 23 (MPEG-1 mode) of IPU_CTRL. |
| `mpeg_sequence_header.c` | 3 | Parses a sequence header: picture size, bit rate, buffer size and the two quantizer matrices (loading the defaults when absent), then the extensions, and sizes the frame buffers. |
| `mpeg_sequence_scalable_extension.c` | 5 | Reports that the sequence scalable extension is not implemented. |
| `mpeg_setup_prediction.c` | 1 | Adds one motion-compensated prediction to the current macroblock's job list: notes which reference macroblocks to fetch and, for luma and chroma, the source lines, destination and half-pel kernel. mv_x and mv_y are in half pixels; average blends with the prediction already written. |
| `mpeg_skip_start_code_boot.c` | 1 | Skips the 32 bits of a start code. |
| `mpeg_start_ipu_output_dma.c` | 4 | Starts a DMA transfer from the IPU output FIFO to memory or scratchpad. |
| `mpeg_start_reference_fetch.c` | 2 | Builds a DMA chain that copies each queued pair of reference macroblocks into the scratchpad buffer and starts it on the to-scratchpad channel. |
| `sce_ipu_init.c` | 4 | Initializes the IPU: stops its input DMA, resets it, loads the intra and non-intra quantization matrices, the color lookup table and zero thresholds, then resets it again. |
| `sce_ipu_sync.c` | 1 | With mode 0, waits until the IPU is no longer busy and returns 0. |
| `sce_mpeg_create.c` | 1 | Creates an MPEG decoder in the work area: clears it, sets up the allocator, default callbacks, picture records and state. |
| `sce_mpeg_get_picture.c` | 1 | Gets the next picture: records the output image address (through the uncached mirror) and b, probably the buffer's size in macroblocks, then runs the decode loop. |

## `src/boot_elf/core/sif/`

| File | Functions | What it has |
|---|---:|---|
| `boot_iop_load_module_buffer_no_result.c` | 1 | Loads and starts the module held in IOP memory at buffer with args_size bytes of arguments, discarding the module's start result. |
| `pad_sif_command_handler.c` | 5 | Handler for the pad library's SIF command: calls the registered callback, if any, with the packet's argument, with the global pointer switched for the call. |
| `sce_pad_enter_press_mode.c` | 1 | Sends button mask 0xFFF to an open pad, probably switching on pressure-sensitive mode. |
| `sce_pad_get_dma_data.c` | 1 | Picks the newer of the two 0x80-byte blocks in this port and slot's pad area, by frame counter. |
| `sce_pad_get_module_version.c` | 2 | Asks the IOP pad module for its version with RPC command 0x12. |
| `sce_pad_get_req_state.c` | 1 | Returns the request state (byte 0x71 of the newest pad block) of a port and slot, or 0 if it is not open. |
| `sce_pad_get_state.c` | 2 | Returns the pad state of a port and slot (byte 0x70 of the newest block), or 0x63 if it is not open. |
| `sce_pad_info_act.c` | 1 | Queries the actuators (vibration motors) of an open pad. |
| `sce_pad_info_mode.c` | 7 | Queries the controller modes of an open pad. |
| `sce_pad_read.c` | 1 | Reads the latest button data of an open pad into dst and returns the number of bytes copied, or 0 if the port and slot is not open. |
| `sce_sif_alloc_sys_memory.c` | 5 | Calls function 4 of the IOP heap server with size, mode and address, probably to allocate IOP memory, and returns the reply. |
| `sce_sif_exit_cmd.c` | 3 | Shuts down SIF commands: disables DMA channel 5, removes its handler and clears the initialized flag. |
| `sce_sif_init_cmd.c` | 1 | Initializes SIF commands once: sets up the send and receive buffers (through uncached addresses), the handler tables and software registers, installs the DMA channel 5 handler, then exchanges buffer addresses with the other processor. |
| `sce_sif_load_module_buffer.c` | 1 | Asks the IOP module loader to load and start the module held in IOP memory at buffer, passing up to 0xFC bytes of argument data. |
| `sce_sif_send_cmd.c` | 10 | Sends SIF command cid for code running outside an interrupt handler: a packet plus an optional data block. |
| `sif_call_rpc.c` | 1 | Calls function fno on a bound RPC server, sending ssize bytes and receiving rsize bytes. |
| `sif_call_rpc_retry.c` | 2 | Makes an RPC call, retrying after a failure with a pause that doubles up to a limit, for at most 101 attempts. |
| `sif_check_stat_rpc.c` | 1 | Returns 1 while the client's last RPC request is still pending, meaning its packet is in use and carries the same sequence number, otherwise 0. |
| `sif_cmd_set_sreg.c` | 3 | Built-in SIF command handler that stores the packet's value in the software register whose index the packet gives. |
| `sif_iop_reset.c` | 1 | Sends the IOP a reset command carrying the string arg and mode over SIF DMA, then updates the SIF registers. |
| `sif_is_iop_initialized.c` | 3 | Returns 1 if bit 0x10000 of SIF register 4 is set, otherwise 0. |
| `sif_rpc_bind_handler.c` | 2 | Answers a bind request from the other processor with the address of the server, or 0 if there is none. |
| `sif_rpc_rdata_handler.c` | 1 | SIF RPC handler for a request to fetch data: builds the reply packet and sends it together with the requested block, from the request's source to its destination. |
| `sif_rpc_request_call.c` | 1 | SIF RPC call request handler: appends the server to its queue's list of pending requests, copies the request's arguments into the server data, and wakes the serving thread if there is one and it is idle. |
| `sif_rpc_search_svdata.c` | 2 | Searches every RPC data queue for the server with the given service id and returns it, or 0. |
| `sif_send_cmd_common.c` | 1 | Sends a SIF command packet of 16 to 112 bytes, optionally with a data block copied from src to dest on the other side. |
| `snd_service_rpc_completion.c` | 22 | Polls for the sound server's reply. |

## `src/boot_elf/core/sound/`

| File | Functions | What it has |
|---|---:|---|
| `snd_commit_ring_entry.c` | 6 | Counts the command just written into the current buffer and services the sound server link. |
| `snd_pump.c` | 1 | Services the sound server link: when a reply has arrived it runs the callbacks of the commands that were sent, then finishes a pending bank load, sends the next queued commands and reports a completed disc read. |
| `snd_queue_command_2c.c` | 1 | Queues sound server command 0x2C with eight words, packing c with e and d with f as 16-bit pairs; k and l are the reply callback and argument. |
| `snd_queue_command_2d.c` | 28 | Queues sound server command 0x2D with one word. |
| `snd_send_command_sync.c` | 2 | Sends one sound server command and waits for its reply, which it returns. |

## `src/boot_elf/core/startup/`

| File | Functions | What it has |
|---|---:|---|
| `exit_k_copy.c` | 1 | Copies n bytes from src to dst one byte at a time and returns 0. |
| `start_thread_clean_context.c` | 1 | Starts a dormant thread with a freshly cleared register context at the top of its stack, with arg stored as its first argument. |
| `start_timer_system.c` | 1 | Starts timer 2 and schedules the next alarm interrupt. |

## `src/boot_elf/core/system/`

| File | Functions | What it has |
|---|---:|---|
| `boot_copy_words.c` | 1 | Copies n bytes from src to dst a word at a time, ignoring any remainder below 4 bytes. |
| `program_terminate.c` | 1 | Exits the program with the given status by way of `exit_program`. |
