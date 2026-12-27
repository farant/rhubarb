# strata worklog

## 2026-12-26 - the layer check (step 2 of the Ginger Ale engine plan)

strata.stml gives every engine module a layer; ./tools/strata.sh reads
the real #include lines and names each one that breaks a rule.

Reused: UnitatesSutura with unitates_sutura_arboris (file list from git,
file reading; tests give files in memory) and the STML reader. Not
reused: the include extractor of aedilis_silva. It follows the #ifdef
branches of the machine it runs on and asks clang about .m files, so on
any one machine it misses the other platforms' includes. The scanner
here is lexical and sees them all; it also counts `#if 0`.

Choices:

- General libraries are listed by name in the layer systema, and their
  own includes are checked too. The cost is one word when the engine
  starts using another general library. The alternative, treating every
  unknown module as a general library, would let a new kit module pass
  without a place.
- `<chorda.h>` finds the house header through -Iinclude, so an angle
  include counts when include/ or lib/ holds that name.
- Only a module some declared module includes has to be declared. A new
  file nobody includes yet is not reported.
- Shader sources (lib/umbratores/*.umbrator) and links made by
  `<aedilis obiectum=>` or a hand-written extern are not seen.

Exceptions on the first day: genitores -> genitor_turris (step 8) and
mundus_ostia -> scaena_repositorium (no step yet).

Two pairs of kits include each other, which the rules allow once both
name the other: terrenum with gramen, genitor with granitum.

Measured on 304 files, 910 includes: 0.1 s on Linux, 1.3 s on Windows.

## 2026-12-27: no exceptions left

The generator index (`genitores`) is now a value that each game owns
and fills. `genitores_ordinarii` adds the house set; it is a separate
module so that including the index does not link every generator. The
walker adds `genitor_turris` itself, so the castle code is no longer
reachable from the supply layer. `arboretum` calls the generators it
grows by name and needs no index.

## 2026-12-27 - the module overview is checked against the declaration

`<stratum conspectus="docs/ginger-ale.md">` makes the judge read that
page. Every module of the layer must stand there once, under its own
layer and family, and the example may only call functions named in the
module's header. The page is written by hand (the purposes are English
sentences); only its structure and names are judged, not the number of
arguments.
