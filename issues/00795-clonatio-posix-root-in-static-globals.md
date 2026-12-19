<!-- issue 00795 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# clonatio_posix keeps the destination root in file-static globals, so concurrent clones interfere

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/clonatio_posix.c (copy-on-write clone, Linux/POSIX variant)
platforms: Linux and other POSIX (the macOS variant is one clonefile call)
found by: inventory/out/L04.md, section clonatio, Notes (hazard)

## What is wrong

To avoid copying the destination into itself when it lies inside the
source, the POSIX walk records the destination root's device and inode
in three file-static variables, set on first directory creation and
reset at the start of each `clonatio_facere`. Two clones running at
once on different threads overwrite each other's root, so one may
descend into its own destination or skip a directory that is not its
root.

## Where

- `lib/clonatio_posix.c:38-40` `hic_manens b32   radix_nota = FALSUM;` / `hic_manens dev_t radix_area;` / `hic_manens ino_t radix_numerus;`
- `lib/clonatio_posix.c:251-255` set inside `_directorium_copiare`
- `lib/clonatio_posix.c:376` `radix_nota = FALSUM;` in `clonatio_facere`

## Why it matters

Today the only user is tools/clonare (bin/clonare), one process at a
time, so nothing fails now; the header does not say the function is
not thread-safe, and the commit machinery's snapshots are the kind of
work that gets parallelised.

## Suggested fix

Pass the root identity down the recursion in a small context struct
instead of statics (the recursion already passes several arguments),
or at least state in clonatio.h that the POSIX variant is not
reentrant.

## How to verify

Read-through after the change: no `hic_manens` variable left in
lib/clonatio_posix.c; probatio_clonatio still passes on Linux.
