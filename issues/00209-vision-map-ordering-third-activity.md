<!-- issue 00209 | source: tabularium 01M350M20JXG9GJBKKDAADDZKV | written 2026-12-15 -->
# Tabularium vision: ordering the map itself (regions, hierarchy, placement) is a third activity, and regions carry visions that design and implementation can refer to

slug: vision-map-ordering-third-activity
tabularium id: 01M350M20JXG9GJBKKDAADDZKV
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-22   last event: 2026-09-22
tags: tabularium, gesta, visio, regio-tabularii, consilium, mappa
nature (alia.natura): visio (vision)
within: "Tabularii project management" (a regio [region], no status)
blocked by / blocks / follows / relates to: none besides the region

## Description
Fran's vision (his words, 2026-09-22): "working on the tags and the
mapping regions themselves kind of becomes a type of activity? so we
already have the more task oriented domain, then we have the design and
open question etc. domain and then maybe adding iterating on the regions
and their placement, hierarchy itself might become an activity"; and:
"regions might be a good home for requirements or goals... being able to
say 'i want to have a tool that lets me do xyz' as almost a vision thing
could be useful and might fit better at this larger regional / ordering
level as something design and implementation can reference if they want
to."

Three activities: BUILDING (task -> commit, the READY views),
DELIBERATING (design question -> decision, FOR CONVERSATION), ORDERING
(placement / change of the map -> a map in good health). The cycle:
building produces new items that must be placed; deliberation decides
which areas exist (the names of the text-stack layers will create
regions); the region's census chooses what to think about next. Vision =
a wanted item placed in a region, written in the first person, which
items point to (the verb 'propositi' [of purpose]) and which never
blocks - outside the READY-view machinery. Few per region (12 = features,
to be demoted). This item itself (visions provisionally in the
tabularium region through the tag regio-tabularii) is the first example.

## Notes
(none)

## Original (Latin)
titulus: VISIO tabularii: ordinatio mappae ipsius (regiones, hierarchia, collocatio) activitas tertia est, et regiones visiones ferunt quas consilium et implementatio referre possunt

corpus:
```
Visio Frani (verba eius, 2026-09-22): "working on the tags and the mapping regions themselves kind of becomes a type of activity? so we already have the more task oriented domain, then we have the design and open question etc. domain and then maybe adding iterating on the regions and their placement, hierarchy itself might become an activity"; et: "regions might be a good home for requirements or goals... being able to say 'i want to have a tool that lets me do xyz' as almost a vision thing could be useful and might fit better at this larger regional / ordering level as something design and implementation can reference if they want to." Tres activitates: AEDIFICARE (opus -> commissum, visus parata), DELIBERARE (quaestio consilii -> decretum, AD COLLOQUIUM), ORDINARE (collocatio / mutatio mappae -> mappa cum salute). Cyclus: aedificatio res novas parit quae collocandae sunt; deliberatio decernit quae areae exsistant (nomina stratorum acervi textus regiones creabunt); census regionis eligit quid proximum cogitandum. Visio = desideratum in regione positum, in prima persona scriptum, ad quod res spectant (verbum propositi) et quod numquam impedit - extra machinam visus parata. Pauca per regionem (XII = features, demovendae). Res haec ipsa (visiones in regione tabularii provisorie per tag regio-tabularii) exemplum primum.
```

## Audit (2026-12-15)
verdict: partly done
evidence: visions as wanted items with natura 'visio' inside a region
  are built (gesta/fontes/tabularium.c:2806-2809 `NATURA_VISIONIS
  "visio"`, citing decision 01M3565C2AS7JRHM8JPR9RXG2T, which also
  says the verb 'propositi' was DEFERRED). Ordering as an activity is
  settled by decisions 01M37AXT09G4CYDA8A2KVFF535 (placement by a
  proposed table, Fran reviews) and 01M37VBJ936H6852WFMTYRBYR4 (adding
  visions is ongoing; a region without a vision is the leading edge).
  The 'propositi' verb was not found built.
suggest: keep as a standing vision
