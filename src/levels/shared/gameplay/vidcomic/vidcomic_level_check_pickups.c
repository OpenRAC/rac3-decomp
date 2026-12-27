#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/holostar_studios_clank_records.h"
#include "structs/globals_gameplay.h"

/* declared by functions of L30_00358618.c, which this file was cut from */
extern u8 story_flags[];

/* localdecomp:start func_L30_003586A8 */
typedef struct {
    u8 unk_00[0xE0];
    s32 token_group;
    s32 tokens_collected;
    s32 tokens_total;
    u8 *health_upgrade;
    u8 unk_F0[4];
    u8 *all_tokens_moby;
    u8 unk_F8[4];
    s32 checkpoint_group;
} VidcomicPickupVars;
extern s16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L30_001DF71C, 16");
extern s32 moby_group_total;
extern f32 vidcomic_pickup_reach;
__asm__(".extern D_L30_001DDAAC, 4");
extern vu0_v4 hero_position;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 D_001BBB18[][8];
extern u8 player_bolts[];
extern struct Hero hero;
extern s32 hero_health[];
extern f32 vec_distance(void *, void *);
extern s32 vidcomic_token_collected(void *, void *);
extern void vidcomic_collect_token(void *, void *);
extern s32 moby_is_triggered(void *);
extern void moby_set_triggered(void *, s32);
extern void vidcomic_help_show_once(s32, s32);
extern s32 vidcomic_health_upgrade_count(void);
extern s32 point_in_cuboid(void *, s32, s32);
extern s16 vidcomic_level_time(void *);

/* Per-frame interactions of the hero with a vid-comic level: collects tokens within reach,
   triggers a moby once all are collected, gives the level's health upgrade on touch and saves a
   checkpoint when the hero enters its cuboid. */
void vidcomic_level_check_pickups(struct Moby *controller) {
    VidcomicPickupVars *vars = controller->pvar;
    vu0_v4 hero_center;
    s16 *token_entry;
    s16 *checkpoint_entry;

    hero_center = hero_position;
    hero_center.z += 1.7f;
    token_entry = moby_groups[vars->token_group];
    while ((vars->token_group & 0xFF) != 0xFF && vars->token_group <= moby_group_total && token_entry != 0 && (token_entry[-1] >= 0 || token_entry == moby_groups[vars->token_group])) {
        struct Moby *m = moby_array + ((*(u16 *)token_entry & 0x7FFF) << 8);
        if (m == 0) break;
        if (vec_distance(&m->position, &hero_center) < vidcomic_pickup_reach) {
            if (vidcomic_token_collected(controller, m) == 0) {
                vidcomic_collect_token(controller, m);
            }
        }
        token_entry++;
    }
    if (vars->tokens_collected == vars->tokens_total && D_001BBB18[level_current][0] == 0 && vars->all_tokens_moby != 0) {
        if (moby_is_triggered(vars->all_tokens_moby) == 0) {
            moby_set_triggered(vars->all_tokens_moby, 1);
        }
    }
    if ((((story_flags[0x51] >> (level_current - 30)) ^ 1) & 1) && vars->health_upgrade != 0) {
        if (vec_distance(&hero_center, vars->health_upgrade + 0x10) < vidcomic_pickup_reach) {
            vidcomic_help_show_once(0xC68, 0x53);
            story_flags[0x51] |= 1 << (level_current - 30);
            hero_health[0] = vidcomic_health_upgrade_count() * 20.0f + 100.0f;
        }
    }
    if ((story_flags[0x51] >> (level_current - 30)) & 1) {
        moby_set_triggered(vars->health_upgrade, 1);
    }
    checkpoint_entry = moby_groups[vars->checkpoint_group];
    while ((vars->checkpoint_group & 0xFF) != 0xFF && vars->checkpoint_group <= moby_group_total && checkpoint_entry != 0 && (checkpoint_entry[-1] >= 0 || checkpoint_entry == moby_groups[vars->checkpoint_group])) {
        struct Moby *m = moby_array + ((*(u16 *)checkpoint_entry & 0x7FFF) << 8);
        struct Vidcomic3Vars *checkpoint_vars;
        if (m == 0) break;
        checkpoint_vars = m->pvar;
        if (checkpoint_vars->reached == 0 && point_in_cuboid(&hero_center, checkpoint_vars->cuboid, 0) != 0) {
            checkpoint_vars->reached = 1;
            player_bolts[0x74] = hero.vidcomic_ammo;
            player_bolts[0x76] = hero.vidcomic_weapon;
            player_bolts[0x75] = checkpoint_vars->number;
            *(s16 *)&((struct PlayerBolts *)player_bolts)->checkpoint_time = vidcomic_level_time(controller);
            player_bolts[0x77] = hero.vidcomic_flags;
        }
        checkpoint_entry++;
    }
}
/* localdecomp:end func_L30_003586A8 */

