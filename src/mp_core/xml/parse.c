#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 xml_destroy_tree(void *);
extern s32 xml_parse_chunk(void *, const char *, u32);
extern s32 xml_visit_tree(void *);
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

extern const char xml_diagnostic_format[];
extern const char xml_diagnostic_source[];
extern const char xml_allocation_error[];
extern const char xml_missing_block_message[];
extern const char xml_untracked_free_guard[];
extern const char xml_unknown_block_message[];
extern s32 func_0011E718(const char *format, ...);
extern s32 dme_heap_calloc(void *out, unsigned long size);
extern s32 dme_heap_free(void *slot);

/* localdecomp:start xml_heap_alloc */
/* xml_heap_alloc: Reserve size cleared bytes in out against heap capacity and track the block
 * in one of 4096 slots. Return zero or 2 on failure. */
s32 xml_heap_alloc(XmlHeap *heap, void **out, u32 size)
{
    u32 i;
    s32 status;

    if (heap->capacity >= heap->used + size) {
        for (i = 0; i < 0x1000; i++) {
            if (heap->allocs[i].ptr == 0) {
                status = dme_heap_calloc(out, size);
                if (status) {
                    func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 410, xml_allocation_error);
                    return 2;
                }
                if (*out == 0) {
                    func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 411, xml_missing_block_message);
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
/* localdecomp:end xml_heap_alloc */
/* localdecomp:start xml_heap_free */
/* xml_heap_free: Release the block in ptr and subtract its tracked size from heap usage.
 * Untracked blocks still go to the allocator. Return zero. */
s32 xml_heap_free(XmlHeap *heap, void **ptr)
{
    u32 i;

    for (i = 0; i < 0x1000; i++) {
        if (*ptr == heap->allocs[i].ptr) {
            dme_heap_free(ptr);
            heap->used -= heap->allocs[i].size;
            *ptr = 0;
            heap->allocs[i].ptr = 0;
            heap->allocs[i].size = 0;
            break;
        }
    }
    if (*ptr) {
        if (xml_untracked_free_guard) {
            func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 443, xml_unknown_block_message);
        }
        dme_heap_free(ptr);
    }
    return 0;
}
/* localdecomp:end xml_heap_free */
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
} XmlTagParser;

/* The name of a node as the tag parser compares it. */
typedef struct {
    s32 type;
    char *name;
    u32 length;
} XmlTagName;

extern const char xml_operation_error[];
extern const char xml_discard_text_guard[];
extern const char xml_discard_text_message[];
extern const char xml_token_overflow_guard[];
extern const char xml_token_overflow_message[];
extern const char xml_multiple_roots_message[];
extern const char xml_invalid_state_guard[];
extern const char xml_invalid_state_message[];
extern s32 xml_push_node(TreeContext *list, TreeNode *entry);
extern s32 xml_pop_node(TreeContext *stack, TreeNode **out);
extern s32 xml_add_child(void *heap, TreeNode *node, TreeNode *child);
extern s32 xml_alloc_node(void *session, u32 *result);
extern s32 xml_finish_text(XmlTextParser *parser, XmlNode *node);
extern s32 xml_finish_element(XmlTextParser *parser, XmlNode *node);
extern s32 xml_finish_attribute(XmlTextParser *parser, XmlNode *node);
extern s32 func_00120B70(const char *, const char *, u32);

/* localdecomp:start xml_parse_chunk */
/* xml_parse_chunk: Consume length bytes of data, preserving partial tokens and open tags on
 * session. Build element and text nodes. Return zero or a parsing, allocation or stack error. */
s32 xml_parse_chunk(void *session, const char *data, u32 length) {
    XmlTagParser *parser = session;
    TreeNode *parent;
    TreeNode *child;
    s32 status = 0;
    u32 i = 0;
    s32 handled = 0;
    const char *cursor;

    while (i < length) {
        cursor = data + i;
        switch (*cursor) {
        /* State 24 collects text between tags. A less-than sign starts markup. */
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
                status = xml_pop_node(session, &parent);
                if (status != 0) {
                    func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x25C, xml_operation_error);
                    return status;
                }
                if (parent != 0) {
                    status = xml_alloc_node(session, (u32 *)&child);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x260, xml_operation_error);
                        return status;
                    }
                    status = xml_finish_text(session, (XmlNode *)child);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x263, xml_operation_error);
                        return status;
                    }
                    status = xml_add_child(session, parent, child);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x266, xml_operation_error);
                        return status;
                    }
                    status = xml_push_node(session, parent);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x269, xml_operation_error);
                        return status;
                    }
                } else {
                    parser->text[parser->textLength] = 0;
                    if (xml_discard_text_guard) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x26E, xml_discard_text_message);
                    }
                    parser->textLength = 0;
                }
            }
            if (parser->textLength < 0x800) {
                parser->text[parser->textLength] = *cursor;
                parser->textLength++;
            } else if (xml_token_overflow_guard) {
                func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x278, xml_token_overflow_message);
            }
            parser->state = 2;
            break;
        case 1:
        case 3:
        case 15:
        case 23:
            if (parser->textLength != 0) {
                status = xml_pop_node(session, &parent);
                if (status != 0) {
                    func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x283, xml_operation_error);
                    return status;
                }
                if (parent != 0) {
                    if (func_00120B70(parser->text, ((XmlTagName *)parent)->name, ((XmlTagName *)parent)->length) == 0
                        && ((XmlTagName *)parent)->length == parser->textLength) {
                        parser->text[((XmlTagName *)parent)->length] = 0;
                        parser->textLength = 0;
                        if (parser->depth == 0) {
                            parser->state = 0x1A;
                        }
                    } else if (parser->open != 0) {
                        parser->open = 0;
                        status = xml_finish_attribute(session, (XmlNode *)parent);
                        if (status != 0) {
                            func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x298, xml_operation_error);
                            return status;
                        }
                        status = xml_push_node(session, parent);
                        if (status != 0) {
                            func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x29B, xml_operation_error);
                            return status;
                        }
                    } else {
                        status = xml_alloc_node(session, (u32 *)&child);
                        if (status != 0) {
                            func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x2A1, xml_operation_error);
                            return status;
                        }
                        status = xml_finish_element(session, (XmlNode *)child);
                        if (status != 0) {
                            func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x2A4, xml_operation_error);
                            return status;
                        }
                        status = xml_add_child(session, parent, child);
                        if (status != 0) {
                            func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x2A7, xml_operation_error);
                            return status;
                        }
                        status = xml_push_node(session, parent);
                        if (status != 0) {
                            func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x2AA, xml_operation_error);
                            return status;
                        }
                        status = xml_push_node(session, child);
                        if (status != 0) {
                            func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x2AD, xml_operation_error);
                            return status;
                        }
                    }
                } else {
                    status = xml_alloc_node(session, (u32 *)&child);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x2B4, xml_operation_error);
                        return status;
                    }
                    status = xml_finish_element(session, (XmlNode *)child);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x2B7, xml_operation_error);
                        return status;
                    }
                    if (parser->root != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x2B9, xml_multiple_roots_message);
                    }
                    parser->root = child;
                    status = xml_push_node(session, child);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x2BD, xml_operation_error);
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
                parser->text[parser->textLength] = *cursor;
                parser->textLength++;
            } else if (xml_token_overflow_guard) {
                func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x2D1, xml_token_overflow_message);
            }
            break;
        case 4:
        case 7:
            if (parser->textLength != 0) {
                status = xml_pop_node(session, &parent);
                if (status != 0) {
                    func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x2D9, xml_operation_error);
                    return status;
                }
                status = xml_finish_attribute(session, (XmlNode *)parent);
                if (status != 0) {
                    func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x2DC, xml_operation_error);
                    return status;
                }
                status = xml_push_node(session, parent);
                if (status != 0) {
                    func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x2DF, xml_operation_error);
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
                parser->text[parser->textLength] = *cursor;
                parser->textLength++;
            } else if (xml_token_overflow_guard) {
                func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x2F2, xml_token_overflow_message);
            }
            break;
        /* A slash before the closing bracket ends an empty element. */
        case 10:
            if (parser->textLength != 0) {
                status = xml_pop_node(session, &parent);
                if (status != 0) {
                    func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x2F9, xml_operation_error);
                    return status;
                }
                if (parent != 0) {
                    if (parser->open == 0) {
                        status = xml_alloc_node(session, (u32 *)&child);
                        if (status != 0) {
                            func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x2FF, xml_operation_error);
                            return status;
                        }
                        status = xml_finish_element(session, (XmlNode *)child);
                        if (status != 0) {
                            func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x302, xml_operation_error);
                            return status;
                        }
                        status = xml_add_child(session, parent, child);
                        if (status != 0) {
                            func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x305, xml_operation_error);
                            return status;
                        }
                        status = xml_push_node(session, parent);
                        if (status != 0) {
                            func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x308, xml_operation_error);
                            return status;
                        }
                    } else {
                        parser->open = 0;
                        if (parser->textLength != 0) {
                            status = xml_finish_attribute(session, (XmlNode *)parent);
                            if (status != 0) {
                                func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x311, xml_operation_error);
                                return status;
                            }
                        }
                    }
                } else {
                    parser->text[parser->textLength] = 0;
                    if (xml_discard_text_guard) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x319, xml_discard_text_message);
                    }
                    parser->textLength = 0;
                }
            } else {
                status = xml_pop_node(session, &parent);
                if (status != 0) {
                    func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x320, xml_operation_error);
                    return status;
                }
            }
            parser->state = 0x18;
            break;
        /* A slash after the opening bracket starts an end tag. */
        case 11:
            if (parser->textLength != 0) {
                status = xml_pop_node(session, &parent);
                if (status != 0) {
                    func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x329, xml_operation_error);
                    return status;
                }
                if (parent != 0) {
                    status = xml_alloc_node(session, (u32 *)&child);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x32D, xml_operation_error);
                        return status;
                    }
                    status = xml_finish_text(session, (XmlNode *)child);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x330, xml_operation_error);
                        return status;
                    }
                    status = xml_add_child(session, parent, child);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x333, xml_operation_error);
                        return status;
                    }
                    status = xml_push_node(session, parent);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x336, xml_operation_error);
                        return status;
                    }
                } else {
                    parser->text[parser->textLength] = 0;
                    if (xml_discard_text_guard) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x33B, xml_discard_text_message);
                    }
                    parser->textLength = 0;
                }
            }
            if (parser->textLength < 0x800) {
                parser->text[parser->textLength] = *cursor;
                parser->textLength++;
            } else if (xml_token_overflow_guard) {
                func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x345, xml_token_overflow_message);
            }
            parser->state = 2;
            break;
        case 12:
            if (parser->textLength != 0) {
                status = xml_pop_node(session, &parent);
                if (status != 0) {
                    func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x34D, xml_operation_error);
                    return status;
                }
                if (parent != 0) {
                    status = xml_alloc_node(session, (u32 *)&child);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x351, xml_operation_error);
                        return status;
                    }
                    status = xml_finish_text(session, (XmlNode *)child);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x354, xml_operation_error);
                        return status;
                    }
                    status = xml_add_child(session, parent, child);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x357, xml_operation_error);
                        return status;
                    }
                    status = xml_push_node(session, parent);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x35A, xml_operation_error);
                        return status;
                    }
                } else {
                    parser->text[parser->textLength] = 0;
                    if (xml_discard_text_guard) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x35F, xml_discard_text_message);
                    }
                    parser->textLength = 0;
                }
            }
            parser->state = 0xD;
            break;
        case 16:
            if (parser->textLength != 0) {
                status = xml_pop_node(session, &parent);
                if (status != 0) {
                    func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x36F, xml_operation_error);
                    return status;
                }
                if (parent != 0) {
                    status = xml_alloc_node(session, (u32 *)&child);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x373, xml_operation_error);
                        return status;
                    }
                    status = xml_finish_text(session, (XmlNode *)child);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x376, xml_operation_error);
                        return status;
                    }
                    status = xml_add_child(session, parent, child);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x379, xml_operation_error);
                        return status;
                    }
                    status = xml_push_node(session, parent);
                    if (status != 0) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x37C, xml_operation_error);
                        return status;
                    }
                } else {
                    parser->text[parser->textLength] = 0;
                    if (xml_discard_text_guard) {
                        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x381, xml_discard_text_message);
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
                parser->text[parser->textLength] = *cursor;
                parser->textLength++;
            } else if (xml_token_overflow_guard) {
                func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x394, xml_token_overflow_message);
            }
            break;
        case 6:
        case 25:
        /* State 26 signals that the root element has closed. */
        case 26:
            break;
        default:
            if (xml_invalid_state_guard) {
                func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x39C, xml_invalid_state_message);
            }
            break;
        }
    next:
        i++;
        handled = 0;
    }
    return status;
}
/* localdecomp:end xml_parse_chunk */

