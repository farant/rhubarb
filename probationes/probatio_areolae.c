/* probatio_areolae.c - rete areolarum: forma tota impletur, foramina
 * vacua manent, idem semen eadem bita (areolae.h) */

#include "latina.h"
#include "areolae.h"
#include "credo.h"
#include "piscina.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* digestum retis semine VII facti; in omni machina idem */
#define DIGESTUM_NOTUM  32763394u

interior Areolae*
_anulum_facere (
         Piscina*  piscina,
             i64   semen,
             f64   graves,
    AreolaeForma** forma)
{
    hic_manens constans f64 EXTRA[VIII] = {
        0.0, 0.0, 400.0, 0.0, 400.0, 300.0, 0.0, 300.0
    };
    hic_manens constans f64 INTRA[VIII] = {
        120.0, 90.0, 280.0, 90.0, 280.0, 210.0, 120.0, 210.0
    };
    AreolaeForma* f      = areolae_formam_creare(piscina);
    AreolaeMores  mores  = areolae_mores_ordinarii(semen, 150);

    mores.graves = graves;
    si (   !f || !areolae_ambitum_addere(f, EXTRA, IV, AREOLAE_ADDIT)
        || !areolae_ambitum_addere(f, INTRA, IV, AREOLAE_TOLLIT))
    {
        redde NIHIL;
    }
    si (forma)
    {
        *forma = f;
    }
    redde areolae_facere(piscina, f, &mores);
}

interior i32
_digestum (
    constans Areolae* r)
{
    i32 d = 2166136261u;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < r->angulorum; k++)
    {
        insignatus character b[XVI];

        memcpy(b, &r->anguli[k].locus.x, VIII);
        memcpy(b + VIII, &r->anguli[k].locus.y, VIII);
        per (j = ZEPHYRUM; j < XVI; j++)
        {
            d = (d ^ (i32)b[j]) * 16777619u;
        }
    }
    redde d;
}

interior vacuum
_sectio_forma (
    CredoContextus* c)
{
         Piscina* p = piscina_generare_dynamicum("probatio_areolae",
             (memoriae_index)MXXIV * MXXIV);
    AreolaeForma* forma = NIHIL;
         Areolae* r;
             f64  summa = 0.0;
             i32  k;
             i32  mala = ZEPHYRUM;

    (vacuum)c;
    CREDO_NECESSE(p != NIHIL);
    r = _anulum_facere(p, VII, 0.0, &forma);
    CREDO_NECESSE(r != NIHIL);
    CREDO_VERUM(r->numerus > 140);
    CREDO_VERUM(areolae_intra(forma, 20.0, 20.0));
    CREDO_FALSUM(areolae_intra(forma, 200.0, 150.0));
    CREDO_FALSUM(areolae_intra(forma, -5.0, 20.0));
    per (k = ZEPHYRUM; k < r->numerus; k++)
    {
        summa += r->areolae[k].area;
        mala  += r->areolae[k].area <= 0.0
            || r->areolae[k].angulorum < III
            || !areolae_intra(forma, r->areolae[k].centrum.x,
                r->areolae[k].centrum.y);
    }
    printf("areolae: summa %.3f ex 100800\n", summa);
    CREDO_AEQUALIS_I32(mala, ZEPHYRUM);
    CREDO_VERUM(fabs(summa - 100800.0) < 100800.0 * 0.01);
    piscina_destruere(p);
}

