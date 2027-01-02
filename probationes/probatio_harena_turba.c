/* probatio_harena_turba.c - solum turbae: hostes confluunt, lumina
 * lineam implent, auctus eliguntur, gigas et scala finiunt */

#include "latina.h"
#include "artes.h"
#include "credo.h"
#include "gigas_mores.h"
#include "harena_pictura.h"
#include "harena_turba.h"
#include "piscina.h"
#include "pugna.h"
#include <stdio.h>
#include <string.h>

#define GRADUS_MAXIMI  60000u
#define BREVES         40.0f      /* secundae soli contracti */

nomen structura {
       HarenaTurba turba;
             Pugna pugna;
        PugnaMores mores;
        GigasMores gigantis;
     PugnaVoluntas v[PUGNA_ATHLETAE];
    IactusVoluntas iactus[PUGNA_ATHLETAE];
               i32 habiti[TURBA_AUCTUS_NODORUM];
} Res;

interior Res*
_parare (
    CredoContextus* c,
               i64  semen,
               i32  athletarum,
               f32  secundae)
{
    Res* r = (Res*)piscina_allocare_ordinatum(c->piscina, magnitudo(*r),
        VIII);

    memset(r, ZEPHYRUM, magnitudo(*r));
    r->mores     = pugna_mores_ordinarii();
    r->gigantis  = gigas_mores_ordinarii();
    pugna_incipere(&r->pugna, &r->mores, 16.0f, 12.0f, athletarum, XI);
    r->pugna.athletae[ZEPHYRUM].vita = II;
    harena_turba_incipere(&r->turba, &r->pugna, &r->mores, &r->gigantis,
        semen, V);
    r->turba.secundae = secundae;
    redde r;
}

interior vacuum
_gradus (
    Res* r)
{
    si (r->turba.eligit)
    {
        harena_turba_eligere(&r->turba, &r->pugna, &r->mores, r->v);
        redde;
    }
    harena_turba_gradi(&r->turba, &r->pugna, &r->mores, r->v);
    harena_turba_post(&r->turba, &r->pugna, &r->mores, r->habiti,
        TURBA_AUCTUS_GLANS);
}

/* cursus integer; redde signaturam */
interior i32
_perficere (
    CredoContextus* c,
               i64  semen,
               i32  athletarum,
               f32  secundae)
{
    Res* r         = _parare(c, semen, athletarum, secundae);
    i32  casuum    = ZEPHYRUM;
    i32  summae    = ZEPHYRUM;
    i32  gigantum  = ZEPHYRUM;
    i32  n;
    i32  k;

    per (n = ZEPHYRUM; n < GRADUS_MAXIMI
        && !harena_turba_peractum(&r->turba); n++)
    {
        i32 vivae;

        per (k = ZEPHYRUM; k < athletarum; k++)
        {
            r->v[k] = harena_turba_automaton(&r->turba, &r->pugna, k);
        }
        _gradus(r);
        gigantum += r->turba.gigas_victus ? I : ZEPHYRUM;
        si (r->pugna.exitus == PUGNA_PERDITA)
        {
            harena_turba_resurgere(&r->turba, &r->pugna, &r->mores);
            casuum++;
        }
        vivae   = pugna_vivae(&r->pugna);
        summae  = vivae > summae ? vivae : summae;
        CREDO_VERUM(vivae < PUGNA_CREATURAE);
        CREDO_VERUM(r->turba.luminum <= HARENA_TURBAE_LUMINA);
        per (k = ZEPHYRUM; k < athletarum; k++)
        {
            constans PugnaAthleta* a = &r->pugna.athletae[k];

            CREDO_VERUM(a->x < HARENA_TURBAE_LATUS
                && a->x > -HARENA_TURBAE_LATUS
                && a->z < HARENA_TURBAE_LATUS
                && a->z > -HARENA_TURBAE_LATUS);
        }
    }
    printf("  semen %u: gradus %u, casus %u, victi %u, implet. %u, "
        "simul %u, phasis %u\n", (i32)semen, n, casuum, r->turba.victi,
        r->turba.impletiones, summae, (i32)r->turba.phasis);
    CREDO_VERUM(harena_turba_peractum(&r->turba));
    CREDO_AEQUALIS_I32(gigantum, I);
    CREDO_VERUM(r->turba.impletiones > ZEPHYRUM);
    redde harena_turba_signatura(&r->turba)
        ^ pugna_signatura(&r->pugna);
}

