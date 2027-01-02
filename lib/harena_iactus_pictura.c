/* harena_iactus_pictura.c - vide harena_iactus_pictura.h */

#include "harena_iactus_pictura.h"
#include "heros_tractus.h"
#include "statua.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI             3.14159265f
#define ANULI          V
#define ANULI_CREBRITAS 40.0f      /* partes per radium */
#define ANULI_LATUM    0.03f       /* dimidia latitudo cum limbo */
#define ANULI_ALTUM    0.06f       /* supra solum */
#define CAPUT          2.05f       /* copia supra pedes */
#define SEGMENTUM      0.24f
#define INTERVALLUM    0.06f
#define OTIUM          1.5f        /* copia plena evanescit */
#define VERTIGO        11.0f       /* glandis volantis, per secundam */
#define REPULSUS       0.22f       /* turris iaciens retro nutat */
#define MAGNA          1.5f        /* area: iam terra tremit */
#define TRUNCUS        0.3f        /* corpus: iam trabs est */
#define SAGITTA_LONGA  1.0f        /* a cuspide ad pennas */
#define SAGITTAE_TELA  IV          /* simplex, frigus, ignis, fulmen */
#define VESTIGIUM_LONGUM 0.07f     /* secundae: linea post volantem */
#define ARCUS_ALTUS    0.98f       /* manus supra pedes */
#define ARCUS_ANTE     0.42f
#define NERVI_Z        HEROS_ARCUS_NERVUS
#define NERVI_Y        HEROS_ARCUS_CORNU
#define NERVI_TRACTUS  0.42f
#define SCALAE_ERROR   0.05f       /* infra: mensura manet */

/* glans simplex 0.9, magna 1.8: hae ipsae */
hic_manens constans f32 ANULI_RADII[ANULI] = {
    0.5f, 0.9f, 1.3f, 1.8f, 2.8f
};

nomen structura {
                Statua* statua;
    StereometriaMatrix* matrices;
} Forma;

