/* NTSC-U counterpart of func_L01_002FC910 (src/levels/shared/L01_002F7800.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"

/* localdecomp:start func_L01_002FC8E8 */
typedef struct {
    u8 pad0[0x1B8]; s32 frame;
    u8 pad1BC[0x36E - 0x1BC]; s16 h36E;
    u8 pad370[0x46E - 0x370]; u8 disabled;
    u8 pad46F[0xC18 - 0x46F]; f32 anim;
    u8 padC1C[0x12F0 - 0xC1C]; void *backpack,*clank;
    u8 pad12F8[0x1318 - 0x12F8]; s32 item;
    u8 pad131C[0x25C0 - 0x131C]; u8 *moby;
    s32 state;
    u8 pad25C8[0x2884 - 0x25C8]; s16 suppressed;
} Hero_002FC910;
typedef struct {
    s32 timer,kind; void *owner; s32 active;
    u8 pad10[0x20 - 0x10];
    f32 a,b,c,d,da,db,dc,dd;
} Vars_002FC910;
extern Hero_002FC910 D_001A4BE0;
extern u8 *D_001D52FC;
extern u16 D_001A8EA4[];
void func_L01_002FC8E8(u8 *self)
{
    extern s32 func_L01_004E5470(s32);
    extern s32 func_0039E928(s32,s32);
    extern void func_003BD360(void *);
    extern void func_L01_00417F60(s32,s32);
    extern void func_L01_002FBCA8(u8 *);
    extern void (func_L01_004026A0)(void (*)(u8 *),u8 *);
    extern s32 func_00388398(s32 *);
    extern void func_L01_002FC3C0(u8 *);
    s32 active=0;
    Vars_002FC910 *v=*(Vars_002FC910 **)(self+0x68);
    if((D_001A4BE0.item==3 || func_L01_004E5470(3)==8) && (self[0x20]==1 || self[0x20]==3)) {
        Hero_002FC910 *h=&D_001A4BE0;
        if((u32)(h->state-11)<4 || (h->state==27 && h->moby[0x42]==h->moby[0x43] && h->anim>=6.0f && h->anim<=16.0f)) {if(!h->disabled)active=1;}
        if(D_001A4BE0.state==135 && (*(s32 *)(D_001D52FC+0x1A0)&func_0039E928(64,0))) active=1;
        if(D_001A4BE0.state==16 && D_001A4BE0.frame<=43)active=1;
        if(D_001A4BE0.state==33 && (D_001A4BE0.frame<15 || (D_001A4BE0.frame>=34 && D_001A4BE0.h36E)))active=1;
        if(D_001A4BE0.state==8)active=1;
        if(D_001A4BE0.state==135)active=1;
        if(D_001A4BE0.suppressed)active=0;
    }
    switch(self[0x20]) {
    case 0:
        self[0x20]=1;
        *(u16 *)(self+0x34)|=1;
        self[0x30]=255;
        *(f32 *)(self+0x18)+=0.5f;
        break;
    case 1:
        if((func_L01_004E5470(3)!=3 && func_L01_004E5470(3)!=8) || !D_001A4BE0.clank) {
            func_003BD360(self);
            return;
        }
        if(!D_001A8EA4[0] && D_001A4BE0.item==3)func_L01_00417F60(0x18CD,0x161);
        if(active) {
            self[0x20]=2;
            v->timer=2;
            v->da=0.00625f;
            v->db=0.1f;
            v->dc=0.025f;
            v->dd=0.0125f;
            v->a=0;
            v->b=0;
            v->c=0;
            v->d=0;
        }
        break;
    case 2:
        v->a+=v->da;
        v->b+=v->db;
        v->c+=v->dc;
        v->d+=v->dd;
        v->owner=D_001A4BE0.backpack;
        (func_L01_004026A0)(func_L01_002FBCA8,self);
        if(func_00388398(&v->timer)) {
            f32 c, b, a;
            self[0x20]=3;
            a=0.0125f;
            b=0.2f;
            c=0.05f;
            v->d=0.025f;
            v->a=a;
            v->b=b;
            v->c=c;
            v->active=0;
        }
        break;
    case 3:
        v->owner=D_001A4BE0.backpack;
        (func_L01_004026A0)(func_L01_002FBCA8,self);
        if(!active) {
            self[0x20]=4;
            v->timer=8;
            v->da=0.00156250002f;
            v->db=0.0250000004f;
            v->dc=0.00625000009f;
            v->dd=0.00312500005f;
        } else {
            v->a=0.0125f;
            func_L01_002FC3C0(self);
        }
        break;
    case 4:
        if(func_00388398(&v->timer))self[0x20]=1;
        else {
            v->a-=v->da;
            v->b-=v->db;
            v->c-=v->dc;
            v->d-=v->dd;
            v->owner=D_001A4BE0.backpack;
            (func_L01_004026A0)(func_L01_002FBCA8,self);
        }
        break;
    }
}
/* localdecomp:end func_L01_002FC8E8 */
