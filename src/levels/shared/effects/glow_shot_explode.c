#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003E3DA8 */
#include "vu0.h"

extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance_xy(void *, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 game_mode_in_cutscene(void);
extern void light_remove(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 hero_position[];

/* Ends a shot with an explosion (a smaller one near the hero on level 20, and none there
   otherwise unless in a cutscene), frees its light, plays a sound and removes it. */
void glow_shot_explode(struct Moby *moby, struct GlowShotVars *vars) {
    vu0_v4 v;

    vec_set_length(&v, vars, -0.5f);
    vec_add_ba(&v, &moby->position, &v);
    if (level_current == 20 && vec_distance_xy(&moby->position, hero_position) < 32.0f) {
        explosion_spawn(&v, 0, 10, 6, 6, 6, 6, 0,
            moby->scale / moby->pclass->scale * 0.5f, 0.0f, 0.0f, 0.0f,
            0, 1, 0, 0, 0, 1, 0x210000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00,
            0xFF6430, 0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
    } else if (level_current != 20 || game_mode_in_cutscene() != 0) {
        explosion_spawn(&v, 0, 15, 12, 12, 12, 12, 1,
            moby->scale / moby->pclass->scale * 0.5f, 0.0f, 0.0f, 0.0f,
            1, 1, 1, 1, 0, 1, 0x210000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00,
            0xFF6430, 0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
    }
    if (vars->light_slot != -1) {
        light_remove(vars->light_slot);
    }
    vars->light_slot = -1;
    moby_play_sound(0, 0, moby);
    moby_remove(moby);
}
/* localdecomp:end func_L07_003E3DA8 */
