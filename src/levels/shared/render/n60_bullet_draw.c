#include "common.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) S_38C110v;

typedef struct {
    s32 a[12];
} S_0035E418;

/* declared by functions of L01_0035BF48.c, which this file was cut from */
extern u8 *func_003C24B0(s32 class, s32 vars_size);
extern f32 func_00382538(void);
extern f32 func_0038CEA8(void *);
extern s32 func_L01_004C85C8(u8 *moby, s32 a1, f32 x, f32 y, f32 z);
extern u8 D_001A4BE0[];

/* localdecomp:start func_L01_0035C8D0 */
typedef struct {
    s128 velocity;  /* 0x00: u a frame */
    f32 roll;       /* 0x10: grows by 1 degree a frame */
    u8 pad14[0x10];
    s32 tracer;     /* 0x24: draws the tracer */
    f32 flown;      /* 0x28: u */
} N60Draw_0035C8D0;

extern f32 func_0038DAB8(f32 a, f32 b);
extern void func_003D9508(u8 *pos, s32 texture, u32 colour, s32 blend, f32 half, f32 push, f32 roll);
extern f32 func_00382538(void);
extern f32 func_0038CEA8(void *);
extern void func_L01_0035C6F0(u8 *bullet);

/* n60_bullet_draw: an N60 Storm bullet in flight, additive: three stars (57) rolling at -1.5,
   0.5 and 2.5 times its roll, two yellow flames (49) at +-0.5 times it, a glow (47) at a new
   roll each frame; with the tracer, it starts once the bullet has flown 2 u. */
void func_L01_0035C8D0(u8 *bullet)
{
    N60Draw_0035C8D0 *vars = *(N60Draw_0035C8D0 **)(bullet + 0x68);
    u8 *pos;

    if (vars == 0) {
        return;
    }
    pos = bullet + 0x10;
    /* 1 degree a frame */
    vars->roll = func_0038DAB8(vars->roll, 0.017453292f);
    /* grey 0x7F at alpha 0x20 */
    func_003D9508(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, func_0038DAB8(-vars->roll * 1.5f, 0.0f));
    func_003D9508(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, vars->roll * 0.5f);
    func_003D9508(pos, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, func_0038DAB8(vars->roll * 2.5f, 0.0f));
    /* yellow (0xFF, 0xFF, 0) at alpha 0x10 */
    func_003D9508(pos, 0x31, 0x1000FFFF, 1, 0.5f, 0.08f, vars->roll * 0.5f);
    func_003D9508(pos, 0x31, 0x1000FFFF, 1, 0.5f, 0.08f, vars->roll * -0.5f);
    /* grey at alpha 0x50 */
    func_003D9508(pos, 0x2F, 0x507F7F7F, 1, 0.2f, 0.08f, func_00382538());
    if (vars->tracer != 0) {
        vars->flown += func_0038CEA8(vars);
        if (vars->flown > 2.0f) {
            func_L01_0035C6F0(bullet);
        }
    }
}
/* localdecomp:end func_L01_0035C8D0 */

/* localdecomp:start func_L01_0035CAD0 */
extern S_38C110v D_L01_001E29C0_0035CAD0;
typedef struct { u8 pad[0x2f]; u8 player; } State_0035CFC8;
extern State_0035CFC8 D_001425C0;
typedef struct { u8 pad; u8 level; u8 tail[0xEE]; } Row_0035CAD0;
extern Row_0035CAD0 D_L01_002C5600_0035CAD0[];
extern u8 D_L01_001D66B0_0035CAD0[8];
/* Effects where an N60 Storm bullet strikes at pos: eight embers thrown towards the camera's
   side; from V3 also eight glares, and from V4 five particle bursts. */
