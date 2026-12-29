/* vorago_campus.c - vide vorago_campus.h */

#include "vorago_campus.h"
#include "internamentum.h"
#include "mathematica.h"
#include "stml.h"
#include "stml_stricte.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define PI               3.14159265358979323846
#define LOCUS_MAXIMUS    100.0f
/* quaternio plagulae unitarius sit, intra rotundationem */
#define ERROR_VERSIONIS  0.0001f

hic_manens constans character* constans ASPECTUS[] = {
    "pratum", "pomarium", "ovile", "forum", "lapicidina", NIHIL
};
hic_manens constans character* constans LICITA_CAMPI[] = {
    "titulus", "aspectus", "radius", NIHIL
};
hic_manens constans character* constans LICITA_FORAMINIS[] = {
    "x", "z", "radius", "incrementum", "iactus", NIHIL
};
hic_manens constans character* constans LICITA_OCULI[] = {
    "distantia", "recessus", "inclinatio", "angulus", NIHIL
};
hic_manens constans character* constans LICITA_COPIAE[] = {
    "id", NIHIL
};
hic_manens constans character* constans LICITA_LOCI[] = {
    "copia", "x", "y", "z", "gradus", "numerus", "passus_x",
    "passus_y", "passus_z", NIHIL
};
hic_manens constans character* constans LICITA_REI[] = {
    "forma", "mensura", "x", "y", "z", "gradus", "versio_y",
    "versio_w", "numerus", "passus_x", "passus_y", "passus_z", NIHIL
};

nomen structura {
     StereometriaVector positio;
     StereometriaVector passus;
                    i32 numerus;
  StereometriaQuaternio versio;
} Locus;

nomen structura {
    VoragoCampus* campus;
       StmlNodus* radix;
         Piscina* piscina;
} Lector;

interior b32
_recusare (
                Lector* l,
    constans StmlNodus* nodus,
    constans character* quid,
    constans character* res)
{
    redde stml_stricte_recusare(l->campus->causa, nodus, quid, res);
}

/* absens: *exitus manet */
interior b32
_numerus (
                Lector* l,
    constans StmlNodus* nodus,
    constans character* titulus,
                   f32  minimum,
                   f32  maximum,
                   f32* exitus)
{
    redde stml_stricte_numerus(l->campus->causa, nodus, titulus,
        *exitus, minimum, maximum, exitus);
}

interior b32
_versionem_legere (
                Lector* l,
    constans StmlNodus* nodus,
                 Locus* locus)
{
    f32 gradus = 0.0f;
    f32 longitudo;
    f64 sinus;
    f64 cosinus;

    si (!_numerus(l, nodus, "gradus", -360.0f, 360.0f, &gradus))
    {
        redde FALSUM;
    }
    si (gradus != 0.0f)
    {
        mathematica_sinus_cosinus((f64)gradus * PI / 360.0, &sinus,
            &cosinus);
        locus->versio.y = (f32)sinus;
        locus->versio.w = (f32)cosinus;
        redde VERUM;
    }
    si (   !_numerus(l, nodus, "versio_y", -1.0f, 1.0f,
            &locus->versio.y)
        || !_numerus(l, nodus, "versio_w", -1.0f, 1.0f,
            &locus->versio.w))
    {
        redde FALSUM;
    }
    longitudo = locus->versio.y * locus->versio.y
        + locus->versio.w * locus->versio.w - 1.0f;
    si (longitudo > ERROR_VERSIONIS || longitudo < -ERROR_VERSIONIS)
    {
        redde _recusare(l, nodus, "versio_y and versio_w must be a"
            " unit rotation", NIHIL);
    }
    redde VERUM;
}

