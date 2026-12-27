# Cameras

The records are in [`camera.h`](../../include/structs/camera.h): `struct GameCamera` is the view of a player, and
`struct CameraUpdate` one camera that can be used.

## How it works

A view has up to 48 cameras (slots). Each has a type, a priority and a rule for when it may take over. Once a frame
`camera_manager_update` does this for the view:

1. `camera_track_hero_update` keeps what the cameras need to know of the hero: how far he moved, which way is down.
2. `camera_select` asks the current camera, then every slot, if it may take over (`camera_mode_eligible`: the type's own
   check, then the rule and the priority), switches with `camera_switch`, and runs the update function of the winner.
3. `camera_blend_step` moves from the old picture to the new one if the change asked for a blend.
4. `camera_shake_apply` adds up to three shakes, each with an amplitude that fades.
5. `camera_underwater_update` tests if the eye is under water, for the fog and the sound.
6. `camera_publish_view` builds the matrix and copies it for the drawing code. The fades of the screen are moved here
   too.

## Blends

| Mode | Function | How |
|---|---|---|
| 0 | `camera_blend_lerp` | in the world: from the old place to the new, while the old place goes along with the hero |
| 1, 2 | `camera_blend_orbit` | round the hero: yaw, pitch and distance change, so the camera does not cut through him |

`camera_blend_start` turns a running blend from one form to the other if a new request comes in the middle.

## The camera behind the hero

`camera_follow_update` is the camera of nearly all play. Each frame it takes the speed of the stick from the options, goes
along with the platform that the hero stands on, and then runs these steps: the settings (distance, height), the
motion of the point that it looks at, the arm, and the end of the frame, in which distance and heights spring back to
their normal values. `camera_follow_arm_update` turns the arm by the stick and shortens it when a wall is in the way.

Other code changes it by asking: `mission_camera_update` sets distance and heights for a mission each frame, and when
nothing asks any more the springs lead back.

**Volumes.** Camera volumes are placed boxes with settings. `camera_volumes_update` takes the one with the highest
priority that the hero is in.

## Other cameras

| Camera | Functions | Use |
|---|---|---|
| first person | `fps_cam_init`, `fps_cam_update` | L1 held, and aiming with the Flux Rifle |
| look | `camera_look_init`, `camera_look_update` | looking round |
| swing | `camera_swing_init`, `camera_swing_update` | on the swingshot and the grapple |
| rail | `rail_camera_setup`, `rail_camera_update` | follows a path beside the hero |
| flythrough | `camera_flythrough_start` | flies along a path when a level starts |
| ride | `ride_camera_update` | the scripted camera of a ride |
| scenes | `scene_apply_camera_key` | takes its place from the keys of the scene |

`main_loop`, the loop of the whole level, is in `camera_scripted_init.c` because the original has it in the same piece of
code as the scripted camera.

## Multiplayer

Up to four views run at once. `camera_update_all_mp` updates one after the other, and the names of its functions end in
`_mp`. A player on another console has no camera here.

## Code

`src/levels/shared/camera/` and `src/boot_elf/text/camera/`; see the [index](code/camera.md).
