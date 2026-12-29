/* vorago_formae.c - vide vorago_formae.h */

#include "vorago_formae.h"
#include "genitor_saxum.h"
#include <math.h>
#include <string.h>

#define DIRECTIONES      L
#define SAXORUM          X

hic_manens constans character* constans TITULI[] = {
    "saxum_0", "saxum_1", "saxum_2", "saxum_3", "saxum_4", "saxum_5",
    "saxum_6", "saxum_7", "saxum_8", "saxum_9", "truncus_medius",
    "truncus_altus", "truncus_humilis", "palus"
};

#define FORMARUM \
    ((i32)(magnitudo(TITULI) / magnitudo(TITULI[ZEPHYRUM])))

/* circulus in XII partes sine sin et cos */
hic_manens constans f32 CIRCULUS[XII][II] = {
    { 1.0f, 0.0f }, { 0.8660254f, 0.5f }, { 0.5f, 0.8660254f },
    { 0.0f, 1.0f }, { -0.5f, 0.8660254f }, { -0.8660254f, 0.5f },
    { -1.0f, 0.0f }, { -0.8660254f, -0.5f }, { -0.5f, -0.8660254f },
    { 0.0f, -1.0f }, { 0.5f, -0.8660254f }, { 0.8660254f, -0.5f }
};


/* ==================================================
 * Formae
 * ================================================== */

interior vacuum
_formam_metiri (
    VoragoForma* f)
{
    f32 plana  = 0.0f;
    f32 tota   = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < f->numerus; k++)
    {
        StereometriaVector p = f->puncta[k];
                       f32 d = p.x * p.x + p.z * p.z;

        plana  = d > plana ? d : plana;
        d      += p.y * p.y;
        tota   = d > tota ? d : tota;
    }
    f->latitudo = (f32)sqrt((f64)plana);
    f->extensio = (f32)sqrt((f64)tota);
}

/* directio k: XXVI cubi, deinde XXIV obliquae */
interior StereometriaVector
_directio (
    i32 k)
{
    si (k < XXVI)
    {
        i32 n = k < XIII ? k : k + I;

        redde stereometria_vector((f32)(n % III) - 1.0f,
            (f32)(n / III % III) - 1.0f, (f32)(n / IX) - 1.0f);
    }
    k -= XXVI;
    {
        f32 a[III];
        i32 axis = k / VIII;

        a[axis]               = k & I ? 1.0f : -1.0f;
        a[(axis + I) % III]   = k & II ? 0.45f : -0.45f;
        a[(axis + II) % III]  = k & IV ? 0.45f : -0.45f;
        redde stereometria_vector(a[ZEPHYRUM], a[I], a[II]);
    }
}

/* puncta statuae extrema in directiones certas: solidum intus manet,
 * et angulorum numerus finitus est */
interior b32
_saxum_metiri (
    VoragoForma* f)
{
       constans Statua* s = f->statua;
    StereometriaVector  minimum;
    StereometriaVector  maximum;
                   f32  latus;
                   i32  k;
                   i32  j;

    si (!s || s->verticum == ZEPHYRUM)
    {
        redde FALSUM;
    }
    minimum = stereometria_vector(s->positiones[ZEPHYRUM],
        s->positiones[I], s->positiones[II]);
    maximum = minimum;
    per (k = I; k < s->verticum; k++)
    {
        constans f32* p = s->positiones + k * III;

        minimum.x = p[ZEPHYRUM] < minimum.x ? p[ZEPHYRUM] : minimum.x;
        minimum.y = p[I] < minimum.y ? p[I] : minimum.y;
        minimum.z = p[II] < minimum.z ? p[II] : minimum.z;
        maximum.x = p[ZEPHYRUM] > maximum.x ? p[ZEPHYRUM] : maximum.x;
        maximum.z = p[II] > maximum.z ? p[II] : maximum.z;
    }
    latus = maximum.x - minimum.x;
    latus = maximum.z - minimum.z > latus ? maximum.z - minimum.z
        : latus;
    si (!(latus > 0.0f))
    {
        redde FALSUM;
    }
    f->origo = stereometria_vector((minimum.x + maximum.x) * 0.5f,
        minimum.y, (minimum.z + maximum.z) * 0.5f);
    f->scala    = 1.0f / latus;
    f->numerus  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < DIRECTIONES
        && f->numerus < CORPORA_ANGULI_MAXIMI; k++)
    {
        StereometriaVector d        = _directio(k);
        StereometriaVector optimum  = minimum;
                       f32 valor    = -1.0e30f;
                       b32 novum    = VERUM;

        per (j = ZEPHYRUM; j < s->verticum; j++)
        {
            StereometriaVector p = stereometria_vector(
                s->positiones[j * III], s->positiones[j * III + I],
                s->positiones[j * III + II]);
            f32 e = stereometria_productum(d, p);

            si (e > valor)
            {
                valor    = e;
                optimum  = p;
            }
        }
        optimum = stereometria_scalare(stereometria_subtrahere(optimum,
            f->origo), f->scala);
        per (j = ZEPHYRUM; j < f->numerus; j++)
        {
            novum = novum && stereometria_longitudo(
                stereometria_subtrahere(optimum, f->puncta[j]))
                > 0.04f;
        }
        si (novum)
        {
            f->puncta[f->numerus++] = optimum;
        }
    }
    _formam_metiri(f);
    redde VERUM;
}

