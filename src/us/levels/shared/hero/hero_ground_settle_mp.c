#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"

/*
 * NTSC-U version of `hero_ground_settle_mp`. Constants changed from PAL to NTSC-U: 0.072 -> 0.05;
 * 0.3024 -> 0.21; 0.1 -> 0.0833333; 0.2448 -> 0.17.
 */
extern u8 hero_value_decode_table_us[];
#include "vu0.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_0062E8B8 */
#include "vu0.h"


extern f32 hero_up_component_mp(struct HeroGroundSettleRecord *, f32 *);
extern f32 vec_distance_xy_us(void *, void *);
extern void func_L01_00445208_0062E8B8(void *, void *, s32 *, f32, f32, f32);
extern void game_spring(f32 *, s32 *, f32, f32, f32, f32);

/* Moves a camera or follow point toward its target value: snaps or eases it with game_spring or
 * vec_spring when within a limit, depending on its flag byte, using vec_distance_xy against a
 * distance limit. */
void hero_ground_settle_mp_us(struct HeroGroundSettleRecord *self) {
    HeroValueDecodeBuffer buf;

    if (self->gravity_mode != 0) {
        if (self->air_frames == 0 && self->ground_distance < 0.0f) {
            f32 x = fabs_asm(self->ground_distance);
            f32 y = fabs_asm(hero_up_component_mp(self, (f32 *)self->dir)) + 0.01f;
            if (x < y) {
                u8 *v = self->unk_A0;
                if (self->wall_hit == 0 || vec_distance_xy_us(self->unk_1D0, v) > self->radius * 0.5f) {
                    *(vu0_q *)v = *(vu0_q *)&self->ground_point;
                    return;
                }
                func_L01_00445208_0062E8B8(v, &self->ground_point, &self->rate, 0.0500000007f, 0.209999993f, 0.0833333358f);
            } else {
                func_L01_00445208_0062E8B8(self->unk_A0, &self->ground_point, &self->rate, 0.0500000007f, 0.209999993f, 0.0833333358f);
            }
        } else {
            self->rate = 0;
        }
        return;
    }
    if (self->air_frames == 0 && self->target2 < self->target) {
        f32 f4 = self->target2;
        f32 f3 = self->target;
        if (fabs_asm(f4 - f3) < fabs_asm(self->unk_128) + 0.01f) {
            if (self->wall_hit == 0 || vec_distance_xy_us(self->unk_1D0, self->unk_A0) > self->radius * 0.5f) {
                self->target2 = self->target;
            } else {
                game_spring(&self->target2, &self->rate, self->target, 0.0500000007f, 0.170000002f, 0.0833333358f);
            }
        } else {
            if (self->unk_158 < 0.0f) {
                self->target2 = f4 - self->unk_158;
                if (f3 < self->target2) {
                    self->target2 = f3;
                }
            }
            game_spring(&self->target2, &self->rate, self->target, 0.0500000007f, 0.170000002f, 0.0833333358f);
        }
    } else {
        self->rate = 0;
    }
    {
    u8 *q = &self->unk_2EC[5882];
    u32 dec;
    if (*q == 0) {
        dec = 0;
    } else {
        u32 a;
        u32 b;
        s32 n;
        s32 k;
        s32 m;
        s32 i;
        u8 *d;

        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        a = buf.w[0] ^ (u32)q;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = b;
        dec = b;
    }
    if (dec != 0) {
        u8 *q2 = &self->unk_2EC[5880];
        u32 dec2;
        s32 eq;
        if (*q2 == 0) {
            dec2 = 0;
        } else {
            u32 a;
            u32 b;
            s32 n;
            s32 k;
            s32 m;
            s32 i;
            u8 *d;

            n = *q2;
            k = ((u32)q2 - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)q2;
            b = buf.w[1] ^ a;
            buf.w[0] = a;
            buf.w[1] = b;
            dec2 = b;
        }
        eq = dec2 == 2;
        if (!eq) {
            goto zero;
        }
    }
    if (self->flat_speed == 0.0f) {
        f32 hi = self->high_z;
        f32 cur = self->target2;
        if (hi < cur) {
            self->high_z = cur;
        } else {
            f32 lo = self->current_z;
            if (cur < lo) {
                self->current_z = cur;
            } else if (lo == 0.0f) {
                self->current_z = cur;
            } else if (hi - lo < 0.03f) {
                self->target2 = hi;
                self->unk_2E0 = 1;
            } else {
                self->unk_2E0 = 0;
                self->high_z = 0.0f;
                self->current_z = 0.0f;
            }
        }
    } else {
    zero:
        self->unk_2E0 = 0;
        self->high_z = 0.0f;
        self->current_z = 0.0f;
    }
    }
}
/* localdecomp:end func_L39_0062E8B8 */
