#include "oppidum_locus.h"
#include "piscina.h"
#include <stdio.h>
integer
principale (vacuum)
{
    Piscina* p = piscina_generare_dynamicum("x", I << XXII);
    OppidumPraecepta q = oppidum_praecepta_ordinaria();
    OppidumClivus c;
    Oppidum* o;
    TerrenumRegio r;
    OppidumLocus l;
    s32 k;
    (vacuum)c;
    r = terrenum_regio_ordinaria(7);
    q.semen = 1;
    si (!oppidum_locum_ponere(p, &q, q.semen, &r, &l)) redde I;
    o = l.oppidum;
    per (k = 0; k < (s32)o->taeniarum; k++)
    {
        OppidumTaenia* t = &o->taeniae[k];
        f32 a[III];
        f32 b[III];
        s32 n = t->strata - 1;
        si (t->genus != OPPIDUM_SCALAE) perge;
        oppidum_retis_locus(&l, (t->a_x[0] + t->b_x[0]) / 2, t->y[0], t->a_z[0], a);
        oppidum_retis_locus(&l, (t->a_x[n] + t->b_x[n]) / 2, t->y[n], t->a_z[n], b);
        imprimere("%d gradus %d: (%.1f %.1f %.1f) -> (%.1f %.1f %.1f) planum %.2f altum %.2f\n", (integer)k, (integer)n, (f64)a[0], (f64)a[1], (f64)a[2], (f64)b[0], (f64)b[1], (f64)b[2], (f64)(b[2]-a[2])/n, (f64)(a[1]-b[1])/n);
    }
    redde 0;
}
