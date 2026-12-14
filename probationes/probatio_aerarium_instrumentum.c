/* probatio_aerarium_instrumentum.c - instrumentum aerarii
 * (aerarium-plan T5) in pseudo-terminali
 *
 * Probatio SE IPSAM ut instrumentum currit: 'probatio -instrumentum
 * ARGUMENTA' aerarium_instrumentum_currere vocat (codex recens
 * compilatus, sine binario in bin/); '-sine-terminali' idem post
 * setsid (nullum terminale regens). Cursus in pseudo-terminali
 * phrasim et secretum per /dev/tty accipit ut a Frano.
 *
 * Aeraria probationis (praeter sectionem 'condere') parametris
 * Argon2id CELERIBUS per aerarium_claustrum_sigillare_cum fiunt.
 * Phrases et secreta hic ficta sunt, numquam vera. */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "credo.h"
#include "aerarium.h"
#include "aerarium_instrumentum.h"
#include "filum.h"
#include "iter_directoria.h"
#include "moneta.h"
#include "processus.h"
#include "pseudoterminale.h"
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define PHRASIS           "phrasis probationis"
#define PHRASIS_N         XIX
#define PHRASIS_ALTERA    "phrasis altera nova"
#define SECRETUM_PRIMUM   "secretum-probationis-0001"
#define SECRETUM_ALTERUM  "secretum-alterum-0002"
#define VIA_MAXIMA        CCLVI
#define EFFUSIO_MAXIMA    (CCLVI * MXXIV)
#define MORA_CURSUS       XXX
#define ARGUMENTA_MAXIMA  XX

/* via probationis ipsius: in principali SEMEL ponitur, ante suitam;
 * parare_suitae eam ut fixuram dat, sectiones per cx->suita legunt */
hic_manens character VIA_IPSIUS[MXXIV];

interior vacuum
_parare_suitae (
    CredoContextus* cx)
{
    cx->datum = VIA_IPSIUS;
}

nomen structura {
    constans character* exspecta;  /* in effusione post responsum
                                    * prius */
    constans character* mitte;
                   b32  crudum;    /* sine linea nova (e.g. ^C) */
} Responsum;

nomen structura {
    chorda effusio;   /* omnia quae in pseudo-terminali apparuerunt */
       i32 codex;
       i32 signum;
       b32 finitus;
       i32 responsa;  /* quot responsa missa */
} Cursus;

interior s32
_invenire (
            constans i8* fenum,
                    i32  n,
     constans character* acus)
{
    i32 m = (i32)strlen(acus);
    i32 k;

    per (k = ZEPHYRUM; k + m <= n; k++)
    {
        si (memcmp(fenum + k, acus, m) == ZEPHYRUM)
        {
            redde (s32)k;
        }
    }
    redde -I;
}

interior b32
_continet (
                 chorda  fenum,
     constans character* acus)
{
    redde _invenire(fenum.datum, fenum.mensura, acus) >= ZEPHYRUM;
}

/* argumenta nuda in pseudo-terminali currere, responsa ordine dare */
interior Cursus
_currere_nuda (
                CredoContextus* cx,
    constans character* constans* argumenta,
              constans Responsum* responsa,
                            i32  responsorum)
{
    PseudoterminaleConfiguratio  cfg;
          PseudoterminaleExitus  exitus;
                Pseudoterminale* pt;
                         Cursus  c;
                             i8* sinus = (i8*)piscina_allocare(
                                 cx->piscina, EFFUSIO_MAXIMA);
                            i32 n        = ZEPHYRUM;
                            i32 cursor   = ZEPHYRUM;
                         time_t finis    = time(NIHIL) + MORA_CURSUS;
                            b32 clausum  = FALSUM;

    memset(&c, ZEPHYRUM, magnitudo(c));
    memset(&exitus, ZEPHYRUM, magnitudo(exitus));
    pseudoterminale_configuratio_initiare(&cfg);
    cfg.argumenta = argumenta;
    pt = pseudoterminale_posix_creare(cx->piscina, &cfg, NIHIL, NIHIL);
    CREDO_NECESSE(pt != NIHIL);

    dum (time(NIHIL) < finis)
    {
        s32 lecta = ZEPHYRUM;
        s32 locus;

        si (!clausum && n < EFFUSIO_MAXIMA)
        {
            lecta = pt->legere(pt->datum, sinus + n,
                (i32)(EFFUSIO_MAXIMA - n), L);
        }
        si (lecta > ZEPHYRUM)
        {
            n += (i32)lecta;
        }
        si (lecta < ZEPHYRUM)
        {
            clausum = VERUM;
        }
        dum (c.responsa < responsorum)
        {
            constans Responsum* r = &responsa[c.responsa];

            locus = _invenire(sinus + cursor, n - cursor, r->exspecta);
            si (locus < ZEPHYRUM)
            {
                frange;
            }
            cursor += (i32)locus + (i32)strlen(r->exspecta);
            (vacuum)pt->scribere(pt->datum, (constans i8*)r->mitte,
                (i32)strlen(r->mitte));
            si (!r->crudum)
            {
                (vacuum)pt->scribere(pt->datum, (constans i8*)"\n", I);
            }
            c.responsa++;
        }
        si (pt->finitus(pt->datum, &exitus))
        {
            c.finitus = VERUM;
            si (clausum || lecta == ZEPHYRUM)
            {
                frange;
            }
        }
        alioquin si (clausum)
        {
            (vacuum)poll(NIHIL, ZEPHYRUM, X);
        }
    }
    pt->claudere(pt->datum);
    c.effusio.datum    = sinus;
    c.effusio.mensura  = n;
    c.codex            = exitus.codex;
    c.signum           = exitus.signum;
    redde c;
}

