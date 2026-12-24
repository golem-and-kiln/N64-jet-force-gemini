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
void JfgCursor_Update(void *sdl_window, bool want_relative, bool wake_cursor_on_release);
void JfgCursor_Shutdown(void);

#ifdef __cplusplus
}
#endif

#endif /* JFG_PORT_CURSOR_H */
