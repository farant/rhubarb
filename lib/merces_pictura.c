/* merces_pictura.c - vide merces_pictura.h */

#include "merces_pictura.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define MERCIS_ALTUM  0.75f

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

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

interior b32
_formas_struere (
          Piscina* piscina,
    MercesPictura* p)
{
    StatuaStructor* s;
               s32  a;
               s32  b;
               s32  d;
               i32  k;

    /* crystallus: turris angusta facetis */
    s = statua_structor_creare(piscina);
    a = _color(s, 120.0f, 226.0f, 255.0f);
    b = _color(s, 214.0f, 248.0f, 255.0f);
    statua_structor_capsa(s, a, _v(0.0f, 0.12f, 0.0f), _v(0.26f, 0.42f,
        0.26f));
    statua_structor_capsa(s, a, _v(0.0f, 0.0f, 0.0f), _v(0.14f, 0.66f,
        0.14f));
    statua_structor_capsa(s, b, _v(0.15f, 0.05f, 0.08f), _v(0.1f, 0.3f,
        0.1f));
    statua_structor_capsa(s, b, _v(-0.14f, 0.08f, -0.06f), _v(0.1f,
        0.24f, 0.1f));
    si (!forma_locanda_finire(piscina, s,
        &p->formae[PECULIUM_CRYSTALLUS]))
    {
        redde FALSUM;
    }
    p->formae[PECULIUM_CRYSTALLUS].statua->materiae[a].emissiva = VERUM;
    p->formae[PECULIUM_CRYSTALLUS].statua->materiae[b].emissiva = VERUM;

    /* caligae altae */
    s = statua_structor_creare(piscina);
    a = _color(s, 150.0f, 84.0f, 200.0f);
    b = _color(s, 240.0f, 190.0f, 74.0f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 u = k ? 0.17f : -0.17f;

        statua_structor_capsa(s, b, _v(u, 0.0f, 0.06f), _v(0.22f, 0.1f,
            0.42f));
        statua_structor_capsa(s, a, _v(u, 0.1f, 0.08f), _v(0.2f, 0.14f,
            0.36f));
        statua_structor_capsa(s, a, _v(u, 0.2f, -0.04f), _v(0.2f, 0.3f,
            0.2f));
        statua_structor_capsa(s, b, _v(u, 0.48f, -0.04f), _v(0.25f,
            0.09f, 0.25f));
    }
    si (!forma_locanda_finire(piscina, s, &p->formae[PECULIUM_CALIGAE]))
    {
        redde FALSUM;
    }

    /* pinna */
    s = statua_structor_creare(piscina);
    a = _color(s, 244.0f, 246.0f, 252.0f);
    b = _color(s, 104.0f, 170.0f, 236.0f);
    per (k = ZEPHYRUM; k < VII; k++)
    {
        f32 l = 0.1f + 0.05f * (f32)(k < IV ? k : VII - k);

        statua_structor_capsa(s, k > IV ? b : a, _v((f32)k * 0.025f,
            0.12f + (f32)k * 0.09f, 0.0f), _v(l * 1.6f, 0.1f, 0.06f));
    }
    statua_structor_capsa(s, b, _v(0.0f, 0.0f, 0.0f), _v(0.05f, 0.2f,
        0.05f));
    si (!forma_locanda_finire(piscina, s, &p->formae[PECULIUM_PINNA]))
    {
        redde FALSUM;
    }

    /* calcei humiles alati */
    s = statua_structor_creare(piscina);
    a = _color(s, 232.0f, 72.0f, 60.0f);
    b = _color(s, 250.0f, 246.0f, 232.0f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 u = k ? 0.18f : -0.18f;
        f32 v = k ? 0.14f : -0.14f;

        statua_structor_capsa(s, b, _v(u, 0.0f, 0.0f), _v(0.22f, 0.08f,
            0.5f));
        statua_structor_capsa(s, a, _v(u, 0.08f, 0.02f), _v(0.2f, 0.15f,
            0.44f));
        statua_structor_capsa(s, a, _v(u, 0.2f, -0.12f), _v(0.2f, 0.12f,
            0.18f));
        statua_structor_capsa(s, b, _v(u + v, 0.22f, -0.16f), _v(0.05f,
            0.22f, 0.24f));
        statua_structor_capsa(s, b, _v(u + v, 0.36f, -0.28f), _v(0.05f,
            0.14f, 0.16f));
    }
    si (!forma_locanda_finire(piscina, s, &p->formae[PECULIUM_CALCEI]))
    {
        redde FALSUM;
    }

    /* fauces: foramen nigrum, ora saxea, dentes */
    s = statua_structor_creare(piscina);
    a = _color(s, 16.0f, 8.0f, 28.0f);
    b = _color(s, 146.0f, 96.0f, 196.0f);
    d = _color(s, 250.0f, 246.0f, 232.0f);
    _gleba(s, a, 0.0f, 0.1f, 0.0f, 0.3f, 0.05f);
    per (k = ZEPHYRUM; k < X; k++)
    {
        f32 angulus = 0.62831853f * (f32)k;
        f32 u       = (f32)sin((f64)angulus);
        f32 v       = (f32)cos((f64)angulus);

        _gleba(s, b, 0.35f * u, 0.1f, 0.35f * v, 0.12f, 0.1f);
        si (k % II == ZEPHYRUM)
        {
            statua_structor_capsa(s, d, _v(0.24f * u, 0.12f,
                0.24f * v), _v(0.07f, 0.13f, 0.07f));
        }
    }
    si (!forma_locanda_finire(piscina, s, &p->formae[PECULIUM_FAUCES]))
    {
        redde FALSUM;
    }

    /* baca */
    s = statua_structor_creare(piscina);
    a = _color(s, 236.0f, 64.0f, 92.0f);
    b = _color(s, 96.0f, 190.0f, 86.0f);
    _gleba(s, a, -0.13f, 0.18f, 0.0f, 0.17f, 0.18f);
    _gleba(s, a, 0.15f, 0.16f, 0.05f, 0.15f, 0.16f);
    _gleba(s, a, 0.0f, 0.32f, -0.05f, 0.15f, 0.15f);
    statua_structor_capsa(s, b, _v(0.0f, 0.46f, 0.0f), _v(0.05f, 0.18f,
        0.05f));
    statua_structor_capsa(s, b, _v(0.12f, 0.58f, 0.0f), _v(0.24f, 0.05f,
        0.14f));
    si (!forma_locanda_finire(piscina, s,
        &p->formae[PECULIUM_REMEDIUM]))
    {
        redde FALSUM;
    }
    redde VERUM;
}

