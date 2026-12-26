/* probatio_orbis.c - strata lata mundi: elevatio, terra et mare,
 * altitudo lata, tegula. */

#include "latina.h"
#include "credo.h"
#include "orbis.h"
#include "piscina.h"

#define AREA  M       /* cellae per latus areae scrutatae */
#define SALTUS XX

nomen structura {
    s32 summa;      /* altitudo summa, unitates */
    s32 minima;
    s32 maris;      /* cellae in mari */
    s32 montium;    /* cellae supra C unitates */
    s32 omnes;
    s32 gradus;     /* differentia maxima inter cellas vicinas */
} Summarium;

interior Summarium
_scrutari (
    constans OrbisMundus* o)
{
    Summarium s;
          s32 j;
          s32 k;

    s.summa    = -100000;
    s.minima   = 100000;
    s.maris    = ZEPHYRUM;
    s.montium  = ZEPHYRUM;
    s.omnes    = ZEPHYRUM;
    s.gradus   = ZEPHYRUM;
    per (j = -AREA; j < AREA; j += SALTUS)
    {
        per (k = -AREA; k < AREA; k += SALTUS)
        {
            s32 h = orbis_altitudo(o, k, j) / FIXUS_UNUM;
            s32 d = orbis_altitudo(o, k + I, j) / FIXUS_UNUM - h;

            d          = d < ZEPHYRUM ? -d : d;
            s.gradus   = d > s.gradus ? d : s.gradus;
            s.summa    = h > s.summa ? h : s.summa;
            s.minima   = h < s.minima ? h : s.minima;
            s.maris    += h < ZEPHYRUM ? I : ZEPHYRUM;
            s.montium  += h > C ? I : ZEPHYRUM;
            s.omnes++;
        }
    }
    redde s;
}

interior vacuum
_sectio_puncta (
    CredoContextus* c)
{
    OrbisMundus a          = orbis_mundus(VII);
    OrbisMundus b          = orbis_mundus(VII);
    OrbisMundus alter      = orbis_mundus(VIII);
            s32 differunt  = ZEPHYRUM;
            s32 extra      = ZEPHYRUM;
            s32 j;
            s32 k;

    (vacuum)c;
    CREDO_GRADUS("semen idem eosdem numeros dat; aliud alios");
    per (j = -LX; j < LX; j += VII)
    {
        per (k = -LX; k < LX; k += VII)
        {
            s32 e = orbis_elevatio(&a, k * V, j * V);
            s32 t = orbis_terra(&a, k * V, j * V);

            CREDO_AEQUALIS_S32(e, orbis_elevatio(&b, k * V, j * V));
            CREDO_AEQUALIS_S32(orbis_altitudo(&a, k * V, j * V),
                orbis_altitudo(&b, k * V, j * V));
            differunt += orbis_altitudo(&a, k * V, j * V)
                != orbis_altitudo(&alter, k * V, j * V)
                ? I : ZEPHYRUM;
            extra += e < ZEPHYRUM || e > FIXUS_UNUM || t < ZEPHYRUM
                || t > FIXUS_UNUM ? I : ZEPHYRUM;
        }
    }
    CREDO_MAIOR_AUT_AEQUALIS_S32(differunt, CC);
    CREDO_GRADUS("elevatio et terra intra 0 .. FIXUS_UNUM manent");
    CREDO_AEQUALIS_S32(extra, ZEPHYRUM);

    CREDO_GRADUS("numeri AUREI (semen VII): eadem cella idem in omni"
        " machina; formula mutata hic apparet");
    CREDO_AEQUALIS_S32(orbis_terra(&a, ZEPHYRUM, ZEPHYRUM), 35507);
    CREDO_AEQUALIS_S32(orbis_elevatio(&a, ZEPHYRUM, ZEPHYRUM), 5255);
    CREDO_AEQUALIS_S32(orbis_altitudo(&a, ZEPHYRUM, ZEPHYRUM),
        1581384);
    CREDO_AEQUALIS_S32(orbis_altitudo(&a, -MMM, MMM), 541494);
    CREDO_AEQUALIS_S32(orbis_altitudo(&a, -CLX, -X), 1007262);
    CREDO_AEQUALIS_S32(orbis_elevatio(&a, XL, -CCCXXX), 96);
    CREDO_AEQUALIS_S32(orbis_altitudo(&a, XL, -CCCXXX), 561060);
    CREDO_AEQUALIS_S32(orbis_altitudo(&a, CM, -CM), 8298);
    CREDO_AEQUALIS_S32(orbis_elevatio(&a, -LXXVII, V), 22117);
    CREDO_AEQUALIS_S32(orbis_altitudo(&a, -LXXVII, V), 6979644);
}

