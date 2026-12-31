/* probatio_harena_vorago.c - solum voraginis: res locum inveniunt,
 * omnia devorari possunt, creaturae cadunt, lusores vitam servant */

#include "latina.h"
#include "credo.h"
#include "harena_ludicrum.h"
#include "harena_saltus.h"
#include "harena_vorago.h"
#include "piscina.h"
#include "pugna.h"
#include <math.h>
#include <string.h>

#define SEMINA        VIII
#define DISPOSITIONES CC
/* MMM gradus automati, semen VII; mutatur cum castellum aut numeri
 * mutantur, numquam cum machina */
#define SIGILLUM_LUDI 0xFF3E364Bu
#define GRADUS_MAXIMI 9000u        /* CL secunda */

nomen structura {
     HarenaVorago vorago;
            Pugna pugna;
       PugnaMores mores;
    PugnaVoluntas v[PUGNA_ATHLETAE];
} Res;

interior Res*
_parare (
    CredoContextus* c,
               i64  semen,
               i32  athletarum)
{
    Res* r = (Res*)piscina_allocare_ordinatum(c->piscina, magnitudo(*r),
        VIII);

    memset(r, ZEPHYRUM, magnitudo(*r));
    r->mores = pugna_mores_ordinarii();
    pugna_incipere(&r->pugna, &r->mores, 16.0f, 12.0f, athletarum, XI);
    r->pugna.athletae[ZEPHYRUM].vita = II;
    CREDO_VERUM(harena_vorago_incipere(&r->vorago, &r->pugna,
        &r->mores, semen, IV));
    redde r;
}

/* idem in officina alchemistae */
interior Res*
_parare_officinam (
    CredoContextus* c,
               i64  semen,
               i32  athletarum)
{
    Res* r = _parare(c, semen, athletarum);

    CREDO_VERUM(harena_vorago_incipere(&r->vorago, &r->pugna,
        &r->mores, semen, X));
    CREDO_AEQUALIS_I32((i32)r->vorago.genus,
        (i32)HARENA_CAMERA_OFFICINAE);
    redde r;
}

interior vacuum
_gradus (
    Res* r)
{
    r->v[ZEPHYRUM] = harena_vorago_automaton(&r->vorago, &r->pugna,
        ZEPHYRUM);
    harena_vorago_gradi(&r->vorago, &r->pugna, &r->mores, NIHIL,
        r->v);
}

/* donec phasis @phasis incipiat */
interior i32
_usque_ad (
                   Res* r,
    HarenaVoragoPhasis  phasis)
{
    i32 n;

    per (n = ZEPHYRUM; n < GRADUS_MAXIMI && r->vorago.phasis < phasis;
        n++)
    {
        _gradus(r);
    }
    redde n;
}

/* omnia semina locum omnibus inveniunt */
interior vacuum
_sectio_dispositio (
    CredoContextus* c)
{
    HarenaRes res[HARENA_VORAGO_RES];
          i32 k;

    (vacuum)c;
    per (k = I; k <= DISPOSITIONES * II; k++)
    {
        HarenaCameraGenus camera = k & I ? HARENA_CAMERA_OFFICINAE
            : HARENA_CAMERA_CONVIVII;
        i32 mensae  = harena_vorago_mensam_instruere(res, camera,
            (i64)k);
        i32 camerae;

        CREDO_VERUM(mensae >= XXXV);
        camerae = harena_vorago_cameram_instruere(res, camera, (i64)k);
        CREDO_VERUM(camerae >= XXX);
        CREDO_AEQUALIS_I32((i32)res[ZEPHYRUM].genus,
            (i32)HARENA_RES_MENSA);
        CREDO_VERUM(harena_vorago_aulam_instruere(res, camera, (i64)k)
            >= XXX);
        CREDO_AEQUALIS_I32((i32)res[ZEPHYRUM].genus,
            (i32)HARENA_RES_RUDERA);
    }
}

