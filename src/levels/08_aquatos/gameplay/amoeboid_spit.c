#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L08_00311438 */
extern u8 *moby_spawn(s32, s32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern u8 sound_slots_base[];

/* Spawns the projectile (class 0xB7F) for owner a0 with velocity a1 at position a2; a4 is kept
   in pvars for steering and a5 is the damage. Returns the moby, or 0. */
u8 *amoeboid_spit(u8 *owner, u128_t *velocity, u128_t *position, s32 unused, s32 target, f32 damage) {
    u8 *moby;
    u8 *pvars;
    u8 *sound;
    s32 sound_slot;
    moby = moby_spawn(0xB7F, 0x80);
    if (moby != 0) {
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        moby[0x20] = 0;
        pvars = *(u8 **)(moby + 0x68);
        *(long *)(moby + 0x38) = *(long *)(owner + 0x38);
        *(u128_t *)(moby + 0x10) = *position;
        *(u128_t *)pvars = *velocity;
        *(u8 **)(pvars + 0x10) = owner;
        *(f32 *)(pvars + 0x14) = damage;
        *(f32 *)(pvars + 0x18) = rand_angle();
        *(f32 *)(pvars + 0x1C) = rand_range(0.25132743f, 0.7539823f);
        *(f32 *)(pvars + 0x20) = 1.0f;
        *(s32 *)(pvars + 0x24) = target;
        moby[0x23] = 0x5D;
        *(u16 *)(moby + 0x34) |= 0x100;
        *(f32 *)(moby + 0x2C) = rand_range(0.01f, 0.0125f) * *(f32 *)(pvars + 0x20);
        sound_slot = *(s32 *)(pvars + 0x28);
        if (sound_slot != -1) {
            sound = sound_slots_base + (sound_slot << 7);
            if (*(u8 **)(sound + 0xDC) != moby || sound[0xD0] == 0) {
                *(s32 *)(pvars + 0x28) = moby_play_sound(0, 4, moby);
            }
        } else {
            *(s32 *)(pvars + 0x28) = moby_play_sound(0, 4, moby);
        }
    }
    return moby;
}
/* localdecomp:end func_L08_00311438 */

/* localdecomp:start func_L08_003115B0 */
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern void glow_billboard_draw(void *, s32, f32, s32, f32, s32, s32, f32);

/* Draws the projectile's two glows, an orange one and a smaller dim one, sized by its scale.
   Both states draw the same thing. */
void fireball_draw_glow(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    switch (moby[0x20]) {
    case 0: {
        f32 size = *(f32 *)(moby + 0x2C) * 45.0f * *(f32 *)(pvars + 0x20);
        s32 alpha = rand_int(0x5F, 0x6F);
        f32 inner_size;
        s32 inner_alpha;
        glow_billboard_draw(moby + 0x10, 0x103080, size, alpha, rand_angle(), 0xB, 2, 1.0f);
        inner_size = *(f32 *)(moby + 0x2C) * 45.0f * 0.5f * *(f32 *)(pvars + 0x20);
        inner_alpha = rand_int(0x6F, 0x7F);
        glow_billboard_draw(moby + 0x10, 0x3F3F3F, inner_size, inner_alpha, rand_angle(), 0xB, 2, 1.0f);
        return;
    }
    case 1: {
        f32 size = *(f32 *)(moby + 0x2C) * 45.0f * *(f32 *)(pvars + 0x20);
        s32 alpha = rand_int(0x5F, 0x6F);
        f32 inner_size;
        s32 inner_alpha;
        glow_billboard_draw(moby + 0x10, 0x103080, size, alpha, rand_angle(), 0xB, 2, 1.0f);
        inner_size = *(f32 *)(moby + 0x2C) * 45.0f * 0.5f * *(f32 *)(pvars + 0x20);
        inner_alpha = rand_int(0x6F, 0x7F);
        glow_billboard_draw(moby + 0x10, 0x3F3F3F, inner_size, inner_alpha, rand_angle(), 0xB, 2, 1.0f);
        return;
    }
    }
}
/* localdecomp:end func_L08_003115B0 */