structura HarenaIactusPictura {
    Forma glans;                   /* radius I */
    Forma turris;
    Forma anulus[PUGNA_ATHLETAE][ANULI];   /* radii ANULI_RADII */
    Forma gutta[PUGNA_ATHLETAE];   /* viae punctum */
    Forma anulus_vanus;            /* in hiatum cadet */
    Forma plenum;                  /* segmentum */
    Forma crescens;
    Forma vacuum_segmentum;
    Forma sagitta[SAGITTAE_TELA];  /* cuspis in origine, volat +z */
    Forma vestigium[SAGITTAE_TELA];
    Forma truncus;
    Forma arcus;                   /* manubrium in origine, frons +z */
    Forma nervus;
    /* forma statuae mensae: imago aliter colorata eandem habet */
        constans f32* mensae[PUGNA_ATHLETAE];
             f32 scalae[PUGNA_ATHLETAE];
    HerosTractus tractus[PUGNA_ATHLETAE];
             f32 ultimae[PUGNA_ATHLETAE];   /* tensiones, et quando */
             f32 tempora[PUGNA_ATHLETAE];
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

interior s32
_color (
    StatuaStructor* s,
               f32  r,
               f32  g,
               f32  b)
{
    redde statua_structor_materia(s, r, g, b, FALSUM);
}

/* @lucet: materiae omnes lucem neglegunt */
interior b32
_finire (
           Piscina* piscina,
    StatuaStructor* s,
             Forma* forma,
               i32  materiae,
               b32  lucet)
{
    Statua* statua = statua_structor_finire(s);
       i32  k;

    si (!statua)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; lucet && k < materiae; k++)
    {
        statua->materiae[k].emissiva = VERUM;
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

interior vacuum
_gleba (
    StatuaStructor* s,
               s32  materia,
               f32  x,
               f32  y,
               f32  z,
               f32  latus,
               f32  altum)
{
    statua_structor_gleba(s, materia, _v(x, y, z), _v(latus, altum,
        latus), 0.0f, I);
}

/* medium in origine, radius fere I */
interior b32
_glandem_struere (
    Piscina* piscina,
      Forma* forma)
{
    StatuaStructor* s       = statua_structor_creare(piscina);
               s32  corpus  = _color(s, 236.0f, 160.0f, 58.0f);
               s32  cupula  = _color(s, 122.0f, 74.0f, 38.0f);

    _gleba(s, corpus, 0.0f, -0.12f, 0.0f, 0.82f, 1.05f);
    _gleba(s, cupula, 0.0f, 0.42f, 0.0f, 0.98f, 0.52f);
    statua_structor_capsa(s, cupula, _v(0.0f, 0.82f, 0.0f), _v(0.26f,
        0.5f, 0.26f));
    redde _finire(piscina, s, forma, ZEPHYRUM, FALSUM);
}

/* caulis, folia duo, caput glandis cum oculis et rostro; frons +z */
interior b32
_turrim_struere (
    Piscina* piscina,
      Forma* forma)
{
    StatuaStructor* s        = statua_structor_creare(piscina);
               s32  viridis  = _color(s, 96.0f, 178.0f, 70.0f);
               s32  folium   = _color(s, 134.0f, 214.0f, 92.0f);
               s32  corpus   = _color(s, 236.0f, 160.0f, 58.0f);
               s32  cupula   = _color(s, 122.0f, 74.0f, 38.0f);
               s32  albus    = _color(s, 255.0f, 252.0f, 240.0f);
               s32  niger    = _color(s, 28.0f, 22.0f, 24.0f);
               s32  terra    = _color(s, 104.0f, 74.0f, 52.0f);
               i32  k;

    _gleba(s, terra, 0.0f, 0.02f, 0.0f, 0.36f, 0.12f);
    statua_structor_tubus(s, viridis, _v(0.0f, 0.05f, 0.0f), 0.1f,
        _v(0.0f, 0.55f, 0.0f), 0.075f, VI, 0.0f, 1.0f, FALSUM);
    _gleba(s, corpus, 0.0f, 0.78f, 0.0f, 0.3f, 0.32f);
    _gleba(s, cupula, 0.0f, 0.98f, -0.02f, 0.36f, 0.19f);
    statua_structor_capsa(s, cupula, _v(0.0f, 1.12f, -0.02f), _v(0.09f,
        0.18f, 0.09f));
    statua_structor_tubus(s, viridis, _v(0.0f, 0.7f, 0.2f), 0.1f,
        _v(0.0f, 0.72f, 0.48f), 0.14f, VIII, 0.0f, 1.0f, FALSUM);
    statua_structor_tubus(s, niger, _v(0.0f, 0.718f, 0.45f), 0.11f,
        _v(0.0f, 0.719f, 0.47f), 0.11f, VIII, 0.0f, 1.0f, VERUM);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 u = k ? 1.0f : -1.0f;

        _gleba(s, albus, u * 0.13f, 0.86f, 0.23f, 0.075f, 0.085f);
        _gleba(s, niger, u * 0.125f, 0.86f, 0.295f, 0.035f, 0.05f);
        statua_structor_gleba(s, folium, _v(u * 0.32f, 0.2f, 0.04f),
            _v(0.28f, 0.05f, 0.15f), 0.0f, I);
    }
    redde _finire(piscina, s, forma, ZEPHYRUM, FALSUM);
}

/* pars plana anuli, sursum spectans, inter radios et angulos */
interior vacuum
_partem_anuli (
    StatuaStructor* s,
               s32  materia,
               f32  interna,
               f32  externa,
               f32  ab,
               f32  ad,
               f32  y)
{
    f32 c = (f32)cos((f64)ab);
    f32 d = (f32)sin((f64)ab);
    f32 e = (f32)cos((f64)ad);
    f32 f = (f32)sin((f64)ad);

    statua_structor_triangulum(s, materia, _v(c * interna, y,
        d * interna), _v(c * externa, y, d * externa), _v(e * externa,
        y, f * externa), _v(0.0f, -5.0f, 0.0f), NIHIL);
    statua_structor_triangulum(s, materia, _v(c * interna, y,
        d * interna), _v(e * externa, y, f * externa), _v(e * interna,
        y, f * interna), _v(0.0f, -5.0f, 0.0f), NIHIL);
}

/* anulus tenuis radii @radius super limbum obscurum (in glacie clara
 * quoque legitur); punctum in medio. Latitudo in mundo eadem,
 * quantacumque area: forma ad radium suum struitur */
interior b32
_anulum_struere (
    Piscina* piscina,
      Forma* forma,
        f32  radius,
        f32  r,
        f32  g,
        f32  b)
{
    StatuaStructor* s       = statua_structor_creare(piscina);
               s32  color   = _color(s, r, g, b);
               s32  limbus  = _color(s, 30.0f, 26.0f, 34.0f);
               i32  partes  = (i32)(radius * ANULI_CREBRITAS);
               f32  passus  = 2.0f * PI / (f32)partes;
               i32  k;

    per (k = ZEPHYRUM; k < partes; k++)
    {
        f32 u = (f32)k * passus;

        _partem_anuli(s, limbus, radius - ANULI_LATUM, radius
            + ANULI_LATUM, u, u + passus, 0.0f);
        _partem_anuli(s, color, radius - ANULI_LATUM * 0.62f, radius
            + ANULI_LATUM * 0.62f, u, u + passus, 0.012f);
    }
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 u = (f32)k * 0.25f * PI;

        _partem_anuli(s, limbus, 0.0f, 0.075f, u, u + 0.25f * PI, 0.0f);
        _partem_anuli(s, color, 0.0f, 0.045f, u, u + 0.25f * PI,
            0.012f);
    }
    redde _finire(piscina, s, forma, II, VERUM);
}

