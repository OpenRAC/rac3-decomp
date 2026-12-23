#include "names/us/levels/shared.h"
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
} ThrusterHeroView;
typedef struct {
    s32 timer,kind; void *owner; s32 active;
    u8 pad10[0x20 - 0x10];
    f32 a,b,c,d,da,db,dc,dd;
} ThrusterFlameVars;
extern ThrusterHeroView hero_us;
extern u8 *hero_pad_us;
extern u16 D_001A8EA4[];
void func_L01_002FC8E8(u8 *self)
{
    extern s32 hero_item_in_slot(s32);
    extern s32 func_0039E928(s32,s32);
    extern void func_003BD360(void *);
    extern void help_show(s32,s32);
    extern void thruster_pack_flame_draw(u8 *);
    extern void (draw_callback_add)(void (*)(u8 *),u8 *);
    extern s32 func_00388398(s32 *);
    extern void thruster_pack_emit_smoke_us(u8 *);
    s32 active=0;
    ThrusterFlameVars *v=*(ThrusterFlameVars **)(self+0x68);
    if((hero_us.item==3 || hero_item_in_slot(3)==8) && (self[0x20]==1 || self[0x20]==3)) {
        ThrusterHeroView *h=&hero_us;
        if((u32)(h->state-11)<4 || (h->state==27 && h->moby[0x42]==h->moby[0x43] && h->anim>=6.0f && h->anim<=16.0f)) {if(!h->disabled)active=1;}
        if(hero_us.state==135 && (*(s32 *)(hero_pad_us+0x1A0)&func_0039E928(64,0))) active=1;
        if(hero_us.state==16 && hero_us.frame<=43)active=1;
        if(hero_us.state==33 && (hero_us.frame<15 || (hero_us.frame>=34 && hero_us.h36E)))active=1;
        if(hero_us.state==8)active=1;
        if(hero_us.state==135)active=1;
        if(hero_us.suppressed)active=0;
    }
    switch(self[0x20]) {
    case 0:
        self[0x20]=1;
        *(u16 *)(self+0x34)|=1;
        self[0x30]=255;
        *(f32 *)(self+0x18)+=0.5f;
        break;
    case 1:
        if((hero_item_in_slot(3)!=3 && hero_item_in_slot(3)!=8) || !hero_us.clank) {
            func_003BD360(self);
            return;
        }
        if(!D_001A8EA4[0] && hero_us.item==3)help_show(0x18CD,0x161);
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
        v->owner=hero_us.backpack;
        (draw_callback_add)(thruster_pack_flame_draw,self);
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
        v->owner=hero_us.backpack;
        (draw_callback_add)(thruster_pack_flame_draw,self);
        if(!active) {
            self[0x20]=4;
            v->timer=8;
            v->da=0.00156250002f;
            v->db=0.0250000004f;
            v->dc=0.00625000009f;
            v->dd=0.00312500005f;
        } else {
            v->a=0.0125f;
            thruster_pack_emit_smoke_us(self);
        }
        break;
    case 4:
        if(func_00388398(&v->timer))self[0x20]=1;
        else {
            v->a-=v->da;
            v->b-=v->db;
            v->c-=v->dc;
            v->d-=v->dd;
            v->owner=hero_us.backpack;
            (draw_callback_add)(thruster_pack_flame_draw,self);
        }
        break;
    }
}
/* localdecomp:end func_L01_002FC8E8 */
