/* ambulator_lumina.c - vide ambulator_lumina.h */

#include "ambulator_lumina.h"
#include "fixus.h"
#include "focus_electio.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define FORAS          ((f32)OPPIDUM_LUCERNAE_FORAS \
    / (f32)OPPIDUM_UNITAS)
#define VITRUM_LATUM   0.85f
#define VITRUM_ANTE    0.085f    /* ante tabulam foraminis */
#define LUCERNAE_RADIUS 9.0f
#define FOCULI_RADIUS  17.0f
#define FLAMMAE_ALTUM  0.75f     /* medium lucis foculi */
#define FLAMMAE_PER_SECUNDAM 9.0
#define ARDET          0.05f
#define IGNIS_RADIUS   8.0f      /* furni et fornacis */
#define IGNIS_SCALA    0.34f     /* flammae foculi in ore furni */
#define ORIS_ALTUM     0.3f      /* focus oris infra medium lucis */
/* HALO: prope tenuis, procul lucernam ipsam supplet */
#define HALO_RADIUS    0.15f
#define HALO_PROPE     0.22f
#define HALO_PROCUL    1.5f
#define HALO_AB        18.0f
#define HALO_AD        75.0f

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

/* lux propria, sine umbra; et procul pingitur, ut domus ipsae
 * (StatuaMateria.ubique), et cum eis oculo cedit */
interior vacuum
_materias_parare (
    FormaLocanda* forma,
             b32  emissiva)
{
    i32 k;

    per (k = ZEPHYRUM; k < forma->statua->materiarum; k++)
    {
        StatuaMateria* m = &forma->statua->materiae[k];

        m->sine_umbra  = VERUM;
        m->ubique      = VERUM;
        m->cedens      = VERUM;
        m->parva       = VERUM;
        m->emissiva    = emissiva;
    }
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
    _materias_parare(forma, FALSUM);
    forma->statua->materiae[vitrum].emissiva = accensa;
    redde VERUM;
}

/* vitrum ardens supra lucernam quam taberna ipsa habet */
interior b32
_vitrum_struere (
         Piscina* piscina,
    FormaLocanda* forma)
{
    StatuaStructor* s = statua_structor_creare(piscina);

    si (!s)
    {
        redde FALSUM;
    }
    _capsa(s, _color(s, 255.0f, 196.0f, 104.0f), 0.0f, 0.0f, 0.13f,
        0.216f, 0.13f);
    si (!forma_locanda_finire(piscina, s, forma))
    {
        redde FALSUM;
    }
    _materias_parare(forma, VERUM);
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
    rubra = _color(s, 255.0f, 122.0f, 36.0f);
    flava = _color(s, 255.0f, 214.0f, 110.0f);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 t     = (f32)k * 1.0471976f + (f32)index * 0.7f;
        f32 altum = 0.62f + 0.36f * (f32)sin((f64)(k * 5u + index
            * 11u));
        f32 r = k == ZEPHYRUM ? 0.0f : 0.17f;
        f32 x = r * (f32)cos((f64)t);
        f32 z = r * (f32)sin((f64)t);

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
    _materias_parare(forma, VERUM);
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
        && _vitrum_struere(piscina, &a->vitrum)
        && _focum_struere(piscina, a);
    per (k = ZEPHYRUM; k < AMBULATOR_FLAMMAE && bene; k++)
    {
        bene = _flammam_struere(piscina, k, &a->flammae[k]);
        a->flammulae[k] = a->flammae[k];
        a->flammulae[k].scala = IGNIS_SCALA;
    }
    si (!bene)
    {
        ambulator_lumina_claudere(a);
        redde FALSUM;
    }
    ambulator_lumina_gradum_ponere(a, gradus);
    redde VERUM;
}

