#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/shockwave_update.h"

typedef struct BaseStructureGuber BaseStructureGuber;
typedef struct {
    u8 pad0[0x1C];
    s32 (*f1C)(BaseStructureGuber *, s32);
} BaseStructureGuberVtable;
struct BaseStructureGuber {
    u8 pad0[0x14];
    BaseStructureGuberVtable *vt;
};

extern u8 *mp_match_settings_l40;
extern u8 *moby_array;
extern f32 base_structure_burst_base_spread;
extern f32 base_structure_burst_spread;
extern s32 base_structure_burst_sprite_pairs;
extern f32 base_structure_burst_height;
extern s32 base_structure_burst_explosion_chance;
extern s32 base_structure_death_cluster_frames;
extern u8 mp_sound_state[];
extern void moby_colour_pulse_update(u8 *m, u8 *a1);
extern void moby_remove(u8 *m);
extern s32 unit_team_slot_word(u8 *m);
extern u8 *moby_make_guber(u8 *m, s32 a1, s32 a2);
extern void func_L39_0061C1E0(u8 *m, s32 a1);
extern BaseStructureGuber *moby_get_guber(u8 *m);
extern void moby_set_state(u8 *m, s32 a1, s32 a2);
extern s32 moby_play_sound_mp(s32 a0, s32 a1, u8 *m);
extern void base_structure_take_hit(u8 *m);
extern s32 moby_state_entered(u8 *m);
extern void base_structure_destroyed_effects(u8 *m);
extern void moby_sounds_stop_mp(u8 *m, s32 a1);
extern s32 rand_below_mp(s32 n);
extern void explosion_cluster_effect(u8 *m, s32 a1, s32 a2, s32 a3, f32 f12, f32 f13, f32 f14, f32 f15);

/* localdecomp:start func_L40_00431F78 */
extern f32 approach_float(f32 *, f32, f32);
extern void lightning_arc_draw(void);
extern void draw_callback2_add(void *, void *);
extern void func_L40_00432170(u8 *m);
extern s32 explosion_spawn(u8 *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                             s32, s32, s32, s32, s32);
__asm__(".extern D_L40_00247A2C, 4");
__asm__(".extern D_L40_00247A30, 4");
__asm__(".extern D_L40_00247A34, 4");
__asm__(".extern D_L40_00247A38, 4");
__asm__(".extern D_L40_00247A3C, 4");
__asm__(".extern D_L40_00247A40, 4");
__asm__(".extern D_L40_00247A44, 2");
__asm__(".extern D_L40_00247A4C, 2");
__asm__(".extern D_L40_00247A50, 2");
__asm__(".extern D_L40_00247A54, 2");
extern f32 shockwave_fade_speed;
extern f32 D_L40_00247A30;
extern s32 D_L40_00247A34;
extern s32 D_L40_00247A38;
extern s32 D_L40_00247A3C;
extern s32 D_L40_00247A40;
extern s16 D_L40_00247A44;
extern s16 D_L40_00247A4C;
extern s16 D_L40_00247A50;
extern s16 D_L40_00247A54;

/* shockwave_update: Update of a shockwave effect moby: state 1 grows the wave (pVar +0x4C up to 1) and draws it (`lightning_arc_draw`); at 1 it spawns an explosion at pVar +0x20 and goes to state 2, which fades it (+0x58) and then removes the moby.
 * @param m the effect moby.
 */
void shockwave_update(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);

    u8 state = moby[0x20];

    switch (state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        draw_callback2_add(lightning_arc_draw, moby);
        approach_float((f32 *)(pvar + 0x4C), 1.0f, *(f32 *)(pvar + 0x5C));
        if (*(f32 *)(pvar + 0x4C) >= 1.0f) {
            moby_set_state(moby, 2, -1);
            explosion_spawn(pvar + 0x20, D_L40_00247A30, 0, D_L40_00247A34, D_L40_00247A38, D_L40_00247A3C, D_L40_00247A40,
                              D_L40_00247A44, 2, 0.0f, 0.0f, 2.0f,
                              0, D_L40_00247A4C, D_L40_00247A50, D_L40_00247A54, state, 0, 0,
                              *(s32 *)(pvar + 0x44), 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
        break;
    case 2:
        if (*(f32 *)(pvar + 0x58) < 1.0f) {
            func_L40_00432170(moby);
            approach_float((f32 *)(pvar + 0x58), 1.0f, shockwave_fade_speed * 0.0200000014f);
        } else {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L40_00431F78 */
