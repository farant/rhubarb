/* nundinae_apple.c - instrumentum: cliens App Store Connect ex linea
 * mandatorum (testa-ios C2, plan R5). Verba: -status, -applicationes
 * (T1); -parare <app> [-tester <email>] (T2: signum, applicatio,
 * identitas distributionis in claviario, diploma App Store, grex
 * 'Familia', tester); -proxima <app>, -mittere <app> <ipa> <versio>
 * <aedificatio>, -cryptographia (T4: numerus aedificationis proximus,
 * missio Build Uploads usque ad VALID, iudicium cryptographiae ex
 * 'aedilis --partes' in stdin - sine clave); -ultimum <app>,
 * -distribuere <app> <aedificatio> -notae <plagula>, -testatores <app>,
 * -invitare <app> <email> (T5: commissum ultimum ex notis Apple, notae
 * "What to Test" + grex Familia + invitationes); -capacitas <app>
 * <CAP> (http2 C9); -evolutio <app> (pulsus T11: diploma evolutionis
 * proprium, push in telephono); -inscribere <udid> <nomen> (telephonum
 * novum rationi additur, ANTE -evolutio); -renovare (certificatum
 * evolutionis novum in claviarium; deinde -evolutio); -revocare <id>
 * <numerus serialis> (certificatum cuius clavis hic DEEST; aliter
 * recusatur; restitui non potest). Configuratio:
 * -configuratio <via>, aliter
 * $HOME/.rhubarb/ios/nundinae_apple.stml. Clavis secreta numquam
 * imprimitur. Exitus: 0 | 1 fractum (Apple aut rete) | 2 recusatio
 * (configuratio, clavis, usus) | 3 pactum Apple non acceptum (omnis
 * petitio refutatur donec accipitur). */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "nundinae_apple.h"
#include "base64.h"
#include "filum.h"
#include "processus.h"
#include "json.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

interior s32
_usus (
    vacuum);

/* " AAAA-MM-DD" (UTC) - nomina diplomatum novorum distinguit (vetus,
 * capacitate mutata INVALID, nomen suum servat) */
interior chorda
_dies (
    Piscina* p)
{
       time_t t;
    structura tm* tm;
    character b[XVI];

    t   = time(NIHIL);
    tm  = gmtime(&t);
    si (!tm || strftime(b, magnitudo(b), " %Y-%m-%d", tm) == ZEPHYRUM)
    {
        redde chorda_ex_literis("", p);
    }
    redde chorda_ex_literis(b, p);
}

interior s32
_usus (
    vacuum)
{
    fprintf(stderr, "usus: nundinae_apple [-configuratio <via>] "
        "-status | -applicationes | -parare <app> [-tester <email>] | "
        "-quaerere </v1/...> | -proxima <app> | "
        "-mittere <app> <ipa> <versio> <aedificatio> | "
        "-cryptographia < partes.tsv | -ultimum <app> | "
        "-distribuere <app> <aedificatio> -notae <plagula> | "
        "-testatores <app> | -invitare <app> <email> | "
        "-capacitas <app> <CAPACITAS> | -evolutio <app> | "
        "-inscribere <udid> <nomen> | -renovare | "
        "-revocare <id> <serialis>\n");
    redde II;
}

/* causa nuntiata; pactum non acceptum -> monitum clarum et III */
interior s32
_fractum (
     chorda  causa,
    Piscina* p)
{
    fprintf(stderr, "nundinae_apple: %.*s\n", (int)causa.mensura,
        (constans character*)causa.datum);
    si (chorda_continet(causa, chorda_ex_literis(
            NUNDINAE_APPLE_CODEX_PACTUM, p)))
    {
        fprintf(stderr, "nundinae_apple: PACTUM APPLE NON ACCEPTUM - "
            "dominus rationis pacta accipiat: "
            "developer.apple.com/account "
            "(Program License Agreement) et App Store Connect > "
            "Business; deinde iterum\n");
        redde III;
    }
    redde I;
}

/* -status: petitio levissima; "status: bonus" aut causa */
interior s32
_status (
    NundinaeApple* n,
          Piscina* p)
{
    NundinaeAppleResponsum r;

    si (nundinae_apple_statum_probare(n, &r, p))
    {
        imprimere("status: bonus\n");
        redde ZEPHYRUM;
    }
    redde _fractum(r.causa, p);
}

interior s32
_applicationes (
    NundinaeApple* n,
          Piscina* p)
{
     Xar* applicationes;
  chorda  causa;
     i32  i;

    applicationes = xar_creare(p,
        (i32)magnitudo(NundinaeAppleApplicatio));
    si (!nundinae_apple_applicationes(n, applicationes, &causa, p))
    {
        redde _fractum(causa, p);
    }
    per (i = ZEPHYRUM; i < xar_numerus(applicationes); i++)
    {
        NundinaeAppleApplicatio* a;

        a = (NundinaeAppleApplicatio*)xar_obtinere(applicationes, i);
        imprimere("%.*s\t%.*s\t%.*s\n", (int)a->id.mensura,
            (constans character*)a->id.datum,
            (int)a->signum_fasciculi.mensura,
            (constans character*)a->signum_fasciculi.datum,
            (int)a->titulus.mensura,
            (constans character*)a->titulus.datum);
    }
    redde ZEPHYRUM;
}

