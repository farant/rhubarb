<!-- issue 00088 | source: tabularium 01KYR4AS0NDZSCW6GN8WQNRM88 | written 2026-12-15 -->
# legati: a usage meter + a context tool (the real unit of a question = a seam, not a symbol)

slug: legatus-usage-meter-and-context-tool
tabularium id: 01KYR4AS0NDZSCW6GN8WQNRM88
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-29   last event: 2026-07-30
tags: legatus, mcp, instrumenta, ergonomia, visio
within: none
blocked by / blocks / follows / relates to: none
other fields: {"signatura": "Fable 5"}

## Description

A brainstorm with Fran 2026-07-29 (after an honest debrief: a five-arc session - renovare 3x, corpus 1x for demonstration's sake, the rest 0; tabularium/forum meanwhile constantly). DIAGNOSIS: tools are used when they are EXCLUSIVE - tabularium has the only interface, legatus [the language-server agent] competes on every question with a shell twin (corpus/emitte.sh, callers/nexus.sh, includes/aedilis) and modest edges (warmth, CAUTION, exact limits) do not beat reflex. REFRAME: legatus's MCP surface = the prototype of solarium's question API; non-use = market research, the finding = the unit offered (one symbol) does not match the unit consumed (A SEAM: function + comment + nearest callees + callers). ORDER: (1) a usage meter in the resident - a counter per tool, its own census (measurement before design, house doctrine); (2) a 'contextus' [context] tool {titulus} = body + callee signatures in one jump + a list of callers - the first question with tabularium-grade exclusivity, and a dry test of solarium's 'open a function' view; (3) if the meter stays cold after (2): accept LSP + diagnostics + renovare as the core, point questions = the substrate for solarium. NOT to do: forced usage rituals (the memory-tell written today is enough for the habit side).

## Notes

- 2026-07-29: A REFRAME from Fran (same conversation): not discipline but DISCOVERY - each fresh session must learn the capabilities; after first use, use follows. Two house precedents already prove it: the forum contract (NOVA -> ab_lecto in warm-up = a first contact FORCED by ritual, use flows from there) and step 6 of the silva protocol (warm up the bench - real output builds what an index does not) which never contained legatus's MCP tools. REMEDY WRITTEN: silva/CLAUDE.md step 6 now mandates ONE legatus call (corpus on a symbol near the work) with a measured anecdote (a 110-line window truncated function 8487/8558 + omitted the comment - invisibly); the bench law in MEMORY.md renewed (LOAD + CALL ONCE). The usage meter (order 1) now also serves Fran's hypothesis to be tested: use-after-first-contact within sessions.
- 2026-07-29: A LIVE SHAKEDOWN of 5 tools (Fran suggested, same conversation): HIGH quality - 5 calls for ~10 greps with better answers. Real payoffs: callers of _tolera_absorbere = the COMPLETE map of the emission gates of 14 codes in one jump; includes of fasti.h = the reverse closure of 127 TUs (from 5 before the stampings - the adoption toll now MEASURED, the bundling law quantified). Roughnesses found: (1) corpus on typedef'd structs reports an extent of ONE line (1493-1493 for 12 lines) - the text is right, the metadata lies; (2) symbolum COUNTS uses per file but gives no lines (the twin nexus.sh gives lines - the resident should match its twin); (3) callers in index order - ordering by number of calls would read better. Verdict: the problem was never quality, only discovery.
- 2026-07-30: THE NEXT DOOR (Fran, before compaction 2026-07-29): perhaps the shakedown's small items first - (1) corpus extent of typedef'd structs one line (metadata lies, text right); (2) symbolum should give lines of uses (the twin nexus.sh gives them); (3) callers ordered by number of calls. After the small items: the usage meter + context in the order in the ticket's body. Machine seat = officina/instrumenta/legatus.c (nexus_ordines.h/c shared with nexus.sh for rows).
- 2026-07-30: A candidate SMALL ITEM IV (warm-up 2026-07-30): symbolum/corpus on an unknown title ('legatus_tractare' - a guess) offered NO closest matches, although the doctrine promises 'closest matches if the title is unknown'. Perhaps the distance threshold is too tight - a reasonable guess (right prefix + wrong word) deserves help. The shell twin nexus.sh -similis 'legatus' at once gave 10 names (legatus_currere was the one sought). The same seat as small items I-III.
- 2026-07-30: SMALL ITEMS IN PROGRESS (2026-07-30): four fixes written. (I) the extent lie read at the root - _extenta_ex_semantica took bytes from the ascended ROOT, lines from the DECLARATOR; a single-declaration typedef lied with one line (the earlier patch 01KXS3EXS6 had already fixed the two-declaration case). Lines now follow the root like the bytes. (II) symbolum gives lines of uses, in the twin nexus.sh's form ('via (34): 12 88 ...', 8 per file). (III) callers in descending order of calls (stable insertion). (IV) similitudo_optima_decurtata promoted into the LIBRARY - the rule of two fired (hand-written loops in emitte+nexus, legatus the third); three consumers migrated. Gates: legatus 320/320 first run, similitudo + root 108/108 FULL; emitte live ('dynamicvm' -> perhaps dynamicum); silva + amalgama run.
- 2026-07-30: SMALL ITEMS SHIPPED (2026-07-30): four proven LIVE through the resident that refreshed ITSELF - LegatusOrdo 59-69 (true extent), symbolum gives lines (the index already carried the same day's edits!), callers 3,2,2,2,1 descending, legatus_tractare receives closest matches. A NAMED FINDING: greedy truncation stops at the first fruitful level - LEGATUS_* macros ('legatus_t') win, legatus_currere ('legatus_' one level deeper) never appears. Faithful to the twins (the promotion changed nothing); the nameable improvement = a merge across levels with case/length penalties = similitudo v2, NOT this arc. MEASURED: a forced -plenus RADIX_FONTES never fired - similitudo is in the nexus CLI, not in the sweep tool; incremental fix 0s. All gates: legatus 320/320 first run, root 108/108 FULL 144.9s, silva + amalgama (host 78/78) green. REMAINING in the ticket: usage meter + context.
- 2026-07-30: STEP 6 REFINED (9eaf300, after the small items): one call remains, but directed at a TYPE (corpus on structs = a capability the earlier training does not predict - this very thing grew the small-items arc), named examples PROVEN BY READING (corpus chorda [extent 11-14 true - today's fix visible there!] / SilvaMacroVista [field comments] / callers of _tolera_absorbere / symbolum similitudo_optima), and the failure path codified as a second lesson (truncated closest matches + nexus -similis). The next non-legatus session = a real experiment for the discovery hypothesis; the usage meter (order 1) is its instrument.
- 2026-07-30: MERGE ACROSS LEVELS SHIPPED (30046fb, same day): the named finding from the small items now fixed. A manual measurement against the real weights (currere@8=80 > macro@9=67; macro@8=73 > @9!) collapsed the plan: a truncation penalty NOT needed (case/gap penalties suffice), and 'merged levels' = ONE walk per candidate (the cumulative score at k == punctare(prefix_k) exactly) - cost = optimal, faster than the old loop. _ambulare is a shared body for punctare+decurtatae (divergence impossible). LIVE through three consumers: emitte 3 ordered suggestions (was 1), nexus + the self-refreshed resident 'legatus_tractare' -> legatus_currere FIRST - a one-day circle closed (the morning warm-up's failure now answers correctly). All gates green, pins 80/73 computed by hand on the first run.

## Original (Latin)

titulus: legati: metrum usus + instrumentum contextus (unitas quaestionis vera = sutura, non symbolum)

corpus:

Brainstorm cum Fran 2026-07-29 (post debrief honestum: sessio quinque arcuum - renovare 3x, corpus 1x demonstrationis causa, cetera 0; tabularii/fori interim constanter). DIAGNOSIS: instrumenta adhibentur cum EXCLUSIVA sunt - tabularii interfaciem unicam habet, legati in quavis quaestione cum gemino conchae certat (corpus/emitte.sh, vocantes/nexus.sh, inclusiones/aedilis) et acies modicae (calor, CAUTIO, fines exacti) reflexum non vincunt. REFRAME: superficies MCP legati = prototypus API quaestionum solarii; non-usus = investigatio mercatus, inventum = unitas oblata (symbolum unum) unitati consumptae (SUTURA: functio + commentarium + vocata proxima + vocantes) non congruit. ORDO: (1) metrum usus in residente - numerator per instrumentum, census proprius (mensura ante consilium, doctrina domus); (2) instrumentum 'contextus' {titulus} = corpus + signaturae vocatarum uno saltu + lista vocantium - quaestio prima cum exclusivitate gradus tabularii, et probatio sicca visus solarii 'functionem aperire'; (3) si metrum post (2) frigidum manet: acceptare LSP + diagnostica + renovare ut nucleum, quaestiones punctuales = substratum pro solario. NON facere: rituales usus coacti (memoria-tell hodie scripta sufficit lateri habitus).

## Audit (2026-12-15)

verdict: partly done
evidence: the small items from the shakedown are recorded as shipped
  in the notes (2026-07-30). The two items the ticket still names as
  remaining are not present in officina/instrumenta/legatus.c: the
  MCP tool dispatch (_mcp_toolscall_tractare, line 8004) offers
  diagnostica, symbolum, vocantes, vocata, inclusiones, corpus,
  caput, quaestio, tacere and renovare, with no 'contextus' tool; no
  per-tool usage counter was found (searched for usus/census/metrum
  style counters). Two tools not in the ticket have been added since:
  'caput' (a file summary, line 5532) and 'quaestio' (named queries).
suggest: rewrite (narrow to the usage meter and the contextus tool)