/* instrumentum (haec probatio ipsa) cum argumentis datis */
interior Cursus
_currere (
                CredoContextus* cx,
    constans character* constans* argumenta,
              constans Responsum* responsa,
                            i32  responsorum)
{
    constans character* plena[ARGUMENTA_MAXIMA + III];
                   i32  k;

    plena[ZEPHYRUM]  = (constans character*)cx->suita;
    plena[I]         = "-instrumentum";
    per (k = ZEPHYRUM; argumenta[k] && k < ARGUMENTA_MAXIMA; k++)
    {
        plena[k + II] = argumenta[k];
    }
    plena[k + II] = NIHIL;
    redde _currere_nuda(cx, plena, responsa, responsorum);
}

/* sine pseudo-terminali, per processus; modus = "-instrumentum" aut
 * "-sine-terminali" */
interior ProcessusResultus
_currere_sine (
                CredoContextus* cx,
              constans character* modus,
    constans character* constans* argumenta,
              constans character* introitus)
{
    constans character* plena[ARGUMENTA_MAXIMA + III];
     ProcessusOptiones  optiones;
                chorda  datum;
                   i32  k;

    plena[ZEPHYRUM]  = (constans character*)cx->suita;
    plena[I]         = modus;
    per (k = ZEPHYRUM; argumenta[k] && k < ARGUMENTA_MAXIMA; k++)
    {
        plena[k + II] = argumenta[k];
    }
    plena[k + II] = NIHIL;
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    si (introitus)
    {
        datum               = chorda_ex_literis(introitus, cx->piscina);
        optiones.introitus  = datum;
    }
    redde processus_exsequi_cum(plena, &optiones, XX * M, cx->piscina);
}

interior vacuum
_radix_nova (
    character* radix)
{
    character n[MONETA_NANOID_PLAGULAE_MENSURA];

    (vacuum)moneta_nanoid_plagulae(n);
    sprintf(radix, "/tmp/aerarium_instrumentum_%s", n);
}

interior vacuum
_via (
              character* via,
     constans character* radix,
     constans character* titulus)
{
    sprintf(via, "%s/%s", radix, titulus);
}

/* aerarium CELERE sub PHRASI (Argon2id 8192 KiB, transitus I):
 * directorium 0700, claustrum 0600; clavis aerarii redditur */
interior vacuum
_aerarium_celere (
    character* radix,
           i8* clavis)
{
    character via[VIA_MAXIMA];
           i8 claustrum[AERARIUM_CLAUSTRUM_MENSURA];
           i8 sal[AERARIUM_SAL];
       chorda plagula;
          i32 k;

    per (k = ZEPHYRUM; k < AERARIUM_CLAVIS; k++)
    {
        clavis[k]  = (i8)(k + I);
        sal[k]     = (i8)(0x40 + k);
    }
    _radix_nova(radix);
    CREDO_NECESSE(filum_directorium_creare_cum_modo(radix, 0700));
    CREDO_NECESSE(aerarium_claustrum_sigillare_cum(clavis,
        (constans i8*)PHRASIS, PHRASIS_N, sal,
        AERARIUM_ARGON2ID_MEMORIA_MINIMA, I, claustrum));
    _via(via, radix, "claustrum");
    plagula.datum    = claustrum;
    plagula.mensura  = AERARIUM_CLAUSTRUM_MENSURA;
    CREDO_NECESSE(filum_scribere(via, plagula));
    CREDO_NECESSE(filum_modum_ponere(via, 0600));
}

interior vacuum
_ponere (
     CredoContextus* cx,
    constans character* radix,
           constans i8* clavis,
    constans character* titulus,
    constans character* secretum)
{
    CREDO_NECESSE(aerarium_ponere(radix, clavis,
        chorda_ex_literis(titulus, cx->piscina),
        (constans i8*)secretum, (i32)strlen(secretum), FALSUM)
        == AERARIUM_BENE);
}

/* secretum sub titulo litteris datis aequale est (per bibliothecam) */
interior vacuum
_capitur (
     CredoContextus* cx,
    constans character* radix,
           constans i8* clavis,
    constans character* titulus,
    constans character* secretum)
{
     i8 capsa[CCLVI];
    i32 n = ZEPHYRUM;

    CREDO_AEQUALIS_I32((i32)aerarium_capere(radix, clavis,
        chorda_ex_literis(titulus, cx->piscina), capsa, CCLVI, &n),
        (i32)AERARIUM_BENE);
    CREDO_AEQUALIS_I32(n, (i32)strlen(secretum));
    si (n == (i32)strlen(secretum))
    {
        CREDO_OCTETI_AEQUALES(capsa, (constans i8*)secretum, n);
    }
}

interior AerariumExitus
_status_capiendi (
        CredoContextus* cx,
    constans character* radix,
           constans i8* clavis,
    constans character* titulus)
{
     i8 capsa[CCLVI];
    i32 n = ZEPHYRUM;

    redde aerarium_capere(radix, clavis,
        chorda_ex_literis(titulus, cx->piscina), capsa, CCLVI, &n);
}

/* nullum filum sub radice litteras datas continet */
interior vacuum
_nihil_in_disco (
     CredoContextus* cx,
    constans character* radix,
    constans character* acus)
{
     DirectoriumIterator* iter = directorium_iterator_aperire(radix,
                                     cx->piscina);
    DirectoriumIntroitus* introitus;
               character  via[VIA_MAXIMA];
                     i32  fila = ZEPHYRUM;

    CREDO_NECESSE(iter != NIHIL);
    dum ((introitus = directorium_iterator_proximum(iter)) != NIHIL)
    {
        sprintf(via, "%s/%.*s", radix,
            (integer)introitus->titulus.mensura,
            (constans character*)introitus->titulus.datum);
        CREDO_FALSUM(_continet(filum_legere_totum(via, cx->piscina),
            acus));
        fila++;
    }
    directorium_iterator_claudere(iter);
    CREDO_VERUM(fila > ZEPHYRUM);
}

/* ===== sectiones ===== */