/* via sub ~/.rhubarb/ios */
interior constans character*
_sedes (
    constans character* nomen_plagulae,
               Piscina* p)
{
    constans character* domus;

    domus = getenv("HOME");
    redde chorda_ut_cstr(chorda_concatenare(chorda_ex_literis(domus
        ? domus : "", p), chorda_concatenare(chorda_ex_literis(
        "/.rhubarb/ios/", p),
        chorda_ex_literis(nomen_plagulae, p), p), p), p);
}

/* 'security' cum argumentis; effusio (stdout) aut vacua si fractum */
interior chorda
_securitas (
    constans character* constans* argumenta,
                          Piscina* p)
{
    ProcessusResultus r;

    r = processus_exsequi(argumenta, LX * M, p);
    si (!r.successus || r.codex_exitus != ZEPHYRUM)
    {
        fprintf(stderr, "nundinae_apple: security %s fractum "
            "(exitus %d): "
            "%.*s\n", argumenta[I], (int)r.codex_exitus,
            (int)r.erratum.mensura,
            (constans character*)r.erratum.datum);
        redde chorda_ex_literis("", p);
    }
    redde r.effusio.mensura > ZEPHYRUM ? r.effusio
                                       : chorda_ex_literis(" ", p);
}

interior chorda
_identitates (
    Piscina* p)
{
    constans character* argumenta[V];

    argumenta[ZEPHYRUM]  = "/usr/bin/security";
    argumenta[I]         = "find-identity";
    argumenta[II]        = "-v";
    argumenta[III]       = "-p";
    argumenta[IV]        = "codesigning";
    {
        constans character* omnia[VI];

        memcpy(omnia, argumenta, magnitudo(argumenta));
        omnia[V] = NIHIL;
        redde _securitas(omnia, p);
    }
}

/* clavis distributionis (SECRETUM) scripta sola, 0600, numquam
 * superscripta (O_EXCL) */
interior b32
_secretum_scribere (
     constans character* via,
                 chorda  contentum)
{
    integer fd;
    ssize_t n;

    /* <tolera codex="CANALIS_PRAETERITUS" (>clavis distributionis */
    fd = open(via, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW, 0600);
    si (fd < ZEPHYRUM)
    {
        redde FALSUM;
    }
    n = write(fd, contentum.datum, (size_t)contentum.mensura);
    close(fd);
    redde n == (ssize_t)contentum.mensura;
}

interior vacuum
_certificata_monstrare (
                       Xar* c)
{
    i32 i;

    per (i = ZEPHYRUM; i < xar_numerus(c); i++)
    {
        NundinaeAppleCertificatum* k;

        k = (NundinaeAppleCertificatum*)xar_obtinere(c, i);
        fprintf(stderr, "  certificatum %.*s  %.*s  exspirat %.*s\n",
            (int)k->id.mensura, (constans character*)k->id.datum,
            (int)k->titulus.mensura,
            (constans character*)k->titulus.datum,
            (int)k->exspirat.mensura,
            (constans character*)k->exspirat.datum);
    }
}

/* identitas: clavis nova + petitio + importatio. Distributionis, si
 * certificatum turmae in claviario iam est: id reutitur. @evolutionis:
 * semper nova (renovatio); clavis "evolutio.<AAAA>.clavis" */
