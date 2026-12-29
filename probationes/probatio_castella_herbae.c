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
interior Castellum*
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

interior vacuum
_sectio_scandentes (
    CredoContextus* c)
{
     constans Castellum* k = _castellum(c->piscina, CASTELLA_ANULUS,
         V, XIV);
     constans Castellum* integrum = _castellum(c->piscina,
         CASTELLA_ANULUS, V, ZEPHYRUM);
    CastellaHerbaeNumeri  n;
    CastellaHerbaeNumeri  iuvenis;
    CastellaHerbaeNumeri  iterum;
                  Statua* s;
                  Statua* altera;
                     i32  j;
                     s32  procul  = ZEPHYRUM;
                     s32  prope   = ZEPHYRUM;

    CREDO_NECESSE_NON_NIHIL(k);
    CREDO_NECESSE_NON_NIHIL(integrum);

    CREDO_GRADUS("argumenta; ante aetatem II nihil");
    n.folia = VII;
    CREDO_NIHIL(castella_herbae_scandentes_struere(NIHIL, k, XIV, V,
        &n));
    CREDO_AEQUALIS_I32(n.folia, ZEPHYRUM);
    CREDO_NIHIL(castella_herbae_scandentes_struere(c->piscina, NIHIL,
        XIV, V, &n));
    CREDO_NIHIL(castella_herbae_scandentes_struere(c->piscina, k, I,
        V, &n));
    CREDO_AEQUALIS_I32(n.tectae, ZEPHYRUM);

    s = castella_herbae_scandentes_struere(c->piscina, k, XIV, V, &n);
    CREDO_NECESSE_NON_NIHIL(s);

    CREDO_GRADUS("numeri: tectae, folia, triangula");
    CREDO_MAIOR_I32(n.tectae, L);
    /* gleba una per faciem semper, altera sorte (circa tertia pars) */
    CREDO_VERUM(n.folia > n.tectae + n.tectae / V
        && n.folia < n.tectae + n.tectae / II);
    CREDO_AEQUALIS_I32(n.triangula, n.folia * X);
    CREDO_AEQUALIS_I32(s->indicum, n.triangula * III);
    /* sumptus: infra XV milia triangulorum */
    CREDO_MINOR_I32(n.triangula, 15000);

    CREDO_GRADUS("materiae tres (gradus lucis), tremulae, sine nive");
    CREDO_AEQUALIS_I32(s->materiarum, CASTELLA_HERBAE_GRADUS);
    CREDO_VERUM(s->materiae[ZEPHYRUM].tremula > 0.0f);
    CREDO_VERUM(!s->materiae[ZEPHYRUM].nivalis);
    CREDO_VERUM(!s->materiae[II].nivalis);
    /* obscura, media, clara */
    CREDO_VERUM(s->materiae[ZEPHYRUM].color[I]
        < s->materiae[I].color[I]);
    CREDO_VERUM(s->materiae[I].color[I] < s->materiae[II].color[I]);

    CREDO_GRADUS("folia in faciebus muri iacent, non intus nec procul");
    per (j = ZEPHYRUM; j < s->verticum; j++)
    {
        f32 d = castella_terra_spatium(k, s->positiones[j * III],
            s->positiones[j * III + II]);

        si (d > 1.2f)
        {
            procul++;
        }
        /* castella_terra_spatium in facie ipsa circa -0.5 dat
         * (discus per locum) */
        si (d > -1.0f)
        {
            prope++;
        }
    }
    CREDO_AEQUALIS_S32(procul, ZEPHYRUM);
    /* pleraque prope faciem pristinam; cetera in stratis
     * interioribus ubi exterius cecidit */
    CREDO_VERUM(prope * II > (s32)s->verticum);

    CREDO_GRADUS("aetate maiore plus tegitur; idem semen idem");
    (vacuum)castella_herbae_scandentes_struere(c->piscina, k, V, V,
        &iuvenis);
    CREDO_VERUM(iuvenis.tectae * II < n.tectae);
    altera = castella_herbae_scandentes_struere(c->piscina, k, XIV, V,
        &iterum);
    CREDO_NECESSE_NON_NIHIL(altera);
    CREDO_VERUM(memcmp(&n, &iterum, magnitudo(n)) == ZEPHYRUM);
    CREDO_VERUM(memcmp(altera->positiones, s->positiones,
        (memoriae_index)s->verticum * III * magnitudo(f32))
        == ZEPHYRUM);
    (vacuum)castella_herbae_scandentes_struere(c->piscina, k, XIV, VI,
        &iterum);
    CREDO_VERUM(iterum.tectae != n.tectae);

    /* solum in tractibus qui placent: minus quam decima pars
     * facierum (si omnes tractus placerent, septima fere) */
    CREDO_GRADUS("non ubique: pars parva facierum tegitur");
    {
        constans Murus* m = k->opera[ZEPHYRUM].murus;

        CREDO_VERUM(n.tectae * X
            < (i32)(m->loci * m->ordines * II));
    }

    CREDO_GRADUS("murus integer quoque scandentes fert");
    (vacuum)castella_herbae_scandentes_struere(c->piscina, integrum,
        XIV, V, &iterum);
    CREDO_MAIOR_I32(iterum.tectae, ZEPHYRUM);
}

