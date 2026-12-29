/* probatio_insidiae.c - machina catenarum: saxa, dolia, funes, et
 * praevisio quae verum dicit */

#include "latina.h"
#include "credo.h"
#include "insidiae.h"
#include "piscina.h"
#include "sors.h"
#include <math.h>
#include <string.h>

#define DT  (1.0f / 60.0f)

interior Insidiae*
_novae (
    CredoContextus* c)
{
    Insidiae* i = (Insidiae*)piscina_allocare_ordinatum(c->piscina,
        magnitudo(*i), VIII);

    insidiae_purgare(i);
    redde i;
}

/* ad finem currere; gradus quot */
interior i32
_currere (
    Insidiae* i)
{
    i32 gradus = ZEPHYRUM;

    dum (insidiae_agunt(i) && gradus < M)
    {
        insidiae_gradi(i, DT);
        gradus++;
    }
    redde gradus;
}

/* ordo XX saxorum ab utroque capite totus cadit */
interior vacuum
_sectio_ordo (
    CredoContextus* c)
{
    i32 versus;
    i32 k;

    per (versus = ZEPHYRUM; versus < II; versus++)
    {
        Insidiae* i      = _novae(c);
             i32  caput  = versus ? XIX : ZEPHYRUM;

        per (k = ZEPHYRUM; k < XX; k++)
        {
            CREDO_AEQUALIS_I32(insidiam_ponere(i, INSIDIA_SAXUM,
                (f32)k * 1.45f, 0.0f, 1.0f, 0.0f), k);
        }
        CREDO_AEQUALIS_I32(insidiae_praevidere(i, caput, NIHIL), XX);
        CREDO_VERUM(insidiam_agere(i, caput, (f32)caput * 1.45f
            + (versus ? 1.0f : -1.0f), 0.0f, VERUM));
        CREDO_FALSUM(insidiam_agere(i, caput, 0.0f, 0.0f, VERUM));
        CREDO_VERUM(_currere(i) < DC);
        CREDO_AEQUALIS_I32(i->nexus, XX);
        CREDO_AEQUALIS_I32(i->singulae[versus ? ZEPHYRUM : XIX].ordo,
            XX);
        insidiae_colligere(i);
        CREDO_AEQUALIS_I32(insidiae_quot(i, INSIDIA_SAXUM), ZEPHYRUM);
        CREDO_AEQUALIS_I32(i->nexus, ZEPHYRUM);
    }
}

/* saxum caput: benigne ad vicinam cadit; aliter quo impellitur */
interior vacuum
_sectio_benigne (
    CredoContextus* c)
{
    Insidiae* i = _novae(c);

    (vacuum)insidiam_ponere(i, INSIDIA_SAXUM, 0.0f, 0.0f, 1.0f, 0.0f);
    (vacuum)insidiam_ponere(i, INSIDIA_SAXUM, 1.45f, 0.0f, 1.0f, 0.0f);
    (vacuum)insidiam_agere(i, ZEPHYRUM, 1.0f, 0.0f, VERUM);
    (vacuum)_currere(i);
    CREDO_AEQUALIS_I32(i->nexus, II);

    i = _novae(c);
    (vacuum)insidiam_ponere(i, INSIDIA_SAXUM, 0.0f, 0.0f, 1.0f, 0.0f);
    (vacuum)insidiam_ponere(i, INSIDIA_SAXUM, 1.45f, 0.0f, 1.0f, 0.0f);
    (vacuum)insidiam_agere(i, ZEPHYRUM, 1.0f, 0.0f, FALSUM);
    (vacuum)_currere(i);
    CREDO_AEQUALIS_I32(i->nexus, I);
    CREDO_AEQUALIS_I32(i->singulae[I].status, INSIDIA_STAT);
}

/* saxum, dolium, dolium, saxum, funis, saxum ad palum alterum */
interior vacuum
_sectio_mixta (
    CredoContextus* c)
{
    Insidiae* i = _novae(c);
         i32  funis;

    (vacuum)insidiam_ponere(i, INSIDIA_SAXUM, 0.0f, 0.0f, 1.0f, 0.0f);
    (vacuum)insidiam_ponere(i, INSIDIA_DOLIUM, 2.0f, 0.0f, 1.0f, 0.0f);
    (vacuum)insidiam_ponere(i, INSIDIA_DOLIUM, 4.8f, 0.0f, 1.0f, 0.0f);
    (vacuum)insidiam_ponere(i, INSIDIA_SAXUM, 7.5f, 0.0f, 1.0f, 0.0f);
    funis = insidiam_ponere(i, INSIDIA_FUNIS, 9.0f, 0.0f, 1.0f, 0.0f);
    i->singulae[funis].ad_x = 16.0f;
    (vacuum)insidiam_ponere(i, INSIDIA_SAXUM, 17.2f, 0.0f, 1.0f, 0.0f);
    CREDO_AEQUALIS_I32(insidiae_praevidere(i, ZEPHYRUM, NIHIL), VI);
    (vacuum)insidiam_agere(i, ZEPHYRUM, -1.0f, 0.0f, VERUM);
    (vacuum)_currere(i);
    CREDO_AEQUALIS_I32(i->nexus, VI);
}

