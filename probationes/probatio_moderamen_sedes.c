/* probatio_moderamen_sedes.c - sedes moderaminum (moderamen_sedes.h)
 *
 * ordo: sedes 0 .. III, quintum neglectum. signum: duo cum signo
 * sedes servant utroque ordine. tituli: duo diversa sine signo
 * item. gemina: duo eadem sine signo - primum rediens sedem
 * novissime vacatam capit. custodia: sedes cum signo memorata
 * moderamen sine signo non accipit, nec signum sedem sine signo.
 * nova: ignotum sedem numquam usam ante vacantem capit. vetus:
 * omnibus usis infima vacans rescribitur. recusat.
 */
#include "latina.h"
#include "piscina.h"
#include "moderamen.h"
#include "moderamen_sedes.h"
#include "credo.h"
#include <string.h>

interior ModeramenIdentitas
_quis (
    constans character* titulus,
                   b32  signum_adest,
                   i64  signum)
{
    ModeramenIdentitas q;
                   i32 longitudo = (i32)strlen(titulus);

    memset(&q, ZEPHYRUM, magnitudo(q));
    q.familia           = MODERAMEN_FAMILIA_XBOX;
    q.tituli_longitudo  = longitudo;
    memcpy(q.titulus, titulus, (size_t)longitudo);
    q.signum_adest  = signum_adest;
    q.signum        = signum;
    redde q;
}

interior s32
_assidere (
       ModeramenSedilia* s,
     constans character* titulus,
                    b32  signum_adest,
                    i64  signum)
{
    ModeramenIdentitas q = _quis(titulus, signum_adest, signum);

    redde moderamen_sedilia_assidere(s, &q);
}

interior vacuum
_sectio_ordo (
    CredoContextus* c)
{
                 ModeramenSedilia  s;
      constans ModeramenIdentitas* q;

    (vacuum)c;
    memset(&s, 0x5A, magnitudo(s));
    moderamen_sedilia_initiare(&s);
    CREDO_FALSUM (moderamen_sedilia_occupata(&s, ZEPHYRUM));
    CREDO_VERUM (moderamen_sedilia_identitas(&s, ZEPHYRUM) == NIHIL);
    CREDO_AEQUALIS_S32 (_assidere(&s, "a", FALSUM, ZEPHYRUM),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_assidere(&s, "b", FALSUM, ZEPHYRUM), I);
    CREDO_AEQUALIS_S32 (_assidere(&s, "c", FALSUM, ZEPHYRUM), II);
    CREDO_AEQUALIS_S32 (_assidere(&s, "d", FALSUM, ZEPHYRUM), III);
    CREDO_VERUM (moderamen_sedilia_occupata(&s, ZEPHYRUM));
    CREDO_VERUM (moderamen_sedilia_occupata(&s, III));
    CREDO_AEQUALIS_I32 (s.neglecta, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_assidere(&s, "e", FALSUM, ZEPHYRUM), -1);
    CREDO_AEQUALIS_I32 (s.neglecta, I);
    CREDO_AEQUALIS_S32 (_assidere(&s, "a", FALSUM, ZEPHYRUM), -1);
    CREDO_AEQUALIS_I32 (s.neglecta, II);
    q = moderamen_sedilia_identitas(&s, II);
    CREDO_VERUM (q != NIHIL);
    si (q != NIHIL)
    {
        CREDO_AEQUALIS_I32 (q->tituli_longitudo, I);
        CREDO_VERUM (q->titulus[ZEPHYRUM] == 'c');
        CREDO_AEQUALIS_I32 ((i32)q->familia,
            (i32)MODERAMEN_FAMILIA_XBOX);
    }
    /* sedes vacata ultimum meminit */
    CREDO_VERUM (moderamen_sedilia_surgere(&s, II));
    CREDO_FALSUM (moderamen_sedilia_occupata(&s, II));
    q = moderamen_sedilia_identitas(&s, II);
    CREDO_VERUM (q != NIHIL && q->titulus[ZEPHYRUM] == 'c');
}

