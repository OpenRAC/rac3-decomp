#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/weapons/nitro_blast_update.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_weapons_records.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "structs/veldin_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/weapon.h"
#include "structs/weapons_types.h"
#include "structs/globals_network.h"
#include "structs/particle.h"
#include "structs/enemy.h"


/* localdecomp:start func_L01_0035F480 */
/* Matched (w11d): typed structs for the moby, its vars, the hero, the two camera blocks; the gun table
 * read through one inline getter (int-cast form as the file's siblings), so the row address is computed
 * after the multiply and loop.c keeps the damage read in the mob loop; real callee prototypes
 * (`particle_spawn_sparkle` / 00470C78 from the US decomp, 00474390 from its matched definition, 004713C8 as
 * L03); one counter per loop (i, j, k); hero/camera/id-table read as globals inside the case-1 loop. */
#include "vu0.h"
typedef struct {
    f32 x, y, z;
    u8 pad0C[8];
    s32 frames_left;    /* 0x14 */
    f32 implosion_size; /* 0x18 */
    s32 blast_frames;   /* 0x1C */
    s32 dome_alpha;     /* 0x20 */
    u8 pad24[4];
    s32 source;        /* 0x28 */
    u8 pad2C[8];
    f32 implosion_progress; /* 0x34 */
    s32 lethal;             /* 0x38 */
} NitroBlastVars;
extern u8 hero[];
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01_0035F480[];
extern u8 *particle_type_textures[];
extern u8 camera_transform[];
extern u8 zero_vector[8];
extern struct Moby *ball_touched_mobys[];
__asm__(".extern D_L01_001DD704, 4");
__asm__(".extern D_L01_001DD708, 4");
__asm__(".extern D_L01_001DD70C, 4");
extern f32 nitro_blast_dome_mesh_scale;
extern f32 D_L01_001DD708;
extern f32 nitro_blast_band_radius;

static inline struct WeaponRow *gun_row_0035F480(void) {
    return ((struct WeaponRow *)(item_weapon_rows[0x77] * sizeof(struct WeaponRow) + (s32)weapon_table_l01_0035F480));
}

/* Updates a Nitro blast: the implosion while its timer runs, a flash with smoke particles, then
   the detonation (camera shake, rings, bursts and, from V2, sparks), and a damage ball that
   grows each frame until its timer ends and the moby is removed. */
