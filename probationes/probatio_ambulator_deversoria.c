/* probatio_ambulator_deversoria.c - viatores in oppidis veris: portam
 * intrant, in loco proprio quiescunt, redeunt; muros non tangunt */

#include "latina.h"
#include "ambulator_deversoria.h"
#include "ambulator_viatores.h"
#include "ambulator_vicani.h"
#include "credo.h"
#include "oppidum_munia_statua.h"
#include "oppidum_rete.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define OPPIDA      X
#define SECUNDAE    1200.0f
#define DT          0.1f
#define ANNUS       12
#define LATUS       512
#define CELLAE      2048       /* per latus, quarta pars unitatis */
#define TURRIS      256
#define VIATORUM    XII
#define VIAE        100.0f     /* longitudo viae insulae */
#define LIBRA       5.0f

nomen structura {
    OppidumLocus* locus;
    OppidumMunia* munia;
             f32  porta_x;
             f32  porta_z;
             f32  foras_x;     /* a porta ab oppido */
             f32  foras_z;
} Villa;

interior f32
_planum (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde LIBRA;
}

interior MundusSolum*
_solum_planum (
    Piscina* piscina)
{
    MundusSolum* s = (MundusSolum*)piscina_allocare_ordinatum(piscina,
        magnitudo(MundusSolum), VIII);
            i32 n = CELLAE * CELLAE;
            i32 k;

    CREDO_NECESSE(s != NIHIL);
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->latitudo  = CELLAE;
    s->altitudo  = CELLAE;
    s->genera    = (i8*)piscina_allocare(piscina, n);
    s->altitudines  = (f32*)piscina_allocare_ordinatum(piscina, n
        * magnitudo(f32), IV);
    CREDO_NECESSE(s->genera != NIHIL && s->altitudines != NIHIL);
    memset(s->genera, (integer)MUNDUS_SOLUM_GRESSIBILE, n);
    per (k = ZEPHYRUM; k < n; k++)
    {
        s->altitudines[k] = LIBRA;
    }
    redde s;
}

/* oppidum ex semine, turris ad (TURRIS, TURRIS); porta: statio PORTA */
interior vacuum
_villam_struere (
    Piscina* piscina,
        i32  semen,
      Villa* villa)
{
    OppidumPraecepta  praecepta = oppidum_praecepta_ordinaria();
         OppidumRete* rete;
             Oppidum* o;
                 f32  mundi[III];
                 s32  k;
                 f32  l;

    memset(villa, ZEPHYRUM, magnitudo(*villa));
    praecepta.semen = semen;
    villa->locus = (OppidumLocus*)piscina_allocare_ordinatum(piscina,
        magnitudo(OppidumLocus), VIII);
    CREDO_NECESSE(villa->locus != NIHIL);
    memset(villa->locus, ZEPHYRUM, magnitudo(*villa->locus));
    villa->locus->clivus.semen  = semen;
    villa->locus->locatio       = oppidum_locatio(TURRIS, TURRIS,
        ZEPHYRUM, (s32)(semen % XVI));
    o = oppidum_struere(piscina, &praecepta, oppidum_clivi_altitudo,
        &villa->locus->clivus);
    CREDO_NECESSE(o != NIHIL);
    villa->locus->oppidum  = o;
    villa->munia           = oppidum_munia_struere(piscina, o,
        oppidum_rete_nudum_struere(piscina, o),
        oppidum_munia_formae());
    CREDO_NECESSE(villa->munia != NIHIL);
    oppidum_munia_occupare(o, villa->munia);
    rete = oppidum_rete_struere(piscina, o);
    CREDO_NECESSE(rete != NIHIL);
    per (k = ZEPHYRUM; k < rete->stationum; k++)
    {
        si (rete->stationes[k].genus == OPPIDUM_STATIO_PORTA)
        {
            constans OppidumRetisPunctum* p = &rete->puncta[
                rete->stationes[k].punctum];

            oppidum_retis_locus(villa->locus, p->x, p->y, p->z, mundi);
            frange;
        }
    }
    CREDO_NECESSE(k < rete->stationum);
    villa->porta_x = mundi[ZEPHYRUM];
    villa->porta_z = mundi[II];
    villa->foras_x = villa->porta_x - (f32)TURRIS;
    villa->foras_z = villa->porta_z - (f32)TURRIS;
    l = (f32)sqrt((f64)(villa->foras_x * villa->foras_x
        + villa->foras_z * villa->foras_z));
    villa->foras_x /= l;
    villa->foras_z /= l;
}

