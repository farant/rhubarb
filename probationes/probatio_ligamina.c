/* probatio_ligamina.c - claves et bullae ad actiones ligatae */
#include "latina.h"
#include "eventus.h"
#include "ligamina.h"
#include "moderamen.h"
#include "credo.h"
#include <string.h>

nomen enumeratio {
    ACTIO_DEXTRA = ZEPHYRUM,
    ACTIO_SINISTRA,
    ACTIO_DEORSUM,
    ACTIO_SALTUS,
    ACTIONES
} Actio;

hic_manens constans Ligamen TABULA[] = {
    { ACTIO_DEXTRA, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { ACTIO_DEXTRA, LIGAMEN_RUNA, 'd' },
    { ACTIO_SINISTRA, LIGAMEN_RUNA, 'a' },
    { ACTIO_DEORSUM, LIGAMEN_BACULUS_DEORSUM, LXXV },
    { ACTIO_SALTUS, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { ACTIO_SALTUS, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA }
};

#define NUMERUS \
    ((i32)(magnitudo(TABULA) / magnitudo(TABULA[ZEPHYRUM])))

interior b32
_clavis (
    Ligamina* l,
         b32  pressa,
         i32  clavis,
         s32  runa)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus = pressa ? EVENTUS_CLAVIS_DEPRESSUS
        : EVENTUS_CLAVIS_LIBERATUS;
    e.datum.clavis.clavis  = (clavis_t)clavis;
    e.datum.clavis.runa    = runa;
    redde ligamina_eventum_accipere(l, &e);
}

interior vacuum
_moderamen (
                 Ligamina* l,
    ModeramenNotitiaGenus  genus,
                      i32  bullae,
                      s16  x,
                      s16  y)
{
    ModeramenNotitia n;

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.genus              = genus;
    n.lectio.bullae      = bullae;
    n.lectio.sinister_x  = x;
    n.lectio.sinister_y  = y;
    ligamina_notitiam_accipere(l, &n);
}

interior vacuum
_sectio_claves (
    CredoContextus* c)
{
    Ligamina l;
     Eventus e;

    (vacuum)c;
    CREDO_VERUM(ligamina_initiare(&l, TABULA, NUMERUS, ACTIONES));
    CREDO_GRADUS("pressa: tenta et ictus semel; iterata ictus non est");
    CREDO_VERUM(_clavis(&l, VERUM, CLAVIS_DEXTER, ZEPHYRUM));
    CREDO_VERUM(ligamina_tenta(&l, ACTIO_DEXTRA));
    CREDO_VERUM(ligamina_ictum(&l, ACTIO_DEXTRA));
    CREDO_FALSUM(ligamina_ictum(&l, ACTIO_DEXTRA));
    CREDO_VERUM(_clavis(&l, VERUM, CLAVIS_DEXTER, ZEPHYRUM));
    CREDO_FALSUM(ligamina_ictum(&l, ACTIO_DEXTRA));

    CREDO_GRADUS("duae claves actionis: altera soluta, actio manet");
    CREDO_VERUM(_clavis(&l, VERUM, 'd', 'd'));
    CREDO_VERUM(_clavis(&l, FALSUM, CLAVIS_DEXTER, ZEPHYRUM));
    CREDO_VERUM(ligamina_tenta(&l, ACTIO_DEXTRA));
    CREDO_VERUM(_clavis(&l, FALSUM, 'd', 'd'));
    CREDO_FALSUM(ligamina_tenta(&l, ACTIO_DEXTRA));

    CREDO_GRADUS("ictus brevior quadro manet; clavis aliena nihil");
    (vacuum)_clavis(&l, VERUM, CLAVIS_SPATIUM, ' ');
    (vacuum)_clavis(&l, FALSUM, CLAVIS_SPATIUM, ' ');
    CREDO_FALSUM(ligamina_tenta(&l, ACTIO_SALTUS));
    CREDO_VERUM(ligamina_ictum(&l, ACTIO_SALTUS));
    CREDO_FALSUM(_clavis(&l, VERUM, 'z', 'z'));

    CREDO_GRADUS("axis");
    CREDO_VERUM(ligamina_axis(&l, ACTIO_SINISTRA, ACTIO_DEXTRA, 0.5f)
        == 0.5f);
    (vacuum)_clavis(&l, VERUM, 'a', 'a');
    CREDO_VERUM(ligamina_axis(&l, ACTIO_SINISTRA, ACTIO_DEXTRA, 0.5f)
        == -1.0f);
    (vacuum)_clavis(&l, VERUM, 'd', 'd');
    CREDO_VERUM(ligamina_axis(&l, ACTIO_SINISTRA, ACTIO_DEXTRA, 0.5f)
        == 0.0f);

    CREDO_GRADUS("focus amissus omnia liberat, ictus quoque");
    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus = EVENTUS_DEFOCUS;
    CREDO_FALSUM(ligamina_eventum_accipere(&l, &e));
    CREDO_FALSUM(ligamina_tenta(&l, ACTIO_DEXTRA));
    CREDO_FALSUM(ligamina_ictum(&l, ACTIO_DEXTRA));
}

interior vacuum
_sectio_moderamen (
    CredoContextus* c)
{
    Ligamina l;
         i32 a = (i32)I << MODERAMEN_BULLA_INFERA;

    (vacuum)c;
    CREDO_VERUM(ligamina_initiare(&l, TABULA, NUMERUS, ACTIONES));
    _moderamen(&l, MODERAMEN_NOTITIA_CONEXA, ZEPHYRUM, ZEPHYRUM,
        ZEPHYRUM);
    CREDO_GRADUS("bulla et clavis eiusdem actionis");
    _moderamen(&l, MODERAMEN_NOTITIA_MUTATA, a, ZEPHYRUM, ZEPHYRUM);
    CREDO_VERUM(ligamina_ictum(&l, ACTIO_SALTUS));
    (vacuum)_clavis(&l, VERUM, CLAVIS_SPATIUM, ' ');
    _moderamen(&l, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, ZEPHYRUM,
        ZEPHYRUM);
    CREDO_VERUM(ligamina_tenta(&l, ACTIO_SALTUS));

    CREDO_GRADUS("baculus: infra limen nihil, ultra limen actio");
    _moderamen(&l, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, ZEPHYRUM,
        -20000);
    CREDO_FALSUM(ligamina_tenta(&l, ACTIO_DEORSUM));
    CREDO_VERUM(ligamina_baculus(&l).sursum < -0.3f);
    _moderamen(&l, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, ZEPHYRUM,
        -32000);
    CREDO_VERUM(ligamina_tenta(&l, ACTIO_DEORSUM));
    CREDO_VERUM(ligamina_ictum(&l, ACTIO_DEORSUM));

    CREDO_GRADUS("seiunctum solvit");
    _moderamen(&l, MODERAMEN_NOTITIA_SEIUNCTA, ZEPHYRUM, ZEPHYRUM,
        ZEPHYRUM);
    CREDO_FALSUM(ligamina_tenta(&l, ACTIO_DEORSUM));
}

/* locus novus (ligamina_liberare) dum aliquid tenetur: ictus nullus
 * donec solvitur et iterum premitur */
interior vacuum
_sectio_trans_locum (
    CredoContextus* c)
{
    Ligamina l;
     Eventus e;
         i32 a = (i32)I << MODERAMEN_BULLA_INFERA;

    (vacuum)c;
    CREDO_VERUM(ligamina_initiare(&l, TABULA, NUMERUS, ACTIONES));

    CREDO_GRADUS("clavis iterata tenta est, ictus numquam");
    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus                = EVENTUS_CLAVIS_DEPRESSUS;
    e.datum.clavis.actio   = EVENTUS_ACTIO_ITERATA;
    e.datum.clavis.clavis  = CLAVIS_SPATIUM;
    CREDO_VERUM(ligamina_eventum_accipere(&l, &e));
    CREDO_VERUM(ligamina_tenta(&l, ACTIO_SALTUS));
    CREDO_FALSUM(ligamina_ictum(&l, ACTIO_SALTUS));
    (vacuum)_clavis(&l, FALSUM, CLAVIS_SPATIUM, ' ');
    (vacuum)_clavis(&l, VERUM, CLAVIS_SPATIUM, ' ');
    CREDO_VERUM(ligamina_ictum(&l, ACTIO_SALTUS));

    CREDO_GRADUS("bulla alibi pressa tacet donec solvitur");
    ligamina_liberare(&l);
    ligamina_bullam_tacere(&l, ACTIO_SALTUS);
    _moderamen(&l, MODERAMEN_NOTITIA_MUTATA, a, ZEPHYRUM, ZEPHYRUM);
    CREDO_FALSUM(ligamina_ictum(&l, ACTIO_SALTUS));
    _moderamen(&l, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, ZEPHYRUM,
        ZEPHYRUM);
    _moderamen(&l, MODERAMEN_NOTITIA_MUTATA, a, ZEPHYRUM, ZEPHYRUM);
    CREDO_VERUM(ligamina_ictum(&l, ACTIO_SALTUS));

    CREDO_GRADUS("clavem non tacet");
    ligamina_liberare(&l);
    ligamina_bullam_tacere(&l, ACTIO_SALTUS);
    (vacuum)_clavis(&l, VERUM, CLAVIS_SPATIUM, ' ');
    CREDO_VERUM(ligamina_ictum(&l, ACTIO_SALTUS));
}

interior vacuum
_sectio_prava (
    CredoContextus* c)
{
    Ligamina l;

    (vacuum)c;
    CREDO_GRADUS("actio extra fines et tabula nimis longa recusantur");
    CREDO_FALSUM(ligamina_initiare(&l, TABULA, NUMERUS, ACTIO_SALTUS));
    CREDO_FALSUM(_clavis(&l, VERUM, CLAVIS_DEXTER, ZEPHYRUM));
    CREDO_FALSUM(ligamina_initiare(&l, TABULA, LIGAMINA_MAXIMA + I,
        ACTIONES));
    CREDO_VERUM(ligamina_initiare(&l, TABULA, NUMERUS, ACTIONES));
    CREDO_FALSUM(ligamina_ictum(&l, ACTIONES));
    CREDO_FALSUM(ligamina_tenta(&l, ACTIONES));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "claves", _sectio_claves, NIHIL, NIHIL, NIHIL, NIHIL },
    { "moderamen", _sectio_moderamen, NIHIL, NIHIL, NIHIL, NIHIL },
    { "trans locum", _sectio_trans_locum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "prava", _sectio_prava, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ligamina", SECTIONES);
}
