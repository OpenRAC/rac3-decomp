#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_003B4200 */
#include "vu0.h"

typedef struct {
    f32 speed;
    f32 trigger_range;
    long saved_color;
    f32 bob_phase;
    f32 bob_offset;
    s32 sound_slot;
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

extern u8 sound_slots_base[];
extern u8 hero[];
extern u8 hero_position[];
extern s32 coll_hit_moby __attribute__((section(".data")));
extern f32 homing_bomb_bob_amplitude __attribute__((section(".sdata")));
extern f32 homing_bomb_bob_degrees_per_second __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE5D0, 4");
__asm__(".extern D_L08_001DE5D4, 4");
extern f32 rand_angle(void);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 vec_distance(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern f32 rand_range(f32, f32);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern void moby_bob(void *, void *, void *, f32, f32, f32);

/* Updates a homing bomb: it hums until the hero comes within range, then flies at him with a
   fuse that blinks red and beeps, and explodes when the fuse runs out. Touching the hero cuts
   the fuse short. */
void homing_bomb_update(void *arg) {
    HomingBombMoby *moby = arg;
    HomingBombVars *pvars = moby->p68;

    switch (moby->b20) {
    case 0:
        pvars->bob_phase = rand_angle();
        moby_set_state(moby, 1, -1);
        break;
    case 1: {
        s32 slot = pvars->sound_slot;
        u8 *sound;
        if (slot == -1 || (sound = sound_slots_base + (slot << 7), *(void **)(sound + 0xDC) != moby) || sound[0xD0] == 0) {
            pvars->sound_slot = moby_play_sound(2, 4, moby);
        }
        if (vec_distance(&moby->pos, hero_position) <= pvars->trigger_range) {
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    case 2: {
        vu0_v4 step __attribute__((aligned(16)));
        s32 hit_hero;
        vec_sub_ba(&step, hero + 0xD0, &moby->pos);
        vec_set_length(&step, &step, pvars->speed * 0.020000001f);
        vec_add_ba(&moby->pos, &step, &moby->pos);
        hit_hero = 0;
        if (coll_sphere_push(&moby->pos, 1, (u8 *)moby, 1.5f) != 0 && coll_hit_moby == *(s32 *)(hero + 0x25C0)) {
            hit_hero = 1;
        }
        if (moby->bBC == 0) {
            moby->bBC = 0x95;
            pvars->saved_color = moby->d38;
            *(s32 *)&pvars->saved_color = *(s32 *)&moby->d38;
        } else if (moby->bBC > 0xC && hit_hero) {
            f32 r = 5.0f;
            moby->bBC = (rand_range(r, 15.0f) * r + 2.0f) / 6.0f;
        }
        if (moby->bBC % 50 == 0x2F || moby->bBC == 0xB) {
            moby_play_sound(0, 0x20, moby);
        }
        if (moby->bBC % 50 >= 0x22 || moby->bBC < 0xC) {
            moby_set_colour(moby, 0xC8, 0x40, 0x40);
        } else {
            moby->d38 = pvars->saved_color;
        }
        if (moby->bBC == 1) {
            moby->d38 = pvars->saved_color;
            moby_set_state(moby, 3, -1);
        }
        moby->bA8 = 0xFF;
        moby->bBC--;
        break;
    }
    case 3:
        moby_play_sound(1, 0x20, moby);
        explosion_spawn((u8 *)&moby->pos, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 2, 1.0f, 0.0f, 4.0f, 2.0f,
            0, 1, 0, 0, 0, 1, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
            0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove(moby);
        return;
    }
    moby_bob(moby, &pvars->bob_phase, &pvars->bob_offset, homing_bomb_bob_amplitude, homing_bomb_bob_degrees_per_second * 0.017453292f * 0.020000001f, -1.0f);
}
/* localdecomp:end func_L08_003B4200 */
