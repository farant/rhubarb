/* ambulator_nexus_pugna.c - vide ambulator_nexus_pugna.h */

#include "ambulator_nexus_pugna.h"
#include "ambulator_cursus.h"
#include "ambulator_optiones.h"
#include "ambulator_nexus_servata.h"
#include "ambulator_nexus_scidulae.h"
#include "ambulator_nexus_stelae.h"
#include "ambulator_nexus_tactus.h"
#include "harena_elementa_pictura.h"
#include "harena_iactus_pictura.h"
#include <stddef.h>
#include <string.h>

#define GIGANTIS_STATUA     "statuae/mossy-golem.glb"
#define GIGANTIS_SAXUM      "statuae/golem-boulder.glb"
#define GIGANTIS_AUDITUS    45.0f

hic_manens constans OptioLudi OPTIONES[] = {
    { "-pugna", OPTIO_LONGUS,
      offsetof(OptionesPugnae, pugna),
      "0", "1", NIHIL, "0/1",
      "slimes and fighting" }
};

OptionesPars
ambulator_nexus_pugna_optiones (
    OptionesPugnae* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->pugna      = -I;
    pars.titulus  = "Fighting";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

vacuum
ambulator_nexus_pugna_telum_solvere (
    Cursus* cursus)
{
    cursus->iactus_bulla     = FALSUM;
    cursus->iactus_clavis    = FALSUM;
    cursus->adductus_bulla   = FALSUM;
    cursus->adductus_clavis  = FALSUM;
}

b32
ambulator_nexus_pugna_bulla_ictus_valet (
    constans Cursus* cursus)
{
    redde cursus->pugna_valet || cursus->castra.valet
        || cursus->stelae.valet;
}

vacuum
ambulator_nexus_pugna_ferire (
    Cursus* cursus)
{
    s32  plena  = cursus->constitutio.pugna.vita;
    s32* vita  = cursus->pugna_valet
        ? &cursus->pugna.pugna.athletae[ZEPHYRUM].vita : NIHIL;
    b32 emptum;

    si (   ambulator_vehitur(cursus)
        || !ambulator_castra_emere(&cursus->castra,
            &cursus->possessiones.peculium,
        &cursus->constitutio.mercium.peculium, vita, plena, &emptum))
    {
        si (ambulator_nexus_stelae_aperire(cursus))
        {
            redde;
        }
        si (cursus->pugna_valet)
        {
            ambulator_pugna_ferire(&cursus->pugna);
        }
        redde;
    }
    si (emptum)
    {
        ambulator_nexus_servata_condere(cursus);
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
}

b32
ambulator_nexus_pugna_telum_licet (
    constans Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;

    redde cursus->pugna_valet && ambulator_in_terra(cursus)
        && !mundus_latus_intus(m)
        && m->iactor.tormentum.status == TORMENTUM_QUIES;
}

vacuum
ambulator_nexus_pugna_telum_commutare (
    Cursus* cursus)
{
    si (!ambulator_nexus_pugna_telum_licet(cursus))
    {
        redde;
    }
    ambulator_visor_commutare(&cursus->visor);
    ambulator_nexus_pugna_telum_solvere(cursus);
    ambulator_pingendum_ponere(&cursus->ambulator);
}

/* telum in manu idem sub caelo et sub terra est: arbor artium id tenet
 * et cum ea servatur */
interior vacuum
_telum_sequi (
    Cursus* cursus)
{
    telum_mutare(&cursus->visor.manus,
        (Telum)cursus->possessiones.artes.tela[ZEPHYRUM]);
}

interior vacuum
_telum_aliud (
    Cursus* cursus,
       b32  prius)
{
    artes_telum_mutare(&cursus->possessiones.artes, ZEPHYRUM, prius);
    _telum_sequi(cursus);
    ambulator_nexus_servata_condere(cursus);
    ambulator_pingendum_ponere(&cursus->ambulator);
}

i32
ambulator_nexus_pugna_bullas_teli (
                     Cursus* cursus,
    constans ModeramenLectio* lectio,
                        i32  bullae,
                        i32  pressae)
{
    i32 aliae = bullae & (BITUM(SUPERA) | BITUM(UMERUS_SINISTER)
        | BITUM(UMERUS_DEXTER) | BITUM(CRUX_SINISTRA)
        | BITUM(CRUX_DEXTRA));
    i32 fructus = bullae ^ aliae;

    si (pressae & BITUM(SUPERA))
    {
        ambulator_nexus_pugna_telum_commutare(cursus);
    }
    si (pressae & (BITUM(UMERUS_SINISTER) | BITUM(UMERUS_DEXTER)))
    {
        _telum_aliud(cursus,
            (pressae & BITUM(UMERUS_SINISTER)) != ZEPHYRUM);
    }
    fructus |= (aliae & BITUM(CRUX_SINISTRA)) ? BITUM(UMERUS_SINISTER)
        : ZEPHYRUM;
    fructus |= (aliae & BITUM(CRUX_DEXTRA)) ? BITUM(UMERUS_DEXTER)
        : ZEPHYRUM;
    cursus->iactus_bulla    = FALSUM;
    cursus->adductus_bulla  = FALSUM;
    si (   cursus->visor.promptum
        && ambulator_nexus_pugna_telum_licet(cursus))
    {
        cursus->iactus_bulla    = (bullae & BITUM(TRAHENS_DEXTER))
            != ZEPHYRUM;
        cursus->adductus_bulla  = (bullae & BITUM(TRAHENS_SINISTER))
            != ZEPHYRUM;
        fructus ^= fructus & BITUM(TRAHENS_DEXTER);
        si (   !cursus->iactus_bulla && !cursus->adductus_bulla
            && !cursus->tactus.iacit
            && ambulator_visor_currit(lectio->sinister_x,
                lectio->sinister_y))
        {
            fructus |= BITUM(TRAHENS_DEXTER);
        }
    }
    redde fructus;
}

b32
ambulator_nexus_pugna_clavem_teli (
     Cursus* cursus,
    Eventus* e)
{
    b32 pressa = e->genus == EVENTUS_CLAVIS_DEPRESSUS;
    b32 nova   = pressa
        && e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA;

    si (e->genus == EVENTUS_DEFOCUS)
    {
        ambulator_nexus_pugna_telum_solvere(cursus);
        redde FALSUM;
    }
    si (   !cursus->pugna_valet || !ambulator_in_terra(cursus)
        || mundus_latus_intus(&cursus->ambulator.latus)
        || (!pressa && e->genus != EVENTUS_CLAVIS_LIBERATUS)
        || (pressa && (e->datum.clavis.modificantes
               & (MOD_SUPER | MOD_IMPERIUM | MOD_ALT))))
    {
        redde FALSUM;
    }
    commutatio (e->datum.clavis.runa)
    {
        casus 'q':
        casus 'Q':
            si (nova)
            {
                ambulator_nexus_pugna_telum_commutare(cursus);
            }
            redde VERUM;
        casus 'c':
        casus 'C':
            si (nova && !cursus->visor.promptum)
            {
                ambulator_nexus_pugna_telum_commutare(cursus);
            }
            cursus->iactus_clavis = pressa;
            redde VERUM;
        casus 'z':
        casus 'Z':
            cursus->adductus_clavis = pressa;
            redde VERUM;
        casus ',':
        casus '.':
            si (nova)
            {
                _telum_aliud(cursus, e->datum.clavis.runa == ',');
            }
            redde VERUM;
        casus 'h':
        casus 'H':
            e->datum.clavis.runa = 'c';
            redde FALSUM;
        ordinarius:
            redde FALSUM;
    }
}

b32
ambulator_nexus_pugna_clavem (
              Cursus* cursus,
    constans Eventus* e)
{
    constans MundusLatusMontatio* m     = &cursus->ambulator.latus;
                             i32  runa;

    si (   !ambulator_nexus_pugna_bulla_ictus_valet(cursus)
        || mundus_latus_intus(m)
        || e->genus != EVENTUS_CLAVIS_DEPRESSUS
        || (e->datum.clavis.modificantes
            & (MOD_SUPER | MOD_IMPERIUM | MOD_ALT)))
    {
        redde FALSUM;
    }
    runa = (i32)e->datum.clavis.runa;
    si (   runa != 'j' && runa != 'J'
        && ((runa != 'x' && runa != 'X') || m->lusor.corpus.scandit))
    {
        redde FALSUM;
    }
    si (e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA)
    {
        ambulator_nexus_pugna_ferire(cursus);
    }
    redde VERUM;
}

/* limaces in campis apertis habitant: non in aqua, silva, saxeto,
 * clivo arduo, nec ubi castellum stat */
interior b32
_locus_limacibus_aptus (
    vacuum* contextus,
       f32  x,
       f32  z)
{
           constans Cursus* cursus  = (constans Cursus*)contextus;
    constans TerrenumRegio* r       = &cursus->regio_limacum;

    redde terrenum_altitudo(r, x, z)
            > terrenum_aqua_loci(r, x, z) + 0.4f
        && terrenum_silva(r, x, z) < 0.45f
        && terrenum_saxetum(r, x, z) < 0.4f
        && terrenum_clivus(r, x, z) < 0.35f
        && terrenum_formae_pondus(r, x, z) <= 0.0f;
}

/* gigas sub rupibus, ubi nihil aliud est (ambulator_gigas.h) */
interior b32
_locus_giganti_aptus (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    constans Cursus* cursus = (constans Cursus*)contextus;

    redde ambulator_gigantis_locus_aptus(&cursus->regio_limacum, x, z);
}

/* gigas in picturam et sonum; novus picturam denuo incipit */
interior vacuum
_gigantis_gradum_ornare (
            Cursus* cursus,
    constans Pugna* pugna)
{
           constans Gigas* g = &cursus->pugna.gigas.gigas;
    constans PugnaAthleta* p = &pugna->athletae[ZEPHYRUM];
                      i32  id;

    si (!g->adest || !cursus->gigantis_pictura)
    {
        redde;
    }
    id = pugna->creaturae[g->index].id;
    si (id != cursus->gigantis_id)
    {
        gigas_picturam_incipere(cursus->gigantis_pictura, g, pugna);
        cursus->gigantis_id = id;
    }
    gigas_picturam_gradui(cursus->gigantis_pictura, g, pugna,
        &cursus->pugna.gigas.mores);
    ambulator_pugna_picturam_gigantis(cursus->pugnae_pictura, g,
        cursus->pugna.gigas.mores.moles);
    si (cursus->pugnae_sonant)
    {
        gigas_sonum_gradui(&cursus->gigantis_soni, &cursus->sonus, g,
            p->x, p->z, ambulator_gigantis_spatium(
                &cursus->pugna.gigas, GIGANTIS_AUDITUS));
    }
}

/* quod artes ictuum hoc gradu fecerunt: frusta */
interior vacuum
_ictus_ornare (
    Cursus* cursus)
{
    i32 k;

    per (k = ZEPHYRUM; k < cursus->ictus.eventuum; k++)
    {
        constans PugnaIctusEventus* e = &cursus->ictus.eventus[k];

        commutatio (e->genus)
        {
            casus PUGNA_ICTUS_EVENTUS_FALX_SECAT:
            casus PUGNA_ICTUS_EVENTUS_FALX_FRANGITUR:
                ambulator_pugna_picturam_spargere(
                    cursus->pugnae_pictura,
                    AMBULATOR_FRUSTUM_SCINTILLAE, e->x, e->y, e->z,
                    VIII, 5.0f, 0.18f, 0.35f);
                frange;
            casus PUGNA_ICTUS_EVENTUS_GYRUS:
                ambulator_pugna_picturam_spargere(
                    cursus->pugnae_pictura, AMBULATOR_FRUSTUM_PULVERIS,
                    e->x, e->y + 0.2f, e->z, XII, 6.0f, 0.4f, 0.4f);
                frange;
            casus PUGNA_ICTUS_EVENTUS_ANULUS:
                ambulator_pugna_picturam_spargere(
                    cursus->pugnae_pictura, AMBULATOR_FRUSTUM_GLACIEI,
                    e->x, e->y + 0.3f, e->z, XXIV, 9.0f, 0.24f, 0.5f);
                frange;
            casus PUGNA_ICTUS_EVENTUS_TONITRUS:
                ambulator_pugna_picturam_spargere(
                    cursus->pugnae_pictura, AMBULATOR_FRUSTUM_FULGORIS,
                    e->x, e->y + 0.5f, e->z, XXIV, 10.0f, 0.24f, 0.4f);
                frange;
            casus PUGNA_ICTUS_EVENTUS_FALX:
            ordinarius:
                frange;
        }
    }
}

interior vacuum
_pugnae_gradum_ornare (
            vacuum* contextus,
    constans Pugna* pugna)
{
    Cursus* cursus = (Cursus*)contextus;

    experientia_victos_numerare(pugna, cursus->artium.victi);
    ambulator_nexus_scidulae_gradui(cursus, pugna);
    ambulator_pugna_picturam_gradui(cursus->pugnae_pictura, pugna);
    si (cursus->pugnae_sonant)
    {
        ambulator_pugna_sonum_gradui(&cursus->pugnae_soni,
            &cursus->sonus, pugna);
        si (cursus->pugna.praeda.capti > ZEPHYRUM)
        {
            ambulator_pugna_nummum_sonare(&cursus->pugnae_soni,
                &cursus->sonus);
        }
    }
    _gigantis_gradum_ornare(cursus, pugna);
    ambulator_visor_picturam_gradui(cursus->visoris_pictura,
        &cursus->visor, cursus->pugnae_pictura);
    _ictus_ornare(cursus);
    si (cursus->pugnae_sonant)
    {
        harena_ictus_sonare(&cursus->ictus, &cursus->visoris_soni);
        harena_iactus_sonare(&cursus->visor.iactus,
            &cursus->visoris_soni);
        harena_elementa_sonare(&cursus->visor.elementa,
            &cursus->visoris_soni);
    }
}

/* in gradu pugnae ipso: quod lusor iacit */
interior vacuum
_telum_gradui (
                 vacuum* contextus,
                  Pugna* pugna,
    constans PugnaMores* mores)
{
                   Cursus* cursus = (Cursus*)contextus;
    AmbulatorVisorQuadrum  q;

    memset(&q, ZEPHYRUM, magnitudo(q));
    q.mores              = &cursus->constitutio.visor;
    q.iactuum            = &cursus->constitutio.iactuum;
    q.pugnae             = mores;
    q.modi[TELUM_GLANS]  = cursus->possessiones.artes.nodi[ZEPHYRUM];
    q.modi[TELUM_ARCUS]  = cursus->possessiones.artes.nodi[
        ARTES_ARCUS(ZEPHYRUM)];
    pugna_ictus_gradi(&cursus->ictus, pugna, mores,
        &cursus->visor.elementa.leges, PUGNA_DT);
    ambulator_visor_gradui(&cursus->visor, &q, pugna, PUGNA_DT);
}

vacuum
ambulator_nexus_pugna_gigantem_parare (
    Cursus* cursus)
{
    StatuaFructus gigas = ambulator_statuam_legere(cursus,
        GIGANTIS_STATUA);
    StatuaFructus saxum = ambulator_statuam_legere(cursus,
        GIGANTIS_SAXUM);

    cursus->gigantis_pictura = gigas_pictura_creare(cursus->piscina,
        &gigas, &saxum);
    cursus->gigantis_vita = -I;
}

vacuum
ambulator_nexus_pugna_asseclas_parare (
    Cursus* cursus)
{
    i32 k;

    cursus->asseclarum_pictura = (AsseclaePictura*)
        piscina_allocare_ordinatum(cursus->piscina,
            magnitudo(AsseclaePictura), VIII);
    si (   !cursus->asseclarum_pictura
        || !asseclae_picturam_struere(cursus->asseclarum_pictura,
               cursus->piscina)
        || !asseclae_effectus_struere(&cursus->asseclarum_effectus,
               cursus->piscina))
    {
        cursus->asseclarum_pictura = NIHIL;
        redde;
    }
    per (k = ZEPHYRUM; k < (i32)ASSECLAE_FORMAE; k++)
    {
        StatuaFructus f = ambulator_statuam_legere(cursus,
            asseclae_statuae_via((AsseclaForma)k));

        (vacuum)asseclae_picturam_vestire(cursus->asseclarum_pictura,
            cursus->piscina, (AsseclaForma)k, f.statua);
    }
}

vacuum
ambulator_nexus_pugna_incipere (
               Cursus* cursus,
    constans Optiones* optiones)
{
    ambulator_visor_incipere(&cursus->visor,
        &cursus->constitutio.iactuum);
    ambulator_pugna_incipere(&cursus->pugna, &cursus->constitutio.pugna,
        (i64)optiones->terrenum.semen);
    cursus->pugna.missilia     = _telum_gradui;
    cursus->pugna.post_gradum  = _pugnae_gradum_ornare;
    cursus->pugna.contextus    = cursus;
    cursus->gigantis_id        = ZEPHYRUM;
    cursus->gigantis_vita      = -I;
}

/* persona pugnare potest: in solo aut in aere, non in muro, aqua,
 * ictu longo, tormento, saltu iusso */
interior b32
_pugnare_licet (
    constans Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;
           constans MundusCorpus* c = &m->lusor.corpus;

    redde !c->scandit && !(c->emersio_restat > 0.0f)
        && !(c->ictus_restat > 0.0f)
        && c->status != MUNDUS_STATUS_NATAT
        && c->status != MUNDUS_STATUS_FLUITAT
        && m->iactor.tormentum.status == TORMENTUM_QUIES
        && !ambulator_unda_tenet(&cursus->unda)
        && !ambulator_aliger_tenet(&cursus->aliger)
        && !cursus->saltus_pendet;
}

/* vita gigantis vigilantis; mutata: tabella denuo pingenda */
interior b32
_lineam_gigantis_curare (
    Cursus* cursus)
{
    constans Gigas* g        = &cursus->pugna.gigas.gigas;
               s32  vita     = ambulator_gigas_vigilat(
                   &cursus->pugna.gigas) ? g->vita : -I;
               b32 apertus  = vita >= ZEPHYRUM && gigas_apertus(g);

    si (   vita    == cursus->gigantis_vita
        && apertus == cursus->gigantis_apertus)
    {
        redde FALSUM;
    }
    cursus->gigantis_vita     = vita;
    cursus->gigantis_apertus  = apertus;
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

vacuum
ambulator_nexus_pugna_auctus_ferre (
    Cursus* cursus)
{
    PugnaAthleta a;
    MundusAuctus m;

    memset(&a, ZEPHYRUM, magnitudo(a));
    peculium_augere(&cursus->possessiones.peculium,
        &cursus->constitutio.mercium.peculium, &a);
    m.cursus        = a.cursus_auctus;
    m.saltus        = a.saltus_auctus;
    m.saltus_aeris  = a.saltus_additi;
    m.ictus         = a.fugae_additae;
    mundus_corpus_augere(&cursus->ambulator.latus.lusor.corpus, &m);
}

/* glandes captae in peculium. Servantur cum nihil iam iacet aut
 * numerus evanuit, ne plagula ad singulas scribatur. Redde:
 * pingendum */
interior b32
_nummos_curare (
    Cursus* cursus,
       f32  secundae)
{
    s32 capti       = ambulator_praedam_tradere(&cursus->pugna.praeda);
    b32 conspicuum  = cursus->nummi_conspicui > 0.0f;

    si (capti > ZEPHYRUM)
    {
        peculium_nummos_addere(&cursus->possessiones.peculium, capti);
        cursus->nummi_conspicui  = NUMMI_CONSPICUI;
        cursus->nummi_servandi   = VERUM;
        ambulator_pingendum_ponere(&cursus->ambulator);
        redde VERUM;
    }
    si (   cursus->nummi_servandi
        && (!conspicuum || praeda_numerus(
               &cursus->pugna.praeda.praeda) == ZEPHYRUM))
    {
        cursus->nummi_servandi = FALSUM;
        ambulator_nexus_servata_condere(cursus);
    }
    si (!conspicuum)
    {
        redde FALSUM;
    }
    cursus->nummi_conspicui -= secundae;
    si (cursus->nummi_conspicui <= 0.0f)
    {
        ambulator_pingendum_ponere(&cursus->ambulator);
    }
    redde VERUM;
}

b32
ambulator_nexus_pugna_curare (
    Cursus* cursus,
       s64  ms)
{
       MundusLatusMontatio* m = &cursus->ambulator.latus;
    AmbulatorPugnaeQuadrum  q;
              PugnaAthleta* a = &cursus->pugna.pugna.athletae[ZEPHYRUM];
                       b32  agitur;
                       b32  corda;

    si (   !cursus->pugna_valet || !ambulator_in_terra(cursus)
        || mundus_latus_intus(m))
    {
        redde FALSUM;
    }
    peculium_augere(&cursus->possessiones.peculium,
        &cursus->constitutio.mercium.peculium, a);
    a->portata   = cursus->personae_portata;
    q.mores      = &cursus->constitutio.pugna;
    q.solum      = terrenum_tesserae_solum(cursus->terra.tesserae);
    q.aptus      = _locus_limacibus_aptus;
    q.contextus  = cursus;
    q.licet      = _pugnare_licet(cursus);
    q.secundae   = (f32)ms / 1000.0f;
    q.gigantis   = cursus->gigantis_pictura
        ? &cursus->constitutio.gigantis : NIHIL;
    q.gigantes        = &cursus->constitutio.gigantes;
    q.gigantis_aptus  = _locus_giganti_aptus;
    q.peculium        = &cursus->possessiones.peculium;
    q.celeritas       = MUNDUS_CELERITAS_CURSUS
        * (1.0f + m->lusor.corpus.auctus.cursus);
    q.praeda          = cursus->praeda_pingitur
        ? &cursus->constitutio.praeda : NIHIL;
    _telum_sequi(cursus);
    cursus->visor.tenet    = cursus->iactus_bulla
        || cursus->iactus_clavis;
    cursus->visor.tenet    = ambulator_nexus_tactus_telum(cursus,
        ambulator_nexus_pugna_telum_licet(cursus), q.secundae)
        || cursus->visor.tenet;
    cursus->visor.adducit  = cursus->adductus_bulla
        || cursus->adductus_clavis;
    cursus->visor.vehitur  = ambulator_unda_tenet(&cursus->unda)
        || ambulator_aliger_tenet(&cursus->aliger)
        || ambulator_scansio_tenet(&cursus->scansio);
    corda  = ambulator_visor_curare(&cursus->visor,
        &cursus->constitutio.visor, &m->lusor, &cursus->pugna.pugna,
        q.licet && cursus->veli_status == VELUM_NULLUM, q.secundae);
    cursus->ictus.lusores[ZEPHYRUM].modi =
        cursus->possessiones.artes.nodi[ARTES_ICTUS(ZEPHYRUM)];
    pugna_ictus_ante(&cursus->ictus, &cursus->pugna.pugna);
    corda = pugna_ictus_vivit(&cursus->ictus) || corda;
    si (corda)
    {
        ambulator_pingendum_ponere(&cursus->ambulator);
    }
    agitur       = ambulator_pugna_curare(&cursus->pugna, &m->lusor,
        &q) || corda;
    corda        = cursus->pugna.conspicua > 0.0f;
    si (   corda   != cursus->corda_picta
        || a->vita != cursus->cordum_pictorum)
    {
        cursus->corda_picta      = corda;
        cursus->cordum_pictorum  = a->vita;
        ambulator_pingendum_ponere(&cursus->ambulator);
        agitur = VERUM;
    }
    agitur = _nummos_curare(cursus, q.secundae) || agitur;
    redde _lineam_gigantis_curare(cursus) || agitur;
}

vacuum
ambulator_nexus_pugna_personam_ponere (
    Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;

    si (cursus->pugna_valet)
    {
        ambulator_pugna_pictura_personam_ponere(cursus->pugnae_pictura,
            m->persona, m->momenta_personae, m->momentorum_personae);
    }
}

vacuum
ambulator_nexus_pugna_vapores_addere (
              Cursus* cursus,
    StatuaPictrixLux* lux)
{
    constans StatuaVapor* v;
                     i32  k;

    si (!cursus->pugna_valet || cursus->vaporum_pugnae == ZEPHYRUM)
    {
        redde;
    }
    v = ambulator_pugna_pictura_vapores(cursus->pugnae_pictura);
    per (k = ZEPHYRUM; k < cursus->vaporum_pugnae
        && lux->vaporum < ASPERGO_MAXIMA; k++)
    {
        cursus->vapores[lux->vaporum++] = v[k];
    }
    cursus->vapores_omissi  = cursus->vaporum_pugnae - k;
    lux->vapores            = cursus->vapores;
}

f32
ambulator_nexus_pugna_recessus (
    constans Cursus* cursus)
{
    redde cursus->pugna_valet && ambulator_in_terra(cursus)
        ? ambulator_gigantis_recessus(&cursus->pugna.gigas) : 0.0f;
}

vacuum
ambulator_nexus_pugna_suspicere (
    constans Cursus* cursus,
       StatuaOculus* oculus)
{
    oculus->inclinatio -= cursus->constitutio.gigantes.suspectus
        * ambulator_nexus_pugna_recessus(cursus)
        * (1.0f - cursus->visor.via);
}

b32
ambulator_nexus_pugna_victoriam_curare (
    Cursus* cursus,
       b32  victus_prior,
       s64  ms)
{
    b32 patebat  = cursus->artium.experientia.restat > 0.0f;
    s32 prior    = experientia_gradus(&cursus->possessiones.artes);

    si (cursus->pugna.gigas.victus && !victus_prior)
    {
        cursus->artium.victi[EXPERIENTIA_GIGAS]++;
    }
    si (ambulator_artes_victos_curare(&cursus->artium,
        &cursus->possessiones.artes, &cursus->constitutio.artes,
        (f32)ms / 1000.0f))
    {
        ambulator_nexus_servata_condere(cursus);
    }
    si (   cursus->pugnae_sonant
        && experientia_gradus(&cursus->possessiones.artes) > prior)
    {
        ambulator_pugna_nummum_sonare(&cursus->pugnae_soni,
            &cursus->sonus);
    }
    si (patebat || cursus->artium.experientia.restat > 0.0f)
    {
        ambulator_pingendum_ponere(&cursus->ambulator);
    }
    redde cursus->artium.experientia.restat > 0.0f;
}
