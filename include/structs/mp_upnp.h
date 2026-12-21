#ifndef MP_UPNP_H
#define MP_UPNP_H

#include "structs/mp_dme_item.h"

/* PAL mp_core. Both operations use the transfer at offset 0x38. */
extern s32 net_ensure_transfer(DmeRequest *);
extern s32 net_release_transfer(DmeRequest *);

/* XML element stack. The lookup at 001573C8 only reads the supplied bytes. */
extern s32 upnp_push_tag(char *, u32 *, const char *);
extern char *upnp_top_tag(char *, u32) __attribute__((pure));

/* Parser construction and teardown. The third argument is a byte budget. */
extern s32 upnp_parser_create(XmlParser **, s32, u32);
extern s32 upnp_parser_destroy(XmlParser *);
extern s32 xml_create_session(XmlSession **, s32, u32);

/* The setters in 159298.c store a context or function address as an EE word. */
extern s32 xml_set_user(XmlSession *, s32);
extern s32 xml_set_element_enter(XmlSession *, s32);
extern s32 xml_set_element_leave(XmlSession *, s32);
extern s32 xml_set_text_callbacks(XmlSession *, s32, void (*)(const char *, u32, XmlParser *));

#endif