interior vacuum
_sectio_iter (
    CredoContextus* c)
{
    CREDO_AEQUALIS_I32(_perficere(c, I, I, BREVES), _perficere(c, I, I,
        BREVES));
    (vacuum)_perficere(c, II, II, BREVES);
    (vacuum)_perficere(c, III, I, HARENA_TURBAE_SECUNDAE);
}

/* copia cum tempore crescit; creaturae extra conspectum nascuntur */
interior vacuum
_sectio_copia (
    CredoContextus* c)
{
    Res* r      = _parare(c, IV, I, HARENA_TURBAE_SECUNDAE);
    i32  prior  = ZEPHYRUM;
    i32  k;
    i32  n;

    per (k = ZEPHYRUM; k < HARENA_TURBAE_GRADUS; k++)
    {
        r->turba.tempus = (f32)k * 30.0f + 1.0f;
        CREDO_VERUM(harena_turba_copia(&r->turba, I) > prior);
        prior = harena_turba_copia(&r->turba, I);
    }
    CREDO_VERUM(prior >= C);
    /* athleta inviolabilis stans: omnes sedes copiae implentur */
    per (n = ZEPHYRUM; n < DCCC; n++)
    {
        r->pugna.athletae[ZEPHYRUM].vita   = V;
        r->pugna.athletae[ZEPHYRUM].tutum  = 1.0f;
        _gradus(r);
        CREDO_FALSUM(r->turba.eligit);
    }
    CREDO_VERUM(pugna_vivae(&r->pugna) + X > prior);
    printf("  simul vivae %u ex %u\n", pugna_vivae(&r->pugna), prior);
}

/* quod lusor in schirmo petit, ut tools/harena.c in mundum vertit */
interior vacuum
_baculum_tenere (
    Res* r,
    f32  dextrorsum,
    f32  sursum)
{
    i32 k;

    harena_directio_mundi(dextrorsum, sursum, &r->v[ZEPHYRUM].x,
        &r->v[ZEPHYRUM].z);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        _gradus(r);
    }
}

/* linea plena pugnam sistit; electio nodum dat et lineam auget */
interior vacuum
_sectio_electio (
    CredoContextus* c)
{
            Res* r = _parare(c, V, I, HARENA_TURBAE_SECUNDAE);
            i32  passus;
            i32  k;
    TurbaAuctus  dextra;

    r->turba.lucis        = r->turba.opus;
    r->v[ZEPHYRUM].ictus  = VERUM;
    _gradus(r);
    CREDO_VERUM(r->turba.eligit);
    CREDO_VERUM(r->turba.impleta);
    CREDO_AEQUALIS_I32(r->turba.oblatorum, TURBA_AUCTUS_OBLATI);
    CREDO_AEQUALIS_I32(r->turba.electus, I);
    passus = r->pugna.passus;
    /* bulla ab initio pressa nihil eligit */
    per (k = ZEPHYRUM; k < LX; k++)
    {
        _gradus(r);
    }
    CREDO_VERUM(r->turba.eligit);
    r->v[ZEPHYRUM].ictus = FALSUM;
    _gradus(r);
    /* baculus aut clavis per viam ludi ipsius: dextrorsum semel, quamvis
     * teneatur; sursum et deorsum nihil */
    _baculum_tenere(r, 1.0f, 0.0f);
    CREDO_AEQUALIS_I32(r->turba.electus, II);
    _baculum_tenere(r, 0.0f, 0.0f);
    _baculum_tenere(r, 0.0f, 1.0f);
    _baculum_tenere(r, 0.0f, -1.0f);
    CREDO_AEQUALIS_I32(r->turba.electus, II);
    _baculum_tenere(r, -1.0f, 0.0f);
    CREDO_AEQUALIS_I32(r->turba.electus, I);
    _baculum_tenere(r, 0.0f, 0.0f);
    _baculum_tenere(r, 0.6f, 0.0f);
    CREDO_AEQUALIS_I32(r->turba.electus, II);
    dextra                     = r->turba.oblati[II];
    /* ictus et iactus nihil eligunt, saltus solus */
    r->v[ZEPHYRUM].ictus       = VERUM;
    r->iactus[ZEPHYRUM].iacit  = VERUM;
    _gradus(r);
    CREDO_VERUM(r->turba.eligit);
    r->v[ZEPHYRUM].ictus   = FALSUM;
    r->v[ZEPHYRUM].saltus  = VERUM;
    _gradus(r);
    CREDO_FALSUM(r->turba.eligit);
    CREDO_VERUM(r->turba.electum);
    CREDO_AEQUALIS_I32(r->turba.aucta.gradus[dextra.genus], I);
    CREDO_AEQUALIS_I32(r->pugna.passus, passus);
    CREDO_VERUM(r->turba.opus > VIII);
    /* bulla iacendi perpetuo pressa saltum non impedit */
    r->v[ZEPHYRUM].saltus  = FALSUM;
    r->turba.lucis         = r->turba.opus;
    dum (!r->turba.eligit)
    {
        _gradus(r);
    }
    per (k = ZEPHYRUM; k < XL; k++)
    {
        _gradus(r);
    }
    CREDO_VERUM(r->turba.eligit);
    r->v[ZEPHYRUM].saltus = VERUM;
    _gradus(r);
    CREDO_FALSUM(r->turba.eligit);
}