interior vacuum
_sectio_limites (
    CredoContextus* c)
{
    Piscina* p = piscina_generare_dynamicum("probatio_areolae_limites",
        (memoriae_index)MXXIV * MXXIV);
    Areolae* r;
        i32  k;
        i32  mala = ZEPHYRUM;
        i32  orae = ZEPHYRUM;

    (vacuum)c;
    CREDO_NECESSE(p != NIHIL);
    r = _anulum_facere(p, VII, 0.0, NIHIL);
    CREDO_NECESSE(r != NIHIL);
    per (k = ZEPHYRUM; k < r->limitum; k++)
    {
        constans AreolaeLimes* l = &r->limites[k];

        mala += l->a >= r->angulorum || l->b >= r->angulorum
            || l->a == l->b || l->sinistra == l->dextra
            || l->sinistra >= (s32)r->numerus
            || l->dextra >= (s32)r->numerus;
        orae += l->sinistra == AREOLAE_EXTRA
            || l->dextra == AREOLAE_EXTRA;
    }
    CREDO_AEQUALIS_I32(mala, ZEPHYRUM);
    CREDO_VERUM(orae > XX);
    CREDO_VERUM(orae < r->limitum / II);
    piscina_destruere(p);
}

interior vacuum
_sectio_semen (
    CredoContextus* c)
{
    Piscina* p = piscina_generare_dynamicum("probatio_areolae_semen",
        (memoriae_index)MXXIV * MXXIV);
    Areolae* a;
    Areolae* b;
    Areolae* d;

    (vacuum)c;
    CREDO_NECESSE(p != NIHIL);
    a = _anulum_facere(p, VII, 0.1, NIHIL);
    b = _anulum_facere(p, VII, 0.1, NIHIL);
    d = _anulum_facere(p, VIII, 0.1, NIHIL);
    CREDO_NECESSE(a && b && d);
    printf("areolae: digestum %uu\n", (insignatus integer)_digestum(a));
    CREDO_AEQUALIS_I32(_digestum(a), _digestum(b));
    CREDO_VERUM(_digestum(a) != _digestum(d));
    CREDO_AEQUALIS_I32(_digestum(a), DIGESTUM_NOTUM);
    piscina_destruere(p);
}

interior vacuum
_sectio_graves (
    CredoContextus* c)
{
    Piscina* p = piscina_generare_dynamicum("probatio_areolae_graves",
        (memoriae_index)MXXIV * MXXIV);
    Areolae* r;
        f64  graves   = 0.0;
        f64  leves    = 0.0;
        i32  gravium  = ZEPHYRUM;
        i32  k;

    (vacuum)c;
    CREDO_NECESSE(p != NIHIL);
    r = _anulum_facere(p, VII, 0.1, NIHIL);
    CREDO_NECESSE(r != NIHIL);
    per (k = ZEPHYRUM; k < r->numerus; k++)
    {
        si (r->areolae[k].gravis)
        {
            graves += r->areolae[k].area;
            gravium++;
        }
        alioquin
        {
            leves += r->areolae[k].area;
        }
    }
    CREDO_NECESSE(gravium > X && gravium < r->numerus);
    CREDO_VERUM(graves / (f64)gravium
        > 1.3 * leves / (f64)(r->numerus - gravium));
    piscina_destruere(p);
}

interior vacuum
_sectio_vacua (
    CredoContextus* c)
{
         Piscina* p =
             piscina_generare_dynamicum("probatio_areolae_vacua",
             (memoriae_index)MXXIV * LXIV);
    AreolaeForma* f;
    AreolaeMores  mores    = areolae_mores_ordinarii(I, XX);
             f64  duo[IV]  = { 0.0, 0.0, 1.0, 1.0 };

    (vacuum)c;
    CREDO_NECESSE(p != NIHIL);
    f = areolae_formam_creare(p);
    CREDO_NECESSE(f != NIHIL);
    CREDO_FALSUM(areolae_ambitum_addere(f, duo, II, AREOLAE_ADDIT));
    CREDO_NIHIL(areolae_facere(p, f, &mores));
    piscina_destruere(p);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "limites", _sectio_limites, NIHIL, NIHIL, NIHIL, NIHIL },
    { "semen", _sectio_semen, NIHIL, NIHIL, NIHIL, NIHIL },
    { "graves", _sectio_graves, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vacua", _sectio_vacua, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("areolae", SECTIONES);
}
