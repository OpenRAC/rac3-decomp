#include "common.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L10_003587D8 (src/levels/10_zeldrin_starport/L10_003587D8.c) */
#include "vu0.h"

/* localdecomp:start func_L10_00357550 */
typedef struct { u8 p0[0x30]; u8 path[0x3C]; s32 f6C; vu0_v4 home; vu0_v4 homerot; s32 pathid; f32 speed; f32 t; s16 pathnum; u8 startback; u8 oneshot; s8 animA; s8 animB; s8 animC; s8 animD; u8 fired; u8 alert; u8 snd; u8 sndloop; s32 sndh; } AnimatedCuboidPlatformVars;
typedef struct { u8 p0[0x35C]; u8 *f35C; s32 f360; u8 p364[0xA]; s16 h36E; } AnimatedPlatformHeroView;
extern AnimatedPlatformHeroView hero_us;
extern u8 sound_slots_base_us[];
extern s32 level_chunk_is_current_at(void *);
extern void func_003BE418(void *, s32, s32);
extern void moby_set_state(s32, s32, s32);
extern void moby_change_class(void *,s32);
typedef struct { u8 pad0[0x30]; vu0_v4 pos; u8 pad40[0x30]; vu0_v4 rot; } Path53;
extern Path53 *cuboids_starport_us;
extern Path53 *D_L10_001DF400_00357550;
__asm__(".extern D_L10_001DF400, 4");
extern f32 func_00388960(f32);
extern void moby_lerp_to_cuboid(void *,void *,void *,s32,f32);
extern s32 platform_hero_side(u8 *);

extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_0039FB08(s32);
extern void func_003BF838(void *, void *, void *, void *);

