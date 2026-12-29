/* vorago_campus.c - vide vorago_campus.h */

#include "vorago_campus.h"
#include "genitor_saxum.h"
#include "sors.h"
#include <math.h>
#include <string.h>

#define DIRECTIONES      L
#define CONATUS          4096u
#define INTERVALLUM      0.4f    /* inter res */
#define AREA_LIBERA      1.6f    /* circa foramen nascens */
#define RIVUS_LOCORUM    LXXI

/* res eiusdem generis et magnitudinis similis */
nomen structura {
    VoragoGenus genus;
            i32 numerus;
            f32 mensura_minima;
            f32 mensura_maxima;
            f32 propius;      /* distantia a medio */
            f32 longius;
} Turma;

/* maxima prima: locus eis difficilior est */
hic_manens constans Turma TURMAE[] = {
    { VORAGO_SAXUM, V, 3.0f, 4.2f, 12.5f, 19.0f },
    { VORAGO_SAXUM, XI, 1.6f, 2.5f, 8.5f, 20.0f },
    { VORAGO_SAXUM, XVIII, 0.8f, 1.35f, 4.5f, 20.0f },
    { VORAGO_TRUNCUS, XVI, 0.5f, 0.85f, 3.5f, 19.5f },
    { VORAGO_SAXUM, XXVI, 0.4f, 0.7f, 1.8f, 14.0f }
};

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


/* ==================================================
 * Loci
 * ================================================== */

/* punctum in disco radii I, sine sin et cos */
interior vacuum
_in_disco (
    Sors* sors,
     f32* x,
     f32* z,
     f32* quadratum)
{
    fac
    {
        *x          = sors_f32(sors);
        *z          = sors_f32(sors);
        *x          = *x * 2.0f - 1.0f;
        *z          = *z * 2.0f - 1.0f;
        *quadratum  = *x * *x + *z * *z;
    } dum (*quadratum > 1.0f || *quadratum < 0.0001f);
}

interior StereometriaQuaternio
_versio (
    Sors* sors)
{
    StereometriaQuaternio q;
                      f32 quadratum;

    q.x = 0.0f;
    q.z = 0.0f;
    _in_disco(sors, &q.y, &q.w, &quadratum);
    redde stereometria_quaternio_normalizare(q);
}

interior b32
_vacat (
    constans VoragoCampus* campus,
       constans VoragoRes* res)
{
    f32 latitudo  = campus->formae[res->forma].latitudo * res->mensura;
    f32 d         = res->x * res->x + res->z * res->z;
    f32 minimum   = AREA_LIBERA + latitudo;
    i32 k;

    si (d < minimum * minimum)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        constans VoragoRes* r = &campus->res[k];
                       f32  x = r->x - res->x;
                       f32  z = r->z - res->z;

        minimum = latitudo + vorago_rei_latitudo(campus, k)
            + INTERVALLUM;
        si (x * x + z * z < minimum * minimum)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* pali in ordines duos: saepes sine transtris */
interior vacuum
_palos_ponere (
    VoragoCampus* campus,
            Sors* sors)
{
    i32 k;

    per (k = ZEPHYRUM; k < VORAGO_PALI; k++)
    {
        VoragoRes* r = &campus->res[campus->numerus++];
              f32  s = (f32)(k % XII) - 5.5f;
              f32  t;

        t           = sors_f32(sors);
        r->forma    = VORAGO_FORMAE - I;
        r->mensura  = 0.85f + 0.2f * t;
        t           = sors_f32(sors);
        t           = (t - 0.5f) * 0.2f;
        r->x        = k < XII ? s * 1.25f - 2.0f : 10.5f + t;
        r->z        = k < XII ? -6.0f + t : s * 1.25f + 3.0f;
        r->versio   = stereometria_quaternio_identitas();
    }
}

interior b32
_turmam_ponere (
      VoragoCampus* campus,
    constans Turma* turma,
              Sors* sors)
{
    i32 prima   = turma->genus == VORAGO_SAXUM ? ZEPHYRUM
        : VORAGO_SAXORUM_FORMAE;
    i32 formae  = turma->genus == VORAGO_SAXUM ? VORAGO_SAXORUM_FORMAE
        : VORAGO_FORMAE - I - VORAGO_SAXORUM_FORMAE;
    i32 k;

    per (k = ZEPHYRUM; k < turma->numerus; k++)
    {
        VoragoRes r;
              f32 t;
              f32 d;
              i32 conatus;

        r.forma  = prima + sors_intra(sors, formae);
        t        = sors_f32(sors);
        r.mensura  = turma->mensura_minima + t
            * (turma->mensura_maxima - turma->mensura_minima);
        r.versio = _versio(sors);
        per (conatus = ZEPHYRUM; conatus < CONATUS; conatus++)
        {
            _in_disco(sors, &r.x, &r.z, &d);
            r.x *= turma->longius;
            r.z *= turma->longius;
            si (   d * turma->longius * turma->longius
                   > turma->propius * turma->propius
                && _vacat(campus, &r))
            {
                frange;
            }
        }
        si (conatus == CONATUS)
        {
            redde FALSUM;
        }
        campus->res[campus->numerus++] = r;
    }
    redde VERUM;
}

b32
vorago_campus_struere (
    VoragoCampus* campus,
             i32  semen,
         Piscina* piscina)
{
    Sors sors;
     i32 k;

    memset(campus, ZEPHYRUM, magnitudo(*campus));
    per (k = ZEPHYRUM; k < VORAGO_SAXORUM_FORMAE; k++)
    {
        si (!_saxum_struere(&campus->formae[k], k, piscina))
        {
            redde FALSUM;
        }
    }
    _truncum_struere(&campus->formae[k], 0.7f, 0.86f);
    _truncum_struere(&campus->formae[k + I], 0.95f, 0.8f);
    _truncum_struere(&campus->formae[k + II], 0.5f, 0.9f);
    _palum_struere(&campus->formae[k + III]);
    sors_seminare(&sors, (i64)semen, RIVUS_LOCORUM);
    _palos_ponere(campus, &sors);
    per (k = ZEPHYRUM; k < (i32)(magnitudo(TURMAE)
        / magnitudo(TURMAE[ZEPHYRUM])); k++)
    {
        si (!_turmam_ponere(campus, &TURMAE[k], &sors))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

CorporaConvexumExitus
vorago_rei_solidum (
    constans VoragoCampus* campus,
                      i32  res,
          CorporaConvexum* convexum)
{
       constans VoragoRes* r = &campus->res[res];
     constans VoragoForma* f = &campus->formae[r->forma];
       StereometriaVector  puncta[CORPORA_ANGULI_MAXIMI];
                      i32  k;

    per (k = ZEPHYRUM; k < f->numerus; k++)
    {
        puncta[k] = stereometria_scalare(f->puncta[k], r->mensura);
    }
    redde corpora_convexum_struere(puncta, f->numerus, convexum);
}

f32
vorago_rei_latitudo (
    constans VoragoCampus* campus,
                      i32  res)
{
    redde campus->formae[campus->res[res].forma].latitudo
        * campus->res[res].mensura;
}
