/* probatio_oppidum_lumina.c - lucernae et fenestrae noctis in multis
 * oppidis: nec in muro nec confertae, horae suae, eadem ex eodem semine */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "fixus.h"
#include "oppidum.h"
#include "oppidum_clivus.h"
#include "oppidum_lumina.h"
#include "oppidum_munia.h"
#include "oppidum_munia_statua.h"
#include "oppidum_rete.h"
#include <stdio.h>
#include <string.h>

#define SEMINA XII

interior Oppidum*
_oppidum (
          Piscina* piscina,
              i32  semen,
    OppidumClivus* clivus,
    OppidumMunia** munia)
{
    OppidumPraecepta praecepta = oppidum_praecepta_ordinaria();
             Oppidum* o;

    praecepta.semen  = semen;
    clivus->semen    = semen;
    o = oppidum_struere(piscina, &praecepta, oppidum_clivi_altitudo,
        clivus);
    *munia = oppidum_munia_struere(piscina, o,
        oppidum_rete_nudum_struere(piscina, o), oppidum_munia_formae());
    oppidum_munia_occupare(o, *munia);
    redde o;
}

interior vacuum
_sectio_argumenta (
    CredoContextus* c)
{
     Oppidum* nullum = NIHIL;
OppidumLumen  l;

    (vacuum)c;
    CREDO_AEQUALIS_S32(oppidum_lumina_legere(nullum, NIHIL, &l, I),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32(oppidum_vitra_legere(nullum, NIHIL, I),
        ZEPHYRUM);
}

interior vacuum
_sectio_loca (
    CredoContextus* c)
{
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
              Piscina* piscina = piscina_generare_dynamicum("lumina", I
                  << XX);
        OppidumClivus  clivus;
        OppidumMunia*  m;
              Oppidum* o = _oppidum(piscina, semen, &clivus, &m);
         OppidumLumen  l[OPPIDUM_LUMINA_MAXIMA];
         OppidumLumen  iterum[OPPIDUM_LUMINA_MAXIMA];
        OppidumVitrum* v = (OppidumVitrum*)piscina_allocare(piscina,
            OPPIDUM_VITRA_MAXIMA * magnitudo(OppidumVitrum));
                  s32  numerus;
                  s32  vitrorum;
                  s32  prava      = ZEPHYRUM;
                  s32  confertae  = ZEPHYRUM;
                  s32  ignes      = ZEPHYRUM;
                  s32  lucernae   = ZEPHYRUM;
                  s32  k;
                  s32  j;

        memset(l, ZEPHYRUM, magnitudo(l));
        memset(iterum, ZEPHYRUM, magnitudo(iterum));
        numerus   = oppidum_lumina_legere(o, m, l,
            OPPIDUM_LUMINA_MAXIMA);
        vitrorum  = oppidum_vitra_legere(o, v, OPPIDUM_VITRA_MAXIMA);
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            s32 via = l[k].d_x * l[k].d_x + l[k].d_z * l[k].d_z;

            ignes += l[k].genus == OPPIDUM_LUMEN_FURNUS || l[k].genus
                == OPPIDUM_LUMEN_FORNAX ? I : ZEPHYRUM;
            /* directio unitas est (I pars centesima) */
            prava += via < 1024 * 1003 || via > 1024 * 1045 ? I
                : ZEPHYRUM;
            si (l[k].genus != OPPIDUM_LUMEN_LUCERNA)
            {
                perge;
            }
            lucernae++;
            per (j = ZEPHYRUM; j < k; j++)
            {
                s64 x = l[k].x - l[j].x;
                s64 y = l[k].y - l[j].y;
                s64 z = l[k].z - l[j].z;

                confertae += x * x + y * y + z * z < (s64)(IX
                    * OPPIDUM_UNITAS) * (IX * OPPIDUM_UNITAS) ? I
                    : ZEPHYRUM;
            }
        }
        printf("  semen %u: lucernae %d, ignes %d, omnia %d, vitra %d\n",
            semen, lucernae, ignes, numerus, vitrorum);
        CREDO_AEQUALIS_S32(prava, ZEPHYRUM);
        CREDO_AEQUALIS_S32(confertae, ZEPHYRUM);
        CREDO_VERUM(lucernae >= VI && numerus < OPPIDUM_LUMINA_MAXIMA);
        CREDO_VERUM(vitrorum >= X && vitrorum < OPPIDUM_VITRA_MAXIMA);
        CREDO_AEQUALIS_S32(oppidum_lumina_legere(o, m, iterum,
            OPPIDUM_LUMINA_MAXIMA), numerus);
        CREDO_AEQUALIS_S32((s32)memcmp(l, iterum, magnitudo(l)),
            ZEPHYRUM);
        CREDO_AEQUALIS_S32(oppidum_lumina_legere(o, m, iterum, III),
            III);
        piscina_destruere(piscina);
    }
}

interior s32
_vigilant (
    s32 minuta)
{
    s32 n = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k < OPPIDUM_VITRORUM_GREGES; k++)
    {
        n += oppidum_vitrum_lucet(k, minuta) ? I : ZEPHYRUM;
    }
    redde n;
}

interior vacuum
_sectio_horae (
    CredoContextus* c)
{
    b32 visae[OPPIDUM_VITRORUM_GREGES];
    s32 k;

    (vacuum)c;
    memset(visae, ZEPHYRUM, magnitudo(visae));
    /* vesperi omnes, sero pauci, post mediam noctem unus */
    CREDO_AEQUALIS_S32(_vigilant(20 * 60), OPPIDUM_VITRORUM_GREGES);
    CREDO_VERUM(_vigilant(22 * 60) < OPPIDUM_VITRORUM_GREGES);
    CREDO_VERUM(_vigilant(22 * 60) > I);
    CREDO_AEQUALIS_S32(_vigilant(30), I);
    CREDO_AEQUALIS_S32(_vigilant(3 * 60), ZEPHYRUM);
    CREDO_AEQUALIS_S32(_vigilant(5 * 60 + 30), IV);
    CREDO_AEQUALIS_S32(_vigilant(24 * 60 + 30), I);
    /* crepusculo quisque grex suum tempus habet */
    per (k = ZEPHYRUM; k < OPPIDUM_VITRORUM_GREGES; k++)
    {
        s32 mora = oppidum_vitrorum_mora(k);

        CREDO_VERUM(mora >= ZEPHYRUM && mora < FIXUS_UNUM);
        visae[mora * OPPIDUM_VITRORUM_GREGES / FIXUS_UNUM] = VERUM;
    }
    per (k = ZEPHYRUM; k < OPPIDUM_VITRORUM_GREGES; k++)
    {
        CREDO_VERUM(visae[k]);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "argumenta", _sectio_argumenta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "loca", _sectio_loca, NIHIL, NIHIL, NIHIL, NIHIL },
    { "horae", _sectio_horae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("oppidum_lumina", SECTIONES);
}
