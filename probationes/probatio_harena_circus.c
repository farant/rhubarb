/* probatio_harena_circus.c - solum circi: curricula omnia perfici
 * possunt, ordo, casus, limaces, initium, lusores duo */

#include "latina.h"
#include "credo.h"
#include "harena_acta.h"
#include "harena_circus.h"
#include "piscina.h"
#include "pugna.h"
#include <stdio.h>
#include <string.h>

#define SEMINA         VIII
#define GRADUS_MAXIMI  12000u

nomen structura {
     HarenaCircus circus;
            Pugna pugna;
       PugnaMores mores;
    VehiculiMores vehiculi;
    PugnaVoluntas v[PUGNA_ATHLETAE];
              b32 automaton[PUGNA_ATHLETAE];
              i32 lapsi;
              i32 torti;
              i32 capti;
} Res;

interior Res*
_parare (
    CredoContextus* c,
               i64  semen,
               s32  profunditas,
               i32  athletarum)
{
    Res* r = (Res*)piscina_allocare_ordinatum(c->piscina, magnitudo(*r),
        VIII);

    memset(r, ZEPHYRUM, magnitudo(*r));
    r->mores = pugna_mores_ordinarii();
    vehiculi_mores_ordinarii(&r->vehiculi);
    pugna_incipere(&r->pugna, &r->mores, 16.0f, 12.0f, athletarum, XI);
    CREDO_VERUM(harena_circus_incipere(&r->circus, &r->pugna, &r->mores,
        &r->vehiculi, semen, profunditas, c->piscina));
    redde r;
}

interior vacuum
_gradus (
    Res* r)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        si (r->automaton[k])
        {
            r->v[k] = harena_acta_voluntas(harena_circus_automaton(
                &r->circus, k));
        }
    }
    harena_circus_gradi(&r->circus, &r->pugna, &r->vehiculi, r->v);
    r->capti += r->circus.capti;
    per (k = ZEPHYRUM; k < HARENA_CIRCI_CURRUS; k++)
    {
        r->lapsi += (r->circus.currus[k].res & HARENA_CIRCUS_CECIDIT)
            ? I : ZEPHYRUM;
        r->torti += (r->circus.currus[k].res & HARENA_CIRCUS_TORTUS)
            ? I : ZEPHYRUM;
    }
}

interior i32
_perficere (
    Res* r)
{
    i32 n;

    per (n = ZEPHYRUM; n < GRADUS_MAXIMI
        && !harena_circus_peractum(&r->circus); n++)
    {
        _gradus(r);
    }
    redde n;
}

/* omnia semina, omnes formae: automaton metam attingit, et lusor
 * solus pedale premens saltem non haeret in aeternum */
interior vacuum
_sectio_perficiuntur (
    CredoContextus* c)
{
    i32 formae[HARENA_CIRCI_FORMAE];
    s32 profunda[III] = { 8, 20, 32 };
    i32 s;
    i32 k;

    memset(formae, ZEPHYRUM, magnitudo(formae));
    per (s = ZEPHYRUM; s < SEMINA * III; s++)
    {
        Res* r = _parare(c, (i64)s * XCVII + I, profunda[s % III], I);
        i32  n;

        r->automaton[ZEPHYRUM] = VERUM;
        formae[r->circus.campus.forma]++;
        n = _perficere(r);
        imprimere("  semen %2d forma %d via %.0f saltus %d glandes %d: "
            "%.1f s, locus %d, casus %d, torti %d, capti %d\n",
            (integer)s,
            (integer)r->circus.campus.forma,
            (duplex)r->circus.campus.via.longitudo,
            (integer)r->circus.campus.saltuum,
            (integer)r->circus.campus.glandium, (duplex)n / 60.0,
            (integer)r->circus.currus[ZEPHYRUM].ordo + I,
            (integer)r->lapsi, (integer)r->torti, (integer)r->capti);
        CREDO_VERUM(harena_circus_peractum(&r->circus));
        CREDO_VERUM(r->circus.campus.glandium >= X);
        CREDO_VERUM(r->circus.campus.saltuum >= I);
        CREDO_VERUM(r->capti >= harena_circi_praemium(
            r->circus.currus[ZEPHYRUM].ordo));
        CREDO_VERUM(r->pugna.athletae[ZEPHYRUM].vita > ZEPHYRUM);
    }
    per (k = ZEPHYRUM; k < HARENA_CIRCI_FORMAE; k++)
    {
        CREDO_VERUM(formae[k] > ZEPHYRUM);
    }
}

/* ordines semper permutatio 0 .. V */
interior vacuum
_sectio_ordo (
    CredoContextus* c)
{
    Res* r = _parare(c, XXIII, 8, I);
    i32  n;
    i32  k;
    i32  notae;

    CREDO_AEQUALIS_I32(r->circus.currus[ZEPHYRUM].ordo, V);
    r->automaton[ZEPHYRUM] = VERUM;
    per (n = ZEPHYRUM; n < 3000u; n++)
    {
        _gradus(r);
        notae = ZEPHYRUM;
        per (k = ZEPHYRUM; k < HARENA_CIRCI_CURRUS; k++)
        {
            notae |= I << r->circus.currus[k].ordo;
        }
        si (notae != LXIII)
        {
            frange;
        }
    }
    CREDO_AEQUALIS_I32(n, 3000u);
}

