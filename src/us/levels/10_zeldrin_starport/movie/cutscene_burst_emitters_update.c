#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "structs/movie_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L10_003B3B38 */
#include "vu0.h"


extern f32 D_L10_001DECD8_003B3B38;
extern CutsceneBurstEmittersUpdateCutsceneScene D_L10_001E5F80_003B3B38;
extern Mark *D_L10_001E01D4_003B3B38;
extern Mark *D_L10_001E01D8_003B3B38;
extern u8 D_L10_0023A380_003B3B38[];
typedef struct {
    /* 0x000 */ u8 pad[0x184];
    /* 0x184 */ u8 *unk_184;
} S_21EB98;
extern S_21EB98 D_L10_0021EC18_003B3B38;
extern CutsceneBurstEmitter D_L10_002A1FA0_003B3B38[4];
extern s32 D_L10_001E1580_003B3B38;
extern s32 D_L10_001E1590_003B3B38;

static __inline__ void vcopy_3B5B48(vu0_v4 *d, vu0_v4 *s) { *(vu0_q *)d = *(vu0_q *)s; }
/* Cutscene effect. On frame 1 it takes the bounding box of the matching point records and sets up
   four emitters along its x extent; from frame 71 each emitter repeatedly bursts into sparks and
   debris with a sound. */
