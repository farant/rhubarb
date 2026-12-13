/* r2_instrumentum.c - instrumentum bin/r2_situla (vide
 * r2_instrumentum.h). Capsa signi ante reditum nulla fit; petitiones
 * (cum signo) in piscina vocatoris iacent, quae cum processu perit. */
#include "postulata_posix.h"
#include "r2_instrumentum.h"
#include "r2_gubernatio.h"
#include "chorda.h"
#include "filum.h"
#include <string.h>
#include <sys/resource.h>
#include <unistd.h>

/* capsa lectionis: signum maximum + spatium album circumdans */
#define CAPSA_SIGNI  (R2_SIGNUM_MAXIMUM + CCLVI)

/* purgatio quam compilator tollere nequit (monstrator volatilis) */
interior vacuum
_purgare (
    vacuum* locus,
       i32  n)
{
    volatilis i8* octeti = (volatilis i8*)locus;

    dum (n > ZEPHYRUM)
    {
        n--;
        octeti[n] = ZEPHYRUM;
    }
}

interior b32
_spatium_album (
    i8 s)
{
    redde s == ' ' || s == '\t' || s == '\n' || s == '\r';
}

/* signum ex descriptore usque ad finem (aut capsam plenam) legere,
 * spatio albo circumdante dempto. Capsa maior signo maximo est: quod
 * eam implet r2_signum_validum ob mensuram recusat. */
interior vacuum
_signum_legere (
    integer  descriptor,
         i8* capsa,
     chorda* signum)
{
    i32 lecta = ZEPHYRUM;
    i32 initium;
    i32 finis;

    signum->datum    = NIHIL;
    signum->mensura  = ZEPHYRUM;
    dum (lecta < CAPSA_SIGNI)
    {
        ssize_t r;

        /* signum secretum: lectio cruda, numquam per librum
         * lectionum (fabrica contentum sigillaret) */
        r = read(descriptor, capsa + lecta, (size_t)(CAPSA_SIGNI
                - lecta));
        si (r <= ZEPHYRUM)
        {
            frange;
        }
        lecta += (i32)r;
    }
    initium  = ZEPHYRUM;
    finis    = lecta;
    dum (initium < finis && _spatium_album(capsa[initium]))
    {
        initium++;
    }
    dum (finis > initium && _spatium_album(capsa[finis - I]))
    {
        finis--;
    }
    signum->datum    = capsa + initium;
    signum->mensura  = finis - initium;
}

/* cur signum recusetur: mensura et genus characteris primi illiciti
 * SOLA nominantur, numquam octeti signi ipsi */
interior vacuum
_signum_malum_nuntiare (
    ChordaAedificator* monita,
               chorda  signum)
{
    i32 k;

    chorda_aedificator_appendere_literis(monita, "r2_situla: signum ");
    si (signum.mensura == ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(monita,
            "vacuum (ex introitu ordinario legitur)\n");
        redde;
    }
    si (signum.mensura > R2_SIGNUM_MAXIMUM)
    {
        chorda_aedificator_appendere_literis(monita,
            "nimium (supra 4096 octetos)\n");
        redde;
    }
    per (k = ZEPHYRUM; k < signum.mensura; k++)
    {
        i8 s = signum.datum[k];

        si (s >= 0x21 && s <= 0x7E)
        {
            perge;
        }
        chorda_aedificator_appendere_i32(monita, signum.mensura);
        chorda_aedificator_appendere_literis(monita,
            " octetorum characterem illicitum habet in loco ");
        chorda_aedificator_appendere_i32(monita, k + I);
        chorda_aedificator_appendere_literis(monita, s
            == ' ' ? " (spatium)\n"
            : s == '\t' ? " (tabula)\n" : s == 0x1B
            ? " (ESC: signa conglutinationis terminalis?)\n"
            : s < 0x20 || s == 0x7F ? " (character regens)\n"
            : " (octetus extra ASCII)\n");
        redde;
    }
}

interior integer
_usus (
    ChordaAedificator* monita)
{
    chorda_aedificator_appendere_literis(monita,
        "usus: r2_situla condere|inspicere VIA\n"
        "  VIA: descriptio STML sitularum; signum Cloudflare ex"
        " introitu ordinario\n");
    redde R2_EXITUS_USUS;
}

integer
r2_instrumentum_currere (
               integer   argc,
             character** argv,
               integer   descriptor_signi,
           HttpVectura   vectura,
     ChordaAedificator*  lineae,
     ChordaAedificator*  monita,
               Piscina*  p)
{
    structura rlimit nullus;
        R2Descriptio descriptio;
              chorda textus;
              chorda causa;
              chorda signum;
                  i8 capsa[CAPSA_SIGNI];
                 b32 solum_inspicere;
             integer exitus;

    /* imago memoriae (core) signum in discum effunderet */
    nullus.rlim_cur = ZEPHYRUM;
    nullus.rlim_max = ZEPHYRUM;
    (vacuum)setrlimit(RLIMIT_CORE, &nullus);

    si (argc != III)
    {
        redde _usus(monita);
    }
    si (strcmp(argv[I], "condere") == ZEPHYRUM)
    {
        solum_inspicere = FALSUM;
    }
    alioquin si (strcmp(argv[I], "inspicere") == ZEPHYRUM)
    {
        solum_inspicere = VERUM;
    }
    alioquin
    {
        redde _usus(monita);
    }

    textus = filum_legere_totum(argv[II], p);
    si (textus.mensura == ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(monita,
            "r2_situla: descriptio legi nequit aut vacua est\n");
        redde R2_EXITUS_DIFFERT;
    }
    si (!r2_descriptionem_legere(textus, &descriptio, &causa, p))
    {
        chorda_aedificator_appendere_literis(monita, "r2_situla: ");
        chorda_aedificator_appendere_chorda(monita, causa);
        chorda_aedificator_appendere_character(monita, '\n');
        redde R2_EXITUS_DIFFERT;
    }

    _signum_legere(descriptor_signi, capsa, &signum);
    si (!r2_signum_validum(signum))
    {
        _signum_malum_nuntiare(monita, signum);
        _purgare(capsa, CAPSA_SIGNI);
        redde R2_EXITUS_USUS;
    }
    exitus = (integer)r2_condere(&descriptio, signum, vectura,
                 solum_inspicere, lineae, monita, p);
    _purgare(capsa, CAPSA_SIGNI);
    redde exitus ? R2_EXITUS_DIFFERT : R2_EXITUS_BENE;
}
