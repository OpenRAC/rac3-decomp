#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005FB960 (src/levels/shared/L39_005FB708.c) */
typedef struct { s32 sector; s32 size; } MovieTocEntry;
typedef struct {
    s32 header;
    s32 base;
    MovieTocEntry files[1];
} MovieToc;
extern MovieToc mp_disc_directory_level_us;
extern s32 movie_queue_mp_us[];
extern s32 movie_sector_size_mp_us;
extern s32 func_003A3220(s32);
extern s32  movie_sector_mp_us;
extern s32  movie_sector_size_mp_us;
extern s32  movie_toc_entry_mp_us;
extern s32  movie_audio_channel_mp_us;
extern s32 D_L39_0024CBC0 __attribute__((section(".sdata")));
extern void func_001264E0(s32 a);
extern void stream_reset_mp_us(void);
extern void sound_stop_all_mp_us(void);
extern s32 D_L39_002405E8_005F91C8;
extern u8 D_1FE020[];
extern void func_003A3BB8(void);

/* localdecomp:start func_L39_005F91C8 */
typedef struct S_005FB960_Slot {
    u8 pad00[0x34];
    s32 w34;
    u8 pad38[0x14];
    s32 w4C;
} S_005FB960_Slot;

typedef struct S_005FB960_Sav {
    u8 pad00[0x15C];
    s32 a15C;
    u8 pad160[4];
    s32 a164;
} S_005FB960_Sav;

extern u8 mp_player_settings_us[];
extern s32 movie_queue_mp_us[];
extern s32 D_L39_0025F780_005F91C8[];
extern s32 texture_allocation_base_mp_us;
extern s32 D_001D4BE0_sda_005F91C8;
__asm__(".extern D_001D4BE0_sda_005F91C8, 4");
extern S_005FB960_Sav mp_memcard_block_us;
extern S_005FB960_Slot scene_player_mp_us;
extern s32 D_L39_0024CBD8_005F91C8;
extern u8 disc_read_mode_mp_us;
extern s32 D_L39_002405E8_005F91C8;
extern long texture_table_mp_us[];
extern u8 mp_game_vsync_callback_us[];

extern void func_0038E410(u8 *);
extern void func_003A3DA0(s32);
extern void func_L01_00478CA8_005F91C8(void);
extern void display_list_send(void);
extern void func_001264E0(s32);
extern void sound_stop_all_mp_us(void);
extern void stream_reset_mp_us(void);
extern s32 func_00194B28(s32);
extern void memcard_l39_update(void);
extern s32 func_00194A60(s32, s32, s32, u8 *);
extern void func_003A3288(s32, s32, s32, s32);
extern s32 func_003A32E0(s32, s32);
extern s32 func_003AA2E8(s32, s32, s32 (*)(s32, s32), s32, s32);
extern s32 func_003A3220(s32);
extern void func_0038E248(u8 *, s32 *, s32 *);
extern void func_0013A9D8(u8 *);
extern void func_001331A0(s32, s32);
extern void instance_draw_state_reset(void);
extern void func_003A3BB8(void);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void game_mode_pop_mp(s32, s32);