interior vacuum
_sectio_tempus (
    CredoContextus* c)
{
    constans Castellum* k = _castellum(c->piscina, CASTELLA_ANULUS,
        V, XIV);
                Statua* herbae;
                Statua* scandentes;
                   f32  aestas[III];
                   s32  t;

    CREDO_NECESSE_NON_NIHIL(k);
    herbae = castella_herbae_struere(c->piscina, k, XIV, V, NIHIL);
    scandentes = castella_herbae_scandentes_struere(c->piscina, k,
        XIV, V, NIHIL);
    CREDO_NECESSE_NON_NIHIL(herbae);
    CREDO_NECESSE_NON_NIHIL(scandentes);

    CREDO_GRADUS("argumenta");
    CREDO_FALSUM(castella_herbae_tempus(NIHIL, I));
    CREDO_FALSUM(castella_herbae_scandentium_tempus(NIHIL, I));
    /* statua aliena (materiae non congruunt) recusatur */
    CREDO_FALSUM(castella_herbae_tempus(scandentes, I));
    CREDO_FALSUM(castella_herbae_scandentium_tempus(herbae, I));
    /* gradus lucis in autumno quoque servantur */
    CREDO_VERUM(castella_herbae_scandentium_tempus(scandentes, II));
    CREDO_VERUM(scandentes->materiae[ZEPHYRUM].color[ZEPHYRUM]
        < scandentes->materiae[II].color[ZEPHYRUM]);
    CREDO_VERUM(castella_herbae_scandentium_tempus(scandentes, I));

    CREDO_GRADUS("scandentes: aestate virides, autumno rubrae, hieme "
        "nudae");
    memcpy(aestas, scandentes->materiae[ZEPHYRUM].color,
        magnitudo(aestas));
    CREDO_VERUM(aestas[I] > aestas[ZEPHYRUM]);
    CREDO_VERUM(castella_herbae_scandentium_tempus(scandentes, II));
    CREDO_VERUM(scandentes->materiae[ZEPHYRUM].color[ZEPHYRUM]
        > scandentes->materiae[ZEPHYRUM].color[I] * 5.0f);
    CREDO_FALSUM(castella_herbae_scandentium_tempus(scandentes, III));
    CREDO_VERUM(castella_herbae_scandentium_tempus(scandentes,
        ZEPHYRUM));
    CREDO_VERUM(castella_herbae_scandentium_tempus(scandentes, I));
    CREDO_VERUM(memcmp(aestas, scandentes->materiae[ZEPHYRUM].color,
        magnitudo(aestas)) == ZEPHYRUM);
    /* tempus extra fines ut aestas */
    CREDO_VERUM(castella_herbae_scandentium_tempus(scandentes, IX));
    CREDO_VERUM(memcmp(aestas, scandentes->materiae[ZEPHYRUM].color,
        magnitudo(aestas)) == ZEPHYRUM);

    CREDO_GRADUS("herbae: quattuor tempora, colores diversi");
    memcpy(aestas, herbae->materiae[ZEPHYRUM].color, magnitudo(aestas));
    per (t = ZEPHYRUM; t < IV; t++)
    {
        CREDO_VERUM(castella_herbae_tempus(herbae, t));
        si (t != I)
        {
            CREDO_VERUM(memcmp(aestas,
                herbae->materiae[ZEPHYRUM].color, magnitudo(aestas))
                != ZEPHYRUM);
        }
        /* alpha non tangitur */
        CREDO_VERUM(herbae->materiae[ZEPHYRUM].color[III] == 1.0f);
    }
    /* autumno caespes flavescit: rubrum supra viride */
    CREDO_VERUM(castella_herbae_tempus(herbae, II));
    CREDO_VERUM(herbae->materiae[ZEPHYRUM].color[ZEPHYRUM]
        > herbae->materiae[ZEPHYRUM].color[I]);
    CREDO_VERUM(castella_herbae_tempus(herbae, I));
    CREDO_VERUM(memcmp(aestas, herbae->materiae[ZEPHYRUM].color,
        magnitudo(aestas)) == ZEPHYRUM);
}

