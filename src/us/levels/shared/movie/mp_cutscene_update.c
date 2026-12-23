#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005FC688 (src/levels/shared/L39_005FC688.c). */
/* localdecomp:start func_L39_005F9EF0 */
#include "vu0.h"

typedef struct {
    u8 p0[0xC];
    f32 fC;
    u8 p10[0x24];
    u16 h34;
    u8 p36[0xA];
    u8 b40;
    u8 b41;
    u8 p42[2];
    f32 f44;
    u8 p48[0x19];
    u8 b61;
    u8 p62;
    u8 b63;
    u8 p64[4];
    u8 *w68;
    u8 p6C[3];
    u8 b6F;
    u8 p70[0x44];
    s16 hB4;
} CutsceneActor;

typedef struct {
    u8 p0[0x34];
    s32 w34;
    s32 w38;
    s32 w3C;
    s16 h40;
    u8 p42[2];
    s16 h44;
    u8 p46[2];
    s16 h48;
    u8 p4A[0x16];
    s8 b60;
    u8 p61[0x13F];
    CutsceneActor *arr[1];
} CutscenePlayer;

typedef struct {
    u8 p0[0x1A4];
    s32 w1A4;
} CutscenePad;

extern CutscenePlayer scene_player_mp_us;
extern u8 movie_queue_mp_us[];
extern f32 screen_fade_mp_us;
extern s32 D_L39_002405E8_005F91C8;
extern CutscenePad *mp_active_pad_us;
extern s32 mp_player_settings_us[];
extern s16 D_L39_002257E4[];

extern void func_0038E410(s32 *);
extern s32 game_mode_pop_mp(s32, s32);
extern void draw_requests_clear_mp(void);
extern void func_L04_00430D10(void);
extern void func_003C7AE8(void);
extern void sound_update_emitters_mp(void);
extern void func_003C7DE0(void);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern s32 func_L39_005BF880(void);
extern s32 popup_queue_show_next_mp(void *);
extern s16 stream_pump_mp_us(s32);
extern void scene_chunk_start_actors_mp(void);
extern s32 scene_chunk_read_mp(s32);
extern s32 cutscene_camera_update_mp(void);
extern void func_003BD490(void *);
extern void func_003886E8(void *, void *, f32);
extern void func_003C26C8(void *);
extern f32 func_003887C8(void *, void *);
extern void func_003886C0(void *, void *, void *, f32);
extern void moby_ground_probe(void *);
extern void func_L39_0059CC68(void);
extern s32 func_L39_005EF018(void);
extern void func_003CB5B0(void);
extern void shadow_direction_update_mp(void);
extern void mp_frame_counters_update_us(void);

void func_L39_005F9EF0(void) {
    s32 k;
    s32 lim;
    s32 done;
    s32 end;
    s32 r;
    s32 i;
    vu0_v4 a, b;

    if (scene_player_mp_us.b60 != 0) {
        return;
    }
    if (scene_player_mp_us.h40 == 0) {
        func_0038E410((s32 *)movie_queue_mp_us);
        scene_player_mp_us.b60 = 1;
        game_mode_pop_mp(0, 0);
        return;
    }
    if (scene_player_mp_us.h40 < scene_player_mp_us.w34 + 15) {
        k = scene_player_mp_us.h40 - 15;
        screen_fade_mp_us = (f32)(scene_player_mp_us.w34 - k) * 0.06666667f;
    }
    draw_requests_clear_mp();
    func_L04_00430D10();
    func_003C7AE8();
    sound_update_emitters_mp();
    func_003C7DE0();
    scene_player_mp_us.w38++;
    scene_player_mp_us.w34++;
    if (scene_player_mp_us.w34 < 30) {
        func_003BEBF8(&screen_fade_mp_us, 0.0f, 0.040000003f);
        if (screen_fade_mp_us > 1.0f) {
            screen_fade_mp_us = 1.0f;
        }
    }
    if (scene_player_mp_us.w34 >= scene_player_mp_us.h48) {
        func_L39_005BF880();
    }
    done = 0;
    end = scene_player_mp_us.w34 >= scene_player_mp_us.h40;
    if (scene_player_mp_us.w34 >= 18 && screen_fade_mp_us == 0.0f) {
        if (!(D_L39_002405E8_005F91C8 & 0x80)) {
            s32 f = D_L39_002405E8_005F91C8 & ~0xC0;
            if (f != 2) {
                if (f == 0 && (mp_active_pad_us->w1A4 & 0x9FF)) {
                    done = 1;
                } else {
                    s32 m = mp_active_pad_us->w1A4 & 0x800;
                    done = m != 0;
                }
            }
        }
    }
    if (done) {
        D_L39_002405E8_005F91C8 &= ~0x80;
        movie_queue_mp_us[0x64] = 1;
        func_0038E410((s32 *)movie_queue_mp_us);
        scene_player_mp_us.b60 = 1;
        game_mode_pop_mp(0, 0);
    } else if (end) {
        D_L39_002405E8_005F91C8 &= ~0x80;
        scene_player_mp_us.b60 = 1;
        if (popup_queue_show_next_mp(movie_queue_mp_us) == 0) {
            game_mode_pop_mp(0, 0);
        }
    } else {
        lim = 0x60;
        if (mp_player_settings_us[0]) {
            lim = 0x50;
        }
        if (scene_player_mp_us.w38 >= lim) {
            scene_player_mp_us.w3C++;
            if (D_L39_002257E4[0] != 0) {
                stream_pump_mp_us(1);
            }
            scene_chunk_start_actors_mp();
            scene_chunk_read_mp(scene_player_mp_us.w3C + 1);
        }
        r = cutscene_camera_update_mp();
        for (i = 0; i < scene_player_mp_us.h44; i++) {
            CutsceneActor *o = scene_player_mp_us.arr[i];
            u8 *base;
            s32 h = scene_player_mp_us.w38 >> 1;
            o->b41 = h + 1;
            o->b40 = h;
            func_003BD490(o);
            o->f44 = (f32)(scene_player_mp_us.w38 & 1) * 0.5f;
            if (r != 0 && (scene_player_mp_us.w38 & 1) && o->hB4 == 0) {
                o->f44 = 1.0f;
            }
            base = o->w68;
            func_003886E8(&a, base + o->b40 * 16, 1.0f - o->f44);
            func_003886E8(&b, base + o->b41 * 16, o->f44);
            vec_add_ab((u8 *)o + 0x10, &a, &b);
            o->b61 = 0xFF;
            func_003C26C8(o);
            if (o->b63) {
                if (scene_player_mp_us.w3C != 0 && scene_player_mp_us.w38 < 16) {
                    f32 d = func_003887C8(o, (u8 *)o + 0xF0);
                    if (d < 20.0f) {
                        f32 s = (f32)scene_player_mp_us.w38 * 0.0625f;
                        func_003886C0(o, (u8 *)o + 0xF0, o, s);
                        o->fC += d * (1.0f - s);
                    }
                } else {
                    *(vu0_q *)((u8 *)o + 0xF0) = *(vu0_q *)o;
                    o->h34 |= 0x100;
                }
            }
            if (o->b6F) {
                moby_ground_probe(o);
            }
        }
    }
    func_L39_0059CC68();
    func_L39_005EF018();
    func_003CB5B0();
    shadow_direction_update_mp();
    mp_frame_counters_update_us();
}
/* localdecomp:end func_L39_005F9EF0 */
