/* incola_instrumenta.c - vide incola_instrumenta.h
 *
 * Mensurae in unitatibus corporis (SCALA in mundum), ut in incola.c:
 * granum texturae idem est. Origo in manu quae tenet, sursum +y;
 * massa et funis a pedibus incolae. */

#include "incola_instrumenta.h"
#include "incola_fabrica.h"
#include "incola_motus.h"
#include <math.h>
#include <string.h>

#define SCALA       0.507f
#define GRADUS      (STEREOMETRIA_PI / 180.0f)
#define ANSAE       IX
/* a manu sinistra ad medium oneris quod ante pectus est */
#define ONERIS_X    (-0.17f / SCALA)
#define TROCHLEA_Y  2.55f

nomen enumeratio {
    P_ASSERES = ZEPHYRUM, P_FERRUM, P_AQUA, P_UMBRA, P_VIMEN, P_PANIS,
    P_SACCUS, P_CORTEX, P_LIGNUM, P_MASSA, P_FUNIS
} Pictura;


/* ==================================================
 * Pictor
 * ================================================== */

interior i32
_sors (
    s32 x,
    s32 y,
    i32 semen)
{
    i32 h = (i32)x * 374761393u + (i32)y * 668265263u + semen
        * 2246822519u;

    h  = (h ^ (h >> XIII)) * 1274126177u;
    redde (h ^ (h >> XVI)) & CCLV;
}

interior vacuum
_pingere (
              constans vacuum* ctx,
                          i32  genus,
      constans IncolaTexellum* t,
                           i8* rgb)
{
    hic_manens constans f32 COLORES[][III] = {
        { 142.0f, 100.0f, 62.0f }, { 84.0f, 84.0f, 90.0f },
        { 92.0f, 134.0f, 150.0f }, { 44.0f, 34.0f, 28.0f },
        { 170.0f, 124.0f, 74.0f }, { 178.0f, 118.0f, 66.0f },
        { 204.0f, 184.0f, 146.0f }, { 104.0f, 80.0f, 58.0f },
        { 176.0f, 136.0f, 88.0f }, { 236.0f, 222.0f, 192.0f },
        { 188.0f, 158.0f, 108.0f }
    };
    s32 x    = t->x;
    s32 y    = t->y;
    f32 lux  = 0.94f + 0.12f * (f32)_sors(x, y, genus) / 255.0f;
    i32 k;

    (vacuum)ctx;
    commutatio (genus)
    {
        casus P_ASSERES:
            si ((i32)(x + 4096) % IX == ZEPHYRUM)
            {
                lux *= 0.62f;
            }
            lux *= 0.9f + 0.2f * (f32)_sors((x + 4096) / IX, III, X)
                / 255.0f;
            frange;
        casus P_VIMEN:
            lux = (i32)((x + 4096) / III + y / II) % II ? 1.04f : 0.74f;
            frange;
        casus P_PANIS:
            /* crusta: summum fuscum, incisuris claris */
            lux *= _sors(x / II, y / II, V) < LX ? 0.84f : 1.0f;
            si ((i32)(x + y + 4096) % XI < II && y < t->altitudo / II)
            {
                lux *= 1.22f;
            }
            frange;
        casus P_SACCUS:
            lux *= (i32)(x + y + 4096) % II ? 0.95f : 1.03f;
            frange;
        casus P_CORTEX:
            lux *= _sors(x, y / V, VII) < XC ? 0.74f : 1.0f;
            frange;
        casus P_LIGNUM:
            lux *= _sors(x, y / VII, VII) < LXX ? 0.88f : 1.0f;
            frange;
        casus P_FUNIS:
            lux *= (i32)(x + y + 4096) % IV < II ? 0.80f : 1.06f;
            frange;
        ordinarius:
            frange;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 v = COLORES[genus][k] * lux;

        rgb[k] = (i8)(v > 255.0f ? 255.0f : v);
    }
}


/* ==================================================
 * Formae
 * ================================================== */

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior IncolaAnulus
_anulus (
    f32 x,
    f32 y,
    f32 z,
    f32 radius_x,
    f32 radius_z)
{
    IncolaAnulus a;

    a.centrum  = _v(x, y, z);
    a.u        = _v(radius_x, 0.0f, 0.0f);
    a.v        = _v(0.0f, 0.0f, radius_z);
    a.dentes   = 0.0f;
    redde a;
}