/* cuspis in origine, sagitta retro iacet */
interior b32
_sagittam_struere (
         Piscina* piscina,
           Forma* forma,
    constans f32* color)
{
    StatuaStructor* s        = statua_structor_creare(piscina);
               s32  cuspis   = _color(s, color[ZEPHYRUM], color[I],
                   color[II]);
               s32 lignum  = _color(s, 214.0f, 164.0f, 96.0f);
               s32 penna   = _color(s, 250.0f, 246.0f, 236.0f);
               i32 k;

    statua_structor_tubus(s, cuspis, _v(0.0f, 0.0f, -0.26f), 0.095f,
        _v(0.0f, 0.0f, 0.02f), 0.004f, VI, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, lignum, _v(0.0f, 0.0f, -SAGITTA_LONGA),
        0.032f, _v(0.0f, 0.0f, -0.24f), 0.032f, VI, 0.0f, 1.0f, VERUM);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 latum = k ? 0.22f : 0.026f;
        f32 altum = k ? 0.026f : 0.22f;

        statua_structor_capsa(s, penna, _v(0.0f, -altum * 0.5f,
            -SAGITTA_LONGA + 0.13f), _v(latum, altum, 0.24f));
    }
    redde _finire(piscina, s, forma, I, VERUM);
}

/* trabs ex arbore: cuspis in origine, retro iacet, radius I ad corpus
 * suum augetur */
interior b32
_truncum_struere (
    Piscina* piscina,
      Forma* forma)
{
    StatuaStructor* s       = statua_structor_creare(piscina);
               s32  cortex  = _color(s, 118.0f, 78.0f, 48.0f);
               s32  lignum  = _color(s, 226.0f, 184.0f, 122.0f);
               s32  folium  = _color(s, 122.0f, 196.0f, 82.0f);

    statua_structor_tubus(s, lignum, _v(0.0f, 0.0f, -1.2f), 0.8f,
        _v(0.0f, 0.0f, 0.1f), 0.06f, VIII, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, cortex, _v(0.0f, 0.0f, -5.4f), 0.84f,
        _v(0.0f, 0.0f, -1.1f), 0.84f, VIII, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, cortex, _v(0.3f, 0.3f, -2.8f), 0.2f,
        _v(1.1f, 1.0f, -3.6f), 0.12f, VI, 0.0f, 1.0f, VERUM);
    _gleba(s, folium, 1.2f, 1.15f, -3.8f, 0.5f, 0.42f);
    redde _finire(piscina, s, forma, ZEPHYRUM, FALSUM);
}

/* brachia duo in plano YZ, cornua retro flexa */
interior b32
_arcum_struere (
    Piscina* piscina,
      Forma* forma)
{
    StatuaStructor* s       = statua_structor_creare(piscina);
               s32  lignum  = _color(s, 176.0f, 108.0f, 54.0f);
               s32  corium  = _color(s, 88.0f, 52.0f, 36.0f);
               s32  cornu   = _color(s, 250.0f, 220.0f, 140.0f);
               i32  k;

    statua_structor_capsa(s, corium, _v(0.0f, -0.13f, 0.05f), _v(0.1f,
        0.26f, 0.12f));
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 u = k ? 1.0f : -1.0f;

        statua_structor_tubus(s, lignum, _v(0.0f, u * 0.1f, 0.05f),
            0.055f, _v(0.0f, u * 0.4f, 0.0f), 0.05f, VI, 0.0f, 1.0f,
            VERUM);
        statua_structor_tubus(s, lignum, _v(0.0f, u * 0.38f, 0.005f),
            0.05f, _v(0.0f, u * NERVI_Y, NERVI_Z), 0.034f, VI, 0.0f,
            1.0f, VERUM);
        statua_structor_tubus(s, cornu, _v(0.0f, u * NERVI_Y, NERVI_Z),
            0.036f, _v(0.0f, u * 0.8f, NERVI_Z + 0.08f), 0.02f, VI,
            0.0f, 1.0f, VERUM);
    }
    redde _finire(piscina, s, forma, ZEPHYRUM, FALSUM);
}

interior b32
_capsam_struere (
    Piscina* piscina,
      Forma* forma,
        f32  r,
        f32  g,
        f32  b)
{
    StatuaStructor* s = statua_structor_creare(piscina);

    statua_structor_capsa(s, _color(s, r, g, b), _v(0.0f, -0.5f, 0.0f),
        _v(1.0f, 1.0f, 1.0f));
    redde _finire(piscina, s, forma, I, VERUM);
}

