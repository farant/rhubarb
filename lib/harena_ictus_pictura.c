/* harena_ictus_pictura.c - vide harena_ictus_pictura.h */

#include "harena_ictus_pictura.h"
#include "iactus.h"
#include "ictus.h"
#include "statua.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI            3.14159265f
#define SEGMENTA      XVI
#define ANULI_PARTES  XLVIII
#define FALCIS_LATUS  0.75f       /* dimidium, ut in pugna_ictus.c */
#define FALCIS_ARCUS  1.15f       /* radiani, dimidium */
#define VIBRAT_ANTE   0.08f       /* secundae circa ictum */
#define VIBRAT_POST   0.12f
#define ALTITUDO      0.8f        /* ictus supra pedes */
#define SUPRA         0.09f       /* anuli supra solum */
#define INTERVALLUM   0.17f       /* inter colores eiusdem ictus */
#define VERSIO        1.25f       /* radiani, dimidium vibrationis */

nomen enumeratio {
    COLOR_SIMPLEX = ZEPHYRUM,
    COLOR_GELIDUS,
    COLOR_IGNEUS,
    COLOR_FULGENS,
    COLORES
} Color;

nomen structura {
                Statua* statua;
    StereometriaMatrix* matrices;
} Forma;

structura HarenaIctusPictura {
    Forma falx[COLORES];     /* frons +z, dimidia latitudo I */
    Forma arcus[COLORES];    /* radius I circa originem, medium +z */
    Forma anulus[COLORES];   /* radius I, planus */
};

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}


/* ==================================================
 * Formae
 * ================================================== */

interior b32
_finire (
           Piscina* piscina,
    StatuaStructor* s,
             Forma* forma)
{
    Statua* statua = statua_structor_finire(s);

    si (!statua)
    {
        redde FALSUM;
    }
    statua->materiae[ZEPHYRUM].emissiva    = VERUM;
    statua->materiae[ZEPHYRUM].sine_umbra  = VERUM;
    forma->statua                          = statua;
    forma->matrices  = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina, statua->nodorum * magnitudo(StereometriaMatrix), VIII);
    si (!forma->matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, forma->matrices);
    redde VERUM;
}

interior StereometriaVector
_in_circulo (
    f32 angulus,
    f32 radius)
{
    redde _v((f32)sin((f64)angulus) * radius, 0.0f,
        (f32)cos((f64)angulus) * radius);
}

/* pars plana circuli inter angulos et radios; bilateralis */
interior vacuum
_partem (
    StatuaStructor* s,
               s32  materia,
               f32  ab,
               f32  ad,
               f32  interna_ab,
               f32  interna_ad)
{
    StereometriaVector a      = _in_circulo(ab, 1.0f);
    StereometriaVector b      = _in_circulo(ad, 1.0f);
    StereometriaVector c      = _in_circulo(ad, interna_ad);
    StereometriaVector d      = _in_circulo(ab, interna_ab);
    StereometriaVector infra  = _v(0.0f, -5.0f, 0.0f);

    statua_structor_triangulum(s, materia, a, b, c, infra, NIHIL);
    statua_structor_triangulum(s, materia, a, c, d, infra, NIHIL);
}

/* luna crescens: media crassa, cornua acuta, prorsum convexa */
interior b32
_falcem_struere (
         Piscina* piscina,
           Forma* forma,
    constans f32* c)
{
    StatuaStructor* s        = statua_structor_creare(piscina);
               s32  materia  = statua_structor_materia(s, c[ZEPHYRUM],
                   c[I], c[II], VERUM);
               i32 k;

    per (k = ZEPHYRUM; k < SEGMENTA; k++)
    {
        f32 u = (f32)k / (f32)SEGMENTA * 2.0f - 1.0f;
        f32 w = (f32)(k + I) / (f32)SEGMENTA * 2.0f - 1.0f;

        _partem(s, materia, u * FALCIS_ARCUS, w * FALCIS_ARCUS,
            1.0f - 0.42f * (1.0f - u * u),
            1.0f - 0.42f * (1.0f - w * w));
    }
    redde _finire(piscina, s, forma);
}

