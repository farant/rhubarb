<!-- issue 00830 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# Libraries and tools in use have no page in docs/bibliothecae (CLASS)

status: open
evidence level: read (partly (page absence checked on disk for every lib/ name listed and for a sample of the others, 2026-12-15 at dd41b2c2e; nothing run))
severity: low
confidence: sure
area: docs/bibliothecae (and the ledger inventory the pages are generated from)
platforms: all
found by: inventory/out/D01-D17 and L01-L22, the `files:` line of each section ("no doc page"); first raised for D04 (officina) and D06 (oratio)

## What is wrong
`docs/bibliothecae/` holds 273 pages, one per library, generated from
the ledger inventory "bibliothecae (include)" (each page says "edit the
inventory, not this page"). Whole provinces have no page at all:
officina (the C89 toolchain: IR, interpreter, native backend, debugger,
LSP/MCP server), oratio (the prose parser and Latin/English word
classifier), the silva instrumenta, crusta, briar, materia, gesta,
tessera, and about 280 units of lib/ itself. For officina and oratio
the only description is a paragraph on `provinciae.html` and their
CLAUDE.md files (oratio's is a 79 KB tranche log).

One name collision makes it worse: `docs/bibliothecae/cursor.html` is
lib/cursor.c (the mouse pointer); officina's `cursor` (the corpus sweep
and its 229-suite gate) has no page, so a search for it lands on the
wrong library.

## Where
Units with no page, by inventory file (counts are sections whose
`files:` line says "no doc page"; D03's entries are test groups and are
left out, as are D05's archived tools; D12, D13 and D17 were not
matched by this count and were not checked). Total about 494.

- D01.md (D01: silva, first third (fontes, amalgam, first dev-time
  tools)), 42: silva_token; silva_lexema; silva_nodus;
  silva_registrum; silva_contextus; silva_expandere; silva_conditio;
  silva_tabulae; silva_tabulae_c89 / silva_tabulae_sceleti /
  silva_tabulae_imparilis (generated); silva_glr; silva_commissio;
  silva_parsare; silva_scribere; silva_arbor; silva_frons;
  silva_annotationes; silva_quaestio; silva_quaestiones; silva_forma;
  silva_c89_oraculum; silva_c89_semantica; silva_c89_fluxus;
  silva_c89_fluxus_datorum; silva_latina_datum (generated);
  silva_lexicon_c89 (generated); silva_limes_posix; systema_c89 /
  systema_posix; amalgama (silva.c / silva.h); nexus_ordines;
  amalgamator; ambigua; arbor (tool); auspex; censor; computus;
  conflator; differre; emendare; emitte; examen; formator; generator
- D02.md (D02: silva, second third (instrumenta libraries, read-bench
  programs, test harness)), 30: silva_generare; silva_coquere;
  silva_canon_coquere; silva_amalgama; silva_unitates; silva_differre;
  silva_formator; silva_conflatio; silva_lexicon; silva_iudicium;
  silva_emendatio; silva_computus; haruspex; hospes; identitates;
  impressor; infidelis; latina_datum; lexema_mensura; lustrum; nexus;
  nexus_percursus; origo; percursus; quaestio; renominare; selecta;
  transformare; probationes/apparatus; silva tests in this third
- D04.md (D04: officina (the toolchain), feature inventory), 27:
  officina (amalgam: officina.h + officina.c); medulla;
  medulla_textus; medulla_fluxus; demissio; regio; conexio; machinula;
  indicium; dorsum; effugium; bibliothecae; praeparator; compendium;
  sessio; colloquium; legatus; sonda; vindex_onerator; vindex_visum;
  vindex; cursor; captare; fusor; interpretare; census_nativus;
  auspex_posix and auspex_android
- D06.md (D06: oratio/ (the prose parser and word classifier)), 23:
  oratio_lexicon; oratio_lexema; oratio_arbor; oratio_forma;
  oratio_sententiae; oratio_registrum (with oratio_registrum_coctum
  and grammatica/oratio.registrum.stml); oratio_stml (with
  grammatica/oratio.canon); oratio_computus; oratio_vocabularium
  (WORDS coction); oratio_vocabularium_la; oratio_glossarium (with
  glossarium.stml and grammatica/glossarium.canon);
  oratio_vocabularium_en; oratio_vocabularia; oratio_partes_la;
  oratio_partes_en; oratio_partes; oratio_clausula; oratio_resolutio
  (with partes/resolutio.stml); oratio_oraculum; oratio_reticulum;
  oratio_vocabula; Instruments (oratio/*.sh and instrumenta/*.c);
  census/ (python measurement harness)
- D07.md (D07: crusta (the bash parser and script-effects analyser)),
  14: crusta_registrum (registry, dialect tables, grammar
  declaration); crusta_lexicon (token kinds for materia);
  crusta_lector (lexer); crusta_arbor (tree builder);
  crusta_arithmetica (arithmetic precedence machine and evaluator);
  crusta_coctum (bash normal form, "cooked view"); crusta_diagnostica
  (derived diagnostics and their cross-check); crusta_facies
  (diagnostics face: one call for all findings); crusta_effectus
  (script effects summary); crusta_exempla (Oils-format case reader,
  FreeBSD manifest); crusta_oraculum (bash oracle case list and
  goldens); crusta_computus (memory and time benchmark); lintrum
  (shell lint rules); arbor tool (`instrumenta/arbor.c`, `arbor.sh`)
- D08.md (D08: gesta (the house record: event store, MCP server,
  daemon, cold path)), 6: gesta; gesta_inventarium; gesta_expeditio;
  annales_sedes; tabularium (the MCP server machine); frigida
- D09.md (D09: tessera and ludus_tessera), 7: tessera; tessera
  amalgam; folium; effigies; musivum; spectaculum; ludus_tessera
- D10.md (D10: materia (the general syntax-tree substrate)), 16:
  materia_token; materia_nodus; materia_lexicon; materia_registrum;
  materia_diagnosticum; materia_arbor; materia_scribere;
  materia_annotationes; materia_diagnostica; materia_excusatio;
  materia_exemplaria; materia_sedes; materia_pictor; materia_coctor;
  coctor (instrument) and coquere.sh; oraculum_silvae (frozen silva
  oracle)
- D11.md (D11: briar/ (feature inventory, 2026-12-15)), 21:
  briar_registrum; briar_lexicon; briar_lexema; briar_arbor;
  briar_stml; briar_proiectio; briar_nexus; briar_contextus;
  briar_silva; briar_plagulae; briar_fabrica; briar_amalgama;
  briar_facies; briar_symbolum; briar_fasciculum; briar_imperium;
  briar_bibliotheca; briar_dialectus; briar_mutationes;
  briar_computus; instrumenta and scripts (arbor.sh, fabrica.sh,
  computus.sh)
- D14.md (D14: apps/, saltuarius/, oracula/, instrumenta/, bin/), 20:
  admonitiones; aetherophonum; antiphonale; calendarium; chronica;
  colloquia; indagatio; lector; mundus; navigator; negotia;
  nomenclator; psalterium; sancti; scaena; statuae; volantes;
  exemplar; quaestio; saltuarius
- D15.md (D15: tools, first half (aedilis .. graphis)), 8:
  aemulator_esctest; aerarium; apns; arca; auditio; communio;
  ferramenta; graphis
- D16.md (D16: tools, second half (gutenberg_census .. xar_mensura)),
  1: horreum
- L01.md (Feature inventory, unit L01 (acordum .. arca_instrumentum)),
  18: acordum; admissio; admonitiones; admonitiones_visus;
  admonitiones_volantes; adumbratio; aead; aerarium;
  aerarium_instrumentum; aetherophonum; agenda; antiphonale; apns;
  apns_mittens; arca; arca_anulus; arca_forma; arca_instrumentum
- L02.md (Feature inventory, unit L02 (rhubarb main dd41b2c2e,
  2026-12-15)), 15: arca_phrasis; arca_segmentum; arca_situla;
  arca_verba; arca_volumen; argon2id; articulus; atomus; auditus;
  auris; auris_pictura; auris_relatio; auscultatio; biblia_dr; blake2b
- L03.md (Feature inventory, unit L03 (rhubarb main dd41b2c2e,
  2026-12-15)), 9: canalis; cantor; cantuale; cantuale_infixum;
  cantus; carmen; carmina_infixum; cellae; censura
- L04.md (Feature inventory, unit L04 (chorda_aedificator .. concha)),
  19: chronica; chronica_eventus; chronica_fontes; chronica_nomina;
  circulus; cives; claviatura; codex; codificator_a64; colloquia;
  colloquia_visus; comitatus; communio; communio_applicatio;
  communio_cliens; communio_forma; communio_servus; concentus;
  concentus_auditus
- L05.md (Feature inventory, unit L05), 12: conllu; consilium;
  conspectus; conspectus_canon; conspectus_dies; conspectus_infixa;
  contractio; credentialia; crustula; custodia; dependentia;
  dithering_exemplaria
- L06.md (Feature inventory, unit L06), 12:
  dithering_exemplaria_fontes; dithering_exemplaria_tabulae;
  dithering_exemplaria_velox; dithering_ordinatum; diurna; elenchus;
  emendatio; entitas_repositorium_impl; epistula; explicatio;
  fabrica_declarationes; fabrica_genera
- L07.md (Feature inventory, unit L07 (fabrica_gradus .. fractio)),
  12: fasti_fontes; fenestra_textus; ferramenta; fiducia;
  fiducia_catena; fiducia_der; fiducia_diffisa;
  fiducia_diffisa_tabula; fons_8x16; fortuita; fossa; fourier
- L08.md (Feature inventory, unit L08 (2026-12-15)), 15: functio;
  gabc; gabc_carmen; gabc_compositio; gabc_pictura; gabc_visus;
  graphis; graphis_lumen; graphis_specimen; harmonia; hora_hybrida;
  horologium_instrumentum; horreum; horreum_cliens; horreum_probatio
- L09.md (Feature inventory, unit L09 (rhubarb main dd41b2c2e,
  2026-12-15)), 17: horreum_vocatio; hpack; hpack_huffman; http2;
  http2_forma; http2_nexus; http_vocatio; ianua; imago_deminutio;
  imago_exif; imago_forma; imago_jpeg; imago_orientatio;
  imago_photographica; imago_png_lector; imago_profilum;
  imago_profilum_tabulae
- L10.md (Feature inventory, unit L10 (2026-12-15)), 8: indagatio;
  indagatio_genera; indagatio_visus; infixum_instrumentum;
  interpolatio; invitationes; json_instrumentum; kalendarium
- L11.md (Feature inventory, unit L11 (rhubarb main dd41b2c2e,
  2026-12-15)), 4: lector; lector_bibliotheca; lector_paginae;
  mcp_servus
- L12.md (Unit L12: feature inventory (rhubarb main dd41b2c2e,
  2026-12-15)), 34: mcp_servus_canalis; mcp_servus_http;
  membrum__album; membrum__charta; membrum__delectus;
  membrum__elenchi; membrum__praecepta; membrum__prompta;
  memoria_exsecutabilis; memoria_processus; mensura_contextus;
  mensura_quaestio; mixtura; moderamen; moderamen_fons;
  moderamen_fons_forma; moderamen_fons_xinput; moderamen_instrumentum;
  moderamen_introitus; moderamen_sedes; moderamen_stml;
  moderamen_zona; multipartita; multiplexor; mundus; mundus_latus;
  mundus_locus; mundus_mappa; mundus_ostia; mundus_pictura;
  mundus_solum; musicxml; musicxml_carmen; musicxml_ordo
- L13.md (Feature inventory, unit L13 (natura .. norma_inferre)), 10:
  navigator; navigator_bibliotheca; navigator_paginae;
  navigator_petitio; negotia; negotia_visus; nervus; neumae_ductae;
  nomenclator; nomina
- L14.md (Feature inventory, unit L14 (2026-12-15)), 9:
  nundinae_apple; oceanus; organa_infixa; partitura; pecunia;
  pecunia_monetae; pensa; personae; pictor_communio
- L15.md (Feature inventory, unit L15 (2026-12-15)), 6: plastica;
  plastica_membrum; plastica_motus; plastica_specimen;
  plastica_textura; plexus
- L16.md (Feature inventory, unit L16 (postulata_* to radices)), 17:
  postulata_android; postulata_atomica; postulata_ios;
  postulata_macos; postulata_neon; praeconium; praeconium_cantus;
  psalmodia; psalmodia_tabula; psalterium; psalterium_infixum; pulsus;
  pulsus_forma; pulsus_missio; quaestio; r2_gubernatio;
  r2_instrumentum
- L17.md (Feature inventory, unit L17 (radices_interna ..
  scriba_applicatio)), 13: recensio_carminis; recursus; reticulum;
  rivus_eventuum; rubrica; sancti; sancti_canon; sancti_visus;
  sanctorale; sarcina; scaena; scaena_latus; scaena_repositorium
- L18.md (Feature inventory, unit L18 (scriba_componentia ..
  sputnik_interpres)), 8: secretum; semita; sigillum_instrumentum;
  signatura_aws; sonitus; sonoritas; sonus; sonus_wav
- L19.md (Feature inventory, unit L19), 11: statua; statua_glb;
  statua_glb_scriptor; statua_iunctio; statua_pictura; statuae;
  statuae_quadrum; statuae_repositorium; status_instrumentum;
  stereometria; syllabae_latinae
- L20.md (Feature inventory, unit L20 (symbola ..
  tls_securetransport)), 16: tabula_monstratorum; tabula_nodorum_data;
  temperley; tessera_es256; testa; testa_android; testa_cursus;
  testa_initus; tibia; tintinnabulum; tls13; tls13_clavis;
  tls13_nuntii; tls13_recordum; tls_bearssl; tls_securetransport
- L21.md (Feature inventory, unit L21 (rhubarb main dd41b2c2e,
  2026-12-15)), 10: tls_tls13; toni_psalmorum_infixum; tonus;
  unitates; unitates_arboris; veredarius; veredarius_domesticus;
  vicipaedia; vicus_quaestio; vicus_quaestio_interna
- L22.md (Feature inventory, unit L22 (rhubarb main dd41b2c2e,
  2026-12-15)), 4: vicus_quaestio_porta; vicus_sonus;
  vicus_sonus_auditus; vicus_sonus_porta

## Why it matters
The pages are the house's map for people and agents. Units without one
are found only by reading code or long CLAUDE.md logs, and several of
these (legatus, machinula, tabularium, oratio_vocabula, the tls13 and
arca families) are in daily use.

## Suggested fix
Extend the ledger inventory to the provinces outside lib/ (officina,
oratio, silva instrumenta, crusta, briar, materia, gesta, tessera) and
add rows for the missing lib/ units; the feature inventories of
2026-12-15 (inventory/out/*.md) give a purpose line, files, state and
notes for every one and can seed the stubs. For same-named units in
different provinces, prefix the page name with the province
(`officina_cursor.html`) and cross-link from `cursor.html`.

## How to verify
For every name listed above, `test -e docs/bibliothecae/<name>.html`
(or its province-prefixed form) succeeds, and `index.html` lists it.

## Further instances

### From J10 (inventory/out/D07.md, D08.md, D09.md, D10.md)

Checked by `ls docs/bibliothecae` at dd41b2c2e: of these units only
`cliens_tabularii.html` (the TCP client in lib/) exists.

- crusta/ (D07): no page for any unit. `docs/bibliothecae/index.html:17`
  excludes it by policy ("projects with their own directory, such as
  toml, crusta, silva and tessera, are not listed"), so this is a
  policy question as much as a gap. Library units: crusta_registrum,
  crusta_lexicon, crusta_lector, crusta_arbor, crusta_arithmetica,
  crusta_coctum, crusta_diagnostica, crusta_facies, crusta_effectus,
  crusta_exempla, crusta_oraculum, crusta_computus; tools arbor,
  coctum, computus, oraculum, facies, effectus. Users: lib/portae.c,
  tools/diagnostica.c, tools/fabrica_portae.c, fabrica (effectus key).
- gesta/ (D08): no page for gesta (event store, 36 public functions),
  gesta_inventarium, gesta_expeditio, annales_sedes, tabularium (the
  MCP server machine, 15 tools), frigida, or the programs tabularium,
  tabulariumd, fori, nota_frigida. Users: lib/cliens_tabularii.c,
  apps/forum, pythonica/silva.py, commit hooks.
- tessera/ and ludus_tessera/ (D09): no page anywhere (nothing in
  docs/bibliothecae/ or docs/index.html mentions tessera; excluded by
  the same index.html policy). Units: tessera (cellula, opus, eventum,
  pons, pons_posix, pons_memoriae), the tessera amalgam (tessera.h for
  hosts outside rhubarb), folium_pagina, effigies_pictura,
  musivum_pictura, ludus_tessera (glue, pons, demissio). Users:
  saltuarius, officina/instrumenta/vindex_visum.h, apps/pictor,
  apps/scriba, apps/terminale, apps/vicus.
- materia/ (D10): only a paragraph in `docs/bibliothecae/provinciae.html`
  (anchored from index.html:29); no reference page for any of the 14
  modules (materia_token, _nodus, _lexicon, _registrum, _diagnosticum,
  _arbor, _scribere, _annotationes, _diagnostica, _excusatio,
  _exemplaria, _sedes, _pictor, _coctor; 92 public functions), though
  nine parsers and lib/quaestio.c, vicipaedia.c, musicxml.c, portae.c
  build on them.


From J02 (inventory/out/L04.md, L05.md, L06.md): the units listed under
Where for L04, L05 and L06 were re-checked at dd41b2c2e and are
confirmed; nothing to add. Also: diurna and emendatio are absent from
docs/index.html as well.

From J01 (inventory/out/L01.md, L02.md, L03.md; each checked with
`[ -f docs/bibliothecae/<name>.html ]` at dd41b2c2e). No page exists
for these libraries, all in use:
- L01: acordum, admissio, admonitiones, admonitiones_visus,
  admonitiones_volantes, adumbratio, aead, aerarium,
  aerarium_instrumentum, aetherophonum, agenda, antiphonale, apns,
  apns_mittens, arca, arca_anulus, arca_forma, arca_instrumentum
  (18 of 27; the inventory stresses the security code: admissio,
  aerarium, arca and its format and keyring, aead)
- L02: arca_phrasis, arca_segmentum, arca_situla, arca_verba,
  arca_volumen, argon2id, articulus, atomus, auditus, auris,
  auris_pictura, auris_relatio, auscultatio, blake2b (biblia_dr is
  data covered by biblia's page)
- L03: canalis, cantor, cantuale, cantuale_infixum, cantus, carmen,
  carmina_infixum, cellae, censura (the whole music stack; carmen.h
  and censura.h already read like specifications and could seed pages)

### From J06 (inventory/out/L16.md, L17.md, L18.md; each checked absent from docs/bibliothecae/ at dd41b2c2e)
- L16: postulata_android, postulata_atomica, postulata_ios, postulata_macos, postulata_neon (header-only compiler shims; postulata_posix has a page), praeconium, praeconium_cantus, psalmodia, psalmodia_tabula, psalterium, psalterium_infixum (generated), pulsus, pulsus_forma, pulsus_missio, quaestio, r2_gubernatio, r2_instrumentum
- L17: recensio_carminis, recursus, reticulum, rivus_eventuum, rubrica, sancti, sancti_canon (generated), sancti_visus, sanctorale (no header of its own; declared in calendarium_liturgicum.h), sarcina, scaena, scaena_latus, scaena_repositorium
- L18: secretum (a security boundary used by six modules), semita, sigillum_instrumentum, signatura_aws, sonitus, sonoritas, sonus, sonus_wav
- Headers already page-quality that could be lifted in (per the inventories): rete, reticulum, scaena, sancti_visus, recursus (its corpus file), sententiae.

### From J12 (inventory/out/D14.md, D15.md, D16.md, D17.md; checked with `ls docs/bibliothecae` at dd41b2c2e)
- D14, D15 and D16 as listed under Where are confirmed absent (spot
  check: admonitiones, aetherophonum, antiphonale, kalendarium,
  chronica, colloquia, indagatio, lector, mundus, navigator, negotia,
  nomenclator, psalterium, sancti, scaena, statuae,
  admonitiones_volantes, exemplar's app, saltuarius, quaestio,
  aerarium, graphis, auditio, horreum). Two collisions: exemplar.html
  is lib/exemplar.c (pattern matching), not the live exemplar app with
  its MCP server; calendarium (apps/) is kalendarium (lib/).
- D16 tools with no page of their own and no row on the tools
  catalogue either: see `instrumenta-page-omits-most-tools` (52 of 94
  tools/*.c), which covers praeco, norma's tool, negotia, statuae,
  plastica, mundus, scaena, moderamen and the rest.
- D17: knotapel has docs/knotapel.html (stale; see
  `knotapel-public-docs-predate-exact-audits`); its raqiya headers,
  archive.sh, eigenflower and spatial_euclidean_construction have no
  page, which is reasonable for research code. Vendored SQLite and
  BearSSL are described through scrinium.html and tls.html.

### From J11 (inventory/out/D11.md, D12.md, D13.md; re-added after an earlier append was overwritten)

- briar/fontes: the 20 modules have no page of their own; `briar.html` lists features for script writers and documents no module API.
- md/ (the Markdown parser) and html/ (the HTML parser): no page for either folder.
- css/ and toml/: no page for either. xml/ has `xml.html`, which describes the deleted `lib/xml.c`; see the separate stale-page issue.
