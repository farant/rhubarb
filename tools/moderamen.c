/* moderamen - instrumentum: lectiones vivae moderaminum per sedes,
 * et plagulae inscriptae (project-specs/moderamen-spec.md, unitas
 * 6). Logica in lib/moderamen*.c; hic argumenta, ansa et effusio
 * sola.
 *
 * Usus:
 *
 *   moderamen [-inscribere VIA] [-secundae N]
 *   moderamen -legere VIA
 *
 * Sine -legere: fons vivus aperitur et linea una pro notitia anuli
 * imprimitur (forma: moderamen_instrumentum.h) donec Ctrl-C aut N
 * secundae transierint. In fine fons clauditur (moderamina conexa
 * SEIUNCTA nuntiantur) et summa imprimitur.
 *
 * -inscribere VIA: quod fons tradidit - ANTE sedes et ante zonam
 * mortuam - in fine in VIA scribitur, temporibus a nihilo et signis
 * stabilibus numeris parvis substitutis. VIA quae iam est NON
 * superscribitur (recusatur ante fontem apertum).
 *
 * -legere VIA: plagula inscripta per viam eandem ducitur
 * (moderamen_accipere) et imprimitur, sine moderamine et sine mora.
 *
 * Lectiones impressae zonam mortuam ordinariam habent; linea MUTATAE
 * quae post zonam lectioni ultimae impressae sedis par est omittitur
 * (in summa numeratur). Si CONEXA lectionem non vacuam fert, ea
 * linea secunda imprimitur.
 *
 * Exitus: 0 bene; 1 refutatum (causa nominata); 2 usus.
 *
 * Aedificatio: ./tools/moderamen_struere.sh -> bin/moderamen. */
/* plagula provenientiae (fabrica T7): '-provenientia' respondetur */
/* <aedilis obiectum="build/fabrica/provenientia/moderamen.c"/> */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "xar.h"
#include "internamentum.h"
#include "fenestra_tempus.h"
#include "moderamen.h"
#include "moderamen_sedes.h"
#include "moderamen_zona.h"
#include "moderamen_introitus.h"
#include "moderamen_stml.h"
#include "moderamen_fons.h"
#include "moderamen_instrumentum.h"
#include "provenientia.h"
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* mora inter collectiones: IV millisecundae */
#define MORA_MICROSECUNDAE  (IV * M)

nomen structura {
          Moderamen moderamen;
    ModeramenLectio ultimae[MODERAMEN_SEDES_MAXIMAE]; /* impressae */
                s64 initium_ms;
                i32 notitiae;
                i32 impressae;
} Cursus;

hic_manens volatilis sig_atomic_t interruptum = ZEPHYRUM;

interior vacuum
_interrumpere (
    integer signum)
{
    (vacuum)signum;
    interruptum = I;
}

interior s32
usum_imprimere (vacuum)
{
    fprintf(stderr,
        "usus: moderamen [-inscribere VIA] [-secundae N]\n"
        "      moderamen -legere VIA\n");
    redde II;
}

interior b32
_lectiones_pares (
    constans ModeramenLectio* a,
    constans ModeramenLectio* b)
{
    redde a->bullae == b->bullae
        && a->sinister_x == b->sinister_x
        && a->sinister_y == b->sinister_y
        && a->dexter_x == b->dexter_x
        && a->dexter_y == b->dexter_y
        && a->trahens_sinister == b->trahens_sinister
        && a->trahens_dexter == b->trahens_dexter;
}

interior vacuum
_lineam_imprimere (
                         Cursus* cursus,
      constans ModeramenNotitia* notitia,
    constans ModeramenIdentitas* identitas)
{
    character linea[MODERAMEN_LINEA_MAXIMA];

    si (moderamen_instrumentum_linea(notitia, identitas,
        cursus->initium_ms, linea) > ZEPHYRUM)
    {
        imprimere("%s\n", linea);
        cursus->impressae++;
    }
}