extern char xml_missing_context_message[];
extern char xml_missing_node_message[];
extern s32 func_0011E718(const char *, ...);
extern char xml_missing_result_message[];

/* localdecomp:start xml_push_node */
/* xml_push_node: Push entry onto the 256-node stack. Return zero, 3 for null or 5 for overflow. */
s32 xml_push_node(TreeContext *stack, TreeNode *entry) {
    if (stack == 0) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 939, xml_missing_context_message);
        return 3;
    }
    if (entry == 0) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 940, xml_missing_node_message);
        return 3;
    }
    if (stack->count < 256) {
        stack->entries[stack->count] = entry;
        stack->count++;
        return 0;
    }
    return 5;
}
/* localdecomp:end xml_push_node */

/* localdecomp:start xml_pop_node */
/* xml_pop_node: Remove the top node of stack into out, or set out to null when empty. Return
 * zero or 3 for invalid input. */
s32 xml_pop_node(TreeContext *stack, TreeNode **out) {
    if (!out) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x3C0, xml_missing_result_message);
        return 3;
    }
    *out = 0;
    if (!stack) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x3C2, xml_missing_context_message);
        return 3;
    }
    if (stack->count) {
        stack->count--;
        *out = stack->entries[stack->count];
        stack->entries[stack->count] = 0;
    }
    return 0;
}
/* localdecomp:end xml_pop_node */

