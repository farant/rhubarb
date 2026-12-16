<!-- issue 00682 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Windows code calls only the ANSI (…A) Win32 functions and sets no UTF-8 code page, so non-ASCII paths are mangled

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: lib/*_windows.*, lib/filum.c
platforms: Windows
found by: X4-libc-crt-assumptions-arena.md F5

## What is wrong

Every Win32 call in the Windows files is the "A" (ANSI) form:
FindFirstFileA, DeleteFileA, CreateDirectoryA, CreateProcessA,
CreateFileA, RegOpenKeyExA. No "W" (wide, UTF-16) form is called
anywhere in lib/*_windows.*. The CRT calls used on Windows (`_open`,
`fopen`) are also the narrow forms.

The house's strings are UTF-8. The A functions do not read UTF-8: they
read the system's ANSI code page (for example Windows-1252 on an
English or Western European install), unless the executable's
manifest sets `<activeCodePage>UTF-8</activeCodePage>` (Windows 10
1903 and later). No manifest in the repository does.

## Where

- `lib/credo_windows.h:68` `d->ansa = FindFirstFileA(exemplar,
  &d->inventum);` (credo's directory listing emulation)
- `lib/credo_windows.h:137` `si (DeleteFileA(via) ||
  RemoveDirectoryA(via))`
- `lib/credo_windows.h:151` `#define mkdir(v, m)
  (CreateDirectoryA((v), NIHIL) ? ZEPHYRUM : -I)`
- `lib/processus_windows.c:1300` `generatus =
  CreateProcessA(programma, linea, NIHIL, NIHIL,` (child processes:
  program path and command line)
- `lib/processus_windows.c:1261` `introitus = CreateFileA("NUL", ...`
- `lib/secretum_windows.c:166` `ansa = CreateFileA(via, GENERIC_READ
  | READ_CONTROL,` (secret file storage)
- `lib/machina_windows.c:48` `si (RegOpenKeyExA(HKEY_LOCAL_MACHINE,
  clavis, ZEPHYRUM,`
- `lib/filum.c:931` and `:1763` `descriptor = _open(via, ...`
- grep -i `activeCodePage` across the repository: none.

## Why it matters

Any path or argument holding a character outside ASCII is converted
through the ANSI code page: a file named for a Latin or Greek title, a
Windows user name with an accent (so the home folder path itself), or
a command-line argument. Characters the code page lacks (Greek on a
Western install) become `?`, so the file is not found, or a different
file is created. Characters it does have are reinterpreted from UTF-8
bytes as two or three wrong characters. The project handles
multilingual texts, so this will be met.

## Suggested fix

Smallest: add an application manifest with
`<activeCodePage>UTF-8</activeCodePage>` to the Windows link step of
every program (mt.exe or a .rc resource), so the A functions take
UTF-8. Fuller: convert at the edge with MultiByteToWideChar(CP_UTF8,
...) and call the W forms (and `_wopen`), which also works on Windows
older than 1903.

## How to verify

On Windows, create a folder `C:\temp\Ἀρχή` and a file `crème.txt`
inside it; have a rhubarb program list the folder, open and delete
the file, and start a child process with that path as an argument.
Before the fix the names come back as `?` or mojibake and the open
fails; after, all three succeed.

## Further instances

- From I-R08 (R08-lib-d-l.md F6), checked at dd41b2c2e:
  `lib/iter_directoria.c:67-68` `HANDLE manubrium; /* FindFirstFileA */`
  and `WIN32_FIND_DATAA datum;`, `:233`, `:273`
  `manubrium = FindFirstFileA(exemplar, &datum);`, `:428`;
  `lib/filum.c:1104` `WIN32_FIND_DATAA datum;`, `:1172`
  `quaesitio = FindFirstFileA(filius, &datum);`; and filum opens with
  plain `fopen` (ANSI code page on Windows) at `lib/filum.c:119`,
  `:167`, `:190`, `:243`, `:578`. The gap is recorded in
  porta_windows.worklog.md ("Names come back in the ANSI code page, NOT
  UTF-8") but in neither source file nor header; a comment at the
  _WIN32 branches would say so until a wide-character path exists.
