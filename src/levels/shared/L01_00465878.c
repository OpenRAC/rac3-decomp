#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00465878 */
extern s32 D_L01_001D673C;
extern u32 D_L01_001DFB40;
typedef struct {
    vu0_v4 velocity;
    s32 rgba_start, rgba_end;
    s16 life_start, sheds;
    f32 size_start;
} Vars_00465878;
/* Updates a type-0x0F fire or smoke puff: ages it, shrinks its size and lerps its color by the
   life left, then moves it under gravity. With shedding on it throws a child puff on odd frames,
   otherwise it keeps 0.96 of its velocity. */
void func_L01_00465878(u8 *particle) {
    extern s32 func_0038CB00(u8 *);
    extern void func_003CD250(u8 *);
    extern s32 func_L01_00447470_00465878(s32, s32, f32);
    extern void func_003C5180(void *, void *, s32);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_L01_004CAB30(void *, void *);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_00382498(s32,s32);
    extern void func_L01_00465738(void *,void *,s32,s32,s32,s32,s32,s32,s32,f32);
    Vars_00465878 *vars = (Vars_00465878 *)(particle+0x20);
    vu0_v4 *position;
    struct { vu0_v4 copy,gravity,jitter,random; } v;
    f32 length;
    if (func_0038CB00(particle+0xA)) {
        func_003CD250(particle);
        return;
    }
    position=(vu0_v4 *)(particle+0x10);
    *(f32 *)(particle+0xC)=(f32)*(s16 *)(particle+0xA)*vars->size_start/(f32)vars->life_start;
    *(s32 *)(particle+4)=func_L01_00447470_00465878(vars->rgba_end,vars->rgba_start,(f32)*(s16 *)(particle+0xA)/(f32)vars->life_start);
    vec_add_ab(position,position,&vars->velocity);
    if (D_L01_001D673C) {
        func_003C5180(position,&v.gravity,0);
        func_0038CE20(&v.gravity,&v.gravity,vars->velocity.w);
        vec_add_ab(&vars->velocity,&vars->velocity,&v.gravity);
    } else {
        vars->velocity.z -= vars->velocity.w;
    }
    v.copy=*(vu0_v4 *)(particle+0x10);
    /* A nonzero position w makes the particle follow the moving platform, starting from its
       second frame. */
    if (*(f32 *)(particle+0x1C) != 0.0f) {
        if (*(f32 *)(particle+0x1C) == 2.0f) func_L01_004CAB30(position,position);
        *(f32 *)(particle+0x1C)=2.0f;
    }
    if (vars->sheds && (D_L01_001DFB40 & 1)) {
        *(vu0_q *)&v.random=0;
        v.random.x=func_003824E0(-1.0f,1.0f);
        v.random.y=func_003824E0(-1.0f,1.0f);
        v.random.z=func_003824E0(-1.0f,1.0f);
        v.jitter=v.random;
        length=func_0038CEA8(vars);
        func_0038CF68(&v.jitter,&v.jitter,length*func_003824E0(0.15f,0.25f));
        vec_add_ab(&v.jitter,&v.jitter,&vars->velocity);
        func_0038CE20(&v.jitter,&v.jitter,func_003824E0(0.75f,0.95f));
        func_L01_00465738(position,&v.jitter,*(s32 *)(particle+4),vars->rgba_end,(func_00382498(15,30)*5+2)/6,0,particle[2],particle[3],(s32)*(f32 *)(particle+0x1C),*(f32 *)(particle+0xC));
    } else {
        func_0038CE20(vars,vars,0.96f);
    }
}
/* localdecomp:end func_L01_00465878 */

/* localdecomp:start func_L01_00465B30 */
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    s128 velocity;
    s32 rgba_start;
    s32 rgba_end;
    s16 life_start;
    s16 kind;
    f32 size_start;
} Sub_00462578;

extern f32 D_L01_001DFB4C;
extern u8 *D_L01_002210D8[];
extern s32 func_00382468(s32);
extern u8 *func_L01_004618E0(s32);
extern u8 func_0013D3E0(void);

/* Spawns a type-0x10 falling drop at a position with a velocity, start and end colors, size and
   life; kind picks its gravity and texture. Returns it, or 0 if life is 0, the pool is full, or
   it is randomly skipped because the pool is nearly full (probably what D_L01_001DFB4C
   measures). */
u8 *func_L01_00465B30(s128 *position, s128 *velocity, s32 rgba, s32 rgba_end, f32 size, s32 life, s32 kind) {
    u8 *particle;
    Sub_00462578 *vars;
    u8 *texture_entry;

    if (life == 0) {
        return 0;
    }
    {
        if (0.9f < D_L01_001DFB4C) {
            if (func_00382468(3) == 0) {
                return 0;
            }
        }
        if (0.95f < D_L01_001DFB4C) {
            if (func_00382468(2) == 0) {
                return 0;
            }
        }
        if (1.0f < D_L01_001DFB4C) {
            if (func_00382468(1) == 0) {
                return 0;
            }
        }
    }
    particle = func_L01_004618E0(16);
    if (particle != 0) {
        *(s128 *)(particle + 16) = *position;
        *(s32 *)(particle + 4) = rgba;
        particle[1] = 0;
        *(f32 *)(particle + 12) = size;
        particle[9] = 68;
        particle[3] = 68;
        particle[8] = func_0013D3E0();
        texture_entry = D_L01_002210D8[0] + kind;
        if (kind == 3) {
            texture_entry = D_L01_002210D8[0];
        }
        vars = (Sub_00462578 *)(particle + 32);
        particle[2] = *texture_entry;
        *(s16 *)(particle + 10) = life;
        vars->life_start = life;
        vars->size_start = size;
        vars->rgba_start = rgba;
        vars->rgba_end = rgba_end;
        vars->kind = kind;
        vars->velocity = *velocity;
        ((f32 *)vars)[3] = ((f32 *)position)[2] - 0.5f;
    }
    return particle;
}
/* localdecomp:end func_L01_00465B30 */

/* localdecomp:start func_L01_00465CD0 */
typedef struct { f32 f[4]; } Gravity_00465CD0;
extern Gravity_00465CD0 D_L01_001D7F00;
extern f32 D_L01_001DFB4C;
extern vu0_v4 D_L01_001E29C0;
__asm__(".extern D_L01_001DFB4C,4");
/* Updates a type-0x10 falling drop: lerps its color, fades it out near the camera and lets it
   fall. It is freed when its life ends or it drops below its floor height; a kind-1 drop then
   throws a kind-3 drop as a splash. */
void func_L01_00465CD0(u8 *particle)
{
    extern s32 func_0038CB00(u8 *);
    extern void func_003CD250(u8 *);
    extern s32 func_L01_00447470_00465CD0(s32,s32,f32);
    extern f32 func_0038CF00(void *,void *);
    extern f32 func_003824E0(f32,f32);
    extern s32 func_00382498(s32,s32);
    extern u8 *func_L01_00465B30(s128 *,s128 *,s32,s32,f32,s32,s32);
    struct { vu0_q pos; Gravity_00465CD0 gravity; } saved;
    u8 *vars=particle+0x20;
    s32 alpha,rgba,rgba_end;
    f32 distance,size;
    saved.gravity=D_L01_001D7F00;
    if(*(s16 *)(vars+0x1a)==3 && D_L01_001DFB4C>0.95f) func_0038CB00(particle+0xa);
    if(func_0038CB00(particle+0xa)) goto destroy;
    *(s32 *)(particle+4)=func_L01_00447470_00465CD0(*(s32 *)(vars+0x14),*(s32 *)(vars+0x10),(f32)*(s16 *)(particle+0xa)/(f32)*(s16 *)(vars+0x18));
    alpha=*(s32 *)(particle+4)>>24;
    distance=func_0038CF00(particle+0x10,&D_L01_001E29C0);
    if(*(s16 *)(particle+0xa)<5) alpha=alpha**(s16 *)(particle+0xa)/5;
    if(distance<4.0f) goto destroy;
    if(distance<8.0f) alpha=(s32)((f32)alpha*(distance-4.0f)*0.25f);
    *(s32 *)(particle+4)=(alpha<<24)|(*(s32 *)(particle+4)&0xffffff);
    vec_add_ab(particle+0x10,particle+0x10,vars);
    *(f32 *)(vars+8)-=saved.gravity.f[*(s16 *)(vars+0x1a)];
    saved.pos=*(vu0_q *)(particle+0x10);
    if(*(f32 *)(particle+0x18)<*(f32 *)(vars+0xc)) {
        if(*(s16 *)(vars+0x1a)==1) {
            rgba=func_L01_00447470_00465CD0(0x7f000000,0x7f182030,func_003824E0(0.25f,1.0f));
            rgba_end=func_L01_00447470_00465CD0(0,0x5f5f5f,func_003824E0(0.5f,1.0f));
            *(f32 *)(vars+8)=0.0f;
            size=func_003824E0(200000.0f,300000.0f);
            { s32 life=func_00382498(75,125);
            func_L01_00465B30((s128 *)(particle+0x10),(s128 *)vars,rgba,rgba_end,size,life,3); }
        }
        goto destroy;
    }
    goto moved;
destroy:
    func_003CD250(particle);
    goto done;
moved:
    particle[8]++;
done:;
}
/* localdecomp:end func_L01_00465CD0 */

/* localdecomp:start func_L01_00465F88 */
/* Does nothing; probably the update of a particle type that needs none. */
void func_L01_00465F88(void) {

}
/* localdecomp:end func_L01_00465F88 */

/* localdecomp:start func_L01_00465F90 */
extern s32 func_0038CB00(u8 *);
extern void func_003CD250(u8 *);

/* Updates a flickering particle: its alpha swings up to 0.22 and back, it grows, sinks 0.02 a
   frame and cycles its spin byte. It is freed when the alpha reaches 0 or its life ends. */
void func_L01_00465F90(u8 *particle)
{
    f32 *vars = (f32 *)(particle + 32);
    f32 value;
    f32 alpha_step;

    value = vars[1] + vars[3] * 0.0156000007f;
    vars[1] = value;
    if (value <= 0.0f || func_0038CB00(particle + 10) != 0) {
        func_003CD250(particle);
    } else {
        value = vars[1];
        if (0.22f <= value) {
            alpha_step = vars[3];
            alpha_step = -alpha_step;
            vars[3] = alpha_step;
            vars[1] = value + alpha_step * 0.0156000007f;
        }
        *(f32 *)(particle + 12) = *(f32 *)(particle + 12) + 9828.0f;
        *(u32 *)(particle + 4) = (*(u32 *)(particle + 4) & 0xFFFFFFu) | ((s32)(vars[1] * 255.0f) << 24);
        vars[2] = vars[2] + 0.0144000009f;
        if (vars[2] > 1.0f)
            vars[2] = vars[2] - 1.0f;
        *(u8 *)(particle + 8) = (u8)(vars[2] * 255.0f);
        *(f32 *)(particle + 24) = *(f32 *)(particle + 24) - 0.02f;
    }
}
/* localdecomp:end func_L01_00465F90 */

/* localdecomp:start func_L01_004660F8 */
#include "vu0.h"
extern u8 *D_L01_002210E4[];
/* Spawns a type-0x13 fire streak at a position moving at a velocity, with its tail two steps
   behind the head and a random brightness. Returns it, or 0 if the pool is full. */
u8 *func_L01_004660F8(vu0_q *position, vu0_q *velocity) {
    extern u8 *func_L01_004618E0(s32);
    extern s32 func_00382468(s32);
    u8 *particle = func_L01_004618E0(19);
    if (particle != 0) {
        u32 rgba = ((func_00382468(6) * 6) + 64) | 0x78404000;
        particle[9] = 0x22;
        particle[3] = 0x48;
        particle[1] = 3;
        *(u32 *)(particle + 4) = rgba;
        *(u32 *)(particle + 12) = rgba;
        particle[2] = *D_L01_002210E4[0];
        *(vu0_q *)(particle + 16) = *position;
        *(vu0_q *)(particle + 48) = *velocity;
        vec_sub_ba(particle + 32, position, particle + 48);
        vec_sub_ab(particle + 32, particle + 32, particle + 48);
        *(f32 *)(particle + 60) = 6.0f;
        *(f32 *)(particle + 28) = 0.09f;
        *(f32 *)(particle + 44) = 0.5f;
    }
    return particle;
}
/* localdecomp:end func_L01_004660F8 */

/* localdecomp:start func_L01_004661F0 */
extern void func_L01_004CAB30(void *, void *);
extern void func_003CD250(u8 *);

/* Updates a type-0x13 fire streak: moves both ends by the velocity and takes the velocity's w
   off the alpha, freeing it once the alpha wraps below zero. */
