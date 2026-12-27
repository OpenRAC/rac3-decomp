#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/system_types.h"

/*
 * NTSC-U version of `stream_update` in src/boot_elf/text/system/bank_load_store_callback.c: 60 Hz
 * timers, 12 -> 15, 250 -> 300, 350 -> 420.
 */
/* localdecomp:start func_U_003A21F0 */
extern StreamUpdateState D_1CCFD0_003A21F0;
__asm__(".extern D_U_001D6DB0, 4");
__asm__(".extern D_U_001D6DB4, 4");
extern f32 stream_music_volume_us;
extern f32 stream_sound_volume_us;
extern s32 timer_tick(void *);
extern void stream_voice_start(s32, s32, s32, s32 *, s32);
extern s32 snd_queue_command_21(s32, s32, s32, s32, s32, s32, void *, long);
extern void snd_queue_command_21_no_callback(s32, s32, s32, s32, s32, s32);
extern s32 sound_set_volume(u32, s32);
extern s32 snd_CheckLoadInProgress(s32);
extern void music_restart_track(s32, s32, s32);
extern void music_queue_next_part(s32, s32, s32);
extern int music_start_transition(int, int, int, int);
extern void stream_poll_callback(s32, long);
extern void music_start_track(s32, s32, s32);
extern void snd_queue_command_2e(s32);
extern void stream_channel_update(void *);
extern s32 disc_read_start(s32, s32, s32);
/* Per-frame update of music and stream sounds: starts or replaces the main music, steps the
   crossfade to a queued track, starts a requested stream sound, applies the volume settings,
   updates the four channels and handles finished or failed disc reads. */
