#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
/* localdecomp:start func_L39_00570DF0 */
typedef vu0_v4 V;
typedef vu0_q Q;
typedef struct { char pad[0x20]; int state; s16 flag24,flag26; float rate,angle,yaw,d34,dist,along,height,turn; } Info;
typedef struct { V pos; int p10; float angle,yaw; Info *info; } Row;
typedef struct { char pad[0x84]; s16 index; char p86[14]; int id; } Obj;
typedef struct { s16 f0,f2; float f4,f8,fc,f10,f14,f18; char p1c[12]; float turn; } Sub20;
typedef struct { char v[16]; char pad[0xC0]; float height; } Sub60;
typedef struct { char a[16],b[16]; char p[12]; float dist,along; } Sub180;
typedef struct { char p[0x20]; V pos; int value; } Sub210;
typedef struct { V pos; char p10[16]; Sub20 s20; char p4c[0x14]; Sub60 s60; char p134[0x4C]; Sub180 s180; char p1b4[0x5C]; Sub210 s210; } Control;
typedef struct { char pad[0x30]; V pos; char p40[0x30]; Control *control; } Moby;
typedef struct { char pad[0x40]; V pos; char p50[0x30]; V dir; } Cam;
typedef struct { char pad[0x50]; Moby *moby; char p54[0xFC]; Cam cam; char pe0[0x280]; } Ent;
typedef struct {char p[0x1A0]; int mask;} Game;
extern Ent mp_game_cameras_us[];
extern Row *level_cameras_mp_us;
__asm__(".extern D_L39_0024B950, 16");
extern Row *D_001E00C0_sda;
extern Game *mp_active_pad_us;
__asm__(".extern D_L39_002412E4, 16");
extern int D_001E03B4_sda;
extern int camera_volume_hero_inside_mp_us(Obj *),camera_follow_claim(Obj *);
extern int hero_pad_button_for_mp_us(int,int);
extern void camera_follow_release(Obj *);
extern float func_00388A28(float,float),func_00389468(float,float),func_003893C8(float,float);
extern float func_00388730(void *,void *),func_00388770(void *);
extern void func_003886E8(void *,void *,float);
extern float func_00388978(float),func_00388960(float);
extern void camera_set_distance(int,int,float,float),camera_no_push_back(int),camera_set_height(int,float,float),camera_set_look_height(int,int,float,float);
extern void camera_set_tilt(int,float),camera_set_arm_drag(int,int),camera_set_extra_yaw(int,float,float,float);

/* Updates a fixed-camera moby's state: leaves when its state is off, otherwise turns its yaw toward
 * the player's camera position, and sets the camera distance, height, look height and tilt with the
 * camera_set_* helpers. */
void camera_volume_reframe_update_mp_us(Obj *o) {
    V pos,delta,temp,remainder;
    V *dir;
    Ent *ent=&mp_game_cameras_us[o->id];
    Info *info=level_cameras_mp_us[o->index].info;
    Cam *cam=&ent->cam;
    float angle,dot,theta,tanvalue;
    if(camera_volume_hero_inside_mp_us(o)) {
        if(camera_follow_claim(o)<=0) {
            if(info->state) info->flag26=1;
            info->state=0;
            return;
        }
        if((mp_active_pad_us->mask & hero_pad_button_for_mp_us(4,0)) && D_001E03B4_sda>=11) {
            if(info->state) info->flag26=1;
            info->state=0;
            camera_follow_release(o);
            return;
        }
    } else {
        if(info->state) info->flag26=1;
        info->state=0;
        camera_follow_release(o);
        return;
    }
    if(info->state<2) {
        if(info->angle==0 && info->yaw==0) {
            info->angle=D_001E00C0_sda[o->index].angle;
            info->yaw=D_001E00C0_sda[o->index].yaw;
        }
        angle=func_00388A28(cam->pos.x-level_cameras_mp_us[o->index].pos.x,cam->pos.y-level_cameras_mp_us[o->index].pos.y);
        if(func_00389468(info->yaw,angle)>0.034906585f) info->turn=func_003893C8(info->yaw,angle);
        pos.x=level_cameras_mp_us[o->index].pos.x;
        pos.y=level_cameras_mp_us[o->index].pos.y;
        pos.z=level_cameras_mp_us[o->index].pos.z;
        pos.w=0;
        dir=&cam->dir;
        vec_sub_ab(&delta,&pos,&cam->pos);
        dot=func_00388730(&delta,dir);
        func_003886E8(&temp,dir,dot);
        vec_sub_ab(&remainder,&delta,&temp);
        info->dist=func_00388770(&remainder);
        theta=info->angle;
        info->along=-dot;
        if(fabs_asm(theta)==1.57079637f) info->height=0;
        else {
            tanvalue=func_00388978(theta);
            tanvalue=tanvalue/func_00388960(theta);
            info->height=info->along-info->dist*tanvalue;
        }
        {
            Moby *m=ent->moby;
            Control *c;
            Q cameraPos;
            Sub180 *a; Sub20 *b; Sub60 *d; Sub210 *e;
            *(Q*)&m->pos=*(Q*)&pos;
            c=m->control;
            a=&c->s180;
            b=&c->s20;
            d=&c->s60;
            e=&c->s210;
            a->dist=info->dist; a->along=info->along;
            b->turn=info->turn; d->height=info->height;
            func_003886E8(&temp,&cam->dir,-a->along);
            vec_add_ba((char*)c+0xB0,&cam->pos,&temp);
            vec_sub_ba(&a->a,&pos,(char*)c+0xB0);
            *(Q*)((char*)c+0x190)=*(Q*)((char*)c+0x180);
            func_003886E8(&temp,&cam->dir,-d->height);
            vec_add_ab((char*)c+0xA0,&cam->pos,&temp);
            *(Q*)((char*)c+0x110)=*(Q*)((char*)c+0xA0);
            cameraPos=*(Q*)&cam->pos;
            *(Q*)((char*)c+0x60)=cameraPos;
            *(Q*)((char*)c+0xC0)=cameraPos;
            *(Q*)&c->pos=*(Q*)&m->pos;
            *(Q*)((char*)c+0x230)=*(Q*)&m->pos;
            e->value=0; b->f14=0;
            b->f4=d->height; b->f8=a->along; b->f2=0;
            b->f18=b->f14; b->f10=b->f14; b->fc=b->f14;
        }
    }
    if(++info->state>200)info->state=200;
    if(info->dist!=0) {camera_set_distance(o->id,0,info->dist,0.003f);camera_no_push_back(o->id);}
    if(info->along!=0)camera_set_height(o->id,info->along,0.003f);
    if(info->height!=0)camera_set_look_height(o->id,0,info->height,0.005f);
    if(info->rate!=0)camera_set_tilt(o->id,info->rate*0.017453292f);
    if(info->flag24==0)camera_set_arm_drag(o->id,0);
    if(info->turn!=0)camera_set_extra_yaw(o->id,info->turn,60,60);
}
/* localdecomp:end func_L39_00570DF0 */
