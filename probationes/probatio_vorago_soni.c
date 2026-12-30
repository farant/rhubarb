/* probatio_vorago_soni.c - soni voraginis: exempla, et quid quando
 * sonet. Instrumentum soni numquam aperitur
 */

#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "sonus.h"
#include "vorago_acta.h"
#include "vorago_campi.h"
#include "vorago_campus.h"
#include "vorago_caverna.h"
#include "vorago_dux.h"
#include "vorago_ludus.h"
#include "vorago_soni.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define GRADUS_LUDI       9000u
#define GRADUS_CAVERNAE   600u
#define GRADUS_IACTUS     240u
#define EXEMPLA_PER_GRADUM  \
    (SONUS_FREQUENTIA / VORAGO_GRADUS_PER_SECUNDAM)

interior vacuum
_sectio_exemplorum (
    CredoContextus* c)
{
    i32 g;
    i32 k;
    i32 j;

    per (g = ZEPHYRUM; g < VORAGO_SONI; g++)
    {
        VoragoSonusGenus genus = (VoragoSonusGenus)g;

        CREDO_VERUM (vorago_soni_titulus(genus)[ZEPHYRUM] != '\0');
        per (k = ZEPHYRUM; k < vorago_soni_variae(genus); k++)
        {
                      i32  n;
                      i32  m;
             constans f32* x = vorago_soni_exempla(genus, k, c->piscina,
                 &n);
             constans f32* y = vorago_soni_exempla(genus, k, c->piscina,
                 &m);
                      f64 apex   = 0.0;
                      f64 summa  = 0.0;

            CREDO_NECESSE (x && y);
            CREDO_AEQUALIS_I32 (n, m);
            CREDO_VERUM (memcmp(x, y, n * magnitudo(f32)) == ZEPHYRUM);
            CREDO_VERUM (n > SONUS_FREQUENTIA / XX);
            CREDO_VERUM (n < SONUS_FREQUENTIA);
            per (j = ZEPHYRUM; j < n; j++)
            {
                f64 a = fabs((f64)x[j]);

                apex   = a > apex ? a : apex;
                summa  += (f64)x[j];
            }
            CREDO_VERUM (apex < 0.95);
            CREDO_VERUM (apex > 0.3);
            CREDO_VERUM (fabs(summa / (f64)n) < 0.01);
            CREDO_VERUM (fabs((f64)x[n - I]) < 0.01);
        }
    }
}

interior vacuum
_sectio_voluminis (
    CredoContextus* c)
{
    i32 k;

    (vacuum)c;
    CREDO_VERUM (!(vorago_soni_lucrum(ZEPHYRUM) > 0.0f));
    per (k = I; k < VORAGO_SONI_VOLUMINA; k++)
    {
        CREDO_VERUM (vorago_soni_lucrum(k) > vorago_soni_lucrum(k - I));
    }
    CREDO_VERUM (vorago_soni_lucrum(k - I) < 1.0f);
    CREDO_VERUM (!(vorago_soni_lucrum(k + V)
        > vorago_soni_lucrum(k - I)));
}

interior b32
_parare (
    CredoContextus* c,
               i32  k,
      VoragoCampus* campus,
       VoragoLudus* ludus,
       VoragoAuris* auris)
{
    si (   !vorago_campus_legere(vorago_campi_textus(k), campus,
               c->piscina)
        || !vorago_ludus_creare(ludus, campus, NIHIL, c->piscina))
    {
        redde FALSUM;
    }
    vorago_aurem_parare(auris, ludus);
    redde VERUM;
}

/* iussa in alveum stereophonum plena voce miscet */
interior vacuum
_miscere (
                         f32* alveus,
                         i32  capacitas,
                         i32  gradus,
  constans VoragoSonusIussum* iussa,
                         i32  numerus,
                constans f32* exempla[VORAGO_SONI][VORAGO_SONI_VARIAE],
                         i32  mensurae[VORAGO_SONI]
                                  [VORAGO_SONI_VARIAE])
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
              i32 g        = (i32)iussa[k].genus;
              i32 v        = iussa[k].varia;
              i32 initium  = gradus * EXEMPLA_PER_GRADUM;
              f64 angulus  = ((f64)iussa[k].positio
                  + 1.0) * 0.7853981;
              f32 lucrum    = iussa[k].lucrum * vorago_soni_lucrum(
                  VORAGO_SONI_VOLUMINA - I);
              f32  sinister  = lucrum * (f32)cos(angulus);
              f32  dexter    = lucrum * (f32)sin(angulus);
     constans f32* x         = exempla[g][v];

        per (j = ZEPHYRUM; j < mensurae[g][v] && initium + j
            < capacitas; j++)
        {
            alveus[II * (initium + j)]      += sinister * x[j];
            alveus[II * (initium + j) + I]  += dexter * x[j];
        }
    }
}

