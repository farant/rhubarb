/* harena_saltus_pictura.c - vide harena_saltus_pictura.h */

#include "harena_saltus_pictura.h"
#include "saltator_campus.h"
#include "sors.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI               3.14159265f
#define PALLIA           IV
#define LAPIS            1.5f
#define PROFUNDUM_VISUM  9.0f     /* saxum infra hoc non singulatim */
#define MURI_LATUS       12.0f
#define MURI_Z           (-6.5f)
#define MURI_VARII       II
#define LUCERNAE_Z       (-1.3f)  /* lusor ante eam transit */
#define INCLINATIO       9.0f
#define VISA_ULTRA       26.0f    /* a latere oculi adhuc locatur */

nomen structura {
        constans Statua* statua;
     StereometriaMatrix* matrices;
} Forma;

nomen structura {
    f32 x;
    f32 y;
} Locus;

structura HarenaSaltusPictura {
                  Piscina* piscina;     /* soli huius; NIHIL: nullum */
    constans HarenaSaltus* s;
                    Forma  res[SALTATOR_RES_MAXIMAE];
                    Forma  lucerna_accensa;
                    Forma  muri[MURI_VARII];
                    Locus  prior[SALTATOR_RES_MAXIMAE];
                    Locus  nunc[SALTATOR_RES_MAXIMAE];
                    Locus  oculus_prior;
                    Locus  oculus;
                      f32  recessus_prior;
                      f32  recessus;
                      f32  pars;
                      f32  medium_x;    /* oculus quadri huius */
                      f32  medium_y;
};

/* idem ordo ac harena_hypogeum_pictura.c: glaucum, muscosum,
 * violaceum, rubiginosum */
hic_manens constans f32 COLORES[PALLIA][III] = {
    { 0.62f, 1.0f, 1.0f },
    { 0.85f, 1.05f, 0.55f },
    { 1.0f, 0.72f, 1.25f },
    { 1.45f, 0.78f, 0.55f }
};

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior b32
_finire (
           Piscina* piscina,
    StatuaStructor* s,
             Forma* forma,
               s32  lucens)       /* materia quae ipsa lucet, aut -I */
{
    Statua* statua = statua_structor_finire(s);

    si (!statua)
    {
        redde FALSUM;
    }
    si (lucens >= ZEPHYRUM)
    {
        statua->materiae[lucens].emissiva = VERUM;
    }
    forma->statua    = statua;
    forma->matrices  = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina, statua->nodorum * magnitudo(StereometriaMatrix), VIII);
    si (!forma->matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, forma->matrices);
    redde VERUM;
}

interior s32
_lapis (
    StatuaStructor* s,
               i32  pallium,
               f32  r,
               f32  g,
               f32  b,
               f32  vis)
{
    f32 c[III];
    i32 k;

    c[ZEPHYRUM]  = r * COLORES[pallium][ZEPHYRUM] * vis;
    c[I]         = g * COLORES[pallium][I] * vis;
    c[II]        = b * COLORES[pallium][II] * vis;
    per (k = ZEPHYRUM; k < III; k++)
    {
        c[k] = c[k] > 255.0f ? 255.0f : c[k];
    }
    redde statua_structor_materia(s, c[ZEPHYRUM], c[I], c[II], FALSUM);
}