void animated_cuboid_platform_update_us(u8 *self) {
    AnimatedCuboidPlatformVars *d = *(AnimatedCuboidPlatformVars **)(self + 0x68);
    vu0_v4 pos, rot, dp;
    s32 ok, back;

    pos = *(vu0_v4 *)(self + 0x10);
    rot = *(vu0_v4 *)(self + 0xF0);
    if (level_chunk_is_current_at(self + 0x10) == 0) return;
    if (hero_us.f35C == self && hero_us.f360 >= 2 && hero_us.h36E <= 0) {
        d->alert++;
    } else if (hero_us.f35C != self && d->alert != 0) {
        d->alert--;
    }
    if (d->alert >= 11) d->alert = 10;
    switch (self[0x20]) {
    case 0:
        if (d->pathid==-1 && d->animA==-1) {
            *(u16 *)(self+0x34)|=2;
            moby_set_state((s32)self,6,-1);
            return;
        }
        d->f6C |= 1;
        d->home = *(vu0_v4 *)(self + 0x10);
        d->homerot = *(vu0_v4 *)(self + 0xF0);
        moby_change_class(self,d->pathnum);
        d->fired = 0;
        if (d->startback) {
            if (d->pathid!=-1) {
                *(vu0_q *)(self+0x10)=*(vu0_q *)&cuboids_starport_us[d->pathid].pos;
                *(vu0_q *)(self+0xF0)=*(vu0_q *)&D_L10_001DF400_00357550[d->pathid].rot;
            }
            d->t=1.0f;
            if (d->animC!=-1) func_003BE418(self,d->animC,0);
            moby_set_state((s32)self,3,-1);
        } else {
        if (d->animA != -1) func_003BE418(self, d->animA, 0);
        d->t = 0.0f;
        moby_set_state((s32)self, 1, -1);
        }
        break;
    case 1:
        ok = 1;
        if (self[0x60] & 2) {
            if (d->animA != -1) {
                if (self[0x43] != d->animA) func_003BE4F0(self, d->animA, 0, 5);
                else *(s32 *)(self + 0x48) = 0;
            } else {
                *(s32 *)(self + 0x48) = 0;
            }
        }
        if (d->animA != -1 && self[0x42] != d->animA) ok = 0;
        back = platform_hero_side(self) == 0;
        if (ok && d->fired == 0) {
            if (moby_is_triggered(self) != 0 || back || d->alert >= 10) {
                d->fired = 1;
                if (d->animB != -1 && self[0x43] != d->animB) func_003BE4F0(self, d->animB, 0, 5);
                moby_set_state((s32)self, 2, -1);
                break;
            }
        }
        if (moby_is_triggered(self) == 0 && d->alert == 0) d->fired = 0;
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            if (d->sndloop) d->sndh = func_0039FE80(d->snd, 4, self);
            else func_0039FE80(d->snd, 0, self);
        }
        d->t += 1.0f / d->speed;
        if (d->t>1.0f) d->t=1.0f;
        moby_lerp_to_cuboid(self,&d->home,&d->homerot,d->pathid,(1.0f-func_00388960(d->t*3.1415927f))*0.5f);
        if (self[0x60] & 2) {
            if (d->animC != -1) {
                if (self[0x43] != d->animC) func_003BE4F0(self, d->animC, 0, 5);
                else *(s32 *)(self + 0x48) = 0;
            } else {
                *(s32 *)(self + 0x48) = 0;
            }
        }
        if (1.0f <= d->t) {
            if (d->sndloop) {
                if (d->sndh != -1) {
                    u8 *e = &sound_slots_base_us[d->sndh << 7];
                    if (*(u8 **)(e + 0xDC) == self && e[0xD0] != 0) func_0039FB08(d->sndh);
                }
                d->sndh = -1;
            }
            d->t = 1.0f;
            if (d->oneshot) moby_set_state((s32)self,5,-1);
            else moby_set_state((s32)self, 3, -1);
        }
        break;
    case 3:
        ok = 1;
        if (self[0x60] & 2) {
            if (d->animC != -1) {
                if (self[0x43] != d->animC) func_003BE4F0(self, d->animC, 0, 5);
                else *(s32 *)(self + 0x48) = 0;
            } else {
                *(s32 *)(self + 0x48) = 0;
            }
        }
        if (d->animC != -1 && self[0x42] != d->animC) ok = 0;
        back = platform_hero_side(self) == 1;
        if (ok && d->fired == 0) {
            if (moby_is_triggered(self) != 0 || back || d->alert >= 10) {
                d->fired = 1;
                if (d->animD != -1 && self[0x43] != d->animD) func_003BE4F0(self, d->animD, 0, 5);
                moby_set_state((s32)self, 4, -1);
                break;
            }
        }
        if (moby_is_triggered(self) == 0 && d->alert == 0) d->fired = 0;
        break;
    case 4:
        if (moby_state_entered(self) != 0) {
            if (d->sndloop) d->sndh = func_0039FE80(d->snd, 4, self);
            else func_0039FE80(d->snd, 0, self);
        }
        d->t -= 1.0f / d->speed;
        if (d->t<0.0f) d->t=0.0f;
        moby_lerp_to_cuboid(self,&d->home,&d->homerot,d->pathid,(1.0f-func_00388960(d->t*3.1415927f))*0.5f);
        if (self[0x60] & 2) {
            if (d->animA != -1) {
                if (self[0x43] != d->animA) func_003BE4F0(self, d->animA, 0, 5);
                else *(s32 *)(self + 0x48) = 0;
            } else {
                *(s32 *)(self + 0x48) = 0;
            }
        }
        if (d->t <= 0.0f) {
            if (d->sndloop) {
                if (d->sndh != -1) {
                    u8 *e = &sound_slots_base_us[d->sndh << 7];
                    if (*(u8 **)(e + 0xDC) == self && e[0xD0] != 0) func_0039FB08(d->sndh);
                }
                d->sndh = -1;
            }
            d->t = 0.0f;
            if (d->oneshot) moby_set_state((s32)self,5,-1);
            else moby_set_state((s32)self, 1, -1);
        }
        break;
    case 5:
        *(u16 *)(self + 0x34) |= 2;
        break;
    }
    if (self[0x20] < 5) {
        vec_sub_ba(&dp, self + 0x10, &pos);
        func_003BF838(d->path, &dp, &rot, self + 0xF0);
    }
}
/* localdecomp:end func_L10_00357550 */
