/* probatio_peculium.c - nummi, taberna ex semine, emptio, auctus */

#include "latina.h"
#include "credo.h"
#include "peculium.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

interior vacuum
_sectio_taberna (
    CredoContextus* c)
{
    PeculiumMores m = peculium_mores_ordinarii();
         Peculium p;
          Taberna t;
          Taberna u;
              i32 visa[PECULIUM_RES];
              i32 gemina    = ZEPHYRUM;
              i32 mutata    = ZEPHYRUM;
              i32 dispares  = ZEPHYRUM;
              i32 k;
              s32 d;

    (vacuum)c;
    memset(visa, ZEPHYRUM, magnitudo(visa));
    peculium_incipere(&p, ZEPHYRUM);
    CREDO_GRADUS("sine bestiola formae non offeruntur");
    per (d = I; d <= C; d++)
    {
        peculium_tabernam_struere(&p, &m, VII, d, &t);
        per (k = ZEPHYRUM; k < PECULIUM_MERCES; k++)
        {
            CREDO_FALSUM(t.merx[k] >= PECULIUM_SPINA
                && t.merx[k] <= PECULIUM_FLOS);
        }
    }

    CREDO_GRADUS("tres diversae, ex semine et profunditate");
    p.res[PECULIUM_ASSECLA] = I;
    per (d = I; d <= M; d++)
    {
        peculium_tabernam_struere(&p, &m, VII, d, &t);
        peculium_tabernam_struere(&p, &m, VII, d, &u);
        mutata += memcmp(&t, &u, magnitudo(t)) != ZEPHYRUM ? I
            : ZEPHYRUM;
        peculium_tabernam_struere(&p, &m, VIII, d, &u);
        dispares += memcmp(&t, &u, magnitudo(t)) != ZEPHYRUM ? I
            : ZEPHYRUM;
        gemina += t.merx[ZEPHYRUM] == t.merx[I]
            || t.merx[I] == t.merx[II]
            || t.merx[ZEPHYRUM] == t.merx[II] ? I : ZEPHYRUM;
        per (k = ZEPHYRUM; k < PECULIUM_MERCES; k++)
        {
            visa[t.merx[k]]++;
        }
    }
    CREDO_AEQUALIS_I32(gemina, ZEPHYRUM);
    CREDO_AEQUALIS_I32(mutata, ZEPHYRUM);
    CREDO_VERUM(dispares > D);
    per (k = ZEPHYRUM; k < PECULIUM_RES; k++)
    {
        CREDO_VERUM(m.maxima[k] == ZEPHYRUM ? visa[k] == ZEPHYRUM
            : visa[k] > L);
    }

    CREDO_GRADUS("calcei rariores quam crystallus et bestiola");
    CREDO_VERUM(visa[PECULIUM_CALCEI] * II < visa[PECULIUM_CRYSTALLUS]);
    CREDO_VERUM(visa[PECULIUM_CALCEI] * II < visa[PECULIUM_ASSECLA]);

    CREDO_GRADUS("summa habita: non offertur; remedium superest");
    per (k = ZEPHYRUM; k < PECULIUM_RES; k++)
    {
        p.res[k] = m.maxima[k];
    }
    peculium_tabernam_struere(&p, &m, VII, I, &t);
    per (k = ZEPHYRUM; k < PECULIUM_MERCES; k++)
    {
        CREDO_AEQUALIS_S32((s32)t.merx[k], (s32)PECULIUM_REMEDIUM);
    }
}

