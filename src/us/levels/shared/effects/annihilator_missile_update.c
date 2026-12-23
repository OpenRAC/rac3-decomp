#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00397E98 (src/levels/shared/L01_00396B78.c): 1/60 s frame times instead
 * of 1/50, the particle lifetime passed unscaled (PAL's (life * 5 + 2) / 6 is gone) and NTSC-U's own
 * ranges and sizes. The angle wraps are written as `for` loops: PAL's `while` form gives gcse two more
 * insns, a 793-bucket table instead of 791, and two spill slots (0x1cc/0x1d0) in the other order. */
#include "vu0.h"

typedef int s128_003985C0 __attribute__((mode(TI)));
typedef struct {
    u8 pad[112];
    f32 f112;
    u8 pad2[124];
} WeaponStatsRow;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;

#include "vu0.h"
typedef int u128_00396B78 __attribute__((mode(TI)));
typedef struct { s32 v[2]; } CometSparkKinds;
extern void fe_func_003A52A0(s32, s32, void *);
extern void fe_func_0038CE90(void *, void *, void *);
extern f32 fe_func_00382538(void);
extern f32 fe_func_0038DAB8(f32, f32);
extern s32 fe_func_00382498(s32, s32);
typedef struct {
    u8 pad0[0x10];
    Vec4 vector;
    u8 pad20[0x40 - 0x20];
    Vec4 vector40;
    u8 pad50[0x5C - 0x50];
    s32 timer;
    u8 pad60[0x6C - 0x60];
    s32 disabled;
} AgentCometTrailVars;
typedef struct {
    u8 pad0[0x10];
    Vec4 position;
    u8 state;
    u8 pad21[0x2C - 0x21];
    f32 scale;
    u8 pad30[0x68 - 0x30];
    AgentCometTrailVars *data;
} AgentComet;
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_00382538(void);
extern void fe_func_0038CE20(f32 *, f32 *, f32);
typedef struct { f32 x, y, z; } GlowOrigin;
typedef struct {
    f32 verts[4][4];
    u32 color[4];
    f32 uv[8];
    unsigned long f70;
    unsigned long tex;
    unsigned long reg80;
    unsigned long prim;
} GlowQuad;
extern f32 fe_func_0038D160(f32 a, f32 b);
extern f32 fe_func_0038CF38(void *, void *);
typedef struct { f32 x, y, z; } FacingGlowOrigin;
typedef struct {
    f32 verts[4][4];
    u32 color[4];
    f32 uv[8];
    unsigned long f70;
    unsigned long tex;
    unsigned long reg80;
    unsigned long prim;
} FacingGlowQuad;
extern f32 fe_func_0038D160(f32 a, f32 b);
#include "vu0.h"
typedef union { vu0_q q; f32 f[4]; } RibbonVector;
typedef struct {
    RibbonVector pos[4];
    u32 color[4];
    f32 uv[4][2];
    u8 tail[0x20];
} RibbonPoly;
extern vu0_v4 D_L01_001E2A40_00396A20;
typedef struct {
    f32 aim[3];         
    void *owner;        
    void *target;       
    u8 pad14[4];
    f32 speed;          
    u8 pad1C[4];
    f32 f20;            
    s16 timer;          
    u8 armed;           
    u8 frames;          
    f32 f28;            
    s32 trail;          
    vu0_v4 dir;         
    u8 pad40[0x10];
    s32 sound;          
} MissileSpawnVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;         
    u8 state;           
    u8 pad21[0xB];
    f32 scale;          
    u8 b30;             
    u8 b31;             
    s16 h32;            
    u16 flags;          
    u8 pad36[0x32];
    MissileSpawnVars *vars; 
    u8 pad6C[0x50];
    u8 bBC;             
    u8 padBD[3];
    vu0_v4 mat[3];      
} MissileSpawnMoby;
typedef struct {
    u8 pad0[0x16B0];
    s32 f16B0;          
    u8 pad16B4[0x25C0 - 0x16B4];
    MissileSpawnMoby *moby; 
    u8 pad25C4[0x2874 - 0x25C4];
    s16 f2874;          
} MissileSpawnHeroView;
typedef struct {
    u8 b0;
    u8 level;           
    u8 pad2[0x4A];
    f32 f4C;            
    u8 pad50[0xA0];
} MissileSpawnStats;
extern s32 level_custom_gravity_us;
extern u8 annihilator_missile_trails_us[];
extern u8 D_L01_001E01C0_00396A20[8];

