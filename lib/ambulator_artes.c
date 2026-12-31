/* ambulator_artes.c - vide ambulator_artes.h */

#include "ambulator_artes.h"
#include "delineare_mandata.h"
#include "harena_fenestra.h"
#include "harena_scriptura.h"
#include <string.h>

#define GRADUS_PER_SECUNDAM  LX
#define GRADUS_PER_QUADRUM   V

b32
ambulator_artes_creare (
    AmbulatorArtes* a,
           Piscina* piscina)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    a->piscina    = piscina;
    a->scriptura  = tabula_pixelorum_creare_nuda(piscina,
        HARENA_SCRIPTURAE_LATITUDO, HARENA_SCRIPTURAE_ALTITUDO);
    redde a->scriptura != NIHIL
        && harena_ligamina_initiare(&a->ligamina);
}

vacuum
ambulator_artes_aperire (
               AmbulatorArtes* a,
             constans Eventus* eventus,
    constans ModeramenNotitia* notitia)
{
    ligamina_liberare(&a->ligamina);
    si (eventus)
    {
        (vacuum)ligamina_eventum_accipere(&a->ligamina, eventus);
    }
    si (notitia)
    {
        ligamina_notitiam_accipere(&a->ligamina, notitia);
    }
    gradus_aequi_initiare(&a->aequi, GRADUS_PER_SECUNDAM,
        GRADUS_PER_QUADRUM);
    a->mutatae              = FALSUM;
    a->experientia.nuntius  = 0.0f;
    /* quae iam tenentur ictus non sunt */
    harena_arborem_aperire(&a->arbor, &a->ligamina, ZEPHYRUM);
}

vacuum
ambulator_artes_clavis (
      AmbulatorArtes* a,
    constans Eventus* eventus)
{
    (vacuum)ligamina_eventum_accipere(&a->ligamina, eventus);
}

vacuum
ambulator_artes_notitia (
               AmbulatorArtes* a,
    constans ModeramenNotitia* notitia)
{
    ligamina_notitiam_accipere(&a->ligamina, notitia);
}

b32
ambulator_artes_agere (
    AmbulatorArtes* a,
             Artes* artes,
               s64  ms)
{
    i32 gradus;

    si (!a->arbor.patet)
    {
        redde FALSUM;
    }
    per (gradus = gradus_aequi_quot(&a->aequi, ms);
         gradus > ZEPHYRUM && a->arbor.patet; gradus--)
    {
        a->mutatae = harena_arborem_curare(&a->arbor, &a->ligamina,
            artes) || a->mutatae;
    }
    redde a->mutatae && !a->arbor.patet;
}

b32
ambulator_artes_victos_curare (
               AmbulatorArtes* a,
                        Artes* artes,
    constans ExperientiaMores* mores,
                          f32  dt)
{
    redde experientia_curare(&a->experientia, artes, mores, a->victi,
        dt);
}

vacuum
ambulator_artes_pingere (
    AmbulatorArtes* a,
    constans Artes* artes,
           Pictrix* pictrix)
{
    HarenaScriptura s;
     PiscinaNotatio nota;

    si (   !a->scriptura || (!a->arbor.patet
        && a->experientia.restat <= 0.0f))
    {
        redde;
    }
    nota = piscina_notare(a->piscina);
    memset(&s, ZEPHYRUM, magnitudo(s));
    s.tabula   = a->scriptura;
    s.piscina  = a->piscina;
    tabula_pixelorum_vacare(a->scriptura, ZEPHYRUM);
    si (a->arbor.patet)
    {
        harena_arborem_pingere(&a->arbor, artes, &s);
    }
    alioquin
    {
        harena_arbor_experientiam_pingere(&a->experientia, artes,
            "Press the right stick, or U, to use it",
            HARENA_EXPERIENTIA_SUMMA, &s);
    }
    (vacuum)pictrix_tabulam_pingere(pictrix, a->scriptura, VERUM);
    piscina_reficere(a->piscina, nota);
}
