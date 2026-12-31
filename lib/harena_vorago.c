/* harena_vorago.c - vide harena_vorago.h */

#include "harena_vorago.h"
#include "harena_ludicrum.h"
#include "harena_vorago_sermones.h"
#include <math.h>
#include <string.h>

#define PRIMUM            4         /* solum primum */
#define GIGANTIS          3         /* sola gigantis: numquam */
#define ALTERNATIO        6         /* sola ab officina ad convivium */
#define LAPSUS_MINIMUS    0.35f     /* res a margine mensae */
#define ORA_MENSAE        0.12f     /* linteum circa foramen */
#define ULTRA_MURUM       0.35f     /* pars radii */

/* quantum foramen cum rebus crescat: proba apud automaton */
#define INCREMENTUM_MENSAE   0.8f
#define INCREMENTUM_CAMERAE  2.0f
#define RADIUS_MENSAE        0.52f
#define RADIUS_CAMERAE       0.6f
#define INCREMENTUM_LUDI     1.6f
#define VOLUMEN_LUDI         14.3f  /* summum: radius 2.75, ne
                                     * foramen mensam superet */
#define RADIUS_CELER         9.0f   /* clausura */

#define CAPSAE_MUROS      V         /* primae pugnae: solum et muri */
#define MORAE_MAXIMAE     CDXX
#define MORAE_ATRII       MCC       /* sine cibo: tamen patet */
#define SIGILLUM_PRIMUM   2166136261u

/* conclave ultimum, sine portis */
#define ATHLETAE_Z           2.6f
#define DESCENSUS_VIA        2.0f   /* in secunda */
#define DESCENSUS_ALTUS      1.4f
#define MORAE_SCALARUM       XXX    /* gradus antequam pateant */

/* latus octagoni aut quadri: n . p <= d intus */
nomen structura {
    f32 x;
    f32 z;
    f32 d;
} Latus;


/* ==================================================
 * Fines
 * ================================================== */

b32
harena_vorago_solum_est (
    s32 per_sola,
    s32 profunditas)
{
    redde per_sola > ZEPHYRUM && profunditas >= PRIMUM
        && (profunditas - PRIMUM) % per_sola == ZEPHYRUM
        && profunditas % GIGANTIS != ZEPHYRUM;
}

HarenaCameraGenus
harena_vorago_camerae_genus (
    s32 profunditas,
    b32 ludicra)
{
    si (ludicra)
    {
        s32 vices = profunditas / ALTERNATIO % III;

        redde vices == ZEPHYRUM ? HARENA_CAMERA_LUDI
            : vices == (s32)I ? HARENA_CAMERA_OFFICINAE
            : HARENA_CAMERA_CONVIVII;
    }
    redde profunditas > ZEPHYRUM && profunditas / ALTERNATIO % II
        ? HARENA_CAMERA_OFFICINAE : HARENA_CAMERA_CONVIVII;
}

interior i32
_latera (
      b32  mensae,
    Latus* latera)
{
    f32 a  = mensae ? HARENA_MENSAE_LONGA / HARENA_VORAGO_SCALA
        : HARENA_CAMERAE_LONGA;
    f32 c  = mensae ? HARENA_MENSAE_LATA / HARENA_VORAGO_SCALA
        : HARENA_CAMERAE_LATA;
    f32 s = HARENA_MENSAE_ANGULUS / HARENA_VORAGO_SCALA;
    i32 n = mensae ? VIII : IV;
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 u = k & I ? 1.0f : -1.0f;
        f32 w = k & II ? 1.0f : -1.0f;

        si (k < IV)
        {
            latera[k].x = k < II ? u : 0.0f;
            latera[k].z = k < II ? 0.0f : u;
            latera[k].d = k < II ? a : c;
            perge;
        }
        latera[k].x = u * 0.70710678f;
        latera[k].z = w * 0.70710678f;
        latera[k].d = (a + c - s) * 0.70710678f;
    }
    redde n;
}

/* foramen intra fines retinere */
interior vacuum
_retinere (
    Fauces* f,
       b32  mensae)
{
    Latus latera[VIII];
      f32 margo   = mensae ? f->radius + ORA_MENSAE
          : f->radius * ULTRA_MURUM;
      i32 n       = _latera(mensae, latera);
      i32 k;

    /* bis: ubi latera duo conveniunt prius alterum turbat */
    per (k = ZEPHYRUM; k < n * II; k++)
    {
        constans Latus* l = &latera[k % n];
                   f32  e = l->x * f->x + l->z * f->z - l->d + margo;

        si (e > 0.0f)
        {
            f->x -= l->x * e;
            f->z -= l->z * e;
        }
    }
}

