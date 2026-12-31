/* probatio_gressus.c - gressus geniti a iudice ipso probantur: omnis
 * celeritas, crura brevia et longa */

#include "credo.h"
#include "gressus.h"
#include "heros.h"
#include "heros_vulpes.h"
#include "motus_acta.h"
#include "motus_iudex.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

hic_manens Piscina* piscina_suitae;

/* vulpes, cruribus @scala mutatis: corpus cum eis descendit */
interior vacuum
_figura (
    Sceletus* s,
         f32  scala)
{
         Statua* v = heros_vulpes(piscina_suitae);
         chorda* t = (chorda*)piscina_allocare(piscina_suitae,
             (memoriae_index)HEROIS_ARTICULI * magnitudo(chorda));
            f32 crus;
            i32 k;

    CREDO_NON_NIHIL(v);
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        t[k] = chorda_ex_literis(heros_articuli_titulus(k),
            piscina_suitae);
    }
    crus = -(v->nodi[HEROIS_TIBIA_SINISTRA].translatio.y
        + v->nodi[HEROIS_PES_SINISTER].translatio.y);
    per (k = ZEPHYRUM; k < v->nodorum; k++)
    {
        si (   k == (i32)HEROIS_TIBIA_SINISTRA
            || k == (i32)HEROIS_TIBIA_DEXTRA
            || k == (i32)HEROIS_PES_SINISTER
            || k == (i32)HEROIS_PES_DEXTER)
        {
            v->nodi[k].translatio.y *= scala;
        }
    }
    v->nodi[HEROIS_CORPUS].translatio.y += crus * (scala - 1.0f);
    si (v->nodi[HEROIS_CRUS_SINISTRUM].parens != (s32)HEROIS_CORPUS)
    {
        v->nodi[HEROIS_CRUS_SINISTRUM].translatio.y += crus * (scala
            - 1.0f);
        v->nodi[HEROIS_CRUS_DEXTRUM].translatio.y += crus * (scala
            - 1.0f);
    }
    CREDO_VERUM(sceletus_legere(s, v, t, piscina_suitae));
}

interior vacuum
_iudicare (
    constans Sceletus* s,
                  f32  celeritas)
{
               Gressus  g;
             MotusActa  a;
           MotusVitium  vitia[LXIV];
             character  alveus[CCLVI];
    StereometriaMatrix  m[HEROIS_ARTICULI];
               Piscina* p = piscina_generare_dynamicum("gressus", I
                   << XX);
                   i32 n;
                   i32 k;

    CREDO_VERUM(gressum_parare(&g, s, celeritas, NIHIL));
    n = (i32)(g.duratio * 120.0f) + I;
    CREDO_VERUM(motus_acta_parare(&a, s, "gressus", MOTUS_CIRCULUS
        | MOTUS_SOLUM | MOTUS_ITER, g.duratio / (f32)n, n + I, p));
    per (k = ZEPHYRUM; k <= n; k++)
    {
        memcpy(m, s->quies, magnitudo(m));
        gressum_ponere(&g, m, (f32)k / (f32)n);
        CREDO_VERUM(motus_acta_addere(&a, m));
    }
    CREDO_VERUM(motus_acta_finire(&a, p));
    n = motus_iudicare(&a, vitia, LXIV);
    per (k = ZEPHYRUM; k < n; k++)
    {
        imprimere("  %.1f: %s\n", (f64)celeritas,
            motus_vitium_describere(&a, &vitia[k], alveus, CCLVI));
    }
    CREDO_AEQUALIS_I32(n, ZEPHYRUM);
    CREDO_F32_PROXIMUS(a.solum.z, -celeritas, 0.06f * celeritas);
    piscina_destruere(p);
}

interior vacuum
_sectio_iudex (
    CredoContextus* ctx)
{
    hic_manens constans f32 CELERITATES[] = {
        0.4f, 0.8f, 1.2f, 1.6f, 2.0f, 2.6f, 3.3f, 4.5f
    };
    Sceletus s;
         i32 k;

    (vacuum)ctx;
    CREDO_GRADUS("vulpes, omnis celeritas");
    _figura(&s, 1.0f);
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        _iudicare(&s, CELERITATES[k]);
    }
    CREDO_GRADUS("crura brevia");
    _figura(&s, 0.6f);
    per (k = ZEPHYRUM; k < V; k++)
    {
        _iudicare(&s, CELERITATES[k]);
    }
    CREDO_GRADUS("crura longa");
    _figura(&s, 1.7f);
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        _iudicare(&s, CELERITATES[k]);
    }
}

interior vacuum
_sectio_mores (
    CredoContextus* ctx)
{
      Sceletus brevis_s;
      Sceletus longa_s;
       Gressus a;
       Gressus b;

    (vacuum)ctx;
    _figura(&brevis_s, 0.6f);
    _figura(&longa_s, 1.7f);
    CREDO_GRADUS("crura brevia crebrius gradiuntur");
    CREDO_VERUM(gressum_parare(&a, &brevis_s, 1.2f, NIHIL));
    CREDO_VERUM(gressum_parare(&b, &longa_s, 1.2f, NIHIL));
    CREDO_VERUM(a.duratio < b.duratio);
    CREDO_GRADUS("lente ambulat, celeriter currit");
    CREDO_VERUM(gressum_parare(&a, &longa_s, 0.8f, NIHIL));
    CREDO_VERUM(gressum_parare(&b, &longa_s, 5.0f, NIHIL));
    CREDO_VERUM(a.cursus < 0.01f && a.onus > 0.5f);
    CREDO_VERUM(b.cursus > 0.99f && b.onus < 0.5f);
    CREDO_GRADUS("celeritas nulla recusatur");
    CREDO_FALSUM(gressum_parare(&a, &longa_s, 0.0f, NIHIL));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "iudex", _sectio_iudex, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mores", _sectio_mores, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    s32 exitus;

    piscina_suitae  = piscina_generare_dynamicum("probatio_gressus",
        I << XXII);
    exitus          = credo_suitam_currere("gressus", SECTIONES);
    piscina_destruere(piscina_suitae);
    redde exitus;
}
