#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_push_hero_out.h"
#include "structs/hero.h"

/* localdecomp:start func_L31_003473F0 */
#include "vu0.h"


extern struct Hero hero;
extern f32 coll_hit_point_vidcomic_l31 __attribute__((section(".data")));
extern s32 vidcomic_spawner_frame_counter;
extern f32 D_L31_001DCFDC_003473F0;
__asm__(".extern D_L31_001DCFDC_003473F0, 4");
extern f32 D_L31_001DCFE0_003473F0;
__asm__(".extern D_L31_001DCFE0_003473F0, 4");
extern f32 D_L31_001DCFE4_003473F0;
__asm__(".extern D_L31_001DCFE4_003473F0, 4");
extern s32 D_L31_001DCFE8_003473F0;
__asm__(".extern D_L31_001DCFE8_003473F0, 4");
extern f32 D_L31_001DCFF0_003473F0;
__asm__(".extern D_L31_001DCFF0_003473F0, 4");
extern f32 moby_target_size(u8 *);
extern f32 lerp(f32, f32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Keeps the hero from overlapping an upright body at pos (height a, half-width tapering from b):
   pushes him along x, stopping at walls, at most once per frame. */
void vidcomic_push_hero_out(vu0_v4 *pos, f32 height, f32 base_width) {
    vu0_v4 ray_from;
    vu0_v4 ray_to;
    f32 hero_z;
    f32 overlap_z;
    f32 radius;
    f32 push;

    radius = moby_target_size((u8 *)hero.body_moby);
    hero_z = hero.pos.z;
    if (hero_z + radius < pos->z) {
        return;
    }
    if (pos->z + height < hero_z) {
        return;
    }
    overlap_z = (hero_z < pos->z) ? pos->z : hero_z;
    radius = lerp(base_width, 0.0f, (overlap_z - pos->z) / height);
    if (radius + D_L31_001DCFDC_003473F0 < fabs_asm(pos->x - hero.pos.x)) {
        return;
    }
    if ((0.0f < hero.intended_vel.x && hero.pos.x < pos->x) ||
        (hero.intended_vel.x < 0.0f && pos->x < hero.pos.x)) {
        hero.carry_accum.x -= hero.intended_vel.x;
    }
    ray_from = *pos;
    ray_from.z += D_L31_001DCFE0_003473F0;
    ray_to = ray_from;
    if (hero.pos.x < pos->x) {
        push = (0.0f < (pos->x - radius - D_L31_001DCFDC_003473F0 - hero.pos.x)) ? 0.0f : (pos->x - radius - D_L31_001DCFDC_003473F0 - hero.pos.x);
        ray_to.x -= radius + (D_L31_001DCFDC_003473F0 + D_L31_001DCFDC_003473F0);
        if (coll_line(&ray_from, &ray_to, 2, hero.body_moby, 0)) {
            push = ((coll_hit_point_vidcomic_l31 - hero.pos.x + D_L31_001DCFDC_003473F0) < push) ? push : (coll_hit_point_vidcomic_l31 - hero.pos.x + D_L31_001DCFDC_003473F0);
        }
        ray_from.z += D_L31_001DCFE4_003473F0 - D_L31_001DCFE0_003473F0;
        ray_to.z = ray_from.z;
        if (coll_line(&ray_from, &ray_to, 2, hero.body_moby, 0)) {
            push = ((coll_hit_point_vidcomic_l31 - hero.pos.x + D_L31_001DCFDC_003473F0) < push) ? push : (coll_hit_point_vidcomic_l31 - hero.pos.x + D_L31_001DCFDC_003473F0);
        }
        push = (push < 0.0f) ? push : 0.0f;
    } else {
        push = ((pos->x + radius + D_L31_001DCFDC_003473F0 - hero.pos.x) < 0.0f) ? 0.0f : (pos->x + radius + D_L31_001DCFDC_003473F0 - hero.pos.x);
        ray_to.x += radius + (D_L31_001DCFDC_003473F0 + D_L31_001DCFDC_003473F0);
        if (coll_line(&ray_from, &ray_to, 2, hero.body_moby, 0)) {
            push = (push < (coll_hit_point_vidcomic_l31 - hero.pos.x - D_L31_001DCFDC_003473F0)) ? push : (coll_hit_point_vidcomic_l31 - hero.pos.x - D_L31_001DCFDC_003473F0);
        }
        ray_from.z += D_L31_001DCFE4_003473F0 - D_L31_001DCFE0_003473F0;
        ray_to.z = ray_from.z;
        if (coll_line(&ray_from, &ray_to, 2, hero.body_moby, 0)) {
            push = (push < (coll_hit_point_vidcomic_l31 - hero.pos.x - D_L31_001DCFDC_003473F0)) ? push : (coll_hit_point_vidcomic_l31 - hero.pos.x - D_L31_001DCFDC_003473F0);
        }
        push = (0.0f < push) ? push : 0.0f;
    }
    if (vidcomic_spawner_frame_counter != D_L31_001DCFE8_003473F0) {
        D_L31_001DCFE8_003473F0 = vidcomic_spawner_frame_counter;
        hero.pos.x += push / (D_L31_001DCFF0_003473F0 * 50.0f);
    }
}
/* localdecomp:end func_L31_003473F0 */