void cutscene_burst_emitters_update_us(void *arg) {
    extern f32 rand_range_us(f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern s32 rand_below_us(s32);
    extern f32 rand_range_signed_us(f32, f32);
    extern void vec_scale_us(void *, void *, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec_add_dir_from_angles(void *, void *, f32, f32, f32);
    extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void vec_jitter_us(void *, f32);
#ifdef VERSION_ASIA
    extern void class_sound_play(s32, s32, void *, s32);
#endif

    s32 st;
    s32 i;

    st = D_L10_001E5F80_003B3B38.state;
    if (st == 1) {
        vu0_v4 mn;
        vu0_v4 mx;
        vu0_v4 c;
        vu0_v4 center;
        vu0_v4 size;
        Mark *r;
        s32 cnt;

        cnt = 0;
        for (r = D_L10_001E01D4_003B3B38; r < D_L10_001E01D8_003B3B38; r++) {
            r->unk_1C = 0xFF;
            if (D_L10_0023A380_003B3B38[0x1834] == r->unk_1D) {
                cnt++;
            }
        }
        mx.z = mx.y = mx.x = -9999.0f;
        mn.z = mn.y = mn.x = 9999.0f;
        if (cnt != 0) {
            Mark *q;
            for (q = D_L10_001E01D4_003B3B38; q < D_L10_001E01D8_003B3B38; q++) {
                if (D_L10_0023A380_003B3B38[0x1834] == q->unk_1D) {
                    c.x = q->x;
                    c.y = q->y;
                    c.z = q->z;
                    if (c.x > mx.x) mx.x = c.x;
                    if (c.y > mx.y) mx.y = c.y;
                    if (c.z > mx.z) mx.z = c.z;
                    if (c.x < mn.x) mn.x = c.x;
                    if (c.y < mn.y) mn.y = c.y;
                    if (c.z < mn.z) mn.z = c.z;
                }
            }
        }
        center = mx;
        size = mx;
        center.x = mn.x;
        vec_sub_ab(&D_L10_001E1590_003B3B38, &size, &center);
        center.y = (mx.y + mn.y) * 0.5f;
        center.z = (mx.z + mn.z) * 0.5f;
        *(vu0_v4 *)&D_L10_001E1580_003B3B38 = center;
        for (i = 0; i < 4; i++) {
            D_L10_002A1FA0_003B3B38[i].life = 0;
            D_L10_002A1FA0_003B3B38[i].delay = 0;
        }
    } else if ((u32)(st - 0x18B) < 6) {
        D_L10_001DECD8_003B3B38 = (f32)(st - 0x18B) / 5.0f;
    } else if ((u32)(st - 0x191) < 12) {
        D_L10_001DECD8_003B3B38 = (f32)(0x19C - st) / 10.0f;
        if (1.0f < D_L10_001DECD8_003B3B38) {
            D_L10_001DECD8_003B3B38 = 1.0f;
        }
    }
    if (D_L10_001E5F80_003B3B38.state < 0x47) {
        return;
    }
    for (i = 0; i < 4; i++) {
                vu0_v4 t;
        vu0_v4 d;
        struct Particle *res;

        if (D_L10_002A1FA0_003B3B38[i].life == 0 && D_L10_002A1FA0_003B3B38[i].delay == 0) {
            s32 n;
            s32 k;
            f32 g;
            f32 a0, b0;

            D_L10_002A1FA0_003B3B38[i].life = rand_int_us(20, 25);
            /* BUG: the limits are the wrong way round, so this gives 10 to 13. */
            D_L10_002A1FA0_003B3B38[i].delay = rand_int_us(10, 5);
            vec_scale_us(&t, &D_L10_001E1590_003B3B38, rand_range_us(0.0f, 1.8f));
            vec_add_ba(&D_L10_002A1FA0_003B3B38[i].pos, &D_L10_001E1580_003B3B38, &t);
            qzero(&D_L10_002A1FA0_003B3B38[i].vel);
            a0 = rand_range_us(25.0f, 30.0f);
            b0 = rand_range_us(-3.1415927f, 3.1415927f);
            vec_add_dir_from_angles(&D_L10_002A1FA0_003B3B38[i].vel, &D_L10_002A1FA0_003B3B38[i].vel, a0, b0, rand_range_us(-3.1415927f, 3.1415927f));
            D_L10_002A1FA0_003B3B38[i].vel.x = 0.0f;
            vec_add_ab(&D_L10_002A1FA0_003B3B38[i].pos, &D_L10_002A1FA0_003B3B38[i].pos, &D_L10_002A1FA0_003B3B38[i].vel);
            vec_set_length_us(&D_L10_002A1FA0_003B3B38[i].vel, &D_L10_002A1FA0_003B3B38[i].vel, rand_range_us(4.0f, 6.0f));
            n = rand_int_us(20, 30);
            g = rand_range_us(0.0f, 0.25f);
            for (k = 0; k < n; k++) {
                s32 lt;
                f32 a, b, s, h;

                lt = rand_int_us(90, 120);
                a = rand_range_us(15.0f, 18.0f);
                b = a + a;
                vcopy_3B5B48(&t, &D_L10_002A1FA0_003B3B38[i].pos);
                s = rand_range_us(10.0f, 14.0f);
                h = rand_range_us(-3.1415927f, 3.1415927f);
                vec_add_dir_from_angles(&t, &t, s, h, rand_range_us(-3.1415927f, 3.1415927f));
                vec_sub_ab(&d, &t, &D_L10_002A1FA0_003B3B38[i].pos);
                vec_set_length_us(&d, &d, g);
                d.z += rand_range_us(0.0f, 0.2f);
                res = particle_spawn_spinning_sprite(&t, &d, lt, rand_int_us(-1, 1), 0x7F407FFF, 0x1020FF,
                                        a * 210000.0f, b * 210000.0f, 0.0f, 0);
                if (res != 0) {
                    res->draw_range = 0xF2;
                    res->texture = D_L10_0021EC18_003B3B38.unk_184[3];
                    if (rand_below_us(2) == 0) {
                        res->blend = 0x44;
                    }
                }
                if (rand_below_us(2) == 0) {
                    s32 lt2, life2;

                    vec_set_length_us(&d, &d, rand_range_us(1.5f, 3.0f));
                    lt2 = rand_range_signed_us(2.0f, 5.0f);
                    life2 = rand_int_us(40, 65);
                    res = particle_spawn_sprite_us(&t, &d, life2, 0x7F407FFF, lt2, 0x7F, 0x7F,
                                            rand_range_us(2.0f, 5.0f) * 210000.0f, 0.0f, 0.0f, 1);
                    if (res != 0) {
                        res->draw_range = 0xF2;
                        if (rand_below_us(2) == 0) {
                            res->blend = 0x44;
                        }
                    }
                }
            }
#ifdef VERSION_ASIA
            class_sound_play(0, 0, arg, 0x1F7B);
#endif
        } else if (D_L10_002A1FA0_003B3B38[i].life > 0) {
            D_L10_002A1FA0_003B3B38[i].life--;
            if (D_L10_002A1FA0_003B3B38[i].life >= 11) {
                s32 lt;
                f32 a, b, f;

                t = D_L10_002A1FA0_003B3B38[i].pos;
                qzero(&d);
                vec_jitter_us(&d, 0.15f);
                d.z += rand_range_us(0.0f, 0.2f);
                lt = rand_int_us(50, 70);
                a = rand_range_us(16.0f, 20.0f);
                b = a + a;
                f = (f32)D_L10_002A1FA0_003B3B38[i].life / 20.0f * 0.8f + 0.2f;
                a *= f;
                b *= f;
                res = particle_spawn_spinning_sprite(&t, &d, lt, rand_int_us(-1, 1), 0x7F407FFF, 0x1020FF,
                                        a * 210000.0f, b * 210000.0f, 0.0f, 0);
                if (res != 0) {
                    res->draw_range = 0xF2;
                    res->texture = D_L10_0021EC18_003B3B38.unk_184[3];
                    if (rand_below_us(2) == 0) {
                        res->blend = 0x44;
                    }
                }
                vec_add_ab(&D_L10_002A1FA0_003B3B38[i].pos, &D_L10_002A1FA0_003B3B38[i].vel, &D_L10_002A1FA0_003B3B38[i].pos);
            }
        } else {
            D_L10_002A1FA0_003B3B38[i].delay--;
        }
    }
}
/* localdecomp:end func_L10_003B3B38 */