interior vacuum
_sectio_omnia_devorantur (
    CredoContextus* c)
{
    i32 k;

    per (k = I; k <= SEMINA; k++)
    {
           Res* r         = _parare(c, (i64)k, I);
           i32  nummi     = ZEPHYRUM;
           i32  in_mensa  = ZEPHYRUM;
           i32  devorati  = ZEPHYRUM;
           i32  tota = r->vorago.mensa.numerus
               + r->vorago.camera.numerus;
           i32 n;
           i32 j;

        per (j = ZEPHYRUM; j < r->vorago.mensa.numerus; j++)
        {
            in_mensa += r->vorago.mensa.res[j].genus
                == HARENA_RES_NUMMUS ? I : ZEPHYRUM;
        }
        per (n = ZEPHYRUM; n < GRADUS_MAXIMI
            && !harena_vorago_peractum(&r->vorago); n++)
        {
            _gradus(r);
            nummi     += r->vorago.nummi;
            devorati  += r->vorago.devorati;
        }
        CREDO_VERUM(harena_vorago_peractum(&r->vorago));
        CREDO_VERUM(devorati > tota);
        CREDO_VERUM(r->vorago.aula.gigas_devoratus);
        CREDO_VERUM(harena_aula_peracta(&r->vorago.aula));
        CREDO_AEQUALIS_I32(nummi, in_mensa);
        per (j = ZEPHYRUM; j < PUGNA_CREATURAE; j++)
        {
            CREDO_FALSUM(r->pugna.creaturae[j].adest);
        }
        CREDO_AEQUALIS_I32((i32)r->pugna.athletae[ZEPHYRUM].vita, II);
        CREDO_AEQUALIS_I32((i32)r->pugna.exitus, (i32)PUGNA_PUGNATUR);
        harena_vorago_dimittere(&r->vorago);
    }
}

/* duo truces, alter post alterum; saxa nulla, tamen foramen satis
 * crescit */
interior vacuum
_sectio_truces (
    CredoContextus* c)
{
    i32 k;
    i32 primus = ZEPHYRUM;   /* gradus cum unus solus cecidit */

    per (k = I; k <= SEMINA; k++)
    {
        Res* r = _parare_officinam(c, (i64)k, I);
        i32  n;

        per (n = ZEPHYRUM; n < GRADUS_MAXIMI
            && !harena_vorago_peractum(&r->vorago); n++)
        {
            constans HarenaVoragoAula* a = &r->vorago.aula;

            _gradus(r);
            si (r->vorago.phasis == HARENA_VORAGO_AULA)
            {
                CREDO_AEQUALIS_I32(a->gigantes.numerus, HARENA_TRUCES);
                CREDO_AEQUALIS_I32((i32)a->gigantes.singuli[I].genus,
                    (i32)GIGAS_TRUX);
                primus += a->cadunt[ZEPHYRUM] != a->cadunt[I] ? I
                    : ZEPHYRUM;
            }
        }
        CREDO_VERUM(harena_vorago_peractum(&r->vorago));
        CREDO_VERUM(r->vorago.aula.gigas_devoratus);
        CREDO_VERUM(r->vorago.aula.cadunt[ZEPHYRUM]
            && r->vorago.aula.cadunt[I]);
        CREDO_AEQUALIS_I32((i32)r->pugna.athletae[ZEPHYRUM].vita, II);
        harena_vorago_dimittere(&r->vorago);
    }
    /* interdum ambo simul cadunt, sed non semper */
    CREDO_VERUM(primus > C);
}

interior vacuum
_sectio_idem (
    CredoContextus* c)
{
    Res* a = _parare(c, VII, I);
    Res* b = _parare(c, VII, I);
    i32  k;

    per (k = ZEPHYRUM; k < 4400u; k++)
    {
        _gradus(a);
        _gradus(b);
        si (k % C == ZEPHYRUM)
        {
            CREDO_AEQUALIS_I32(harena_vorago_signatura(&a->vorago),
                harena_vorago_signatura(&b->vorago));
        }
    }
    CREDO_AEQUALIS_I32(pugna_signatura(&a->pugna),
        pugna_signatura(&b->pugna));
    harena_vorago_dimittere(&a->vorago);
    harena_vorago_dimittere(&b->vorago);
}