void func_L01_0035CAD0(S_38C110v *pos) {
    extern f32 func_0038D160(f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_00382760(void *, f32, f32, f32);
    extern void func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_00470668(void *, void *, s32, f32);
    extern void func_L01_00470C78(void *, s32, u32, s32, s32, void *, s32, s32, s32, s32, f32, f32);
    S_38C110v to_camera, velocity, position;
    s32 i, j, kind;
    f32 heading, speed, pitch, yaw, size;
    f32 size_scale;
    vec_sub_ab(&to_camera, &D_L01_001E29C0_0035CAD0, pos);
    heading=func_0038D160(to_camera.x,to_camera.y);
    for (i=0;i<8;i++) {
        speed=func_003824E0(0.5f,1.0f);
        kind=(s32)func_L01_00443A18(1.0f,2.0f);
        func_003824E0(0.05f,0.2f);
        size_scale=210000.0f;
        pitch=func_003824E0(0.0f,1.39626336f);
        yaw=func_0038DAB8(heading,func_L01_00443A18(0.0f,1.39626336f));
        func_00382760(&velocity,speed*0.0200000014f,yaw,pitch);
        position.x=pos->x+func_L01_00443A18(0.0f,0.1f);
        position.y=pos->y+func_L01_00443A18(0.0f,0.1f);
        position.z=pos->z+func_L01_00443A18(0.0f,0.1f);
        size=func_003824E0(0.05f,0.2f);
        func_L01_0046A610(&position,&velocity,25,127,0x7F7F7F,kind,size*size_scale,500.0f,1.0f,0.0f,1.0f);
    }
    if (((Row_0035CAD0 *)((u8 *)D_L01_002C5600_0035CAD0+D_001425C0.player*0xF0))->level>=2) {
        vec_sub_ab(&velocity, &D_L01_001E29C0_0035CAD0, pos);
        func_0038CF68(&velocity,&velocity,func_003824E0(0.05f,0.1f));
        for (j=0;j<8;j++) {
            velocity.x+=func_003824E0(-0.03f,0.03f);
            velocity.y+=func_003824E0(-0.03f,0.03f);
            velocity.z+=func_003824E0(0.0f,0.03f);
            func_L01_00470668(pos,&velocity,(func_00382498(25,40)*5+2)/6,0.00584000023f);
        }
    }
    if (((Row_0035CAD0 *)((u8 *)D_L01_002C5600_0035CAD0+D_001425C0.player*0xF0))->level>=3) {
        func_L01_00470C78(pos,33,0x64FFFFFF,2,4,D_L01_001D66B0_0035CAD0,0,1,6,1,0.1f,1.04999995f);
        func_L01_00470C78(pos,25,0x3C3882F7,2,0,D_L01_001D66B0_0035CAD0,0,0,6,1,0.4f,2.04999995f);
        func_L01_00470C78(pos,33,0x323882F7,0,2,D_L01_001D66B0_0035CAD0,0,4,6,1,0.15f,1.64999998f);
        func_L01_00470C78(pos,22,0x3C0045F7,2,0,D_L01_001D66B0_0035CAD0,3,0,6,1,0.5f,2.34999990f);
        func_L01_00470C78(pos,22,0x1E0045F7,1,-2,D_L01_001D66B0_0035CAD0,3,4,6,1,0.3f,1.75f);
    }
}
/* localdecomp:end func_L01_0035CAD0 */

/* localdecomp:start func_L01_0035CFC8 */
#include "vu0.h"
typedef struct { u8 pad0; u8 active; u8 pad2[238]; } Row_0035CFC8;
typedef struct { u8 pad[0xd4]; u8 *id; u8 pad2[0xac]; u8 *textures; } Tex_0035CFC8;
extern f32 D_L01_001DD6D4;
__asm__(".extern D_L01_001DD6D4, 4");
extern f32 D_001A4EC0[];
extern Row_0035CFC8 D_L01_002C5600_0035CFC8[];
extern Tex_0035CFC8 D_L01_00221098;
extern u8 *D_L01_0022116C;
/* Draws an N60 Storm bullet's ordinary trail for one frame: ten sprite particles stepping from
   its previous position to the current one, and a fire puff at the bullet. The colors depend on
   the gun's level. */
void func_L01_0035CFC8(u8 *bullet, s128 *current, s128 *previous) {
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(void *,void *,f32);
    extern f32 func_L01_00443A18(f32,f32);
    extern f32 func_003824E0(f32,f32);
    extern void func_0038CE20(void *,void *,f32);
    extern s32 func_00382498(s32,s32);
    extern s32 func_0013D3E0(void);
    extern u8 *func_L01_004713C8(void *,void *,s32,u32,s32,s32,s32,f32,f32,f32,s32);
    extern s32 func_00382468(s32);
    extern void func_003C4C18(void *,f32);
    extern u8 *func_L01_00465738(void *,void *,u32,s32,s32,s32,s32,s32,s32,f32);
    S_38C110v head,tail,velocity,position,step,flame_velocity;
    void *vars;
    f32 size,speed;
    s32 pieces;
    s32 i,tex,life,mode;
    u32 colour;
    u8 *particle;
    u8 *puff;
    u8 *origin;
    *(s128 *)&head=*current;
    vars=*(void **)(bullet+0x68);
    *(s128 *)&tail=*previous;
    if (!vars) return;
    size=D_L01_001DD6D4*210000.0f;
    speed=func_0038CEA8(vars);
    origin=bullet+0x10;
    pieces=(s32)(speed/0.1f);
    *(s128 *)&position=*(s128 *)&tail;
    vec_sub_ab(&step, &head, &tail);
    func_0038CF68(&step,&step,speed/(f32)pieces);
    for (i=9;i>=0;i--) {
        u32 c;
        tex=(s32)func_L01_00443A18(1.0f,3.0f);
        func_0038CE20(&velocity,D_001A4EC0,-(func_003824E0(0.1f,0.3f)*0.020000001415610313f));
        life=func_00382498(6,12);
        if (func_0013D3E0()&2) {
            c=0x306fff;
            if (!((Row_0035CFC8 *)(D_001425C0.player*sizeof(Row_0035CFC8)+(s32)D_L01_002C5600_0035CFC8))->active) c=0xffff;
            mode=64;
        } else {
            c=0x2020ff;
            if (!((Row_0035CFC8 *)(D_001425C0.player*sizeof(Row_0035CFC8)+(s32)D_L01_002C5600_0035CFC8))->active) c=0x207f7f;
            mode=96;
        }
        particle=func_L01_004713C8(&position,&velocity,(life*5+2)/6,c,tex,mode,0,size,size*0.05f,0.0f,0);
        vec_add_ab(&position, &position, &step);
        if (particle) {
            if (func_00382468(2)) particle[2]=D_L01_00221098.textures[4]; else particle[2]=D_L01_00221098.textures[5];
            if (mode==64) particle[3]=72; else particle[3]=68;
        }
    }
    func_0038CE20(&flame_velocity,vars,-0.040000002831220627f);
    func_003C4C18(&flame_velocity,0.12000000476837158f);
    flame_velocity.z+=0.06000000238418579f;
    colour=func_00382468(2) ? 0x7f407fff : 0x7f80dfff;
    life=func_00382498(8,17);
    puff=func_L01_00465738(origin,&flame_velocity,colour,255,life,0,-1,-1,0,94500.0f);
    if (puff) {
        *(f32 *)(puff+0x2c)=0.002400000113993883f;
        puff[2]=D_L01_00221098.id[0];
    }
}
/* localdecomp:end func_L01_0035CFC8 */

/* localdecomp:start func_L01_0035D358 */
/* The trail of an N60 Storm tracer bullet for one frame: ember particles every 0.1 u between its
   previous and current positions, and from the gun's V2 a fire puff at the bullet. */
void func_L01_0035D358(u8 *bullet, s128 *current, s128 *previous) {
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(void *,void *,f32);
    extern f32 func_L01_00443A18(f32,f32);
    extern f32 func_003824E0(f32,f32);
    extern void func_0038CE20(void *,void *,f32);
    extern s32 func_00382498(s32,s32);
    extern s32 func_0013D3E0(void);
    extern void func_L01_004CAB30(void *,void *);
    extern u8 *func_L01_0046A610(void *,void *,s32,s32,u32,s32,f32,f32,f32,f32,f32);
    extern s32 func_00382468(s32);
    extern void func_003C4C18(void *,f32);
    extern u8 *func_L01_00465738(void *,void *,u32,s32,s32,s32,s32,s32,s32,f32);
    S_38C110v head,tail,velocity,position,step,flame_velocity;
    void *vars;
    f32 speed;
    f32 scale;
    s32 pieces;
    s32 i,tex,life,mode;
    u32 c,colour;
    s32 gun_level;
    s32 off;
    u8 *particle;
    u8 *puff;
    S_38C110v *v;
    *(s128 *)&head=*current;
    vars=*(void **)(bullet+0x68);
    *(s128 *)&tail=*previous;
    if (!vars) return;
    speed=func_0038CEA8(vars);
    pieces=(s32)(speed/0.1f);
    *(s128 *)&position=*(s128 *)&tail;
    vec_sub_ab(&step, &head, &tail);
    func_0038CF68(&step,&step,speed/(f32)pieces);
    for (i=0;i<pieces;i++) {
        tex=(s32)func_L01_00443A18(1.0f,3.0f);
        scale=func_003824E0(0.1f,0.3f);
        func_0038CE20(&velocity,D_001A4EC0,-(scale*0.020000001415610313f));
        life=func_00382498(3,6);
        if (func_0013D3E0()&2) {
            mode=64;
            c=0x407fff;
        } else {
            c=0x4040ff;
            mode=96;
        }
        off=D_001425C0.player*sizeof(Row_0035CFC8);
        gun_level=((Row_0035CFC8 *)(off+(s32)D_L01_002C5600_0035CFC8))->active;
        if (!gun_level) c=0x107f7f;
        switch (gun_level) {
        case 2: c=0x1010af; break;
        case 3: c=0x1010af; break;
        }
        v=&velocity;
        func_L01_004CAB30(v,v);
        particle=func_L01_0046A610(&position,v,(life*5+2)/6,mode,c,tex,42000.0f,1000.0f,1.0f,0.0f,0.0f);
        vec_add_ab(&position, &position, &step);
        if (particle) {
            if (func_00382468(2)) particle[2]=D_L01_00221098.textures[4]; else particle[2]=D_L01_00221098.textures[5];
            if (mode==64) particle[3]=72; else particle[3]=68;
        }
    }
    if (((Row_0035CFC8 *)(D_001425C0.player*sizeof(Row_0035CFC8)+(s32)D_L01_002C5600_0035CFC8))->active) {
        func_0038CE20(&flame_velocity,vars,-0.040000002831220627f);
        colour=0x7f80dfff;
        func_003C4C18(&flame_velocity,0.12000000476837158f);
        flame_velocity.z+=0.06000000238418579f;
        if (func_00382468(2)) colour=0x7f407fff;
        switch (((Row_0035CFC8 *)(D_001425C0.player*sizeof(Row_0035CFC8)+(s32)D_L01_002C5600_0035CFC8))->active) {
        case 2: colour=0x7f1010af; break;
        case 3: colour=0x7f1010af; break;
        }
        func_L01_004CAB30(&flame_velocity,&flame_velocity);
        life=func_00382498(8,17);
        puff=func_L01_00465738(bullet+0x10,&flame_velocity,colour,255,life,0,-1,-1,0,94500.0f);
        if (puff) {
            *(f32 *)(puff+0x2c)=0.002400000113993883f;
            puff[2]=D_L01_00221098.id[0];
        }
    }
}
/* localdecomp:end func_L01_0035D358 */

/* localdecomp:start func_L01_0035D738 */
typedef struct {
    u8 a;
    u8 b;
    u8 pad[0xEE];
} Row_0035D738;

typedef struct {
    u8 pad0[0x20];
    s32 timer;   /* 0x20 */
    s32 w24;     /* 0x24 */
    s32 armed;   /* 0x28 */
    u8 pad2C[4];
    s32 delay;   /* 0x30 */
} Vars_0035D738;

typedef struct {
    u8 pad0[0x1210];
    s32 f1210;
    u8 pad1[0x16B0 - 0x1214];
    s32 f16B0;
    u8 pad2[0x25C4 - 0x16B4];
    s32 f25C4;
    u8 pad3[0x25ED - 0x25C8];
    u8 b25ED;
    u8 pad4[0x28BC - 0x25EE];
    s32 f28BC;
} G_0035D738;

extern u8 *D_001D52FC;
extern u8 D_00142617[];
extern Row_0035D738 D_L01_002C5600[];
extern f32 D_L01_002F4D7C[];
extern s32 D_L01_001DD6E8;

extern void func_003C2F58(void *, s32, void *);
extern void func_L01_004C7438(void *out, void *in, s32 a, s32 b, f32 c, f32 d, f32 e, f32 f);
extern s32 func_L01_004C7A18(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern s32 func_0038CAD0(void *);
extern s32 func_L01_005119E0(s32 item);
extern void func_L01_004EA7D8(s32);
extern void func_003A52A0(s32, s32, void *);
extern s32 func_L01_005118D0(s32, s32);
extern s32 func_L01_003C2E10(void);
extern u8 *func_L01_003C27E0(void *, void *);
extern u8 D_001A4C60[];
extern void func_0038CF68(void *, void *, f32);
extern u8 *func_L01_0035DEC8(s128 *pos, s128 *velocity);
extern void func_L01_004EAA80(void);
extern void func_L01_0035DAF0(u8 *glove);
extern void func_L01_00404A10_0035D738(void *, void *);

/* agents_glove_update: the Agents of Doom glove's update */
void func_L01_0035D738(u8 *glove)
{
    Vars_0035D738 *vars = *(Vars_0035D738 **)(glove + 0x68);
    f32 muzzle_and_velocity[8];
    f32 *velocity;
    f32 speed;
    s32 can_throw;
    s32 level;
    s32 i;
    u8 *pod;

    func_003C2F58(glove, 0, &muzzle_and_velocity[0]);
    velocity = &muzzle_and_velocity[4];
    speed = 4.5f;
    if ((*(G_0035D738 *)&D_001A4BE0).f16B0 == 2) {
        speed = 11.0f;
    }
    func_L01_004C7438(velocity, &muzzle_and_velocity[0], 0, 0, 1.5f, speed, 0.3f, 0.0044f);
    can_throw = 1;
    vars->w24 = func_L01_004C7A18(0.0044f, &muzzle_and_velocity[0], velocity, vars, (u8 *)vars + 0x10, glove, 0, (s32)((u8 *)vars + 0x2C));
    if ((*(G_0035D738 *)&D_001A4BE0).f25C4 == 0x1D) {
        if (func_0038CAD0(&(*(G_0035D738 *)&D_001A4BE0).f28BC) == 0) {
            can_throw = 0;
        }
    } else {
        (*(G_0035D738 *)&D_001A4BE0).f28BC = 0x21;
    }
    level = (D_L01_002C5600 + D_00142617[0])->b;
    if (glove[0x31] != 0) {
        D_L01_002F4D7C[0] = 0.1f;
    }
    func_0038CAD0(&vars->delay);
    switch (glove[0x20]) {
    case 0:
        glove[0x20] = 1;
        vars->armed = 1;
        vars->w24 = 0;
    case 1:
        if (((*(s32 *)(D_001D52FC + 0x1A4) & (*(G_0035D738 *)&D_001A4BE0).f1210) ||
             ((*(s32 *)(D_001D52FC + 0x1A4) & 8) && (*(G_0035D738 *)&D_001A4BE0).f25C4 == 0x1D)) &&
            (*(G_0035D738 *)&D_001A4BE0).b25ED == 0 && can_throw && vars->armed != 0 && D_L01_001DD6E8 < 8 && vars->delay == 0) {
            if (func_L01_005119E0(-1)) {
                func_L01_004EA7D8(-1);
                glove[0x20] = 2;
                vars->timer = 0x11;
                vars->delay = 0x25;
            } else {
                func_003A52A0(0, 0, glove);
            }
        } else if (!func_L01_005119E0(-1) || D_L01_001DD6E8 >= 8) {
            if (*(s32 *)(D_001D52FC + 0x1A4) & (*(G_0035D738 *)&D_001A4BE0).f1210) {
                func_003A52A0(0, 0, glove);
            }
        }
        break;
    case 2:
        if (func_0038CAD0(&vars->timer)) {
            func_L01_005118D0(-1, 1);
            if (level >= 3 && func_L01_003C2E10()) {
                for (i = 3; i >= 0; i--) {
                    if (func_L01_003C2E10()) {
                        func_L01_003C27E0(glove, D_001A4C60);
                        D_L01_001DD6E8++;
                    }
                }
                func_L01_004EAA80();
                glove[0x20] = 3;
                vars->timer = 8;
            } else {
                if (func_0038CEA8(velocity) > 0.40000003576278687f) {
                    func_0038CF68(velocity, velocity, 0.40000003576278687f);
                }
                pod = func_L01_0035DEC8((s128 *)&muzzle_and_velocity[0], (s128 *)velocity);
                *(u8 **)(pod + 0xB8) = glove;
                func_L01_004EAA80();
                glove[0x20] = 3;
                vars->timer = 8;
            }
        }
        break;
    case 3:
        if (func_0038CAD0(&vars->timer)) {
            glove[0x20] = 1;
        }
        break;
    }
    func_L01_00404A10_0035D738(func_L01_0035DAF0, glove);
}
/* localdecomp:end func_L01_0035D738 */

/* localdecomp:start func_L01_0035DAF0 */
typedef struct {
    u8 pad0[0x10];
    f32 normal[4];  /* 0x10: the surface where the throw lands */
    s32 aiming;     /* 0x20 */
    s32 active;     /* 0x24: the glove is in his hand */
    s32 can_go;     /* 0x28: flat ground agents can walk */
    s32 material;   /* 0x2C: what the throw lands on */
} AgentsVars_0035DAF0;

typedef struct {
    u8 rgba[2][4];
} AgentsColours_0035DAF0;

extern s32 D_L01_001DD6E8;
extern AgentsColours_0035DAF0 D_L01_001DD6E0[];
extern void func_L01_004C7D98(u8 *point, f32 *up);
extern s32 func_L01_004CB018(s32 material);
extern f32 func_0038CE68(void *a, void *b);
extern s32 func_L01_005119E0(s32 item);
extern void func_L01_004C70A8(void *vars, f32 *pos, AgentsColours_0035DAF0 *colours, s32 a3, f32 scale);

/* agents_marker_draw: the Agents of Doom glove's landing marker while it aims (textures 17 and
   18), red (0x7F, 0x10, 0x10 / 0xAF, 0, 0) where agents can't go. */
void func_L01_0035DAF0(u8 *glove)
{
    AgentsVars_0035DAF0 *vars = *(AgentsVars_0035DAF0 **)(glove + 0x68);
    f32 up[4];
    AgentsColours_0035DAF0 red;

    func_L01_004C7D98(glove + 0x10, up);
    /* under 8 agents out */
    if (D_L01_001DD6E8 < 8) {
        if (vars->material != 0) {
            /* not on a liquid or class-1 material */
            if ((u32)(func_L01_004CB018(vars->material) - 1) < 2) {
                vars->can_go = 0;
            } else if (vars->active == 0 || func_0038CE68(vars->normal, up) <= 0.9f) {
                /* a normal's height of 0.9 or less is a slope too steep */
                vars->can_go = 0;
            } else {
                vars->can_go = 1;
            }
        }
        red = D_L01_001DD6E0[0];
        if (vars->active != 0 && func_L01_005119E0(-1) != 0) {
            if (vars->can_go != 0) {
                func_L01_004C70A8(vars, vars->normal, 0, 0, 1.0f);
            } else {
                func_L01_004C70A8(vars, vars->normal, &red, 0, 1.0f);
            }
        }
    }
}
/* localdecomp:end func_L01_0035DAF0 */

/* localdecomp:start func_L01_0035DC18 */
extern s32 D_L01_001DD6E8;
__asm__(".extern D_L01_001DD6E8, 4");
/* Updates an Agents of Doom pod: tumbles and flies it (state 0), lets out up to four agents
   beside it, along the hero's forward and side axes, while fewer than eight are out (state 2),
   then removes it (state 1). */
void func_L01_0035DC18(u8 *pod) {
    extern s32 func_L01_004CB2D8(void);
    extern void func_L01_004CAB30(void *, void *);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_L01_0035E010(u8 *);
    extern void func_L01_0035E488(u8 *);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern u8 *func_L01_003C27E0(void *, void *);
    extern void func_L01_004450F0(void *, s32, s32);
    s128 position;
    u8 *agent;
    u8 *hero;
    if (func_L01_004CB2D8()) func_L01_004CAB30(pod+0x10,pod+0x10);
    switch (pod[0x20]) {
    case 0:
        *(f32 *)(pod+0xF0) = func_0038DAB8(*(f32 *)(pod+0xF0),0.08377581089735031f);
        *(f32 *)(pod+0xF4) = func_0038DAB8(*(f32 *)(pod+0xF4),0.22689281404018402f);
        func_L01_0035E010(pod);
        break;
    case 2:
        if (D_L01_001DD6E8 >= 8) goto finished;
        hero = D_001A4BE0;
        position = *(s128 *)(*(u8 **)(hero+0x25C0)+0xC0);
        func_0038CF68(&position,&position,func_003824E0(0.25f,0.75f));
        vec_add_ba(&position, pod + 0x10, &position);
        agent = func_L01_003C27E0(pod,&position);
        if (agent) *(s32 *)(agent+0xB8) = *(s32 *)(pod+0xB8);
        D_L01_001DD6E8++;
        if (D_L01_001DD6E8 >= 8) goto finished;
        position = *(s128 *)(*(u8 **)(hero+0x25C0)+0xC0);
        func_0038CF68(&position,&position,-func_003824E0(0.25f,0.75f));
        vec_add_ba(&position, pod + 0x10, &position);
        agent = func_L01_003C27E0(pod,&position);
        if (agent) *(s32 *)(agent+0xB8) = *(s32 *)(pod+0xB8);
        D_L01_001DD6E8++;
        if (D_L01_001DD6E8 >= 8) goto finished;
        position = *(s128 *)(*(u8 **)(hero+0x25C0)+0xD0);
        func_0038CF68(&position,&position,func_003824E0(0.25f,0.75f));
        vec_add_ba(&position, pod + 0x10, &position);
        agent = func_L01_003C27E0(pod,&position);
        if (agent) *(s32 *)(agent+0xB8) = *(s32 *)(pod+0xB8);
        D_L01_001DD6E8++;
        if (D_L01_001DD6E8 >= 8) goto finished;
        position = *(s128 *)(*(u8 **)(hero+0x25C0)+0xD0);
        func_0038CF68(&position,&position,-func_003824E0(0.25f,0.75f));
        vec_add_ba(&position, pod + 0x10, &position);
        agent = func_L01_003C27E0(pod,&position);
        if (agent) *(s32 *)(agent+0xB8) = *(s32 *)(pod+0xB8);
        D_L01_001DD6E8++;
finished:
        func_L01_004450F0(pod,1,-1);
        break;
    case 1:
        func_L01_0035E488(pod);
        break;
    }
}
/* localdecomp:end func_L01_0035DC18 */

/* localdecomp:start func_L01_0035DEC8 */
typedef struct {
    s128 velocity;  /* 0x00 */
    u8 pad10[0x10];
    s32 bounces;    /* 0x20 */
    s32 landed;     /* 0x24 */
    s32 countdown;  /* 0x28: frames until it lets its agents out */
    s32 shadow;     /* 0x2C */
    s32 sound;      /* 0x30 */
} __attribute__((aligned(16))) PodVars_0035DEC8;

extern u8 *func_003C24B0(s32 class, s32 vars_size);
extern f32 func_003824E0(f32 low, f32 high);
extern void func_003C7C38(u8 *moby);
extern s32 func_L01_004C85C8(u8 *moby, s32 a1, f32 x, f32 y, f32 z);
extern void func_L01_0035E598(u8 *pod);

/* agent_pod_spawn: the Agents of Doom's pod (class 0x1853) at pos with velocity, turned at
   random, letting its agents out after 250 frames (the US's 300). */
u8 *func_L01_0035DEC8(s128 *pos, s128 *velocity)
{
    u8 *pod = func_003C24B0(0x1853, 0x80);
    PodVars_0035DEC8 *vars;

    if (pod != 0) {
        pod[0x30] = 0xFF;
        *(u16 *)(pod + 0x32) = 0x1FF;
        pod[0x31] = 1;
        pod[0x20] = 0;
        vars = *(PodVars_0035DEC8 **)(pod + 0x68);
        *(s128 *)(pod + 0x10) = *pos;
        vars->velocity = *velocity;
        vars->landed = 0;
        vars->bounces = 25;
        vars->countdown = 250;
        /* any turn, -pi to pi, about each axis */
        *(f32 *)(pod + 0xF0) = func_003824E0(-3.1415927f, 3.1415927f);
        *(f32 *)(pod + 0xF4) = func_003824E0(-3.1415927f, 3.1415927f);
        *(f32 *)(pod + 0xF8) = func_003824E0(-3.1415927f, 3.1415927f);
        *(s32 *)(pod + 0xFC) = 0;
        /* 1.2 x its class's scale */
        *(f32 *)(pod + 0x2C) = *(f32 *)(*(u8 **)(pod + 0x24) + 0x24) * 1.2f;
        func_003C7C38(pod);
        vars->shadow = func_L01_004C85C8(pod, 0, 1.0f, 1.0f, 1.0f);
        vars->sound = 0x3A;
        func_L01_0035E598(pod);
    }
    return pod;
}
/* localdecomp:end func_L01_0035DEC8 */

/* localdecomp:start func_L01_0035E010 */
typedef struct { u8 pad[0x1C]; s32 count; u8 pad20[8]; f32 z; } Collision_0035E010;
extern Collision_0035E010 D_L01_001EAA00;

/* Flies an Agents of Doom pod for one frame. Landing in a liquid splashes and ends it; hitting
   something, running out of time or nearly stopping makes it let its agents out. */
void func_L01_0035E010(u8 *pod)
{
    extern void func_L01_004C8688(s32, void *, s32);
    extern void func_L01_004C7D40(void *, void *, f32);
    extern s32 func_L01_003FB640(void *, s32, void *, f32);
    extern u32 func_003D5630(void);
    extern u8 *func_L01_003016B0(void *, s32, f32, f32);
    extern f32 func_00382538(void);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_00382498(s32, s32);
    extern s32 func_00382468(s32);
    extern void func_L01_00468A68(void *, void *, s32, s32);
    extern void func_L01_004450F0(void *, s32, s32);
    extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
    extern s32 func_0038CAD0(void *);
    extern f32 func_0038CEA8(void *);
    vu0_v4 previous_position, splash_position, velocity;
    vu0_v4 *velocity_ptr;
    PodVars_0035DEC8 *vars;
    u8 *particle;
    u32 material;
    s32 i, life, kind;
    f32 angle, speed;
    previous_position = *(vu0_v4 *)(pod + 0x10);
    vars = *(PodVars_0035DEC8 **)(pod + 0x68);
    func_L01_004C8688(vars->shadow, vars, 0);
    func_L01_004C7D40(pod + 0x10, vars, 0.0044f);
    vec_add_ab(pod + 0x10, vars, pod + 0x10);
    if (func_L01_003FB640(pod + 0x10, 16, pod, 0.1f)) {
        material = func_003D5630();
        if (material < 2 || material == 11) {
            qzero(vars);
            vars->landed = 1;
            *(f32 *)((u8 *)vars + 8) = -0.030000001192092896f;
            splash_position.x = *(f32 *)(pod + 0x10);
            splash_position.y = *(f32 *)(pod + 0x14);
            splash_position.z = D_L01_001EAA00.z;
            particle = func_L01_003016B0(&splash_position, 3, 2.0f, 1.025f);
            if (particle) particle[0x23] = 0x70;
            velocity_ptr = &velocity;
            for (i = 0; i < 16; i++) {
                angle = func_00382538();
                speed = func_003824E0(0.0f, 0.06000000238418579f);
                velocity.x = func_0038D098(angle) * speed;
                velocity.y = func_0038D0B0(angle) * speed;
                velocity.z = func_003824E0(0.06000000238418579f, 0.1300000101327896f);
                life = func_00382498(90, 120);
                kind = func_00382468(2);
                func_L01_00468A68(&splash_position, velocity_ptr, kind, life);
            }
            func_L01_004450F0(pod, 1, -1);
        } else if (*(s32 *)((u8 *)&D_L01_001EAA00 + 0x1C) > 0) {
            func_L01_004450F0(pod, 2, -1);
        }
    } else if (func_003D3CB0(&previous_position, pod + 0x10, 16, pod, 0)) {
        if (func_003D5630() == 0 && *(f32 *)((u8 *)vars + 8) < 0.0f) {
            qzero(vars);
            vars->landed = 1;
            *(f32 *)((u8 *)vars + 8) = -0.030000001192092896f;
            splash_position.x = *(f32 *)(pod + 0x10);
            splash_position.y = *(f32 *)(pod + 0x14);
            splash_position.z = D_L01_001EAA00.z;
            particle = func_L01_003016B0(&splash_position, 3, 2.0f, 1.025f);
            if (particle) particle[0x23] = 0x70;
            velocity_ptr = &velocity;
            for (i = 0; i < 16; i++) {
                angle = func_00382538();
                speed = func_003824E0(0.0f, 0.06000000238418579f);
                velocity.x = func_0038D098(angle) * speed;
                velocity.y = func_0038D0B0(angle) * speed;
                velocity.z = func_003824E0(0.06000000238418579f, 0.1300000101327896f);
                life = func_00382498(90, 120);
                kind = func_00382468(2);
                func_L01_00468A68(&splash_position, velocity_ptr, kind, life);
            }
            func_L01_004450F0(pod, 1, -1);
        }
        if (D_L01_001EAA00.count > 0) func_L01_004450F0(pod, 2, -1);
    }
    if (func_0038CAD0(&vars->countdown) || func_0038CEA8(vars) < 0.010000000707805157f) {
        func_L01_004450F0(pod, 2, -1);
    }
}
/* localdecomp:end func_L01_0035E010 */
