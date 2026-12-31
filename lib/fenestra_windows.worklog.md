# fenestra_windows.c - worklog

Design: project-specs/fenestra-windows-spec.md (approved 2026-12-17).

## 2026-12-17 - step 1: a window

Two files. `windows_nuntii.c` is the pure part: numbers in, our events
and sizes out, no Windows header, tested on every system.
`fenestra_windows.c` holds the window, the message loop and the drawing.

Things met, worth knowing before editing:

- MapVirtualKey does not say that an arrow key is an extended key: it
  answers with the number pad's position (0x4B, no E0). Keys injected by
  name had no physical position until `windows_est_extensa`. Programs
  that send keys without a scan code go through the same path.
- GetMessageTime belongs to the last message taken from the QUEUE. Focus
  and resize reach the window procedure directly, so it gave them the
  time of some other message, or 0 before the first one (seen: focus
  stamped 22 ms after the machine started). Only keys and mouse use it;
  a claimed age above one minute is also refused.
- TranslateMessage posts WM_CHAR at the end of the posted queue. A test
  that posts several keys at once sees all the keys first and the texts
  after. Pump between them.
- winuser.h defines MOD_SHIFT and MOD_ALT (for RegisterHotKey) and
  wingdi.h defines RGB; all three are ours too. #undef right after
  systema_windows.h.
- WM_SYSCOMMAND / SC_KEYMENU is swallowed except for Alt+Space: letting
  it through, a lone Alt or F10 would start menu mode and eat the next
  keys. Alt+F4 still works, through WM_SYSKEYDOWN -> DefWindowProc.
- The cursor is hidden through WM_SETCURSOR, not ShowCursor, whose
  counter is the trap fenestra_macos fell into on 2026-07-23.
- While the user drags the border or the title, Windows runs its own
  loop and our frames stop; the last picture is stretched meanwhile.

Refused on purpose, for now: waiting on sockets
(fenestra_fossas_ponere with a non-empty list), menus, and injection by
Mac key code. Clipboard: not here (clipboard_platform.h, step 4).

The test of the real window is in tools/windows/probationes/, outside
probationes/, because the Mac and Linux runners search that folder
recursively and would try to build it.

## 2026-12-17 - the 15.6 ms clock grain

probatio_tempus ran at 32 frames a second: Windows wakes a sleeper only
every 15.6 ms unless asked otherwise, so a 16 ms wait took 31.
fenestra_creare now calls timeBeginPeriod(1) once per process; the same
demo runs at 57 and bin/quadratum at 62. It helps fenestra_dormire too,
but only in programs that open a window.

## 2026-12-30 - The screen saver and the gamepad

Windows does not count a gamepad as input, so the screen saver starts in
the middle of play. A crash report of 10 December names Mystify.scr as
the program that hung the graphics card. A game window in front now
answers SC_SCREENSAVE with zero. Not tried with a real screen saver.
Windows sends this only to the active window, and not at all when the
saver asks for a password.