interior s32
_a_muro (
    constans Villa* villa,
               f32  x,
               f32  z)
{
    StereometriaVector p = oppidum_loci_in_oppidum(villa->locus,
        stereometria_vector(x, 0.0f, z));

    redde oppidum_obstaculum(villa->locus->oppidum,
        (s32)floor((f64)(p.x * (f32)OPPIDUM_UNITAS) + 0.5),
        (s32)floor((f64)(p.z * (f32)OPPIDUM_UNITAS) + 0.5));
}

interior vacuum
_sectio_loca (
    CredoContextus* c)
{
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= OPPIDA; semen++)
    {
                Piscina* piscina;
                  Villa  villa;
    AmbulatorDeversoria  d;
                    s32  genera[DEVERSORIORUM_GENERA];
                    s32  minimum  = 100000;
                    f32  proximi  = 1000.0f;
                    f32  passus   = 0.0f;
                    s32  k;
                    s32  j;

        CREDO_GRADUS("oppidum ex semine");
        piscina = piscina_generare_dynamicum("villa", M * M);
        CREDO_NECESSE(piscina != NIHIL);
        _villam_struere(piscina, semen, &villa);
        CREDO_NECESSE(ambulator_deversoria_parare(&d, piscina,
            villa.locus, villa.munia, villa.porta_x, villa.porta_z,
            DEVERSORIA_MAXIMA));
        memset(genera, ZEPHYRUM, magnitudo(genera));
        per (k = ZEPHYRUM; k < d.numerus; k++)
        {
            constans Deversorium* e = &d.loca[k];
                 DeversoriiSitus  prior;
                             f32  t;
                             s32  versus;

            genera[e->genus]++;
            per (versus = -I; versus <= I; versus += II)
            {
                per (t = 0.0f; t <= e->longitudo; t += 0.1f)
                {
                    DeversoriiSitus s;
                                f32 x;
                                f32 z;
                                s32 a;
                                f32 d_x;
                                f32 d_z;
                                f32 l;

                    ambulator_deversorii_locus(e, t + 1.5f, &s);
                    d_x = s.x;
                    d_z = s.z;
                    ambulator_deversorii_locus(e, t - 1.5f, &s);
                    d_x -= s.x;
                    d_z -= s.z;
                    ambulator_deversorii_locus(e, t, &s);
                    l = (f32)sqrt((f64)(d_x * d_x + d_z * d_z))
                        + 0.001f;
                    x        = s.x - d_z * s.latus * (f32)versus / l;
                    z        = s.z + d_x * s.latus * (f32)versus / l;
                    a        = _a_muro(&villa, x, z);
                    minimum  = a < minimum ? a : minimum;
                    si (t > 0.0f)
                    {
                        f32 b = (f32)sqrt((f64)((s.x - prior.x) * (s.x
                            - prior.x) + (s.z - prior.z) * (s.z
                            - prior.z)));

                        passus = b > passus ? b : passus;
                    }
                    prior = s;
                }
            }
            per (j = ZEPHYRUM; j < k; j++)
            {
                constans DeversoriiPunctum* a = &e->puncta[e->punctorum
                    - I];
                constans DeversoriiPunctum* b = &d.loca[j].puncta[
                    d.loca[j].punctorum - I];
                f32 s = (f32)sqrt((f64)((a->x - b->x) * (a->x - b->x)
                    + (a->z - b->z) * (a->z - b->z)));

                proximi = s < proximi ? s : proximi;
            }
        }
        imprimere("  semen %u: loca %d (area %d, taberna %d, puteus %d)"
            ", a muro %d/64, inter se %.2f, via %.0f\n",
            (insignatus integer)semen, d.numerus,
            genera[DEVERSORIUM_AREA], genera[DEVERSORIUM_TABERNA],
            genera[DEVERSORIUM_PUTEUS], minimum, (f64)proximi,
            (f64)(d.numerus ? d.loca[ZEPHYRUM].longitudo : 0.0f));
        CREDO_VERUM(d.numerus >= VI);
        CREDO_VERUM(minimum >= OPPIDUM_UNITAS / IV);
        CREDO_VERUM(proximi > 1.1f);
        CREDO_VERUM(passus < 0.11f);
        /* procul a porta nullum oppidum */
        CREDO_FALSUM(ambulator_deversoria_parare(&d, piscina,
            villa.locus, villa.munia, villa.porta_x + villa.foras_x
                * 200.0f, villa.porta_z + villa.foras_z * 200.0f, VI));
        CREDO_AEQUALIS_S32(d.numerus, ZEPHYRUM);
        piscina_destruere(piscina);
    }
}