interior vacuum
_sectio_condere (
    CredoContextus* cx)
{
              character  radix[VIA_MAXIMA];
              character  via[VIA_MAXIMA];
     constans character* argumenta[IV];
              Responsum  responsa[II];
                 Cursus  c;
                     i8  clavis[AERARIUM_CLAVIS];
            FilumStatus  st;

    _radix_nova(radix);
    _via(via, radix, "claustrum");
    argumenta[ZEPHYRUM]  = "-radix";
    argumenta[I]         = radix;
    argumenta[II]        = "condere";
    argumenta[III]       = NIHIL;
    memset(responsa, ZEPHYRUM, magnitudo(responsa));
    responsa[ZEPHYRUM].exspecta  = "phrasis nova: ";
    responsa[I].exspecta         = "iterum: ";

    CREDO_GRADUS("phrases non congruunt");
    responsa[ZEPHYRUM].mitte  = PHRASIS;
    responsa[I].mitte         = "phrasis probationiz";
    c                         = _currere(cx, argumenta, responsa, II);
    CREDO_VERUM(c.finitus);
    CREDO_AEQUALIS_I32(c.responsa, II);
    CREDO_AEQUALIS_I32(c.codex, I);
    CREDO_FALSUM(filum_existit(via));

    CREDO_GRADUS("undecim characteres: iterum non rogatur");
    responsa[ZEPHYRUM].mitte  = "undecim sig";
    responsa[I].mitte         = "undecim sig";
    c                         = _currere(cx, argumenta, responsa, II);
    CREDO_VERUM(c.finitus);
    CREDO_AEQUALIS_I32(c.codex, I);
    CREDO_AEQUALIS_I32(c.responsa, I);
    CREDO_FALSUM(_continet(c.effusio, "iterum"));
    CREDO_FALSUM(filum_existit(via));

    CREDO_GRADUS("condere");
    responsa[ZEPHYRUM].mitte  = PHRASIS;
    responsa[I].mitte         = PHRASIS;
    c                         = _currere(cx, argumenta, responsa, II);
    CREDO_VERUM(c.finitus);
    CREDO_AEQUALIS_I32(c.codex, ZEPHYRUM);
    CREDO_AEQUALIS_I32(c.signum, ZEPHYRUM);
    CREDO_FALSUM(_continet(c.effusio, PHRASIS));
    CREDO_NECESSE(filum_status(via, &st));
    CREDO_AEQUALIS_I32((i32)(st.modus & 0777), (i32)0600);
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)PHRASIS, PHRASIS_N, clavis), (i32)AERARIUM_BENE);

    CREDO_GRADUS("iterum: iam adest");
    c = _currere(cx, argumenta, responsa, II);
    CREDO_VERUM(c.finitus);
    CREDO_AEQUALIS_I32(c.codex, I);
    CREDO_VERUM(_continet(c.effusio, "iam adest"));
    (vacuum)filum_arborem_delere(radix);
}

/* phrasis typata numquam in terminali resonat; signum (^C) inter
 * rogationem terminale restituit */
interior vacuum
_sectio_phrasis_non_resonat (
    CredoContextus* cx)
{
              character  radix[VIA_MAXIMA];
     constans character* argumenta[VII];
              Responsum  responsa[II];
                 Cursus  c;
                     i8  clavis[AERARIUM_CLAVIS];

    _aerarium_celere(radix, clavis);
    _ponere(cx, radix, clavis, "alpha", SECRETUM_PRIMUM);

    CREDO_GRADUS("phrasis vera et falsa non resonant");
    argumenta[ZEPHYRUM]  = "-radix";
    argumenta[I]         = radix;
    argumenta[II]        = "aperire";
    argumenta[III]       = "alpha";
    argumenta[IV]        = "--";
    argumenta[V]         = "/usr/bin/true";
    argumenta[VI]        = NIHIL;
    memset(responsa, ZEPHYRUM, magnitudo(responsa));
    responsa[ZEPHYRUM].exspecta  = "phrasis: ";
    responsa[ZEPHYRUM].mitte     = PHRASIS;
    c                            = _currere(cx, argumenta, responsa, I);
    CREDO_VERUM(c.finitus);
    CREDO_AEQUALIS_I32(c.codex, ZEPHYRUM);
    CREDO_VERUM(_continet(c.effusio, "phrasis: "));
    CREDO_FALSUM(_continet(c.effusio, PHRASIS));
    responsa[ZEPHYRUM].mitte  = "phrasis falsissima";
    c                         = _currere(cx, argumenta, responsa, I);
    CREDO_AEQUALIS_I32(c.codex, CXXV);
    CREDO_FALSUM(_continet(c.effusio, "phrasis falsissima"));

    CREDO_GRADUS("^C inter rogationem: resonantia restituta");
    {
        constans character* concha[VI];

        concha[ZEPHYRUM]  = "/bin/sh";
        concha[I]         = "-c";
        concha[II]        = "trap : INT; \"$0\" -instrumentum -radix"
            " \"$1\" aperire alpha -- /usr/bin/true;"
            " echo \"codex=$?\"; stty -a";
        concha[III] = (constans character*)cx->suita;
        concha[IV] = radix;
        concha[V] = NIHIL;
        responsa[ZEPHYRUM].mitte = "\003";
        responsa[ZEPHYRUM].crudum = VERUM;
        c = _currere_nuda(cx, concha, responsa, I);
    }
    CREDO_VERUM(c.finitus);
    CREDO_AEQUALIS_I32(c.responsa, I);
    CREDO_VERUM(_continet(c.effusio, "codex=130"));
    CREDO_VERUM(_continet(c.effusio, " echo "));
    CREDO_FALSUM(_continet(c.effusio, "-echo "));
    (vacuum)filum_arborem_delere(radix);
}