/* localdecomp:start xml_add_child */
extern void *func_0011D380(void *dst, const void *src, u32 size);
extern const char xml_operation_error[];
extern const char xml_missing_parent_message[];
extern const char xml_missing_child_message[];

/* xml_add_child: Grow the child array of node using heap and append child. Return zero or an
 * argument or allocation error. */
s32 xml_add_child(void *heap, TreeNode *node, TreeNode *child) {
    TreeNode **children = 0;
    s32 status;

    if (!heap) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x3D6, xml_missing_context_message);
        return 3;
    }
    if (!node) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x3D7, xml_missing_parent_message);
        return 3;
    }
    if (!child) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x3D8, xml_missing_child_message);
        return 3;
    }
    status = xml_heap_alloc(heap, (void **)&children, (node->childCount + 1) * 4);
    if (status) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x3DD, xml_operation_error);
        return status;
    }
    func_0011D380(children, node->children, node->childCount * 4);
    children[node->childCount] = child;
    node->childCount++;
    if (xml_heap_free(heap, (void **)&node->children)) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x3E8, xml_operation_error);
    }
    node->children = children;
    return 0;
}
/* localdecomp:end xml_add_child */

extern s32 xml_pop_node(TreeContext *, TreeNode **);
extern s32 xml_push_node(TreeContext *, TreeNode *);
extern const char xml_operation_error[];
extern const char xml_child_index_guard[];
extern const char xml_traversal_error[];

