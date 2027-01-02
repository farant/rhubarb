/* probatio_ambulator_vicani.c - vicani in oppidis veris: viis manent,
 * muros non intrant; vide ambulator_vicani.h */

#include "latina.h"
#include "ambulator_oppidum.h"
#include "ambulator_puteus.h"
#include "ambulator_vicani.h"
#include "credo.h"
#include "incola_motus.h"
#include "oppidum_munia_statua.h"
#include "piscina.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define OPPIDA      X
#define INCOLARUM   20
#define QUADRA      18000     /* minuta decem */
#define DT          (1.0f / 30.0f)

interior vacuum
_sectio_oppida (
    CredoContextus* c)
{
    i32 semen;

    per (semen = I; semen <= OPPIDA; semen++)
    {
            OppidumPraecepta  praecepta = oppidum_praecepta_ordinaria();
        constans OppidumRete* oppidi;
                OppidumLocus* locus;
                OppidumMunia* munia;
                         i32  plenae  = ZEPHYRUM;
                         i32  cocta   = ZEPHYRUM;
                         s32  opera   = 0;
                         s32  prior[INCOLARUM];
                     Oppidum* o;
                    VitaRete  rete;
                  IncolaVita* v;
                     Piscina* piscina;
                         i32  in_muro  = ZEPHYRUM;
                         i32  exempla  = ZEPHYRUM;
                         i32  eunt     = ZEPHYRUM;
                         f32  viae[INCOLARUM];
                         s32  q;
                         s32  k;

        (vacuum)c;
        CREDO_GRADUS("oppidum ex semine");
        piscina = piscina_generare_dynamicum("oppidum", M * M);
        CREDO_NECESSE(piscina != NIHIL);
        praecepta.semen = semen;
        locus = (OppidumLocus*)piscina_allocare_ordinatum(piscina,
            magnitudo(OppidumLocus), VIII);
        CREDO_NECESSE(locus != NIHIL);
        memset(locus, ZEPHYRUM, magnitudo(*locus));
        locus->clivus.semen  = semen;
        locus->locatio       = oppidum_locatio((s32)OPPIDUM_LOCUS_X,
            (s32)OPPIDUM_LOCUS_Z, ZEPHYRUM, ZEPHYRUM);
        o = oppidum_struere(piscina, &praecepta, oppidum_clivi_altitudo,
            &locus->clivus);
        CREDO_NECESSE(o != NIHIL);
        locus->oppidum  = o;
        munia = oppidum_munia_struere(piscina, o,
            oppidum_rete_nudum_struere(piscina, o),
            oppidum_munia_formae());
        CREDO_NECESSE(munia != NIHIL);
        oppidum_munia_occupare(o, munia);
        oppidi = oppidum_rete_struere(piscina, o);
        CREDO_NECESSE(oppidi != NIHIL);
        CREDO_NECESSE(ambulator_vicorum_rete(piscina, locus, oppidi,
            munia, &rete));
        v = incola_vitam_creare(piscina, &rete, semen, INCOLARUM);
        CREDO_NECESSE(v != NIHIL);
        memset(viae, ZEPHYRUM, magnitudo(viae));
        memset(prior, ZEPHYRUM, magnitudo(prior));
        per (k = 0; k < rete.stationum; k++)
        {
            opera += rete.stationes[k].opus ? 1 : 0;
        }
        per (q = 0; q < QUADRA; q++)
        {
            f32 x[INCOLARUM];

            per (k = 0; k < INCOLARUM; k++)
            {
                x[k] = v->incolae[k].x;
            }
            incola_vitam_agere(v, DT, NIHIL);
            per (k = 0; k < INCOLARUM; k++)
            {
                constans VitaIncola* a = &v->incolae[k];

                viae[k]   += (f32)fabs((f64)(a->x - x[k]));
                plenae    += a->res != prior[k]
                    && (a->res == (s32)INCOLAE_INSTRUMENTUM_SITULA_PLENA
                    || a->res
                        == (s32)INCOLAE_INSTRUMENTUM_CORBIS_PLENA);
                prior[k]  = a->res;
                cocta     += a->munus == VITA_MUNUS_PISTOR && a->status
                    == VITA_OPERATUR;
                si (q % 30 == 0)
                {
                    s32 t_x = (s32)((a->x - OPPIDUM_LOCUS_X)
                        * (f32)OPPIDUM_UNITAS);
                    s32 t_z = (s32)((a->z - OPPIDUM_LOCUS_Z)
                        * (f32)OPPIDUM_UNITAS);

                    exempla++;
                    in_muro += oppidum_obstaculum(o, t_x, t_z)
                        < OPPIDUM_UNITAS / V ? (i32)I : (i32)ZEPHYRUM;
                }
            }
        }
        per (k = 0; k < INCOLARUM; k++)
        {
            eunt += viae[k] > 4.0f ? (i32)I : (i32)ZEPHYRUM;
        }
        imprimere("  semen %u: puncta %ld, stationes %ld, in muro %u"
            " ex %u, eunt %u, raedarius %ld\n",
            (insignatus integer)semen,
            (longus)rete.punctorum, (longus)rete.stationum,
            (insignatus integer)in_muro, (insignatus integer)exempla,
            (insignatus integer)eunt, (longus)v->incolae[0].munus);
        imprimere("    stationes operum %ld, plenae %u, pistor %u\n",
            (longus)opera, (insignatus integer)plenae,
            (insignatus integer)cocta);
        CREDO_VERUM(opera >= IV);
        CREDO_VERUM(plenae > ZEPHYRUM);
        CREDO_VERUM(cocta > ZEPHYRUM);
        CREDO_VERUM(in_muro * C < exempla);
        CREDO_VERUM(eunt >= X);
        CREDO_AEQUALIS_S32(v->incolae[0].munus, VITA_MUNUS_RAEDARIUS);
        piscina_destruere(piscina);
    }
}


