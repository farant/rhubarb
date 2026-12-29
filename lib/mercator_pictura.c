/* mercator_pictura.c - vide mercator_pictura.h */

#include "mercator_pictura.h"
#include "statua_mensura.h"
#include <math.h>
#include <string.h>

#define PI            3.14159265f
#define FLAMMAE       MERCATORIS_FLAMMAE
#define MERCATORIS_ALTITUDO  1.85f /* cum pilleo; personae 1.6 */
#define MERCATORIS_MISCENDI  0.22f
#define SALUTANDI     5.0f         /* accedentem salutat */
#define OBLIVISCENDI  8.0f         /* abeuntem iterum salutabit */
#define CONVERTENDI   0.95f        /* summum ab oculo */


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

/* corpus, cupula, pediculus */
vacuum
mercator_glandem_addere (
    StatuaStructor* s,
               f32  y,
               f32  k)
{
    s32 corpus = _color(s, 226.0f, 152.0f, 58.0f);
    s32 cupula = _color(s, 122.0f, 78.0f, 42.0f);

    _gleba(s, corpus, 0.0f, y, 0.0f, 0.17f * k, 0.22f * k);
    _gleba(s, cupula, 0.0f, y + 0.12f * k, 0.0f, 0.2f * k, 0.11f * k);
    statua_structor_capsa(s, cupula, _v(0.0f, y + 0.2f * k, 0.0f),
        _v(0.06f * k, 0.12f * k, 0.06f * k));
}

/* sciurus cucullatus: glandibus nimirum studet */
interior b32
_mercatorem_struere (
         Piscina* piscina,
    FormaLocanda* forma)
{
    StatuaStructor* s       = statua_structor_creare(piscina);
               s32  pilus   = _color(s, 178.0f, 98.0f, 54.0f);
               s32  albus   = _color(s, 244.0f, 224.0f, 194.0f);
               s32  vestis  = _color(s, 58.0f, 116.0f, 112.0f);
               s32  aurum   = _color(s, 240.0f, 190.0f, 74.0f);
               s32  niger   = _color(s, 24.0f, 20.0f, 24.0f);
               i32  k;

    _gleba(s, vestis, 0.0f, 0.5f, 0.0f, 0.42f, 0.55f);
    _gleba(s, albus, 0.0f, 0.62f, 0.2f, 0.26f, 0.34f);
    _gleba(s, pilus, 0.0f, 1.2f, 0.06f, 0.36f, 0.33f);
    _gleba(s, albus, 0.0f, 1.1f, 0.34f, 0.17f, 0.13f);
    _gleba(s, niger, 0.0f, 1.16f, 0.5f, 0.05f, 0.04f);
    /* cauda */
    _gleba(s, pilus, 0.0f, 0.5f, -0.5f, 0.24f, 0.36f);
    _gleba(s, pilus, 0.0f, 0.95f, -0.68f, 0.28f, 0.4f);
    _gleba(s, albus, 0.0f, 1.38f, -0.6f, 0.2f, 0.24f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 u = k ? 1.0f : -1.0f;

        _gleba(s, niger, u * 0.15f, 1.27f, 0.35f, 0.05f, 0.07f);
        statua_structor_capsa(s, pilus, _v(u * 0.2f, 1.4f, 0.0f),
            _v(0.13f, 0.28f, 0.1f));
        _gleba(s, pilus, u * 0.36f, 0.72f, 0.2f, 0.12f, 0.12f);
        statua_structor_capsa(s, pilus, _v(u * 0.18f, 0.0f, 0.12f),
            _v(0.2f, 0.12f, 0.34f));
    }
    statua_structor_capsa(s, aurum, _v(0.0f, 0.9f, 0.0f),
        _v(0.6f, 0.1f, 0.5f));
    redde forma_locanda_finire(piscina, s, forma);
}

