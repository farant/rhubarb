/* probatio_incola.c - incolae ex praescripto (incola.h) et motus
 * eorum communes (incola_motus.h) */

#include "latina.h"
#include "piscina.h"
#include "stereometria.h"
#include "statua.h"
#include "incola.h"
#include "incola_motus.h"
#include "credo.h"
#include <math.h>
#include <string.h>

#define EXEMPLA_PROPRIA  VIII
#define EXEMPLA          (EXEMPLA_PROPRIA + INCOLAE_OPPIDANI)
#define PASSUS_TEMPORIS  XL

interior vacuum
_exemplum (
    IncolaePraescriptum* p,
                    i32  k)
{
    commutatio (k)
    {
        casus ZEPHYRUM:  incola_ordinarius(p);          redde;
        casus I:         incola_agricola(p);            redde;
        casus II:        incola_subuculatus(p);         redde;
        casus III:       incola_olitrix(p);             redde;
        casus IV:        incola_corvus(p, FALSUM);      redde;
        casus V:         incola_corvus(p, VERUM);       redde;
        casus VI:        incola_scriba(p);              redde;
        casus VII:       incola_vidua(p);               redde;
        ordinarius:
            (vacuum)incola_oppidanus(p, k - EXEMPLA_PROPRIA);
            redde;
    }
}

interior vacuum
_statuam_probare (
          CredoContextus* c,
    constans IncolaePraescriptum* p)
{
    Statua* s = incola_struere(p, c->piscina);
       f32  imum;
       i32  k;

    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_I32(s->nodorum, (i32)INCOLAE_ARTICULI);
    CREDO_AEQUALIS_I32(s->texturarum, I);
    CREDO_VERUM(s->indicum > ZEPHYRUM && s->indicum % III == ZEPHYRUM);
    CREDO_AEQUALIS_I32(s->cyclorum, ZEPHYRUM);
    CREDO_VERUM(s->radius > 0.0f);
    imum = 0.0f;
    per (k = ZEPHYRUM; k < s->verticum * II; k++)
    {
        si (!(s->coordinatae[k] >= -0.001f && s->coordinatae[k]
            <= 1.001f))
        {
            imum = 1.0f;
        }
    }
    CREDO_VERUM(imum == 0.0f);
}

interior vacuum
_sectio_exempla (
    CredoContextus* c)
{
    IncolaePraescriptum p;
                    i32 k;

    CREDO_GRADUS("omnia praescripta struuntur");
    per (k = ZEPHYRUM; k < EXEMPLA; k++)
    {
        _exemplum(&p, k);
        _statuam_probare(c, &p);
    }
    incola_diarius(&p);
    _statuam_probare(c, &p);
    incola_raedarius(&p);
    _statuam_probare(c, &p);

    CREDO_GRADUS("vestis eadem utrique generi convenit");
    per (k = VI; k < VIII; k++)
    {
        _exemplum(&p, k);
        p.genus = INCOLAE_GENUS_MELES;
        _statuam_probare(c, &p);
    }

    CREDO_GRADUS("tituli intra fines soli");
    CREDO_NON_NIHIL(incola_articuli_titulus(ZEPHYRUM));
    CREDO_NIHIL(incola_articuli_titulus((i32)INCOLAE_ARTICULI));
    CREDO_NIHIL(incola_oppidanus(&p, INCOLAE_OPPIDANI));
}

interior vacuum
_sectio_constantia (
    CredoContextus* c)
{
    IncolaePraescriptum  p;
                 Statua* a;
                 Statua* b;

    CREDO_GRADUS("idem praescriptum eandem statuam dat");
    incola_raedarius(&p);
    a = incola_struere(&p, c->piscina);
    b = incola_struere(&p, c->piscina);
    CREDO_NECESSE(a != NIHIL && b != NIHIL);
    CREDO_AEQUALIS_I32(a->verticum, b->verticum);
    CREDO_AEQUALIS_I32(a->indicum, b->indicum);
    CREDO_VERUM(memcmp(a->positiones, b->positiones, (memoriae_index)(
        a->verticum * III) * magnitudo(f32)) == ZEPHYRUM);
}

