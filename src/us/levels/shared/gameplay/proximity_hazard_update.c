#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L19_003B8A40 (src/levels/shared/L19_003B8A40.c): push scale 1/6 (60 Hz) and the $gp spin rate at its NTSC-U slot */
/* localdecomp:start func_L19_003B6D90 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B6D90;
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} ProximityHazardClass;
typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[3];
    u8 b39;
    u8 pad3A[4];
    u8 b3E;
    u8 pad3F;
    f32 f40;
    u8 pad44[0x14];
    u8 b58;
    u8 pad59;
    u8 b5A;
    u8 pad5B[0x35];
    s32 w90;
} ProximityHazardVars;
typedef struct {
    u8 pad0[0x10];
    V4_003B6D90 v10;
    u8 b20;
    u8 pad21[3];
    ProximityHazardClass *w24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[4];
    u16 h34;
    u8 pad36[0x32];
    ProximityHazardVars *p68;
    u8 pad6C[0x2C];
    s32 w98;
    u8 pad9C[0xE];
    s16 hAA;
    u8 padAC[0x4C];
    f32 fF8;
} ProximityHazardMoby;

extern f32 proximity_hazard_spin_speed_us;
__asm__(".extern D_L19_001DE6A8, 4");
extern u8 sound_slots_base_us[];
extern u8 hero_position_us[];
extern u8 zero_vector_thran_us[8];
extern s32 level_chunk_is_current_at(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void enemy_roster_add(void *, s32);
extern f32 func_00388800(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void damage_queue_add(s32, void *, s32, void *, void *, f32);
extern void *damage_queue_get(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void func_0039FB08(s32);
extern void blast_pieces_spawn_us(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, s32, s32, f32, s32, s32, s32, s32);
extern void func_L01_0044ED60(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void func_003BD360(void *);
extern f32 func_00389380(f32, f32);

void proximity_hazard_update_us(ProximityHazardMoby *a) {
    ProximityHazardVars *s;
    V4_003B6D90 d;
    f32 dist;

    if (level_chunk_is_current_at((u8 *)a + 0x10) == 0) {
        return;
    }
    s = a->p68;
    if (a->b20 == 0) {
        s->b58 = 0x14;
        s->b5A = 0xE;
        if (s->h34 == 0) {
            s->f30 = 100.0f;
            s->h34 = 100;
        }
        s->b3E = 1;
        s->w90 = -1;
        s->f40 = 1.0f;
        s->b39 = 0;
        a->h34 |= 0x1000;
        moby_set_state(a, 1, -1);
    } else if (a->b20 == 1) {
        s32 id = s->w90;
        u8 *e;
        if (id == -1 || *(s32 *)((e = (u8 *)((id << 7) + (s32)sound_slots_base_us)) + 0xDC) != (s32)a) {
            s->w90 = func_0039FE80(0, 4, a);
        }
        enemy_roster_add(a, 3);
        dist = func_00388800((u8 *)a + 0x10, hero_position_us);
        if (dist < a->f2C * 2.1f / a->w24->f24) {
            vec_sub_ab(&d, hero_position_us, &a->v10);
            func_00388830(&d, &d, 0.16666667f);
            damage_queue_add(*(s32 *)(hero_position_us + 0x2540), a, 0x10001, hero_position_us, &d, 1.0f);
        }
        if (damage_queue_get(a, -1, 0) != 0) {
            moby_set_state(a, 2, -1);
        }
    } else if (a->b20 == 2) {
        if (moby_state_entered(a) != 0) {
            s32 id = s->w90;
            if (id != -1) {
                u8 *e = (u8 *)((id << 7) + (s32)sound_slots_base_us);
                if (*(s32 *)(e + 0xDC) == (s32)a && *(u8 *)(e + 0xD0) != 0) {
                    func_0039FB08(id);
                }
            }
            s->w90 = -1;
            qzero(&d);
            blast_pieces_spawn_us(a, &d, 0, 2.0f, 4.0f, 10, 3, 16, 4.0f, 2.0f, 9.0f, 1.0f, -1, 1, 15.0f, 1, -1, 0, 0x1010001);
            func_0039FE80(1, 0, a);
            func_L01_0044ED60(a, 0x3F, zero_vector_thran_us, 2.0f, 4.0f, 2.0f, 4.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            a->h34 = (a->h34 | 0x41) & 0xEFFF;
            a->w98 = 0;
            moby_sounds_stop(a, 1);
            func_003BD360(a);
            return;
        }
    }
    if (a->hAA != 0x1B28) {
        a->fF8 = func_00389380(a->fF8, proximity_hazard_spin_speed_us);
    }
}
/* localdecomp:end func_L19_003B6D90 */
