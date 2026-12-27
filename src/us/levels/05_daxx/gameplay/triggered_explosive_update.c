#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/daxx.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vector.h"

/*
 * NTSC-U version of `triggered_explosive_update`: 60 Hz vec.z 0.1f (PAL 0.12f), NTSC-U level data
 * addresses.
 */
/* localdecomp:start func_L05_003540C0 */


extern u8 *D_001DFC1C_sda;
__asm__(".extern D_001DFC1C_sda, 4");
extern s32 frame_counter_daxx_us;
extern u8 D_L05_001D9B20[] __attribute__((section(".sdata")));
extern u8 hero_position_us[];

extern s32 moby_is_triggered(void *);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void blast_pieces_spawn_us(void *, void *, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_set_triggered(void *, s32);
extern void moby_remove_us(void *);
extern f32 vec_distance_xy_us(void *, void *);

/* Update of an explosive moby. Once triggered it throws debris and blast pieces, plays its sound,
   triggers the moby at pvars+0x70 and removes itself. */
void triggered_explosive_update_us(struct Moby *a0) {
    struct TriggeredExplosiveVars *v = a0->pvar;
    Vec4f vec __attribute__((aligned(16)));
    s32 id;

    if (a0->state == 0) {
        v->unk_6C |= 1;
        a0->state = 1;
    }
    if (moby_is_triggered(a0) != 0) {
        qzero(&vec);
        vec.z = 0.100000009f;
        crate_debris_spawn_us(a0, 0x3F, &vec, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        blast_pieces_spawn_us(a0, D_L05_001D9B20, 0, 0.5f, 1.0f, 5.0f, 2.5f, 9.0f, 1.5f, 15.0f, 10, 3, 0x10, -1, 1, 1, -1, 0, 0x01010001);
        moby_play_sound_us(0, 0, a0);
        id = v->linked_id;
        if (id != -1) {
            moby_set_triggered(D_001DFC1C_sda + (id << 8), 1);
        }
        moby_remove_us(a0);
    } else if (v->unk_74 != 0.0f) {
        if (a0->class_byte == 0 && (frame_counter_daxx_us & 7) == (((s32)a0 >> 8) & 7)) {
            if (vec_distance_xy_us(hero_position_us, &a0->position) < v->unk_74) {
                a0->class_byte = v->class_byte;
            }
        }
    }
}
/* localdecomp:end func_L05_003540C0 */
