#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/weapon_upgrade_fx_sparks_spawn.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} G391938A;
typedef struct {
    u8 pad0[336];
    s16 unk150;
    s16 unk152;
} G391938B;
typedef struct {
    u8 pad0[36];
    s32 unk24;
} V391938;
typedef struct {
    u8 pad0[104];
    V391938 *pVars;
} M391938;
typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    f32 f[4];
} V_003919E0;
typedef struct { u8 pad0[48]; s32 id; u8 pad1[28]; } ExplosionEmitterEntry;
typedef struct {
    u8 pad0[52];
    f32 f34;
    u8 pad38[72 - 56];
    f32 f48;
    u8 pad4C[96 - 76];
    s32 w60;
    u8 pad64[104 - 100];
    s32 w68;
    u8 pad6C[112 - 108];
    s32 w70;
    u8 pad74[124 - 116];
    s32 w7C;
} ExplosionSpriteParticle;

/* declared by earlier blocks of L01_0038EB80.c, which this file was cut from */
extern u8 weapon_table_l01[];
extern u8 hero[];
extern u8 item_weapon_rows[];

/* localdecomp:start func_L01_003916E8 */
#include "vu0.h"
typedef struct { u8 pad[0x1200]; u8 *object; u8 pad1204[0x24]; s32 index; } WeaponUpgradeHeroView;
typedef struct { u8 pad; u8 type; u8 rest[0xEE]; } WeaponUpgradeRowType;
extern f32 weapon_upgrade_spark_inner_size __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDFEC, 4");
extern f32 weapon_upgrade_spark_outer_size __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDFF0, 4");
/* Spawns five pairs of particles at random points around the hero's held object, colored by the
   current weapon row's type. */
void weapon_upgrade_fx_sparks_spawn(void) {
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern s32 rand_int(s32, s32);
    extern u8 *particle_spawn_sparkle(void *, s32, s32, s32, s32, void *, f32, f32, f32, s32);
    vu0_v4 zero, origin, pos;
    s32 type = ((WeaponUpgradeRowType *)(item_weapon_rows[((WeaponUpgradeHeroView *)hero)->index]*240 + (s32)weapon_table_l01))->type;
    s32 color1, color2, i, alpha;
    f32 radius, azimuth;
    u8 *inner;
    u8 *outer;
    qzero(&zero);
    if (type==1) { color1=0x7F2020; color2=0xFF4040; }
    else if (type==2) { color1=0x20207F; color2=0x4040FF; }
    else if (type==3) { color1=0x20407F; color2=0x4080FF; }
    else { color1=0x20207F; color2=0x4040FF; }
    *(vu0_q *)&origin = *(vu0_q *)(((WeaponUpgradeHeroView *)hero)->object + 0x10);
    for (i=0; i<5; i++) {
        radius=rand_range(0.01f,0.8f);
        azimuth=rand_angle();
        dir_from_angles(&pos,radius,azimuth,rand_range(0.0f,3.1415927f));
        vec_add_ab(&pos, &pos, &origin);
        alpha=rand_int(0,111);
        inner=particle_spawn_sparkle(&pos,(rand_int(12,20)*5+2)/6,color1|(alpha<<24),0,1,&zero,weapon_upgrade_spark_inner_size*0.5f,weapon_upgrade_spark_inner_size,0.0f,0);
        if (inner) inner[9]=0x74;
        outer=particle_spawn_sparkle(&pos,(rand_int(12,20)*5+2)/6,color2|(alpha<<24),1,1,&zero,weapon_upgrade_spark_outer_size*0.5f,weapon_upgrade_spark_outer_size,0.0f,0);
        if (outer) outer[9]=0x74;
    }
}
/* localdecomp:end func_L01_003916E8 */

/* localdecomp:start func_L01_00391938 */
#include "vu0.h"
typedef struct { vu0_q direction; f32 angle, speed; s32 life; void *owner; f32 scale; u8 pad[12]; } WeaponUpgradeStrand;
extern WeaponUpgradeStrand weapon_upgrade_strands[];
/* Starts one new strand of the held-weapon effect in the first free of 12 slots, with a random
   angle, spin speed and radius. */
void weapon_upgrade_fx_strand_spawn(u8 *moby) {
    extern f32 rand_angle(void);
    extern f32 rand_range_signed(f32, f32);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(f32 *, f32 *, f32 *);
    vu0_v4 forward, position, end;
    vu0_v4 *pos = &position;
    u8 *vars = *(u8 **)(moby+0x68);
    WeaponUpgradeStrand *strand;
    strand=weapon_upgrade_strands;
    do {
        if(strand->owner == 0) {
            strand->owner=moby;
            strand->angle=rand_angle();
            strand->speed=rand_range_signed(1200.0f,1400.0f)*0.017453292f*0.020000001f;
            strand->life=31;
            strand->scale=rand_range(0.3f,0.4f);
            vec_set_length(&forward,*(u8 **)(vars+0x18)+0xD0,1.0f);
            *(vu0_q *)&position=*(vu0_q *)(moby+0x10);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(end) : "m"(position), "m"(forward) : "vf1", "vf2");
            vec3_cross((f32 *)pos,(f32 *)pos,(f32 *)&end);
            vec_set_length(strand,pos,strand->scale);
            break;
        }
        strand++;
    } while ((s32)strand < (s32)(weapon_upgrade_strands+12));
}
/* localdecomp:end func_L01_00391938 */