/* omnes auctus sumi possunt: nullus bis nodus, nihil iam habitum */
/* digitus chartam ipsam tangit, sed non statim cum apparuit */
interior vacuum
_sectio_digitus (
    CredoContextus* c)
{
            Res* r = _parare(c, VII, I, BREVES);
    TurbaAuctus  media;
            i32  n;

    per (n = ZEPHYRUM; n < GRADUS_MAXIMI && !r->turba.eligit; n++)
    {
        r->turba.lucis = r->turba.opus;
        _gradus(r);
    }
    CREDO_VERUM(r->turba.eligit);
    CREDO_AEQUALIS_I32(r->turba.oblatorum, III);
    memset(r->v, ZEPHYRUM, magnitudo(r->v));
    CREDO_GRADUS("tactus primus nimis mature venit");
    harena_turba_tangere(&r->turba, I);
    _gradus(r);
    CREDO_VERUM(r->turba.eligit);
    dum (!harena_turba_tangenda(&r->turba))
    {
        _gradus(r);
    }
    CREDO_GRADUS("extra chartas nihil eligitur");
    harena_turba_tangere(&r->turba, r->turba.oblatorum);
    _gradus(r);
    CREDO_VERUM(r->turba.eligit);
    media = r->turba.oblati[I];
    harena_turba_tangere(&r->turba, I);
    _gradus(r);
    CREDO_FALSUM(r->turba.eligit);
    CREDO_VERUM(media.genus == r->turba.oblati[r->turba.electus].genus);
    CREDO_AEQUALIS_I32(r->turba.electus, I);
}

