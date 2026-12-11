[CCode (cheader_filename = "vt-sit.h")]
namespace VtSit {
	[CCode (has_target = false)]
	public delegate void Exited (Terminal terminal, int status, void* data);

	[Compact]
	[CCode (cname = "VtSitTerminal", free_function = "vt_sit_terminal_free")]
	public class Terminal {
		[CCode (cname = "vt_sit_terminal_new")]
		public static Terminal? spawn ([CCode (array_length = false, array_null_terminated = true)] string[] argv, string directory, Exited? exited, void* data);
		[CCode (cname = "vt_sit_terminal_get_widget")]
		public unowned Sit.Widget get_widget ();
		[CCode (cname = "vt_sit_terminal_feed_child")]
		public void feed_child (string text);
		[CCode (cname = "vt_sit_terminal_set_font")]
		public void set_font (string description);
		[CCode (cname = "vt_sit_terminal_set_scrollback_lines")]
		public void set_scrollback_lines (uint lines);
		[CCode (cname = "vt_sit_terminal_set_colors")]
		public void set_colors (uint32 foreground, uint32 background, uint32 cursor, [CCode (array_length = false)] uint32[] palette);
		[CCode (cname = "vt_sit_terminal_copy_clipboard")]
		public void copy_clipboard ();
		[CCode (cname = "vt_sit_terminal_paste_clipboard")]
		public void paste_clipboard ();
		[CCode (cname = "vt_sit_terminal_select_all")]
		public void select_all ();
		[CCode (cname = "vt_sit_terminal_reset")]
		public void reset (bool clear_history);
		[CCode (cname = "vt_sit_terminal_grab_focus")]
		public bool grab_focus ();
	}
}
