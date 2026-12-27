# How a frame is drawn

The PS2 draws through chains of commands: the program writes a list for the DMA controller, which feeds the vector unit
VU1, and that sends triangles to the graphics chip (GS). Drawing code here mostly fills such lists.

## draw_frame

`draw_frame` (`src/boot_elf/text/moby/draw_moby_display.c`) draws one view. `draw_layer_flags` says which layers it draws:

| Bit | Layer | Functions |
|---|---|---|
| 0x01 | sky | `sky_draw_pass` |
| 0x02 | ground (tfrags) | `tfrag_draw` |
| 0x04 | large scenery (ties) | `tie_display_list_build` |
| 0x08 | small scenery (shrubs) | `front_shrubs_draw` |
| 0x10 | mobys | `moby_draw_all`; in a scene `draw_moby_display` |
| 0x20 | effects | draw callbacks, lens flare, decals, particles, blurs, target markers |
| 0x40 | tints and fades of the whole screen | `fill_screen_rgba` |
| 0x80 | GUI and HUD | `gui_draw_hooks`, `hud_widgets_draw`, `front_gui_draw_context` |
| 0x100 | the black bars of a scene | `update_letterbox` |

Normal play uses 0x100FF. The pause menu and scenes use others.

After it has sent the chain, the function does not wait for the whole picture. It waits until one layer has been read by
the DMA, then patches the textures of that layer for the next frame and goes on with the next.

## Draw callbacks

A moby whose look is more than its model asks for a callback in its update function, each frame anew. There are several
lists, and each runs at another place in the frame:

| List | When |
|---|---|
| early | after the ground, before the small scenery |
| before the mobys | after the small scenery |
| moby callbacks | after the mobys |
| effect callbacks (`draw_callback2_add`) | after the particles |
| late | after the blurs, last of the effects |

Beams, trails, glows, water and shields are drawn this way. They use a few helpers of
`src/levels/shared/effects/`: a textured quad that faces the camera, a ribbon through a list of points, a ring, a sphere.

## Visibility and detail

`occlusion_update` finds which parts of the level can be seen from the place of the camera, from data that was made ahead
of time. A moby also has a draw distance and a distance from which its simple model is used. `point_in_view` and
`sphere_frustum_classify` tell the game code if something is on the screen, so that it can leave out effects.

## Textures

The memory of the graphics chip is small, so textures are sent while the frame is drawn. The textures of each layer are
sent just before it is drawn, and the GUI has pages of its own (`hud_send_resident_bank`).

## Light and fog

Each moby has a light word (`Moby.light`) with its lights and its tint. `environment_apply_nearest_point` takes light and
fog from the nearest marked place of the level. `fog_apply` picks the colours of water when the camera is under it.
Dynamic lights are in a short list that weapons and explosions fill, and they are applied to the ground
(`tfrag_lights_apply`) and to mobys.

## Split screen

`split_screen_loop` draws two, three or four views one after the other, the one with the least work left first, then the
black lines between them.

## Code

`src/boot_elf/text/render/`, `src/levels/shared/render/`; see the [index](code/render.md).
