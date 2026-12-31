/* campana_statua.c - vide campana_statua.h
 *
 * Mensurae in partibus diametri oris; y 0 = axis iugi. */

#include "campana_statua.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define BIS_PI        6.2831853f
#define LATERA        XVI
#define CIRCULI       IX
#define IUGUM_ALTUM   0.16f
#define MALLEI_MORA   0.45f     /* malleus minus quam campana movetur */

/* a corona ad labrum, deinde intus sursum: radius, altitudo */
hic_manens constans f32 CIRCULUS[CIRCULI][II] = {
    { 0.02f, -0.08f }, { 0.20f, -0.10f }, { 0.265f, -0.17f },
    { 0.29f, -0.34f }, { 0.325f, -0.56f }, { 0.40f, -0.76f },
    { 0.50f, -0.90f }, { 0.45f, -0.90f }, { 0.25f, -0.36f }
};

interior StereometriaVector
_punctum (
    f32 radius,
    f32 y,
    i32 latus)
{
    f64 a = (f64)(BIS_PI * (f32)(latus % LATERA) / (f32)LATERA);

    redde stereometria_vector(radius * (f32)cos(a), y,
        radius * (f32)sin(a));
}

interior vacuum
_aes_tornare (
    StatuaStructor* s,
               s32  materia,
               f32  diametrum)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k + I < CIRCULI; k++)
    {
        f32 r0     = CIRCULUS[k][ZEPHYRUM] * diametrum;
        f32 y0     = CIRCULUS[k][I] * diametrum;
        f32 r1     = CIRCULUS[k + I][ZEPHYRUM] * diametrum;
        f32 y1     = CIRCULUS[k + I][I] * diametrum;
        b32 foras  = k < VI;

        per (j = ZEPHYRUM; j < LATERA; j++)
        {
            StereometriaVector a = _punctum(r0, y0, j);
            StereometriaVector b = _punctum(r0, y0, j + I);
            StereometriaVector c = _punctum(r1, y1, j + I);
            StereometriaVector d = _punctum(r1, y1, j);
            StereometriaVector intus;

            /* facies interior ad axem spectat: 'intus' foris est */
            intus = foras ? stereometria_vector(0.0f, (y0 + y1) * 0.5f
                + (k == ZEPHYRUM ? -0.1f * diametrum : 0.0f), 0.0f)
                : k == VI ? stereometria_vector(a.x, y0 + diametrum,
                    a.z)
                : _punctum(diametrum * 2.0f, (y0 + y1) * 0.5f, j);
            statua_structor_triangulum(s, materia, a, b, c, intus,
                NIHIL);
            statua_structor_triangulum(s, materia, a, c, d, intus,
                NIHIL);
        }
    }
}

interior b32
_finire (
           Piscina*  piscina,
    StatuaStructor*  s,
      FormaLocanda*  forma,
     StatuaSphaera** sphaerae)
{
    si (!forma_locanda_finire(piscina, s, forma))
    {
        redde FALSUM;
    }
    *sphaerae = statua_sphaerae_partium(forma->statua, piscina);
    redde *sphaerae != NIHIL;
}

b32
campana_statuam_struere (
    CampanaStatua* c,
          Piscina* piscina,
              f32  diametrum,
              f32  latitudo)
{
    StatuaStructor* s;
               s32  materia;
               s32  lignum;

    memset(c, ZEPHYRUM, magnitudo(*c));
    s = statua_structor_creare(piscina);
    si (!s)
    {
        redde FALSUM;
    }
    materia = statua_structor_materia(s, 126.0f, 108.0f, 66.0f,
        FALSUM);
    lignum = statua_structor_materia(s, 92.0f, 70.0f, 50.0f, FALSUM);
    (vacuum)statua_structor_materiam_polire(s, materia, 0.45f, 0.75f);
    (vacuum)statua_structor_materia_nivalis(s, materia, FALSUM);
    _aes_tornare(s, materia, diametrum);
    statua_structor_capsa(s, lignum, stereometria_vector(0.0f,
        -IUGUM_ALTUM * 0.55f * diametrum, 0.0f),
        stereometria_vector(latitudo, IUGUM_ALTUM * diametrum,
            IUGUM_ALTUM * diametrum));
    si (!_finire(piscina, s, &c->aes, &c->aeris_sphaerae))
    {
        redde FALSUM;
    }

    s = statua_structor_creare(piscina);
    si (!s)
    {
        redde FALSUM;
    }
    materia = statua_structor_materia(s, 58.0f, 54.0f, 52.0f, FALSUM);
    (vacuum)statua_structor_materia_nivalis(s, materia, FALSUM);
    statua_structor_tubus(s, materia, stereometria_vector(0.0f, -0.3f
        * diametrum, 0.0f), 0.02f * diametrum, stereometria_vector(0.0f,
            -0.98f * diametrum, 0.0f), 0.03f * diametrum, VI, 0.0f,
            1.0f,
        VERUM);
    statua_structor_gleba(s, materia, stereometria_vector(0.0f, -0.86f
        * diametrum, 0.0f), stereometria_vector(0.075f * diametrum,
            0.085f * diametrum, 0.075f * diametrum), 0.0f, I);
    redde _finire(piscina, s, &c->malleus, &c->mallei_sphaerae);
}

interior vacuum
_locare (
     constans FormaLocanda* forma,
    constans StatuaSphaera* sphaerae,
        StereometriaVector  locus,
                       f32  angulus,
                       f32  oscillatio,
             StatuaLocatae* index)
{
             StatuaLocata l;
    StereometriaQuaternio q;

    si (!forma->statua)
    {
        redde;
    }
    q = stereometria_quaternio_multiplicare(
        stereometria_quaternio_ex_axe(stereometria_vector(0.0f, 1.0f,
            0.0f), angulus),
        stereometria_quaternio_ex_axe(stereometria_vector(1.0f, 0.0f,
            0.0f), oscillatio));
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.sphaerae  = sphaerae;
    l.locatio   = stereometria_ex_trs(locus, q,
        stereometria_vector(1.0f, 1.0f, 1.0f));
    (vacuum)statua_locatae_addere(index, &l);
}

vacuum
campana_statuam_locare (
    constans CampanaStatua* c,
                       f32  x,
                       f32  y,
                       f32  z,
                       f32  d_x,
                       f32  d_z,
                       f32  oscillatio,
             StatuaLocatae* index)
{
    StereometriaVector locus    = stereometria_vector(x, y, z);
                   f32 angulus  = (f32)atan2((f64)-d_z, (f64)d_x);

    _locare(&c->aes, c->aeris_sphaerae, locus, angulus, oscillatio,
        index);
    _locare(&c->malleus, c->mallei_sphaerae, locus, angulus,
        oscillatio * MALLEI_MORA, index);
}
