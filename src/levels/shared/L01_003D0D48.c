#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef int s128_3D41E8 __attribute__((mode(TI)));
typedef struct {
    u8 p0[0x3C4];
    s16 texture_a;
    s16 texture_b;
    u8 p3C8[8];
    u8 kind;
    u8 hero_pushes;
    u8 count;
    u8 p3D3;
    f32 floor_z;
    f32 half_width;
    f32 half_height;
    u8 p3E0[0xC];
    s32 colour;
} V_3D41E8;
typedef struct {
    u8 p0[0x10];
    s128_3D41E8 x10;
    u8 p20[3];
    u8 x23;
    u8 p24[0xC];
    u8 x30;
    u8 x31;
    u16 x32;
    u16 x34;
    u8 p36[0x32];
    V_3D41E8 *x68;
    u8 p6C[0x10];
    u16 x7C;
    u8 p7E[0x42];
    u8 xC0[1];
} M_3D41E8;
typedef struct {
    u8 pad0[0x40];
    u8 mtx[0x15];
    u8 alpha;
    u8 pad56[0x60 - 0x56];
} Elem_003D4478;
typedef struct {
    Elem_003D4478 elem[10];
    u8 pad[0x3C4 - 0x3C0];
    s16 h3C4;
    s16 h3C6;
    u8 pad3C8[0x3D0 - 0x3C8];
    u8 mode;
    u8 pad3D1;
    u8 count;
    u8 pad3D3[0x3D8 - 0x3D3];
    f32 w;
    f32 h;
    u8 pad3E0[0x3EC - 0x3E0];
    u32 color;
} Hdr_003D4478;
typedef struct {
    f32 v[4][4];
    u32 color[4];
    f32 uv[8];
    u8 pad[0x20];
} Quad_003D4478;
typedef struct {
    u8 pad[0x68];
    Hdr_003D4478 *data;
} Moby_003D4478;
typedef int u128_3D6FB0 __attribute__((mode(TI)));
struct M_3D6FB0;
typedef struct { struct M_3D6FB0 *arr[15]; s16 h3C; u8 p3E[2]; f32 f40; f32 f44; u8 b48; u8 b49; u8 b4A; u8 b4B; } V_3D6FB0;
typedef struct M_3D6FB0 {
    u8 p0[0x10]; u128_3D6FB0 pos; u8 p20[0x10];
    u8 b30; u8 b31; s16 h32; u8 p34[0x34]; V_3D6FB0 *w68;
} M_3D6FB0;

/* localdecomp:start func_L01_003D0D48 */
#include "vu0.h"
#include "structs/hero.h"
typedef struct {u8 pad0[0x86]; s16 mode;} Camera_003D0D48;
typedef struct {u8 pad0[0x33C]; f32 speed; u8 pad340[0x35C-0x340]; s32 locked;} Hero_003D0D48;
typedef struct {u8 pad0[0x50]; s32 camera_on; f32 path_radius,blend; u8 pad5C[0x140-0x5C]; vu0_v4 target,pad150,start_offset,start_angles;} State_003D0D48;
extern Camera_003D0D48 *D_L01_001E2A90[];
extern vu0_v4 D_L01_001E2A40_003D0D48[2];
extern struct Hero D_001A4BE0;
extern u8 D_001A4C60[];
extern f32 D_L01_001DF288,D_L01_001DF28C,D_L01_001DF290,D_L01_001DF294,D_L01_001DF298,D_L01_001DF29C,D_L01_001DF2A0,D_L01_001DF2A4,D_L01_001DF2A8,D_L01_001DF2AC,D_L01_001DF2B0,D_L01_001DF2B4,D_L01_001DF2B8;
__asm__(".extern D_L01_001DF288, 4");
__asm__(".extern D_L01_001DF28C, 4");
__asm__(".extern D_L01_001DF290, 4");
__asm__(".extern D_L01_001DF294, 4");
__asm__(".extern D_L01_001DF298, 4");
__asm__(".extern D_L01_001DF29C, 4");
__asm__(".extern D_L01_001DF2A0, 4");
__asm__(".extern D_L01_001DF2A4, 4");
__asm__(".extern D_L01_001DF2A8, 4");
__asm__(".extern D_L01_001DF2AC, 4");
__asm__(".extern D_L01_001DF2B0, 4");
__asm__(".extern D_L01_001DF2B4, 4");
__asm__(".extern D_L01_001DF2B8, 4");
/* Runs the scripted camera for the ride. When `enabled` changes it takes over from (or hands
   back) the player's camera; otherwise it places the camera behind and above the hero, choosing
   distance, height and pitch by the hero's speed and easing in from the starting view. */
void func_L01_003D0D48(u8 *moby,State_003D0D48 *vars,s32 enabled) {
    extern void func_L01_003EB438(s32,void *,void *,s32,s32,s32);
    extern void func_L01_003EB5E0(s32,s32);
    extern void func_L01_003D22A8(void *);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(void *,void *,f32);
    extern f32 func_0038CE68(void *,void *);
    extern void func_0038CE20(void *,void *,f32);
    extern void func_0038CDF8(void *,void *,void *,f32);
    extern f32 func_0038DB00(f32,f32);
    extern f32 func_0038DAB8(f32,f32);
    extern void func_L01_003EB350(s32,void *);
    extern void func_L01_003EB3C0(s32,void *);
    vu0_v4 to_target,forward,right,up,position,rotation;
    f32 back_distance,pitch,blend,height,reach_fraction,angle_step;
    if(vars->camera_on && D_L01_001E2A90[0]->mode!=5) vars->camera_on=0;
    if(vars->camera_on!=enabled) {
        if(enabled) {
            func_L01_003EB438(0,&D_L01_001E2A40_003D0D48[0],&D_L01_001E2A40_003D0D48[1],1,0,0);
            vec_sub_ab(&vars->start_offset,&D_L01_001E2A40_003D0D48[0],D_001A4C60);
            vars->start_angles= D_L01_001E2A40_003D0D48[1];
            vars->blend=0;
            func_L01_003D22A8(moby);
        } else func_L01_003EB5E0(0,1);
        vars->camera_on=enabled;
        return;
    }
    if((*(Hero_003D0D48 *)&D_001A4BE0).speed<D_L01_001DF2A8 && !(*(Hero_003D0D48 *)&D_001A4BE0).locked) {
        blend=0;
        pitch=D_L01_001DF2B4*0.01745329238474369f;
        back_distance=D_L01_001DF2B0;
        height=D_L01_001DF2AC;
    } else if((*(Hero_003D0D48 *)&D_001A4BE0).speed<D_L01_001DF2A4 && !(*(Hero_003D0D48 *)&D_001A4BE0).locked) {
        blend=((*(Hero_003D0D48 *)&D_001A4BE0).speed-D_L01_001DF2A8)/(D_L01_001DF2A4-D_L01_001DF2A8);
        pitch=(D_L01_001DF2B4+(D_L01_001DF290-D_L01_001DF2B4)*blend)*0.01745329238474369f;
        back_distance=D_L01_001DF2B0+(D_L01_001DF28C-D_L01_001DF2B0)*blend;
        height=D_L01_001DF2AC+(D_L01_001DF288-D_L01_001DF2AC)*blend;
    } else {
        if(vars->blend<1.0f) {
            f32 x,step;
            func_L01_003D22A8(moby);
            x=D_L01_001DF2B8;
            step=(1.0f-vars->blend)*((x*0.6743000149726868f+x*0.436599999666214f*x)-x*0.10989999771118164f*x*x);
            if(step<0.002f) step=0.002f;
            vars->blend+=step;
            if(vars->blend>1.0f) vars->blend=1.0f;
            pitch=D_L01_001DF290*0.01745329238474369f;
            blend=vars->blend;
            back_distance=D_L01_001DF28C;
            height=D_L01_001DF288;
        } else {
            func_L01_003D22A8(moby);
            blend=1.0f;
            pitch=D_L01_001DF290*0.01745329238474369f;
            back_distance=D_L01_001DF28C;
            height=D_L01_001DF288;
        }
    }
    vec_sub_ba(&to_target,&vars->target,D_001A4C60);
    { f32 target_distance=func_0038CEA8(&to_target);
    func_0038CF68(&to_target,&to_target,1.0f);
    reach_fraction=target_distance/vars->path_radius*blend; }
    { f32 forward_amount=func_0038CE68(&to_target,moby+0xC0)*reach_fraction;
    if(forward_amount<0.0f) func_0038CE20(&forward,moby+0xC0,back_distance+forward_amount*D_L01_001DF294);
    else func_0038CE20(&forward,moby+0xC0,back_distance+forward_amount*D_L01_001DF298); }
    { f32 right_amount=func_0038CE68(&to_target,moby+0xD0)*reach_fraction;
    if(right_amount>=0.0f) func_0038CE20(&right,moby+0xD0,right_amount*D_L01_001DF29C);
    else func_0038CE20(&right,moby+0xD0,right_amount*D_L01_001DF2A0); }
    func_0038CE20(&up,moby+0xE0,height);
    vec_add_ba(&position,&forward,&right);
    vec_add_ab(&position,&position,&up);
    if(vars->blend<1.0f) func_0038CDF8(&position,&vars->start_offset,&position,vars->blend);
    vec_add_ab(&position,&position,D_001A4C60);
    qzero(&rotation);
    rotation.y=pitch;
    rotation.z=*(f32 *)(moby+0xF8);
    if(vars->blend<1.0f) {
        angle_step=func_0038DB00(rotation.x,vars->start_angles.x);
        rotation.x=func_0038DAB8(vars->start_angles.x,angle_step*vars->blend);
        angle_step=func_0038DB00(rotation.y,vars->start_angles.y);
        rotation.y=func_0038DAB8(vars->start_angles.y,angle_step*vars->blend);
        angle_step=func_0038DB00(rotation.z,vars->start_angles.z);
        rotation.z=func_0038DAB8(vars->start_angles.z,angle_step*vars->blend);
    }
    func_L01_003EB350(0,&position);
    func_L01_003EB3C0(0,&rotation);
}
/* localdecomp:end func_L01_003D0D48 */

/* localdecomp:start func_L01_003D1210 */
#include "vu0.h"
extern u8 D_001A4C60[];
__asm__(".extern D_L01_001E0058, 4");
extern f32 D_L01_001DF268;
__asm__(".extern D_L01_001DF268, 4");
extern s32 D_L01_001E0058;
extern u16 *D_L01_0021DE20[];
extern u8 *D_L01_001E001C_003D1210;
extern s32 D_L01_001DFB40;
typedef struct {
    u8 pad0[8];
    void (*set)(u8 *, void *);
    void (*get)(u8 *, void *);
} Table_003D1210;
typedef struct { u8 pad0[8]; s32 (*test)(u8 *); } Filter_003D1210;
typedef struct { u8 pad0[0x2C]; s32 group; f32 progress; u8 pad34[12]; s32 filter; u8 pad44[16]; f32 radius; u8 pad58[0x64]; s32 retarget_frames[30]; f32 last_radius; u8 pad138[8]; vu0_v4 path_point, last_path_point; } State_003D1210;
/* Keeps the hero within the path's radius of the current path point, horizontally, and carries
   him along as that point moves. Then, if the ride has a moby group, steers each member toward a
   spot ahead of the hero (closer to the path point as progress rises), each on its own random
   retarget timer. */