interior vacuum
_sectio_ponere_et_aperire (
    CredoContextus* cx)
{
              character  radix[VIA_MAXIMA];
     constans character* argumenta[VIII];
              Responsum  responsa[II];
                 Cursus  c;
                     i8  clavis[AERARIUM_CLAVIS];

    _aerarium_celere(radix, clavis);
    memset(responsa, ZEPHYRUM, magnitudo(responsa));
    responsa[ZEPHYRUM].exspecta  = "phrasis: ";
    responsa[ZEPHYRUM].mitte     = PHRASIS;
    responsa[I].exspecta         = "secretum: ";
    responsa[I].mitte            = SECRETUM_PRIMUM;
    argumenta[ZEPHYRUM]          = "-radix";
    argumenta[I]                 = radix;
    argumenta[II]                = "ponere";
    argumenta[III]               = "alpha";
    argumenta[IV]                = NIHIL;

    CREDO_GRADUS("ponere");
    c = _currere(cx, argumenta, responsa, II);
    CREDO_VERUM(c.finitus);
    CREDO_AEQUALIS_I32(c.responsa, II);
    CREDO_AEQUALIS_I32(c.codex, ZEPHYRUM);
    CREDO_FALSUM(_continet(c.effusio, SECRETUM_PRIMUM));
    CREDO_FALSUM(_continet(c.effusio, PHRASIS));
    _capitur(cx, radix, clavis, "alpha", SECRETUM_PRIMUM);

    CREDO_GRADUS("iterum sine -renovare: secretum non rogatur");
    responsa[I].mitte  = SECRETUM_ALTERUM;
    c                  = _currere(cx, argumenta, responsa, II);
    CREDO_AEQUALIS_I32(c.codex, I);
    CREDO_AEQUALIS_I32(c.responsa, I);
    CREDO_FALSUM(_continet(c.effusio, "secretum: "));
    CREDO_VERUM(_continet(c.effusio, "iam adest"));
    _capitur(cx, radix, clavis, "alpha", SECRETUM_PRIMUM);

    CREDO_GRADUS("cum -renovare");
    argumenta[IV]  = "-renovare";
    argumenta[V]   = NIHIL;
    c              = _currere(cx, argumenta, responsa, II);
    CREDO_AEQUALIS_I32(c.codex, ZEPHYRUM);
    _capitur(cx, radix, clavis, "alpha", SECRETUM_ALTERUM);

    CREDO_GRADUS("phrasis falsa: secretum non rogatur");
    responsa[ZEPHYRUM].mitte  = "phrasis falsissima";
    c                         = _currere(cx, argumenta, responsa, II);
    CREDO_AEQUALIS_I32(c.codex, I);
    CREDO_AEQUALIS_I32(c.responsa, I);
    _capitur(cx, radix, clavis, "alpha", SECRETUM_ALTERUM);
    responsa[ZEPHYRUM].mitte = PHRASIS;

    CREDO_GRADUS("titulus invalidus: nihil rogatur");
    argumenta[III]  = "Malus";
    argumenta[IV]   = NIHIL;
    c               = _currere(cx, argumenta, responsa, II);
    CREDO_AEQUALIS_I32(c.codex, I);
    CREDO_AEQUALIS_I32(c.responsa, ZEPHYRUM);

    CREDO_GRADUS("aperire -- cat: effusio est secretum");
    argumenta[II]   = "aperire";
    argumenta[III]  = "alpha";
    argumenta[IV]   = "--";
    argumenta[V]    = "/bin/cat";
    argumenta[VI]   = NIHIL;
    c               = _currere(cx, argumenta, responsa, I);
    CREDO_VERUM(c.finitus);
    CREDO_AEQUALIS_I32(c.codex, ZEPHYRUM);
    CREDO_VERUM(_continet(c.effusio, SECRETUM_ALTERUM));
    CREDO_FALSUM(_continet(c.effusio, PHRASIS));
    (vacuum)filum_arborem_delere(radix);
}

interior vacuum
_sectio_ex_filo (
    CredoContextus* cx)
{
              character  radix[VIA_MAXIMA];
              character  filum[VIA_MAXIMA];
              character  nexus[VIA_MAXIMA];
     constans character* argumenta[VII];
              Responsum  responsa[I];
                 Cursus  c;
                     i8  clavis[AERARIUM_CLAVIS];

    _aerarium_celere(radix, clavis);
    _radix_nova(filum);
    _radix_nova(nexus);
    memset(responsa, ZEPHYRUM, magnitudo(responsa));
    responsa[ZEPHYRUM].exspecta  = "phrasis: ";
    responsa[ZEPHYRUM].mitte     = PHRASIS;
    argumenta[ZEPHYRUM]          = "-radix";
    argumenta[I]                 = radix;
    argumenta[II]                = "ponere";
    argumenta[III]               = "beta";
    argumenta[IV]                = "-ex-filo";
    argumenta[V]                 = filum;
    argumenta[VI]                = NIHIL;

    CREDO_GRADUS("filum 0600: octetim, cum linea nova");
    CREDO_NECESSE(filum_scribere_literis(filum, "ex-filo-secretum\n"));
    CREDO_NECESSE(filum_modum_ponere(filum, 0600));
    c = _currere(cx, argumenta, responsa, I);
    CREDO_VERUM(c.finitus);
    CREDO_AEQUALIS_I32(c.codex, ZEPHYRUM);
    CREDO_FALSUM(_continet(c.effusio, "ex-filo-secretum"));
    CREDO_FALSUM(_continet(c.effusio, "secretum: "));
    _capitur(cx, radix, clavis, "beta", "ex-filo-secretum\n");

    CREDO_GRADUS("filum 0644 recusatur");
    argumenta[III] = "gamma";
    CREDO_NECESSE(filum_modum_ponere(filum, 0644));
    c = _currere(cx, argumenta, responsa, I);
    CREDO_AEQUALIS_I32(c.codex, I);
    CREDO_AEQUALIS_I32((i32)_status_capiendi(cx, radix, clavis,
        "gamma"), (i32)AERARIUM_ABEST);
    CREDO_NECESSE(filum_modum_ponere(filum, 0600));

    CREDO_GRADUS("nexus recusatur");
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>nexus symbolicus ut
     * fixura probationis (filum nexum non creat) */
    CREDO_NECESSE(symlink(filum, nexus) == ZEPHYRUM);
    argumenta[V]  = nexus;
    c             = _currere(cx, argumenta, responsa, I);
    CREDO_AEQUALIS_I32(c.codex, I);
    CREDO_AEQUALIS_I32((i32)_status_capiendi(cx, radix, clavis,
        "gamma"), (i32)AERARIUM_ABEST);
    (vacuum)filum_delere(nexus);

    CREDO_GRADUS("filum absens, filum vacuum");
    c = _currere(cx, argumenta, responsa, I);
    CREDO_AEQUALIS_I32(c.codex, I);
    argumenta[V] = filum;
    CREDO_NECESSE(filum_scribere_literis(filum, ""));
    CREDO_NECESSE(filum_modum_ponere(filum, 0600));
    c = _currere(cx, argumenta, responsa, I);
    CREDO_AEQUALIS_I32(c.codex, I);
    CREDO_AEQUALIS_I32((i32)_status_capiendi(cx, radix, clavis,
        "gamma"), (i32)AERARIUM_ABEST);

    (vacuum)filum_delere(filum);
    (vacuum)filum_arborem_delere(radix);
}

