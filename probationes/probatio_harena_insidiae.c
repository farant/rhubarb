/* probatio_harena_insidiae.c - conclave insidiarum: latebra, positio,
 * series, curiosae, catena cum unda, automaton */

#include "latina.h"
#include "credo.h"
#include "harena_insidiae.h"
#include "piscina.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

nomen structura {
      HarenaInsidiae h;
               Pugna pugna;
          PugnaMores mores;
       PugnaVoluntas v[PUGNA_ATHLETAE];
    InsidiaeVoluntas s;
} Res;

interior Res*
_parare (
    CredoContextus* c,
               i64  semen)
{
    Res* r = (Res*)piscina_allocare_ordinatum(c->piscina, magnitudo(*r),
        VIII);

    memset(r, ZEPHYRUM, magnitudo(*r));
    r->mores            = pugna_mores_ordinarii();
    r->mores.doni_sors  = 0.0f;
    harena_insidiae_incipere(&r->h, &r->pugna, &r->mores, semen, I);
    redde r;
}

interior vacuum
_vacare (
    Res* r)
{
    memset(r->pugna.creaturae, ZEPHYRUM, magnitudo(r->pugna.creaturae));
}

interior vacuum
_gradus (
    Res* r,
    i32  numerus)
{
    dum (numerus--)
    {
        harena_insidiae_gradi(&r->h, &r->pugna, &r->mores, r->v, &r->s);
        r->s.evanescit  = FALSUM;
        r->s.proxima    = FALSUM;
        r->s.prior      = FALSUM;
    }
}

interior i32
_voces (
    constans Res* r)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < HARENA_INSIDIARUM_VOCES; k++)
    {
        numerus += r->h.voces[k].adest ? I : ZEPHYRUM;
    }
    redde numerus;
}

/* invisum nemo videt, patentem vident; vis consumitur et redit */
interior vacuum
_sectio_latebra (
    CredoContextus* c)
{
    Res* r = _parare(c, III);
    i32  k;

    CREDO_AEQUALIS_I32(pugna_vivae(&r->pugna), XXII);
    r->s.evanescit = VERUM;
    _gradus(r, I);
    CREDO_VERUM(r->h.invisus);
    r->pugna.athletae[ZEPHYRUM].x = r->pugna.creaturae[ZEPHYRUM].x;
    r->pugna.athletae[ZEPHYRUM].z = r->pugna.creaturae[ZEPHYRUM].z
        + 2.0f;
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        _gradus(r, I);
        CREDO_AEQUALIS_I32((i32)r->pugna.athletae[ZEPHYRUM].vita, V);
    }
    CREDO_VERUM(r->h.latebra < 0.9f && r->h.latebra > 0.7f);
    r->s.evanescit = VERUM;
    _gradus(r, I);
    CREDO_FALSUM(r->h.invisus);
    r->pugna.athletae[ZEPHYRUM].x = r->pugna.creaturae[ZEPHYRUM].x;
    r->pugna.athletae[ZEPHYRUM].z = r->pugna.creaturae[ZEPHYRUM].z
        + 2.5f;
    _gradus(r, CC);
    CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].vita < V);
    /* vis exhausta ipsa prodit */
    r = _parare(c, III);
    _vacare(r);
    (vacuum)pugna_creaturam_addere(&r->pugna, &r->mores, PUGNA_LIMAX,
        0.89f, -15.0f, -9.0f);
    r->s.evanescit = VERUM;
    _gradus(r, XXXI * LX);
    CREDO_FALSUM(r->h.invisus);
}

