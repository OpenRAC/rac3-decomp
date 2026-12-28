#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "vu0.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `florana_flame_hazard_spawn` in
 * src/levels/02_florana/gameplay/florana_flame_hazard_update.c. Constants changed from PAL to
 * NTSC-U: 0.0314159 -> 0.0261799; 0.125664 -> 0.10472; 100 -> 120; 0.00392 -> 0.00272222; 50 ->
 * 60.
 */
/* localdecomp:start func_L02_003A05E8 */
typedef struct P_3A23C8 {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ u8 variant;
    /* 0x05 */ u8 pad5;
    /* 0x06 */ s16 variant2;
    /* 0x08 */ float gravity;
    /* 0x0C */ u8 padC[0x14];
    /* 0x20 */ s32 remove_timer;
    /* 0x24 */ float radius;
    /* 0x28 */ float spin_speed;
    /* 0x2C */ s16 collision_delay;
    /* 0x2E */ s16 bounces_left;
} P_3A23C8;
typedef struct O_3A23C8 {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 v;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 pad21[0xB];
    /* 0x2C */ float unk_2C;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u8 pad34[0x34];
    /* 0x68 */ P_3A23C8 *p;
} O_3A23C8;
extern struct Moby *moby_spawn_us(int a, int b);
extern float rand_range_us(float a, float b);
extern void func_003C7C38(O_3A23C8 *o);

/* Spawns a moby (class 0x1976) with a timer of 120, a random turn rate and a colour, and places it
 * at one of three fixed positions chosen by arg0, with arg1 (0 or 1) selecting the near or far set. */
void florana_flame_hazard_spawn_us(int spot, int variant) {
    struct Moby *o;
    P_3A23C8 *p;
    vu0_v4 t;
    o = moby_spawn_us(0x1976, 0x80);
    if (o != 0) {
        p = o->pvar;
        p->spin_speed = rand_range_us(DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        p->remove_timer = 120;
        p->radius = (variant == 0) ? 0.65f : 0.98f;
        p->collision_delay = 0x3C;
        p->bounces_left = 7;
        p->gravity = 0.00272222236f;
        p->variant = variant;
        p->variant2 = variant;
        if (variant == 1) o->scale *= 1.5f;
        o->update_dist = 0xFF;
        o->draw_dist = 0xFF;
        o->state = 2;
        o->in_view = 1;
        switch (spot) {
        case 0:
            if (variant == 0) { t.x = 139.304f; t.y = 288.992f; t.z = 42.556f; t.w = 0; }
            else { t.x = 225.54f; t.y = 211.71f; t.z = 54.05f; t.w = 0; }
            break;
        case 1:
            if (variant == 0) { t.x = 141.0f; t.y = 289.023f; t.z = 42.592f; t.w = 0; }
            else { t.x = 223.19f; t.y = 213.85f; t.z = 54.05f; t.w = 0; }
            break;
        case 2:
            if (variant == 0) { t.x = 142.685f; t.y = 288.919f; t.z = 42.61f; t.w = 0; }
            else { t.x = 221.01f; t.y = 215.79f; t.z = 54.05f; t.w = 0; }
            break;
        }
        o->position = t;
        func_003C7C38(o);
    }
}
/* localdecomp:end func_L02_003A05E8 */
