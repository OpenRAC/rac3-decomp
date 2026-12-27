#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003D7048 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero;
extern s32 level_current;
extern u8 annihilation_alt_scale_flag[];
extern f32 shock_trap_alt_damage;
extern f32 shock_trap_damage_by_level[];
extern s32 zero_vector;
__asm__(".extern D_L07_001D66B0, 16");
__asm__(".extern D_001D545C, 4");
__asm__(".extern D_0014275B, 16");
__asm__(".extern D_L07_001DA978, 4");
/* Update for a flipping electric floor trap. It flips over between hidden (state 1) and live
   (state 2) as pvars byte 8 requests; while live it draws the shock rings, throws sparks and
   damages a hero standing on it. */
void shock_trap_update(struct Moby *moby) {
    extern void shock_trap_init(struct Moby *);
    extern void moby_set_state(void *, s32, s32);
    extern s32 moby_state_entered(void *);
    extern void moby_play_sound(s32, s32, void *);
    extern void draw_callback2_add(void (*)(void *), void *);
    extern void shock_trap_draw(void *);
    extern s32 rand_below(s32);
    extern void shock_trap_spark_point(void *, void *, s32);
    extern void shock_trap_sparks_spawn(void *);
    extern f32 dist2_xy(void *, void *);
    extern s32 challenge_mode_active(void);
    extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
    extern void class_sounds_stop(s32, void *);
    extern f32 cosine_ease(f32, f32, f32);
    extern void moby_update_bounds(void *);
    vu0_v4 spark_position;
    struct ShockTrapVars *pvars;
    struct Hero *ratchet;
    shock_trap_init(moby);
    pvars = moby->pvar;
    switch (moby->state) {
    case 0: break;
    case 1:
        if (pvars->unk_08 == 2) moby_set_state(moby, 4, -1);
        break;
    case 2:
        if (moby_state_entered(moby)) moby_play_sound(1, 4, moby);
        if (moby->in_view) {
            draw_callback2_add(shock_trap_draw, moby);
            if (rand_below(10) == 0) {
                shock_trap_spark_point(moby, &spark_position, rand_below(12));
                shock_trap_sparks_spawn(&spark_position);
            }
        }
        if (dist2_xy(&moby->position, &hero.pos) < 9.0f) {
            ratchet = &hero;
            if (fabs_asm(moby->position.z - ratchet->pos.z) < 0.75f) {
            f32 damage;
            s32 level;
            if (challenge_mode_active()) {
                level = level_current;
                if (level == 7 && annihilation_alt_scale_flag[0]) damage = shock_trap_alt_damage;
                else damage = shock_trap_damage_by_level[level];
            } else damage = 1.0f;
            damage_queue_add(ratchet->body_moby, moby, 1,
                              &zero_vector, &zero_vector, damage);
        }
        }
        if (pvars->unk_08 == 1) {
            class_sounds_stop(1, moby);
            moby_set_state(moby, 5, -1);
        }
        break;
    case 3: break;
    case 4:
        if (moby_state_entered(moby)) moby_play_sound(0, 4, moby);
        pvars->unk_14 += 0.012f;
        if (pvars->unk_14 >= 1.0f) {
            pvars->unk_14 = 1.0f;
            class_sounds_stop(0, moby);
            moby_set_state(moby, 2, -1);
        }
        moby->rotation.x = cosine_ease(3.1415927f, 0.0f, pvars->unk_14);
        ((struct Moby *)pvars->child)->rotation.x = moby->rotation.x;
        moby_update_bounds(pvars->child);
        break;
    case 5:
        if (moby_state_entered(moby)) moby_play_sound(0, 4, moby);
        pvars->unk_14 -= 0.012f;
        if (pvars->unk_14 <= 0.0f) {
            pvars->unk_14 = 0.0f;
            class_sounds_stop(0, moby);
            moby_set_state(moby, 1, -1);
        }
        moby->rotation.x = cosine_ease(3.1415927f, 0.0f, pvars->unk_14);
        ((struct Moby *)pvars->child)->rotation.x = moby->rotation.x;
        moby_update_bounds(pvars->child);
        break;
    }
}
/* localdecomp:end func_L07_003D7048 */

/* localdecomp:start func_L07_003D7350 */
extern u8 shock_ring_tables_built;
__asm__(".extern D_L07_001DE890, 1");
extern s32 shock_ring_core_colours[];
extern s32 shock_ring_glow_colours[];
extern f32 shock_ring_uvs[][2];

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ f32 unk_24;
} ShockTrapUpdateModel;

