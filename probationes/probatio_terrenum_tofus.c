/* probatio_terrenum_tofus.c - tofus in rupibus terrae
 * (terrenum_tofus.h)
 *
 * Terra ficta: gradus unus altus XV, paries fere ad x = XXIV, orae
 * sinuosae. PROPRIETATES probantur, non valores seminis certi.
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "terrenum_tofus.h"
#include <math.h>
#include <string.h>

#define LATUS_CAMPI  C
#define ALTUM        15.0f

hic_manens f32 ALTITUDINES[LATUS_CAMPI * LATUS_CAMPI];

interior TerrenumTofiCampus
_campus (
    f32 altum)
{
    TerrenumTofiCampus c;
                   s32 i;

    per (i = ZEPHYRUM; i < LATUS_CAMPI * LATUS_CAMPI; i++)
    {
        f32 x      = (f32)(i % LATUS_CAMPI) - 16.0f;
        f32 z      = (f32)(i / LATUS_CAMPI) - 16.0f;
        f32 limes  = 24.0f + 3.0f * (f32)sin((f64)z * 0.21);

        ALTITUDINES[i] = x < limes ? altum : 0.0f;
    }
    c.altitudines  = ALTITUDINES;
    c.n            = LATUS_CAMPI;
    c.origo_x      = -XVI;
    c.origo_z      = -XVI;
    c.vetita       = NIHIL;
    redde c;
}

interior TerrenumTofus
_totus (vacuum)
{
    TerrenumTofus t = terrenum_tofus_ordinarius(VII);

    t.pars = 1.0f;
    redde t;
}

interior vacuum
_sectio_strata (
    CredoContextus* c)
{
    TerrenumTofus t      = _totus();
              s32 prius  = terrenum_tofus_stratum(&t, -40.0f, NIHIL,
                  NIHIL);
              i32 dura   = ZEPHYRUM;
              i32 omnia  = ZEPHYRUM;
              f32 y;

    (vacuum)c;
    per (y = -40.0f; y < 60.0f; y += 0.1f)
    {
        f32 imum;
        f32 summum;
        s32 k = terrenum_tofus_stratum(&t, y, &imum, &summum);

        CREDO_NECESSE (imum <= y && y < summum);
        CREDO_NECESSE (k == prius || k == prius + I);
        CREDO_NECESSE (summum - imum > 1.5f && summum - imum < 11.0f);
        dura += k & I ? ZEPHYRUM : I;
        omnia++;
        prius = k;
    }
    /* durum maiorem partem habet, molle numquam deest */
    CREDO_VERUM (dura * II > omnia);
    CREDO_VERUM (dura * X < omnia * IX);
}

interior vacuum
_sectio_forma (
    CredoContextus* c)
{
                Piscina* piscina = piscina_generare_dynamicum(
                    "probatio_tofi_forma", M * M);
          TerrenumTofus tofus   = _totus();
     TerrenumTofiCampus campus  = _campus(ALTUM);
  TerrenumTofiReticulum r;
  TerrenumTofiReticulum iterum;
                    i32 numeri[TERRENUM_TOFUS_GENERA];
                    f64 foras[II];
                    i32 parietis[II];
                    i32 k;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    CREDO_NECESSE (terrenum_tofum_struere(&tofus, &campus, 0.0f, 0.0f,
        32.0f, NIHIL, ZEPHYRUM, piscina, piscina, &r));
    CREDO_NECESSE (r.triangula > M);
    memset(numeri, ZEPHYRUM, magnitudo(numeri));
    foras[ZEPHYRUM]     = 0.0;
    foras[I]            = 0.0;
    parietis[ZEPHYRUM]  = ZEPHYRUM;
    parietis[I]         = ZEPHYRUM;
    per (k = ZEPHYRUM; k < r.triangula; k++)
    {
        constans StereometriaVector* a = r.anguli + k * III;
                 StereometriaVector  medium = stereometria_scalare(
                     stereometria_addere(a[ZEPHYRUM],
                         stereometria_addere(a[I], a[II])),
                         1.0f / 3.0f);
                                f32 limes = 24.0f + 3.0f * (f32)sin(
                                    (f64)medium.z * 0.21);
                                i32 p;

        CREDO_NECESSE (r.genera[k] < TERRENUM_TOFUS_GENERA);
        CREDO_NECESSE (medium.x > -0.5f && medium.x < 32.5f);
        CREDO_NECESSE (medium.z > -0.5f && medium.z < 32.5f);
        CREDO_NECESSE (medium.y > -1.5f && medium.y < ALTUM + 1.5f);
        per (p = ZEPHYRUM; p < VI; p++)
        {
            CREDO_NECESSE (r.pondera[k * VI + p] >= 0.0f
                && r.pondera[k * VI + p] <= 1.0f);
        }
        numeri[r.genera[k]]++;
        /* paries medius: extra arenam et moles */
        si (medium.y > 5.0f && medium.y < ALTUM - 1.0f)
        {
            i32 molle = r.genera[k] == TERRENUM_TOFUS_DURUS ? ZEPHYRUM
                : I;

            foras[molle] += (f64)(medium.x - limes);
            parietis[molle]++;
        }
    }
    CREDO_VERUM (numeri[TERRENUM_TOFUS_DURUS] > C);
    CREDO_VERUM (numeri[TERRENUM_TOFUS_MOLLIS]
        + numeri[TERRENUM_TOFUS_UMBRA] > C);
    CREDO_VERUM (numeri[TERRENUM_TOFUS_ARENA] > C);
    /* durum supra molle prominet */
    CREDO_NECESSE (parietis[ZEPHYRUM] > ZEPHYRUM
        && parietis[I] > ZEPHYRUM);
    CREDO_VERUM (foras[ZEPHYRUM] / parietis[ZEPHYRUM]
        > foras[I] / parietis[I] + 0.2);

    CREDO_NECESSE (terrenum_tofum_struere(&tofus, &campus, 0.0f, 0.0f,
        32.0f, NIHIL, ZEPHYRUM, piscina, piscina, &iterum));
    CREDO_AEQUALIS_I32 (iterum.triangula, r.triangula);
    CREDO_VERUM (memcmp(iterum.anguli, r.anguli,
        (memoriae_index)r.triangula * III
        * magnitudo(StereometriaVector)) == ZEPHYRUM);
    piscina_destruere(piscina);
}

