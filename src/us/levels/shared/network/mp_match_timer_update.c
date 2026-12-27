#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005E0328 */
extern s32 D_001D8268_sda;
extern u8 D_001D826C_sda;
__asm__(".extern D_001D8268_sda, 4");
__asm__(".extern D_001D826C_sda, 1");
extern s32 *mp_local_player_count_us;
extern s32 net_time_us[];
typedef struct {
    /* 0x00 */ s32 duration;
    /* 0x04 */ s32 start;
} Timer;
extern Timer D_L39_00352A40[];
extern char D_L39_00243B08[];
extern char D_L39_00243B18[];
extern char D_L39_00243B00[];
extern char D_L39_0024C6E0;
extern s32 gui_element_set_flags(s32,s32,s32);
extern void *hud_gauges_screen(s32);
extern s32 gui_screen_get_state_mp(void *);
extern s32 mp_sprintf_us(char *,char *,char *,s32,char *,s32);
extern void gui_element_set_text(s32,char *);

/* Updates a timer display: enables or hides a group of widgets by a mode, then when active computes
 * the time left from the duration and start time and prints it as minutes:seconds into the widget
 * text. */
void mp_match_timer_update_us(void) {
    s32 remaining,minutes,seconds,elapsed;
    char *format, *mp, *sp;
    if(D_001D8268_sda) {
        if(2==*mp_local_player_count_us) {
            gui_element_set_flags(0x40002,1,0);
            gui_element_set_flags(0x40001,1,0);
            gui_element_set_flags(0x40005,1,1);
            gui_element_set_flags(0x40006,1,1);
            gui_element_set_flags(0x40007,1,1);
            gui_element_set_flags(0x40008,1,1);
            gui_element_set_flags(0x40009,1,1);
            gui_element_set_flags(0x40003,1,1);
            gui_element_set_flags(0x40004,1,1);
        } else {
            gui_element_set_flags(0x40002,1,1);
            gui_element_set_flags(0x40001,1,1);
            gui_element_set_flags(0x40005,1,0);
            gui_element_set_flags(0x40006,1,0);
            gui_element_set_flags(0x40007,1,0);
            gui_element_set_flags(0x40008,1,0);
            gui_element_set_flags(0x40009,1,0);
            gui_element_set_flags(0x40003,1,0);
            gui_element_set_flags(0x40004,1,0);
        }
        D_001D8268_sda--;
    } else {
        gui_element_set_flags(0x40000,1,0);
        D_001D826C_sda=1;
    }
    if(!D_001D826C_sda && gui_screen_get_state_mp(hud_gauges_screen(0))==1) {
        elapsed=*net_time_us-D_L39_00352A40->start;
        remaining=D_L39_00352A40->duration-elapsed;
        if(remaining<0) remaining=0;
        minutes=remaining/60000;
        seconds=(remaining%60000)/1000;
        format=D_L39_00243B08;
        mp=minutes<10?D_L39_00243B18:D_L39_00243B00;
        sp=seconds<10?D_L39_00243B18:D_L39_00243B00;
        mp_sprintf_us(&D_L39_0024C6E0,format,mp,minutes,sp,seconds);
        gui_element_set_text(0x4000B,&D_L39_0024C6E0);
    }
}
/* localdecomp:end func_L39_005E0328 */
