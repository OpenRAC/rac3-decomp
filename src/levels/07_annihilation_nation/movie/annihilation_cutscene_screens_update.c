#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "structs/shared_movie_records.h"
#include "structs/moby.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L07_004245E8 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 unk_40;
} CutsceneScreenClassQuad;
extern f32 annihilation_cutscene_screen_u_scale;
__asm__(".extern D_L07_001D6B44, 4");
extern u8 annihilation_cutscene_screen_quad_buffer;
__asm__(".extern D_L07_001D6AB0, 1");
extern u8 annihilation_cutscene_screen_noise_full;
__asm__(".extern D_L07_001D6AA5, 1");
extern u8 annihilation_screen_picture_a;
__asm__(".extern D_L07_001D6B70, 1");
extern u8 annihilation_screen_picture_b;
__asm__(".extern D_L07_001D6B88, 1");
extern s32 annihilation_screen_picture_c;
__asm__(".extern D_L07_001D6BA0, 4");
extern s32 D_L07_001D6B74;
__asm__(".extern D_L07_001D6B74, 16");
extern CutsceneScreen annihilation_cutscene_screen_effect;
extern CutscenePlayback annihilation_playing_scene;
extern u8 annihilation_screen_corners[];
extern u8 annihilation_screen_scene1[];
extern u8 annihilation_screen_scene2[];
extern u8 annihilation_screen_scene4_buffer[];
extern CutsceneScreenClassQuad annihilation_screen_scene4;
extern struct Moby *annihilation_moby_base;
extern struct Moby *annihilation_moby_end;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern void cutscene_screen_setup(void *, s32, s32, s32, s32, s32, s32);
extern void cutscene_screen_setup_corners(void *, void *, void *, s32);

/* Level 7 only: depending on the current challenge mode, sets up what is shown on screen for it
   (probably the timer or target counters); mode 4 registers every moby of one class. */
void annihilation_cutscene_screens_update(void) {
    CutsceneScreenClassQuad *list;
    struct Picture *value;
    void *timer_entry;
    struct Moby *moby;
    s32 count;

    annihilation_cutscene_screen_u_scale = 1.0f;
    annihilation_cutscene_screen_effect.corners = &annihilation_cutscene_screen_quad_buffer;
    annihilation_cutscene_screen_effect.has_glint = 1;
    list = 0;
    value = 0;
    timer_entry = 0;
    annihilation_cutscene_screen_noise_full = 0;
    if (level_current == 7) {
        switch (annihilation_playing_scene.slot) {
        case 0:
            timer_entry = annihilation_screen_corners;
            value = &annihilation_screen_picture_b;
            if ((D_L07_001D6B74 * 5 + 2) / 6 >= annihilation_playing_scene.frame) value = &annihilation_screen_picture_a;
            break;
        case 1:
            list = (CutsceneScreenClassQuad *)annihilation_screen_scene1;
            break;
        case 2:
            list = (CutsceneScreenClassQuad *)annihilation_screen_scene2;
            break;
        case 3:
            if (annihilation_playing_scene.frame >= (annihilation_screen_picture_c * 5 + 2) / 6) {
                value = &annihilation_screen_picture_c;
                timer_entry = annihilation_screen_corners;
            }
            break;
        case 4:
            annihilation_cutscene_screen_effect.corners = annihilation_screen_scene4_buffer;
            list = &annihilation_screen_scene4;
            count = 0;
            for (moby = annihilation_moby_base; moby < annihilation_moby_end; moby++) {
                if (moby != 0 && moby->oclass == list->unk_40) {
                    cutscene_screen_setup(list, 0, 0, 0, (s32)moby, 7, count);
                    count++;
                }
            }
            list = 0;
            break;
        }
    }
    if (list != 0) {
        cutscene_screen_setup(list, (s32)value, 0, 0, 0, 1, 0);
    } else if (timer_entry != 0) {
        cutscene_screen_setup_corners(timer_entry, value, 0, 0);
    }
}
/* localdecomp:end func_L07_004245E8 */
