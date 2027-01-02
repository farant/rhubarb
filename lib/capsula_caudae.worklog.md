# capsula_caudae worklog

## 2027-01-01 - could the games carry their assets inside the program?

Only looked into, nothing built. Two ways exist today:

- `capsula`: files become C byte arrays, compiled in. About 5 bytes of C
  source per byte of asset or more (4.6 MB of text made a 12.8 MB source
  file), so it suits text and small files, not hundreds of MB.
- `capsula_caudae`: a blob is appended to the finished program. No
  compile cost, and each file is read from disk only when asked for, so
  memory use stays as it is now.

For the games the second is the right one, once:

1. issue 00791 is fixed (ten fixed section names, one folder level, no
   check for a blob that is already there, and on a Mac appending breaks
   the code signature: append first, sign after);
2. `bibliotheca_rerum_invenire` and its roughly twenty callers can take
   bytes as well as a path. They open files by path today;
3. a folder on disk still wins over the blob, so an asset can be changed
   without a rebuild during development;
4. `mundus.volumen` (SQLite, 36 MB, opened as a real file) is copied out
   or stays beside the program.

Size: sounds cut to the part the overworld uses and stored as QOA are
about 20 MB instead of 648 MB, so a single file would be roughly 100 MB,
most of it other things than sound.

The phone apps gain nothing: their bundle is already one signed package
with a folder inside.

Licences: the sheep recording must not be redistributed, and ranae and
glacies_ramorum need a credit (CC BY 4.0). A program that carries the
sounds is a redistribution.