/* campus totus cum acervo: quot quid sonet, et mixtura non rumpitur */
interior vacuum
_sectio_campi (
    CredoContextus* c)
{
     hic_manens VoragoCampus  campus;
     hic_manens  VoragoLudus  ludus;
    hic_manens VoragoCaverna  caverna;
           VoragoSonusIussum  iussa[VORAGO_SONI_GRADUS];
                 VoragoAuris  auris;
                   VoragoDux  dux;
                constans f32* exempla[VORAGO_SONI][VORAGO_SONI_VARIAE];
                         i32  mensurae[VORAGO_SONI][VORAGO_SONI_VARIAE];
                         i32  census[VORAGO_SONI];
                         f32* alveus;
                         i32  capacitas;
                         i32  k = vorago_campi_quaerere("forum");
                         i32  g;
                         i32  v;
                         i32  n;
                         i32  t = ZEPHYRUM;
                         i32  j;
                         i32  plurima  = ZEPHYRUM;
                         f64  apex     = 0.0;

    CREDO_NECESSE (k < vorago_campi_numerus());
    CREDO_NECESSE (_parare(c, k, &campus, &ludus, &auris));
    memset(census, ZEPHYRUM, magnitudo(census));
    memset(&dux, ZEPHYRUM, magnitudo(dux));
    per (g = ZEPHYRUM; g < VORAGO_SONI; g++)
    {
        per (v = ZEPHYRUM; v < vorago_soni_variae((VoragoSonusGenus)g);
            v++)
        {
            exempla[g][v] = vorago_soni_exempla((VoragoSonusGenus)g, v,
                c->piscina, &mensurae[g][v]);
        }
    }
    capacitas  = (GRADUS_LUDI + GRADUS_CAVERNAE) * EXEMPLA_PER_GRADUM;
    alveus     = (f32*)piscina_allocare(c->piscina,
        (memoriae_index)capacitas * II * magnitudo(f32));
    CREDO_NECESSE (alveus != NIHIL);
    memset(alveus, ZEPHYRUM, (memoriae_index)capacitas * II
        * magnitudo(f32));

    CREDO_GRADUS ("campus quietus tacet");
    per (; t < LX; t++)
    {
        VoragoVoluntas nulla;

        memset(&nulla, ZEPHYRUM, magnitudo(nulla));
        (vacuum)vorago_ludus_gradi(&ludus, &nulla, NIHIL);
        n = vorago_soni_ludi(&auris, &ludus, iussa);
        CREDO_AEQUALIS_I32 (n, ZEPHYRUM);
    }

    CREDO_GRADUS ("ludus totus");
    per (; !ludus.vicit && t < GRADUS_LUDI; t++)
    {
        VoragoVoluntas v_ducis = vorago_acta_rotundare(
            vorago_dux_voluntas(&dux, &ludus));

        v_ducis.iacit = FALSUM;
        (vacuum)vorago_ludus_gradi(&ludus, &v_ducis, NIHIL);
        n        = vorago_soni_ludi(&auris, &ludus, iussa);
        plurima  = n > plurima ? n : plurima;
        _miscere(alveus, capacitas, t, iussa, n, exempla, mensurae);
        per (j = ZEPHYRUM; j < n; j++)
        {
            census[iussa[j].genus]++;
            CREDO_VERUM (iussa[j].varia < vorago_soni_variae(
                iussa[j].genus));
            CREDO_VERUM (iussa[j].lucrum > 0.0f
                && !(iussa[j].lucrum > 1.0f));
            CREDO_VERUM (iussa[j].positio > -1.0f
                && iussa[j].positio < 1.0f);
        }
    }
    CREDO_VERUM (ludus.vicit);
    CREDO_VERUM (plurima < VORAGO_SONI_GRADUS);
    CREDO_AEQUALIS_I32 (census[VORAGO_SONUS_VICTORIA], I);
    CREDO_AEQUALIS_I32 (census[VORAGO_SONUS_IACTUS], ZEPHYRUM);
    CREDO_VERUM (census[VORAGO_SONUS_CRESCIT] > III);
    CREDO_VERUM (census[VORAGO_SONUS_ORA] > ZEPHYRUM);
    CREDO_VERUM (census[VORAGO_SONUS_CADIT] > ZEPHYRUM);
    n = census[VORAGO_SONUS_VORAT_PARVA]
        + census[VORAGO_SONUS_VORAT_MEDIA]
        + census[VORAGO_SONUS_VORAT_MAGNA]
        + census[VORAGO_SONUS_VORAT_INGENS];
    CREDO_VERUM (n > ludus.ordinis / III);
    CREDO_VERUM (n <= ludus.ordinis);

    CREDO_GRADUS ("acervus: ictus soli");
    CREDO_NECESSE (vorago_caverna_creare(&caverna, &ludus, c->piscina));
    memset(census, ZEPHYRUM, magnitudo(census));
    per (k = ZEPHYRUM; k < GRADUS_CAVERNAE; k++, t++)
    {
        vorago_caverna_gradi(&caverna, NIHIL);
        n = vorago_soni_cavernae(&auris, &caverna, iussa);
        _miscere(alveus, capacitas, t, iussa, n, exempla, mensurae);
        per (j = ZEPHYRUM; j < n; j++)
        {
            census[iussa[j].genus]++;
        }
    }
    CREDO_VERUM (census[VORAGO_SONUS_ICTUS] > V);
    CREDO_AEQUALIS_I32 (census[VORAGO_SONUS_VICTORIA]
        + census[VORAGO_SONUS_CADIT] + census[VORAGO_SONUS_IACTUS]
        + census[VORAGO_SONUS_CRESCIT], ZEPHYRUM);

    CREDO_GRADUS ("omnia simul plena voce sub limite");
    per (j = ZEPHYRUM; j < II * capacitas; j++)
    {
        f64 a = fabs((f64)alveus[j]);

        apex = a > apex ? a : apex;
    }
    CREDO_VERUM (apex < 1.0);
    CREDO_VERUM (apex > 0.3);
}

