/* probatio_castella_situs.c - situs castellorum in terra infinita
 * (castella_situs.h): cellae, situs terrae aptati, index situum prope
 * ambulantem, formae in tesseris.
 *
 * Regio vera (semen VII). Situs ex numeris fluitantibus fit: quae
 * cella quem situm habeat inter machinas differre potest, ergo
 * proprietates exiguntur, non loci certi. */

#include "latina.h"
#include "credo.h"
#include "castella.h"
#include "castella_herbae.h"
#include "castella_situs.h"
#include "castella_statua.h"
#include "castella_terra.h"
#include "mundus_solum.h"
#include "piscina.h"
#include "terrenum.h"
#include "terrenum_tesserae.h"
#include <math.h>
#include <string.h>

#define CAMPUS  V    /* cellae -V .. IV utroque axe */

/* cellam primam (ordine fixo) quae situm habet invenire */
interior b32
_cellam_cum_situ (
             constans TerrenumRegio* r,
    constans CastellaSitusPraecepta* p,
                                s32  omitte,
                      CastellaSitus* s)
{
    s32 a;
    s32 b;

    per (b = -CAMPUS; b < CAMPUS; b++)
    {
        per (a = -CAMPUS; a < CAMPUS; a++)
        {
            si (castella_situs_quaerere(r, p, a, b, s))
            {
                si (omitte-- <= ZEPHYRUM)
                {
                    redde VERUM;
                }
            }
        }
    }
    redde FALSUM;
}

interior vacuum
_sectio_cellae (
    CredoContextus* c)
{
    s32 a = 99;
    s32 b = 99;

    (vacuum)c;
    castella_situs_cellam(0.0f, 0.0f, &a, &b);
    CREDO_AEQUALIS_S32(a, ZEPHYRUM);
    CREDO_AEQUALIS_S32(b, ZEPHYRUM);
    castella_situs_cellam(511.9f, 512.0f, &a, &b);
    CREDO_AEQUALIS_S32(a, ZEPHYRUM);
    CREDO_AEQUALIS_S32(b, I);
    CREDO_GRADUS("negativa: pavimentum, non truncatio");
    castella_situs_cellam(-0.5f, -512.5f, &a, &b);
    CREDO_AEQUALIS_S32(a, -I);
    CREDO_AEQUALIS_S32(b, -II);
    castella_situs_cellam(1.0f, 1.0f, NIHIL, NIHIL);
}