interior b32
_locum_legere (
                Lector* l,
    constans StmlNodus* nodus,
                 Locus* locus)
{
    f32 numerus = 1.0f;

    memset(locus, ZEPHYRUM, magnitudo(*locus));
    locus->versio = stereometria_quaternio_identitas();
    si (   !_numerus(l, nodus, "x", -LOCUS_MAXIMUS, LOCUS_MAXIMUS,
            &locus->positio.x)
        || !_numerus(l, nodus, "y", 0.0f, LOCUS_MAXIMUS,
            &locus->positio.y)
        || !_numerus(l, nodus, "z", -LOCUS_MAXIMUS, LOCUS_MAXIMUS,
            &locus->positio.z)
        || !_numerus(l, nodus, "passus_x", -LOCUS_MAXIMUS,
            LOCUS_MAXIMUS, &locus->passus.x)
        || !_numerus(l, nodus, "passus_y", 0.0f, LOCUS_MAXIMUS,
            &locus->passus.y)
        || !_numerus(l, nodus, "passus_z", -LOCUS_MAXIMUS,
            LOCUS_MAXIMUS, &locus->passus.z)
        || !_numerus(l, nodus, "numerus", 1.0f,
            (f32)VORAGO_RES_MAXIMAE, &numerus))
    {
        redde FALSUM;
    }
    locus->numerus = (i32)numerus;
    si ((f32)locus->numerus != numerus)
    {
        redde _recusare(l, nodus, "numerus must be a whole number",
            NIHIL);
    }
    redde _versionem_legere(l, nodus, locus);
}

/* index formae, quae si nova est struitur; VORAGO_FORMAE_MAXIMAE si
 * recusatur */
interior i32
_formam_quaerere (
                Lector* l,
    constans StmlNodus* nodus)
{
    VoragoCampus* c = l->campus;
       character  titulus[VORAGO_FORMAE_TITULUS];
             i32  k;

    (vacuum)stml_stricte_textus_integer(nodus, "forma", titulus,
        VORAGO_FORMAE_TITULUS);
    per (k = ZEPHYRUM; k < c->formarum; k++)
    {
        si (strcmp(c->formae[k].titulus, titulus) == ZEPHYRUM)
        {
            redde k;
        }
    }
    si (c->formarum == VORAGO_FORMAE_MAXIMAE)
    {
        (vacuum)_recusare(l, nodus, "one shape too many", titulus);
        redde VORAGO_FORMAE_MAXIMAE;
    }
    si (!vorago_formam_struere(titulus, &c->formae[c->formarum],
        l->piscina))
    {
        (vacuum)_recusare(l, nodus, "unknown or missing forma",
            titulus);
        redde VORAGO_FORMAE_MAXIMAE;
    }
    redde c->formarum++;
}

/* @basis: copiae locus, NIHIL extra copiam */
interior b32
_rem_legere (
                Lector* l,
    constans StmlNodus* nodus,
        constans Locus* basis,
    StereometriaVector  basis_positio)
{
    VoragoCampus* c = l->campus;
           Locus  locus;
             f32  mensura = 1.0f;
             i32  forma;
             i32  k;

    si (   !stml_stricte_attributa_licita(c->causa, nodus, LICITA_REI)
        || !_locum_legere(l, nodus, &locus)
        || !_numerus(l, nodus, "mensura", 0.05f, 20.0f, &mensura))
    {
        redde FALSUM;
    }
    forma = _formam_quaerere(l, nodus);
    si (forma == VORAGO_FORMAE_MAXIMAE)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < locus.numerus; k++)
    {
                 VoragoRes* r;
        StereometriaVector  p = locus.positio;

        si (c->numerus == VORAGO_RES_MAXIMAE)
        {
            redde _recusare(l, nodus, "one thing too many", NIHIL);
        }
        si (k > ZEPHYRUM)
        {
            p = stereometria_addere(p, stereometria_scalare(
                locus.passus, (f32)k));
        }
        r           = &c->res[c->numerus];
        r->forma    = forma;
        r->mensura  = mensura;
        r->versio   = locus.versio;
        si (basis)
        {
            p = stereometria_addere(basis_positio,
                stereometria_quaternio_vertere(basis->versio, p));
            r->versio = stereometria_quaternio_normalizare(
                stereometria_quaternio_multiplicare(basis->versio,
                locus.versio));
        }
        r->x = p.x;
        r->y = p.y;
        r->z = p.z;
        si (p.x * p.x + p.z * p.z > c->radius * c->radius)
        {
            redde _recusare(l, nodus, "stands outside the radius of"
                " the level", c->formae[forma].titulus);
        }
        c->numerus++;
    }
    redde VERUM;
}

