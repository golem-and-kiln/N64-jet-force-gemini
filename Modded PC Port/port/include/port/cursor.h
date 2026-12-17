#ifndef JFG_PORT_CURSOR_H
#define JFG_PORT_CURSOR_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

void JfgCursor_Init(int desktop_h);
void JfgCursor_NoteActivity(void);
void JfgCursor_HideImmediate(void);
void JfgCursor_Reapply(void);
void JfgCursor_Update(void *sdl_window, bool mouse_aim_profile, bool overlay_open, bool in_menu);
void JfgCursor_Shutdown(void);

#ifdef __cplusplus
}
#endif

#endif /* JFG_PORT_CURSOR_H */
