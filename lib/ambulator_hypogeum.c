/* ambulator_hypogeum.c - vide ambulator_hypogeum.h */

#include "ambulator_hypogeum.h"
#include "artes_tabella.h"
#include "delineare_mandata.h"
#include "gigas_mores.h"
#include "harena_apparatus.h"
#include "harena_arbor.h"
#include "harena_artes.h"
#include "harena_elementa.h"
#include "harena_fenestra.h"
#include "harena_iactus.h"
#include "harena_lumen.h"
#include "harena_mores.h"
#include "harena_scriptura.h"
#include "harena_sonus.h"
#include "harena_tactus.h"
#include "harena_tactus_descensus.h"
#include "harena_turba.h"
#include "horologium_ludi.h"
#include "hypogeum_castra.h"
#include "hypogeum_constitutio.h"
#include "ligamina.h"
#include "personae_ludi.h"
#include "pugna_constitutio.h"
#include "sermo_mercatoris.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define GRADUS_PER_SECUNDAM  LX
#define GRADUS_PER_QUADRUM   V
/* ut in harena: sola latiora quam conclave */
#define BACULUS_MOTUS        16000
#define PROSPECTUS           1.2f
#define MERCATORIS_CAPUT     1.95f     /* super pilleum, ut foris */

structura AmbulatorHypogeum {
               Piscina* piscina;
         StatuaPictrix* sp;
       HarenaApparatus  apparatus;
       HarenaDescensus  descensus;
                 Pugna  pugna;
                 Pugna  prior;
AmbulatorHypogeumMores  mores;         /* vocantis */
     HarenaFaucesMores  faucium;
         VehiculiMores  vehiculorum;
              Ligamina  ligamina;
           GradusAequi  aequi;
           HarenaSonus  sonus;
                   b32  sonat;
       HarenaScriptura  scriptor;
       TabulaPixelorum* scriptura;
                   i32  persona[PUGNA_ATHLETAE];
                   f32  recessus;
                   b32  pausa;
                   b32  automaton;
                   b32  per_moderamen;  /* manus ultima: monita */
                   b32  exitus_petitur; /* ad gradum proximum */
                   b32  bulla_infera;   /* A in notitia ultima */
                   b32  bulla_exitus;   /* A tenta exitum petivit: donec
                                       * solvitur non salit */
        Possessiones* possessiones;   /* vocantis */
         HarenaArbor  arbor;
         HarenaArtes  liber;
    ExperientiaVisus  experientia;
                 b32  artes_mutatae;
     SermoMercatoris* sermo;          /* vocantis; NIHIL: tacet */
AmbulatorHypogeumGradus gradus_additus;   /* NIHIL licet */
              vacuum* additi_contextus;
         HarenaLumen* lumen;          /* lux vera; NIHIL: nondum */
                 b32  luminis_tentatum;  /* negata non iteratur */
};

AmbulatorHypogeum*
ambulator_hypogeum_creare (
                      Piscina* piscina,
                StatuaPictrix* sp,
    constans BibliothecaRerum* bibliotheca,
                 SonusAmbiens* sonus)
{
    AmbulatorHypogeum* h = (AmbulatorHypogeum*)
        piscina_allocare_ordinatum(piscina, magnitudo(*h), VIII);

    si (!h)
    {
        redde NIHIL;
    }
    memset(h, ZEPHYRUM, magnitudo(*h));
    h->piscina  = piscina;
    h->sp       = sp;
    h->faucium  = harena_fauces_mores_ordinarii();
    vehiculi_mores_ordinarii(&h->vehiculorum);
    h->scriptura  = tabula_pixelorum_creare_nuda(piscina,
        HARENA_SCRIPTURAE_LATITUDO, HARENA_SCRIPTURAE_ALTITUDO);
    si (   !h->scriptura
        || !harena_ligamina_initiare(&h->ligamina)
        || !harena_descensus_creare(&h->descensus, piscina)
        || !harena_apparatum_struere(&h->apparatus, piscina,
               bibliotheca, sp, HARENA_LOCUS_HYPOGEUM))
    {
        redde NIHIL;
    }
    h->descensus.exitus_licet = VERUM;
    h->sonat = harena_sonum_in_alieno(&h->sonus, sonus);
    redde h;
}

