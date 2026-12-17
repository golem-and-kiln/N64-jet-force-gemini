/* Initializes an object instance by dispatching to its type-specific setup handler and hit model initializer. */

#include "game_api.h"
#include "subsystems/wave4b_objects_b01.h"

void objSetup(s32 *obj_words) {
    OpaquePtr obj_raw = obj_words;
    JfgAnimObj *obj = obj_raw;
    s16 obj_type;

    obj->obj_type = obj->def->obj_type;
    obj_type = obj->obj_type;

    if ((u32)(obj_type - 1) < JFG_OBJ_TYPE_COUNT) {
        switch ((s32)obj_type) {
        case JFG_SW_1:
            controlPlayerInit(obj_raw, NULL);
            break;
        case JFG_SW_2:
            sidekickInit(obj_raw, NULL);
            break;
        case JFG_SW_34:
            animInit(obj_raw, NULL, 0);
            break;
        case JFG_SW_38:
            expspriteInit(obj_raw, NULL);
            break;
        case JFG_SW_39:
            explosionInit(obj_raw, NULL);
            break;
        case JFG_SW_40:
            shockwaveInit(obj_raw, NULL);
            break;
        case JFG_SW_48:
        case JFG_SW_49:
            hitanimInit(jfgObjToS32Addr(obj_raw));
            break;
        case JFG_SW_51:
            animplayerInit(obj_raw, NULL);
            break;
        case JFG_SW_57:
        case JFG_SW_62:
            spranimInit(obj_raw, NULL);
            break;
        case JFG_SW_58:
            sprasjiInit(obj_raw, NULL);
            break;
        case JFG_SW_63:
            muzzleFlashInit(obj_raw, NULL);
            break;
        case JFG_SW_64:
            severedLimbInit(obj_raw, NULL);
            break;
        case JFG_SW_65:
            lightAdjustGlowingLight(obj_raw);
            break;
        case JFG_SW_73:
            dropletInit(obj_raw, NULL);
            break;
        case JFG_SW_74:
            splashInit(obj_raw, NULL);
            break;
        case JFG_SW_75:
            waterbubbleInit(obj_raw, NULL);
            break;
        case JFG_SW_80:
            invisibilityInit(obj_raw, NULL);
            break;
        case JFG_SW_147:
            animdroidInit(obj_raw, 0);
            break;
        case JFG_SW_15:
        case JFG_SW_25:
        case JFG_SW_26:
        case JFG_SW_28:
        case JFG_SW_29:
        case JFG_SW_31:
        case JFG_SW_33:
        case JFG_SW_42:
        case JFG_SW_44:
        case JFG_SW_46:
        case JFG_SW_47:
        case JFG_SW_50:
        case JFG_SW_52:
        case JFG_SW_53:
        case JFG_SW_72:
        case JFG_SW_79:
        case JFG_SW_97:
        case JFG_SW_101:
        case JFG_SW_108:
        case JFG_SW_109:
        case JFG_SW_115:
        case JFG_SW_126:
        case JFG_SW_131:
        case JFG_SW_140:
        case JFG_SW_144:
            break;
        default:
            TrapDanglingJump(obj_raw, NULL, 0.0f);
            break;
        }
    }

    if (obj->hit_model != NULL) {
        hitModelInit(obj_raw);
    }
}