interior b32
_ignem_struere (
                Piscina* piscina,
        MercatorPictura* p)
{
    StatuaStructor* s       = statua_structor_creare(piscina);
               s32  lapis   = _color(s, 112.0f, 118.0f, 130.0f);
               s32  lignum  = _color(s, 104.0f, 66.0f, 40.0f);
               i32  k;
               i32  j;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 a = (f32)k * PI * 0.25f;

        _gleba(s, lapis, 0.42f * (f32)cos((f64)a), 0.05f,
            0.42f * (f32)sin((f64)a), 0.13f, 0.12f);
    }
    statua_structor_capsa(s, lignum, _v(0.0f, 0.02f, 0.0f), _v(0.62f,
        0.12f, 0.13f));
    statua_structor_capsa(s, lignum, _v(0.0f, 0.1f, 0.0f), _v(0.13f,
        0.12f, 0.62f));
    si (!forma_locanda_finire(piscina, s, &p->focus))
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j < FLAMMAE; j++)
    {
        s32 rubra;
        s32 flava;
        f32 u = (f32)j * 0.09f;

        s      = statua_structor_creare(piscina);
        rubra  = _color(s, 255.0f, 128.0f, 44.0f);
        flava  = _color(s, 255.0f, 220.0f, 120.0f);
        _gleba(s, rubra, 0.0f, 0.36f, 0.0f, 0.22f, 0.26f + u);
        _gleba(s, rubra, 0.1f - u, 0.6f + u, 0.03f, 0.11f, 0.2f);
        _gleba(s, rubra, -0.12f, 0.46f, u * 0.5f, 0.1f, 0.18f + u);
        _gleba(s, flava, 0.0f, 0.3f, 0.1f, 0.13f, 0.17f);
        si (!forma_locanda_finire(piscina, s, &p->flammae[j]))
        {
            redde FALSUM;
        }
        p->flammae[j].statua->materiae[rubra].emissiva = VERUM;
        p->flammae[j].statua->materiae[flava].emissiva = VERUM;
    }
    redde VERUM;
}

/* glandibus plena */
interior b32
_cistam_struere (
         Piscina* piscina,
    FormaLocanda* forma)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  a = _color(s, 150.0f, 104.0f, 62.0f);
               s32  b = _color(s, 112.0f, 74.0f, 44.0f);

    statua_structor_capsa(s, a, _v(0.0f, 0.0f, 0.0f), _v(0.78f, 0.5f,
        0.78f));
    statua_structor_capsa(s, b, _v(0.0f, 0.1f, 0.0f), _v(0.84f, 0.1f,
        0.84f));
    statua_structor_capsa(s, b, _v(0.0f, 0.42f, 0.0f), _v(0.84f, 0.1f,
        0.84f));
    mercator_glandem_addere(s, 0.66f, 1.2f);
    redde forma_locanda_finire(piscina, s, forma);
}

b32
mercator_picturam_struere (
    MercatorPictura* p,
            Piscina* piscina)
{
    memset(p, ZEPHYRUM, magnitudo(*p));
    redde _mercatorem_struere(piscina, &p->mercator)
        && _ignem_struere(piscina, p)
        && _cistam_struere(piscina, &p->cista);
}

constans character*
mercator_statuae_via (vacuum)
{
    redde "statuae/merchant-badger.glb";
}

b32
mercator_picturam_vestire (
    MercatorPictura* p,
            Piscina* piscina,
             Statua* statua)
{
    hic_manens constans character* constans CYCLI[NEGOTIORUM] = {
        "idle", "greet", "sale"
    };
    FormaLocanda f;
             i32 k;

    si (   !p || !statua || !forma_locanda_vestire(piscina, statua,
        MERCATORIS_ALTITUDO, &f))
    {
        redde FALSUM;
    }
    p->vivit = VERUM;
    per (k = ZEPHYRUM; k < NEGOTIORUM; k++)
    {
        p->cycli[k] = statua_cyclum_invenire(statua, CYCLI[k], NIHIL);
        si (p->cycli[k] < ZEPHYRUM)
        {
            p->vivit = FALSUM;
        }
    }
    p->mercator = f;
    redde VERUM;
}


/* ==================================================
 * Actus
 * ================================================== */

interior vacuum
_negotium_incipere (
    MercatorActus* q,
              i32  negotium,
              f32  mundi)
{
    q->prius         = q->negotium;
    q->tempus_prius  = q->tempus;
    q->negotium      = negotium;
    q->ab            = mundi;
}

