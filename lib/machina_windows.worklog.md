# machina_windows worklog

## 2026-12-11 - machine identity on Windows

The source is the machine identifier that Windows writes into the
system registry when it is installed. It plays the part that the
machine id file plays on Linux: text, written once, stable across
restarts and updates, readable by every user. A fresh install
changes it, and a cloned disk image shares it with the other
machine, as on Linux. The value is hashed like the other sources and
never leaves the process.

The note (system, architecture, cores) reads the version from the
registry too, because the old version call lies to a program without
a manifest.

The two portable functions (the pure hash and the identity kept in a
file) moved out of machina_posix.c into a shared machina.c, so the
Windows variant does not copy them. The header now names that file
for the build tool, as nomina.h does.

Two gaps in filum had to be closed for the file identity to work on
Windows: the durable append had no Windows form, and the file lock
always failed there. See lib/filum.worklog.md.

Test: one assertion in probatio_machina checks that the identity
file has owner-only permissions. Windows has no group or other bits,
so that line runs on POSIX only.
