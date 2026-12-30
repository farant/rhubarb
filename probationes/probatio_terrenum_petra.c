/* probatio_terrenum_petra.c - petra sub solo plantas regit */

#include "latina.h"
#include "credo.h"
#include "terrenum.h"
#include "terrenum_petra.h"
#include <string.h>

#define SPECIES_VULGARIS  FALSUM, FALSUM, FALSUM, 0, FALSUM, 0, 0, \
    40.0f, -0.4f, 0.4f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f

hic_manens constans TerrenumSpecies PINUS = {
    "pinus", NIHIL, SPECIES_VULGARIS, 0.0f, 0.0f,
    TERRENUM_POSCIT_NIHIL, 0.0f, 0.0f,
    0.0f, NIHIL,
    0.0f, 0.0f, 1.0f, 0.0f,
    { { TERRENUM_FORMULA_PINETUM, TERRENUM_CRESCIT_DOMINANS, 0.0f } }
};
/* in schisto triplo plures, in granito nulla */
hic_manens constans TerrenumSpecies ACER = {
    "acer", "pinus", SPECIES_VULGARIS, 2.0f, -1.0f,
    TERRENUM_POSCIT_NIHIL, 0.0f, 0.0f,
    0.0f, NIHIL,
    0.0f, 0.0f, 0.0f, 0.0f,
    { { TERRENUM_FORMULA_PINETUM, TERRENUM_CRESCIT_PARS, 0.25f } }
};
/* idem ubique */
hic_manens constans TerrenumSpecies FRUTEX = {
    "frutex", NIHIL, SPECIES_VULGARIS, 0.0f, 0.0f,
    TERRENUM_POSCIT_NIHIL, 0.0f, 0.0f,
    0.0f, NIHIL,
    0.0f, 0.0f, 0.0f, 0.0f,
    { { TERRENUM_FORMULA_PINETUM, TERRENUM_CRESCIT_COPIA, 0.2f } }
};

nomen structura {
    i32 numeri[TERRENUM_ARBORES_MAXIMAE];
    f32 aetas;       /* summa aetatum arborum silvae */
    i32 signum;      /* digestum omnium rerum */
} Census;

#define CELLAE  LXXX

interior Census
_numerare (
    constans TerrenumRegio* r)
{
    Census c;
       s32 i;
       s32 j;

    memset(&c, ZEPHYRUM, magnitudo(c));
    c.signum = 2166136261U;
    per (j = -CELLAE; j < CELLAE; j++)
    {
        per (i = -CELLAE; i < CELLAE; i++)
        {
            TerrenumRes res;
                    i32 v[V];
                    i32 k;

            (vacuum)terrenum_res_cellae(r, i, j, &res);
            v[ZEPHYRUM]  = res.genus;
            v[I]         = res.arbor;
            memcpy(&v[II], &res.scala, magnitudo(f32));
            memcpy(&v[III], &res.aetas, magnitudo(f32));
            memcpy(&v[IV], &res.apertura, magnitudo(f32));
            per (k = ZEPHYRUM; k < V; k++)
            {
                c.signum = (c.signum ^ v[k]) * 16777619U;
            }
            si (res.genus == TERRENUM_RES_ARBOR)
            {
                c.numeri[res.arbor]++;
                c.aetas += res.arbor < II ? res.aetas : 0.0f;
            }
        }
    }
    redde c;
}

interior TerrenumRegio
_regio (vacuum)
{
    TerrenumRegio r = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);

    r.minorum_numerus = ZEPHYRUM;
    (vacuum)terrenum_speciem_addere(&r, &PINUS);
    (vacuum)terrenum_speciem_addere(&r, &ACER);
    (vacuum)terrenum_speciem_addere(&r, &FRUTEX);
    redde r;
}

