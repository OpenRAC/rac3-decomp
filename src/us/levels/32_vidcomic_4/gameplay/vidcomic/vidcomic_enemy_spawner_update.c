#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_32.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

extern void moby_set_state(void *, s32, s32);
s32 moby_play_sound_us(s32, s32, void *);
void moby_set_state(void *, s32, s32);
#include "vu0.h"
#include "structs/gameplay_types.h"
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 func_L01_0032FE90_003B5C10(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* localdecomp:start func_L32_003B5C10 */
#include "vu0.h"


extern void *vidcomic_weapon_pickup_spawn(void *, s32, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern s32 moby_state_entered(void *);
extern void vidcomic_enemy_spawner_init_us(struct Moby *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 moby_is_triggered(void *);
extern u8 *enemy_flock_spawn(u8 *, f32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 lerp_us(f32, f32, f32);
extern s32 vidcomic_enemy_1946_spawn(void *, void *, s32, f32 *, f32 *);
extern void enemy_flock_add(u8 *, s32);
extern f32 moby_anim_frame_number(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void vidcomic_enemy_spawner_upkeep(struct Moby *);
extern u8 hero_position_us[];
extern s32 vidcomic_spawner_anim_blend_ticks_us;
__asm__(".extern D_L32_001DEFB0, 4");
extern f32 vidcomic_spawner_anim_loop_frame_us;
__asm__(".extern D_L32_001DEFB4, 4");
extern f32 vidcomic_spawner_open_anim_speed_us;
__asm__(".extern D_L32_001DEFB8, 4");
extern f32 vidcomic_spawner_anim_loop_keyframe_us;
__asm__(".extern D_L32_001DEFBC, 4");
extern f32 D_L32_001DEFC0;
__asm__(".extern D_L32_001DEFC0, 4");
extern f32 vidcomic_spawner_spawn_offset_z_us;


__asm__(".extern D_L32_001DEFC4, 4");

/* Update of a vid-comic enemy spawner. While the hero is inside its cuboid it runs a repeating
   timeline of up to four waves, spawning enemies along each wave's paths into a flock and playing
   its opening animation; state 0x42 is its destruction. */
void vidcomic_enemy_spawner_update_us(struct Moby *a0) {
    VidcomicEnemySpawnerUpdateVidcomicSpawnerVars *v = a0->pvar;
    f32 vec[4] __attribute__((aligned(16)));
    f32 fa0;
    f32 fa4;
    s32 frame;
    s32 found;
    s32 i;
    s32 j;
    f32 t;

    switch (a0->state) {
    case 0x42:
        if (moby_state_entered(a0)) {
            func_L01_0032FE90_003B5C10(&a0->position, 0, 25, 20, 20, 20, 45, 1, 0.9f, 0.0f, 0.0f, 2.0f,
                              1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            vidcomic_weapon_pickup_spawn(&a0->position, 3, 10, 0, 0xF0);
            a0->collision = 0;
            a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(a0, 1);
        }
        break;
    case 0:
        vidcomic_enemy_spawner_init_us(a0);
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        v->unk_8E8++;
        frame = v->unk_8E8 % v->unk_8D4;
        found = 0;
        if (point_in_cuboid_us(hero_position_us, v->cuboid_index, 0) != 0 && moby_is_triggered(a0) == 0) {
            for (i = 0; i < 4; i++) {
                if (v->e[i].id != -1 && v->e[i].start <= frame && frame <= v->e[i].end) {
                    s32 *slots = v->slot;
                    s32 *slot = &slots[i];
                    if (*slot == 0) {
                        *slot = (s32)enemy_flock_spawn(&a0->position, v->unk_8EC, v->unk_8F0);
                    }
                    if (anim_frame_reached_us(a0, D_L32_001DEFC0)) {
                        f32 *pv = vec;
                        t = (f32)(frame - v->e[i].start) / (f32)(v->e[i].end - v->e[i].start);
                        qzero(vec);
                        vec[2] = vidcomic_spawner_spawn_offset_z_us;
                        vec_rotate_by_matrix_us(pv, pv, a0->matrix);
                        vec_add_ab(vec, vec, &a0->position);
                        fa4 = lerp_us(v->unk_8DC, v->unk_8D8, t);
                        fa0 = lerp_us(v->unk_8E4, v->unk_8E0, t);
                        for (j = 0; j < v->e[i].count; j++) {
                            s32 r = vidcomic_enemy_1946_spawn(vec, &v->e[i], 1, &fa0, &fa4);
                            if (slots[i] != 0) {
                                enemy_flock_add((u8 *)slots[i], r);
                            }
                        }
                        moby_play_sound_us(0, 0, a0);
                    }
                    found = 1;
                } else {
                    s32 *slots = v->slot;
                    s32 *slot = &slots[i];
                    if (*slot != 0) {
                        ((VidcomicEnemySpawnerUpdateVars *)((struct Moby *)*slot)->pvar)->unk_88 = 0;
                        *slot = 0;
                    }
                }
            }
        } else {
            v->unk_8E8 = 0;
        }
        if (found) {
            if (a0->cur_seq != 1 || vidcomic_spawner_anim_loop_frame_us <= moby_anim_frame_number(a0)) {
                moby_anim_blend_us(a0, 1, (s32)vidcomic_spawner_anim_loop_keyframe_us, vidcomic_spawner_anim_blend_ticks_us);
            }
            a0->anim_speed = vidcomic_spawner_open_anim_speed_us;
        } else {
            if (a0->cur_seq != 0) {
                moby_anim_blend_us(a0, 0, 0, vidcomic_spawner_anim_blend_ticks_us);
            }
            a0->anim_speed = 1.0f;
        }
        break;
    }
    vidcomic_enemy_spawner_upkeep(a0);
}
/* localdecomp:end func_L32_003B5C10 */
