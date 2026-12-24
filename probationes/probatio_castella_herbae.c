/* probatio_castella_herbae.c - herbae in summis muris fractis
 * (castella_herbae.h): lecti, caespites et filices per aetatem,
 * statua in spatio castelli, eadem argumenta eadem statua. */

#include "latina.h"
#include "credo.h"
#include "castella.h"
#include "castella_herbae.h"
#include "castella_terra.h"
#include "muri.h"
#include "piscina.h"
#include "statua.h"
#include <math.h>
#include <string.h>

/* castellum ad aetatem rutum (statuas murorum quoque struit) */
interior constans Castellum*
_castellum (
    Piscina* piscina,
        s32  genus,
        i32  semen,
        s32  aetas)
{
    CastellaTerraPraecepta  p = castella_terra_praecepta_ordinaria();
             CastellaTerra* t;

    p.praecepta.genus = genus;
    p.praecepta.semen = semen;
    p.aetas = aetas;
    t = castella_terra_struere(piscina, &p, 0.0f, 0.0f, 0.0f);
    redde t ? t->castellum : NIHIL;
}

interior vacuum
_sectio_argumenta (
    CredoContextus* c)
{
     constans Castellum* k = _castellum(c->piscina, CASTELLA_ANULUS,
         V, XII);
    CastellaHerbaeNumeri n;

    CREDO_NECESSE_NON_NIHIL(k);
    n.lecti = VII;
    CREDO_NIHIL(castella_herbae_struere(NIHIL, k, XII, V, &n));
    CREDO_AEQUALIS_I32(n.lecti, ZEPHYRUM);
    CREDO_NIHIL(castella_herbae_struere(c->piscina, NIHIL, XII, V,
        &n));
    CREDO_NON_NIHIL(castella_herbae_struere(c->piscina, k, XII, V,
        NIHIL));

    CREDO_GRADUS("ante aetatem primam nihil crescit");
    n.triangula = VII;
    CREDO_NIHIL(castella_herbae_struere(c->piscina, k,
        CASTELLA_HERBAE_AETAS_PRIMA - I, V, &n));
    CREDO_AEQUALIS_I32(n.triangula, ZEPHYRUM);
    CREDO_NIHIL(castella_herbae_struere(c->piscina, k, ZEPHYRUM, V,
        &n));
}

