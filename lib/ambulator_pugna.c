/* ambulator_pugna.c - vide ambulator_pugna.h */

#include "ambulator_pugna.h"
#include <math.h>
#include <string.h>

#define PI               3.14159265f
#define GRADUS_SUMMI     VI        /* per quadrum; ultra: ludus tardat */
#define NIDORUM_MORA     1.0f
#define NIDI_PROPE       16.0f     /* ab initio: non in ipsa persona */
#define NIDI_PROCUL      30.0f     /* postea: procul nascuntur */
#define NIDI_ULTIMI      62.0f
#define LIMAX_RELICTA    78.0f     /* ultra hanc tollitur */
#define NIDI_RADIUS      2.6f
#define LIMAX_RADIUS     0.5f
#define VISUS            9.0f
#define VISUS_FINIS      16.0f
#define VAGATIO          5.0f
#define FUGAE_SPATIUM    7.0f
#define FUGAE_GIGANTIS   14.0f     /* longius ferit */
#define GIGANTIS_VICINIA 25.0f     /* limacibus vetita */
#define IACENDI_TEMPUS   2.8f      /* cyclum surgendi continet */
#define TUTA_POST_CASUM  3.0f
#define PACIS_TEMPUS     7.0f
#define QUIES_CORDIUM    5.0f      /* sine certamine, deinde */
#define SANATIONIS_MORA  4.0f      /* cor unum per tot secundas */
#define CORDA_CONSPICUA  4.0f

vacuum
ambulator_pugna_incipere (
          AmbulatorPugna* a,
     constans PugnaMores* mores,
                     i64  semen)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    pugna_solum_incipere(&a->solum);
    pugna_in_terra_incipere(&a->pugna, mores, &a->solum.terra, I,
        semen);
    a->pugna.athletae[ZEPHYRUM].alienus  = VERUM;
    a->prior                             = a->pugna;
    nidi_incipere(&a->nidi, semen, NIHIL);
    ambulator_gigas_incipere(&a->gigas, semen);
    ambulator_asseclas_incipere(&a->asseclae);
    ambulator_praedam_incipere(&a->praeda, semen);
    sors_seminare(&a->sors, semen, ZEPHYRUM);
}

vacuum
ambulator_pugna_ferire (
    AmbulatorPugna* a)
{
    a->ictus = VERUM;
}

interior b32
_viva (
    constans PugnaCreatura* c)
{
    redde c->adest && c->motus != PUGNA_MORITUR;
}

interior f32
_distantia (
    f32 x,
    f32 z)
{
    redde (f32)sqrt((f64)(x * x + z * z));
}