/* localdecomp:start xml_visit_tree */
/* xml_visit_tree: Walk the context tree in depth-first order, issuing enter, text and leave
 * callbacks. Return zero or a stack error. */
s32 xml_visit_tree(void *context) {
    TreeContext *ctx = context;
    TreeNode *node = 0;
    TreeNode *previous = 0;
    s32 result;
    u32 index;
    u32 i;

    result = xml_pop_node(ctx, &node);
    if (result) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x3FB, xml_operation_error);
        return result;
    }
    while (node) {
        result = xml_pop_node(ctx, &node);
        if (result) {
            func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x3FF, xml_operation_error);
            return result;
        }
    }
    if (!ctx->root) {
        return 0;
    }
    if (ctx->onEnter)
        ctx->onEnter(ctx->root->id, ctx->root->name, ctx->userData);
    result = xml_push_node(ctx, ctx->root);
    if (result) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x40B, xml_operation_error);
        return result;
    }
    do {
        result = xml_pop_node(ctx, &node);
        if (result) {
            func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x40F, xml_operation_error);
            return result;
        }
        if (!node)
            break;
        index = 0;
        for (i = 0; i < node->childCount; i++) {
            /* Resume with the sibling following the subtree just visited. */
            if (previous == node->children[i]) {
                index = i + 1;
                break;
            }
        }
        if (index < node->childCount) {
            result = xml_push_node(ctx, node);
            if (result) {
                func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x41E, xml_operation_error);
                return result;
            }
            if (node->children[index]->type == 1 && ctx->onEnter) {
                ctx->onEnter(node->children[index]->id, node->children[index]->name, ctx->userData);
            } else if (node->children[index]->type == 2 && ctx->onValue) {
                ctx->onValue(node->children[index]->id, node->children[index]->value, ctx->userData);
            }
            result = xml_push_node(ctx, node->children[index]);
            if (result) {
                func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x42E, xml_operation_error);
                return result;
            }
        } else if (index == node->childCount) {
            if (node->type == 1 && ctx->onLeave)
                ctx->onLeave(node->id, ctx->userData);
            previous = node;
        } else {
            if (xml_child_index_guard) {
                func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x43E, xml_traversal_error);
            }
            return 0;
        }
    } while (node);
    return 0;
}
/* localdecomp:end xml_visit_tree */