/* On the first frame builds the index, color and texture coordinate tables shared by the ring
   strips (once), spawns the trap's second half (class 0x1D2D) and resets the trap. */
void shock_trap_init(struct Moby *moby)
{
    extern struct ShockTrapChild *moby_spawn(s32, s32);
    extern void moby_update_bounds(void *);
    extern void shock_trap_reset(struct Moby *);
    struct ShockTrapVars *pvars;
    struct ShockTrapChild *child;
    s32 i;
    if (moby->state == 0) {
        pvars = moby->pvar;
        if (!shock_ring_tables_built) {
            for (i = 0; i < 96; i++) {
                shock_ring_core_colours[i] = -1;
                shock_ring_glow_colours[i] = 0x20FF8000;
                shock_ring_uvs[i][0] = (i & 2) >> 1;
                shock_ring_uvs[i][1] = i & 1;
            }
            shock_ring_tables_built = 1;
        }
        child = moby_spawn(0x1D2D, 0x80);
        if (child) {
            ShockTrapUpdateModel *model = child->model;
            child->unk_31 = 1;
            child->draw_dist = moby->draw_dist;
            child->update_dist = moby->update_dist;
            child->light = moby->light;
            child->unk_2C = model->unk_24 * 1.6f;
            child->position = moby->position;
            child->rotation = moby->rotation;
            moby_update_bounds(child);
        }
        pvars->child = child;
        pvars->unk_04 = shock_trap_reset;
        shock_trap_reset(moby);
    }
}
/* localdecomp:end func_L07_003D7350 */

/* localdecomp:start func_L07_003D74A0 */
extern f32 cosine_ease(f32, f32, f32);
extern void moby_update_bounds(void *);
extern void class_sounds_stop(s32, void *);
extern void moby_set_state(void *, s32, s32);

/* Resets the trap: flip progress 0 (angle pi on both halves), sounds stopped, requested stage 1
   and state 1. */
