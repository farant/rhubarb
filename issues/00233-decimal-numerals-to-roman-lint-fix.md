<!-- issue 00233 | source: tabularium 01M3GE00CEGFWQADETXR75QCHQ | written 2026-12-15 -->
# Decimal numerals -> canonical Roman form: an examen lint plus a silva-based fix

slug: decimal-numerals-to-roman-lint-fix
tabularium id: 01M3GE00CEGFWQADETXR75QCHQ
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-27   last event: 2026-09-27
tags: numerus_romanus, latina.h, formator, examen
within: formator (region)
blocked by / blocks / follows / relates to: born of (natum-de):
  "Lint numeralium: NUMERALE_NUDUM (Roman consistency) + MAGICUS_NUDUS
  (magic numbers to be named)" (parked work, parcatum = parked)

## Description
Title as filed: decimal numbers -> canonical Roman form: an examen
[checker] lint + a silva [parser] fix (the vinculum as '* M', the M and
MXXIV families).

Fran's idea 2026-09-26. latina.h will have all the numbers 0-3999 (the
plan is there: numerus_romanus_scribere + numerus_romanus_exprimere
[write / express a Roman numeral], a generated section under the
generated gate). From this: examen adds a lint 'numerus decimalis ubi
forma Romana exstat' [a decimal number where a Roman form exists] with
a fix that formator/emendare [the formatter / fixer] applies - by
silva's tree, not by text.

CANONICAL FORM (agreed): n < 4000 -> the macro itself (CVI); n >= 4000:
an exact multiple of MXXIV [1024] -> 'k * MXXIV' (4096 -> IV * MXXIV,
65536 -> LXIV * MXXIV; binary intent kept), otherwise thousands as a
Roman vinculum -> 'k * M + r' (4000 -> IV * M, 1000000 -> M * M). The
house already has the idiom: 279 products of numerals in the tree
(M * M 50, LXIV * M 28, MMMMXCVI * CCLVI 15...).

RULES: only digits written by the author; an existing expression of
numerals (XVI * MMMMXCVI) is NEVER rewritten - it is the author's
factorization. Parentheses where precedence requires
(x / 4096 -> x / (IV * MXXIV)) - hence silva, not sed. Types: a decimal
literal becomes long when large, a product of ints wraps (UB) - large
values (i64) need a cast; suffixes U/L -> a cast. Exempt: hex/octal
(bit patterns), float, character, #include/#line, stringification '#',
DATA TABLES (~170k multi-digit literals in lib/include - unicode /
entity / generated tables) - a path policy like vendor exclusions.
Inverse: legatus hover 'IV * MXXIV = 4096'.

Signed: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: numeri decimales -> forma canonica Romana: lint examinis + emendatio silvae (vinculum ut '* M', familiae M et MXXIV)

corpus: Idea Frani 2026-09-26. latina.h numeros 0-3999 omnes habebit (planum ibidem: numerus_romanus_scribere + numerus_romanus_exprimere, sectio generata sub porta generata). Hinc: examen lintem addit 'numerus decimalis ubi forma Romana exstat' cum emendatione quam formator/emendare applicat - arbore silvae, non textu.

FORMA CANONICA (consensa): n < 4000 -> macrum ipsum (CVI); n >= 4000: multiplum exactum MXXIV -> 'k * MXXIV' (4096 -> IV * MXXIV, 65536 -> LXIV * MXXIV; intentio binaria servatur), aliter milia ut vinculum Romanum -> 'k * M + r' (4000 -> IV * M, 1000000 -> M * M). Domus iam idioma habet: 279 producta numerorum in arbore (M * M 50, LXIV * M 28, MMMMXCVI * CCLVI 15...).

LEGES: solum digiti ab auctore scripti; expressio numerorum exsistens (XVI * MMMMXCVI) NUMQUAM rescribitur - factorizatio auctoris est. Parentheses ubi praecedentia poscit (x / 4096 -> x / (IV * MXXIV)) - ideo silva, non sed. Typi: litterale decimale ad long transit, productum int involvitur (UB) - valores magni (i64) iactum poscunt; suffixa U/L -> iactus. Exempta: hex/octal (figurae bitorum), float, character, #include/#line, stringificatio '#', TABULAE DATORUM (~170k litteralia multi-digitorum in lib/include - tabulae unicode/entitatum/generatae) - politica viarum ut exclusiones venditorum. Inversum: hover legatorum 'IV * MXXIV = 4096'.

## Audit (2026-12-15)
verdict: still valid
evidence: the prerequisite is in place: include/latina.h:52-53 says it
  holds every numeral 0-MMMCMXCIX and :4057 defines MMMCMXCIX 3999.
  The lint itself is not: no 'numerus decimalis ubi forma Romana
  exstat' or NUMERALE_NUDUM code found in silva/ or tools/ (the only
  'numerus decimalis' hit, silva/instrumenta/principalia/ambigua.c:80,
  is unrelated).
suggest: keep
