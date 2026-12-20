#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0015B0A8(void *);
extern s32 func_00159698(void *, const char *, u32);
extern s32 func_0015AD10(void *);
/* --- end of declarations from other files --- */

typedef struct XmlAllocation {
    void *ptr;
    u32 size;
} XmlAllocation;

typedef struct XmlHeap {
    XmlAllocation allocs[0x1000];
    u32 capacity;
    u32 used;
} XmlHeap;

extern const char D_001B8690[];
extern const char D_001B86C8[];
extern const char D_001B8768[];
extern const char D_001B87F8[];
extern const char D_001B8808[];
extern const char D_001B8838[];
extern s32 func_0011E718(const char *format, ...);
extern s32 func_00152150(void *out, unsigned long size);
extern s32 func_001521C0(void *slot);

/* localdecomp:start func_00159460 */
s32 func_00159460(XmlHeap *heap, void **out, u32 size)
{
    u32 i;
    s32 status;

    if (heap->capacity >= heap->used + size) {
        for (i = 0; i < 0x1000; i++) {
            if (heap->allocs[i].ptr == 0) {
                status = func_00152150(out, size);
                if (status) {
                    func_0011E718(D_001B8690, D_001B86C8, 410, D_001B8768);
                    return 2;
                }
                if (*out == 0) {
                    func_0011E718(D_001B8690, D_001B86C8, 411, D_001B87F8);
                    return 2;
                }
                heap->allocs[i].ptr = *out;
                heap->allocs[i].size = size;
                heap->used += size;
                return status;
            }
        }
    }
    return 2;
}
/* localdecomp:end func_00159460 */
/* localdecomp:start func_001595A0 */
s32 func_001595A0(XmlHeap *heap, void **ptr)
{
    u32 i;

    for (i = 0; i < 0x1000; i++) {
        if (*ptr == heap->allocs[i].ptr) {
            func_001521C0(ptr);
            heap->used -= heap->allocs[i].size;
            *ptr = 0;
            heap->allocs[i].ptr = 0;
            heap->allocs[i].size = 0;
            break;
        }
    }
    if (*ptr) {
        if (D_001B8808) {
            func_0011E718(D_001B8690, D_001B86C8, 443, D_001B8838);
        }
        func_001521C0(ptr);
    }
    return 0;
}
/* localdecomp:end func_001595A0 */
typedef struct XmlNode {
    s32 type;
    char *name;
    u32 length;
    char *attributes[64];
    char *text;
} XmlNode;

typedef struct XmlTextParser {
    u8 pad0000[0x8414];
    char text[0x800];
    u32 textLength;
} XmlTextParser;

/* The parser fields of the session, after the tree stack of TreeContext. */
typedef struct {
    u8 pad0000[0x8008];
    TreeNode *root;
    TreeNode *stack[256];
    u32 depth;
    s32 state;
    char text[0x800];
    u32 textLength;
    u8 pad8C18[8];
    s32 open;
} XmlParser_159698;

/* The name of a node as the tag parser compares it. */
typedef struct {
    s32 type;
    char *name;
    u32 length;
} XmlTag_159698;

extern const char D_001B87E0[];
extern const char D_001B8868[];
extern const char D_001B8880[];
extern const char D_001B88A0[];
extern const char D_001B88B0[];
extern const char D_001B88C8[];
extern const char D_001B88E0[];
extern const char D_001B88F0[];
extern s32 func_0015AA28(TreeContext *list, TreeNode *entry);
extern s32 func_0015AAD8(TreeContext *stack, TreeNode **out);
extern s32 func_0015AB90(void *heap, TreeNode *node, TreeNode *child);
extern s32 func_0015B378(void *session, u32 *result);
extern s32 func_0015B480(XmlTextParser *parser, XmlNode *node);
extern s32 func_0015B560(XmlTextParser *parser, XmlNode *node);
extern s32 func_0015B640(XmlTextParser *parser, XmlNode *node);
extern s32 func_00120B70(const char *, const char *, u32);

