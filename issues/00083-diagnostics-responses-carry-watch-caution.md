<!-- issue 00083 | source: tabularium 01KYN970YWPNQWCGA7JNX8QKEC | written 2026-12-15 -->
# Legati: diagnostic responses should carry the watch CAUTION - staleness visible at the point of use

slug: diagnostics-responses-carry-watch-caution
tabularium id: 01KYN970YWPNQWCGA7JNX8QKEC
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-28   last event: 2026-07-28
tags: legatus, mcp, ergonomia, vigilia, instrumenta
within: none
blocked by / blocks / follows / relates to: none
other fields: {"signatura": "Fable 5"}

## Description

From the session debrief 2026-07-28: three tools (shell examen / the hook / the warm resident) disagreed TWICE - in both cases the cause was the ages of builds (the new annotations grammar in the shell, the old in the resident), not the truth. The watch KNEW (renovare [refresh] showed the CAUTION) but the diagnostics response itself does NOT carry a staleness line - a whole bisection for want of one line of warning. FORM: when the watch CAUTION is active, the diagnostics/corpus/symbol responses should prefix a CAUTION line (the pattern of tabularium's census, which carries the binary's signature). A related polish: the renovare response ALSO shows the standing CAUTION while the refresh is in progress (it contradicts itself - suppress it when the refresh is ready).

## Notes

(none)

## Original (Latin)

titulus: Legati: responsa diagnosticorum CAUTIONEM vigiliae ferant - staleness ad punctum usus visibilis

corpus:

Ex debrief sessionis 2026-07-28: instrumenta tria (examen conchae / uncus / residens calidus) BIS dissentiebant - causa utrimque aetates aedificiorum (grammatica annotationum nova in concha, vetus in residente), non veritas. Vigilia SCIEBAT (renovare CAUTIONEM monstrabat) sed responsum diagnostica ipsum lineam staleness NON fert - bisectio integra pro uno versu monitionis. FORMA: quando CAUTIO vigiliae activa, responsa diagnostica/corpus/symbolum lineam CAUTIO praefigant (exemplar census tabularii quod signum binarii fert). POLITURA affinis: responsum renovare CAUTIONEM stantem ETIAM monstrat dum renovatio in cursu est (sibi contradicit - supprimatur cum renovatio parata).

## Audit (2026-12-15)

verdict: partly done
evidence: in officina/instrumenta/legatus.c, every MCP text reply goes
  through _mcp_textum_respondere (line 5566), which appends the watch
  CAUTION (vigilia_cautio_dicenda, line 5582) as a final line when one
  is active; the diagnostica, corpus and symbolum handlers
  (_legati_diagnostica 5673, _legati_corpus 6400, _legati_symbolum
  6112) reply only through it. So the staleness line now reaches
  those responses, though as a trailing line, not the prefix the
  ticket asked for. (When this was added cannot be told: the
  repository history starts at 1efc58b23, 2026-10-08.) The polish is
  not done: _legati_renovare's "renovatio parata ..." reply (around
  line 7997) also goes through _mcp_textum_respondere, so it still
  carries the standing CAUTION while announcing the refresh.
suggest: rewrite (narrow to: suppress the standing CAUTION in the
  renovare-ready reply; optionally move the CAUTION to the top)