void func_L01_004661F0(u8 *particle) {
    u8 *head = particle + 0x10;
    u8 *tail = particle + 0x20;
    u8 *velocity = particle + 0x30;
    s32 rgba;

    vec_add_ba(head, head, velocity);
    vec_add_ba(tail, tail, velocity);
    func_L01_004CAB30(head, head);
    func_L01_004CAB30(tail, tail);
    rgba = *(s32 *)(particle + 4) - ((s32)*(f32 *)(velocity + 0xC) << 24);
    *(s32 *)(particle + 4) = rgba;
    *(s32 *)(particle + 0xC) = rgba;
    if (rgba < 0) {
        func_003CD250(particle);
    }
}
/* localdecomp:end func_L01_004661F0 */

/* localdecomp:start func_L01_00466290 */
#include "vu0.h"
/* Updates a flickering particle that can home in on a joint of a moby while circling its path on
   a shrinking radius; it is freed once it passes the joint. Otherwise it flickers like its
   neighbors, shrinking until its alpha or life runs out. */
void func_L01_00466290(u8 *particle)
{
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038D098(f32);
    extern void func_0038D028(void *, void *, void *);
    extern void func_003C2F58(void *, s32, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_L01_00448EC0(void *, void *, void *, s32);
    extern s32 func_0038CB00(u8 *);
    extern void func_003CD250(u8 *);
    vu0_v4 joint_pos, offset, orbit;
    vu0_q matrix[4];
    u8 *vars = particle + 0x20;
    f32 alpha;
    if (*(f32 *)(vars + 0x10) != 0.0f) {
        u8 *basis = *(u8 **)vars;
        u8 *position = particle + 0x10;
        matrix[0] = *(vu0_q *)basis;
        matrix[1] = *(vu0_q *)(basis + 0x10);
        matrix[2] = *(vu0_q *)(basis + 0x20);
        offset.y = func_0038D0B0(*(f32 *)(vars + 0x14)) * *(f32 *)(vars + 0x10);
        offset.z = func_0038D098(*(f32 *)(vars + 0x14)) * *(f32 *)(vars + 0x10);
        offset.x = 0.0f;
        offset.w = 0.0f;
        func_0038D028(&orbit, &offset, matrix);
        vec_sub_ba(position, position, &orbit);
        *(f32 *)(vars + 0x1C) += 0.07201200723648071f;
        func_003C2F58(*(void **)(vars + 0x18), 0, &joint_pos);
        vec_sub_ab(&offset, &joint_pos, position);
        func_0038CF68(&offset, &offset, *(f32 *)(vars + 0x1C));
        vec_add_ba(position, position, &offset);
        *(f32 *)(vars + 0x14) = func_0038DAB8(*(f32 *)(vars + 0x14), 0.6283185482025146f);
        *(f32 *)(vars + 0x10) *= 0.88f;
        offset.y = func_0038D0B0(*(f32 *)(vars + 0x14)) * *(f32 *)(vars + 0x10);
        offset.z = func_0038D098(*(f32 *)(vars + 0x14)) * *(f32 *)(vars + 0x10);
        offset.x = 0.0f;
        offset.w = 0.0f;
        func_0038D028(&orbit, &offset, matrix);
        vec_add_ab(position, position, &orbit);
        if (func_L01_00448EC0(&joint_pos, *(u8 **)(vars + 0x18) + 0xC0, position, 1) > 0.0f) {
            func_003CD250(particle);
            return;
        }
    }
    *(f32 *)(vars + 4) += *(f32 *)(vars + 0xC) * 0.013200000859797f;
    if (*(f32 *)(vars + 4) <= 0.0f || func_0038CB00(particle + 0xA)) {
        func_003CD250(particle);
    } else {
        alpha = *(f32 *)(vars + 4);
        if (alpha >= 1.0f) {
            f32 alpha_step = -*(f32 *)(vars + 0xC);
            *(f32 *)(vars + 0xC) = alpha_step;
            *(f32 *)(vars + 4) = alpha + alpha_step * 0.013200000859797f;
        }
        *(f32 *)(particle + 0xC) += -3528.000244140625f;
        *(u32 *)(particle + 4) = (*(u32 *)(particle + 4) & 0xFFFFFF) | ((s32)(*(f32 *)(vars + 4) * 255.0f) << 24);
        *(f32 *)(vars + 8) += 0.007200000341981649f;
        if (*(f32 *)(vars + 8) > 1.0f) *(f32 *)(vars + 8) -= 1.0f;
        particle[8] = (s32)(*(f32 *)(vars + 8) * 255.0f);
    }
}
/* localdecomp:end func_L01_00466290 */

/* localdecomp:start func_L01_00466588 */
extern u8 *func_L01_004618E0(s32);
typedef int s128_00462FD0 __attribute__((mode(TI)));
typedef struct {
    s128_00462FD0 velocity;
    s32 rgba_start;
    s32 rgba_end;
    s16 life_start;
    s16 sheds;
    f32 size_start;
} Sub_00462FD0;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 f4;
    u8 f8;
    u8 f9;
    s16 fA;
    f32 fC;
    s128_00462FD0 f10;
    Sub_00462FD0 sub;
} Part_00462FD0;
extern u8 *D_L01_002210EC[];
extern u8 func_0013D3E0(void);
/* Spawns a type-0x15 trailing spark at a position with a velocity, start and end colors, life
   and size; a nonzero sheds flag makes it drop smaller sparks. Returns it, or 0 if life is 0 or
   the pool is full. */
Part_00462FD0 *func_L01_00466588(s128_00462FD0 *position, s128_00462FD0 *velocity, s32 rgba, s32 rgba_end, s32 life, s32 sheds, f32 size) {
    Part_00462FD0 *particle;
    Sub_00462FD0 *vars;
    if (life == 0) {
        return 0;
    }
    particle = ((Part_00462FD0 * (*)(s32))func_L01_004618E0)(21);
    if (particle != 0) {
        particle->f10 = *position;
        particle->f4 = rgba;
        particle->f1 = 0;
        particle->fC = size;
        particle->f9 = 164;
        particle->f3 = 72;
        particle->f8 = func_0013D3E0();
        particle->f2 = *D_L01_002210EC[0];
        vars = &particle->sub;
        particle->fA = life;
        vars->life_start = life;
        vars->size_start = size;
        vars->rgba_start = rgba;
        vars->rgba_end = rgba_end;
        vars->sheds = sheds;
        vars->velocity = *velocity;
    }
    return particle;
}
/* localdecomp:end func_L01_00466588 */

/* localdecomp:start func_L01_00466678 */
#include "vu0.h"
extern u32 D_L01_001DFB40;
/* Updates a type-0x15 trailing spark: shrinks it and lerps its color by the life left, then
   moves it under gravity. With shedding on it throws a smaller spark on odd frames, otherwise it
   keeps 0.96 of its velocity. */
void func_L01_00466678(u8 *particle) {
    extern s32 func_0038CB00(u8 *);
    extern void func_003CD250(u8 *);
    extern s32 func_L01_00447470_00466678(s32, s32, f32);
    extern f32 func_003824E0(f32 low, f32 high);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE20(void *, void *, f32);
    extern s32 func_00382498(s32, s32);
    extern Part_00462FD0 *func_L01_00466588(s128_00462FD0 *, s128_00462FD0 *, s32, s32, s32, s32, f32);
    vu0_v4 position_copy;
    vu0_v4 velocity;
    vu0_v4 random;
    u8 *vars = particle + 0x20;
    f32 inverse_life;
    if (func_0038CB00(particle + 0xA)) {
        func_003CD250(particle);
        return;
    }
    inverse_life = 1.0f / *(s16 *)(vars + 0x18);
    *(f32 *)(particle + 0xC) = *(s16 *)(particle + 0xA) * *(f32 *)(vars + 0x1C) * inverse_life;
    *(s32 *)(particle + 4) = func_L01_00447470_00466678(*(s32 *)(vars + 0x14), *(s32 *)(vars + 0x10), *(s16 *)(particle + 0xA) * inverse_life);
    vec_add_ab(particle + 0x10, particle + 0x10, vars);
    *(f32 *)(vars + 8) -= 0.001440000138245523f;
    position_copy = *(vu0_v4 *)(particle + 0x10);
    if (*(s16 *)(vars + 0x1A) && (D_L01_001DFB40 & 1)) {
        f32 speed;
        *(vu0_q *)&random = 0;
        random.x = func_003824E0(-1.0f, 1.0f);
        random.y = func_003824E0(-1.0f, 1.0f);
        random.z = func_003824E0(-1.0f, 1.0f);
        velocity = random;
        speed = func_0038CEA8(vars);
        func_0038CF68(&velocity, &velocity, speed * func_003824E0(0.21f, 0.25f));
        vec_add_ab(&velocity, &velocity, vars);
        func_0038CE20(&velocity, &velocity, func_003824E0(0.75f, 0.95f));
        func_L01_00466588((s128_00462FD0 *)(particle + 0x10), (s128_00462FD0 *)&velocity, *(s32 *)(particle + 4), *(s32 *)(vars + 0x14), (func_00382498(15,20) * 5 + 2) / 6, 0, *(f32 *)(particle + 0xC));
    } else {
        func_0038CE20(vars, vars, 0.96f);
    }
}
/* localdecomp:end func_L01_00466678 */

/* localdecomp:start func_L01_004668A0 */
typedef int Q_004668A0 __attribute__((mode(TI)));
typedef struct { Q_004668A0 velocity; s32 rgba_start, rgba_end; s16 life, pad; f32 size_step; } Vars_004668A0;
extern u8 *D_L01_002210F0[];
/* Spawns a type-0x16 puff at a position with a velocity, start and end colors and a life; it
   starts at a fifth of the given size and grows to it over its life. */
void func_L01_004668A0(Q_004668A0 *position, Q_004668A0 *velocity, s32 rgba, s32 rgba_end, s32 life, f32 size) {
    extern u8 *func_L01_004618E0(s32);
    extern u8 func_0013D3E0(void);
    u8 *particle = func_L01_004618E0(0x16);
    Vars_004668A0 *vars;
    if (particle != 0) {
        *(s32 *)(particle + 4) = rgba;
        particle[1] = 0;
        particle[9] = 0x74;
        particle[3] = 0x44;
        *(f32 *)(particle + 0xC) = size * 0.2f;
        particle[8] = func_0013D3E0();
        particle[2] = *D_L01_002210F0[0];
        vars = (Vars_004668A0 *)(particle + 0x20);
        *(s16 *)(particle + 0xA) = life;
        vars->life = life;
        vars->size_step = (size - *(f32 *)(particle + 0xC)) / life;
        vars->rgba_start = rgba;
        vars->rgba_end = rgba_end;
        *(Q_004668A0 *)(particle + 0x20) = *velocity;
        *(Q_004668A0 *)(particle + 0x10) = *position;
        ((f32 *)&vars->velocity)[3] = 0.0004960000514984131f;
    }
}
/* localdecomp:end func_L01_004668A0 */

/* localdecomp:start func_L01_004669B0 */
typedef int Quad_4669B0 __attribute__((mode(TI)));
typedef struct {
    u32 rgba;                      /* 0x20: the colour it fades from */
    s32 pad_24;                    /* 0x24 */
    s16 spin_rate;                 /* 0x28: turn a frame, random sign */
    u8 pad_2A[2];
    f32 grow;                      /* 0x2C: size factor a frame */
    Quad_4669B0 drift;             /* 0x30: w is 25.0 */
} Cloud_4669B0;
typedef struct {
    u8 type;                       /* 0x00 */
    s8 flags;                      /* 0x01 */
    u8 texture;                    /* 0x02 */
    u8 render;                     /* 0x03 */
    u32 rgba;                      /* 0x04 */
    u8 spin;                       /* 0x08 */
    u8 render2;                    /* 0x09 */
    s16 life;                      /* 0x0A */
    f32 size;                      /* 0x0C */
    f32 x;                         /* 0x10: the position */
    f32 y;                         /* 0x14 */
    f32 z;                         /* 0x18 */
    f32 fade_start;                /* 0x1C */
    Cloud_4669B0 cloud;            /* 0x20 */
} Smoke_4669B0;

extern u8 *D_L01_002210F4[];
extern u8 *func_L01_004618E0(s32);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32, f32);

/* particle_spawn_smoke: a type 0x17 particle, the dark smoke: it appears at position jittered by up
 * to jitter, grows by a factor from grow_min to grow_max a frame and fades in before it fades out. */
Smoke_4669B0 *func_L01_004669B0(Quad_4669B0 *position, s32 spin_rate, Quad_4669B0 *drift, u32 rgba, s32 fade_start,
                                f32 jitter, f32 grow_min, f32 grow_max, f32 size) {
    Smoke_4669B0 *particle = (Smoke_4669B0 *)func_L01_004618E0(0x17);
    Cloud_4669B0 *cloud;

    if (particle != 0) {
        *(Quad_4669B0 *)&particle->x = *position;
        particle->flags = 0;
        particle->render2 = 0x74;
        particle->render = 0x48;
        particle->rgba = rgba | 0x20000000;
        cloud = &particle->cloud;
        particle->size = size;
        particle->spin = 0;
        particle->texture = *D_L01_002210F4[0];
        particle->x += func_L01_00443A18(0.0f, jitter);
        particle->y += func_L01_00443A18(0.0f, jitter);
        particle->z += func_L01_00443A18(0.0f, jitter);
        particle->fade_start = fade_start;
        particle->life = 8;
        cloud->pad_24 = 0;
        cloud->rgba = rgba;
        if (func_00382468(2) != 0) cloud->spin_rate = spin_rate * 1.2f;
        else cloud->spin_rate = -spin_rate * 1.2f;
        cloud->grow = func_003824E0(grow_min, grow_max);
        cloud->drift = *drift;
        ((f32 *)&cloud->drift)[3] = 25.0f;
    }
    return particle;
}
/* localdecomp:end func_L01_004669B0 */