/* NIHIL si nulla */
interior StmlNodus*
_copiam_quaerere (
                Lector* l,
    constans character* id)
{
    StmlNodus* n;
    character  alter[XXXII];

    per (n = stml_primus_liberum(l->radix); n;
        n = stml_frater_proximus(n))
    {
        si (   stml_stricte_elementum_est(n, "copia")
            && stml_stricte_textus_integer(n, "id", alter, XXXII)
            && strcmp(alter, id) == ZEPHYRUM)
        {
            redde n;
        }
    }
    redde NIHIL;
}

interior b32
_copiam_ponere (
                Lector* l,
    constans StmlNodus* nodus)
{
             StmlNodus* copia;
             StmlNodus* n;
             character  id[XXXII];
                 Locus  locus;
                   i32  k;

    si (   !stml_stricte_attributa_licita(l->campus->causa, nodus,
            LICITA_LOCI)
        || !_locum_legere(l, nodus, &locus))
    {
        redde FALSUM;
    }
    (vacuum)stml_stricte_textus_integer(nodus, "copia", id, XXXII);
    copia = _copiam_quaerere(l, id);
    si (!copia)
    {
        redde _recusare(l, nodus, "unknown or missing copia", id);
    }
    per (k = ZEPHYRUM; k < locus.numerus; k++)
    {
        StereometriaVector p = stereometria_addere(locus.positio,
            stereometria_scalare(locus.passus, (f32)k));

        per (n = stml_primus_liberum(copia); n;
            n = stml_frater_proximus(n))
        {
            si (   n->genus == STML_NODUS_ELEMENTUM
                && !_rem_legere(l, n, &locus, p))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* copia ipsa nihil ponit: hic solum recte scripta esse probatur */
interior b32
_copiam_probare (
       Lector* l,
    StmlNodus* nodus)
{
    StmlNodus* n;
    character  id[XXXII];

    si (!stml_stricte_attributa_licita(l->campus->causa, nodus,
        LICITA_COPIAE))
    {
        redde FALSUM;
    }
    si (!stml_stricte_textus_integer(nodus, "id", id, XXXII))
    {
        redde _recusare(l, nodus, "needs an id", NIHIL);
    }
    si (_copiam_quaerere(l, id) != nodus)
    {
        redde _recusare(l, nodus, "id used twice", id);
    }
    per (n = stml_primus_liberum(nodus); n; n = stml_frater_proximus(n))
    {
        si (   n->genus == STML_NODUS_ELEMENTUM
            && !stml_stricte_elementum_est(n, "res"))
        {
            redde _recusare(l, n, "only <res> belongs in a <copia>",
                NIHIL);
        }
    }
    redde VERUM;
}

interior b32
_radicem_legere (
    Lector* l)
{
    VoragoCampus* c = l->campus;
       character  textus[XXXII];
             i32  k;

    si (!stml_stricte_elementum_est(l->radix, "campus"))
    {
        redde _recusare(l, l->radix, "the root must be <campus>",
            NIHIL);
    }
    si (!stml_stricte_attributa_licita(c->causa, l->radix,
        LICITA_CAMPI))
    {
        redde FALSUM;
    }
    si (!stml_stricte_textus_integer(l->radix, "titulus", c->titulus,
        LXIV))
    {
        redde _recusare(l, l->radix,
            "needs a titulus of at most 63 letters", NIHIL);
    }
    (vacuum)stml_stricte_textus_integer(l->radix, "aspectus", textus,
        XXXII);
    per (k = ZEPHYRUM; ASPECTUS[k]; k++)
    {
        si (strcmp(ASPECTUS[k], textus) == ZEPHYRUM)
        {
            frange;
        }
    }
    si (!ASPECTUS[k])
    {
        redde _recusare(l, l->radix, "unknown or missing aspectus",
            textus);
    }
    c->aspectus = (VoragoAspectus)k;
    si (!stml_attributum_habet(l->radix, "radius"))
    {
        redde _recusare(l, l->radix, "needs a radius", NIHIL);
    }
    redde _numerus(l, l->radix, "radius", 4.0f, VORAGO_RADIUS_MAXIMUS,
        &c->radius);
}

interior b32
_nodum_legere (
       Lector* l,
    StmlNodus* n)
{
          VoragoCampus* c      = l->campus;
           VoragoMores* m      = &c->mores;
    StereometriaVector  origo  = stereometria_vector(0.0f, 0.0f, 0.0f);

    si (stml_stricte_elementum_est(n, "res"))
    {
        redde _rem_legere(l, n, NIHIL, origo);
    }
    si (stml_stricte_elementum_est(n, "pone"))
    {
        redde _copiam_ponere(l, n);
    }
    si (stml_stricte_elementum_est(n, "copia"))
    {
        redde _copiam_probare(l, n);
    }
    si (stml_stricte_elementum_est(n, "foramen"))
    {
        redde stml_stricte_attributa_licita(c->causa, n,
                LICITA_FORAMINIS)
            && _numerus(l, n, "x", -c->radius, c->radius,
                &c->foramen_x)
            && _numerus(l, n, "z", -c->radius, c->radius,
                &c->foramen_z)
            && _numerus(l, n, "radius", 0.1f, 5.0f,
                &m->fauces.radius_initialis)
            && _numerus(l, n, "incrementum", 0.01f, 20.0f,
                &m->fauces.incrementum)
            && _numerus(l, n, "iactus", 0.0f, 20.0f, &m->iactus);
    }
    si (stml_stricte_elementum_est(n, "oculus"))
    {
        redde stml_stricte_attributa_licita(c->causa, n, LICITA_OCULI)
            && _numerus(l, n, "distantia", 2.0f, 60.0f,
                &m->oculi_distantia)
            && _numerus(l, n, "recessus", 0.0f, 20.0f,
                &m->oculi_distantia_radii)
            && _numerus(l, n, "inclinatio", 20.0f, 85.0f,
                &m->oculi_inclinatio)
            && _numerus(l, n, "angulus", 15.0f, 80.0f,
                &m->oculi_campus);
    }
    redde _recusare(l, n, "unknown element", NIHIL);
}

b32
vorago_campus_inscriptio (
       chorda  textus,
    character  titulus[VORAGO_TITULUS_MAXIMUS],
      Piscina* piscina)
{
    StmlResultus resultus = stml_legere(textus, piscina,
        internamentum_creare(piscina));

    titulus[ZEPHYRUM] = '\0';
    redde resultus.successus && resultus.elementum_radix
        && stml_stricte_textus_integer(resultus.elementum_radix,
            "titulus", titulus, VORAGO_TITULUS_MAXIMUS);
}

b32
vorago_campus_legere (
          chorda  textus,
    VoragoCampus* c,
         Piscina* piscina)
{
    StmlResultus  resultus;
       StmlNodus* n;
          Lector  l;

    memset(c, ZEPHYRUM, magnitudo(*c));
    c->mores  = vorago_mores_ordinarii();
    resultus  = stml_legere(textus, piscina,
        internamentum_creare(piscina));
    si (!resultus.successus || !resultus.elementum_radix)
    {
        sprintf(c->causa, "line %d: not readable STML",
            (integer)resultus.linea_erroris);
        redde FALSUM;
    }
    l.campus   = c;
    l.radix    = resultus.elementum_radix;
    l.piscina  = piscina;
    si (!_radicem_legere(&l))
    {
        redde FALSUM;
    }
    per (n = stml_primus_liberum(l.radix); n;
        n = stml_frater_proximus(n))
    {
        si (n->genus == STML_NODUS_ELEMENTUM && !_nodum_legere(&l, n))
        {
            redde FALSUM;
        }
    }
    si (c->numerus == ZEPHYRUM)
    {
        redde _recusare(&l, l.radix, "needs at least one <res>",
            NIHIL);
    }
    redde VERUM;
}

CorporaConvexumExitus
vorago_rei_pars (
    constans VoragoCampus* campus,
                      i32  res,
                      i32  pars,
          CorporaConvexum* convexum,
             CorporaForma* forma)
{
    constans VoragoRes* r = &campus->res[res];

    redde compages_pars_forma(&campus->formae[r->forma].partes[pars],
        r->mensura, convexum, forma);
}

f32
vorago_rei_latitudo (
    constans VoragoCampus* campus,
                      i32  res)
{
    redde campus->formae[campus->res[res].forma].latitudo
        * campus->res[res].mensura;
}

f32
vorago_rei_ambitus (
    constans VoragoCampus* campus,
                      i32  res)
{
    redde campus->formae[campus->res[res].forma].ambitus
        * campus->res[res].mensura;
}
