#include "common.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L32_003B37A8 */
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

extern void lobbed_bomb_init(u8 *a0);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern s32 class_sound_play(s32, s32, s32, s32);
extern void lobbed_bomb_arc_point(void *arg0, void *arg1, f32 arg2, f32 arg3, f32 *arg4);
extern void particle_emitter_update(void *, void *);
extern void draw_callback_add(void *, void *);
extern void func_L04_00523E58(s32);
extern void damage_record_init(void *, void *, void *, s32, s32, f32);
extern s32 ball_damage(void *, s32, void *, void *, f32);
extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 lobbed_bomb_trail_emitter[] __attribute__((section(".sdata")));
extern u8 lobbed_bomb_burst_emitter[] __attribute__((section(".sdata")));
extern f32 lobbed_bomb_damage;
__asm__(".extern D_L32_001DECDC, 4");
extern f32 lobbed_bomb_blast_radius;
__asm__(".extern D_L32_001DECE0, 4");
extern s32 lobbed_bomb_burst_frames;
__asm__(".extern D_L32_001DECE4, 4");
extern f32 lobbed_bomb_arc_step;
__asm__(".extern D_L32_001DECF0, 4");
extern f32 lobbed_bomb_trail_scroll_speed;
__asm__(".extern D_L32_001DED2C, 4");

/* Update of a lobbed projectile. State 1 flies it along an arc from start to end while its trail
   particles spawn; state 2 explodes it on arrival (damage and sound), lets the burst particles
   finish and removes the moby. */
void lobbed_bomb_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 previous_pos;
    u8 buf[0x30];
    f32 scroll;

    if (moby[0x20] == 0) {
        lobbed_bomb_init(moby);
        moby_set_state(moby, 1, -1);
    }
    switch (moby[0x20]) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            class_sound_play(8, 0, (s32)moby, 0x19D1);
        }
        *(f32 *)(pvars + 0x34) += lobbed_bomb_arc_step;
        if (1.0f <= *(f32 *)(pvars + 0x34)) {
            moby_set_state(moby, 2, -1);
            break;
        }
        previous_pos = *(vu0_v4 *)(moby + 0x10);
        lobbed_bomb_arc_point(moby, moby + 0x10, -1.0f, 0.01f, (f32 *)(pvars + 0x34));
        vec_sub_ab(pvars + 0x20, moby + 0x10, &previous_pos);
        scroll = *(f32 *)(pvars + 0x48) + lobbed_bomb_trail_scroll_speed;
        *(f32 *)(pvars + 0x48) = scroll - cvtsw_asm(cvtws_asm(scroll));
        if (0.0f < *(f32 *)(pvars + 0x34)) {
            particle_emitter_update(lobbed_bomb_trail_emitter, moby);
            draw_callback_add(func_L04_00523E58, moby);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            u8 *pos = moby + 0x10;
            *(u128_t *)pos = *(u128_t *)(pvars + 0x10);
            damage_record_init(buf, moby, zero_vector, 1, 0, lobbed_bomb_damage);
            *(s32 *)(buf + 0x14) |= 0x30000;
            ball_damage(pos, 1, moby, buf, lobbed_bomb_blast_radius);
            *(s32 *)(pvars + 0x38) = lobbed_bomb_burst_frames;
            class_sound_play(9, 0, (s32)moby, 0x19D1);
        }
        *(f32 *)(pvars + 0x3C) -= lobbed_bomb_arc_step;
        if (*(f32 *)(pvars + 0x3C) < 0.0f) {
            *(f32 *)(pvars + 0x3C) = 0.0f;
        }
        if (0.0f < *(f32 *)(pvars + 0x3C)) {
            particle_emitter_update(lobbed_bomb_burst_emitter, moby);
            draw_callback_add(func_L04_00523E58, moby);
        }
        if (timer_tick(pvars + 0x38) != 0) {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L32_003B37A8 */
