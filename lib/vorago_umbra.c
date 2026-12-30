/* vorago_umbra.c - vide vorago_umbra.h */

#include "vorago_umbra.h"
#include "vorago_acta.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* metra, in pictura */
#define CIRCULI_SPATIUM   0.05f
#define CIRCULUS_MINIMUS  0.12f

/* linea prima: actis ludi commentum est, ergo textus per -acta quoque
 * agi potest */
#define CAPUT          "# umbra 1 %64s %u %x"
#define CAPITIS_MENSURA  CXXVIII
#define SIGILLI_MENSURA  LXV

nomen structura {
    character campus[SIGILLI_MENSURA];
          i32 gradus_ludi;
          i32 finis;
} Caput;

chorda
vorago_umbra_scribere (
       constans ActaLudi* acta,
    constans VoragoLudus* ludus,
                  chorda  campi_sigillum,
                 Piscina* piscina)
{
       chorda cursus;
       chorda totum;
    character caput[CAPITIS_MENSURA];
    character campus[SIGILLI_MENSURA];
          i32 longitudo;

    totum.datum    = NIHIL;
    totum.mensura  = ZEPHYRUM;
    si (   !ludus->vicit || acta->gradus != ludus->gradus
        || acta->gradus > VORAGO_UMBRAE_GRADUS_MAXIMI
        || campi_sigillum.mensura == ZEPHYRUM
        || campi_sigillum.mensura >= SIGILLI_MENSURA)
    {
        redde totum;
    }
    memcpy(campus, campi_sigillum.datum, campi_sigillum.mensura);
    campus[campi_sigillum.mensura] = '\0';
    sprintf(caput, "# umbra 1 %s %u %08x\n", campus, ludus->gradus_ludi,
        vorago_ludus_sigillum(ludus));
    cursus     = acta_ludi_scribere(acta, piscina);
    longitudo  = (i32)strlen(caput);
    si (   cursus.mensura == ZEPHYRUM
        || cursus.mensura + longitudo > VORAGO_UMBRAE_OCTETI_MAXIMI)
    {
        redde totum;
    }
    totum.datum = (i8*)piscina_allocare(piscina, longitudo
        + cursus.mensura);
    si (totum.datum)
    {
        memcpy(totum.datum, caput, longitudo);
        memcpy(totum.datum + longitudo, cursus.datum, cursus.mensura);
        totum.mensura = longitudo + cursus.mensura;
    }
    redde totum;
}

interior b32
_caput_legere (
    chorda  textus,
     Caput* caput)
{
             character linea[CAPITIS_MENSURA];
    insignatus integer gradus;
    insignatus integer finis;
                   i32 k;

    per (k = ZEPHYRUM; k < textus.mensura
        && k < CAPITIS_MENSURA - I && textus.datum[k] != '\n'; k++)
    {
        linea[k] = (character)textus.datum[k];
    }
    linea[k] = '\0';
    si (sscanf(linea, CAPUT, caput->campus, &gradus, &finis) != III)
    {
        redde FALSUM;
    }
    caput->gradus_ludi  = (i32)gradus;
    caput->finis        = (i32)finis;
    redde gradus > ZEPHYRUM && gradus <= VORAGO_UMBRAE_GRADUS_MAXIMI;
}

i32
vorago_umbra_gradus (
    chorda textus)
{
    Caput caput;

    redde _caput_legere(textus, &caput) ? caput.gradus_ludi : ZEPHYRUM;
}

interior vacuum
_notare (
    VoragoUmbra* u)
{
    VoragoUmbraLocus* v = &u->via[u->ludus->gradus_ludi];

    v->x       = u->ludus->fauces.x;
    v->z       = u->ludus->fauces.z;
    v->radius  = u->ludus->fauces.radius;
}

VoragoUmbraStatus
vorago_umbra_creare (
              VoragoUmbra* u,
    constans VoragoCampus* campus,
                   chorda  textus,
                   chorda  campi_sigillum,
                  Piscina* piscina)
{
    Caput caput;
      i32 linea;

    memset(u, ZEPHYRUM, magnitudo(*u));
    si (textus.mensura == ZEPHYRUM)
    {
        redde u->status;
    }
    u->status = VORAGO_UMBRA_ALIENA;
    si (   !_caput_legere(textus, &caput)
        || !chorda_aequalis_literis(campi_sigillum, caput.campus)
        || !vorago_acta_creare(&u->acta, piscina)
        || !acta_ludi_legere(&u->acta, textus, &linea)
        || u->acta.gradus < caput.gradus_ludi
        || u->acta.gradus > VORAGO_UMBRAE_GRADUS_MAXIMI)
    {
        redde u->status;
    }
    u->gradus_ludi  = caput.gradus_ludi;
    u->finis        = caput.finis;
    u->ludus = (VoragoLudus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*u->ludus), VIII);
    u->via = (VoragoUmbraLocus*)piscina_allocare_ordinatum(piscina,
        (u->gradus_ludi + I) * magnitudo(*u->via), VIII);
    si (   !u->ludus || !u->via || !vorago_ludus_creare(u->ludus,
        campus, NIHIL, piscina))
    {
        u->status = VORAGO_UMBRA_NULLA;
        redde u->status;
    }
    _notare(u);
    u->status = VORAGO_UMBRA_PARATUR;
    redde u->status;
}

VoragoUmbraStatus
vorago_umbra_parare (
    VoragoUmbra* u,
            i32  gradus)
{
    VoragoVoluntas v;

    per (; gradus > ZEPHYRUM && u->status == VORAGO_UMBRA_PARATUR;
        gradus--)
    {
        si (   u->ludus->gradus_ludi >= u->gradus_ludi
            || !vorago_acta_proxima(&u->acta, &v))
        {
            u->status = VORAGO_UMBRA_ALIENA;
            frange;
        }
        (vacuum)vorago_ludus_gradi(u->ludus, &v, NIHIL);
        _notare(u);
        si (u->ludus->vicit)
        {
            u->status = u->ludus->gradus_ludi == u->gradus_ludi
                && u->ludus->gradus == u->acta.gradus
                && vorago_ludus_sigillum(u->ludus) == u->finis
                ? VORAGO_UMBRA_PARATA : VORAGO_UMBRA_ALIENA;
        }
    }
    redde u->status;
}

b32
vorago_umbra_locus (
    constans VoragoUmbra* u,
                     i32  gradus_ludi,
                     f32  pars,
        VoragoUmbraLocus* locus)
{
    constans VoragoUmbraLocus* a;
    constans VoragoUmbraLocus* b;

    si (   u->status != VORAGO_UMBRA_PARATA || gradus_ludi == ZEPHYRUM
        || gradus_ludi > u->gradus_ludi)
    {
        redde FALSUM;
    }
    a              = &u->via[gradus_ludi - I];
    b              = &u->via[gradus_ludi];
    locus->x       = a->x + (b->x - a->x) * pars;
    locus->z       = a->z + (b->z - a->z) * pars;
    locus->radius  = a->radius + (b->radius - a->radius) * pars;
    redde VERUM;
}

b32
vorago_umbra_cedere (
    VoragoUmbraLocus* locus,
                 f32  x,
                 f32  z,
                 f32  radius)
{
    f32 ad_x = locus->x - x;
    f32 ad_z = locus->z - z;
    f32 spatium  = (f32)sqrt((f64)(ad_x * ad_x + ad_z * ad_z)) - radius
        - CIRCULI_SPATIUM;

    locus->radius = spatium < locus->radius ? spatium : locus->radius;
    redde locus->radius > CIRCULUS_MINIMUS;
}
