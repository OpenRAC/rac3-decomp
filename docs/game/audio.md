# Sound

## The sound server

The second processor of the PS2 (the IOP) plays all sound with a library of its own. The game sends it orders through a
link: play this sound of this bank, set its volume, load a bank. `snd_Pump` runs often in the frame. It takes the answers,
calls the functions that waited for them and sends the next orders.

## Sounds

The game has a table of 52 sound slots ([`SoundSlot`](../../include/structs/sound.h)). `sound_play…` functions take a free slot and ask the server to play. The answer brings
a handle, and the slot goes from "starting" to "playing" (`sound_slot_start_callback`). Each frame `sound_update` works out
volume, side and pitch of each slot from the place of its owner and of the listener.

Every moby class has a table of sounds ([`MobyClassSound`](../../include/structs/moby.h)): near and far distance, volumes,
the range of the pitch, if it loops, and its number in a bank. Code plays "sound 2 of this class" with
`moby_play_sound`. The sounds of a sequence are played by the animation itself (`moby_play_triggers_until`).

`Moby.sound_slot` keeps a looping sound of the moby, and `moby_update_sound` starts, changes or stops it.

## Ambience

Unseen mobys make the sound of a place, and they are in `camera_scripted_init.c`: `ambient_sphere_update`,
`ambient_box_update` and others with different shapes, `ambient_box_random_update` for single sounds now and then, and
`reverb_box_update` for echo. `line_sound_*` plays a sound along a line, such as a river.

## Music

Music is streamed from the disc on its own channels. `music_request_track` asks for a track: it starts at once when
nothing plays, or it waits for the right moment. A change can fade across, or play a short piece between. Trigger boxes ask
for a track when the hero leaves them on one side (`music_box_trigger_update`).

## Speech

Speech lines are streamed as well, in the chosen language. Missions queue them (`mission_voice_queue_update`), and the
arena has an announcer with rules of when he may talk (`arena_announcer_update`).

## Code

`src/levels/shared/audio/`, `src/boot_elf/core/sound/`, `src/boot_elf/text/audio/`; see the [index](code/audio.md).