/* localdecomp:start func_L30_00358A18 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x78];
    long tex0;
    u8 pad80[0x8];
    long unk_88;
} VidcomicIrisQuad;

extern f32 camera_position[];
extern f32 vidcomic_iris_center[] __attribute__((section(".sdata")));
extern VidcomicIrisQuad vidcomic_iris_quad;
__asm__(".extern D_L30_001DDABC, 4");
__asm__(".extern D_L30_001DDAC4, 4");
__asm__(".extern D_L30_001DDB00, 4");
__asm__(".extern D_L30_001DDAC8, 4");
__asm__(".extern D_L30_001DDACC, 4");
extern f32 vidcomic_iris_depth_offset;
extern f32 vidcomic_iris_margin_scale;
extern f32 vidcomic_iris_aspect;
extern s32 vidcomic_outro_iris_texture;
extern s32 vidcomic_iris_mask_texture;
extern void vidcomic_view_bounds(f32 *, f32 *, f32 *, f32 *, f32);
extern void quad_set_rect(f32 *m, s32 a1, f32 a, f32 b, f32 c, f32 d, f32 e);
extern void fx_quad_set_colors(void *, s32, s32, s32, s32);
extern void fx_quad_set_render_state(void *);
extern long fx_tex0(s32);
extern f32 lerp(f32, f32, f32);
extern void fx_quad_draw(void *, void *, s32);
extern void packet_set_gs_register(s32, unsigned long);

typedef struct {
    /* 0x00 */ u8 pad_00[0xD0];
    /* 0xD0 */ f32 unk_D0;
    /* 0xD4 */ u8 unk_D4[0x68];
    /* 0x13C */ s32 iris_timer; /* Counts down while the iris opens */
} VidcomicLevelCheckPickupsVars;


/* Draw callback for the iris transition: draws a mask whose window shrinks from well outside the
   view to a small area around `vidcomic_iris_center` as pvars +0xD0 goes from 0 to 1. */
