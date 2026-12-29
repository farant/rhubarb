/* harena_circus_pictura.c - vide harena_circus_pictura.h */

#include "harena_circus_pictura.h"
#include "harena_lateris_formae.h"
#include "sors.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PARS_VIAE        XX           /* exempla per statuam */
#define PARTES_MAXIMAE   LX
#define FASCIAE          IV           /* exempla per fasciam lapidum */
#define ORNATUS_MAXIMI   LXXX
#define ORNATUS_GENERA   V
#define LUCERNAE_MAXIMAE XL
#define FUNDUS_INFRA     5.0f         /* specus sub via infima */
#define MURI_ALTITUDO    1.15f
#define CRASSITUDO       0.9f         /* viae sublimis */
#define PI_C             3.14159265f
#define OCULUS_POST      5.0f
#define OCULUS_SUPRA     2.35f
#define OCULUS_CAMPUS    60.0f

nomen structura {
    f32 x;
    f32 y;
    f32 z;
    f32 angulus;
    i32 forma;
} Ornatus;

nomen structura {
    StereometriaVector locus;
                   f32 gyrus;
                   f32 inclinatio;
                   f32 campus;
} Visus;

structura HarenaCircusPictura {
                  Piscina* piscina;   /* soli huius; NIHIL: nullum */
            HarenaPictura* pictura;
    constans HarenaCircus* c;
              HarenaForma  partes[PARTES_MAXIMAE];
                      i32  partium;
              HarenaForma  fundus;
              HarenaForma  corpora[HARENA_CIRCI_CURRUS];
              HarenaForma  rota;
              HarenaForma  flamma;
              HarenaForma  glans;
              HarenaForma  lucerna;
              HarenaForma  arcus;
              HarenaForma  lamina;
              HarenaForma  ornamenta[ORNATUS_GENERA];
                  Ornatus  ornatus[ORNATUS_MAXIMI];
                      i32  ornatuum;
                  Ornatus  lucernae[LUCERNAE_MAXIMAE];
                      i32  lucernarum;
                Vehiculum  prior[HARENA_CIRCI_CURRUS];
                Vehiculum  nunc[HARENA_CIRCI_CURRUS];
                    Visus  visus_prior[HARENA_PICTURAE_OCULI];
                    Visus  visus[HARENA_PICTURAE_OCULI];
                      f32  via_gyri[HARENA_PICTURAE_OCULI];
                                       /* directio oculi */
                      f32 gradus;
                      f32 pars;
};

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior f32
_abs (
    f32 x)
{
    redde x < 0.0f ? -x : x;
}

interior f32
_angulum_reducere (
    f32 a)
{
    dum (a > PI_C)
    {
        a -= 2.0f * PI_C;
    }
    dum (a < -PI_C)
    {
        a += 2.0f * PI_C;
    }
    redde a;
}


/* ==================================================
 * Via
 * ================================================== */

nomen enumeratio {
    MATERIA_LAPIS = ZEPHYRUM,
    MATERIA_LAPIS_ALTER,
    MATERIA_MARGO,
    MATERIA_MARGO_ALTER,
    MATERIA_MUSCUS,
    MATERIA_MURUS,
    MATERIA_MURUS_ALTER,
    MATERIA_CORONA,
    MATERIA_LATUS,
    MATERIA_LINEA,
    MATERIA_PERICULUM,
    MATERIAE_VIAE
} MateriaViae;

/* punctum sectionis: @latus a media linea, @supra viam */
interior StereometriaVector
_sectio (
    constans CurriculiExemplum* e,
                           f32  latus,
                           f32  supra)
{
    redde _v(e->x - e->ante_z * latus,
        e->y + latus * e->transversum + supra,
        e->z + e->ante_x * latus);
}

