# Code index: audio

Every file with functions of this system, with one line about the main function of each. How the system works is in
[audio.md](../audio.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/audio/`

| File | Functions | What it has |
|---|---:|---|
| `ambient_sound_start.c` | 1 | Starts a level sound from the table `level_sound_table_l40` (32 bytes a row, offset by `level_sound_base_l40`) and, when the sound slot starts, stores the second argument, the index and the third. @return the sound slot, or -1. |
| `audio_dec_create_mp.c` | 2 | Initializes an audio decoder over buffer for the given stream mode and allocates its IOP playback buffer, whose size depends on the mode (24576 for 2, 1024 for 3, else 49152). |
| `audio_dec_reset_mp.c` | 2 | from rac2-decomp's func_0034F918 |
| `audio_dec_send_block_mp.c` | 4 | Copies size bytes into the decoder's IOP buffer, waits for the DMA to finish, then has the sound driver move them to spu_offset (probably in sound memory). |
| `lava_stream_add.c` | 1 | Adds a point with position, velocity and lifetime to the Lava Gun's ring of 35 stream points and gives it a gravity-curve slot. |
| `lava_stream_tail_drips.c` | 7 | Picks a stream point near the old end of the stream and, at random, spawns a particle there (1 in 7) and a spark (1 in 22). |
| `lava_stream_tail_effects.c` | 1 | Adds occasional effects at the second-oldest point of the Lava Gun's stream: smoke, and a spark, or from level 4 (V5) a cold splash. |
| `lava_stream_update.c` | 7 | Moves the Lava Gun's stream points and stops those that meet the world, with a splash. |
| `music_pause.c` | 1 | Resets the (-0x8000, 0) pairs of the music state, and the one too when all is set; probably pauses the music. |
| `music_request_track.c` | 1 | Asks the music state for a track: nothing if it is already playing with no request pending; otherwise sets it directly when idle, or stores it with argument as the pending request. |
| `music_set_active_track_value.c` | 1 | from rac4-decomp's func_00489498, renamed |
| `music_zone_update_mp.c` | 2 | Update of a music trigger box: when the listener leaves the box, requests one of two tracks according to the side it left by. |
| `reload_sound_bank.c` | 1 | Unloads the three sound banks in slots 1 to 3, then loads the bank listed for index, if there is one, into its slot, waiting for the loader each time. |
| `settings_toggle_sound_mode.c` | 5 | On Left, Right or Cross, plays sound 4, flips the word at +8 of the player settings (probably the stereo/mono choice) and passes the result on to the sound driver's playback mode. |
| `sound_bank_load_entry_mp.c` | 2 | from rac2-decomp's func_002B6828 |
| `sound_emitter_box_update_mp.c` | 4 | Update of a box-shaped sound emitter with falloff. |
| `sound_emitter_sphere_update_mp.c` | 1 | Update of a spherical sound emitter: while the listener is within its radius, plays its sound again each time a random delay runs out; past the radius plus 1 it stops the sound. |
| `sound_emitter_switchable_box_update_mp.c` | 3 | Like the falloff box emitter `sound_emitter_box_update_mp`, but it can switch between four sounds: when a new one is requested, both slots are stopped before playing on with it. |
| `sound_line_emitter_update_mp.c` | 1 | Updates a sound emitter shaped like a line segment: keeps three voices playing (at the closest point to the listener and at both ends), with volume falling off to zero at its radius, and stops them beyond it. |
| `sound_play_at_object_mp.c` | 1 | Plays entry number index of the sound table at the position of an object with the given volume. |
| `sound_play_variant_mp.c` | 1 | Plays one of the extra sounds that follow the level's sounds in the table, chosen by group, b and c (four per group). |
| `sound_random_probe_point.c` | 2 | Picks a random point 0.5 to 6 units from origin (the listener if null); if something blocks the line to it, pulls the point back to three quarters of the way to the hit. |
| `sound_set_offset_mp.c` | 1 | Sets a sound slot's offset from its moby and marks it to use it (flag 0x40). |
| `sound_set_pitch.c` | 1 | Sets the word of sound slot a (0 to 0x33), probably its pitch offset. |
| `sound_set_volume_mp.c` | 2 | Sets a sound slot's volume. |
| `sound_slot_is_playing_mp.c` | 1 | Returns 1 if the sound slot still belongs to the given owner and is in state 1, 2 or 7 (probably playing or starting). |
| `sound_underwater_loop_update_mp.c` | 1 | Keeps a looping sound at the listener while the first camera's flag is set, and stops it when the flag clears. |
| `sound_update.c` | 5 | The per-frame sound update: applies pending reverb and group volume changes, moves and attenuates every active sound slot for each listener view, then starts, updates or stops the voices. |
| `sound_update_emitters_mp.c` | 3 | Runs the callback of every entry in the sound state's callback table, then updates the active line emitters (12 of them). |
| `sound_update_mp.c` | 4 | Per-frame sound update: applies reverb and master volume changes and fades, tracks the listener's velocity, then for each of the 52 slots updates position, distance volume, occlusion and pitch, and sends the result (start, update or stop) to the sound driver. |
| `sound_update_volumes.c` | 3 | Recomputes the six channel master volumes from the player settings and flags in the change mask each one that differs from before. |
| `sound_volume_at_distance.c` | 1 | Returns a sound's volume at distance x: the definition's near volume up to near_distance, its far volume beyond far_distance, falling off in between quadratically (flag bit 0 or squared) or linearly. |
| `stream_channel_update_mp.c` | 4 | Advances one stream channel's state: stops, pauses or resumes it as requested, asks the sound system for its status, and frees it (track -1) once it is idle. |
| `stream_init_mp.c` | 1 | Sets up VAG streaming with 4 streams and a 0x8000-byte buffer. |
| `stream_play_at_moby_done_mp.c` | 1 | Playback callback for a moby stream: stores the handle in the channel and its sound slot and marks the channel started. |
| `stream_pump_mp.c` | 2 | from rac2-decomp's func_002B7CE0, renamed |
| `stream_reset_mp.c` | 1 | Stops all streams, waits up to 180 frames for the sound system to finish and clears the channels and the queued tracks. |
| `stream_set_disc_callback_mp.c` | 1 | Installs `stream_disc_read_done_mp` as the disc completion callback. |
| `stream_track_sectors_mp.c` | 8 | Looks up the disc sector of audio track track_id, adding the current language where the track is localized. |

## `src/boot_elf/text/audio/`

| File | Functions | What it has |
|---|---:|---|
| `audio_dec_send_channels.c` | 1 | The flag writes reach the buffer at 0x22E3A0 as 0x2264A0 + 0x7F00 in retail. |
| `audio_dec_send_spans.c` | 1 | Copies two source spans into two IOP destination spans, splitting where the first of either ends and dropping the excess if the sources are larger than the destinations. |
| `sound_set_volume.c` | 9 | Sets the volume scale of sound slot slot, if the slot number is valid. |
| `transition_sound_banks_load.c` | 6 | Loads count sound banks for the transition: the ones listed in selection, or banks 0 to count-1 if selection is null, and records which slot holds which bank number. |
| `transition_sound_banks_unload.c` | 1 | Unloads the transition's sound banks except the first, waits for the sound system to finish and clears `transition_load_started`. |