/* annus totus: nemo salit, nemo in muro, quiescentes soli */
interior vacuum
_sectio_annus (
    CredoContextus* c)
{
               Villa  villa;
    OrbisViaePunctum  puncta[II];
            OrbisVia  via;
         OrbisBivium  bivia[II];
           OrbisViae  orbis;
       TerrenumRegio  regio;
       AmbulatorViae  viae;
         MundusSolum* solum;
   AmbulatorViatores* v;
                 f32  prior_x[VIATORUM];
                 f32  prior_z[VIATORUM];
                 b32  visi[VIATORUM];
                 b32  intravit[VIATORUM];
                 f32  maximus   = 0.0f;
                 f32  proximi   = 1000.0f;
                 s32  a_muro    = 100000;
                 s32  intus     = ZEPHYRUM;
                 s32  quieti    = ZEPHYRUM;
                 s32  visitant  = ZEPHYRUM;
                 s32  horae_diei[ANNUS];   /* hora VII .. XIX */
                 s32  dies_vacui = ZEPHYRUM;
                 s32  n;
                 s32  k;
                 s32  j;

    _villam_struere(c->piscina, II, &villa);
    memset(&via, ZEPHYRUM, magnitudo(via));
    memset(bivia, ZEPHYRUM, magnitudo(bivia));
    memset(&orbis, ZEPHYRUM, magnitudo(orbis));
    memset(&viae, ZEPHYRUM, magnitudo(viae));
    memset(puncta, ZEPHYRUM, magnitudo(puncta));
    puncta[ZEPHYRUM].x = (s32)((villa.porta_x + villa.foras_x * VIAE)
        * (f32)ORBIS_VIARUM_UNITAS);
    puncta[ZEPHYRUM].z = (s32)((villa.porta_z + villa.foras_z * VIAE)
        * (f32)ORBIS_VIARUM_UNITAS);
    puncta[I].x =
        (s32)(villa.porta_x * (f32)ORBIS_VIARUM_UNITAS);
    puncta[I].z =
        (s32)(villa.porta_z * (f32)ORBIS_VIARUM_UNITAS);
    via.numerus = II;
    via.genus = ORBIS_VIA_STRATA;
    via.finis = I;
    bivia[I].locus = I;
    orbis.puncta = puncta;
    orbis.punctorum = II;
    orbis.viae = &via;
    orbis.viarum = I;
    orbis.bivia = bivia;
    orbis.biviorum = II;
    regio = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);
    regio.fundamentum.altitudo = _planum;
    viae.viae = &orbis;
    viae.finium = II;
    viae.fines[ZEPHYRUM].pondus = C;
    viae.fines[I].pondus = C;
    viae.solum = terrenum_vias_parare(c->piscina, &regio, &orbis,
        ZEPHYRUM, ZEPHYRUM, LATUS);
    CREDO_NECESSE(viae.solum != NIHIL);
    solum = _solum_planum(c->piscina);
    v = (AmbulatorViatores*)piscina_allocare_ordinatum(c->piscina,
        magnitudo(AmbulatorViatores), XVI);
    CREDO_NECESSE(v != NIHIL);
    CREDO_NECESSE(ambulator_viatores_parare(v, c->piscina, &viae, III,
        VIATORUM));
    CREDO_AEQUALIS_S32(v->viatores->viatorum, VIATORUM);
    k = ambulator_viatores_oppido_dare(v, c->piscina, villa.locus,
        villa.munia, NIHIL);
    imprimere("  loca viatoribus data: %d\n", k);
    CREDO_VERUM(k >= VI);
    memset(horae_diei, ZEPHYRUM, magnitudo(horae_diei));
    per (n = ZEPHYRUM; n < ANNUS * XXIV; n++)
    {
        per (k = ZEPHYRUM; n % XXIV >= VII && n % XXIV < XX
            && k < VIATORUM; k++)
        {
            ViatorIter e;

            CREDO_NECESSE(viatores_iter(v->viatores, k, (f32)n,
                SECUNDAE, ANNUS, &e));
            si (   e.status == (i32)VIATOR_MORATUR && e.directio
                == (v->visus[k].porta ? I : -I)
                && e.mora > 4.0f && e.mora_tota - e.mora > 4.0f)
            {
                horae_diei[n / XXIV]++;
                frange;
            }
        }
    }
    memset(visi, ZEPHYRUM, magnitudo(visi));
    memset(intravit, ZEPHYRUM, magnitudo(intravit));
    per (n = ZEPHYRUM; n < (s32)((f32)ANNUS * SECUNDAE / DT); n++)
    {
        f32 t = (f32)((f64)n * (f64)DT * 24.0 / (f64)SECUNDAE);

        /* persona alte supra portam volat: neminem morari potest */
        (vacuum)ambulator_viatores_gradui(v, solum, t, SECUNDAE, ANNUS,
            (f32)TURRIS, 200.0f, (f32)TURRIS, DT);
        per (k = ZEPHYRUM; k < VIATORUM; k++)
        {
            constans AmbulatorViatorVisus* q    = &v->visus[k];
                                      f32  d_x  = q->x - prior_x[k];
                                      f32  d_z  = q->z - prior_z[k];
                                      f32  d;
                                      s32  a;

            si (q->videtur && visi[k])
            {
                d        = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
                si (d > 0.15f && d > maximus)
                {
                    imprimere("  %d hora %.2f: %.3f ad %.1f %.1f"
                        " a porta, directio %d\n", k, (f64)t, (f64)d,
                        (f64)(q->x - villa.porta_x),
                        (f64)(q->z - villa.porta_z), q->directio);
                }
                maximus  = d > maximus ? d : maximus;
            }
            prior_x[k]  = q->x;
            prior_z[k]  = q->z;
            visi[k]     = q->videtur;
            si (!q->videtur)
            {
                perge;
            }
            si (fabs((f64)(q->y - LIBRA)) > 1.5)
            {
                a       = _a_muro(&villa, q->x, q->z);
                a_muro  = a < a_muro ? a : a_muro;
                /* altitudo oppidi, non campi */
                intus++;
                intravit[k] = VERUM;
            }
            si (n % C)
            {
                perge;
            }
            /* ambulantes inter se transire adhuc licet */
            per (j = ZEPHYRUM; j < k; j++)
            {
                constans AmbulatorViatorVisus* p = &v->visus[j];
                                   ViatorIter  e;
                                   ViatorIter  f;

                si (   !p->videtur
                    || !viatores_iter(v->viatores, k, t, SECUNDAE,
                        ANNUS, &e)
                    || !viatores_iter(v->viatores, j, t, SECUNDAE,
                        ANNUS, &f)
                    || e.status != (i32)VIATOR_MORATUR || f.status
                        != (i32)VIATOR_MORATUR
                    || e.mora < 4.0f || f.mora < 4.0f
                    || e.mora_tota - e.mora < 4.0f
                    || f.mora_tota - f.mora < 4.0f)
                {
                    perge;
                }
                d_x      = q->x - p->x;
                d_z      = q->z - p->z;
                d        = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
                proximi  = d < proximi ? d : proximi;
                quieti++;
            }
        }
    }
    per (k = ZEPHYRUM; k < ANNUS; k++)
    {
        dies_vacui += horae_diei[k] ? ZEPHYRUM : I;
        imprimere("  dies %d: quieti per %d horas\n", k, horae_diei[k]);
    }
    per (k = ZEPHYRUM; k < VIATORUM; k++)
    {
        visitant += intravit[k] ? I : ZEPHYRUM;
    }
    imprimere("  maximus %.3f, a muro %d/64, visitant %d, intus %d,"
        " quieti %d inter se %.2f\n", (f64)maximus, a_muro, visitant,
        intus, quieti, (f64)proximi);
    CREDO_VERUM(maximus < 0.4f);
    CREDO_VERUM(a_muro >= OPPIDUM_UNITAS / V);
    CREDO_AEQUALIS_S32(visitant, VIATORUM);
    CREDO_VERUM(dies_vacui == ZEPHYRUM);
    CREDO_VERUM(quieti > ZEPHYRUM);
    CREDO_VERUM(proximi > 0.9f);
}

