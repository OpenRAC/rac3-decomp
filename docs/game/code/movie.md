# Code index: movie

Every file with functions of this system, with one line about the main function of each. How the system works is in
[movie.md](../movie.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/movie/`

| File | Functions | What it has |
|---|---:|---|
| `cutscene_actor_spiral_burst.c` | 1 | On one cutscene frame (given as a 60 Hz count, converted to 50 Hz) bursts particles around scene moby number actor and winds a spiral of them down around it. |
| `cutscene_camera_update_mp.c` | 1 | Sets the camera from the current 32-byte keyframe of the cutscene (position, Euler rotation, field of view), applying screen shake, and returns the keyframe's byte, which is probably a camera cut flag. |
| `cutscene_data_load.c` | 1 | Reads entry idx of the table at `disc_toc`+0x1288 into the buffer at cutscene state +0x6C, then fills up to 68 pointers to the blocks listed at its start. |
| `cutscene_joint_scale_by_class.c` | 3 | With `cutscene_joint_scale_enabled` set, scales joints of the playing scene's mobys by class from a small table. |
| `cutscene_moby_effects_update.c` | 1 | Per-frame special cases for the mobys of the playing cutscene: flags and draw settings by class, pulsing colors, and extra draw callbacks. |
| `cutscene_ring_place.c` | 2 | Places the ring effect on joint 0 of the moby and scales its three axes by the number of frames since the start, so it grows. |
| `cutscene_screen_draw_mp.c` | 1 | Draws a cutscene frame that has picture screens: the world with the screen's mobys hidden, then those mobys again from the screen's own camera, then textured quads for the screen surfaces. |
| `cutscene_screen_noise_draw.c` | 1 | Draw callback for the noise quad: draws it as 2 x 2 tiles with a randomly flipped or turned texture each frame and a flickering opacity. |
| `cutscene_screen_picture_draw.c` | 3 | Draw callback for the picture quad: draws the saved corners with its texture and color, flipping the texture vertically unless `cutscene_screen_picture_unflipped` is set, then clears that flag. |
| `cutscene_screen_setup.c` | 1 | Sets up this frame's quads for a screen effect in the playing scene while the scene frame is inside its time window: transforms the four corners onto a moby and registers the picture and static draw callbacks. |
| `cutscene_screen_setup_corners.c` | 1 | Sets up the quad effect for the current sequence frame: while the frame is inside the quad's window it copies the corners and UV aspect into `phoenix_cutscene_screen_effect`, queues the optional picture and noise draws, and fills the four texture slots. |
| `hide_in_cutscene_update.c` | 43 | Update of a moby that is hidden during cutscenes: state 0 is shown, state 1 hidden. |
| `movie_audio_decoder_tick.c` | 1 | Passes the word at `movie_audio_decoder`, probably the movie's audio decoder, to func_L01_004D33C8. |
| `movie_build_frame_upload_mp.c` | 2 | Builds the DMA packet list that uploads one decoded frame to video memory as 16x16 blocks, column by column, links it to drawing list list_index and has `frame_dma_chain_build` build that list. |
| `movie_display_start_mp.c` | 1 | Waits while the vertical sync routine returns value (unless D_001D5C90 is set), then turns movie frame display on and zeroes the blank counter. |
| `movie_file_close_mp.c` | 2 | Closes the movie file: stops the disc read and waits for it. |
| `movie_playback_loop_mp.c` | 2 | Movie playback loop: reads the file into the read buffer, demultiplexes it to the video and audio decoders, starts sound and then picture once enough is buffered and lets a button press abort. |
| `movie_player_init_mp.c` | 2 | Sets up movie playback: enables the DMA controller, initializes the read buffer, video decoder, audio decoder and frame queue, registers the video and audio stream callbacks, starts the decode thread, opens the movie file and installs the vertical blank and GIF DMA handlers. |
| `movie_queue_reset_mp.c` | 1 | from rac4-decomp's func_0045C768, renamed |
| `mp_cutscene_update.c` | 1 | One frame of an in-engine cutscene: handles fading and button skipping, streams the next chunk, moves the camera and poses every scene moby between two animation frames, and leaves the mode when the scene ends or is skipped. |
| `mp_movie_start.c` | 7 | Starts movie n: marks it (and any movies still queued) as seen and enters the movie mode with its sectors from the disc directory. |
| `mp_video_buffers_init.c` | 1 | Sets the display list buffer size from a per-level table (0x120000 for levels 39 to 59) and a second size of 0x1E000, then calls the video buffer setup. |
| `queue_unseen_transition_cutscene_mp.c` | 1 | Queues cutscene (probably) c for a level change if the from and to levels match (-1 matches any) and its seen bit is still clear. |
| `set_video_timing.c` | 1 | Sets the video standard (0 for 60 Hz, otherwise 50 Hz) and the frame-time constants: the speed scale and its square and inverse, and the frame duration with its square and cube. |
| `video_dec_add_stream_callback_mp.c` | 1 | Registers a stream callback with the MPEG decoder, passing its arguments straight through, and returns 1. |
| `video_dec_decode_stream_mp.c` | 1 | Decodes pictures into free frames of the output queue until the stream ends, building every frame's upload packets when the first picture gives the movie's size. |
| `video_dec_delete_mp.c` | 1 | Destroys the video decoder: deletes its input buffer and the MPEG instance. |
| `video_dec_error_callback_mp.c` | 1 | MPEG error callback: prints the error message and returns 1. |
| `video_dec_is_flushed_mp.c` | 1 | from rac2-decomp's func_00351A38, renamed |
| `video_mode_apply_mp.c` | 2 | Resets the GS for the video mode: progressive 480p when that setting is on (never on PAL), otherwise interlaced PAL or NTSC. |

## `src/boot_elf/text/movie/`

| File | Functions | What it has |
|---|---:|---|
| `init_cutscene_effect.c` | 1 | For cutscene slot 0 only, sets up the extra effect record `cutscene_effect_record`: points it at its own four-point buffer and at actor 3. |
| `init_movie_buffers.c` | 3 | Sets up the movie player's two-part ring buffer from two memory areas, aligning each start to 64 bytes, clearing both and resetting the allocation offset. |
| `movie_audio_send.c` | 10 | Sends more of the global audio decoder's buffered sound to the IOP. |
| `movie_audio_send_mode4_empty.c` | 1 | Empty: the mode 4 audio send routine does nothing. |
| `movie_build_frame_upload.c` | 1 | Builds the DMA packet list that uploads one decoded frame to video memory as 16x16 blocks, column by column, links it to drawing list `list_index` and has `frame_dma_chain_build` build that list. |
| `movie_error_message.c` | 1 | Empty here: called with an error message string when a movie player step fails, so probably a stripped error report. |
| `movie_init.c` | 2 | Sets up movie playback: enables the DMA controller, initializes the read ring, MPEG video decoder, audio decoder and video output queue, registers the video and audio stream callbacks, starts the decode thread, opens the disc stream and installs the vertical blank and GIF DMA handlers. |
| `movie_play.c` | 1 | Plays a movie: allocates the movie player's buffers through `alloc` (size, alignment), sets up the decoders for the stream of size_bytes at start_sector with the given audio channel, runs playback and shuts everything down. |
| `movie_play_loop.c` | 1 | The movie playback loop: reads the stream from disc into the read ring, demuxes it into the video and audio decoders, starts the sound and then the picture once enough is buffered, and lets a button press abort playback. |
| `movie_queue_init.c` | 8 | Returns the address 0x7090 bytes into the resident data block (`hud_gui`), or 0 when the block is not loaded. |
| `movie_vblank_handler.c` | 3 | GIF DMA completion handler for movie playback: if `movie_frame_release_pending` is set, releases the frame at the head of the output queue and clears the flag. |
| `movie_video_callback.c` | 2 | Video stream callback: copies a demuxed packet, which may wrap round the read ring, into the video input buffer and records its timestamps. |
| `movie_yield_thread.c` | 2 | Calls `rotate_thread_ready_queue_syscall`(1), probably rotating the ready queue of priority 1 so that other threads of the movie player get to run. |
| `queue_unseen_transition_cutscene.c` | 10 | Queues a cutscene (probably) for a level change if the change matches and its seen bit is still clear. |
| `run_movie_session.c` | 3 | Plays the queued movie and any that should follow it in one session. |
| `set_queued_movie.c` | 2 | Stops sound and stores the parameters of the next movie (sector, size, table entry, language and a special flag), then changes to mode 4 of `fade_to_black`. |
| `update_cutscene.c` | 9 | Advances the running real-time cutscene by one frame: fades in, loads the next chunk when the current one runs out, poses every actor moby (positions are blended at half steps) and checks for a skip. |
| `update_cutscene_effect.c` | 3 | Updates the cutscene's extra effect (slot 0, frames 150 to 1800): places its four points on the ship actor, each pulled 2% toward the camera, and attaches it to actor 3. |
| `video_dec_error_callback.c` | 1 | MPEG error callback: prints the error message and returns 1. |
| `video_dec_input_count.c` | 5 | Returns the number of bytes waiting in the decoder's video input buffer. |
| `video_dec_nodata_callback.c` | 15 | MPEG no-data callback: yields to other threads and then feeds the IPU more of the input buffer. |
| `video_dec_put_time_stamp.c` | 1 | Records the timestamps of `length` bytes just written at `write_ptr` in the video input buffer of the global decoder (`movie_video_dec`). |
| `video_reset_gs_mode.c` | 1 | Resets the GS video mode: 480p when the progressive flag (`video_wide_buffer`) is set, otherwise interlaced PAL or NTSC depending on `display_is_50hz`[0]. |

## `src/frontbin/movie/`

| File | Functions | What it has |
|---|---:|---|
| `queue_unseen_transition_cutscene.c` | 1 | Does nothing. |
