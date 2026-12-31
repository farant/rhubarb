/* heros_pannus.c - vide heros_pannus.h */

#include "heros_pannus.h"
#include "heros.h"
#include <string.h>

#define ORDINES    VII
#define COLUMNAE   X
#define SUTURA     0.03f

/* unitates fabricae (heros.h), latus sinistrum; @par: et dextrum.
 * a: y z radius; b: y z radius */
nomen structura {
    i32 articulus;
    b32 par;
    f32 x;
    f32 a[III];
    f32 b[III];
    f32 latus;
} Moles;

/* quae figura vestem ferat */
nomen structura {
    constans Moles* moles;
               i32  molium;
               f32  vagatio;    /* pars ordinariae: vestis brevis minus
                                 * vagatur */
} Habitus;

hic_manens constans Moles MOLES_PROCYONIS[] = {
    { HEROIS_CORPUS, FALSUM, 0.0f, { 1.62f, 0.0f, 0.35f },
        { 1.28f, 0.0f, 0.36f }, 1.28f },
    { HEROIS_CRUS_SINISTRUM, VERUM, 0.285f, { 1.28f, 0.0f, 0.345f },
        { 0.78f, 0.0f, 0.300f }, 0.80f },
    { HEROIS_TIBIA_SINISTRA, VERUM, 0.285f, { 0.76f, 0.0f, 0.336f },
        { 0.50f, 0.01f, 0.330f }, 0.95f },
    { HEROIS_CAUDA_APEX, FALSUM, 0.0f, { 1.12f, -0.37f, 0.150f },
        { 0.74f, -0.64f, 0.250f }, 1.0f },
    { HEROIS_CAUDA_APEX, FALSUM, 0.0f, { 0.74f, -0.64f, 0.250f },
        { 0.37f, -1.04f, 0.225f }, 1.0f }
};

/* lana sub tunica, deinde bracae latae */
hic_manens constans Moles MOLES_FUNGI[] = {
    { HEROIS_CORPUS, FALSUM, 0.0f, { 1.80f, 0.03f, 0.490f },
        { 1.28f, 0.02f, 0.515f }, 1.15f },
    { HEROIS_CRUS_SINISTRUM, VERUM, 0.262f, { 1.22f, 0.0f, 0.360f },
        { 0.86f, 0.0f, 0.385f }, 0.72f },
    { HEROIS_TIBIA_SINISTRA, VERUM, 0.235f, { 0.76f, 0.0f, 0.110f },
        { 0.36f, 0.0f, 0.095f }, 1.0f }
};

#define NUMERUS(tabula)  \
    ((i32)(magnitudo(tabula) / magnitudo((tabula)[ZEPHYRUM])))

hic_manens constans Habitus PROCYON = {
    MOLES_PROCYONIS, NUMERUS(MOLES_PROCYONIS), 1.0f
};
hic_manens constans Habitus FUNGUS = {
    MOLES_FUNGI, NUMERUS(MOLES_FUNGI), 0.60f
};

/* pera fungi: facies interior (heros_fungus.c) */
interior PannusStatuaInnixum
_pera (
    i32 nodus,
    f32 s)
{
    PannusStatuaInnixum i;

    i.nodus         = nodus;
    i.medium        = stereometria_vector(0.767f * s, 1.215f * s, 0.02f
        * s);
    i.foras         = stereometria_normalizare(stereometria_vector(1.0f,
        0.13f, 0.0f));
    i.dimidia_alta  = 0.20f * s;
    i.dimidia_lata  = 0.32f * s;
    i.limes         = 0.25f * s;
    redde i;
}

/* index nodi; nodorum si abest */
interior i32
_nodus (
    constans Statua* statua,
    constans chorda* tituli,
                i32  articulus)
{
    i32 k;

    si (!tituli)
    {
        redde statua->nodorum == (i32)HEROIS_ARTICULI ? articulus
            : statua->nodorum;
    }
    per (k = ZEPHYRUM; k < statua->nodorum; k++)
    {
        si (chorda_aequalis_literis(tituli[k],
            heros_articuli_titulus(articulus)))
        {
            redde k;
        }
    }
    redde statua->nodorum;
}

PannusStatua*
heros_pannus_creare (
            Piscina* piscina,
    constans Statua* statua,
    constans chorda* tituli)
{
    PannusStatuaMembrum  membra[PANNUS_MEMBRA_MAXIMA];
      PannusStatuaForma  f;
       constans Habitus* h;
          HerosMensurae  m;
                    i32  pera;
                    f32  s;
                    i32  k;
                    i32  j;
                    i32  n = ZEPHYRUM;

    si (!piscina || !statua)
    {
        redde NIHIL;
    }
    heros_mensurae(&m);
    s = m.scala;
    memset(&f, ZEPHYRUM, magnitudo(f));
    /* solus fungus peram habet; ceteris nodus vacuus est */
    pera  = _nodus(statua, tituli, (i32)HEROIS_PERA);
    h     = heros_nodus_pingitur(statua, pera) ? &FUNGUS : &PROCYON;
    si (h == &FUNGUS)
    {
        f.innixum = _pera(pera, s);
    }
    per (k = ZEPHYRUM; k < h->molium; k++)
    {
        constans Moles* o = &h->moles[k];

        per (j = ZEPHYRUM; j < (o->par ? II : I)
            && n < PANNUS_MEMBRA_MAXIMA; j++)
        {
            f32 x = (j ? -o->x : o->x) * s;

            /* os dextrum sinistrum sequitur (heros.h) */
            membra[n].nodus = _nodus(statua, tituli, o->articulus + j);
            membra[n].forma.a = stereometria_vector(x,
                o->a[ZEPHYRUM] * s, o->a[I] * s);
            membra[n].forma.b = stereometria_vector(x,
                o->b[ZEPHYRUM] * s, o->b[I] * s);
            membra[n].forma.radius_a  = o->a[II] * s;
            membra[n].forma.radius_b  = o->b[II] * s;
            membra[n].forma.latus     = o->latus;
            n++;
        }
    }
    f.nodi[ZEPHYRUM]  = _nodus(statua, tituli,
        (i32)HEROIS_LACINIA_SINISTRA);
    f.nodi[I]         = _nodus(statua, tituli,
        (i32)HEROIS_LACINIA_DEXTRA);
    f.nodorum         = II;
    f.sedes           = _nodus(statua, tituli, (i32)HEROIS_CORPUS);
    f.ordines         = ORDINES;
    f.columnae        = COLUMNAE;
    f.medium          = stereometria_vector(0.0f, 0.0f, -0.05f * s);
    f.sutura          = SUTURA * s;
    f.membra          = membra;
    f.membrorum       = n;
    f.mores           = pannus_mores_ordinarii();
    f.mores.vagatio   *= h->vagatio;
    f.mores.recessus  *= h->vagatio;
    /* nodus qui abest ibi agnoscitur */
    redde pannus_statua_creare(piscina, statua, &f);
}
