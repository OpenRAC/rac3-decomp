#include "common.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L34_003553E8 (src/levels/34_vidcomic_3/L34_003553E8.c) */
/* localdecomp:start func_L34_003545F8 */
#include "vu0.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    s32 fC;
} VidcomicLiftVars;

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x20 - 0x1C];
    u8 f20;
    u8 pad21[0x68 - 0x21];
    VidcomicLiftVars *f68;
} VidcomicLiftMoby;

typedef struct {
    u8 pad0[0x80];
    f32 f80;
    f32 f84;
    f32 f88;
} VidcomicLiftHeroView;

extern u8 sound_slots_base_us[];
extern VidcomicLiftHeroView hero_us;
extern void *hero_ground_moby_us[];
extern f32 vidcomic_lift_return_speed_us;
extern f32 vidcomic_lift_rise_speed_us;
extern f32 vidcomic_lift_ride_min_x_us;
extern f32 vidcomic_lift_ride_max_x_us;
__asm__(".extern D_L34_001DDA38, 4");
__asm__(".extern D_L34_001DDA3C, 4");
__asm__(".extern D_L34_001DDA40, 4");
__asm__(".extern D_L34_001DDA44, 4");
extern void moby_set_state(void *, s32, s32);
extern void func_0039FB08(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern f32 game_spring(f32 *, f32, f32 *, f32, f32, f32);

void vidcomic_lift_update(VidcomicLiftMoby *p) {
    VidcomicLiftVars *q = p->f68;
    u8 *e;

    switch (p->f20) {
    case 0:
        q->f0 = p->f18;
        q->f4 = 144.5f;
        q->fC = -1;
        moby_set_state(p, 1, -1);
        break;
    case 1:
        if (q->fC != -1) {
            e = sound_slots_base_us + (q->fC << 7);
            if (*(void **)(e + 0xDC) == p && e[0xD0] != 0) {
                func_0039FB08(q->fC);
            }
        }
        q->fC = -1;
        if (hero_ground_moby_us[0] == p && p->f18 < q->f4 - 1.0f) {
            moby_set_state(p, 2, -1);
        }
        break;
    case 2:
        if (vidcomic_lift_ride_min_x_us < hero_us.f80 && hero_us.f80 < vidcomic_lift_ride_max_x_us) {
            if (q->fC == -1) {
                q->fC = func_0039FE80(0, 4, p);
            } else {
                e = sound_slots_base_us + (q->fC << 7);
                if (*(void **)(e + 0xDC) != p || e[0xD0] == 0) {
                    q->fC = func_0039FE80(0, 4, p);
                }
            }
            if (game_spring(&p->f18, q->f4, &q->f8, 0.00027777778450399637f, 0.00027777778450399637f, vidcomic_lift_rise_speed_us * 0.01666666753590107f) < 0.01f) {
                moby_set_state(p, 1, -1);
            }
        } else {
            if (q->fC != -1) {
                e = sound_slots_base_us + (q->fC << 7);
                if (*(void **)(e + 0xDC) == p && e[0xD0] != 0) {
                    func_0039FB08(q->fC);
                }
            }
            q->fC = -1;
        }
        if (hero_us.f88 < p->f18) {
            moby_set_state(p, 3, -1);
        }
        break;
    case 3:
        if (q->fC == -1) {
            q->fC = func_0039FE80(0, 4, p);
        } else {
            e = sound_slots_base_us + (q->fC << 7);
            if (*(void **)(e + 0xDC) != p || e[0xD0] == 0) {
                q->fC = func_0039FE80(0, 4, p);
            }
        }
        if (hero_ground_moby_us[0] == p) {
            moby_set_state(p, 2, -1);
        }
        if (fabs_asm(game_spring(&p->f18, q->f0, &q->f8, 0.0055555556900799274f, 0.0027777778450399637f, vidcomic_lift_return_speed_us * 0.01666666753590107f)) < 0.01f) {
            moby_set_state(p, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L34_003545F8 */
