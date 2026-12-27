#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_35.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_5.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vidcomic_5_records.h"
#include "structs/particle.h"

extern struct Hero hero_us;

/* localdecomp:start func_L35_003A1480 */
#include "vu0.h"

extern u8 D_L35_001D66B0_003A1480[8];
extern s32 D_L35_001E1DE0;
__asm__(".extern D_L35_001E1DE0, 16");
extern f32 D_L35_001E1DE4;
__asm__(".extern D_L35_001E1DE4, 16");
extern u8 particle_type_textures_vidcomic_l35_us[];
extern s32 D_L35_001DE9E8_003A1480;
extern const f32 D_L35_001DE9D0_003A1480;
extern s32 D_L35_001DE9F8_003A1480;
extern s32 D_L35_001DEA04_003A1480;
extern s32 D_L35_001DEA00_003A1480;
extern f32 D_L35_001DE9EC_003A1480;
extern s32 D_L35_001DE9E0_003A1480;
__asm__(".extern D_L35_001DE9E8_003A1480, 4");
__asm__(".extern D_L35_001DE9D0_003A1480, 4");
__asm__(".extern D_L35_001DE9F8_003A1480, 4");
__asm__(".extern D_L35_001DEA04_003A1480, 4");
__asm__(".extern D_L35_001DEA00_003A1480, 4");
__asm__(".extern D_L35_001DE9EC_003A1480, 4");
__asm__(".extern D_L35_001DE9E0_003A1480, 4");
extern void vidcomic_block_init(u8 *);
extern void vidcomic_block_intact_update(u8 *);
extern void vidcomic_block_chain_break(u8 *);
extern void vidcomic_block_dispose(u8 *);
extern void moby_set_state(u8 *moby, s32 a, s32 b);
extern s32 moby_state_entered(u8 *);
extern void moby_record_motion_us(void *, void *, void *, void *);
extern s32 class_sound_play(s32, s32, u8 *, s32);
extern void moby_set_triggered(void *, s32);
extern void moby_sounds_stop(void *, s32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern s32 func_L30_0034C9F8_003A1480(void *, f32);
extern void particle_emitter_update(void *, void *);
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 timer_tick_us(void *);
extern s32 colour_lerp_us(s32, s32, f32);
extern void moby_set_colour_packed(void *, s32);

/* Update of a breakable vid-comic block: intact (state 1), breaking with debris and sparks (2),
   gone (3) and growing back (4). The variant without pvars+0x98 is removed for good and sets off
   neighboring blocks. */
void vidcomic_breakable_block_update_us(struct Moby *a0) {
    struct VidcomicBlockVars *s2 = a0->pvar;
    vu0_v4 pos = a0->position;
    vu0_v4 rot = a0->rotation;
    vu0_v4 d;
    vu0_v4 v;
    vu0_v4 a;
    struct Particle *p;
    s32 i;
    f32 f;
    struct Hero *g;
    struct VidcomicBreakableBlockTextures *tbl;

    switch (a0->state) {
    case 0:
        vidcomic_block_init((u8 *)a0);
        moby_set_state((u8 *)a0, 1, -1);
        break;
    case 1:
        if (moby_state_entered((u8 *)a0) != 0) {
            a0->opacity = 0x80;
        }
        if (s2->unk_98 != 0) {
            g = &hero_us;
            if (g->pos.z < a0->position.z && (u8 *)g->ground_moby != (u8 *)a0) {
                a0->collision = 0;
            } else {
                a0->collision = a0->pclass->collision;
            }
        } else {
            a0->collision = a0->pclass->collision;
        }
        vidcomic_block_intact_update((u8 *)a0);
        vec_sub_ba(&d, &a0->position, &pos);
        moby_record_motion_us(s2->unk_30, &d, &rot, &a0->rotation);
        break;
    case 2:
        if (moby_state_entered((u8 *)a0) != 0) {
            class_sound_play(1, 0, (u8 *)a0, 0x1D64);
            if ((void *)(void *)s2->moby != 0) {
                moby_set_triggered(s2->moby, 1);
            }
            s2->unk_B0 = D_L35_001DE9E8_003A1480;
            D_L35_001E1DE4 = D_L35_001DE9D0_003A1480;
            a0->collision = 0;
            a0->mode_flags = (*(u16 *)&a0->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(a0, 1);
            crate_debris_spawn_us(a0, 7, D_L35_001D66B0_003A1480, 3.0f, 5.0f, 3.0f, 5.0f, 0xFF, 25.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        }
        s2->fraction = cycle_phase_curve(1, 0, 0, (f32)s2->unk_B0, (f32)D_L35_001DE9E8_003A1480, 1.0f);
        if (func_L30_0034C9F8_003A1480(&a0->position, 1.2f) != 0) {
            particle_emitter_update(&D_L35_001E1DE0, a0);
        }
        tbl = (struct VidcomicBreakableBlockTextures *)particle_type_textures_vidcomic_l35_us;
        for (i = 0; i < 10; i++) {
            rand_direction_us(&a, 0.02500000223517418f, 0.05000000447034836f);
            rand_direction_us(&v, 0.0f, 1.5f);
            vec_add_ab(&v, &v, &a0->position);
            p = particle_spawn_spinning_sprite(&v, &a, 0x1E, rand_int_us(-3, 3), 0x7FFFF38F, 0x10FFF38F, 63000.004f, 42000.0f, 20.0f, 0);
            if (p != 0) {
                p->texture = rand_below_us(3) != 0 ? (((u8 *)tbl->unk_1FC))[rand_int_us(1, 3)] : *(u8 *)tbl->unk_D4;
                p->blend = rand_below_us(2) != 0 ? 0x44 : 0x48;
            }
        }
        if (s2->unk_98 == 0 && s2->unk_B0 < D_L35_001DE9E8_003A1480 - D_L35_001DE9F8_003A1480) {
            vidcomic_block_chain_break((u8 *)a0);
        }
        if (timer_tick_us(&s2->unk_B0) != 0) {
            vidcomic_block_dispose((u8 *)a0);
        }
        break;
    case 3:
        if (moby_state_entered((u8 *)a0) != 0) {
            a0->collision = 0;
            a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(a0, 1);
            s2->unk_B0 = D_L35_001DEA04_003A1480;
        }
        if (timer_tick_us(&s2->unk_B0) != 0) {
            moby_set_state((u8 *)a0, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered((u8 *)a0) != 0) {
            struct MobyClass *m = a0->pclass;
            s32 n = D_L35_001DEA00_003A1480 - 1;
            a0->mode_flags &= 0xFFBE;
            a0->mode_flags |= m->mode_flags & 0x1000;
            a0->collision = m->collision;
            s2->unk_B0 = n;
        }
        f = cycle_phase_curve(1, 0, 0, (f32)s2->unk_B0, (f32)D_L35_001DEA00_003A1480, 1.0f);
        s2->fraction = f;
        a0->opacity = (s32)(f * 128.0f);
        moby_set_colour_packed(a0, colour_lerp_us(0x8000C4C4, 0x80808080, s2->fraction));
        if (s2->fraction > D_L35_001DE9EC_003A1480) {
            a0->collision = a0->pclass->collision;
        } else {
            a0->collision = 0;
        }
        if (timer_tick_us(&s2->unk_B0) != 0) {
            s2->unk_90 = D_L35_001DE9E0_003A1480;
            moby_set_state((u8 *)a0, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L35_003A1480 */
