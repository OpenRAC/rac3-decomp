#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_camera.h"
#include "structs/gameplay_types.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ void *unk_64;
    /* 0x68 */ VeldinExplosiveBreakableUpdateView *unk_68;
} S_83C0_R;
typedef struct {
    /* 0x00 */ u8 unk_00[0x7C];
    /* 0x7C */ u16 unk_7C;
} S_83C0_O;
extern struct CameraTransform camera_transform_us;
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void vec_set_length_us(f32 *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern S_83C0_R *debris_moby_spawn_us(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void burst_l01_effect_update(void);
extern void moby_remove_us(void *);

/* localdecomp:start func_L01_003B6BC0 */
extern f32 D_001DE7B4_sda;
__asm__(".extern D_001DE7B4_sda, 4");
extern f32 D_001DE7B8_sda;
__asm__(".extern D_001DE7B8_sda, 4");

/* When the moby's lookup (`damage_queue_get`) finds an object, plays a sound, spawns a drop via
 * `debris_moby_spawn_us` with a random scale and velocity along that object's vector, sets its callback,
 * then removes the moby. */
void veldin_piece_breakable_update_us(S_83C0_O *a0) {
    f32 vec[4];
    u8 *o;
    f32 s;
    S_83C0_R *r;
    o = (u8 *)damage_queue_get(a0, -1, 0);
    if (o != 0) {
        moby_play_sound_us(0, 0, a0);
        camera_transform_us.shake = 0.2f;
        camera_transform_us.timer = 0x96;
        camera_transform_us.timer_2C = 0;
        vec_set_length_us(vec, o + 0x10, D_001DE7B4_sda * 0.016666668f);
        s = rand_range_us(12.0f, 16.0f);
        r = debris_moby_spawn_us(a0, 2, 0x1A54, 0, (u8 *)a0 + 0x10, (u8 *)a0 + 0xF0, vec, 0xFF, s, D_001DE7B8_sda, rand_int_us(0x78, 0xB4), 0, 0x80);
        r->unk_64 = burst_l01_effect_update;
        a0->unk_7C &= ~1;
        r->unk_68->unk_5F = 5;
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L01_003B6BC0 */
