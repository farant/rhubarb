/* probatio_moderamen_fixa.c - inscripta vera Frani per viam totam
 *
 * Quattuor inscripta (probationes/fixa/moderamen/), instrumento
 * bin/moderamen cum Xbox per Bluetooth capta, sine moderamine
 * leguntur: capta -> moderamen_accipere -> anulus -> zona.
 *
 * bullae: sedecim bullae singulae, pressa deinde remissa. quies:
 * baculi iacti et remissi, deinde quieti. impulsus: baculus
 * sinister lente ad dextram. duo: duo moderamina, unum cadit et
 * redit dum alterum premitur.
 *
 * In omnibus duo moderamina conexa erant; alterum tacet nec ideo
 * seiungitur. macOS ipsum baculum quietum ad 0 reducit: zona
 * nostra hic in transitu solo probatur (lectiones intra zonam).
 *
 * Duo inscripta Windows (fixa/moderamen/windows/, fons XInput):
 * ibi lectiones CRUDAE veniunt, baculus quietus numquam 0 est et
 * tremit. quies: baculi iacti, deinde decem secundis quieti.
 * reditus: bulla, moderamen exstinctum et iterum accensum, bulla.
 * Moderamen Frani locus 0 est; locus 1 umbra est (conexa, semper
 * nihil).
 */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "filum.h"
#include "internamentum.h"
#include "moderamen.h"
#include "moderamen_sedes.h"
#include "moderamen_introitus.h"
#include "moderamen_stml.h"
#include "moderamen_zona.h"
#include "credo.h"
#include <string.h>

#define VIA_BULLAE    "probationes/fixa/moderamen/bullae.stml"
#define VIA_QUIES     "probationes/fixa/moderamen/quies.stml"
#define VIA_IMPULSUS  "probationes/fixa/moderamen/impulsus.stml"
#define VIA_DUO       "probationes/fixa/moderamen/duo.stml"
#define VIA_WINDOWS_QUIES \
    "probationes/fixa/moderamen/windows/quies.stml"
#define VIA_WINDOWS_REDITUS \
    "probationes/fixa/moderamen/windows/reditus.stml"

#define NOTITIAE_MAXIMAE  CXXVIII
#define BULLAE_SEDECIM    0xFFFF
#define LIMEN_TRAHENTIS   LXIV
#define PROPE_SUMMUM      32700
#define ORA_ZONAE         MXXIV
#define TITULUS_XINPUT    "XInput"
/* post hoc tempus baculi inscripti quies iacent */
#define QUIES_AB_MS       837

nomen structura {
    ModeramenNotitia notitiae[NOTITIAE_MAXIMAE];
    /* lectio ante zonam, ut fons eam dedit */
     ModeramenLectio crudae[NOTITIAE_MAXIMAE];
    /* sedes 0 lectionem habet post notitiam hanc */
                 b32 prima_adest[NOTITIAE_MAXIMAE];
                 i32 numerus;
           Moderamen moderamen;
} Cursus;

/* Inscriptum per viam totam: quodque captum acceptum, anulus post
 * quodque haustus; notitiae post zonam ordinariam servantur */
