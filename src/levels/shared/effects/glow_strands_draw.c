#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/effects/glow_strands_draw.h"
#include "pvars/shared_effects.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/globals_camera.h"
#include "structs/effects_types.h"
#include "structs/globals_weapons.h"
#include "structs/particle.h"


/* `glow_strands_draw`: glow-strand draw, after rac2's DrawAnimatedMeshAndGlowEffect_pal
 * (src/pal/levels/shared/L05_003D5D90-g8.c): one vertex counter for both loops, matrix then colour then
 * blend, the s16 [][4][3] corner table and the block-declared strand counter `s`.
 * - `inactive` has one set (`= 0`, at the end of the strand loop) and is read uninitialised on the first
 *   strand: retail's flag is a REG_EQUIV-0 pseudo with no hard reg (reload's `daddu $a3,$0,$0` before bnez).
 *   Every initialised spelling is folded by cse1 or by gcse's last cprop. rac2 precedent for reading an
 *   uninitialised scalar local: func_003116E8 (src/game/0030F7B0.c, `member` on the group==255 path).
 * - The trail address is built as a byte offset in the helper call so 0x2240 stays inside the 0.25 loop
 *   (loop.c lowers its hoist threshold by 3 per move).
 * - Spill slots of gcse's PRE'd stack addresses follow its hash order, so the table size (half the insn
 *   count) must be one of retail's; the two trail stores share one asm block for that count. */
