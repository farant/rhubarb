/* statua_mensura.c - vide statua_mensura.h */

#include "statua_mensura.h"
#include <string.h>

interior b32
_pendet (
    constans Statua* statua,
                s32  nodus,
                s32  radix)
{
    dum (nodus >= ZEPHYRUM && nodus != radix)
    {
        nodus = statua->nodi[nodus].parens;
    }
    redde nodus >= ZEPHYRUM;
}

b32
statua_mensuram_capere (
                constans Statua* statua,
    constans StereometriaMatrix* matrices,
                  StatuaMensura* mensura)
{
    redde statua_mensuram_rami_capere(statua, matrices, -1, mensura);
}

b32
statua_mensuram_rami_capere (
                constans Statua* statua,
    constans StereometriaMatrix* matrices,
                            s32  radix,
                  StatuaMensura* mensura)
{
    b32 aliquid = FALSUM;
    i32 n;
    i32 j;
    i32 k;

    memset(mensura, ZEPHYRUM, magnitudo(*mensura));
    per (n = ZEPHYRUM; n < statua->nodorum; n++)
    {
        constans StatuaRete* rete;

        si (   statua->nodi[n].rete < ZEPHYRUM
            || (radix >= ZEPHYRUM && !_pendet(statua, (s32)n, radix)))
        {
            perge;
        }
        rete = &statua->retia[statua->nodi[n].rete];
        per (j = ZEPHYRUM; j < rete->partium; j++)
        {
            constans StatuaPars* pars =
                &statua->partes[rete->pars_prima + j];

            per (k = ZEPHYRUM; k < pars->indicum; k++)
            {
                i32 vertex = statua->indices[pars->index_primus + k]
                    * III;
                StereometriaVector p =
                    stereometria_punctum_transformare(matrices[n],
                    stereometria_vector(statua->positiones[vertex],
                        statua->positiones[vertex + I],
                        statua->positiones[vertex + II]), NIHIL);

                si (!aliquid)
                {
                    mensura->minimum  = p;
                    mensura->maximum  = p;
                    aliquid           = VERUM;
                    perge;
                }
                mensura->minimum.x = p.x < mensura->minimum.x ? p.x
                    : mensura->minimum.x;
                mensura->minimum.y = p.y < mensura->minimum.y ? p.y
                    : mensura->minimum.y;
                mensura->minimum.z = p.z < mensura->minimum.z ? p.z
                    : mensura->minimum.z;
                mensura->maximum.x = p.x > mensura->maximum.x ? p.x
                    : mensura->maximum.x;
                mensura->maximum.y = p.y > mensura->maximum.y ? p.y
                    : mensura->maximum.y;
                mensura->maximum.z = p.z > mensura->maximum.z ? p.z
                    : mensura->maximum.z;
            }
        }
    }
    redde aliquid;
}

f32
statua_scala_ad_altitudinem (
    constans StatuaMensura* mensura,
                       f32  altitudo)
{
    redde mensura->maximum.y > mensura->minimum.y
        ? altitudo / (mensura->maximum.y - mensura->minimum.y) : 1.0f;
}

interior b32
_continet (
                chorda  titulus,
    constans character* fragmentum)
{
    i32 longitudo = (i32)strlen(fragmentum);
    i32 k;

    per (k = ZEPHYRUM; k + longitudo <= titulus.mensura; k++)
    {
        si (memcmp(titulus.datum + k, fragmentum,
            (memoriae_index)longitudo) == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

s32
statua_cyclum_invenire (
       constans Statua* statua,
    constans character* fragmentum,
    constans character* sine)
{
    i32 k;

    per (k = ZEPHYRUM; k < statua->cyclorum; k++)
    {
        si (   _continet(statua->cycli[k].titulus, fragmentum)
            && (!sine || !_continet(statua->cycli[k].titulus, sine)))
        {
            redde (s32)k;
        }
    }
    redde -I;
}
