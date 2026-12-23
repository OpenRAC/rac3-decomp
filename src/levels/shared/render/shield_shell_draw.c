#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001d6740.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/render/shield_shell_draw.h"
#include "vu0.h"

typedef struct {
    u8 a;
    u8 b;
    u8 pad[238];
} WeaponLevelRow;

/* Declared earlier in L01_00340670.c, used by the functions below. */
__asm__(".extern D_L01_001DD260, 4");
extern f32 shield_trail_radius;
__asm__(".extern D_L01_001DD298, 4");
extern s32 shield_moby;
extern long fx_tex0(s32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *out, void *in, f32 s);
extern void packet_set_gs_register(s32, unsigned long);
extern void moby_point_position(s32 a, s32 b, void *c);
extern void fx_quad_draw(void *, void *, s32);
extern void shield_trails_draw(u8 *self);
extern s32 shield_holds(f32 t);

/* localdecomp:start func_L01_00342938 */
typedef struct { f32 x,y,z; } ShieldShellVertex;
typedef struct {
    vu0_v4 vertices[4];
    u32 colors[4];
    f32 uv[8];
    unsigned long tag[4];
} ShieldShellQuad;
extern s32 shield_shell_texture;
extern f32 shield_shell_scale;
extern f32 shield_rim_inner_scale;
extern f32 shield_rim_outer_ratio;
extern u32 shield_shell_alpha_bits;
extern vu0_v4 camera_position;
extern ShieldShellVertex shield_shell_vertices[];
extern vu0_v4 shield_shell_dome_points[];
extern u8 shield_shell_dome_uvs[];
extern vu0_v4 shield_rim_points[];
extern s16 shield_rim_quad_indices[][4];
extern u8 hero[];
__asm__(".extern D_L01_001DD244, 4");
__asm__(".extern D_L01_001DD248, 4");
__asm__(".extern D_L01_001DD24C, 4");
__asm__(".extern D_L01_001DD250, 4");
__asm__(".extern D_L01_001DD254, 4");
/* Draws the Shield Charger's shell: a 290-vertex dome turned toward the camera around the
   shield's center and tinted with the shield's color, then 32 additive quads that fade out from
   its rim. */
void shield_shell_draw(u8 *moby) {
    extern long fx_tex0(s32);
    extern void packet_set_gs_register(s32, unsigned long);
    extern void vec_set_length(void *,void *,f32);
    extern void vec_scale(void *,void *,f32);
    extern void vec3_cross(void *,void *,void *);
    extern void vec4_transform(void *,void *,void *);
    extern void fx_strip_vu1_setup(void);
    extern void fx_strip(s32,void *,void *,void *,s32);
    extern void fx_quad_draw(void *,void *,s32);
    ShieldShellQuad quad;
    vu0_v4 basis[4];
    vu0_v4 to_camera;
    vu0_v4 hero_down;
    vu0_v4 vertex;
    u32 colors[290];
    u8 *pvars=*(u8 **)(moby+0x68);
    
    
    vu0_v4 *src;
    u32 *cp;
    s32 i,j;
    f32 inner_scale,outer_scale;
    quad.tag[1]=fx_tex0(shield_shell_texture);
    quad.tag[2]=0x0000ff9000000260UL;
    quad.tag[3]=0x0000008000000044UL;
    quad.tag[0]=0;
    packet_set_gs_register(0x47,0x53001);
    *(vu0_q *)&basis[3]=*(vu0_q *)(pvars+0x30);
    basis[3].w=1.0f;
    vec_sub_ab(&to_camera,&camera_position,&basis[3]);
    vec_set_length(&basis[0],&to_camera,1.0f);
    vec_scale(&hero_down,hero+0x2e0,-1.0f);
    vec3_cross(&basis[1],&basis[0],&hero_down);
    vec_set_length(&basis[1],&basis[1],1.0f);
    vec3_cross(&basis[2],&basis[1],&basis[0]);
    vec_scale(&basis[0],&basis[0],shield_shell_scale);
    vec_scale(&basis[1],&basis[1],shield_shell_scale);
    vec_scale(&basis[2],&basis[2],shield_shell_scale);
    quad.colors[0]=quad.colors[1]=quad.colors[2]=quad.colors[3]=shield_shell_alpha_bits|*(u32 *)(pvars+8);
    packet_set_gs_register(6,fx_tex0(shield_shell_texture));
    packet_set_gs_register(0x42,0x8000000044UL);
    packet_set_gs_register(8,0);
    packet_set_gs_register(0x14,0xff9000000260UL);
    packet_set_gs_register(0x4a,0);
    fx_strip_vu1_setup();
    for(j=0;j<290;j++) {
        vec4_transform(&vertex,&shield_shell_dome_points[j],basis);
        shield_shell_vertices[j].x=vertex.x;
        shield_shell_vertices[j].y=vertex.y;
        shield_shell_vertices[j].z=vertex.z;
        colors[j]=quad.colors[0];
    }
    fx_strip(0x94,shield_shell_vertices,colors,shield_shell_dome_uvs,1);
    fx_strip(0x6d,(u8 *)shield_shell_vertices+0x6d8,(u8 *)colors+0x248,shield_shell_dome_uvs+0x490,1);
    fx_strip(0x24,(u8 *)shield_shell_vertices+0xbe8,(u8 *)colors+0x3f8,shield_shell_dome_uvs+0x7f0,1);
    quad.tag[1]=fx_tex0(11);
    quad.tag[3]=0x8000000048UL;
    inner_scale=shield_rim_inner_scale;
    outer_scale=inner_scale*shield_rim_outer_ratio;
    quad.colors[0]=quad.colors[1]=*(u32 *)(pvars+8)|0x40000000;
    quad.colors[2]=quad.colors[3]=0;
    i=0;
    do {
        s32 next=i+1;
        for(j=0;j<4;j++) {
            s32 vertex_index=shield_rim_quad_indices[i][j];
            if(j>=2) vec_scale(&quad.vertices[j],&shield_rim_points[vertex_index],outer_scale);
            else vec_scale(&quad.vertices[j],&shield_rim_points[vertex_index],inner_scale);
        }
        quad.uv[0]=0.5f;quad.uv[1]=0.5f;quad.uv[2]=0.5f;quad.uv[3]=0.5f;
        quad.uv[4]=0.5f;quad.uv[5]=1.0f;quad.uv[6]=0.5f;quad.uv[7]=1.0f;
        fx_quad_draw(&quad,basis,0);
        i=next;
    } while(i<32);
}
/* localdecomp:end func_L01_00342938 */

