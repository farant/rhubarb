# fiducia_windows worklog

## 2026-12-11 - trust on Windows: system roots, house validation

Fran chose this over asking Windows for the verdict: the roots come
from the Windows system store and the chain is judged by the same
BearSSL code as on Linux, so the rules, the house distrust list and
the error wording are the same everywhere. To make that possible the
validation moved out of fiducia_posix.c into a shared module,
fiducia_catena; the two platform files now only supply the system
roots and read a literal address in the host name.

The system store is walked on every call (count and total size) and
the anchors are rebuilt only when either changed.

The gap, seen live: Windows does not keep the whole Microsoft root
list on disk. It fetches a root the first time one of its own
components builds a chain to it. This machine had 59 roots, and
one mainstream site was refused as "unknown anchor" because its root had
never been needed here. Fran agreed to the fix: when BearSSL says
"unknown anchor" and the system store was the source, Windows is
asked once to build the chain, which makes it fetch the root; the
store is read again and BearSSL judges again. The Windows answer
itself is not looked at. After the fix that site is accepted and
the store holds 60 roots. This step can wait on the network.

Live check by hand (a temporary program, not kept): two ordinary
sites accepted with TLS 1.3; an expired certificate, a wrong host
name, a self-signed certificate and an untrusted root each refused
with the right reason.

Tool gap: the build tool reads a file's includes without the Windows
macro defined, so includes inside the Windows-only block are not
seen and the shared module was missing at link. The house includes
in this file sit outside that block for this reason. The other
Windows variant files never hit it because their headers were
reached through another file. The proper fix is in the build tool.

Not tested here: probatio_fiducia (real chains made at test time)
needs child processes, which Windows does not have yet. The new
probatio_fiducia_catena covers the shared module without them and
counts the system roots.