/* localdecomp:start func_L01_0038EB80 */
#include "vu0.h"
typedef struct { f32 v[4][4]; u32 color[4]; f32 uv[4][2]; unsigned long gs[4]; } GlowQuadPacket;
typedef struct {
    /* 0x000 */ u8 pad0[0x140];
    /* 0x140 */ f32 pos[4];
} GameCamera;
typedef struct {
    /* 0x00 */ s32 index;
    /* 0x04 */ f32 scale;
    /* 0x08 */ s32 pad8;
    /* 0x0C */ s32 stamp;
} GlowStrandsVars;
extern GameCamera game_camera;
extern s32 frame_counter;
extern s32 D_L01_001DDFC8_sda, D_L01_001DDFCC_sda, D_L01_001DDFD0_sda, D_L01_001DDFD4_sda;
extern f32 D_L01_001DDFD8_sda, D_L01_001DDFDC_sda;
__asm__(".extern D_L01_001DDFC8_sda, 4");
__asm__(".extern D_L01_001DDFCC_sda, 4");
__asm__(".extern D_L01_001DDFD0_sda, 4");
__asm__(".extern D_L01_001DDFD4_sda, 4");
__asm__(".extern D_L01_001DDFD8_sda, 4");
__asm__(".extern D_L01_001DDFDC_sda, 4");
extern f32 glow_strand_point_directions[][4];
extern vu0_v4 glow_strand_mesh_vertices[];
extern s16 glow_strand_quad_indices[][4][3];
extern f32 glow_strand_uvs[][2];
extern s32 D_L01_001E1FF8[] __attribute__((section(".sdata")));
extern vu0_v4 glow_strand_origins[][4];
extern s32 glow_strand_opacity[][4];
extern vu0_q glow_strand_points[][4][137];
extern f32 glow_strand_point_lengths[][4][137];
extern f32 glow_flash_size[] __attribute__((section(".sdata")));
extern s32 glow_flash_alpha[] __attribute__((section(".sdata")));
extern s32 glow_fade_delay[] __attribute__((section(".sdata")));
extern s32 glow_fade_level[] __attribute__((section(".sdata")));
static inline void nudge_0038EB80(vu0_q *pt, InfectoBurstStartFxView *t, vu0_v4 *sum) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*t));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*pt));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(qa) : "j"(qb));
    __asm__("sqc2 %2, %0\n\tsqc2 %2, %1" : "=m"(*pt), "=m"(*sum) : "j"(qa));
}
/* Draws the glowing strands of a moby as ribbons that turn to the camera. */
void glow_strands_draw(struct Moby *moby) {
    extern unsigned long fx_tex0(s32);
    extern void packet_set_gs_register(s32, unsigned long);
    extern f32 fast_atan2(f32, f32);
    extern f32 vec_distance_xy(f32 *, f32 *);
    extern void matrix_from_angles(f32 *, f32 *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void fx_quad_draw(void *, void *, s32);
    extern s32 timer_tick(void *);
    extern void moby_remove(void *);
    GlowQuadPacket packet;
    f32 matrix[16];
    InfectoBurstStartFxView angles;
    InfectoBurstStartFxView tmp;
    vu0_v4 sum;
    u32 color;
    struct GlowStrandsVars *vars = moby->pvar;
    s32 i, k;
    s32 inactive; /* read before its first set, as rac2 func_003116E8 (src/game/0030F7B0.c) passes `member` */
    packet.gs[1] = fx_tex0(0x39);
    packet.gs[2] = 0xFF9000000260UL;
    packet.gs[0] = 0;
    packet_set_gs_register(0x47, 0x53001);
    angles.f[0] = moby->rotation.x;
    angles.f[1] = moby->rotation.y;
    angles.f[2] = moby->rotation.z;
    angles.f[3] = 0.0f;
    angles.f[2] = fast_atan2(game_camera.pos[0] - moby->position.x, game_camera.pos[1] - moby->position.y);
    angles.f[1] = -fast_atan2(vec_distance_xy(&moby->position.x, game_camera.pos), game_camera.pos[2] - moby->position.z);
    /* phase 1: per strand, retail rebuilds the camera matrix, nudges every 5th
     * point of the strand's trail (i = 10..40) and walks the 42 quads writing
     * the scrolling u coordinate back to the table; the packet it fills here is
     * overwritten before the only draw in phase 2. */
    {
        s32 s;
    for (s = 0; s < 4; s++) {
        matrix_from_angles(matrix, angles.f);
        matrix[12] = glow_strand_origins[vars->index][s].x;
        matrix[13] = glow_strand_origins[vars->index][s].y;
        matrix[14] = glow_strand_origins[vars->index][s].z;
        matrix[15] = 1.0f;
        color = (glow_strand_opacity[vars->index][s] << 24) | 0x808080;
        packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = color;
        packet.gs[3] = (unsigned long)D_L01_001DDFC8_sda | ((unsigned long)D_L01_001DDFCC_sda << 2) |
            ((unsigned long)D_L01_001DDFD0_sda << 4) | ((unsigned long)D_L01_001DDFD4_sda << 6) | 0x8000000000UL;
        /* BUG: inactive is read here before it is set for the first time. */
        if (inactive == 0) {
        for (i = 0; i < 45; i++) {
            if (i % 5 == 0 && i >= 6) {
                vu0_v4 *pt;
                vu0_q qa, qb;
                vec_scale(tmp.f, glow_strand_point_directions[i], glow_strand_point_lengths[vars->index][s][i]);
                nudge_0038EB80((vu0_q *)((u8 *)glow_strand_points + (i * 16 + (vars->index * 0x2240 + s * 0x890))), &tmp, &sum);
            }
        }
        } else {
        for (i = 0; i < 45; i++) {
            if (i % 5 == 0 && i >= 6) {
                vu0_v4 *pt;
                vu0_q qa, qb;
                vec_scale(tmp.f, glow_strand_point_directions[i], glow_strand_point_lengths[vars->index][s][i] * 0.25f);
                nudge_0038EB80((vu0_q *)((u8 *)glow_strand_points + (i * 16 + (vars->index * 0x2240 + s * 0x890))), &tmp, &sum);
            }
        }
        }
        inactive = 0;
        for (i = 0; i < 42; i++) {
            for (k = 0; k < 4; k++) {
                s32 vi = glow_strand_quad_indices[i][k][0];
                s32 ui = glow_strand_quad_indices[i][k][1];
                vu0_v4 *pt = (vu0_v4 *)((u8 *)glow_strand_points + (vi * 16 + (vars->index * 0x2240 + s * 0x890)));
                f32 u, nu;
                vec_add_ab(&tmp, &glow_strand_mesh_vertices[vi], pt);
                vec_scale(packet.v[k], tmp.f, D_L01_001DDFD8_sda * vars->scale);
                u = glow_strand_uvs[ui][0];
                packet.uv[k][0] = u;
                packet.uv[k][1] = glow_strand_uvs[ui][1];
                nu = u + 0.0001f;
                glow_strand_uvs[ui][0] = nu;
                if (8.0f < nu) glow_strand_uvs[ui][0] = nu - 8.0f;
            }
        }
    }
    }
    /* phase 2: the one billboard quad at the object */
    packet.gs[1] = fx_tex0(0x39);
    packet.gs[2] = 0xFF9000000260UL;
    packet.gs[0] = 0;
    packet.gs[3] = (unsigned long)D_L01_001DDFC8_sda | ((unsigned long)D_L01_001DDFCC_sda << 2) |
        ((unsigned long)D_L01_001DDFD0_sda << 4) | ((unsigned long)D_L01_001DDFD4_sda << 6) |
        ((unsigned long)glow_flash_alpha[vars->index] << 32);
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = 0x7F204080;
    packet.uv[0][0] = 0; packet.uv[0][1] = 0; packet.uv[1][0] = 1; packet.uv[1][1] = 0;
    packet.uv[2][0] = 0; packet.uv[2][1] = 1; packet.uv[3][0] = 1; packet.uv[3][1] = 1;
    packet.v[0][2] = -2; packet.v[1][2] = 2; packet.v[2][2] = -2; packet.v[3][2] = 2;
    packet.v[0][1] = -2; packet.v[1][1] = -2; packet.v[2][1] = 2; packet.v[3][1] = 2;
    packet.v[0][0] = 0; packet.v[1][0] = 0; packet.v[2][0] = 0; packet.v[3][0] = 0;
    matrix_from_angles(matrix, angles.f);
    vec_scale(packet.v[0], packet.v[0], glow_flash_size[vars->index] * vars->scale);
    vec_scale(packet.v[1], packet.v[1], glow_flash_size[vars->index] * vars->scale);
    vec_scale(packet.v[2], packet.v[2], glow_flash_size[vars->index] * vars->scale);
    vec_scale(packet.v[3], packet.v[3], glow_flash_size[vars->index] * vars->scale);
    matrix[12] = moby->position.x;
    matrix[13] = moby->position.y;
    matrix[14] = moby->position.z;
    matrix[15] = 1.0f;
    fx_quad_draw(&packet, matrix, 0);
    /* phase 3: grow/fade once per frame stamp, destroy when faded out */
    if (vars->stamp != frame_counter) {
        glow_flash_size[vars->index] += 0.4f;
        glow_flash_alpha[vars->index] -= 5;
        if (glow_flash_alpha[vars->index] < 0) glow_flash_alpha[vars->index] = 0;
    }
    if (vars->stamp != frame_counter && timer_tick(&glow_fade_delay[vars->index])) {
        glow_fade_level[vars->index] -= 8;
        if (glow_fade_level[vars->index] < 0) {
            glow_fade_level[vars->index] = 0;
            D_L01_001E1FF8[vars->index] = 0;
            D_L01_001DDFDC_sda -= 1.0f;
            moby_remove(moby);
            return;
        }
    }
    packet_set_gs_register(0x47, 0x5360B);
    vars->stamp = frame_counter;
}
/* localdecomp:end func_L01_0038EB80 */

/* localdecomp:start func_L01_0038F3F8 */
#include "vu0.h"
extern s32 D_L01_0029EE00[][4];
extern s32 D_L01_0029EDB0[][4];
extern f32 D_L01_001E1F80[] __attribute__((section(".sdata")));
extern f32 D_L01_001E1FB0[] __attribute__((section(".sdata")));
extern f32 D_L01_001E1FC8[] __attribute__((section(".sdata")));
/* Sets up a moby's four glow strands: random lengths for the 137 points of each, a jittered
   origin and random opacity, and resets the glow's size and opacity. */
void glow_strands_init(struct Moby *moby) {
    extern f32 rand_range(f32, f32);
    extern s32 random_next(void);
    struct GlowVars *index = moby->pvar;
    s32 i,j;
    for(i=0;i<4;i++) {
        for(j=0;j<137;j++) {
            f32 length=rand_range(0.5f,4.0f);
            qzero(&glow_strand_points[index->unk_00][i][j]);
            glow_strand_point_lengths[index->unk_00][i][j]=length;
        }
        *(vu0_q *)((u8 *)glow_strand_origins + index->unk_00 * 64 + i * 16)=*(vu0_q *)&moby->position;
        D_L01_0029EE00[index->unk_00][i]=5;
        glow_strand_opacity[index->unk_00][i]=random_next()%128+128;
        D_L01_0029EDB0[index->unk_00][i]=random_next()%2+6;
        glow_strand_origins[index->unk_00][i].x += rand_range(0.0f,0.5f)+ -0.25f;
        glow_strand_origins[index->unk_00][i].y += rand_range(0.0f,0.5f)+ -0.25f;
        glow_strand_origins[index->unk_00][i].z += rand_range(0.0f,0.5f)+ -0.25f;
    }
    glow_flash_size[index->unk_00]=0.01f;
    glow_flash_alpha[index->unk_00]=128;
    D_L01_001E1F80[index->unk_00]=0.1f;
    glow_fade_delay[index->unk_00]=5;
    glow_fade_level[index->unk_00]=128;
    D_L01_001E1FB0[index->unk_00]=0.0f;
    D_L01_001E1FC8[index->unk_00]=0.0f;
}
/* localdecomp:end func_L01_0038F3F8 */

/* localdecomp:start func_L01_0038F728 */
typedef struct {
    vu0_q rotation;
    s32 duration;
    s32 unk_14;
    s32 unk_18;
} InfectoBurstVars;


extern s32 level_custom_gravity;
__asm__(".extern D_L01_001D673C, 16");
extern u8 *hero_moby[];
extern vu0_q coll_hit_point_l01[];
extern u8 zero_vector[8];
__asm__(".extern D_L01_001DDFE0_sda, 4");
__asm__(".extern D_L01_001DDFE4_sda, 4");
extern f32 D_L01_001DDFE0_sda __attribute__((section(".sdata")));
extern f32 D_L01_001DDFE4_sda __attribute__((section(".sdata")));

typedef struct {
    /* 0x00 */ u8 pad_00[0xB8];
    /* 0xB8 */ s32 parent;
} GlowStrandsDrawBurst;



/* Update of the Infecto-Bomb's blob: it falls under gravity, leaves a particle trail and
   collides along its path, snapping onto a mobile target it hits. In state 2 it releases gas and
   the burst moby and is deleted; it is also deleted outside the level bounds. */
void infecto_bomb_update(struct Moby *moby) {
    extern void blob_shadow_add(void *, f32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern void infecto_bomb_particles(struct Moby *);
    extern s32 rand_below(s32);
    extern void gravity_up(void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern void infecto_bomb_ground_gas(vu0_v4 *);
    extern void gravity_direction(void *, void *, s32);
    extern void carry_vector_if_platform(void *, void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_gravity(void *, void *, f32);
    extern s32 shot_bounce_resolve(CollSweepMove *, s32);
    extern struct DamageRecord *moby_damage_record(void *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern s32 moby_play_sound(s32, s32, void *);
    extern f32 rand_angle(void);
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern struct Particle *particle_spawn_gas_cloud(void *, u32, u32, f32, f32, s32);
    extern struct Moby *infecto_burst_spawn(vu0_q *, vu0_q *);
    extern void projectile_curve_release(s32);
    extern void moby_remove(void *);
    extern f32 angle_add(f32, f32);
    vu0_v4 old_position;
    s32 options[2];
    vu0_v4 direction;
    CollSweepMove sweep;
    vu0_v4 point, normal, offset;
    struct InfectoBombVars *vars = moby->pvar;
    blob_shadow_add(moby, 1.0f);
    if (hero_ground_carry_check()) vec_copy_unless_flag(&moby->position, &moby->position);
    switch (moby->state) {
    case 0:
        moby->state = 1;
    case 1:
        infecto_bomb_particles(moby);
        if (!level_custom_gravity && !hero_ground_carry_check() && rand_below(2)) {
            gravity_up(&moby->position, &direction);
            vec_set_length(&direction, &direction, -5.0f);
            vec_add_ba(&direction, (&moby->position), &direction);
            if (coll_line(&moby->position, &direction, 0, hero_moby[0], 0)) infecto_bomb_ground_gas((vu0_v4 *)coll_hit_point_l01);
        }
        old_position = moby->position;
        gravity_direction(&old_position, &direction, 1);
        vec_add_ab((&moby->position), (&moby->position), vars);
        vec_copy_unless_flag(&moby->position, &moby->position);
        carry_vector_if_platform(vars, vars);
        projectile_curve_update(vars->unk_34, vars, 0);
        projectile_gravity(&moby->position, vars, 0.0048f);
        options[0] = 0;
        options[1] = 0xCE3;
        sweep.start = *(vu0_q *)&old_position;
        sweep.end = *(vu0_q *)&moby->position;
        sweep.velocity = *(vu0_q *)&vars->velocity;
        sweep.hit = moby;
        sweep.options = options;
        sweep.mode = 2;
        sweep.radius = 0.25f;
        sweep.factor0 = D_L01_001DDFE0_sda;
        sweep.factor1 = D_L01_001DDFE4_sda;
        sweep.flags = 0;
        sweep.unknown = 0;
        sweep.unk_58 = 0;
        if (shot_bounce_resolve(&sweep, -1) == 2) moby->state = 2;
        *(vu0_q *)&moby->position = sweep.end;
        *(vu0_q *)&vars->velocity = sweep.velocity;
        *(vu0_q *)&vars->unk_20 = sweep.start;
        if (sweep.hit && ((*(u8 **)&((struct Moby *)sweep.hit)->pclass)[0x46] == 5 ||
            (*(u8 **)&((struct Moby *)sweep.hit)->pclass)[0x46] == 9 || (((struct Moby *)sweep.hit)->mode_flags & 0x4000))) {
            struct DamageRecord *damage_record = moby_damage_record(sweep.hit);
            gravity_up(sweep.hit + 0x10, &normal);
            point = moby->position;
            if (damage_record) {
                vec_scale((f32 *)&offset, (f32 *)&normal, damage_record->aim_height);
                vec_add_ab(&point, &point, &offset);
            }
            vec_scale((f32 *)&normal, (f32 *)&normal, -3.0f);
            moby->state = 2;
            vec_add_ab(&normal, &normal, &point);
            *(vu0_q *)&moby->position = coll_hit_point_l01[0];
            *(vu0_q *)&vars->unk_20 = coll_hit_point_l01[2];
            vec_set_length(&vars->unk_20, &vars->unk_20, 1.0f);
            if (coll_line(&point, &normal, 6, sweep.hit, 0)) {
                *(vu0_q *)&moby->position = coll_hit_point_l01[0];
                *(vu0_q *)&vars->unk_20 = coll_hit_point_l01[2];
                vec_set_length(&vars->unk_20, &vars->unk_20, 1.0f);
            }
        }
        break;
    case 2:
        moby_play_sound(0, 0, moby);
        if (!level_custom_gravity && !hero_ground_carry_check()) {
            s32 i;
            for (i = 0; i < 1; i++) {
                f32 angle = rand_angle();
                f32 radius = rand_range(0, 0.6f);
                f32 size = rand_range(0, 1.5f);
                f32 lifetime = rand_range(1.5f, 5.5f);
                s32 alpha = rand_int(100, 160);
                direction.x = fast_cos(angle) * radius;
                direction.y = fast_sin(angle) * radius;
                direction.z = 0;
                vec_add_ba(&direction, &direction, (&moby->position));
                particle_spawn_gas_cloud(&direction, 0x30305020, 0x182810, size, lifetime, alpha);
                }
        }
        {
            struct Moby *burst = infecto_burst_spawn(&moby->position, (vu0_q *)zero_vector);
            ((GlowStrandsDrawBurst *)burst)->parent = vars->parent;
        }
        projectile_curve_release(vars->unk_34);
        moby_remove(moby);
        return;
    }
    moby->rotation.x = angle_add(moby->rotation.x, vars->angle);
    moby->rotation.y = angle_add(moby->rotation.y, vars->angle2);
    blob_shadow_add(moby, 0.2f);
    if (moby->position.x < 2.0f || moby->position.x > 1021.0f ||
        moby->position.y < 2.0f || moby->position.y > 1021.0f ||
        moby->position.z < 2.0f || moby->position.z > 1021.0f) {
        projectile_curve_release(vars->unk_34);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_0038F728 */

/* localdecomp:start func_L01_0038FCA8 */
/* Sets the moby's state to 2, the state in which the Infecto-Bomb's blob bursts (probably only
   used for that moby). */
void infecto_bomb_burst(struct Moby *moby) {
    moby->state = 2;
}
/* localdecomp:end func_L01_0038FCA8 */

/* localdecomp:start func_L01_0038FCB8 */
extern u8 *particle_type_textures[];
/* Emits the flying blob's trail for one frame: three sprite particles drifting off it and, one
   time in three, a falling spark. */
void infecto_bomb_particles(struct Moby *moby) {
    extern void rand_direction(void *, f32, f32);
    extern void vec_scale(f32 *, f32 *, f32);
    extern s32 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void gravity_up(void *, void *);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void particle_spawn_spark(void *, void *, u32, f32, f32);
    vu0_v4 position, velocity, offset, normal;
    s32 i, j, k;
    struct Particle *particle;
    for (i = 0; i < 1; i++) {
        rand_direction(&velocity, 0.035f, 0.05f);
        vec_scale(&offset.x, &velocity.x, 10.0f);
        vec_add_ab(&position, &offset, &moby->position);
        /* BUG: the limits are the wrong way round, so this is always -1; 3 times in this
           function. */
        particle = particle_spawn_sprite(&position, &velocity, (rand_int(10, 30) * 5 + 2) / 6, 0x5A182,
                     rand_int(-1, -3), 0x20, 0, 94500.0f, 199500.0f, 0.0096f, 0);
        if (particle) {
            particle->blend = rand_below(2) ? 0x48 : 0x44;
            particle->texture = *particle_type_textures[0x5C / 4];
        }
    }
    for (j = 0; j < 1; j++) {
        rand_direction(&velocity, 0.01f, 0.04f);
        vec_scale(&offset.x, &velocity.x, 10.0f);
        vec_add_ab(&position, &offset, &moby->position);
        particle = particle_spawn_sprite(&position, &velocity, (rand_int(10, 30) * 5 + 2) / 6, 0x5A182,
                     rand_int(-1, -3), 0x20, 0, 73500.0f, 52500.0f, 0.0096f, 0);
        if (particle) {
            particle->blend = rand_below(2) ? 0x48 : 0x44;
            particle->texture = *particle_type_textures[0x1A4 / 4];
        }
    }
    for (k = 0; k < 1; k++) {
        rand_direction(&velocity, 0.01f, 0.03f);
        vec_scale(&offset.x, &velocity.x, 10.0f);
        vec_add_ab(&position, &offset, &moby->position);
        particle = particle_spawn_sprite(&position, &velocity, (rand_int(10, 30) * 5 + 2) / 6, 0x5A182,
                     rand_int(-1, -3), 0x20, 0, 73500.0f, 31500.001953125f, 0.0096f, 0);
        if (particle) {
            particle->blend = rand_below(2) ? 0x48 : 0x44;
            particle->texture = *particle_type_textures[0x88 / 4];
        }
    }
    if (rand_below(3) == 0) {
        rand_direction(&velocity, 0.01f, 0.03f);
        vec_scale(&offset.x, &velocity.x, 20.0f);
        vec_add_ab(&position, &offset, &moby->position);
        gravity_up(&moby->position, &normal);
        vec_set_length(&normal, &normal, -rand_range(0.01f, 0.05f));
        particle_spawn_spark(&position, &normal, 0x4005A182, -1.0f, -0.004f);
    }
}
/* localdecomp:end func_L01_0038FCB8 */

/* localdecomp:start func_L01_003900F8 */
#include "vu0.h"
/* Spawns one gas cloud particle at a random point within 0.6 units horizontally of origin. */
void infecto_bomb_ground_gas(vu0_v4 *origin) {
    extern f32 rand_angle(void);
    extern f32 rand_range(f32 low, f32 high);
    extern s32 rand_int(s32, s32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32 angle);
    extern struct Particle *particle_spawn_gas_cloud(void *, u32, u32, f32, f32, s32);
    extern s32 rand_below(s32);
    vu0_v4 position;
    f32 angle, radius, size, lifetime;
    s32 life;
    s32 i = 0;
    struct Particle *particle;
    do {
        i--;
        angle = rand_angle();
        radius = rand_range(0.0f, 0.6f);
        size = rand_range(0.0f, 1.5f);
        lifetime = rand_range(1.0f, 5.0f);
        life = rand_int(100, 160);
        position.x = fast_cos(angle) * radius;
        position.y = fast_sin(angle) * radius;
        position.z = 0.0f;
        vec_add_ba(&position, &position, origin);
        particle = particle_spawn_gas_cloud(&position, 0x5005C162, 0x0005C162, size, lifetime, life);
        if (particle != 0) {
            particle->blend = rand_below(3) ? 0x48 : 0x44;
        }
    } while (i >= 0);
}
/* localdecomp:end func_L01_003900F8 */

/* localdecomp:start func_L01_00390240 */

extern void *moby_spawn(s32 class_id, s32 flags);
extern f32 rand_range(f32 low, f32 high);
extern s32 projectile_curve_acquire(void *moby, void *a1, f32 a2, f32 a3, f32 a4);
extern void moby_update_bounds(void *moby);

/*
 * Spawns the Infecto-Bomb's blob (class 0x188A) at position with velocity: scale 0.0165 where its
 * class's is 0.0588, opacity 0x28, a random spin.
 */
struct Moby *infecto_bomb_spawn(void *owner, vu0_q *position, vu0_q *velocity) {
    struct Moby *bomb = moby_spawn(0x188A, 0x80);

    if (bomb != 0) {
        WeaponStatsRow *vars;

        *(s8 *)&bomb->state = 0;
        *(u16 *)&bomb->draw_dist = 0xFF;
        bomb->update_dist = 0xFF;
        vars = *(WeaponStatsRow **)&bomb->pvar;
        *(vu0_q *)&bomb->position = *position;
        vars->velocity = *velocity;
        bomb->opacity = 0x28;
        bomb->scale = 0.0165f;
        /* 2 pi / 100 to 2 pi / 50 */
        vars->spin_x = rand_range(0.062831856f, 0.12566371f);
        vars->spin_y = rand_range(0.062831856f, 0.12566371f);
        vars->owner = owner;
        vars->unk_18 = 0;
        vars->curve = projectile_curve_acquire(bomb, 0, 1.0f, 1.0f, 1.0f);
        moby_update_bounds(bomb);
    }
    return bomb;
}
/* localdecomp:end func_L01_00390240 */

/* localdecomp:start func_L01_00390358 */
#include "vu0.h"
__asm__(".extern D_L01_001D7BE0, 4");
extern s32 challenge_current_index;
extern s32 level_current;
__asm__(".extern D_001D545C, 4");
extern s32 level_current_00390358;
__asm__(".extern D_001D545C_00390358, 16");
__asm__(".extern D_L01_001DAA34, 4");
extern f32 challenge_mode_bolt_scale_alt;
extern struct Hero hero;
extern u8 item_weapon_rows[];
extern u8 weapon_table_l01[];

extern u8 *ball_touched_mobys[];
extern u8 item_xp[0x100];
extern u8 player_bolts[0x80];
extern u8 story_flags[];
extern u8 moby_kill_counts[];
extern u8 kill_bolt_pct_table_flagged[] __attribute__((section(".sdata")));
extern u8 kill_bolt_pct_table[] __attribute__((section(".sdata")));
extern f32 challenge_mode_bolt_scale_by_level[];
__asm__(".extern D_L01_001D673C, 16");
extern s32 hero_ground_carry_check(void);
/* Update of the Infecto-Bomb's burst. On its first frame it damages the enemies within 5 units,
   probably marking them as infected, awards the weapon XP and starts the effects; after that it
   throws bubbles and gas (with rings at three timer values) until its timer runs out. */
void infecto_burst_update(struct Moby *obj) {
    extern void gravity_up(void *, void *);
    extern void vec_reflect(void *, void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void infecto_burst_start_fx(struct Moby *obj, f32 *dir1, f32 *dir2);
    extern s32 ball_damage(void *, s32, f32, void *, void *);
    extern struct DamageRecord *moby_damage_record(void *);
    extern s32 moby_is_class_500_to_540(void *);
    extern s32 challenge_kill_bolts(void);
    extern s32 moby_bolt_pct(u8 *, s32, s32);
    extern s32 challenge_mode_active(void);
    extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern void moby_set_state(void *, s32, s32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern s32 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
    extern void moby_set_colour(void *, s32, s32, s32);
    extern struct Particle *particle_spawn_bubble(void *, void *, f32, f32, s32);
    extern struct Particle *particle_spawn_gas_cloud(void *, u32, u32, f32, f32, s32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern s32 timer_tick(void *);
    extern void moby_remove(void *);
    InfectoBurstStartFxView a, c, b;
    struct InfectoBurstVars *vars = obj->pvar;
    s32 i;
    struct Particle *particle;
    switch (obj->state) {
    case 0: {
        s32 n;
        gravity_up(&obj->position, &a);
        vec_reflect(&c, vars, &a);
        vec_set_length(&c, &c, 0.040000002f);
        infecto_burst_start_fx(obj, (f32 *)&c, (f32 *)&a);
        n = ball_damage(&obj->position, 0, 5.0f, obj, 0);
        {
            s32 j;
            for (j = 0; j < n; j++) {
                struct Moby *t;
                struct DamageRecord *damage_record = moby_damage_record(ball_touched_mobys[j]);
                struct Hero *ratchet = &hero;
                u8 *item_rows = item_weapon_rows;
                struct ItemXpRecord *xp_table = item_xp;
                f32 k600 = 600.0f;
                s32 class_id;
                if (damage_record == 0) continue;
                if (ball_touched_mobys[j] == 0) continue;
                if (((struct Moby *)ball_touched_mobys[j])->pclass == 0) continue;
                if ((*(u8 **)&((struct Moby *)ball_touched_mobys[j])->pclass)[0x46] != 5) continue;
                if (ball_touched_mobys[j] == (u8 *)ratchet->body_moby) continue;
                class_id = ((struct Moby *)ball_touched_mobys[j])->oclass;
                if (class_id == 0x188A) continue;
                if (class_id == 0x1886) continue;
                if (moby_is_class_500_to_540(ball_touched_mobys[j]) != 0) continue;
                t = (struct Moby *)ball_touched_mobys[j];
                damage_record->infected = 1;
                {
                    f32 weapon_damage = ((WeaponTableRow *)(item_rows[0x37] * 0xF0 + weapon_table_l01))->gun;
                    damage_record->infection_timer = (s32)(weapon_damage / damage_record->health * k600);
                }
                if (damage_record->infection_ended != 0) continue;
                class_id = t->oclass;
                if (class_id == 0x19DF || class_id == 0x19F1 || class_id == 0x1BC5 || class_id == 0x1A18 || class_id == 0x1A1C ||
                    class_id == 0x1A1F || class_id == 0x1A13 || class_id == 0x1666 || class_id == 0x1AFD || class_id == 0x1A0A ||
                    class_id == 0x16CB || class_id == 0x1BD9) continue;
                if ((u32)challenge_current_index < 0x29) {
                    if (challenge_current_index == 9) continue;
                    xp_table->unk_DC += challenge_kill_bolts();
                } else {
                    s32 q, kill_index, r, kill_flags;
                    struct Moby *t2;
                    if (challenge_current_index == 9) continue;
                    { struct PlayerBolt *g = player_bolts; q = (g->unk_38 + 0x31) / 0x32; }
                    t2 = ball_touched_mobys[j];
                    kill_index = (((s32)(t2->uid << 16)) >> 17) + (level_current_00390358 << 10);
                    kill_flags = moby_kill_counts[kill_index];
                    if ((t2->uid & 1) ? ((kill_flags >> 4) & 8) : (kill_flags & 8)) {
                        s32 y = (s16)t2->uid;
                        r = moby_bolt_pct(kill_bolt_pct_table_flagged, t2->xp, y);
                    } else {
                        s32 y = (s16)t2->uid;
                        r = moby_bolt_pct(kill_bolt_pct_table, t2->xp, y);
                    }
                    r <<= ratchet->bolt_mult_exp;
                    if (challenge_mode_active() != 0) {
                        s32 level = level_current;
                        s32 t = (s32)((f32)r * ((level == 7 && story_flags[0x7B] != 0) ? challenge_mode_bolt_scale_alt : challenge_mode_bolt_scale_by_level[level]));
                        r = t;
                    }
                    xp_table->unk_DC += r + q;
                }
            }
        }
        ball_damage_pushed(obj, &obj->position, 0x8000000, 0, 1, 0, 2.5f, 1.0f, 1.0f);
        moby_set_state(obj, 1, -1);
        break;
    }
    case 1: {
        s32 k;
        s32 timer = vars->timer;
        if (timer == 0x39 || timer == 0x36 || timer == 0x32) {
            f32 r = rand_range(3.5f, 4.5f);
            u8 *q = fx_ring_spawn_level(&obj->position, 5, r, 1.05f);
            if (q != 0) moby_set_colour(q, 0x52, 0xD1, 5);
        }
        for (k = 0; k < 2; k++) {
            f32 speed;
            struct Hero *ratchet = &hero;
            gravity_up(&obj->position, &a);
            vec_set_length(&a, &a, -1.0f);
            vec_add_ba(&a, &obj->position, &a);
            *(vu0_q *)&b = 0;
            b.f[0] = rand_range(-1.1f, 1.1f);
            b.f[1] = rand_range(-1.1f, 1.1f);
            b.f[2] = rand_range(0.5f, 1.0f);
            c = b;
            vec_set_length(&c, &c, rand_range(0.004f, 0.012000001f));
            speed = rand_range(0.05f, 0.15f);
            particle = particle_spawn_bubble(&a, &c, speed * 210000.0f, ratchet->pos.z + 1.0f, (s32)0x8810D162);
            if (particle != 0) particle->blend = rand_below(3) ? 0x48 : 0x44;
        }
        if (level_custom_gravity == 0 && hero_ground_carry_check() == 0) {
            i = 0;
            do {
                f32 angle = rand_angle();
                f32 radius = rand_range(0.0f, 2.5f);
                f32 size = rand_range(0.0f, 1.5f);
                f32 life = rand_range(3.0f, 5.0f);
                s32 alpha = rand_int(100, 160);
                a.f[0] = fast_cos(angle) * radius;
                a.f[1] = fast_sin(angle) * radius;
                a.f[2] = 0.0f;
                vec_add_ba(&a, &a, &obj->position);
                particle = particle_spawn_gas_cloud(&a, 0x5005D152, 0x5D152, size, life, alpha);
                if (particle != 0) particle->blend = rand_below(3) ? 0x48 : 0x44;
                i--;
            } while (i >= 0);
        }
        if (timer_tick(&vars->timer) != 0) moby_remove(obj);
        break;
    }
    }
}
/* localdecomp:end func_L01_00390358 */

/* localdecomp:start func_L01_00390A40 */

/*
 * Spawns the Infecto-Bomb's burst (class 0x188B) where the bomb lands, turned by rotation (the
 * bomb passes the zero rotation).
 */
struct Moby *infecto_burst_spawn(vu0_q *position, vu0_q *rotation) {
    struct Moby *burst = moby_spawn(0x188B, 0x80);

    if (burst != 0) {
        InfectoBurstVars *vars;

        *(s8 *)&burst->state = 0;
        burst->update_dist = 0xFF;
        vars = *(InfectoBurstVars **)&burst->pvar;
        *(vu0_q *)&burst->position = *position;
        vars->rotation = *rotation;
        vars->duration = 0x19;
        vars->unk_14 = 0;
        vars->unk_18 = 0x3A;
    }
    return burst;
}
/* localdecomp:end func_L01_00390A40 */

/* localdecomp:start func_L01_00390AB8 */
extern struct CameraTransform camera_transform;
__asm__(".extern D_L01_001D673C, 16");
/* Starts the Infecto burst's effects: five projectiles thrown out around the up axis, a larger
   one toward the camera, a camera shake that weakens with distance, two sprays of particles and
   some gas clouds. */
void infecto_burst_start_fx(struct Moby *moby, f32 *drift, f32 *up) {
    extern void vec_scale(f32 *, f32 *, f32);
    extern f32 vec_length(void *);
    extern f32 vec3_dot(void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern s32 rand_int(s32, s32);
    extern f32 rand_angle(void);
    extern s32 rand_below(s32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_add(f32, f32);
    extern void *clamp_vector_length(void *, void *, f32);
    extern void *infector_blob_spawn(void *, void *, s32);
    extern u8 *infecto_small_blob_spawn(void *, void *, void *);
    extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern struct Particle *particle_spawn_gas_cloud(void *, u32, u32, f32, f32, s32);
    extern s32 hero_ground_carry_check(void);
    InfectoBurstStartFxView to_camera, along_up, shot_velocity, shot_position, particle_position, particle_velocity;
    struct InfectoBurstVars *vars = moby->pvar;
    f32 two = 2.0f;
    f32 camera_distance, yaw;
    s32 m, i, j, k;
    vec_scale(drift, drift, two);
    vec_sub_ab(&to_camera, &camera_transform, &moby->position);
    camera_distance = vec_length(&to_camera);
    moby->state = 0;
    /* five random shots, each flattened against up (remove its component, add a random
     * multiple of it) and sent out from the object */
    for (k = 0; k < 5; k++) {
        f32 dot, k, sc;
        *(vu0_q *)&shot_position = 0;
        shot_position.f[0] = rand_range(-1.0f, 1.0f);
        shot_position.f[1] = rand_range(-1.0f, 1.0f);
        shot_velocity = shot_position;
        dot = vec3_dot(&shot_velocity, up);
        vec_set_length(&along_up, up, dot);
        vec_sub_ab(&shot_velocity, &shot_velocity, &along_up);
        k = rand_range(1.0f, 2.0f);
        vec_set_length(&along_up, up, k);
        vec_add_ab(&shot_velocity, &shot_velocity, &along_up);
        sc = two * rand_range(3.5f, 5.0f);
        vec_set_length(&shot_velocity, &shot_velocity, sc * 0.020000001f);
        vec_add_ab(&shot_velocity, &shot_velocity, drift);
        shot_position = *(InfectoBurstStartFxView *)&moby->position;
        shot_position.f[2] = shot_position.f[2] + 0.5f;
        infector_blob_spawn(&shot_position, &shot_velocity, 0);
    }
    /* one big shot toward `camera_transform` */
    *(vu0_q *)&shot_position = 0;
    shot_position.f[0] = rand_range(-1.0f, 1.0f);
    shot_position.f[1] = rand_range(-1.0f, 1.0f);
    shot_position.f[2] = rand_range(-1.0f, 1.0f);
    to_camera.f[2] = to_camera.f[2] + camera_distance * 0.5f;
    shot_velocity = shot_position;
    vec_set_length(&shot_velocity, &shot_velocity, (camera_distance / 5.0f) * 0.020000001f);
    vec_set_length(&to_camera, &to_camera, (camera_distance + camera_distance) * 0.020000001f);
    vec_add_ab(&shot_velocity, &shot_velocity, &to_camera);
    clamp_vector_length(&shot_velocity, &shot_velocity, 0.20000001788139343f);
    shot_position = *(InfectoBurstStartFxView *)&moby->position;
    shot_position.f[2] = shot_position.f[2] + 0.5f;
    infecto_small_blob_spawn(moby, &shot_position, &shot_velocity);
    vars->unk_00 = 0;
    moby->class_byte = 0;
    camera_transform.shake = camera_distance < 20.0f ? 0.4f - camera_distance * 0.017500000074505806f : 0.050000011920928955f;
    camera_transform.timer_2C = 0;
    camera_transform.timer = 21;
    yaw = fast_atan2(camera_transform.pos - moby->position.x, camera_transform.y - moby->position.y);
    /* two sprays of 20 particles around the yaw (second with the third asset byte) */
    for (m = 0; m < 20; m++) {
        struct Particle *p;
        s32 kind = (s32)rand_range_signed(2.0f, 5.0f);
        f32 size, speed, ang, h, vz;
        particle_position.f[0] = moby->position.x + rand_range_signed(0.0f, 0.1f);
        particle_position.f[1] = moby->position.y + rand_range_signed(0.0f, 0.1f);
        particle_position.f[2] = moby->position.z + rand_range_signed(0.0f, 0.1f);
        size = rand_range(0.7f, 1.4f);
        speed = rand_range(7.0f, 10.0f);
        ang = angle_add(yaw, rand_range_signed(0.0f, 1.3962634f));
        speed = speed * 0.020000001f;
        particle_velocity.f[0] = fast_cos(ang) * speed;
        particle_velocity.f[1] = fast_sin(ang) * speed;
        particle_velocity.f[2] = 0.0f;
        h = rand_range(0.0f, 12.0f);
        vz = h * 0.020000001f;
        particle_velocity.f[2] = vz;
        p = particle_spawn_sprite(&particle_position, &particle_velocity, (rand_int(30, 50) * 5 + 2) / 6, 0x6C182, kind, 0x30, 0x30, size * 210000.0f,
                (size * 0.1f) * 210000.0f, 0.006400000303983688f, 0);
        if (p != 0) p->texture = *particle_type_textures[0x1A4 / 4];
    }
    for (j = 0; j < 20; j++) {
        struct Particle *p;
        s32 kind = (s32)rand_range_signed(2.0f, 5.0f);
        f32 size, speed, ang, h, vz;
        particle_position.f[0] = moby->position.x + rand_range_signed(0.0f, 0.1f);
        particle_position.f[1] = moby->position.y + rand_range_signed(0.0f, 0.1f);
        particle_position.f[2] = moby->position.z + rand_range_signed(0.0f, 0.1f);
        size = rand_range(0.7f, 1.4f);
        speed = rand_range(7.0f, 10.0f);
        ang = angle_add(yaw, rand_range_signed(0.0f, 1.3962634f));
        speed = speed * 0.020000001f;
        particle_velocity.f[0] = fast_cos(ang) * speed;
        particle_velocity.f[1] = fast_sin(ang) * speed;
        particle_velocity.f[2] = 0.0f;
        h = rand_range(0.0f, 12.0f);
        vz = h * 0.020000001f;
        particle_velocity.f[2] = vz;
        p = particle_spawn_sprite(&particle_position, &particle_velocity, (rand_int(30, 50) * 5 + 2) / 6, 0x6C182, kind, 0x30, 0x30, size * 210000.0f,
                (size * 0.05f) * 210000.0f, 0.006400000303983688f, 0);
        if (p != 0) p->texture = *particle_type_textures[0x88 / 4];
    }
    if (level_custom_gravity == 0 && hero_ground_carry_check() == 0) {
        for (i = 0; i < 5; i++) {
            struct Particle *p;
            f32 angle = rand_angle();
            f32 radius = rand_range(0.5f, 2.75f);
            f32 size = rand_range(0.0f, 1.5f);
            f32 life = rand_range(3.0f, 5.0f);
            s32 alpha = rand_int(100, 160);
            particle_position.f[0] = fast_cos(angle) * radius;
            particle_position.f[1] = fast_sin(angle) * radius;
            particle_position.f[2] = 0.0f;
            vec_add_ab(&particle_position, &particle_position, &moby->position);
            p = particle_spawn_gas_cloud(&particle_position, 0x5005D152, 0x5D152, size, life, alpha);
            if (p != 0) p->blend = rand_below(3) ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L01_00390AB8 */

LINKER_REMNANT("asm/levels", func_L01_003912D0);

/* localdecomp:start func_L01_003912E0 */
extern s32 weapon_upgrade_fx_moby;
__asm__(".extern D_L01_001DDFE8, 4");
typedef struct {
    /* 0x00 */ u8 pad0;
    /* 0x01 */ u8 kind;
    /* 0x02 */ u8 pad2[0xEE];
} Row;
extern u8 zero_vector[] __attribute__((section(".sdata")));
/* Update of the effect attached to the hero's held weapon (class 0x188D): for 100 frames it
   spawns swirling strands, glows and particles colored by the weapon row's type, then deletes
   itself once its glows have faded. */
void weapon_upgrade_fx_update(struct Moby *moby) {
    extern s32 timer_tick(void *);
    extern void moby_remove(void *);
    extern f32 fast_cos(f32);
    extern void moby_point_position(u8 *, s32, void *);
    extern void weapon_upgrade_fx_strand_spawn(struct Moby *);
    extern void weapon_upgrade_fx_sparks_spawn(struct Moby *);
    extern s32 rand_int(s32, s32);
    extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void light_remove(s32);
    extern void weapon_upgrade_fx_strands_update(struct Moby *);
    extern void weapon_upgrade_fx_glows_update(struct Moby *);
    extern void weapon_upgrade_fx_draw(u8 *);
    extern void draw_callback_add(void (*)(u8 *), struct Moby *);
    f32 position[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    struct Hero *ratchet = (struct Hero *)(&hero);
    struct WeaponUpgradeFxVars *vars = moby->pvar;
    vars->moby3 = *(u8 **)&ratchet->item_slots[0].moby;
    ratchet->unk_28C9 = 1;
    if (!vars->moby3) { ratchet->unk_28C9 = 0; return; }
    moby_point_position(vars->moby3, 0, &moby->position);
    switch (moby->state) {
    case 0:
        moby->state = 3;
        vars->timer = 100;
        vars->unk_14 = 0;
        break;
    case 3: {
        s32 colour, i;
        s32 weapon_type;
        s32 sixth;
        struct Particle *particle;
        if ((vars->timer & 7) == 0) weapon_upgrade_fx_strand_spawn(moby);
        timer_tick(&vars->timer);
        weapon_upgrade_fx_sparks_spawn(moby);
        *(vu0_q *)position = *(vu0_q *)&((struct Moby *)*(u8 **)&ratchet->item_slots[0].moby)->position;
        moby_point_position(*(u8 **)&ratchet->item_slots[0].moby, 0, point);
        weapon_type = ((Row *)(item_weapon_rows[ratchet->item_slots[0].item] * 0xF0 + weapon_table_l01))->kind;
        if (weapon_type == 1) colour = 0x0080FF20;
        else if (weapon_type == 2) colour = 0x00FF1010;
        else if (weapon_type == 3) colour = 0x00FF8020;
        else colour = 0x00601010;
        sixth = 6;
        i = 1;
        do {
            s32 life = (rand_int(10, 20) * 5 + 2) / sixth;
            /* BUG: the limits are the wrong way round, so this is always -1. */
            particle = particle_spawn_sprite(point, zero_vector, life, colour, rand_int(-1, -3), 0x30, 0, 31500.001953125f, 157500.0f, -0.0004000000189989805f, 0);
            if (particle) {
                s32 index = rand_int(0, 3);
                particle->texture = ((WeaponUpgradeFxUpdateParticleTypeTextures *)particle_type_textures)->table[index];
            }
            i--;
        } while (i >= 0);
        if (vars->timer < 34) moby->state = 4;
        break;
    }
    case 4:
        if (timer_tick(&vars->timer) && vars->timer2 == 0) {
            if (vars->moby) moby_remove(vars->moby);
            if (vars->moby2) moby_remove(vars->moby2);
            if (vars->slot != -1) light_remove(vars->slot);
            ratchet->unk_28C9 = 0;
            weapon_upgrade_fx_moby = 0;
            moby_remove(moby);
            return;
        }
        break;
    }
    fast_cos((1.0f - (f32)vars->timer / 100.0f) * 6.2831854820251465f - 3.1415927410125732f);
    weapon_upgrade_fx_strands_update(moby);
    weapon_upgrade_fx_glows_update(moby);
    draw_callback_add(weapon_upgrade_fx_draw, moby);
}
/* localdecomp:end func_L01_003912E0 */

/* localdecomp:start func_L01_00391610 */
__asm__(".extern D_L01_001DDFE8, 4");
extern struct WeaponUpgradeStrands weapon_upgrade_strands[];
extern struct WeaponUpgradeGlows weapon_upgrade_glows[];
/* Spawns the held-weapon effect moby (class 0x188D) if none is active, clears its strand and
   glow tables and starts its light. */
void weapon_upgrade_fx_spawn(void) {
    extern s32 light_add_floats(void *,f32,f32,f32,f32,f32);
    struct Moby *effect;
    struct WeaponUpgradeFxVars *vars;
    void *position;
    s32 i;
    if(weapon_upgrade_fx_moby==0) {
        effect=moby_spawn(0x188D,0x80);
        if(effect) {
            effect->update_dist=0xFF;
            *(u16 *)&effect->draw_dist=0xFF;
            vars=(struct WeaponUpgradeFxVars *)*(WeaponStatsRow **)&effect->pvar;
            *(s8 *)&effect->state=0;
            position=&*(vu0_q *)&effect->position;
            for(i=11;i>=0;i--)weapon_upgrade_strands[i].owner=0;
            for(i=127;i>=0;i--)weapon_upgrade_glows[i].owner=0;
            vars->slot=light_add_floats(position,0.0f,0.0f,0.0f,0.0f,0.0f);
            weapon_upgrade_fx_moby=(s32)effect;
        }
    }
}
/* localdecomp:end func_L01_00391610 */

/* localdecomp:start func_L01_003916E0 */

/* Forgets the active held-weapon effect, so a new one can be spawned. */
void weapon_upgrade_fx_reset(void) { weapon_upgrade_fx_moby = 0; }
/* localdecomp:end func_L01_003916E0 */
