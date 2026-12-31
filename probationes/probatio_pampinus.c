/* probatio_pampinus.c - vitis in rete: areola quaeque rem unam habet,
 * nihil aliud tegit, idem semen eadem bita (pampinus.h) */

#include "latina.h"
#include "areolae.h"
#include "credo.h"
#include "pampinus.h"
#include "piscina.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* digestum pampini semine VII facti; in omni machina idem */
#define DIGESTUM_NOTUM  1133930185u
#define AREOLARUM       160

nomen structura {
     Areolae* rete;
    Pampinus* pampinus;
} Exemplar;

interior b32
_exemplar_facere (
     Piscina* piscina,
         i64  semen,
    Exemplar* e)
{
    hic_manens constans f64 EXTRA[VIII] = {
        0.0, 0.0, 600.0, 0.0, 600.0, 400.0, 0.0, 400.0
    };
    hic_manens constans f64 INTRA[VIII] = {
        200.0, 150.0, 400.0, 150.0, 400.0, 250.0, 200.0, 250.0
    };
     AreolaeForma* f      = areolae_formam_creare(piscina);
     AreolaeMores  mores  = areolae_mores_ordinarii(semen, AREOLARUM);
    PampinusMores  vitis  = pampinus_mores_ordinarii(semen);

    mores.graves = 0.08;
    si (   !f || !areolae_ambitum_addere(f, EXTRA, IV, AREOLAE_ADDIT)
        || !areolae_ambitum_addere(f, INTRA, IV, AREOLAE_TOLLIT))
    {
        redde FALSUM;
    }
    e->rete      = areolae_facere(piscina, f, &mores);
    e->pampinus  = e->rete ? pampinus_facere(piscina, e->rete, &vitis)
        : NIHIL;
    redde (b32)(e->pampinus != NIHIL);
}

interior i32
_digestum (
    constans Pampinus* p)
{
    i32 d = 2166136261u;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < p->numerus; k++)
    {
        constans PampinusLinea* l = &p->lineae[k];

        per (j = ZEPHYRUM; j < l->numerus * II; j++)
        {
            insignatus character b[VIII];
                             i32 q;

            memcpy(b, &l->puncta[j], VIII);
            per (q = ZEPHYRUM; q < VIII; q++)
            {
                d = (d ^ (i32)b[q]) * 16777619u;
            }
        }
    }
    redde d;
}

interior f64
_distantia (
             f64  x,
             f64  y,
    constans f64* s)
{
    f64 ex  = s[2] - s[0];
    f64 ey  = s[3] - s[1];
    f64 q   = ex * ex + ey * ey;
    f64 t   = q > 0.0 ? ((x - s[0]) * ex + (y - s[1]) * ey) / q : 0.0;

    t = t < 0.0 ? 0.0 : t > 1.0 ? 1.0 : t;
    x -= s[0] + ex * t;
    y -= s[1] + ey * t;
    redde sqrt(x * x + y * y);
}

/* radius in x+ ambitum impariter secat. Areola laxata paulum concava
 * esse potest; in ambitu ipso (0.01) etiam licet */
interior b32
_in_areola (
    constans Areolae* r,
                 i32  areola,
                 f64  x,
                 f64  y)
{
    b32 intra = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < r->areolae[areola].angulorum; k++)
    {
        AreolaePunctum a = areolae_angulus(r, areola, k);
        AreolaePunctum b = areolae_angulus(r, areola, k + I);
                   f64 s[IV];

        s[0] = a.x;
        s[1] = a.y;
        s[2] = b.x;
        s[3] = b.y;
        si (_distantia(x, y, s) < 0.01)
        {
            redde VERUM;
        }
        si (   (a.y > y) != (b.y > y)
            && x < a.x + (b.x - a.x) * (y - a.y) / (b.y - a.y))
        {
            intra = !intra;
        }
    }
    redde intra;
}

