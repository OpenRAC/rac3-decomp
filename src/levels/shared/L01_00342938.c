#include "common.h"
#include "vu0.h"

typedef struct {
    u8 a;
    u8 b;
    u8 pad[238];
} S_00341C10;

/* Declared earlier in L01_00340670.c, used by the functions below. */
__asm__(".extern D_L01_001DD260, 4");
extern f32 D_L01_001DD260;
__asm__(".extern D_L01_001DD298, 4");
extern s32 D_L01_001DD298;
extern long func_00389598(s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *out, void *in, f32 s);
extern void func_003A9440(s32, unsigned long);
extern void func_003C2F58(s32 a, s32 b, void *c);
extern void func_003D2DA0(void *, void *, s32);
extern void func_L01_00342D18(u8 *self);
extern s32 func_L01_00343850(f32 t);

/* localdecomp:start func_L01_00342938 */
typedef struct { f32 x,y,z; } Pos_00342938;
typedef struct {
    vu0_v4 vertices[4];
    u32 colors[4];
    f32 uv[8];
    unsigned long tag[4];
} Quad_00342938;
extern s32 D_L01_001DD244;
extern f32 D_L01_001DD248;
extern f32 D_L01_001DD24C;
extern f32 D_L01_001DD250;
extern u32 D_L01_001DD254;
extern vu0_v4 D_L01_001E29C0;
extern Pos_00342938 D_L01_0026ED90[];
extern vu0_v4 D_L01_002A5A60[];
extern u8 D_L01_002A6C80[];
extern vu0_v4 D_L01_002A75A0[];
extern s16 D_L01_002A7BA0[][4];
extern u8 D_001A4BE0[];
__asm__(".extern D_L01_001DD244, 4");
__asm__(".extern D_L01_001DD248, 4");
__asm__(".extern D_L01_001DD24C, 4");
__asm__(".extern D_L01_001DD250, 4");
__asm__(".extern D_L01_001DD254, 4");
void func_L01_00342938(u8 *self) {
    extern long func_00389598(s32);
    extern void func_003A9440(s32, unsigned long);
    extern void func_0038CF68(void *,void *,f32);
    extern void func_0038CE20(void *,void *,f32);
    extern void func_0038CE90(void *,void *,void *);
    extern void func_0038D028(void *,void *,void *);
    extern void func_0038C750(void);
    extern void func_003D3A24(s32,void *,void *,void *,s32);
    extern void func_003D2DA0(void *,void *,s32);
    Quad_00342938 quad;
    vu0_v4 matrix[4];
    vu0_v4 delta;
    vu0_v4 negative;
    vu0_v4 transformed;
    u32 colors[290];
    u8 *vars=*(u8 **)(self+0x68);
    
    
    vu0_v4 *src;
    u32 *cp;
    s32 i,j;
    f32 scale,scale2;
    quad.tag[1]=func_00389598(D_L01_001DD244);
    quad.tag[2]=0x0000ff9000000260UL;
    quad.tag[3]=0x0000008000000044UL;
    quad.tag[0]=0;
    func_003A9440(0x47,0x53001);
    *(vu0_q *)&matrix[3]=*(vu0_q *)(vars+0x30);
    matrix[3].w=1.0f;
    vec_sub_ab(&delta,&D_L01_001E29C0,&matrix[3]);
    func_0038CF68(&matrix[0],&delta,1.0f);
    func_0038CE20(&negative,D_001A4BE0+0x2e0,-1.0f);
    func_0038CE90(&matrix[1],&matrix[0],&negative);
    func_0038CF68(&matrix[1],&matrix[1],1.0f);
    func_0038CE90(&matrix[2],&matrix[1],&matrix[0]);
    func_0038CE20(&matrix[0],&matrix[0],D_L01_001DD248);
    func_0038CE20(&matrix[1],&matrix[1],D_L01_001DD248);
    func_0038CE20(&matrix[2],&matrix[2],D_L01_001DD248);
    quad.colors[0]=quad.colors[1]=quad.colors[2]=quad.colors[3]=D_L01_001DD254|*(u32 *)(vars+8);
    func_003A9440(6,func_00389598(D_L01_001DD244));
    func_003A9440(0x42,0x8000000044UL);
    func_003A9440(8,0);
    func_003A9440(0x14,0xff9000000260UL);
    func_003A9440(0x4a,0);
    func_0038C750();
    for(j=0;j<290;j++) {
        func_0038D028(&transformed,&D_L01_002A5A60[j],matrix);
        D_L01_0026ED90[j].x=transformed.x;
        D_L01_0026ED90[j].y=transformed.y;
        D_L01_0026ED90[j].z=transformed.z;
        colors[j]=quad.colors[0];
    }
    func_003D3A24(0x94,D_L01_0026ED90,colors,D_L01_002A6C80,1);
    func_003D3A24(0x6d,(u8 *)D_L01_0026ED90+0x6d8,(u8 *)colors+0x248,D_L01_002A6C80+0x490,1);
    func_003D3A24(0x24,(u8 *)D_L01_0026ED90+0xbe8,(u8 *)colors+0x3f8,D_L01_002A6C80+0x7f0,1);
    quad.tag[1]=func_00389598(11);
    quad.tag[3]=0x8000000048UL;
    scale=D_L01_001DD24C;
    scale2=scale*D_L01_001DD250;
    quad.colors[0]=quad.colors[1]=*(u32 *)(vars+8)|0x40000000;
    quad.colors[2]=quad.colors[3]=0;
    i=0;
    do {
        s32 next=i+1;
        for(j=0;j<4;j++) {
            s32 idx=D_L01_002A7BA0[i][j];
            if(j>=2) func_0038CE20(&quad.vertices[j],&D_L01_002A75A0[idx],scale2);
            else func_0038CE20(&quad.vertices[j],&D_L01_002A75A0[idx],scale);
        }
        quad.uv[0]=0.5f;quad.uv[1]=0.5f;quad.uv[2]=0.5f;quad.uv[3]=0.5f;
        quad.uv[4]=0.5f;quad.uv[5]=1.0f;quad.uv[6]=0.5f;quad.uv[7]=1.0f;
        func_003D2DA0(&quad,matrix,0);
        i=next;
    } while(i<32);
}
/* localdecomp:end func_L01_00342938 */

