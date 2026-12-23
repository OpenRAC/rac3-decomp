#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L01_004725A0 */
#include "vu0.h"
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_00475DC8;
extern s32 level_custom_gravity_us;
void particle_update_spinning_sprite_us(u8 *p)
{
    extern s32 func_003883C8(void *);
    extern void func_003C7CE0(u8 *);
    extern s32 func_003894A0(s32,s32,f32);
    extern void vec_copy_unless_flag(void *,void *);
    extern void gravity_up(void *,void *);
    extern void func_00388830(void *,void *,f32);
    u8 *s;
    u8 *pos;
    V_00475DC8 v;
    if (func_003883C8(p+10)) {
        func_003C7CE0(p);
        return;
    }
    s=p+32;
    pos=p+16;
    *(s32 *)(p+4)=func_003894A0(*(s32 *)(s+28),*(s32 *)(s+24),(f32)*(s16 *)(p+10)**(f32 *)(s+12));
    vec_add_ab(p+16, p+16, s);
    vec_copy_unless_flag(pos,pos);
    if (!level_custom_gravity_us) {
        *(f32 *)(s+8)-=(f32)*(s16 *)(s+22)*0.0078125f*0.000277777785f;
    } else {
        gravity_up(pos,&v);
        func_00388830(&v,&v,-((f32)*(s16 *)(s+22)*0.0078125f*0.000277777785f));
        vec_add_ab(p+16, p+16, &v);
    }
    p[8]+=s[20];
    *(f32 *)(p+12)+=*(f32 *)(s+16);
}
/* localdecomp:end func_L01_004725A0 */
