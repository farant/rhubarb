/* antrum_statua.c - vide antrum_statua.h */

#include "antrum_statua.h"
#include "sors.h"
#include "statua_structor.h"
#include <math.h>
#include <string.h>

#define COLORES_LAPIDUM  V
#define POSTIS_LAPIDES   IV
#define POSTIS_X         1.85f
#define POSTIS_ALTUS     3.2f
#define IMUM             (-1.4f)

nomen structura {
    StatuaStructor* s;
              Sors  sors;
               s32  lapides[COLORES_LAPIDUM];
               s32  muscus;
} Faber;

interior f32
_inter (
    Faber* f,
      f32  ab,
      f32  ad)
{
    redde ab + (ad - ab) * sors_f32(&f->sors);
}

/* lapis rudis: capsa cuius anguli paulum moti sunt */
interior vacuum
_lapis (
    Faber* f,
      f32  x,
      f32  y,
      f32  z,
      f32  dimidium_x,
      f32  dimidium_y,
      f32  dimidium_z,
      f32  asperitas)
{
    /* facies: anguli per bita (I x, II y, IV z) */
    hic_manens constans i32 FACIES[VI][IV] = {
        { 0, 1, 3, 2 }, { 4, 5, 7, 6 }, { 0, 1, 5, 4 },
        { 2, 3, 7, 6 }, { 0, 2, 6, 4 }, { 1, 3, 7, 5 }
    };
    StereometriaVector a[VIII];
    StereometriaVector medium = stereometria_vector(x, y, z);
                   s32 materia = f->lapides[sors_intra(&f->sors,
                       COLORES_LAPIDUM)];
                   i32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        a[k].x = x + ((k & I) ? dimidium_x : -dimidium_x)
            + _inter(f, -asperitas, asperitas);
        a[k].y = y + ((k & II) ? dimidium_y : -dimidium_y)
            + _inter(f, -asperitas, asperitas) * 0.5f;
        a[k].z = z + ((k & IV) ? dimidium_z : -dimidium_z)
            + _inter(f, -asperitas, asperitas);
    }
    per (k = ZEPHYRUM; k < VI; k++)
    {
        constans i32* q = FACIES[k];

        statua_structor_triangulum(f->s, materia, a[q[ZEPHYRUM]],
            a[q[I]], a[q[II]], medium, NIHIL);
        statua_structor_triangulum(f->s, materia, a[q[ZEPHYRUM]],
            a[q[II]], a[q[III]], medium, NIHIL);
    }
}

interior vacuum
_saxum (
    Faber* f,
      f32  x,
      f32  y,
      f32  z,
      f32  latum,
      f32  altum,
      f32  profundum)
{
    statua_structor_gleba(f->s, f->lapides[sors_intra(&f->sors,
        COLORES_LAPIDUM)], stereometria_vector(x, y, z),
        stereometria_vector(latum, altum, profundum), 0.22f,
        sors_proximum(&f->sors));
}

interior vacuum
_portam (
    Faber* f)
{
    f32 gradus = (POSTIS_ALTUS - IMUM) / (f32)POSTIS_LAPIDES;
    s32 latus;
    i32 k;

    per (latus = -I; latus <= I; latus += II)
    {
        per (k = ZEPHYRUM; k < POSTIS_LAPIDES; k++)
        {
            _lapis(f, (f32)latus * (POSTIS_X + _inter(f, -0.05f,
                0.08f)), IMUM + ((f32)k + 0.5f) * gradus,
                _inter(f, -0.06f, 0.06f), 0.58f, gradus * 0.5f, 0.72f,
                0.07f);
        }
    }
    _lapis(f, 0.0f, POSTIS_ALTUS + 0.45f, 0.08f, 2.85f, 0.45f, 0.86f,
        0.10f);
    _lapis(f, _inter(f, -0.2f, 0.2f), POSTIS_ALTUS + 1.2f, 0.0f,
        1.0f, 0.36f, 0.7f, 0.09f);
    /* limen et gradus fracti */
    _lapis(f, 0.0f, -0.25f, 0.75f, 1.75f, 0.33f, 0.55f, 0.05f);
    _lapis(f, -0.9f, -0.27f, 1.85f, 0.75f, 0.31f, 0.45f, 0.07f);
    _lapis(f, 0.8f, -0.28f, 1.8f, 0.7f, 0.31f, 0.42f, 0.07f);
}

