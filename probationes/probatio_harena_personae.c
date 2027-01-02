/* probatio_harena_personae.c - personae servatae harenae et index earum:
 * cursus vetus integer manet, nihil deletur, digitus idem potest ac
 * clavis */
#include "latina.h"
#include "artes.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "harena_electio.h"
#include "harena_personae.h"
#include "harena_reditus.h"
#include "personae_ludi.h"
#include <stdio.h>
#include <string.h>

hic_manens character RADIX[DCC];
hic_manens HarenaElectio E;

interior b32
_locum_parare (
         CredoContextus* c,
    constans character*  titulus)
{
    /* area credonis radicem nimis longam dare potest: proprium locum */
    sprintf(RADIX, "build/harena_personae_%s", titulus);
    (vacuum)c;
    (vacuum)filum_arborem_delere(RADIX);
    memset(&E, ZEPHYRUM, magnitudo(E));
    redde filum_directorium_creare_cum_parentibus(RADIX);
}

interior b32
_scribere (
    constans character* titulus,
    constans character* textus)
{
    character via[M];

    sprintf(via, "%s/%s", RADIX, titulus);
    redde filum_scribere_literis(via, textus);
}

interior b32
_idem (
         CredoContextus* c,
     constans character* titulus,
     constans character* textus)
{
    character via[M];

    sprintf(via, "%s/%s", RADIX, titulus);
    redde filum_existit(via) && strcmp(chorda_ut_cstr(
        filum_legere_totum(via, c->piscina), c->piscina), textus)
        == ZEPHYRUM;
}

interior vacuum
_cursus_textus (
    character* textus)
{
    HarenaReditus r;

    memset(&r, ZEPHYRUM, magnitudo(r));
    r.semen           = 4321u;
    r.persona         = III;
    r.profunditas     = VII;
    r.vita            = II;
    r.peculium.nummi  = LXV;
    harena_reditus_scribere(&r, textus);
}

interior HarenaElectioExitus
_agere (
        CredoContextus* c,
    HarenaElectioActio  actio)
{
    redde harena_electio_agere(&E, actio, c->piscina);
}

interior vacuum
_sectio_vetus (
    CredoContextus* c)
{
             character  cursus[HARENA_REDITUS_TEXTUS];
             character  artium[ARTES_LINEA_MAXIMA];
                 Artes  artes;
    HarenaPersonaeViae  viae;

    CREDO_VERUM(_locum_parare(c, "vetus"));
    _cursus_textus(cursus);
    artes_incipere(&artes);
    artes.merita = IV;
    artes_scribere(&artes, artium);
    CREDO_VERUM(_scribere("cursus.txt", cursus));
    CREDO_VERUM(_scribere("artes.txt", artium));
    CREDO_VERUM(_scribere("experientia.txt", "37"));

    CREDO_GRADUS("qui ante indicem ludebat primus in indice est");
    CREDO_VERUM(harena_electio_aperire(&E, RADIX, c->piscina));
    CREDO_VERUM(E.modus == HARENA_ELECTIO_INDEX);
    CREDO_AEQUALIS_I32(E.servatae.numerus, I);
    CREDO_VERUM(E.servatae.loculi[ZEPHYRUM].vetus);
    CREDO_AEQUALIS_I32(harena_electio_persona(&E), III);
    CREDO_AEQUALIS_S32(E.servatae.loculi[ZEPHYRUM].gradus, V);
    CREDO_AEQUALIS_S32(E.servatae.loculi[ZEPHYRUM].solum, VII);
    CREDO_AEQUALIS_S32(E.servatae.loculi[ZEPHYRUM].nummi, LXV);

    CREDO_GRADUS("semel nominatur, figura eius proponitur");
    CREDO_VERUM(_agere(c, HARENA_ELECTIO_ELIGERE)
        == HARENA_ELECTIO_MANET);
    CREDO_VERUM(E.modus == HARENA_ELECTIO_CREATIO && E.vetus);
    CREDO_AEQUALIS_I32(E.persona, III);
    CREDO_VERUM(_agere(c, HARENA_ELECTIO_ELIGERE)
        == HARENA_ELECTIO_INTRAT);
    CREDO_AEQUALIS_I32(E.locus, ZEPHYRUM);

    CREDO_GRADUS("plagulae eius octeto octeto eaedem, loco eodem");
    CREDO_VERUM(_idem(c, "cursus.txt", cursus));
    CREDO_VERUM(_idem(c, "artes.txt", artium));
    CREDO_VERUM(_idem(c, "experientia.txt", "37"));
    CREDO_VERUM(_idem(c, "persona.txt", "raccoon Hazel\n"));
    harena_personae_viae(RADIX, ZEPHYRUM, &viae);
    CREDO_VERUM(filum_existit(viae.cursus));

    CREDO_GRADUS("deinde statim intrat");
    CREDO_VERUM(harena_electio_aperire(&E, RADIX, c->piscina));
    CREDO_FALSUM(E.servatae.loculi[ZEPHYRUM].vetus);
    CREDO_VERUM(_agere(c, HARENA_ELECTIO_ELIGERE)
        == HARENA_ELECTIO_INTRAT);
}