/* ==================================================
 * TREMOR: quotiens ambulans intra dimidiam secundam huc et illuc
 * flectatur. Solum loca et anguli picti mensurantur, non causae.
 * ================================================== */

enumeratio {
    TREMOR_SOLUS = 0,    /* nemo intra III unitates */
    TREMOR_OBVIAM,       /* unus */
    TREMOR_TURBA,        /* duo aut plures */
    TREMOR_PERSONA,      /* persona ludi stat intra III */
    TREMOR_TRANSIENS,    /* persona intra III ambulat */
    TREMOR_ANGULUS,      /* solus, ubi via flectitur */
    TREMOR_ANGUSTIAE,    /* solus, inter muros propinquos */
    TREMORIS_GENERA
};

nomen structura {
    f32 secundae;
    i32 viae;      /* via huc et illuc flexa */
    i32 frontis;   /* frons huc et illuc versa */
    i32 cursus;    /* celeritas uno gradu saltans */
    i32 cycli;     /* gressus et quies permutati */
    f32 tacti;     /* secundae quibus alius intra 0.5 est */
} Tremor;

nomen structura {
    f32 x;
    f32 z;
    f32 angulus;
    f32 directio;
    f32 celeritas;
    f32 via_tempus;      /* ex ultimo flexu */
    f32 frons_tempus;
    f32 cyclus_tempus;
    s32 via_signum;
    s32 frons_signum;
    s32 cyclus;
    b32 valet;
} TremorPrior;

/* directio personae ductae */
hic_manens f32 hic_x = 0.0f;
hic_manens f32 hic_z = 1.0f;

interior f32
_angulus_brevis (
    f32 a)
{
    dum (a > 3.14159265f)
    {
        a -= 6.2831853f;
    }
    dum (a < -3.14159265f)
    {
        a += 6.2831853f;
    }
    redde a;
}

/* flexus contra priorem recentem numeratur */
interior i32
_flexus (
    f32  g,
    f32  limes,
    f32  dt,
    s32* signum,
    f32* tempus)
{
    s32 s = g > limes ? 1 : g < -limes ? -1 : 0;
    i32 r;

    *tempus += dt;
    si (!s)
    {
        redde ZEPHYRUM;
    }
    r        = s == -*signum && *tempus < 0.5f ? (i32)I : (i32)ZEPHYRUM;
    *signum  = s;
    *tempus  = 0.0f;
    redde r;
}