interior vacuum
_anulos (
                 IncolaFabrica* f,
                           i32  genus,
         constans IncolaAnulus* a,
                           i32  numerus,
                           i32  latera)
{
    incola_fabrica_anulos(f, ZEPHYRUM, genus, a, numerus, latera,
        -180.0f, 180.0f, NIHIL);
}

/* semicirculus supra manum prehensus: summum in origine */
interior vacuum
_ansa (
    IncolaFabrica* f,
              i32  genus,
              f32  radius,
              f32  crassitudo)
{
    IncolaAnulus a[ANSAE];
             i32 k;

    per (k = ZEPHYRUM; k < ANSAE; k++)
    {
        f32 g = STEREOMETRIA_PI * (f32)k / (f32)(ANSAE - I);
        f32 c = (f32)cos((f64)g);
        f32 s = (f32)sin((f64)g);

        a[k].centrum  = _v(radius * c, radius * (s - 1.0f), 0.0f);
        a[k].u        = _v(crassitudo * c, crassitudo * s, 0.0f);
        a[k].v        = _v(0.0f, 0.0f, crassitudo);
        a[k].dentes   = 0.0f;
    }
    _anulos(f, genus, a, ANSAE, V);
}

/* vas ab imo ad oram, deinde summum @plenum infra oram */
interior vacuum
_vas (
    IncolaFabrica* f,
              i32  genus,
              i32  summum,
              f32  ora,
              f32  imum,
              f32  radius_fundi,
              f32  radius_orae)
{
    IncolaAnulus a[V];

    a[ZEPHYRUM] = _anulus(0.0f, imum, 0.0f, 0.0f, 0.0f);
    a[I] = _anulus(0.0f, imum, 0.0f, radius_fundi,
        radius_fundi);
    a[II]        = _anulus(0.0f, (imum + ora) * 0.5f, 0.0f,
        (radius_fundi
        + radius_orae) * 0.51f, (radius_fundi + radius_orae) * 0.51f);
    a[III]       = _anulus(0.0f, ora, 0.0f, radius_orae, radius_orae);
    a[IV]        = _anulus(0.0f, ora, 0.0f, radius_orae - 0.035f,
        radius_orae - 0.035f);
    _anulos(f, genus, a, V, XII);
    a[ZEPHYRUM]  = _anulus(0.0f, ora, 0.0f, radius_orae - 0.035f,
        radius_orae - 0.035f);
    a[I]         = _anulus(0.0f, ora - 0.05f, 0.0f, radius_orae
        - 0.040f, radius_orae - 0.040f);
    a[II]        = _anulus(0.0f, ora - 0.05f, 0.0f, 0.0f, 0.0f);
    /* sursum spectat: centra infra ponuntur */
    a[ZEPHYRUM].centrum.y -= 0.001f;
    _anulos(f, summum, a + I, II, XII);
}

interior vacuum
_circulum_ferreum (
    IncolaFabrica* f,
              f32  y,
              f32  radius)
{
    IncolaAnulus a[II];

    a[ZEPHYRUM]  = _anulus(0.0f, y, 0.0f, radius, radius);
    a[I]         = _anulus(0.0f, y + 0.06f, 0.0f, radius + 0.006f,
        radius + 0.006f);
    _anulos(f, P_FERRUM, a, II, XII);
}

interior vacuum
_panem (
    IncolaFabrica* f,
              f32  x,
              f32  y,
              f32  z,
              f32  longitudo,
              f32  gyrus)
{
    f32 c = (f32)cos((f64)gyrus);
    f32 s = (f32)sin((f64)gyrus);

    incola_fabrica_globum(f, ZEPHYRUM, P_PANIS, _v(x, y, z),
        _v(longitudo * c, 0.0f, longitudo * s), _v(0.0f, 0.12f, 0.0f),
        _v(-0.15f * s, 0.0f, 0.15f * c), VIII, NIHIL);
}