interior HarenaDescensusMores
_mores (
    constans AmbulatorHypogeum* h)
{
    HarenaDescensusMores m;

    memset(&m, ZEPHYRUM, magnitudo(m));
    m.pugnae = h->mores.pugna;
    m.incolarum = h->mores.incolarum;
    m.gigantis = h->mores.gigantis;
    m.truces = h->mores.truces;
    m.mercium = h->mores.mercium;
    m.iactus = h->mores.iactuum;
    m.elementa = h->mores.elementorum;
    m.fauces = &h->faucium;
    m.vehiculorum = &h->vehiculorum;
    m.saltus_per = h->mores.visus->saltus_per;
    m.carrus_per = h->mores.visus->carrus_per;
    m.vorago_per = h->mores.visus->vorago_per;
    m.bellum_per = h->mores.visus->bellum_per;
    m.circus_per = h->mores.visus->circus_per;
    m.furtum_per = h->mores.visus->furtum_per;
    m.ludicrum_per = h->mores.visus->ludicrum_per;
    m.asseclae = h->descensus.merces.peculium.res[PECULIUM_ASSECLA];
    m.machinae = h->mores.visus->machinae;
    m.turba_per = h->mores.visus->turba_per;
    m.turba_puncta = h->mores.visus->turba_puncta;
    m.puncta = artes_impensa(&h->possessiones->artes, ZEPHYRUM);
    redde m;
}

interior HarenaMores
_visus (
    constans AmbulatorHypogeum* h)
{
    HarenaMores v = *h->mores.visus;

    v.oculi_sequela   = 1.0f;
    v.oculi_altitudo  *= h->descensus.in_furto
        ? HARENA_FURTI_PROSPECTUS : PROSPECTUS * (1.0f + h->recessus);
    redde v;
}

/* locus novus: nihil ex priore movetur */
interior b32
_picturam_novam (
    AmbulatorHypogeum* h)
{
    HarenaMores visus = _visus(h);

    h->prior = h->pugna;
    harena_picturam_incipere(h->apparatus.pictura, &h->pugna, &visus);
    redde harena_descensus_picturam_locare(&h->apparatus.descensus,
        &h->descensus, &h->pugna);
}

b32
ambulator_hypogeum_intrare (
                  AmbulatorHypogeum* h,
                                i64  semen,
                                i32  persona,
                       Possessiones* possessiones,
    constans AmbulatorHypogeumMores* mores)
{
    HarenaDescensusMores descensus;

    h->mores                      = *mores;
    /* ante _mores: puncta et asseclae ex eis leguntur */
    h->possessiones               = possessiones;
    h->descensus.merces.peculium  = possessiones->peculium;
    descensus                     = _mores(h);
    si (!harena_descensus_incipere(&h->descensus, &h->pugna, &descensus,
        semen, I))
    {
        redde FALSUM;
    }
    memset(&h->experientia, ZEPHYRUM, magnitudo(h->experientia));
    h->descensus.merces.peculium  = possessiones->peculium;
    harena_artes_incipere(&h->liber);
    h->arbor.patet                = FALSUM;
    h->persona[ZEPHYRUM]  = persona < PERSONAE_LUDI ? persona
        : ZEPHYRUM;
    h->persona[I]            = h->persona[ZEPHYRUM];
    h->descensus.persona     = h->persona[ZEPHYRUM];
    h->descensus.personarum  = PERSONAE_LUDI;
    h->pausa                 = FALSUM;
    h->exitus_petitur        = FALSUM;
    h->bulla_infera          = VERUM;      /* foris fortasse tenta */
    h->bulla_exitus          = FALSUM;
    h->recessus              = 0.0f;
    ligamina_liberare(&h->ligamina);
    /* baculus sinister foris undam terrae incipit */
    ligamina_bullam_tacere(&h->ligamina, HARENA_ACTIO_FAUCES);
    gradus_aequi_initiare(&h->aequi, GRADUS_PER_SECUNDAM,
        GRADUS_PER_QUADRUM);
    redde _picturam_novam(h);
}

vacuum
ambulator_hypogeum_clavis (
    AmbulatorHypogeum* h,
     constans Eventus* e)
{
    si (e->genus == EVENTUS_DEFOCUS)
    {
        h->pausa = VERUM;
    }
    si (e->genus == EVENTUS_CLAVIS_DEPRESSUS)
    {
        h->per_moderamen = FALSUM;
        si (   !h->pausa && !h->arbor.patet && h->descensus.ad_exitum
            && (e->datum.clavis.runa == 'e'
            || e->datum.clavis.runa == 'E'))
        {
            h->exitus_petitur = VERUM;
        }
    }
    (vacuum)ligamina_eventum_accipere(&h->ligamina, e);
}

