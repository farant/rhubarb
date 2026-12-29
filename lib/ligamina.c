/* ligamina.c - vide ligamina.h */

#include "ligamina.h"
#include <string.h>

b32
ligamina_initiare (
            Ligamina* l,
    constans Ligamen* tabula,
                 i32  numerus,
                 i32  actionum)
{
    i32 k;

    memset(l, ZEPHYRUM, magnitudo(*l));
    si (numerus > LIGAMINA_MAXIMA || actionum > ACTIONES_MAXIMAE)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (tabula[k].actio >= actionum)
        {
            redde FALSUM;
        }
    }
    l->tabula    = tabula;
    l->numerus   = numerus;
    l->actionum  = actionum;
    redde VERUM;
}

interior vacuum
_tenere (
    Ligamina* l,
         i32  ligamen,
         b32  tenta)
{
    si (tenta && !l->tentae[ligamen])
    {
        l->ictus[l->tabula[ligamen].actio] = VERUM;
    }
    l->tentae[ligamen] = tenta;
}

b32
ligamina_eventum_accipere (
            Ligamina* l,
    constans Eventus* eventus)
{
    b32 tactum = FALSUM;
    b32 pressa = eventus->genus == EVENTUS_CLAVIS_DEPRESSUS;
    i32 k;

    si (eventus->genus == EVENTUS_DEFOCUS)
    {
        ligamina_liberare(l);
        redde FALSUM;
    }
    si (!pressa && eventus->genus != EVENTUS_CLAVIS_LIBERATUS)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < l->numerus; k++)
    {
        constans Ligamen* g = &l->tabula[k];

        si (   (g->genus == LIGAMEN_CLAVIS
                && g->codex == (i32)eventus->datum.clavis.clavis)
            || (g->genus == LIGAMEN_RUNA
                && g->codex == (i32)eventus->datum.clavis.runa))
        {
            si (   pressa
                && eventus->datum.clavis.actio == EVENTUS_ACTIO_ITERATA)
            {
                /* tenta iam ante: ex.gr. alibi pressa */
                l->tentae[k] = VERUM;
            }
            alioquin
            {
                _tenere(l, k, pressa);
            }
            tactum = VERUM;
        }
    }
    redde tactum;
}

vacuum
ligamina_notitiam_accipere (
                     Ligamina* l,
    constans ModeramenNotitia* notitia)
{
    ModeramenIntentum baculus;
                  i32 k;

    (vacuum)moderamen_lusor_accipere(&l->lusor, notitia);
    baculus = moderamen_lusor_intentum(&l->lusor);
    per (k = ZEPHYRUM; k < l->numerus; k++)
    {
        f32 limes = (f32)l->tabula[k].codex / 100.0f;

        commutatio (l->tabula[k].genus)
        {
            casus LIGAMEN_BULLA:
                _tenere(l, k, moderamen_lusor_tenet(&l->lusor,
                    l->tabula[k].codex));
                frange;
            casus LIGAMEN_BACULUS_SURSUM:
                _tenere(l, k, baculus.sursum > limes);
                frange;
            casus LIGAMEN_BACULUS_DEORSUM:
                _tenere(l, k, baculus.sursum < -limes);
                frange;
            casus LIGAMEN_BACULUS_DEXTRORSUM:
                _tenere(l, k, baculus.dextrorsum > limes);
                frange;
            casus LIGAMEN_BACULUS_SINISTRORSUM:
                _tenere(l, k, baculus.dextrorsum < -limes);
                frange;
            casus LIGAMEN_CLAVIS:
            casus LIGAMEN_RUNA:
            ordinarius:
                frange;
        }
    }
}

vacuum
ligamina_liberare (
    Ligamina* l)
{
    memset(l->tentae, ZEPHYRUM, magnitudo(l->tentae));
    memset(l->ictus, ZEPHYRUM, magnitudo(l->ictus));
}

vacuum
ligamina_bullam_tacere (
    Ligamina* l,
         i32  actio)
{
    i32 k;

    per (k = ZEPHYRUM; k < l->numerus; k++)
    {
        l->tentae[k] = l->tentae[k] || (l->tabula[k].actio == actio
            && l->tabula[k].genus == LIGAMEN_BULLA);
    }
}

b32
ligamina_tenta (
    constans Ligamina* l,
                  i32  actio)
{
    i32 k;

    per (k = ZEPHYRUM; k < l->numerus; k++)
    {
        si (l->tentae[k] && l->tabula[k].actio == actio)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

b32
ligamina_ictum (
    Ligamina* l,
         i32  actio)
{
    b32 fuit;

    si (actio >= l->actionum)
    {
        redde FALSUM;
    }
    fuit             = l->ictus[actio];
    l->ictus[actio]  = FALSUM;
    redde fuit;
}

f32
ligamina_axis (
    constans Ligamina* l,
                  i32  minus,
                  i32  plus,
                  f32  baculus)
{
    b32 p = ligamina_tenta(l, plus);
    b32 m = ligamina_tenta(l, minus);

    si (p != m)
    {
        redde p ? 1.0f : -1.0f;
    }
    redde p ? 0.0f : baculus;
}

ModeramenIntentum
ligamina_baculus (
    constans Ligamina* l)
{
    redde moderamen_lusor_intentum(&l->lusor);
}