/* petrae magnae quae portam rupi iungunt */
interior vacuum
_saxa (
    Faber* f)
{
    s32 latus;

    per (latus = -I; latus <= I; latus += II)
    {
        f32 l = (f32)latus;

        _saxum(f, l * 3.3f, 0.9f, -1.1f, 1.35f, 2.3f, 1.5f);
        _saxum(f, l * 3.6f, 2.6f, -2.9f, 1.9f, 2.2f, 2.2f);
        _saxum(f, l * _inter(f, 3.5f, 3.9f), -0.1f, 0.5f, 0.75f, 0.7f,
            0.7f);
        _saxum(f, l * _inter(f, 1.4f, 2.0f), 4.5f, -1.5f, 1.5f, 1.0f,
            1.3f);
    }
    _saxum(f, 0.0f, 4.5f, -2.9f, 2.6f, 1.6f, 2.1f);
    statua_structor_gleba(f->s, f->muscus, stereometria_vector(-1.9f,
        POSTIS_ALTUS + 0.92f, 0.1f), stereometria_vector(0.7f, 0.14f,
        0.62f), 0.25f, sors_proximum(&f->sors));
    statua_structor_gleba(f->s, f->muscus, stereometria_vector(1.7f,
        POSTIS_ALTUS + 0.92f, 0.2f), stereometria_vector(0.5f, 0.12f,
        0.5f), 0.25f, sors_proximum(&f->sors));
}

/* fax in poste, foras paulum inclinata */
interior vacuum
_facem (
    Faber* f,
      f32  x,
      s32  lignum,
      s32  ignis,
      s32  medulla)
{
    statua_structor_tubus(f->s, lignum, stereometria_vector(x, 1.55f,
        0.7f), 0.055f, stereometria_vector(x, 2.2f, 1.02f), 0.085f, V,
        0.0f, 1.0f, VERUM);
    statua_structor_gleba(f->s, ignis, stereometria_vector(x, 2.42f,
        1.08f), stereometria_vector(0.15f, 0.28f, 0.15f), 0.2f, III);
    statua_structor_gleba(f->s, medulla, stereometria_vector(x, 2.36f,
        1.17f), stereometria_vector(0.08f, 0.15f, 0.08f), 0.1f, V);
}