vacuum
ambulator_hypogeum_notitia (
             AmbulatorHypogeum* h,
     constans ModeramenNotitia* notitia)
{
    ModeramenNotitia n       = *notitia;
                 i32 signum  = (i32)I << MODERAMEN_BULLA_INFERA;

    si (n.genus == MODERAMEN_NOTITIA_MUTATA)
    {
        b32 tenta = (n.lectio.bullae & signum) != ZEPHYRUM;

        h->per_moderamen = h->per_moderamen
            || n.lectio.bullae != ZEPHYRUM
            || abs(n.lectio.sinister_x) > BACULUS_MOTUS
            || abs(n.lectio.sinister_y) > BACULUS_MOTUS;
        si (   tenta && !h->bulla_infera && !h->pausa
            && !h->arbor.patet && h->descensus.ad_exitum)
        {
            h->exitus_petitur  = VERUM;
            h->bulla_exitus    = VERUM;
        }
        h->bulla_infera = tenta;
        h->bulla_exitus = h->bulla_exitus && tenta;
        si (h->bulla_exitus)
        {
            n.lectio.bullae ^= signum;
        }
    }
    ligamina_notitiam_accipere(&h->ligamina, &n);
}

vacuum
ambulator_hypogeum_tactum_ponere (
    AmbulatorHypogeum* h,
     ModeramenTactile* t,
                  b32  valet,
                  b32  pictura)
{
         constans HarenaDescensus* d = &h->descensus;
                HarenaTactusModus  modus = HARENA_TACTUS_ARBOR;
    constans ModeramenTactileBulla* bullae;
                              i32  numerus;

    h->scriptor.tactus        = valet;
    h->arbor.tabella.vertere  = valet ? harena_tactus_textus : NIHIL;
    si (!h->arbor.patet)
    {
        modus = h->pausa ? HARENA_TACTUS_PAUSA_ANTRI
            : harena_tactus_descensus(d, &h->pugna);
        modus = modus == HARENA_TACTUS_LUDUS ? HARENA_TACTUS_ANTRUM
            : modus;
    }
    bullae = harena_tactus_bullae(modus, &numerus);
    moderamen_tactile_bullas_ponere(t, bullae, numerus,
        harena_tactus_latentes(modus, !harena_descensus_oculo_alio(d),
        d->merces.peculium.res[PECULIUM_FAUCES] > ZEPHYRUM, FALSUM,
        pictura));
}

constans TabulaPixelorum*
ambulator_hypogeum_scriptura (
    constans AmbulatorHypogeum* h)
{
    redde h->scriptura;
}

vacuum
ambulator_hypogeum_tangere (
    AmbulatorHypogeum* h,
                  s32  x,
                  s32  y)
{
    HarenaTurba* t = h->descensus.turba;

    si (h->arbor.patet)
    {
        (vacuum)artes_tabella_tangere(&h->arbor.tabella, x, y);
    }
    alioquin si (!h->pausa && h->descensus.in_turba && t->eligit)
    {
        harena_turba_tangere(t, harena_scriptura_charta(t, x, y));
    }
}

vacuum
ambulator_hypogeum_automaton_ponere (
    AmbulatorHypogeum* h,
                  b32  automaton)
{
    h->automaton = automaton;
}

vacuum
ambulator_hypogeum_sermonem_ponere (
    AmbulatorHypogeum* h,
      SermoMercatoris* sermo)
{
    h->sermo = sermo;
}

vacuum
ambulator_hypogeum_additum_ponere (
          AmbulatorHypogeum* h,
    AmbulatorHypogeumGradus  gradus,
         HarenaAdditumLocat  locat,
                     vacuum* contextus)
{
    h->gradus_additus                        = gradus;
    h->additi_contextus                      = contextus;
    h->apparatus.descensus.additum           = locat;
    h->apparatus.descensus.additi_contextus  = contextus;
}

/* quod mercator castrorum de lusore videt; locus ZEPHYRUM: solum sine
 * eo est, aut cubiculum eius nondum patet */
