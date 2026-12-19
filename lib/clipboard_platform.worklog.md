# clipboard_platform - worklog

## 2026-12-17 - the Windows body

- Pictures: "PNG" first, then CF_DIB through the pure reader
  windows_imago.c. If the PNG is damaged the DIB is still tried.
- Text goes out as UTF-16 with CR LF line ends; text that is not valid
  UTF-8 is refused and the clipboard keeps what it had.
- Only one program can hold the clipboard open: ten tries, 10 ms apart.
- The test (tools/windows/probationes/probatio_clipboard_windows.c)
  moves itself to a private window station, which has a clipboard of
  its own. What the person at the PC has copied is never touched.
- L"..." inside a CREDO macro does not compile under MSVC: L is the
  Roman fifty there. Keep wide strings in constants outside the macro.
- Not done: files copied in Explorer (CF_HDROP) are not seen as a
  picture.
