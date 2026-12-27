#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/hero/hero_joint_and_point_effects.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"


/* localdecomp:start func_L01_004E7338 */
#include "vu0.h"
typedef struct {
    /* 0x0000 */ u8 pad0[0x320];
    /* 0x0320 */ f32 x;
    /* 0x0324 */ f32 y;
    /* 0x0328 */ f32 rx;
    /* 0x032C */ f32 ry;
    /* 0x0330 */ f32 vx;
    /* 0x0334 */ f32 vy;
    /* 0x0338 */ u8 pad338[0x368-0x338];
    /* 0x0368 */ s16 mode;
    /* 0x036A */ u8 pad36A[0x46C-0x36A];
    /* 0x046C */ u8 phase;
    /* 0x046D */ u8 pad46D[0x1250-0x46D];
    /* 0x1250 */ u8 *slot_moby;
    /* 0x1254 */ u8 *slot_moby2;
    /* 0x1258 */ u8 pad1258[0x1410-0x1258];
    /* 0x1410 */ f32 spread;
    /* 0x1414 */ f32 random;
    /* 0x1418 */ s32 bursts;
    /* 0x141C */ s16 count;
    /* 0x141E */ u16 flags;
    /* 0x1420 */ u8 pad1420[0x25C0-0x1420];
    /* 0x25C0 */ u8 *moby;
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ s32 pad25C8;
    /* 0x25CC */ s32 state_type;
} HeroEffectsView;
extern struct Hero hero;
extern HeroJointAndPointEffectsHeroJointSprings hero_joint_springs;
/*
 * Per-frame extras for the hero: hides joint springs 4 and 5 while something is in item slot 1,
 * turns springs 4 to 7 from the values when any is noticeably nonzero, and emits the pending
 * bursts of particles from two points (22 and 23) of his moby.
 */
void hero_joint_and_point_effects(void)
{
    extern s32 hero_hand_blocks_firing(void);
    extern f32 fast_atan2(f32,f32);
    extern f32 angle_sub(f32,f32);
    extern void configure_hero_point_effect_emission(f32,s32,f32,s32,s32,s32);
    extern void moby_point_position(void *,s32,void *);
    extern f32 rand_range(f32,f32);
    extern void particle_spawn_warm_spark(void *,void *,f32);
    vu0_q pos;
    f32 tilt_a,tilt_b;
    void *orientation;
    s32 i;
    struct Moby *item;
    if(hero.item_slots[1].moby) {
        hero_joint_springs.time0=0.01f;
        hero_joint_springs.time1=0.01f;
    }
    item=hero.item_slots[1].moby;
    if(item && item->oclass==0xAD) item->scale=item->pclass->scale*0.9f;
    item=hero.item_slots[1].moby2;
    if(item && item->oclass==0xAD) item->scale=item->pclass->scale*0.9f;
    if(hero_hand_blocks_firing()) return;
    if(fabs_asm(hero.foot_height_left)>0.015f || fabs_asm(hero.foot_height_right)>0.015f || fabs_asm(hero.foot_pitch_left)>0.017453292f ||
       fabs_asm(hero.foot_pitch_right)>0.017453292f || fabs_asm(hero.foot_roll_left)>0.017453292f || fabs_asm(hero.foot_roll_right)>0.017453292f) {
        if(hero.gravity_boots_on!=1) {
            HeroJointAndPointEffectsHeroJointSprings *springs=&hero_joint_springs;
            springs->outy=-hero.foot_pitch_left;
            springs->outy1=-hero.foot_pitch_right;
            tilt_a=fast_atan2(0.2f,hero.foot_height_left)*1.2f;
            tilt_b=-fast_atan2(0.2f,hero.foot_height_right)*1.2f;
            if(tilt_a>0.7853982f)tilt_a=0.7853982f;
            if(tilt_a<-0.17453292f)tilt_a=-0.17453292f;
            if(tilt_b>0.17453292f)tilt_b=0.17453292f;
            if(tilt_b<-0.7853982f)tilt_b=-0.7853982f;
            springs->target0=tilt_a;
            springs->target1=tilt_b;
            springs->outx=-angle_sub(hero.foot_roll_left,-tilt_a);
            springs->outx1=-angle_sub(hero.foot_roll_right,-tilt_b);
        }
    }
    if(!(hero.spark_flags&0x80)) {
    if(hero.state==3) configure_hero_point_effect_emission(0.021f,1,0.002f,2,1,0);
    if(hero.state_type==4 && hero.landed_frames && hero.landed_frames<10) configure_hero_point_effect_emission(0.016f,1,0.002f,2,0,1);
    if(hero.spark_frames>0 && hero.sparks_per_frame) {
        orientation=0;
        if(hero.spark_flags&1)orientation=(*(HeroEffectsView *)&hero).moby+0xC0;
        hero.spark_frames--;
        moby_point_position(hero.body_moby,22,&pos);
        for(i=0;i<hero.sparks_per_frame;i++) {
            f32 jitter=rand_range(-hero.spark_speed_jitter,hero.spark_speed_jitter);
            particle_spawn_warm_spark(&pos,orientation,hero.spark_speed+jitter);
        }
        moby_point_position(hero.body_moby,23,&pos);
        for(i=0;i<hero.sparks_per_frame;i++) {
            f32 jitter=rand_range(-hero.spark_speed_jitter,hero.spark_speed_jitter);
            particle_spawn_warm_spark(&pos,orientation,hero.spark_speed+jitter);
        }
    }
    } else {hero.spark_frames=0;}
}
/* localdecomp:end func_L01_004E7338 */

