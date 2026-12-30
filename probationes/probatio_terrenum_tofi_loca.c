/* probatio_terrenum_tofi_loca.c - mundi probationis tofi
 * (terrenum_tofi_loca.h): proprietates formae, plura semina
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "terrenum_tofi_loca.h"
#include <string.h>

#define SEMINA  V

/* transitus ab occidente ad orientem ad z datum: quot valles, quam
 * lata terra alta inter duas primas */
interior i32
_valles (
    constans TerrenumTofiLocus* l,
                           f32  z,
                           f32* inter)
{
    b32 in_valle   = FALSUM;
    i32 numerus    = ZEPHYRUM;
    f32 exitus     = 0.0f;
    f32 x;

    *inter = 0.0f;
    per (x = -160.0f; x < 160.0f; x += 0.25f)
    {
        b32 nunc = terrenum_tofi_loci_ripa(l, x, z) < 0.0f;

        si (nunc && !in_valle)
        {
            numerus++;
            si (numerus == II)
            {
                *inter = x - exitus;
            }
        }
        si (!nunc && in_valle)
        {
            exitus = x;
        }
        in_valle = nunc;
    }
    redde numerus;
}

interior vacuum
_sectio_vallis (
    CredoContextus* c)
{
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
        TerrenumRegio     regio = terrenum_regio(semen,
            TERRENUM_PLAGA_PINETUM);
        TerrenumTofiLocus l;
        f32               z;
        f32               inter;

        CREDO_VERUM (terrenum_tofi_locum_ponere(TERRENUM_TOFI_VALLIS,
            &regio, &l));
        per (z = -300.0f; z <= 300.0f; z += 20.0f)
        {
            b32 aqua = FALSUM;
            f32 x;

            CREDO_AEQUALIS_I32 (_valles(&l, z, &inter), I);
            per (x = -90.0f; x <= 90.0f; x += 0.5f)
            {
                f32 h    = terrenum_altitudo(&regio, x, z) - l.aqua;
                f32 ripa = terrenum_tofi_loci_ripa(&l, x, z);

                aqua = aqua || h < 0.0f;
                /* planities alta et fere plana; imum humile */
                CREDO_VERUM (ripa < 12.0f || (h > 27.0f && h < 35.0f));
                CREDO_VERUM (ripa > 0.0f || h < 6.0f);
            }
            /* rivus ubique fluit */
            CREDO_VERUM (aqua);
        }
    }
}

interior vacuum
_sectio_lingua (
    CredoContextus* c)
{
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
        TerrenumRegio     regio = terrenum_regio(semen,
            TERRENUM_PLAGA_PINETUM);
        TerrenumTofiLocus l;
        f32               cervix;
        f32               venter;
        f32               inter;

        CREDO_VERUM (terrenum_tofi_locum_ponere(TERRENUM_TOFI_LINGUA,
            &regio, &l));
        CREDO_AEQUALIS_I32 (_valles(&l, 40.0f, &inter), I);
        CREDO_AEQUALIS_I32 (_valles(&l, -100.0f, &venter), II);
        CREDO_AEQUALIS_I32 (_valles(&l, -190.0f, &cervix), II);
        /* via per cervicem transit, lingua ipsa multo latior */
        CREDO_VERUM (cervix > 8.0f);
        CREDO_VERUM (cervix < 30.0f);
        CREDO_VERUM (venter > 2.0f * cervix);
    }
}

/* tabula alta, planities humilis; rivi semper descendunt et in aqua
 * iacent, a pede montis ad stagnum */
