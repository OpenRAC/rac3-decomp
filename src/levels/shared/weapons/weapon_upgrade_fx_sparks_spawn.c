#include "common.h"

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
typedef struct { u8 pad0[48]; s32 id; u8 pad1[28]; } Ent_00312A80;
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
} S_393258;

/* declared by earlier blocks of L01_0038EB80.c, which this file was cut from */
extern u8 D_L01_002C5600[];
extern u8 D_001A4BE0[];
extern u8 D_001425C0[];

/* localdecomp:start func_L01_003916E8 */
#include "vu0.h"
typedef struct { u8 pad[0x1200]; u8 *object; u8 pad1204[0x24]; s32 index; } Hero_003916E8;
typedef struct { u8 pad; u8 type; u8 rest[0xEE]; } Entry_003916E8;
extern f32 D_L01_001DDFEC __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDFEC, 4");
extern f32 D_L01_001DDFF0 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDFF0, 4");
/* Spawns five pairs of particles at random points around the hero's held object, colored by the
   current weapon row's type. */
void func_L01_003916E8(void) {
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern void func_00382760(void *, f32, f32, f32);
    extern s32 func_00382498(s32, s32);
    extern u8 *func_L01_0046B458(void *, s32, s32, s32, s32, void *, f32, f32, f32, s32);
    vu0_v4 zero, origin, pos;
    s32 type = ((Entry_003916E8 *)(D_001425C0[((Hero_003916E8 *)D_001A4BE0)->index]*240 + (s32)D_L01_002C5600))->type;
    s32 color1, color2, i, alpha;
    f32 radius, azimuth;
    u8 *inner;
    u8 *outer;
    qzero(&zero);
    if (type==1) { color1=0x7F2020; color2=0xFF4040; }
    else if (type==2) { color1=0x20207F; color2=0x4040FF; }
    else if (type==3) { color1=0x20407F; color2=0x4080FF; }
    else { color1=0x20207F; color2=0x4040FF; }
    *(vu0_q *)&origin = *(vu0_q *)(((Hero_003916E8 *)D_001A4BE0)->object + 0x10);
    for (i=0; i<5; i++) {
        radius=func_003824E0(0.01f,0.8f);
        azimuth=func_00382538();
        func_00382760(&pos,radius,azimuth,func_003824E0(0.0f,3.1415927f));
        vec_add_ab(&pos, &pos, &origin);
        alpha=func_00382498(0,111);
        inner=func_L01_0046B458(&pos,(func_00382498(12,20)*5+2)/6,color1|(alpha<<24),0,1,&zero,D_L01_001DDFEC*0.5f,D_L01_001DDFEC,0.0f,0);
        if (inner) inner[9]=0x74;
        outer=func_L01_0046B458(&pos,(func_00382498(12,20)*5+2)/6,color2|(alpha<<24),1,1,&zero,D_L01_001DDFF0*0.5f,D_L01_001DDFF0,0.0f,0);
        if (outer) outer[9]=0x74;
    }
}
/* localdecomp:end func_L01_003916E8 */

/* localdecomp:start func_L01_00391938 */
#include "vu0.h"
typedef struct { vu0_q direction; f32 angle, speed; s32 life; void *owner; f32 scale; u8 pad[12]; } Particle_00391938;
extern Particle_00391938 D_L01_0029EFA0[];
/* Starts one new strand of the held-weapon effect in the first free of 12 slots, with a random
   angle, spin speed and radius. */
void func_L01_00391938(u8 *moby) {
    extern f32 func_00382538(void);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE90(f32 *, f32 *, f32 *);
    vu0_v4 forward, position, end;
    vu0_v4 *pos = &position;
    u8 *vars = *(u8 **)(moby+0x68);
    Particle_00391938 *strand;
    strand=D_L01_0029EFA0;
    do {
        if(strand->owner == 0) {
            strand->owner=moby;
            strand->angle=func_00382538();
            strand->speed=func_L01_00443A18(1200.0f,1400.0f)*0.017453292f*0.020000001f;
            strand->life=31;
            strand->scale=func_003824E0(0.3f,0.4f);
            func_0038CF68(&forward,*(u8 **)(vars+0x18)+0xD0,1.0f);
            *(vu0_q *)&position=*(vu0_q *)(moby+0x10);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(end) : "m"(position), "m"(forward) : "vf1", "vf2");
            func_0038CE90((f32 *)pos,(f32 *)pos,(f32 *)&end);
            func_0038CF68(strand,pos,strand->scale);
            break;
        }
        strand++;
    } while ((s32)strand < (s32)(D_L01_0029EFA0+12));
}
/* localdecomp:end func_L01_00391938 */

