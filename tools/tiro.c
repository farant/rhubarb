/* tools/tiro.c - bin/tiro: ludus exemplaris
 *
 * Ludus parvus sed integer: titulus, loculi, ludus, pausa, mores,
 * sonus, musica, servata; claves, mus, moderamen.
 *
 * EXEMPLAR: ./tools/ludum_novum.sh NOMEN hanc plagulam et sorores eius
 * sub nomine novo transcribit (docs/new-game.md).
 *
 * UBI QUID SIT:
 *   lib/tiro_ludus.c    regulae            primum mutandae
 *   lib/tiro_scaena.c   quid videatur
 *   lib/tiro_servata.c  quid servetur
 *   hic                 claves, soni, paginae, ordo gradus, ANSA
 *
 * ANSA in _ansa tota videtur: iussa, gradus, pictura. Bibliothecae
 * vocantur, numquam vocant.
 *
 * Usus: bin/tiro (-usus).
 */

/* <aedilis obiectum="build/fabrica/provenientia/tiro.c"/> */

#include "latina.h"
#include "acta_ludi.h"
#include "captura.h"
#include "chorda.h"
#include "cursus_ludi.h"
#include "delineare_mandata.h"
#include "fenestra.h"
#include "filum.h"
#include "friatio.h"
#include "hora_hybrida.h"
#include "horologium_ludi.h"
#include "index_ludi.h"
#include "ligamina.h"
#include "loculi_ludi.h"
#include "mores_ludi.h"
#include "mundus_lusor.h"
#include "optiones_ludi.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "soni_ludi.h"
#include "tiro_ludus.h"
#include "tiro_scaena.h"
#include "tiro_servata.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_tiro;

#define LUDUS               "tiro"
#define TITULUS             "Tiro"
#define SEDES_SERVATORUM    "servata/tiro"
#define PLAGULA_MORUM       "mores/tiro.volumen"
#define LOCULI              III
#define PICTIONES_MAXIMAE   8192u
#define LOCATAE_MAXIMAE     256u
#define GRADUS_SECUNDAE     (1.0f / (f32)TIRO_GRADUS_PER_SECUNDAM)
#define GRADUS_PER_QUADRUM  X
#define ACTA_MAXIMA         8192u
#define CARMEN_TITULI       "lilia"
#define CARMEN_LUDI         "campus"


/* ==================================================
 * Claves
 * ================================================== */

nomen enumeratio {
    ACTIO_CURRIT = ZEPHYRUM,          /* tenta */
    ACTIO_TENET,                      /* bulla saltus tenta */
    ACTIO_SALIT,                      /* ictus */
    ACTIO_PAUSA,                      /* ictus */
    ACTIO_SINISTRORSUM,
    ACTIO_DEXTRORSUM,
    ACTIO_SURSUM,
    ACTIO_DEORSUM,
    ACTIO_OCULUS_SINISTRORSUM,
    ACTIO_OCULUS_DEXTRORSUM,
    ACTIO_OCULUS_SURSUM,
    ACTIO_OCULUS_DEORSUM,
    ACTIO_INDICIS,
    ACTIONES = ACTIO_INDICIS + INDEX_ACTIONES
} Actio;

