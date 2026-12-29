/* probatio_gigantes.c - truces (gigas.h, GIGAS_TRUX) et plures simul
 * (gigantes.h): quae in solo signantur feriunt et vitantur, murus
 * currentem stupefacit, vices servantur, unus ut gigas solus agit */
#include "latina.h"
#include "constitutio.h"
#include "credo.h"
#include "gigantes.h"
#include "gigas.h"
#include "gigas_mores.h"
#include "piscina.h"
#include "pugna.h"
#include "pugna_mores.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

nomen structura {
      Gigantes gg;
         Pugna p;
    PugnaMores m;
    GigasMores gm;
} Certamen;

interior vacuum
_incipere (
    Certamen* c,
         i32  numerus,
         i32  athletarum,
         i64  semen)
{
    c->m   = pugna_mores_ordinarii();
    c->gm  = trux_mores_ordinarii();
    gigantes_incipere(&c->gg, &c->p, &c->m, &c->gm, numerus, athletarum,
        semen);
}

/* trux in medio ad +z spectans, actu posito; athleta ad (x, z) ab eo */
interior Gigas*
_parare (
      Certamen* c,
    GigasActus  actus,
           f32  x,
           f32  z)
{
            Gigas* g;
    PugnaCreatura* b;

    _incipere(c, I, I, VII);
    g                          = &c->gg.singuli[ZEPHYRUM];
    b                          = &c->p.creaturae[g->index];
    b->x                       = 0.0f;
    b->z                       = -4.0f;
    b->ante_x                  = 0.0f;
    b->ante_z                  = 1.0f;
    c->p.athletae[ZEPHYRUM].x  = x;
    c->p.athletae[ZEPHYRUM].z  = -4.0f + z;
    g->actus                   = actus;
    g->prior                   = actus;
    g->tempus                  = 0.4f;     /* locus iam fixus est */
    g->admonitio               = 0.5f;
    g->meta_x                  = 0.0f;
    g->meta_z                  = -4.0f + z;
    redde g;
}

interior vacuum
_gradus (
    Certamen* c,
         i32  numerus)
{
    PugnaVoluntas v[PUGNA_ATHLETAE];
              i32 k;

    memset(v, ZEPHYRUM, magnitudo(v));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        gigantes_gradi(&c->gg, &c->p, &c->m, &c->gm, v, PUGNA_DT);
    }
}

interior vacuum
_sectio_signata (
    CredoContextus* contextus)
{
    Certamen  c;
       Gigas* g;
         s32  plena;

    (vacuum)contextus;
    CREDO_GRADUS("clava: in linea ferit, e latere non");
    g      = _parare(&c, GIGAS_FERIT, 0.0f, 4.0f);
    plena  = c.p.athletae[ZEPHYRUM].vita;
    _gradus(&c, XXX);
    CREDO_AEQUALIS_S32 (c.p.athletae[ZEPHYRUM].vita, plena
        - c.gm.damnum);
    CREDO_VERUM (gigas_apertus(g) && g->actus == GIGAS_HAERET);
    g = _parare(&c, GIGAS_FERIT, c.gm.clavae_latitudo + 0.4f, 4.0f);
    _gradus(&c, XX);
    CREDO_AEQUALIS_S32 (c.p.athletae[ZEPHYRUM].vita, plena);

    CREDO_GRADUS("saltus: in volatu laedi nequit, in circulo ferit");
    g = _parare(&c, GIGAS_SALIT, 0.0f, 6.0f);
    _gradus(&c, XX);
    CREDO_VERUM (g->altum > 0.0f);
    CREDO_FALSUM (gigas_quatere(g, &c.p, V, 1.0f));
    _gradus(&c, XXX);
    CREDO_VERUM (g->altum <= 0.0f);
    CREDO_AEQUALIS_S32 (c.p.athletae[ZEPHYRUM].vita, plena
        - c.gm.damnum);
    CREDO_F32_PROXIMUS (c.p.creaturae[g->index].z, 2.0f, 0.6f);
    g = _parare(&c, GIGAS_SALIT, c.gm.saltus_radius + 0.8f, 6.0f);
    _gradus(&c, L);
    CREDO_AEQUALIS_S32 (c.p.athletae[ZEPHYRUM].vita, plena);

    CREDO_GRADUS("rotatus: semel ferit, deinde vertigo est");
    g = _parare(&c, GIGAS_ROTAT, 0.0f, 2.9f);
    _gradus(&c, 170);
    CREDO_AEQUALIS_S32 (c.p.athletae[ZEPHYRUM].vita, plena
        - c.gm.damnum);
    CREDO_VERUM (g->actus == GIGAS_HAERET);
    CREDO_F32_PROXIMUS (g->admonitio, c.gm.vertigo, 0.001f);
}