/* localdecomp:start func_L01_00391A80 */
#include "vu0.h"
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D890(f32 *, f32 *, f32 *, f32);
extern void func_L01_00391BD0_00391A80(u8 *, vu0_v4 *, s32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_0038CAD0(void *);

/* Advances the effect's strands: rotates each about the held object's forward axis, drifts it,
   leaves a glow at its tip with alpha following its remaining life, and frees it when the timer
   ends. */
void func_L01_00391A80(u8 *moby) {
    vu0_v4 forward, pos;
    u8 *vars = *(u8 **)(moby + 0x68);
    Particle_00391938 *strand;
    f32 fade;
    s32 i;

    for (i = 0; i < 12; i++) {
        strand = &D_L01_0029EFA0[i];
        if (strand->owner == moby) {
            func_0038CF68(&forward, *(u8 **)(vars + 0x18) + 0xD0, 1.0f);
            fade = strand->life / 37.0f;
            func_0038D890((f32 *)&pos, (f32 *)strand, (f32 *)&forward, strand->angle);
            func_L01_00391BD0_00391A80(moby, &pos, fade * 128.0f);
            strand->angle = func_0038DAB8(strand->angle, strand->speed);
            func_0038CF68(&forward, &forward, 0.04f);
            vec_add_ab(strand, strand, &forward);
            if (func_0038CAD0(&D_L01_0029EFA0[i].life)) {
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
} Effect_00391BD0;
extern Effect_00391BD0 D_L01_0029F1E0[];
extern u8 D_001A4BE0[];
extern u8 D_001425C0[];
extern u8 D_L01_002C5600[];
/* Adds a glow at pos in the first free of 128 slots, with starting opacity kind, a color from
   the weapon's type, random sizes, spin and lifetime, and counts it in the moby's vars. */
void func_L01_00391BD0(u8 *moby, Q_00391BD0 *pos, s32 alpha)
{
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382498(s32, s32);
    extern f32 func_00382538(void);
    extern f32 func_L01_00443A18(f32, f32);
    s32 *glow_count = *(s32 **)(moby + 0x68);
    u8 *base = (u8 *)D_L01_0029F1E0;
    u8 *hero = D_001A4BE0;
    u8 *item_rows = D_001425C0;
    u8 *weapon_table = D_L01_002C5600;
    s32 i;
    Effect_00391BD0 *glow;
    for (i = 0; i < 128; ++i) {
        glow = (Effect_00391BD0 *)(i * 80 + base);
        if (glow->owner == 0) {
            glow->owner = moby;
            glow->start_alpha = alpha;
            glow->pos = *pos;
            qzero(&glow->vel);
            {
                u8 type = weapon_table[*(u8 *)(*(s32 *)(hero + 0x1228) + (s32)item_rows) * 240 + 1];
                if (type == 1) glow->color = 0x601010;
                else if (type == 2) glow->color = 0x204060;
                else if (type == 3) glow->color = 0x101060;
                else glow->color = 0x601010;
            }
            glow->inner_size = func_003824E0(0.1f, 0.2f);
            glow->outer_size = func_003824E0(0.3f, 0.4f);
            glow->life = (func_00382498(25, 40) * 5 + 2) / 6;
            glow->start_life = glow->life;
            glow->angle = func_00382538();
            glow->spin_step = func_L01_00443A18(180.0f, 360.0f) * 0.017453292f * 0.020000001f;
            ++*glow_count;
            break;
        }
    }
}
/* localdecomp:end func_L01_00391BD0 */

/* localdecomp:start func_L01_00391D88 */
#include "vu0.h"
extern f32 func_0038DAB8(f32, f32);
extern void func_0038CF68(void *out, void *in, f32 length);
extern void func_0038CE20(f32 *, f32 *, f32);
extern s32 func_0038CAD0(void *);
/* Updates the moby's glows: fades them over their life, spins and moves them, pulls them against
   the held object's forward axis, and frees each once its time and alpha run out. */
void func_L01_00391D88(u8 *moby) {
    Effect_00391BD0 *glow;
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 pull;
    s32 i;
    for (i = 0; i < 128; i++) {
        glow = &D_L01_0029F1E0[i];
        if (glow->owner == moby) {
            glow->alpha = (s32)((f32)glow->start_alpha * ((f32)glow->life / (f32)glow->start_life));
            glow->angle = func_0038DAB8(glow->angle, glow->spin_step);
            vec_add_ab(&glow->pos, &glow->pos, &glow->vel);
            func_0038CF68(&pull, *(u8 **)(vars + 0x18) + 0xD0, 1.0f);
            func_0038CE20((f32 *)&pull, (f32 *)&pull, -0.0009f);
            vec_add_ab(&glow->vel, &glow->vel, &pull);
            if (func_0038CAD0(&glow->life)) {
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
