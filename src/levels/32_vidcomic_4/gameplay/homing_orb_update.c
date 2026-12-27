#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"
#include "structs/vidcomic_4_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L32_003C4E00 */
void draw_callback_add(void *, void *);
void moby_set_state(void *, s32, s32);
void homing_orb_init(struct Moby *);
void homing_orb_explode(void *);
void homing_orb_chase(void *);
void homing_orb_launch(void *);
extern u8 D_L32_003C4EC8[];

/* Update of a glowing orb that homes in on the hero: state 0 initializes it, 3 is its launch, 2
   the chase and 1 its explosion. */
void homing_orb_update(struct Moby *moby) {
    u8 state;

    state = moby->state;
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
void homing_orb_draw(struct Moby *moby) {
    struct HomingOrbVars *pvars;

    pvars = moby->pvar;
    fx_billboard(&moby->position, homing_orb_texture, homing_orb_color, 0, homing_orb_width_scale * (pvars->unk_10), homing_orb_height, (pvars->roll));
}
/* localdecomp:end func_L32_003C4EC8 */

/* localdecomp:start func_L32_003C4F08 */
#include "vu0.h"

typedef struct HomingOrbVarsLocal {
    u8 pad0[0x10];
    f32 unk_10;
    s32 unk_14;
    u8 pad18[8];
    s32 unk_20;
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
void homing_orb_init(struct Moby *moby) {
    struct HomingOrbVars *pvars = moby->pvar;

    qzero(pvars);
    pvars->unk_14 = -1;
    pvars->unk_10 = homing_orb_base_radius;
    pvars->unk_20 = -1;
    if (homing_orb_emitter_ready == 0) {
        homing_orb_emitter_ready = 1;
        particle_emitter_init((u8 *)&homing_orb_spark_emitter, homing_orb_spark_max_life, homing_orb_spark_min_life, homing_orb_spark_rate,
                          homing_orb_spark_emitter_texture, homing_orb_spark_update);
    }
}
/* localdecomp:end func_L32_003C4F08 */

/* localdecomp:start func_L32_003C4F70 */

struct Moby *moby_spawn(s32, s32);

/* Spawns a homing orb (class 0x1E9B) at pos and returns it, or 0 if there is no free moby. */
struct Moby *homing_orb_spawn(vu0_q *pos) {
    u8 spawn_pos[16] __attribute__((aligned(16)));
    struct Moby *moby;

    *(vu0_q *)spawn_pos = *pos;
    moby = moby_spawn(0x1E9B, 0x30);
    if (moby == 0) {
        return 0;
    }
    moby->state = 0;
    moby->update_dist = 0xFF;
    *(vu0_q *)&moby->position = *(vu0_q *)spawn_pos;
    return moby;
}
/* localdecomp:end func_L32_003C4F70 */

/* localdecomp:start func_L32_003C4FC0 */
extern s32 moby_state_entered(struct Moby *);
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

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
} HomingOrbUpdateBuf;


/* State 1 of the orb, its explosion: damages around it, stops its sound and light, and removes
   it after a short timer. */
void homing_orb_explode(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct HomingOrbExplodeVars *pvars = moby->pvar;
    u8 buf[0x30];
    s32 slot;
    struct SoundSlot *sound_slot;

    if (moby_state_entered(moby) != 0) {
        pvars->unk_18 = homing_orb_explode_frames;
        damage_record_init(buf, moby, zero_vector, 1, 0, 20.0f);
        ((HomingOrbUpdateBuf *)buf)->unk_14 |= 0x30001;
        ball_damage(&moby->position, 1, moby, buf, homing_orb_blast_radius);
        slot = pvars->slot;
        if (slot != -1) {
            sound_slot = sound_slots_base + (slot << 7);
            if (sound_slot->owner == moby && sound_slot->state != 0) {
                sound_stop(slot);
            }
        }
        pvars->slot = -1;
        light_release(pvars->light_handle);
    }
    if (timer_tick(&pvars->unk_18) != 0) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L32_003C4FC0 */
