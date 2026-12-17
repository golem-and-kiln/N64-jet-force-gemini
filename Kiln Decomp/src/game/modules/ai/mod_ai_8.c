/* Squaddie hit-alert target assignment and full-squadron target alerting. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b23.h"

void squadsPlayerShootsSquaddie(OpaquePtr squaddie_raw, s32 attacker_word) {
    JfgB23AiActor *squaddie = squaddie_raw;
    JfgB23SquaddieState *squaddie_state = squaddie->state;

    if (squaddie->model_id == JFG_SQUADDIE_MODEL_FLOPSY_DOG) {
        return;
    }

    if ((squaddie_state->flags_00.word & JFG_SQUADDIE_FLAG00_ALERT_BIT) != 0U) {
        gMod003_squadstidyeventlist_bss_7 = JFG_ALERT_TYPE_SPOTTED;
        jfgB23SetAlertTimer(JFG_ALERT_TIMER_SHOT);
    } else if (PlayersDisguise == 1) {
        gMod003_squadstidyeventlist_bss_7 = JFG_ALERT_TYPE_DISGUISED;
        jfgB23SetAlertTimer(JFG_ALERT_TIMER_SHOT);
    }

    squaddie_state->target_obj = jfgB23WordToOpaque(attacker_word);
}

void squadstidyeventlist_step_99(s32 target_word) {
    JfgB23SquadronState *squadron = jfgB23CurrentSquadronState();
    JfgB23AiActor *member = squadron->member_head;
    OpaquePtr target_obj = jfgB23WordToOpaque(target_word);

    while (member != NULL) {
        JfgB23SquaddieState *member_state = member->state;

        member = member_state->next_member;
        member_state->target_obj = target_obj;
    }

    squadron->status_30 = JFG_SQUAD_STATUS_ALERTED;
}
