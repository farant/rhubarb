/* probatio_harena_ordo.c - ordo solorum: fixa, vices, condiciones */

#include "latina.h"
#include "credo.h"
#include "harena_ordo.h"
#include <stdio.h>
#include <string.h>

#define SEMINA  2000u
#define IMUM    50                     /* solum ultimum probatum */

/* genera omnia, lusor omnia potest */
interior HarenaOrdoMores
_omnia (vacuum)
{
    HarenaOrdoMores m;
                i32 k;

    memset(&m, ZEPHYRUM, magnitudo(m));
    per (k = ZEPHYRUM; k < HARENA_ORDO_GENERA; k++)
    {
        m.intervalla[k] = VI;
    }
    m.intervalla[HARENA_DESCENSUS_FURTUM]  = IX;
    m.intervalla[HARENA_DESCENSUS_TURBA]   = IX;
    m.saltus_per                           = III;
    m.carrus_per                           = II;
    m.athletarum                           = I;
    m.asseclae                             = V;
    m.puncta                               = XX;
    m.turba_puncta                         = X;
    redde m;
}

/* ludus et castellum in eadem mensa sunt, bella ambo bella */
interior i32
_familia (
    HarenaDescensusLocus locus)
{
    redde locus == HARENA_DESCENSUS_LUDICRUM
        ? (i32)HARENA_DESCENSUS_VORAGO
        : locus == HARENA_DESCENSUS_BELLUM_ALTUM
        ? (i32)HARENA_DESCENSUS_BELLUM : (i32)locus;
}

/* descensus totus in @sola (ab indice I) */
interior vacuum
_descendere (
                         i64  semen,
    constans HarenaOrdoMores* m,
        HarenaDescensusLocus* sola)
{
    HarenaOrdoSolorum o;
                  s32 k;

    harena_ordo_incipere(&o, semen);
    per (k = I; k <= IMUM; k++)
    {
        sola[k] = harena_ordo_locus(&o, m, k);
        harena_ordo_notare(&o, m, k, sola[k]);
    }
}

interior vacuum
_sectio_fixa (
    CredoContextus* c)
{
     HarenaOrdoMores m      = _omnia();
HarenaDescensusLocus sola[IMUM + I];
                 i32 mala   = ZEPHYRUM;
                 i64 semen;
                 s32 k;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
        _descendere(semen, &m, sola);
        per (k = I; k <= IMUM; k++)
        {
            b32 carrus   = k % VI == V;
            b32 solitum  = k == I || k % III == ZEPHYRUM;

            mala += (sola[k] == HARENA_DESCENSUS_CARRUS) != carrus;
            mala += solitum && sola[k] != HARENA_DESCENSUS_HYPOGEUM;
            mala += harena_ordo_vicis_est(&m, k)
                != (!carrus && !solitum);
        }
    }
    CREDO_AEQUALIS_I32(mala, ZEPHYRUM);
}

