# specula worklog

## 2026-10-26 - created (vicus quies T6c)

A file watch whose fd the reactor / window loop can sleep on, so vicus
reads the notifications log only when it changes instead of per pulse.

- kqueue + EVFILT_VNODE on an `O_EVTONLY` fd (no bytes read - hence the
  rule-96 opt-out on the one `open`). `EV_CLEAR` is required: without it
  a vnode event stays active and the drain loop never ends.
- Delete/rename (rotation): the watched fd is closed and the path
  re-opened in the next drain; if the file is gone, the parent
  directory is watched (NOTE_WRITE = an entry was added) until it
  reappears. Creation of an absent file is seen the same way.
- CALLERS MUST DRAIN every pulse the fd is readable - an undrained
  kqueue fd keeps the loop awake forever (plant "non exhaurit").
- Variant files, not `#ifdef __APPLE__`: examen does not judge an
  `#ifdef __APPLE__` branch at all (an undefined call there passed), so
  the kqueue code lives in specula_macos.c (judged against the kevent
  surface certified by officina/auspex_posix.sh) and specula_posix.c
  returns NIHIL (Linux/Android: inotify later).
- New lib checklist hit: compile_tests_fontes_generata.sh must be
  regenerated (`./tools/compile_tests_fontes_generare.sh`) or the root
  suite never compiles the new .c (link error, "0 mutata"); a renamed
  lib leaves build/<old>.o behind - deleted.

## 2026-12-11 - Linux / Android: inotify (was a stub)

specula_posix.c now implements the watcher with inotify under
`#ifdef __linux__` (precedent: canalis_posix.c); any other posix
system keeps the stub. Same shape as the kqueue one: one inotify fd,
a watch on the file, or on the parent directory while the file is
absent.

- Rotation WITHOUT stat. After IN_ATTRIB, IN_DELETE_SELF or
  IN_MOVE_SELF the path is simply watched again:
  inotify_add_watch on the SAME inode hands back the same watch
  (nothing changes), on a new inode a new one, and the old one is
  then removed. So no stat, no inode bookkeeping, and nothing goes
  through the read channel.
- IN_ATTRIB is load-bearing, not parity with NOTE_ATTRIB: a file
  unlinked while a writer still holds it open sends NO
  IN_DELETE_SELF until that writer closes. The link-count change
  does send IN_ATTRIB at once. Test section "rotatio" pins this.
- Removing a watch queues an IN_IGNORED event, which would leave
  the fd readable right after a drain. specula_exhaurire therefore
  drains again after re-watching (bounded at four passes so a busy
  writer cannot hold the loop).
- The directory watch only counts an event whose name is OUR file
  (IN_CREATE, IN_MOVED_TO); kqueue's NOTE_WRITE on a directory
  cannot tell names apart, so there the Mac wakes for any new entry.
- Events are parsed with memcpy of the header: the read buffer is a
  char array and not aligned for struct inotify_event.
- IN_Q_OVERFLOW is treated as "changed, re-watch".
- Read-only access is not watched (no IN_ACCESS): a reader does not
  wake itself.

Not done: no test on Android itself (same code path as Linux by
`__linux__`, never run there).
