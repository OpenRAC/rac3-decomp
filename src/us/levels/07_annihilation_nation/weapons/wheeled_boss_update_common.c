#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of PAL func_L07_003B3160. */
/* localdecomp:start func_L07_003B18A0 */
typedef struct { u8 b[16]; } WheeledBossDamageData;
extern u8 zero_vector_l07_us[] __attribute__((section(".sdata")));
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, f32, f32, f32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32);
extern s32 func_0037E1D8(s32);
extern s32 sound_stream_queue_add(u8, s32, u8, s16);
extern s32 func_003883C8(void *);
extern s32 damage_queue_get(void *, s32, s32);
extern f32 moby_hit_damage_us(void *, s32);
extern void func_0039FE80(s32, s32, void *);
extern void item_damage_tally_add(void *, s32, f32);
extern void func_003BF4F8(void *, void *);
extern void moby_colour_pulse_update_us(void *, void *);
extern void moby_set_colour_packed(void *, s32);
extern void skill_point_award(s32);
extern void moby_set_colour(void *, s32, s32, s32);
extern void func_L01_0044ED60(void *, s32, void *, f32, f32, f32, f32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32);
extern void sound_stream_queue_clear(void);
extern void enemy_group_kill(void *);
extern s32 arena_controller_target_zone(s32);
extern void wheeled_boss_exhaust(u8 *);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern void wheeled_boss_update_pose(u8 *);

void wheeled_boss_update_common(u8 *m) {
    u8 *p = *(u8 **)(m + 0x68);
    WheeledBossDamageData saved;
    f32 amount, previous;
    s32 hit;

    if (m[0x20] == 1) return;
    hit = damage_queue_get(m, -1, 0);
    amount = moby_hit_damage_us(m, hit);
    m[0xA8] = 255;
    if ((*(u16 *)(m + 0x34) & 0x4000) && amount > 0.0f) {
        func_0039FE80(7, 0, m);
        previous = *(f32 *)(p + 0x30);
        *(f32 *)(p + 0x30) = previous - amount;
        item_damage_tally_add(m, p[0x47], amount);
        p[0x77] = 255;
        if (p[0x47] != 9 && p[0x47] != 25) p[0x676] = 0;
        func_003BF4F8(m, p + 0x70);
        if (*(f32 *)(p + 0x30) < previous - (f32)*(s16 *)(p + 0x34) * 0.1f && *(s16 *)(p + 0x670) == 0) {
            sound_stream_queue_add(20, (s32)m, 0, 120);
            *(s16 *)(p + 0x670) = func_0037E1D8(150) + 300;
        }
    }
    moby_colour_pulse_update_us(m, p + 0x70);
    if (*(s16 *)(p + 0x70) == 0) moby_set_colour_packed(m, *(s32 *)(p + 0x67C));
    if (*(f32 *)(p + 0x30) <= 0.0f) {
        if (p[0x676]) skill_point_award(8);
        saved = *(WheeledBossDamageData *)(p + 0x70);
        moby_set_colour(m, saved.b[4], saved.b[5], saved.b[6]);
        func_L01_0044ED60(m, 0x3FFF, zero_vector_l07_us, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                          255, 180, 0, 0, 35, 0, 3);
        sound_stream_queue_clear();
        sound_stream_queue_add(81, (s32)m, 0, 120);
        enemy_group_kill(m);
    } else if (p[0x5E]) {
        enemy_group_kill(m);
        p[0x5E] = 0;
    } else if (p[0x60]) {
        enemy_group_kill(m);
        p[0x60] = 0;
    } else {
        enemy_roster_add(m, 3);
        hit = arena_controller_target_zone(*(s32 *)(p + 0x190));
        ((s32 (*)(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32))enemy_find_target)(
            m, 0.0f, 0.0f, 1.0f, hit, 0, 0, 0, 0, 1, 0, 0, 0);
        wheeled_boss_exhaust(m);
        hud_l01_health_gauge_show(6, 0, *(f32 *)(p + 0x30) / (f32)*(s16 *)(p + 0x34));
        wheeled_boss_update_pose(m);
        func_003883C8(p + 0x66C);
        func_003883C8(p + 0x66E);
        func_003883C8(p + 0x670);
    }
}
/* localdecomp:end func_L07_003B18A0 */
