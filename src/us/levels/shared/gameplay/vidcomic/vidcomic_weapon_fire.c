#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L30_004E6AD0 (src/levels/shared/L30_004E6AD0.c) */
typedef struct {
    u8 pad0[0x25C0];
    u8 *p25C0;
    s32 w25C4;
} VidcomicHeroStateView;
extern VidcomicHeroStateView hero_us;
extern void hero_anim_set(s32, s32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void vidcomic_weapon_fire_us(s32);

/* localdecomp:start func_L30_004E2BD0 */
typedef struct VidcomicHeroFireView {
    u8 pad0[0x1B04];
    s32 x1B04;
    u8 pad1[0x1B10 - 0x1B08];
    void *x1B10;
    u8 pad2[0x1B24 - 0x1B14];
    u8 *x1B24;
    u8 pad3[0x25C0 - 0x1B28];
    u8 *x25C0;
    s32 x25C4;
    u8 pad4[0x25E9 - 0x25C8];
    u8 x25E9;
    u8 pad5;
    u8 x25EB;
} VidcomicHeroFireView;

typedef struct VidcomicMuzzlePoint {
    f32 v[4];
} VidcomicMuzzlePoint;

extern f32 vidcomic_aim_angle(void);
extern void vidcomic_muzzle_point(VidcomicMuzzlePoint *, f32);
extern void hero_anim_layer_play_us(s32, s32, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_0039FE80(s32, s32, void *);
extern void class_sound_play(s32, s32, u8 *, s32);
extern void vidcomic_missile_spawn(VidcomicMuzzlePoint *, f32);
extern void vidcomic_bomb_spawn(VidcomicMuzzlePoint *, f32);
extern void vidcomic_fireball_spawn(VidcomicMuzzlePoint *, f32);
extern void *vidcomic_flamethrower_spawn(void *);

/* Sets the hero's flag bytes and picks the hero animation by the hero state (0x9A or 0xA3), then by
 * the mode at +0x1B04 plays sounds and calls one of the L30 effect helpers (`vidcomic_missile_spawn`,
 * 0034E298, 003465D8, 00350DA0). */
void vidcomic_weapon_fire_us(s32 a0) {
    VidcomicMuzzlePoint v;
    f32 f;
    u8 *obj;

    ((VidcomicHeroFireView *)&hero_us)->x25E9 = 1;
    ((VidcomicHeroFireView *)&hero_us)->x25EB = a0;
    f = vidcomic_aim_angle();
    vidcomic_muzzle_point(&v, f);
    if (((VidcomicHeroFireView *)&hero_us)->x25C4 == 0x9A) {
        hero_anim_set(((VidcomicHeroFireView *)&hero_us)->x1B04 == 4 ? 0x3F : 0xF, 0, 4.0f);
    } else if (((VidcomicHeroFireView *)&hero_us)->x25C4 == 0xA3) {
        s32 a;

        a = ((VidcomicHeroFireView *)&hero_us)->x1B04 == 4 ? 0x17 : 0x19;

        if (((VidcomicHeroFireView *)&hero_us)->x25C0[0x43] != 0x10) {
            s32 off = ((VidcomicHeroFireView *)&hero_us)->x1B04 == 4;
            if (((VidcomicHeroFireView *)&hero_us)->x25C0[0x43] % 3 == 2) {
                off = 2;
                if (((VidcomicHeroFireView *)&hero_us)->x1B04 == 4) {
                    off = 0;
                }
            }
            if (((VidcomicHeroFireView *)&hero_us)->x25C0[0x43] % 3 == 0) {
                off = 1;
                if (((VidcomicHeroFireView *)&hero_us)->x1B04 == 4) {
                    off = 2;
                }
            }
            a = ((VidcomicHeroFireView *)&hero_us)->x25C0[0x43] + off;
        }
        hero_anim_set(a, 0, 4.0f);
    } else if (((VidcomicHeroFireView *)&hero_us)->x1B04 != 4) {
        hero_anim_layer_play_us(1, 0x3E, 0, 0);
    }
    obj = ((VidcomicHeroFireView *)&hero_us)->x1B24;
    if (obj != 0 && !((*(u8 **)(obj + 0x24))[0xC] < 2) && obj[0x43] != 1) {
        func_003BE4F0(obj, 1, 0, 5);
    }
    switch (((VidcomicHeroFireView *)&hero_us)->x1B04) {
    case 0:
        break;
    case 2:
        func_0039FE80(0x1F, 0, ((VidcomicHeroFireView *)&hero_us)->x25C0);
        vidcomic_missile_spawn(&v, f);
        break;
    case 3:
        class_sound_play(0, 0, ((VidcomicHeroFireView *)&hero_us)->x1B24, 0x1C7D);
        vidcomic_bomb_spawn(&v, f);
        break;
    case 4:
        if (((VidcomicHeroFireView *)&hero_us)->x1B10 == 0) {
            ((VidcomicHeroFireView *)&hero_us)->x1B10 = vidcomic_flamethrower_spawn(((VidcomicHeroFireView *)&hero_us)->x25C0);
        }
        break;
    case 1:
    case 5:
        func_0039FE80(0, 0, ((VidcomicHeroFireView *)&hero_us)->x25C0);
        vidcomic_fireball_spawn(&v, f);
        break;
    }
}
/* localdecomp:end func_L30_004E2BD0 */
