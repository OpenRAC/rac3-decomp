#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* localdecomp:start func_L07_003E1A30 */
struct S_003E1CC0;
extern u8 *cuboids_annihilation_us;
extern u8 hero_position_us[];
extern u8 swivel_lamp_draw_callback_us[];
__asm__(".extern D_L07_001DF500, 4");
/* Update for a swiveling lamp or sensor head. With the hero in range it turns toward them within
   its yaw limits and pulses its color; otherwise it sweeps to random angles. */
void swivel_lamp_update_us(struct Moby *obj) {
    extern void swivel_lamp_init(struct S_003E1CC0 *);
    extern s32 game_mode_in_cutscene(void);
    extern f32 dist2_xy(void *,void *);
    extern f32 fast_atan2_us(f32,f32);
    extern f32 angle_sub_us(f32,f32);
    extern s32 timer_tick_short_us(void *);
    extern f32 rand_range_us(f32,f32);
    extern s32 rand_below_us(s32);
    extern f32 angle_wrap_us(f32);
    extern void angle_approach(f32,f32,f32,f32,f32 *,f32 *,s32);
    extern f32 fast_cos_us(f32);
    extern s32 colour_lerp_us(s32,s32,f32);
    extern void draw_callback2_add(u8 *,struct Moby *);
    struct SwivelLampVars *state;
    void *pos;
    f32 delta,phase;
    if(!obj->state) swivel_lamp_init((struct S_003E1CC0 *)obj);
    state=obj->pvar;
    if(state->cuboid_index!=-1) pos=cuboids_annihilation_us+(state->cuboid_index<<7)+0x30;
    else pos=&obj->position;
    if(game_mode_in_cutscene()) delta=0.0f;
    else if(dist2_xy(pos,hero_position_us)<state->unk_04*state->unk_04) {
        delta=angle_sub_us(fast_atan2_us(((struct Hero *)(hero_position_us-0x80))->pos.x-obj->position.x,((struct Hero *)(hero_position_us-0x80))->pos.y-obj->position.y),state->angle);
        if(delta>state->unk_08*DEG_TO_RAD(1.0f)) delta=state->unk_08*DEG_TO_RAD(1.0f);
        else if(delta<-(state->unk_0C*DEG_TO_RAD(1.0f))) delta=-(state->unk_0C*DEG_TO_RAD(1.0f));
        state->pulse+=0.0299999993f;
        if(state->pulse>=2.0f) state->pulse-=2.0f;
    } else {
        if(timer_tick_short_us(&state->timer)) {
            state->turn=rand_range_us(-state->unk_0C,state->unk_08)*DEG_TO_RAD(1.0f)*0.75f;
            state->timer=rand_below_us(60)+120;
        }
        state->pulse*=0.99000001f;
        delta=state->turn;
    }
    delta=angle_wrap_us(state->angle+delta+3.1415927f);
    angle_approach(delta,DEG_TO_RAD(0.75f) * NTSC_FRAME_TIME,DEG_TO_RAD(0.75f) * NTSC_FRAME_TIME,DEG_TO_RAD(45.0f) * NTSC_FRAME_TIME,&obj->rotation.z,(f32 *)state->top,0);
    phase=state->pulse;
#ifdef VERSION_KR
    phase=fast_cos_us((phase<=1.0f)==0 ? 2.0f-phase : phase);
#else
    phase=fast_cos_us(phase>1.0f ? 2.0f-phase : phase);
#endif
    obj->glow_color=colour_lerp_us(0x202020,0xFF0000FF,(1.0f-phase)*0.5f);
    if(obj->in_view) draw_callback2_add(swivel_lamp_draw_callback_us,obj);
}
/* localdecomp:end func_L07_003E1A30 */