/* localdecomp:start func_00159698 */
s32 func_00159698(void *session, const char *data, u32 length) {
    XmlParser_159698 *parser = session;
    TreeNode *parent;
    TreeNode *child;
    s32 status = 0;
    u32 i = 0;
    s32 handled = 0;
    const char *c;

    while (i < length) {
        c = data + i;
        switch (*c) {
        case '<':
            if (parser->state == 0x18) {
                parser->state = 0;
                handled = 1;
            }
            break;
        case '>':
            if (parser->state == 2) {
                parser->state = 1;
            } else if (parser->state == 4) {
                parser->state = 1;
            } else if (parser->state == 5) {
                parser->state = 1;
            } else if (parser->state == 9) {
                parser->state = 0xA;
            } else if (parser->state == 0xE) {
                parser->state = 0xF;
            } else if (parser->state == 0x13) {
                parser->state = 1;
            }
            break;
        case '/':
            if (parser->state == 0) {
                parser->state = 0xB;
                handled = 1;
            } else if (parser->state == 2) {
                parser->state = 9;
                handled = 1;
            } else if (parser->state == 4) {
                parser->state = 9;
                handled = 1;
            } else if (parser->state == 5) {
                parser->state = 9;
                handled = 1;
            }
            break;
        case '?':
            if (parser->state == 0) {
                parser->state = 0xC;
                handled = 1;
            } else if (parser->state == 0xD) {
                parser->state = 0xE;
                handled = 1;
            }
            break;
        case '!':
            if (parser->state == 0) {
                parser->state = 0x10;
                handled = 1;
            }
            break;
        case '=':
            if (parser->state == 5) {
                parser->state = 6;
                handled = 1;
            }
            break;
        case '"':
            if (parser->state == 6) {
                parser->state = 7;
                handled = 1;
            } else if (parser->state == 8) {
                parser->state = 4;
                handled = 1;
            }
            break;
        case '\t':
        case '\n':
        case '\r':
        case ' ':
            if (parser->state == 2) {
                parser->state = 3;
            }
            break;
        }
        if (handled) {
            goto next;
        }
        parent = 0;
        child = 0;
        switch (parser->state) {
        case 0:
            if (parser->textLength != 0) {
                status = func_0015AAD8(session, &parent);
                if (status != 0) {
                    func_0011E718(D_001B8690, D_001B86C8, 0x25C, D_001B87E0);
                    return status;
                }
                if (parent != 0) {
                    status = func_0015B378(session, (u32 *)&child);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x260, D_001B87E0);
                        return status;
                    }
                    status = func_0015B480(session, (XmlNode *)child);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x263, D_001B87E0);
                        return status;
                    }
                    status = func_0015AB90(session, parent, child);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x266, D_001B87E0);
                        return status;
                    }
                    status = func_0015AA28(session, parent);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x269, D_001B87E0);
                        return status;
                    }
                } else {
                    parser->text[parser->textLength] = 0;
                    if (D_001B8868) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x26E, D_001B8880);
                    }
                    parser->textLength = 0;
                }
            }
            if (parser->textLength < 0x800) {
                parser->text[parser->textLength] = *c;
                parser->textLength++;
            } else if (D_001B88A0) {
                func_0011E718(D_001B8690, D_001B86C8, 0x278, D_001B88B0);
            }
            parser->state = 2;
            break;
        case 1:
        case 3:
        case 15:
        case 23:
            if (parser->textLength != 0) {
                status = func_0015AAD8(session, &parent);
                if (status != 0) {
                    func_0011E718(D_001B8690, D_001B86C8, 0x283, D_001B87E0);
                    return status;
                }
                if (parent != 0) {
                    if (func_00120B70(parser->text, ((XmlTag_159698 *)parent)->name, ((XmlTag_159698 *)parent)->length) == 0
                        && ((XmlTag_159698 *)parent)->length == parser->textLength) {
                        parser->text[((XmlTag_159698 *)parent)->length] = 0;
                        parser->textLength = 0;
                        if (parser->depth == 0) {
                            parser->state = 0x1A;
                        }
                    } else if (parser->open != 0) {
                        parser->open = 0;
                        status = func_0015B640(session, (XmlNode *)parent);
                        if (status != 0) {
                            func_0011E718(D_001B8690, D_001B86C8, 0x298, D_001B87E0);
                            return status;
                        }
                        status = func_0015AA28(session, parent);
                        if (status != 0) {
                            func_0011E718(D_001B8690, D_001B86C8, 0x29B, D_001B87E0);
                            return status;
                        }
                    } else {
                        status = func_0015B378(session, (u32 *)&child);
                        if (status != 0) {
                            func_0011E718(D_001B8690, D_001B86C8, 0x2A1, D_001B87E0);
                            return status;
                        }
                        status = func_0015B560(session, (XmlNode *)child);
                        if (status != 0) {
                            func_0011E718(D_001B8690, D_001B86C8, 0x2A4, D_001B87E0);
                            return status;
                        }
                        status = func_0015AB90(session, parent, child);
                        if (status != 0) {
                            func_0011E718(D_001B8690, D_001B86C8, 0x2A7, D_001B87E0);
                            return status;
                        }
                        status = func_0015AA28(session, parent);
                        if (status != 0) {
                            func_0011E718(D_001B8690, D_001B86C8, 0x2AA, D_001B87E0);
                            return status;
                        }
                        status = func_0015AA28(session, child);
                        if (status != 0) {
                            func_0011E718(D_001B8690, D_001B86C8, 0x2AD, D_001B87E0);
                            return status;
                        }
                    }
                } else {
                    status = func_0015B378(session, (u32 *)&child);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x2B4, D_001B87E0);
                        return status;
                    }
                    status = func_0015B560(session, (XmlNode *)child);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x2B7, D_001B87E0);
                        return status;
                    }
                    if (parser->root != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x2B9, D_001B88C8);
                    }
                    parser->root = child;
                    status = func_0015AA28(session, child);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x2BD, D_001B87E0);
                        return status;
                    }
                }
            }
            if (parser->state == 3) {
                parser->state = 4;
                parser->open = 1;
            } else if (parser->state != 0x1A) {
                parser->state = 0x18;
            }
            break;
        case 2:
            if (parser->textLength < 0x800) {
                parser->text[parser->textLength] = *c;
                parser->textLength++;
            } else if (D_001B88A0) {
                func_0011E718(D_001B8690, D_001B86C8, 0x2D1, D_001B88B0);
            }
            break;
        case 4:
        case 7:
            if (parser->textLength != 0) {
                status = func_0015AAD8(session, &parent);
                if (status != 0) {
                    func_0011E718(D_001B8690, D_001B86C8, 0x2D9, D_001B87E0);
                    return status;
                }
                status = func_0015B640(session, (XmlNode *)parent);
                if (status != 0) {
                    func_0011E718(D_001B8690, D_001B86C8, 0x2DC, D_001B87E0);
                    return status;
                }
                status = func_0015AA28(session, parent);
                if (status != 0) {
                    func_0011E718(D_001B8690, D_001B86C8, 0x2DF, D_001B87E0);
                    return status;
                }
            }
            if (parser->state == 4) {
                parser->state = 5;
            } else if (parser->state == 7) {
                parser->state = 8;
            }
        case 5:
        case 8:
            if (parser->textLength < 0x800) {
                parser->text[parser->textLength] = *c;
                parser->textLength++;
            } else if (D_001B88A0) {
                func_0011E718(D_001B8690, D_001B86C8, 0x2F2, D_001B88B0);
            }
            break;
        case 10:
            if (parser->textLength != 0) {
                status = func_0015AAD8(session, &parent);
                if (status != 0) {
                    func_0011E718(D_001B8690, D_001B86C8, 0x2F9, D_001B87E0);
                    return status;
                }
                if (parent != 0) {
                    if (parser->open == 0) {
                        status = func_0015B378(session, (u32 *)&child);
                        if (status != 0) {
                            func_0011E718(D_001B8690, D_001B86C8, 0x2FF, D_001B87E0);
                            return status;
                        }
                        status = func_0015B560(session, (XmlNode *)child);
                        if (status != 0) {
                            func_0011E718(D_001B8690, D_001B86C8, 0x302, D_001B87E0);
                            return status;
                        }
                        status = func_0015AB90(session, parent, child);
                        if (status != 0) {
                            func_0011E718(D_001B8690, D_001B86C8, 0x305, D_001B87E0);
                            return status;
                        }
                        status = func_0015AA28(session, parent);
                        if (status != 0) {
                            func_0011E718(D_001B8690, D_001B86C8, 0x308, D_001B87E0);
                            return status;
                        }
                    } else {
                        parser->open = 0;
                        if (parser->textLength != 0) {
                            status = func_0015B640(session, (XmlNode *)parent);
                            if (status != 0) {
                                func_0011E718(D_001B8690, D_001B86C8, 0x311, D_001B87E0);
                                return status;
                            }
                        }
                    }
                } else {
                    parser->text[parser->textLength] = 0;
                    if (D_001B8868) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x319, D_001B8880);
                    }
                    parser->textLength = 0;
                }
            } else {
                status = func_0015AAD8(session, &parent);
                if (status != 0) {
                    func_0011E718(D_001B8690, D_001B86C8, 0x320, D_001B87E0);
                    return status;
                }
            }
            parser->state = 0x18;
            break;
        case 11:
            if (parser->textLength != 0) {
                status = func_0015AAD8(session, &parent);
                if (status != 0) {
                    func_0011E718(D_001B8690, D_001B86C8, 0x329, D_001B87E0);
                    return status;
                }
                if (parent != 0) {
                    status = func_0015B378(session, (u32 *)&child);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x32D, D_001B87E0);
                        return status;
                    }
                    status = func_0015B480(session, (XmlNode *)child);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x330, D_001B87E0);
                        return status;
                    }
                    status = func_0015AB90(session, parent, child);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x333, D_001B87E0);
                        return status;
                    }
                    status = func_0015AA28(session, parent);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x336, D_001B87E0);
                        return status;
                    }
                } else {
                    parser->text[parser->textLength] = 0;
                    if (D_001B8868) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x33B, D_001B8880);
                    }
                    parser->textLength = 0;
                }
            }
            if (parser->textLength < 0x800) {
                parser->text[parser->textLength] = *c;
                parser->textLength++;
            } else if (D_001B88A0) {
                func_0011E718(D_001B8690, D_001B86C8, 0x345, D_001B88B0);
            }
            parser->state = 2;
            break;
        case 12:
            if (parser->textLength != 0) {
                status = func_0015AAD8(session, &parent);
                if (status != 0) {
                    func_0011E718(D_001B8690, D_001B86C8, 0x34D, D_001B87E0);
                    return status;
                }
                if (parent != 0) {
                    status = func_0015B378(session, (u32 *)&child);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x351, D_001B87E0);
                        return status;
                    }
                    status = func_0015B480(session, (XmlNode *)child);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x354, D_001B87E0);
                        return status;
                    }
                    status = func_0015AB90(session, parent, child);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x357, D_001B87E0);
                        return status;
                    }
                    status = func_0015AA28(session, parent);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x35A, D_001B87E0);
                        return status;
                    }
                } else {
                    parser->text[parser->textLength] = 0;
                    if (D_001B8868) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x35F, D_001B8880);
                    }
                    parser->textLength = 0;
                }
            }
            parser->state = 0xD;
            break;
        case 16:
            if (parser->textLength != 0) {
                status = func_0015AAD8(session, &parent);
                if (status != 0) {
                    func_0011E718(D_001B8690, D_001B86C8, 0x36F, D_001B87E0);
                    return status;
                }
                if (parent != 0) {
                    status = func_0015B378(session, (u32 *)&child);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x373, D_001B87E0);
                        return status;
                    }
                    status = func_0015B480(session, (XmlNode *)child);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x376, D_001B87E0);
                        return status;
                    }
                    status = func_0015AB90(session, parent, child);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x379, D_001B87E0);
                        return status;
                    }
                    status = func_0015AA28(session, parent);
                    if (status != 0) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x37C, D_001B87E0);
                        return status;
                    }
                } else {
                    parser->text[parser->textLength] = 0;
                    if (D_001B8868) {
                        func_0011E718(D_001B8690, D_001B86C8, 0x381, D_001B8880);
                    }
                    parser->textLength = 0;
                }
            }
            parser->state = 0x13;
            break;
        case 13:
        case 19:
            parser->text[parser->textLength] = 0;
            parser->textLength = 0;
            break;
        case 24:
            if (parser->textLength < 0x800) {
                parser->text[parser->textLength] = *c;
                parser->textLength++;
            } else if (D_001B88A0) {
                func_0011E718(D_001B8690, D_001B86C8, 0x394, D_001B88B0);
            }
            break;
        case 6:
        case 25:
        case 26:
            break;
        default:
            if (D_001B88E0) {
                func_0011E718(D_001B8690, D_001B86C8, 0x39C, D_001B88F0);
            }
            break;
        }
    next:
        i++;
        handled = 0;
    }
    return status;
}
/* localdecomp:end func_00159698 */