/* localdecomp:start func_L01_004E7780 */
#include "vu0.h"
extern s32 level_current;
extern struct CollResult coll_result;

typedef struct {
    /* 0x00 */ u8 pad_00[0x3C];
    /* 0x3C */ s32 unk_3C;
} HeroJointAndPointEffectsMaterial;

/*
 * Opens the wall window: probes along the facing at 3.0 u (1.7 in a wall jump, 0.5 on a material
 * with flag 0x20) and 0.2 u above the feet for a wall steeper than 75 degrees facing the hero
 * within 50 degrees, at most 0.72 u (0.95 in state 17) from the axis; material 15 marks wall-jump
 * surfaces.
 */
void hero_detect_wall(void) {
    extern f32 hero_up_component(void *);
    extern void hero_set_up_component(GatlingVec4 *, GatlingVec4 *, f32);
    extern void hero_frame_set_length_xy(f32 *, f32 *, f32);
    extern void hero_raise_along_up(void *,void *,f32);
    /* levels 02 and 09 call their own variant of `hero_detect_ledge` here */
    extern s32 hero_detect_ledge_004E7780(void *,void *,s32);
    extern s32 hero_wall_probe(s32,f32,f32);
    extern u8 *moby_moving_collision(void *);
    extern void hero_point_in_front(char *target, f32 magnitude, f32 angle, f32 height, s32 add_position);
    extern s32 coll_line(void *,void *,s32,s32,s32);
    extern s32 collision_hit_material(void);
    extern f32 hero_frame_angle_from_up(void *);
    extern void vec4_transform(GatlingVec4 *,void *,void *);
    extern f32 fast_atan2(f32,f32);
    extern f32 angle_between(f32,f32);
    extern f32 vec_distance_xy(vu0_v4 *,vu0_v4 *);
    extern void vec_set_length(void *,s32,float);
    vu0_v4 pos;
    vu0_v4 delta;
    GatlingVec4 local_normal;
    HeroJointAndPointEffectsMaterial *material;
    f32 distance, limit;
    s32 type;
    f32 k17;
    if (hero.ground_clearance < 0.4f) return;
    if (hero_up_component(&hero.intended_vel) < -0.40000004f) return;
    if (hero.gravity_mode || level_current == 28) return;
    if ((*(HeroWallProbeView *)(&hero)).disabled) { (*(HeroWallProbeView *)(&hero)).next_state=0; return; }
    pos=hero.pos;
    delta=hero.vel;
    k17 = 17.0f;
    hero_set_up_component((GatlingVec4 *)&delta,(GatlingVec4 *)&delta,0.0f);
    hero_frame_set_length_xy((f32 *)&delta,(f32 *)&delta,k17);
    vec_add_ab(&pos, &pos, &delta);
    hero_raise_along_up(&pos,&pos,hero_up_component(&hero.intended_vel)*k17-hero.air_gravity*k17*k17*0.5f);
    if (hero_detect_ledge_004E7780(&pos,&hero.rot,0)) { (*(HeroWallProbeView *)((u8 *)&hero)).next_state=0;(*(HeroWallProbeView *)((u8 *)&hero)).timer=19;return; }
    if (!hero_wall_probe(0,0.3f,1.0f)) return;
    material=0;
    if ((void *)coll_result.moby) material=moby_moving_collision((void *)coll_result.moby);
    distance=1.7f;
    if (material && (material->unk_3C&0x20)) distance=0.5f;
    else if (hero.state!=17 && (!hero.unk_2A4[1] || hero.unk_2A4[0])) distance=3.0f;
    hero_point_in_front((char *)&pos,0.0f,0.0f,distance,1);
    hero_point_in_front((char *)&delta,hero.radius+1.4f,0.0f,distance,1);
    if (!coll_line(&pos,&delta,2,0,0)) return;
    type=collision_hit_material();
    if (type==10 || type==12) return;
    (*(HeroWallProbeView *)((u8 *)&hero)).hit_moby=(void *)coll_result.moby;
    if (hero_frame_angle_from_up(&coll_result.normal)<1.3089969f /* 75 degrees */) return;
    vec4_transform(&local_normal,&coll_result.normal,&hero.unk_10[48]);
    if (angle_between(fast_atan2(local_normal.f[0],local_normal.f[1]),3.1415927f)>0.87266463f /* 50 degrees */) return;
    limit=0.72f;
    if (hero.state==17) limit=0.95f;
    hero_point_in_front((char *)&pos,0.0f,0.0f,0.2f,1);
    hero_point_in_front((char *)&delta,hero.radius+1.4f,0.0f,0.2f,1);
    if (!coll_line(&pos,&delta,2,0,0)) return;
    if (vec_distance_xy(&coll_result.pos,(vu0_v4 *)&pos)>limit) return;
    hero.wall_normal=coll_result.normal;
    hero.wall_normal.w=fast_atan2(coll_result.normal.x,coll_result.normal.y);
    (*(HeroWallProbeView *)((u8 *)&hero)).reach=5.0f;
    pos=(*(HeroWallProbeView *)((u8 *)&hero)).capsule;
    vec_set_length(&delta,(s32)&coll_result.normal,10.0f);
    vec_add_ab(&delta, &delta, &pos);
    if (coll_line(&pos,&delta,2,0,0)) (*(HeroWallProbeView *)((u8 *)&hero)).reach=vec_distance_xy((vu0_v4 *)&pos,(vu0_v4 *)&delta);
    if (hero.state_type==4 || hero.prev_state_type==4 || hero.prev_state_type2==4) {
        if ((*(HeroWallProbeView *)((u8 *)&hero)).attached && angle_between(hero.wall_jump_normal.w,hero.wall_normal.w)<2.9670596f /* 170 degrees */) return;
        hero.unk_285E=0;
        if(type==15) hero.unk_285E=1;
        else if(hero.unk_285F) return;
        if (hero.state==17) (*(HeroWallProbeView *)((u8 *)&hero)).next_state=6;
        else (*(HeroWallProbeView *)((u8 *)&hero)).next_state=5;
    }
}
/* localdecomp:end func_L01_004E7780 */

