#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/vector.h"
#include "structs/pad.h"
/* localdecomp:start func_L19_003CBDA8 */
typedef unsigned int u128 __attribute__((mode(TI)));
typedef float Vec[4] __attribute__((aligned(16)));
typedef struct NData {
    /* 0x00 */ char pad[136];
    /* 0x88 */ float angle;
    /* 0x8C */ int x;
    /* 0x90 */ int index;
    /* 0x94 */ float timer;
    /* 0x98 */ float factor;
    /* 0x9C */ int y;
    /* 0xA0 */ int status;
} NData;
typedef struct Obj {
    /* 0x00 */ char unk_00[16];
    /* 0x10 */ Vec pos;
    /* 0x50 */ u8 state;
    /* 0x51 */ char p21[19];
    /* 0x64 */ u16 flags;
    /* 0x66 */ char p36[50];
    /* 0x98 */ int *data;
    /* 0x9C */ char p6c[42];
    /* 0xC6 */ u16 timer;
    /* 0xC8 */ char p98[36];
    /* 0xEC */ u8 started;
} Obj;
extern int D_001D66D4_sda;
extern int D_L19_001D66D0_003CBDA8;
__asm__(".extern D_L19_001D66D0_003CBDA8, 16");
extern int level_current_us;
__asm__(".extern D_001D545C, 16");
extern u8 progress_flags_us[];
extern Obj *D_L19_001DF71C_003CBDA8;
__asm__(".extern D_L19_001DF71C_003CBDA8, 16");
extern u8 *D_L19_001DF800_003CBDA8;
__asm__(".extern D_L19_001DF800_003CBDA8, 16");
extern u8 *D_001DF800_sda;
extern u8 hero_position_us[];
extern struct Hero hero_us;
extern s16 D_001A7464[];
extern int message_slot_owner_thran_us[];
extern struct Pad *hero_pad_us;
__asm__(".extern D_001D52FC, 16");
extern float D_001DF050_sda;
extern Vec D_L19_001E2080_003CBDA8[];
typedef struct Cam {
    /* 0x00 */ char pad[32];
    /* 0x20 */ float strength;
    /* 0x24 */ int unk;
    /* 0x28 */ int duration;
    /* 0x2C */ int value;
} Cam;
extern Cam D_L19_001E2100_003CBDA8;
extern int level_chunk_is_current_at(void *);
extern void moby_set_triggered(Obj *,int);
extern void moby_set_state(Obj *,int,int);
extern int moby_group_count(int,int,int);
extern int point_in_cuboid_us(void *,int,int);
extern int message_slot_show(int,int,int,int,int,int,int);
extern void fade_to_black_us(int);
extern void level_chunk_load(int,int);
extern void hero_teleport(void *,void *,int,int);
extern int moby_state_entered(Obj *);
extern void camera_scripted_set(int,void *,void *,int,int,int);
extern void hero_change_state_thran_us(int,int);
extern float vec_distance_xy_us(void *,void *);
extern float fast_atan2_us(float,float);
extern void camera_scripted_set_position(int,void *);
extern void camera_scripted_set_angles(int,void *);
extern int moby_play_sound_us(int,int,Obj *);
extern void math_lerp_vec4_us(void *,void *,void *,float);
extern void catmull_rom_vec3(void *,void *,void *,void *,void *,float);
extern void vec_scale_us(void *,void *,float);
extern void camera_end_current(int,int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 pad_34[0x4C];
} ScriptedSequenceControllerUpdateSdaEntry;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 pad_34[0x44];
    /* 0x78 */ float unk_78;
    /* 0x7C */ u8 pad_7C[0x4];
} ScriptedSequenceControllerUpdateDataEntry;



/* Steps a trigger moby's state machine for a scripted camera sequence: checks the hero is inside
 * its cuboid, then in later states points the scripted camera at moby targets, lerps between
 * positions, and turns those mobys 180 degrees. */
