/* sonoritas.h - SONORITAS: loudness ITU-R BS.1770-4 / EBU R128
 * (spec project-specs/auris-spec.md IV.2; planum
 * project-specs/auris-plan.md T4-T5).
 *
 * QUID: quam fortis sonus AURI videatur, non quam magnus apex. Signum
 * per K-ponderationem colatur (duo cola ordinis secundi per canalem:
 * 'pre-filter' acutorum, caput sicut, et 'RLB' gravium abscissio),
 * energia per fenestras metitur, in LUFS (Loudness Units Full Scale;
 * 1 LU = 1 dB) scribitur.
 *
 * MENSURAE:
 *   integrata   - totius, cum GATING: fenestrae CD ms (gradu C ms,
 *                 75% superpositae) infra -70 LUFS (absolutum) et
 *                 infra mediam -10 LU (relativum) omittuntur; quod
 *                 silentia et caudae non trahunt.
 *   ambitus     - 'loudness range' (EBU Tech 3342): fenestrae III s,
 *                 limen relativum -20 LU, percentilia X ad XCV.
 *   momentanea  - fenestra CD ms; brevis - fenestra III s. Summarium
 *                 maximum utriusque dat; series per passum optionalis.
 * Nihil gate transit (silentium, sonus brevior quam CD ms) = valores
 * SONORITAS_FUNDUS (-120), numquam -inf/NaN.
 *
 * FREQUENTIA: coefficientes colorum ex formulis transformationis
 * bilinearis pro frequentia QUALIBET derivantur (non tabula XLVIII
 * milium sola) - WAV externa 44100, 22050 eadem lege metiuntur.
 *
 * CANALES: I aut II, pondus 1.0 utrique (BS.1770). Mono semel
 * numeratur: idem sonus mono ~3 LU infra eundem in duobus canalibus
 * legitur - lex normae, non vitium.
 *
 * SERIES: series_momentanea[t] et series_brevis[t] = valor fenestrae
 * quae ad exemplum (t + 1) * passus DESINIT (causalis, ut index
 * metri); ante initium zephyra. t = 0 .. ceil(quadra / passus) - 1
 * (idem numerus ac fourier_cursus_numerus) - vocans memoriam praebet;
 * NIHIL = non petitur.
 *
 * USUS:
 *   SonoritasSummarium s;
 *   si (sonoritas_metiri(x, quadra, II, XLVIII * M, ZEPHYRUM, NIHIL,
 *                        NIHIL, &s, piscina))
 *       ... s.integrata (LUFS), s.ambitus (LU) ...
 */
/* <aedilis corpus="lib/sonoritas.c"/> */
#ifndef SONORITAS_H
#define SONORITAS_H

#include "latina.h"
#include "piscina.h"

/* valor cum nihil mensurari potest (LUFS) */
#define SONORITAS_FUNDUS (-120.0f)

nomen structura {
    f32 integrata;           /* LUFS, cum gating */
    f32 ambitus;             /* LU (EBU 3342) */
    f32 momentanea_maxima;   /* LUFS, fenestra CD ms */
    f32 brevis_maxima;       /* LUFS, fenestra III s */
} SonoritasSummarium;

/* exempla intercalata (canales I aut II), frequentia > 0. passus 0 =
 * series non petitur (series_* neglectae). FALSUM: canales
 * aut frequentia mala, memoria deest; quadra 0 = VERUM cum FUNDO. */
b32
sonoritas_metiri (
          constans f32* exempla,
                   i32  quadra,
                   i32  canales,
                   i32  frequentia,
                   i32  passus,
                   f32* series_momentanea,
                   f32* series_brevis,
    SonoritasSummarium* summarium,
               Piscina* piscina);

#endif /* SONORITAS_H */
