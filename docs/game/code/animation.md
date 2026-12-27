# Code index: animation

Every file with functions of this system, with one line about the main function of each. How the system works is in
[mobys.md](../mobys.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/animation/`

| File | Functions | What it has |
|---|---:|---|
| `anim_frame_reached.c` | 24 | Whether the moby's animation passed frame on the last tick (never while it blends), in 1/4096ths of a frame. |
| `build_pose_frame_mp.c` | 1 | Builds a one-frame animation pose in out from the joints in a negative-terminated list (read from entry 1): rotations first, followed by extra_rotations identity rotations, then the scales that are not 1 and the translations that differ from the class's joint offsets. |
| `joint_layer_scale_by_flag.c` | 1 | from rac2-decomp's func_L06_003660F0 |
| `soldier_bot_draw_joint_glows.c` | 3 | Draws callback for two glows on the torso, each only while it faces the viewpoint (`view_position_daxx`); color and strength follow the square of the facing dot product. |

## `src/boot_elf/text/animation/`

| File | Functions | What it has |
|---|---:|---|
| `knockback_pick_anim.c` | 1 | Picks at random one of the moby's animation sequences tagged with the knockback type key and reads its parameters, with some random spread on the speeds. |
| `set_animation_parameter.c` | 1 | the copy of `set_animation_parameter_copy` |