/* localdecomp:start func_L01_00466B78 */
#include "vu0.h"
/* Updates a type-0x17 smoke particle: moves, spins and grows it and runs its alpha through
   fade-in, fade-out and hold states, freeing it when the last one ends. */
void func_L01_00466B78(u8 *particle) {
 extern void func_L01_004CAB30(void *,void *);
 extern s32 func_0038CB00(u8 *);
 extern void func_003CD250(u8 *);
 u8 *vars=particle+0x20;
 f32 fade;
 s32 elapsed;
 particle[8]+=vars[8];
 vec_add_ab(particle+0x10,particle+0x10,particle+0x30);
 if(*(f32 *)(particle+0x1c)!=0.0f) {
  if(*(f32 *)(particle+0x1c)==2.0f) func_L01_004CAB30(particle+0x10,particle+0x10);
  *(f32 *)(particle+0x1c)=2.0f;
 }
 *(f32 *)(particle+0xc)*=(*(f32 *)(vars+0xc)-1.0f)*1.2f+1.0f;
 if(*(s32 *)(vars+4)==0) {
  if(func_0038CB00(particle+0xa)) {
   *(s32 *)(vars+4)=1;
   *(s16 *)(particle+0xa)=17;
   *(s32 *)(particle+4)=*(s32 *)vars|0x7f000000;
  } else {
   *(s32 *)(particle+4)=(((s32)((8-*(s16 *)(particle+0xa))*12.0f)+32)<<24)|*(s32 *)vars;
  }
 } else if(*(s32 *)(vars+4)==2) {
  if(func_0038CB00(particle+0xa)) {
   func_003CD250(particle);
  } else {
   *(s32 *)(particle+4)=((s32)(vars[10]*((f32)*(s16 *)(particle+0xa)/vars[11])+0.0f)<<24)|(*(s32 *)vars&0xffffff);
  }
 } else if(*(s32 *)(vars+4)==3) {
  func_0038CB00(particle+0xa);
  elapsed=vars[11]-*(s16 *)(particle+0xa);
  fade=(f32)elapsed / *(f32 *)(vars+0x1c);
  if(fade>1.0f) fade=1.0f;
  *(s32 *)(particle+4)=((s32)(vars[10]*fade+0.0f)<<24)|(*(s32 *)vars&0xffffff);
  if(vars[11]-*(s16 *)(particle+0xa)>=(s32)*(f32 *)(vars+0x1c)) {
   vars[11]-=(s32)*(f32 *)(vars+0x1c);
   *(s32 *)(vars+4)=2;
  }
 } else {
  if(func_0038CB00(particle+0xa)) {
   func_003CD250(particle);
  } else {
   *(s32 *)(particle+4)=((s32)(*(s16 *)(particle+0xa)*7.470588207244873f)<<24)|*(s32 *)vars;
  }
 }
}
/* localdecomp:end func_L01_00466B78 */

LINKER_REMNANT("asm/levels", func_L01_00466E38);

/* localdecomp:start func_L01_00466E40 */
typedef int Q_00466E40 __attribute__((mode(TI)));
/* Updates a particle that follows another: copies the parent's position and spin, derives its
   size from the parent's and its alpha from the parent's alpha plus a ramping bias. It is freed
   when the parent is gone. */
void func_L01_00466E40(u8 *particle) {
    extern void func_003CD250(u8 *);
    u8 *parent;
    f32 *vars;
    if (particle != 0) {
        parent = *(u8 **)(particle + 0x20);
        vars = (f32 *)(particle + 0x20);
        if (parent == 0 || (parent[1] & 0x80)) {
            func_003CD250(particle);
        } else {
            *(Q_00466E40 *)(particle + 0x10) = *(Q_00466E40 *)(parent + 0x10);
            particle[8] = parent[8];
            *(f32 *)(particle + 0xC) = *(f32 *)(parent + 0xC) * vars[1] + vars[2];
            vars[3] += vars[5];
            if (vars[3] < 0.0f) {
                vars[3] = 0.0f;
            } else {
                if (vars[3] > 1.0f) vars[3] = 1.0f;
                *(u32 *)(particle + 4) = (*(u32 *)(particle + 4) & 0xFFFFFF) |
                    ((s32)(((*(u8 **)(particle + 0x20))[7] * (vars[4] * 0.00390625f) + vars[3]) * 256.0f) << 24);
            }
        }
    }
}
/* localdecomp:end func_L01_00466E40 */

/* localdecomp:start func_L01_00466F50 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_466F50;
typedef struct {
    Vec_466F50 velocity;           /* 0x20: w is the gravity (0: 22.7 u/s^2) */
    f32 red_fade;                  /* 0x30: 1 white to yellow to red, -1 to green */
    f32 green_fade;                /* 0x34 */
    f32 blue_fade;                 /* 0x38 */
    f32 alpha;                     /* 0x3C */
} Spark_466F50;
typedef struct {
    u8 type;                       /* 0x00 */
    s8 flags;                      /* 0x01 */
    u8 texture;                    /* 0x02 */
    u8 render;                     /* 0x03 */
    u32 rgba;                      /* 0x04 */
    u8 spin;                       /* 0x08 */
    u8 render2;                    /* 0x09 */
    s16 life;                      /* 0x0A */
    f32 size;                      /* 0x0C: world units x 210000 */
    Vec_466F50 position;           /* 0x10 */
    Spark_466F50 spark;            /* 0x20 */
} Particle_466F50;

extern u8 *D_L01_002210FC[];
extern u8 *func_L01_004618E0(s32);
extern u32 func_L01_00448CC0(f32 r, f32 g, f32 b, f32 a);
extern f32 func_003824E0(f32 low, f32 high);

/* particle_spawn_spark: a type 0x19 particle, a drop or spark at position moving at velocity
 * that falls by gravity, shrinks and stops where it meets the world: white at alpha 0.6 going
 * to red, or to green if green is set; a negative size is a random 5000-30000. */
void func_L01_00466F50(Vec_466F50 *position, Vec_466F50 *velocity, s32 green, f32 size, f32 gravity) {
    Particle_466F50 *particle = (Particle_466F50 *)func_L01_004618E0(0x19);

    if (particle != 0) {
        Spark_466F50 *spark;

        particle->position = *position;
        spark = &particle->spark;
        if (!green) {
            particle->rgba = func_L01_00448CC0(1.0f, 1.0f, 1.0f, 0.6f);
            spark->red_fade = 1.0f;
            spark->green_fade = 1.0f;
            spark->blue_fade = 1.0f;
        } else {
            particle->rgba = func_L01_00448CC0(1.0f, 1.0f, 1.0f, 0.6f);
            spark->red_fade = -1.0f;
            spark->green_fade = -1.0f;
            spark->blue_fade = -1.0f;
        }
        particle->render2 = 0x44;
        particle->render = 0x48;
        particle->flags = 0;
        if (size < 0.0f) particle->size = func_003824E0(5000.0f, 30000.0f);
        else particle->size = size;
        particle->spin = 0;
        particle->texture = *D_L01_002210FC[0];
        spark->alpha = 0.6f;
        particle->life = 0x43;
        spark->velocity = *velocity;
        spark->velocity.w = gravity;
    }
}
/* localdecomp:end func_L01_00466F50 */

/* localdecomp:start func_L01_004670C8 */
#include "vu0.h"
extern u8 *D_001A71A0[];
extern u8 D_L01_001EAA20[];
extern s32 D_L01_001D673C;
__asm__(".extern D_L01_001D673C, 16");
/* Updates a type-0x19 drop or spark: moves it under gravity, shrinks it and fades its color
   toward red, or toward green when the color rates are negative. Where it meets the world it
   stops and doubles in size. */
void func_L01_004670C8(u8 *particle) {
    extern void func_L01_004CAB30(void *, void *);
    extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
    extern void func_003C5180(void *, void *, s32);
    extern void func_0038CE20(void *, void *, f32);
    extern s32 func_0038CB00(u8 *);
    extern void func_003CD250(u8 *);
    extern u32 func_L01_00448CC0(f32, f32, f32, f32);
    vu0_v4 next_position, normal;
    Spark_466F50 *spark;
    f32 r, g, b;
    s32 to_green;
    if (particle == 0) return;
    spark = (Spark_466F50 *)(particle + 0x20);
    r = spark->red_fade; g = spark->green_fade; b = spark->blue_fade;
    to_green = 0;
    if (r < 0.0f || g < 0.0f || b < 0.0f) {
        r = -r; to_green = 1; g = -g; b = -b;
    }
    func_L01_004CAB30(particle + 0x10, particle + 0x10);
    *(f32 *)(particle + 0x18) -= spark->velocity.w;
    spark->alpha += 0.0f;
    *(f32 *)(particle + 0xC) += -120.00000762939453f;
    vec_add_ab(&next_position, particle + 0x10, &spark->velocity);
    if (spark->velocity.x != 0.0f || spark->velocity.y != 0.0f || spark->velocity.z != 0.0f) {
        if (func_003D3CB0(particle + 0x10, &next_position, 6, D_001A71A0[0], 0)) {
            *(vu0_q *)(particle + 0x10) = *(vu0_q *)D_L01_001EAA20;
            qzero(&spark->velocity);
            *(f32 *)(particle + 0xC) = *(f32 *)(particle + 0xC) + *(f32 *)(particle + 0xC);
        } else {
            *(Vec_466F50 *)(particle + 0x10) = *(Vec_466F50 *)&next_position;
            if (D_L01_001D673C) {
                func_003C5180(particle + 0x10, &normal, 0);
                if (spark->velocity.w != 0.0f) {
                    func_0038CE20(&normal, &normal, -spark->velocity.w);
                    vec_add_ab(&spark->velocity, &spark->velocity, &normal);
                } else {
                    func_0038CE20(&normal, &normal, 0.00907200016f);
                    vec_add_ab(&spark->velocity, &spark->velocity, &normal);
                }
            } else {
                if (spark->velocity.w != 0.0f) spark->velocity.z = spark->velocity.z + spark->velocity.w;
                else spark->velocity.z = spark->velocity.z + -0.00907200016f;
            }
        }
    }
    if (spark->alpha <= 0.0f || func_0038CB00(particle + 0xA) || *(f32 *)(particle + 0xC) < 0.0f || next_position.x < 0.01f || next_position.y < 0.01f || next_position.z < 0.01f) {
        func_003CD250(particle);
        return;
    }
    if (!to_green) {
        r += -0.012f;
        if (r < 0.0f) r = 0.0f;
        g += -0.0360120013f;
        if (g < 0.0f) g = 0.0f;
    } else {
        g += -0.012f;
        if (g < 0.0f) g = 0.0f;
        r += -0.0360120013f;
        if (r < 0.0f) r = 0.0f;
    }
    b += -0.0600000024f;
    if (b < 0.0f) b = 0.0f;
    spark->alpha += 0.0f;
    if (spark->alpha < 0.0f) spark->alpha = 0.0f;
    *(u32 *)(particle + 4) = func_L01_00448CC0(r, g, b, spark->alpha);
    if (to_green > 0) {
        spark->red_fade = -r; spark->green_fade = -g; spark->blue_fade = -b;
    } else {
        spark->red_fade = r; spark->green_fade = g; spark->blue_fade = b;
    }
    particle[8]--;
}
/* localdecomp:end func_L01_004670C8 */

LINKER_REMNANT("asm/levels", func_L01_004674D0);

/* localdecomp:start func_L01_004674D8 */
#include "vu0.h"
extern vu0_v4 D_L01_001E29C0;
/* Updates a particle held on a moby, at its position or just camera-side of one of its joints,
   with a random spin each frame and a fade over the last fifth of its life. It is freed when its
   time runs out or the moby is gone. */