b32
merces_picturam_struere (
    MercesPictura* p,
          Piscina* piscina)
{
    StatuaStructor* s;
               s32  a;
               s32  b;
               s32  c;

    memset(p, ZEPHYRUM, magnitudo(*p));
    si (!_formas_struere(piscina, p))
    {
        redde FALSUM;
    }
    s = statua_structor_creare(piscina);
    a = _color(s, 150.0f, 62.0f, 92.0f);
    b = _color(s, 240.0f, 200.0f, 110.0f);
    statua_structor_capsa(s, b, _v(0.0f, 0.0f, 0.0f), _v(1.2f, 0.03f,
        1.2f));
    statua_structor_capsa(s, a, _v(0.0f, 0.02f, 0.0f), _v(1.0f, 0.03f,
        1.0f));
    si (!forma_locanda_finire(piscina, s, &p->tapes))
    {
        redde FALSUM;
    }

    /* mensa humilis, tapete tecta cuius ora ante pendet */
    s = statua_structor_creare(piscina);
    a = _color(s, 150.0f, 62.0f, 92.0f);
    b = _color(s, 240.0f, 200.0f, 110.0f);
    c = _color(s, 112.0f, 74.0f, 44.0f);
    statua_structor_capsa(s, c, _v(0.0f, -0.7f, 0.0f), _v(0.74f, 0.7f
        + MERCIUM_MENSA_ALTUM - 0.04f, 0.74f));
    statua_structor_capsa(s, b, _v(0.0f, MERCIUM_MENSA_ALTUM - 0.17f,
        0.0f), _v(0.9f, 0.05f, 0.9f));
    statua_structor_capsa(s, a, _v(0.0f, MERCIUM_MENSA_ALTUM - 0.13f,
        0.0f), _v(0.86f, 0.13f, 0.86f));
    redde forma_locanda_finire(piscina, s, &p->mensa);
}

constans FormaLocanda*
merces_pictura_forma (
    constans MercesPictura* p,
               PeculiumRes  res)
{
    redde (i32)res < PECULIUM_RES && p->formae[res].statua
        ? &p->formae[res] : NIHIL;
}

vacuum
mercem_locare (
            StatuaLocatae* index,
    constans FormaLocanda* forma,
                      b32  stat,
                      b32  electa,
                      i32  k,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  basis,
                      f32  mundi)
{
    forma_locanda_addere(index, forma, x, y + (stat ? 0.05f + (electa
        ? 0.2f : 0.0f) : MERCIS_ALTUM + (electa ? 0.25f : 0.0f)
        + 0.06f * (f32)sin((f64)(mundi * 2.4f + (f32)k))), z,
        electa ? mundi * 3.0f : basis + 0.5f * (f32)sin(
            (f64)(mundi * 0.8f + (f32)k)));
}