/* tenta: series post lusorem, et tota agit, etiam in flexu */
interior vacuum
_sectio_series (
    CredoContextus* c)
{
    Res* r = _parare(c, V);
    i32  k;

    _vacare(r);
    (vacuum)pugna_creaturam_addere(&r->pugna, &r->mores, PUGNA_LIMAX,
        0.89f, -15.0f, -10.0f);
    r->s.evanescit                 = VERUM;
    r->pugna.athletae[ZEPHYRUM].x = -8.0f;
    r->pugna.athletae[ZEPHYRUM].z = 6.0f;
    r->s.ponit                     = VERUM;
    r->v[ZEPHYRUM].x               = 1.0f;
    _gradus(r, CXX);
    r->v[ZEPHYRUM].x = 0.0f;
    r->v[ZEPHYRUM].z = -1.0f;
    _gradus(r, LXXX);
    r->v[ZEPHYRUM].z  = 0.0f;
    r->s.ponit        = FALSUM;
    _gradus(r, LX);
    k = insidiae_quot(&r->h.machina, INSIDIA_SAXUM);
    imprimere("series: %u saxa, praevisa %u\n", k, r->h.praevisa);
    CREDO_VERUM(k >= XII);
    CREDO_AEQUALIS_I32(r->h.praevisa, k);
    CREDO_AEQUALIS_I32(harena_insidiae_copia(&r->h, INSIDIA_SAXUM), XXIV
        - k);
}

/* funis inter pressum et remissionem; brevis trans viam */
interior vacuum
_sectio_funis (
    CredoContextus* c)
{
                 Res* r = _parare(c, V);
    constans Insidia* s;

    _vacare(r);
    (vacuum)pugna_creaturam_addere(&r->pugna, &r->mores, PUGNA_LIMAX,
        0.89f, -15.0f, -10.0f);
    r->s.evanescit                      = VERUM;
    r->pugna.athletae[ZEPHYRUM].x      = 0.0f;
    r->pugna.athletae[ZEPHYRUM].z      = 0.0f;
    r->s.prior                          = VERUM;
    _gradus(r, I);
    CREDO_AEQUALIS_I32(r->h.manu, INSIDIA_FUNIS);
    r->s.ponit                          = VERUM;
    r->v[ZEPHYRUM].x                    = 1.0f;
    _gradus(r, XL);
    CREDO_VERUM(r->h.tenditur);
    r->s.ponit                          = FALSUM;
    r->v[ZEPHYRUM].x                    = 0.0f;
    _gradus(r, I);
    CREDO_AEQUALIS_I32(insidiae_quot(&r->h.machina, INSIDIA_FUNIS), I);
    s = &r->h.machina.singulae[ZEPHYRUM];
    CREDO_VERUM(s->ad_x - s->x > 2.0f);
    _gradus(r, XL);
    r->s.ponit = VERUM;
    _gradus(r, II);
    r->s.ponit = FALSUM;
    _gradus(r, I);
    CREDO_AEQUALIS_I32(insidiae_quot(&r->h.machina, INSIDIA_FUNIS), II);
    s = &r->h.machina.singulae[I];
    CREDO_VERUM(fabs((f64)(s->ad_x - s->x)) < 0.2);
}

/* iuxta posita: cogitat, spectat, obliviscitur; numquam laedit */
interior vacuum
_sectio_curiosa (
    CredoContextus* c)
{
    Res* r = _parare(c, V);
    i32  k;
    f32  l;

    _vacare(r);
    k = pugna_creaturam_addere(&r->pugna, &r->mores, PUGNA_SPORA,
        PUGNA_SPORAE_SCALA, 4.0f, 0.0f);
    r->pugna.creaturae[k].sedes_x       = 4.0f;
    r->pugna.athletae[ZEPHYRUM].x       = 0.0f;
    r->pugna.athletae[ZEPHYRUM].z       = 0.0f;
    r->pugna.athletae[ZEPHYRUM].ante_x  = 1.0f;
    r->pugna.athletae[ZEPHYRUM].ante_z  = 0.0f;
    r->s.evanescit                       = VERUM;
    _gradus(r, II);
    CREDO_AEQUALIS_I32(_voces(r), ZEPHYRUM);
    r->s.ponit = VERUM;
    _gradus(r, I);
    r->s.ponit = FALSUM;
    CREDO_AEQUALIS_I32(_voces(r), I);
    CREDO_VERUM(r->h.mentes[k].curiosa);
    _gradus(r, CLX);
    l = r->pugna.creaturae[k].x - r->h.machina.singulae[ZEPHYRUM].x;
    imprimere("curiosa: distantia %.2f\n", (f64)l);
    CREDO_VERUM(l < 2.4f);
    _gradus(r, LX);
    CREDO_FALSUM(r->h.mentes[k].curiosa);
    CREDO_AEQUALIS_I32(r->h.machina.singulae[ZEPHYRUM].status,
        INSIDIA_STAT);
    CREDO_AEQUALIS_I32((i32)r->pugna.athletae[ZEPHYRUM].vita, V);
}

