/* lucerna_lusoris.c - vide lucerna_lusoris.h */

#include "lucerna_lusoris.h"
#include "focus_electio.h"
#include "heros.h"
#include "stereometria.h"
#include <string.h>

#define SEMEN       4001u
#define CONTRACTUS  0.01f    /* quadratum mensurae articuli */

structura LucernaForma {
    constans character* persona;     /* PersonaLudi.titulus */
                   i32  articuli[II];
                   f32  lux[III];    /* linearis, nocte plena */
                   f32  radius;
};

/* persona nova cum lucerna: linea una */
hic_manens constans LucernaForma LUCERNAE[] = {
    { "dragon-wizard", { HEROIS_BACULUM, HEROIS_BACULUM_SARCINAE }, {
        2.4f, 1.35f, 0.5f }, 8.0f }
};

#define LUCERNARUM  ((i32)(magnitudo(LUCERNAE) / magnitudo(LUCERNAE[0])))

/* medium verticum lucentium nodi, in spatio eius */
interior b32
_medium_lucis (
      constans Statua* statua,
                  i32  nodus,
    StereometriaVector* medium)
{
    constans StatuaRete* rete;
     StereometriaVector  summa = stereometria_vector(0.0f, 0.0f, 0.0f);
                    i32  numerus = ZEPHYRUM;
                    i32  k;
                    i32  j;

    si (   !statua || nodus >= statua->nodorum
        || statua->nodi[nodus].rete < 0)
    {
        redde FALSUM;
    }
    rete = &statua->retia[statua->nodi[nodus].rete];
    per (k = ZEPHYRUM; k < rete->partium; k++)
    {
        constans StatuaPars* p = &statua->partes[rete->pars_prima + k];

        si (   p->materia < 0 || p->materia >= (s32)statua->materiarum
            || !statua->materiae[p->materia].emissiva)
        {
            perge;
        }
        per (j = ZEPHYRUM; j < p->indicum; j++)
        {
            constans f32* v = &statua->positiones[III
                * statua->indices[p->index_primus + j]];

            summa = stereometria_addere(summa, stereometria_vector(
                v[ZEPHYRUM], v[I], v[II]));
            numerus++;
        }
    }
    si (numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    *medium = stereometria_scalare(summa, 1.0f / (f32)numerus);
    redde VERUM;
}

b32
lucernam_lusoris_locare (
           LucernaLusoris* q,
       constans character* persona,
    constans StatuaLocata* l)
{
    i32 k;
    i32 j;

    q->forma = NIHIL;
    si (!persona || !l || !l->statua || !l->matrices)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < LUCERNARUM; k++)
    {
        constans LucernaForma* forma = &LUCERNAE[k];

        si (strcmp(forma->persona, persona) != ZEPHYRUM)
        {
            perge;
        }
        per (j = ZEPHYRUM; j < II; j++)
        {
                          i32  nodus = forma->articuli[j];
            StereometriaMatrix m;
            StereometriaVector p;

            si (!_medium_lucis(l->statua, nodus, &p))
            {
                perge;
            }
            m = l->matrices[nodus];
            si (m.e[ZEPHYRUM] * m.e[ZEPHYRUM] + m.e[I] * m.e[I]
                + m.e[II] * m.e[II] < CONTRACTUS)
            {
                perge;
            }
            p = stereometria_punctum_transformare(m, p, NIHIL);
            p = stereometria_punctum_transformare(l->locatio, p, NIHIL);
            q->locus[ZEPHYRUM]  = p.x;
            q->locus[I]         = p.y;
            q->locus[II]        = p.z;
            q->forma            = forma;
            redde VERUM;
        }
    }
    redde FALSUM;
}

b32
lucernam_lusoris_accendere (
    constans LucernaLusoris* q,
                        f32  nox,
                        f64  secundae,
           StatuaPictrixLux* lux)
{
    StatuaPictrixFocus* f;
                   i32  j;

    si (   !q->forma || !(nox > 0.0f)
        || lux->foci_numerus >= STATUA_PICTRIX_FOCI_MAXIMI)
    {
        redde FALSUM;
    }
    f = &lux->foci[lux->foci_numerus++];
    memset(f, ZEPHYRUM, magnitudo(*f));
    per (j = ZEPHYRUM; j < III; j++)
    {
        f->locus[j]  = q->locus[j];
        f->lux[j]    = q->forma->lux[j] * (nox < 1.0f ? nox : 1.0f);
    }
    f->radius = q->forma->radius;
    focus_micare(f, FOCUS_CANDELA, SEMEN, secundae);
    /* locus cum flamma non tremit: baculum ipsum satis movetur */
    memcpy(f->locus, q->locus, magnitudo(f->locus));
    redde VERUM;
}
