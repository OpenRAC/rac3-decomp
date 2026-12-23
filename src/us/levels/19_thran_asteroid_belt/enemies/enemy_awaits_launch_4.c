#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_003C2CC8 (src/levels/19_thran_asteroid_belt/L19_003C0938.c) */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
extern void func_003BDA38(u8 *a0, s32 a1, u8 *a2);
extern void func_003886E8(void *, void *, f32);
s32 func_00388398(s32);
extern void moby_set_state(void *, int, int);
extern void func_003BD360(void *);
void moby_killed_us(s32, s32, s32);
extern void moby_set_state(void *a0, s32 a1, s32 a2);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L19_003C0E40 */
typedef struct { f32 x, y, z, w; } V_3C2CC8 __attribute__((aligned(16)));
typedef struct { u8 pad[0xD0]; u8 fD0; u8 padD1[0xB]; void *fDC; u8 padE0[0x20]; } LauncherSoundSlot;

__asm__(".extern D_L19_001DE8C0, 4");
__asm__(".extern D_L19_001DE8C4, 4");
__asm__(".extern D_L19_001DE8C8, 4");
__asm__(".extern D_L19_001DE8CC, 4");
__asm__(".extern D_L19_001DE8D0, 4");
__asm__(".extern D_L19_001DE8D4, 4");
__asm__(".extern D_L19_001DE8D8, 4");
__asm__(".extern D_L19_001DE8DC, 4");
__asm__(".extern D_L19_001DE8E0, 4");
__asm__(".extern D_L19_001DE8E4, 4");
__asm__(".extern D_L19_001DF240_003C0E40, 4");
extern s32 launcher_show_aim_debug_us;
extern s32 launcher_hit_cooldown_frames_us;
extern f32 launcher_fire_speed_us;
extern s32 launcher_smoke_count_us;
extern f32 launcher_smoke_size_min_us;
extern f32 launcher_smoke_size_max_us;
extern f32 launcher_smoke_growth_us;
extern f32 launcher_smoke_spread_us;
extern f32 launcher_smoke_speed_min_us;
extern f32 launcher_smoke_speed_max_us;
extern s32 D_L19_001DF240_003C0E40;
extern s32 D_L19_001DF240_003C0E40_b;
extern u8 hero_position_us[];
extern u8 sound_slots_base_us[];