/* localdecomp:start xml_destroy_tree */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 91 diffs: one instruction: before the search for previous among the
 * node's children retail tests `sltu $v0, $s0, $v0` (result, known 0 there, against
 * childCount) then beqz; this C tests the count with beqz alone, so everything after is one word
 * earlier (and @eeas's label padding differs).
 * Retail's instructions, with symbol names. */
#if 0 /* C version (91 diffs) */
/* xml_destroy_tree: Traverse the context tree using the session stack and free children before
 * parents. Return zero or a stack error. */
s32 xml_destroy_tree(void *context) {
    TreeContext *ctx = context;
    TreeNode *node = 0;
    TreeNode *previous = 0;
    s32 result;
    u32 index;
    u32 i;

    result = xml_pop_node(ctx, &node);
    if (result) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x454, xml_operation_error);
        return result;
    }
    while (node) {
        result = xml_pop_node(ctx, &node);
        if (result) {
            func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x458, xml_operation_error);
            return result;
        }
    }
    if (!ctx->root) {
        return 0;
    }
    result = xml_push_node(ctx, ctx->root);
    if (result) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x45E, xml_operation_error);
        return result;
    }
    do {
        result = xml_pop_node(ctx, &node);
        if (result) {
            func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x462, xml_operation_error);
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
            result = xml_push_node(ctx, node);
            if (result) {
                func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x471, xml_operation_error);
                return result;
            }
            result = xml_push_node(ctx, node->children[index]);
            if (result) {
                func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x473, xml_operation_error);
                return result;
            }
        } else if (index == node->childCount) {
            if (xml_free_node(ctx, node)) {
                func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x478, xml_operation_error);
            }
            previous = node;
        } else {
            if (xml_child_index_guard) {
                func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 0x47D, xml_traversal_error);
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
    ".globl xml_destroy_tree\n"
    ".ent xml_destroy_tree\n"
    "xml_destroy_tree:\n"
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
    "	jal xml_pop_node\n"
    "	sw $0, 0x0($sp)\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L0015B124\n"
    "	lui $4, %hi(xml_diagnostic_format)\n"
    "	lui $5, %hi(xml_diagnostic_source)\n"
    "	lui $7, %hi(xml_operation_error)\n"
    "	addiu $4, $4, %lo(xml_diagnostic_format)\n"
    "	addiu $5, $5, %lo(xml_diagnostic_source)\n"
    "	addiu $7, $7, %lo(xml_operation_error)\n"
    "	b .L0015B2CC\n"
    "	addiu $6, $0, 0x454\n"
    ".L0015B110:\n"
    "	jal xml_pop_node\n"
    "	daddu $5, $sp, $0\n"
    "	daddu $16, $2, $0\n"
    "	bnez $16, .L0015B178\n"
    "	lui $4, %hi(xml_diagnostic_format)\n"
    ".L0015B124:\n"
    "	lw $2, 0x0($sp)\n"
    "	.word 0x1440FFF9\n" /* bnez $2, .L0015B110 -- raw so ee-as can't pad the short loop */
    "	daddu $4, $18, $0\n"
    "	lui $5, (0x10000 >> 16)\n"
    "	addu $5, $5, $18\n"
    "	lw $5, -0x7FF8($5)\n"
    "	beqz $5, .L0015B344\n"
    "	daddu $2, $0, $0\n"
    "	jal xml_push_node\n"
    "	daddu $4, $18, $0\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L0015B1D8\n"
    "	lui $4, %hi(xml_diagnostic_format)\n"
    "	lui $5, %hi(xml_diagnostic_source)\n"
    "	lui $7, %hi(xml_operation_error)\n"
    "	addiu $4, $4, %lo(xml_diagnostic_format)\n"
    "	addiu $5, $5, %lo(xml_diagnostic_source)\n"
    "	addiu $7, $7, %lo(xml_operation_error)\n"
    "	b .L0015B2CC\n"
    "	addiu $6, $0, 0x45E\n"
    "	nop\n"
    ".L0015B178:\n"
    "	lui $5, %hi(xml_diagnostic_source)\n"
    "	lui $7, %hi(xml_operation_error)\n"
    "	addiu $4, $4, %lo(xml_diagnostic_format)\n"
    "	addiu $5, $5, %lo(xml_diagnostic_source)\n"
    "	addiu $7, $7, %lo(xml_operation_error)\n"
    "	b .L0015B2CC\n"
    "	addiu $6, $0, 0x458\n"
    "	nop\n"
    ".L0015B198:\n"
    "	lui $5, %hi(xml_diagnostic_source)\n"
    "	lui $7, %hi(xml_operation_error)\n"
    "	addiu $4, $4, %lo(xml_diagnostic_format)\n"
    "	addiu $5, $5, %lo(xml_diagnostic_source)\n"
    "	addiu $7, $7, %lo(xml_operation_error)\n"
    "	b .L0015B2CC\n"
    "	addiu $6, $0, 0x462\n"
    "	nop\n"
    ".L0015B1B8:\n"
    "	lui $5, %hi(xml_diagnostic_source)\n"
    "	lui $7, %hi(xml_operation_error)\n"
    "	addiu $4, $4, %lo(xml_diagnostic_format)\n"
    "	addiu $5, $5, %lo(xml_diagnostic_source)\n"
    "	addiu $7, $7, %lo(xml_operation_error)\n"
    "	b .L0015B2CC\n"
    "	addiu $6, $0, 0x471\n"
    "	nop\n"
    ".L0015B1D8:\n"
    "	lui $2, %hi(xml_child_index_guard)\n"
    "	lui $20, %hi(xml_diagnostic_format)\n"
    "	addiu $23, $2, %lo(xml_child_index_guard)\n"
    "	lui $21, %hi(xml_diagnostic_source)\n"
    "	lui $22, %hi(xml_operation_error)\n"
    "	lui $fp, %hi(xml_traversal_error)\n"
    "	daddu $4, $18, $0\n"
    "	nop\n"
    ".L0015B1F8:\n"
    "	jal xml_pop_node\n"
    "	daddu $5, $sp, $0\n"
    "	daddu $16, $2, $0\n"
    "	bnez $16, .L0015B198\n"
    "	lui $4, %hi(xml_diagnostic_format)\n"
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
    "	jal xml_push_node\n"
    "	daddu $4, $18, $0\n"
    "	daddu $16, $2, $0\n"
    "	bnez $16, .L0015B1B8\n"
    "	lui $4, %hi(xml_diagnostic_format)\n"
    "	lw $5, 0x0($sp)\n"
    "	sll $3, $17, 2\n"
    "	daddu $4, $18, $0\n"
    "	lw $2, 0x10C($5)\n"
    "	addu $3, $3, $2\n"
    "	jal xml_push_node\n"
    "	lw $5, 0x0($3)\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L0015B338\n"
    "	lw $3, 0x0($sp)\n"
    "	addiu $4, $20, %lo(xml_diagnostic_format)\n"
    "	addiu $5, $21, %lo(xml_diagnostic_source)\n"
    "	addiu $7, $22, %lo(xml_operation_error)\n"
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
    "	jal xml_free_node\n"
    "	daddu $4, $18, $0\n"
    "	beqz $2, .L0015B308\n"
    "	addiu $4, $20, %lo(xml_diagnostic_format)\n"
    "	addiu $5, $21, %lo(xml_diagnostic_source)\n"
    "	addiu $6, $0, 0x478\n"
    "	jal func_0011E718\n"
    "	addiu $7, $22, %lo(xml_operation_error)\n"
    ".L0015B308:\n"
    "	lw $3, 0x0($sp)\n"
    "	b .L0015B338\n"
    "	daddu $19, $3, $0\n"
    "	nop\n"
    ".L0015B318:\n"
    "	beqz $23, .L0015B340\n"
    "	addiu $4, $20, %lo(xml_diagnostic_format)\n"
    "	addiu $5, $21, %lo(xml_diagnostic_source)\n"
    "	addiu $7, $fp, %lo(xml_traversal_error)\n"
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
    ".end xml_destroy_tree\n"
);
#endif
/* localdecomp:end xml_destroy_tree */