HarenaIactusPictura*
harena_iactus_pictura_creare (
    Piscina* piscina)
{
    /* primus aureus, secundus caeruleus */
    hic_manens constans f32 COLORES[PUGNA_ATHLETAE][III] = {
        { 255.0f, 214.0f, 92.0f },
        { 120.0f, 206.0f, 255.0f }
    };
    hic_manens constans f32 CUSPIDES[SAGITTAE_TELA][III] = {
        { 236.0f, 240.0f, 248.0f },
        { 120.0f, 220.0f, 255.0f },
        { 255.0f, 128.0f, 36.0f },
        { 255.0f, 244.0f, 96.0f }
    };
    HarenaIactusPictura* p = (HarenaIactusPictura*)piscina_allocare(
        piscina, magnitudo(HarenaIactusPictura));
    i32 k;
    i32 j;

    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    si (   !_glandem_struere(piscina, &p->glans)
        || !_turrim_struere(piscina, &p->turris)
        || !_anulum_struere(piscina, &p->anulus_vanus, 0.36f, 150.0f,
            150.0f, 160.0f)
        || !_capsam_struere(piscina, &p->plenum, 255.0f, 188.0f, 60.0f)
        || !_capsam_struere(piscina, &p->crescens, 255.0f, 240.0f,
            196.0f)
        || !_capsam_struere(piscina, &p->vacuum_segmentum, 40.0f, 34.0f,
            40.0f)
        || !_truncum_struere(piscina, &p->truncus)
        || !_arcum_struere(piscina, &p->arcus)
        || !_capsam_struere(piscina, &p->nervus, 250.0f, 246.0f,
            230.0f))
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < SAGITTAE_TELA; k++)
    {
        constans f32* c = CUSPIDES[k];

        si (   !_sagittam_struere(piscina, &p->sagitta[k], c)
            || !_capsam_struere(piscina, &p->vestigium[k], c[ZEPHYRUM],
            c[I], c[II]))
        {
            redde NIHIL;
        }
    }
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        constans f32* c = COLORES[k];

        si (!_capsam_struere(piscina, &p->gutta[k], c[ZEPHYRUM], c[I],
            c[II]))
        {
            redde NIHIL;
        }
        per (j = ZEPHYRUM; j < ANULI; j++)
        {
            si (!_anulum_struere(piscina, &p->anulus[k][j],
                ANULI_RADII[j], c[ZEPHYRUM], c[I], c[II]))
            {
                redde NIHIL;
            }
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

/* quod +z spectat in directionem vertere */
interior StereometriaQuaternio
_versus (
    f32 x,
    f32 y,
    f32 z)
{
    f32 planum = (f32)sqrt((f64)(x * x + z * z));

    redde stereometria_quaternio_multiplicare(
        _gyrus((f32)atan2((f64)x, (f64)z)),
        stereometria_quaternio_ex_axe(_v(1.0f, 0.0f, 0.0f),
            (f32)atan2(-(f64)y, (f64)planum)));
}

/* capsa tenuis a puncto ad punctum; : 0 nihil */
interior vacuum
_lineam_locare (
        StatuaLocatae* index,
       constans Forma* forma,
   StereometriaVector  a,
   StereometriaVector  b,
                  f32  latum)
{
    f32 x = b.x - a.x;
    f32 y = b.y - a.y;
    f32 z = b.z - a.z;
    f32 l = (f32)sqrt((f64)(x * x + y * y + z * z));

    si (l > 0.01f)
    {
        _locare(index, forma, _v((a.x + b.x) * 0.5f, (a.y + b.y) * 0.5f,
            (a.z + b.z) * 0.5f), _versus(x, y, z), _v(latum, latum, l));
    }
}

/* index formae: elementum quod sagitta portat */
interior i32
_elementum_sagittae (
    constans IactusForma* forma)
{
    constans f32* c = forma->campi;

    si (c[IACTUS_ONUS_IGNIS] > 0.0f || c[IACTUS_VESTIGIUM_IGNIS] > 0.0f)
    {
        redde II;
    }
    si (   c[IACTUS_ONUS_FULMINIS] > 0.0f
        || c[IACTUS_FULMEN_VOLANS] > 0.0f)
    {
        redde III;
    }
    redde c[IACTUS_ONUS_FRIGORIS] > 0.0f
        || c[IACTUS_VESTIGIUM_FRIGORIS] > 0.0f ? I : ZEPHYRUM;
}

interior vacuum
_sagittam_locare (
    HarenaIactusPictura* p,
       constans Missile* v,
          StatuaLocatae* index,
                    f32  pars)
{
                   f32 x = v->prior_x + (v->x
                       - v->prior_x) * pars;
                   f32 y = v->prior_y + (v->y
                       - v->prior_y) * pars;
                   f32 z = v->prior_z + (v->z
                       - v->prior_z) * pars;
                   f32 r      = v->forma.campi[IACTUS_CORPUS];
                   i32 genus  = _elementum_sagittae(&v->forma);
    StereometriaVector cuspis;
    StereometriaVector cauda;

    si (v->mora > 0.0f)
    {
        redde;
    }
    cuspis = _v(x, y, z);
    si (v->fixa <= 0.0f)
    {
        cauda = _v(x - v->vx * VESTIGIUM_LONGUM, y - v->vy
            * VESTIGIUM_LONGUM, z - v->vz * VESTIGIUM_LONGUM);
        _lineam_locare(index, &p->vestigium[genus], cuspis, cauda, r
            > TRUNCUS ? r * 0.5f : 0.05f);
    }
    si (r > TRUNCUS)
    {
        _locare(index, &p->truncus, cuspis, _versus(v->vx, v->vy,
            v->vz), _v(r, r, r));
        redde;
    }
    _locare(index, &p->sagitta[genus], cuspis, _versus(v->vx, v->vy,
        v->vz), _v(1.0f, 1.0f, 1.0f));
}

interior b32
_arcum_gerit (
    constans HarenaIactusLusor* l)
{
    redde l->gerit && l->manus.telum == TELUM_ARCUS;
}

/* locus manubrii et gyrus; arcus in manu dum petitur, aliter in
 * tergo. Redde: in manu */
interior b32
_arcum_invenire (
    constans HarenaIactusLusor* l,
               constans HerosTractus* tractus,
                                 f32  emissio,
                                 f32  pars,
                  StereometriaVector* locus,
               StereometriaQuaternio* gyrus,
                                 f32* z_nervi)
{
    f32 ad_x = l->spectat_x;
    f32 ad_z = l->spectat_z;

    locus->x = l->locus[ZEPHYRUM][ZEPHYRUM] + (l->locus[I][ZEPHYRUM]
        - l->locus[ZEPHYRUM][ZEPHYRUM]) * pars;
    locus->y = l->locus[ZEPHYRUM][I] + (l->locus[I][I]
        - l->locus[ZEPHYRUM][I]) * pars + ARCUS_ALTUS;
    locus->z = l->locus[ZEPHYRUM][II] + (l->locus[I][II]
        - l->locus[ZEPHYRUM][II]) * pars;
    *gyrus = _gyrus((f32)atan2((f64)ad_x, (f64)ad_z));
    si (l->manus.tendit || l->manus.series || l->vultus > 0.0f)
    {
        si (tractus->valet)
        {
            HerosTractusGradus g;

            heros_tractus_gradum(tractus, l->manus.tendit
                ? l->manus.tensio : emissio, &g);
            locus->x += ad_x * g.ante - ad_z * tractus->dextra;
            locus->y += tractus->altum - ARCUS_ALTUS;
            locus->z += ad_z * g.ante + ad_x * tractus->dextra;
            *gyrus = stereometria_quaternio_multiplicare(*gyrus,
                stereometria_quaternio_ex_axe(_v(0.0f, 0.0f, 1.0f),
                    g.inclinatio));
            *z_nervi = l->manus.tendit ? g.nervus / tractus->arcus
                : NERVI_Z;
            redde VERUM;
        }
        locus->x += ad_x * ARCUS_ANTE;
        locus->z += ad_z * ARCUS_ANTE;
        *z_nervi = NERVI_Z - NERVI_TRACTUS * l->manus.tensio;
        redde VERUM;
    }
    locus->x -= ad_x * 0.3f;
    locus->z -= ad_z * 0.3f;
    *gyrus    = stereometria_quaternio_multiplicare(*gyrus,
        stereometria_quaternio_multiplicare(
        stereometria_quaternio_ex_axe(_v(0.0f, 0.0f, 1.0f), 0.6f),
        _gyrus(PI)));
    *z_nervi  = NERVI_Z;
    redde FALSUM;
}

vacuum
harena_iactus_picturam_figurae (
    HarenaIactusPictura* p,
                    i32  lusor,
        constans Statua* statua,
                    f32  scala)
{
    constans f32* forma = statua ? statua->positiones : NIHIL;
             i32  k;

    si (   lusor >= PUGNA_ATHLETAE || (p->mensae[lusor] == forma
        && fabs((f64)(scala - p->scalae[lusor])) <= (f64)(SCALAE_ERROR
            * p->scalae[lusor])))
    {
        redde;
    }
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        /* socius eandem figuram iam gerit */
        si (   p->mensae[k] == forma && p->scalae[k] == scala
            && k            != lusor)
        {
            p->tractus[lusor]  = p->tractus[k];
            p->mensae[lusor]   = forma;
            p->scalae[lusor]   = scala;
            redde;
        }
    }
    p->mensae[lusor] = forma;
    p->scalae[lusor] = scala;
    (vacuum)heros_tractum_metiri(&p->tractus[lusor], statua, scala);
}

