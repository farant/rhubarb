# ambulator_defectus worklog

## 2026-12-28 why it exists, and what it found

Fran saw a character disappear after a character change, and invisible
trees. The renderer's registry (`statua_pictrix`) held 1024 models. A
full registry refuses new models and the placed copies are skipped
without a word; only the exit report counted them, for the last frame.

Measured with this log before the fix (seed 7, `-vestita -orbis 256`):
one season needs 920 to 995 models. The tree models of an earlier season stay
registered after a season change, so two changes filled the table: 363
of 2783 placed trees, 4 castle parts and a far tile were not drawn.
A character change releases everything and registers again in index
order, the character LAST, so a scene that needs more than the limit
loses exactly the character (shown with the limit lowered to 900:
the log then says "statua personae parata non est").

Fix: 4096 models and textures, and a pointer hash in place of the
linear search. The season's old trees still stay registered; that is
bounded (four seasons of forms).

Design: the module only decides when a line is due, so the caller
builds the context text only then. The character counts as absent after
500 ms, because the fight blinks it for a few steps after a wound.
