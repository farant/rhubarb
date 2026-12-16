<!-- issue 00085 | source: tabularium 01KYNRC9YYW3QTGDV7M1DDBFXC | written 2026-12-15 -->
# Legatus: the reference-index harvester should collect type positions - the full contract-audit question

slug: legatus-reference-index-type-positions
tabularium id: 01KYNRC9YYW3QTGDV7M1DDBFXC
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-29   last event: 2026-07-29
tags: legatus, lsp, ergonomia, instrumenta
within: none
blocked by / blocks / follows / relates to: none
other fields: {"signatura": "Fable 5"}

## Description

Remainder from 01KYNNW0E6 (2026-07-28): hover/definition work at type positions (semantic links), but findReferences consults the cross-file index (LegatusOrdo through _ordines_tituli) whose harvester collects only identifier-leaf sites - typedef references return only the definition. Extension = the index harvester (inside legatus [the language-server agent] + perhaps the nexus.tsv builder) should add the TYPUS_NOMINATUS [named type] case. PAYOFF: 'what does NumerusBitorum touch' = the audit question before changing a contract (today grep). Also a small one: goToDefinition returns the same site TWICE (dedup). Members (accessus.titulus) = a separate field-references arc (MEMBRUM_USUS [member use] events ready as a seed).

## Notes

(none)

## Original (Latin)

titulus: Legatus: messor indicis referentiarum positiones typorum colligat - quaestio auditus contractuum plena

corpus:

Reliquum ex 01KYNNW0E6 (2026-07-28): hover/definitio in positionibus typorum vivunt (nexus semanticae), sed findReferences indicem trans-plagularem consulit (LegatusOrdo per _ordines_tituli) cuius messor sedes foliorum identificatorum solas colligit - referentiae typedef solum definitionem reddunt. Extensio = messor indicis (in-processu legati + fortasse aedificator nexus.tsv) casum TYPUS_NOMINATUS addat. FRUCTUS: 'quid NumerusBitorum tangit' = quaestio auditus ante mutationem contractus (hodie grep). Etiam minutum: goToDefinition sedem eandem BIS reddit (dedup). Membra (accessus.titulus) = arcus field-references separatus (eventa MEMBRUM_USUS semen parata).

## Audit (2026-12-15)

verdict: still valid
evidence: the cross-file index harvester nexus_ordines_fundere
  (silva/instrumenta/nexus_ordines.c:760, the walk around lines
  240-275) still records a "usus" [use] site only for nodes of kind
  SILVA_C89_GENUS_FOLIUM_IDENTIFICATOR; TYPUS_NOMINATUS appears
  nowhere in nexus_ordines.c or officina/instrumenta/legatus.c (it is
  used in silva_c89_semantica.c, censor.c and renominare.c). legatus
  still answers references through _ordines_tituli (legatus.c:1096,
  used at 2565 and 2796). The goToDefinition duplicate was not
  checked.
suggest: keep
