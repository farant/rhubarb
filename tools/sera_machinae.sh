#!/bin/bash
# tools/sera_machinae.sh - SERA MACHINAE: cursus plenus UNUS per
# machinam, ex quacumque arbore.
#
# CUR (2026-12-26): sessiones duae in 'mini' cursus plenos simul
# egerunt; portae quae nullum vitium habebant fractae sunt (tempora,
# nomina communia in /tmp). tools/sera.sh hoc non custodit: sera eius
# UNIUS arboris est (radix aliena = vetus) et post LX min derelinquitur.
#
# usus:
#   ./tools/sera_machinae.sh [-exspecta S] [-scopus TEXTUS] MANDATUM...
#   ./tools/sera_machinae.sh -quis        quis teneat (0 libera, 1 tenta)
#
# LEX: flock(2) plagulae unius ($SERA_MACHINAE_VIA, aliter
# ~/.rhubarb/cursus_plenus.sera). Nucleus systematis seram tenentis
# mortui ipse solvit: sera vetus esse non potest, nihil coniciendum, nihil
# delendum. Plagula manet; textus eius (quis, ubi, quando) solum
# dicit, non custodit.
#   tenta       -> nuntius qui tenentem nominat, deinde exspectatio
#                  (ordinarie 7200 s; -exspecta 0: nulla), deinde
#                  exitus 2 = NIHIL cucurrit. Tenens numquam tangitur.
#   REENTRANTIA -> SERA_MACHINAE_TENTA (ambitus): filius sub sera avi
#                  mandatum statim currit.
#   exitus      -> exitus mandati (signo occisum: 128 + signum).
# Filii seram non hereditant: ministerium a mandato relictum eam tenere
# non potest. Porta natalis: tools/sera_machinae_fumus.sh.
exec python3 - "$@" 3<&0 <<'PY'
import errno, fcntl, os, signal, subprocess, sys, time

def usus():
    print("usus: sera_machinae.sh [-exspecta S] [-scopus TEXTUS] MANDATUM... | -quis",
          file=sys.stderr)
    sys.exit(2)

arg = sys.argv[1:]
exspecta, scopus, quis = 7200, "", False
while arg and arg[0].startswith("-"):
    v = arg.pop(0)
    if v == "-quis":
        quis = True
    elif v == "-exspecta" and arg and arg[0].isdigit():
        exspecta = int(arg.pop(0))
    elif v == "-scopus" and arg:
        scopus = " ".join(arg.pop(0).split())
    else:
        usus()
if quis == bool(arg):
    usus()

via = os.environ.get("SERA_MACHINAE_VIA") or os.path.expanduser(
    "~/.rhubarb/cursus_plenus.sera")

def filium_currere(ambitus):
    try:
        filius = subprocess.Popen(arg, stdin=3, env=ambitus)
    except OSError as causa:
        print("sera machinae: mandatum non currit: %s" % causa, file=sys.stderr)
        return 127
    for s in (signal.SIGTERM, signal.SIGHUP, signal.SIGINT):
        signal.signal(s, lambda n, _: filius.send_signal(n))
    r = filius.wait()
    return r if r >= 0 else 128 - r

if not quis and os.environ.get("SERA_MACHINAE_TENTA") == via:
    sys.exit(filium_currere(dict(os.environ)))

if quis and not os.path.exists(via):
    print("sera machinae: libera")
    sys.exit(0)
os.makedirs(os.path.dirname(via) or ".", exist_ok=True)
f = os.open(via, os.O_RDWR | os.O_CREAT, 0o600)

def capere():
    try:
        fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
        return True
    except OSError as causa:
        if causa.errno in (errno.EWOULDBLOCK, errno.EACCES):
            return False
        raise

def tenens():
    return os.pread(f, 2000, 0).decode("utf-8", "replace").strip() or "ignotus"

coepit = time.monotonic()
dictus = None
while not capere():
    if quis:
        print("sera machinae: tenta: %s" % tenens())
        sys.exit(1)
    t = tenens()
    praeterita = time.monotonic() - coepit
    if praeterita >= exspecta:
        print("sera machinae: tenta post %d s: %s - NIHIL cursum" % (praeterita, t),
              file=sys.stderr)
        sys.exit(2)
    if t != dictus:
        print("sera machinae: tenta: %s - exspecto usque ad %d s" % (t, exspecta),
              file=sys.stderr, flush=True)
        dictus = t
    time.sleep(min(2.0, max(0.05, exspecta - praeterita)))
if quis:
    print("sera machinae: libera")
    sys.exit(0)

os.ftruncate(f, 0)
os.pwrite(f, ("pid %d, %s, ab %s%s\n" % (
    os.getpid(), os.getcwd(), time.strftime("%Y-%m-%d %H:%M:%S"),
    ": " + scopus if scopus else "")).encode("utf-8"), 0)
r = filium_currere(dict(os.environ, SERA_MACHINAE_TENTA=via))
os.ftruncate(f, 0)
sys.exit(r)
PY