interior vacuum
_sectio_vices (
    CredoContextus* c)
{
     HarenaOrdoMores m         = _omnia();
HarenaDescensusLocus sola[IMUM + I];
                 i32 continua  = ZEPHYRUM;
                 i32 praecox   = ZEPHYRUM;
                 i32 absunt    = ZEPHYRUM;
                 i32 similes   = ZEPHYRUM;
                 i32 census[HARENA_ORDO_GENERA][IMUM + I];
                 i64 semen;
                 i32 g;
                 s32 k;

    (vacuum)c;
    memset(census, ZEPHYRUM, magnitudo(census));
    per (semen = I; semen <= SEMINA; semen++)
    {
        i32 prior   = HARENA_ORDO_GENERA;
        b32 bellum  = FALSUM;
        i32 visa    = ZEPHYRUM;

        _descendere(semen, &m, sola);
        per (k = I; k <= IMUM; k++)
        {
            census[sola[k]][k]++;
            visa |= I << (i32)sola[k];
            si (k == XXV)
            {
                absunt += visa != (I << HARENA_ORDO_GENERA) - I;
            }
            si (!harena_ordo_vicis_est(&m, k))
            {
                perge;
            }
            continua  += _familia(sola[k]) == prior;
            prior     = _familia(sola[k]);
            praecox   += sola[k] == HARENA_DESCENSUS_BELLUM && k < VII;
            praecox   += sola[k] == HARENA_DESCENSUS_CIRCUS && k < IV;
            praecox   += sola[k] == HARENA_DESCENSUS_LUDICRUM && k < IV;
            praecox   += sola[k] == HARENA_DESCENSUS_HYPOGEUM
                && k < VII;
            praecox   += sola[k] == HARENA_DESCENSUS_BELLUM_ALTUM
                && (k < X || !bellum);
            bellum    = bellum || sola[k] == HARENA_DESCENSUS_BELLUM;
        }
    }
    per (k = I; k <= XXII; k++)
    {
        imprimere("ordo: solum %2d:", k);
        per (g = ZEPHYRUM; g < HARENA_ORDO_GENERA; g++)
        {
            imprimere(" %3u", census[g][k] * C / SEMINA);
        }
        imprimere("\n");
    }
    CREDO_AEQUALIS_I32(continua, ZEPHYRUM);
    CREDO_AEQUALIS_I32(praecox, ZEPHYRUM);
    /* nullum genus in vice ulla certum aut diu absens */
    per (k = VII; k <= IMUM; k++)
    {
        per (g = ZEPHYRUM; harena_ordo_vicis_est(&m, k)
            && g < HARENA_ORDO_GENERA; g++)
        {
            similes += census[g][k] > SEMINA / II;
        }
    }
    CREDO_AEQUALIS_I32(similes, ZEPHYRUM);
    imprimere("ordo: ante solum XXV aliquid abest in %u ex %u\n",
        absunt, SEMINA);
}

interior vacuum
_sectio_condiciones (
    CredoContextus* c)
{
HarenaDescensusLocus sola[IMUM + I];
     HarenaOrdoMores m;
                 i32 mala     = ZEPHYRUM;
                 i32 secunda  = ZEPHYRUM;
                 i32 turbae   = ZEPHYRUM;
                 i32 primae   = ZEPHYRUM;
                 i64 semen;
                 s32 k;

    (vacuum)c;
    per (semen = I; semen <= SEMINA; semen++)
    {
        /* sine bestiola, sine punctis */
        m           = _omnia();
        m.asseclae  = ZEPHYRUM;
        m.puncta    = IX;
        _descendere(semen, &m, sola);
        per (k = I; k <= IMUM; k++)
        {
            mala += sola[k] == HARENA_DESCENSUS_FURTUM;
            mala += sola[k] == HARENA_DESCENSUS_TURBA;
        }
        /* turba puncta non petit: venit, et iam in solo II */
        m.turba_puncta  = ZEPHYRUM;
        m.puncta        = ZEPHYRUM;
        _descendere(semen, &m, sola);
        primae += sola[II] == HARENA_DESCENSUS_TURBA;
        per (k = I; k <= X; k++)
        {
            turbae += sola[k] == HARENA_DESCENSUS_TURBA;
        }
        /* duo ludunt */
        m             = _omnia();
        m.athletarum  = II;
        _descendere(semen, &m, sola);
        per (k = I; k <= IMUM; k++)
        {
            mala += sola[k] == HARENA_DESCENSUS_FURTUM;
        }
        /* bestiola prima: solum II aut IV */
        m           = _omnia();
        m.asseclae  = I;
        _descendere(semen, &m, sola);
        mala     += sola[II] != HARENA_DESCENSUS_FURTUM
            && sola[IV] != HARENA_DESCENSUS_FURTUM;
        secunda  += sola[II] == HARENA_DESCENSUS_FURTUM;
    }
    CREDO_AEQUALIS_I32(mala, ZEPHYRUM);
    CREDO_MAIOR_I32(primae, SEMINA / XX);
    CREDO_MAIOR_I32(turbae, SEMINA / III);
    CREDO_MAIOR_I32(secunda, SEMINA / III);
    CREDO_MINOR_I32(secunda, II * SEMINA / III);
}

