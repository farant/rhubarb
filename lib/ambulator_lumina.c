/* ambulator_lumina.c - vide ambulator_lumina.h */

#include "ambulator_lumina.h"
#include "focus_electio.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

/* lucerna a limine: ad latus, foras, sursum */
#define LATUS          1.0f
#define FORAS          0.42f
#define SURSUM         2.35f
#define VICUS_RADIUS   26.0f     /* ianuae eiusdem vici */
#define LUCERNAE_INTER 3.0f      /* propiores una sunt */
#define LUCERNAE_RADIUS 11.0f
#define FOCULI_RADIUS  17.0f
#define FLAMMAE_ALTUM  0.75f     /* medium lucis foculi */
#define FLAMMAE_PER_SECUNDAM 9.0
#define ARDET          0.05f

interior s32
_color (
    StatuaStructor* s,
               f32  r,
               f32  g,
               f32  b)
{
    redde statua_structor_materia(s, r, g, b, FALSUM);
}

interior vacuum
_capsa (
    StatuaStructor* s,
               s32  materia,
               f32  y,
               f32  z,
               f32  latum,
               f32  altum,
               f32  profundum)
{
    statua_structor_capsa(s, materia, stereometria_vector(0.0f, y, z),
        stereometria_vector(latum, altum, profundum));
}

interior vacuum
_gleba (
    StatuaStructor* s,
               s32  materia,
               f32  x,
               f32  y,
               f32  z,
               f32  latum,
               f32  altum)
{
    statua_structor_gleba(s, materia, stereometria_vector(x, y, z),
        stereometria_vector(latum, altum, latum), 0.0f, I);
}

/* Origo: medium vitri; paries ad -z. Ferrum umbram non iacit: lux in
 * ipsa lucerna stat, et virgae eius vicum totum umbris secarent */
interior b32
_lucernam_struere (
         Piscina* piscina,
             b32  accensa,
    FormaLocanda* forma)
{
    StatuaStructor* s       = statua_structor_creare(piscina);
               s32  ferrum;
               s32  vitrum;
               i32  k;

    si (!s)
    {
        redde FALSUM;
    }
    ferrum = _color(s, 44.0f, 40.0f, 40.0f);
    vitrum = accensa ? _color(s, 255.0f, 196.0f, 104.0f)
        : _color(s, 96.0f, 92.0f, 84.0f);
    _capsa(s, vitrum, -0.15f, 0.0f, 0.17f, 0.3f, 0.17f);
    _capsa(s, ferrum, -0.19f, 0.0f, 0.24f, 0.05f, 0.24f);
    _capsa(s, ferrum, 0.15f, 0.0f, 0.26f, 0.05f, 0.26f);
    _capsa(s, ferrum, 0.2f, 0.0f, 0.14f, 0.07f, 0.14f);
    _capsa(s, ferrum, 0.27f, 0.0f, 0.04f, 0.1f, 0.04f);
    /* bracchium et lamina parietis */
    _capsa(s, ferrum, 0.36f, -0.5f * FORAS, 0.05f, 0.05f, FORAS
        + 0.04f);
    _capsa(s, ferrum, 0.1f, -FORAS + 0.03f, 0.12f, 0.4f, 0.05f);
    si (!forma_locanda_finire(piscina, s, forma))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < forma->statua->materiarum; k++)
    {
        forma->statua->materiae[k].sine_umbra = VERUM;
    }
    forma->statua->materiae[vitrum].emissiva = accensa;
    redde VERUM;
}

interior b32
_focum_struere (
            Piscina* piscina,
    AmbulatorLumina* a)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  lapis;
               s32  lignum;
               s32  ambustum;
               i32  k;

    si (!s)
    {
        redde FALSUM;
    }
    lapis     = _color(s, 112.0f, 112.0f, 116.0f);
    lignum    = _color(s, 104.0f, 66.0f, 40.0f);
    ambustum  = _color(s, 40.0f, 32.0f, 30.0f);
    per (k = ZEPHYRUM; k < X; k++)
    {
        f32 t = (f32)k * 0.62831853f;
        f32 m = 0.15f + 0.03f * (f32)(k * 7u % V) * 0.5f;

        _gleba(s, lapis, 0.68f * (f32)cos((f64)t), 0.05f,
            0.68f * (f32)sin((f64)t), m, m * 0.9f);
    }
    /* ligna in conum stantia */
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 t = (f32)k * 1.2566371f + 0.3f;
        f32 c = (f32)cos((f64)t);
        f32 n = (f32)sin((f64)t);

        statua_structor_tubus(s, k & I ? lignum : ambustum,
            stereometria_vector(0.44f * c, 0.02f, 0.44f * n), 0.07f,
            stereometria_vector(-0.08f * c, 0.5f, -0.08f * n), 0.05f,
            VI, 0.0f, 1.0f, VERUM);
    }
    si (!forma_locanda_finire(piscina, s, &a->focus))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < a->focus.statua->materiarum; k++)
    {
        /* ut ferrum lucernae: flamma inter ligna stat */
        a->focus.statua->materiae[k].sine_umbra = VERUM;
    }
    redde VERUM;
}