interior SermoStatus
_sermonis_status (
    constans AmbulatorHypogeum* h)
{
     constans HarenaDescensus* d = &h->descensus;
        constans HarenaMerces* m = &d->merces;
        constans PugnaAthleta* c = &h->pugna.athletae[ZEPHYRUM];
          HypogeumCastraLocus  l;
                  SermoStatus  q;
                          f32  d_x;
                          f32  d_z;
                          i32  k;

    memset(&q, ZEPHYRUM, magnitudo(q));
    si (   harena_descensus_extra_hypogeum(d)
        || m->cubiculum   == HYPOGEUM_ABEST
        || m->profunditas != d->hypogeum.solum.profunditas
        || !harena_hypogeum_patet(&d->hypogeum, m->cubiculum))
    {
        redde q;
    }
    harena_hypogeum_medium(&d->hypogeum, m->cubiculum, &q.caput.x,
        &q.caput.z);
    l            = hypogeum_castra_locus(HYPOGEUM_CASTRA_MERCATOR);
    q.caput.x    += l.x;
    q.caput.z    += l.z;
    q.caput.y    = MERCATORIS_CAPUT;
    d_x          = c->x - q.caput.x;
    d_z          = c->z - q.caput.z;
    q.distantia  = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    /* solum quodque mercatorem suum habet */
    q.locus       = m->semen * (i64)C + (i64)m->profunditas;
    q.locus       = q.locus == ZEPHYRUM ? I : q.locus;
    q.in_hypogeo  = VERUM;
    q.nummi       = m->peculium.nummi;
    per (k = ZEPHYRUM; k < PECULIUM_MERCES; k++)
    {
        q.venditae += m->taberna.vendita[k] ? I : ZEPHYRUM;
    }
    si (m->ad_mercem != HARENA_MERCES_NULLA)
    {
        q.ad_mercem  = VERUM;
        q.merx       = m->taberna.merx[m->ad_mercem];
        q.pretium    = h->mores.mercium->peculium.pretium[q.merx];
    }
    redde q;
}

interior PugnaVoluntas
_voluntas (
    AmbulatorHypogeum* h)
{
         Ligamina* l = &h->ligamina;
    PugnaVoluntas  v;
              f32  dextrorsum;
              f32  sursum;

    si (h->automaton)
    {
        redde harena_descensus_automaton(&h->descensus, &h->pugna,
            ZEPHYRUM);
    }
    memset(&v, ZEPHYRUM, magnitudo(v));
    dextrorsum = ligamina_axis(l, HARENA_ACTIO_SINISTRORSUM,
        HARENA_ACTIO_DEXTRORSUM, ligamina_baculus(l).dextrorsum);
    sursum = ligamina_axis(l, HARENA_ACTIO_DEORSUM,
        HARENA_ACTIO_SURSUM, ligamina_baculus(l).sursum);
    si (harena_descensus_oculo_alio(&h->descensus))
    {
        v.x = dextrorsum;
        v.z = -sursum;
    }
    alioquin
    {
        harena_directio_mundi(dextrorsum, sursum, &v.x, &v.z);
    }
    v.ictus   = ligamina_ictum(l, HARENA_ACTIO_ICTUS)
        || ligamina_tenta(l, HARENA_ACTIO_ICTUS);
    v.saltus  = ligamina_ictum(l, HARENA_ACTIO_SALTUS)
        || ligamina_tenta(l, HARENA_ACTIO_SALTUS);
    v.fuga    = ligamina_ictum(l, HARENA_ACTIO_FUGA)
        || ligamina_tenta(l, HARENA_ACTIO_FUGA);
    si (h->descensus.in_circo)
    {
        v.fuga = v.fuga || ligamina_ictum(l, HARENA_ACTIO_IACTUS)
            || ligamina_tenta(l, HARENA_ACTIO_IACTUS);
    }
    redde v;
}

/* L aut trahens dexter; baculus dexter dirigit, aliter hostis proximus
 * petitur */
interior IactusVoluntas
_iactus_voluntas (
    AmbulatorHypogeum* h)
{
             Ligamina* l = &h->ligamina;
       IactusVoluntas  v;
    ModeramenIntentum  b;

    b = moderamen_lusor_intentum_dexter(&l->lusor);
    memset(&v, ZEPHYRUM, magnitudo(v));
    v.telum = h->possessiones->artes.tela[ZEPHYRUM];
    si (h->automaton)
    {
        redde v;
    }
    v.iacit = ligamina_ictum(l, HARENA_ACTIO_IACTUS)
        || ligamina_tenta(l, HARENA_ACTIO_IACTUS);
    si (b.dextrorsum != 0.0f || b.sursum != 0.0f)
    {
        harena_directio_mundi(b.dextrorsum, b.sursum, &v.x, &v.z);
    }
    redde v;
}

