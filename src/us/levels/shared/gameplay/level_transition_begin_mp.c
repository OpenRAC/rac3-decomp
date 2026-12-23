#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0060B948 (src/levels/shared/L39_0060B948.c) */
/* localdecomp:start func_L39_00609248 */
#include "vu0.h"

typedef struct {
    s16 key;
    s16 mode;
    s32 idx;
    s32 a;
    s32 b;
} TransitionRule;

typedef struct {
    s32 f0;
    void (*f4)(s32, s32);
    s32 f8;
    s32 fC;
    void (*f10)(void);
    void (*f14)(void);
} TransitionType;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} P_0060B948;

typedef struct {
    u8 pad0[0x228];
    f32 f228;
    f32 f22C;
    u8 pad1[0x238 - 0x230];
    f32 f238;
    f32 f23C;
    u8 pad2[0x250 - 0x240];
    s32 f250;
    s32 f254;
    s32 f258;
} TransitionViewDefaults;

typedef struct {
    u8 pad0[0x20];
    s16 f20;
    s16 f22;
    u8 pad1[0x2C - 0x24];
    s16 f2C;
    s16 f2E;
    u8 pad2[0x64 - 0x30];
    s32 f64;
} TransitionState;

__asm__(".extern D_L39_0024BC6C, 16");
__asm__(".extern D_L39_0024BC40, 16");
__asm__(".extern D_L39_0024145C, 16");
__asm__(".extern D_L39_00244000, 16");
__asm__(".extern D_L39_0024BB64, 16");
__asm__(".extern D_L39_0024BB65, 16");
__asm__(".extern D_L39_0024BB66, 16");
__asm__(".extern D_L39_0024BB68_00609248, 16");
__asm__(".extern D_L39_0024BB6C_00609248, 16");
__asm__(".extern D_L39_0024BB70_00609248, 16");
__asm__(".extern D_L39_0024BB74, 16");
__asm__(".extern D_L39_00240408_00609248, 16");
extern u8 D_L39_0025F680_00609248[];
extern P_0060B948 coll_result_mp_us;
extern TransitionState mp_transition_state_us;
extern s32 mp_sound_state_us[];
extern s32 mp_level_sound_defs_us;
extern s32 requested_level_mp_us;
extern s32 current_level_mp_us;
extern s32 pending_cutscene_id_mp_us;
extern TransitionRule transition_rules_mp_us[];
extern TransitionType transition_types_mp_us[];
extern TransitionViewDefaults mp_view_context_us;
extern u8 fog_red_mp_us;
extern u8 fog_green_mp_us;
extern u8 fog_blue_mp_us;
extern f32 D_L39_0024BB68_00609248;
extern f32 D_L39_0024BB6C_00609248;
extern f32 D_L39_0024BB70_00609248;
extern f32 fog_far_intensity_mp_us;
extern f32 D_L39_0024E150[];
extern u8 level_toc_buffer_mp_us[];
extern s32 D_L39_00240408_00609248;
extern u8 mp_stream_state_level_us[];

extern s32 D_001DA138_sda_00609248;
extern s32 D_001DA13C_sda_00609248;
extern s32 D_001DA11C_sda_00609248;
extern s32 D_001DA118_sda_00609248;
extern void (*D_001DA110_sda_00609248)(void);
extern void (*D_001DA104_sda_00609248)(s32, s32);
extern s32 D_001DA108_sda_00609248;
extern s32 D_001DA10C_sda_00609248;
extern void (*D_001DA114_sda_00609248)(void);

