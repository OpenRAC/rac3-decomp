#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/05_daxx/gameplay/triggered_explosive_update.h"

/* localdecomp:start func_L05_00355098 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} ExplosiveDebrisVelocity;

extern u8 *moby_array;
__asm__(".extern D_001DFB9C_sda, 4");
extern s32 frame_counter;
extern u8 world_up_vector[] __attribute__((section(".sdata")));
extern u8 hero_position[];

extern s32 moby_is_triggered(void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void blast_pieces_spawn(void *, void *, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_set_triggered(void *, s32);
extern void moby_remove(void *);
extern f32 vec_distance_xy(void *, void *);

/* Update of an explosive moby. Once triggered it throws debris and blast pieces, plays its
   sound, triggers the moby at pvars+0x70 and removes itself. Until then, if pvars+0x74 is
   non-zero, it checks every eighth frame whether the hero is within that horizontal distance and
   if so writes pvars+0x78 to its byte +0xBC. */
void triggered_explosive_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    ExplosiveDebrisVelocity velocity __attribute__((aligned(16)));
    s32 linked_id;

    if (moby[0x20] == 0) {
        *(s32 *)(pvars + 0x6C) |= 1;
        moby[0x20] = 1;
    }
    if (moby_is_triggered(moby) != 0) {
        qzero(&velocity);
        velocity.z = 0.120000005f;
        func_L01_00451FE0(moby, 0x3F, &velocity, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        blast_pieces_spawn(moby, world_up_vector, 0, 0.5f, 1.0f, 5.0f, 2.5f, 9.0f, 1.5f, 15.0f, 10, 3, 0x10, -1, 1, 1, -1, 0, 0x01010001);
        moby_play_sound(0, 0, moby);
        linked_id = *(s32 *)(pvars + 0x70);
        if (linked_id != -1) {
            moby_set_triggered(moby_array + (linked_id << 8), 1);
        }
        moby_remove(moby);
    } else if (*(f32 *)(pvars + 0x74) != 0.0f) {
        if (moby[0xBC] == 0 && (frame_counter & 7) == (((s32)moby >> 8) & 7)) {
            if (vec_distance_xy(hero_position, moby + 0x10) < *(f32 *)(pvars + 0x74)) {
                moby[0xBC] = pvars[0x78];
            }
        }
    }
}
/* localdecomp:end func_L05_00355098 */