/* foramen intra muros atrii */
interior vacuum
_in_atrio_retinere (
    Fauces* f)
{
    f32 a = HARENA_ATRII_LONGA - f->radius;
    f32 p = HARENA_ATRII_POSTICUM + f->radius;
    f32 q = HARENA_ATRII_ANTICUM - f->radius;

    f->x = f->x > a ? a : f->x < -a ? -a : f->x;
    f->z = f->z > q ? q : f->z < p ? p : f->z;
}


/* ==================================================
 * Initium
 * ================================================== */

interior b32
_scaenam_struere (
    HarenaVoragoScaena* s,
               Piscina* piscina,
                   b32  mensae)
{
    FaucesMores mores = fauces_mores_ordinarii();
          Latus latera[VIII];
            i32 n     = _latera(mensae, latera);
            i32 k;

    si (!harena_scaena_incipere(s, piscina))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        si (!harena_scaena_planum_addere(s, latera[k].x, latera[k].z,
            latera[k].d - (mensae ? LAPSUS_MINIMUS : 0.0f)))
        {
            redde FALSUM;
        }
    }
    si (!harena_scaena_componere(s))
    {
        redde FALSUM;
    }
    mores.radius_initialis  = mensae ? RADIUS_MENSAE : RADIUS_CAMERAE;
    mores.incrementum       = mensae ? INCREMENTUM_MENSAE
        : INCREMENTUM_CAMERAE;
    fauces_incipere(&s->fauces, &mores, 0.0f, mensae ? 0.0f
        : HARENA_CAMERAE_FORAMEN_X, mensae ? HARENA_MENSAE_LATA * 0.5f
        / HARENA_VORAGO_SCALA : HARENA_CAMERAE_FORAMEN_Z);
    redde VERUM;
}

b32
harena_vorago_incipere (
           HarenaVorago* v,
                  Pugna* p,
    constans PugnaMores* mores,
                    i64  semen,
                    s32  profunditas)
{
    i64 proprium = semen + (i64)(i32)profunditas * 7919u;

    harena_vorago_dimittere(v);
    v->piscina = piscina_generare_dynamicum("harena_vorago", M * M);
    si (!v->piscina)
    {
        redde FALSUM;
    }
    v->profunditas  = profunditas;
    v->semen        = proprium;
    v->genus        = harena_vorago_camerae_genus(profunditas,
        v->ludicra);
    v->mensa.numerus   = harena_vorago_mensam_instruere(v->mensa.res,
        v->genus, proprium);
    v->camera.numerus  = harena_vorago_cameram_instruere(v->camera.res,
        v->genus, proprium);
    si (   !_scaenam_struere(&v->mensa, v->piscina, VERUM)
        || !_scaenam_struere(&v->camera, v->piscina, FALSUM)
        || !harena_aula_parare(&v->aula, v->piscina, v->genus,
        proprium))
    {
        harena_vorago_dimittere(v);
        redde FALSUM;
    }
    si (v->genus == HARENA_CAMERA_LUDI)
    {
        v->in_atrio                        = VERUM;
        v->mensa.fauces.z                  = HARENA_ATRII_FORAMEN_Z;
        v->mensa.fauces.mores.incrementum  = INCREMENTUM_LUDI;
    }
    harena_scaena_pugnam_parare(p, mores, HARENA_CAMERAE_LONGA * 2.0f,
        HARENA_CAMERAE_LATA * 2.0f, proprium);
    harena_scaena_capsas_ponere(&v->camera, p);
    harena_scaena_creaturas_addere(&v->camera, p, mores);
    harena_voces_incipere(&v->voces, &v->memoria, proprium);
    fauces_aperire(&v->mensa.fauces);
    redde VERUM;
}

vacuum
harena_vorago_dimittere (
    HarenaVorago* v)
{
    SermonesMemoria memoria = v->memoria;
                b32 ludicra = v->ludicra;

    si (v->piscina)
    {
        piscina_destruere(v->piscina);
    }
    memset(v, ZEPHYRUM, magnitudo(*v));
    v->memoria = memoria;
    v->ludicra = ludicra;
}


/* ==================================================
 * Gradus
 * ================================================== */

