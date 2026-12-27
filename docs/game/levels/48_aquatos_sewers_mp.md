# Aquatos Sewers (multiplayer) (level 48)

A multiplayer map in the sewers of Aquatos.

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/48_aquatos_sewers_mp/` (3 files: vehicles 3).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 2366 | `water_plane_update_sewers` | 1 | Update of the sewers' water plane (the same code as the campaign levels' water surface): hooks it on the first frame (water_plane_init_sewers), eases the scroll offsets of its layers (`water_plane_scroll_offsets`) with the camera's movement and a drift, bobs the height with a sine of the frame counter and queues water_plane_draw_sewers as a draw callback (the third list when `layered_water_uses_list3` says so). @param moby the plane. |

## How the parts work

### Vehicles

`vehicles/water_plane_draw_sewers.c`:

- `water_plane_draw_sewers`: Draw callback of the sewers' water plane (from `layered_water_draw`, shared by 18
  single-player levels): a strip of 6 quads in front of the camera, then up to pVar +0x14 layers of a 60-vertex disc
  around the camera, textured by layer (+0x1C + 100 + j) and scrolled by `water_plane_scroll_offsets`, fading with the
  camera's height above the plane.

`vehicles/water_plane_init_sewers.c`:

- `water_plane_init_sewers`: First-frame set-up of the sewers' water plane: state 1, draw distance 0xFF, doubles the
  layer count (pVar +0x14, capped at 4; 1 in level 0x30 with 3 or more players), limits the tile size to 32, gives
  each layer a random scroll offset, clears +0x4C and remembers the camera position. @param moby the plane @param vars
  its var block.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 6842, 6843, 6844, 6845, 6846, 6847, 6848, 6849, 6898, 6921 | `pickup_update` | 2, 1, 1, 2, 1, 2, 1, 2, 3, 2 |
| 8030 | `check_moby_update` | 5 |
| 3262 | `mp_node_update` | 2 |
| 7215, 7217 | `ctf_flag_update` | 1, 1 |
| 4202 | `mp_match_controller_update` | 1 |