interior s32
_condicio (
       constans IncolaVita* v,
                       s32  index,
    constans VitaSpectator* persona,
                       b32  ambulat)
{
    constans VitaIncola* a          = &v->incolae[index];
                    s32  propinqui  = 0;
                    s32  j;

    si (   persona->adest && (persona->x - a->x) * (persona->x - a->x)
        + (persona->z - a->z) * (persona->z - a->z) < 9.0f)
    {
        redde ambulat ? TREMOR_TRANSIENS : TREMOR_PERSONA;
    }
    per (j = 0; j < v->incolarum; j++)
    {
        f32 d_x = v->incolae[j].x - a->x;
        f32 d_z = v->incolae[j].z - a->z;

        propinqui += j != index && d_x * d_x + d_z * d_z < 9.0f;
    }
    si (propinqui)
    {
        redde propinqui > 1 ? TREMOR_TURBA : TREMOR_OBVIAM;
    }
    si (a->status != VITA_AMBULAT || a->locus + 1 >= a->viae)
    {
        redde TREMOR_SOLUS;
    }
    per (j = a->locus; j <= a->locus + 1; j++)
    {
        constans VitaLocus* l = &a->via[j];

        si (   j > 0 && j + 1 < a->viae && (l->x - a->x) * (l->x - a->x)
            + (l->z - a->z) * (l->z - a->z) < 2.25f
            && fabs((f64)_angulus_brevis((f32)atan2((f64)(l[1].x
                - l->x),
            (f64)(l[1].z - l->z)) - (f32)atan2((f64)(l->x - l[-1].x),
            (f64)(l->z - l[-1].z)))) > 0.5)
        {
            redde TREMOR_ANGULUS;
        }
    }
    redde a->via[a->locus].spatium < 0.6f ? TREMOR_ANGUSTIAE
        : TREMOR_SOLUS;
}

/* ambulans alium fere intrat */
interior b32
_tangitur (
    constans IncolaVita* v,
                    s32  index)
{
    constans VitaIncola* a = &v->incolae[index];
                    s32  j;

    per (j = 0; a->status == VITA_AMBULAT && j < v->incolarum; j++)
    {
        f32 d_x = v->incolae[j].x - a->x;
        f32 d_z = v->incolae[j].z - a->z;

        si (j != index && d_x * d_x + d_z * d_z < 0.25f)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_tremorem_metiri (
    constans VitaIncola* a,
            TremorPrior* t,
                    f32  dt,
                 Tremor* exitus)
{
    f32 d_x        = a->x - t->x;
    f32 d_z        = a->z - t->z;
    f32 celeritas  = (f32)sqrt((f64)(d_x * d_x + d_z * d_z)) / dt;
    f32 directio   = t->directio;
    b32 ambulat    = a->status == VITA_AMBULAT;

    si (celeritas > 0.15f)
    {
        directio = (f32)atan2((f64)d_x, (f64)d_z);
    }
    si (ambulat && t->valet)
    {
        exitus->secundae  += dt;
        exitus->viae      += _flexus(_angulus_brevis(directio
            - t->directio), 0.08f, dt, &t->via_signum, &t->via_tempus);
        exitus->frontis += _flexus(_angulus_brevis(a->angulus
            - t->angulus), 0.4f * dt, dt, &t->frons_signum,
            &t->frons_tempus);
        exitus->cursus += fabs((f64)(celeritas - t->celeritas)) > 0.3
            * (f64)a->celeritas ? (i32)I : (i32)ZEPHYRUM;
        t->cyclus_tempus += dt;
        si (a->cyclus != t->cyclus)
        {
            exitus->cycli     += t->cyclus_tempus < 0.5f ? (i32)I
                : (i32)ZEPHYRUM;
            t->cyclus_tempus  = 0.0f;
        }
    }
    alioquin
    {
        t->via_signum     = t->frons_signum = 0;
        t->via_tempus     = t->frons_tempus = 0.0f;
        t->cyclus_tempus  = 9.0f;
    }
    t->x          = a->x;
    t->z          = a->z;
    t->angulus    = a->angulus;
    t->directio   = directio;
    t->celeritas  = celeritas;
    t->cyclus     = a->cyclus;
    t->valet      = ambulat;
}

/* persona ante ambulantem in via ponitur et ibi manet */
interior vacuum
_personam_ponere (
    constans IncolaVita* v,
                    s32  quis,
          VitaSpectator* persona)
{
    s32 k;

    per (k = 0; k < v->incolarum; k++)
    {
        constans VitaIncola* a = &v->incolae[(quis + k) % v->incolarum];

        si (a->status == VITA_AMBULAT)
        {
            persona->adest  = VERUM;
            persona->x      = a->x + 3.5f * (f32)sin((f64)a->angulus);
            persona->y      = a->y;
            persona->z      = a->z + 3.5f * (f32)cos((f64)a->angulus);
            redde;
        }
    }
}

/* persona per vicanos ambulat: ad unum, per eum, ultra eum, retro */
interior vacuum
_personam_ducere (
    constans IncolaVita* v,
                    s32  quis,
          VitaSpectator* persona)
{
    constans VitaIncola* a    = &v->incolae[quis % v->incolarum];
                    f32  d_x  = a->x - persona->x;
                    f32  d_z  = a->z - persona->z;
                    f32  d    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));

    si (!persona->adest || d > 12.0f)
    {
        hic_x           = -(f32)sin((f64)a->angulus);
        hic_z           = -(f32)cos((f64)a->angulus);
        persona->adest  = VERUM;
        persona->x      = a->x + 4.0f * (f32)sin((f64)a->angulus);
        persona->z      = a->z + 4.0f * (f32)cos((f64)a->angulus);
        persona->y      = a->y;
        redde;
    }
    /* per eum recta transit et quinque unitates ultra; tum redit */
    si (d > 5.0f)
    {
        persona->y  = a->y;
        hic_x       = d_x / d;
        hic_z       = d_z / d;
    }
    persona->x += hic_x * 4.0f / 60.0f;
    persona->z += hic_z * 4.0f / 60.0f;
}