void shock_trap_reset(struct Moby *moby) {
    struct ShockTrapVars *pvars = moby->pvar;
    f32 angle;

    *(s32 *)&pvars->unk_14 = 0;
    angle = cosine_ease(3.1415927f, pvars->unk_14, pvars->unk_14);
    moby->rotation.x = angle;
    ((struct Moby *)pvars->child)->rotation.x = angle;
    moby_update_bounds(pvars->child);
    class_sounds_stop(1, moby);
    pvars->unk_08 = 1;
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L07_003D74A0 */

/* localdecomp:start func_L07_003D7520 */
#include "vu0.h"
/* Writes to out_ one of the trap's spark points: indices 0 to 5 lie on a ring of radius 1.2, 6
   and up on a ring of radius 2.5, both 0.45 above the trap. */
void shock_trap_spark_point(void *moby_ptr,void *out_position,s32 point_index) {
    struct Moby *moby = moby_ptr;
    vu0_v4 *out = out_position;
    extern f32 angle_wrap_front(f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    vu0_v4 offset;
    s32 ring;
    u8 segment;
    f32 angle, radius, base, step;
    step=0.5235988f;
    if(point_index>=6) { segment=point_index-6;ring=1; }
    else { segment=point_index;ring=0; }
    base=(f32)segment;
    base+=base;
    base+=(f32)ring;
    angle=angle_wrap_front(moby->rotation.z+step*base);
    radius=1.2f;
    if(ring) radius=2.5f;
    offset.x=fast_cos(angle)*radius;
    offset.y=fast_sin(angle)*radius;
    offset.z=0;
    vec_add_ab(out, &moby->position, &offset);
    out->z+=0.45f;
}
/* localdecomp:end func_L07_003D7520 */

/* localdecomp:start func_L07_003D7628 */
extern void shock_ring_draw(void *, f32, f32, s32);

/* Draws the trap's two electric hexagons, the outer one of radius 2.5 and the inner one of
   radius 1.2 turned by 30 degrees. */
void shock_trap_draw(struct Moby *moby) {
    shock_ring_draw(moby, 2.5f, 0.0f, 8);
    shock_ring_draw(moby, 1.2f, 0.5235988f, 6);
}
/* localdecomp:end func_L07_003D7628 */

/* localdecomp:start func_L07_003D7680 */
#include "vu0.h"
extern vu0_v4 shock_ring_side_points[];
extern vu0_v4 annihilation_camera[];
extern f32 shock_ring_core_vertices[][3];
extern f32 shock_ring_glow_vertices[][3];
extern s32 shock_ring_core_colours[], shock_ring_glow_colours[];
/* Draws one jittering electric hexagon around a moby: each of the 6 sides has count points,
   built into a thin strip and a glow strip eight times as wide, both facing the camera. */
void shock_ring_draw(void *moby_ptr, f32 radius, f32 angle_offset, s32 points_per_side)
{
    extern f32 angle_add(f32,f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void vec_scale(void *,void *,f32);
    extern void vec3_cross(void *,void *,void *);
    extern void vec_set_length(void *,void *,f32);
    extern void vec_jitter(void *,f32);
    extern long fx_tex0(s32);
    extern void packet_set_gs_register(s32,long);
    extern void fx_strip_vu1_setup(void);
    extern void fx_strip(s32,void *,void *,void *,s32);
    vu0_v4 center, previous, next, step, view, normal, temp;

    s32 side = 0;
    s32 i, j, k;
    s32 vertex_count=0;
    f32 angle, inverse_segments;
    struct Moby *moby=moby_ptr;
    center=moby->position;
    center.z+=0.45f;
    angle=angle_add(moby->rotation.z,angle_offset);
    inverse_segments=1.0f/(points_per_side-1);
    previous.x=fast_cos(angle)*radius;
    previous.y=fast_sin(angle)*radius;
    previous.z=0.0f;
    vec_add_ab(&previous,&center,&previous);
    do {
        angle=angle_add(angle,1.0471976f);
        next.x=fast_cos(angle)*radius;
        next.y=fast_sin(angle)*radius;
        next.z=0.0f;
        vec_add_ba(&next,&center,&next);
        vec_sub_ab(&step,&next,&previous);
        vec_scale(&step,&step,inverse_segments);
        shock_ring_side_points[0]=previous;
        for(j=1;j<points_per_side;j++) {
            if(j==(points_per_side-1)) shock_ring_side_points[j]=next;
            else vec_add_ab(&shock_ring_side_points[j],&shock_ring_side_points[j-1],&step);
        }
        for(k=1;k<(points_per_side-1);k++) vec_jitter(&shock_ring_side_points[k],0.11f);
        for(i=0;i<points_per_side;i++) {
            if(i!=0 || vertex_count==0) {
                vec_sub_ab(&view,annihilation_camera,&shock_ring_side_points[i]);
                vec3_cross(&normal,&step,&view);
                vec_set_length(&normal,&normal,0.02f);
                vec_add_ba(&temp,&shock_ring_side_points[i],&normal);
                shock_ring_core_vertices[vertex_count][0]=temp.x; shock_ring_core_vertices[vertex_count][1]=temp.y; shock_ring_core_vertices[vertex_count][2]=temp.z;
                vec_sub_ab(&temp,&shock_ring_side_points[i],&normal);
                shock_ring_core_vertices[vertex_count+1][0]=temp.x; shock_ring_core_vertices[vertex_count+1][1]=temp.y; shock_ring_core_vertices[vertex_count+1][2]=temp.z;
                vec_scale(&normal,&normal,8.0f);
                vec_add_ba(&temp,&shock_ring_side_points[i],&normal);
                shock_ring_glow_vertices[vertex_count][0]=temp.x; shock_ring_glow_vertices[vertex_count][1]=temp.y; shock_ring_glow_vertices[vertex_count][2]=temp.z;
                vec_sub_ab(&temp,&shock_ring_side_points[i],&normal);
                shock_ring_glow_vertices[vertex_count+1][0]=temp.x; shock_ring_glow_vertices[vertex_count+1][1]=temp.y; shock_ring_glow_vertices[vertex_count+1][2]=temp.z;
                vertex_count+=2;
            }
        }
        previous=next;
        side++;
    } while(side<6);
    packet_set_gs_register(6,fx_tex0(0x2B));
    packet_set_gs_register(8,0);
    packet_set_gs_register(0x42,0x8000000048L);
    fx_strip_vu1_setup();
    fx_strip(vertex_count,shock_ring_core_vertices,shock_ring_core_colours,shock_ring_uvs,1);
    packet_set_gs_register(6,fx_tex0(0x2B));
    fx_strip_vu1_setup();
    fx_strip(vertex_count,shock_ring_glow_vertices,shock_ring_glow_colours,shock_ring_uvs,1);
}
/* localdecomp:end func_L07_003D7680 */