vacuum
ambulator_lumina_gradum_ponere (
    AmbulatorLumina* a,
                i32  gradus)
{
    si (!a || !a->campi)
    {
        redde;
    }
    a->gradus = gradus;
    lumen_campi_gradum_ponere(a->campi, gradus > AMBULATOR_LUMINA_RES
        ? gradus - AMBULATOR_LUMINA_RES : LUMEN_CAMPI_NULLUM);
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
_foculum_lucere (
       LumenFons* f,
    constans f32* locus)
{
    memcpy(f->locus, locus, magnitudo(f->locus));
    f->locus[I]       += FLAMMAE_ALTUM;
    f->lux[ZEPHYRUM]  = 7.0f;
    f->lux[I]         = 3.1f;
    f->lux[II]        = 0.85f;
    f->radius         = FOCULI_RADIUS;
    f->semidiametrum  = 0.2f;
    f->genus          = FOCUS_IGNIS;
    f->mobilis        = VERUM;
}

interior vacuum
_fontes_renovare (
    AmbulatorLumina* a)
{
    LumenFons fontes[AMBULATOR_LUCERNAE_MAXIMAE + I
              + AMBULATOR_FOCULI];
          i32 n = ZEPHYRUM;
          i32 k;

    memset(fontes, ZEPHYRUM, magnitudo(fontes));
    per (k = ZEPHYRUM; k < a->lucernarum; k++, n++)
    {
        constans AmbulatorLucerna* l = &a->lucernae[k];
                              b32  ignis = l->genus
                                  == OPPIDUM_LUMEN_FURNUS
                                  || l->genus == OPPIDUM_LUMEN_FORNAX;

        memcpy(fontes[n].locus, l->locus, magnitudo(fontes[n].locus));
        fontes[n].lux[ZEPHYRUM]  = ignis ? 3.4f : 2.6f;
        fontes[n].lux[I]         = ignis ? 1.35f : 1.45f;
        fontes[n].lux[II]        = ignis ? 0.35f : 0.55f;
        fontes[n].radius         = ignis ? IGNIS_RADIUS
            : LUCERNAE_RADIUS;
        fontes[n].semidiametrum  = ignis ? 0.16f : 0.07f;
        fontes[n].genus          = ignis ? FOCUS_IGNIS : FOCUS_CANDELA;
        fontes[n].mora           = l->mora;
    }
    si (a->foculus_adest)
    {
        _foculum_lucere(&fontes[n++], a->foculus);
    }
    per (k = ZEPHYRUM; k < a->foculorum; k++)
    {
        _foculum_lucere(&fontes[n++], a->foculi[k]);
    }
    (vacuum)lumen_campi_fontes_ponere(a->campi, fontes, n);
}

/* VITRA: grex quisque statua una totius oppidi, in mundo ipso structa.
 * Quattuor partes: inter eas foramen atrum ut crux fenestrae manet */
interior b32
_vitra_struere (
          AmbulatorLumina* a,
                  Piscina* piscina,
    constans OppidumLocus* locus)
{
     OppidumVitrum* vitra = (OppidumVitrum*)piscina_allocare(piscina,
         OPPIDUM_VITRA_MAXIMA * magnitudo(OppidumVitrum));
    StatuaStructor* s[OPPIDUM_VITRORUM_GREGES];
               s32  materiae[OPPIDUM_VITRORUM_GREGES];
               s32  numerus;
               s32  k;

    si (!vitra)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < OPPIDUM_VITRORUM_GREGES; k++)
    {
        s[k] = statua_structor_creare(piscina);
        si (!s[k])
        {
            redde FALSUM;
        }
        /* candela rubrior, lucerna clarior */
        materiae[k] = _color(s[k], 255.0f, 158.0f + 9.0f * (f32)(k
            % V), 66.0f + 10.0f * (f32)(k % V));
    }
    numerus = oppidum_vitra_legere(locus->oppidum, vitra,
        OPPIDUM_VITRA_MAXIMA);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans OppidumVitrum* v = &vitra[k];
                           f32  p[III];
                           f32  ante[III];
                           f32  n_x;
                           f32  n_z;
                           f32  altum = (f32)v->altitudo
                               / (f32)OPPIDUM_UNITAS;
                           i32 j;

        oppidum_retis_locus(locus, v->x, v->imum, v->z, p);
        oppidum_retis_locus(locus, v->x + v->d_x, v->imum, v->z
            + v->d_z, ante);
        n_x  = (ante[ZEPHYRUM] - p[ZEPHYRUM]) * (f32)OPPIDUM_UNITAS
            / (f32)OPPIDUM_LUMINIS_DIRECTIO;
        n_z  = (ante[II] - p[II]) * (f32)OPPIDUM_UNITAS
            / (f32)OPPIDUM_LUMINIS_DIRECTIO;
        per (j = ZEPHYRUM; j < IV; j++)
        {
                           f32 t0 = j & I ? 0.03f : 0.05f - 0.5f
                               * VITRUM_LATUM;
                           f32 t1 = j & I ? 0.5f * VITRUM_LATUM - 0.05f
                               : -0.03f;
                           f32 y0 = p[I] + (j & II ? altum * 0.55f
                               + 0.03f : 0.05f);
                           f32 y1 = p[I] + (j & II ? altum - 0.05f
                               : altum * 0.55f - 0.03f);
                           f32 x = p[ZEPHYRUM] + n_x * VITRUM_ANTE;
                           f32 z = p[II] + n_z * VITRUM_ANTE;
            StereometriaVector q[IV];
            StereometriaVector intus = stereometria_vector(x - n_x,
                (y0 + y1) * 0.5f, z - n_z);

            q[ZEPHYRUM]  = stereometria_vector(x + n_z * t0, y0, z - n_x
                * t0);
            q[I]         = stereometria_vector(x + n_z * t1, y0, z - n_x
                * t1);
            q[II]        = stereometria_vector(x + n_z * t1, y1, z - n_x
                * t1);
            q[III]       = stereometria_vector(x + n_z * t0, y1, z - n_x
                * t0);
            statua_structor_triangulum(s[v->grex], materiae[v->grex],
                q[ZEPHYRUM], q[I], q[II], intus, NIHIL);
            statua_structor_triangulum(s[v->grex], materiae[v->grex],
                q[ZEPHYRUM], q[II], q[III], intus, NIHIL);
        }
    }
    a->vitrorum = numerus;
    per (k = ZEPHYRUM; k < OPPIDUM_VITRORUM_GREGES; k++)
    {
        a->vitra_adsunt[k] = statua_structor_triangula(s[k]) > ZEPHYRUM
            && forma_locanda_finire(piscina, s[k], &a->vitra[k]);
        si (a->vitra_adsunt[k])
        {
            _materias_parare(&a->vitra[k], VERUM);
        }
    }
    redde VERUM;
}