/* localdecomp:start xml_alloc_node */
/* xml_alloc_node: Allocate a cleared 276-byte node from session and set result. Return zero or
 * 2 on failure. */
s32 xml_alloc_node(void *session, u32 *result) {
    if (!result) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 1167, xml_missing_result_message);
        return 2;
    }
    *result = 0;
    return xml_heap_alloc(session, (void **)result, 276);
}
/* localdecomp:end xml_alloc_node */

extern void *func_0011D380(void *dst, const void *src, u32 size);

/* localdecomp:start xml_free_node */
/* xml_free_node: Release node strings, up to 64 attributes and the node itself through heap.
 * Return zero. */
s32 xml_free_node(void *heap, XmlNode *node) {
    u32 i;

    if (node != 0) {
        if (node->name) {
            xml_heap_free(heap, (void **)&node->name);
        }
        for (i = 0; i < 64; i++) {
            if (node->attributes[i]) {
                xml_heap_free(heap, (void **)&node->attributes[i]);
            }
        }
        if (node->text) {
            xml_heap_free(heap, (void **)&node->text);
        }
        xml_heap_free(heap, (void **)&node);
    }
    return 0;
}
/* localdecomp:end xml_free_node */
/* localdecomp:start xml_finish_text */
/* xml_finish_text: Copy accumulated parser text into node as type 2 and reset the token. Return
 * allocation status. */
