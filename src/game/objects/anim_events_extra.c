/* Primary per-frame object controller dispatcher by object type and animation event hooks. */

#include "game_api.h"
#include "subsystems/wave4b_objects_b00.h"

void objects_helper_23(s32 *obj_raw, s32 *dt_raw) {
    JfgAnimObject *obj = jfgAnimObjFromWordPtr(obj_raw);
    s32 dt = jfgAnimWordPtrAsS32(dt_raw);

    gEngineDataVar_245 = JFG_ENGINE_PHASE_OBJ_UPDATE;
    gEngineDataVar_248 = JFG_ENGINE_STATE_ACTIVE;
    gEngineDataVar_246 = jfgAnimWordPtrAsU32(obj_raw);
    gEngineDataVar_247 = &obj->def->debug_info_04;

    if (obj->link_7C != NULL) {
        objects_helper_24(obj, dt);
    }

    if (obj->def->anim_events_D4 != NULL) {
        objects_helper_25(jfgAnimObjAsBytePtrArr(obj));
    }

    switch ((s32)obj->obj_type) {
    case JFG_OBJ_TYPE_SIDEKICK:
        sidekickControl(jfgAnimWordPtrAsS16Arr(obj_raw), dt);
        break;
    case JFG_OBJ_TYPE_DOOR:
        doorControl(obj, dt);
        break;
    case JFG_OBJ_TYPE_EXIT:
        exitControl(obj, jfgAnimWordPtrAsBytes(dt_raw));
        break;
    case JFG_OBJ_TYPE_FOG_TRIGGER:
        trackChangeFog(obj);
        break;
    case JFG_OBJ_TYPE_SKY:
        skyControl(obj, dt);
        break;
    case JFG_OBJ_TYPE_EFFECTBOX:
        effectboxControl(obj, dt);
        break;
    case JFG_OBJ_TYPE_RANGETRIGGER:
        rangetriggerControl(obj, dt);
        break;
    case JFG_OBJ_TYPE_ANIM:
        animControl(obj, dt);
        break;
    case JFG_OBJ_TYPE_TEXSCROLL:
        texscrollControl(obj, dt);
        break;
    case JFG_OBJ_TYPE_EXPSPRITE:
        expspriteControl(obj, dt);
        break;
    case JFG_OBJ_TYPE_EXPLOSION:
        explosionControl(obj, dt);
        break;
    case JFG_OBJ_TYPE_SHOCKWAVE:
        shockwaveControl(jfgAnimOpaqueAsF32Bits(obj), dt_raw);
        break;
    case JFG_OBJ_TYPE_ANIMOBJ_A:
    case JFG_OBJ_TYPE_ANIMOBJ_B:
    case JFG_OBJ_TYPE_ANIMOBJ_C:
        animobjControl(jfgAnimWordPtrAsS32(obj_raw), dt);
        break;
    case JFG_OBJ_TYPE_ANIMPLAYER:
        animplayerControl(jfgAnimWordPtrAsS32(obj_raw), dt);
        break;
    case JFG_OBJ_TYPE_ANIMTRIGGER:
        animtriggerControl(obj, dt);
        break;
    case JFG_OBJ_TYPE_SPRANIM:
        spranimControl(obj, dt);
        break;
    case JFG_OBJ_TYPE_SPRANIM_ONCE:
        spranimOnceControl(obj, dt);
        break;
    case JFG_OBJ_TYPE_SEVERED_LIMB:
        severedLimbControl(obj, dt);
        break;
    case JFG_OBJ_TYPE_DOOR_SWITCH:
        doorSwitchControl(obj, dt);
        break;
    case JFG_OBJ_TYPE_DROPLET:
        dropletControl(obj, dt);
        break;
    case JFG_OBJ_TYPE_SPLASH:
        splashControl(obj, dt);
        break;
    case JFG_OBJ_TYPE_WATERBUBBLE:
        waterbubbleControl(obj, dt);
        break;
    case JFG_OBJ_TYPE_INVISIBILITY:
        invisibilityControl(obj, jfgAnimWordPtrAsS16(dt_raw));
        break;
    case JFG_OBJ_TYPE_ANIMDROID:
        animdroidControl(obj, dt);
        break;
    case 4:
    case 11:
    case 16:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 27:
    case 32:
    case 36:
    case 37:
    case 41:
    case 43:
    case 55:
    case 56:
    case 59:
    case 60:
    case 61:
    case 66:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 76:
    case 77:
    case 78:
    case 81:
    case 82:
    case 83:
    case 84:
    case 85:
    case 86:
    case 87:
    case 88:
    case 89:
    case 90:
    case 91:
    case 92:
    case 93:
    case 94:
    case 95:
    case 96:
    case 98:
    case 99:
    case 100:
    case 102:
    case 103:
    case 104:
    case 105:
    case 108:
    case 109:
    case 110:
    case 111:
    case 113:
    case 114:
    case 116:
    case 117:
    case 119:
    case 120:
    case 122:
    case 123:
    case 124:
    case 125:
    case 127:
    case 128:
    case 129:
    case 130:
    case 132:
    case 133:
    case 134:
    case 135:
    case 136:
    case 137:
    case 138:
    case 139:
    case 141:
    case 142:
    case 143:
    case 145:
    case 146:
    case 149:
    case 150:
    case 151:
    case 152:
    case 153:
    case 154:
    case 155:
    case 156:
    case 157:
    case 158:
    case 159:
    case 160:
    case 161:
    case 162:
    case 163:
    case 164:
    case 165:
    case 166:
    case 167:
    case 168:
    case 169:
    case 170:
    case 171:
    case 172:
    case 173:
    case 174:
        TrapDanglingJump(obj, dt_raw, 0.0f);
        break;
    default:
        break;
    }

    gEngineDataVar_248 = JFG_ENGINE_STATE_DONE;
}
