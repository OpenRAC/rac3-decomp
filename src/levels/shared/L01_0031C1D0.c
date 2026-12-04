#include "common.h"

typedef struct {
    u8 pad[104];
    s32 f68;
} Moby_0031BEF0;
typedef struct {
    u8 pad0[0x24];
    u8 *x24;
    u8 pad28[0xC];
    u16 h34;
} T_31DB28;
typedef struct {
    u8 pad0[0x18];
    u8 b18;
    u8 b19;
    s16 h1A;
    u8 pad1C[0x14];
} H_31DB28;
typedef struct {
    u8 pad0[0x6C];
    f32 f6C;
    u8 pad70[0x80];
} G_31DB28;
typedef struct {
    u8 pad0[0x18];
    T_31DB28 *x18;
} D_31DB28;
typedef struct { u8 b[320]; } E320_321CB8;
typedef struct { u8 b[160]; } E160_321CB8;
typedef struct { u8 x0; u8 x1; u8 pad[238]; } E240_321CB8;
typedef struct { u8 pad[80]; s32 idx; } Sub_00322E00;
typedef struct { u8 pad[104]; Sub_00322E00 *sub; } Moby_00322E00;

/* localdecomp:start func_L01_0031C1D0 */
typedef int Q_0031C1D0 __attribute__((mode(TI)));
typedef struct {
    s32 life;
    f32 reciprocal;
    s32 elapsed;
    s32 unused;
    f32 x, y, z, w;
    s32 a, b, c, d;
    f32 velocity[3];
    s32 e;
} P_0031C1D0;
typedef struct {
    u8 pad0[0x10];
    Q_0031C1D0 pos;
    u8 state;
    u8 pad21[0xF];
    u8 opacity;
    u8 enabled;
    u16 alpha;
    u16 flags;
    u8 pad36[0x32];
    P_0031C1D0 *p;
} M_0031C1D0;
static __inline__ void copy_0031C1D0(f32 *d, f32 *s) {
    d[0] = s[0]; d[1] = s[1]; d[2] = s[2];
}
u8 *func_L01_0031C1D0(Q_0031C1D0 *pos, f32 *velocity, s32 life,
                      s32 a, s32 b, s32 c, s32 d, s32 e,
                      f32 x, f32 y, f32 z, f32 w) {
    extern u8 *func_003C24B0(s32, s32);
    extern void (func_L01_00404A10_0031C1D0)(void *, void *);
    extern void func_L01_0031C398();
    u8 *m = func_003C24B0(0xDC1, 128);
    P_0031C1D0 *p;
    M_0031C1D0 *mob = (M_0031C1D0 *)m;
    if (m != 0) {
        mob->opacity = 255;
        mob->alpha = 255;
        mob->enabled = 1;
        mob->flags |= 0x41;
        mob->state = 0;
        p = mob->p;
        mob->pos = *pos;
        copy_0031C1D0(p->velocity, velocity);
        p->w = w;
        p->reciprocal = 1.0f / life;
        p->a = a;
        p->b = b;
        p->c = c;
        p->d = d;
        p->e = e;
        p->x = x;
        p->y = y;
        p->z = z;
        p->life = life;
        p->elapsed = 0;
        (func_L01_00404A10_0031C1D0)(func_L01_0031C398, m);
    }
    return m;
}
/* localdecomp:end func_L01_0031C1D0 */

/* localdecomp:start func_L01_0031C348 */

extern s32 func_0038CAD0(s32);
extern void func_003C2880(Moby_0031BEF0 *);
extern void func_L01_00404A10_0031C348(void *, Moby_0031BEF0 *);
extern void func_L01_0031C398();

void func_L01_0031C348(Moby_0031BEF0 *m) {
    if (func_0038CAD0(m->f68)) {
        func_003C2880(m);
    } else {
        func_L01_00404A10_0031C348(func_L01_0031C398, m);
    }
}
/* localdecomp:end func_L01_0031C348 */

