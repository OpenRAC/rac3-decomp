#include "common.h"

/* localdecomp:start func_L01_00373438 */
/* Level 1's copy of func_L39_00565860's routine: colour from a global, no size factor. */
#include "vu0.h"

typedef struct {
    f32 u, v;
} UV_00373438;

typedef struct {
    vu0_v4 v[4];
    s32 col[4];
    UV_00373438 uv[4];
    unsigned long l70, tag, l80, l88;
} S_00373438;

extern f32 func_L01_00443A18(f32, f32);
extern unsigned long func_00389598(s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_003D2DA0(void *, void *, s32);
extern vu0_v4 D_L01_001E29C0;
extern f32 D_L01_001DD9E8[] __attribute__((section(".sdata")));
extern f32 D_L01_001DD9EC[] __attribute__((section(".sdata")));
extern s32 D_L01_001DD9D8;
__asm__(".extern D_L01_001DD9D8, 4");
extern s32 D_L01_001DD9E0;
__asm__(".extern D_L01_001DD9E0, 4");

/* Draws a pulse as two camera-facing textured beams between the points at pvars+0 and
   pvars+0x10, a wide one in a global color and a narrow grey one, with random width that shrinks
   after 32 frames. */
void func_L01_00373438(u8 *pulse, vu0_v4 unused)
{
    u8 *vars = *(u8 **)(pulse + 0x68);
    S_00373438 quad;
    vu0_v4 tail_side, head_side, beam_axis, t, corner;
    f32 width_scale = 0.65f;
    f32 age;
    s32 i, color;
    s32 j;

    age = *(f32 *)(vars + 0x38);
    if (age > 32.0f) {
        width_scale = (1.0f - (age - 32.0f) / 6.0f) * width_scale;
        if (width_scale < 0.001f)
            width_scale = 0.001f;
    }

    vec_sub_ba(&beam_axis, vars, vars + 0x10);
    vec_sub_ba(&tail_side, vars, &D_L01_001E29C0);
    vec_sub_ba(&head_side, vars + 0x10, &D_L01_001E29C0);
    func_0038CE90(&tail_side, &tail_side, &beam_axis);
    func_0038CF68(&tail_side, &tail_side, (func_L01_00443A18(0.1f, 0.3f) + 0.65f) * width_scale);
    func_0038CE90(&head_side, &head_side, &beam_axis);
    func_0038CF68(&head_side, &head_side, (func_L01_00443A18(0.1f, 0.3f) + 0.65f) * width_scale);
    quad.tag = func_00389598(0x3E);
    quad.l80 = 0xFF9000000260UL;
    quad.l70 = 0;
    quad.l88 = ((unsigned long)D_L01_001DD9D8 << 32) | 0x48;
    color = D_L01_001DD9E0;
    quad.col[3] = color;
    quad.col[2] = color;
    quad.col[1] = color;
    quad.col[0] = color;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u = D_L01_001DD9E8[2 * i];
        quad.uv[i].v = D_L01_001DD9EC[2 * i];
    }
    vec_sub_ba(&corner, vars, &tail_side);
    quad.v[0] = t = corner;
    vec_add_ba(&corner, vars, &tail_side);
    quad.v[1] = t = corner;
    vec_sub_ba(&corner, vars + 0x10, &head_side);
    quad.v[2] = t = corner;
    vec_add_ba(&corner, vars + 0x10, &head_side);
    quad.v[3] = t = corner;
    func_003D2DA0(&quad, 0, 0);

    vec_sub_ba(&beam_axis, vars, vars + 0x10);
    vec_sub_ba(&tail_side, vars, &D_L01_001E29C0);
    vec_sub_ba(&head_side, vars + 0x10, &D_L01_001E29C0);
    func_0038CE90(&tail_side, &tail_side, &beam_axis);
    func_0038CF68(&tail_side, &tail_side, (func_L01_00443A18(0.05f, 0.15f) + 0.325f) * width_scale);
    func_0038CE90(&head_side, &head_side, &beam_axis);
    func_0038CF68(&head_side, &head_side, (func_L01_00443A18(0.05f, 0.15f) + 0.325f) * width_scale);
    quad.tag = func_00389598(0x3F);
    quad.l80 = 0xFF9000000260UL;
    quad.l70 = 0;
    quad.l88 = ((unsigned long)D_L01_001DD9D8 << 32) | 0x48;
    quad.col[3] = 0x60DDDDDD;
    quad.col[2] = 0x60DDDDDD;
    quad.col[1] = 0x60DDDDDD;
    quad.col[0] = 0x60DDDDDD;
    for (j = 0; j < 4; j++) {
        quad.uv[j].u = D_L01_001DD9E8[2 * j];
        quad.uv[j].v = D_L01_001DD9EC[2 * j];
    }
    vec_sub_ba(&corner, vars, &tail_side);
    quad.v[0] = t = corner;
    vec_add_ba(&corner, vars, &tail_side);
    quad.v[1] = t = corner;
    vec_sub_ba(&corner, vars + 0x10, &head_side);
    quad.v[2] = t = corner;
    vec_add_ab(&corner, vars + 0x10, &head_side);
    quad.v[3] = t = corner;
    func_003D2DA0(&quad, 0, 0);
}
/* localdecomp:end func_L01_00373438 */