interior b32
_oppidum_parare (
     Piscina* piscina,
         i32  semen,
    VitaRete* rete)
{
        OppidumPraecepta  praecepta = oppidum_praecepta_ordinaria();
    constans OppidumRete* oppidi;
            OppidumLocus* locus     = (OppidumLocus*)
                piscina_allocare_ordinatum(piscina, magnitudo(*locus),
                VIII);
            OppidumMunia* munia;

    praecepta.semen = semen;
    memset(locus, ZEPHYRUM, magnitudo(*locus));
    locus->clivus.semen  = semen;
    locus->locatio       = oppidum_locatio((s32)OPPIDUM_LOCUS_X,
        (s32)OPPIDUM_LOCUS_Z, ZEPHYRUM, ZEPHYRUM);
    locus->oppidum       = oppidum_struere(piscina, &praecepta,
        oppidum_clivi_altitudo, &locus->clivus);
    si (!locus->oppidum)
    {
        redde FALSUM;
    }
    munia = oppidum_munia_struere(piscina, locus->oppidum,
        oppidum_rete_nudum_struere(piscina, locus->oppidum),
        oppidum_munia_formae());
    si (!munia)
    {
        redde FALSUM;
    }
    oppidum_munia_occupare(locus->oppidum, munia);
    oppidi = oppidum_rete_struere(piscina, locus->oppidum);
    redde oppidi
        && ambulator_vicorum_rete(piscina, locus, oppidi, munia,
        rete);
}

/* directio personae errantis, ut in initio */
interior vacuum
_tremorem_parare (
    CredoContextus* c)
{
    (vacuum)c;
    hic_x = 0.0f;
    hic_z = 1.0f;
}