interior s32
_identitatem_parare (
                NundinaeApple* n,
                          b32  evolutionis,
    NundinaeAppleCertificatum* exitus,
                      Piscina* p)
{
                        Xar* certificata;
                     chorda  identitates;
                     chorda  causa;
                     chorda  sha;
                     chorda  textus_clavis;
                     chorda  petitio;
                     chorda  titulus;
     NundinaeAppleClavisRsa  k;
              Base64Fructus  der;
         constans character* via_clavis;
         constans character* via_certificati;
         constans character* catena;
         constans character* argumenta[XI];
                        i32  i;

    certificata = xar_creare(p,
        (i32)magnitudo(NundinaeAppleCertificatum));
    si (!nundinae_apple_certificata_distributionis(n, certificata,
            &causa,
            p))
    {
        redde _fractum(causa, p);
    }
    identitates = _identitates(p);
    per (i = ZEPHYRUM; !evolutionis && i < xar_numerus(certificata); i++)
    {
        NundinaeAppleCertificatum* c;

        c    = (NundinaeAppleCertificatum*)xar_obtinere(certificata, i);
        der  = base64_decodificare(c->contentum, p);
        si (!der.datum)
        {
            perge;
        }
        {
            chorda d;

            d.datum    = der.datum;
            d.mensura  = der.mensura;
            sha        = nundinae_apple_digestum_sha1(d, p);
        }
        si (chorda_continet(identitates, sha))
        {
            *exitus = *c;
            imprimere("identitas distributionis: %.*s (%.*s) reperta "
                "in "
                "claviario, SHA-1 %.*s\n", (int)c->titulus.mensura,
                (constans character*)c->titulus.datum,
                (int)c->numerus_serialis.mensura,
                (constans character*)c->numerus_serialis.datum,
                (int)sha.mensura, (constans character*)sha.datum);
            redde ZEPHYRUM;
        }
    }
    titulus = evolutionis ? chorda_concatenare(chorda_ex_literis(
        "evolutio.", p), chorda_sectio(_dies(p), I, V), p)
        : chorda_ex_literis("distributio", p);
    via_clavis = _sedes(chorda_ut_cstr(chorda_concatenare(titulus,
        chorda_ex_literis(".clavis", p), p), p), p);
    via_certificati = _sedes(chorda_ut_cstr(chorda_concatenare(titulus,
        chorda_ex_literis(".cer", p), p), p), p);
    si (filum_existit(via_clavis))
    {
        fprintf(stderr, "nundinae_apple: %s exstat sed nullum "
            "certificatum "
            "turmae eius in claviario - importa id manu aut tolle "
            "plagulam (numquam superscribitur)\n", via_clavis);
        redde II;
    }
    si (!nundinae_apple_clavem_rsa_generare(&k, p))
    {
        fprintf(stderr, "nundinae_apple: clavis RSA fieri nequit\n");
        redde I;
    }
    textus_clavis      = nundinae_apple_clavem_rsa_textum(&k, p);
    petitio  = nundinae_apple_petitionem_facere(&k, chorda_ex_literis(
        "rhubarb nundinae", p), p);
    nundinae_apple_clavem_rsa_delere(&k);
    si (   textus_clavis.mensura == ZEPHYRUM
        || petitio.mensura       == ZEPHYRUM
        || !_secretum_scribere(via_clavis, textus_clavis))
    {
        memset(textus_clavis.datum, ZEPHYRUM,
            (size_t)textus_clavis.mensura);
        fprintf(stderr, "nundinae_apple: clavis scribi "
            "nequit (%s)\n", via_clavis);
        redde I;
    }
    memset(textus_clavis.datum, ZEPHYRUM,
        (size_t)textus_clavis.mensura);
    si (!nundinae_apple_certificatum_creare(n, evolutionis
            ? "DEVELOPMENT" : "DISTRIBUTION", petitio, exitus, &causa,
            p))
    {
        /* recusatum: clavis nostra inutilis, tollitur (numquam data
         * Apple). Creatum sed non intellectum: clavis manet */
        si (!chorda_aequalis_literis(causa,
                NUNDINAE_APPLE_CREATUM_IGNOTUM))
        {
            (vacuum)filum_delere(via_clavis);
        }
        fprintf(stderr, "nundinae_apple: certificatum "
            "creari nequit; certificata turmae (nihil revocatur):\n");
        _certificata_monstrare(certificata);
        redde _fractum(causa, p);
    }
    der = base64_decodificare(exitus->contentum, p);
    {
        chorda d;

        d.datum    = der.datum;
        d.mensura  = der.mensura;
        si (!der.datum || !filum_scribere(via_certificati, d))
        {
            fprintf(stderr, "nundinae_apple: certificatum scribi "
                "nequit "
                "(%s)\n", via_certificati);
            redde I;
        }
        sha = nundinae_apple_digestum_sha1(d, p);
    }
    catena = chorda_ut_cstr(chorda_concatenare(chorda_ex_literis(
        getenv("HOME") ? getenv("HOME") : "", p), chorda_ex_literis(
        "/Library/Keychains/login.keychain-db", p), p), p);
    argumenta[ZEPHYRUM]  = "/usr/bin/security";
    argumenta[I]         = "import";
    argumenta[II]        = via_clavis;
    argumenta[III]       = "-k";
    argumenta[IV]        = catena;
    argumenta[V]         = "-t";
    argumenta[VI]        = "priv";
    argumenta[VII]       = "-f";
    argumenta[VIII]      = "openssl";
    argumenta[IX]        = "-T";
    argumenta[X]         = "/usr/bin/codesign";
    {
        constans character* omnia[XII];

        memcpy(omnia, argumenta, magnitudo(argumenta));
        omnia[XI] = NIHIL;
        si (_securitas(omnia, p).mensura == ZEPHYRUM)
        {
            redde I;
        }
    }
    {
        constans character* certificatum_argumenta[VI];

        certificatum_argumenta[ZEPHYRUM]  = "/usr/bin/security";
        certificatum_argumenta[I]         = "import";
        certificatum_argumenta[II]        = via_certificati;
        certificatum_argumenta[III]       = "-k";
        certificatum_argumenta[IV]        = catena;
        certificatum_argumenta[V]         = NIHIL;
        si (_securitas(certificatum_argumenta, p).mensura == ZEPHYRUM)
        {
            redde I;
        }
    }
    si (!chorda_continet(_identitates(p), sha))
    {
        fprintf(stderr, "nundinae_apple: importatum sed identitas "
            "%.*s non "
            "in claviario\n", (int)sha.mensura,
            (constans character*)sha.datum);
        redde I;
    }
    imprimere("identitas: %.*s (%.*s) CREATA, in "
        "claviario, SHA-1 %.*s; clavis in %s (0600)\n",
        (int)exitus->titulus.mensura,
        (constans character*)exitus->titulus.datum,
        (int)exitus->numerus_serialis.mensura,
        (constans character*)exitus->numerus_serialis.datum,
        (int)sha.mensura, (constans character*)sha.datum, via_clavis);
    redde ZEPHYRUM;
}

/* -quaerere: GET legendi solum, JSON responsi integrum (instrumentum
 * 'control plane'; nulla scriptura) */
interior s32
_quaerere (
          NundinaeApple* n,
     constans character* via,
                Piscina* p)
{
    NundinaeAppleResponsum r;
                    chorda s;

    si (strncmp(via, "/v1/", IV) != ZEPHYRUM && strncmp(via, "/v2/", IV)
        != ZEPHYRUM)
    {
        redde _usus();
    }
    r = nundinae_apple_vocare(n, HTTP_GET, via,
        chorda_ex_literis("", p),
        p);
    si (!r.successus)
    {
        redde _fractum(r.causa, p);
    }
    s = r.corpus ? json_scribere_pulchrum(r.corpus, p)
        : chorda_ex_literis(
        "", p);
    imprimere("%.*s\n", (int)s.mensura, (constans character*)s.datum);
    redde ZEPHYRUM;
}

