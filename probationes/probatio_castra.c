/* probatio_castra.c - castra mercatorum: loca ex semine, index, res */

#include "latina.h"
#include "ambulator_castra.h"
#include "ambulator_silva.h"
#include "castra.h"
#include "credo.h"
#include "piscina.h"
#include "statua_locatae.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define LATUS      IV          /* cellae -IV .. III */

/* loca: idonea, in cella sua, eadem semper, generum variorum */
interior vacuum
probare_loca (
    vacuum)
{
    TerrenumRegio regio = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
           Castra castra;
           Castra iterum;
      CastraMores mores        = castra_mores_ordinarii();
              i32 generum[IV]  = { 0, 0, 0, 0 };
              i32 numerus      = ZEPHYRUM;
              i32 mala         = ZEPHYRUM;
              i32 inaequalia   = ZEPHYRUM;
              s32 i;
              s32 j;

    per (j = -LATUS; j < LATUS; j++)
    {
        per (i = -LATUS; i < LATUS; i++)
        {
            b32 inventa = castra_cellae(VII, mores, &regio, i, j,
                &castra);

            si (castra_cellae(VII, mores, &regio, i, j, &iterum)
                != inventa)
            {
                inaequalia++;
            }
            si (!inventa)
            {
                perge;
            }
            numerus++;
            generum[castra.genus]++;
            si (   castra.x     != iterum.x || castra.z != iterum.z
                || castra.semen != iterum.semen)
            {
                inaequalia++;
            }
            si (   !castra_locus_aptus(&regio, castra.x, castra.z)
                || floor((f64)(castra.x / CASTRA_CELLA)) != (f64)i
                || floor((f64)(castra.z / CASTRA_CELLA)) != (f64)j
                || fabs((f64)(castra.frons_x * castra.frons_x
                       + castra.frons_z * castra.frons_z) - 1.0)
                    > 0.01)
            {
                mala++;
            }
        }
    }
    CREDO_AEQUALIS_I32(mala, ZEPHYRUM);
    CREDO_AEQUALIS_I32(inaequalia, ZEPHYRUM);
    CREDO_VERUM(numerus >= III);
    CREDO_VERUM(numerus <= XX);
    /* pleraque ad aliquid insigne, pauca in prato */
    CREDO_VERUM(numerus - generum[CASTRA_IN_PRATO]
        > generum[CASTRA_IN_PRATO]);
}

/* parte nulla castra nulla */
interior vacuum
probare_nulla (
    vacuum)
{
    TerrenumRegio regio = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
           Castra castra;
      CastraMores mores;
              i32 k;

    mores.pars   = 0.0f;
    mores.prata  = 1.0f;
    per (k = ZEPHYRUM; k < X; k++)
    {
        CREDO_FALSUM(castra_cellae(VII, mores, &regio, (s32)k, ZEPHYRUM,
            &castra));
    }
}

/* index per gradus eadem reddit ac cella tota; finitur et quiescit */
interior vacuum
probare_indicem (
    vacuum)
{
    TerrenumRegio regio = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
      CastraIndex index;
      CastraMores mores;
              i32 vocatus = ZEPHYRUM;
              i32 k;

    castra_indicem_incipere(&index, VII);
    CREDO_FALSUM(castra_index_quietus(&index));
    dum (!castra_index_quietus(&index) && vocatus < 1000)
    {
        (vacuum)castra_indicem_curare(&index, &regio, 10.0f, 10.0f);
        vocatus++;
    }
    CREDO_VERUM(castra_index_quietus(&index));
    /* mores iidem nihil turbant; alii omnia denuo quaerunt */
    mores = castra_mores_ordinarii();
    castra_mores_ponere(&index, &mores);
    CREDO_VERUM(castra_index_quietus(&index));
    mores.prata = 1.0f;
    castra_mores_ponere(&index, &mores);
    CREDO_FALSUM(castra_index_quietus(&index));
    dum (!castra_index_quietus(&index) && vocatus < 2000)
    {
        (vacuum)castra_indicem_curare(&index, &regio, 10.0f, 10.0f);
        vocatus++;
    }
    per (k = ZEPHYRUM; k < CASTRA_VICINA; k++)
    {
        constans CastraCella* c = &index.cellae[k];
                      Castra  directa;
                         b32  inventa;

        inventa = castra_cellae(index.semen, index.mores, &regio,
            c->cella_x, c->cella_z, &directa);
        CREDO_VERUM(c->lecta);
        CREDO_AEQUALIS_I32((i32)c->adsunt, (i32)inventa);
        si (inventa && c->adsunt)
        {
            CREDO_VERUM(directa.x == c->castra.x);
            CREDO_VERUM(directa.z == c->castra.z);
        }
    }
}

