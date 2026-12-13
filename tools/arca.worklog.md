# arca (tool) worklog

## 2026-12-02 - plan 2 T10: `bin/arca`, `tools/arca_fumus.sh`

**What exists.** `bin/arca -profilum P init | seal | snapshot |
restore REPLICA VIA [-incarnatio I] | verify [REPLICA] [-specimen N]
[-acta] | status [REPLICA] | rotate | phrase`. Exit 0 done, 1 failed
or a finding, 2 misuse or a bad profile. One result line per volumen
on standard output; warnings and single findings on standard error.
Built by `./tools/arca_struere.sh` (action `arca` in
`aedificatio.stml`).

**Rulings (the plan said otherwise or was silent).**

1. The plan put two small functions in `lib/arca.c` and their test in
   `probatio_arca.c`. Built instead: a module of its own,
   `arca_instrumentum`, which holds the profile reader, the line
   formatters AND the eight commands, with its own test file. Reason:
   the commands are where the tool can go wrong (which keyring, which
   lock, which exit code), and in a library they run against the fake
   bucket. `tools/arca.c` keeps only what cannot be tested that way.
   Cost if wrong: one more module to know about.
2. Profile: `anulus` is optional and a new optional attribute `arca`
   carries the arca's id. A machine without the keyring (status with
   the read-only credential; restore from the kit) needs the id from
   somewhere. With a keyring the id comes from it, and an `arca`
   attribute that disagrees is refused. Unknown attributes and
   elements are refused by name; `opus` must be an existing
   directory; a keyring file that exists must be a regular file with
   no group or other bits.
3. `status` and `verify` take an optional REPLICA, for a machine that
   does not hold the live volumen. `verify REPLICA -acta` is misuse
   (there is nothing to compare with).
4. `snapshot` seals first, then takes the snapshot: restore ignores a
   snapshot that is beyond the end of the stream. When the sealing run
   itself took the first snapshot, no second one is taken. A snapshot
   with nothing new since the last one prints `imago 0`.
5. `restore` without a keyring file reads the phrase. If the profile
   names a keyring path and the phrase opened the HIGHEST keyring
   version, the keyring file is written (0600), so the rebuilt server
   can seal again. If the phrase opened an older version, a warning
   is printed and no file is written (the ring may lack newer
   masters).
6. `restore` prints a warning that tables outside the acts (devices,
   members, push tokens) come back as of the snapshot used. This says
   the gap found in T9; it does not close it.
7. Lock: `<volumen>.arca.sera`, taken without waiting, for `seal` and
   `snapshot`. Held by another run = that volumen fails with exit 1,
   the others go on. No lock file is made next to a volumen that does
   not exist.
8. A failure line names the volumen by the last part of its path
   until its replica id is known, and any word of the reason that
   contains `/.rhubarb/` is replaced by `(via celata)`.
9. The phrase: `init` and `phrase` print the result line and then one
   line `phrasis ...` on standard output; the buffers are zeroed
   after. `rotate` always reads it from standard input, `restore` only
   when the keyring file is absent. On a terminal it is typed with
   echo on (no termios here).
10. Smoke script: the plan wanted everything under a prefix
    `arca-fumus/<random>/`. The bucket layout has no prefix; its top
    is the arca's id. The script makes a NEW arca, so its random id
    is the prefix. It takes the horreum profile and the bucket name,
    builds its scratch volumen with `bin/plastica condere`, and
    compares acts and blob hashes with the `sqlite3` command if it is
    there.
11. New house word `profilum` in `oratio/glossarium.stml`.

**Not tested.** `tools/arca.c` itself: argument parsing, reading the
phrase from standard input, the two profile paths. Checked by hand
only: no arguments, a wrong argument count, `verify REPLICA -acta`
and a missing profile each exit 2. The binary against a real bucket
waits for the smoke run. A real provider's refusal of a conditional
PUT (the tests allow everything on the fake one).

**TDD.** The test file was written first and failed at link. It then
passed on the first run of the implementation, so the plants below
are what shows the tests bite.

**Plants (22, all red in the end).** Profile: mode check off, unknown
attribute allowed, unknown element allowed, `opus` unchecked, `~/`
without a home. Lines: path not hidden, `imago` always 0, negative
age. Commands: wrong lock name, no local record, snapshot without a
snapshot, a failing volumen not changing the exit code, keyring
written from an older version, keyring never written, empty phrase
let through, findings not changing the exit code, `REPLICA -acta`
not misuse, acts not compared, `init` with an arca already named, two
different arca ids accepted, the restore warning missing, a missing
volumen opened. One did not compile at first (rewritten, red). Two
were green at first: the missing volumen (a lock file was left next
to nothing; a check added) and the empty phrase (refused either way,
only the wording differed; the wording is now pinned).


## 2026-12-02 — after the whole-branch review

`restore` takes `-sine-imagine` (segments only; printed as advice when a
restore is refused because of a snapshot). `verify` over the profile's
volumes reports when the live volume's incarnation is not the bucket's
newest. The keyring warning names the object. Full account, rulings
and deferred minors: lib/arca.worklog.md, entry of the same date.
