#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L32_003C4E00 */
void draw_callback_add(void *, void *);
void moby_set_state(void *, s32, s32);
void homing_orb_init(void *);
void homing_orb_explode(void *);
void homing_orb_chase(void *);
void homing_orb_launch(void *);
extern u8 D_L32_003C4EC8[];

/* Update of a glowing orb that homes in on the hero: state 0 initializes it, 3 is its launch, 2
   the chase and 1 its explosion. */
void homing_orb_update(void *moby) {
    u8 state;

    state = *(u8 *)((u8 *)moby + 0x20);
    switch (state) {                              /* irregular */
    case 1:
        homing_orb_explode(moby);
        return;
    case 2:
        homing_orb_chase(moby);
        draw_callback_add(D_L32_003C4EC8, moby);
        return;
    case 0:
        homing_orb_init(moby);
        moby_set_state(moby, 3, -1);
        return;
    case 3:
        homing_orb_launch(moby);
        draw_callback_add(D_L32_003C4EC8, moby);
        return;
    }
}
/* localdecomp:end func_L32_003C4E00 */

/* localdecomp:start func_L32_003C4EC8 */
void fx_billboard(void *, s32, s32, s32, f32, f32, f32);
extern s32 homing_orb_color;
extern s32 homing_orb_texture;
extern f32 homing_orb_width_scale;
extern f32 homing_orb_height;

/* Draw callback of the homing orb: a sprite sized and rotated from its pvars. */
void homing_orb_draw(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    fx_billboard(moby + 0x10, homing_orb_texture, homing_orb_color, 0, homing_orb_width_scale * (*(f32 *)((u8 *)pvars + 0x10)), homing_orb_height, (*(f32 *)((u8 *)pvars + 0x1C)));
}
/* localdecomp:end func_L32_003C4EC8 */

/* localdecomp:start func_L32_003C4F08 */
#include "vu0.h"

typedef struct HomingOrbVars {
    u8 pad0[0x10];
    f32 f10;
    s32 f14;
    u8 pad18[8];
    s32 f20;
} HomingOrbVars;

extern s32 homing_orb_spark_emitter;
__asm__(".extern D_L32_001E25F8, 16");
extern f32 homing_orb_base_radius;
extern s32 homing_orb_emitter_ready;
extern f32 homing_orb_spark_rate;
extern s32 homing_orb_spark_max_life;
extern s32 homing_orb_spark_min_life;
extern s32 homing_orb_spark_emitter_texture;
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void homing_orb_spark_update(void *);

/* Initializes the homing orb: clears pvars, sets its size, marks no light or sound and sets up
   the shared particle emitter the first time. */
void homing_orb_init(void *moby) {
    HomingOrbVars *pvars = *(HomingOrbVars **)((u8 *)moby + 0x68);

    qzero(pvars);
    pvars->f14 = -1;
    pvars->f10 = homing_orb_base_radius;
    pvars->f20 = -1;
    if (homing_orb_emitter_ready == 0) {
        homing_orb_emitter_ready = 1;
        particle_emitter_init((u8 *)&homing_orb_spark_emitter, homing_orb_spark_max_life, homing_orb_spark_min_life, homing_orb_spark_rate,
                          homing_orb_spark_emitter_texture, (void *)homing_orb_spark_update);
    }
}
/* localdecomp:end func_L32_003C4F08 */

/* localdecomp:start func_L32_003C4F70 */
typedef int u128_t __attribute__((mode(TI)));

u8 *moby_spawn(s32, s32);

/* Spawns a homing orb (class 0x1E9B) at pos and returns it, or 0 if there is no free moby. */
u8 *homing_orb_spawn(u128_t *pos) {
    u8 spawn_pos[16] __attribute__((aligned(16)));
    u8 *moby;

    *(u128_t *)spawn_pos = *pos;
    moby = moby_spawn(0x1E9B, 0x30);
    if (moby == 0) {
        return 0;
    }
    moby[0x20] = 0;
    moby[0x30] = 0xFF;
    *(u128_t *)(moby + 0x10) = *(u128_t *)spawn_pos;
    return moby;
}
/* localdecomp:end func_L32_003C4F70 */

/* localdecomp:start func_L32_003C4FC0 */
extern s32 moby_state_entered(u8 *);
extern void damage_record_init(void *, void *, void *, s32, s32, f32);
extern void ball_damage(void *, s32, void *, void *, f32);
extern void sound_stop(s32);
extern void light_release(void *);
extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern s32 homing_orb_explode_frames;
extern f32 homing_orb_blast_radius;
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 sound_slots_base[];

/* State 1 of the orb, its explosion: damages around it, stops its sound and light, and removes
   it after a short timer. */
void homing_orb_explode(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 buf[0x30];
    s32 slot;
    u8 *sound_slot;

    if (moby_state_entered(moby) != 0) {
        *(s32 *)(pvars + 0x18) = homing_orb_explode_frames;
        damage_record_init(buf, moby, zero_vector, 1, 0, 20.0f);
        *(s32 *)(buf + 0x14) |= 0x30001;
        ball_damage(moby + 0x10, 1, moby, buf, homing_orb_blast_radius);
        slot = *(s32 *)(pvars + 0x20);
        if (slot != -1) {
            sound_slot = sound_slots_base + (slot << 7);
            if (*(s32 *)(sound_slot + 0xDC) == (s32)moby && *(u8 *)(sound_slot + 0xD0) != 0) {
                sound_stop(slot);
            }
        }
        *(s32 *)(pvars + 0x20) = -1;
        light_release(pvars + 0x14);
    }
    if (timer_tick(pvars + 0x18) != 0) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L32_003C4FC0 */
