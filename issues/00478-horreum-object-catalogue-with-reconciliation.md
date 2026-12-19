<!-- issue 00478 | source: tabularium 01M5FFT865VVE362RK29V1K5E8 | written 2026-12-15 -->
# A catalogue of horreum's objects, kept in the caller's volume and reconciled against listing

slug: horreum-object-catalogue-with-reconciliation
tabularium id: 01M5FFT865VVE362RK29V1K5E8
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-21   last event: 2026-10-21
tags: horreum, s3, volumen
within: cloud storage for data in s3 (region)
follows: an S3-compatible library (prerequisite: sha256/hmac) (wanted,
  done)

## Description

A catalogue of horreum's [the house S3 storage library's] objects: a
record per put/delete in the caller's volume [the house storage
volume], local usage, reconciliation against listing (after horreum).

S3 has no 'bucket size' function; providers' metrics (CloudWatch, R2
GraphQL) are slow, coarse, and per provider. So our own catalogue: a
library over horreum + volumen, its tables by migration in the CALLER'S
VOLUME (an application: its own volume - the domain record and the
catalogue record in ONE transaction; house tools: a machine catalogue
under ~/.rhubarb). Scope = bucket + prefix (several catalogues share a
common bucket). The bucket is the truth, the catalogue a restorable
projection (like tabularium.jsonl -> .db). Reconciliation: listing vs
catalogue; pending multiparts to be purged. The name in the spec is
'inventarium' - BUT inventarium is already a tabularium kind (batch
work inventories): another name to be chosen (e.g. repertorium) before
the spec. Fran 2026-10-21: 'i think that's something we will want so
maybe we can plan on how to implement that 2nd library'. See
project-specs/horreum-spec.md II.7.

## Notes

(none)

## Original (Latin)

titulus: catalogus obiectorum horrei: ordo per ponere/delere in volumine vocantis, usus localis, reconciliatio contra enumerationem (post horreum)

corpus: S3 nullam functionem 'magnitudo situlae' habet; metrica provisorum (CloudWatch, R2 GraphQL) tardae, crassae, per provisorem. Ergo catalogus noster: bibliotheca super horreum + volumen, tabulae suae per migrationem in VOLUMINE VOCANTIS (applicatio: volumen proprium - ordo dominii et ordo catalogi transactione UNA; instrumenta domus: catalogus machinae sub ~/.rhubarb). Scopus = situla + praefixum (plures catalogi situlam communem partiuntur). Situla veritas, catalogus proiectio restituibilis (ut tabularium.jsonl -> .db). Reconciliatio: enumeratio vs catalogus, multipartes pendentes purgandae. Nomen in spec 'inventarium' - SED inventarium iam genus tabularii est (inventaria operum batch): nomen alium eligendum (e.g. repertorium) ante spec. Fran 2026-10-21: 'i think that's something we will want so maybe we can plan on how to implement that 2nd library'. Vide project-specs/horreum-spec.md II.7.

## Audit (2026-12-15)
verdict: still valid
evidence: horreum is built (include/horreum.h, horreum_cliens.h,
  horreum_vocatio.h). project-specs/horreum-spec.md:12-18 still says
  the catalogue (II.7) 'gets its own spec after this one is built' and
  that its name is open. No catalogue library and no spec found
  (project-specs/inventarium-spec.md is the tabularium inventory kind,
  2026-09-23, unrelated).
suggest: keep
