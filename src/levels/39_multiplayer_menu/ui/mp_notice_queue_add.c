#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_notice_queue_add.h"

typedef struct S_0067EF00 {
    s32 f0;
    s32 f4;
    s32 f8;
} S_0067EF00;

/* localdecomp:start func_L39_0067F648 */
/*
 * mp_notice_queue_add: Appends the text arg1 (up to 0x6F characters) with the owner arg0 to the
 * notice queue `mp_notice_queue` (12 entries of 0x70 bytes, owners in `mp_notice_queue_owners`) if it is not
 * full, and counts it in `mp_notice_queue_count` (entries) and `mp_notice_queue_new_count`.
 */
typedef struct MpNoticeText { char b[0x70]; } MpNoticeText;
extern s32 mp_notice_queue_count;
extern s32 mp_notice_queue_new_count;
extern void *mp_notice_queue_owners;
extern MpNoticeText mp_notice_queue[12];
char *mp_strncpy(char *, const char *, s32);

void mp_notice_queue_add(void *owner, const char *text) {
    if (mp_notice_queue_count < 12) {
        (&mp_notice_queue_owners)[mp_notice_queue_count] = owner;
        mp_strncpy(mp_notice_queue[mp_notice_queue_count].b, text, 0x6F);
        mp_notice_queue[mp_notice_queue_count].b[0x6F] = 0;
        mp_notice_queue_count++;
        mp_notice_queue_new_count++;
    }
}
/* localdecomp:end func_L39_0067F648 */

/* localdecomp:start func_L39_0067F6E8 */
/*
 * mp_notice_queue_take: Takes the oldest notice off the queue: copies its text to arg1, stores
 * its owner in *arg0 if arg0 is not 0, shifts the others down and resets the counter
 * `mp_notice_queue_new_count` and `mp_city_chat_new_lines`. Does nothing when the queue is empty.
 */
/* reuses the file's E_0067F648 / `mp_notice_queue` / `mp_strncpy` declarations */
extern s32 mp_notice_queue_count;
extern void *mp_notice_queue_owners;
extern s32 mp_notice_queue_new_count;
extern s32 mp_city_chat_pending;

void mp_notice_queue_take(void **owner_out, MpNoticeText *text_out) {
    s32 i;

    if (mp_notice_queue_count > 0) {
        mp_notice_queue_new_count = 0;
        mp_notice_queue_count = mp_notice_queue_count - 1;
        mp_city_chat_pending = 0;
        if (owner_out != 0) {
            *owner_out = mp_notice_queue_owners;
        }
        mp_strncpy(text_out->b, mp_notice_queue[0].b, 0x6F);
        text_out->b[0x6F] = 0;
        for (i = 0; i < 11; i++) {
            mp_strncpy(mp_notice_queue[i].b, mp_notice_queue[i + 1].b, 0x6F);
            mp_notice_queue[i].b[0x6F] = 0;
        }
    }
}
/* localdecomp:end func_L39_0067F6E8 */

/* localdecomp:start func_L39_0067F7B0 */
/*
 * mp_notice_queue_drop_v: Removes every queued notice whose text starts with 'V' (0x56) from
 * the notice queue, shifting the later ones down (the last one gets the character
 * `mp_notice_empty_char` as its first byte).
 */
/* reuses the file's E_0067F648 / `mp_notice_queue` / `mp_strncpy` declarations */
extern s32 mp_notice_queue_count;
extern u8 mp_notice_empty_char __attribute__((section(".data")));

void mp_notice_queue_drop_v(void) {
    s32 i;

    for (i = 0; i < mp_notice_queue_count; i++) {
        if ((u8)mp_notice_queue[i].b[0] == 0x56) {
            if (i < mp_notice_queue_count - 1) {
                mp_strncpy(mp_notice_queue[i].b, mp_notice_queue[i + 1].b, 0x6F);
                mp_notice_queue[i].b[0x6F] = 0;
            } else {
                mp_notice_queue[i].b[0] = mp_notice_empty_char;
            }
            mp_notice_queue_count--;
            i--;
        }
    }
}
/* localdecomp:end func_L39_0067F7B0 */
