/* saltator_campus.c - vide saltator_campus.h */

#include "saltator_campus.h"
#include "internamentum.h"
#include "stml.h"
#include "xar.h"
#include <stdio.h>
#include <string.h>

hic_manens constans character* constans GENERA[] = {
    "solidum", "pervium", "nummus", "meta", "periculum", "statio",
    "initium", NIHIL
};
hic_manens constans character* constans COLORES[] = {
    "herba", "saxum", "lignum", "aurum", "ruber", "caeruleus", NIHIL
};
hic_manens constans character* constans LICITA_CAMPI[] = {
    "titulus", "sinister", "dexter", "imum", NIHIL
};
hic_manens constans character* constans LICITA_REI[] = {
    "id", "genus", "x", "y", "latitudo", "altitudo", "profunditas",
    "color", "iter_x", "iter_y", "periodus", "phasis", NIHIL
};
/* mensurae et color ubi plagula tacet */
hic_manens constans structura {
              f32 latitudo;
              f32 altitudo;
              f32 profunditas;
    SaltatorColor color;
} ORDINARIA[SALTATOR_GENERA] = {
    { 4.0f, 1.0f, 4.0f, SALTATOR_HERBA },
    { 4.0f, 0.3f, 3.0f, SALTATOR_LIGNUM },
    { 0.7f, 0.7f, 0.7f, SALTATOR_AURUM },
    { 1.0f, 4.0f, 1.0f, SALTATOR_CAERULEUS },
    { 1.0f, 0.8f, 2.0f, SALTATOR_RUBER },
    { 0.4f, 2.0f, 0.4f, SALTATOR_CAERULEUS },
    { 1.0f, 1.0f, 1.0f, SALTATOR_HERBA }
};

interior b32
_recusare (
           SaltatorCampus* campus,
       constans StmlNodus* nodus,
       constans character* quid,
       constans character* res)
{
    sprintf(campus->causa, "line %d: %.90s%s%.60s%s",
        nodus ? (integer)nodus->linea : ZEPHYRUM, quid,
        res ? " '" : "", res ? res : "", res ? "'" : "");
    redde FALSUM;
}

interior b32
_attributa_licita (
                     SaltatorCampus* campus,
                 constans StmlNodus* nodus,
    constans character* constans* licita)
{
    i32 numerus = nodus->attributa ? xar_numerus(nodus->attributa)
        : ZEPHYRUM;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans StmlAttributum* a = (constans StmlAttributum*)
            xar_obtinere(nodus->attributa, k);
                      character titulus[XL];

        si (!a || !a->titulus)
        {
            perge;
        }
        per (j = ZEPHYRUM; licita[j]; j++)
        {
            si (chorda_aequalis_literis(*a->titulus, licita[j]))
            {
                frange;
            }
        }
        si (!licita[j])
        {
            sprintf(titulus, "%.*s", a->titulus->mensura > XXXII
                ? XXXII : (integer)a->titulus->mensura,
                (constans character*)a->titulus->datum);
            redde _recusare(campus, nodus, "unknown attribute",
                titulus);
        }
    }
    redde VERUM;
}

/* absens: *exitus manet */
interior b32
_numerus (
        SaltatorCampus* campus,
    constans StmlNodus* nodus,
    constans character* titulus,
                   f32  minimum,
                   f32  maximum,
                   f32* exitus)
{
    constans chorda* valor   = stml_attributum_capere(nodus, titulus);
                f64  lectus  = 0.0;

    si (!valor)
    {
        redde VERUM;
    }
    si (   !chorda_ut_f64(*valor, &lectus) || !((f32)lectus >= minimum)
        || !((f32)lectus <= maximum))
    {
        redde _recusare(campus, nodus,
            "not a number in range, attribute", titulus);
    }
    *exitus = (f32)lectus;
    redde VERUM;
}

/* FALSUM si absens, vacuum aut longius quam alveus */
interior b32
_textus (
    constans StmlNodus* nodus,
    constans character* titulus,
             character* alveus,
                   i32  capacitas)
{
    constans chorda* valor = stml_attributum_capere(nodus, titulus);

    alveus[ZEPHYRUM] = '\0';
    si (   !valor || valor->mensura == ZEPHYRUM
        || valor->mensura >= capacitas)
    {
        redde FALSUM;
    }
    memcpy(alveus, valor->datum, (memoriae_index)valor->mensura);
    alveus[valor->mensura] = '\0';
    redde VERUM;
}