HerosArcus
harena_iactus_arcum_invenire (
    constans HarenaIactusPictura* p,
           constans HarenaIactus* iactus,
                             i32  lusor,
                             f32  mundi)
{
                    HerosArcus  a;
         StereometriaQuaternio  gyrus;
                           f32  z_nervi;
    constans HarenaIactusLusor* l;

    memset(&a, ZEPHYRUM, magnitudo(a));
    si (!iactus->agitur || lusor >= PUGNA_ATHLETAE)
    {
        redde a;
    }
    l = &iactus->lusores[lusor];
    si (!_arcum_gerit(l))
    {
        redde a;
    }
    a.intentus = _arcum_invenire(l, &p->tractus[lusor],
        heros_tractus_emissio(p->ultimae[lusor], mundi
            - p->tempora[lusor]),
        harena_iactus_pars(iactus, mundi), &a.manubrium, &gyrus,
        &z_nervi);
    a.tractus  = p->tractus[lusor];
    a.tendit   = l->manus.tendit;
    a.tensio   = l->manus.tensio;
    a.ante     = _v(l->spectat_x, 0.0f, l->spectat_z);
    a.nervus  = stereometria_addere(a.manubrium,
        stereometria_quaternio_vertere(gyrus, _v(0.0f, 0.0f, z_nervi
            * (a.intentus && a.tractus.valet ? a.tractus.arcus
                : 1.0f))));
    redde a;
}

