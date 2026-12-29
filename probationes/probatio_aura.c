/* probatio_aura.c - Aura: metae generum, genus partis diei, gradus ad
 * metam, effectus in lucem. */

#include "latina.h"
#include "credo.h"
#include "aura.h"
#include <math.h>
#include <string.h>

interior b32
_prope (
    f32 a,
    f32 b,
    f32 tolerantia)
{
    redde fabs((f64)(a - b)) <= (f64)tolerantia;
}

interior vacuum
_sectio_metae (
    CredoContextus* c)
{
    AuraNumeri n;
           s32 k;

    (vacuum)c;
    CREDO_GRADUS("serena: caelum apertum, nihil cadit");
    n = aura_meta(AURA_SERENA);
    CREDO_VERUM(n.nubes < 0.2f);
    CREDO_VERUM(_prope(n.praecipitatio, 0.0f, 0.0f));
    CREDO_VERUM(_prope(n.ventus, 1.0f, 0.0f));

    CREDO_GRADUS("nubila: nubes sine pluvia");
    n = aura_meta(AURA_NUBILA);
    CREDO_VERUM(n.nubes > 0.7f);
    CREDO_VERUM(_prope(n.praecipitatio, 0.0f, 0.0f));

    CREDO_GRADUS("imber gravior pluvia, ventus fortior");
    CREDO_VERUM(aura_meta(AURA_IMBER).praecipitatio
        > aura_meta(AURA_PLUVIA).praecipitatio);
    CREDO_VERUM(aura_meta(AURA_IMBER).ventus
        > aura_meta(AURA_PLUVIA).ventus);
    CREDO_VERUM(aura_meta(AURA_PLUVIA).umor > 0.9f);

    CREDO_GRADUS("nix cadit sed solum non madefacit");
    CREDO_VERUM(aura_meta(AURA_NIX).praecipitatio > 0.3f);
    CREDO_VERUM(_prope(aura_meta(AURA_NIX).umor, 0.0f, 0.0f));

    CREDO_GRADUS("genus ignotum: serena");
    n = aura_meta(-I);
    CREDO_VERUM(_prope(n.nubes, aura_meta(AURA_SERENA).nubes, 0.0f));
    n = aura_meta(AURA_GENERA);
    CREDO_VERUM(_prope(n.nubes, aura_meta(AURA_SERENA).nubes, 0.0f));

    CREDO_GRADUS("tituli");
    per (k = ZEPHYRUM; k < AURA_GENERA; k++)
    {
        CREDO_VERUM(strlen(aura_generis_titulus(k)) > II);
    }
    CREDO_VERUM(strcmp(aura_generis_titulus(AURA_IMBER), "imber")
        == ZEPHYRUM);
    CREDO_VERUM(strcmp(aura_generis_titulus(XCIX), "ignota")
        == ZEPHYRUM);
}

/* quot partes ex 'numerus' genus datum habent */
interior i32
_numerare (
    s32 tempus_anni,
    f32 locus,
    s32 genus,
    i32 numerus)
{
    i32 n = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (aura_genus_partis(VII, tempus_anni, locus,
                k / AURA_PARTES_DIEI, k % AURA_PARTES_DIEI) == genus)
        {
            n++;
        }
    }
    redde n;
}