extern char D_001B8750[];
extern char D_001B8A60[];
extern s32 func_0011E718(const char *, ...);
extern char D_001B8A70[];

/* localdecomp:start func_0015AA28 */
s32 func_0015AA28(TreeContext *list, TreeNode *entry) {
    if (list == 0) {
        func_0011E718(D_001B8690, D_001B86C8, 939, D_001B8750);
        return 3;
    }
    if (entry == 0) {
        func_0011E718(D_001B8690, D_001B86C8, 940, D_001B8A60);
        return 3;
    }
    if (list->count < 256) {
        list->entries[list->count] = entry;
        list->count++;
        return 0;
    }
    return 5;
}
/* localdecomp:end func_0015AA28 */

/* localdecomp:start func_0015AAD8 */
s32 func_0015AAD8(TreeContext *stack, TreeNode **out) {
    if (!out) {
        func_0011E718(D_001B8690, D_001B86C8, 0x3C0, D_001B8A70);
        return 3;
    }
    *out = 0;
    if (!stack) {
        func_0011E718(D_001B8690, D_001B86C8, 0x3C2, D_001B8750);
        return 3;
    }
    if (stack->count) {
        stack->count--;
        *out = stack->entries[stack->count];
        stack->entries[stack->count] = 0;
    }
    return 0;
}
/* localdecomp:end func_0015AAD8 */