interior vacuum
_sectio_creatio (
    CredoContextus* c)
{
    HarenaPersonaeViae viae;
                   i32 k;

    CREDO_VERUM(_locum_parare(c, "creatio"));
    CREDO_GRADUS("sine servatis creatio statim patet, sine reditu");
    CREDO_VERUM(harena_electio_aperire(&E, RADIX, c->piscina));
    CREDO_VERUM(E.modus == HARENA_ELECTIO_CREATIO);
    CREDO_VERUM(harena_electio_tactus(&E)
        == HARENA_TACTUS_CREATIO_PRIMA);
    (vacuum)_agere(c, HARENA_ELECTIO_SURSUM);
    CREDO_AEQUALIS_I32(E.persona, PERSONAE_LUDI - I);
    CREDO_VERUM(_agere(c, HARENA_ELECTIO_ELIGERE)
        == HARENA_ELECTIO_INTRAT);
    CREDO_AEQUALIS_I32(E.locus, ZEPHYRUM);

    CREDO_GRADUS("altera suum directorium et aliud nomen habet");
    CREDO_VERUM(harena_electio_aperire(&E, RADIX, c->piscina));
    (vacuum)_agere(c, HARENA_ELECTIO_DEORSUM);
    CREDO_AEQUALIS_I32(harena_electio_persona(&E), PERSONAE_LUDI);
    CREDO_VERUM(harena_electio_tactus(&E)
        == HARENA_TACTUS_PERSONA_NOVA);
    (vacuum)_agere(c, HARENA_ELECTIO_ELIGERE);
    CREDO_AEQUALIS_I32(E.titulus, I);
    CREDO_VERUM(_agere(c, HARENA_ELECTIO_ELIGERE)
        == HARENA_ELECTIO_INTRAT);
    CREDO_AEQUALIS_I32(E.locus, I);
    harena_personae_viae(RADIX, I, &viae);
    CREDO_VERUM(filum_existit(viae.persona));
    CREDO_FALSUM(filum_existit(viae.artes));

    CREDO_GRADUS("proxime lusa eligitur; loculi implentur, ultra nihil");
    CREDO_VERUM(harena_electio_aperire(&E, RADIX, c->piscina));
    CREDO_AEQUALIS_I32(E.linea, I);
    per (k = II; k < HARENA_PERSONARUM_LOCULI; k++)
    {
        i32 locus;

        CREDO_VERUM(harena_personam_creare(&E.servatae, ZEPHYRUM,
            nomen_personae(k), &locus, c->piscina));
        CREDO_AEQUALIS_I32(locus, k);
    }
    CREDO_FALSUM(harena_personam_creare(&E.servatae, ZEPHYRUM, "Ultra",
        &k, c->piscina));
    E.linea = HARENA_PERSONARUM_LOCULI - I;
    (vacuum)_agere(c, HARENA_ELECTIO_DEORSUM);
    CREDO_AEQUALIS_I32(E.linea, HARENA_PERSONARUM_LOCULI);
    CREDO_AEQUALIS_I32(E.ordo_primus, HARENA_PERSONARUM_LOCULI + I
        - HARENA_ELECTIONIS_ORDINES);

    CREDO_GRADUS("linea ultima plenum esse dicit, nihil creat");
    CREDO_VERUM(_agere(c, HARENA_ELECTIO_ELIGERE)
        == HARENA_ELECTIO_MANET);
    CREDO_VERUM(E.modus == HARENA_ELECTIO_INDEX);
    CREDO_NON_NIHIL(E.monitum);
    (vacuum)_agere(c, HARENA_ELECTIO_DEORSUM);
    CREDO_AEQUALIS_I32(E.linea, ZEPHYRUM);
    CREDO_AEQUALIS_I32(E.ordo_primus, ZEPHYRUM);
    CREDO_NIHIL(E.monitum);

    CREDO_GRADUS("digitus volvit: electa manet, linea visa tangitur");
    harena_electio_trahere(&E, VERUM, 250, 150, -34);
    CREDO_AEQUALIS_I32(E.ordo_primus, II);
    harena_electio_trahere(&E, VERUM, 250, 150, -51);
    CREDO_AEQUALIS_I32(E.ordo_primus, III);
    harena_electio_trahere(&E, FALSUM, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM);
    CREDO_AEQUALIS_I32(E.ordo_primus, III);
    CREDO_AEQUALIS_I32(E.linea, ZEPHYRUM);
    CREDO_AEQUALIS_I32(E.servatae.numerus, HARENA_PERSONARUM_LOCULI);
    harena_electio_tangere(&E, 250, 19 + 17 + 4);
    CREDO_AEQUALIS_I32(E.linea, IV);

    CREDO_GRADUS("extra tabellam et dum rogatur nihil volvitur");
    harena_electio_trahere(&E, VERUM, 100, 100, -90);
    CREDO_AEQUALIS_I32(E.ordo_primus, III);
    (vacuum)_agere(c, HARENA_ELECTIO_SEPONERE);
    harena_electio_trahere(&E, VERUM, 250, 100, -90);
    CREDO_AEQUALIS_I32(E.ordo_primus, III);
    CREDO_AEQUALIS_I32(E.linea, IV);
    (vacuum)_agere(c, HARENA_ELECTIO_REDIRE);

    CREDO_GRADUS("linea plena tacta monet, creationem non aperit");
    harena_electio_trahere(&E, VERUM, 250, 150, -9000);
    harena_electio_trahere(&E, FALSUM, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM);
    harena_electio_tangere(&E, 250, 19 + 17 * 8 + 4);
    CREDO_AEQUALIS_I32(E.linea, HARENA_PERSONARUM_LOCULI);
    CREDO_VERUM(E.modus == HARENA_ELECTIO_INDEX);
    CREDO_NON_NIHIL(E.monitum);
}