/* gradus unus. FALSUM: foras */
interior b32
_gradi (
    AmbulatorHypogeum* h,
                  f32  ratio)
{
           HarenaDescensus* d         = &h->descensus;
      HarenaDescensusMores  mores     = _mores(h);
               HarenaMores  visus     = _visus(h);
                       b32  a_latere  = d->in_saltu;
             PugnaVoluntas  voluntates[PUGNA_ATHLETAE];
    HarenaDescensusEventus  eventus;

    memset(voluntates, ZEPHYRUM, magnitudo(voluntates));
    voluntates[ZEPHYRUM]            = _voluntas(h);
    d->iactus.voluntates[ZEPHYRUM]  = _iactus_voluntas(h);
    d->fauces->petunt[ZEPHYRUM]     = !h->automaton
        && ligamina_ictum(&h->ligamina, HARENA_ACTIO_FAUCES);
    h->pugna.athletae[ZEPHYRUM].portata
        = h->mores.visus->portata[h->persona[ZEPHYRUM]];
    h->pugna.athletae[I].portata = h->mores.visus->portata[
        harena_descensus_persona(d, I, h->persona[I])];
    d->exitus_petitur  = h->exitus_petitur;
    h->exitus_petitur  = FALSUM;
    h->prior           = h->pugna;
    eventus   = harena_descensus_gradi(d, &h->pugna, &mores, voluntates,
        a_latere ? harena_saltus_dimidium(d->saltus, ratio) : 0.0f);
    si (   eventus == HARENA_DESCENSUS_FORAS
        || eventus == HARENA_DESCENSUS_FRACTUS)
    {
        redde FALSUM;
    }
    si (h->gradus_additus)
    {
        h->gradus_additus(h->additi_contextus, d, &h->pugna,
            eventus == HARENA_DESCENSUS_LOCUS_NOVUS);
    }
    si (!a_latere && !harena_descensus_oculo_alio(d))
    {
        harena_recessum_curare(&h->recessus, &h->pugna,
            !harena_descensus_commilito_adest(d));
        harena_artes_gradi(&h->liber, &h->possessiones->artes,
            &d->iactus.missilia, &d->elementa.leges);
    }
    h->artes_mutatae = harena_arbor_victos_curare(&h->experientia,
        &h->possessiones->artes, h->mores.artium, &d->merces, PUGNA_DT)
        || h->artes_mutatae;
    si (   eventus == HARENA_DESCENSUS_LOCUS_NOVUS
        && !_picturam_novam(h))
    {
        redde FALSUM;
    }
    si (   eventus != HARENA_DESCENSUS_LOCUS_NOVUS
        || !harena_descensus_extra_hypogeum(d))
    {
        harena_descensus_picturam_gradui(&h->apparatus.descensus,
            &h->pugna);
    }
    harena_picturam_gradui(h->apparatus.pictura, &h->pugna,
        h->mores.pugna, &visus);
    harena_descensus_gigantem_gradui(&h->apparatus.descensus, &h->pugna,
        &visus);
    harena_descensus_aquam_gradui(&h->apparatus.descensus, &h->prior,
        &h->pugna, &h->sonus);
    si (h->sonat)
    {
        harena_sonum_musicae_lucrum(&h->sonus, visus.musica);
        harena_sonum_illisus_eligere(&h->sonus, visus.carri_illisus);
        harena_sonum_gradui(&h->sonus, &h->pugna);
        harena_descensus_sonare(d, &h->sonus);
    }
    redde VERUM;
}

b32
ambulator_hypogeum_artes_mutatae (
    AmbulatorHypogeum* h)
{
    b32 mutatae = h->artes_mutatae && !h->arbor.patet;

    h->artes_mutatae = h->artes_mutatae && !mutatae;
    redde mutatae;
}

vacuum
ambulator_hypogeum_relinquere (
    AmbulatorHypogeum* h)
{
    si (h->sonat)
    {
        harena_sonum_sistere(&h->sonus);
    }
}