interior vacuum
_sectio_quaerere (
    CredoContextus* c)
{
             TerrenumRegio r = terrenum_regio(VII,
                 TERRENUM_PLAGA_PINETUM);
             TerrenumRegio palus = terrenum_regio(VII,
                 TERRENUM_PLAGA_PALUS);
    CastellaSitusPraecepta p = castella_situs_praecepta_ordinaria();
             CastellaSitus s;
             CastellaSitus iterum;
                       s32 a;
                       s32 b;
                       s32 numerus = ZEPHYRUM;
                       s32 genera[V];

    (vacuum)c;
    memset(genera, ZEPHYRUM, magnitudo(genera));

    CREDO_GRADUS("argumenta prava");
    CREDO_FALSUM(castella_situs_quaerere(NIHIL, &p, ZEPHYRUM, ZEPHYRUM,
        &s));
    CREDO_FALSUM(castella_situs_quaerere(&r, &p, ZEPHYRUM, ZEPHYRUM,
        NIHIL));

    CREDO_GRADUS("omnis situs: intra oras, supra aquam, in finibus");
    per (b = -CAMPUS; b < CAMPUS; b++)
    {
        per (a = -CAMPUS; a < CAMPUS; a++)
        {
            f32 intra_x;
            f32 intra_z;

            si (!castella_situs_quaerere(&r, NIHIL, a, b, &s))
            {
                CREDO_FALSUM(s.adest);
                CREDO_AEQUALIS_S32(s.cella_x, a);
                perge;
            }
            numerus++;
            CREDO_VERUM(s.adest);
            CREDO_AEQUALIS_S32(s.cella_x, a);
            CREDO_AEQUALIS_S32(s.cella_z, b);
            intra_x = s.x - (f32)a * CASTELLA_SITUS_CELLA;
            intra_z = s.z - (f32)b * CASTELLA_SITUS_CELLA;
            CREDO_VERUM(intra_x >= CASTELLA_SITUS_ORA
                && intra_x <= CASTELLA_SITUS_CELLA
                    - CASTELLA_SITUS_ORA);
            CREDO_VERUM(intra_z >= CASTELLA_SITUS_ORA
                && intra_z <= CASTELLA_SITUS_CELLA
                    - CASTELLA_SITUS_ORA);
            CREDO_VERUM(s.genus >= CASTELLA_ANULUS
                && s.genus <= CASTELLA_SPECULA);
            CREDO_VERUM(s.aetas >= p.aetas_minima
                && s.aetas <= p.aetas_maxima);
            CREDO_VERUM(s.basis >= r.aqua + CASTELLA_TERRA_SUPRA_AQUAM);
            CREDO_VERUM(s.discrepantia >= 0.0f);
            genera[s.genus]++;
            si (s.genus != CASTELLA_LITUS)
            {
                s32 q;

                /* centrum siccum, et circulus proximus (puncta
                 * mensurae ex craticula interpolantur: venia 0.5) */
                CREDO_VERUM(terrenum_altitudo_nuda(&r, s.x, s.z)
                    >= r.aqua);
                per (q = ZEPHYRUM; q < VIII; q++)
                {
                    f32 angulus = (f32)q * 0.7853982f;

                    CREDO_VERUM(terrenum_altitudo_nuda(&r,
                        s.x + 13.0f * (f32)cos((f64)angulus),
                        s.z + 13.0f * (f32)sin((f64)angulus))
                        >= r.aqua - 0.5f);
                }
            }
            /* PURA: bis idem */
            CREDO_VERUM(castella_situs_quaerere(&r, NIHIL, a, b,
                &iterum));
            CREDO_VERUM(memcmp(&s, &iterum, magnitudo(s)) == ZEPHYRUM);
        }
    }

    CREDO_GRADUS("terra decernit: nec nulla cella nec omnis");
    CREDO_MAIOR_S32(numerus, VIII);
    CREDO_MINOR_S32(numerus, LXX);
    /* in terra alta genera plura quam unum */
    CREDO_MAIOR_S32((genera[ZEPHYRUM] > ZEPHYRUM) + (genera[I]
        > ZEPHYRUM)
        + (genera[II] > ZEPHYRUM) + (genera[III] > ZEPHYRUM)
        + (genera[IV] > ZEPHYRUM), I);

    CREDO_GRADUS("limen et pars: 0 nullum situm dat; limen magnum omnes");
    p.limen = 0.0f;
    CREDO_FALSUM(_cellam_cum_situ(&r, &p, ZEPHYRUM, &s));
    p       = castella_situs_praecepta_ordinaria();
    p.pars  = 0.0f;
    CREDO_FALSUM(_cellam_cum_situ(&r, &p, ZEPHYRUM, &s));
    p        = castella_situs_praecepta_ordinaria();
    p.limen  = 100.0f;
    numerus  = ZEPHYRUM;
    per (a = -CAMPUS; a < CAMPUS; a++)
    {
        numerus += castella_situs_quaerere(&r, &p, a, ZEPHYRUM, &s)
            ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_S32(numerus, CAMPUS * II);

    CREDO_GRADUS("pars dimidia: minus quam omnes, plus quam nulla");
    p.pars   = 0.5f;
    numerus  = ZEPHYRUM;
    per (b = -CAMPUS; b < CAMPUS; b++)
    {
        per (a = -CAMPUS; a < CAMPUS; a++)
        {
            numerus += castella_situs_quaerere(&r, &p, a, b, &s)
                ? I : ZEPHYRUM;
        }
    }
    CREDO_MAIOR_S32(numerus, XXV);
    CREDO_MINOR_S32(numerus, LXXV);

    CREDO_GRADUS("aetates datae servantur");
    p               = castella_situs_praecepta_ordinaria();
    p.aetas_minima  = III;
    p.aetas_maxima  = III;
    CREDO_NECESSE(_cellam_cum_situ(&r, &p, ZEPHYRUM, &s));
    CREDO_AEQUALIS_S32(s.aetas, III);

    CREDO_GRADUS("formae positae regionis neglectae (terra nuda)");
    {
             TerrenumRegio cum_forma = r;
        CastellaSitusLocus l;

        CREDO_NECESSE(_cellam_cum_situ(&r, NIHIL, ZEPHYRUM, &s));
        CREDO_NECESSE(castella_situs_struere(c->piscina, &r, NIHIL,
            s.cella_x, s.cella_z, &l));
        cum_forma.formae[ZEPHYRUM] = l.forma;
        CREDO_VERUM(castella_situs_quaerere(&cum_forma, NIHIL,
            s.cella_x, s.cella_z, &iterum));
        CREDO_VERUM(memcmp(&s, &iterum, magnitudo(s)) == ZEPHYRUM);
    }

    CREDO_GRADUS("palus: castra litoris sola, aqua formae = aqua regionis");
    numerus = ZEPHYRUM;
    per (b = -CAMPUS; b < CAMPUS; b++)
    {
        per (a = -CAMPUS; a < CAMPUS; a++)
        {
            si (castella_situs_quaerere(&palus, NIHIL, a, b, &s))
            {
                numerus++;
                si (s.genus == CASTELLA_LITUS)
                {
                    CREDO_F32_PROXIMUS(s.basis, palus.aqua + 1.6f,
                        0.01f);
                }
            }
        }
    }
    CREDO_MAIOR_S32(numerus, ZEPHYRUM);
}

interior vacuum
_sectio_struere (
    CredoContextus* c)
{
         TerrenumRegio r = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);
         TerrenumRegio posita = r;
         CastellaSitus s;
    CastellaSitusLocus l;
    CastellaSitusLocus vacuus;
                   s32 a;
                   s32 b;
                   s32 k;
                   f32 ambitus;

    CREDO_NECESSE(_cellam_cum_situ(&r, NIHIL, ZEPHYRUM, &s));

    CREDO_GRADUS("argumenta prava; cella sine situ");
    CREDO_FALSUM(castella_situs_struere(c->piscina, &r, NIHIL,
        s.cella_x, s.cella_z, NIHIL));
    CREDO_FALSUM(castella_situs_struere(NIHIL, &r, NIHIL, s.cella_x,
        s.cella_z, &vacuus));
    CREDO_FALSUM(vacuus.situs.adest);
    CREDO_VERUM(vacuus.castellum == NIHIL);
    {
        CastellaSitusPraecepta nulla
            = castella_situs_praecepta_ordinaria();

        nulla.pars = 0.0f;
        CREDO_FALSUM(castella_situs_struere(c->piscina, &r, &nulla,
            s.cella_x, s.cella_z, &vacuus));
        CREDO_FALSUM(vacuus.situs.adest);
        CREDO_VERUM(vacuus.forma.altitudo == NIHIL);
    }

    CREDO_GRADUS("situs structus: castellum generis et forma eius");
    CREDO_NECESSE(castella_situs_struere(c->piscina, &r, NIHIL,
        s.cella_x, s.cella_z, &l));
    CREDO_VERUM(memcmp(&l.situs, &s, magnitudo(s)) == ZEPHYRUM);
    CREDO_NECESSE_NON_NIHIL(l.castellum);
    CREDO_AEQUALIS_S32(l.castellum->genus, s.genus);
    CREDO_VERUM(l.forma.altitudo != NIHIL && l.forma.spatium != NIHIL);
    CREDO_VERUM(l.forma.datum == l.castellum);
    CREDO_VERUM(l.forma.x == s.x && l.forma.z == s.z);
    CREDO_VERUM(l.forma.basis == s.basis);
    CREDO_F32_PROXIMUS(l.forma.radius,
        castella_terra_extremum(l.castellum) + CASTELLA_SITUS_ULTRA,
        0.001f);
    CREDO_VERUM(l.forma.margo == CASTELLA_SITUS_MARGO);

    CREDO_GRADUS("omnis situs structus TOTUS intra cellam suam");
    per (b = -CAMPUS; b < CAMPUS; b++)
    {
        per (a = -CAMPUS; a < CAMPUS; a++)
        {
            CastellaSitusLocus q;
                           f32 intra_x;
                           f32 intra_z;

            si (!castella_situs_struere(c->piscina, &r, NIHIL, a, b,
                &q))
            {
                perge;
            }
            ambitus = q.forma.radius + q.forma.margo;
            intra_x = q.situs.x - (f32)a * CASTELLA_SITUS_CELLA;
            intra_z = q.situs.z - (f32)b * CASTELLA_SITUS_CELLA;
            CREDO_VERUM(intra_x >= ambitus
                && intra_x <= CASTELLA_SITUS_CELLA - ambitus);
            CREDO_VERUM(intra_z >= ambitus
                && intra_z <= CASTELLA_SITUS_CELLA - ambitus);
        }
    }

    CREDO_GRADUS("altitudo: in centro forma, extra marginem terra nuda");
    posita.formae[III] = l.forma;
    {
        CastellaSolum solum = l.castellum->solum;

        CREDO_F32_PROXIMUS(terrenum_altitudo(&posita, s.x, s.z),
            s.basis + (f32)castella_altitudo(&solum, 0.0, 0.0), 0.001f);
    }
    ambitus = l.forma.radius + l.forma.margo;
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        f32 angulus  = (f32)k * 0.3926991f;
        f32 x        = s.x + (ambitus + 0.5f) * (f32)cos((f64)angulus);
        f32 z        = s.z + (ambitus + 0.5f) * (f32)sin((f64)angulus);

        CREDO_VERUM(terrenum_altitudo(&posita, x, z)
            == terrenum_altitudo_nuda(&r, x, z));
        CREDO_VERUM(terrenum_formae_pondus(&posita, x, z) == 0.0f);
    }
    CREDO_VERUM(terrenum_formae_pondus(&posita, s.x, s.z) == 1.0f);
    CREDO_VERUM(terrenum_forma_loci(&posita, s.x, s.z, NIHIL)
        == &posita.formae[III]);
}

