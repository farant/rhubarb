/* harena_lateris_formae.c - vide harena_lateris_formae.h */

#include "harena_lateris_formae.h"
#include <math.h>
#include <string.h>

/* idem ordo ac harena_hypogeum_pictura.c: glaucum, muscosum,
 * violaceum, rubiginosum */
hic_manens constans f32 COLORES[HARENA_PALLIA][III] = {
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

b32
harena_formam_finire (
           Piscina* piscina,
    StatuaStructor* s,
             HarenaForma* forma,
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

s32
harena_forma_lapis (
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

/* postis cum lucerna; accensa: flamma ipsa lucet */
b32
harena_formam_lucernae (
          Piscina* piscina,
      HarenaForma* forma,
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
    redde harena_formam_finire(piscina, s, forma,
        accensa ? flamma : -I);
}

/* ostium cum gradibus deorsum: finis soli */
s32
harena_formam_scalae (
    StatuaStructor* s,
               i32  pallium)
{
    s32 lapis   = harena_forma_lapis(s, pallium, 128.0f, 140.0f, 158.0f,
        1.0f);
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

vacuum
harena_formam_locare (
           StatuaLocatae* index,
    constans HarenaForma* forma,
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

vacuum
harena_formam_inclinare (
           StatuaLocatae* index,
    constans HarenaForma* forma,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  angulus)
{
             StatuaLocata l;
    StereometriaQuaternio q;

    memset(&l, ZEPHYRUM, magnitudo(l));
    q.x         = 0.0f;
    q.y         = 0.0f;
    q.z         = (f32)sin((f64)(angulus * 0.5f));
    q.w         = (f32)cos((f64)(angulus * 0.5f));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.locatio   = stereometria_ex_trs(_v(x, y, z), q, _v(1.0f, 1.0f,
        1.0f));
    (vacuum)statua_locatae_addere(index, &l);
}

interior StereometriaQuaternio
_quaternio (
    f32 x,
    f32 y,
    f32 z,
    f32 angulus)
{
    StereometriaQuaternio q;
                      f32 s = (f32)sin((f64)(angulus * 0.5f));

    q.x = x * s;
    q.y = y * s;
    q.z = z * s;
    q.w = (f32)cos((f64)(angulus * 0.5f));
    redde q;
}

vacuum
harena_formam_vertere (
           StatuaLocatae* index,
    constans HarenaForma* forma,
      StereometriaVector  locus,
                     f32  directio,
                     f32  devexitas,
                     f32  clivus)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.locatio   = stereometria_ex_trs(locus,
        stereometria_quaternio_multiplicare(_quaternio(0.0f, 1.0f, 0.0f,
            -directio), stereometria_quaternio_multiplicare(_quaternio(
            1.0f, 0.0f, 0.0f, devexitas), _quaternio(0.0f, 0.0f, 1.0f,
            clivus))), _v(1.0f, 1.0f, 1.0f));
    (vacuum)statua_locatae_addere(index, &l);
}
