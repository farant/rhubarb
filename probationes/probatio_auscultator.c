/* probatio_auscultator.c - Auscultator: plagula portus, rogatio et
 * responsum per 127.0.0.1, connexiones vitiosae abiectae. */

#include "latina.h"
#include "credo.h"
#include "auscultator.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "tcp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CONATUS     200000

/* via sub area sectionis (credo_area), non in build/ arboris: fabrica
 * scripturam extra aream membri recusat ('scripsit extra vestigium') */
interior constans character*
_portus_via (
    CredoContextus* c)
{
    constans character* area = credo_area(c);
                chorda  via;

    si (area == NIHIL)
    {
        area = "build";
    }
    via = chorda_concatenare(chorda_ex_literis(area, c->piscina),
        chorda_ex_literis("/portus.txt", c->piscina), c->piscina);
    redde chorda_ut_cstr(via, c->piscina);
}

/* cliens crudus ad auscultatorem */
interior TcpConnexio*
_cliens (
    Auscultator* a,
        Piscina* piscina)
{
    TcpResultus res = tcp_connectere("127.0.0.1",
        auscultator_portus(a), piscina);

    redde res.successus ? res.connexio : NIHIL;
}

interior b32
_mittere (
           TcpConnexio* c,
    constans character* textus)
{
    redde tcp_mittere_omnia(c, (constans i8*)(constans vacuum*)textus,
        (i32)strlen(textus));
}

