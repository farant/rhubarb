/* tools/qoa.c - bin/qoa: sonum inter WAV et QOA vertere, metiri
 *
 * Usus: bin/qoa IN OUT [OPTIONES]      vertit; forma OUT ex fine .qoa
 *                                      aut .wav, forma IN ex octetis
 *       bin/qoa -metire IN [OPTIONES]  QOA in memoria facit et cum
 *                                      fonte confert: mensura, tempora,
 *                                      error totus et per octavas
 * OPTIONES (hoc ordine fiunt):
 *   -secundae N     pars prima sola
 *   -mono           canales II in unum mixti
 *   -frequentia N   frequentia alia (e.g. 48000)
 *   -apex X         lucrum quo apex X fit (0.05 .. 1): sonus tacitus
 *                   bitis XVI pleniore usu scribitur. Solum ubi ludus
 *                   vim ipse aequat
 *
 * Fons numquam mutatur: IN et OUT eadem via recusatur.
 *
 * Aedificatio: ./tools/qoa_struere.sh; in Windows
 * ./tools/windows/instrumentum_struere.sh qoa */
/* <aedilis obiectum="build/fabrica/provenientia/qoa.c"/> */
#include "latina.h"
#include "filum.h"
#include "fourier.h"
#include "piscina.h"
#include "provenientia.h"
#include "sonus_plagula.h"
#include "sonus_qoa.h"
#include "sonus_wav.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

externus constans ProvenientiaRelatio provenientia_qoa;

#define TABULA   MMXLVIII
#define OCTAVAE  IX          /* 62.5 x 2^k .. */

nomen structura {
    constans character* fons;
    constans character* exitus;
                   b32  metitur;
                   b32  mono;
                   i32  secundae;
                   i32  frequentia;
                duplex  apex;
} Optiones;

interior b32
_optiones_legere (
     Optiones* o,
      integer  argc,
    character* argv[])
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    per (k = I; k < argc; k++)
    {
        b32 sequitur = k + I < argc;

        si (strcmp(argv[k], "-metire") == ZEPHYRUM)
        {
            o->metitur = VERUM;
        }
        alioquin si (strcmp(argv[k], "-mono") == ZEPHYRUM)
        {
            o->mono = VERUM;
        }
        alioquin si (   strcmp(argv[k], "-secundae") == ZEPHYRUM
                     && sequitur)
        {
            o->secundae = (i32)atoi(argv[++k]);
        }
        alioquin si (   strcmp(argv[k], "-frequentia") == ZEPHYRUM
                     && sequitur)
        {
            o->frequentia = (i32)atoi(argv[++k]);
        }
        alioquin si (strcmp(argv[k], "-apex") == ZEPHYRUM && sequitur)
        {
            o->apex = atof(argv[++k]);
            si (!(o->apex >= 0.05 && o->apex <= 1.0))
            {
                redde FALSUM;
            }
        }
        alioquin si (argv[k][ZEPHYRUM] == '-')
        {
            redde FALSUM;
        }
        alioquin si (!o->fons)
        {
            o->fons = argv[k];
        }
        alioquin si (!o->exitus)
        {
            o->exitus = argv[k];
        }
        alioquin
        {
            redde FALSUM;
        }
    }
    si (!o->fons || o->secundae > 86400 || o->frequentia > 384000)
    {
        redde FALSUM;
    }
    si (o->metitur)
    {
        redde !o->exitus;
    }
    redde o->exitus && strcmp(o->fons, o->exitus) != ZEPHYRUM;
}