interior s32
_parare (
          NundinaeApple* n,
     constans character* app,
     constans character* email,
                Piscina* p)
{
                    chorda  signum;
                    chorda  id_signi;
                    chorda  id_app;
                    chorda  id_gregis;
                    chorda  contentum;
                    chorda  causa;
                    chorda  vac;
                       b32  creatum;
                       s32  exitus;
 NundinaeAppleCertificatum  cert;
             Base64Fructus  diploma;
        constans character* via_diplomatis;

    vac     = chorda_ex_literis("", p);
    signum  = chorda_concatenare(chorda_ex_literis("earth.golden.", p),
        chorda_ex_literis(app, p), p);
    si (!nundinae_apple_signum_fasciculi(n, signum, chorda_concatenare(
            chorda_ex_literis("rhubarb ", p), chorda_ex_literis(app, p),
            p),
            &id_signi, &creatum, &causa, p))
    {
        redde _fractum(causa, p);
    }
    imprimere("signum fasciculi: %.*s (%.*s) %s\n", (int)signum.mensura,
        (constans character*)signum.datum, (int)id_signi.mensura,
        (constans character*)id_signi.datum, creatum ? "CREATUM"
                                                     : "repertum");
    si (!nundinae_apple_applicatio(n, signum, &id_app, &causa, p))
    {
        fprintf(stderr, "%.*s\n", (int)causa.mensura,
            (constans character*)causa.datum);
        redde chorda_continet(causa, chorda_ex_literis(
            NUNDINAE_APPLE_CODEX_PACTUM, p)) ? III : II;
    }
    imprimere("applicatio: %.*s (%.*s)\n", (int)signum.mensura,
        (constans character*)signum.datum, (int)id_app.mensura,
        (constans character*)id_app.datum);
    exitus = _identitatem_parare(n, FALSUM, &cert, p);
    si (exitus != ZEPHYRUM)
    {
        redde exitus;
    }
    si (!nundinae_apple_diploma(n, id_signi, cert.id,
            chorda_concatenare(
            chorda_concatenare(chorda_ex_literis("rhubarb ", p),
            chorda_ex_literis(app, p), p), chorda_concatenare(
            chorda_ex_literis(" App Store ", p), chorda_concatenare(
            cert.numerus_serialis, _dies(p), p), p),
            p), &contentum, &creatum, &causa, p))
    {
        redde _fractum(causa, p);
    }
    diploma = base64_decodificare(contentum, p);
    via_diplomatis = _sedes(chorda_ut_cstr(chorda_concatenare(
        chorda_concatenare(chorda_ex_literis("profila/", p), signum, p),
        chorda_ex_literis(".mobileprovision", p), p), p), p);
    {
        chorda d;

        d.datum    = diploma.datum;
        d.mensura  = diploma.mensura;
        si (   !diploma.datum
            || !filum_directorium_creare_cum_parentibus(_sedes(
                   "profila",
                   p))
            || !filum_scribere(via_diplomatis, d))
        {
            fprintf(stderr,
                "nundinae_apple: diploma scribi nequit (%s)\n",
                via_diplomatis);
            redde I;
        }
    }
    imprimere("diploma App Store: %s %s\n", via_diplomatis, creatum
        ? "CREATUM" : "repertum");
    si (!nundinae_apple_grex(n, id_app, chorda_ex_literis("Familia", p),
            &id_gregis, &creatum, &causa, p))
    {
        redde _fractum(causa, p);
    }
    imprimere("grex internus: Familia (%.*s) %s\n",
        (int)id_gregis.mensura,
        (constans character*)id_gregis.datum, creatum ? "CREATUS"
                                                      : "repertus");
    si (email)
    {
        si (!nundinae_apple_tester(n, id_gregis, chorda_ex_literis(
                email,
                p), &creatum, &causa, p))
        {
            redde _fractum(causa, p);
        }
        imprimere("tester: %s %s\n", email, creatum ? "ADDITUS"
                                                     : "iam in grege");
    }
    (vacuum)vac;
    imprimere("PARATUM: %.*s\n", (int)signum.mensura,
        (constans character*)signum.datum);
    redde ZEPHYRUM;
}

/* -cryptographia: lineae 'genus<TAB>via' (aedilis --partes) aut viae
 * nudae in stdin; solum O et V (obiecta ligata) iudicantur. 0 =
 * munda, 2 = cryptographia nominata (recusatio missionis) */