interior vacuum
_sectio_genus (
    CredoContextus* c)
{
    i32 serenae;
    i32 pluviae;
    i32 k;
    b32 differt = FALSUM;

    (vacuum)c;
    CREDO_GRADUS("functio pura: eadem argumenta idem genus");
    per (k = ZEPHYRUM; k < XL; k++)
    {
        CREDO_AEQUALIS_S32(
            aura_genus_partis(VII, I, 0.5f, k, k % III),
            aura_genus_partis(VII, I, 0.5f, k, k % III));
    }

    CREDO_GRADUS("semen aliud aliam seriem dat");
    per (k = ZEPHYRUM; k < LX; k++)
    {
        si (aura_genus_partis(VII, ZEPHYRUM, 0.5f, k, ZEPHYRUM)
            != aura_genus_partis(VIII, ZEPHYRUM, 0.5f, k, ZEPHYRUM))
        {
            differt = VERUM;
        }
    }
    CREDO_VERUM(differt);

    CREDO_GRADUS("pars diei et dies genus mutant");
    differt = FALSUM;
    per (k = ZEPHYRUM; k < LX; k++)
    {
        si (aura_genus_partis(VII, ZEPHYRUM, 0.5f, k, ZEPHYRUM)
            != aura_genus_partis(VII, ZEPHYRUM, 0.5f, k, I))
        {
            differt = VERUM;
        }
    }
    CREDO_VERUM(differt);
    differt = FALSUM;
    per (k = ZEPHYRUM; k < LX; k++)
    {
        si (aura_genus_partis(VII, ZEPHYRUM, 0.5f, k, ZEPHYRUM)
            != aura_genus_partis(VII, ZEPHYRUM, 0.5f, k + I,
                   ZEPHYRUM))
        {
            differt = VERUM;
        }
    }
    CREDO_VERUM(differt);

    CREDO_GRADUS("genus semper validum");
    per (k = ZEPHYRUM; k < CC; k++)
    {
        s32 g = aura_genus_partis(k, (s32)(k % IV), 0.5f, k * III, k);

        CREDO_VERUM(g >= ZEPHYRUM && g < AURA_GENERA);
    }

    CREDO_GRADUS("aestate serenitas plurima; omnia genera adsunt");
    serenae = _numerare(I, 0.5f, AURA_SERENA, MM);
    CREDO_VERUM(serenae > CM && serenae < MCD);
    CREDO_VERUM(_numerare(I, 0.5f, AURA_NUBILA, MM) > CC);
    CREDO_VERUM(_numerare(I, 0.5f, AURA_PLUVIA, MM) > C);
    CREDO_VERUM(_numerare(I, 0.5f, AURA_IMBER, MM) > L);
    CREDO_AEQUALIS_I32(_numerare(I, 0.5f, AURA_NIX, MM), ZEPHYRUM);

    CREDO_GRADUS("hieme nix pro pluvia; numquam pluit");
    CREDO_VERUM(_numerare(III, 0.5f, AURA_NIX, MM) > CCC);
    CREDO_AEQUALIS_I32(_numerare(III, 0.5f, AURA_PLUVIA, MM),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(_numerare(III, 0.5f, AURA_IMBER, MM),
        ZEPHYRUM);

    CREDO_GRADUS("locus umidus saepius pluit quam aridus");
    pluviae = _numerare(ZEPHYRUM, 1.0f, AURA_PLUVIA, MM)
        + _numerare(ZEPHYRUM, 1.0f, AURA_IMBER, MM);
    CREDO_VERUM(pluviae > _numerare(ZEPHYRUM, 0.0f, AURA_PLUVIA, MM)
        + _numerare(ZEPHYRUM, 0.0f, AURA_IMBER, MM) + CC);
    CREDO_VERUM(_numerare(ZEPHYRUM, 0.0f, AURA_SERENA, MM)
        > _numerare(ZEPHYRUM, 1.0f, AURA_SERENA, MM) + CC);

    CREDO_GRADUS("locus extra limites truncatur; tempus ignotum"
        " aestas");
    per (k = ZEPHYRUM; k < XL; k++)
    {
        CREDO_AEQUALIS_S32(aura_genus_partis(III, II, 5.0f, k, I),
            aura_genus_partis(III, II, 1.0f, k, I));
        CREDO_AEQUALIS_S32(aura_genus_partis(III, II, -5.0f, k, I),
            aura_genus_partis(III, II, 0.0f, k, I));
        CREDO_AEQUALIS_S32(aura_genus_partis(III, IX, 0.5f, k, I),
            aura_genus_partis(III, I, 0.5f, k, I));
    }
}

interior vacuum
_sectio_partis (
    CredoContextus* c)
{
          Aura a;
    AuraNumeri n;
    AuraNumeri m;
           f32 minima       = 9.0f;
           f32 maxima       = -9.0f;
           f32 summa_arida  = 0.0f;
           f32 summa_umida  = 0.0f;
           i32 serenae      = ZEPHYRUM;
           i32 paucae       = ZEPHYRUM;
           i32 k;
           s32 genus;

    (vacuum)c;
    CREDO_GRADUS("functio pura; genus idem ac aura_genus_partis;"
        " pars non serena metam generis sui habet");
    per (k = ZEPHYRUM; k < DC; k++)
    {
        n = aura_meta_partis(VII, I, 0.5f, k / AURA_PARTES_DIEI,
            k % AURA_PARTES_DIEI, &genus);
        m = aura_meta_partis(VII, I, 0.5f, k / AURA_PARTES_DIEI,
            k % AURA_PARTES_DIEI, NIHIL);
        CREDO_VERUM(memcmp(&n, &m, magnitudo(n)) == ZEPHYRUM);
        CREDO_AEQUALIS_S32(genus, aura_genus_partis(VII, I, 0.5f,
            k / AURA_PARTES_DIEI, k % AURA_PARTES_DIEI));
        m = aura_meta(genus);
        si (genus != AURA_SERENA)
        {
            CREDO_VERUM(memcmp(&n, &m, magnitudo(n)) == ZEPHYRUM);
            perge;
        }
        /* serena: nubes solae variant */
        m.nubes = n.nubes;
        CREDO_VERUM(memcmp(&n, &m, magnitudo(n)) == ZEPHYRUM);
        serenae++;
        si (n.nubes < minima)
        {
            minima = n.nubes;
        }
        si (n.nubes > maxima)
        {
            maxima = n.nubes;
        }
        si (n.nubes < 0.15f)
        {
            paucae++;
        }
    }

    CREDO_GRADUS("dies sereni variant: a caelo fere vacuo ad nubes"
        " sparsas, saepius pauciores, numquam caelum clausum");
    CREDO_VERUM(serenae > CC);
    CREDO_VERUM(minima >= 0.03f && minima < 0.05f);
    CREDO_VERUM(maxima > 0.35f && maxima <= 0.50f);
    CREDO_VERUM(paucae * II > serenae);
    CREDO_VERUM(paucae < serenae);

    CREDO_GRADUS("semen aliud aliam copiam nubium dat");
    {
        i32 aliae = ZEPHYRUM;
        i32 ambae = ZEPHYRUM;
        s32 genus_alterum;

        per (k = ZEPHYRUM; k < DC; k++)
        {
            /* locus 0: ponderibus serenitas fere sola, ut partes
             * utroque semine serenae multae sint */
            n = aura_meta_partis(VII, I, 0.0f, k, ZEPHYRUM, &genus);
            m = aura_meta_partis(VIII, I, 0.0f, k, ZEPHYRUM,
                &genus_alterum);
            si (genus != AURA_SERENA || genus_alterum != AURA_SERENA)
            {
                perge;
            }
            ambae++;
            si (!_prope(n.nubes, m.nubes, 0.01f))
            {
                aliae++;
            }
        }
        CREDO_VERUM(ambae > C);
        CREDO_VERUM(aliae * II > ambae);
    }

    CREDO_GRADUS("locus umidus plures nubes sereno die habet;"
        " maxima tenetur");
    per (k = ZEPHYRUM; k < DC; k++)
    {
        /* tempus et dies eadem: genus cum loco mutari potest, ergo
         * sortem ipsam per partes utrubique serenas comparamus */
        n = aura_meta_partis(VII, I, 0.0f, k, ZEPHYRUM, &genus);
        si (genus != AURA_SERENA)
        {
            perge;
        }
        m = aura_meta_partis(VII, I, 1.0f, k, ZEPHYRUM, &genus);
        si (genus != AURA_SERENA)
        {
            perge;
        }
        CREDO_VERUM(m.nubes >= n.nubes);
        CREDO_VERUM(m.nubes <= 0.50f);
        summa_arida += n.nubes;
        summa_umida += m.nubes;
    }
    CREDO_VERUM(summa_umida > summa_arida * 1.5f);

    CREDO_GRADUS("meta propria: status manet et sequitur; numeri"
        " truncantur; genus ignotum serena");
    aura_initiare(&a, AURA_SERENA);
    n        = aura_meta(AURA_SERENA);
    n.nubes  = 0.40f;
    aura_metam_propriam_ponere(&a, AURA_SERENA, n);
    CREDO_VERUM(_prope(a.status.nubes, 0.05f, 0.0001f));
    CREDO_VERUM(_prope(a.meta.nubes, 0.40f, 0.0001f));
    aura_gradi(&a, 30.0f);
    CREDO_VERUM(a.status.nubes > 0.15f && a.status.nubes < 0.40f);
    aura_gradi(&a, 900.0f);
    CREDO_VERUM(_prope(a.status.nubes, 0.40f, 0.01f));
    n.nubes          = 5.0f;
    n.praecipitatio  = -2.0f;
    n.ventus         = 99.0f;
    aura_metam_propriam_ponere(&a, XCIX, n);
    CREDO_AEQUALIS_S32(a.genus, AURA_SERENA);
    CREDO_VERUM(_prope(a.meta.nubes, 1.0f, 0.0f));
    CREDO_VERUM(_prope(a.meta.praecipitatio, 0.0f, 0.0f));
    CREDO_VERUM(a.meta.ventus <= 4.0f);
    aura_metam_propriam_ponere(NIHIL, AURA_SERENA, n);

    CREDO_GRADUS("aura_metam_ponere idem ac meta propria generis");
    aura_initiare(&a, AURA_SERENA);
    aura_metam_ponere(&a, AURA_IMBER);
    n = aura_meta(AURA_IMBER);
    CREDO_VERUM(memcmp(&a.meta, &n, magnitudo(n)) == ZEPHYRUM);
}

interior vacuum
_sectio_gradus (
    CredoContextus* c)
{
    Aura a;
    Aura b;
     f32 prior;
     i32 k;

    (vacuum)c;
    CREDO_GRADUS("initium: status statim meta");
    aura_initiare(&a, AURA_IMBER);
    CREDO_AEQUALIS_S32(a.genus, AURA_IMBER);
    CREDO_VERUM(_prope(a.status.nubes, 1.0f, 0.0f));
    CREDO_VERUM(_prope(a.status.praecipitatio, 1.0f, 0.0f));
    CREDO_VERUM(!a.nivalis);
    aura_initiare(&a, AURA_NIX);
    CREDO_VERUM(a.nivalis);
    aura_initiare(NIHIL, AURA_NIX);
    aura_metam_ponere(NIHIL, AURA_NIX);
    aura_gradi(NIHIL, 1.0f);

    CREDO_GRADUS("meta mutata: status manet, deinde lente sequitur");
    aura_initiare(&a, AURA_SERENA);
    aura_metam_ponere(&a, AURA_PLUVIA);
    CREDO_VERUM(a.status.nubes < 0.2f);
    aura_gradi(&a, 1.0f);
    CREDO_VERUM(a.status.nubes > 0.05f && a.status.nubes < 0.2f);

    CREDO_GRADUS("pluvia nubes densas exspectat");
    CREDO_VERUM(_prope(a.status.praecipitatio, 0.0f, 0.0f));
    per (k = ZEPHYRUM; k < XX; k++)
    {
        aura_gradi(&a, 1.0f);
    }
    CREDO_VERUM(a.status.nubes < 0.6f);
    CREDO_VERUM(_prope(a.status.praecipitatio, 0.0f, 0.0f));
    per (k = ZEPHYRUM; k < CC; k++)
    {
        aura_gradi(&a, 1.0f);
    }
    CREDO_VERUM(a.status.nubes > 0.9f);
    CREDO_VERUM(_prope(a.status.praecipitatio, 0.45f, 0.02f));

    CREDO_GRADUS("numquam ultra metam, numquam retro");
    aura_initiare(&a, AURA_SERENA);
    aura_metam_ponere(&a, AURA_NUBILA);
    prior = a.status.nubes;
    per (k = ZEPHYRUM; k < D; k++)
    {
        aura_gradi(&a, 0.7f);
        CREDO_VERUM(a.status.nubes >= prior);
        CREDO_VERUM(a.status.nubes <= a.meta.nubes + 0.0001f);
        prior = a.status.nubes;
    }
    CREDO_VERUM(_prope(a.status.nubes, a.meta.nubes, 0.01f));

    CREDO_GRADUS("solum pluvia madescit, postea lente siccatur");
    aura_initiare(&a, AURA_SERENA);
    aura_metam_ponere(&a, AURA_IMBER);
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        aura_gradi(&a, 1.0f);
    }
    CREDO_VERUM(a.status.umor > 0.9f);
    aura_metam_ponere(&a, AURA_SERENA);
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        aura_gradi(&a, 1.0f);
    }
    CREDO_VERUM(a.status.praecipitatio < 0.01f);
    CREDO_VERUM(a.status.nubes < 0.1f);
    CREDO_VERUM(a.status.umor > 0.2f);
    per (k = ZEPHYRUM; k < MMM; k++)
    {
        aura_gradi(&a, 1.0f);
    }
    CREDO_VERUM(a.status.umor < 0.02f);

    CREDO_GRADUS("nix solum non madefacit");
    aura_initiare(&a, AURA_SERENA);
    aura_metam_ponere(&a, AURA_NIX);
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        aura_gradi(&a, 1.0f);
    }
    CREDO_VERUM(a.nivalis);
    CREDO_VERUM(a.status.praecipitatio > 0.5f);
    CREDO_VERUM(_prope(a.status.umor, 0.0f, 0.0f));

    CREDO_GRADUS("nix post pluviam: pluvia primum desinit");
    aura_initiare(&a, AURA_PLUVIA);
    aura_metam_ponere(&a, AURA_NIX);
    CREDO_VERUM(!a.nivalis);
    aura_gradi(&a, 5.0f);
    CREDO_VERUM(!a.nivalis);
    CREDO_VERUM(a.status.praecipitatio < 0.45f);
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        aura_gradi(&a, 1.0f);
    }
    CREDO_VERUM(a.nivalis);
    CREDO_VERUM(a.status.praecipitatio > 0.5f);

    CREDO_GRADUS("gradus longus idem ac multi breves; dt pravum"
        " nihil");
    aura_initiare(&a, AURA_SERENA);
    aura_metam_ponere(&a, AURA_IMBER);
    b = a;
    aura_gradi(&a, 30.0f);
    per (k = ZEPHYRUM; k < LX; k++)
    {
        aura_gradi(&b, 0.5f);
    }
    CREDO_VERUM(_prope(a.status.nubes, b.status.nubes, 0.0005f));
    CREDO_VERUM(_prope(a.status.ventus, b.status.ventus, 0.0005f));
    b = a;
    aura_gradi(&a, 0.0f);
    aura_gradi(&a, -3.0f);
    CREDO_VERUM(memcmp(&a, &b, magnitudo(a)) == ZEPHYRUM);
}