/* duo cum signo, TITULO EODEM: signum solum ea distinguit */
interior vacuum
_sectio_signum (
    CredoContextus* c)
{
    ModeramenSedilia s;

    (vacuum)c;
    moderamen_sedilia_initiare(&s);
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", VERUM, XI), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", VERUM, XXII), I);
    /* 0 surgit, deinde I; I prius redit */
    CREDO_VERUM (moderamen_sedilia_surgere(&s, ZEPHYRUM));
    CREDO_VERUM (moderamen_sedilia_surgere(&s, I));
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", VERUM, XI), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", VERUM, XXII), I);
    /* I surgit, deinde 0; I prius redit */
    CREDO_VERUM (moderamen_sedilia_surgere(&s, I));
    CREDO_VERUM (moderamen_sedilia_surgere(&s, ZEPHYRUM));
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", VERUM, XXII), I);
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", VERUM, XI), ZEPHYRUM);
    /* 0 surgit, deinde I; 0 prius redit */
    CREDO_VERUM (moderamen_sedilia_surgere(&s, ZEPHYRUM));
    CREDO_VERUM (moderamen_sedilia_surgere(&s, I));
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", VERUM, XXII), I);
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", VERUM, XI), ZEPHYRUM);
    /* signum sedis OCCUPATAE non capitur: alterum cum signo eodem
     * sedem novam accipit */
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", VERUM, XI), II);
    CREDO_AEQUALIS_I32 (s.neglecta, ZEPHYRUM);
}

interior vacuum
_sectio_tituli (
    CredoContextus* c)
{
      ModeramenSedilia s;
    ModeramenIdentitas q;

    (vacuum)c;
    moderamen_sedilia_initiare(&s);
    CREDO_AEQUALIS_S32 (_assidere(&s, "alpha", FALSUM, ZEPHYRUM),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_assidere(&s, "beta", FALSUM, ZEPHYRUM), I);
    CREDO_VERUM (moderamen_sedilia_surgere(&s, ZEPHYRUM));
    CREDO_VERUM (moderamen_sedilia_surgere(&s, I));
    CREDO_AEQUALIS_S32 (_assidere(&s, "alpha", FALSUM, ZEPHYRUM),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_assidere(&s, "beta", FALSUM, ZEPHYRUM), I);
    CREDO_VERUM (moderamen_sedilia_surgere(&s, I));
    CREDO_VERUM (moderamen_sedilia_surgere(&s, ZEPHYRUM));
    CREDO_AEQUALIS_S32 (_assidere(&s, "beta", FALSUM, ZEPHYRUM), I);
    CREDO_AEQUALIS_S32 (_assidere(&s, "alpha", FALSUM, ZEPHYRUM),
        ZEPHYRUM);
    /* titulus longior cum initio eodem alius est */
    CREDO_VERUM (moderamen_sedilia_surgere(&s, I));
    CREDO_AEQUALIS_S32 (_assidere(&s, "betae", FALSUM, ZEPHYRUM), II);
    CREDO_VERUM (moderamen_sedilia_surgere(&s, II));
    CREDO_AEQUALIS_S32 (_assidere(&s, "bet", FALSUM, ZEPHYRUM), III);
    /* familia alia cum titulo eodem alia est: omnes usae, ergo
     * infima vacans (I, memoria "beta" rescripta) */
    q          = _quis("betae", FALSUM, ZEPHYRUM);
    q.familia  = MODERAMEN_FAMILIA_NINTENDO;
    CREDO_AEQUALIS_S32 (moderamen_sedilia_assidere(&s, &q), I);
}

