# Code index: render

Every file with functions of this system, with one line about the main function of each. How the system works is in
[render.md](../render.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/render/`

| File | Functions | What it has |
|---|---:|---|
| `arc_l05_ribbon_draw.c` | 1 | Draws a lightning ribbon through n points in two layers, a narrow one and a wide one tinted a random color. a1 is the blend strength; a0 is unused. |
| `base_light_targetable.c` | 1 | Tells whether a unit may target a moby. |
| `blob_shadow_add.c` | 6 | Adds a blob shadow on the ground under a moby to this frame's list (at most 32). |
| `color_pulse_controller_update.c` | 1 | Pulses a color, blended between the two packed in pvars, onto the drawn mobys of its moby group (state 1) or of up to four mobys listed in pvars (state 2). pvars word 8 sets the period. |
| `deployable_10a9_draw_flying_mp.c` | 1 | Draw callback of the deployable in flight: advances a spin angle and draws seven billboards around it at different rates and colors. |
| `dma_ipu_from_set_chcr_mp.c` | 2 | Writes chcr to the control register of the IPU output DMA channel, with the DMA controller suspended and interrupts off. |
| `draw_callback2_add.c` | 8 | Queues a callback and its argument for this frame in the second draw-callback list (64 at most). |
| `draw_environment_emit_mp.c` | 1 | Appends to the draw chain the fixed setup packet, the draw environment and the view's scissor rectangle, then sets the fog color from the view and register 0x51 to 0. |
| `draw_framebuffer_rect.c` | 4 | from rac2-decomp's func_00285548 |
| `draw_loading_splash_mp.c` | 1 | Draws the loading splash: the scrolling backdrop and the pulsing caption. |
| `draw_native_quads.c` | 1 | Draws a widget model at screen position (x, y): reserves VRAM and queues its textures, transforms the vertices with the matrix m and appends one quad packet per face. |
| `draw_splash_caption_mp.c` | 12 | Draws the caption in the menu language at the middle of the screen, pulsing its alpha between 32 and 128. |
| `draw_textured_rect_mp.c` | 1 | Appends a textured rectangle to the draw chain: the u_width by v_height texels at (u, v) of tex, tinted by rgba, drawn at (screen_x, screen_y) with size width by height in pixels. |
| `electric_arc_draw.c` | 7 | Draws one energy arc: lays 25 points along a cubic curve from the arc's start to its end, with the two orbit offsets as control points, jitters each one randomly and draws the ribbon. |
| `flux_scope_draw_mp.c` | 1 | Draws the Flux Rifle's scope overlay (class 0x1096) for the view of the hero that holds it. |
| `gatling_link_is_base_light.c` | 7 | Tells whether a moby is a Base Light (class 0xCBE). @param arg0 the moby. |
| `gfx_begin_render_frame.c` | 1 | from rac2-decomp's func_002EF3B0 |
| `gfx_begin_render_setup.c` | 1 | Prepares the frame's draw buffer: reserves 16 bytes at the DMA cursor, rewinds the texture cursor to its base, flushes the cache, then copies a buffer and sets up the texture DMA. |
| `gfx_compute_light_direction.c` | 1 | Sets the direction at `hero_light_tilt_direction` to a mostly downward vector tilted toward the horizontal direction of the hero moby's light. |
| `gfx_draw_beam_ribbon_mp.c` | 1 | from rac2-decomp's func_0032BE30 |
| `gfx_draw_billboard_quad_with_uv.c` | 1 | from rac2-decomp's func_002820D0 |
| `gfx_draw_two_layered_sprites.c` | 1 | from rac2-decomp's func_L16_003E70E0 |
| `gfx_frame_texture_copy_send.c` | 1 | Appends a DMA tag to the display list that sends the prebuilt 38-quadword GIF packet at `gfx_frame_texture_copy_packet_veldin` to the GS. |
| `gfx_frame_vif0_chains_run_mp.c` | 1 | Sets the GS test register, restores the texture cursor to the saved base, runs the frame's setup and both VIF0 chains, then appends a fixed 32 byte packet to the DMA list. |
| `gfx_model_batch_draw.c` | 1 | Draws a batch of models: culls them all against the view into the scratchpad, then appends each visible one to the DMA list, choosing the setup packet from the batch flags. |
| `gfx_model_batch_draw_no_zwrite.c` | 1 | Draws a batch of models like the other batch drawer, with a different setup packet and per-item emitter, then restores the GS test and depth buffer registers. |
| `gfx_two_sided_volumes_draw.c` | 1 | Draws a list of groups of shapes as a screen effect (probably stencil-style volumes): for each group it sets up the matrix, transforms two points per shape, clips and appends strips in one of two colors depending on the facing, then fixes up the DMA packet header and restores the GS state. |
| `gs_alpha_blend_state_add.c` | 3 | Appends a DMA reference tag that sends the 4 quadwords at `gs_alpha_blend_packet` (alpha test, alpha blend and texture filter registers) to the GIF, and advances the packet pointer. |
| `gs_memory_save.c` | 2 | Copies a region of GS memory to main memory in 64x64 24-bit blocks: `size` bytes of GS memory (rounded up to 16 KB) become 12 KB per block at `dst`. |
| `gs_textured_rect_add.c` | 1 | Appends a GIF packet drawing a textured, four-color rectangle at (x, y, w, h) pixels with texels (u, v, tw, th) and the given TEX0. |
| `gs_upload_image_mp.c` | 1 | Uploads an image of 2^width_log2 by 2^height_log2 pixels in pixel format psm from source to VRAM block gs_block. |
| `held_10a5_draw.c` | 3 | Draw callback of the held weapon of class 0x10A5: draws the landing marker (in another color when the surface does not face up) and, while the weapon is out, the layered glows at its tip. |
| `hydra_arc_strip_draw.c` | 2 | Draws an arc strip through count points: a core quad and a wider glow per segment, facing the camera and tapering. |
| `image_unpacker_set_source_mp.c` | 1 | If the image unpacker is in state 1 or 2, stores data and arg in its words +0xC and +0x10 and returns 1; otherwise returns 0. |
| `light_add.c` | 5 | Takes the first free of the 8 light slots for a light at the given position with the packed color (red lowest, 0x80 = 1.0) and radius. |
| `light_beam_draw.c` | 1 | Draw callback for a vertical beam 500 units tall from the moby, facing the camera: a wide scrolling glow and a narrower-textured second layer, colored from the table at `light_beam_colors` by the index at pvars +0x44. |
| `light_beam_init.c` | 2 | Initializes the beam object. |
| `light_moby_spawn.c` | 1 | Spawns a light moby (class 0x27F) at pos, copying its settings (radius and color animation, timings and flags) from template_data. |
| `light_moby_update.c` | 1 | Update of a light moby: after its start delay it places itself (on its parent, or offset from it), animates radius, red, green and blue between their limits (ramping, pausing, jumping or flickering as the flag bits say) and keeps a light in a light slot. |
| `light_pieces_gather_mp.c` | 1 | Lists the world pieces that point light idx reaches, for three kinds of piece, into the light's 0x400-byte buffer, recording each list's start and length in halfwords. |
| `light_pieces_regather.c` | 1 | Releases a point light's old lists of the world pieces in its reach and gathers them again. |
| `light_pieces_release_mp.c` | 1 | Calls the removal routine of each kind on a point light's three piece lists, then empties the lists. |
| `light_prop_update.c` | 1 | Update of a light prop: on the first frame hooks the light (`tie_place_at_moby_mp`) and goes to state 1. @param moby the prop. |
| `light_release.c` | 3 | Frees the light held by a handle, if any, and sets the handle to -1. |
| `light_third_lists_release.c` | 1 | For each of the 8 point lights that has a piece list buffer, removes the light from the pieces on its third list and empties that list. |
| `load_pif_as_psmt8_h.c` | 2 | Uploads a PIF paletted image to video memory (palette at cbp, pixels at tbp, both given as byte addresses) and writes its texture register setup to out as an 8-bit texture. |
| `lock_on_draw_sprites_pal.c` | 7 | Spins a moby about its vertical axis at a rate set in degrees per second, while turning one of its joints the opposite way at twice that rate. |
| `model_table_relocate.c` | 1 | Relocates the offsets in the file's table (count at word 6, pairs from word 7) to addresses and sets up each entry with `widget3d_fix_up`. |
| `model_viewer_draw.c` | 1 | Post-draw callback of the model viewer: spawns the selected entry's moby on first use, resets its pose when the selection changes and draws it with its own view and a scissor around the picture area. |
| `model_viewer_prev_entry.c` | 4 | Returns the previous model viewer entry, wrapping around the 15, whose item is owned; returns cur if there is no other. |
| `model_viewer_stop.c` | 2 | Stop callback of the model viewer: releases GUI slots 16 and 17 and the image loader, waits for the disc and returns the pooled buffer. |
| `model_widget_draw_mp.c` | 1 | Draws a model widget from its position, size, color and animation blocks, unless it is hidden or has no model. |
| `mp_kill_feed_draw.c` | 3 | Draws the kill messages (killer, verb and victim) that are due, two lines when three or more share the screen and three otherwise. |
| `mp_status_messages_draw.c` | 3 | Draws the queued status messages below the kill messages. |
| `n60_bullet_draw.c` | 9 | An N60 Storm bullet in flight, additive: three stars (57) rolling at -1.5, 0.5 and 2.5 times its roll, two yellow flames (49) at +-0.5 times it, a glow (47) at a new roll each frame; with the tracer, it starts once the bullet has flown 2 u. |
| `ninjabot_blade_draw.c` | 9 | Draw callback for the Ninjabot's weapon effects: two camera-facing beams between pairs of the moby's points 0-3, each drawn wide and then narrow with a scrolling texture, and a ribbon trail through the places recorded in the pvars. |
| `overlay_draw_mp.c` | 1 | Draws the overlay: dims the screen, then for a message state picks the text and button labels from the current prompt step (`card_dialog_state_mp`), and for states 9 and 10 draws a confirmation box with default labels where none were supplied. |
| `overlay_screen_camera_orbit_fit.c` | 1 | Looks for a collision-free circle around the point the camera looks at, level with the hero: tries four shrinking radii, casting 15 segments round each, and records in the probe whether it hit. |
| `overlay_screen_open.c` | 6 | Opens a screen of the given type: resets its state in `overlay_screen_state`, plays the opening sound and pauses the music (outside game mode 3), and searches for a clear circle around the camera's focus. |
| `phoenix_begin_dma_section.c` | 1 | Resets the per-frame effect state (`begin_dma_section`) without keeping cached textures. |
| `point_light_add_rgb_mp.c` | 2 | Adds a point light at pos with the given radius, its color taken from the packed bytes of color (128 is 1.0). |
| `prompt_box_draw_mp.c` | 1 | Draws a centered prompt box: builds the string from a3 and up to two inserted strings, measures it, draws the background and frame around it, then the text with a shadow. mode picks one of three text routines. |
| `pulse_color.c` | 1 | Blends two colors by a sine of the phase passed in the float register and returns the result, for pulsing tints. |
| `pulse_color_step.c` | 2 | Advances a pulsing color and returns it: dt is the pulse speed in degrees per second (at 50 frames per second), the counter ramps the alpha up over 20 frames, and flag replaces the result with a fixed red. |
| `register_8bit_texture.c` | 1 | Builds the GS texture register value for an 8-bit paletted texture and, while the list of 64 has room, records it for upload. |
| `render_frame_mp.c` | 2 | Draws one frame for a view. |
| `render_target_begin_mp.c` | 1 | Redirects drawing to an off-screen buffer of 2^width_log2 by 2^height_log2 pixels at vram_address, records its size and a TEX0 value for it, and clears it with a black sprite. |
| `reticle_markers_draw_mp.c` | 1 | Draws the screen markers queued for one view. |
| `ribbon_draw.c` | 1 | Draws a camera-facing ribbon through n points in two layers: a continuous core strip of half-width width0 and color0, then one quad per segment of half-width width1 and color1, lengthened at both ends by overlap times the segment. alpha0 and alpha1 are the layers' alphas; the ends use the colors without them. |
| `rift_ring_draw.c` | 4 | Draws one of the rift's rings: a camera-facing quad of the given texture, rolled by angle and moved offset units toward the camera, then a second pass that fills it with a copy of the frame. stretch scales each corner's distance from the center when picking that copy's coordinates. |
| `scope_overlay_draw_mp.c` | 2 | Draws the weapon scope overlay: with one local player it hands over to flux_scope_draw with the same point and four floats, and otherwise draws texture 0x46 mirrored into the four quarters of the screen. |
| `searchlight_drone_draw.c` | 2 | Draw callback for the searchlight enemy: three glow sprites while deployed, the light cone below it (faded back in after the cooldown), and thruster flames at joints 1 and 2 with dust where they meet the ground. |
| `send_dma_to_stash_slot.c` | 3 | from rac2-decomp's func_002EEE50 |
| `setup_gif_paging.c` | 1 | Starts a new round of texture paging: reserves a DMA tag in the chain, resets the VRAM texture cursor and upload count and forgets the cached TEX0 words. |
| `shield_arcs_draw.c` | 2 | Draws the electric arcs on a shield. |
| `shield_arcs_draw_mp.c` | 2 | Draws the electric arcs on a shield. |
| `shield_draw_mp.c` | 1 | Draw callback of the shield: while the game is not paused and the shield is active, finds the player's joint position and draws the arcs, sphere and trails. |
| `shield_l12_draw.c` | 1 | Draw callback for the shield: fades its layers by growth and camera distance, then draws a scrolling sphere and two rippling ones with fog color set to black. |
| `shield_shell_draw.c` | 11 | Draws the Shield Charger's shell: a 290-vertex dome turned toward the camera around the shield's center and tinted with the shield's color, then 32 additive quads that fade out from its rim. |
| `sky_draw_and_set_depth_test.c` | 1 | Runs the three GIF paging routines, then writes the GS registers TEST_1 (0x5360B) and ZBUF_1 (depth buffer at the address in `depth_buffer_address`, 24-bit). |
| `soldier_bot_draw_thruster_glows.c` | 6 | Draw callback for the two glows at the offsets from the torso's point 2, the ones the thruster particles come from. |
| `spinning_decals_draw_mp.c` | 2 | Draws two textured quads at pos, laid on the surface with the given normal and spinning in opposite directions with a period of 150 frames. scale is the half size, colors (two words) overrides the default colors and alt_texture picks the second texture pair. |
| `sprite_burst_get_colors.c` | 1 | Looks up the two values and the flag for set *selector (0 to 4) from a table of globals; other values write nothing, and set 0 leaves the flag alone. |
| `sprite_jet_emit.c` | 1 | Emits one frame of spinning sprites around a point, thrown in random directions on top of a base velocity and fading in over the first 50 counts of pvars +0x10; about one call in six also throws a glare. |
| `structure_draw_sparkles.c` | 1 | Draw callback for the four rotating sparkles around a structure (a family of classes such as 0x1F1E, or one with an attachment, picks the colour row in `structure_sparkle_colours` from pVar +0x7C or +0x80): like ammo_pickup_draw_sparkles, but the centre is the attached glow's position (pVar +0x78) or 0.75 along the moby's up axis. @param moby the structure. |
| `suck_vortex_refract_draw.c` | 36 | Draws one refraction quad of the Suck Cannon vortex, turned toward the camera, pushed `offset` along that direction and rolled by `angle`. |
| `swingshot_cable_draw.c` | 4 | Draw callback that draws the swingshot's cable as a wavy textured strip from the claw to the weapon, twice with different widths and colors, with sparks and glows at the claw end. |
| `team_color_rgba.c` | 1 | Returns color i of the 3-byte team color table as a packed word with alpha 0x80. |
| `texture_tex0_get.c` | 1 | Returns the GS TEX0 word for a texture. |
| `texture_write_gs_regs_mp.c` | 1 | Writes the GS register values for one texture (TEX1, CLAMP, TEX0 and MIPTBP1) into a packet. |
| `transition_draw_overlay_mp.c` | 2 | Draws a black full-screen fade of strength D_001DA140 (0 to 1) over the frame. |
| `transition_draw_scene_mp.c` | 3 | The default render callback: draws the transition scene's parts as its flags select (sky, particles, extra passes), then the glow and depth blur effects when enabled. |
| `upload_texture_images.c` | 1 | Uploads textures from base to GS memory: first count entries (8-bit, 16-bit or 32-bit, chosen by the entry's pixel format) at consecutive blocks, then palettes more PSMT8H images from a second VRAM base. |

## `src/boot_elf/text/render/`

| File | Functions | What it has |
|---|---:|---|
| `append_sprite.c` | 6 | Appends a textured sprite at a fractional screen position to the current packet, clamping sampling to its texel rectangle. |
| `begin_dma_section.c` | 1 | Starts a section of the DMA chain: reserves a quadword for the tag that `dma_close_draw_section` fills in, and resets the texture upload state. |
| `do_gif_paging.c` | 1 | Ends that pass: fills the slot reserved at `sky_begin_packet_slot` with a side segment from `texture_upload_queue_flush` and `packet_add_texflush_tex0`, links it into the DMA chain and restores `vram_alloc_ptr`. |
| `draw_gradient_rect.c` | 1 | Draws a blended rectangle from (left, top) to (right, bottom) in screen pixels at the given depth, shading from colors[0] on the left to colors[1] on the right. |
| `draw_jittered_sprite_line.c` | 2 | Draws a row of count sprites starting at start and advancing by step, each jittered by up to scale on every axis and turned by a random angle. |
| `draw_rotated_quad.c` | 7 | Draws the texture described by the TEX0 value tex, texels 0 to (tw, th), as a half-transparent quad centered on (x, y) and rotated by ang radians. h is the half-size along the direction of ang and w the half-size across it. |
| `draw_rotated_sprite.c` | 4 | Stores a + b (x, y and z) in dst using the vector unit. |
| `draw_rounded_box.c` | 1 | Draws a flat panel with rounded left and right ends: the rectangle top..bottom by left..right, plus stepped strips reaching 4 pixels past each side. |
| `end_dma_section.c` | 1 | Closes the DMA chain section opened by `begin_dma_section`: appends the data the section needs after its drawing commands and writes link tags so that this data is transferred first, then the commands, then whatever follows. |
| `get_texture_tex0.c` | 20 | Returns the GS TEX0 value for texture texture_id, allocating video memory and queuing the pixel and palette upload on first use. |
| `gfx_build_frame_blit.c` | 1 | Builds the GIF packet at `gfx_frame_blit_packet` that draws the back buffer onto the screen as 16 vertical strips, 40 pixels wide each in progressive mode and 32 otherwise. |
| `gfx_init_buffers.c` | 1 | Sets up the frame, display and depth buffers for the given frame size and display rectangle, then builds the fixed GIF packets used for clearing, copying and fading the screen. |
| `gfx_put_display_env.c` | 1 | Sends the current display environment to the GS. |
| `gfx_put_draw_env.c` | 7 | Applies the first draw environment: appends a reference to it to the DMA chain when a chain is being built, and otherwise sends it at once. |
| `gfx_set_fill_color.c` | 1 | Sets the color of the full-screen fill packet (`gfx_clear_packet_ref`): red, green and blue, with alpha fixed at 0x80. |
| `gif_reference_prepared_packet.c` | 1 | Appends a reference to the prepared 3-quadword GIF packet `gs_preset_gif_packet_3qw_boot` at the write pointer (probably a preset of GS register state). |
| `gs_memory_alloc.c` | 3 | Rounds the graphics memory cursor up to a multiple of 0x2000 and advances it by size. |
| `image_loader_disable.c` | 5 | Sets the object's state to 8 and returns 1. |
| `image_loader_init.c` | 1 | Constructor of a file loader object: type 1, its vtable and six zeroed words. |
| `image_source_get_boot.c` | 1 | Returns a static two-word object (type 1 and a vtable), constructing it on first use. |
| `image_unpacker_get.c` | 1 | Returns unpack job `index` of four static ones, constructing them all on first use. |
| `image_unpacker_init.c` | 1 | Constructor of an unpack job object: type 1, its vtable and three zeroed words. |
| `image_unpacker_update.c` | 18 | Unpacks the job's source to its destination and sets state 2, or state 1 if there is no source. |
| `iop_dma_send.c` | 3 | Flushes the data cache and queues a DMA transfer of `length` bytes to IOP address `dst`, retrying until it is accepted. |
| `light_pieces_release.c` | 3 | Releases the pieces listed for one point light: passes each of the three runs in its buffer to the matching removal routine and empties the run. |
| `load_pif_as_psmt8h.c` | 1 | Uploads a paletted image (palette, pixels after it) to GS memory at the given texture and palette addresses and writes the texture register values for it to out. |
| `overlay_draw.c` | 7 | Draws the current overlay over the screen according to its state: message and confirmation boxes chosen by `save_card_step`, prompts, and boxes with a percentage from `gui_y_scale`. |
| `reset_draw_queues.c` | 1 | Zeroes the draw callback counts, the flags of the optional screen overlays and a few related frame globals. |
| `restore_draw_environment.c` | 1 | Switches drawing back to the normal draw environment, for example after rendering into a texture. |
| `set_up_vis_gif_viewer.c` | 2 | Like `texture_write_gs_regs`, but takes TEX0, MIPTBP1 and the mip level bits from the preset table `texture_preset_registers` (three words per texture) and not from a texture entry. |
| `shrub_build_texture_dma.c` | 3 | Appends the shrub texture uploads at the end of the DMA list and links them with DMA NEXT tags so that they run from the slot reserved at `shrub_texture_dma_slot`. |
| `sky_draw_begin.c` | 1 | Starts that pass: reserves a slot in the DMA chain, switches `vram_alloc_ptr` to `vram_alloc_base` and clears the first 8 bytes of each 16-byte record in the buffer of `sky_data`. |
| `sky_draw_shell.c` | 1 | Draws entry i of the header at `sky_data`, choosing the routine by its flag bit 0. |
| `sky_draw_shell_textured.c` | 2 | Draws one textured sky shell: visibility flags for its clusters are written to scratchpad 0x70003F00, then every cluster that is not culled and not fully off screen is transformed and appended to the DMA list. |
| `sky_draw_shells.c` | 1 | Advances and draws every entry of the header at `sky_data` (probably the sky shells), by the ticks since the last call, at most 2. |
| `texture_packets_setup.c` | 8 | Walks group_count groups of texture register blocks and rebuilds each block's GS registers, after mapping its texture index through remap. |
| `texture_write_gs_regs.c` | 2 | Writes the GS register values for one texture (TEX1, CLAMP, TEX0 and MIPTBP1) into packet. |
| `tfrag_build_texture_dma.c` | 4 | Derives the terrain renderer's constants from three distances in `tfrag_lod_distances`: stores them in 1/1024 fixed point in `tfrag_lod_distances_fixed` and fills the 16 floats at `tfrag_lod_blend_coefficients` with blend coefficients between them. |
| `transition_draw_overlay.c` | 9 | Draws the screen overlay: a spinning icon while the memory card is busy (state 15 or 16) and for 25 frames after, then a black fade of strength `transition_fade_opacity`. |

## `src/frontbin/render/`

| File | Functions | What it has |
|---|---:|---|
| `image_unpacker_update.c` | 11 | Returns 1. |
| `image_widget_set_image.c` | 5 | Returns a sprite color set with all four corners set to c. |
