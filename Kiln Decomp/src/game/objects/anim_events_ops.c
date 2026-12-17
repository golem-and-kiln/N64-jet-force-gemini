/* Assigns an object's state buffer address and returns the aligned byte size required for its type. */

#include "game_api.h"
#include "subsystems/wave4b_objects_b01.h"

static s32 objAlignStateSize(s32 raw_size) {
    return (raw_size & JFG_OBJ_STATE_ALIGN_MASK) + JFG_OBJ_STATE_WORD_GUARD;
}

static s32 objAllocAligned8(JfgAnimObj *obj, s32 state_base, s32 raw_size) {
    s32 rem = state_base & (JFG_OBJ_STATE_ALIGN8_BYTES - 1);
    s32 pad = (rem != 0) ? (JFG_OBJ_STATE_ALIGN8_BYTES - rem) : 0;

    obj->state_addr = state_base + pad;
    return objAlignStateSize(pad + raw_size);
}

static s32 objAllocAligned16(JfgAnimObj *obj, s32 state_base, s32 raw_size) {
    s32 pad = JFG_OBJ_STATE_ALIGN16_BYTES - (state_base & (JFG_OBJ_STATE_ALIGN16_BYTES - 1));

    obj->state_addr = state_base + pad;
    return objAlignStateSize(pad + raw_size);
}

