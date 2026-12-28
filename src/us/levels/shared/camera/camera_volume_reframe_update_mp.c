#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/pad.h"
#include "structs/moby.h"
/* localdecomp:start func_L39_00570DF0 */
typedef vu0_v4 V;
typedef vu0_q Q;
typedef struct {
    /* 0x00 */ V pos;
    /* 0x10 */ int unk_10;
    /* 0x14 */ float angle;
    /* 0x18 */ float yaw;
    /* 0x1C */ struct LevelCamerasMpInfo *info;
} Row;
typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ float height;
    /* 0x08 */ float along;
    /* 0x0C */ float fc;
    /* 0x10 */ float unk_10;
    /* 0x14 */ float unk_14;
    /* 0x18 */ float unk_18;
    /* 0x1C */ char p1c[12];
    /* 0x28 */ float turn;
} Sub20;
typedef struct {
    /* 0x00 */ char v[16];
    /* 0x10 */ char pad[0xC0];
    /* 0xD0 */ float height;
} Sub60;
typedef struct {
    /* 0x00 */ char a[16];
    /* 0x10 */ char b[16];
    /* 0x20 */ char p[12];
    /* 0x2C */ float dist;
    /* 0x30 */ float along;
} Sub180;
typedef struct {
    /* 0x00 */ char p[0x20];
    /* 0x20 */ V pos;
    /* 0x30 */ int value;
} Sub210;
typedef struct {
    /* 0x000 */ V pos;
    /* 0x010 */ char unk_10[16];
    /* 0x020 */ Sub20 unk_20;
    /* 0x04C */ char p4c[0x14];
    /* 0x060 */ Sub60 unk_60;
    /* 0x134 */ char unk_134[0x4C];
    /* 0x180 */ Sub180 unk_180;
    /* 0x1B4 */ char p1b4[0x5C];
    /* 0x210 */ Sub210 unk_210;
} Control;
typedef struct {
    /* 0x00 */ char pad[0x30];
    /* 0x30 */ V pos;
    /* 0x40 */ char unk_40[0x30];
    /* 0x70 */ Control *control;
} Moby;
typedef struct {
    /* 0x00 */ char pad[0x40];
    /* 0x40 */ V pos;
    /* 0x50 */ char unk_50[0x30];
    /* 0x80 */ V dir;
} Cam;
typedef struct {
    /* 0x000 */ char pad[0x50];
    /* 0x050 */ Moby *moby;
    /* 0x054 */ char unk_54[0xFC];
    /* 0x150 */ Cam cam;
    /* 0x1E0 */ char pe0[0x280];
} Ent;
extern Ent mp_game_cameras_us[];
extern Row *level_cameras_mp_us;
__asm__(".extern D_L39_0024B950, 16");
extern Row *D_001E00C0_sda;
extern struct Pad *mp_active_pad_us;
__asm__(".extern D_L39_002412E4, 16");
extern int D_001E03B4_sda;
extern int camera_volume_hero_inside_mp_us(struct Moby *),camera_follow_claim(struct Moby *);
extern int hero_pad_button_for_mp_us(int,int);
extern void camera_follow_release(struct Moby *);
extern float fast_atan2_us(float,float),angle_between_us(float,float),angle_sub_us(float,float);
extern float vec3_dot_us(void *,void *),vec_length_us(void *);
extern void vec_scale_us(void *,void *,float);
extern float fast_sin_us(float),fast_cos_us(float);
extern void camera_set_distance(int,int,float,float),camera_no_push_back(int),camera_set_height(int,float,float),camera_set_look_height(int,int,float,float);
extern void camera_set_tilt(int,float),camera_set_arm_drag(int,int),camera_set_extra_yaw_us(int,float,float,float);

typedef struct {
    /* 0x000 */ u8 pad_00[0xA0];
    /* 0x0A0 */ vu0_q unk_A0;
    /* 0x0B0 */ u8 pad_B0[0x10];
    /* 0x0C0 */ vu0_q camera_pos;
    /* 0x0D0 */ u8 pad_D0[0x40];
    /* 0x110 */ vu0_q unk_110;
} CameraVolumeReframeUpdateMpData;


/* Updates a fixed-camera moby's state: leaves when its state is off, otherwise turns its yaw toward
 * the player's camera position, and sets the camera distance, height, look height and tilt with the
 * camera_set_* helpers. */