void stream_update_boot_us(void) {
    s32 x;
    s16 h;
    if (D_1CCFD0_003A21F0.unk_07 != 0) return;
    if (!(D_1CCFD0_003A21F0.e[0].fl & 0x8000) && !(D_1CCFD0_003A21F0.e[0].st & 0x8000)) {
        if (D_1CCFD0_003A21F0.e[0].h == 0 && (D_1CCFD0_003A21F0.e[0].flags & 1) && D_1CCFD0_003A21F0.track == -1) {
            music_restart_track(D_1CCFD0_003A21F0.e[0].a, D_1CCFD0_003A21F0.e[0].flags, D_1CCFD0_003A21F0.e[0].b);
        } else if (D_1CCFD0_003A21F0.e[0].h != 0 && D_1CCFD0_003A21F0.e[0].h != 0xFFFFFFFF && D_1CCFD0_003A21F0.e[0].st == 8) {
            music_queue_next_part(D_1CCFD0_003A21F0.e[0].a, D_1CCFD0_003A21F0.e[0].flags, D_1CCFD0_003A21F0.e[0].b);
        }
    }
    if (timer_tick(&D_1CCFD0_003A21F0.unk_38) != 0 && D_1CCFD0_003A21F0.track != -1 && D_1CCFD0_003A21F0.state == 0) {
        if (D_1CCFD0_003A21F0.e[0].a != D_1CCFD0_003A21F0.track) {
        if (D_1CCFD0_003A21F0.unk_3E == -1) {
            if (D_1CCFD0_003A21F0.e[0].st & 0x8000) {
                D_1CCFD0_003A21F0.state = 3;
                D_1CCFD0_003A21F0.e[0].st = 5;
            } else {
                D_1CCFD0_003A21F0.unk_34 = 15;
                D_1CCFD0_003A21F0.e[3].unk_18 = 15;
                D_1CCFD0_003A21F0.state = 6;
            }
            D_1CCFD0_003A21F0.unk_38 = 300;
        } else if (music_start_transition(D_1CCFD0_003A21F0.track, D_1CCFD0_003A21F0.unk_3E, D_1CCFD0_003A21F0.e[0].flags, D_1CCFD0_003A21F0.e[0].b) != 0) {
            D_1CCFD0_003A21F0.unk_38 = 420;
        }
        } else D_1CCFD0_003A21F0.track = -1;
    }
    if (D_1CCFD0_003A21F0.sound_id >= 0) {
        if (D_1CCFD0_003A21F0.e[2].h == 0) {
            stream_voice_start(D_1CCFD0_003A21F0.sound_id, 0, D_1CCFD0_003A21F0.moby, &D_1CCFD0_003A21F0.e[2].h, 0x400);
            D_1CCFD0_003A21F0.moby = 0;
            D_1CCFD0_003A21F0.sound_id = -1;
        } else if (D_1CCFD0_003A21F0.e[2].st != 6 && D_1CCFD0_003A21F0.e[2].st != 7) {
            D_1CCFD0_003A21F0.e[2].st = 5;
        }
    }
    if (D_1CCFD0_003A21F0.e[0].st != 9 && D_1CCFD0_003A21F0.e[0].h != 0xFFFFFFFF && !(D_1CCFD0_003A21F0.e[0].fl & 0x8000) && !(D_1CCFD0_003A21F0.e[0].st & 0x8000)
        && (D_1CCFD0_003A21F0.unk_3E == -1 || (!(D_1CCFD0_003A21F0.e[3].fl & 0x8000) && !(D_1CCFD0_003A21F0.e[3].st & 0x8000)))) {
        switch (D_1CCFD0_003A21F0.state) {
        case 6: {
            u32 old = D_1CCFD0_003A21F0.e[0].h;
            D_1CCFD0_003A21F0.e[0].h = 0xFFFFFFFF;
            snd_queue_command_21(old, 5, D_1CCFD0_003A21F0.e[0].b * D_1CCFD0_003A21F0.e[3].unk_18 / D_1CCFD0_003A21F0.unk_34, 0, 0, 0, stream_poll_callback, (long)&D_1CCFD0_003A21F0.e[0].h);
            if (timer_tick(&D_1CCFD0_003A21F0.e[3].unk_18) != 0) {
                D_1CCFD0_003A21F0.state = 3;
                D_1CCFD0_003A21F0.e[0].st = 5;
            }
            break;
        }
        case 2: {
            s32 v = D_1CCFD0_003A21F0.e[0].b * (D_1CCFD0_003A21F0.unk_34 - (D_1CCFD0_003A21F0.unk_30 - D_1CCFD0_003A21F0.e[3].unk_18)) / D_1CCFD0_003A21F0.unk_34;
            if (v <= 0 || !((D_1CCFD0_003A21F0.e[3].st == 4 && D_1CCFD0_003A21F0.e[3].unk_10 != 0) || D_1CCFD0_003A21F0.e[3].h != 0) || D_1CCFD0_003A21F0.e[0].h == 0) {
                D_1CCFD0_003A21F0.state = 3;
                D_1CCFD0_003A21F0.e[0].st = 5;
            } else if (D_1CCFD0_003A21F0.e[0].st != 9) {
                u32 old = D_1CCFD0_003A21F0.e[0].h;
                D_1CCFD0_003A21F0.e[0].h = 0xFFFFFFFF;
                snd_queue_command_21(old, 5, v, 0, 0, 0, stream_poll_callback, (long)&D_1CCFD0_003A21F0.e[0].h);
            }
            break;
        }
        case 3:
            if (D_1CCFD0_003A21F0.e[0].st == 0 && (D_1CCFD0_003A21F0.e[3].unk_10 != 0 || D_1CCFD0_003A21F0.e[3].h == 0)) {
                music_start_track(D_1CCFD0_003A21F0.track, D_1CCFD0_003A21F0.e[0].flags, D_1CCFD0_003A21F0.e[0].b);
                D_1CCFD0_003A21F0.track = -1;
                D_1CCFD0_003A21F0.state = 4;
            }
            break;
        case 4:
            if (D_1CCFD0_003A21F0.e[0].st == 3 && (D_1CCFD0_003A21F0.e[3].unk_18 < D_1CCFD0_003A21F0.unk_34 || D_1CCFD0_003A21F0.e[3].st != 4 || (D_1CCFD0_003A21F0.e[3].unk_10 == 0 && D_1CCFD0_003A21F0.e[3].h == 0))) {
                snd_queue_command_2e(D_1CCFD0_003A21F0.e[0].h);
                D_1CCFD0_003A21F0.e[0].st = 8;
                D_1CCFD0_003A21F0.state = 5;
            }
            break;
        case 5:
            if (D_1CCFD0_003A21F0.e[3].st != 4 || D_1CCFD0_003A21F0.e[3].unk_10 == 0) D_1CCFD0_003A21F0.state = 0;
            break;
        }
    }
    {
        StreamUpdateChannel *e;
        x = stream_music_volume_us * 1024.0f;
        e = &D_1CCFD0_003A21F0.e[0];
        if (e->st == 4 && D_1CCFD0_003A21F0.e->h != 0xFFFFFFFF) snd_queue_command_21_no_callback(D_1CCFD0_003A21F0.e->h, 1, x, 0, 0, 0);
        x = stream_sound_volume_us * 1024.0f;
        e = &D_1CCFD0_003A21F0.e[1];
        if (e->st == 4 && e->h != 0xFFFFFFFF && e->slot != -1) sound_set_volume(e->slot, x);
    }
    stream_channel_update(&D_1CCFD0_003A21F0.e[0].h);
    stream_channel_update(&D_1CCFD0_003A21F0.e[3].h);
    stream_channel_update(&D_1CCFD0_003A21F0.e[1].h);
    stream_channel_update(&D_1CCFD0_003A21F0.e[2].h);
    if (D_1CCFD0_003A21F0.e[2].st == 2 && D_1CCFD0_003A21F0.e[2].timer < 0) {
        if (D_1CCFD0_003A21F0.e[1].st != 6 && D_1CCFD0_003A21F0.e[1].st != 7) D_1CCFD0_003A21F0.e[1].st = 5;
        if (D_1CCFD0_003A21F0.e[2].st != 6 && D_1CCFD0_003A21F0.e[2].st != 7) D_1CCFD0_003A21F0.e[2].st = 5;
    } else {
        D_1CCFD0_003A21F0.e[2].timer--;
    }
    if (D_1CCFD0_003A21F0.unk_06 != 0) {
        if (snd_CheckLoadInProgress(1) == 0) {
            D_1CCFD0_003A21F0.read_state = 0;
            D_1CCFD0_003A21F0.unk_06 = 0;
            if (D_1CCFD0_003A21F0.unk_18 != 0) {
                void (*fn)(s32, s32) = D_1CCFD0_003A21F0.unk_18;
                s32 a = D_1CCFD0_003A21F0.unk_1C;
                D_1CCFD0_003A21F0.unk_18 = 0;
                D_1CCFD0_003A21F0.unk_1C = 0;
                fn(a, 0);
            }
        }
    } else {
        h = D_1CCFD0_003A21F0.read_state;
        if (h == 2) {
            D_1CCFD0_003A21F0.read_state = 0;
            disc_read_start(D_1CCFD0_003A21F0.unk_14, D_1CCFD0_003A21F0.sector, D_1CCFD0_003A21F0.count);
            if (D_1CCFD0_003A21F0.read_state == 0) D_1CCFD0_003A21F0.read_state = h;
        }
    }
}
/* localdecomp:end func_U_003A21F0 */
