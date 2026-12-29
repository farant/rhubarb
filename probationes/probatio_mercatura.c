/* probatio_mercatura.c - emere apud mercatorem quolibet loco */

#include "latina.h"
#include "credo.h"
#include "mercatura.h"
#include "piscina.h"
#include <string.h>

interior constans f32 LOCA[PECULIUM_MERCES][II] = {
    { 0.0f, 0.0f }, { 2.0f, 0.0f }, { 4.0f, 0.0f }
};

interior vacuum
_aperire (
      Mercatura* m,
    PeculiumRes  a,
    PeculiumRes  b,
    PeculiumRes  c)
{
    Taberna t;

    memset(&t, ZEPHYRUM, magnitudo(t));
    t.merx[ZEPHYRUM]  = a;
    t.merx[I]         = b;
    t.merx[II]        = c;
    mercatura_aperire(m, &t);
}

/* proxima eligitur; vendita praeteritur; mutatio nuntiatur */
interior vacuum
probare_proximam (
    vacuum)
{
    Mercatura m;

    _aperire(&m, PECULIUM_CALIGAE, PECULIUM_PINNA, PECULIUM_CALCEI);
    CREDO_AEQUALIS_S32(m.ad_mercem, MERCATURA_NULLA);
    CREDO_FALSUM(mercatura_gradui(&m, LOCA, 0.0f, 9.0f, 0.1f));
    CREDO_AEQUALIS_S32(m.ad_mercem, MERCATURA_NULLA);
    CREDO_VERUM(mercatura_gradui(&m, LOCA, 1.4f, 0.5f, 0.1f));
    CREDO_AEQUALIS_S32(m.ad_mercem, I);
    CREDO_FALSUM(mercatura_gradui(&m, LOCA, 1.5f, 0.5f, 0.1f));
    m.taberna.vendita[I] = VERUM;
    CREDO_VERUM(mercatura_gradui(&m, LOCA, 1.4f, 0.5f, 0.1f));
    CREDO_AEQUALIS_S32(m.ad_mercem, ZEPHYRUM);
}

/* pauper, deinde emit; nuntius manet et abit */
interior vacuum
probare_emptionem (
    vacuum)
{
          Mercatura m;
           Peculium p;
      PeculiumMores mores  = peculium_mores_ordinarii();
    MercaturaTextus t;
                s32 vita     = III;
                s32 pretium  = mores.pretium[PECULIUM_PINNA];

    peculium_incipere(&p, ZEPHYRUM);
    _aperire(&m, PECULIUM_PINNA, PECULIUM_CALCEI, PECULIUM_REMEDIUM);
    CREDO_FALSUM(mercatura_emere(&m, &p, &mores, &vita, V));
    CREDO_AEQUALIS_I32(mercatura_textus(&m, &p, &mores, &t), ZEPHYRUM);

    (vacuum)mercatura_gradui(&m, LOCA, 0.0f, 0.5f, 0.1f);
    CREDO_AEQUALIS_I32(mercatura_textus(&m, &p, &mores, &t), II);
    CREDO_VERUM(t.colores[ZEPHYRUM] == MERCATURA_COLOR_MALUS);
    p.nummi = pretium - I;
    CREDO_FALSUM(mercatura_emere(&m, &p, &mores, &vita, V));
    CREDO_AEQUALIS_S32(m.desunt, I);
    CREDO_AEQUALIS_S32(p.nummi, pretium - I);
    CREDO_AEQUALIS_I32(mercatura_textus(&m, &p, &mores, &t), I);
    CREDO_VERUM(strncmp(t.lineae[ZEPHYRUM], "You need 1 more ", XVI)
        == ZEPHYRUM);

    p.nummi = pretium + V;
    CREDO_VERUM(mercatura_emere(&m, &p, &mores, &vita, V));
    CREDO_AEQUALIS_S32(p.nummi, V);
    CREDO_AEQUALIS_S32(p.res[PECULIUM_PINNA], I);
    CREDO_AEQUALIS_I32(mercatura_venditae(&m), I);
    CREDO_AEQUALIS_S32(vita, III);
    CREDO_AEQUALIS_I32(mercatura_textus(&m, &p, &mores, &t), I);
    CREDO_VERUM(t.colores[ZEPHYRUM] == MERCATURA_COLOR_BONUS);

    /* iterum premere nihil facit: merx abest */
    CREDO_FALSUM(mercatura_emere(&m, &p, &mores, &vita, V));
    CREDO_AEQUALIS_S32(p.nummi, V);
    CREDO_VERUM(mercatura_gradui(&m, LOCA, 0.0f, 9.0f, 5.0f));
    CREDO_AEQUALIS_I32(mercatura_textus(&m, &p, &mores, &t), ZEPHYRUM);
}

/* baca integro negatur, laesum sanat, non supra plenam */
interior vacuum
probare_remedium (
    vacuum)
{
        Mercatura m;
         Peculium p;
    PeculiumMores mores  = peculium_mores_ordinarii();
              s32 vita   = V;

    peculium_incipere(&p, XL);
    _aperire(&m, PECULIUM_REMEDIUM, PECULIUM_REMEDIUM,
        PECULIUM_REMEDIUM);
    (vacuum)mercatura_gradui(&m, LOCA, 0.0f, 0.0f, 0.1f);
    CREDO_FALSUM(mercatura_emere(&m, &p, &mores, &vita, V));
    CREDO_VERUM(m.sanus);
    CREDO_FALSUM(mercatura_emere(&m, &p, &mores, NIHIL, V));
    CREDO_AEQUALIS_S32(p.nummi, XL);
    vita = IV;
    CREDO_VERUM(mercatura_emere(&m, &p, &mores, &vita, V));
    CREDO_AEQUALIS_S32(vita, V);
    CREDO_AEQUALIS_S32(p.nummi, XL - mores.pretium[PECULIUM_REMEDIUM]);
    CREDO_AEQUALIS_S32(p.res[PECULIUM_REMEDIUM], ZEPHYRUM);
}

s32
principale (
    vacuum)
{
    Piscina* piscina = piscina_generare_dynamicum("probatio_mercatura",
        65536);
        b32 praeteritus;

    credo_aperire(piscina);
    probare_proximam();
    probare_emptionem();
    probare_remedium();
    credo_imprimere_compendium();
    praeteritus = credo_omnia_praeterierunt();
    credo_claudere();
    piscina_destruere(piscina);
    redde praeteritus ? ZEPHYRUM : I;
}
