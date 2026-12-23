#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "vu0.h"
/* localdecomp:start func_L01_003225F8 */
typedef int T128_003225F8 __attribute__((mode(TI)));
typedef struct {
    f32 v[4][4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long zero, texture, clamp, prim;
} ArcStripQuad;
typedef struct {
    f32 fwd[4];
    f32 up[4];
    f32 side[4];
    f32 org[4];
} ArcStripBasis;
typedef struct {
    u8 pad0[0x2E0];
    f32 vel[4];
    u8 pad2F0[0x25C0 - 0x2F0];
    u8 *x25C0;
} HydraArcHeroView;
typedef struct {
    u8 pad0;
    u8 level;
    u8 pad2[0x6C - 2];
    f32 damage;
    u8 pad70[0xF0 - 0x70];
} HydraArcWeaponRow;
extern HydraArcHeroView hero;
extern HydraArcWeaponRow weapon_table_l01[];
extern vu0_v4 camera_position;
extern s32 hydra_arc_texture, D_L01_001DC954;
extern f32 hydra_arc_width_taper;
extern u8 item_weapon_rows[];
extern u8 coll_hit_point_l01[];
extern u8 *particle_sprite_textures[];
__asm__(".extern D_L01_001DC950, 4");
__asm__(".extern D_L01_001DC954, 4");
__asm__(".extern D_L01_001DC95C, 4");
static __inline__ void basis_003225F8(ArcStripBasis *m, f32 *from, f32 *to) {
    extern void vec_set_length(f32 *, f32 *, f32);
    extern void vec3_cross(float *, float *, float *);
    f32 one = 1.0f;
    vec_sub_ab(m->fwd, to, from);
    vec_set_length(m->fwd, m->fwd, one);
    vec_sub_ab(m->up, &camera_position, from);
    vec3_cross(m->side, m->up, m->fwd);
    vec_set_length(m->side, m->side, one);
    vec3_cross(m->up, m->fwd, m->side);
}
/* Draws an arc strip through count points: a core quad and a wider glow per segment, facing the
   camera and tapering. Unless skip_collision is set, it stops where a segment hits something,
   throwing sparks there (spark_on_hit) or smoke and embers, and can damage from weapon level 4. */
void hydra_arc_strip_draw(void *points, s32 count, s32 blend_alpha, u32 core_color, f32 width, f32 glow_width_scale, u32 glow_color, s32 z, void *owner, s32 spark_on_hit, s32 skip_collision) {
    extern void vec_set_length(f32 *, f32 *, f32);
    extern void vec3_cross(float *, float *, float *);
    extern unsigned long fx_tex0(s32);
    extern void arc_quad_init(u8 *);
    extern void vec_scale(void *, void *, f32);
    extern void vec4_transform(void *, void *, void *);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern s32 coll_line(void *, void *, s32, u8 *, s32);
    extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
    extern void fx_quad_draw(void *, s32, s32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_add(f32, f32);
    extern void dir_from_angles(f32 *, f32, f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern u8 *particle_spawn_ember(f32 *, f32 *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern s32 ball_damage_pushed(void *, f32 *, s32, s32, s32, s32, f32, f32, f32);
    f32 (*p)[4] = (f32 (*)[4])points;
    ArcStripBasis basis;
    ArcStripQuad core, glow;
    f32 core_edge[4] __attribute__((aligned(16)));
    f32 glow_edge[4] __attribute__((aligned(16)));
    f32 tmp[4] __attribute__((aligned(16)));
    f32 vel[4] __attribute__((aligned(16)));
    f32 at[4] __attribute__((aligned(16)));
    s32 i, life;
    f32 u0, u1, ang, size, elev, spd, head;
    u8 *weapon;
    u8 *smoke;
    u8 *ember;
    u8 *smoke_vars;
    s32 flags = 0x44;
    f32 spread;
    core.texture = fx_tex0(hydra_arc_texture);
    core.zero = 0;
    core.clamp = 0xFF9000000260;
    core.col[0] = core.col[1] = core.col[2] = core.col[3] = core_color;
    core.prim = ((unsigned long)blend_alpha << 32) | 0x68;
    arc_quad_init((u8 *)&core);
    core.uv[0][0] = 0; core.uv[0][1] = 0;
    core.uv[1][0] = 0; core.uv[1][1] = 1.0f;
    core.uv[2][0] = 1.0f; core.uv[2][1] = 0;
    core.uv[3][0] = 1.0f; core.uv[3][1] = 1.0f;
    glow.texture = fx_tex0(hydra_arc_texture);
    glow.zero = 0;
    glow.clamp = 0xFF9000000260;
    glow.col[0] = glow.col[1] = glow.col[2] = glow.col[3] = glow_color;
    glow.prim = ((unsigned long)(blend_alpha / 3) << 32) | 0x68;
    arc_quad_init((u8 *)&glow);
    glow.uv[0][0] = 0; glow.uv[0][1] = 0;
    glow.uv[1][0] = 0; glow.uv[1][1] = 1.0f;
    glow.uv[2][0] = 0.33f; glow.uv[2][1] = 0;
    glow.uv[3][0] = 0.33f; glow.uv[3][1] = 1.0f;
    *(T128_003225F8 *)core_edge = 0;
    *(T128_003225F8 *)glow_edge = 0;
    core_edge[3] = 1.0f; glow_edge[3] = 1.0f; core_edge[2] = width; glow_edge[2] = width * glow_width_scale;
    basis_003225F8(&basis, p[0], p[1]);
    *(T128_003225F8 *)basis.org = *(T128_003225F8 *)p[0];
    *(T128_003225F8 *)core.v[0] = *(T128_003225F8 *)core_edge;
    vec_scale(core.v[1], core.v[0], -1.0f);
    vec4_transform(core.v[0], core.v[0], &basis);
    vec4_transform(core.v[1], core.v[1], &basis);
    *(T128_003225F8 *)glow.v[0] = *(T128_003225F8 *)glow_edge;
    vec_scale(glow.v[1], glow.v[0], -1.0f);
    vec4_transform(glow.v[0], glow.v[0], &basis);
    vec4_transform(glow.v[1], glow.v[1], &basis);
    for (i = 1; i < count; i++) {
        core_edge[2] *= hydra_arc_width_taper;
        *(T128_003225F8 *)core.v[2] = *(T128_003225F8 *)core_edge;
        vec_scale(core.v[3], core.v[2], -1.0f);
        glow_edge[2] *= hydra_arc_width_taper;
        *(T128_003225F8 *)glow.v[2] = *(T128_003225F8 *)glow_edge;
        vec_scale(glow.v[3], glow.v[2], -1.0f);
        basis_003225F8(&basis, p[i], p[i + 1]);
        *(T128_003225F8 *)basis.org = *(T128_003225F8 *)p[i];
        vec4_transform(core.v[2], core.v[2], &basis);
        vec4_transform(core.v[3], core.v[3], &basis);
        vec4_transform(glow.v[2], glow.v[2], &basis);
        vec4_transform(glow.v[3], glow.v[3], &basis);
        if (i == count - 2) vec3_lerp(tmp, core.v[2], core.v[3], 0.5f);
        if (i > 0 && skip_collision == 0 && coll_line(p[i - 1], p[i], 2, hero.x25C0, 0)) {
            u32 ca, cb, cc;
            if (spark_on_hit != 0) {
                ca = 0x3FFF1010; cb = 0x5F505050; cc = 0x20FF1010;
                if (weapon_table_l01[item_weapon_rows[0x47]].level >= 4) {
                    ca = 0x3F202020; cb = 0x5F50507F; cc = 0x20404040;
                }
                fx_billboard(coll_hit_point_l01, 0x39, ca, 1, rand_range(0.125f, 0.25f) * 1.5f, 0.2f, rand_angle());
                fx_billboard(coll_hit_point_l01, 0x39, cb, 1, rand_range(0.0625f, 0.125f) * 1.5f, 0.2f, rand_angle());
                fx_billboard(coll_hit_point_l01, 0x0B, cc, 1, rand_range(0.15f, 0.35f) * 1.5f, 0.2f, 0.0f);
                weapon = (u8 *)&weapon_table_l01[item_weapon_rows[0x47]];
                if (weapon[1] >= 4)
                    ball_damage_pushed(owner, (f32 *)coll_hit_point_l01, 0x08000000, 0, 1, 0, 1.0f, *(f32 *)(weapon + 0x6C), 0.0f);
                return;
            }
            weapon = (u8 *)(weapon_table_l01 + item_weapon_rows[0x47]);
            if (weapon[1] >= 4)
                ball_damage_pushed(owner, p[i - 1], 0x410000, 0, 1, 0, 2.0f, *(f32 *)(weapon + 0x6C), 0.0f);
            vec_sub_ba(tmp, &camera_position, p[i]);
            ang = fast_atan2(tmp[0], tmp[1]);
            spd = rand_range(0.2f, 3.0f);
            vec_scale(vel, hero.vel, -(spd * 0.020000001f));
            life = rand_range_signed(1.0f, 2.0f);
            size = rand_range(0.3f, 0.75f) * 210000.0f;
            at[0] = p[i - 1][0] + rand_range_signed(0.0f, 0.2f);
            at[1] = p[i - 1][1] + rand_range_signed(0.0f, 0.2f);
            at[2] = p[i - 1][2] + rand_range_signed(0.0f, 0.2f);
            smoke = particle_spawn_smoke(at, 0.0f, 1.0f, 1.01f, size, life, vel, 0x7F202020, 0);
            if (smoke) {
                *(s16 *)(smoke + 0xA) = 75;
                smoke_vars = smoke + 0x20;
                smoke[3] = flags;
                smoke[9] = flags;
                *(f32 *)(smoke_vars + 0x1C) = 4.0f;
                *(s32 *)(smoke_vars + 4) = 3;
                smoke_vars[0xA] = 0x30;
                smoke_vars[0xB] = smoke[0xA];
            }
            spread = 0.1f;
            spd = rand_range(1.0f, 2.0f);
            elev = rand_range(0.0f, 1.3962634f);
            head = rand_range_signed(0.0f, 1.3962634f);
            head = angle_add(ang, head);
            dir_from_angles(vel, spd * 0.020000001f, head, elev);
            at[0] = p[i - 1][0] + rand_range_signed(0.0f, spread);
            at[1] = p[i - 1][1] + rand_range_signed(0.0f, spread);
            at[2] = p[i - 1][2] + rand_range_signed(0.0f, spread);
            ember = particle_spawn_ember(at, vel, 0x19, 0x7F, 0x7F804020, life,
                                   rand_range(0.25f, 0.7f) * 210000.0f, 500.0f, 1.0f, 0.0f, 0.0f);
            if (ember) ember[2] = particle_sprite_textures[0][6];
            return;
        }
        core.texture = fx_tex0(D_L01_001DC954);
        core.prim = 0x68;
        core.prim |= (unsigned long)blend_alpha << 32;
        core.texture = fx_tex0(0x2B);
        fx_quad_draw(&core, 0, 0);
        fx_quad_draw(&glow, 0, 0);
        u0 = (f32)i * 0.33f;
        u1 = u0 + 0.33f;
        if (u0 >= 1.0f) {
            u0 -= 1.0f;
            u1 -= 1.0f;
        }
        glow.uv[0][0] = u0;
        glow.uv[1][0] = u0;
        glow.uv[2][0] = u1;
        glow.uv[3][0] = u1;
        *(T128_003225F8 *)core.v[0] = *(T128_003225F8 *)core.v[2];
        *(T128_003225F8 *)core.v[1] = *(T128_003225F8 *)core.v[3];
        *(T128_003225F8 *)glow.v[0] = *(T128_003225F8 *)glow.v[2];
        *(T128_003225F8 *)glow.v[1] = *(T128_003225F8 *)glow.v[3];
    }
}
/* localdecomp:end func_L01_003225F8 */