/* anguli in plano z = XXXII utrimque iidem: nulla rima inter tesseras.
 * Craticulae congruunt, ergo vertices cellularum communium iidem */
interior vacuum
_sectio_vicinae (
    CredoContextus* c)
{
                Piscina* piscina = piscina_generare_dynamicum(
                    "probatio_tofi_vicinae", M * M);
          TerrenumTofus tofus   = _totus();
     TerrenumTofiCampus campus  = _campus(ALTUM);
  TerrenumTofiReticulum a;
  TerrenumTofiReticulum b;
                    i32 ad_oram = ZEPHYRUM;
                    i32 congrui = ZEPHYRUM;
                    i32 k;
                    i32 j;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    CREDO_NECESSE (terrenum_tofum_struere(&tofus, &campus, 0.0f, 0.0f,
        32.0f, NIHIL, ZEPHYRUM, piscina, piscina, &a));
    CREDO_NECESSE (terrenum_tofum_struere(&tofus, &campus, 0.0f, 32.0f,
        32.0f, NIHIL, ZEPHYRUM, piscina, piscina, &b));
    /* vertex trianguli primi qui ultra limitem iacet a triangulo
     * vicinae tenetur */
    per (k = ZEPHYRUM; k < a.triangula * III; k++)
    {
        si (a.anguli[k].z <= 32.0f)
        {
            perge;
        }
        ad_oram++;
        per (j = ZEPHYRUM; j < b.triangula * III; j++)
        {
            StereometriaVector d = stereometria_subtrahere(a.anguli[k],
                b.anguli[j]);

            si (stereometria_productum(d, d) < 0.0004f)
            {
                congrui++;
                frange;
            }
        }
    }
    CREDO_VERUM (ad_oram > X);
    CREDO_VERUM (congrui * C >= ad_oram * XCVIII);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_nihil (
    CredoContextus* c)
{
                Piscina* piscina = piscina_generare_dynamicum(
                    "probatio_tofi_nihil", M * M);
          TerrenumTofus tofus   = _totus();
     TerrenumTofiCampus campus  = _campus(ALTUM);
  TerrenumTofiReticulum r;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    CREDO_FALSUM (terrenum_tofum_struere(NIHIL, &campus, 0.0f, 0.0f,
        32.0f, NIHIL, ZEPHYRUM, piscina, piscina, &r));
    CREDO_FALSUM (terrenum_tofum_struere(&tofus, NIHIL, 0.0f, 0.0f,
        32.0f, NIHIL, ZEPHYRUM, piscina, piscina, &r));
    CREDO_FALSUM (terrenum_tofum_struere(&tofus, &campus, 0.0f, 0.0f,
        0.0f, NIHIL, ZEPHYRUM, piscina, piscina, &r));
    CREDO_FALSUM (terrenum_tofum_struere(&tofus, &campus, 0.0f, 0.0f,
        32.0f, NIHIL, ZEPHYRUM, piscina, piscina, NIHIL));

    tofus.pars = 0.0f;
    CREDO_VERUM (terrenum_tofus_confinium(&tofus,
        stereometria_vector(3.0f, 0.0f, 9.0f)) < 0.0f);
    CREDO_VERUM (terrenum_tofum_struere(&tofus, &campus, 0.0f, 0.0f,
        32.0f, NIHIL, ZEPHYRUM, piscina, piscina, &r));
    CREDO_AEQUALIS_I32 (r.triangula, ZEPHYRUM);

    /* terra plana petram non habet */
    tofus.pars  = 1.0f;
    campus      = _campus(0.0f);
    CREDO_VERUM (terrenum_tofum_struere(&tofus, &campus, 0.0f, 0.0f,
        32.0f, NIHIL, ZEPHYRUM, piscina, piscina, &r));
    CREDO_AEQUALIS_I32 (r.triangula, ZEPHYRUM);

    /* murus in tota rupe stat: petra nusquam vestitur; eadem rupes sine
     * eo vestita est */
    campus = _campus(ALTUM);
    CREDO_VERUM (terrenum_tofum_struere(&tofus, &campus, 0.0f, 0.0f,
        32.0f, NIHIL, ZEPHYRUM, piscina, piscina, &r));
    CREDO_MAIOR_I32 (r.triangula, C);
    {
        hic_manens f32 VETITA[LATUS_CAMPI * LATUS_CAMPI];
                   i32 k;

        per (k = ZEPHYRUM; k < LATUS_CAMPI * LATUS_CAMPI; k++)
        {
            VETITA[k] = 1.0f;
        }
        campus.vetita = VETITA;
        CREDO_VERUM (terrenum_tofum_struere(&tofus, &campus, 0.0f, 0.0f,
            32.0f, NIHIL, ZEPHYRUM, piscina, piscina, &r));
        CREDO_AEQUALIS_I32 (r.triangula, ZEPHYRUM);
    }
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "strata", _sectio_strata, NIHIL, NIHIL, NIHIL, NIHIL },
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vicinae", _sectio_vicinae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nihil", _sectio_nihil, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("terrenum_tofus", SECTIONES);
}
