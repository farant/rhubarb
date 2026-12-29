/* harena_vorago.c - vide harena_vorago.h */

#include "harena_vorago.h"
#include "harena_saltus.h"
#include <math.h>
#include <string.h>

#define PRIMUM            4         /* solum primum */
#define GIGANTIS          3         /* sola gigantis: numquam */
#define GRAVITAS          16.0f
#define VOLUTATIO         0.02f
#define GRADUS_QUIETIS    M
#define MURI_ALTI         12.0f     /* nihil evadit */
#define MURI_CRASSI       4.0f
#define LAPSUS_MINIMUS    0.35f     /* res a margine mensae */
#define ORA_MENSAE        0.12f     /* linteum circa foramen */
#define ULTRA_MURUM       0.35f     /* pars radii */

/* quantum foramen cum rebus crescat: proba apud automaton */
#define INCREMENTUM_MENSAE   0.8f
#define INCREMENTUM_CAMERAE  2.0f
#define RADIUS_MENSAE        0.52f
#define RADIUS_CAMERAE       0.6f
#define RADIUS_CELER         9.0f   /* clausura */

#define CAPSAE_MUROS      V         /* primae pugnae: solum et muri */
#define BESTIAE_RADIUS    0.42f
#define BESTIAE_ALTITUDO  0.95f
#define VAGATIO           1.3f
#define TIMOR             2.4f      /* ultra oram foraminis */
#define ABSENTIA          (-60.0f)

#define LAXITAS           1.12f     /* automaton: vide vorago_dux.c */
#define MORAE_CIRCUM      CLXXX
#define MORAE_MAXIMAE     CDXX
#define FACTOR_SIGILLI    16777619u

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


/* ==================================================
 * Mundi
 * ================================================== */

interior b32
_rem_addere (
    HarenaVoragoScaena* s,
                   i32  k)
{
         constans HarenaRes* r        = &s->res[k];
    constans HarenaResForma* f        = harena_res_forma(r->genus);
             CorporaMateria  materia  = corpora_materia_ordinaria();
               CorporaSitus  situs;
                        i32  j;

    si (!f)
    {
        redde VERUM;              /* creatura */
    }
    situs.positio = stereometria_vector(r->x, r->y, r->z);
    situs.versio = r->versio;
    s->corpora[k] = corpora_addere(s->mundus, CORPORA_MOBILE, &situs);
    materia.densitas = f->densitas;
    materia.volutatio = VOLUTATIO;
    per (j = ZEPHYRUM; j < f->partium; j++)
    {
        CorporaConvexum convexum;
           CorporaForma forma;

        si (harena_res_solidum(&f->partes[j], &convexum)
            != CORPORA_CONVEXUM_BONUM)
        {
            redde FALSUM;
        }
        forma = corpora_forma_convexum(&convexum);
        si (!corpora_formam_addere(s->mundus, s->corpora[k], &forma,
            NIHIL, &materia))
        {
            redde FALSUM;
        }
    }
    s->cibi[k].corpus    = s->corpora[k];
    s->cibi[k].volumen   = corpora_moles(s->mundus, s->corpora[k]).moles
        / f->densitas;
    s->cibi[k].extensio  = harena_res_extensio(r->genus);
    redde VERUM;
}