/* quod sursum iacitur suum sonum habet; campus iterum inceptus tacet */
interior vacuum
_sectio_iactus (
    CredoContextus* c)
{
    hic_manens VoragoCampus campus;
    hic_manens  VoragoLudus ludus;
          VoragoSonusIussum iussa[VORAGO_SONI_GRADUS];
                VoragoAuris auris;
                  VoragoDux dux;
                        i32 t;
                        i32 k;
                        i32 n;
                        i32 iactus = ZEPHYRUM;

    CREDO_NECESSE (_parare(c, vorago_campi_quaerere("lapicidina"),
        &campus, &ludus, &auris));
    CREDO_VERUM (ludus.mores.iactus > 0.0f);
    memset(&dux, ZEPHYRUM, magnitudo(dux));
    per (t = ZEPHYRUM; ludus.ordinis < III && t < GRADUS_LUDI; t++)
    {
        VoragoVoluntas v = vorago_acta_rotundare(vorago_dux_voluntas(
            &dux, &ludus));

        v.iacit = FALSUM;
        (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
        (vacuum)vorago_soni_ludi(&auris, &ludus, iussa);
    }
    CREDO_VERUM (ludus.ordinis >= III);
    per (t = ZEPHYRUM; t < GRADUS_IACTUS; t++)
    {
        VoragoVoluntas v;

        memset(&v, ZEPHYRUM, magnitudo(v));
        v.iacit = t == ZEPHYRUM;
        (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
        n = vorago_soni_ludi(&auris, &ludus, iussa);
        per (k = ZEPHYRUM; k < n; k++)
        {
            iactus += iussa[k].genus == VORAGO_SONUS_IACTUS ? I
                : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_I32 (iactus, I);
    vorago_ludus_incipere(&ludus);
    vorago_aurem_parare(&auris, &ludus);
    CREDO_AEQUALIS_I32 (vorago_soni_ludi(&auris, &ludus, iussa),
        ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "exempla", _sectio_exemplorum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "volumen", _sectio_voluminis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "campus", _sectio_campi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iactus", _sectio_iactus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("vorago_soni", SECTIONES);
}