interior b32
_praeparare (
     constans Optiones* o,
              SonusWav* w,
               Piscina* piscina)
{
    i32 k;

    si (o->mono && w->canales == II)
    {
        per (k = ZEPHYRUM; k < w->quadra; k++)
        {
            w->exempla[k] = 0.5f * (w->exempla[II * k]
                + w->exempla[II * k + I]);
        }
        w->canales = I;
    }
    si (   o->frequentia && o->frequentia != w->frequentia
        && !sonus_wav_frequentiam_convertere(w, o->frequentia, piscina,
               w))
    {
        fprintf(stderr, "qoa: rate not converted\n");
        redde FALSUM;
    }
    si (o->apex > 0.0)
    {
        f64 apex = 0.0;

        per (k = ZEPHYRUM; k < w->quadra * w->canales; k++)
        {
            f64 a = fabs((f64)w->exempla[k]);

            apex = a > apex ? a : apex;
        }
        per (k = ZEPHYRUM; apex > 0.0 && k < w->quadra * w->canales;
             k++)
        {
            w->exempla[k] = (f32)((f64)w->exempla[k] * o->apex / apex);
        }
        printf("gain %.2f\n", apex > 0.0 ? o->apex / apex : 1.0);
    }
    redde VERUM;
}

/* vires per octavas addere: canales in medium a cursu miscentur */
interior b32
_octavas_metiri (
    constans f32* x,
             i32  quadra,
             i32  canales,
             i32  frequentia,
             f64* vires)
{
      Piscina* p = piscina_generare_dynamicum("qoa_octavae",
          (memoriae_index)(M * M));
    FourierCursus  cursus;
     constans f32* amplitudines;
              s32  initium;
              i32  k;

    memset(vires, ZEPHYRUM, OCTAVAE * magnitudo(f64));
    si (   !p
        || !fourier_cursum_parare(&cursus, x, quadra, canales, TABULA,
            TABULA, FOURIER_FENESTRA_HANN, p))
    {
        redde FALSUM;
    }
    dum (fourier_cursus_proximus(&cursus, &amplitudines, &initium))
    {
        per (k = I; k <= TABULA / II; k++)
        {
            f64 altitudo = (f64)k * (f64)frequentia / (f64)TABULA;
            s32 octava = (s32)floor(log(altitudo / 62.5) / log(2.0)
                + 0.5);

            octava = octava < 0 ? 0 : octava;
            si (octava < OCTAVAE)
            {
                vires[octava] += (f64)amplitudines[k]
                    * (f64)amplitudines[k];
            }
        }
    }
    piscina_destruere(p);
    redde VERUM;
}

interior f64
_dB (
    f64 ratio)
{
    redde ratio > 1e-20 ? 10.0 * log10(ratio) : -200.0;
}