/* limax quae personam videt intra @spatium */
interior b32
_petitur (
    constans AmbulatorPugna* a,
                        f32  spatium)
{
    constans PugnaAthleta* p = &a->pugna.athletae[ZEPHYRUM];
                      i32  k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &a->pugna.creaturae[k];

        si (   _viva(c) && c->vidit
            && _distantia(c->x - p->x, c->z - p->z) < spatium)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

b32
ambulator_pugna_pugnatur (
    constans AmbulatorPugna* a)
{
    redde ambulator_gigas_vigilat(&a->gigas)
        || _petitur(a, VISUS_FINIS);
}

i32
ambulator_pugna_limaces (
    constans AmbulatorPugna* a)
{
    i32 vivae = pugna_vivae(&a->pugna);

    redde a->gigas.gigas.adest && a->gigas.gigas.actus != GIGAS_MORITUR
        && vivae > ZEPHYRUM ? vivae - I : vivae;
}

/* hostis tam prope ut ictus aeris fuga brevis fiat */
interior b32
_fuga_brevis (
    constans AmbulatorPugna* a)
{
     constans PugnaAthleta* p = &a->pugna.athletae[ZEPHYRUM];
    constans PugnaCreatura* c = &a->pugna.creaturae[
        a->gigas.gigas.index];

    redde _petitur(a, FUGAE_SPATIUM)
        || (ambulator_gigas_vigilat(&a->gigas)
        && _distantia(c->x - p->x, c->z - p->z)
            < ambulator_gigantis_spatium(&a->gigas, FUGAE_GIGANTIS));
}


/* ==================================================
 * Nidi
 * ================================================== */

interior b32
_nidi_est (
          constans PugnaCreatura* c,
    constans AmbulatorNidusVivus* n)
{
    redde c->sedes_x == n->x && c->sedes_z == n->z;
}

/* limaces nimis remotas aut sine solo tollere; nidi sine limacibus:
 * vastati, nisi abitu vacui facti sunt */
interior vacuum
_nidos_purgare (
    AmbulatorPugna* a)
{
    constans PugnaAthleta* p = &a->pugna.athletae[ZEPHYRUM];
                      i32  k;
                      i32  n;

    per (n = ZEPHYRUM; n < AMBULATOR_PUGNAE_NIDI; n++)
    {
        AmbulatorNidusVivus* v         = &a->vivi[n];
                        i32  vivae     = ZEPHYRUM;
                        b32  relictus  = FALSUM;

        si (!v->adest)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
        {
            PugnaCreatura* c = &a->pugna.creaturae[k];

            si (!_viva(c) || !_nidi_est(c, v))
            {
                perge;
            }
            si (   _distantia(c->x - p->x, c->z - p->z) > LIMAX_RELICTA
                || !a->solum.terra.solum(a->solum.terra.contextus, c->x,
                       c->z, &c->solum))
            {
                c->adest = FALSUM;
                relictus = VERUM;
                perge;
            }
            vivae++;
        }
        si (vivae > ZEPHYRUM)
        {
            perge;
        }
        v->adest = FALSUM;
        si (!relictus)
        {
            nidi_vastare(&a->nidi, v->cella_x, v->cella_z);
        }
    }
}

/* Redde: quot limaces natae */
interior i32
_nidum_implere (
          AmbulatorPugna* a,
     constans PugnaMores* mores,
          constans Nidus* nidus,
     AmbulatorNidusVivus* vivus)
{
    i32 natae = ZEPHYRUM;
    i32 conatus;

    per (conatus = ZEPHYRUM; conatus < nidus->numerus * VI
        && natae < nidus->numerus; conatus++)
    {
        f32 angulus  = sors_f32(&a->sors) * 2.0f * PI;
        f32 radius   = sors_f32(&a->sors) * NIDI_RADIUS;
        f32 x        = nidus->x + radius * (f32)sin((f64)angulus);
        f32 z        = nidus->z + radius * (f32)cos((f64)angulus);
        i32 index;

        si (!pugna_solum_aptum(&a->solum, x, z, LIMAX_RADIUS, NIHIL))
        {
            perge;
        }
        index = pugna_creaturam_addere(&a->pugna, mores, PUGNA_LIMAX,
            1.0f, x, z);
        si (index == PUGNA_NEMO)
        {
            frange;
        }
        a->pugna.creaturae[index].visus        = VISUS;
        a->pugna.creaturae[index].visus_finis  = VISUS_FINIS;
        a->pugna.creaturae[index].vagatio      = VAGATIO;
        a->pugna.creaturae[index].sedes_x      = nidus->x;
        a->pugna.creaturae[index].sedes_z      = nidus->z;
        natae++;
    }
    si (natae > ZEPHYRUM)
    {
        vivus->adest    = VERUM;
        vivus->cella_x  = nidus->cella_x;
        vivus->cella_z  = nidus->cella_z;
        vivus->x        = nidus->x;
        vivus->z        = nidus->z;
    }
    redde natae;
}

/* gigas solus habitat */
interior b32
_giganti_vicinus (
    constans AmbulatorPugna* a,
                        f32  x,
                        f32  z)
{
    constans PugnaCreatura* c = &a->pugna.creaturae[
        a->gigas.gigas.index];

    redde a->gigas.gigas.adest
        && _distantia(c->x - x, c->z - z) < ambulator_gigantis_spatium(
            &a->gigas, GIGANTIS_VICINIA);
}

interior vacuum
_nidos_quaerere (
                      AmbulatorPugna* a,
     constans AmbulatorPugnaeQuadrum* q)
{
    constans PugnaAthleta* p       = &a->pugna.athletae[ZEPHYRUM];
                    Nidus  nidi[AMBULATOR_PUGNAE_NIDI];
                      i32  vivae   = ambulator_pugna_limaces(a);
                      i32  numerus;
                      i32  k;
                      i32  n;

    si (q->gigantis && q->gigantes)
    {
        AmbulatorGigantisLocus l;

        l.pugnae     = q->mores;
        l.gigantis   = &a->gigas.mores;
        l.gigantes   = q->gigantes;
        l.solum      = &a->solum;
        l.aptus      = q->gigantis_aptus;
        l.contextus  = q->contextus;
        l.propior    = a->quaesitum ? NIDI_PROCUL : NIDI_PROPE;
        l.ulterior   = NIDI_ULTIMI;
        l.relictus   = LIMAX_RELICTA;
        ambulator_gigas_quaerere(&a->gigas, &a->pugna, &l);
    }
    numerus = nidi_quaerere(&a->nidi, p->x, p->z, a->quaesitum
        ? NIDI_PROCUL : NIDI_PROPE, NIDI_ULTIMI, q->aptus, q->contextus,
        nidi, AMBULATOR_PUGNAE_NIDI);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        AmbulatorNidusVivus* liber = NIHIL;

        si (_giganti_vicinus(a, nidi[k].x, nidi[k].z))
        {
            perge;
        }
        per (n = ZEPHYRUM; n < AMBULATOR_PUGNAE_NIDI; n++)
        {
            AmbulatorNidusVivus* v = &a->vivi[n];

            si (!v->adest)
            {
                liber = v;
            }
            alioquin si (   v->cella_x == nidi[k].cella_x
                         && v->cella_z == nidi[k].cella_z)
            {
                frange;
            }
        }
        si (n < AMBULATOR_PUGNAE_NIDI || !liber)
        {
            perge;
        }
        si (vivae + nidi[k].numerus > AMBULATOR_PUGNAE_LIMACES)
        {
            frange;
        }
        vivae += _nidum_implere(a, q->mores, &nidi[k], liber);
    }
    a->quaesitum = VERUM;
}


