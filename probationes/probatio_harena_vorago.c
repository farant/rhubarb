/* probatio_harena_vorago.c - solum voraginis: res locum inveniunt,
 * omnia devorari possunt, creaturae cadunt, lusores vitam servant */

#include "latina.h"
#include "credo.h"
#include "harena_saltus.h"
#include "harena_vorago.h"
#include "piscina.h"
#include "pugna.h"
#include <math.h>
#include <string.h>

#define SEMINA        VIII
#define DISPOSITIONES CC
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

interior vacuum
_gradus (
    Res* r)
{
    r->v[ZEPHYRUM] = harena_vorago_automaton(&r->vorago, &r->pugna,
        ZEPHYRUM);
    harena_vorago_gradi(&r->vorago, &r->pugna, &r->mores, r->v);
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
    per (k = I; k <= DISPOSITIONES; k++)
    {
        i32 mensae  = harena_vorago_mensam_instruere(res, (i64)k);
        i32 camerae;

        CREDO_VERUM(mensae >= XL);
        camerae = harena_vorago_cameram_instruere(res, (i64)k);
        CREDO_VERUM(camerae >= XXX);
        CREDO_AEQUALIS_I32((i32)res[ZEPHYRUM].genus,
            (i32)HARENA_RES_MENSA);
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
        CREDO_AEQUALIS_I32(devorati, tota);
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

interior vacuum
_sectio_idem (
    CredoContextus* c)
{
    Res* a = _parare(c, VII, I);
    Res* b = _parare(c, VII, I);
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
        harena_vorago_gradi(&r->vorago, &r->pugna, &r->mores, r->v);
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
        harena_vorago_gradi(&r->vorago, &r->pugna, &r->mores, r->v);
        clausum = clausum || !harena_vorago_foramen(&r->vorago, &locus,
            &radius);
    }
    CREDO_VERUM(clausum);
    CREDO_VERUM(harena_vorago_foramen(&r->vorago, &locus, &radius));
    CREDO_VERUM(locus.y == 0.0f);
    CREDO_VERUM(fabs((f64)(locus.x - HARENA_CAMERAE_FORAMEN_X)) < 0.2);
    harena_vorago_dimittere(&r->vorago);
}

/* duo unum foramen ducunt; contrarii se tollunt */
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
        harena_vorago_gradi(&r->vorago, &r->pugna, &r->mores, r->v);
    }
    (vacuum)harena_vorago_foramen(&r->vorago, &prior, &radius);
    r->v[ZEPHYRUM].x  = 1.0f;
    r->v[I].x         = -1.0f;
    per (k = ZEPHYRUM; k < XXX; k++)
    {
        harena_vorago_gradi(&r->vorago, &r->pugna, &r->mores, r->v);
    }
    (vacuum)harena_vorago_foramen(&r->vorago, &locus, &radius);
    CREDO_VERUM(fabs((f64)(locus.x - prior.x)) < 1.0e-4);
    r->v[ZEPHYRUM].x  = 0.0f;
    per (k = ZEPHYRUM; k < XXX; k++)
    {
        harena_vorago_gradi(&r->vorago, &r->pugna, &r->mores, r->v);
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

hic_manens constans CredoSectio SECTIONES[] = {
    { "dispositio", _sectio_dispositio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "omnia", _sectio_omnia_devorantur, NIHIL, NIHIL, NIHIL, NIHIL },
    { "idem", _sectio_idem, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fines", _sectio_fines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "transitus", _sectio_transitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "duo", _sectio_duo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "frequentia", _sectio_frequentia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_vorago", SECTIONES);
}