/* cauda tenuis, caput latum: in +x vibratur */
interior b32
_arcum_struere (
         Piscina* piscina,
           Forma* forma,
    constans f32* c)
{
    StatuaStructor* s        = statua_structor_creare(piscina);
               s32  materia  = statua_structor_materia(s, c[ZEPHYRUM],
                   c[I], c[II], VERUM);
               i32 k;

    per (k = ZEPHYRUM; k < SEGMENTA; k++)
    {
        f32 u = (f32)k / (f32)SEGMENTA;
        f32 w = (f32)(k + I) / (f32)SEGMENTA;

        _partem(s, materia, u * 2.0f - 1.6f, w * 2.0f - 1.6f,
            1.0f - 0.13f * u, 1.0f - (k + I == SEGMENTA ? 0.0f
                : 0.13f * w));
    }
    redde _finire(piscina, s, forma);
}

interior b32
_anulum_struere (
         Piscina* piscina,
           Forma* forma,
    constans f32* c)
{
    StatuaStructor* s        = statua_structor_creare(piscina);
               s32  materia  = statua_structor_materia(s, c[ZEPHYRUM],
                   c[I], c[II], VERUM);
               f32 passus    = 2.0f * PI / (f32)ANULI_PARTES;
               i32 k;

    per (k = ZEPHYRUM; k < ANULI_PARTES; k++)
    {
        /* dentatus: gelu et terra fracta, non circulus purus */
        _partem(s, materia, (f32)k * passus, (f32)(k + I) * passus,
            k % II ? 0.95f : 0.86f, k % II ? 0.86f : 0.95f);
    }
    redde _finire(piscina, s, forma);
}

HarenaIctusPictura*
harena_ictus_pictura_creare (
    Piscina* piscina)
{
    hic_manens constans f32 COLORUM[COLORES][III] = {
        { 255.0f, 246.0f, 214.0f },
        { 120.0f, 220.0f, 255.0f },
        { 255.0f, 128.0f, 36.0f },
        { 255.0f, 236.0f, 72.0f }
    };
    HarenaIctusPictura* p = (HarenaIctusPictura*)piscina_allocare(
        piscina, magnitudo(HarenaIctusPictura));
    i32 k;

    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    per (k = ZEPHYRUM; k < COLORES; k++)
    {
        si (   !_falcem_struere(piscina, &p->falx[k], COLORUM[k])
            || !_arcum_struere(piscina, &p->arcus[k], COLORUM[k])
            || !_anulum_struere(piscina, &p->anulus[k], COLORUM[k]))
        {
            redde NIHIL;
        }
    }
    redde p;
}


/* ==================================================
 * Locare
 * ================================================== */

interior vacuum
_locare (
           StatuaLocatae* index,
          constans Forma* forma,
      StereometriaVector  locus,
   StereometriaQuaternio  gyrus,
      StereometriaVector  scala)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.locatio   = stereometria_ex_trs(locus, gyrus, scala);
    (vacuum)statua_locatae_addere(index, &l);
}

interior StereometriaQuaternio
_gyrus (
    f32 angulus)
{
    redde stereometria_quaternio_ex_axe(_v(0.0f, 1.0f, 0.0f), angulus);
}

/* colores quos @modi portant; nullum elementum: simplex.
 * Redde: quot */
interior i32
_colores_legere (
      i32  modi,
    Color* colores)
{
    i32 n = ZEPHYRUM;

    si (modi & IACTUS_VEXILLUM(ICTUS_FRIGIDUS))
    {
        colores[n++] = COLOR_GELIDUS;
    }
    si (modi & IACTUS_VEXILLUM(ICTUS_IGNEUS))
    {
        colores[n++] = COLOR_IGNEUS;
    }
    si (modi & IACTUS_VEXILLUM(ICTUS_FULGENS))
    {
        colores[n++] = COLOR_FULGENS;
    }
    si (n == ZEPHYRUM)
    {
        colores[n++] = COLOR_SIMPLEX;
    }
    redde n;
}

