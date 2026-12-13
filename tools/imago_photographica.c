/* imago_photographica - instrumentum: photographia telephoni (JPEG,
 * PNG) in recordum STML et exemplaria erecta (imago-photographica-plan
 * T8, spec D14). Logica tota in lib/imago_photographica.c et
 * lib/imago_photographica_recordum.c (pura, D2); hic argumenta et
 * plagulae solae.
 *
 * Usus:
 *
 *   imago_photographica VIA [-latera 256,1600] [-exire DIR]
 *                           [-imago VIA.png]
 *
 * stdout: recordum STML (imago_recordum_scribere) - etiam in defectu,
 * quantum notum est (friatio, forma). Numquam coordinatae (D6):
 * recordum solum gps praesens fert, exemplaria PNG recodificata sine
 * EXIF.
 *
 * -latera: capsae lateris longi, I ad IV, comma separatae (0 =
 *   magnitudo plena erecta). Praefinita 256,1600 (spec V.3).
 * -exire: exemplaria in DIR/<friatio exemplaris>.png (contentu
 *   nominata; recordum friationem cuiusque lateris fert). DIR iam
 *   exsistere debet.
 * -imago: exemplar lateris maximi in VIA.png, ut Claudius id legat
 *   (regula circuli: oculi in opere suo).
 *
 * Nuntii plagularum in stderr; recusatio photographiae sententia
 * Anglica (imago_photographica_nuntius) post "imago_photographica: ".
 * Plagula maior quam IMAGO_PHOTOGRAPHICA_OCTETI_ORDINARII ne legitur
 * quidem.
 *
 * Exitus: 0 bene; 1 recusatum aut plagula (causa nominata); 2 usus.
 *
 * Aedificatio: ./tools/imago_photographica_struere.sh ->
 * bin/imago_photographica. Fumus:
 * ./tools/imago_photographica_fumus.sh */
/* plagula provenientiae (fabrica T7): '-provenientia' respondetur */
/* <aedilis obiectum="build/fabrica/provenientia/imago_photographica.c"/> */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "imago_photographica.h"
#include "provenientia.h"
#include <stdio.h>
#include <string.h>

#define VIA_MAXIMA     MXXIV
#define LATUS_SUMMUM   65535
#define EXEMPLARIA     IMAGO_PHOTOGRAPHICA_EXEMPLARIA_MAXIMA

interior s32
usum_imprimere (vacuum)
{
    fprintf(stderr,
        "usus: imago_photographica VIA [-latera 256,1600] [-exire DIR]"
        " [-imago VIA.png]\n");
    redde II;
}

/* "256,1600": I ad IV numeri decimales 0..LATUS_SUMMUM, nihil aliud;
 * redde numerum aut 0 si malum */
interior i32
latera_legere (
    constans character* textus,
                   i32* latera)
{
    i32 numerus  = ZEPHYRUM;
    i32 valor    = ZEPHYRUM;
    b32 cifrae   = FALSUM;

    per (;; textus++)
    {
        si (*textus >= '0' && *textus <= '9')
        {
            valor   = valor * X + (i32)(*textus - '0');
            cifrae  = VERUM;
            si (valor > LATUS_SUMMUM)
            {
                redde ZEPHYRUM;
            }
            perge;
        }
        si (   !cifrae || (*textus != ',' && *textus != '\0')
            || numerus == IMAGO_PHOTOGRAPHICA_EXEMPLARIA_MAXIMA)
        {
            redde ZEPHYRUM;
        }
        latera[numerus++] = valor;
        si (*textus == '\0')
        {
            redde numerus;
        }
        valor   = ZEPHYRUM;
        cifrae  = FALSUM;
    }
}

/* DIR/<hex>.png; FALSUM si nimis longa */
interior b32
viam_exemplaris (
    constans character* directorium,
           constans i8* friatio,
             character* via)
{
    i32 k;
    i32 n = (i32)strlen(directorium);

    si (n + LXX > VIA_MAXIMA)
    {
        redde FALSUM;
    }
    (vacuum)sprintf(via, "%s/", directorium);
    per (k = ZEPHYRUM; k < XXXII; k++)
    {
        (vacuum)sprintf(via + n + I + k * II, "%02x",
            (insignatus)friatio[k]);
    }
    (vacuum)strcpy(via + n + I + LXIV, ".png");
    redde VERUM;
}

interior b32
exemplar_scribere (
      constans character* via,
                  chorda  octeti,
  constans ImagoExemplar* exemplar)
{
    si (!filum_scribere(via, octeti))
    {
        fprintf(stderr, "imago_photographica: scribi non potest: %s\n",
            via);
        redde FALSUM;
    }
    fprintf(stderr, "scriptum: %s (%u x %u, latus %u)\n", via,
        (insignatus)exemplar->latitudo, (insignatus)exemplar->altitudo,
        (insignatus)exemplar->latus_longum);
    redde VERUM;
}

/* plagulam legere (limite octetorum ANTE lectionem), recordum facere,
 * imprimere, exemplaria scribere */