void mp_movie_mode_update_us(void) {
    u8 buf[16];
    s32 sp10;
    s32 sp14;
    s32 spA;
    s32 spB;
    s32 r;
    s32 done;
    s32 idx;
    s32 end;
    s32 *p;

    if (movie_sector_size_mp_us == 0) {
        func_0038E410((u8 *)movie_queue_mp_us);
        game_mode_pop_mp(0, 0);
        return;
    }
    spA = D_L39_0025F780_005F91C8[3];
    spB = D_L39_0025F780_005F91C8[5];
    end = spB + 0xF8000;
    func_003A3DA0(1);
    D_001D4BE0_sda_005F91C8 = texture_allocation_base_mp_us;
    func_L01_00478CA8_005F91C8();
    display_list_send();
    func_003A3DA0(1);
    func_001264E0(0);
    sound_stop_all_mp_us();
    stream_reset_mp_us();
    func_00194B28(0);
    while (mp_memcard_block_us.a15C >= 3 || mp_memcard_block_us.a164 >= 0) {
        memcard_l39_update();
    }
    sp14 = -1;
    done = sp10 = 0;
    do {
        if (movie_toc_entry_mp_us != 0 && *(s32 *)movie_toc_entry_mp_us != 0) {
            buf[0] = 100;
            buf[2] = 0;
            buf[1] = disc_read_mode_mp_us;
            func_00194B28(0);
            func_00194A60(*(s32 *)movie_toc_entry_mp_us + mp_disc_directory_level_us.base, 0x10, end, buf);
            func_00194B28(0);
            scene_player_mp_us.w4C = end;
        } else {
            scene_player_mp_us.w4C = 0;
        }
        scene_player_mp_us.w34 = 0;
        func_003A3288(spA, D_L39_0024CBD8_005F91C8 << 1, spB, 0xF8000);
        r = func_003AA2E8(movie_sector_mp_us, movie_sector_size_mp_us, func_003A32E0, movie_audio_channel_mp_us, D_L39_0024CBC0);
        p = movie_queue_mp_us;
        if ((r ^ 1) == 0) {
            ((u8 *)p)[0x64] = 1;
        }
        if (r != 0) {
            if (!(D_L39_002405E8_005F91C8 & 0x40)) {
                ((u8 *)p)[0x64] = 1;
                func_0038E410((u8 *)p);
            }
        }
        if (movie_queue_mp_us[0] != 0) {
            movie_queue_mp_us[0] = movie_queue_mp_us[0] + 1;
            if (movie_queue_mp_us[0] + mp_player_settings_us[0xAD] >= 4) {
                movie_queue_mp_us[0] = 1;
            }
            if (movie_queue_mp_us[0] == 2) {
                D_L39_002405E8_005F91C8 = 0;
                if (mp_player_settings_us[0xAD] != 0) {
                    D_L39_0024CBC0 = 0;
                    idx = func_003A3220(0x1D);
                } else {
                    D_L39_0024CBC0 = 1;
                    idx = func_003A3220(0x1F);
                }
            } else if (movie_queue_mp_us[0] == 3) {
                D_L39_0024CBC0 = 1;
                D_L39_002405E8_005F91C8 = 0;
                idx = func_003A3220(0x1E);
            } else {
                D_L39_0024CBC0 = 0;
                D_L39_002405E8_005F91C8 = 1;
                idx = func_003A3220(0);
            }
            movie_toc_entry_mp_us = (s32)&mp_disc_directory_level_us.files[idx * 2];
            movie_sector_mp_us = mp_disc_directory_level_us.files[idx * 2 + 1].sector + mp_disc_directory_level_us.base;
            movie_sector_size_mp_us = mp_disc_directory_level_us.files[idx * 2 + 1].size;
        } else if (movie_queue_mp_us[0x18] == 0) {
            done = 1;
        } else {
            func_0038E248((u8 *)movie_queue_mp_us, &sp10, &sp14);
            if (sp14 == 0) {
                D_L39_0024CBC0 = sp10 == 0x1F;
                idx = func_003A3220(sp10);
                movie_toc_entry_mp_us = (s32)&mp_disc_directory_level_us.files[idx * 2];
                movie_sector_mp_us = mp_disc_directory_level_us.files[idx * 2 + 1].sector + mp_disc_directory_level_us.base;
                movie_sector_size_mp_us = mp_disc_directory_level_us.files[idx * 2 + 1].size;
            } else if (sp14 == 1) {
                done = 1;
            }
        }
    } while (!done);
    func_00194B28(0);
    func_0013A9D8(mp_game_vsync_callback_us);
    func_001331A0(0, 0);
    instance_draw_state_reset();
    texture_table_mp_us[4] = 0;
    func_003A3BB8();
    if (r == 0 && sp14 == 1) {
        game_mode_push_mp(2, 2, sp10, 0, 0);
    } else {
        game_mode_pop_mp(0, 0);
    }
}
/* localdecomp:end func_L39_005F91C8 */
