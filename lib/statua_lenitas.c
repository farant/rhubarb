/* statua_lenitas.c - vide statua_lenitas.h */

#include "statua_lenitas.h"
#include <math.h>
#include <string.h>

#define NULLUS 0xFFFFFFFFu

interior i32
_dispersio (
    constans f32* p)
{
    i32 o[III];

    memcpy(o, p, magnitudo(o));
    redde (o[ZEPHYRUM] * 73856093u) ^ (o[I] * 19349663u)
        ^ (o[II] * 83492791u) ^ (o[ZEPHYRUM] >> XV) ^ (o[II] >> XIII);
}

b32
statua_normales_lenire (
     Statua* statua,
        f32  cosinus,
    Piscina* labor)
{
    i32* capita;
    i32* proximi;    /* anguli triangulorum in eodem loco */
    f32* planae;     /* III per triangulum, area ponderatae */
    f32* novae;
    i32  alvei = I;
    i32  triangula;
    i32  k;
    i32  a;

    si (   !statua || !labor || !statua->positiones || !statua->normales
        || !statua->indices || statua->indicum < III)
    {
        redde FALSUM;
    }
    triangula = statua->indicum / III;
    dum (alvei < statua->indicum)
    {
        alvei *= II;
    }
    capita   = (i32*)piscina_allocare(labor, (memoriae_index)alvei
        * magnitudo(i32));
    proximi  = (i32*)piscina_allocare(labor,
        (memoriae_index)statua->indicum * magnitudo(i32));
    planae   = (f32*)piscina_allocare(labor,
        (memoriae_index)triangula * III * magnitudo(f32));
    novae    = (f32*)piscina_allocare(labor,
        (memoriae_index)statua->verticum * III * magnitudo(f32));
    si (!capita || !proximi || !planae || !novae)
    {
        redde FALSUM;
    }
    memset(capita, 0xFF, (memoriae_index)alvei * magnitudo(i32));
    memcpy(novae, statua->normales, (memoriae_index)statua->verticum
        * III * magnitudo(f32));
    per (k = ZEPHYRUM; k < triangula; k++)
    {
        constans i32* v = statua->indices + k * III;
        constans f32* p = statua->positiones + v[ZEPHYRUM] * III;
        constans f32* q = statua->positiones + v[I] * III;
        constans f32* r = statua->positiones + v[II] * III;
        constans f32* n = statua->normales + v[ZEPHYRUM] * III;
                 f32  x = (q[I] - p[I]) * (r[II] - p[II])
                     - (q[II] - p[II]) * (r[I] - p[I]);
        f32 y = (q[II] - p[II]) * (r[ZEPHYRUM] - p[ZEPHYRUM])
            - (q[ZEPHYRUM] - p[ZEPHYRUM]) * (r[II] - p[II]);
        f32 z = (q[ZEPHYRUM] - p[ZEPHYRUM]) * (r[I] - p[I])
            - (q[I] - p[I]) * (r[ZEPHYRUM] - p[ZEPHYRUM]);
        f32 signum = x * n[ZEPHYRUM] + y * n[I] + z * n[II] < 0.0f
            ? -1.0f : 1.0f;

        planae[k * III]       = x * signum;
        planae[k * III + I]   = y * signum;
        planae[k * III + II]  = z * signum;
        per (a = ZEPHYRUM; a < III; a++)
        {
            i32 locus = _dispersio(statua->positiones + v[a] * III)
                & (alvei - I);

            proximi[k * III + a]  = capita[locus];
            capita[locus]         = k * III + a;
        }
    }
    per (k = ZEPHYRUM; k < statua->verticum; k++)
    {
        constans f32* p = statua->positiones + k * III;
        constans f32* n = statua->normales + k * III;
                 f32  summa[III];
                 f32  longa;
                 i32  t;

        memset(summa, ZEPHYRUM, magnitudo(summa));
        per (t = capita[_dispersio(p) & (alvei - I)]; t != NULLUS;
            t = proximi[t])
        {
            constans f32* f = planae + t / III * III;

            si (memcmp(p, statua->positiones + statua->indices[t] * III,
                    III * magnitudo(f32)) != ZEPHYRUM)
            {
                perge;
            }
            longa = (f32)sqrt((f64)(f[ZEPHYRUM] * f[ZEPHYRUM]
                + f[I] * f[I] + f[II] * f[II]));
            si (f[ZEPHYRUM] * n[ZEPHYRUM] + f[I] * n[I] + f[II] * n[II]
                < cosinus * longa)
            {
                perge;
            }
            summa[ZEPHYRUM]  += f[ZEPHYRUM];
            summa[I]         += f[I];
            summa[II]        += f[II];
        }
        longa = (f32)sqrt((f64)(summa[ZEPHYRUM] * summa[ZEPHYRUM]
            + summa[I] * summa[I] + summa[II] * summa[II]));
        si (longa > 0.0000001f)
        {
            novae[k * III]       = summa[ZEPHYRUM] / longa;
            novae[k * III + I]   = summa[I] / longa;
            novae[k * III + II]  = summa[II] / longa;
        }
    }
    memcpy(statua->normales, novae, (memoriae_index)statua->verticum
        * III * magnitudo(f32));
    redde VERUM;
}