/* localdecomp:start func_L01_00342D18 */
#include "vu0.h"
typedef struct { u8 b0, b1, b2, b3; u32 color; u32 pad8; f32 size; } ShieldTrailSparkle;
typedef struct { u8 pad[0xF8]; u8 *data; } ParticleTextureTableView;
extern u8 shield_charger_weapon_row[];
extern WeaponLevelRow weapon_table_l01[];
extern s32 shield_trail_point_counts[] __attribute__((section(".sdata")));
extern vu0_v4 shield_trail_offsets[][20];
extern vu0_v4 shield_trail_axes[] __attribute__((section(".sdata")));
extern ParticleTextureTableView particle_type_textures;
__asm__(".extern D_L01_001DD260, 4");
__asm__(".extern D_L01_001DD264, 4");
__asm__(".extern D_L01_001DD268, 4");
__asm__(".extern D_L01_001DD26C, 4");
__asm__(".extern D_L01_001DD270, 4");
__asm__(".extern D_L01_001DD274, 4");
extern f32 shield_trail_radius;
extern u32 shield_trail_head_sparkle_alpha_bits;
extern u32 shield_trail_core_color;
extern u32 shield_trail_glow_color;
extern f32 shield_trail_head_sparkle_size;
extern f32 shield_trail_glow_extension;
/* Updates and draws the shield's four orbiting trails: each keeps up to 20 offsets from the
   shield's center, turns its newest one about its own axis, jitters it and holds it near the
   shield's radius, then draws the strip with two sparkles at its head. Higher weapon levels use
   other textures and, from V5, a faster turn. */
