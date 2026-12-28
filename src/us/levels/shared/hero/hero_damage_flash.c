#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/hero_types.h"

extern struct Hero hero_us;
extern void joint_layer_hook(struct Moby *moby, s32 joint, JointTurn *lid);
extern u8 cheat_big_clank_us;

/* localdecomp:start func_L01_004DEBC0 */
#include "vu0.h"
extern JointTurn D_L01_001E14A0_004DEBC0[] __attribute__((section(".sdata")));
extern JointTurn D_L01_001E14E0_004DEBC0[] __attribute__((section(".sdata")));
extern f32 big_clank_scale_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DBD7C, 4");
extern s32 D_L01_001DBFE8_004DEBC0;
__asm__(".extern D_L01_001DBFE8_004DEBC0, 4");
extern s32 hero_pulse_red_us;
__asm__(".extern D_L01_001DBFEC, 4");
extern s32 hero_pulse_green_us;
__asm__(".extern D_L01_001DBFF0, 4");
extern s32 hero_pulse_blue_us;
__asm__(".extern D_L01_001DBFF4, 4");
extern s32 hero_pulse_alpha_us;
__asm__(".extern D_L01_001DBFF8, 4");
extern s32 hero_pulse_wave_red_us;
__asm__(".extern D_L01_001DBFFC, 4");
extern s32 hero_pulse_wave_green_us;
__asm__(".extern D_L01_001DC000, 4");
extern s32 hero_pulse_wave_blue_us;
__asm__(".extern D_L01_001DC004, 4");
/* Per-frame effects for one of the hero's mobys, by class: pulses its color toward red-green-blue
   targets (tuned values while the hero halfword +0x20E is set), queues a small glow at one of its
   points for some classes, and with the big Clank cheat on hooks a joint layer once and sets its
   scale. */
void hero_moby_effects_us(struct Moby *obj) {
    extern void moby_color_pulse_us(struct Moby *,s32,s32,s32,s32,s32,s32,s32,s32);
    extern void moby_point_position_us(struct Moby *,s32,vu0_q *);
    extern f32 angle_add_us(f32,f32);
    extern f32 fast_sin_us(f32);
    extern void hero_glow_queue_add(vu0_q *,s32,f32,f32);
    extern void joint_layer_hook(struct Moby *,s32,JointTurn *);
    union { vu0_q q; f32 f[4]; } point;
    JointTurn *lid;
    s32 cls;
    obj->mode_flags |= 0x10;
    if ((*(HeroGlowPhase *)&(*(struct Hero *)&hero_us)).mode) {
        moby_color_pulse_us(obj,hero_pulse_red_us,hero_pulse_green_us,hero_pulse_blue_us,hero_pulse_alpha_us,hero_pulse_wave_red_us,hero_pulse_wave_green_us,hero_pulse_wave_blue_us,D_L01_001DBFE8_004DEBC0);
    } else {
        moby_color_pulse_us(obj,0x38,0x88,0x40,0x80,0x18,0x3C,0x18,0x64);
    }
    if (obj->oclass==0x1159 || obj->oclass==0x19C9) {
        moby_point_position_us(obj,6,&point.q);
        if (fabs_asm(obj->position.z-point.f[2])>2.0f) {
            hero_glow_queue_add(&point.q,0x200000C0,0.25f,0.15f);
        }
    } else if (obj->oclass==0x57) {
        moby_point_position_us(obj,7,&point.q);
        hero_us.hand_history[13][0].z=angle_add_us(hero_us.hand_history[13][0].z,DEG_TO_RAD(230.0f) * NTSC_FRAME_TIME);
        hero_glow_queue_add(&point.q,(((s32)((fast_sin_us(hero_us.hand_history[13][0].z)*0.5f+0.5f)*13.0f)+0x17)<<24)|0xC0,0.04f,0.07f);
    } else if (obj->oclass==10 || obj->oclass==0x1F6B) {
        moby_point_position_us(obj,1,&point.q);
        hero_us.hand_history[13][0].z=angle_add_us(hero_us.hand_history[13][0].z,DEG_TO_RAD(230.0f) * NTSC_FRAME_TIME);
        hero_glow_queue_add(&point.q,(((s32)((fast_sin_us(hero_us.hand_history[13][0].z)*0.5f+0.5f)*13.0f)+0x17)<<24)|0xC0,0.04f,0.07f);
    }
    cls=obj->oclass;
    lid=D_L01_001E14A0_004DEBC0;
    if (cls==0x27D) lid=D_L01_001E14E0_004DEBC0;
    if (cheat_big_clank_us && !lid->active) {
        if (cls==0x27D) {
            joint_layer_hook(obj,1,lid);
        } else {
            joint_layer_hook(obj,cls==0x57 ? 5:2,lid);
        }
        { f32 angle = big_clank_scale_us;
        ((vu0_v4 *) &lid->b)->x=angle;
        ((vu0_v4 *) &lid->b)->y=angle;
        ((vu0_v4 *) &lid->b)->z=angle; }
    }
}
/* localdecomp:end func_L01_004DEBC0 */