/* muri fixi circum, alti: nihil evadit. Non videntur */
interior b32
_muros_addere (
    HarenaVoragoScaena* s,
                   b32  mensae)
{
    Latus latera[VIII];
      i32 n = _latera(mensae, latera);
      i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
             CorporaConvexum  convexum;
                CorporaForma  forma;
                CorporaSitus  situs;
            CorporaManubrium  corpus;
              constans Latus* l = &latera[k];
          StereometriaVector  puncta[VIII];
                         f32  d = l->d - (mensae ? LAPSUS_MINIMUS
                             : 0.0f);
                         i32 j;

        per (j = ZEPHYRUM; j < VIII; j++)
        {
            f32 u = j & I ? 30.0f : -30.0f;
            f32 w = j & II ? d + MURI_CRASSI : d;

            puncta[j] = stereometria_vector(l->x * w - l->z * u,
                j & IV ? MURI_ALTI : -0.2f, l->z * w + l->x * u);
        }
        si (corpora_convexum_struere(puncta, VIII, &convexum)
            != CORPORA_CONVEXUM_BONUM)
        {
            redde FALSUM;
        }
        situs   = corpora_situs_identitas();
        corpus  = corpora_addere(s->mundus, CORPORA_FIXUM, &situs);
        forma   = corpora_forma_convexum(&convexum);
        si (!corpora_formam_addere(s->mundus, corpus, &forma, NIHIL,
            NIHIL))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_scaenam_struere (
    HarenaVoragoScaena* s,
               Piscina* piscina,
                   b32  mensae)
{
    CorporaCapacitas capacitas  = corpora_capacitas_ordinaria();
        CorporaMores leges      = corpora_mores_ordinarii();
    CorporaSoliMores solum      = fauces_solum(0.0f);
         FaucesMores mores      = fauces_mores_ordinarii();
       CorporaNumeri numeri;
                 i32 k;

    si (s->numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    capacitas.corpora    = C;
    capacitas.formae     = CC;
    capacitas.convexa    = C;
    capacitas.tactus     = M;
    leges.gravitas       = stereometria_vector(0.0f, -GRAVITAS, 0.0f);
    leges.limes_cadendi  = -mores.profunditas;
    s->mundus            = corpora_creare(piscina, &capacitas, &leges);
    si (   !s->mundus || !corpora_solum_ponere(s->mundus, &solum)
        || !_muros_addere(s, mensae))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < s->numerus; k++)
    {
        si (!_rem_addere(s, k))
        {
            redde FALSUM;
        }
    }
    fac
    {
        corpora_gradi(s->mundus, NIHIL);
        corpora_numeri(s->mundus, &numeri);
    } dum (numeri.vigilantia > ZEPHYRUM
        && numeri.gradus < GRADUS_QUIETIS);
    s->reliquae             = s->numerus;
    mores.radius_initialis  = mensae ? RADIUS_MENSAE : RADIUS_CAMERAE;
    mores.incrementum       = mensae ? INCREMENTUM_MENSAE
        : INCREMENTUM_CAMERAE;
    fauces_incipere(&s->fauces, &mores, 0.0f, mensae ? 0.0f
        : HARENA_CAMERAE_FORAMEN_X, mensae ? HARENA_MENSAE_LATA * 0.5f
        / HARENA_VORAGO_SCALA : HARENA_CAMERAE_FORAMEN_Z);
    redde VERUM;
}


/* ==================================================
 * Pugna
 * ================================================== */

interior vacuum
_athletam_celare (
    PugnaAthleta* a)
{
    a->alienus  = VERUM;
    a->x        = 0.0f;
    a->y        = ABSENTIA;
    a->z        = ABSENTIA;
    a->vx       = 0.0f;
    a->vy       = 0.0f;
    a->vz       = 0.0f;
    a->in_solo  = VERUM;
    a->actus    = PUGNA_LIBER;
    a->meta     = PUGNA_NEMO;
    a->gelu     = 0.0f;
    a->tutum    = 0.0f;
    a->series   = ZEPHYRUM;
}

/* quae res creaturis obstent: quae adhuc stant */
interior vacuum
_capsas_ponere (
    constans HarenaVorago* v,
                    Pugna* p)
{
    i32 k;

    p->capsarum = CAPSAE_MUROS;
    per (k = ZEPHYRUM; k < v->camera.numerus; k++)
    {
        HarenaResGenus genus = v->camera.res[k].genus;
          CorporaSitus situs;
                   f32 latus;

        si (   genus < HARENA_RES_SELLA || genus >= HARENA_RES_FORMAE
            || genus == HARENA_RES_CANDELABRUM
            || !harena_vorago_rei_situs(v, &v->camera, k, &situs)
            || situs.positio.y < -0.15f)
        {
            perge;
        }
        latus = harena_res_latitudo(genus) * 1.5f;
        si (genus == HARENA_RES_MENSA)
        {
            (vacuum)pugna_capsam_addere(p, situs.positio.x,
                situs.positio.z, HARENA_MENSAE_LONGA * 2.0f,
                HARENA_MENSAE_LATA * 2.0f);
        }
        alioquin
        {
            (vacuum)pugna_capsam_addere(p, situs.positio.x,
                situs.positio.z, latus, genus == HARENA_RES_PLUTEUS
                ? 0.5f : latus);
        }
    }
}

b32
harena_vorago_incipere (
           HarenaVorago* v,
                  Pugna* p,
    constans PugnaMores* mores,
                    i64  semen,
                    s32  profunditas)
{
    PugnaAthleta athletae[PUGNA_ATHLETAE];
             i64 proprium = semen + (i64)(i32)profunditas * 7919u;
             i32 passus;
             i32 k;

    harena_vorago_dimittere(v);
    v->piscina = piscina_generare_dynamicum("harena_vorago", M * M);
    si (!v->piscina)
    {
        redde FALSUM;
    }
    v->profunditas     = profunditas;
    v->mensa.numerus   = harena_vorago_mensam_instruere(v->mensa.res,
        proprium);
    v->camera.numerus  = harena_vorago_cameram_instruere(v->camera.res,
        proprium);
    si (   !_scaenam_struere(&v->mensa, v->piscina, VERUM)
        || !_scaenam_struere(&v->camera, v->piscina, FALSUM))
    {
        harena_vorago_dimittere(v);
        redde FALSUM;
    }

    memcpy(athletae, p->athletae, magnitudo(athletae));
    passus = p->passus;
    pugna_incipere(p, mores, HARENA_CAMERAE_LONGA * 2.0f,
        HARENA_CAMERAE_LATA * 2.0f, p->athletarum, proprium);
    p->passus      = passus;
    p->sine_undis  = VERUM;
    memcpy(p->athletae, athletae, magnitudo(athletae));
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        PugnaAthleta* a = &p->athletae[k];

        a->vita = a->vita < I ? I : a->vita;
        a->vita = a->vita > mores->vita ? mores->vita : a->vita;
        _athletam_celare(a);
    }
    _capsas_ponere(v, p);
    per (k = ZEPHYRUM; k < v->camera.numerus; k++)
    {
        constans HarenaRes* r      = &v->camera.res[k];
                       b32  limax  = r->genus == HARENA_RES_LIMAX;
                       i32  index;

        v->creaturae[k] = PUGNA_NEMO;
        si (r->genus < HARENA_RES_FORMAE)
        {
            perge;
        }
        index = pugna_creaturam_addere(p, mores, limax ? PUGNA_LIMAX
            : PUGNA_SPORA, limax ? 1.0f : PUGNA_SPORAE_SCALA, r->x,
            r->z);
        v->creaturae[k] = index;
        si (index == PUGNA_NEMO)
        {
            v->camera.devorata[k] = VERUM;
            v->camera.reliquae--;
            perge;
        }
        p->creaturae[index].vagatio = VAGATIO;
        p->creaturae[index].sedes_x = r->x;
        p->creaturae[index].sedes_z = r->z;
        /* ad mensam spectant */
        p->creaturae[index].ante_x   = r->x > 0.0f ? -0.8f : 0.8f;
        p->creaturae[index].ante_z   = r->z > HARENA_MENSAE_Z ? -0.6f
            : 0.6f;
    }
    fauces_aperire(&v->mensa.fauces);
    redde VERUM;
}

