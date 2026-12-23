#include "common.h"
#include "names/us/levels/level_32.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L32_003B7610 (src/levels/32_vidcomic_4/L32_003B7190.c) */
extern void moby_set_state(void *, s32, s32);
s32 func_0039FE80(s32, s32, void *);
void moby_set_state(void *, s32, s32);
#include "vu0.h"
extern s32 func_0039FE80(s32, s32, void *);
extern s32 func_L01_0032FE90_003B5C10(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* localdecomp:start func_L32_003B5C10 */
#include "vu0.h"
typedef struct {
    s32 count;
    s32 end;
    s32 start;
    s32 id;
    u8 pad[0x200];
} VidcomicSpawnWave;

typedef struct {
    u8 pad0[0x80];
    VidcomicSpawnWave e[4];
    s32 slot[4];
    s32 f8D0;
    s32 f8D4;
    f32 f8D8;
    f32 f8DC;
    f32 f8E0;
    f32 f8E4;
    s32 f8E8;
    f32 f8EC;
    f32 f8F0;
} VidcomicSpawnerVars;

extern void *vidcomic_weapon_pickup_spawn(void *, s32, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern s32 moby_state_entered(void *);
extern void vidcomic_enemy_spawner_init_us(u8 *);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E0F0(void *, s32, s32);
extern s32 moby_is_triggered(void *);
extern u8 *enemy_flock_spawn(u8 *, f32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern void func_003888C8(void *, void *, void *);
extern f32 func_003BEB48(f32, f32, f32);
extern s32 vidcomic_enemy_1946_spawn(void *, void *, s32, f32 *, f32 *);
extern void enemy_flock_add(u8 *, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern f32 moby_anim_frame_number(void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void vidcomic_enemy_spawner_upkeep(u8 *);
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

void vidcomic_enemy_spawner_update_us(u8 *a0) {
    VidcomicSpawnerVars *v = *(VidcomicSpawnerVars **)(a0 + 0x68);
    f32 vec[4] __attribute__((aligned(16)));
    f32 fa0;
    f32 fa4;
    s32 frame;
    s32 found;
    s32 i;
    s32 j;
    f32 t;

    switch (a0[0x20]) {
    case 0x42:
        if (moby_state_entered(a0)) {
            func_L01_0032FE90_003B5C10(a0 + 0x10, 0, 25, 20, 20, 20, 45, 1, 0.9f, 0.0f, 0.0f, 2.0f,
                              1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            vidcomic_weapon_pickup_spawn(a0 + 0x10, 3, 10, 0, 0xF0);
            *(s32 *)(a0 + 0x98) = 0;
            *(u16 *)(a0 + 0x34) = (*(u16 *)(a0 + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(a0, 1);
        }
        break;
    case 0:
        vidcomic_enemy_spawner_init_us(a0);
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        v->f8E8++;
        frame = v->f8E8 % v->f8D4;
        found = 0;
        if (func_0037E0F0(hero_position_us, v->f8D0, 0) != 0 && moby_is_triggered(a0) == 0) {
            for (i = 0; i < 4; i++) {
                if (v->e[i].id != -1 && v->e[i].start <= frame && frame <= v->e[i].end) {
                    s32 *slots = v->slot;
                    s32 *slot = &slots[i];
                    if (*slot == 0) {
                        *slot = (s32)enemy_flock_spawn(a0 + 0x10, v->f8EC, v->f8F0);
                    }
                    if (anim_frame_reached_us(a0, D_L32_001DEFC0)) {
                        f32 *pv = vec;
                        t = (f32)(frame - v->e[i].start) / (f32)(v->e[i].end - v->e[i].start);
                        qzero(vec);
                        vec[2] = vidcomic_spawner_spawn_offset_z_us;
                        func_003888C8(pv, pv, a0 + 0xC0);
                        vec_add_ab(vec, vec, a0 + 0x10);
                        fa4 = func_003BEB48(v->f8DC, v->f8D8, t);
                        fa0 = func_003BEB48(v->f8E4, v->f8E0, t);
                        for (j = 0; j < v->e[i].count; j++) {
                            s32 r = vidcomic_enemy_1946_spawn(vec, &v->e[i], 1, &fa0, &fa4);
                            if (slots[i] != 0) {
                                enemy_flock_add((u8 *)slots[i], r);
                            }
                        }
                        func_0039FE80(0, 0, a0);
                    }
                    found = 1;
                } else {
                    s32 *slots = v->slot;
                    s32 *slot = &slots[i];
                    if (*slot != 0) {
                        *(s32 *)(*(u8 **)((u8 *)*slot + 0x68) + 0x88) = 0;
                        *slot = 0;
                    }
                }
            }
        } else {
            v->f8E8 = 0;
        }
        if (found) {
            if (a0[0x43] != 1 || vidcomic_spawner_anim_loop_frame_us <= moby_anim_frame_number(a0)) {
                func_003BE4F0(a0, 1, (s32)vidcomic_spawner_anim_loop_keyframe_us, vidcomic_spawner_anim_blend_ticks_us);
            }
            *(f32 *)(a0 + 0x48) = vidcomic_spawner_open_anim_speed_us;
        } else {
            if (a0[0x43] != 0) {
                func_003BE4F0(a0, 0, 0, vidcomic_spawner_anim_blend_ticks_us);
            }
            *(f32 *)(a0 + 0x48) = 1.0f;
        }
        break;
    }
    vidcomic_enemy_spawner_upkeep(a0);
}
/* localdecomp:end func_L32_003B5C10 */
