#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/starship_phoenix_records.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L03_003941A0 */
#include "vu0.h"
extern u8 *moby_array_us;
__asm__(".extern D_L03_001DFA1C, 16");
extern u8 sound_slots_base_us[];
extern s16 D_001A4DBC[];
extern u8 coll_hit_point_starship_phoenix_us[];
extern s32 *map_path_table_phoenix_us[];
__asm__(".extern D_L03_0021D940, 16");
extern void beam_emitter_init(void *);
extern void beam_draw_strands(void *);
extern void beam_draw_arc(void *);
extern void beam_hit_sparks_us(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 angle_add_us(f32, f32);
extern s32 coll_line_damage(void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void draw_callback2_add(void *, void *);
extern f32 angle_wrap_us(f32);
extern f32 fast_cos_us(f32);
extern void spline_sample_map_path(s32, s32, void *, void *, s32, f32);
extern void vec_scale_us(void *, void *, f32);

/* Updates a moving platform-like moby: aims it at a target moby (atan2 angles), plays a sound,
 * advances a looping phase and positions it along a path or via `spline_sample_map_path`, adding draw
 * callbacks while active. */
void beam_emitter_update_us(void *arg) {
    struct Moby *a = arg;
    BeamEmitterVars *s = a->pvar;
    vu0_v4 d;
    int flag;
    f32 x;
    beam_emitter_init(a);
    if (a->state != 1) return;
    if (s->moby_index != -1) {
        struct Moby *t;
        int idx = s->sound;
        struct SoundSlot *e;
        if (idx == -1 || (e = (struct SoundSlot *)(sound_slots_base_us + (idx << 7)), e->owner != a) || e->state == 0) {
            s->sound = moby_play_sound_us(0, 4, a);
        }
        t = moby_array_us + (s->moby_index << 8);
        if (t != 0) {
            vec_sub_ba(&d, &t->position, &a->position);
            a->rotation.z = fast_atan2_us(t->position.x - a->position.x, t->position.y - a->position.y);
            a->rotation.y = -fast_atan2_us(vec_distance_xy_us(&a->position, &t->position), t->position.z - a->position.z);
            if (s->unk_63 == 0) {
                if (s->unk_62 != 0) {
                    s->angle = angle_add_us(s->angle, s->unk_34 * 0.017453292f * 0.0166666675f);
                    s->unk_58 = s->unk_58 + 0.11f;
                    if (s->unk_58 >= 1.0f) s->unk_58 = s->unk_58 - 1.0f;
                    if (coll_line_damage(a, &a->position, &t->position, 1, s->damage, 1.0f, 0, 1, 0) != 0 && D_001A4DBC[0] == 0) {
                        beam_hit_sparks_us(coll_hit_point_starship_phoenix_us);
                    }
                    draw_callback2_add(beam_draw_strands, a);
                }
            } else if (s->unk_63 == 1) {
                s->unk_58 = s->unk_58 + 0.1f;
                if (s->unk_58 >= 1.0f) s->unk_58 = s->unk_58 - 1.0f;
                if (s->unk_62 != 0) draw_callback2_add(beam_draw_arc, a);
            }
        }
    }
    flag = 0;
    if (s->moby_index2 != -1) {
        struct Moby *m = (struct Moby *)(moby_array_us + (s->moby_index2 << 8));
        if (m != 0 && m->oclass == 0x18C0) {
            flag = 1;
            s->unk_48 = (*(BeamEmitterLinkVars **)&m->pvar)->unk_48 + s->unk_28;
        }
    }
    if (flag == 0) s->unk_48 = s->unk_48 + s->unk_4C;
    if (s->unk_60 != 0) {
        if (s->unk_48 > 1.0f) s->unk_48 = s->unk_48 - 1.0f;
        x = s->unk_48;
    } else {
        if (s->unk_48 > 2.0f) s->unk_48 = s->unk_48 - 2.0f;
        x = (1.0f - fast_cos_us(angle_wrap_us(s->unk_48 * 3.1415927f))) * 0.5f;
    }
    if (s->map_path_index != -1) {
        if (s->unk_64 != 0) x = 1.0f - x;
        spline_sample_map_path(s->map_path_index, s->unk_60, &a->position, &a->rotation.x, 1, x * (f32)*map_path_table_phoenix_us[s->map_path_index]);
    } else if (s->unk_2C != -1) {
        vec_scale_us(&d, &s->unk_10, x);
        vec_add_ab(&a->position, &s->unk_00, &d);
    }
}
/* localdecomp:end func_L03_003941A0 */
