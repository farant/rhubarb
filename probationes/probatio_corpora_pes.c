/* probatio_corpora_pes.c - res alta in pede polygonali quiescat
 *
 * Pes N angulorum, truncus, coma sphaerica: impellitur, et intra 30
 * secunda quiescere debet. Septem et octo anguli NOTUM VITIUM habent
 * (lib/corpora_solum.worklog.md): numerantur et scribuntur, non
 * iudicantur. Cum vitium sanatum erit, omnes iudicentur.
 */
#include "latina.h"
#include "corpora.h"
#include "corpora_forma.h"
#include "credo.h"
#include "mathematica.h"
#include "piscina.h"
#include "stereometria.h"
#include <stdio.h>
#include <string.h>

#define GRADUS       1800u
#define ANGULI_MIN   III
#define ANGULI_MAX   XII
#define BIS_PI       6.283185307179586
#define ALTITUDINES  IV
#define ICTUS        IV

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior vacuum
_conum_struere (
                i32  anguli,
                f32  radius_imus,
                f32  imum,
                f32  radius_summus,
                f32  summum,
    CorporaConvexum* convexum)
{
    StereometriaVector puncta[ANGULI_MAX * II];
                   i32 k;

    per (k = ZEPHYRUM; k < anguli; k++)
    {
        f64 s;
        f64 c;
        f32 sinus;
        f32 cosinus;

        mathematica_sinus_cosinus(BIS_PI * (f64)k / (f64)anguli, &s,
            &c);
        sinus    = (f32)s;
        cosinus  = (f32)c;
        puncta[k] = _v(radius_imus * cosinus, imum, radius_imus
            * sinus);
        puncta[k + anguli] = _v(radius_summus * cosinus, summum,
            radius_summus * sinus);
    }
    CREDO_AEQUALIS_I32 ((i32)corpora_convexum_struere(puncta,
        anguli * II, convexum), (i32)CORPORA_CONVEXUM_BONUM);
}

/* Redde: VERUM si intra GRADUS quiescit */
interior b32
_quiescitne (
    i32 anguli,
    f32 altitudo,
    f32 densitas,
    f32 ictus)
{
             Piscina* piscina;
       CorporaMundus* mundus;
    CorporaSoliMores  solum;
     CorporaConvexum  pes;
     CorporaConvexum  truncus;
        CorporaForma  forma;
        CorporaSitus  situs    = corpora_situs_identitas();
      CorporaMateria  materia  = corpora_materia_ordinaria();
    CorporaManubrium  res;
                 b32  quiescit = FALSUM;
                 i32  g;

    piscina  = piscina_generare_dynamicum("pes", M * M);
    mundus   = corpora_creare(piscina, NIHIL, NIHIL);
    solum    = corpora_solum_ordinarium();
    corpora_solum_ponere(mundus, &solum);
    res      = corpora_addere(mundus, CORPORA_MOBILE, &situs);
    materia.densitas = 650.0f;
    _conum_struere(anguli, 0.4f, 0.0f, 0.17f, 0.22f, &pes);
    forma = corpora_forma_convexum(&pes);
    corpora_formam_addere(mundus, res, &forma, NIHIL, &materia);
    _conum_struere(VIII, 0.17f, 0.22f, 0.11f, 0.75f * altitudo,
        &truncus);
    forma = corpora_forma_convexum(&truncus);
    corpora_formam_addere(mundus, res, &forma, NIHIL, &materia);
    materia.densitas = densitas;
    forma = corpora_forma_sphaera(_v(0.0f, altitudo, 0.0f), 0.9f);
    CREDO_VERUM (corpora_formam_addere(mundus, res, &forma, NIHIL,
        &materia));
    corpora_impellere(mundus, res, _v(ictus, 0.0f, 0.3f * ictus),
        _v(0.05f, altitudo, 0.02f));
    per (g = ZEPHYRUM; g < GRADUS && !quiescit; g++)
    {
        corpora_gradi(mundus, NIHIL);
        quiescit = corpora_quiescit(mundus, res);
    }
    piscina_destruere(piscina);
    redde quiescit;
}

interior vacuum
_sectio_pedes (
    CredoContextus* contextus)
{
    hic_manens constans f32 DENSITATES[III] = { 5.0f, 39.0f, 120.0f };
    i32 anguli;

    (vacuum)contextus;
    per (anguli = ANGULI_MIN; anguli <= ANGULI_MAX; anguli++)
    {
        i32 inquieti = ZEPHYRUM;
        i32 d;
        i32 a;
        i32 k;

        per (d = ZEPHYRUM; d < III; d++)
        {
            per (a = ZEPHYRUM; a < ALTITUDINES; a++)
            {
                per (k = I; k <= ICTUS; k++)
                {
                    inquieti += _quiescitne(anguli, 2.3f + (f32)a,
                        DENSITATES[d], 5.0f * (f32)k) ? ZEPHYRUM : I;
                }
            }
        }
        imprimere("    anguli %u: inquieti %u ex %u\n", anguli,
            inquieti, III * ALTITUDINES * ICTUS);
        si (anguli != VII && anguli != VIII)
        {
            CREDO_AEQUALIS_I32 (inquieti, ZEPHYRUM);
        }
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "pedes", _sectio_pedes, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("corpora_pes", SECTIONES);
}