interior s32
exsequi (
     constans character* via,
           constans i32* latera,
                    i32  numerus,
     constans character* exire,
     constans character* imago,
                Piscina* piscina)
{
    ImagoPhotographicaStatus status;
               ImagoRecordum recordum;
                      chorda exemplaria[EXEMPLARIA];
                      chorda datum;
                      chorda textus;
              memoriae_index mensura;
                   character via_exemplaris[VIA_MAXIMA];
                         i32 k;
                         i32 maximum = ZEPHYRUM;

    si (!filum_existit(via))
    {
        fprintf(stderr, "imago_photographica: plagula '%s' legi non"
            " potest\n", via);
        redde I;
    }
    si (exire && !filum_directorium_existit(exire))
    {
        fprintf(stderr, "imago_photographica: -exire '%s' directorium"
            " non est\n", exire);
        redde I;
    }
    mensura = filum_mensura(via);
    si (mensura > (memoriae_index)IMAGO_PHOTOGRAPHICA_OCTETI_ORDINARII)
    {
        fprintf(stderr, "imago_photographica: %s (%lu octeti, limes"
            " %lu)\n", imago_photographica_nuntius(
            IMAGO_PHOTOGRAPHICA_NIMIS_OCTETORUM, IMAGO_FORMA_IGNOTA),
            (insignatus longus)mensura,
            (insignatus longus)IMAGO_PHOTOGRAPHICA_OCTETI_ORDINARII);
        redde I;
    }
    datum = mensura > ZEPHYRUM ? filum_legere_totum(via, piscina)
        : chorda_ex_literis("", piscina);
    si (mensura > ZEPHYRUM && datum.mensura != (i32)mensura)
    {
        fprintf(stderr, "imago_photographica: plagula '%s' legi non"
            " potest\n", via);
        redde I;
    }
    status = imago_recordum_facere(datum.datum, datum.mensura, latera,
        numerus, NIHIL, piscina, &recordum, exemplaria);
    textus = imago_recordum_scribere(&recordum, piscina);
    (vacuum)fwrite(textus.datum, I, (size_t)textus.mensura, stdout);
    si (   textus.mensura                   == ZEPHYRUM
        || textus.datum[textus.mensura - I] != '\n')
    {
        (vacuum)fputc('\n', stdout);
    }
    (vacuum)fflush(stdout);
    si (status != IMAGO_PHOTOGRAPHICA_BENE)
    {
        fprintf(stderr, "imago_photographica: %s\n",
            imago_photographica_nuntius(status, recordum.forma));
        redde I;
    }
    per (k = ZEPHYRUM; k < recordum.exemplaria_numerus; k++)
    {
        /* latus 0 = plena: maximum */
        si (   recordum.exemplaria[k].latus_longum == ZEPHYRUM
            || (   recordum.exemplaria[maximum].latus_longum != ZEPHYRUM
                && recordum.exemplaria[k].latus_longum
                   > recordum.exemplaria[maximum].latus_longum))
        {
            maximum = k;
        }
        si (!exire)
        {
            perge;
        }
        si (!viam_exemplaris(exire, recordum.exemplaria[k].friatio,
            via_exemplaris))
        {
            fprintf(stderr,
                "imago_photographica: -exire nimis longum\n");
            redde I;
        }
        si (!exemplar_scribere(via_exemplaris, exemplaria[k],
            &recordum.exemplaria[k]))
        {
            redde I;
        }
    }
    si (imago && recordum.exemplaria_numerus > ZEPHYRUM)
    {
        si (!exemplar_scribere(imago, exemplaria[maximum],
            &recordum.exemplaria[maximum]))
        {
            redde I;
        }
    }
    redde ZEPHYRUM;
}

externus constans ProvenientiaRelatio provenientia_imago_photographica;

s32
principale (
      integer   argc,
    character** argv)
{
    constans character* via            = NIHIL;
    constans character* latera_textus  = NIHIL;
    constans character* exire          = NIHIL;
    constans character* imago          = NIHIL;
               Piscina* piscina;
               integer  k;
                   i32  latera[IMAGO_PHOTOGRAPHICA_EXEMPLARIA_MAXIMA];
                   i32  numerus;
                   s32  r;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_imago_photographica))
    {
        redde ZEPHYRUM;
    }
    per (k = I; k < argc; k++)
    {
        constans character** scopus = NIHIL;

        si (strcmp(argv[k], "-latera") == ZEPHYRUM)
        {
            scopus = &latera_textus;
        }
        alioquin si (strcmp(argv[k], "-exire") == ZEPHYRUM)
        {
            scopus = &exire;
        }
        alioquin si (strcmp(argv[k], "-imago") == ZEPHYRUM)
        {
            scopus = &imago;
        }
        si (scopus)
        {
            si (k + I >= argc || *scopus)
            {
                redde usum_imprimere();
            }
            *scopus = argv[++k];
            perge;
        }
        si (argv[k][ZEPHYRUM] == '-' || via)
        {
            redde usum_imprimere();
        }
        via = argv[k];
    }
    si (!via)
    {
        redde usum_imprimere();
    }
    si (latera_textus)
    {
        numerus = latera_legere(latera_textus, latera);
        si (numerus == ZEPHYRUM)
        {
            redde usum_imprimere();
        }
    }
    alioquin
    {
        latera[ZEPHYRUM]  = CCLVI;
        latera[I]         = MDC;
        numerus           = II;
    }
    piscina  = piscina_generare_dynamicum("imago_photographica", M * M);
    r        = exsequi(via, latera, numerus, exire, imago, piscina);
    piscina_destruere(piscina);
    redde r;
}