/* linguae flammae: coni acuti, quisque locus formae alius */
interior b32
_flammam_struere (
         Piscina* piscina,
             i32  index,
    FormaLocanda* forma)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  rubra;
               s32  flava;
               i32  k;

    si (!s)
    {
        redde FALSUM;
    }
    rubra  = _color(s, 255.0f, 122.0f, 36.0f);
    flava  = _color(s, 255.0f, 214.0f, 110.0f);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 t     = (f32)k * 1.0471976f + (f32)index * 0.7f;
        f32 altum = 0.62f + 0.36f * (f32)sin((f64)(k * 5u + index
            * 11u));
        f32 r     = k == ZEPHYRUM ? 0.0f : 0.17f;
        f32 x     = r * (f32)cos((f64)t);
        f32 z     = r * (f32)sin((f64)t);

        statua_structor_tubus(s, rubra, stereometria_vector(x, 0.12f,
            z), k == ZEPHYRUM ? 0.24f : 0.15f, stereometria_vector(x
            * 0.5f, k == ZEPHYRUM ? 1.15f + 0.12f * (f32)index
                - 0.2f * (f32)(index & I) : altum, z * 0.5f), 0.0f, V,
            0.0f, 1.0f, VERUM);
    }
    _gleba(s, flava, 0.0f, 0.3f, 0.0f, 0.25f, 0.24f);
    si (!forma_locanda_finire(piscina, s, forma))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < forma->statua->materiarum; k++)
    {
        forma->statua->materiae[k].emissiva    = VERUM;
        forma->statua->materiae[k].sine_umbra  = VERUM;
    }
    redde VERUM;
}

b32
ambulator_lumina_parare (
    AmbulatorLumina* a,
            Piscina* piscina,
            Pictrix* pictrix,
           Opifices* opifices,
                i32  gradus)
{
    i32 k;
    b32 bene;

    si (!a)
    {
        redde FALSUM;
    }
    memset(a, ZEPHYRUM, magnitudo(*a));
    si (gradus == AMBULATOR_LUMINA_NULLA || !piscina)
    {
        redde FALSUM;
    }
    a->campi = lumen_campi_creare(piscina, pictrix, opifices);
    bene = a->campi != NIHIL
        && _lucernam_struere(piscina, FALSUM, &a->lucerna[ZEPHYRUM])
        && _lucernam_struere(piscina, VERUM, &a->lucerna[I])
        && _focum_struere(piscina, a);
    per (k = ZEPHYRUM; k < AMBULATOR_FLAMMAE && bene; k++)
    {
        bene = _flammam_struere(piscina, k, &a->flammae[k]);
    }
    si (!bene)
    {
        ambulator_lumina_claudere(a);
        redde FALSUM;
    }
    a->gradus = gradus;
    lumen_campi_gradum_ponere(a->campi, gradus > AMBULATOR_LUMINA_RES
        ? gradus - AMBULATOR_LUMINA_RES : LUMEN_CAMPI_NULLUM);
    redde VERUM;
}

vacuum
ambulator_lumina_claudere (
    AmbulatorLumina* a)
{
    si (a)
    {
        lumen_campi_destruere(a->campi);
        a->campi   = NIHIL;
        a->gradus  = AMBULATOR_LUMINA_NULLA;
    }
}

interior vacuum
_fontes_renovare (
    AmbulatorLumina* a)
{
    LumenFons fontes[AMBULATOR_LUCERNAE_MAXIMAE + I];
          i32 n = ZEPHYRUM;
          i32 k;

    memset(fontes, ZEPHYRUM, magnitudo(fontes));
    per (k = ZEPHYRUM; k < a->lucernarum; k++, n++)
    {
        memcpy(fontes[n].locus, a->lucernae[k].locus,
            magnitudo(fontes[n].locus));
        fontes[n].lux[ZEPHYRUM]  = 2.6f;
        fontes[n].lux[I]         = 1.45f;
        fontes[n].lux[II]        = 0.55f;
        fontes[n].radius         = LUCERNAE_RADIUS;
        fontes[n].semidiametrum  = 0.07f;
        fontes[n].genus          = FOCUS_CANDELA;
    }
    si (a->foculus_adest)
    {
        memcpy(fontes[n].locus, a->foculus, magnitudo(
            fontes[n].locus));
        fontes[n].locus[I]       += FLAMMAE_ALTUM;
        fontes[n].lux[ZEPHYRUM]  = 7.0f;
        fontes[n].lux[I]         = 3.1f;
        fontes[n].lux[II]        = 0.85f;
        fontes[n].radius         = FOCULI_RADIUS;
        fontes[n].semidiametrum  = 0.2f;
        fontes[n].genus          = FOCUS_IGNIS;
        fontes[n].mobilis        = VERUM;
        n++;
    }
    (vacuum)lumen_campi_fontes_ponere(a->campi, fontes, n);
}

