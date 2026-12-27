#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_33.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_2.h"
#include "structs/moby.h"
#include "structs/vidcomic_2_records.h"

/* localdecomp:start func_L33_003A1080 */

extern u8 *hero_moby[];
extern u8 D_L33_001E27A0[];
extern u8 D_L33_001D66B0_003A1080;
extern s32 D_L33_001DEB40;
__asm__(".extern D_L33_001DEB40, 4");

extern void moby_set_class(void *, s32);
extern void refresh_moby_spatial_bounds_from_basis_us(void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 moby_is_triggered(void *);
extern s32 class_sound_play(s32, s32, u8 *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 rand_int_us(s32, s32);
extern void func_L02_00426140_003A1080(void *, void *, s32, s32, void *, f32, f32, f32, f32, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);

/*
 * Update of a vid comic object that can break: shows its whole model, takes hits, then changes to
 * its broken model and drops what it holds.
 */
void vidcomic_breakable_update_us(struct Moby *moby) {
    struct VidcomicBreakableVars *pv = moby->pvar;
    u8 v[16] __attribute__((aligned(16)));
    struct VidcomicBreakableRecord *r;
    s32 flag;
    s16 t;
    s32 n;

    switch (moby->state) {
    case 0:
        n = pv->intact_class;
        if (n != moby->oclass && n > 0) {
            moby_set_class(moby, n);
            refresh_moby_spatial_bounds_from_basis_us(moby);
            moby->prev_key = 0;
            moby->cur_key = 0;
            moby->mode_flags &= 0xFFFA;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        flag = 0;
        if (pv->breaks_on_hit != 0) {
            moby->collision = moby->pclass->collision;
            r = damage_queue_get(moby, 0x10000, 0);
            if (r != 0) {
                moby->hit = 0xFF;
                if (0.0f < r->unk_2C) {
                    t = ((struct Moby *)r->unk_20)->oclass;
                    if (t == ((struct Moby *)hero_moby[0])->oclass || t == 0x173F || t == 0x1F01) {
                        flag = 1;
                    }
                }
            }
        }
        if (moby_is_triggered(moby) != 0 || flag != 0) {
            if (pv->intact_class == 0x1985) {
                class_sound_play(1, 0, moby, 0x1985);
            }
            if (pv->intact_class == 0x1C5D) {
                class_sound_play(0, 0, moby, 0x1C5D);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            vec_set_length_us(v, D_L33_001E27A0, 0.011666666716337204f);
            moby_play_sound_us(0, 0, moby);
            crate_debris_spawn_us(moby, 0x1F, v, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f,
                              0x50, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            if (moby->oclass == 0x1907) {
                func_L02_00426140_003A1080(moby, &moby->position, rand_int_us(10, 13), 1, &D_L33_001D66B0_003A1080,
                                  1.5f, 3.0f, 1.75f, 2.5f, D_L33_001DEB40, 0, 0x46);
            }
            if (pv->broken_class >= 0) {
                moby_set_class(moby, pv->broken_class);
                refresh_moby_spatial_bounds_from_basis_us(moby);
                moby->cur_key = 0;
                moby->prev_key = 0;
                moby->mode_flags &= 0xFFFA;
            } else {
                moby->collision = 0;
                moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(moby, 1);
            }
        }
        break;
    }
}
/* localdecomp:end func_L33_003A1080 */