interior vacuum
_sectio_tremor (
    CredoContextus* c)
{
    hic_manens constans character* constans TITULI[TREMORIS_GENERA] = {
        "solus", "obviam", "turba", "persona", "transiens", "angulus",
        "angustiae" };
    Tremor omnes[TREMORIS_GENERA];
       f32 loquentes   = 0.0f;
       f32 ambulantes  = 0.0f;
       i32 semen;
       s32 k;

    (vacuum)c;
    memset(omnes, ZEPHYRUM, magnitudo(omnes));
    per (semen = I; semen <= OPPIDA; semen++)
    {
             VitaRete  rete;
           IncolaVita* v;
              Piscina* piscina = piscina_generare_dynamicum("tremor",
                  M * M);
        VitaSpectator persona;
          TremorPrior prior[INCOLA_VITA_MAXIMI];
                  s32 q;

        CREDO_NECESSE(piscina != NIHIL);
        CREDO_NECESSE(_oppidum_parare(piscina, semen, &rete));
        v = incola_vitam_creare(piscina, &rete, semen, INCOLARUM);
        CREDO_NECESSE(v != NIHIL);
        memset(&persona, ZEPHYRUM, magnitudo(persona));
        memset(prior, ZEPHYRUM, magnitudo(prior));
        /* minuta terna: sine persona, stante, ambulante */
        per (q = 0; q < 32400; q++)
        {
            si (q >= 21600)
            {
                _personam_ducere(v, q / 360, &persona);
            }
            alioquin si (q >= 10800 && q % 480 == 0)
            {
                _personam_ponere(v, q / 480, &persona);
            }
            incola_vitam_agere(v, 1.0f / 60.0f, &persona);
            per (k = 0; k < v->incolarum; k++)
            {
                s32 genus = _condicio(v, k, &persona, q >= 21600);

                loquentes += v->incolae[k].status == VITA_LOQUITUR
                    ? 1.0f / 60.0f : 0.0f;
                ambulantes += v->incolae[k].status == VITA_AMBULAT
                    ? 1.0f / 60.0f : 0.0f;

                _tremorem_metiri(&v->incolae[k], &prior[k], 1.0f
                    / 60.0f,
                    &omnes[genus]);
                omnes[genus].tacti += _tangitur(v, k) ? 1.0f / 60.0f
                    : 0.0f;
            }
        }
        piscina_destruere(piscina);
    }
    imprimere("  tremor: loquentes %.3f, ambulantes %.3f\n", (duplex)(
        loquentes / (540.0f * OPPIDA * INCOLARUM)), (duplex)(ambulantes
        / (540.0f * OPPIDA * INCOLARUM)));
    per (k = 0; k < TREMORIS_GENERA; k++)
    {
        constans Tremor* t = &omnes[k];
                    f32  m = t->secundae / 60.0f + 0.001f;

        imprimere("  tremor %-8s %7.0f s; in minuto: via %7.2f, frons "
            "%7.2f, cursus %7.2f, cycli %7.2f, tacti %.2f s\n",
            TITULI[k],
            (duplex)t->secundae, (duplex)((f32)t->viae / m),
            (duplex)((f32)t->frontis / m), (duplex)((f32)t->cursus / m),
            (duplex)((f32)t->cycli / m), (duplex)(t->tacti / m));
        CREDO_GRADUS("nemo huc et illuc tremit");
        CREDO_VERUM((f32)t->viae < 8.0f * m);
        CREDO_VERUM((f32)t->frontis < 25.0f * m);
        /* ad quemque flexum via uno gradu angulum secat;
         * ante personam incurrentem statim consistitur */
        CREDO_VERUM((f32)t->cursus < (k == TREMOR_ANGULUS
            ? 15.0f : k == TREMOR_TRANSIENS ? 35.0f : 8.0f) * m);
        CREDO_VERUM((f32)t->cycli < 4.0f * m);
        CREDO_VERUM(t->tacti < 2.0f * m);
    }
}

/* persona vicanum non transit, sed circa eum labitur */
interior vacuum
_sectio_cedere (
    CredoContextus* c)
{
     AmbulatorVicani  v;
          IncolaVita  vita;
          VitaIncola* incolae;
         MundusSolum* solum;
        MundusCorpus  corpus;
                 f32  minima = 9.0f;
                 s32  q;

    incolae = (VitaIncola*)piscina_allocare_ordinatum(c->piscina,
        magnitudo(VitaIncola), VIII);
    memset(&v, ZEPHYRUM, magnitudo(v));
    memset(&vita, ZEPHYRUM, magnitudo(vita));
    memset(incolae, ZEPHYRUM, magnitudo(*incolae));
    memset(&corpus, ZEPHYRUM, magnitudo(corpus));
    solum = (MundusSolum*)piscina_allocare_ordinatum(c->piscina,
        magnitudo(MundusSolum), VIII);
    memset(solum, ZEPHYRUM, magnitudo(*solum));
    solum->latitudo  = XL;
    solum->altitudo  = XL;
    solum->origo_x   = -5.0f;
    solum->origo_z   = -5.0f;
    solum->genera    = (i8*)piscina_allocare(c->piscina, XL * XL);
    solum->altitudines  = (f32*)piscina_allocare_ordinatum(c->piscina,
        XL * XL * magnitudo(f32), IV);
    memset(solum->genera, (integer)MUNDUS_SOLUM_GRESSIBILE, XL * XL);
    memset(solum->altitudines, ZEPHYRUM, XL * XL * magnitudo(f32));
    vita.incolae    = incolae;
    vita.incolarum  = 1;
    v.vita          = &vita;
    corpus.radius   = MUNDUS_CORPORIS_RADIUS;
    corpus.x        = 0.1f;
    corpus.z        = -3.0f;
    per (q = 0; q < 90; q++)
    {
        f32 d;

        corpus.z += 4.0f / 60.0f;
        (vacuum)ambulator_vicanis_cedere(&v, solum, &corpus);
        d       = (f32)sqrt((f64)(corpus.x * corpus.x + corpus.z
            * corpus.z));
        minima  = d < minima ? d : minima;
    }
    CREDO_GRADUS("numquam in eo, et praeterit");
    CREDO_VERUM(minima > AMBULATOR_VICANI_SPATIUM - 0.01f);
    CREDO_VERUM(corpus.z > 2.0f);
}

