#include "common.h"

typedef int s128 __attribute__((mode(TI)));
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[148];
    u8 *(*fn)(u8 *);
} Vt00335B98;
typedef void (*Fn_335C70)(u8 *);
typedef struct {
    u8 pad[0x1E];
    u16 flags;
} Obj_003378A0;

/* localdecomp:start func_L01_003355B8 */
extern u8 D_001A4BE0[];
extern u8 *D_L01_001E001C;
extern void func_L01_00334358(void *, void *, f32);

/* As func_L01_003352B8, aimed at the record cfg +0x60 names (0x100-byte records at
 * D_L01_001E001C) or, with none (-1), at the hero's moby. Each arm copies its target's
 * position itself: retail has the copy once, merged from the two arms' tails. */
s32 func_L01_003355B8(u8 *a0, u8 *b, u8 *c, u8 *d, s32 t0, u8 *cfg)
{
    u8 *t;
    s32 idx = *(s32 *)(cfg + 0x60);

    if (idx != -1) {
        t = D_L01_001E001C + (idx << 8);
        *(u128_t *)(d + 0x4A0) = *(u128_t *)(t + 0x10);
    } else {
        t = *(u8 **)(D_001A4BE0 + 0x25C0);
        *(u128_t *)(d + 0x4A0) = *(u128_t *)(t + 0x10);
    }
    *(u8 **)(d + 0x440) = t;
    *(u128_t *)(d + 0x400) = *(u128_t *)(t + 0x10);
    *(u128_t *)(d + 0x3F0) = *(u128_t *)(t + 0x10);
    *(u128_t *)(d + 0x410) = *(u128_t *)(t + 0x10);
    func_L01_00334358(c, d, 12.0f);
    *(u128_t *)(b + 0x80) = *(u128_t *)(c + 0x10);
    *(u128_t *)(d + 0x4A0) = *(u128_t *)(t + 0x10);
    return 0;
}
/* localdecomp:end func_L01_003355B8 */

/* localdecomp:start func_L01_00335670 */
s32 func_L01_00335670(u8 *a, u8 *b, u8 *m, u8 *d, s32 value, u8 *cfg, u8 *vt)
{
    extern s32 func_L01_0045BDE8(u8 *, s32);
    extern s32 func_L01_00335150(u8 *, s32, u8 *, u8 *, s32, u8 *);
    extern void func_L01_00458F78(u8 *, void *, s32, s32);
    extern void func_L01_0045A748(u8 *, void *);
    if (*(s32 *)(cfg + 0x6C) != -1 && cfg[0x99] == 0 && b[0x5E] == 0) {
        if (func_L01_0045BDE8(m, *(s32 *)(cfg + 0x6C))) {
            func_L01_00335150(a, (s32)b, m, d, value, cfg);
            b[0x5E] = 1;
        }
    } else if (cfg[0x10] != 2 && cfg[0x11] != 2) {
        if (*(s32 *)(cfg + 0x64) != -1 || *(s32 *)(cfg + 0x60) != -1) {
            u8 *position = d + 0x3F0;
            func_L01_00458F78(m, position, 0, 0);
            func_L01_0045A748(m, position);
        }
    }
    if (cfg[0x97] == 0) {
        (*(void (**)(u8 *, s32, s32))(vt + 0x24))(m, 0, 8);
    } else {
        (*(void (**)(u8 *, s32, s32))(vt + 0x20))(m, 0, 8);
    }
    return 0;
}
/* localdecomp:end func_L01_00335670 */

/* localdecomp:start func_L01_003357C8 */
s32 func_L01_003357C8(u8 *a, u8 *b, u8 *m, u8 *d, s32 value, u8 *cfg, u8 *vt)
{
    extern void func_L01_003347C0(u8 *, u8 *);
    extern f32 func_0038CF38(void *, void *);
    extern void func_L01_00334358(void *, void *, f32);
    extern s32 func_L01_0045A748(u8 *, void *);
    u128_t target;
    func_L01_003347C0(m,d);
    target=*(u128_t *)(*(u8 **)(d+0x440)+0x10);
    if (func_0038CF38(d+0x410,&target)>1.0f ||
        func_0038CF38(m+0x10,d+0x3f0)<0.75f ||
        func_0038CF38(m+0x10,b+0x80)>4.0f) {
        u8 *t=*(u8 **)(d+0x440);
        *(u128_t *)(d+0x3f0)=*(u128_t *)(t+0x10);
        *(u128_t *)(d+0x410)=*(u128_t *)(t+0x10);
        func_L01_00334358(m,d,12.0f);
        *(u128_t *)(b+0x80)=*(u128_t *)(m+0x10);
        *(s32 *)(d+0x430)=0;
    }
    func_L01_0045A748(m,d+0x3f0);
    *(u128_t *)(d+0x400)=*(u128_t *)(*(u8 **)(d+0x440)+0x10);
    if (cfg[0x97]==0) (*(void (**)(u8 *,s32,s32))(vt+0x24))(m,0,8);
    else (*(void (**)(u8 *,s32,s32))(vt+0x20))(m,0,8);
    return 0;
}
/* localdecomp:end func_L01_003357C8 */

/* localdecomp:start func_L01_00335950 */
extern s32 *D_L01_0021F6C0[];
s32 func_L01_00335950(u8 *a, u8 *b, u8 *c, u8 *d, s32 t0, u8 *cfg, u8 *vt) {
    extern s32 func_L01_0045BDE8(u8 *, s32);
    extern void func_L01_0045C150(void *, void *, s32, s32);
    s32 old;
    if (*(s32 *)(cfg+0x6c) != -1 && b[0x5e] == 0) {
        old=*(s16 *)(d+0x258);
        if (func_L01_0045BDE8(c,*(s32 *)(cfg+0x6c))) {
            if (cfg[0x13]==3 || cfg[0x13]==4) {
                s32 *path=D_L01_0021F6C0[*(s32 *)(cfg+0x6c)];
                if (*(s16 *)(d+0x25a)==0) {
                    func_L01_0045C150(c,path,path[0]-1,0);
                } else {
                    func_L01_0045C150(c,path,0,0);
                }
            } else {
                b[0x5e]=1;
                a[0xbc]=1;
            }
            if (cfg[0x13]==4) a[0xbc]=1;
        } else if (cfg[0x13]==2 || cfg[0x13]==4) {
            if (*(s16 *)(d+0x258)!=old) a[0xbc]=1;
        }
    }
    if (cfg[0x97]==0) {
        (*(void (**)(u8 *,s32,s32))(vt+0x24))(c,0,8);
    } else {
        (*(void (**)(u8 *,s32,s32))(vt+0x20))(c,0,8);
    }
    return 0;
}
/* localdecomp:end func_L01_00335950 */

/* localdecomp:start func_L01_00335AD0 */
typedef void (*Callback_00335AD0)(u8 *, s32, s32);
s32 func_L01_00335AD0(u8 *a, u8 *b, u8 *moby, u8 *state, s32 value, u8 *cfg, Callback_00335AD0 *vt) {
    extern void func_L01_0045A898(u8 *, void *, f32);
    extern f32 func_0038D160(f32, f32);
    extern void func_L01_00448890(f32 *, f32 *, s32, f32, f32, f32, f32);
    extern f32 func_0038CF38(void *, void *);
    extern s32 func_L01_00335418(u8 *, u8 *, u8 *, u8 *, s32, u8 *);
    extern s32 func_0038CAD0(u8 *);
    extern s32 func_00382498(s32, s32);
    f32 *yaw=(f32 *)(moby+0xf8);
    f32 *target=(f32 *)(state+0x4a0);
    f32 angle;
    func_L01_0045A898(moby,target,*yaw);
    angle=func_0038D160(*(f32 *)(state+0x4a0)-*(f32 *)(moby+0x10),*(f32 *)(state+0x4a4)-*(f32 *)(moby+0x14));
    func_L01_00448890(yaw,(f32 *)(b+0x74),0,angle,
        *(f32 *)(state+0x1a4)*0.2f,*(f32 *)(state+0x1a8)*0.2f,*(f32 *)(state+0x1ac)*0.2f);
    if(func_0038CF38(moby+0x10,target)<2.0f) {
        func_L01_00335418(a,b,moby,state,value,cfg);
    }
    if(func_0038CAD0(b+0x68)) {
        a[0xbc]=1;
        *(s32 *)(b+0x68)=func_00382498(300,530);
    }
    if(!cfg[0x97]) vt[9](moby,0,8);
    else vt[8](moby,0,8);
    return 0;
}
/* localdecomp:end func_L01_00335AD0 */