/* foramen parvum olla non cadit; foramen ex mensa non exit */
interior vacuum
_sectio_fines (
    CredoContextus* c)
{
    hic_manens constans f32 VIAE[IV][II] = { { 1.0f, 1.0f },
        { -1.0f, 1.0f }, { -1.0f, -1.0f }, { 1.0f, -1.0f } };
                       Res* r = _parare(c, III, I);
        StereometriaVector  locus;
                       f32  radius;
                       i32  k;

    per (k = ZEPHYRUM; k < MCC; k++)
    {
        r->v[ZEPHYRUM].x = VIAE[k / CCC][ZEPHYRUM];
        r->v[ZEPHYRUM].z = VIAE[k / CCC][I];
        harena_vorago_gradi(&r->vorago, &r->pugna, &r->mores, NIHIL,
            r->v);
        CREDO_VERUM(harena_vorago_foramen(&r->vorago, &locus, &radius));
        CREDO_VERUM(fabs((f64)(locus.x - HARENA_MENSAE_X))
            + (f64)radius <= (f64)HARENA_MENSAE_LONGA + 1.0e-4);
        CREDO_VERUM(fabs((f64)(locus.z - HARENA_MENSAE_Z))
            + (f64)radius <= (f64)HARENA_MENSAE_LATA + 1.0e-4);
        CREDO_VERUM(locus.y == HARENA_MENSAE_ALTA);
    }
    per (k = ZEPHYRUM; k < r->vorago.mensa.numerus; k++)
    {
        si (r->vorago.mensa.res[k].genus == HARENA_RES_OLLA)
        {
            CREDO_FALSUM(r->vorago.mensa.devorata[k]);
        }
    }
    harena_vorago_dimittere(&r->vorago);
}

/* oculus recedit: foramen e mensa in solum transit, clausum inter */
interior vacuum
_sectio_transitus (
    CredoContextus* c)
{
                   Res* r = _parare(c, V, I);
    StereometriaVector  locus;
                   f32  radius;
                   b32  clausum = FALSUM;

    CREDO_VERUM(_usque_ad(r, HARENA_VORAGO_TRANSITUS) < GRADUS_MAXIMI);
    CREDO_AEQUALIS_I32(r->vorago.mensa.reliquae, ZEPHYRUM);
    dum (r->vorago.phasis == HARENA_VORAGO_TRANSITUS)
    {
        r->v[ZEPHYRUM].x = 1.0f;       /* non oboedit */
        harena_vorago_gradi(&r->vorago, &r->pugna, &r->mores, NIHIL,
            r->v);
        clausum = clausum || !harena_vorago_foramen(&r->vorago, &locus,
            &radius);
    }
    CREDO_VERUM(clausum);
    CREDO_VERUM(harena_vorago_foramen(&r->vorago, &locus, &radius));
    CREDO_VERUM(locus.y == 0.0f);
    CREDO_VERUM(fabs((f64)(locus.x - HARENA_CAMERAE_FORAMEN_X)) < 0.2);
    harena_vorago_dimittere(&r->vorago);
}

/* gigas saxa in foramen quietum iacit; crescit, sed rudera non capit
 * dum gigas stat */
interior vacuum
_sectio_aula (
    CredoContextus* c)
{
                 Res* r = _parare(c, II, I);
     constans Fauces* f = &r->vorago.aula.scaena.fauces;
                 f32  prior;
                 i32  k;
                 i32  j;
                 i32  saxa = ZEPHYRUM;

    CREDO_VERUM(HARENA_AULAE_LIMES
        < harena_res_latitudo(HARENA_RES_RUDERA));
    CREDO_VERUM(harena_res_latitudo(HARENA_RES_RUDERA)
        < HARENA_AULAE_ULTIMUS);
    CREDO_VERUM(_usque_ad(r, HARENA_VORAGO_AULA) < GRADUS_MAXIMI);
    CREDO_VERUM(r->vorago.aula.gigantes.singuli[ZEPHYRUM].adest);
    prior = f->radius;
    memset(r->v, ZEPHYRUM, magnitudo(r->v));
    per (k = ZEPHYRUM; k < MMM && !r->vorago.aula.gigas_cadit; k++)
    {
        r->v[ZEPHYRUM].x = f->x < 15.0f ? 1.0f : 0.0f;
        r->v[ZEPHYRUM].z = f->z > 0.1f ? -1.0f : f->z < -0.1f ? 1.0f
            : 0.0f;
        harena_vorago_gradi(&r->vorago, &r->pugna, &r->mores, NIHIL,
            r->v);
        CREDO_VERUM(f->radius <= HARENA_AULAE_LIMES + 1.0e-3f);
        CREDO_FALSUM(harena_aula_peracta(&r->vorago.aula));
        CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].vita == II);
    }
    per (j = ZEPHYRUM; j < r->vorago.aula.scaena.numerus; j++)
    {
        saxa += r->vorago.aula.scaena.res[j].genus == HARENA_RES_SAXUM
            ? I : ZEPHYRUM;
    }
    CREDO_VERUM(saxa > ZEPHYRUM);
    CREDO_VERUM(f->radius > prior + 0.3f);
    harena_vorago_dimittere(&r->vorago);
}