interior i32
_index_tituli (
    constans character* constans* tituli,
              constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; tituli[k]; k++)
    {
        si (strcmp(tituli[k], titulus) == ZEPHYRUM)
        {
            frange;
        }
    }
    redde k;
}

interior b32
_id_validum (
    constans character* id)
{
    i32 k;

    per (k = ZEPHYRUM; id[k]; k++)
    {
        si (!((id[k] >= 'a' && id[k] <= 'z') || id[k] == '_'
            || (k > ZEPHYRUM && id[k] >= '0' && id[k] <= '9')))
        {
            redde FALSUM;
        }
    }
    redde k > ZEPHYRUM;
}

interior b32
_iter_legere (
        SaltatorCampus* campus,
    constans StmlNodus* nodus,
           SaltatorRes* res)
{
    b32 movetur;

    si (   !_numerus(campus, nodus, "iter_x", -200.0f, 200.0f,
            &res->iter_x)
        || !_numerus(campus, nodus, "iter_y", -200.0f, 200.0f,
            &res->iter_y)
        || !_numerus(campus, nodus, "periodus", 0.5f, 120.0f,
            &res->periodus)
        || !_numerus(campus, nodus, "phasis", 0.0f, 1.0f,
            &res->phasis))
    {
        redde FALSUM;
    }
    movetur = res->iter_x != 0.0f || res->iter_y != 0.0f;
    si (movetur != (res->periodus > 0.0f))
    {
        redde _recusare(campus, nodus, "a moving piece needs"
            " periodus and iter_x or iter_y", res->id);
    }
    si (   movetur && res->genus != SALTATOR_SOLIDUM
        && res->genus != SALTATOR_PERVIUM)
    {
        redde _recusare(campus, nodus,
            "only solidum and pervium can move", res->id);
    }
    redde VERUM;
}

interior b32
_rem_legere (
        SaltatorCampus* campus,
    constans StmlNodus* nodus)
{
    SaltatorRes* res;
      character  textus[XXXII];

    si (campus->numerus >= SALTATOR_RES_MAXIMAE)
    {
        redde _recusare(campus, nodus, "one piece too many", NIHIL);
    }
    si (!_attributa_licita(campus, nodus, LICITA_REI))
    {
        redde FALSUM;
    }
    res = &campus->res[campus->numerus];
    memset(res, ZEPHYRUM, magnitudo(*res));
    si (   !_textus(nodus, "id", res->id, SALTATOR_ID_MAXIMUM)
        || !_id_validum(res->id))
    {
        redde _recusare(campus, nodus, "needs an id: a-z, 0-9 and _,"
            " starting with a letter, at most 31", res->id);
    }
    si (saltator_campus_quaerere(campus, res->id) < campus->numerus)
    {
        redde _recusare(campus, nodus, "id used twice", res->id);
    }
    (vacuum)_textus(nodus, "genus", textus, XXXII);
    res->genus = (SaltatorGenus)_index_tituli(GENERA, textus);
    si (res->genus >= SALTATOR_GENERA)
    {
        redde _recusare(campus, nodus, "unknown or missing genus",
            textus);
    }
    res->latitudo     = ORDINARIA[res->genus].latitudo;
    res->altitudo     = ORDINARIA[res->genus].altitudo;
    res->profunditas  = ORDINARIA[res->genus].profunditas;
    res->color        = ORDINARIA[res->genus].color;
    si (stml_attributum_habet(nodus, "color"))
    {
        (vacuum)_textus(nodus, "color", textus, XXXII);
        res->color = (SaltatorColor)_index_tituli(COLORES, textus);
        si (res->color >= SALTATOR_COLORES)
        {
            redde _recusare(campus, nodus, "unknown color", textus);
        }
    }
    si (   !stml_attributum_habet(nodus, "x")
        || !stml_attributum_habet(nodus, "y"))
    {
        redde _recusare(campus, nodus, "needs x and y", res->id);
    }
    si (   !_numerus(campus, nodus, "x", -SALTATOR_LOCUS_MAXIMUS,
            SALTATOR_LOCUS_MAXIMUS, &res->x)
        || !_numerus(campus, nodus, "y", -SALTATOR_LOCUS_MAXIMUS,
            SALTATOR_LOCUS_MAXIMUS, &res->y)
        || !_numerus(campus, nodus, "latitudo", 0.1f, 1000.0f,
            &res->latitudo)
        || !_numerus(campus, nodus, "altitudo", 0.1f, 200.0f,
            &res->altitudo)
        || !_numerus(campus, nodus, "profunditas", 0.1f, 40.0f,
            &res->profunditas)
        || !_iter_legere(campus, nodus, res))
    {
        redde FALSUM;
    }
    si (res->genus == SALTATOR_INITIUM)
    {
        si (campus->initium != SALTATOR_RES_MAXIMAE)
        {
            redde _recusare(campus, nodus, "a second initium", res->id);
        }
        campus->initium = campus->numerus;
    }
    campus->numerus++;
    redde VERUM;
}