s32 xml_finish_text(XmlTextParser *parser, XmlNode *node)
{
    s32 status;

    status = xml_heap_alloc((XmlHeap *)parser, (void **)&node->name, parser->textLength + 1);
    if (status) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 1218, xml_operation_error);
        return status;
    }
    node->length = parser->textLength;
    node->type = 2;
    func_0011D380(node->name, parser->text, parser->textLength);
    parser->text[0] = 0;
    parser->textLength = 0;
    return 0;
}
/* localdecomp:end xml_finish_text */
/* localdecomp:start xml_finish_element */
/* xml_finish_element: Copy the parser token into node as a type 1 element name and reset the
 * token. Return allocation status. */
s32 xml_finish_element(XmlTextParser *parser, XmlNode *node)
{
    s32 status;

    status = xml_heap_alloc((XmlHeap *)parser, (void **)&node->name, parser->textLength + 1);
    if (status) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 1240, xml_operation_error);
        return status;
    }
    node->length = parser->textLength;
    node->type = 1;
    func_0011D380(node->name, parser->text, parser->textLength);
    parser->text[0] = 0;
    parser->textLength = 0;
    return 0;
}
/* localdecomp:end xml_finish_element */
/* localdecomp:start xml_finish_attribute */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 2 diffs: the bottom test of the leading whitespace loop: retail loads
 * *start again with lb and reloads it with lbu in the delay slot; here CSE shares one lbu
 * between the test and the next iteration's compare. Needs a pin on start (31 without it).
 * Retail's instructions, with symbol names. */
