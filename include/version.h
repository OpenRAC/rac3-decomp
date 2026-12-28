#ifndef VERSION_H
#define VERSION_H

/*
 * What the Japanese and Korean versions change in shared C (docs/build/asian-versions.md).
 * tools/asian.py compiles a function for them with VERSION_JP or VERSION_KR set; PAL and NTSC-U
 * have neither, and every macro here then gives their value.
 */

#if defined(VERSION_JP) || defined(VERSION_KR)
#define VERSION_ASIA 1
#endif

/* The disc's table of contents has 0x10 more bytes somewhere before 0x121C. */
#ifdef VERSION_ASIA
#define DISC_TOC_SHIFT 0x10
#else
#define DISC_TOC_SHIFT 0
#endif

/* The button that confirms in menus: cross, or circle and cross. */
#ifdef VERSION_ASIA
#define PAD_CONFIRM 0x60
#else
#define PAD_CONFIRM 0x40
#endif

/* The one language of the disc, in tables that hold a row for each. */
#ifdef VERSION_ASIA
#define ASIA_LANGUAGE BY_VERSION(0, 6, 7)
#endif

/* The records of help_slots. */
#ifdef VERSION_ASIA
#define HELP_SLOT_COUNT 0x166
#else
#define HELP_SLOT_COUNT 0x164
#endif

/* The rows of the vendor's skin table. */
#ifdef VERSION_ASIA
#define SKIN_COUNT 14
#else
#define SKIN_COUNT 10
#endif

/* The match loading screen has more bytes before its rows at 0x6A4. */
#ifdef VERSION_ASIA
#define MP_LOADING_SHIFT 0x564
#define MP_LOADING_LABEL_SIZE 0x40
#else
#define MP_LOADING_SHIFT 0
#define MP_LOADING_LABEL_SIZE 0x20
#endif

/* The size of a GUI context (`gui_static_contexts`). */
#ifdef VERSION_ASIA
#define GUI_CONTEXT_SIZE 0x41E0
#else
#define GUI_CONTEXT_SIZE 0x41DC
#endif

/* A value that both Asian versions change (a text id, a size, a constant), and a part that only they
   have. */
#ifdef VERSION_ASIA
#define ASIA_OR(asia, other) (asia)
#define ASIA_ONLY(text) text
#else
#define ASIA_OR(asia, other) (other)
#define ASIA_ONLY(text)
#endif

/* A value that is another one on each Asian version. */
#if defined(VERSION_JP)
#define BY_VERSION(other, jp, kr) (jp)
#elif defined(VERSION_KR)
#define BY_VERSION(other, jp, kr) (kr)
#else
#define BY_VERSION(other, jp, kr) (other)
#endif

/* The text id of the left footer on most multiplayer pages. */
#define MP_FOOTER_TEXT BY_VERSION(0x124, 0x124, 0x1FE9)

/* A part that only Korea has: its online menus take circle as well as cross. */
#ifdef VERSION_KR
#define KOREA_ONLY(text) text
#else
#define KOREA_ONLY(text)
#endif

/* Of a variable that only Korea's code reaches through $gp: the size in its .extern line, or the
   count of its array. */
#ifdef VERSION_KR
#define GP_IN_KOREA "4"
#define GP_COUNT_IN_KOREA 1
#else
#define GP_IN_KOREA "16"
#define GP_COUNT_IN_KOREA 16
#endif

/* An address that C reads as a number, by its address on PAL and NTSC-U: of the engine core's data,
   and of the data every program replaces (from 0x1D5000). */
#define CORE_ADDRESS(address) ((address) + BY_VERSION(0, 0x92C0, 0x468C0))
#define LEVEL_ADDRESS(address) ((address) + BY_VERSION(0, 0x9300, 0x46900))

/* The Asian versions' draw callbacks first check that the moby still lives and has its pvars. */
#ifdef VERSION_ASIA
#define RETURN_IF_REMOVED(moby) \
    if ((moby) == 0 || (moby)->state >= 0xFD || (moby)->pvar == 0) return
#else
#define RETURN_IF_REMOVED(moby)
#endif

#endif
