/* probatio_corpora_acervi.c - vide corpora_mores_minuti in corpora.h
 *
 * Acervi rerum tenuium: quinque et decem nummi (12 x 2 cm), quattuor
 * catini (22 x 2 cm) per 30 secunda stant et ad summum 1 mm per
 * superficiem subsidunt; bita: digesta fixa. Mores ordinarii in eadem
 * scena limitem superant: scaena ergo vitium videt.
 */
#include "latina.h"
#include "corpora.h"
#include "corpora_forma.h"
#include "credo.h"
#include "piscina.h"
#include "stereometria.h"
#include <stdio.h>
#include <string.h>

#define GRADUS           1800u
#define PLURIMI          X
#define CRASSITUDO       0.02f
#define PER_SUPERFICIEM  0.001f
/* centrum summi a loco suo ad latus */
#define DECLINATIO       0.02f

nomen structura {
    f32 subsidit;       /* summus, metra */
    f32 declinat;       /* maxima omnium, metra */
    i32 inversi;        /* ordo turbatus */
    i32 vigilantia;     /* non quiescentes */
    i32 digestum;
} Acervus;

/* octo anguli: numeri scripti, ne cos et sin systematum differant */
interior vacuum
_discum_struere (
                f32  radius,
    CorporaConvexum* convexum)
{
    hic_manens constans f32 ANGULI[VIII][II] = {
        { 1.0f, 0.0f }, { 0.7071f, 0.7071f }, { 0.0f, 1.0f },
        { -0.7071f, 0.7071f }, { -1.0f, 0.0f }, { -0.7071f, -0.7071f },
        { 0.0f, -1.0f }, { 0.7071f, -0.7071f }
    };
    StereometriaVector puncta[XVI];
                   i32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 x = ANGULI[k][ZEPHYRUM] * radius;
        f32 z = ANGULI[k][I] * radius;

        puncta[k] = stereometria_vector(x, 0.5f * CRASSITUDO, z);
        puncta[k + VIII] = stereometria_vector(x, -0.5f * CRASSITUDO,
            z);
    }
    CREDO_AEQUALIS_I32 ((i32)corpora_convexum_struere(puncta, XVI,
        convexum), (i32)CORPORA_CONVEXUM_BONUM);
}

interior Acervus
_acervum_agere (
    constans CorporaMores* mores,
                      f32  radius,
                      i32  numerus)
{
             Piscina* piscina = piscina_generare_dynamicum(
                 "corpora_acervi", 1048576u);
       CorporaMundus* mundus = corpora_creare(piscina, NIHIL, mores);
    CorporaSoliMores  solum  = corpora_solum_ordinarium();
     CorporaConvexum  convexum;
        CorporaForma  forma;
    CorporaManubrium  corpora[PLURIMI];
     CorporaNumeri  numeri;
             Acervus  a;
                 f32  prior = 0.0f;
                 i32  k;

    memset(&a, ZEPHYRUM, magnitudo(a));
    CREDO_NON_NIHIL (mundus);
    CREDO_VERUM (corpora_solum_ponere(mundus, &solum));
    _discum_struere(radius, &convexum);
    forma = corpora_forma_convexum(&convexum);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        CorporaSitus situs = corpora_situs_identitas();

        situs.positio = stereometria_vector(0.0f, CRASSITUDO
            * ((f32)k + 0.5f) + 0.0002f * (f32)(k + I), 0.0f);
        corpora[k] = corpora_addere(mundus, CORPORA_MOBILE, &situs);
        CREDO_VERUM (corpora_formam_addere(mundus, corpora[k], &forma,
            NIHIL, NIHIL));
    }
    per (k = ZEPHYRUM; k < GRADUS; k++)
    {
        corpora_gradi(mundus, NIHIL);
    }
    CREDO_VERUM (corpora_sani(mundus));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        StereometriaVector p = corpora_situs(mundus,
            corpora[k]).positio;
                       f32 d = p.x * p.x + p.z * p.z;

        a.declinat   = d > a.declinat ? d : a.declinat;
        a.inversi   += p.y > prior ? ZEPHYRUM : I;
        a.subsidit   = CRASSITUDO * ((f32)k + 0.5f) - p.y;
        prior        = p.y;
    }
    corpora_numeri(mundus, &numeri);
    a.vigilantia = numeri.vigilantia;
    a.digestum = corpora_digestum(mundus);
    piscina_destruere(piscina);
    redde a;
}

interior vacuum
_iudicare (
    constans character* titulus,
                   f32  radius,
                   i32  numerus,
                   i32  digestum)
{
    CorporaMores  ordinarii  = corpora_mores_ordinarii();
    CorporaMores  minuti     = corpora_mores_minuti();
             f32  limes      = PER_SUPERFICIEM * (f32)numerus;
         Acervus  a = _acervum_agere(&minuti, radius, numerus);
         Acervus  b = _acervum_agere(&ordinarii, radius, numerus);

    imprimere("\n    %s: minuti %.1f mm (limes %.0f), ordinarii %.1f"
        " mm, digestum 0x%08Xu\n", titulus, (f64)a.subsidit * 1000.0,
        (f64)limes * 1000.0, (f64)b.subsidit * 1000.0, a.digestum);
    CREDO_VERUM (a.subsidit < limes);
    CREDO_VERUM (a.subsidit > -limes);
    CREDO_VERUM (a.declinat < DECLINATIO * DECLINATIO);
    CREDO_AEQUALIS_I32 (a.inversi, ZEPHYRUM);
    /* vigil acervus lente ad latus repit et tandem cadit */
    CREDO_AEQUALIS_I32 (a.vigilantia, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (a.digestum, digestum);
    CREDO_VERUM (b.subsidit > limes * 3.0f);
}

interior vacuum
_sectio_nummi (
    CredoContextus* contextus)
{
    (vacuum)contextus;
    _iudicare("quinque nummi", 0.06f, V, 0x4A2C69ABu);
}

interior vacuum
_sectio_nummi_decem (
    CredoContextus* contextus)
{
    (vacuum)contextus;
    _iudicare("decem nummi", 0.06f, X, 0x59B1D155u);
}

interior vacuum
_sectio_catini (
    CredoContextus* contextus)
{
    (vacuum)contextus;
    _iudicare("quattuor catini", 0.11f, IV, 0xD8686B53u);
}

/* tres tantum mutantur: ceteri ut ordinarii */
interior vacuum
_sectio_mores (
    CredoContextus* contextus)
{
    CorporaMores ordinarii  = corpora_mores_ordinarii();
    CorporaMores minuti     = corpora_mores_minuti();

    (vacuum)contextus;
    CREDO_AEQUALIS_I32 (minuti.subgradus, XII);
    CREDO_VERUM (minuti.laxitas < ordinarii.laxitas);
    /* frequentia maior quartam partem subgraduum excederet */
    CREDO_VERUM (minuti.tactus_frequentia * minuti.tempus * 4.0f
        < (f32)minuti.subgradus * 1.001f);
    minuti.subgradus          = ordinarii.subgradus;
    minuti.laxitas            = ordinarii.laxitas;
    minuti.tactus_frequentia  = ordinarii.tactus_frequentia;
    CREDO_AEQUALIS_S32 (memcmp(&minuti, &ordinarii, magnitudo(minuti)),
        ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "mores", _sectio_mores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nummi", _sectio_nummi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nummi decem", _sectio_nummi_decem, NIHIL, NIHIL, NIHIL, NIHIL },
    { "catini", _sectio_catini, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("corpora_acervi", SECTIONES);
}
