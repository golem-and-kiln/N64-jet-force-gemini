#ifndef JFG_PORT_SAVESTATE_H
#define JFG_PORT_SAVESTATE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void JfgSaveState_Init(const char *savestate_dir);
void JfgSaveState_RequestSave(void);
void JfgSaveState_RequestLoad(void);
void JfgSaveState_PollPending(uint8_t *rdram, uint32_t current_sp);
bool JfgSaveState_QuickSaveNow(uint8_t *rdram, char *err_buf, size_t err_cap);
bool JfgSaveState_QuickLoadNow(uint8_t *rdram, uint32_t current_sp, char *err_buf, size_t err_cap);
bool JfgSaveState_HasSaved(void);
bool JfgSaveState_HasLoaded(void);
const char *JfgSaveState_GetPath(void);

#ifdef __cplusplus
}
#endif

#endif /* JFG_PORT_SAVESTATE_H */