interior f32
_quadratum (
    constans f32* a,
    constans f32* b)
{
    f32 x = a[ZEPHYRUM] - b[ZEPHYRUM];
    f32 y = a[I] - b[I];
    f32 z = a[II] - b[II];

    redde x * x + y * y + z * z;
}

interior vacuum
_ianuam_legere (
       constans OppidumLocus* locus,
    constans OppidumConclave* q,
                         f32* p)
{
    oppidum_retis_locus(locus, q->x, q->y, q->z, p);
}

i32
ambulator_lumina_vicum_ponere (
             AmbulatorLumina* a,
       constans OppidumLocus* locus,
    constans OppidumConclave* ianuae,
                         s32  ianuarum)
{
    s32 optima   = -I;
    s32 plurimae = ZEPHYRUM;
    f32 medium[III];
    f32 p[III];
    s32 k;
    s32 j;

    si (!a || !a->campi || !locus || !ianuae || ianuarum <= ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < ianuarum; k++)
    {
        s32 n = ZEPHYRUM;

        _ianuam_legere(locus, &ianuae[k], medium);
        per (j = ZEPHYRUM; j < ianuarum; j++)
        {
            _ianuam_legere(locus, &ianuae[j], p);
            n += _quadratum(p, medium) < VICUS_RADIUS * VICUS_RADIUS
                ? I : ZEPHYRUM;
        }
        si (n > plurimae)
        {
            plurimae  = n;
            optima    = k;
        }
    }
    a->lucernarum = ZEPHYRUM;
    _ianuam_legere(locus, &ianuae[optima], medium);
    per (k = ZEPHYRUM; k < ianuarum
        && a->lucernarum < AMBULATOR_LUCERNAE_MAXIMAE; k++)
    {
        AmbulatorLucerna* l = &a->lucernae[a->lucernarum];
                     f32  x = (f32)ianuae[k].d_x
                         / (f32)OPPIDUM_RETIS_DIRECTIO;
                     f32  z = (f32)ianuae[k].d_z
                         / (f32)OPPIDUM_RETIS_DIRECTIO;
                     b32  prope = FALSUM;
                     i32  i;

        _ianuam_legere(locus, &ianuae[k], p);
        si (_quadratum(p, medium) >= VICUS_RADIUS * VICUS_RADIUS)
        {
            perge;
        }
        l->locus[ZEPHYRUM]  = p[ZEPHYRUM] + z * LATUS + x * FORAS;
        l->locus[I]         = p[I] + SURSUM;
        l->locus[II]        = p[II] - x * LATUS + z * FORAS;
        l->angulus          = (f32)atan2((f64)x, (f64)z);
        per (i = ZEPHYRUM; i < a->lucernarum; i++)
        {
            prope = prope || _quadratum(a->lucernae[i].locus, l->locus)
                < LUCERNAE_INTER * LUCERNAE_INTER;
        }
        a->lucernarum += prope ? ZEPHYRUM : I;
    }
    _fontes_renovare(a);
    redde a->lucernarum;
}

vacuum
ambulator_lumina_foculum_ponere (
    AmbulatorLumina* a,
                f32  x,
                f32  y,
                f32  z)
{
    si (!a || !a->campi)
    {
        redde;
    }
    a->foculus[ZEPHYRUM]  = x;
    a->foculus[I]         = y;
    a->foculus[II]        = z;
    a->foculus_adest      = VERUM;
    _fontes_renovare(a);
}

vacuum
ambulator_lumina_locare (
    AmbulatorLumina* a,
                f32  elevatio,
                f64  tempus,
      StatuaLocatae* index)
{
    i32 ardet;
    i32 k;

    si (!a || !a->campi || !index)
    {
        redde;
    }
    a->nox     = lumen_campi_nox(elevatio);
    a->tempus  = tempus;
    ardet      = a->nox > ARDET ? I : ZEPHYRUM;
    per (k = ZEPHYRUM; k < a->lucernarum; k++)
    {
        constans AmbulatorLucerna* l = &a->lucernae[k];

        forma_locanda_addere(index, &a->lucerna[ardet],
            l->locus[ZEPHYRUM], l->locus[I], l->locus[II], l->angulus);
    }
    si (a->foculus_adest)
    {
        forma_locanda_addere(index, &a->focus, a->foculus[ZEPHYRUM],
            a->foculus[I], a->foculus[II], 0.0f);
        si (ardet)
        {
            i32 forma = (i32)fmod(tempus * FLAMMAE_PER_SECUNDAM,
                (f64)AMBULATOR_FLAMMAE);

            forma_locanda_addere(index, &a->flammae[forma],
                a->foculus[ZEPHYRUM], a->foculus[I], a->foculus[II],
                (f32)fmod(tempus * 1.7, 6.2831853));
        }
    }
}

vacuum
ambulator_lumina_accendere (
         AmbulatorLumina* a,
    constans LumenSeries* series,
                     i32  serierum,
            constans f32* caput,
        StatuaPictrixLux* lux)
{
    si (a && a->campi)
    {
        (vacuum)lumen_campi_accendere(a->campi, series, serierum, caput,
            a->nox, a->tempus, lux);
    }
}
