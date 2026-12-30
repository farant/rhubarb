/* vorago_formae.c - vide vorago_formae.h */

#include "vorago_formae.h"
#include "corpora.h"
#include "genitor_saxum.h"
#include "statua_structor.h"
#include "vorago_structurae.h"
#include <math.h>
#include <string.h>

#define DIRECTIONES      L
#define SAXORUM          X
#define DENSITAS_SAXI    2600.0f
#define DENSITAS_LIGNI   650.0f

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

    per (k = ZEPHYRUM; k < f->partes->numerus; k++)
    {
        StereometriaVector p = f->partes->puncta[k];
                       f32 d = p.x * p.x + p.z * p.z;

        plana  = d > plana ? d : plana;
        d      += p.y * p.y;
        tota   = d > tota ? d : tota;
    }
    f->latitudo  = (f32)sqrt((f64)plana);
    f->ambitus   = f->latitudo;
    f->extensio  = (f32)sqrt((f64)tota);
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
    f->scala            = 1.0f / latus;
    f->partes->numerus  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < DIRECTIONES
        && f->partes->numerus < CORPORA_ANGULI_MAXIMI; k++)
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
        per (j = ZEPHYRUM; j < f->partes->numerus; j++)
        {
            novum = novum && stereometria_longitudo(
                stereometria_subtrahere(optimum, f->partes->puncta[j]))
                > 0.04f;
        }
        si (novum)
        {
            f->partes->puncta[f->partes->numerus++] = optimum;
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

    f->genus            = VORAGO_TRUNCUS;
    f->scala            = 1.0f;
    f->partes->numerus  = XXIV;
    per (k = ZEPHYRUM; k < XII; k++)
    {
        f32 x = CIRCULUS[k][ZEPHYRUM] * 0.5f;
        f32 z = CIRCULUS[k][I] * 0.5f;

        f->partes->puncta[k]        = stereometria_vector(x, 0.0f, z);
        f->partes->puncta[k + XII]  = stereometria_vector(x * summum,
            altitudo,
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

    f->genus            = VORAGO_PALUS;
    f->scala            = 1.0f;
    f->partes->numerus  = IX;
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f->partes->puncta[k] =
            stereometria_vector(k & I ? 0.075f : -0.075f,
            k & IV ? 0.92f : 0.0f, k & II ? 0.075f : -0.075f);
    }
    f->partes->puncta[VIII] = stereometria_vector(0.0f, 1.0f, 0.0f);
    _formam_metiri(f);
}


/* ==================================================
 * Picturae
 * ================================================== */

interior vacuum
_quadrum_addere (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  d,
    StereometriaVector  intus)
{
    statua_structor_triangulum(s, materia, a, b, c, intus, NIHIL);
    statua_structor_triangulum(s, materia, a, c, d, intus, NIHIL);
}

/* cortex circum, anuli in sectione */
interior b32
_truncum_pingere (
    VoragoForma* f,
        Piscina* piscina)
{
    constans StereometriaVector* puncta = f->partes->puncta;
                 StatuaStructor* s = statua_structor_creare(piscina);
                            s32  cortex;
                            s32  radix;
                            s32  lignum[II];
             StereometriaVector  medium = stereometria_vector(0.0f,
                 puncta[XII].y, 0.0f);
    StereometriaVector intus = stereometria_vector(0.0f,
        medium.y * 0.5f, 0.0f);
                   i32 k;
                   i32 j;

    cortex  = statua_structor_materia(s, 104.0f, 74.0f, 50.0f, FALSUM);
    radix   = statua_structor_materia(s, 84.0f, 60.0f, 42.0f, FALSUM);
    lignum[ZEPHYRUM] = statua_structor_materia(s, 214.0f, 176.0f,
        122.0f, FALSUM);
    lignum[I] = statua_structor_materia(s, 184.0f, 140.0f, 88.0f,
        FALSUM);
    per (k = ZEPHYRUM; k < XII; k++)
    {
        i32 n = (k + I) % XII;

        _quadrum_addere(s, k % II ? cortex : radix, puncta[k],
            puncta[n], puncta[n + XII], puncta[k + XII],
            intus);
        per (j = ZEPHYRUM; j < V; j++)
        {
            f32 extra = 1.0f - 0.2f * (f32)j;
            f32 intra = extra - 0.2f;

            _quadrum_addere(s, lignum[j % II],
                stereometria_miscere(medium, puncta[k + XII], extra),
                stereometria_miscere(medium, puncta[n + XII], extra),
                stereometria_miscere(medium, puncta[n + XII], intra),
                stereometria_miscere(medium, puncta[k + XII], intra),
                intus);
        }
    }
    f->statua = statua_structor_finire(s);
    redde f->statua != NIHIL;
}

interior b32
_palum_pingere (
    VoragoForma* f,
        Piscina* piscina)
{
    constans StereometriaVector* puncta = f->partes->puncta;
        hic_manens constans i32  AMBITUS[IV] = { ZEPHYRUM, I, III, II };
                 StatuaStructor* s = statua_structor_creare(piscina);
                            s32  lignum = statua_structor_materia(s,
                                188.0f, 158.0f, 116.0f, FALSUM);
                            s32 caput = statua_structor_materia(s,
                                226.0f, 214.0f, 190.0f, FALSUM);
             StereometriaVector intus = stereometria_vector(0.0f, 0.5f,
                 0.0f);
                            i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        i32 a = AMBITUS[k];
        i32 b = AMBITUS[(k + I) % IV];

        _quadrum_addere(s, lignum, puncta[a], puncta[b],
            puncta[b + IV], puncta[a + IV], intus);
        statua_structor_triangulum(s, caput, puncta[a + IV],
            puncta[b + IV], puncta[VIII], intus, NIHIL);
    }
    f->statua = statua_structor_finire(s);
    redde f->statua != NIHIL;
}


b32
vorago_formam_struere (
    constans character* titulus,
           VoragoForma* f,
               Piscina* piscina)
{
    i32 k;

    memset(f, ZEPHYRUM, magnitudo(*f));
    si (vorago_structuram_struere(titulus, f, piscina))
    {
        redde VERUM;
    }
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
    f->partes = (CompagesPars*)piscina_allocare_ordinatum(piscina,
        magnitudo(CompagesPars), VIII);
    si (!f->partes)
    {
        redde FALSUM;
    }
    memset(f->partes, ZEPHYRUM, magnitudo(CompagesPars));
    f->partes->genus     = CORPORA_CONVEXUM;
    f->partes->densitas  = 1.0f;
    f->partium           = I;
    f->frictio           = corpora_materia_ordinaria().frictio;
    f->densitas          = DENSITAS_LIGNI;
    si (k < SAXORUM)
    {
        f->densitas = DENSITAS_SAXI;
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
    redde f->genus == VORAGO_TRUNCUS ? _truncum_pingere(f, piscina)
        : _palum_pingere(f, piscina);
}

constans character*
vorago_formae_titulus (
    i32 k)
{
    redde k < FORMARUM ? TITULI[k]
        : vorago_structurae_titulus(k - FORMARUM);
}