extern s32 level_chunk_is_current_at(void *);
extern f32 func_00388800(void *, void *);
extern void draw_callback2_add(void (*)(u8 *), u8 *);
extern void launcher_aim_debug_draw(u8 *);
extern void *damage_queue_get(void *, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_003BF4F8(void *, void *);
extern void moby_colour_pulse_update_us(void *, void *);
extern void launcher_init(u8 *);
extern s32 func_0037E0F0(void *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 launcher_count_waiting(u8 *);
extern void launcher_next_aim(void *);
extern void func_0039FB08(s32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void func_00389018(void *, s32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 func_00389380(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern u8 *launcher_find_waiting(u8 *);
extern void enemy_launch(u8 *, u128_t *, f32 *);
extern f32 func_0037E250(f32, f32);
extern f32 func_0037E2A8(void);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern s32 func_003894A0(s32, s32, f32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_003C1A60(void *, s32 *, s32 *, s32 *);
extern void int_approach(void *, s32, s32);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 func_L01_0032FE90_003C0E40(u8 *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_0044ED60(void *, s32, void *, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);

void launcher_update_us(u8 *obj) {
    u8 *p;
    u8 *e;
    u8 *s;
    s32 z, y, x;
    V_3C2CC8 v90;
    V_3C2CC8 va0;
    V_3C2CC8 vb0;
    V_3C2CC8 vc0;
    s32 i;
    s32 col;
    f32 r;
    f32 w;
    f32 q;
    f32 q2;

    if (level_chunk_is_current_at(obj + 0x10) != 0) {
        if (obj[0x20] == 0 && func_00388800(obj + 0x10, hero_position_us) < 9.0f) {
            func_003BD360(obj);
            return;
        }
        p = *(u8 **)(obj + 0x68);
        if (launcher_show_aim_debug_us != 0)
            draw_callback2_add(launcher_aim_debug_draw, obj);
        e = damage_queue_get(obj, 0x1170000, 0);
        if (e != 0) {
            if (D_L19_001DF240_003C0E40 >= *(s32 *)(p + 0xA4)) {
                func_0039FE80(2, 0, obj);
                *(f32 *)(p + 0x30) = *(f32 *)(p + 0x30) - *(f32 *)(e + 0x2C);
                if (*(f32 *)(p + 0x30) <= 0.0f)
                    moby_set_state(obj, 5, -1);
                p[0x77] = 0xFF;
                func_003BF4F8(obj, p + 0x70);
                *(s32 *)(p + 0xA4) = D_L19_001DF240_003C0E40_b + launcher_hit_cooldown_frames_us;
            }
            obj[0xA8] = 0xFF;
        }
        if (obj[0x20] != 5)
            moby_colour_pulse_update_us(obj, p + 0x70);
        if (obj[0x20] == 0)
            launcher_init(obj);
        switch (obj[0x20]) {
        case 1:
            if ((D_L19_001DF240_003C0E40_b & 0x1F) == (((s32)obj >> 8) & 0x1F)) {
                if ((*(s32 *)(p + 0x88) == -1 || func_0037E0F0(hero_position_us, *(s32 *)(p + 0x88), 0)) &&
                    (*(s32 *)(p + 0x8C) == -1 || moby_group_count(*(s32 *)(p + 0x8C), -1, 0) == 0))
                    moby_set_state(obj, 2, -1);
            }
            break;
        case 2:
            if (moby_state_entered(obj) != 0) {
                if (*(s32 *)(p + 0x90) < 10)
                    *(s32 *)(p + 0x94) = (s32)((f32)*(s32 *)(p + 0x90) * 60.0f);
                else
                    *(s32 *)(p + 0x94) = *(s32 *)(p + 0x90);
            }
            func_00388398((s32)(p + 0x94));
            if (*(s32 *)(p + 0x98) != 0 && *(s32 *)(p + 0x94) <= 0 &&
                (D_L19_001DF240_003C0E40_b & 0xF) == (((s32)obj >> 8) & 0xF) && launcher_count_waiting(obj) > 0)
                moby_set_state(obj, 3, -1);
            break;
        case 3:
            if (moby_state_entered(obj) != 0) {
                if (*(s32 *)(p + 0xA0) == -1 ||
                    ((LauncherSoundSlot *)(sound_slots_base_us + (*(s32 *)(p + 0xA0) << 7)))->fDC != obj ||
                    ((LauncherSoundSlot *)(sound_slots_base_us + (*(s32 *)(p + 0xA0) << 7)))->fD0 == 0)
                    *(s32 *)(p + 0xA0) = func_0039FE80(1, 4, obj);
                launcher_next_aim(obj);
            }
            angle_approach(p + 0xB0, *(f32 *)(p + 0xAC), p + 0xA8, 0.00043633234f, 0.00043633234f, 0.026179942f, 0);
            func_00389018(p + 0xD0, 2, *(f32 *)(p + 0xB0));
            angle_approach(p + 0xBC, *(f32 *)(p + 0xB8), p + 0xB4, 0.00043633234f, 0.00043633234f, 0.026179942f, 0);
            func_00389018(p + 0x110, 1, 1.5707964f - *(f32 *)(p + 0xBC));
            if (*(u16 *)(obj + 0x96) >= 0x3D && __builtin_fabsf(*(f32 *)(p + 0xB4)) < 0.00029088822f &&
                __builtin_fabsf(*(f32 *)(p + 0xA8)) < 0.00029088822f) {
                if (*(s32 *)(p + 0xA0) != -1 &&
                    ((LauncherSoundSlot *)(sound_slots_base_us + (*(s32 *)(p + 0xA0) << 7)))->fDC == obj &&
                    ((LauncherSoundSlot *)(sound_slots_base_us + (*(s32 *)(p + 0xA0) << 7)))->fD0 != 0)
                    func_0039FB08(*(s32 *)(p + 0xA0));
                *(s32 *)(p + 0xA0) = -1;
                moby_set_state(obj, 4, -1);
            }
            break;
        case 4:
            if (moby_state_entered(obj) != 0) {
                if (obj[0x43] != 1)
                    func_003BE4F0(obj, 1, 0, 0);
                *(s32 *)(p + 0x98) = *(s32 *)(p + 0x98) - 1;
            }
            if (anim_frame_reached_us(obj, 8.0f) != 0) {
                func_0037E4B8(&v90, launcher_fire_speed_us, func_00389380(*(f32 *)(obj + 0xF8), *(f32 *)(p + 0xB0)), *(f32 *)(p + 0xBC));
                func_003BDA38(obj, 2, (u8 *)&va0);
                s = launcher_find_waiting(obj);
                if (s != 0) {
                    enemy_launch(s, (u128_t *)&va0, (f32 *)&v90);
                    func_0039FE80(0, 0, obj);
                    for (i = 0; i < launcher_smoke_count_us; i++) {
                        func_003886E8(&vb0, &v90, func_0037E250(launcher_smoke_speed_min_us, launcher_smoke_speed_max_us));
                        r = func_0037E2A8();
                        func_0037E4B8(&vc0, launcher_smoke_spread_us, r, func_0037E2A8());
                        vec_add_ab(&vb0, &vb0, &vc0);
                        w = func_0037E250(launcher_smoke_size_min_us, launcher_smoke_size_max_us);
                        qzero(&vc0);
                        vb0.w = w;
                        vc0.w = w + launcher_smoke_growth_us;
                        col = func_003894A0(0x60202020, 0x60707070, func_0037E250(0.0f, 1.0f));
                        particle_spawn_three_phase(&va0, &vb0, &vc0, col, 0x30707070, 5, func_0037E1D8(0x1E) + 0x1E, 5, -1);
                    }
                }
            }
            if ((obj[0x60] & 2) && obj[0x42] == obj[0x43]) {
                if (obj[0x42] != 0)
                    func_003BE4F0(obj, 0, 0, 0);
                moby_set_state(obj, 2, -1);
            }
            break;
        case 5:
            if (*(s32 *)(p + 0xA0) != -1 &&
                ((LauncherSoundSlot *)(sound_slots_base_us + (*(s32 *)(p + 0xA0) << 7)))->fDC == obj &&
                ((LauncherSoundSlot *)(sound_slots_base_us + (*(s32 *)(p + 0xA0) << 7)))->fD0 != 0)
                func_0039FB08(*(s32 *)(p + 0xA0));
            *(s32 *)(p + 0xA0) = -1;
            if (-0.2617994f < *(f32 *)(p + 0xBC)) {
                angle_approach(p + 0xBC, -1.5707964f, p + 0xB4, 0.00043633234f, 0.00043633234f, 0.026179942f, 0);
                func_00389018(p + 0x110, 1, 1.5707964f - *(f32 *)(p + 0xBC));
            }
            if (*(u16 *)(obj + 0x96) < 0x3C0) {
                V_3C2CC8 *pv = &v90;
                qzero(&v90);
                v90.z = func_0037E250(0.016666668f, 0.025000002f);
                qzero(&va0);
                v90.w = 0.1f;
                va0.w = 0.2f;
                q = func_0037E2A8();
                q2 = func_0037E250(-0.15f, 0.15f);
                vb0.x = func_00388960(q) * q2;
                vb0.y = func_00388978(q) * q2;
                vb0.z = 0.5f;
                vec_add_ba(&vb0, &vb0, obj + 0x10);
                particle_spawn_three_phase(&vb0, pv, &va0, 0x75000000, 0x60404040,
                                  func_0037E208(5, 10), func_0037E208(0x3C, 0x64),
                                  func_0037E208(0x14, 0x28), -1);
            }
            func_003C1A60(obj, &x, &y, &z);
            int_approach(&x, 0, 2);
            int_approach(&z, 0, 2);
            int_approach(&y, 0, 2);
            moby_set_colour(obj, x, y, z);
            if (*(f32 *)(p + 0x30) < -1.0f)
                moby_set_state(obj, 6, -1);
            break;
        case 6:
            qzero(&v90);
            if (*(s32 *)(p + 0xA0) != -1 &&
                ((LauncherSoundSlot *)(sound_slots_base_us + (*(s32 *)(p + 0xA0) << 7)))->fDC == obj &&
                ((LauncherSoundSlot *)(sound_slots_base_us + (*(s32 *)(p + 0xA0) << 7)))->fD0 != 0)
                func_0039FB08(*(s32 *)(p + 0xA0));
            *(s32 *)(p + 0xA0) = -1;
            func_0039FE80(3, 0, obj);
            func_L01_0032FE90_003C0E40(obj + 0x10, 1.0f, 0, 8, 8, 8, 8, 10, 2, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L01_0044ED60(obj, 0xFFFD, &v90, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                              -1.0f, -1.0f, 1.0f, 1.0f);
            moby_killed_us((s32)obj, 0, 3);
            func_003BD360(obj);
            return;
        }
        if (*(u16 *)(obj + 0x96) < 0xFFFF)
            *(u16 *)(obj + 0x96) = *(u16 *)(obj + 0x96) + 1;
    }
}
/* localdecomp:end func_L19_003C0E40 */
