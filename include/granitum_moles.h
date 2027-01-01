/*
 * granitum_moles.h - moles graniti ex corpore: vocans functionem dat
 * quae dicit quantum punctum EXTRA petram sit; hic craticula impletur,
 * saxa adduntur, quod humo non cohaeret tollitur, et superficies in
 * statuam vertitur, cum veste graniti aut cana
 *
 * Quattuor formae magnae (granitum-spec.md 7) hinc nascuntur: tholus,
 * strues, acus, circus.
 *
 *     GranitumMoles m;
 *     memset(&m, ZEPHYRUM, magnitudo(m));
 *     m.valores = petitio->valores; m.semen = petitio->semen;
 *     m.imum = ...; m.summum = ...; m.cella = 0.5f;
 *     m.extra = _corpus; m.contextus = &meum; m.vestis = VERUM;
 *     granitum_molem_struere(&m, structor);
 *
 * CELERITAS: craticula in cubos VIII x VIII x VIII dividitur; cubus
 * cuius medium longe a superficie est semel solum rogatur. Ergo
 * 'extra' a superficie longinqua numquam multo MAIOR vera distantia
 * esse debet (minor licet).
 */

#ifndef GRANITUM_MOLES_H
#define GRANITUM_MOLES_H

/* <aedilis corpus="lib/granitum_moles.c"/> */

#include "latina.h"
#include "piscina.h"
#include "solidum.h"
#include "statua_structor.h"
#include "stereometria.h"

/* quantum @punctum extra petram sit, unitates (negativum: intus) */
nomen f32 (*GranitumCorpus)(
       constans vacuum* contextus,
    StereometriaVector  punctum);

/* altitudines soli supra pedem, UNITATES, in axibus genitoris ante
 * directionem: quadratum medio pedis, ordines secundum x, linea per z */
nomen structura {
    constans f32* altitudines;   /* latus * latus */
             s32  latus;
             f32  dimidium;      /* a medio ad marginem */
} GranitumSolum;

/* saxa in craticulam iam impletam addere */
nomen vacuum (*GranitumSaxa)(
    constans vacuum* contextus,
            Solidum* solidum);

nomen structura {
          constans f32* valores;     /* parametra familiae */
                   i32  semen;
    StereometriaVector  imum;        /* capsa corporis; y = 0 humus */
    StereometriaVector  summum;
                   f32  cella;       /* gradus optatus; crescit si
                                      * puncta nimis multa sunt */
                   b32  vestis;      /* FALSUM: color canus */
        constans Imago* texturae;   /* color, normales, physica iam
                                     * paratae; NIHIL: generantur */
                   f32 expositio;   /* quam longe umbra petrae
                                      * quaeratur, unitates */
                   f32 lenitas;     /* ZEPHYRUM: acies durae; I:
                                      * vertices medii, lineae corporis
                                      * leniuntur (saxa manent) */
        GranitumCorpus  extra;
          GranitumSaxa  saxa;        /* aut NIHIL */
       constans vacuum* contextus;
} GranitumMoles;

/* Redde: FALSUM si argumenta prava, memoria deficit aut nihil manet */
b32
granitum_molem_struere (
    constans GranitumMoles* moles,
            StatuaStructor* structor);

/* superficies graniti PROIECTA (tegula per locum lecta) ut materia;
 * -I si deficit */
s32
granitum_moles_materia (
      constans f32* valores,
               i32  semen,
    StatuaStructor* structor,
           Piscina* labor);

/* triangula reticuli materiae datae addere. @expositio: quam longe
 * umbra petrae quaeratur; non positiva: sine ponderibus.
 * Triangula tota infra @imum omittuntur.
 * @lenis: maculae a campo, non a triangulo */
vacuum
granitum_moles_pingere (
               constans Solidum* solidum,
    constans StereometriaVector* anguli,
                            i32  triangula,
                            s32  materia,
                            f32  expositio,
                            f32  imum,
                            i32  semen,
                            b32  lenis,
                 StatuaStructor* structor);

/* fortuitum [0, 1) */
f32
granitum_moles_fortuna (
    i32 semen,
    s32 a,
    s32 b,
    i32 rivus);

/* strepitus lenis trium dimensionum, [-1, 1], periodo I */
f32
granitum_moles_strepitus (
    StereometriaVector p,
                   i32 semen);

/* saxum fractum circa centrum: sex plana paulum obliqua, anguli
 * quidam abscissi. @semiaxes ante versionem; quod craticulam
 * excederet omittitur */
vacuum
granitum_moles_lapidem (
               Solidum* solidum,
    StereometriaVector  centrum,
    StereometriaVector  semiaxes,
                   i32  semen);

/* altitudo soli summi in craticula sub loco dato; nihil: 0 */
f32
granitum_moles_solum (
    constans Solidum* solidum,
                 f32  x,
                 f32  z);

/* saxa ad pedem: @numerus locorum circa corpus temptantur, a
 * longinquo intro; maxima pars proxima pedi. @maximum: semiaxis
 * maximi saxi. @angulus, @latitudo: pars circuli, radiantes */
vacuum
granitum_moles_ruinam (
    Solidum* solidum,
        s32  numerus,
        f32  maximum,
        f32  spatium,
        f32  angulus,
        f32  latitudo,
        i32  semen);

/* altitudo soli dati, inter puncta lenis; in clivo praerupto inferior,
 * ne inter puncta solum verum superet */
f32
granitum_moles_solum_datum (
    constans GranitumSolum* solum,
                       f32  x,
                       f32  z);

/* tabula lapsa in clivo ipso: in solo infimo sub se iacet, ne ora ad
 * vallem pendeat; prope pedem formae omittitur */
vacuum
granitum_moles_lapidem_in_solo (
                   Solidum* solidum,
    constans GranitumSolum* solum,
                       f32  x,
                       f32  z,
        StereometriaVector  semiaxes,
                       i32  semen);

#endif /* GRANITUM_MOLES_H */