interior vacuum
_sectio_codex_infantis (
    CredoContextus* cx)
{
              character  radix[VIA_MAXIMA];
     constans character* argumenta[IX];
              Responsum  responsa[I];
                 Cursus  c;
                     i8  clavis[AERARIUM_CLAVIS];

    _aerarium_celere(radix, clavis);
    _ponere(cx, radix, clavis, "alpha", SECRETUM_PRIMUM);
    memset(responsa, ZEPHYRUM, magnitudo(responsa));
    responsa[ZEPHYRUM].exspecta  = "phrasis: ";
    responsa[ZEPHYRUM].mitte     = PHRASIS;
    argumenta[ZEPHYRUM]          = "-radix";
    argumenta[I]                 = radix;
    argumenta[II]                = "aperire";
    argumenta[III]               = "alpha";
    argumenta[IV]                = "--";
    argumenta[V]                 = "/bin/sh";
    argumenta[VI]                = "-c";
    argumenta[VII]               = "exit 7";
    argumenta[VIII]              = NIHIL;

    c = _currere(cx, argumenta, responsa, I);
    CREDO_VERUM(c.finitus);
    CREDO_AEQUALIS_I32(c.codex, VII);

    /* codex II mandati (= AERARIUM_EXITUS_USUS) usus aerarii non est:
     * auxilium non imprimitur (inventum in cursu vivo 2026-12-12) */
    argumenta[VII]  = "exit 2";
    c               = _currere(cx, argumenta, responsa, I);
    CREDO_VERUM(c.finitus);
    CREDO_AEQUALIS_I32(c.codex, II);
    CREDO_FALSUM(_continet(c.effusio, "usus: aerarium"));

    /* infans introitum non legit et signo perit: CXXVIII + XV */
    argumenta[VII]  = "kill -TERM $$";
    c               = _currere(cx, argumenta, responsa, I);
    CREDO_VERUM(c.finitus);
    CREDO_AEQUALIS_I32(c.codex, CXLIII);

    /* argumenta post -- integra transeunt (hyphenes, spatia) */
    argumenta[VII] = "test \"$0\" = '-x y' && exit 9";
    {
        constans character* plura[X];
                       i32  k;

        per (k = ZEPHYRUM; k < VIII; k++)
        {
            plura[k] = argumenta[k];
        }
        plura[VIII]  = "-x y";
        plura[IX]    = NIHIL;
        c            = _currere(cx, plura, responsa, I);
    }
    CREDO_AEQUALIS_I32(c.codex, IX);

    /* imago memoriae vetita: mandatum finem RLIMIT_CORE nullum
     * hereditat, etiam si probatio ipsa finem maiorem habet */
    {
        structura rlimit finis;

        finis.rlim_cur = MXXIV * MXXIV;
        finis.rlim_max = MXXIV * MXXIV;
        (vacuum)setrlimit(RLIMIT_CORE, &finis);
    }
    argumenta[VII]  = "echo \"nucleus=$(ulimit -c)\"";
    c               = _currere(cx, argumenta, responsa, I);
    CREDO_AEQUALIS_I32(c.codex, ZEPHYRUM);
    CREDO_VERUM(_continet(c.effusio, "nucleus=0\r\n"));
    (vacuum)filum_arborem_delere(radix);
}

