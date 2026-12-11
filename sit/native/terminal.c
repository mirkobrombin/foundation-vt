#include <glib-object.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "vt-sit.h"

enum {
	VT_SIT_WRITE = 1,
	VT_SIT_FONT = 2,
	VT_SIT_SCROLLBACK = 3,
	VT_SIT_COLORS = 4,
	VT_SIT_COPY = 5,
	VT_SIT_PASTE = 6,
	VT_SIT_SELECT_ALL = 7,
	VT_SIT_RESET = 8,
	VT_SIT_FOCUS = 9,
};

typedef int64_t (*VtSitCommand)(uint32_t command, const char *text,
	int64_t number, const uint32_t *colors, void *data);
typedef void (*VtSitDestroy)(void *data);

struct VtSitTerminal {
	VtSitCommand command;
	void *data;
	VtSitDestroy destroy;
	GObject *widget;
	VtSitExited exited;
	void *exited_data;
	int status;
	guint exit_source;
};

void *vt_sit_terminal_create(const char *arguments, size_t length,
	const char *directory, void *terminal);

void
vt_sit_terminal_bind(void *handle, VtSitCommand command, void *data, VtSitDestroy destroy,
		void *widget)
{
	VtSitTerminal *terminal = handle;

	terminal->command = command;
	terminal->data = data;
	terminal->destroy = destroy;
	terminal->widget = g_object_ref_sink(widget);
}

static gboolean
report_exit(gpointer handle)
{
	VtSitTerminal *terminal = handle;

	terminal->exit_source = 0;
	if (terminal->exited)
		terminal->exited(terminal, terminal->status,
			terminal->exited_data);
	return G_SOURCE_REMOVE;
}

void
vt_sit_terminal_notify_exit(void *handle, int status)
{
	VtSitTerminal *terminal = handle;

	terminal->status = status;
	if (terminal->command && terminal->exited &&
			terminal->exit_source == 0)
		terminal->exit_source = g_idle_add(report_exit, terminal);
}

VtSitTerminal *
vt_sit_native_new(const char *const *argv, const char *directory,
		VtSitExited exited, void *data)
{
	VtSitTerminal *terminal = g_new0(VtSitTerminal, 1);
	GString *arguments = g_string_new(NULL);

	terminal->exited = exited;
	terminal->exited_data = data;
	for (size_t index = 0; argv && argv[index]; index++)
		g_string_append_len(arguments, argv[index],
			(gssize)strlen(argv[index]) + 1);
	vt_sit_terminal_create(arguments->str, arguments->len,
		directory ? directory : "", terminal);
	g_string_free(arguments, TRUE);
	if (!terminal->command) {
		g_free(terminal);
		return NULL;
	}
	return terminal;
}

static int64_t
run(VtSitTerminal *terminal, uint32_t command, const char *text,
		int64_t number, const uint32_t *colors)
{
	if (!terminal || !terminal->command)
		return 0;
	return terminal->command(command, text ? text : "", number, colors,
		terminal->data);
}

int64_t
vt_sit_terminal_call(void *handle, uint32_t command, const char *text,
		int64_t number, const uint32_t *colors)
{
	return run(handle, command, text, number, colors);
}

void *
vt_sit_native_get_widget(VtSitTerminal *terminal)
{
	return terminal ? terminal->widget : NULL;
}

void
vt_sit_native_feed_child(VtSitTerminal *terminal, const char *text)
{
	run(terminal, VT_SIT_WRITE, text, 0, NULL);
}

void
vt_sit_native_set_font(VtSitTerminal *terminal, const char *description)
{
	run(terminal, VT_SIT_FONT, description, 0, NULL);
}

void
vt_sit_native_set_scrollback_lines(VtSitTerminal *terminal,
		unsigned int lines)
{
	run(terminal, VT_SIT_SCROLLBACK, NULL, lines, NULL);
}

void
vt_sit_native_set_colors(VtSitTerminal *terminal, uint32_t foreground,
		uint32_t background, uint32_t cursor, const uint32_t *palette)
{
	uint32_t colors[19];

	colors[0] = foreground;
	colors[1] = background;
	colors[2] = cursor;
	for (int index = 0; index < 16; index++)
		colors[3 + index] = palette ? palette[index] : 0;
	run(terminal, VT_SIT_COLORS, NULL, 0, colors);
}

void
vt_sit_native_copy_clipboard(VtSitTerminal *terminal)
{
	run(terminal, VT_SIT_COPY, NULL, 0, NULL);
}

void
vt_sit_native_paste_clipboard(VtSitTerminal *terminal)
{
	run(terminal, VT_SIT_PASTE, NULL, 0, NULL);
}

void
vt_sit_native_select_all(VtSitTerminal *terminal)
{
	run(terminal, VT_SIT_SELECT_ALL, NULL, 0, NULL);
}

void
vt_sit_native_reset(VtSitTerminal *terminal, int clear_history)
{
	run(terminal, VT_SIT_RESET, NULL, clear_history != 0, NULL);
}

int
vt_sit_native_grab_focus(VtSitTerminal *terminal)
{
	return run(terminal, VT_SIT_FOCUS, NULL, 0, NULL) != 0;
}

static gboolean
release(gpointer handle)
{
	VtSitTerminal *terminal = handle;

	if (terminal->exit_source != 0)
		g_source_remove(terminal->exit_source);
	terminal->command = NULL;
	if (terminal->destroy)
		terminal->destroy(terminal->data);
	if (terminal->widget)
		g_object_unref(terminal->widget);
	g_free(terminal);
	return G_SOURCE_REMOVE;
}

void
vt_sit_native_free(VtSitTerminal *terminal)
{
	if (!terminal)
		return;
	if (terminal->exit_source != 0)
		g_source_remove(terminal->exit_source);
	terminal->exit_source = 0;
	terminal->exited = NULL;
	g_idle_add(release, terminal);
}