/* saxum: tesserae in summo, ordines lapidum in fronte */
interior vacuum
_saxum_struere (
          StatuaStructor* s,
                    Sors* sors,
    constans SaltatorRes* res,
                     i32  pallium)
{
    s32 lapides[IV];
    s32 tesserae[IV];
    f32 l       = res->latitudo;
    f32 summum  = res->altitudo;
    f32 visum   = summum < PROFUNDUM_VISUM ? summum : PROFUNDUM_VISUM;
    f32 y;
    f32 u;
    i32 ordo = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 vis = 0.86f + sors_f32(sors) * 0.28f;

        lapides[k] = _lapis(s, pallium, 84.0f, 95.0f, 112.0f,
            vis * 0.9f);
        tesserae[k] = _lapis(s, pallium, 104.0f, 124.0f, 134.0f,
            vis * 0.88f);
    }
    /* medium opacum: rimae non perlucent */
    statua_structor_capsa(s, _lapis(s, pallium, 40.0f, 46.0f, 56.0f,
        1.0f), _v(0.0f, 0.0f, -0.05f), _v(l - 0.06f, summum - 0.1f,
        res->profunditas - 0.15f));
    per (y = summum - 0.3f - 0.75f; y > summum - visum - 0.01f;
        y -= 0.75f)
    {
        u = -l * 0.5f;
        dum (u < l * 0.5f - 0.01f)
        {
            f32 lat = ordo % II && u < -l * 0.5f + 0.01f ? LAPIS * 0.5f
                : LAPIS * (0.8f + sors_f32(sors) * 0.5f);

            lat = u + lat > l * 0.5f - 0.4f ? l * 0.5f - u : lat;
            statua_structor_capsa(s, lapides[sors_intra(sors, IV)],
                _v(u + lat * 0.5f, y, 0.0f), _v(lat - 0.06f, 0.7f,
                res->profunditas - sors_f32(sors) * 0.08f));
            u += lat;
        }
        ordo++;
    }
    /* summum paulo eminet: margo a longe legitur */
    u = -l * 0.5f;
    dum (u < l * 0.5f - 0.01f)
    {
        f32 lat = u + 1.6f > l * 0.5f ? l * 0.5f - u : 1.0f;

        statua_structor_capsa(s, tesserae[sors_intra(sors, IV)],
            _v(u + lat * 0.5f, summum - 0.3f, 0.0f), _v(lat - 0.04f,
            0.3f, res->profunditas + 0.16f));
        u += lat;
    }
}

interior vacuum
_lignum_struere (
          StatuaStructor* s,
                    Sors* sors,
    constans SaltatorRes* res)
{
    s32 a       = statua_structor_materia(s, 168.0f, 116.0f, 68.0f,
        FALSUM);
    s32 b       = statua_structor_materia(s, 142.0f, 96.0f, 56.0f,
        FALSUM);
    s32 ferrum  = statua_structor_materia(s, 74.0f, 82.0f, 96.0f,
        FALSUM);
    i32 numerus = (i32)(res->latitudo / 0.5f + 0.5f);
    f32 latus;
    i32 k;

    numerus  = numerus < I ? I : numerus;
    latus    = res->latitudo / (f32)numerus;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 h = sors_f32(sors) * 0.04f;

        statua_structor_capsa(s, k % II ? a : b, _v(((f32)k + 0.5f)
            * latus - res->latitudo * 0.5f, h, 0.0f), _v(latus - 0.04f,
            res->altitudo - h, res->profunditas));
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        statua_structor_capsa(s, ferrum, _v(0.0f, -0.12f, (k ? 0.35f
            : -0.35f) * res->profunditas), _v(res->latitudo - 0.1f,
            0.14f, 0.16f));
    }
}

interior vacuum
_spinas_struere (
          StatuaStructor* s,
    constans SaltatorRes* res)
{
    s32 cuspis  = statua_structor_materia(s, 214.0f, 84.0f, 66.0f,
        FALSUM);
    i32 numerus = (i32)(res->latitudo / 0.55f + 0.5f);
    f32 latus;
    i32 j;
    i32 k;

    numerus  = numerus < I ? I : numerus;
    latus    = res->latitudo / (f32)numerus;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        per (j = ZEPHYRUM; j < III; j++)
        {
            statua_structor_tubus(s, cuspis, _v(((f32)k + 0.5f) * latus
                - res->latitudo * 0.5f, 0.0f, ((f32)j - 1.0f) * 1.1f),
                latus * 0.42f, _v(((f32)k + 0.5f) * latus
                - res->latitudo * 0.5f, res->altitudo * 1.1f,
                ((f32)j - 1.0f) * 1.1f), 0.02f, IV, 0.0f, 1.0f, VERUM);
        }
    }
}

/* postis cum lucerna; accensa: flamma ipsa lucet */
interior b32
_lucernam_struere (
    Piscina* piscina,
      Forma* forma,
        b32  accensa)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  ferrum = statua_structor_materia(s, 82.0f, 90.0f,
                   106.0f, FALSUM);
               s32 flamma = accensa
                   ? statua_structor_materia(s, 255.0f, 200.0f, 104.0f,
                       FALSUM)
                   : statua_structor_materia(s, 58.0f, 66.0f, 78.0f,
                       FALSUM);
               f32 r = accensa ? 0.24f : 0.17f;

    statua_structor_capsa(s, ferrum, _v(0.0f, 0.0f, 0.0f), _v(0.6f,
        0.16f, 0.6f));
    statua_structor_capsa(s, ferrum, _v(0.0f, 0.1f, 0.0f), _v(0.14f,
        1.65f, 0.14f));
    statua_structor_capsa(s, ferrum, _v(0.0f, 1.7f, 0.0f), _v(0.56f,
        0.1f, 0.56f));
    statua_structor_capsa(s, ferrum, _v(0.0f, 2.36f, 0.0f), _v(0.62f,
        0.12f, 0.62f));
    statua_structor_capsa(s, ferrum, _v(-0.24f, 1.75f, 0.0f), _v(0.06f,
        0.62f, 0.06f));
    statua_structor_capsa(s, ferrum, _v(0.24f, 1.75f, 0.0f), _v(0.06f,
        0.62f, 0.06f));
    statua_structor_gleba(s, flamma, _v(0.0f, 2.06f, 0.0f), _v(r, r,
        r), 0.12f, III);
    redde _finire(piscina, s, forma, accensa ? flamma : -I);
}