interior vacuum
_arcum_locare (
          HarenaIactusPictura* p,
   constans HarenaIactusLusor* l,
       constans HerosTractus* corpus,
                          f32  emissio,
         constans IactusForma* forma,
                StatuaLocatae* index,
                          f32  pars)
{
                      f32 x;
                      f32 y;
                      f32 z;
                      f32 ad_x    = l->spectat_x;
                      f32 ad_z    = l->spectat_z;
                      f32 tensio  = l->manus.tensio;
                      f32 z_nervi;
                      f32 scala   = 1.0f;
    StereometriaQuaternio gyrus;
       StereometriaVector tractus;
       StereometriaVector locus;
                      i32 k;

    si (!_arcum_gerit(l))
    {
        redde;
    }
    si (   _arcum_invenire(l, corpus, emissio, pars, &locus, &gyrus,
        &z_nervi)
        && corpus->valet)
    {
        scala = corpus->arcus;
    }
    x = locus.x;
    y = locus.y;
    z = locus.z;
    _locare(index, &p->arcus, _v(x, y, z), gyrus, _v(scala, scala,
        scala));
    tractus = stereometria_quaternio_vertere(gyrus, _v(0.0f, 0.0f,
        z_nervi * scala));
    tractus = _v(x + tractus.x, y + tractus.y, z + tractus.z);
    per (k = ZEPHYRUM; k < II; k++)
    {
        StereometriaVector cornu = stereometria_quaternio_vertere(gyrus,
            _v(0.0f, (k ? NERVI_Y : -NERVI_Y) * scala,
            NERVI_Z * scala));

        _lineam_locare(index, &p->nervus, _v(x + cornu.x, y + cornu.y, z
            + cornu.z), tractus, 0.022f);
    }
    si (!l->manus.tendit)
    {
        redde;
    }
    si (tensio >= 1.0f && forma->campi[IACTUS_TRABS] > 0.0f)
    {
        f32 r =
            forma->campi[IACTUS_CORPUS] * forma->campi[IACTUS_TRABS];

        _locare(index, &p->truncus, _v(tractus.x + ad_x * r * 5.4f,
            tractus.y, tractus.z + ad_z * r * 5.4f), gyrus, _v(r, r,
            r));
        redde;
    }
    _locare(index, &p->sagitta[_elementum_sagittae(forma)],
        _v(tractus.x + ad_x * SAGITTA_LONGA, tractus.y, tractus.z
        + ad_z * SAGITTA_LONGA), gyrus, _v(1.0f, 1.0f, 1.0f));
}

/* linea recta: tenuis dum arcus tenditur, plena aurea aut caerulea;
 * in fine nota */
interior vacuum
_lineas_locare (
          HarenaIactusPictura* p,
   constans HarenaIactusLusor* l,
                          i32  lusor,
                StatuaLocatae* index)
{
               b32  plenus  = l->manus.tensio >= 1.0f;
    constans Forma* forma   = plenus ? &p->gutta[lusor] : &p->crescens;
               i32  k;

    per (k = ZEPHYRUM; k < l->viarum; k++)
    {
        constans HarenaIactusVia* via = &l->viae[k];

        si (via->punctorum)
        {
            _lineam_locare(index, forma, _v(via->puncta[ZEPHYRUM].x,
                via->puncta[ZEPHYRUM].y, via->puncta[ZEPHYRUM].z),
                _v(via->meta.x, via->meta.y, via->meta.z), plenus
                ? 0.06f : 0.03f);
        }
        _locare(index, forma, _v(via->meta.x, via->meta.y,
            via->meta.z), _versus(l->ad_x, 1.0f, l->ad_z), _v(0.15f,
            0.15f, 0.15f));
    }
}

interior vacuum
_missilia_locare (
     HarenaIactusPictura* p,
       constans Missilia* m,
           StatuaLocatae* index,
                     f32  pars)
{
    i32 k;

    per (k = ZEPHYRUM; k < MISSILIA_MAXIMA; k++)
    {
        constans Missile* v = &m->volantia[k];
                     f32  r;

        si (!v->adest)
        {
            perge;
        }
        si (v->forma.campi[IACTUS_RECTA] > 0.0f)
        {
            _sagittam_locare(p, v, index, pars);
            perge;
        }
        r = v->forma.campi[IACTUS_CORPUS];
        /* circa axem viae transversum volvitur */
        _locare(index, &p->glans, _v(v->prior_x + (v->x - v->prior_x)
            * pars, v->prior_y + (v->y - v->prior_y) * pars + r,
            v->prior_z + (v->z - v->prior_z) * pars),
            stereometria_quaternio_ex_axe(_v(v->vz, 0.0f, -v->vx),
            v->tempus * VERTIGO), _v(r, r, r));
    }
    per (k = ZEPHYRUM; k < MISSILIA_TURRES; k++)
    {
        constans MissiliaTurris* t      = &m->turres[k];
                            f32  q;
                            f32  latum;
                            f32  altum;
                            f32  ictus;

        si (!t->adest)
        {
            perge;
        }
        q      = missilia_turris_pars(t);
        ictus  = t->iecit < REPULSUS ? 1.0f - t->iecit / REPULSUS
            : 0.0f;
        /* crescens paulum ultra modum salit; iaciens comprimitur */
        altum  = q + 0.5f * q * (1.0f - q);
        latum  = (0.4f + 0.6f * q) * (1.0f + 0.25f * ictus);
        altum  = altum * (1.0f - 0.25f * ictus) + 0.02f;
        q      = t->forma.campi[IACTUS_CORPUS] > 0.3f ? 1.35f : 1.0f;
        _locare(index, &p->turris, _v(t->x, t->y, t->z),
            _gyrus((f32)atan2((f64)t->ante_x, (f64)t->ante_z)),
            _v(latum * q, altum * q, latum * q));
    }
}

