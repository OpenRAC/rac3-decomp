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
    f32 damage_since_line;
    f32 recent_damage;
    s32 kills_since_line;
    f32 recent_kills;
    s16 big_total_cooldown;
    s16 damage_cooldown;
    s16 streak_cooldown;
    s16 hurt_cooldown;
    s16 idle_cooldown;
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
            if (vars->streak_cooldown == 0 && 3.0f < vars->recent_kills) {
                arena_announce_kill_streak_us(obj);
                vars->streak_cooldown = rand_below_us(0x4B0) + 0x960;
                vars->recent_kills = 0.0f;
            }
            if (vars->damage_cooldown == 0 && scale * 20.0f < vars->recent_damage) {
                arena_announce_heavy_damage_us(obj);
                vars->damage_cooldown = rand_below_us(0x4B0) + 0x960;
                vars->recent_damage = 0.0f;
            }
            if (vars->big_total_cooldown == 0 && (10.0f < (f32)vars->kills_since_line || scale * 40.0f < vars->damage_since_line)) {
                arena_announce_big_total_us(obj);
                vars->big_total_cooldown = rand_below_us(0x4B0) + 0x960;
                vars->kills_since_line = 0;
                vars->damage_since_line = 0.0f;
            }
            prev = vars->health;
            lt = hero_us.health < prev;
            vars->health = hero_us.health;
            if (vars->hurt_cooldown == 0 && lt) {
                arena_announce_hero_hurt_us(obj);
                vars->hurt_cooldown = rand_below_us(0x4B0) + 0x960;
            }
            if (vars->idle_cooldown == 0 && sound_stream_queue_idle_frames() >= 0x384 && arena_announce_idle_us(obj) != 0) {
                vars->idle_cooldown = rand_below_us(0x4B0) + 0x960;
            }
            vars->recent_kills = vars->recent_kills * 0.9f;
            vars->recent_damage = vars->recent_damage * 0.9f;
            timer_tick_short_us(&vars->streak_cooldown);
            timer_tick_short_us(&vars->damage_cooldown);
            timer_tick_short_us(&vars->big_total_cooldown);
            timer_tick_short_us(&vars->hurt_cooldown);
            timer_tick_short_us(&vars->idle_cooldown);
        }
    }
}
/* localdecomp:end func_L07_0032FD90 */