b32
saltator_campus_legere (
            chorda  textus,
           Piscina* piscina,
    SaltatorCampus* campus)
{
    StmlResultus  resultus;
       StmlNodus* radix;
       StmlNodus* n;
             b32  metam = FALSUM;

    memset(campus, ZEPHYRUM, magnitudo(*campus));
    campus->initium   = SALTATOR_RES_MAXIMAE;
    campus->sinister  = -8.0f;
    campus->dexter    = 100.0f;
    campus->imum      = -10.0f;
    resultus = stml_legere(textus, piscina,
        internamentum_creare(piscina));
    radix = resultus.elementum_radix;
    si (!resultus.successus || !radix || !radix->titulus)
    {
        sprintf(campus->causa, "line %d: not readable STML",
            (integer)resultus.linea_erroris);
        redde FALSUM;
    }
    si (!chorda_aequalis_literis(*radix->titulus, "campus"))
    {
        redde _recusare(campus, radix, "the root must be <campus>",
            NIHIL);
    }
    (vacuum)_textus(radix, "titulus", campus->titulus, LXIV);
    si (   !_attributa_licita(campus, radix, LICITA_CAMPI)
        || !_numerus(campus, radix, "sinister", -SALTATOR_LOCUS_MAXIMUS,
            SALTATOR_LOCUS_MAXIMUS, &campus->sinister)
        || !_numerus(campus, radix, "dexter", -SALTATOR_LOCUS_MAXIMUS,
            SALTATOR_LOCUS_MAXIMUS, &campus->dexter)
        || !_numerus(campus, radix, "imum", -SALTATOR_LOCUS_MAXIMUS,
            SALTATOR_LOCUS_MAXIMUS, &campus->imum))
    {
        redde FALSUM;
    }
    si (campus->dexter - campus->sinister < 10.0f)
    {
        redde _recusare(campus, radix,
            "dexter must be at least 10 beyond sinister", NIHIL);
    }
    per (n = stml_primus_liberum(radix); n; n = stml_frater_proximus(n))
    {
        si (n->genus != STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        si (!n->titulus || !chorda_aequalis_literis(*n->titulus, "res"))
        {
            redde _recusare(campus, n, "only <res> belongs here",
                NIHIL);
        }
        si (!_rem_legere(campus, n))
        {
            redde FALSUM;
        }
        metam = metam || campus->res[campus->numerus - I].genus
            == SALTATOR_META;
    }
    si (campus->initium == SALTATOR_RES_MAXIMAE || !metam)
    {
        redde _recusare(campus, radix,
            "needs one initium and at least one meta", NIHIL);
    }
    redde VERUM;
}

i32
saltator_campus_quaerere (
    constans SaltatorCampus* campus,
         constans character* id)
{
    i32 k;

    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        si (strcmp(campus->res[k].id, id) == ZEPHYRUM)
        {
            frange;
        }
    }
    redde k;
}

constans character*
saltator_generis_titulus (
    SaltatorGenus genus)
{
    redde genus < SALTATOR_GENERA ? GENERA[genus] : "";
}