interior vacuum
_saccum (
    IncolaFabrica* f)
{
    hic_manens constans f32 FORMA[X][III] = {
        /* y, radius x, radius z */
        { -0.42f, 0.0f, 0.0f }, { -0.41f, 0.38f, 0.24f },
        { -0.24f, 0.48f, 0.33f }, { 0.12f, 0.47f, 0.33f },
        { 0.46f, 0.41f, 0.28f }, { 0.64f, 0.23f, 0.18f },
        { 0.70f, 0.11f, 0.10f }, { 0.78f, 0.20f, 0.16f },
        { 0.86f, 0.25f, 0.20f }, { 0.82f, 0.0f, 0.0f }
    };
    IncolaAnulus a[X];
             i32 k;

    per (k = ZEPHYRUM; k < X; k++)
    {
        a[k] = _anulus(ONERIS_X, FORMA[k][ZEPHYRUM], 0.10f, FORMA[k][I],
            FORMA[k][II]);
    }
    a[VII].dentes   = 0.10f;
    a[VIII].dentes  = 0.16f;
    _anulos(f, P_SACCUS, a, X, XII);
}

/* cylindrus inter duo puncta, axes sectionis dati */
interior vacuum
_baculum (
          IncolaFabrica* f,
                    i32  genus,
     StereometriaVector  a,
     StereometriaVector  b,
     StereometriaVector  u,
     StereometriaVector  v,
                    i32  latera)
{
    IncolaAnulus r[IV];
             i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        b32 finis = k == ZEPHYRUM || k == III;

        r[k].centrum  = k < II ? a : b;
        r[k].u        = stereometria_scalare(u, finis ? 0.0f : 1.0f);
        r[k].v        = stereometria_scalare(v, finis ? 0.0f : 1.0f);
        r[k].dentes   = 0.0f;
    }
    _anulos(f, genus, r, IV, latera);
}

interior vacuum
_fascem (
    IncolaFabrica* f)
{
    hic_manens constans f32 LOCI[VII][II] = {
        { 0.0f, 0.0f }, { 0.12f, 0.02f }, { -0.12f, 0.01f },
        { 0.06f, 0.11f }, { -0.07f, 0.11f }, { 0.06f, -0.10f },
        { -0.06f, -0.11f }
    };
    i32 k;

    per (k = ZEPHYRUM; k < VII; k++)
    {
        f32 z = 0.10f + LOCI[k][ZEPHYRUM];
        f32 y = 0.12f + LOCI[k][I];
        f32 l = 0.62f + 0.05f * (f32)(k % III);

        _baculum(f, P_CORTEX, _v(ONERIS_X - l, y, z), _v(ONERIS_X + l
            - 0.06f, y + 0.02f, z), _v(0.0f, 0.062f, 0.0f), _v(0.0f,
                0.0f, 0.062f), VI);
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 x = ONERIS_X + (k ? 0.26f : -0.26f);

        _baculum(f, P_FUNIS, _v(x - 0.03f, 0.12f, 0.10f), _v(x + 0.03f,
            0.12f, 0.10f), _v(0.0f, 0.195f, 0.0f), _v(0.0f, 0.0f,
                0.205f), X);
    }
}

interior vacuum
_palam (
    IncolaFabrica* f)
{
    _baculum(f, P_LIGNUM, _v(0.0f, 0.0f, -0.75f), _v(0.0f, 0.0f, 1.35f),
        _v(0.032f, 0.0f, 0.0f), _v(0.0f, 0.032f, 0.0f), VI);
    incola_fabrica_capsam(f, ZEPHYRUM, P_LIGNUM, P_LIGNUM, _v(0.0f,
        0.0f, 1.62f), _v(0.24f, 0.0f, 0.0f), _v(0.0f, 0.016f, 0.0f),
        _v(0.0f, 0.0f, 0.30f));
    _panem(f, 0.0f, 0.12f, 1.64f, 0.18f, 0.4f);
}

interior StereometriaVector
_mundi (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_scalare(_v(x, y, z), 1.0f / SCALA);
}

