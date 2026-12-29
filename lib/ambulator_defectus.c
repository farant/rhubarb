/* ambulator_defectus.c - vide include/ambulator_defectus.h */

#include "ambulator_defectus.h"
#include "fasti.h"
#include "filum.h"
#include <stdio.h>
#include <string.h>

/* linea debita (AmbulatorDefectusStatus.modus) */
#define MODUS_NULLUS   ZEPHYRUM
#define MODUS_INITIUM  I
#define MODUS_CRESCIT  II
#define MODUS_MANET    III
#define MODUS_FINIS    IV

#define LINEA_OCTETI   (AMBULATOR_DEFECTUS_ADDITUM + D)

constans character*
ambulator_defectus_titulus (
    AmbulatorDefectusGenus genus)
{
    hic_manens constans character* constans
        TITULI[AMBULATOR_DEFECTUS_GENERA] = {
        "persona", "statuae", "pictiones", "index", "arbores", "saxa",
        "arbores_tesserae", "saxa_tesserae", "longinqua", "opera",
        "vapores", "scaena", "machina" };

    redde genus < AMBULATOR_DEFECTUS_GENERA ? TITULI[genus] : "?";
}

b32
ambulator_defectus_initiare (
     AmbulatorDefectus* d,
    constans character* via)
{
    character prior[AMBULATOR_DEFECTUS_VIA + VIII];
          i32 k;

    memset(d, ZEPHYRUM, magnitudo(*d));
    per (k = ZEPHYRUM; k < AMBULATOR_DEFECTUS_GENERA; k++)
    {
        d->genera[k].initium_scriptum = -I;
    }
    si (   !via || via[ZEPHYRUM] == '\0'
        || strlen(via) >= AMBULATOR_DEFECTUS_VIA)
    {
        redde FALSUM;
    }
    strcpy(d->via, via);
    d->valet = VERUM;
    si (   filum_existit(via)
        && filum_mensura(via) > AMBULATOR_DEFECTUS_OCTETI)
    {
        sprintf(prior, "%s.prior", via);
        si (filum_existit(prior))
        {
            (vacuum)filum_delere(prior);
        }
        (vacuum)filum_movere(via, prior);
    }
    redde VERUM;
}

vacuum
ambulator_defectus_quadrum (
    AmbulatorDefectus* d,
                  s64  nunc)
{
    d->nunc = nunc;
}

/* linea una in plagulam; limes linearum hic servatur */
interior b32
_lineam_appendere (
     AmbulatorDefectus* d,
    constans character* textus)
{
    character linea[LINEA_OCTETI + LXIV];
     DiesHora dh;
          i32 k;

    si (!d->valet || d->linearum >= AMBULATOR_DEFECTUS_LINEAE)
    {
        redde FALSUM;
    }
    dh = fasti_nunc();
    sprintf(linea, "%04d-%02d-%02d %02d:%02d:%02d [%8ld] %.*s",
        (integer)dh.dies.annus, (integer)dh.dies.mensis,
        (integer)dh.dies.dies, (integer)dh.hora.hora,
        (integer)dh.hora.minutum, (integer)dh.hora.secundum,
        (longus)d->nunc, (integer)LINEA_OCTETI, textus);
    per (k = ZEPHYRUM; linea[k]; k++)
    {
        si (linea[k] == '\n' || linea[k] == '\r')
        {
            linea[k] = ' ';
        }
    }
    strcpy(linea + k, "\n");
    d->linearum++;
    si (!filum_appendere_literis(d->via, linea))
    {
        d->lineae_fractae++;
        redde FALSUM;
    }
    si (d->linearum == AMBULATOR_DEFECTUS_LINEAE)
    {
        (vacuum)filum_appendere_literis(d->via,
            "LIMES LINEARUM: cursus hic deinde tacet\n");
    }
    redde VERUM;
}