/* localdecomp:start func_L01_004E7C88 */
extern void hero_restore_character(void);
extern u8 hero_body_kind[];

/* Ends the disguise: if the body kind is 3, puts Ratchet's own moby back. */
void hero_guise_end(void) {
    if (hero_body_kind[0] == 3) {
        ((void (*)(s32))hero_restore_character)(0);
    }
}
/* localdecomp:end func_L01_004E7C88 */

/* localdecomp:start func_L01_004E7CB8 */
extern s32 hero_max_health[];
extern u8 gravity_boots_owned[];
extern void zero_qwords(void *p, s32 n);
extern void hero_guise_end(void);
extern void hero_damage(s32 damage);
extern void hero_change_state(s32 state, s32 flag);

/*
 * Reacts to the ground's collision material (the ground probe's s16 at hero+0x1470): 1 lava, 3
 * quicksand, 4 slide, 7, 11, 13, 14 puddle, 0 water, 17 hazard; sets the surface flags the hero's
 * states read, and changes state when the material says so.
 */
void hero_floor_material(void) {
    struct Hero *ratchet = &hero;
    s32 material = ratchet->ground_type;
    u8 keep = ratchet->ground_sound_class;
    s32 landed;
    s32 state;
    f32 pz;
    f32 water;
    f32 depth;

    /* clear the material's flags; the material and the byte at 0x147F are kept */
    zero_qwords(&ratchet->ground_type, 16);
    ratchet->ground_sound_class = keep;
    ratchet->ground_type = material;
    ratchet->wading = 0; /* wading */
    ratchet->gravity_boots_on = 0;
    if (ratchet->tilt_disabled != 0) {
        return;
    }
    /* landed: on the ground this frame, or a landing from state 128 */
    landed = 0;
    if (ratchet->ground_frames != 0 || (ratchet->state == 0x80 && ratchet->ground_clearance < 0.4f)) {
        landed = 1;
    }
    if (material == -1) {
        return;
    }

    /* materials 2, 0x11, 0x12: walking slow in some cases */
    if (material == 2 || material == 0x11 || material == 0x12) {
        struct Hero *h = &hero;
        if (h->unk_1DE == 0 && (h->frames_off_any == 0 || h->ground_clearance < 2.5f)) {
            h->walk_slow_flag = 1;
            if (h->body_kind == 0 && gravity_boots_owned[0] != 0) {
                h->gravity_boots_on = 1;
            }
        }
    }

    /* material 17: a hazard hurts him, once per 75 frames, and holds him (state 177) */
    if (material == 0x11) {
        struct Hero *h = &hero;
        if (h->invulnerable_frames == 0 && h->frames_off_any == 0 && h->state_type != 7) {
            hero_damage(hero_max_health[0] / 8);
            h->invulnerable_frames = 75;
            hero_change_state(0xB1, 1);
        }
    }

    /* material 14: a puddle, 0.2 u deep */
    if (material == 0xE) {
        struct Hero *h = &hero;
        h->in_puddle = 1;
        h->water_depth = 0.2f;
        h->water_height = h->ground_z + 0.2f;
    }

    /* material 0: water; wading when it is 0.25 to 0.85 u deep */
    if (material == 0) {
        struct Hero *h = &hero;
        depth = h->water_height - h->ground_z;
        h->water_depth = depth;
        if (depth < 0.85f && 0.25f < depth) {
            h->wading = 1;
        }
        hero.in_puddle = 1;
    }

    if (material == 3) {
        struct Hero *h = &hero;
        h->on_material_3 = 1;
    }
    if (material == 0xB) {
        struct Hero *h = &hero;
        h->on_material_11 = 1;
    }
    if (material == 4) {
        struct Hero *h = &hero;
        h->on_burning_ground = 1;
    }
    if (material == 7) {
        struct Hero *h = &hero;
        h->strafe_flag_wade = 1;
    }
    if (material == 0xD) {
        struct Hero *h = &hero;
        h->on_material_13 = 1;
    }
    if (material == 1) {
        struct Hero *h = &hero;
        h->on_material_1 = material;
    }
    if (material == 8 || material == 0x12) {
        struct Hero *h = &hero;
        h->on_no_jump_ground = 1;
    }
    if (material == 0xC) {
        struct Hero *h = &hero;
        h->on_no_jump_ground = 1;
    }

    /* material 4: the slide, unless he is in a state that can't slide */
    if (hero.on_burning_ground != 0 && landed) {
        s32 type = hero.state_type;
        if (type != 0x10 && type != 0x14 && type != 7) {
            hero_change_state(0x30, 1);
            return;
        }
    }

    /* lava */
    if (hero.on_material_1 != 0 && landed) {
        struct Hero *h = &hero;
        if (h->body_kind == 1 && h->state != 0x7F) {
            hero_change_state(0x7F, 1);
            return;
        }
    }
    if (hero.on_material_1 != 0 && landed) {
        struct Hero *h = &hero;
        if (h->state != 0x38 || h->past_jump_apex != 0) {
            hero_guise_end();
            if (h->health != 0) {
                hero_change_state(0x38, 1);
                return;
            }
            if ((s32)h->body_moby->pclass->sequences[88] != 0) {
                hero_change_state(0x7E, 1);
                return;
            }
            hero_change_state(0x39, 1);
            return;
        }
    }

    if (hero.body_kind == 1) {
        /* critter mode: 0x50 */
        struct Hero *h = &hero;
        if (h->on_material_13 != 0 && h->state != 0x50) {
            pz = h->pos.z;
            water = h->water_height;
            if (fabs_asm(water - (pz + 0.15f)) < 0.5f && 0.0f < water - pz) {
                if (h->vel.z < 0.0f || h->state == 0x80) {
                    hero_change_state(0x50, 1);
                    return;
                }
            }
        }
    } else {
        /* other: 0x81 */
        struct Hero *h = &hero;
        if (h->on_material_13 != 0 && h->state != 0x81) {
            pz = h->pos.z;
            water = h->water_height;
            if (fabs_asm(water - (pz + 0.25f)) < 1.0f && 0.0f < water - pz) {
                if (h->vel.z < 0.0f || h->state == 0x80) {
                    hero_guise_end();
                    hero_change_state(0x81, 1);
                    return;
                }
            }
        }
    }

    /* quicksand: state 106, or 125 when health is gone (two whole calls: retail merges their
       tails and keeps one `jal`) */
    if (hero.on_material_3 != 0 && hero.state != 0x6A && hero.state != 0x7D) {
        struct Hero *h = &hero;
        pz = h->pos.z;
        water = h->quicksand_height;
        if (fabs_asm(water - (pz + 0.25f)) < 1.0f && 0.0f < water - pz) {
            if (h->state != 0x6B || h->past_jump_apex != 0) {
                if (h->vel.z < 0.0f || h->state == 0x80) {
                    hero_guise_end();
                    if (h->health == 0) {
                        hero_change_state(0x7D, 1);
                    } else {
                        hero_change_state(0x6A, 1);
                    }
                    return;
                }
            }
        }
    }

    /* material 11: sink in quicksand */
    if (hero.on_material_11 != 0) {
        struct Hero *h = &hero;
        state = h->state;
        if (state != 0x7D && state != 0x79) {
            pz = h->pos.z;
            water = h->quicksand_height;
            if (fabs_asm(water - (pz + 0.25f)) < 1.0f && 0.0f < water - pz) {
                if (h->vel.z < 0.0f || state == 0x80) {
                    hero_guise_end();
                    hero_change_state(0x7D, 1);
                }
            }
        }
    }
}
/* localdecomp:end func_L01_004E7CB8 */

