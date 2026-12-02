/* arca_anulus.c - anulus clavium arcae (vide include/arca_anulus.h)
 *
 * Nihil hic in errores aut acta scribit: omnia secreta sunt. Capsae
 * quae secreta tenuerunt ante reditum delentur. */
#include "postulata_posix.h"
#include "arca_anulus.h"
#include "filum.h"
#include "sigillum.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define LINEA_PRIMA       "arca-anulus 1\n"
#define TITULUS_INVOLUCRI "arca/involucrum/1"
#define TITULUS_MASSAE    "arca/massa/1:"
#define CROCKFORD         "0123456789ABCDEFGHJKMNPQRSTVWXYZ"
#define HEX               "0123456789abcdef"

/* textus maximus: linea prima + arca + nomina + LXIV magistrae
 * ("magistra NN " + LXIV hex + '\n' = LXXVII) - infra VI milia */
#define TEXTUS_MAXIMUS    ARCA_ANULUS_TEXTUS_MAXIMUS
#define VIA_MAXIMA        MXXIV


/* ==================================================
 * auxilia
 * ================================================== */

interior b32
_bonus (
    constans ArcaAnulus* a)
{
    redde a && a->numerus >= I && a->numerus <= ARCA_MAGISTRAE_MAXIMAE
        && strlen(a->arca) == XXVI;
}

interior vacuum
_hex_scribere (
     constans i8* octeti,
             i32  n,
       character* exitus)
{
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        exitus[II * k]      = HEX[(octeti[k] >> IV) & 0x0f];
        exitus[II * k + I]  = HEX[octeti[k] & 0x0f];
    }
}

/* hex minusculum: -I si signum malum */
interior s32
_hex_valor (
    character c)
{
    si (c >= '0' && c <= '9')
    {
        redde (s32)(c - '0');
    }
    si (c >= 'a' && c <= 'f')
    {
        redde (s32)(c - 'a') + X;
    }
    redde -I;
}

/* cursor lectionis strictae */
nomen structura {
    constans i8* datum;
            i32  mensura;
            i32  locus;
} Cursor;

/* litterae exactae ad cursorem */
interior b32
_expectare (
                 Cursor* c,
     constans character* litterae)
{
    i32 n = (i32)strlen(litterae);

    si (   c->mensura - c->locus < n
        || memcmp(c->datum + c->locus, litterae, (size_t)n) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    c->locus += n;
    redde VERUM;
}

/* LXIV hex minuscula -> XXXII octeti */
interior b32
_hex_legere (
    Cursor* c,
        i8* exitus)
{
    i32 k;

    si (c->mensura - c->locus < II * ARCA_CLAVIS)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < ARCA_CLAVIS; k++)
    {
        s32 a = _hex_valor((character)c->datum[c->locus + II * k]);
        s32 b = _hex_valor((character)c->datum[c->locus + II * k + I]);

        si (a < ZEPHYRUM || b < ZEPHYRUM)
        {
            redde FALSUM;
        }
        exitus[k] = (i8)(a * XVI + b);
    }
    c->locus += II * ARCA_CLAVIS;
    redde VERUM;
}

/* numerus decimalis sine zephyro praevio, I..LXIV */
interior b32
_numerum_legere (
    Cursor* c,
       i32* exitus)
{
    i32 v = ZEPHYRUM;
    i32 n = ZEPHYRUM;

    dum (   c->locus < c->mensura && n < II
         && c->datum[c->locus] >= '0' && c->datum[c->locus] <= '9')
    {
        si (n == ZEPHYRUM && c->datum[c->locus] == '0')
        {
            redde FALSUM;
        }
        v = v * X + (i32)(c->datum[c->locus] - '0');
        c->locus++;
        n++;
    }
    si (n == ZEPHYRUM || v < I || v > ARCA_MAGISTRAE_MAXIMAE)
    {
        redde FALSUM;
    }
    *exitus = v;
    redde VERUM;
}


/* ==================================================
 * creare, addere, delere
 * ================================================== */

vacuum
arca_anulum_delere (
    ArcaAnulus* anulus)
{
    si (anulus)
    {
        memset(anulus, ZEPHYRUM, magnitudo(*anulus));
    }
}

b32
arca_anulum_creare (
    ArcaAnulus* anulus)
{
    si (!anulus)
    {
        redde FALSUM;
    }
    arca_anulum_delere(anulus);
    si (   !moneta_octeti_fortuiti(anulus->nomina, ARCA_CLAVIS)
        || !moneta_octeti_fortuiti(anulus->magistrae[0], ARCA_CLAVIS))
    {
        arca_anulum_delere(anulus);
        redde FALSUM;
    }
    moneta_ulid_fortuita(anulus->arca);
    anulus->numerus = I;
    redde VERUM;
}

