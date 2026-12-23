#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L13_003B8010 (src/levels/13_holostar_studios_ratchet/L13_003B8010.c) */
#include "vu0.h"

/* localdecomp:start func_L13_003B60D0 */
typedef struct {
    s32 w0;
    s32 w4;
    f32 f8;
    f32 fC;
    s32 w10;
    s32 w14;
    s32 w18;
    f32 f1C;
    f32 f20;
    s32 w24;
    s32 w28;
} TyhrranoidLauncherVars;

__asm__(".extern D_L13_001DF61C, 4");
extern u8 (*moby_array_base_holostar_us)[0x100];
extern s32 frame_counter_holostar_us;
extern vu0_v4 (*cuboid_table_holostar_us)[8];
extern u8 item_owned_us[];
extern u8 hero_position_us[];
extern void func_003BD360(void *);
extern s32 func_0037E0F0(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern void progress_flag_set(s32);
extern f32 func_003BEB48(f32, f32, f32);
extern void *one_eyed_tyhrranoid_find_waiting(s32);
extern f32 func_00388A28(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void one_eyed_tyhrranoid_launch(void *, void *, void *);

void tyhrranoid_launcher_update_holostar_us(u8 *self) {
    TyhrranoidLauncherVars *v = *(TyhrranoidLauncherVars **)(self + 0x68);
    vu0_v4 out;
    vu0_v4 pos;
    vu0_v4 dir;

    if (self[0x20] == 0) {
        if (v->w24 != 0 && item_owned_us[0x1D] != 0) {
            func_003BD360(self);
            return;
        }
        if (func_0037E0F0(hero_position_us, v->w0, 0) != 0) {
            moby_set_state(self, 1, -1);
        }
        if (v->w28 >= 0) {
            if (v->w10 == -1 || moby_array_base_holostar_us[v->w10][0x20] == 0xFE ||
                moby_array_base_holostar_us[v->w10][0x20] == 0xFD) {
                progress_flag_set(v->w28);
            }
        }
    }
    if (self[0x20] == 1) {
        void *m;
        f32 f;
        f32 a;
        if (func_0037E0F0(hero_position_us, v->w0, &out) == 0) {
            moby_set_state(self, 0, -1);
            return;
        }
        f = func_003BEB48(v->f8, v->fC, (out.z + 1.0f) * 0.5f);
        if (v->w14 + (s32)(60.0f / f) < frame_counter_holostar_us) {
            m = one_eyed_tyhrranoid_find_waiting(v->w4);
            if (m != 0) {
                f32 dirAng = func_00388A28(out.x, out.y);
                a = func_00389380(dirAng, rand_range_signed(0.0f, v->f20 * 0.017453292f));
                pos = cuboid_table_holostar_us[v->w18][3];
                dir.x = func_00388960(a) * v->f1C;
                dir.y = func_00388978(a) * v->f1C;
                dir.z = 0.0f;
                vec_add_ab(&dir, &pos, &dir);
                one_eyed_tyhrranoid_launch(m, &pos, &dir);
                v->w14 = frame_counter_holostar_us;
            }
        }
    }
}
/* localdecomp:end func_L13_003B60D0 */