interior vacuum
_sectio_gemina (
    CredoContextus* c)
{
    ModeramenSedilia s;

    (vacuum)c;
    moderamen_sedilia_initiare(&s);
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", FALSUM, ZEPHYRUM),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", FALSUM, ZEPHYRUM), I);
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", FALSUM, ZEPHYRUM), II);
    /* ordo vacationis: I, 0, II - novissima II, deinde 0, deinde I */
    CREDO_VERUM (moderamen_sedilia_surgere(&s, I));
    CREDO_VERUM (moderamen_sedilia_surgere(&s, ZEPHYRUM));
    CREDO_VERUM (moderamen_sedilia_surgere(&s, II));
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", FALSUM, ZEPHYRUM), II);
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", FALSUM, ZEPHYRUM),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", FALSUM, ZEPHYRUM), I);
    /* una sola surgit et redit: sedem suam recipit */
    CREDO_VERUM (moderamen_sedilia_surgere(&s, I));
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", FALSUM, ZEPHYRUM), I);
    /* ordo II, I: novissima I */
    CREDO_VERUM (moderamen_sedilia_surgere(&s, II));
    CREDO_VERUM (moderamen_sedilia_surgere(&s, I));
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", FALSUM, ZEPHYRUM), I);
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", FALSUM, ZEPHYRUM), II);
    CREDO_AEQUALIS_I32 (s.neglecta, ZEPHYRUM);
}

interior vacuum
_sectio_custodia (
    CredoContextus* c)
{
    ModeramenSedilia s;

    (vacuum)c;
    moderamen_sedilia_initiare(&s);
    /* sedes 0 cum signo memorata */
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", VERUM, XI), ZEPHYRUM);
    CREDO_VERUM (moderamen_sedilia_surgere(&s, ZEPHYRUM));
    /* idem titulus sine signo: non sedem 0 */
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", FALSUM, ZEPHYRUM), I);
    /* signum aliud: non sedem 0 */
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", VERUM, XII), II);
    /* signum verum: sedem 0 */
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", VERUM, XI), ZEPHYRUM);
    /* sedes I sine signo memorata (signum 0 in memoria): moderamen
     * CUM signo 0 eam non agnoscit */
    CREDO_VERUM (moderamen_sedilia_surgere(&s, I));
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", VERUM, ZEPHYRUM), III);
    CREDO_AEQUALIS_S32 (_assidere(&s, "pad", FALSUM, ZEPHYRUM), I);
}

interior vacuum
_sectio_nova (
    CredoContextus* c)
{
    ModeramenSedilia s;

    (vacuum)c;
    moderamen_sedilia_initiare(&s);
    CREDO_AEQUALIS_S32 (_assidere(&s, "x", FALSUM, ZEPHYRUM),
        ZEPHYRUM);
    CREDO_VERUM (moderamen_sedilia_surgere(&s, ZEPHYRUM));
    /* ignotum: sedes I numquam usa, non 0 vacans */
    CREDO_AEQUALIS_S32 (_assidere(&s, "z", FALSUM, ZEPHYRUM), I);
    CREDO_AEQUALIS_S32 (_assidere(&s, "x", FALSUM, ZEPHYRUM),
        ZEPHYRUM);
}

interior vacuum
_sectio_vetus (
    CredoContextus* c)
{
                 ModeramenSedilia  s;
      constans ModeramenIdentitas* q;

    (vacuum)c;
    moderamen_sedilia_initiare(&s);
    CREDO_AEQUALIS_S32 (_assidere(&s, "a", FALSUM, ZEPHYRUM),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_assidere(&s, "b", FALSUM, ZEPHYRUM), I);
    CREDO_AEQUALIS_S32 (_assidere(&s, "c", FALSUM, ZEPHYRUM), II);
    CREDO_AEQUALIS_S32 (_assidere(&s, "d", FALSUM, ZEPHYRUM), III);
    CREDO_VERUM (moderamen_sedilia_surgere(&s, II));
    CREDO_VERUM (moderamen_sedilia_surgere(&s, I));
    /* ignotum: infima vacans I, non novissime vacata nec II */
    CREDO_AEQUALIS_S32 (_assidere(&s, "z", FALSUM, ZEPHYRUM), I);
    q = moderamen_sedilia_identitas(&s, I);
    CREDO_VERUM (q != NIHIL && q->titulus[ZEPHYRUM] == 'z');
    /* "b" memoriam amisit: sedem II (solam vacantem) capit et "c"
     * rescribit */
    CREDO_AEQUALIS_S32 (_assidere(&s, "b", FALSUM, ZEPHYRUM), II);
    CREDO_AEQUALIS_S32 (_assidere(&s, "c", FALSUM, ZEPHYRUM), -1);
    CREDO_AEQUALIS_I32 (s.neglecta, I);
    /* neglectum nihil mutavit */
    q = moderamen_sedilia_identitas(&s, II);
    CREDO_VERUM (q != NIHIL && q->titulus[ZEPHYRUM] == 'b');
}

