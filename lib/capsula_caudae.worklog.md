# capsula_caudae worklog

## 2027-01-01 - could the games carry their assets inside the program?

Looked into and tested with a throwaway program; nothing built for the
games. Two ways exist today:

- `capsula`: files become C byte arrays, compiled in. About 5 bytes of C
  source per byte of asset or more (4.6 MB of text made a 12.8 MB source
  file), so it suits text and small files, not hundreds of MB.
- `capsula_caudae`: a blob is appended to the finished program. No
  compile cost, and each file is read from disk only when asked for.

### Tested with a 30 MB file, program reading its own tail

| | Windows 11 (MSVC) | macOS (arm64, mini) |
|---|---|---|
| append, run, read back | works, same checksum | works, same checksum |
| own path | GetModuleFileNameA; also from another folder, in folders named späße and 日本 | _NSGetExecutablePath; also through a symlink |
| reading the program while it runs | works | works |
| signing after appending | not tested, no certificate | codesign REFUSES ("main executable failed strict validation") |
| appending to a signed program | not tested | still runs locally, but codesign -v fails |
| signature removed, appended | - | killed at start (arm64 needs a signature) |
| strip after appending | no strip in the MSVC build; symbols sit in the .pdb | strip refuses, file unharmed |
| virus scanner | Defender custom scan: no threats, unsigned file | - |

An earlier note here said "append first, sign after" for the Mac. That
is wrong: it can't be signed in either order.

**Mac alternative, tested:** the linker option
`-Wl,-sectcreate,__ASSETS,__b,FILE` puts the file in a section of its
own. 30 MB linked in 0.09 s, signs and verifies strictly, survives
strip, and getsectiondata gives a pointer without loading it into memory
first. So: one blob format, appended on Windows, a linked section on the
Mac. The capsula reader would then need to read from memory as well as
from a file.

**Windows, signed:** read, not tested. Microsoft's check wants the
signature to be the last thing in the file, so a signed program would
have to be appended first and signed afterwards, and the signature then
comes after our footer. The reader looks only at the last 16 bytes:
with 8 KB added after the blob it found nothing (tested). It would have
to find the end through the certificate entry of the PE header.

### Faults found

- Two sections in one config: only the last is readable (status 4 for
  the other), because each section appends a blob and footer of its own.
- The rest is in issue 00791 (ten fixed section names, one folder level,
  no check for a blob already there).
- No function for "my own path": every caller finds it itself.
- `tools/capsula_generare.c` does not compile under MSVC: `S_ISDIR` is
  missing at line 266. The `capsula` library itself does, and its test
  builds and passes there. Generated C files made on a Mac can be used.

### For the games

1. `bibliotheca_rerum_invenire` and its roughly twenty callers need to
   take bytes as well as a path. They open files by path today.
2. A folder on disk should still win, so an asset can be changed without
   a rebuild.
3. `mundus.volumen` (SQLite, 36 MB) needs a real file: copied out, or
   beside the program.

Size: the overworld's sounds as QOA are about 20 MB instead of 648 MB,
so one file would be roughly 100 MB. The phone apps gain nothing: their
bundle is already one signed package with a folder inside.

Licences: the sheep recording must not be redistributed, and ranae and
glacies_ramorum need a credit (CC BY 4.0). A program that carries the
sounds is a redistribution.