interior vacuum
_phasis_ponere (
          HarenaVorago* v,
    HarenaVoragoPhasis  phasis)
{
    v->phasis    = phasis;
    v->gradus    = ZEPHYRUM;
    v->ieiunium  = ZEPHYRUM;
}

/* lusor @index ante scalas stat */
interior vacuum
_athletam_ponere (
    Pugna* p,
      i32  index)
{
    PugnaAthleta* a = &p->athletae[index];

    a->alienus  = FALSUM;
    a->x        = p->athletarum > I ? (index ? 1.2f : -1.2f) : 0.0f;
    a->y        = 0.0f;
    a->z        = ATHLETAE_Z;
    a->ante_x   = 0.0f;
    a->ante_z   = -1.0f;
}

/* lusor in conclave sine portis redit */
interior vacuum
_athletas_reddere (
           HarenaVorago* v,
                  Pugna* p,
    constans PugnaMores* mores)
{
    i32 k;

    harena_scaena_pugnam_parare(p, mores,
        HARENA_CONCLAVIS_LONGA * 2.0f, HARENA_CONCLAVIS_LATA * 2.0f,
        v->semen + I);
    p->pax = 0.0f;
    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        _athletam_ponere(p, k);
    }
}

/* restantne plures quam una in atrio? Una saepe orae innixa haeret:
 * postea devorabitur */
interior b32
_atrium_plenum (
    constans HarenaVorago* v,
           constans Pugna* p)
{
    StereometriaVector locus;
                   i32 restant = ZEPHYRUM;
                   i32 k;

    per (k = ZEPHYRUM; k < v->mensa.numerus; k++)
    {
        si (   !harena_ludicri_tignum(v->mensa.res[k].genus)
            && harena_scaena_petenda(&v->mensa, p, k, &locus)
            && harena_ludicri_in_atrio(locus.x, locus.z))
        {
            restant++;
        }
    }
    redde restant > I;
}

/* qui ludunt ad mensam sedent dum foramen in ea est */
interior vacuum
_sedentes_curare (
    constans HarenaVorago* v,
                    Pugna* p)
{
    i32 k;

    si (   v->genus != HARENA_CAMERA_LUDI
        || v->phasis > HARENA_VORAGO_TRANSITUS)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < v->camera.numerus; k++)
    {
        constans HarenaRes* r = &v->camera.res[k];
             PugnaCreatura* c;

        si (   v->camera.creaturae[k] == PUGNA_NEMO
            || r->z                   != HARENA_MENSAE_Z
            || (r->x != HARENA_SEDIS_X && r->x != -HARENA_SEDIS_X))
        {
            perge;
        }
        c           = &p->creaturae[v->camera.creaturae[k]];
        c->x        = r->x;
        c->y        = HARENA_SEDIS_ALTA;
        c->z        = r->z;
        c->vx       = 0.0f;
        c->vy       = 0.0f;
        c->vz       = 0.0f;
        c->ante_x   = r->x > 0.0f ? -1.0f : 1.0f;
        c->ante_z   = 0.0f;
        c->ducitur  = FALSUM;
    }
}

/* foramen ducitur: voluntatum summa, extra ludum nihil */
interior vacuum
_voces_curare (
                HarenaVorago* v,
              constans Pugna* p,
    constans HarenaDevoratio* d,
                         b32  in_mensa)
{
    HarenaVocesVisa visa;
 StereometriaVector locus;
                b32 in_aula = v->phasis >= HARENA_VORAGO_RECESSUS;

    memset(&visa, ZEPHYRUM, magnitudo(visa));
    visa.scaena     = in_aula ? &v->aula.scaena : &v->camera;
    visa.devoratae  = in_mensa ? v->mensa.res : visa.scaena->res;
    visa.devoratio  = d;
    visa.pugna      = p;
    visa.gigantes    = in_aula && !v->aula.gigas_devoratus
        ? &v->aula.gigantes : NIHIL;
    visa.cadunt       = v->aula.cadunt;
    visa.gigas_altus  = v->aula.mores.altitudo;
    visa.in_solo      = !in_mensa;
    visa.adsunt       = (v->genus == HARENA_CAMERA_OFFICINAE
        ? HARENA_QUANDO_OFFICINA : v->genus == HARENA_CAMERA_LUDI
        ? HARENA_QUANDO_LUDUS : HARENA_QUANDO_CONVIVIUM)
        | (in_aula ? HARENA_QUANDO_AULA : HARENA_QUANDO_CAMERA)
        | (in_mensa ? HARENA_QUANDO_MENSA : ZEPHYRUM);
    si (!harena_vorago_foramen(v, &locus, &visa.radius))
    {
        visa.radius = 0.0f;
    }
    visa.x = locus.x;
    visa.z = locus.z;
    harena_voces_gradi(&v->voces, &visa);
}