/* pars tensa ad trochleam, cauda ad terram, spirae in terra */
interior vacuum
_funem (
    IncolaFabrica* f)
{
    StereometriaVector u = _v(0.040f, 0.0f, 0.0f);
    StereometriaVector v = _v(0.0f, 0.0f, 0.040f);
          IncolaAnulus a[XIII];
                   i32 k;

    _baculum(f, P_FUNIS, _mundi(0.0f, INCOLAE_FUNIS_IMUM - 0.04f,
        INCOLAE_FUNIS_Z(INCOLAE_FUNIS_IMUM - 0.04f)), _mundi(0.0f,
            TROCHLEA_Y, INCOLAE_FUNIS_Z(TROCHLEA_Y)), u, v, V);
    _baculum(f, P_FUNIS, _mundi(0.02f, 0.02f, 0.33f), _mundi(0.0f,
        INCOLAE_FUNIS_IMUM - 0.03f, INCOLAE_FUNIS_Z(INCOLAE_FUNIS_IMUM
            - 0.03f)), u, v, V);
    per (k = ZEPHYRUM; k < XIII; k++)
    {
        f32 g = 30.0f * GRADUS * (f32)k;
        f32 c = (f32)cos((f64)g);
        f32 s = (f32)sin((f64)g);

        a[k].centrum  = _mundi(0.02f + 0.13f * c, 0.025f, 0.33f + 0.11f
            * s);
        a[k].u       = _v(0.05f * c, 0.0f, 0.05f * s);
        a[k].v       = _v(0.0f, 0.05f, 0.0f);
        a[k].dentes  = 0.0f;
    }
    _anulos(f, P_FUNIS, a, XIII, V);
}

interior vacuum
_struere (
    IncolaFabrica* f,
              s32  genus)
{
    commutatio (genus)
    {
        casus INCOLAE_INSTRUMENTUM_SITULA:
        casus INCOLAE_INSTRUMENTUM_SITULA_PLENA:
            _ansa(f, P_FERRUM, 0.27f, 0.018f);
            _vas(f, P_ASSERES, genus
                == (s32)INCOLAE_INSTRUMENTUM_SITULA ? P_UMBRA : P_AQUA,
                -0.27f, -0.78f, 0.22f, 0.285f);
            _circulum_ferreum(f, -0.70f, 0.238f);
            _circulum_ferreum(f, -0.40f, 0.278f);
            frange;
        casus INCOLAE_INSTRUMENTUM_CORBIS:
        casus INCOLAE_INSTRUMENTUM_CORBIS_PLENA:
            _ansa(f, P_VIMEN, 0.30f, 0.030f);
            _vas(f, P_VIMEN, P_UMBRA, -0.30f, -0.64f, 0.24f, 0.32f);
            si (genus == (s32)INCOLAE_INSTRUMENTUM_CORBIS_PLENA)
            {
                _panem(f, -0.10f, -0.27f, -0.06f, 0.19f, 0.5f);
                _panem(f, 0.11f, -0.25f, 0.03f, 0.19f, 1.9f);
                _panem(f, -0.03f, -0.20f, 0.13f, 0.18f, -0.2f);
            }
            frange;
        casus INCOLAE_INSTRUMENTUM_SACCUS:
            _saccum(f);
            frange;
        casus INCOLAE_INSTRUMENTUM_FASCIS:
            _fascem(f);
            frange;
        casus INCOLAE_INSTRUMENTUM_PALA:
            _palam(f);
            frange;
        casus INCOLAE_INSTRUMENTUM_PANIS:
            _panem(f, 0.0f, 0.08f, 0.10f, 0.23f, 0.3f);
            frange;
        casus INCOLAE_INSTRUMENTUM_MASSA:
            incola_fabrica_globum(f, ZEPHYRUM, P_MASSA, _mundi(0.0f,
                INCOLAE_MENSAE_ALTITUDO + 0.05f, 0.46f), _v(0.34f, 0.0f,
                    0.0f), _v(0.0f, 0.15f, 0.0f), _v(0.0f, 0.0f, 0.25f),
                        X, NIHIL);
            frange;
        ordinarius:
            _funem(f);
            frange;
    }
}


/* ==================================================
 * Exposita
 * ================================================== */

