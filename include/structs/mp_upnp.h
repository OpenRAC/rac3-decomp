#ifndef MP_UPNP_H
#define MP_UPNP_H

#include "structs/mp_dme_item.h"

/* PAL mp_core. Both operations use the transfer at offset 0x38. */
extern s32 func_00156F98(DmeRequest *);
extern s32 func_00156FD0(DmeRequest *);

/* XML element stack. The lookup at 001573C8 only reads the supplied bytes. */
extern s32 func_001572B0(char *, u32 *, const char *);
extern char *func_001573C8(char *, u32) __attribute__((pure));

/* Parser construction and teardown. The third argument is a byte budget. */
extern s32 func_00158C28(XmlParser **, s32, u32);
extern s32 func_00158ED0(XmlParser *);
extern s32 func_00158FC0(XmlSession **, s32, u32);

/* The setters in 159298.c store a context or function address as an EE word. */
extern s32 func_00159298(XmlSession *, s32);
extern s32 func_001592F0(XmlSession *, s32);
extern s32 func_00159348(XmlSession *, s32);
extern s32 func_001593A0(XmlSession *, s32, void (*)(const char *, u32, XmlParser *));

#endif