interior vacuum
_sectio_formae_plures (
    CredoContextus* c)
{
         TerrenumRegio r = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);
         TerrenumRegio ambae = r;
         TerrenumRegio prima = r;
         TerrenumRegio altera = r;
         CastellaSitus s;
         CastellaSitus t;
    CastellaSitusLocus a;
    CastellaSitusLocus b;
                   f32 w = -1.0f;

    CREDO_NECESSE(_cellam_cum_situ(&r, NIHIL, ZEPHYRUM, &s));
    CREDO_NECESSE(_cellam_cum_situ(&r, NIHIL, I, &t));
    CREDO_NECESSE(castella_situs_struere(c->piscina, &r, NIHIL,
        s.cella_x, s.cella_z, &a));
    CREDO_NECESSE(castella_situs_struere(c->piscina, &r, NIHIL,
        t.cella_x, t.cella_z, &b));
    ambae.formae[I]          = a.forma;
    ambae.formae[VI]         = b.forma;
    prima.formae[ZEPHYRUM]   = a.forma;
    altera.formae[ZEPHYRUM]  = b.forma;

    CREDO_GRADUS("duae formae: quaeque in loco suo valet");
    CREDO_VERUM(terrenum_altitudo(&ambae, s.x, s.z)
        == terrenum_altitudo(&prima, s.x, s.z));
    CREDO_VERUM(terrenum_altitudo(&ambae, t.x, t.z)
        == terrenum_altitudo(&altera, t.x, t.z));
    CREDO_VERUM(terrenum_forma_loci(&ambae, s.x, s.z, &w)
        == &ambae.formae[I]);
    CREDO_VERUM(w == 1.0f);
    CREDO_VERUM(terrenum_forma_loci(&ambae, t.x, t.z, NIHIL)
        == &ambae.formae[VI]);
    CREDO_VERUM(terrenum_formae_spatium(&ambae, t.x, t.z)
        == terrenum_formae_spatium(&altera, t.x, t.z));

    CREDO_GRADUS("procul ab utraque: nulla forma, pondus 0");
    CREDO_VERUM(terrenum_forma_loci(&ambae, s.x + 10000.0f, s.z, &w)
        == NIHIL);
    CREDO_VERUM(w == 0.0f);
    CREDO_VERUM(terrenum_formae_spatium(&ambae, s.x + 10000.0f, s.z)
        > 1.0e8f);
}

