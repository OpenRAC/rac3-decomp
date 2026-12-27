#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/effects/scene_engine_glow_draw.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/sound.h"
#include "structs/ui_types.h"
#include "structs/system_types.h"
#include "structs/stream.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BB3B8.c's earlier functions (tools/port_from_us.py) */
s32 play_movie(s32);


/* localdecomp:start func_003BDB18 */
extern u8 engine_glow_sprite_position[];
extern s32 engine_glow_sprite_color[];
extern f32 engine_glow_sprite_size[];
extern f32 engine_glow_sprite_camera_offset[];
extern void fx_billboard_draw(void *, s32, f32, f32);
/* Draw callback that renders the glow sprite whose position, color, size and offset toward the
   camera were stored by `scene_moby_add_engine_glow`. */
void scene_engine_glow_draw(void) {
    fx_billboard_draw(engine_glow_sprite_position, engine_glow_sprite_color[0], engine_glow_sprite_size[0], engine_glow_sprite_camera_offset[0]);
}
/* localdecomp:end func_003BDB18 */