/* situla descendit, impletur, ascendit, numquam salit */
interior vacuum
_sectio_puteus (
    CredoContextus* c)
{
     OppidumPraecepta  praecepta = oppidum_praecepta_ordinaria();
         OppidumLocus* locus;
         OppidumMunia* munia;
              Oppidum* o;
             VitaRete  rete;
           IncolaVita* v;
      AmbulatorPuteus  p;
                  i32  haustus  = ZEPHYRUM;
                  i32  saltus   = ZEPHYRUM;
                  i32  inanes   = ZEPHYRUM;
                  f32  prior    = 0.0f;
                  f32  imum     = 0.0f;
                  f32  velox    = 0.0f;
                  s32  q;

    praecepta.semen = I;
    locus = (OppidumLocus*)piscina_allocare_ordinatum(c->piscina,
        magnitudo(OppidumLocus), VIII);
    CREDO_NECESSE(locus != NIHIL);
    memset(locus, ZEPHYRUM, magnitudo(*locus));
    locus->clivus.semen = I;
    o = oppidum_struere(c->piscina, &praecepta, oppidum_clivi_altitudo,
        &locus->clivus);
    CREDO_NECESSE(o != NIHIL);
    locus->oppidum = o;
    munia = oppidum_munia_struere(c->piscina, o,
        oppidum_rete_nudum_struere(c->piscina, o),
        oppidum_munia_formae());
    CREDO_NECESSE(munia != NIHIL);
    oppidum_munia_occupare(o, munia);
    CREDO_NECESSE(ambulator_vicorum_rete(c->piscina, locus,
        oppidum_rete_struere(c->piscina, o), munia, &rete));
    v = incola_vitam_creare(c->piscina, &rete, I, INCOLARUM);
    CREDO_NECESSE(v != NIHIL);
    CREDO_GRADUS("argumenta vana");
    CREDO_FALSUM(ambulator_puteum_parare(&p, c->piscina, locus, NIHIL,
        NIHIL, NIHIL));
    ambulator_puteum_gradui(&p, v, DT);
    CREDO_NECESSE(ambulator_puteum_parare(&p, c->piscina, locus, munia,
        NIHIL, NIHIL));
    CREDO_AEQUALIS_S32(p.numerus, 1);
    CREDO_GRADUS("cum oppido vertitur");
    {
        AmbulatorPuteus versus;
           OppidumLocus alter = *locus;
                    f32 d;

        alter.locatio = oppidum_locatio(0, 0, 0, 4);
        CREDO_NECESSE(ambulator_puteum_parare(&versus, c->piscina,
            &alter, munia, NIHIL, NIHIL));
        /* directio 4: +z oppidi ad +x mundi */
        d = versus.sedes[ZEPHYRUM].angulus - p.sedes[ZEPHYRUM].angulus;
        CREDO_VERUM(cos((f64)d) < 0.01 && cos((f64)d) > -0.01);
        CREDO_VERUM(sin((f64)d) > 0.99);
        d = versus.sedes[ZEPHYRUM].x - p.sedes[ZEPHYRUM].z;
        CREDO_VERUM(d < 0.01f && d > -0.01f);
        d = versus.sedes[ZEPHYRUM].z + p.sedes[ZEPHYRUM].x;
        CREDO_VERUM(d < 0.01f && d > -0.01f);
    }
    per (q = 0; q < QUADRA; q++)
    {
        constans AmbulatorPuteusSedes* s = &p.sedes[ZEPHYRUM];
                                  f32  d;

        incola_vitam_agere(v, DT, NIHIL);
        ambulator_puteum_gradui(&p, v, DT);
        d        = s->funis - prior;
        velox    = (f32)fabs((f64)d) > velox ? (f32)fabs((f64)d)
            : velox;
        saltus   += fabs((f64)d) > 0.06 ? (i32)I : (i32)ZEPHYRUM;
        haustus  += prior > 0.0f && s->funis <= 0.0f ? (i32)I
            : (i32)ZEPHYRUM;
        /* quae ascendit plena est, quae descendit vacua */
        inanes   += (d < 0.0f && s->funis > 0.01f && !s->plena)
            || (d > 0.0f && s->plena) ? (i32)I : (i32)ZEPHYRUM;
        imum   = s->funis > imum ? s->funis : imum;
        prior  = s->funis;
    }
    imprimere("  aquae: haustus %u, imum %.2f, velocitas %.2f\n",
        (insignatus integer)haustus, (duplex)imum, (duplex)(velox
            / DT));
    CREDO_GRADUS("saepe hauritur, sub aquam et sursum");
    CREDO_VERUM(haustus >= II);
    CREDO_VERUM(imum > 2.5f && imum < 3.5f);
    CREDO_GRADUS("nec salit nec vacua ascendit");
    CREDO_AEQUALIS_I32(saltus, ZEPHYRUM);
    CREDO_AEQUALIS_I32(inanes, ZEPHYRUM);
    CREDO_GRADUS("hauriente ablato ad locum redit");
    p.sedes[ZEPHYRUM].funis = 2.0f;
    per (q = 0; q < 60; q++)
    {
        ambulator_puteum_gradui(&p, NIHIL, DT);
    }
    CREDO_VERUM(p.sedes[ZEPHYRUM].funis <= 0.0f);
}