/* denique lusor ipse ambulat et per scalas descendit */
interior vacuum
_sectio_scalae (
    CredoContextus* c)
{
    Res* r = _parare(c, IV, I);
    f32  z;
    i32  k;

    CREDO_FALSUM(harena_vorago_persona(&r->vorago));
    CREDO_VERUM(_usque_ad(r, HARENA_VORAGO_SCALAE) < GRADUS_MAXIMI);
    CREDO_VERUM(harena_vorago_persona(&r->vorago));
    CREDO_FALSUM(r->pugna.athletae[ZEPHYRUM].alienus);
    CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].y > -0.5f);
    z = r->pugna.athletae[ZEPHYRUM].z;
    memset(r->v, ZEPHYRUM, magnitudo(r->v));
    r->v[ZEPHYRUM].z = 1.0f;           /* a scalis: nihil fit */
    per (k = ZEPHYRUM; k < CC; k++)
    {
        harena_vorago_gradi(&r->vorago, &r->pugna, &r->mores, NIHIL,
            r->v);
    }
    CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].z > z);
    CREDO_FALSUM(harena_vorago_peractum(&r->vorago));
    per (k = ZEPHYRUM; k < M && !harena_vorago_peractum(&r->vorago);
        k++)
    {
        _gradus(r);
    }
    CREDO_VERUM(harena_vorago_peractum(&r->vorago));
    CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].y < -0.5f);
    CREDO_AEQUALIS_I32((i32)r->pugna.athletae[ZEPHYRUM].vita, II);
    harena_vorago_dimittere(&r->vorago);
}

/* duo unum foramen ducunt;
 contrarii se tollunt */
interior vacuum
_sectio_duo (
    CredoContextus* c)
{
                   Res* r = _parare(c, III, I);
    StereometriaVector  prior;
    StereometriaVector  locus;
                   f32  radius;
                   i32  k;

    harena_vorago_socium_ponere(&r->vorago, &r->pugna, &r->mores,
        VERUM);
    CREDO_AEQUALIS_I32(r->pugna.athletarum, II);
    CREDO_VERUM(r->pugna.athletae[I].vita == r->mores.vita);
    per (k = ZEPHYRUM; k < XXX; k++)
    {
        harena_vorago_gradi(&r->vorago, &r->pugna, &r->mores, NIHIL,
            r->v);
    }
    (vacuum)harena_vorago_foramen(&r->vorago, &prior, &radius);
    r->v[ZEPHYRUM].x  = 1.0f;
    r->v[I].x         = -1.0f;
    per (k = ZEPHYRUM; k < XXX; k++)
    {
        harena_vorago_gradi(&r->vorago, &r->pugna, &r->mores, NIHIL,
            r->v);
    }
    (vacuum)harena_vorago_foramen(&r->vorago, &locus, &radius);
    CREDO_VERUM(fabs((f64)(locus.x - prior.x)) < 1.0e-4);
    r->v[ZEPHYRUM].x  = 0.0f;
    per (k = ZEPHYRUM; k < XXX; k++)
    {
        harena_vorago_gradi(&r->vorago, &r->pugna, &r->mores, NIHIL,
            r->v);
    }
    (vacuum)harena_vorago_foramen(&r->vorago, &locus, &radius);
    CREDO_VERUM(locus.x < prior.x - 0.1f);
    harena_vorago_socium_ponere(&r->vorago, &r->pugna, &r->mores,
        FALSUM);
    CREDO_AEQUALIS_I32(r->pugna.athletarum, I);
    harena_vorago_dimittere(&r->vorago);
}

