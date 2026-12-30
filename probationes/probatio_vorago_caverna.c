/* probatio_vorago_caverna.c - quidquid campus quisque habet in cavernam
 * cadit, ibi manet et quiescit; bita eadem in omni machina */

#include "latina.h"
#include "corpora.h"
#include "credo.h"
#include "piscina.h"
#include "stereometria.h"
#include "vorago_campi.h"
#include "vorago_campus.h"
#include "vorago_caverna.h"
#include "vorago_ludus.h"
#include "vorago_oculus.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define GRADUS_CASUS   900u       /* omnia missa: secundae XV */
#define GRADUS_QUIETIS 1200u      /* post ultimam */
#define ORDINES       XII
#define CELERITAS_MAXIMA 0.1f     /* m/s: oculo quiescit */

/* status post D gradus */
hic_manens constans i32 SIGILLA[] = {
    (i32)0xa7176cb4u, (i32)0x60feec61u, (i32)0x270c2df9u,
    (i32)0x7c31156cu, (i32)0x0adf119cu,
    (i32)0x46484336u, (i32)0x67e237a4u
};

hic_manens  VoragoCampus campus;
hic_manens   VoragoLudus ludus;
hic_manens VoragoCaverna caverna;

/* quasi foramen omnia ordine plagulae devoraverit */
interior vacuum
_parare (
         i32  k,
    Piscina* piscina)
{
    i32 j;

    CREDO_NECESSE (vorago_campus_legere(vorago_campi_textus(k), &campus,
        piscina));
    CREDO_NECESSE (vorago_ludus_creare(&ludus, &campus, NIHIL,
        piscina));
    ludus.ordinis = campus.numerus;
    per (j = ZEPHYRUM; j < campus.numerus; j++)
    {
        ludus.ordo[j] = j;
    }
    CREDO_NECESSE (vorago_caverna_creare(&caverna, &ludus, piscina));
}

interior i32
_extra (vacuum)
{
    i32 extra = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < caverna.missa; k++)
    {
        StereometriaVector p = corpora_situs(caverna.mundus,
            caverna.corpora[caverna.ordo[k]]).positio;
        f32 r = (f32)sqrt((f64)(p.x * p.x + p.z * p.z));

        extra += p.y < -0.3f || r > caverna.radius + p.y * 0.7f + 0.3f
            || p.y > caverna.altitudo + caverna.radius * 2.0f ? I
            : ZEPHYRUM;
    }
    redde extra;
}

/* res una sub acervo interdum infra oculi vim nutat et ceteras vigiles
 * tenet: ergo celeritas ipsa mensuratur, non somnus */
interior f32
_celerrima (vacuum)
{
    f32 celerrima = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < caverna.missa; k++)
    {
          CorporaManubrium m = caverna.corpora[caverna.ordo[k]];
        StereometriaVector v;
                       f32 c;

        si (corpora_quiescit(caverna.mundus, m))
        {
            perge;
        }
        v          = corpora_velocitas(caverna.mundus, m);
        c          = (f32)sqrt((f64)stereometria_productum(v, v));
        celerrima  = c > celerrima ? c : celerrima;
    }
    redde celerrima;
}

/* res solutae omnes, lapidum VORAGO_CAVERNAE_LAPIDES */
interior i32
_casurae (vacuum)
{
    i32 lapides = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < campus.murorum; k++)
    {
        lapides += campus.muri[k].numerus;
    }
    redde lapides > VORAGO_CAVERNAE_LAPIDES
        ? campus.numerus - lapides + VORAGO_CAVERNAE_LAPIDES
        : campus.numerus;
}

interior vacuum
_sectio_camporum (
    Piscina* piscina)
{
    i32 k;

    imprimere("--- campi omnes ---\n");
    CREDO_AEQUALIS_I32 (vorago_campi_numerus(),
        (i32)(magnitudo(SIGILLA) / magnitudo(SIGILLA[ZEPHYRUM])));
    per (k = ZEPHYRUM; k < vorago_campi_numerus(); k++)
    {
        PiscinaNotatio nota = piscina_notare(piscina);
         CorporaNumeri numeri;
                   i32 missae = ZEPHYRUM;

        _parare(k, piscina);
        CREDO_AEQUALIS_I32 (caverna.numerus, _casurae());
        dum (   !vorago_caverna_quiescit(&caverna)
             && caverna.gradus < GRADUS_CASUS + GRADUS_QUIETIS)
        {
            vorago_caverna_gradi(&caverna, NIHIL);
            missae = caverna.missa == caverna.numerus
                && missae == ZEPHYRUM ? caverna.gradus : missae;
            si (caverna.gradus == D)
            {
                imprimere("  %s: status %08x\n",
                    vorago_campi_titulus(k),
                    vorago_caverna_sigillum(&caverna));
                CREDO_AEQUALIS_I32 (vorago_caverna_sigillum(&caverna),
                    SIGILLA[k]);
            }
        }
        corpora_numeri(caverna.mundus, &numeri);
        imprimere("  missae post %u, finis %u, vigilant %u, celerrima"
            " %.4f\n", missae, caverna.gradus, numeri.vigilantia,
            (f64)_celerrima());
        CREDO_AEQUALIS_I32 (numeri.vigilantia, ZEPHYRUM);
        CREDO_VERUM (_celerrima() < CELERITAS_MAXIMA);
        CREDO_VERUM (missae > ZEPHYRUM && missae <= GRADUS_CASUS);
        CREDO_AEQUALIS_I32 (_extra(), ZEPHYRUM);
        CREDO_AEQUALIS_I32 (numeri.paria_omissa, ZEPHYRUM);
        CREDO_AEQUALIS_I32 (numeri.corpora, _casurae() + I);
        piscina_reficere(piscina, nota);
    }
}