/* defectus ante initium: codex CXXV et mandatum NUMQUAM incipit */
interior vacuum
_sectio_mandatum_non_incipit (
    CredoContextus* cx)
{
              character  radix[VIA_MAXIMA];
              character  absens[VIA_MAXIMA];
              character  signaculum[VIA_MAXIMA];
              character  mandatum[VIA_MAXIMA + XXXII];
              character  via[VIA_MAXIMA];
     constans character* argumenta[IX];
              Responsum  responsa[I];
                 Cursus  c;
                 chorda  plagula;
                     i8  clavis[AERARIUM_CLAVIS];

    _aerarium_celere(radix, clavis);
    _ponere(cx, radix, clavis, "alpha", SECRETUM_PRIMUM);
    _ponere(cx, radix, clavis, "laesa", SECRETUM_PRIMUM);
    _radix_nova(signaculum);
    _radix_nova(absens);
    sprintf(mandatum, "echo coepi > %s", signaculum);
    memset(responsa, ZEPHYRUM, magnitudo(responsa));
    responsa[ZEPHYRUM].exspecta  = "phrasis: ";
    responsa[ZEPHYRUM].mitte     = PHRASIS;
    argumenta[ZEPHYRUM]          = "-radix";
    argumenta[I]                 = radix;
    argumenta[II]                = "aperire";
    argumenta[III]               = "alpha";
    argumenta[IV]                = "--";
    argumenta[V]                 = "/bin/sh";
    argumenta[VI]                = "-c";
    argumenta[VII]               = mandatum;
    argumenta[VIII]              = NIHIL;

    CREDO_GRADUS("instrumentum valet: mandatum signaculum creat");
    c = _currere(cx, argumenta, responsa, I);
    CREDO_AEQUALIS_I32(c.codex, ZEPHYRUM);
    CREDO_VERUM(filum_existit(signaculum));
    (vacuum)filum_delere(signaculum);

    CREDO_GRADUS("phrasis falsa");
    responsa[ZEPHYRUM].mitte  = "phrasis falsissima";
    c                         = _currere(cx, argumenta, responsa, I);
    CREDO_VERUM(c.finitus);
    CREDO_AEQUALIS_I32(c.codex, CXXV);
    CREDO_FALSUM(filum_existit(signaculum));
    responsa[ZEPHYRUM].mitte = PHRASIS;

    CREDO_GRADUS("titulus ignotus");
    argumenta[III]  = "ignotus";
    c               = _currere(cx, argumenta, responsa, I);
    CREDO_AEQUALIS_I32(c.codex, CXXV);
    CREDO_FALSUM(filum_existit(signaculum));

    CREDO_GRADUS("titulus invalidus");
    argumenta[III]  = "Malus";
    c               = _currere(cx, argumenta, responsa, I);
    CREDO_AEQUALIS_I32(c.codex, CXXV);
    CREDO_FALSUM(filum_existit(signaculum));
    /* phrasis ne rogatur quidem */
    CREDO_AEQUALIS_I32(c.responsa, ZEPHYRUM);

    CREDO_GRADUS("plagula laesa");
    _via(via, radix, "laesa.secretum");
    plagula = filum_legere_totum(via, cx->piscina);
    CREDO_NECESSE(plagula.mensura > AERARIUM_SECRETI_CAPUT);
    plagula.datum[AERARIUM_SECRETI_CAPUT] =
        (i8)(plagula.datum[AERARIUM_SECRETI_CAPUT] ^ I);
    CREDO_NECESSE(filum_scribere(via, plagula));
    argumenta[III]  = "laesa";
    c               = _currere(cx, argumenta, responsa, I);
    CREDO_AEQUALIS_I32(c.codex, CXXV);
    CREDO_FALSUM(filum_existit(signaculum));
    CREDO_FALSUM(_continet(c.effusio, SECRETUM_PRIMUM));

    CREDO_GRADUS("mandatum non inventum");
    argumenta[III]  = "alpha";
    argumenta[V]    = "/nullum/mandatum/aerarii";
    argumenta[VI]   = NIHIL;
    c               = _currere(cx, argumenta, responsa, I);
    CREDO_AEQUALIS_I32(c.codex, CXXV);
    CREDO_FALSUM(_continet(c.effusio, SECRETUM_PRIMUM));

    CREDO_GRADUS("aerarium absens");
    argumenta[I]   = absens;
    argumenta[V]   = "/bin/sh";
    argumenta[VI]  = "-c";
    c              = _currere(cx, argumenta, responsa, I);
    CREDO_AEQUALIS_I32(c.codex, CXXV);
    CREDO_FALSUM(filum_existit(signaculum));
    (vacuum)filum_arborem_delere(radix);
}

/* secretum nusquam effluit praeter stdin mandati */
interior vacuum
_sectio_nihil_effluit (
    CredoContextus* cx)
{
     constans character* secretum = "SECRETUM-EFFLUENS-7731";
              character  radix[VIA_MAXIMA];
     constans character* argumenta[X];
              Responsum  responsa[II];
                 Cursus  c;
                     i8  clavis[AERARIUM_CLAVIS];

    _aerarium_celere(radix, clavis);
    memset(responsa, ZEPHYRUM, magnitudo(responsa));
    responsa[ZEPHYRUM].exspecta  = "phrasis: ";
    responsa[ZEPHYRUM].mitte     = PHRASIS;
    responsa[I].exspecta         = "secretum: ";
    responsa[I].mitte            = secretum;

    /* per instrumentum positum (terminale) */
    argumenta[ZEPHYRUM]  = "-radix";
    argumenta[I]         = radix;
    argumenta[II]        = "ponere";
    argumenta[III]       = "alpha";
    argumenta[IV]        = NIHIL;
    c                    = _currere(cx, argumenta, responsa, II);
    CREDO_AEQUALIS_I32(c.codex, ZEPHYRUM);
    CREDO_FALSUM(_continet(c.effusio, secretum));

    /* mandatum argumenta sua et ambitum monstrat, introitum abicit */
    argumenta[II]  = "aperire";
    argumenta[IV]  = "--";
    argumenta[V]   = "/bin/sh";
    argumenta[VI]  = "-c";
    argumenta[VII]   = "echo \"argumenta: $0 $@\"; env;"
        " cat > /dev/null; echo finis-mandati";
    argumenta[VIII]  = "x";
    argumenta[IX]    = NIHIL;
    c                = _currere(cx, argumenta, responsa, I);
    CREDO_VERUM(c.finitus);
    CREDO_AEQUALIS_I32(c.codex, ZEPHYRUM);
    CREDO_VERUM(_continet(c.effusio, "argumenta: x"));
    CREDO_VERUM(_continet(c.effusio, "finis-mandati"));
    CREDO_FALSUM(_continet(c.effusio, secretum));
    CREDO_FALSUM(_continet(c.effusio, PHRASIS));

    /* instrumentum valet: mandatum quod introitum monstrat eum habet */
    argumenta[VII]  = "cat";
    c               = _currere(cx, argumenta, responsa, I);
    CREDO_VERUM(_continet(c.effusio, secretum));

    _nihil_in_disco(cx, radix, secretum);
    _nihil_in_disco(cx, radix, PHRASIS);
    (vacuum)filum_arborem_delere(radix);
}

