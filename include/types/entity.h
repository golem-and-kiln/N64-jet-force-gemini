#ifndef TYPES_ENTITY_H
#define TYPES_ENTITY_H

#include "common.h"
#include "types/math.h"

typedef struct JfgListNode {
    struct JfgListNode *prev;
    struct JfgListNode *next;
} JfgListNode;

typedef struct JfgChainLink {
    struct JfgChainLink *next;
} JfgChainLink;

typedef struct JfgPriorityNode {
    struct JfgPriorityNode *next;
    s32 priority;
    struct JfgPriorityNode *list_head;
} JfgPriorityNode;

typedef struct JfgTimerRecord {
    u32 reserved_words[9];
    u32 target_ticks;
} JfgTimerRecord;
STATIC_ASSERT(sizeof(JfgTimerRecord) == 40, "JfgTimerRecord must be 40 bytes");

typedef struct JfgEntityRecord {
    u8 header_bytes[0x48];
    s16 tag_high;
    s16 tag_low;
    u8 body_bytes[0x54];
    u8 queued_for_removal;
    u8 trailing_byte;
} JfgEntityRecord;
STATIC_ASSERT(sizeof(JfgEntityRecord) == 0xA2, "JfgEntityRecord must be 162 bytes");

typedef struct JfgThreadLink {
    struct JfgThreadLink *next;
} JfgThreadLink;

typedef struct JfgMesgQueue {
    JfgThreadLink *mt_queue;
    JfgThreadLink *full_queue;
    s32 valid_count;
    s32 first_index;
    s32 msg_count;
    void **messages;
} JfgMesgQueue;

typedef struct JfgEventState {
    void *queue;
    void *message;
} JfgEventState;

#endif /* TYPES_ENTITY_H */