i32
ambulator_lumina_oppidum_ponere (
          AmbulatorLumina* a,
                  Piscina* piscina,
    constans OppidumLocus* locus,
    constans OppidumMunia* munia)
{
    OppidumLumen lumina[OPPIDUM_LUMINA_MAXIMA];
             s32 numerus;
             s32 k;

    si (!a || !a->campi || !piscina || !locus || !locus->oppidum)
    {
        redde ZEPHYRUM;
    }
    a->munia  = munia;
    numerus   = oppidum_lumina_legere(locus->oppidum, munia, lumina,
        OPPIDUM_LUMINA_MAXIMA);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans OppidumLumen* q = &lumina[k];
             AmbulatorLucerna* l = &a->lucernae[k];
                          f32  foras[III];

        oppidum_retis_locus(locus, q->x, q->y, q->z, l->locus);
        oppidum_retis_locus(locus, q->x + q->d_x, q->y, q->z + q->d_z,
            foras);
        l->angulus  = (f32)atan2((f64)(foras[ZEPHYRUM]
            - l->locus[ZEPHYRUM]), (f64)(foras[II] - l->locus[II]));
        l->genus  = q->genus;
        l->sedes  = q->locus;
        l->vis    = 1.0f;
        l->mora     = (f32)fixus_fortuitum((i32)k, 7u,
            locus->oppidum->praecepta.semen) / (f32)FIXUS_UNUM;
    }
    a->lucernarum = (i32)numerus;
    (vacuum)_vitra_struere(a, piscina, locus);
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
ambulator_lumina_foculos_ponere (
    AmbulatorLumina* a,
       constans f32  loci[][III],
                i32  numerus)
{
    si (!a || !a->campi || (numerus > ZEPHYRUM && !loci))
    {
        redde;
    }
    numerus = numerus < AMBULATOR_FOCULI ? numerus : AMBULATOR_FOCULI;
    si (   numerus == a->foculorum
        && (   numerus == ZEPHYRUM
            || memcmp(a->foculi, loci, numerus
                   * magnitudo(a->foculi[ZEPHYRUM])) == ZEPHYRUM))
    {
        redde;
    }
    si (numerus > ZEPHYRUM)
    {
        memcpy(a->foculi, loci, numerus
            * magnitudo(a->foculi[ZEPHYRUM]));
    }
    a->foculorum = numerus;
    _fontes_renovare(a);
}

