/* Multi-character select arm audio cleanup handler. */

#include "game_api.h"
#include "subsystems/wave5_mods_small_b22.h"

void multiCharArmCleanup(OpaquePtr arm_obj_raw) {
    JfgMenuObject *arm_obj = arm_obj_raw;
    Wave5ModsSmallJfgMultiCharArmState *arm_state = arm_obj->state;

    if (arm_state->snd_handle != 0) {
        /* TODO: binary passes arm_state->snd_handle in $a0; game_api.h types amSndStop(void). */
        amSndStop();
    }
}