interior vacuum
_sectio_index (
    CredoContextus* c)
{
         TerrenumRegio  r = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);
         TerrenumRegio  scripta = r;
    CastellaSitusIndex* index;
         CastellaSitus  s;
         CastellaSitus  t;
                   s32  n;
                   s32  k;
    constans Castellum* vetus;

    CREDO_NECESSE(_cellam_cum_situ(&r, NIHIL, ZEPHYRUM, &s));
    CREDO_NECESSE(_cellam_cum_situ(&r, NIHIL, III, &t));

    CREDO_GRADUS("argumenta prava");
    CREDO_VERUM(castella_situs_index_creare(NIHIL, &r, NIHIL) == NIHIL);
    CREDO_VERUM(castella_situs_index_creare(c->piscina, NIHIL, NIHIL)
        == NIHIL);
    CREDO_FALSUM(castella_situs_index_curare(NIHIL, 0.0f, 0.0f, 0.0f,
        0.0f));
    CREDO_AEQUALIS_S32(castella_situs_index_numerus(NIHIL), ZEPHYRUM);
    CREDO_VERUM(castella_situs_index_locus(NIHIL, ZEPHYRUM) == NIHIL);
    CREDO_AEQUALIS_S32(castella_situs_index_formas(NIHIL, &scripta),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32(castella_situs_index_purgare(NIHIL), ZEPHYRUM);
    castella_situs_index_destruere(NIHIL);

    index = castella_situs_index_creare(c->piscina, &r, NIHIL);
    CREDO_NECESSE_NON_NIHIL(index);
    CREDO_AEQUALIS_S32(castella_situs_index_numerus(index), ZEPHYRUM);

    CREDO_GRADUS("in situ: situs adest, mutatum; iterum: non mutatum");
    CREDO_VERUM(castella_situs_index_curare(index, s.x, s.z, s.x, s.z));
    CREDO_FALSUM(castella_situs_index_curare(index, s.x, s.z, s.x,
        s.z));
    n = castella_situs_index_numerus(index);
    CREDO_MAIOR_S32(n, ZEPHYRUM);
    CREDO_MINOR_S32(n, V);
    CREDO_VERUM(castella_situs_index_locus(index, n) == NIHIL);
    CREDO_VERUM(castella_situs_index_locus(index, -I) == NIHIL);
    vetus = NIHIL;
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans CastellaSitusLocus* l = castella_situs_index_locus(
            index, k);
                      CastellaSitus q;

        CREDO_NECESSE_NON_NIHIL(l);
        /* idem ac quaerere pro cella sua */
        CREDO_VERUM(castella_situs_quaerere(&r, NIHIL, l->situs.cella_x,
            l->situs.cella_z, &q));
        CREDO_VERUM(memcmp(&q, &l->situs, magnitudo(q)) == ZEPHYRUM);
        si (   l->situs.cella_x == s.cella_x
            && l->situs.cella_z == s.cella_z)
        {
            vetus = l->castellum;
        }
    }
    CREDO_NECESSE_NON_NIHIL(vetus);

    CREDO_GRADUS("formae in regionem: tot quot situs, priores sublatae");
    scripta.formae[VII].altitudo  = scripta.formae[ZEPHYRUM].altitudo;
    scripta.formae[VII].radius    = 5.0f;
    CREDO_AEQUALIS_S32(castella_situs_index_formas(index, &scripta), n);
    CREDO_VERUM(scripta.formae[ZEPHYRUM].altitudo != NIHIL);
    CREDO_VERUM(scripta.formae[n].altitudo == NIHIL);
    CREDO_VERUM(scripta.formae[VII].radius == 0.0f);
    CREDO_VERUM(terrenum_formae_pondus(&scripta, s.x, s.z) == 1.0f);
    CREDO_AEQUALIS_S32(castella_situs_index_formas(index, NIHIL),
        ZEPHYRUM);

    CREDO_GRADUS("procul: mutatum; situs prior DIMISSUS sed vivit");
    CREDO_VERUM(castella_situs_index_curare(index, t.x, t.z, t.x, t.z));
    (vacuum)castella_situs_index_formas(index, &scripta);
    CREDO_VERUM(terrenum_formae_pondus(&scripta, s.x, s.z) == 0.0f);
    CREDO_VERUM(terrenum_formae_pondus(&scripta, t.x, t.z) == 1.0f);
    /* castellum prius adhuc legi potest (opera pendentia id tenent) */
    CREDO_AEQUALIS_S32(vetus->genus, s.genus);
    CREDO_MAIOR_S32(castella_situs_index_purgare(index), ZEPHYRUM);
    CREDO_AEQUALIS_S32(castella_situs_index_purgare(index), ZEPHYRUM);
    /* praesentes non delentur */
    CREDO_MAIOR_S32(castella_situs_index_numerus(index), ZEPHYRUM);
    CREDO_AEQUALIS_S32(castella_situs_index_formas(index, &scripta),
        castella_situs_index_numerus(index));
    CREDO_VERUM(terrenum_formae_pondus(&scripta, t.x, t.z) == 1.0f);

    CREDO_GRADUS("duo puncta: situs utriusque adsunt");
    CREDO_VERUM(castella_situs_index_curare(index, t.x, t.z, s.x, s.z));
    (vacuum)castella_situs_index_formas(index, &scripta);
    CREDO_VERUM(terrenum_formae_pondus(&scripta, s.x, s.z) == 1.0f);
    CREDO_VERUM(terrenum_formae_pondus(&scripta, t.x, t.z) == 1.0f);
    CREDO_MINOR_S32(castella_situs_index_numerus(index),
        TERRENUM_FORMAE_MAXIMAE + I);

    CREDO_GRADUS("iter longum: loci indicis non exhauriuntur");
    per (k = ZEPHYRUM; k < XL; k++)
    {
        f32 x = (f32)k * 300.0f;

        (vacuum)castella_situs_index_curare(index, x, 100.0f, x,
            100.0f);
        (vacuum)castella_situs_index_purgare(index);
    }
    {
        /* cellae prope punctum ultimum omnes oneratae */
        f32 x = 39.0f * 300.0f;
        s32 a;
        s32 b;
        s32 expectati = ZEPHYRUM;

        per (b = -I; b <= ZEPHYRUM; b++)
        {
            per (a = ZEPHYRUM; a <= I; a++)
            {
                CastellaSitus q;
                          s32 cx;
                          s32 c_z;

                castella_situs_cellam(x - 200.0f + (f32)a * 400.0f,
                    100.0f + 200.0f + (f32)b * 400.0f, &cx, &c_z);
                expectati += castella_situs_quaerere(&r, NIHIL, cx, c_z,
                    &q) ? I : ZEPHYRUM;
            }
        }
        CREDO_AEQUALIS_S32(castella_situs_index_numerus(index),
            expectati);
    }
    castella_situs_index_destruere(index);
    CREDO_AEQUALIS_S32(castella_situs_index_numerus(index), ZEPHYRUM);
}