/* ==================================================
 * Corpus
 * ================================================== */

/* corpus liberum in athletam */
interior vacuum
_corpus_legere (
              PugnaAthleta* p,
     constans MundusCorpus* c)
{
    f64 facies = (f64)(c->facies * PI / 180.0f);

    p->x        = c->x;
    p->y        = c->y;
    p->z        = c->z;
    p->ante_x   = (f32)sin(facies);
    p->ante_z   = (f32)cos(facies);
    p->in_solo  = !c->in_aere;
    p->vy       = c->celeritas_y;
}

interior f32
_inter (
    f32 a,
    f32 b,
    f32 pars)
{
    f32 d = b - a;

    redde d > 2.0f || d < -2.0f ? b : a + d * pars;
}

/* athletam in corpus: fertur dum pugna eum tenet */
interior vacuum
_corpus_scribere (
    AmbulatorPugna* a,
      MundusCorpus* c,
               f32  secundae)
{
    constans PugnaAthleta* p = &a->pugna.athletae[ZEPHYRUM];
    constans PugnaAthleta* b = &a->prior.athletae[ZEPHYRUM];

    si (p->actus != PUGNA_LIBER)
    {
        a->fert = VERUM;
        mundus_corpus_ferre(c, _inter(b->x, p->x, a->pars),
            _inter(b->y, p->y, a->pars), _inter(b->z, p->z, a->pars),
            (f32)atan2((f64)p->ante_x, (f64)p->ante_z) * 180.0f / PI,
            p->actus == PUGNA_CADIT ? MUNDUS_STATUS_CADIT
                : MUNDUS_STATUS_QUIES, secundae);
        redde;
    }
    si (!a->fert)
    {
        /* limax liberum paulum trudere potest */
        c->x = p->x;
        c->z = p->z;
        si (!c->in_aere)
        {
            c->y = p->y;
        }
        redde;
    }
    a->fert = FALSUM;
    mundus_corpus_dimittere(c);
    c->x             = p->x;
    c->y             = p->y;
    c->z             = p->z;
    c->tempus_aeris  = 0.0f;
    c->in_aere       = !p->in_solo;
    c->celeritas_y   = p->in_solo ? 0.0f : p->vy;
}

/* saltus catenam abrupit: corpus sua vi salit */
interior vacuum
_salire (
    AmbulatorPugna* a,
      MundusCorpus* c)
{
    PugnaAthleta* p = &a->pugna.athletae[ZEPHYRUM];

    p->in_solo  = VERUM;
    p->vy       = 0.0f;
    a->fert     = VERUM;
    _corpus_scribere(a, c, 0.0f);
    c->salire_vult  = VERUM;
}

