#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

extern s32 moby_play_sound_mp(s32, s32, struct Moby *);

/* localdecomp:start func_L40_00421350 */
#include "vu0.h"

extern u8 *team_code_table_us __attribute__((section(".data")));
extern s32 *D_L40_0028FF00[];
extern u8 D_L40_001FE1A0[];
extern s32 droid_spawner_launch_point_us;
__asm__(".extern D_L40_00247810, 4");
extern s32 droid_spawner_launch_frames_us;
__asm__(".extern D_L40_00247884, 4");
extern f32 droid_spawner_bob_rate_us;
__asm__(".extern D_L40_00247880, 4");
extern f32 droid_spawner_bob_height_us;
__asm__(".extern D_L40_0024787C, 4");
extern void net_msg_send_destroy_us(s32);
extern void moby_guber_destroy_us(void *);
extern void moby_sounds_stop_mp(void *, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void droid_spawner_tick(struct Moby *, struct DroidSpawnerVars *, s32);
extern s32 moby_state_entered(struct Moby *);
extern void moby_point_position_us(void *, s32, void *);
extern void trail_effect_spawn(void *, void *, void *, void *, void *, void *, s32, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern void moby_yaw_turn_towards(void *, void *, f32, f32, f32, f32);
extern f32 func_L39_005B25C8_00421350(void);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern void walker_step_facing_point(void *, void *);
extern s32 enemy_knockback_update(void *, void *);


/* Per-frame update of a moby with states 1 to 3: on death resets it; in state 2 turns toward the
 * target and sets velocity values until a counter passes 100; in state 1 follows a path and bobs up
 * and down. */
void droid_spawner_net_update_us(struct Moby *m) {
    struct DroidSpawnerVars *v = m->pvar;
    struct GuberRecord *n = m->guber;
    s32 t = n->guber_uid;
    u8 *e;
    f32 s, a, z;
    vu0_v4 pos;
    vu0_v4 zero;

    n->team_code = ((DroidSpawnerTickView *)team_code_table_us)->unk_88[v->unk_290];
    if (v->damage.life_state == 2) {
        net_msg_send_destroy_us(t);
        moby_guber_destroy_us(m);
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop_mp(m, 1);
        moby_set_state(m, 0x25, -1);
        return;
    }
    droid_spawner_tick(m, v, t);
    switch (m->state) {
    case 2:
        if (moby_state_entered(m) != 0) {
            moby_point_position_us(m, droid_spawner_launch_point_us, &pos);
            qzero(&zero);
            trail_effect_spawn(m, &pos, &zero, &v->unk_2D0, &zero, &m->rotation, droid_spawner_launch_frames_us, 0, 0);
        }
        if (m->cur_seq != 2) {
            moby_anim_blend_us(m, 2, 0, 10);
        }
        a = fast_atan2_us(v->unk_2D0 - m->position.x, v->unk_2D4 - m->position.y);
        moby_yaw_turn_towards(m, v->unk_458, a, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        s = (f32)v->unk_460 / 100.0f;
        v->unk_2FC = s / 3.0f;
        v->unk_30C = (s + s) / 3.0f;
        a = func_L39_005B25C8_00421350();
        v->unk_2F4 = fast_sin_us(a) * 0.25f * s;
        v->unk_2F8 = fast_cos_us(a) * 0.25f * s;
        v->unk_304 = fast_sin_us(a) * 0.25f * s;
        v->unk_308 = fast_cos_us(a) * 0.25f * s;
        if ((v->unk_460)++ >= 101) {
            moby_set_state(m, 1, -1);
        }
        break;
    case 1:
        moby_state_entered(m);
        if (v->unk_2AC == -1
            || ((struct SoundSlot *)(e = D_L40_001FE1A0 + v->unk_2AC * 0x80))->owner != m
            || e[0xD0] == 0) {
            v->unk_2AC = moby_play_sound_mp(3, 4, m);
        }
        if (m->cur_seq != 1) {
            moby_anim_blend_us(m, 1, 0, 10);
        }
        walker_step_facing_point(m, &((vu0_v4 *)D_L40_0028FF00[v->path_index])[v->unk_450 + 1]);
        s = fast_sin_us(v->unk_348 * DEG_TO_RAD(1.0f));
        z = v->walker.ground_z + 0.6f + droid_spawner_bob_height_us * s;
        v->unk_348 += droid_spawner_bob_rate_us;
        if (v->unk_348 >= 360.0f) {
            v->unk_348 = 0.0f;
        }
        m->position.z = z;
        v->unk_460 = 0;
        break;
    case 3:
        moby_state_entered(m);
        if (enemy_knockback_update(m, &v->reaction) & 2) {
            moby_set_state(m, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L40_00421350 */