interior vacuum
_valorem_ponere (
      constans Genitor* g,
        GenitorPetitio* petitio,
    constans character* titulus,
                   f32  valor)
{
    (vacuum)genitor_valorem_ponere(g, petitio,
        genitor_parametrum_invenire(g, titulus), valor);
}

interior b32
_saxum_struere (
    VoragoForma* f,
            i32  k,
        Piscina* piscina)
{
    constans Genitor* g = genitor_saxum();
      GenitorPetitio  petitio;

    genitor_petitio_ordinaria(g, &petitio);
    petitio.semen = k * XXXVII + XI;
    _valorem_ponere(g, &petitio, "rotunditas",
        0.25f + 0.05f * (f32)(k % VI));
    _valorem_ponere(g, &petitio, "facies",
        6.0f + (f32)(k * V % VII));
    _valorem_ponere(g, &petitio, "fracturae", (f32)(k % III));
    _valorem_ponere(g, &petitio, "sepultura", 0.0f);
    _valorem_ponere(g, &petitio, "nutus", 0.0f);
    _valorem_ponere(g, &petitio, "tabula", 1.0f);
    f->genus   = VORAGO_SAXUM;
    f->statua  = genitor_gignere(g, &petitio, piscina);
    redde _saxum_metiri(f);
}

/* prisma XII laterum, sursum paulo angustius */
interior vacuum
_truncum_struere (
    VoragoForma* f,
            f32  altitudo,
            f32  summum)
{
    i32 k;

    f->genus    = VORAGO_TRUNCUS;
    f->scala    = 1.0f;
    f->numerus  = XXIV;
    per (k = ZEPHYRUM; k < XII; k++)
    {
        f32 x = CIRCULUS[k][ZEPHYRUM] * 0.5f;
        f32 z = CIRCULUS[k][I] * 0.5f;

        f->puncta[k]        = stereometria_vector(x, 0.0f, z);
        f->puncta[k + XII]  = stereometria_vector(x * summum, altitudo,
            z * summum);
    }
    _formam_metiri(f);
}

/* palus quadratus cum cacumine */
interior vacuum
_palum_struere (
    VoragoForma* f)
{
    i32 k;

    f->genus    = VORAGO_PALUS;
    f->scala    = 1.0f;
    f->numerus  = IX;
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f->puncta[k] = stereometria_vector(k & I ? 0.075f : -0.075f,
            k & IV ? 0.92f : 0.0f, k & II ? 0.075f : -0.075f);
    }
    f->puncta[VIII] = stereometria_vector(0.0f, 1.0f, 0.0f);
    _formam_metiri(f);
}

b32
vorago_formam_struere (
    constans character* titulus,
           VoragoForma* f,
               Piscina* piscina)
{
    i32 k;

    memset(f, ZEPHYRUM, magnitudo(*f));
    per (k = ZEPHYRUM; k < FORMARUM; k++)
    {
        si (strcmp(TITULI[k], titulus) == ZEPHYRUM)
        {
            frange;
        }
    }
    si (k == FORMARUM)
    {
        redde FALSUM;
    }
    strcpy(f->titulus, titulus);
    si (k < SAXORUM)
    {
        redde _saxum_struere(f, k, piscina);
    }
    commutatio (k - SAXORUM)
    {
        casus ZEPHYRUM:
            _truncum_struere(f, 0.7f, 0.86f);
            frange;
        casus I:
            _truncum_struere(f, 0.95f, 0.8f);
            frange;
        casus II:
            _truncum_struere(f, 0.5f, 0.9f);
            frange;
        ordinarius:
            _palum_struere(f);
            frange;
    }
    redde VERUM;
}

constans character*
vorago_formae_titulus (
    i32 k)
{
    redde k < FORMARUM ? TITULI[k] : NIHIL;
}