void vidcomic_iris_draw(struct Moby *controller) {
    VidcomicIrisQuad backdrop_quad;
    f32 bounds[4];
    f32 margin;
    f32 view_width;
    f32 amount;
    f32 x0, x1, x2, x3;
    VidcomicLevelCheckPickupsVars *vars = controller->pvar;

    margin = vidcomic_iris_margin_scale * (fabs_asm(hero.pos.y - camera_position[1]) - vidcomic_iris_depth_offset);
    vidcomic_view_bounds(&bounds[0], &bounds[1], &bounds[2], &bounds[3], 1.0f);
    view_width = bounds[1] - bounds[0];
    bounds[0] -= view_width;
    bounds[1] += view_width;
    bounds[2] = (bounds[2] + bounds[3]) * 0.5f - vidcomic_iris_aspect * (view_width * 1.5f);
    bounds[3] = (bounds[2] + bounds[3]) * 0.5f + vidcomic_iris_aspect * (view_width * 1.5f);
    amount = vars->unk_D0;
    quad_set_rect((f32 *)&vidcomic_iris_quad, 1, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
    fx_quad_set_colors(&vidcomic_iris_quad, ((s32)(amount * amount * 128.0f) << 24) | 0x808080, -1, -1, -1);
    fx_quad_set_render_state(&vidcomic_iris_quad);
    vidcomic_iris_quad.unk_88 = (0x8000L << 24) | 0x44;
    vidcomic_iris_quad.tex0 = fx_tex0(vidcomic_outro_iris_texture);
    x0 = lerp(bounds[0], vidcomic_iris_center[0] - margin, amount);
    x1 = lerp(bounds[1], vidcomic_iris_center[0] + margin, amount);
    x2 = lerp(bounds[2], vidcomic_iris_center[2] - vidcomic_iris_aspect * margin, amount);
    x3 = lerp(bounds[3], vidcomic_iris_center[2] + vidcomic_iris_aspect * margin, amount);
    quad_set_rect((f32 *)&vidcomic_iris_quad, 0, x0, x1, x3, x2, vidcomic_iris_center[1] - vidcomic_iris_depth_offset);
    fx_quad_draw(&vidcomic_iris_quad, 0, 0);
    quad_set_rect((f32 *)&backdrop_quad, 1, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
    fx_quad_set_colors(&backdrop_quad, 0x80808080, -1, -1, -1);
    fx_quad_set_render_state(&backdrop_quad);
    backdrop_quad.unk_88 = (0x8000L << 24) | 0x4A;
    backdrop_quad.tex0 = fx_tex0(0x16);
    packet_set_gs_register(0x47, 0x31001);
    quad_set_rect((f32 *)&backdrop_quad, 0, bounds[0], bounds[1], bounds[3], bounds[2], vidcomic_iris_center[1] - vidcomic_iris_depth_offset);
    fx_quad_draw(&backdrop_quad, 0, 0);
    fx_quad_set_colors(&vidcomic_iris_quad, 0x80808080, -1, -1, -1);
    vidcomic_iris_quad.tex0 = fx_tex0(vidcomic_iris_mask_texture);
    fx_quad_draw(&vidcomic_iris_quad, 0, 0);
    fx_quad_set_colors(&backdrop_quad, 0x80000000, -1, -1, -1);
    backdrop_quad.unk_88 = (0x8000L << 24) | 0x54;
    packet_set_gs_register(0x47, 0x53001);
    fx_quad_draw(&backdrop_quad, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L30_00358A18 */

/* localdecomp:start func_L30_00358DA8 */

__asm__(".extern D_L30_001DDAD0, 4");
__asm__(".extern D_L30_001DDB04, 4");
__asm__(".extern D_L30_001DDAC0, 4");
__asm__(".extern D_L30_001DDACC, 4");
extern s32 vidcomic_intro_iris_frames;
extern f32 vidcomic_intro_iris_size_scale;
extern f32 vidcomic_intro_iris_depth_offset;

/* Draw callback for the start of a vid-comic level: an iris that opens from the middle of the
   screen as the countdown at pvars +0x13C runs out. */
void vidcomic_start_iris_draw(struct Moby *controller) {
    VidcomicIrisQuad backdrop_quad;
    Vec4f bounds;
    f32 progress;
    f32 center_x, center_z, size;
    VidcomicIrisQuad *mask_quad;
    struct Hero *ratchet;

    progress = 1.0f - (f32)((VidcomicLevelCheckPickupsVars *)controller->pvar)->iris_timer / (f32)vidcomic_intro_iris_frames;
    vidcomic_view_bounds(&bounds.x, &bounds.y, &bounds.z, &bounds.w, 1.5f);
    size = vidcomic_intro_iris_size_scale * (bounds.y - bounds.x) * progress;
    center_x = (bounds.x + bounds.y) * 0.5f;
    center_z = (bounds.z + bounds.w) * 0.5f;
    quad_set_rect((f32 *)&backdrop_quad, 1, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
    fx_quad_set_colors(&backdrop_quad, 0x80808080, -1, -1, -1);
    fx_quad_set_render_state(&backdrop_quad);
    backdrop_quad.unk_88 = 0x800000004AL;
    backdrop_quad.tex0 = fx_tex0(0x16);
    packet_set_gs_register(0x47, 0x31001);
    ratchet = &hero;
    quad_set_rect((f32 *)&backdrop_quad, 0, bounds.x, bounds.y, bounds.w, bounds.z, ratchet->pos.y - vidcomic_intro_iris_depth_offset);
    fx_quad_draw(&backdrop_quad, 0, 0);
    mask_quad = &vidcomic_iris_quad;
    fx_quad_set_render_state(mask_quad);
    quad_set_rect((f32 *)mask_quad, 1, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
    quad_set_rect((f32 *)mask_quad, 0, center_x - size * 0.5f, center_x + size * 0.5f, center_z + size * 0.5f, center_z - size * 0.5f, ratchet->pos.y - vidcomic_intro_iris_depth_offset);
    fx_quad_set_colors(mask_quad, 0x80808080, -1, -1, -1);
    mask_quad->unk_88 = 0x8000000044L;
    mask_quad->tex0 = fx_tex0(vidcomic_iris_mask_texture);
    fx_quad_draw(mask_quad, 0, 0);
    fx_quad_set_colors(&backdrop_quad, 0x80000000, -1, -1, -1);
    backdrop_quad.unk_88 = 0x8000000054L;
    packet_set_gs_register(0x47, 0x53001);
    fx_quad_draw(&backdrop_quad, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L30_00358DA8 */
