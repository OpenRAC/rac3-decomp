#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/particle.h"

extern s32 current_level_mp_us;
extern f32 rand_range_mp_us(f32, f32);
extern f32 func_L39_005B25C8_0051E930(void);
extern s32 rand_below_mp_us(s32);
extern s32 rand_int_mp_us(s32, s32);
extern void dir_from_angles_us(vu0_v4 *, f32, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);

/* localdecomp:start func_L39_0051E930 */
__asm__(".extern D_L39_0024145C, 16");
extern u8 particle_texture_table_mp_us[];
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x184];
    /* 0x184 */ u8 *unk_184;
} MpBlastDirtSprayData;


/* Spawns 5 sprite particles with particle_spawn_sprite at the given place, each with random speed,
 * angle and size, rotated by the moby's matrix, with a colour chosen by the current level or
 * material (0x20, 0x29, 0x2A). */
void mp_blast_dirt_spray_us(u8 *a0, void *a1) {
    f32 v[4];
    f32 speed, yaw, size;
    u32 c;
    struct Particle *r;
    s32 i;
    MpBlastDirtSprayData *g = particle_texture_table_mp_us;

    for (i = 0; i < 5; i++) {
        speed = rand_range_mp_us(7.5f, 15.0f) * NTSC_FRAME_TIME;
        yaw = func_L39_005B25C8_0051E930();
        dir_from_angles_us((vu0_v4 *)v, speed, yaw, rand_range_mp_us(DEG_TO_RAD(25.0f), DEG_TO_RAD(80.0f)));
        vec_rotate_by_matrix_us(v, v, a0 + 0xC0);
        size = rand_range_mp_us(0.06f, 0.22f);
        c = rand_below_mp_us(3) != 0 ? 0x605129 : 0x5A523E;
        switch (current_level_mp_us) {
        case 0x20:
            c = rand_below_mp_us(3) != 0 ? 0x364E4E : 0x688383;
            break;
        case 0x29:
            c = rand_below_mp_us(3) != 0 ? 0x605129 : 0x5A523E;
            break;
        case 0x2A:
            c = rand_below_mp_us(3) != 0 ? 0x263438 : 0x273538;
            break;
        }
        r = particle_spawn_sprite_us(a1, v, rand_int_mp_us(0x5A, 0x96), c, -2, 0x7F, 0x7F, size * 210000.0f, size * 210000.0f, 0.00433333357796073f, 0);
        if (r != 0) {
            r->texture = (g->unk_184)[rand_below_mp_us(3) + 0xA];
            r->blend = 0x44;
        }
    }
}
/* localdecomp:end func_L39_0051E930 */
