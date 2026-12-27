#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"


/* localdecomp:start func_L31_0034AA20 */

extern f32 vidcomic_thrower_turn_anim_speed;
extern f32 vidcomic_thrower_death_anim_speed;
extern f32 vidcomic_thrower_idle_anim_speed;
extern f32 vidcomic_thrower_throw_anim_speed;
extern s32 vidcomic_thrower_anim_blend_frames;
extern f32 vidcomic_thrower_hurt_anim_frame;
extern f32 vidcomic_thrower_hurt_anim_blend_frames;
extern s32 vidcomic_thrower_death_anim_blend_frames;
extern f32 vidcomic_thrower_death_anim_frame;
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Puts the throwing enemy into state arg and starts the matching animation and playback speed;
   hurt and dying states also push the animation on by one step. */
void vidcomic_thrower_set_state(struct Moby *moby, s32 state) {
    moby_set_state(moby, state, -1);
    switch (moby->state) {
    case 0:
        break;
    case 0x42:
        moby->anim_speed = 0.0f;
        break;
    case 1:
        if (moby->cur_seq != 6) {
            moby_anim_blend(moby, 6, vidcomic_thrower_death_anim_frame, vidcomic_thrower_death_anim_blend_frames);
        }
        moby->anim_speed = vidcomic_thrower_death_anim_speed;
        moby->anim_time += moby->anim_step;
        break;
    case 2:
        if (moby->cur_seq != 4) {
            moby_anim_blend(moby, 4, 0, (vidcomic_thrower_anim_blend_frames * 5 + 2) / 6);
        }
        moby->anim_speed = vidcomic_thrower_throw_anim_speed;
        break;
    case 3:
        if (moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, (vidcomic_thrower_anim_blend_frames * 5 + 2) / 6);
        }
        moby->anim_speed = vidcomic_thrower_idle_anim_speed;
        break;
    case 4:
        moby_anim_blend(moby, 5, vidcomic_thrower_hurt_anim_frame, vidcomic_thrower_hurt_anim_blend_frames);
        moby->anim_time += moby->anim_step;
        break;
    case 5:
        if (moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, (vidcomic_thrower_anim_blend_frames * 5 + 2) / 6);
        }
        moby->anim_speed = vidcomic_thrower_turn_anim_speed;
        break;
    }
}
/* localdecomp:end func_L31_0034AA20 */

/* localdecomp:start func_L31_0034ABB8 */
typedef struct {
    u8 pad[0x15C];
    s32 counter;
} VidcomicPieceLightVars;



extern s32 light_add(void *, s32, f32, f32);
extern s32 vidcomic_boss_piece_light_ids[] __attribute__((section(".sdata")));
__asm__(".extern D_L31_001DD2A8, 4");
extern s32 vidcomic_boss_piece_light_slots[] __attribute__((section(".sdata")));
__asm__(".extern D_L31_001DD2C8, 4");
extern s32 vidcomic_piece_light_color;
__asm__(".extern D_L31_001DD304, 4");
extern struct VidcomicLightArray vidcomic_light_array[];

/* Adds a blue point light at the moby, tints it, records it in the light table and remembers
   which slot belongs to piece idx. */
void vidcomic_add_piece_light(struct Moby *moby, s32 idx) {
    VidcomicPieceLightVars *vars;
    s32 light;
    s32 colour;
    struct VidcomicLightArray *entry;
    f32 r, g, b;

    vars = moby->pvar;
    light = light_add((u8 *)&moby->position, 0x4080FF, 10.5f, 0.0f);
    colour = vidcomic_piece_light_color;
    entry = &vidcomic_light_array[light];
    vidcomic_boss_piece_light_ids[vars->counter] = light;
    entry->unk_00 = (colour & 0xFF) * 0.0078125f;
    entry->unk_04 = ((colour >> 8) & 0xFF) * 0.0078125f;
    entry->unk_08 = ((colour >> 16) & 0xFF) * 0.0078125f;
    vidcomic_boss_piece_light_slots[idx] = vars->counter;
    vars->counter++;
}
/* localdecomp:end func_L31_0034ABB8 */