interior vacuum
_sectio_cursus (
    CredoContextus* contextus)
{
    Certamen  c;
       Gigas* g;
         s32  plena;

    (vacuum)contextus;
    CREDO_GRADUS("in murum currit: titubat, et plus damni accipit");
    g             = _parare(&c, GIGAS_CURRIT, 5.0f, 3.0f);
    plena         = c.p.athletae[ZEPHYRUM].vita;
    g->longitudo  = 6.0f;
    g->murus      = VERUM;
    _gradus(&c, L);
    CREDO_VERUM (g->actus == GIGAS_TITUBAT && gigas_apertus(g));
    CREDO_AEQUALIS_S32 (c.p.athletae[ZEPHYRUM].vita, plena);

    CREDO_GRADUS("qui in via stat feritur; sine muro respirat");
    g             = _parare(&c, GIGAS_CURRIT, 0.0f, 4.0f);
    g->longitudo  = 6.0f;
    g->murus      = FALSUM;
    _gradus(&c, 45);
    CREDO_AEQUALIS_S32 (c.p.athletae[ZEPHYRUM].vita, plena
        - c.gm.damnum);
    CREDO_VERUM (g->actus == GIGAS_RESPIRAT);

    CREDO_GRADUS("iratus post clavam salit");
    g               = _parare(&c, GIGAS_FERIT, 5.0f, 3.0f);
    g->gradus       = II;
    g->vita         = g->vita_summa / II;
    g->iterationes  = I;
    _gradus(&c, XXX);
    CREDO_AEQUALIS_S32 ((s32)g->actus, (s32)GIGAS_SALIT);
}

interior vacuum
_sectio_plures (
    CredoContextus* contextus)
{
         Certamen c;
    PugnaVoluntas v[PUGNA_ATHLETAE];
              i32 maxime = ZEPHYRUM;
              i32 n;
              i32 j;
              i32 k;
              f32 minima = 100.0f;

    (vacuum)contextus;
    CREDO_GRADUS("tres dormiunt, vita minor; uno surgente omnes");
    _incipere(&c, III, I, III);
    CREDO_AEQUALIS_I32 (c.gg.numerus, III);
    CREDO_VERUM (gigantes_dormiunt(&c.gg) && gigantes_integri(&c.gg));
    CREDO_VERUM (c.gg.singuli[ZEPHYRUM].vita_summa < c.gm.vita);
    _gradus(&c, 75);
    per (k = ZEPHYRUM; k < III; k++)
    {
        CREDO_VERUM (c.gg.singuli[k].actus == GIGAS_SURGIT);
    }

    CREDO_GRADUS("tribus duo oppugnant; corpora non congruunt");
    per (n = ZEPHYRUM; n < 1500; n++)
    {
        i32 oppugnant = ZEPHYRUM;

        memset(v, ZEPHYRUM, magnitudo(v));
        c.p.athletae[ZEPHYRUM].vita = L;
        gigantes_gradi(&c.gg, &c.p, &c.m, &c.gm, v, PUGNA_DT);
        per (k = ZEPHYRUM; k < III; k++)
        {
            oppugnant += gigas_oppugnat(&c.gg.singuli[k]) ? I
                : ZEPHYRUM;
        }
        maxime = oppugnant > maxime ? oppugnant : maxime;
    }
    CREDO_AEQUALIS_I32 (maxime, II);
    per (n = ZEPHYRUM; n < 240; n++)
    {
        per (k = ZEPHYRUM; k < III; k++)
        {
            c.gg.singuli[k].mora = 9.0f;
        }
        _gradus(&c, I);
    }
    per (j = ZEPHYRUM; j < III; j++)
    {
        per (k = j + I; k < III; k++)
        {
            constans PugnaCreatura* a = &c.p.creaturae[
                c.gg.singuli[j].index];
            constans PugnaCreatura* b = &c.p.creaturae[
                c.gg.singuli[k].index];
                               f32 d = (f32)sqrt((f64)((a->x - b->x)
                                   * (a->x - b->x) + (a->z
                                       - b->z) * (a->z - b->z)));

            minima = d < minima ? d : minima;
        }
    }
    CREDO_VERUM (minima > 0.9f * c.p.creaturae[
        c.gg.singuli[ZEPHYRUM].index].scala);

    CREDO_GRADUS("victi sunt cum omnes moriuntur");
    c.gg.singuli[ZEPHYRUM].vita  = ZEPHYRUM;
    c.gg.singuli[I].vita         = ZEPHYRUM;
    per (k = ZEPHYRUM; k < II; k++)
    {
        c.gg.singuli[k].actus = GIGAS_MORITUR;
    }
    CREDO_FALSUM (gigantes_victi(&c.gg));
    CREDO_AEQUALIS_I32 (gigantes_vivi(&c.gg), I);
    c.gg.singuli[II].actus = GIGAS_MORITUR;
    CREDO_VERUM (gigantes_victi(&c.gg));
    gigantes_tollere(&c.gg, &c.p);
    CREDO_AEQUALIS_I32 (c.gg.numerus, ZEPHYRUM);
    CREDO_FALSUM (gigantes_victi(&c.gg));
}