interior vacuum
_sectio_numeri (
    CredoContextus* c)
{
     Piscina* p = piscina_generare_dynamicum("probatio_pampinus",
         (memoriae_index)MXXIV * MXXIV);
    Exemplar e;

    (vacuum)c;
    CREDO_NECESSE(p != NIHIL);
    CREDO_NECESSE(_exemplar_facere(p, VII, &e));
    printf("pampinus: caules %u, flores %u, racemi %u, folia %u, "
        "lapsa %u\n",
        (insignatus integer)e.pampinus->caules,
        (insignatus integer)e.pampinus->flores,
        (insignatus integer)e.pampinus->racemi,
        (insignatus integer)e.pampinus->folia,
        (insignatus integer)e.pampinus->lapsa);
    CREDO_AEQUALIS_I32(e.pampinus->flores + e.pampinus->racemi
        + e.pampinus->folia + e.pampinus->lapsa, e.rete->numerus);
    CREDO_VERUM(e.pampinus->flores > V);
    CREDO_VERUM(e.pampinus->folia > e.rete->numerus / II);
    CREDO_VERUM(e.pampinus->lapsa < e.rete->numerus / X);
    piscina_destruere(p);
}

/* res quaeque in areola sua et extra caules manet */
interior vacuum
_sectio_nihil_tegit (
    CredoContextus* c)
{
     Piscina* p = piscina_generare_dynamicum("probatio_pampinus_tegit",
         (memoriae_index)MXXIV * MXXIV);
    Exemplar e;
         i64 semen;

    (vacuum)c;
    CREDO_NECESSE(p != NIHIL);
    per (semen = I; semen <= VI; semen++)
    {
        i32 extra = ZEPHYRUM;
        i32 tecta = ZEPHYRUM;
        i32 k;
        i32 j;
        i32 q;
        i32 u;

        CREDO_NECESSE(_exemplar_facere(p, semen, &e));
        per (k = ZEPHYRUM; k < e.pampinus->numerus; k++)
        {
            constans PampinusLinea* l = &e.pampinus->lineae[k];

            si (!l->clausa)
            {
                perge;
            }
            per (j = ZEPHYRUM; j < l->numerus; j++)
            {
                f64 x = l->puncta[j * II];
                f64 y = l->puncta[j * II + I];

                extra += !_in_areola(e.rete, (i32)l->areola, x, y);
                si (l->genus != PAMPINUS_FOLIUM)
                {
                    perge;       /* flos in caule suo sedet */
                }
                per (q = ZEPHYRUM; q < e.pampinus->numerus; q++)
                {
                    constans PampinusLinea* v = &e.pampinus->lineae[q];

                    per (u = ZEPHYRUM; v->genus == PAMPINUS_CAULIS
                        && u + I < v->numerus; u++)
                    {
                        f64 r = 0.5 * (v->prima + (v->ultima - v->prima)
                            * (f64)u / (f64)(v->numerus - I));

                        tecta += _distantia(x, y, v->puncta + u * II)
                            < r * 0.98;
                    }
                }
            }
        }
        CREDO_AEQUALIS_I32(extra, ZEPHYRUM);
        CREDO_AEQUALIS_I32(tecta, ZEPHYRUM);
    }
    piscina_destruere(p);
}

interior vacuum
_sectio_semen (
    CredoContextus* c)
{
     Piscina* p = piscina_generare_dynamicum("probatio_pampinus_semen",
         (memoriae_index)MXXIV * MXXIV);
    Exemplar a;
    Exemplar b;
    Exemplar d;

    (vacuum)c;
    CREDO_NECESSE(p != NIHIL);
    CREDO_NECESSE(_exemplar_facere(p, VII, &a));
    CREDO_NECESSE(_exemplar_facere(p, VII, &b));
    CREDO_NECESSE(_exemplar_facere(p, VIII, &d));
    printf("pampinus: digestum %uu\n",
        (insignatus integer)_digestum(a.pampinus));
    CREDO_AEQUALIS_I32(_digestum(a.pampinus), _digestum(b.pampinus));
    CREDO_VERUM(_digestum(a.pampinus) != _digestum(d.pampinus));
    CREDO_AEQUALIS_I32(_digestum(a.pampinus), DIGESTUM_NOTUM);
    piscina_destruere(p);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "numeri", _sectio_numeri, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nihil_tegit", _sectio_nihil_tegit, NIHIL, NIHIL, NIHIL, NIHIL },
    { "semen", _sectio_semen, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("pampinus", SECTIONES);
}
