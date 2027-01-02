/* incola_faber.c - vide incola_faber.h */

#include "incola_faber.h"
#include "heros_plagula.h"
#include "incola_motus.h"
#include "statua_copia.h"
#include <string.h>

/* ordine IncolaeFabriCyclus */
hic_manens constans character* constans TITULI[INCOLAE_FABRI_CYCLI] = {
    "idle", "walk", "otium_loquitur", "otium_ferrum_calefacit",
    "otium_incudem_tundit"
};

Statua*
incola_fabrum_struere (
    Piscina* piscina)
{
    StatuaCyclus  cycli[INCOLAE_FABRI_CYCLI];
         Piscina* labor;
          Statua* plena;
          Statua* copia = NIHIL;
          Statua  contracta;
             i32  k;
             i32  j;

    si (!piscina)
    {
        redde NIHIL;
    }
    labor = piscina_generare_dynamicum("incola_faber", M * M);
    si (!labor)
    {
        redde NIHIL;
    }
    plena = heros_infixam_struere("smith", labor);
    per (k = ZEPHYRUM; plena && k < (i32)INCOLAE_FABRI_CYCLI; k++)
    {
        per (j = ZEPHYRUM; j < plena->cyclorum
            && !chorda_aequalis_literis(plena->cycli[j].titulus,
                TITULI[k]); j++)
        {
        }
        si (j == plena->cyclorum)
        {
            plena = NIHIL;
            frange;
        }
        cycli[k] = plena->cycli[j];
    }
    si (plena)
    {
        contracta           = *plena;
        contracta.cycli     = cycli;
        contracta.cyclorum  = (i32)INCOLAE_FABRI_CYCLI;
        copia = statua_copiare(&contracta, NIHIL, ZEPHYRUM, piscina);
    }
    piscina_destruere(labor);
    redde copia;
}

/* pes sinister dum in terra est retro it: inde celeritas */
interior f32
_celeritatem_metiri (
    constans Statua* statua)
{
    StereometriaMatrix m[HEROIS_ARTICULI];
                   f32 duratio =
                       statua->cycli[INCOLAE_FABER_AMBULAT].duratio;
                   f32 t = duratio * 0.15f;
                   f32 z;

    statua_positura(statua, (s32)INCOLAE_FABER_AMBULAT, t, m);
    z = m[HEROIS_PES_SINISTER].e[XIV];
    statua_positura(statua, (s32)INCOLAE_FABER_AMBULAT, II * t, m);
    z -= m[HEROIS_PES_SINISTER].e[XIV];
    redde z / t;
}

vacuum
incola_fabrum_parare (
        IncolaFaber* f,
    constans Statua* statua)
{
    si (!f || !statua || statua->nodorum != (i32)HEROIS_ARTICULI
        || statua->cyclorum != (i32)INCOLAE_FABRI_CYCLI)
    {
        redde;
    }
    f->statua     = statua;
    f->celeritas  = _celeritatem_metiri(statua);
    si (f->celeritas < 0.1f)
    {
        f->celeritas = 0.1f;
    }
}

s32
incola_fabri_cyclus (
    s32 cyclus)
{
    si (cyclus == VITA_CYCLUS_TUNDIT)
    {
        redde (s32)INCOLAE_FABER_TUNDIT;
    }
    si (cyclus == VITA_CYCLUS_CALEFACIT)
    {
        redde (s32)INCOLAE_FABER_CALEFACIT;
    }
    commutatio (cyclus)
    {
        casus INCOLAE_CYCLUS_GRESSUS:
            redde (s32)INCOLAE_FABER_AMBULAT;
        casus INCOLAE_CYCLUS_SERMO:
            redde (s32)INCOLAE_FABER_LOQUITUR;
        ordinarius:
            redde (s32)INCOLAE_FABER_STAT;
    }
}

interior vacuum
_caput_vertere (
    constans Statua* statua,
StereometriaMatrix* matrices,
                f32  angulus)
{
             b32  in_capite[HEROIS_ARTICULI];
    constans f32* e = matrices[HEROIS_CAPUT].e;
    StereometriaMatrix gyrus;
             i32  k;

    si (angulus < 0.001f && angulus > -0.001f)
    {
        redde;
    }
    gyrus = stereometria_multiplicare(stereometria_translatio(
        stereometria_vector(e[XII], e[XIII], e[XIV])),
        stereometria_multiplicare(stereometria_rotatio_y(angulus),
            stereometria_translatio(stereometria_vector(-e[XII],
                -e[XIII], -e[XIV]))));
    memset(in_capite, ZEPHYRUM, magnitudo(in_capite));
    /* ordo parentes ante liberos habet */
    per (k = ZEPHYRUM; k < statua->nodorum; k++)
    {
        i32 n = statua->ordo[k];
        s32 p = statua->nodi[n].parens;

        in_capite[n] = n == (i32)HEROIS_CAPUT || (p >= 0
            && in_capite[p]);
        si (in_capite[n])
        {
            matrices[n] = stereometria_multiplicare(gyrus, matrices[n]);
        }
    }
}

vacuum
incola_fabrum_ponere (
      constans IncolaFaber* f,
       constans VitaIncola* a,
        StereometriaMatrix* matrices)
{
    s32 cyclus;
    s32 prior;
    f32 ratio;

    si (!f || !f->statua || !a || !matrices)
    {
        redde;
    }
    cyclus  = incola_fabri_cyclus(a->cyclus);
    prior   = incola_fabri_cyclus(a->cyclus_prior);
    /* vita tempus gressus ex mensuris incolae numerat, hic ex suis */
    ratio   = incola_motus_celeritas(&a->praescriptum) / f->celeritas;
    si (a->mixtio < 1.0f)
    {
        statua_positura_mixta(f->statua, prior, a->tempus_prior
            * (prior == (s32)INCOLAE_FABER_AMBULAT ? ratio : 1.0f),
            cyclus, a->tempus * (cyclus == (s32)INCOLAE_FABER_AMBULAT
                ? ratio : 1.0f), a->mixtio, matrices);
    }
    alioquin
    {
        statua_positura(f->statua, cyclus, a->tempus * (cyclus
            == (s32)INCOLAE_FABER_AMBULAT ? ratio : 1.0f), matrices);
    }
    _caput_vertere(f->statua, matrices, a->caput);
}
