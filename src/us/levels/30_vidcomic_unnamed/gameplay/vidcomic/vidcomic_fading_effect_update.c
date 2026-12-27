#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_003B1FD0 */

typedef struct {
    u8 pad00[0x20];
    f32 unk_20;
    u8 pad24[4];
    s32 unk_28;
    s32 unk_2C;
} G_003B1FD0;

__asm__(".extern D_001DED2C_sda, 4");
__asm__(".extern D_001DED30_sda, 4");
__asm__(".extern D_001DED48_sda, 4");
__asm__(".extern D_001DED70_sda, 4");
__asm__(".extern D_001DED74_sda, 4");
__asm__(".extern D_001DED78_sda, 4");
__asm__(".extern D_001DED7C_sda, 4");
__asm__(".extern D_001DEC68_sda, 4");
extern f32 D_001DED2C_sda;
extern s32 D_001DED30_sda;
extern s32 D_001DED48_sda;
extern f32 D_001DED70_sda;
extern s32 D_001DED74_sda;
extern f32 D_001DED78_sda;
extern f32 D_001DED7C_sda;
extern u16 D_001DEC68_sda;
extern G_003B1FD0 D_L30_001E22C0_003B1FD0;
__asm__(".extern D_L30_001E22C0_003B1FD0, 16");
extern void vidcomic_explosion_flash_us(void *);
extern void vidcomic_moving_rays_spawn_us(void *, s32);
extern void vidcomic_explosion_debris_us(void *, s32);
extern void vidcomic_explosion_draw();
extern void moby_set_state(void *, s32, s32);
extern void draw_callback_add(void *, void *);
extern s32 timer_tick_short_us(void *);
extern void moby_remove_us(void *);

/* Fading effect moby: state 0 sets up its params and a global block, state 1 decays its color bytes
 * and grows two floats each frame while registering a draw callback, until timer_tick_short ends
 * it, state 2 removes the moby. */
void vidcomic_fading_effect_update_us(struct Moby *self) {
    struct VidcomicExplosionVars *v = self->pvar;
    f32 t;
    f32 a;
    f32 b;

    switch (self->state) {
    case 0:
        vidcomic_explosion_flash_us(&self->position);
        vidcomic_moving_rays_spawn_us(self, D_001DED48_sda);
        vidcomic_explosion_debris_us(self, D_001DED30_sda);
        D_L30_001E22C0_003B1FD0.unk_20 = D_001DED70_sda;
        D_L30_001E22C0_003B1FD0.unk_28 = D_001DED74_sda;
        D_L30_001E22C0_003B1FD0.unk_2C = 0;
        moby_set_state(self, 1, -1);
        v->frames_left = D_001DEC68_sda;
        break;
    case 1:
        t = (f32)v->frames_left;
        a = t / (t + 1.5f);
        b = t / (t + D_001DED2C_sda);
        v->spin = v->spin + D_001DED78_sda;
        v->shrink = v->shrink + D_001DED7C_sda;
        v->unk_0C = (s32)((f32)v->unk_0C * b);
        v->unk_0D = (s32)((f32)v->unk_0D * b);
        v->unk_0E = (s32)((f32)v->unk_0E * a);
        v->unk_0F = (s32)((f32)v->unk_0F * b);
        draw_callback_add(vidcomic_explosion_draw, self);
        if (timer_tick_short_us(v) != 0) {
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        moby_remove_us(self);
        break;
    }
}
/* localdecomp:end func_L30_003B1FD0 */