interior integer
_metiri (
    constans SonusWav* w,
              Piscina* piscina)
{
    SonusQoa  q;
      chorda  octeti;
     clock_t  t0;
     clock_t  t1;
     clock_t  t2;
         f32* error;
         f64  signi[OCTAVAE];
         f64  erroris[OCTAVAE];
         f64  signum     = 0.0;
         f64  strepit    = 0.0;
         i32  n          = w->quadra * w->canales;
         i32  lectiones  = ZEPHYRUM;
         i32  k;

    t0      = clock();
    octeti  = sonus_qoa_codificare(w->exempla, w->quadra, w->canales,
        w->frequentia, piscina);
    t1 = clock();
    si (!octeti.mensura)
    {
        fprintf(stderr, "qoa: not encoded\n");
        redde I;
    }
    /* lectio iteratur donec tempus metiri possit */
    fac
    {
        Piscina* p = piscina_generare_dynamicum("qoa_lectio",
            (memoriae_index)(M * M));

        si (   !p || !sonus_qoa_decodificare(octeti, ZEPHYRUM, p, &q,
                NIHIL))
        {
            redde I;
        }
        lectiones++;
        piscina_destruere(p);
        t2 = clock();
    } dum (t2 - t1 < CLOCKS_PER_SEC / IV);
    si (!sonus_qoa_decodificare(octeti, ZEPHYRUM, piscina, &q, NIHIL))
    {
        redde I;
    }
    error = (f32*)piscina_allocare(piscina,
        (memoriae_index)n * magnitudo(f32));
    per (k = ZEPHYRUM; k < n; k++)
    {
        error[k]  = q.exempla[k] - w->exempla[k];
        signum    += (f64)w->exempla[k] * (f64)w->exempla[k];
        strepit   += (f64)error[k] * (f64)error[k];
    }
    si (   !_octavas_metiri(w->exempla, w->quadra, w->canales,
               w->frequentia, signi)
        || !_octavas_metiri(error, w->quadra, w->canales, w->frequentia,
               erroris))
    {
        redde I;
    }
    printf("seconds %.1f  channels %u  rate %u\n",
        (duplex)w->quadra / (duplex)w->frequentia,
        (insignatus integer)w->canales,
        (insignatus integer)w->frequentia);
    printf("bytes wav16 %u  qoa %u\n",
        (insignatus integer)(n * II + SONUS_WAV_CAPUT),
        (insignatus integer)octeti.mensura);
    printf("encode ms %.1f  decode ms %.2f\n",
        1000.0 * (duplex)(t1 - t0) / (duplex)CLOCKS_PER_SEC,
        1000.0 * (duplex)(t2 - t1) / (duplex)CLOCKS_PER_SEC
            / (duplex)lectiones);
    printf("level dBFS %.1f  noise dBFS %.1f  snr dB %.1f\n",
        _dB(signum / (f64)n), _dB(strepit / (f64)n),
        _dB(signum / strepit));
    printf("octave Hz / level / snr:");
    per (k = ZEPHYRUM; k < OCTAVAE; k++)
    {
        si (62.5 * pow(2.0, (f64)k - 0.5) < (f64)w->frequentia / 2.0)
        {
            printf("  %.0f/%.0f/%.0f", 62.5 * pow(2.0, (f64)k),
                _dB(signi[k] / (signum > 0.0 ? signi[ZEPHYRUM]
                    + signi[I]
                    + signi[II] + signi[III] + signi[IV] + signi[V]
                    + signi[VI] + signi[VII] + signi[VIII] : 1.0)),
                _dB(signi[k] / erroris[k]));
        }
    }
    printf("\n");
    redde ZEPHYRUM;
}

integer
principale (
      integer  argc,
    character* argv[])
{
             Optiones  o;
             SonusWav  w;
              Piscina* piscina;
    ChordaAedificator* causa;
              integer  exitus = I;

    si (provenientia_respondere((s32)argc, argv, &provenientia_qoa))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        fprintf(stderr,
            "usage: qoa IN OUT.qoa|OUT.wav [-secundae N] [-mono]"
            " [-frequentia HZ] [-apex PEAK]\n"
            "       qoa -metire IN [same options]\n");
        redde II;
    }
    piscina = piscina_generare_dynamicum("qoa",
        (memoriae_index)MXXIV * MXXIV);
    si (!piscina)
    {
        redde I;
    }
    causa = chorda_aedificator_creare(piscina, CCLVI);
    si (!sonus_plagulam_legere(o.fons, o.secundae, piscina, &w, causa))
    {
        chorda c = chorda_aedificator_spectare(causa);

        fprintf(stderr, "qoa: %s: %.*s\n", o.fons, (integer)c.mensura,
            (constans character*)c.datum);
    }
    alioquin si (_praeparare(&o, &w, piscina))
    {
        si (o.metitur)
        {
            exitus = _metiri(&w, piscina);
        }
        alioquin
        {
            memoriae_index n = strlen(o.exitus);
                       b32 qoa = n > IV
                           && strcmp(o.exitus + n - IV, ".qoa")
                               == ZEPHYRUM;
                       b32 bene = qoa
                           ? sonus_qoa_scribere(o.exitus, w.exempla,
                           w.quadra,
                           w.canales, w.frequentia, piscina)
                           : sonus_wav_scribere(o.exitus, w.exempla,
                           w.quadra,
                           w.canales, w.frequentia, piscina);

            exitus = bene ? ZEPHYRUM : I;
            printf("%s %s, %.1f s\n",
                bene ? "written:" : "NOT written:",
                o.exitus, (duplex)w.quadra / (duplex)w.frequentia);
        }
    }
    piscina_destruere(piscina);
    redde exitus;
}