/* localdecomp:start func_L01_00391A80 */
#include "vu0.h"
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_axis(f32 *, f32 *, f32 *, f32);
extern void weapon_upgrade_fx_glow_spawn_00391A80(u8 *, vu0_v4 *, s32);
extern f32 angle_add(f32, f32);
extern s32 timer_tick(void *);

/* Advances the effect's strands: rotates each about the held object's forward axis, drifts it,
   leaves a glow at its tip with alpha following its remaining life, and frees it when the timer
   ends. */
void weapon_upgrade_fx_strands_update(u8 *moby) {
    vu0_v4 forward, pos;
    u8 *vars = *(u8 **)(moby + 0x68);
    WeaponUpgradeStrand *strand;
    f32 fade;
    s32 i;

    for (i = 0; i < 12; i++) {
        strand = &weapon_upgrade_strands[i];
        if (strand->owner == moby) {
            vec_set_length(&forward, *(u8 **)(vars + 0x18) + 0xD0, 1.0f);
            fade = strand->life / 37.0f;
            vec_rotate_axis((f32 *)&pos, (f32 *)strand, (f32 *)&forward, strand->angle);
            weapon_upgrade_fx_glow_spawn_00391A80(moby, &pos, fade * 128.0f);
            strand->angle = angle_add(strand->angle, strand->speed);
            vec_set_length(&forward, &forward, 0.04f);
            vec_add_ab(strand, strand, &forward);
            if (timer_tick(&weapon_upgrade_strands[i].life)) {
                strand->owner = 0;
            }
        }
    }
}
/* localdecomp:end func_L01_00391A80 */

/* localdecomp:start func_L01_00391BD0 */
#include "vu0.h"
typedef int Q_00391BD0 __attribute__((mode(TI)));
typedef struct {
    Q_00391BD0 pos, vel;
    f32 inner_size, outer_size, spin_step, angle;
    s32 start_alpha, alpha, color, life, start_life;
    u8 *owner;
    s32 f48, f4C;
} WeaponUpgradeGlow;
extern WeaponUpgradeGlow weapon_upgrade_glows[];
extern u8 hero[];
extern u8 item_weapon_rows[];
extern u8 weapon_table_l01[];
/* Adds a glow at pos in the first free of 128 slots, with starting opacity kind, a color from
   the weapon's type, random sizes, spin and lifetime, and counts it in the moby's vars. */
void weapon_upgrade_fx_glow_spawn(u8 *moby, Q_00391BD0 *pos, s32 alpha)
{
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern f32 rand_angle(void);
    extern f32 rand_range_signed(f32, f32);
    s32 *glow_count = *(s32 **)(moby + 0x68);
    u8 *base = (u8 *)weapon_upgrade_glows;
    u8 *ratchet = hero;
    u8 *item_rows = item_weapon_rows;
    u8 *weapon_table = weapon_table_l01;
    s32 i;
    WeaponUpgradeGlow *glow;
    for (i = 0; i < 128; ++i) {
        glow = (WeaponUpgradeGlow *)(i * 80 + base);
        if (glow->owner == 0) {
            glow->owner = moby;
            glow->start_alpha = alpha;
            glow->pos = *pos;
            qzero(&glow->vel);
            {
                u8 type = weapon_table[*(u8 *)(*(s32 *)(ratchet + 0x1228) + (s32)item_rows) * 240 + 1];
                if (type == 1) glow->color = 0x601010;
                else if (type == 2) glow->color = 0x204060;
                else if (type == 3) glow->color = 0x101060;
                else glow->color = 0x601010;
            }
            glow->inner_size = rand_range(0.1f, 0.2f);
            glow->outer_size = rand_range(0.3f, 0.4f);
            glow->life = (rand_int(25, 40) * 5 + 2) / 6;
            glow->start_life = glow->life;
            glow->angle = rand_angle();
            glow->spin_step = rand_range_signed(180.0f, 360.0f) * 0.017453292f * 0.020000001f;
            ++*glow_count;
            break;
        }
    }
}
/* localdecomp:end func_L01_00391BD0 */

/* localdecomp:start func_L01_00391D88 */
#include "vu0.h"
extern f32 angle_add(f32, f32);
extern void vec_set_length(void *out, void *in, f32 length);
extern void vec_scale(f32 *, f32 *, f32);
extern s32 timer_tick(void *);
/* Updates the moby's glows: fades them over their life, spins and moves them, pulls them against
   the held object's forward axis, and frees each once its time and alpha run out. */
void weapon_upgrade_fx_glows_update(u8 *moby) {
    WeaponUpgradeGlow *glow;
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 pull;
    s32 i;
    for (i = 0; i < 128; i++) {
        glow = &weapon_upgrade_glows[i];
        if (glow->owner == moby) {
            glow->alpha = (s32)((f32)glow->start_alpha * ((f32)glow->life / (f32)glow->start_life));
            glow->angle = angle_add(glow->angle, glow->spin_step);
            vec_add_ab(&glow->pos, &glow->pos, &glow->vel);
            vec_set_length(&pull, *(u8 **)(vars + 0x18) + 0xD0, 1.0f);
            vec_scale((f32 *)&pull, (f32 *)&pull, -0.0009f);
            vec_add_ab(&glow->vel, &glow->vel, &pull);
            if (timer_tick(&glow->life)) {
                if (glow->alpha > 0) glow->alpha--;
                else {
                    glow->owner = 0;
                    (*(s32 *)vars)--;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00391D88 */