/* localdecomp:start func_L01_003738E0 */
/* Spawns the explosion effect of an Ultrashield pulse hit at `position`. */
void func_L01_003738E0(void *position)
{
    extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32,
        f32, f32, f32, f32,
        s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    func_L01_003303B8(position, 0, 5, 0, 5, 5, 0, 0,
        0.4f, 0.0f, 0.0f, 0.0f,
        0, 0, 0, 0, 0, 0, 0x10000, 0,
        0x00F78E38, 0x00F76300, 0x00FF7F40, 0x00FF2000,
        0x00FF8F00, 0x00FF6430, 0x7FFFA060, 0x28FF0000, 0x00FF6430, 0);
}
/* localdecomp:end func_L01_003738E0 */

/* localdecomp:start func_L01_003739B8 */
/* Does nothing. */
void func_L01_003739B8(void) {

}
/* localdecomp:end func_L01_003739B8 */

/* localdecomp:start func_L01_003739C0 */
typedef int Q_003739C0 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003739C0;
typedef struct {
    u8 pad0[0xBD8];
    u8 *target_now;
    u8 padBDC[0x1210 - 0xBDC];
    s32 fire_button;
    u8 pad1214[0x1430 - 0x1214];
    u8 *lockon;
    u8 pad1434[0x16B0 - 0x1434];
    s32 cam_mode;
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 pulse;
    s32 alpha;
    u8 pad16DC[0x25C0 - 0x16DC];
    u8 *moby;
    s32 state;
    u8 pad25C8[0x25E9 - 0x25C8];
    u8 firing;
} H_003739C0;
extern H_003739C0 D_001A4BE0;
extern u8 D_001425C0[];
extern u8 D_00142A60[];
extern u8 D_L01_002C5600[][240];
extern u8 *D_001D52FC;
extern s32 D_L01_001E1D30;
extern s32 D_L01_001E1D34;
extern s32 D_L01_001E1D50;
extern u8 D_L01_001DDA10[] __attribute__((section(".sdata")));
extern u8 D_L01_001DDA20[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDA10, 8");
__asm__(".extern D_L01_001DDA20, 8");
extern V_003739C0 D_L01_001E29E0;
extern u8 D_L01_002B3A40[];
/* Update for the Rift Inducer: tracks the lock-on or aim-assist target, spawns a rift when fire
   is pressed and the cooldown is over (sound 1; sound 5 without ammo) and manages its rumble. */
void func_L01_003739C0(u8 *moby)
{
    extern void func_L01_005003D0(s32,s32);
    extern s32 func_0038CAD0(void *);
    extern void func_0038D000(void *,void *,void *);
    extern void func_0038CF68(void *,void *,f32);
    extern u8 *func_L01_00450BB0(void *,void *,f32,f32,f32,f32,f32,s32);
    extern u8 *func_00382348(void *);
    extern void func_0038CE20(void *,void *,f32);
    extern s32 func_L01_004CB1F0(f32,f32);
    extern void func_L01_003F6F20(s32,void *,s32,s32,s32,s32,s32,f32,f32,f32,f32,f32,f32,f32);
    extern s32 func_L01_005118D0(s32,s32);
    extern void func_L01_004EA7D8(s32);
    extern s32 func_L01_003F2058(void *,s32);
    extern f32 func_003824E0(f32,f32);
    extern s32 func_003A52A0(s32,s32,void *);
    extern s32 func_L01_00374790(void *,void *,void *,f32);
    extern void func_L01_00404A10(void (*)(u8 *),void *);
    extern void func_L01_00374630(u8 *);
    extern void func_L01_00373F78(u8 *);
    extern void func_L01_004EAA80(void);
    extern s32 func_L01_005119E0(s32);
    extern void func_L01_003F2278(s32,s32);
    extern s32 func_L01_003F1FC0(s32,s32);
    V_003739C0 muzzle_pos,rift_velocity;
    u8 *vars=*(u8 **)(moby+0x68);
    u8 *target,*record;
    u8 level;
    u8 *weapon;
    u8 *level_row;
    u8 *tier_row;
    u8 *muzzle_out;
    if(moby[0x20]==0) {
        moby[0x30]=255;
        D_L01_001E1D34=0;
        *(s32 *)(vars+0x58)=-1;
        moby[0x20]=1;
    }
    if(D_001A4BE0.state==1) func_L01_005003D0(29,1);
    weapon=D_L01_002C5600[D_001425C0[0x5F]];
    if(weapon[1]>=2)D_00142A60[0x5F]|=32;
    if(D_001A4BE0.lockon)D_001A4BE0.target_now=D_001A4BE0.lockon;
    func_0038CAD0(&D_L01_001E1D30);
    level_row=D_L01_002C5600[D_001425C0[0x5F]];
    level=level_row[1];
    if(level==3)*(s16 *)(moby+0x7C)=7;
    if(level==2)*(s16 *)(moby+0x7C)=3;
    else if(level==1)*(s16 *)(moby+0x7C)=1;
    tier_row=D_L01_002C5600[D_001425C0[0x5F]];
    if(tier_row[1]>=4)
        func_0038D000(&muzzle_pos,D_L01_001DDA10,moby+0xC0);
    else func_0038D000(&muzzle_pos,D_L01_001DDA20,moby+0xC0);
    vec_add_ab(&muzzle_pos, &muzzle_pos, moby + 0x10);
    muzzle_out=vars+0x10;
    *(Q_003739C0 *)muzzle_out=*(Q_003739C0 *)&muzzle_pos;
    func_0038CF68(vars+0x40,moby+0xD0,-20.0f);
    func_0038CF68(vars+0x30,moby+0xD0,-20.0f);
    func_0038CF68(vars+0x30,vars+0x30,1.0f);
    if(D_001A4BE0.lockon)target=D_001A4BE0.target_now;
    else target=func_L01_00450BB0(vars+0x10,vars+0x30,0.034906585f,0.034906585f,35.0f,0.05235988f,0.05235988f,1);
    if(target) {
        *(Q_003739C0 *)&rift_velocity=*(Q_003739C0 *)(target+16);
        record=func_00382348(target);
        if(record) {
            func_0038CE20(&rift_velocity,target+0xE0,*(f32 *)(record+16));
            vec_add_ba(&rift_velocity, &rift_velocity, target + 0x10);
        }
    }
    if(D_001A4BE0.state==29) {
        func_0038CF68(vars+0x30,&D_L01_001E29E0,20.0f);
        vec_add_ab(vars, vars + 0x30, &muzzle_pos);
        func_L01_003F6F20(0,moby,func_L01_004CB1F0(1.0f,150.0f),0,33,-1,4,0.8f,0.0f,90.0f,0.5f,0.5f,40.0f,40.0f);
    } else {
        D_001A4BE0.pulse=0;
        D_001A4BE0.alpha=0;
        func_0038CF68(vars+0x30,D_001A4BE0.moby+0xC0,20.0f);
        vec_add_ab(vars, vars + 0x30, &muzzle_pos);
    }
    if((*(s32 *)(D_001D52FC+0x1A4)&D_001A4BE0.fire_button) ||
       ((*(s32 *)(D_001D52FC+0x1A0)&8) && D_001A4BE0.state==29)) {
        D_L01_001E1D34++;
        *(s32 *)(vars+0x54)=17;
        if(D_L01_001E1D30<=0) {
            if(func_L01_005118D0(-1,1)) {
                D_L01_001E1D50=1;
                func_L01_004EA7D8(-1);
                *(s32 *)(vars+0x58)=func_L01_003F2058(D_L01_002B3A40,0);
                func_0038CF68(&rift_velocity,vars+0x30,func_003824E0(60.0f,80.0f)*0.020000001f);
                func_003A52A0(1,0,moby);
                if(D_001A4BE0.cam_mode)
                    func_0038CF68(&rift_velocity,&D_L01_001E29E0,func_003824E0(60.0f,80.0f)*0.020000001f);
                func_L01_00374790(moby,vars+0x10,&rift_velocity,0.5f);
                D_L01_001E1D30=25;
                func_L01_00404A10(func_L01_00374630,moby);
                func_L01_00373F78(moby);
            } else if((*(s32 *)(D_001D52FC+0x1A4)&D_001A4BE0.fire_button) || D_L01_001E1D50==1) {
                func_003A52A0(5,0,moby);
                D_L01_001E1D50=0;
            }
        }
    } else {
        func_L01_004EAA80();
        if(*(s32 *)(vars+0x54)<=0)D_L01_001E1D34=0;
    }
    if(!(*(s32 *)(D_001D52FC+0x1A0)&D_001A4BE0.fire_button) || !func_L01_005119E0(-1) || !D_001A4BE0.firing) {
        if(*(s32 *)(vars+0x58)<0)return;
        func_L01_003F2278(*(s32 *)(vars+0x58),0);
        *(s32 *)(vars+0x58)=-1;
    }
    if(*(s32 *)(vars+0x58)>0 && !func_L01_003F1FC0(*(s32 *)(vars+0x58)-1,0))
        *(s32 *)(vars+0x58)=-1;
}
/* localdecomp:end func_L01_003739C0 */

/* localdecomp:start func_L01_00373F78 */
typedef struct { u8 p[0xD4]; u8 *a; u8 pad[0x16C - 0xD8]; u8 *b; } S_00373F78;
extern s32 D_L01_001DDA44;
__asm__(".extern D_L01_001DDA44, 4");
extern S_00373F78 D_L01_00221098;
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
extern vu0_v4 D_001A52A0[];
/* Rift Inducer firing spray: twelve pairs of still flames down a column from above the gun, then
   25 fire streaks in a fan. */
void func_L01_00373F78(u8 *moby) {
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern s32 func_00382468(s32);
    extern s32 func_00382498(s32, s32);
    extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_0038D890(void *, void *, void *, f32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern u8 *func_L01_004660F8(void *, void *);
    extern void func_003C4840(void *, void *, f32);
    extern void func_0038D850(void *, void *, void *);
    vu0_v4 pos;
    vu0_v4 offset;
    vu0_v4 step;
    vu0_v4 point;
    vu0_v4 spin_quat;
    vu0_v4 spray_dir;
    vu0_v4 axis;
    vu0_v4 streak_velocity;
    f32 spread, size, angle;
    s32 i = 0, j = 0, roll;
    u8 *streak;
    u8 *flame_a, *flame_b;

    pos = *(vu0_v4 *)(*(u8 **)(moby + 0x68) + 0x10);
    func_0038CE20(&offset, moby + 0xD0, -0.15f);
    vec_add_ba(&pos, &pos, &offset);
    func_0038CE20(&step, moby + 0xE0, 0.3f);
    vec_add_ab(&pos, &pos, &step);
    func_0038CE20(&step, moby + 0xE0, -0.033333335f);
    if (D_L01_001DDA44) {
        size = 0.4f;
        spread = 0.3f;
    } else {
        size = 0.175f;
        spread = 0.1f;
    }
    for (i = 0; i < 12; i++) {
        point.x = pos.x + func_L01_00443A18(0.0f, spread);
        point.y = pos.y + func_L01_00443A18(0.0f, spread);
        point.z = pos.z + func_L01_00443A18(0.0f, spread);
        roll = func_00382468(255);
        flame_a = func_L01_0046FB40(&point, D_L01_001D66B0, (func_00382498(7, 12) * 5 + 2) / 6, 0x808080, roll,
                                  127, 127, size * 210000.0f, size * 210000.0f, 0.0f, 1);
        if (flame_a) flame_a[2] = D_L01_00221098.b[1];
        flame_b = func_L01_0046FB40(&pos, D_L01_001D66B0, (func_00382498(7, 12) * 5 + 2) / 6, 0x203080, roll,
                                   16, 16, 472500.0f, 472500.0f, 0.0f, 1);
        if (flame_b) flame_b[2] = D_L01_00221098.a[0];
        vec_add_ab(&pos, &pos, &step);
    }
    point = pos;
    *(vu0_q *)&axis = 0;
    axis.x = 0.3f;
    axis.y = -1.0f;
    axis.w = 1.0f;
    func_0038D890(&axis, D_001A52A0, D_001A52A0 + 1, 0.34906584f);
    spray_dir = axis;
    angle = 0.0f;
    for (j = 0; j < 25; j++) {
        angle = func_0038DAB8(angle, func_003824E0(0.0f, 0.62831855f));
        func_0038CE20(&streak_velocity, &spray_dir, func_003824E0(0.120000005f, 0.36f));
        streak = func_L01_004660F8(&point, &streak_velocity);
        if (streak) {
            u8 *p = streak + 0x30;
            func_0038CE20(&streak_velocity, &spray_dir, 0.75f);
            vec_add_ab(streak + 0x10, &point, &streak_velocity);
            *(vu0_v4 *)(streak + 0x20) = point;
            *(f32 *)(p + 0xC) = 2.0f;
            *(f32 *)(streak + 0x1C) = 0.05f;
            *(f32 *)(streak + 0x2C) = 0.5f;
            *(u32 *)(streak + 4) = 0x507F7F7F;
            *(u32 *)(streak + 0xC) = 0x507F7FFF;
        }
        if (fabs_asm(angle) > 0.00001f) {
            func_003C4840(&spin_quat, D_001A52A0, angle);
            func_0038D850(&spray_dir, &axis, &spin_quat);
        }
    }
}
/* localdecomp:end func_L01_00373F78 */