void func_L01_004674D8(u8 *particle) {
    extern s32 func_0038CB00(u8 *);
    extern void func_003CD250(u8 *);
    extern s32 func_00382498(s32, s32);
    extern void func_003C2F58(void *, s32, void *);
    extern void func_0038CF68(void *, void *, f32);
    u8 *vars;
    vu0_v4 joint_pos, toward_camera;
    if (particle) {
        vars = particle+0x20;
        if (func_0038CB00(particle+0x24) || !*(u8 **)(particle+0x20) || *(s8 *)(*(u8 **)(particle+0x20)+0x20)<0) {
            func_003CD250(particle);
            return;
        }
        if (*(s16 *)(vars+4) < *(s32 *)(vars+8)/5) {
            *(u32 *)(particle+4) = (*(u32 *)(particle+4)&0xFFFFFF) + ((*(s32 *)(vars+12) * *(s16 *)(vars+4) / (*(s32 *)(vars+8)/3)) << 24);
        }
        particle[8] = func_00382498(0,255);
        if (*(s16 *)(vars+6) == -1) {
            *(vu0_q *)(particle+0x10) = *(vu0_q *)(*(u8 **)(particle+0x20)+0x10);
        } else {
            func_003C2F58(*(u8 **)(particle+0x20),*(s16 *)(vars+6),&joint_pos);
            vec_sub_ba(&toward_camera,&D_L01_001E29C0,&joint_pos);
            func_0038CF68(&toward_camera,&toward_camera,0.4f);
            vec_add_ab(particle+0x10,&joint_pos,&toward_camera);
        }
    }
}
/* localdecomp:end func_L01_004674D8 */

/* localdecomp:start func_L01_00467608 */
extern s32 func_0038CAD0(void *);
extern void func_003CD250(u8 *);

/* Moves a particle by its velocity and sets its alpha in proportion to the frames left, freeing
   it when the frame timer runs out. */
void func_L01_00467608(u8 *particle) {
    u8 *vars = particle + 0x20;
    s32 alpha;
    vec_add_ab(particle + 0x10, particle + 0x10, vars);
    alpha = *(s32 *)(vars + 0x18) * *(s32 *)(vars + 0x10) / *(s32 *)(vars + 0x14);
    *(u32 *)(particle + 4) = (*(u32 *)(particle + 4) & 0xFFFFFF) + (alpha << 24);
    if (func_0038CAD0(particle + 0x30) != 0) {
        func_003CD250(particle);
    }
}
/* localdecomp:end func_L01_00467608 */

/* localdecomp:start func_L01_00467688 */
#include "vu0.h"
extern u8 *D_L01_00221108[];
/* Spawns a type-0x1C particle near a position with a small random offset and a random warm tint.
   With an orientation it is thrown along that frame's x axis at speed spread, otherwise in a
   random horizontal direction. */
void func_L01_00467688(void *position, void *orientation, f32 spread) {
    extern u8 *func_L01_004618E0(s32);
    extern f32 func_003824E0(f32, f32);
    extern u8 func_0013D3E0(void);
    extern void func_0038D570(void *, void *);
    extern void func_0038D028(void *, void *, void *);
    extern void func_0038D000(void *, void *, void *);
    vu0_v4 rotated, offset, velocity;
    vu0_v4 matrix[4];
    u8 *particle = func_L01_004618E0(0x1C);
    u8 *vars;
    s32 r, g, b;
    if (particle) {
        f32 min_jitter = -0.03f;
        vars = particle + 0x20;
        offset.x = func_003824E0(min_jitter, 0.03f);
        offset.y = func_003824E0(min_jitter, 0.03f);
        offset.z = 0;
        if (orientation) {
            func_0038D570(matrix, orientation);
            func_0038D028(&rotated, &offset, matrix);
            vec_add_ba(particle + 0x10, &rotated, position);
        } else {
            vec_add_ba(particle + 0x10, &offset, position);
        }
        *(f32 *)(particle + 0x18) -= 0.05f;
        /* The divisor sign does not change the remainder. */
        r = (s32)func_0013D3E0() % -96;
        if (!r) r = 1;
        g = ((s32)func_0013D3E0() % r) % 64;
        if (!g) g = 1;
        b = ((s32)func_0013D3E0() % g) % 48;
        *(s32 *)(particle + 4) = (r + 143) | ((g + 143) << 8) | ((b + 111) << 16);
        particle[9] = 0x44;
        particle[3] = 0x48;
        particle[1] = 0;
        particle[8] = 0;
        particle[2] = *D_L01_00221108[0];
        *(f32 *)(vars + 4) = func_003824E0(0.0f, 0.0223456006f) + 0.00001f;
        *(f32 *)(particle + 0xC) = func_003824E0(10080.0f, 19950.0f);
        *(f32 *)(vars + 8) = 0;
        *(s16 *)(particle + 0xA) = 210;
        *(f32 *)(vars + 0xC) = 1.0f;
        qzero(&velocity);
        if (orientation) {
            velocity.x = spread;
            velocity.z = -0.0025f;
            func_0038D000(vars + 0x10, &velocity, orientation);
        } else {
            *(f32 *)(vars + 0x10) = func_003824E0(-spread, spread);
            *(f32 *)(vars + 0x14) = func_003824E0(-spread, spread);
            *(f32 *)(vars + 0x18) = -0.0025f;
        }
    }
}
/* localdecomp:end func_L01_00467688 */

/* localdecomp:start func_L01_00467910 */
#include "vu0.h"
/* Updates a type-0x1C particle: moves it and swings its alpha up to 0.12 and back, growing it
   and cycling its spin byte. It is freed when the alpha drops to 0.0244 or its life ends. */
void func_L01_00467910(u8 *particle) {
    extern s32 func_0038CB00(u8 *);
    extern void func_003CD250(u8 *);
    f32 *vars = (f32 *)(particle + 0x20);
    if (vars[3] > 0.0f) {
        vars[1] += vars[3] * 0.008400000631809235f;
    } else if (vars[1] > 0.03f) {
        vars[1] += vars[3] * 0.008400000631809235f;
    } else {
        vars[1] += vars[3] * 0.008400000631809235f * 0.2f;
        *(f32 *)(particle + 0xC) += 6552.00048828125f;
    }
    if (vars[1] <= 0.024399999529123306f || func_0038CB00(particle + 0xA)) {
        func_003CD250(particle);
    } else {
        if (vars[1] >= 0.12f) {
            vars[3] = -vars[3];
            vars[1] += vars[3] * 0.008400000631809235f;
        }
        *(f32 *)(particle + 0xC) += 6552.00048828125f;
        *(u32 *)(particle + 4) = (*(u32 *)(particle + 4) & 0xFFFFFFu) | ((s32)(vars[1] * 255.0f) << 24);
        vars[2] += 0.002400000113993883f;
        if (vars[2] > 1.0f) vars[2] -= 1.0f;
        particle[8] = (s32)(vars[2] * 255.0f);
        vec_add_ba(particle + 0x10, particle + 0x10, vars + 4);
    }
}
/* localdecomp:end func_L01_00467910 */

/* localdecomp:start func_L01_00467B20 */
typedef struct {
    u8 *moby;
    f32 alpha;
    f32 spin_phase;
    s16 frame;
    s16 joint;
    f32 alpha_step;
    f32 camera_pull;
} Sub_00467B20;
typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 pad3;
    s32 rgba;
    u8 spin;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_v4 pos;
    Sub_00467B20 sub;
} T_00467B20;

extern u8 *D_L01_0022110C[];
extern vu0_v4 D_L01_001E29C0;
extern s32 func_0038CB00(u8 *);
extern void func_003CD250(u8 *);
extern void func_003C2F58(void *, s32, void *);

/* Updates a glow attached to a moby's joint: eases its size to 159600, animates a 16-frame
   texture, swings its alpha and pulls it from the joint toward the camera. It is freed when the
   moby is gone, its timer ends or the alpha runs out. */
void func_L01_00467B20(T_00467B20 *particle) {
    extern void func_0038CF68(void *, void *, f32);
    Sub_00467B20 *vars;
    vu0_v4 joint_pos;
    vu0_v4 toward_camera;

    if (particle == 0) {
        return;
    }
    vars = &particle->sub;
    if (func_0038CB00((u8 *)&particle->life) != 0 || particle->sub.moby == 0 || (s8)particle->sub.moby[0x20] < 0) {
        func_003CD250((u8 *)particle);
        return;
    }
    vars->frame = (vars->frame + 1) & 0xF;
    if (particle->size < 159600.0f) {
        particle->size += 4788.0f;
        if (159600.0f < particle->size) {
            particle->size = 159600.0f;
        }
    } else if (159600.0f < particle->size) {
        particle->size -= 19152.0f;
        if (particle->size < 159600.0f) {
            particle->size = 159600.0f;
        }
    }
    vars->spin_phase += 0.0012f;
    particle->spin = (s32)(vars->spin_phase * 255.0f);
    particle->texture = D_L01_0022110C[0][vars->frame];
    if (particle->size <= 159600.0f || vars->alpha_step > 0.0f) {
        vars->alpha += vars->alpha_step;
    }
    if (particle->size <= 159600.0f) {
        if (0.3f < vars->alpha) {
            vars->alpha_step = -vars->alpha_step;
            vars->alpha += vars->alpha_step;
        } else if (vars->alpha < 0.0f) {
            func_003CD250((u8 *)particle);
            return;
        }
    } else {
        if (0.15f < vars->alpha) {
            vars->alpha_step = -vars->alpha_step;
            vars->alpha += vars->alpha_step;
        } else if (vars->alpha < 0.0f) {
            func_003CD250((u8 *)particle);
            return;
        }
    }
    particle->rgba = (particle->rgba & 0xFFFFFF) + ((s32)(vars->alpha * 256.0f) << 24);
    vars->camera_pull += (1.0f - vars->camera_pull) * 0.21000001f;
    if (vars->joint == -1) {
        return;
    }
    func_003C2F58(vars->moby, vars->joint, &joint_pos);
    vec_sub_ba(&toward_camera, &D_L01_001E29C0, &joint_pos);
    func_0038CF68(&toward_camera, &toward_camera, vars->camera_pull);
    vec_add_ab(&particle->pos, &joint_pos, &toward_camera);
}
/* localdecomp:end func_L01_00467B20 */

LINKER_REMNANT("asm/levels", func_L01_00467DC0);

/* localdecomp:start func_L01_00467DC8 */
#include "vu0.h"
typedef struct {
    vu0_v4 velocity;
    u8 *anchor, *next;
    s16 a18, a1A, collision, flags;
} Chain_00467DC8;
extern vu0_v4 D_L01_001E29C0;
extern vu0_v4 D_L01_001EAA30, D_L01_001EAA40;
/* Updates one link of a particle chain: applies the pull of the links behind it, gravity and
   world collision, holds it within reach of the link it hangs from and turns its sprite to face
   that link on screen. A flagged link fades out and is freed once nothing follows it. */
void func_L01_00467DC8(u8 *particle) {
    extern void func_0038CF68(void *,void *,f32);
    extern void func_0038CE20(void *,void *,f32);
    extern f32 func_0038CEA8(void *);
    extern s32 func_L01_003FB640(void *,s32,s32,f32);
    extern void func_L01_0040E790(void *,void *,void *);
    extern void func_003CD250(u8 *);
    extern void func_0038D028(void *,void *,void *);
    extern f32 func_0038D160(f32,f32);
    vu0_v4 position, delta, pull;
    Chain_00467DC8 *vars = (Chain_00467DC8 *)(particle + 0x20);
    Chain_00467DC8 *link_vars;
    u8 *link;
    f32 distance, damping, gain, angle;
    s32 alpha;
    if (vars->flags != 255) {
        if (((*(u8 *)&vars->flags ^ 1) & 1)) {
            link_vars = 0;
            link = vars->next;
            qzero(&pull);
            distance = 2.0f;
            damping = 0.15f;
            if (link) link_vars = (Chain_00467DC8 *)(link + 0x20);
            if (!vars->collision) {
                while (link && !(*(unsigned long *)((u8 *)link_vars + 0x18) & 0x1FFFF00000000UL)) {
                    vec_sub_ab(&position,link + 0x10,particle + 0x10);
                    func_0038CF68(&position,&position,0.2f / (distance * distance));
                    distance += 1.0f;
                    damping *= 0.9990000128746033f;
                    vec_add_ab(&pull,&pull,&position);
                    link = link_vars->next;
                    if (link) link_vars = (Chain_00467DC8 *)(link + 0x20);
                }
            }
            damping = (0.15f - damping) + 1.0700000524520874f;
            if (!link_vars || !link_vars->collision) vec_add_ab(vars,vars,&pull);
            else func_0038CE20(vars,vars,0.5f);
            if (vars->next) func_0038CE20(vars,vars,damping);
            else func_0038CE20(vars,vars,0.9700000286102295f);
            vars->velocity.z -= 0.028800001367926598f;
            vec_add_ab(&position,particle + 0x10,vars);
        } else {
            *(vu0_q *)&position = *(vu0_q *)(particle + 0x10);
        }
        if (vars->anchor) {
            vec_sub_ba(&pull,&position,vars->anchor + 0x10);
            if (fabs_asm(func_0038CEA8(&pull) - 0.15f) > 0.1f) {
                func_0038CF68(&pull,&pull,0.15f);
                vec_add_ab(&position,&pull,vars->anchor + 0x10);
            }
            if (func_L01_003FB640(&position,0,0,0.15f)) {
                if (!vars->collision) *(vu0_q *)&position = *(vu0_q *)&D_L01_001EAA30;
                else *(vu0_q *)&position = *(vu0_q *)(particle + 0x10);
                vars->collision = 1;
            } else vars->collision = 0;
            if (vars->collision) {
                func_L01_0040E790(vars,vars,&D_L01_001EAA40);
                func_0038CE20(vars,vars,0.95f);
            } else {
                vec_sub_ba(&delta,&position,particle + 0x10);
                vec_add_ab(vars,vars,&delta);
                func_0038CE20(vars,vars,0.5f);
            }
            vec_sub_ba(&delta,&position,particle + 0x10);
            vec_add_ab(vars,vars,&delta);
            func_0038CE20(vars,vars,0.5f);
        }
        *(vu0_q *)(particle + 0x10) = *(vu0_q *)&position;
        if (vars->flags & 2) {
            alpha = (*(u32 *)(particle + 4) >> 24) - 2;
            if (alpha > 0) *(u32 *)(particle + 4) = (*(u32 *)(particle + 4) & 0xFFFFFF) | (alpha << 24);
            else if (!vars->next) {
                if (vars->anchor) *(s32 *)(vars->anchor + 0x34) = 0;
                func_003CD250(particle);
                return;
            }
        }
    }
    if (vars->anchor) {
        vec_sub_ab(&position,vars->anchor + 0x10,&D_L01_001E29C0);
        func_0038D028(&position,&position,(u8 *)&D_L01_001E29C0 - 0x80);
        func_0038CE20(&position,&position,1.0f / position.w);
        vec_sub_ba(&delta,particle + 0x10,&D_L01_001E29C0);
        func_0038D028(&delta,&delta,(u8 *)&D_L01_001E29C0 - 0x80);
        func_0038CE20(&delta,&delta,1.0f / delta.w);
        vec_sub_ab(&position,&position,&delta);
        angle = func_0038D160(position.x,position.y);
        particle[8] = (s32)(angle * 128.0f / 3.1415927410125732f) - 32;
    }
}
/* localdecomp:end func_L01_00467DC8 */

