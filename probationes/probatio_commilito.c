/* probatio_commilito.c - artes sortitae regulis arborum parent; machina
 * hostem petit, ducem sequitur et levat, ipsa resurgit */

#include "latina.h"
#include "artes.h"
#include "commilito.h"
#include "credo.h"
#include "piscina.h"
#include "pugna.h"
#include "telum.h"
#include <stdio.h>
#include <string.h>

#define SEMINA    CCC
#define PERSONAE  VII

interior i32
_arbor (
    i32 genus)
{
    redde genus * ARTES_LUSORES;
}

/* omnia puncta impenduntur, nodus nullus sine inferiore, ramus
 * principalis plenus; persona numquam lusoris */
interior vacuum
_sectio_artes (
    CredoContextus* c)
{
    i32 personae  = ZEPHYRUM;
    i32 genera    = ZEPHYRUM;
    i32 variae    = ZEPHYRUM;
    i32 priores   = ZEPHYRUM;
    i32 s;

    (vacuum)c;
    per (s = ZEPHYRUM; s < SEMINA; s++)
    {
               Commilito  a;
               Commilito  b;
                   Artes  regulae;
                     s32  sumptus = ZEPHYRUM;
                     b32  plenus  = FALSUM;
      constans character* tituli[COMMILITO_TITULI];
          CommilitoGenus  cuius[COMMILITO_TITULI];
                     i32  numerus;
                     i32  k;

        commilito_incipere(&a, (i64)s, PERSONAE, s % PERSONAE,
            COMMILITO_PUNCTA);
        commilito_incipere(&b, (i64)s, PERSONAE, s % PERSONAE,
            COMMILITO_PUNCTA);
        CREDO_VERUM(memcmp(&a, &b, magnitudo(a)) == ZEPHYRUM);
        CREDO_VERUM(a.persona < PERSONAE && a.persona != s % PERSONAE);
        personae  |= (i32)I << a.persona;
        genera    |= (i32)I << (i32)a.genus;
        artes_incipere(&regulae);
        (vacuum)artes_initium_ponere(&regulae, (s32)COMMILITO_PUNCTA);
        per (k = ZEPHYRUM; k < COMMILITO_GENERA; k++)
        {
            CREDO_AEQUALIS_I32(artes_ponere(&regulae, _arbor(k),
                a.artes[k]), a.artes[k]);
            sumptus += artes_sumptus(a.artes[k]);
        }
        CREDO_AEQUALIS_S32(sumptus, (s32)COMMILITO_PUNCTA);
        per (k = ZEPHYRUM; k < IACTUS_RAMI; k++)
        {
            i32 ramus = IACTUS_VEXILLUM(k)
                | IACTUS_VEXILLUM(k + IACTUS_RAMI)
                | IACTUS_VEXILLUM(k + II * IACTUS_RAMI);

            plenus = plenus || (a.artes[a.genus] & ramus) == ramus;
        }
        CREDO_VERUM(plenus);
        /* telum quod non tenetur artes nullas habet */
        CREDO_AEQUALIS_I32(a.artes[a.telum == (i32)TELUM_ARCUS
            ? COMMILITO_GLANS : COMMILITO_ARCUS], ZEPHYRUM);
        numerus = commilito_artes_enumerare(&a, tituli, cuius);
        CREDO_VERUM(numerus > ZEPHYRUM && cuius[ZEPHYRUM] == a.genus);
        variae   += a.artes[a.genus] != priores ? I : ZEPHYRUM;
        priores  = a.artes[a.genus];
        commilito_personam_vitare(&a, PERSONAE, a.persona);
        CREDO_VERUM(a.persona != b.persona && a.persona < PERSONAE);
    }
    CREDO_AEQUALIS_I32(personae, ((i32)I << PERSONAE) - I);
    CREDO_AEQUALIS_I32(genera, ((i32)I << (i32)COMMILITO_GENERA) - I);
    CREDO_VERUM(variae > SEMINA * III / IV);
}

nomen structura {
         Pugna pugna;
    PugnaMores mores;
     Commilito c;
} Res;

interior Res*
_parare (
    CredoContextus* c,
    CommilitoGenus  genus)
{
    Res* r = (Res*)piscina_allocare_ordinatum(c->piscina, magnitudo(*r),
        VIII);
    i64 semen = ZEPHYRUM;

    memset(r, ZEPHYRUM, magnitudo(*r));
    r->mores = pugna_mores_ordinarii();
    pugna_incipere(&r->pugna, &r->mores, 30.0f, 30.0f, II, XI);
    r->pugna.sine_undis = VERUM;
    fac
    {
        commilito_incipere(&r->c, semen++, PERSONAE, ZEPHYRUM,
            COMMILITO_PUNCTA);
    } dum (r->c.genus != genus);
    redde r;
}