/* sine terminali regente: recusatur, etiam phrasi in stdin oblata */
interior vacuum
_sectio_sine_terminali (
    CredoContextus* cx)
{
              character  radix[VIA_MAXIMA];
              character  nova[VIA_MAXIMA];
              character  via[VIA_MAXIMA];
     constans character* argumenta[VII];
      ProcessusResultus  r;
                     i8  clavis[AERARIUM_CLAVIS];

    _aerarium_celere(radix, clavis);
    _ponere(cx, radix, clavis, "alpha", SECRETUM_PRIMUM);
    argumenta[ZEPHYRUM]  = "-radix";
    argumenta[I]         = radix;
    argumenta[II]        = "aperire";
    argumenta[III]       = "alpha";
    argumenta[IV]        = "--";
    argumenta[V]         = "/bin/cat";
    argumenta[VI]        = NIHIL;

    CREDO_GRADUS("aperire: CXXV, causa nominata");
    r = _currere_sine(cx, "-sine-terminali", argumenta, PHRASIS "\n");
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, CXXV);
    CREDO_VERUM(_continet(r.erratum, "terminale"));
    CREDO_FALSUM(_continet(r.effusio, SECRETUM_PRIMUM));
    CREDO_FALSUM(_continet(r.erratum, PHRASIS));

    CREDO_GRADUS("condere: I, nihil conditum");
    _radix_nova(nova);
    _via(via, nova, "claustrum");
    argumenta[I]    = nova;
    argumenta[II]   = "condere";
    argumenta[III]  = NIHIL;
    r = _currere_sine(cx, "-sine-terminali", argumenta,
        PHRASIS "\n" PHRASIS "\n");
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, I);
    CREDO_VERUM(_continet(r.erratum, "terminale"));
    CREDO_FALSUM(filum_existit(via));

    CREDO_GRADUS("lector: via quae terminale non est");
    {
         i8 capsa[LXIV];
        i32 n = 0x5a5a;
        i32 k;

        memset(capsa, 0x5a, magnitudo(capsa));
        CREDO_FALSUM(aerarium_ex_terminali_legere("/dev/null",
            "monitum: ", capsa, LXIV, &n));
        CREDO_AEQUALIS_I32(n, ZEPHYRUM);
        per (k = ZEPHYRUM; k < LXIV; k++)
        {
            CREDO_AEQUALIS_I32(capsa[k], ZEPHYRUM);
        }
        CREDO_FALSUM(aerarium_ex_terminali_legere(
            "/tmp/aerarium_instrumentum_terminale_nullum", "monitum: ",
            capsa, LXIV, &n));
    }

    CREDO_GRADUS("enumerare et delere terminali non egent");
    argumenta[I] = radix;
    argumenta[II] = "enumerare";
    r = _currere_sine(cx, "-sine-terminali", argumenta, NIHIL);
    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, ZEPHYRUM);
    CREDO_VERUM(_continet(r.effusio, "alpha\n"));
    (vacuum)filum_arborem_delere(radix);
}

interior vacuum
_sectio_enumerare (
    CredoContextus* cx)
{
              character  radix[VIA_MAXIMA];
     constans character* argumenta[IV];
                 Cursus  c;
                     i8  clavis[AERARIUM_CLAVIS];

    _aerarium_celere(radix, clavis);
    _ponere(cx, radix, clavis, "gamma", SECRETUM_PRIMUM);
    _ponere(cx, radix, clavis, "alpha", SECRETUM_PRIMUM);
    _ponere(cx, radix, clavis, "beta", SECRETUM_ALTERUM);
    argumenta[ZEPHYRUM]  = "-radix";
    argumenta[I]         = radix;
    argumenta[II]        = "enumerare";
    argumenta[III]       = NIHIL;
    c                    = _currere(cx, argumenta, NIHIL, ZEPHYRUM);
    CREDO_VERUM(c.finitus);
    CREDO_AEQUALIS_I32(c.codex, ZEPHYRUM);
    CREDO_VERUM(_continet(c.effusio, "alpha\r\nbeta\r\ngamma\r\n"));
    CREDO_FALSUM(_continet(c.effusio, "phrasis"));
    CREDO_FALSUM(_continet(c.effusio, "claustrum"));
    CREDO_FALSUM(_continet(c.effusio, SECRETUM_PRIMUM));

    /* aerarium absens: I */
    (vacuum)filum_arborem_delere(radix);
    c = _currere(cx, argumenta, NIHIL, ZEPHYRUM);
    CREDO_AEQUALIS_I32(c.codex, I);
}

interior vacuum
_sectio_phrasim (
    CredoContextus* cx)
{
              character  radix[VIA_MAXIMA];
     constans character* argumenta[IV];
              Responsum  responsa[III];
                 Cursus  c;
                     i8  clavis[AERARIUM_CLAVIS];
                     i8  altera[AERARIUM_CLAVIS];

    _aerarium_celere(radix, clavis);
    _ponere(cx, radix, clavis, "alpha", SECRETUM_PRIMUM);
    argumenta[ZEPHYRUM]  = "-radix";
    argumenta[I]         = radix;
    argumenta[II]        = "phrasim";
    argumenta[III]       = NIHIL;
    memset(responsa, ZEPHYRUM, magnitudo(responsa));
    responsa[ZEPHYRUM].exspecta  = "phrasis: ";
    responsa[I].exspecta         = "phrasis nova: ";
    responsa[II].exspecta        = "iterum: ";

    CREDO_GRADUS("phrasis vetus falsa: nova non rogatur");
    responsa[ZEPHYRUM].mitte  = "phrasis falsissima";
    responsa[I].mitte         = PHRASIS_ALTERA;
    responsa[II].mitte        = PHRASIS_ALTERA;
    c                         = _currere(cx, argumenta, responsa, III);
    CREDO_AEQUALIS_I32(c.codex, I);
    CREDO_AEQUALIS_I32(c.responsa, I);

    CREDO_GRADUS("novae non congruunt: nihil mutatur");
    responsa[ZEPHYRUM].mitte  = PHRASIS;
    responsa[II].mitte        = "phrasis altera novz";
    c                         = _currere(cx, argumenta, responsa, III);
    CREDO_AEQUALIS_I32(c.codex, I);
    CREDO_AEQUALIS_I32(c.responsa, III);
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)PHRASIS, PHRASIS_N, altera), (i32)AERARIUM_BENE);

    CREDO_GRADUS("mutare");
    responsa[II].mitte  = PHRASIS_ALTERA;
    c                   = _currere(cx, argumenta, responsa, III);
    CREDO_VERUM(c.finitus);
    CREDO_AEQUALIS_I32(c.codex, ZEPHYRUM);
    CREDO_FALSUM(_continet(c.effusio, PHRASIS));
    CREDO_FALSUM(_continet(c.effusio, PHRASIS_ALTERA));
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)PHRASIS, PHRASIS_N, altera),
        (i32)AERARIUM_PHRASIS);
    CREDO_AEQUALIS_I32((i32)aerarium_reserare(radix,
        (constans i8*)PHRASIS_ALTERA, (i32)strlen(PHRASIS_ALTERA),
        altera), (i32)AERARIUM_BENE);
    CREDO_OCTETI_AEQUALES(altera, clavis, AERARIUM_CLAVIS);
    _capitur(cx, radix, altera, "alpha", SECRETUM_PRIMUM);
    (vacuum)filum_arborem_delere(radix);
}