/* saltus et ictus aeris in corpore petiti: pugnae fiunt si eius sunt */
interior vacuum
_petita_legere (
    AmbulatorPugna* a,
      MundusCorpus* c,
               b32  licet)
{
    b32 tenet = a->pugna.athletae[ZEPHYRUM].actus != PUGNA_LIBER;

    si (c->salire_vult && tenet)
    {
        a->saltus       = VERUM;
        c->salire_vult  = FALSUM;
    }
    si (   c->icere_vult
        && (tenet || (licet && !c->in_aere
            && _fuga_brevis(a))))
    {
        a->fuga        = VERUM;
        c->icere_vult  = FALSUM;
    }
    si (!licet && !tenet)
    {
        a->ictus = FALSUM;
    }
}


/* ==================================================
 * Gradus
 * ================================================== */

/* casus, surrectio, corda */
interior vacuum
_vitam_curare (
          AmbulatorPugna* a,
     constans PugnaMores* mores)
{
    PugnaAthleta* p = &a->pugna.athletae[ZEPHYRUM];

    si (p->actus == PUGNA_IACET)
    {
        a->pugna.pax = PACIS_TEMPUS;
        si (p->tempus >= IACENDI_TEMPUS)
        {
            pugna_athletam_erigere(&a->pugna, mores, ZEPHYRUM,
                TUTA_POST_CASUM);
        }
    }
    si (ambulator_pugna_pugnatur(a))
    {
        a->quies      = 0.0f;
        a->sanatio    = 0.0f;
        a->conspicua  = CORDA_CONSPICUA;
        redde;
    }
    a->quies      += PUGNA_DT;
    a->conspicua  = a->conspicua > PUGNA_DT ? a->conspicua - PUGNA_DT
        : 0.0f;
    si (p->vita >= mores->vita || p->vita <= ZEPHYRUM)
    {
        redde;
    }
    a->conspicua = CORDA_CONSPICUA;
    si (a->quies < QUIES_CORDIUM)
    {
        redde;
    }
    a->sanatio += PUGNA_DT;
    si (a->sanatio >= SANATIONIS_MORA)
    {
        a->sanatio = 0.0f;
        p->vita++;
    }
}

interior vacuum
_gradum_facere (
                      AmbulatorPugna* a,
                         MundusLusor* lusor,
     constans AmbulatorPugnaeQuadrum* q)
{
     PugnaAthleta* p = &a->pugna.athletae[ZEPHYRUM];
    PugnaVoluntas  v;
              i32  k;

    memset(&v, ZEPHYRUM, magnitudo(v));
    (vacuum)mundus_lusor_intentum(lusor, &v.x, &v.z);
    /* petitio bullam uno gradu premit; bulla adhuc pressa gradu
     * proximo solvitur et petitio exspectat */
    v.ictus    = a->ictus && !p->prior_ictus;
    v.saltus   = a->saltus && !p->prior_saltus;
    v.fuga     = a->fuga && !p->prior_fuga;
    a->ictus   = a->ictus && !v.ictus;
    a->saltus  = a->saltus && !v.saltus;
    a->fuga    = a->fuga && !v.fuga;
    si (p->actus == PUGNA_LIBER)
    {
        _corpus_legere(p, &lusor->corpus);
        si (!q->licet && p->tutum < II * PUGNA_DT)
        {
            /* natans aut scandens non laeditur */
            p->tutum = II * PUGNA_DT;
        }
    }
    a->prior = a->pugna;
    pugna_gradi(&a->pugna, q->mores, &v, PUGNA_DT);
    si (q->gigantis)
    {
        ambulator_gigas_gradui(&a->gigas, &a->pugna, q->mores,
            &a->gigas.mores, PUGNA_DT);
    }
    si (a->missilia)
    {
        a->missilia(a->contextus, &a->pugna, q->mores);
    }
    si (q->peculium)
    {
        ambulator_asseclas_gradui(&a->asseclae, q->peculium, &a->pugna,
            q->mores, q->celeritas, q->licet, PUGNA_DT);
    }
    /* post comites: quos ipsi vincunt eodem gradu spargunt */
    si (q->praeda)
    {
        ambulator_praedam_gradui(&a->praeda, q->praeda,
            q->gigantis ? &a->gigas : NIHIL, &a->pugna, PUGNA_DT);
    }
    _vitam_curare(a, q->mores);
    si (p->actus == PUGNA_LIBER)
    {
        b32 salit = FALSUM;

        per (k = ZEPHYRUM; k < a->pugna.eventuum; k++)
        {
            salit = salit
                || a->pugna.eventus[k].genus == PUGNA_EVENTUS_SALIT;
        }
        si (salit)
        {
            _salire(a, &lusor->corpus);
        }
        alioquin
        {
            _corpus_scribere(a, &lusor->corpus, 0.0f);
        }
    }
    si (a->post_gradum)
    {
        a->post_gradum(a->contextus, &a->pugna);
    }
}