interior vacuum
_sectio_dumi (
    CredoContextus* c)
{
               Castellum* k = _castellum(c->piscina, CASTELLA_ANULUS,
                   V, XIV);
               Castellum* integrum = _castellum(c->piscina,
                   CASTELLA_ANULUS, V, ZEPHYRUM);
    CastellaHerbaeNumeri  n;
    CastellaHerbaeNumeri  iuvenis;
    CastellaHerbaeNumeri  iterum;
                  Statua* s;
                  Statua* altera;
                     i32  j;
                     s32  procul = ZEPHYRUM;
                     f32  aestas[III];

    CREDO_NECESSE_NON_NIHIL(k);
    CREDO_NECESSE_NON_NIHIL(integrum);

    CREDO_GRADUS("argumenta; sine ruderibus nulli; ante aetatem V nulli");
    n.dumi = VII;
    CREDO_NIHIL(castella_herbae_dumi_struere(NIHIL, k, XIV, LV, V, &n));
    CREDO_AEQUALIS_I32(n.dumi, ZEPHYRUM);
    CREDO_NIHIL(castella_herbae_dumi_struere(c->piscina, NIHIL, XIV,
        LV, V, &n));
    CREDO_NIHIL(castella_herbae_dumi_struere(c->piscina, k, XIV,
        ZEPHYRUM, V, &n));
    CREDO_NIHIL(castella_herbae_dumi_struere(c->piscina, k, IV, LV, V,
        &n));
    CREDO_AEQUALIS_I32(n.dumi, ZEPHYRUM);

    s = castella_herbae_dumi_struere(c->piscina, k, XIV, LV, V, &n);
    CREDO_NECESSE_NON_NIHIL(s);

    CREDO_GRADUS("numeri: gleba XX triangulorum per dumum");
    CREDO_MAIOR_I32(n.dumi, X);
    CREDO_AEQUALIS_I32(n.triangula, n.dumi * XX);
    CREDO_AEQUALIS_I32(s->indicum, n.triangula * III);
    CREDO_MINOR_I32(n.triangula, 6000);
    CREDO_AEQUALIS_I32(s->materiarum, I);
    CREDO_VERUM(s->materiae[ZEPHYRUM].nivalis);

    CREDO_GRADUS("dumi prope muros iacent (in acervis), supra humum");
    per (j = ZEPHYRUM; j < s->verticum; j++)
    {
        si (castella_terra_spatium(k, s->positiones[j * III],
            s->positiones[j * III + II]) > 14.0f)
        {
            procul++;
        }
    }
    CREDO_AEQUALIS_S32(procul, ZEPHYRUM);

    CREDO_GRADUS("aetate maiore plures; idem semen idem; aliud aliud");
    (vacuum)castella_herbae_dumi_struere(c->piscina, k, VII, LV, V,
        &iuvenis);
    CREDO_VERUM(iuvenis.dumi * II < n.dumi);
    altera = castella_herbae_dumi_struere(c->piscina, k, XIV, LV, V,
        &iterum);
    CREDO_NECESSE_NON_NIHIL(altera);
    CREDO_AEQUALIS_I32(iterum.dumi, n.dumi);
    CREDO_VERUM(memcmp(altera->positiones, s->positiones,
        (memoriae_index)s->verticum * III * magnitudo(f32))
        == ZEPHYRUM);
    altera = castella_herbae_dumi_struere(c->piscina, k, XIV, LV, VI,
        &iterum);
    CREDO_NECESSE_NON_NIHIL(altera);
    CREDO_VERUM(altera->verticum != s->verticum
        || memcmp(altera->positiones, s->positiones,
            (memoriae_index)s->verticum * III * magnitudo(f32))
            != ZEPHYRUM);

    /* acervi humiliores: dumi pauciores aut alibi (humilius) */
    CREDO_GRADUS("pauciora rudera: dumi alii");
    altera = castella_herbae_dumi_struere(c->piscina, k, XIV, VIII, V,
        &iterum);
    CREDO_VERUM(!altera || iterum.dumi != n.dumi
        || memcmp(altera->positiones, s->positiones,
            (memoriae_index)s->verticum * III * magnitudo(f32))
            != ZEPHYRUM);

    CREDO_GRADUS("murus integer: nulli acervi, nulli dumi");
    CREDO_NIHIL(castella_herbae_dumi_struere(c->piscina, integrum, XIV,
        LV, V, &iterum));
    CREDO_AEQUALIS_I32(iterum.dumi, ZEPHYRUM);

    CREDO_GRADUS("tempus anni: autumno rubescunt, hieme fusci manent");
    CREDO_FALSUM(castella_herbae_dumorum_tempus(NIHIL, I));
    memcpy(aestas, s->materiae[ZEPHYRUM].color, magnitudo(aestas));
    CREDO_VERUM(aestas[I] > aestas[ZEPHYRUM]);
    CREDO_VERUM(castella_herbae_dumorum_tempus(s, II));
    CREDO_VERUM(s->materiae[ZEPHYRUM].color[ZEPHYRUM]
        > s->materiae[ZEPHYRUM].color[I]);
    CREDO_VERUM(castella_herbae_dumorum_tempus(s, III));
    CREDO_VERUM(s->materiae[ZEPHYRUM].color[I] < 0.1f);
    CREDO_VERUM(castella_herbae_dumorum_tempus(s, I));
    CREDO_VERUM(memcmp(aestas, s->materiae[ZEPHYRUM].color,
        magnitudo(aestas)) == ZEPHYRUM);
}

