#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

extern struct Moby *droid_spawner_net_create_us(s32, s32, struct MsgRecord3 *);
extern void fill_words_us(void *, s32, s32);

/* localdecomp:start func_L40_004208A8 */
extern s32 net_msg_from_console_us(struct MsgRecord3 *msg);
extern struct Moby *moby_guber_attach_us(s32 cls, s32 uid, s32 sender, s32 a3, s32 index);
extern void moby_update_bounds_us(struct Moby *m);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 *D_L40_002412A0;

/*
 * The Shock Droid spawner class's (0x1A91) network create callback: attaches the moby, clears its
 * state from +0x294 (0x1D8 bytes, keeping the target, team and path words) and sets walker limits,
 * health 1.3 and a spawn count of at least 100.
 * @return the moby, or 0.
 */
struct Moby *droid_spawner_net_create_us(s32 a0, s32 a1, struct MsgRecord3 *msg) {
    s32 index = msg->unk_18;
    struct Moby *m;
    struct DroidSpawnerNetCreateVars *v;
    s32 *h = (s32 *)msg->unk_08;
    s32 n;
    f32 f2b4;
    s32 w2c0;
    f32 f2b8;
    s32 w464;
    s32 w468;
    s32 w454;

    m = moby_guber_attach_us(0x1A91, h[1], msg->unk_04, net_msg_from_console_us(msg), index);
    if (m != 0) {
        m->update_dist = 0x7F;
        m->mode_flags |= 0x20;
        m->draw_dist = 0x7F;
        v = m->pvar;
        if (*D_L40_002412A0 >= 2) {
            m->lod_dist = 1;
        }
        v->unk_2B0 = 0;
        m->state = 0;
        v->unk_2A4 = 0;
        n = v->spawn_count;
        if (n < 100) {
            n = 100;
        }
        f2b4 = v->max_health;
        w2c0 = v->unk_2C0;
        f2b8 = v->unk_2B8;
        w464 = v->group_index;
        w468 = v->unk_468;
        w454 = v->path_index;
        fill_words_us(v->unk_294, 0, 0x1D8);
        v->max_health = f2b4;
        v->unk_2C0 = w2c0;
        v->unk_2B8 = f2b8;
        v->unk_468 = w468;
        v->group_index = w464;
        v->path_index = w454;
        v->unk_2A0 = 2;
        moby_update_bounds_us(m);
        walker_set_params(m, 0.0008333333535119891f, 0.05000000447034836f, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        v->unk_1B0 = 1.3f;
        v->unk_1AC = 2.5f;
        v->unk_1A8 = 1.0f;
        v->spawn_count = n;
        v->max_health2 = v->max_health;
        v->max_health22 = v->max_health;
    }
    return m;
}
/* localdecomp:end func_L40_004208A8 */