b32
ambulator_pugna_curare (
                      AmbulatorPugna* a,
                         MundusLusor* lusor,
     constans AmbulatorPugnaeQuadrum* q)
{
    f32 secundae  = q->secundae;
    i32 gradus    = ZEPHYRUM;
    b32 movetur;

    a->solum.solum = q->solum;
    si (!q->solum || !lusor->positum || !(secundae > 0.0f))
    {
        redde FALSUM;
    }
    a->licuit = q->licet;
    si (q->gigantis && q->gigantes)
    {
        ambulator_gigantis_mores_ponere(&a->gigas, q->gigantis,
            q->gigantes);
    }
    movetur = ambulator_gigantis_oculum_gradui(&a->gigas,
        secundae);
    _petita_legere(a, &lusor->corpus, q->licet);
    nidi_gradi(&a->nidi, secundae);
    ambulator_gigas_tempus(&a->gigas, secundae);
    a->nidorum_mora -= secundae;
    si (a->nidorum_mora <= 0.0f)
    {
        a->nidorum_mora = NIDORUM_MORA;
        si (a->pugna.athletae[ZEPHYRUM].actus == PUGNA_LIBER)
        {
            _corpus_legere(&a->pugna.athletae[ZEPHYRUM],
                &lusor->corpus);
        }
        _nidos_purgare(a);
        _nidos_quaerere(a, q);
    }
    a->residuum += secundae;
    dum (a->residuum >= PUGNA_DT && gradus < GRADUS_SUMMI)
    {
        a->residuum -= PUGNA_DT;
        gradus++;
        _gradum_facere(a, lusor, q);
    }
    si (a->residuum >= PUGNA_DT)
    {
        a->residuum = 0.0f;
    }
    a->pars = a->residuum / PUGNA_DT;
    si (a->pugna.athletae[ZEPHYRUM].actus != PUGNA_LIBER)
    {
        _corpus_scribere(a, &lusor->corpus, secundae);
    }
    redde a->fert || a->conspicua > 0.0f
        || movetur || ambulator_gigas_agitur(&a->gigas)
        || a->asseclae.asseclae.numerus > ZEPHYRUM
        || praeda_numerus(&a->praeda.praeda) > ZEPHYRUM
        || ambulator_pugna_limaces(a) > ZEPHYRUM;
}

vacuum
ambulator_pugna_corda_implere (
          AmbulatorPugna* a,
     constans PugnaMores* mores)
{
    PugnaAthleta* p = &a->pugna.athletae[ZEPHYRUM];

    si (   p->actus == PUGNA_IACET || p->vita <= ZEPHYRUM
        || p->vita  >= mores->vita)
    {
        redde;
    }
    p->vita       = mores->vita;
    a->sanatio    = 0.0f;
    a->conspicua  = CORDA_CONSPICUA;
}

vacuum
ambulator_pugna_purgare (
    AmbulatorPugna* a,
       MundusLusor* lusor)
{
    PugnaAthleta* p = &a->pugna.athletae[ZEPHYRUM];
             i32  k;

    ambulator_gigas_purgare(&a->gigas, &a->pugna);
    ambulator_asseclas_incipere(&a->asseclae);
    ambulator_praedam_purgare(&a->praeda);
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        a->pugna.creaturae[k].adest = FALSUM;
    }
    per (k = ZEPHYRUM; k < PUGNA_DONA; k++)
    {
        a->pugna.dona[k].adest = FALSUM;
    }
    per (k = ZEPHYRUM; k < AMBULATOR_PUGNAE_NIDI; k++)
    {
        a->vivi[k].adest = FALSUM;
    }
    si (a->fert)
    {
        mundus_corpus_dimittere(&lusor->corpus);
        a->fert = FALSUM;
    }
    p->actus         = PUGNA_LIBER;
    p->tempus        = 0.0f;
    p->gelu          = 0.0f;
    a->ictus         = FALSUM;
    a->saltus        = FALSUM;
    a->fuga          = FALSUM;
    a->quaesitum     = FALSUM;
    a->nidorum_mora  = 0.0f;
    a->conspicua     = 0.0f;
    a->prior         = a->pugna;
}