/* localdecomp:start func_L01_00396A20 */
typedef struct {
    f32 target[3];
    s32 owner;
    u8 *moby;
    u8 pad14[4];
    f32 speed;
    u8 pad1C[8];
    s16 timer;
    u8 armed;
    u8 frames;
    u8 pad28[4];
    s32 trail;
    vu0_v4 dir;
    u8 pad40[0x10];
    s32 sound;
} MissileVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x47];
    MissileVars *vars;
    u8 pad6C[0x3E];
    s16 oclass;
    u8 padAC[0xC];
    s32 bB8;
    u8 kind;
    u8 padBD[3];
    vu0_v4 mat[3];
} MissileMoby;
typedef struct {
    vu0_v4 vel;
    MissileMoby *moby;
    u32 flags;
    u8 b18;
    u8 b19;
    u16 oclass;
    f32 f1C;
    s32 i20;
} MissileDamage;
typedef struct {
    u8 pad0[0x18];
    MissileMoby *object;
    s32 count;
    vu0_v4 hit;
    u8 pad30[0x10];
    vu0_v4 normal;
} MissileLineHit;
typedef struct {
    u8 b0;
    u8 level;
    u8 pad2[0x6A];
    f32 f6C;
    u8 pad70[0x80];
} MissileBlastStats;
extern MissileLineHit coll_result_us;
extern s32 level_custom_gravity_us;
extern MissileMoby *hero_moby[];
extern s32 hero_camera_mode_us[];
extern u8 annihilator_missile_trails_us[];
extern u8 item_weapon_rows_us[];
extern WeaponStatsRow weapon_table_l01_us_l01[];
extern MissileBlastStats weapon_table_l01_us[];
extern u8 camera_transform_us[];
typedef struct { f32 x, y, z, w; u8 pad[0x450]; } MissileCameraView;
extern MissileCameraView D_L01_001E2AC0_00396A20[];
extern s32 current_view_index_us;
extern u8 *particle_type_textures_us[];
extern vu0_v4 D_L01_001E2A40_00396A20;
extern u8 zero_vector_us_l01[8];
extern u8 D_L01_001E01C0_00396A20[8];
extern u8 hero_position_us[];
extern void fe_func_003C5180(void *, void *, s32);
extern void blob_shadow_add(void *, f32);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern f32 *fe_func_00382348_00397E98(void *);
extern void fe_func_0038CE20(f32 *, f32 *, f32);
extern f32 fe_func_0038CEA8(void *);
extern f32 fe_func_0038CE68(void *, void *);
extern f32 fe_func_0038D0C8(f32);
extern void fe_func_0038CE90(void *, void *, void *);
extern f32 fe_func_0038D0B0(f32);
extern f32 fe_func_0038D098(f32);
extern void fe_func_0038CF68_00397E98(void *, void *, f32);
extern void fe_func_003C4840(void *, void *, f32);
extern void fe_func_0038D850(void *, void *, void *);
extern f32 fe_func_0038CF00(void *, void *);
extern s32 fe_func_003D3CB0_00397E98(void *, void *, s32, void *, void *);
extern void projectile_curve_update(s32, void *, s32);
extern void annihilator_missile_tail_point(u8 *a0, u8 *a1);
extern void draw_callback_add(void *, void *);
extern void annihilator_missile_draw_callback(u8 *a0);
extern void annihilator_missile_trail_us();
extern void damage_queue(void *, void *);
extern s32 func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 fe_func_0038D160(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 fe_func_0038DAB8(f32, f32);
extern f32 fe_func_003824E0(f32, f32);
extern u8 *small_missile_spawn_us(void *, void *, u8, u8, u8, u8, u16, f32, f32, f32, f32, void *, s32, s32);
extern f32 fe_func_00382538(void);
extern void fe_func_00382760(void *, f32, f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern void debris_spawn_us(void *, void *, s32, s32, s32, u32, s32, s32, s32, s32, f32, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 fe_func_00382468(s32);
extern void fe_func_003A52A0(s32, s32, void *);
extern void fe_func_003C3D30(void *, s32, s32, f32);
extern void gravity_up(void *, void *);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
extern void fe_func_0038D000(void *, void *, void *);
extern u8 *bouncer_bomblet_spawn_us(u8 *, float *, s32, s32, s32);
extern void annihilator_missile_blast();
extern void RemoveMobyFromIndexList(void *, void *);
extern void projectile_curve_release(s32);
extern void fe_func_003C2880(void *);
extern s32 fe_func_0038CB00(void *);
extern f32 fe_func_0038CF38(void *, void *);

void annihilator_missile_update_us(MissileMoby *m) {
    MissileVars *vars;
    MissileMoby *target;
    vu0_v4 old;
    vu0_v4 up;
    vu0_v4 aim;
    vu0_v4 vel;
    vu0_v4 to_aim;
    vu0_v4 to_me;
    vu0_v4 axis;
    vu0_v4 side;
    vu0_v4 rot;
    MissileDamage hit;
    vu0_v4 v150;
    vu0_v4 v160;
    vu0_v4 mat[3];
    vu0_v4 at;
    vu0_v4 dir;
    MissileMoby *owner;
    s32 found;
    s32 level;
    vu0_v4 *trail;
    f32 *info;
    f32 len_aim, len_me, a, t;
    s32 i;
    s32 j, k;
    u8 *p;
    s32 n;
    f32 heading;

    vars = m->vars;
    target = vars->moby;
    *(vu0_q *)&old = *(vu0_q *)&m->pos;
    owner = 0;
    fe_func_003C5180(&m->pos, &up, 1);
    blob_shadow_add(m, 0.75f);
    if (hero_ground_carry_check() != 0) {
        vec_copy_unless_flag(&m->pos, &m->pos);
    }
    if (target != 0) {
        info = fe_func_00382348_00397E98(target);
        if (target->state == 0xFE) {
            goto lost;
        } else if (target->state == 0xFD) {
            goto lost;
        } else if (info != 0 && info[0] <= 0.0f) {
        lost:
            vars->moby = 0;
            target = 0;
        } else {
            *(vu0_q *)&aim = *(vu0_q *)&target->pos;
            if (info != 0) {
                fe_func_0038CE20((f32 *)&vel, (f32 *)&target->mat[2], info[4]);
                vec_add_ab(&aim, &aim, &vel);
            }
        }
    }
    found = 0;
    if (target != 0 && vars->timer < 0x127 && (s8)target->state >= 0 && vars->armed != 0) {
        vel.x = vars->target[0];
        vel.y = vars->target[1];
        vel.z = vars->target[2];
        vel.w = 0.0f;
        vec_sub_ba(&to_aim, &aim, &vel);
        len_aim = fe_func_0038CEA8(&to_aim);
        vec_sub_ba(&to_me, &m->pos, &aim);
        len_me = fe_func_0038CEA8(&to_me);
        if (len_me != 0.0f && len_aim != 0.0f) {
            a = 1.5707964f - fe_func_0038D0C8(fe_func_0038CE68(&to_me, &to_aim) / (len_me * len_aim));
            fe_func_0038CE90(&axis, &to_aim, &to_me);
            fe_func_0038CE90(&side, &to_aim, &axis);
            if (fe_func_0038CE68(&to_me, &side) < 0.0f) {
                a = -a;
            }
            t = a;
            a = len_aim / vars->speed;
            a *= fe_func_0038D0B0(t);
            if (100.0f < fabs_asm(a)) {
                a = 0.0f;
            }
            for (; 1.0f < a; a -= 1.0f) {
            }
            for (; a < -1.0f; a += 1.0f) {
            }
            a = fe_func_0038D0C8(a);
            fe_func_0038CE20((f32 *)&to_me, (f32 *)&to_me, -1.0f);
            fe_func_0038CF68_00397E98(&to_me, &to_me, 1.0f);
            if (1e-05f < fabs_asm(a)) {
                fe_func_0038CF68_00397E98(&rot, &axis, 1.0f);
                fe_func_003C4840(&rot, &rot, a);
                fe_func_0038D850(&m->mat[0], &to_me, &rot);
                fe_func_0038CE90(&m->mat[1], &m->mat[0], &up);
                fe_func_0038CF68_00397E98(&m->mat[1], &m->mat[1], 1.0f);
                fe_func_0038CE90(&m->mat[2], &m->mat[1], &m->mat[0]);
                *(vu0_q *)&vars->dir = *(vu0_q *)&m->mat[0];
            }
            if (fe_func_0038CF00(&aim, &m->pos) <= vars->speed
                && fe_func_003D3CB0_00397E98(&m->pos, &aim, 0x12, hero_moby[0], 0) == 0) {
                *(vu0_q *)&coll_result_us.hit = *(vu0_q *)&aim;
                coll_result_us.count = -1;
                found = 1;
                coll_result_us.object = target;
            }
        }
    } else if (level_custom_gravity_us == 0 || hero_camera_mode_us[0] <= 0) {
        projectile_curve_update(vars->sound, &vars->dir, 0);
        *(vu0_q *)&m->mat[0] = *(vu0_q *)&vars->dir;
        fe_func_0038CE90(&m->mat[1], &m->mat[0], &up);
        fe_func_0038CF68_00397E98(&m->mat[1], &m->mat[1], 1.0f);
        fe_func_0038CE90(&m->mat[2], &m->mat[1], &m->mat[0]);
    }
    if (target != 0) {
        vars->target[0] = aim.x;
        vars->target[1] = aim.y;
        vars->target[2] = aim.z;
    }
    m->mat[0].w = m->mat[1].w = m->mat[2].w = 0.0f;
    fe_func_0038CE20((f32 *)&vel, (f32 *)&m->mat[0], vars->speed);
    vec_add_ab(&m->pos, &m->pos, &vel);
    if (target != 0 && target->oclass == 0xCEA) {
        vec_sub_ba(&to_aim, &aim, &m->pos);
        if (fe_func_0038CE68(&to_aim, &m->mat[0]) < 0.0f) {
            vars->moby = 0;
            target = 0;
            found = 0;
        }
    }
    if (m->pos.x < 2.0f || 1021.0f < m->pos.x
        || m->pos.y < 2.0f || 1021.0f < m->pos.y
        || m->pos.z < 2.0f || 1021.0f < m->pos.z
        || m->kind == 3) {
        goto kill;
    }
    annihilator_missile_tail_point((u8 *)m, (u8 *)&to_aim);
    trail = (vu0_v4 *)(annihilator_missile_trails_us + vars->trail * 64);
    {
        s32 j;
        for (j = 3; j > 0; j--) {
            *(vu0_q *)&trail[j] = *(vu0_q *)&trail[j - 1];
        }
    }
    *(vu0_q *)&trail[0] = *(vu0_q *)&to_aim;
    if (++vars->frames > 3) {
        draw_callback_add(annihilator_missile_draw_callback, m);
    }
    annihilator_missile_trail_us(m, &old);
    *(vu0_q *)&to_me = *(vu0_q *)&m->pos;
    fe_func_0038CE20((f32 *)&axis, (f32 *)&up, -0.25f);
    vec_add_ab(&axis, &m->pos, &axis);
    if (fe_func_003D3CB0_00397E98(&to_me, &axis, 2, 0, 0) != 0) {
        fe_func_0038CE20((f32 *)&to_me, (f32 *)&up, 0.25f);
        vec_add_ab(&m->pos, &coll_result_us.hit, &to_me);
    }
    hit.flags = 0x1130000;
    *(vu0_q *)&hit.vel = *(vu0_q *)&vel;
    hit.moby = m;
    hit.f1C = (weapon_table_l01_us + item_weapon_rows_us[0x3F])->f6C;
    hit.i20 = 1;
    fe_func_0038CF68_00397E98(&hit.vel, &hit.vel, 1.5f);
    hit.vel.w = 5627.925f;
    hit.b18 = 3;
    hit.b19 = 1;
    hit.oclass = m->oclass;
    level = (weapon_table_l01_us + item_weapon_rows_us[0x3F])->level;
    if (found == 0) {
        if (fe_func_003D3CB0_00397E98(&old, &m->pos, 0, hero_moby[0], &hit) == 0) {
            goto no_hit;
        }
    } else if (target != 0) {
        damage_queue(target, &hit);
    }
    if (coll_result_us.object != 0) {
        if (coll_result_us.object != hero_moby[0] && coll_result_us.object != (MissileMoby *)vars->owner) {
            owner = m;
            m->kind = 2;
            *(vu0_q *)&m->pos = *(vu0_q *)&coll_result_us.hit;
        }
    } else if (coll_result_us.count > 0) {
        m->kind = 1;
        *(vu0_q *)&m->pos = *(vu0_q *)&coll_result_us.hit;
    }
    if (level >= 4) {
        fe_func_0038CF68_00397E98(&rot, &coll_result_us.normal, 1.0f);
        vec_add_ab(&side, &coll_result_us.hit, &rot);
        func_L01_0032FE90(&side, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1.5f, 0.0f, 0.0f, 2.0f,
                          level_custom_gravity_us == 0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                          0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        heading = fe_func_0038D160((D_L01_001E2AC0_00396A20 + current_view_index_us)->x - m->pos.x,
                                (D_L01_001E2AC0_00396A20 + current_view_index_us)->y - m->pos.y);
        for (j = 6; j >= 0; j--) {
            f32 a, r, s, u;
            MissileBlastStats *w;
            a = fe_func_0038DAB8(heading, rand_range_signed(0.0f, 1.3962634f));
            v150.x = fe_func_0038D098(a) * fe_func_003824E0(0.1f, 0.2f);
            v150.y = fe_func_0038D0B0(a) * fe_func_003824E0(0.1f, 0.2f);
            v150.z = 0.0f;
            v150.z = fe_func_003824E0(-0.5f, 8.0f) * 0.016666668f;
            side.x += fe_func_003824E0(-0.4f, 0.4f);
            side.y += fe_func_003824E0(-0.4f, 0.4f);
            side.z += fe_func_003824E0(-0.4f, 0.4f);
            r = fe_func_003824E0(1.0f, 3.0f);
            s = fe_func_003824E0(15.0f, 20.0f);
            u = fe_func_003824E0(0.7f, 0.9f);
            w = weapon_table_l01_us + item_weapon_rows_us[0x3F];
            small_missile_spawn_us(&side, &v150, 0x32, 0x64, 1, 0, 0x12C, r, s, u, w->f6C * 0.2f, m, 1, 0);
        }
        for (j = 0; j < 2; j++) {
            f32 r, s;
            r = fe_func_003824E0(0.08726646f, 0.5235988f);
            s = fe_func_00382538();
            fe_func_00382760(&v150, fe_func_003824E0(8.0f, 15.0f) * 0.016666668f, s, r);
            debris_spawn_us(&m->pos, &v150, fe_func_00382498(0x64, 0x82), 2, 1, 0x80404040, 0, 1, 0x32, 0x78, 2.5f, 14.6f);
        }
        for (k = 14; k >= 0; k--) {
            f32 a, u, z;
            s32 n;
            n = (s32)rand_range_signed(2.0f, 6.0f);
            v150.x = m->pos.x + fe_func_003824E0(-0.2f, 0.2f);
            v150.y = m->pos.y + fe_func_003824E0(-0.2f, 0.2f);
            v150.z = m->pos.z + fe_func_003824E0(-0.2f, 0.2f);
            z = fe_func_003824E0(0.175f, 0.35f);
            u = fe_func_003824E0(7.0f, 10.0f);
            a = fe_func_0038DAB8(heading, rand_range_signed(0.0f, 1.3962634f));
            u *= 0.016666668f;
            v160.x = fe_func_0038D098(a) * u;
            v160.y = fe_func_0038D0B0(a) * u;
            v160.z = 0.0f;
            v160.z = fe_func_003824E0(0.0f, 12.0f) * 0.016666668f;
            p = particle_spawn_sprite(&v150, &v160, fe_func_00382498(0x5A, 0x96), 0x273538, n, 0x7F, 0x7F, z * 210000.0f, z * 210000.0f, 0.0040555559f, 1);
            if (p != 0) {
                p[2] = particle_type_textures_us[97][fe_func_00382468(3) + 10];
                p[3] = 0x44;
            }
        }
    }
no_hit:
    if (m->kind != 0) {
        if ((weapon_table_l01_us + item_weapon_rows_us[0x3F])->level >= 4) {
            fe_func_003A52A0(1, 0, m);
        } else {
            fe_func_003A52A0(0, 0, m);
        }
        fe_func_003C5180(&m->pos, &v150, 1);
        n = 1;
        if (coll_result_us.object != 0 && coll_result_us.count <= 0) {
            vec_sub_ab(&v160, &D_L01_001E2A40_00396A20, &m->pos);
            fe_func_0038CF68_00397E98(&v160, &v160, 1.0f);
        } else {
            fe_func_0038CF68_00397E98(&v160, &coll_result_us.normal, 1.0f);
            if (0.1f <= fabs_asm(fe_func_0038CE68(&v160, &v150))) {
                n = 0;
            }
        }
        if (n != 0) {
            fe_func_003C3D30(&m->pos, 0, 0, 0.5f);
        }
        gravity_up(&m->pos, &mat[2]);
        side.y = side.x = mat[2].z;
        side.z = -(mat[2].x + mat[2].y);
        fe_func_0038CF68_00397E98(&mat[0], &side, 1.0f);
        fe_func_0038CE90(&mat[1], &mat[0], &mat[2]);
        mat[0].w = mat[1].w = mat[2].w = 0.0f;
        if (level == 0) {
            func_L01_0032FE90(&m->pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.6f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        } else if (level == 1) {
            func_L01_0032FE90(&m->pos, 1, 0x19, 0x14, 0x14, 0x14, 0x23, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            vec_sub_ba(&rot, &camera_transform_us, &m->pos);
            fe_func_0038CF68_00397E98(&rot, &rot, 0.5f);
            vec_add_ab(&at, &m->pos, &rot);
            particle_spawn_sparkle(&at, 0x1C, 10.5f, 0.1f, 0xBFFF4020, 2, 1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 7.5f, 0.1f, 0xBFFF8040, 2, -1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 5.25f, 0.1f, 0xC0FF8080, 2, 1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 3.75f, 0.1f, 0xB0FF8080, 2, -1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_burst(&at, 0x28, 3.6f, 1.4f, 0x46787878, 2, 2, zero_vector_us_l01, 0, 2, 6, 1);
            particle_spawn_burst(&at, 0x28, 6.8f, 1.4f, 0x46787878, 2, -1, zero_vector_us_l01, 1, 2, 6, 1);
            particle_spawn_burst(&at, 0x28, 8.0f, 3.0f, 0x2D787878, 2, 1, zero_vector_us_l01, 1, 2, 6, 1);
            for (i = 0; i < 4; i++) {
                f32 r, s;
                u8 *q;
                r = fe_func_00382538();
                s = fe_func_003824E0(0.87266463f, 1.5707964f);
                fe_func_00382760(&dir, fe_func_003824E0(4.0f, 9.0f) * 0.016666668f, r, s);
                dir.w = 0.0f;
                fe_func_0038D000(&dir, &dir, mat);
                q = bouncer_bomblet_spawn_us((u8 *)&m->pos, (f32 *)&dir, i, 0, 1);
                if (q != 0) {
                    *(s32 *)(q + 0xB8) = m->bB8;
                }
            }
        } else if (level == 2) {
            func_L01_0032FE90(&m->pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            vec_sub_ba(&rot, &camera_transform_us, &m->pos);
            fe_func_0038CF68_00397E98(&rot, &rot, 0.5f);
            vec_add_ab(&at, &m->pos, &rot);
            particle_spawn_sparkle(&at, 0x1C, 10.5f, 0.1f, 0xBFFF4020, 2, 1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 7.5f, 0.1f, 0xBFFF8040, 2, -1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 5.25f, 0.1f, 0xC0FF8080, 2, 1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 3.75f, 0.1f, 0xB0FF8080, 2, -1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_burst(&at, 0x28, 3.6f, 1.4f, 0x46787878, 2, 2, zero_vector_us_l01, 0, 2, 6, 1);
            particle_spawn_burst(&at, 0x28, 6.8f, 1.4f, 0x46787878, 2, -1, zero_vector_us_l01, 1, 2, 6, 1);
            particle_spawn_burst(&at, 0x28, 8.0f, 3.0f, 0x2D787878, 2, 1, zero_vector_us_l01, 1, 2, 6, 1);
            for (i = 0; i < 6; i++) {
                f32 r, s;
                u8 *q;
                r = fe_func_00382538();
                s = fe_func_003824E0(0.87266463f, 1.5707964f);
                fe_func_00382760(&dir, fe_func_003824E0(4.0f, 9.0f) * 0.016666668f, r, s);
                dir.w = 0.0f;
                fe_func_0038D000(&dir, &dir, mat);
                q = bouncer_bomblet_spawn_us((u8 *)&m->pos, (f32 *)&dir, i, 0, 1);
                if (q != 0) {
                    *(s32 *)(q + 0xB8) = m->bB8;
                }
            }
        } else if (level == 3) {
            func_L01_0032FE90(&m->pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            vec_sub_ba(&rot, &camera_transform_us, &m->pos);
            fe_func_0038CF68_00397E98(&rot, &rot, 0.5f);
            vec_add_ab(&at, &m->pos, &rot);
            particle_spawn_sparkle(&at, 0x1C, 10.5f, 0.1f, 0xBFFF4020, 2, 1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 7.5f, 0.1f, 0xBFFF8040, 2, -1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 5.25f, 0.1f, 0xC0FF8080, 2, 1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_sparkle(&at, 0x1C, 3.75f, 0.1f, 0xB0FF8080, 2, -1, zero_vector_us_l01, 0.0f, 1);
            particle_spawn_burst(&at, 0x28, 3.6f, 1.4f, 0x46787878, 2, 2, zero_vector_us_l01, 0, 2, 6, 1);
            particle_spawn_burst(&at, 0x28, 6.8f, 1.4f, 0x46787878, 2, -1, zero_vector_us_l01, 1, 2, 6, 1);
            particle_spawn_burst(&at, 0x28, 8.0f, 3.0f, 0x2D787878, 2, 1, zero_vector_us_l01, 1, 2, 6, 1);
            for (i = 0; i < 6; i++) {
                f32 r, s;
                u8 *q;
                r = fe_func_00382538();
                s = fe_func_003824E0(0.6981317f, 1.3089969f);
                fe_func_00382760(&dir, fe_func_003824E0(4.0f, 12.0f) * 0.016666668f, r, s);
                dir.w = 0.0f;
                fe_func_0038D000(&dir, &dir, mat);
                q = bouncer_bomblet_spawn_us((u8 *)&m->pos, (f32 *)&dir, i, 1, 1);
                if (q != 0) {
                    *(s32 *)(q + 0xB8) = m->bB8;
                }
            }
        }
            annihilator_missile_blast(m, &v150, owner);
kill:
            RemoveMobyFromIndexList(m, D_L01_001E01C0_00396A20);
            projectile_curve_release(vars->sound);
            fe_func_003C2880(m);
    } else if (fe_func_0038CB00(&vars->timer) != 0 || 75.0f < fe_func_0038CF38(&m->pos, hero_position_us)) {
        RemoveMobyFromIndexList(m, D_L01_001E01C0_00396A20);
        projectile_curve_release(vars->sound);
        fe_func_003C2880(m);
    }
}
/* localdecomp:end func_L01_00396A20 */
