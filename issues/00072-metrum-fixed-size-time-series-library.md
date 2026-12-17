<!-- issue 00072 | source: tabularium 01KYAMZVFNP83E5PCD76K7WM9E | written 2026-12-15 -->
# Metrum: a time-series library (RRD form - fixed size forever)

slug: metrum-fixed-size-time-series-library
tabularium id: 01KYAMZVFNP83E5PCD76K7WM9E
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-24   last event: 2026-07-24
tags: visio, instrumenta, apps, perf
within: Rhubarb libraries (regio)
blocked by / blocks / follows / relates to:
  - akin to: A machine inventory: what is INSTALLED, refreshed through a control plane (a third form after gesta and metrum) [parked work, parcatum = parked] (01KYBDVYP4AG8T12X7A2A4NBXW)
  - is responded to by: Metrum: when it becomes a debt - the first series sampled CONTINUOUSLY [nota, nota] (01M4W3H9XKR12GAQQP3CT3ZY3T)

## Description

From a question of Fran's (2026-07-24, in the villa conversation): "metrics are a different shaped data concern than an event log... would be nice to have history of metrics over time".

THE FUNDAMENTAL DIFFERENCE: events are LOSSLESS (each one means something, never to be dropped, without limit); metrics are DELIBERATELY LOSSY (a single sample means nothing - the shape over a window means something; ageing resolution MUST degrade). So different stores, not one layer.

PLAN: BORROW Prometheus's model (a metric = name + time + floating number - the minimal and right model), REJECT its store (a Go daemon, exporters, WAL, compaction; nor is it long-lived itself - Thanos/VictoriaMetrics have to be added later). Instead the RRD FORM (Oetiker, before the cloud): a file allocated once with the retention policy inside, FIXED IN SIZE FOREVER; several rings at different resolutions (e.g. 30 s for two days, an hour for a year, a day for a decade); a write updates all, the old is consolidated into coarser archives (average/minimum/maximum). NO compaction, no retention job, no daemon, no full disk at midnight. ~a few hundred lines of C89 = a real house library (name: metrum). Fran's scale: one server x 10 series x 30 s with ten-year retention = ~half a megabyte IN TOTAL FOREVER. Cost: the archive policy must be fixed beforehand (a change = rebuilding the file) - the right price, it buys "never think about disk".

THE DIVISION WITH GESTA (siblings, not layers): gesta = WHAT HAPPENED (discrete, semantic, lossless, forever); metrum = WHAT WAS TRUE (continuous, numeric, lossy, bounded). THE JOIN = A TRANSITION: "a sample is not history, but a CROSSING is". Memory at 40% for a month = metrum's business, no events. Memory crossing a 90% threshold = a thing that happened, so an event in gesta. A threshold watch = a TRANSDUCER between the stores; future alerting thus has a natural home without a third system. A compound gain: "why was this box restarted on day 14" -> an event with a cause + a window of metrics around it showing the swap death spiral that preceded it.

VILLA = THE FIRST PRODUCER, at almost no cost: its probe already parses disk/memory/response time and v1 THROWS them away; the parsing step already produces exact (name, value) pairs that metrum needs - connecting later = one afternoon's work. The seam is NOT to be built NOW (speculative engineering).

TO DEFER: drawing beyond sparklines, Prometheus-style labels/dimensions (that is where the real complexity lives - a flat name "villa.droplet.mem_used" suffices at personal scale), push/remote-write.

## Notes

(none)

## Original (Latin)

titulus: Metrum: bibliotheca serierum temporalium (forma RRD - magnitudo fixa in aeternum)

corpus:

Ex quaestione Franis (2026-07-24, in colloquio villae): "metrics are a different shaped data concern than an event log... would be nice to have history of metrics over time".

DISCRIMEN FUNDAMENTALE: eventa sunt SINE DAMNO (singulum significat, numquam omittendum, sine termino); metra sunt CUM DAMNO CONSULTO (exemplum singulum nihil significat - forma per fenestram significat; resolutio senescens degradari DEBET). Ergo conservatoria diversa, non stratum unum.

CONSILIUM: modellum Promethei MUTUARI (metrum = nomen + tempus + numerus fluitans - modellum minimum et rectum), conservatorium eius REICERE (daemon Go, exportatores, WAL, compactio; nec ipsum longaevum est - Thanos/VictoriaMetrics postea addendi). Loco eius FORMA RRD (Oetiker, ante nubem): plaga semel allocata cum consilio retentionis intus, MAGNITUDINE FIXA IN AETERNUM; anuli plures diversarum resolutionum (e.g. XXX s per biduum, hora per annum, dies per decennium); scriptura omnes renovat, vetera in archiva grossiora consolidantur (medium/minimum/maximum). NULLA compactio, nullum officium retentionis, nullus daemon, nulla plaga plena media nocte. ~pauca centena linearum C89 = bibliotheca domus vera (nomen: metrum). Scala Franis: servus unus x X series x XXX s cum retentione decennali = ~dimidium megaocteti IN TOTUM PERPETUO. Pretium: consilium archivorum ante figendum (mutatio = reaedificatio plagae) - pretium rectum, emit "numquam de disco cogitare".

DIVISIO CUM GESTIS (fratres, non strata): gesta = QUID ACCIDIT (discretum, semanticum, sine damno, in aeternum); metrum = QUID VERUM ERAT (continuum, numericum, cum damno, terminatum). IUNCTURA = TRANSITUS: "exemplatio non est historia, sed TRANSGRESSIO est". Memoria per mensem ad XL% = negotium metri, eventa nulla. Memoria limen XC% transgrediens = res quae accidit, ergo eventum in gestis. Custodia limitis = TRANSDUCTOR inter conservatoria; monitio futura domum naturalem sic habet sine tertio systemate. Lucrum compositum: "cur haec capsa die XIV restituta est" -> eventum cum causa + fenestra metrorum circa id monstrans spiralem mortis permutationis quae praecessit.

VILLA = PRODUCTOR PRIMUS, pretio fere nullo: probatio iam discum/memoriam/tempus responsi parsat et v1 ea ABICIT; gradus parsandi iam paria (nomen, valor) exacta producit quae metrum poscit - conexio postea = opus unius pomeridiani. Sutura NUNC non aedificanda (machinatio speculativa).

DIFFERENDA: pictura ultra scintillas (sparklines), titulli/dimensiones more Promethei (ibi complexitas vera habitat - nomen planum "villa.droplet.mem_used" scalae personali sufficit), impulsio/remote-write.

## Audit (2026-12-15)

verdict: still valid
evidence: no metrum library (no lib/metrum*.c; 'metrum' hits in lib/
  are the musical sense). include/mensura.h:8-21 ("NON EST METRUM
  (01KYAMZVFN)") builds the discrete, lossless sibling and names this
  ticket as still parked; project-specs/villa-spec.md:52, :229 and
  analytica-spec.md:78 also cite it as the future metrics store.
suggest: keep