interior vacuum
_vias_locare (
          HarenaIactusPictura* p,
   constans HarenaIactusLusor* l,
                          i32  lusor,
                          f32  area,
                StatuaLocatae* index,
                          f32  mundi)
{
    f32 pulsus  = 1.0f + 0.02f * (f32)sin((f64)(mundi * 7.0f));
    i32 forma   = ZEPHYRUM;
    f32 scala;
    i32 k;
    i32 j;

    /* forma proxima non maior, ergo latitudo paene eadem manet */
    dum (forma + I < ANULI && area >= ANULI_RADII[forma + I] - 0.01f)
    {
        forma++;
    }
    scala = area * pulsus / ANULI_RADII[forma];
    per (k = ZEPHYRUM; k < l->viarum; k++)
    {
        constans HarenaIactusVia* via = &l->viae[k];

        per (j = ZEPHYRUM; j < via->punctorum; j++)
        {
            _locare(index, &p->gutta[lusor], _v(via->puncta[j].x,
                via->puncta[j].y, via->puncta[j].z), _gyrus(0.0f),
                _v(0.045f, 0.045f, 0.045f));
        }
        si (via->cadit)
        {
            _locare(index, &p->anulus[lusor][forma], _v(via->meta.x,
                via->meta.y + ANULI_ALTUM, via->meta.z),
                _gyrus(mundi * 0.4f), _v(scala, 1.0f, scala));
            perge;
        }
        /* in hiatum: ubi viam reliquit */
        _locare(index, &p->anulus_vanus, _v(via->meta.x,
            l->locus[I][I] + ANULI_ALTUM, via->meta.z), _gyrus(0.0f),
            _v(1.0f, 1.0f, 1.0f));
    }
}

interior vacuum
_copiam_locare (
          HarenaIactusPictura* p,
   constans HarenaIactusLusor* l,
                          s32  copia,
                StatuaLocatae* index,
                          f32  pars)
{
    f32 x      = l->locus[ZEPHYRUM][ZEPHYRUM] + (l->locus[I][ZEPHYRUM]
        - l->locus[ZEPHYRUM][ZEPHYRUM]) * pars;
    f32 y      = l->locus[ZEPHYRUM][I] + (l->locus[I][I]
        - l->locus[ZEPHYRUM][I]) * pars + CAPUT;
    f32 z      = l->locus[ZEPHYRUM][II] + (l->locus[I][II]
        - l->locus[ZEPHYRUM][II]) * pars;
    b32 arcus  = l->manus.telum == TELUM_ARCUS;
    f32 latus;
    f32 dextra_x;
    f32 dextra_z;
    s32 k;

    StereometriaQuaternio gyrus;

    si (   !l->stat || (arcus && !l->manus.tendit)
        || (!arcus && l->manus.glandes >= copia && l->otium > OTIUM
        && l->viarum == ZEPHYRUM))
    {
        redde;
    }
    /* arcus: segmenta tria tensionem monstrant */
    copia = arcus ? III : copia;
    latus = (f32)copia * (SEGMENTUM + INTERVALLUM) - INTERVALLUM;
    harena_directio_mundi(1.0f, 0.0f, &dextra_x, &dextra_z);
    gyrus = _gyrus((f32)atan2(-(f64)dextra_z, (f64)dextra_x));
    per (k = ZEPHYRUM; k < copia; k++)
    {
        f32 ab = (f32)k * (SEGMENTUM + INTERVALLUM) - latus * 0.5f;
        f32 q  = k < l->manus.glandes ? 1.0f
            : (k == l->manus.glandes ? l->manus.refectio : 0.0f);
        f32 medium = ab + SEGMENTUM * 0.5f;

        si (arcus)
        {
            q = l->manus.tensio * 3.0f - (f32)k;
            q = q < 0.0f ? 0.0f : (q > 1.0f ? 1.0f : q);
        }
        _locare(index, &p->vacuum_segmentum, _v(x + dextra_x * medium,
            y, z + dextra_z * medium), gyrus, _v(SEGMENTUM + 0.04f,
            0.14f, 0.04f));
        si (q > 0.05f)
        {
            medium = ab + SEGMENTUM * q * 0.5f;
            _locare(index, q < 1.0f ? &p->crescens : &p->plenum,
                _v(x + dextra_x * medium, y, z + dextra_z * medium),
                gyrus, _v(SEGMENTUM * q, 0.1f, 0.1f));
        }
    }
}

f32
harena_iactus_pars (
    constans HarenaIactus* iactus,
                      f32  mundi)
{
    f32 pars = mundi / PUGNA_DT - (f32)iactus->passus + 1.0f;

    redde pars < 0.0f ? 0.0f : (pars > 1.0f ? 1.0f : pars);
}