interior vacuum
_gradus (
               Res* r,
    IactusVoluntas* iactus)
{
    PugnaVoluntas v[PUGNA_ATHLETAE];

    memset(v, ZEPHYRUM, magnitudo(v));
    commilito_velle(&r->c, &r->pugna, I, ZEPHYRUM, &v[I], iactus);
    CREDO_VERUM(v[I].x * v[I].x + v[I].z * v[I].z < 1.1f);
    pugna_gradi(&r->pugna, &r->mores, v, PUGNA_DT);
    commilito_gradi(&r->c, &r->pugna, &r->mores, I, PUGNA_DT);
}

/* comminus: limacem adit et necat */
interior vacuum
_sectio_comminus (
    CredoContextus* c)
{
               Res* r = _parare(c, COMMILITO_ICTUS);
    IactusVoluntas  iactus;
               i32  n;

    r->pugna.athletae[ZEPHYRUM].x  = -4.0f;
    r->pugna.athletae[I].x         = -3.0f;
    (vacuum)pugna_creaturam_addere(&r->pugna, &r->mores, PUGNA_LIMAX,
        1.0f, 3.0f, 0.0f);
    per (n = ZEPHYRUM; n < 1200u && pugna_vivae(&r->pugna); n++)
    {
        r->pugna.athletae[ZEPHYRUM].vita  = V;
        r->pugna.athletae[I].vita         = V;
        _gradus(r, &iactus);
    }
    CREDO_AEQUALIS_I32(pugna_vivae(&r->pugna), ZEPHYRUM);
}

/* arcus tenditur deinde solvitur, iterum atque iterum; sine hoste
 * nihil */
interior vacuum
_sectio_arcus (
    CredoContextus* c)
{
               Res* r        = _parare(c, COMMILITO_ARCUS);
    IactusVoluntas  iactus;
               b32  prior    = FALSUM;
               i32  solutae  = ZEPHYRUM;
               i32  n;

    CREDO_AEQUALIS_I32(r->c.telum, (i32)TELUM_ARCUS);
    _gradus(r, &iactus);
    CREDO_FALSUM(iactus.iacit);
    (vacuum)pugna_creaturam_addere(&r->pugna, &r->mores, PUGNA_LIMAX,
        1.0f, 5.0f, 0.0f);
    per (n = ZEPHYRUM; n < CCXL; n++)
    {
        r->pugna.athletae[ZEPHYRUM].vita  = V;
        r->pugna.athletae[I].vita         = V;
        _gradus(r, &iactus);
        CREDO_AEQUALIS_I32(iactus.telum, (i32)TELUM_ARCUS);
        solutae  += prior && !iactus.iacit ? I : ZEPHYRUM;
        prior    = iactus.iacit;
    }
    CREDO_VERUM(solutae >= III);
}

/* ducem longinquum sequitur, iacentem iuxta se levandum adit */
interior vacuum
_sectio_dux (
    CredoContextus* c)
{
               Res* r = _parare(c, COMMILITO_GLANS);
     PugnaAthleta*  a = r->pugna.athletae;
    IactusVoluntas  iactus;
               f32  x;
               f32  z;
               i32  n;

    a[ZEPHYRUM].x  = 11.0f;
    a[I].x         = -11.0f;
    per (n = ZEPHYRUM; n < 400u; n++)
    {
        _gradus(r, &iactus);
    }
    x = a[I].x - a[ZEPHYRUM].x;
    z = a[I].z - a[ZEPHYRUM].z;
    CREDO_VERUM(x * x + z * z < 16.0f);
    a[I].x                = -4.0f;
    a[ZEPHYRUM].actus     = PUGNA_IACET;
    a[ZEPHYRUM].vita      = ZEPHYRUM;
    per (n = ZEPHYRUM; n < 400u; n++)
    {
        _gradus(r, &iactus);
    }
    x = a[I].x - a[ZEPHYRUM].x;
    z = a[I].z - a[ZEPHYRUM].z;
    CREDO_VERUM(x * x + z * z < 1.5f);
}

interior vacuum
_sectio_surgit (
    CredoContextus* c)
{
               Res* r = _parare(c, COMMILITO_GLANS);
    IactusVoluntas  iactus;
               i32  n;

    r->pugna.athletae[I].actus  = PUGNA_IACET;
    r->pugna.athletae[I].vita   = ZEPHYRUM;
    per (n = ZEPHYRUM; (f32)n * PUGNA_DT < COMMILITO_SURGIT - 0.5f; n++)
    {
        _gradus(r, &iactus);
        CREDO_FALSUM(iactus.iacit);
    }
    CREDO_VERUM(r->pugna.athletae[I].actus == PUGNA_IACET);
    per (n = ZEPHYRUM; (f32)n * PUGNA_DT < 1.0f; n++)
    {
        _gradus(r, &iactus);
    }
    CREDO_VERUM(r->pugna.athletae[I].actus != PUGNA_IACET);
    CREDO_AEQUALIS_S32(r->pugna.athletae[I].vita, r->mores.vita);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "artes", _sectio_artes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "comminus", _sectio_comminus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "arcus", _sectio_arcus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "dux", _sectio_dux, NIHIL, NIHIL, NIHIL, NIHIL },
    { "surgit", _sectio_surgit, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("commilito", SECTIONES);
}