b32
arca_anulum_magistram_addere (
    ArcaAnulus* anulus)
{
    i8 nova[ARCA_CLAVIS];

    si (!_bonus(anulus) || anulus->numerus >= ARCA_MAGISTRAE_MAXIMAE)
    {
        redde FALSUM;
    }
    si (!moneta_octeti_fortuiti(nova, ARCA_CLAVIS))
    {
        redde FALSUM;
    }
    memcpy(anulus->magistrae[anulus->numerus], nova, ARCA_CLAVIS);
    anulus->numerus++;
    memset(nova, ZEPHYRUM, magnitudo(nova));
    redde VERUM;
}


/* ==================================================
 * textus
 * ================================================== */

/* textus in capsam (>= TEXTUS_MAXIMUS); mensura aut 0 */
interior i32
_textum_formare (
    constans ArcaAnulus* a,
              character* capsa)
{
    i32 n = ZEPHYRUM;
    i32 m;

    si (!_bonus(a))
    {
        redde ZEPHYRUM;
    }
    n += (i32)sprintf(capsa + n, "%sarca %s\nnomina ", LINEA_PRIMA,
        a->arca);
    _hex_scribere(a->nomina, ARCA_CLAVIS, capsa + n);
    n           += II * ARCA_CLAVIS;
    capsa[n++]  = '\n';
    per (m = ZEPHYRUM; m < a->numerus; m++)
    {
        n += (i32)sprintf(capsa + n, "magistra %u ",
            (insignatus integer)(m + I));
        _hex_scribere(a->magistrae[m], ARCA_CLAVIS, capsa + n);
        n           += II * ARCA_CLAVIS;
        capsa[n++]  = '\n';
    }
    redde n;
}

chorda
arca_anulum_scribere (
    constans ArcaAnulus* anulus,
                Piscina* piscina)
{
    character capsa[TEXTUS_MAXIMUS];
       chorda exitus;
          i32 n;

    exitus.datum    = NIHIL;
    exitus.mensura  = ZEPHYRUM;
    si (!piscina)
    {
        redde exitus;
    }
    n = _textum_formare(anulus, capsa);
    si (n > ZEPHYRUM)
    {
        exitus.datum = (i8*)piscina_allocare(piscina,
            (memoriae_index)n);
        si (exitus.datum)
        {
            memcpy(exitus.datum, capsa, (size_t)n);
            exitus.mensura = n;
        }
    }
    memset(capsa, ZEPHYRUM, magnitudo(capsa));
    redde exitus;
}

b32
arca_anulum_legere (
        chorda  textus,
    ArcaAnulus* anulus)
{
    Cursor c;
       i32 k;

    si (!anulus)
    {
        redde FALSUM;
    }
    arca_anulum_delere(anulus);
    c.datum    = textus.datum;
    c.mensura  = (i32)textus.mensura;
    c.locus    = ZEPHYRUM;
    si (   !textus.datum || !_expectare(&c, LINEA_PRIMA)
        || !_expectare(&c, "arca ")
        || c.mensura - c.locus < XXVI)
    {
        salta malum;
    }
    per (k = ZEPHYRUM; k < XXVI; k++)
    {
        character s = (character)c.datum[c.locus + k];

        si (s == '\0' || !strchr(CROCKFORD, (integer)s))
        {
            salta malum;
        }
        anulus->arca[k] = s;
    }
    c.locus += XXVI;
    si (   !_expectare(&c, "\nnomina ")
        || !_hex_legere(&c, anulus->nomina)
        || !_expectare(&c, "\n"))
    {
        salta malum;
    }
    dum (c.locus < c.mensura)
    {
        i32 numerus;

        si (   anulus->numerus >= ARCA_MAGISTRAE_MAXIMAE
            || !_expectare(&c, "magistra ")
            || !_numerum_legere(&c, &numerus)
            || numerus         != anulus->numerus + I
            || !_expectare(&c, " ")
            || !_hex_legere(&c, anulus->magistrae[anulus->numerus])
            || !_expectare(&c, "\n"))
        {
            salta malum;
        }
        anulus->numerus++;
    }
    si (anulus->numerus < I)
    {
        salta malum;
    }
    redde VERUM;

malum:
    arca_anulum_delere(anulus);
    redde FALSUM;
}


/* ==================================================
 * claves derivatae
 * ================================================== */

b32
arca_anulum_clavem_involucri (
    constans ArcaAnulus* anulus,
                    i32  numerus,
                     i8* exitus)
{
    Sigillum s;

    si (   !_bonus(anulus) || !exitus || numerus < I
        || numerus > anulus->numerus)
    {
        redde FALSUM;
    }
    s = sigillum_hmac(anulus->magistrae[numerus - I], ARCA_CLAVIS,
        TITULUS_INVOLUCRI, strlen(TITULUS_INVOLUCRI));
    memcpy(exitus, s.octeti, ARCA_CLAVIS);
    memset(&s, ZEPHYRUM, magnitudo(s));
    redde VERUM;
}

