#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0069FD38 */
extern void mp_menu_elements_create(void *a0, void *p1, void *p2, void *p3, void *p4, void *p5, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);
/* mp_match_rules_frame: (screen) Create the shared frame and highlight elements for match
 * rules. */
void mp_match_rules_frame(void *screen)
{
    s32 elementIds[4];
    mp_menu_elements_create(screen, elementIds, elementIds, elementIds, elementIds, elementIds, 0.5f, 0.5f, 1.0f, 1.0f, 1.675f);
}
/* localdecomp:end func_L39_0069FD38 */

/* localdecomp:start func_L39_0069FD88 */
/* best: 32 diff under --mode S --as ps2as (file flags: far more, inline float constants need ps2as). Everything before the last loop matches. Last loop: retail tests f2AC[i] first, loads w[i+8] straight into $a0, bumps i in each arm and closes with slti/bnez (no bnel); mine hoists the 0x2AC load and the color constant and rotates with bnel. Tried swapping arms and an element local. */
typedef struct MatchRulesWidget MatchRulesWidget;
typedef struct {
    char _p0[0x1C];
    void (*setState)(MatchRulesWidget *, s32, s32);
    char _p20[4];
    void (*setText)(MatchRulesWidget *, char *);
    char _p28[0x18];
    void (*setFont)(MatchRulesWidget *, s32);
    void (*setTextOffset)(MatchRulesWidget *, s32, f32, f32);
    char _p48[8];
    void (*setColor)(MatchRulesWidget *, u32);
} MatchRulesWidgetMethods;
struct MatchRulesWidget {
    char _p0[0x60];
    MatchRulesWidgetMethods *methods;
};
typedef struct {
    char _p0[0x110];
    MatchRulesWidget *items[16];
    char _p150[0x2A8 - 0x150];
    s32 minutes;
    u8 *weapons;
    s32 mode;
    u8 nodes;
    char _p2B5[3];
    s32 killLimit;
    s32 captures;
    s32 style;
    u8 teams;
    u8 ruleTwo;
    u8 ruleThree;
    u8 ruleFour;
    u8 ruleSix;
} MatchRulesScreen;

extern s32 mp_menu_slot_push(s32);
extern void mp_menu_enter(MatchRulesScreen *);
extern char *text_get(s32);
extern s32 mp_sprintf(char *, char *, ...);
extern void mp_menu_row_bars_set(MatchRulesScreen *, s32, s32, u32, f32, f32, f32, f32);
extern char mp_match_rules_off_rule_text[];

/* mp_match_rules_open: (screen) Screen 39 (match rules). Format the mode, time and score
 * limits. Dim the icons for disabled weapons. */
void mp_match_rules_open(MatchRulesScreen *screen) {
    char limitText[64];
    s32 i;

    mp_menu_slot_push(0x320000);
    mp_menu_enter(screen);
    for (i = 0; i < 8; i++) {
        screen->items[i]->methods->setFont(screen->items[i], 1);
        screen->items[i]->methods->setTextOffset(screen->items[i], 1, 0.435f, 0.0f);
        screen->items[i]->methods->setState(screen->items[i], 1, 0);
    }
    if (screen->mode == 1) {
        screen->items[0]->methods->setText(screen->items[0], text_get(0x10E2));
        if (screen->captures == 0) {
            screen->items[7]->methods->setText(screen->items[7], text_get(0x166C));
        } else if (screen->captures == 1) {
            screen->items[7]->methods->setText(screen->items[7], text_get(0x166E));
        } else {
            mp_sprintf(limitText, text_get(0x166D), screen->captures);
            screen->items[7]->methods->setText(screen->items[7], limitText);
        }
        if (screen->style == 0) {
            screen->items[0]->methods->setText(screen->items[0], text_get(0x1670));
        } else {
            screen->items[0]->methods->setText(screen->items[0], text_get(0x166F));
        }
        mp_menu_row_bars_set(screen, 0, 7, 0x332299DE, 0.502f, 0.2706f, 0.05859998f, 0.45499998f);
    } else if (screen->mode == 0) {
        screen->items[0]->methods->setText(screen->items[0], text_get(0x1024));
        screen->items[7]->methods->setState(screen->items[7], 0, 0);
        if (screen->style == 0) {
            screen->items[0]->methods->setText(screen->items[0], text_get(0x185A));
        } else {
            screen->items[0]->methods->setText(screen->items[0], text_get(0x185B));
        }
        mp_menu_row_bars_set(screen, 0, 6, 0x332299DE, 0.502f, 0.2706f, 0.05859998f, 0.45499998f);
    } else {
        if (screen->teams != 0) {
            screen->items[0]->methods->setText(screen->items[0], text_get(0x162A));
        } else {
            screen->items[0]->methods->setText(screen->items[0], text_get(0x1026));
        }
        screen->items[3]->methods->setState(screen->items[3], 0, 0);
        if (screen->killLimit == 0) {
            screen->items[7]->methods->setText(screen->items[7], text_get(0x168C));
        } else {
            mp_sprintf(limitText, text_get(0x168D), screen->killLimit);
            screen->items[7]->methods->setText(screen->items[7], limitText);
        }
        mp_menu_row_bars_set(screen, 0, 7, 0x332299DE, 0.502f, 0.2706f, 0.05859998f, 0.45499998f);
    }
    if (screen->minutes == 0) {
        screen->items[1]->methods->setText(screen->items[1], text_get(0x1672));
    } else {
        mp_sprintf(limitText, text_get(0x1671), screen->minutes);
        screen->items[1]->methods->setText(screen->items[1], limitText);
    }
    if (screen->nodes != 0) {
        screen->items[5]->methods->setText(screen->items[5], text_get(0x1673));
    } else {
        screen->items[5]->methods->setText(screen->items[5], text_get(0x1674));
    }
    if (screen->ruleThree != 0) {
        screen->items[3]->methods->setText(screen->items[3], text_get(0x1933));
    } else {
        screen->items[3]->methods->setText(screen->items[3], text_get(0x1934));
    }
    if (screen->ruleTwo != 0) {
        screen->items[2]->methods->setText(screen->items[2], text_get(0x192F));
    } else {
        screen->items[2]->methods->setText(screen->items[2], text_get(0x1930));
    }
    if (screen->ruleFour != 0) {
        screen->items[4]->methods->setText(screen->items[4], text_get(0x1931));
    } else {
        screen->items[4]->methods->setText(screen->items[4], text_get(0x1932));
    }
    if (screen->ruleSix != 0) {
        screen->items[6]->methods->setText(screen->items[6], text_get(0x1935));
    } else {
        screen->items[6]->methods->setText(screen->items[6], mp_match_rules_off_rule_text);
    }
    for (i = 0; i < 8; i++) {
        if (screen->weapons[i] != 0) {
            screen->items[i + 8]->methods->setColor(screen->items[i + 8], 0x706EC8FF);
        } else {
            screen->items[i + 8]->methods->setColor(screen->items[i + 8], 0x80404040);
        }
    }
}
/* localdecomp:end func_L39_0069FD88 */
