#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/particle.h"

/* localdecomp:start func_L16_003E0EB0 */
extern void vec_random_direction_length(f32 *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern u8 *particle_type_records_kerwan[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 unk_18;
} KerwanBreakableDustObj;


/* Spawns two sprite particles with `particle_spawn_sprite_us` at the given position raised by 1.179, with
 * random upward velocity, life and size, then patches bytes 2 and 3 of each one. */
void kerwan_breakable_dust_us(KerwanBreakableDustObj *obj, vu0_q *vec)
{
    f32 buf[4];
    f32 pos[4];
    s32 i;
    f32 f20;
    s32 a2;
    struct Particle *r;

    *(vu0_q *)pos = *vec;
    pos[2] = obj->unk_18 + 1.179f;
    for (i = 1; i >= 0; i--) {
        vec_random_direction_length(buf, 0.033333335f, 0.058333337f);
        f20 = fabs_asm(buf[2]);
        buf[2] = f20 + rand_range_us(1.0f, 2.5f) * 0.016666668f;
        f20 = rand_range_us(0.08f, 0.14f);
        a2 = rand_int_us(0x5A, 0x96);
        r = particle_spawn_sprite_us(pos, buf, a2, 0x827770, -1, 0x7F, 0x7F, f20 * 210000.0f, f20 * 210000.0f, 0.0026666669f, 0);
        if (r != 0) {
            r->texture = particle_type_records_kerwan[0x61][rand_below_us(3) + 0xA];
            r->blend = 0x44;
        }
    }
}
/* localdecomp:end func_L16_003E0EB0 */