interior s32
_cryptographia (
    Piscina* p)
{
    character  linea[MXXIV];
          Xar* viae;
          Xar* nominata;
       chorda* tabula;
          i32  i;

    viae      = xar_creare(p, (i32)magnitudo(chorda));
    nominata  = xar_creare(p, (i32)magnitudo(chorda));
    dum (fgets(linea, (integer)magnitudo(linea), stdin))
    {
                     chorda* v;
         constans character* via;
                  character* tab;
                     size_t  m;

        m = strlen(linea);
        dum (   m > ZEPHYRUM && (linea[m - I] == '\n' || linea[m - I]
            == '\r'))
        {
            linea[--m] = '\0';
        }
        tab = strchr(linea, '\t');
        via = linea;
        si (tab)
        {
            si (!(tab == linea + I && (linea[ZEPHYRUM] == 'O'
                || linea[ZEPHYRUM] == 'V')))
            {
                perge;
            }
            via = tab + I;
        }
        si (*via == '\0')
        {
            perge;
        }
        v = (chorda*)xar_addere(viae);
        si (!v)
        {
            redde I;
        }
        *v = chorda_ex_literis(via, p);
    }
    /* Xar segmentata, non contigua: in tabulam planam */
    tabula = (chorda*)piscina_allocare(p,
        (memoriae_index)(xar_numerus(viae)
        + I) * magnitudo(chorda));
    si (!tabula)
    {
        redde I;
    }
    per (i = ZEPHYRUM; i < xar_numerus(viae); i++)
    {
        tabula[i] = *(chorda*)xar_obtinere(viae, i);
    }
    si (!nundinae_apple_cryptographia(tabula, xar_numerus(viae),
        nominata,
            p))
    {
        imprimere("cryptographia: nulla (%d obiecta)\n",
            (int)xar_numerus(viae));
        redde ZEPHYRUM;
    }
    per (i = ZEPHYRUM; i < xar_numerus(nominata); i++)
    {
        chorda* c = (chorda*)xar_obtinere(nominata, i);

        fprintf(stderr, "cryptographia: %.*s\n", (int)c->mensura,
            (constans character*)c->datum);
    }
    fprintf(stderr, "nundinae_apple: applicatio cryptographiam ligat - "
        "ITSAppUsesNonExemptEncryption falsum mendax esset; missio "
        "recusata\n");
    redde II;
}

/* id applicationis ex nomine (earth.golden.<app>) */
interior b32
_applicatio_ex_nomine (
          NundinaeApple* n,
     constans character* app,
                 chorda* id_app,
                 chorda* causa,
                Piscina* p)
{
    redde nundinae_apple_applicatio(n, chorda_concatenare(
        chorda_ex_literis("earth.golden.", p), chorda_ex_literis(app,
        p),
        p), id_app, causa, p);
}

interior s32
_proxima (
          NundinaeApple* n,
     constans character* app,
                Piscina* p)
{
    chorda id_app;
    chorda causa;
       i32 proxima;

    si (   !_applicatio_ex_nomine(n, app, &id_app, &causa, p)
        || !nundinae_apple_aedificationem_proximam(n, id_app, &proxima,
               &causa, p))
    {
        redde _fractum(causa, p);
    }
    imprimere("%d\n", (int)proxima);
    redde ZEPHYRUM;
}

interior vacuum
_progressus (
                vacuum* datum,
    constans character* linea)
{
    (vacuum)datum;
    fprintf(stderr, "nundinae_apple: %s\n", linea);
}

interior s32
_mittere (
          NundinaeApple* n,
     constans character* app,
     constans character* via_archivi,
     constans character* versio,
     constans character* aedificatio,
                Piscina* p)
{
    chorda  id_app;
    chorda  id_aedificationis;
    chorda  causa;
    longus  numerus;
 character* finis;

    numerus = strtol(aedificatio, &finis, X);
    si (*finis != '\0' || numerus <= ZEPHYRUM || numerus > M * M)
    {
        redde _usus();
    }
    si (!_applicatio_ex_nomine(n, app, &id_app, &causa, p))
    {
        redde _fractum(causa, p);
    }
    n->observator = _progressus;
    si (!nundinae_apple_mittere(n, id_app, via_archivi,
        chorda_ex_literis(
            versio, p), (i32)numerus, &id_aedificationis, &causa, p))
    {
        redde _fractum(causa, p);
    }
    imprimere("VALID: aedificatio %s (%s) id %.*s\n", aedificatio,
        versio, (int)id_aedificationis.mensura,
        (constans character*)id_aedificationis.datum);
    redde ZEPHYRUM;
}

/* -ultimum: commissum ultimae divulgationis (vacuum si nulla) */
interior s32
_ultimum (
          NundinaeApple* n,
     constans character* app,
                Piscina* p)
{
    chorda id_app;
    chorda commissum;
    chorda causa;

    si (   !_applicatio_ex_nomine(n, app, &id_app, &causa, p)
        || !nundinae_apple_ultimum(n, id_app, &commissum, &causa, p))
    {
        redde _fractum(causa, p);
    }
    imprimere("%.*s\n", (int)commissum.mensura,
        (constans character*)commissum.datum);
    redde ZEPHYRUM;
}

/* testatores gregis Familia cum statu; invitandi invitantur si
 * 'invitare' */
interior s32
_testatores_tractare (
          NundinaeApple* n,
                 chorda  id_app,
                    b32  invitare,
                Piscina* p)
{
                   chorda  id_gregis;
                   chorda  causa;
                      Xar* testatores;
                      b32  creatus;
                      i32  i;

    si (!nundinae_apple_grex(n, id_app, chorda_ex_literis("Familia", p),
            &id_gregis, &creatus, &causa, p))
    {
        redde _fractum(causa, p);
    }
    testatores = xar_creare(p, (i32)magnitudo(NundinaeAppleTestator));
    si (!nundinae_apple_testatores(n, id_gregis, testatores, &causa, p))
    {
        redde _fractum(causa, p);
    }
    per (i = ZEPHYRUM; i < xar_numerus(testatores); i++)
    {
        NundinaeAppleTestator* t;

        t = (NundinaeAppleTestator*)xar_obtinere(testatores, i);
        si (invitare && nundinae_apple_invitandus(t))
        {
            si (!nundinae_apple_invitare(n, id_app, t->id, &causa, p))
            {
                redde _fractum(causa, p);
            }
            imprimere("tester: %.*s NOT_INVITED -> invitatio missa\n",
                (int)t->email.mensura,
                (constans character*)t->email.datum);
        }
        alioquin
        {
            imprimere("tester: %.*s %.*s\n", (int)t->email.mensura,
                (constans character*)t->email.datum,
                (int)t->status.mensura,
                (constans character*)t->status.datum);
        }
    }
    si (xar_numerus(testatores) == ZEPHYRUM)
    {
        imprimere("tester: nullus in grege Familia\n");
    }
    redde ZEPHYRUM;
}