b32
ambulator_hypogeum_agere (
    AmbulatorHypogeum* h,
                  s64  ms,
                  i32  latitudo,
                  i32  altitudo)
{
    f32 ratio  = (f32)latitudo / (f32)(altitudo > ZEPHYRUM ? altitudo
        : I);
    i32 gradus  = gradus_aequi_quot(&h->aequi, ms);
    b32 intus   = VERUM;

    si (h->sonat)
    {
        harena_sonum_fovere(&h->sonus, ms);     /* etiam in pausa */
    }
    h->artes_mutatae = artes_initium_ponere(&h->possessiones->artes,
        h->mores.artium->initium) || h->artes_mutatae;
    si (h->arbor.patet)
    {
        /* gradus tempus repetitionis numerant */
        per (; gradus > ZEPHYRUM && h->arbor.patet; gradus--)
        {
            h->artes_mutatae = harena_arborem_curare(&h->arbor,
                &h->ligamina, &h->possessiones->artes)
                || h->artes_mutatae;
        }
        redde VERUM;
    }
    si (   ligamina_ictum(&h->ligamina, HARENA_ACTIO_ARBOR)
        || (h->pausa
        && ligamina_ictum(&h->ligamina, HARENA_ACTIO_ICTUS)))
    {
        harena_arborem_teli_aperire(&h->arbor, &h->ligamina,
            &h->possessiones->artes, ZEPHYRUM);
        h->experientia.nuntius  = 0.0f;
        h->pausa                = FALSUM;
        redde VERUM;
    }
    si (ligamina_ictum(&h->ligamina, HARENA_ACTIO_PAUSA))
    {
        h->pausa = !h->pausa;
    }
    si (h->pausa)
    {
        /* in pausa pressa postea foramen non aperit */
        (vacuum)ligamina_ictum(&h->ligamina, HARENA_ACTIO_FAUCES);
        /* Q, aut VIEW in moderamine: descensus relinquitur */
        si (   ligamina_ictum(&h->ligamina, HARENA_ACTIO_EXI)
            || ligamina_ictum(&h->ligamina, HARENA_ACTIO_TABELLA))
        {
            redde FALSUM;
        }
        redde VERUM;
    }
    (vacuum)ligamina_ictum(&h->ligamina, HARENA_ACTIO_EXI);
    (vacuum)ligamina_ictum(&h->ligamina, HARENA_ACTIO_TABELLA);
    h->artes_mutatae = harena_arbor_telum_curare(&h->ligamina,
        &h->possessiones->artes, ZEPHYRUM) || h->artes_mutatae;
    h->descensus.iactus.modi[ZEPHYRUM] =
        h->possessiones->artes.nodi[ZEPHYRUM];
    h->descensus.iactus.arci[ZEPHYRUM] =
        h->possessiones->artes.nodi[ARTES_ARCUS(ZEPHYRUM)];
    h->descensus.ictus.lusores[ZEPHYRUM].modi =
        h->possessiones->artes.nodi[ARTES_ICTUS(ZEPHYRUM)];
    per (; gradus > ZEPHYRUM && intus; gradus--)
    {
        intus = _gradi(h, ratio);
    }
    h->possessiones->peculium = h->descensus.merces.peculium;
    si (h->sermo)
    {
        SermoStatus status = _sermonis_status(h);

        sermo_mercatoris_gradui(h->sermo, &status, (i32)ms);
    }
    redde intus;
}