/* rogare donec linea adsit aut conatus exhauriantur */
interior b32
_exspectare (
    Auscultator* a,
      character* linea,
            s32  conatus)
{
    s32 k;

    per (k = ZEPHYRUM; k < conatus; k++)
    {
        si (auscultator_rogatum(a, linea, AUSCULTATOR_LINEA_MAXIMA))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* totum quod par mittit usque ad clausuram legere */
interior s32
_haurire (
    TcpConnexio* c,
      character* textus,
            i32  capacitas)
{
    i32 lectum = ZEPHYRUM;

    per (;;)
    {
        s32 n = tcp_recipere(c, (i8*)(vacuum*)(textus + lectum),
            capacitas - I - lectum);

        si (n <= 0)
        {
            textus[lectum] = '\0';
            redde n == 0 ? (s32)lectum : -I;
        }
        lectum += (i32)n;
    }
}

interior vacuum
_sectio_plagula (
    CredoContextus* c)
{
    Auscultator* a;
    Auscultator* b;
      character  linea[AUSCULTATOR_LINEA_MAXIMA];
         chorda  textus;

    CREDO_GRADUS("creatio: portus apertus, plagula numerum tenet");
    a = auscultator_creare(_portus_via(c));
    CREDO_NON_NIHIL(a);
    CREDO_VERUM(auscultator_portus(a) > 1023);
    textus = filum_legere_totum(_portus_via(c), c->piscina);
    CREDO_VERUM(textus.mensura > II);
    CREDO_VERUM(textus.datum[textus.mensura - I] == '\n');

    CREDO_GRADUS("nemo rogat: FALSUM, sine mora");
    CREDO_FALSUM(auscultator_rogatum(a, linea,
        AUSCULTATOR_LINEA_MAXIMA));
    CREDO_FALSUM(auscultator_rogatum(a, linea, X));
    auscultator_respondere(a, "nihil pendet");

    CREDO_GRADUS("alter auscultator plagulam rescribit; prior eam "
        "non delet");
    b = auscultator_creare(_portus_via(c));
    CREDO_NON_NIHIL(b);
    CREDO_VERUM(auscultator_portus(b) != auscultator_portus(a));
    auscultator_destruere(a);
    CREDO_VERUM(filum_existit(_portus_via(c)));
    auscultator_destruere(b);
    CREDO_FALSUM(filum_existit(_portus_via(c)));

    CREDO_GRADUS("argumenta vitiosa");
    CREDO_NIHIL(auscultator_creare(NIHIL));
    CREDO_VERUM(auscultator_portus(NIHIL) == ZEPHYRUM);
    auscultator_destruere(NIHIL);
}

interior vacuum
_sectio_rogatio (
    CredoContextus* c)
{
    Auscultator* a = auscultator_creare(_portus_via(c));
    TcpConnexio* k;
      character  linea[AUSCULTATOR_LINEA_MAXIMA];
      character  responsum[CCLVI];
            s32  i;

    CREDO_NON_NIHIL(a);

    CREDO_GRADUS("linea it, responsum redit, connexio clauditur");
    k = _cliens(a, c->piscina);
    CREDO_NON_NIHIL(k);
    CREDO_VERUM(_mittere(k, "locus\n"));
    CREDO_VERUM(_exspectare(a, linea, CONATUS));
    CREDO_LITERAE_AEQUALES(linea, "locus");
    auscultator_respondere(a, "locus 1.00 2.00\n");
    CREDO_AEQUALIS_S32(_haurire(k, responsum, CCLVI), XVI);
    CREDO_LITERAE_AEQUALES(responsum, "locus 1.00 2.00\n");
    tcp_claudere(k);

    CREDO_GRADUS("finis CRLF tollitur; linea in partibus colligitur; "
        "post finem lineae reliqua neglecta");
    k = _cliens(a, c->piscina);
    CREDO_NON_NIHIL(k);
    CREDO_VERUM(_mittere(k, "imago "));
    /* infra patientiam: pars lineae manet */
    per (i = ZEPHYRUM; i < C; i++)
    {
        CREDO_FALSUM(auscultator_rogatum(a, linea,
            AUSCULTATOR_LINEA_MAXIMA));
    }
    CREDO_VERUM(_mittere(k, "a.png\r\nreliqua\n"));
    CREDO_VERUM(_exspectare(a, linea, CONATUS));
    CREDO_LITERAE_AEQUALES(linea, "imago a.png");
    auscultator_respondere(a, "bene\n");
    CREDO_AEQUALIS_S32(_haurire(k, responsum, CCLVI), V);
    tcp_claudere(k);

    CREDO_GRADUS("multae rogationes deinceps: memoria redditur");
    per (i = ZEPHYRUM; i < CC; i++)
    {
        k = _cliens(a, c->piscina);
        si (   !k || !_mittere(k, "status\n")
            || !_exspectare(a, linea, CONATUS))
        {
            frange;
        }
        auscultator_respondere(a, "s\n");
        tcp_claudere(k);
    }
    CREDO_AEQUALIS_S32(i, CC);

    CREDO_GRADUS("responsum vacuum: connexio sine litteris clauditur");
    k = _cliens(a, c->piscina);
    CREDO_NON_NIHIL(k);
    CREDO_VERUM(_mittere(k, "x\n"));
    CREDO_VERUM(_exspectare(a, linea, CONATUS));
    auscultator_respondere(a, NIHIL);
    CREDO_AEQUALIS_S32(_haurire(k, responsum, CCLVI), ZEPHYRUM);
    tcp_claudere(k);

    auscultator_destruere(a);
}

interior vacuum
_sectio_vitiosae (
    CredoContextus* c)
{
    Auscultator* a = auscultator_creare(_portus_via(c));
    TcpConnexio* k;
    TcpConnexio* alter;
      character  linea[AUSCULTATOR_LINEA_MAXIMA];
      character  longa[AUSCULTATOR_LINEA_MAXIMA + C];
      character  responsum[CCLVI];
            s32  i;

    CREDO_NON_NIHIL(a);

    CREDO_GRADUS("linea nimis longa: abicitur sine responso");
    memset(longa, 'a', magnitudo(longa) - I);
    longa[magnitudo(longa) - I]  = '\0';
    k                            = _cliens(a, c->piscina);
    CREDO_NON_NIHIL(k);
    CREDO_VERUM(_mittere(k, longa));
    CREDO_FALSUM(_exspectare(a, linea, AUSCULTATOR_PATIENTIA * III));
    CREDO_VERUM(_haurire(k, responsum, CCLVI) <= 0);
    tcp_claudere(k);

    CREDO_GRADUS("cliens tacens post patientiam abicitur; proximus "
        "servitur");
    k = _cliens(a, c->piscina);
    CREDO_NON_NIHIL(k);
    alter = _cliens(a, c->piscina);
    CREDO_NON_NIHIL(alter);
    CREDO_VERUM(_mittere(alter, "castella\n"));
    CREDO_VERUM(_exspectare(a, linea, CONATUS));
    CREDO_LITERAE_AEQUALES(linea, "castella");
    auscultator_respondere(a, "c\n");
    CREDO_AEQUALIS_S32(_haurire(alter, responsum, CCLVI), II);
    tcp_claudere(alter);
    tcp_claudere(k);

    CREDO_GRADUS("cliens ante responsum discedit: nihil ruit");
    k = _cliens(a, c->piscina);
    CREDO_NON_NIHIL(k);
    CREDO_VERUM(_mittere(k, "locus\n"));
    CREDO_VERUM(_exspectare(a, linea, CONATUS));
    tcp_claudere(k);
    auscultator_respondere(a, "nemo audit\n");

    CREDO_GRADUS("vocans non respondet: rogatio prior abicitur");
    k = _cliens(a, c->piscina);
    CREDO_NON_NIHIL(k);
    CREDO_VERUM(_mittere(k, "locus\n"));
    CREDO_VERUM(_exspectare(a, linea, CONATUS));
    per (i = ZEPHYRUM; i < X; i++)
    {
        (vacuum)auscultator_rogatum(a, linea,
            AUSCULTATOR_LINEA_MAXIMA);
    }
    CREDO_AEQUALIS_S32(_haurire(k, responsum, CCLVI), ZEPHYRUM);
    tcp_claudere(k);

    auscultator_destruere(a);
}

interior vacuum
_sectio_rogans (
    CredoContextus* c)
{
    Auscultator* a;
      character  responsum[CCLVI];

    (vacuum)c;
    CREDO_GRADUS("plagula deest: -1, responsum vacuum");
    (vacuum)filum_delere(_portus_via(c));
    strcpy(responsum, "vetus");
    CREDO_AEQUALIS_S32(auscultator_rogare(_portus_via(c), "locus",
        responsum, CCLVI), -I);
    CREDO_LITERAE_AEQUALES(responsum, "");

    CREDO_GRADUS("plagula vetus, nemo auscultat: -1");
    a = auscultator_creare(_portus_via(c));
    CREDO_NON_NIHIL(a);
    auscultator_destruere(a);
    CREDO_VERUM(filum_scribere_literis(_portus_via(c), "9\n"));
    CREDO_AEQUALIS_S32(auscultator_rogare(_portus_via(c), "locus",
        responsum, CCLVI), -I);
    CREDO_VERUM(filum_scribere_literis(_portus_via(c),
        "non numerus\n"));
    CREDO_AEQUALIS_S32(auscultator_rogare(_portus_via(c), "locus",
        responsum, CCLVI), -I);
    (vacuum)filum_delere(_portus_via(c));

    CREDO_GRADUS("argumenta vitiosa");
    CREDO_AEQUALIS_S32(auscultator_rogare(NIHIL, "locus", responsum,
        CCLVI), -I);
    CREDO_AEQUALIS_S32(auscultator_rogare(_portus_via(c), "locus",
        responsum, I), -I);
}

/* processus huius pid ex linea secunda plagulae */
interior vacuum
_sectio_tenens (
    CredoContextus* c)
{
    Auscultator* a;
         chorda  textus;
      character  plagula[LXIV];
      character* secunda;
            s32  pid;

    CREDO_GRADUS("nemo: plagula deest, vetus sine processu, vitiosa");
    (vacuum)filum_delere(_portus_via(c));
    CREDO_AEQUALIS_S32(auscultator_tenens(_portus_via(c)), ZEPHYRUM);
    CREDO_AEQUALIS_S32(auscultator_tenens(NIHIL), ZEPHYRUM);

    CREDO_GRADUS("vivus: pid eius; plagula manet, auscultat adhuc");
    a = auscultator_creare(_portus_via(c));
    CREDO_NECESSE_NON_NIHIL(a);
    textus = filum_legere_totum(_portus_via(c), c->piscina);
    CREDO_NECESSE(textus.mensura < LXIV);
    memcpy(plagula, textus.datum, (memoriae_index)textus.mensura);
    plagula[textus.mensura]  = '\0';
    secunda                  = strchr(plagula, '\n');
    CREDO_NECESSE_NON_NIHIL(secunda);
    pid = (s32)atol(secunda + I);
    CREDO_VERUM(pid > ZEPHYRUM);
    CREDO_AEQUALIS_S32(auscultator_tenens(_portus_via(c)), pid);
    CREDO_AEQUALIS_S32(auscultator_tenens(_portus_via(c)), pid);
    textus = filum_legere_totum(_portus_via(c), c->piscina);
    CREDO_VERUM(chorda_aequalis_literis(textus, plagula));

    CREDO_GRADUS("processus vivus, portus surdus: nemo");
    sprintf(plagula, "9\n%ld\n", (longus)pid);
    CREDO_VERUM(filum_scribere_literis(_portus_via(c), plagula));
    CREDO_AEQUALIS_S32(auscultator_tenens(_portus_via(c)), ZEPHYRUM);

    CREDO_GRADUS("portus apertus, processus mortuus aut tacitus: nemo");
    sprintf(plagula, "%u\n2147483646\n",
        (insignatus integer)auscultator_portus(a));
    CREDO_VERUM(filum_scribere_literis(_portus_via(c), plagula));
    CREDO_AEQUALIS_S32(auscultator_tenens(_portus_via(c)), ZEPHYRUM);
    sprintf(plagula, "%u\n", (insignatus integer)auscultator_portus(a));
    CREDO_VERUM(filum_scribere_literis(_portus_via(c), plagula));
    CREDO_AEQUALIS_S32(auscultator_tenens(_portus_via(c)), ZEPHYRUM);

    CREDO_GRADUS("clausus: plagula abit, nemo tenet");
    auscultator_destruere(a);
    CREDO_FALSUM(filum_existit(_portus_via(c)));
    CREDO_AEQUALIS_S32(auscultator_tenens(_portus_via(c)), ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "plagula", _sectio_plagula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rogatio", _sectio_rogatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vitiosae", _sectio_vitiosae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rogans", _sectio_rogans, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tenens", _sectio_tenens, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("auscultator", SECTIONES);
}
