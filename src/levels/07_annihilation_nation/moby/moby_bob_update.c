#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

typedef struct MobyBobVars {
    f32 f0;
    f32 f4;
    f32 f8;
} MobyBobVars;
typedef struct BobbingMoby {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[4];
    u8 b20;
    u8 pad2[0x47];
    MobyBobVars *p68;
} BobbingMoby;

/* localdecomp:start func_L07_003E3770 */
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);

/* Bobs a moby up and down by up to 0.2 on a sine wave with a random phase and rate. */
void moby_bob_update(BobbingMoby *moby) {
    MobyBobVars *bob;
    f32 phase;

    bob = moby->p68;
    if (moby->b20 == 0) {
        ((s32 *)bob)[1] = 0;
        bob->f0 = rand_angle();
        bob->f8 = rand_range(0.04188790545f, 0.0837758109f);
        moby->b20 = 1;
    }
    moby->f18 = moby->f18 - bob->f4;
    phase = angle_add(bob->f0, bob->f8);
    bob->f0 = phase;
    bob->f4 = fast_sin(phase) * 0.2f;
    moby->f18 = moby->f18 + bob->f4;
}
/* localdecomp:end func_L07_003E3770 */

/* localdecomp:start func_L07_003E3820 */
struct QuickSelectOrbit;
typedef struct { u8 pad0[0x80]; f32 x,y; } HeroPositionXY;
extern u8 *annihilation_cuboids;
extern u8 hero_position[];
extern u8 D_L07_003E3B30[];
__asm__(".extern D_L07_001DF500, 4");
/* Update for a swiveling lamp or sensor head. With the hero in range it turns toward them within
   its yaw limits and pulses its color; otherwise it sweeps to random angles. */
void swivel_lamp_update(u8 *moby) {
    extern void swivel_lamp_init(struct QuickSelectOrbit *);
    extern s32 game_mode_in_cutscene(void);
    extern f32 dist2_xy(void *,void *);
    extern f32 fast_atan2(f32,f32);
    extern f32 angle_sub(f32,f32);
    extern s32 timer_tick_short(void *);
    extern f32 rand_range(f32,f32);
    extern s32 rand_below(s32);
    extern f32 angle_wrap_front(f32);
    extern void angle_approach(f32,f32,f32,f32,f32 *,f32 *,s32);
    extern f32 fast_cos(f32);
    extern s32 colour_lerp(s32,s32,f32);
    extern void draw_callback2_add(u8 *,u8 *);
    u8 *pvars;
    void *center;
    f32 turn,pulse;
    if(!moby[0x20]) swivel_lamp_init((struct QuickSelectOrbit *)moby);
    pvars=*(u8 **)(moby+0x68);
    if(*(s32 *)pvars!=-1) center=annihilation_cuboids+(*(s32 *)pvars<<7)+0x30;
    else center=moby+0x10;
    if(game_mode_in_cutscene()) turn=0.0f;
    else if(dist2_xy(center,hero_position)<*(f32 *)(pvars+4)**(f32 *)(pvars+4)) {
        turn=angle_sub(fast_atan2(((HeroPositionXY *)(hero_position-0x80))->x-*(f32 *)(moby+0x10),((HeroPositionXY *)(hero_position-0x80))->y-*(f32 *)(moby+0x14)),*(f32 *)(pvars+0x10));
        if(turn>*(f32 *)(pvars+8)*0.01745329238f) turn=*(f32 *)(pvars+8)*0.01745329238f;
        else if(turn<-(*(f32 *)(pvars+0xC)*0.01745329238f)) turn=-(*(f32 *)(pvars+0xC)*0.01745329238f);
        *(f32 *)(pvars+0x20)+=0.036000002175569534f;
        if(*(f32 *)(pvars+0x20)>=2.0f) *(f32 *)(pvars+0x20)-=2.0f;
    } else {
        if(timer_tick_short(pvars+0x1C)) {
            *(f32 *)(pvars+0x18)=rand_range(-*(f32 *)(pvars+0xC),*(f32 *)(pvars+8))*0.01745329238f*0.75f;
            *(s16 *)(pvars+0x1C)=rand_below(50)+100;
        }
        *(f32 *)(pvars+0x20)*=0.9880000352859497f;
        turn=*(f32 *)(pvars+0x18);
    }
    turn=angle_wrap_front(*(f32 *)(pvars+0x10)+turn+3.141592741f);
    angle_approach(turn,0.00031415928970091045f,0.00031415928970091045f,0.015707964f,(f32 *)(moby+0xF8),(f32 *)(pvars+0x14),0);
    pulse=*(f32 *)(pvars+0x20);
    pulse=fast_cos(pulse>1.0f ? 2.0f-pulse : pulse);
    *(s32 *)(moby+0x78)=colour_lerp(0x202020,0xFF0000FF,(1.0f-pulse)*0.5f);
    if(moby[0x31]) draw_callback2_add(D_L07_003E3B30,moby);
}
/* localdecomp:end func_L07_003E3820 */

/* localdecomp:start func_L07_003E3AB0 */
typedef struct SwivelLampClass {
    u8 pad0[0x24];
    f32 f24;
} SwivelLampClass;

typedef struct SwivelLampVars {
    u8 pad0[0x10];
    f32 f10;
    u8 pad1[0xA];
    u8 b1E;
} SwivelLampVars;

typedef struct QuickSelectOrbit {
    u8 pad0[0x24];
    SwivelLampClass *p24;
    u8 pad1[4];
    f32 f2C;
    u8 pad2[0x38];
    SwivelLampVars *p68;
    u8 pad3[0x8C];
    f32 fF8;
} QuickSelectOrbit;

extern void moby_set_state(void *, s32, s32);

/* Sets up the swivel head: optionally scales it to 0.65, records its rest yaw (facing plus pi)
   and enters state 1. */
void swivel_lamp_init(QuickSelectOrbit *moby) {
    SwivelLampVars *pvars;

    pvars = moby->p68;
    if (pvars->b1E != 0) {
        moby->f2C = moby->p24->f24 * 0.65f;
    }
    pvars->f10 = angle_add(moby->fF8, 3.14159274f);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L07_003E3AB0 */

/* localdecomp:start func_L07_003E3B30 */
#include "vu0.h"
extern vu0_v4 annihilation_camera[];
/* Draws a glow at joints 0 to 2 of the moby, stronger the more its facing lines up with the
   direction to the camera. */
void swivel_lamp_draw_glow(u8 *moby) {
    extern void vec_set_length(void *, void *, f32);
    extern f32 vec3_dot(void *, void *);
    extern void moby_point_position(void *, s32, void *);
    extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
    vu0_v4 to_camera, joint_position;
    f32 intensity;
    vec_sub_ab(&to_camera, moby + 0x10, &annihilation_camera[0]);
    vec_set_length(&to_camera, &to_camera, 1.0f);
    intensity = vec3_dot(&to_camera, (u8 *)annihilation_camera + 0x380);
    if (intensity > 0.0f) {
        moby_point_position(moby, 0, &joint_position);
        fx_billboard(&joint_position, 0x31, 0x40605050, 1, intensity * 0.6f, 0.08f, 0.0f);
        moby_point_position(moby, 1, &joint_position);
        fx_billboard(&joint_position, 0x31, 0x40605050, 1, intensity * 0.15f, 0.08f, 0.0f);
        moby_point_position(moby, 2, &joint_position);
        fx_billboard(&joint_position, 0x31, 0x40605050, 1, intensity * 0.2f, 0.08f, 0.0f);
    }
}
/* localdecomp:end func_L07_003E3B30 */