interior vacuum
_sectio_mons (
    CredoContextus* c)
{
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
        TerrenumRegio     regio = terrenum_regio(semen,
            TERRENUM_PLAGA_PINETUM);
        TerrenumTofiLocus l;
        TerrenumTofiFons  p[TERRENUM_TOFI_RIVI_PUNCTA];
        i32               r;

        CREDO_VERUM (terrenum_tofi_locum_ponere(TERRENUM_TOFI_MONS,
            &regio, &l));
        CREDO_VERUM (terrenum_altitudo(&regio, 0.0f, -20.0f) - l.aqua
            > 44.0f);
        CREDO_VERUM (terrenum_altitudo(&regio, 400.0f, 90.0f) - l.aqua
            < 5.0f);
        per (r = ZEPHYRUM; r < TERRENUM_TOFI_RIVI; r++)
        {
            i32 n = terrenum_tofi_loci_rivus(&l, r, p);
            i32 k;

            CREDO_AEQUALIS_I32 (n, TERRENUM_TOFI_RIVI_PUNCTA);
            CREDO_VERUM (p[ZEPHYRUM].libra - l.aqua > 14.0f);
            CREDO_VERUM (p[n - I].libra - l.aqua < 0.5f);
            per (k = ZEPHYRUM; k < n; k++)
            {
                f32 h = terrenum_altitudo(&regio, p[k].x, p[k].z);

                /* margo fontis sub ripam superiorem exit */
                CREDO_VERUM (h < p[k].libra + (k < IV ? 0.7f : 0.0f));
                CREDO_VERUM (h > p[k].libra - 1.5f);
                CREDO_VERUM (k == ZEPHYRUM
                    || p[k].libra <= p[k - I].libra);
            }
        }
        /* aqua loci: in rivo libra eius (herbae ibi non crescunt), in
         * agris et in tabula aqua regionis */
        (vacuum)terrenum_tofi_loci_rivus(&l, ZEPHYRUM, p);
        CREDO_VERUM (terrenum_aqua_loci(&regio, p[XX].x, p[XX].z)
            > terrenum_altitudo(&regio, p[XX].x, p[XX].z));
        CREDO_VERUM (terrenum_aqua_loci(&regio, 0.0f, 0.0f)
            < l.aqua + 0.01f);
        CREDO_AEQUALIS_I32 (terrenum_tofi_loci_rivus(&l,
            TERRENUM_TOFI_RIVI, p), ZEPHYRUM);
        l.genus = TERRENUM_TOFI_VALLIS;
        CREDO_AEQUALIS_I32 (terrenum_tofi_loci_rivus(&l, ZEPHYRUM, p),
            ZEPHYRUM);
    }
}

/* via cava: ab ostio ad planitiem sine gradu ascenditur; ubi plana
 * est, plus XXVIII unitates infra planitiem */
interior vacuum
_sectio_cava (
    CredoContextus* c)
{
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
        TerrenumRegio     regio = terrenum_regio(semen,
            TERRENUM_PLAGA_PINETUM);
        TerrenumTofiLocus l;
        f32               prior = -1.0f;
        f32               z;

        CREDO_VERUM (terrenum_tofi_locum_ponere(TERRENUM_TOFI_CAVA,
            &regio, &l));
        per (z = 0.0f; z > -215.0f; z -= 2.0f)
        {
            f32 imum = 1000.0f;
            f32 x;

            per (x = -40.0f; x <= 40.0f; x += 0.5f)
            {
                f32 h = terrenum_altitudo(&regio, x, z);

                imum = h < imum ? h : imum;
            }
            si (prior >= 0.0f)
            {
                CREDO_VERUM (imum - prior < 1.2f);
                CREDO_VERUM (imum - prior > -0.4f);
            }
            prior = imum;
            si (z > -85.0f)
            {
                CREDO_VERUM (terrenum_altitudo(&regio, 45.0f, z) - imum
                    > 28.0f);
            }
        }
    }
}

/* coni: in valle, inter se distantes; stratum pileorum planitiei
 * proximum et longe supra solum; ordo idem quacumque capacitate */
