#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L05_00362810 (src/levels/05_daxx/L05_003619F0.c) */
extern void moby_set_state(s32, s32, s32);

/* localdecomp:start func_L05_003614F8 */
typedef struct MobyRiseVars {
    f32 f0;
    s32 w4;
    f32 f8;
    s32 wC;
} MobyRiseVars;

typedef struct MobyRiseMoby {
    char pad0[0x18];
    f32 f18;
    char pad1[0x20 - 0x1C];
    u8 b20;
    char pad2[0x68 - 0x21];
    MobyRiseVars *p68;
} MobyRiseMoby;

struct S_362968;
void moby_rise_init(struct S_362968 *a0);
s32 func_0039FE80(void *, s32, void *);
void func_0039FB08(s32);
void func_003BEC60(f32 *, void *, f32, f32, f32, f32);

extern u8 sound_slots_base_us[];
__asm__(".extern D_001A30B0, 16");
extern f32 D_001DDA78_sda;
extern f32 D_001DDA7C_sda;
__asm__(".extern D_001DDA78_sda, 4");
__asm__(".extern D_001DDA7C_sda, 4");

/* Per-frame moby update: runs `moby_rise_init`, then in state 2 plays a looping sound while f18 is
 * below a limit and eases it via approach_eased; when it passes the limit stops the sound and sets
 * state 3. */
void moby_rise_update_us(MobyRiseMoby *a0) {
    MobyRiseVars *p;
    u8 *e;
    s32 w;
    s32 k;
    f32 t;
    f32 u;

    moby_rise_init(a0);
    p = a0->p68;
    k = a0->b20;
    if (k != 2) {
        if (k < 3) {
            if (k == 1) {
                moby_set_state((s32) a0, 2, -1);
            }
        }
    } else {
        if (a0->f18 < p->f0) {
            if (p->wC == -1) {
                p->wC = func_0039FE80(0, 4, a0);
            } else {
                e = sound_slots_base_us + (p->wC << 7);
                if (*(void **) (e + 0xDC) != a0 || e[0xD0] == 0) {
                    p->wC = func_0039FE80(0, 4, a0);
                }
            }
            t = D_001DDA78_sda;
            u = D_001DDA7C_sda;
            func_003BEC60(&a0->f18, &p->w4, p->f0, t, t, u);
        } else {
            w = p->wC;
            if (w != -1) {
                e = sound_slots_base_us + (w << 7);
                if (*(void **) (e + 0xDC) == a0 && e[0xD0] != 0) {
                    func_0039FB08(w);
                }
            }
            p->wC = -1;
            moby_set_state((s32) a0, 3, -1);
        }
    }
}
/* localdecomp:end func_L05_003614F8 */