void shield_trails_draw(u8 *moby) {
    extern void quaternion_from_axis_angle(f32, void *, void *);
    extern void quat_rotate_vec(void *, void *, void *);
    extern void vec_jitter(void *, f32);
    extern f32 vec_length(void *);
    extern void vec_scale(void *, void *, f32);
    extern ShieldTrailSparkle *particle_spawn_follow_sparkle(void *, s32, s32, s32);
    extern void shield_trail_strip(void *, s32, s32, s32, u32, u32, u32, u32, s32, s32, s32, f32, f32, f32);
    vu0_v4 points[20];
    vu0_v4 center;
    vu0_v4 rotation;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 texture = 44;
    f32 turn_degrees = 6.0f;
    s32 level = (shield_charger_weapon_row[0] + weapon_table_l01)->b;
    s32 i, j, newest, next;
    f32 radius;
    vu0_v4 *head;
    ShieldTrailSparkle *particle;
    *(vu0_q *)&center = *(vu0_q *)(pvars + 0x30);
    if (level >= 4) turn_degrees = 10.0f;
    if (level == 2 || level == 3) texture = 15;
    else if (level >= 4) texture = 48;
    for (i = 0; i < 4; i++) {
        shield_trail_point_counts[i]++;
        if (shield_trail_point_counts[i] >= 20) shield_trail_point_counts[i] = 20;
        newest = shield_trail_point_counts[i] - 1;
        for (j = newest; j > 0; j--) {
            *(vu0_q *)&shield_trail_offsets[i][j] = *(vu0_q *)&shield_trail_offsets[i][j - 1];
            vec_add_ab(&points[newest - j], &center, &shield_trail_offsets[i][j]);
            points[newest - j].w = 0.05f;
        }
        quaternion_from_axis_angle(turn_degrees * 0.017453292f, &rotation, (void *)((i << 4) + (s32)shield_trail_axes));
        quat_rotate_vec(&shield_trail_offsets[i][0], &shield_trail_offsets[i][0], &rotation);
        vec_jitter(&shield_trail_offsets[i][0], 0.025f);
        radius = vec_length(&shield_trail_offsets[i][0]);
        if (radius > shield_trail_radius * 1.1f) {
            vec_scale(&shield_trail_offsets[i][0], &shield_trail_offsets[i][0], shield_trail_radius * 1.1f / radius);
        } else if (radius < shield_trail_radius * 0.9f) {
            vec_scale(&shield_trail_offsets[i][0], &shield_trail_offsets[i][0], shield_trail_radius * 0.9f / radius);
        }
        vec_add_ab(&points[newest], &center, &shield_trail_offsets[i][0]);
        points[newest].w = 0.05f;
        {
        s32 tail = *(s32 *)((i << 2) + (s32)shield_trail_point_counts) - 1;
        head = points + tail;
        }
        particle = particle_spawn_follow_sparkle(head, 2, 0, 1);
        {
        if (particle) {
            particle->color = shield_trail_head_sparkle_alpha_bits | *(u32 *)(pvars + 8);
            particle->size = shield_trail_head_sparkle_size * 210000.0f;
            particle->b2 = particle_type_textures.data[1];
        }
        }
        particle = particle_spawn_follow_sparkle(head, 2, 0, 1);
        {
        if (particle) {
            particle->color = 0x407F7F7F;
            particle->size = shield_trail_head_sparkle_size * 0.15f * 210000.0f;
        }
        }
        shield_trail_strip(points, 20, texture, texture, shield_trail_core_color, shield_trail_core_color & 0xFFFFFF, shield_trail_glow_color | *(u32 *)(pvars + 8), shield_trail_glow_color, 0, *(s32 *)((i << 2) + (s32)shield_trail_point_counts) - 1, *(s32 *)((i << 2) + (s32)shield_trail_point_counts), 0.02f, 0.07f, shield_trail_glow_extension);
    }
}
/* localdecomp:end func_L01_00342D18 */


/* localdecomp:start func_L01_00343650 */
extern s32 shield_moby;

/* Forgets the current shield moby, so that the Shield Charger can raise a new one. */
void shield_moby_forget(void) { shield_moby = 0; }
/* localdecomp:end func_L01_00343650 */

/* localdecomp:start func_L01_00343658 */
typedef int s128_00343658 __attribute__((mode(TI)));

extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern f32 rand_angle(void);
extern void dir_from_angles(f32 *out, f32 length, f32 a, f32 b);
extern f32 rand_range_signed(f32, f32);
/* The floats are declared among the ints (the registers are the same under EABI: ints and floats
   count separately) because gcc emits the argument moves in prototype order, and retail sets $f13
   before $a2 and $f14 before $t2. */
extern u8 *particle_spawn_sparkle(f32 *pos, s32 life, f32 size_end, f32 size, s32 colour, s32 roll,
                             s32 spin, f32 *velocity, f32 z, s32 n);

/* shield_zap_sparkles: the Shield Charger's zap at the point on the shell toward the enemy:
   eight pairs of 0x35 sparkles, each pair from one f = rand(1, 6): half f shrinking to 0.1 f
   in the shield's colour, and 0.4 f to 0.04 f in grey 0x7F, spinning opposite ways; both
   jittered +-0.1, 0.5-6 u/s any way, life 17 (20 at 60 Hz), render byte +9 0x74. */
void shield_zap_sparkles(s128_00343658 *at, s32 colour)
{
    f32 velocity[4];
    f32 pos[4];
    s32 i;
    s32 spin;
    f32 f;
    f32 speed;
    f32 a;
    u8 *sparkle;

    for (i = 0; i < 8; i++) {
        f = rand_range(1.0f, 6.0f);
        spin = rand_below(2);
        /* 1 or -1 */
        if (spin == 0) {
            spin--;
        }
        speed = rand_range(0.5f, 6.0f) * 0.020000001f;
        a = rand_angle();
        dir_from_angles(velocity, speed, a, rand_angle());
        *(s128_00343658 *)pos = *at;
        pos[0] += rand_range_signed(0.0f, 0.1f);
        pos[1] += rand_range_signed(0.0f, 0.1f);
        pos[2] += rand_range_signed(0.0f, 0.1f);
        sparkle = particle_spawn_sparkle(pos, 17, f * 0.1f, f, colour | 0x7F000000, 0, spin, velocity, 0.0f, 1);
        if (sparkle != 0) {
            sparkle[9] = 0x74;
        }
        sparkle = particle_spawn_sparkle(pos, 17, f * 0.04f, f * 0.4f, 0x7F7F7F7F, 1, -spin, velocity, 0.0f, 1);
        if (sparkle != 0) {
            sparkle[9] = 0x74;
        }
    }
}
/* localdecomp:end func_L01_00343658 */