/* localdecomp:start func_L01_004E8318 */
/* `hero_ledge_search` with the second hero mode (0x25E4 == 1) */

typedef struct {
    vu0_v4 hang_point;
    vu0_v4 lip_point;
    u8 pad20[4];
    f32 wall_yaw;
    s32 found;
    u8 pad2C[8];
    s32 flags;
    void *moby;
} HeroLedge;

typedef struct {
    vu0_v4 forward;
    u8 pad10[0x10];
    vu0_v4 up;
    u8 pad30[0xF0 - 0x30];
    vu0_v4 intended_vel;
    u8 pad100[0x1D0 - 0x100];
    s16 no_grab_timer;
    u8 pad1D2[0x284 - 0x1D2];
    f32 radius;
    u8 pad288[0x2E0 - 0x288];
    vu0_v4 down;
    u8 pad2F0[0x33C - 0x2F0];
    f32 unk_33C;
    u8 pad340[0x46E - 0x340];
    u8 past_apex;
    u8 pad46F[0x500 - 0x46F];
    HeroLedge ledge;
    u8 pad540[0xC18 - 0x540];
    f32 anim_frame;
    u8 padC1C[0x25C0 - 0xC1C];
    void *moby;
    s32 state;
    u8 pad25C8[4];
    s32 state_type;
    u8 pad25D0[0x25E4 - 0x25D0];
    u8 body_kind;
} HeroJointAndPointEffectsHeroLedgeSearchView;


