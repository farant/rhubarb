/* ambulator_campana.c - vide ambulator_campana.h */

#include "ambulator_campana.h"
#include "auditus.h"
#include "campana.h"
#include "campanae_infixum.h"
#include "constitutio_mores.h"
#include "internamentum.h"
#include "sonus_loci.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

#define FASCIA             1300.0f    /* Hz: inter gravem et acutam */
#define ACUTA_MEDIA        2400.0f    /* Hz quo aer acutam metitur */
#define PROPE              45.0f
#define SONUS_DECIBELLA    (-46.0f)
#define SONUS_MAXIMUS      15.0f      /* secundae tabulae */
#define FINIS_LENIS        3.0f
#define ECHO_MORA          0.29f
#define ECHO_VIS           0.22f
#define GRADUS_VOCIS       VIII       /* ut sonus_brevis */
#define MORA_LUCRORUM      0.1f       /* secundae inter lucra nova */
#define AULA_PROCUL        0.35f      /* missio addita procul */
#define UNITAS_METRI       1.15f      /* unitates mundi per metrum */
#define IMPULSUS           0.30f      /* radiani per secundam */
#define PENDULI_QUADRATUM  14.0f      /* (radiani per secundam)^2 */
#define PENDULI_FRENUM     0.45f
#define GRADUS_MAXIMUS     0.05f

hic_manens constans character* constans TITULI[AMBULATOR_CAMPANAE] = {
    "oppidi", "oppidi_minor"
};

hic_manens constans ConstitutioMos MORES[] = {
    { "campana.pulsat", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorCampanaMores, horae.pulsat),
      "0", "1", "1",
      "The town bell rings the hours; 0 for silence" },
    { "campana.intervallum", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorCampanaMores, horae.intervallum),
      "1", "12", "1",
      "Hours between two ringings: 3 rings at 6, 9, 12 and so on" },
    { "campana.prima", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorCampanaMores, horae.prima),
      "0", "23", "1",
      "First hour of the day the bell rings" },
    { "campana.ultima", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorCampanaMores, horae.ultima),
      "0", "23", "1",
      "Last hour of the day the bell rings" },
    { "campana.passus", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorCampanaMores, horae.passus),
      "0.8", "6", "0.1",
      "Seconds between two strokes" },
    { "campana.angelus", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorCampanaMores, horae.angelus),
      "0", "1", "1",
      "The small bell rings the Angelus at six, noon and six" },
    { "campana.vox", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorCampanaMores, vox),
      "0", "1", "0.05",
      "How loud the town bell is" },
    { "campana.procul", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorCampanaMores, procul),
      "100", "3000", "50",
      "From how far away the town bell is heard" },
    { "campana.aer", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorCampanaMores, aer),
      "0", "12", "0.5",
      "How quickly distance makes the bell duller" }
};

AmbulatorCampanaMores
ambulator_campanae_mores_ordinarii (vacuum)
{
    AmbulatorCampanaMores m;

    m.horae   = campana_horae_mores_ordinarii();
    m.vox     = 0.6f;
    m.procul  = 900.0f;
    m.aer     = 3.0f;
    redde m;
}

b32
ambulator_campanae_constitutio_instituere (
              Constitutio* tabula,
    AmbulatorCampanaMores* mores,
         ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "campana", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}

b32
ambulator_campanam_incipere (
    AmbulatorCampana* a,
             Piscina* piscina)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    campana_horae_parare(&a->horae);
    a->piscina  = piscina;
    a->liber    = campana_librum_legere(
        campanae_infixum_textus(piscina), piscina,
        internamentum_creare(piscina), NIHIL);
    a->valet = a->liber != NIHIL;
    redde a->valet;
}

interior vacuum
_tabulam_reddere (
                AmbulatorCampana* a,
    constans CampanaLibriCampana* c,
                             b32  acuta,
          AmbulatorCampanaTabula* tabula)
{
    CampanaIctus ictus;
             f32 mora;
             i32 n;
             i32 k;

    campana_ictum_parare(&ictus);
    si (acuta)
    {
        ictus.frequentia_ab = FASCIA;
    }
    alioquin
    {
        ictus.frequentia_ad = FASCIA;
    }
    mora  = campana_mora(&c->campana, &ictus, SONUS_DECIBELLA) + 0.5f;
    mora  = mora > SONUS_MAXIMUS ? SONUS_MAXIMUS : mora;
    n     = (i32)(mora * (f32)SONUS_FREQUENTIA);
    tabula->exempla = (f32*)piscina_allocare(a->piscina,
        ((memoriae_index)n + I) * magnitudo(f32));
    si (!tabula->exempla)
    {
        redde;
    }
    memset(tabula->exempla, ZEPHYRUM,
        ((memoriae_index)n + I) * magnitudo(f32));
    campana_ictum_addere(&c->campana, &ictus, tabula->exempla, n);
    campanae_echo_addere(tabula->exempla, n, ECHO_MORA, ECHO_VIS);
    campanae_finem_lenire(tabula->exempla, n, mora < II * FINIS_LENIS
        ? mora * 0.5f : FINIS_LENIS);
    per (k = ZEPHYRUM; k < n; k++)
    {
        tabula->exempla[k] *= c->amplitudo;
    }
    tabula->longitudo = n;
}

