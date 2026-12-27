#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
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
#include "structs/pad.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_002FC8E8 */
extern struct Hero hero_us;
extern struct Pad *hero_pad_us;
extern u16 D_001A8EA4[];
/* Update of the thruster-pack's flame moby: decides from the hero's state whether the thruster is
   firing, grows the flame when it starts, keeps it and emits smoke while it lasts, and shrinks it
   when it stops. Removes itself if the thruster-pack is no longer worn. */
void thruster_pack_update_us(struct Moby *self)
{
    extern s32 hero_item_in_slot(s32);
    extern s32 pad_button_for_us(s32,s32);
    extern void moby_remove_us(void *);
    extern void help_show(s32,s32);
    extern void thruster_pack_flame_draw(u8 *);
    extern void (draw_callback_add)(void (*)(u8 *),u8 *);
    extern s32 timer_tick_us(s32 *);
    extern void thruster_pack_emit_smoke_us(struct Moby *);
    s32 active=0;
    struct ThrusterPackEmitSmokeVars *v=self->pvar;
    if((hero_us.item_slots[3].item==3 || hero_item_in_slot(3)==8) && (self->state==1 || self->state==3)) {
        struct Hero *h=&hero_us;
        if((u32)(*(s32 *)&h->state-11)<4 || (*(s32 *)&h->state==27 && (*(u8 **)&h->body_moby)[0x42]==(*(u8 **)&h->body_moby)[0x43] && *(f32 *)&h->anim_frame>=6.0f && *(f32 *)&h->anim_frame<=16.0f)) {if(!*(u8 *)&h->past_jump_apex)active=1;}
        if(hero_us.state==135 && (hero_pad_us->held&pad_button_for_us(64,0))) active=1;
        if(hero_us.state==16 && hero_us.state_timer<=43)active=1;
        if(hero_us.state==33 && (hero_us.state_timer<15 || (hero_us.state_timer>=34 && hero_us.air_frames)))active=1;
        if(hero_us.state==8)active=1;
        if(hero_us.state==135)active=1;
        if(hero_us.pack_moves_locked)active=0;
    }
    switch(self->state) {
    case 0:
        self->state=1;
        self->mode_flags|=1;
        self->update_dist=255;
        self->position.z+=0.5f;
        break;
    case 1:
        if((hero_item_in_slot(3)!=3 && hero_item_in_slot(3)!=8) || !hero_us.item_slots[3].moby2) {
            moby_remove_us(self);
            return;
        }
        if(!D_001A8EA4[0] && hero_us.item_slots[3].item==3)help_show(0x18CD,0x161);
        if(active) {
            self->state=2;
            v->timer=2;
            v->cone_scale_step=0.00625f;
            v->unk_34=0.1f;
            v->unk_38=0.025f;
            v->flame_scale_step=0.0125f;
            v->cone_scale=0;
            v->unk_24=0;
            v->unk_28=0;
            v->flame_scale=0;
        }
        break;
    case 2:
        v->cone_scale+=v->cone_scale_step;
        v->unk_24+=v->unk_34;
        v->unk_28+=v->unk_38;
        v->flame_scale+=v->flame_scale_step;
        v->owner=hero_us.item_slots[3].moby;
        (draw_callback_add)(thruster_pack_flame_draw,self);
        if(timer_tick_us(&v->timer)) {
            f32 c, b, a;
            self->state=3;
            a=0.0125f;
            b=0.2f;
            c=0.05f;
            v->flame_scale=0.025f;
            v->cone_scale=a;
            v->unk_24=b;
            v->unk_28=c;
            v->active=0;
        }
        break;
    case 3:
        v->owner=hero_us.item_slots[3].moby;
        (draw_callback_add)(thruster_pack_flame_draw,self);
        if(!active) {
            self->state=4;
            v->timer=8;
            v->cone_scale_step=0.00156250002f;
            v->unk_34=0.0250000004f;
            v->unk_38=0.00625000009f;
            v->flame_scale_step=0.00312500005f;
        } else {
            v->cone_scale=0.0125f;
            thruster_pack_emit_smoke_us(self);
        }
        break;
    case 4:
        if(timer_tick_us(&v->timer))self->state=1;
        else {
            v->cone_scale-=v->cone_scale_step;
            v->unk_24-=v->unk_34;
            v->unk_28-=v->unk_38;
            v->flame_scale-=v->flame_scale_step;
            v->owner=hero_us.item_slots[3].moby;
            (draw_callback_add)(thruster_pack_flame_draw,self);
        }
        break;
    }
}
/* localdecomp:end func_L01_002FC8E8 */