/* cor crassum in medio suo */
interior s32
_cor_struere (
          StatuaStructor* s,
    constans SaltatorRes* res)
{
    s32 rubrum = statua_structor_materia(s, 240.0f, 74.0f, 88.0f,
        FALSUM);
    f32 m = res->altitudo * 0.5f;

    statua_structor_gleba(s, rubrum, _v(-0.17f, m + 0.12f, 0.0f),
        _v(0.22f, 0.22f, 0.16f), 0.0f, I);
    statua_structor_gleba(s, rubrum, _v(0.17f, m + 0.12f, 0.0f),
        _v(0.22f, 0.22f, 0.16f), 0.0f, II);
    statua_structor_gleba(s, rubrum, _v(0.0f, m - 0.1f, 0.0f),
        _v(0.24f, 0.3f, 0.15f), 0.0f, III);
    redde rubrum;
}

/* ostium cum gradibus deorsum: finis soli */
interior s32
_scalam_struere (
    StatuaStructor* s,
               i32  pallium)
{
    s32 lapis   = _lapis(s, pallium, 128.0f, 140.0f, 158.0f, 1.0f);
    s32 tenebra = statua_structor_materia(s, 10.0f, 14.0f, 20.0f,
        FALSUM);
    s32 filum   = statua_structor_materia(s, 96.0f, 214.0f, 226.0f,
        FALSUM);
    i32 k;

    statua_structor_capsa(s, tenebra, _v(0.0f, 0.0f, -1.5f), _v(2.2f,
        2.9f, 0.2f));
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 x = k ? 1.3f : -1.3f;

        statua_structor_capsa(s, lapis, _v(x, 0.0f, -1.3f), _v(0.5f,
            3.0f, 0.7f));
        statua_structor_capsa(s, filum, _v(x, 1.2f, -0.92f), _v(0.12f,
            0.9f, 0.06f));
    }
    statua_structor_capsa(s, lapis, _v(0.0f, 2.9f, -1.3f), _v(3.3f,
        0.5f, 0.8f));
    per (k = ZEPHYRUM; k < III; k++)
    {
        statua_structor_capsa(s, lapis, _v(0.0f, 0.0f, -1.3f
            + (f32)k * 0.02f), _v(2.0f, 0.75f - (f32)k * 0.25f,
            0.3f + (f32)k * 0.24f));
    }
    redde filum;
}

interior b32
_rem_struere (
    HarenaSaltusPictura* p,
                    i32  index,
                    i32  pallium)
{
    constans SaltatorRes* res    = &p->s->campus.res[index];
                    Sors  sors;
          StatuaStructor* s;
                     s32  lucens = -I;

    si (res->genus == SALTATOR_INITIUM)
    {
        redde VERUM;
    }
    si (res->genus == SALTATOR_STATIO)
    {
        redde _lucernam_struere(p->piscina, &p->res[index], FALSUM);
    }
    s = statua_structor_creare(p->piscina);
    si (!s)
    {
        redde FALSUM;
    }
    sors_seminare(&sors, (i64)index + I, (i64)p->s->profunditas);
    commutatio (res->genus)
    {
        casus SALTATOR_NUMMUS:
            lucens = _cor_struere(s, res);
            frange;
        casus SALTATOR_META:
            lucens = _scalam_struere(s, pallium);
            frange;
        casus SALTATOR_PERICULUM:
            _spinas_struere(s, res);
            frange;
        ordinarius:
            si (res->color == SALTATOR_LIGNUM)
            {
                _lignum_struere(s, &sors, res);
            }
            alioquin
            {
                _saxum_struere(s, &sors, res, pallium);
            }
            frange;
    }
    redde _finire(p->piscina, s, &p->res[index], lucens);
}