vacuum
harena_iactus_locare (
    HarenaIactusPictura* p,
  constans HarenaIactus* iactus,
          StatuaLocatae* index,
                    f32  mundi)
{
    f32 pars = harena_iactus_pars(iactus, mundi);
    i32 k;

    si (!iactus->agitur)
    {
        redde;
    }
    _missilia_locare(p, &iactus->missilia, index, pars);
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        si (iactus->lusores[k].manus.telum == TELUM_ARCUS)
        {
            si (iactus->lusores[k].manus.tendit)
            {
                p->ultimae[k] = iactus->lusores[k].manus.tensio;
                p->tempora[k] = mundi;
            }
            _lineas_locare(p, &iactus->lusores[k], k, index);
            _arcum_locare(p, &iactus->lusores[k], &p->tractus[k],
                heros_tractus_emissio(p->ultimae[k], mundi
                    - p->tempora[k]),
                &iactus->formae[k], index, pars);
        }
        alioquin
        {
            _vias_locare(p, &iactus->lusores[k], k,
                iactus->formae[k].campi[IACTUS_AREA], index, mundi);
        }
        _copiam_locare(p, &iactus->lusores[k], iactus->copia, index,
            pars);
    }
}


/* ==================================================
 * Ornatus et soni
 * ================================================== */

vacuum
harena_iactus_picturam_gradui (
    constans HarenaIactus* iactus,
            HarenaPictura* pictura)
{
    i32 k;

    per (k = ZEPHYRUM; k < iactus->missilia.eventuum; k++)
    {
        constans MissiliaEventus* e = &iactus->missilia.eventus[k];

        si (e->genus == MISSILIA_EVENTUS_RUMPITUR)
        {
            b32 magna = e->vis > MAGNA;

            harena_picturam_spargere(pictura, HARENA_FRUSTUM_SCINTILLAE,
                e->x, e->y + 0.2f, e->z, magna ? XVI : VI, magna ? 7.0f
                : 4.0f, magna ? 0.16f : 0.1f, 0.35f);
            harena_picturam_spargere(pictura, HARENA_FRUSTUM_PULVERIS,
                e->x, e->y + 0.1f, e->z, magna ? VIII : II, magna ? 3.0f
                : 1.2f, magna ? 0.5f : 0.3f, 0.4f);
            si (magna)
            {
                harena_picturam_quatere(pictura, 0.07f);
            }
        }
        si (   e->genus == MISSILIA_EVENTUS_RESILIT
            || e->genus == MISSILIA_EVENTUS_RECIPITUR)
        {
            harena_picturam_spargere(pictura, HARENA_FRUSTUM_SCINTILLAE,
                e->x, e->y + 0.2f, e->z, IV, 3.0f, 0.08f, 0.25f);
        }
        si (e->genus == MISSILIA_EVENTUS_FIGITUR)
        {
            harena_picturam_spargere(pictura, HARENA_FRUSTUM_SCINTILLAE,
                e->x, e->y, e->z, XII, 6.0f, 0.12f, 0.35f);
            harena_picturam_quatere(pictura, 0.09f);
        }
        si (   e->genus == MISSILIA_EVENTUS_GERMINAT
            || e->genus == MISSILIA_EVENTUS_MARCESCIT)
        {
            harena_picturam_spargere(pictura, HARENA_FRUSTUM_SPORAE,
                e->x, e->y + 0.3f, e->z, VIII, 2.4f, 0.12f, 0.5f);
        }
    }
}

vacuum
harena_iactus_sonare (
    constans HarenaIactus* iactus,
              HarenaSonus* sonus)
{
    b32 adest[MISSILIA_EVENTUUM_GENERA];
    b32 arcus = FALSUM;
    i32 k;

    /* genus semel per gradum; turres iacientes tacent */
    memset(adest, ZEPHYRUM, magnitudo(adest));
    per (k = ZEPHYRUM; k < iactus->missilia.eventuum; k++)
    {
        constans MissiliaEventus* e = &iactus->missilia.eventus[k];

        adest[e->genus] = adest[e->genus]
            || e->genus != MISSILIA_EVENTUS_IACTUM || e->vis > 0.5f;
    }
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        arcus = arcus || (iactus->lusores[k].manus.telum == TELUM_ARCUS
            && iactus->lusores[k].otium <= 0.0f);
    }
    si (adest[MISSILIA_EVENTUS_IACTUM])
    {
        harena_sonum_rei(sonus, arcus ? HARENA_SONUS_ARCUS
            : HARENA_SONUS_IACTUS);
    }
    si (adest[MISSILIA_EVENTUS_FIGITUR])
    {
        harena_sonum_rei(sonus, HARENA_SONUS_FIGITUR);
    }
    si (adest[MISSILIA_EVENTUS_RUMPITUR])
    {
        harena_sonum_rei(sonus, HARENA_SONUS_RUMPITUR);
    }
    si (   adest[MISSILIA_EVENTUS_RESILIT]
        || adest[MISSILIA_EVENTUS_RECIPITUR])
    {
        harena_sonum_rei(sonus, HARENA_SONUS_RESILIT);
    }
    si (adest[MISSILIA_EVENTUS_GERMINAT])
    {
        harena_sonum_rei(sonus, HARENA_SONUS_GERMINAT);
    }
}
