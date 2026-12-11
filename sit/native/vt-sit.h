#ifndef VT_SIT_H
#define VT_SIT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct VtSitTerminal VtSitTerminal;

typedef void (*VtSitExited)(VtSitTerminal *terminal, int status, void *data);

VtSitTerminal *vt_sit_terminal_new(const char *const *argv,
	const char *directory, VtSitExited exited, void *data);
void *vt_sit_terminal_get_widget(VtSitTerminal *terminal);
void vt_sit_terminal_feed_child(VtSitTerminal *terminal, const char *text);
void vt_sit_terminal_set_font(VtSitTerminal *terminal,
	const char *description);
void vt_sit_terminal_set_scrollback_lines(VtSitTerminal *terminal,
	unsigned int lines);
void vt_sit_terminal_set_colors(VtSitTerminal *terminal, uint32_t foreground,
	uint32_t background, uint32_t cursor, const uint32_t *palette);
void vt_sit_terminal_copy_clipboard(VtSitTerminal *terminal);
void vt_sit_terminal_paste_clipboard(VtSitTerminal *terminal);
void vt_sit_terminal_select_all(VtSitTerminal *terminal);
void vt_sit_terminal_reset(VtSitTerminal *terminal, int clear_history);
int vt_sit_terminal_grab_focus(VtSitTerminal *terminal);
void vt_sit_terminal_free(VtSitTerminal *terminal);

#ifdef __cplusplus
}
#endif

#endif
