/* probatio_stamen.c - Probationes strati platformae filorum
 * (stamen.h). Assertiones SOLUM in filo principali: credo fila non
 * novit. Fila probationis per structuram communem sub sera loquuntur.
 */
#include "latina.h"
#include "credo.h"
#include "stamen.h"
#include <stdio.h>
#include <string.h>

#define FILA       IV
#define GRADUS_NUMERUS  20000

nomen structura {
        StamenSera* sera;
      StamenSignum* signum;
               i32  numerus;     /* sub sera */
               i32  exspectant;  /* sub sera */
               i32  excitati;    /* sub sera */
               b32  licet;       /* sub sera */
    memoriae_index  nota;        /* sub sera */
} Commune;

interior vacuum
_scribere (
    vacuum* ctx)
{
    Commune* m = (Commune*)ctx;

    stamen_sera_claudere(m->sera);
    m->numerus  = XLII;
    m->nota     = stamen_currens();
    stamen_sera_aperire(m->sera);
}

interior vacuum
_augere (
    vacuum* ctx)
{
    Commune* m = (Commune*)ctx;
        i32  k;

    per (k = ZEPHYRUM; k < GRADUS_NUMERUS; k++)
    {
        stamen_sera_claudere(m->sera);
        m->numerus++;
        stamen_sera_aperire(m->sera);
    }
}

interior vacuum
_exspectare (
    vacuum* ctx)
{
    Commune* m = (Commune*)ctx;

    stamen_sera_claudere(m->sera);
    m->exspectant++;
    dum (!m->licet)
    {
        (vacuum)stamen_signum_exspectare(m->signum, m->sera, ZEPHYRUM);
    }
    m->excitati++;
    stamen_sera_aperire(m->sera);
}

interior b32
_commune (
    Commune* m)
{
    memset(m, ZEPHYRUM, magnitudo(*m));
    m->sera    = stamen_sera_creare();
    m->signum  = stamen_signum_creare();
    redde m->sera != NIHIL && m->signum != NIHIL;
}

interior vacuum
_commune_solvere (
    Commune* m)
{
    stamen_signum_destruere(m->signum);
    stamen_sera_destruere(m->sera);
}