LINKER_REMNANT("asm/levels", func_L01_004682B0);

/* localdecomp:start func_L01_004682B8 */
#include "vu0.h"
__asm__(".extern D_L01_001D7F14, 4");
__asm__(".extern D_L01_001D7F18, 4");
extern f32 D_L01_001D7F14 __attribute__((section(".sdata")));
extern f32 D_L01_001D7F18 __attribute__((section(".sdata")));
/* Updates a streak being drawn into a moby: pulls both of its ends toward the moby's position
   and frees it when the ends meet, the head arrives, its life ends or the moby is gone. */
void func_L01_004682B8(u8 *particle) {
    extern s32 func_0038CB00(u8 *);
    extern void func_003CD250(u8 *);
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_0038CF00(void *, void *);
    vu0_v4 scaled[2], offset;
    u8 *head, *tail;
    if (!*(u8 **)(particle+0x30) || (*(u8 **)(particle+0x30))[0x20] == 254 || (*(u8 **)(particle+0x30))[0x20] == 253 || func_0038CB00(particle+0xA)) {
        func_003CD250(particle);
        return;
    }
    vec_sub_ba(&offset, *(u8 **)(particle+0x30)+0x10, particle+0x10);
    head=particle+0x10;
    tail=particle+0x20;
    scaled[0]=scaled[1]=offset;
    func_0038CE20(scaled,scaled,(D_L01_001D7F14-1.0f)*1.2f+1.0f);
    vec_add_ab(&offset,scaled,*(u8 **)(particle+0x30)+0x10);
    *(vu0_v4 *)(particle+0x10)=scaled[1]=offset;
    vec_sub_ba(&offset,*(u8 **)(particle+0x30)+0x10,particle+0x20);
    scaled[0]=scaled[1]=offset;
    func_0038CE20(scaled,scaled,(D_L01_001D7F18-1.0f)*1.2f+1.0f);
    vec_add_ab(&offset,scaled,*(u8 **)(particle+0x30)+0x10);
    *(vu0_v4 *)(particle+0x20)=scaled[1]=offset;
    if (func_0038CF00(head,tail)<0.1f || func_0038CF00(head,*(u8 **)(particle+0x30)+0x10)<1.0f) func_003CD250(particle);
}
/* localdecomp:end func_L01_004682B8 */

LINKER_REMNANT("asm/levels", func_L01_00468460);

/* localdecomp:start func_L01_00468468 */
typedef int Q_00468468 __attribute__((mode(TI)));

/* Updates a particle that stays on a moby: swings its alpha, fades its color channels, cycles
   its spin byte and sizes it from the moby's scale. It is freed when the moby is gone or the
   alpha runs out. */
void func_L01_00468468(void *particle) {
    extern void func_003CD250(u8 *);
    extern u32 func_L01_00448CC0(f32 r, f32 g, f32 b, f32 a);
    f32 flipped_step;
    f32 red;
    f32 green;
    f32 blue;
    f32 spin_phase;
    f32 alpha;
    f32 alpha_step;
    void *vars;
    void *moby;

    if (particle != 0) {
        moby = (*(void **)((u8 *)(particle) + (0x20)));
        vars = particle + 0x20;
        if ((moby == 0) || (((*(u8 *)((u8 *)(moby) + (0x20))) & 0xF0) == 0xF0) || ((*(Q_00468468 *)((u8 *)(particle) + (0x10))) = (Q_00468468) (*(Q_00468468 *)((u8 *)(moby) + (0x10))), alpha_step = (*(f32 *)((u8 *)(vars) + (8))), alpha = (*(f32 *)((u8 *)(vars) + (4))) + alpha_step, (*(f32 *)((u8 *)(vars) + (4))) = alpha, (alpha < 0.0f))) {
            func_003CD250(particle);
            return;
        }
        if (alpha > 0.6f) {
            flipped_step = -alpha_step;
            (*(f32 *)((u8 *)(vars) + (8))) = flipped_step;
            (*(f32 *)((u8 *)(vars) + (4))) = (f32) (alpha + flipped_step);
        }
        red = (*(f32 *)((u8 *)(vars) + (0x10))) + -0.02088f;
        (*(f32 *)((u8 *)(vars) + (0x10))) = red;
        if (red < 0.0f) {
            (*(f32 *)((u8 *)(vars) + (0x10))) = 0.0f;
        }
        green = (*(f32 *)((u8 *)(vars) + (0x14))) + -0.017352002f;
        (*(f32 *)((u8 *)(vars) + (0x14))) = green;
        if (green < 0.0f) {
            (*(f32 *)((u8 *)(vars) + (0x14))) = 0.0f;
        }
        blue = (*(f32 *)((u8 *)(vars) + (0x18))) + -0.0018000001f;
        (*(f32 *)((u8 *)(vars) + (0x18))) = blue;
        if (blue < 0.0f) {
            (*(f32 *)((u8 *)(vars) + (0x18))) = 0.0f;
        }
        (*(s32 *)((u8 *)(particle) + (4))) = func_L01_00448CC0((*(f32 *)((u8 *)(vars) + (0x10))), (*(f32 *)((u8 *)(vars) + (0x14))), (*(f32 *)((u8 *)(vars) + (0x18))), (*(f32 *)((u8 *)(vars) + (4))));
        spin_phase = (*(f32 *)((u8 *)(vars) + (0xC))) + 0.00132f;
        (*(f32 *)((u8 *)(vars) + (0xC))) = spin_phase;
        if (spin_phase > 1.0f) {
            (*(f32 *)((u8 *)(vars) + (0xC))) = (f32) (spin_phase - 1.0f);
        }
        (*(s8 *)((u8 *)(particle) + (8))) = (s8) (s32) ((*(f32 *)((u8 *)(vars) + (0xC))) * 255.0f);
        (*(f32 *)((u8 *)(particle) + (0xC))) = (f32) (((*(f32 *)((u8 *)((*(void **)((u8 *)(particle) + (0x20)))) + (0x2C))) * 100000.0f * 30.0f) + 50000.0f);
    }
}
/* localdecomp:end func_L01_00468468 */

/* localdecomp:start func_L01_00468640 */
extern s32 func_0038CB00(u8 *);
extern void func_003CD250(u8 *);
/* Frees the particle when its frame timer runs out. */
void func_L01_00468640(u8 *particle) {
    if (func_0038CB00(particle + 10)) {
        func_003CD250(particle);
    }
}
/* localdecomp:end func_L01_00468640 */

/* localdecomp:start func_L01_00468678 */
#include "structs/hero.h"
typedef int Quad_468678 __attribute__((mode(TI)));
typedef struct {
    u8 type;                       /* 0x00 */
    s8 flags;                      /* 0x01 */
    u8 texture;                    /* 0x02 */
    u8 render;                     /* 0x03 */
    u32 rgba;                      /* 0x04 */
    u8 spin;                       /* 0x08 */
    u8 render2;                    /* 0x09 */
    s16 life;                      /* 0x0A */
    f32 size;                      /* 0x0C */
    Quad_468678 position;          /* 0x10 */
} Bubble_468678;
typedef struct {
    f32 velocity[3];               /* 0x20 */
    f32 wobble_size;               /* 0x2C */
    f32 surface_z;                 /* 0x30: the water height it pops at */
    f32 wobble_phase;              /* 0x34 */
    f32 wobble_speed;              /* 0x38 */
    f32 wobble_amp;                /* 0x3C */
    f32 rise;                      /* 0x40 */
} Rise_468678;

extern u8 *D_L01_00221120[];
extern struct Hero D_001A4BE0;
extern u8 *func_L01_004618E0(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);

/* particle_spawn_bubble: a type 0x22 particle, a bubble rising from position at velocity; surface_z
 * is where it pops (-1 for the hero's water height, or his z + 0.4 in state 0x30). */
Bubble_468678 *func_L01_00468678(Quad_468678 *position, f32 *velocity, u32 rgba, f32 scale, f32 surface_z) {
    Bubble_468678 *particle = (Bubble_468678 *)func_L01_004618E0(0x22);
    Rise_468678 *rise;

    if (particle != 0) {
        particle->rgba = rgba;
        particle->flags = 0;
        rise = (Rise_468678 *)((u8 *)particle + 0x20);
        particle->render2 = 0x44;
        particle->render = 0x44;
        rise->wobble_size = func_003824E0(0.75f, 1.25f) * scale;
        particle->size = 5250.0f;
        particle->spin = func_00382498(-10, 10) - 0x80;
        particle->texture = *D_L01_00221120[0];
        particle->life = func_00382498(0x3A, 0x75);
        if (surface_z == -1.0f) {
            if (D_001A4BE0.state == 0x30) rise->surface_z = D_001A4BE0.pos.z + 0.4f;
            else rise->surface_z = D_001A4BE0.water_height;
        } else {
            rise->surface_z = surface_z;
        }
        rise->wobble_phase = func_00382538();
        rise->wobble_speed = func_003824E0(0.03490659f /* 2 degrees */, 0.13962636f /* 8 degrees */);
        rise->wobble_amp = func_003824E0(0.010000001f, 0.028f);
        rise->velocity[0] = velocity[0];
        rise->velocity[1] = velocity[1];
        rise->velocity[2] = velocity[2];
        particle->position = *position;
    }
    return particle;
}
/* localdecomp:end func_L01_00468678 */

/* localdecomp:start func_L01_00468828 */
#include "vu0.h"
extern f32 D_L01_001E29D8[];
/* Updates a type-0x22 bubble: grows it, damps its sideways speed, raises it and wobbles it
   across the camera's view. Above the water height, or at random just below it, its life is cut
   to 10 frames, and it fades over its last 12. */