interior Statua*
_picturam_struere (
    Piscina* piscina,
        i32  varietas)
{
        Faber  f;
          s32  lignum;
          s32  ignis;
          s32  medulla;
          s32  nigrum;
          s32  umbra;
          i32  k;
       Statua* statua;
    StereometriaVector q[IV];
    StereometriaVector intus = stereometria_vector(0.0f, 1.0f, -9.0f);

    f.s = statua_structor_creare(piscina);
    si (!f.s)
    {
        redde NIHIL;
    }
    sors_seminare(&f.sors, (i64)varietas, 0xA47);
    per (k = ZEPHYRUM; k < COLORES_LAPIDUM; k++)
    {
        f32 c = 150.0f + (f32)k * 10.0f;

        f.lapides[k] = statua_structor_materia(f.s, c, c * 0.985f,
            c * 0.95f, FALSUM);
    }
    f.muscus = statua_structor_materia(f.s, 84.0f, 112.0f, 52.0f,
        FALSUM);
    lignum   = statua_structor_materia(f.s, 78.0f, 54.0f, 36.0f,
        FALSUM);
    ignis    = statua_structor_materia(f.s, 255.0f, 146.0f, 44.0f,
        FALSUM);
    medulla  = statua_structor_materia(f.s, 255.0f, 226.0f, 140.0f,
        FALSUM);
    nigrum   = statua_structor_materia(f.s, 7.0f, 8.0f, 10.0f, VERUM);
    umbra    = statua_structor_materia(f.s, 40.0f, 38.0f, 36.0f,
        VERUM);
    _portam(&f);
    _saxa(&f);
    _facem(&f, -POSTIS_X, lignum, ignis, medulla);
    _facem(&f, POSTIS_X, lignum, ignis, medulla);

    /* tenebrae post limen, et supra eas fascia minus nigra */
    q[ZEPHYRUM]  = stereometria_vector(-1.6f, IMUM, -0.35f);
    q[I]         = stereometria_vector(1.6f, IMUM, -0.35f);
    q[II]        = stereometria_vector(1.6f, POSTIS_ALTUS + 0.2f,
        -0.35f);
    q[III]       = stereometria_vector(-1.6f, POSTIS_ALTUS + 0.2f,
        -0.35f);
    statua_structor_triangulum(f.s, nigrum, q[ZEPHYRUM], q[I], q[II],
        intus, NIHIL);
    statua_structor_triangulum(f.s, nigrum, q[ZEPHYRUM], q[II], q[III],
        intus, NIHIL);
    /* solum quod in tenebras descendit */
    q[ZEPHYRUM]  = stereometria_vector(-1.4f, 0.10f, 0.25f);
    q[I]         = stereometria_vector(1.4f, 0.10f, 0.25f);
    q[II]        = stereometria_vector(1.4f, 0.04f, -0.34f);
    q[III]       = stereometria_vector(-1.4f, 0.04f, -0.34f);
    intus        = stereometria_vector(0.0f, -5.0f, 0.0f);
    statua_structor_triangulum(f.s, umbra, q[ZEPHYRUM], q[I], q[II],
        intus, NIHIL);
    statua_structor_triangulum(f.s, umbra, q[ZEPHYRUM], q[II], q[III],
        intus, NIHIL);
    statua = statua_structor_finire(f.s);
    si (statua)
    {
        statua->materiae[ignis].emissiva    = VERUM;
        statua->materiae[medulla].emissiva  = VERUM;
        statua->materiae[nigrum].emissiva   = VERUM;
        statua->materiae[ignis].nivalis     = FALSUM;
        statua->materiae[medulla].nivalis   = FALSUM;
        statua->materiae[nigrum].nivalis    = FALSUM;
        statua->materiae[umbra].nivalis     = FALSUM;
    }
    redde statua;
}

interior Statua*
_gressum_struere (
    Piscina* piscina)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  m;

    si (!s)
    {
        redde NIHIL;
    }
    m = statua_structor_materia(s, 128.0f, 128.0f, 128.0f, FALSUM);
    statua_structor_capsa(s, m, stereometria_vector(-2.9f, IMUM,
        -1.4f), stereometria_vector(3.2f, 5.0f, 4.0f));
    statua_structor_capsa(s, m, stereometria_vector(2.9f, IMUM,
        -1.4f), stereometria_vector(3.2f, 5.0f, 4.0f));
    statua_structor_capsa(s, m, stereometria_vector(0.0f, IMUM,
        -2.4f), stereometria_vector(2.8f, 5.6f, 3.8f));
    redde statua_structor_finire(s);
}

b32
antrum_statuas_struere (
    AntrumStatuae* s,
          Piscina* piscina,
              i32  varietas)
{
    s->pictura = _picturam_struere(piscina, varietas);
    s->gressus = _gressum_struere(piscina);
    redde s->pictura != NIHIL && s->gressus != NIHIL;
}

StereometriaMatrix
antrum_locatio (
    constans Antrum* os)
{
    StereometriaQuaternio conversio;
                      f64 angulus = atan2((f64)os->foras_x,
                          (f64)os->foras_z);

    conversio.x = 0.0f;
    conversio.y = (f32)sin(angulus * 0.5);
    conversio.z = 0.0f;
    conversio.w = (f32)cos(angulus * 0.5);
    redde stereometria_ex_trs(stereometria_vector(os->x, os->y, os->z),
        conversio, stereometria_vector(1.0f, 1.0f, 1.0f));
}
