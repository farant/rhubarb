/* probatio_terrenum.c - Probationes soli generati (terrenum.h,
 * terrenum_statua.h)
 *
 * Bibliotheca ADUMBRATIO est: numeri terrae nondum fixi sunt, ergo
 * hic PROPRIETATES probantur (puritas, continuitas, pondera, res
 * intra cellas suas, statua quam mundus ambulare potest), non
 * valores certi seminis.
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "ambulator_silva.h"
#include "statua.h"
#include "mundus_solum.h"
#include "terrenum.h"
#include "terrenum_statua.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

interior f32
_absolutum (
    f32 v)
{
    redde v < 0.0f ? -v : v;
}


    /* ==================================================
     * PURITAS: idem semen et locus, idem valor
     * ================================================== */

interior vacuum
_sectio_puritas (
    CredoContextus* c)
{
    TerrenumRegio a = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    TerrenumRegio b = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    TerrenumRegio d = ambulator_regio(VIII, TERRENUM_PLAGA_PINETUM);
              f32 prima[XVI];
              i32 pares     = ZEPHYRUM;
              i32 diversae  = ZEPHYRUM;
              i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        prima[k] = terrenum_altitudo(&a, (f32)k * 17.3f,
            (f32)k * 9.1f + 3.0f);
    }
    /* ordine inverso, regione altera eiusdem seminis */
    per (k = XV; ; k--)
    {
        f32 h = terrenum_altitudo(&b, (f32)k * 17.3f,
            (f32)k * 9.1f + 3.0f);

        si (h == prima[k])
        {
            pares++;
        }
        si (terrenum_altitudo(&d, (f32)k * 17.3f,
            (f32)k * 9.1f + 3.0f) != prima[k])
        {
            diversae++;
        }
        si (k == ZEPHYRUM)
        {
            frange;
        }
    }
    CREDO_AEQUALIS_I32 (pares, XVI);
    /* semen aliud terram aliam dat (fere ubique) */
    CREDO_VERUM (diversae >= XII);
}


    /* ==================================================
     * PLAGAE
     * ================================================== */

interior vacuum
_sectio_plagae (
    CredoContextus* c)
{
    TerrenumRegio pinetum = ambulator_regio(II, TERRENUM_PLAGA_PINETUM);
    TerrenumRegio palus = ambulator_regio(II, TERRENUM_PLAGA_PALUS);
    TerrenumRegio ignota = ambulator_regio(II, 99U);
              f32 maxima_pineti = -1.0e9f;
              f32 maxima_paludis = -1.0e9f;
              i32 x;
              i32 z;

    (vacuum)c;
    CREDO_VERUM (terrenum_plagae_titulus(TERRENUM_PLAGA_PINETUM)
        != NIHIL);
    CREDO_VERUM (terrenum_plagae_titulus(TERRENUM_PLAGA_PALUS)
        != NIHIL);
    CREDO_VERUM (terrenum_plagae_titulus(TERRENUM_PLAGAE_NUMERUS)
        == NIHIL);
    /* plaga ignota pinetum fit */
    CREDO_AEQUALIS_I32 (ignota.plaga, TERRENUM_PLAGA_PINETUM);
    CREDO_VERUM (pinetum.minorum_numerus >= II);
    CREDO_VERUM (palus.minorum_numerus >= II);
    CREDO_VERUM (pinetum.minorum_numerus <= TERRENUM_MINORES_MAXIMAE);

    per (z = ZEPHYRUM; z < XXXII; z++)
    {
        per (x = ZEPHYRUM; x < XXXII; x++)
        {
            f32 a = terrenum_altitudo(&pinetum, (f32)x * 8.0f,
                (f32)z * 8.0f);
            f32 b = terrenum_altitudo(&palus, (f32)x * 8.0f,
                (f32)z * 8.0f);

            si (a > maxima_pineti)
            {
                maxima_pineti = a;
            }
            si (b > maxima_paludis)
            {
                maxima_paludis = b;
            }
        }
    }
    /* palus plana est, pinetum montuosum */
    CREDO_VERUM (maxima_paludis < 8.0f);
    CREDO_VERUM (maxima_pineti > 10.0f);
}


    /* ==================================================
     * CONTINUITAS: solum inter formulas mixtas non scinditur
     * ================================================== */

interior vacuum
_sectio_continuitas (
    CredoContextus* c)
{
    i32 plaga;

    (vacuum)c;
    per (plaga = ZEPHYRUM; plaga < TERRENUM_PLAGAE_NUMERUS; plaga++)
    {
        TerrenumRegio r       = ambulator_regio(II, plaga);
                  f32 saltus  = 0.0f;
                  i32 k;

        /* rupes saltus de industria sunt (sectio rupes): hic terra
         * sine eis */
        memset(r.formula.rupes, ZEPHYRUM, magnitudo(r.formula.rupes));
        per (k = ZEPHYRUM; k < r.minorum_numerus; k++)
        {
            memset(r.minores[k].formula.rupes, ZEPHYRUM,
                magnitudo(r.minores[k].formula.rupes));
        }
        /* linea obliqua per regionem totam, passu 0.05 */
        per (k = ZEPHYRUM; k < 6000U; k++)
        {
            f32 x = (f32)k * 0.05f;
            f32 z = (f32)k * 0.031f + 20.0f;
            f32 d = _absolutum(terrenum_altitudo(&r, x + 0.05f,
                z + 0.031f) - terrenum_altitudo(&r, x, z));

            si (d > saltus)
            {
                saltus = d;
            }
        }
        /* passus 0.06 unitatum: saltus supra 0.5 scissura esset */
        CREDO_VERUM (saltus < 0.5f);
    }
}


    /* ==================================================
     * PONDERA plagarum minorum
     * ================================================== */

interior vacuum
_sectio_pondera (
    CredoContextus* c)
{
    i32 plaga;

    (vacuum)c;
    per (plaga = ZEPHYRUM; plaga < TERRENUM_PLAGAE_NUMERUS; plaga++)
    {
        TerrenumRegio r              = ambulator_regio(II, plaga);
        TerrenumRegio nuda           = r;
                  i32 prava          = ZEPHYRUM;
                  i32 minores_visae  = ZEPHYRUM;
                  i32 x;
                  i32 z;

        nuda.minorum_numerus = ZEPHYRUM;
        per (z = ZEPHYRUM; z < XL; z++)
        {
            per (x = ZEPHYRUM; x < XL; x++)
            {
                f32 p[TERRENUM_MINORES_MAXIMAE + I];
                f32 summa  = 0.0f;
                f32 w_x    = (f32)x * 6.4f;
                f32 w_z    = (f32)z * 6.4f;
                i32 k;

                terrenum_pondera(&r, w_x, w_z, p);
                per (k = ZEPHYRUM; k <= TERRENUM_MINORES_MAXIMAE; k++)
                {
                    si (p[k] < 0.0f || p[k] > 1.0f)
                    {
                        prava++;
                    }
                    summa += p[k];
                }
                si (_absolutum(summa - 1.0f) > 0.001f)
                {
                    prava++;
                }
                si (p[ZEPHYRUM] < 0.5f)
                {
                    minores_visae++;
                }
                /* sine minoribus: principalis sola */
                terrenum_pondera(&nuda, w_x, w_z, p);
                si (p[ZEPHYRUM] != 1.0f)
                {
                    prava++;
                }
            }
        }
        CREDO_AEQUALIS_I32 (prava, ZEPHYRUM);
        /* minores re vera partem regionis tenent */
        CREDO_VERUM (minores_visae > XL);
        CREDO_VERUM (minores_visae < 1200U);
    }
}


    /* ==================================================
     * RES: intra cellam suam, supra aquam, generis noti
     * ================================================== */

interior vacuum
_sectio_res (
    CredoContextus* c)
{
    i32 plaga;

    (vacuum)c;
    per (plaga = ZEPHYRUM; plaga < TERRENUM_PLAGAE_NUMERUS; plaga++)
    {
        TerrenumRegio r = ambulator_regio(II, plaga);
                  i32 numeri[V];
                  i32 prava = ZEPHYRUM;
                  s32 cx;
                  s32 c_z;
                  i32 k;

        per (k = ZEPHYRUM; k < V; k++)
        {
            numeri[k] = ZEPHYRUM;
        }
        per (c_z = ZEPHYRUM; c_z < C; c_z++)
        {
            per (cx = ZEPHYRUM; cx < C; cx++)
            {
                TerrenumRes res;
                TerrenumRes iterum;
                        b32 est = terrenum_res_cellae(&r, cx, c_z,
                            &res);
                        f32 y;

                si (   est != terrenum_res_cellae(&r, cx, c_z, &iterum)
                    || res.genus != iterum.genus || res.x != iterum.x
                    || res.z != iterum.z)
                {
                    prava++;
                }
                si (!est)
                {
                    si (res.genus != TERRENUM_RES_NULLA)
                    {
                        prava++;
                    }
                    perge;
                }
                si (   res.genus < TERRENUM_RES_ARBOR
                    || res.genus > TERRENUM_RES_FLOS)
                {
                    prava++;
                    perge;
                }
                numeri[res.genus]++;
                si (   res.x < (f32)cx * TERRENUM_CELLA
                    || res.x > (f32)(cx + I) * TERRENUM_CELLA
                    || res.z < (f32)c_z * TERRENUM_CELLA
                    || res.z > (f32)(c_z + I) * TERRENUM_CELLA
                    || !(res.scala > 0.0f))
                {
                    prava++;
                }
                y = terrenum_altitudo(&r, res.x, res.z);
                /* in aqua stant harundines et species quae vadum
                 * poscunt, intra fines suos */
                si (   res.genus != TERRENUM_RES_HARUNDO
                    && y < r.aqua + 0.2f
                    && !(res.genus == TERRENUM_RES_ARBOR
                        && terrenum_species(&r, res.arbor)->aqua_supra
                            < 0.0f
                        && y >= r.aqua + terrenum_species(&r,
                            res.arbor)->aqua_supra - 0.01f))
                {
                    prava++;
                }
            }
        }
        CREDO_AEQUALIS_I32 (prava, ZEPHYRUM);
        CREDO_VERUM (numeri[TERRENUM_RES_ARBOR] > C);
        si (plaga == TERRENUM_PLAGA_PALUS)
        {
            CREDO_VERUM (numeri[TERRENUM_RES_HARUNDO] > C);
            CREDO_AEQUALIS_I32 (numeri[TERRENUM_RES_FLOS], ZEPHYRUM);
        }
        alioquin
        {
            CREDO_VERUM (numeri[TERRENUM_RES_SAXUM] > X);
            CREDO_VERUM (numeri[TERRENUM_RES_FLOS] > X);
        }
    }
}


    /* ==================================================
     * COLOR soli
     * ================================================== */

/* fundamentum fictum: clivus ab occidente (sub mari) in orientem */
interior f32
_fundamentum_fictum (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans f32* clivus = (constans f32*)datum;

    (vacuum)z;
    redde x * *clivus;
}