/* localdecomp:start func_0015AB90 */
extern void *func_0011D380(void *dst, const void *src, u32 size);
extern const char D_001B87E0[];
extern const char D_001B8A80[];
extern const char D_001B8A98[];

s32 func_0015AB90(void *heap, TreeNode *node, TreeNode *child) {
    TreeNode **children = 0;
    s32 status;

    if (!heap) {
        func_0011E718(D_001B8690, D_001B86C8, 0x3D6, D_001B8750);
        return 3;
    }
    if (!node) {
        func_0011E718(D_001B8690, D_001B86C8, 0x3D7, D_001B8A80);
        return 3;
    }
    if (!child) {
        func_0011E718(D_001B8690, D_001B86C8, 0x3D8, D_001B8A98);
        return 3;
    }
    status = func_00159460(heap, (void **)&children, (node->childCount + 1) * 4);
    if (status) {
        func_0011E718(D_001B8690, D_001B86C8, 0x3DD, D_001B87E0);
        return status;
    }
    func_0011D380(children, node->children, node->childCount * 4);
    children[node->childCount] = child;
    node->childCount++;
    if (func_001595A0(heap, (void **)&node->children)) {
        func_0011E718(D_001B8690, D_001B86C8, 0x3E8, D_001B87E0);
    }
    node->children = children;
    return 0;
}
/* localdecomp:end func_0015AB90 */

extern s32 func_0015AAD8(TreeContext *, TreeNode **);
extern s32 func_0015AA28(TreeContext *, TreeNode *);
extern const char D_001B87E0[];
extern const char D_001B8AB0[];
extern const char D_001B8AD0[];

/* localdecomp:start func_0015AD10 */
s32 func_0015AD10(void *context) {
    TreeContext *ctx = context;
    TreeNode *node = 0;
    TreeNode *previous = 0;
    s32 result;
    u32 index;
    u32 i;

    result = func_0015AAD8(ctx, &node);
    if (result) {
        func_0011E718(D_001B8690, D_001B86C8, 0x3FB, D_001B87E0);
        return result;
    }
    while (node) {
        result = func_0015AAD8(ctx, &node);
        if (result) {
            func_0011E718(D_001B8690, D_001B86C8, 0x3FF, D_001B87E0);
            return result;
        }
    }
    if (!ctx->root) {
        return 0;
    }
    if (ctx->onEnter)
        ctx->onEnter(ctx->root->id, ctx->root->name, ctx->userData);
    result = func_0015AA28(ctx, ctx->root);
    if (result) {
        func_0011E718(D_001B8690, D_001B86C8, 0x40B, D_001B87E0);
        return result;
    }
    do {
        result = func_0015AAD8(ctx, &node);
        if (result) {
            func_0011E718(D_001B8690, D_001B86C8, 0x40F, D_001B87E0);
            return result;
        }
        if (!node)
            break;
        index = 0;
        for (i = 0; i < node->childCount; i++) {
            if (previous == node->children[i]) {
                index = i + 1;
                break;
            }
        }
        if (index < node->childCount) {
            result = func_0015AA28(ctx, node);
            if (result) {
                func_0011E718(D_001B8690, D_001B86C8, 0x41E, D_001B87E0);
                return result;
            }
            if (node->children[index]->type == 1 && ctx->onEnter) {
                ctx->onEnter(node->children[index]->id, node->children[index]->name, ctx->userData);
            } else if (node->children[index]->type == 2 && ctx->onValue) {
                ctx->onValue(node->children[index]->id, node->children[index]->value, ctx->userData);
            }
            result = func_0015AA28(ctx, node->children[index]);
            if (result) {
                func_0011E718(D_001B8690, D_001B86C8, 0x42E, D_001B87E0);
                return result;
            }
        } else if (index == node->childCount) {
            if (node->type == 1 && ctx->onLeave)
                ctx->onLeave(node->id, ctx->userData);
            previous = node;
        } else {
            if (D_001B8AB0) {
                func_0011E718(D_001B8690, D_001B86C8, 0x43E, D_001B8AD0);
            }
            return 0;
        }
    } while (node);
    return 0;
}
/* localdecomp:end func_0015AD10 */

/* localdecomp:start func_0015B0A8 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 91 diffs: one instruction: before the search for previous among the
 * node's children retail tests `sltu $v0, $s0, $v0` (result, known 0 there, against
 * childCount) then beqz; this C tests the count with beqz alone, so everything after is one word
 * earlier (and @eeas's label padding differs).
 * Retail's instructions, with symbol names. */