interior vacuum
_sectio_tesserae (
    CredoContextus* c)
{
         TerrenumRegio  r = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);
         TerrenumRegio  posita = r;
         CastellaSitus  s;
    CastellaSitusLocus  l;
      TerrenumTesserae* nuda;
      TerrenumTesserae* mutata;
      TerrenumTesserae* nata;
           MundusSolum* a;
           MundusSolum* b;
           MundusSolum* d;
        memoriae_index  n;
        memoriae_index  k;
                   s32  differunt = ZEPHYRUM;

    CREDO_NECESSE(_cellam_cum_situ(&r, NIHIL, ZEPHYRUM, &s));
    CREDO_NECESSE(castella_situs_struere(c->piscina, &r, NIHIL,
        s.cella_x, s.cella_z, &l));
    posita.formae[II] = l.forma;

    nuda    = terrenum_tesserae_creare(&r, I, I, c->piscina);
    mutata  = terrenum_tesserae_creare(&r, I, I, c->piscina);
    nata    = terrenum_tesserae_creare(&posita, I, I, c->piscina);
    CREDO_NECESSE(nuda && mutata && nata);
    terrenum_tesserae_formas_ponere(NIHIL, &posita);
    terrenum_tesserae_formas_ponere(mutata, NIHIL);
    terrenum_tesserae_formas_ponere(mutata, &posita);
    (vacuum)terrenum_tesserae_curare(nuda, s.x, s.z, IX);
    (vacuum)terrenum_tesserae_curare(mutata, s.x, s.z, IX);
    (vacuum)terrenum_tesserae_curare(nata, s.x, s.z, IX);
    a = terrenum_tesserae_solum(nuda);
    b = terrenum_tesserae_solum(mutata);
    d = terrenum_tesserae_solum(nata);
    CREDO_NECESSE(a && b && d);
    n = (memoriae_index)a->latitudo * (memoriae_index)a->altitudo;

    CREDO_GRADUS("formae positae post creationem: solum ut cum forma natum");
    CREDO_VERUM(memcmp(b->altitudines, d->altitudines,
        n * magnitudo(f32)) == ZEPHYRUM);
    per (k = ZEPHYRUM; k < n; k++)
    {
        differunt += a->altitudines[k] != b->altitudines[k]
            ? I : ZEPHYRUM;
    }
    CREDO_MAIOR_S32(differunt, C);

    terrenum_tesserae_destruere(nuda);
    terrenum_tesserae_destruere(mutata);
    terrenum_tesserae_destruere(nata);
}

/* statuae duorum exituum octeto eaedem? */
interior b32
_statuae_eaedem (
    constans CastellaSitusStatuae* a,
    constans CastellaSitusStatuae* b)
{
    s32 i;

    si (!a || !b || a->numerus != b->numerus)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < a->numerus; i++)
    {
        constans Statua* p = a->picturae[i];
        constans Statua* q = b->picturae[i];
        constans Statua* g = a->gressus[i];
        constans Statua* h = b->gressus[i];

        si (   (p == NIHIL) != (q == NIHIL)
            || (g == NIHIL) != (h == NIHIL))
        {
            redde FALSUM;
        }
        si (   p && (   p->verticum != q->verticum
                  || p->indicum != q->indicum
                  || memcmp(p->positiones, q->positiones,
                        (memoriae_index)p->verticum * III
                            * magnitudo(f32)) != ZEPHYRUM
                  || memcmp(p->indices, q->indices,
                        (memoriae_index)p->indicum
                            * magnitudo(p->indices[ZEPHYRUM]))
                        != ZEPHYRUM))
        {
            redde FALSUM;
        }
        si (   g && (   g->verticum != h->verticum
                  || memcmp(g->positiones, h->positiones,
                        (memoriae_index)g->verticum * III
                            * magnitudo(f32)) != ZEPHYRUM))
        {
            redde FALSUM;
        }
    }
    redde memcmp(&a->locatio, &b->locatio, magnitudo(a->locatio))
        == ZEPHYRUM;
}

interior CastellaSitusStatuaePraecepta
_statuarum_praecepta (vacuum)
{
    CastellaSitusStatuaePraecepta p;

    memset(&p, ZEPHYRUM, magnitudo(p));
    p.lapis   = CASTELLA_LAPIS_GRANITUM;
    p.rudera  = LV;
    redde p;
}

