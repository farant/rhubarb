/* tools/voces_audire.c - bin/voces_audire: voces textu scriptas
 * (sonus_phrasis_liber.h) in plagulam WAV reddere
 *
 * Usus: bin/voces_audire LIBER.stml [-via X.wav] [-vox TITULUS]
 *       [-varietates N] [-spatium SECUNDAE] [-lucrum L]
 *   sine -vox:    voces omnes, ordine libri
 *   -varietates:  quot varietates cuiusque vocis (ordinarie II)
 *   -lucrum:      amplitudini cuiusque vocis multiplicatur
 * Indicem scribit: quid qua secunda audiatur. Vitium libri cum linea
 * nominat (exitus I).
 */
/* <aedilis obiectum="build/fabrica/provenientia/voces_audire.c"/> */
#include "latina.h"
#include "filum.h"
#include "internamentum.h"
#include "piscina.h"
#include "provenientia.h"
#include "sonus_phrasis_liber.h"
#include "sonus_wav.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_voces_audire;

#define SECUNDAE_MAXIMAE  600

nomen structura {
    constans character* liber;
    constans character* via;
    constans character* vox;
                   i32  varietates;
                duplex  spatium;
                duplex  lucrum;
} Optiones;

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: voces_audire SHEET.stml [-via X.wav] [-vox NAME]\n"
        "       [-varietates N] [-spatium SECONDS] [-lucrum GAIN]\n");
    redde II;
}

interior b32
_optiones_legere (
     Optiones* o,
      integer  argc,
    character* argv[])
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->varietates  = II;
    o->spatium     = 0.7;
    o->lucrum      = 1.0;
    per (k = I; k < argc; k++)
    {
        constans character* valor = k + I < argc ? argv[k + I] : NIHIL;

        si (argv[k][ZEPHYRUM] != '-')
        {
            o->liber = argv[k];
            perge;
        }
        si (!valor)
        {
            redde FALSUM;
        }
        si (strcmp(argv[k], "-via") == ZEPHYRUM)
        {
            o->via = valor;
        }
        alioquin si (strcmp(argv[k], "-vox") == ZEPHYRUM)
        {
            o->vox = valor;
        }
        alioquin si (strcmp(argv[k], "-varietates") == ZEPHYRUM)
        {
            o->varietates = (i32)atoi(valor);
        }
        alioquin si (strcmp(argv[k], "-spatium") == ZEPHYRUM)
        {
            o->spatium = atof(valor);
        }
        alioquin si (strcmp(argv[k], "-lucrum") == ZEPHYRUM)
        {
            o->lucrum = atof(valor);
        }
        alioquin
        {
            redde FALSUM;
        }
        k++;
    }
    redde o->liber && o->varietates >= I && o->varietates <= C
        && o->spatium >= 0.0 && o->spatium <= 10.0;
}

/* Redde: exempla post vocem et spatium; ZEPHYRUM si locus deest */
interior i32
_vocem_addere (
             constans Optiones* o,
    constans SonusPhrasisLiber* liber,
                           i32  index,
                           i32  varietas,
                           f32* exempla,
                           i32  locus,
                           i32  capacitas)
{
    SonusPhrasis p;
          duplex summum  = 0.0;
          duplex lucrum;
             i32 n;
             i32 k;

    si (!sonus_phrasis_libri_phrasis(liber, index, varietas, &p))
    {
        fprintf(stderr, "voces_audire: %s: too many syllables\n",
            sonus_phrasis_libri_titulus(liber, index));
        redde ZEPHYRUM;
    }
    n = sonus_phrasis_longitudo(&p);
    si (locus + n >= capacitas)
    {
        fprintf(stderr, "voces_audire: more than %d seconds\n",
            SECUNDAE_MAXIMAE);
        redde ZEPHYRUM;
    }
    n = sonus_phrasim_reddere(&p, exempla + locus, n);
    lucrum = o->lucrum
        * (duplex)sonus_phrasis_libri_amplitudo(liber, index);
    per (k = ZEPHYRUM; k < n; k++)
    {
        duplex v = (duplex)exempla[locus + k] * lucrum;

        v                   = v > 1.0 ? 1.0 : v < -1.0 ? -1.0 : v;
        summum              = fabs(v) > summum ? fabs(v) : summum;
        exempla[locus + k]  = (f32)v;
    }
    printf("%7.2f s  %-20s %u  %5.2f s  peak %.3f\n",
        (duplex)locus / (duplex)SONUS_FREQUENTIA,
        sonus_phrasis_libri_titulus(liber, index),
        (insignatus integer)varietas + I,
        (duplex)n / (duplex)SONUS_FREQUENTIA, summum);
    redde locus + n
        + (i32)(o->spatium * (duplex)SONUS_FREQUENTIA);
}

integer
principale (
      integer   argc,
    character** argv)
{
              Optiones  o;
    SonusPhrasisVitium  vitium;
     SonusPhrasisLiber* liber;
               Piscina* piscina;
                   f32* exempla;
                   i32  capacitas  = SECUNDAE_MAXIMAE
                       * SONUS_FREQUENTIA;
                   i32  locus      = SONUS_FREQUENTIA / II;
                   i32  auditae    = ZEPHYRUM;
                   i32  k;
                   i32  j;
               integer  exitus     = ZEPHYRUM;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_voces_audire))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina = piscina_generare_dynamicum("voces_audire",
        (memoriae_index)MXXIV * MXXIV);
    si (!piscina)
    {
        redde I;
    }
    liber = sonus_phrasis_librum_legere(filum_legere_totum(o.liber,
        piscina), piscina, internamentum_creare(piscina), &vitium);
    exempla = (f32*)piscina_allocare(piscina,
        (memoriae_index)capacitas * magnitudo(f32));
    si (!liber || !exempla)
    {
        fprintf(stderr, "voces_audire: %s:%u: %s\n", o.liber,
            (insignatus integer)vitium.linea, vitium.causa);
        piscina_destruere(piscina);
        redde I;
    }
    memset(exempla, ZEPHYRUM,
        (memoriae_index)capacitas * magnitudo(f32));
    per (k = ZEPHYRUM; k < sonus_phrasis_libri_numerus(liber)
         && locus; k++)
    {
        si (   o.vox && strcmp(o.vox,
                sonus_phrasis_libri_titulus(liber, k)) != ZEPHYRUM)
        {
            perge;
        }
        auditae++;
        per (j = ZEPHYRUM; j < o.varietates && locus; j++)
        {
            locus = _vocem_addere(&o, liber, k, j, exempla, locus,
                capacitas);
        }
    }
    si (!auditae)
    {
        fprintf(stderr, "voces_audire: no call named %s\n",
            o.vox ? o.vox : "");
    }
    si (!locus || !auditae)
    {
        exitus = I;
    }
    alioquin si (o.via)
    {
        locus = locus > capacitas ? capacitas : locus;
        exitus = sonus_wav_scribere(o.via, exempla, locus, I,
            SONUS_FREQUENTIA, piscina) ? ZEPHYRUM : I;
        printf("%s %s, %.2f s\n", exitus ? "NOT written:" : "written:",
            o.via, (duplex)locus / (duplex)SONUS_FREQUENTIA);
    }
    piscina_destruere(piscina);
    redde exitus;
}
