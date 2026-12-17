#ifndef TYPES_MEMORY_H
#define TYPES_MEMORY_H

#include "common.h"

#define JFG_ALLOC_DEBUG_TAG 0x666U
#define JFG_ALLOC_PRIMARY_MASK 0xFF000000U
#define JFG_ALLOC_SECONDARY_MASK 0xFE000000U
#define JFG_ROM_ALLOC_TAG 0x7F7F7FFFU

typedef struct JfgMemSlot {
    u32 base_addr;
    u32 byte_size;
    u32 color_tag;
    u16 flags;
    s16 next_index;
} JfgMemSlot;
STATIC_ASSERT(sizeof(JfgMemSlot) == 16, "JfgMemSlot must be 16 bytes");

typedef struct JfgPoolNode {
    struct JfgPoolNode *next;
} JfgPoolNode;

typedef struct JfgPoolAllocator {
    u8 header_bytes[0x2C];
    JfgPoolNode *free_head;
} JfgPoolAllocator;

typedef struct JfgIndexedTableHeader {
    u8 prefix_bytes[0x12];
    u16 entry_limit;
    u16 reserved_14;
    s16 entry_stride;
    u8 suffix_bytes[0x08];
} JfgIndexedTableHeader;
STATIC_ASSERT(sizeof(JfgIndexedTableHeader) == 0x20, "JfgIndexedTableHeader must be 32 bytes");

typedef struct JfgAssetBundle {
    u16 bundle_flags;
    s16 child_count;
    s16 ref_count;
    u16 reserved_06;
    u32 metadata_words[2];
    void **children;
} JfgAssetBundle;

typedef struct JfgAssetBundleSlot {
    s32 asset_id;
    JfgAssetBundle *bundle;
} JfgAssetBundleSlot;

typedef struct JfgResourceHandle {
    u8 header_bytes[0x08];
    u16 ref_count;
} JfgResourceHandle;
STATIC_ASSERT(sizeof(JfgResourceHandle) == 0x0A, "JfgResourceHandle must be 10 bytes");

typedef struct JfgResourceSlot {
    s32 resource_id;
    JfgResourceHandle *resource;
} JfgResourceSlot;

#endif /* TYPES_MEMORY_H */
