/* pannus_lusoris.c - vide pannus_lusoris.h */

#include "pannus_lusoris.h"
#include "heros_pannus.h"
#include "pannus_statua.h"
#include <string.h>

#define MORA_MAXIMA  250   /* ms: ultra, tempus perditum neglegitur */

structura PannusLusoris {
               Piscina* piscina;     /* vestis unius */
          constans f32* forma;       /* positiones figurae; NIHIL: nulla
                                      * adhuc iudicata. Figura tincta
                                      * formam cum sua communem habet */
                    i32  nodorum;
           PannusStatua* vestis;     /* NIHIL: figura caret */
     StereometriaMatrix* matrices;
                    s64  prius;
                    b32  suspensa;
};

PannusLusoris*
pannus_lusoris_creare (
    Piscina* piscina)
{
    PannusLusoris* p =
        (PannusLusoris*)piscina_conari_allocare_ordinatum(
        piscina, magnitudo(PannusLusoris), VIII);

    si (p)
    {
        memset(p, ZEPHYRUM, magnitudo(*p));
        p->piscina = piscina_generare_dynamicum("pannus_lusoris",
            I << XX);
    }
    redde p && p->piscina ? p : NIHIL;
}

vacuum
pannus_lusoris_exuere (
    PannusLusoris* p,
    StatuaPictrix* sp)
{
    StatuaLocata velum;

    si (!p)
    {
        redde;
    }
    si (p->vestis)
    {
        /* ante piscinam vacatam: vestis nova eodem loco nasci potest */
        pannus_statua_locare(p->vestis, &velum);
        statua_pictrix_dimittere(sp, velum.statua);
    }
    piscina_vacare(p->piscina);
    p->vestis    = NIHIL;
    p->forma     = NIHIL;
    p->matrices  = NIHIL;
}

vacuum
pannus_lusoris_destruere (
    PannusLusoris* p,
    StatuaPictrix* sp)
{
    si (p && p->piscina)
    {
        pannus_lusoris_exuere(p, sp);
        piscina_destruere(p->piscina);
        p->piscina = NIHIL;
    }
}

interior vacuum
_induere (
      PannusLusoris* p,
      StatuaPictrix* sp,
    constans Statua* figura,
    constans chorda* tituli)
{
    pannus_lusoris_exuere(p, sp);
    p->forma    = figura->positiones;
    p->nodorum  = figura->nodorum;
    p->vestis   = heros_pannus_creare(p->piscina, figura, tituli);
    p->matrices  = p->vestis
        ? (StereometriaMatrix*)piscina_conari_allocare_ordinatum(
            p->piscina, (memoriae_index)figura->nodorum
                * magnitudo(StereometriaMatrix), VIII) : NIHIL;
    p->vestis    = p->matrices ? p->vestis : NIHIL;
}

b32
pannus_lusoris_vestire (
       PannusLusoris* p,
       StatuaPictrix* sp,
    constans  chorda* tituli,
                 s64  ms,
        StatuaLocata* l,
        StatuaLocata* velum)
{
    s64 mora;

    si (!p || !p->piscina || !l->statua || !l->matrices)
    {
        redde FALSUM;
    }
    si (   p->forma   != l->statua->positiones
        || p->nodorum != l->statua->nodorum)
    {
        _induere(p, sp, l->statua, tituli);
        p->prius = ms;
    }
    si (!p->vestis)
    {
        redde FALSUM;
    }
    mora      = ms - p->prius;
    mora      = mora < 0 ? 0 : mora > MORA_MAXIMA ? MORA_MAXIMA : mora;
    p->prius  = ms;
    pannus_statua_suspendere(p->vestis, p->suspensa);
    pannus_statua_gradi(p->vestis, l->matrices, &l->locatio,
        stereometria_vector(0.0f, 0.0f, 0.0f), (f32)mora / 1000.0f);
    pannus_statua_tingere(p->vestis, l->statua);
    pannus_statua_locare(p->vestis, velum);
    si (!statua_pictrix_renovare(sp, velum->statua))
    {
        redde FALSUM;
    }
    memcpy(p->matrices, l->matrices, (memoriae_index)l->statua->nodorum
        * magnitudo(StereometriaMatrix));
    pannus_statua_innixum_ponere(p->vestis, p->matrices, &l->locatio);
    pannus_statua_celare(p->vestis, p->matrices);
    l->matrices = p->matrices;
    redde VERUM;
}

vacuum
pannus_lusoris_suspendere (
    PannusLusoris* p,
              b32  suspensa)
{
    si (p)
    {
        p->suspensa = suspensa;
    }
}