vacuum
harena_vorago_dimittere (
    HarenaVorago* v)
{
    si (v->piscina)
    {
        piscina_destruere(v->piscina);
    }
    memset(v, ZEPHYRUM, magnitudo(*v));
}


/* ==================================================
 * Gradus
 * ================================================== */

/* mundus unus; quae ceciderunt numerantur */
interior vacuum
_scaenam_agere (
          HarenaVorago* v,
    HarenaVoragoScaena* s,
                   f32  scala)
{
    i32 indices[HARENA_VORAGO_RES];
    i32 numerus;
    i32 k;

    (vacuum)fauces_petere(&s->fauces, s->mundus, PUGNA_DT);
    corpora_gradi(s->mundus, NIHIL);
    numerus = fauces_devorare(&s->fauces, s->mundus, s->cibi,
        s->numerus, indices);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        HarenaResGenus genus     = s->res[indices[k]].genus;
                   f32 latitudo  = harena_res_latitudo(genus) * scala;

        s->devorata[indices[k]] = VERUM;
        s->reliquae--;
        v->devorati++;
        v->nummi   += genus == HARENA_RES_NUMMUS ? I : ZEPHYRUM;
        v->maxima  = latitudo > v->maxima ? latitudo : v->maxima;
    }
}

/* corpus creaturae loco eius sequitur; sublata non adest */
interior vacuum
_cadentes_sequi (
    HarenaVorago* v,
           Pugna* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < v->camera.numerus; k++)
    {
        PugnaCreatura* c;
         CorporaSitus  situs;

        si (   v->creaturae[k]                == PUGNA_NEMO
            || v->camera.corpora[k].generatio == ZEPHYRUM)
        {
            perge;
        }
        c = &p->creaturae[v->creaturae[k]];
        si (!harena_vorago_rei_situs(v, &v->camera, k, &situs))
        {
            c->adest         = FALSUM;
            v->creaturae[k]  = PUGNA_NEMO;
            perge;
        }
        c->x   = situs.positio.x;
        c->y   = situs.positio.y;
        c->z   = situs.positio.z;
        c->vx  = 0.0f;
        c->vy  = 0.0f;
        c->vz  = 0.0f;
    }
}