/* bestiola in solo IX empta: praeterita manent, vicis proxima furtum */
interior vacuum
_sectio_mutatus (
    CredoContextus* c)
{
            HarenaOrdoMores sine  = _omnia();
            HarenaOrdoMores cum   = _omnia();
       HarenaDescensusLocus sola[IMUM + I];
          HarenaOrdoSolorum o;
                        i32 mala     = ZEPHYRUM;
                        i64 semen;
                        s32 k;

    (vacuum)c;
    sine.asseclae  = ZEPHYRUM;
    cum.asseclae   = I;
    per (semen = I; semen <= SEMINA; semen++)
    {
        i32 prior = HARENA_ORDO_GENERA;

        _descendere(semen, &sine, sola);
        harena_ordo_incipere(&o, semen);
        per (k = I; k <= IMUM; k++)
        {
            constans HarenaOrdoMores* m = k < X ? &sine : &cum;
                HarenaDescensusLocus  l = harena_ordo_locus(&o, m, k);

            mala += k < X && l != sola[k];
            mala += k == X && l != HARENA_DESCENSUS_FURTUM;
            harena_ordo_notare(&o, m, k, l);
            si (harena_ordo_vicis_est(m, k))
            {
                mala   += _familia(l) == prior;
                prior  = _familia(l);
            }
        }
    }
    CREDO_AEQUALIS_I32(mala, ZEPHYRUM);
}

/* ex solo quolibet recta: idem ac descendenti */
interior vacuum
_sectio_idem (
    CredoContextus* c)
{
            HarenaOrdoMores m     = _omnia();
       HarenaDescensusLocus sola[IMUM + I];
       HarenaDescensusLocus altera[IMUM + I];
          HarenaOrdoSolorum o;
                        i32 mala = ZEPHYRUM;
                        i32 alia = ZEPHYRUM;
                        i64 semen;
                        s32 k;

    (vacuum)c;
    per (semen = I; semen <= C; semen++)
    {
        _descendere(semen, &m, sola);
        _descendere(semen + I, &m, altera);
        alia += memcmp(sola, altera, magnitudo(*sola) * (IMUM + I))
            != ZEPHYRUM;
        harena_ordo_incipere(&o, semen);
        per (k = IMUM; k >= I; k--)
        {
            mala += harena_ordo_locus(&o, &m, k) != sola[k];
        }
        /* sursum reditus: ab initio */
        harena_ordo_notare(&o, &m, XX, sola[XX]);
        mala += harena_ordo_locus(&o, &m, IV) != sola[IV];
        mala += harena_ordo_locus(&o, &m, XXII) != sola[XXII];
    }
    CREDO_AEQUALIS_I32(mala, ZEPHYRUM);
    CREDO_MAIOR_I32(alia, XC);
}

/* mores vacui: hypogeum solum; unum genus: tamen numquam continuum */
interior vacuum
_sectio_vacui (
    CredoContextus* c)
{
     HarenaOrdoMores m;
HarenaDescensusLocus sola[IMUM + I];
                 i32 mala  = ZEPHYRUM;
                 i64 semen;
                 s32 k;

    (vacuum)c;
    memset(&m, ZEPHYRUM, magnitudo(m));
    m.athletarum = I;
    _descendere(VII, &m, sola);
    per (k = I; k <= IMUM; k++)
    {
        mala += sola[k] != HARENA_DESCENSUS_HYPOGEUM;
    }
    m.intervalla[HARENA_DESCENSUS_VORAGO] = VI;
    per (semen = I; semen <= C; semen++)
    {
        _descendere(semen, &m, sola);
        mala += sola[II] != HARENA_DESCENSUS_VORAGO;
        mala += sola[IV] != HARENA_DESCENSUS_HYPOGEUM;
        mala += sola[V] != HARENA_DESCENSUS_VORAGO;
    }
    CREDO_AEQUALIS_I32(mala, ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "fixa", _sectio_fixa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vices", _sectio_vices, NIHIL, NIHIL, NIHIL, NIHIL },
    { "condiciones", _sectio_condiciones, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mutatus", _sectio_mutatus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "idem", _sectio_idem, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vacui", _sectio_vacui, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("harena_ordo", SECTIONES);
}