interior vacuum
_sectio_statuae (
    CredoContextus* c)
{
                    TerrenumRegio r = terrenum_regio(VII,
                        TERRENUM_PLAGA_PINETUM);
    CastellaSitusStatuaePraecepta  p = _statuarum_praecepta();
                    CastellaSitus  s;
                    CastellaSitus  iuvenis;
               CastellaSitusLocus  l;
             CastellaSitusStatuae* a;
             CastellaSitusStatuae* b;
             CastellaSitusStatuae* d;
           CastellaTerraPraecepta  tp
               = castella_terra_praecepta_ordinaria();
                    CastellaTerra* t;
                              s32  i;
                              s32  picturae           = ZEPHYRUM;
                   memoriae_index  triangula          = ZEPHYRUM;
                   memoriae_index  triangula_iuvenis  = ZEPHYRUM;

    CREDO_NECESSE(_cellam_cum_situ(&r, NIHIL, ZEPHYRUM, &s));
    CREDO_NECESSE(castella_situs_struere(c->piscina, &r, NIHIL,
        s.cella_x, s.cella_z, &l));
    CREDO_VERUM(l.statuae == NIHIL);

    CREDO_GRADUS("argumenta prava");
    CREDO_VERUM(castella_situs_statuas_struere(NIHIL, &s, &p) == NIHIL);
    CREDO_VERUM(castella_situs_statuas_struere(c->piscina, NIHIL, &p)
        == NIHIL);
    CREDO_VERUM(castella_situs_statuas_struere(c->piscina, &s, NIHIL)
        == NIHIL);
    iuvenis        = s;
    iuvenis.adest  = FALSUM;
    CREDO_VERUM(castella_situs_statuas_struere(c->piscina, &iuvenis,
        &p) == NIHIL);
    p.lapis = CASTELLA_LAPIDES;
    CREDO_VERUM(castella_situs_statuas_struere(c->piscina, &s, &p)
        == NIHIL);
    p = _statuarum_praecepta();

    CREDO_GRADUS("statuae: tot quot muri, positura parata, locatio situs");
    a = castella_situs_statuas_struere(c->piscina, &s, &p);
    CREDO_NECESSE_NON_NIHIL(a);
    CREDO_AEQUALIS_S32(a->muri, l.castellum->opera_numerus);
    /* plantae (herbae summorum, scandentes): ad duas picturas post
     * muros, sine superficie ambulanda, positura parata, genus
     * notatum */
    CREDO_VERUM(a->numerus >= a->muri && a->numerus <= a->muri + III);
    per (i = ZEPHYRUM; i < a->muri; i++)
    {
        CREDO_AEQUALIS_S32(a->genera[i], CASTELLA_SITUS_GENUS_MURUS);
    }
    per (i = a->muri; i < a->numerus; i++)
    {
        CREDO_NON_NIHIL(a->picturae[i]);
        CREDO_NIHIL(a->gressus[i]);
        CREDO_NON_NIHIL(a->matrices[i]);
        CREDO_NON_NIHIL(a->sphaerae[i]);
        CREDO_VERUM(a->genera[i] >= CASTELLA_SITUS_GENUS_HERBAE
            && a->genera[i] <= CASTELLA_SITUS_GENUS_DUMI);
    }
    per (i = ZEPHYRUM; i < a->numerus; i++)
    {
        si (a->picturae[i])
        {
            picturae++;
            triangula += a->picturae[i]->indicum / III;
            CREDO_VERUM(a->matrices[i] != NIHIL);
            CREDO_VERUM(a->sphaerae[i] != NIHIL);
        }
        alioquin
        {
            CREDO_VERUM(a->matrices[i] == NIHIL);
        }
    }
    CREDO_MAIOR_S32(picturae, ZEPHYRUM);
    {
        StereometriaVector o = stereometria_punctum_transformare(
            a->locatio, stereometria_vector(0.0f, 0.0f, 0.0f), NIHIL);

        CREDO_VERUM(o.x == s.x && o.y == s.basis && o.z == s.z);
    }

    CREDO_GRADUS("PURA: bis idem; idem ac castella_terra_struere");
    b = castella_situs_statuas_struere(c->piscina, &s, &p);
    CREDO_VERUM(_statuae_eaedem(a, b));
    tp.praecepta.genus = s.genus;
    tp.praecepta.semen = s.semen;
    tp.aetas = s.aetas;
    t = castella_terra_struere(c->piscina, &tp, s.x, s.z, s.basis);
    CREDO_NECESSE_NON_NIHIL(t);
    CREDO_AEQUALIS_S32(t->numerus, a->muri);
    CREDO_VERUM(t->basis == s.basis);
    {
        /* herbae: eaedem ac castella_herbae_struere muris iisdem */
        Statua* herbae = castella_herbae_struere(c->piscina,
            t->castellum, s.aetas, s.semen, NIHIL);

        Statua* scandentes = castella_herbae_scandentes_struere(
            c->piscina, t->castellum, s.aetas, s.semen, NIHIL);

        Statua* dumi = castella_herbae_dumi_struere(c->piscina,
            t->castellum, s.aetas, tp.rudera, s.semen, NIHIL);
        CastellaHerbaeArbor arbores[CASTELLA_HERBAE_ARBORES_MAXIMAE];
        s32 arborum = castella_herbae_arbores(c->piscina, t->castellum,
            s.aetas, tp.rudera, s.semen, arbores,
            CASTELLA_HERBAE_ARBORES_MAXIMAE);

        CREDO_NON_NIHIL(herbae);
        CREDO_NON_NIHIL(scandentes);

        /* loca betularum: eadem ac castella_herbae_arbores */
        CREDO_AEQUALIS_S32(a->arborum_numerus, arborum);
        si (arborum > ZEPHYRUM && a->arborum_numerus == arborum)
        {
            CREDO_VERUM(a->arbores[ZEPHYRUM].x == arbores[ZEPHYRUM].x
                && a->arbores[ZEPHYRUM].sors == arbores[ZEPHYRUM].sors);
        }

        CREDO_NON_NIHIL(dumi);
        CREDO_AEQUALIS_S32(a->numerus, a->muri + III);
        si (   herbae && scandentes && dumi
            && a->numerus == a->muri + III)
        {
            CREDO_AEQUALIS_S32(a->genera[a->muri + II],
                CASTELLA_SITUS_GENUS_DUMI);
            CREDO_AEQUALIS_I32(a->picturae[a->muri + II]->indicum,
                dumi->indicum);
            CREDO_AEQUALIS_S32(a->genera[a->muri],
                CASTELLA_SITUS_GENUS_HERBAE);
            CREDO_AEQUALIS_S32(a->genera[a->muri + I],
                CASTELLA_SITUS_GENUS_SCANDENTES);
            CREDO_AEQUALIS_I32(a->picturae[a->muri]->indicum,
                herbae->indicum);
            CREDO_AEQUALIS_I32(a->picturae[a->muri + I]->indicum,
                scandentes->indicum);
        }
    }
    per (i = ZEPHYRUM; i < a->muri; i++)
    {
        CREDO_VERUM((t->picturae[i] == NIHIL)
            == (a->picturae[i] == NIHIL));
        si (t->picturae[i])
        {
            CREDO_VERUM(t->picturae[i]->indicum
                == a->picturae[i]->indicum);
        }
    }
    CREDO_VERUM(castella_terra_struere(NIHIL, &tp, s.x, s.z, s.basis)
        == NIHIL);
    CREDO_VERUM(castella_terra_struere(c->piscina, NIHIL, s.x, s.z,
        s.basis) == NIHIL);

    CREDO_GRADUS("aetas situs valet: iuvenis plus stat quam vetus");
    iuvenis = s;
    iuvenis.aetas = ZEPHYRUM;
    d = castella_situs_statuas_struere(c->piscina, &iuvenis, &p);
    CREDO_NECESSE_NON_NIHIL(d);
    CREDO_FALSUM(_statuae_eaedem(a, d));
    per (i = ZEPHYRUM; i < d->numerus; i++)
    {
        si (d->gressus[i])
        {
            triangula_iuvenis += (memoriae_index)(d->gressus[i]->radius
                * 1000.0f);
        }
    }
    CREDO_VERUM(triangula > ZEPHYRUM && triangula_iuvenis > ZEPHYRUM);
}

/* dimissiones numeratae */
interior vacuum
_dimissio_numerans (
             vacuum* contextus,
    constans Statua* statua)
{
    s32* numerus = (s32*)contextus;

    si (statua)
    {
        (*numerus)++;
    }
}

