/* ambulator_signatura.c - vide ambulator_signatura.h
 *
 * Structurae integrae hic friatae (MundusCorpus, PugnaAthleta,
 * PugnaCreatura, GrexAnimal, Avis, Corvus) membra quaternorum octetorum
 * sola habent: nec octeti vacantes nec indices. Quae indices habent
 * per membra adduntur. */
#include "ambulator_signatura.h"

#define PARS_LUSOR         ZEPHYRUM
#define PARS_HORA          I
#define PARS_CREATURAE     II
#define PARS_POSSESSIONES  III
#define PARTIUM            IV

hic_manens constans character* constans PARTES[PARTIUM] = {
    "lusor", "hora", "creaturae", "possessiones" };

vacuum
ambulator_signaturam_incipere (
    Signatura* s)
{
    signatura_incipere(s, PARTES, PARTIUM);
}

interior vacuum
_lusorem_addere (
                Signatura* s,
     constans MundusLusor* l)
{
    f32 oculus[VI];

    signatura_addere(s, PARS_LUSOR, &l->corpus, magnitudo(l->corpus));
    oculus[ZEPHYRUM]  = l->oculi_gyrus;
    oculus[I]         = l->oculi_inclinatio;
    oculus[II]        = l->oculi_distantia;
    oculus[III]       = l->oculi_locus.x;
    oculus[IV]        = l->oculi_locus.y;
    oculus[V]         = l->oculi_locus.z;
    signatura_addere(s, PARS_LUSOR, oculus, magnitudo(oculus));
}

interior vacuum
_pugnam_addere (
          Signatura* s,
     constans Pugna* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < p->athletarum && k < PUGNA_ATHLETAE; k++)
    {
        signatura_addere(s, PARS_LUSOR, &p->athletae[k],
            magnitudo(PugnaAthleta));
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (p->creaturae[k].adest)
        {
            signatura_addere(s, PARS_CREATURAE, &k, magnitudo(k));
            signatura_addere(s, PARS_CREATURAE, &p->creaturae[k],
                magnitudo(PugnaCreatura));
        }
    }
}

interior vacuum
_vicanos_addere (
               Signatura* s,
     constans IncolaVita* v)
{
    s32 k;

    per (k = ZEPHYRUM; k < v->incolarum; k++)
    {
        constans VitaIncola* q = &v->incolae[k];
                        f32  locus[V];
                        s32  actus[IV];

        locus[ZEPHYRUM]  = q->x;
        locus[I]         = q->y;
        locus[II]        = q->z;
        locus[III]       = q->angulus;
        locus[IV]        = q->tempus;
        actus[ZEPHYRUM]  = q->status;
        actus[I]         = q->cyclus;
        actus[II]        = q->mandatum;
        actus[III]       = q->gradus;
        signatura_addere(s, PARS_CREATURAE, locus, magnitudo(locus));
        signatura_addere(s, PARS_CREATURAE, actus, magnitudo(actus));
    }
}

interior vacuum
_alites_addere (
                   Signatura* s,
               constans Aves* aves,
     constans AmbulatorCorvi* corvi)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; aves && k < AVIUM_MAXIMAE; k++)
    {
        si (aves->aves[k].vivit)
        {
            signatura_addere(s, PARS_CREATURAE, &aves->aves[k],
                magnitudo(Avis));
        }
    }
    per (k = ZEPHYRUM; corvi && k < AMBULATOR_CORVI_GREGES; k++)
    {
        constans AmbulatorGrexCorvorum* g = &corvi->greges[k];

        per (j = ZEPHYRUM; g->vivit && j < g->corvi.numerus
            && j < CORVI_MAXIMI; j++)
        {
            signatura_addere(s, PARS_CREATURAE, &g->corvi.aves[j],
                magnitudo(Corvus));
        }
    }
}

vacuum
ambulator_signaturam_addere (
                              Signatura* s,
     constans AmbulatorSignaturaeFontes* fontes)
{
    signatura_quadrum_incipere(s);
    si (fontes->lusor)
    {
        _lusorem_addere(s, fontes->lusor);
    }
    signatura_addere(s, PARS_HORA, &fontes->hora,
        magnitudo(fontes->hora));
    signatura_addere(s, PARS_HORA, &fontes->tempus_anni,
        magnitudo(fontes->tempus_anni));
    signatura_addere(s, PARS_HORA, &fontes->dies,
        magnitudo(fontes->dies));
    si (fontes->pugna)
    {
        _pugnam_addere(s, fontes->pugna);
    }
    si (fontes->oves)
    {
                        i32  numerus;
        constans GrexAnimal* oves = grex_animalia(fontes->oves,
            &numerus);

        signatura_addere(s, PARS_CREATURAE, oves, numerus
            * (i32)magnitudo(GrexAnimal));
    }
    si (fontes->vicani)
    {
        _vicanos_addere(s, fontes->vicani);
    }
    _alites_addere(s, fontes->aves, fontes->corvi);
    signatura_addere(s, PARS_POSSESSIONES, fontes->possessiones,
        magnitudo(Possessiones));
    signatura_quadrum_claudere(s);
}