b32
ambulator_defectum_videre (
         AmbulatorDefectus* d,
    AmbulatorDefectusGenus  genus,
                       i32  petita,
                       i32  maximum,
                       i32  omissa)
{
    AmbulatorDefectusStatus* s = &d->genera[genus];

    s->modus = MODUS_NULLUS;
    si (!d->valet || (omissa == ZEPHYRUM && !s->activus))
    {
        redde FALSUM;
    }
    si (omissa == ZEPHYRUM)
    {
        si (d->nunc - s->ultimum < AMBULATOR_DEFECTUS_QUIES)
        {
            redde FALSUM;
        }
        s->activus  = FALSUM;
        s->omissa   = ZEPHYRUM;
        si (s->scriptus)
        {
            s->modus = MODUS_FINIS;
        }
        redde s->scriptus;
    }
    si (!s->activus)
    {
        s->activus         = VERUM;
        s->scriptus        = FALSUM;
        s->initium         = d->nunc;
        s->omissa_summa    = ZEPHYRUM;
        s->omissa_scripta  = ZEPHYRUM;
        si (   s->initium_scriptum < ZEPHYRUM
            || d->nunc - s->initium_scriptum
                >= AMBULATOR_DEFECTUS_SILENTIUM)
        {
            s->modus = MODUS_INITIUM;
        }
        alioquin
        {
            s->taciti++;
        }
    }
    s->ultimum  = d->nunc;
    s->petita   = petita;
    s->maximum  = maximum;
    s->omissa   = omissa;
    si (omissa > s->omissa_summa)
    {
        s->omissa_summa = omissa;
    }
    si (s->modus == MODUS_NULLUS)
    {
        si (!s->scriptus)
        {
            /* tacitus qui diu manet tandem scribitur */
            si (d->nunc - s->initium_scriptum
                >= AMBULATOR_DEFECTUS_SILENTIUM)
            {
                s->modus = MODUS_INITIUM;
            }
        }
        alioquin si (   omissa / II        >= s->omissa_scripta
                     && d->nunc - s->linea >= AMBULATOR_DEFECTUS_QUIES)
        {
            s->modus = MODUS_CRESCIT;
        }
        alioquin si (d->nunc - s->linea >= AMBULATOR_DEFECTUS_MORA)
        {
            s->modus = MODUS_MANET;
        }
    }
    redde s->modus != MODUS_NULLUS;
}

b32
ambulator_defectus_summam_videre (
         AmbulatorDefectus* d,
    AmbulatorDefectusGenus  genus,
                       i32  maximum,
                       i32  summa)
{
    AmbulatorDefectusStatus* s         = &d->genera[genus];
                        i32  accessio  = summa > s->summa_prior
                            ? summa - s->summa_prior : ZEPHYRUM;

    s->summa_prior = summa;
    redde ambulator_defectum_videre(d, genus, maximum + accessio,
        maximum, accessio);
}

b32
ambulator_defectum_scribere (
         AmbulatorDefectus* d,
    AmbulatorDefectusGenus  genus,
        constans character* additum)
{
    hic_manens constans character* constans VERBA[V] = {
        "", "INITIUM", "CRESCIT", "MANET", "FINIS" };
    AmbulatorDefectusStatus* s = &d->genera[genus];
                  character  textus[LINEA_OCTETI];
                        s32  usus;

    si (s->modus == MODUS_NULLUS)
    {
        redde FALSUM;
    }
    usus = sprintf(textus, "%s %s: ", VERBA[s->modus],
        ambulator_defectus_titulus(genus));
    si (s->modus == MODUS_FINIS)
    {
        usus += sprintf(textus + usus, "omissae maxime %u, per %ld ms",
            (insignatus integer)s->omissa_summa,
            (longus)(s->ultimum - s->initium));
    }
    alioquin
    {
        usus += sprintf(textus + usus, "petitae %u, limes %u, omissae"
            " %u", (insignatus integer)s->petita,
            (insignatus integer)s->maximum,
            (insignatus integer)s->omissa);
        s->omissa_scripta = s->omissa;
    }
    si (s->taciti > ZEPHYRUM)
    {
        usus += sprintf(textus + usus, " (eventus taciti %u)",
            (insignatus integer)s->taciti);
        s->taciti = ZEPHYRUM;
    }
    si (additum && additum[ZEPHYRUM] != '\0')
    {
        sprintf(textus + usus, " | %.*s",
            (integer)AMBULATOR_DEFECTUS_ADDITUM, additum);
    }
    si (s->modus == MODUS_INITIUM)
    {
        s->scriptus          = VERUM;
        s->initium_scriptum  = d->nunc;
    }
    s->linea = d->nunc;
    s->modus = MODUS_NULLUS;
    redde _lineam_appendere(d, textus);
}

b32
ambulator_defectus_notare (
     AmbulatorDefectus* d,
    constans character* verbum,
    constans character* additum)
{
    character textus[LINEA_OCTETI];

    sprintf(textus, "%.64s: %.*s", verbum,
        (integer)AMBULATOR_DEFECTUS_ADDITUM, additum ? additum : "");
    redde _lineam_appendere(d, textus);
}
