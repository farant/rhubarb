/* probatio_silva_forma_hospitis.c - forma hospitis in semantica
 * (officina M6 gradus 2, opus 1): magnitudines et typi qui ab hospite
 * pendent. Valores "windows" in machina vera mensi sunt (cl 19.52,
 * 2026-12-19; vide silva_c89_semantica.worklog.md). */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "silva_token.h"
#include "silva_nodus.h"
#include "silva_parsare.h"
#include "silva_contextus.h"
#include "silva_commissio.h"
#include "silva_c89_oraculum.h"
#include "silva_tabulae_c89.h"
#include "silva_c89_semantica.h"
#include "silva_lexicon_hospitis.h"
#include "credo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* fons unus pro omni hospite: initiator declarationis N = casus N */
hic_manens constans character* FONS =
    "struct s { char c; long l; };\n"                    /* 0 */
    "char acies[4];\n"                                   /* 1 */
    "unsigned int u;\n"                                  /* 2 */
    "long lg;\n"                                         /* 3 */
    "long long m0 = sizeof(long);\n"                     /* 4 */
    "long long m1 = sizeof(struct s);\n"                 /* 5 */
    "long long m2 = sizeof(long double);\n"              /* 6 */
    "long long l0 = 2147483647;\n"                       /* 7 */
    "long long l1 = 2147483648;\n"                       /* 8 */
    "long long l2 = 4294967296;\n"                       /* 9 */
    "long long l3 = 0x80000000;\n"                       /* 10 */
    "long long l4 = 0x100000000;\n"                      /* 11 */
    "long long l5 = 2147483648L;\n"                      /* 12 */
    "long long l6 = 4294967296U;\n"                      /* 13 */
    "long long l7 = 4294967296L;\n"                      /* 14 */
    "long long c0 = (long)0x100000000;\n"                /* 15 */
    "long long c1 = (unsigned long)0x1ffffffff;\n"       /* 16 */
    "long long d0 = &acies[3] - &acies[0];\n"            /* 17 */
    "long long d1 = sizeof(int);\n"                      /* 18 */
    "long long d2 = sizeof acies;\n"                     /* 19 */
    "long long x0 = lg + u;\n";                          /* 20 */

#define SINE_VALORE (-I)

nomen structura {
    i32 index;        /* declaratio in filo */
    s32 primitivum;   /* typus initiatoris expectatus */
    s64 valor;        /* valor constans expectatus aut SINE_VALORE */
} CasusFormae;

interior constans SilvaNodus*
_nodus (
    constans SilvaParsura* parsura,
                      i32  index)
{
    SilvaValor* e = silva_valor_lista_obtinere(
        parsura->commissio->radix, index);

    si (e == NIHIL || e->genus != SILVA_VALOR_NODUS)
    {
        redde NIHIL;
    }
    redde e->datum.nodus;
}

interior constans SilvaNodus*
_initiator_declarationis (
    constans SilvaNodus* declaratio)
{
    SilvaValor declaratores;
           i32 i;
           i32 m;

    si (   declaratio        == NIHIL
        || declaratio->genus != (s32)SILVA_C89_GENUS_DECLARATIO)
    {
        redde NIHIL;
    }
    declaratores  = silva_c89_declaratio_declaratores(declaratio);
    m             = (i32)silva_valor_lista_numerus(declaratores);
    per (i = ZEPHYRUM; i < m; i++)
    {
        SilvaValor* dv = silva_valor_lista_obtinere(declaratores, i);

        si (   dv != NIHIL && dv->genus == SILVA_VALOR_NODUS
            && dv->datum.nodus->genus
                == (s32)SILVA_C89_GENUS_DECLARATOR_INITIATUS)
        {
            SilvaValor init_v =
                silva_c89_declarator_initiatus_initiator(
                    dv->datum.nodus);

            si (init_v.genus == SILVA_VALOR_NODUS)
            {
                redde init_v.datum.nodus;
            }
        }
    }
    redde NIHIL;
}