/* fugiunt foramen propinquum; quibus solum deest, corpora fiunt */
interior vacuum
_creaturas_curare (
    HarenaVorago* v,
           Pugna* p)
{
    constans Fauces* f = &v->camera.fauces;
                i32  k;

    per (k = ZEPHYRUM; k < v->camera.numerus; k++)
    {
             PugnaCreatura* c;
        StereometriaVector  velocitas;
                       f32  x;
                       f32  z;
                       f32  d;

        si (   v->creaturae[k]                == PUGNA_NEMO
            || v->camera.corpora[k].generatio != ZEPHYRUM)
        {
            perge;
        }
        c = &p->creaturae[v->creaturae[k]];
        si (fauces_solum_deest(f, stereometria_vector(c->x, c->y,
            c->z), BESTIAE_RADIUS))
        {
            velocitas = stereometria_vector(c->vx, 0.0f, c->vz);
            v->camera.corpora[k] = fauces_personam_tradere(
                v->camera.mundus, stereometria_vector(c->x, 0.0f, c->z),
                velocitas, BESTIAE_RADIUS, BESTIAE_ALTITUDO,
                &v->camera.cibi[k]);
            c->dormit   = VERUM;
            c->ducitur  = FALSUM;
            perge;
        }
        x = c->x - f->x;
        z = c->z - f->z;
        d = (f32)sqrt((f64)(x * x + z * z));
        c->ducitur  = !fauces_clausae(f) && d < f->radius + TIMOR
            && d > 0.01f;
        si (c->ducitur)
        {
            f32 a = HARENA_CAMERAE_LONGA - 0.8f;
            f32 b = HARENA_CAMERAE_LATA - 0.8f;

            x = c->x + x / d * III;
            z = c->z + z / d * III;
            /* contra murum: secundum eum fugit */
            si (x > a || x < -a)
            {
                x = x > a ? a : -a;
                z += c->z > f->z ? 1.5f : -1.5f;
            }
            si (z > b || z < -b)
            {
                z = z > b ? b : -b;
                x += c->x > f->x ? 1.5f : -1.5f;
            }
            c->dux_x    = x > a ? a : (x < -a ? -a : x);
            c->dux_z    = z;
            c->sedes_x  = c->dux_x;
            c->sedes_z  = c->dux_z;
        }
    }
}

interior vacuum
_phasim_ponere (
          HarenaVorago* v,
    HarenaVoragoPhasis  phasis)
{
    v->phasis    = phasis;
    v->gradus    = ZEPHYRUM;
    v->ieiunium  = ZEPHYRUM;
}

/* summa voluntatum omnium */
interior vacuum
_ducere (
              HarenaVorago* v,
                    Fauces* f,
                       b32  mensae,
                       i32  athletarum,
    constans PugnaVoluntas* voluntates)
{
    f32 x = 0.0f;
    f32 z = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < athletarum; k++)
    {
        x += voluntates[k].x;
        z += voluntates[k].z;
    }
    si (   v->phasis != HARENA_VORAGO_MENSA
        && v->phasis != HARENA_VORAGO_CAMERA)
    {
        x = 0.0f;
        z = 0.0f;
    }
    fauces_ducere(f, x, z, PUGNA_DT);
    _retinere(f, mensae);
}