s32 objects_helper_21(OpaquePtr obj_raw, s32 state_base) {
    JfgAnimObj *obj = obj_raw;
    s16 obj_type = obj->def->obj_type;

    obj->state_addr = state_base;

    if ((u32)(obj_type - 1) < JFG_OBJ_TYPE_COUNT) {
        switch ((s32)obj_type) {
        case JFG_SW_1:
            return objAlignStateSize(0x5F0);
        case JFG_SW_2:
            return objAlignStateSize(0xB4);
        case JFG_SW_7:
        case JFG_SW_20:
            return objAlignStateSize(0x4C);
        case JFG_SW_8:
        case JFG_SW_61:
        case JFG_SW_100:
        case JFG_SW_104:
        case JFG_SW_129:
        case JFG_SW_159:
        case JFG_SW_160:
        case JFG_SW_171:
            return objAlignStateSize(0x18);
        case JFG_SW_18:
        case JFG_SW_133:
            return objAlignStateSize(0x50);
        case JFG_SW_19:
        case JFG_SW_132:
        case JFG_SW_143:
            return objAlignStateSize(0x30);
        case JFG_SW_22:
            return objAllocAligned16(obj, state_base, 0x118);
        case JFG_SW_23:
            return objAlignStateSize(0x94);
        case JFG_SW_24:
        case JFG_SW_108:
            return objAlignStateSize(0xCC);
        case JFG_SW_27:
            return objAlignStateSize(0x12);
        case JFG_SW_34:
        case JFG_SW_35:
        case JFG_SW_94:
        case JFG_SW_114:
        case JFG_SW_149:
            return objAlignStateSize(0x0C);
        case JFG_SW_36:
            return objAlignStateSize(0x2C);
        case JFG_SW_37:
        case JFG_SW_98:
        case JFG_SW_169:
            return objAlignStateSize(0x24);
        case JFG_SW_38:
        case JFG_SW_154:
            return objAlignStateSize(0x34);
        case JFG_SW_39: {
            const JfgAnimSpawn3C *spawn_info = obj->spawn_3C;
            s32 size = (s32)spawn_info->primary_count + ((s32)spawn_info->secondary_count * 2) + JFG_OBJ_TYPE39_BASE_SIZE;
            return objAlignStateSize(size);
        }
        case JFG_SW_40:
            return objAllocAligned16(obj, state_base, 0x1DC);
        case JFG_SW_41:
            return objAllocAligned16(obj, state_base, 0x700);
        case JFG_SW_44:
        case JFG_SW_69:
        case JFG_SW_99:
        case JFG_SW_113:
        case JFG_SW_135:
        case JFG_SW_142:
            return objAlignStateSize(0x04);
        case JFG_SW_45:
        case JFG_SW_56:
        case JFG_SW_67:
        case JFG_SW_73:
        case JFG_SW_75:
        case JFG_SW_77:
        case JFG_SW_84:
        case JFG_SW_105:
        case JFG_SW_128:
        case JFG_SW_137:
        case JFG_SW_141:
        case JFG_SW_147:
        case JFG_SW_155:
        case JFG_SW_161:
        case JFG_SW_168:
            return objAlignStateSize(0x10);
        case JFG_SW_51:
            return objAlignStateSize(0x60);
        case JFG_SW_55: {
            const JfgAnimLink55Sub *sub = obj->link_entries[obj->owner_idx]->sub;
            s32 size = ((s32)sub->item_count * JFG_OBJ_TYPE55_ENTRY_STRIDE) + JFG_OBJ_TYPE55_BASE_SIZE;
            return objAlignStateSize(size);
        }
        case JFG_SW_58:
            return objAlignStateSize(0x06);
        case JFG_SW_60:
            return objAlignStateSize(0x01);
        case JFG_SW_63:
            return objAlignStateSize(0x02);
        case JFG_SW_64:
        case JFG_SW_76:
        case JFG_SW_89:
        case JFG_SW_91:
        case JFG_SW_93:
        case JFG_SW_118:
        case JFG_SW_124:
        case JFG_SW_125:
        case JFG_SW_145:
            return objAlignStateSize(0x20);
        case JFG_SW_66:
            return objAlignStateSize(0x0A);
        case JFG_SW_68:
            return objAlignStateSize(0xD0);
        case JFG_SW_70:
            return objAlignStateSize(0x58);
        case JFG_SW_71:
        case JFG_SW_119:
        case JFG_SW_120:
        case JFG_SW_123:
        case JFG_SW_127:
        case JFG_SW_156:
        case JFG_SW_170:
        case JFG_SW_172:
        case JFG_SW_173:
            return objAlignStateSize(0x08);
        case JFG_SW_72:
        case JFG_SW_83:
        case JFG_SW_138:
        case JFG_SW_148:
            return objAlignStateSize(0x14);
        case JFG_SW_78:
            return objAllocAligned8(obj, state_base, 0x60);
        case JFG_SW_82:
            return objAllocAligned16(obj, state_base, 0x508);
        case JFG_SW_88:
            return objAllocAligned16(obj, state_base, 0xFCC);
        case JFG_SW_90:
            return objAlignStateSize(0x38);
        case JFG_SW_92:
        case JFG_SW_139:
        case JFG_SW_163:
            return objAlignStateSize(0x1C);
        case JFG_SW_95:
        case JFG_SW_150:
            return objAlignStateSize(0xC0);
        case JFG_SW_111:
            return objAlignStateSize(0x0E);
        case JFG_SW_121:
            return objAlignStateSize(0x40);
        case JFG_SW_130:
        case JFG_SW_166:
        case JFG_SW_167:
            return objAlignStateSize(0xB0);
        case JFG_SW_136:
            return objAlignStateSize(0x158);
        case JFG_SW_146:
            return objAllocAligned16(obj, state_base, 0x6C0);
        case JFG_SW_151:
            return objAlignStateSize(0x78);
        case JFG_SW_152:
            return objAllocAligned16(obj, state_base, 0xA88);
        case JFG_SW_153:
            return objAlignStateSize(0x88);
        case JFG_SW_157:
            return objAlignStateSize(0x98);
        case JFG_SW_158:
            return objAlignStateSize(0x3C);
        case JFG_SW_162:
            return objAllocAligned8(obj, state_base, 0x88);
        case JFG_SW_174:
            return objAllocAligned16(obj, state_base, 0x6E8);
        default:
            break;
        }
    }

    obj->state_addr = 0;
    return JFG_OBJ_STATE_WORD_GUARD;
}