/* pugnae totae: finem habent, bis eundem */
interior vacuum
_sectio_finis (
    CredoContextus* contextus)
{
         Certamen c;
    PugnaVoluntas v[PUGNA_ATHLETAE];
              i32 signaturae[II];
              i32 numerus;
              i32 k;
              i32 n;

    (vacuum)contextus;
    per (numerus = I; numerus <= III; numerus++)
    {
        CREDO_GRADUS("pugna tota");
        per (n = ZEPHYRUM; n < II; n++)
        {
            _incipere(&c, numerus, II, V);
            per (k = ZEPHYRUM; k < 14000
                && c.p.exitus == PUGNA_PUGNATUR; k++)
            {
                v[ZEPHYRUM]  = gigantes_automaton(&c.gg, &c.p, &c.gm,
                    ZEPHYRUM);
                v[I]         = gigantes_automaton(&c.gg, &c.p, &c.gm,
                    I);
                gigantes_gradi(&c.gg, &c.p, &c.m, &c.gm, v, PUGNA_DT);
            }
            signaturae[n] = gigantes_signatura(&c.gg)
                ^ pugna_signatura(&c.p);
        }
        CREDO_VERUM (c.p.exitus != PUGNA_PUGNATUR);
        CREDO_AEQUALIS_I32 (signaturae[ZEPHYRUM], signaturae[I]);
    }
}

/* gigas lapideus per gigantes ductus idem facit ac solus */
interior vacuum
_sectio_solus (
    CredoContextus* contextus)
{
         Certamen c;
         Certamen s;
            Gigas g;
    PugnaVoluntas v[PUGNA_ATHLETAE];
              i32 k;

    (vacuum)contextus;
    CREDO_GRADUS("unus ut gigas solus");
    c.m   = pugna_mores_ordinarii();
    c.gm  = gigas_mores_ordinarii();
    s     = c;
    gigantes_incipere(&c.gg, &c.p, &c.m, &c.gm, I, I, IX);
    gigas_incipere(&g, &s.p, &s.m, &s.gm, I, IX);
    memset(v, ZEPHYRUM, magnitudo(v));
    per (k = ZEPHYRUM; k < 3000; k++)
    {
        v[ZEPHYRUM] = gigantes_automaton(&c.gg, &c.p, &c.gm, ZEPHYRUM);
        gigantes_gradi(&c.gg, &c.p, &c.m, &c.gm, v, PUGNA_DT);
        v[ZEPHYRUM] = gigas_automaton(&g, &s.p, &s.gm, ZEPHYRUM);
        gigas_gradi(&g, &s.p, &s.m, &s.gm, v, PUGNA_DT);
    }
    CREDO_AEQUALIS_I32 (gigantes_signatura(&c.gg), gigas_signatura(&g));
    CREDO_AEQUALIS_I32 (pugna_signatura(&c.p), pugna_signatura(&s.p));
}

interior vacuum
_sectio_constitutio (
    CredoContextus* c)
{
          Constitutio* tabula = constitutio_creare(c->piscina);
    ConstitutioAuctor  auctor;
     ConstitutioCausa  causa;
           GigasMores  m = trux_mores_ordinarii();

    CREDO_GRADUS("mores trucis in tabula communi");
    causa.textus[ZEPHYRUM] = '\0';
    CREDO_VERUM (trux_mores_instituere(tabula, &m, &causa));
    memset(&auctor, ZEPHYRUM, magnitudo(auctor));
    auctor.auctor = chorda_ex_literis("probatio", c->piscina);
    CREDO_VERUM (constitutio_ponere(tabula, CONSTITUTIO_MANUS, &auctor,
        "trux.altitudo", constitutio_valor_fractus(6.0), &causa));
    (vacuum)constitutio_ligata_scribere(tabula, FALSUM);
    CREDO_VERUM (m.altitudo == 6.0f);
    constitutio_destruere(tabula);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "signata", _sectio_signata, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cursum", _sectio_cursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plures", _sectio_plures, NIHIL, NIHIL, NIHIL, NIHIL },
    { "finem", _sectio_finis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "solum", _sectio_solus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "constitutio", _sectio_constitutio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("gigantes", SECTIONES);
}