interior vacuum
_sectio_fauces (
    CredoContextus* c)
{
    PeculiumMores m = peculium_mores_ordinarii();
         Peculium p;
          Taberna t;
              i32 visae = ZEPHYRUM;
              i32 k;
              s32 d;

    (vacuum)c;
    peculium_incipere(&p, ZEPHYRUM);
    m.maxima[PECULIUM_FAUCES] = ZEPHYRUM;
    CREDO_GRADUS("dum summa 0 est nec veneunt nec inveniuntur");
    CREDO_FALSUM(peculium_invenire(&p, &m, PECULIUM_FAUCES));

    CREDO_GRADUS("summa 2: rarae veneunt, bis inveniuntur");
    m.maxima[PECULIUM_FAUCES] = II;
    per (d = I; d <= M; d++)
    {
        peculium_tabernam_struere(&p, &m, VII, d, &t);
        per (k = ZEPHYRUM; k < PECULIUM_MERCES; k++)
        {
            visae += t.merx[k] == PECULIUM_FAUCES ? I : ZEPHYRUM;
        }
    }
    imprimere("fauces in %u tabernis ex %u\n", visae, M);
    CREDO_VERUM(visae > L && visae < CCC);
    CREDO_VERUM(peculium_invenire(&p, &m, PECULIUM_FAUCES));
    CREDO_VERUM(peculium_invenire(&p, &m, PECULIUM_FAUCES));
    CREDO_FALSUM(peculium_invenire(&p, &m, PECULIUM_FAUCES));
    CREDO_AEQUALIS_S32(p.res[PECULIUM_FAUCES], (s32)II);
    CREDO_AEQUALIS_S32(p.nummi, ZEPHYRUM);

    CREDO_GRADUS("remedium et forma sine bestiola non inveniuntur");
    CREDO_FALSUM(peculium_invenire(&p, &m, PECULIUM_REMEDIUM));
    CREDO_FALSUM(peculium_invenire(&p, &m, PECULIUM_FLOS));
    p.res[PECULIUM_ASSECLA] = I;
    CREDO_VERUM(peculium_invenire(&p, &m, PECULIUM_FLOS));
    CREDO_AEQUALIS_S32((s32)p.formae[ZEPHYRUM], (s32)ASSECLA_FLOS);
}

interior vacuum
_sectio_emptio (
    CredoContextus* c)
{
    PeculiumMores m = peculium_mores_ordinarii();
         Peculium p;
          Taberna t;

    (vacuum)c;
    memset(&t, ZEPHYRUM, magnitudo(t));
    t.merx[ZEPHYRUM]  = PECULIUM_CRYSTALLUS;
    t.merx[I]         = PECULIUM_CALIGAE;
    t.merx[II]        = PECULIUM_REMEDIUM;
    peculium_incipere(&p, m.pretium[PECULIUM_CRYSTALLUS] - I);

    CREDO_GRADUS("pauper non emit et nihil amittit");
    CREDO_AEQUALIS_S32((s32)peculium_emere(&p, &m, &t, ZEPHYRUM),
        (s32)PECULIUM_PAUPER);
    CREDO_AEQUALIS_S32(p.nummi, m.pretium[PECULIUM_CRYSTALLUS] - I);
    CREDO_AEQUALIS_S32(p.res[PECULIUM_CRYSTALLUS], ZEPHYRUM);

    CREDO_GRADUS("emit semel");
    peculium_nummos_addere(&p, I);
    CREDO_AEQUALIS_S32((s32)peculium_emere(&p, &m, &t, ZEPHYRUM),
        (s32)PECULIUM_EMPTUM);
    CREDO_AEQUALIS_S32(p.nummi, ZEPHYRUM);
    CREDO_AEQUALIS_S32(p.res[PECULIUM_CRYSTALLUS], (s32)I);
    peculium_nummos_addere(&p, C);
    CREDO_AEQUALIS_S32((s32)peculium_emere(&p, &m, &t, ZEPHYRUM),
        (s32)PECULIUM_NIHIL_EMPTUM);
    CREDO_AEQUALIS_S32((s32)peculium_emere(&p, &m, &t, PECULIUM_MERCES),
        (s32)PECULIUM_NIHIL_EMPTUM);
    CREDO_AEQUALIS_S32(p.nummi, (s32)C);

    CREDO_GRADUS("plenum");
    p.res[PECULIUM_CALIGAE] = I;
    CREDO_AEQUALIS_S32((s32)peculium_emere(&p, &m, &t, I),
        (s32)PECULIUM_PLENUM);
    CREDO_AEQUALIS_S32(p.nummi, (s32)C);

    CREDO_GRADUS("remedium non servatur");
    CREDO_AEQUALIS_S32((s32)peculium_emere(&p, &m, &t, II),
        (s32)PECULIUM_EMPTUM);
    CREDO_AEQUALIS_S32(p.res[PECULIUM_REMEDIUM], ZEPHYRUM);

    CREDO_GRADUS("casus: pars nummorum perit, res manent");
    p.nummi = XI;
    CREDO_AEQUALIS_S32(peculium_cadere(&p, &m), (s32)V);
    CREDO_AEQUALIS_S32(p.nummi, (s32)VI);
    CREDO_AEQUALIS_S32(p.res[PECULIUM_CALIGAE], (s32)I);

    CREDO_GRADUS("termini");
    peculium_nummos_addere(&p, -100);
    CREDO_AEQUALIS_S32(p.nummi, ZEPHYRUM);
    peculium_nummos_addere(&p, 100000);
    CREDO_AEQUALIS_S32(p.nummi, (s32)PECULIUM_SUMMA);
}