interior vacuum
_sectio_statua (
    CredoContextus* c)
{
     constans Castellum* k = _castellum(c->piscina, CASTELLA_ANULUS,
         V, XIV);
    CastellaHerbaeNumeri  n;
    CastellaHerbaeNumeri  iterum;
                  Statua* s;
                  Statua* altera;
                     i32  j;
                     s32  extra   = ZEPHYRUM;
                     f32  imum    = 1.0e9f;
                     f32  summum  = -1.0e9f;

    CREDO_NECESSE_NON_NIHIL(k);
    s = castella_herbae_struere(c->piscina, k, XIV, V, &n);
    CREDO_NECESSE_NON_NIHIL(s);

    CREDO_GRADUS("numeri: lecti, herbae, triangula");
    CREDO_MAIOR_I32(n.lecti, XX);
    CREDO_MAIOR_I32(n.caespites, X);
    CREDO_MAIOR_I32(n.filices, ZEPHYRUM);
    /* ad CASTELLA_HERBAE_SORTES herbas per lectum; plerique lecti
     * aetate plena plures quam unam ferunt */
    CREDO_VERUM(n.caespites + n.filices
        <= n.lecti * CASTELLA_HERBAE_SORTES);
    CREDO_VERUM(n.caespites + n.filices > n.lecti * II);
    CREDO_AEQUALIS_I32(n.triangula, (n.caespites + n.filices)
        * CASTELLA_HERBAE_LAMINAE);
    CREDO_AEQUALIS_I32(s->indicum, n.triangula * III);

    CREDO_GRADUS("materiae: caespes et filix, bilaterales, tremulae");
    CREDO_AEQUALIS_I32(s->materiarum, II);
    CREDO_AEQUALIS_I32(s->partium, II);
    per (j = ZEPHYRUM; j < s->materiarum; j++)
    {
        CREDO_VERUM(s->materiae[j].bilateralis);
        CREDO_VERUM(s->materiae[j].tremula == 1.0f);
        CREDO_VERUM(s->materiae[j].ventosa == 0.0f);
        CREDO_VERUM(s->materiae[j].nivalis);
    }
    /* filix obscurior et viridior caespite */
    CREDO_VERUM(s->materiae[I].color[ZEPHYRUM]
        < s->materiae[ZEPHYRUM].color[ZEPHYRUM]);
    CREDO_AEQUALIS_I32(s->partes[ZEPHYRUM].indicum,
        n.caespites * CASTELLA_HERBAE_LAMINAE * III);

    CREDO_GRADUS("radices in muro iacent, supra humum, sub summo");
    per (j = ZEPHYRUM; j + II < s->indicum; j += III)
    {
        i32 q;

        per (q = ZEPHYRUM; q < II; q++)
        {
            i32 v = s->indices[j + q];
            f32 x = s->positiones[v * III];
            f32 y = s->positiones[v * III + I];
            f32 z = s->positiones[v * III + II];

            si (castella_terra_spatium(k, x, z) > 0.3f)
            {
                extra++;
            }
            si (y < imum)
            {
                imum = y;
            }
            si (y > summum)
            {
                summum = y;
            }
        }
    }
    CREDO_AEQUALIS_S32(extra, ZEPHYRUM);
    {
        constans Murus* m = k->opera[ZEPHYRUM].murus;

        CREDO_VERUM(imum > (f32)m->basis);
        CREDO_VERUM(summum < (f32)(m->basis + m->ordines) + 0.5f);
    }

    CREDO_GRADUS("eadem argumenta: statua eadem octetim");
    altera = castella_herbae_struere(c->piscina, k, XIV, V, &iterum);
    CREDO_NECESSE_NON_NIHIL(altera);
    CREDO_VERUM(memcmp(&n, &iterum, magnitudo(n)) == ZEPHYRUM);
    CREDO_AEQUALIS_I32(altera->verticum, s->verticum);
    CREDO_VERUM(memcmp(altera->positiones, s->positiones,
        (memoriae_index)s->verticum * III * magnitudo(f32))
        == ZEPHYRUM);

    CREDO_GRADUS("semen aliud: herbae aliae, lecti iidem");
    altera = castella_herbae_struere(c->piscina, k, XIV, VI, &iterum);
    CREDO_NECESSE_NON_NIHIL(altera);
    CREDO_AEQUALIS_I32(iterum.lecti, n.lecti);
    CREDO_VERUM(altera->verticum != s->verticum
        || memcmp(altera->positiones, s->positiones,
            (memoriae_index)s->verticum * III * magnitudo(f32))
            != ZEPHYRUM);
}

interior vacuum
_sectio_aetas (
    CredoContextus* c)
{
     constans Castellum* k = _castellum(c->piscina, CASTELLA_ANULUS,
         V, XIV);
     constans Castellum* integrum = _castellum(c->piscina,
         CASTELLA_ANULUS, V, ZEPHYRUM);
    CastellaHerbaeNumeri iuvenis;
    CastellaHerbaeNumeri vetus;
    CastellaHerbaeNumeri n;

    CREDO_NECESSE_NON_NIHIL(k);
    CREDO_NECESSE_NON_NIHIL(integrum);

    CREDO_GRADUS("idem murus: aetate maiore plures herbae per lectum");
    (vacuum)castella_herbae_struere(c->piscina, k, III, V, &iuvenis);
    (vacuum)castella_herbae_struere(c->piscina, k, XIV, V, &vetus);
    CREDO_AEQUALIS_I32(iuvenis.lecti, vetus.lecti);
    CREDO_MAIOR_I32(iuvenis.caespites + iuvenis.filices, ZEPHYRUM);
    CREDO_VERUM((iuvenis.caespites + iuvenis.filices) * II
        < vetus.caespites + vetus.filices);

    CREDO_GRADUS("ab aetate VIII plene: IX et XIV idem");
    (vacuum)castella_herbae_struere(c->piscina, k, IX, V, &n);
    CREDO_AEQUALIS_I32(n.triangula, vetus.triangula);

    /* murus integer lectos paucos habet (gradus et aperturae sub
     * summo pristino), ruina multos */
    CREDO_GRADUS("murus integer: lecti pauci");
    (vacuum)castella_herbae_struere(c->piscina, integrum, XIV, V, &n);
    CREDO_VERUM(n.lecti * VIII < vetus.lecti);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "argumenta", _sectio_argumenta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "statua", _sectio_statua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aetas", _sectio_aetas, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("castella_herbae", SECTIONES);
}