extern void func_00388440(void *, s32, s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void game_mode_apply_pending_mp(void);
extern void func_001264E0(s32);
extern void func_00194CB8(s32, s32, s32, s32, s32);
extern void func_00194760(void);
extern s32 func_00193680(void);
extern void sound_stop_all_mp_us(void);
extern void stream_reset_mp_us(void);
extern void func_00193C70(s32);
extern void func_00193C40(void);
extern void func_0038DA28(s32, s32, s32);
extern void func_00195048(s32, void *);
extern s32 func_00195AE8(void);
extern void func_003B8BC8(void);
extern void func_L01_004CADA0_00609248(void);
extern void transition_draw_scene_mp(void);

s32 level_transition_begin_mp(void) {
    s32 i;
    TransitionRule *e;
    TransitionType *g;
    s32 mode;
    s32 saved;
    s32 v;
    s32 key;
    s32 m;

    func_00388440(D_L39_0025F680_00609248, -1, 0x80);
    game_mode_push_mp(6, 2, 0, 0, 0);
    game_mode_apply_pending_mp();
    coll_result_mp_us.f10 |= 0x80000000;
    func_001264E0(0);
    func_00194CB8(2, 0, 0, 0, 0);
    func_00194760();
    func_00193680();
    sound_stop_all_mp_us();
    stream_reset_mp_us();
    mp_stream_state_level_us[7] = 1;
    for (i = 0; i < 6; i++) {
        if (mp_sound_state_us[0x24 + i] != 0) {
            func_00193C70(mp_sound_state_us[0x24 + i]);
            func_00193C40();
            mp_level_sound_defs_us = 0;
            mp_sound_state_us[0x24 + i] = 0;
        }
    }
    mp_transition_state_us.f20 = 2;
    mp_transition_state_us.f2E = -1;
    mp_transition_state_us.f22 = -1;
    mp_transition_state_us.f2C = 0;
    mp_transition_state_us.f64 = -1;
    pending_cutscene_id_mp_us = 0;
    key = current_level_mp_us;
    m = requested_level_mp_us;
    D_001DA138_sda_00609248 = key;
    D_001DA13C_sda_00609248 = m;
    e = transition_rules_mp_us;
    i = 0;
    do {
        if (e->key == -1) {
            if (e->mode == m) break;
        }
        if (e->key == key) {
            if (e->mode == -1) break;
            if (e->mode == m) break;
        }
        i++;
        e++;
    } while (i < 17);
    mode = 2;
    D_001DA11C_sda_00609248 = 0;
    D_001DA118_sda_00609248 = 0;
    if (i < 17) {
        D_001DA11C_sda_00609248 = e->b;
        D_001DA118_sda_00609248 = e->a;
        mode = e->idx;
    }
    g = &transition_types_mp_us[mode];
    D_001DA110_sda_00609248 = transition_draw_scene_mp;
    D_001DA104_sda_00609248 = 0;
    D_001DA108_sda_00609248 = 0;
    D_001DA10C_sda_00609248 = 0;
    D_001DA114_sda_00609248 = 0;
    if (g->f4) D_001DA104_sda_00609248 = g->f4;
    if (g->f8) D_001DA108_sda_00609248 = g->f8;
    if (g->fC) D_001DA10C_sda_00609248 = g->fC;
    if (g->f10) D_001DA110_sda_00609248 = g->f10;
    if (g->f14) D_001DA114_sda_00609248 = g->f14;
    mp_view_context_us.f22C = 524288.0f;
    mp_view_context_us.f238 = 255.0f;
    mp_view_context_us.f23C = 128.0f;
    mp_view_context_us.f258 = 0x10;
    mp_view_context_us.f250 = 0;
    mp_view_context_us.f254 = 0;
    mp_view_context_us.f228 = 0.0f;
    v = g->f0;
    mp_transition_state_us.f2E = v;
    fog_red_mp_us = mp_view_context_us.f250;
    fog_green_mp_us = mp_view_context_us.f254;
    fog_blue_mp_us = mp_view_context_us.f258;
    D_L39_0024BB68_00609248 = mp_view_context_us.f228;
    D_L39_0024BB6C_00609248 = 524288.0f;
    D_L39_0024BB70_00609248 = 255.0f;
    fog_far_intensity_mp_us = 128.0f;
    func_0038DA28(0, 0, 0);
    saved = requested_level_mp_us;
    coll_result_mp_us.f10 |= 0x80000000;
    qzero(D_L39_0024E150);
    D_L39_0024E150[2] = -1.0f;
    current_level_mp_us = saved;
    D_L39_00240408_00609248 = 0;
    (&D_L39_00240408_00609248)[1] = 0;
    func_00195048(saved, level_toc_buffer_mp_us);
    func_00195AE8();
    func_003B8BC8();
    func_L01_004CADA0_00609248();
    if (D_001DA104_sda_00609248 != 0) {
        D_001DA104_sda_00609248(D_001DA118_sda_00609248, D_001DA11C_sda_00609248);
    }
    return 1;
}
/* localdecomp:end func_L39_00609248 */