interior vacuum
_sectio_coni (
    CredoContextus* c)
{
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
        TerrenumRegio     regio = terrenum_regio(semen,
            TERRENUM_PLAGA_PINETUM);
        TerrenumTofiLocus l;
        TerrenumTofiConus p[TERRENUM_TOFI_CONI_MAXIMI];
        TerrenumTofiConus q[X];
        f32               planities;
        i32               n;
        i32               k;
        i32               j;

        CREDO_VERUM (terrenum_tofi_locum_ponere(TERRENUM_TOFI_CONI,
            &regio, &l));
        planities  = terrenum_altitudo(&regio, 200.0f, 0.0f);
        n          = terrenum_tofi_loci_coni(&l, p,
            TERRENUM_TOFI_CONI_MAXIMI);
        CREDO_VERUM (n >= XXX);
        per (k = ZEPHYRUM; k < n; k++)
        {
            f32 h = terrenum_altitudo(&regio, p[k].x, p[k].z);
            f32 longa = 0.5f * terrenum_tofi_coni_forma(p[k].forma)
                .altitudo;

            CREDO_VERUM (terrenum_tofi_loci_ripa(&l, p[k].x, p[k].z)
                < 0.0f);
            CREDO_VERUM (p[k].libra - h > 20.0f);
            /* pes sub humo latet */
            CREDO_VERUM (p[k].libra - longa < h);
            CREDO_VERUM (planities - p[k].libra < 4.0f
                && p[k].libra - planities < 1.0f);
            CREDO_VERUM (p[k].forma < TERRENUM_TOFI_CONI_FORMAE);
            per (j = ZEPHYRUM; j < k; j++)
            {
                f32 dx   = p[k].x - p[j].x;
                f32 d_z  = p[k].z - p[j].z;

                CREDO_VERUM (dx * dx + d_z * d_z > 64.0f);
            }
        }
        CREDO_AEQUALIS_I32 (terrenum_tofi_loci_coni(&l, q, X), X);
        CREDO_VERUM (memcmp(p, q, magnitudo(q)) == ZEPHYRUM);
        l.genus = TERRENUM_TOFI_VALLIS;
        CREDO_AEQUALIS_I32 (terrenum_tofi_loci_coni(&l, q, X),
            ZEPHYRUM);
    }
}

/* terra propinqua et longinqua (nuda) eadem: aliter spinae procul */
interior vacuum
_sectio_terra (
    CredoContextus* c)
{
    TerrenumRegio     regio = terrenum_regio(VII,
        TERRENUM_PLAGA_PINETUM);
    TerrenumTofiLocus l;
    f32               x;

    (vacuum)c;
    CREDO_VERUM (terrenum_tofi_locum_ponere(TERRENUM_TOFI_LINGUA,
        &regio, &l));
    per (x = -900.0f; x < 900.0f; x += 7.3f)
    {
        f32 h = terrenum_tofi_loci_altitudo(&l, x, x * 0.7f);

        CREDO_VERUM (terrenum_altitudo(&regio, x, x * 0.7f) == h);
        CREDO_VERUM (terrenum_altitudo_nuda(&regio, x, x * 0.7f) == h);
    }
}

interior vacuum
_sectio_nihil (
    CredoContextus* c)
{
    TerrenumRegio     regio = terrenum_regio(I,
        TERRENUM_PLAGA_PINETUM);
    TerrenumTofiLocus l;

    (vacuum)c;
    CREDO_AEQUALIS_I32 (terrenum_tofi_locus_ex_titulo("vallis"),
        TERRENUM_TOFI_VALLIS);
    CREDO_AEQUALIS_I32 (terrenum_tofi_locus_ex_titulo("lingua"),
        TERRENUM_TOFI_LINGUA);
    CREDO_AEQUALIS_I32 (terrenum_tofi_locus_ex_titulo("mons"),
        TERRENUM_TOFI_MONS);
    CREDO_AEQUALIS_I32 (terrenum_tofi_locus_ex_titulo("cava"),
        TERRENUM_TOFI_CAVA);
    CREDO_AEQUALIS_I32 (terrenum_tofi_locus_ex_titulo("coni"),
        TERRENUM_TOFI_CONI);
    CREDO_AEQUALIS_I32 (terrenum_tofi_locus_ex_titulo("roma"),
        TERRENUM_TOFI_LOCORUM);
    CREDO_AEQUALIS_I32 (terrenum_tofi_locus_ex_titulo(NIHIL),
        TERRENUM_TOFI_LOCORUM);
    CREDO_FALSUM (terrenum_tofi_locum_ponere(TERRENUM_TOFI_LOCORUM,
        &regio, &l));
    CREDO_FALSUM (terrenum_tofi_locum_ponere(ZEPHYRUM, NIHIL, &l));
    CREDO_FALSUM (terrenum_tofi_locum_ponere(ZEPHYRUM, &regio, NIHIL));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "vallis", _sectio_vallis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lingua", _sectio_lingua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mons", _sectio_mons, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cava", _sectio_cava, NIHIL, NIHIL, NIHIL, NIHIL },
    { "coni", _sectio_coni, NIHIL, NIHIL, NIHIL, NIHIL },
    { "terra", _sectio_terra, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nihil", _sectio_nihil, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("terrenum_tofi_loca", SECTIONES);
}
