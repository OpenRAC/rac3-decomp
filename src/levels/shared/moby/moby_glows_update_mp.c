#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_glows_update_mp.h"
#include "structs/moby.h"
#include "structs/moby_types.h"
#include "structs/globals_movie.h"

/* localdecomp:start func_L39_0059E8D0 */


extern struct ScenePlayerMp scene_player_mp;
extern f32 D_001D7520_sda;
__asm__(".extern D_001D7520_sda, 4");
extern f32 D_L39_00242C34_0059E8D0;
extern f32 D_L39_00242C38_0059E8D0;
extern void vidcomic_level32_update_stub(void);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void draw_callback2_add(void *, void *);
extern void moby_joint2_glow_draw(void);

/* Adds per-frame glow effects to the mobys in the list `scene_player_mp`, choosing the color and
   pulse rate by class; class 0xE29 instead gets mode bit 0x800. */
void moby_glows_update_mp(void) {
    s32 i;
    struct Moby *moby;
    s32 class_id;

    vidcomic_level32_update_stub();
    for (i = 0; i < scene_player_mp.count; i++) {
        moby = scene_player_mp.arr_1A0[i];
        if (moby != 0) {
            if (moby->oclass == 0xE29) {
                moby->mode_flags |= 0x800;
            }
            class_id = moby->oclass;
            if (class_id == 0xFA0) {
                if (moby->pvar != 0) {
                    moby_colour_pulse(moby, moby->pvar + 0xC, 0x80AAAAD2, 0x80396464, 0.0733038336f);
                }
            } else if (class_id == 0x1DEE || class_id == 0x19BC) {
                moby_colour_pulse(moby, &D_001D7520_sda, 0x80505080, 0x80404038, 0.0383972451f);
            } else if (class_id == 0x1977) {
                moby_colour_pulse(moby, &D_L39_00242C34_0059E8D0, 0x8080AAAA, 0x80464646, 0.0453785658f);
            } else if (class_id == 0x1766) {
                moby_colour_pulse(moby, &D_L39_00242C38_0059E8D0, 0x80AAAAFF, 0x80646496, 0.132645041f);
            } else if (class_id == 0x195B || class_id == 0x1B58 || class_id == 0x195C || class_id == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, moby);
            }
        }
    }
}
/* localdecomp:end func_L39_0059E8D0 */
