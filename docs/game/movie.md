# Videos and scenes

The game tells its story in two ways.

## Videos

A video is an MPEG file on the disc. `movie_play` takes memory for its buffers and runs `movie_play_loop`:

1. It reads the stream from the disc into a ring.
2. It splits picture and sound. The picture goes to a thread of its own (`video_dec_thread`), which gives it to the
   decoder chip of the PS2 (the IPU).
3. Finished pictures wait in a queue and are sent to the screen at the right time (`movie_vblank_handler`).
4. The sound goes to the second processor in pieces (`movie_audio_send`).

The library that decodes MPEG is in `src/boot_elf/core/mpeg/`.

## Scenes

A scene uses the models of the game, and game mode 2 runs it. `scripted_scene_update` reads the keys of the scene for each
frame, poses every moby in it, moves the camera (`scene_apply_camera_key`), loads the next part from the disc and looks for
the button that skips it. `cutscene_trigger_update` starts most of them, behind a fade.

A level adds its own effects to a scene in a function named `<level>_cutscene_update` or `<level>_scene_update`: it finds
mobys of the scene by class and gives them glows, sparks or a drawn screen. The pictures on screens and holograms in a
scene are quads set up by `cutscene_screen_setup`, with noise on top.

`hide_in_cutscene_update` is the update of things that must not be seen in a scene. Subtitles are drawn last
(`draw_subtitles`).

## Code

`src/boot_elf/text/movie/`, `src/levels/shared/movie/`; see the [index](code/movie.md).