b32
arca_anulum_titulum_massae (
    constans ArcaAnulus* anulus,
     constans character* sigillum_massae,
              character* exitus)
{
    character nuntius[C];
     Sigillum s;
          i32 praefixum = (i32)strlen(TITULUS_MASSAE);
          i32 k;

    si (!exitus)
    {
        redde FALSUM;
    }
    exitus[0] = '\0';
    si (   !_bonus(anulus) || !sigillum_massae
        || strlen(sigillum_massae) != II * SIGILLUM_OCTETI)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < II * SIGILLUM_OCTETI; k++)
    {
        si (_hex_valor(sigillum_massae[k]) < ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    memcpy(nuntius, TITULUS_MASSAE, (size_t)praefixum);
    memcpy(nuntius + praefixum, sigillum_massae, II * SIGILLUM_OCTETI);
    s = sigillum_hmac(anulus->nomina, ARCA_CLAVIS, nuntius,
        (memoriae_index)(praefixum + II * SIGILLUM_OCTETI));
    sigillum_hex(&s, exitus);
    redde VERUM;
}


/* ==================================================
 * filum (0600, crudum)
 * ================================================== */

b32
arca_anulum_in_filum (
    constans ArcaAnulus* anulus,
     constans character* via)
{
    character capsa[TEXTUS_MAXIMUS];
    character nova[VIA_MAXIMA];
      integer fd;
          i32 n;
          i32 scripta = ZEPHYRUM;
          b32 bene;

    si (!via || strlen(via) + VIII > VIA_MAXIMA)
    {
        redde FALSUM;
    }
    n = _textum_formare(anulus, capsa);
    si (n == ZEPHYRUM)
    {
        redde FALSUM;
    }
    sprintf(nova, "%s.novum", via);
    /* fragmentum ruinae prioris: vetus 'via' integra manet */
    (vacuum)filum_delere(nova);
    /* anulus secretum est: per librum lectionum fabrica contentum
     * sigillaret - ergo scriptura cruda (exemplar custodia.c) */
    /* <tolera codex="CANALIS_PRAETERITUS" (>anulus arcae, secretum */
    fd = open(nova, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW, 0600);
    si (fd < ZEPHYRUM)
    {
        memset(capsa, ZEPHYRUM, magnitudo(capsa));
        redde FALSUM;
    }
    dum (scripta < n)
    {
        ssize_t w = write(fd, capsa + scripta, (size_t)(n - scripta));

        si (w <= ZEPHYRUM)
        {
            frange;
        }
        scripta += (i32)w;
    }
    memset(capsa, ZEPHYRUM, magnitudo(capsa));
    bene = scripta == n && fsync(fd) == ZEPHYRUM;
    close(fd);
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>anulus arcae: rename
     * atomicum super filum vetus, extra librum consulto */
    si (!bene || rename(nova, via) != ZEPHYRUM)
    {
        (vacuum)filum_delere(nova);
        redde FALSUM;
    }
    redde VERUM;
}

b32
arca_anulum_ex_filo (
    constans character* via,
            ArcaAnulus* anulus)
{
         character capsa[TEXTUS_MAXIMUS + I];
    structura stat st;
            chorda textus;
           integer fd;
               i32 lecta = ZEPHYRUM;
               b32 bonum;

    si (!anulus)
    {
        redde FALSUM;
    }
    arca_anulum_delere(anulus);
    si (!via)
    {
        redde FALSUM;
    }
    /* <tolera codex="CANALIS_PRAETERITUS" (>anulus arcae, secretum */
    fd = open(via, O_RDONLY | O_NOFOLLOW);
    si (fd < ZEPHYRUM)
    {
        redde FALSUM;
    }
    bonum = fstat(fd, &st) == ZEPHYRUM && S_ISREG(st.st_mode)
        && (st.st_mode & 077) == ZEPHYRUM
        && st.st_size > (off_t)ZEPHYRUM
        && st.st_size <= (off_t)TEXTUS_MAXIMUS;
    dum (bonum && lecta < TEXTUS_MAXIMUS + I)
    {
        ssize_t r = read(fd, capsa + lecta,
            (size_t)(TEXTUS_MAXIMUS + I - lecta));

        si (r <= ZEPHYRUM)
        {
            frange;
        }
        lecta += (i32)r;
    }
    close(fd);
    si (bonum && lecta > ZEPHYRUM && lecta <= TEXTUS_MAXIMUS)
    {
        textus.datum    = (i8*)capsa;
        textus.mensura  = lecta;
        bonum           = arca_anulum_legere(textus, anulus);
    }
    alioquin
    {
        bonum = FALSUM;
    }
    memset(capsa, ZEPHYRUM, magnitudo(capsa));
    redde bonum;
}
