#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/ui_types.h"
#include "structs/stream.h"

/*
 * NTSC-U version of `holostar_fight_voice_update` in
 * src/levels/23_holostar_studios_clank/ui/fight_hud_create.c: 60 Hz timers (600/1200, 1800 for
 * 500/1000, 1500).
 */
/* localdecomp:start func_L23_003A1A20 */
typedef struct {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ u8 pad10[0x1C - 0x10];
    /* 0x01C */ s32 unk_1C;
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ f32 unk_24;
    /* 0x028 */ u8 pad28[0x44 - 0x28];
    /* 0x044 */ s32 unk_44;
    /* 0x048 */ u8 pad48[0x50 - 0x48];
    /* 0x050 */ s32 unk_50;
    /* 0x054 */ s32 unk_54;
    /* 0x058 */ s32 unk_58;
    /* 0x05C */ s32 unk_5C;
    /* 0x060 */ u8 pad60[0x68 - 0x60];
    /* 0x068 */ s32 unk_68;
    /* 0x06C */ u8 pad6C[4];
    /* 0x070 */ f32 pos[4];
    /* 0x080 */ u8 pad80[0x90 - 0x80];
    /* 0x090 */ s32 group;
    /* 0x094 */ s32 group2;
    /* 0x098 */ s32 group3;
    /* 0x09C */ u8 pad9C[0xD0 - 0x9C];
    /* 0x0D0 */ s32 unk_D0[36];
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ s32 unk_16C;
} HolostarFightVoiceVars;
extern u8 hero_position_us[];
extern u8 *moby_array_holostar_us;
__asm__(".extern D_L23_001DF1DC, 16");
extern StreamState sound_stream_state_us;
extern s32 point_in_cuboid_us(void *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern f32 dist2_xy(void *, void *);
extern s32 timer_tick_us(void *);
extern s32 rand_int_us(s32, s32);
extern void stream_voice_request_us(s32, s32);
extern void stream_voice_play_preloaded_us(void);

typedef struct {
    /* 0x000 */ u8 pad_00[0x390];
    /* 0x390 */ s32 unk_390;
} FightHudCreate2MobyArrayHolostar;


/* Chooses the fight's voice lines from the hero's position, group progress, the opponent's state
   and the health difference, then starts the queued line when the voice stream is idle. */
void holostar_fight_voice_update_us(struct Moby *a0)
{
    HolostarFightVoiceVars *v = a0->pvar;
    s32 r;
    s32 t;
    f32 d;

    if (a0->behavior == 1) {
        if (v->unk_164 == 0x12) {
            if (v->unk_168 != 1 && v->unk_164 != 1) v->unk_160 = 1;
            v->unk_164 = -1;
        }
        if ((u32)(v->unk_164 - 0x1D) < 5) {
            if (v->unk_168 != 0 && v->unk_164 != 0) v->unk_160 = 0;
            v->unk_164 = -1;
        }
        if (v->unk_50 >= 0 && point_in_cuboid_us(hero_position_us, v->unk_50, 0) != 0) {
            if (v->unk_168 != 2 && v->unk_164 != 2) v->unk_160 = 2;
            v->unk_50 = -1;
        }
        if (v->unk_54 >= 0 && point_in_cuboid_us(hero_position_us, v->unk_54, 0) != 0) {
            if (v->unk_168 != 3 && v->unk_164 != 3) v->unk_160 = 3;
            v->unk_54 = -1;
        }
        if (v->unk_58 >= 0 && point_in_cuboid_us(hero_position_us, v->unk_58, 0) != 0 && moby_group_count(v->group2, -1, 0) == 0) {
            if (v->unk_168 != 7 && v->unk_164 != 7) v->unk_160 = 7;
            v->unk_58 = -1;
        }
        if (v->unk_5C >= 0 && point_in_cuboid_us(hero_position_us, v->unk_5C, 0) != 0) {
            if (v->unk_168 != 0x14 && v->unk_164 != 0x14) v->unk_160 = 0x14;
            v->unk_5C = -1;
        }
        if (v->group3 >= 0 && moby_group_count(v->group3, -1, 0) == 0) {
            if (v->unk_168 != 6 && v->unk_164 != 6) v->unk_160 = 6;
            v->group3 = -1;
        }
        if (v->group >= 0 && moby_group_count(v->group, -1, 0) == 0) {
            if (v->unk_168 != 0x1C && v->unk_164 != 0x1C) v->unk_160 = 0x1C;
            v->group = -1;
        }
        if (dist2_xy(hero_position_us, v->pos) > 2.0f) {
            *(vu0_q *)v->pos = *(vu0_q *)hero_position_us;
            v->unk_68 = rand_int_us(600, 1200);
        } else if (timer_tick_us(&v->unk_68) != 0) {
            r = rand_int_us(0xE, 0xF);
            if (r != v->unk_168 && r != v->unk_164) v->unk_160 = r;
            v->unk_68 = 1800;
        }
        if (v->unk_44 >= 0 && point_in_cuboid_us(hero_position_us, v->unk_44, 0) != 0) {
            if (v->unk_168 != 0x17 && v->unk_164 != 0x17) v->unk_160 = 0x17;
            v->unk_44 = -1;
        }
    } else if (a0->behavior == 2) {
        if (v->unk_164 == 0x10) {
            if (v->unk_168 != 1 && v->unk_164 != 1) v->unk_160 = 1;
            v->unk_164 = -1;
        }
        if ((u32)(v->unk_164 - 0x1D) < 5) {
            if (v->unk_168 != 0 && v->unk_164 != 0) v->unk_160 = 0;
            v->unk_164 = -1;
        }
        t = ((FightHudCreate2MobyArrayHolostar *)(((struct Moby *)moby_array_holostar_us)[v->unk_0C].pvar))->unk_390;
        if (t != v->unk_16C) {
            if (t == 2) {
                if (v->unk_168 != 4 && v->unk_164 != 4) v->unk_160 = 4;
            }
            if (t == 3) {
                if (v->unk_168 != 0x11 && v->unk_164 != 0x11) v->unk_160 = 0x11;
            }
            if (t == 5) {
                if (v->unk_168 != 5 && v->unk_164 != 5) v->unk_160 = 5;
            }
            if (t == 7) {
                if (v->unk_168 != 0x13 && v->unk_164 != 0x13) v->unk_160 = 0x13;
            }
            v->unk_16C = t;
        }
        if (v->unk_24 <= 0.0f) {
            if (v->unk_168 != 0x1B && v->unk_164 != 0x1B) v->unk_160 = 0x1B;
        } else {
            d = v->unk_24 - v->unk_20;
            if (d > 0.5f && v->unk_1C < 5) {
                if (v->unk_168 != 0x1A && v->unk_164 != 0x1A) v->unk_160 = 0x1A;
                v->unk_1C = 5;
            } else if (d > 0.4f && v->unk_1C < 4) {
                if (v->unk_168 != 0x16 && v->unk_164 != 0x16) v->unk_160 = 0x16;
                v->unk_1C = 4;
            } else if (d > 0.3f && v->unk_1C < 3) {
                if (v->unk_168 != 0x15 && v->unk_164 != 0x15) v->unk_160 = 0x15;
                v->unk_1C = 3;
            } else if (d > 0.2f && v->unk_1C < 2) {
                if (v->unk_168 != 0x19 && v->unk_164 != 0x19) v->unk_160 = 0x19;
                v->unk_1C = 4;
            } else if (d > 0.4f && v->unk_1C < 1) {
                if (v->unk_168 != 0x18 && v->unk_164 != 0x18) v->unk_160 = 0x18;
                v->unk_1C = 1;
            }
        }
    }
    if (sound_stream_state_us.channels[1].handle == 0 && sound_stream_state_us.voice_request == -1 && sound_stream_state_us.channels[2].handle == 0) {
        if (v->unk_168 >= 0) {
            v->unk_164 = v->unk_168;
            v->unk_168 = -1;
        }
        t = v->unk_160;
        if (t >= 0) {
            v->unk_160 = -1;
            v->unk_168 = t;
            stream_voice_request_us((v->unk_D0[t] & 0x3FFF) + 6000, 0);
        }
    }
    if (sound_stream_state_us.channels[1].state == 0 && sound_stream_state_us.channels[2].state == 3 && sound_stream_state_us.channels[2].track < 0x1B58) {
        stream_voice_play_preloaded_us();
    }
}
/* localdecomp:end func_L23_003A1A20 */
