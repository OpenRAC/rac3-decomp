#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003739C0 (src/levels/shared/L01_00373438.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00372990 */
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
} RiftInducerHero;
extern RiftInducerHero hero_us;
extern u8 item_weapon_rows_us[];
extern u8 item_flags_us[];
extern u8 weapon_table_l01_us[][240];
extern u8 *hero_pad_us;
extern s32 rift_inducer_cooldown_us;
extern s32 rift_inducer_fire_count_us;
extern s32 D_L01_001E1DD0_00372990;
extern u8 rift_inducer_muzzle_offset_upgraded_us[] __attribute__((section(".sdata")));
extern u8 rift_inducer_muzzle_offset_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDA50, 8");
__asm__(".extern D_L01_001DDA60, 8");
extern V_003739C0 camera_forward_us;
extern u8 D_L01_002B3AC0_00372990[];
void rift_inducer_update_us(u8 *obj)
{
    extern void func_L01_004FC518_00372990(s32,s32);
    extern s32 func_00388398(void *);
    extern void func_003888C8(void *,void *,void *);
    extern void func_00388830(void *,void *,f32);
    extern u8 *gun_target(void *,void *,f32,f32,f32,f32,f32,s32);
    extern u8 *func_0037E0B8(void *);
    extern void func_003886E8(void *,void *,f32);
    extern s32 crosshair_colour_us(f32,f32);
    extern void reticle_marker_add(s32,void *,s32,s32,s32,s32,s32,f32,f32,f32,f32,f32,f32,f32);
    extern s32 ammo_use(s32,s32);
    extern void hero_fire_anim_us(s32);
    extern s32 rumble_start(void *,s32);
    extern f32 func_0037E250(f32,f32);
    extern s32 func_0039FE80(s32,s32,void *);
    extern s32 rift_spawn(void *,void *,void *,f32);
    extern void draw_callback_add(void (*)(u8 *),void *);
    extern void rift_fire_flash_draw(u8 *);
    extern void rift_fire_sparkles_us(u8 *);
    extern void hero_fire_stop(void);
    extern s32 ammo_get(s32);
    extern void rumble_stop(s32,s32);
    extern s32 rumble_step_active(s32,s32);
    V_003739C0 pos,delta;
    u8 *p=*(u8 **)(obj+0x68);
    u8 *target,*data;
    u8 category;
    u8 *weapon;
    u8 *kind;
    u8 *tier;
    u8 *dst;
    if(obj[0x20]==0) {
        obj[0x30]=255;
        rift_inducer_fire_count_us=0;
        *(s32 *)(p+0x58)=-1;
        obj[0x20]=1;
    }
    if(hero_us.state==1) func_L01_004FC518_00372990(29,1);
    weapon=weapon_table_l01_us[item_weapon_rows_us[0x5F]];
    if(weapon[1]>=2)item_flags_us[0x5F]|=32;
    if(hero_us.lockon)hero_us.target_now=hero_us.lockon;
    func_00388398(&rift_inducer_cooldown_us);
    kind=weapon_table_l01_us[item_weapon_rows_us[0x5F]];
    category=kind[1];
    if(category==3)*(s16 *)(obj+0x7C)=7;
    if(category==2)*(s16 *)(obj+0x7C)=3;
    else if(category==1)*(s16 *)(obj+0x7C)=1;
    tier=weapon_table_l01_us[item_weapon_rows_us[0x5F]];
    if(tier[1]>=4)
        func_003888C8(&pos,rift_inducer_muzzle_offset_upgraded_us,obj+0xC0);
    else func_003888C8(&pos,rift_inducer_muzzle_offset_us,obj+0xC0);
    vec_add_ab(&pos, &pos, obj + 0x10);
    dst=p+0x10;
    *(Q_003739C0 *)dst=*(Q_003739C0 *)&pos;
    func_00388830(p+0x40,obj+0xD0,-20.0f);
    func_00388830(p+0x30,obj+0xD0,-20.0f);
    func_00388830(p+0x30,p+0x30,1.0f);
    if(hero_us.lockon)target=hero_us.target_now;
    else target=gun_target(p+0x10,p+0x30,0.034906585f,0.034906585f,35.0f,0.05235988f,0.05235988f,1);
    if(target) {
        *(Q_003739C0 *)&delta=*(Q_003739C0 *)(target+16);
        data=func_0037E0B8(target);
        if(data) {
            func_003886E8(&delta,target+0xE0,*(f32 *)(data+16));
            vec_add_ba(&delta, &delta, target + 0x10);
        }
    }
    if(hero_us.state==29) {
        func_00388830(p+0x30,&camera_forward_us,20.0f);
        vec_add_ab(p, p + 0x30, &pos);
        reticle_marker_add(0,obj,crosshair_colour_us(1.0f,150.0f),0,33,-1,4,0.8f,0.0f,90.0f,0.5f,0.5f,40.0f,40.0f);
    } else {
        hero_us.pulse=0;
        hero_us.alpha=0;
        func_00388830(p+0x30,hero_us.moby+0xC0,20.0f);
        vec_add_ab(p, p + 0x30, &pos);
    }
    if((*(s32 *)(hero_pad_us+0x1A4)&hero_us.fire_button) ||
       ((*(s32 *)(hero_pad_us+0x1A0)&8) && hero_us.state==29)) {
        rift_inducer_fire_count_us++;
        *(s32 *)(p+0x54)=20;
        if(rift_inducer_cooldown_us<=0) {
            if(ammo_use(-1,1)) {
                D_L01_001E1DD0_00372990=1;
                hero_fire_anim_us(-1);
                *(s32 *)(p+0x58)=rumble_start(D_L01_002B3AC0_00372990,0);
                func_00388830(&delta,p+0x30,func_0037E250(60.0f,80.0f)*0.0166666675f);
                func_0039FE80(1,0,obj);
                if(hero_us.cam_mode)
                    func_00388830(&delta,&camera_forward_us,func_0037E250(60.0f,80.0f)*0.0166666675f);
                rift_spawn(obj,p+0x10,&delta,0.5f);
                rift_inducer_cooldown_us=30;
                draw_callback_add(rift_fire_flash_draw,obj);
                rift_fire_sparkles_us(obj);
            } else if((*(s32 *)(hero_pad_us+0x1A4)&hero_us.fire_button) || D_L01_001E1DD0_00372990==1) {
                func_0039FE80(5,0,obj);
                D_L01_001E1DD0_00372990=0;
            }
        }
    } else {
        hero_fire_stop();
        if(*(s32 *)(p+0x54)<=0)rift_inducer_fire_count_us=0;
    }
    if(!(*(s32 *)(hero_pad_us+0x1A0)&hero_us.fire_button) || !ammo_get(-1) || !hero_us.firing) {
        if(*(s32 *)(p+0x58)<0)return;
        rumble_stop(*(s32 *)(p+0x58),0);
        *(s32 *)(p+0x58)=-1;
    }
    if(*(s32 *)(p+0x58)>0 && !rumble_step_active(*(s32 *)(p+0x58)-1,0))
        *(s32 *)(p+0x58)=-1;
}
/* localdecomp:end func_L01_00372990 */