#if 0 /* C version (91 diffs) */
/* Frees every node of the context's tree. */
s32 func_0015B0A8(void *context) {
    TreeContext *ctx = context;
    TreeNode *node = 0;
    TreeNode *previous = 0;
    s32 result;
    u32 index;
    u32 i;

    result = func_0015AAD8(ctx, &node);
    if (result) {
        func_0011E718(D_001B8690, D_001B86C8, 0x454, D_001B87E0);
        return result;
    }
    while (node) {
        result = func_0015AAD8(ctx, &node);
        if (result) {
            func_0011E718(D_001B8690, D_001B86C8, 0x458, D_001B87E0);
            return result;
        }
    }
    if (!ctx->root) {
        return 0;
    }
    result = func_0015AA28(ctx, ctx->root);
    if (result) {
        func_0011E718(D_001B8690, D_001B86C8, 0x45E, D_001B87E0);
        return result;
    }
    do {
        result = func_0015AAD8(ctx, &node);
        if (result) {
            func_0011E718(D_001B8690, D_001B86C8, 0x462, D_001B87E0);
            return result;
        }
        if (!node)
            break;
        index = 0;
        for (i = 0; i < node->childCount; i++) {
            if (previous == node->children[i]) {
                index = i + 1;
                break;
            }
        }
        if (index < node->childCount) {
            result = func_0015AA28(ctx, node);
            if (result) {
                func_0011E718(D_001B8690, D_001B86C8, 0x471, D_001B87E0);
                return result;
            }
            result = func_0015AA28(ctx, node->children[index]);
            if (result) {
                func_0011E718(D_001B8690, D_001B86C8, 0x473, D_001B87E0);
                return result;
            }
        } else if (index == node->childCount) {
            if (func_0015B3D0(ctx, node)) {
                func_0011E718(D_001B8690, D_001B86C8, 0x478, D_001B87E0);
            }
            previous = node;
        } else {
            if (D_001B8AB0) {
                func_0011E718(D_001B8690, D_001B86C8, 0x47D, D_001B8AD0);
            }
            return 0;
        }
    } while (node);
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_0015B0A8\n"
    ".ent func_0015B0A8\n"
    "func_0015B0A8:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x60\n"
    "	daddu $5, $sp, $0\n"
    "	sd $16, 0x10($sp)\n"
    "	sd $18, 0x20($sp)\n"
    "	daddu $18, $4, $0\n"
    "	sd $19, 0x28($sp)\n"
    "	daddu $19, $0, $0\n"
    "	sd $17, 0x18($sp)\n"
    "	sd $20, 0x30($sp)\n"
    "	sd $21, 0x38($sp)\n"
    "	sd $22, 0x40($sp)\n"
    "	sd $23, 0x48($sp)\n"
    "	sd $fp, 0x50($sp)\n"
    "	sd $31, 0x58($sp)\n"
    "	jal func_0015AAD8\n"
    "	sw $0, 0x0($sp)\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L0015B124\n"
    "	lui $4, %hi(D_001B8690)\n"
    "	lui $5, %hi(D_001B86C8)\n"
    "	lui $7, %hi(D_001B87E0)\n"
    "	addiu $4, $4, %lo(D_001B8690)\n"
    "	addiu $5, $5, %lo(D_001B86C8)\n"
    "	addiu $7, $7, %lo(D_001B87E0)\n"
    "	b .L0015B2CC\n"
    "	addiu $6, $0, 0x454\n"
    ".L0015B110:\n"
    "	jal func_0015AAD8\n"
    "	daddu $5, $sp, $0\n"
    "	daddu $16, $2, $0\n"
    "	bnez $16, .L0015B178\n"
    "	lui $4, %hi(D_001B8690)\n"
    ".L0015B124:\n"
    "	lw $2, 0x0($sp)\n"
    "	.word 0x1440FFF9\n" /* bnez $2, .L0015B110 -- raw so ee-as can't pad the short loop */
    "	daddu $4, $18, $0\n"
    "	lui $5, (0x10000 >> 16)\n"
    "	addu $5, $5, $18\n"
    "	lw $5, -0x7FF8($5)\n"
    "	beqz $5, .L0015B344\n"
    "	daddu $2, $0, $0\n"
    "	jal func_0015AA28\n"
    "	daddu $4, $18, $0\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L0015B1D8\n"
    "	lui $4, %hi(D_001B8690)\n"
    "	lui $5, %hi(D_001B86C8)\n"
    "	lui $7, %hi(D_001B87E0)\n"
    "	addiu $4, $4, %lo(D_001B8690)\n"
    "	addiu $5, $5, %lo(D_001B86C8)\n"
    "	addiu $7, $7, %lo(D_001B87E0)\n"
    "	b .L0015B2CC\n"
    "	addiu $6, $0, 0x45E\n"
    "	nop\n"
    ".L0015B178:\n"
    "	lui $5, %hi(D_001B86C8)\n"
    "	lui $7, %hi(D_001B87E0)\n"
    "	addiu $4, $4, %lo(D_001B8690)\n"
    "	addiu $5, $5, %lo(D_001B86C8)\n"
    "	addiu $7, $7, %lo(D_001B87E0)\n"
    "	b .L0015B2CC\n"
    "	addiu $6, $0, 0x458\n"
    "	nop\n"
    ".L0015B198:\n"
    "	lui $5, %hi(D_001B86C8)\n"
    "	lui $7, %hi(D_001B87E0)\n"
    "	addiu $4, $4, %lo(D_001B8690)\n"
    "	addiu $5, $5, %lo(D_001B86C8)\n"
    "	addiu $7, $7, %lo(D_001B87E0)\n"
    "	b .L0015B2CC\n"
    "	addiu $6, $0, 0x462\n"
    "	nop\n"
    ".L0015B1B8:\n"
    "	lui $5, %hi(D_001B86C8)\n"
    "	lui $7, %hi(D_001B87E0)\n"
    "	addiu $4, $4, %lo(D_001B8690)\n"
    "	addiu $5, $5, %lo(D_001B86C8)\n"
    "	addiu $7, $7, %lo(D_001B87E0)\n"
    "	b .L0015B2CC\n"
    "	addiu $6, $0, 0x471\n"
    "	nop\n"
    ".L0015B1D8:\n"
    "	lui $2, %hi(D_001B8AB0)\n"
    "	lui $20, %hi(D_001B8690)\n"
    "	addiu $23, $2, %lo(D_001B8AB0)\n"
    "	lui $21, %hi(D_001B86C8)\n"
    "	lui $22, %hi(D_001B87E0)\n"
    "	lui $fp, %hi(D_001B8AD0)\n"
    "	daddu $4, $18, $0\n"
    "	nop\n"
    ".L0015B1F8:\n"
    "	jal func_0015AAD8\n"
    "	daddu $5, $sp, $0\n"
    "	daddu $16, $2, $0\n"
    "	bnez $16, .L0015B198\n"
    "	lui $4, %hi(D_001B8690)\n"
    "	lw $3, 0x0($sp)\n"
    "	beqz $3, .L0015B340\n"
    "	daddu $5, $3, $0\n"
    "	lw $2, 0x110($3)\n"
    "	daddu $4, $0, $0\n"
    "	sltu $2, $16, $2\n"
    "	beqz $2, .L0015B270\n"
    "	daddu $17, $0, $0\n"
    "	lw $2, 0x10C($3)\n"
    "	lw $3, 0x0($2)\n"
    "	bnel $19, $3, .L0015B248\n"
    "	lw $2, 0x110($5)\n"
    "	b .L0015B270\n"
    "	addiu $17, $0, 0x1\n"
    "	nop\n"
    ".L0015B248:\n"
    "	addiu $4, $4, 0x1\n"
    "	sltu $2, $4, $2\n"
    "	beqz $2, .L0015B270\n"
    "	sll $3, $4, 2\n"
    "	lw $2, 0x10C($5)\n"
    "	addu $2, $3, $2\n"
    "	lw $3, 0x0($2)\n"
    "	.word 0x5663FFF8\n" /* bnel $19, $3, .L0015B248 -- raw so ee-as can't pad the short loop */
    "	lw $2, 0x110($5)\n"
    "	addiu $17, $4, 0x1\n"
    ".L0015B270:\n"
    "	lw $3, 0x110($5)\n"
    "	sltu $2, $17, $3\n"
    "	beqz $2, .L0015B2E0\n"
    "	nop\n"
    "	jal func_0015AA28\n"
    "	daddu $4, $18, $0\n"
    "	daddu $16, $2, $0\n"
    "	bnez $16, .L0015B1B8\n"
    "	lui $4, %hi(D_001B8690)\n"
    "	lw $5, 0x0($sp)\n"
    "	sll $3, $17, 2\n"
    "	daddu $4, $18, $0\n"
    "	lw $2, 0x10C($5)\n"
    "	addu $3, $3, $2\n"
    "	jal func_0015AA28\n"
    "	lw $5, 0x0($3)\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L0015B338\n"
    "	lw $3, 0x0($sp)\n"
    "	addiu $4, $20, %lo(D_001B8690)\n"
    "	addiu $5, $21, %lo(D_001B86C8)\n"
    "	addiu $7, $22, %lo(D_001B87E0)\n"
    "	addiu $6, $0, 0x473\n"
    ".L0015B2CC:\n"
    "	jal func_0011E718\n"
    "	nop\n"
    "	b .L0015B344\n"
    "	daddu $2, $16, $0\n"
    "	nop\n"
    ".L0015B2E0:\n"
    "	bne $17, $3, .L0015B318\n"
    "	nop\n"
    "	jal func_0015B3D0\n"
    "	daddu $4, $18, $0\n"
    "	beqz $2, .L0015B308\n"
    "	addiu $4, $20, %lo(D_001B8690)\n"
    "	addiu $5, $21, %lo(D_001B86C8)\n"
    "	addiu $6, $0, 0x478\n"
    "	jal func_0011E718\n"
    "	addiu $7, $22, %lo(D_001B87E0)\n"
    ".L0015B308:\n"
    "	lw $3, 0x0($sp)\n"
    "	b .L0015B338\n"
    "	daddu $19, $3, $0\n"
    "	nop\n"
    ".L0015B318:\n"
    "	beqz $23, .L0015B340\n"
    "	addiu $4, $20, %lo(D_001B8690)\n"
    "	addiu $5, $21, %lo(D_001B86C8)\n"
    "	addiu $7, $fp, %lo(D_001B8AD0)\n"
    "	jal func_0011E718\n"
    "	addiu $6, $0, 0x47D\n"
    "	b .L0015B344\n"
    "	daddu $2, $0, $0\n"
    ".L0015B338:\n"
    "	bnez $3, .L0015B1F8\n"
    "	daddu $4, $18, $0\n"
    ".L0015B340:\n"
    "	daddu $2, $0, $0\n"
    ".L0015B344:\n"
    "	ld $16, 0x10($sp)\n"
    "	ld $17, 0x18($sp)\n"
    "	ld $18, 0x20($sp)\n"
    "	ld $19, 0x28($sp)\n"
    "	ld $20, 0x30($sp)\n"
    "	ld $21, 0x38($sp)\n"
    "	ld $22, 0x40($sp)\n"
    "	ld $23, 0x48($sp)\n"
    "	ld $fp, 0x50($sp)\n"
    "	ld $31, 0x58($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x60\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_0015B0A8\n"
);
#endif
/* localdecomp:end func_0015B0A8 */