interior vacuum
_foramen_agere (
              HarenaVorago* v,
                     Pugna* p,
       constans PugnaMores* mores,
       constans GigasMores* gigantis,
    constans PugnaVoluntas* voluntates)
{
    HarenaDevoratio d;
                b32 parum = v->phasis == HARENA_VORAGO_MENSA
                    || v->phasis == HARENA_VORAGO_CAMERA
                    || v->phasis == HARENA_VORAGO_AULA;
                f32 scala     = 1.0f;
                f32 x         = 0.0f;
                f32 z         = 0.0f;
                b32 in_mensa  = FALSUM;
                i32 k;

    per (k = ZEPHYRUM; parum && k < p->athletarum; k++)
    {
        x += voluntates[k].x;
        z += voluntates[k].z;
    }
    si (   v->phasis == HARENA_VORAGO_MENSA
        || (v->phasis == HARENA_VORAGO_TRANSITUS
        && !fauces_clausae(&v->mensa.fauces)))
    {
        fauces_ducere(&v->mensa.fauces, x, z, PUGNA_DT);
        si (v->in_atrio)
        {
            _in_atrio_retinere(&v->mensa.fauces);
        }
        _retinere(&v->mensa.fauces, VERUM);
        harena_scaena_agere(&v->mensa, &d);
        si (   v->genus == HARENA_CAMERA_LUDI
            && v->mensa.fauces.volumen > VOLUMEN_LUDI)
        {
            v->mensa.fauces.volumen = VOLUMEN_LUDI;
        }
        scala     = HARENA_VORAGO_SCALA;
        in_mensa  = VERUM;
    }
    alioquin si (v->phasis < HARENA_VORAGO_RECESSUS)
    {
        hic_manens constans f32 CELLA[I][IV] =
            { { -HARENA_CAMERAE_LONGA,
            HARENA_CAMERAE_LONGA, -HARENA_CAMERAE_LATA,
            HARENA_CAMERAE_LATA } };

        fauces_ducere(&v->camera.fauces, x, z, PUGNA_DT);
        _retinere(&v->camera.fauces, FALSUM);
        harena_scaena_agere(&v->camera, &d);
        harena_scaena_creaturas_curare(&v->camera, p, CELLA, I);
    }
    alioquin
    {
        harena_aula_gradi(&v->aula, p, mores, gigantis, x, z, &d);
    }
    v->devorati  = d.numerus;
    v->nummi     = d.nummi;
    v->maxima    = d.maxima * scala;
    v->ieiunium  = d.numerus > ZEPHYRUM ? ZEPHYRUM : v->ieiunium;
    si (v->in_atrio)
    {
        v->in_atrio = v->ieiunium < MORAE_ATRII && _atrium_plenum(v, p);
        redde;                          /* secretum servatur */
    }
    v->apertio += v->genus == HARENA_CAMERA_LUDI ? I : ZEPHYRUM;
    _voces_curare(v, p, &d, in_mensa);
}

