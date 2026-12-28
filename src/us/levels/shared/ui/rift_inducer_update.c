#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_ui.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/pad.h"

/* localdecomp:start func_L01_00372990 */
extern struct Hero hero_us;
extern u8 item_weapon_rows_us[];
extern u8 item_flags_us[];
extern u8 weapon_table_l01_us[][240];
extern struct Pad *hero_pad_us;
extern s32 rift_inducer_cooldown_us;
extern s32 rift_inducer_fire_count_us;
extern s32 D_L01_001E1DD0_00372990;
extern u8 rift_inducer_muzzle_offset_upgraded_us[] __attribute__((section(".sdata")));
extern u8 rift_inducer_muzzle_offset_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDA50, 8");
__asm__(".extern D_L01_001DDA60, 8");
extern vu0_v4 camera_forward_us;
extern u8 D_L01_002B3AC0_00372990[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 scale;
} RiftInducerUpdateData;


/* Update for the Rift Inducer: tracks the lock-on or aim-assist target, spawns a rift when fire
   is pressed and the cooldown is over (sound 1; sound 5 without ammo) and manages its rumble. */
void rift_inducer_update_us(struct Moby *obj)
{
    extern void func_L01_004FC518_00372990(s32,s32);
    extern s32 timer_tick_us(void *);
    extern void vec_rotate_by_matrix_us(void *,void *,void *);
    extern void vec_set_length_us(void *,void *,f32);
    extern u8 *gun_target(void *,void *,f32,f32,f32,f32,f32,s32);
    extern u8 *moby_damage_record_us(void *);
    extern void vec_scale_us(void *,void *,f32);
    extern s32 crosshair_colour_us(f32,f32);
    extern void reticle_marker_add(s32,void *,s32,s32,s32,s32,s32,f32,f32,f32,f32,f32,f32,f32);
    extern s32 ammo_use(s32,s32);
    extern void hero_fire_anim_us(s32);
    extern s32 rumble_start(void *,s32);
    extern f32 rand_range_us(f32,f32);
    extern s32 moby_play_sound_us(s32,s32,void *);
    extern s32 rift_spawn(void *,void *,void *,f32);
    extern void draw_callback_add(void (*)(u8 *),void *);
    extern void rift_fire_flash_draw(u8 *);
    extern void rift_fire_sparkles_us(struct Moby *);
    extern void hero_fire_stop(void);
    extern s32 ammo_get(s32);
    extern void rumble_stop(s32,s32);
    extern s32 rumble_step_active(s32,s32);
    vu0_v4 pos,delta;
    struct RiftInducerVars *p=obj->pvar;
    u8 *target;
    RiftInducerUpdateData *data;
    u8 category;
    u8 *weapon;
    u8 *kind;
    u8 *tier;
    u8 *dst;
    if(obj->state==0) {
        obj->update_dist=255;
        rift_inducer_fire_count_us=0;
        p->unk_58=-1;
        obj->state=1;
    }
    if(hero_us.state==1) func_L01_004FC518_00372990(29,1);
    weapon=weapon_table_l01_us[item_weapon_rows_us[0x5F]];
    if(weapon[1]>=2)item_flags_us[0x5F]|=32;
    if(hero_us.lockon_target)hero_us.aimed_target=hero_us.lockon_target;
    timer_tick_us(&rift_inducer_cooldown_us);
    kind=weapon_table_l01_us[item_weapon_rows_us[0x5F]];
    category=kind[1];
    if(category==3)obj->bangles=7;
    if(category==2)obj->bangles=3;
    else if(category==1)obj->bangles=1;
    tier=weapon_table_l01_us[item_weapon_rows_us[0x5F]];
    if(tier[1]>=4)
        vec_rotate_by_matrix_us(&pos,rift_inducer_muzzle_offset_upgraded_us,obj->matrix);
    else vec_rotate_by_matrix_us(&pos,rift_inducer_muzzle_offset_us,obj->matrix);
    vec_add_ab(&pos, &pos, &obj->position);
    dst=&p->from;
    *(vu0_q *)dst=*(vu0_q *)&pos;
    vec_set_length_us(&p->unk_40,&obj->matrix[1],-20.0f);
    vec_set_length_us(&p->aim,&obj->matrix[1],-20.0f);
    vec_set_length_us(&p->aim,&p->aim,1.0f);
    if(hero_us.lockon_target)target=hero_us.aimed_target;
    else target=gun_target(&p->from,&p->aim,DEG_TO_RAD(2.0f),DEG_TO_RAD(2.0f),35.0f,DEG_TO_RAD(3.0f),DEG_TO_RAD(3.0f),1);
    if(target) {
        *(vu0_q *)&delta=*(vu0_q *)&((struct Moby *)target)->position;
        data=moby_damage_record_us(target);
        if(data) {
            vec_scale_us(&delta,target+0xE0,data->scale);
            vec_add_ba(&delta, &delta, target + 0x10);
        }
    }
    if(hero_us.state==29) {
        vec_set_length_us(&p->aim,&camera_forward_us,20.0f);
        vec_add_ab(p, &p->aim, &pos);
        reticle_marker_add(0,obj,crosshair_colour_us(1.0f,150.0f),0,33,-1,4,0.8f,0.0f,90.0f,0.5f,0.5f,40.0f,40.0f);
    } else {
        hero_us.crosshair_phase=0;
        hero_us.crosshair_alpha=0;
        vec_set_length_us(&p->aim,hero_us.body_moby->matrix,20.0f);
        vec_add_ab(p, &p->aim, &pos);
    }
    if((hero_pad_us->pressed&hero_us.item_slots[0].fire_button) ||
       ((hero_pad_us->held&8) && hero_us.state==29)) {
        rift_inducer_fire_count_us++;
        *(s32 *)&p->unk_54=20;
        if(rift_inducer_cooldown_us<=0) {
            if(ammo_use(-1,1)) {
                D_L01_001E1DD0_00372990=1;
                hero_fire_anim_us(-1);
                p->unk_58=rumble_start(D_L01_002B3AC0_00372990,0);
                vec_set_length_us(&delta,&p->aim,rand_range_us(60.0f,80.0f)*NTSC_FRAME_TIME);
                moby_play_sound_us(1,0,obj);
                if(hero_us.look_cam_mode)
                    vec_set_length_us(&delta,&camera_forward_us,rand_range_us(60.0f,80.0f)*NTSC_FRAME_TIME);
                rift_spawn(obj,&p->from,&delta,0.5f);
                rift_inducer_cooldown_us=30;
                draw_callback_add(rift_fire_flash_draw,obj);
                rift_fire_sparkles_us(obj);
            } else if((hero_pad_us->pressed&hero_us.item_slots[0].fire_button) || D_L01_001E1DD0_00372990==1) {
                moby_play_sound_us(5,0,obj);
                D_L01_001E1DD0_00372990=0;
            }
        }
    } else {
        hero_fire_stop();
        if(p->unk_54<=0)rift_inducer_fire_count_us=0;
    }
    if(!(hero_pad_us->held&hero_us.item_slots[0].fire_button) || !ammo_get(-1) || !hero_us.firing) {
        if(p->unk_58<0)return;
        rumble_stop(p->unk_58,0);
        p->unk_58=-1;
    }
    if(p->unk_58>0 && !rumble_step_active(p->unk_58-1,0))
        p->unk_58=-1;
}
/* localdecomp:end func_L01_00372990 */
