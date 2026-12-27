#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BD648.c's earlier functions */

extern u8 engine_glow_sprite_position[];
extern s32 engine_glow_sprite_color[];
extern f32 engine_glow_sprite_size[];
extern f32 engine_glow_sprite_camera_offset[];
/* localdecomp:start func_003BD760 */
extern void fx_billboard_draw(void *, s32, f32, f32);
/* Draw callback that renders the glow sprite whose position, color, size and offset toward the
   camera were stored by `scene_moby_add_engine_glow`. */
void scene_engine_glow_draw(void) {
    fx_billboard_draw(engine_glow_sprite_position, engine_glow_sprite_color[0], engine_glow_sprite_size[0], engine_glow_sprite_camera_offset[0]);
}
/* localdecomp:end func_003BD760 */