/* murus longinquus: quadrum MURI_LATUS, repetitur */
interior b32
_murum_struere (
    HarenaSaltusPictura* p,
                    i32  varietas,
                    i32  pallium)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
              Sors  sors;
               s32  lapides[IV];
               s32  columna;
               s32  tenebra;
               f32  x;
               f32  y;
               i32  k;

    sors_seminare(&sors, (i64)varietas + XC, ZEPHYRUM);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        lapides[k] = _lapis(s, pallium, 44.0f, 52.0f, 64.0f, 0.88f
            + sors_f32(&sors) * 0.24f);
    }
    columna = _lapis(s, pallium, 60.0f, 70.0f, 84.0f, 1.0f);
    tenebra = statua_structor_materia(s, 14.0f, 19.0f, 26.0f, FALSUM);
    statua_structor_capsa(s, tenebra, _v(0.0f, 0.0f, -0.3f),
        _v(MURI_LATUS, MURI_LATUS, 0.2f));
    per (y = 0.0f; y < MURI_LATUS - 0.1f; y += 1.5f)
    {
        per (x = -6.0f; x < 5.9f; x += 3.0f)
        {
            f32 d = (i32)(y / 1.5f) % II ? 1.5f : 0.0f;

            /* fenestra caeca in varietate altera */
            si (   varietas && y > 4.0f && y < 8.5f && x + d > -3.5f
                && x + d < 1.0f)
            {
                perge;
            }
            statua_structor_capsa(s, lapides[sors_intra(&sors, IV)],
                _v(x + d + 1.5f > 6.0f ? 5.2f : x + d + 1.5f, y, 0.0f),
                _v(x + d + 1.5f > 6.0f ? 1.5f : 2.92f, 1.42f,
                0.4f + sors_f32(&sors) * 0.2f));
        }
    }
    statua_structor_capsa(s, columna, _v(-6.0f, 0.0f, 0.5f), _v(1.3f,
        MURI_LATUS, 1.0f));
    redde _finire(p->piscina, s, &p->muri[varietas], -I);
}

HarenaSaltusPictura*
harena_saltus_pictura_creare (
    Piscina* piscina)
{
    HarenaSaltusPictura* p = (HarenaSaltusPictura*)
        piscina_allocare_ordinatum(piscina, magnitudo(*p), VIII);

    si (p)
    {
        memset(p, ZEPHYRUM, magnitudo(*p));
    }
    redde p;
}

interior vacuum
_formam_dimittere (
    StatuaPictrix* sp,
   constans Forma* forma)
{
    si (forma->statua)
    {
        statua_pictrix_dimittere(sp, forma->statua);
    }
}

vacuum
harena_saltus_picturam_dimittere (
    HarenaSaltusPictura* p,
          StatuaPictrix* sp)
{
    i32 k;

    si (!p->piscina)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < SALTATOR_RES_MAXIMAE; k++)
    {
        _formam_dimittere(sp, &p->res[k]);
    }
    per (k = ZEPHYRUM; k < MURI_VARII; k++)
    {
        _formam_dimittere(sp, &p->muri[k]);
    }
    _formam_dimittere(sp, &p->lucerna_accensa);
    piscina_destruere(p->piscina);
    memset(p, ZEPHYRUM, magnitudo(*p));
}

interior vacuum
_loca_legere (
    HarenaSaltusPictura* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < p->s->campus.numerus; k++)
    {
        p->prior[k] = p->nunc[k];
        saltator_ludus_rei_locus(&p->s->ludi[ZEPHYRUM], k,
            &p->nunc[k].x, &p->nunc[k].y);
    }
    p->oculus_prior    = p->oculus;
    p->recessus_prior  = p->recessus;
    p->oculus.x        = p->s->oculus_x;
    p->oculus.y        = p->s->oculus_y;
    p->recessus        = p->s->recessus;
}

b32
harena_saltus_picturam_incipere (
     HarenaSaltusPictura* p,
           StatuaPictrix* sp,
   constans HarenaSaltus* saltus)
{
    i32 pallium = (i32)(saltus->profunditas > ZEPHYRUM
        ? saltus->profunditas - I : ZEPHYRUM) % PALLIA;
    i32 k;

    harena_saltus_picturam_dimittere(p, sp);
    p->piscina = piscina_generare_dynamicum("harena_saltus_pictura",
        M * M);
    si (!p->piscina)
    {
        redde FALSUM;
    }
    p->s = saltus;
    per (k = ZEPHYRUM; k < saltus->campus.numerus; k++)
    {
        si (!_rem_struere(p, k, pallium))
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < MURI_VARII; k++)
    {
        si (!_murum_struere(p, k, pallium))
        {
            redde FALSUM;
        }
    }
    _loca_legere(p);
    _loca_legere(p);        /* prior idem ac nunc */
    redde _lucernam_struere(p->piscina, &p->lucerna_accensa, VERUM);
}

