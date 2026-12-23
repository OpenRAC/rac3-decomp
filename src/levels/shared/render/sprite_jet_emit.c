#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_003C73B8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003C73B8;
typedef struct { u8 pad0[0x10]; u8 *f10; } S_003C73B8;
__asm__(".extern D_L08_001DE878, 4");
__asm__(".extern D_L08_001DE87C, 4");
__asm__(".extern D_L08_001DE880, 4");
__asm__(".extern D_L08_001DE884, 4");
__asm__(".extern D_L08_001DE888, 4");
__asm__(".extern D_L08_001DE88C, 4");
__asm__(".extern D_L08_001DE890, 4");
__asm__(".extern D_L08_001DE894, 4");
__asm__(".extern D_L08_001DE898, 4");
__asm__(".extern D_L08_001DE89C, 4");
__asm__(".extern D_L08_001DE8A0, 4");
extern s32 sprite_jet_sprites_per_frame;
extern s32 sprite_jet_sprite_life_ticks;
extern s32 sprite_jet_glare_life_ticks;
extern s32 sprite_jet_sprite_color;
extern s32 sprite_jet_sprite_end_color;
extern s32 sprite_jet_sprite_alt_color;
extern f32 sprite_jet_sprite_start_size;
extern f32 sprite_jet_sprite_end_size;
extern f32 sprite_jet_spread;
extern f32 sprite_jet_sprite_speed;
extern f32 sprite_jet_sprite_gravity;
extern S_003C73B8 particle_type_textures;
extern void rand_direction(void *, f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void particle_spawn_glare(void *, void *, s32, f32);

/* Emits one frame of spinning sprites around a point, thrown in random directions on top of a
   base velocity and fading in over the first 50 counts of pvars +0x10; about one call in six
   also throws a glare. */
void sprite_jet_emit(u8 *moby, V4_003C73B8 *origin, V4_003C73B8 *base_velocity) {
    V4_003C73B8 pos;
    V4_003C73B8 vel;
    u8 *pvars;
    s32 i;
    s32 color;
    u8 alpha;
    f32 spread;
    u8 *particle;

    pvars = *(u8 **)(moby + 0x68);
    pos = *origin;
    if (*(s32 *)(pvars + 0x10) < 50) {
        alpha = (*(s32 *)(pvars + 0x10) * 127.0f) / 50.0f;
    } else {
        alpha = 127;
    }
    for (i = 0; i < sprite_jet_sprites_per_frame; i++) {
        spread = sprite_jet_spread * *(f32 *)(pvars + 0x14);
        rand_direction(&vel, spread * 0.5f, spread);
        vec_add_ab(&vel, &vel, base_velocity);
        vec_set_length(&vel, &vel, rand_range(sprite_jet_sprite_speed * 0.5f, sprite_jet_sprite_speed) * 0.020000001f);
        if (rand_below(4) != 0) {
            color = sprite_jet_sprite_alt_color;
        } else {
            color = sprite_jet_sprite_color;
        }
        color |= alpha << 24;
        particle = particle_spawn_spinning_sprite(&pos, &vel, (sprite_jet_sprite_life_ticks * 5 + 2) / 6, rand_int(-2, 2), color, sprite_jet_sprite_end_color,
                              sprite_jet_sprite_start_size * 210000.0f, sprite_jet_sprite_end_size * 210000.0f,
                              rand_range(sprite_jet_sprite_gravity * 0.3f, sprite_jet_sprite_gravity), 0);
        if (particle != 0) {
            particle[2] = *particle_type_textures.f10;
            particle[3] = rand_below(2) ? 0x48 : 0x44;
        }
    }
    if (rand_below(6) == 0) {
        particle_spawn_glare(&pos, &vel, (rand_int(sprite_jet_glare_life_ticks - 5, sprite_jet_glare_life_ticks) * 5 + 2) / 6, rand_range(40.0f, 80.0f) * 0.00040000002f);
    }
}
/* localdecomp:end func_L08_003C73B8 */
