/* probatio_harena_bellum.c - solum belli: campus patens, automaton ad
 * scalam pervenit, casus et socius */

#include "latina.h"
#include "credo.h"
#include "harena_bellum.h"
#include "harena_saltus.h"
#include "harena_vorago.h"
#include "piscina.h"
#include "pugna.h"
#include <stdio.h>
#include <string.h>

#define SEMINA         VI
#define GRADUS_MAXIMI  24000u

nomen structura {
     HarenaBellum bellum;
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
    harena_bellum_incipere(&r->bellum, &r->pugna, &r->mores, semen,
        VII);
    redde r;
}

interior vacuum
_gradus (
    Res* r)
{
    harena_bellum_gradi(&r->bellum, &r->pugna, &r->mores, r->v);
}

/* viae a rupibus et turribus in solo stantibus liberae sunt */
interior vacuum
_sectio_campus (
    CredoContextus* c)
{
    HarenaBellumCampus a;
    HarenaBellumCampus b;
                   i32 s;
                   i32 k;
                   i32 j;

    (vacuum)c;
    per (s = ZEPHYRUM; s < C; s++)
    {
        harena_bellum_campum_generare((i64)s, VII, &a);
        harena_bellum_campum_generare((i64)s, VII, &b);
        CREDO_VERUM(memcmp(&a, &b, magnitudo(a)) == ZEPHYRUM);
        per (k = ZEPHYRUM; k < HARENA_BELLI_TRAMITES; k++)
        {
            f32 iter;

            per (iter = 0.0f; iter < trames_longitudo(&a.tramites[k]);
                iter += 0.5f)
            {
                f32 x;
                f32 z;

                trames_locus(&a.tramites[k], iter, 0.0f, &x, &z);
                CREDO_VERUM(z < HARENA_BELLI_LATUM - 1.0f
                    && z > 1.0f - HARENA_BELLI_LATUM);
                per (j = ZEPHYRUM; j < HARENA_BELLI_RUPES; j++)
                {
                    f32 d_x = x - a.rupes[j].x;
                    f32 d_z = z - a.rupes[j].z;

                    CREDO_FALSUM(d_x < 3.6f && d_x > -3.6f
                        && d_z < 1.7f && d_z > -1.7f);
                }
            }
        }
    }
}

/* automaton solum perficit, vitam habet; idem cursus idem status */
interior i32
_perficere (
    CredoContextus* c,
               i64  semen,
               i32  athletarum,
               i32* casuum)
{
    Res* r = _parare(c, semen, athletarum);
    i32 n;
    i32 k;

    *casuum = ZEPHYRUM;
    per (n = ZEPHYRUM; n < GRADUS_MAXIMI
        && !harena_bellum_peractum(&r->bellum); n++)
    {
        per (k = ZEPHYRUM; k < athletarum; k++)
        {
            r->v[k] = harena_bellum_automaton(&r->bellum, &r->pugna, k);
        }
        _gradus(r);
        si (r->pugna.exitus == PUGNA_PERDITA)
        {
            harena_bellum_resurgere(&r->bellum, &r->pugna, &r->mores);
            (*casuum)++;
        }
        CREDO_VERUM(pugna_vivae(&r->pugna) < PUGNA_CREATURAE);
    }
    printf("  semen %u: gradus %u, casus %u, signi %u, emissae %u, "
        "transierunt %u, phasis %u, x %.1f\n", (i32)semen, n, *casuum,
        r->bellum.signum.casuum, r->bellum.caterva.emissae,
        r->bellum.caterva.transierunt, (i32)r->bellum.signum.phasis,
        (f64)r->pugna.athletae[ZEPHYRUM].x);
    CREDO_VERUM(harena_bellum_peractum(&r->bellum));
    redde harena_bellum_signatura(&r->bellum);
}

interior vacuum
_sectio_iter (
    CredoContextus* c)
{
    i32 casuum;
    i32 s;

    per (s = I; s <= SEMINA; s++)
    {
        i32 a = _perficere(c, (i64)s, I + s % II, &casuum);

        si (s == I)
        {
            CREDO_AEQUALIS_I32(a, _perficere(c, (i64)s, I + s % II,
                &casuum));
        }
    }
}