/* funis medius tactus palos ambos agit; longe posita non tangit */
interior vacuum
_sectio_funis (
    CredoContextus* c)
{
    Insidiae* i = _novae(c);
         i32  funis = insidiam_ponere(i, INSIDIA_FUNIS, 0.0f, 0.0f,
             1.0f,
             0.0f);
         f32 pars;

    i->singulae[funis].ad_x = 6.0f;
    (vacuum)insidiam_ponere(i, INSIDIA_DOLIUM, -1.2f, 0.0f, 1.0f, 0.0f);
    (vacuum)insidiam_ponere(i, INSIDIA_DOLIUM, 7.2f, 0.0f, 1.0f, 0.0f);
    (vacuum)insidiam_ponere(i, INSIDIA_SAXUM, 3.0f, 9.0f, 1.0f, 0.0f);
    CREDO_VERUM(insidiae_ad_funem(&i->singulae[funis], 3.0f, 2.0f,
        &pars) == 2.0f);
    CREDO_VERUM(pars == 0.5f);
    (vacuum)insidiam_agere(i, funis, 3.0f, 0.2f, VERUM);
    (vacuum)_currere(i);
    CREDO_AEQUALIS_I32(i->nexus, III);
    CREDO_AEQUALIS_I32(i->singulae[III].status, INSIDIA_STAT);
    insidiae_colligere(i);
    CREDO_AEQUALIS_I32(insidiae_quot(i, INSIDIA_SAXUM), I);
}

/* praevisio semper verum dicit, nec quicquam mutat */
interior vacuum
_sectio_praevisio (
    CredoContextus* c)
{
    Insidiae* i = _novae(c);
    Insidiae* j = _novae(c);
        Sors  s;
         b32  tactae[INSIDIAE_MAXIMAE];
         i32  cursus;
         i32  k;

    sors_seminare(&s, VII, I);
    per (cursus = ZEPHYRUM; cursus < CC; cursus++)
    {
        i32 nexus;

        insidiae_purgare(i);
        per (k = ZEPHYRUM; k < XXX; k++)
        {
            i32 index = insidiam_ponere(i, (InsidiaGenus)sors_intra(&s,
                INSIDIARUM_GENERA), sors_f32(&s) * 14.0f, sors_f32(&s)
                * 10.0f, sors_f32(&s) - 0.5f, sors_f32(&s) - 0.5f);

            si (i->singulae[index].genus == INSIDIA_FUNIS)
            {
                i->singulae[index].ad_x = sors_f32(&s) * 14.0f;
            }
            i->singulae[index].meta = sors_intra(&s, XXX);
        }
        *j     = *i;
        k      = sors_intra(&s, XXX);
        nexus  = insidiae_praevidere(i, k, tactae);
        CREDO_VERUM(memcmp(i, j, magnitudo(*i)) == ZEPHYRUM);
        (vacuum)insidiam_agere(i, k, i->singulae[k].x,
            i->singulae[k].z, VERUM);
        (vacuum)_currere(i);
        CREDO_AEQUALIS_I32(i->nexus, nexus);
        per (k = ZEPHYRUM; k < XXX; k++)
        {
            CREDO_VERUM(tactae[k] == (i->singulae[k].status
                == INSIDIA_IACET));
        }
    }
}

interior vacuum
_sectio_plena (
    CredoContextus* c)
{
    Insidiae* i = _novae(c);
         i32  k;

    per (k = ZEPHYRUM; k < INSIDIAE_MAXIMAE; k++)
    {
        CREDO_VERUM(insidiam_ponere(i, INSIDIA_DOLIUM, (f32)k * 9.0f,
            0.0f, 0.0f, 0.0f) != INSIDIA_NULLA);
    }
    CREDO_VERUM(insidiam_ponere(i, INSIDIA_DOLIUM, 0.0f, 9.0f, 0.0f,
        0.0f) == INSIDIA_NULLA);
    CREDO_AEQUALIS_I32(insidiae_praevidere(i, INSIDIA_NULLA, NIHIL),
        ZEPHYRUM);
}

/* cista e longinquo unam agit; explosio et casus lineam non tangunt;
 * linea cuius meta periit in manum redit */
interior vacuum
_sectio_linea (
    CredoContextus* c)
{
    Insidiae* i = _novae(c);
         b32  proximae[INSIDIAE_MAXIMAE];
         i32  dolium = insidiam_ponere(i, INSIDIA_DOLIUM, 0.0f, 0.0f,
             1.0f, 0.0f);
         i32  alterum = insidiam_ponere(i, INSIDIA_DOLIUM, 2.8f, 0.0f,
             1.0f, 0.0f);
         i32  linea = insidiam_lineam_ponere(i, dolium, 0.0f, 12.0f);
         i32  altera = insidiam_lineam_ponere(i, alterum, 1.0f, 1.0f);

    CREDO_VERUM(linea != INSIDIA_NULLA);
    CREDO_VERUM(insidiam_lineam_ponere(i, INSIDIA_NULLA, 0.0f, 0.0f)
        == INSIDIA_NULLA);
    CREDO_AEQUALIS_I32(insidiae_attingere(i, linea, proximae), I);
    CREDO_VERUM(proximae[dolium]);
    CREDO_AEQUALIS_I32(insidiae_attingere(i, dolium, proximae), I);
    CREDO_VERUM(proximae[alterum]);
    CREDO_AEQUALIS_I32(insidiae_praevidere(i, linea, NIHIL), III);
    (vacuum)insidiam_agere(i, linea, 0.0f, 13.0f, VERUM);
    CREDO_AEQUALIS_I32(i->singulae[dolium].status, INSIDIA_STAT);
    (vacuum)_currere(i);
    CREDO_AEQUALIS_I32(i->nexus, III);
    CREDO_AEQUALIS_I32(i->singulae[altera].status, INSIDIA_STAT);
    insidiae_colligere(i);
    CREDO_AEQUALIS_I32(insidiae_quot(i, INSIDIA_LINEA), ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "ordo", _sectio_ordo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "benigne", _sectio_benigne, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mixta", _sectio_mixta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "funis", _sectio_funis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "praevisio", _sectio_praevisio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "linea", _sectio_linea, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plena", _sectio_plena, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("insidiae", SECTIONES);
}
