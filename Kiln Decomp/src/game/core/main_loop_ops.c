/* Core engine state variable reset and main game loop thread entry point. */

#include "game_api.h"
#include "subsystems/wave1_pilot_b09.h"

void resetVars(void) {
    gEngineStateVar_66 = 1;
    gEngineStateVar_67 = 0;
    gEngineStateVar_68 = 0;
    gEngineStateVar_91 = 0;
    gEngineStateVar_92 = 0;
    gEngineStateVar_94 = 0;
    gEngineStateVar_73 = 0;
    gEngineStateVar_74 = 0;
    gEngineStateVar_75 = 0;
    gEngineStateVar_76 = 0;
    gEngineStateVar_79 = 0;
    gEngineStateVar_77 = 0;
    gEngineStateVar_78 = 0;
    gEngineStateVar_99 = 0;
}

void mainThread(s32 thread_arg) {
    (void)thread_arg;

    if (gOsTvType == 0U) {
        volatile s32 *wipe_ptr = &gMainExtData_427;

        while (1) {
            wipe_ptr--;
            *wipe_ptr = 0;
        }
    }

    gEngineDataVar_240 = osBootRamTest1_6105();
    gEngineDataVar_241 = osBootRamTest2_6105();
    camera_helper_7();
    load_save_flags = joyRead(load_save_flags, 0);
    gEngineStateVar_270 = 0;
    gEngineStateVar_268 = 6;
    mainChangeLevel(0, (s32)gEngineDataVar_209, 0, 0, 1, 0);

    while (1) {
        mainPreNMI();
        camera_helper_9();
        bootCheckStack();
    }
}