interior s32
_testatores (
          NundinaeApple* n,
     constans character* app,
                Piscina* p)
{
    chorda id_app;
    chorda causa;

    si (!_applicatio_ex_nomine(n, app, &id_app, &causa, p))
    {
        redde _fractum(causa, p);
    }
    redde _testatores_tractare(n, id_app, FALSUM, p);
}

/* -evolutio (pulsus-plan T11): diploma IOS_APP_DEVELOPMENT signi
 * earth.golden.<app> (repertum aut creatum) in
 * ~/.rhubarb/ios/profila/earth.golden.<app>.evolutio.mobileprovision -
 * app.sh -tabula id praefert (push: aps-environment) */
interior s32
_evolutio (
          NundinaeApple* n,
     constans character* app,
                Piscina* p)
{
                 chorda  signum;
                 chorda  id_signi;
                 chorda  contentum;
                 chorda  causa;
                 chorda  d;
                    b32  creatum;
          Base64Fructus  diploma;
     constans character* via;

    signum = chorda_concatenare(chorda_ex_literis("earth.golden.", p),
        chorda_ex_literis(app, p), p);
    si (   !nundinae_apple_signum_fasciculi(n, signum,
        chorda_concatenare(
               chorda_ex_literis("rhubarb ", p), chorda_ex_literis(app,
               p),
               p), &id_signi, &creatum, &causa, p)
        || !nundinae_apple_diploma_evolutionis(n, id_signi,
               chorda_concatenare(chorda_concatenare(chorda_ex_literis(
               "rhubarb ", p), chorda_ex_literis(app, p), p),
               chorda_concatenare(chorda_ex_literis(" Development", p),
               _dies(p), p), p), &contentum, &creatum, &causa, p))
    {
        redde _fractum(causa, p);
    }
    diploma    = base64_decodificare(contentum, p);
    d.datum    = diploma.datum;
    d.mensura  = diploma.mensura;
    via = _sedes(chorda_ut_cstr(chorda_concatenare(chorda_concatenare(
        chorda_ex_literis("profila/", p), signum, p), chorda_ex_literis(
        ".evolutio.mobileprovision", p), p), p), p);
    si (   !diploma.datum
        || !filum_directorium_creare_cum_parentibus(_sedes("profila",
        p))
        || !filum_scribere(via, d))
    {
        fprintf(stderr, "nundinae_apple: diploma scribi nequit (%s)\n",
            via);
        redde I;
    }
    imprimere("diploma evolutionis: %s %s\n", via, creatum ? "CREATUM"
                                                          : "repertum");
    redde ZEPHYRUM;
}

/* -inscribere: telephonum rationi additur. Iam inscriptum: Apple id
 * recusat, et causa nuntiatur. Diplomata vetera id non continent */
interior s32
_inscribere (
          NundinaeApple* n,
     constans character* udid,
     constans character* titulus,
                Piscina* p)
{
    NundinaeAppleResponsum r;

    r = nundinae_apple_vocare(n, HTTP_POST, "/v1/devices",
        nundinae_apple_apparatus_corpus(chorda_ex_literis(titulus, p),
        chorda_ex_literis(udid, p), p), p);
    si (!r.successus)
    {
        redde _fractum(r.causa, p);
    }
    imprimere("apparatus inscriptus: %s\n", titulus);
    redde ZEPHYRUM;
}

/* -revocare: certificatum inutile (clavis amissa) tollitur. Id ET
 * numerus serialis congruere debent, et clavis in claviario huius
 * machinae esse non licet */
interior s32
_revocare (
          NundinaeApple* n,
     constans character* id,
     constans character* serialis,
                Piscina* p)
{
    NundinaeAppleResponsum  r;
                 JsonValor* a;
             Base64Fructus  der;
                    chorda  identitates;
                    chorda  vac;
                    chorda  d;
        constans character* via;

    vac  = chorda_ex_literis("", p);
    via  = chorda_ut_cstr(chorda_concatenare(chorda_ex_literis(
        "/v1/certificates/", p), chorda_ex_literis(id, p), p), p);
    r    = nundinae_apple_vocare(n, HTTP_GET, via, vac, p);
    si (!r.successus || !r.corpus)
    {
        redde _fractum(r.causa, p);
    }
    a = json_objectum_capere(json_objectum_capere(r.corpus, "data"),
        "attributes");
    si (!a || !chorda_aequalis_literis(json_capere_chorda(a,
            "serialNumber", vac), serialis))
    {
        fprintf(stderr, "nundinae_apple: numerus serialis non congruit: "
            "nihil revocatum\n");
        redde II;
    }
    der          = base64_decodificare(json_capere_chorda(a,
        "certificateContent", vac), p);
    d.datum      = der.datum;
    d.mensura    = der.mensura;
    identitates  = _identitates(p);
    si (   !der.datum || identitates.mensura == ZEPHYRUM
        || chorda_continet(identitates,
               nundinae_apple_digestum_sha1(d, p)))
    {
        fprintf(stderr, "nundinae_apple: clavis eius in claviario est "
            "(aut claviarium legi nequit): nihil revocatum\n");
        redde II;
    }
    r = nundinae_apple_vocare(n, HTTP_DELETE, via, vac, p);
    si (!r.successus)
    {
        redde _fractum(r.causa, p);
    }
    imprimere("certificatum %s revocatum\n", id);
    redde ZEPHYRUM;
}