vacuum
mercator_actum_renovare (
    MercatorPictura* p,
                i32  venditae,
                f32  mundi)
{
    MercatorActus* q = &p->actus;

    q->venditae   = venditae;
    q->salutatum  = FALSUM;
    q->negotium   = NEGOTIUM_QUIES;
    q->prius      = NEGOTIUM_QUIES;
    q->ab         = mundi - MERCATORIS_MISCENDI;
    q->gyrus      = 0.0f;
    q->mundi      = mundi;
}

vacuum
mercator_actum_gradui (
    MercatorPictura* p,
                f32  distantia,
                f32  angulus,
                i32  venditae,
                f32  mundi)
{
      MercatorActus* q       = &p->actus;
    constans Statua* statua  = p->mercator.statua;
                f32  petitum;
                f32  dt;
                f32  duratio;
                f32  pondus;

    si (!p->vivit)
    {
        redde;
    }
    si (mundi < q->mundi || venditae < q->venditae)
    {
        mercator_actum_renovare(p, venditae, mundi);
    }
    dt       = mundi - q->mundi;
    petitum  = distantia > OBLIVISCENDI ? 0.0f
        : angulus > CONVERTENDI ? CONVERTENDI
        : angulus < -CONVERTENDI ? -CONVERTENDI : angulus;
    q->gyrus += (petitum - q->gyrus) * (dt > 0.2f ? 1.0f : dt * 5.0f);
    q->mundi = mundi;

    duratio = statua->cycli[p->cycli[q->negotium]].duratio;
    si (venditae > q->venditae)
    {
        _negotium_incipere(q, NEGOTIUM_VENDITIO, mundi);
        q->salutatum = VERUM;
    }
    alioquin si (!q->salutatum && distantia < SALUTANDI)
    {
        _negotium_incipere(q, NEGOTIUM_SALUS, mundi);
        q->salutatum = VERUM;
    }
    alioquin si (   q->negotium   != NEGOTIUM_QUIES
                 && mundi - q->ab >= duratio)
    {
        _negotium_incipere(q, NEGOTIUM_QUIES, mundi);
    }
    alioquin si (distantia > OBLIVISCENDI)
    {
        q->salutatum = FALSUM;
    }
    q->venditae  = venditae;
    duratio      = statua->cycli[p->cycli[q->negotium]].duratio;
    q->tempus    = (f32)fmod((f64)(mundi - q->ab), (f64)duratio);
    pondus       = (mundi - q->ab) / MERCATORIS_MISCENDI;
    si (pondus >= 1.0f)
    {
        statua_positura(statua, p->cycli[q->negotium], q->tempus,
            p->mercator.matrices);
        redde;
    }
    statua_positura_mixta(statua, p->cycli[q->prius],
        q->tempus_prius, p->cycli[q->negotium], q->tempus, pondus,
        p->mercator.matrices);
}


/* ==================================================
 * Locare
 * ================================================== */

vacuum
mercator_locare (
    constans MercatorPictura* p,
               StatuaLocatae* index,
                         f32  x,
                         f32  y,
                         f32  z,
                         f32  basis,
                         f32  mundi)
{
    si (p->vivit)
    {
        forma_locanda_addere(index, &p->mercator, x, y, z,
            basis + p->actus.gyrus);
        redde;
    }
    /* leniter nutat */
    forma_locanda_addere(index, &p->mercator, x, y + 0.03f * (1.0f
        + (f32)sin((f64)(mundi * 2.2f))), z, basis);
}

vacuum
mercator_focum_locare (
    constans MercatorPictura* p,
               StatuaLocatae* index,
                         f32  x,
                         f32  y,
                         f32  z,
                         f32  angulus,
                         f32  mundi)
{
    i32 k = (i32)(mundi * 9.0f);

    forma_locanda_addere(index, &p->focus, x, y, z, angulus);
    forma_locanda_addere(index, &p->flammae[k % FLAMMAE], x, y, z,
        (f32)(k % VII) * 0.9f);
}
