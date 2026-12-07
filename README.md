# vt

A terminal emulator in Foundation: the screen state of an xterm-compatible terminal, and a GTK 4
widget that draws it and runs a program on a pseudo-terminal.

## Packages

- `vt` reads what a program writes and keeps the screen: the cursor, styles and colours, the
  alternate screen, scrollback that reflows when the width changes, wide characters and
  grapheme clusters, hyperlinks, titles and the working directory a shell announces.
  - `Feed` and `FeedText` take output; `TakeReply` returns what the terminal answers back, such
    as cursor reports.
  - `EncodeKey`, `EncodePaste`, `EncodeFocus` and `EncodeMouse` turn input into the bytes the
    program expects, following the modes it asked for.
  - `Line`, `Cell` and `CellAt` read the screen; `Text`, `LineText` and `FormattedText` return
    it as text, plain or with escape sequences. `Find` searches the screen and the scrollback.
  - `TakeChanges`, `LineDamaged` and `ClearDamage` say which lines to draw again.
- `vt.gtk` is the widget, `TerminalView`. It starts a program on a pseudo-terminal, draws with
  Pango and Cairo, handles keys, input methods, the mouse, selection, both clipboards and
  scrolling, and reports what happened through `TakeEvents`: title, directory, bell, selection,
  contents, size and the end of the program.
  - Cells are measured as VTE measures them, so text lines up the same way at every font
    size.
  - `SetFont`, `SetColors`, `Feed`, `Write`, `Paste`, `SelectAll`, `Search` and `Reset` drive
    it; `Contents`, `FormattedContents` and `TextRange` read it back.
- `vtdemo` opens a window with one terminal.
- `vtbench` measures how fast `vt` takes output.

## Building

The packages build with the Foundation SDK. `vt.gtk` and `vtdemo` expect the `foundation`
branches of [sit](https://github.com/singularityos-lab/sit) and
[libsingularity](https://github.com/singularityos-lab/libsingularity) checked out next to this
repository; `linux` comes from the Foundation registry.

```
foundation check .
foundation build vtdemo -o vtdemo
```

## License

MIT or Apache-2.0, at your option.