interior vacuum
_sectio_auctus (
    CredoContextus* c)
{
     TurbaAucta t;
    TurbaAuctus oblati[TURBA_AUCTUS_OBLATI];
            i32 habiti[TURBA_AUCTUS_NODORUM];
           Sors sors;
            i32 n;
            i32 k;
            i32 numerus = I;

    (vacuum)c;
    memset(habiti, ZEPHYRUM, magnitudo(habiti));
    habiti[TURBA_AUCTUS_GLANS] = I;
    sors_seminare(&sors, IX, I);
    turba_aucta_incipere(&t);
    per (n = ZEPHYRUM; n < CC && numerus > ZEPHYRUM; n++)
    {
        numerus = turba_auctus_offerre(&t, habiti, TURBA_AUCTUS_GLANS,
            FALSUM, &sors, oblati);
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            constans TurbaAuctus* a = &oblati[k];

            CREDO_VERUM(a->genus != TURBA_AUCTUS_COR);
            CREDO_VERUM(strlen(turba_auctus_titulus(a)) > ZEPHYRUM);
            CREDO_VERUM(strlen(turba_auctus_descriptio(a)) > ZEPHYRUM);
            CREDO_VERUM(k == ZEPHYRUM || a->genus != oblati[k - I].genus
                || a->nodus != oblati[k - I].nodus);
            si (a->genus < TURBA_AUCTUS_NODORUM)
            {
                i32 omnes = habiti[a->genus] | t.modi[a->genus];

                CREDO_AEQUALIS_I32(omnes & (I << a->nodus), ZEPHYRUM);
                CREDO_VERUM(a->nodus < IACTUS_RAMI || (omnes
                    & (I << (a->nodus - IACTUS_RAMI))) != ZEPHYRUM);
            }
        }
        si (numerus > ZEPHYRUM)
        {
            turba_auctum_sumere(&t, &oblati[n % numerus]);
        }
    }
    CREDO_AEQUALIS_I32(numerus, ZEPHYRUM);
    CREDO_AEQUALIS_I32(t.modi[TURBA_AUCTUS_GLANS] | I,
        (I << ARTES_NODI) - I);
}

interior vacuum
_sectio_duo (
    CredoContextus* c)
{
    Res* r = _parare(c, III, I, HARENA_TURBAE_SECUNDAE);
    i32  plena;

    CREDO_AEQUALIS_S32(r->pugna.athletae[ZEPHYRUM].vita, II);
    harena_turba_socium_ponere(&r->turba, &r->pugna, &r->mores, VERUM);
    CREDO_AEQUALIS_I32(r->pugna.athletarum, II);
    r->pugna.athletae[I].actus  = PUGNA_IACET;
    r->pugna.athletae[I].vita   = ZEPHYRUM;
    _gradus(r);
    CREDO_VERUM(r->pugna.exitus != PUGNA_PERDITA);
    r->pugna.athletae[ZEPHYRUM].actus  = PUGNA_IACET;
    r->pugna.athletae[ZEPHYRUM].vita   = ZEPHYRUM;
    _gradus(r);
    CREDO_VERUM(r->pugna.exitus == PUGNA_PERDITA);
    plena           = harena_turba_copia(&r->turba, II);
    r->turba.lucis  = I;
    harena_turba_resurgere(&r->turba, &r->pugna, &r->mores);
    /* clementia: vis nova statim, turba minor */
    CREDO_AEQUALIS_I32(r->turba.lapsus, I);
    CREDO_AEQUALIS_I32(r->turba.lucis, r->turba.opus);
    CREDO_MINOR_I32(harena_turba_copia(&r->turba, II), plena);
    CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].actus != PUGNA_IACET);
    harena_turba_socium_ponere(&r->turba, &r->pugna, &r->mores, FALSUM);
    CREDO_AEQUALIS_I32(r->pugna.athletarum, I);
}

interior vacuum
_sectio_frequentia (
    CredoContextus* c)
{
    s32 p;
    s32 quot = ZEPHYRUM;

    (vacuum)c;
    CREDO_VERUM(harena_turba_solum_est(IX, X, X, VIII));
    CREDO_VERUM(harena_turba_solum_est(IX, X, X, XVII));
    CREDO_FALSUM(harena_turba_solum_est(IX, X, IX, XVII));
    per (p = I; p <= LX; p++)
    {
        b32 est = harena_turba_solum_est(IX, X, X, p);

        CREDO_FALSUM(harena_turba_solum_est(ZEPHYRUM, X, X, p));
        CREDO_FALSUM(est && p % III == ZEPHYRUM);
        quot += (s32)est;
    }
    CREDO_VERUM(quot >= V);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "digitus", _sectio_digitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iter", _sectio_iter, NIHIL, NIHIL, NIHIL, NIHIL },
    { "copia", _sectio_copia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "electio", _sectio_electio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "auctus", _sectio_auctus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "duo", _sectio_duo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "frequentia", _sectio_frequentia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_turba", SECTIONES);
}
