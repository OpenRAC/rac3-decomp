#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_003BDBB8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003BDBB8;
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void aquatos_destructible_small_blast(void *, s32);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void aquatos_destructible_debris_burst(void *, f32, f32);
extern void moby_play_sound(s32, s32, u8 *);
extern void moby_spawn_at_moby(void *, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(u8 *);
extern s32 spark_zero_velocity;
extern s32 aquatos_destructible_blast_frames[] __attribute__((section(".sdata"))); __asm__(".extern D_L08_001DE7C8, 4");

/* Updates a destructible object: once hit, it sets off a series of small explosions for 45
   frames, then breaks into debris with a large explosion, spawns a class 0x1CBB moby and removes
   itself. */
void aquatos_destructible_update(u8 *moby) {
    s32 i;
    V4_003BDBB8 position;
    f32 scale;

    switch (moby[0x20]) {
    case 0:
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        (*(u16 *)(moby + 0x96))++;
        for (i = 0; i < 6; i++) {
            if (*(u16 *)(moby + 0x96) == aquatos_destructible_blast_frames[i]) {
                aquatos_destructible_small_blast(moby, *(u16 *)(moby + 0x96));
            }
        }
        if (*(u16 *)(moby + 0x96) == 45) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        func_L01_00451FE0(moby, 0x1FF, &spark_zero_velocity, 0xFF, 0x3C, 0, 0, 0x23, 0, 3, 1.0f, 3.0f, 1.0f, 3.0f, 8.0f, 20.0f, 1.0f, 1.0f);
        scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        position = *(V4_003BDBB8 *)(moby + 0x10);
        position.z += scale * -2.2f;
        explosion_spawn(&position, 1, 0, 0, 0, 3, 5, 3, scale * 0.5f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 1, 1, 0x1000000, 0, 0x40707F, 0x7F3020, 0x207F20, 0x707F30, 0, 0, 0x7F60A0FF, 0x280000FF, 0x204050, 0);
        aquatos_destructible_debris_burst(moby, 1.2f, -1.5f);
        moby_play_sound(0, 0, moby);
        moby_spawn_at_moby(moby, 0x1CBB, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L08_003BDBB8 */
