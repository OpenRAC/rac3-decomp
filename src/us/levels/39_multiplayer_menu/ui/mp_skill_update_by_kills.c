#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006E08A0 (src/levels/39_multiplayer_menu/L39_006E08A0.c) */
extern u8 mp_network_state_us[];

/* localdecomp:start func_L39_006DDD40 */
typedef struct {
    s16 v;
    s16 _pad;
} UpdateByKillsRecord;
typedef struct {
    char _p0[0x8C];
    s32 count;
    char _p90[0xA4 - 0x90];
} UpdateByKillsRecord4;
typedef struct {
    char _p0[0x120];
    s32 f120[8];
    UpdateByKillsRecord f140[8];
    char _p160[0x1A8 - 0x160];
    s32 f1A8;
    char _p1AC[0x2E8 - 0x1AC];
    UpdateByKillsRecord4 ent[8];
} S_006E08A0_D;
typedef struct {
    char _p0[0x88];
    f32 f88[4];
    f32 f98[4];
} UpdateByKillsRecord6;

f32 mp_skill_opponent_rating_us(s32);
f32 mp_skill_opponent_deviation(s32, s32);
void mp_skill_team_kill_range(s32 *, s32 *);
void mp_skill_kill_range(s32 *, s32 *);
extern f32 (*mp_skill_delta_callback_us)(f32, f32, f32, f32, f32);
extern f32 net_rating_settings_us[];
extern S_006E08A0_D D_L39_001FD968_006DDD40;

void mp_skill_update_by_kills_us(f32 *x, f32 *y, s32 total, s32 num, s32 key, s32 out, s32 idx) {
    s32 l[4];
    f32 a;
    f32 b;
    f32 c;
    f32 e;
    f32 r1;
    f32 r2;
    f32 diff;
    f32 t;

    a = ((UpdateByKillsRecord6 *)mp_network_state_us)->f88[idx];
    b = ((UpdateByKillsRecord6 *)mp_network_state_us)->f98[idx];
    c = mp_skill_opponent_rating_us(key);
    e = mp_skill_opponent_deviation(key, total);
    mp_skill_team_kill_range(&l[0], &l[1]);
    mp_skill_kill_range(&l[2], &l[3]);
    r1 = (f32)D_L39_001FD968_006DDD40.f140[key].v / (f32)l[1];
    r2 = 1.0f / (f32)(D_L39_001FD968_006DDD40.ent[out].count + 1);
    t = 0.5f;
    diff = (f32)(l[3] - l[2]);
    if (D_L39_001FD968_006DDD40.f120[key] == D_L39_001FD968_006DDD40.f1A8 && r2 < r1) {
        t = 1.0f;
    } else if (0.0f < diff) {
        t = ((f32)D_L39_001FD968_006DDD40.f140[key].v - (f32)l[2]) / diff;
        if (0.9f < t) {
            t = 0.9f;
        }
        if (t < 0.0f) {
            t = 0.0f;
        }
    }
    *x = a + mp_skill_delta_callback_us(a, c, b, e, t);
    if (net_rating_settings_us[0xE4 / 4] < b) {
        *y = b - net_rating_settings_us[0xE8 / 4];
        if (net_rating_settings_us[0xDC / 4] < *y) {
            *y = net_rating_settings_us[0xDC / 4];
        }
        if (*y < net_rating_settings_us[0xE4 / 4]) {
            *y = net_rating_settings_us[0xE4 / 4];
        }
    }
}
/* localdecomp:end func_L39_006DDD40 */
