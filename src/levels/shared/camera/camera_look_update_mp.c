#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "vu0.h"
#include "structs/camera.h"

/* localdecomp:start func_L39_0056F820 */
/* decode loop from `squad_check_hero_climbed` (same file family) */
extern u8 hero_value_decode_table[];
typedef struct {
    u8 unk_00[0x30];
    vu0_q position;
    u8 unk_40[0x94 - 0x40];
    s32 player;
} MpLookCameraObject;
typedef union {
    u8 b[8];
    u32 w[2];
} UnscrambleBuffer;
extern struct GameCamera mp_game_cameras[];
extern void copy_memory_aligned(MpLookCameraObject *, void *, s32);
extern struct MpHero *hero_local_get(s32);

/* Update of the free-look camera: copies the free-look position and matrix from the player's
   camera. Once a blend is at least half done it sets the hero's look_ready flag; when no blend
   runs, it sets it for certain hero state types (stored scrambled, probably 1 or 0x1D) or hero
   flags. */
void camera_look_update_mp(MpLookCameraObject *camera_object) {
    struct GameCamera *camera = &mp_game_cameras[camera_object->player];
    struct MpHero *ratchet;
    struct MpHero *hero_to_mark;
    UnscrambleBuffer buf;
    u8 *q;
    u8 *q2;
    u32 a, b, a2, b2, r, r2;
    s32 n, k, mm, i, n2, k2, mm2, i2;
    u8 *d;
    u8 *d2;
    s32 ready;

    camera_object->position = *(vu0_q *)&camera->unk_204[0x2C];
    ((void (*)(MpLookCameraObject *, u8 *, s32))copy_memory_aligned)(camera_object, (&camera->unk_200), 0x30);
    if (camera->blend_state == 3 && camera->blend_pos_t >= 0.5f) {
        hero_local_get(camera_object->player);
        if (hero_local_get(camera_object->player)->can_look != 0) {
            camera->blend_pos_t = 1.0f;
        } else {
            hero_to_mark = hero_local_get(camera_object->player);
            if (hero_to_mark != 0) hero_to_mark->can_look = 1;
        }
    } else {
        ratchet = hero_local_get(camera_object->player);
        if (camera->blend_state == 0 && ratchet != 0) {
            ready = 0;
            /* The byte is stored scrambled; this unpacks it through the key table. */
            q = &ratchet->state;
            if (*q == 0) {
                r = 0;
            } else {
                n = *q;
                k = ((u32)q - n) & 7;
                mm = n + 1;
                d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = hero_value_decode_table[mm + ((k + i) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = b;
                r = b;
            }
            if ((r ^ 1) == 0) {
                ready = 1;
            } else {
                q2 = &ratchet->state;
                if (*q2 == 0) {
                    r2 = 0;
                } else {
                    n2 = *q2;
                    k2 = ((u32)q2 - n2) & 7;
                    mm2 = n2 + 1;
                    d2 = buf.b;
                    for (i2 = 0; i2 < 40; i2 += 5) {
                        *d2++ = hero_value_decode_table[mm2 + ((k2 + i2) & 7) * 255];
                    }
                    a2 = buf.w[0] ^ (u32)q2;
                    b2 = buf.w[1] ^ a2;
                    buf.w[0] = a2;
                    buf.w[1] = b2;
                    r2 = b2;
                }
                if ((r2 ^ 0x1D) == 0 || ratchet->unk_24FE != 0 || ratchet->unk_2500 != 0) {
                    ready = 1;
                }
            }
            if ((u8)ready) {
                hero_to_mark = hero_local_get(camera_object->player);
                if (hero_to_mark != 0) hero_to_mark->can_look = 1;
            }
        }
    }
}
/* localdecomp:end func_L39_0056F820 */
