#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/math/scene_pool_pick_random.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3BE068.c's earlier functions */
extern s32 scene_pool_skip_index;
extern s32 scene_pool_count;
extern void scene_pool_clear_used(void);

typedef struct { u8 pad[0x64]; s32 f64; } SceneCurrentState;
extern SceneCurrentState D_16C580_003BE0F0;
extern u8 scene_pool_used[1];
extern s32 scene_pool_list[2];
extern s32 rand_below(s32);
/* localdecomp:start func_003BE0F0 */
/* from frontbin's func_003BDD38 (its twin) */
__asm__(".extern D_001D8CF8, 4");
__asm__(".extern D_001D8CFC, 4");
/* Picks a random scene from the list that has not been used yet and whose index differs from the
   current scene number, marks it used and returns it. The marks are cleared first when every
   entry other than the skipped one has been used. */
s32 scene_pool_pick_random(void) {
    s32 i;
    s32 pick;
    s32 current_scene;
    u8 *used;
    used = scene_pool_used;
    for (i = 0; i < scene_pool_count; i++) {
        if (i != scene_pool_skip_index && *(u8 *)(i + (s32)used) == 0) break;
    }
    if (i == scene_pool_count) scene_pool_clear_used();
    current_scene = D_16C580_003BE0F0.f64;
    do {
        pick = rand_below(scene_pool_count);
    } while (pick == current_scene || *(u8 *)(pick + (s32)used) != 0);
    *(u8 *)(pick + (s32)used) = 1;
    return scene_pool_list[pick];
}
/* localdecomp:end func_003BE0F0 */