interior Cursus*
_currere (
        CredoContextus* c,
    constans character* via)
{
    InternamentumChorda* intern = internamentum_creare(c->piscina);
                 Cursus* cursus = (Cursus*)piscina_allocare(
                     c->piscina, magnitudo(Cursus));
                 chorda textus = filum_legere_totum(via,
                     c->piscina);
                    Xar* capta;
                    i32  k;

    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    moderamen_initiare(&cursus->moderamen);
    CREDO_VERUM (textus.mensura > ZEPHYRUM);
    capta = moderamen_legere_stml(chorda_ut_cstr(textus,
        c->piscina), c->piscina, intern);
    CREDO_NON_NIHIL (capta);
    per (k = ZEPHYRUM; k < xar_numerus(capta); k++)
    {
        ModeramenNotitia n;

        CREDO_VERUM (moderamen_accipere(&cursus->moderamen,
            (constans ModeramenCaptum*)xar_obtinere(capta, k)));
        dum (moderamen_anulus_haurire(&cursus->moderamen.anulus,
            &n))
        {
            si (cursus->numerus < NOTITIAE_MAXIMAE)
            {
                cursus->crudae[cursus->numerus] = n.lectio;
                n.lectio = moderamen_zona_applicare(&n.lectio,
                    MODERAMEN_ZONA_ORDINARIA);
                cursus->notitiae[cursus->numerus] = n;
                cursus->prima_adest[cursus->numerus] =
                    moderamen_anulus_lectio(&cursus->moderamen.anulus,
                    ZEPHYRUM) != NIHIL;
            }
            cursus->numerus++;
        }
    }
    CREDO_AEQUALIS_I32 (cursus->numerus, xar_numerus(capta));
    CREDO_AEQUALIS_I32 (cursus->moderamen.anulus.amissae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (cursus->moderamen.anulus.remotae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (cursus->moderamen.anulus.confusae,
        ZEPHYRUM);
    redde cursus;
}

/* Initium commune: duo CONEXA (sedes 0, 1), in fine duo SEIUNCTA */
interior vacuum
_credere_margines (
    constans Cursus* cursus)
{
    i32 n = cursus->numerus;

    CREDO_VERUM (n >= IV && n <= NOTITIAE_MAXIMAE);
    CREDO_VERUM (cursus->notitiae[ZEPHYRUM].genus
        == MODERAMEN_NOTITIA_CONEXA);
    CREDO_AEQUALIS_I32 (cursus->notitiae[ZEPHYRUM].sedes, ZEPHYRUM);
    CREDO_VERUM (cursus->notitiae[I].genus
        == MODERAMEN_NOTITIA_CONEXA);
    CREDO_AEQUALIS_I32 (cursus->notitiae[I].sedes, I);
    CREDO_VERUM (cursus->notitiae[n - II].genus
        == MODERAMEN_NOTITIA_SEIUNCTA);
    CREDO_VERUM (cursus->notitiae[n - I].genus
        == MODERAMEN_NOTITIA_SEIUNCTA);
    CREDO_VERUM (cursus->notitiae[n - II].sedes
        != cursus->notitiae[n - I].sedes);
}

/* VERUM si notitia media est: MUTATA sedis 1 (sedes 0 tacet) */
interior b32
_media_sedis_unius (
    constans ModeramenNotitia* n)
{
    redde n->genus == MODERAMEN_NOTITIA_MUTATA && n->sedes == I;
}

interior vacuum
_sectio_bullae (
    CredoContextus* c)
{
    Cursus* cursus  = _currere(c, VIA_BULLAE);
       i32  visae   = ZEPHYRUM;
       i32  prior   = ZEPHYRUM;
       i32  k;

    _credere_margines(cursus);
    per (k = II; k < cursus->numerus - II; k++)
    {
        constans ModeramenNotitia* n = &cursus->notitiae[k];
                              i32  b = n->lectio.bullae;

        CREDO_VERUM (_media_sedis_unius(n));
        /* numquam duae bullae simul */
        CREDO_AEQUALIS_I32 (b & (b - I), ZEPHYRUM);
        si (b != ZEPHYRUM && b != prior)
        {
            /* pressa ex nulla, nec bis */
            CREDO_AEQUALIS_I32 (prior, ZEPHYRUM);
            CREDO_AEQUALIS_I32 (visae & b, ZEPHYRUM);
            visae |= b;
        }
        /* bulla trahentis et valor eius consentiunt */
        CREDO_VERUM (moderamen_lectio_bulla(&n->lectio,
            MODERAMEN_BULLA_TRAHENS_SINISTER)
            == (n->lectio.trahens_sinister >= LIMEN_TRAHENTIS));
        CREDO_VERUM (moderamen_lectio_bulla(&n->lectio,
            MODERAMEN_BULLA_TRAHENS_DEXTER)
            == (n->lectio.trahens_dexter >= LIMEN_TRAHENTIS));
        prior = b;
    }
    /* ultima remissa; sedecim visae, domus numquam */
    CREDO_AEQUALIS_I32 (prior, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (visae, BULLAE_SEDECIM);
}

interior vacuum
_sectio_quies (
    CredoContextus* c)
{
                       Cursus* cursus   = _currere(c, VIA_QUIES);
                          s32  summum   = ZEPHYRUM;
                          s32  infimum  = ZEPHYRUM;
                          i32  k;
    constans ModeramenNotitia* ultima;

    _credere_margines(cursus);
    per (k = II; k < cursus->numerus - II; k++)
    {
        constans ModeramenNotitia* n = &cursus->notitiae[k];

        CREDO_VERUM (_media_sedis_unius(n));
        CREDO_AEQUALIS_I32 (n->lectio.bullae, ZEPHYRUM);
        si ((s32)n->lectio.dexter_x > summum)
        {
            summum = (s32)n->lectio.dexter_x;
        }
        si ((s32)n->lectio.sinister_x < infimum)
        {
            infimum = (s32)n->lectio.sinister_x;
        }
    }
    /* iactus ad margines pervenit */
    CREDO_MAIOR_AUT_AEQUALIS_S32 (summum, PROPE_SUMMUM);
    CREDO_MINOR_AUT_AEQUALIS_S32 (infimum, -PROPE_SUMMUM);
    /* rediens baculus dexter intra zonam (-817, 125) lectus est:
     * exacte nihil, dum sinister adhuc extra zonam it */
    ultima = &cursus->notitiae[cursus->numerus - IV];
    CREDO_AEQUALIS_S32 ((s32)ultima->lectio.dexter_x, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)ultima->lectio.dexter_y, ZEPHYRUM);
    CREDO_MAIOR_S32 ((s32)ultima->lectio.sinister_x, ZEPHYRUM);
    /* quies: exacte nihil in utroque, et sex secundis manet */
    ultima = &cursus->notitiae[cursus->numerus - III];
    CREDO_AEQUALIS_S32 ((s32)ultima->lectio.sinister_x, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)ultima->lectio.sinister_y, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)ultima->lectio.dexter_x, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)ultima->lectio.dexter_y, ZEPHYRUM);
    CREDO_VERUM (cursus->notitiae[cursus->numerus - II].tempus_ms
        - ultima->tempus_ms > (s64)VI * M);
}