interior vacuum
_sectio_delere (
    CredoContextus* cx)
{
              character  radix[VIA_MAXIMA];
     constans character* argumenta[V];
                 Cursus  c;
                     i8  clavis[AERARIUM_CLAVIS];

    _aerarium_celere(radix, clavis);
    _ponere(cx, radix, clavis, "alpha", SECRETUM_PRIMUM);
    _ponere(cx, radix, clavis, "beta", SECRETUM_ALTERUM);
    argumenta[ZEPHYRUM]  = "-radix";
    argumenta[I]         = radix;
    argumenta[II]        = "delere";
    argumenta[III]       = "alpha";
    argumenta[IV]        = NIHIL;
    c                    = _currere(cx, argumenta, NIHIL, ZEPHYRUM);
    CREDO_VERUM(c.finitus);
    CREDO_AEQUALIS_I32(c.codex, ZEPHYRUM);
    CREDO_FALSUM(_continet(c.effusio, "phrasis"));
    CREDO_AEQUALIS_I32((i32)_status_capiendi(cx, radix, clavis,
        "alpha"), (i32)AERARIUM_ABEST);
    _capitur(cx, radix, clavis, "beta", SECRETUM_ALTERUM);

    c = _currere(cx, argumenta, NIHIL, ZEPHYRUM);
    CREDO_AEQUALIS_I32(c.codex, I);
    CREDO_VERUM(_continet(c.effusio, "abest"));
    (vacuum)filum_arborem_delere(radix);
}

/* usus malus: codex II et linea 'usus:' */
interior vacuum
_usus_malus (
                CredoContextus* cx,
    constans character* constans* argumenta)
{
    ProcessusResultus r = _currere_sine(cx, "-instrumentum", argumenta,
        NIHIL);

    CREDO_VERUM(r.successus);
    CREDO_AEQUALIS_I32(r.codex_exitus, II);
    CREDO_VERUM(_continet(r.erratum, "usus:"));
}

interior vacuum
_sectio_usus (
    CredoContextus* cx)
{
    constans character* a[VIII];

    a[ZEPHYRUM] = NIHIL;
    _usus_malus(cx, a);
    a[ZEPHYRUM]  = "ignotum";
    a[I]         = NIHIL;
    _usus_malus(cx, a);
    a[ZEPHYRUM]  = "-radix";
    a[I]         = NIHIL;
    _usus_malus(cx, a);
    a[I]   = "/tmp/aerarium_instrumentum_nullum";
    a[II]  = NIHIL;
    _usus_malus(cx, a);
    a[II]   = "ponere";
    a[III]  = NIHIL;
    _usus_malus(cx, a);
    a[III]  = "alpha";
    a[IV]   = "-ignotum";
    a[V]    = NIHIL;
    _usus_malus(cx, a);
    a[IV]        = "-ex-filo";
    _usus_malus(cx, a);
    a[II] = "aperire";
    a[IV] = NIHIL;
    _usus_malus(cx, a);
    a[IV]  = "/bin/cat";
    a[V]   = NIHIL;
    _usus_malus(cx, a);
    a[V]   = "x";
    a[VI]  = NIHIL;
    _usus_malus(cx, a);
    a[IV]  = "--";
    a[V]   = NIHIL;
    _usus_malus(cx, a);
    a[II]   = "delere";
    a[III]  = NIHIL;
    _usus_malus(cx, a);
    a[II]   = "enumerare";
    a[III]  = "superfluum";
    a[IV]   = NIHIL;
    _usus_malus(cx, a);
    a[II]        = "condere";
    _usus_malus(cx, a);
    a[II]        = "phrasim";
    _usus_malus(cx, a);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "condere", _sectio_condere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "phrasis non resonat", _sectio_phrasis_non_resonat, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "ponere et aperire", _sectio_ponere_et_aperire, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "ex filo", _sectio_ex_filo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "codex infantis", _sectio_codex_infantis, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "mandatum non incipit", _sectio_mandatum_non_incipit, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "nihil effluit", _sectio_nihil_effluit, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "sine terminali", _sectio_sine_terminali, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "enumerare", _sectio_enumerare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "phrasim", _sectio_phrasim, NIHIL, NIHIL, NIHIL, NIHIL },
    { "delere", _sectio_delere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "usus", _sectio_usus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (
      integer   argc,
    character** argv)
{
    si (argc > I && strcmp(argv[I], "-instrumentum") == ZEPHYRUM)
    {
        redde (s32)aerarium_instrumentum_currere(argc - I, argv + I);
    }
    si (argc > I && strcmp(argv[I], "-sine-terminali") == ZEPHYRUM)
    {
        (vacuum)setsid();
        redde (s32)aerarium_instrumentum_currere(argc - I, argv + I);
    }
    si (!realpath(argv[ZEPHYRUM], VIA_IPSIUS))
    {
        strncpy(VIA_IPSIUS, argv[ZEPHYRUM], magnitudo(VIA_IPSIUS) - I);
    }
    redde credo_suitam_currere_cum("aerarium_instrumentum", SECTIONES,
        _parare_suitae, NIHIL);
}