/* -capacitas (http2-plan C9): capacitas signi fasciculi earth.golden.<app>
 * (e.g. PUSH_NOTIFICATIONS) creatur si deest - numquam delet */
interior s32
_capacitas (
          NundinaeApple* n,
     constans character* app,
     constans character* capacitas,
                Piscina* p)
{
    chorda signum;
    chorda causa;
       b32 inest;
       b32 creata;

    signum = chorda_concatenare(chorda_ex_literis("earth.golden.", p),
        chorda_ex_literis(app, p), p);
    si (!nundinae_apple_capacitas(n, signum, capacitas, VERUM, &inest,
            &creata, &causa, p))
    {
        redde _fractum(causa, p);
    }
    imprimere("capacitas %s in %.*s: %s\n", capacitas,
        (int)signum.mensura,
        (constans character*)signum.datum,
        creata ? "CREATA" : "praesens");
    redde ZEPHYRUM;
}

/* -invitare: invitatio (iterum) uni testatori gregis, per email */
interior s32
_invitare (
          NundinaeApple* n,
     constans character* app,
     constans character* email,
                Piscina* p)
{
                   chorda  id_app;
                   chorda  id_gregis;
                   chorda  causa;
                      Xar* testatores;
                      b32  creatus;
                      i32  i;

    si (   !_applicatio_ex_nomine(n, app, &id_app, &causa, p)
        || !nundinae_apple_grex(n, id_app, chorda_ex_literis("Familia",
        p),
               &id_gregis, &creatus, &causa, p))
    {
        redde _fractum(causa, p);
    }
    testatores = xar_creare(p, (i32)magnitudo(NundinaeAppleTestator));
    si (!nundinae_apple_testatores(n, id_gregis, testatores, &causa, p))
    {
        redde _fractum(causa, p);
    }
    per (i = ZEPHYRUM; i < xar_numerus(testatores); i++)
    {
        NundinaeAppleTestator* t;

        t = (NundinaeAppleTestator*)xar_obtinere(testatores, i);
        si (chorda_aequalis_literis(t->email, email))
        {
            si (!nundinae_apple_invitare(n, id_app, t->id, &causa, p))
            {
                redde _fractum(causa, p);
            }
            imprimere("invitatio missa: %s (status erat %.*s)\n", email,
                (int)t->status.mensura,
                (constans character*)t->status.datum);
            redde ZEPHYRUM;
        }
    }
    fprintf(stderr,
        "nundinae_apple: %s non in grege Familia (-parare %s "
        "-tester %s)\n", email, app, email);
    redde II;
}

/* -distribuere: notae "What to Test" + aedificatio in Familia +
 * invitationes */
interior s32
_distribuere (
          NundinaeApple* n,
     constans character* app,
     constans character* aedificatio,
     constans character* via_notarum,
                Piscina* p)
{
        chorda  id_app;
        chorda  id_aedificationis;
        chorda  id_gregis;
        chorda  causa;
        chorda  notae;
           b32  creatus;
        longus  numerus;
     character* finis;

    numerus = strtol(aedificatio, &finis, X);
    si (   *finis != '\0' || numerus <= ZEPHYRUM || numerus > M * M
        || !via_notarum)
    {
        redde _usus();
    }
    notae = filum_legere_totum(via_notarum, p);
    si (notae.mensura == ZEPHYRUM)
    {
        fprintf(stderr, "nundinae_apple: notae vacuae aut illegibiles: "
            "%s\n", via_notarum);
        redde II;
    }
    si (nundinae_apple_commissum_ultimum(notae, p).mensura == ZEPHYRUM)
    {
        fprintf(stderr,
            "nundinae_apple: notae sine linea 'commit <hash>' "
            "(D11: divulgatio proxima eam legit)\n");
        redde II;
    }
    si (   !_applicatio_ex_nomine(n, app, &id_app, &causa, p)
        || !nundinae_apple_aedificationem_invenire(n, id_app,
        (i32)numerus,
               &id_aedificationis, &causa, p)
        || !nundinae_apple_notas_ponere(n, id_aedificationis, notae,
               &causa, p))
    {
        redde _fractum(causa, p);
    }
    imprimere("notae: \"What to Test\" (en-US, %d octeti) posita\n",
        (int)notae.mensura);
    si (   !nundinae_apple_grex(n, id_app, chorda_ex_literis("Familia",
        p),
               &id_gregis, &creatus, &causa, p)
        || !nundinae_apple_gregi_addere(n, id_gregis, id_aedificationis,
               &causa, p))
    {
        redde _fractum(causa, p);
    }
    imprimere("grex: aedificatio %s in Familia\n", aedificatio);
    redde _testatores_tractare(n, id_app, VERUM, p);
}

