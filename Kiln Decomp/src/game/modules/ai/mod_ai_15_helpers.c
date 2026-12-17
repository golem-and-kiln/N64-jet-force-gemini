/* Spider spit projectile lifetime control and splash particle spawner. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b07.h"

void SpiderSpitControl(OpaquePtr obj_raw, s32 delta_time) {
    JfgB07Obj *obj = obj_raw;
    JfgB07SpiderSpitState *spit = obj->state_ptr;

    spit->timer_04 = (s16)(spit->timer_04 - (s16)delta_time);
    if ((spit->timer_04 < 0) || ((*obj->spit_flags_7C & JFG_SPIDERSPIT_DEAD_FLAG) != 0U)) {
        objFreeObject(obj_raw);
    }
}

void spiderspitinit_step_1(s32 x, s32 y) {
    u8 *count_ptr = jfgB07GetSpiderSpitCountPtr();
    JfgB07SpiderSpitParticle *pool = jfgB07GetSpiderSpitPool();
    u8 slot = *count_ptr;
    JfgB07SpiderSpitParticle *particle = &pool[slot];
    s16 angle;
    s16 speed;
    s32 y_scaled;
    f32 speed_f;

    *count_ptr = (u8)(slot + 1U);
    angle = (s16)mathRnd(0, JFG_SPIDERSPIT_ANGLE_MAX);
    speed = (s16)mathRnd(JFG_SPIDERSPIT_SPEED_MIN, JFG_SPIDERSPIT_SPEED_MAX);

    particle->x = (s16)(x << JFG_SPIDERSPIT_POS_SHIFT);
    y_scaled = y << JFG_SPIDERSPIT_POS_SHIFT;
    particle->y = (s16)y_scaled;

    speed_f = (f32)speed;
    particle->vx = (s16)(s32)(Sinf((u32)(s32)angle) * speed_f);
    particle->vy = (s16)(s32)(Cosf((s32)angle) * speed_f);
    particle->lifetime = (s16)(y_scaled / speed);

    if (*count_ptr >= JFG_SPIDERSPIT_PARTICLE_COUNT) {
        *count_ptr = 0U;
    }
}