/* repagulum lusorem sistit donec signum defensum est */
interior vacuum
_sectio_repagulum (
    CredoContextus* c)
{
    Res* r = _parare(c, III, I);
    i32 n;

    r->pugna.athletae[ZEPHYRUM].x  = 7.0f;
    r->pugna.athletae[ZEPHYRUM].z  = 12.0f;
    r->v[ZEPHYRUM].x               = 1.0f;
    per (n = ZEPHYRUM; n < CC; n++)
    {
        r->pugna.athletae[ZEPHYRUM].vita = V;
        _gradus(r);
        CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].x
            < HARENA_BELLI_REPAGULUM);
    }
    r->bellum.signum.phasis = PROPOSITUM_PERACTUM;
    per (n = ZEPHYRUM; n < CCC; n++)
    {
        r->pugna.athletae[ZEPHYRUM].vita = V;
        _gradus(r);
    }
    CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].x
        > HARENA_BELLI_REPAGULUM + 2.0f);
}

/* turris dormiens lusore adeunte expergiscitur */
interior vacuum
_sectio_turris (
    CredoContextus* c)
{
    Res* r = _parare(c, III, I);
    i32 k  = r->bellum.turres.numerus - I;

    CREDO_FALSUM(r->bellum.turres.singulae[k].vigil);
    _gradus(r);
    CREDO_FALSUM(r->bellum.turres.singulae[k].vigil);
    r->pugna.athletae[ZEPHYRUM].x = r->bellum.turres.singulae[k].x
        - 1.5f;
    r->pugna.athletae[ZEPHYRUM].z = r->bellum.turres.singulae[k].z;
    _gradus(r);
    CREDO_VERUM(r->bellum.turres.singulae[k].vigil);
    CREDO_VERUM(r->bellum.excitata);
}

interior vacuum
_sectio_duo (
    CredoContextus* c)
{
    Res* r = _parare(c, III, I);
    i32 n;

    CREDO_AEQUALIS_S32(r->pugna.athletae[ZEPHYRUM].vita, II);
    harena_bellum_socium_ponere(&r->bellum, &r->pugna, &r->mores,
        VERUM);
    CREDO_AEQUALIS_I32(r->pugna.athletarum, II);
    r->pugna.athletae[I].actus = PUGNA_IACET;
    r->pugna.athletae[I].vita  = ZEPHYRUM;
    _gradus(r);
    CREDO_VERUM(r->pugna.exitus != PUGNA_PERDITA);
    per (n = ZEPHYRUM; n < CC; n++)
    {
        r->pugna.athletae[ZEPHYRUM].vita = V;
        _gradus(r);
    }
    CREDO_VERUM(r->pugna.athletae[I].actus != PUGNA_IACET);
    r->pugna.athletae[ZEPHYRUM].actus  = PUGNA_IACET;
    r->pugna.athletae[I].actus         = PUGNA_IACET;
    r->pugna.athletae[ZEPHYRUM].vita   = ZEPHYRUM;
    r->pugna.athletae[I].vita          = ZEPHYRUM;
    _gradus(r);
    CREDO_VERUM(r->pugna.exitus == PUGNA_PERDITA);
    harena_bellum_resurgere(&r->bellum, &r->pugna, &r->mores);
    CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].actus != PUGNA_IACET);
    harena_bellum_socium_ponere(&r->bellum, &r->pugna, &r->mores,
        FALSUM);
    CREDO_AEQUALIS_I32(r->pugna.athletarum, I);
}

interior vacuum
_sectio_frequentia (
    CredoContextus* c)
{
    s32 p;

    (vacuum)c;
    CREDO_VERUM(harena_bellum_solum_est(VI, VII));
    CREDO_VERUM(harena_bellum_solum_est(VI, XIII));
    CREDO_FALSUM(harena_bellum_solum_est(VI, I));
    per (p = I; p <= LX; p++)
    {
        CREDO_FALSUM(harena_bellum_solum_est(ZEPHYRUM, p));
        CREDO_FALSUM(harena_bellum_solum_est(VI, p)
            && (harena_saltus_solum_est(III, p)
            || harena_vorago_solum_est(VI, p) || p % III == ZEPHYRUM));
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "campus", _sectio_campus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iter", _sectio_iter, NIHIL, NIHIL, NIHIL, NIHIL },
    { "repagulum", _sectio_repagulum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "turris", _sectio_turris, NIHIL, NIHIL, NIHIL, NIHIL },
    { "duo", _sectio_duo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "frequentia", _sectio_frequentia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_bellum", SECTIONES);
}