void nitro_blast_update(struct Moby *blast) {
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 timer_tick(void *);
    extern void draw_callback2_add(void *, void *);
    extern void nitro_blast_implosion_draw(struct Moby *);
    extern void nitro_blast_bands_draw(struct Moby *);
    extern void nitro_blast_flash(void);
    extern void nitro_blast_dome_draw(void *);
    extern void nitro_blast_ring_strip(struct Moby *);
    extern void nitro_blast_smoke(void *);
    extern f32 fast_atan2(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern s32 rand_int(s32, s32);
    extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern f32 vec_length(void *);
    extern void nitro_acid_cloud_spawn(void *, void *, s32);
    extern void rand_direction(void *, f32, f32);
    extern void particle_spawn_slowing_ray(void *, void *, f32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern struct Particle *particle_spawn_sparkle_0035F480(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
    extern struct Particle *particle_spawn_burst_0035F480(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s16, s32);
    extern s32 sphere_frustum_classify(void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern s32 ball_damage(void *, s32, void *, void *, f32);
    extern struct DamageRecord *moby_damage_record(void *);
    extern void damage_info_fill(NitroBlastDamageInfo *, void *, s32, f32, void *);
    extern void damage_queue(void *, NitroBlastDamageInfo *);
    extern void weapon_acid_mod(void *, s32, s32);
    extern void moby_remove(void *);
    extern struct Hero hero_h;
    extern struct GameCameraMp game_camera;
    extern CameraShakeView camera_transform_s;
    NitroBlastVars *vars = blast->pvar;
    vu0_v4 pos, vel;
    NitroBlastDamageInfo info;
    s32 colour, outer_ring_colour, inner_ring_colour, spark_colour, spark_fade_colour;
    s32 i,j,k, hit_count, life;
    u32 gun_level;
    f32 angle, camera_distance, damage;
    struct Particle *particle;
    

    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(&blast->position, &blast->position);
    }
    if (blast->state == 0) {
        timer_tick(&vars->frames_left);
        vars->implosion_size -= 0.13f;
        if (vars->frames_left >= 0x4C) {
            vars->implosion_progress += 0.1f;
            draw_callback2_add(nitro_blast_implosion_draw, blast);
        } else {
            draw_callback2_add(nitro_blast_bands_draw, blast);
            blast->state = 1;
        }
    } else if (blast->state == 1) {
        timer_tick(&vars->frames_left);
        if (vars->frames_left >= 0x49) {
            draw_callback2_add(nitro_blast_bands_draw, blast);
            colour = 0x606060;
            draw_callback2_add(nitro_blast_flash, blast);
            if (gun_row_0035F480()->level >= 2) {
                colour = 0x406080;
            }
            for (i = 0; i < 50; i++) {
                angle = fast_atan2(hero_h.pos.x - game_camera.x, hero_h.pos.y - game_camera.y);
                rand_range_signed(1.0f, 2.0f);
                pos.x = vars->x + rand_range_signed(0.0f, 0.15f);
                pos.y = vars->y + rand_range_signed(0.0f, 0.15f);
                pos.z = vars->z + 0.1f;
                angle = angle_add(angle, rand_range_signed(0.0f, -6.2831855f));
                vel.x = fast_cos(angle) * 0.20000002f;
                vel.y = fast_sin(angle) * 0.20000002f;
                vel.z = 0.0f;
                life = rand_int(20, 40);
                /* BUG: the limits are the wrong way round, so this is always -2. */
                particle = particle_spawn_sprite(&pos, &vel, (life * 5 + 2) / 6, colour, rand_int(-2, -4), 0x40, 0,
                                      126000.01f, 231000.0f, 0.0f, 0);
                if (particle != 0) {
                    particle->texture = *particle_type_textures[0x17];
                }
            }
        } else {
            vec_sub_ba(&pos, &camera_transform_s, &blast->position);
            camera_distance = vec_length(&pos);
            if (camera_distance < 20.0f) {
                camera_transform_s.shake = 0.4f - camera_distance * 0.02f;
            } else {
                camera_transform_s.shake = 0.0f;
            }
            camera_transform_s.x2c = 0;
            camera_transform_s.unk_28 = 0x15;
            if (gun_row_0035F480()->level != 0) {
                nitro_acid_cloud_spawn(&blast->position, blast, 0);
            }
            outer_ring_colour = 0xBF804020;
            inner_ring_colour = 0xBF604020;
            spark_colour = 0x80FF8040;
            spark_fade_colour = 0xFF8040;
            gun_level = gun_row_0035F480()->level;
            if (gun_level >= 2) {
                outer_ring_colour = 0xBF204080;
                inner_ring_colour = 0xBF2040A0;
                spark_colour = 0x804080FF;
                spark_fade_colour = 0x4080FF;
            } else if (gun_level >= 3) {
                outer_ring_colour = 0xBF102080;
                inner_ring_colour = 0xBF1020A0;
                spark_colour = 0x801020FF;
                spark_fade_colour = 0x1020FF;
            }
            if (gun_row_0035F480()->level != 0) {
                for (j = 0; j < 50; j++) {
                    rand_direction(&vel, 0.40000004f, 0.50000006f);
                    life = rand_int(20, 35);
                    particle_spawn_slowing_ray(&blast->position, &vel, 0.16f, (life * 5 + 2) / 6, spark_colour, spark_fade_colour, 0x14, 0,
                                      1.0f, 2.0f, 0.1f);
                }
            }
            particle_spawn_sparkle_0035F480(&blast->position, 0x14, 17.5f, 0.1f, outer_ring_colour, 2, 2, zero_vector, 0.0f, 1);
            particle_spawn_sparkle_0035F480(&blast->position, 0x14, 12.5f, 0.1f, inner_ring_colour, 2, -2, zero_vector, 0.0f, 1);
            particle_spawn_sparkle_0035F480(&blast->position, 0x14, 8.75f, 0.1f, 0xC0FFFFFF, 2, 2, zero_vector, 0.0f, 1);
            particle_spawn_sparkle_0035F480(&blast->position, 0x14, 6.25f, 0.1f, 0xB0FFFFFF, 2, -2, zero_vector, 0.0f, 1);
            particle_spawn_burst_0035F480(&blast->position, 0x14, 2.6999998f, 2.0999999f, 0x46787878, 2, 2, zero_vector, 0, 2, 6, 1);
            particle_spawn_burst_0035F480(&blast->position, 0x14, 5.1000004f, 2.0999999f, 0x46787878, 2, -1, zero_vector, 1, 2, 6, 1);
            particle_spawn_burst_0035F480(&blast->position, 0x14, 6.0f, 4.5f, 0x2D787878, 2, 1, zero_vector, 1, 2, 6, 1);
            blast->state = 2;
        }
    } else if (blast->state == 2) {
        f32 a = vars->implosion_size + 0.4f;
        f32 b = D_L01_001DD708 + 0.5f;
        f32 c = nitro_blast_band_radius + 0.7f;
        vars->implosion_size = a;
        D_L01_001DD708 = b;
        nitro_blast_band_radius = c;
        if (1.6f < a) {
            vars->implosion_size = 1.6f;
        }
        if (timer_tick(&vars->blast_frames) == 0) {
            pos = blast->position;
            pos.w = 2.0f;
            if (sphere_frustum_classify(&pos, 100.0f) != -1) {
                s32 t;
                t = vars->dome_alpha - 4;
                nitro_blast_dome_mesh_scale += 0.8f;
                vars->dome_alpha = t;
                if (t < 0) {
                    vars->dome_alpha = 0;
                }
                draw_callback2_add(nitro_blast_dome_draw, blast);
                draw_callback2_add(nitro_blast_bands_draw, blast);
                draw_callback2_add(nitro_blast_ring_strip, blast);
            }
            nitro_blast_smoke(blast);
            if (gun_row_0035F480()->level >= 3) {
                hit_count = ball_damage(&blast->position, 0, blast, 0, (1.0f - (f32)vars->blast_frames / 17.0f) * 5.0f + 2.0f);
            } else {
                hit_count = ball_damage(&blast->position, 0, blast, 0, (1.0f - (f32)vars->blast_frames / 17.0f) * 4.0f + 2.0f);
            }
            for (k = 0; k < hit_count; k++) {
                if (moby_damage_record(ball_touched_mobys[k]) == 0) {
                    if (!(ball_touched_mobys[k]->mode_flags & 0x4000)) {
                        continue;
                    }
                }
                if (ball_touched_mobys[k] == hero_h.body_moby) {
                    if (ball_touched_mobys[k]->oclass != 0x1865) {
                        continue;
                    }
                }
                if (ball_touched_mobys[k]->oclass == 0x185A) {
                    continue;
                }
                vec_sub_ab(&vel, &ball_touched_mobys[k]->position, &blast->position);
                vec_set_length(&vel, &vel, 1.5f);
                vec_set_length(&info, &info, 1.0f);
                damage = gun_row_0035F480()->damage;
                if (vars->lethal != 0) {
                    damage = 2000.0f;
                }
                damage_info_fill(&info, blast, 0x1030000, damage, &vel);
                info.vec = vel;
                info.flag = 1;
                info.vec.w = 5627.9248f;
                info.unk_18 = 5;
                info.unk_19 = 3;
                info.source_class = ball_touched_mobys[k]->oclass;
                info.attacker = (u8 *)blast;
                if (vars->lethal != 0) {
                    info.attacker = 0;
                }
                damage_queue(ball_touched_mobys[k], &info);
                weapon_acid_mod(ball_touched_mobys[k], 0x77, vars->source);
            }
        } else {
            blast->state = 3;
        }
    } else if (blast->state == 3) {
        moby_remove(blast);
    }
}
/* localdecomp:end func_L01_0035F480 */

/* localdecomp:start func_L01_0035FEB8 */
/* Sets a Nitro blast's state to 3, so that its next update removes it. */
void nitro_blast_dismiss(struct Moby *blast) {
    blast->state = 3;
}
/* localdecomp:end func_L01_0035FEB8 */

/* localdecomp:start func_L01_0035FEC8 */
#include "vu0.h"
extern u8 nitro_weapon_row[];
extern struct WeaponRow weapon_table_l01_0035FEC8[];
/* One frame of the Nitro blast's debris effects: three rising smoke puffs tinted by the gun's
   level, and a ray particle in a small random direction. */
void nitro_blast_smoke(struct NitroBlastSmokeRecord *blast) {
    extern void gravity_direction(void *,void *,s32);
    extern f32 rand_range(f32,f32);
    extern f32 rand_angle(void);
    extern void dir_from_angles(void *,f32,f32,f32);
    extern f32 rand_range_signed(f32,f32);
    extern s32 rand_int(s32,s32);
    extern struct Particle *particle_spawn_glow(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);
    extern void rand_direction(void *,f32,f32);
    extern void vec_set_length(void *,void *,f32);
    extern struct Particle *particle_spawn_ray(void *,void *,s32,f32);
    vu0_v4 scratch,vel,pos;
    s32 i,gun_level;
    f32 yaw,pitch,size;
    u8 *particle;
    s32 color;
    gravity_direction(&blast->pos,&scratch,1);
    gun_level=((struct WeaponRow *)(nitro_weapon_row[0]*sizeof(struct WeaponRow)+(s32)weapon_table_l01_0035FEC8))->level;
    for(i=2;i>=0;i--) {
        pitch=rand_range(-0.9599310755729675f,-1.3962633609771729f);
        yaw=rand_angle();
        dir_from_angles(&vel,rand_range(0.0f,0.5f)*0.020000001415610313f,yaw,pitch);
        size=rand_range(0.65f,0.85f)*210000.0f;
        pos.x=blast->pos.x+rand_range_signed(0.0f,0.3f);
        pos.y=blast->pos.y+rand_range_signed(0.0f,0.3f);
        pos.z=blast->pos.z+rand_range_signed(0.0f,0.3f);
        color=0x28323232;
        if(gun_level>=2) color=(color&0xFF000000)|0x204080;
        particle=particle_spawn_glow(&pos,&vel,color,0x08101010,size,0.5f,rand_int(12,21),1,1,-1,1);
        if(particle) {
            particle[2]=particle_type_textures[0x5b][1];
            if(gun_level==2) particle[2]=particle_type_textures[0x5b][3];
            if(gun_level==3) particle[2]=particle_type_textures[0x5b][3];
        }
    }
    rand_direction(&vel,0.0f,0.025f);
    vec_add_ab(&vel,&vel,&blast->pos);
    vec_sub_ab(&pos,&blast->pos,&vel);
    vec_set_length(&pos,&pos,-0.015000000596046448f);
    particle_spawn_ray(&vel,&pos,17,5.0f);
}
/* localdecomp:end func_L01_0035FEC8 */

/* localdecomp:start func_L01_00360170 */
#include "vu0.h"
extern f32 nitro_blast_fire_ring_shrink;
__asm__(".extern D_L01_001DD710, 4");
extern u8 hero_position[];
/* Draws the Nitro blast's fire ring: twenty points on a circle facing the hero, joined by a
   glowing ribbon. The ring widens as a shared value counts down. */
void nitro_blast_ring_strip(struct Moby *blast) {
    extern void gravity_direction(void *, void *, s32);
    extern void vec_set_length(void *, void *, f32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern void gravity_up(void *, void *);
    extern void quaternion_from_axis_angle(void *, void *, f32);
    extern void quat_rotate_vec(void *, void *, void *);
    extern void vec_scale(vu0_q *, vu0_q *, f32);
    extern void vec_jitter(void *, f32);
    extern void ribbon_strip_draw(void *, s32, s32, s32, f32, f32, f32);
    vu0_v4 hero_pos;
    vu0_v4 angles;
    vu0_v4 forward;
    vu0_v4 ring_points[20];
    vu0_v4 centre;
    vu0_v4 offset;
    vu0_v4 transformed;
    vu0_v4 rim_direction;
    struct NitroBlastVars *vars = blast->pvar;
    s32 i;
    f32 shrink, radius, depth, angle_step;
    nitro_blast_fire_ring_shrink -= 0.0275f;
    shrink = nitro_blast_fire_ring_shrink;
    if (shrink < 0.0f) shrink = 0.0f;
    *(vu0_q *)&hero_pos = *(vu0_q *)hero_position;
    gravity_direction(&hero_pos, &angles, 1);
    angle_step = 0.31415927f;
    vec_set_length(&forward, ((struct VeldinEventsHeroPosition *)hero_position)->unk_2540 + 0xc0, 1.0f);
    radius = (1.0f - shrink) * 10.0f + 0.05f;
    depth = (1.0f - shrink) * 0.5f;
    if (hero_ground_carry_check()) vec_copy_unless_flag(vars, vars);
    centre = vars->velocity;
    gravity_up(&blast->position, &offset);
    vec_set_length(&offset, &offset, 0.75f);
    vec_add_ab(&centre, &offset, &centre);
    for (i = 0; i < 20; i++) {
        quaternion_from_axis_angle(&rim_direction, &angles, i * angle_step);
        quat_rotate_vec(&transformed, &forward, &rim_direction);
        vec_scale((vu0_q *)&transformed, (vu0_q *)&transformed, radius);
        vec_jitter(&transformed, depth);
        vec_add_ab(&ring_points[i], &centre, &transformed);
    }
    ribbon_strip_draw(ring_points, vars->blast_frames * 5, vars->blast_frames * 5, 20, 0.4f, 0.9f, 0.2f);
}
/* localdecomp:end func_L01_00360170 */

/* localdecomp:start func_L01_00360398 */
typedef struct {
    vu0_v4 p[4];
    s32 color[4];
    f32 uv[8];
    long zero, texture, state, mode;
} RibbonQuadPacket;
extern struct WeaponRow weapon_table_l01_00360398[];
extern f32 D_L01_001DD714_00360398;
__asm__(".extern D_L01_001DD714_00360398, 4");
/* Draws a ribbon through count points, turned to face the camera: a continuous textured core,
   then a glow quad over each segment, stretched past its ends. The glow color follows the gun's
   level; the ends fade out. */
void ribbon_strip_draw(vu0_v4 *points, s32 core_alpha, s32 glow_alpha, s32 point_count, f32 core_width, f32 glow_width, f32 stretch) {
    extern long fx_tex0(s32);
    extern void vec3_cross(void *, void *, void *);
    extern f32 vec_length(void *);
    extern void vec_scale(void *, void *, f32);
    extern void fx_quad_draw(void *, s32, s32);
    extern void packet_set_gs_register(s32, unsigned long);
    RibbonQuadPacket core;
    RibbonQuadPacket glow;
    vu0_v4 side;
    vu0_v4 offset;
    vu0_v4 view;
    vu0_v4 along;
    vu0_v4 segment_start, segment_end;
    vu0_v4 to_start, to_end;
    vu0_v4 toward;
    vu0_v4 extend;
    f32 length;
    f32 length0;
    f32 length1;
    f32 scale;
    s32 core_colour, glow_colour;
    s32 gun_level;
    s32 i;

    core.texture = fx_tex0(14);
    core_colour = (core_alpha << 24) | 0x7F7F7F;
    core.mode = 0x8000000048L;
    core.state = 0xFF9000000260L;
    core.zero = 0;
    core.color[3] = core_colour;
    core.color[2] = core_colour;
    core.color[1] = core_colour;
    core.color[0] = core_colour;
    glow.texture = fx_tex0(16);
    glow_colour = (glow_alpha << 24) | 0x7F2020;
    gun_level = ((struct WeaponRow *)(nitro_weapon_row[0] * sizeof(struct WeaponRow) + (s32)weapon_table_l01_00360398))->level;
    if (gun_level == 2) glow_colour = (glow_alpha << 24) | 0x204080;
    else if (gun_level == 3) glow_colour = (glow_alpha << 24) | 0x10107F;
    glow.mode = core.mode;
    glow.state = core.state;
    glow.zero = core.zero;
    glow.color[3] = glow_colour;
    glow.color[2] = glow_colour;
    glow.color[1] = glow_colour;
    glow.color[0] = glow_colour;
    glow.uv[0] = 0.0f;
    glow.uv[1] = 0.0f;
    glow.uv[2] = 0.0f;
    glow.uv[3] = 1.0f;
    glow.uv[4] = 1.0f;
    glow.uv[5] = 0.0f;
    glow.uv[6] = 1.0f;
    glow.uv[7] = 1.0f;
    core.uv[0] = D_L01_001DD714_00360398 + 0.0f;
    core.uv[1] = 0.0f;
    core.uv[2] = D_L01_001DD714_00360398 + 0.0f;
    core.uv[3] = 1.0f;
    core.uv[4] = D_L01_001DD714_00360398 + 1.0f;
    core.uv[5] = 0.0f;
    core.uv[6] = D_L01_001DD714_00360398 + 1.0f;
    core.uv[7] = 1.0f;
    vec_sub_ab(&view, &points[0], camera_transform);
    vec_sub_ab(&along, &points[1], &points[0]);
    vec3_cross(&side, &along, &view);
    length = vec_length(&side);
    if (length != 0.0f) length = 1.0f / length;
    vec_scale(&side, &side, core_width * length);
    vec_add_ba(&core.p[0], &points[0], &side);
    vec_sub_ab(&core.p[1], &points[0], &side);
    for (i = 1; i < point_count - 1; i++) {
        vec_sub_ab(&view, &points[i], camera_transform);
        vec_sub_ab(&along, &points[i + 1], &points[i]);
        vec3_cross(&side, &along, &view);
        length = vec_length(&side);
        if (length != 0.0f) length = 1.0f / length;
        vec_scale(&side, &side, core_width * length);
        vec_add_ba(&core.p[2], &points[i], &side);
        vec_sub_ab(&core.p[3], &points[i], &side);
        if (i == 1) {
            core.color[1] = 0x7F7F7F;
            core.color[0] = 0x7F7F7F;
        } else if (i == point_count - 2) {
            core.color[3] = 0x7F7F7F;
            core.color[2] = 0x7F7F7F;
        } else if (i == 2) {
            core.color[1] = core_colour;
            core.color[0] = core_colour;
        }
        fx_quad_draw(&core, 0, 0);
        core.p[0] = core.p[2];
        core.p[1] = core.p[3];
    }
    for (i = 0; i < point_count - 1; i++) {
        vec_sub_ab(&to_start, &points[i], camera_transform);
        vec_sub_ab(&to_end, &points[i + 1], camera_transform);
        length0 = vec_length(&to_start);
        length1 = vec_length(&to_end);
        if (length1 < length0) {
            if (length1 == 0.0f) to_end = to_start;
            else vec_scale(&to_end, &to_end, length0 / length1);
        } else {
            if (length0 == 0.0f) to_start = to_end;
            else vec_scale(&to_start, &to_start, length1 / length0);
        }
        vec_add_ba(&segment_start, camera_transform, &to_start);
        vec_add_ab(&segment_end, camera_transform, &to_end);
        vec_sub_ba(&along, &segment_end, &segment_start);
        vec_scale(&extend, &along, stretch);
        vec_sub_ab(&segment_start, &segment_start, &extend);
        vec_add_ab(&segment_end, &segment_end, &extend);
        vec_sub_ba(&toward, camera_transform, &segment_start);
        vec3_cross(&side, &toward, &along);
        scale = vec_length(&side);
        if (scale != 0.0f) scale = 1.0f / scale;
        /* the group's loop notes make flow count glow_width at loop depth 3 (4 refs), so global
           alloc gives glow_width $f23 before stretch, as retail; rac2 precedent for the same effect:
           src/game/0034CEA0-menu-g8.c (do { } while (0) so a register's refs count deeper) */
        do {
            vec_scale(&offset, &side, glow_width * scale);
            vec_add_ba(&glow.p[0], &segment_start, &offset);
            vec_sub_ab(&glow.p[1], &segment_start, &offset);
            vec_add_ba(&glow.p[2], &segment_end, &offset);
            vec_sub_ab(&glow.p[3], &segment_end, &offset);
        } while (0);
        if (i == 0) {
            glow.color[1] = 0x7F2020;
            glow.color[0] = 0x7F2020;
        } else if (i == point_count - 2) {
            glow.color[3] = 0x7F2020;
            glow.color[2] = 0x7F2020;
        } else if (i == 1) {
            glow.color[1] = glow_colour;
            glow.color[0] = glow_colour;
        }
        fx_quad_draw(&glow, 0, 0);
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L01_00360398 */

/* localdecomp:start func_L01_003609D0 */
extern void nitro_blast_dome_inner_draw_003609D0(void *);
extern void nitro_blast_dome_draw(void *);

extern void nitro_blast_dome_outer_draw_003609D0();
/* Draw callback for the Nitro blast's dome: draws its wider mesh, then its narrower one. */
void nitro_blast_dome_draw(void *blast) {
    nitro_blast_dome_outer_draw_003609D0(blast);
    nitro_blast_dome_inner_draw_003609D0(blast);
}
/* localdecomp:end func_L01_003609D0 */

/* localdecomp:start func_L01_00360A00 */
extern void packet_set_gs_register(s32, s32);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern s16 screen_state[];

/* Draws the Nitro blast's full-screen flash: grey 0x80 added over the whole frame. */
void nitro_blast_flash(void) {
    packet_set_gs_register(66, 72);
    fx_screen_rect(0, screen_state[0xA9], 0, screen_state[0xA8], (s32)0x80808080);
}
/* localdecomp:end func_L01_00360A00 */

/* localdecomp:start func_L01_00360A48 */
#include "vu0.h"
typedef struct {
    u8 pad00[0x18];
    f32 size;
    u8 pad1C[0x14];
    f32 turn;
    f32 progress;
} S_00360A48;
typedef struct {
    vu0_v4 p[4];
    s32 unk_40, unk_44, unk_48, unk_4C;
    f32 uv[4][2];
    long tag0, texture, tag1, tag2;
} NitroImplosionQuad;
extern f32 nitro_spin_angle_1;
extern f32 nitro_spin_angle_2;
extern f32 nitro_spin_angle_3;
extern f32 nitro_spin_angle_4;
extern f32 nitro_spin_angle_5;
extern f32 nitro_spin_angle_6;
__asm__(".extern D_L01_001DD718, 4");
__asm__(".extern D_L01_001DD71C, 4");
__asm__(".extern D_L01_001DD720, 4");
__asm__(".extern D_L01_001DD724, 4");
__asm__(".extern D_L01_001DD728, 4");
__asm__(".extern D_L01_001DD72C, 4");
extern u8 hero_gravity_down[];

/* Draws the Nitro blast's implosion: spinning billboards and glows colored by the gun's level
   and, when the camera is more than 6 u away, a fan of 32 triangles that redraws the screen
   behind it with its texture coordinates pulled inwards, then a tint pass. */
void nitro_blast_implosion_draw(struct Moby *blast) {
    extern u8 nitro_weapon_row[];
    extern struct WeaponRow weapon_table_l01_00360A48[];
    extern f32 rand_range(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);
    extern void fx_masked_disc(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, s32);
    extern f32 vec_distance_squared(void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern void fx_quad_draw(void *, s32, s32);
    extern void packet_set_gs_register_00360A48(s32, unsigned long);
    extern void world_to_screen_uv(void *, f32 *, f32 *);
    vu0_v4 offset;
    vu0_v4 to_camera;
    vu0_v4 up_axis;
    vu0_v4 side_axis;
    vu0_v4 fan_centre;
    vu0_v4 apex;
    vu0_v4 previous_rim;
    vu0_v4 rim_point;
    vu0_v4 scratch;
    NitroImplosionQuad packet;
    S_00360A48 *vars;
    s32 second_colour, dark_colour, glow_colour_a, glow_colour_b, glow_colour_c;
    s32 gun_level;
    f32 camera_dist2, progress, bulge, b, pinch, angle, sine, cosine;
    f32 *px, *py;
    u8 *centre;
    u8 *pp;
    s32 i, j, k;

    dark_colour = 0x7F400505;
    second_colour = 0x7F200505;
    glow_colour_a = 0x35FF0032;
    glow_colour_b = 0x35804020;
    glow_colour_c = 0x357F2020;
    vars = blast->pvar;
    nitro_spin_angle_1 = angle_add(nitro_spin_angle_1, rand_range(-1.0f, -2.0f) * 0.017453292f);
    nitro_spin_angle_4 = angle_add(nitro_spin_angle_4, rand_range(-2.0f, -4.0f) * 0.017453292f);
    nitro_spin_angle_2 = angle_add(nitro_spin_angle_2, rand_range(-1.0f, -3.0f) * 0.017453292f);
    nitro_spin_angle_5 = angle_add(nitro_spin_angle_5, rand_range(-3.0f, -5.0f) * 0.017453292f);
    nitro_spin_angle_3 = angle_add(nitro_spin_angle_3, rand_range(-1.0f, -3.0f) * 0.017453292f);
    nitro_spin_angle_6 = angle_add(nitro_spin_angle_6, rand_range(-1.0f, -4.0f) * 0.017453292f);
    gun_level = ((struct WeaponRow *)(nitro_weapon_row[0] * sizeof(struct WeaponRow) + (s32)weapon_table_l01_00360A48))->level;
    if (gun_level == 2) {
        dark_colour = 0x7F050510;
        second_colour = 0x7F050520;
        glow_colour_a = 0x35104080;
        glow_colour_b = 0x35204080;
        glow_colour_c = 0x354080FF;
    } else if (gun_level == 3) {
        dark_colour = 0x7F050540;
        second_colour = 0x7F050520;
        glow_colour_a = 0x3532007F;
        glow_colour_b = 0x35204080;
        glow_colour_c = 0x3520207F;
    }
    centre = &blast->position;
    fx_billboard(centre, 0x49, dark_colour, 0, vars->size * 1.2f * 2.0f, 0.01f, nitro_spin_angle_5);
    fx_billboard(centre, 0x49, second_colour, 0, vars->size * 1.1f * 2.0f, 0.01f, -nitro_spin_angle_6);
    fx_billboard(centre, 0x49, dark_colour, 0, vars->size * 0.9f * 2.0f, 0.01f, nitro_spin_angle_4);
    fx_billboard(centre, 0x49, second_colour, 0, vars->size * 2.0f, 0.01f, -nitro_spin_angle_4);
    fx_billboard(centre, 0x4A, dark_colour, 0, vars->size * 1.2f * 2.0f, 0.01f, -nitro_spin_angle_5);
    fx_billboard(centre, 0x4A, second_colour, 0, vars->size * 1.1f * 2.0f, 0.01f, nitro_spin_angle_6);
    fx_billboard(centre, 0x4A, dark_colour, 0, vars->size * 0.9f * 2.0f, 0.01f, -nitro_spin_angle_4);
    fx_billboard(centre, 0x4A, second_colour, 0, vars->size * 2.0f, 0.01f, nitro_spin_angle_4);
    fx_masked_disc(centre, 0x47, 0x48, glow_colour_a, vars->size * 1.4f * 2.0f, 1.0f, 1.0f, nitro_spin_angle_1, -nitro_spin_angle_4, 0.0f, 0);
    fx_masked_disc(centre, 0x47, 0x48, glow_colour_b, vars->size * 1.4f * 2.0f, 1.0f, 1.0f, -nitro_spin_angle_2, nitro_spin_angle_5, 0.05f, 0);
    fx_masked_disc(centre, 0x47, 0x48, glow_colour_c, vars->size * 1.4f * 2.0f, 1.0f, 1.0f, nitro_spin_angle_3, -nitro_spin_angle_6, 0.1f, 0);
    camera_dist2 = vec_distance_squared(camera_transform, centre);
    if (36.0f < camera_dist2) {
        progress = vars->progress;
        if (1.0f < progress) {
            vars->progress = 1.0f;
        } else if (progress < 0.0f) {
            vars->progress = 0.0f;
        }
        bulge = fast_cos(progress * 3.1415927f);
        vec_sub_ba(&to_camera, camera_transform, &blast->position);
        pinch = (1.0f - bulge) * 0.5f * 0.6f;
        vec_set_length(&to_camera, &to_camera, vars->progress + 2.0f);
        vec_set_length(&side_axis, hero_gravity_down, 1.0f);
        vec3_cross(&side_axis, &to_camera, &side_axis);
        vec_set_length(&side_axis, &side_axis, vars->progress + 2.0f);
        vec3_cross(&up_axis, &side_axis, &to_camera);
        vec_set_length(&up_axis, &up_axis, vars->progress + 1.0f);
        vec_set_length(&offset, &side_axis, -0.5f);
        vec_add_ba(&fan_centre, &blast->position, &offset);
        vec_add_ba(&apex, &fan_centre, &to_camera);
        vec_scale(&offset, &to_camera, 0.5f);
        vec_add_ab(&fan_centre, &fan_centre, &to_camera);
        vars->turn = angle_add(vars->turn, 0.0558505394f);
        angle = vars->turn;
        i = 0;
        do {
            rim_point = fan_centre;
            sine = fast_cos(angle);
            cosine = fast_sin(angle);
            if (sine != 0.0f) {
                vec_scale(&scratch, &side_axis, sine);
                vec_add_ab(&rim_point, &rim_point, &scratch);
            }
            if (cosine != 0.0f) {
                vec_scale(&scratch, &up_axis, cosine);
                vec_add_ab(&rim_point, &rim_point, &scratch);
            }
            if (i != 0) {
                fx_quad_setup(&packet, 0x4D, 1, 0x80);
                packet.tag2 = 0x800000004AL;
                packet.p[0] = previous_rim;
                packet.p[1] = rim_point;
                packet.unk_40 = packet.unk_44 = packet.unk_48 = packet.unk_4C = 0x80808080;
                packet.uv[0][0] = 0.0f;
                packet.uv[0][1] = 0.0f;
                packet.uv[1][0] = 1.0f;
                packet.uv[1][1] = 0.0f;
                packet.uv[2][0] = 0.0f;
                packet.uv[2][1] = 1.0f;
                packet.uv[3][0] = 1.0f;
                packet.uv[3][1] = 1.0f;
                packet.p[2] = apex;
                packet.p[3] = apex;
                packet_set_gs_register_00360A48(0x47, 0x31001);
                fx_quad_draw(&packet, 0, 0);
                for (j = 0; j < 4; j++) {
                    world_to_screen_uv(&packet.p[j], &packet.uv[j][0], &packet.uv[j][1]);
                }
                scratch.x = (packet.uv[0][0] + packet.uv[1][0]) * 0.5f;
                scratch.y = (packet.uv[0][1] + packet.uv[1][1]) * 0.5f;
                for (k = 0; k < 2; k++) {
                    packet.uv[2 + k][0] += (scratch.x - packet.uv[2 + k][0]) * pinch;
                    packet.uv[2 + k][1] += (scratch.y - packet.uv[2 + k][1]) * pinch;
                }
                fx_quad_setup(&packet, -1, 1, 0x80);
                packet.tag0 = 5;
                packet.tag2 = 0x8000000054L;
                packet_set_gs_register_00360A48(0x47, 0x53001);
                fx_quad_draw(&packet, 0, 0);
                packet_set_gs_register_00360A48(0x47, 0x5360B);
            }
            previous_rim = rim_point;
            angle = angle_add(angle, 0.19634955f);
            i++;
        } while (i < 33);
    }
}
/* localdecomp:end func_L01_00360A48 */

/* localdecomp:start func_L01_003612E0 */
extern f32 sphere_band_vertices[][3];
extern s32 sphere_band_colours[];
extern f32 sphere_band_uvs[];
extern void packet_set_gs_register_003612E0(s32, unsigned long);
extern long fx_tex0(s32);
extern void fx_strip_vu1_setup(void);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec4_transform(void *, void *, void *);
extern void fx_strip(s32, void *, void *, void *, s32);

/* Draws a textured band of a sphere: 20 segments spanning the given sweep of yaw between two
   pitch angles (all in degrees), placed by matrix, in one color, added when blend is set. */
void sphere_band_draw(vu0_q *matrix, f32 sweep_degrees, f32 pitch_low, f32 pitch_high, s32 texture, f32 unused, s32 colour, s32 additive)
{
    vu0_v4 direction;
    vu0_v4 point;
    f32 step, angle, t, u, radians_per_degree, segments;
    s32 i;

    packet_set_gs_register_003612E0(8, 0);
    packet_set_gs_register_003612E0(20, 0xFF9000000260UL);
    packet_set_gs_register_003612E0(71, 0x513F1);
    packet_set_gs_register_003612E0(6, fx_tex0(texture));
    if (additive) {
        packet_set_gs_register_003612E0(66, 0x8000000048UL);
    } else {
        packet_set_gs_register_003612E0(66, 0x8000000041UL);
    }
    radians_per_degree = 0.017453292f;
    fx_strip_vu1_setup();
    segments = 20.0f;
    step = sweep_degrees * radians_per_degree / segments;
    for (i = 0; i < 42; i += 2) {
        t = i / 2;
        angle = angle_wrap_front(t * step);
        fast_cos(angle);
        u = t / segments;
        sphere_band_colours[i] = colour;
        sphere_band_colours[i + 1] = colour;
        sphere_band_uvs[i * 2] = u;
        sphere_band_uvs[i * 2 + 1] = 0.0f;
        sphere_band_uvs[i * 2 + 2] = u;
        sphere_band_uvs[i * 2 + 3] = 1.0f;
        dir_from_angles(&direction, 1.0f, angle, pitch_low * radians_per_degree);
        direction.w = 1.0f;
        vec4_transform(&point, &direction, matrix);
        sphere_band_vertices[i][0] = point.x;
        sphere_band_vertices[i][1] = point.y;
        sphere_band_vertices[i][2] = point.z;
        dir_from_angles(&direction, 1.0f, angle, pitch_high * radians_per_degree);
        direction.w = 1.0f;
        vec4_transform(&point, &direction, matrix);
        sphere_band_vertices[i + 1][0] = point.x;
        sphere_band_vertices[i + 1][1] = point.y;
        sphere_band_vertices[i + 1][2] = point.z;
    }
    fx_strip(42, sphere_band_vertices, sphere_band_colours, sphere_band_uvs, 1);
}
/* localdecomp:end func_L01_003612E0 */

/* localdecomp:start func_L01_00361568 */


extern void matrix_from_angles(vu0_q *, vu0_v4 *);
extern void mat4_multiply(vu0_q *, void *, vu0_q *);
extern void vec_scale(vu0_q *, vu0_q *, f32);
extern void sphere_band_draw(vu0_q *, f32, f32, f32, s32, f32, s32, s32);

/* Draws a sphere band (`sphere_band_draw`) at center, turned by roll about the z axis of the
   given matrix and scaled, added. */
void sphere_band_draw_at(vu0_v4 *centre, void *orientation, s32 texture, f32 roll, f32 scale, f32 pitch_low, f32 pitch_high, f32 unused, s32 colour, f32 sweep_degrees) {
    vu0_v4 angles;
    vu0_q roll_matrix[4];
    vu0_q matrix[4];

    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = roll;
    angles.w = 1.0f;
    matrix_from_angles(roll_matrix, &angles);
    mat4_multiply(matrix, orientation, roll_matrix);
    vec_scale(&matrix[0], &matrix[0], scale);
    vec_scale(&matrix[1], &matrix[1], scale);
    vec_scale(&matrix[2], &matrix[2], scale);
    *(vu0_v4 *)&matrix[3] = *centre;
    sphere_band_draw(matrix, sweep_degrees, pitch_low, pitch_high, texture, unused, colour, 1);
}
/* localdecomp:end func_L01_00361568 */

#include "vu0.h"
/* localdecomp:start func_L01_00361690 */
extern struct WeaponRow weapon_table_l01_00361690[];
extern u8 *hero_moby[];
__asm__(".extern D_L01_001DD718, 4");
__asm__(".extern D_L01_001DD724, 4");
__asm__(".extern D_L01_001DD71C, 4");
__asm__(".extern D_L01_001DD728_00361690, 4");
extern f32 nitro_spin_angle_5_00361690;
__asm__(".extern D_L01_001DD720, 4");
__asm__(".extern D_L01_001DD72C, 4");
__asm__(".extern D_L01_001DD70C, 4");
extern f32 nitro_blast_band_angle_0;
extern f32 nitro_blast_band_angle_1;
__asm__(".extern D_L01_001E1AA8, 4");
extern f32 nitro_blast_band_angle_2;
__asm__(".extern D_L01_001E1AAC, 4");
extern f32 nitro_blast_band_angle_3;
__asm__(".extern D_L01_001E1AB0, 4");
extern f32 nitro_blast_band_angle_4;
extern f32 nitro_blast_band_angle_5;
/* Advances the Nitro blast's six billboard spin angles and, from the gun's V2, draws six
   spinning sphere bands round the blast, turned along the line from the hero and fading with the
   blast timer. */
void nitro_blast_bands_draw(struct Moby *blast) {
    extern f32 rand_range(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 vec_length_xy(f32 *);
    extern f32 fast_atan2(f32, f32);
    extern void sphere_band_draw_at(vu0_v4 *, void *, s32, f32, f32, f32, f32, f32, s32, f32);
    vu0_q matrix[4];
    vu0_v4 rotation, from_hero;
    struct NitroBlastVars *vars=blast->pvar;
    s32 colour;
    nitro_spin_angle_1=angle_add(nitro_spin_angle_1,rand_range(-1.0f,-2.0f)*0.017453292f);
    nitro_spin_angle_4=angle_add(nitro_spin_angle_4,rand_range(-2.0f,-4.0f)*0.017453292f);
    nitro_spin_angle_2=angle_add(nitro_spin_angle_2,rand_range(-1.0f,-3.0f)*0.017453292f);
    nitro_spin_angle_5_00361690=angle_add(nitro_spin_angle_5_00361690,rand_range(-3.0f,-5.0f)*0.017453292f);
    nitro_spin_angle_3=angle_add(nitro_spin_angle_3,rand_range(-1.0f,-3.0f)*0.017453292f);
    nitro_spin_angle_6=angle_add(nitro_spin_angle_6,rand_range(-1.0f,-4.0f)*0.017453292f);
    if (((struct WeaponRow *)((u32)nitro_weapon_row[0] * 240 + (u32)weapon_table_l01_00361690))->level) {
        vec_sub_ab(&from_hero, &blast->position, hero_moby[0] + 0x10);
        blast = (struct Moby *)&blast->position;
        rotation.x=0.0f;
        rotation.y=fast_atan2(vec_length_xy((f32 *)&from_hero),from_hero.z)+-0.34906584f;
        rotation.z=fast_atan2(from_hero.x,from_hero.y);
        rotation.w=1.0f;
        matrix_from_angles(matrix,&rotation);
        colour=(vars->blast_frames*14 << 24)|0x608070;
        nitro_blast_band_angle_0=angle_add(nitro_blast_band_angle_0,0.1221730486f);
        sphere_band_draw_at((vu0_v4 *)blast,matrix,29,nitro_blast_band_angle_0,nitro_blast_band_radius*1.5f*0.2f,25.0f,35.0f,0.0f,colour,180.0f);
        nitro_blast_band_angle_1=angle_add(nitro_blast_band_angle_1,0.2094395161f);
        sphere_band_draw_at((vu0_v4 *)blast,matrix,29,nitro_blast_band_angle_1,nitro_blast_band_radius*1.7f*0.2f,10.0f,20.0f,0.0f,colour,180.0f);
        nitro_blast_band_angle_2=angle_add(nitro_blast_band_angle_2,0.2967059612f);
        sphere_band_draw_at((vu0_v4 *)blast,matrix,29,nitro_blast_band_angle_2,nitro_blast_band_radius*2.0f*0.2f,-2.0f,7.0f,0.0f,colour,180.0f);
        nitro_blast_band_angle_3=angle_add(nitro_blast_band_angle_3,0.3316125572f);
        sphere_band_draw_at((vu0_v4 *)blast,matrix,29,nitro_blast_band_angle_3,nitro_blast_band_radius*1.8f*0.2f,-5.0f,-10.0f,0.0f,colour,180.0f);
        nitro_blast_band_angle_4=angle_add(nitro_blast_band_angle_4,0.2792526782f);
        sphere_band_draw_at((vu0_v4 *)blast,matrix,29,nitro_blast_band_angle_4,nitro_blast_band_radius*1.7f*0.2f,-12.0f,-18.0f,0.0f,colour,180.0f);
        nitro_blast_band_angle_5=angle_add(nitro_blast_band_angle_5,0.2094395161f);
        sphere_band_draw_at((vu0_v4 *)blast,matrix,29,nitro_blast_band_angle_5,nitro_blast_band_radius*1.5f*0.2f,5.0f,15.0f,0.0f,colour,180.0f);
    }
}
/* localdecomp:end func_L01_00361690 */

/* localdecomp:start func_L01_00361AC0 */
#include "vu0.h"
__asm__(".extern D_L01_001DD730, 4");
__asm__(".extern D_L01_001DD734, 4");
__asm__(".extern D_L01_001DD738, 4");
__asm__(".extern D_L01_001DD73C, 4");
__asm__(".extern D_L01_001DD740, 4");
__asm__(".extern D_L01_001DD744, 4");
__asm__(".extern D_L01_001DD748, 4");
__asm__(".extern D_L01_001DD704, 4");
typedef struct {
    vu0_v4 corner[4];
    s32 unk_40,unk_44,unk_48,unk_4C;
    f32 uv[4][2];
    unsigned long tag0, texture, tag1, tag2;
} NitroDomeQuad;
extern s32 nitro_dome_blend_a, nitro_dome_blend_b, nitro_dome_blend_c, nitro_dome_blend_d, nitro_dome_blend_fix, nitro_dome_texture;
extern s32 nitro_dome_colour;
extern struct WeaponRow weapon_table_l01[];
extern s16 nitro_dome_quads[][8];
extern vu0_v4 nitro_dome_vertices[];
extern f32 nitro_dome_uvs[][2];
extern f32 nitro_dome_uvs_v[][2];
extern struct Hero hero_00361AC0;
/* Draws the wider of the Nitro blast dome's two meshes: 64 quads from a shared table, scaled to
   twice the radius (a quarter in height), turned by the hero's matrix and placed at the blast.
   It also picks the dome color from the gun's level. */
void nitro_blast_dome_outer_draw(struct Moby *blast) {
    extern long fx_tex0(s32);
    extern void gravity_direction(void *, void *, s32);
    extern void vec_scale(vu0_q *, vu0_q *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void fx_quad_draw(void *, void *, s32);
    NitroDomeQuad strip;
    vu0_v4 basis[3];
    vu0_v4 lift;
    s32 i,j;
    f32 *u0,*v0;
    struct NitroBlastVars *vars=blast->pvar;
    strip.texture=fx_tex0(nitro_dome_texture);
    strip.tag1=0xFF9000000260UL;
    strip.tag2=(long)nitro_dome_blend_a | ((long)nitro_dome_blend_b<<2) | ((long)nitro_dome_blend_c<<4) | ((long)nitro_dome_blend_d<<6) | ((long)nitro_dome_blend_fix<<32);
    qzero(&basis[0]); qzero(&basis[1]); qzero(&basis[2]);
    strip.tag0=0;
    basis[0].x=vars->radius+vars->radius;
    basis[1].y=vars->radius+vars->radius;
    basis[2].z=vars->radius*0.25f;
    {
        s32 gun_level=((struct WeaponRow *)(nitro_weapon_row[0]*sizeof(struct WeaponRow)+(s32)weapon_table_l01))->level;
        if(gun_level==1) nitro_dome_colour=0x300505;
        else if(gun_level==2) nitro_dome_colour=0x204080;
        else if(gun_level==3) nitro_dome_colour=0x204080;
    }
    strip.unk_40=strip.unk_44=strip.unk_48=strip.unk_4C=nitro_dome_colour+(vars->dome_alpha<<24);
    gravity_direction(vars,&lift,1);
    vec_scale((vu0_q *)&lift,(vu0_q *)&lift,0.25f);
    u0=&strip.uv[0][0];
    v0=&strip.uv[0][1];
    for(i=0;i<64;) {
        s32 next=i+1;
        s16 *quad=&nitro_dome_quads[i][0];
        vu0_v4 *corner=strip.corner;
        f32 *v=v0;
        f32 *u=u0;
        for(j=3;j>=0;j--) {
            s32 uv_index=quad[1];
            vec_scale((vu0_q *)corner,(vu0_q *)&nitro_dome_vertices[quad[0]],nitro_blast_dome_mesh_scale);
            *u=nitro_dome_uvs[uv_index][0];
            *v=nitro_dome_uvs_v[uv_index][0];
            vec_rotate_by_matrix(corner,corner,basis);
            vec_rotate_by_matrix(corner,corner,(u8 *)hero_00361AC0.body_moby+0xC0);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0\n\tlqc2 $vf2, %0\n\tlqc2 $vf1, %3\n\tvadd.xyz $vf2, $vf2, $vf1\n\tsqc2 $vf2, %0"
                : "=m"(*corner) : "m"(*corner),"m"(*(vu0_v4 *)&vars->velocity),"m"(lift) : "vf1", "vf2");
            quad+=2; v+=2; u+=2; corner++;
        }
        fx_quad_draw(&strip,0,0);
        i=next;
    }
}
/* localdecomp:end func_L01_00361AC0 */

/* localdecomp:start func_L01_00361D60 */
#include "vu0.h"
__asm__(".extern D_L01_001DD730, 4");
__asm__(".extern D_L01_001DD734, 4");
__asm__(".extern D_L01_001DD738, 4");
__asm__(".extern D_L01_001DD73C, 4");
__asm__(".extern D_L01_001DD740, 4");
__asm__(".extern D_L01_001DD744, 4");
__asm__(".extern D_L01_001DD748, 4");
__asm__(".extern D_L01_001DD704, 4");
extern struct Hero hero_00361D60;
/* Draws the narrower of the Nitro blast dome's two meshes: the same 64 quads at the radius
   itself (an eighth in height), in the color the wider mesh picked. */
void nitro_blast_dome_inner_draw(struct Moby *blast) {
    extern long fx_tex0(s32);
    extern void gravity_direction(void *, void *, s32);
    extern void vec_scale(vu0_q *, vu0_q *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void fx_quad_draw(void *, void *, s32);
    NitroDomeQuad strip;
    vu0_v4 basis[3];
    vu0_v4 lift;
    s32 i,j;
    f32 *u0,*v0;
    struct NitroBlastVars *vars=blast->pvar;
    strip.texture=fx_tex0(nitro_dome_texture);
    strip.tag1=0xFF9000000260UL;
    strip.tag2=(long)nitro_dome_blend_a | ((long)nitro_dome_blend_b<<2) | ((long)nitro_dome_blend_c<<4) | ((long)nitro_dome_blend_d<<6) | ((long)nitro_dome_blend_fix<<32);
    qzero(&basis[0]); qzero(&basis[1]); qzero(&basis[2]);
    strip.tag0=0;
    basis[0].x=vars->radius;
    basis[1].y=vars->radius;
    basis[2].z=vars->radius*0.125f;
    strip.unk_40=strip.unk_44=strip.unk_48=strip.unk_4C=nitro_dome_colour+(vars->dome_alpha<<24);
    gravity_direction(vars,&lift,1);
    vec_scale((vu0_q *)&lift,(vu0_q *)&lift,0.25f);
    u0=&strip.uv[0][0];
    v0=&strip.uv[0][1];
    for(i=0;i<64;) {
        s32 next=i+1;
        s16 *quad=&nitro_dome_quads[i][0];
        vu0_v4 *corner=strip.corner;
        f32 *v=v0;
        f32 *u=u0;
        for(j=3;j>=0;j--) {
            s32 uv_index=quad[1];
            vec_scale((vu0_q *)corner,(vu0_q *)&nitro_dome_vertices[quad[0]],nitro_blast_dome_mesh_scale);
            *u=nitro_dome_uvs[uv_index][0];
            *v=nitro_dome_uvs_v[uv_index][0];
            vec_rotate_by_matrix(corner,corner,basis);
            vec_rotate_by_matrix(corner,corner,(u8 *)hero_00361D60.body_moby+0xC0);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0\n\tlqc2 $vf2, %0\n\tlqc2 $vf1, %3\n\tvadd.xyz $vf2, $vf2, $vf1\n\tsqc2 $vf2, %0"
                : "=m"(*corner) : "m"(*corner),"m"(*(vu0_v4 *)&vars->velocity),"m"(lift) : "vf1", "vf2");
            quad+=2; v+=2; u+=2; corner++;
        }
        fx_quad_draw(&strip,0,0);
        i=next;
    }
}
/* localdecomp:end func_L01_00361D60 */

/* localdecomp:start func_L01_00361FA8 */
typedef struct {
    vu0_v4 velocity;
    u8 unk_10[0x20];
    vu0_v4 surface_normal;
    u8 unk_40[4];
    s32 curve_slot;
    s32 timer;
    s32 fuse;
    s32 eruptor;
    s32 unk_54;
    s32 unk_58;
} NitroChargeVars;
extern struct Hero hero_00361FA8;
extern u8 *coll_hit_moby[];
extern s32 level_current;
extern u8 D_L01_001DAFF0;
extern u8 coll_result_00361FA8[];
extern u8 coll_hit_point_l01[];
extern u8 coll_hit_normal[];
extern u8 nitro_level5_bounds_point[8];
__asm__(".extern D_L01_001DD750, 8");
extern s32 nitro_charge_latest_00361FA8;
__asm__(".extern D_L01_001E10F8_00361FA8, 4");
extern void blob_shadow_add(void *, f32);
extern f32 angle_add(f32, f32);
extern void gravity_up_00361FA8(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_sin(f32);
extern void front_mat3_from_quat(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void projectile_curve_update(s32, void *, s32);
extern void projectile_gravity(void *, void *, f32);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 moby_is_class_500_to_540();
extern void moby_set_state(void *, s32, s32);
extern void vec_reflect(void *, void *, void *);
extern s32 coll_sphere_push_00361FA8(void *, s32, void *, f32);
extern f32 dist2_xy(void *, void *);
extern s32 timer_tick(void *);
extern f32 rand_range(f32, f32);
extern void *nitro_blast_spawn(s32, void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern void *eruptor_blast_spawn(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern void moby_play_sound(s32, s32, s32);
extern void moby_remove(void *);

/* Updates a Nitro charge. It flies and tumbles, bounces off the world and goes off a few frames
   later, or goes off at once on an enemy; going off spawns the blast (the Eruptor's for a
   charged shot) and removes the charge. */
void nitro_charge_update(struct Moby *charge) {
    struct NitroChargeVars *vars;
    vu0_v4 previous_position;
    vu0_v4 *previous_ptr;
    vu0_v4 up;
    vu0_v4 charge_up;
    vu0_v4 turn_quat;
    vu0_v4 turn_axis;
    vu0_v4 matrix[4];
    vu0_v4 ground_point;
    struct Moby *ratchet;
    struct Moby *struck;
    struct CollResult *collision;
    f32 turn_angle;
    f32 distance2;
    s32 struck_class;
    s32 idx;

    vars = charge->pvar;
    blob_shadow_add(charge, 0.75f);
    switch (charge->state) {
    case 0:
        charge->rotation.x = angle_add(charge->rotation.x, 0.08377581f);
        charge->rotation.y = angle_add(charge->rotation.y, 0.22689281f);
        gravity_up_00361FA8(&charge->position, &up);
        vec_set_length(&charge_up, &charge->matrix[2], 1.0f);
        vec3_cross(&turn_axis, &charge_up, &up);
        turn_angle = vec3_dot(&charge_up, &up) * 0.5f;
        vec_scale((vu0_q *)&turn_quat, (vu0_q *)&turn_axis, fast_sin(turn_angle));
        turn_quat.w = fast_cos(turn_angle);
        front_mat3_from_quat(&turn_quat, matrix);
        matrix_multiply(charge->matrix, matrix, charge->matrix);
        previous_ptr = &previous_position;
        *previous_ptr = charge->position;
        vec_add_ab(&charge->position, &charge->position, vars);
        projectile_curve_update(vars->curve_slot, vars, 0);
        projectile_gravity(&charge->position, vars, 0.0048f);
        if (hero_ground_carry_check() != 0) {
            vec_copy_unless_flag(&charge->position, &charge->position);
        }
        ((struct Moby *)hero_00361FA8.body_moby)->collision = 0;
        if (coll_line(previous_ptr, &charge->position, 0, charge, 0) != 0) {
            struck = coll_hit_moby[0];
            if (struck == 0) {
                goto l23c;
            }
            struck_class = struck->oclass;
            if (struck_class == 0x1865 || struck_class == 0 || struck_class == 0x1885) {
                moby_set_state(charge, 0, -1);
            } else {
                if (moby_is_class_500_to_540(struck) != 0) {
                    goto l23c;
                }
                moby_set_state(charge, 1, -1);
            }
            goto l274;
l23c:
            moby_set_state(charge, 2, -1);
            vars->fuse = 8;
            vars->surface_normal = *(vu0_v4 *)coll_hit_normal;
            vec_reflect(vars, vars, &vars->surface_normal);
        }
l274:
        ratchet = (u8 *)hero_00361FA8.body_moby;
        ratchet->collision = ratchet->pclass->collision;
        if (coll_sphere_push_00361FA8(&charge->position, 0, (u8 *)hero_00361FA8.body_moby, 1.5f) != 0) {
            collision = coll_result_00361FA8;
            struck = (u8 *)collision->moby;
            if (struck != 0 && moby_is_class_500_to_540(struck) == 0) {
                struck = (u8 *)collision->moby;
                if (struck != 0 && (u8 *)struck->pclass != 0 && struck->pclass->kind == 5) {
                    if (struck->oclass != 0x1AE6) {
                        moby_set_state(charge, 1, -1);
                    }
                }
            }
        }
        /* On level 5 the charge also goes off at z 32.5 or lower, or more than 20 u from
           `nitro_level5_bounds_point`. */
        if (D_L01_001DAFF0 != 0) {
            if (level_current == 5) {
                if (charge->position.z <= 32.5f) {
                    moby_set_state(charge, 1, -1);
                } else {
                    distance2 = dist2_xy(nitro_level5_bounds_point, &charge->position);
                    if (400.0f < distance2) {
                        moby_set_state(charge, 1, -1);
                    }
                }
            }
        }
        gravity_up_00361FA8(&charge->position, &matrix[3]);
        vec_set_length(&matrix[3], &matrix[3], -1.0f);
        vec_add_ab(&matrix[3], &charge->position, &matrix[3]);
        timer_tick(&vars->timer);
        if (vars->timer < 10) {
            if (coll_line(&charge->position, &matrix[3], 0, charge, 0) != 0) {
                moby_set_state(charge, 1, -1);
            }
        }
        break;
    case 2:
        if (timer_tick(&vars->fuse) == 0) {
            vec_add_ab(&charge->position, &charge->position, vars);
            projectile_curve_update(vars->curve_slot, vars, 0);
            projectile_gravity(&charge->position, vars, 0.0048f);
            vec_copy_unless_flag(&charge->position, &charge->position);
        } else {
            moby_set_state(charge, 1, -1);
        }
        break;
    case 1:
        gravity_up_00361FA8(&charge->position, &ground_point);
        vec_set_length(&ground_point, &ground_point, -20.0f);
        vec_add_ba(&ground_point, &ground_point, &charge->position);
        if (coll_line(&charge->position, &ground_point, 2, charge, 0) != 0) {
            ground_point = *(vu0_v4 *)coll_hit_point_l01;
        }
        if (vars->eruptor == 0) {
            nitro_blast_spawn(vars->owner, &charge->position, &ground_point, 0x18, 0x41, 0x1AFF2020, 0x1AFF2020, 0xFF2020, 0xFF2020, 100, vars->unk_58,
                                       rand_range(0.017453294f, 0.03490659f), 0.09f, 5.0f, 1.5f);
        } else {
            eruptor_blast_spawn(&charge->position, &ground_point, vars, 0x18, 0x41, 0x1AFF2020, 0x1AFF2020, 0xFF2020, 0xFF2020, 100,
                                       rand_range(0.017453294f, 0.03490659f), 0.09f, 5.0f, 1.5f);
        }
        moby_play_sound(0, 0, (s32)charge);
        nitro_charge_latest_00361FA8 = 0;
        moby_remove(charge);
        break;
    case 3:
        nitro_charge_latest_00361FA8 = 0;
        moby_remove(charge);
        break;
    }
}
/* localdecomp:end func_L01_00361FA8 */

/* localdecomp:start func_L01_00362600 */
/* Sets a Nitro charge's state to 3, so that its next update removes it without going off. */
void nitro_charge_dismiss(struct Moby *charge) {
    charge->state = 3;
}
/* localdecomp:end func_L01_00362600 */

/* localdecomp:start func_L01_00362610 */
typedef struct {
    vu0_q velocity;        /* 0x00 */
    u8 pad_10[0x40 - 0x10];
    s32 ticks;            /* 0x40 */
    u8 pad_44[4];
    s32 timer;            /* 0x48 */
    u8 pad_4C[4];
    s32 eruptor;          /* 0x50: the Nitro Eruptor's charge (1) */
    void *target;         /* 0x54 */
    s32 flag_58;          /* 0x58 */
} NitroVars;

typedef struct {
    u8 pad_0[0x10];
    vu0_q position;        /* 0x10 */
    u8 state;             /* 0x20 */
    u8 pad_21[0x24 - 0x21];
    u8 *pclass;           /* 0x24 */
    u8 pad_28[0x2C - 0x28];
    f32 scale;            /* 0x2C */
    u8 update_dist;       /* 0x30: names for 0x30-0x32 from Horizon Private Server's libuya */
    u8 drawn;             /* 0x31 */
    s16 draw_dist;        /* 0x32 */
    u8 pad_34[0x68 - 0x34];
    NitroVars *vars; /* 0x68 */
    u8 pad_6C[0xF0 - 0x6C];
    f32 rotation[4];      /* 0xF0 */
} NitroChargeMoby;

extern struct Moby *moby_spawn(s32, s32);
extern void moby_update_bounds(u8 *);
extern NitroChargeMoby *nitro_charge_latest;

/*
 * Spawns a Nitro charge (class 0x185A) at position with its velocity, turned at random, with its
 * timer.
 */
NitroChargeMoby *nitro_charge_spawn(vu0_q *position, vu0_q *velocity, void *target,
                                    s32 eruptor, s32 flag_58)
{
    struct Moby *moby;
    NitroVars *vars;

    moby = moby_spawn(0x185A, 0x80);
    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x1FF;
        moby->in_view = 1;
        moby->state = 0;
        vars = moby->pvar;
        *(vu0_q *)&moby->position = *position;
        vars->velocity = *velocity;
        vars->ticks = 0;
        moby->rotation.x = rand_range(-3.1415927f, 3.1415927f);
        moby->rotation.y = rand_range(-3.1415927f, 3.1415927f);
        moby->rotation.z = rand_range(-3.1415927f, 3.1415927f);
        moby->rotation.w = 0.0f;
        moby->scale = ((struct MobyClass *)moby->pclass)->scale * 1.25f;
        vars->flag_58 = flag_58;
        moby_update_bounds((u8 *)moby);
        nitro_charge_latest = moby;
        vars->timer = 42; /* NTSC-U's 50 frames at 60 Hz */
        vars->eruptor = eruptor;
        vars->target = target;
    }
    return moby;
}
/* localdecomp:end func_L01_00362610 */

/* localdecomp:start func_L01_00362758 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x1210];
    s32 fire_mask;
    u8 pad1214[0xC];
    s32 unk_1220;
    u8 pad1224[0x3A8];
    s32 w15cc;
    u8 pad15d0[0x20];
    f32 f15f0;
    u8 pad15f4[0xBC];
    s32 camera_mode;
    u8 pad16b4[0x20];
    s32 w16d4;
    s32 w16d8;
    u8 pad16dc[0xEE4];
    u8 *moby;
    s32 state;
    u8 pad25c8[0x20];
    unsigned long fl;
} SuckCannonHeroView;
extern SuckCannonHeroView hero_00362758;
extern struct WeaponRow weapon_table_l01_00362758[];
extern u8 item_weapon_rows_00362758[];
extern struct Pad *hero_pad;
extern s32 game_mode_current;
extern u8 sound_slots_base[];
extern vu0_v4 suck_ring_centers[];
extern s16 D_L01_001E1B12_00362758[4];
__asm__(".extern D_L01_001E1B12_00362758, 16");
extern f32 D_L01_001E1B34_00362758[2];
__asm__(".extern D_L01_001E1B34_00362758, 16");
extern f32 suck_ring_spacing;
extern s32 D_L01_001E1B28_00362758;
extern s32 D_L01_001E1B24_00362758;
extern f32 camera_position[];
extern f32 camera_forward[];
extern s32 suck_capacity;
extern f32 D_L01_001DD7A4_00362758;
extern s32 D_L01_001DD79C_00362758;
extern s32 suck_gauge_pulse_colour;
extern f32 suck_gauge_pulse_rate_full;
extern f32 suck_free_fraction;
extern s32 frame_counter;
__asm__(".extern D_L01_001DD790, 4");
__asm__(".extern D_L01_001DD798, 4");
__asm__(".extern D_L01_001DD7A0, 4");
__asm__(".extern D_L01_001DD7A8, 4");
__asm__(".extern D_L01_001DFB40, 4");
__asm__(".extern D_001D52FC_00362758, 16");
__asm__(".extern D_L01_001D6694_00362758, 16");
__asm__(".extern D_L01_001E1B28_00362758, 16");
__asm__(".extern D_L01_001E1B24_00362758, 16");
__asm__(".extern D_L01_001E1AE4_00362758, 16");

/* Updates the Suck Cannon. While the fire button is held it sucks (vortex, sound, taking things
   in and reeling them); otherwise it aims, draws the reticle and fires what it holds, 25 frames
   apart. It also sets the capacity from the gun's level and updates the fill meter. */
void suck_cannon_update(struct Moby *cannon) {
    extern void vec_set_length(void *, void *, f32);
    extern void moby_set_state(void *, s32, s32);
    extern void moby_point_position(void *, s32, void *);
    extern void sound_stop(s32);
    extern void hero_fire_stop(void);
    extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern void suck_vortex_release(void *);
    extern s32 moby_play_sound_00362758(s32, s32, void *);
    extern s32 timer_tick(void *);
    extern void hero_change_state(s32, s32);
    extern void hero_fire_anim(s32);
    extern s32 crosshair_colour(f32, f32);
    extern void target_mark_draw(void *, void *, s32);
    extern s32 game_mode_in_cutscene(void);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern s32 entity_slot_data(s32, s32);
    extern s32 AcquireEntitySlot(void *, s32, void *);
    extern s32 colour_pulse_step(void *, s32, s32, f32);
    extern u8 *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
    extern void screen_gauge_show(s32, s32, s32, s32, f32);
    extern void agent_comet_spawn(void *, s32, void *, void *, s32, s32);
    extern void suck_shot_spawn(void *, void *, void *, void *, s32, s32, f32);
    extern void suck_vortex_update(void *, void *);
    extern s32 suck_cannon_reeling();
    extern s32 suck_held_empty();
    extern void suck_cannon_collect_bolt_coins(void *);
    extern void suck_cannon_reel_in(struct Moby *);
    extern void suck_take_in_sparkles(void *);
    extern void suck_crate_grab(void *);
    extern s32 suck_held_take(s32 *);
    extern s32 suck_held_count();
    extern f32 lerp(f32, f32, f32);
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern f32 angle_add(f32, f32);
    extern f32 vec_distance(void *, void *);
    extern f32 rand_angle(void);
    vu0_v4 aim;
    vu0_v4 target_point;
    vu0_v4 shot_start;
    vu0_v4 v30;
    struct SuckCannonReelVars *vars;
    struct WeaponRow *row;
    u8 *target;
    struct SoundSlot *sound_record;
    f32 range_fraction, a;
    s32 gun_level, i, n, held_class, k;

    vars = cannon->pvar;
    if (cannon->state == 0) {
        vars->unk_20 = 0.6f;
        cannon->state = 1;
        moby_point_position(cannon, 0, &vars->muzzle);
        suck_ring_centers[0] = vars->muzzle;
        aim = ((struct Moby *)hero_00362758.moby)->matrix[0];
        D_L01_001E1B28_00362758 = 0x11;
        for (i = 0; i < 9; i++) {
            vec_add_ab(&suck_ring_centers[i + 1], &suck_ring_centers[i], &aim);
            D_L01_001E1B12_00362758[i] = 0;
            suck_ring_spacing = 1.0f;
            D_L01_001E1B34_00362758[i] = rand_angle();
        }
        vars->slot = AcquireEntitySlot(cannon, 0, &v30);
        vars->model_data = entity_slot_data(cannon->oclass, vars->slot);
    }
    gun_level = weapon_table_l01_00362758[item_weapon_rows_00362758[0x87]].level;
    if (gun_level == 0) {
        suck_capacity = 10;
    } else if (gun_level == 1) {
        suck_capacity = 12;
    } else if (gun_level == 2) {
        suck_capacity = 15;
    } else if (gun_level == 3) {
        suck_capacity = 20;
    } else if (gun_level > 3) {
        suck_capacity = 20;
    }
    if (gun_level == 2) {
        cannon->bangles = 3;
    } else if (gun_level == 1) {
        cannon->bangles = 1;
    } else if (gun_level >= 3) {
        cannon->bangles = 0x13;
    }
    if (cannon->prev_seq == cannon->cur_seq) {
        if (cannon->anim_flags & 2) {
            moby_anim_blend_flags(cannon, 1, 0, 2, 0);
        }
    }
    if ((hero_pad->held & hero_00362758.fire_mask) == 0) {
        if (hero_00362758.state != 0x7D) {
            if (suck_held_empty(cannon) != 0 || suck_cannon_reeling(cannon) != 0) {
                moby_set_state(cannon, 1, -1);
            } else {
                n = vars->sound_slot;
                if (n != -1) {
                    sound_record = sound_slots_base + (n << 7);
                    if (sound_record->owner == cannon && sound_record->state != 0) {
                        sound_stop(n);
                    }
                }
                vars->sound_slot = -1;
                hero_fire_stop();
                moby_set_state(cannon, 2, -1);
            }
        }
    }
    if (game_mode_current == 6 || game_mode_in_cutscene() != 0 || hero_00362758.state == 0x65 ||
        hero_00362758.state == 0x74) {
        n = vars->sound_slot;
        if (n != -1) {
            sound_record = sound_slots_base + (n << 7);
            if (sound_record->owner == cannon && sound_record->state != 0) {
                sound_stop(n);
            }
        }
        vars->sound_slot = -1;
    }
    if (cannon->state == 1) {
        if ((hero_pad->held & hero_00362758.fire_mask) == 0) {
            goto l474;
        }
        if (game_mode_current != 0) {
            goto l474;
        }
        if (hero_00362758.state == 0x74) {
            goto l474;
        }
        if ((hero_00362758.fl & 0xFF00000000FFUL) != 0) {
            goto l474;
        }
        if (hero_00362758.unk_1220 < 0xD) {
            goto l474;
        }
        if (hero_00362758.state == 0x7D) {
            goto l474;
        }
        moby_point_position(cannon, 0, &vars->muzzle);
        if (D_L01_001E1B28_00362758 == 0x13) {
            hero_fire_anim(-1);
        }
        suck_vortex_update(cannon, &vars->muzzle);
        if (sound_slot_active_for_moby(cannon, vars->sound_slot) == 0 && game_mode_current == 0) {
            if (hero_00362758.state != 0x74) {
                vars->sound_slot = moby_play_sound_00362758(0, 4, cannon);
            }
        }
        if (cannon->cur_seq != 2) {
            moby_anim_blend(cannon, 2, 0, 0);
        }
        if (timer_tick(&D_L01_001E1B28_00362758) != 0) {
            if ((frame_counter & 3) == 0) {
                suck_crate_grab(cannon);
            }
            suck_cannon_collect_bolt_coins(cannon);
        }
        goto l4cc;
    l474:
        n = vars->sound_slot;
        if (n != -1) {
            sound_record = sound_slots_base + (n << 7);
            if (sound_record->owner == cannon && sound_record->state != 0) {
                sound_stop(n);
            }
        }
        vars->sound_slot = -1;
        hero_fire_stop();
        D_L01_001E1B28_00362758 = 0x11;
        suck_vortex_release(cannon);
    }
l4cc:
    timer_tick(&vars->fire_cooldown);
    if (cannon->state == 2) {
        if (hero_00362758.state == 1) {
            hero_change_state(0x1D, 1);
        }
        suck_vortex_release(cannon);
        moby_point_position(cannon, 0, &vars->muzzle);
        vec_set_length(&aim, hero_00362758.moby + 0xC0, 1.0f);
        target = gun_target(&vars->muzzle, &aim, 0.122173049f, 0.139626339f, 35.0f, 0.785398185f, 0.610865235f, 0);
        if (target != 0) {
            D_L01_001E1B24_00362758 = (s32)target;
            target_mark_draw(&target_point, target, 0);
            vec_sub_ba(&aim, &target_point, &vars->muzzle);
            vec_set_length(&aim, &aim, 20.0f);
            vec_add_ab(&vars->unk_40, &aim, &vars->muzzle);
            if (hero_00362758.state != 0x1D && hero_00362758.camera_mode == 0) {
                range_fraction = vec_distance(camera_position, &target_point) / 150.0f;
                a = angle_add(vars->reticle_angle, 0.0349065848f);
                vars->reticle_angle = a;
                reticle_marker_add(0, cannon, 0x600FFF0F, &target_point, 0x26, -1, 4, fabs_asm(0.9f - range_fraction * 0.65f), -a, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
        } else {
            D_L01_001E1B24_00362758 = 0;
        }
        if (hero_00362758.state == 0x1D || hero_00362758.camera_mode != 0) {
            vec_set_length(&aim, camera_forward, 20.0f);
            k = crosshair_colour(0.97f, 150.0f);
            if (0.98f < hero_00362758.f15f0) {
                D_L01_001E1B24_00362758 = hero_00362758.w15cc;
            } else {
                D_L01_001E1B24_00362758 = 0;
            }
            reticle_marker_add(0, cannon, k, 0, 0x44, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            if (target == 0) {
                hero_00362758.w16d4 = 0;
                hero_00362758.w16d8 = 0;
                vec_set_length(&aim, hero_00362758.moby + 0xC0, 20.0f);
            } else {
                hero_00362758.w16d4 = 0;
                hero_00362758.w16d8 = 0;
            }
        }
        vec_add_ab(&vars->unk_40, &aim, &vars->muzzle);
        if ((hero_pad->held & hero_00362758.fire_mask) != 0 && vars->fire_cooldown <= 0 &&
            (hero_00362758.fl & 0xFF00000000FFUL) == 0) {
            vec_set_length(&target_point, &aim, 0.5f);
            vec_add_ba(&shot_start, &vars->muzzle, &target_point);
            vec_set_length(&aim, &aim, 0.800000072f);
            held_class = suck_held_take((s32 *)&v30 + 1);
            if (held_class == -1) {
                moby_set_state(cannon, 1, -1);
            } else {
                suck_take_in_sparkles(cannon);
                moby_play_sound_00362758(2, 0, cannon);
                row = (struct WeaponRow *)(item_weapon_rows_00362758[0x87] * sizeof(struct WeaponRow) + (s32)weapon_table_l01_00362758);
                if (row->level >= 4) {
                    agent_comet_spawn(cannon, vars->slot, &shot_start, &aim, 0, D_L01_001E1B24_00362758);
                    D_L01_001E1B24_00362758 = 0;
                } else {
                    suck_shot_spawn(cannon, &aim, &shot_start, &((struct Hero *)&hero_00362758)->rot, held_class, D_L01_001E1B24_00362758, row->damage);
                    D_L01_001E1B24_00362758 = 0;
                }
            }
            vars->fire_cooldown = 0x19;
        }
    }
    n = suck_held_count(cannon);
    suck_free_fraction = 1.0f - (f32)n / (f32)suck_capacity;
    a = lerp(suck_gauge_pulse_rate_full, D_L01_001DD7A4_00362758, suck_free_fraction);
    n = colour_pulse_step(vars->phase, suck_gauge_pulse_colour, D_L01_001DD79C_00362758, a * 0.017453292f * 0.0200000014f);
    screen_gauge_show(1, n, 0, 0, suck_free_fraction);
    suck_cannon_reel_in(cannon);
}
/* localdecomp:end func_L01_00362758 */

/* localdecomp:start func_L01_00363138 */
__asm__(".extern D_L01_001DD790, 4");
extern s32 suck_held_classes[];
/* Returns how many of the Suck Cannon's held slots are occupied. */
s32 suck_held_count(void) {
    s32 count = 0;
    s32 i;
    for (i = 0; i < suck_capacity; i++) {
        if (suck_held_classes[i] != 0) count++;
    }
    return count;
}
/* localdecomp:end func_L01_00363138 */

/* localdecomp:start func_L01_00363170 */
__asm__(".extern D_L01_001DD790, 4");
extern s32 suck_held_mobys[];
/* Takes the first held thing out of the Suck Cannon: returns its class, stores its moby entry in
   *out and clears the slot; returns -1 when nothing is held. */
s32 suck_held_take(s32 *moby_out) {
    s32 i;
    for (i = 0; i < suck_capacity; i++) {
        s32 held_class = suck_held_classes[i];
        if (held_class != 0) {
            suck_held_classes[i] = 0;
            *moby_out = suck_held_mobys[i];
            suck_held_mobys[i] = 0;
            return held_class;
        }
    }
    return -1;
}
/* localdecomp:end func_L01_00363170 */

/* localdecomp:start func_L01_003631C8 */
typedef struct {
    u8 pad_0[0x18];
    u8 unk_18;            /* 0x18 */
    u8 unk_19;            /* 0x19 */
    s16 source_class;  /* 0x1A: the class of what hit */
    u8 pad_1C[0x30 - 0x1C];
} SuckDamageInfo;



typedef struct {
    u8 pos[0x20];      /* every other point of the vortex */
} SuckVortexTestPoint;

__asm__(".extern D_L01_001DD790, 4");
extern SuckVortexTestPoint suck_vortex_test_points[];
extern struct CollResult coll_result;
extern s32 coll_sphere_push(void *position, s32 mask, struct Moby *skip, f32 radius);
extern s32 moby_is_class_500_to_540(struct Moby *moby);
extern struct DamageRecord *moby_damage_record(struct Moby *moby);
extern void damage_info_fill(SuckDamageInfo *info, struct Moby *attacker, s32 flags, f32 damage, void *push);
extern void damage_queue(struct Moby *moby, SuckDamageInfo *info);
extern s32 suck_cannon_holds(s32 value);


/*
 * As the Suck Cannon sucks, balls of 1.2, 1.4, 1.7 and 1.9 u at every other point of its vortex
 * look for a crate or a damageable moby to take in, into a free slot of the held list
 * (`suck_held_classes`: classes, `suck_held_mobys`: mobys).
 */
void suck_crate_grab(struct Moby *moby)
{
    SuckDamageInfo info;
    struct Moby *hit;
    struct DamageRecord *record;
    struct Hero *ratchet = hero;
    s32 class_id;
    s32 i;

    /* not in states 0x35 and 0x36 */
    if ((u32)(ratchet->state - 0x35) < 2) {
        return;
    }
    for (i = 0; i < suck_capacity; i++) {
        struct Hero *player = hero; /* the hero again: a second pointer, as retail */

        if (suck_held_classes[i] != 0) {
            continue;
        }
        /* the hero's moby out of the tests; its class's record is put back after */
        *(void **)&(((struct Moby *)*(void **)&player->body_moby))->collision = 0;
        if (coll_sphere_push(&suck_vortex_test_points[0], 1, moby, 1.2f) ||
            coll_sphere_push(&suck_vortex_test_points[1], 1, moby, 1.4f) ||
            coll_sphere_push(&suck_vortex_test_points[2], 1, moby, 1.7f) ||
            coll_sphere_push(&suck_vortex_test_points[3], 1, moby, 1.9f)) {
            /* what the ball met: an enemy (class category 5) or a crate (`moby_is_class_500_to_540`) */
            if ((struct Moby *)coll_result.moby != 0 && *(s16 *)&((struct Moby *)coll_result.moby)->oclass != 0 &&
                ((*(u8 **)&((struct Moby *)coll_result.moby)->pclass != 0 && (*(u8 **)&((struct Moby *)coll_result.moby)->pclass)[0x46] == 5) ||
                 moby_is_class_500_to_540((struct Moby *)coll_result.moby))) {
                class_id = *(s16 *)&((struct Moby *)coll_result.moby)->oclass;
                /* never classes 0x1F8 and 0x1F7 */
                if (class_id != 0x1F8) {
                    if (class_id != 0x1F7) {
                        record = moby_damage_record((struct Moby *)coll_result.moby);
                        /* a 1-damage hit with flag 0x8000000 */
                        damage_info_fill(&info, moby, 0x8000000, 1.0f, zero_vector);
                        info.unk_19 = 1;
                        info.source_class = moby->oclass;
                        info.unk_18 = 0;
                        if (moby_is_class_500_to_540((struct Moby *)coll_result.moby)) {
                            hit = (struct Moby *)coll_result.moby;
                            if (!suck_cannon_holds((s32)hit)) { /* not held yet */
                                *(s32 *)&((struct SoundSlot *)*(u8 **)&hit->pvar)->owner |= 0x14;
                                suck_held_mobys[i] = (s32)hit;
                                suck_held_classes[i] = *(s16 *)&hit->oclass;
                            }
                        } else if (record != 0 && record->suckable != 0) {
                            if (record->max_health >= 2) { /* only if it outlives it */
                                damage_queue((struct Moby *)coll_result.moby, &info);
                            }
                            if (!suck_cannon_holds((s32)(struct Moby *)coll_result.moby)) {
                                suck_held_mobys[i] = (s32)(struct Moby *)coll_result.moby;
                                suck_held_classes[i] = *(s16 *)&((struct Moby *)coll_result.moby)->oclass;
                            }
                        }
                    }
                }
            }
        }
        *(void **)&(((struct Moby *)*(void **)&player->body_moby))->collision =
            (void *)((struct MobyClass *)*(u8 **)&(((struct Moby *)*(void **)&player->body_moby))->pclass)->collision;
    }
}
/* localdecomp:end func_L01_003631C8 */

/* localdecomp:start func_L01_00363468 */
extern struct Particle *particle_spawn_sparkle(u8 *position, s32 life, s32 colour, s32 roll_kind, s32 spin, void *velocity,
                             s32 delay, f32 size, f32 start_size, f32 unk);
extern struct Particle *particle_spawn_burst(u8 *position, s32 life, s32 colour, s32 a3, s32 spin, void *velocity, s32 t2,
                             s32 t3, s16 arg8, s32 arg9, f32 size, f32 start_size);

/*
 * The Suck Cannon taking something in: at the muzzle four orange 0x35 sparkles (the Flux's muzzle
 * sparkles) and three 0x5C bursts; `zero_vector` is a zero vector.
 */
void suck_take_in_sparkles(struct Moby *moby)
{
    u8 *muzzle = (u8 *)moby->pvar + 0x10;

    particle_spawn_sparkle(muzzle, 14, 0xBF204080, 2, 4, zero_vector, 1, 5.25f, 0.1f, 0.0f);
    particle_spawn_sparkle(muzzle, 14, 0xBF2040A0, 2, -4, zero_vector, 1, 3.75f, 0.1f, 0.0f);
    particle_spawn_sparkle(muzzle, 14, 0xC0FFFFFF, 2, 4, zero_vector, 1, 2.625f, 0.1f, 0.0f);
    particle_spawn_sparkle(muzzle, 14, 0xB0FFFFFF, 2, -4, zero_vector, 1, 1.875f, 0.1f, 0.0f);
    particle_spawn_burst(muzzle, 17, 0x46787878, 2, 4, zero_vector, 0, 2, 6, 1, 1.08f, 0.84000003f);
    particle_spawn_burst(muzzle, 17, 0x46787878, 2, -2, zero_vector, 1, 2, 6, 1, 2.0400002f, 0.84000003f);
    particle_spawn_burst(muzzle, 17, 0x2D787878, 2, 2, zero_vector, 1, 2, 6, 1, 2.4f, 1.8000001f);
}
/* localdecomp:end func_L01_00363468 */

/* localdecomp:start func_L01_00363690 */
__asm__(".extern D_L01_001DD790, 4");
extern f32 suck_reel_speeds[];
extern struct ItemXp item_xp;
extern u8 hero[] __attribute__((section(".sdata")));
extern SuckCannonReelInView challenge_current_index;
extern s32 xp_bank[];
extern NitroBlastUpdateView level_current_00363690;
__asm__(".extern D_001D545C, 4");
extern u8 moby_kill_counts[];
extern s32 kill_bolt_pct_table_flagged, kill_bolt_pct_table;
extern u8 annihilation_alt_scale_flag[];
extern f32 challenge_mode_bolt_scale_alt;
__asm__(".extern D_L01_001DAA34, 4");
extern f32 challenge_mode_bolt_scale_by_level[];
static __inline__ u8 *hero_00363690(void) {
    return hero;
}

/* Reels in each moby the Suck Cannon has grabbed: pulls it (and any linked children) towards the
   muzzle, shrinking and spinning it. On arrival, pays the kill's XP to the gun where due, resets
   a crate, plays the sparkles and sound and drops the moby from the list; its class stays held. */
void suck_cannon_reel_in(struct Moby *cannon_arg)
{
    struct Moby *cannon = cannon_arg;
    extern void moby_point_position(void *, s32, void *);
    extern void vec_spring(void *, void *, void *, f32, f32, f32);
    extern u8 **moby_linked_moby_ref(u8 *);
    extern f32 angle_add(f32, f32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void moby_update_bounds(u8 *);
    extern f32 vec_distance(void *, void *);
    extern struct DamageRecord *moby_damage_record(struct Moby *);
    extern s32 challenge_kill_bolts(void);
    extern s32 moby_bolt_pct(void *, u16, s16);
    extern s32 challenge_mode_active(void);
    extern s32 moby_is_class_500_to_540(struct Moby *);
    extern void crate_deactivate(struct Moby *);
    extern void suck_take_in_sparkles(struct Moby *);
    extern s32 moby_play_sound_00363690(s32, s32, void *);
    extern void hud_message_count(s32, s32, s32, s32);
    struct SuckCannonReelVars *vars = cannon->pvar;
    s32 i;
    for (i = 0; i < suck_capacity;) {
        /* `suck_held_mobys` holds the mobys being pulled in; `suck_held_classes` holds the classes. */
        s32 next = i + 1;
        u8 **slot = (u8 **)&suck_held_mobys[i];

        if (*slot) {
            u8 **linked;
            ((struct SuckCannonReelInSlot *)*slot)->unk_34 |= 2;
            moby_point_position(cannon, 0, (&vars->muzzle));
            vec_spring(*slot + 0x10, (&vars->muzzle), &suck_reel_speeds[i],
                0.014000000432133675f, 0.024000000208616257f, 0.8000000715255737f);
            ((struct SuckCannonReelInSlot *)*slot)->unk_2C *= 0.97f;
            linked = moby_linked_moby_ref(*slot);
            if (linked) {
                u8 **children = linked;
                s32 j;
                for (j = 0; j < 4; j++, children++) {
                    if (*children) {
                        vec_spring(*children + 0x10, (&vars->muzzle), &suck_reel_speeds[i],
                            0.014000000432133675f, 0.024000000208616257f, 0.8000000715255737f);
                        ((struct SuckCannonReelInChildren *)*children)->angle3 = angle_add(((struct SuckCannonReelInChildren *)*children)->angle3, 0.3f);
                        ((struct SuckCannonReelInChildren *)*children)->angle = angle_add(((struct SuckCannonReelInChildren *)*children)->angle, 0.1f);
                        ((struct SuckCannonReelInChildren *)*children)->angle2 = angle_add(((struct SuckCannonReelInChildren *)*children)->angle2, -0.2f);
                        ((struct SuckCannonReelInChildren *)*children)->unk_2C *= 0.9519999623298645f;
                        mat3_from_euler_vu0(*children + 0xC0, *children + 0xF0);
                    }
                }
            }
            ((struct Moby *)suck_held_mobys[i])->rotation.z = angle_add(((struct Moby *)suck_held_mobys[i])->rotation.z, 0.3f);
            ((struct Moby *)suck_held_mobys[i])->rotation.x = angle_add(((struct Moby *)suck_held_mobys[i])->rotation.x, 0.1f);
            ((struct Moby *)suck_held_mobys[i])->rotation.y = angle_add(((struct Moby *)suck_held_mobys[i])->rotation.y, -0.2f);
            mat3_from_euler_vu0(((u8 *)suck_held_mobys[i]) + 0xC0, ((u8 *)suck_held_mobys[i]) + 0xF0);
            moby_update_bounds(((u8 *)suck_held_mobys[i]));
            if (((u8 *)suck_held_mobys[i]) && (vec_distance(((u8 *)suck_held_mobys[i]) + 0x10, (&vars->muzzle)) < 0.1f ||
                ((struct Hero *)hero_00363690())->state == 0x35 || ((struct Hero *)hero_00363690())->state == 0x36)) {
                struct DamageRecord *record;
                ((struct Moby *)suck_held_mobys[i])->mode_flags &= 0xFFFD;
                record = moby_damage_record((struct Moby *)((u8 *)suck_held_mobys[i]));
                if (record) {
                    record->swallowed = 1;
                    record->sucked_in = 1;
                    if ((u32)challenge_current_index.val < 41) {
                        if (challenge_current_index.val != 9) item_xp.total += challenge_kill_bolts();
                    } else if (challenge_current_index.val != 9) {
                        u32 id = ((struct Moby *)suck_held_mobys[i])->uid;
                        s32 kill_flags = moby_kill_counts[((s16)id >> 1) + (level_current_00363690.val << 10)];
                        s32 bonus = (xp_bank[0] + 49) / 50;
                        s32 reward;
                        if (((id & 1) && ((kill_flags >> 4) & 8)) || (!(id & 1) && (kill_flags & 8)))
                            reward = moby_bolt_pct(&kill_bolt_pct_table_flagged, ((struct Moby *)suck_held_mobys[i])->xp, ((struct Moby *)suck_held_mobys[i])->uid);
                        else
                            reward = moby_bolt_pct(&kill_bolt_pct_table, ((struct Moby *)suck_held_mobys[i])->xp, ((struct Moby *)suck_held_mobys[i])->uid);
                        reward <<= hero_00363690()[0x28C8];
                        if (challenge_mode_active()) {
                            f32 value = reward;
                            s32 r = (level_current != 7 || !annihilation_alt_scale_flag[0]) ? (s32)(value * challenge_mode_bolt_scale_by_level[level_current]) : (s32)(value * challenge_mode_bolt_scale_alt);
                            reward = r;
                        }
                        item_xp.total += reward + bonus;
                    }
                }
                if (moby_is_class_500_to_540((struct Moby *)((u8 *)suck_held_mobys[i]))) {
                    struct Moby *m = ((u8 *)suck_held_mobys[i]);
                    struct SuckCannonReel2Vars *p;
                    qzero(&m->rotation);
                    m->hit = 255;
                    m->scale = m->pclass->scale;
                    p = m->pvar;
                    p->unk_12C = 0;
                    if ((u8 *)&p->unk_D0->bsphere) {
                        struct SoundSlot *child = (struct SoundSlot *)p->unk_D0->pvar;
                        *(u32 *)&child->owner |= 0x14;
                    }
                    crate_deactivate(m);
                }
                suck_take_in_sparkles(cannon);
                moby_play_sound_00363690(1, 0, cannon);
                { struct WeaponRow *g = &weapon_table_l01[item_weapon_rows[0x87]]; if (g->level >= 4) hud_message_count(0x11F4, 1, -1, 0); else hud_message_count(0x11F3, 1, -1, 0); }
                suck_held_mobys[i] = 0;
            }
        }
        i = next;
    }
}
/* localdecomp:end func_L01_00363690 */

/* localdecomp:start func_L01_00363BF0 */
extern u8 *moby_list_head;
extern u8 D_L01_0028E430_00363BF0[];
extern f32 vec_distance(void *, void *);
extern void bolt_coin_start_collect(struct Moby *, u8 *, s32, f32, f32);

/* Tests a list of objects against four balls of the Suck Cannon's vortex; each moby of class
   category 0x13 in state 3 that is inside one is passed to `bolt_coin_start_collect` with small random
   angles. */
void suck_cannon_collect_bolt_coins(u8 *cannon)
{
    struct Moby *other;
    for (other = moby_list_head; other != 0; other = (u8 *)other->next) {
        if (vec_distance(&other->position, D_L01_0028E430_00363BF0) < 2.5f ||
            vec_distance(&other->position, D_L01_0028E430_00363BF0 - 0x30) < 1.7f ||
            vec_distance(&other->position, D_L01_0028E430_00363BF0 - 0x50) < 1.4f ||
            vec_distance(&other->position, D_L01_0028E430_00363BF0 - 0x70) < 1.2f) {
            if (other != 0 && (u8 *)other->pclass != 0 &&
                other->pclass->kind == 0x13 && other->state - 3 == 0) {
                f32 yaw_jitter = rand_range(-5.0f, 5.0f) * 0.017453292f;
                f32 pitch_jitter = rand_range(0.0f, 5.0f) * 0.017453292f;
                bolt_coin_start_collect(other, cannon, 1, yaw_jitter, pitch_jitter);
            }
        }
    }
}
/* localdecomp:end func_L01_00363BF0 */

/* localdecomp:start func_L01_00363D90 */
__asm__(".extern D_L01_001DD790, 4");

/* Returns 1 when the Suck Cannon holds nothing, 0 otherwise. */
s32 suck_held_empty(void) {
    s32 i;
    for (i = 0; i < suck_capacity; i++) {
        if (suck_held_classes[i] != 0) return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_00363D90 */

/* localdecomp:start func_L01_00363DD0 */
__asm__(".extern D_L01_001DD790, 4");

/* Returns 1 while any moby is still being reeled into the Suck Cannon. */
s32 suck_cannon_reeling(void) {
    s32 i;
    for (i = 0; i < suck_capacity; i++) {
        if (suck_held_mobys[i] != 0) return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00363DD0 */

/* localdecomp:start func_L01_00363E10 */
__asm__(".extern D_L01_001DD790, 4");

/* Returns 1 when value, a moby's address, is already in the Suck Cannon's list of grabbed mobys. */
s32 suck_cannon_holds(s32 moby) {
    s32 i;
    for (i = 0; i < suck_capacity; i++) {
        if (suck_held_mobys[i] == moby) return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00363E10 */

LINKER_REMNANT("asm/levels", func_L01_00363E50);
