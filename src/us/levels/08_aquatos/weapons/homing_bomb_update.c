#include "common.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L08_003B4200 (src/levels/08_aquatos/L08_003B4200.c) */
/* localdecomp:start func_L08_003B22F0 */
#include "vu0.h"

typedef struct {
    f32 f0;
    f32 f4;
    long d8;
    f32 f10;
    f32 f14;
    s32 i18;
} HomingBombVars;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 pad21[0x38 - 0x21];
    long d38;
    u8 pad40[0x68 - 0x40];
    HomingBombVars *p68;
    u8 pad6C[0xA8 - 0x6C];
    u8 bA8;
    u8 padA9[0xBC - 0xA9];
    u8 bBC;
} HomingBombMoby;

extern u8 sound_slots_base_us[];
extern u8 hero_us[];
extern u8 hero_position_us[];
extern s32 D_L08_001E8A98_003B22F0 __attribute__((section(".data")));
extern f32 homing_bomb_bob_amplitude_us __attribute__((section(".sdata")));
extern f32 homing_bomb_bob_degrees_per_second_us __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE610, 4");
__asm__(".extern D_L08_001DE614, 4");
extern f32 func_0037E2A8(void);
extern s32 func_0039FE80(s32, s32, void *);
extern f32 func_003887C8(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void func_00388830(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 func_0037E250(f32, f32);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 func_L01_0032FE90_003B22F0(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003BD360(void *);
extern void moby_bob(void *, void *, void *, f32, f32, f32);

void homing_bomb_update_us(void *arg) {
    HomingBombMoby *m = arg;
    HomingBombVars *p = m->p68;

    switch (m->b20) {
    case 0:
        p->f10 = func_0037E2A8();
        moby_set_state(m, 1, -1);
        break;
    case 1: {
        s32 idx = p->i18;
        u8 *e;
        if (idx == -1 || (e = sound_slots_base_us + (idx << 7), *(void **)(e + 0xDC) != m) || e[0xD0] == 0) {
            p->i18 = func_0039FE80(2, 4, m);
        }
        if (func_003887C8(&m->pos, hero_position_us) <= p->f4) {
            moby_set_state(m, 2, -1);
        }
        break;
    }
    case 2: {
        vu0_v4 v __attribute__((aligned(16)));
        s32 flag;
        vec_sub_ba(&v, hero_us + 0xD0, &m->pos);
        func_00388830(&v, &v, p->f0 * 0.01666666753590107f);
        vec_add_ba(&m->pos, &v, &m->pos);
        flag = 0;
        if (coll_sphere_push(&m->pos, 1, (u8 *)m, 1.5f) != 0 && D_L08_001E8A98_003B22F0 == *(s32 *)(hero_us + 0x25C0)) {
            flag = 1;
        }
        if (m->bBC == 0) {
            m->bBC = 0xB3;
            p->d8 = m->d38;
            *(s32 *)&p->d8 = *(s32 *)&m->d38;
        } else if (m->bBC > 0xF && flag) {
            f32 r = 5.0f;
            m->bBC = (s32)func_0037E250(r, 15.0f);
        }
        if (m->bBC % 60 == 0x39 || m->bBC == 0xD) {
            func_0039FE80(0, 0x20, m);
        }
        if (m->bBC % 60 >= 0x29 || m->bBC < 0xF) {
            moby_set_colour(m, 0xC8, 0x40, 0x40);
        } else {
            m->d38 = p->d8;
        }
        if (m->bBC == 1) {
            m->d38 = p->d8;
            moby_set_state(m, 3, -1);
        }
        m->bA8 = 0xFF;
        m->bBC--;
        break;
    }
    case 3:
        func_0039FE80(1, 0x20, m);
        func_L01_0032FE90_003B22F0((u8 *)&m->pos, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 2, 1.0f, 0.0f, 4.0f, 2.0f,
            0, 1, 0, 0, 0, 1, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
            0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_003BD360(m);
        return;
    }
    moby_bob(m, &p->f10, &p->f14, homing_bomb_bob_amplitude_us, homing_bomb_bob_degrees_per_second_us * 0.017453292f * 0.01666666753590107f, -1.0f);
}
/* localdecomp:end func_L08_003B22F0 */