s32
principale (
      integer   argc,
    character** argv)
{
                     Piscina* p;
   NundinaeAppleConfiguratio  cfg;
               NundinaeApple  n;
                      chorda  causa;
                   character  via_cfg[DXII];
          constans character* verbum;
          constans character* positiva[IV];
                         s32  numerus_positivorum;
          constans character* email;
          constans character* notae;
                     integer  i;
                         s32  exitus;

    p = piscina_generare_dynamicum("nundinae_apple", M * M);
    si (!p)
    {
        redde I;
    }
    via_cfg[ZEPHYRUM]    = '\0';
    verbum               = NIHIL;
    numerus_positivorum  = ZEPHYRUM;
    email                = NIHIL;
    notae                = NIHIL;
    per (i = I; i < argc; i++)
    {
        si (   strcmp(argv[i], "-configuratio") == ZEPHYRUM
            && i + I < argc)
        {
            i++;
            si (strlen(argv[i]) >= magnitudo(via_cfg))
            {
                redde _usus();
            }
            strcpy(via_cfg, argv[i]);
        }
        alioquin si (   strcmp(argv[i], "-tester") == ZEPHYRUM
                     && i + I < argc)
        {
            email = argv[++i];
        }
        alioquin si (   strcmp(argv[i], "-notae") == ZEPHYRUM
                     && i + I < argc)
        {
            notae = argv[++i];
        }
        alioquin si (argv[i][ZEPHYRUM] == '-' && !verbum)
        {
            verbum = argv[i];
        }
        alioquin si (   verbum && numerus_positivorum < IV
                     && argv[i][ZEPHYRUM] != '-')
        {
            positiva[numerus_positivorum++] = argv[i];
        }
        alioquin
        {
            redde _usus();
        }
    }
    si (!verbum)
    {
        redde _usus();
    }
    /* iudicium locale: nec configuratio nec clavis */
    si (strcmp(verbum, "-cryptographia") == ZEPHYRUM)
    {
        exitus = numerus_positivorum ? _usus() : _cryptographia(p);
        piscina_destruere(p);
        redde exitus;
    }
    si (via_cfg[ZEPHYRUM] == '\0')
    {
        constans character* domus = getenv("HOME");

        si (!domus || strlen(domus) > CD)
        {
            fprintf(stderr, "nundinae_apple: HOME nullum\n");
            redde II;
        }
        sprintf(via_cfg, "%s/.rhubarb/ios/nundinae_apple.stml", domus);
    }
    si (!nundinae_apple_configurationem_legere(via_cfg, &cfg, &causa, p)
        || !nundinae_apple_aperire(&n, &cfg, &causa, p))
    {
        fprintf(stderr, "%.*s\n", (int)causa.mensura,
            (constans character*)causa.datum);
        redde II;
    }
    si (strcmp(verbum, "-status") == ZEPHYRUM)
    {
        exitus = _status(&n, p);
    }
    alioquin si (   strcmp(verbum, "-quaerere") == ZEPHYRUM
                 && numerus_positivorum         == I)
    {
        exitus = _quaerere(&n, positiva[ZEPHYRUM], p);
    }
    alioquin si (   strcmp(verbum, "-parare") == ZEPHYRUM
                 && numerus_positivorum       == I)
    {
        exitus = _parare(&n, positiva[ZEPHYRUM], email, p);
    }
    alioquin si (   strcmp(verbum, "-proxima") == ZEPHYRUM
                 && numerus_positivorum        == I)
    {
        exitus = _proxima(&n, positiva[ZEPHYRUM], p);
    }
    alioquin si (   strcmp(verbum, "-mittere") == ZEPHYRUM
                 && numerus_positivorum        == IV)
    {
        exitus = _mittere(&n, positiva[ZEPHYRUM], positiva[I],
            positiva[II], positiva[III], p);
    }
    alioquin si (   strcmp(verbum, "-ultimum") == ZEPHYRUM
                 && numerus_positivorum        == I)
    {
        exitus = _ultimum(&n, positiva[ZEPHYRUM], p);
    }
    alioquin si (   strcmp(verbum, "-testatores") == ZEPHYRUM
                 && numerus_positivorum           == I)
    {
        exitus = _testatores(&n, positiva[ZEPHYRUM], p);
    }
    alioquin si (   strcmp(verbum, "-invitare") == ZEPHYRUM
                 && numerus_positivorum         == II)
    {
        exitus = _invitare(&n, positiva[ZEPHYRUM], positiva[I], p);
    }
    alioquin si (   strcmp(verbum, "-distribuere") == ZEPHYRUM
                 && numerus_positivorum            == II)
    {
        exitus = _distribuere(&n, positiva[ZEPHYRUM], positiva[I],
            notae,
            p);
    }
    alioquin si (   strcmp(verbum, "-capacitas") == ZEPHYRUM
                 && numerus_positivorum          == II)
    {
        exitus = _capacitas(&n, positiva[ZEPHYRUM], positiva[I], p);
    }
    alioquin si (   strcmp(verbum, "-evolutio") == ZEPHYRUM
                 && numerus_positivorum         == I)
    {
        exitus = _evolutio(&n, positiva[ZEPHYRUM], p);
    }
    alioquin si (   strcmp(verbum, "-inscribere") == ZEPHYRUM
                 && numerus_positivorum           == II)
    {
        exitus = _inscribere(&n, positiva[ZEPHYRUM], positiva[I], p);
    }
    alioquin si (   strcmp(verbum, "-renovare") == ZEPHYRUM
                 && numerus_positivorum         == ZEPHYRUM)
    {
        NundinaeAppleCertificatum certificatum;

        exitus = _identitatem_parare(&n, VERUM, &certificatum, p);
    }
    alioquin si (   strcmp(verbum, "-revocare") == ZEPHYRUM
                 && numerus_positivorum         == II)
    {
        exitus = _revocare(&n, positiva[ZEPHYRUM], positiva[I], p);
    }
    alioquin si (strcmp(verbum, "-applicationes") == ZEPHYRUM)
    {
        exitus = _applicationes(&n, p);
    }
    alioquin
    {
        exitus = _usus();
    }
    nundinae_apple_claudere(&n);
    piscina_destruere(p);
    redde exitus;
}