vacuum
ambulator_campanam_sonare (
    AmbulatorCampana* a,
        SonusAmbiens* ambiens)
{
    i32 k;

    si (!a->valet)
    {
        redde;
    }
    a->ambiens = ambiens;
    per (k = ZEPHYRUM; k < AMBULATOR_CAMPANAE; k++)
    {
        constans CampanaLibriCampana* c = campana_libri_invenire(
            a->liber, TITULI[k]);

        si (c)
        {
            _tabulam_reddere(a, c, FALSUM, &a->tabulae[k][ZEPHYRUM]);
            _tabulam_reddere(a, c, VERUM, &a->tabulae[k][I]);
        }
    }
}

b32
ambulator_campanam_suspendere (
    AmbulatorCampana* a,
                 i32  index,
                 f32  x,
                 f32  y,
                 f32  z,
                 f32  d_x,
                 f32  d_z,
                 f32  latitudo)
{
    constans CampanaLibriCampana* c;
           AmbulatorCampanaSedes* s;
                             f32  diametrum;

    si (!a->valet || index >= AMBULATOR_CAMPANAE)
    {
        redde FALSUM;
    }
    c = campana_libri_invenire(a->liber, TITULI[index]);
    si (!c)
    {
        redde FALSUM;
    }
    s          = &a->sedes[index];
    s->x       = x;
    s->y       = y;
    s->z       = z;
    s->d_x     = d_x;
    s->d_z     = d_z;
    diametrum  = c->campana.mores.diametrum * UNITAS_METRI;
    diametrum  = diametrum > latitudo * 0.85f ? latitudo * 0.85f
        : diametrum;
    s->pendet  = campana_statuam_struere(&s->statua, a->piscina,
        diametrum, latitudo);
    redde s->pendet;
}

vacuum
ambulator_campanae_lucra (
      constans AmbulatorCampanaMores* mores,
                                 f32  d_x,
                                 f32  d_z,
    constans AmbulatorCampanaAuditor* auditor,
                                 f32* gravis,
                                 f32* acuta,
                                 f32* positio)
{
    f32 lucrum     = 0.0f;
    f32 distantia  = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));

    sonus_loci_fontem_locare(d_x, d_z, auditor->ante_x, auditor->ante_z,
        PROPE, mores->procul > PROPE + 1.0f ? mores->procul
        : PROPE + 1.0f, &lucrum, positio);
    lucrum   *= mores->vox;
    *gravis  = lucrum;
    *acuta   = lucrum * campana_aeris_pars(ACUTA_MEDIA,
        distantia * mores->aer);
}

/* vox una fasciae; sedes plenae: rector vetustissimam sumit */
interior b32
_vocem_incipere (
    AmbulatorCampana* a,
                 i32  campana,
                 b32  acuta,
                 f32  vis,
                 f32  lucrum,
                 f32  positio)
{
    constans AmbulatorCampanaTabula* t =
        &a->tabulae[campana][acuta ? I : ZEPHYRUM];
     AmbulatorCampanaVox* v = &a->voces[a->vocum_ordo
         % AMBULATOR_CAMPANAE_VOCES];
           MixturaIussum iussum;
                     f32 missio;

    si (!a->ambiens || !a->ambiens->apertus || !t->exempla)
    {
        redde FALSUM;
    }
    mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_TABULAM,
        auditus_momentum() + (s64)auditus_mora());
    iussum.ansa = mixtura_rector_capere(a->ambiens->rector,
        GRADUS_VOCIS);
    si (mixtura_ansa_nulla(iussum.ansa))
    {
        redde FALSUM;
    }
    missio = a->ambiens->loci.aula.missio + AULA_PROCUL
        * (1.0f - lucrum);
    iussum.exempla    = t->exempla;
    iussum.longitudo  = t->longitudo;
    iussum.lucrum     = lucrum * vis * a->ambiens->forma.volumen;
    iussum.positio    = positio;
    iussum.missio     = missio > 1.0f ? 1.0f : missio;
    si (!auditus_iubere(&iussum))
    {
        mixtura_rector_dimittere(a->ambiens->rector, iussum.ansa);
        redde FALSUM;
    }
    v->ansa     = iussum.ansa;
    v->campana  = campana;
    v->acuta    = acuta;
    v->vis      = vis;
    a->vocum_ordo++;
    redde VERUM;
}