interior vacuum
_quadrum (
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

/* fascia inter exempla duo, a (latus, supra) ad (latus, supra) */
interior vacuum
_fascia (
              StatuaStructor* s,
                         s32  materia,
  constans CurriculiExemplum* e,
  constans CurriculiExemplum* f,
                         f32  latus_a,
                         f32  supra_a,
                         f32  latus_b,
                         f32  supra_b,
          StereometriaVector  intus)
{
    _quadrum(s, materia, _sectio(e, latus_a, supra_a),
        _sectio(e, latus_b, supra_b), _sectio(f, latus_b, supra_b),
        _sectio(f, latus_a, supra_a), intus);
}

interior vacuum
_latus_struere (
              StatuaStructor* s,
                constans s32* m,
  constans CurriculiExemplum* e,
  constans CurriculiExemplum* f,
                         i32  k,
                         f32  signum)
{
           CurriculiOra ora = signum > 0.0f ? e->dextra : e->sinistra;
                    f32 via = e->dimidium * signum;
                    f32 extra = (e->dimidium + e->limbus) * signum;
                    f32 murus = extra + 0.55f * signum;
                    b32 alter = (k / FASCIAE) % II == ZEPHYRUM;
                    b32 curva = _abs(e->curvatura) > 0.018f;
     StereometriaVector infra = _sectio(e, via, -3.0f);
     StereometriaVector exterior = _sectio(e, extra + 6.0f * signum,
         0.3f);

    /* margo: in curvis ruber et albus */
    _fascia(s, m[curva ? (alter ? MATERIA_MARGO : MATERIA_MARGO_ALTER)
        : MATERIA_CORONA], e, f, via - 0.4f * signum, 0.03f, via, 0.03f,
        infra);
    si (ora == CURRICULI_MURUS)
    {
        _fascia(s, m[MATERIA_MUSCUS], e, f, via, 0.0f, extra, 0.05f,
            infra);
        /* murus: facies ad viam, corona, facies aversa */
        _fascia(s, m[alter ? MATERIA_MURUS : MATERIA_MURUS_ALTER], e, f,
            extra, 0.0f, extra, MURI_ALTITUDO, exterior);
        _fascia(s, m[MATERIA_CORONA], e, f, extra - 0.08f * signum,
            MURI_ALTITUDO, murus, MURI_ALTITUDO, infra);
        _fascia(s, m[MATERIA_LATUS], e, f, murus, MURI_ALTITUDO, murus,
            -CRASSITUDO, _sectio(e, via, 0.0f));
        redde;
    }
    /* praeceps: ora lucens monet */
    _fascia(s, m[MATERIA_PERICULUM], e, f, via, 0.02f, extra, 0.02f,
        infra);
    _fascia(s, m[MATERIA_LATUS], e, f, extra, 0.02f, extra, -CRASSITUDO,
        _sectio(e, 0.0f, 0.0f));
}

interior b32
_partem_struere (
    HarenaCircusPictura* p,
                    i32  prima,
                    i32  ultima,
                    i32  pallium)
{
           constans Curriculum* via = &p->c->campus.via;
    constans CurriculiExemplum* e;
    constans CurriculiExemplum* f;
             CurriculiExemplum  finis;
            StereometriaVector  infra;
                StatuaStructor* s = statua_structor_creare(p->piscina);
                           s32  m[MATERIAE_VIAE];
                           i32  k;
                           i32  j;

    m[MATERIA_LAPIS]        = statua_structor_materia(s, 112.0f, 112.0f,
        126.0f, FALSUM);
    m[MATERIA_LAPIS_ALTER]  = statua_structor_materia(s, 100.0f, 100.0f,
        114.0f, FALSUM);
    m[MATERIA_MARGO]        = statua_structor_materia(s, 206.0f, 66.0f,
        52.0f, FALSUM);
    m[MATERIA_MARGO_ALTER]  = statua_structor_materia(s, 232.0f, 226.0f,
        208.0f, FALSUM);
    m[MATERIA_MUSCUS]       = harena_forma_lapis(s, pallium, 70.0f,
        116.0f, 74.0f, 1.0f);
    m[MATERIA_MURUS]        = harena_forma_lapis(s, pallium, 142.0f,
        146.0f, 160.0f, 1.0f);
    m[MATERIA_MURUS_ALTER]  = harena_forma_lapis(s, pallium, 142.0f,
        146.0f, 160.0f, 0.8f);
    m[MATERIA_CORONA]       = harena_forma_lapis(s, pallium, 186.0f,
        190.0f, 200.0f, 1.0f);
    m[MATERIA_LATUS]        = harena_forma_lapis(s, pallium, 74.0f,
        80.0f, 94.0f, 1.0f);
    m[MATERIA_LINEA]        = statua_structor_materia(s, 196.0f, 194.0f,
        184.0f, FALSUM);
    m[MATERIA_PERICULUM]    = statua_structor_materia(s, 236.0f, 150.0f,
        52.0f, FALSUM);
    per (k = prima; k < ultima; k++)
    {
        e = &via->exempla[k];
        f = &via->exempla[(k + I) % via->numerus];
        si (e->hiatus)
        {
            perge;
        }
        si (e->labrum)
        {
            /* via ad labrum stat, deinde statim cadit */
            finis    = *f;
            finis.y  = e->y;
            f        = &finis;
        }
        infra = _sectio(e, 0.0f, -3.0f);
        /* in dimidia duo, ut inclinatio lateralis sequatur */
        per (j = ZEPHYRUM; j < II; j++)
        {
            f32 signum = j ? 1.0f : -1.0f;

            _fascia(s, m[e->labrum ? MATERIA_PERICULUM
                : ((k / FASCIAE) + j) % II == ZEPHYRUM ? MATERIA_LAPIS
                : MATERIA_LAPIS_ALTER], e, f, 0.0f, 0.0f,
                (e->dimidium - 0.4f) * signum, 0.0f, infra);
            _latus_struere(s, m, e, f, k, signum);
        }
        si (k % VIII < III)
        {
            _fascia(s, m[MATERIA_LINEA], e, f, -0.12f, 0.02f, 0.12f,
                0.02f, infra);
        }
        /* facies ima, ubi via sublimis est */
        si (e->y > p->c->campus.imum + 1.0f)
        {
            _fascia(s, m[MATERIA_LATUS], e, f, -e->dimidium - e->limbus,
                -CRASSITUDO, e->dimidium + e->limbus, -CRASSITUDO,
                _sectio(e, 0.0f, 3.0f));
        }
        si (k % XVI == VIII)
        {
            f32 imum = p->c->campus.imum - FUNDUS_INFRA;

            /* pila sub via */
            statua_structor_tubus(s, m[MATERIA_LATUS], _v(e->x, imum,
                e->z), 3.4f, _v(e->x, e->y - CRASSITUDO, e->z), 2.1f,
                VII, 0.0f, 1.0f, FALSUM);
        }
    }
    redde harena_formam_finire(p->piscina, s, &p->partes[p->partium++],
        -I);
}


/* ==================================================
 * Vehicula: +z ante, +x sinistra
 * ================================================== */

hic_manens constans f32 COLORES[HARENA_CIRCI_CURRUS][III] = {
    { 226.0f, 74.0f, 58.0f },
    { 70.0f, 146.0f, 232.0f },
    { 240.0f, 178.0f, 52.0f },
    { 98.0f, 188.0f, 92.0f },
    { 176.0f, 106.0f, 214.0f },
    { 240.0f, 236.0f, 222.0f }
};

interior b32
_corpus_struere (
    HarenaCircusPictura* p,
                    i32  k)
{
    StatuaStructor* s      = statua_structor_creare(p->piscina);
               s32  color  = statua_structor_materia(s,
                   COLORES[k][ZEPHYRUM], COLORES[k][I], COLORES[k][II],
                   FALSUM);
               s32 umbra   = statua_structor_materia(s,
                   COLORES[k][ZEPHYRUM] * 0.62f, COLORES[k][I] * 0.62f,
                   COLORES[k][II] * 0.62f, FALSUM);
               s32 lignum  = statua_structor_materia(s, 150.0f, 100.0f,
                   62.0f, FALSUM);
               s32 ferrum  = statua_structor_materia(s, 74.0f, 82.0f,
                   98.0f, FALSUM);
               s32 lux     = statua_structor_materia(s, 255.0f, 226.0f,
                   150.0f, FALSUM);
               i32 j;

    (vacuum)statua_structor_materiam_polire(s, color, 0.45f, 0.0f);
    (vacuum)statua_structor_materiam_polire(s, ferrum, 0.5f, 0.6f);
    /* fundus et axes */
    statua_structor_capsa(s, ferrum, _v(0.0f, 0.2f, 0.0f), _v(0.78f,
        0.12f, 1.9f));
    statua_structor_capsa(s, lignum, _v(0.0f, 0.3f, -0.1f), _v(1.02f,
        0.1f, 1.5f));
    statua_structor_capsa(s, ferrum, _v(0.0f, 0.26f, 0.8f), _v(1.3f,
        0.09f, 0.12f));
    statua_structor_capsa(s, ferrum, _v(0.0f, 0.26f, -0.8f), _v(1.3f,
        0.09f, 0.12f));
    /* rostrum */
    statua_structor_gleba(s, color, _v(0.0f, 0.5f, 0.86f), _v(0.46f,
        0.27f, 0.62f), 0.0f, I);
    statua_structor_capsa(s, umbra, _v(0.0f, 0.24f, 1.36f), _v(1.24f,
        0.16f, 0.16f));
    statua_structor_gleba(s, lux, _v(0.0f, 0.66f, 1.3f), _v(0.13f,
        0.13f, 0.1f), 0.0f, II);
    /* latera et tergum: persona intus stat */
    per (j = ZEPHYRUM; j < II; j++)
    {
        f32 signum = j ? 1.0f : -1.0f;

        statua_structor_capsa(s, color, _v(signum * 0.52f, 0.36f,
            -0.12f), _v(0.14f, 0.38f, 1.24f));
        statua_structor_capsa(s, umbra, _v(signum * 0.54f, 0.72f,
            -0.12f), _v(0.2f, 0.08f, 1.3f));
        statua_structor_tubus(s, ferrum, _v(signum * 0.3f, 0.42f,
            -0.85f), 0.09f, _v(signum * 0.34f, 0.56f, -1.22f), 0.13f,
            VII, 0.0f, 1.0f, FALSUM);
    }
    statua_structor_capsa(s, color, _v(0.0f, 0.36f, -0.76f), _v(1.1f,
        0.56f, 0.14f));
    statua_structor_capsa(s, umbra, _v(0.0f, 0.9f, -0.78f), _v(1.0f,
        0.08f, 0.2f));
    statua_structor_capsa(s, umbra, _v(0.0f, 0.36f, 0.48f), _v(1.0f,
        0.34f, 0.1f));
    /* clavus */
    statua_structor_tubus(s, ferrum, _v(0.0f, 0.6f, 0.5f), 0.04f,
        _v(0.0f, 0.86f, 0.32f), 0.04f, V, 0.0f, 1.0f, VERUM);
    statua_structor_capsa(s, ferrum, _v(0.0f, 0.84f, 0.31f), _v(0.42f,
        0.06f, 0.06f));
    redde harena_formam_finire(p->piscina, s, &p->corpora[k], lux);
}

interior b32
_rotam_struere (
    HarenaCircusPictura* p)
{
    StatuaStructor* s        = statua_structor_creare(p->piscina);
               s32  gummi    = statua_structor_materia(s, 46.0f, 48.0f,
                   58.0f, FALSUM);
               s32 modiolus  = statua_structor_materia(s, 226.0f,
                   212.0f,
                   170.0f, FALSUM);
               i32 j;

    statua_structor_tubus(s, gummi, _v(-0.15f, 0.0f, 0.0f), 0.3f,
        _v(0.15f, 0.0f, 0.0f), 0.3f, XI, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, gummi, _v(0.15f, 0.0f, 0.0f), 0.3f,
        _v(-0.15f, 0.0f, 0.0f), 0.3f, XI, 0.0f, 1.0f, VERUM);
    per (j = ZEPHYRUM; j < II; j++)
    {
        f32 x = j ? 0.155f : -0.155f;

        statua_structor_capsa(s, modiolus, _v(x, -0.17f, 0.0f),
            _v(0.03f, 0.34f, 0.09f));
        statua_structor_capsa(s, modiolus, _v(x, -0.045f, 0.0f),
            _v(0.03f, 0.09f, 0.34f));
    }
    redde harena_formam_finire(p->piscina, s, &p->rota, -I);
}

/* ex tubis dum impulsus durat: -z retro */
interior b32
_flammam_struere (
    HarenaCircusPictura* p)
{
    StatuaStructor* s      = statua_structor_creare(p->piscina);
               s32  flamma = statua_structor_materia(s, 255.0f, 176.0f,
                   64.0f, FALSUM);

    statua_structor_tubus(s, flamma, _v(0.0f, 0.0f, 0.0f), 0.13f,
        _v(0.0f, 0.03f, -0.28f), 0.17f, VI, 0.0f, 1.0f, FALSUM);
    statua_structor_tubus(s, flamma, _v(0.0f, 0.03f, -0.28f), 0.17f,
        _v(0.0f, 0.06f, -1.0f), 0.01f, VI, 0.0f, 1.0f, FALSUM);
    redde harena_formam_finire(p->piscina, s, &p->flamma, flamma);
}

interior b32
_glandem_struere (
    HarenaCircusPictura* p)
{
    StatuaStructor* s      = statua_structor_creare(p->piscina);
               s32  corpus = statua_structor_materia(s, 250.0f, 184.0f,
                   74.0f, FALSUM);
               s32 cupula  = statua_structor_materia(s, 132.0f, 84.0f,
                   46.0f, FALSUM);

    statua_structor_gleba(s, corpus, _v(0.0f, 0.0f, 0.0f), _v(0.36f,
        0.46f, 0.36f), 0.0f, I);
    statua_structor_gleba(s, cupula, _v(0.0f, 0.26f, 0.0f), _v(0.42f,
        0.23f, 0.42f), 0.0f, II);
    statua_structor_capsa(s, cupula, _v(0.0f, 0.42f, 0.0f), _v(0.11f,
        0.26f, 0.11f));
    redde harena_formam_finire(p->piscina, s, &p->glans, corpus);
}


/* ==================================================
 * Ornatus
 * ================================================== */

/* sagittae tres in via, +z ante */
interior b32
_laminam_struere (
    HarenaCircusPictura* p)
{
    StatuaStructor* s      = statua_structor_creare(p->piscina);
               s32  fundus = statua_structor_materia(s, 54.0f, 46.0f,
                   66.0f, FALSUM);
               s32 lux     = statua_structor_materia(s, 255.0f, 190.0f,
                   70.0f, FALSUM);
      StereometriaVector infra = _v(0.0f, -9.0f, 0.0f);
                     i32 k;
                     i32 j;

    _quadrum(s, fundus, _v(-1.0f, 0.03f, 0.0f), _v(1.0f, 0.03f, 0.0f),
        _v(1.0f, 0.03f, 4.0f), _v(-1.0f, 0.03f, 4.0f), infra);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 z = 0.25f + (f32)k * 1.25f;

        per (j = ZEPHYRUM; j < II; j++)
        {
            f32 x = j ? 0.8f : -0.8f;

            _quadrum(s, lux, _v(0.0f, 0.06f, z + 0.6f), _v(x, 0.06f, z),
                _v(x, 0.06f, z + 0.45f), _v(0.0f, 0.06f, z + 1.05f),
                infra);
        }
    }
    redde harena_formam_finire(p->piscina, s, &p->lamina, lux);
}