interior vacuum
_falces_locare (
     HarenaIctusPictura* p,
    constans PugnaIctus* ictus,
          StatuaLocatae* index,
                    f32  pars)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < PUGNA_ICTUS_FALCES; k++)
    {
        constans PugnaIctusFalx* f = &ictus->falces[k];
                          Color  colores[COLORES];
                            i32  numerus;
                            f32  scala = f->scala * FALCIS_LATUS;
                            f32  x;
                            f32  y;
                            f32  z;

        si (!f->adest)
        {
            perge;
        }
        numerus  = _colores_legere(f->modi, colores);
        x        = f->prior_x + (f->x - f->prior_x) * pars;
        y        = f->prior_y + (f->y - f->prior_y) * pars;
        z        = f->prior_z + (f->z - f->prior_z) * pars;
        per (j = ZEPHYRUM; j < numerus; j++)
        {
            /* centrum circuli post falcem iacet */
            f32 retro = scala * 0.6f + (f32)j * INTERVALLUM * 1.6f;

            _locare(index, &p->falx[colores[j]], _v(x
                - f->ante_x * retro, y, z - f->ante_z * retro),
                _gyrus((f32)atan2((f64)f->ante_x, (f64)f->ante_z)),
                _v(scala, scala, scala));
        }
    }
}

/* arcus colorati per ictum ipsum: elementum aut circuitus */
interior vacuum
_ictum_locare (
          HarenaIctusPictura* p,
    constans PugnaIctusLusor* l,
       constans PugnaAthleta* a,
               StatuaLocatae* index,
                         f32  pars)
{
                    f32 t = (l->vibrat + (pars - 1.0f) * PUGNA_DT
                        + VIBRAT_ANTE) / (VIBRAT_ANTE + VIBRAT_POST);
                    b32 circuit = a->finis_circumit
                        && pugna_ictus_ultimus(a);
                    b32 erectus = a->ictus == PUGNA_ICTUUM - I
                        && !circuit;
                      f32 signum  = a->ictus == I ? -1.0f : 1.0f;
                    Color colores[COLORES];
                      i32 numerus = _colores_legere(l->modi, colores);
                      i32 j;
    StereometriaQuaternio q;

    si (   a->actus != PUGNA_FERIT || t < 0.0f || t >= 1.0f
        || (colores[ZEPHYRUM] == COLOR_SIMPLEX && !circuit))
    {
        redde;
    }
    t  = circuit ? (t * 2.0f - 1.0f) * PI
        : (t * 2.0f - 1.0f) * VERSIO * signum;
    q  = _gyrus((f32)atan2((f64)a->ante_x, (f64)a->ante_z));
    si (erectus)
    {
        /* planum erigitur: desuper ante corpus */
        q = stereometria_quaternio_multiplicare(q,
            stereometria_quaternio_ex_axe(_v(0.0f, 0.0f, 1.0f),
                -0.5f * PI));
    }
    q = stereometria_quaternio_multiplicare(q, _gyrus(t));
    si (signum < 0.0f)
    {
        /* reditus: caput in alteram partem */
        q = stereometria_quaternio_multiplicare(q,
            stereometria_quaternio_ex_axe(_v(0.0f, 0.0f, 1.0f), PI));
    }
    per (j = ZEPHYRUM; j < numerus; j++)
    {
        f32 r = l->longe * (1.0f - (f32)j * INTERVALLUM);

        _locare(index, &p->arcus[colores[j]], _v(a->x, a->y + ALTITUDO,
            a->z), q, _v(r, r, r));
    }
}

/* arcus duo adversi circum lusorem ruunt */
interior vacuum
_turbinem_locare (
          HarenaIctusPictura* p,
    constans PugnaIctusLusor* l,
       constans PugnaAthleta* a,
               StatuaLocatae* index,
                         f32  pars)
{
    Color colores[COLORES];
      i32 numerus  = _colores_legere(l->modi, colores);
      f32 t        = ((f32)l->gyri - (l->gyri_tempus + pars * PUGNA_DT)
          / PUGNA_ICTUS_GYRI_TEMPUS) * -2.0f * PI;
      i32 k;

    si (l->gyri == ZEPHYRUM)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 r = l->longe * (k < II ? 1.0f : 0.68f);

        _locare(index, &p->arcus[colores[k % numerus]], _v(a->x, a->y
            + ALTITUDO + (k < II ? 0.0f : 0.35f), a->z), _gyrus(t
            + (f32)k * PI + (k < II ? 0.0f : 0.5f * PI)), _v(r, r, r));
    }
}

