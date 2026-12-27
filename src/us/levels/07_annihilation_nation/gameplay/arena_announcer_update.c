#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

/* localdecomp:start func_L07_0032FD90 */
typedef struct Obj_3304C0 {
    u8 pad0[0x20];
    u8 unk_20;
    u8 pad21[0x68 - 0x21];
    u8 *vars;
} Obj_3304C0;
typedef struct Vars_3304C0 {
    u8 pad0[0xC0];
    f32 unk_C0;
    f32 unk_C4;
    s32 unk_C8;
    f32 unk_CC;
    s16 unk_D0;
    s16 unk_D2;
    s16 unk_D4;
    s16 unk_D6;
    s16 unk_D8;
    u8 padDA[5];
    u8 health;
} Vars_3304C0;
extern struct Hero hero_us;
extern s32 D_001D545C_sda_0032FD90;
__asm__(".extern D_001D545C_sda_0032FD90, 4");
extern f32 D_001DA9B0_sda;
__asm__(".extern D_001DA9B0_sda, 4");
extern u8 annihilation_alt_scale_flag_us[];
__asm__(".extern D_0014275B, 16");
extern f32 D_L07_002F3410[];
__asm__(".extern D_L07_002F3410, 16");
extern s32 arena_get_mode(void);
extern f32 annihilation_mode_scale(s32);
extern s32 challenge_mode_active(void);
extern void arena_announce_kill_streak_us(void *);
extern void arena_announce_heavy_damage_us(void *);
extern void arena_announce_big_total_us(void *);
extern void arena_announce_hero_hurt_us(void *);
extern s32 sound_stream_queue_idle_frames(void);
extern s32 arena_announce_idle_us(void *);
extern s32 rand_below_us(s32);
extern s32 timer_tick_short_us(void *);

/* Watches the hero while a moby is in states 4 to 7 and triggers one of five reactions when the
 * hero's recent activity counters pass thresholds, each with a random cooldown; the counters decay
 * by 0.9 a frame. */
void arena_announcer_update_us(Obj_3304C0 *obj) {
    Vars_3304C0 *vars;
    f32 scale;
    f32 f;
    s32 n;
    s32 prev;
    s32 lt;

    vars = (Vars_3304C0 *)obj->vars;
    if (obj->unk_20 >= 4 && obj->unk_20 <= 7) {
        if (hero_us.state != 0x74) {
            scale = annihilation_mode_scale(arena_get_mode());
            if (challenge_mode_active() != 0) {
                n = D_001D545C_sda_0032FD90;
                if (n == 7 && annihilation_alt_scale_flag_us[0] != 0) {
                    f = D_001DA9B0_sda;
                } else {
                    f = D_L07_002F3410[n];
                }
                scale = scale * f;
            }
            if (vars->unk_D4 == 0 && 3.0f < vars->unk_CC) {
                arena_announce_kill_streak_us(obj);
                vars->unk_D4 = rand_below_us(0x4B0) + 0x960;
                vars->unk_CC = 0.0f;
            }
            if (vars->unk_D2 == 0 && scale * 20.0f < vars->unk_C4) {
                arena_announce_heavy_damage_us(obj);
                vars->unk_D2 = rand_below_us(0x4B0) + 0x960;
                vars->unk_C4 = 0.0f;
            }
            if (vars->unk_D0 == 0 && (10.0f < (f32)vars->unk_C8 || scale * 40.0f < vars->unk_C0)) {
                arena_announce_big_total_us(obj);
                vars->unk_D0 = rand_below_us(0x4B0) + 0x960;
                vars->unk_C8 = 0;
                vars->unk_C0 = 0.0f;
            }
            prev = vars->health;
            lt = hero_us.health < prev;
            vars->health = hero_us.health;
            if (vars->unk_D6 == 0 && lt) {
                arena_announce_hero_hurt_us(obj);
                vars->unk_D6 = rand_below_us(0x4B0) + 0x960;
            }
            if (vars->unk_D8 == 0 && sound_stream_queue_idle_frames() >= 0x384 && arena_announce_idle_us(obj) != 0) {
                vars->unk_D8 = rand_below_us(0x4B0) + 0x960;
            }
            vars->unk_CC = vars->unk_CC * 0.9f;
            vars->unk_C4 = vars->unk_C4 * 0.9f;
            timer_tick_short_us(&vars->unk_D4);
            timer_tick_short_us(&vars->unk_D2);
            timer_tick_short_us(&vars->unk_D0);
            timer_tick_short_us(&vars->unk_D6);
            timer_tick_short_us(&vars->unk_D8);
        }
    }
}
/* localdecomp:end func_L07_0032FD90 */