/* localdecomp:start func_L01_00343850 */
extern u8 hero[];

/* shield_holds: whether the shield stays up: it has points left, and the hero's moby is of
   class 0, he isn't in critter mode, in the vehicle state or of state type 0x14, and has
   health. */
s32 shield_holds(f32 points)
{
    u8 *ratchet;

    if (points <= 0.0f
        /* his moby's class (hero + 0x25C0, moby + 0xAA) */
        || (ratchet = hero, *(s16 *)(*(u8 **)(ratchet + 0x25C0) + 0xAA) != 0)
        || ratchet[0x25E4] != 0                     /* critter mode */
        || *(s32 *)(ratchet + 0x25C4) == 0x31       /* state 49: the vehicle */
        || *(s32 *)(ratchet + 0x25CC) == 0x14       /* state type 0x14 */
        || *(s32 *)(ratchet + 0x2850) <= 0) {       /* no health */
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_00343850 */

/* localdecomp:start func_L01_003438C0 */
extern u8 sound_slots_base[];
extern void sound_stop(s32);
/* Stops the sound whose slot is at pvars+0x0C, if that slot is still in use by this moby, and
   marks the pvars as having none. */
void shield_sound_stop(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    s32 sound_slot = *(s32 *)(pvars + 12);
    if (sound_slot != -1) {
        u8 *sound = sound_slots_base + (sound_slot << 7);
        if (*(u8 **)(sound + 220) == moby && sound[208] != 0) {
            sound_stop(sound_slot);
        }
    }
    *(s32 *)(pvars + 12) = -1;
}
/* localdecomp:end func_L01_003438C0 */

/* localdecomp:start func_L01_00343928 */
extern u8 *hero_pad;
extern s32 megaturret_list_count[];
extern void lob_velocity(void *out, void *in, s32 a, s32 b, f32 c, f32 d, f32 e, f32 f);
extern s32 throw_landing_find(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern s32 timer_tick(void *);
extern void moby_play_sound(s32, s32, void *);
extern s32 ammo_use(s32, s32);
extern s32 ammo_get(s32);
extern void hero_fire_anim(s32);
extern void hero_fire_stop(void);
extern void megaturret_turret_spawn(void *, void *, void *);
extern void megaturret_marker_draw(u8 *);
extern void draw_callback_add_00343928(void (*)(u8 *), u8 *);

/* Updates the Megaturret Glove: each step solves the lob from the hand and finds where it would
   land, throws a turret when fire is pressed (playing the empty sound with no ammo, and only
   while fewer than six are out), and registers the landing marker's draw. */
void megaturret_update(u8 *moby) {
    f32 origin[4];
    f32 velocity[4];
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 ready;
    u8 *ratchet;
    u8 *hero_state_ptr;

    moby_point_position((s32)moby, 0, origin);
    lob_velocity(velocity,origin, 0, 0, 1.5f, 11.0f, 0.3f, 0.0044f);
    ready = 1;
    *(s32 *)(pvars + 0x24) = throw_landing_find(0.0044f, origin, velocity, pvars, pvars + 0x10, moby, 0, 0);

    ratchet = hero;
    if (*(s32 *)(ratchet +0x25C4) == 29) {
        if (!timer_tick(ratchet +0x28BC))
            ready = 0;
    } else {
        *(s32 *)(ratchet +0x28BC) = 33;
    }

    /* States: 0 set up, 1 waiting for fire, 2 throw animation, 3 short pause before the next
       throw. */
    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
        *(s32 *)(pvars + 0x24) = 0;
        /* Fall through. */
    case 1:
        hero_state_ptr = hero;
        if ((*(s32 *)(hero_pad + 0x1A4) & *(s32 *)(hero_state_ptr + 0x1210)) && !hero_state_ptr[0x25ED] && ready && megaturret_list_count[0] < 6) {
            if (ammo_use(-1, 1)) {
                hero_fire_anim(-1);
                moby[0x20] = 2;
                *(s32 *)(pvars + 0x20) = 17;
            } else {
                moby_play_sound(2, 0, moby);
            }
        } else if (!(ammo_get(-1) && megaturret_list_count[0] < 7)) {
            u8 *hero_now = hero;
            if (*(s32 *)(hero_pad + 0x1A4) & *(s32 *)(hero_now + 0x1210)) {
                moby_play_sound(2, 0, moby);
            }
        }
        break;
    case 2:
        if (timer_tick(pvars + 0x20)) {
            moby_play_sound(0, 0, moby);
            megaturret_turret_spawn(moby, origin, velocity);
            hero_fire_stop();
            moby[0x20] = 3;
            *(s32 *)(pvars + 0x20) = 8;
        }
        break;
    case 3:
        if (timer_tick(pvars + 0x20))
            moby[0x20] = 1;
        break;
    }
    draw_callback_add_00343928(megaturret_marker_draw, moby);
}
/* localdecomp:end func_L01_00343928 */

/* localdecomp:start func_L01_00343BA0 */
extern void landing_marker_draw(u8 *, u8 *, s32, s32, float);
/* Draw callback: draws the Megaturret's landing marker when the last throw prediction found a
   landing point. */
void megaturret_marker_draw(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    if (*(s32 *)(pvars + 36) != 0) {
        landing_marker_draw(pvars, pvars + 16, 0, 1, 1.0f);
    }
}
/* localdecomp:end func_L01_00343BA0 */

/* localdecomp:start func_L01_00343BD8 */
typedef struct {
    vu0_v4 velocity;      /* 0x00 */
    vu0_v4 trail[4];      /* 0x10..0x4F: position history, newest first */
    u8 *target;           /* 0x50 */
    s32 unk_54;           /* 0x54 */
    f32 wander_a;         /* 0x58 */
    f32 wander_b;         /* 0x5C */
    f32 speed;            /* 0x60 */
    f32 phase64;          /* 0x64 */
    f32 max_speed;        /* 0x68 */
    s16 light;            /* 0x6C (low half: puff counter) and 0x6E (light handle) */
    s16 light_h;
    f32 accel;            /* 0x70 */
    f32 hit_damage;           /* 0x74 */
    u8 rgba[4];           /* 0x78 */
    u8 search;            /* 0x7C */
    u8 trail_timer;       /* 0x7D */
    u16 life;             /* 0x7E */
    u8 weave;             /* 0x80 */
    u8 unk_81;            /* 0x81 */
    u8 pad82[2];
    f32 weave_phase;      /* 0x84 */
    f32 weave_rate;       /* 0x88 */
} SmallMissileVars;
typedef struct { s32 v[2]; } SmallMissileSmokePair;
typedef struct { vu0_v4 dir; u8 *source; s32 w14; u8 b18; u8 b19; u16 h1A; f32 f1C; s32 w20; } SmallMissileHit;
typedef union {
    struct { vu0_v4 a; vu0_v4 aim; vu0_v4 dir; } v;
    struct { vu0_v4 a; SmallMissileHit hit; } h;
    struct { vu0_v4 a; SmallMissileSmokePair pair; } t;
} Info_00343BD8;
extern s32 level_custom_gravity;
extern s32 gravity_cylinder_mode;
extern vu0_q hero_position;
extern s32 carry_platform;
extern u8 *coll_hit_moby[];
extern u8 coll_resolved_position[];
extern s32 hero_moby[];
extern s16 hero_on_gravity_boots[];
extern SmallMissileSmokePair small_missile_smoke_args __attribute__((section(".data")));
extern u8 hero[];
typedef struct { u8 pad[0x25C0]; u8 *player; } HeroPlayerMobyView;
extern u8 *ball_touched_mobys[];
extern s32 func_0013D3E0(void);
extern void ReleaseDeadOrExpiredSlots(s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 vec_length(void *);
extern f32 vec_distance(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 timer_tick(void *);
extern void vec_copy_unless_flag(void *, void *);
extern void carry_vector_if_platform(void *, void *);
extern s32 ball_damage(void *, s32, f32, void *, s32);
extern s32 target_claimed_free(s32, u8 *);
extern void target_claim(s32, u8 *, s32);
extern s32 coll_sphere_push(f32, void *, s32, u8 *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void damage_info_fill(void *, void *, s32, void *, f32);
extern void damage_queue(void *, void *);
extern void func_L01_0034C9F0(u8 *, s32, u8 *);
extern void moby_play_sound(s32, s32, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void small_blast_spawn(void *, void *, s32, f32, f32);
extern void moby_gravity_up(void *, void *, s32);
extern void moby_level_up(void *, void *);
extern u8 *moby_damage_record(void *);
extern void func_L01_0044C3C0(void *, void *, void *, void *, void *, s32, f32, f32, f32, f32);
extern f32 vec_distance_squared(void *, void *);
extern s32 hero_ground_carry_check(void);
extern u8 *particle_spawn_rising_smoke(u8 *, u8 *, s32, s32, s32, f32);
extern void projectile_curve_release(s32);
extern void target_claims_release(s32);
extern void projectile_curve_update(s32, void *, s32);
extern void draw_callback_add(void (*)(void *), void *);
extern void small_missile_draw_callback(char *);

/* Updates a small missile: on the first step it sets up its basis and position history;
   afterwards it looks for a target, weaves, moves, times out or leaves the map, hits what is in
   its way, steers toward the target with a wandering aim point, and leaves puffs behind. */
void small_missile_flight(u8 *moby) {
    SmallMissileVars *pvars = *(SmallMissileVars **)(moby + 0x68);
    vu0_v4 previous;
    vu0_v4 up = { 0.0f, 0.0f, 1.0f, 0.0f };
    vu0_v4 tail = { -0.3f };
    vu0_v4 history_step;
    Info_00343BD8 info;
    s32 life_left, puff_delay, history_timer;
    s32 k, hit, flag;
    f32 target_distance, velocity_length, travelled;

    tail.w = 1.0f;
    ReleaseDeadOrExpiredSlots((s32)moby);
    *(u16 *)(moby + 0x96) += 1;
    switch (moby[0x20]) {
    case 0: {
        s32 r;
        moby[0x20] = 1;
        r = func_0013D3E0();
        pvars->phase64 = 0.0f;
        pvars->light = r % 2;
        vec_set_length(moby + 0xC0, pvars, 1.0f);
        vec3_cross(moby + 0xD0, moby + 0xC0, &up);
        vec_set_length(moby + 0xD0, moby + 0xD0, 1.0f);
        vec3_cross(moby + 0xE0, moby + 0xD0, moby + 0xC0);
        vec_rotate_by_matrix(&tail, &tail, moby + 0xC0);
        vec_copy_unless_flag(moby + 0x10, moby + 0x10);
        carry_vector_if_platform(pvars, pvars);
        vec_add_ab(&tail, &tail, moby + 0x10);
        vec_set_length(&history_step, &tail, 0.01f);
        pvars->trail[0] = tail;
        for (k = 1; k < 4; k++) {
            vec_add_ab(&pvars->trail[k], &pvars->trail[k - 1], &history_step);
        }
        pvars->trail_timer = 2;
    }
    case 1:
    /* 343D7C: per-frame update */
    pvars->phase64 = pvars->phase64 - 0.1f;
    if (pvars->phase64 <= -8.0f) {
        pvars->phase64 = pvars->phase64 + 8.0f;
    }
    if (pvars->target != 0) {
        if (pvars->search == 0) {
            if ((s8)pvars->target[0x20] < 0 || *(s32 *)(pvars->target + 0x98) == 0 || pvars->target == moby) {
                pvars->target = 0;
            }
            if (pvars->target == 0) {
                s32 cnt, i;
                if (pvars->weave != 0 && *(u16 *)(moby + 0x96) >= 0x33) {
                    cnt = ball_damage(moby + 0x10, 0, 30.0f, moby, 0);
                } else {
                    cnt = ball_damage(moby + 0x10, 0, 15.0f, moby, 0);
                }
                for (i = 0; i < cnt; i++) {
                    u8 *other = ball_touched_mobys[i];
                    s16 cls;
                    if (!(*(u16 *)(other + 0x34) & 0x1000)) {
                        continue;
                    }
                    cls = *(s16 *)(other + 0xAA);
                    if (cls == 0xA7E || cls == 0x1ADA || cls == 0 || cls == 0x1853) {
                        continue;
                    }
                    if (other == ((HeroPlayerMobyView *)hero)->player) {
                        continue;
                    }
                    if ((*(u8 **)(other + 0x24))[0x46] != 5) {
                        continue;
                    }
                    if (target_claimed_free((s32)((HeroPlayerMobyView *)hero)->player, other) != 0) {
                        target_claim((s32)((HeroPlayerMobyView *)hero)->player, other, 0xC8);
                        pvars->target = other;
                        break;
                    }
                }
            }
        }
    }
    previous = *(vu0_v4 *)(moby + 0x10);
    vec_set_length(moby + 0xC0, pvars, 1.0f);
    vec3_cross(moby + 0xD0, moby + 0xC0, &up);
    vec_set_length(moby + 0xD0, moby + 0xD0, 1.0f);
    vec3_cross(moby + 0xE0, moby + 0xD0, moby + 0xC0);
    if (pvars->weave != 0) {
        f32 radians_per_degree = 0.017453292f;
        velocity_length = vec_length(pvars);
        info.v.a = *(vu0_v4 *)(moby + 0xC0);
        pvars->weave_phase = angle_add(pvars->weave_phase, pvars->weave_rate * radians_per_degree);
        vec_rotate_axis(pvars, &info.v.a, moby + 0xD0, pvars->weave_phase * radians_per_degree);
        vec_rotate_axis(pvars, pvars, moby + 0xE0, pvars->weave_phase * radians_per_degree);
        vec_set_length(pvars, pvars, velocity_length);
    }
    vec_add_ba(moby + 0x10, moby + 0x10, pvars);
    life_left = pvars->life;
    if (timer_tick(&life_left) != 0) {
        moby[0x20] = 2;
        *(u16 *)(moby + 0x34) |= 0x41;
    }
    pvars->life = (u16)life_left;
    if (*(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f
        || *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f
        || *(f32 *)(moby + 0x18) < 2.0f || *(f32 *)(moby + 0x18) > 1021.0f) {
        moby[0x20] = 2;
        *(vu0_v4 *)(moby + 0x10) = previous;
        *(u16 *)(moby + 0x34) |= 0x41;
    }
    tail.x = -0.3f; tail.y = 0.0f; tail.z = 0.0f; tail.w = 1.0f;
    vec_rotate_by_matrix(&tail, &tail, moby + 0xC0);
    vec_add_ab(&tail, &tail, moby + 0x10);
    vec_copy_unless_flag(&tail, &tail);
    *(f32 *)(moby + 0xD4) *= 0.5f;
    *(f32 *)(moby + 0xE8) *= 0.5f;
    hit = 0;
    if (pvars->weave != 0) {
        if (*(u16 *)(moby + 0x96) >= 0xD) {
            if (coll_sphere_push(0.25f, moby + 0x10, 0x10, moby) != 0) {
                hit = 1;
            } else {
                hit = coll_line(&previous, moby + 0x10, 0x10, moby, 0) != 0;
            }
            if (hit && coll_hit_moby[0] != 0) {
                u16 hit_class = *(u16 *)(coll_hit_moby[0] + 0xAA);
                s16 cls;
                /* FAKEMATCH: cls is a second name of hc (s16), so the last three tests use the sign-extended class as retail */
                if (hit_class == 0x1366 || hit_class == 0x1367 || (cls = hit_class) == 0x1ADA || cls == 0 || cls == 0x1853) {
                    hit = 0;
                }
            }
        }
    } else {
        if (coll_sphere_push(0.25f, moby + 0x10, 0x10, moby) != 0) {
            hit = 1;
        } else {
            hit = coll_line(&previous, moby + 0x10, 0x10, moby, 0) != 0;
        }
        if (hit && coll_hit_moby[0] != 0) {
            u16 hit_class = *(u16 *)(coll_hit_moby[0] + 0xAA);
            s16 cls;
            /* FAKEMATCH: cls is a second name of hc (s16), so the last three tests use the sign-extended class as retail */
            if (hit_class == 0x1366 || hit_class == 0x1367 || (cls = hit_class) == 0x1ADA || cls == 0 || cls == 0x1853) {
                hit = 0;
            }
        }
    }
    if (hit) {
        s32 cnt, i;
        cnt = ball_damage(moby + 0x10, 0, 1.0f, moby, 0);
        for (i = 0; i < cnt; i++) {
            u16 fl = *(u16 *)(ball_touched_mobys[i] + 0x34);
            s16 cls;
            f32 damage;
            if (!(fl & 0x1000)) {
                if (!(fl & 0x4000)) {
                    continue;
                }
                cls = *(s16 *)(ball_touched_mobys[i] + 0xAA);
                if (cls == 0x1ADA || cls == 0 || cls == 0x1853) {
                    continue;
                }
            }
            damage = pvars->hit_damage;
            if (pvars->weave != 0) {
                damage_info_fill(&info.h.hit, *(void **)(moby + 0xB8), 0x110000, pvars, damage);
            } else if (pvars->unk_81 != 0) {
                damage_info_fill(&info.h.hit, *(void **)(moby + 0xB8), 0x110000, pvars, damage);
            } else {
                damage_info_fill(&info.h.hit, moby, 0x110000, pvars, damage);
            }
            info.h.hit.b18 = 5;
            info.h.hit.b19 = 3;
            info.h.hit.h1A = *(u16 *)(moby + 0xAA);
            damage_queue(ball_touched_mobys[i], &info.h.hit);
            if (pvars->weave == 0) {
                func_L01_0034C9F0(ball_touched_mobys[i], 0xA2, *(u8 **)(moby + 0xB8));
            }
        }
        if (pvars->weave != 0) {
            moby_play_sound(0, 0, moby);
            explosion_spawn(coll_resolved_position, 0, 1, 1, 1, 1, 1, 0, 0.4f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        } else {
            small_blast_spawn(moby, coll_resolved_position, 0, 1.0f, 13.0f);
        }
        moby[0x20] = 2;
        *(u16 *)(moby + 0x34) |= 0x41;
    }
    /* 3444C0: speed and steering */
    {
        f32 s;
        if (pvars->max_speed < pvars->speed) {
            s = pvars->max_speed * 0.020000001f;
        } else {
            s = pvars->speed * 0.020000001f;
        }
        vec_set_length(pvars, pvars, s);
    }
    pvars->speed = pvars->speed + pvars->accel * 1.44f;
    if (pvars->target != 0) {
        u8 *r = moby_damage_record(pvars->target);
        moby_gravity_up(pvars->target, &info.v.a, 1);
        /* FAKEMATCH: extra temporary; the snapshot of `level_custom_gravity` only changes gcse's table size */
        flag = level_custom_gravity;
        if (r != 0 && flag == 0) {
            vec_scale(&info.v.aim, pvars->target + 0xE0, *(f32 *)(r + 0x10));
            vec_add_ab(&info.v.aim, &info.v.aim, pvars->target + 0x10);
        } else if (flag != 0) {
            moby_level_up(moby, &info.v.dir);
            vec_set_length(&info.v.dir, &info.v.dir, 1.0f);
            vec_add_ab(&info.v.aim, &info.v.dir, pvars->target + 0x10);
        } else {
            info.v.aim = *(vu0_v4 *)(pvars->target + 0x10);
        }
        target_distance = vec_distance(moby + 0x10, &info.v.aim);
        if (pvars->rgba[3] != 0) {
            if (target_distance < 1.5f) {
                target_distance = 0.0f;
            }
        } else if (target_distance < 0.25f) {
            target_distance = 0.0f;
        }
        if (level_custom_gravity == 0 && gravity_cylinder_mode == 0 && hero_on_gravity_boots[0] == 0) {
            info.v.aim.y += fast_sin(pvars->wander_b) * (target_distance * 0.749f > 0.749f ? 0.749f : target_distance * 0.749f);
            info.v.aim.x -= fast_cos(pvars->wander_b) * (target_distance * 0.751f > 0.751f ? 0.751f : target_distance * 0.751f);
            info.v.aim.z += (fast_sin(pvars->wander_a) + 1.0f) * (target_distance * 0.5f > 0.5f ? 0.5f : target_distance * 0.5f);
        }
        if (pvars->rgba[3] != 0) {
            func_L01_0044C3C0(moby + 0x10, pvars, &info.v.aim, &pvars->unk_54, &info.v.a, 0, 0.036000002f, 0.24000001f, 0.0f, 1.0f);
        } else {
            func_L01_0044C3C0(moby + 0x10, pvars, &info.v.aim, &pvars->unk_54, &info.v.a, 0, 0.036000002f, 0.24000001f, 0.0f, 0.25f);
        }
    }
    travelled = vec_distance(moby + 0x10, &previous);
    info.v.a.w = -1.0f;
    puff_delay = pvars->rgba[2];
    if (timer_tick(&puff_delay) != 0 || pvars->rgba[2] == 0) {
        info.t.pair = small_missile_smoke_args;
        if (!(pvars->weave != 0 && vec_distance_squared(moby + 0x10, &hero_position) > 900.0f) && hero_ground_carry_check() == 0) {
            particle_spawn_rising_smoke(moby, (u8 *)&info.v.a, info.t.pair.v[pvars->light % 2], pvars->rgba[0], pvars->rgba[1], travelled * 0.5f);
        }
        pvars->light = pvars->light + 1;
    }
    pvars->rgba[2] = (u8)puff_delay;
    pvars->wander_b = angle_add(pvars->wander_b, rand_range(0.01f, 0.1f));
    pvars->wander_a = angle_sub(pvars->wander_a, rand_range(0.025f, 0.25f));
    history_timer = pvars->trail_timer;
    if (carry_platform != 0) {
        for (k = 3; k > 0; k--) {
            vu0_v4 *p = &pvars->trail[k];
            p[0] = p[-1];
            vec_copy_unless_flag(p, p);
        }
        pvars->trail[0] = tail;
    } else if (timer_tick(&history_timer) != 0) {
        for (k = 3; k > 0; k--) {
            pvars->trail[k] = pvars->trail[k - 1];
        }
        pvars->trail[0] = tail;
        history_timer = 2;
    }
    pvars->trail_timer = (u8)history_timer;
    break;
    case 2:
        projectile_curve_release(pvars->light_h);
        target_claims_release(hero_moby[0]);
        moby_remove((void *)moby);
        return;
    }
    if (moby != 0 && moby[0x20] != 0xFE && moby[0x20] != 0xFD) {
        vec_copy_unless_flag(moby + 0x10, moby + 0x10);
        carry_vector_if_platform(pvars, pvars);
        projectile_curve_update(pvars->light_h, pvars, 0);
    }
    draw_callback_add((void (*)(void *))small_missile_draw_callback, moby);
}
/* localdecomp:end func_L01_00343BD8 */

/* localdecomp:start func_L01_00344A40 */
/* Sets the moby's state byte (+0x20) to 2. */
void small_missile_expire(u8 *moby) {
    moby[32] = 2;
}
/* localdecomp:end func_L01_00344A40 */

LINKER_REMNANT("asm/levels", func_L01_00344A50);

/* localdecomp:start func_L01_00344A58 */
typedef struct {
    u8 pad0[0x48];
    s32 w48;
    s32 pad4C;
} E_00344A58;

extern E_00344A58 D_L01_002797C0[];

/* Clears the word at +0x48 of each of the 300 records of D_L01_002797C0. */
void func_L01_00344A58(void) {
    s32 i;
    for (i = 299; i >= 0; i--) {
        D_L01_002797C0[i].w48 = 0;
    }
}
/* localdecomp:end func_L01_00344A58 */
