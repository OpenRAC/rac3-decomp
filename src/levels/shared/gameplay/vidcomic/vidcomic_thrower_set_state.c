#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} Vec_00349D18;
typedef struct {
    u8 pad[0x68];
    Vec_00349D18 *w68;
} Obj_00349D18;

extern f32 vidcomic_target_height_margin;
extern float vidcomic_hazard_damage;
extern float vidcomic_hazard_radius;
extern u8 zero_vector_vidcomic_boss[8];
extern void vidcomic_ball_damage(s32, u8 *, s32, s32, s32, s32, float, float);

/* localdecomp:start func_L31_0034AA20 */
typedef struct {
    u8 pad0[0x20];
    u8 state;           /* 0x20 */
    u8 pad21[0x43 - 0x21];
    u8 anim;            /* 0x43 */
    f32 f44;
    f32 f48;
    f32 f4C;
} VidcomicThrowerSetStateMoby;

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
void vidcomic_thrower_set_state(VidcomicThrowerSetStateMoby *moby, s32 state) {
    moby_set_state(moby, state, -1);
    switch (moby->state) {
    case 0:
        break;
    case 0x42:
        moby->f48 = 0.0f;
        break;
    case 1:
        if (moby->anim != 6) {
            moby_anim_blend(moby, 6, vidcomic_thrower_death_anim_frame, vidcomic_thrower_death_anim_blend_frames);
        }
        moby->f48 = vidcomic_thrower_death_anim_speed;
        moby->f44 += moby->f4C;
        break;
    case 2:
        if (moby->anim != 4) {
            moby_anim_blend(moby, 4, 0, (vidcomic_thrower_anim_blend_frames * 5 + 2) / 6);
        }
        moby->f48 = vidcomic_thrower_throw_anim_speed;
        break;
    case 3:
        if (moby->anim != 1) {
            moby_anim_blend(moby, 1, 0, (vidcomic_thrower_anim_blend_frames * 5 + 2) / 6);
        }
        moby->f48 = vidcomic_thrower_idle_anim_speed;
        break;
    case 4:
        moby_anim_blend(moby, 5, vidcomic_thrower_hurt_anim_frame, vidcomic_thrower_hurt_anim_blend_frames);
        moby->f44 += moby->f4C;
        break;
    case 5:
        if (moby->anim != 1) {
            moby_anim_blend(moby, 1, 0, (vidcomic_thrower_anim_blend_frames * 5 + 2) / 6);
        }
        moby->f48 = vidcomic_thrower_turn_anim_speed;
        break;
    }
}
/* localdecomp:end func_L31_0034AA20 */

/* localdecomp:start func_L31_0034ABB8 */
typedef struct {
    u8 pad[0x15C];
    s32 n;
} VidcomicPieceLightVars;

typedef struct {
    u8 pad[0x10];
    u8 pos[0x58];
    VidcomicPieceLightVars *vars;
} VidcomicPieceLightMoby;

typedef struct {
    f32 r;
    f32 g;
    f32 b;
    u8 pad[0x14];
} VidcomicPieceLight;

extern s32 light_add(void *, s32, f32, f32);
extern s32 vidcomic_boss_piece_light_ids[] __attribute__((section(".sdata")));
__asm__(".extern D_L31_001DD2A8, 4");
extern s32 vidcomic_boss_piece_light_slots[] __attribute__((section(".sdata")));
__asm__(".extern D_L31_001DD2C8, 4");
extern s32 vidcomic_piece_light_color;
__asm__(".extern D_L31_001DD304, 4");
extern VidcomicPieceLight vidcomic_light_array[];

/* Adds a blue point light at the moby, tints it, records it in the light table and remembers
   which slot belongs to piece idx. */
void vidcomic_add_piece_light(VidcomicPieceLightMoby *moby, s32 idx) {
    VidcomicPieceLightVars *vars;
    s32 light;
    s32 colour;
    VidcomicPieceLight *entry;
    f32 r, g, b;

    vars = moby->vars;
    light = light_add(moby->pos, 0x4080FF, 10.5f, 0.0f);
    colour = vidcomic_piece_light_color;
    entry = &vidcomic_light_array[light];
    vidcomic_boss_piece_light_ids[vars->n] = light;
    entry->r = (colour & 0xFF) * 0.0078125f;
    entry->g = ((colour >> 8) & 0xFF) * 0.0078125f;
    entry->b = ((colour >> 16) & 0xFF) * 0.0078125f;
    vidcomic_boss_piece_light_slots[idx] = vars->n;
    vars->n++;
}
/* localdecomp:end func_L31_0034ABB8 */