interior vacuum
_sectio_impulsus (
    CredoContextus* c)
{
    Cursus* cursus  = _currere(c, VIA_IMPULSUS);
       s32  prior   = ZEPHYRUM;
       s32  primus  = ZEPHYRUM;
       i32  nullae  = ZEPHYRUM;
       i32  k;

    _credere_margines(cursus);
    /* duae ultimae mediae: baculus remissus */
    per (k = II; k < cursus->numerus - IV; k++)
    {
        constans ModeramenNotitia* n = &cursus->notitiae[k];
                              s32  x = (s32)n->lectio.sinister_x;

        CREDO_VERUM (_media_sedis_unius(n));
        /* ascensus numquam recedit */
        CREDO_MAIOR_AUT_AEQUALIS_S32 (x, prior);
        si (x == ZEPHYRUM)
        {
            nullae++;
        } alioquin si (primus == ZEPHYRUM)
        {
            primus = x;
        }
        prior = x;
    }
    /* intra zonam lectiones verae (764 .. 3391) nihil dant */
    CREDO_AEQUALIS_I32 (nullae, VI);
    /* in ora zonae nullus saltus: prima extra zonam parva */
    CREDO_MAIOR_S32 (primus, ZEPHYRUM);
    CREDO_MINOR_S32 (primus, ORA_ZONAE);
    CREDO_MAIOR_AUT_AEQUALIS_S32 (prior, PROPE_SUMMUM);
    /* rediens intra zonam lectus (381, 2044), deinde quietus:
     * uterque exacte nihil */
    per (k = cursus->numerus - IV; k < cursus->numerus - II; k++)
    {
        constans ModeramenNotitia* n = &cursus->notitiae[k];

        CREDO_VERUM (_media_sedis_unius(n));
        CREDO_AEQUALIS_S32 ((s32)n->lectio.sinister_x, ZEPHYRUM);
        CREDO_AEQUALIS_S32 ((s32)n->lectio.sinister_y, ZEPHYRUM);
    }
}