interior vacuum
_sectio_forma (
    CredoContextus* c)
{
    OrbisMundus o       = orbis_mundus(VII);
      Summarium s       = _scrutari(&o);
    OrbisMundus planus  = orbis_mundus(VII);
    OrbisMundus altus   = orbis_mundus(VII);
      Summarium p;
      Summarium q;

    (vacuum)c;
    CREDO_GRADUS("montes veri: longe supra terram hodiernam");
    CREDO_MAIOR_AUT_AEQUALIS_S32(s.summa, CCC);
    CREDO_MINOR_AUT_AEQUALIS_S32(s.summa,
        o.formula.montis_altitudo + o.formula.plani_altitudo
        + II * o.formula.collium_altitudo);
    CREDO_GRADUS("sed pars minor mundi montana est, et mare adest");
    CREDO_MAIOR_AUT_AEQUALIS_S32(s.montium, s.omnes / L);
    CREDO_MINOR_AUT_AEQUALIS_S32(s.montium, s.omnes / II);
    CREDO_MAIOR_AUT_AEQUALIS_S32(s.maris, s.omnes / XX);
    CREDO_MINOR_AUT_AEQUALIS_S32(s.maris, s.omnes * III / IV);
    CREDO_MAIOR_AUT_AEQUALIS_S32(s.minima, -o.formula.maris_profundum);
    CREDO_GRADUS("altitudo lata lenis: nullus saltus inter vicinas");
    CREDO_MINOR_AUT_AEQUALIS_S32(s.gradus, XXIV);

    CREDO_GRADUS("formula regit: sine montibus planum, limen altum"
        " montes tollit");
    planus.formula.montis_altitudo  = ZEPHYRUM;
    p                               = _scrutari(&planus);
    CREDO_MINOR_AUT_AEQUALIS_S32(p.summa,
        o.formula.plani_altitudo + II * o.formula.collium_altitudo);
    altus.formula.montium_limen  = FIXUS_UNUM;
    q                            = _scrutari(&altus);
    CREDO_AEQUALIS_S32(q.montium, ZEPHYRUM);
    CREDO_AEQUALIS_S32(q.maris, s.maris);
}

interior vacuum
_sectio_mare (
    CredoContextus* c)
{
    OrbisMundus o     = orbis_mundus(VII);
            s32 mala  = ZEPHYRUM;
            s32 j;
            s32 k;

    (vacuum)c;
    CREDO_GRADUS("mare infra 0 et sine elevatione; terra numquam"
        " infra 0");
    per (j = -AREA; j < AREA; j += SALTUS)
    {
        per (k = -AREA; k < AREA; k += SALTUS)
        {
            s32 terra  = orbis_terra(&o, k, j);
            s32 h      = orbis_altitudo(&o, k, j);

            si (terra < o.formula.maris_limen)
            {
                mala += h > ZEPHYRUM ? I : ZEPHYRUM;
                mala += orbis_elevatio(&o, k, j) != ZEPHYRUM
                    ? I : ZEPHYRUM;
            }
            alioquin
            {
                mala += h < ZEPHYRUM ? I : ZEPHYRUM;
            }
        }
    }
    CREDO_AEQUALIS_S32(mala, ZEPHYRUM);
}

interior vacuum
_sectio_tegula (
    CredoContextus* c)
{
     OrbisMundus  o     = orbis_mundus(III);
     OrbisTegula* t     = orbis_tegulam_creare(c->piscina, &o, -II, I);
             s32  mala  = ZEPHYRUM;
             s32  j;
             s32  k;

    CREDO_GRADUS("tegula eosdem numeros ac functiones puncti habet,"
        " in cellis negativis quoque");
    CREDO_NECESSE(t != NIHIL);
    CREDO_AEQUALIS_S32(t->x, -II);
    CREDO_AEQUALIS_S32(t->z, I);
    per (j = ZEPHYRUM; j < ORBIS_TEGULA_LATUS; j += III)
    {
        per (k = ZEPHYRUM; k < ORBIS_TEGULA_LATUS; k += III)
        {
            s32 cx   = -II * ORBIS_TEGULA_LATUS + k;
            s32 c_z  = ORBIS_TEGULA_LATUS + j;

            mala += t->altitudo[j * ORBIS_TEGULA_LATUS + k]
                != orbis_altitudo(&o, cx, c_z) ? I : ZEPHYRUM;
            mala += t->elevatio[j * ORBIS_TEGULA_LATUS + k]
                != orbis_elevatio(&o, cx, c_z) ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_S32(mala, ZEPHYRUM);
    CREDO_GRADUS("argumenta NIHIL: tegula nulla");
    CREDO_NIHIL(orbis_tegulam_creare(NIHIL, &o, ZEPHYRUM, ZEPHYRUM));
    CREDO_NIHIL(orbis_tegulam_creare(c->piscina, NIHIL, ZEPHYRUM,
        ZEPHYRUM));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "puncta", _sectio_puncta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mare", _sectio_mare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tegula", _sectio_tegula, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("orbis", SECTIONES);
}