interior vacuum
_sectio_quota (
    CredoContextus* c)
{
    TerrenumPetrae p          = terrenum_petrae_ordinariae(VII);
               i32 granita    = ZEPHYRUM;
               i32 schisti    = ZEPHYRUM;
               i32 dissensus  = ZEPHYRUM;
               i32 saltus     = ZEPHYRUM;
               s32 i;
               s32 j;

    (vacuum)c;
    CREDO_GRADUS ("cum confinio consentit, sine saltu");
    per (j = ZEPHYRUM; j < C; j++)
    {
        f32 prior = -1.0f;

        per (i = ZEPHYRUM; i < CD; i++)
        {
            f32 x = (f32)i;
            f32 z = (f32)j * 9.0f;
            f32 q = terrenum_petrae_quota(&p, x, 3.0f, z);
            f32 s  = terrenum_petrae_confinium(&p,
                stereometria_vector(x, 3.0f, z));

            granita += q <= 0.0f ? I : ZEPHYRUM;
            schisti += q >= 1.0f ? I : ZEPHYRUM;
            dissensus  += q < 0.0f || q > 1.0f
                || (q > 0.5f) != (s > 0.0f) ? I : ZEPHYRUM;
            si (prior >= 0.0f && (q - prior > 0.4f || prior - q > 0.4f))
            {
                saltus++;
            }
            prior = q;
        }
    }
    CREDO_AEQUALIS_I32 (dissensus, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (saltus, ZEPHYRUM);
    CREDO_MAIOR_I32 (granita, M);
    CREDO_MAIOR_I32 (schisti, M);
}

interior vacuum
_sectio_plantae (
    CredoContextus* c)
{
     TerrenumRegio r      = _regio();
    TerrenumPetrae p      = terrenum_petrae_ordinariae(VII);
            Census nulla  = _numerare(&r);
            Census ablata;
            Census granitum;
            Census schistus;
               i32 silva;

    (vacuum)c;
    CREDO_GRADUS ("petra ablata: res eaedem ad bitum");
    terrenum_petrae_regioni_dare(&p, &r);
    CREDO_NON_NIHIL (r.petra.datum);
    terrenum_petrae_regioni_dare(NIHIL, &r);
    ablata = _numerare(&r);
    CREDO_AEQUALIS_I32 (ablata.signum, nulla.signum);
    CREDO_MAIOR_I32 (nulla.numeri[I], X);

    CREDO_GRADUS ("granitum: acer nullum, silva ordinaria");
    p.schistus = 0.0f;
    terrenum_petrae_regioni_dare(&p, &r);
    granitum = _numerare(&r);
    CREDO_AEQUALIS_I32 (granitum.numeri[I], ZEPHYRUM);
    CREDO_AEQUALIS_I32 (granitum.numeri[ZEPHYRUM],
        nulla.numeri[ZEPHYRUM] + nulla.numeri[I]);
    CREDO_AEQUALIS_I32 (granitum.numeri[II], nulla.numeri[II]);

    CREDO_GRADUS ("schistus: acer frequens, silva laxior, vetustior");
    p.schistus  = 1.0f;
    schistus    = _numerare(&r);
    silva       = schistus.numeri[ZEPHYRUM] + schistus.numeri[I];
    /* PARS, non numerus: silva in schisto laxior est */
    CREDO_VERUM ((f32)schistus.numeri[I] / (f32)silva
        > 2.0f * (f32)nulla.numeri[I]
            / (f32)(nulla.numeri[ZEPHYRUM] + nulla.numeri[I]));
    CREDO_MINOR_I32 (silva, granitum.numeri[ZEPHYRUM]);
    CREDO_MAIOR_I32 (silva, granitum.numeri[ZEPHYRUM] / II);
    CREDO_VERUM (schistus.aetas / (f32)silva
        > granitum.aetas / (f32)granitum.numeri[ZEPHYRUM] + 0.05f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "quotam petrae", _sectio_quota, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plantas", _sectio_plantae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("terrenum_petra", SECTIONES);
}