interior vacuum
_anulum_locare (
     StatuaLocatae* index,
    constans Forma* forma,
               f32  x,
               f32  y,
               f32  z,
               f32  radius)
{
    si (radius > 0.05f)
    {
        _locare(index, forma, _v(x, y + SUPRA, z), _gyrus(radius),
            _v(radius, 1.0f, radius));
    }
}

vacuum
harena_ictus_locare (
    HarenaIctusPictura* p,
   constans PugnaIctus* ictus,
        constans Pugna* pugna,
         StatuaLocatae* index,
                   f32  pars)
{
    i32 k;

    _falces_locare(p, ictus, index, pars);
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        constans PugnaIctusLusor* l = &ictus->lusores[k];
           constans PugnaAthleta* a = &pugna->athletae[k];

        si (!l->modi)
        {
            perge;
        }
        _ictum_locare(p, l, a, index, pars);
        _turbinem_locare(p, l, a, index, pars);
        si (l->anulus)
        {
            _anulum_locare(index, &p->anulus[COLOR_GELIDUS],
                l->anulus_x, l->anulus_y, l->anulus_z,
                pugna_ictus_anuli_radius(l));
        }
        si (l->concussio)
        {
            _anulum_locare(index, &p->anulus[
                l->modi & IACTUS_VEXILLUM(ICTUS_TONITRUS)
                    ? COLOR_FULGENS : COLOR_SIMPLEX], l->concussio_x,
                l->concussio_y, l->concussio_z, l->concussionis_radius
                * l->concussionis_tempus / PUGNA_ICTUS_CONCUSSIO);
        }
    }
}


/* ==================================================
 * Ornatus et soni
 * ================================================== */

vacuum
harena_ictus_picturam_gradui (
    constans PugnaIctus* ictus,
          HarenaPictura* pictura)
{
    i32 k;

    per (k = ZEPHYRUM; k < ictus->eventuum; k++)
    {
        constans PugnaIctusEventus* e = &ictus->eventus[k];

        commutatio (e->genus)
        {
            casus PUGNA_ICTUS_EVENTUS_FALX_SECAT:
            casus PUGNA_ICTUS_EVENTUS_FALX_FRANGITUR:
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_SCINTILLAE, e->x, e->y, e->z, VIII,
                    5.0f, 0.12f, 0.35f);
                frange;
            casus PUGNA_ICTUS_EVENTUS_GYRUS:
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_PULVERIS, e->x, e->y + 0.2f, e->z,
                    X, 6.0f, 0.35f, 0.4f);
                frange;
            casus PUGNA_ICTUS_EVENTUS_ANULUS:
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_GLACIEI, e->x, e->y + 0.3f, e->z,
                    XXIV, 9.0f, 0.18f, 0.5f);
                frange;
            casus PUGNA_ICTUS_EVENTUS_TONITRUS:
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_FULGORIS, e->x, e->y + 0.5f, e->z,
                    XXIV, 10.0f, 0.2f, 0.4f);
                harena_picturam_quatere(pictura, 0.2f);
                frange;
            casus PUGNA_ICTUS_EVENTUS_FALX:
            ordinarius:
                frange;
        }
    }
}

vacuum
harena_ictus_sonare (
    constans PugnaIctus* ictus,
            HarenaSonus* sonus)
{
    b32 iacitur  = FALSUM;
    b32 riget    = FALSUM;
    i32 k;

    /* genus semel per gradum */
    per (k = ZEPHYRUM; k < ictus->eventuum; k++)
    {
        iacitur = iacitur
            || ictus->eventus[k].genus == PUGNA_ICTUS_EVENTUS_FALX
            || ictus->eventus[k].genus == PUGNA_ICTUS_EVENTUS_GYRUS;
        riget = riget
            || ictus->eventus[k].genus == PUGNA_ICTUS_EVENTUS_ANULUS;
    }
    si (iacitur)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_ARCUS);
    }
    si (riget)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_GLACIES);
    }
}