/* exspecta donec @numerus fila in signo dormiunt (aut tempus exit) */
interior b32
_dormiunt (
    Commune* m,
        i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < 5000; k++)
    {
        b32 omnes;

        stamen_sera_claudere(m->sera);
        omnes = m->exspectant >= numerus;
        /* tempus breve: sera aperitur dum dormimus */
        si (!omnes)
        {
            (vacuum)stamen_signum_exspectare(m->signum, m->sera, I);
        }
        stamen_sera_aperire(m->sera);
        si (omnes)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_sectio_filum (
    CredoContextus* c)
{
           Commune  m;
            Stamen* s;
    memoriae_index  mea = stamen_currens();

    (vacuum)c;
    CREDO_NECESSE (_commune(&m));

    CREDO_GRADUS("nuclei saltem unus; nota fili constans");
    CREDO_MAIOR_I32 (stamen_nuclei(), ZEPHYRUM);
    CREDO_VERUM (mea == stamen_currens());

    CREDO_GRADUS("argumenta prava");
    CREDO_NIHIL (stamen_incipere(NIHIL, &m));
    stamen_iungere(NIHIL);
    stamen_sera_destruere(NIHIL);
    stamen_sera_claudere(NIHIL);
    stamen_sera_aperire(NIHIL);
    stamen_signum_destruere(NIHIL);
    stamen_signum_excitare(NIHIL);
    stamen_signum_omnes(NIHIL);
    CREDO_FALSUM (stamen_signum_exspectare(NIHIL, m.sera, I));
    CREDO_FALSUM (stamen_signum_exspectare(m.signum, NIHIL, I));

    CREDO_GRADUS("filum currit, iungitur, notam aliam habet");
    s = stamen_incipere(_scribere, &m);
    CREDO_NECESSE (s != NIHIL);
    stamen_iungere(s);
    CREDO_AEQUALIS_I32 (m.numerus, XLII);
    CREDO_VERUM (m.nota != mea);

    _commune_solvere(&m);
}

interior vacuum
_sectio_sera (
    CredoContextus* c)
{
    Commune  m;
     Stamen* fila[FILA];
        i32  k;
        i32  incepta = ZEPHYRUM;

    (vacuum)c;
    CREDO_NECESSE (_commune(&m));

    CREDO_GRADUS("quattuor fila sub sera augent: summa exacta");
    per (k = ZEPHYRUM; k < FILA; k++)
    {
        fila[k] = stamen_incipere(_augere, &m);
        incepta += fila[k] ? I : ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < FILA; k++)
    {
        stamen_iungere(fila[k]);
    }
    CREDO_AEQUALIS_I32 (incepta, FILA);
    CREDO_AEQUALIS_I32 (m.numerus, FILA * GRADUS_NUMERUS);

    _commune_solvere(&m);
}

interior vacuum
_sectio_signum (
    CredoContextus* c)
{
    Commune  m;
     Stamen* fila[FILA];
        i32  k;
        i32  excitati;
        b32  exiit = FALSUM;

    (vacuum)c;
    CREDO_NECESSE (_commune(&m));

    CREDO_GRADUS("tempus exit si nemo excitat");
    stamen_sera_claudere(m.sera);
    per (k = ZEPHYRUM; k < XX && !exiit; k++)
    {
        /* expergefactio spuria VERUM reddere potest: iteramus */
        exiit = !stamen_signum_exspectare(m.signum, m.sera, XX);
    }
    stamen_sera_aperire(m.sera);
    CREDO_VERUM (exiit);

    CREDO_GRADUS("tria fila dormiunt donec licet");
    per (k = ZEPHYRUM; k < III; k++)
    {
        fila[k] = stamen_incipere(_exspectare, &m);
        CREDO_NECESSE (fila[k] != NIHIL);
    }
    CREDO_VERUM (_dormiunt(&m, III));
    stamen_sera_claudere(m.sera);
    excitati = m.excitati;
    stamen_sera_aperire(m.sera);
    CREDO_AEQUALIS_I32 (excitati, ZEPHYRUM);

    CREDO_GRADUS("omnes: tria fila pergunt et iunguntur");
    stamen_sera_claudere(m.sera);
    m.licet = VERUM;
    stamen_signum_omnes(m.signum);
    stamen_sera_aperire(m.sera);
    per (k = ZEPHYRUM; k < III; k++)
    {
        stamen_iungere(fila[k]);
    }
    CREDO_AEQUALIS_I32 (m.excitati, III);

    CREDO_GRADUS("excitare: filum dormiens expergiscitur");
    m.licet         = FALSUM;
    m.exspectant    = ZEPHYRUM;
    m.excitati      = ZEPHYRUM;
    fila[ZEPHYRUM]  = stamen_incipere(_exspectare, &m);
    CREDO_NECESSE (fila[ZEPHYRUM] != NIHIL);
    CREDO_VERUM (_dormiunt(&m, I));
    stamen_sera_claudere(m.sera);
    m.licet = VERUM;
    stamen_signum_excitare(m.signum);
    stamen_sera_aperire(m.sera);
    stamen_iungere(fila[ZEPHYRUM]);
    CREDO_AEQUALIS_I32 (m.excitati, I);

    _commune_solvere(&m);
}

/* filum gradum suum notat donec ordinarius fit, aut tempus exit */
nomen structura {
      StamenSera* sera;
    StamenSignum* signum;
             b32  licet;          /* sub sera */
             b32  summissum;
} Gradus;

interior vacuum
_gradum_notare (
    vacuum* ctx)
{
    Gradus* g = (Gradus*)ctx;

    stamen_sera_claudere(g->sera);
    dum (!g->licet)
    {
        (vacuum)stamen_signum_exspectare(g->signum, g->sera, ZEPHYRUM);
    }
    stamen_sera_aperire(g->sera);
    g->summissum = stamen_summissum();
}

interior vacuum
_sectio_gradus (
    CredoContextus* c)
{
    i32 k;

    (vacuum)c;
    CREDO_VERUM (!stamen_summissum());
    CREDO_VERUM (!stamen_summittere(NIHIL, VERUM));
    per (k = ZEPHYRUM; k < III; k++)
    {
        Gradus  g;
        Stamen* s;
           b32  paruit = FALSUM;

        /* 0: intactum; I: summissum; II: summissum et redditum */
        memset(&g, ZEPHYRUM, magnitudo(g));
        g.sera    = stamen_sera_creare();
        g.signum  = stamen_signum_creare();
        CREDO_NECESSE (g.sera && g.signum);
        s = stamen_incipere(_gradum_notare, &g);
        CREDO_NECESSE (s != NIHIL);
        si (k > ZEPHYRUM)
        {
            paruit = stamen_summittere(s, VERUM);
        }
        si (k == II)
        {
            CREDO_VERUM (stamen_summittere(s, FALSUM) == paruit);
        }
        stamen_sera_claudere(g.sera);
        g.licet = VERUM;
        stamen_signum_omnes(g.signum);
        stamen_sera_aperire(g.sera);
        stamen_iungere(s);
        CREDO_VERUM (g.summissum == (k == I && paruit));
        stamen_signum_destruere(g.signum);
        stamen_sera_destruere(g.sera);
    }
    CREDO_VERUM (!stamen_summissum());
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "filum", _sectio_filum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "seram", _sectio_sera, NIHIL, NIHIL, NIHIL, NIHIL },
    { "signum", _sectio_signum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gradus", _sectio_gradus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("stamen", SECTIONES);
}