hic_manens constans Ligamen LIGAMINA[] = {
    { ACTIO_CURRIT, LIGAMEN_RUNA, 'e' },
    { ACTIO_CURRIT, LIGAMEN_BULLA, MODERAMEN_BULLA_TRAHENS_DEXTER },
    { ACTIO_TENET, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { ACTIO_TENET, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { ACTIO_SALIT, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { ACTIO_SALIT, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { ACTIO_PAUSA, LIGAMEN_CLAVIS, CLAVIS_EFFUGIUM },
    { ACTIO_PAUSA, LIGAMEN_RUNA, 'p' },
    { ACTIO_PAUSA, LIGAMEN_BULLA, MODERAMEN_BULLA_INITIUM },
    { ACTIO_SINISTRORSUM, LIGAMEN_RUNA, 'a' },
    { ACTIO_DEXTRORSUM, LIGAMEN_RUNA, 'd' },
    { ACTIO_SURSUM, LIGAMEN_RUNA, 'w' },
    { ACTIO_DEORSUM, LIGAMEN_RUNA, 's' },
    { ACTIO_OCULUS_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { ACTIO_OCULUS_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { ACTIO_OCULUS_SURSUM, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { ACTIO_OCULUS_DEORSUM, LIGAMEN_CLAVIS, CLAVIS_DEORSUM },
    INDEX_LUDI_LIGAMINA(ACTIO_INDICIS)
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

/* quod in actis inscribitur: axes, et actiones usque ad SALIT */
nomen enumeratio {
    AXIS_DEXTRORSUM = ZEPHYRUM,
    AXIS_SURSUM,
    AXIS_OCULI_DEXTRORSUM,
    AXIS_OCULI_SURSUM,
    AXES
} Axis;

hic_manens constans character* constans ACTIONUM_TITULI[] = {
    "currit", "tenet", "salit", NIHIL
};
hic_manens constans ActaLudiForma ACTORUM_FORMA = {
    AXES, ACTIONUM_TITULI
};


/* ==================================================
 * Soni
 * ================================================== */

nomen enumeratio {
    SONUS_SALTUS = ZEPHYRUM,
    SONUS_LUMINIS,
    SONUS_VICTORIAE,
    SONUS_FINIS,
    SONUS_INDICIS,
    SONI
} Sonus;

hic_manens constans SonusLudi SONORUM[SONI] = {
    /*   forma impet mora ictus remis freq cliv accel vib vibc saltus
     *   salt_t offic offcl grav acuta grad ret ampl varietas */
    { "tiro_saltus", 0.5f, { 0.0f, 0.004f, 0.05f, 0.0f, 0.13f, 260.0f,
        5.0f, -8.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.35f, 0.4f, 3500.0f, 0.0f,
        0.0f, 0.0f, 0.30f, 0.0f } },
    { "tiro_lumen", 0.6f, { 3.0f, 0.002f, 0.10f, 0.2f, 0.30f, 784.0f,
        0.0f, 0.0f, 0.0f, 0.0f, 1.5f, 0.07f, 0.5f, 0.0f, 6000.0f, 0.0f,
        0.0f, 0.0f, 0.40f, 0.0f } },
    { "tiro_victoria", 0.6f, { 3.0f, 0.005f, 0.45f, 0.0f, 0.60f, 523.0f,
        0.0f, 0.0f, 0.25f, 6.0f, 1.5f, 0.18f, 0.5f, 0.0f, 5000.0f, 0.0f,
        0.0f, 0.0f, 0.45f, 0.0f } },
    { "tiro_finis", 0.6f, { 0.0f, 0.005f, 0.25f, 0.0f, 0.50f, 294.0f,
        -1.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, -0.3f, 2000.0f, 0.0f,
        0.0f, 0.0f, 0.30f, 0.0f } },
    { "tiro_index", 0.3f, { 3.0f, 0.001f, 0.02f, 0.0f, 0.05f, 660.0f,
        0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 5000.0f, 0.0f,
        0.0f, 0.0f, 0.35f, 0.0f } }
};


/* ==================================================
 * Mores et optiones huius ludi
 * ================================================== */

nomen structura {
    f32 oculi_celeritas;
    b32 inversus;
} Mei;

hic_manens constans ConstitutioMos MEI[] = {
    { "ludus.oculi_celeritas", CONSTITUTIO_FRACTUS, offsetof(Mei,
      oculi_celeritas), "0.25", "3", "0.25", "Camera speed" },
    { "ludus.inversus", CONSTITUTIO_VERITAS, offsetof(Mei, inversus),
      NIHIL, NIHIL, NIHIL, "Look up is down" }
};

nomen structura {
    constans character* persona;
    constans character* res;
                   s32  gyrus;
                   s32  semen;
                   s32  pagina;
                   b32  sonus;
} Optiones;

hic_manens constans OptioLudi OPTIONES[] = {
    { "-persona", OPTIO_TEXTUS, offsetof(Optiones, persona), NIHIL,
      NIHIL, "fox-tinkerer", "NAME",
      "the figure; none = a simple built-in one" },
    { "-res", OPTIO_TEXTUS, offsetof(Optiones, res), NIHIL, NIHIL, "",
      "DIR", "where models and sounds are" },
    { "-gyrus", OPTIO_NUMERUS, offsetof(Optiones, gyrus), "0", "999",
      "0", "N", "play round N at once, without saves; 0 = title" },
    { "-semen", OPTIO_NUMERUS, offsetof(Optiones, semen), "1", NIHIL,
      "1", "N", "seed for where the lights are" },
    { "-pagina", OPTIO_NUMERUS, offsetof(Optiones, pagina), "0", "5",
      "0", "N", "show this menu first, for pictures: 1 title, 2 saves,"
      " 3 settings, 4 pause, 5 result" },
    { "-sonus", OPTIO_VERITAS, offsetof(Optiones, sonus), NIHIL, NIHIL,
      "1", "0|1", "sound and music" }
};


/* ==================================================
 * Status
 * ================================================== */

nomen enumeratio {
    PAGINA_NULLA = ZEPHYRUM,          /* luditur */
    PAGINA_TITULI,
    PAGINA_LOCULORUM,
    PAGINA_MORUM,
    PAGINA_PAUSAE,
    PAGINA_FINIS                      /* gyrus finitus */
} Pagina;

/* quid linea indicis iubeat */
nomen enumeratio {
    IUSSUM_NULLUM = ZEPHYRUM,
    IUSSUM_LUDE,
    IUSSUM_PERGE,
    IUSSUM_GYRUS,                     /* gyrus progressus ab initio */
    IUSSUM_MORES,
    IUSSUM_VACA,
    IUSSUM_REDI,
    IUSSUM_AD_TITULUM,
    IUSSUM_EXI
} Iussum;

#define IUSSUM_LOCULI  C              /* + loculus */
#define IUSSUM_MORUM   CC             /* + mos */

nomen structura {
            Piscina* piscina;
            Piscina* quadri;          /* quadri unius */
         CursusLudi  cursus;
           Optiones  optiones;
        Proscaenium  pro;
           Ligamina  ligamina;
                b32  maiuscula;       /* Shift: cursus */
     HorologiumLudi  tempus;
        GradusAequi  gradus;
            Captura  captura;
           ActaLudi  iterata;         /* capacitas 0: nulla */
           ActaLudi  inscripta;
    TabulaPixelorum* scriptura;
    /* ludus */
          TiroLudus ludus;
     TiroProgressus progressus;
         TiroScaena scaena;
        MundusLusor lusor;
       MundusCorpus corpus_prius;    /* ante gradum ultimum */
       StatuaOculus oculus;
       StatuaOculus oculus_prior;
                f32 oculi_celeritas;         /* ordinariae */
                f32 oculi_inclinationis;
    /* index */
             Pagina pagina;
             Pagina redeundum;       /* ex moribus */
          IndexLudi index;
                b32 vacatur;         /* loculus electus vacatur */
    /* quod homo servat */
                b32 homo;
                b32 loculi_adsunt;
                i32 electiones;      /* ex -elige iam pressae */
         LoculiLudi loculi;
        TiroServata servata;
                i32 scriptio;        /* ProscaeniumServata ultima */
          MoresLudi mores;
                Mei mei;
           SoniLudi soni;
    /* census */
                i32 quadra;
                i32 graduum;
                i32 sigillum;        /* loci omnium graduum */
                b32 finitum;         /* acta exhausta */
                b32 exeundum;
                b32 fractum;
} Cursus;

interior s64
_nunc (vacuum)
{
    redde (s64)hora_hybrida_physica();
}


/* ==================================================
 * Paginae
 * ================================================== */

/* titulus et scriptum finis gyri */
interior vacuum
_paginam_finis (
    Cursus* cursus)
{
    IndexLudi* p         = &cursus->index;
          b32  perfecit  = cursus->ludus.status == TIRO_PERFECIT;
    character  textus[INDEX_LUDI_TEXTUS];

    sprintf(textus, perfecit ? "Round %u done" : "Time is up",
        cursus->ludus.gyrus);
    index_ludi_incipere(p, textus, IUSSUM_AD_TITULUM);
    sprintf(textus, "%u of %u lights", cursus->ludus.capta,
        cursus->ludus.luminum);
    (vacuum)index_ludi_scriptum(p, textus);
    (vacuum)index_ludi_bullam(p, IUSSUM_GYRUS, perfecit ? "Next round"
        : "Try again");
    (vacuum)index_ludi_bullam(p, IUSSUM_AD_TITULUM, "Back to title");
}

/* paginam praesentem ex statu implere; electio manet si licet */
interior vacuum
_paginam_implere (
    Cursus* cursus)
{
    IndexLudi* p      = &cursus->index;
          i32  electa = p->electa < p->numerus
                            ? p->lineae[p->electa].iussum
                            : IUSSUM_NULLUM;

    commutatio (cursus->pagina)
    {
        casus PAGINA_TITULI:
            index_ludi_incipere(p, TITULUS, IUSSUM_NULLUM);
            (vacuum)index_ludi_bullam(p, IUSSUM_LUDE, "Play");
            (vacuum)index_ludi_bullam(p, IUSSUM_MORES, "Settings");
            (vacuum)index_ludi_bullam(p, IUSSUM_EXI, "Quit");
            frange;
        casus PAGINA_LOCULORUM:
            index_ludi_incipere(p, cursus->vacatur ? "Empty which one?"
                : "Your games", IUSSUM_REDI);
            loculi_ludi_lineas_addere(&cursus->loculi, p,
                IUSSUM_LOCULI);
            (vacuum)index_ludi_bullam(p, IUSSUM_VACA, cursus->vacatur
                ? "Keep them all" : "Empty one...");
            (vacuum)index_ludi_bullam(p, IUSSUM_REDI, "Back");
            frange;
        casus PAGINA_MORUM:
            index_ludi_incipere(p, "Settings", IUSSUM_REDI);
            mores_ludi_lineas_addere(&cursus->mores, p, IUSSUM_MORUM);
            (vacuum)index_ludi_bullam(p, IUSSUM_REDI, "Back");
            frange;
        casus PAGINA_PAUSAE:
            index_ludi_incipere(p, "Paused", IUSSUM_PERGE);
            (vacuum)index_ludi_bullam(p, IUSSUM_PERGE, "Go on");
            (vacuum)index_ludi_bullam(p, IUSSUM_GYRUS,
                "Start round again");
            (vacuum)index_ludi_bullam(p, IUSSUM_MORES, "Settings");
            (vacuum)index_ludi_bullam(p, IUSSUM_AD_TITULUM,
                "Back to title");
            frange;
        casus PAGINA_FINIS:
            _paginam_finis(cursus);
            frange;
        casus PAGINA_NULLA:
        ordinarius:
            frange;
    }
    index_ludi_eligere(p, electa);
}

/* transitus omnis inter paginas et ludum hic fit */
interior vacuum
_paginam_aperire (
    Cursus* cursus,
    Pagina  pagina)
{
    cursus->pagina   = pagina;
    cursus->vacatur  = FALSUM;
    index_ludi_incipere(&cursus->index, "", IUSSUM_NULLUM);
    _paginam_implere(cursus);
    /* clavis quae huc duxit in loco novo non agit */
    index_ludi_ictus_devorare(&cursus->ligamina);
    soni_ludi_carmen(&cursus->soni, pagina == PAGINA_NULLA
        || pagina == PAGINA_PAUSAE || pagina == PAGINA_FINIS
        || (pagina == PAGINA_MORUM && cursus->redeundum
            == PAGINA_PAUSAE) ? CARMEN_LUDI : CARMEN_TITULI);
}


/* ==================================================
 * Ludus: gyri, progressus
 * ================================================== */

interior b32
_gyrum_incipere (
    Cursus* cursus)
{
    mundus_lusor_quiescere(&cursus->lusor);
    cursus->lusor.oculi_gyrus    = 0.0f;
    cursus->lusor.corpus.facies  = 180.0f;
    si (   !mundus_lusor_ponere(&cursus->lusor, 0.0f, 0.0f)
        || !mundus_lusor_oculum_ponere(&cursus->lusor, &cursus->oculus))
    {
        redde FALSUM;
    }
    cursus->corpus_prius = cursus->lusor.corpus;
    cursus->oculus_prior = cursus->oculus;
    tiro_ludus_incipere(&cursus->ludus, (i32)cursus->optiones.semen,
        cursus->progressus.gyrus);
    redde VERUM;
}

interior vacuum
_progressum_servare (
    Cursus* cursus)
{
    si (!cursus->servata.s)
    {
        redde;
    }
    cursus->scriptio = PROSCAENIUM_SERVATA_BENE;
    si (!tiro_servata_scribere(&cursus->servata, &cursus->progressus,
        _nunc()))
    {
        cursus->scriptio = PROSCAENIUM_SERVATA_FRACTA;
        fprintf(stderr, LUDUS ": could not save. Is the disk full?\n");
    }
}

interior vacuum
_gyrum_finire (
    Cursus* cursus)
{
    b32 perfecit = cursus->ludus.status == TIRO_PERFECIT;

    cursus->progressus.lumina += cursus->ludus.capta;
    si (perfecit)
    {
        cursus->progressus.optimus = cursus->ludus.gyrus
            > cursus->progressus.optimus ? cursus->ludus.gyrus
            : cursus->progressus.optimus;
        cursus->progressus.gyrus = cursus->ludus.gyrus
            < TIRO_GYRUS_MAXIMUS ? cursus->ludus.gyrus + I
            : TIRO_GYRUS_MAXIMUS;
    }
    _progressum_servare(cursus);
    soni_ludi_sonare(&cursus->soni, perfecit ? SONUS_VICTORIAE
        : SONUS_FINIS, 1.0f, 0.0f);
    _paginam_aperire(cursus, PAGINA_FINIS);
}

/* ludum loculi @k aperire; si non licet pagina causam dicit */
interior vacuum
_loculum_aperire (
    Cursus* cursus,
       i32  k)
{
    LudusServatusStatus status;
              character via[LOCULI_LUDI_VIA];

    si (   loculi_ludi_licet(&cursus->loculi, k)
        && tiro_servata_aperire(&cursus->servata, loculi_ludi_via(
            &cursus->loculi, k, via), &cursus->progressus, &status))
    {
        si (status == LUDUS_SERVATUS_VACUUS)
        {
            /* loculus statim nominatur: "Round 1, 0 lights" */
            _progressum_servare(cursus);
        }
        (vacuum)_gyrum_incipere(cursus);
        _paginam_aperire(cursus, PAGINA_NULLA);
        redde;
    }
    loculi_ludi_inspicere(&cursus->loculi);
    _paginam_implere(cursus);
}

interior vacuum
_ad_titulum (
    Cursus* cursus)
{
    tiro_servata_claudere(&cursus->servata);
    cursus->progressus = tiro_progressus_novus();
    (vacuum)_gyrum_incipere(cursus);
    _paginam_aperire(cursus, PAGINA_TITULI);
}


/* ==================================================
 * Iussa indicis
 * ================================================== */

/* mores in partes quae eis utuntur */
interior vacuum
_mores_adhibere (
    Cursus* cursus)
{
    constans MoresLudiCommunes* m         = &cursus->mores.communes;
                      Fenestra* fenestra  = cursus->pro.fenestra;

    cursus->lusor.mores.oculi_celeritas = cursus->oculi_celeritas
        * cursus->mei.oculi_celeritas;
    cursus->lusor.mores.oculi_celeritas_inclinationis =
        cursus->oculi_inclinationis * cursus->mei.oculi_celeritas;
    soni_ludi_lucra_ponere(&cursus->soni, mores_ludi_lucrum(m->sonus),
        mores_ludi_lucrum(m->musica));
    si (   cursus->homo && !fenestra_est_plena_visio(fenestra)
        != !m->plena_visio)
    {
        fenestra_commutare_plenam_visionem(fenestra);
    }
}

interior vacuum
_iussum_exsequi (
          Cursus* cursus,
    IndexEventus  e)
{
    si (e.iussum == IUSSUM_NULLUM)
    {
        redde;
    }
    soni_ludi_sonare(&cursus->soni, SONUS_INDICIS, 1.0f, 0.0f);
    si (mores_ludi_mutare(&cursus->mores, e, IUSSUM_MORUM, _nunc()))
    {
        _mores_adhibere(cursus);
        _paginam_implere(cursus);
        redde;
    }
    si (e.iussum >= IUSSUM_LOCULI && e.iussum < IUSSUM_LOCULI + LOCULI)
    {
        si (!cursus->vacatur)
        {
            _loculum_aperire(cursus, e.iussum - IUSSUM_LOCULI);
            redde;
        }
        /* semel notatur, iterum seponitur */
        cursus->vacatur = !loculi_ludi_vacare(&cursus->loculi, e.iussum
            - IUSSUM_LOCULI);
        _paginam_implere(cursus);
        redde;
    }
    commutatio (e.iussum)
    {
        casus IUSSUM_LUDE:
            si (cursus->loculi_adsunt)
            {
                loculi_ludi_inspicere(&cursus->loculi);
                _paginam_aperire(cursus, PAGINA_LOCULORUM);
                redde;
            }
            (vacuum)_gyrum_incipere(cursus);
            _paginam_aperire(cursus, PAGINA_NULLA);
            frange;
        casus IUSSUM_PERGE:
            _paginam_aperire(cursus, PAGINA_NULLA);
            frange;
        casus IUSSUM_GYRUS:
            (vacuum)_gyrum_incipere(cursus);
            _paginam_aperire(cursus, PAGINA_NULLA);
            frange;
        casus IUSSUM_MORES:
            cursus->redeundum = cursus->pagina;
            _paginam_aperire(cursus, PAGINA_MORUM);
            frange;
        casus IUSSUM_VACA:
            cursus->vacatur = !cursus->vacatur;
            loculi_ludi_inspicere(&cursus->loculi);
            _paginam_implere(cursus);
            frange;
        casus IUSSUM_REDI:
            _paginam_aperire(cursus, cursus->pagina == PAGINA_MORUM
                ? cursus->redeundum : PAGINA_TITULI);
            frange;
        casus IUSSUM_AD_TITULUM:
            _ad_titulum(cursus);
            frange;
        casus IUSSUM_EXI:
            cursus->exeundum = VERUM;
            frange;
        ordinarius:
            frange;
    }
}

interior vacuum
_murem_accipere (
              Cursus* cursus,
    constans Eventus* e)
{
    s32 x;
    s32 y;

    si (   (e->genus != EVENTUS_MUS_MOTUS
            && e->genus != EVENTUS_MUS_DEPRESSUS
            && e->genus != EVENTUS_MUS_LIBERATUS)
        || cursus->pagina == PAGINA_NULLA
        || !cursus_ludi_punctum_tabulae(&cursus->pro, cursus->scriptura,
            e->datum.mus.x, e->datum.mus.y, &x, &y))
    {
        redde;
    }
    si (e->genus == EVENTUS_MUS_MOTUS)
    {
        index_ludi_murem_movere(&cursus->index, x, y);
    }
    alioquin si (e->datum.mus.botton != MUS_SINISTER)
    {
        redde;
    }
    alioquin si (e->genus == EVENTUS_MUS_DEPRESSUS)
    {
        index_ludi_murem_premere(&cursus->index, x, y);
    }
    alioquin
    {
        _iussum_exsequi(cursus, index_ludi_murem_solvere(&cursus->index,
            x, y));
    }
}


/* ==================================================
 * Voluntas: claves et baculi in gradum unum
 * ================================================== */

/* eventus fenestrae et moderaminis. FALSUM: exeundum */
interior b32
_iussa_curare (
    Cursus* cursus)
{
             Eventus e;
    ModeramenNotitia notitia;

    fenestra_perscrutari_eventus(cursus->pro.fenestra);
    dum (fenestra_obtinere_eventus(cursus->pro.fenestra, &e))
    {
        si (e.genus == EVENTUS_CLAUDERE)
        {
            redde FALSUM;
        }
        (vacuum)ligamina_eventum_accipere(&cursus->ligamina, &e);
        _murem_accipere(cursus, &e);
        /* Shift sola non ubique nuntiatur: ex clave quavis legitur */
        si (e.genus == EVENTUS_CLAVIS_DEPRESSUS)
        {
            cursus->maiuscula = (e.datum.clavis.modificantes
                & MOD_SHIFT) != ZEPHYRUM;
        }
        si (e.genus == EVENTUS_DEFOCUS)
        {
            cursus->maiuscula = FALSUM;
            si (cursus->homo && cursus->pagina == PAGINA_NULLA)
            {
                _paginam_aperire(cursus, PAGINA_PAUSAE);
            }
        }
    }
    proscaenium_moderamen_colligere(&cursus->pro);
    dum (proscaenium_notitiam_haurire(&cursus->pro, &notitia))
    {
        ligamina_notitiam_accipere(&cursus->ligamina, &notitia);
    }
    redde !cursus->exeundum
        && !fenestra_debet_claudere(cursus->pro.fenestra);
}

interior vacuum
_voluntatem_legere (
              Cursus* cursus,
    ActaLudiVoluntas* v)
{
             Ligamina* l        = &cursus->ligamina;
    ModeramenIntentum  ambulat  = ligamina_baculus(l);
    ModeramenIntentum  spectat = moderamen_lusor_intentum_dexter(
        &l->lusor);

    v->axes[AXIS_DEXTRORSUM] = acta_ludi_centesimae(ligamina_axis(l,
        ACTIO_SINISTRORSUM, ACTIO_DEXTRORSUM, ambulat.dextrorsum));
    v->axes[AXIS_SURSUM] = acta_ludi_centesimae(ligamina_axis(l,
        ACTIO_DEORSUM, ACTIO_SURSUM, ambulat.sursum));
    v->axes[AXIS_OCULI_DEXTRORSUM] = acta_ludi_centesimae(
        ligamina_axis(l, ACTIO_OCULUS_SINISTRORSUM,
        ACTIO_OCULUS_DEXTRORSUM, spectat.dextrorsum));
    v->axes[AXIS_OCULI_SURSUM] = acta_ludi_centesimae(ligamina_axis(l,
        ACTIO_OCULUS_DEORSUM, ACTIO_OCULUS_SURSUM, spectat.sursum));
    si (cursus->mei.inversus)
    {
        v->axes[AXIS_OCULI_SURSUM] = -v->axes[AXIS_OCULI_SURSUM];
    }
    si (cursus->maiuscula || ligamina_tenta(l, ACTIO_CURRIT))
    {
        v->actiones |= (i32)I << ACTIO_CURRIT;
    }
    si (ligamina_tenta(l, ACTIO_TENET))
    {
        v->actiones |= (i32)I << ACTIO_TENET;
    }
    si (ligamina_ictum(l, ACTIO_SALIT))
    {
        v->actiones |= (i32)I << ACTIO_SALIT;
    }
}

/* ex actis aut ex lusore; inscribitur si petitum est */
interior vacuum
_voluntatem_capere (
              Cursus* cursus,
    ActaLudiVoluntas* v)
{
    memset(v, ZEPHYRUM, magnitudo(*v));
    si (cursus->iterata.capacitas > ZEPHYRUM)
    {
        cursus->finitum = !acta_ludi_proxima(&cursus->iterata, v);
        redde;
    }
    _voluntatem_legere(cursus, v);
    si (   cursus->inscripta.capacitas > ZEPHYRUM
        && !acta_ludi_addere(&cursus->inscripta, v))
    {
        fprintf(stderr, LUDUS ": the recording is full\n");
        cursus->fractum = VERUM;
    }
}


/* ==================================================
 * Gradus
 * ================================================== */

/* locus personae in sigillum: cursus duo eadem egeruntne? */
interior vacuum
_sigillum_promovere (
    Cursus* cursus)
{
    constans MundusCorpus* c = &cursus->lusor.corpus;
    structura {
        f32 locus[IV];
        i32 capta;
        i32 prius;
    } vestigium;
    chorda octeti;

    vestigium.locus[ZEPHYRUM]  = c->x;
    vestigium.locus[I]         = c->y;
    vestigium.locus[II]        = c->z;
    vestigium.locus[III]       = c->facies;
    vestigium.capta            = cursus->ludus.capta;
    vestigium.prius            = cursus->sigillum;
    octeti.datum               = (i8*)&vestigium;
    octeti.mensura             = (i32)magnitudo(vestigium);
    cursus->sigillum           = friatio_fnv1a(octeti);
}

/* gradus unus ludi: voluntas, persona, regulae, soni */
interior vacuum
_gradi (
    Cursus* cursus)
{
         MundusLusor* l = &cursus->lusor;
    ActaLudiVoluntas  v;

    _voluntatem_capere(cursus, &v);
    si (cursus->finitum)
    {
        redde;
    }
    cursus->corpus_prius = l->corpus;
    cursus->oculus_prior = cursus->oculus;

    l->manus_dextrorsum   = (f32)v.axes[AXIS_DEXTRORSUM] / 100.0f;
    l->manus_sursum       = (f32)v.axes[AXIS_SURSUM] / 100.0f;
    l->versio_dextrorsum  = (f32)v.axes[AXIS_OCULI_DEXTRORSUM] / 100.0f;
    l->versio_sursum      = (f32)v.axes[AXIS_OCULI_SURSUM] / 100.0f;
    l->cursus_manus       = (v.actiones & (I << ACTIO_CURRIT))
        != ZEPHYRUM;
    l->saltus_manus       = (v.actiones & (I << ACTIO_TENET))
        != ZEPHYRUM;
    si (v.actiones & (I << ACTIO_SALIT))
    {
        l->corpus.salire_vult = VERUM;
        soni_ludi_sonare(&cursus->soni, SONUS_SALTUS, 1.0f, 0.0f);
    }
    mundus_lusor_oculum_curare(l, GRADUS_SECUNDAE);
    mundus_lusor_gradi(l, GRADUS_SECUNDAE);
    (vacuum)mundus_lusor_oculum_ponere(l, &cursus->oculus);

    si (tiro_ludus_gradi(&cursus->ludus, l->corpus.x, l->corpus.z)
        > ZEPHYRUM)
    {
        soni_ludi_sonare(&cursus->soni, SONUS_LUMINIS, 1.0f, 0.0f);
    }
    _sigillum_promovere(cursus);
    cursus->graduum++;
}

/* sub titulo: oculus lente circum personam it */
interior vacuum
_gradi_quietum (
    Cursus* cursus)
{
    MundusLusor* l = &cursus->lusor;

    cursus->corpus_prius = l->corpus;
    cursus->oculus_prior = cursus->oculus;
    l->versio_dextrorsum = 0.12f;
    mundus_lusor_oculum_curare(l, GRADUS_SECUNDAE);
    mundus_lusor_gradi(l, GRADUS_SECUNDAE);
    (vacuum)mundus_lusor_oculum_ponere(l, &cursus->oculus);
}

/* linea proxima ex -elige (probationes), aut quod homo premit */
interior IndexEventus
_indicem_legere (
    Cursus* cursus,
       s64  ms)
{
    constans OptionumSeries* petitae = &cursus->cursus.electiones;
               IndexEventus  e;

    si (cursus->electiones >= petitae->numerus)
    {
        redde index_ludi_curare(&cursus->index, &cursus->ligamina,
            ACTIO_INDICIS, ms);
    }
    e = index_ludi_petere(&cursus->index, petitae->valores[
        cursus->electiones]);
    si (e.iussum == IUSSUM_NULLUM)
    {
        fprintf(stderr, LUDUS ": -elige %s: no such line under '%s'\n",
            petitae->valores[cursus->electiones],
            cursus->index.titulus);
        cursus->fractum = VERUM;
    }
    cursus->electiones++;
    redde e;
}

/* tempus quadri unius: aut index aut gradus */
interior vacuum
_promovere (
    Cursus* cursus,
       s64  ms)
{
    i32 gradus = gradus_aequi_quot(&cursus->gradus, ms);

    si (cursus->pagina != PAGINA_NULLA)
    {
        b32 sub_titulo = cursus->pagina == PAGINA_TITULI
            || cursus->pagina == PAGINA_LOCULORUM;

        per (; sub_titulo && gradus > ZEPHYRUM; gradus--)
        {
            _gradi_quietum(cursus);
        }
        _iussum_exsequi(cursus, _indicem_legere(cursus, ms));
        redde;
    }
    per (; gradus > ZEPHYRUM && cursus->pagina == PAGINA_NULLA
        && !cursus->finitum; gradus--)
    {
        _gradi(cursus);
        si (cursus->ludus.status != TIRO_LUDIT)
        {
            _gyrum_finire(cursus);
        }
    }
    si (   cursus->pagina == PAGINA_NULLA
        && ligamina_ictum(&cursus->ligamina, ACTIO_PAUSA))
    {
        _paginam_aperire(cursus, PAGINA_PAUSAE);
    }
}


/* ==================================================
 * Pictura
 * ================================================== */

interior f32
_inter (
    f32 a,
    f32 b,
    f32 pars)
{
    redde a + (b - a) * pars;
}

/* via breviore: 350 -> 10 per 0 it */
interior f32
_gyrus_inter (
    f32 a,
    f32 b,
    f32 pars)
{
    f32 d = b - a;

    d = d > 180.0f ? d - 360.0f : d < -180.0f ? d + 360.0f : d;
    redde a + d * pars;
}

/* corpus et oculus inter duos gradus: motus lenis quacumque
 * celeritate schirmi */
interior vacuum
_inter_gradus (
    constans Cursus* cursus,
                f32  pars,
       MundusCorpus* corpus,
       StatuaOculus* oculus)
{
    constans MundusCorpus* c = &cursus->corpus_prius;
    constans StatuaOculus* o = &cursus->oculus_prior;

    *corpus          = cursus->lusor.corpus;
    *oculus          = cursus->oculus;
    corpus->x        = _inter(c->x, corpus->x, pars);
    corpus->y        = _inter(c->y, corpus->y, pars);
    corpus->z        = _inter(c->z, corpus->z, pars);
    oculus->locus.x  = _inter(o->locus.x, oculus->locus.x, pars);
    oculus->locus.y  = _inter(o->locus.y, oculus->locus.y, pars);
    oculus->locus.z  = _inter(o->locus.z, oculus->locus.z, pars);
    oculus->gyrus    = _gyrus_inter(o->gyrus, oculus->gyrus, pars);
    oculus->inclinatio  = _inter(o->inclinatio, oculus->inclinatio,
        pars);
}

interior vacuum
_scribere (
                Cursus* cursus,
                   i32  y,
    constans character* textus)
{
    chorda c = chorda_ex_literis(textus, cursus->quadri);

    tabula_pixelorum_pingere_chordam(cursus->scriptura, VII, y + I, c,
        RGB(XX, XXV, XXXV));
    tabula_pixelorum_pingere_chordam(cursus->scriptura, VI, y, c,
        RGB(CCL, CCL, CCXL));
}

/* index, aut dum luditur status in summo */
interior vacuum
_scripturam_pingere (
    Cursus* cursus)
{
    constans TiroLudus* l        = &cursus->ludus;
                   i32  restant  = tiro_ludus_secundae(l);
             character  textus[C];

    si (cursus->pagina != PAGINA_NULLA)
    {
        index_ludi_pingere(&cursus->index, cursus->scriptura,
            cursus->quadri);
    }
    alioquin
    {
        tabula_pixelorum_vacare(cursus->scriptura, ZEPHYRUM);
        sprintf(textus, "Round %u   Lights %u/%u   Time %u:%02u",
            l->gyrus, l->capta, l->luminum, restant / LX, restant % LX);
        _scribere(cursus, V, textus);
        si (l->gyrus == I)
        {
            _scribere(cursus, INDEX_LUDI_ALTITUDO - XXII,
                "WASD walk  Shift run  Space jump");
            _scribere(cursus, INDEX_LUDI_ALTITUDO - XII,
                "Arrows look  Esc pause");
        }
    }
    (vacuum)pictrix_tabulam_pingere(cursus->pro.pictrix,
        cursus->scriptura, VERUM);
}

interior b32
_capere (
                vacuum* ctx,
    constans character* via)
{
    Cursus* cursus = (Cursus*)ctx;

    redde captura_quadrum_scribere(&cursus->captura,
        cursus->pro.pictrix, cursus->piscina, via);
}

interior vacuum
_pingere (
    Cursus* cursus)
{
    StatuaPictrixLux lux = statua_pictrix_lux_ordinaria();
        MundusCorpus corpus;
        StatuaOculus oculus;
                 i32 latitudo;
                 i32 altitudo;

    si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXXX, CLXX,
        CCX)))
    {
        redde;       /* fenestra minuta */
    }
    piscina_vacare(cursus->quadri);
    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    _inter_gradus(cursus, gradus_aequi_pars(&cursus->gradus), &corpus,
        &oculus);
    lux.umbrarum_distantia = 40.0f;
    tiro_scaenam_implere(&cursus->scaena, &cursus->lusor, &corpus,
        &cursus->ludus, (f32)cursus->graduum * GRADUS_SECUNDAE,
        cursus->pro.index, &lux, cursus->quadri);
    si (   statua_locatae_parare(cursus->pro.index, cursus->pro.sp)
           > ZEPHYRUM
        || !statua_locatae_scaenam_pingere(cursus->pro.index,
            cursus->pro.sp, &oculus, ZEPHYRUM, ZEPHYRUM, latitudo,
            altitudo, &lux, NIHIL))
    {
        cursus->fractum = !pictrix_amissa(cursus->pro.pictrix);
    }
    _scripturam_pingere(cursus);
    si (captura_indicis_curare(&cursus->captura, &cursus->tempus.passus,
        _capere, cursus) == CAPTURA_FRACTA)
    {
        cursus->fractum = VERUM;
    }
    (vacuum)pictrix_praesentare(cursus->pro.pictrix);
}


/* ==================================================
 * ANSA
 * ================================================== */

interior vacuum
_ansa (
    Cursus* cursus)
{
    i32 finis = (i32)cursus->cursus.quadra;
    s64 ms;

    horologium_ludi_incipere(&cursus->tempus, ZEPHYRUM);
    dum (   _iussa_curare(cursus) && !cursus->fractum
         && !cursus->finitum
         && !horologium_ludi_finitum(&cursus->tempus)
         && !proscaenium_machina_amissa(&cursus->pro)
         && (finis == ZEPHYRUM || cursus->quadra < finis))
    {
        si (!horologium_ludi_quadrum(&cursus->tempus, &ms))
        {
            fenestra_expectare_eventus(cursus->pro.fenestra,
                (Mora)horologium_ludi_mora(&cursus->tempus));
            perge;
        }
        _promovere(cursus, ms);
        soni_ludi_curare(&cursus->soni, ms);
        _pingere(cursus);
        cursus->quadra++;
    }
}


/* ==================================================
 * Initium et finis
 * ================================================== */

interior b32
_optiones_legere (
        Cursus*  cursus,
       integer   argc,
    character**  argv,
           b32*  usus)
{
     OptionesPars partes[II];
    OptionesCausa causa;

    cursus_ludi_initiare(&cursus->cursus, LUDUS);
    partes[ZEPHYRUM].titulus  = "Game";
    partes[ZEPHYRUM].tabula   = OPTIONES;
    partes[ZEPHYRUM].numerus  = OPTIONES_NUMERUS(OPTIONES);
    partes[ZEPHYRUM].sedes    = &cursus->optiones;
    partes[I]                 = cursus_ludi_pars(&cursus->cursus);
    *usus                     = FALSUM;
    si (!optiones_ludi_legere(partes, II, argc, argv, &causa))
    {
        chorda auxilium = optiones_ludi_usus(LUDUS, partes, II,
            cursus->piscina);

        *usus = causa.usus;
        si (!causa.usus)
        {
            fprintf(stderr, LUDUS ": %s\n", causa.textus);
            redde FALSUM;
        }
        imprimere("%.*s", (integer)auxilium.mensura,
            (constans character*)auxilium.datum);
        redde FALSUM;
    }
    si (!cursus_ludi_horologium(&cursus->cursus, XVI, &cursus->tempus,
        &cursus->captura))
    {
        fprintf(stderr, LUDUS ": -capturae needs -fixus and rising"
            " numbers like 30,60\n");
        redde FALSUM;
    }
    cursus->homo = cursus_ludi_homo(&cursus->cursus);
    redde VERUM;
}

interior b32
_acta_parare (
    Cursus* cursus)
{
    constans character* via    = cursus->cursus.acta;
                   i32  linea  = ZEPHYRUM;

    si (via[ZEPHYRUM])
    {
        chorda textus = filum_legere_totum(via, cursus->piscina);

        si (   textus.mensura == ZEPHYRUM
            || !acta_ludi_creare(&cursus->iterata, &ACTORUM_FORMA,
                ACTA_MAXIMA, cursus->piscina)
            || !acta_ludi_legere(&cursus->iterata, textus, &linea))
        {
            fprintf(stderr, LUDUS ": %s: cannot read, line %u\n", via,
                linea);
            redde FALSUM;
        }
    }
    redde !cursus->cursus.inscribe[ZEPHYRUM] || acta_ludi_creare(
        &cursus->inscripta, &ACTORUM_FORMA, ACTA_MAXIMA,
        cursus->piscina);
}

/* servata, mores, sonus: solum cum homo ludit. Quod deest ludum non
 * sistit */
interior b32
_hominis_parare (
    Cursus* cursus)
{
    character via[CURSUS_LUDI_VIA];

    cursus->mei.oculi_celeritas = 1.0f;
    (vacuum)cursus_ludi_domus(&cursus->cursus, PLAGULA_MORUM, via);
    si (!mores_ludi_aperire(&cursus->mores, via, MEI,
        (i32)(magnitudo(MEI) / magnitudo(MEI[ZEPHYRUM])), &cursus->mei,
        cursus->piscina))
    {
        fprintf(stderr, LUDUS ": settings: %s\n",
            cursus->mores.causa.textus);
        redde FALSUM;
    }
    si (cursus->mores.causa.textus[ZEPHYRUM])
    {
        fprintf(stderr, LUDUS ": settings are not remembered: %s\n",
            cursus->mores.causa.textus);
    }
    cursus->loculi_adsunt = cursus->optiones.gyrus == 0
        && cursus_ludi_domus(&cursus->cursus, SEDES_SERVATORUM, via)
        && loculi_ludi_initiare(&cursus->loculi, via,
               &TIRO_SERVATI_FORMA, LOCULI);
    si (   cursus->homo && cursus->optiones.sonus
        && !soni_ludi_aperire(&cursus->soni, LUDUS, SONORUM, SONI,
            NIHIL, NIHIL, cursus->piscina))
    {
        fprintf(stderr, LUDUS ": no sound\n");
    }
    redde VERUM;
}

interior b32
_mundum_parare (
    Cursus* cursus)
{
    si (   !tiro_scaenam_struere(&cursus->scaena,
            cursus->optiones.persona, cursus->optiones.res,
            cursus->piscina)
        || !tiro_scaenae_lusorem_parare(&cursus->scaena, &cursus->lusor,
            cursus->piscina))
    {
        redde FALSUM;
    }
    cursus->oculi_celeritas = cursus->lusor.mores.oculi_celeritas;
    cursus->oculi_inclinationis =
        cursus->lusor.mores.oculi_celeritas_inclinationis;
    cursus->progressus = tiro_progressus_novus();
    si (cursus->optiones.gyrus > 0)
    {
        cursus->progressus.gyrus = (i32)cursus->optiones.gyrus;
    }
    redde _gyrum_incipere(cursus);
}

/* pagina prima: petita; aut ludus statim (gyrus datus, acta); aut
 * titulus */
interior vacuum
_primam_aperire (
    Cursus* cursus)
{
    b32 statim = cursus->optiones.gyrus > 0
        || (cursus->cursus.electiones.numerus == ZEPHYRUM
            && (cursus->iterata.capacitas > ZEPHYRUM
                || cursus->inscripta.capacitas > ZEPHYRUM));

    cursus->redeundum = PAGINA_TITULI;
    si (   cursus->optiones.pagina > 0 && (cursus->loculi_adsunt
        || cursus->optiones.pagina != PAGINA_LOCULORUM))
    {
        _paginam_aperire(cursus, (Pagina)cursus->optiones.pagina);
        redde;
    }
    _paginam_aperire(cursus, statim ? PAGINA_NULLA : PAGINA_TITULI);
}

/* omnia ordine contrario; servatum iam scriptum est */
interior i32
_claudere (
    Cursus* cursus)
{
    tiro_servata_claudere(&cursus->servata);
    si (cursus->loculi_adsunt)
    {
        loculi_ludi_claudere(&cursus->loculi);
    }
    soni_ludi_claudere(&cursus->soni);
    mores_ludi_claudere(&cursus->mores);
    redde proscaenium_claudere(&cursus->pro);
}

interior integer
_ludere (
    Cursus* cursus)
{
    constans character* inscribe = cursus->cursus.inscribe;
                   i32  relictae;

    gradus_aequi_initiare(&cursus->gradus, TIRO_GRADUS_PER_SECUNDAM,
        GRADUS_PER_QUADRUM);
    cursus->scriptura = tabula_pixelorum_creare_nuda(cursus->piscina,
        INDEX_LUDI_LATITUDO, INDEX_LUDI_ALTITUDO);
    si (!_acta_parare(cursus) || !_hominis_parare(cursus))
    {
        (vacuum)_claudere(cursus);
        redde I;
    }
    si (   !cursus->scriptura || !_mundum_parare(cursus)
        || !ligamina_initiare(&cursus->ligamina, LIGAMINA, LIGAMINUM,
            ACTIONES)
        || !cursus_ludi_fenestram_aperire(&cursus->cursus, TITULUS,
            PICTIONES_MAXIMAE, LOCATAE_MAXIMAE, cursus->piscina,
            &cursus->pro))
    {
        (vacuum)_claudere(cursus);
        fprintf(stderr, LUDUS ": cannot start (window, graphics card"
            " or memory)\n");
        redde I;
    }
    _mores_adhibere(cursus);
    _primam_aperire(cursus);
    _ansa(cursus);
    si (   inscribe[ZEPHYRUM] && !filum_scribere(inscribe,
        acta_ludi_scribere(&cursus->inscripta, cursus->piscina)))
    {
        fprintf(stderr, LUDUS ": %s: cannot write\n", inscribe);
        cursus->fractum = VERUM;
    }
    imprimere(LUDUS ": finis: quadra %u gradus %u gyrus %u lumina %u/%u"
        " sigillum %08x\n", cursus->quadra, cursus->graduum,
        cursus->ludus.gyrus, cursus->ludus.capta, cursus->ludus.luminum,
        cursus->sigillum);
    relictae = _claudere(cursus);
    si (proscaenium_amissionem_nuntiare(&cursus->pro, TITULUS,
        cursus->scriptio))
    {
        redde I;
    }
    si (relictae > ZEPHYRUM)
    {
        fprintf(stderr, LUDUS ": res machinae relictae: %u\n",
            relictae);
        redde I;
    }
    redde cursus->fractum ? I : ZEPHYRUM;
}

integer
principale (
      integer   argc,
    character** argv)
{
    Piscina* piscina;
     Cursus* cursus;
    integer  exitus = II;
        b32  usus;

    si (provenientia_respondere((s32)argc, argv, &provenientia_tiro))
    {
        redde ZEPHYRUM;
    }
    piscina  = piscina_generare_dynamicum(LUDUS, M * M);
    cursus   = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*cursus), VIII);
    si (!cursus)
    {
        redde I;
    }
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina  = piscina;
    cursus->quadri   = piscina_generare_dynamicum(LUDUS ".quadri",
        LXIV * M);
    si (_optiones_legere(cursus, argc, argv, &usus))
    {
        exitus = _ludere(cursus);
    }
    alioquin si (usus)
    {
        exitus = ZEPHYRUM;
    }
    piscina_destruere(cursus->quadri);
    piscina_destruere(piscina);
    redde exitus;
}
