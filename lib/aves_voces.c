/* aves_voces.c - vide aves_voces.h */

#include "aves_voces.h"
#include "internamentum.h"
#include "sonus_phrasis.h"
#include "voces_avium_infixum.h"
#include <string.h>

interior constans character* constans TITULI[VOCUM_AVIUM] = {
    "turdi_cantus", "turdi_metus", "garruli_clamor", "garruli_campana",
    "cardinalis_cantus", "carduelis_volatus", "pari_cantus",
    "pari_vocatio", "lari_clamor", "pici_tympanum", "pici_vocatio",
        "gaviae_ululatus", "gaviae_tremor",
    "gaviae_iubilus", "gaviae_echo", "anatis_tetrinnitus",
    "anatis_murmur", "ardeae_clamor", "alcedinis_crepitus"
};

b32
aves_voces_aperire (
    AviumVoces* v,
       Piscina* piscina)
{
    InternamentumChorda* intern = internamentum_creare(piscina);
                    i32  k;

    memset(v, ZEPHYRUM, magnitudo(*v));
    si (!intern)
    {
        redde FALSUM;
    }
    v->liber = sonus_phrasis_librum_legere(
        voces_avium_infixum_textus(piscina), piscina, intern, NIHIL);
    per (k = ZEPHYRUM; v->liber && k < (i32)VOCUM_AVIUM; k++)
    {
        si (!sonus_phrasis_libri_invenire(v->liber, TITULI[k],
            &v->indices[k]))
        {
            v->liber = NIHIL;
        }
    }
    redde v->liber != NIHIL;
}

f32
aves_vocis_amplitudo (
    constans AviumVoces* v,
           AvisVoxGenus  genus)
{
    redde v->liber
        ? sonus_phrasis_libri_amplitudo(v->liber, v->indices[genus])
        : 0.0f;
}

i32
aves_vocis_longitudo (
    constans AviumVoces* v,
           AvisVoxGenus  genus,
                    i32  varietas)
{
    SonusPhrasis p;

    redde v->liber && sonus_phrasis_libri_phrasis(v->liber,
            v->indices[genus], varietas, &p)
        ? sonus_phrasis_longitudo(&p) : ZEPHYRUM;
}

i32
aves_vocem_reddere (
    constans AviumVoces* v,
           AvisVoxGenus  genus,
                    i32  varietas,
                    f32* exempla,
                    i32  capacitas)
{
    SonusPhrasis p;

    redde v->liber && sonus_phrasis_libri_phrasis(v->liber,
            v->indices[genus], varietas, &p)
        ? sonus_phrasim_reddere(&p, exempla, capacitas) : ZEPHYRUM;
}