interior vacuum
_sectio_sepositio (
    CredoContextus* c)
{
    character cursus[HARENA_REDITUS_TEXTUS];
          i32 locus;

    CREDO_VERUM(_locum_parare(c, "sepositio"));
    _cursus_textus(cursus);
    CREDO_VERUM(harena_electio_aperire(&E, RADIX, c->piscina));
    CREDO_VERUM(harena_personam_creare(&E.servatae, II, "Moss", &locus,
        c->piscina));
    CREDO_VERUM(_scribere("cursus.txt", cursus));
    CREDO_VERUM(harena_electio_aperire(&E, RADIX, c->piscina));

    CREDO_GRADUS("bulla \"Keep\" nihil tollit");
    (vacuum)_agere(c, HARENA_ELECTIO_SEPONERE);
    CREDO_VERUM(harena_electio_tactus(&E) == HARENA_TACTUS_SEPONENDA);
    (vacuum)_agere(c, HARENA_ELECTIO_REDIRE);
    CREDO_AEQUALIS_I32(E.servatae.numerus, I);

    CREDO_GRADUS("seposita ex indice abit, plagulae manent");
    (vacuum)_agere(c, HARENA_ELECTIO_SEPONERE);
    (vacuum)_agere(c, HARENA_ELECTIO_ELIGERE);
    CREDO_AEQUALIS_I32(E.servatae.numerus, ZEPHYRUM);
    CREDO_VERUM(_idem(c, "seposita-1/persona.txt", "golem Moss\n"));
    CREDO_VERUM(_idem(c, "seposita-1/cursus.txt", cursus));

    CREDO_GRADUS("nova in loculo relicto artes alienas non accipit");
    CREDO_VERUM(_scribere("persona.txt", "fox Pip\n"));
    CREDO_VERUM(filum_directorium_creare_cum_parentibus(
        "build/harena_personae_sepositio/persona-2"));
    CREDO_VERUM(_scribere("persona-2/artes.txt", "aliena"));
    CREDO_VERUM(harena_electio_aperire(&E, RADIX, c->piscina));
    CREDO_AEQUALIS_I32(E.servatae.numerus, I);
    CREDO_VERUM(harena_personam_creare(&E.servatae, V, "Wren", &locus,
        c->piscina));
    CREDO_AEQUALIS_I32(locus, I);
    CREDO_VERUM(_idem(c, "seposita-2/artes.txt", "aliena"));

    CREDO_GRADUS("persona.txt laesa: loculus manet, denuo nominatur");
    CREDO_VERUM(_scribere("persona.txt", "dragon"));
    CREDO_VERUM(harena_electio_aperire(&E, RADIX, c->piscina));
    CREDO_AEQUALIS_I32(E.servatae.numerus, II);
    CREDO_VERUM(E.servatae.loculi[ZEPHYRUM].vetus);
}

