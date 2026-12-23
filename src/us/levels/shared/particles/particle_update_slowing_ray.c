#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004744D0 (src/levels/shared/L01_00472C98.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void func_003C7CE0(u8 *);
extern void func_L01_004C6EC8_00470D50(void *, void *);
#include "vu0.h"
#include "vu0.h"
extern void func_003C7CE0(u8 *a0);

/* localdecomp:start func_L01_00470D50 */
#include "vu0.h"
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_004744D0;
void particle_update_slowing_ray(u8 *p)
{
    extern s32 func_003883C8(void *);
    extern void func_003C7CE0(u8 *);
    extern void func_00388830(void *,void *,f32);
    extern void func_L01_004C6EC8_00470D50(void *,void *);
    V_004744D0 v;
    u8 *s=p+48;
    u8 *b,*a;
    f32 t;
    s32 alpha;
    if (func_003883C8(p+10)) {func_003C7CE0(p);return;}
    if (*(s16 *)(p+10)<10) *(f32 *)(p+48)-=0.0694444478f;
    vec_sub_ba(&v, (V_004744D0 *)(p+16), (V_004744D0 *)(p+32));
    v.w=0;
    func_00388830(&v,&v,*(f32 *)(p+48));
    a=p+16;
    vec_add_ba(a, a, &v);
    func_00388830(&v,&v,*(f32 *)(p+48));
    b=p+32;
    vec_add_ba(b, b, &v);
    func_L01_004C6EC8_00470D50(a,a);
    func_L01_004C6EC8_00470D50(b,b);
    t=(f32)*(s16 *)(p+10)/(f32)*(s16 *)(s+12);
    *(f32 *)(p+28)=*(f32 *)(s+4)*(1.0f+(*(f32 *)(s+8)-1.0f)*t);
    if (*(s16 *)(p+10)<p[8]) {
        alpha=(s32)(((f32)*(s16 *)(p+10)/(f32)p[8])*127.0f)<<24;
        *(s32 *)(p+4)=alpha|(*(s32 *)(p+4)&0xFFFFFF);
        *(s32 *)(p+12)=alpha|(*(s32 *)(p+12)&0xFFFFFF);
    }
}
/* localdecomp:end func_L01_00470D50 */