/* primitivum typi (qualificatoribus exutis) aut -I */
interior s32
_primitivum_typi (
    constans TypusC89* t)
{
    dum (t != NIHIL && t->genus == TYPUS_C89_QUALIFICATUS)
    {
        t = t->datum.qualificatus.internum;
    }
    si (t == NIHIL || t->genus != TYPUS_C89_PRIMITIVUS)
    {
        redde -I;
    }
    redde t->datum.primitivum;
}

/* FONS analysat sub forma currente et casus confert */
interior vacuum
_casus_probare (
                Piscina* piscina,
    constans CasusFormae* casus_omnes,
                    i32  numerus)
{
      SilvaParsura* parsura;
    SilvaSemantica* sem;
               i32  i;

    parsura = silva_c89_parsare(piscina, "forma.c", FONS,
        (i32)strlen(FONS), NIHIL);
    CREDO_NON_NIHIL (parsura);
    CREDO_AEQUALIS_I32 (parsura->numerus_errorum, ZEPHYRUM);
    sem = silva_c89_semantica_analysare(piscina, parsura);
    CREDO_NON_NIHIL (sem);
    si (parsura == NIHIL || sem == NIHIL)
    {
        redde;
    }
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        constans CasusFormae* c = &casus_omnes[i];
         constans SilvaNodus* init =
             _initiator_declarationis(_nodus(parsura, c->index));
                        s64 valor = -II;

        imprimere("  casus %d\n", (integer)c->index);
        CREDO_NON_NIHIL (init);
        si (init == NIHIL)
        {
            perge;
        }
        CREDO_AEQUALIS_S32 (
            _primitivum_typi(silva_c89_typus_expressionis(sem, init)),
            c->primitivum);
        si (c->valor != SINE_VALORE)
        {
            CREDO_VERUM (silva_c89_constans_aestimare(sem, init,
                &valor));
            CREDO_VERUM (valor == c->valor);
        }
    }
}

