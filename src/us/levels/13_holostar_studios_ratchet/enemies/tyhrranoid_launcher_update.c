#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "pvars/holostar_studios_ratchet.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/enemies_types.h"

/* localdecomp:start func_L13_003B60D0 */

__asm__(".extern D_L13_001DF61C, 4");
extern u8 (*moby_array_base_holostar_us)[0x100];
extern s32 frame_counter_holostar_us;
extern vu0_v4 (*cuboid_table_holostar_us)[8];
extern u8 item_owned_us[];
extern u8 hero_position_us[];
extern void moby_remove_us(void *);
extern s32 point_in_cuboid_us(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern void progress_flag_set(s32);
extern f32 lerp_us(f32, f32, f32);
extern void *one_eyed_tyhrranoid_find_waiting(s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void one_eyed_tyhrranoid_launch(void *, void *, void *);

/*
 * Update of the point that throws in Tyhrranoids: while the hero is in its cuboid, launches a
 * waiting one-eyed Tyhrranoid of its group at a rate that depends on where he stands.
 */
void tyhrranoid_launcher_update_holostar_us(struct Moby *self) {
    struct TyhrranoidLauncherVars *v = self->pvar;
    vu0_v4 out;
    vu0_v4 pos;
    vu0_v4 dir;

    if (self->state == 0) {
        if (v->unk_24 != 0 && item_owned_us[0x1D] != 0) {
            moby_remove_us(self);
            return;
        }
        if (point_in_cuboid_us(hero_position_us, v->cuboid_index, 0) != 0) {
            moby_set_state(self, 1, -1);
        }
        if (v->flag >= 0) {
            if (v->moby_index == -1 || moby_array_base_holostar_us[v->moby_index][0x20] == 0xFE ||
                moby_array_base_holostar_us[v->moby_index][0x20] == 0xFD) {
                progress_flag_set(v->flag);
            }
        }
    }
    if (self->state == 1) {
        void *m;
        f32 f;
        f32 a;
        if (point_in_cuboid_us(hero_position_us, v->cuboid_index, &out) == 0) {
            moby_set_state(self, 0, -1);
            return;
        }
        f = lerp_us(v->unk_08, v->unk_0C, (out.z + 1.0f) * 0.5f);
        if (v->unk_14 + (s32)(60.0f / f) < frame_counter_holostar_us) {
            m = one_eyed_tyhrranoid_find_waiting(v->group);
            if (m != 0) {
                f32 dirAng = fast_atan2_us(out.x, out.y);
                a = angle_add_us(dirAng, rand_range_signed_us(0.0f, v->unk_20 * DEG_TO_RAD(1.0f)));
                pos = cuboid_table_holostar_us[v->cuboid_index2][3];
                dir.x = fast_cos_us(a) * v->unk_1C;
                dir.y = fast_sin_us(a) * v->unk_1C;
                dir.z = 0.0f;
                vec_add_ab(&dir, &pos, &dir);
                one_eyed_tyhrranoid_launch(m, &pos, &dir);
                v->unk_14 = frame_counter_holostar_us;
            }
        }
    }
}
/* localdecomp:end func_L13_003B60D0 */