/* anulum haurire et notitias imprimere */
interior vacuum
_haurire (
    Cursus* cursus)
{
    ModeramenNotitia notitia;

    dum (moderamen_anulus_haurire(&cursus->moderamen.anulus,
        &notitia))
    {
        ModeramenLectio* ultima = &cursus->ultimae[notitia.sedes];

        cursus->notitiae++;
        si (notitia.genus == MODERAMEN_NOTITIA_SEIUNCTA)
        {
            _lineam_imprimere(cursus, &notitia, NIHIL);
            perge;
        }
        si (notitia.genus == MODERAMEN_NOTITIA_CONEXA)
        {
            _lineam_imprimere(cursus, &notitia,
                moderamen_sedilia_identitas(
                &cursus->moderamen.sedilia, notitia.sedes));
            memset(ultima, ZEPHYRUM, magnitudo(*ultima));
            notitia.genus = MODERAMEN_NOTITIA_MUTATA;
        }
        notitia.lectio = moderamen_zona_applicare(&notitia.lectio,
            MODERAMEN_ZONA_ORDINARIA);
        si (_lectiones_pares(&notitia.lectio, ultima))
        {
            perge;
        }
        *ultima = notitia.lectio;
        _lineam_imprimere(cursus, &notitia, NIHIL);
    }
}

interior vacuum
_summam_imprimere (
    constans Cursus* cursus)
{
    imprimere("finis: notitiae %u (impressae %u), confusae %u,"
        " remotae %u, amissae %u, neglecta %u\n", cursus->notitiae,
        cursus->impressae, cursus->moderamen.anulus.confusae,
        cursus->moderamen.anulus.remotae,
        cursus->moderamen.anulus.amissae,
        cursus->moderamen.sedilia.neglecta);
}

/* fons captum quodque huc tradit: in Xar servatur */
interior vacuum
_inscribere (
    constans ModeramenCaptum* captum,
                      vacuum* contextus)
{
    ModeramenCaptum* locus
        = (ModeramenCaptum*)xar_addere((Xar*)contextus);

    si (locus != NIHIL)
    {
        *locus = *captum;
    }
}

interior s32
_plagulam_scribere (
                   Xar* capta,
    constans character* via,
               Piscina* piscina)
{
    chorda textus;

    moderamen_instrumentum_signa_substituere(capta, piscina);
    moderamen_instrumentum_tempora_reducere(capta);
    textus = moderamen_scribere_stml(capta, piscina,
        internamentum_creare(piscina), VERUM);
    /* plagula textus est: linea ultima finem lineae habet */
    si (   textus.mensura == ZEPHYRUM || !filum_scribere(via, textus)
        || !filum_appendere_literis(via, "\n"))
    {
        fprintf(stderr, "moderamen: plagula '%s' scribi non potest\n",
            via);
        redde I;
    }
    imprimere("inscripta: %u capta in %s\n",
        (insignatus)xar_numerus(capta), via);
    redde ZEPHYRUM;
}

interior s32
_vivere (
                Cursus* cursus,
    constans character* via_inscriptionis,
                   s64  secundae,
               Piscina* piscina)
{
    ModeramenFons* fons;
              Xar* capta = NIHIL;
              s64  finis;

    si (via_inscriptionis && filum_existit(via_inscriptionis))
    {
        fprintf(stderr, "moderamen: plagula '%s' iam est; non"
            " superscribitur\n", via_inscriptionis);
        redde I;
    }
    fons = moderamen_fons_aperire(&cursus->moderamen, piscina, VERUM);
    si (fons == NIHIL)
    {
        fprintf(stderr, "moderamen: fons moderaminum aperiri non"
            " potest (platforma sine fonte?)\n");
        redde I;
    }
    si (via_inscriptionis)
    {
        capta = xar_creare(piscina, (i32)magnitudo(ModeramenCaptum));
        moderamen_fons_auscultare(fons, _inscribere, capta);
    }
    (vacuum)signal(SIGINT, _interrumpere);
    (vacuum)signal(SIGTERM, _interrumpere);
    cursus->initium_ms  = fenestra_tempus_ms();
    finis               = cursus->initium_ms + secundae * (s64)M;
    imprimere("moderamen: fons apertus; Ctrl-C finit\n");
    dum (   !interruptum
         && (secundae == ZEPHYRUM || fenestra_tempus_ms() < finis))
    {
        moderamen_fons_colligere(fons);
        _haurire(cursus);
        fenestra_dormire(MORA_MICROSECUNDAE);
    }
    moderamen_fons_claudere(fons);
    _haurire(cursus);
    _summam_imprimere(cursus);
    si (capta)
    {
        redde _plagulam_scribere(capta, via_inscriptionis, piscina);
    }
    redde ZEPHYRUM;
}

