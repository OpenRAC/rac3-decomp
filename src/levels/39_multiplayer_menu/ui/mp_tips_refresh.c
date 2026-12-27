#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006CB348 */
__asm__(".extern D_L39_0024D760, 16");
extern struct MpLobbyContext *mp_lobby_context;
extern u8 mp_tips_separator[];
extern u8 mp_tips_prefix[];
extern s32 mp_news_request(void *, s32);
extern s32 mp_strncmp(void *, void *, s32);

typedef struct TipsHeaderData {
    /* 0x00 */ s32 header;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 *list;
} TipsHeaderData;
typedef struct TipsWidget {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ void **methods;
} TipsWidget;
typedef struct TipsNewsList {
    /* 0x0000 */ u8 pad[0x2F89];
    /* 0x2F89 */ u8 pending;
    /* 0x2F8A */ u8 pad2[6];
    /* 0x2F90 */ s32 revision;
    /* 0x2F94 */ s32 currentGroup;
    /* 0x2F98 */ s32 pad3;
    /* 0x2F9C */ TipsHeaderData groups[1];
} TipsNewsList;
typedef struct TipsListData {
    /* 0x000 */ u8 pad[0x114];
    /* 0x114 */ TipsWidget *list;
    /* 0x118 */ u8 pad2[0x2A8 - 0x118];
    /* 0x2A8 */ u8 requestNews;
    /* 0x2A9 */ u8 pad3[3];
    /* 0x2AC */ s32 revision;
    /* 0x2B0 */ s32 count;
} TipsListData;

/*
 * Fetch announcements and keep messages with the five-byte tips prefix. Pair each with a separator
 * for the text widget.
 */
void mp_tips_refresh(TipsListData *screen)
{
    TipsNewsList *news;
    TipsHeaderData *entry;
    struct { void *message; void *separator; } pairs[0x40];
    s32 i;
    s32 count;
    u8 *tag;
    u8 pending;
    s32 lastIndex = 0x3F;

    news = (void *)mp_lobby_context->news;
    entry = 0;
    if (news->currentGroup >= 0) {
        entry = &news->groups[news->currentGroup];
    }
    if (screen->requestNews != 0 && news->pending == 0) {
        mp_news_request(news, 1);
        screen->requestNews = 0;
    }
    pending = news->pending;
    if (pending == 0 && entry != 0) {
        if (screen->revision != news->revision) {
            screen->revision = news->revision;
            tag = mp_tips_separator;
            screen->count = entry->count > lastIndex ? 0x40 : entry->count;
            count = 0;
            for (i = 0; i < screen->count; i++) {
                u8 *message = (u8 *)entry->list[i] + 0x20;
                if (mp_strncmp(message, mp_tips_prefix, 5) == 0) {
                    /* The widget takes alternating lines of text and separators. */
                    pairs[count].message = message;
                    pairs[count].separator = tag;
                    count++;
                }
            }
            screen->count = count;
            ((void (*)(void *, s32, void *))screen->list->methods[0x6C / 4])(screen->list, count * 2, pairs);
            ((void (*)(void *, s32, void *))screen->list->methods[0x20 / 4])(screen->list, 2, 0);
        }
    }
}
/* localdecomp:end func_L39_006CB348 */

LINKER_REMNANT("asm/levels", func_L39_006CB4C8);