void scripted_sequence_controller_update_us(Obj *o) {
    Vec a,b,c,d,e; u128 v1,v2,vr;
    struct ScriptedSequenceControllerRecord *p; NData *q; Obj *m; Obj *n; float t;
    if (!level_chunk_is_current_at(&o->pos)) return;
    if ((unsigned)(D_001D66D4_sda-1)<2) return;
    if (D_L19_001D66D0_003CBDA8==1) return;
    if (D_L19_001D66D0_003CBDA8==2) return;
    p=o->data;
    if(o->state==0) {
        if(progress_flags_us[p->unk_08+level_current_us*16]&0x80) {
            moby_set_triggered((Obj *)((u8 *)D_L19_001DF71C_003CBDA8+p->unk_14*256),1);
            moby_set_state(o,3,-1);
        } else { p->unk_0C=0; moby_set_state(o,1,-1); }
    }
    if(o->state==1) {
        if(!(progress_flags_us[p->unk_08+level_current_us*16]&0x80)) {
            if(!moby_group_count(p->group,-1,0)) {
                if(point_in_cuboid_us(hero_position_us,p->cuboid_index2,0) && !o->started) moby_set_state(o,5,-1);
                else if(point_in_cuboid_us(hero_position_us,p->cuboid_index,0)) {
                    message_slot_show(0,9,0x1420,1,0,0,0);
                    if(message_slot_owner_thran_us[0]==9) if(hero_pad_us->pressed==16) {
                        fade_to_black_us(30); D_001DF050_sda=1.0f;
                        level_chunk_load(1,0);
                        hero_teleport(D_L19_001DF800_003CBDA8+p->unk_10*128+0x30,D_L19_001DF800_003CBDA8+p->unk_10*128+0x70,0,1);
                    }
                }
            }
        } else { D_001A7464[0]=0; moby_set_triggered((Obj *)((u8 *)D_L19_001DF71C_003CBDA8+p->unk_14*256),1); moby_set_state(o,3,-1); }
    }
    if(o->state==5) {
        if(moby_state_entered(o)) { camera_scripted_set(0,D_L19_001E2080_003CBDA8,D_L19_001E2080_003CBDA8+1,0,0,0); hero_change_state_thran_us(116,1); }
        *(u128 *)&b=*(u128 *)&(((Obj *)((u8 *)D_L19_001DF71C_003CBDA8+p->unk_28*256))->pos);
        *(u128 *)&a=*(u128 *)&(*(Vec *)&((ScriptedSequenceControllerUpdateDataEntry *)D_L19_001DF800_003CBDA8)[p->unk_44].unk_30);
        if(o->timer>=61) {moby_set_state(o,4,-1);hero_change_state_thran_us(0,1);}
        c[0]=0;
        c[1]=-fast_atan2_us(vec_distance_xy_us(&a,&b),b[2]-a[2]);
        c[2]=fast_atan2_us(b[0]-a[0],b[1]-a[1]);
        camera_scripted_set_position(0,&a);camera_scripted_set_angles(0,&c);
    }
    if(o->state==4) {
        m=(Obj *)((u8 *)D_L19_001DF71C_003CBDA8+p->unk_40*256);
        if(moby_state_entered(o)) {
            n=(Obj *)((u8 *)D_L19_001DF71C_003CBDA8+p->unk_40*256);
            q=(NData *)n->data;
            q->angle+=3.141592741f;
            q->status=-1;
            q->timer=60.0f;
            ((ScriptedSequenceControllerUpdateDataEntry *)D_L19_001DF800_003CBDA8)[q->index].unk_78+=3.141592741f;
            q->factor=1.0f;
            moby_set_state(n,4,-1);n->flags&=~2;
        }
        *(u128 *)&a=*(u128 *)&(*(Vec *)&((ScriptedSequenceControllerUpdateDataEntry *)D_L19_001DF800_003CBDA8)[p->unk_24].unk_30);*(u128 *)&b=*(u128 *)&(m->pos);b[2]+=8.0f;
        if(!o->started && o->timer>=61) {
            D_L19_001E2100_003CBDA8.strength=0.4f;
            D_L19_001E2100_003CBDA8.duration=90;
            D_L19_001E2100_003CBDA8.value=0;
            moby_play_sound_us(1,0,(Obj *)((u8 *)D_L19_001DF71C_003CBDA8+p->unk_40*256));o->started=1;
        }
        c[0]=0;c[1]=-fast_atan2_us(vec_distance_xy_us(&a,&b),b[2]-a[2]);c[2]=fast_atan2_us(b[0]-a[0],b[1]-a[1]);
        camera_scripted_set_position(0,&a);camera_scripted_set_angles(0,&c);
        if(o->timer>=151)moby_set_state(o,6,-1);
    }
    if(o->state==6) {
        t=o->timer;
        if(t<90.0f) {
            t/=90.0f;
            *(u128 *)&d=*(u128 *)&(*(Vec *)&((ScriptedSequenceControllerUpdateSdaEntry *)D_001DF800_sda)[p->unk_24].unk_30);*(u128 *)&e=*(u128 *)&(*(Vec *)&((ScriptedSequenceControllerUpdateSdaEntry *)D_001DF800_sda)[p->unk_44].unk_30);
            math_lerp_vec4_us(&a,&d,&e,t);
            *(u128 *)&b=*(u128 *)&(((Obj *)((u8 *)D_L19_001DF71C_003CBDA8+p->unk_40*256))->pos);b[2]+=8.0f;
            d[0]=0;d[1]=-fast_atan2_us(vec_distance_xy_us(&a,&b),b[2]-a[2]);d[2]=fast_atan2_us(b[0]-a[0],b[1]-a[1]);
            *(u128 *)&b=*(u128 *)&(*(Vec *)&((ScriptedSequenceControllerUpdateDataEntry *)D_L19_001DF800_003CBDA8)[p->unk_54].unk_30);
            c[0]=0;c[1]=-fast_atan2_us(vec_distance_xy_us(&a,&b),b[2]-a[2]);c[2]=fast_atan2_us(b[0]-a[0],b[1]-a[1])+6.283185482f;
            math_lerp_vec4_us(&c,&d,&c,t);
        } else {
            t-=90.0f; t*=(0.3f / 24.0f);
            if(t<1.0f)catmull_rom_vec3(&a,D_L19_001DF800_003CBDA8+p->unk_44*128+0x30,D_L19_001DF800_003CBDA8+p->unk_44*128+0x30,D_L19_001DF800_003CBDA8+p->unk_48*128+0x30,D_L19_001DF800_003CBDA8+p->unk_4C*128+0x30,t);
            else if(t<2.0f)catmull_rom_vec3(&a,D_001DF800_sda+p->unk_44*128+0x30,D_001DF800_sda+p->unk_48*128+0x30,D_001DF800_sda+p->unk_4C*128+0x30,D_001DF800_sda+p->unk_50*128+0x30,t-1.0f);
            else if(t<3.0f)catmull_rom_vec3(&a,D_L19_001DF800_003CBDA8+p->unk_48*128+0x30,D_L19_001DF800_003CBDA8+p->unk_4C*128+0x30,D_L19_001DF800_003CBDA8+p->unk_50*128+0x30,D_L19_001DF800_003CBDA8+p->unk_50*128+0x30,t-2.0f);
            else *(u128 *)&a=*(u128 *)&(*(Vec *)&((ScriptedSequenceControllerUpdateDataEntry *)D_L19_001DF800_003CBDA8)[p->unk_50].unk_30);
            t*=0.333333343f;
            if(t<1.0f) {
                
                __asm__("lqc2 %0,%1":"=j"(v1):"m"(*(Vec4f *)&((ScriptedSequenceControllerUpdateDataEntry *)D_L19_001DF800_003CBDA8)[p->unk_58].unk_30));
                __asm__("lqc2 %0,%1":"=j"(v2):"m"(*(Vec4f *)&((ScriptedSequenceControllerUpdateDataEntry *)D_L19_001DF800_003CBDA8)[p->unk_54].unk_30));
                __asm__("vsub.xyz %0,%0,%1":"+j"(v1):"j"(v2));
                __asm__("sqc2 %1,%0":"=m"(*(Vec4f *)b):"j"(v1));
                vec_scale_us(&b,&b,t);
                
                __asm__("lqc2 %0,%1":"=j"(v2):"m"(*(Vec4f *)b));
                __asm__("lqc2 %0,%1":"=j"(v1):"m"(*(Vec4f *)&((ScriptedSequenceControllerUpdateDataEntry *)D_L19_001DF800_003CBDA8)[p->unk_54].unk_30));
                __asm__("vadd.xyz %0,%0,%1":"+j"(v2):"j"(v1));
                __asm__("sqc2 %1,%0":"=m"(*(Vec4f *)b):"j"(v2));
            } else *(u128 *)&b=*(u128 *)&(*(Vec *)&((ScriptedSequenceControllerUpdateDataEntry *)D_L19_001DF800_003CBDA8)[p->unk_58].unk_30);
            c[0]=0;c[1]=-fast_atan2_us(vec_distance_xy_us(&a,&b),b[2]-a[2]);c[2]=fast_atan2_us(b[0]-a[0],b[1]-a[1]);
        }
        camera_scripted_set_position(0,&a);camera_scripted_set_angles(0,&c);
        if(o->timer>=361) {
            hero_teleport(D_L19_001DF800_003CBDA8+p->unk_5C*128+0x30,D_L19_001DF800_003CBDA8+p->unk_5C*128+0x70,0,0);
            hero_us.rot.z=fast_atan2_us(b[0]-hero_us.pos.x,b[1]-hero_us.pos.y);
            camera_end_current(0,2);moby_set_state(o,1,-1);
        }
    }
    switch(o->state) {case 5:if(o->timer<12)break;case 4:case 6:
        *(u128 *)&c=*(u128 *)&(*(Vec *)&((ScriptedSequenceControllerUpdateDataEntry *)D_L19_001DF800_003CBDA8)[p->unk_5C].unk_30);c[2]+=300.0f;
        hero_teleport(&c,D_L19_001DF800_003CBDA8+p->unk_5C*128+0x70,116,0);break;
    }
    if(o->state==3)o->flags|=2;
    if(o->timer<65535)o->timer++;
}
/* localdecomp:end func_L19_003CBDA8 */
