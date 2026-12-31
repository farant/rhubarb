/* lapis_natura.c - vide lapis_natura.h */

#include "lapis_natura.h"
#include "genitor.h"
#include "genitor_acer.h"
#include "genitor_conifera.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI  3.14159265f

f32
natura_fors (
    i32* status)
{
    *status = *status * 1664525u + 1013904223u;
    redde (f32)((*status >> VIII) & 0xFFFFu) / 65536.0f;
}

f32
natura_inter (
     i32* status,
     f32  minimum,
     f32  maximum)
{
    redde minimum + (maximum - minimum) * natura_fors(status);
}

/* caespes: laminae triangulae ex medio */
interior b32
_herbam_struere (
    LapisNatura* n,
        Piscina* piscina,
            i32  index)
{
    StatuaStructor* s       = statua_structor_creare(piscina);
               i32  status  = index * 977u + V;
               s32  viride = statua_structor_materia(s, 96.0f + 14.0f
                   * (f32)index, 126.0f, 54.0f, VERUM);
               s32 obscurum = statua_structor_materia(s, 74.0f, 104.0f,
                   44.0f, VERUM);
               i32 k;

    (vacuum)statua_structor_materiam_ventilare(s, viride, 1.0f, 0.6f);
    (vacuum)statua_structor_materiam_ventilare(s, obscurum, 1.0f, 0.6f);
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        f32 a   = natura_inter(&status, 0.0f, 2.0f * PI);
        f32 r   = natura_inter(&status, 0.01f, 0.09f);
        f32 h   = natura_inter(&status, 0.14f, 0.32f);
        f32 l   = 0.016f;
        f32 cx  = (f32)cos((f64)a);
        f32 cz  = (f32)sin((f64)a);
        f32 e   = r + h * natura_inter(&status, 0.15f, 0.55f);

        statua_structor_triangulum(s, k % III == ZEPHYRUM ? obscurum
            : viride,
            stereometria_vector(cx * r - cz * l, -0.02f, cz * r + cx
            * l), stereometria_vector(cx * r + cz * l, -0.02f, cz * r
            - cx * l), stereometria_vector(cx * e, h, cz * e),
            stereometria_vector(0.0f, 0.0f, 0.0f), NIHIL);
    }
    redde forma_locanda_finire(piscina, s,
        &n->herbae[index]);
}

b32
natura_glebam_struere (
         Piscina* piscina,
             f32  rubrum,
             f32  viride,
             f32  caeruleum,
             f32  planities,
             i32  semen,
             b32  lucens,
             b32  sine_umbra,
    FormaLocanda* forma)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  m = statua_structor_materia(s, rubrum, viride,
                   caeruleum, FALSUM);

    statua_structor_gleba(s, m, stereometria_vector(0.0f, 0.0f, 0.0f),
        stereometria_vector(1.0f, planities, 0.9f), 0.4f, semen);
    si (!forma_locanda_finire(piscina, s, forma))
    {
        redde FALSUM;
    }
    forma->statua->materiae[ZEPHYRUM].emissiva = lucens;
    /* volantia umbram non iaciunt: maculae turbidae in facie essent */
    forma->statua->materiae[ZEPHYRUM].sine_umbra = sine_umbra;
    redde VERUM;
}

interior b32
_arborem_gignere (
              Piscina* piscina,
     constans Genitor* genitor,
                  i32  semen,
                  f32  aetas,
         FormaLocanda* forma)
{
    GenitorPetitio petitio;

    genitor_petitio_ordinaria(genitor, &petitio);
    petitio.semen        = semen;
    petitio.tempus_anni  = 1.9f;       /* autumnus incipit */
    (vacuum)genitor_valorem_ponere(genitor, &petitio,
        genitor_parametrum_invenire(genitor, "aetas"), aetas);
    redde forma_locanda_facere(piscina, genitor_gignere(genitor,
        &petitio, piscina), forma);
}

b32
lapis_naturam_struere (
    LapisNatura* n,
        Piscina* piscina)
{
    b32 bona;
    i32 k;

    bona = _arborem_gignere(piscina, genitor_picea(), IV, 0.55f,
            &n->arbores[ZEPHYRUM])
        && _arborem_gignere(piscina, genitor_picea(), IX, 0.35f,
            &n->arbores[I])
        && _arborem_gignere(piscina, genitor_acer(), VII, 0.45f,
            &n->arbores[II])
        && _arborem_gignere(piscina, genitor_acer(), XX, 0.3f,
            &n->arbores[III])
        && natura_glebam_struere(piscina, 124.0f, 119.0f, 110.0f, 0.62f,
            V, FALSUM, FALSUM, &n->saxa[ZEPHYRUM])
        && natura_glebam_struere(piscina, 82.0f, 112.0f, 50.0f, 0.4f,
            XII, FALSUM, FALSUM, &n->saxa[I]);
    per (k = ZEPHYRUM; bona && k < NATURAE_HERBARUM; k++)
    {
        bona = _herbam_struere(n, piscina, k);
    }
    redde bona;
}

vacuum
natura_locare (
            StatuaLocatae* index,
    constans FormaLocanda* forma,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  angulus,
                      f32  scala)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.locatio   = stereometria_ex_trs(stereometria_vector(x, y, z),
        stereometria_quaternio_ex_axe(stereometria_vector(0.0f, 1.0f,
        0.0f), angulus), stereometria_vector(scala, scala, scala));
    (vacuum)statua_locatae_addere(index, &l);
}

vacuum
natura_saxum_locare (
    constans LapisNatura* n,
           StatuaLocatae* index,
                     f32  x,
                     f32  z,
                     f32  angulus,
                     f32  scala)
{
    natura_locare(index, &n->saxa[ZEPHYRUM], x, scala * 0.15f, z,
        angulus, scala);
    natura_locare(index, &n->saxa[I], x - 0.1f * scala, scala * 0.55f,
        z, angulus, scala * 0.72f);
}

StatuaPictrixLux
natura_lux (
    f32 mundi)
{
    StatuaPictrixLux l = statua_pictrix_lux_ordinaria();

    /* sol vespertinus humilis, silva caligine tepida */
    l.sol[ZEPHYRUM]       = 2.75f;
    l.sol[I]              = 2.20f;
    l.sol[II]             = 1.55f;
    l.caelum[ZEPHYRUM]    = 0.30f;
    l.caelum[I]           = 0.36f;
    l.caelum[II]          = 0.50f;
    l.zenith[ZEPHYRUM]    = 0.20f;
    l.zenith[I]           = 0.33f;
    l.zenith[II]          = 0.56f;
    l.horizon[ZEPHYRUM]   = 0.92f;
    l.horizon[I]          = 0.74f;
    l.horizon[II]         = 0.52f;
    l.nebula[ZEPHYRUM]    = 0.80f;
    l.nebula[I]           = 0.68f;
    l.nebula[II]          = 0.50f;
    l.nebulae_densitas    = 0.022f;
    l.nebulae_casus       = 0.10f;
    l.umbrarum_distantia  = 20.0f;
    l.tempus              = mundi;
    l.ventus[ZEPHYRUM]    = 0.05f;
    l.ventus[I]           = 0.03f;
    l.marginum_umbra      = 0.35f;
    redde l;
}