/* localdecomp:start func_0015B378 */
s32 func_0015B378(void *session, u32 *result) {
    if (!result) {
        func_0011E718(D_001B8690, D_001B86C8, 1167, D_001B8A70);
        return 2;
    }
    *result = 0;
    return func_00159460(session, (void **)result, 276);
}
/* localdecomp:end func_0015B378 */

extern void *func_0011D380(void *dst, const void *src, u32 size);

/* localdecomp:start func_0015B3D0 */
s32 func_0015B3D0(void *heap, XmlNode *node) {
    u32 i;

    if (node != 0) {
        if (node->name) {
            func_001595A0(heap, (void **)&node->name);
        }
        for (i = 0; i < 64; i++) {
            if (node->attributes[i]) {
                func_001595A0(heap, (void **)&node->attributes[i]);
            }
        }
        if (node->text) {
            func_001595A0(heap, (void **)&node->text);
        }
        func_001595A0(heap, (void **)&node);
    }
    return 0;
}
/* localdecomp:end func_0015B3D0 */
/* localdecomp:start func_0015B480 */
s32 func_0015B480(XmlTextParser *parser, XmlNode *node)
{
    s32 status;

    status = func_00159460((XmlHeap *)parser, (void **)&node->name, parser->textLength + 1);
    if (status) {
        func_0011E718(D_001B8690, D_001B86C8, 1218, D_001B87E0);
        return status;
    }
    node->length = parser->textLength;
    node->type = 2;
    func_0011D380(node->name, parser->text, parser->textLength);
    parser->text[0] = 0;
    parser->textLength = 0;
    return 0;
}
/* localdecomp:end func_0015B480 */
/* localdecomp:start func_0015B560 */
s32 func_0015B560(XmlTextParser *parser, XmlNode *node)
{
    s32 status;

    status = func_00159460((XmlHeap *)parser, (void **)&node->name, parser->textLength + 1);
    if (status) {
        func_0011E718(D_001B8690, D_001B86C8, 1240, D_001B87E0);
        return status;
    }
    node->length = parser->textLength;
    node->type = 1;
    func_0011D380(node->name, parser->text, parser->textLength);
    parser->text[0] = 0;
    parser->textLength = 0;
    return 0;
}
/* localdecomp:end func_0015B560 */
/* localdecomp:start func_0015B640 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 2 diffs: the bottom test of the leading whitespace loop: retail loads
 * *start again with lb and reloads it with lbu in the delay slot; here CSE shares one lbu
 * between the test and the next iteration's compare. Needs a pin on start (31 without it).
 * Retail's instructions, with symbol names. */