interior vacuum
_sectio_arbores (
    CredoContextus* c)
{
              Castellum* k = _castellum(c->piscina, CASTELLA_ANULUS,
                  V, XIV);
    CastellaHerbaeArbor arbores[CASTELLA_HERBAE_ARBORES_MAXIMAE];
    CastellaHerbaeArbor iterum[CASTELLA_HERBAE_ARBORES_MAXIMAE];
                    s32 n;
                    s32 m;
                    s32 j;
                    s32 semen;
                    s32 in_muro        = ZEPHYRUM;
                    s32 in_acervo      = ZEPHYRUM;
                    s32 summa_muri     = ZEPHYRUM;
                    s32 summa_sine     = ZEPHYRUM;
                    s32 summa_iuvenis  = ZEPHYRUM;

    CREDO_NECESSE_NON_NIHIL(k);

    CREDO_GRADUS("argumenta");
    CREDO_AEQUALIS_S32(castella_herbae_arbores(NIHIL, k, XIV, LV, V,
        arbores, CASTELLA_HERBAE_ARBORES_MAXIMAE), ZEPHYRUM);
    CREDO_AEQUALIS_S32(castella_herbae_arbores(c->piscina, NIHIL, XIV,
        LV, V, arbores, CASTELLA_HERBAE_ARBORES_MAXIMAE), ZEPHYRUM);
    CREDO_AEQUALIS_S32(castella_herbae_arbores(c->piscina, k, XIV, LV,
        V, NIHIL, CASTELLA_HERBAE_ARBORES_MAXIMAE), ZEPHYRUM);
    CREDO_AEQUALIS_S32(castella_herbae_arbores(c->piscina, k, XIV, LV,
        V, arbores, ZEPHYRUM), ZEPHYRUM);
    /* ante aetatem V nullae */
    CREDO_AEQUALIS_S32(castella_herbae_arbores(c->piscina, k, IV, LV,
        V, arbores, CASTELLA_HERBAE_ARBORES_MAXIMAE), ZEPHYRUM);

    CREDO_GRADUS("per semina: loca in muro aut acervo, mensura in "
        "finibus, capacitas servatur");
    per (semen = I; semen <= XII; semen++)
    {
        n = castella_herbae_arbores(c->piscina, k, XIV, LV,
            (i32)semen, arbores, CASTELLA_HERBAE_ARBORES_MAXIMAE);
        CREDO_VERUM(n >= ZEPHYRUM
            && n <= CASTELLA_HERBAE_ARBORES_MAXIMAE);
        per (j = ZEPHYRUM; j < n; j++)
        {
            f32 d = castella_terra_spatium(k, arbores[j].x,
                arbores[j].z);

            CREDO_VERUM(arbores[j].mensura >= 0.9f
                && arbores[j].mensura <= 3.6f);
            si (arbores[j].in_acervo)
            {
                in_acervo++;
                CREDO_VERUM(d < 14.0f);
            }
            alioquin
            {
                in_muro++;
                /* in medio muro */
                CREDO_VERUM(d < -0.4f);
            }
        }
        summa_muri += n;
        /* sine ruderibus: solum in muris */
        m = castella_herbae_arbores(c->piscina, k, XIV, ZEPHYRUM,
            (i32)semen, iterum, CASTELLA_HERBAE_ARBORES_MAXIMAE);
        per (j = ZEPHYRUM; j < m; j++)
        {
            CREDO_VERUM(!iterum[j].in_acervo);
        }
        summa_sine += m;
        /* aetate VI: pauciores aut minores */
        m = castella_herbae_arbores(c->piscina, k, VI, LV,
            (i32)semen, iterum, CASTELLA_HERBAE_ARBORES_MAXIMAE);
        per (j = ZEPHYRUM; j < m; j++)
        {
            CREDO_VERUM(!iterum[j].in_acervo);
            CREDO_VERUM(iterum[j].mensura < 1.6f);
        }
        summa_iuvenis += m;
        /* capacitas II */
        CREDO_VERUM(castella_herbae_arbores(c->piscina, k, XIV, LV,
            (i32)semen, iterum, II) <= II);
    }
    CREDO_MAIOR_S32(in_muro, ZEPHYRUM);
    CREDO_MAIOR_S32(in_acervo, ZEPHYRUM);
    CREDO_VERUM(summa_sine < summa_muri);
    CREDO_MAIOR_S32(summa_iuvenis, ZEPHYRUM);
    /* paucae: minus quam capacitas plena in mediis */
    CREDO_MINOR_S32(summa_muri, XII * CASTELLA_HERBAE_ARBORES_MAXIMAE);

    CREDO_GRADUS("semina alia loca alia dant");
    {
        s32 varia = ZEPHYRUM;

        n = castella_herbae_arbores(c->piscina, k, XIV, ZEPHYRUM, I,
            arbores, CASTELLA_HERBAE_ARBORES_MAXIMAE);
        per (semen = II; semen <= XII; semen++)
        {
            m = castella_herbae_arbores(c->piscina, k, XIV, ZEPHYRUM,
                (i32)semen, iterum, CASTELLA_HERBAE_ARBORES_MAXIMAE);
            si (   m != n || (n > ZEPHYRUM
                && iterum[ZEPHYRUM].x != arbores[ZEPHYRUM].x))
            {
                varia++;
            }
        }
        CREDO_MAIOR_S32(varia, V);
    }

    CREDO_GRADUS("idem semen idem");
    n = castella_herbae_arbores(c->piscina, k, XIV, LV, V, arbores,
        CASTELLA_HERBAE_ARBORES_MAXIMAE);
    m = castella_herbae_arbores(c->piscina, k, XIV, LV, V, iterum,
        CASTELLA_HERBAE_ARBORES_MAXIMAE);
    CREDO_AEQUALIS_S32(n, m);
    per (j = ZEPHYRUM; j < n; j++)
    {
        CREDO_VERUM(arbores[j].x == iterum[j].x
            && arbores[j].y == iterum[j].y
            && arbores[j].z == iterum[j].z
            && arbores[j].sors == iterum[j].sors);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "argumenta", _sectio_argumenta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "statua", _sectio_statua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aetas", _sectio_aetas, NIHIL, NIHIL, NIHIL, NIHIL },
    { "scandentes", _sectio_scandentes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tempus", _sectio_tempus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "dumi", _sectio_dumi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "arbores", _sectio_arbores, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("castella_herbae", SECTIONES);
}