/* linea initii: postes, vexillum tessellatum, tesserae in via */
interior b32
_arcum_struere (
    HarenaCircusPictura* p,
                    i32  pallium)
{
    constans CurriculiExemplum* e = &p->c->campus.via.exempla[ZEPHYRUM];
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  lapis  = harena_forma_lapis(s, pallium, 160.0f,
                   164.0f, 176.0f, 1.0f);
               s32 albus   = statua_structor_materia(s, 238.0f, 234.0f,
                   220.0f, FALSUM);
               s32 niger   = statua_structor_materia(s, 44.0f, 46.0f,
                   58.0f, FALSUM);
               s32 lux     = statua_structor_materia(s, 255.0f, 204.0f,
                   110.0f, FALSUM);
               f32 latus    = e->dimidium + e->limbus + 0.4f;
               f32 tessera  = 2.0f * latus / 16.0f;
               i32 k;
               i32 j;

    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 x = k ? latus : -latus;

        statua_structor_capsa(s, lapis, _v(x, -0.6f, 0.0f), _v(1.2f,
            1.8f, 1.2f));
        statua_structor_capsa(s, lapis, _v(x, 1.2f, 0.0f), _v(0.8f,
            5.2f, 0.8f));
        statua_structor_gleba(s, lux, _v(x, 6.9f, 0.0f), _v(0.5f, 0.6f,
            0.5f), 0.1f, k + I);
    }
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        f32 x = -latus + ((f32)k + 0.5f) * tessera;

        per (j = ZEPHYRUM; j < II; j++)
        {
            statua_structor_capsa(s, (k + j) % II ? albus : niger, _v(x,
                4.9f + (f32)j * 0.7f, 0.0f), _v(tessera, 0.7f, 0.2f));
            si (_abs(x) < e->dimidium)
            {
                _quadrum(s, (k + j) % II ? albus : niger,
                    _v(x - tessera * 0.5f, 0.035f, (f32)j * 0.8f),
                    _v(x + tessera * 0.5f, 0.035f, (f32)j * 0.8f),
                    _v(x + tessera * 0.5f, 0.035f, (f32)j * 0.8f
                        + 0.8f),
                    _v(x - tessera * 0.5f, 0.035f, (f32)j * 0.8f
                        + 0.8f),
                    _v(x, -9.0f, 0.0f));
            }
        }
    }
    redde harena_formam_finire(p->piscina, s, &p->arcus, lux);
}

