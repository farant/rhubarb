/* probatio_pernox.c - castra: quaestio, nox, mane semel */
#include "latina.h"
#include "credo.h"
#include "pernox.h"

hic_manens Pernox NOX;

/* ad finem currit; @mane, @sedere: quotiens eventa venerint */
interior s64
_currere (
     s64  gradus,
     i32* sedere,
     i32* mane,
     b32* velum_nigrum)
{
    s64 ms = 0;

    *sedere        = ZEPHYRUM;
    *mane          = ZEPHYRUM;
    *velum_nigrum  = VERUM;
    dum (ms < 120000)
    {
        PernoxEventum e = pernox_promovere(&NOX, gradus);

        ms += gradus;
        si (e == PERNOX_SEDERE_INCIPIT || e == PERNOX_MANE_FIT)
        {
            *velum_nigrum = *velum_nigrum && NOX.velum == 1.0f;
            si (e == PERNOX_MANE_FIT)
            {
                (*mane)++;
            }
            alioquin
            {
                (*sedere)++;
            }
        }
        si (e == PERNOX_FINITA)
        {
            redde ms;
        }
    }
    redde -1;
}

interior vacuum
_sectio_quaestio (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_GRADUS("negata: nihil fit, tempore quolibet");
    pernoctem_rogare(&NOX);
    CREDO_VERUM(NOX.status == PERNOX_ROGAT);
    CREDO_VERUM(NOX.ita);
    CREDO_VERUM(pernox_promovere(&NOX, 5000) == PERNOX_NIHIL);
    pernoctem_eligere(&NOX, FALSUM);
    CREDO_FALSUM(pernoctem_confirmare(&NOX, 12.0f));
    CREDO_VERUM(NOX.status == PERNOX_ABEST);
    CREDO_VERUM(pernox_promovere(&NOX, 5000) == PERNOX_NIHIL);
    CREDO_FALSUM(pernoctem_confirmare(&NOX, 12.0f));

    CREDO_GRADUS("coepta iam negari non potest");
    pernoctem_rogare(&NOX);
    CREDO_VERUM(pernoctem_confirmare(&NOX, 12.0f));
    pernoctem_negare(&NOX);
    CREDO_VERUM(NOX.status == PERNOX_CLAUDITUR);
}

interior vacuum
_sectio_cursus (
    CredoContextus* c)
{
    hic_manens constans s64 GRADUS[III] = { 1, 16, 100 };
                        i32 k;
                        i32 sedere;
                        i32 mane;
                        b32 nigrum;

    (vacuum)c;
    CREDO_GRADUS("gradus quivis: focus semel, mane semel, sub nigro");
    per (k = ZEPHYRUM; k < III; k++)
    {
        s64 ms;

        pernoctem_rogare(&NOX);
        (vacuum)pernoctem_confirmare(&NOX, 14.0f);
        ms = _currere(GRADUS[k], &sedere, &mane, &nigrum);
        CREDO_VERUM(ms > 10000 && ms < 16000);
        CREDO_AEQUALIS_I32(sedere, I);
        CREDO_AEQUALIS_I32(mane, I);
        CREDO_VERUM(nigrum);
        CREDO_VERUM(NOX.velum == 0.0f);
        CREDO_VERUM(NOX.status == PERNOX_ABEST);
    }

    CREDO_GRADUS("mora longa (fenestra tecta) velum non transilit");
    pernoctem_rogare(&NOX);
    (vacuum)pernoctem_confirmare(&NOX, 14.0f);
    CREDO_VERUM(pernox_promovere(&NOX, 60000) == PERNOX_NIHIL);
    CREDO_VERUM(NOX.velum < 0.2f);

    CREDO_GRADUS("transilita brevior est, mane tamen semel fit");
    pernoctem_rogare(&NOX);
    (vacuum)pernoctem_confirmare(&NOX, 14.0f);
    pernoctem_transilire(&NOX);
    CREDO_VERUM(NOX.status == PERNOX_CLAUDITUR);
    dum (pernox_promovere(&NOX, 16) != PERNOX_SEDERE_INCIPIT)
    {
        ;
    }
    pernoctem_transilire(&NOX);
    pernoctem_transilire(&NOX);
    CREDO_VERUM(_currere(16, &sedere, &mane, &nigrum) < 5000);
    CREDO_AEQUALIS_I32(mane, I);
}

interior vacuum
_sectio_horae (
    CredoContextus* c)
{
    /* hora, horae ad mane, dies numerati */
    hic_manens constans f32 HORAE[VIII]     = {
        2.0f, 12.0f, 23.5f, 0.0f, 4.99f, 5.0f, 5.5f, 7.0f
    };
    hic_manens constans f32 AD_MANE[VIII]   = {
        5.0f, 19.0f, 7.5f, 7.0f, 2.01f, 2.0f, 1.5f, 24.0f
    };
    hic_manens constans i32 NUMERATI[VIII]  = {
        I, I, I, I, I, ZEPHYRUM, ZEPHYRUM, I
    };
    i32 k;

    (vacuum)c;
    CREDO_GRADUS("mane proximum; dies ut cum exspectatur");
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 horae;

        pernoctem_rogare(&NOX);
        (vacuum)pernoctem_confirmare(&NOX, HORAE[k]);
        horae = pernoctis_horae(&NOX);
        CREDO_VERUM(horae > AD_MANE[k] - 0.01f
            && horae < AD_MANE[k] + 0.01f);
        CREDO_AEQUALIS_I32(pernoctis_dies(&NOX), NUMERATI[k]);
    }

    CREDO_GRADUS("scaena semper nocte est");
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        i32 n = ZEPHYRUM;

        pernoctem_rogare(&NOX);
        (vacuum)pernoctem_confirmare(&NOX, HORAE[k]);
        dum (NOX.status != PERNOX_MANE && n < M)
        {
            (vacuum)pernox_promovere(&NOX, 50);
            si (NOX.status == PERNOX_SEDET)
            {
                CREDO_VERUM(NOX.hora >= 20.0f || NOX.hora <= 5.1f);
            }
            n++;
        }
        CREDO_VERUM(NOX.hora == PERNOCTIS_MANE);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "quaestio", _sectio_quaestio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cursus", _sectio_cursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "horae", _sectio_horae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("pernox", SECTIONES);
}