interior vacuum
_sectio_duo (
    CredoContextus* c)
{
    Cursus* cursus       = _currere(c, VIA_DUO);
       i32  pressae[II];
       i32  in_absentia  = ZEPHYRUM;
       b32  abest        = FALSUM;
       i32  casus_sedis  = ZEPHYRUM;
       i32  reditus      = ZEPHYRUM;
       i32  k;

    pressae[ZEPHYRUM]  = ZEPHYRUM;
    pressae[I]         = ZEPHYRUM;
    _credere_margines(cursus);
    per (k = II; k < cursus->numerus - II; k++)
    {
        constans ModeramenNotitia* n = &cursus->notitiae[k];

        CREDO_VERUM (n->sedes < II);
        si (n->sedes >= II)
        {
            perge;
        }
        /* absens lectionem non habet; praesens habet */
        si (n->genus == MODERAMEN_NOTITIA_MUTATA)
        {
            CREDO_VERUM (cursus->prima_adest[k] == !abest);
        }
        si (n->genus == MODERAMEN_NOTITIA_SEIUNCTA)
        {
            CREDO_FALSUM (abest);
            CREDO_AEQUALIS_I32 (n->sedes, ZEPHYRUM);
            abest = VERUM;
            casus_sedis++;
        } alioquin si (n->genus == MODERAMEN_NOTITIA_CONEXA)
        {
            /* rediens sedem suam recipit */
            CREDO_VERUM (abest);
            CREDO_AEQUALIS_I32 (n->sedes, ZEPHYRUM);
            abest = FALSUM;
            reditus++;
        } alioquin si (n->lectio.bullae != ZEPHYRUM)
        {
            CREDO_AEQUALIS_I32 (n->lectio.bullae, I);
            pressae[n->sedes]++;
            si (abest)
            {
                CREDO_AEQUALIS_I32 (n->sedes, I);
                in_absentia++;
            }
        }
    }
    CREDO_AEQUALIS_I32 (casus_sedis, I);
    CREDO_AEQUALIS_I32 (reditus, I);
    CREDO_AEQUALIS_I32 (pressae[ZEPHYRUM], II);
    CREDO_AEQUALIS_I32 (pressae[I], VI);
    CREDO_AEQUALIS_I32 (in_absentia, IV);
}

/* sedes moderamen XInput tenet aut tenuit: xbox, sine signo */
interior vacuum
_credere_xinput (
    constans Cursus* cursus,
                i32  sedes)
{
    constans ModeramenIdentitas* identitas =
        moderamen_sedilia_identitas(&cursus->moderamen.sedilia,
        sedes);

    CREDO_NON_NIHIL (identitas);
    si (identitas == NIHIL)
    {
        redde;
    }
    CREDO_VERUM (identitas->familia == MODERAMEN_FAMILIA_XBOX);
    CREDO_FALSUM (identitas->signum_adest);
    CREDO_AEQUALIS_I32 (identitas->tituli_longitudo,
        (i32)strlen(TITULUS_XINPUT));
    CREDO_VERUM (memcmp(identitas->titulus, TITULUS_XINPUT,
        strlen(TITULUS_XINPUT)) == ZEPHYRUM);
}

/* VERUM si ambo baculi lectionis exacte nihil sunt */
interior b32
_baculi_nulli (
    constans ModeramenLectio* lectio)
{
    redde lectio->sinister_x == ZEPHYRUM
        && lectio->sinister_y == ZEPHYRUM
        && lectio->dexter_x == ZEPHYRUM
        && lectio->dexter_y == ZEPHYRUM;
}