extern struct Hero hero_004E8318;
extern struct CollResult coll_result_004E8318;
extern f32 hero_up_component(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_atan2(f32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 collision_hit_material(void);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void hero_set_up_component(void *, void *, f32);
extern f32 hero_frame_angle_from_up(void *);
extern u8 *moby_damage_record(void *);
extern u8 *moby_moving_collision(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x3C];
    /* 0x3C */ s32 unk_3C;
} HeroJointAndPointEffectsCollision;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1E];
    /* 0x1E */ u16 unk_1E;
} HeroJointAndPointEffectsDamageRecord;


/* a += b through VU0 with the sum in a's register, loading a then b */
static __inline__ void addi_ab_004E8318(void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)a) : "j"(qa));
}

/* d = s, a quadword copy */
static __inline__ void vcopy_004E8318(vu0_v4 *d, vu0_v4 *s) {
    *d = *s;
}

/* a -= b through VU0 with the difference in a's register, loading a then b */
static __inline__ void subi_ab_004E8318(void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)a) : "j"(qa));
}

/* Looks for a ledge the hero can grab in front of pos: probes down for a flat enough top, checks
   its height and that the way up is clear, finds the wall face below it, then slides sideways
   until there is room. Returns 1 and fills out (hang point, lip point, wall yaw) when found;
   moving objects count only if marked grabbable. */