interior vacuum
_scribere (
    AmbulatorHypogeum* h)
{
             HarenaScriptura* s      = &h->scriptor;
    constans HarenaDescensus* d      = &h->descensus;
        HarenaDescensusMores  mores  = _mores(h);
                         i32  albus  = RGB(CCL, CCL, CCXL);
                         i32  aurum  = RGB(CCLV, CCXX, CXX);

    si (h->arbor.patet)
    {
        harena_arborem_pingere(&h->arbor, &h->possessiones->artes, s);
        redde;
    }
    harena_scriptura_tenebrae(s, d->in_bello
        ? harena_scripturae_vis_belli(d->bellum, d->adventus)
        : d->in_turba
        ? harena_scripturae_vis_turbae(d->turba, d->adventus)
        : d->in_voragine
        ? harena_scripturae_vis_voraginis(d->vorago, d->adventus)
        : d->in_carro
        ? harena_scripturae_vis_carri(d->carrus, d->adventus)
        : d->in_circo
        ? harena_scripturae_vis_circi(d->circus, d->adventus)
        : d->in_furto
        ? harena_scripturae_vis_furti(d->furtum, d->adventus)
        : harena_scripturae_vis(&d->hypogeum, d->in_saltu
        ? d->saltus : NIHIL, d->adventus));
    si (!d->in_furto)                  /* index rerum ibi stat */
    {
        harena_scriptura_vita(s, ZEPHYRUM,
            h->pugna.athletae[ZEPHYRUM].vita,
            harena_descensus_vita(d, &mores), VI);
    }
    si (harena_descensus_commilito_adest(d))
    {
        harena_scriptura_vita(s, I, h->pugna.athletae[I].vita,
            harena_descensus_vita(d, &mores), XVI);
    }
    si (d->in_saltu)
    {
        harena_scriptura_saltus(s, d->saltus, &h->pugna, d->adventus);
    }
    alioquin si (d->in_bello)
    {
        harena_scriptura_bellum(s, d->bellum, &h->pugna, &d->merces,
            h->mores.mercium, d->adventus);
    }
    alioquin si (d->in_turba)
    {
        harena_scriptura_turba(s, d->turba, &h->pugna, &d->merces,
            h->mores.mercium, d->adventus);
    }
    alioquin si (d->in_voragine)
    {
        harena_scriptura_vorago(s, d->vorago, &h->pugna, &d->merces,
            h->mores.mercium, d->adventus);
    }
    alioquin si (d->in_carro)
    {
        harena_scriptura_carrus(s, d->carrus, &h->pugna, &d->merces,
            h->mores.mercium, d->adventus);
    }
    alioquin si (d->in_circo)
    {
        harena_scriptura_circus(s, d->circus, &h->pugna, &d->merces,
            h->mores.mercium, d->adventus);
    }
    alioquin si (!d->in_furto)         /* cum vocibus pingitur */
    {
        harena_scriptura_hypogeum(s, &d->hypogeum, &h->pugna,
            h->mores.gigantis, &d->merces, h->mores.mercium);
    }
    si (h->pausa)
    {
        harena_scriptura_linea(s, LX, VERUM, albus, "Paused");
        harena_scriptura_linea(s, LXXV, VERUM, albus,
            "P goes on   Q climbs back out of the cave");
        harena_scriptura_linea(s, LXXXVI, VERUM, albus,
            "Gamepad: Start goes on, View climbs out");
        harena_scriptura_linea(s, CI, VERUM, aurum,
            "Skill tree: T, or press the right stick");
        harena_scriptura_linea(s, CXXIII, VERUM, aurum,
            "Acorn or bow: E, or LB and RB");
        si (d->merces.peculium.res[PECULIUM_FAUCES] > ZEPHYRUM)
        {
            harena_scriptura_linea(s, CXII, VERUM, aurum,
                "Become a hole: H, or press the left stick");
        }
    }
    alioquin si (d->ad_exitum)
    {
        harena_scriptura_linea(s, CXXXIX, VERUM, aurum,
            h->per_moderamen
            ? "Press A to leave the dungeon"
            : "Press E to leave the dungeon");
    }
    alioquin si (   h->pugna.passus < CDXX
                 && !harena_descensus_extra_hypogeum(d)
                 && harena_descensus_profunditas(d) <= I)
    {
        harena_scriptura_linea(s, CXXXIX, VERUM, aurum,
            "Find the key, open the gate, go down the stairs");
        harena_scriptura_linea(s, CL, VERUM, albus,
            "WASD move  J strike  Space jump  K dash");
        harena_scriptura_linea(s, CLXI, VERUM, albus,
            "L throws an acorn, T skills, P pauses or leaves");
    }
    si (!h->pausa)
    {
        harena_arbor_nuntiare(&h->liber, s);
        harena_arbor_experientiam_pingere(&h->experientia,
            &h->possessiones->artes,
            "Press the right stick, or T, to use it",
            h->descensus.in_bello ? HARENA_EXPERIENTIA_BELLI
            : h->descensus.in_turba ? HARENA_EXPERIENTIA_TURBAE
            : HARENA_EXPERIENTIA_SUMMA, s);
    }
}

