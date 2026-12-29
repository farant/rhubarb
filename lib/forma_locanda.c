/* forma_locanda.c - vide forma_locanda.h */

#include "forma_locanda.h"
#include "statua_mensura.h"
#include <string.h>

b32
forma_locanda_facere (
         Piscina* piscina,
          Statua* statua,
    FormaLocanda* forma)
{
    si (!statua)
    {
        redde FALSUM;
    }
    forma->scala     = 0.0f;
    forma->pes       = 0.0f;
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

b32
forma_locanda_finire (
           Piscina* piscina,
    StatuaStructor* structor,
      FormaLocanda* forma)
{
    redde forma_locanda_facere(piscina, statua_structor_finire(
        structor), forma);
}

b32
forma_locanda_vestire (
         Piscina* piscina,
          Statua* statua,
             f32  altitudo,
    FormaLocanda* forma)
{
    StatuaMensura m;

    si (   !forma_locanda_facere(piscina, statua, forma)
        || !statua_mensuram_capere(statua, forma->matrices, &m))
    {
        redde FALSUM;
    }
    forma->scala  = statua_scala_ad_altitudinem(&m, altitudo);
    forma->pes    = m.minimum.y;
    redde VERUM;
}

StereometriaMatrix
forma_locanda_locatio (
    constans FormaLocanda* forma,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  angulus)
{
    StereometriaMatrix m = stereometria_multiplicare(
        stereometria_translatio(stereometria_vector(x, y, z)),
        stereometria_rotatio_y(angulus));

    si (forma->scala > 0.0f)
    {
        m = stereometria_multiplicare(m, stereometria_ex_trs(
            stereometria_vector(0.0f, -forma->pes * forma->scala, 0.0f),
            stereometria_quaternio_identitas(),
            stereometria_vector(forma->scala, forma->scala,
                forma->scala)));
    }
    redde m;
}

vacuum
forma_locanda_addere (
           StatuaLocatae* index,
    constans FormaLocanda* forma,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  angulus)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.locatio   = forma_locanda_locatio(forma, x, y, z, angulus);
    (vacuum)statua_locatae_addere(index, &l);
}