vacuum
harena_vorago_gradi (
              HarenaVorago* v,
                     Pugna* p,
       constans PugnaMores* mores,
    constans PugnaVoluntas* voluntates)
{
    PugnaVoluntas nullae[PUGNA_ATHLETAE];
              i32 k;

    memset(nullae, ZEPHYRUM, magnitudo(nullae));
    v->devorati  = ZEPHYRUM;
    v->nummi     = ZEPHYRUM;
    v->maxima    = 0.0f;
    v->gradus++;
    v->ieiunium++;
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        _athletam_celare(&p->athletae[k]);
    }
    p->pax = 1.0f;
    _capsas_ponere(v, p);
    pugna_gradi(p, mores, nullae, PUGNA_DT);
    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        p->athletae[k].prior_ictus   = voluntates[k].ictus;
        p->athletae[k].prior_saltus  = voluntates[k].saltus;
        p->athletae[k].prior_fuga    = voluntates[k].fuga;
    }

    si (   v->phasis == HARENA_VORAGO_MENSA
        || (v->phasis == HARENA_VORAGO_TRANSITUS
        && !fauces_clausae(&v->mensa.fauces)))
    {
        _ducere(v, &v->mensa.fauces, VERUM, p->athletarum, voluntates);
        _scaenam_agere(v, &v->mensa, HARENA_VORAGO_SCALA);
    }
    alioquin
    {
        _ducere(v, &v->camera.fauces, FALSUM, p->athletarum,
            voluntates);
        _scaenam_agere(v, &v->camera, 1.0f);
        _cadentes_sequi(v, p);
        _creaturas_curare(v, p);
    }
    v->ieiunium = v->devorati > ZEPHYRUM ? ZEPHYRUM : v->ieiunium;

    si (v->phasis == HARENA_VORAGO_MENSA && !v->mensa.reliquae)
    {
        v->mensa.fauces.mores.radii_celeritas = RADIUS_CELER;
        fauces_claudere(&v->mensa.fauces);
        _phasim_ponere(v, HARENA_VORAGO_TRANSITUS);
    }
    alioquin si (v->phasis == HARENA_VORAGO_TRANSITUS)
    {
        si (   fauces_clausae(&v->mensa.fauces)
            && v->gradus * II > HARENA_VORAGO_TRANSITUS_GRADUS)
        {
            fauces_aperire(&v->camera.fauces);
        }
        si (   v->camera.fauces.apertae
            && v->gradus >= HARENA_VORAGO_TRANSITUS_GRADUS)
        {
            _phasim_ponere(v, HARENA_VORAGO_CAMERA);
        }
    }
    alioquin si (   v->phasis == HARENA_VORAGO_CAMERA
                 && !v->camera.reliquae)
    {
        v->camera.fauces.mores.radii_celeritas = RADIUS_CELER;
        fauces_claudere(&v->camera.fauces);
        _phasim_ponere(v, HARENA_VORAGO_FINIS);
    }
}

b32
harena_vorago_peractum (
    constans HarenaVorago* v)
{
    redde v->phasis == HARENA_VORAGO_FINIS
        && v->gradus > HARENA_VORAGO_FINIS_GRADUS;
}

