#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
/* localdecomp:start func_L09_003C8D50 */
typedef struct {
    /* 0x000 */ u8 pad[0x200];
    /* 0x200 */ f32 x,y,z;
} Scale133;
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 rotation[4];
    /* 0x20 */ f32 scale[4];
    /* 0x30 */ u8 pad30[0x10];
} Transform133;
typedef struct {
    /* 0x000 */ u8 pad0[0x1E0];
    /* 0x1E0 */ Transform133 parts[19];
    /* 0x6A0 */ u8 pad6a0[0x10];
    /* 0x6B0 */ f32 current[4];
    /* 0x6C0 */ f32 previous[4];
    /* 0x6D0 */ u8 pad6d0[0x10];
    /* 0x6E0 */ f32 a,b,c,d;
} Anim133;
extern void quat_from_axis_rotation_us(void *,s32,f32);
extern void angle_spring(f32 *,f32 *,s32,f32,f32,f32,f32);

/* Rebuilds the rotations of three body parts for axis 2 or 3 of the moby's animation values when
 * the value changed, with a spring on the middle part and a stretch scale on the third. */
void hover_vehicle_sprung_pod_pose_us(Anim133 *obj,s32 axis) {
    f32 value=obj->current[axis];
    f32 sign;
    f32 angle;
    f32 *b,*a;
    s32 part;
    if (fabs_asm(value-obj->previous[axis])<0.001f) return;
    sign=1.0f; part=0; a=0; b=0;
    if(axis==2) {a=&obj->a;b=&obj->b;}
    else if(axis==3) {sign=-1.0f;part=4;a=&obj->c;b=&obj->d;}
    obj->previous[axis]=obj->current[axis];
    angle=value*sign;
    quat_from_axis_rotation_us(obj->parts[part].rotation,0,angle);
    angle_spring(a,b,0,angle*sign,0.035f,0.05f,0.0f);
    quat_from_axis_rotation_us(obj->parts[part+1].rotation,2,*a);
    quat_from_axis_rotation_us(obj->parts[part+2].rotation,1,value*0.32f);
    { Scale133 *scale=(Scale133 *)((u8 *)obj+((part+2)*0x40));
    scale->x=1.0f;
    scale->y=1.0f;
    scale->z=1.0f-value*1.15f; }
}
/* localdecomp:end func_L09_003C8D50 */