b32
ambulator_hypogeum_lumen_ponere (
    AmbulatorHypogeum* h,
              Pictrix* pictrix,
             Opifices* opifices,
                  b32  accensum,
                  f32  claritas)
{
    si (accensum && !h->luminis_tentatum)
    {
        h->luminis_tentatum = VERUM;
        h->lumen = harena_lumen_creare(h->piscina, pictrix, opifices);
        harena_descensus_picturam_illuminare(&h->apparatus.descensus,
            h->lumen);
        si (h->lumen)
        {
            /* si negat, umbrae tantum desunt */
            (vacuum)statua_pictrix_focos_praeparare(h->sp);
        }
    }
    si (!h->lumen)
    {
        redde FALSUM;
    }
    harena_lumen_mores_ponere(h->lumen, accensum, claritas);
    redde accensum;
}

vacuum
ambulator_hypogeum_lumen_restituere (
    AmbulatorHypogeum* h)
{
    si (h)
    {
        harena_lumen_restituere(h->lumen);
    }
}

constans HarenaLuminisNumeri*
ambulator_hypogeum_luminis_numeri (
    constans AmbulatorHypogeum* h)
{
    redde h->lumen ? harena_lumen_numeri(h->lumen) : NIHIL;
}

b32
ambulator_hypogeum_pingere (
    AmbulatorHypogeum* h,
              Pictrix* pictrix,
        StatuaLocatae* index)
{
       HarenaMores visus = _visus(h);
    PiscinaNotatio nota;
               f32 pars  = h->pausa || h->arbor.patet ? 1.0f
                   : gradus_aequi_pars(
                   &h->aequi);
               i32 latitudo;
               i32 altitudo;
               i32 personae[PUGNA_ATHLETAE];
               b32 bene;
    ScaenaSermonisFenestella fenestella;

    pictrix_magnitudo(pictrix, &latitudo, &altitudo);
    personae[ZEPHYRUM]  = h->persona[ZEPHYRUM];
    personae[I]         = harena_descensus_persona(&h->descensus, I,
        h->persona[I]);
    harena_descensus_oculus(&h->apparatus.descensus, pars);
    bene = harena_pictura_pingere(h->apparatus.pictura, index, h->sp,
        &h->pugna, &h->prior, h->mores.pugna, &visus, personae, pars,
        latitudo, altitudo);
    si (   h->sermo && !h->pausa && !h->arbor.patet
        && harena_picturae_oculus(h->apparatus.pictura))
    {
        sermo_mercatoris_pingere(h->sermo, harena_picturae_oculus(
            h->apparatus.pictura), ZEPHYRUM, ZEPHYRUM, latitudo,
            altitudo, NIHIL);
    }
    nota                 = piscina_notare(h->piscina);
    h->scriptor.tabula   = h->scriptura;
    h->scriptor.piscina  = h->piscina;
    h->scriptor.tacet    = FALSUM;
    h->scriptor.pausa    = h->pausa;
    tabula_pixelorum_vacare(h->scriptura, ZEPHYRUM);
    si (!h->arbor.patet)
    {
        harena_descensus_voces_scribere(&h->apparatus.descensus,
            pictrix, &h->scriptor);
    }
    memset(&fenestella, ZEPHYRUM, magnitudo(fenestella));
    si (   harena_descensus_scaena_agitur(&h->descensus) && !h->pausa
        && !h->arbor.patet)
    {
        harena_scriptura_scaenam(&h->scriptor,
            &h->descensus.bellum->scaena, &fenestella);
    }
    alioquin
    {
        _scribere(h);
    }
    si (h->descensus.in_furto && !h->arbor.patet)
    {
        harena_furtum_scribere(h->apparatus.descensus.furtum,
            h->apparatus.pictura, &visus, &h->pugna, pictrix,
            &h->scriptor);
    }
    (vacuum)pictrix_tabulam_pingere(pictrix, h->scriptura, VERUM);
    harena_descensus_effigiem_pingere(&h->apparatus.descensus, pictrix,
        h->scriptura, &fenestella);
    piscina_reficere(h->piscina, nota);
    redde bene;
}

constans StatuaPictrixNumeri*
ambulator_hypogeum_numeri (
    constans AmbulatorHypogeum* h)
{
    redde harena_picturae_numeri(h->apparatus.pictura);
}

f32
ambulator_hypogeum_aqua (
    constans AmbulatorHypogeum* h)
{
    redde h->sonus.aqua;
}

constans HarenaDescensus*
ambulator_hypogeum_descensus (
    constans AmbulatorHypogeum* h)
{
    redde &h->descensus;
}

constans Pugna*
ambulator_hypogeum_pugna (
    constans AmbulatorHypogeum* h)
{
    redde &h->pugna;
}
