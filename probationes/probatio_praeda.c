/* probatio_praeda.c - nummi sparsi, iacentes, capti */

#include "latina.h"
#include "credo.h"
#include "praeda.h"
#include "pugna_mores.h"
#include <stdio.h>
#include <string.h>

interior PugnaVoluntas
_quies (vacuum)
{
    PugnaVoluntas v;

    memset(&v, ZEPHYRUM, magnitudo(v));
    redde v;
}

/* conclave sine undis, athleta in (x, z) */
interior vacuum
_incipere (
         Pugna* p,
    PugnaMores* m,
           f32  x,
           f32  z)
{
    *m = pugna_mores_ordinarii();
    pugna_incipere(p, m, 24.0f, 24.0f, I, VII);
    p->undae_mora            = 1.0e9f;
    p->athletae[ZEPHYRUM].x  = x;
    p->athletae[ZEPHYRUM].z  = z;
}

interior s32
_gradus (
     Praeda* praeda,
      Pugna* p,
 PugnaMores* m,
        i32  numerus)
{
      PraedaMores mores  = praeda_mores_ordinarii();
    PugnaVoluntas v      = _quies();
              s32 capti  = ZEPHYRUM;
              i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        pugna_gradi(p, m, &v, PUGNA_DT);
        capti += praeda_gradi(praeda, &mores, p, PUGNA_DT);
    }
    redde capti;
}

interior vacuum
_sectio_captio (
    CredoContextus* c)
{
        Pugna p;
   PugnaMores m;
       Praeda praeda;
          i32 alti = ZEPHYRUM;
          i32 k;

    (vacuum)c;
    _incipere(&p, &m, -9.0f, -9.0f);
    praeda_incipere(&praeda, VII);
    CREDO_GRADUS("procul iacent in solo");
    praeda_spargere(&praeda, 5.0f, 0.0f, 5.0f, V);
    CREDO_AEQUALIS_I32(praeda_numerus(&praeda), (i32)V);
    CREDO_AEQUALIS_S32(_gradus(&praeda, &p, &m, CCC), ZEPHYRUM);
    CREDO_AEQUALIS_I32(praeda_numerus(&praeda), (i32)V);
    per (k = ZEPHYRUM; k < V; k++)
    {
        alti += praeda.nummi[k].y > 0.05f || praeda.nummi[k].y < 0.0f
            ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(alti, ZEPHYRUM);

    CREDO_GRADUS("volans proximus legitur, recens nondum");
    {
        f32 l[III];

        CREDO_FALSUM(praeda_volantem_legere(&praeda, -9.0f, 0.0f, -9.0f,
            3.0f, l));
        CREDO_VERUM(praeda_volantem_legere(&praeda, 5.0f, 0.0f, 5.0f,
            3.0f, l));
        CREDO_VERUM(l[I] < 0.05f);
        praeda_spargere(&praeda, -9.0f, 0.0f, -9.0f, I);
        CREDO_FALSUM(praeda_volantem_legere(&praeda, -9.0f, 0.0f, -9.0f,
            3.0f, l));
        praeda_incipere(&praeda, VII);
        praeda_spargere(&praeda, 5.0f, 0.0f, 5.0f, V);
        CREDO_AEQUALIS_S32(_gradus(&praeda, &p, &m, C), ZEPHYRUM);
    }

    CREDO_GRADUS("propinquus omnes capit, quemque semel");
    p.athletae[ZEPHYRUM].x = 5.0f;
    p.athletae[ZEPHYRUM].z = 3.0f;
    CREDO_AEQUALIS_S32(_gradus(&praeda, &p, &m, C), (s32)V);
    CREDO_AEQUALIS_I32(praeda_numerus(&praeda), ZEPHYRUM);

    CREDO_GRADUS("iacens non capit");
    praeda_spargere(&praeda, 5.0f, 0.0f, 3.0f, I);
    p.athletae[ZEPHYRUM].actus = PUGNA_IACET;
    CREDO_AEQUALIS_S32(_gradus(&praeda, &p, &m, C), ZEPHYRUM);

    CREDO_GRADUS("series plena: vetustissimi cedunt");
    praeda_spargere(&praeda, 5.0f, 0.0f, 5.0f, C);
    CREDO_AEQUALIS_I32(praeda_numerus(&praeda), PRAEDA_NUMMI);
}

interior vacuum
_sectio_mors (
    CredoContextus* c)
{
         Pugna p;
         Pugna q;
    PugnaMores m;
        Praeda praeda;
   PraedaMores mores     = praeda_mores_ordinarii();
           i32 spargunt  = ZEPHYRUM;
           i32 nummi     = ZEPHYRUM;
           i32 k;

    (vacuum)c;
    CREDO_GRADUS("victae interdum spargunt; certamen ipsum manet");
    _incipere(&p, &m, -9.0f, -9.0f);
    praeda_incipere(&praeda, VII);
    per (k = ZEPHYRUM; k < C; k++)
    {
        i32 numerus;
        i32 j;
        /* parva: magna in duas partitur, non moritur */
        i32 b = pugna_creaturam_addere(&p, &m, PUGNA_LIMAX, 0.6f, 6.0f,
            6.0f);

        CREDO_NECESSE(b != PUGNA_NEMO);
        p.creaturae[b].motus = PUGNA_QUIESCIT;
        (vacuum)pugna_creaturam_percutere(&p, &m, b, L, 1.0f, 0.0f,
            0.0f);
        q = p;
        /* ut in ludo: quem alius vicit eodem gradu spargit */
        (vacuum)praeda_gradi(&praeda, &mores, &p, PUGNA_DT);
        (vacuum)_gradus(&praeda, &p, &m, LX);
        per (j = ZEPHYRUM; j < LX; j++)
        {
            PugnaVoluntas v = _quies();

            pugna_gradi(&q, &m, &v, PUGNA_DT);
        }
        CREDO_NECESSE(pugna_signatura(&p) == pugna_signatura(&q));
        numerus   = praeda_numerus(&praeda);
        spargunt  += numerus > ZEPHYRUM ? I : ZEPHYRUM;
        nummi     += numerus;
        CREDO_NECESSE(numerus <= III);
        memset(praeda.nummi, ZEPHYRUM, magnitudo(praeda.nummi));
        memset(p.creaturae, ZEPHYRUM, magnitudo(p.creaturae));
    }
    imprimere("ex C victis spargunt %u, nummi %u\n", spargunt, nummi);
    CREDO_VERUM(spargunt > XL && spargunt < LXXX);
    CREDO_VERUM(nummi > spargunt);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "captio", _sectio_captio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mors", _sectio_mors, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("praeda", SECTIONES);
}
