#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"


/* declared by functions of L03_0032C3A8.c, which this file was cut from */

void func_L03_0032F520(void);
void *func_L03_0032F6A8(void *);
void func_L03_0032EC38(int);
void func_L03_0032CED0(void *);
s32 func_L01_0044C078(void *, s32);
void func_L01_004450F0(void *, s32, s32);


/* localdecomp:start func_L03_0032C530 */
extern struct Hero hero_us;
__asm__(".extern D_001A4BE0, 16");
extern u8 challenge_table_us[];
extern s32 D_001D4C38_sda;
__asm__(".extern D_001D4C38_sda, 4");
extern s32 D_L03_001D7C20;
__asm__(".extern D_L03_001D7C20, 16");
extern s32 D_L03_001DFB18;

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
} VrCourseFrameUpdateData;

__asm__(".extern D_L03_001DFB18, 16");
void vr_course_camera_update(void *a);
s32 class_sound_play(s32 a, s32 b, void *c, s32 d);
void challenge_l03_hud_update(struct Moby *a);
s32 timer_tick_us(void *a);
void vr_course_finish_us(struct Moby *a);
void message_slot_show(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
void hero_item_request(s32 a);
s32 challenge_out_of_ammo_us(void *a, s32 b);
void draw_callback2_add(void *a, void *b);
void challenge_draw_scrolling_plane_us(void *a);
s32 vr_course_is_running(void *a);
void font_color_codes_on_level(void);

/* Per-frame work of the course controller: the countdown with a beep in each of the last five
   seconds (60 frames a second), ending the course when it runs out, holding the course's forced
   item in the hero's hands, and drawing. */
void vr_course_frame_update_us(struct Moby *moby) {
    struct VrCourseVars *s3 = moby->pvar;
    s32 v, q, r;
    vr_course_camera_update(moby);
    if ((u8)(moby->state - 5) < 4) {
        v = s3->frames_left;
        if (v != -1) {
            q = v / 60;
            r = v % 60;
            if (r == 0) {
                if (q == 5) class_sound_play(2, 0, moby, 0x1936);
                else if (q == 4) class_sound_play(3, 0, moby, 0x1936);
                else if (q == 3) class_sound_play(4, 0, moby, 0x1936);
                else if (q == 2) class_sound_play(5, 0, moby, 0x1936);
                else if (q == 1) class_sound_play(6, 0, moby, 0x1936);
                challenge_l03_hud_update(moby);
            }
            if (timer_tick_us(&s3->frames_left)) {
                s3->sound = class_sound_play(6, 0, moby, 0x1936);
                s3->frames_left = 0x14;
                vr_course_finish_us(moby);
            }
        }
    }
    if ((u8)(moby->state - 4) < 5) {

        VrCourseFrameUpdateData *t = challenge_table_us + s3->unk_F1 * 0x28;
        if (t->unk_18 != -1) {
            message_slot_show(0, 5, 0, 1, 0, 0, 0);
            if (hero_us.item_slots[0].moby == 0 || hero_us.item_slots[0].item != t->unk_18) {
                hero_item_request(t->unk_18);
                hero_us.unk_28C9 = 0;
            } else {
                hero_us.unk_28C9 = 1;
            }
            if (challenge_out_of_ammo_us(moby, t->unk_18)) vr_course_finish_us(moby);
        }
        hero_us.pickup_reach = 25.0f;
    }
    if (moby->state >= 2) draw_callback2_add(challenge_draw_scrolling_plane_us, moby);
    if (vr_course_is_running(moby)) {
        s32 w = D_001D4C38_sda;
        if (s3->unk_F1 < 9) D_L03_001D7C20 = s3->unk_F1; else D_L03_001D7C20 = 9;
        D_L03_001DFB18 = w;
    }
    if (hero_us.state_type == 0x14 && s3->unk_F5 == 0) {
        s3->unk_F5 = 1;
        font_color_codes_on_level();
    }
}
/* localdecomp:end func_L03_0032C530 */
