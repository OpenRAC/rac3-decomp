# Tour: one jump

This page follows one press of the Cross button until Ratchet jumps on the screen. It shows how the big parts work
together. The functions are those of the single-player levels.

## 1. The frame starts

The level's program runs `main_loop` (`src/levels/shared/camera/camera_scripted_init.c`). Each round of its `while` is one
frame. A `switch` over `game_mode_current` picks what the frame does. In normal play the mode is 0, so the frame calls
`pads_update_all` and then `gameplay_update`.

## 2. The button

`pads_update_all` reads the controllers. For each pad the game keeps which buttons are held and which were pressed in
this frame, and a short history of past frames, so that code can ask "was Cross pressed in the last few frames?"
(`pad_pressed_within`).

## 3. The rest of the world

`gameplay_update` (`src/levels/shared/gameplay/gameplay_update.c`) first looks at the buttons that open a menu. If none
does, it runs the world in a fixed order:

1. `moby_update_all` calls the update function of every moby. The hero's body is a moby too, but his code is not in its
   update function.
2. `hero_tick` runs the hero.
3. `particle_update_all` moves the particles.
4. `camera_manager_update` moves the camera.
5. Sound, lights, the HUD, the GUI and the help messages follow.

So a moby sees the hero where he was in the frame before, and the camera sees him where he is now.

## 4. The hero decides to jump

`hero_tick` advances the animation, then `hero_update` runs the current state and moves the hero: `hero_update_state` is
one large `switch` over his state. After that the hero looks for ledges, rails and zip lines, and `hero_transitions` asks
if something should change the state. It sees that Cross was pressed while the hero stands or walks, and calls
`hero_change_state` with the number of a jump. The numbers are in [`hero_state.h`](../../include/enums/hero_state.h):
`HERO_STATE_JUMP` is 7.

`hero_change_state` stores the old state, sets the vertical speed and gravity of the jump and starts its animation with
`moby_anim_blend`.

## 5. The hero is in the air

In the next frames the jump's branch of `hero_update_state` adds gravity to the speed, steers with the stick and tests
the way ahead with the collision code. When the feet meet the ground, `hero_transitions` picks a landing state.

## 6. The picture

After the update, `main_loop` draws the frame with `draw_frame`. It works through layers: sky, ground, scenery, mobys,
effects, GUI and fades ([render.md](render.md)). The hero is drawn with the mobys, in the pose that his animation has in
this frame.

## 7. The end of the frame

`frame_end_paced` waits for the picture to be shown. If the work took too long, it changes the pacing, so that the game
runs at half the picture rate until it is fast enough again. Then `game_mode_apply` switches the game mode if something
asked for it, and the next frame starts.

## Where to go next

- What else a frame can be: [gameplay.md](gameplay.md).
- All about the hero's states: [hero.md](hero.md).
- What a moby is: [mobys.md](mobys.md).
