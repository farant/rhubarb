/* probatio_granitum_iuncturae.c - campus iuncturarum graniti:
 * normales ex directione et inclinatione, spatia in unitatibus
 * mundi, variatio, cellula puncti, plana et centrum cellulae. */

#include "latina.h"
#include "credo.h"
#include "genitor.h"
#include "granitum.h"
#include "granitum_iuncturae.h"

interior vacuum
_ordinaria (
    f32* v)
{
    i32 k;

    per (k = ZEPHYRUM; k < GRANITUM_PARAMETRA; k++)
    {
        v[k] = GRANITUM_FAMILIA.parametra[k].initialis;
    }
}

interior vacuum
_sectio_parare (
    CredoContextus* c)
{
    GranitumIuncturae i;
                  f32 v[GRANITUM_PARAMETRA];
                  i32 o;

    (vacuum)c;
    _ordinaria(v);
    CREDO_FALSUM (granitum_iuncturae_parare(NIHIL, I, &i));
    CREDO_FALSUM (granitum_iuncturae_parare(v, I, NIHIL));
    CREDO_VERUM (granitum_iuncturae_parare(v, VII, &i));
    CREDO_AEQUALIS_I32 (i.semen, VII);
    /* ordinaria: directio XX, angulus XC, inclinationes XC; spatia
     * VI, VIII et IV pedum = III, IV et II unitates */
    per (o = ZEPHYRUM; o < GRANITUM_IUNCTURAE_ORDINES; o++)
    {
        CREDO_F32_PROXIMUS (stereometria_longitudo(i.normales[o]),
            1.0f, 0.0001f);
    }
    CREDO_F32_PROXIMUS (i.normales[ZEPHYRUM].x, 0.9396926f, 0.0001f);
    CREDO_F32_PROXIMUS (i.normales[ZEPHYRUM].y, 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (i.normales[ZEPHYRUM].z, 0.3420201f, 0.0001f);
    CREDO_F32_PROXIMUS (i.normales[I].x, -0.3420201f, 0.0001f);
    CREDO_F32_PROXIMUS (i.normales[I].z, 0.9396926f, 0.0001f);
    CREDO_F32_PROXIMUS (i.normales[II].y, 1.0f, 0.0001f);
    CREDO_F32_PROXIMUS (i.spatia[ZEPHYRUM], 3.0f, 0.0001f);
    CREDO_F32_PROXIMUS (i.spatia[I], 4.0f, 0.0001f);
    CREDO_F32_PROXIMUS (i.spatia[II], 2.0f, 0.0001f);
    CREDO_F32_PROXIMUS (i.variatio, 0.3f, 0.0001f);
    /* directio 0: planum ad septentrionem tendit, normalis ad +x */
    v[GRANITUM_DIRECTIO] = 0.0f;
    CREDO_VERUM (granitum_iuncturae_parare(v, I, &i));
    CREDO_F32_PROXIMUS (i.normales[ZEPHYRUM].x, 1.0f, 0.0001f);
    CREDO_F32_PROXIMUS (i.normales[I].z, 1.0f, 0.0001f);
    /* angulus LX: normales angulum LX gradum faciunt */
    v[GRANITUM_ANGULUS] = 60.0f;
    CREDO_VERUM (granitum_iuncturae_parare(v, I, &i));
    CREDO_F32_PROXIMUS (stereometria_productum(i.normales[ZEPHYRUM],
        i.normales[I]), 0.5f, 0.0001f);
    /* inclinatio LXX: normalis cos LXX sursum fert; ordo alter
     * verticalis manet */
    v[GRANITUM_INCLINATIO_PRIMA] = 70.0f;
    CREDO_VERUM (granitum_iuncturae_parare(v, I, &i));
    CREDO_F32_PROXIMUS (i.normales[ZEPHYRUM].y, 0.3420201f, 0.0001f);
    CREDO_F32_PROXIMUS (i.normales[ZEPHYRUM].x, 0.9396926f, 0.0001f);
    CREDO_F32_PROXIMUS (i.normales[I].y, 0.0f, 0.0001f);
    v[GRANITUM_INCLINATIO_ALTERA] = 80.0f;
    CREDO_VERUM (granitum_iuncturae_parare(v, I, &i));
    CREDO_F32_PROXIMUS (i.normales[I].y, 0.1736482f, 0.0001f);
    /* extra fines coguntur */
    v[GRANITUM_SPATIUM_PRIMUM]    = 0.0f;
    v[GRANITUM_SPATIUM_ALTERUM]   = 9999.0f;
    v[GRANITUM_CRUSTA]            = -3.0f;
    v[GRANITUM_VARIATIO]          = 7.0f;
    v[GRANITUM_INCLINATIO_PRIMA]  = 10.0f;
    CREDO_VERUM (granitum_iuncturae_parare(v, I, &i));
    CREDO_F32_PROXIMUS (i.spatia[ZEPHYRUM], 0.25f, 0.0001f);
    CREDO_F32_PROXIMUS (i.spatia[I], 150.0f, 0.001f);
    CREDO_F32_PROXIMUS (i.spatia[II], 0.15f, 0.0001f);
    CREDO_F32_PROXIMUS (i.variatio, 1.0f, 0.0001f);
    CREDO_F32_PROXIMUS (i.normales[ZEPHYRUM].y, 0.3420201f, 0.0001f);
}

interior vacuum
_sectio_loci (
    CredoContextus* c)
{
    GranitumIuncturae i;
    GranitumIuncturae j;
                  f32 v[GRANITUM_PARAMETRA];
                  f32 maxima = 0.0f;
                  i32 mutata = ZEPHYRUM;
                  i32 o;
                  s32 k;

    (vacuum)c;
    _ordinaria(v);
    /* sine variatione: iunctura k ad k spatia iacet */
    v[GRANITUM_VARIATIO] = 0.0f;
    CREDO_VERUM (granitum_iuncturae_parare(v, III, &i));
    CREDO_F32_PROXIMUS (granitum_iuncturae_locus(&i, ZEPHYRUM,
        ZEPHYRUM), 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (granitum_iuncturae_locus(&i, ZEPHYRUM, V),
        15.0f, 0.0001f);
    CREDO_F32_PROXIMUS (granitum_iuncturae_locus(&i, I, -III),
        -12.0f, 0.0001f);
    CREDO_F32_PROXIMUS (granitum_iuncturae_locus(&i, II, IV), 8.0f,
        0.0001f);
    /* argumenta prava */
    CREDO_F32_PROXIMUS (granitum_iuncturae_locus(NIHIL, ZEPHYRUM, V),
        0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (granitum_iuncturae_locus(&i,
        GRANITUM_IUNCTURAE_ORDINES, V), 0.0f, 0.0001f);
    /* variatio plena: ordo servatur, nulla iunctura plus quam 0.45
     * spatii a loco suo abit, et aliquae longe abeunt */
    v[GRANITUM_VARIATIO] = 1.0f;
    CREDO_VERUM (granitum_iuncturae_parare(v, III, &i));
    CREDO_VERUM (granitum_iuncturae_parare(v, IV, &j));
    per (o = ZEPHYRUM; o < GRANITUM_IUNCTURAE_ORDINES; o++)
    {
        per (k = -XL; k < XL; k++)
        {
            f32 locus = granitum_iuncturae_locus(&i, (i32)o, k);
            f32 error = locus / i.spatia[o] - (f32)k;

            error   = error < 0.0f ? -error : error;
            maxima  = error > maxima ? error : maxima;
            CREDO_VERUM (error <= 0.4501f);
            CREDO_VERUM (granitum_iuncturae_locus(&i, (i32)o, k + I)
                > locus);
            /* idem semen, idem locus; aliud semen, alius */
            CREDO_VERUM (granitum_iuncturae_locus(&i, (i32)o, k)
                == locus);
            si (granitum_iuncturae_locus(&j, (i32)o, k) != locus)
            {
                mutata++;
            }
        }
    }
    CREDO_VERUM (maxima > 0.40f);
    CREDO_VERUM (mutata > CC);
    /* variatio dimidia: error dimidius */
    v[GRANITUM_VARIATIO] = 0.5f;
    CREDO_VERUM (granitum_iuncturae_parare(v, III, &j));
    per (k = -XL; k < XL; k++)
    {
        f32 plenus = granitum_iuncturae_locus(&i, ZEPHYRUM, k)
            - (f32)k * 3.0f;
        f32 dimidius = granitum_iuncturae_locus(&j, ZEPHYRUM, k)
            - (f32)k * 3.0f;

        CREDO_F32_PROXIMUS (dimidius, plenus * 0.5f, 0.0002f);
    }
    /* ordines fortuita sua habent */
    mutata                       = ZEPHYRUM;
    v[GRANITUM_SPATIUM_ALTERUM]  = v[GRANITUM_SPATIUM_PRIMUM];
    CREDO_VERUM (granitum_iuncturae_parare(v, III, &j));
    per (k = -XL; k < XL; k++)
    {
        si (granitum_iuncturae_locus(&j, ZEPHYRUM, k)
            != granitum_iuncturae_locus(&j, I, k))
        {
            mutata++;
        }
    }
    CREDO_VERUM (mutata > LX);
}

interior vacuum
_sectio_cellula (
    CredoContextus* c)
{
     GranitumIuncturae i;
      PolyhedrumPlanum plana[VI];
      PolyhedrumPlanum vicina[VI];
      PolyhedrumFacies facies[VI];
    StereometriaVector centrum;
                   f32 v[GRANITUM_PARAMETRA];
                   s32 indices[GRANITUM_IUNCTURAE_ORDINES];
                   s32 inventi[GRANITUM_IUNCTURAE_ORDINES];
                   i32 o;
                   i32 k;
                   s32 a;
                   s32 b;

    (vacuum)c;
    _ordinaria(v);
    v[GRANITUM_VARIATIO]           = 1.0f;
    v[GRANITUM_ANGULUS]            = 70.0f;
    v[GRANITUM_INCLINATIO_PRIMA]   = 76.0f;
    v[GRANITUM_INCLINATIO_ALTERA]  = 82.0f;
    CREDO_VERUM (granitum_iuncturae_parare(v, XI, &i));
    per (a = -VI; a <= VI; a += III)
    {
        per (b = -V; b <= V; b += II)
        {
            indices[ZEPHYRUM] = a;
            indices[I] = b;
            indices[II] = a + b;
            centrum = granitum_iuncturae_centrum(&i, indices);
            granitum_iuncturae_plana(&i, indices, plana);
            per (o = ZEPHYRUM; o < GRANITUM_IUNCTURAE_ORDINES; o++)
            {
                f32 d = stereometria_productum(i.normales[o], centrum);
                f32 imus = granitum_iuncturae_locus(&i, o, indices[o]);
                f32 summus = granitum_iuncturae_locus(&i, o,
                    indices[o] + I);

                /* centrum in medio duarum iuncturarum */
                CREDO_F32_PROXIMUS (d, (imus + summus) * 0.5f, 0.001f);
                /* plana: inferius versum, superius rectum */
                CREDO_F32_PROXIMUS (plana[II * o].distantia, -imus,
                    0.0001f);
                CREDO_F32_PROXIMUS (plana[II * o + I].distantia,
                    summus, 0.0001f);
                CREDO_F32_PROXIMUS (stereometria_productum(
                    plana[II * o].normalis, i.normales[o]), -1.0f,
                    0.0001f);
                CREDO_F32_PROXIMUS (stereometria_productum(
                    plana[II * o + I].normalis, i.normales[o]), 1.0f,
                    0.0001f);
            }
            per (k = ZEPHYRUM; k < VI; k++)
            {
                /* centrum intra omnia plana */
                CREDO_VERUM (stereometria_productum(plana[k].normalis,
                    centrum) < plana[k].distantia);
            }
            /* punctum centri cellulam suam reddit */
            granitum_iuncturae_cellula(&i, centrum, inventi);
            CREDO_AEQUALIS_S32 (inventi[ZEPHYRUM], indices[ZEPHYRUM]);
            CREDO_AEQUALIS_S32 (inventi[I], indices[I]);
            CREDO_AEQUALIS_S32 (inventi[II], indices[II]);
            /* cellula solidum sex facierum quadrilaterarum est */
            CREDO_AEQUALIS_I32 (polyhedrum_facies(plana, VI, 500.0f,
                facies), VI);
            per (k = ZEPHYRUM; k < VI; k++)
            {
                CREDO_AEQUALIS_I32 (facies[k].angulorum, IV);
            }
            /* cellula vicina planum commune habet: latus superius
             * huius = latus inferius illius, versum */
            indices[ZEPHYRUM]++;
            granitum_iuncturae_plana(&i, indices, vicina);
            CREDO_F32_PROXIMUS (vicina[ZEPHYRUM].distantia,
                -plana[I].distantia, 0.0001f);
            CREDO_F32_PROXIMUS (vicina[II].distantia,
                plana[II].distantia, 0.0001f);
        }
    }
    /* punctum prope iuncturam: cellula recta utrimque */
    v[GRANITUM_DIRECTIO]           = 0.0f;
    v[GRANITUM_ANGULUS]            = 90.0f;
    v[GRANITUM_INCLINATIO_PRIMA]   = 90.0f;
    v[GRANITUM_INCLINATIO_ALTERA]  = 90.0f;
    CREDO_VERUM (granitum_iuncturae_parare(v, XI, &i));
    per (a = -XX; a < XX; a++)
    {
        f32 locus = granitum_iuncturae_locus(&i, ZEPHYRUM, a);

        granitum_iuncturae_cellula(&i, stereometria_vector(
            locus + 0.01f, 0.5f, 0.5f), inventi);
        CREDO_AEQUALIS_S32 (inventi[ZEPHYRUM], a);
        granitum_iuncturae_cellula(&i, stereometria_vector(
            locus - 0.01f, 0.5f, 0.5f), inventi);
        CREDO_AEQUALIS_S32 (inventi[ZEPHYRUM], a - I);
    }
    /* NIHIL non ruit */
    granitum_iuncturae_cellula(NIHIL, centrum, inventi);
    granitum_iuncturae_cellula(&i, centrum, NIHIL);
    granitum_iuncturae_plana(NIHIL, indices, plana);
    granitum_iuncturae_plana(&i, NIHIL, plana);
    granitum_iuncturae_plana(&i, indices, NIHIL);
    centrum = granitum_iuncturae_centrum(NIHIL, indices);
    CREDO_F32_PROXIMUS (stereometria_longitudo(centrum), 0.0f,
        0.0001f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "parare", _sectio_parare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "loci", _sectio_loci, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cellula", _sectio_cellula, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("granitum_iuncturae", SECTIONES);
}