interior vacuum
_sectio_recusat (
    CredoContextus* c)
{
      ModeramenSedilia s;
    ModeramenIdentitas q = _quis("pad", FALSUM, ZEPHYRUM);

    (vacuum)c;
    moderamen_sedilia_initiare(&s);
    moderamen_sedilia_initiare(NIHIL);
    CREDO_AEQUALIS_S32 (moderamen_sedilia_assidere(NIHIL, &q), -1);
    CREDO_AEQUALIS_S32 (moderamen_sedilia_assidere(&s, NIHIL), -1);
    q.tituli_longitudo = MODERAMEN_TITULI_MAXIMI + I;
    CREDO_AEQUALIS_S32 (moderamen_sedilia_assidere(&s, &q), -1);
    CREDO_AEQUALIS_I32 (s.neglecta, ZEPHYRUM);
    CREDO_FALSUM (moderamen_sedilia_occupata(&s, ZEPHYRUM));
    q.tituli_longitudo = MODERAMEN_TITULI_MAXIMI;
    CREDO_AEQUALIS_S32 (moderamen_sedilia_assidere(&s, &q),
        ZEPHYRUM);
    /* surgere: numquam usa, extra fines, bis */
    CREDO_FALSUM (moderamen_sedilia_surgere(&s, I));
    CREDO_FALSUM (moderamen_sedilia_surgere(&s,
        MODERAMEN_SEDES_MAXIMAE));
    CREDO_FALSUM (moderamen_sedilia_surgere(NIHIL, ZEPHYRUM));
    CREDO_VERUM (moderamen_sedilia_surgere(&s, ZEPHYRUM));
    CREDO_FALSUM (moderamen_sedilia_surgere(&s, ZEPHYRUM));
    CREDO_AEQUALIS_I32 (s.vacationes, I);
    CREDO_FALSUM (moderamen_sedilia_occupata(NIHIL, ZEPHYRUM));
    CREDO_VERUM (moderamen_sedilia_identitas(NIHIL, ZEPHYRUM)
        == NIHIL);
    CREDO_VERUM (moderamen_sedilia_identitas(&s, I) == NIHIL);
}

/* custos post sedilia: sedes extra fines eum legeret */
nomen structura {
    ModeramenSedilia sedilia;
                 i32 custos[LXIV];
} SediliaCumCustode;

interior vacuum
_sectio_fines (
    CredoContextus* c)
{
    SediliaCumCustode  totus;
     ModeramenSedilia* s = &totus.sedilia;

    (vacuum)c;
    moderamen_sedilia_initiare(s);
    memset((character*)(s->sedes + MODERAMEN_SEDES_MAXIMAE), 0x5A,
        magnitudo(totus) - magnitudo(s->sedes));
    CREDO_FALSUM (moderamen_sedilia_occupata(s,
        MODERAMEN_SEDES_MAXIMAE));
    CREDO_VERUM (moderamen_sedilia_identitas(s,
        MODERAMEN_SEDES_MAXIMAE) == NIHIL);
    CREDO_FALSUM (moderamen_sedilia_surgere(s,
        MODERAMEN_SEDES_MAXIMAE));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "ordo", _sectio_ordo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "signum", _sectio_signum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tituli", _sectio_tituli, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gemina", _sectio_gemina, NIHIL, NIHIL, NIHIL, NIHIL },
    { "custodia", _sectio_custodia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nova", _sectio_nova, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vetus", _sectio_vetus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusat", _sectio_recusat, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fines", _sectio_fines, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("moderamen_sedes", SECTIONES);
}