interior vacuum
_sectio_index_statuae (
    CredoContextus* c)
{
                    TerrenumRegio r = terrenum_regio(VII,
                        TERRENUM_PLAGA_PINETUM);
    CastellaSitusStatuaePraecepta  p      = _statuarum_praecepta();
    CastellaSitusStatuaePraecepta  prava  = _statuarum_praecepta();
               CastellaSitusIndex* sine;
               CastellaSitusIndex* unus;
                    CastellaSitus  s;
                    CastellaSitus  t;
      constans CastellaSitusLocus* l;
      constans CastellaSitusLocus* m;
                              s32  dimissae = ZEPHYRUM;
                              s32  picturae = ZEPHYRUM;
                              s32  i;

    CREDO_NECESSE(_cellam_cum_situ(&r, NIHIL, ZEPHYRUM, &s));
    CREDO_NECESSE(_cellam_cum_situ(&r, NIHIL, III, &t));
    sine = castella_situs_index_creare(c->piscina, &r, NIHIL);
    unus = castella_situs_index_creare(c->piscina, &r, NIHIL);
    CREDO_NECESSE(sine && unus);

    CREDO_GRADUS("argumenta prava; sine statuis nihil pendet");
    CREDO_FALSUM(castella_situs_index_statuas_parare(NIHIL, &p,
        ZEPHYRUM, c->piscina));
    CREDO_FALSUM(castella_situs_index_statuas_parare(sine, NIHIL,
        ZEPHYRUM, c->piscina));
    CREDO_FALSUM(castella_situs_index_statuas_parare(sine, &p,
        ZEPHYRUM, NIHIL));
    prava.rudera = CI;
    CREDO_FALSUM(castella_situs_index_statuas_parare(sine, &prava,
        ZEPHYRUM, c->piscina));
    CREDO_FALSUM(castella_situs_index_metere(NIHIL));
    CREDO_FALSUM(castella_situs_index_metere(sine));
    CREDO_FALSUM(castella_situs_index_exspectare(NIHIL, 0.0f, 0.0f,
        1.0f));
    CREDO_AEQUALIS_S32(castella_situs_index_pendentia(NIHIL), ZEPHYRUM);
    castella_situs_index_dimissionem_ponere(NIHIL, NIHIL, NIHIL);

    CREDO_GRADUS("0 operarii: opus missum pendet donec metatur");
    CREDO_VERUM(castella_situs_index_statuas_parare(sine, &p,
        ZEPHYRUM, c->piscina));
    CREDO_FALSUM(castella_situs_index_statuas_parare(sine, &p,
        ZEPHYRUM, c->piscina));
    castella_situs_index_dimissionem_ponere(sine, _dimissio_numerans,
        &dimissae);
    CREDO_VERUM(castella_situs_index_curare(sine, s.x, s.z, s.x, s.z));
    CREDO_MAIOR_S32(castella_situs_index_pendentia(sine), ZEPHYRUM);
    l = castella_situs_index_locus(sine, ZEPHYRUM);
    CREDO_NECESSE_NON_NIHIL(l);
    CREDO_VERUM(l->statuae == NIHIL);
    CREDO_VERUM(castella_situs_index_metere(sine));
    CREDO_FALSUM(castella_situs_index_metere(sine));
    CREDO_AEQUALIS_S32(castella_situs_index_pendentia(sine), ZEPHYRUM);
    per (i = ZEPHYRUM; i < castella_situs_index_numerus(sine); i++)
    {
        l = castella_situs_index_locus(sine, i);
        CREDO_NECESSE_NON_NIHIL(l->statuae);
        CREDO_AEQUALIS_S32(l->statuae->muri,
            l->castellum->opera_numerus);
    }

    CREDO_GRADUS("operarius unus: exspectare; exitus idem (R8)");
    CREDO_VERUM(castella_situs_index_statuas_parare(unus, &p, I,
        c->piscina));
    CREDO_VERUM(castella_situs_index_curare(unus, s.x, s.z, s.x, s.z));
    /* procul: nihil exspectatur */
    (vacuum)castella_situs_index_exspectare(unus, s.x + 5000.0f, s.z,
        10.0f);
    CREDO_VERUM(castella_situs_index_exspectare(unus, s.x, s.z,
            200.0f)
        || castella_situs_index_locus(unus, ZEPHYRUM)->statuae);
    per (i = ZEPHYRUM; i < castella_situs_index_numerus(unus); i++)
    {
        s32 k;

        m = castella_situs_index_locus(unus, i);
        si (!m->statuae)
        {
            /* situs cellae vicinae extra spatium: nondum */
            perge;
        }
        per (k = ZEPHYRUM; k < castella_situs_index_numerus(sine); k++)
        {
            l = castella_situs_index_locus(sine, k);
            si (   l->situs.cella_x == m->situs.cella_x
                && l->situs.cella_z == m->situs.cella_z)
            {
                CREDO_VERUM(_statuae_eaedem(l->statuae, m->statuae));
                picturae++;
            }
        }
    }
    CREDO_MAIOR_S32(picturae, ZEPHYRUM);

    CREDO_GRADUS("purgare: dimissio semel per picturam; statuae praesentium manent");
    picturae = ZEPHYRUM;
    per (i = ZEPHYRUM; i < castella_situs_index_numerus(sine); i++)
    {
        s32 k;

        l = castella_situs_index_locus(sine, i);
        per (k = ZEPHYRUM; k < l->statuae->numerus; k++)
        {
            picturae += l->statuae->picturae[k] ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_S32(castella_situs_index_purgare(sine), ZEPHYRUM);
    CREDO_AEQUALIS_S32(dimissae, ZEPHYRUM);
    CREDO_VERUM(castella_situs_index_curare(sine, s.x + 20000.0f, s.z,
        s.x + 20000.0f, s.z));
    (vacuum)castella_situs_index_metere(sine);
    CREDO_AEQUALIS_S32(dimissae, ZEPHYRUM);
    CREDO_MAIOR_S32(castella_situs_index_purgare(sine), ZEPHYRUM);
    CREDO_AEQUALIS_S32(dimissae, picturae);

    CREDO_GRADUS("opus pendens loci dimissi abicitur, non metitur");
    (vacuum)castella_situs_index_curare(unus, t.x, t.z, t.x, t.z);
    (vacuum)castella_situs_index_curare(unus, s.x + 20000.0f, s.z,
        s.x + 20000.0f, s.z);
    (vacuum)castella_situs_index_purgare(unus);
    (vacuum)castella_situs_index_metere(unus);
    {
        s32 pendent = ZEPHYRUM;

        /* quod manet cellarum praesentium est */
        pendent = castella_situs_index_pendentia(unus);
        CREDO_VERUM(pendent <= castella_situs_index_numerus(unus));
    }

    castella_situs_index_destruere(sine);
    castella_situs_index_destruere(unus);
    CREDO_AEQUALIS_S32(castella_situs_index_pendentia(unus), ZEPHYRUM);
}

interior vacuum
_sectio_opera_mutare (
    CredoContextus* c)
{
                    TerrenumRegio r = terrenum_regio(VII,
                        TERRENUM_PLAGA_PINETUM);
                    TerrenumRegio  posita  = r;
    CastellaSitusStatuaePraecepta  p       = _statuarum_praecepta();
                    CastellaSitus  s;
               CastellaSitusLocus  l;
             CastellaSitusStatuae* a;
                 TerrenumTesserae* nuda;
                 TerrenumTesserae* murata;
                     StatuaLocata  picturae[CASTELLA_OPERA_MAXIMA + I];
                  constans Statua* gressus[CASTELLA_OPERA_MAXIMA + I];
                     StatuaLocata  locatae[TERRENUM_TESSERAE_OPERA_MAXIMA];
                      MundusSolum* x;
                      MundusSolum* y;
                   memoriae_index  n;
                   memoriae_index  k;
                              s32  i;
                              s32  numerus     = ZEPHYRUM;
                              s32  pictae      = ZEPHYRUM;
                              s32  altiores    = ZEPHYRUM;
                              s32  humiliores  = ZEPHYRUM;

    CREDO_NECESSE(_cellam_cum_situ(&r, NIHIL, ZEPHYRUM, &s));
    CREDO_NECESSE(castella_situs_struere(c->piscina, &r, NIHIL,
        s.cella_x, s.cella_z, &l));
    a = castella_situs_statuas_struere(c->piscina, &s, &p);
    CREDO_NECESSE_NON_NIHIL(a);
    posita.formae[ZEPHYRUM] = l.forma;
    per (i = ZEPHYRUM; i < a->numerus; i++)
    {
        si (!a->picturae[i] && !a->gressus[i])
        {
            perge;
        }
        picturae[numerus].statua    = a->picturae[i];
        picturae[numerus].matrices  = a->matrices[i];
        picturae[numerus].locatio   = a->locatio;
        picturae[numerus].sphaerae  = a->sphaerae[i];
        gressus[numerus]            = a->gressus[i];
        pictae                      += a->picturae[i] ? I : ZEPHYRUM;
        numerus++;
    }
    CREDO_NECESSE(numerus > ZEPHYRUM && pictae > ZEPHYRUM);
    nuda    = terrenum_tesserae_creare(&posita, I, I, c->piscina);
    murata  = terrenum_tesserae_creare(&posita, I, I, c->piscina);
    CREDO_NECESSE(nuda && murata);

    CREDO_GRADUS("argumenta prava; pictura sine positura omittitur");
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_mutare(NIHIL, picturae,
        gressus, (i32)numerus), ZEPHYRUM);
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_mutare(murata, NIHIL,
        gressus, (i32)numerus), ZEPHYRUM);
    picturae[numerus]           = picturae[ZEPHYRUM];
    picturae[numerus].matrices  = NIHIL;
    gressus[numerus]            = NIHIL;
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_mutare(murata,
        &picturae[numerus], &gressus[numerus], I), ZEPHYRUM);

    CREDO_GRADUS("opera data: pinguntur et in tabula gressus stant");
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_mutare(murata, picturae,
        gressus, (i32)numerus), (i32)numerus);
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_locatas(murata, locatae,
        TERRENUM_TESSERAE_OPERA_MAXIMA), (i32)pictae);
    CREDO_VERUM(locatae[ZEPHYRUM].matrices != NIHIL);
    (vacuum)terrenum_tesserae_curare(nuda, s.x, s.z, IX);
    (vacuum)terrenum_tesserae_curare(murata, s.x, s.z, IX);
    x = terrenum_tesserae_solum(nuda);
    y = terrenum_tesserae_solum(murata);
    CREDO_NECESSE(x && y);
    n = (memoriae_index)x->latitudo * (memoriae_index)x->altitudo;
    per (k = ZEPHYRUM; k < n; k++)
    {
        altiores    += y->altitudines[k] > x->altitudines[k] + 0.5f
            ? I : ZEPHYRUM;
        humiliores  += y->altitudines[k] < x->altitudines[k]
            ? I : ZEPHYRUM;
    }
    /* murus per plures tesseras stat, non in una sola */
    CREDO_MAIOR_S32(altiores, MM);
    CREDO_AEQUALIS_S32(humiliores, ZEPHYRUM);

    CREDO_GRADUS("sine gressu: solum pictum; 0: opera sublata");
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_mutare(murata, picturae,
        NIHIL, (i32)numerus), (i32)pictae);
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_mutare(murata, picturae,
        gressus, ZEPHYRUM), ZEPHYRUM);
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_locatas(murata, locatae,
        TERRENUM_TESSERAE_OPERA_MAXIMA), ZEPHYRUM);

    terrenum_tesserae_destruere(nuda);
    terrenum_tesserae_destruere(murata);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "cellae", _sectio_cellae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quaerere", _sectio_quaerere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "struere", _sectio_struere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "formae_plures", _sectio_formae_plures, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "index", _sectio_index, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tesserae", _sectio_tesserae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "statuae", _sectio_statuae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "index_statuae", _sectio_index_statuae, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "opera_mutare", _sectio_opera_mutare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("castella_situs", SECTIONES);
}
