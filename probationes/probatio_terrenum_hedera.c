/* probatio_terrenum_hedera.c - tofus plantas regit: imum vallis udum,
 * tabula sicca; hedera in parietibus vallis clausae crescit, in rupe
 * aperta nulla; regula ablata nihil mutat. */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "ambulator_silva.h"
#include "terrenum.h"
#include "terrenum_hedera.h"
#include "terrenum_moles.h"
#include "terrenum_tofi_loca.h"
#include "terrenum_tofi_solum.h"
#include "terrenum_tofus.h"
#include <string.h>

#define SEMEN  VII

interior TerrenumTofus
_tofus (vacuum)
{
    TerrenumTofus t = terrenum_tofus_ordinarius(SEMEN);

    t.pars = 1.0f;
    redde t;
}

/* punctum vallis: medium imi in linea z */
interior f32
_imum_invenire (
    constans TerrenumTofiLocus* locus,
                           f32  z)
{
    f32 optimum  = 0.0f;
    f32 minima   = 1.0e9f;
    s32 x;

    per (x = -C; x <= C; x++)
    {
        f32 r = terrenum_tofi_loci_ripa(locus, (f32)x, z);

        si (r < minima)
        {
            minima   = r;
            optimum  = (f32)x;
        }
    }
    redde optimum;
}

interior vacuum
_sectio_solum (
    CredoContextus* contextus)
{
        TerrenumRegio regio = ambulator_regio(SEMEN,
            TERRENUM_PLAGA_PINETUM);
        TerrenumRegio nuda;
    TerrenumTofiLocus locus;
   TerrenumTofiFontes fontes;
        TerrenumTofus tofus = _tofus();
                  s32 z;

    (vacuum)contextus;
    CREDO_NECESSE (terrenum_tofi_locum_ponere(TERRENUM_TOFI_VALLIS,
        &regio, &locus));
    per (z = -LX; z <= LX; z += XX)
    {
        f32 x = _imum_invenire(&locus, (f32)z);

        CREDO_VERUM (terrenum_situs(&regio, x, (f32)z) > 0.3f);
        CREDO_VERUM (terrenum_situs(&regio, x + 70.0f, (f32)z)
            < -0.3f);
    }

    CREDO_GRADUS("regula data et ablata: regio eadem");
    nuda = regio;
    terrenum_tofi_regioni_dare(&tofus, &regio);
    CREDO_NON_NIHIL (regio.tofus.datum);
    CREDO_VERUM (regio.tofus.quota(regio.tofus.datum, 3.0f, 0.0f,
        9.0f) == 1.0f);
    terrenum_tofi_regioni_dare(NIHIL, &regio);
    CREDO_VERUM (regio.tofus.quota == NIHIL
        && nuda.tofus.quota == NIHIL);

    CREDO_GRADUS("fontes montis: ad fontem udum, procul siccum");
    regio = ambulator_regio(SEMEN, TERRENUM_PLAGA_PINETUM);
    CREDO_NECESSE (terrenum_tofi_locum_ponere(TERRENUM_TOFI_MONS,
        &regio, &locus));
    terrenum_tofi_regioni_dare(&tofus, &regio);
    terrenum_tofi_fontes_dare(&locus, &regio, &fontes);
    CREDO_MAIOR_I32 (fontes.numerus, ZEPHYRUM);
    CREDO_VERUM (terrenum_tofi_udum(&fontes, fontes.puncta[0].x, 0.0f,
        fontes.puncta[0].z) == 1.0f);
    CREDO_VERUM (terrenum_tofi_udum(&fontes, 0.0f, 0.0f, 0.0f)
        == 0.0f);
}

/* arbores regionis per titulum in quadrato 240 x 240 */
interior i32
_arbores (
    constans TerrenumRegio* regio,
        constans character* titulus)
{
    TerrenumRes res;
            i32 n = ZEPHYRUM;
            s32 a;
            s32 b;

    per (a = -LX; a < LX; a++)
    {
        per (b = -LX; b < LX; b++)
        {
            si (   terrenum_res_cellae(regio, a, b, &res)
                && res.genus == TERRENUM_RES_ARBOR
                && strcmp(regio->species[res.arbor].species->titulus,
                    titulus) == ZEPHYRUM)
            {
                n++;
            }
        }
    }
    redde n;
}