s32 principale (vacuum)
{
    Piscina* piscina;
        b32  praeteritus;

    piscina = piscina_generare_dynamicum("probatio_forma_hospitis",
        16777216);
    si (!piscina)
    {
        imprimere("FRACTA: piscina\n");
        redde I;
    }
    credo_aperire(piscina);


    /* ==================================================
     * PROBARE: tabula formarum - tres hospites nominati
     * ================================================== */

    {
        constans SilvaFormaHospitis* f;

        imprimere("\n--- Probans tabulam formarum ---\n");
        f = silva_c89_forma_hospitis("macos");
        CREDO_NON_NIHIL (f);
        si (f != NIHIL)
        {
            CREDO_AEQUALIS_I32 (f->magnitudo_longi, VIII);
            CREDO_AEQUALIS_I32 (f->magnitudo_duplicis_longi, VIII);
            CREDO_AEQUALIS_S32 (f->primitivum_magnitudinis,
                (s32)PRIMITIVUM_LONGUS_INSIGNATUM);
            CREDO_AEQUALIS_S32 (f->primitivum_differentiae,
                (s32)PRIMITIVUM_LONGUS);
        }
        f = silva_c89_forma_hospitis("linux");
        CREDO_NON_NIHIL (f);
        si (f != NIHIL)
        {
            CREDO_AEQUALIS_I32 (f->magnitudo_longi, VIII);
            /* lacuna gradus I manet (verum: XVI) - opus 3 quaerit */
            CREDO_AEQUALIS_I32 (f->magnitudo_duplicis_longi, VIII);
            CREDO_AEQUALIS_S32 (f->primitivum_magnitudinis,
                (s32)PRIMITIVUM_LONGUS_INSIGNATUM);
            CREDO_AEQUALIS_S32 (f->primitivum_differentiae,
                (s32)PRIMITIVUM_LONGUS);
        }
        f = silva_c89_forma_hospitis("windows");
        CREDO_NON_NIHIL (f);
        si (f != NIHIL)
        {
            CREDO_AEQUALIS_I32 (f->magnitudo_longi, IV);
            CREDO_AEQUALIS_I32 (f->magnitudo_duplicis_longi, VIII);
            CREDO_AEQUALIS_S32 (f->primitivum_magnitudinis,
                (s32)PRIMITIVUM_LONGUS_LONGUS_INSIGNATUM);
            CREDO_AEQUALIS_S32 (f->primitivum_differentiae,
                (s32)PRIMITIVUM_LONGUS_LONGUS);
        }
        CREDO_NIHIL (silva_c89_forma_hospitis("plan9"));
        CREDO_NIHIL (silva_c89_forma_hospitis(NIHIL));
    }


    /* ==================================================
     * PROBARE: hospes "windows" - longus IV octetorum
     * ================================================== */

    {
        hic_manens constans CasusFormae casus_windows[] = {
            { IV,    (s32)PRIMITIVUM_LONGUS_LONGUS_INSIGNATUM, IV },
            { V,     (s32)PRIMITIVUM_LONGUS_LONGUS_INSIGNATUM, VIII },
            { VI,    (s32)PRIMITIVUM_LONGUS_LONGUS_INSIGNATUM, VIII },
            { VII,   (s32)PRIMITIVUM_INTEGER, 2147483647L },
            { VIII,  (s32)PRIMITIVUM_LONGUS_INSIGNATUM, 2147483648L },
            { IX,    (s32)PRIMITIVUM_LONGUS_LONGUS, 4294967296L },
            { X,     (s32)PRIMITIVUM_INTEGER_INSIGNATUM, 2147483648L },
            { XI,    (s32)PRIMITIVUM_LONGUS_LONGUS, 4294967296L },
            { XII,   (s32)PRIMITIVUM_LONGUS_INSIGNATUM, 2147483648L },
            { XIII,  (s32)PRIMITIVUM_LONGUS_LONGUS_INSIGNATUM,
              4294967296L },
            { XIV,   (s32)PRIMITIVUM_LONGUS_LONGUS, 4294967296L },
            { XV,    (s32)PRIMITIVUM_LONGUS, ZEPHYRUM },
            { XVI,   (s32)PRIMITIVUM_LONGUS_INSIGNATUM, 4294967295L },
            { XVII,  (s32)PRIMITIVUM_LONGUS_LONGUS, SINE_VALORE },
            { XVIII, (s32)PRIMITIVUM_LONGUS_LONGUS_INSIGNATUM, IV },
            { XIX,   (s32)PRIMITIVUM_LONGUS_LONGUS_INSIGNATUM, IV },
            { XX,    (s32)PRIMITIVUM_LONGUS_INSIGNATUM, SINE_VALORE }
        };

        imprimere("\n--- Probans hospitem windows ---\n");
        CREDO_VERUM (silva_c89_formam_hospitis_ponere("windows"));
        _casus_probare(piscina, casus_windows,
            (i32)(magnitudo(casus_windows)
                / magnitudo(casus_windows[0])));
    }


    /* ==================================================
     * PROBARE: hospes ignotus recusatur, forma posita manet;
     * semantica creata formam SUAM servat
     * ================================================== */

    {
        SilvaSemantica* sem_w;
        SilvaSemantica* sem_m;

        imprimere("\n--- Probans recusationem et copiam ---\n");
        CREDO_FALSUM (silva_c89_formam_hospitis_ponere("plan9"));
        sem_w = silva_c89_semantica_creare(piscina);
        CREDO_NON_NIHIL (sem_w);
        CREDO_VERUM (silva_c89_formam_hospitis_ponere("macos"));
        sem_m = silva_c89_semantica_creare(piscina);
        CREDO_NON_NIHIL (sem_m);
        si (sem_w != NIHIL && sem_m != NIHIL)
        {
            CREDO_AEQUALIS_I32 (silva_c89_typus_primitivum(sem_w,
                PRIMITIVUM_LONGUS)->magnitudo_octetorum, IV);
            CREDO_AEQUALIS_I32 (silva_c89_typus_primitivum(sem_w,
                PRIMITIVUM_LONGUS)->ordinatio, IV);
            CREDO_AEQUALIS_I32 (sem_w->forma_hospitis.magnitudo_longi,
                IV);
            CREDO_AEQUALIS_I32 (silva_c89_typus_primitivum(sem_m,
                PRIMITIVUM_LONGUS)->magnitudo_octetorum, VIII);
            CREDO_AEQUALIS_I32 (sem_m->forma_hospitis.magnitudo_longi,
                VIII);
        }
    }


    /* ==================================================
     * PROBARE: hospes "macos" (et "linux": eadem forma) - responsa
     * quae ante formam erant
     * ================================================== */

    {
        hic_manens constans CasusFormae casus_communes[] = {
            { IV,    (s32)PRIMITIVUM_LONGUS_INSIGNATUM, VIII },
            { V,     (s32)PRIMITIVUM_LONGUS_INSIGNATUM, XVI },
            { VI,    (s32)PRIMITIVUM_LONGUS_INSIGNATUM, VIII },
            { VII,   (s32)PRIMITIVUM_INTEGER, 2147483647L },
            { VIII,  (s32)PRIMITIVUM_LONGUS, 2147483648L },
            { IX,    (s32)PRIMITIVUM_LONGUS, 4294967296L },
            { X,     (s32)PRIMITIVUM_INTEGER_INSIGNATUM, 2147483648L },
            { XI,    (s32)PRIMITIVUM_LONGUS, 4294967296L },
            { XII,   (s32)PRIMITIVUM_LONGUS, 2147483648L },
            { XIII,  (s32)PRIMITIVUM_LONGUS_INSIGNATUM, 4294967296L },
            { XIV,   (s32)PRIMITIVUM_LONGUS, 4294967296L },
            { XV,    (s32)PRIMITIVUM_LONGUS, 4294967296L },
            { XVI,   (s32)PRIMITIVUM_LONGUS_INSIGNATUM, 8589934591L },
            { XVII,  (s32)PRIMITIVUM_LONGUS, SINE_VALORE },
            { XVIII, (s32)PRIMITIVUM_LONGUS_INSIGNATUM, IV },
            { XIX,   (s32)PRIMITIVUM_LONGUS_INSIGNATUM, IV },
            { XX,    (s32)PRIMITIVUM_LONGUS, SINE_VALORE }
        };
        i32 n = (i32)(magnitudo(casus_communes)
            / magnitudo(casus_communes[0]));

        imprimere("\n--- Probans hospitem macos ---\n");
        CREDO_VERUM (silva_c89_formam_hospitis_ponere("macos"));
        _casus_probare(piscina, casus_communes, n);
        imprimere("\n--- Probans hospitem linux ---\n");
        CREDO_VERUM (silva_c89_formam_hospitis_ponere("linux"));
        _casus_probare(piscina, casus_communes, n);
    }


    /* ==================================================
     * PROBARE: NIHIL = hospes nativus (praefinitum)
     * ================================================== */

    {
        constans SilvaFormaHospitis* nativa =
            silva_c89_forma_hospitis(silva_lexicon_hospes_nativus());
                    SilvaSemantica* sem;

        imprimere("\n--- Probans praefinitum ---\n");
        CREDO_VERUM (silva_c89_formam_hospitis_ponere("windows"));
        CREDO_VERUM (silva_c89_formam_hospitis_ponere(NIHIL));
        sem = silva_c89_semantica_creare(piscina);
        CREDO_NON_NIHIL (sem);
        CREDO_NON_NIHIL (nativa);
        si (sem != NIHIL && nativa != NIHIL)
        {
            CREDO_AEQUALIS_I32 (sem->forma_hospitis.magnitudo_longi,
                nativa->magnitudo_longi);
            CREDO_AEQUALIS_S32 (
                sem->forma_hospitis.primitivum_magnitudinis,
                nativa->primitivum_magnitudinis);
        }
    }

    credo_imprimere_compendium();
    praeteritus = credo_omnia_praeterierunt();
    piscina_destruere(piscina);

    si (praeteritus)
    {
        redde ZEPHYRUM;
    }
    redde I;
}