/* statuae ad octetum eaedem: in operario structa et hic structa */
interior b32
_statua_eadem (
    constans Statua* a,
    constans Statua* b)
{
    i32 k;
    i32 j;

    si (   a->nodorum != b->nodorum || a->verticum != b->verticum
        || a->indicum != b->indicum || a->partium != b->partium
        || a->cyclorum != b->cyclorum || a->texturarum != b->texturarum
        || a->materiarum != b->materiarum || a->radius != b->radius
        || memcmp(a->positiones, b->positiones, (memoriae_index)
            a->verticum * III * magnitudo(f32)) != ZEPHYRUM
        || memcmp(a->normales, b->normales, (memoriae_index)
            a->verticum * III * magnitudo(f32)) != ZEPHYRUM
        || memcmp(a->indices, b->indices, (memoriae_index)
            a->indicum * magnitudo(i32)) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < a->texturarum; k++)
    {
        si (   a->texturae[k].latitudo != b->texturae[k].latitudo
            || a->texturae[k].altitudo != b->texturae[k].altitudo
            || memcmp(a->texturae[k].pixela, b->texturae[k].pixela,
                   (memoriae_index)a->texturae[k].latitudo
                   * a->texturae[k].altitudo * IV) != ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < a->cyclorum; k++)
    {
        constans StatuaCyclus* p = &a->cycli[k];
        constans StatuaCyclus* q = &b->cycli[k];

        si (p->canalium != q->canalium || p->duratio != q->duratio)
        {
            redde FALSUM;
        }
        per (j = ZEPHYRUM; j < p->canalium; j++)
        {
            i32 n = p->canales[j].clavium * (p->canales[j].proprietas
                == STATUA_ROTATIO ? IV : III);

            si (   p->canales[j].clavium != q->canales[j].clavium
                || memcmp(p->canales[j].valores, q->canales[j].valores,
                       (memoriae_index)n * magnitudo(f32)) != ZEPHYRUM)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* procul nihil struitur; prope semel, in operario aut sine eo */
interior vacuum
_sectio_dilatae (
    CredoContextus* c)
{
          Piscina* piscina = piscina_generare_dynamicum("dilatae", I
              << XX);
    StatuaLocatae* index   = statua_locatae_creare(piscina, D);
         VitaRete  rete;
       IncolaVita* vita;
              s32  modus;

    (vacuum)c;
    CREDO_NECESSE(_oppidum_parare(piscina, I, &rete));
    vita = incola_vitam_creare(piscina, &rete, I, XII);
    CREDO_NECESSE(vita != NIHIL);
    per (modus = ZEPHYRUM; modus < II; modus++)
    {
                 Opifices* o = modus ? opifices_creare(I, piscina)
                     : NIHIL;
          AmbulatorVicani v;
                      s32 k;

        memset(&v, ZEPHYRUM, magnitudo(v));
        v.vita     = vita;
        v.pictura  = incola_vitae_picturam_differre(piscina, vita);
        CREDO_NECESSE(v.pictura != NIHIL);
        ambulator_vicanos_curare(&v, o, 2000.0f);
        CREDO_NIHIL(v.piscina);
        statua_locatae_vacare(index);
        incola_vitam_locare(v.pictura, index, vita->incolae[ZEPHYRUM].x
            + 2.0f, vita->incolae[ZEPHYRUM].z);
        CREDO_AEQUALIS_I32(v.pictura->locatae, ZEPHYRUM);
        ambulator_vicanos_curare(&v, o, AMBULATOR_OPPIDUM_INCIPIT
            - 1.0f);
        ambulator_vicanos_curare(&v, o, 0.0f);
        CREDO_NON_NIHIL(v.piscina);
        per (k = ZEPHYRUM; k < vita->incolarum; k++)
        {
            CREDO_NON_NIHIL(v.pictura->statuae[k]);
        }
        incola_vitam_locare(v.pictura, index, vita->incolae[ZEPHYRUM].x
            + 2.0f, vita->incolae[ZEPHYRUM].z);
        CREDO_VERUM(v.pictura->locatae > ZEPHYRUM);
        ambulator_vicanos_finire(&v, o);
        opifices_destruere(o);
    }
    CREDO_NON_NIHIL(incola_vitae_picturam_creare(piscina, vita));
    piscina_destruere(piscina);
}

/* abit, servat, claudit dum struuntur: nihil pendet, nihil perit */
interior vacuum
_sectio_abruptae (
    CredoContextus* c)
{
            Piscina* piscina = piscina_generare_dynamicum("abruptae", I
                << XX);
           VitaRete  rete;
         IncolaVita* vita;
    AmbulatorVicani  v;
             Statua* hic[INCOLA_VITA_MAXIMI];
                s32  k;
                s32  modus;

    (vacuum)c;
    CREDO_NECESSE(_oppidum_parare(piscina, I, &rete));
    vita = incola_vitam_creare(piscina, &rete, I, XII);
    CREDO_NECESSE(vita != NIHIL);
    memset(&v, ZEPHYRUM, magnitudo(v));
    v.pictura = incola_vitae_picturam_creare(piscina, vita);
    CREDO_NECESSE(v.pictura != NIHIL);
    per (k = ZEPHYRUM; k < vita->incolarum; k++)
    {
        hic[k] = v.pictura->statuae[k];
    }
    per (modus = ZEPHYRUM; modus < III; modus++)
    {
        Opifices* o      = opifices_creare(I, piscina);
             s32  vices  = ZEPHYRUM;

        memset(&v, ZEPHYRUM, magnitudo(v));
        v.pictura = incola_vitae_picturam_differre(piscina, vita);
        CREDO_NECESSE(o != NIHIL && v.pictura != NIHIL);
        ambulator_vicanos_curare(&v, o, AMBULATOR_OPPIDUM_INCIPIT
            - 1.0f);
        CREDO_VERUM(v.tessera != ZEPHYRUM);
        si (modus == ZEPHYRUM)
        {
            /* abiit: opus longe quoque metitur, statuae eaedem */
            (vacuum)opifices_exspectare(o, v.tessera, ZEPHYRUM);
            dum (!v.piscina && vices++ < X)
            {
                ambulator_vicanos_curare(&v, o, 2000.0f);
            }
            CREDO_NECESSE(v.piscina != NIHIL);
            per (k = ZEPHYRUM; k < vita->incolarum; k++)
            {
                CREDO_VERUM(_statua_eadem(hic[k],
                    v.pictura->statuae[k]));
            }
        }
        si (modus == II)
        {
            /* ut ambulator claudit: ordo prius, deinde vicani */
            opifices_destruere(o);
            o = NIHIL;
        }
        ambulator_vicanos_finire(&v, o);
        CREDO_VERUM(v.tessera == ZEPHYRUM && !v.piscina);
        opifices_destruere(o);
    }
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "oppida", _sectio_oppida, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tremor", _sectio_tremor, _tremorem_parare, NIHIL, NIHIL, NIHIL },
    { "puteus", _sectio_puteus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cedere", _sectio_cedere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "dilatae", _sectio_dilatae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "abruptae", _sectio_abruptae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_vicani", SECTIONES);
}