/* localdecomp:start func_L01_00335C58 */
extern u8 *D_L01_001E0100;
extern u8 *D_L01_001E001C;
extern u8 D_001A4BE0[];
s32 func_L01_00335C58(u8 *m, u8 *d, u8 *cfg, u8 *vt, s32 value)
{
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DBA0(f32, f32);
    if (!cfg[0x8f] && *(s32 *)(cfg + 0x64) != -1)
        *(u128_t *)(d + 0x4a0) = *(u128_t *)(D_L01_001E0100 + (*(s32 *)(cfg + 0x64) << 7) + 0x30);
    else if (!cfg[0x8f] && *(s32 *)(cfg + 0x60) != -1)
        *(u128_t *)(d + 0x4a0) = *(u128_t *)(D_L01_001E001C + (*(s32 *)(cfg + 0x60) << 8) + 0x10);
    else
        *(u128_t *)(d + 0x4a0) = *(u128_t *)(*(u8 **)(D_001A4BE0 + 0x25c0) + 0x10);
    if (func_0038DBA0(*(f32 *)(m + 0xf8),func_0038D160(*(f32 *)(d + 0x4a0)-*(f32 *)(m + 0x10),*(f32 *)(d + 0x4a4)-*(f32 *)(m + 0x14))) > 0.034906585f) {
        if (*(void (**)(u8 *, s32, s32))(vt + 0x2c))
            (*(void (**)(u8 *, s32, s32))(vt + 0x2c))(m,0,(value*5+2)/6);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00335C58 */

/* localdecomp:start func_L01_00335D60 */
s32 func_L01_00335D60(u8 *a, u8 *b, u8 *c, u8 *d, u8 *cfg, u8 *vt) {
    extern s32 func_0038CAD0(u8 *);
    extern s32 func_00382498(s32,s32);
    if (a[0xbc] == 0) {
        if (*(void (**)(u8 *,s32,s32))(vt+0x5c))
            (*(void (**)(u8 *,s32,s32))(vt+0x5c))(c,1,8);
        if (b[0x5d]) {
            a[0xbc]=1;
            *(s32 *)(b+0x60)=func_00382498(120,240);
        }
    } else if (a[0xbc]==1) {
        if (*(void (**)(u8 *,s32,s32))(vt+0x60))
            (*(void (**)(u8 *,s32,s32))(vt+0x60))(c,0,2);
        if ((cfg[0x16]!=2 && func_0038CAD0(b+0x60)) ||
            (((s8 *)b)[0x5c]!=-1 && func_0038CAD0(b+0x7c))) a[0xbc]=2;
    } else if (a[0xbc]==2) {
        if (*(void (**)(u8 *,s32,s32))(vt+0x64))
            (*(void (**)(u8 *,s32,s32))(vt+0x64))(c,1,2);
        if (b[0x5d]) {
            a[0xbc]=3;
            *(s32 *)(b+0x60)=func_00382498(60,150);
        }
    } else if (a[0xbc]==3) {
        if (*(void (**)(u8 *,s32,s32))(vt+0x68))
            (*(void (**)(u8 *,s32,s32))(vt+0x68))(c,1,2);
        if (func_0038CAD0(b+0x60) && b[0x5d]) a[0xbc]=0;
    }
    return 0;
}
/* localdecomp:end func_L01_00335D60 */

/* localdecomp:start func_L01_00335EC0 */
int func_L01_00335EC0(u8 *a0, int a1) {
    int *p = *(int **)(a0 + 104);
    if (a0[149] || a1 == -1) {
        p[28] = -1;
        return 0;
    }
    p[28] = a1;
    a0[149] = 1;
    return 1;
}
/* localdecomp:end func_L01_00335EC0 */

/* localdecomp:start func_L01_00335EF8 */
/* Whether the moby's pending value (vars +0x70) is set and its busy byte (+0x95) is clear.
   The result is a 64-bit `long`: retail widens the int comparison into it with a plain
   register copy. */
long func_L01_00335EF8(u8 *moby)
{
    long r = 0;

    if (*(s32 *)(*(u8 **)(moby + 0x68) + 0x70) != -1) {
        s32 clear = moby[0x95] == 0;
        r = clear;
    }
    return r;
}
/* localdecomp:end func_L01_00335EF8 */

/* localdecomp:start func_L01_00335F28 */
void func_L01_00335F28(u8 *a, u8 b) {
    (*(u8 **)(a + 104))[92] = b;
}
/* localdecomp:end func_L01_00335F28 */

/* localdecomp:start func_L01_00335F38 */
void func_L01_00335F38(u8 *a, u8 b) {
    (*(u8 **)(a + 104))[93] = b;
}
/* localdecomp:end func_L01_00335F38 */

/* localdecomp:start func_L01_00335F48 */
extern u16 *D_L01_0021DE20[];
extern s32 D_L01_001E0058;
__asm__(".extern D_L01_001E0058, 4");
__asm__(".extern D_L01_001E001C, 16");
u8 *func_L01_00335F48(u8 *parent) {
    extern Vt00335B98 *func_L01_0043B568(s32, s32, s32);
    extern u8 *func_003C24B0(s32, u8 *);
    extern void func_003C3938(u8 *, s32, s32);
    extern void func_0038CB78(void *, s32, s32);
    u8 *moby = 0;
    u8 *vars = 0;
    u8 *cfg = *(u8 **)(parent + 0x68);
    Vt00335B98 *vt = func_L01_0043B568(*(s32 *)(cfg + 0x40), 4, 0x9C);
    u16 *p;
    s32 found;
    if (*(s32 *)(cfg + 0x48) != -1) {
        p = D_L01_0021DE20[*(s32 *)(cfg + 0x48)];
        found = 0;
        while ((*(s32 *)(cfg + 0x48) & 0xFF) != 0xFF &&
               *(s32 *)(cfg + 0x48) <= D_L01_001E0058 && p &&
               ((s16)p[-1] >= 0 || p == D_L01_0021DE20[*(s32 *)(cfg + 0x48)])) {
            moby = D_L01_001E001C + ((p[0] & 0x7FFF) << 8);
            if (!moby) break;
            vars = vt->fn(moby);
            if (*(s16 *)(moby + 0xAA) == *(s32 *)(cfg + 0x40) && !*(s32 *)(vars + 0x470)) {
                found = 1;
                break;
            }
            p++;
        }
        if (!found) return 0;
        if (moby) {
            u8 *object = *(u8 **)(moby + 0x24);
            *(u16 *)(moby + 0x34) &= 0xFFBC;
            *(u16 *)(moby + 0x34) |= *(u16 *)(object + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(object + 0x10);
        }
    } else {
        moby = func_003C24B0(*(s32 *)(cfg + 0x40), (*(u8 *(**)(void))((u8 *)vt + 0x98))());
        vars = vt->fn(moby);
    }
    moby[0x30] = parent[0x30];
    *(u16 *)(moby + 0x32) = 0x80;
    moby[0x31] = 1;
    if (*(u16 *)(parent + 0x34) & 0x80) {
        *(u16 *)(moby + 0x34) |= 0x80;
    } else {
        *(u16 *)(moby + 0x34) &= 0xFF7F;
    }
    func_003C3938(moby, 0, 0);
    if (parent) {
        *(u8 **)(moby + 0xB8) = parent;
        *(u128_t *)(moby + 0x10) = *(u128_t *)(parent + 0x10);
        *(u128_t *)(moby + 0xF0) = *(u128_t *)(parent + 0xF0);
        *(unsigned long *)(moby + 0x38) = *(unsigned long *)(parent + 0x38);
    }
    if (*(s32 *)(cfg + 0x48) == -1) {
        func_0038CB78(vars, 0, 0x4D0);
        *(u16 *)(moby + 0x34) |= 0x20;
        *(u8 **)(vars + 0) = vars + 0x30;
        *(u8 **)(vars + 8) = vars + 0x70;
        *(u8 **)(vars + 0xC) = vars + 0xB0;
        *(u8 **)(vars + 0x10) = vars + 0xD0;
        *(u8 **)(vars + 0x1C) = vars + 0x190;
    }
    *(s32 *)(vars + 0x470) = 1;
    (*(u8 **)(moby + 0x24))[0x46] = 14;
    *(u16 *)(moby + 0x34) &= 0xEFFF;
    return moby;
}
/* localdecomp:end func_L01_00335F48 */

/* localdecomp:start func_L01_003361D8 */
extern Vt00335B98 *func_L01_0043B568(s32 a0, s32 a1, s32 a2);
extern void func_L01_004AA7E8(u8 *a0, s32 a1);
extern void func_003C2880(u8 *a0);
void func_L01_003361D8(u8 *a0) {
    u8 *s0 = *(u8 **)(*(u8 **)(a0 + 184) + 104);
    u8 *r;
    r = func_L01_0043B568(*(s32 *)(s0 + 64), 4, 156)->fn(a0);
    *(s32 *)(r + 1136) = 0;
    *(s32 *)(s0 + 80) = -1;
    *(s32 *)(a0 + 152) = 0;
    *(u16 *)(a0 + 52) = (*(u16 *)(a0 + 52) | 0x43) & 0xEFFF;
    func_L01_004AA7E8(a0, 1);
    if (*(s32 *)(s0 + 72) == -1) {
        func_003C2880(a0);
    }
}
/* localdecomp:end func_L01_003361D8 */

/* localdecomp:start func_L01_00336270 */
__asm__(".extern D_L01_001DCF08, 4");
extern s32 D_L01_001DCF08;
__asm__(".extern D_L01_001DCF18, 4");
extern s32 D_L01_001DCF18;

void *func_L01_00336270(s32 arg0, s32 arg1, s32 *arg2) {
    switch (arg1) {                                 /* irregular */
    case 0:
        *arg2 = 0x10;
        return &D_L01_001DCF08;
    case 1:
        *arg2 = 0x1C;
        return &D_L01_001DCF18;
    default:
        return 0;
    }
}
/* localdecomp:end func_L01_00336270 */

/* localdecomp:start func_L01_003362B0 */
extern Vt00335B98 *func_L01_0043B568(s32 a0, s32 a1, s32 a2);

extern u8 *D_L01_001E001C;
extern Fn_335C70 *func_L01_0043B548(s32, s32);
extern void func_003C2880(u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);

void func_L01_003362B0(u8 *m, s32 flag) {
    u8 *v = *(u8 **)(m + 104);
    u8 *o = 0;
    Fn_335C70 *r;
    Fn_335C70 *t;
    s32 idx;

    r = ((Fn_335C70 * (*)(s32, s32, s32))func_L01_0043B568)(*(s32 *)(v + 64), 4, 156);
    if (*(u8 **)(m + 184) != 0) {
        o = *(u8 **)(*(u8 **)(m + 184) + 104);
    }
    idx = *(s32 *)(v + 80);
    if (idx != -1) {
        r[1](D_L01_001E001C + (idx << 8));
    }
    if (*(s32 *)(v + 48) != 0) {
        t = func_L01_0043B548(6625, 108);
        t[0](m);
        if (flag != 0) {
            t[1](m);
        }
    } else if (o == 0 || *(s16 *)(o + 140) == -1) {
        func_003C2880(m);
    } else {
        *(s32 *)(v + 80) = -1;
        func_L01_004450F0(m, 4, -1);
    }
}
/* localdecomp:end func_L01_003362B0 */

/* localdecomp:start func_L01_003363B0 */
void func_L01_003363B0(u8 *a, u8 *b) {
    u8 *s = *(u8 **)(b + 104);
    u8 *d = *(u8 **)(a + 104);
    *(s32 *)(d + 64) = *(s32 *)(s + 108);
    *(s32 *)(d + 72) = *(s32 *)(s + 124);
    *(s32 *)(d + 68) = *(s32 *)(s + 112);
}
/* localdecomp:end func_L01_003363B0 */

/* localdecomp:start func_L01_003363D8 */
f32 func_L01_003363D8(void) {
    return 0.75f;
}
/* localdecomp:end func_L01_003363D8 */

/* localdecomp:start func_L01_003363E8 */
extern void func_L01_003362B0(u8 *m, s32 flag);
void func_L01_003363E8(void *a0) {
    ((void (*)(void *a0, s32 a1))func_L01_003362B0)(a0, 0);
}
/* localdecomp:end func_L01_003363E8 */

/* localdecomp:start func_L01_00336408 */
void func_L01_00336408(u8 *obj) {
    (*(u8 **)(obj + 104))[120] = 1;
}
/* localdecomp:end func_L01_00336408 */

/* localdecomp:start func_L01_00336418 */
extern u8 *D_L01_001E001C;
void func_L01_00336418(u8 *m,f32 yaw,f32 offset,f32 value) {
 extern Vt00335B98 *func_L01_0043B568(s32,s32,s32);
 extern s32 func_00382498(s32,s32);
 extern f32 func_003824E0(f32,f32);
 extern f32 func_0038DAB8(f32,f32);
 u8 *vars=*(u8 **)(m+0x68);
 u8 *r=func_L01_0043B568(*(s32 *)(vars+0x40),4,156)->fn(D_L01_001E001C+(*(s32 *)(vars+0x50)<<8));
 *(s32 *)(vars+0x6c)=func_00382498(1,6);
 *(f32 *)(r+0x480)=value;
 *(f32 *)(r+0x484)=func_0038DAB8(yaw,func_003824E0(-0.008726646f,0.008726646f));
 *(f32 *)(r+0x488)=func_0038DAB8(yaw,offset);
 *(f32 *)(r+0x48c)=func_003824E0(4.0f,6.0f);
}
/* localdecomp:end func_L01_00336418 */

/* localdecomp:start func_L01_00336500 */
extern Vt00335B98 *func_L01_0043B568(s32 a0, s32 a1, s32 a2);
extern u8 *D_L01_001E001C;

/* Sets +0x4B0 of what the vtable call (func_L01_0043B568 +0x94) returns for the moby's record
 * (vars +0x50, 0x100-byte records at D_L01_001E001C) to v. */
void func_L01_00336500(u8 *m, s128 *v)
{
    u8 *vars = *(u8 **)(m + 0x68);
    u8 *r;

    r = func_L01_0043B568(*(s32 *)(vars + 0x40), 4, 156)->fn(D_L01_001E001C + (*(s32 *)(vars + 0x50) << 8));
    *(s128 *)(r + 0x4B0) = *v;
}
/* localdecomp:end func_L01_00336500 */

/* localdecomp:start func_L01_00336560 */
extern Vt00335B98 *func_L01_0043B568(s32 a0, s32 a1, s32 a2);
extern u8 *D_L01_001E001C;

/* Reads it back: func_L01_00336500's +0x4B0 into out. */
void func_L01_00336560(u8 *m, s128 *out)
{
    u8 *vars = *(u8 **)(m + 0x68);
    u8 *r;

    r = func_L01_0043B568(*(s32 *)(vars + 0x40), 4, 156)->fn(D_L01_001E001C + (*(s32 *)(vars + 0x50) << 8));
    *out = *(s128 *)(r + 0x4B0);
}
/* localdecomp:end func_L01_00336560 */

/* localdecomp:start func_L01_003365C0 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003365C0;
typedef struct {
    V4_003365C0 pos[4];
    u32 color[4];
    f32 uv[4][2];
    unsigned long w70, w78, w80, w88;
} Pkt_003365C0;
typedef struct {
    u8 pad[0x158];
    f32 roll;
} Cam_003365C0;
extern Cam_003365C0 D_L01_001E2880;
extern V4_003365C0 D_L01_002AF4C0[];
extern f32 D_L01_002AF550[][2];
extern u32 D_L01_002AF598[];
extern s32 D_L01_001DCF38[4][4] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DCF38, 4");
extern f32 D_L01_001DCF78;
__asm__(".extern D_L01_001DCF78, 4");
extern f32 D_L01_001DCF7C;
__asm__(".extern D_L01_001DCF7C, 4");
void func_L01_003365C0(u8 *m)
{
    extern void func_0038D308(void *, void *);
    extern void func_0038D000(void *, void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern unsigned long func_00389598(s32);
    extern void func_003D2DA0(void *, void *, s32);
    Pkt_003365C0 pkt;
    V4_003365C0 c[4];
    V4_003365C0 up;
    V4_003365C0 mat[3];
    u8 *p;
    s32 i, j;
    s32 q0, q1, q2, q3;
    f32 t, a, na, z1, z2;
    u32 color;
    u8 *cols;

    p = *(u8 **)(m + 0x68);
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = D_L01_001E2880.roll;
    func_0038D308(mat, &up);
    D_L01_001DCF78 += 0.01f;
    if (1.0f < D_L01_001DCF78) D_L01_001DCF78 -= 1.0f;
    pkt.w70 = 0;
    pkt.w80 = 1;
    pkt.w88 = 0x4000000044UL;
    pkt.w78 = func_00389598(0x18);
    for (i = 0; i < 4; i++) {
        func_0038D000(&c[0], &D_L01_002AF4C0[D_L01_001DCF38[i][0]], mat);
        func_0038D000(&c[1], &D_L01_002AF4C0[D_L01_001DCF38[i][1]], mat);
        cols = (u8 *)D_L01_002AF598;
        func_0038D000(&c[2], &D_L01_002AF4C0[D_L01_001DCF38[i][2]], mat);
        func_0038D000(&c[3], &D_L01_002AF4C0[D_L01_001DCF38[i][3]], mat);
        for (j = 0; j < 4; j++) {
            func_0038CE20(&c[j], &c[j], 0.5f);
        }
        pkt.pos[0].x = *(f32 *)(m + 0x10) + c[0].x * *(f32 *)(p + 0x90);
        pkt.pos[0].y = *(f32 *)(m + 0x14) + c[0].y * *(f32 *)(p + 0x90);
        pkt.pos[0].z = ((*(f32 *)(m + 0x18) + c[0].z) - 1.0f) + 1.45f;
        pkt.pos[1].x = *(f32 *)(m + 0x10) + c[1].x * *(f32 *)(p + 0x90);
        pkt.pos[1].y = *(f32 *)(m + 0x14) + c[1].y * *(f32 *)(p + 0x90);
        pkt.pos[1].z = ((*(f32 *)(m + 0x18) + c[1].z) - 1.0f) + 1.45f;
        pkt.pos[2].x = *(f32 *)(m + 0x10) + c[2].x * *(f32 *)(p + 0x90);
        pkt.pos[2].y = *(f32 *)(m + 0x14) + c[2].y * *(f32 *)(p + 0x90);
        pkt.pos[2].z = ((*(f32 *)(m + 0x18) + c[2].z) - 1.0f) + 1.45f;
        pkt.pos[3].x = *(f32 *)(m + 0x10) + c[3].x * *(f32 *)(p + 0x90);
        pkt.pos[3].y = *(f32 *)(m + 0x14) + c[3].y * *(f32 *)(p + 0x90);
        pkt.pos[3].z = ((*(f32 *)(m + 0x18) + c[3].z) - 1.0f) + 1.45f;
        q0 = D_L01_001DCF38[i][0];
        q1 = D_L01_001DCF38[i][1];
        q2 = D_L01_001DCF38[i][2];
        q3 = D_L01_001DCF38[i][3];
        { s32 k = q0 * 4 + 36; if (*(s32 *)(p + 0x94) != 2) k = q0 * 4; pkt.color[0] = *(u32 *)(k + (s32)cols); }
        { s32 k = q1 * 4 + 36; if (*(s32 *)(p + 0x94) != 2) k = q1 * 4; pkt.color[1] = *(u32 *)(k + (s32)cols); }
        { s32 k = q2 * 4 + 36; if (*(s32 *)(p + 0x94) != 2) k = q2 * 4; pkt.color[2] = *(u32 *)(k + (s32)cols); }
        { s32 k = q3 * 4 + 36; if (*(s32 *)(p + 0x94) != 2) k = q3 * 4; pkt.color[3] = *(u32 *)(k + (s32)cols); }
        pkt.uv[0][0] = D_L01_002AF550[q0][0];
        pkt.uv[0][1] = D_L01_002AF550[q0][1] + D_L01_001DCF78;
        pkt.uv[1][0] = D_L01_002AF550[q1][0];
        pkt.uv[1][1] = D_L01_002AF550[q1][1] + D_L01_001DCF78;
        pkt.uv[2][0] = D_L01_002AF550[q2][0];
        pkt.uv[2][1] = D_L01_002AF550[q2][1] + D_L01_001DCF78;
        pkt.uv[3][0] = D_L01_002AF550[q3][0];
        pkt.uv[3][1] = D_L01_002AF550[q3][1] + D_L01_001DCF78;
        func_003D2DA0(&pkt, 0, 1);
    }
    pkt.w78 = func_00389598(0x1B);
    D_L01_001DCF7C += 0.01f;
    if (1.0f < D_L01_001DCF7C) D_L01_001DCF7C = 0.0f;
    t = D_L01_001DCF7C;
    a = t * 1.2f;
    na = -t * 1.2f;
    z1 = t * 1.4f + 1.1f;
    z2 = z1 - 0.2f;
    {
        V4_003365C0 sq[4] = {
            { na * *(f32 *)(p + 0x90), na * *(f32 *)(p + 0x90), z1 },
            { a * *(f32 *)(p + 0x90), na * *(f32 *)(p + 0x90), z2 },
            { na * *(f32 *)(p + 0x90), a * *(f32 *)(p + 0x90), z1 },
            { a * *(f32 *)(p + 0x90), a * *(f32 *)(p + 0x90), z2 },
        };
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = D_L01_001E2880.roll;
        func_0038D308(mat, &up);
        func_0038D000(&c[0], &sq[0], mat);
        func_0038D000(&c[1], &sq[1], mat);
        func_0038D000(&c[2], &sq[2], mat);
        func_0038D000(&c[3], &sq[3], mat);
        { s32 k; for (k = 0; k < 4; k++) {
            func_0038CE20(&c[k], &c[k], 0.5f);
        } }
        color = ((s32)((1.0f - D_L01_001DCF7C) * 128.0f) << 24) | 0x808080;
        pkt.pos[0].x = *(f32 *)(m + 0x10) + c[0].x;
        pkt.pos[0].y = *(f32 *)(m + 0x14) + c[0].y;
        pkt.pos[0].z = ((*(f32 *)(m + 0x18) + c[0].z) - 1.0f) + 1.45f;
        pkt.pos[1].x = *(f32 *)(m + 0x10) + c[1].x;
        pkt.pos[1].y = *(f32 *)(m + 0x14) + c[1].y;
        pkt.pos[1].z = ((*(f32 *)(m + 0x18) + c[1].z) - 1.0f) + 1.45f;
        pkt.pos[2].x = *(f32 *)(m + 0x10) + c[2].x;
        pkt.pos[2].y = *(f32 *)(m + 0x14) + c[2].y;
        pkt.pos[2].z = ((*(f32 *)(m + 0x18) + c[2].z) - 1.0f) + 1.45f;
        pkt.pos[3].x = *(f32 *)(m + 0x10) + c[3].x;
        pkt.pos[3].y = *(f32 *)(m + 0x14) + c[3].y;
        pkt.pos[3].z = ((*(f32 *)(m + 0x18) + c[3].z) - 1.0f) + 1.45f;
        pkt.color[0] = color;
        pkt.color[1] = color;
        pkt.color[2] = color;
        pkt.color[3] = color;
        pkt.uv[0][0] = 0.0f;
        pkt.uv[0][1] = 0.0f;
        pkt.uv[1][0] = 1.0f;
        pkt.uv[1][1] = 0.0f;
        pkt.uv[2][0] = 0.0f;
        pkt.uv[2][1] = 1.0f;
        pkt.uv[3][0] = 1.0f;
        pkt.uv[3][1] = 1.0f;
        func_003D2DA0(&pkt, 0, 1);
    }
}
/* localdecomp:end func_L01_003365C0 */

/* localdecomp:start func_L01_00336D90 */
#include "vu0.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00336D90;
typedef struct {
    u8 p0[0x80];
    f32 f80, f84, f88;
    u8 p8C[0xC];
    f32 f98;
    u8 p9C[0x2528];
    s32 w25C4;
    u8 p25C8[4];
    s32 w25CC;
    u8 p25D0[0x14];
    u8 b25E4;
    u8 p25E5[0x2A7];
    s16 h288C;
} G_00336D90;
typedef struct {
    s32 w0, w4, w8;
    u8 *child;
} Vars_00336D90;
extern G_00336D90 D_001A4BE0_00336D90;
extern f32 D_001A4C60[];
extern s32 D_001D545C_sda;
extern u8 *D_001D52FC;
extern s32 D_L01_001D673C;
extern s32 D_L01_001D6694;
extern s32 D_L01_001DFB40;
extern u16 D_001A8658[];
extern u16 D_001A89B8[];
extern u16 D_001A89A0[];
extern u16 D_001A89AC[];
extern u8 D_00142CB0[];
extern u8 D_00142CB6[];
extern u8 D_00142CB3[];
extern s32 D_L01_002E5F30[];
extern u8 D_L01_00244E18[];
extern s32 D_L01_002D15F0[];
extern f32 D_L01_001DCF88;
__asm__(".extern D_L01_001DCF88, 4");
extern f32 D_L01_001DCF80;
__asm__(".extern D_L01_001DCF80, 4");
extern f32 D_L01_001DCF84;
__asm__(".extern D_L01_001DCF84, 4");
extern s32 D_L01_001D6690;
__asm__(".extern D_L01_001D6690, 4");
void func_L01_00336D90(u8 *m)
{
    extern s32 func_0038DBD8(f32, u32, u32);
    extern s32 func_L01_00451CD8(s32, s32, s32, s32);
    extern s32 func_L01_0041A4F0(void);
    extern void func_003C2880(u8 *);
    extern u8 *func_003C24B0(s32, u8 *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_0043A430(void *, s32, void *);
    extern void func_003C7C38(void *);
    extern f32 func_0038CF38(void *, void *);
    extern void func_L01_004BAF50(void);
    extern void func_L01_004C0F28(s32, s32);
    extern void func_L01_0041A5B0(s32, s32);
    extern void func_L01_00404A10_00336D90(void (*)(u8 *), u8 *);
    extern void func_L01_003365C0(u8 *);
    extern void func_0038D750(void *, s32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DBA0(f32, f32);
    extern void func_L01_004450F0(u8 *, s32, s32);
    extern s32 func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
    extern s32 func_L01_00513EF0(void);
    extern s32 func_003A0EC0(s32, s32, u8 *, s32, s32);
    u8 *p = *(u8 **)(m + 0x68);
    u8 *child;
    Vars_00336D90 *vars;
    V4_00336D90 tmp;
    f32 f, f1v, f2v, f4v, dist, dz, ang, ft, fx, fa;
    u8 *q;
    G_00336D90 *gp;
    s32 r, i, a, b, c, x, y, y2, code, d673;
    u32 col;

    D_L01_001DCF88 += 0.05f;
    ft = 0.5f;
    if (3.14f < D_L01_001DCF88) D_L01_001DCF88 = -3.14f;
    r = func_0038DBD8(ft, 0x802299DE, 0);
    col = 0x802299DE;
    if (*(s32 *)(p + 0x94) == 2) {
        r = 0x101;
        col = 0x8080;
    }
    *(s32 *)(m + 0x78) = func_L01_00451CD8(((D_L01_001DFB40 & 0x3F) * 5 + 2) / 6, 0x34, r, col);
    if (*(u8 **)(p + 0xC) != 0) {
        *(u32 *)(*(u8 **)(p + 0xC) + 0x78) = col | 0x80000000;
    }
    switch (m[0x20]) {
    case 0:
        if (*(s32 *)(p + 0x98) != 0 && func_L01_0041A4F0() == 0) {
            func_003C2880(m);
            return;
        }
        m[0x20] = 1;
        vars = (Vars_00336D90 *)p;
        *(s32 *)(p + 0) = 0;
        *(s32 *)(p + 4) = 0;
        vars->child = func_003C24B0(0x477, (u8 *)0x80);
        d673 = D_L01_001D673C;
        *(u16 *)(vars->child + 0x34) |= 0x12;
        *(u16 *)((*(u8 **)(p + 0xC)) + 0x32) = 0x40;
        *(f32 *)((*(u8 **)(p + 0xC)) + 0x10) = *(f32 *)(m + 0x10);
        *(f32 *)((*(u8 **)(p + 0xC)) + 0x14) = *(f32 *)(m + 0x14);
        *(f32 *)((*(u8 **)(p + 0xC)) + 0x18) = *(f32 *)(m + 0x18) + 1.95f;
        *(u16 *)(m + 0x34) |= 0x10;
        if (d673 != 0) {
            tmp = *(V4_00336D90 *)(m + 0xE0);
            func_0038CF68(&tmp, &tmp, 1.95f);
            /* Add the scaled offset to the parent's position on VU0. */
            __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(tmp) : "m"(*(V4_00336D90 *)(m + 0x10)), "m"(tmp) : "vf1", "vf2");
            *(V4_00336D90 *)((*(u8 **)(p + 0xC)) + 0x10) = tmp;
            *(V4_00336D90 *)((*(u8 **)(p + 0xC)) + 0xF0) = *(V4_00336D90 *)(m + 0xF0);
        }
        if (*(s32 *)(p + 0x94) == 3) {
            *(f32 *)((*(u8 **)(p + 0xC)) + 0x18) -= 30.0f;
            *(u16 *)(m + 0x34) |= 0x80;
        }
        (*(u8 **)(p + 0xC))[0x63] = 0x20;
        *(f32 *)(p + 0x90) = 0.3f;
        for (i = 0; i < 2; i++) {
            func_L01_0043A430(*(u8 **)(p + 0xC), i, p + 0x10 + i * 0x40);
        }
        func_003C7C38(*(u8 **)(p + 0xC));
        return;
    case 1:
        f1v = *(f32 *)(p + 0x90);
        if (0.0f < f1v) *(f32 *)(p + 0x90) = f1v - 0.1f;
        *(s32 *)((*(u8 **)(p + 0xC)) + 0x98) = 0;
        if (*(f32 *)(p + 0x90) <= 0.0f) {
            *(u16 *)((*(u8 **)(p + 0xC)) + 0x34) |= 1;
        }
        if ((D_L01_001DFB40 & 7) == 0) {
            if (func_0038CF38(m + 0x10, D_001A4C60) <= 16.0f) {
                f = *(f32 *)(m + 0x18);
                if (fabs_asm(f - D_001A4C60[2]) <= 8.0f) {
                    if (!(f + 1.0f < D_001A4C60[2]) || !(func_0038CF38(m + 0x10, D_001A4C60) < 0.8f)) {
                        m[0x20] = 2;
                        *(u16 *)((*(u8 **)(p + 0xC)) + 0x34) &= 0xFFFE;
                        if (*(s32 *)(p + 0x94) == 2) func_L01_004BAF50();
                        func_L01_004C0F28(D_001D545C_sda, *(s32 *)(p + 0x94));
                    }
                }
            }
        }
        if (*(s32 *)(p + 0x94) == 3) return;
        func_L01_00404A10_00336D90(func_L01_003365C0, m);
        func_0038D750(p + 0x20, 2, D_L01_001DCF80);
        func_0038D750(p + 0x60, 2, D_L01_001DCF84);
        D_L01_001DCF80 = func_0038DAB8(D_L01_001DCF80, 0.01f);
        ft = func_0038DAB8(D_L01_001DCF84, -0.02f);
        child = *(u8 **)(p + 0xC);
        fa = *(f32 *)(p + 0x90);
        q = *(u8 **)(child + 0x24);
        D_L01_001DCF84 = ft;
        fa = fa * *(f32 *)(q + 0x24);
        *(f32 *)(child + 0x2C) = fa * 2.0f;
        func_003C7C38(*(u8 **)(p + 0xC));
        return;
    case 2:
        dist = func_0038CF38(m + 0x10, D_001A4C60);
        f2v = *(f32 *)(p + 0x90);
        dz = fabs_asm(*(f32 *)(m + 0x18) - D_001A4C60[2]);
        if (f2v < 1.0f) *(f32 *)(p + 0x90) = f2v + 0.1f;
        *(u16 *)((*(u8 **)(p + 0xC)) + 0x34) &= 0xFFFE;
        (*(u8 **)(p + 0xC))[0x31] = 1;
        if (D_001D545C_sda == 2 && D_001A8658[0] == 0 && func_L01_0041A4F0() != 0) {
            func_L01_0041A5B0(0x1041, 0xB0);
        } else if (D_001D545C_sda == 0xE && D_001A89B8[0] == 0 && D_00142CB0[0] == 0) {
            func_L01_0041A5B0(0x13C4, 0xF8);
        } else if (D_001D545C_sda == 0x16 && D_001A89A0[0] == 0 && D_00142CB6[0] == 0) {
            func_L01_0041A5B0(0x13C2, 0xF6);
        } else if (D_001D545C_sda == 0x13 && D_001A89AC[0] == 0 && D_00142CB3[0] == 0) {
            func_L01_0041A5B0(0x13C3, 0xF7);
        }
        f = func_0038CF38(m + 0x10, D_001A4C60);
        if (f < 1.08f) {
            *(s32 *)((*(u8 **)(p + 0xC)) + 0x98) = 0;
        } else {
            *(s32 *)((*(u8 **)(p + 0xC)) + 0x98) = *(s32 *)(*(u8 **)((*(u8 **)(p + 0xC)) + 0x24) + 0x10);
        }
        if (*(f32 *)(m + 0x18) + 1.0f < D_001A4BE0_00336D90.f88) {
            if (func_0038CF38(m + 0x10, &D_001A4BE0_00336D90.f80) < 0.8f) func_L01_004450F0(m, 1, -1);
        }
        if ((D_L01_001DFB40 & 7) == 0) {
            if (18.0f < dist || 10.0f < dz) {
                m[0x20] = 1;
                return;
            }
        }
        if (*(s32 *)(p + 0x94) != 3) {
            func_L01_00404A10_00336D90(func_L01_003365C0, m);
            func_0038D750(p + 0x20, 2, D_L01_001DCF80);
            func_0038D750(p + 0x60, 2, D_L01_001DCF84);
            D_L01_001DCF80 = func_0038DAB8(D_L01_001DCF80, 0.01f);
            ft = func_0038DAB8(D_L01_001DCF84, -0.02f);
            child = *(u8 **)(p + 0xC);
            fa = *(f32 *)(p + 0x90);
            q = *(u8 **)(child + 0x24);
            D_L01_001DCF84 = ft;
            fa = fa * *(f32 *)(q + 0x24);
            *(f32 *)(child + 0x2C) = fa * 2.0f;
            func_003C7C38(*(u8 **)(p + 0xC));
        }
        a = 1;
        b = 1;
        x = D_001A4BE0_00336D90.w25CC;
        if (x != 0) {
            y = D_001A4BE0_00336D90.w25C4;
            if (y != 3) {
                if (y != 4) {
                    if (x != 1) {
                        a = 0;
                        b = 0;
                    }
                }
            }
        }
        y2 = D_001A4BE0_00336D90.w25C4;
        if (y2 == 0x1C || y2 == 0x31) {
            a = 0;
            b = 0;
        }
        if (D_001A4BE0_00336D90.b25E4 != 0) {
            a = 0;
            b = 0;
        } else if (D_001A4BE0_00336D90.h288C != 0) {
            a = 0;
            b = 0;
        } else if (D_L01_001D6694 == 1) {
            a = 0;
            b = 0;
        } else if (D_L01_001D6694 == 2) {
            a = 0;
            b = 0;
        } else if (D_L01_001D6690 == 1) {
            a = 0;
            b = 0;
        } else if (D_L01_001D6690 == 2) {
            a = 0;
            b = 0;
        }
        if (4.0f < dist) {
            a = 0;
            b = 0;
        } else if (2.0f < dz) {
            a = 0;
            b = 0;
        }
        gp = &D_001A4BE0_00336D90;
        ang = func_0038D160(*(f32 *)(m + 0x10) - gp->f80,
                            *(f32 *)(m + 0x14) - gp->f84);
        ang = func_0038DBA0(gp->f98, ang);
        if (1.5707964f < ang) {
            a = 0;
            b = 0;
        }
        if (D_L01_002E5F30[0] != 0 || D_L01_002E5F30[9] != -1) {
            a = 0;
            b = 0;
        }
        c = 0;
        if (D_L01_00244E18[0] != 0) {
            m[0x20] = 4;
            return;
        }
        if (b != 0) {
            code = 0x856;
            if (*(s32 *)(p + 0x94) == 2) code = 0x8BB;
            else if (*(s32 *)(p + 0x94) == 4) code = 0x8BC;
            c = func_L01_00452560(0, 1, code, 1, 0, 0, 0) != 0;
        }
        if (!(*(s32 *)(D_001D52FC + 0x1A4) & 0x10)) return;
        if (a == 0) return;
        if (c == 0) return;
        m[0x20] = 4;
        D_L01_002D15F0[0] = 5;
        D_L01_002D15F0[2] = 10;
        return;
    case 4:
        D_L01_002D15F0[0] = 5;
        D_L01_002D15F0[2] = 10;
        f4v = *(f32 *)(p + 0x90);
        if (0.0f < f4v) *(f32 *)(p + 0x90) = f4v - 0.1f;
        if (*(f32 *)(p + 0x90) <= 0.0f) {
            *(u16 *)((*(u8 **)(p + 0xC)) + 0x34) |= 1;
            if (func_L01_00513EF0() == 0) {
                func_003A0EC0(5, 1, m, 0, 0);
                m[0x20] = 3;
            } else {
                func_003A0EC0(5, 1, 0, 0, 0);
                m[0x20] = 2;
            }
            return;
        }
        if (*(s32 *)(p + 0x94) == 3) return;
        func_L01_00404A10_00336D90(func_L01_003365C0, m);
        func_0038D750(p + 0x20, 2, D_L01_001DCF80);
        func_0038D750(p + 0x60, 2, D_L01_001DCF84);
        D_L01_001DCF80 = func_0038DAB8(D_L01_001DCF80, 0.01f);
        ft = func_0038DAB8(D_L01_001DCF84, -0.02f);
        child = *(u8 **)(p + 0xC);
        fa = *(f32 *)(p + 0x90);
        q = *(u8 **)(child + 0x24);
        D_L01_001DCF84 = ft;
        fa = fa * *(f32 *)(q + 0x24);
        *(f32 *)(child + 0x2C) = fa * 2.0f;
        func_003C7C38(*(u8 **)(p + 0xC));
        return;
    case 3:
    default:
        return;
    }
}
/* localdecomp:end func_L01_00336D90 */

/* localdecomp:start func_L01_00337880 */
typedef struct {
    u8 pad0[0x234]; s32 flag234; u8 pad238[0x25C0 - 0x238]; u8 *moby;
} Hero_00337880;
typedef struct {
    s16 selectors[4];
    u32 colors[4][4];
    f32 rate;
    s128 *vertices;
    s16 (*indices)[8];
    f32 (*uv)[2];
    s16 count;
    u8 pad5A[2];
    f32 uv_rate;
} Row_00337880;
typedef struct { u8 bytes[0xF0]; } Equip_00337880;
extern Hero_00337880 D_001A4BE0_00337880;
extern u8 D_001425C0[];
extern Equip_00337880 D_L01_002C5600[];
extern Row_00337880 D_L01_002B13E8[];
__asm__(".extern D_L01_001DCF94, 4");
extern s32 D_L01_001DCF94;
__asm__(".extern D_L01_001DCF98, 4");
extern s32 D_L01_001DCF98;
__asm__(".extern D_L01_001DCF9C, 4");
extern s32 D_L01_001DCF9C;
__asm__(".extern D_L01_001DCF90, 4");
extern f32 D_L01_001DCF90;
extern s32 D_L01_001DFB40;
extern s32 D_L01_001E1890;
typedef struct {
    s128 pos[4];
    u32 colors[4];
    f32 uv[4][2];
    unsigned long w70, w78, w80, w88;
} Packet_00337880;
void func_L01_00337880(u8 *m) {
    extern unsigned long func_00389598(s32);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_003D2DA0(void *, void *, s32);
    Packet_00337880 s;
    u8 *p;
    Row_00337880 *r;
    s32 s0, s1, s2, s3;
    s32 texture, blend, tint, state, kind, group;
    s32 now, dt, i, j, vi, k2;
    f32 alpha_scale, scale, time;
    f32 *uv;
    f32 k, off;

    p = *(u8 **)(m + 0x68);
    if (p == 0) return;
    if (*(f32 *)(p + 0x70) == 0.0f) return;
    if (*(f32 *)(p + 0x70) == 1.0f) {
        if (D_001A4BE0_00337880.moby[0x42] != D_001A4BE0_00337880.moby[0x43] || D_001A4BE0_00337880.moby[0x42] == 0xFF) {
            *(f32 *)(p + 0x70) = 0.0f;
            return;
        }
    }
    texture = D_L01_001DCF94;
    tint = D_L01_001DCF9C;
    kind = (D_L01_002C5600 + D_001425C0[9])->bytes[1];
    if (kind == 1) texture = 0x31;
    else if (kind == 2) goto texture39;
    else if (kind == 3) { texture39: texture = 0x39; }
    else if (kind == 4) goto texture41;
    else if (kind == 5) goto texture41;
    else if (kind == 6) { texture41: texture = 0x41; }
    else if (kind == 7 || D_001A4BE0_00337880.flag234 != 0) texture = 0x38;
    blend = D_L01_001DCF98;
    scale = 1.0f;
    alpha_scale = 1.0f;
    if (!((u32)(D_001A4BE0_00337880.moby[0x42] - 0x17) < 3 || D_001A4BE0_00337880.moby[0x42] == 0x28)) {
        state = *(s16 *)(p + 0x78);
    } else {
        state = D_001A4BE0_00337880.moby[0x42];
    }
    if (state == 0x17) {
        *(s16 *)(p + 0x78) = state;
        group = 0;
    } else if (state == 0x18) {
        *(s16 *)(p + 0x78) = state;
        group = 1;
    } else if (state == 0x19) {
        *(s16 *)(p + 0x78) = state;
        group = 2;
    } else {
        *(s16 *)(p + 0x78) = 0x28;
        group = 3;
        if ((D_L01_002C5600 + D_001425C0[9])->bytes[1] >= 7 || D_001A4BE0_00337880.flag234 != 0) {
            texture = 0xA;
        } else {
            texture = 0xC;
        }
        alpha_scale = 0.7f;
        scale = 1.25f;
        tint = 0x408080;
        blend = 2;
    }
    r = &D_L01_002B13E8[group];
    s0 = r->selectors[0];
    s1 = r->selectors[1];
    s2 = r->selectors[2];
    s3 = r->selectors[3];
    if (*(f32 *)(p + 0x70) == 1.0f) {
        *(s128 *)(p + 0x00) = *(s128 *)(D_001A4BE0_00337880.moby + 0xC0);
        *(s128 *)(p + 0x10) = *(s128 *)(D_001A4BE0_00337880.moby + 0xD0);
        *(s128 *)(p + 0x20) = *(s128 *)(D_001A4BE0_00337880.moby + 0xE0);
        D_L01_001E1890 = D_L01_001DFB40;
    }
    now = D_L01_001DFB40;
    dt = now - D_L01_001E1890;
    if (dt <= 0) dt = 1;
    time = *(f32 *)(p + 0x70) + (f32)dt * r->rate;
    *(f32 *)(p + 0x70) = time;
    D_L01_001E1890 = now;
    if ((f32)(r->count * 2) <= time) {
        s32 st2 = D_001A4BE0_00337880.moby[0x42];
        if ((u32)(st2 - 0x17) >= 3 && st2 != 0x28) {
            *(f32 *)(p + 0x70) = 0.0f;
        }
        return;
    }
    s.w78 = func_00389598(texture);
    s.w80 = 0xFF9000000260L;
    s.w70 = 5;
    s.w88 = ((long)blend << 2) | 0x8000000040L;
    *(s128 *)(p + 0x30) = *(s128 *)(D_001A4BE0_00337880.moby + 0x10);
    for (i = 0; i < r->count; i++) {
        for (j = 0; j < 4; j++) {
            vi = ((s16 (*)[4][2])r->indices)[i][j][0];
            if (i == s0) {
                s.colors[j] = r->colors[0][j];
            } else if (i == s1) {
                s.colors[j] = r->colors[1][j];
            } else if (i == s2) {
                s.colors[j] = r->colors[2][j];
            } else if (i == s3) {
                s.colors[j] = r->colors[3][j];
            } else {
                s.colors[j] = 0x50808080;
            }
            k2 = (s8)(s.colors[j] >> 24);
            k2 = k2 * alpha_scale;
            s.colors[j] = (k2 << 24) | tint;
            func_0038CE20(&s.pos[j], &r->vertices[vi], scale);
            uv = (f32 *)(((s16 (*)[4][2])r->indices)[i][j][1] * 8 + (s32)r->uv);
            k = D_L01_001DCF90;
            off = 1.0f - *(f32 *)(p + 0x70) * r->uv_rate;
            s.uv[j][0] = (uv[0] - 0.5f) * k + 0.5f;
            s.uv[j][1] = (uv[1] - 0.5f) * k + 0.5f + off;
        }
        func_003D2DA0(&s, p, 0);
    }
}
/* localdecomp:end func_L01_00337880 */

/* localdecomp:start func_L01_00337E10 */
/* The wrench object's animation: sequence 11 while the hero is in state 0x37, else from
   sequences 11, 19 and 18 back to 1. Both blends go through one helper that skips the call
   when the moby already plays the sequence; the current sequence comes from an int accessor
   narrowed to a byte, which is what leaves retail's `andi` and its copy of the raw value. */
extern u8 D_001A4BE0[];
extern void func_003C3A10(u8 *, s32, s32, s32);

static inline s32 seq_00337E10(u8 *moby)
{
    return moby[0x43];
}

static inline void blend_00337E10(u8 *moby, s32 seq, s32 start, s32 frames)
{
    if (moby[0x43] != seq) {
        func_003C3A10(moby, seq, start, frames);
    }
}

void func_L01_00337E10(u8 *moby)
{
    if (*(s32 *)(D_001A4BE0 + 0x25C4) == 0x37) {
        blend_00337E10(moby, 11, 0, 6);
    } else {
        u8 seq = seq_00337E10(moby);

        if (seq == 11 || seq == 19 || seq == 18) {
            blend_00337E10(moby, 1, 0, 14);
        }
    }
}
/* localdecomp:end func_L01_00337E10 */

/* localdecomp:start func_L01_00337EA8 */
extern void *D_L01_001EAA18[];
extern u8 *func_00382348(void *);
s32 func_L01_00337EA8(void) {
    s32 r = 0;
    u8 *v = 0;
    if (D_L01_001EAA18[0] != 0) {
        v = func_00382348(D_L01_001EAA18[0]);
    }
    if (v != 0) {
        r = v[9] == 1;
    }
    return r;
}
/* localdecomp:end func_L01_00337EA8 */

/* localdecomp:start func_L01_00337EF8 */
extern u8 *func_00382348(void *);
extern void *D_L01_001EAA18[];

s32 func_L01_00337EF8(void) {
    Obj_003378A0 *p = ((Obj_003378A0 * (*)(s32))func_00382348)(((s32 *)&D_L01_001EAA18)[0]);
    if (p != 0 && (p->flags & 2)) return 1;
    return 0;
}
/* localdecomp:end func_L01_00337EF8 */

/* localdecomp:start func_L01_00337F38 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_337F38;

extern u8 D_001A4BE0[];
extern s32 func_L01_003303B8(f32 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern f32 func_00382538(void);
extern void func_00382760(Vec_337F38 *out, f32 length, f32 yaw, f32 pitch);
extern f32 func_L01_00443A18(f32, f32);
extern u8 *func_L01_0046B458(f32 *position, s32 life, s32 colour, s32 roll_kind, s32 spin, Vec_337F38 *velocity,
                             f32 size, f32 start_size, f32 unk, s32 delay);

/* wrench_spark_burst: a burst of count flashes at position (wrench_sparks adds it in the jump
 * attack); with Giant Clank in a wrench attack state, an explosion instead. */
void func_L01_00337F38(f32 *position, s32 count)
{
    Vec_337F38 velocity;
    Vec_337F38 at;       /* unread */
    f32 size;
    f32 yaw;
    f32 pitch;
    s32 spin;
    s32 state;
    s32 i;
    u8 *hero = D_001A4BE0;

    if (*(s32 *)(hero + 0x234) != 0) { /* Giant Clank */
        state = *(s32 *)(hero + 0x25C4);
        /* the combo, 0x20, the grind attack, 0x72 and the jump attack: an explosion at S 0.5 */
        if (state == 0x13 || state == 0x20 || state == 0x2A || state == 0x72 || state == 0x14) {
            func_L01_003303B8(position, 0, 10, 10, 10, 20, 0, 1, 0.5f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            return;
        }
    }
    for (i = 0; i < count; i++) {
        size = func_003824E0(0.1f, 2.0f);
        spin = func_00382468(2);
        if (spin == 0) {
            spin--;
        }
        yaw = func_00382538();
        pitch = func_003824E0(0.34906584f, 1.5358897f); /* 20 to 88 degrees up */
        func_00382760(&velocity, func_003824E0(0.05f, 0.1f), yaw, pitch);
        at = *(Vec_337F38 *)position; /* a copy retail makes and never reads */
        position[0] += func_L01_00443A18(0.0f, 0.15f);
        position[1] += func_L01_00443A18(0.0f, 0.15f);
        position[2] += func_L01_00443A18(0.0f, 0.15f);
        func_L01_0046B458(position, 25, 0x7F207F7F, 0, spin, &velocity, size * 0.1f, size, 0.003f, 0);
        func_L01_0046B458(position, 25, 0x7F7F7F7F, 1, -spin, &velocity, size * 0.07f, size * 0.7f, 0.003f, 0);
    }
}
/* localdecomp:end func_L01_00337F38 */

/* localdecomp:start func_L01_00338230 */
#include "vu0.h"
typedef struct { u8 pad[0x20]; Vec_337F38 pos; } State_00338230;
extern State_00338230 D_L01_001EAA00;
extern Vec_337F38 D_L01_001EAA20;
extern Vec_337F38 D_L01_001E29C0;
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_004660F8(void *, void *);
extern void func_L01_00466588(void *, void *, u32, u32, s32, s32, f32);
void func_L01_00338230(u8 *m)
{
    Vec_337F38 velocity;
    Vec_337F38 at;
    f32 angle, pitch, yaw;
    s32 i;
    f32 zero;
    f32 zero2;
    f32 spread;
    f32 jitter;
    State_00338230 *state;

    vec_sub_ab(&velocity, &D_L01_001E29C0, &D_L01_001EAA20);
    angle = -func_0038D160(func_0038CED8(&velocity), velocity.z);
    func_0038D160(velocity.x, velocity.y);
    for (i = 0; i < 20; i++) {
        zero = 0.0f;
        spread = 3.1415927f;
        pitch = func_0038DAB8(func_L01_00443A18(zero, spread), angle);
        yaw = func_0038DAB8(func_L01_00443A18(zero, spread), angle);
        func_00382760(&velocity, 0.2f, yaw, pitch);
        func_0038CE20(&at, &velocity, func_003824E0(1.0f, 3.0f));
        vec_add_ab(&at, &at, &D_L01_001EAA20);
        func_L01_004660F8(&at, &velocity);
    }
    state = &D_L01_001EAA00;
    for (i = 0; i < 10; i++) {
        zero2 = 0.0f;
        jitter = 0.1f;
        spread = 3.1415927f;
        at.x = state->pos.x + func_L01_00443A18(zero2, jitter);
        at.y = state->pos.y + func_L01_00443A18(zero2, jitter);
        at.z = state->pos.z + func_L01_00443A18(zero2, jitter);
        pitch = func_0038DAB8(func_L01_00443A18(zero2, spread), angle);
        yaw = func_0038DAB8(func_L01_00443A18(zero2, spread), angle);
        func_00382760(&velocity, 0.05f, yaw, pitch);
        func_L01_00466588(&at, &velocity, 0x4F007FFF, 0x1FFFFFFF, func_00382498(8, 17), 1, 20000.0f);
    }
    if (*(s16 *)(*(u8 **)(m + 0x68) + 0x78) == 40) func_L01_00337F38((f32 *)&D_L01_001EAA20, 10);
}
/* localdecomp:end func_L01_00338230 */

/* localdecomp:start func_L01_003384B0 */
extern u8 D_00142CBA[];
extern u8 *D_L01_001E0028;
typedef struct { u8 pad[0x25C0]; void *hero; } Hero_003384B0;
extern Hero_003384B0 D_001A4BE0_003384B0;
__asm__(".extern D_001A4BE0_003384B0,16");
void func_L01_003384B0(u8 *obj) {
    extern f32 func_0038CF00(void *,void *);
    extern s32 func_L01_002F8D40(void *,void *,s32,f32,f32);
    extern s32 func_L01_0044AF68(void *);
    extern s32 func_L01_0030F4E8(void *);
    u8 *p;
    f32 range=2.7f;
    if (D_00142CBA[0]) range=10.0f;
    p=D_L01_001E0028;
    if (p) do {
        s32 r;
        s32 state=p[0x20];
        if (state==254) break;
        if (state==253) break;
        if (p && *(u8 **)(p+0x24) && (*(u8 **)(p+0x24))[0x46]==19) {
            if (func_0038CF00(p+0x10,obj+0x10)<range) {
                r=func_L01_002F8D40(p,D_001A4BE0_003384B0.hero,0,func_003824E0(-30.0f,30.0f)*0.017453292f,0.0f);
            } else goto next;
        } else {
            if (!func_L01_0044AF68(p)) goto next;
            if (func_0038CF00(p+0x10,obj+0x10)<range) r=func_L01_0030F4E8(p);
            else goto next;
        }
        if (r) break;
    next:
        p=*(u8 **)(p+0x28);
    } while (p);
}
/* localdecomp:end func_L01_003384B0 */

/* localdecomp:start func_L01_00338628 */
extern u8 D_001A4BE0[];
extern f32 func_0038D160(f32 y, f32 x);
extern f32 func_0038DBA0(f32 a, f32 b);
extern f32 func_0038CEA8(void *v);
extern void func_0038CF68(void *out, void *in, f32 s);

/* wrench_line_shorten: shortens a line from the hero by its angle off his facing (hero yaw at
 * D_001A4BE0 + 0x98): full length at 0, down to 70% at 105 degrees and beyond. */
void func_L01_00338628(f32 *line)
{
    f32 shorten_at = 1.8325957f; /* 105 degrees */
    f32 out_yaw;
    f32 off;

    out_yaw = func_0038D160(line[0], line[1]);
    off = func_0038DBA0(*(f32 *)(D_001A4BE0 + 0x98), out_yaw);
    if (shorten_at < off) {
        off = shorten_at;
    }
    /* 0.3: the most it shortens by */
    func_0038CF68(line, line, func_0038CEA8(line) * ((shorten_at - off) / shorten_at * 0.3f + 0.7f));
}
/* localdecomp:end func_L01_00338628 */
