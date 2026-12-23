#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003854F8 (src/levels/shared/L01_0037EFC8.c): 5 -> 6 and 12 -> 15 frames, 0.00584 -> 0.00405556, frame count not scaled by 5/6 */
typedef struct {
    u8 pad0[8];
    s32 w8;
} GsBufferAddresses;
typedef struct {
    u8 pad0[0x150];
    s16 h150;
    s16 h152;
} ScreenSizeRecord;

#include "vu0.h"
#include "structs/weapon.h"
typedef int Q_0037EFC8 __attribute__((mode(TI)));
typedef vu0_v4 V_0037EFC8;
typedef struct {
    V_0037EFC8 pos;
    struct { u8 pad[0x20]; u8 state; } *target;
    f32 max;
    f32 left;
    s16 h1C;
    s16 h1E;
    u8 pad_20[0x44 - 0x20];
    s32 timer;
    f32 yaw;
    f32 pitch;
    u8 f50[4];
    f32 spin;
} Vars_0037EFC8;
typedef struct {
    u8 pad_0[0x10];
    V_0037EFC8 pos;
    u8 state;
    u8 pad_21[0x68 - 0x21];
    Vars_0037EFC8 *vars;
    u8 pad_6C[0x7C - 0x6C];
    s16 h7C;
    u8 pad_7E[0xC0 - 0x7E];
    V_0037EFC8 vC0;
    V_0037EFC8 dir;
} QwackMoby;
typedef struct {
    u8 pad_0[0x6C0];
    V_0037EFC8 v6C0;
    u8 pad_6D0[0x1210 - 0x6D0];
    u32 buttons;
    u8 pad_1214[0x1224 - 0x1214];
    s32 w1224;
    u8 pad_1228[0x16B0 - 0x1228];
    s32 mode;
    u8 pad_16B4[0x25C0 - 0x16B4];
    struct { u8 pad[0x34]; u16 flags; } *camera;
    s32 state;
    u8 pad_25C8[4];
    u32 w25CC;
    u8 pad_25D0[0x25E9 - 0x25D0];
    u8 b25E9;
    u8 pad_25EA[0x2874 - 0x25EA];
    s16 h2874;
    u8 pad_2876[0x28BC - 0x2876];
    s32 wait;
} Hero_0037EFC8;
typedef struct {
    f32 f0, f4, f8, fC;
    V_0037EFC8 pos;
} QwackBeamLight;
typedef struct {
    u8 pad_0[0xD0];
    u8 bD0;
    u8 pad_D1[0xDC - 0xD1];
    QwackMoby *owner;
} Snd_0037EFC8;
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern struct { u8 pad[0x1A0]; u32 mask; } *D_001D52FC_sda;
typedef int Q_0037F860 __attribute__((mode(TI)));
typedef struct {f32 x,y,z,w;} __attribute__((aligned(16))) V_0037F860;
#include "vu0.h"
#include "structs/weapon.h"
typedef struct {
    Q_0037F860 pos;
    u8 *target;
    u8 pad_14[0x48 - 0x14];
    f32 yaw;
    f32 pitch;
} Vars_0037F948;
typedef struct {
    u8 pad_0[0x18];
    u8 *moby;
    u8 pad_1C[4];
    Q_0037F860 pos;
} Hit_0037F948;
typedef struct {
    u8 pad_0[0x25C0];
    u8 *moby;
} Hero_0037F948;
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern u8 *particle_type_textures_us[];
#include "vu0.h"
typedef struct {
    vu0_v4 pos[4];
    u32 col[4];
    f32 uv[4][2];
    long a;
    long tex;
    long c;
    long d;
} QwackTubeQuad;
typedef struct QwackWeaponRow {
    u8 pad0;
    u8 b1;
    u8 pad2[0xF0 - 2];
} QwackWeaponRow;
typedef struct I_00380880 {
    u8 pad0[0x8F];
    u8 b8F;
} I_00380880;
#include "vu0.h"
typedef struct {
    vu0_v4 pos[4];
    u32 col[4];
    f32 uv[4][2];
    long a;
    long tex;
    long c;
    long d;
} QwackSpiralQuad;
#include "structs/weapon.h"
typedef struct {
    Q_0037F860 v[4];
    s32 c[4];
    f32 uv[8];
    long t70, tex0, t80, t88;
} QwackPulseQuad;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
#include "vu0.h"
typedef int Q_00381500 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_00381500;
typedef struct { Q_00381500 pos[4]; s32 color[4]; f32 uv[8]; long zero, texture, tex1, alpha; } QwackGlowQuad;
#include "vu0.h"
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern f32 fe_func_003824E0(f32, f32);
extern f32 rand_range_signed(f32, f32);
typedef int u128_00382890 __attribute__((mode(TI)));
typedef struct { u8 p0[0x110]; u8 v110[0x250]; s32 f360; u8 p364[0x6C0 - 0x364]; u8 v6C0[0x10]; u8 v6D0[0x10]; } H_00382890;
extern u8 *particle_type_textures_us[];
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
typedef int Q_00382CF8 __attribute__((mode(TI)));
typedef vu0_v4 V_00382CF8;
typedef struct {
    V_00382CF8 vel;
    s32 owner;
    f32 damage;
    u8 pad_18[0x24 - 0x18];
    s32 age;
    s32 unk_28;
    s32 flags;
    u8 pad_30[4];
    void *homing;
    s32 shadow;
    s32 kind;
} SuckShotVars;
typedef struct SuckShotMoby {
    u8 pad_0[0x10];
    V_00382CF8 pos;
    u8 state;
    u8 pad_21[3];
    struct MobyClass *pclass;
    u8 pad_28[4];
    f32 scale;
    u8 pad_30[0x68 - 0x30];
    SuckShotVars *pvar;
    u8 pad_6C[0xAA - 0x6C];
    s16 oclass;
} SuckShotMoby;
typedef struct {
    V_00382CF8 v;
    s32 moby;
    u8 pad_14[4];
    u8 b18;
    u8 b19;
    s16 oclass;
    u8 pad_1C[0x30 - 0x1C];
} SuckShotDamage;
typedef struct {
    u8 pad_0[0x18];
    SuckShotMoby *moby;
    u8 pad_1C[4];
    V_00382CF8 pos;
    u8 pad_30[0x10];
    V_00382CF8 normal;
} Hit_00382CF8;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern void projectile_curve_update(s32, void *, s32);
extern void fe_func_0038CF68(void *, void *, f32);
extern f32 fe_func_0038CEA8(void *);
extern void vec_copy_unless_flag(void *, void *);
extern s32 fe_func_003D3CB0(void *, void *, s32, void *, void *);
extern void vec_reflect(void *, void *, void *);
extern s32 fe_func_00382468(s32);
extern s32 func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 fe_func_003824E0(f32, f32);
extern void projectile_curve_release(s32);
extern void fe_func_003C2880(void *);
#include "vu0.h"
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_003837B8;
#include "structs/weapon.h"
#include "structs/moby.h"
typedef int u128_3839C8 __attribute__((mode(TI)));
typedef struct {
    u128_3839C8 start;
    void *owner;
    f32 speed;
    u8 pad_18[8];
    f32 drag;
    s32 unk_24;
    s32 unk_28;
    s32 flags;
    u8 pad_30[4];
    s32 kind;
    s32 shadow;
    s32 target;
} SuckShot_3839C8;
typedef struct {
    u8 pad_0[0x10];
    u128_3839C8 position;
    u8 state;
    u8 pad_21[3];
    struct MobyClass *pclass;
    u8 pad_28[4];
    f32 scale;
    u8 b30;
    u8 b31;
    s16 draw_dist;
    long d38;
    u8 pad_40[0x68 - 0x40];
    SuckShot_3839C8 *pvar;
    u8 pad_6C[0x98 - 0x6C];
    void *coll_record;
    u8 pad_9C[0xAA - 0x9C];
    s16 oclass;
    u8 pad_AC[0xF0 - 0xAC];
    u128_3839C8 rotation;
} MobyQ_3839C8;
typedef struct {
    u8 pad_0[0x25C0];
    MobyQ_3839C8 *body_moby;
} H_3839C8;
typedef struct {
    s32 w[0x2900 / 4];
} Hw_3839C8;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern f32 fe_func_0038CEA8(void *pvar);
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern u8 *particle_type_textures_us[];
extern u8 *sparkle_textures_us[];
extern f32 fe_func_003824E0(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 fe_func_0038CEA8(void *);
extern void fe_func_0038CF68(void *, void *, f32);
extern void fe_func_0038CE20(vu0_q *, vu0_q *, f32);
extern s32 fe_func_00382498(s32, s32);
extern s32 fe_func_00382468(s32);
typedef struct {
    u8 pad0[0x6E0];
    vu0_v4 v6E0;
    vu0_v4 v6F0;
    u8 pad700[0x16B0 - 0x700];
    s32 w16B0;
    u8 pad16B4[0x25C0 - 0x16B4];
    u8 *body;
    s32 state;
    u8 pad25C8[0x2874 - 0x25C8];
    s16 h2874;
} Hero_00383FB8;
typedef struct {
    vu0_v4 pos;
    vu0_v4 v10;
    vu0_v4 right;
    vu0_v4 up;
    vu0_v4 fwd;
} RynoCameraAxes;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
#include "vu0.h"
#include "structs/weapon.h"
typedef vu0_v4 V_00384518;
typedef int Q_00384518 __attribute__((mode(TI)));
typedef struct RynoMissileTarget {
    u8 pad_0[0x10];
    V_00384518 pos;
    u8 state;
    u8 pad_21[0x31 - 0x21];
    u8 b31;
    u8 pad_32[0x34 - 0x32];
    u16 flags;
} RynoMissileTarget;
typedef struct {
    f32 aim_x, aim_y, aim_z;
    void *owner;
    RynoMissileTarget *target;
    u8 pad_14[4];
    f32 speed;
    f32 turn;
    f32 spin_rate;
    s16 timer;
    u8 pad_26;
    u8 trail;
    f32 spin;
    u8 pad_2C[4];
    Q_00384518 dir;
    u8 pad_40[0x50 - 0x40];
    s32 sound;
    s32 shadow;
} RynoMissileVars;
typedef struct {
    u8 pad_0[0x10];
    Q_00384518 pos;
    u8 pad_20[0x34 - 0x20];
    u16 flags;
    u8 pad_36[0x68 - 0x36];
    RynoMissileVars *pvar;
    u8 pad_6C[0xAA - 0x6C];
    s16 oclass;
    u8 pad_AC[0xBC - 0xAC];
    u8 hit;
    u8 pad_BD[0xC0 - 0xBD];
    V_00384518 right;
    V_00384518 fwd;
    V_00384518 up;
    u8 pad_F0[8];
    f32 yaw;
} RynoMissileMoby;
typedef struct {
    V_00384518 v;
    s32 moby;
    s32 flags;
    u8 b18;
    u8 b19;
    s16 oclass;
    f32 damage;
    s32 w20;
    u8 pad_24[0xC];
} RynoMissileDamage;
typedef struct {
    u8 pad_0[0x18];
    void *moby;
    s32 w1C;
    Q_00384518 pos;
    u8 pad_30[0x10];
    V_00384518 normal;
} Hit_00384518;
typedef struct {
    u8 pad_0[0x25C0];
    void *body;
} Hero_00384518;
typedef struct {
    u8 pad_0[0x20];
    u8 active;
    u8 pad_21[0x2C - 0x21];
    void *owner;
    u8 pad_30[0x80 - 0x30];
} Snd_00384518;
typedef struct {
    u8 pad_0[0xB0];
    Snd_00384518 snd[1];
} Sound_00384518;
typedef struct { u8 b[0x80]; } Snd80_00384518;
#include "structs/weapon.h"
typedef int u128_384E68 __attribute__((mode(TI)));
typedef struct {
    u8 pad_0[0x10];
    u128_384E68 position;
} Moby_384E68;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern void fe_func_0038CE20(u128_384E68 *out, u128_384E68 *in, f32 scale);
extern s32 fe_func_003D4D00(void *centre, f32 radius, s32 kinds, void *skip, s32 extra);
#include "vu0.h"
extern u8 *particle_type_textures_us[];
extern void fe_func_0038CF68(void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 fe_func_003824E0(f32, f32);
extern s32 fe_func_00382498(s32, s32);
#include "vu0.h"
#include "vu0.h"
#include "structs/weapon.h"
typedef int Q_00385228 __attribute__((mode(TI)));
typedef struct {
    s32 index;
    u8 pad_4[0xC];
    s32 unk_10;
    s32 a14;
    s32 a18;
    void *target;
    f32 vel[3];
    f32 speed;
    s32 shadow;
    s32 ticks;
    f32 inv_ticks;
    s32 unk_3C;
    f32 unk_40;
} Vars_00385228;
typedef struct {
    u8 pad_0[0x10];
    Q_00385228 position;
    u8 state;
    u8 pad_21[3];
    u8 *pclass;
    u8 pad_28[4];
    f32 scale;
    u8 b30;
    u8 b31;
    s16 draw_dist;
    u16 h34;
    u8 pad_36[0x68 - 0x36];
    u8 *pvar;
    u8 pad_6C[0xAA - 0x6C];
    s16 oclass;
    u8 pad_AC[0xB8 - 0xAC];
    void *owner;
    u8 pad_BC[0xD0 - 0xBC];
    Q_00385228 d0;
} Moby_00385228;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern void fe_func_0038CF68(void *, void *, f32);
extern void fe_func_0038CF68(void *, void *, f32);
extern void fe_func_0038CF68(void *, void *, f32);
extern s32 entity_slot_is_held(s32, s32);
extern void fe_func_003C2880(void *);
extern void draw_callback_add(void *, void *);

/* localdecomp:start func_L01_00384338 */
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
typedef struct {
    s32 index;
    u8 pad4[0xC];
    s32 unk10;
    s32 a14;
    s32 a18;
    u8 *target;
    vu0_v4 vel;
    s32 shadow;
    s32 ticks;
    f32 inv_ticks;
    s32 hits;
    f32 unk40;
} N90BulletVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 position;
    u8 state;
    u8 pad21[3];
    u8 *pclass;
    u8 pad28[0x34 - 0x28];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    N90BulletVars *pvar;
    u8 pad6C[0xAA - 0x6C];
    s16 oclass;
    u8 padAC[0xB8 - 0xAC];
    void *owner;
} N90BulletMoby;
typedef struct {
    vu0_q dir;
    void *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 oclass;
    f32 damage;
    s32 w20;
} N90BulletDamage;
typedef struct {
    u8 pad0[0x18];
    N90BulletMoby *moby;
    u8 pad1C[4];
    vu0_v4 position;
    vu0_v4 v30;
    vu0_v4 normal;
} Hit_003854F8;
typedef struct {
    u8 pad0[0x25C0];
    void *moby;
} Hero_003854F8;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern Hit_003854F8 D_L01_001EAA00_003854F8;
extern vu0_v4 D_L01_001E29C0_003854F8;
extern Hero_003854F8 D_001A4BE0_003854F8;
extern u8 D_L01_001D66B0_003854F8[8];
__asm__(".extern D_L01_001D66B0_003854F8, 16");
extern u8 *sparkle_textures_us[];
extern u8 *particle_type_textures_us[];

void n90_bullet_update_us(N90BulletMoby *m) {
    extern s32 entity_slot_is_held(s32, s32);
    extern void fe_func_003C2880(void *);
    extern void projectile_curve_release(s32);
    extern void projectile_curve_update(s32, void *, s32);
    extern void vec_copy_unless_flag(void *, void *);
    extern void fe_func_003C5180(void *, void *, s32);
    extern s32 moby_is_dead(s32);
    extern f32 *fe_func_00382348(s32);
    extern void fe_func_003C2F58(void *, s32, void *);
    extern f32 fe_func_0038CEA8(void *);
    extern void fe_func_0038CE20(vu0_q *, vu0_q *, f32);
    extern void fe_func_0038CF68(void *, void *, f32);
    extern s32 fe_func_003D3CB0(void *, void *, s32, void *, void *);
    extern void vec_reflect(void *, void *, void *);
    extern void n90_bullet_impact_us(void *, void *, s32, s32);
    extern void func_L01_0034BF98(void *, s32, void *);
    extern s32 fe_func_003D4D00(void *, f32, s32, void *, s32);
    extern s32 func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32,
                                 s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern f32 fe_func_003824E0(f32, f32);
    extern s32 fe_func_00382498(s32, s32);
    extern s32 fe_func_00382468(s32);
    extern void particle_spawn_glare_us(void *, void *, s32, f32);
    extern s32 fe_func_0038CAD0(void *);
    extern void n90_bullet_fizzle();
    extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern f32 rand_range_signed(f32, f32);
    extern void draw_callback_add(void *, void *);
    extern void n90_bullet_remove(char *);
    extern void n90_bullet_tail_record_us(struct Moby *);
    vu0_v4 saved;
    vu0_v4 normal;
    N90BulletVars *vars = m->pvar;
    vu0_v4 *pos;
    f32 len;
    f32 speed;

    if (!entity_slot_is_held(vars->a18, vars->a14)) {
        fe_func_003C2880(m);
        projectile_curve_release(vars->shadow);
        return;
    }
    vec_copy_unless_flag(&m->position, &m->position);
    *(vu0_q *)&saved = *(vu0_q *)&m->position;
    fe_func_003C5180(&m->position, &normal, 1);
    if (vars->target != 0) {
        if (vars->target[0x20] == 0xFE) {
            vars->target = 0;
        } else if (vars->target[0x20] == 0xFD) {
            vars->target = 0;
        } else if (moby_is_dead((s32)vars->target)) {
            vars->target = 0;
        } else {
            vu0_v4 dir;
            vu0_v4 lead;
            vu0_v4 point;
            f32 *r;

            vec_sub_ba(&dir, vars->target + 0x10, &m->position);
            r = fe_func_00382348((s32)vars->target);
            if (r != 0) {
                fe_func_0038CE20((vu0_q *)&lead, (vu0_q *)(vars->target + 0xE0), r[4]);
                if (*(s16 *)(vars->target + 0xAA) == 0x1AB8) {
                    fe_func_003C2F58(vars->target, 4, &point);
                    vec_sub_ab(&lead, &point, vars->target + 0x10);
                }
                vec_add_ab(&dir, &dir, &lead);
                len = fe_func_0038CEA8(&dir);
            } else {
                len = fe_func_0038CEA8(&dir);
            }
            if (len != 0.0f) {
                speed = *(f32 *)((u8 *)vars + 0x2C);
                fe_func_0038CE20((vu0_q *)&vars->vel, (vu0_q *)&dir, speed / len);
                *(f32 *)((u8 *)vars + 0x2C) = speed;
            } else {
                vars->target = 0;
            }
        }
    }
    pos = &m->position;
    switch (m->state) {
    case 0: {
        N90BulletDamage query;
        vu0_v4 eye;
        vu0_v4 spark;
        vu0_v4 spawn;
        Hero_003854F8 *hero;
        u8 *p;
        s32 n;
        s32 i;
        s32 j;
        s32 spin;
        f32 size;

        projectile_curve_update(vars->shadow, &vars->vel, 0);
        vec_add_ba(&m->position, &m->position, &vars->vel);
        query.owner = m->owner;
        query.flags = 0x10000;
        query.w20 = 1;
        query.damage = (weapon_table_l01_us + item_weapon_rows_us[0x2F])->damage;
        query.dir = *(vu0_q *)&vars->vel;
        fe_func_0038CF68(&query, &query, 1.0f);
        ((f32 *)&query.dir)[3] = 5627.9248046875f;
        query.oclass = m->oclass;
        query.b18 = 1;
        query.b19 = 1;
        if (fe_func_003D3CB0(&saved, pos, 0, D_001A4BE0_003854F8.moby, &query)) {
            if (D_L01_001EAA00_003854F8.moby == 0) {
                vars->hits++;
                vec_reflect(&vars->vel, &vars->vel, &D_L01_001EAA00_003854F8.normal);
                n90_bullet_impact_us(m, &D_L01_001EAA00_003854F8.position, 0xF, 0);
            } else if (D_L01_001EAA00_003854F8.moby->oclass == 0x1F6) {
                m->state = 1;
                vars->target = 0;
                m->h34 |= 0x41;
                vars->ticks = 6;
                n90_bullet_impact_us(m, &D_L01_001EAA00_003854F8.position, 0xA, 1);
                func_L01_0034BF98(D_L01_001EAA00_003854F8.moby, 0x30, m->owner);
                fe_func_003D4D00(&D_L01_001EAA00_003854F8.position, 1.0f, 0, m, (s32)&query);
            } else if (D_L01_001EAA00_003854F8.moby->pclass != 0 && D_L01_001EAA00_003854F8.moby->pclass[0x46] == 5) {
                m->state = 1;
                vars->target = 0;
                m->h34 |= 0x41;
                vars->ticks = 6;
                n90_bullet_impact_us(m, &D_L01_001EAA00_003854F8.position, 0xA, 1);
                func_L01_0034BF98(D_L01_001EAA00_003854F8.moby, 0x30, m->owner);
                fe_func_003D4D00(&D_L01_001EAA00_003854F8.position, 1.0f, 0, m, (s32)&query);
            } else {
                vars->hits++;
                vec_reflect(&vars->vel, &vars->vel, &D_L01_001EAA00_003854F8.normal);
                n90_bullet_impact_us(m, &D_L01_001EAA00_003854F8.position, 0xF, 0);
                fe_func_003D4D00(&D_L01_001EAA00_003854F8.position, 1.0f, 0, m, (s32)&query);
            }
            if (vars->hits < 2) {
                func_L01_0032FE90(&D_L01_001EAA00_003854F8.position, 0, 1, 1, 1, 1, 1, 0, 0.17f, 0.0f, 0.0f, 0.0f,
                                  0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x2040FF, 0x63FF, 0x307FFF, 0x20FF, 0x8FFF,
                                  0x2064FF, 0x7F3030FF, 0x280000FF, 0x1010FF, 0);
            }
            if (D_L01_001EAA00_003854F8.moby != D_001A4BE0_003854F8.moby) {
                vec_sub_ba(&eye, &D_L01_001E29C0_003854F8, &D_L01_001EAA00_003854F8.position);
                fe_func_0038CF68(&eye, &eye, fe_func_003824E0(0.1f, 0.2f));
                n = (vars->hits <= 1) ? 10 : 2;
                for (i = 0; i < n; i++) {
                    eye.x += fe_func_003824E0(-0.05f, 0.05f);
                    eye.y += fe_func_003824E0(-0.05f, 0.05f);
                    eye.z += fe_func_003824E0(-0.05f, 0.05f);
                    spin = fe_func_00382498(0x19, 0x28);
                    particle_spawn_glare_us(&D_L01_001EAA00_003854F8.position, &eye, spin, 0.004055555909872055f);
                }
            }
        } else if (fe_func_0038CAD0(&vars->ticks)) {
            n90_bullet_fizzle(m, pos);
            m->state = 1;
            vars->target = 0;
            m->h34 |= 0x41;
            vars->ticks = 6;
        }
        size = 210000.0f;
        spin = fe_func_00382468(0xFF);
        p = particle_spawn_flame(pos, D_L01_001D66B0_003854F8, 2, 0x1020FF, spin, 0x40, 0x10, size, size, 0.0f, 1);
        if (p != 0) {
            p[2] = *sparkle_textures_us[0];
        }
        spin = (spin + 0x80) % 255;
        p = particle_spawn_flame(pos, D_L01_001D66B0_003854F8, 2, 0x1020FF, spin, 0x40, 0x10, size, size, 0.0f, 1);
        if (p != 0) {
            p[2] = *sparkle_textures_us[0];
        }
        spin = (spin + 0x40) % 255;
        p = particle_spawn_flame(pos, D_L01_001D66B0_003854F8, 2, 0x4F4FFF, spin, 0x30, 0x10, 126000.0078125f, 126000.0078125f, 0.0f, 1);
        if (p != 0) {
            p[2] = *sparkle_textures_us[0];
        }
        vec_sub_ba(&eye, &m->position, &saved);
        fe_func_0038CE20((vu0_q *)&eye, (vu0_q *)&eye, 0.4f);
        *(vu0_q *)&spark = *(vu0_q *)&saved;
        for (j = 0; j < 2; j++) {
            u8 *q;
            spin = fe_func_00382468(0xFF);
            size = fe_func_003824E0(0.2f, 0.6f);
            spawn.x = spark.x + rand_range_signed(0.0f, 0.05f);
            spawn.y = spark.y + rand_range_signed(0.0f, 0.05f);
            spawn.z = spark.z + rand_range_signed(0.0f, 0.05f);
            q = particle_spawn_flame(&spawn, D_L01_001D66B0_003854F8, 0xF, 0x4080FF, spin, 0x20, 0, size * 210000.0f,
                                  size * 0.2f * 210000.0f, 0.0f, 1);
            vec_add_ab(&spark, &spark, &eye);
            if (q != 0) {
                q[2] = particle_type_textures_us[91][0];
            }
        }
        draw_callback_add(n90_bullet_tail_record_us, m);
        break;
    }
    case 1:
        if (fe_func_0038CAD0(&vars->ticks)) {
            n90_bullet_remove((char *)m);
        }
        draw_callback_add(n90_bullet_tail_record_us, m);
        break;
    }
    if (m->position.x < 2.0f || m->position.x > 1021.0f || m->position.y < 2.0f || m->position.y > 1021.0f ||
        m->position.z < 2.0f || m->position.z > 1021.0f || vars->hits >= 8) {
        n90_bullet_remove((char *)m);
    }
}
/* localdecomp:end func_L01_00384338 */