/* localdecomp:start func_L01_0031C398 */
#include "vu0.h"
typedef struct { s32 ticks; float rate,scroll,pad; float scale[4]; u32 colors[4]; float start[3]; u32 endcolor; } State_0031C398;
extern vu0_v4 D_L01_001E29C0;
void func_L01_0031C398(u8 *m) {
    extern f32 func_0038D0B0(f32);
    extern void func_003D93B0(void *, s32, s32, s32);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038CE90(float *, float *, float *);
    extern void func_0038CF68(f32 *, s32, f32);
    extern void func_003D2DA0_0031C398(void *, s32, s32);
    float start[4] __attribute__((aligned(16)));
    vu0_v4 pos;
    struct { vu0_v4 v[4]; u32 color[4]; float uv[8]; u8 pad[32]; } draw;
    vu0_v4 camera, delta, midpoint, width;
    State_0031C398 *s = *(State_0031C398 **)(m + 0x68);
    float fade;
    u32 alpha, color;
    float *origin=s->start;
    int i;
    start[0] = origin[0];
    start[1] = origin[1];
    start[2] = origin[2];
    start[3] = 0;
    *(vu0_q *)&pos = *(vu0_q *)(m + 0x10);
    fade = (float)s->ticks * s->rate;
    fade = func_0038D0B0(fade * 3.1415927f);
    func_003D93B0(&draw, 23, 0, 128);
    alpha = (int)(fade * 128.0f) << 24;
    draw.color[0]=draw.color[1]=draw.color[2]=draw.color[3]=s->colors[0] | alpha;
    draw.color[2]=draw.color[3]=s->colors[1] | alpha;
    draw.uv[0]=0; draw.uv[1]=0; draw.uv[2]=0; draw.uv[3]=1;
    draw.uv[4]=1; draw.uv[5]=0; draw.uv[6]=1; draw.uv[7]=1;
    for (i=0;i<4;i++) {
        draw.uv[i*2] -= s->scroll;
        if (draw.uv[i*2] <= 7.0f) draw.uv[i*2] += 7.0f;
    }
    s->scroll -= 0.1f;
    if (s->scroll <= 4.0f) s->scroll += 4.0f;
    vec_sub_ab((vu0_v4 *)(&camera), (vu0_v4 *)(&pos), (vu0_v4 *)(&D_L01_001E29C0));
    vec_sub_ba((vu0_v4 *)(&delta), (vu0_v4 *)(start), (vu0_v4 *)(&pos));
    func_0038CE20(&delta,&delta,0.5f);
    vec_add_ba((vu0_v4 *)(&midpoint), (vu0_v4 *)(&pos), (vu0_v4 *)(&delta));
    func_0038CE90((float *)&width,(float *)&camera,(float *)&delta);
    func_0038CF68((float *)&width,(s32)&width,s->scale[0]);
    vec_add_ba((vu0_v4 *)(&draw.v[0]), (vu0_v4 *)(&pos), (vu0_v4 *)(&width));
    vec_sub_ba((vu0_v4 *)(&draw.v[1]), (vu0_v4 *)(&pos), (vu0_v4 *)(&width));
    func_0038CF68((float *)&width,(s32)&width,s->scale[1]);
    vec_add_ba((vu0_v4 *)(&draw.v[2]), (vu0_v4 *)(&midpoint), (vu0_v4 *)(&width));
    vec_sub_ba((vu0_v4 *)(&draw.v[3]), (vu0_v4 *)(&midpoint), (vu0_v4 *)(&width));
    func_003D2DA0_0031C398(&draw,0,0);
    draw.color[0]=draw.color[2]; draw.color[1]=draw.color[3];
    draw.color[2]=draw.color[3]=s->colors[2];
    *(vu0_q *)&draw.v[0]=*(vu0_q *)&draw.v[2];
    *(vu0_q *)&draw.v[1]=*(vu0_q *)&draw.v[3];
    vec_add_ba((vu0_v4 *)(&draw.v[2]), (vu0_v4 *)(&draw.v[2]), (vu0_v4 *)(&delta));
    vec_add_ab((vu0_v4 *)(&draw.v[3]), (vu0_v4 *)(&draw.v[3]), (vu0_v4 *)(&delta));
    func_003D2DA0_0031C398(&draw,0,0);
    func_003D93B0(&draw,14,1,128);
    color=s->colors[3] | ((int)(fade*64.0f)<<24);
    draw.color[0]=draw.color[1]=draw.color[2]=draw.color[3]=color;
    draw.uv[0]=0; draw.uv[1]=0; draw.uv[2]=0; draw.uv[3]=1;
    draw.uv[4]=1; draw.uv[5]=0; draw.uv[6]=1; draw.uv[7]=1;
    draw.color[2]=draw.color[3]=s->endcolor;
    func_0038CF68((float *)&width,(s32)&width,s->scale[2]);
    vec_add_ba((vu0_v4 *)(&draw.v[0]), (vu0_v4 *)(&pos), (vu0_v4 *)(&width));
    vec_sub_ba((vu0_v4 *)(&draw.v[1]), (vu0_v4 *)(&pos), (vu0_v4 *)(&width));
    vec_add_ab((vu0_v4 *)(&midpoint), (vu0_v4 *)(&pos), (vu0_v4 *)(&delta));
    vec_add_ba((vu0_v4 *)(&midpoint), (vu0_v4 *)(&midpoint), (vu0_v4 *)(&delta));
    func_0038CF68((float *)&width,(s32)&width,s->scale[3]);
    vec_add_ba((vu0_v4 *)(&draw.v[2]), (vu0_v4 *)(&midpoint), (vu0_v4 *)(&width));
    vec_sub_ab((vu0_v4 *)(&draw.v[3]), (vu0_v4 *)(&midpoint), (vu0_v4 *)(&width));
    func_003D2DA0_0031C398(&draw,0,0);
}
/* localdecomp:end func_L01_0031C398 */

/* localdecomp:start func_L01_0031C770 */
void func_L01_0031C770(u8 *a0, u8 *a1, s8 *a2, s32 a3);

#define CHK(m) ((m) != 0 && *(u8 **)((m) + 36) != 0 && (*(u8 **)((m) + 36))[70] == 18)

void func_L01_0031C770(u8 *a0, u8 *a1, s8 *a2, s32 a3) {
    if (a1 == 0) {
        return;
    }
    if (*(s16 *)(a1 + 170) == 5669 && *(u8 **)(a1 + 104) != 0 && *(u8 **)(*(u8 **)(a1 + 104) + 1004) != 0) {
        func_L01_0031C770(a0, *(u8 **)(*(u8 **)(a1 + 104) + 1004), a2, a3);
    }
    if (a3 != 0) {
        if (a2[120] > 0) {
            *(u16 *)(a1 + 52) &= ~2;
        } else if (a2[120] < 0) {
            *(u16 *)(a1 + 52) |= 2;
        }
        if (a2[121] > 0 && !CHK(a1)) {
            a1[49] = 1;
            *(u16 *)(a1 + 52) &= ~1;
        } else if (a2[121] < 0 && !CHK(a1)) {
            a1[49] = 0;
            *(u16 *)(a1 + 52) |= 1;
        }
        if (a2[123] > 0 && *(u8 **)(a1 + 36) != 0) {
            *(s32 *)(a1 + 152) = *(s32 *)(*(u8 **)(a1 + 36) + 16);
        } else if (a2[123] < 0 && *(u8 **)(a1 + 36) != 0) {
            *(s32 *)(a1 + 152) = 0;
        }
        if (a2[124] != 0) {
            *(u16 *)(a0 + 52) |= 2;
        }
    } else {
        if (a2[120] > 0 && !CHK(a1)) {
            *(u16 *)(a1 + 52) |= 2;
        } else if (a2[120] < 0 && !CHK(a1)) {
            *(u16 *)(a1 + 52) &= ~2;
        }
        if (a2[121] > 0 && !CHK(a1)) {
            a1[49] = 0;
            *(u16 *)(a1 + 52) |= 1;
        } else if (a2[121] < 0 && !CHK(a1)) {
            a1[49] = 1;
            *(u16 *)(a1 + 52) &= ~1;
        }
        if (a2[123] > 0) {
            *(s32 *)(a1 + 152) = 0;
        } else if (a2[123] < 0) {
            *(s32 *)(a1 + 152) = *(s32 *)(*(u8 **)(a1 + 36) + 16);
        }
    }
}
/* localdecomp:end func_L01_0031C770 */