#if 0 /* C version (2 diffs) */
extern u32 func_00120884(const char *);
extern char *func_001206F4(char *, const char *);
s32 func_0015B640(XmlTextParser *parser, XmlNode *node)
{
    /* FAKEMATCH: register pin: start in $s0 as in retail (31 diffs without it). */
    register char *start __asm__("$16") = parser->text;
    char *end;
    u32 i;
    s32 status;

    if (!node) {
        func_0011E718(D_001B8690, D_001B86C8, 1262, D_001B8A60);
        return 3;
    }
    if (!parser) {
        func_0011E718(D_001B8690, D_001B86C8, 1263, D_001B8750);
        return 3;
    }
    parser->text[parser->textLength] = 0;
    if (*start) {
        do {
            if (*start != ' ' && *start != '\t' && *start != '\r' && *start != '\n')
                break;
            start++;
        } while (*start);
    }
    end = &parser->text[parser->textLength - 1];
    if (start < end) {
        do {
            if (*end != ' ' && *end != '\t' && *end != '\r' && *end != '\n')
                break;
            *end = 0;
            end--;
        } while (start < end);
    }
    for (i = 0; i < 64; i++) {
        if (node->attributes[i] == 0) {
            status = func_00159460((XmlHeap *)parser, &node->attributes[i], func_00120884(start) + 1);
            if (status) {
                func_0011E718(D_001B8690, D_001B86C8, 1296, D_001B87E0);
                return status;
            }
            func_001206F4(node->attributes[i], start);
            break;
        }
    }
    parser->text[0] = 0;
    parser->textLength = 0;
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_0015B640\n"
    ".ent func_0015B640\n"
    "func_0015B640:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x30\n"
    "	sd $19, 0x18($sp)\n"
    "	daddu $19, $4, $0\n"
    "	sd $16, 0x0($sp)\n"
    "	ori $16, $0, 0x8414\n"
    "	addu $16, $16, $19\n"
    "	sd $17, 0x8($sp)\n"
    "	sd $18, 0x10($sp)\n"
    "	bnez $5, .L0015B688\n"
    "	sd $31, 0x20($sp)\n"
    "	lui $4, %hi(D_001B8690)\n"
    "	lui $5, %hi(D_001B86C8)\n"
    "	lui $7, %hi(D_001B8A60)\n"
    "	addiu $4, $4, %lo(D_001B8690)\n"
    "	addiu $5, $5, %lo(D_001B86C8)\n"
    "	addiu $7, $7, %lo(D_001B8A60)\n"
    "	b .L0015B6A8\n"
    "	addiu $6, $0, 0x4EE\n"
    ".L0015B688:\n"
    "	bnez $19, .L0015B6E0\n"
    "	lui $4, %hi(D_001B8690)\n"
    "	lui $5, %hi(D_001B86C8)\n"
    "	lui $7, %hi(D_001B8750)\n"
    "	addiu $4, $4, %lo(D_001B8690)\n"
    "	addiu $5, $5, %lo(D_001B86C8)\n"
    "	addiu $7, $7, %lo(D_001B8750)\n"
    "	addiu $6, $0, 0x4EF\n"
    ".L0015B6A8:\n"
    "	jal func_0011E718\n"
    "	nop\n"
    "	b .L0015B844\n"
    "	addiu $2, $0, 0x3\n"
    ".L0015B6B8:\n"
    "	lui $5, %hi(D_001B86C8)\n"
    "	lui $7, %hi(D_001B87E0)\n"
    "	addiu $4, $4, %lo(D_001B8690)\n"
    "	addiu $5, $5, %lo(D_001B86C8)\n"
    "	addiu $7, $7, %lo(D_001B87E0)\n"
    "	jal func_0011E718\n"
    "	addiu $6, $0, 0x510\n"
    "	b .L0015B844\n"
    "	daddu $2, $18, $0\n"
    "	nop\n"
    ".L0015B6E0:\n"
    "	lui $2, (0x10000 >> 16)\n"
    "	addu $2, $2, $19\n"
    "	lw $2, -0x73EC($2)\n"
    "	addu $2, $2, $19\n"
    "	lui $at, (0x10000 >> 16)\n"
    "	addu $at, $at, $2\n"
    "	sb $0, -0x7BEC($at)\n"
    "	lb $3, 0x0($16)\n"
    "	beqz $3, .L0015B750\n"
    "	lbu $4, 0x0($16)\n"
    "	addiu $8, $0, 0x20\n"
    "	addiu $7, $0, 0x9\n"
    "	addiu $6, $0, 0xD\n"
    "	addiu $3, $0, 0xA\n"
    ".L0015B718:\n"
    "	sll $2, $4, 24\n"
    "	sra $2, $2, 24\n"
    "	beql $2, $8, .L0015B744\n"
    "	addiu $16, $16, 0x1\n"
    "	beql $2, $7, .L0015B744\n"
    "	addiu $16, $16, 0x1\n"
    "	beql $2, $6, .L0015B744\n"
    "	addiu $16, $16, 0x1\n"
    "	bne $2, $3, .L0015B750\n"
    "	nop\n"
    "	addiu $16, $16, 0x1\n"
    ".L0015B744:\n"
    "	lb $2, 0x0($16)\n"
    "	.word 0x1440FFF3\n" /* bnez $2, .L0015B718 -- raw so ee-as can't pad the short loop */
    "	lbu $4, 0x0($16)\n"
    ".L0015B750:\n"
    "	lui $2, (0x10000 >> 16)\n"
    "	addu $2, $2, $19\n"
    "	lw $2, -0x73EC($2)\n"
    "	addu $2, $19, $2\n"
    "	ori $4, $0, 0x8413\n"
    "	addu $4, $4, $2\n"
    "	sltu $3, $16, $4\n"
    "	beqz $3, .L0015B7C8\n"
    "	addiu $18, $5, 0xC\n"
    "	addiu $8, $0, 0x20\n"
    "	addiu $7, $0, 0x9\n"
    "	addiu $6, $0, 0xD\n"
    "	addiu $3, $0, 0xA\n"
    "	lb $2, 0x0($4)\n"
    ".L0015B788:\n"
    "	beql $2, $8, .L0015B7AC\n"
    "	sb $0, 0x0($4)\n"
    "	beql $2, $7, .L0015B7AC\n"
    "	sb $0, 0x0($4)\n"
    "	beql $2, $6, .L0015B7AC\n"
    "	sb $0, 0x0($4)\n"
    "	bne $2, $3, .L0015B7C8\n"
    "	addiu $18, $5, 0xC\n"
    "	sb $0, 0x0($4)\n"
    ".L0015B7AC:\n"
    "	addiu $4, $4, -0x1\n"
    "	sltu $2, $16, $4\n"
    "	nop\n"
    "	nop\n"
    "	.word 0x5440FFF2\n" /* bnel $2, $0, .L0015B788 -- raw so ee-as can't pad the short loop */
    "	lb $2, 0x0($4)\n"
    "	addiu $18, $5, 0xC\n"
    ".L0015B7C8:\n"
    "	daddu $3, $0, $0\n"
    "	daddu $17, $18, $0\n"
    ".L0015B7D0:\n"
    "	lw $2, 0x0($17)\n"
    "	bnel $2, $0, .L0015B818\n"
    "	addiu $3, $3, 0x1\n"
    "	jal func_00120884\n"
    "	daddu $4, $16, $0\n"
    "	daddu $4, $19, $0\n"
    "	daddu $5, $18, $0\n"
    "	jal func_00159460\n"
    "	addiu $6, $2, 0x1\n"
    "	daddu $18, $2, $0\n"
    "	bnez $18, .L0015B6B8\n"
    "	lui $4, %hi(D_001B8690)\n"
    "	lw $4, 0x0($17)\n"
    "	jal func_001206F4\n"
    "	daddu $5, $16, $0\n"
    "	b .L0015B828\n"
    "	nop\n"
    "	nop\n"
    ".L0015B818:\n"
    "	addiu $18, $18, 0x4\n"
    "	sltiu $2, $3, 0x40\n"
    "	bnez $2, .L0015B7D0\n"
    "	addiu $17, $17, 0x4\n"
    ".L0015B828:\n"
    "	lui $at, (0x10000 >> 16)\n"
    "	addu $at, $at, $19\n"
    "	sw $0, -0x73EC($at)\n"
    "	daddu $2, $0, $0\n"
    "	lui $at, (0x10000 >> 16)\n"
    "	addu $at, $at, $19\n"
    "	sb $0, -0x7BEC($at)\n"
    ".L0015B844:\n"
    "	ld $16, 0x0($sp)\n"
    "	ld $17, 0x8($sp)\n"
    "	ld $18, 0x10($sp)\n"
    "	ld $19, 0x18($sp)\n"
    "	ld $31, 0x20($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x30\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_0015B640\n"
);
#endif
/* localdecomp:end func_0015B640 */