/* prope: tentorium cum corporibus, res, motus; procul nihil */
interior vacuum
probare_res (
    Piscina* piscina)
{
      hic_manens AmbulatorCastra  a;
                   TerrenumRegio  regio;
           StatuaLocatarumNumeri  numeri;
                   StatuaLocatae* index;
                 constans Castra* c      = NIHIL;
                   PeculiumMores  mores  = peculium_mores_ordinarii();
                        Peculium  p;
                             f32  x       = 0.0f;
                             i32  k;

    regio = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    peculium_incipere(&p, C);
    index = statua_locatae_creare(piscina, C);
    CREDO_NON_NIHIL(index);
    CREDO_VERUM(ambulator_castra_incipere(&a, piscina, VII, NIHIL));
    /* ambulare donec castra adsint */
    per (k = ZEPHYRUM; k < XX && !c; k++, x += CASTRA_CELLA)
    {
        ambulator_castra_omnia(&a, &regio, x, 0.0f);
        c = castra_proxima(&a.index, x, 0.0f);
    }
    CREDO_NON_NIHIL(c);
    si (!c || !index)
    {
        redde;
    }
    ambulator_castra_omnia(&a, &regio, c->x, c->z);
    CREDO_VERUM(a.numerus >= I);
    per (k = ZEPHYRUM; k < a.numerus; k++)
    {
        CREDO_NON_NIHIL(a.picturae[k].statua);
        CREDO_NON_NIHIL(a.gressus[k]);
    }
    CREDO_FALSUM(ambulator_castra_curare(&a, &regio, c->x, c->z));
    CREDO_VERUM(ambulator_castra_gradui(&a, &p, &mores, c->x + 3.0f,
        c->z, 0.016f));
    statua_locatae_vacare(index);
    ambulator_castra_locare(&a, index);
    statua_locatae_numeri(index, &numeri);
    CREDO_VERUM(numeri.numerus >= III);

    CREDO_FALSUM(ambulator_castra_gradui(&a, &p, &mores,
        c->x + 5000.0f, c->z, 0.016f));
    statua_locatae_vacare(index);
    ambulator_castra_locare(&a, index);
    statua_locatae_numeri(index, &numeri);
    CREDO_AEQUALIS_I32(numeri.numerus, ZEPHYRUM);
}

/* emptio apud castra: ictus consumitur, res capitur, merx vendita
 * manet etiam postquam abiit et rediit */
interior vacuum
probare_tabernam (
    Piscina* piscina)
{
    hic_manens AmbulatorCastra  a;
                 TerrenumRegio  regio;
                 PeculiumMores  mores = peculium_mores_ordinarii();
                      Peculium  p;
               constans Castra* c     = NIHIL;
                           f32  x     = 0.0f;
                           s32  vita  = I;
                           b32  emptum;
                           i32  summa   = ZEPHYRUM;
                           i32  k;

    regio = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    peculium_incipere(&p, M);
    CREDO_VERUM(ambulator_castra_incipere(&a, piscina, VII, NIHIL));
    per (k = ZEPHYRUM; k < XX && !c; k++, x += CASTRA_CELLA)
    {
        ambulator_castra_omnia(&a, &regio, x, 0.0f);
        c = castra_proxima(&a.index, x, 0.0f);
    }
    si (!c)
    {
        CREDO_VERUM(FALSUM);
        redde;
    }
    /* longe a mercibus: ictus ferit, non emit */
    (vacuum)ambulator_castra_gradui(&a, &p, &mores, c->x, c->z, 0.016f);
    CREDO_FALSUM(ambulator_castra_emere(&a, &p, &mores, &vita, V,
        &emptum));
    per (k = ZEPHYRUM; k < PECULIUM_MERCES; k++)
    {
        (vacuum)ambulator_castra_gradui(&a, &p, &mores,
            a.loca[k][ZEPHYRUM], a.loca[k][I], 0.016f);
        CREDO_AEQUALIS_S32(a.mercatura.ad_mercem, (s32)k);
        CREDO_VERUM(ambulator_castra_emere(&a, &p, &mores, &vita, V,
            &emptum));
        summa += emptum ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(summa, PECULIUM_MERCES);
    CREDO_VERUM(p.nummi < M);
    (vacuum)ambulator_castra_gradui(&a, &p, &mores, c->x + 5000.0f,
        c->z, 0.016f);
    CREDO_FALSUM(ambulator_castra_emere(&a, &p, &mores, &vita, V,
        &emptum));
    (vacuum)ambulator_castra_gradui(&a, &p, &mores,
        a.loca[I][ZEPHYRUM], a.loca[I][I], 0.016f);
    CREDO_AEQUALIS_I32(mercatura_venditae(&a.mercatura),
        PECULIUM_MERCES);
    CREDO_AEQUALIS_S32(a.mercatura.ad_mercem, MERCATURA_NULLA);
}

s32
principale (
    vacuum)
{
    Piscina* piscina = piscina_generare_dynamicum("probatio_castra",
        1048576);
        b32 praeteritus;

    credo_aperire(piscina);
    probare_loca();
    probare_nulla();
    probare_indicem();
    probare_res(piscina);
    probare_tabernam(piscina);
    credo_imprimere_compendium();
    praeteritus = credo_omnia_praeterierunt();
    credo_claudere();
    piscina_destruere(piscina);
    redde praeteritus ? ZEPHYRUM : I;
}
