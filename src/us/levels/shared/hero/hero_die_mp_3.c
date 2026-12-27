#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
/* localdecomp:start func_L39_00627180 */
extern u8 hero_value_decode_table_us[];
extern float vec_length_us(void *),vec_distance_xy_us(void *,void *),fast_atan2_us(float,float);
extern float game_spring(float *,float,float *,float,float,float);
extern float fast_cos_us(float),fast_sin_us(float);
typedef union {
    u8 b[8];
    u32 w[2];
} HeroStateDecodeBuf;

/* Moves the hero's pad-driven target velocity (g+0x130) toward a point at g+0x1d0: if a check on
 * obfuscated fields passes it sets a counter to 5, and while it is non-zero eases the speed with
 * game_spring and sets x/y velocity along the bearing; otherwise zeroes the speed. */
void hero_push_off_point_mp_us(struct MpHero *g) {
    HeroStateDecodeBuf buf;
    float distance, max, angle, step;
    if (g->wall_hit && g->ground_distance>0.0f && g->full_speed<0.05000000447034836f && vec_length_us(&g->velocity)<0.05000000447034836f && g->stick_mag<0.2f &&
        ((({
        u8 *q = g->state_type;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            buf.w[0] = a;
            buf.w[1] ^= a;
            r = buf.w[1];
        }
        r;
    }) ^ 0) == 0 || (({
        u8 *q = g->state_type;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            buf.w[0] = a;
            buf.w[1] ^= a;
            r = buf.w[1];
        }
        r;
    }) ^ 2) == 0 || (({
        u8 *q = g->state_type;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            buf.w[0] = a;
            buf.w[1] ^= a;
            r = buf.w[1];
        }
        r;
    }) ^ 4) == 0 || (({
        u8 *q = g->state_type;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            buf.w[0] = a;
            buf.w[1] ^= a;
            r = buf.w[1];
        }
        r;
    }) ^ 10) == 0 || (({
        u8 *q = g->state_type;
        u32 a;
        u32 r;
        if (*q == 0) {
            r = 0;
        } else {
            s32 n = *q;
            s32 k = ((u32)q - n) & 7;
            s32 m = n + 1;
            s32 i;
            u8 *d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q;
            buf.w[0] = a;
            buf.w[1] ^= a;
            r = buf.w[1];
        }
        r;
    }) ^ 1) == 0)) g->timer_336=5;
    if (g->timer_336) {
        distance=vec_distance_xy_us(&g->position,&g->wall_contact_point);
        max=g->radius*0.9f;
        if (distance<max) {
            angle=fast_atan2_us(g->position.x-g->wall_contact_point.x,g->position.y-g->wall_contact_point.y);
            if (distance<g->radius*0.05f) angle=g->rotation.z;
            step=distance-max;
            game_spring(&step,0,&g->wall_push_speed,0.03f,0.3f,0.046666666865348816f);
            g->push.x=fast_cos_us(angle)* g->wall_push_speed;
            g->push.y=fast_sin_us(angle)* g->wall_push_speed;
            g->push.z=0.0f;
        }
    } else g->wall_push_speed=0.0f;
}
/* localdecomp:end func_L39_00627180 */