/* IV, X, XVI ...; numquam solum gigantis neque a latere */
interior vacuum
_sectio_frequentia (
    CredoContextus* c)
{
    s32 per_sola;
    s32 p;

    (vacuum)c;
    CREDO_FALSUM(harena_vorago_solum_est(VI, I));
    CREDO_VERUM(harena_vorago_solum_est(VI, IV));
    CREDO_FALSUM(harena_vorago_solum_est(VI, VII));
    CREDO_VERUM(harena_vorago_solum_est(VI, X));
    per (p = I; p <= LX; p++)
    {
        CREDO_FALSUM(harena_vorago_solum_est(ZEPHYRUM, p));
        CREDO_FALSUM(harena_vorago_solum_est(VI, p)
            && harena_saltus_solum_est(III, p));
        per (per_sola = I; per_sola <= IX; per_sola++)
        {
            CREDO_FALSUM(p % III == ZEPHYRUM
                && harena_vorago_solum_est(per_sola, p));
        }
    }
}

/* castellum ligneum */
interior Res*
_parare_ludum (
    CredoContextus* c,
               i64  semen)
{
    Res* r = _parare(c, semen, I);

    r->vorago.ludicra = VERUM;
    CREDO_VERUM(harena_vorago_incipere(&r->vorago, &r->pugna,
        &r->mores, semen, IV));
    CREDO_AEQUALIS_I32((i32)r->vorago.genus, (i32)HARENA_CAMERA_LUDI);
    redde r;
}

/* tigna soluta sponte stant: nihil movetur antequam foramen venit */
interior vacuum
_sectio_castellum (
    CredoContextus* c)
{
    i32 k;

    per (k = I; k <= SEMINA; k++)
    {
        Res* r = _parare_ludum(c, (i64)k);
        i32  j;
        i32  heroes = ZEPHYRUM;

        per (j = ZEPHYRUM; j < r->vorago.mensa.numerus; j++)
        {
             constans HarenaRes* q     = &r->vorago.mensa.res[j];
                   CorporaSitus  situs = corpora_situs(
                       r->vorago.mensa.mundus,
                       r->vorago.mensa.corpora[j]);
             StereometriaVector  motus = stereometria_subtrahere(
                 situs.positio, stereometria_vector(q->x, q->y, q->z));

            heroes += q->genus == HARENA_RES_HEROS ? I : ZEPHYRUM;
            CREDO_VERUM(stereometria_longitudo(motus) < 0.25f);
            CREDO_VERUM(q->genus < HARENA_RES_FORMAE);
        }
        CREDO_AEQUALIS_I32(heroes, HARENA_HEROES);
        harena_vorago_dimittere(&r->vorago);
    }
}

/* foramen in atrio manet et bestiae tacent donec atrium vacuum est;
 * deinde omnia usque ad scalas */
