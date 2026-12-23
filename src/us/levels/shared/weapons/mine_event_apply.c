#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0053BED0 (src/levels/shared/L39_0053BA68.c): 500 -> 600; 6 -> 7 */
extern u8 *mp_player_objects_us[8] __attribute__((section(".sdata")));
extern u8 *mp_player_objects_us[8] __attribute__((section(".sdata")));
#include "vu0.h"
extern f32 vec_distance_squared(void *, void *);

/* localdecomp:start func_L39_0053B738 */
typedef struct MineGuber MineGuber;
typedef struct {
    u8 pad0[16];
    u8 *(*fn)(MineGuber *);
} MineGuberVtable;
struct MineGuber {
    u8 pad0[20];
    MineGuberVtable *vt;
};
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 w0C;
    u32 type;
    s32 w14;
    u32 key;
} MineNetEvent;
typedef struct {
    u8 pad0[0x40];
    s32 w40;
    u8 pad44[4];
    s32 w48;
    u8 pad4C[4];
    s32 w50;
} X_53BED0;
extern u8 *mp_player_objects_us[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CF20, 32");
extern f32 func_003887C8(void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern MineGuber *guber_find(s32);
extern s32 moby_play_sound_mp(s32, s32, u8 *);
extern void hero_lost_mine_id_add_mp(u8 *, s32);
extern u8 *player_shot_find(s32, s32);

/* sets x up for target o: state, timer and the flag at 0x52; clears 0x40 */
static __inline__ void start_0053BED0(u8 *x, u8 *o, s32 timer, s16 n, s32 state) {
    *(u8 **)(x + 0x54) = o;
    *(s32 *)(x + 0x48) = state;
    *(s32 *)(x + 0x58) = timer;
    *(s16 *)(x + 0x52) = n;
    *(s32 *)(x + 0x40) = 0;
}

void mine_event_apply(MineNetEvent *ev) {
    s32 idx;
    s32 id;
    u8 *m;
    u8 *x;
    u8 *o;
    MineGuber *ob;
    idx = ev->key >> 16;
    id = ev->key & 0xFFFF;
    m = player_shot_find(idx, id);
    if (m == 0) {
        if (ev->type == 0x40 && mp_player_objects_us[idx] != 0) {
            hero_lost_mine_id_add_mp(mp_player_objects_us[idx], id);
        }
        return;
    }
    x = *(u8 **)(m + 0x68);
    switch (ev->type) {
    case 0x10:
        if (ev->w14 == 0) {
            m[0xBC] = 1;
        } else {
            *(s32 *)(x + 0x5C) = -1;
        }
        m[0x30] = 0xFF;
        break;
    case 0x20:
        if (*(s32 *)(x + 0x30) == 0 || *(s32 *)(x + 0x30) >= ev->w0C) {
            *(s32 *)(x + 0x30) = ev->w0C;
            ob = guber_find(ev->w14);
            o = ob->vt->fn(ob);
            if (o != 0 && o[0x20] != 0xFE && o[0x20] != 0xFD) {
                if (!(func_003887C8(m + 0x10, o + 0x10) > 20.0f)) {
                    if (m[0x20] & 0x10) {
                        *(u8 **)(x + 0x54) = o;
                        *(s32 *)(x + 0x58) = 600;
                    } else {
                        m[0x20] |= 0x10;
                        moby_play_sound_mp(0, 0, m);
                        start_0053BED0(x, o, 600, 1, 7);
                    }
                }
            }
        }
        break;
    case 0x40: {
        f32 v[4];
        v[0] = ev->x;
        v[1] = ev->y;
        v[2] = ev->z;
        v[3] = 0;
        if (vec_distance_squared(m + 0x10, v) > 15.0f) {
            m[0xBC] = 1;
            m[0x30] = 0xFF;
            if (mp_player_objects_us[idx] != 0) {
                hero_lost_mine_id_add_mp(mp_player_objects_us[idx], id);
            }
        }
        break;
    }
    }
}
/* localdecomp:end func_L39_0053B738 */