/* phasis proxima, si haec peracta est */
interior vacuum
_phasis_curare (
           HarenaVorago* v,
                  Pugna* p,
    constans PugnaMores* mores,
    constans GigasMores* gigantis)
{
    commutatio (v->phasis)
    {
        casus HARENA_VORAGO_MENSA:
            si (!v->mensa.reliquae)
            {
                v->mensa.fauces.mores.radii_celeritas = RADIUS_CELER;
                fauces_claudere(&v->mensa.fauces);
                _phasis_ponere(v, HARENA_VORAGO_TRANSITUS);
            }
            frange;
        casus HARENA_VORAGO_TRANSITUS:
            si (   fauces_clausae(&v->mensa.fauces)
                && v->gradus * II > HARENA_VORAGO_TRANSITUS_GRADUS)
            {
                fauces_aperire(&v->camera.fauces);
            }
            si (   v->camera.fauces.apertae
                && v->gradus >= HARENA_VORAGO_TRANSITUS_GRADUS)
            {
                _phasis_ponere(v, HARENA_VORAGO_CAMERA);
            }
            frange;
        casus HARENA_VORAGO_CAMERA:
            si (!v->camera.reliquae)
            {
                harena_aula_incipere(&v->aula, p, mores, gigantis,
                    &v->camera.fauces, v->semen);
                harena_voces_incipere(&v->voces, &v->memoria,
                    v->semen + I);
                _phasis_ponere(v, HARENA_VORAGO_RECESSUS);
            }
            frange;
        casus HARENA_VORAGO_RECESSUS:
            si (v->gradus >= HARENA_VORAGO_TRANSITUS_GRADUS)
            {
                _phasis_ponere(v, HARENA_VORAGO_AULA);
            }
            frange;
        casus HARENA_VORAGO_AULA:
            si (harena_aula_peracta(&v->aula))
            {
                v->aula.scaena.fauces.mores.radii_celeritas =
                    RADIUS_CELER;
                fauces_claudere(&v->aula.scaena.fauces);
                _phasis_ponere(v, HARENA_VORAGO_FINIS);
            }
            frange;
        casus HARENA_VORAGO_FINIS:
            si (v->gradus > HARENA_VORAGO_FINIS_GRADUS)
            {
                _athletas_reddere(v, p, mores);
                _phasis_ponere(v, HARENA_VORAGO_SCALAE);
            }
            frange;
        casus HARENA_VORAGO_SCALAE:
        ordinarius:
            frange;
    }
}

/* solitus lusus: athletae ipsi ambulant; qui aperto scalarum
 * appropinquat, ipse per gradus ducitur */
interior vacuum
_conclave_agere (
              HarenaVorago* v,
                     Pugna* p,
       constans PugnaMores* mores,
    constans PugnaVoluntas* voluntates)
{
    PugnaAthleta* a;
             i32  k;

    pugna_gradi(p, mores, voluntates, PUGNA_DT);
    per (k = ZEPHYRUM; !v->descendit && k < p->athletarum; k++)
    {
        a = &p->athletae[k];
        si (   v->gradus > MORAE_SCALARUM && a->in_solo
            && a->z < HARENA_SCALARUM_LONGA - HARENA_CONCLAVIS_LATA
            && a->x > -HARENA_SCALARUM_LATA
            && a->x < HARENA_SCALARUM_LATA)
        {
            v->descendit   = I;
            v->descendens  = k;
        }
    }
    si (!v->descendit)
    {
        redde;
    }
    a           = &p->athletae[v->descendens];
    a->alienus  = VERUM;
    a->x        *= 0.9f;
    a->z        -= DESCENSUS_VIA * PUGNA_DT;
    a->y        -= DESCENSUS_ALTUS * PUGNA_DT;
    a->vx       = 0.0f;
    a->vz       = -DESCENSUS_VIA;
    a->ante_x   = 0.0f;
    a->ante_z   = -1.0f;
    v->descendit++;
}

vacuum
harena_vorago_gradi (
              HarenaVorago* v,
                     Pugna* p,
       constans PugnaMores* mores,
       constans GigasMores* gigantis,
    constans PugnaVoluntas* voluntates)
{
    PugnaVoluntas nullae[PUGNA_ATHLETAE];
              i32 k;

    v->devorati  = ZEPHYRUM;
    v->nummi     = ZEPHYRUM;
    v->maxima    = 0.0f;
    v->gradus++;
    v->ieiunium++;
    si (v->phasis == HARENA_VORAGO_SCALAE)
    {
        _conclave_agere(v, p, mores, voluntates);
        redde;
    }

    memset(nullae, ZEPHYRUM, magnitudo(nullae));
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        harena_athletam_celare(&p->athletae[k]);
    }
    p->pax = 1.0f;
    si (v->phasis < HARENA_VORAGO_RECESSUS)
    {
        p->capsarum = CAPSAE_MUROS;
        harena_scaena_capsas_ponere(&v->camera, p);
    }
    alioquin
    {
        harena_aula_ante(&v->aula, p);
    }
    pugna_gradi(p, mores, nullae, PUGNA_DT);
    _sedentes_curare(v, p);
    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        p->athletae[k].prior_ictus   = voluntates[k].ictus;
        p->athletae[k].prior_saltus  = voluntates[k].saltus;
        p->athletae[k].prior_fuga    = voluntates[k].fuga;
    }
    _foramen_agere(v, p, mores, gigantis, voluntates);
    _phasis_curare(v, p, mores, gigantis);
}

b32
harena_vorago_persona (
    constans HarenaVorago* v)
{
    redde v->phasis == HARENA_VORAGO_SCALAE;
}

