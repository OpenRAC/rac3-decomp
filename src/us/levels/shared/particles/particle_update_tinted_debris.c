#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004760C8 (src/levels/shared/L01_00472C98.c). */
#include "common.h"
#include "vu0.h"
extern u8 func_0037E208(s32, s32);
extern s32 func_003894A0(s32, s32, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern s32 func_003883C8(void *);
extern void func_003C7CE0(u8 *);
extern void vec_copy_unless_flag(void *, void *);
#include "vu0.h"
extern u8 func_0037E208(s32, s32);
#include "vu0.h"
extern s32 func_003883C8(void *p);
extern void func_003C7CE0(u8 *a0);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern s32 func_003883C8(void *p);
extern void func_003C7CE0(u8 *a0);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero_us;
extern s32 func_003883C8(void *p);
extern void func_003C7CE0(u8 *);
extern s32 func_003894A0(s32, s32, f32);
extern u8 *D_L01_00221174_00472888[];
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero_us;
extern u8 game_camera_us[];
extern u8 *D_L01_00221174_00472888[];
#include "vu0.h"


/* localdecomp:start func_L01_00472888 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero_us;
typedef struct { u8 pad[0x140]; f32 x, y; } DebrisCameraView;
extern u8 game_camera_us[];
extern u8 *D_L01_00221174_00472888[];
void particle_update_tinted_debris_us(u8 *particle)
{
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 func_003894A0(s32, s32, f32);
    extern f32 func_00388A28(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern u8 func_0037E208(s32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern s32 func_003883C8(void *);
    extern void func_003C7CE0(u8 *);
    vu0_v4 pos, velocity;
    vu0_v4 *vp;
    u8 *state = particle + 0x20;
    f32 angle, heading;
    s32 life, spin;
    u8 *created;
    vec_copy_unless_flag(particle + 0x10, particle + 0x10);
    if (state[0x1C] == 0) {
        *(s32 *)(particle + 4) = func_003894A0(0x4FBF2323, 0x4F202020, (f32)*(s16 *)(particle + 10) * *(f32 *)(state + 0x10));
    } else if (state[0x1C] == 1) {
        if (*(f32 *)(particle + 0x18) > *(f32 *)(state + 0x14)) {
            __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "+m"(*(vu0_v4 *)(particle + 0x10)) : "m"(*(vu0_v4 *)(particle + 0x20)) : "vf1", "vf2");
            *(f32 *)(state + 8) -= *(f32 *)(state + 12);
        } else if (state[0x1D]) {
            heading = func_00388A28(hero_us.pos.x - ((DebrisCameraView *)game_camera_us)->x, hero_us.pos.y - ((DebrisCameraView *)game_camera_us)->y);
            rand_range_signed(1.0f, 2.0f);
            pos.x = *(f32 *)(particle + 0x10) + rand_range_signed(0.0f, 0.15f);
            pos.y = *(f32 *)(particle + 0x14) + rand_range_signed(0.0f, 0.15f);
            pos.z = *(f32 *)(particle + 0x18) + 0.1f;
            angle = func_00389380(heading, rand_range_signed(0.0f, -6.2831855f));
            velocity.x = func_00388960(angle) * 0.0333333351f;
            velocity.y = func_00388978(angle) * 0.0333333351f;
            vp = &velocity;
            velocity.z = 0.0f;
            life = (func_0037E208(10, 30));
            spin = func_0037E208(-2, -4);
            created = particle_spawn_sprite(&pos, vp, life, 0x303030, spin, 127, 0, 189000.0f, 84000.0f, 0.0f, 0);
            if (created) {
                u8 texture = D_L01_00221174_00472888[0][0];
                created[3] = 0x48;
                created[2] = texture;
            }
            state[0x1D] = 0;
        }
    } else if (state[0x1C] == 2) {
        *(s32 *)(particle + 4) = func_003894A0(0x232323, 0x7F232323, (f32)*(s16 *)(particle + 10) * *(f32 *)(state + 0x10));
    }
    if (func_003883C8(particle + 10) && state[0x1C] == 0) {
        state[0x1C] = 1;
        *(s16 *)(particle + 10) = 300;
    } else if (func_003883C8(particle + 10) && state[0x1C] == 1) {
        state[0x1C] = 2;
        *(s16 *)(particle + 10) = 150;
        *(f32 *)(state + 0x10) = 0.00666666683f;
    } else if (func_003883C8(particle + 10) && state[0x1C] == 2) {
        func_003C7CE0(particle);
    }
}
/* localdecomp:end func_L01_00472888 */