/* quae lusorem videt et currit funem agit; quieta non */
interior vacuum
_sectio_transitus (
    CredoContextus* c)
{
    Res* r = _parare(c, V);
    i32  k;
    i32  gradus;

    _vacare(r);
    k = pugna_creaturam_addere(&r->pugna, &r->mores, PUGNA_LIMAX, 0.89f,
        3.0f, 0.0f);
    r->pugna.creaturae[k].sedes_x  = 3.0f;
    r->pugna.athletae[ZEPHYRUM].x  = -3.0f;
    r->pugna.athletae[ZEPHYRUM].z  = 0.0f;
    k = insidiam_ponere(&r->h.machina, INSIDIA_FUNIS, 0.0f, -4.0f, 1.0f,
        0.0f);
    r->h.machina.singulae[k].ad_z = 4.0f;
    per (gradus = ZEPHYRUM; gradus < DC && r->h.phasis
        == HARENA_INSIDIAE_STRUIT; gradus++)
    {
        _gradus(r, I);
    }
    CREDO_AEQUALIS_I32(r->h.phasis, HARENA_INSIDIAE_CURRIT);
}

/* automaton: catena longa omnes tollit, et idem semen idem dat */
interior vacuum
_sectio_automaton (
    CredoContextus* c)
{
    i32 signa[II];
    i32 semen;
    i32 bis;

    per (semen = I; semen <= VI; semen++)
    {
        per (bis = ZEPHYRUM; bis < II; bis++)
        {
            Res* r = _parare(c, (i64)semen);
            i32  gradus;

            signa[bis] = ZEPHYRUM;
            per (gradus = ZEPHYRUM; gradus < 6000u && r->pugna.exitus
                == PUGNA_PUGNATUR; gradus++)
            {
                r->v[ZEPHYRUM] = harena_insidiae_automaton(&r->h,
                    &r->pugna, &r->s);
                harena_insidiae_gradi(&r->h, &r->pugna, &r->mores, r->v,
                    &r->s);
                signa[bis] = signa[bis] * 31u
                    + harena_insidiae_signatura(&r->h)
                    + pugna_signatura(&r->pugna);
            }
            si (!bis)
            {
                imprimere("semen %u: exitus %u, nexus %u, occisae %u,"
                    " supersunt %u, gradus %u, vita %d\n", semen,
                    (i32)r->pugna.exitus, r->h.nexus, r->h.occisae,
                    pugna_vivae(&r->pugna), gradus,
                    (integer)r->pugna.athletae[ZEPHYRUM].vita);
            }
            CREDO_AEQUALIS_I32(r->pugna.exitus, PUGNA_VICTA);
            CREDO_VERUM(r->h.nexus >= XXIV);
            CREDO_AEQUALIS_I32(r->h.optima, r->h.nexus);
        }
        CREDO_AEQUALIS_I32(signa[ZEPHYRUM], signa[I]);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "latebra", _sectio_latebra, NIHIL, NIHIL, NIHIL, NIHIL },
    { "series", _sectio_series, NIHIL, NIHIL, NIHIL, NIHIL },
    { "funis", _sectio_funis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "curiosa", _sectio_curiosa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "transitus", _sectio_transitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "automaton", _sectio_automaton, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_insidiae", SECTIONES);
}
