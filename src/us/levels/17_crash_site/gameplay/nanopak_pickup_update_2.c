#include "common.h"
#include "names/us/levels/level_17.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L17_003BF000 (src/levels/17_crash_site/L17_003BE8C8.c) */
#include "vu0.h"
extern void moby_set_state(u8 *, s32, s32);

/* localdecomp:start func_L17_003BD2C0 */
typedef int u128_t __attribute__((mode(TI)));

typedef struct NanopakPickupVars {
    u8 pad0[0x8];
    f32 f8;
    u8 pad1[0x4];
    f32 f10;
    s16 f14;
} NanopakPickupVars;

typedef struct NanopakPickupMoby {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[0x4];
    u8 f20;
    u8 pad2[0x3];
    struct { u8 pad[0x24]; f32 f24; } *f24;
    u8 pad3[0x4];
    f32 f2C;
    u8 pad4[0x1];
    u8 f31;
    u8 pad5[0x2];
    u16 f34;
    u8 pad6[0xC];
    u8 f42;
    u8 f43;
    u8 pad7[0x1C];
    u8 f60;
    u8 pad8[0x7];
    NanopakPickupVars *f68;
    u8 pad9[0x84];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} NanopakPickupMoby;

extern u8 hero_us[];
extern u8 hero_position_us[];
extern u8 sound_stream_state_us[];
extern u8 hero_has_nanopak_us[];
extern u8 nanopak_is_new_us[];
typedef struct T_3BF000 { s16 f0; s16 f2; s32 f4; } T_3BF000;
extern T_3BF000 D_L17_001DEDB4_003BD2C0;
extern f32 nanopak_pickup_scale_us;
extern f32 nanopak_pickup_hover_height_us;
extern f32 nanopak_pickup_spin_degrees_us;
extern s32 D_L17_001DE9DC_003BD2C0;
__asm__(".extern D_L17_001DE6AC, 4");
__asm__(".extern D_L17_001DE6B0, 4");
__asm__(".extern D_L17_001DE6B4, 4");
__asm__(".extern D_L17_001DE9DC_003BD2C0, 4");
__asm__(".extern D_L17_001DEDB4_003BD2C0, 16");

void moby_emit_smoke_puff(void *);
void moby_hero_scene_start(void *);
void hero_orbit_camera_update(void *);
void func_0039C710(void);
void hero_teleport(void *, void *, s32, s32);
void camera_end_current(s32, s32);
s32 func_00399C90(s32, s32);
s32 func_00399F90(void);
void moby_set_state(u8 *, s32, s32);
void func_003BE4F0(void *, s32, s32, s32);
void message_show(s32, s32, s32);
void func_003BD360(void *);
void hero_anim_set(s32, s32, f32);
s32 moby_state_entered(void *);
s32 func_003883C8(void *);
s32 help_show(s32, s32);
f32 func_00389380(f32, f32);
f32 vec_distance_squared(void *, void *);

/* Steps a pickup moby's state machine: removes itself if a global flag is set, spins in state 1 and
 * reacts to the hero's closeness, and in state 2 follows the hero's position and runs help or
 * message display. */
void nanopak_pickup_update_us(void *m) {
    NanopakPickupMoby *s = m;
    NanopakPickupVars *p;
    u8 *c;
    u8 *g;

    p = s->f68;
    if (s->f20 == 0) {
        if (hero_has_nanopak_us[0] != 0) {
            func_003BD360(s);
            return;
        } else {
            f32 t;
            *(u128_t *)p = *(u128_t *)((u8 *)s + 0x10);
            p->f10 = s->fF8;
            s->f2C = s->f24->f24 * nanopak_pickup_scale_us;
            t = p->f8 + nanopak_pickup_hover_height_us;
            s->fF4 = 1.5707964f;
            s->f18 = t;
            moby_set_state((u8 *)s, 1, -1);
        }
    }

    switch (s->f20) {
    case 1:
        moby_emit_smoke_puff(s);
        s->fF0 = func_00389380(s->fF0, nanopak_pickup_spin_degrees_us * 0.017453292f * 0.016666668f);
        if (vec_distance_squared((u8 *)s + 0x10, hero_position_us) < 9.0f) {
            moby_hero_scene_start(s);
        }
        break;
    case 2:
        c = sound_stream_state_us;
        if (*(s16 *)(c + 0x76) == 0) {
            if (*(s16 *)(c + 0x9E) == 3 && *(s16 *)(c + 0x98) < 0x1B58) {
                if (moby_state_entered(s)) {
                    func_0039C710();
                }
            }
        }
        g = hero_us;
        *(s16 *)(g + 0x1DC) = 3;
        D_L17_001DEDB4_003BD2C0.f4 = 1;
        hero_orbit_camera_update(s);
        *(u128_t *)((u8 *)s + 0x10) = *(u128_t *)(g + 0x80);
        *(u128_t *)((u8 *)s + 0xF0) = *(u128_t *)(g + 0x90);
        if (*(u32 *)(g + 0xC08) & 2) {
            hero_anim_set(0, 0, 30.0f);
        }
        if (s->f42 == 1) {
            moby_emit_smoke_puff(s);
            if (s->f60 & 2) {
                if (s->f43 != 0) {
                    func_003BE4F0(s, 0, 0, 0);
                }
                s->f31 = 0;
                s->f34 = s->f34 | 1;
                moby_set_state((u8 *)s, 3, -1);
            }
        }
        break;
    case 3:
        if (func_003883C8((u8 *)p + 0x14) != 0) {
            message_show(0xAF7, -1, 0);
            hero_has_nanopak_us[0] = 1;
            nanopak_is_new_us[0] = 1;
            func_00399F90();
            s->f31 = 0;
            s->f34 = s->f34 | 1;
            D_L17_001DE9DC_003BD2C0 = 0;
            hero_teleport(hero_position_us, hero_position_us + 0x10, 0, 0);
            camera_end_current(0, 0);
            func_00399C90(0, -1);
            p->f14 = 0x3c;
            moby_set_state((u8 *)s, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(s)) {
            message_show(0xAF7, 0x78, 0);
        }
        if (func_003883C8((u8 *)p + 0x14)) {
            if (help_show(0x1627, 0x138)) {
                func_003BD360(s);
            }
        }
        break;
    }
}
/* localdecomp:end func_L17_003BD2C0 */
