#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `particle_update_chain_link` in
 * src/levels/shared/particles/particle_update_fire_puff.c. Constants changed from PAL to NTSC-U:
 * 0.0288 -> 0.02.
 */
#include "vu0.h"
#include "structs/particles_types.h"
extern vu0_v4 D_L01_001E2A40_004647A8;

/* localdecomp:start func_L01_004647A8 */
extern vu0_v4 coll_resolved_position_us, coll_hit_normal_us;
/* Updates one link of a particle chain: applies the pull of the links behind it, gravity and
   world collision, holds it within reach of the link it hangs from and turns its sprite to face
   that link on screen. A flagged link fades out and is freed once nothing follows it. */
void particle_update_chain_link_us(Particle *particle) {
    extern void vec_set_length_us(void *,void *,f32);
    extern void vec_scale_us(void *,void *,f32);
    extern f32 vec_length_us(void *);
    extern s32 coll_sphere_push(void *,s32,s32,f32);
    extern void vec_reflect(void *,void *,void *);
    extern void particle_free_us(Particle *);
    extern void vec4_transform_us(void *,void *,void *);
    extern f32 fast_atan2_us(f32,f32);
    vu0_v4 position, delta, sum;
    ChainLinkData *data = &particle->data.chain_link;
    ChainLinkVars *prior;
    u8 *p;
    f32 distance, damping, gain, angle;
    s32 alpha;
    if (data->flags != 255) {
        if ((((u8)data->flags ^ 1) & 1)) {
            prior = 0;
            p = data->next;
            qzero(&sum);
            distance = 2.0f;
            damping = 0.15f;
            if (p) prior = (ChainLinkVars *)(p + 0x20);
            if (!data->collision) {
                while (p && !(*(unsigned long *)&prior->unk_18 & 0x1FFFF00000000UL)) {
                    vec_sub_ab(&position,p + 0x10,&particle->position);
                    vec_set_length_us(&position,&position,0.2f / (distance * distance));
                    distance += 1.0f;
                    damping *= 0.9990000128746033f;
                    vec_add_ab(&sum,&sum,&position);
                    p = prior->next;
                    if (p) prior = (ChainLinkVars *)(p + 0x20);
                }
            }
            damping = (0.15f - damping) + 1.0700000524520874f;
            if (!prior || !prior->collision) vec_add_ab(&data->velocity,&data->velocity,&sum);
            else vec_scale_us(&data->velocity,&data->velocity,0.5f);
            if (data->next) vec_scale_us(&data->velocity,&data->velocity,damping);
            else vec_scale_us(&data->velocity,&data->velocity,0.9700000286102295f);
            data->velocity.z -= 0.0199999996f;
            vec_add_ab(&position,&particle->position,&data->velocity);
        } else {
            position = particle->position;
        }
        if (data->anchor) {
            vec_sub_ba(&sum,&position,&data->anchor->position);
            if (fabs_asm(vec_length_us(&sum) - 0.15f) > 0.1f) {
                vec_set_length_us(&sum,&sum,0.15f);
                vec_add_ab(&position,&sum,&data->anchor->position);
            }
            if (coll_sphere_push(&position,0,0,0.15f)) {
                if (!data->collision) position = coll_resolved_position_us;
                else position = particle->position;
                data->collision = 1;
            } else data->collision = 0;
            if (data->collision) {
                vec_reflect(&data->velocity,&data->velocity,&coll_hit_normal_us);
                vec_scale_us(&data->velocity,&data->velocity,0.95f);
            } else {
                vec_sub_ba(&delta,&position,&particle->position);
                vec_add_ab(&data->velocity,&data->velocity,&delta);
                vec_scale_us(&data->velocity,&data->velocity,0.5f);
            }
            vec_sub_ba(&delta,&position,&particle->position);
            vec_add_ab(&data->velocity,&data->velocity,&delta);
            vec_scale_us(&data->velocity,&data->velocity,0.5f);
        }
        particle->position = position;
        if (data->flags & 2) {
            alpha = ((u32)particle->color >> 24) - 2;
            if (alpha > 0) particle->color = (particle->color & 0xFFFFFF) | (alpha << 24);
            else if (!data->next) {
                if (data->anchor) data->anchor->data.smoke_puff.end_color = 0;
                particle_free_us(particle);
                return;
            }
        }
    }
    if (data->anchor) {
        vec_sub_ab(&position,&data->anchor->position,&D_L01_001E2A40_004647A8);
        vec4_transform_us(&position,&position,(u8 *)&D_L01_001E2A40_004647A8 - 0x80);
        vec_scale_us(&position,&position,1.0f / position.w);
        vec_sub_ba(&delta,&particle->position,&D_L01_001E2A40_004647A8);
        vec4_transform_us(&delta,&delta,(u8 *)&D_L01_001E2A40_004647A8 - 0x80);
        vec_scale_us(&delta,&delta,1.0f / delta.w);
        vec_sub_ab(&position,&position,&delta);
        angle = fast_atan2_us(position.x,position.y);
        particle->spin = (s32)(angle * 128.0f / 3.1415927410125732f) - 32;
    }
}
/* localdecomp:end func_L01_004647A8 */