/* localdecomp:start func_L01_0031CA18 */
extern void func_L01_0031C770(u8 *a0, u8 *a1, s8 *a2, s32 a3);
extern short *D_L01_0021DE20[];
extern int D_L01_001E001C;

void func_L01_0031CA18(void *a0, void *a1, int a2, void *a3) {
    short *p = D_L01_0021DE20[a2];

    if (p != 0) {
        do {
            ((void (*)(void *, int, void *, void *))func_L01_0031C770)(a0, D_L01_001E001C + ((*p & 0x7FFF) << 8), a1, a3);
        } while (*p++ >= 0);
    }
}
/* localdecomp:end func_L01_0031CA18 */

/* localdecomp:start func_L01_0031CAA8 */
#include "vu0.h"
extern vu0_v4 D_001A4C60;
extern s32 func_L01_00456500(vu0_v4 *, s32);

void func_L01_0031CAA8(u8 *a0) {
    u8 *s = *(u8 **)(a0 + 0x68);
    vu0_v4 v;
    s32 flag;
    s32 i;
    s32 *p;

    a0[0x30] = 0xFF;
    flag = 0;
    if (((s8 *)s)[0x7A] != 0) {
        v = D_L01_001E29C0;
    } else {
        v = D_001A4C60;
    }
    if (a0[0x95] == 0) {
        for (i = 0; i < 4; i++) {
            if (((s32 *)s)[i] != -1 && func_L01_00456500(&v, ((s32 *)s)[i])) break;
        }
        if (i < 4) goto found;
    } else if (a0[0x95] == 1) {
found:
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        if (a0[0xBC] == 0) goto doit;
    } else {
        if (a0[0xBC] != 0) goto doit;
    }
    if (a0[0x20] != 0) return;
doit:
    if (flag) {
        a0[0xBC] = 1;
    } else {
        a0[0xBC] = 0;
    }
    a0[0x20] = a0[0xBC] + 1;
    for (i = 0; i < 13; i++) {
        p = (s32 *)(s + 0x10);
        if (p[i] != -1) {
            func_L01_0031CA18(a0, s, p[i], (void *)flag);
        }
    }
    p = (s32 *)(s + 0x44);
    for (i = 0; i < 13; i++, p++) {
        if (*p != -1) {
            func_L01_0031C770(a0, (u8 *)(D_L01_001E001C + (*p << 8)), (s8 *)s, flag);
        }
    }
}
/* localdecomp:end func_L01_0031CAA8 */

/* localdecomp:start func_L01_0031CC48 */
extern void func_003C2880(Moby_0031BEF0 *);
extern s32 func_L01_003F7EE8(u8 *a0);
extern void func_L01_004450F0(u8 *a0, s32 a1, s32 a2);
void func_L01_0031CC48(u8 *a0) {
    switch (a0[32]) {
    case 0:
        if (func_L01_003F7EE8(a0)) {
            func_L01_004450F0(a0, 1, -1);
            *(u16 *)(a0 + 52) |= 0x2000;
        }
        break;
    case 1:
        func_L01_003F7EE8(a0);
        if (a0[35] < 2) {
            ((void (*)(u8 *a0))func_003C2880)(a0);
        } else {
            a0[35] -= 2;
        }
        break;
    }
}
/* localdecomp:end func_L01_0031CC48 */

LINKER_REMNANT("asm/levels", func_L01_0031CCE0);