/* qui ambulat dum campana sonat mutationem audit */
interior vacuum
_lucra_curare (
                     AmbulatorCampana* a,
       constans AmbulatorCampanaMores* mores,
     constans AmbulatorCampanaAuditor* auditor)
{
    i32 k;

    si (!a->ambiens || !a->ambiens->apertus)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < AMBULATOR_CAMPANAE_VOCES; k++)
    {
               AmbulatorCampanaVox* v = &a->voces[k];
    constans AmbulatorCampanaSedes* s = &a->sedes[v->campana];
                     MixturaIussum  iussum;
                               f32  gravis;
                               f32  acuta;
                               f32  positio;

        si (   mixtura_ansa_nulla(v->ansa)
            || !mixtura_rector_vivit(a->ambiens->rector, v->ansa))
        {
            perge;
        }
        ambulator_campanae_lucra(mores, s->x - auditor->x,
            s->z - auditor->z, auditor, &gravis, &acuta, &positio);
        gravis = v->acuta ? acuta : gravis;
        mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_VOCEM_PONERE,
            auditus_momentum() + (s64)auditus_mora());
        iussum.ansa     = v->ansa;
        iussum.lucrum   = gravis * v->vis * a->ambiens->forma.volumen;
        iussum.positio  = positio;
        iussum.missio   = a->ambiens->loci.aula.missio + AULA_PROCUL
            * (1.0f - gravis);
        iussum.missio = iussum.missio > 1.0f ? 1.0f : iussum.missio;
        iussum.clivus = SONUS_FREQUENTIA / VIII;
        (vacuum)auditus_iubere(&iussum);
    }
}

interior vacuum
_pendulum_promovere (
    AmbulatorCampanaSedes* s,
                      f32  secundae)
{
    secundae       = secundae
        > GRADUS_MAXIMUS ? GRADUS_MAXIMUS : secundae;
    s->celeritas   -= (s->oscillatio * PENDULI_QUADRATUM
        + s->celeritas * PENDULI_FRENUM) * secundae;
    s->oscillatio  += s->celeritas * secundae;
}

i32
ambulator_campanam_gradui (
                     AmbulatorCampana* a,
       constans AmbulatorCampanaMores* mores,
     constans AmbulatorCampanaAuditor* auditor,
                                  f32  hora,
                                  f32  secundae_diei,
                                  f32  secundae)
{
    CampanaHoraeIctus ictus[CAMPANA_HORAE_ICTUS];
                  i32 n;
                  i32 k;

    si (!a->valet)
    {
        redde ZEPHYRUM;
    }
    n = campana_horae_gradui(&a->horae, &mores->horae, hora,
        secundae_diei, secundae, ictus);
    per (k = ZEPHYRUM; k < n; k++)
    {
        i32 index = ictus[k].campana == CAMPANA_PRECUM ? I : ZEPHYRUM;

        AmbulatorCampanaSedes* s = &a->sedes[index];
                          f32  gravis;
                          f32  acuta;
                          f32  positio;

        si (!s->pendet)
        {
            perge;
        }
        a->ictus++;
        /* malleus semper cum motu pulsat, ne campana sistatur */
        s->celeritas += s->celeritas < 0.0f ? -IMPULSUS : IMPULSUS;
        ambulator_campanae_lucra(mores, s->x - auditor->x,
            s->z - auditor->z, auditor, &gravis, &acuta, &positio);
        si (gravis < 0.004f)
        {
            perge;
        }
        si (_vocem_incipere(a, index, FALSUM, ictus[k].vis, gravis,
            positio))
        {
            a->auditi++;
        }
        si (acuta > 0.004f)
        {
            /* ictus levior etiam surdior */
            (vacuum)_vocem_incipere(a, index, VERUM, ictus[k].vis
                * ictus[k].vis, acuta, positio);
        }
    }
    a->vocum_mora -= secundae;
    si (a->vocum_mora <= 0.0f)
    {
        a->vocum_mora = MORA_LUCRORUM;
        _lucra_curare(a, mores, auditor);
    }
    per (k = ZEPHYRUM; k < AMBULATOR_CAMPANAE; k++)
    {
        _pendulum_promovere(&a->sedes[k], secundae);
    }
    redde n;
}

vacuum
ambulator_campanam_locare (
    constans AmbulatorCampana* a,
                StatuaLocatae* index)
{
    i32 k;

    per (k = ZEPHYRUM; k < AMBULATOR_CAMPANAE; k++)
    {
        constans AmbulatorCampanaSedes* s = &a->sedes[k];

        si (s->pendet)
        {
            campana_statuam_locare(&s->statua, s->x, s->y, s->z, s->d_x,
                s->d_z, s->oscillatio, index);
        }
    }
}