interior vacuum
_sectio_fundamentum (
    CredoContextus* c)
{
    TerrenumRegio sine = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    TerrenumRegio cum = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
              f32 clivus = 0.5f;
              s32 mala = ZEPHYRUM;
              s32 mala_maris = ZEPHYRUM;
              s32 mala_regulae = ZEPHYRUM;
              s32 arbores_altae = ZEPHYRUM;
              s32 k;

    cum.fundamentum.altitudo  = _fundamentum_fictum;
    cum.fundamentum.datum     = &clivus;
    cum.fundamentum.libra     = cum.aqua;
    cum.aqua                  = 0.0f;

    CREDO_GRADUS("sine fundamento altitudo regulae altitudo ipsa est");
    CREDO_VERUM(terrenum_altitudo_regulae(&sine, 10.0f, 20.0f, 7.5f)
        == 7.5f);

    CREDO_GRADUS("cum fundamento: terra = fundamentum + subtilitas"
        " formulae; fundus maris fundamentum ipsum");
    per (k = ZEPHYRUM; k < CC; k++)
    {
        f32 x      = 40.0f + (f32)k * 7.3f;
        f32 z      = (f32)k * 3.1f - 300.0f;
        f32 basis  = x * clivus;
        f32 h      = terrenum_altitudo_nuda(&cum, x, z);
        f32 subtilitas = terrenum_altitudo_nuda(&sine, x, z)
            - sine.aqua;
        f32 regula = terrenum_altitudo_regulae(&cum, x, z, h);

        mala += h < basis + subtilitas - 0.01f
            || h > basis + subtilitas + 0.01f ? I : ZEPHYRUM;
        /* legibus terra alta ut terra humilis formulae videtur */
        mala_regulae += regula > subtilitas + 3.01f
            && regula > 1.51f ? I : ZEPHYRUM;
        si (basis > 100.0f && terrenum_silva(&cum, x, z) > 0.0f)
        {
            arbores_altae++;
        }
        x = -40.0f - (f32)k * 7.3f;
        mala_maris += terrenum_altitudo_nuda(&cum, x, z)
            != x * clivus ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_S32(mala, ZEPHYRUM);
    CREDO_AEQUALIS_S32(mala_maris, ZEPHYRUM);
    CREDO_AEQUALIS_S32(mala_regulae, ZEPHYRUM);
    CREDO_GRADUS("arbores in monte fundamenti stant (limes arborum"
        " formulae altitudinem latam non videt)");
    CREDO_MAIOR_S32(arbores_altae, V);
    (vacuum)c;
}

/* libra lenis ficta: ubique L (terra sub ea levis manet) */
interior f32
_lenis_ficta (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 50.0f;
}

/* aqua ficta: lacus in libra L ubi x > 0; alibi nulla (-1000) */
interior f32
_libra_ficta (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)z;
    redde x > 0.0f ? 50.0f : -1000.0f;
}

interior vacuum
_sectio_aqua_loci (
    CredoContextus* c)
{
    TerrenumRegio sine = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    TerrenumRegio cum = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
              f32 clivus = 0.5f;
              s32 mala_fundi = ZEPHYRUM;
              s32 mala_regulae = ZEPHYRUM;
              s32 arbores = ZEPHYRUM;
              s32 siccae = ZEPHYRUM;
              s32 k;

    cum.fundamentum.altitudo  = _fundamentum_fictum;
    cum.fundamentum.datum     = &clivus;
    cum.fundamentum.libra     = cum.aqua;
    cum.aqua                  = 0.0f;

    CREDO_GRADUS("sine unco libra loci libra regionis est");
    CREDO_VERUM(terrenum_aqua_loci(&sine, 5.0f, 5.0f) == sine.aqua);
    CREDO_VERUM(terrenum_aqua_loci(&cum, 5.0f, 5.0f) == 0.0f);
    sine.fundamentum.aqua = _libra_ficta;
    CREDO_VERUM(terrenum_aqua_loci(&sine, 5.0f, 5.0f) == sine.aqua);

    cum.fundamentum.aqua = _libra_ficta;
    CREDO_GRADUS("cum unco: libra loci unci est");
    CREDO_VERUM(terrenum_aqua_loci(&cum, 5.0f, 5.0f) == 50.0f);
    CREDO_VERUM(terrenum_aqua_loci(&cum, -5.0f, 5.0f) == -1000.0f);

    CREDO_GRADUS("fundus lacus (fundamentum sub libra loci) levis est;"
        " ibi nullae arbores; altitudo regulae sub libra regionis");
    per (k = ZEPHYRUM; k < CC; k++)
    {
        /* x in 10 .. 96: fundamentum 5 .. 48, sub libra 50 */
        f32 x       = 10.0f + (f32)k * 0.43f;
        f32 z       = (f32)k * 3.1f - 300.0f;
        f32 h       = terrenum_altitudo_nuda(&cum, x, z);
        f32 regula  = terrenum_altitudo_regulae(&cum, x, z, h);

        mala_fundi    += h != x * clivus ? I : ZEPHYRUM;
        mala_regulae  += regula >= cum.aqua ? I : ZEPHYRUM;
        arbores      += terrenum_silva(&cum, x, z) > 0.0f
            ? I : ZEPHYRUM;
        /* supra lacum (fundamentum > 60) terra sicca et silvestris */
        x = 130.0f + (f32)k * 2.0f;
        h = terrenum_altitudo_nuda(&cum, x, z);
        si (   terrenum_altitudo_regulae(&cum, x, z, h) > cum.aqua
            && h > 50.0f)
        {
            siccae++;
        }
    }
    CREDO_AEQUALIS_S32(mala_fundi, ZEPHYRUM);
    CREDO_AEQUALIS_S32(mala_regulae, ZEPHYRUM);
    CREDO_AEQUALIS_S32(arbores, ZEPHYRUM);
    CREDO_AEQUALIS_S32(siccae, CC);

    /* aqua ubi x > 0 solum; libra lenis ubique L: terra occidentalis
     * sub L LEVIS est (libra lenis format) sed SICCA (aqua plana
     * regit leges) */
    CREDO_GRADUS("libra lenis terram format, aquam non ponit");
    cum.fundamentum.libra_lenis  = _lenis_ficta;
    clivus                       = -0.5f;
    mala_fundi                   = ZEPHYRUM;
    mala_regulae                 = ZEPHYRUM;
    per (k = ZEPHYRUM; k < CC; k++)
    {
        /* x in -96 .. -10: fundamentum 5 .. 48, sub libra leni */
        f32 x = -10.0f - (f32)k * 0.43f;
        f32 z = (f32)k * 3.1f - 300.0f;
        f32 h = terrenum_altitudo_nuda(&cum, x, z);

        mala_fundi   += h != x * clivus ? I : ZEPHYRUM;
        mala_regulae += terrenum_altitudo_regulae(&cum, x, z, h)
            <= cum.aqua ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_S32(mala_fundi, ZEPHYRUM);
    CREDO_AEQUALIS_S32(mala_regulae, ZEPHYRUM);
    (vacuum)c;
}

/* loca ficta: locus III ab x = 0 ad x = 100 crescit, ultra totus */
interior vacuum
_loca_ficta (
    constans vacuum* datum,
                f32  x,
                f32  z,
                f32* pondera)
{
    (vacuum)datum;
    (vacuum)z;
    pondera[III] = x <= 0.0f ? 0.0f : x >= 100.0f ? 1.0f : x / 100.0f;
}

interior vacuum
_sectio_loca (
    CredoContextus* c)
{
    TerrenumRegio sine   = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    TerrenumRegio muta   = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    TerrenumRegio cum    = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    TerrenumRegio plena  = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
              f32 p[TERRENUM_MINORES_MAXIMAE + I];
              i32 minor;
              s32 mala_muta     = ZEPHYRUM;
              s32 mala_summae   = ZEPHYRUM;
              s32 mala_intus    = ZEPHYRUM;
              s32 mala_extra    = ZEPHYRUM;
              s32 mala_ordinis  = ZEPHYRUM;
              s32 arbores       = ZEPHYRUM;
              s32 saltus        = ZEPHYRUM;
              s32 flexa         = ZEPHYRUM;
              s32 k;

    CREDO_GRADUS("minor loci: genus aut locus pravus aut regio NIHIL"
        " recusatur; minores pleni recusant");
    CREDO_FALSUM(terrenum_minorem_loci_addere(NIHIL,
        TERRENUM_LOCUS_ALPINA, III));
    CREDO_FALSUM(terrenum_minorem_loci_addere(&cum,
        TERRENUM_LOCI_NUMERUS, III));
    CREDO_FALSUM(terrenum_minorem_loci_addere(&cum,
        TERRENUM_LOCUS_ALPINA, TERRENUM_LOCI_MAXIMI));
    CREDO_AEQUALIS_I32(cum.minorum_numerus, sine.minorum_numerus);
    CREDO_VERUM(terrenum_minorem_loci_addere(&cum,
        TERRENUM_LOCUS_ALPINA, III));
    CREDO_VERUM(terrenum_minorem_loci_addere(&muta,
        TERRENUM_LOCUS_ALPINA, III));
    minor = cum.minorum_numerus;
    CREDO_AEQUALIS_I32(minor, sine.minorum_numerus + I);
    CREDO_AEQUALIS_I32(cum.minores[minor - I].locus, IV);
    per (k = ZEPHYRUM; k < TERRENUM_MINORES_MAXIMAE; k++)
    {
        (vacuum)terrenum_minorem_loci_addere(&plena,
            (i32)k % TERRENUM_LOCI_NUMERUS, (i32)k);
    }
    CREDO_AEQUALIS_I32(plena.minorum_numerus,
        TERRENUM_MINORES_MAXIMAE);
    CREDO_FALSUM(terrenum_minorem_loci_addere(&plena,
        TERRENUM_LOCUS_NIX, ZEPHYRUM));

    cum.loca.pondera  = _loca_ficta;
    cum.loca.flexus   = 0.0f;

    CREDO_GRADUS("sine hospite minor loci nusquam est: terra eadem ac"
        " sine eo");
    per (k = ZEPHYRUM; k < CC; k++)
    {
        f32 x = (f32)k * 7.3f - 500.0f;
        f32 z = (f32)k * 3.1f - 300.0f;

        terrenum_pondera(&muta, x, z, p);
        mala_muta += p[minor] != 0.0f
            || terrenum_altitudo_nuda(&muta, x, z)
            != terrenum_altitudo_nuda(&sine, x, z) ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_S32(mala_muta, ZEPHYRUM);

    CREDO_GRADUS("cum hospite: ubi locus totus est minor loci solus"
        " valet, extra nullus; inter eos crescit; summa I");
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        f32 x      = (f32)k * 2.0f - 250.0f;
        f32 z      = (f32)k * 3.1f - 300.0f;
        f32 summa  = 0.0f;
        f32 prior;
        s32 j;

        terrenum_pondera(&cum, x - 2.0f, z, p);
        prior = p[minor];
        terrenum_pondera(&cum, x, z, p);
        per (j = ZEPHYRUM; j <= TERRENUM_MINORES_MAXIMAE; j++)
        {
            summa += p[j];
        }
        mala_summae  += summa < 0.999f || summa > 1.001f
            ? I : ZEPHYRUM;
        mala_ordinis += p[minor] < prior - 0.0001f ? I : ZEPHYRUM;
        si (x >= 100.0f)
        {
            mala_intus += p[minor] != 1.0f ? I : ZEPHYRUM;
            /* alpina: arbores nullae */
            arbores += terrenum_silva(&cum, x, z) > 0.0f
                ? I : ZEPHYRUM;
        }
        si (x <= 0.0f)
        {
            mala_extra += p[minor] != 0.0f
                || terrenum_altitudo_nuda(&cum, x, z)
                != terrenum_altitudo_nuda(&sine, x, z) ? I : ZEPHYRUM;
        }
        /* terra per fines continua: nullus saltus */
        {
            f32 d = terrenum_altitudo_nuda(&cum, x, z)
                - terrenum_altitudo_nuda(&cum, x - 0.25f, z);

            si (   x > 2.0f && x < 98.0f
                && (d > 2.5f || d < -2.5f)
                && terrenum_altitudo_nuda(&sine, x, z)
                - terrenum_altitudo_nuda(&sine, x - 0.25f, z) < 2.0f
                && terrenum_altitudo_nuda(&sine, x, z)
                - terrenum_altitudo_nuda(&sine, x - 0.25f, z) > -2.0f)
            {
                saltus++;
            }
        }
    }
    CREDO_AEQUALIS_S32(mala_summae, ZEPHYRUM);
    CREDO_AEQUALIS_S32(mala_intus, ZEPHYRUM);
    CREDO_AEQUALIS_S32(mala_extra, ZEPHYRUM);
    CREDO_AEQUALIS_S32(mala_ordinis, ZEPHYRUM);
    CREDO_AEQUALIS_S32(arbores, ZEPHYRUM);
    CREDO_AEQUALIS_S32(saltus, ZEPHYRUM);

    CREDO_GRADUS("flexus fines movet, pondera intra 0 .. 1 manent");
    {
        TerrenumRegio flexum = cum;

        flexum.loca.flexus = 9.0f;
        per (k = ZEPHYRUM; k < CC; k++)
        {
            f32 x = (f32)k * 0.5f;
            f32 z = (f32)k * 3.1f - 300.0f;
            f32 recta;

            terrenum_pondera(&cum, x, z, p);
            recta = p[minor];
            terrenum_pondera(&flexum, x, z, p);
            CREDO_VERUM(p[minor] >= 0.0f && p[minor] <= 1.0f);
            flexa += p[minor] != recta ? I : ZEPHYRUM;
        }
    }
    CREDO_MAIOR_S32(flexa, L);
    (vacuum)c;
}

interior vacuum
_sectio_color (
    CredoContextus* c)
{
    TerrenumRegio r      = ambulator_regio(II, TERRENUM_PLAGA_PINETUM);
              i32 prava  = ZEPHYRUM;
              i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < CC; k++)
    {
        f32 rgb[III];
        i32 j;

        terrenum_color_soli(&r, (f32)k * 1.3f, (f32)k * 0.9f, rgb);
        per (j = ZEPHYRUM; j < III; j++)
        {
            si (!(rgb[j] >= 0.0f && rgb[j] <= 255.0f))
            {
                prava++;
            }
        }
    }
    CREDO_AEQUALIS_I32 (prava, ZEPHYRUM);
}


    /* ==================================================
     * COLORES MIXTI: septem omnes, quisque ex suo
     * ================================================== */