void camera_volume_reframe_update_mp_us(struct Moby *o) {
    V pos,delta,temp,remainder;
    V *dir;
    Ent *ent=&mp_game_cameras_us[*(s32 *)&o->prev_state];
    struct LevelCamerasMpInfo *info=level_cameras_mp_us[*(s16 *)&o->bsphere_class.y].info;
    Cam *cam=&ent->cam;
    float angle,dot,theta,tanvalue;
    if(camera_volume_hero_inside_mp_us(o)) {
        if(camera_follow_claim(o)<=0) {
            if(*(s32 *)&info->state) info->flag26=1;
            *(s32 *)&info->state=0;
            return;
        }
        if((mp_active_pad_us->held & hero_pad_button_for_mp_us(4,0)) && D_001E03B4_sda>=11) {
            if(*(s32 *)&info->state) info->flag26=1;
            *(s32 *)&info->state=0;
            camera_follow_release(o);
            return;
        }
    } else {
        if(*(s32 *)&info->state) info->flag26=1;
        *(s32 *)&info->state=0;
        camera_follow_release(o);
        return;
    }
    if(*(s32 *)&info->state<2) {
        if(info->angle==0 && info->yaw==0) {
            info->angle=D_001E00C0_sda[*(s16 *)&o->bsphere_class.y].angle;
            info->yaw=D_001E00C0_sda[*(s16 *)&o->bsphere_class.y].yaw;
        }
        angle=fast_atan2_us(cam->pos.x-level_cameras_mp_us[*(s16 *)&o->bsphere_class.y].pos.x,cam->pos.y-level_cameras_mp_us[*(s16 *)&o->bsphere_class.y].pos.y);
        if(angle_between_us(info->yaw,angle)>DEG_TO_RAD(2.0f)) info->height[1]=angle_sub_us(info->yaw,angle);
        pos.x=level_cameras_mp_us[*(s16 *)&o->bsphere_class.y].pos.x;
        pos.y=level_cameras_mp_us[*(s16 *)&o->bsphere_class.y].pos.y;
        pos.z=level_cameras_mp_us[*(s16 *)&o->bsphere_class.y].pos.z;
        pos.w=0;
        dir=&cam->dir;
        vec_sub_ab(&delta,&pos,&cam->pos);
        dot=vec3_dot_us(&delta,dir);
        vec_scale_us(&temp,dir,dot);
        vec_sub_ab(&remainder,&delta,&temp);
        info->dist=vec_length_us(&remainder);
        theta=info->angle;
        info->along=-dot;
        if(fabs_asm(theta)==DEG_TO_RAD(90.0f)) info->height[0]=0;
        else {
            tanvalue=fast_sin_us(theta);
            tanvalue=tanvalue/fast_cos_us(theta);
            info->height[0]=info->along-info->dist*tanvalue;
        }
        {
            Moby *m=ent->moby;
            Control *c;
            Q cameraPos;
            Sub180 *a; Sub20 *b; Sub60 *d; Sub210 *e;
            m->pos=pos;
            c=m->control;
            a=&c->unk_180;
            b=&c->unk_20;
            d=&c->unk_60;
            e=&c->unk_210;
            a->dist=info->dist; a->along=info->along;
            b->turn=info->height[1]; d->height=info->height[0];
            vec_scale_us(&temp,&cam->dir,-a->along);
            vec_add_ba((char*)c+0xB0,&cam->pos,&temp);
            vec_sub_ba(&a->a,&pos,(char*)c+0xB0);
            *(Q *)c->unk_180.b=*(Q *)&c->unk_180;
            vec_scale_us(&temp,&cam->dir,-d->height);
            vec_add_ab((char*)c+0xA0,&cam->pos,&temp);
            ((CameraVolumeReframeUpdateMpData *)c)->unk_110=((CameraVolumeReframeUpdateMpData *)c)->unk_A0;
            cameraPos=*(Q*)&cam->pos;
            *(Q *)&c->unk_60=cameraPos;
            ((CameraVolumeReframeUpdateMpData *)c)->camera_pos=cameraPos;
            c->pos=m->pos;
            *(Q *)&c->unk_210.pos=*(Q*)&m->pos;
            e->value=0; b->unk_14=0;
            b->height=d->height; b->along=a->along; b->unk_02=0;
            b->unk_18=b->unk_14; b->unk_10=b->unk_14; b->fc=b->unk_14;
        }
    }
    if(++(*(s32 *)&info->state)>200)*(s32 *)&info->state=200;
    if(info->dist!=0) {camera_set_distance(*(s32 *)&o->prev_state,0,info->dist,0.003f);camera_no_push_back(*(s32 *)&o->prev_state);}
    if(info->along!=0)camera_set_height(*(s32 *)&o->prev_state,info->along,0.003f);
    if(info->height[0]!=0)camera_set_look_height(*(s32 *)&o->prev_state,0,info->height[0],0.005f);
    if(info->was_asked!=0)camera_set_tilt(*(s32 *)&o->prev_state,info->was_asked*DEG_TO_RAD(1.0f));
    if(info->flag24==0)camera_set_arm_drag(*(s32 *)&o->prev_state,0);
    if(info->height[1]!=0)camera_set_extra_yaw_us(*(s32 *)&o->prev_state,info->height[1],60,60);
}
/* localdecomp:end func_L39_00570DF0 */