void func_L01_003D1210(u8 *moby, State_003D1210 *vars) {
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(vu0_v4 *, vu0_v4 *, f32);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern void *func_L01_0043B568(s32, s32, s32);
    extern s32 func_00382498(s32, s32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_L01_0040E570(void *, void *);
    vu0_v4 offset, correction, forward, goal, member_pos, member_goal, jitter;
    f32 scatter;
    f32 angle;
    Table_003D1210 *table;
    Filter_003D1210 *filter;
    u16 *member;
    u8 *member_moby;
    s32 index;
    s32 group;
    vec_sub_ab(&offset, D_001A4C60, &vars->path_point);
    offset.z = 0;
    {
        f32 dist = func_0038CEA8(&offset);
        f32 radius = vars->radius;
        if (dist > radius) {
            dist -= radius;
            func_0038CF68(&correction, &offset, dist);
            vec_sub_ab(D_001A4C60 + 0x80, D_001A4C60 + 0x80, &correction);
        } else if (dist > radius * D_L01_001DF268) {
            f32 falloff;
            dist -= radius * D_L01_001DF268;
            falloff = dist / (radius * (1.0f - D_L01_001DF268));
            dist = dist * falloff * falloff;
            func_0038CF68(&correction, &offset, dist);
            vec_sub_ab(D_001A4C60 + 0x80, D_001A4C60 + 0x80, &correction);
        }
    }
    vec_sub_ba(&offset, &vars->path_point, &vars->last_path_point);
    offset.z = 0;
    vec_add_ab(D_001A4C60 + 0x80, D_001A4C60 + 0x80, &offset);
    {
        f32 radius = vars->radius;
        f32 ratio = radius / radius;
        vars->last_radius = radius;
        *(u128_t *)&vars->last_path_point = *(u128_t *)&vars->path_point;
        vec_sub_ba(&offset, &vars->path_point, D_001A4C60);
        func_0038CE20((f32 *)&offset, (f32 *)&offset, 1.0f - ratio);
    }
    vec_sub_ab(D_001A4C60 + 0x80, D_001A4C60 + 0x80, &offset);
    if (vars->group == -1) return;
    table = func_L01_0043B568(0x1B78, 0, 16);
    func_0038CE20((f32 *)&forward, (f32 *)(moby + 0xC0), 4.0f);
    vec_add_ba(&forward, &forward, D_001A4C60);
    {
        f32 blend = vars->progress;
        if (blend < 0.45f) {
            *(u128_t *)&goal = *(u128_t *)&forward;
        } else if (blend < 0.95f) {
            func_0038CDF8(&goal, &forward, &vars->path_point, (blend - 0.45f) * 2.0f);
        } else {
            *(u128_t *)&goal = *(u128_t *)&vars->path_point;
        }
    }
    member = D_L01_0021DE20[vars->group];
    index = 0;
    while ((u8)(group = vars->group) != 0xFF && group <= D_L01_001E0058 && member != 0 && ((s16)member[-1] >= 0 || member == D_L01_0021DE20[group])) {
    member_moby = D_L01_001E001C_003D1210 + ((*member & 0x7FFF) << 8);
    if (member_moby == 0) return;
    if (member_moby[0x20] == 0xFE) {
        index++;
        goto next;
    }
    if (member_moby[0x20] == 0xFD) {
        index++;
        goto next;
    }
    if (vars->filter != -1) {
        filter = func_L01_0043B568(*(s16 *)(member_moby + 0xAA), 1, 0x1C);
        if (filter == 0 || filter->test(member_moby) != 0) goto next;
    }
    if (vars->retarget_frames[index] == 0) {
        *(u128_t *)&member_goal = *(u128_t *)&goal;
        vars->retarget_frames[index] = D_L01_001DFB40 + func_00382498(12, 25);
    } else if (vars->progress > 0.99f) {
        *(u128_t *)&member_goal = *(u128_t *)&goal;
    } else if (vars->retarget_frames[index] < D_L01_001DFB40) {
        table->get(member_moby, &member_pos);
        if (vars->progress > 0.95f)
            scatter = 1.0f - (vars->progress - 0.95f) / 0.05f;
        else
            scatter = 1.0f;
        vec_sub_ab(&jitter, &goal, &member_pos);
        func_0038CE20((f32 *)&jitter, (f32 *)&jitter, 1.0f + func_003824E0(-0.2f, 0.3f) * scatter);
        vec_add_ab(&member_goal, &member_pos, &jitter);
        scatter *= func_003824E0(0.25f, 2.0f);
        angle = func_00382538();
        jitter.x = func_0038D098(angle) * scatter;
        jitter.y = func_0038D0B0(angle) * scatter;
        jitter.z = 0.0f;
        vec_add_ab(&member_goal, &member_goal, &jitter);
        member_goal.z = goal.z;
        vars->retarget_frames[index] = D_L01_001DFB40 + func_00382498(37, 100);
    } else if (vars->retarget_frames[index] - 80 < D_L01_001DFB40 && func_L01_0040E570(&member_pos, &goal) > 64.0f) {
        table->get(member_moby, &member_pos);
        if (vars->progress > 0.95f)
            scatter = 1.0f - (vars->progress - 0.95f) / 0.05f;
        else
            scatter = 1.0f;
        vec_sub_ab(&jitter, &goal, &member_pos);
        func_0038CE20((f32 *)&jitter, (f32 *)&jitter, 1.0f + func_003824E0(0.1f, 0.4f) * scatter);
        vec_add_ab(&member_goal, &member_pos, &jitter);
        scatter *= func_003824E0(0.5f, 2.5f);
        angle = func_00382538();
        jitter.x = func_0038D098(angle) * scatter;
        jitter.y = func_0038D0B0(angle) * scatter;
        jitter.z = 0.0f;
        vec_add_ab(&member_goal, &member_goal, &jitter);
        member_goal.z = goal.z;
        vars->retarget_frames[index] = D_L01_001DFB40 + func_00382498(67, 133);
    } else {
    skip:
        index++;
        goto next;
    }
    table->set(member_moby, &member_goal);
    index++;
next:
    member++;
    }
}
/* localdecomp:end func_L01_003D1210 */

/* localdecomp:start func_L01_003D1848 */
f32 func_L01_00446630(s32, s32, s32, void *);
extern u8 D_001A4C60[];
extern s32 D_L01_001E0100;

/* Projects the hero's position onto the segment between the ride's two cuboids: stores the
   closest point at +0x140, the fraction of the way along at +0x30 and the radius there (between
   +0x8 and +0xC) at +0x54. */
void func_L01_003D1848(s32 unused, void *vars) {
    f32 progress;
    f32 start_radius;

    progress = func_L01_00446630(vars + 0x140, D_L01_001E0100 + ((*(s32 *)vars) << 7) + 0x30, D_L01_001E0100 + ((*(s32 *)((u8 *)vars + 4)) << 7) + 0x30, D_001A4C60);
    start_radius = *(f32 *)((u8 *)vars + 8);
    *(f32 *)((u8 *)vars + 0x30) = progress;
    *(f32 *)((u8 *)vars + 0x54) = (f32) (start_radius + (((*(f32 *)((u8 *)vars + 0xC)) - start_radius) * progress));
}
/* localdecomp:end func_L01_003D1848 */

/* localdecomp:start func_L01_003D18C0 */
extern void func_L01_003D1E30_003D18C0(void);
extern void func_L01_003D2300(void *);
extern void func_L01_00404A10(void *, s32);

/* When the ride has particles (+0x10 is not negative), updates them and queues their draw
   callback. */
void func_L01_003D18C0(s32 moby, s32 *vars) {
    if (vars[4] >= 0) {
        func_L01_003D1E30_003D18C0();
        func_L01_00404A10(func_L01_003D2300, moby);
    }
}
/* localdecomp:end func_L01_003D18C0 */

/* localdecomp:start func_L01_003D1900 */
__asm__(".extern D_L01_001DF2E0, 4");
__asm__(".extern D_L01_001DF2E4, 4");
__asm__(".extern D_L01_001DF2E8, 4");
__asm__(".extern D_L01_001DF2EC, 4");
__asm__(".extern D_L01_001DF2F0, 4");
__asm__(".extern D_L01_001DF2F4, 4");
typedef struct Particle_003D1900 {
    f32 pos[4];
    f32 radius, fade_in, angle, spin, opacity;
    s32 color;
    struct Particle_003D1900 *next;
} Particle_003D1900;
extern f32 D_L01_001DF2E0;
extern f32 D_L01_001DF2E4;
extern f32 D_L01_001DF2E8;
extern f32 D_L01_001DF2EC;
extern f32 D_L01_001DF2F0;
extern f32 D_L01_001DF2F4;
/* Takes a particle off the free list, gives it the position, a random spin, size and color, and
   inserts it into the live list kept in ascending height order. Returns 0 when none is free. */
u8 *func_L01_003D1900(u8 *moby, u8 *vars, f32 *pos, f32 opacity) {
    extern f32 func_00382538(void);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_0038DBD8(s32, s32, f32);
    Particle_003D1900 *particle = *(Particle_003D1900 **)(vars + 0x138);
    if (particle == 0) return 0;
    *(Particle_003D1900 **)(vars + 0x138) = particle->next;
    *(u128_t *)particle = *(u128_t *)pos;
    particle->angle = func_00382538();
    particle->spin = func_L01_00443A18(D_L01_001DF2E0 * 0.017453292f * 0.020000001f, D_L01_001DF2E4 * 0.017453292f * 0.020000001f);
    particle->radius = func_003824E0(D_L01_001DF2E8, D_L01_001DF2EC);
    particle->opacity = func_003824E0(D_L01_001DF2F0, D_L01_001DF2F4) * opacity;
    particle->fade_in = 0.0f;
    particle->color = func_0038DBD8(*(s32 *)(vars + 0x14), *(s32 *)(vars + 0x18), func_003824E0(particle->fade_in, 1.0f));
    if (*(Particle_003D1900 **)(vars + 0x13C)) {
        Particle_003D1900 *other = *(Particle_003D1900 **)(vars + 0x13C);
        if (particle->pos[2] < other->pos[2]) {
            particle->next = other;
            *(Particle_003D1900 **)(vars + 0x13C) = particle;
        } else {
            while (other->next && other->next->pos[2] < particle->pos[2]) other = other->next;
            particle->next = other->next;
            other->next = particle;
        }
    } else {
        *(Particle_003D1900 **)(vars + 0x13C) = particle;
        particle->next = 0;
    }
    return (u8 *)particle;
}
/* localdecomp:end func_L01_003D1900 */

/* localdecomp:start func_L01_003D1A50 */
#include "vu0.h"
typedef struct { u8 pad[0x14]; f32 fade_in; } Particle_003D1A50;
extern s32 D_L01_001DF2DC;
extern f32 D_L01_001DF300;
extern s32 D_L01_001DFB40;
__asm__(".extern D_L01_001DF2DC, 4");
__asm__(".extern D_L01_001DF300, 4");
/* Emits a batch of particles in an arc ahead of the moby's yaw around the path point, already
   faded in. Before the end of the path the batch is pushed back and down; then the next emission
   time is set. */
void func_L01_003D1A50(u8 *moby,u8 *vars) {
    extern void func_0038CE20(void *,void *,f32);
    extern f32 func_003824E0(f32,f32);
    extern f32 func_0038DAB8(f32,f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern u8 *func_L01_003D1900(u8 *,u8 *,f32 *,f32);
    vu0_v4 point,offset;
    f32 radius,angle;
    s32 i;
    Particle_003D1A50 *particle;
    s32 next_frame;
    if(*(s32 *)(vars+0x10)<0) return;
    if(*(f32 *)(vars+0x30)<1.0f) {
        qzero(&offset);
        func_0038CE20(&offset,moby+0xC0,-5.0f);
        offset.z-=5.0f;
    }
    for(i=0;i<D_L01_001DF2DC;) {
        radius=func_003824E0(0.0f,1.0f);
        radius=(1.0f-radius*radius*radius)* *(f32 *)(vars+0x54)*2.0f+5.0f;
        angle=func_0038DAB8(*(f32 *)(moby+0xF8),func_003824E0(-0.9599310756f,0.9599310756f));
        point.x=func_0038D098(angle)*radius;
        point.y=func_0038D0B0(angle)*radius;
        point.z=0.0f;
        vec_add_ba(&point,&point,vars+0x140);
        point.z+=func_003824E0(-12.0f,2.0f);
        if(*(f32 *)(vars+0x30)<1.0f) vec_add_ab(&point,&point,&offset);
        particle=(Particle_003D1A50 *)func_L01_003D1900(moby,vars,(f32 *)&point,1.0f);
        if(!particle) break;
        i++;
        particle->fade_in=1.0f;
    }
    next_frame=D_L01_001DFB40+((s32)D_L01_001DF300*5+2)/6;
    *(f32 *)(vars+0x20)=12.0f;
    *(s32 *)(vars+0x1C)=next_frame;
}
/* localdecomp:end func_L01_003D1A50 */

/* localdecomp:start func_L01_003D1C60 */
#include "vu0.h"
__asm__(".extern D_L01_001DF334, 4");
__asm__(".extern D_L01_001DF32C, 4");
__asm__(".extern D_L01_001DF330, 4");
__asm__(".extern D_L01_001DF338, 4");
__asm__(".extern D_L01_001DF33C, 4");
__asm__(".extern D_L01_001DF300, 4");
extern s32 D_L01_001E0100;
extern f32 D_L01_001DF334;
extern f32 D_L01_001DF32C;
extern f32 D_L01_001DF330;
extern f32 D_L01_001DF338;
extern f32 D_L01_001DF33C;
extern f32 D_L01_001DF300;
extern s32 D_L01_001DFB40;
/* Fills the air at the cuboid named at +0x64 with up to 160 fully faded-in particles, spread
   around the moby's yaw and offset along its right axis. */
void func_L01_003D1C60(u8 *moby, u8 *vars)
{
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern u8 *func_L01_003D1900(u8 *, u8 *, f32 *, f32);
    f32 position[4], centre[4];
    f32 r, radius, angle;
    s32 i;
    u8 *particle;
    if(*(s32 *)(vars+0x10)<0) return;
    func_0038CE20(centre,(f32 *)(moby+0xD0),D_L01_001DF334);
    vec_add_ab(centre,centre,(void *)((*(s32 *)(vars+0x64)<<7)+D_L01_001E0100+0x30));
    for(i=0;i<160;i++) {
        r=func_003824E0(0.05f,1.0f);
        radius=(1.0f-r*r*r)**(f32 *)(vars+0x54)*2.0f+5.0f;
        r=func_003824E0(D_L01_001DF32C*0.017453292f,D_L01_001DF330*0.017453292f);
        angle=func_0038DAB8(*(f32 *)(moby+0xF8),r);
        position[0]=func_0038D098(angle)*radius;
        position[1]=func_0038D0B0(angle)*radius;
        position[2]=0.0f;
        position[2]+=func_003824E0(D_L01_001DF338,D_L01_001DF33C);
        vec_add_ab(position,position,centre);
        particle=func_L01_003D1900(moby,vars,position,1.0f);
        if(particle==0) break;
        *(f32 *)(particle+0x14)=1.0f;
    }
    *(s32 *)(vars+0x1C)=D_L01_001DFB40+(((s32)D_L01_001DF300*5+2)/6);
    *(f32 *)(vars+0x20)=12.0f;
}
/* localdecomp:end func_L01_003D1C60 */

/* localdecomp:start func_L01_003D1E30 */
#include "vu0.h"
typedef struct { u8 pad[0x25C4]; s32 state; } Hero_003D1E30;
extern Hero_003D1E30 D_001A4BE0_003D1E30;
extern vu0_v4 D_L01_001E2A40_003D1E30;
extern s32 D_L01_001DFB40;
extern s32 D_L01_001E0100;
extern f32 D_L01_001DF2F8, D_L01_001DF300_003D1E30, D_L01_001DF304, D_L01_001DF308;
extern f32 D_L01_001DF30C, D_L01_001DF310, D_L01_001DF314, D_L01_001DF318, D_L01_001DF31C;
__asm__(".extern D_L01_001DF2F8, 4");
__asm__(".extern D_L01_001DF300_003D1E30, 4");
__asm__(".extern D_L01_001DF304, 4");
__asm__(".extern D_L01_001DF308, 4");
__asm__(".extern D_L01_001DF30C, 4");
__asm__(".extern D_L01_001DF310, 4");
__asm__(".extern D_L01_001DF314, 4");
__asm__(".extern D_L01_001DF318, 4");
__asm__(".extern D_L01_001DF31C, 4");
/* Recycles particles that have risen above the camera and spins and fades in the rest. While the
   hero is in state 0xB0 it also spawns one below the camera at intervals that depend on progress
   along the path. */
void func_L01_003D1E30(u8 *moby, u8 *vars) {
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_0038CE20_003D1E30(void *, void *, f32);
    extern u8 *func_L01_003D1900_003D1E30(u8 *, u8 *, f32 *, f32);
    vu0_v4 position, forward;
    u8 *prev = 0;
    u8 *node = *(u8 **)(vars + 0x13C);
    f32 progress, fraction, opacity, radius, roll;
    s32 delay;
    while (node) {
        if (*(f32 *)(node + 8) > D_L01_001E2A40_003D1E30.z) {
            if (prev) *(u8 **)(prev + 0x28) = *(u8 **)(node + 0x28);
            else *(u8 **)(vars + 0x13C) = *(u8 **)(node + 0x28);
            *(u8 **)(node + 0x28) = *(u8 **)(vars + 0x138);
            *(u8 **)(vars + 0x138) = node;
            if (prev) node = *(u8 **)(prev + 0x28);
            else node = *(u8 **)(vars + 0x13C);
        } else {
            *(f32 *)(node + 0x18) = func_0038DAB8(*(f32 *)(node + 0x18), *(f32 *)(node + 0x1C));
            if (*(f32 *)(node + 0x14) < 1.0f) {
                *(f32 *)(node + 0x14) += D_L01_001DF2F8;
                if (*(f32 *)(node + 0x14) > 1.0f) *(f32 *)(node + 0x14) = 1.0f;
            }
            prev = node;
            node = *(u8 **)(node + 0x28);
        }
    }
    if (D_001A4BE0_003D1E30.state != 0xB0) return;
    if (D_L01_001DFB40 < *(s32 *)(vars + 0x1C)) return;
    progress = *(f32 *)(vars + 0x30);
    if (progress > D_L01_001DF310) return;
    if (progress < D_L01_001DF30C) {
        fraction = progress / D_L01_001DF30C;
        delay = ((s32)(D_L01_001DF300_003D1E30 + (D_L01_001DF304 - D_L01_001DF300_003D1E30) * fraction) * 5 + 2) / 6;
    } else {
        fraction = (progress - D_L01_001DF30C) / (D_L01_001DF310 - D_L01_001DF30C);
        delay = ((s32)(D_L01_001DF304 + (D_L01_001DF308 - D_L01_001DF304) * fraction) * 5 + 2) / 6;
    }
    opacity = D_L01_001DF318 + (D_L01_001DF31C - D_L01_001DF318) * fraction;
    *(s32 *)(vars + 0x1C) = D_L01_001DFB40 + delay;
    if (*(f32 *)(vars + 0x20) < 40.0f) {
        *(f32 *)(vars + 0x20) += 0.5f;
        if (*(f32 *)(vars + 0x20) > 40.0f) *(f32 *)(vars + 0x20) = 40.0f;
    }
    roll = func_003824E0(0.0f, 1.0f);
    radius = (1.0f - roll*roll*roll)*10.0f + 5.0f;
    position.x = func_0038D098(func_00382538()) * radius;
    position.y = func_0038D0B0(func_00382538()) * radius;
    position.z = 0.0f;
    vec_add_ba(&position, &position, &D_L01_001E2A40_003D1E30);
    position.z -= func_003824E0(*(f32 *)(vars + 0x20), *(f32 *)(vars + 0x20) + 8.0f);
    func_0038CE20_003D1E30(&forward, moby + 0xC0, 8.0f);
    vec_add_ab(&position, &forward, &position);
    if (*(f32 *)((*(s32 *)(vars + 4) << 7) + D_L01_001E0100 + 0x38) + D_L01_001DF314 < position.z)
        func_L01_003D1900_003D1E30(moby, vars, (f32 *)&position, opacity);
}
/* localdecomp:end func_L01_003D1E30 */

/* localdecomp:start func_L01_003D2158 */
extern s32 D_0016C580[];
extern u8 D_L01_0023ACC0[];
extern u8 D_L01_001D98B0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D98C0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D98D0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D98E0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D98F0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D9900[] __attribute__((section(".sdata")));
extern u8 D_L01_001D9910[] __attribute__((section(".sdata")));
extern f32 D_L01_001D9920;
__asm__(".extern D_L01_001D9920, 16");
/* Puts the moby in D_0016C580 at the position and angles of the cuboid named at +0x64; when
   +0x60 is set, also hooks a layer on one of its joints and turns it -80 degrees. Then passes
   the moby and a set of tables to func_003C6680. */
void func_L01_003D2158(s32 unused, u8 *vars) {
    extern void func_0038D308(void *, void *);
    extern void func_0038CB78(s32, s32, s32);
    extern void func_L01_0043A430(void *, s32, s32);
    extern void func_0038D750(void *, s32, f32);
    extern void func_003C6680(void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *);
    u8 *cuboid = (u8 *)D_L01_001E0100 + (*(s32 *)(vars + 0x64) << 7);
    *(u128_t *)((u8 *)D_0016C580[0] + 0x10) = *(u128_t *)(cuboid + 0x30);
    *(u128_t *)((u8 *)D_0016C580[0] + 0xF0) = *(u128_t *)(cuboid + 0x70);
    func_0038D308((u8 *)D_0016C580[0] + 0xC0, (u8 *)D_0016C580[0] + 0xF0);
    if (*(s32 *)(vars + 0x60)) {
        func_0038CB78((s32)(vars + 0x70), 0, 0x40);
        func_L01_0043A430((void *)D_0016C580[0], 0, (s32)(vars + 0x70));
        func_0038D750(vars + 0x80, 1, -1.3962634f);
    }
    D_L01_001D9920 = *(f32 *)((u8 *)D_0016C580[0] + 0x18);
    func_003C6680((void *)D_0016C580[0], D_L01_0023ACC0, 0, 0,
                 D_L01_001D98E0, D_L01_001D98F0, D_L01_001D98B0, D_L01_001D9910,
                 D_L01_001D9900, D_L01_001D98C0, D_L01_001D98D0);
}
/* localdecomp:end func_L01_003D2158 */

/* localdecomp:start func_L01_003D2278 */
extern s32 D_0016C580[];
extern void func_003C2C98(s32, void *);

/* When +0x60 is set, calls func_003C2C98 on the moby in D_0016C580 with the joint layer at +0x70
   (probably unhooking it). */
void func_L01_003D2278(s32 unused, u8 *vars) {
    if (*(s32 *)(vars + 96)) {
        func_003C2C98(D_0016C580[0], vars + 112);
    }
}
/* localdecomp:end func_L01_003D2278 */

/* localdecomp:start func_L01_003D22A8 */
extern s32 D_L01_001DF320;
__asm__(".extern D_L01_001DF320, 4");
extern s32 D_001A4E18[];
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
/* Sets the no-look timer (a frame count rescaled by 5/6) and calls message_slot_show on slot 0
   with text 0, probably to keep that slot clear. */
void func_L01_003D22A8(void *unused) {
    D_001A4E18[0] = (D_L01_001DF320 * 5 + 2) / 6;
    func_L01_00452560(0, 5, 0, 1, 0, 0, 0);
}
/* localdecomp:end func_L01_003D22A8 */



/* localdecomp:start func_L01_003D2300 */
typedef struct Node_003D2300 {
    f32 x, y, z, padC;
    f32 radius;
    f32 alpha;
    f32 angle;
    f32 pad1C;
    f32 scale;
    u32 color;
    struct Node_003D2300 *next;
} Node_003D2300;
typedef struct { u8 pad[0x10]; u8 *texture; u8 pad14[0x128]; Node_003D2300 *head; } Vars_003D2300;
extern f32 D_L01_001DF2FC_003D2300;
__asm__(".extern D_L01_001DF2FC_003D2300, 4");
extern f32 D_L01_001DF340_003D2300[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DF340_003D2300, 4");
extern f32 D_L01_001DF360_003D2300[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DF360_003D2300, 4");
extern f32 D_L01_001DF344_003D2300[] __attribute__((section(".sdata")));
extern f32 D_L01_001DF364_003D2300[] __attribute__((section(".sdata")));
extern f32 D_L01_001E2300[] __attribute__((section(".sdata")));
extern f32 D_L01_001E2304[] __attribute__((section(".sdata")));
extern f32 D_L01_001E2308[] __attribute__((section(".sdata")));
extern u32 D_L01_001E2330[] __attribute__((section(".sdata")));
extern f32 D_L01_001E2340[] __attribute__((section(".sdata")));
extern f32 D_L01_001E2344[] __attribute__((section(".sdata")));
extern f32 D_L01_001E2A40[];
/* Draws each node of the list as a quad: radius-scaled cos/sin axes at the node's angle and a
   quarter turn later, its alpha faded out when D_L01_001E2A40[2] (the camera's z) is less than
   D_L01_001DF2FC_003D2300 u above the node. */
void func_L01_003D2300(void *moby) {
    extern void func_003A9440(long, unsigned long);
    extern long func_00389598(void *);
    extern void func_0038C750(void);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_003D3A24(s32, void *, void *, void *, s32);
    Vars_003D2300 *vars = *(Vars_003D2300 **)((u8 *)moby + 0x68);
    Node_003D2300 *node;
    f32 axis_a[4], axis_b[4];
    f32 height_below_camera, fade, angle;
    u32 color;
    s32 i;
    func_003A9440(8, 0);
    func_003A9440(20, 0xFF9000000260UL);
    func_003A9440(71, 0x513F1);
    func_003A9440(6, func_00389598(vars->texture + 0x64));
    func_003A9440(66, 0x8000000044UL);
    func_0038C750();
    for (i = 0; i < 4; i++) {
        D_L01_001E2340[i * 2] = D_L01_001DF340_003D2300[i * 2];
        D_L01_001E2344[i * 2] = D_L01_001DF344_003D2300[i * 2];
    }
    for (node = vars->head; node != 0; node = node->next) {
        height_below_camera = D_L01_001E2A40[2] - node->z;
        if (height_below_camera < D_L01_001DF2FC_003D2300) {
            fade = height_below_camera / D_L01_001DF2FC_003D2300;
            if (fade < 0.01f) continue;
        } else {
            fade = 1.0f;
        }
        color = node->color + ((s32)(node->scale * node->alpha * fade * 127.0f) << 24);
        axis_a[0] = func_0038D098(node->angle) * node->radius;
        axis_a[1] = func_0038D0B0(node->angle) * node->radius;
        axis_a[2] = 0.0f;
        angle = func_0038DAB8(node->angle, 1.5707964f);
        axis_b[0] = func_0038D098(angle) * node->radius;
        axis_b[1] = func_0038D0B0(angle) * node->radius;
        axis_b[2] = 0.0f;
        for (i = 0; i < 4; i++) {
            D_L01_001E2330[i] = color;
            D_L01_001E2300[i * 3] = node->x + axis_a[0] * D_L01_001DF360_003D2300[i * 2] + axis_b[0] * D_L01_001DF364_003D2300[i * 2];
            D_L01_001E2304[i * 3] = node->y + axis_a[1] * D_L01_001DF360_003D2300[i * 2] + axis_b[1] * D_L01_001DF364_003D2300[i * 2];
            D_L01_001E2308[i * 3] = node->z;
        }
        func_003D3A24(4, D_L01_001E2300, D_L01_001E2330, D_L01_001E2340, 1);
    }
    func_003A9440(71, 0x5360B);
}
/* localdecomp:end func_L01_003D2300 */

/* localdecomp:start func_L01_003D25D8 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero D_001A4BE0;
extern s32 D_L01_001E0100;
extern f32 D_L01_001E2A40[];
extern f32 D_L01_001DF380;
__asm__(".extern D_L01_001DF380, 4");
extern f32 D_L01_001DF384;
__asm__(".extern D_L01_001DF384, 4");
extern f32 D_L01_001DF388;
__asm__(".extern D_L01_001DF388, 4");
extern f32 D_L01_001DF38C;
__asm__(".extern D_L01_001DF38C, 4");
extern f32 D_L01_001DF390;
__asm__(".extern D_L01_001DF390, 4");
extern f32 D_L01_001DF394;
__asm__(".extern D_L01_001DF394, 4");
extern f32 D_L01_001DF398;
__asm__(".extern D_L01_001DF398, 4");
extern f32 D_L01_001DF39C;
__asm__(".extern D_L01_001DF39C, 4");
extern f32 D_L01_001DF3A0;
__asm__(".extern D_L01_001DF3A0, 4");
extern f32 D_L01_001DF3A4;
__asm__(".extern D_L01_001DF3A4, 4");
extern f32 D_L01_001DF3A8;
__asm__(".extern D_L01_001DF3A8, 4");
extern f32 D_L01_001DF3AC;
__asm__(".extern D_L01_001DF3AC, 4");
extern f32 D_L01_001DF3B0;
__asm__(".extern D_L01_001DF3B0, 4");
extern f32 D_L01_001DF3B4;
__asm__(".extern D_L01_001DF3B4, 4");

/* Fires one shot from the moby through the shot class's spawn method. Aimed at the hero it goes
   toward a cuboid-relative point with spread; aimed elsewhere (or at nothing) it starts ahead of
   the moby with a random offset. Shots that would start below the floor are dropped or raised to
   it. */
void func_L01_003D25D8(u8 *moby,u8 *vars,void *target)
{
    extern f32 func_0038CED8(void *);
    extern f32 func_0038D160(f32,f32);
    extern f32 func_0038DBA0(f32,f32);
    extern f32 func_0038DAB8(f32,f32);
    extern void func_0038D308(void *,void *);
    extern void func_0038CF68(void *,void *,f32);
    extern void func_0038CE20(f32 *,f32 *,f32);
    extern f32 func_003824E0(f32,f32);
    extern f32 func_L01_00443A18(f32,f32);
    extern void *func_L01_0043B568(s32,s32,s32);
    vu0_v4 position,rot,velocity,matrix[3],delta,angles,hero;
    f32 floor_z,off_angle,pitch,spread,limit;
    floor_z=*(f32 *)((*(s32 *)(vars+4)<<7)+D_L01_001E0100+0x38)+*(f32 *)(vars+0x3C);
    if(target==D_001A4BE0.hero_moby && *(s32 *)(vars+0x5C)!=-1) {
        vec_sub_ba(&delta,(void *)((*(s32 *)(vars+0x5C)<<7)+D_L01_001E0100+0x30),&D_001A4BE0.pos);
        pitch=func_0038D160(func_0038CED8(&delta),delta.z);
        off_angle=func_0038DBA0(D_L01_001E2A40[5],-pitch);
        if(D_L01_001DF39C*0.017453292f<off_angle) {
            qzero(&angles);
            angles.y=func_0038DAB8(D_L01_001E2A40[5],D_L01_001DF39C);
            angles.z=func_0038D160(delta.x,delta.y);
            func_0038D308(matrix,&angles);
            *(u128_t *)&delta=*(u128_t *)matrix;
        }
        func_0038CF68(&delta,&delta,D_L01_001DF398);
        vec_add_ba(&position,&delta,&D_001A4BE0.pos);
        spread=func_003824E0(D_L01_001DF3A0*0.017453292f,D_L01_001DF3A4*0.017453292f);
        limit=D_L01_001DF39C*0.017453292f;
        if(limit*0.3f<off_angle) spread*= (off_angle-limit*0.3f)/(limit*0.7f);
    } else {
        func_0038CE20((f32 *)&position,(f32 *)(moby+0xC0),func_003824E0(D_L01_001DF380,D_L01_001DF384));
        pitch=func_L01_00443A18(D_L01_001DF388,D_L01_001DF38C);
        if(target==D_001A4BE0.hero_moby) pitch*=0.25f;
        func_0038CE20((f32 *)&delta,(f32 *)(moby+0xD0),pitch);
        __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf2, $vf2, $vf1\n\tlqc2 $vf1, %3\n\tsqc2 $vf1, %1\n\tsqc2 $vf2, %0\n\tlqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "+m"(position), "=m"(hero) : "m"(delta), "m"(D_001A4BE0.pos) : "vf1","vf2");
        if(target && target!=D_001A4BE0.hero_moby)
            position.z-=func_003824E0(D_L01_001DF390,D_L01_001DF394)*0.5f;
        else position.z-=func_003824E0(D_L01_001DF390,D_L01_001DF394);
        if(target==D_001A4BE0.hero_moby)
            spread=func_003824E0(D_L01_001DF3A0*0.017453292f,D_L01_001DF3A4*0.017453292f);
        else spread=func_003824E0(D_L01_001DF3A8*0.017453292f,D_L01_001DF3AC*0.017453292f);
    }
    if(position.z<floor_z) {
        if(D_001A4BE0.pos.z-floor_z<64.0f) return;
        if(target==D_001A4BE0.hero_moby && D_L01_001DF398*0.3f<floor_z-position.z) return;
        position.z=floor_z;
    }
    qzero(&rot);
    rot.y=spread;
    if(target)
        rot.z=func_0038DAB8(*(f32 *)(moby+0xF8),func_003824E0(D_L01_001DF3B0*0.017453292f,D_L01_001DF3B4*0.017453292f));
    else
        rot.z=func_0038DAB8(*(f32 *)(moby+0xF8),(func_003824E0(D_L01_001DF3B0*0.017453292f,D_L01_001DF3B4*0.017453292f)+3.1415927f)*0.5f);
    func_0038D308(matrix,&rot);
    func_0038CE20((f32 *)&velocity,(f32 *)matrix,0.36f);
    (*(s32 (**)(void *,void *,void *,void *,f32))func_L01_0043B568(7556,0,4))(moby,target,&position,&velocity,(f32)*(s32 *)(vars+0x48));
}
/* localdecomp:end func_L01_003D25D8 */

/* localdecomp:start func_L01_003D2A18 */
extern s32 D_001A71A0 __attribute__((section(".data")));
typedef struct {
    u8 pad0[0x30];
    f32 progress;         /* 0x30 */
    u8 pad1[4];           /* 0x34 */
    s32 shot_timer;       /* 0x38 */
    u8 pad2[0xB4];        /* 0x3C */
    f32 key_progress[4];  /* 0xF0 */
    s32 key_intervals[4]; /* 0x100 */
} S_003D2A18;

/* While progress lies between the first and last keys (or the timer is still running), fires at
   the hero and sets the delay to the next shot, interpolated from the four progress/interval
   keys. */
void func_L01_003D2A18(void *moby, void *data) {
    S_003D2A18 *vars = data;
    extern s32 func_0038CAD0(s32 *);
    s32 i;

    if (vars->shot_timer == 0) {
        if (vars->progress < vars->key_progress[0]) return;
        if (vars->key_progress[3] < vars->progress) return;
    } else if (!func_0038CAD0(&vars->shot_timer)) {
        return;
    }
    func_L01_003D25D8(moby, (u8 *)vars, (void *)D_001A71A0);
    for (i = 1; i < 4; i++) {
        if (vars->progress < vars->key_progress[i]) {
            f32 key_start = vars->key_progress[i - 1];
            s32 interval_start = vars->key_intervals[i - 1];
            s32 interval_change = vars->key_intervals[i] - interval_start;
            s32 interval = (s32)((f32)interval_change * ((vars->progress - key_start) / (vars->key_progress[i] - key_start))) + interval_start;
            vars->shot_timer = (interval * 5 + 2) / 6;
            break;
        }
    }
}
/* localdecomp:end func_L01_003D2A18 */

/* localdecomp:start func_L01_003D2B50 */
typedef struct { u8 pad[8]; s32 (*test)(u8 *); } Callbacks_003D2B50;
extern u16 *D_L01_0021DE20[];
extern u8 *D_L01_001E001C[] __attribute__((section(".sdata")));
extern u8 *D_L01_001E001C_003D2B50;
extern s32 D_L01_001E0058;
__asm__(".extern D_L01_001E0058, 4");
__asm__(".extern D_L01_001E001C_003D2B50, 4");
static inline s32 state_003D2B50(u8 *m) { return m[0x20]; }
/* Counts the group members still alive. When there are more than the number at +0xE4, at
   progress set by the keys at +0xD0 it either fires a shot at the first eligible member or, once
   late, deals a member's linked moby 9999 damage. */
void func_L01_003D2B50(void *moby, void *state)
{
    extern Callbacks_003D2B50 *func_L01_0043B568(s32, s32, s32);
    extern s32 func_0038CAD0(s32 *);
    extern void func_L01_00446BC8(u8 *, void *, s32, u8 *, f32);
    extern void func_L01_003D25D8(u8 *, u8 *, void *);
    u8 *vars=state;
    u16 *member=D_L01_0021DE20[*(s32 *)(vars+0x2C)];
    s32 alive=0;
    s32 key;
    f32 *thresholds;
    s32 linked_index;
    u8 *linked_moby;
    s32 status;
    u8 *member_moby;
    Callbacks_003D2B50 *methods;
    for (; (*(s32 *)(vars+0x2C)&255)!=255 && *(s32 *)(vars+0x2C)<=D_L01_001E0058 && member &&
         ((s16)member[-1]>=0 || member==D_L01_0021DE20[*(s32 *)(vars+0x2C)]); member++) {
        member_moby=(u8 *)((s32)D_L01_001E001C[0]+((*member&0x7FFF)<<8));
        if (!member_moby) break;
        status=state_003D2B50(member_moby);
        if (status==254) continue;
        if (status==253) continue;
        if (*(s32 *)(vars+0x40)!=-1) {
            methods=func_L01_0043B568(*(s16 *)(member_moby+0xAA),1,28);
            if (!methods || methods->test(member_moby)) continue;
        }
        alive++;
    }
    *(s32 *)(vars+0xE8)=alive;
    if (!alive || alive<=*(s32 *)(vars+0xE4)) return;
    if (*(s32 *)(vars+0xEC)!=0 && !func_0038CAD0((s32 *)(vars+0xEC)) &&
        (*(s32 *)(vars+0xEC)>=22 || *(f32 *)(vars+0x30)<*(f32 *)(vars+0xE0))) return;
    thresholds=(f32 *)(vars+0xD0);
    key=5-*(s32 *)(vars+0xE8);
    if (*(f32 *)(vars+0x30)<*(f32 *)((s32)thresholds+(key<<2))) {
        *(s32 *)(vars+0xEC)=5;
        return;
    }
    goto dispatch;
kill_child:
    linked_moby=D_L01_001E001C_003D2B50+(linked_index<<8);
    func_L01_00446BC8(linked_moby,moby,0x10001,linked_moby+0x10,9999.0f);
    return;
dispatch:
    if ((key<4 && *(f32 *)((s32)thresholds+((key+1)<<2))<=*(f32 *)(vars+0x30)) || 0.95f<*(f32 *)(vars+0x30)) {
        for (member=D_L01_0021DE20[*(s32 *)(vars+0x2C)]; (*(s32 *)(vars+0x2C)&255)!=255 &&
             *(s32 *)(vars+0x2C)<=D_L01_001E0058 && member &&
             ((s16)member[-1]>=0 || member==D_L01_0021DE20[*(s32 *)(vars+0x2C)]); member++) {
            member_moby=(u8 *)((s32)D_L01_001E001C[0]+((*member&0x7FFF)<<8));
            if (!member_moby) return;
            status=state_003D2B50(member_moby);
        if (status==254) continue;
        if (status==253) continue;
            if (*(s32 *)(vars+0x40)!=-1) {
                methods=func_L01_0043B568(*(s16 *)(member_moby+0xAA),1,28);
                if (!methods || methods->test(member_moby)) continue;
            }
            linked_index=*(s32 *)(*(u8 **)(member_moby+0x68)+0x50);
            if (linked_index!=-1) goto kill_child;
        }
    } else {
        for (member=D_L01_0021DE20[*(s32 *)(vars+0x2C)]; (*(s32 *)(vars+0x2C)&255)!=255 &&
             *(s32 *)(vars+0x2C)<=D_L01_001E0058 && member &&
             ((s16)member[-1]>=0 || member==D_L01_0021DE20[*(s32 *)(vars+0x2C)]); member++) {
            member_moby=(u8 *)((s32)D_L01_001E001C[0]+((*member&0x7FFF)<<8));
            if (!member_moby) break;
            status=state_003D2B50(member_moby);
        if (status==254) continue;
        if (status==253) continue;
            if (*(s32 *)(vars+0x40)!=-1) {
                methods=func_L01_0043B568(*(s16 *)(member_moby+0xAA),1,28);
                if (!methods || methods->test(member_moby)) continue;
            }
            func_L01_003D25D8(moby,state,member_moby);
            break;
        }
        *(s32 *)(vars+0xEC)=67;
    }
}
/* localdecomp:end func_L01_003D2B50 */

/* localdecomp:start func_L01_003D2F58 */
typedef struct { u8 pad[0x30]; f32 progress; u8 pad34[0x44-0x34]; s32 shot_timer; u8 pad48[0x110-0x48]; f32 key_progress[4]; s32 key_intervals[4]; } State_003D2F58;
/* Like the hero-aimed volley but with its own timer and keys, and no target: fires stray shots
   and sets the delay to the next from the four progress/interval keys. */
void func_L01_003D2F58(void *moby, void *data) {
    extern s32 func_0038CAD0(s32 *);
    extern void func_L01_003D25D8(u8 *, u8 *, void *);
    State_003D2F58 *vars = data;
    s32 i;
    if (vars->shot_timer == 0) {
        if (vars->progress < vars->key_progress[0]) return;
        if (vars->progress > vars->key_progress[3]) return;
    } else {
        if (!func_0038CAD0(&vars->shot_timer)) return;
    }
    func_L01_003D25D8(moby, (u8 *)vars, 0);
    for (i = 1; i < 4; i++) {
        if (vars->progress < vars->key_progress[i]) {
            s32 interval = (s32)((f32)(vars->key_intervals[i] - vars->key_intervals[i-1]) *
                ((vars->progress - vars->key_progress[i-1]) / (vars->key_progress[i] - vars->key_progress[i-1]))) + vars->key_intervals[i-1];
            vars->shot_timer = (interval * 5 + 2) / 6;
            break;
        }
    }
}
/* localdecomp:end func_L01_003D2F58 */

/* localdecomp:start func_L01_003D3090 */
extern void func_L01_003D2A18(void *, void *);
extern void func_L01_003D2B50(void *, void *);
extern void func_L01_003D2F58(void *, void *);

/* When +0x34 is set, runs the ride's three attacks: shots at the hero, shots at or damage to
   group members, and stray shots. */
void func_L01_003D3090(void *moby, u8 *vars) {
    if (*(s32 *)(vars + 52) != 0) {
        func_L01_003D2A18(moby, vars);
        func_L01_003D2B50(moby, vars);
        func_L01_003D2F58(moby, vars);
    }
}
/* localdecomp:end func_L01_003D3090 */

/* localdecomp:start func_L01_003D30E8 */
/* Returns true while the live group count at +0xE8 is above the number at +0xE4. */
int func_L01_003D30E8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    return *(s32 *)(vars + 232) > *(s32 *)(vars + 228);
}
/* localdecomp:end func_L01_003D30E8 */

/* localdecomp:start func_L01_003D3100 */
typedef struct {
    u8 p0[0xB0];
    s32 xB0;
    u8 pB4[0x168 - 0xB4];
    u8 x168[0x18];
    s32 idle_timer;
    u8 p184[4];
    s32 life_timer;
} P_003D3100;
typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 p21[0x21];
    u8 x42;
    u8 p43[5];
    f32 anim_speed;
    u8 p4C[0x14];
    u8 x60;
    u8 p61[7];
    P_003D3100 *vars;
    u8 p6C[0x10];
    s16 x7C;
    u8 p7E[0x42];
    vu0_v4 xC0;
    u8 pD0[0x20];
    vu0_v4 xF0;
} M_003D3100;
typedef struct { u8 p0[0x18]; void *w18; u8 p1C[4]; vu0_v4 v20; } T_003D3100;
typedef struct { u8 p0[1]; u8 b1; u8 p2[0xEE]; } R_003D3100;
extern T_003D3100 D_L01_001EAA00;
extern R_003D3100 D_L01_002C5600[];
extern u8 D_001425C0[];
extern void *D_L01_001DAFEC;
extern s32 D_L01_001D6740;
extern s32 D_L01_001D673C;
extern void func_0038D570(void *, void *);
extern void func_003C48A8(void *, void *);
extern void func_L01_0044C638(void *, s32, void *, void *, void *, void *);
extern void func_0038D308(void *, void *);
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_0038CAD0(s32 *);
extern void func_L01_003D42D0(void *);
extern f32 func_0038D160(f32, f32);
extern void func_L01_004471A8(void *, f32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_0044E1B8(void *, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_003D3CF8(u8 *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_L01_004455E8(void *, f32, f32, void *, f32, f32);
extern f32 func_0038CF38(void *, void *);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern void func_0038CF68_003D3100(vu0_v4 *, vu0_v4 *, f32);
extern s32 func_L01_0045A898(void *, void *, f32);
extern void func_003C3DA0(void *, void *, s32, s32, f32);
extern s32 func_003D5630(void);
extern void func_L01_00451290(void *, void *, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
typedef struct { u8 p0[0x368]; s16 mode; } Hero_003D3100;

/* Updates a duck: rides moving platforms and reacts to hits, then by state waddles, idles, turns
   away from the hero, lays eggs (gun level 1 to 3) and checks the ground, ending in a puff of
   feathers when its timer runs out, the hero hurts it or it touches bad ground. */
void func_L01_003D3100(M_003D3100 *duck)
{
    P_003D3100 *vars = duck->vars;
    vu0_v4 a, b;
    f32 angle_to_hero, roll;
    s32 hit;

    if (duck->state != 0 && D_L01_001DAFEC != 0) {
        f32 mtx[16];
        {
        func_0038D570(mtx, &duck->xC0);
        func_003C48A8(mtx, &a);
        func_L01_0044C638(duck, (s32)D_L01_001DAFEC, &duck->pos, &a, &duck->pos, &b);
        func_0038D308(&duck->xC0, &b);
        duck->xF0 = b;
        }
    }
    hit = func_L01_00447490(duck, 0x8010000, 0);
    if (func_0038CAD0(&vars->life_timer) || hit) {
        func_L01_003D42D0(duck);
    }
    if (((R_003D3100 *)((u8 *)D_L01_002C5600 + D_001425C0[0x8F] * 0xF0))->b1 >= 2) {
        duck->x7C = 3;
    }
    angle_to_hero = func_0038D160(duck->pos.x - D_001A4BE0.pos.x, duck->pos.y - D_001A4BE0.pos.y);
    if (((Hero_003D3100 *)&D_001A4BE0)->mode == 0 && D_L01_001D673C == 0) {
        func_L01_004471A8(duck, 0.4f);
    }
    switch (duck->state) {
    case 0:
        func_L01_004450F0((u8 *)duck, 1, -1);
        break;
    case 1:
        if (duck->x60 & 2) {
            roll = func_003824E0(0.0f, 100.0f);
            if (0.0f <= roll && roll < 20.0f) func_003C3A10(duck, 0, 0, 8);
            if (20.0f <= roll && roll < 40.0f) func_003C3A10(duck, 1, 0, 8);
            if (40.0f <= roll && roll < 100.0f) func_003C3A10(duck, 2, 0, 8);
        }
        if (func_L01_0044E1B8(duck, 15.0f) && duck->x42 == 2) {
            u8 gun_level = ((R_003D3100 *)((u8 *)D_L01_002C5600 + D_001425C0[0x8F] * 0xF0))->b1;
            if (gun_level != 0) {
                if (gun_level < 4) {
                    func_003A52A0(0, 0, duck);
                    func_L01_003D3CF8((u8 *)duck);
                }
            }
        }
        if (duck->x42 == 2) {
            func_L01_004455E8(duck, func_0038DAB8(duck->xF0.z, 3.1415927f), 0.0004886922f, vars->x168, 0.0006283186f, 0.03141593f);
        }
        if (func_0038CF38(&duck->pos, D_001A4C60) < 2.0f && D_L01_001D6740 == 0 && D_L01_001D673C == 0) {
            func_L01_004450F0((u8 *)duck, 2, -1);
            func_003C3A10(duck, 3, 0, 8);
            duck->anim_speed = 0.75f;
        }
        if (func_0038CAD0(&vars->idle_timer) && D_L01_001D6740 == 0 && D_L01_001D673C == 0) {
            if (func_00382468(2)) {
                func_L01_004450F0((u8 *)duck, 5, -1);
                vars->idle_timer = (func_00382498(400, 600) * 5 + 2) / 6;
                func_003C3A10(duck, 3, 0, 8);
                duck->anim_speed = 0.75f;
            } else {
                func_L01_004450F0((u8 *)duck, 6, -1);
                vars->idle_timer = (func_00382498(180, 360) * 5 + 2) / 6;
                func_003C3A10(duck, 4, 0, 8);
            }
        }
        break;
    case 6:
        if (duck->x60 & 2) {
            func_003C3A10(duck, 4, 0, 8);
        }
        if (func_0038CAD0(&vars->idle_timer)) {
            func_L01_004450F0((u8 *)duck, 1, -1);
            vars->idle_timer = (func_00382498(120, 600) * 5 + 2) / 6;
            func_003C3A10(duck, func_00382468(2), 0, 8);
        }
        break;
    case 5:
        if (duck->x60 & 2) {
            func_003C3A10(duck, 3, 0, 8);
            duck->anim_speed = 0.75f;
        }
        if (func_0038CF38(&duck->pos, D_001A4C60) < 2.0f) {
            func_L01_004450F0((u8 *)duck, 2, -1);
            duck->anim_speed = 0.1f;
            func_003C3A10(duck, 3, 0, 8);
        }
        if (func_0038CAD0(&vars->idle_timer)) {
            func_L01_004450F0((u8 *)duck, 1, -1);
            vars->idle_timer = (func_00382498(400, 600) * 5 + 2) / 6;
        }
        {
            vu0_v4 c;
            func_L01_004455E8(duck, func_0038DAB8(duck->xF0.z, func_003824E0(-45.0f, 45.0f) * 0.017453292f), 0.00020943953f, vars->x168, 0.0006283186f, 0.015707964f);
            func_0038CF68_003D3100(&b, &duck->xC0, 10.0f);
            vec_add_ba(&a, &duck->pos, &b);
            c = duck->pos;
            func_L01_0045A898(duck, &a, duck->xF0.z);
            if (vars->xB0 >= 10) {
                func_L01_004455E8(duck, func_0038DAB8(duck->xF0.z, 3.1415927f), 0.00055850536f, vars->x168, 0.0006283186f, 0.015707964f);
            }
        }
        break;
    case 2:
        if (func_0038CF38(&duck->pos, D_001A4C60) < 2.0f) {
            vu0_v4 c;
            func_L01_004455E8(duck, func_0038DAB8(duck->xF0.z, func_003824E0(-30.0f, 30.0f) * 0.017453292f), 0.00020943953f, vars->x168, 0.0006283186f, 0.015707964f);
            func_0038CF68_003D3100(&b, &duck->xC0, 10.0f);
            vec_add_ba(&a, &duck->pos, &b);
            c = duck->pos;
            func_L01_0045A898(duck, &a, duck->xF0.z);
            if (vars->xB0 >= 10) {
                func_L01_004455E8(duck, func_0038DAB8(duck->xF0.z, 3.1415927f), 8.377581e-05f, vars->x168, 0.0006283186f, 0.015707964f);
            } else if (func_0038DBA0(angle_to_hero, duck->xF0.z) > 0.5235988f) {
                func_L01_004455E8(duck, angle_to_hero, 0.00055850536f, vars->x168, 0.0006283186f, 0.015707964f);
            }
        } else {
            duck->anim_speed = 1.0f;
            func_L01_004450F0((u8 *)duck, 1, -1);
        }
        break;
    case 9:
        func_003C3DA0(&duck->pos, &duck->pos, 0, 0, 0.5f);
        {
            s32 material = func_003D5630();
            if (material > 0 && material != 10 && material != 7 && D_L01_001D6740 == 0) {
                func_L01_003D42D0(duck);
                return;
            }
        }
        func_L01_004450F0((u8 *)duck, 8, -1);
        break;
    case 4:
        {
            vu0_v4 d, e, f;
            func_L01_00451290(duck, &d, 0);
            func_0038CF68_003D3100(&d, &d, 4.0f);
            vec_add_ba(&e, &duck->pos, &d);
            func_0038CF68_003D3100(&d, &d, -1.0f);
            vec_add_ba(&f, &duck->pos, &d);
            if (func_003D3CB0(&f, &e, 0, duck, 0) && D_L01_001EAA00.w18 != D_001A4BE0.hero_moby) {
                duck->pos = D_L01_001EAA00.v20;
            }
        }
        {
            s32 material = func_003D5630();
            if (material > 0 && material != 10 && material != 7 && D_L01_001D6740 == 0) {
                func_L01_003D42D0(duck);
                return;
            }
        }
        if (D_L01_001D673C != 0) {
            func_L01_004450F0((u8 *)duck, 8, -1);
        } else {
            func_L01_004450F0((u8 *)duck, 0, -1);
        }
        if (duck->x60 & 2) {
            roll = func_003824E0(0.0f, 100.0f);
            if (0.0f <= roll && roll < 20.0f) func_003C3A10(duck, 0, 0, 8);
            if (20.0f <= roll && roll < 40.0f) func_003C3A10(duck, 1, 0, 8);
            if (40.0f <= roll && roll < 100.0f) func_003C3A10(duck, 2, 0, 8);
        }
        if (func_L01_0044E1B8(duck, 15.0f) && duck->x42 == 2) {
            u8 gun_level = ((R_003D3100 *)((u8 *)D_L01_002C5600 + D_001425C0[0x8F] * 0xF0))->b1;
            if (gun_level != 0) {
                if (gun_level < 4) {
                    func_003A52A0(0, 0, duck);
                    func_L01_003D3CF8((u8 *)duck);
                }
            }
        }
        if (func_0038CAD0(&vars->life_timer)) {
            func_L01_003D42D0(duck);
            return;
        }
        break;
    case 7:
    case 8:
        if (duck->x60 & 2) {
            roll = func_003824E0(0.0f, 100.0f);
            if (0.0f <= roll && roll < 20.0f) func_003C3A10(duck, 0, 0, 8);
            if (20.0f <= roll && roll < 40.0f) func_003C3A10(duck, 1, 0, 8);
            if (40.0f <= roll && roll < 100.0f) func_003C3A10(duck, 2, 0, 8);
        }
        if (func_L01_0044E1B8(duck, 15.0f) && duck->x42 == 2) {
            u8 gun_level = ((R_003D3100 *)((u8 *)D_L01_002C5600 + D_001425C0[0x8F] * 0xF0))->b1;
            if (gun_level != 0) {
                if (gun_level < 4) {
                    func_003A52A0(0, 0, duck);
                    func_L01_003D3CF8((u8 *)duck);
                }
            }
        }
        if (func_0038CAD0(&vars->life_timer)) {
            func_L01_003D42D0(duck);
            return;
        }
        break;
    }
    if (D_L01_001D6740 == 0 && D_L01_001D673C == 0) {
        vu0_v4 t;
        s32 material;
        t = duck->pos;
        t.z += 0.5f;
        duck->pos.z = func_003C3D30(&t, 0, 0, 0.5f);
        material = func_003D5630();
        if (material > 0 && material != 10 && material != 7 && material != 2 && D_L01_001D6740 == 0) {
            func_L01_003D42D0(duck);
        }
    }
}
/* localdecomp:end func_L01_003D3100 */

/* localdecomp:start func_L01_003D3CF8 */
#include "vu0.h"
/* Lays an egg: throws it backward and upward from just above the duck with a random angle and
   speed, sets the delay at +0x18C, and copies the duck's +0xB8 to the egg. */
void func_L01_003D3CF8(u8 *duck)
{
    extern void func_L01_004C7D98(u8 *, f32 *);
    extern void func_0038CF68(vu0_v4 *, vu0_v4 *, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_00382760(void *, f32, f32, f32);
    extern void func_0038D000(void *, void *, void *);
    extern s32 func_00382498(s32, s32);
    extern u8 *func_L01_003D6218(void *, void *, s32, s32, s32);
    vu0_v4 basis[3], side, velocity, position;
    u8 *vars = *(u8 **)(duck + 0x68);
    f32 heading, elevation, speed;
    u8 *egg;
    func_L01_004C7D98(duck + 0x10, (f32 *)&basis[2]);
    side.x = basis[2].z;
    side.y = basis[2].z;
    side.z = -(basis[2].x + basis[2].y);
    func_0038CF68(&basis[0], &side, 1.0f);
    func_0038CE90(&basis[1], &basis[0], &basis[2]);
    basis[0].w = basis[1].w = basis[2].w = 0.0f;
    speed = func_003824E0(160.0f, 200.0f);
    heading = func_0038DAB8(*(f32 *)(duck + 0xF8), speed * 0.017453292f);
    elevation = func_003824E0(0.17453292f, 0.87266463f);
    speed = func_003824E0(2.0f, 5.0f);
    func_00382760(&velocity, speed * 0.020000001f, heading, elevation);
    velocity.w = 0.0f;
    func_0038D000(&velocity, &velocity, basis);
    *(s32 *)(vars + 0x18C) = (func_00382498(60, 120) * 5 + 2) / 6;
    func_L01_004C7D98(duck + 0x10, (f32 *)&position);
    func_0038CF68(&position, &position, 0.75f);
    vec_add_ba(&position, duck + 0x10, &position);
    egg = func_L01_003D6218(&position, &velocity, 0, 0, 0);
    if (egg != 0) *(s32 *)(egg + 0xB8) = *(s32 *)(duck + 0xB8);
}
/* localdecomp:end func_L01_003D3CF8 */

/* localdecomp:start func_L01_003D3EE0 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero D_001A4BE0;
typedef struct {u8 pad[0x368];s16 mode;} Hero_003D3EE0;
extern s32 D_L01_001D6740_003D3EE0;
__asm__(".extern D_L01_001D6740_003D3EE0, 16");
extern s32 D_L01_001D673C_003D3EE0;
__asm__(".extern D_L01_001D673C_003D3EE0, 16");
extern vu0_v4 D_L01_001E29C0_003D3EE0;
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern s32 D_L01_001D67B0_003D3EE0;
__asm__(".extern D_L01_001D67B0_003D3EE0, 16");
extern s32 D_L01_001D67B0;
/* Turns an enemy into a duck: spawns class 0x1BC3 at its place, sets up the duck's walker and
   timers, registers it in the duck list, gives the kill credit and removes the enemy. Returns
   the duck, or 0 when no moby is free. */
u8 *func_L01_003D3EE0(u8 *enemy) {
    extern u8 *func_003C24B0(s32,s32);
    extern f32 func_003824E0(f32,f32);
    extern s32 func_00382498(s32,s32);
    extern f32 func_00382538(void);
    extern void func_0038D570(void *,void *);
    extern void func_003C48A8(void *,void *);
    extern s32 func_003D5630(void);
    extern void func_0038CF68(vu0_v4 *,vu0_v4 *,f32);
    extern void func_0038CE90(void *,void *,void *);
    extern void func_L01_0045BD78(void *,f32,f32,f32,f32);
    extern void func_L01_003D4788(s32 *);
    extern u8 *func_00382348(void *);
    extern void func_L01_00459C50(s32);
    extern void func_L01_004443E8(void *,s32,s32);
    extern void func_003C2880(u8 *);
    extern void func_003C7C38(void *);
    union {f32 matrix[16];vu0_v4 row[4];} work;
    f32 matrix2[16];
    u8 *duck=func_003C24B0(0x1BC3,0x200);
    u8 *vars,*enemy_record;
    if(duck) {
        duck[0x30]=127;
        *(s16 *)(duck+0x32)=127;
        duck[0x31]=1;
        vars=*(u8 **)(duck+0x68);
        *(f32 *)(duck+0x48)=func_003824E0(0.85f,1.15f);
        *(f32 *)(duck+0x2C)=*(f32 *)(*(u8 **)(duck+0x24)+0x24)*0.9f;
        *(u16 *)(duck+0x34)|=0x20;
        *(vu0_q *)(duck+0x10)=*(vu0_q *)(enemy+0x10);
        if(D_L01_001D6740_003D3EE0 || D_L01_001D673C_003D3EE0) {
            func_0038D570(work.matrix,enemy+0xC0);
            func_003C48A8(work.matrix,duck+0xF0);
        } else if(func_003D5630()==2 || ((Hero_003D3EE0 *)&D_001A4BE0)->mode) {
            u8 *rot=duck+0xF0;
            work.row[0]=*(vu0_v4 *)(enemy+0xE0);
            func_0038CF68(&work.row[0],&work.row[0],-1.0f);
            vec_sub_ba(&work.row[1],&D_L01_001E29C0_003D3EE0,enemy+0x10);
            func_0038CF68(&work.row[1],&work.row[1],1.0f);
            func_0038CE90(&work.row[1],&work.row[1],&work.row[0]);
            func_0038CE90(&work.row[2],&work.row[1],&work.row[0]);
            *(vu0_q *)(duck+0xC0)=*(vu0_q *)&work.row[2];
            *(vu0_q *)(duck+0xD0)=*(vu0_q *)&work.row[1];
            *(vu0_q *)(duck+0xE0)=*(vu0_q *)&work.row[0];
            *(vu0_q *)(duck+0xF0)=*(vu0_q *)(enemy+0x10);
            func_0038D570(matrix2,duck+0xC0);
            func_003C48A8(matrix2,rot);
        } else {
            qzero(duck+0xF0);
            *(f32 *)(duck+0xF8)=func_00382538();
        }
        *(s16 *)(vars+0x166)=0;
        *(s16 *)(vars+0x164)=func_00382498(100,250);
        *(s32 *)(vars+0x180)=500;
        *(s32 *)(vars+0x184)=25;
        *(s32 *)(vars+0x188)=375;
        *(s32 *)(vars+0x16C)=0;
        if(((Hero_003D3EE0 *)&D_001A4BE0)->mode) duck[0x20]=7;
        else if(D_L01_001D673C_003D3EE0) {
            duck[0x20]=9;
            *(s32 *)(vars+0x188)=1083;
        } else {
            *(s32 *)(vars+0x188)=1167;
            duck[0x20]=4;
        }
        *(u8 **)vars=vars+0x120;
        vars[0x129]=1;
        *(u8 **)(vars+0x1C)=vars+0x30;
        *(f32 *)(vars+0x64)=0.5f;
        *(f32 *)(vars+0x34)=0.25f;
        *(f32 *)(vars+0x30)=0.45f;
        *(f32 *)(vars+0x60)=2.094395160675049f;
        *(f32 *)(vars+0x5C)=0.003920000046491623f;
        *(f32 *)(vars+0x38)=0.75f;
        *(f32 *)(vars+0x3C)=1.0f;
        *(f32 *)(vars+0x40)=1.5707963705062866f;
        func_L01_0045BD78(duck,0.000800000037997961f,0.015000000596046448f,0.005026548635214567f,0.25132742524147034f);
        func_L01_003D4788((s32 *)duck);
        *(s32 *)(duck+0x98)=*(s32 *)(*(u8 **)(duck+0x24)+0x10);
        *(f32 *)(vars+0x178)=4.0f;
        *(s32 *)(vars+0x170)=-1;
        enemy_record=func_00382348(enemy);
        if(enemy_record)enemy_record[0x17]=143;
        if(D_001D545C==5 && *(s16 *)(enemy+0xAA)==0x19DB) {
            s32 n=D_L01_001D67B0_003D3EE0+1;
            D_L01_001D67B0=n;
            if(n>=15)func_L01_00459C50(7);
        }
        if(*(u16 *)(duck+0x34)&0x1000)func_L01_004443E8(enemy,0,3);
        if(enemy_record && enemy_record[0xE]==1)enemy_record[0xE]=2;
        else func_003C2880(enemy);
        func_003C7C38(duck);
    }
    return duck;
}
/* localdecomp:end func_L01_003D3EE0 */

/* localdecomp:start func_L01_003D42D0 */
#include "vu0.h"
extern s32 D_L01_001DDB8C;
extern vu0_v4 D_L01_001E2880[];
/* Ends a duck: plays its sound, scatters smoke puffs, particles and feathers, takes it out of
   the duck list and removes it. */
void func_L01_003D42D0(void *duck_ptr) {
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern void func_00382760(void *, f32, f32, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_004668A0(void *, void *, s32, s32, s32, f32);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_L01_004749C8(void *, void *, s32);
    extern void func_L01_003D6158(M_3D41E8 *, s32, s32, s32, s32, f32, f32);
    extern void func_L01_003002A8(void *, void *, void *);
    extern void func_L01_003D4750(void *);
    extern void func_003C2880(u8 *);
    vu0_v4 velocity, position;
    s32 i, j, k;
    f32 yaw, speed, pitch;
    f32 a_0, r_1;
    u8 *duck = duck_ptr;
    if (duck) func_003A52A0(1, 0, duck);
    for (i = 0; i < 25 - D_L01_001DDB8C; i++) {
        speed = func_003824E0(0.0f, 0.37f);
        yaw = func_00382538();
        pitch = func_00382538();
        func_00382760(&position, speed, yaw, pitch);
        position.z += func_003824E0(0.35f, 0.6f);
        vec_add_ba(&position, &position, duck + 0x10);
        speed = func_003824E0(0.0030000002589076757f, 0.024000002071261406f);
        yaw = func_00382538();
        pitch = func_00382538();
        func_00382760(&velocity, speed, yaw, pitch);
        func_L01_004668A0(&position, &velocity, 0x4F7F7F7F, 0x202020, func_00382498(25, 47), 150000.0f);
    }
    for (j = 0; j < 30 - D_L01_001DDB8C; j++) {
        yaw = func_0038D160(D_L01_001E2880[20].x - *(f32 *)(duck + 0x10), D_L01_001E2880[20].y - *(f32 *)(duck + 0x14));
        func_L01_00443A18(1.0f, 2.0f);
        velocity.x = *(f32 *)(duck + 0x10) + func_L01_00443A18(0.0f, 0.15f);
        velocity.y = *(f32 *)(duck + 0x14) + func_L01_00443A18(0.0f, 0.15f);
        velocity.z = *(f32 *)(duck + 0x18) + func_L01_00443A18(0.0f, 0.15f);
        speed = func_003824E0(3.0f, 7.0f);
        pitch = func_L01_00443A18(0.0f, 2.6179938316345215f);
        speed *= 0.020000001415610313f;
        yaw = func_0038DAB8(yaw, pitch);
        position.x = func_0038D098(yaw) * speed;
        position.y = func_0038D0B0(yaw) * speed;
        position.z = 0.0f;
        position.z = func_003824E0(5.0f, 10.0f) * 0.020000001415610313f;
        func_L01_004749C8(&velocity, &position, 142);
    }
    func_L01_003D6158((M_3D41E8 *)duck, 78, 79, 10, 1, 1.5f, 1.2f);
    for (k = 9; k >= 0; k--) {
        speed = func_003824E0(0.0f, 0.35f);
        a_0 = func_00382538();
        pitch = func_00382538();
        func_00382760(&position, speed, a_0, pitch);
        position.z += 0.25f;
        vec_add_ba(&position, &position, duck + 0x10);
        r_1 = func_003824E0(0.06000000238418579f, 0.12000000476837158f);
        yaw = func_00382538();
        func_00382760(&velocity, r_1, yaw, 1.2217304706573486f);
        velocity.z = func_003824E0(3.0f, 5.0f) * 0.020000001415610313f;
        func_L01_003002A8(duck, &position, &velocity);
    }
    D_L01_001DDB8C--;
    func_L01_003D4750(duck);
    func_003C2880(duck);
}
/* localdecomp:end func_L01_003D42D0 */

/* localdecomp:start func_L01_003D4718 */
extern s32 D_L01_001E2360[1];

/* Returns 1 when all 12 duck list slots are taken, otherwise 0. */
int func_L01_003D4718(void)
{
    int i = 0;
    s32 *slot = D_L01_001E2360;

    for (; i < 12; i++, slot++) {
        if (*slot == 0)
            return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_003D4718 */

/* localdecomp:start func_L01_003D4750 */
extern s32 D_L01_001E2360[1];
/* Clears the duck's entry from the 12-slot duck list. */
void func_L01_003D4750(void *duck) {
    int i = 0;
    s32 *slot = D_L01_001E2360;
    for (; i < 12; i++, slot++) {
        if (*slot == (s32)duck) {
            *slot = 0;
            return;
        }
    }
}
/* localdecomp:end func_L01_003D4750 */

/* localdecomp:start func_L01_003D4788 */
extern s32 func_L01_003D4718(void);
extern void func_L01_003D42D0(void *);
extern void func_L01_003D4750(void *);
extern s32 func_00382468(s32);

/* Adds a duck to the 12-slot duck list; when the list is full, ends a random duck and takes its
   slot. */
void func_L01_003D4788(s32 *duck) {
    s32 i;
    s32 **slot;
    if (((s32 (*)(s32 *))func_L01_003D4718)(duck) == 0) {
        for (i = 0; i < 12; i++) {
            if (((s32 **)D_L01_001E2360)[i] == 0) {
                ((s32 **)D_L01_001E2360)[i] = duck;
                return;
            }
        }
    } else {
        slot = &((s32 **)D_L01_001E2360)[func_00382468(12)];
        func_L01_003D42D0(*slot);
        func_L01_003D4750(*slot);
        *slot = duck;
    }
}
/* localdecomp:end func_L01_003D4788 */

/* localdecomp:start func_L01_003D4828 */
#include "vu0.h"
extern u8 D_001A4C60[];
extern u8 *D_L01_00221208 __attribute__((section(".data")));
extern u8 D_001425C0[];
extern s32 D_L01_001DFD34[] __attribute__((section(".sdata")));
/* Follows its owner, sparking. When +0xBC is set and the hero comes within 10, it raises the
   hero's held item one level (with the upgrade sequence for the last level) and removes itself. */
void func_L01_003D4828(u8 *moby) {
    extern u8 D_L01_001D66B0_003D4828;
    extern s32 func_00382468(s32);
    extern f32 func_L01_00443A18(f32, f32);
    extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void func_00382580(void *, f32, f32);
    extern void func_0038CF68_003D4828(vu0_v4 *, vu0_v4 *, f32);
    extern u8 *func_L01_004735F0(void *, void *, s32, f32);
    extern f32 func_0038CF38(void *, void *);
    extern s32 func_L01_00418D48(s32);
    extern void func_L01_004C94C0(s32, s32);
    extern void func_L01_00419318(s32);
    extern void func_L01_00418C90(s32, s32);
    extern void func_L01_00391610(void);
    extern void func_003C2880(u8 *);
    vu0_v4 position, jitter, origin, delta;
    u8 *particle;
    s32 item, max_level;
    R_003D3100 *rows;
    f32 duration = 105000.0f;
    if (*(u8 **)(moby+0xB8))
        *(u128_t *)(moby+0x10) = *(u128_t *)(*(u8 **)(moby+0xB8)+0x10);
    *(u128_t *)&position = *(u128_t *)(moby+0x10);
    position.z += 0.5f;
    if (func_00382468(2)) {
        particle = func_L01_0046A610(&position, &D_L01_001D66B0_003D4828, 12, 6, 0x409020,
            (s32)func_L01_00443A18(1.0f,-1.0f),420000.0f,500.0f,1.0f,0.0f,0.0f);
        if (particle) particle[2] = D_L01_00221208[1];
    }
    jitter.x = position.x + func_L01_00443A18(0.0f,0.04f);
    jitter.y = position.y + func_L01_00443A18(0.0f,0.04f);
    jitter.z = position.z + func_L01_00443A18(0.0f,0.04f);
    particle = func_L01_0046A610(&jitter,&D_L01_001D66B0_003D4828,12,127,0x408020,
        (s32)func_L01_00443A18(1.0f,-1.0f),duration*2.4f,500.0f,1.0f,0.0f,0.0f);
    if (particle) {
        particle[3] = func_00382468(2) ? 72 : 68;
        particle[2] = D_L01_00221208[0];
    }
    func_00382580(&origin,0.025f,0.15f);
    vec_add_ab(&origin,&origin,&position);
    vec_sub_ab(&delta,&position,&origin);
    func_0038CF68_003D4828(&delta,&delta,0.015000001f);
    func_L01_004735F0(&origin,&delta,12,1.0f);
    if (moby[0xBC] && func_0038CF38(moby+0x10,D_001A4C60)<10.0f) {
        item = *(s32 *)(D_001A4C60+0x11A8);
        if (item != 9) {
            max_level = func_L01_00418D48(item);
            rows = D_L01_002C5600;
            if (rows[D_001425C0[item]].b1 != max_level) {
                if (rows[D_001425C0[item]].b1 == max_level-1 && item != 127) {
                    D_L01_001DFD34[1] = 1;
                    func_L01_004C94C0(item,*(s16 *)((u8 *)&rows[D_001425C0[item]] + 0x46));
                    func_L01_00419318(*(s16 *)((u8 *)&rows[D_001425C0[item]] + 0x46));
                    D_L01_001DFD34[1] = 0;
                } else {
                    func_L01_00418C90(item,0);
                    func_L01_00419318(item);
                    func_L01_00391610();
                }
                func_003C2880(moby);
            }
        }
    }
}
/* localdecomp:end func_L01_003D4828 */

/* localdecomp:start func_L01_003D4BB0 */

extern u8 *func_003C24B0(s32, s32);

/* Spawns a moby of class 0x1BC6 at the source's position with the source as its owner (+0xB8).
   Returns it, or 0. */
u8 *func_L01_003D4BB0(u8 *owner) {
    u8 *moby = func_003C24B0(7110, 128);
    if (moby != 0) {
        *(u128_t *)(moby + 16) = *(u128_t *)(owner + 16);
        moby[48] = 64;
        *(u8 **)(moby + 184) = owner;
    }
    return moby;
}
/* localdecomp:end func_L01_003D4BB0 */

/* localdecomp:start func_L01_003D4C00 */
/* Empty. */
void func_L01_003D4C00(void) {

}
/* localdecomp:end func_L01_003D4C00 */

/* localdecomp:start func_L01_003D4C08 */
typedef struct {
    u8 pad0[0x20];
    u32 color0, color1, color2, color3;
    u8 pad30[0xC0 - 0x30];
    s32 timer, delay;
    u8 *end_moby;
    u8 padCC[4];
    u8 *start_moby;
    u8 padD4[0xE0 - 0xD4];
} Pair_003D4C08;
typedef struct { u8 pad[0x1C]; f32 width, height; } Style_003D4C08;
typedef struct {
    Pair_003D4C08 arcs[3];
    Style_003D4C08 *style;
    s32 count;
} Effect_003D4C08;
typedef struct { u8 pad0[0x20]; u8 state; u8 pad21[0x30-0x21]; u8 opacity; u8 pad31; u16 group; u16 flags; u8 pad36[0x68-0x36]; Effect_003D4C08 *data; u8 pad6C[0x98-0x6C]; s32 update; } Moby_003D4C08;
__asm__(".extern D_L01_001DF3C0, 4");
__asm__(".extern D_L01_001DF3B8, 4");
__asm__(".extern D_L01_001DF3BC, 4");
extern Style_003D4C08 D_L01_001DF3C0 __attribute__((section(".sdata")));
extern u32 D_L01_001DF3B8;
extern u32 D_L01_001DF3BC;
/* Spawns an effect moby holding up to three jagged arcs, each between a pair of consecutive live
   mobys taken from the list. `mode` picks the colors; `ticks` is the re-strike delay and `scale`
   the width. */
u8 *func_L01_003D4C08(s32 count, u8 **mobys, s32 mode, s32 max_arcs, s32 ticks, f32 scale) {
    extern u8 *func_003C24B0(s32, s32);
    extern void func_L01_004AA7E8(u8 *, s32);
    Moby_003D4C08 *effect;
    s32 arc = 0;
    s32 limit;
    Effect_003D4C08 *vars;
    s32 index;
    s32 accepted;
    Pair_003D4C08 *arc_record;
    u8 *moby;
    effect = (Moby_003D4C08 *)func_003C24B0(0x1BE6, 0x2B0);
    if (effect != 0) {
        vars = effect->data;
        effect->group = 255;
        effect->opacity = 255;
        effect->state = 0;
        vars->style = &D_L01_001DF3C0;
        vars->style->height = scale * 0.02f;
        vars->style->width = scale * 0.05f;
        limit = max_arcs < 4 ? max_arcs : 3;
        vars->count = limit;
        index = 0;
        accepted = 0;
        while (accepted < count && arc < vars->count) {
            moby = mobys[index];
            if (moby == 0 || moby[0x20] == 0xFE || moby[0x20] == 0xFD || (*(u16 *)(moby + 0x34) & 2)) goto next;
            arc_record = &vars->arcs[arc];
            if (arc_record->start_moby == 0) {
                arc_record->start_moby = moby;
                switch (mode) {
                case 1: D_L01_001DF3B8 = 0xFF0086FF; D_L01_001DF3BC = 0x200057FF; break;
                case 4: D_L01_001DF3B8 = 0xFFEB86C9; D_L01_001DF3BC = 0x20BA008D; break;
                case 5: D_L01_001DF3B8 = 0xFFBEDB6B; D_L01_001DF3BC = 0x200057FF; break;
                case 2: D_L01_001DF3B8 = 0xFFD1C0FF; D_L01_001DF3BC = 0x204500FF; break;
                case 3:
                default: D_L01_001DF3B8 = 0xFFE6925B; D_L01_001DF3BC = 0x20A40032; break;
                }
                {
                    Pair_003D4C08 *color = &vars->arcs[arc];
                    color->color0 = D_L01_001DF3B8;
                    color->color2 = D_L01_001DF3BC;
                    color->color1 = D_L01_001DF3B8;
                    color->color3 = D_L01_001DF3BC;
                }
            } else {
                arc_record->end_moby = moby;
                arc_record->delay = (ticks * 5 + 2) / 6;
                arc_record->timer = (ticks * 5 + 2) / 6;
                arc++;
            }
            accepted++;
next:
            index++;
        }
        effect->update = 0;
        effect->flags = (effect->flags | 0x41) & 0xEFFF;
        func_L01_004AA7E8((u8 *)effect, 1);
    }
    return (u8 *)effect;
}
/* localdecomp:end func_L01_003D4C08 */

/* localdecomp:start func_L01_003D4E70 */
extern void func_L01_0040C948(u8 *, s32);
/* Draw callback: draws each arc whose timer is running with the shared curve style. */
void func_L01_003D4E70(u8 *effect) {
    s32 i;
    u8 *vars = *(u8 **)(effect + 104);
    for (i = 0; i < *(s32 *)(vars + 676); i++) {
        if (*(s32 *)(vars + i * 224 + 192) > 0) {
            func_L01_0040C948(vars + i * 224, *(s32 *)(vars + 672));
        }
    }
}
/* localdecomp:end func_L01_003D4E70 */

/* localdecomp:start func_L01_003D4EE0 */
/* Writes the world position of the local point at +0x20 of the moby's pvars. */
void func_L01_003D4EE0(void *out, u8 *moby) {
    func_0038D000(out, *(u8 **)(moby + 0x68) + 0x20, moby + 0xC0);
    vec_add_ba(out, out, moby + 0x10);
}
/* localdecomp:end func_L01_003D4EE0 */

/* localdecomp:start func_L01_003D4F30 */
#include "vu0.h"
typedef struct { u8 pad[0x20]; u32 color0; u8 pad24[4]; u32 color1; u8 pad2c[0x84]; vu0_v4 contact; s32 timer; s32 delay; s32 end_moby; u8 padcc[4]; u8 *start_moby; u8 tail[0xC]; } Row_003D4F30;
extern vu0_v4 D_L01_001EAA20[];
/* Updates one arc: its start follows the first moby; when the timer expires it may latch the end
   onto nearby world geometry, throwing sparks if the contact moved far. The end otherwise
   follows the second moby, and the handles wobble. */
void func_L01_003D4F30(u8 *effect, s32 index)
{
    extern void func_L01_003D4EE0_003D4F30(void *, u8 *);
    extern s32 func_L01_003FB640(void *, f32, s32, u8 *);
    extern f32 func_0038CF00(void *, void *);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68_003D4F30(void *, void *, f32);
    extern void func_00382580(void *, f32, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_00474078(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
    extern void func_L01_0040C8A0(void *, s32);
    extern s32 func_0038CAD0(s32 *);
    vu0_v4 last_contact, spark_dir, spark_velocity;
    Row_003D4F30 *arcs = *(Row_003D4F30 **)(effect + 0x68);
    s32 i;
    func_L01_003D4EE0_003D4F30(&arcs[index], arcs[index].start_moby);
    if (arcs[index].timer <= 0) {
        if (func_L01_003FB640(&arcs[index], 4.0f, 0, arcs[index].start_moby)) {
            last_contact = arcs[index].contact;
            arcs[index].contact = D_L01_001EAA20[0];
            arcs[index].end_moby = 0;
            arcs[index].timer = arcs[index].delay;
            if (func_0038CF00(&last_contact, &arcs[index].contact) > 1.6f) {
                func_0038CF68_003D4F30(&spark_dir, &D_L01_001EAA20[2], func_003824E0(1.5f, 1.7f) * 0.020000001f);
                for (i = 0; i < 5; i++) {
                    func_00382580(&spark_velocity, 0.03f, 0.045f);
                    vec_add_ab(&spark_velocity, &spark_velocity, &spark_dir);
                    func_L01_00474078(&arcs[index].contact, &spark_velocity, (func_00382498(20, 30) * 5 + 2) / 6,
                        0.07f, 0.25f, 0.6f, 0.5f, arcs[index].color0, arcs[index].color1, 0, 0);
                }
            }
        }
    }
    if (arcs[index].end_moby == 0) *(vu0_v4 *)((u8 *)&arcs[index] + 0x10) = arcs[index].contact;
    else func_L01_003D4EE0_003D4F30((u8 *)&arcs[index] + 0x10, (u8 *)arcs[index].end_moby);
    if (func_0038CF00(&arcs[index], (u8 *)&arcs[index] + 0x10) > 2.8f) arcs[index].timer = 0;
    else arcs[index].timer = arcs[index].delay;
    func_L01_0040C8A0(&arcs[index], *(s32 *)((u8 *)arcs + 0x2A0));
    if (arcs[index].timer > 0) func_0038CAD0(&arcs[index].timer);
}
/* localdecomp:end func_L01_003D4F30 */

/* localdecomp:start func_L01_003D5198 */
extern void func_L01_00404A10_003D5198(void *, s32);
extern void func_003C2880(u8 *);
extern void func_L01_004450F0(u8 *, int, int);
extern void func_L01_003D4F30_003D5198(u8 *, int);
extern void func_L01_003D4E70(u8 *);

/* Updates the arc effect: each arc whose mobys are still alive is updated and drawn; a dead one
   sets state 1, and the moby is removed on the next frame. */
void func_L01_003D5198(u8 *effect) {
    u8 *vars = *(u8 **)(effect + 0x68);
    u8 *arc;
    u8 *end;
    int i;

    if (effect[0x20] == 0) {
        for (i = 0; i < *(int *)(vars + 676); i++) {
            arc = vars + i * 224;
            end = *(u8 **)(arc + 208);
            if (end == 0) {
                goto kill;
            }
            if (end[0x20] == 254) {
                goto kill;
            }
            if (end[0x20] == 253) {
                goto kill;
            }
            if (*(u16 *)(end + 0x34) & 2) {
                goto kill;
            }
            end = *(u8 **)(arc + 200);
            if (end == 0) {
                goto ok;
            }
            if (end[0x20] == 254) {
                goto kill;
            }
            if (end[0x20] == 253) {
                goto kill;
            }
            if (!(*(u16 *)(end + 0x34) & 2)) {
                goto ok;
            }
        kill:
            func_L01_004450F0(effect, 1, -1);
            continue;
        ok:
            func_L01_003D4F30_003D5198(effect, i);
            ((void (*)(void (*)(u8 *), u8 *))func_L01_00404A10_003D5198)(func_L01_003D4E70, effect);
        }
    } else {
        func_003C2880(effect);
    }
}
/* localdecomp:end func_L01_003D5198 */

/* localdecomp:start func_L01_003D52A8 */
extern vu0_v4 D_L01_001D66E0 __attribute__((section(".sdata")));
extern f32 func_0038D160(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_0038CAD0(s32 *);
extern f32 func_L01_0044AE78(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_003D57E8(vu0_v4 *);
extern void func_L01_004450F0(u8 *, int, int);
extern void func_003C2880(u8 *);
extern void func_L01_003D5F28(Moby_003D4478 *);
extern void func_L01_00404808(void *, void *);

/* Updates the fluttering pieces (feathers in the duck burst). Each is launched, hangs from an
   anchor swinging as it sinks, settles and fades; the moby is removed when all are done. */
void func_L01_003D52A8(u8 *moby) {
    vu0_v4 origin, temp;
    s32 i = 0, finished;
    u8 *vars = *(u8 **)(moby + 0x68);
    origin = *(vu0_v4 *)(moby + 0x10);
    origin.w = *(f32 *)(vars + 0x3D8) * 3.0f;
    finished = 0;
    for (; i < vars[0x3D2] && i < 10; i++) {
        f32 swing_rate = *(f32 *)(vars + i * 0x60 + 0xC);
        f32 swing_size = *(f32 *)(vars + i * 0x60 + 0x4C);
        f32 fall_speed = *(f32 *)(vars + i * 0x60 + 0x1C);
        switch (vars[i * 0x60 + 0x54]) {
        case 0: {
            u8 *piece = vars + i * 0x60;
            *(f32 *)(piece + 0x48) = func_0038D160(*(f32 *)(piece + 0x10), *(f32 *)(piece + 0x14));
            *(f32 *)(piece + 0x44) = 3.1415927f;
            piece[0x54] = 1;
            *(s32 *)(piece + 0x50) = (func_00382498(10, 20) * 5 + 2) / 6;
            break;
        }
        case 1: {
            u8 *piece;
            vec_add_ab(vars + i * 0x60, vars + i * 0x60, vars + i * 0x60 + 0x10);
            piece = vars + i * 0x60;
            func_0038CE20(piece + 0x10, piece + 0x10, 0.90400004f);
            if (func_0038CAD0((s32 *)(piece + 0x50))) {
                func_0038CE20(&temp, piece + 0x30, -swing_size);
                vec_add_ab(piece + 0x20, &temp, piece);
                *(f32 *)(piece + 0x28) -= swing_size * 0.5f;
                *(f32 *)(piece + 0x58) = 1.5707964f;
                *(f32 *)(piece + 0x5C) = 3.1415927f / (swing_rate + swing_rate);
                piece[0x54] = 2;
                *(s32 *)(piece + 0x50) = 1000;
            }
            break;
        }
        case 2: {
            f32 angle, sine, height, vertical, linear;
            u8 *piece;
            *(f32 *)(vars + i * 0x60 + 0x28) -= fall_speed;
            /* +0x5C counts frames, so this is the swing phase. */
            angle = func_L01_0044AE78(*(f32 *)(vars + i * 0x60 + 0x5C) * swing_rate);
            sine = func_0038D0B0(angle);
            linear = sine * 3.0f;
            if (sine >= 0.0f) {
                height = swing_size * (sqrt_asm(sine) + linear) * 0.25f;
            } else {
                height = swing_size * (-sqrt_asm(-sine) + linear) * 0.25f;
            }
            piece = vars + i * 0x60;
            vertical = swing_size * sine * sine * (*(f32 *)(piece + 0x58) / 1.5707964f) * 0.5f;
            *(f32 *)(piece + 0x44) = -(*(f32 *)(piece + 0x58) * sine + 1.5707964f);
            *(f32 *)(piece + 0x48) = -(*(f32 *)(piece + 0x58) * func_0038D0B0(func_L01_0044AE78((*(f32 *)(piece + 0x5C) * swing_rate) * 2.0f)) + 1.5707964f);
            if (vars[0x3D1]) func_L01_003D57E8((vu0_v4 *)(piece + 0x20));
            func_0038CE20(&temp, &D_L01_001D66E0, vertical);
            vec_add_ab(piece, &temp, piece + 0x20);
            func_0038CE20(&temp, piece + 0x30, height);
            vec_add_ab(piece, &temp, piece);
            if (fabs_asm(angle) < 0.1f) *(f32 *)(piece + 0x58) = func_003824E0(30.0f, 60.0f) * 0.017453292f;
            if (*(f32 *)(piece + 8) < *(f32 *)(vars + 0x3D4) || func_0038CAD0((s32 *)(piece + 0x50))) {
                piece[0x54] = 3;
                *(s32 *)(piece + 0x50) = 50;
            }
            break;
        }
        case 3: {
            u8 *piece = vars + i * 0x60;
            *(f32 *)(piece + 0x44) = (*(f32 *)(piece + 0x44) + 1.5707964f) * 0.94f - 1.5707964f;
            piece[0x55] = ((f32)*(s32 *)(piece + 0x50) / 50.0f) * 127.0f;
            if (func_0038CAD0((s32 *)(piece + 0x50))) {
                *(s32 *)(piece + 0x50) = 0;
                piece[0x54] = 4;
            }
            break;
        }
        case 4:
            finished++;
            break;
        }
        {
            u8 *piece = vars + i * 0x60;
            *(f32 *)(piece + 0xC) = swing_rate;
            *(f32 *)(piece + 0x4C) = swing_size;
            *(f32 *)(piece + 0x1C) = fall_speed;
            *(f32 *)(piece + 0x5C) += 1.0f;
        }
    }
    func_L01_004450F0(moby, 1, -1);
    if (finished == vars[0x3D2]) {
        func_L01_004450F0(moby, 4, -1);
        func_003C2880(moby);
    } else if (moby[0x20] != 0 && moby[0x20] != 4) {
        func_L01_00404808(func_L01_003D5F28, moby);
    }
}
/* localdecomp:end func_L01_003D52A8 */

/* localdecomp:start func_L01_003D57E8 */
#include "vu0.h"
extern u8 D_001A4C60[];
/* Pushes a point aside when the hero passes within 3.5 of it, by an amount that grows with his
   movement and closeness. */
void func_L01_003D57E8(vu0_v4 *point) {
    extern f32 func_0038CE68(vu0_v4 *, vu0_v4 *);
    extern f32 func_0038CED8(vu0_v4 *);
    extern void func_0038CF68(vu0_v4 *, vu0_v4 *, f32);
    vu0_v4 from_hero, hero_motion;
    f32 alignment, dist, strength, z;
    vec_sub_ba(&from_hero, point, D_001A4C60 + 0x60);
    vec_sub_ab(&hero_motion, D_001A4C60, D_001A4C60 + 0x2260);
    if (from_hero.z < 0.0f) { from_hero.z *= 0.05f; }
    if (from_hero.z < 0.0f) { z = from_hero.z * 0.02f; } else { z = 0.005f; }
    from_hero.z = z;
    alignment = func_0038CE68(&from_hero, &hero_motion);
    dist = func_0038CED8(&from_hero);
    if (3.5f - dist > 0.0f) {
        if (alignment > -0.5f && alignment < 0.0f) { alignment = -0.5f; }
        if (alignment < 0.1f && alignment >= 0.0f) { alignment = 0.1f; }
        strength = (3.5f - dist) / 3.5f;
        dist = func_0038CED8(&hero_motion);
        func_0038CF68(&from_hero, &from_hero, dist * strength * 1.6f * alignment);
        vec_add_ab(point, point, &from_hero);
    }
}
/* localdecomp:end func_L01_003D57E8 */

/* localdecomp:start func_L01_003D59C0 */
/* Each record address is an inline argument built in one register (index * sizeof + vars, retail's
 * per-store mul_acc sums); record is formed after the first random call, so 0x60 lives in $s0.
 * Integer record address as entry_00319718 (func_L01_00319718); inline parameter copy as
 * qcopy_00348A98 (func_L01_00348A98). */
static __inline__ vu0_v4 *rec_vec_003D59C0(u32 addr, s32 off) { return (vu0_v4 *)(addr + off); }
typedef struct { vu0_v4 pos, vel, anchor, swing_dir, angles; s32 timer; u8 phase, alpha; u8 p56[2]; s32 tilt, age; } Rec_003D59C0;
/* Initializes piece `index`: a random launch velocity and start position (by kind: a sideways
   burst, or scattered within `radius`), and its random swing rate, fall speed and swing size. */
void func_L01_003D59C0(M_3D41E8 *moby, s32 index, void *position, void *matrix,
                       f32 launch_speed, f32 radius, f32 swing_rate, f32 swing_size, f32 fall_speed) {
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382468(s32);
    extern void func_L01_00443B18(void *, f32);
    extern void func_0038D000(void *, void *, void *);
    extern void func_0038CF68(vu0_v4 *, vu0_v4 *, f32);
    vu0_v4 velocity, point;
    V_3D41E8 *vars = moby->x68;
    Rec_003D59C0 *record;
    f32 f;
    switch (vars->kind) {
    case 1:
        velocity.x = func_003824E0(2.0f, 4.0f) * launch_speed * 0.0200000014f;
        velocity.y = func_003824E0(3.0f, vars->count + 4.0f) * launch_speed * 0.0200000014f * 0.5f;
        if (func_00382468(2)) velocity.y = -velocity.y;
        velocity.z = func_003824E0(0, 1.0f) * 0.0200000014f;
        *(vu0_q *)&point = *(vu0_q *)position;
        break;
    case 2: case 3: case 4:
        func_L01_00443B18(&velocity, launch_speed * 4.0f * 0.0200000014f);
        velocity.z = func_003824E0(0, 4.0f) * 0.0200000014f;
        func_L01_00443B18(&point, radius);
        point.z = func_003824E0(0, radius * 0.25f);
        vec_add_ba(&point, &point, position);
        break;
    }
    func_0038D000(&velocity, &velocity, matrix);
    *rec_vec_003D59C0(index * sizeof(Rec_003D59C0) + (u32)vars, 0x0) = point;
    *rec_vec_003D59C0(index * sizeof(Rec_003D59C0) + (u32)vars, 0x20) = point;
    *rec_vec_003D59C0(index * sizeof(Rec_003D59C0) + (u32)vars, 0x30) = velocity;
    *rec_vec_003D59C0(index * sizeof(Rec_003D59C0) + (u32)vars, 0x10) = velocity;
    *rec_vec_003D59C0(index * sizeof(Rec_003D59C0) + (u32)vars, 0x40) = *(vu0_v4 *)((u8 *)moby + 0xF0);
    f = func_003824E0(swing_rate * 0.75f, swing_rate * 1.25f);
    record = (Rec_003D59C0 *)(index * sizeof(Rec_003D59C0) + (u32)vars);
    record->pos.w = f * 2.0f * 3.14159274f / 50.3333321f;
    record->vel.w = func_003824E0(fall_speed * 0.75f, fall_speed * 2.0f);
    record->angles.w = func_003824E0(swing_size * 0.5f, swing_size * 1.5f);
    record->timer = 0;
    record->phase = 0;
    record->age = 0;
    record->tilt = 0;
    record->swing_dir.z = 0;
    record->alpha = 0x7F;
    func_0038CF68(&record->swing_dir, &record->swing_dir, 1.0f);
}
/* localdecomp:end func_L01_003D59C0 */

/* localdecomp:start func_L01_003D5C98 */
extern void func_L01_004450F0(u8 *, int, int);
extern u8 *func_003C24B0(s32, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern s32 func_00382468(s32);
extern void func_L01_003D59C0(M_3D41E8 *, s32, void *, void *, f32, f32, f32, f32, f32);
extern f32 func_003824E0(f32, f32);

/* Spawns up to 10 fluttering pieces at `pos`, oriented by the source moby. Kind 0 shows the
   moby's own model; other kinds are drawn as quads with one of two textures. Returns the new
   moby, or 0. */
M_3D41E8 *func_L01_003D5C98(M_3D41E8 *source, s128_3D41E8 *pos, s32 count, s32 kind, s32 texture_a, s32 texture_b, u8 hero_pushes,
                        f32 swing_rate, f32 swing_size, f32 fall_speed, f32 launch_speed, f32 radius) {
    M_3D41E8 *moby = ((M_3D41E8 * (*)(s32, s32))func_003C24B0)(7181, 1008);
    if (moby) {
        V_3D41E8 *vars;
        s32 i;
        vars = moby->x68;
        moby->x30 = source->x30;
        moby->x32 = source->x30;
        moby->x10 = *pos;
        ((void (*)(M_3D41E8 *, s32, s32))func_L01_004450F0)(moby, 0, -1);
        vars->hero_pushes = hero_pushes;
        vars->kind = kind;
        vars->count = count;
        vars->floor_z = func_003C3D30(pos, 0, 0, 0.5f) + 0.1f;
        if (vars->kind == 1) {
            vars->colour = func_00382468(2) ? 0x7F205050 : 0x7F50A0A0;
        }
        for (i = 0; i < count && i < 10; i++) {
            func_L01_003D59C0(moby, i, pos, source->xC0, launch_speed, radius, swing_rate, swing_size, fall_speed);
        }
        if (kind == 0) {
            moby->x23 = 127;
            moby->x31 = 1;
            moby->x34 &= ~1;
            moby->x7C = (1 << func_00382468(4)) - 0x8000;
        } else {
            moby->x31 = 0;
            moby->x34 |= 1;
            vars->texture_a = texture_a;
            vars->texture_b = texture_b;
            vars->half_width = func_003824E0(0.06f, 0.1f) * launch_speed;
            vars->half_height = func_003824E0(0.06f, 0.1f) * launch_speed;
        }
    }
    return moby;
}
/* localdecomp:end func_L01_003D5C98 */

/* localdecomp:start func_L01_003D5ED0 */
extern void func_0038D000(void *, void *, void *);

/* Transforms the local point (x, y, z) by a matrix and adds a center, writing the result to the
   third argument. */
void func_L01_003D5ED0(void *centre, void *matrix, f32 *out, f32 x, f32 y, f32 z) {
    out[0] = x;
    out[1] = y;
    out[2] = z;
    func_0038D000(out, out, matrix);
    vec_add_ba(out, out, centre);
}
/* localdecomp:end func_L01_003D5ED0 */

/* localdecomp:start func_L01_003D5F28 */




extern s32 func_00382468(s32);
extern void func_003D93B0(Quad_003D4478 *, s32, s32, s32);
extern void func_0038D308(void *, void *);
extern void func_L01_003D5ED0(void *, void *, f32 *, f32, f32, f32);
extern void func_003D2DA0(Quad_003D4478 *, s32, s32);

/* Draw callback: draws each fluttering piece as a textured quad oriented by its angles, tinted
   by kind and faded by its alpha. */
void func_L01_003D5F28(Moby_003D4478 *moby) {
    Quad_003D4478 quad;
    u8 matrix[48];
    Hdr_003D4478 *vars;
    Elem_003D4478 *piece;
    u32 color;
    s32 odd;
    s32 i;

    vars = moby->data;
    for (i = 0; i < vars->count && i < 10; i++) {
        piece = &vars->elem[i];
        odd = i % 2;
        quad.uv[0] = 0.0f;
        quad.uv[1] = 0.0f;
        quad.uv[2] = 0.0f;
        quad.uv[3] = 1.0f;
        quad.uv[4] = 1.0f;
        quad.uv[5] = 0.0f;
        quad.uv[6] = 1.0f;
        quad.uv[7] = 1.0f;
        switch (vars->mode) {
        case 1:
            color = vars->color;
            break;
        case 2:
            color = odd ? 0x7F00E7B9 : 0x7F297E38;
            break;
        case 3:
            func_00382468(2);
            color = 0x7F54F6D9;
            break;
        default:
            color = 0x7F808080;
            break;
        }
        color &= 0xFFFFFF;
        color += piece->alpha << 24;
        quad.color[3] = color;
        quad.color[2] = color;
        quad.color[1] = color;
        quad.color[0] = color;
        func_003D93B0(&quad, odd ? vars->h3C4 : vars->h3C6, 0, 128);
        func_0038D308(matrix, vars->elem[i].mtx);
        func_L01_003D5ED0(piece, matrix, quad.v[0], 0.0f, vars->w, -vars->h);
        func_L01_003D5ED0(piece, matrix, quad.v[1], 0.0f, vars->w, vars->h);
        func_L01_003D5ED0(piece, matrix, quad.v[2], 0.0f, -vars->w, -vars->h);
        func_L01_003D5ED0(piece, matrix, quad.v[3], 0.0f, -vars->w, vars->h);
        func_003D2DA0(&quad, 0, 0);
    }
}
/* localdecomp:end func_L01_003D5F28 */

/* localdecomp:start func_L01_003D6158 */
extern void func_L01_00450DE8(void *, void *, f32, f32, f32);
extern M_3D41E8 *func_L01_003D5C98(M_3D41E8 *o, s128_3D41E8 *pos, s32 n, s32 mode, s32 a, s32 b, u8 c, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4);
/* Bursts `count` quad pieces with textures `texture_a` and `texture_b` from a point 0.35 ahead
   of the moby at height `height`, launched at speed `launch_speed`. */
void func_L01_003D6158(M_3D41E8 *source, s32 texture_a, s32 texture_b, s32 count, s32 unused, f32 launch_speed, f32 height) {
    s128_3D41E8 position;

    func_L01_00450DE8(source, &position, 0.35f, 0.0f, height);
    func_L01_003D5C98(source, &position, count, 1, texture_a, texture_b, 1, 0.2f, 1.0f, 0.004f, launch_speed, 0.0f);
}
/* localdecomp:end func_L01_003D6158 */

/* localdecomp:start func_L01_003D6218 */
typedef struct { u128_t velocity; u8 spin[16]; s16 fuse_timer, arm_timer; s32 big, curve_slot; } Data_003D6218;
typedef struct { u8 pad0[16]; u128_t position; u8 state; u8 pad21[11]; f32 scale; u8 opacity, pad31; s16 group; u16 flags; u8 pad36[0x68-0x36]; Data_003D6218 *data; u8 pad6C[0xC0-0x6C]; u8 matrix[0x30]; f32 rotation[4]; } Moby_003D6218;
extern s32 D_L01_001DF424;
__asm__(".extern D_L01_001DF424, 4");
/* Spawns an egg (class 0x1C59) with the given velocity and a random tumble and fuse. `arm_delay`
   adds to the frames before it can touch targets, and `big` selects the big blast. Returns it,
   or 0. */
u8 *func_L01_003D6218(void *position, void *velocity, s32 arm_delay, s32 big, s32 unused) {
    extern u8 *func_003C24B0(s32, s32);
    extern s32 func_00382498(s32, s32);
    extern f32 func_00382538(void);
    extern void func_0038D308(void *, void *);
    extern f32 func_003824E0(f32, f32);
    extern void func_003C4840(void *, void *, f32);
    extern s32 func_L01_004C85C8(void *, s32, f32, f32, f32);
    extern void func_003C7C38(void *);
    Moby_003D6218 *egg = (Moby_003D6218 *)func_003C24B0(0x1C59, 0x80);
    Data_003D6218 *vars;
    if (egg) {
        egg->state = 0;
        egg->opacity = egg->group = 255;
        vars = egg->data;
        egg->position = *(u128_t *)position;
        vars->velocity = *(u128_t *)velocity;
        vars->fuse_timer = (func_00382498(360, 500) * 5 + 2) / 6;
        egg->flags |= 0x100;
        egg->rotation[0] = func_00382538();
        egg->rotation[1] = func_00382538();
        egg->rotation[2] = func_00382538();
        func_0038D308(egg->matrix, egg->rotation);
        { f32 speed = func_003824E0(0.05235987901687622f, 0.10471975803375244f);
        func_003C4840(vars->spin, egg->matrix + 0x10, speed); }
        vars->big = big;
        vars->arm_timer = arm_delay + (D_L01_001DF424 * 5 + 2) / 6;
        egg->scale *= 0.25f;
        vars->curve_slot = func_L01_004C85C8(egg, 0, 1.0f, 1.0f, 1.0f);
        func_003C7C38(egg);
    }
    return (u8 *)egg;
}
/* localdecomp:end func_L01_003D6218 */

/* localdecomp:start func_L01_003D6398 */
#include "structs/weapon.h"
typedef struct {
    vu0_v4 velocity;
    vu0_v4 spin;
    s16 fuse_timer;
    s16 arm_timer;
    s32 big;
    s32 curve_slot;
} Vars_003D6398;
typedef struct {
    vu0_q start, end, velocity;
    u8 *hit;
    s32 *options;
    s32 mode;
    f32 radius, factor0, factor1;
    s32 flags, unknown;
    s32 field50;
    s32 field54;
    s32 field58;
    f32 field5C;
} Move_003D6398;
typedef struct {
    vu0_v4 dir;
    u8 *owner;
    s32 flags;
    u8 kind, count;
    s16 oclass;
    f32 damage;
    s32 field20;
} Hit_003D6398;
typedef struct { s32 w[3]; } Options_003D6398;
extern Options_003D6398 D_L01_001DF428;
extern f32 D_L01_001DF400;
__asm__(".extern D_L01_001DF400, 4");
extern f32 D_L01_001DF40C;
__asm__(".extern D_L01_001DF40C, 4");
extern f32 D_L01_001DF410;
__asm__(".extern D_L01_001DF410, 4");
extern f32 D_L01_001DF420;
__asm__(".extern D_L01_001DF420, 4");
/* A weapon projectile's update (34 places): in flight it moves, spins and sweeps for collisions,
 * steers toward the nearest enemy when its weapon row's level is 2 or more, and explodes on a hit;
 * at that level it also trails particles every frame. */
void func_L01_003D6398(u8 *moby) {
    extern void func_003C5180(void *, void *, s32);
    extern void func_L01_004CAB30(void *, void *);
    extern void func_L01_004C8688(s32, void *, s32);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_004C7D40(void *, void *, f32);
    extern s32 func_L01_004C7E70(Move_003D6398 *, s32);
    extern s32 func_L01_004CB018(s32);
    extern void func_0038D850(void *, void *, void *);
    extern u8 *func_00382348(void *);
    extern s32 func_003C4B50(void *);
    extern f32 func_0038CF00(void *, void *);
    extern f32 func_0038CE68(void *, void *);
    extern void func_0038CE90(void *, void *, void *);
    extern f32 func_L01_00443A18(f32, f32);
    extern void func_003C4840(void *, void *, f32);
    extern s32 func_0038CB00(void *);
    extern void func_L01_00446978(void *, void *);
    extern void func_L01_004C8668(s32);
    extern void func_L01_004C7D98(void *, void *);
    extern s32 func_003D4D00(void *, s32, void *, s32, f32);
    extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern u8 *func_L01_004669B0(void *, s32, void *, u32, s32, f32, f32, f32, f32);
    extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32,
                                 s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                                 s32, s32);
    extern u8 *D_L01_001EEA80[];
    extern u8 *D_L01_00221098[];
    vu0_v4 up;
    vu0_v4 previous_pos;
    Vars_003D6398 *vars = *(Vars_003D6398 **)(moby + 0x68);

    func_003C5180(moby + 0x10, &up, 1);
    func_L01_004CAB30(moby + 0x10, moby + 0x10);
    if (moby[0x20] == 0) {
        {
            Options_003D6398 options;
            Move_003D6398 move;
            s32 hits, surface, explode;
            f32 radius;

            previous_pos = *(vu0_v4 *)(moby + 0x10);
            vec_add_ab(moby + 0x10, moby + 0x10, &vars->velocity);
            func_L01_004C8688(vars->curve_slot, vars, 0);
            func_0038CF68(&vars->velocity, &vars->velocity, func_0038CEA8(&vars->velocity) * 0.995f);
            func_L01_004C7D40(moby + 0x10, &vars->velocity, 0.00584f);
            options = D_L01_001DF428;
            move.start = *(vu0_q *)&previous_pos;
            move.end = *(vu0_q *)(moby + 0x10);
            move.velocity = *(vu0_q *)&vars->velocity;
            move.options = options.w;
            move.mode = 3;
            move.radius = D_L01_001DF40C;
            move.factor0 = (D_L01_001DF400 - 1.0f) * 1.2f + 1.0f;
            move.factor1 = 1.5f;
            move.field5C = 0.09f;
            move.hit = moby;
            move.flags = 0;
            move.unknown = 0;
            move.field58 = 1;
            move.field50 = 1;
            hits = func_L01_004C7E70(&move, -1);
            surface = func_L01_004CB018(move.field54);
            *(vu0_q *)(moby + 0x10) = move.end;
            *(vu0_q *)&vars->velocity = move.velocity;
            func_0038D850(moby + 0xC0, moby + 0xC0, &vars->spin);
            func_0038D850(moby + 0xD0, moby + 0xD0, &vars->spin);
            func_0038D850(moby + 0xE0, moby + 0xE0, &vars->spin);
            if (hits > 0) {
                if ((D_L01_002C5600 + D_001425C0[0x8F])->b1 >= 2) {
                    s32 n = func_003D4D00(moby + 0x10, 1, (void *)D_001A71A0, 0, 7.0f);
                    s32 best = -1;
                    if (n != 0) {
                        f32 nearest = 10000.0f;
                        s32 i;
                        for (i = 0; i < n; i++) {
                            u8 *t = D_L01_001EEA80[i];
                            u8 *h;
                            if (t[0x31] != 0 && !func_003C4B50(t) && (h = func_00382348(t)) != 0 &&
                                !(*(f32 *)h <= 0.0f) && t != 0 && *(u8 **)(t + 0x24) != 0 &&
                                (*(u8 **)(t + 0x24))[0x46] == 5) {
                                f32 d = func_0038CF00(t + 0x10, moby + 0x10);
                                if (d < nearest) {
                                    nearest = d;
                                    best = i;
                                }
                            }
                        }
                        if (best >= 0) {
                            u8 *t = D_L01_001EEA80[best];
                            u8 *h = func_00382348(t);
                            vu0_v4 axis, turn, side, to, part, aim;
                            f32 len;
                            axis = *(vu0_v4 *)(t + 0x10);
                            if (D_L01_001D673C) {
                                func_0038CE20(&turn, t + 0xE0, *(f32 *)(h + 0x10));
                                vec_add_ab(&axis, &axis, &turn);
                            } else {
                                axis.z += *(f32 *)(h + 0x10);
                            }
                            func_0038CE20(&turn, &up, func_0038CE68(&up, &vars->velocity));
                            vec_sub_ab(&side, &vars->velocity, &turn);
                            len = func_0038CEA8(&side);
                            if (len != 0.0f) {
                                f32 dot;
                                vec_sub_ba(&to, &axis, moby + 0x10);
                                dot = func_0038CE68(&to, &up);
                                func_0038CE20(&part, &up, dot);
                                vec_sub_ab(&aim, &to, &part);
                                if (len < 0.080000006f) {
                                    len = 0.080000006f;
                                }
                                func_0038CF68(&aim, &aim, len);
                                vec_add_ab(&vars->velocity, &aim, &turn);
                            }
                        }
                    }
                }
                {
                vu0_v4 axis, turn;
                f32 angle, speed;
                axis = vars->velocity;
                axis.z = 0.0f;
                func_0038CE90(&axis, &axis, &up);
                func_0038CF68(&axis, &axis, 1.0f);
                angle = func_L01_00443A18(0.0f, 0.5235988f);
                if (fabs_asm(angle) < 1e-05f) {
                    func_003C4840(&turn, &up, angle);
                    func_0038D850(&axis, &axis, &turn);
                }
                speed = ((f32)vars->fuse_timer + 1.0f) * 0.017453292f * 0.020000001f;
                func_003C4840(&vars->spin, &axis, func_003824E0(speed, speed));
                func_003A52A0(0, 0, moby);
                if (func_0038CEA8(&vars->velocity) <= 0.010000001f) {
                    vars->fuse_timer = 0;
                }
                }
            }
            {
                Hit_003D6398 hit;
                hit.owner = moby;
                hit.flags = 0x01030000;
                hit.field20 = 1;
                explode = 0;
                hit.damage = ((struct WeaponRow *)(D_L01_002C5600 + D_001425C0[0x8F]))->damage;
                hit.dir = vars->velocity;
                func_0038CF68(&hit.dir, &hit.dir, 1.0f);
                hit.kind = 3;
                hit.dir.w = 5627.925f;
                hit.count = 1;
                hit.oclass = *(s16 *)(moby + 0xAA);
                radius = 2.0f;
                if (vars->big) {
                    radius = 8.0f;
                }
                if (func_0038CB00(&vars->fuse_timer) || (hits > 0 && (u32)(surface - 1) < 2)) {
                    explode = 1;
                } else if (vars->arm_timer == 0) {
                    s32 n = func_003D4D00(moby + 0x10, 1, (void *)D_001A71A0, 0, radius);
                    s32 i;
                    for (i = 0; i < n; i++) {
                        u8 *t = D_L01_001EEA80[i];
                        u8 *h = func_00382348(t);
                        if (func_003C4B50(t) || (h != 0 && 0.0f < *(f32 *)h && *(s16 *)(h + 6) == 0)) {
                            s16 c = *(s16 *)(t + 0xAA);
                            if (c != 0x189B && c != 0x1BC3) {
                                func_L01_00446978(t, &hit);
                                explode = 1;
                                break;
                            }
                        }
                    }
                } else {
                    if (--vars->arm_timer < 0) {
                        vars->arm_timer = 0;
                    }
                }
                if (explode) {
                    func_003A52A0(1, 0, moby);
                    func_L01_003303B8(moby + 0x10, 0, 5, 5, 5, 10, 0, 3, 0.3f, 0.0f, 0.0f, 0.0f,
                                      0, 0, 0, 0, 0, 0, 0x10000, (s32)D_L01_001DAFEC, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                                      0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    func_L01_004C8668(vars->curve_slot);
                    func_003C2880(moby);
                    return;
                }
            }
        }
    }
    {
        f32 scale = D_L01_001DF410;
        if (vars->big) {
            scale = D_L01_001DF420;
        }
        if (!D_L01_001D673C && !D_L01_001D6740) {
            func_L01_004471A8(moby, scale);
        }
    }
    if ((D_L01_002C5600 + D_001425C0[0x8F])->b1 >= 2) {
        vu0_v4 vel;
        u8 *p;
        s32 i;
        for (i = 0; i < 1; i++) {
            u32 color;
            u8 *q;
            previous_pos = *(vu0_v4 *)(moby + 0x10);
            previous_pos.x += func_003824E0(-0.02f, 0.02f);
            previous_pos.y += func_003824E0(-0.02f, 0.02f);
            previous_pos.z += func_003824E0(-0.02f, 0.02f);
            func_L01_004C7D98(moby + 0x10, &vel);
            func_0038CE20(&vel, &vel, func_003824E0(0.4f, 1.0f) * 0.020000001f);
            if (func_00382468(4)) {
                color = func_00382498(0x40, 0x64) | 0x5F404000;
            } else {
                color = (func_00382498(0x96, 0x64) << 16) | 0x5F002C2C;
            }
            q = func_L01_004713C8(&previous_pos, &vel, (func_00382498(10, 15) * 5 + 2) / 6, color, 1, 0x4F, 0,
                                  58800.0f, 27299.998f, 0.0f, 0);
            if (q != 0) {
                q[2] = *D_L01_00221098[0x5B];
            }
        }
        func_L01_004C7D98(moby + 0x10, &vel);
        func_0038CE20(&vel, &vel, func_003824E0(0.4f, 1.0f) * 0.020000001f);
        previous_pos.x += func_003824E0(-0.02f, 0.02f);
        previous_pos.y += func_003824E0(-0.02f, 0.02f);
        previous_pos.z += func_003824E0(-0.02f, 0.02f);
        {
            s32 count = func_00382468(5) + 1;
            f32 size = func_003824E0(0.25f, 0.4f) * 210000.0f;
            p = func_L01_004669B0(&previous_pos, count, &vel, func_00382498(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, size);
        }
        if (p != 0) {
            p[3] = func_00382468(2) ? 0x44 : 0x48;
            *(s16 *)(p + 0xA) = 2;
        }
    }
}
/* localdecomp:end func_L01_003D6398 */

/* localdecomp:start func_L01_003D6F10 */
typedef struct { vu0_v4 up; vu0_v4 side; vu0_v4 points[8]; f32 radius; u8 padA4[0x1A]; u8 own_gravity; } Vars_003D6F10;
extern const vu0_v4 D_L01_001D66B0;
extern vu0_v4 D_L01_001EAA40;
/* Picks eight points for the explosion, within its radius (the first three within half of it):
   on the ground below the moby, or, in the other gravity mode, around the local up axis. Each
   point's w holds its distance. */
void func_L01_003D6F10(u8 *moby) {
    extern f32 func_003C3D30(void *, s32, s32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038CE68(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038D890(void *, void *, void *, f32);
    vu0_v4 offset;
    vu0_v4 position;
    vu0_v4 normal;
    Vars_003D6F10 *vars = *(Vars_003D6F10 **)(moby + 0x68);
    f32 half_radius = vars->radius * 0.5f;
    f32 radius, angle, ground_z;
    s32 i;
    s32 j;
    if (vars->own_gravity == 0) {
        ground_z = func_003C3D30(moby + 0x10, 0, 0, 3.0f);
        func_0038CF68(&vars->up, &D_L01_001EAA40, 1.0f);
        vars->up.w = ground_z;
        for (i = 0; i < 8; i++) {
            if (i < 3) radius = func_003824E0(0.0f, half_radius);
            else radius = func_003824E0(half_radius, vars->radius);
            angle = func_00382538();
            qzero(&offset);
            offset.x = func_0038D098(angle) * radius;
            offset.y = func_0038D0B0(angle) * radius;
            vec_add_ba(&vars->points[i], &offset, moby + 0x10);
            { f32 height = vars->up.w;
            vars->points[i].w = radius;
            vars->points[i].z = height; }
        }
    } else {
        vu0_q c, p, n, pq;
        pq = *(vu0_q *)(moby + 0x10);
        __asm__("lqc2 %0, %1" : "=j"(c) : "i"(&D_L01_001D66B0));
        *(vu0_q *)&position = pq;
        __asm__("lqc2 %0, %1" : "=j"(p) : "m"(position));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(n) : "j"(c), "j"(p));
        __asm__("sqc2 %1, %0" : "=m"(normal) : "j"(n));
        func_0038CE20(&normal, &vars->up, func_0038CE68(&vars->up, &normal));
        vec_add_ba(&normal, &position, &normal);
        { vu0_q c2, n2, r2;
            __asm__("lqc2 %0, %1" : "=j"(c2) : "i"(&D_L01_001D66B0));
            __asm__("lqc2 %0, %1" : "=j"(n2) : "m"(normal));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(r2) : "j"(c2), "j"(n2));
            __asm__("sqc2 %1, %0" : "=m"(normal) : "j"(r2));
        }
        func_0038CF68(&normal, &normal, 1.0f);
        *(vu0_q *)&vars->side = *(vu0_q *)&normal;
        for (j = 0; j < 8; j++) {
            qzero(&offset);
            func_0038D890(&offset, &normal, &vars->up, func_00382538());
            if (j < 3) radius = func_003824E0(0.0f, half_radius);
            else radius = func_003824E0(half_radius, vars->radius);
            func_0038CE20(&offset, &offset, radius);
            vec_add_ab(&vars->points[j], &offset, moby + 0x10);
            vars->points[j].w = radius;
        }
    }
}
/* localdecomp:end func_L01_003D6F10 */