interior vacuum
_sectio_ludus (
    CredoContextus* c)
{
    i32 k;

    per (k = I; k <= SEMINA; k++)
    {
        Res* r     = _parare_ludum(c, (i64)k);
        i32  n;
        i32  j;
        i32  atrii = ZEPHYRUM;
        i32  voces = ZEPHYRUM;

        per (n = ZEPHYRUM; n < GRADUS_MAXIMI
            && !harena_vorago_peractum(&r->vorago); n++)
        {
            constans Fauces* f = &r->vorago.mensa.fauces;

            _gradus(r);
            CREDO_VERUM(f->radius < 2.8f);
            per (j = ZEPHYRUM; r->vorago.phasis == HARENA_VORAGO_MENSA
                && j < HARENA_VOCES; j++)
            {
                voces += r->vorago.voces.singulae[j].adest ? I
                    : ZEPHYRUM;
            }
            si (r->vorago.in_atrio)
            {
                atrii++;
                CREDO_VERUM(harena_ludicri_in_atrio(f->x - f->radius
                    + 0.01f, f->z - f->radius + 0.01f));
                CREDO_VERUM(harena_ludicri_in_atrio(f->x + f->radius
                    - 0.01f, f->z + f->radius - 0.01f));
                CREDO_AEQUALIS_I32(voces, ZEPHYRUM);
            }
            si (r->vorago.phasis == HARENA_VORAGO_MENSA)
            {
                constans PugnaCreatura* sessor =
                    &r->pugna.creaturae[r->vorago.camera.creaturae[III]];

                CREDO_VERUM(sessor->adest);
                CREDO_VERUM(sessor->x == -HARENA_SEDIS_X);
                CREDO_VERUM(sessor->y == HARENA_SEDIS_ALTA);
            }
        }
        CREDO_VERUM(atrii > CC && atrii < MM);
        CREDO_VERUM(voces > ZEPHYRUM);
        CREDO_VERUM(harena_vorago_peractum(&r->vorago));
        CREDO_VERUM(r->vorago.aula.gigas_devoratus);
        CREDO_AEQUALIS_I32((i32)r->pugna.athletae[ZEPHYRUM].vita, II);
        harena_vorago_dimittere(&r->vorago);
        CREDO_VERUM(r->vorago.ludicra);
    }
}

/* idem status in omni machina: signatura post castellum dirutum */
interior vacuum
_sectio_ludus_idem (
    CredoContextus* c)
{
    Res* a = _parare_ludum(c, VII);
    Res* b = _parare_ludum(c, VII);
    i32  k;

    per (k = ZEPHYRUM; k < MMM; k++)
    {
        _gradus(a);
        _gradus(b);
        si (k % C == ZEPHYRUM)
        {
            CREDO_AEQUALIS_I32(harena_vorago_signatura(&a->vorago),
                harena_vorago_signatura(&b->vorago));
        }
    }
    CREDO_AEQUALIS_I32(harena_vorago_signatura(&a->vorago),
        SIGILLUM_LUDI);
    harena_vorago_dimittere(&a->vorago);
    harena_vorago_dimittere(&b->vorago);
}

interior vacuum
_sectio_genera (
    CredoContextus* c)
{
    (vacuum)c;
    /* sine optione: nullum castellum */
    CREDO_AEQUALIS_I32((i32)harena_vorago_camerae_genus(IV, FALSUM),
        (i32)HARENA_CAMERA_CONVIVII);
    CREDO_AEQUALIS_I32((i32)harena_vorago_camerae_genus(XVI, FALSUM),
        (i32)HARENA_CAMERA_CONVIVII);
    CREDO_AEQUALIS_I32((i32)harena_vorago_camerae_genus(X, FALSUM),
        (i32)HARENA_CAMERA_OFFICINAE);
    CREDO_AEQUALIS_I32((i32)harena_vorago_camerae_genus(IV, VERUM),
        (i32)HARENA_CAMERA_LUDI);
    CREDO_AEQUALIS_I32((i32)harena_vorago_camerae_genus(X, VERUM),
        (i32)HARENA_CAMERA_OFFICINAE);
    CREDO_AEQUALIS_I32((i32)harena_vorago_camerae_genus(XVI, VERUM),
        (i32)HARENA_CAMERA_CONVIVII);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "castellum", _sectio_castellum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ludus", _sectio_ludus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ludus_idem", _sectio_ludus_idem, NIHIL, NIHIL, NIHIL, NIHIL },
    { "genera", _sectio_genera, NIHIL, NIHIL, NIHIL, NIHIL },
    { "dispositio", _sectio_dispositio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "omnia", _sectio_omnia_devorantur, NIHIL, NIHIL, NIHIL, NIHIL },
    { "truces", _sectio_truces, NIHIL, NIHIL, NIHIL, NIHIL },
    { "idem", _sectio_idem, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fines", _sectio_fines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "transitus", _sectio_transitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aula", _sectio_aula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "scalae", _sectio_scalae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "duo", _sectio_duo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "frequentia", _sectio_frequentia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_vorago", SECTIONES);
}