vacuum
ambulator_lumina_locare (
    AmbulatorLumina* a,
                f32  elevatio,
                s32  minuta,
                f64  tempus,
      StatuaLocatae* index)
{
    i32 forma = (i32)fmod(tempus * FLAMMAE_PER_SECUNDAM,
        (f64)AMBULATOR_FLAMMAE);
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
        AmbulatorLucerna* l = &a->lucernae[k];
                     i32  accensa = lumen_campi_fontis_nox(a->nox,
                         l->mora) > ARDET ? I : ZEPHYRUM;

        commutatio (l->genus)
        {
            casus OPPIDUM_LUMEN_TABERNAE:
                si (accensa)
                {
                    forma_locanda_addere(index, &a->vitrum,
                        l->locus[ZEPHYRUM], l->locus[I], l->locus[II],
                        l->angulus);
                }
                frange;
            casus OPPIDUM_LUMEN_FURNUS:
            casus OPPIDUM_LUMEN_FORNAX:
                /* ut fumus eius: et interdiu flamma in ore est */
                l->vis = (f32)munia_ignis(
                    &a->munia->munia->loci[l->sedes], minuta)
                    / (f32)MUNIA_VIS;
                lumen_campi_vim_ponere(a->campi, k, l->vis);
                si (l->vis > ARDET)
                {
                    f32 x = (f32)sin((f64)l->angulus);
                    f32 z = (f32)cos((f64)l->angulus);

                    forma_locanda_addere(index, &a->flammulae[(forma
                        + k) % AMBULATOR_FLAMMAE], l->locus[ZEPHYRUM]
                        - x * 0.35f, l->locus[I] - ORIS_ALTUM,
                        l->locus[II] - z * 0.35f, l->angulus);
                }
                frange;
            ordinarius:
                forma_locanda_addere(index, &a->lucerna[accensa],
                    l->locus[ZEPHYRUM], l->locus[I], l->locus[II],
                    l->angulus);
                frange;
        }
    }
    per (k = ZEPHYRUM; k < OPPIDUM_VITRORUM_GREGES; k++)
    {
        si (   a->vitra_adsunt[k]
            && oppidum_vitrum_lucet((s32)k, minuta)
            && lumen_campi_fontis_nox(a->nox,
                   (f32)oppidum_vitrorum_mora((s32)k)
                       / (f32)FIXUS_UNUM) > ARDET)
        {
            forma_locanda_addere(index, &a->vitra[k], 0.0f, 0.0f, 0.0f,
                0.0f);
        }
    }
    si (a->foculus_adest)
    {
        forma_locanda_addere(index, &a->focus, a->foculus[ZEPHYRUM],
            a->foculus[I], a->foculus[II], 0.0f);
        si (ardet)
        {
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

/* halo unus: prope tenuis, procul lucernam ipsam supplet */
interior vacuum
_halo_addere (
    StatuaScintilla* q,
       constans f32* caput,
                f32  locus_x,
                f32  locus_y,
                f32  locus_z,
                f32  vis)
{
    f32 x = locus_x - caput[ZEPHYRUM];
    f32 z = locus_z - caput[II];
    f32 t = ((f32)sqrt((f64)(x * x + z * z)) - HALO_AB)
        / (HALO_AD - HALO_AB);

    t    = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    vis  *= HALO_PROPE + (HALO_PROCUL - HALO_PROPE) * t;
    memset(q, ZEPHYRUM, magnitudo(*q));
    q->x              = locus_x;
    q->y              = locus_y;
    q->z              = locus_z;
    q->radius         = HALO_RADIUS;
    q->lux[ZEPHYRUM]  = 2.6f * vis;
    q->lux[I]         = 1.35f * vis;
    q->lux[II]        = 0.45f * vis;
}

i32
ambulator_lumina_scintillas (
    constans AmbulatorLumina* a,
                constans f32* caput,
             StatuaScintilla* series,
                         i32  numerus,
                         i32  maximum)
{
    i32 k;

    si (!a || !a->campi || !caput || !series)
    {
        redde numerus;
    }
    per (k = ZEPHYRUM; k < a->lucernarum && numerus < maximum; k++)
    {
        constans AmbulatorLucerna* l = &a->lucernae[k];
                              f32  vis =
                                  l->vis * lumen_campi_fontis_nox(
                                  a->nox, l->mora);

        si (vis > 0.0f)
        {
            _halo_addere(&series[numerus++], caput, l->locus[ZEPHYRUM],
                l->locus[I] - (l->genus == OPPIDUM_LUMEN_LUCERNA
                    ? 0.15f : 0.0f), l->locus[II], vis);
        }
    }
    per (k = ZEPHYRUM; k < a->foculorum && numerus < maximum
        && a->nox > 0.0f; k++)
    {
        _halo_addere(&series[numerus++], caput, a->foculi[k][ZEPHYRUM],
            a->foculi[k][I] + 0.45f, a->foculi[k][II], a->nox);
    }
    redde numerus;
}