vacuum
harena_vorago_socium_ponere (
           HarenaVorago* v,
                  Pugna* p,
    constans PugnaMores* mores,
                    b32  adest)
{
    (vacuum)v;
    si (adest && p->athletarum < II)
    {
        p->athletarum        = II;
        p->athletae[I].vita  = mores->vita;
        _athletam_celare(&p->athletae[I]);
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
    constans Fauces* f   = mensae ? &v->mensa.fauces
        : &v->camera.fauces;
             f32 scala  = mensae ? HARENA_VORAGO_SCALA : 1.0f;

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

/* locus rei adhuc petendae, in mundo scaenae */
interior b32
_petendae_locus (
    constans HarenaVorago* v,
           constans Pugna* p,
                      b32  mensae,
                      i32  k,
       StereometriaVector* locus)
{
    constans HarenaVoragoScaena* s = mensae ? &v->mensa : &v->camera;

    si (s->devorata[k])
    {
        redde FALSUM;
    }
    si (corpora_vivit(s->mundus, s->corpora[k]))
    {
        *locus = corpora_situs(s->mundus, s->corpora[k]).positio;
    }
    alioquin
    {
        constans PugnaCreatura* c = &p->creaturae[v->creaturae[k]];

        *locus = stereometria_vector(c->x, 0.0f, c->z);
    }
    redde locus->y > -0.3f;       /* cadens iam sua sponte venit */
}

PugnaVoluntas
harena_vorago_automaton (
    constans HarenaVorago* v,
           constans Pugna* p,
                      i32  athleta)
{
    b32 mensae                      = v->phasis == HARENA_VORAGO_MENSA;
    constans HarenaVoragoScaena* s  = mensae ? &v->mensa : &v->camera;
                  PugnaVoluntas  voluntas;
             StereometriaVector  meta;
                            f32  prior = -1.0f;
                            f32  l;
                            i32  vices = v->ieiunium / MORAE_MAXIMAE
                                % IV;
                            i32 k;
                            b32 inventa = FALSUM;

    memset(&voluntas, ZEPHYRUM, magnitudo(voluntas));
    si (   athleta > ZEPHYRUM || (!mensae
        && v->phasis != HARENA_VORAGO_CAMERA))
    {
        redde voluntas;
    }
    meta = stereometria_vector(0.0f, 0.0f, 0.0f);
    /* proxima quae intrare possit; si diu nihil cecidit, secunda ... */
    fac
    {
        f32 minima = 1.0e30f;

        per (k = ZEPHYRUM; k < s->numerus; k++)
        {
            StereometriaVector locus;
                           f32 x;
                           f32 z;

            si (   harena_res_latitudo(s->res[k].genus) * LAXITAS
                >= s->fauces.radius
                || !_petendae_locus(v, p, mensae, k, &locus))
            {
                perge;
            }
            x = locus.x - s->fauces.x;
            z = locus.z - s->fauces.z;
            x = x * x + z * z;
            si (x > prior && x < minima)
            {
                minima   = x;
                meta     = locus;
                inventa  = VERUM;
            }
        }
        prior = minima;
    } dum (vices-- > ZEPHYRUM && prior < 1.0e29f);
    si (!inventa)
    {
        redde voluntas;
    }
    si (v->ieiunium > MORAE_CIRCUM)
    {
        i32 pars  = v->ieiunium / XXX % IV;
        f32 d     = s->fauces.radius * 0.6f;

        meta.x += pars == ZEPHYRUM ? d : pars == II ? -d : 0.0f;
        meta.z += pars == I ? d : pars == III ? -d : 0.0f;
    }
    voluntas.x = (meta.x - s->fauces.x) * 2.0f;
    voluntas.z = (meta.z - s->fauces.z) * 2.0f;
    l           = (f32)sqrt((f64)(voluntas.x * voluntas.x
        + voluntas.z * voluntas.z));
    si (l > 1.0f)
    {
        voluntas.x /= l;
        voluntas.z /= l;
    }
    redde voluntas;
}

interior i32
_miscere (
                i32  summa,
    constans vacuum* datum,
                i32  octeti)
{
    constans i8* q = (constans i8*)datum;
            i32  k;

    per (k = ZEPHYRUM; k < octeti; k++)
    {
        summa = (summa ^ q[k]) * FACTOR_SIGILLI;
    }
    redde summa;
}

i32
harena_vorago_signatura (
    constans HarenaVorago* v)
{
    constans HarenaVoragoScaena* s      = &v->mensa;
                            i32  summa  = 2166136261u;
                            i32  k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 numeri[IV];
        i32 digestum = corpora_digestum(s->mundus);

        numeri[ZEPHYRUM] = s->fauces.x;
        numeri[I] = s->fauces.z;
        numeri[II] = s->fauces.radius;
        numeri[III] = s->fauces.volumen;
        summa = _miscere(summa, numeri, (i32)magnitudo(numeri));
        summa = _miscere(summa, &digestum, IV);
        summa = _miscere(summa, &s->reliquae, IV);
        s = &v->camera;
    }
    redde _miscere(summa, &v->gradus, IV);
}
