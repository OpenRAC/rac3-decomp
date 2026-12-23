#include "common.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L10_003B9DB0 (src/levels/10_zeldrin_starport/L10_003B9078.c) */
extern void func_003BE4F0(u8 *, s32, s32, s32);

/* localdecomp:start func_L10_003B7CE0 */
typedef int u128_t_3B9DB0 __attribute__((mode(TI)));
typedef struct PickupL10Vars {
    u8 pad0[0x10];
    f32 f10;
    s16 f14;
} PickupL10Vars;
typedef struct PickupL10Moby {
    u8 pad0[0x20];
    u8 f20;
    u8 pad1[0x3];
    u8 *f24;
    u8 pad2[0x4];
    f32 f2C;
    u8 pad3[0x1];
    u8 f31;
    u8 pad4[0x2];
    u16 f34;
    u8 pad5[0xC];
    u8 f42;
    u8 f43;
    u8 pad6[0x1C];
    u8 f60;
    u8 pad7[0x7];
    PickupL10Vars *f68;
    u8 pad8[0x8C];
    f32 fF8;
} PickupL10Moby;
typedef struct T_3B9DB0 { s16 f0; s16 f2; s32 f4; } T_3B9DB0;
extern u8 hero_us[];
extern u8 hero_position_us[];
extern u8 sound_stream_state_us[];
extern u8 wrench_pickup_long_range_us[];
extern T_3B9DB0 D_L10_001DF0B4;
extern f32 pickup_l10_scale_us;
extern s32 D_L10_001DECDC;
__asm__(".extern D_L10_001DE7B0, 4");
__asm__(".extern D_L10_001DF0B4, 16");

void sparkle_burst_at_moby_us(void *);
void moby_hero_scene_start(void *);
void hero_orbit_camera_update(void *);
s32 func_0039C710(void);
void item_give(s32);
void hero_teleport(void *, void *, s32, s32);
void camera_end_current(s32, s32);
s32 func_00399C90(s32, s32);
void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(u8 *, s32, s32, s32);
void message_show(s32, s32, s32);
void func_003BD360(void *);
void hero_anim_set(s32, s32, f32);
s32 moby_state_entered(void *);
s32 func_003883C8(void *);
s32 help_show(s32, s32);
f32 func_00389380(f32, f32);
f32 dist2_xy(void *, void *);

/* Moby state machine: removes itself if a global is set, else tracks the hero, then waits for
 * contact, copies the hero's position, gives items, shows a message and help text and finally
 * removes itself. */
void item_l10_pickup_update(void *m) {
    PickupL10Moby *s = m;
    PickupL10Vars *p;
    u8 *c;
    u8 *g;

    p = s->f68;
    if (s->f20 == 0) {
        if (wrench_pickup_long_range_us[0] != 0) {
            func_003BD360(s);
            return;
        }
        s->f2C = *(f32 *)(s->f24 + 0x24) * pickup_l10_scale_us;
        *(u128_t_3B9DB0 *)p = *(u128_t_3B9DB0 *)((u8 *)s + 0x10);
        p->f10 = s->fF8;
        moby_set_state(s, 1, -1);
    }

    switch (s->f20) {
    case 1:
        s->fF8 = func_00389380(s->fF8, 0.07563094f);
        sparkle_burst_at_moby_us(s);
        if (dist2_xy(hero_position_us, (u8 *)s + 0x10) < 25.0f) {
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
        D_L10_001DF0B4.f4 = 1;
        hero_orbit_camera_update(s);
        *(u128_t_3B9DB0 *)((u8 *)s + 0x10) = *(u128_t_3B9DB0 *)(g + 0x80);
        *(u128_t_3B9DB0 *)((u8 *)s + 0xF0) = *(u128_t_3B9DB0 *)(g + 0x90);
        if (*(u32 *)(g + 0xC08) & 2) {
            hero_anim_set(0, 0, 30.0f);
        }
        if (s->f42 == 1 && (s->f60 & 2)) {
            if (s->f43 != 0) {
                func_003BE4F0((u8 *)s, 0, 0, 0);
            }
            s->f31 = 0;
            s->f34 = s->f34 | 1;
            moby_set_state(s, 5, -1);
        }
        break;
    case 5:
        if (func_003883C8((u8 *)p + 0x14) != 0) {
            item_give(0x1A);
            item_give(7);
            D_L10_001DECDC = 0;
            hero_teleport(hero_position_us, hero_position_us + 0x10, 0, 0);
            camera_end_current(0, 0);
            func_00399C90(0, -1);
            p->f14 = 0x3c;
            moby_set_state(s, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(s)) {
            message_show(0x1B82, 0x78, 0);
        }
        if (func_003883C8((u8 *)p + 0x14) != 0 && help_show(0x1426, 0x114) != 0) {
            func_003BD360(s);
        }
        break;
    }
}
/* localdecomp:end func_L10_003B7CE0 */