interior vacuum
_sectio_windows_quies (
    CredoContextus* c)
{
    Cursus* cursus   = _currere(c, VIA_WINDOWS_QUIES);
       s32  summum   = ZEPHYRUM;
       s32  infimum  = ZEPHYRUM;
       i32  quietae  = ZEPHYRUM;
       i32  motae    = ZEPHYRUM;
       s32  imum     = ZEPHYRUM;
       i32  k;

    _credere_margines(cursus);
    _credere_xinput(cursus, ZEPHYRUM);
    _credere_xinput(cursus, I);
    per (k = II; k < cursus->numerus - II; k++)
    {
        constans ModeramenNotitia* n      = &cursus->notitiae[k];
         constans ModeramenLectio* cruda  = &cursus->crudae[k];

        /* umbra (sedes 1) tacet */
        CREDO_VERUM (n->genus == MODERAMEN_NOTITIA_MUTATA);
        CREDO_AEQUALIS_I32 (n->sedes, ZEPHYRUM);
        CREDO_AEQUALIS_I32 (n->lectio.bullae, ZEPHYRUM);
        si ((s32)cruda->dexter_x > summum)
        {
            summum = (s32)cruda->dexter_x;
        }
        si ((s32)cruda->sinister_x < infimum)
        {
            infimum = (s32)cruda->sinister_x;
        }
        si ((s32)n->lectio.sinister_x < imum)
        {
            imum = (s32)n->lectio.sinister_x;
        }
        si (n->tempus_ms < (s64)QUIES_AB_MS)
        {
            perge;
        }
        /* quies: fons tremorem crudum dat, zona exacte nihil */
        CREDO_VERUM (_baculi_nulli(&n->lectio));
        quietae++;
        si (!_baculi_nulli(cruda))
        {
            motae++;
        }
    }
    /* iactus crudus ad margines ipsos pervenit */
    CREDO_AEQUALIS_S32 (summum, (s32)MODERAMEN_AXIS_MAXIMUS);
    CREDO_AEQUALIS_S32 (infimum, -(s32)MODERAMEN_AXIS_MAXIMUS);
    /* et zona iactum plenum transmittit */
    CREDO_MINOR_AUT_AEQUALIS_S32 (imum, -PROPE_SUMMUM);
    /* quindecim lectiones quietae, omnes crudae non nullae */
    CREDO_AEQUALIS_I32 (quietae, XV);
    CREDO_AEQUALIS_I32 (motae, XV);
}

interior vacuum
_sectio_windows_reditus (
    CredoContextus* c)
{
    Cursus* cursus        = _currere(c, VIA_WINDOWS_REDITUS);
       i32  pressae_ante  = ZEPHYRUM;
       i32  pressae_post  = ZEPHYRUM;
       i32  casus_sedis   = ZEPHYRUM;
       i32  reditus       = ZEPHYRUM;
       b32  abest         = FALSUM;
       i32  k;

    CREDO_AEQUALIS_I32 (cursus->numerus, XXII);
    _credere_margines(cursus);
    per (k = II; k < cursus->numerus - II; k++)
    {
        constans ModeramenNotitia* n = &cursus->notitiae[k];

        /* umbra (sedes 1) tacet nec cadit; sedes tertia nulla */
        CREDO_AEQUALIS_I32 (n->sedes, ZEPHYRUM);
        /* tota inscriptio intra zonam iacet */
        CREDO_VERUM (_baculi_nulli(&n->lectio));
        si (n->genus == MODERAMEN_NOTITIA_SEIUNCTA)
        {
            CREDO_FALSUM (abest);
            CREDO_FALSUM (cursus->prima_adest[k]);
            abest = VERUM;
            casus_sedis++;
        } alioquin si (n->genus == MODERAMEN_NOTITIA_CONEXA)
        {
            /* rediens sine signo sedem suam recipit */
            CREDO_VERUM (abest);
            CREDO_VERUM (cursus->prima_adest[k]);
            CREDO_FALSUM (_baculi_nulli(&cursus->crudae[k]));
            abest = FALSUM;
            reditus++;
        } alioquin si (n->lectio.bullae != ZEPHYRUM)
        {
            CREDO_AEQUALIS_I32 (n->lectio.bullae, I);
            si (reditus == ZEPHYRUM)
            {
                pressae_ante++;
            } alioquin
            {
                pressae_post++;
            }
        }
    }
    CREDO_AEQUALIS_I32 (casus_sedis, I);
    CREDO_AEQUALIS_I32 (reditus, I);
    CREDO_AEQUALIS_I32 (pressae_ante, I);
    CREDO_AEQUALIS_I32 (pressae_post, I);
    _credere_xinput(cursus, ZEPHYRUM);
    _credere_xinput(cursus, I);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "bullae", _sectio_bullae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quies", _sectio_quies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "impulsus", _sectio_impulsus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "duo", _sectio_duo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "windows quies", _sectio_windows_quies, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "windows reditus", _sectio_windows_reditus, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("moderamen_fixa", SECTIONES);
}