/* color unus: summa formularum pondere mixtarum, a capite */
interior b32
_color_congruit (
    constans TerrenumRegio* regio,
              constans f32* pondera,
              constans f32* datus,
                       i32  color)
{
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < III; j++)
    {
        f32 summa = 0.0f;

        per (k = ZEPHYRUM; k <= regio->minorum_numerus; k++)
        {
            constans TerrenumColores* a = k == ZEPHYRUM
                ? &regio->formula.colores
                : &regio->minores[k - I].formula.colores;
            constans f32* series[VII];

            series[ZEPHYRUM]  = a->harena;
            series[I]         = a->gramen;
            series[II]        = a->pratum;
            series[III]       = a->siccum;
            series[IV]        = a->saxum;
            series[V]         = a->aqua_vadosa;
            series[VI]        = a->aqua_alta;
            summa             += pondera[k] * series[color][j];
        }
        si (_absolutum(summa - datus[j]) > 0.01f)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_sectio_colores (
    CredoContextus* c)
{
    TerrenumRegio r      = ambulator_regio(II, TERRENUM_PLAGA_PINETUM);
              i32 pravi  = ZEPHYRUM;
              i32 mixta  = ZEPHYRUM;
              i32 locus;
              i32 color;
              i32 k;

    (vacuum)c;
    /* color omnis cuiusque formulae alius: permutatio non latet */
    per (k = ZEPHYRUM; k <= r.minorum_numerus; k++)
    {
        TerrenumColores* a = k == ZEPHYRUM ? &r.formula.colores
            : &r.minores[k - I].formula.colores;
        f32 basis = (f32)(k * XXX);

        a->harena[I]       = basis + 1.0f;
        a->gramen[I]       = basis + 5.0f;
        a->pratum[I]       = basis + 9.0f;
        a->siccum[I]       = basis + 13.0f;
        a->saxum[I]        = basis + 17.0f;
        a->aqua_vadosa[I]  = basis + 21.0f;
        a->aqua_alta[I]    = basis + 25.0f;
    }
    per (locus = ZEPHYRUM; locus < CD; locus++)
    {
        TerrenumColores  mixti;
                    f32  p[TERRENUM_MINORES_MAXIMAE + I];
           constans f32* series[VII];
                    f32  x = (f32)locus * 3.1f;
                    f32  z = (f32)locus * 1.7f;

        memset(&mixti, 0xFF, magnitudo(mixti));
        terrenum_pondera(&r, x, z, p);
        terrenum_colores(&r, x, z, &mixti);
        series[ZEPHYRUM]  = mixti.harena;
        series[I]         = mixti.gramen;
        series[II]        = mixti.pratum;
        series[III]       = mixti.siccum;
        series[IV]        = mixti.saxum;
        series[V]         = mixti.aqua_vadosa;
        series[VI]        = mixti.aqua_alta;
        per (color = ZEPHYRUM; color < VII; color++)
        {
            si (!_color_congruit(&r, p, series[color], color))
            {
                pravi++;
            }
        }
        si (p[ZEPHYRUM] > 0.1f && p[ZEPHYRUM] < 0.9f)
        {
            mixta++;
        }
    }
    CREDO_AEQUALIS_I32 (pravi, ZEPHYRUM);
    CREDO_VERUM (mixta > X);
}


    /* ==================================================
     * STATUA: regio ut locus quem mundus ambulat
     * ================================================== */

interior vacuum
_sectio_statua (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("terrenum",
        (memoriae_index)XVI * MXXIV * MXXIV);
    TerrenumRegio  r = ambulator_regio(II, TERRENUM_PLAGA_PINETUM);
           Statua* statua;
      MundusSolum* solum;
              i32  gressibiles  = ZEPHYRUM;
              i32  aquae        = ZEPHYRUM;
              i32  solidae      = ZEPHYRUM;
              i32  deorsum      = ZEPHYRUM;
              i32  k;

    (vacuum)c;
    CREDO_VERUM (piscina != NIHIL);
    si (!piscina)
    {
        redde;
    }
    /* argumenta prava */
    CREDO_VERUM (terrenum_statuam_struere(NIHIL, 0.0f, 0.0f, 32.0f,
        1.0f, piscina) == NIHIL);
    CREDO_VERUM (terrenum_statuam_struere(&r, 0.0f, 0.0f, 0.0f, 1.0f,
        piscina) == NIHIL);
    CREDO_VERUM (terrenum_statuam_struere(&r, 0.0f, 0.0f, 32.0f, 0.0f,
        piscina) == NIHIL);
    CREDO_VERUM (terrenum_statuam_struere(&r, 0.0f, 0.0f, 32.0f, 1.0f,
        NIHIL) == NIHIL);

    /* quadratum LXIV unitatum circa litus (semen II: terra et aqua) */
    statua = terrenum_statuam_struere(&r, 96.0f, 96.0f, 64.0f, 1.0f,
        piscina);
    CREDO_VERUM (statua != NIHIL);
    si (!statua)
    {
        piscina_destruere(piscina);
        redde;
    }
    CREDO_AEQUALIS_I32 (statua->nodorum, TERRENUM_STATUAE_NODI);
    CREDO_AEQUALIS_I32 (statua->indicum % III, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (statua->verticum, statua->indicum);
    CREDO_VERUM (statua->unitates_mundi);
    CREDO_AEQUALIS_I32 (statua->texturarum, I);
    /* pars prima solum est: LXIV * LXIV facies, binis triangulis */
    CREDO_AEQUALIS_I32 (statua->partes[ZEPHYRUM].indicum,
        LXIV * LXIV * VI);
    /* facies soli sursum spectant */
    per (k = ZEPHYRUM; k < statua->partes[ZEPHYRUM].indicum; k++)
    {
        si (!(statua->normales[(memoriae_index)k * III + I] > 0.0f))
        {
            deorsum++;
        }
    }
    CREDO_AEQUALIS_I32 (deorsum, ZEPHYRUM);
    per (k = ZEPHYRUM; k < TERRENUM_STATUAE_NODI; k++)
    {
        CREDO_VERUM (terrenum_statuae_nodi_titulus(k) != NIHIL);
    }
    CREDO_VERUM (terrenum_statuae_nodi_titulus(TERRENUM_STATUAE_NODI)
        == NIHIL);

    /* quattuor quadrata vicina idem ac unum magnum ferunt: quaeque
     * res in uno solo est (nec bis nec numquam). Triangula: solum et
     * res eadem; aqua II per quadratum, ergo VI plura */
    {
        /* in silva (semen II): res multae in commissuris */
        Statua* magna = terrenum_statuam_struere(&r, 0.0f, 160.0f,
            64.0f, 1.0f, piscina);
        i32 summa = ZEPHYRUM;
        i32 q;

        CREDO_VERUM (magna != NIHIL);
        /* res re vera adsunt: plus quam solum et aqua */
        CREDO_VERUM (magna && magna->indicum
            > (LXIV * LXIV * II + II + CC) * III);

        per (q = ZEPHYRUM; q < IV; q++)
        {
            Statua* pars = terrenum_statuam_struere(&r,
                (f32)(q % II) * 32.0f,
                160.0f + (f32)(q / II) * 32.0f, 32.0f, 1.0f, piscina);

            CREDO_VERUM (pars != NIHIL);
            summa += pars ? pars->indicum : ZEPHYRUM;
        }
        CREDO_AEQUALIS_I32 (summa,
            (magna ? magna->indicum : ZEPHYRUM) + VI * III);
    }

    /* sine plano aquae (pictor aquam ipse pingit): duo triangula
     * minus, cetera eadem; ordinarie planum adest */
    {
        TerrenumRegio  sicca = r;
               Statua* nuda;

        CREDO_FALSUM (r.sine_plano_aquae);
        sicca.sine_plano_aquae = VERUM;
        nuda = terrenum_statuam_struere(&sicca, 0.0f, 160.0f, 64.0f,
            1.0f, piscina);
        CREDO_VERUM (nuda != NIHIL);
        si (nuda)
        {
            Statua* plena = terrenum_statuam_struere(&r, 0.0f, 160.0f,
                64.0f, 1.0f, piscina);

            CREDO_VERUM (plena != NIHIL);
            CREDO_AEQUALIS_I32 (nuda->indicum + II * III,
                plena ? plena->indicum : ZEPHYRUM);
        }
    }

    /* tabula gressus ut mundus eam struit */
    solum = mundus_solum_struere(statua, piscina);
    CREDO_VERUM (solum != NIHIL);
    si (solum)
    {
        per (k = ZEPHYRUM; k < solum->latitudo * solum->altitudo; k++)
        {
            si (solum->genera[k] == MUNDUS_SOLUM_GRESSIBILE)
            {
                gressibiles++;
            }
            alioquin si (solum->genera[k] == MUNDUS_SOLUM_AQUA)
            {
                aquae++;
            }
            alioquin si (solum->genera[k] == MUNDUS_SOLUM_SOLIDUM)
            {
                solidae++;
            }
        }
        /* terra ambulatur, aqua obstat, trunci et saxa obstant */
        CREDO_VERUM (gressibiles > M);
        CREDO_VERUM (aquae > M);
        CREDO_VERUM (solidae > X);
    }
    piscina_destruere(piscina);
}


    /* ==================================================
     * RUPES: fasciae praeruptae et regula faciei
     * ================================================== */

/* formulas regionis sine rupibus */
interior vacuum
_sine_rupibus (
    TerrenumRegio* r)
{
    i32 k;

    memset(r->formula.rupes, ZEPHYRUM, magnitudo(r->formula.rupes));
    per (k = ZEPHYRUM; k < r->minorum_numerus; k++)
    {
        memset(r->minores[k].formula.rupes, ZEPHYRUM,
            magnitudo(r->minores[k].formula.rupes));
    }
}

/* quot costae craticulae (passu I, secundum x) in quadrato lateris
 * dati saltum saltem 'limen' habent; *maximus: saltus maximus */
interior i32
_saltus_numerare (
    constans TerrenumRegio* r,
                       i32  latus,
                       f32  limen,
                       f32* maximus)
{
    i32 numerus = ZEPHYRUM;
    i32 x;
    i32 z;

    *maximus = 0.0f;
    per (z = ZEPHYRUM; z < latus; z += II)
    {
        f32 prior = terrenum_altitudo(r, 0.0f, (f32)z);

        per (x = I; x < latus; x++)
        {
            f32 h = terrenum_altitudo(r, (f32)x, (f32)z);
            f32 d = _absolutum(h - prior);

            si (d >= limen)
            {
                numerus++;
            }
            si (d > *maximus)
            {
                *maximus = d;
            }
            prior = h;
        }
    }
    redde numerus;
}

interior vacuum
_sectio_rupes (
    CredoContextus* c)
{
    TerrenumRegio pinetum = ambulator_regio(II,
        TERRENUM_PLAGA_PINETUM);
    TerrenumRegio nudum   = pinetum;
    TerrenumRegio humile  = pinetum;
    TerrenumRegio palus   = ambulator_regio(II, TERRENUM_PLAGA_PALUS);
              f32 maximus;
              f32 g_x;
              f32 g_z;
              i32 n;

    (vacuum)c;
    CREDO_GRADUS("regula faciei: diagonalis minoris discriminis");
    /* pares: a - c */
    CREDO_VERUM (terrenum_faciei_diagonalis(0.0f, 0.0f, 0.0f, 0.0f));
    CREDO_VERUM (terrenum_faciei_diagonalis(1.0f, 5.0f, 2.0f, 9.0f));
    CREDO_FALSUM (terrenum_faciei_diagonalis(1.0f, 2.0f, 7.0f, 3.0f));
    /* anguli redduntur, utraque diagonali */
    CREDO_F32_PROXIMUS (terrenum_faciei_altitudo(1.0f, 5.0f, 2.0f, 9.0f,
        0.0f, 0.0f, NIHIL, NIHIL), 1.0f, 0.0001f);
    CREDO_F32_PROXIMUS (terrenum_faciei_altitudo(1.0f, 5.0f, 2.0f, 9.0f,
        1.0f, 0.0f, NIHIL, NIHIL), 5.0f, 0.0001f);
    CREDO_F32_PROXIMUS (terrenum_faciei_altitudo(1.0f, 5.0f, 2.0f, 9.0f,
        1.0f, 1.0f, NIHIL, NIHIL), 2.0f, 0.0001f);
    CREDO_F32_PROXIMUS (terrenum_faciei_altitudo(1.0f, 5.0f, 2.0f, 9.0f,
        0.0f, 1.0f, NIHIL, NIHIL), 9.0f, 0.0001f);
    CREDO_F32_PROXIMUS (terrenum_faciei_altitudo(1.0f, 2.0f, 7.0f, 3.0f,
        0.0f, 0.0f, NIHIL, NIHIL), 1.0f, 0.0001f);
    CREDO_F32_PROXIMUS (terrenum_faciei_altitudo(1.0f, 2.0f, 7.0f, 3.0f,
        1.0f, 0.0f, NIHIL, NIHIL), 2.0f, 0.0001f);
    CREDO_F32_PROXIMUS (terrenum_faciei_altitudo(1.0f, 2.0f, 7.0f, 3.0f,
        1.0f, 1.0f, NIHIL, NIHIL), 7.0f, 0.0001f);
    CREDO_F32_PROXIMUS (terrenum_faciei_altitudo(1.0f, 2.0f, 7.0f, 3.0f,
        0.0f, 1.0f, NIHIL, NIHIL), 3.0f, 0.0001f);
    /* medium in diagonali electa iacet */
    CREDO_F32_PROXIMUS (terrenum_faciei_altitudo(1.0f, 5.0f, 2.0f, 9.0f,
        0.5f, 0.5f, NIHIL, NIHIL), 1.5f, 0.0001f);
    CREDO_F32_PROXIMUS (terrenum_faciei_altitudo(1.0f, 2.0f, 7.0f, 3.0f,
        0.5f, 0.5f, NIHIL, NIHIL), 2.5f, 0.0001f);
    /* angulus unus altus: triangulum eius solum ascendit, alterum
     * planum manet */
    CREDO_F32_PROXIMUS (terrenum_faciei_altitudo(0.0f, 0.0f, 6.0f, 0.0f,
        0.25f, 0.25f, &g_x, &g_z), 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (g_x * g_x + g_z * g_z, 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (terrenum_faciei_altitudo(0.0f, 0.0f, 6.0f, 0.0f,
        0.75f, 0.75f, &g_x, &g_z), 3.0f, 0.0001f);
    CREDO_F32_PROXIMUS (g_x, 6.0f, 0.0001f);
    CREDO_F32_PROXIMUS (g_z, 6.0f, 0.0001f);
    /* paries rectus: facies plana, declivitas utrimque eadem */
    (vacuum)terrenum_faciei_altitudo(0.0f, 0.0f, 6.0f, 6.0f, 0.75f,
        0.25f, &g_x, &g_z);
    CREDO_F32_PROXIMUS (g_x, 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (g_z, 6.0f, 0.0001f);
    (vacuum)terrenum_faciei_altitudo(0.0f, 0.0f, 6.0f, 6.0f, 0.25f,
        0.75f, &g_x, &g_z);
    CREDO_F32_PROXIMUS (g_x, 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (g_z, 6.0f, 0.0001f);

    CREDO_GRADUS("pinetum rupes habet, palus non, pinetum nudum non");
    _sine_rupibus(&nudum);
    n = _saltus_numerare(&pinetum, CCCLXXXIV, 5.0f, &maximus);
    printf("    rupes: pinetum costae %u, saltus maximus %.2f\n", n,
        (f64)maximus);
    CREDO_VERUM (n > L);
    /* gradus alti SEPARATI sunt (intervallum): costa una gradum unum
     * novem unitatum cum humili fere transit, non tres simul */
    CREDO_VERUM (maximus < 20.0f);
    /* sine altis: duae fasciae senarum unitatum summum */
    memset(&humile.formula.rupes[I], ZEPHYRUM,
        magnitudo(humile.formula.rupes[I]));
    per (n = ZEPHYRUM; n < humile.minorum_numerus; n++)
    {
        memset(&humile.minores[n].formula.rupes[I], ZEPHYRUM,
            magnitudo(humile.minores[n].formula.rupes[I]));
    }
    n = _saltus_numerare(&humile, CCCLXXXIV, 5.0f, &maximus);
    printf("    rupes: humiles costae %u, saltus maximus %.2f\n", n,
        (f64)maximus);
    CREDO_VERUM (n > L);
    /* duae fasciae senarum unitatum separatae: una in costa */
    CREDO_VERUM (maximus < 11.0f);
    /* CREPIDINES: inter duos gradus rupium altarum in linea una
     * vix umquam minus quam duae unitates (corpus in crepidine
     * stat): minus quam una ex XX, sine latitudine minima una ex V */
    {
        TerrenumRegio altae     = pinetum;
                  i32 angustae  = ZEPHYRUM;
                  i32 gradus    = ZEPHYRUM;
                  i32 x;
                  i32 z;

        memset(&altae.formula.rupes[ZEPHYRUM], ZEPHYRUM,
            magnitudo(altae.formula.rupes[ZEPHYRUM]));
        per (x = ZEPHYRUM; x < altae.minorum_numerus; x++)
        {
            memset(&altae.minores[x].formula.rupes[ZEPHYRUM], ZEPHYRUM,
                magnitudo(altae.minores[x].formula.rupes[ZEPHYRUM]));
        }
        per (z = ZEPHYRUM; z < CCCLXXXIV; z += III)
        {
            i32 ultimus  = ZEPHYRUM;
            b32 fuit     = FALSUM;

            per (x = ZEPHYRUM; x < CCCLXXXIV; x++)
            {
                f32 d = terrenum_altitudo(&altae, (f32)x + 1.0f, (f32)z)
                    - terrenum_altitudo(&altae, (f32)x, (f32)z);

                si (_absolutum(d) < 5.0f)
                {
                    perge;
                }
                gradus++;
                si (fuit && x - ultimus <= II)
                {
                    angustae++;
                }
                ultimus  = x;
                fuit     = VERUM;
            }
        }
        printf("    rupes: gradus alti %u, crepidines angustae %u\n",
            gradus, angustae);
        CREDO_VERUM (gradus > XL);
        CREDO_VERUM (angustae * XX < gradus);
    }
    /* rupes ALTAE: alicubi terra plus quam XX unitates altior est
     * quam sine eis (tres gradus novenarum). Non exacte XXVII:
     * plagae minores ex altitudine principali ponderantur, ergo
     * rupes altae et quae minor ubi valeat mutant */
    {
        f32 summa  = 0.0f;
        i32 x;
        i32 z;

        per (z = ZEPHYRUM; z < CCCLXXXIV; z += IV)
        {
            per (x = ZEPHYRUM; x < CCCLXXXIV; x += IV)
            {
                f32 d = terrenum_altitudo(&pinetum, (f32)x, (f32)z)
                    - terrenum_altitudo(&humile, (f32)x, (f32)z);

                si (d > summa)
                {
                    summa = d;
                }
            }
        }
        printf("    rupes: altae addunt usque ad %.2f\n", (f64)summa);
        CREDO_VERUM (summa > 20.0f);
        CREDO_VERUM (summa < 40.0f);
    }
    n = _saltus_numerare(&nudum, CCCLXXXIV, 5.0f, &maximus);
    printf("    rupes: nudum costae %u, saltus maximus %.2f\n", n,
        (f64)maximus);
    CREDO_AEQUALIS_I32 (n, ZEPHYRUM);
    n = _saltus_numerare(&palus, CCCLXXXIV, 5.0f, &maximus);
    CREDO_AEQUALIS_I32 (n, ZEPHYRUM);

    CREDO_GRADUS("in pariete nihil nascitur");
    {
        s32 cx;
        s32 c_z;
        i32 res_omnes   = ZEPHYRUM;
        i32 in_pariete  = ZEPHYRUM;

        per (c_z = ZEPHYRUM; c_z < CL; c_z++)
        {
            per (cx = ZEPHYRUM; cx < CL; cx++)
            {
                TerrenumRes res;

                si (   !terrenum_res_cellae(&pinetum, cx, c_z, &res)
                    || res.genus == TERRENUM_RES_HARUNDO)
                {
                    perge;
                }
                res_omnes++;
                si (terrenum_clivus(&pinetum, res.x, res.z)
                    >= 0.75f * TERRENUM_RUPIS_CLIVUS)
                {
                    in_pariete++;
                }
            }
        }
        CREDO_VERUM (res_omnes > M);
        CREDO_AEQUALIS_I32 (in_pariete, ZEPHYRUM);
    }
}

/* tessera (latus XXXII) regionis in qua costa craticulae saltum
 * saltem V habet; FALSUM si nulla intra XII x XII */
interior b32
_tesseram_rupis_invenire (
    constans TerrenumRegio* r,
                       f32* x0,
                       f32* z0)
{
    i32 tx;
    i32 t_z;
    i32 x;
    i32 z;

    per (t_z = ZEPHYRUM; t_z < XII; t_z++)
    {
        per (tx = ZEPHYRUM; tx < XII; tx++)
        {
            per (z = IV; z < XXVIII; z += II)
            {
                per (x = IV; x < XXVIII; x++)
                {
                    f32 locus_x = (f32)(tx * XXXII + x);
                    f32 locus_z = (f32)(t_z * XXXII + z);
                    f32 ante = terrenum_altitudo(r, locus_x,
                        locus_z);
                    f32 post     = terrenum_altitudo(r, locus_x + 1.0f,
                        locus_z);

                    si (_absolutum(post - ante) >= 5.0f)
                    {
                        *x0 = (f32)(tx * XXXII);
                        *z0 = (f32)(t_z * XXXII);
                        redde VERUM;
                    }
                }
            }
        }
    }
    redde FALSUM;
}

/* pars materiae datae; NIHIL si nulla */
interior constans StatuaPars*
_pars_materiae (
    constans Statua* statua,
                s32  materia)
{
    i32 k;

    per (k = ZEPHYRUM; k < statua->partium; k++)
    {
        si (statua->partes[k].materia == materia)
        {
            redde &statua->partes[k];
        }
    }
    redde NIHIL;
}

#define MATERIA_RUPIS XIII

/* flores prati: forma quisque coloris sui, eodem loco quo res nascitur */
#define MATERIA_FLORIS  IX

interior vacuum
_sectio_statua_florum (
    CredoContextus* c)
{
          Piscina* piscina = piscina_generare_dynamicum(
              "terrenum_flores", (memoriae_index)XVI * MXXIV * MXXIV);
    TerrenumRegio  r = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);
           Statua* statua;
      TerrenumRes  res;
              i32  flores[III]   = { ZEPHYRUM, ZEPHYRUM, ZEPHYRUM };
              i32  vertices[IV]  = { ZEPHYRUM, ZEPHYRUM, ZEPHYRUM,
                  ZEPHYRUM };
              i32 pravi         = ZEPHYRUM;
              i32 k;
              s32 cx;
              s32 c_z;

    (vacuum)c;
    CREDO_VERUM (piscina != NIHIL);
    si (!piscina)
    {
        redde;
    }
    r.formula.copia_florum = 0.45f;
    per (c_z = -I; c_z < XL; c_z++)
    {
        per (cx = -I; cx < XL; cx++)
        {
            si (   terrenum_res_cellae(&r, cx, c_z, &res)
                && res.genus == TERRENUM_RES_FLOS
                && res.x     >= 0.0f && res.x < 64.0f
                && res.z     >= 0.0f && res.z < 64.0f)
            {
                flores[res.arbor]++;
            }
        }
    }
    statua = terrenum_statuam_struere(&r, 0.0f, 0.0f, 64.0f, 1.0f,
        piscina);
    CREDO_VERUM (statua != NIHIL);
    per (k = ZEPHYRUM; statua && k < statua->partium; k++)
    {
        constans StatuaPars* pars = &statua->partes[k];
                        i32  q;

        si (   pars->materia < (s32)MATERIA_FLORIS
            || pars->materia > (s32)MATERIA_FLORIS + III)
        {
            perge;
        }
        vertices[pars->materia - (s32)MATERIA_FLORIS] = pars->indicum;
        CREDO_VERUM (statua->materiae[pars->materia].bilateralis);
        per (q = ZEPHYRUM; q < pars->indicum; q++)
        {
            memoriae_index v = (memoriae_index)statua->indices[
                pars->index_primus + q] * III;
                       f32 supra = statua->positiones[v + I]
                           - terrenum_altitudo(&r,
                           statua->positiones[v],
                           statua->positiones[v + II]);

            /* flos humilis stat, etiam in clivo summo quem fert
             * (1.2): scala 1.3, corolla 0.3 a caule deorsum pendens */
            si (supra < -0.15f || supra > 1.0f)
            {
                pravi++;
            }
        }
    }
    CREDO_MAIOR_I32 (flores[ZEPHYRUM], X);
    CREDO_MAIOR_I32 (flores[I], X);
    CREDO_MAIOR_I32 (flores[II], X);
    /* bellis VI petala; lychnis V et umbilicus albus; ranunculus V;
     * bellidis umbilicus flavus; cuique caulis et folia: IV */
    CREDO_AEQUALIS_I32 (vertices[ZEPHYRUM],
        (flores[ZEPHYRUM] * VI + flores[II] * III) * III);
    CREDO_AEQUALIS_I32 (vertices[I],
        (flores[I] * V + flores[ZEPHYRUM] * III) * III);
    CREDO_AEQUALIS_I32 (vertices[II], flores[II] * V * III);
    CREDO_AEQUALIS_I32 (vertices[III],
        (flores[ZEPHYRUM] + flores[I] + flores[II]) * IV * III);
    CREDO_AEQUALIS_I32 (pravi, ZEPHYRUM);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_statua_rupis (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("terrenum rupes",
        (memoriae_index)XVI * MXXIV * MXXIV);
           TerrenumRegio r = ambulator_regio(II,
               TERRENUM_PLAGA_PINETUM);
           TerrenumRegio palus = ambulator_regio(II,
               TERRENUM_PLAGA_PALUS);
       TerrenumRupesMateria  rupes;
                      Imago  color;
                      Imago  normales;
                      Imago  physica;
                         i8  pixela[IV * IV * IV];
                     Statua* statua;
        constans StatuaPars* pars;
                        f32  x0 = 0.0f;
                        f32  z0 = 0.0f;
                        f32  limen;
                        i32  k;
                        i32  prava = ZEPHYRUM;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    memset(pixela, 0x80, magnitudo(pixela));
    color.pixela    = pixela;
    color.latitudo  = IV;
    color.altitudo  = IV;
    normales        = color;
    physica         = color;
    rupes.color     = &color;
    rupes.normales  = &normales;
    rupes.physica   = &physica;
    rupes.tegula    = 2.0f;
    rupes.mixtio    = 5.3f;
    /* normalis.y faciei cuius clivus limen aequat */
    limen = 1.0f / (f32)sqrt(1.0 + (f64)(TERRENUM_RUPIS_CLIVUS
        * TERRENUM_RUPIS_CLIVUS));

    CREDO_NECESSE (_tesseram_rupis_invenire(&r, &x0, &z0));

    CREDO_GRADUS("sine materia: pars rupis colore uno");
    statua = terrenum_statuam_struere(&r, x0, z0, 32.0f, 1.0f, piscina);
    CREDO_NECESSE_NON_NIHIL (statua);
    CREDO_AEQUALIS_I32 (statua->materiarum, MATERIA_RUPIS + I);
    CREDO_AEQUALIS_I32 (statua->texturarum, I);
    pars = _pars_materiae(statua, MATERIA_RUPIS);
    CREDO_NECESSE (pars != NIHIL);
    CREDO_VERUM (pars->indicum >= VI);
    CREDO_VERUM (statua->materiae[MATERIA_RUPIS].textura < ZEPHYRUM);
    CREDO_VERUM (statua->materiae[MATERIA_RUPIS].proiecta == 0.0f);
    CREDO_FALSUM (statua->materiae[MATERIA_RUPIS].bilateralis);
    /* solum et rupes praerupta nivem accipiunt (hiems); solum
     * solum viride est (colorem herbae temporis induit) */
    CREDO_VERUM (statua->materiae[ZEPHYRUM].nivalis);
    CREDO_VERUM (statua->materiae[MATERIA_RUPIS].nivalis);
    CREDO_VERUM (statua->materiae[ZEPHYRUM].viridis);
    CREDO_FALSUM (statua->materiae[MATERIA_RUPIS].viridis);
    /* omnia triangula rupis praerupta, omnia soli non */
    per (k = ZEPHYRUM; k < pars->indicum; k++)
    {
        si (statua->normales[(pars->index_primus + k) * III + I]
            > limen + 0.001f)
        {
            prava++;
        }
    }
    CREDO_AEQUALIS_I32 (prava, ZEPHYRUM);
    pars = _pars_materiae(statua, ZEPHYRUM);
    CREDO_NECESSE (pars != NIHIL);
    per (k = ZEPHYRUM; k < pars->indicum; k++)
    {
        si (statua->normales[(pars->index_primus + k) * III + I]
            < limen - 0.001f)
        {
            prava++;
        }
    }
    CREDO_AEQUALIS_I32 (prava, ZEPHYRUM);

    CREDO_GRADUS("cum materia: tegula proiecta, tres texturae additae");
    statua = terrenum_statuam_rupis_struere(&r, x0, z0, 32.0f, 1.0f,
        &rupes, piscina);
    CREDO_NECESSE_NON_NIHIL (statua);
    CREDO_AEQUALIS_I32 (statua->texturarum, IV);
    CREDO_AEQUALIS_S32 (statua->materiae[MATERIA_RUPIS].textura, I);
    CREDO_AEQUALIS_I32 (
        statua->materiae[MATERIA_RUPIS].tabula_normalium, III);
    CREDO_AEQUALIS_I32 (statua->materiae[MATERIA_RUPIS].tabula_physica,
        IV);
    CREDO_F32_PROXIMUS (statua->materiae[MATERIA_RUPIS].proiecta, 2.0f,
        0.0001f);
    CREDO_F32_PROXIMUS (statua->materiae[MATERIA_RUPIS].mixtio, 5.3f,
        0.0001f);
    CREDO_VERUM (statua->materiae[MATERIA_RUPIS].repetit_s
        && statua->materiae[MATERIA_RUPIS].repetit_t);
    CREDO_VERUM (statua->texturae[I].pixela == pixela);
    /* textura soli sua manet */
    CREDO_AEQUALIS_S32 (statua->materiae[ZEPHYRUM].textura, ZEPHYRUM);
    CREDO_VERUM (statua->texturae[ZEPHYRUM].pixela != pixela);

    CREDO_GRADUS("color solus; tegula nulla; terra sine rupibus");
    rupes.normales  = NIHIL;
    rupes.physica   = NIHIL;
    statua = terrenum_statuam_rupis_struere(&r, x0, z0, 32.0f, 1.0f,
        &rupes, piscina);
    CREDO_NECESSE_NON_NIHIL (statua);
    CREDO_AEQUALIS_I32 (statua->texturarum, II);
    CREDO_AEQUALIS_I32 (
        statua->materiae[MATERIA_RUPIS].tabula_normalium, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (statua->materiae[MATERIA_RUPIS].tabula_physica,
        ZEPHYRUM);
    rupes.tegula = 0.0f;
    statua = terrenum_statuam_rupis_struere(&r, x0, z0, 32.0f, 1.0f,
        &rupes, piscina);
    CREDO_NECESSE_NON_NIHIL (statua);
    CREDO_AEQUALIS_I32 (statua->texturarum, I);
    CREDO_VERUM (statua->materiae[MATERIA_RUPIS].proiecta == 0.0f);
    rupes.tegula = 2.0f;
    statua = terrenum_statuam_rupis_struere(&palus, 64.0f, 64.0f,
        32.0f, 1.0f, &rupes, piscina);
    CREDO_NECESSE_NON_NIHIL (statua);
    CREDO_AEQUALIS_I32 (statua->texturarum, I);
    CREDO_VERUM (_pars_materiae(statua, MATERIA_RUPIS) == NIHIL);

    piscina_destruere(piscina);
}

interior i32
_triangula_rupis (
    constans Statua* statua)
{
    constans StatuaPars* pars = _pars_materiae(statua, MATERIA_RUPIS);

    redde pars ? pars->indicum / III : ZEPHYRUM;
}

/* transitus lenis: color solus mutatur, sutura nulla */
interior vacuum
_sectio_statua_lenis (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("terrenum lenis",
        (memoriae_index)XVI * MXXIV * MXXIV);
           TerrenumRegio r = ambulator_regio(II,
               TERRENUM_PLAGA_PINETUM);
    TerrenumRupesMateria  rupes;
                   Imago  color;
                      i8  pixela[IV * IV * IV];
                     f32  medius[III];
                  Statua* dura;
                  Statua* lenis;
                     f32  x0 = 0.0f;
                     f32  z0 = 0.0f;
          memoriae_index  n;
          memoriae_index  j;
                     i32  k;
                     i32  mutata  = ZEPHYRUM;
                     i32  partes;
                     i32  p;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    memset(pixela, 0x80, magnitudo(pixela));
    memset(&rupes, ZEPHYRUM, magnitudo(rupes));
    color.pixela    = pixela;
    color.latitudo  = IV;
    color.altitudo  = IV;
    rupes.color     = &color;
    rupes.tegula    = 2.0f;
    rupes.mixtio    = 5.3f;
    CREDO_NECESSE (_tesseram_rupis_invenire(&r, &x0, &z0));

    CREDO_GRADUS("color medius tegulae");
    CREDO_VERUM (terrenum_rupis_color_medius(&rupes, medius));
    per (k = ZEPHYRUM; k < III; k++)
    {
        CREDO_F32_PROXIMUS (medius[k], 128.0f, 0.01f);
    }
    CREDO_FALSUM (terrenum_rupis_color_medius(NIHIL, medius));

    CREDO_GRADUS("sine colore medio: eadem statua quae dura");
    dura   = terrenum_statuam_rupis_struere(&r, x0, z0, 32.0f, 1.0f,
        &rupes, piscina);
    lenis  = terrenum_statuam_lenis_struere(&r, x0, z0, 32.0f, 1.0f,
        &rupes, NIHIL, piscina);
    CREDO_NECESSE_NON_NIHIL (dura);
    CREDO_NECESSE_NON_NIHIL (lenis);
    n = (memoriae_index)dura->texturae[ZEPHYRUM].latitudo
        * dura->texturae[ZEPHYRUM].altitudo * IV;
    CREDO_AEQUALIS_I32 (_triangula_rupis(lenis),
        _triangula_rupis(dura));
    CREDO_VERUM (memcmp(lenis->texturae[ZEPHYRUM].pixela,
        dura->texturae[ZEPHYRUM].pixela, n) == ZEPHYRUM);

    CREDO_GRADUS("cum colore medio: color mutatur, triangula non");
    lenis = terrenum_statuam_lenis_struere(&r, x0, z0, 32.0f, 1.0f,
        &rupes, medius, piscina);
    CREDO_NECESSE_NON_NIHIL (lenis);
    CREDO_AEQUALIS_I32 (lenis->indicum, dura->indicum);
    CREDO_AEQUALIS_I32 (lenis->verticum, dura->verticum);
    CREDO_VERUM (_triangula_rupis(lenis) < _triangula_rupis(dura));
    per (j = ZEPHYRUM; j < n; j++)
    {
        mutata += lenis->texturae[ZEPHYRUM].pixela[j]
            != dura->texturae[ZEPHYRUM].pixela[j] ? I : ZEPHYRUM;
    }
    CREDO_VERUM (mutata > ZEPHYRUM);

    CREDO_GRADUS("tesserae quattuor una maiore iunctae: sutura nulla");
    /* quadratum per rupem promovetur, ut suturae eam secent */
    per (p = ZEPHYRUM; p < VIII; p++)
    {
        f32 x1 = x0 - 32.0f + 4.0f * (f32)p;
        f32 z1 = z0 - 32.0f + 4.0f * (f32)p;

        partes = ZEPHYRUM;
        per (k = ZEPHYRUM; k < IV; k++)
        {
            lenis = terrenum_statuam_lenis_struere(&r,
                x1 + 32.0f * (f32)(k % II), z1 + 32.0f * (f32)(k / II),
                32.0f, 1.0f, &rupes, medius, piscina);
            CREDO_NECESSE_NON_NIHIL (lenis);
            partes += _triangula_rupis(lenis);
        }
        lenis = terrenum_statuam_lenis_struere(&r, x1, z1, 64.0f, 1.0f,
            &rupes, medius, piscina);
        CREDO_NECESSE_NON_NIHIL (lenis);
        CREDO_AEQUALIS_I32 (_triangula_rupis(lenis), partes);
    }

    piscina_destruere(piscina);
}

/* quod arbores areae quadratae monstrant */

nomen structura {
    i32 arbores;
    i32 latae;       /* omnes foliis latis (betulae et acera) */
    i32 acera;
    i32 luteae;
    i32 piceae;
    i32 aperta;      /* apertura supra 0.6 */
    i32 iuvenes;     /* aetas sub 0.3 */
    i32 veteres;     /* aetas supra 0.7 */
    i32 extra;       /* aetas extra [0, 1] */
    f64 aetas;       /* summa aetatum */
} Silva;

/* quinque species primae ambulatoris solae: lineae postea additae
 * numeros non movent */
interior vacuum
_silvam_numerare (
    constans TerrenumRegio* r,
                       s32  cella_x0,
                       s32  cella_z0,
                       s32  cellae,
                     Silva* s)
{
    s32 i;
    s32 j;

    memset(s, ZEPHYRUM, magnitudo(*s));
    per (j = ZEPHYRUM; j < cellae; j++)
    {
        per (i = ZEPHYRUM; i < cellae; i++)
        {
            TerrenumRes res;

            si (   !terrenum_res_cellae(r, cella_x0 + i, cella_z0 + j,
                       &res)
                || res.genus != TERRENUM_RES_ARBOR
                || res.arbor > AMBULATOR_ARBOR_LUTEA)
            {
                perge;
            }
            s->arbores++;
            s->latae    += terrenum_species(r, res.arbor)->lata
                ? I : ZEPHYRUM;
            s->piceae   += res.arbor == AMBULATOR_ARBOR_PICEA
                ? I : ZEPHYRUM;
            s->acera    += res.arbor == AMBULATOR_ARBOR_ACER
                ? I : ZEPHYRUM;
            s->luteae   += res.arbor == AMBULATOR_ARBOR_LUTEA
                ? I : ZEPHYRUM;
            s->aperta   += res.apertura > 0.6f ? I : ZEPHYRUM;
            s->extra    += res.apertura < 0.0f || res.apertura > 1.0f
                ? I : ZEPHYRUM;
            s->iuvenes += res.aetas < 0.3f ? I : ZEPHYRUM;
            s->veteres += res.aetas > 0.7f ? I : ZEPHYRUM;
            s->extra    += res.aetas < 0.0f || res.aetas > 1.0f
                ? I : ZEPHYRUM;
            s->aetas    += (f64)res.aetas;
        }
    }
}

/* pinetum cum quinque speciebus primis solis: abies partem picearum
 * caperet */
interior TerrenumRegio
_regio_specierum_primarum (vacuum)
{
    TerrenumRegio r = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);

    CREDO_VERUM (arboretum_regioni_dare(AMBULATOR_SPECIES,
        AMBULATOR_ARBOR_LUTEA + I, &r));
    redde r;
}

/* ARBORES LATAE inter pinus (turmae) et AETAS arborum */
interior vacuum
_sectio_latae (
    CredoContextus* c)
{
    TerrenumRegio r      = _regio_specierum_primarum();
    TerrenumRegio sine   = r;
    TerrenumRegio omnes  = r;
    TerrenumRegio vetus  = r;
            Silva tota;
            Silva iterum;
            Silva pars;
              i32 k;
              i32 minimae = M;
              i32 maximae = ZEPHYRUM;

    (vacuum)c;

    CREDO_GRADUS("pinetum: pars arborum lata, non plures quam pinus");
    _silvam_numerare(&r, -CC, -CC, CD, &tota);
    CREDO_MAIOR_I32 (tota.arbores, M);
    CREDO_MAIOR_I32 (tota.latae * C, tota.arbores * V);
    CREDO_MINOR_I32 (tota.latae * C, tota.arbores * XLV);

    CREDO_GRADUS("eadem bis");
    _silvam_numerare(&r, -CC, -CC, CD, &iterum);
    CREDO_AEQUALIS_I32 (iterum.latae, tota.latae);
    CREDO_VERUM (iterum.aetas == tota.aetas);

    CREDO_GRADUS("in turmis: partes areae valde differunt");
    /* partes LX unitatum (XXIV cellae): turma circa LV */
    per (k = ZEPHYRUM; k < LXIV; k++)
    {
        _silvam_numerare(&r, -C + (s32)(k % VIII) * XXIV,
            -C + (s32)(k / VIII) * XXIV, XXIV, &pars);
        si (pars.arbores < XL)
        {
            perge;
        }
        si (pars.latae * C / pars.arbores < minimae)
        {
            minimae = pars.latae * C / pars.arbores;
        }
        si (pars.latae * C / pars.arbores > maximae)
        {
            maximae = pars.latae * C / pars.arbores;
        }
    }
    CREDO_MAIOR_I32 (maximae, minimae + XXV);

    CREDO_GRADUS("aetas in [0, 1], iuvenes et veteres adsunt");
    CREDO_AEQUALIS_I32 (tota.extra, ZEPHYRUM);
    CREDO_MAIOR_I32 (tota.iuvenes * C, tota.arbores * V);
    CREDO_MAIOR_I32 (tota.veteres * C, tota.arbores * V);

    CREDO_GRADUS("pars 0: nulla lata; arbores eaedem numero");
    sine.formula.partes[AMBULATOR_ARBOR_BETULA] = 0.0f;
    per (k = ZEPHYRUM; k < sine.minorum_numerus; k++)
    {
        sine.minores[k].formula.partes[AMBULATOR_ARBOR_BETULA] = 0.0f;
        /* minores quae ipsae latas ferunt: pinus */
        sine.minores[k].formula.arbor = AMBULATOR_ARBOR_PINUS;
    }
    _silvam_numerare(&sine, -CC, -CC, CD, &pars);
    CREDO_AEQUALIS_I32 (pars.latae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (pars.arbores, tota.arbores);

    CREDO_GRADUS("pars maior: plures latae");
    omnes.formula.partes[AMBULATOR_ARBOR_BETULA] = 0.6f;
    _silvam_numerare(&omnes, -CC, -CC, CD, &pars);
    CREDO_MAIOR_I32 (pars.latae, tota.latae + tota.arbores / X);

    CREDO_GRADUS("aetas media maior: arbores veteriores");
    vetus.formula.aetas_arborum = 0.9f;
    _silvam_numerare(&vetus, -CC, -CC, CD, &pars);
    CREDO_VERUM (pars.aetas > tota.aetas * 1.15);
    CREDO_AEQUALIS_I32 (pars.extra, ZEPHYRUM);

    CREDO_GRADUS("acera: pars latarum, apertura in [0, 1]");
    {
        TerrenumRegio nulla = r;
        TerrenumRegio multa = r;
                Silva s;

        CREDO_MAIOR_I32 (tota.acera * C, tota.latae * XV);
        CREDO_MINOR_I32 (tota.acera * C, tota.latae * LXXXV);
        CREDO_MAIOR_I32 (tota.aperta, ZEPHYRUM);
        CREDO_MINOR_I32 (tota.aperta, tota.arbores);
        /* pars 0: nulla acera; latae eaedem numero */
        nulla.formula.partes[AMBULATOR_ARBOR_ACER] = 0.0f;
        per (k = ZEPHYRUM; k < nulla.minorum_numerus; k++)
        {
            nulla.minores[k].formula.partes[AMBULATOR_ARBOR_ACER] =
                0.0f;
        }
        _silvam_numerare(&nulla, -CC, -CC, CD, &s);
        CREDO_AEQUALIS_I32 (s.acera, ZEPHYRUM);
        CREDO_AEQUALIS_I32 (s.latae, tota.latae);
        CREDO_AEQUALIS_I32 (s.arbores, tota.arbores);
        /* pars maior: plura acera */
        multa.formula.partes[AMBULATOR_ARBOR_ACER] = 1.0f;
        _silvam_numerare(&multa, -CC, -CC, CD, &s);
        CREDO_MAIOR_I32 (s.acera, tota.acera + tota.latae / X);
        CREDO_AEQUALIS_I32 (s.latae, tota.latae);
    }

    CREDO_GRADUS("betulae luteae: pars betularum; ceterae albae");
    {
        TerrenumRegio nulla = r;
        TerrenumRegio multa = r;
                Silva s;
                  i32 betulae = tota.latae - tota.acera;

        imprimere("    latae %u: acera %u, luteae %u\n", tota.latae,
            tota.acera, tota.luteae);
        CREDO_MAIOR_I32 (tota.luteae * C, betulae * X);
        CREDO_MINOR_I32 (tota.luteae * C, betulae * LXXX);
        nulla.formula.partes[AMBULATOR_ARBOR_LUTEA] = 0.0f;
        per (k = ZEPHYRUM; k < nulla.minorum_numerus; k++)
        {
            nulla.minores[k].formula.partes[AMBULATOR_ARBOR_LUTEA] =
                0.0f;
        }
        _silvam_numerare(&nulla, -CC, -CC, CD, &s);
        CREDO_AEQUALIS_I32 (s.luteae, ZEPHYRUM);
        CREDO_AEQUALIS_I32 (s.latae, tota.latae);
        CREDO_AEQUALIS_I32 (s.acera, tota.acera);
        CREDO_AEQUALIS_I32 (s.piceae, tota.piceae);
        CREDO_AEQUALIS_I32 (s.arbores, tota.arbores);
        multa.formula.partes[AMBULATOR_ARBOR_LUTEA] = 1.0f;
        _silvam_numerare(&multa, -CC, -CC, CD, &s);
        CREDO_MAIOR_I32 (s.luteae, tota.luteae + betulae / XX);
        CREDO_AEQUALIS_I32 (s.latae, tota.latae);
        CREDO_AEQUALIS_I32 (s.acera, tota.acera);
    }

    CREDO_GRADUS("piceae: pars coniferarum; ceterae pinus");
    {
        TerrenumRegio nulla = r;
        TerrenumRegio multa = r;
                Silva s;
                  i32 coniferae = tota.arbores - tota.latae;

        CREDO_MAIOR_I32 (tota.piceae * C, coniferae * XX);
        CREDO_MINOR_I32 (tota.piceae * C, coniferae * XC);
        nulla.formula.partes[AMBULATOR_ARBOR_PICEA] = 0.0f;
        per (k = ZEPHYRUM; k < nulla.minorum_numerus; k++)
        {
            nulla.minores[k].formula.partes[AMBULATOR_ARBOR_PICEA] =
                0.0f;
        }
        _silvam_numerare(&nulla, -CC, -CC, CD, &s);
        CREDO_AEQUALIS_I32 (s.piceae, ZEPHYRUM);
        CREDO_AEQUALIS_I32 (s.latae, tota.latae);
        CREDO_AEQUALIS_I32 (s.acera, tota.acera);
        CREDO_AEQUALIS_I32 (s.arbores, tota.arbores);
        multa.formula.partes[AMBULATOR_ARBOR_PICEA] = 1.0f;
        _silvam_numerare(&multa, -CC, -CC, CD, &s);
        CREDO_MAIOR_I32 (s.piceae, tota.piceae + coniferae / XX);
        CREDO_AEQUALIS_I32 (s.latae, tota.latae);
    }

    CREDO_GRADUS("statua soli genus omissum non fert");
    {
        Piscina* piscina = piscina_generare_dynamicum("latae",
            (memoriae_index)IV * MXXIV * MXXIV);
        TerrenumRegio nuda     = r;
                  i32 plena    = ZEPHYRUM;
                  i32 omissa   = ZEPHYRUM;
                  i32 utraque  = ZEPHYRUM;

        CREDO_NECESSE (piscina != NIHIL);
        /* novem tesserae circa turmam betularum */
        per (k = ZEPHYRUM; k < IX; k++)
        {
               f32  x0 = -128.0f + 32.0f * (f32)(k % III);
               f32  z0 = 0.0f + 32.0f * (f32)(k / III);
            Statua* s;

            nuda.arbores_omissae = ZEPHYRUM;
            s = terrenum_statuam_struere(&nuda, x0, z0, 32.0f, 1.0f,
                piscina);
            CREDO_NECESSE (s != NIHIL);
            plena                 += s->indicum;
            nuda.arbores_omissae  = (I << AMBULATOR_ARBOR_BETULA)
                | (I << AMBULATOR_ARBOR_ACER);
            s = terrenum_statuam_struere(&nuda, x0, z0, 32.0f, 1.0f,
                piscina);
            CREDO_NECESSE (s != NIHIL);
            omissa += s->indicum;
            nuda.arbores_omissae = (I << AMBULATOR_ARBOR_BETULA)
                | (I << AMBULATOR_ARBOR_ACER)
                | (I << AMBULATOR_ARBOR_PINUS)
                | (I << AMBULATOR_ARBOR_PICEA);
            s = terrenum_statuam_struere(&nuda, x0, z0, 32.0f, 1.0f,
                piscina);
            CREDO_NECESSE (s != NIHIL);
            utraque += s->indicum;
        }
        CREDO_MINOR_I32 (omissa, plena);
        CREDO_MINOR_I32 (utraque, omissa);
        piscina_destruere(piscina);
    }
}

/* pilam exemplo certo inquinat: campus formulae oblitus hoc exemplum
 * fert, non 0 quod casu ibi iacet */
interior vacuum
_pilam_inquinare (
    i32 exemplum)
{
    volatilis insignatus character sordes[XVI * M];
                               i32 k;

    per (k = ZEPHYRUM; k < (i32)magnitudo(sordes); k++)
    {
        sordes[k] = (insignatus character)exemplum;
    }
}

interior TerrenumRegio
_regionem_post_sordes (
    i32 plaga,
    i32 exemplum)
{
    /* index volatilis: compilator functionem inserere non potest */
    vacuum (*volatilis inquinare)(i32) = _pilam_inquinare;

    inquinare(exemplum);
    redde ambulator_regio(II, plaga);
}

/* FORMULAE PLENAE: nulla pars formulae ex memoria priore pendet.
 * (Palus olim sex numeros arborum non ponebat: arbores eius cum
 * quaque aedificatione mutari poterant.) */
interior vacuum
_sectio_formulae_plenae (
    CredoContextus* c)
{
    i32 plaga;
    i32 k;

    (vacuum)c;
    per (plaga = ZEPHYRUM; plaga < TERRENUM_PLAGAE_NUMERUS; plaga++)
    {
        TerrenumRegio a = _regionem_post_sordes(plaga, 0x00);
        TerrenumRegio b = _regionem_post_sordes(plaga, 0x3F);

        CREDO_AEQUALIS_I32 (a.minorum_numerus, b.minorum_numerus);
        CREDO_AEQUALIS_S32 (memcmp(&a.formula, &b.formula,
            magnitudo(a.formula)), ZEPHYRUM);
        per (k = ZEPHYRUM; k < a.minorum_numerus; k++)
        {
            CREDO_AEQUALIS_S32 (memcmp(&a.minores[k].formula,
                &b.minores[k].formula, magnitudo(a.formula)),
                ZEPHYRUM);
        }
    }
}

/* SPECIES a ludo datae: tabula alia quam ambulatoris */
#define SINE_VIS  FALSUM, FALSUM, FALSUM, 0, FALSUM, 0, 0, 40.0f, \
    -0.4f, 0.4f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, \
    0.0f, 0.0f, TERRENUM_POSCIT_NIHIL, 0.0f, 0.0f, 0.0f, NIHIL

hic_manens constans TerrenumSpecies QUERCUS = {
    "quercus", NIHIL, SINE_VIS, 0.0f, 0.0f, 1.0f, 0.0f,
    { { TERRENUM_FORMULA_PINETUM, TERRENUM_CRESCIT_DOMINANS, 0.0f } }
};
hic_manens constans TerrenumSpecies FAGUS = {
    "fagus", "quercus", SINE_VIS, 0.0f, 0.0f, 0.0f, 0.0f,
    { { TERRENUM_FORMULA_PINETUM, TERRENUM_CRESCIT_PARS, 0.5f } }
};
/* frutex pineti extra silvam; in palude in vado solo */
hic_manens constans TerrenumSpecies FRUTEX = {
    "frutex", NIHIL, SINE_VIS, 0.0f, 0.0f, 0.0f, 0.0f,
    { { TERRENUM_FORMULA_PINETUM, TERRENUM_CRESCIT_COPIA, 0.2f } }
};
hic_manens constans TerrenumSpecies IUNCUS = {
    "iuncus", NIHIL, SINE_VIS, -0.6f, -0.1f, 0.0f, 0.0f,
    { { TERRENUM_FORMULA_PALUS, TERRENUM_CRESCIT_COPIA, 0.5f } }
};

/* res regionis per species; reliquae in ultimo. Redde: arbores */
interior i32
_species_numerare (
    constans TerrenumRegio* r,
                       i32* numeri,
                       i32* ceterae,
                       f32* summa_supra_aquam)
{
    i32 arbores = ZEPHYRUM;
    s32 i;
    s32 j;

    memset(numeri, ZEPHYRUM,
        TERRENUM_ARBORES_MAXIMAE * magnitudo(i32));
    *ceterae            = ZEPHYRUM;
    *summa_supra_aquam  = -1000.0f;
    per (j = -LX; j < LX; j++)
    {
        per (i = -LX; i < LX; i++)
        {
            TerrenumRes res;
                    f32 h;

            si (!terrenum_res_cellae(r, i, j, &res))
            {
                perge;
            }
            si (res.genus != TERRENUM_RES_ARBOR)
            {
                (*ceterae)++;
                perge;
            }
            arbores++;
            numeri[res.arbor]++;
            h = terrenum_altitudo(r, res.x, res.z) - r->aqua;
            si (h > *summa_supra_aquam)
            {
                *summa_supra_aquam = h;
            }
        }
    }
    redde arbores;
}

interior vacuum
_sectio_species (
    CredoContextus* c)
{
      TerrenumRegio r = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);
      TerrenumRegio duae;
      TerrenumRegio tres;
      TerrenumRegio palus = terrenum_regio(VII, TERRENUM_PLAGA_PALUS);
    TerrenumSpecies prava;
                i32 numeri[TERRENUM_ARBORES_MAXIMAE];
                i32 priores[TERRENUM_ARBORES_MAXIMAE];
                i32 ceterae;
                i32 arbores;
                i32 k;
                f32 summa;

    /* formula una: numeri plani */
    r.minorum_numerus      = ZEPHYRUM;
    palus.minorum_numerus  = ZEPHYRUM;

    CREDO_GRADUS ("sine speciebus: nulla arbor, saxa manent");
    CREDO_AEQUALIS_I32 (_species_numerare(&r, numeri, &ceterae,
        &summa), ZEPHYRUM);
    CREDO_MAIOR_I32 (ceterae, ZEPHYRUM);
    CREDO_NIHIL (terrenum_species(&r, ZEPHYRUM));
    CREDO_NIHIL (terrenum_species(NIHIL, ZEPHYRUM));

    CREDO_GRADUS ("species prava recusatur, nihil mutatur");
    CREDO_FALSUM (terrenum_speciem_addere(NIHIL, &QUERCUS));
    CREDO_FALSUM (terrenum_speciem_addere(&r, NIHIL));
    CREDO_FALSUM (terrenum_speciem_addere(&r, &FAGUS));
    prava          = QUERCUS;
    prava.titulus  = NIHIL;
    CREDO_FALSUM (terrenum_speciem_addere(&r, &prava));
    prava                   = QUERCUS;
    prava.sedes[I].formula  = TERRENUM_FORMULAE_NUMERUS;
    CREDO_FALSUM (terrenum_speciem_addere(&r, &prava));
    prava                 = QUERCUS;
    prava.sedes[I].modus  = TERRENUM_CRESCIT_COPIA + I;
    CREDO_FALSUM (terrenum_speciem_addere(&r, &prava));
    prava     = FAGUS;
    prava.ex  = NIHIL;
    CREDO_FALSUM (terrenum_speciem_addere(&r, &prava));
    CREDO_AEQUALIS_I32 (r.specierum, ZEPHYRUM);

    CREDO_GRADUS ("dominans silvam totam tenet");
    CREDO_VERUM (terrenum_speciem_addere(&r, &QUERCUS));
    CREDO_FALSUM (terrenum_speciem_addere(&r, &QUERCUS));
    CREDO_AEQUALIS_PTR (terrenum_species(&r, ZEPHYRUM), &QUERCUS);
    arbores = _species_numerare(&r, priores, &ceterae, &summa);
    CREDO_MAIOR_I32 (arbores, C);
    CREDO_AEQUALIS_I32 (priores[ZEPHYRUM], arbores);

    CREDO_GRADUS ("pars: arbores totidem, aliae speciei secundae");
    duae = r;
    CREDO_VERUM (terrenum_speciem_addere(&duae, &FAGUS));
    CREDO_AEQUALIS_I32 (_species_numerare(&duae, numeri, &ceterae,
        &summa), arbores);
    CREDO_AEQUALIS_I32 (numeri[ZEPHYRUM] + numeri[I], arbores);
    CREDO_MAIOR_I32 (numeri[I] * V, arbores);
    CREDO_MAIOR_I32 (numeri[ZEPHYRUM] * V, arbores);

    CREDO_GRADUS ("copia: extra silvam, arbores priores manent");
    tres = duae;
    CREDO_VERUM (terrenum_speciem_addere(&tres, &FRUTEX));
    (vacuum)_species_numerare(&tres, priores, &ceterae, &summa);
    CREDO_AEQUALIS_I32 (priores[ZEPHYRUM], numeri[ZEPHYRUM]);
    CREDO_AEQUALIS_I32 (priores[I], numeri[I]);
    CREDO_MAIOR_I32 (priores[II], C);

    CREDO_GRADUS ("copia in vado: intra fines aquae solum");
    CREDO_VERUM (terrenum_speciem_addere(&palus, &IUNCUS));
    CREDO_MAIOR_I32 (_species_numerare(&palus, numeri, &ceterae,
        &summa), X);
    CREDO_VERUM (summa <= -0.1f + 1.0e-4f);

    CREDO_GRADUS ("minor postea additus species iam positas habet");
    CREDO_VERUM (terrenum_minorem_loci_addere(&duae,
        TERRENUM_LOCUS_PALUS, ZEPHYRUM));
    CREDO_AEQUALIS_I32 (duae.minores[ZEPHYRUM].formula.arbor,
        TERRENUM_ARBOR_NULLA);
    CREDO_VERUM (terrenum_speciem_addere(&duae, &IUNCUS));
    CREDO_VERUM (duae.minores[ZEPHYRUM].formula.copiae[II] == 0.5f);
    CREDO_VERUM (terrenum_minorem_loci_addere(&duae,
        TERRENUM_LOCUS_PALUS, I));
    CREDO_VERUM (duae.minores[I].formula.copiae[II] == 0.5f);

    CREDO_GRADUS ("species ultra maximum recusatur");
    {
        TerrenumSpecies* plures = (TerrenumSpecies*)piscina_allocare(
            c->piscina, TERRENUM_ARBORES_MAXIMAE
                * magnitudo(TerrenumSpecies));
        character* tituli = (character*)piscina_allocare(c->piscina,
            TERRENUM_ARBORES_MAXIMAE * IV);

        CREDO_NECESSE (plures != NIHIL && tituli != NIHIL);

        per (k = ZEPHYRUM; k < TERRENUM_ARBORES_MAXIMAE; k++)
        {
            tituli[k * IV] = (character)('a' + (character)(k
                % X));
            tituli[k * IV + I] = (character)('a' + (character)(k
                / X));
            tituli[k * IV + II]  = '\0';
            plures[k]            = QUERCUS;
            plures[k].titulus    = &tituli[k * IV];
        }
        per (k = r.specierum; k < TERRENUM_ARBORES_MAXIMAE; k++)
        {
            CREDO_VERUM (terrenum_speciem_addere(&r, &plures[k]));
        }
        CREDO_FALSUM (terrenum_speciem_addere(&r,
            &plures[ZEPHYRUM]));
        CREDO_AEQUALIS_I32 (r.specierum, TERRENUM_ARBORES_MAXIMAE);
        /* posterior dominans priorem pellit */
        CREDO_AEQUALIS_I32 (r.formula.arbor,
            TERRENUM_ARBORES_MAXIMAE - I);
        CREDO_NIHIL (terrenum_species(&r, TERRENUM_ARBOR_NULLA));
    }
}

/* magnitudo saxorum mundum servatum tenet: eadem octetim ac cum
 * tesserae ipsae eam computabant */
interior vacuum
_sectio_saxa (
    CredoContextus* c)
{
    TerrenumRegio regio   = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);
              i32 aliena  = ZEPHYRUM;
              s32 cx;
              s32 c_z;

    (vacuum)c;
    per (c_z = -200; c_z < 200; c_z++)
    {
        per (cx = -200; cx < 200; cx++)
        {
            i32 h = (i32)cx * 73856093u
                ^ (i32)c_z * 19349663u
                ^ regio.semen * 83492791u;
            f32 scala = 0.5f + 0.0125f * (f32)(cx + 200);
            f32 pars;
            f32 radius;
            f32 nova;

            h       ^= h >> XIII;
            h       *= 0x5bd1e995u;
            h       ^= h >> XV;
            pars    = (f32)((h >> XXIV) & 0xFFu) / 255.0f;
            radius  = (0.45f + 1.6f * pars * pars) * scala;
            nova    = terrenum_saxi_radius(&regio, cx, c_z, scala);
            aliena += memcmp(&radius, &nova, magnitudo(nova))
                != ZEPHYRUM ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_I32(aliena, ZEPHYRUM);
    CREDO_VERUM(fabs((f64)terrenum_saxi_radius(&regio, -562, -249, 2.3f)
        - 3.87464166) < 0.00001);
    CREDO_VERUM(fabs((f64)terrenum_saxi_radius(&regio, 49, 556, 1.5f)
        - 0.734054208) < 0.00001);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "saxa", _sectio_saxa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "species", _sectio_species, NIHIL, NIHIL, NIHIL, NIHIL },
    { "formulas plenas", _sectio_formulae_plenae, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "latas", _sectio_latae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "puritatem", _sectio_puritas, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plagas", _sectio_plagae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "continuitatem", _sectio_continuitas, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "pondera", _sectio_pondera, NIHIL, NIHIL, NIHIL, NIHIL },
    { "res", _sectio_res, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fundamentum", _sectio_fundamentum, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "loca", _sectio_loca, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aquam loci", _sectio_aqua_loci, NIHIL, NIHIL, NIHIL, NIHIL },
    { "colorem", _sectio_color, NIHIL, NIHIL, NIHIL, NIHIL },
    { "colores mixtos", _sectio_colores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "statuam", _sectio_statua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rupes", _sectio_rupes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "statuam florum", _sectio_statua_florum, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "statuam rupis", _sectio_statua_rupis, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "statuam lenem", _sectio_statua_lenis, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("terrenum", SECTIONES);
}
