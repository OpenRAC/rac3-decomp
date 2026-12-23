#include "common.h"

/* localdecomp:start func_L20_003F53A8 */
#include "vu0.h"

typedef struct {
    s16 h30;
    s16 h32;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    s32 i44;
    s32 i48;
    s32 n4C;
} S_003F53A8;

extern vu0_q D_L20_001DF500 __attribute__((section(".sdata")));
__asm__(".extern D_L20_001DF500, 8");
extern f32 D_L20_001DF50C __attribute__((section(".sdata")));
extern S_003F53A8 D_L20_001DF510;
typedef struct { u8 pad[0x188]; u8 *p188; } G_003F53A8;
extern G_003F53A8 D_L20_00220258;
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038D028(void *, void *, void *);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4098(void *, void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_00404808(void *, void *);
extern void func_L10_00407268(void);

/* Emits spinning sprite particles from the moby's first joint, spread along the path from last
   frame's emission point to this one, as a jet or exhaust trail. When arg1 is non-zero it also
   registers a second draw callback for the moby. */
void func_L20_003F53A8(u8 *moby, s32 add_draw, f32 scale) {
    vu0_v4 start_local;
    vu0_v4 zero_local;
    vu0_v4 dir_local;
    S_003F53A8 params;
    vu0_v4 dir;
    vu0_v4 point;
    vu0_v4 emit_pos;
    vu0_v4 g;
    vu0_v4 joint_mtx[4];
    u8 *particle;
    s32 i;

    if (moby == 0) {
        return;
    }
    if (D_L20_001DF50C == 9999.0f) {
        D_L20_001DF500 = *(vu0_q *)(moby + 0x10);
        D_L20_001DF50C = 0.0f;
    }
    *(vu0_q *)&start_local = 0;
    start_local.y = -2.0f;
    *(vu0_q *)&dir_local = 0;
    dir_local.y = 1.0f;
    *(vu0_q *)&zero_local = 0;
    params = D_L20_001DF510;
    func_003C2EC0(moby, 0, joint_mtx);
    func_0038D028(&g, &start_local, joint_mtx);
    vec_add_ab(&emit_pos, &g, &joint_mtx[3]);
    func_0038D028(&g, &zero_local, joint_mtx);
    qzero(&dir);
    func_0038D028(&dir, &dir_local, joint_mtx);
    func_0038CF68(&dir, &dir, func_003824E0(params.f40, params.f3C));
    for (i = 0; i < params.n4C; i++) {
        func_003C4098(&point, &D_L20_001DF500, &emit_pos, (f32)i / (f32)params.n4C);
        particle = func_L01_00475C60(&point, &dir, func_00382498(params.h32, params.h30), 0, params.i44, params.i48,
                              (s32)(scale * (params.f34 + func_003824E0(0.0f, 0.1f)) * 210000.0f),
                              (s32)(scale * params.f38 * 210000.0f), 0.0f, 1);
        if (particle != 0) {
            particle[9] = 0xF2;
            particle[2] = D_L20_00220258.p188[4];
        }
    }
    D_L20_001DF500 = *(vu0_q *)&emit_pos;
    if (add_draw != 0) {
        func_L01_00404808(func_L10_00407268, moby);
    }
}
/* localdecomp:end func_L20_003F53A8 */

/* localdecomp:start func_L20_003F5688 */
#include "vu0.h"
extern s32 D_L20_001DEBF0;
extern u8 *D_L20_0021E880[];
extern f32 D_001DF4F0_sda;
extern f32 D_001DF4F8_sda;
__asm__(".extern D_001DF4F0_sda, 4");
__asm__(".extern D_001DF4F8_sda, 4");
/* Update for a flying craft that patrols a looping path with a jet trail, steering to the next
   node and banking into turns. It is hidden while the level flag D_L20_001DEBF0 is clear. */
void func_L20_003F5688(u8 *moby) {
    extern void func_L01_0045BD78(void *,f32,f32,f32,f32);
    extern void func_L01_004450F0(void *,s32,s32);
    extern void func_L01_004AA7E8(void *,s32);
    extern void func_L20_003F53A8(u8 *,s32,f32);
    extern void func_0038CF68(void *,void *,f32);
    extern void func_L01_0045A748(void *,void *);
    extern f32 func_0038CF38(void *,void *);
    extern f32 func_0038D160(f32,f32);
    extern void func_L01_0045BD10(void *,f32);
    extern f32 func_0038CE68(void *,void *);
    vu0_v4 ahead;
    vu0_v4 velocity;
    u8 *pvars=*(u8 **)(moby+0x68);
    u8 *path;
    u8 *moby_class;
    u8 *node;
    f32 roll_limit, target_roll;
    if(moby[0x20]==0) {
        *(s32 *)(pvars+0x70)=0;
        *(f32 *)(pvars+0x74)=0.5f;
        *(f32 *)(pvars+0x78)=0.5f;
        *(f32 *)(pvars+0x7C)=1.0f;
        *(f32 *)(pvars+0x80)=0.7853981852531433f;
        *(f32 *)(pvars+0xA0)=0.3490658402442932f;
        *(f32 *)(pvars+0x9C)=0.003920000046491623f;
        func_L01_0045BD78(moby,0.01600000075995922f,1.2f,0.0025132743176072836f,0.06283185631036758f);
        *(u32 *)(pvars+0xA8)|=0x15;
        moby[0x30]=255;
        *(s16 *)(moby+0x32)=500;
        func_L01_004450F0(moby,1,-1);
    }
    if(D_L20_001DEBF0==0) {
        *(s32 *)(moby+0x98)=0;
        *(u16 *)(moby+0x34)=(*(u16 *)(moby+0x34)|0x41)&~0x1000;
        func_L01_004AA7E8(moby,1);
        return;
    }
    *(u16 *)(moby+0x34)&=~0x41;
    moby_class=*(u8 **)(moby+0x24);
    *(u16 *)(moby+0x34)|=*(u16 *)(moby_class+0x44)&0x1000;
    *(s32 *)(moby+0x98)=*(s32 *)(moby_class+0x10);
    if(moby[0x20]==1) {
        func_L20_003F53A8(moby,1,1.0f);
        path=D_L20_0021E880[*(s32 *)(pvars+0x240)];
        func_0038CF68(&ahead,moby+0xC0,17.0f);
        vec_add_ab(&ahead,&ahead,moby+0x10);
        func_L01_0045A748(moby,&ahead);
        if(func_0038CF38(moby+0x10,path+((*(s32 *)(pvars+0x244)<<4)+0x10))<7.0f) {
            ++*(s32 *)(pvars+0x244);
            if(*(s32 *)(pvars+0x244)>=*(s32 *)path) *(s32 *)(pvars+0x244)=0;
        }
        node=path+(*(s32 *)(pvars+0x244)<<4);
        func_L01_0045BD10(moby,func_0038D160(*(f32 *)(node+0x10)-*(f32 *)(moby+0x10),*(f32 *)(node+0x14)-*(f32 *)(moby+0x14)));
        roll_limit=D_001DF4F0_sda*0.01745329238474369f;
        *(vu0_q *)&velocity=*(vu0_q *)(pvars+0x110);
        if(func_0038CE68(&velocity,moby+0xD0)/0.6f<1.0f) target_roll=roll_limit*(func_0038CE68(&velocity,moby+0xD0)/0.6f);
        else target_roll=roll_limit;
        *(f32 *)(moby+0xF0)=*(f32 *)(moby+0xF0)*(1.0f-D_001DF4F8_sda)+target_roll*D_001DF4F8_sda;
    }
}
/* localdecomp:end func_L20_003F5688 */