interior s32
_relegere (
                Cursus* cursus,
    constans character* via,
               Piscina* piscina)
{
    chorda  textus;
       Xar* capta;
       i32  recusata = ZEPHYRUM;
       i32  k;

    si (!filum_existit(via))
    {
        fprintf(stderr, "moderamen: plagula '%s' legi non potest\n",
            via);
        redde I;
    }
    textus  = filum_legere_totum(via, piscina);
    capta   = moderamen_legere_stml(chorda_ut_cstr(textus, piscina),
        piscina, internamentum_creare(piscina));
    si (capta == NIHIL)
    {
        fprintf(stderr, "moderamen: plagula '%s' recusata (non est"
            " inscriptio moderaminum valida)\n", via);
        redde I;
    }
    per (k = ZEPHYRUM; k < xar_numerus(capta); k++)
    {
        constans ModeramenCaptum* captum
            = (constans ModeramenCaptum*)xar_obtinere(capta, k);

        si (k == ZEPHYRUM)
        {
            cursus->initium_ms = captum->tempus_ms;
        }
        si (!moderamen_accipere(&cursus->moderamen, captum))
        {
            recusata++;
        }
        _haurire(cursus);
    }
    _summam_imprimere(cursus);
    imprimere("lecta: %u capta ex %s, %u non accepta\n",
        (insignatus)xar_numerus(capta), via, recusata);
    redde ZEPHYRUM;
}

externus constans ProvenientiaRelatio provenientia_moderamen;

s32
principale (
      integer   argc,
    character** argv)
{
    constans character* via_inscriptionis  = NIHIL;
    constans character* via_lectionis      = NIHIL;
    constans character* secundae_textus    = NIHIL;
                   s64  secundae           = ZEPHYRUM;
                Cursus* cursus;
               Piscina* piscina;
               integer  k;
                   s32  r;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_moderamen))
    {
        redde ZEPHYRUM;
    }
    per (k = I; k < argc; k++)
    {
        constans character** scopus = NIHIL;

        si (strcmp(argv[k], "-inscribere") == ZEPHYRUM)
        {
            scopus = &via_inscriptionis;
        }
        alioquin si (strcmp(argv[k], "-legere") == ZEPHYRUM)
        {
            scopus = &via_lectionis;
        }
        alioquin si (strcmp(argv[k], "-secundae") == ZEPHYRUM)
        {
            scopus = &secundae_textus;
        }
        si (scopus == NIHIL || k + I >= argc || *scopus)
        {
            redde usum_imprimere();
        }
        *scopus = argv[++k];
    }
    si (via_lectionis && (via_inscriptionis || secundae_textus))
    {
        redde usum_imprimere();
    }
    si (secundae_textus)
    {
        character* reliquum;
           longus  valor = strtol(secundae_textus, &reliquum, X);

        /* textus vacuus valorem 0 dat: infra recusatur */
        si (*reliquum != '\0' || valor <= ZEPHYRUM || valor > 86400L)
        {
            redde usum_imprimere();
        }
        secundae = (s64)valor;
    }
    piscina = piscina_generare_dynamicum("moderamen", M * M);
    si (!piscina)
    {
        fprintf(stderr, "moderamen: memoria deficit\n");
        redde I;
    }
    /* sine alveo: linea quaeque statim exit, etiam in tubum.
     * (_IOLBF cum magnitudine 0 in Windows argumentum invalidum
     * est et processum necat) */
    setvbuf(stdout, NIHIL, _IONBF, ZEPHYRUM);
    cursus = (Cursus*)piscina_allocare(piscina, magnitudo(Cursus));
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    moderamen_initiare(&cursus->moderamen);
    si (via_lectionis)
    {
        r = _relegere(cursus, via_lectionis, piscina);
    } alioquin
    {
        r = _vivere(cursus, via_inscriptionis, secundae, piscina);
    }
    piscina_destruere(piscina);
    redde r;
}