IncolaInstrumenta*
incola_instrumenta_creare (
    Piscina* piscina)
{
    IncolaInstrumenta* i = (IncolaInstrumenta*)
        piscina_allocare_ordinatum(piscina, magnitudo(*i), XVI);
                  s32 k;

    si (!i)
    {
        redde NIHIL;
    }
    memset(i, ZEPHYRUM, magnitudo(*i));
    i->matrix = stereometria_identitas();
    per (k = I; k < (s32)INCOLAE_INSTRUMENTORUM; k++)
    {
        IncolaFabrica* f = incola_fabrica_parvam_creare(piscina,
            _pingere, NIHIL);

        si (!f)
        {
            redde NIHIL;
        }
        (vacuum)incola_fabrica_articulus(f, "res", -I, _v(0.0f, 0.0f,
            0.0f), stereometria_quaternio_identitas());
        _struere(f, k);
        i->statuae[k] = incola_fabrica_finire(f, SCALA);
        si (!i->statuae[k])
        {
            redde NIHIL;
        }
    }
    redde i;
}

/* @matrix: articuli, NIHIL: pedes incolae */
interior i32
_addere (
      constans IncolaInstrumenta* i,
                   StatuaLocatae* index,
     constans StereometriaMatrix* locatio,
     constans StereometriaMatrix* matrix,
              StereometriaMatrix  situs,
                             s32  genus)
{
    StatuaLocata l;

    si (genus <= ZEPHYRUM || genus >= (s32)INCOLAE_INSTRUMENTORUM)
    {
        redde ZEPHYRUM;
    }
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = i->statuae[genus];
    l.matrices  = &i->matrix;
    l.locatio   = stereometria_multiplicare(*locatio, matrix
        ? stereometria_multiplicare(*matrix, situs) : situs);
    redde statua_locatae_addere(index, &l) ? I : ZEPHYRUM;
}

i32
incola_instrumenta_locare (
      constans IncolaInstrumenta* i,
                   StatuaLocatae* index,
     constans StereometriaMatrix* matrices,
     constans StereometriaMatrix* locatio,
                             s32  opus,
                             s32  res,
                             f32  tempus)
{
             StereometriaMatrix  quies = stereometria_identitas();
    constans StereometriaMatrix* sinistra;
    constans StereometriaMatrix* dextra;
                            i32  n = ZEPHYRUM;

    si (!i || !index || !matrices || !locatio)
    {
        redde ZEPHYRUM;
    }
    sinistra  = &matrices[INCOLAE_MANUS_SINISTRA];
    dextra    = &matrices[INCOLAE_MANUS_DEXTRA];
    commutatio (opus)
    {
        casus INCOLAE_OPUS_HAURIT:
            n  = _addere(i, index, locatio, NIHIL, quies,
                INCOLAE_INSTRUMENTUM_FUNIS);
            /* situla sua ad latus stat */
            n  += _addere(i, index, locatio, NIHIL,
                stereometria_translatio(_v(-0.48f, 0.78f * SCALA,
                    0.16f)), res);
            frange;
        casus INCOLAE_OPUS_SUBIGIT:
            n = _addere(i, index, locatio, NIHIL, quies,
                INCOLAE_INSTRUMENTUM_MASSA);
            frange;
        casus INCOLAE_OPUS_COQUIT:
            n = _addere(i, index, locatio, dextra, quies,
                INCOLAE_INSTRUMENTUM_PALA);
            frange;
        casus INCOLAE_OPUS_VENDIT:
            n = _addere(i, index, locatio, dextra, quies,
                INCOLAE_INSTRUMENTUM_PANIS);
            frange;
        casus INCOLAE_OPUS_EMIT:
            n        = _addere(i, index, locatio, sinistra, quies, res);
            tempus   -= INCOLAE_EMPTIO_DURATIO * (f32)floor((f64)(tempus
                / INCOLAE_EMPTIO_DURATIO));
            si (tempus > 2.2f && tempus < 3.7f)
            {
                n += _addere(i, index, locatio, dextra, quies,
                    INCOLAE_INSTRUMENTUM_PANIS);
            }
            frange;
        casus INCOLAE_OPUS_PORTAT:
        casus INCOLAE_OPUS_TENET:
            n = _addere(i, index, locatio, dextra, quies, res);
            frange;
        casus INCOLAE_OPUS_GERIT:
        casus INCOLAE_OPUS_SUSTINET:
            n = _addere(i, index, locatio, sinistra, quies, res);
            frange;
        ordinarius:
            frange;
    }
    redde n;
}