/* columnae, fungi lucentes, crystalla: a fundo specus */
interior b32
_ornamenta_struere (
    HarenaCircusPictura* p,
                    i32  pallium)
{
    StatuaStructor* s;
               s32  a;
               s32  b;
               s32  lucens;
              Sors  sors;
               i32  k;
               i32  j;
               f32  h;

    per (k = ZEPHYRUM; k < ORNATUS_GENERA; k++)
    {
        s       = statua_structor_creare(p->piscina);
        lucens  = -I;
        sors_seminare(&sors, (i64)k + III, LXXII);
        si (k < II)
        {
            /* columna a fundo ad tectum */
            a = harena_forma_lapis(s, pallium, 92.0f, 98.0f, 116.0f,
                k ? 0.9f : 1.0f);
            statua_structor_tubus(s, a, _v(0.0f, 0.0f, 0.0f), 5.6f,
                _v(0.4f, 8.0f, 0.3f), 3.1f, VIII, 0.0f, 1.0f, FALSUM);
            statua_structor_tubus(s, a, _v(0.4f, 8.0f, 0.3f), 3.1f,
                _v(0.0f, 20.0f, -0.4f), 2.6f, VIII, 0.0f, 1.0f, FALSUM);
            statua_structor_tubus(s, a, _v(0.0f, 20.0f, -0.4f), 2.6f,
                _v(0.0f, 44.0f, 0.0f), 9.0f, VIII, 0.0f, 1.0f, FALSUM);
            per (j = ZEPHYRUM; j < IV; j++)
            {
                h = sors_f32(&sors) * 6.28f;
                statua_structor_gleba(s, a, _v((f32)cos((f64)h) * 5.0f,
                    0.6f, (f32)sin((f64)h) * 5.0f), _v(1.8f, 1.6f,
                    1.8f), 0.25f, j + I);
            }
        }
        alioquin si (k < IV)
        {
            /* fungus ingens: pileus lucet */
            a = statua_structor_materia(s, 214.0f, 200.0f, 176.0f,
                FALSUM);
            b = k == II ? statua_structor_materia(s, 92.0f, 224.0f,
                    214.0f, FALSUM)
                : statua_structor_materia(s, 226.0f, 120.0f, 200.0f,
                    FALSUM);
            h = k == II ? 11.0f : 8.0f;
            statua_structor_tubus(s, a, _v(0.0f, 0.0f, 0.0f), 1.1f,
                _v(0.5f, h, 0.2f), 0.6f, VII, 0.0f, 1.0f, FALSUM);
            statua_structor_tubus(s, b, _v(0.5f, h - 0.4f, 0.2f), 4.2f,
                _v(0.5f, h + 1.1f, 0.2f), 3.0f, X, 0.0f, 1.0f, FALSUM);
            statua_structor_tubus(s, b, _v(0.5f, h + 1.1f, 0.2f), 3.0f,
                _v(0.5f, h + 2.2f, 0.2f), 0.2f, X, 0.0f, 1.0f, VERUM);
            statua_structor_tubus(s, a, _v(0.5f, h - 0.4f, 0.2f), 4.2f,
                _v(0.5f, h + 0.2f, 0.2f), 0.6f, X, 0.0f, 1.0f, FALSUM);
            lucens = b;
        }
        alioquin
        {
            a = statua_structor_materia(s, 126.0f, 170.0f, 250.0f,
                FALSUM);
            per (j = ZEPHYRUM; j < VI; j++)
            {
                f32 g = sors_f32(&sors) * 6.28f;

                h = 3.0f + sors_f32(&sors) * 5.0f;
                statua_structor_tubus(s, a, _v((f32)cos((f64)g), 0.0f,
                    (f32)sin((f64)g)), 0.8f, _v((f32)cos((f64)g) * h
                    * 0.5f, h, (f32)sin((f64)g) * h * 0.5f), 0.06f, V,
                    0.0f, 1.0f, VERUM);
            }
            lucens = a;
        }
        si (!harena_formam_finire(p->piscina, s, &p->ornamenta[k],
                lucens))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* longe a via omni, ne quis pontem perforet */
interior b32
_liberum (
    constans Curriculum* via,
                    f32  x,
                    f32  z,
                    f32  spatium)
{
    f32 longe_x;
    f32 longe_z;
    i32 k;

    per (k = ZEPHYRUM; k < via->numerus; k += II)
    {
        longe_x = via->exempla[k].x - x;
        longe_z = via->exempla[k].z - z;
        si (longe_x * longe_x + longe_z * longe_z < spatium * spatium)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_ornatus_ponere (
    HarenaCircusPictura* p,
                    i32  pallium)
{
    constans Curriculum* via   = &p->c->campus.via;
                    f32  imum  = p->c->campus.imum - FUNDUS_INFRA;
         StatuaStructor* s     = statua_structor_creare(p->piscina);
                    s32  lapis[II];
                    s32  minimum_x = ZEPHYRUM;
                    s32  maximum_x = ZEPHYRUM;
                    s32  minimum_z = ZEPHYRUM;
                    s32  maximum_z = ZEPHYRUM;
                    s32  x;
                    s32  z;
                    i32  k;
     constans CurriculiExemplum* e;
                Ornatus* o;
                   Sors  sors;

    sors_seminare(&sors, (i64)p->c->profunditas, LXXIII);
    per (k = ZEPHYRUM; k < via->numerus; k++)
    {
        x          = (s32)via->exempla[k].x;
        z          = (s32)via->exempla[k].z;
        minimum_x  = x < minimum_x ? x : minimum_x;
        maximum_x  = x > maximum_x ? x : maximum_x;
        minimum_z  = z < minimum_z ? z : minimum_z;
        maximum_z  = z > maximum_z ? z : maximum_z;
    }
    /* fundus: tesserae late, colore paulum vario */
    lapis[ZEPHYRUM]  = harena_forma_lapis(s, pallium, 48.0f, 62.0f,
        72.0f, 1.0f);
    lapis[I]         = harena_forma_lapis(s, pallium, 48.0f, 62.0f,
        72.0f, 0.88f);
    per (x = minimum_x - 80; x < maximum_x + 80; x += XX)
    {
        per (z = minimum_z - 80; z < maximum_z + 80; z += XX)
        {
            _quadrum(s, lapis[sors_intra(&sors, II)], _v((f32)x, imum,
                (f32)z), _v((f32)x + 20.0f, imum, (f32)z), _v((f32)x
                + 20.0f, imum, (f32)z + 20.0f), _v((f32)x, imum, (f32)z
                + 20.0f), _v((f32)x, imum - 9.0f, (f32)z));
        }
    }
    si (!harena_formam_finire(p->piscina, s, &p->fundus, -I))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < 900u && p->ornatuum < ORNATUS_MAXIMI; k++)
    {
        o         = &p->ornatus[p->ornatuum];
        o->x      = (f32)(minimum_x - 45) + sors_f32(&sors)
            * (f32)(maximum_x - minimum_x + 90);
        o->z      = (f32)(minimum_z - 45) + sors_f32(&sors)
            * (f32)(maximum_z - minimum_z + 90);
        o->y        = imum;
        o->forma    = sors_intra(&sors, ORNATUS_GENERA);
        o->angulus  = sors_f32(&sors) * 6.28f;
        p->ornatuum += _liberum(via, o->x, o->z, o->forma < II ? 18.0f
            : 14.0f) ? I : ZEPHYRUM;
    }
    /* lucernae super muros, alternis lateribus */
    per (k = VI; k < via->numerus && p->lucernarum < LUCERNAE_MAXIMAE;
        k += XVI)
    {
        f32 signum = (k / XVI) % II ? 1.0f : -1.0f;

        e = &via->exempla[k];
        si (   e->hiatus || (signum > 0.0f ? e->dextra : e->sinistra)
                != CURRICULI_MURUS)
        {
            perge;
        }
        o           = &p->lucernae[p->lucernarum++];
        o->x        = e->x - e->ante_z * signum * (e->dimidium
            + e->limbus + 0.25f);
        o->z        = e->z + e->ante_x * signum * (e->dimidium
            + e->limbus + 0.25f);
        o->y        = e->y + signum * (e->dimidium + e->limbus)
            * e->transversum + MURI_ALTITUDO - 0.1f;
        o->angulus  = 0.0f;
        o->forma    = ZEPHYRUM;
    }
    redde VERUM;
}


/* ==================================================
 * Vita picturae
 * ================================================== */

HarenaCircusPictura*
harena_circus_pictura_creare (
    Piscina* piscina)
{
    HarenaCircusPictura* p = (HarenaCircusPictura*)
        piscina_allocare_ordinatum(piscina, magnitudo(*p), VIII);

    si (p)
    {
        memset(p, ZEPHYRUM, magnitudo(*p));
    }
    redde p;
}

vacuum
harena_circus_picturam_dimittere (
    HarenaCircusPictura* p,
          StatuaPictrix* pictrix)
{
    i32 k;

    si (!p->piscina)
    {
        redde;
    }
    si (pictrix)
    {
        per (k = ZEPHYRUM; k < p->partium; k++)
        {
            statua_pictrix_dimittere(pictrix, p->partes[k].statua);
        }
        per (k = ZEPHYRUM; k < HARENA_CIRCI_CURRUS; k++)
        {
            statua_pictrix_dimittere(pictrix, p->corpora[k].statua);
        }
        per (k = ZEPHYRUM; k < ORNATUS_GENERA; k++)
        {
            statua_pictrix_dimittere(pictrix, p->ornamenta[k].statua);
        }
        statua_pictrix_dimittere(pictrix, p->fundus.statua);
        statua_pictrix_dimittere(pictrix, p->rota.statua);
        statua_pictrix_dimittere(pictrix, p->flamma.statua);
        statua_pictrix_dimittere(pictrix, p->glans.statua);
        statua_pictrix_dimittere(pictrix, p->lucerna.statua);
        statua_pictrix_dimittere(pictrix, p->arcus.statua);
        statua_pictrix_dimittere(pictrix, p->lamina.statua);
    }
    piscina_destruere(p->piscina);
    memset(p, ZEPHYRUM, magnitudo(*p));
}

/* ubi oculus stare vult */
interior Visus
_visum_petere (
    constans HarenaCircusPictura* p,
                             i32  lusor)
{
    constans HarenaCircusCurrus* q = &p->c->currus[lusor];
             constans Vehiculum* v = &q->corpus;
                          Visus  o;
                            f32  gyrus  = p->via_gyri[lusor];
                            f32  post   = OCULUS_POST;
                            f32  supra  = OCULUS_SUPRA;
                            f32  t;
                            f32  celeritas = vehiculi_celeritas(v);

    si (p->c->passus < HARENA_CIRCI_PRAELUDIUM)
    {
        /* ante initium: circum vehiculum in tergum it */
        t = 1.0f - (f32)p->c->passus / ((f32)HARENA_CIRCI_PRAELUDIUM
            * 0.7f);
        t      = t > 0.0f ? t * t : 0.0f;
        gyrus  += t * 2.6f;
        post   += t * 3.0f;
        supra  += t * 1.5f;
    }
    si (q->meta > ZEPHYRUM)
    {
        /* post metam: ad faciem victoris */
        t      = (f32)(p->c->passus - q->meta) / 70.0f;
        t      = t > 1.0f ? 1.0f : t;
        gyrus  += t * t * (3.0f - 2.0f * t) * 2.7f;
        supra  -= t * 0.7f;
    }
    post        += celeritas * 0.022f + (v->impulsus
        > 0.0f ? 0.5f : 0.0f);
    o.locus      = _v(v->locus.x - (f32)sin((f64)gyrus) * post,
        v->locus.y + supra, v->locus.z - (f32)cos((f64)gyrus) * post);
    o.gyrus       = gyrus;
    o.inclinatio  = 12.0f;
    o.campus     = OCULUS_CAMPUS + (celeritas > 0.0f ? celeritas * 0.3f
        : 0.0f) + (v->impulsus > 0.0f ? 7.0f : 0.0f);
    redde o;
}

interior vacuum
_oculum_movere (
    HarenaCircusPictura* p,
                    i32  lusor,
                    b32  statim)
{
    constans Vehiculum* v      = &p->c->currus[lusor].corpus;
                 Visus* visus  = &p->visus[lusor];
                 Visus  o;
                   f32  motus;
                   f32  k;

    /* directio: inter frontem et motum, ut lapsus videatur */
    motus = v->velocitas.x * v->velocitas.x + v->velocitas.z
        * v->velocitas.z > 9.0f && vehiculi_celeritas(v) > 0.0f
        ? (f32)atan2((f64)v->velocitas.x, (f64)v->velocitas.z)
        : v->gyrus;
    motus  = v->gyrus + _angulum_reducere(motus - v->gyrus) * 0.45f;
    k      = statim ? 1.0f : v->contorsio > 0.0f ? 0.02f : 0.13f;
    p->via_gyri[lusor] += _angulum_reducere(motus - p->via_gyri[lusor])
        * k;
    o = _visum_petere(p, lusor);
    si (statim)
    {
        *visus = o;
        redde;
    }
    /* in plano haeret (celeritas legitur), in altum lente */
    visus->locus.x     = o.locus.x;
    visus->locus.z     = o.locus.z;
    visus->locus.y     += (o.locus.y - visus->locus.y) * 0.16f;
    visus->gyrus       = o.gyrus;
    visus->inclinatio  = o.inclinatio;
    visus->campus      += (o.campus - visus->campus) * 0.1f;
}

b32
harena_circus_picturam_incipere (
     HarenaCircusPictura* p,
           StatuaPictrix* pictrix,
           HarenaPictura* pictura,
   constans HarenaCircus* circus)
{
    constans Curriculum* via = &circus->campus.via;
                    i32  pallium;
                    i32  k;
                    i32  finis;

    harena_circus_picturam_dimittere(p, pictrix);
    p->c        = circus;
    p->pictura  = pictura;
    p->piscina  = piscina_generare_dynamicum("harena_circus_pictura",
        4194304u);
    si (!p->piscina)
    {
        redde FALSUM;
    }
    pallium = (i32)(circus->profunditas / VI) % HARENA_PALLIA;
    per (k = ZEPHYRUM; k < via->numerus; k += PARS_VIAE)
    {
        finis = k + PARS_VIAE;
        finis = finis > via->numerus ? via->numerus : finis;
        si (   p->partium >= PARTES_MAXIMAE
            || !_partem_struere(p, k, finis, pallium))
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < HARENA_CIRCI_CURRUS; k++)
    {
        si (!_corpus_struere(p, k))
        {
            redde FALSUM;
        }
        p->nunc[k]   = circus->currus[k].corpus;
        p->prior[k]  = p->nunc[k];
    }
    si (   !_rotam_struere(p) || !_flammam_struere(p)
        || !_glandem_struere(p) || !_laminam_struere(p)
        || !_arcum_struere(p, pallium)
        || !_ornamenta_struere(p, pallium)
        || !_ornatus_ponere(p, pallium)
        || !harena_formam_lucernae(p->piscina, &p->lucerna, VERUM))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < HARENA_PICTURAE_OCULI; k++)
    {
        p->via_gyri[k] = circus->currus[k].corpus.gyrus;
        _oculum_movere(p, k, VERUM);
        p->visus_prior[k] = p->visus[k];
    }
    redde VERUM;
}


/* ==================================================
 * Gradus et quadrum
 * ================================================== */

interior StereometriaVector
_ex_corpore (
    constans StereometriaMatrix* m,
                            f32  x,
                            f32  y,
                            f32  z)
{
    redde stereometria_punctum_transformare(*m, _v(x, y, z), NIHIL);
}

/* fumus et scintillae rotarum posteriorum: gradus praemii colore */
interior vacuum
_scintillas_spargere (
    HarenaCircusPictura* p,
                    i32  k)
{
    constans HarenaCircusCurrus* q = &p->c->currus[k];
             constans Vehiculum* v = &q->corpus;
             StereometriaMatrix  m = vehiculi_locatio(v);
             StereometriaVector  a;
                            i32  j;
                  HarenaFrustum  genus;

    si (q->quies > ZEPHYRUM)
    {
        redde;
    }
    si (v->lapsus != ZEPHYRUM && v->tactae >= II)
    {
        genus = v->lapsus_gradus == ZEPHYRUM ? HARENA_FRUSTUM_PULVERIS
            : v->lapsus_gradus == I ? HARENA_FRUSTUM_FULGORIS
            : v->lapsus_gradus == II ? HARENA_FRUSTUM_FLAMMAE
            : HARENA_FRUSTUM_STELLAE;
        j = p->c->passus % II;
        a = _ex_corpore(&m, j ? 0.7f : -0.7f, 0.1f, -0.95f);
        harena_picturam_spargere(p->pictura, genus, a.x, a.y, a.z,
            v->lapsus_gradus == ZEPHYRUM ? I : II, 3.0f,
            v->lapsus_gradus == ZEPHYRUM ? 0.3f : 0.12f, 0.3f);
    }
    si (   v->solum == VEHICULI_SOLUM_MOLLE && v->tactae > ZEPHYRUM
        && vehiculi_celeritas(v) > 5.0f && p->c->passus % III
        == ZEPHYRUM)
    {
        a = _ex_corpore(&m, 0.0f, 0.1f, -1.0f);
        harena_picturam_spargere(p->pictura, HARENA_FRUSTUM_PULVERIS,
            a.x, a.y, a.z, I, 1.5f, 0.35f, 0.4f);
    }
    si ((q->eventus & VEHICULUM_MURUS) != ZEPHYRUM)
    {
        a = _ex_corpore(&m, 0.0f, 0.4f, 0.9f);
        harena_picturam_spargere(p->pictura, HARENA_FRUSTUM_SCINTILLAE,
            a.x, a.y, a.z, VIII, 6.0f, 0.14f, 0.35f);
        si (k == ZEPHYRUM)
        {
            harena_picturam_quatere(p->pictura, v->ictus_muri * 0.012f);
        }
    }
    si ((q->eventus & (VEHICULUM_PRAEMIUM | VEHICULUM_LAMINA
        | VEHICULUM_GESTUS_BONUS)) != ZEPHYRUM)
    {
        a = _ex_corpore(&m, 0.0f, 0.4f, -1.2f);
        harena_picturam_spargere(p->pictura, HARENA_FRUSTUM_FLAMMAE,
            a.x, a.y, a.z, XII, 5.0f, 0.2f, 0.45f);
    }
    si ((q->res & HARENA_CIRCUS_GLANS) != ZEPHYRUM)
    {
        a = _ex_corpore(&m, 0.0f, 1.0f, 0.4f);
        harena_picturam_spargere(p->pictura, HARENA_FRUSTUM_STELLAE,
            a.x, a.y, a.z, V, 3.0f, 0.12f, 0.35f);
    }
    si ((q->res & HARENA_CIRCUS_META) != ZEPHYRUM && k == ZEPHYRUM)
    {
        a = _ex_corpore(&m, 0.0f, 2.5f, 0.0f);
        harena_picturam_spargere(p->pictura, HARENA_FRUSTUM_STELLAE,
            a.x, a.y, a.z, XL, 8.0f, 0.22f, 1.0f);
    }
}

vacuum
harena_circus_picturam_gradui (
    HarenaCircusPictura* p)
{
    i32 k;
    b32 rediit;

    per (k = ZEPHYRUM; k < HARENA_CIRCI_CURRUS; k++)
    {
        p->prior[k]  = p->nunc[k];
        p->nunc[k]   = p->c->currus[k].corpus;
        si ((p->c->currus[k].res & HARENA_CIRCUS_REDIIT) != ZEPHYRUM)
        {
            p->prior[k] = p->nunc[k];
        }
        _scintillas_spargere(p, k);
    }
    per (k = ZEPHYRUM; k < HARENA_PICTURAE_OCULI; k++)
    {
        p->visus_prior[k] = p->visus[k];
        si (p->c->currus[k].quies > ZEPHYRUM)
        {
            perge;                     /* dum cadit, oculus stat */
        }
        rediit = (p->c->currus[k].res & HARENA_CIRCUS_REDIIT)
            != ZEPHYRUM;
        _oculum_movere(p, k, rediit);
        si (rediit)
        {
            p->visus_prior[k] = p->visus[k];
        }
    }
}

i32
harena_circus_oculos (
    HarenaCircusPictura* p,
                    f32  pars,
      HarenaOculusLiber* oculi)
{
    i32 lusores = p->c->lusores > I ? HARENA_PICTURAE_OCULI : I;
    i32 k;

    p->pars = pars;
    per (k = ZEPHYRUM; k < lusores; k++)
    {
        constans Visus* a = &p->visus_prior[k];
        constans Visus* b = &p->visus[k];
     HarenaOculusLiber* o = &oculi[k];

        o->locus       = stereometria_miscere(a->locus, b->locus, pars);
        o->gyrus       = a->gyrus + _angulum_reducere(b->gyrus
            - a->gyrus) * pars;
        o->inclinatio  = b->inclinatio;
        o->campus      = a->campus + (b->campus - a->campus) * pars;
        /* dimidium fenestrae humile est: res ne minuantur */
        o->campus              *= lusores > I ? 0.72f : 1.0f;
        o->umbrarum_distantia  = 34.0f;
        o->nebula[ZEPHYRUM]    = 0.028f;
        o->nebula[I]           = 0.06f;
        o->nebula[II]          = 0.085f;
        o->nebulae_densitas    = 0.0115f;
    }
    redde lusores;
}

interior vacuum
_formam_ponere (
              StatuaLocatae* index,
       constans HarenaForma* forma,
         StereometriaMatrix  locatio)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.locatio   = locatio;
    (vacuum)statua_locatae_addere(index, &l);
}

interior vacuum
_vehiculum_locare (
        HarenaCircusPictura* p,
              StatuaLocatae* index,
                        i32  k,
                        i32  persona,
                        f32  mundi)
{
             Vehiculum v  = vehiculum_inter(&p->prior[k], &p->nunc[k],
                 p->pars);
    StereometriaMatrix m  = vehiculi_locatio(&v);
    StereometriaMatrix r;
                   f32 x;
                   f32 y;
                   f32 z;
                   f32 nutus;
                   i32 j;

    _formam_ponere(index, &p->corpora[k], m);
    per (j = ZEPHYRUM; j < VEHICULI_ROTAE; j++)
    {
        x = (j & I) != ZEPHYRUM ? -0.72f : 0.72f;
        z = j < II ? 0.8f : -0.8f;
        /* rota ad solum: elater eam supra aut infra corpus ponit */
        y  = 0.3f + (v.compressiones[j] > 0.0f
            ? (v.compressiones[j] - 0.05f) * 0.6f : -0.12f);
        r  = stereometria_multiplicare(m, stereometria_translatio(_v(x,
            y, z)));
        si (j < II)
        {
            r = stereometria_multiplicare(r, stereometria_rotatio_y(
                -v.clavus * 0.42f));
        }
        _formam_ponere(index, &p->rota, stereometria_multiplicare(r,
            stereometria_rotatio_x(v.rotae_angulus)));
    }
    si (v.impulsus > 0.0f)
    {
        per (j = ZEPHYRUM; j < II; j++)
        {
            f32 l = 0.8f + 0.35f * (f32)sin((f64)(mundi * 50.0f + (f32)j
                * 2.0f));

            r = stereometria_multiplicare(m, stereometria_ex_trs(
                _v(j ? 0.34f : -0.34f, 0.56f, -1.2f),
                stereometria_quaternio_identitas(), _v(1.0f, 1.0f, l)));
            _formam_ponere(index, &p->flamma, r);
        }
    }
    /* auriga in curvam se inclinat */
    nutus = v.clavus * 0.16f + (f32)v.lapsus * 0.14f;
    r = stereometria_multiplicare(m, stereometria_translatio(_v(0.0f,
        0.38f, -0.2f)));
    r = stereometria_multiplicare(r, stereometria_ex_trs(
        _v(0.0f, 0.0f, 0.0f), stereometria_quaternio_ex_axe(_v(0.0f,
        0.0f, 1.0f), nutus), _v(1.0f, 1.0f, 1.0f)));
    harena_picturam_personam_locare(p->pictura, index, k, persona, &r,
        mundi + (f32)k * 0.37f);
}

interior b32
_ante_oculum (
    constans HarenaCircusPictura* p,
                             i32  k)
{
    constans StereometriaVector* o;
    constans StereometriaVector* v = &p->nunc[k].locus;
                            f32  x;
                            f32  z;
                            i32  j;
                            b32  obstat = FALSUM;

    per (j = ZEPHYRUM; j < p->c->lusores; j++)
    {
        o = &p->visus[j].locus;
        x = v->x - o->x;
        z = v->z - o->z;
        obstat = obstat || (x * x + z * z < 4.0f * 4.0f
            && v->y - o->y > -5.0f && v->y - o->y < 3.0f);
    }
    redde obstat;
}

vacuum
harena_circus_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi)
{
         HarenaCircusPictura* p    = (HarenaCircusPictura*)datum;
       constans HarenaCircus* c    = p->c;
         constans Curriculum* via  = &c->campus.via;
              CurriculiLocus  l;
          StereometriaVector  a;
                         i32  electa  = harena_picturae_persona(
                             p->pictura, ZEPHYRUM);
                         i32 altera  = harena_picturae_persona(
                             p->pictura, I);
                         i32 aemulus = ZEPHYRUM;
                         i32 persona;
                         i32 k;

    _formam_ponere(index, &p->fundus, stereometria_identitas());
    per (k = ZEPHYRUM; k < p->partium; k++)
    {
        _formam_ponere(index, &p->partes[k], stereometria_identitas());
    }
    per (k = ZEPHYRUM; k < p->ornatuum; k++)
    {
        harena_formam_locare(index, &p->ornamenta[p->ornatus[k].forma],
            p->ornatus[k].x, p->ornatus[k].y, p->ornatus[k].z,
            p->ornatus[k].angulus);
    }
    per (k = ZEPHYRUM; k < p->lucernarum; k++)
    {
        harena_formam_locare(index, &p->lucerna, p->lucernae[k].x,
            p->lucernae[k].y, p->lucernae[k].z, ZEPHYRUM);
    }
    curriculum_ad(via, 0.0f, 0.0f, &l, &a);
    harena_formam_locare(index, &p->arcus, a.x, a.y, a.z,
        (f32)atan2((f64)l.ante_x, (f64)l.ante_z));
    per (k = ZEPHYRUM; k < via->laminarum; k++)
    {
        constans CurriculiLamina* q = &via->laminae[k];
              StereometriaMatrix  m;
              StereometriaVector  b;
              StereometriaVector  ante;
              StereometriaVector  sinistra;
              StereometriaVector  sursum;

        curriculum_ad(via, q->s, q->latus, &l, &a);
        curriculum_ad(via, q->s + q->longitudo, q->latus, NIHIL, &b);
        ante      = stereometria_normalizare(stereometria_subtrahere(b,
            a));
        sinistra  = stereometria_normalizare(_v(-l.dextra_x,
            -l.transversum, -l.dextra_z));
        sursum         = stereometria_crux(ante, sinistra);
        m              = stereometria_identitas();
        m.e[ZEPHYRUM]  = sinistra.x * q->dimidium;
        m.e[I]         = sinistra.y * q->dimidium;
        m.e[II]        = sinistra.z * q->dimidium;
        m.e[IV]        = sursum.x;
        m.e[V]         = sursum.y;
        m.e[VI]        = sursum.z;
        m.e[VIII]      = ante.x;
        m.e[IX]        = ante.y;
        m.e[X]         = ante.z;
        m.e[XII]       = a.x;
        m.e[XIII]      = a.y;
        m.e[XIV]       = a.z;
        _formam_ponere(index, &p->lamina, m);
    }
    per (k = ZEPHYRUM; k < c->campus.glandium; k++)
    {
        si (c->captae[k] == ZEPHYRUM)
        {
            harena_formam_locare(index, &p->glans,
                c->campus.glandes[k].x, c->campus.glandes[k].y + 0.12f
                * (f32)sin((f64)(mundi * 3.0f + (f32)k)),
                c->campus.glandes[k].z, mundi * 2.4f + (f32)k * 0.5f);
        }
    }
    per (k = ZEPHYRUM; k < HARENA_CIRCI_CURRUS; k++)
    {
        /* aemuli: personae a lusoribus non electae, ordine */
        si (k < c->lusores)
        {
            persona = harena_picturae_persona(p->pictura, k);
        }
        alioquin
        {
            dum (   aemulus == electa
                 || (c->lusores > I && aemulus == altera))
            {
                aemulus++;
            }
            persona = aemulus++;
        }
        /* qui inter oculum et lusorem stat visum obstrueret */
        si (k < c->lusores || !_ante_oculum(p, k))
        {
            _vehiculum_locare(p, index, k, persona, mundi);
        }
    }
}