#if 0 /* C version (2 diffs) */
extern u32 func_00120884(const char *);
extern char *func_001206F4(char *, const char *);
/* xml_finish_attribute: Trim whitespace from the parser token and save it in the next free
 * attribute slot of node. Return zero or an argument or allocation error. */
s32 xml_finish_attribute(XmlTextParser *parser, XmlNode *node)
{
    /* FAKEMATCH: register pin: start in $s0 as in retail (31 diffs without it). */
    register char *start __asm__("$16") = parser->text;
    char *end;
    u32 i;
    s32 status;

    if (!node) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 1262, xml_missing_node_message);
        return 3;
    }
    if (!parser) {
        func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 1263, xml_missing_context_message);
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
            status = xml_heap_alloc((XmlHeap *)parser, &node->attributes[i], func_00120884(start) + 1);
            if (status) {
                func_0011E718(xml_diagnostic_format, xml_diagnostic_source, 1296, xml_operation_error);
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
    ".globl xml_finish_attribute\n"
    ".ent xml_finish_attribute\n"
    "xml_finish_attribute:\n"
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
    "	lui $4, %hi(xml_diagnostic_format)\n"
    "	lui $5, %hi(xml_diagnostic_source)\n"
    "	lui $7, %hi(xml_missing_node_message)\n"
    "	addiu $4, $4, %lo(xml_diagnostic_format)\n"
    "	addiu $5, $5, %lo(xml_diagnostic_source)\n"
    "	addiu $7, $7, %lo(xml_missing_node_message)\n"
    "	b .L0015B6A8\n"
    "	addiu $6, $0, 0x4EE\n"
    ".L0015B688:\n"
    "	bnez $19, .L0015B6E0\n"
    "	lui $4, %hi(xml_diagnostic_format)\n"
    "	lui $5, %hi(xml_diagnostic_source)\n"
    "	lui $7, %hi(xml_missing_context_message)\n"
    "	addiu $4, $4, %lo(xml_diagnostic_format)\n"
    "	addiu $5, $5, %lo(xml_diagnostic_source)\n"
    "	addiu $7, $7, %lo(xml_missing_context_message)\n"
    "	addiu $6, $0, 0x4EF\n"
    ".L0015B6A8:\n"
    "	jal func_0011E718\n"
    "	nop\n"
    "	b .L0015B844\n"
    "	addiu $2, $0, 0x3\n"
    ".L0015B6B8:\n"
    "	lui $5, %hi(xml_diagnostic_source)\n"
    "	lui $7, %hi(xml_operation_error)\n"
    "	addiu $4, $4, %lo(xml_diagnostic_format)\n"
    "	addiu $5, $5, %lo(xml_diagnostic_source)\n"
    "	addiu $7, $7, %lo(xml_operation_error)\n"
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
    "	jal xml_heap_alloc\n"
    "	addiu $6, $2, 0x1\n"
    "	daddu $18, $2, $0\n"
    "	bnez $18, .L0015B6B8\n"
    "	lui $4, %hi(xml_diagnostic_format)\n"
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
    ".end xml_finish_attribute\n"
);
#endif
/* localdecomp:end xml_finish_attribute */
