#include "common.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L21_003B2688 (src/levels/21_obani_draco/L21_003B1A00.c) */
#include "vu0.h"
extern f32 func_0037E250(f32, f32);
extern f32 func_0037E250(f32, f32);

/* localdecomp:start func_L21_003B0AD0 */
extern s32 D_L21_001D6694_003B0AD0;
extern u8 sound_slots_base_us[];
extern s32 class_sound_play(s32, s32, void *, s32);
extern void func_00388830(void *, void *, f32);
extern void func_003886E8(void *, void *, f32);
extern f32 func_0037E250(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void func_0039FB08(s32);
extern void func_003BD360(void *);

typedef struct {
    vu0_v4 dir;
    s32 sound;
    s32 life;
} ObaniFlameShot;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x68 - 0x20];
    ObaniFlameShot *pvar;
    u8 pad6C[0x96 - 0x6C];
    u16 age;
} ChallengeChainMoby;

void obani_flame_shot_update_us(ChallengeChainMoby *m) {
    ObaniFlameShot *s;
    u8 *e;
    s32 idx;
    vu0_v4 v;
    vu0_v4 w[2];
    vu0_v4 p;

    s = m->pvar;
    if (s->sound == -1) {
        goto spawn;
    }
    e = sound_slots_base_us + (s->sound << 7);
    if (*(ChallengeChainMoby **)(e + 0xDC) != m || e[0xD0] == 0) {
spawn:
        if (D_L21_001D6694_003B0AD0 != 2) {
            s->sound = class_sound_play(0, 4, m, 0x1A9C);
        }
    }
    func_00388830(&v, s, 0.25f);
    vec_add_ba(&m->pos, &m->pos, &v);
    func_003886E8(&w[0], &v, -0.5f);
    qzero(&w[1]);
    particle_spawn_flame(&m->pos, w, 5, 0x808080, 3, 0x4F, 0,
                      func_0037E250(0.5f, 0.75f) * 210000.0f, func_0037E250(0.2f, 0.4f) * 210000.0f, 0.0f, 0);
    p = m->pos;
    p.x += rand_range_signed(0.0f, 0.15f);
    p.y += rand_range_signed(0.0f, 0.15f);
    p.z += rand_range_signed(0.0f, 0.15f);
    particle_spawn_flame(&p, w, 5, 0x808080, 7, 0x5F, 0,
                      func_0037E250(0.5f, 0.75f) * 210000.0f, func_0037E250(0.1f, 0.3f) * 210000.0f, 0.0f, 0);
    p.x += rand_range_signed(0.0f, 0.15f);
    p.y += rand_range_signed(0.0f, 0.15f);
    p.z += rand_range_signed(0.0f, 0.15f);
    particle_spawn_flame(&p, w, 5, 0x808080, 0xC, 0x7F, 0,
                      func_0037E250(0.5f, 0.75f) * 210000.0f, func_0037E250(0.2f, 0.4f) * 210000.0f, 0.0f, 0);
    ball_damage_pushed(m, &m->pos, 1, 0, 1, 0, 0.2f, 20.0f, 0.5f);
    m->age++;
    if (s->life < m->age) {
        idx = s->sound;
        if (idx != -1) {
            e = sound_slots_base_us + (idx << 7);
            if (*(ChallengeChainMoby **)(e + 0xDC) == m && e[0xD0] != 0) {
                func_0039FB08(idx);
            }
        }
        s->sound = -1;
        func_003BD360(m);
    }
}
/* localdecomp:end func_L21_003B0AD0 */