/* frigida: nullae arbores calidae; calida: betulae nullae */
interior vacuum
_sectio_calor (
    CredoContextus* contextus)
{
    hic_manens constans character* CALIDAE[] = {
        "ilex", "pinea", "cupressus", "genista"
    };
    hic_manens constans character* FRIGIDAE[] = {
        "betula", "acer", "picea", "abies", "betula_lutea"
    };
    TerrenumRegio regio = ambulator_regio(SEMEN,
                      TERRENUM_PLAGA_PINETUM);
    TerrenumRegio palus = ambulator_regio(SEMEN,
                      TERRENUM_PLAGA_PALUS);
              i32 k;

    (vacuum)contextus;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        CREDO_AEQUALIS_I32 (_arbores(&regio, CALIDAE[k]), ZEPHYRUM);
    }
    CREDO_MAIOR_I32 (_arbores(&regio, "betula"), ZEPHYRUM);
    CREDO_MAIOR_I32 (_arbores(&palus, "betula"), ZEPHYRUM);
    regio.calor = 1.0f;
    palus.calor = 1.0f;
    per (k = ZEPHYRUM; k < V; k++)
    {
        CREDO_AEQUALIS_I32 (_arbores(&regio, FRIGIDAE[k]), ZEPHYRUM);
        CREDO_AEQUALIS_I32 (_arbores(&palus, FRIGIDAE[k]), ZEPHYRUM);
    }
    CREDO_MAIOR_I32 (_arbores(&regio, "ilex"), X);
    CREDO_MAIOR_I32 (_arbores(&regio, "pinea"), X);
}

/* folia hederae in tesseris circa locum (cx, 0) */
interior i32
_folia (
    constans TerrenumRegio* regio,
    constans TerrenumTofus* tofus,
                       f32  cx,
                   Piscina* piscina,
              TerrenumUmor* umor)
{
        TerrenumMolesForma forma = terrenum_moles_forma_ordinaria();
    TerrenumMolesReticulum moles;
                       i32 n = ZEPHYRUM;
                       i32 k;

    forma.tofus = tofus;
    memset(umor, ZEPHYRUM, magnitudo(*umor));
    CREDO_NECESSE (terrenum_molem_struere(regio, cx, 0.0f, 32.0f,
        &forma, piscina, &moles));
    CREDO_VERUM (terrenum_hederam_struere(regio, &moles, NIHIL,
        ZEPHYRUM, SEMEN,
        piscina, umor));
    per (k = ZEPHYRUM; k < umor->triangula; k++)
    {
        n += umor->genera[k] >= TERRENUM_UMOR_HEDERA_CLARA ? I
            : ZEPHYRUM;
    }
    redde n;
}

interior vacuum
_sectio_hedera (
    CredoContextus* contextus)
{
              Piscina* piscina = piscina_generare_dynamicum(
                  "probatio_terrenum_hedera", (memoriae_index)XVI
                      * MXXIV * MXXIV);
        TerrenumRegio regio = ambulator_regio(SEMEN,
            TERRENUM_PLAGA_PINETUM);
    TerrenumTofiLocus locus;
        TerrenumTofus tofus = _tofus();
         TerrenumUmor a;
         TerrenumUmor b;
                  i32 n = ZEPHYRUM;
                  s32 t;

    (vacuum)contextus;
    CREDO_NECESSE (piscina != NIHIL);
    CREDO_NECESSE (terrenum_tofi_locum_ponere(TERRENUM_TOFI_VALLIS,
        &regio, &locus));
    per (t = -II; t < II; t++)
    {
        n += _folia(&regio, &tofus, 32.0f * (f32)t, piscina, &a);
    }
    CREDO_MAIOR_I32 (n, D);

    CREDO_GRADUS("idem locus eadem folia");
    n = _folia(&regio, &tofus, -32.0f, piscina, &a);
    CREDO_AEQUALIS_I32 (_folia(&regio, &tofus, -32.0f, piscina, &b),
        n);
    CREDO_VERUM (a.triangula == b.triangula && (a.triangula < I
        || memcmp(a.anguli, b.anguli, (memoriae_index)a.triangula * III
            * magnitudo(StereometriaVector)) == ZEPHYRUM));

    CREDO_GRADUS("planities sine pariete: nulla; argumenta prava");
    CREDO_AEQUALIS_I32 (_folia(&regio, &tofus, 192.0f, piscina, &a),
        ZEPHYRUM);
    CREDO_FALSUM (terrenum_hederam_struere(&regio, NIHIL, NIHIL,
        ZEPHYRUM, SEMEN,
        piscina, &a));
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "solum", _sectio_solum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "calor", _sectio_calor, NIHIL, NIHIL, NIHIL, NIHIL },
    { "hedera", _sectio_hedera, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("terrenum_hedera", SECTIONES);
}