vacuum
harena_saltus_picturam_gradui (
    HarenaSaltusPictura* p)
{
    si (p->s)
    {
        _loca_legere(p);
    }
}

interior f32
_distantia (
    constans HarenaSaltus* s,
                      f32  recessus)
{
    redde s->ludi[ZEPHYRUM].mores.oculi_distantia * (1.0f + recessus);
}

vacuum
harena_saltus_oculus (
      HarenaSaltusPictura* p,
                      f32  pars,
    HarenaOculusLateralis* o)
{
    f32 r = p->recessus_prior + (p->recessus - p->recessus_prior)
        * pars;

    p->pars        = pars;
    p->medium_x    = p->oculus_prior.x + (p->oculus.x
        - p->oculus_prior.x) * pars;
    p->medium_y    = p->oculus_prior.y + (p->oculus.y
        - p->oculus_prior.y) * pars;
    o->x           = p->medium_x;
    o->y           = p->medium_y;
    o->distantia   = _distantia(p->s, r);
    o->inclinatio  = INCLINATIO;
    o->campus      = p->s->ludi[ZEPHYRUM].mores.oculi_campus;
}

f32
harena_saltus_dimidium (
    constans HarenaSaltus* s,
                      f32  ratio)
{
    redde (f32)tan((f64)(s->ludi[ZEPHYRUM].mores.oculi_campus * 0.5f
        * PI / 180.0f)) * _distantia(s, s->recessus) * ratio;
}

interior vacuum
_locare (
     StatuaLocatae* index,
    constans Forma* forma,
               f32  x,
               f32  y,
               f32  z,
               f32  angulus)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.locatio   = stereometria_multiplicare(stereometria_translatio(
        _v(x, y, z)), stereometria_rotatio_y(angulus));
    (vacuum)statua_locatae_addere(index, &l);
}

interior vacuum
_muros_locare (
    HarenaSaltusPictura* p,
          StatuaLocatae* index)
{
    s32 cx = (s32)floor((f64)(p->medium_x / MURI_LATUS));
    s32 cy = (s32)floor((f64)(p->medium_y / MURI_LATUS));
    s32 x;
    s32 y;

    per (x = cx - III; x <= cx + III; x++)
    {
        per (y = cy - II; y <= cy + II; y++)
        {
            _locare(index, &p->muri[(x + y * II) & I],
                ((f32)x + 0.5f) * MURI_LATUS, (f32)y * MURI_LATUS,
                MURI_Z, 0.0f);
        }
    }
}

vacuum
harena_saltus_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi)
{
    HarenaSaltusPictura* p = (HarenaSaltusPictura*)datum;
                    i32  k;

    si (!p->s)
    {
        redde;
    }
    _muros_locare(p, index);
    per (k = ZEPHYRUM; k < p->s->campus.numerus; k++)
    {
           constans SaltatorRes* res    = &p->s->campus.res[k];
                 constans Forma* forma  = &p->res[k];
                            f32  x = p->prior[k].x + (p->nunc[k].x
                                - p->prior[k].x) * p->pars;
                         f32 y = p->prior[k].y + (p->nunc[k].y
                             - p->prior[k].y) * p->pars;
                         f32 z        = 0.0f;
                         f32 angulus  = 0.0f;
                         f32 d        = x - p->medium_x;

        d = (d < 0.0f ? -d : d) - res->latitudo * 0.5f;
        si (   !forma->statua || d > VISA_ULTRA
            || p->s->ludi[ZEPHYRUM].captae[k])
        {
            perge;
        }
        si (res->genus == SALTATOR_STATIO)
        {
            z      = LUCERNAE_Z;
            forma  = res->x <= p->s->campus.res[p->s->statio].x
                ? &p->lucerna_accensa : forma;
        }
        si (res->genus == SALTATOR_NUMMUS)
        {
            y        += 0.1f * (f32)sin((f64)(mundi * 2.6f));
            angulus  = 0.6f * (f32)sin((f64)(mundi * 1.8f));
        }
        _locare(index, forma, x, y, z, angulus);
    }
}
