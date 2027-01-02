/* probatio_gramen.c - Probationes graminis (gramen.h): ubi crescat,
 * statua tesserae (laminae, radices in faciebus soli, coordinatae),
 * densitas, tesserae vicinae sine iteratione.
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "ambulator_silva.h"
#include "gramen.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define LATUS    32.0f
#define SPATIUM  VI      /* tesserae in quamque partem quaesitae */
#define PISCINA_LABORIS ((memoriae_index)IV * MXXIV * MXXIV)

/* textura soli ficta: IV x IV pixela grisea, in piscina sectionis */
interior Imago
_solum (
    Piscina* piscina)
{
    Imago imago;

    memset(&imago, ZEPHYRUM, magnitudo(imago));
    imago.pixela = (i8*)piscina_allocare(piscina, IV * IV * IV);
    si (!imago.pixela)
    {
        redde imago;
    }
    memset(imago.pixela, 0x80, IV * IV * IV);
    imago.latitudo = IV;
    imago.altitudo = IV;
    redde imago;
}

/* altitudo faciei soli (passus I) in (x, z) */
interior f32
_facies (
    constans TerrenumRegio* r,
                       f32  x,
                       f32  z)
{
    f32 px   = (f32)floor((f64)x);
    f32 p_z  = (f32)floor((f64)z);

    redde terrenum_faciei_altitudo(terrenum_altitudo(r, px, p_z),
        terrenum_altitudo(r, px + 1.0f, p_z),
        terrenum_altitudo(r, px + 1.0f, p_z + 1.0f),
        terrenum_altitudo(r, px, p_z + 1.0f), x - px, z - p_z,
        NIHIL, NIHIL);
}

/* altitudo minima angulorum tesserae */
interior f32
_altitudo_minima (
    constans TerrenumRegio* r,
                       f32  x0,
                       f32  z0)
{
    f32 minima = 1.0e9f;
    i32 ix;
    i32 i_z;

    per (i_z = ZEPHYRUM; i_z <= XXXII; i_z += IV)
    {
        per (ix = ZEPHYRUM; ix <= XXXII; ix += IV)
        {
            f32 h = terrenum_altitudo(r, x0 + (f32)ix, z0 + (f32)i_z);

            si (h < minima)
            {
                minima = h;
            }
        }
    }
    redde minima;
}


    /* ==================================================
     * ARGUMENTA
     * ================================================== */

/* GramenPars: nihil intra quinque a medio; 'datum' NIHIL: omnia */
interior f32
_pars_orbis (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans f32* m = (constans f32*)datum;

    redde m && (x - m[ZEPHYRUM]) * (x - m[ZEPHYRUM])
        + (z - m[I]) * (z - m[I]) < 25.0f ? 0.0f : 1.0f;
}

/* locus exceptus: intra eum nullum, extra idem gramen octetim */
interior vacuum
_sectio_pars (
    CredoContextus* c)
{
    TerrenumRegio r      = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
      GramenMores mores  = gramen_mores_ordinarii();
            Imago solum  = _solum(c->piscina);
              f32 medium[II];
          Statua* totum;
          Statua* idem;
          Statua* pars;
              i32 k;
              i32 j = ZEPHYRUM;

    totum = gramen_tesseram_struere(&r, 0.0f, 0.0f, LATUS, 1.0f,
        &mores, &solum, c->piscina, NIHIL);
    CREDO_NECESSE (totum != NIHIL);
    mores.pars  = _pars_orbis;
    idem        = gramen_tesseram_struere(&r, 0.0f, 0.0f, LATUS, 1.0f,
        &mores, &solum, c->piscina, NIHIL);
    CREDO_NECESSE (idem != NIHIL);
    CREDO_NECESSE (idem->verticum == totum->verticum);
    CREDO_VERUM (memcmp(idem->positiones, totum->positiones,
        (memoriae_index)totum->verticum * III * magnitudo(f32))
            == ZEPHYRUM);
    medium[ZEPHYRUM]    = totum->positiones[ZEPHYRUM];
    medium[I]           = totum->positiones[II];
    mores.partis_datum  = medium;
    pars = gramen_tesseram_struere(&r, 0.0f, 0.0f, LATUS, 1.0f,
        &mores, &solum, c->piscina, NIHIL);
    CREDO_NECESSE (pars != NIHIL);
    CREDO_VERUM (pars->verticum < totum->verticum);
    /* partis vertices omnes in toto sunt, eodem ordine */
    per (k = ZEPHYRUM; k < pars->verticum; k++)
    {
        dum (j < totum->verticum && memcmp(&pars->positiones[k * III],
            &totum->positiones[j * III], III * magnitudo(f32))
                != ZEPHYRUM)
        {
            j++;
        }
        j++;
    }
    CREDO_VERUM (j <= totum->verticum);
}

