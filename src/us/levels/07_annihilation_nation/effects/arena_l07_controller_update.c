#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003BA0E8 (src/levels/07_annihilation_nation/L07_003B9A90.c): 60 Hz drain 0.08f per frame (PAL 0.096f), sound 120 (PAL 100) */
/* localdecomp:start func_L07_003B87F8 */
extern u8 *arena_l07_controller_moby_us;
__asm__(".extern D_L07_001DE548, 4");
extern f32 annihilation_screen_fade_us;
extern f32 D_001DED50_sda;
__asm__(".extern D_001DED50_sda, 4");
extern s32 D_L07_001F2140 __attribute__((section(".data")));
extern s32 level_current_us;
extern u32 help_record_42_flags __attribute__((section(".data")));
extern u32 help_record_48_flags __attribute__((section(".data")));
extern u32 help_record_25_flags __attribute__((section(".data")));
extern u16 D_001A7D00 __attribute__((section(".data")));
extern u16 D_001A7DA8 __attribute__((section(".data")));
extern u8 hero_position_us[];
extern s32 play_time_ticks_us, D_L07_001D7B20, D_L07_001DF518;
extern s32 hero_health_us __attribute__((section(".data")));
extern f32 D_L07_001E0540 __attribute__((section(".sdata")));
__asm__(".extern D_L07_001E0540, 16");
extern void moby_set_state(u8 *, s32, s32);
extern void hero_change_state_us(s32, s32);
extern void music_request_track(s32, s32);
extern void hud_bolts_resume(void);
extern void hud_health_resume(void);
extern void hud_weapon_resume(void);
extern s32 moby_state_entered(u8 *);
extern void func_0039FE80(s32, s32, u8 *);
extern void arena_announcer_track_areas(u8 *);
extern void arena_l07_announcer_update_us(u8 *);
extern void help_show(s32, s32);
extern s32 hero_camera_allowed(void);
extern s32 func_0037E0F0(void *, s32, s32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern s32 sound_stream_queue_add(s32, u8 *, s32, s32);
extern void arena_challenge_reset(u8 *);
void arena_l07_controller_update_us(u8 *obj) {
    u8 *s=*(u8 **)(obj+0x68);
    s32 i;
    s32 *slot;
    f32 health;
    switch(obj[0x20]) {
    case 0:
        arena_l07_controller_moby_us=obj;
        obj[0x30]=255;
        s[0xAE]=255;
        s[0xAF]=0;
        *(u16 *)(obj+0x34)|=1;
        moby_set_state(obj,1,-1);
        break;
    case 1:
        break;
    case 2:
        if(annihilation_screen_fade_us<=0.0f) {
            annihilation_screen_fade_us=0.0f;
            hero_change_state_us(0,1);
            s[0xB0]=1;
            music_request_track(*(s32 *)(s+0x90),-1);
            hud_bolts_resume();
            hud_health_resume();
            hud_weapon_resume();
            moby_set_state(obj,3,-1);
        } else D_001DED50_sda=annihilation_screen_fade_us-0.0799999982f;
        break;
    case 3:
        if(!D_L07_001F2140 && moby_state_entered(obj)) {
            func_0039FE80(0,4,obj);
            func_0039FE80(1,4,obj);
        }
        arena_announcer_track_areas(obj);
        arena_l07_announcer_update_us(obj);
        if(++*(u16 *)(obj+0x96)>900) {
            if(!(help_record_42_flags&((u32)1<<level_current_us)) && !D_001A7D00) help_show(0xB87,0x2A);
        }
        if(!hero_camera_allowed()) {
            if(func_0037E0F0(hero_position_us,*(s32 *)(s+0x48),0) && !D_001A7DA8 && !(help_record_48_flags&((u32)1<<level_current_us))) help_show(0xB8D,0x30);
        }
        D_L07_001D7B20=s[0xAE]+0x21;
        D_L07_001DF518=play_time_ticks_us;
        for(i=0;i<8;i++) {
            slot=(s32 *)(s+i*4);
            if(slot[0]!=-1 && slot[8]!=-1) {
                if(func_0037E0F0(hero_position_us,slot[0],0)) s[0xAF]|=1<<i;
                else s[0xAF]&=~(1<<i);
            }
        }
        if(s[0xB0]==1) {
            health=(f32)hero_health_us+D_L07_001E0540;
            if(*(f32 *)(s+0x9C)<health) *(f32 *)(s+0x9C)=health;
            else if(health<*(f32 *)(s+0x9C)) s[0xB0]=0;
        }
        if(!hero_camera_allowed()) {
            if(*(s32 *)(s+0xBC)!=-1 && func_0037E0F0(hero_position_us,*(s32 *)(s+0xBC),0) && !(help_record_25_flags&((u32)1<<level_current_us))) help_show(0xB76,0x19);
        }
        if(*(s16 *)(s+0xA0)&0x8080) {
            switch(func_0037E1D8(4)) {
            case 0: sound_stream_queue_add(0x4F,obj,0,120); break;
            case 1: sound_stream_queue_add(0x50,obj,0,120); break;
            default: sound_stream_queue_add(func_0037E208(0x67,0x69)&255,obj,0,120); break;
            }
            arena_challenge_reset(obj);
        }
        break;
    }
}
/* localdecomp:end func_L07_003B87F8 */