interior vacuum
_sectio_digitus (
    CredoContextus* c)
{
    i32 locus;

    CREDO_VERUM(_locum_parare(c, "digitus"));
    CREDO_VERUM(harena_electio_aperire(&E, RADIX, c->piscina));
    CREDO_VERUM(harena_personam_creare(&E.servatae, ZEPHYRUM, "Moss",
        &locus, c->piscina));
    CREDO_VERUM(harena_personam_creare(&E.servatae, I, "Pip", &locus,
        c->piscina));
    CREDO_VERUM(harena_electio_aperire(&E, RADIX, c->piscina));

    CREDO_GRADUS("linea tacta eligitur; extra tabellam nihil");
    harena_electio_tangere(&E, 250, 19 + 17 + 4);
    CREDO_AEQUALIS_I32(E.linea, I);
    harena_electio_tangere(&E, 100, 20);
    harena_electio_tangere(&E, 250, 5);
    harena_electio_tangere(&E, 250, 160);
    harena_electio_tangere(&E, -5, -5);
    CREDO_AEQUALIS_I32(E.linea, I);
    CREDO_VERUM(E.modus == HARENA_ELECTIO_INDEX);

    CREDO_GRADUS("\"New character\" statim aperit; figura et nomen");
    harena_electio_tangere(&E, 250, 19 + 34 + 4);
    CREDO_VERUM(E.modus == HARENA_ELECTIO_CREATIO);
    harena_electio_tangere(&E, 250, 19 + 15 * 6 + 4);
    CREDO_AEQUALIS_I32(E.persona, VI);
    locus = E.titulus;
    harena_electio_tangere(&E, 300, 140);
    CREDO_AEQUALIS_I32(E.titulus, locus + I);
    harena_electio_tangere(&E, 210, 140);
    CREDO_AEQUALIS_I32(E.titulus, locus);

    CREDO_GRADUS("dum rogatur, lineae non tanguntur");
    (vacuum)_agere(c, HARENA_ELECTIO_REDIRE);
    E.linea = ZEPHYRUM;
    (vacuum)_agere(c, HARENA_ELECTIO_SEPONERE);
    harena_electio_tangere(&E, 250, 19 + 17 + 4);
    CREDO_AEQUALIS_I32(E.linea, ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "vetus", _sectio_vetus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "creatio", _sectio_creatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sepositio", _sectio_sepositio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "digitus", _sectio_digitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_personae", SECTIONES);
}