s32 hero_detect_ledge(vu0_v4 *pos, void *rotation, HeroLedge *out) {
    HeroJointAndPointEffectsHeroLedgeSearchView *ratchet;
    s32 can_grab;
    s32 i;
    s32 j;
    s32 hit;
    s32 material;
    s32 grabbable;
    void *found_moby;
    HeroJointAndPointEffectsDamageRecord *damage_record;
    HeroJointAndPointEffectsCollision *collision;
    f32 wall_probe_drop;
    f32 reach_up;
    f32 reach_down;
    f32 min_height;
    f32 hang_offset;
    f32 step;
    f32 slide_limit;
    f32 forward_reach;
    f32 wall_offset;
    f32 ang;

    if (out != 0) {
        out->found = 0;
    }
    if (hero_004E8318.no_grab_timer != 0) {
        return 0;
    }
    can_grab = 0;
    if (hero_004E8318.body_kind == 0) {
        if ((hero_004E8318.state_type == 4 &&
             (hero_004E8318.past_jump_apex != 0 || hero_up_component(&hero_004E8318.intended_vel) < 0.0700000077f)) ||
            hero_004E8318.state_type == 2 || hero_004E8318.state == 8 || hero_004E8318.state == 0x19 ||
            hero_004E8318.state == 0x1A) {
            can_grab = 1;
        }
        if (hero_004E8318.state == 0xE && hero_004E8318.anim_frame < 37.0f) {
            can_grab = 0;
        }
    }
    if (hero_004E8318.body_kind == 1) {
        if ((hero_004E8318.state_type == 4 && hero_004E8318.past_jump_apex != 0) || hero_004E8318.state_type == 2 ||
            hero_004E8318.state == 0x4B || hero_004E8318.state == 0x49 || hero_004E8318.state == 0x4A) {
            can_grab = 1;
        }
    }
    if (out != &(*(HeroJointAndPointEffectsHeroLedgeSearchView *)&hero_004E8318).ledge) {
        can_grab = 1;
    }
    if (can_grab != 0) {
        ratchet = &(*(HeroJointAndPointEffectsHeroLedgeSearchView *)&hero_004E8318);
        wall_probe_drop = -0.7f;
        forward_reach = 0.3f;
        reach_up = 1.5f;
        reach_down = 1.15f;
        hang_offset = -1.43f;
        min_height = 1.8f;
        wall_offset = 0.5f;
        if (ratchet->body_kind == 1) {
            reach_down = 0.7f;
            wall_probe_drop = -0.4f;
            forward_reach = 0.25f;
            min_height = reach_down;
            reach_up = 0.725f;
            hang_offset = -0.71f;
            wall_offset = 0.32f;
        }
        {
            vu0_v4 start;
            vu0_v4 probe_top;
            vu0_v4 probe_bottom;
            vu0_v4 forward_step;
            vu0_v4 tmp;
            vu0_v4 to_lip;
            vu0_v4 lip;
            vu0_v4 above_lip;
            vu0_v4 behind_lip;
            vu0_v4 wall_from;
            vu0_v4 rise_step;

            vcopy_004E8318(&start, pos);
            vec_set_length(&tmp, &ratchet->forward, ratchet->radius);
            vec_add_ba(&start, &start, &tmp);
            vec_set_length(&tmp, &ratchet->up, reach_up + 0.15f);
            vec_add_ba(&probe_top, &start, &tmp);
            vec_set_length(&tmp, &ratchet->up, -reach_down);
            vec_add_ab(&probe_bottom, &start, &tmp);
            hit = 0;
            vec_set_length(&forward_step, &ratchet->forward, forward_reach * 0.25f);
            for (i = 0; i < 4; i++) {
                addi_ab_004E8318(&probe_top, &forward_step);
                addi_ab_004E8318(&probe_bottom, &forward_step);
                if (coll_line(&probe_top, &probe_bottom, 4, hero_004E8318.body_moby, 0) != 0) {
                    material = collision_hit_material();
                    if (material != 9 && material != 12 && material != 0 &&
                        hero_frame_angle_from_up(&coll_result_004E8318.normal) < 0.349065840f) {
                        hit = 1;
                    }
                }
                if (hit) {
                    break;
                }
            }
            found_moby = 0;
            if (hit) {
                f32 rise;

                if ((void *)coll_result_004E8318.moby != 0) {
                    grabbable = 0;
                    damage_record = moby_damage_record((void *)coll_result_004E8318.moby);
                    collision = moby_moving_collision((void *)coll_result_004E8318.moby);
                    if (damage_record != 0 && (damage_record->unk_1E & 1)) {
                        grabbable = 1;
                    } else if (collision != 0) {
                        grabbable = collision->unk_3C & 1;
                    }
                    if (!grabbable) {
                        return 0;
                    }
                    found_moby = (void *)coll_result_004E8318.moby;
                }
                if (out != 0) {
                    out->moby = (void *)coll_result_004E8318.moby;
                }
                vcopy_004E8318(&lip, &coll_result_004E8318.pos);
                vec_sub_ba(&to_lip, &lip, pos);
                if (reach_up < hero_up_component(&to_lip)) {
                    return 0;
                }
                vec_set_length(&above_lip, &(*(HeroJointAndPointEffectsHeroLedgeSearchView *)&hero_004E8318).up, 0.005f);
                addi_ab_004E8318(&above_lip, &lip);
                vec_set_length(&behind_lip, &hero_004E8318.facing_dir, -1.0f);
                addi_ab_004E8318(&behind_lip, &above_lip);
                if (coll_line(&behind_lip, &above_lip, 2, hero_004E8318.body_moby, 0) != 0 &&
                    ((void *)coll_result_004E8318.moby == 0 || (void *)coll_result_004E8318.moby != found_moby)) {
                    return 0;
                }
                if (out != 0) {
                    vec_set_length(&wall_from, &(*(HeroJointAndPointEffectsHeroLedgeSearchView *)&hero_004E8318).up, 0.6f);
                    addi_ab_004E8318(&wall_from, &lip);
                    if (coll_sphere_push(&wall_from, 4, hero_004E8318.body_moby, 0.45f) != 0) {
                        out->flags |= 1;
                    } else {
                        out->flags &= ~1;
                    }
                }
                rise = hero_up_component(&to_lip);
                if (rise + hero_004E8318.ground_clearance < min_height) {
                    return 0;
                }
                if (rise < 0.5f) {
                    return 0;
                }
                {
                    vu0_v4 wall_to = {1.0f, 0.0f, wall_probe_drop};
                    vu0_v4 wall_normal;
                    vu0_v4 line_to;
                    vu0_v4 line_from;
                    vu0_v4 from_offset;
                    vu0_v4 to_offset;
                    vu0_v4 side;
                    vu0_v4 lip_point;
                    vu0_v4 wall_step;
                    s32 found;
                    f32 slid;

                    vec_rotate_by_matrix(&wall_to, &wall_to, &hero_004E8318.facing_dir);
                    found = 0;
                    vec_add_ba(&wall_to, &wall_to, &lip);
                    vec_sub_ab(&wall_from, pos, &wall_to);
                    hero_set_up_component(&wall_from, &wall_from, 0.0f);
                    addi_ab_004E8318(&wall_from, &wall_to);
                    vec_set_length(&rise_step, &(*(HeroJointAndPointEffectsHeroLedgeSearchView *)&hero_004E8318).up, -wall_probe_drop / 5.0f);
                    for (j = 0; j < 5; j++) {
                        if (coll_line(&wall_from, &wall_to, 2, 0, 0) != 0) {
                            vec_set_length(&wall_normal, &coll_result_004E8318.normal, 1.0f);
                            found = 1;
                            hero_set_up_component(&wall_normal, &wall_normal, 0.0f);
                            break;
                        }
                        addi_ab_004E8318(&wall_from, &rise_step);
                        addi_ab_004E8318(&wall_to, &rise_step);
                    }
                    if (!found) {
                        return 0;
                    }
                    if (!(vec3_dot(&hero_004E8318.facing_dir, &wall_normal) < fast_cos(1.13446403f))) {
                        return 0;
                    }
                    vcopy_004E8318(&lip_point, &lip);
                    step = 0.03f;
                    vec_set_length(&side, &hero_004E8318.down, -0.05f);
                    vec_set_length(&to_offset, &wall_normal, step);
                    slide_limit = 2.4f;
                    slid = 0.0f;
                    vec_add_ba(&from_offset, &to_offset, &side);
                    subi_ab_004E8318(&to_offset, &side);
                    vec_add_ab(&line_to, &lip_point, &to_offset);
                    vec_add_ab(&line_from, &lip_point, &from_offset);
                    do {
                        if (coll_line(&line_from, &line_to, 4, hero_004E8318.body_moby, 0) == 0) {
                            if (out != 0) {
                                vcopy_004E8318(&out->lip_point, &lip_point);
                                vec_set_length(&wall_step, &wall_normal, wall_offset);
                                vec_set_length(&out->hang_point, &hero_004E8318.down, -hang_offset);
                                vec_add_ba(&out->hang_point, &wall_step, &out->hang_point);
                                vec_add_ab(&out->hang_point, &out->lip_point, &out->hang_point);
                                out->wall_yaw = fast_atan2(wall_normal.x, wall_normal.y);
                                out->found = 1;
                            }
                            return 1;
                        }
                        slid += step;
                        vcopy_004E8318(&lip_point, &coll_result_004E8318.pos);
                        vec_add_ab(&line_from, &lip_point, &from_offset);
                        vec_add_ab(&line_to, &lip_point, &to_offset);
                    } while (slid < slide_limit);
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_004E8318 */