/* cycli clausi: positura finis eadem ac initii */
interior vacuum
_cyclos_probare (
          CredoContextus* c,
         constans Statua* s)
{
    StereometriaMatrix prima[INCOLAE_ARTICULI];
    StereometriaMatrix ultima[INCOLAE_ARTICULI];
                   i32 cyclus;
                   i32 n;
                   i32 k;

    (vacuum)c;
    per (cyclus = ZEPHYRUM; cyclus < (i32)INCOLAE_CYCLI; cyclus++)
    {
        f32 maxima = 0.0f;
        f32 t      = s->cycli[cyclus].duratio;

        CREDO_VERUM(t > 0.0f);
        statua_positura(s, (s32)cyclus, 0.0f, prima);
        statua_positura(s, (s32)cyclus, t * 0.99999f, ultima);
        per (n = ZEPHYRUM; n < (i32)INCOLAE_ARTICULI; n++)
        {
            per (k = ZEPHYRUM; k < XVI; k++)
            {
                f32 d = (f32)fabs((f64)(prima[n].e[k]
                    - ultima[n].e[k]));

                si (!(d <= maxima))
                {
                    maxima = d;
                }
            }
        }
        CREDO_VERUM(maxima < 0.01f);
    }
}

/* pes humilior in terra manet: retro it quantum persona procedit */
interior vacuum
_gressum_probare (
                CredoContextus* c,
               constans Statua* s,
  constans IncolaePraescriptum* p)
{
    StereometriaMatrix m[INCOLAE_ARTICULI];
       IncolaeMensurae mensurae;
                   f32 dt      = s->cycli[INCOLAE_CYCLUS_GRESSUS].duratio
                       / (f32)PASSUS_TEMPORIS;
                   f32 via     = incola_motus_celeritas(p) * dt;
                   f32 lapsus  = 0.0f;
                   f32 z[II];
                   i32 stantes = ZEPHYRUM;
                   i32 k;
                   i32 l;

    (vacuum)c;
    incola_mensurae(p, &mensurae);
    CREDO_VERUM(via > 0.0f && mensurae.crus > 0.0f);
    z[ZEPHYRUM]  = 0.0f;
    z[I]         = 0.0f;
    per (k = ZEPHYRUM; k <= PASSUS_TEMPORIS; k++)
    {
        statua_positura(s, (s32)INCOLAE_CYCLUS_GRESSUS, (f32)k * dt, m);
        per (l = ZEPHYRUM; l < II; l++)
        {
            f32 novum = m[(i32)INCOLAE_PES_SINISTER + l].e[XIV];

            /* retro it: stat */
            si (k > ZEPHYRUM && novum < z[l] - via * 0.5f)
            {
                f32 d = (f32)fabs((f64)(z[l] - novum - via));

                stantes++;
                si (!(d <= lapsus))
                {
                    lapsus = d;
                }
            }
            z[l] = novum;
        }
    }
    /* semper fere pes unus stat */
    CREDO_VERUM(stantes >= PASSUS_TEMPORIS * IX / X);
    CREDO_VERUM(lapsus < via * 0.35f);
}

interior vacuum
_sectio_motus (
    CredoContextus* c)
{
    IncolaePraescriptum  p;
                 Statua* s;
                    i32  k;

    CREDO_GRADUS("cycli tres, clausi; pes stans non labitur");
    per (k = ZEPHYRUM; k < EXEMPLA_PROPRIA; k++)
    {
        _exemplum(&p, k);
        s = incola_struere(&p, c->piscina);
        CREDO_NECESSE(s != NIHIL);
        CREDO_NECESSE(incola_motus_addere(s, &p, c->piscina));
        CREDO_AEQUALIS_I32(s->cyclorum, (i32)INCOLAE_CYCLI);
        _cyclos_probare(c, s);
        _gressum_probare(c, s, &p);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "exempla", _sectio_exempla, NIHIL, NIHIL, NIHIL, NIHIL },
    { "constantia", _sectio_constantia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "motus", _sectio_motus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("incola", SECTIONES);
}