/* localdecomp:start func_L01_00342D18 */
#include "vu0.h"
typedef struct { u8 b0, b1, b2, b3; u32 color; u32 pad8; f32 size; } Particle_00342D18;
typedef struct { u8 pad[0xF8]; u8 *data; } Table_00342D18;
extern u8 D_001425D6[];
extern S_00341C10 D_L01_002C5600[];
extern s32 D_L01_001E1940[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_00278F80[][20];
extern vu0_v4 D_L01_001E1900[] __attribute__((section(".sdata")));
extern Table_00342D18 D_L01_00221098;
__asm__(".extern D_L01_001DD260, 4");
__asm__(".extern D_L01_001DD264, 4");
__asm__(".extern D_L01_001DD268, 4");
__asm__(".extern D_L01_001DD26C, 4");
__asm__(".extern D_L01_001DD270, 4");
__asm__(".extern D_L01_001DD274, 4");
extern f32 D_L01_001DD260;
extern u32 D_L01_001DD264;
extern u32 D_L01_001DD268;
extern u32 D_L01_001DD26C;
extern f32 D_L01_001DD270;
extern f32 D_L01_001DD274;
void func_L01_00342D18(u8 *self) {
    extern void func_003C4840(f32, void *, void *);
    extern void func_0038D850(void *, void *, void *);
    extern void func_003C4C18(void *, f32);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CE20(void *, void *, f32);
    extern Particle_00342D18 *func_L01_0046CA28(void *, s32, s32, s32);
    extern void func_L01_003430E8(void *, s32, s32, s32, u32, u32, u32, u32, s32, s32, s32, f32, f32, f32);
    vu0_v4 points[20];
    vu0_v4 position;
    vu0_v4 rotation;
    u8 *vars = *(u8 **)(self + 0x68);
    s32 type = 44;
    f32 angle = 6.0f;
    s32 level = (D_001425D6[0] + D_L01_002C5600)->b;
    s32 i, j, n, next;
    f32 length;
    vu0_v4 *last;
    Particle_00342D18 *particle;
    *(vu0_q *)&position = *(vu0_q *)(vars + 0x30);
    if (level >= 4) angle = 10.0f;
    if (level == 2 || level == 3) type = 15;
    else if (level >= 4) type = 48;
    for (i = 0; i < 4; i++) {
        D_L01_001E1940[i]++;
        if (D_L01_001E1940[i] >= 20) D_L01_001E1940[i] = 20;
        n = D_L01_001E1940[i] - 1;
        for (j = n; j > 0; j--) {
            *(vu0_q *)&D_L01_00278F80[i][j] = *(vu0_q *)&D_L01_00278F80[i][j - 1];
            vec_add_ab(&points[n - j], &position, &D_L01_00278F80[i][j]);
            points[n - j].w = 0.05f;
        }
        func_003C4840(angle * 0.017453292f, &rotation, (void *)((i << 4) + (s32)D_L01_001E1900));
        func_0038D850(&D_L01_00278F80[i][0], &D_L01_00278F80[i][0], &rotation);
        func_003C4C18(&D_L01_00278F80[i][0], 0.025f);
        length = func_0038CEA8(&D_L01_00278F80[i][0]);
        if (length > D_L01_001DD260 * 1.1f) {
            func_0038CE20(&D_L01_00278F80[i][0], &D_L01_00278F80[i][0], D_L01_001DD260 * 1.1f / length);
        } else if (length < D_L01_001DD260 * 0.9f) {
            func_0038CE20(&D_L01_00278F80[i][0], &D_L01_00278F80[i][0], D_L01_001DD260 * 0.9f / length);
        }
        vec_add_ab(&points[n], &position, &D_L01_00278F80[i][0]);
        points[n].w = 0.05f;
        {
        s32 tail = *(s32 *)((i << 2) + (s32)D_L01_001E1940) - 1;
        last = points + tail;
        }
        particle = func_L01_0046CA28(last, 2, 0, 1);
        {
        if (particle) {
            particle->color = D_L01_001DD264 | *(u32 *)(vars + 8);
            particle->size = D_L01_001DD270 * 210000.0f;
            particle->b2 = D_L01_00221098.data[1];
        }
        }
        particle = func_L01_0046CA28(last, 2, 0, 1);
        {
        if (particle) {
            particle->color = 0x407F7F7F;
            particle->size = D_L01_001DD270 * 0.15f * 210000.0f;
        }
        }
        func_L01_003430E8(points, 20, type, type, D_L01_001DD268, D_L01_001DD268 & 0xFFFFFF, D_L01_001DD26C | *(u32 *)(vars + 8), D_L01_001DD26C, 0, *(s32 *)((i << 2) + (s32)D_L01_001E1940) - 1, *(s32 *)((i << 2) + (s32)D_L01_001E1940), 0.02f, 0.07f, D_L01_001DD274);
    }
}
/* localdecomp:end func_L01_00342D18 */


/* localdecomp:start func_L01_00343650 */
extern s32 D_L01_001DD298;

void func_L01_00343650(void) { D_L01_001DD298 = 0; }
/* localdecomp:end func_L01_00343650 */

/* localdecomp:start func_L01_00343658 */
typedef int s128_00343658 __attribute__((mode(TI)));

extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern f32 func_00382538(void);
extern void func_00382760(f32 *out, f32 length, f32 a, f32 b);
extern f32 func_L01_00443A18(f32, f32);
/* The floats are declared among the ints (the registers are the same under EABI: ints and floats
   count separately) because gcc emits the argument moves in prototype order, and retail sets $f13
   before $a2 and $f14 before $t2. */
extern u8 *func_L01_0046B458(f32 *pos, s32 life, f32 size_end, f32 size, s32 colour, s32 roll,
                             s32 spin, f32 *velocity, f32 z, s32 n);

/* shield_zap_sparkles: the Shield Charger's zap at the point on the shell toward the enemy:
   eight pairs of 0x35 sparkles, each pair from one f = rand(1, 6): half f shrinking to 0.1 f
   in the shield's colour, and 0.4 f to 0.04 f in grey 0x7F, spinning opposite ways; both
   jittered +-0.1, 0.5-6 u/s any way, life 17 (20 at 60 Hz), render byte +9 0x74. */
void func_L01_00343658(s128_00343658 *at, s32 colour)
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
        f = func_003824E0(1.0f, 6.0f);
        spin = func_00382468(2);
        /* 1 or -1 */
        if (spin == 0) {
            spin--;
        }
        speed = func_003824E0(0.5f, 6.0f) * 0.020000001f;
        a = func_00382538();
        func_00382760(velocity, speed, a, func_00382538());
        *(s128_00343658 *)pos = *at;
        pos[0] += func_L01_00443A18(0.0f, 0.1f);
        pos[1] += func_L01_00443A18(0.0f, 0.1f);
        pos[2] += func_L01_00443A18(0.0f, 0.1f);
        sparkle = func_L01_0046B458(pos, 17, f * 0.1f, f, colour | 0x7F000000, 0, spin, velocity, 0.0f, 1);
        if (sparkle != 0) {
            sparkle[9] = 0x74;
        }
        sparkle = func_L01_0046B458(pos, 17, f * 0.04f, f * 0.4f, 0x7F7F7F7F, 1, -spin, velocity, 0.0f, 1);
        if (sparkle != 0) {
            sparkle[9] = 0x74;
        }
    }
}
/* localdecomp:end func_L01_00343658 */