/* vicani hospites stantes et unum ambulantem vitant, nec haerent */
interior vacuum
_sectio_vicani (
    CredoContextus* c)
{
                  Villa  villa;
    AmbulatorDeversoria  d;
            OppidumRete* oppidi;
               VitaRete  rete;
             IncolaVita* v;
          VitaSpectator  hospites[DEVERSORIA_MAXIMA];
                    f32  viae[XX];
                    f32  proximi  = 1000.0f;
                    f32  iter     = 0.0f;
                    f32  versus   = 1.0f;
                    s32  tacti    = ZEPHYRUM;
                    s32  eunt     = ZEPHYRUM;
                    s32  n;
                    s32  k;
                    s32  j;

    _villam_struere(c->piscina, II, &villa);
    CREDO_NECESSE(ambulator_deversoria_parare(&d, c->piscina,
        villa.locus, villa.munia, villa.porta_x, villa.porta_z, XVI));
    oppidi = oppidum_rete_struere(c->piscina, villa.locus->oppidum);
    (vacuum)oppidum_munia_stationes_liberare(oppidi, villa.munia);
    CREDO_NECESSE(ambulator_vicorum_rete(c->piscina, villa.locus,
        oppidi, villa.munia, &rete));
    v = incola_vitam_creare(c->piscina, &rete, II, XX);
    CREDO_NECESSE(v != NIHIL);
    memset(viae, ZEPHYRUM, magnitudo(viae));
    memset(hospites, ZEPHYRUM, magnitudo(hospites));
    per (k = ZEPHYRUM; k < d.numerus; k++)
    {
        constans DeversoriiPunctum* p = &d.loca[k].puncta[
            d.loca[k].punctorum - I];

        hospites[k].adest  = VERUM;
        hospites[k].x      = p->x;
        hospites[k].y      = p->y;
        hospites[k].z      = p->z;
    }
    incola_vitae_hospites_dare(v, hospites, d.numerus);
    per (n = ZEPHYRUM; n < 18000; n++)
    {
        DeversoriiSitus s;
                    f32 x[XX];
                    f32 z[XX];

        /* hospes 0 ad portam et retro eat */
        iter    += versus * 0.8f / 30.0f;
        versus  = iter > d.loca[ZEPHYRUM].longitudo ? -1.0f : iter
            < 0.0f ? 1.0f : versus;
        ambulator_deversorii_locus(&d.loca[ZEPHYRUM], iter, &s);
        hospites[ZEPHYRUM].x = s.x;
        hospites[ZEPHYRUM].y = s.y;
        hospites[ZEPHYRUM].z = s.z;
        per (k = ZEPHYRUM; k < XX; k++)
        {
            x[k] = v->incolae[k].x;
            z[k] = v->incolae[k].z;
        }
        incola_vitam_agere(v, 1.0f / 30.0f, NIHIL);
        per (k = ZEPHYRUM; k < XX; k++)
        {
            constans VitaIncola* a = &v->incolae[k];

            viae[k] += (f32)fabs((f64)(a->x - x[k]))
                + (f32)fabs((f64)(a->z - z[k]));
            per (j = ZEPHYRUM; j < d.numerus; j++)
            {
                f32 b = (f32)sqrt((f64)((a->x - hospites[j].x) * (a->x
                    - hospites[j].x) + (a->z - hospites[j].z) * (a->z
                    - hospites[j].z)));

                si (fabs((f64)(a->y - hospites[j].y)) > 1.5)
                {
                    perge;
                }
                si (j)
                {
                    proximi = b < proximi ? b : proximi;
                }
                alioquin
                {
                    tacti += b < 0.5f ? I : ZEPHYRUM;
                }
            }
        }
    }
    per (k = ZEPHYRUM; k < XX; k++)
    {
        eunt += viae[k] > 8.0f ? I : ZEPHYRUM;
    }
    imprimere("  vicanus stanti proximus %.2f, ambulantem premunt %d"
        " quadra ex 18000, eunt %d\n", (f64)proximi, tacti, eunt);
    /* ut a persona: corpora non intrant */
    CREDO_VERUM(proximi > 0.5f);
    CREDO_VERUM(tacti < 900);
    CREDO_VERUM(eunt >= X);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "loca", _sectio_loca, NIHIL, NIHIL, NIHIL, NIHIL },
    { "annus", _sectio_annus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vicani", _sectio_vicani, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_deversoria", SECTIONES);
}