void func_L01_00468828(u8 *particle) {
    extern s32 func_0038CB00(u8 *);
    extern void func_003CD250(u8 *);
    extern s32 func_00382468(s32);
    extern f32 func_0038CED8(void *);
    extern void func_0038CFB8(void *, void *, f32);
    extern void func_003C4138(f32 *, f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038D098(f32);
    u8 *vars = particle + 0x20;
    f32 velocity[4] __attribute__((aligned(16)));
    f32 wobble_bearing, wobble_offset;
    s32 alpha;
    if (func_0038CB00(particle + 0xA)) { func_003CD250(particle); return; }
    if (*(f32 *)(particle + 0x18) > *(f32 *)(vars + 0x10)) {
        *(s32 *)(vars + 8) = 0;
        if (*(s16 *)(particle + 0xA) > 10) *(s16 *)(particle + 0xA) = 10;
    }
    if (*(f32 *)(particle + 0x18) + 1.0399999618530273f > *(f32 *)(vars + 0x10)) {
        if (func_00382468(20) == 0 && *(s16 *)(particle + 0xA) > 10) *(s16 *)(particle + 0xA) = 10;
    }
    if (*(s16 *)(particle + 0xA) < 12) {
        alpha = *(u32 *)(particle + 4) >> 24;
        *(u32 *)(particle + 4) = ((alpha * *(s16 *)(particle + 0xA) / 12) << 24) | (*(u32 *)(particle + 4) & 0xFFFFFF);
    }
    *(f32 *)(particle + 0xC) += 1008.0001220703125f;
    if (*(f32 *)(particle + 0xC) > *(f32 *)(vars + 0xC)) *(f32 *)(particle + 0xC) = *(f32 *)(vars + 0xC);
    velocity[0] = *(f32 *)(vars + 0);
    velocity[1] = *(f32 *)(vars + 4);
    velocity[2] = *(f32 *)(vars + 8);
    func_0038CFB8(velocity, velocity, func_0038CED8(velocity) * 0.9640000462532043f);
    vec_add_ba(particle + 0x10, particle + 0x10, velocity);
    func_003C4138(&velocity[2], 0.026000000536441803f, 0.0020000000949949026f);
    *(f32 *)(vars + 4) = velocity[1];
    *(f32 *)(vars + 0) = velocity[0];
    *(f32 *)(vars + 8) = velocity[2];
    *(f32 *)(vars + 0x14) = func_0038DAB8(*(f32 *)(vars + 0x14), *(f32 *)(vars + 0x18));
    wobble_bearing = func_0038DAB8(D_L01_001E29D8[0], 1.5707963705062866f);
    wobble_offset = func_0038D0B0(*(f32 *)(vars + 0x14)) * *(f32 *)(vars + 0x1C);
    velocity[0] = func_0038D098(wobble_bearing) * wobble_offset;
    velocity[1] = func_0038D0B0(wobble_bearing) * wobble_offset;
    velocity[2] = 0.0f;
    vec_add_ab(particle + 0x10, particle + 0x10, velocity);
}
/* localdecomp:end func_L01_00468828 */

/* localdecomp:start func_L01_00468A68 */
typedef int Q_00468A68 __attribute__((mode(TI)));
extern u8 *D_L01_00221124[];

/* Spawns a type-0x23 falling particle at a position with a velocity; mode picks what ends it and
   life is its frame count before it fades. Returns it, or 0 if the pool is full. */
u8 *func_L01_00468A68(Q_00468A68 *position, Q_00468A68 *velocity, s32 mode, s32 life) {
    extern u8 *func_L01_004618E0(s32);
    extern f32 func_003824E0(f32 low, f32 high);
    u8 *particle = func_L01_004618E0(0x23);
    u8 *vars;

    if (particle != 0) {
        vars = particle + 0x20;
        *(Q_00468A68 *)(particle + 0x10) = *position;
        particle[1] = 0;
        *(u32 *)(particle + 4) = 0x80808080;
        particle[9] = 0x12;
        particle[3] = 0x44;
        *(f32 *)(particle + 0xC) = func_003824E0(10500.0f, 16800.0f);
        particle[2] = *D_L01_00221124[0];
        *(Q_00468A68 *)(particle + 0x20) = *velocity;
        *(s32 *)(vars + 0x14) = life;
        *(s32 *)(vars + 0x10) = mode;
        *(f32 *)(vars + 0x18) = *(f32 *)(particle + 0x18);
        if (mode == 2) {
            *(s32 *)(vars + 0x18) = 0;
        }
        *(f32 *)(vars + 0x1C) = func_003824E0(0.0042000003f, 0.0072000003f);
    }
    return particle;
}
/* localdecomp:end func_L01_00468A68 */

/* localdecomp:start func_L01_00468B70 */
extern f32 D_001A4F30[];
extern s32 D_L01_001D7BE4;
extern u8 D_L01_001EAA20[];
typedef struct { u8 pad[0x20]; vu0_v4 pos; } Hit_00468B70;
extern Hit_00468B70 D_L01_001EAA00[];
/* Updates a type-0x23 falling particle: moves it under gravity and, by mode, ends it on the
   world or at the water height with a ripple or splash. When its life runs out or it sinks below
   its floor it fades out. */
void func_L01_00468B70(u8 *particle) {
    extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
    extern s32 func_003D5630(void);
    extern void func_L01_0046A938(void *, f32, s32, f32, s32);
    extern void func_L01_0046D250(void *, s32, f32, f32);
    vu0_q next_position;
    u8 *vars=particle+0x20;
    s32 mode=*(s32 *)(vars+0x10);
    if (mode==0) {
        vec_add_ab(particle+0x10,particle+0x10,particle+0x20);
        goto update;
    } else if (mode==1) {
        vec_add_ab(&next_position,particle+0x10,particle+0x20);
        if (func_003D3CB0(particle+0x10,&next_position,2,0,0)) {
            if (!func_003D5630()) func_L01_0046A938(D_L01_001EAA20,0.2f,D_L01_001D7BE4,5250.0f,-1);
            goto destroy;
        }
        goto moved;
    } else if (mode==3) {
        vec_add_ab(particle+0x10,particle+0x10,particle+0x20);
        if (*(f32 *)(particle+0x18)<D_001A4F30[0]) {
            s32 texture=D_L01_001D7BE4;
            *(f32 *)(particle+0x18)=D_001A4F30[0];
            func_L01_0046A938(particle+0x10,0.2f,texture,5250.0f,-1);
            goto destroy;
        }
        goto update;
    } else {
        vec_add_ab(&next_position,particle+0x10,particle+0x20);
        if (func_003D3CB0(particle+0x10,&next_position,2,0,0)) {
            if (func_003D5630()) {
                Hit_00468B70 *hit=D_L01_001EAA00;
                hit->pos.z+=0.05f;
                func_L01_0046D250(&hit->pos,-1,0.25f,3150.0f);
            }
            goto destroy;
        }
        goto moved;
    }
    goto update;
destroy:
    func_003CD250(particle);
    return;
moved:
    *(vu0_q *)(particle+0x10)=next_position;
update:
    *(f32 *)(vars+8)-=*(f32 *)(vars+0x1C);
    particle[8]+=2;
    if (--*(s32 *)(vars+0x14)<=0 || *(f32 *)(particle+0x18)<*(f32 *)(vars+0x18)) {
        s32 rgba=*(s32 *)(particle+4)+0xF0000000;
        *(s32 *)(particle+4)=rgba;
        if (rgba<0) {
            func_003CD250(particle);
        }
    }
}
/* localdecomp:end func_L01_00468B70 */

/* localdecomp:start func_L01_00468D98 */
extern vu0_v4 D_L01_001E29C0;
/* Updates a pulsing glow placed just camera-side of its anchor: its color follows the sine of a
   phase above a threshold. It is freed when its owner's flag clears, or after its time ends once
   the pulse is low. */
void func_L01_00468D98(u8 *particle) {
    extern f32 func_0038CEA8(f32 *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_0038CB00(u8 *);
    extern void func_003CD250(u8 *);
    extern s32 func_L01_00447470_00468D98(s32, s32, f32);
    vu0_v4 toward_camera;
    u8 *vars = particle + 0x20;
    f32 pulse;
    vec_sub_ab(&toward_camera, &D_L01_001E29C0, particle + 0x30);
    if (func_0038CEA8(&toward_camera.x) > 1.0f) {
        func_0038CF68(&toward_camera.x, &toward_camera.x, 0.25f);
    } else {
        func_0038CE20(&toward_camera.x, &toward_camera.x, 0.25f);
    }
    vec_add_ab(particle + 0x10, vars + 0x10, &toward_camera);
    *(f32 *)(vars + 4) = func_0038DAB8(*(f32 *)(vars + 4), *(f32 *)(vars + 0x1C));
    pulse = func_0038D0B0(*(f32 *)(vars + 4));
    if (func_0038CB00(particle + 0xA)) {
        if (pulse < *(f32 *)(vars + 8) || pulse < -0.9f) goto kill;
    }
    if (**(s32 **)vars == 0) {
kill:
        **(s32 **)vars = 0;
        func_003CD250(particle);
        return;
    }
    if (*(f32 *)(vars + 8) < pulse) {
        *(s32 *)(particle + 4) = func_L01_00447470_00468D98(0, *(s32 *)(vars + 0xC),
            (pulse - *(f32 *)(vars + 8)) / (1.0f - *(f32 *)(vars + 8)));
    } else {
        *(s32 *)(particle + 4) = 0;
    }
}
/* localdecomp:end func_L01_00468D98 */

LINKER_REMNANT("asm/levels", func_L01_00468F00);

/* localdecomp:start func_L01_00468F08 */
#include "vu0.h"
extern vu0_v4 D_L01_001E29C0;
/* Updates a glow placed just camera-side of its anchor, fading its color up and then back down
   around the middle of its life, and frees it when the timer ends. */
void func_L01_00468F08(u8 *particle) {
    extern s32 func_0038CB00(u8 *);
    extern void func_003CD250(u8 *);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE20(void *, void *, f32);
    extern s32 func_L01_00447470_00468F08(s32, s32, f32);
    extern s32 abs(s32);
    vu0_v4 toward_camera;
    u8 *vars = particle + 0x20;
    s32 half_life;
    if (func_0038CB00(particle + 0xA)) {
        func_003CD250(particle);
        return;
    }
    vec_sub_ba(&toward_camera, &D_L01_001E29C0, vars);
    if (func_0038CEA8(&toward_camera) > 5.0f) {
        func_0038CF68(&toward_camera, &toward_camera, 1.25f);
    } else {
        func_0038CE20(&toward_camera, &toward_camera, 0.25f);
    }
    vec_add_ab(particle + 0x10, vars, &toward_camera);
    half_life = *(s32 *)(vars + 0x14);
    *(s32 *)(particle + 4) = func_L01_00447470_00468F08(0, *(s32 *)(vars + 0x10), (f32)(half_life - abs(*(s16 *)(particle + 0xA) - half_life)) / (f32)half_life);
}
/* localdecomp:end func_L01_00468F08 */

LINKER_REMNANT("asm/levels", func_L01_00469010);

/* localdecomp:start func_L01_00469018 */
#include "vu0.h"
/* Updates a fading puff: grows and spins it, takes 0.012 off its alpha each frame and moves it
   with velocity damped to 0.976. It is freed when its life or alpha runs out. */
void func_L01_00469018(u8 *particle) {
    extern s32 func_0038CB00(u8 *);
    extern void func_003CD250(u8 *);
    extern void func_0038CE20(void *, void *, f32);
    u8 *vars = particle + 0x20;
    if (func_0038CB00(particle + 0xA)) goto destroy;
    *(f32 *)(particle + 0xC) += *(f32 *)(vars + 0x10);
    particle[8]++;
    *(f32 *)(vars + 0x14) -= 0.012f;
    *(f32 *)(vars + 0x14) = *(f32 *)(vars + 0x14) < 0.0f ? 0.0f : *(f32 *)(vars + 0x14);
    *(u32 *)(particle + 4) &= 0xFFFFFF;
    *(u32 *)(particle + 4) |= (s32)(*(f32 *)(vars + 0x14) * 255.0f) << 24;
    if (*(f32 *)(vars + 0x14) <= 0.0f) {
destroy:
        func_003CD250(particle);
    } else {
        vec_add_ab(particle + 0x10, particle + 0x10, particle + 0x20);
        func_0038CE20(vars, vars, 0.976f);
    }
}
/* localdecomp:end func_L01_00469018 */

LINKER_REMNANT("asm/levels", func_L01_00469128);

/* localdecomp:start func_L01_00469130 */
#include "vu0.h"
__asm__(".extern D_L01_001D7F24, 4");
__asm__(".extern D_L01_001D7F20, 4");
__asm__(".extern D_L01_001D7F2C, 1");
__asm__(".extern D_L01_001D7F28, 4");
extern s32 D_L01_001D7F24 __attribute__((section(".sdata")));
extern f32 D_L01_001D7F20 __attribute__((section(".sdata")));
extern u8 D_L01_001D7F2C __attribute__((section(".sdata")));
extern f32 D_L01_001D7F28 __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E29C0;
extern u8 *D_L01_00221134[];
typedef struct {
    u8 type, flags, texture, render;
    s32 rgba;
    u8 spin, render2;
    s16 life;
    f32 size;
    vu0_v4 position;
} Particle_00469130;
/* Updates a glow held on a moby, just camera-side of it, with color and size from tuning globals
   and a looping animated texture. It is freed when its life is 0. */
void func_L01_00469130(u8 *particle) {
    extern void func_0038CF68(void *, void *, f32);
    vu0_v4 toward_camera;
    Particle_00469130 *sprite = (Particle_00469130 *)particle;
    u8 *vars = particle + 0x20;
    sprite->rgba = D_L01_001D7F24;
    sprite->size = D_L01_001D7F20;
    sprite->spin += D_L01_001D7F2C;
    vec_sub_ba(&toward_camera, *(u8 **)(vars + 4) + 0x10, &D_L01_001E29C0);
    func_0038CF68(&toward_camera, &toward_camera, D_L01_001D7F28);
    vec_add_ba(particle + 0x10, *(u8 **)(vars + 4) + 0x10, &toward_camera);
    sprite->texture = D_L01_00221134[0][*(s32 *)(vars + 8) / 2];
    if (++*(s32 *)(vars + 8) >= 31) *(s32 *)(vars + 8) = 0;
    if (sprite->life == 0) func_003CD250(particle);
}
/* localdecomp:end func_L01_00469130 */

/* localdecomp:start func_L01_00469210 */
#include "vu0.h"
typedef struct {
    u8 type;                       /* 0x00 */
    s8 flags;                      /* 0x01 */
    u8 texture;                    /* 0x02 */
    u8 render;                     /* 0x03 */
    u32 rgba;                      /* 0x04 */
    u8 spin;                       /* 0x08 */
    u8 render2;                    /* 0x09 */
    s16 life;                      /* 0x0A */
    f32 size;                      /* 0x0C */
    vu0_q position;                /* 0x10 */
} Particle_00469210;
typedef struct {
    vu0_q velocity;                /* 0x20 */
    f32 spin_phase;                /* 0x30 */
    s16 age;                       /* 0x34 */
    s16 settled_frames;            /* 0x36 */
    u8 flags;                      /* 0x38 */
    u8 scale;                      /* 0x39 */
    u8 pad3A[2];
    s32 skip_moby;                     /* 0x3C */
} Debris_00469210;
extern u8 *D_L01_002210C8[];
extern u8 *func_L01_004618E0(s32);
extern u32 func_L01_00448CC0(f32, f32, f32, f32);
extern f32 func_00382538(void);
extern u8 func_0013D3E0(void);
extern f32 func_003824E0(f32, f32);

/* Spawns a type-0x28 puff of grey translucent smoke at a position with a velocity, sized by
   scale; flags steer how its update moves and collides it, and skip_moby is left out of its
   collision tests. Returns it, or 0 if the pool is full. */
u8 *func_L01_00469210(vu0_q *position, vu0_q *velocity, u8 flags, s32 skip_moby, u8 scale, s32 render) {
    Particle_00469210 *particle = (Particle_00469210 *)func_L01_004618E0(0x28);
    Debris_00469210 *vars;
    if (particle) {
        particle->position = *position;
        vars = (Debris_00469210 *)((u8 *)particle + 0x20);
        vars->velocity = *velocity;
        particle->rgba = func_L01_00448CC0(0.7f, 0.7f, 0.7f, 0.08f);
        particle->flags = 0;
        particle->render2 = ((render >> 5) << 4) + 4;
        particle->render = 0x44;
        vars->spin_phase = func_00382538();
        particle->spin = (s32)(vars->spin_phase * 256.0f);
        particle->texture = D_L01_002210C8[0][func_0013D3E0() & 7];
        vars->scale = scale;
        vars->flags = flags;
        vars->age = 0;
        vars->settled_frames = 0;
        if (flags < 5) {
            particle->size = func_003824E0((vars->scale * 0.03125f) * 21000.0f, (vars->scale * 0.03125f) * 30000.0f);
            particle->life = 15 - ((s32 (*)(void))func_0013D3E0)() % 12;
        } else {
            particle->size = (vars->scale * 0.03125f) * 30000.0f;
            particle->life = 15;
        }
        vars->skip_moby = skip_moby;
    }
    return (u8 *)particle;
}
/* localdecomp:end func_L01_00469210 */

/* localdecomp:start func_L01_004693D8 */
#include "vu0.h"
typedef struct { vu0_v4 velocity; f32 spin_phase; s16 age; s16 settled_frames; u8 flags; u8 scale; u8 pad1A[2]; s32 skip_moby; } Motion_004693D8;
typedef struct { u8 pad0[2]; u8 texture; u8 pad3; u32 rgba; u8 spin; u8 pad9; s16 life; f32 size; vu0_v4 pos; Motion_004693D8 motion; } Puff_004693D8;
typedef struct { vu0_v4 v; s32 x10; s32 x14; s32 x18; f32 x1C; s32 x20; } Coll_004693D8;

extern u8 *D_L01_002210C8[];
extern vu0_v4 D_L01_001EAA20_004693D8[];
extern s32 func_0038CB00(u8 *);
extern void func_003CD250(u8 *);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0040E790(void *, void *, void *);
extern u8 *func_L01_00469210(vu0_q *, vu0_q *, u8, s32, u8, s32);
extern s32 func_003D3CB0(void *, void *, s32, s32, void *);

/* Updates a type-0x28 smoke puff: when its timer ends it breaks into two, and on hitting the
   world it settles on the surface. A settled puff shrinks until it is freed; until then it
   grows. */
void func_L01_004693D8(Puff_004693D8 *particle)
{
    Motion_004693D8 *vars = &particle->motion;
    vu0_v4 next_position, prev_position;
    Coll_004693D8 collision;
    vu0_v4 normal_step;
    Puff_004693D8 *child;
    f32 spread, neg_spread, alpha, s, lo, hi, spin_direction;
    s32 hit;
    u8 flags;
    u8 *textures;

    if (particle->life != 0 && func_0038CB00((u8 *)&particle->life)) {
        vars->flags |= 0x88;
        spread = particle->size / ((f32)vars->scale * 0.03125f * 900000.0f);
        particle->size *= 0.8f;
        func_0038CE20(&next_position, vars, func_003824E0(0.5f, 0.7f));
        neg_spread = -spread;
        prev_position.x = particle->pos.x + func_003824E0(neg_spread, spread);
        prev_position.y = particle->pos.y + func_003824E0(neg_spread, spread);
        prev_position.z = particle->pos.z + func_003824E0(neg_spread, spread);
        next_position.x += func_003824E0(-vars->velocity.x * 0.2f, vars->velocity.x * 0.2f);
        next_position.y += func_003824E0(-vars->velocity.y * 0.2f, vars->velocity.y * 0.2f);
        next_position.z += func_003824E0(-vars->velocity.z * 0.2f, 0.0f);
        child = (Puff_004693D8 *)func_L01_00469210((vu0_q *)&prev_position, (vu0_q *)&next_position, (vars->flags & 0x10) | 0x88, vars->skip_moby, vars->scale, 0x80);
        if (child) {
            child->life = 2;
            child->size = particle->size;
        }
        func_0038CE20(vars, vars, func_003824E0(0.5f, 0.7f));
        vars->velocity.x += func_003824E0(-vars->velocity.x * 0.2f, vars->velocity.x * 0.2f);
        vars->velocity.y += func_003824E0(-vars->velocity.y * 0.2f, vars->velocity.y * 0.2f);
        vars->velocity.z += func_003824E0(-vars->velocity.z * 0.2f, 0.0f);
        particle->pos.x += func_003824E0(neg_spread, spread);
        particle->pos.y += func_003824E0(neg_spread, spread);
        particle->pos.z += func_003824E0(neg_spread, spread);
    }
    hit = 0;
    textures = D_L01_002210C8[0];
    { s32 frame = particle->texture - textures[0];
    particle->texture = textures[(particle->life + vars->settled_frames + frame) & 7]; }
    vec_add_ab(&next_position, &particle->pos, vars);
    if (vars->age > 2) {
        vec_sub_ab(&prev_position, &particle->pos, vars);
    } else {
        prev_position = particle->pos;
    }
    func_0038CE20(&collision, &collision, 0.01f);
    flags = vars->flags;
    if (flags & 8) {
        if (!(particle->rgba & 0xFF000000)) goto kill;
        vars->flags = flags | 8;
        if (!(vars->flags & 0x10)) hit = func_003D3CB0(&prev_position, &next_position, 4, vars->skip_moby, 0) != 0;
    } else {
        collision.x10 = vars->skip_moby;
        collision.x14 = 0x10001;
        collision.x1C = 1.0f;
        collision.v = vars->velocity;
        if (flags & 0x40) qzero(&collision.v);
        collision.x20 = 1;
        if (!(flags & 0x10)) hit = func_003D3CB0(&prev_position, &next_position, 0, vars->skip_moby, &collision) != 0;
    }
    if (hit) {
        func_0038CF68(&normal_step, &D_L01_001EAA20_004693D8[2], 1.0f);
        func_L01_0040E790(vars, vars, &D_L01_001EAA20_004693D8[2]);
        func_0038CE20(vars, vars, 0.02f);
        func_0038CF68(&normal_step, &D_L01_001EAA20_004693D8[2], 0.055f);
        vec_add_ab(&particle->pos, &D_L01_001EAA20_004693D8[0], &normal_step);
        if (particle->size < 200000.0f && !(vars->flags & 8)) particle->size += particle->size;
        vars->flags |= 8;
    } else {
        particle->pos = next_position;
    }
    if (vars->flags & 8) {
        vars->settled_frames++;
        particle->size -= ((f32)vars->scale * 0.03125f * 270000.0f - (f32)vars->scale * 0.03125f * 30000.0f) / 15.0f * 1.2f * 1.25f;
        if (particle->size <= 0.0f) {
        kill:
            func_003CD250((u8 *)particle);
            return;
        }
    } else {
        particle->size += ((f32)vars->scale * 0.03125f * 270000.0f - (f32)vars->scale * 0.03125f * 30000.0f) / 15.0f * 1.2f;
    }
    alpha = (f32)vars->age / 15.0f * 0.0064000003f + 0.08f;
    if (alpha < 0.0f) alpha = 0.0f;
    if (0.08f < alpha) alpha = 0.08f;
    if (vars->flags & 8) alpha /= (f32)vars->settled_frames / 7.0f + 1.0f;
    particle->rgba = (particle->rgba & 0xFFFFFF) | ((s32)(alpha * 256.0f) << 24);
    vars->velocity.z += 0.011520001f;
    if (vars->age > 21 || (vars->flags & 8)) {
        vars->velocity.x *= 0.95f;
        vars->velocity.y *= 0.95f;
    }
    { u8 flags_now = vars->flags;
    spin_direction = -1.0f;
    if (flags_now & 1) spin_direction = 1.0f;
    if (flags_now & 8) {
        vars->velocity.z += 0.011520001f;
        vars->spin_phase += spin_direction * -0.012f / (f32)vars->settled_frames;
    } else {
        vars->spin_phase += spin_direction * -0.012f;
    } }
    if (1.0f < vars->spin_phase) vars->spin_phase -= 1.0f;
    if (vars->spin_phase < 0.0f) vars->spin_phase += 1.0f;
    particle->spin = (s32)(vars->spin_phase * 256.0f);
}
/* localdecomp:end func_L01_004693D8 */

/* localdecomp:start func_L01_00469BD0 */
extern void func_003CD250(u8 *);
extern s32 func_0038CB00(u8 *);
typedef struct { u8 pad[0xA]; s16 h; } S_466558;

/* Frees the particle when its frame timer runs out; a timer of -1 never does. */
void func_L01_00469BD0(S_466558 *particle) {
    if (particle->h != -1 && ((s32 (*)(s16 *))func_0038CB00)(&particle->h) != 0) {
        ((void (*)(S_466558 *))func_003CD250)(particle);
    }
}
/* localdecomp:end func_L01_00469BD0 */

/* localdecomp:start func_L01_00469C18 */
typedef int Q_00469C18 __attribute__((mode(TI)));
typedef struct {
    Q_00469C18 velocity;
    f32 spin_phase;
    s16 age, settled_frames;
    u8 flags;
    u8 pad[3];
    s32 skip_moby;
} Vars_00469C18;
extern u8 *D_L01_002210C8[];

static __inline__ s32 remainder_00469C18(s32 value, s32 divisor) {
    return value % divisor;
}
/* Spawns a type-0x2A puff of grey translucent smoke at a position with a velocity; flags steer
   how its update treats it, and skip_moby is left out of its collision tests. Returns it, or 0
   if the pool is full. */
u8 *func_L01_00469C18(Q_00469C18 *position, Q_00469C18 *velocity, u8 flags, s32 skip_moby) {
    extern u8 *func_L01_004618E0(s32);
    extern u32 func_L01_00448CC0(f32, f32, f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern u8 func_0013D3E0(void);
    u8 *particle = func_L01_004618E0(42);
    Vars_00469C18 *vars;
    if (particle != 0) {
        *(Q_00469C18 *)(particle + 0x10) = *position;
        vars = (Vars_00469C18 *)(particle + 0x20);
        *(Q_00469C18 *)(particle + 0x20) = *velocity;
        *(u32 *)(particle + 4) = func_L01_00448CC0(0.7f, 0.7f, 0.7f, 0.08f);
        particle[1] = 0;
        particle[9] = 0x44;
        particle[3] = 0x44;
        vars->spin_phase = func_003824E0(0.0f, 1.0f);
        particle[8] = (s32)(vars->spin_phase * 256.0f);
        particle[2] = D_L01_002210C8[0][func_0013D3E0() & 7];
        vars->flags = flags;
        vars->age = 0;
        vars->settled_frames = 0;
        if (flags < 5) {
            *(f32 *)(particle + 0xC) = func_003824E0(7000.0f, 10000.0f);
            *(s16 *)(particle + 0xA) = 15 - remainder_00469C18(func_0013D3E0(), 12);
        } else {
            *(s16 *)(particle + 0xA) = 15;
            *(f32 *)(particle + 0xC) = 10000.0f;
        }
        vars->skip_moby = skip_moby;
    }
    return particle;
}
/* localdecomp:end func_L01_00469C18 */

/* localdecomp:start func_L01_00469D88 */
#include "vu0.h"
typedef struct { vu0_v4 velocity; f32 spin_phase; s16 age; s16 settled_frames; u8 flags; u8 scale; u8 pad1A[2]; s32 skip_moby; } Motion_00469D88;
typedef struct { u8 pad0[2]; u8 texture; u8 pad3; u32 rgba; u8 spin; u8 pad9; s16 life; f32 size; vu0_v4 pos; Motion_00469D88 motion; } Puff_00469D88;
typedef struct { vu0_v4 v; s32 x10; s32 x14; s32 x18; f32 x1C; s32 x20; } Coll_00469D88;

extern u8 *D_L01_002210C8[];
extern s32 func_0038CB00(u8 *);
extern void func_003CD250(u8 *);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern u8 *func_L01_00469C18(vu0_q *, vu0_q *, u8, s32);
extern s32 func_00382468(s32);
extern s32 func_003D3CB0(void *, void *, s32, s32, void *);

/* Updates a type-0x2A smoke puff: when its timer ends it throws off a child puff, and it may
   stop where it meets the world. A stopped puff shrinks until it is freed; until then it grows. */
/* The scratch c is read by func_0038CE20 before any field is set (retail's own uninitialised
 * read): the same as rac2 src/pal/game/002C19C0-flags.c part_update_fading_split_spark_pal,
 * whose FastVecScale(&c, &c, 0.01f) is the precedent. */
void func_L01_00469D88(Puff_00469D88 *particle)
{
    Motion_00469D88 *vars = &particle->motion;
    vu0_v4 next_position, prev_position;
    Coll_00469D88 c;
    Puff_00469D88 *child;
    f32 spread, neg_spread, alpha, s, lo, hi, spin_direction;
    s32 hit;
    u8 flags;
    u8 *textures;

    if (particle->life != 0 && func_0038CB00((u8 *)&particle->life)) {
        vars->flags |= 0x88;
        spread = particle->size / 900000.0f;
        particle->size *= 0.8f;
        func_0038CE20(&next_position, vars, func_003824E0(0.5f, 0.7f));
        neg_spread = -spread;
        prev_position.x = particle->pos.x + func_003824E0(neg_spread, spread);
        prev_position.y = particle->pos.y + func_003824E0(neg_spread, spread);
        prev_position.z = particle->pos.z + func_003824E0(neg_spread, spread);
        next_position.x += func_003824E0(-vars->velocity.x * 0.2f, vars->velocity.x * 0.2f);
        next_position.y += func_003824E0(-vars->velocity.y * 0.2f, vars->velocity.y * 0.2f);
        next_position.z += func_003824E0(-vars->velocity.z * 0.2f, 0.0f);
        child = (Puff_00469D88 *)func_L01_00469C18((vu0_q *)&prev_position, (vu0_q *)&next_position, (vars->flags & 0x10) | 0x88, vars->skip_moby);
        if (child) {
            child->life = 2;
            child->size = particle->size;
        }
        func_0038CE20(vars, vars, func_003824E0(0.5f, 0.7f));
        vars->velocity.x += func_003824E0(-vars->velocity.x * 0.2f, vars->velocity.x * 0.2f);
        vars->velocity.y += func_003824E0(-vars->velocity.y * 0.2f, vars->velocity.y * 0.2f);
        vars->velocity.z += func_003824E0(-vars->velocity.z * 0.2f, 0.0f);
        particle->pos.x += func_003824E0(neg_spread, spread);
        particle->pos.y += func_003824E0(neg_spread, spread);
        particle->pos.z += func_003824E0(neg_spread, spread);
    }
    hit = 0;
    textures = D_L01_002210C8[0];
    { s32 frame = particle->texture - textures[0];
    particle->texture = textures[(particle->life + vars->settled_frames + frame) & 7]; }
    vec_add_ab(&next_position, &particle->pos, vars);
    if (vars->age > 2) {
        vec_sub_ab(&prev_position, &particle->pos, vars);
    } else {
        prev_position = particle->pos;
    }
    func_0038CE20(&c, &c, 0.01f);
    flags = vars->flags;
    if (flags & 8) {
        if (!(particle->rgba & 0xFF000000)) goto kill;
        vars->flags = flags | 8;
        if (!func_00382468(3) && !(vars->flags & 0x10)) hit = func_003D3CB0(&prev_position, &next_position, 0, vars->skip_moby, 0) != 0;
    } else {
        c.x10 = vars->skip_moby;
        c.x1C = 1.0f;
        c.v = vars->velocity;
        c.x14 = 1;
        c.x20 = 1;
        if (!func_00382468(3) && !(vars->flags & 0x10)) hit = func_003D3CB0(&prev_position, &next_position, 0, vars->skip_moby, &c) != 0;
    }
    if (hit) vars->flags |= 8;
    else particle->pos = next_position;
    if (vars->flags & 8) {
        vars->settled_frames++;
        particle->size -= 26000.002f;
        if (particle->size <= 0.0f) {
        kill:
            func_003CD250((u8 *)particle);
            return;
        }
    } else {
        particle->size += 20800.002f;
    }
    alpha = (f32)vars->age / 15.0f * 0.0064000003f + 0.08f;
    if (alpha < 0.0f) alpha = 0.0f;
    if (0.08f < alpha) alpha = 0.08f;
    if (vars->flags & 8) alpha /= (f32)vars->settled_frames / 7.0f + 1.0f;
    particle->rgba = (particle->rgba & 0xFFFFFF) | ((s32)(alpha * 256.0f) << 24);
    vars->velocity.z += 0.011520001f;
    if (vars->age > 21 || (vars->flags & 8)) {
        vars->velocity.x *= 0.95f;
        vars->velocity.y *= 0.95f;
    }
    { u8 flags_now = vars->flags;
    spin_direction = -1.0f;
    if (flags_now & 1) spin_direction = 1.0f;
    if (flags_now & 8) {
        vars->velocity.z += 0.011520001f;
        vars->spin_phase += spin_direction * -0.012f / (f32)vars->settled_frames;
    } else {
        vars->spin_phase += spin_direction * -0.012f;
    } }
    if (1.0f < vars->spin_phase) vars->spin_phase -= 1.0f;
    if (vars->spin_phase < 0.0f) vars->spin_phase += 1.0f;
    particle->spin = (s32)(vars->spin_phase * 256.0f);
}
/* localdecomp:end func_L01_00469D88 */

LINKER_REMNANT("asm/levels", func_L01_0046A428);

/* localdecomp:start func_L01_0046A430 */
#include "vu0.h"
/* Updates a particle that drifts upward: spins it, rebuilds its color from the stored channels,
   fades its alpha in over 25 frames and out over the rest of its life, then frees it. */
void func_L01_0046A430(u8 *particle)
{
    extern void func_003CD250(u8 *);
    u8 *vars = particle + 0x20;
    s32 age, life;
    f32 ratio, blue_value, red_value, green_value, total;
    u8 green_byte, red_byte, blue_byte, alpha;
    ++*(s16 *)(particle + 0xA);
    age = *(s16 *)(particle + 0xA);
    life = *(s16 *)(vars + 0x18);
    if (age > life) {
        func_003CD250(particle);
        return;
    }
    total = life;
    ratio = (f32)age / total;
    ratio = 1.0f - ratio;
    red_value = vars[0x14] + -0.001f * ratio;
    green_value = vars[0x15] + -0.0011f * ratio;
    blue_value = vars[0x16] + -0.00111f * ratio;
    blue_byte = blue_value;
    red_byte = red_value;
    green_byte = green_value;
    if (age < 25) {
        ratio = (f32)age / 25.0f;
        alpha = vars[0x17] * ratio;
    } else {
        ratio = (f32)(age - 25) / (f32)(life - 25);
        ratio = 1.0f - ratio;
        alpha = vars[0x17] * ratio;
    }
    *(u32 *)(particle + 4) = (alpha << 24) | (blue_byte << 16) | (green_byte << 8) | red_byte;
    particle[8]++;
    vec_add_ab(particle + 0x10, particle + 0x10, vars);
    *(f32 *)(vars + 8) += 0.0007200000691227615f;
}
/* localdecomp:end func_L01_0046A430 */

/* localdecomp:start func_L01_0046A610 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_46A610;
typedef struct {
    f32 velocity[3];               /* 0x20 */
    f32 gravity;                   /* 0x2C */
    u8 spin_step;                  /* 0x30: a frame, x 1.2 for 50 Hz */
    u8 rgb[3];                     /* 0x31: the colour it starts from */
    f32 size_step;                 /* 0x34: a frame, x 1.2 */
    f32 drag;                      /* 0x38: velocity kept a frame, 1.0 for none */
    s16 life_start;                /* 0x3C */
    s16 alpha_start;               /* 0x3E */
} Ember_46A610;
typedef struct {
    u8 type;                       /* 0x00 */
    s8 flags;                      /* 0x01 */
    u8 texture;                    /* 0x02 */
    u8 render;                     /* 0x03 */
    u32 rgba;                      /* 0x04 */
    u8 spin;                       /* 0x08 */
    u8 render2;                    /* 0x09 */
    s16 life;                      /* 0x0A */
    f32 size;                      /* 0x0C: world units x 210000 */
    Vec_46A610 position;           /* 0x10 */
    Ember_46A610 ember;            /* 0x20 */
} Particle_46A610;

extern u8 *D_L01_00221148[];
extern u8 *func_L01_004618E0(s32);
extern s32 func_00382468(s32);

/* particle_spawn_ember: a type 0x2C particle, an ember or spark that fades to nothing over its
 * life, grows a set step a frame, keeps drag of its velocity and falls by gravity; the per-frame
 * rates are scaled by 1.2 for PAL's 50 Hz. */
Particle_46A610 *func_L01_0046A610(Vec_46A610 *position, f32 *velocity, s32 life, s32 alpha, s32 rgb, s32 spin_step,
                                   f32 size, f32 size_step, f32 drag, f32 gravity, f32 w) {
    Particle_46A610 *particle = (Particle_46A610 *)func_L01_004618E0(0x2C);

    if (particle != 0) {
        Ember_46A610 *ember;

        particle->position = *position;
        particle->size = size;
        particle->position.w = w;
        particle->flags = 0;
        particle->rgba = (alpha << 24) | rgb;
        particle->render2 = 0x44;
        particle->render = 0x48;
        particle->spin = func_00382468(0xFF);
        particle->texture = *D_L01_00221148[0];
        particle->life = life;
        ember = &particle->ember;
        ember->velocity[0] = velocity[0];
        ember->velocity[1] = velocity[1];
        ember->velocity[2] = velocity[2];
        ember->spin_step = spin_step * 1.2f;
        ember->size_step = size_step * 1.2f;
        ember->drag = (drag - 1.0f) * 1.2f + 1.0f;
        ember->rgb[0] = rgb;
        ember->rgb[1] = rgb >> 8;
        ember->rgb[2] = rgb >> 16;
        ember->life_start = life;
        ember->alpha_start = alpha;
        ember->gravity = gravity;
    }
    return particle;
}
/* localdecomp:end func_L01_0046A610 */

/* localdecomp:start func_L01_0046A798 */
#include "vu0.h"
extern f32 D_001A4EC0[];
/* Updates a type-0x2C ember: fades it over its life, moves it with drag and gravity along the
   hero's down direction, and spins and resizes it by its per-frame steps. */
void func_L01_0046A798(u8 *particle) {
    extern s32 func_0038CB00(u8 *);
    extern void func_003CD250(u8 *);
    extern void func_L01_004CAB30(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    u8 *vars;
    f32 life_left;
    f32 velocity[4] __attribute__((aligned(16)));
    f32 fall[4] __attribute__((aligned(16)));
    if (func_0038CB00(particle + 10)) {
        func_003CD250(particle);
        return;
    }
    vars = particle + 0x20;
    life_left = (f32)*(s16 *)(particle + 10) / (f32)*(s16 *)(vars + 0x1C);
    *(u32 *)(particle + 4) = ((s32)((f32)*(s16 *)(vars + 0x1E) * life_left) << 24) | (vars[0x13] << 16) | (vars[0x12] << 8) | vars[0x11];
    velocity[0] = *(f32 *)(particle + 0x20);
    velocity[3] = 0.0f;
    velocity[1] = *(f32 *)(vars + 4);
    velocity[2] = *(f32 *)(vars + 8);
    vec_add_ab(particle + 0x10, particle + 0x10, velocity);
    if (*(f32 *)(particle + 0x1C) != 0.0f) {
        if (*(f32 *)(particle + 0x1C) == 2.0f) func_L01_004CAB30(particle + 0x10, particle + 0x10);
        *(f32 *)(particle + 0x1C) = 2.0f;
    }
    func_0038CE20(fall, D_001A4EC0, *(f32 *)(vars + 0xC));
    vec_add_ab(velocity, velocity, fall);
    func_0038CE20(velocity, velocity, *(f32 *)(vars + 0x18));
    *(f32 *)(vars + 0) = velocity[0];
    *(f32 *)(vars + 4) = velocity[1];
    *(f32 *)(vars + 8) = velocity[2];
    particle[8] += vars[0x10];
    *(f32 *)(particle + 0xC) += *(f32 *)(vars + 0x14);
}
/* localdecomp:end func_L01_0046A798 */
