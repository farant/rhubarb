/* probatio_orbis_taenia.c - taeniae aquae: latitudo, libra, partes
 * omissae */

#include "latina.h"
#include "credo.h"
#include "orbis_taenia.h"
#include <math.h>

#define LATUS_INSULAE  128

nomen structura {
       OrbisAqua* aqua;
    OrbisFlumina* flumina;
    OrbisTaeniae* taeniae;
} Res;

interior Res
_rem_parare (
    CredoContextus* c)
{
    OrbisMundus mundus = orbis_mundus(VII);
            Res r;

    mundus.formula.insulae_latus = LATUS_INSULAE;
    r.aqua = orbis_aquam_computare(c->piscina, &mundus,
        -LATUS_INSULAE / II, -LATUS_INSULAE / II, LATUS_INSULAE);
    r.flumina = orbis_flumina_computare(c->piscina, &mundus, r.aqua);
    r.taeniae = orbis_taenias_facere(c->piscina, r.flumina);
    redde r;
}

interior vacuum
_sectio_reticulum (
    CredoContextus* c)
{
    Res r        = _rem_parare(c);
    s32 mali     = ZEPHYRUM;
    s32 extra    = ZEPHYRUM;
    s32 sursum   = ZEPHYRUM;
    s32 ruentes  = ZEPHYRUM;
    s32 quietae  = ZEPHYRUM;
    i32 k;

    CREDO_NECESSE (r.taeniae != NIHIL);
    CREDO_MAIOR_I32 (r.taeniae->indicum, M);
    CREDO_AEQUALIS_I32 (r.taeniae->indicum % VI, ZEPHYRUM);

    CREDO_GRADUS ("par verticum: latitudo, libra una, margo");
    per (k = ZEPHYRUM; k + I < r.taeniae->verticum; k += II)
    {
        constans f32* a =
            &r.taeniae->vertices[k * ORBIS_TAENIAE_VERTEX];
        constans f32* b     = a + ORBIS_TAENIAE_VERTEX;
                 f32  d_x   = b[ZEPHYRUM] - a[ZEPHYRUM];
                 f32  d_z   = b[II] - a[II];
                 f32  lata  = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
                 f32  spes  = 2.0f * (a[V] + ORBIS_TAENIAE_MARGO);

        si (   lata < spes - 0.02f || lata > spes + 0.02f
            || a[I] != b[I] || a[III] >= -1.0f || b[III] <= 1.0f
            || a[VI] < 0.0f || a[VI] > 1.0f || a[VI] != b[VI])
        {
            mali++;
        }
        ruentes += a[VI] > 0.9f ? I : ZEPHYRUM;
        quietae += a[VI] == 0.0f ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_S32 (mali, ZEPHYRUM);
    CREDO_MAIOR_S32 (ruentes, X);
    CREDO_MAIOR_S32 (quietae, X);

    CREDO_GRADUS ("quadrum: indices intra vertices, aqua deorsum it");
    per (k = ZEPHYRUM; k < r.taeniae->indicum; k += VI)
    {
        constans i32* i = &r.taeniae->indices[k];
        constans f32* a;
        constans f32* b;

        si (i[V] >= r.taeniae->verticum || i[V] != i[ZEPHYRUM] + III)
        {
            extra++;
            perge;
        }
        a = &r.taeniae->vertices[i[ZEPHYRUM] * ORBIS_TAENIAE_VERTEX];
        b = a + II * ORBIS_TAENIAE_VERTEX;
        sursum += b[I] > a[I] || b[IV] < a[IV] ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_S32 (extra, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (sursum, ZEPHYRUM);
}

interior vacuum
_sectio_confluentes (
    CredoContextus* c)
{
    Res r         = _rem_parare(c);
    s32 influunt  = ZEPHYRUM;
    s32 summa     = ZEPHYRUM;
    s32 k;

    CREDO_NECESSE (r.taeniae != NIHIL);
    CREDO_GRADUS ("finis rivi intra flumen maius omissus est");
    per (k = ZEPHYRUM; k < r.flumina->cursuum; k++)
    {
        summa     += r.flumina->cursus[k].numerus;
        influunt  += r.flumina->cursus[k].finis == ORBIS_FINIS_FLUMEN
            ? I : ZEPHYRUM;
    }
    CREDO_MAIOR_S32 (influunt, ZEPHYRUM);
    CREDO_MINOR_S32 ((s32)r.taeniae->verticum, summa * II);
    CREDO_MAIOR_S32 ((s32)r.taeniae->verticum, summa);
}

interior vacuum
_sectio_vitia (
    CredoContextus* c)
{
    Res r = _rem_parare(c);

    CREDO_NIHIL (orbis_taenias_facere(NIHIL, r.flumina));
    CREDO_NIHIL (orbis_taenias_facere(c->piscina, NIHIL));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "reticulum", _sectio_reticulum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "confluentes", _sectio_confluentes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vitia", _sectio_vitia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("orbis_taenia", SECTIONES);
}