b32
harena_vorago_peractum (
    constans HarenaVorago* v)
{
    redde v->descendit > HARENA_SCALARUM_GRADUS;
}

vacuum
harena_vorago_socium_ponere (
           HarenaVorago* v,
                  Pugna* p,
    constans PugnaMores* mores,
                    b32  adest)
{
    si (adest && p->athletarum < II)
    {
        p->athletarum        = II;
        p->athletae[I].vita  = mores->vita;
        harena_athletam_celare(&p->athletae[I]);
        si (harena_vorago_persona(v))
        {
            _athletam_ponere(p, I);
        }
    }
    si (!adest)
    {
        p->athletarum = I;
    }
}


/* ==================================================
 * Quae videntur
 * ================================================== */

b32
harena_vorago_foramen (
    constans HarenaVorago* v,
       StereometriaVector* locus,
                      f32* radius)
{
                b32  mensae = !fauces_clausae(&v->mensa.fauces);
    constans Fauces* f = mensae ? &v->mensa.fauces
        : v->phasis < HARENA_VORAGO_RECESSUS ? &v->camera.fauces
        : &v->aula.scaena.fauces;
             f32 scala = mensae ? HARENA_VORAGO_SCALA : 1.0f;

    *locus = stereometria_vector(f->x * scala, 0.0f, f->z * scala);
    si (mensae)
    {
        locus->x += HARENA_MENSAE_X;
        locus->y = HARENA_MENSAE_ALTA;
        locus->z += HARENA_MENSAE_Z;
    }
    *radius = f->radius * scala;
    redde !fauces_clausae(f);
}

b32
harena_vorago_rei_situs (
          constans HarenaVorago* v,
    constans HarenaVoragoScaena* s,
                            i32  res,
                   CorporaSitus* situs)
{
    si (!corpora_vivit(s->mundus, s->corpora[res]))
    {
        redde FALSUM;
    }
    *situs = corpora_situs(s->mundus, s->corpora[res]);
    si (s == &v->mensa)
    {
        situs->positio = stereometria_addere(stereometria_scalare(
            situs->positio, HARENA_VORAGO_SCALA), stereometria_vector(
            HARENA_MENSAE_X, HARENA_MENSAE_ALTA, HARENA_MENSAE_Z));
    }
    redde VERUM;
}

PugnaVoluntas
harena_vorago_automaton (
    constans HarenaVorago* v,
           constans Pugna* p,
                      i32  athleta)
{
    constans HarenaVoragoScaena* s = v->phasis == HARENA_VORAGO_MENSA
        ? &v->mensa : &v->camera;
                  PugnaVoluntas voluntas;
             StereometriaVector meta;

    memset(&voluntas, ZEPHYRUM, magnitudo(voluntas));
    si (v->phasis == HARENA_VORAGO_SCALAE)
    {
        constans PugnaAthleta* a = &p->athletae[athleta];

        /* ad axem portae, deinde recta */
        voluntas.x  = -a->x;
        voluntas.x  = voluntas.x > 1.0f ? 1.0f : voluntas.x < -1.0f
            ? -1.0f : voluntas.x;
        voluntas.z  = a->x > 0.8f || a->x < -0.8f ? 0.0f : -0.8f;
        redde voluntas;
    }
    si (athleta > ZEPHYRUM)
    {
        redde voluntas;
    }
    si (v->phasis == HARENA_VORAGO_AULA)
    {
        redde harena_aula_automaton(&v->aula, p, v->ieiunium);
    }
    si (   (v->phasis != HARENA_VORAGO_MENSA
        && v->phasis != HARENA_VORAGO_CAMERA)
        || !harena_scaena_proximam_quaerere(s, p, v->ieiunium
        / MORAE_MAXIMAE % IV, v->in_atrio, &meta))
    {
        redde voluntas;
    }
    redde harena_scaena_petere(s, meta.x, meta.z, v->ieiunium);
}

i32
harena_vorago_signatura (
    constans HarenaVorago* v)
{
    i32 summa = SIGILLUM_PRIMUM;

    summa = harena_scaena_miscere(summa, &v->mensa);
    summa = harena_scaena_miscere(summa, &v->camera);
    summa = harena_scaena_miscere(summa, &v->aula.scaena);
    redde (summa ^ v->gradus ^ (v->apertio << XX) ^ ((i32)v->phasis
        << XVI)) * 16777619u;
}