/* localdecomp:start func_L01_0031CCE8 */
typedef struct {
 u8 pad0[0xBD8]; u8 *lockTarget;
 u8 padBDC[0x1210-0xBDC]; s32 fireButton;
 u8 pad1214[0x1220-0x1214]; s32 handTicks;
 u8 pad1224[0x1430-0x1224]; u8 *target;
 u8 pad1434[0x16B0-0x1434]; s32 f16B0;
 u8 pad16B4[0x16D4-0x16B4]; s32 f16D4; s32 f16D8;
 u8 pad16DC[0x25C0-0x16DC]; u8 *moby; s32 state;
 u8 pad25C8[0x25E9-0x25C8]; u8 firing;
 u8 pad25EA[3]; u8 noFiring;
 u8 pad25EE[0x28BC-0x25EE]; s32 aimingWait;
} Game_0031CCE8;
typedef struct {
 u8 pad0; u8 level; u8 pad2[0x50-2]; f32 cooldown; u8 pad54[0xF0-0x54];
} Weapon_0031CCE8;
extern Game_0031CCE8 D_001A4BE0;
extern u8 D_001425C0[],D_00142A60[];
extern G_31DB28 D_L01_002C5600[];
extern s32 D_L01_001E1790;
extern s32 D_L01_001D6694;
extern u8 *D_001D52FC;
extern u8 D_L01_002AE840[];
/* bouncer_update: the Bouncer's update; func_003A52A0 entry 0 fires, 1 is no ammo, 3 the timer ending with ammo */
void func_L01_0031CCE8(u8 *object) {
    extern s32 func_0038CAD0(s32);
    extern void func_L01_005003D0_0031CCE8(s32,s32);
    extern void func_L01_00444F38(u8 *,s32,s32,s32,s32);
    extern void func_L01_0031D188(u8 *,void *);
    extern f32 *func_00382348(void *);
    extern void func_L01_004C7438(void *,void *,void *,s32,f32,f32,f32,f32);
    extern s32 func_L01_004C7A18(void *,void *,void *,void *,void *,void *,void *,f32);
    extern void func_L01_0040E050(void *);
    extern s32 func_L01_005119E0(s32);
    extern s32 func_003A52A0(s32,s32,u8 *);
    extern void func_L01_004EAA80(void);
    extern void func_L01_005118D0(s32,s32);
    extern void func_L01_0031D218(u8 *,u8 *,u8 *);
    extern void func_L01_0031D1D8(u8 *,s32,s32);
    extern void func_L01_004EA7D8(s32);
    extern s32 func_L01_003F2058(void *,s32);
    extern void func_L01_003F2278(s32,s32);
    extern void func_L01_00404A10_0031CCE8(void *,u8 *);
    extern void func_L01_0031D398(u8 *);
    f32 position[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    u8 *s=*(u8 **)(object+0x68);
    u8 *target;
    f32 *health;
    s32 allowed;
    s32 hadTimer;
    if(!object[0x20]) {
        object[0x20]=1;
        *(s32 *)(s+0x28)=-1;
        *(s32 *)(s+0x20)=0;
        *(s32 *)(s+0x2C)=0;
        D_L01_001E1790=17;
    }
    if(D_001A4BE0.state==1) func_L01_005003D0_0031CCE8(29,1);
    if(((Weapon_0031CCE8 *)D_L01_002C5600)[D_001425C0[0x13]].level>=2) D_00142A60[0x13]|=0x20;
    if(object[0x42]==object[0x43] && (object[0x60]&2)) func_L01_00444F38(object,1,0,2,0);
    func_L01_0031D188(object,position);
    target=0;
    if(D_001A4BE0.target && (D_001A4BE0.target)[0x20]!=0xFE && (D_001A4BE0.target)[0x20]!=0xFD) {
        health=func_00382348(D_001A4BE0.target);
        if(health && *health>0.0f) target=D_001A4BE0.target;
    }
    allowed=1;
    if(D_001A4BE0.state==29) {
        if(!func_0038CAD0((s32)&D_001A4BE0.aimingWait)) allowed=0;
    } else D_001A4BE0.aimingWait=33;
    func_L01_004C7438(velocity,position,target,0,1.6f,10.0f,0.3f,0.0058400002f);
    *(s32 *)(s+0x24)=func_L01_004C7A18(position,velocity,s,s+0x10,object,0,0,0.0058400002f);
    hadTimer=1;
    if(*(f32 *)(s+0x20)<=0.0f) hadTimer=0;
    func_L01_0040E050(s+0x20);
    if(hadTimer && *(f32 *)(s+0x20)<=0.0f) {
        if(func_L01_005119E0(-1)) func_003A52A0(3,0,object);
    }
    if(*(s32 *)(s+0x2C) && func_0038CAD0((s32)(s+0x2C))) func_L01_004EAA80();
    if((*(s32 *)(D_001D52FC+0x1A4) & D_001A4BE0.fireButton) && !func_L01_005119E0(-1)) {
        func_003A52A0(1,0,object);
        D_L01_001E1790=17;
    }
    if(!D_L01_001D6694 && *(f32 *)(s+0x20)==0.0f && !D_001A4BE0.noFiring && object[0x42]<2 &&
       (*(s32 *)(D_001D52FC+0x1A0)&D_001A4BE0.fireButton) && D_001A4BE0.handTicks>=19 && allowed) {
        if(func_L01_005119E0(-1)) {
            func_003A52A0(0,0,object);
            func_L01_005118D0(-1,1);
            func_L01_0031D218(object,(u8 *)position,(u8 *)velocity);
            func_L01_00444F38(object,2,0,2,0);
            func_L01_0031D1D8(object,(s32)position,(s32)velocity);
            func_L01_004EA7D8(-1);
            *(s32 *)(s+0x2C)=13;
            *(s32 *)(s+0x28)=func_L01_003F2058(D_L01_002AE840,0);
        }
        if(!(*(s32 *)(D_001D52FC+0x1A0)&D_001A4BE0.fireButton) || !func_L01_005119E0(-1) || !D_001A4BE0.firing) {
            if(*(s32 *)(s+0x28)>=0) {
                func_L01_003F2278(*(s32 *)(s+0x28),0);
                *(s32 *)(s+0x28)=-1;
            }
        }
        *(f32 *)(s+0x20)=1.0f / ((Weapon_0031CCE8 *)D_L01_002C5600)[D_001425C0[0x13]].cooldown;
    }
    func_L01_00404A10_0031CCE8(func_L01_0031D398,object);
}
/* localdecomp:end func_L01_0031CCE8 */

/* localdecomp:start func_L01_0031D188 */
#include "vu0.h"
extern u8 D_L01_001DC860[8];
__asm__(".extern D_L01_001DC860, 8");
extern void func_0038D000_0031D188(void *, void *, void *);

void func_L01_0031D188(u8 *obj, void *dst) {
    func_0038D000_0031D188(dst, D_L01_001DC860, obj + 0xC0);
    vec_add_ba(dst, dst, obj + 0x10);
}
/* localdecomp:end func_L01_0031D188 */

/* localdecomp:start func_L01_0031D1D8 */
extern u8 *func_L01_0031D3D0(s32, s32, s32);

void func_L01_0031D1D8(u8 *a0, s32 a1, s32 a2) {
    u8 *r = func_L01_0031D3D0(a1, a2, *(s16 *)(a0 + 170) == 0xE9E);
    if (r != 0) {
        *(u8 **)(r + 184) = a0;
    }
}
/* localdecomp:end func_L01_0031D1D8 */

/* localdecomp:start func_L01_0031D218 */
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00443B88(f32 *, f32, f32);
extern u8 *func_L01_004669B0(f32, f32, f32, f32, u8 *, s32, f32 *, u32, s32);
extern void func_0038CF68(f32 *, s32, f32);
extern void func_L01_003006C0(u8 *, u8 *, s32, s32);
extern u8 D_L01_002AE8C0[];

void func_L01_0031D218(u8 *a0, u8 *a1, u8 *a2)
{
    f32 local[4];
    f32 f;
    s32 i;
    u32 v;
    u32 w;
    u32 x;
    u8 *r;

    for (i = 19; i >= 0; i--) {
        func_00382468(2);
        func_00382468(2);
        f = func_003824E0(70000.0f, 150000.0f);
        v = func_00382498(10, 127);
        w = (v << 8) | 0x7f000000U;
        x = (v << 16) | w;
        v = x | v;
        func_L01_00443B88(local, 2.0000004e-05f, 0.008f);
        r = func_L01_004669B0(0.3f, 1.0f, 1.01f, f, a1, 0, local, v, 1);
        if (r != 0) {
            u8 *q = r + 32;

            *(s16 *)(r + 10) = 100;
            *(s32 *)(q + 4) = 2;
            *(u8 *)(q + 10) = 127;
            *(u8 *)(q + 11) = *(u8 *)(r + 10);
        }
    }
    func_0038CF68((f32 *)D_L01_002AE8C0, (s32)a2, 1.5f);
    func_L01_003006C0(D_L01_002AE8C0, a1, 0, 0);
}
/* localdecomp:end func_L01_0031D218 */

/* localdecomp:start func_L01_0031D398 */
extern void func_L01_004C70A8(u8 *, u8 *, s32, s32, float);
void func_L01_0031D398(u8 *a0) {
    u8 *p = *(u8 **)(a0 + 104);
    if (*(s32 *)(p + 36) != 0) {
        func_L01_004C70A8(p, p + 16, 0, 1, 1.0f);
    }
}
/* localdecomp:end func_L01_0031D398 */

/* localdecomp:start func_L01_0031D3D0 */
typedef int Q_0031D3D0 __attribute__((mode(TI)));
__asm__(".extern D_L01_001DC888, 4");
__asm__(".extern D_L01_001DC87C, 4");
extern f32 D_L01_001DC888;
extern f32 D_L01_001DC87C;
u8 *func_L01_0031D3D0(s32 pos, s32 velocity, s32 heavy)
{
    extern u8 *func_003C24B0(s32, s32);
    extern f32 func_00382538(void);
    extern void func_0038D308(u8 *, u8 *);
    extern f32 func_003824E0(f32, f32);
    extern void func_003C4840(f32 *, u8 *, f32);
    extern s32 func_L01_004C85C8(u8 *, s32, f32, f32, f32);
    extern void func_003C7C38(u8 *);
    u8 *m = func_003C24B0(0xE64, 0x80);
    u8 *s;
    f32 angle;
    if (m != 0) {
        m[0x30] = *(u16 *)(m + 0x32) = 0xFF;
        *(u16 *)(m + 0x34) |= 0x100;
        m[0x20] = 0;
        s = *(u8 **)(m + 0x68);
        *(Q_0031D3D0 *)(m + 0x10) = *(Q_0031D3D0 *)pos;
        *(Q_0031D3D0 *)s = *(Q_0031D3D0 *)velocity;
        *(s32 *)(s + 0x2C) = heavy;
        *(s32 *)(s + 0x24) = 0;
        *(s32 *)(s + 0x28) = 12;
        *(f32 *)(m + 0xF0) = func_00382538();
        *(f32 *)(m + 0xF4) = func_00382538();
        *(f32 *)(m + 0xF8) = func_00382538();
        func_0038D308(m + 0xC0, m + 0xF0);
        angle = func_003824E0(0.062831856f, 0.12566371f);
        func_003C4840((f32 *)(s + 0x10), m + 0xD0, angle);
        if (heavy) *(f32 *)(m + 0x2C) *= D_L01_001DC888;
        else *(f32 *)(m + 0x2C) *= D_L01_001DC87C;
        *(s32 *)(s + 0x30) = func_L01_004C85C8(m, 0, 1.0f, 1.0f, 1.0f);
        func_003C7C38(m);
    }
    return m;
}
/* localdecomp:end func_L01_0031D3D0 */

/* localdecomp:start func_L01_0031D510 */
#include "vu0.h"
typedef int Q_0031D510 __attribute__((mode(TI)));
typedef struct { u8 b[8]; } Opt_0031D510;
typedef struct {
    Q_0031D510 start, end, velocity;
    u8 *hit;
    Opt_0031D510 *options;
    s32 mode;
    f32 radius, factor0, factor1;
    s32 flags, unknown;
    s32 out90, out94;
    s32 field98;
    s32 pad9C;
} Move_0031D510;
typedef struct {
    f32 dir[4];
    u8 *owner;
    u32 kind;
    u8 type, flag;
    u16 klass;
    f32 power;
    s32 enabled;
} Dmg_0031D510;
extern Opt_0031D510 D_L01_001DC898[];
extern u8 D_001425C0[];
extern G_31DB28 D_L01_002C5600[];
extern Q_0031D510 D_L01_001EAA30[];
extern T_31DB28 *D_001A71A0[];
extern u8 D_L01_001D66B0[8];
extern s32 D_L01_001D673C[] __attribute__((section(".sdata")));
extern s32 D_L01_001D6740[] __attribute__((section(".sdata")));
extern f32 D_L01_001DC870, D_L01_001DC878, D_L01_001DC880, D_L01_001DC884, D_L01_001DC88C, D_L01_001DC890;
extern s32 D_L01_001DC894;
__asm__(".extern D_L01_001DC870, 4");
__asm__(".extern D_L01_001DC878, 4");
__asm__(".extern D_L01_001DC880, 4");
__asm__(".extern D_L01_001DC884, 4");
__asm__(".extern D_L01_001DC88C, 4");
__asm__(".extern D_L01_001DC890, 4");
__asm__(".extern D_L01_001DC894, 4");
void func_L01_0031D510(u8 *obj) {
    extern void func_003C5180(u8 *, f32 *, s32);
    extern u8 *func_L01_004669B0_0031D510(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern s32 func_L01_004CB2D8(void);
    extern void func_L01_004CAB30(u8 *, u8 *);
    extern void func_L01_004C8688(s32, u8 *, s32);
    extern void func_L01_004C7D40(u8 *, u8 *, f32);
    extern s32 func_0038CAD0(s32);
    extern void func_003C4098(void *, void *, void *, f32);
    extern s32 func_L01_004C7E70(Move_0031D510 *, s32);
    extern s32 func_L01_004CB018(s32);
    extern void func_0038D850(void *, void *, void *);
    extern void func_0038CF68(f32 *, s32, f32);
    extern s32 func_003D4D00(void *, s32, void *, void *, f32);
    extern void func_0038CE90(float *, float *, float *);
    extern f32 func_003824E0(f32, f32);
    extern void func_003C4840(f32 *, u8 *, f32);
    extern s32 func_003A52A0(s32, s32, u8 *);
    extern void func_L01_00451290(u8 *, f32 *, s32);
    extern f32 func_0038CE68(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_L01_0031DB70(u8 *);
    extern void func_003C2880(Moby_0031BEF0 *);
    extern void func_L01_004471A8(u8 *, f32);
    f32 normal[4] __attribute__((aligned(16)));
    f32 a[4] __attribute__((aligned(16)));
    f32 b[4] __attribute__((aligned(16)));
    f32 c[4] __attribute__((aligned(16)));
    Move_0031D510 move;
    Dmg_0031D510 dmg;
    f32 axis[4] __attribute__((aligned(16)));
    f32 along[4] __attribute__((aligned(16)));
    u8 *vars = *(u8 **)(obj + 0x68);
    f32 scale;

    func_003C5180(obj + 0x10, normal, 1);
    if (func_L01_004CB2D8()) {
        func_L01_004CAB30(obj + 0x10, obj + 0x10);
    }
    switch (obj[0x20]) {
    case 0: {
        s32 res;
        f32 radius;
        f32 factor;
        u8 *pos;
        *(Q_0031D510 *)a = *(Q_0031D510 *)(obj + 0x10);
        vec_add_ab(obj + 0x10, obj + 0x10, vars);
        func_L01_004C8688(*(s32 *)(vars + 0x30), vars, 0);
        func_L01_004C7D40(obj + 0x10, vars, 0.0058400002f);
        func_0038CAD0((s32)(vars + 0x28));
        if (*(s32 *)(vars + 0x28) != 0) {
            s32 i;
            for (i = 0; i < 3; i++) {
                s32 life;
                f32 size;
                s32 sign;
                u8 *p;
                *(Q_0031D510 *)c = *(Q_0031D510 *)(obj + 0x10);
                func_003C4098(b, a, c, (f32)i * 0.3333f);
                life = func_00382468(6);
                sign = func_00382468(2);
                size = (f32)*(s32 *)(vars + 0x28) / 42.0f * 65000.0f;
                p = func_L01_004669B0_0031D510((u8 *)b, 0.025f, 1.0f, 1.0f, size + 10000.0f,
                    sign ? -life : life, (f32 *)D_L01_001D66B0, 0x80808080, 1);
                if (p != 0) {
                    u8 *q = p + 0x20;
                    *(s16 *)(p + 0xA) = 42;
                    *(s32 *)(q + 4) = 2;
                    q[0xA] = 0x7F;
                    q[0xB] = p[0xA];
                }
            }
        }
        {
            *(Opt_0031D510 *)b = D_L01_001DC898[0];
            factor = 1.5f;
            if ((f32)*(s32 *)(vars + 0x24) == 3.0f) {
                factor = 0.0f;
            }
            radius = D_L01_001DC880;
            if (*(s32 *)(vars + 0x2C) != 0) {
                radius = D_L01_001DC88C;
            }
            move.start = *(Q_0031D510 *)a;
            move.end = *(Q_0031D510 *)(obj + 0x10);
            move.velocity = *(Q_0031D510 *)vars;
            move.hit = obj;
            move.options = (Opt_0031D510 *)b;
            move.mode = 2;
            move.radius = radius;
            move.factor0 = (D_L01_001DC870 - 1.0f) * 1.2f + 1.0f;
            move.factor1 = factor;
            move.flags = 0;
            move.unknown = 0;
            move.field98 = 0;
            res = func_L01_004C7E70(&move, -1);
            {
                s32 r = func_L01_004CB018(move.out94);
                if (res > 0 && (r == 1 || r == 2)) {
                    func_L01_0031DB70(obj);
                    func_003C2880((Moby_0031BEF0 *)obj);
                    return;
                }
            }
            pos = obj + 0x10;
            *(Q_0031D510 *)pos = move.end;
            *(Q_0031D510 *)vars = move.velocity;
            func_0038D850(obj + 0xC0, obj + 0xC0, vars + 0x10);
            func_0038D850(obj + 0xD0, obj + 0xD0, vars + 0x10);
            func_0038D850(obj + 0xE0, obj + 0xE0, vars + 0x10);
            dmg.kind = 0x01030000;
            dmg.owner = obj;
            dmg.enabled = 1;
            dmg.power = (D_L01_002C5600 + D_001425C0[0x13])->f6C;
            *(Q_0031D510 *)dmg.dir = *(Q_0031D510 *)vars;
            func_0038CF68(dmg.dir, (s32)dmg.dir, 1.0f);
            dmg.dir[3] = 5627.9248046875f;
            dmg.type = 3;
            dmg.klass = *(u16 *)(obj + 0xAA);
            dmg.flag = 1;
            if (func_003D4D00(pos, 1, D_001A71A0[0], &dmg, radius + 0.5f)) {
                func_L01_0031DB70(obj);
                func_003C2880((Moby_0031BEF0 *)obj);
                return;
            }
            if (res > 0) {
                *(Q_0031D510 *)c = *(Q_0031D510 *)vars;
                c[2] = 0.0f;
                func_0038CE90(c, c, normal);
                func_0038CF68(c, (s32)c, 1.0f);
                func_003C4840((f32 *)(vars + 0x10), (u8 *)c, func_003824E0(0.06283185631036758f, 0.12566371262073517f));
                func_003A52A0(1, 0, obj);
                *(s32 *)(vars + 0x24) += 1;
                if (*(s32 *)(vars + 0x24) >= 4) {
                    f32 speed;
                    f32 dot;
                    *(Q_0031D510 *)(obj + 0x10) = D_L01_001EAA30[0];
                    obj[0x20] = 1;
                    speed = D_L01_001DC878 * 0.06283185631036758f;
                    *(s32 *)(vars + 0x20) = (D_L01_001DC894 * 5 + 2) / 6;
                    if (*(s32 *)(vars + 0x2C) != 0) {
                        speed *= D_L01_001DC884;
                    }
                    func_L01_00451290(obj, axis, 1);
                    dot = func_0038CE68(axis, vars);
                    func_0038CE20(along, axis, dot);
                    vec_sub_ab(vars, vars, along);
                    func_0038CF68((f32 *)vars, (s32)vars, speed);
                    *(Q_0031D510 *)(vars + 0x10) = *(Q_0031D510 *)c;
                    *(f32 *)(vars + 0x1C) = 0.06283185631036758f;
                }
            }
        }
        break;
    }
    case 1: {
        f32 drag;
        vec_add_ba(obj + 0x10, obj + 0x10, vars);
        func_003C4840(a, vars + 0x10, *(f32 *)(vars + 0x1C));
        func_0038D850(obj + 0xC0, obj + 0xC0, a);
        func_0038D850(obj + 0xD0, obj + 0xD0, a);
        func_0038D850(obj + 0xE0, obj + 0xE0, a);
        drag = (D_L01_001DC890 - 1.0f) * 1.2f + 1.0f;
        *(f32 *)(vars + 0x1C) *= drag;
        func_0038CE20(vars, vars, drag);
        if (func_0038CAD0((s32)(vars + 0x20))) {
            func_L01_0031DB70(obj);
            func_003C2880((Moby_0031BEF0 *)obj);
            return;
        }
        break;
    }
    case 2:
        func_003C2880((Moby_0031BEF0 *)obj);
        return;
    }
    scale = D_L01_001DC878;
    if (*(s32 *)(vars + 0x2C) != 0) {
        scale *= D_L01_001DC884;
    }
    if (D_L01_001D673C[0] == 0 && D_L01_001D6740[0] == 0) {
        func_L01_004471A8(obj, scale);
    }
    return;
}
/* localdecomp:end func_L01_0031D510 */

/* localdecomp:start func_L01_0031DB60 */
void func_L01_0031DB60(u8 *a) {
    a[32] = 2;
}
/* localdecomp:end func_L01_0031DB60 */

/* localdecomp:start func_L01_0031DB70 */
extern s32 func_003A52A0(s32, s32, u8 *);
extern void func_L01_003303B8(float, u8 *,
                              s32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32,
                              s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                              float, float, float);
extern void func_L01_004C7D98(u8 *, float *);
extern void func_0038CF68(f32 *, s32, f32);
extern void func_0038CE90(float *, float *, float *);
extern float func_00382538(void);
extern float func_003824E0(float, float);
extern void func_00382760(float *, float, float, float);
extern void func_0038D000(float *, float *, float *);
extern u8 *func_L01_0031E788(u8 *, float *, s32, s32, s32);
extern void func_L01_004C8668(s32);
extern s32 D_L01_001DAFEC;
__asm__(".extern D_L01_001DC874, 4");
extern s32 D_L01_001DC874;

void func_L01_0031DB70(u8 *object) {
    int i;
    float basis[3][4];
    float perpendicular[4];
    float direction[4];
    u8 *state = *(u8 **)(object + 0x68);
    u8 *fragment;
    float strength;
    float heading;
    float elevation;
    float speed;
    int j;

    func_003A52A0(0, 0, object);
    strength = 0.7f;
    for (j = 0; j < 2; j++) {
        func_L01_003303B8(strength, object + 0x10, 1, 14, 10, 15, 10, 20, 0,
                          1, 0, 1, 0, 0, 0, 0, D_L01_001DAFEC, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                          0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0.0f, 0.0f, 0.0f);
        strength += 0.3f;
    }
    func_L01_004C7D98(object + 0x10,basis[2]);
    perpendicular[0] = basis[2][2];
    perpendicular[1] = basis[2][2];
    perpendicular[2] = -(basis[2][0] + basis[2][1]);
    func_0038CF68(basis[0], (s32)perpendicular, 1.0f);
    func_0038CE90(basis[1], basis[0], basis[2]);
    basis[0][3] = basis[1][3] = basis[2][3] = 0.0f;
    for (i = 0; i < D_L01_001DC874; i++) {
        heading = func_00382538();
        if (*(s32 *)(state + 0x2C) != 0) {
            elevation = func_003824E0(0.69813168f, 1.30899692f);
            speed = func_003824E0(4.0f, 12.0f) * 0.020000001f;
        } else {
            elevation = func_003824E0(0.87266463f, 1.57079637f);
            speed = func_003824E0(4.0f, 9.0f) * 0.020000001f;
        }
        func_00382760(direction, speed, heading, elevation);
        direction[3] = 0.0f;
        func_0038D000(direction, direction, basis[0]);
        fragment = func_L01_0031E788(object + 0x10,direction, i, *(s32 *)(state + 0x2C), 0);
        if (fragment != 0) *(s32 *)(fragment + 0xB8) = *(s32 *)(object + 0xB8);
    }
    func_L01_004C8668(*(s32 *)(state + 0x30));
}
/* localdecomp:end func_L01_0031DB70 */

/* localdecomp:start func_L01_0031DE80 */
typedef int Q_0031DE80 __attribute__((mode(TI)));
typedef union { Q_0031DE80 q; f32 f[4]; } V_0031DE80;
void func_L01_0031DE80(u8 *obj) {
    extern f32 func_003824E0(f32, f32);
    extern void func_L01_004C7D40(u8 *, u8 *, f32);
    extern void func_L01_004CAB30(u8 *, u8 *);
    extern void func_L01_004C8688(s32, u8 *, s32);
    extern void func_L01_0031DFD8(u8 *, void *);
    extern s32 func_0038DC20(void *, f32);
    extern s32 func_0038CAD0(s32);
    extern void func_L01_004C8668(s32);
    extern void func_003C2880(Moby_0031BEF0 *);
    extern void func_L01_00404A10_0031DE80(void *, u8 *);
    extern void func_L01_0031E148(u8 *);
    V_0031DE80 old, sphere;
    u8 *vars = *(u8 **)(obj + 0x68);
    switch (obj[0x20]) {
    case 0:
        obj[0x20] = 1;
    case 1:
        old.q = *(Q_0031DE80 *)(obj + 0x10);
        {
            Q_0031DE80 a, b, r;
            __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(Q_0031DE80 *)(obj + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(Q_0031DE80 *)vars));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(b), "j"(a));
            __asm__("sqc2 %1, %0" : "=m"(*(Q_0031DE80 *)(obj + 0x10)) : "j"(r));
        }
        func_L01_004C7D40(obj + 0x10, vars, func_003824E0(4.0f, 7.0f) * 0.00040000002f);
        func_L01_004CAB30(obj + 0x10, obj + 0x10);
        func_L01_004C8688(*(s32 *)(vars + 0x1C), vars, 0);
        func_L01_0031DFD8(obj, &old);
        sphere.q = *(Q_0031DE80 *)(obj + 0x10);
        sphere.f[3] = 0.1f;
        if (func_0038DC20(&sphere, 96.0f) > 0) {
            if (func_0038CAD0((s32)(vars + 0x10))) obj[0x20] = 2;
            break;
        }
    case 2:
        func_L01_004C8668(*(s32 *)(vars + 0x1C));
        func_003C2880((Moby_0031BEF0 *)obj);
        return;
    }
    func_L01_00404A10_0031DE80(func_L01_0031E148, obj);
}
/* localdecomp:end func_L01_0031DE80 */

/* localdecomp:start func_L01_0031DFD8 */

extern D_31DB28 D_L01_001EAA00[];
extern T_31DB28 *D_001A71A0[];
extern u8 D_0014263F[];
extern G_31DB28 D_L01_002C5600[];
extern s32 func_003D3CB0(void *, void *, s32, u8 *, s32);
extern void func_0038CF68(f32 *, s32, f32);
extern void func_L01_00446760(H_31DB28 *, u8 *, s32, f32, f32 *);
extern void func_L01_00446978(T_31DB28 *, H_31DB28 *);
extern void func_L01_0031E3B8(u8 *, s32, s32, u8 *);

void func_L01_0031DFD8(u8 *obj, void *a1) {
    f32 v[4];
    H_31DB28 h;
    s32 m = *(s32 *)(obj + 104);
    T_31DB28 *t;

    if (func_003D3CB0(a1, obj + 16, 0, obj, 0) == 0) {
        return;
    }
    t = D_L01_001EAA00[0].x18;
    if (t != 0) {
        if (t != D_001A71A0[0] && (t->x24[70] == 5 || (t->h34 & 0x4000))) {
            func_0038CF68(v, m, 1.0f);
            func_L01_00446760(&h, obj, 0x410000, (D_L01_002C5600 + D_0014263F[0])->f6C * 0.1f, v);
            h.b18 = 5;
            h.b19 = 3;
            h.h1A = *(u16 *)(obj + 170);
            func_L01_00446978(D_L01_001EAA00[0].x18, &h);
            func_L01_0031E3B8(obj + 16, 10, 1, obj);
        }
        if (D_L01_001EAA00[0].x18 != 0) {
            obj[32] = 2;
            return;
        }
    }
    func_L01_0031E3B8(obj + 16, 15, 0, obj);
    obj[32] = 2;
}
/* localdecomp:end func_L01_0031DFD8 */

/* localdecomp:start func_L01_0031E148 */
typedef int Q_0031E148 __attribute__((mode(TI)));
typedef union { Q_0031E148 q; f32 f[4]; } V_0031E148;
typedef struct { u8 pad0[0x14]; f32 phase, growth; } S_0031E148;
extern u8 D_0014263F[];
extern G_31DB28 D_L01_002C5600[];
void func_L01_0031E148(u8 *obj) {
    extern f32 func_0038CEA8(void *);
    extern float func_00382538(void);
    extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
    extern void func_L01_0040A4A0(u8 *, f32 *, s32, u32, u32, f32, f32, f32, s32);
    V_0031E148 zero;
    S_0031E148 *s = *(S_0031E148 **)(obj + 0x68);
    u32 color, start, end;
    zero.q = 0;
    zero.f[3] = 1.0f;
    s->phase -= 0.1f;
    if (s->phase <= -8.0f) s->phase += 8.0f;
    s->growth += func_0038CEA8(s);
    color = 0x40801010;
    start = 0x7F801010;
    end = 0x00801010;
    {
    s32 level = ((E240_321CB8 *)D_L01_002C5600)[D_0014263F[0]].x1;
    if (level >= 4) {
        color = 0x40801030;
        start = 0x7F801030;
        end = 0x00801030;
    }
    }
    func_003D9508(obj + 0x10, 0x31, color, 1, 0.35f, 0.0f, func_00382538());
    func_003D9508(obj + 0x10, 0x31, 0x707F7F7F, 1, 0.25f, 0.0f, func_00382538());
    func_003D9508(obj + 0x10, 0x2F, 0x407F7F7F, 1, 0.11f, 0.0f, func_00382538());
    if (s->growth > 1.5f) {
        func_L01_0040A4A0(obj, zero.f, 1, 0x7F804040, 0x00804040, 0.05f, 1.8f, s->phase, 0x17);
        func_L01_0040A4A0(obj, zero.f, 1, start, end, 0.22f, 1.8f, s->phase, 0x17);
        func_L01_0040A4A0(obj, zero.f, 1, start, end, 0.22f, 1.8f, s->phase, 0x17);
    }
}
/* localdecomp:end func_L01_0031E148 */