/* nemo ante signum movetur; pedale in tempore impellit, prius non */
interior vacuum
_sectio_initium (
    CredoContextus* c)
{
    i32 modus;
    i32 n;

    per (modus = ZEPHYRUM; modus < II; modus++)
    {
        Res* r = _parare(c, XXIII, 8, I);
        f32  s = r->circus.currus[ZEPHYRUM].progressus;

        per (n = ZEPHYRUM; n < HARENA_CIRCI_PRAELUDIUM - I; n++)
        {
            r->v[ZEPHYRUM].saltus = modus == ZEPHYRUM
                || n > HARENA_CIRCI_PRAELUDIUM - XX;
            _gradus(r);
        }
        CREDO_F32_PROXIMUS(r->circus.currus[ZEPHYRUM].progressus, s,
            0.1f);
        _gradus(r);
        _gradus(r);
        CREDO_AEQUALIS_I32(r->circus.currus[ZEPHYRUM].corpus.impulsus
            > 0.0f, modus);
    }
}

interior vacuum
_sectio_casus (
    CredoContextus* c)
{
                   Res* r = _parare(c, XXIII, 8, I);
    HarenaCircusCurrus* q = &r->circus.currus[ZEPHYRUM];
                   i32  n;
                   b32  cecidit  = FALSUM;
                   b32  rediit   = FALSUM;

    r->automaton[ZEPHYRUM] = VERUM;
    per (n = ZEPHYRUM; n < 600u; n++)
    {
        _gradus(r);
    }
    q->corpus.glandes = V;
    q->corpus.locus.y -= 9.0f;
    per (n = ZEPHYRUM; n < CXX; n++)
    {
        _gradus(r);
        cecidit  = cecidit || (q->res & HARENA_CIRCUS_CECIDIT);
        rediit   = rediit || (q->res & HARENA_CIRCUS_REDIIT);
    }
    CREDO_VERUM(cecidit);
    CREDO_VERUM(rediit);
    CREDO_VERUM(q->corpus.tactae > ZEPHYRUM);
    CREDO_VERUM(q->corpus.glandes < V);
}

/* limax contorquet; impulsus eum sternit */
interior vacuum
_sectio_limax (
    CredoContextus* c)
{
    i32 modus;

    per (modus = ZEPHYRUM; modus < II; modus++)
    {
                        Res* r = _parare(c, XXIII, 8, I);
         HarenaCircusCurrus* q = &r->circus.currus[ZEPHYRUM];
              PugnaCreatura* l = &r->pugna.creaturae[ZEPHYRUM];
                        i32  n;

        CREDO_VERUM(r->circus.campus.limacum >= I);
        per (n = ZEPHYRUM; n < 230u; n++)
        {
            _gradus(r);
        }
        CREDO_VERUM(l->adest);
        q->corpus.locus      = stereometria_vector(l->x, l->y, l->z);
        q->corpus.locus.y    += 0.5f;
        q->corpus.vestigium  = -I;       /* alibi in via */
        q->corpus.impulsus   = modus ? 1.0f : 0.0f;
        _gradus(r);
        CREDO_VERUM((q->res & (modus ? HARENA_CIRCUS_LIMACEM
            : HARENA_CIRCUS_TORTUS)) != ZEPHYRUM);
        CREDO_AEQUALIS_I32(l->motus, PUGNA_MORITUR);
        CREDO_AEQUALIS_I32(q->corpus.contorsio > 0.0f, I - modus);
    }
}

/* duo: finis ambos exspectat; discedens currum aemulo reddit */
interior vacuum
_sectio_duo (
    CredoContextus* c)
{
    Res* r = _parare(c, V, 8, II);

    r->automaton[ZEPHYRUM]  = VERUM;
    r->automaton[I]         = VERUM;
    (vacuum)_perficere(r);
    CREDO_VERUM(harena_circus_peractum(&r->circus));
    CREDO_VERUM(r->circus.currus[I].meta > ZEPHYRUM);
    r                       = _parare(c, V, 8, II);
    r->automaton[ZEPHYRUM]  = VERUM;
    harena_circus_socium_ponere(&r->circus, &r->pugna, &r->mores,
        FALSUM);
    (vacuum)_perficere(r);
    CREDO_VERUM(harena_circus_peractum(&r->circus));
}

interior vacuum
_sectio_sola (
    CredoContextus* c)
{
    s32 p;

    (vacuum)c;
    per (p = I; p < XL; p++)
    {
        CREDO_AEQUALIS_I32(harena_circus_solum_est(III, II, II, p),
            p == 8 || p == 20 || p == 32);
        CREDO_FALSUM(harena_circus_solum_est(III, II, ZEPHYRUM, p));
    }
}

/* idem semen, eadem bita: in omni systemate numerus idem */
interior vacuum
_sectio_bita (
    CredoContextus* c)
{
                     Res* r      = _parare(c, XXIII, 8, I);
                     i32  summa  = 2166136261u;
                     i32  n;
                     i32  k;
                     i32  j;
    insignatus character  octeti[XII];

    r->automaton[ZEPHYRUM] = VERUM;
    per (n = ZEPHYRUM; n < 3600u; n++)
    {
        _gradus(r);
        per (k = ZEPHYRUM; k < HARENA_CIRCI_CURRUS; k++)
        {
            memcpy(octeti, &r->circus.currus[k].corpus.locus, XII);
            per (j = ZEPHYRUM; j < XII; j++)
            {
                summa = (summa ^ (i32)octeti[j]) * 16777619u;
            }
        }
    }
    imprimere("  bita circi: %08x\n", (insignatus integer)summa);
    CREDO_AEQUALIS_I32(summa, 0x9336ee15u);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "perficiuntur", _sectio_perficiuntur, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "ordo", _sectio_ordo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "initium", _sectio_initium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "casus", _sectio_casus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "limax", _sectio_limax, NIHIL, NIHIL, NIHIL, NIHIL },
    { "duo", _sectio_duo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sola", _sectio_sola, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bita", _sectio_bita, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_circus", SECTIONES);
}