interior vacuum
_sectio_argumenta (
    CredoContextus* c)
{
    TerrenumRegio r      = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
      GramenMores mores  = gramen_mores_ordinarii();
      GramenMores prava;
            Imago solum  = _solum(c->piscina);
            Imago vacua;
     GramenNumeri numeri;

    CREDO_VERUM (mores.densitas >= GRAMEN_DENSITAS_MINIMA
        && mores.densitas <= GRAMEN_DENSITAS_MAXIMA);
    CREDO_VERUM (mores.laminae >= I
        && mores.laminae <= GRAMEN_LAMINAE_MAXIMAE);
    CREDO_VERUM (mores.altitudo > 0.0f && mores.latitudo > 0.0f);

    CREDO_NIHIL (gramen_tesseram_struere(NIHIL, 0.0f, 0.0f, LATUS,
        1.0f, &mores, &solum, c->piscina, NIHIL));
    CREDO_NIHIL (gramen_tesseram_struere(&r, 0.0f, 0.0f, LATUS,
        1.0f, NIHIL, &solum, c->piscina, NIHIL));
    CREDO_NIHIL (gramen_tesseram_struere(&r, 0.0f, 0.0f, LATUS,
        1.0f, &mores, NIHIL, c->piscina, NIHIL));
    CREDO_NIHIL (gramen_tesseram_struere(&r, 0.0f, 0.0f, LATUS,
        1.0f, &mores, &solum, NIHIL, NIHIL));
    CREDO_NIHIL (gramen_tesseram_struere(&r, 0.0f, 0.0f, 0.0f,
        1.0f, &mores, &solum, c->piscina, NIHIL));
    CREDO_NIHIL (gramen_tesseram_struere(&r, 0.0f, 0.0f, LATUS,
        0.0f, &mores, &solum, c->piscina, NIHIL));
    vacua         = solum;
    vacua.pixela  = NIHIL;
    CREDO_NIHIL (gramen_tesseram_struere(&r, 0.0f, 0.0f, LATUS,
        1.0f, &mores, &vacua, c->piscina, NIHIL));

    prava           = mores;
    prava.densitas  = 0.1f;
    CREDO_NIHIL (gramen_tesseram_struere(&r, 0.0f, 0.0f, LATUS,
        1.0f, &prava, &solum, c->piscina, NIHIL));
    prava.densitas  = 17.0f;
    CREDO_NIHIL (gramen_tesseram_struere(&r, 0.0f, 0.0f, LATUS,
        1.0f, &prava, &solum, c->piscina, NIHIL));
    prava          = mores;
    prava.laminae  = ZEPHYRUM;
    CREDO_NIHIL (gramen_tesseram_struere(&r, 0.0f, 0.0f, LATUS,
        1.0f, &prava, &solum, c->piscina, NIHIL));
    prava.laminae   = GRAMEN_LAMINAE_MAXIMAE + I;
    CREDO_NIHIL (gramen_tesseram_struere(&r, 0.0f, 0.0f, LATUS,
        1.0f, &prava, &solum, c->piscina, NIHIL));
    prava           = mores;
    prava.altitudo  = 0.0f;
    CREDO_NIHIL (gramen_tesseram_struere(&r, 0.0f, 0.0f, LATUS,
        1.0f, &prava, &solum, c->piscina, NIHIL));
    prava             = mores;
    prava.latitudo    = -1.0f;
    numeri.caespites  = VII;
    numeri.triangula  = VII;
    CREDO_NIHIL (gramen_tesseram_struere(&r, 0.0f, 0.0f, LATUS,
        1.0f, &prava, &solum, c->piscina, &numeri));
    /* numeri etiam cum NIHIL redditur implentur */
    CREDO_AEQUALIS_I32 (numeri.caespites, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (numeri.triangula, ZEPHYRUM);
}

/* tesseram herbosissimam inter vicinas quaerere */
interior Statua*
_pratum (
    CredoContextus* c,
    constans TerrenumRegio* r,
      constans GramenMores* mores,
            constans Imago* solum,
                       f32* x0,
                       f32* z0,
              GramenNumeri* numeri)
{
    Statua* optima = NIHIL;
       s32  tx;
       s32  t_z;

    memset(numeri, ZEPHYRUM, magnitudo(*numeri));
    per (t_z = -(s32)SPATIUM; t_z <= (s32)SPATIUM; t_z++)
    {
        per (tx = -(s32)SPATIUM; tx <= (s32)SPATIUM; tx++)
        {
            GramenNumeri  n;
                 Piscina* labor = piscina_generare_dynamicum(
                     "gramen labor", PISCINA_LABORIS);

            /* in piscina laboris numeratur: CLXIX prata in piscina
             * sectionis tectum memoriae credonis superabant */
            (vacuum)gramen_tesseram_struere(r, (f32)tx * LATUS,
                (f32)t_z * LATUS, LATUS, 1.0f, mores, solum, labor,
                &n);
            piscina_destruere(labor);
            si (n.caespites > numeri->caespites)
            {
                *numeri  = n;
                *x0      = (f32)tx * LATUS;
                *z0      = (f32)t_z * LATUS;
            }
        }
    }
    si (numeri->caespites > ZEPHYRUM)
    {
        optima = gramen_tesseram_struere(r, *x0, *z0, LATUS, 1.0f,
            mores, solum, c->piscina, numeri);
    }
    redde optima;
}


    /* ==================================================
     * TESSERA: statua, laminae, radices
     * ================================================== */

interior vacuum
_sectio_tessera (
    CredoContextus* c)
{
    TerrenumRegio r = ambulator_regio(VII,
        TERRENUM_PLAGA_PINETUM);
      GramenMores  mores = gramen_mores_ordinarii();
            Imago  solum = _solum(c->piscina);
     GramenNumeri  numeri;
     GramenNumeri  iterum;
           Statua* s;
           Statua* altera;
              f32  x0 = 0.0f;
              f32  z0 = 0.0f;
              i32  k;
              i32  extra    = ZEPHYRUM;
              i32  pendent  = ZEPHYRUM;
              i32  pravae   = ZEPHYRUM;
              f32  summa    = 0.0f;

    CREDO_GRADUS ("pratum: statua una, pars una, materia herbosa");
    s = _pratum(c, &r, &mores, &solum, &x0, &z0, &numeri);
    CREDO_NECESSE (s != NIHIL);
    imprimere("    pratum (%.0f, %.0f): caespites %u, triangula %u\n",
        (f64)x0, (f64)z0, numeri.caespites, numeri.triangula);
    /* pratum apertum: plus quam dimidium densitatis plenae */
    CREDO_MAIOR_I32 (numeri.caespites,
        (i32)(0.5f * mores.densitas * LATUS * LATUS));
    CREDO_MINOR_AUT_AEQUALIS_I32 (numeri.caespites,
        (i32)(mores.densitas * LATUS * LATUS));
    CREDO_AEQUALIS_I32 (numeri.triangula,
        numeri.caespites * mores.laminae);
    CREDO_AEQUALIS_I32 (s->indicum, numeri.triangula * III);
    CREDO_AEQUALIS_I32 (s->verticum, numeri.triangula * III);
    CREDO_AEQUALIS_I32 (s->nodorum, I);
    CREDO_AEQUALIS_I32 (s->partium, I);
    CREDO_AEQUALIS_I32 (s->materiarum, I);
    CREDO_AEQUALIS_I32 (s->partes[ZEPHYRUM].indicum, s->indicum);
    CREDO_VERUM (s->materiae[ZEPHYRUM].herbosa == LATUS);
    CREDO_VERUM (s->materiae[ZEPHYRUM].bilateralis);
    CREDO_VERUM (s->materiae[ZEPHYRUM].textura == ZEPHYRUM);
    CREDO_VERUM (s->unitates_mundi);
    /* textura soli NON transcripta: pixela eadem */
    CREDO_AEQUALIS_I32 (s->texturarum, I);
    CREDO_VERUM (s->texturae[ZEPHYRUM].pixela == solum.pixela);

    CREDO_GRADUS ("laminae: basis in solo, apex supra, sors una");
    per (k = ZEPHYRUM; k < numeri.triangula; k++)
    {
        constans f32* p    = &s->positiones[(memoriae_index)k * IX];
        constans f32* t    = &s->coordinatae[(memoriae_index)k * VI];
                 f32  mx   = 0.5f * (p[ZEPHYRUM] + p[III]);
                 f32  m_z  = 0.5f * (p[II] + p[V]);
                 f32  alt  = p[VII] - p[I];
                 f32  h;

        /* radix intra tesseram: basis non plus 0.1 extra */
        si (   mx < x0 - 0.1f || mx > x0 + LATUS + 0.1f
            || m_z < z0 - 0.1f || m_z > z0 + LATUS + 0.1f)
        {
            extra++;
        }
        h = _facies(&r, mx, m_z);
        si (   p[I] != p[IV] || p[I] > h + 0.1f || p[I] < h - 0.15f
            || h - r.aqua < 0.3f)
        {
            pendent++;
        }
        /* coordinatae: t 0 0 1; s una in [0, 1); apex supra;
         * altitudo intra fines morum */
        si (   t[I]        != 0.0f || t[III] != 0.0f || t[V] != 1.0f
            || t[ZEPHYRUM] != t[II] || t[ZEPHYRUM] != t[IV]
            || t[ZEPHYRUM] < 0.0f || t[ZEPHYRUM] >= 1.0f
            || alt < 0.1f * mores.altitudo
            || alt > 2.2f * mores.altitudo)
        {
            pravae++;
        }
        summa += alt;
    }
    CREDO_AEQUALIS_I32 (extra, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (pendent, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (pravae, ZEPHYRUM);
    /* altitudo media circa altitudinem morum */
    summa /= (f32)numeri.triangula;
    imprimere("    altitudo media laminae %.3f (mores %.2f)\n",
        (f64)summa, (f64)mores.altitudo);
    CREDO_VERUM (summa > 0.6f * mores.altitudo
        && summa < 1.5f * mores.altitudo);

    CREDO_GRADUS ("eadem argumenta, statua eadem octetim");
    altera = gramen_tesseram_struere(&r, x0, z0, LATUS, 1.0f, &mores,
        &solum, c->piscina, &iterum);
    CREDO_NECESSE (altera != NIHIL);
    CREDO_AEQUALIS_I32 (iterum.triangula, numeri.triangula);
    CREDO_VERUM (memcmp(altera->positiones, s->positiones,
        (memoriae_index)s->verticum * III * magnitudo(f32))
        == ZEPHYRUM);
    CREDO_VERUM (memcmp(altera->coordinatae, s->coordinatae,
        (memoriae_index)s->verticum * II * magnitudo(f32))
        == ZEPHYRUM);

    CREDO_GRADUS ("semen aliud: gramen aliud");
    {
        TerrenumRegio alia = r;

        alia.semen = r.semen + I;
        altera = gramen_tesseram_struere(&alia, x0, z0, LATUS, 1.0f,
            &mores, &solum, c->piscina, &iterum);
        CREDO_VERUM (!altera || iterum.triangula != numeri.triangula
            || memcmp(altera->positiones, s->positiones,
                (memoriae_index)s->verticum * III * magnitudo(f32))
                != ZEPHYRUM);
    }
}


    /* ==================================================
     * COPIA: ubi gramen crescat
     * ================================================== */

interior vacuum
_sectio_copia (
    CredoContextus* c)
{
    TerrenumRegio r = ambulator_regio(VII,
        TERRENUM_PLAGA_PINETUM);
      GramenMores  mores = gramen_mores_ordinarii();
            Imago  solum = _solum(c->piscina);
     GramenNumeri  numeri;
           Statua* s      = NIHIL;
              f32  px     = 0.0f;
              f32  p_z    = 0.0f;
              f32  plena  = 0.0f;
              f32  x0     = 0.0f;
              f32  z0     = 0.0f;
              s32  tx;
              s32  t_z;
              i32  k;
              i32  madidae = ZEPHYRUM;

    CREDO_GRADUS ("regulae: aqua, harena, clivus");
    CREDO_VERUM (gramen_copia(NIHIL, 0.0f, 0.0f, 10.0f, 0.0f) == 0.0f);
    /* locum apertum quaerere */
    per (t_z = -XX; t_z <= XX && plena < 0.5f; t_z++)
    {
        per (tx = -XX; tx <= XX && plena < 0.5f; tx++)
        {
            f32 v = gramen_copia(&r, (f32)tx * 7.0f, (f32)t_z * 7.0f,
                r.aqua + 5.0f, 0.0f);

            si (v > plena)
            {
                plena  = v;
                px     = (f32)tx * 7.0f;
                p_z    = (f32)t_z * 7.0f;
            }
        }
    }
    imprimere("    locus apertus (%.0f, %.0f): copia %.2f\n", (f64)px,
        (f64)p_z, (f64)plena);
    CREDO_VERUM (plena >= 0.5f && plena <= 1.0f);
    /* sub aqua et in harena: nihil */
    CREDO_VERUM (gramen_copia(&r, px, p_z, r.aqua - 1.0f, 0.0f)
        == 0.0f);
    CREDO_VERUM (gramen_copia(&r, px, p_z, r.aqua + 0.3f, 0.0f)
        == 0.0f);
    /* paulo supra harenam: aliquid, minus quam plena */
    CREDO_VERUM (gramen_copia(&r, px, p_z, r.aqua + 0.7f, 0.0f)
        > 0.0f);
    CREDO_VERUM (gramen_copia(&r, px, p_z, r.aqua + 0.7f, 0.0f)
        < plena);
    /* clivus: lenis nihil mutat, medius minuit, arduus tollit */
    CREDO_VERUM (gramen_copia(&r, px, p_z, r.aqua + 5.0f, 0.5f)
        == plena);
    CREDO_VERUM (gramen_copia(&r, px, p_z, r.aqua + 5.0f, 0.95f)
        > 0.0f);
    CREDO_VERUM (gramen_copia(&r, px, p_z, r.aqua + 5.0f, 0.95f)
        < plena);
    CREDO_VERUM (gramen_copia(&r, px, p_z, r.aqua + 5.0f, 1.2f)
        == 0.0f);
    CREDO_VERUM (gramen_copia(&r, px, p_z, r.aqua + 5.0f,
        TERRENUM_RUPIS_CLIVUS) == 0.0f);

    CREDO_GRADUS ("tegimen: maculae nudae et altae, in aqua nihil");
    {
        f32 minimum  = 9.0f;
        f32 maximum  = 0.0f;
        b32 siccum   = VERUM;

        CREDO_VERUM (gramen_tegimen(NIHIL, 0.0f, 0.0f) == 0.0f);
        per (t_z = -XX; t_z <= XX; t_z++)
        {
            per (tx = -XX; tx <= XX; tx++)
            {
                f32 x = px + (f32)tx * 3.0f;
                f32 z = p_z + (f32)t_z * 3.0f;
                f32 v = gramen_tegimen(&r, x, z);
                f32 h = terrenum_altitudo(&r, x, z);

                si (h < terrenum_aqua_loci(&r, x, z) + 0.3f)
                {
                    siccum = siccum && v == 0.0f;
                    perge;
                }
                minimum = v < minimum ? v : minimum;
                maximum = v > maximum ? v : maximum;
            }
        }
        imprimere("    tegimen %.2f .. %.2f\n", (f64)minimum,
            (f64)maximum);
        CREDO_VERUM (siccum);
        CREDO_VERUM (minimum >= 0.0f && minimum < 0.4f);
        CREDO_VERUM (maximum > 0.7f && maximum < 2.6f);
    }

    CREDO_GRADUS ("larvae: sub silva rarius, in saxeto nihil");
    {
        f32 silva    = 0.0f;
        f32 saxetum  = 0.0f;
        f32 sx       = 0.0f;
        f32 s_z      = 0.0f;
        f32 qx       = 0.0f;
        f32 q_z      = 0.0f;
        f32 v;

        per (t_z = -XL; t_z <= XL; t_z++)
        {
            per (tx = -XL; tx <= XL; tx++)
            {
                f32 x = (f32)tx * 5.0f;
                f32 z = (f32)t_z * 5.0f;

                v = terrenum_silva(&r, x, z);
                si (v > silva && terrenum_saxetum(&r, x, z) < 0.2f)
                {
                    silva  = v;
                    sx     = x;
                    s_z    = z;
                }
                v = terrenum_saxetum(&r, x, z);
                si (v > saxetum)
                {
                    saxetum  = v;
                    qx       = x;
                    q_z      = z;
                }
            }
        }
        imprimere("    silva maxima %.2f, saxetum maximum %.2f\n",
            (f64)silva, (f64)saxetum);
        CREDO_VERUM (silva > 0.6f);
        v = gramen_copia(&r, sx, s_z, r.aqua + 5.0f, 0.0f);
        CREDO_VERUM (v > 0.0f);
        CREDO_VERUM (v <= 1.0f - 0.7f * silva + 0.001f);
        CREDO_VERUM (saxetum >= 0.6f);
        CREDO_VERUM (gramen_copia(&r, qx, q_z, r.aqua + 5.0f, 0.0f)
            == 0.0f);
        /* statua larvas quoque sequitur: quadratum VIII unitatum
         * circa silvam densissimam rarius quam plenum est; quadratum
         * II unitatum circa saxetum summum (larva saxeti angusta
         * est) fere vacuum */
        (vacuum)gramen_tesseram_struere(&r,
            (f32)floor((f64)sx) - 4.0f, (f32)floor((f64)s_z) - 4.0f,
            8.0f, 1.0f, &mores, &solum, c->piscina, &numeri);
        imprimere("    caespites: in silva %u", numeri.caespites);
        CREDO_MINOR_I32 (numeri.caespites,
            (i32)(0.6f * mores.densitas * 64.0f));
        (vacuum)gramen_tesseram_struere(&r,
            (f32)floor((f64)qx) - 1.0f, (f32)floor((f64)q_z) - 1.0f,
            2.0f, 1.0f, &mores, &solum, c->piscina, &numeri);
        imprimere(" ex %u, in saxeto %u ex %u\n",
            (i32)(mores.densitas * 64.0f), numeri.caespites,
            (i32)(mores.densitas * 4.0f));
        CREDO_MINOR_I32 (numeri.caespites,
            (i32)(0.25f * mores.densitas * 4.0f));
    }

    CREDO_GRADUS ("tessera cum aqua: nulla lamina in aqua aut harena");
    per (t_z = -(s32)SPATIUM; t_z <= (s32)SPATIUM && !s; t_z++)
    {
        per (tx = -(s32)SPATIUM; tx <= (s32)SPATIUM && !s; tx++)
        {
            x0 = (f32)tx * LATUS;
            z0 = (f32)t_z * LATUS;
            si (_altitudo_minima(&r, x0, z0) < r.aqua - 0.5f)
            {
                s = gramen_tesseram_struere(&r, x0, z0, LATUS, 1.0f,
                    &mores, &solum, c->piscina, &numeri);
            }
        }
    }
    CREDO_NECESSE (s != NIHIL);
    imprimere("    tessera cum aqua (%.0f, %.0f): caespites %u\n",
        (f64)x0, (f64)z0, numeri.caespites);
    /* minus quam pratum plenum: pars sub aqua est */
    CREDO_MINOR_I32 (numeri.caespites,
        (i32)(0.95f * mores.densitas * LATUS * LATUS));
    per (k = ZEPHYRUM; k < numeri.triangula; k++)
    {
        si (s->positiones[(memoriae_index)k * IX + I]
            < r.aqua + 0.3f)
        {
            madidae++;
        }
    }
    CREDO_AEQUALIS_I32 (madidae, ZEPHYRUM);
}


    /* ==================================================
     * DENSITAS et tesserae vicinae
     * ================================================== */

interior vacuum
_sectio_densitas (
    CredoContextus* c)
{
    TerrenumRegio r      = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
      GramenMores mores  = gramen_mores_ordinarii();
      GramenMores rara;
      GramenMores densa;
            Imago solum  = _solum(c->piscina);
     GramenNumeri numeri;
     GramenNumeri pauci;
     GramenNumeri multi;
     GramenNumeri magna;
              f32 x0     = 0.0f;
              f32 z0     = 0.0f;
              i32 summa  = ZEPHYRUM;
              i32 k;

    CREDO_NECESSE (_pratum(c, &r, &mores, &solum, &x0, &z0, &numeri)
        != NIHIL);

    CREDO_GRADUS ("densitas quadrupla: caespites circa quadruplo");
    rara            = mores;
    rara.densitas   = 2.0f;
    densa           = mores;
    densa.densitas  = 8.0f;
    CREDO_VERUM (gramen_tesseram_struere(&r, x0, z0, LATUS, 1.0f,
        &rara, &solum, c->piscina, &pauci) != NIHIL);
    CREDO_VERUM (gramen_tesseram_struere(&r, x0, z0, LATUS, 1.0f,
        &densa, &solum, c->piscina, &multi) != NIHIL);
    imprimere("    densitas II: %u caespites; VIII: %u\n",
        pauci.caespites, multi.caespites);
    CREDO_MAIOR_I32 (multi.caespites, pauci.caespites * III);
    CREDO_MINOR_I32 (multi.caespites, pauci.caespites * V);

    CREDO_GRADUS ("laminae per caespitem: triangula sola mutantur");
    densa          = mores;
    densa.laminae  = II;
    CREDO_VERUM (gramen_tesseram_struere(&r, x0, z0, LATUS, 1.0f,
        &densa, &solum, c->piscina, &multi) != NIHIL);
    CREDO_AEQUALIS_I32 (multi.caespites, numeri.caespites);
    CREDO_AEQUALIS_I32 (multi.triangula, numeri.caespites * II);

    CREDO_GRADUS ("quattuor tesserae = quadratum unum duplum");
    CREDO_VERUM (gramen_tesseram_struere(&r, x0, z0, 2.0f * LATUS,
        1.0f, &mores, &solum, c->piscina, &magna) != NIHIL);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        GramenNumeri n;

        (vacuum)gramen_tesseram_struere(&r,
            x0 + (f32)(k & I) * LATUS, z0 + (f32)(k >> I) * LATUS,
            LATUS, 1.0f, &mores, &solum, c->piscina, &n);
        summa += n.caespites;
    }
    imprimere("    quadratum duplum %u, quattuor tesserae %u\n",
        magna.caespites, summa);
    CREDO_AEQUALIS_I32 (magna.caespites, summa);
}

/* fundus planus X supra mare; ubi x infra XVI, lacus II altus */
interior f32
_fundus_planus (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 10.0f;
}

interior f32
_lacus_dimidius (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)z;
    redde x < 16.0f ? 12.0f : -1000.0f;
}

interior f32
_libra_alta (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 20.0f;
}

/* aqua LOCI, non maris: in lacu supra mare gramen non crescit */
interior vacuum
_sectio_aqua (
    CredoContextus* c)
{
    TerrenumRegio r = terrenum_regio(VII,
        TERRENUM_PLAGA_PINETUM);
      GramenMores  mores   = gramen_mores_ordinarii();
            Imago  solum   = _solum(c->piscina);
              s32  mersae  = ZEPHYRUM;
              s32  siccae  = ZEPHYRUM;
           Statua* s;
              i32  k;

    r.aqua                     = 0.0f;
    r.fundamentum.altitudo     = _fundus_planus;
    r.fundamentum.aqua         = _lacus_dimidius;
    r.fundamentum.libra_lenis  = _libra_alta;
    r.formula.limen_silvae     = 2.0f;
    CREDO_GRADUS ("copia in lacu nulla, extra aliqua");
    CREDO_VERUM (gramen_copia(&r, 8.0f, 8.0f, 10.0f, 0.0f) == 0.0f);

    CREDO_GRADUS ("tessera: nullus caespes in dimidio merso");
    s = gramen_tesseram_struere(&r, 0.0f, 0.0f, LATUS, 1.0f, &mores,
        &solum, c->piscina, NIHIL);
    CREDO_NECESSE (s != NIHIL);
    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
        si (s->positiones[k * III] < 15.0f)
        {
            mersae++;
        }
        alioquin
        {
            siccae++;
        }
    }
    CREDO_AEQUALIS_S32 (mersae, ZEPHYRUM);
    CREDO_MAIOR_S32 (siccae, C);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "pars", _sectio_pars, NIHIL, NIHIL, NIHIL, NIHIL },
    { "argumenta", _sectio_argumenta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tesseram", _sectio_tessera, NIHIL, NIHIL, NIHIL, NIHIL },
    { "copiam", _sectio_copia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aquam", _sectio_aqua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "densitatem", _sectio_densitas, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("gramen", SECTIONES);
}