/* pratum ordinibus permixtis: ponderibus veris (vide PONDUS_MEDIUM in
 * vorago_caverna.c) palus sub saxo acervum fere quartum quemque
 * vigilem tenebat */
interior vacuum
_sectio_ordinum (
    Piscina* piscina)
{
     i32 ordo;
     i32 j;
    Sors sors;

    imprimere("--- pratum permixtum ---\n");
    per (ordo = ZEPHYRUM; ordo < ORDINES; ordo++)
    {
        PiscinaNotatio nota = piscina_notare(piscina);

        _parare(ZEPHYRUM, piscina);
        sors_seminare(&sors, ordo + I, ZEPHYRUM);
        per (j = caverna.numerus - I; j > ZEPHYRUM; j--)
        {
            i32 alter  = (i32)(sors_f32(&sors) * (f32)(j + I));
            i32 res    = caverna.ordo[j];

            alter                = alter > j ? j : alter;
            caverna.ordo[j]      = caverna.ordo[alter];
            caverna.ordo[alter]  = res;
        }
        dum (   !vorago_caverna_quiescit(&caverna)
             && caverna.gradus < GRADUS_CASUS + GRADUS_QUIETIS)
        {
            vorago_caverna_gradi(&caverna, NIHIL);
        }
        imprimere("  ordo %u: finis %u, celerrima %.4f\n", ordo,
            caverna.gradus, (f64)_celerrima());
        CREDO_VERUM (vorago_caverna_quiescit(&caverna));
        piscina_reficere(piscina, nota);
    }
}

/* nihil devoratum: caverna vacua statim quiescit */
interior vacuum
_sectio_vacua (
    Piscina* piscina)
{
    imprimere("--- vacua ---\n");
    CREDO_NECESSE (vorago_campus_legere(vorago_campi_textus(ZEPHYRUM),
        &campus, piscina));
    CREDO_NECESSE (vorago_ludus_creare(&ludus, &campus, NIHIL,
        piscina));
    CREDO_NECESSE (vorago_caverna_creare(&caverna, &ludus, piscina));
    vorago_caverna_gradi(&caverna, NIHIL);
    CREDO_VERUM (vorago_caverna_quiescit(&caverna));
}

/* oculus desuper intrat et ante acervum consistit */
interior vacuum
_sectio_oculi (vacuum)
{
             f32 r       = caverna.radius;
    StatuaOculus primus  = vorago_oculus_cavernae(r, 0.0f);
    StatuaOculus ultimus  = vorago_oculus_cavernae(r,
        (f32)VORAGO_OCULI_INTROITUS);
    StatuaOculus postea   = vorago_oculus_cavernae(r, 9000.0f);

    imprimere("--- oculus ---\n");
    CREDO_VERUM (primus.inclinatio > 80.0f);
    CREDO_VERUM (primus.locus.y > ultimus.locus.y);
    CREDO_VERUM (ultimus.locus.z > caverna.radius);
    CREDO_VERUM (memcmp(&ultimus, &postea, magnitudo(postea))
        == ZEPHYRUM);
}

s32
principale (vacuum)
{
    Piscina* piscina;
    Piscina* iudicis;      /* credo sua tenet: altera reficitur */
        b32  praeteritus;

    piscina = piscina_generare_dynamicum("probatio_vorago_caverna",
        M * M);
    iudicis  = piscina_generare_dynamicum("iudex", M * M);
    credo_aperire(iudicis);
    CREDO_NECESSE (piscina != NIHIL);
    _sectio_camporum(piscina);
    _sectio_ordinum(piscina);
    _sectio_vacua(piscina);
    _sectio_oculi();
    credo_imprimere_compendium();
    praeteritus = credo_omnia_praeterierunt();
    credo_claudere();
    piscina_destruere(piscina);
    piscina_destruere(iudicis);
    redde praeteritus ? ZEPHYRUM : I;
}
