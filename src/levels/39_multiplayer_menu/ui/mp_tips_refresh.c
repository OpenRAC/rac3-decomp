#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_006CB348 */
typedef struct TipsNewsData { u8 pad[0x54]; void *news; } TipsNewsData;
__asm__(".extern D_L39_0024D760, 16");
extern TipsNewsData *mp_lobby_context;
extern u8 mp_tips_separator[];
extern u8 mp_tips_prefix[];
extern s32 mp_news_request(void *, s32);
extern s32 mp_strncmp(void *, void *, s32);

typedef struct TipsHeaderData { s32 header; s32 count; s32 *list; } TipsHeaderData;
typedef struct TipsWidget { u8 pad[0x60]; void **methods; } TipsWidget;
typedef struct TipsNewsList { u8 pad[0x2F89]; u8 pending; u8 pad2[6]; s32 revision; s32 currentGroup; s32 pad3; TipsHeaderData groups[1]; } TipsNewsList;
typedef struct TipsListData { u8 pad[0x114]; TipsWidget *list; u8 pad2[0x2A8 - 0x118]; u8 requestNews; u8 pad3[3]; s32 revision; s32 count; } TipsListData;

/* mp_tips_refresh: (screen) Fetch announcements and keep messages with the five-byte tips
 * prefix. Pair each with a separator for the text widget. */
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

    news = (TipsNewsList *)mp_lobby_context->news;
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