/* localdecomp:start func_L01_00343850 */
extern u8 D_001A4BE0[];

/* shield_holds: whether the shield stays up: it has points left, and the hero's moby is of
   class 0, he isn't in critter mode, in the vehicle state or of state type 0x14, and has
   health. */
s32 func_L01_00343850(f32 points)
{
    u8 *hero;

    if (points <= 0.0f
        /* his moby's class (hero + 0x25C0, moby + 0xAA) */
        || (hero = D_001A4BE0, *(s16 *)(*(u8 **)(hero + 0x25C0) + 0xAA) != 0)
        || hero[0x25E4] != 0                     /* critter mode */
        || *(s32 *)(hero + 0x25C4) == 0x31       /* state 49: the vehicle */
        || *(s32 *)(hero + 0x25CC) == 0x14       /* state type 0x14 */
        || *(s32 *)(hero + 0x2850) <= 0) {       /* no health */
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_00343850 */

/* localdecomp:start func_L01_003438C0 */
extern u8 D_001A30B0[];
extern void func_003A4F28(s32);
void func_L01_003438C0(u8 *a0) {
    u8 *s0 = *(u8 **)(a0 + 104);
    s32 i = *(s32 *)(s0 + 12);
    if (i != -1) {
        u8 *e = D_001A30B0 + (i << 7);
        if (*(u8 **)(e + 220) == a0 && e[208] != 0) {
            func_003A4F28(i);
        }
    }
    *(s32 *)(s0 + 12) = -1;
}
/* localdecomp:end func_L01_003438C0 */

/* localdecomp:start func_L01_00343928 */
extern u8 *D_001D52FC;
extern s32 D_L01_00278BB0[];
extern void func_L01_004C7438(void *out, void *in, s32 a, s32 b, f32 c, f32 d, f32 e, f32 f);
extern s32 func_L01_004C7A18(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern s32 func_0038CAD0(void *);
extern void func_003A52A0(s32, s32, void *);
extern s32 func_L01_005118D0(s32, s32);
extern s32 func_L01_005119E0(s32);
extern void func_L01_004EA7D8(s32);
extern void func_L01_004EAA80(void);
extern void func_L01_0032F8E8(void *, void *, void *);
extern void func_L01_00343BA0(u8 *);
extern void func_L01_00404A10_00343928(void (*)(u8 *), u8 *);

void func_L01_00343928(u8 *owner) {
    f32 origin[4];
    f32 target[4];
    u8 *context = *(u8 **)(owner + 0x68);
    s32 allowed;
    u8 *base;
    u8 *base2;

    func_003C2F58((s32)owner, 0, origin);
    func_L01_004C7438(target,origin, 0, 0, 1.5f, 11.0f, 0.3f, 0.0044f);
    allowed = 1;
    *(s32 *)(context + 0x24) = func_L01_004C7A18(0.0044f, origin, target, context, context + 0x10, owner, 0, 0);

    base = D_001A4BE0;
    if (*(s32 *)(base +0x25C4) == 29) {
        if (!func_0038CAD0(base +0x28BC))
            allowed = 0;
    } else {
        *(s32 *)(base +0x28BC) = 33;
    }

    switch (owner[0x20]) {
    case 0:
        owner[0x20] = 1;
        *(s32 *)(context + 0x24) = 0;
        /* Fall through. */
    case 1:
        base2 = D_001A4BE0;
        if ((*(s32 *)(D_001D52FC + 0x1A4) & *(s32 *)(base2 + 0x1210)) && !base2[0x25ED] && allowed && D_L01_00278BB0[0] < 6) {
            if (func_L01_005118D0(-1, 1)) {
                func_L01_004EA7D8(-1);
                owner[0x20] = 2;
                *(s32 *)(context + 0x20) = 17;
            } else {
                func_003A52A0(2, 0, owner);
            }
        } else if (!(func_L01_005119E0(-1) && D_L01_00278BB0[0] < 7)) {
            u8 *base3 = D_001A4BE0;
            if (*(s32 *)(D_001D52FC + 0x1A4) & *(s32 *)(base3 + 0x1210)) {
                func_003A52A0(2, 0, owner);
            }
        }
        break;
    case 2:
        if (func_0038CAD0(context + 0x20)) {
            func_003A52A0(0, 0, owner);
            func_L01_0032F8E8(owner, origin, target);
            func_L01_004EAA80();
            owner[0x20] = 3;
            *(s32 *)(context + 0x20) = 8;
        }
        break;
    case 3:
        if (func_0038CAD0(context + 0x20))
            owner[0x20] = 1;
        break;
    }
    func_L01_00404A10_00343928(func_L01_00343BA0, owner);
}
/* localdecomp:end func_L01_00343928 */

/* localdecomp:start func_L01_00343BA0 */
extern void func_L01_004C70A8(u8 *, u8 *, s32, s32, float);
void func_L01_00343BA0(u8 *a0) {
    u8 *p = *(u8 **)(a0 + 104);
    if (*(s32 *)(p + 36) != 0) {
        func_L01_004C70A8(p, p + 16, 0, 1, 1.0f);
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
    f32 unk_74;           /* 0x74 */
    u8 rgba[4];           /* 0x78 */
    u8 search;            /* 0x7C */
    u8 trail_timer;       /* 0x7D */
    u16 life;             /* 0x7E */
    u8 weave;             /* 0x80 */
    u8 unk_81;            /* 0x81 */
    u8 pad82[2];
    f32 weave_phase;      /* 0x84 */
    f32 weave_rate;       /* 0x88 */
} Missile_00343BD8;
typedef struct { s32 v[2]; } Tex_00343BD8;
typedef struct { vu0_v4 dir; u8 *source; s32 w14; u8 b18; u8 b19; u16 h1A; f32 f1C; s32 w20; } Hit_00343BD8;
typedef union {
    struct { vu0_v4 a; vu0_v4 aim; vu0_v4 dir; } v;
    struct { vu0_v4 a; Hit_00343BD8 hit; } h;
    struct { vu0_v4 a; Tex_00343BD8 pair; } t;
} Info_00343BD8;
extern s32 D_L01_001D673C;
extern s32 D_L01_001D6740;
extern vu0_q D_001A4C60;
extern s32 D_L01_001DAFEC;
extern u8 *D_L01_001EAA18[];
extern u8 D_L01_001EAA30[];
extern s32 D_001A71A0[];
extern s16 D_001A4F48[];
extern Tex_00343BD8 D_L01_001DD2A0 __attribute__((section(".data")));
extern u8 D_001A4BE0[];
typedef struct { u8 pad[0x25C0]; u8 *player; } Hero_00343BD8;
extern u8 *D_L01_001EEA80[];
extern s32 func_0013D3E0(void);
extern void func_L01_004C84D8(s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_0038D890(void *, void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_0038CAD0(void *);
extern void func_L01_004CAB30(void *, void *);
extern void func_L01_004CAC40(void *, void *);
extern s32 func_003D4D00(void *, s32, f32, void *, s32);
extern s32 func_L01_004C8258(s32, u8 *);
extern void func_L01_004C81F0(s32, u8 *, s32);
extern s32 func_L01_003FB640(f32, void *, s32, u8 *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_00446760(void *, void *, s32, void *, f32);
extern void func_L01_00446978(void *, void *);
extern void func_L01_0034C9F0(u8 *, s32, u8 *);
extern void func_003A52A0(s32, s32, void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_0044BB30(void *, void *, s32, f32, f32);
extern void func_L01_00451290(void *, void *, s32);
extern void func_L01_004512E8(void *, void *);
extern u8 *func_00382348(void *);
extern void func_L01_0044C3C0(void *, void *, void *, void *, void *, s32, f32, f32, f32, f32);
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_L01_004CB2D8(void);
extern u8 *func_L01_00473268(u8 *, u8 *, s32, s32, s32, f32);
extern void func_L01_004C8668(s32);
extern void func_L01_004C8598(s32);
extern void func_L01_004C8688(s32, void *, s32);
extern void func_L01_00404A10(void (*)(void *), void *);
extern void func_L01_00344C78(char *);

void func_L01_00343BD8(u8 *self) {
    Missile_00343BD8 *v = *(Missile_00343BD8 **)(self + 0x68);
    vu0_v4 oldpos;
    vu0_v4 vA0 = { 0.0f, 0.0f, 1.0f, 0.0f };
    vu0_v4 vB0 = { -0.3f };
    vu0_v4 tmpC0;
    Info_00343BD8 info;
    s32 tmp110, tmp114, tmp118;
    s32 k, hit, flag;
    f32 d, len, travelled;

    vB0.w = 1.0f;
    func_L01_004C84D8((s32)self);
    *(u16 *)(self + 0x96) += 1;
    switch (self[0x20]) {
    case 0: {
        s32 r;
        self[0x20] = 1;
        r = func_0013D3E0();
        v->phase64 = 0.0f;
        v->light = r % 2;
        func_0038CF68(self + 0xC0, v, 1.0f);
        func_0038CE90(self + 0xD0, self + 0xC0, &vA0);
        func_0038CF68(self + 0xD0, self + 0xD0, 1.0f);
        func_0038CE90(self + 0xE0, self + 0xD0, self + 0xC0);
        func_0038D000(&vB0, &vB0, self + 0xC0);
        func_L01_004CAB30(self + 0x10, self + 0x10);
        func_L01_004CAC40(v, v);
        vec_add_ab(&vB0, &vB0, self + 0x10);
        func_0038CF68(&tmpC0, &vB0, 0.01f);
        v->trail[0] = vB0;
        for (k = 1; k < 4; k++) {
            vec_add_ab(&v->trail[k], &v->trail[k - 1], &tmpC0);
        }
        v->trail_timer = 2;
    }
    case 1:
    /* 343D7C: per-frame update */
    v->phase64 = v->phase64 - 0.1f;
    if (v->phase64 <= -8.0f) {
        v->phase64 = v->phase64 + 8.0f;
    }
    if (v->target != 0) {
        if (v->search == 0) {
            if ((s8)v->target[0x20] < 0 || *(s32 *)(v->target + 0x98) == 0 || v->target == self) {
                v->target = 0;
            }
            if (v->target == 0) {
                s32 cnt, i;
                if (v->weave != 0 && *(u16 *)(self + 0x96) >= 0x33) {
                    cnt = func_003D4D00(self + 0x10, 0, 30.0f, self, 0);
                } else {
                    cnt = func_003D4D00(self + 0x10, 0, 15.0f, self, 0);
                }
                for (i = 0; i < cnt; i++) {
                    u8 *obj = D_L01_001EEA80[i];
                    s16 cls;
                    if (!(*(u16 *)(obj + 0x34) & 0x1000)) {
                        continue;
                    }
                    cls = *(s16 *)(obj + 0xAA);
                    if (cls == 0xA7E || cls == 0x1ADA || cls == 0 || cls == 0x1853) {
                        continue;
                    }
                    if (obj == ((Hero_00343BD8 *)D_001A4BE0)->player) {
                        continue;
                    }
                    if ((*(u8 **)(obj + 0x24))[0x46] != 5) {
                        continue;
                    }
                    if (func_L01_004C8258((s32)((Hero_00343BD8 *)D_001A4BE0)->player, obj) != 0) {
                        func_L01_004C81F0((s32)((Hero_00343BD8 *)D_001A4BE0)->player, obj, 0xC8);
                        v->target = obj;
                        break;
                    }
                }
            }
        }
    }
    oldpos = *(vu0_v4 *)(self + 0x10);
    func_0038CF68(self + 0xC0, v, 1.0f);
    func_0038CE90(self + 0xD0, self + 0xC0, &vA0);
    func_0038CF68(self + 0xD0, self + 0xD0, 1.0f);
    func_0038CE90(self + 0xE0, self + 0xD0, self + 0xC0);
    if (v->weave != 0) {
        f32 k1 = 0.017453292f;
        len = func_0038CEA8(v);
        info.v.a = *(vu0_v4 *)(self + 0xC0);
        v->weave_phase = func_0038DAB8(v->weave_phase, v->weave_rate * k1);
        func_0038D890(v, &info.v.a, self + 0xD0, v->weave_phase * k1);
        func_0038D890(v, v, self + 0xE0, v->weave_phase * k1);
        func_0038CF68(v, v, len);
    }
    vec_add_ba(self + 0x10, self + 0x10, v);
    tmp110 = v->life;
    if (func_0038CAD0(&tmp110) != 0) {
        self[0x20] = 2;
        *(u16 *)(self + 0x34) |= 0x41;
    }
    v->life = (u16)tmp110;
    if (*(f32 *)(self + 0x10) < 2.0f || *(f32 *)(self + 0x10) > 1021.0f
        || *(f32 *)(self + 0x14) < 2.0f || *(f32 *)(self + 0x14) > 1021.0f
        || *(f32 *)(self + 0x18) < 2.0f || *(f32 *)(self + 0x18) > 1021.0f) {
        self[0x20] = 2;
        *(vu0_v4 *)(self + 0x10) = oldpos;
        *(u16 *)(self + 0x34) |= 0x41;
    }
    vB0.x = -0.3f; vB0.y = 0.0f; vB0.z = 0.0f; vB0.w = 1.0f;
    func_0038D000(&vB0, &vB0, self + 0xC0);
    vec_add_ab(&vB0, &vB0, self + 0x10);
    func_L01_004CAB30(&vB0, &vB0);
    *(f32 *)(self + 0xD4) *= 0.5f;
    *(f32 *)(self + 0xE8) *= 0.5f;
    hit = 0;
    if (v->weave != 0) {
        if (*(u16 *)(self + 0x96) >= 0xD) {
            if (func_L01_003FB640(0.25f, self + 0x10, 0x10, self) != 0) {
                hit = 1;
            } else {
                hit = func_003D3CB0(&oldpos, self + 0x10, 0x10, self, 0) != 0;
            }
            if (hit && D_L01_001EAA18[0] != 0) {
                u16 hc = *(u16 *)(D_L01_001EAA18[0] + 0xAA);
                s16 cls;
                /* FAKEMATCH: cls is a second name of hc (s16), so the last three tests use the sign-extended class as retail */
                if (hc == 0x1366 || hc == 0x1367 || (cls = hc) == 0x1ADA || cls == 0 || cls == 0x1853) {
                    hit = 0;
                }
            }
        }
    } else {
        if (func_L01_003FB640(0.25f, self + 0x10, 0x10, self) != 0) {
            hit = 1;
        } else {
            hit = func_003D3CB0(&oldpos, self + 0x10, 0x10, self, 0) != 0;
        }
        if (hit && D_L01_001EAA18[0] != 0) {
            u16 hc = *(u16 *)(D_L01_001EAA18[0] + 0xAA);
            s16 cls;
            /* FAKEMATCH: cls is a second name of hc (s16), so the last three tests use the sign-extended class as retail */
            if (hc == 0x1366 || hc == 0x1367 || (cls = hc) == 0x1ADA || cls == 0 || cls == 0x1853) {
                hit = 0;
            }
        }
    }
    if (hit) {
        s32 cnt, i;
        cnt = func_003D4D00(self + 0x10, 0, 1.0f, self, 0);
        for (i = 0; i < cnt; i++) {
            u16 fl = *(u16 *)(D_L01_001EEA80[i] + 0x34);
            s16 cls;
            f32 dmg;
            if (!(fl & 0x1000)) {
                if (!(fl & 0x4000)) {
                    continue;
                }
                cls = *(s16 *)(D_L01_001EEA80[i] + 0xAA);
                if (cls == 0x1ADA || cls == 0 || cls == 0x1853) {
                    continue;
                }
            }
            dmg = v->unk_74;
            if (v->weave != 0) {
                func_L01_00446760(&info.h.hit, *(void **)(self + 0xB8), 0x110000, v, dmg);
            } else if (v->unk_81 != 0) {
                func_L01_00446760(&info.h.hit, *(void **)(self + 0xB8), 0x110000, v, dmg);
            } else {
                func_L01_00446760(&info.h.hit, self, 0x110000, v, dmg);
            }
            info.h.hit.b18 = 5;
            info.h.hit.b19 = 3;
            info.h.hit.h1A = *(u16 *)(self + 0xAA);
            func_L01_00446978(D_L01_001EEA80[i], &info.h.hit);
            if (v->weave == 0) {
                func_L01_0034C9F0(D_L01_001EEA80[i], 0xA2, *(u8 **)(self + 0xB8));
            }
        }
        if (v->weave != 0) {
            func_003A52A0(0, 0, self);
            func_L01_003303B8(D_L01_001EAA30, 0, 1, 1, 1, 1, 1, 0, 0.4f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        } else {
            func_L01_0044BB30(self, D_L01_001EAA30, 0, 1.0f, 13.0f);
        }
        self[0x20] = 2;
        *(u16 *)(self + 0x34) |= 0x41;
    }
    /* 3444C0: speed and steering */
    {
        f32 s;
        if (v->max_speed < v->speed) {
            s = v->max_speed * 0.020000001f;
        } else {
            s = v->speed * 0.020000001f;
        }
        func_0038CF68(v, v, s);
    }
    v->speed = v->speed + v->accel * 1.44f;
    if (v->target != 0) {
        u8 *r = func_00382348(v->target);
        func_L01_00451290(v->target, &info.v.a, 1);
        /* FAKEMATCH: extra temporary; the snapshot of D_L01_001D673C only changes gcse's table size */
        flag = D_L01_001D673C;
        if (r != 0 && flag == 0) {
            func_0038CE20(&info.v.aim, v->target + 0xE0, *(f32 *)(r + 0x10));
            vec_add_ab(&info.v.aim, &info.v.aim, v->target + 0x10);
        } else if (flag != 0) {
            func_L01_004512E8(self, &info.v.dir);
            func_0038CF68(&info.v.dir, &info.v.dir, 1.0f);
            vec_add_ab(&info.v.aim, &info.v.dir, v->target + 0x10);
        } else {
            info.v.aim = *(vu0_v4 *)(v->target + 0x10);
        }
        d = func_0038CF00(self + 0x10, &info.v.aim);
        if (v->rgba[3] != 0) {
            if (d < 1.5f) {
                d = 0.0f;
            }
        } else if (d < 0.25f) {
            d = 0.0f;
        }
        if (D_L01_001D673C == 0 && D_L01_001D6740 == 0 && D_001A4F48[0] == 0) {
            info.v.aim.y += func_0038D0B0(v->wander_b) * (d * 0.749f > 0.749f ? 0.749f : d * 0.749f);
            info.v.aim.x -= func_0038D098(v->wander_b) * (d * 0.751f > 0.751f ? 0.751f : d * 0.751f);
            info.v.aim.z += (func_0038D0B0(v->wander_a) + 1.0f) * (d * 0.5f > 0.5f ? 0.5f : d * 0.5f);
        }
        if (v->rgba[3] != 0) {
            func_L01_0044C3C0(self + 0x10, v, &info.v.aim, &v->unk_54, &info.v.a, 0, 0.036000002f, 0.24000001f, 0.0f, 1.0f);
        } else {
            func_L01_0044C3C0(self + 0x10, v, &info.v.aim, &v->unk_54, &info.v.a, 0, 0.036000002f, 0.24000001f, 0.0f, 0.25f);
        }
    }
    travelled = func_0038CF00(self + 0x10, &oldpos);
    info.v.a.w = -1.0f;
    tmp114 = v->rgba[2];
    if (func_0038CAD0(&tmp114) != 0 || v->rgba[2] == 0) {
        info.t.pair = D_L01_001DD2A0;
        if (!(v->weave != 0 && func_L01_0040E548(self + 0x10, &D_001A4C60) > 900.0f) && func_L01_004CB2D8() == 0) {
            func_L01_00473268(self, (u8 *)&info.v.a, info.t.pair.v[v->light % 2], v->rgba[0], v->rgba[1], travelled * 0.5f);
        }
        v->light = v->light + 1;
    }
    v->rgba[2] = (u8)tmp114;
    v->wander_b = func_0038DAB8(v->wander_b, func_003824E0(0.01f, 0.1f));
    v->wander_a = func_0038DB00(v->wander_a, func_003824E0(0.025f, 0.25f));
    tmp118 = v->trail_timer;
    if (D_L01_001DAFEC != 0) {
        for (k = 3; k > 0; k--) {
            vu0_v4 *p = &v->trail[k];
            p[0] = p[-1];
            func_L01_004CAB30(p, p);
        }
        v->trail[0] = vB0;
    } else if (func_0038CAD0(&tmp118) != 0) {
        for (k = 3; k > 0; k--) {
            v->trail[k] = v->trail[k - 1];
        }
        v->trail[0] = vB0;
        tmp118 = 2;
    }
    v->trail_timer = (u8)tmp118;
    break;
    case 2:
        func_L01_004C8668(v->light_h);
        func_L01_004C8598(D_001A71A0[0]);
        func_003C2880((void *)self);
        return;
    }
    if (self != 0 && self[0x20] != 0xFE && self[0x20] != 0xFD) {
        func_L01_004CAB30(self + 0x10, self + 0x10);
        func_L01_004CAC40(v, v);
        func_L01_004C8688(v->light_h, v, 0);
    }
    func_L01_00404A10((void (*)(void *))func_L01_00344C78, self);
}
/* localdecomp:end func_L01_00343BD8 */

/* localdecomp:start func_L01_00344A40 */
void func_L01_00344A40(u8 *a) {
    a[32] = 2;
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

void func_L01_00344A58(void) {
    s32 i;
    for (i = 299; i >= 0; i--) {
        D_L01_002797C0[i].w48 = 0;
    }
}
/* localdecomp:end func_L01_00344A58 */
