#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_ui_records.h"
#include "common.h"
#include "structs/particle.h"
typedef struct {
    /* 0x00 */ u8 pad[20];
    /* 0x14 */ s32 id;
    /* 0x18 */ u8 pad2[8];
} E_31ABE0;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/ui_types.h"
extern E_31ABE0 D_L01_00274600_0031B0A0[];

/* localdecomp:start func_L01_0031B0A0 */
/* localdecomp:start func_L01_0031B0A0 */
#include "vu0.h"
extern u8 D_L01_001DC860_0031B0A0[];
extern void gravity_direction_us(void *, void *, s32);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern int random_next_us(void);

/* Draw callback of the acid mod: for each active slot, three times spawns a rising drip particle
   at a random point around its target. */
void acid_mod_fx_us(void) {
    s32 i;
    for (i = 0; i < 30; i++) {
        if (D_L01_00274600_0031B0A0[i].id != 0) {
            Acid *e = (Acid *)&D_L01_00274600_0031B0A0[i];
            vu0_v4 pos;
            vu0_v4 p;
            vu0_v4 vel;
            s32 j;
            f32 *o;
            gravity_direction_us((u8 *)e->owner + 0x10, &pos, 1);
            vec_scale_us(&pos, &pos, e->owner[3] * 0.00097649999f * 0.8f);
            o = e->owner;
            pos.x += o[0] * 0.00097649999f;
            pos.y += o[1] * 0.00097649999f;
            pos.z += o[2] * 0.00097649999f;
            for (j = 0; j < 3; j++) {
                f32 s, a, b;
                s32 n;
                struct Particle *r;
                AcidDripColors cols;
                qzero(&vel);
                vel.z = rand_range_us(0.0166666675f, 0.0250000022f);
                s = e->owner[3] * 0.00097649999f * rand_range_us(0.5f, 0.75f);
                a = rand_angle_us();
                b = rand_angle_us();
                dir_from_angles_us(&p, s, a, b);
                o = e->owner;
                p.x += o[0] * 0.00097649999f;
                p.y += o[1] * 0.00097649999f;
                p.z += o[2] * 0.00097649999f;
                n = rand_int_us(1, 5);
                r = particle_spawn_smoke_us(&p, 0.0f, 1.0f, 1.01f, rand_range_us(0.25f, 1.0f) * 210000.0f, n, &vel, 0x802040, 1);
                cols = *(AcidDripColors *)D_L01_001DC860_0031B0A0;
                if (r != 0) {
                    SmokeData *q = &r->data.smoke;
                    s32 k = random_next_us() % 2;
                    u8 c = cols.c[k * 4];
                    r->timer = 0x23;
                    r->blend = c;
                    r->draw_range = 0x44;
                    q->drift.w = 5.0f;
                    q->state = 3;
                    q->alpha = rand_int_us(0x40, 0x80);
                    q->fade_frames = r->timer;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_0031B0A0 */
