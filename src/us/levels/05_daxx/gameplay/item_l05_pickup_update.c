#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L05_003DD3C8 (src/levels/05_daxx/L05_003DD3C8.c) */
/* localdecomp:start func_L05_003DAF20 */
typedef int u128_t __attribute__((mode(TI)));

typedef struct ItemScenePickupVars {
    u8 pad0[0x8];
    f32 f8;
    u8 pad1[0x4];
    f32 f10;
    s16 f14;
} ItemScenePickupVars;

typedef struct ItemScenePickupMoby {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[0x4];
    u8 f20;
    u8 pad2[0x10];
    u8 f31;
    u8 pad3[0x2];
    u16 f34;
    u8 pad4[0xC];
    u8 f42;
    u8 f43;
    u8 pad5[0x1C];
    u8 f60;
    u8 pad6[0x7];
    ItemScenePickupVars *f68;
    u8 pad7[0x44];
    u8 fB0;
    u8 pad8[0x3F];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} ItemScenePickupMoby;

extern u8 hero_us[];
extern u8 hero_position_us[];
extern u8 sound_stream_state_us[];
extern u8 progress_flags_us[];
extern u8 item_owned_1d_us[];
extern s32 hero_camera_mode_us[];
typedef struct T_3DD3C8 { s16 f0; s16 f2; s32 f4; } T_3DD3C8;
extern T_3DD3C8 D_L05_001DF934;
extern s32 D_001D545C_sda_003DAF20;
extern f32 D_001DF220_sda;
extern f32 D_001DF224_sda;
extern s32 D_001DF55C_sda;
__asm__(".extern D_001D545C_sda_003DAF20, 4");
__asm__(".extern D_001DF220_sda, 4");
__asm__(".extern D_001DF224_sda, 4");
__asm__(".extern D_001DF55C_sda, 4");
__asm__(".extern D_L05_001DF934, 16");

void moby_emit_smoke_puff(void *);
void moby_hero_scene_start(void *);
void hero_orbit_camera_update(void *);
void func_0039C710(void);
void item_give(s32);
void hero_teleport(void *, void *, s32, s32);
void camera_end_current(s32, s32);
void progress_flag_set(s32);
void func_00399C90(s32, s32);
void moby_set_state(void *, s32, s32);
void func_003BE4F0(void *, s32, s32, s32);
void message_show(s32, s32, s32);
void checkpoint_save(void *, void *);
void func_003BD360(void *);
void hero_anim_set(s32, s32, f32);
s32 moby_state_entered(void *);
s32 func_003883C8(void *);
s32 help_show(s32, s32);
f32 func_00389380(f32, f32);
f32 vec_distance_squared(void *, void *);
f32 dist2_xy(void *, void *);

/* Per-frame update for a moby that triggers a pickup or message: switches on its state, tests the
 * hero's distance, gives an item, shows help or a message, and removes the moby when done. */
void item_l05_pickup_update(void *m) {
    ItemScenePickupMoby *s = m;
    ItemScenePickupVars *p;
    u8 *c;
    u8 *g;
    s32 r;

    p = s->f68;
    if (s->f20 == 0) {
        if (item_owned_1d_us[0] != 0) {
            if (progress_flags_us[s->fB0 + (D_001D545C_sda_003DAF20 << 4)] & 0x80) {
                func_003BD360(s);
                return;
            }
            s->f31 = 0;
            s->f34 = s->f34 | 1;
            moby_set_state(s, 5, -1);
        } else {
            f32 t;
            *(u128_t *)p = *(u128_t *)((u8 *)s + 0x10);
            p->f10 = s->fF8;
            t = p->f8 + D_001DF220_sda;
            s->fF4 = 1.5707964f;
            s->f18 = t;
            moby_set_state(s, 1, -1);
        }
    }

    switch (s->f20) {
    case 1:
        moby_emit_smoke_puff(s);
        s->fF0 = func_00389380(s->fF0, D_001DF224_sda * 0.017453292f * 0.0166666675f);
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
        D_L05_001DF934.f4 = 1;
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
                moby_set_state(s, 3, -1);
            }
        }
        break;
    case 3:
        if (func_003883C8((u8 *)p + 0x14) != 0) {
            item_give(0x1D);
            {
                u8 *h = hero_us;
                *(s32 *)(h + 0x25FC) = 0x1D;
                D_001DF55C_sda = 0;
                hero_teleport(h + 0x80, h + 0x90, 0, 0);
            }
            camera_end_current(0, 0);
            progress_flag_set(s->fB0);
            p->f14 = 0x3C;
            func_00399C90(0, -1);
            moby_set_state(s, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(s)) {
            message_show(0xD2B, 0x78, 0);
        }
        if (func_003883C8((u8 *)p + 0x14)) {
            if (hero_camera_mode_us[0] == 0) {
                r = help_show(0x1053, 0xC2);
            } else {
                r = help_show(0x1054, 0xC3);
            }
            if (r) {
                func_003BD360(s);
            }
        }
        break;
    case 5:
        if (dist2_xy((u8 *)s + 0x10, hero_position_us) < 72.25f) {
            progress_flag_set(s->fB0);
            checkpoint_save(hero_position_us, hero_position_us + 0x10);
            message_show(0x25A, 0x5A, 0);
            func_003BD360(s);
        }
        break;
    }
}
/* localdecomp:end func_L05_003DAF20 */