interior vacuum
_sectio_formae (
    CredoContextus* c)
{
    PeculiumMores m = peculium_mores_ordinarii();
         Peculium p;
          Taberna t;

    (vacuum)c;
    memset(&t, ZEPHYRUM, magnitudo(t));
    t.merx[ZEPHYRUM]  = PECULIUM_FLOS;
    t.merx[I]         = PECULIUM_SPINA;
    t.merx[II]        = PECULIUM_BOLETUS;
    peculium_incipere(&p, C);

    CREDO_GRADUS("sine bestiola nihil mutandum, nihil solutum");
    CREDO_AEQUALIS_S32((s32)peculium_emere(&p, &m, &t, ZEPHYRUM),
        (s32)PECULIUM_PLENUM);
    CREDO_AEQUALIS_S32(p.nummi, (s32)C);

    CREDO_GRADUS("prima simplex mutatur, numerus idem");
    p.res[PECULIUM_ASSECLA] = II;
    CREDO_AEQUALIS_S32((s32)peculium_emere(&p, &m, &t, ZEPHYRUM),
        (s32)PECULIUM_EMPTUM);
    CREDO_AEQUALIS_S32((s32)peculium_emere(&p, &m, &t, I),
        (s32)PECULIUM_EMPTUM);
    CREDO_AEQUALIS_S32(p.res[PECULIUM_ASSECLA], (s32)II);
    CREDO_AEQUALIS_S32((s32)p.formae[ZEPHYRUM], (s32)ASSECLA_FLOS);
    CREDO_AEQUALIS_S32((s32)p.formae[I], (s32)ASSECLA_SPINA);

    CREDO_GRADUS("omnes mutatae: plenum");
    CREDO_AEQUALIS_S32((s32)peculium_emere(&p, &m, &t, II),
        (s32)PECULIUM_PLENUM);
}

interior vacuum
_sectio_auctus (
    CredoContextus* c)
{
    PeculiumMores m = peculium_mores_ordinarii();
     PugnaAthleta a;
     PugnaAthleta b;
         Peculium p;

    (vacuum)c;
    memset(&a, ZEPHYRUM, magnitudo(a));
    b = a;
    peculium_incipere(&p, C);

    CREDO_GRADUS("sine rebus nihil mutatur");
    peculium_augere(&p, &m, &a);
    CREDO_VERUM(memcmp(&a, &b, magnitudo(a)) == ZEPHYRUM);

    CREDO_GRADUS("par calceorum quodque triginta centesimas addit");
    p.res[PECULIUM_CALCEI]      = II;
    p.res[PECULIUM_CALIGAE]     = I;
    p.res[PECULIUM_PINNA]       = III;
    p.res[PECULIUM_CRYSTALLUS]  = II;
    peculium_augere(&p, &m, &a);
    CREDO_VERUM(fabs((f64)a.cursus_auctus - 0.6) < 1.0e-4);
    CREDO_VERUM(fabs((f64)a.saltus_auctus - 0.5) < 1.0e-4);
    CREDO_AEQUALIS_I32(a.saltus_additi, (i32)III);
    CREDO_AEQUALIS_I32(a.fugae_additae, (i32)II);
    CREDO_AEQUALIS_I32(a.fugae_paratae, (i32)II);

    CREDO_GRADUS("fuga consumpta non sponte redit; nova plena venit");
    a.fugae_paratae = ZEPHYRUM;
    peculium_augere(&p, &m, &a);
    CREDO_AEQUALIS_I32(a.fugae_paratae, ZEPHYRUM);
    p.res[PECULIUM_CRYSTALLUS] = III;
    peculium_augere(&p, &m, &a);
    CREDO_AEQUALIS_I32(a.fugae_paratae, (i32)I);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "fauces", _sectio_fauces, NIHIL, NIHIL, NIHIL, NIHIL },
    { "taberna", _sectio_taberna, NIHIL, NIHIL, NIHIL, NIHIL },
    { "emptio", _sectio_emptio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "formae", _sectio_formae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "auctus", _sectio_auctus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("peculium", SECTIONES);
}