interior vacuum
_sectio_effectus (
    CredoContextus* c)
{
            Aura a;
    AuraEffectus e;
    AuraEffectus f;

    (vacuum)c;
    CREDO_GRADUS("aura nulla: effectus neutri");
    e = aura_effectus(NIHIL);
    CREDO_VERUM(_prope(e.sol, 1.0f, 0.0f));
    CREDO_VERUM(_prope(e.caelum, 1.0f, 0.0f));
    CREDO_VERUM(_prope(e.pictum, 1.0f, 0.0f));
    CREDO_VERUM(_prope(e.griseum, 0.0f, 0.0f));
    CREDO_VERUM(_prope(e.discus, 1.0f, 0.0f));
    CREDO_VERUM(_prope(e.nebula, 1.0f, 0.0f));
    CREDO_VERUM(_prope(e.ventus, 1.0f, 0.0f));
    CREDO_VERUM(_prope(e.pluvia + e.nix + e.umor, 0.0f, 0.0f));

    CREDO_GRADUS("serena: fere nihil mutat");
    aura_initiare(&a, AURA_SERENA);
    e = aura_effectus(&a);
    CREDO_VERUM(e.sol > 0.95f && e.caelum > 0.95f);
    CREDO_VERUM(e.caelum < 1.05f && e.pictum > 0.95f);
    CREDO_VERUM(_prope(e.discus, 1.0f, 0.0f));
    CREDO_VERUM(e.nebula < 1.1f);
    CREDO_VERUM(_prope(e.pluvia + e.nix, 0.0f, 0.0f));

    CREDO_GRADUS("nubes sparsae (dies serenus nubilosior): caelum"
        " inter eas apertum, nihil obscuratur, discus patet");
    a.status.nubes  = 0.45f;
    e               = aura_effectus(&a);
    CREDO_VERUM(_prope(e.sol, 1.0f, 0.001f));
    CREDO_VERUM(_prope(e.caelum, 1.0f, 0.001f));
    CREDO_VERUM(_prope(e.pictum, 1.0f, 0.001f));
    CREDO_VERUM(_prope(e.griseum, 0.0f, 0.001f));
    CREDO_VERUM(_prope(e.discus, 1.0f, 0.0f));
    CREDO_VERUM(_prope(e.nebula, 1.0f, 0.001f));

    CREDO_GRADUS("caelum se claudens: effectus cum copia crescunt");
    a.status.nubes  = 0.65f;
    f               = aura_effectus(&a);
    CREDO_VERUM(f.sol < e.sol && f.sol > 0.6f);
    CREDO_VERUM(f.griseum > 0.3f && f.griseum < 0.7f);
    CREDO_VERUM(f.discus < 1.0f && f.discus > 0.0f);
    CREDO_VERUM(f.caelum > e.caelum);

    CREDO_GRADUS("nubila: sol fere sublatus, lux caeli diffusa"
        " crescit, caelum pictum obscurius, discus tectus");
    aura_initiare(&a, AURA_NUBILA);
    e = aura_effectus(&a);
    CREDO_VERUM(e.sol < 0.45f);
    CREDO_VERUM(e.caelum > 1.2f && e.caelum < 1.5f);
    CREDO_VERUM(e.pictum > 0.7f && e.pictum < 0.85f);
    CREDO_VERUM(e.caelum > e.sol);
    CREDO_VERUM(_prope(e.discus, 0.0f, 0.0f));
    CREDO_VERUM(e.griseum > 0.8f);
    CREDO_VERUM(_prope(e.pluvia + e.nix, 0.0f, 0.0f));

    CREDO_GRADUS("imber obscurior et nebulosior quam pluvia");
    aura_initiare(&a, AURA_PLUVIA);
    e = aura_effectus(&a);
    aura_initiare(&a, AURA_IMBER);
    f = aura_effectus(&a);
    CREDO_VERUM(f.sol < e.sol);
    CREDO_VERUM(f.caelum < e.caelum);
    CREDO_VERUM(f.pictum < e.pictum);
    CREDO_VERUM(f.caelum > 0.9f);
    CREDO_VERUM(f.nebula > e.nebula);
    CREDO_VERUM(f.ventus > e.ventus);
    CREDO_VERUM(_prope(e.pluvia, 0.45f, 0.001f));
    CREDO_VERUM(_prope(f.pluvia, 1.0f, 0.001f));
    CREDO_VERUM(_prope(f.nix, 0.0f, 0.0f));
    CREDO_VERUM(_prope(f.umor, 1.0f, 0.001f));

    CREDO_GRADUS("nix: nix cadit, non pluvia");
    aura_initiare(&a, AURA_NIX);
    e = aura_effectus(&a);
    CREDO_VERUM(_prope(e.nix, 0.6f, 0.001f));
    CREDO_VERUM(_prope(e.pluvia, 0.0f, 0.0f));
    CREDO_VERUM(_prope(e.umor, 0.0f, 0.0f));

    CREDO_GRADUS("status extra limites: effectus intra limites");
    aura_initiare(&a, AURA_IMBER);
    a.status.nubes          = 7.0f;
    a.status.praecipitatio  = 9.0f;
    a.status.umor           = -4.0f;
    e                       = aura_effectus(&a);
    CREDO_VERUM(e.sol >= 0.0f && e.sol <= 1.0f);
    CREDO_VERUM(e.caelum > 0.0f && e.caelum <= 1.4f);
    CREDO_VERUM(e.pictum > 0.0f && e.pictum <= 1.0f);
    CREDO_VERUM(_prope(e.pluvia, 1.0f, 0.0f));
    CREDO_VERUM(_prope(e.umor, 0.0f, 0.0f));
    CREDO_VERUM(_prope(e.discus, 0.0f, 0.0f));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "metae", _sectio_metae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "genus", _sectio_genus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "partis", _sectio_partis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gradus", _sectio_gradus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "effectus", _sectio_effectus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("aura", SECTIONES);
}
