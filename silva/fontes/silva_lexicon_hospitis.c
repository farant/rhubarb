/* silva_lexicon_hospitis.c - lexicon systematis pro hospite
 * (vide silva_lexicon_hospitis.h)
 *
 * Textus CRUDUS scrutatur, ut silva_lexicon: lexicon typos definit
 * quibus parsatio ipsa eget. Fines sectionis iidem ac in
 * silva_lexicon_posix_derivare, uno discrimine: BLOCUS hic ab
 * initio commentarii notantis incipit (signum cum sectione sua
 * movetur), ibi contentum post finem eius.
 */

#include "silva_lexicon_hospitis.h"

#include <stdio.h>
#include <string.h>

#define HOSPITIS_SECTIONES_MAXIMAE CXXVIII
#define HOSPITIS_TITULUS_MAXIMUS   CXX

nomen structura {
    i32 blocus_i;    /* initium commentarii notantis */
    i32 blocus_f;    /* initium commentarii sequentis aut finis */
    i32 textus_i;    /* post finem commentarii notantis */
    i32 titulus_i;   /* valor caput=; titulus_m ZEPHYRUM = semper */
    i32 titulus_m;
    i32 occurrentia; /* I = prima huius tituli */
    b32 eadem;
    b32 abest;
    b32 nondum;
    b32 propria;     /* supplementi solius: sectio communis nulla */
    b32 consumpta;
} SectioHospitis;

hic_manens b32
_hospitis_attributum (
    constans character* fons,
                   i32  initium,
                   i32  finis,
    constans character* titulus,
                   i32* valor_i,
                   i32* valor_m)
{
    i32 n = (i32)strlen(titulus);
    i32 i;

    *valor_i = ZEPHYRUM;
    *valor_m = ZEPHYRUM;
    per (i = initium; i + n + II < finis; i++)
    {
        i32 v;
        i32 f;

        si (strncmp(fons + i, titulus, (memoriae_index)n) != ZEPHYRUM)
        {
            perge;
        }
        si (fons[i + n] != '=' || fons[i + n + I] != '"')
        {
            perge;
        }
        v = i + n + II;
        f = v;
        dum (f < finis && fons[f] != '"')
        {
            f++;
        }
        si (f >= finis)
        {
            redde FALSUM;
        }
        *valor_i = v;
        *valor_m = f - v;
        redde VERUM;
    }
    redde FALSUM;
}

hic_manens b32
_hospitis_tituli_pares (
         constans character* fons_a,
    constans SectioHospitis* a,
         constans character* fons_b,
    constans SectioHospitis* b)
{
    si (a->titulus_m != b->titulus_m)
    {
        redde FALSUM;
    }
    si (a->titulus_m == ZEPHYRUM)
    {
        redde VERUM;
    }
    redde memcmp(fons_a + a->titulus_i, fons_b + b->titulus_i,
        (memoriae_index)a->titulus_m) == ZEPHYRUM;
}

/* sectiones textus colligere; numerus, aut HOSPITIS_SECTIONES_MAXIMAE
 * + I si plures sunt */
hic_manens i32
_hospitis_sectiones_colligere (
    constans character* fons,
                   i32  mensura,
        SectioHospitis* sectiones)
{
    i32 numerus  = ZEPHYRUM;
    i32 i        = ZEPHYRUM;

    dum (i + VII < mensura)
    {
        SectioHospitis* s;
                   i32  signum_f;
                   i32  com_i;
                   i32  com_f;
                   i32  vi;
                   i32  vm;
                   i32  k;

        si (strncmp(fons + i, "<sectio", VII) != ZEPHYRUM)
        {
            i++;
            perge;
        }
        signum_f = i;
        dum (signum_f < mensura && fons[signum_f] != '>')
        {
            signum_f++;
        }
        com_i = i;
        dum (   com_i > ZEPHYRUM
             && !(fons[com_i] == '/' && fons[com_i + I] == '*'))
        {
            com_i--;
        }
        com_f = signum_f;
        dum (   com_f + I < mensura
             && !(fons[com_f] == '*' && fons[com_f + I] == '/'))
        {
            com_f++;
        }
        com_f = com_f + II;
        si (com_f > mensura)
        {
            com_f = mensura;
        }
        si (numerus > ZEPHYRUM)
        {
            sectiones[numerus - I].blocus_f = com_i;
        }
        si (numerus >= HOSPITIS_SECTIONES_MAXIMAE)
        {
            redde HOSPITIS_SECTIONES_MAXIMAE + I;
        }
        s             = &sectiones[numerus];
        s->blocus_i   = com_i;
        s->blocus_f   = mensura;
        s->textus_i   = com_f;
        s->titulus_i  = ZEPHYRUM;
        s->titulus_m  = ZEPHYRUM;
        s->consumpta  = FALSUM;
        si (_hospitis_attributum(fons, i, signum_f, "caput", &vi, &vm))
        {
            s->titulus_i = vi;
            s->titulus_m = vm;
        }
        s->eadem   = _hospitis_attributum(fons, i, signum_f, "eadem",
            &vi, &vm);
        s->abest   = _hospitis_attributum(fons, i, signum_f, "abest",
            &vi, &vm);
        s->nondum  = _hospitis_attributum(fons, i, signum_f, "nondum",
            &vi, &vm);
        s->propria = _hospitis_attributum(fons, i, signum_f, "propria",
            &vi, &vm);
        s->occurrentia = I;
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            si (_hospitis_tituli_pares(fons, &sectiones[k], fons, s))
            {
                s->occurrentia++;
            }
        }
        numerus++;
        i = signum_f;
    }
    redde numerus;
}

hic_manens vacuum
_hospitis_causam_scribere (
                  character* causa,
                        i32  capacitas,
         constans character* praefixum,
         constans character* fons,
    constans SectioHospitis* s)
{
    character textus[CCLVI];
          i32 m;

    si (causa == NIHIL || capacitas == ZEPHYRUM)
    {
        redde;
    }
    si (s == NIHIL)
    {
        sprintf(textus, "%.100s", praefixum);
    }
    alioquin si (s->titulus_m == ZEPHYRUM)
    {
        sprintf(textus, "%.60s: semper (%u)", praefixum,
            (insignatus integer)s->occurrentia);
    }
    alioquin
    {
        i32 n = s->titulus_m;

        si (n > HOSPITIS_TITULUS_MAXIMUS)
        {
            n = HOSPITIS_TITULUS_MAXIMUS;
        }
        sprintf(textus, "%.60s: %.*s (%u)", praefixum, (integer)n,
            fons + s->titulus_i, (insignatus integer)s->occurrentia);
    }
    m = (i32)strlen(textus);
    si (m >= capacitas)
    {
        m = capacitas - I;
    }
    memcpy(causa, textus, (memoriae_index)m);
    causa[m] = '\0';
}

constans character*
silva_lexicon_hospes_nativus (
    vacuum)
{
#if defined(__APPLE__)
    redde "macos";
#elif defined(_WIN32)
    redde "windows";
#else
    redde "linux";
#endif
}

constans character*
silva_lexicon_hospitis_via (
    constans character* hospes)
{
    si (hospes != NIHIL && strcmp(hospes, "linux") == ZEPHYRUM)
    {
        redde "silva/fontes/systema_linux.h";
    }
    si (hospes != NIHIL && strcmp(hospes, "windows") == ZEPHYRUM)
    {
        /* non 'systema_windows.h': id nomen lib/systema_windows.h
         * tenet (capita VERA Windows, res alia) */
        redde "silva/fontes/systema_posix_windows.h";
    }
    redde NIHIL;
}

constans character*
silva_lexicon_hospitis_via_c89 (
    constans character* hospes)
{
    si (hospes == NIHIL)
    {
        redde NIHIL;
    }
    si (strcmp(hospes, "linux") == ZEPHYRUM)
    {
        redde "silva/fontes/systema_c89_linux.h";
    }
    si (strcmp(hospes, "windows") == ZEPHYRUM)
    {
        redde "silva/fontes/systema_c89_windows.h";
    }
    redde NIHIL;
}

constans character*
silva_lexicon_hospitis_componere (
               Piscina* piscina,
    constans character* commune,
                   i32  mensura_communis,
    constans character* hospitis,
                   i32  mensura_hospitis,
                   i32* mensura_out,
                   i32* nondum,
             character* causa,
                   i32  capacitas_causae)
{
    SectioHospitis* sc;
    SectioHospitis* sh;
         character* effusio;
               i32  numerus_communis;
               i32  numerus_hospitis;
               i32  longitudo  = ZEPHYRUM;
               i32  numerata   = ZEPHYRUM;
               i32  i;
               i32  k;

    si (mensura_out != NIHIL)
    {
        *mensura_out = ZEPHYRUM;
    }
    si (nondum != NIHIL)
    {
        *nondum = ZEPHYRUM;
    }
    si (causa != NIHIL && capacitas_causae > ZEPHYRUM)
    {
        causa[ZEPHYRUM] = '\0';
    }
    si (commune == NIHIL || piscina == NIHIL)
    {
        _hospitis_causam_scribere(causa, capacitas_causae,
            "argumentum deest",
            NIHIL, NIHIL);
        redde NIHIL;
    }
    si (hospitis == NIHIL)
    {
        si (mensura_out != NIHIL)
        {
            *mensura_out = mensura_communis;
        }
        redde commune;
    }
    sc = (SectioHospitis*)piscina_allocare(piscina,
        (memoriae_index)(magnitudo(SectioHospitis)
            * HOSPITIS_SECTIONES_MAXIMAE));
    sh = (SectioHospitis*)piscina_allocare(piscina,
        (memoriae_index)(magnitudo(SectioHospitis)
            * HOSPITIS_SECTIONES_MAXIMAE));
    /* + LXIV: signum absentiae in fine (tituli eius ex supplemento
     * veniunt, ergo mensura_hospitis eos iam tegit) */
    effusio = (character*)piscina_allocare(piscina,
        (memoriae_index)(mensura_communis + mensura_hospitis + LXIV));
    si (sc == NIHIL || sh == NIHIL || effusio == NIHIL)
    {
        _hospitis_causam_scribere(causa, capacitas_causae,
            "memoria deest",
            NIHIL, NIHIL);
        redde NIHIL;
    }
    numerus_communis = _hospitis_sectiones_colligere(commune,
        mensura_communis, sc);
    numerus_hospitis = _hospitis_sectiones_colligere(hospitis,
        mensura_hospitis, sh);
    si (   numerus_communis > HOSPITIS_SECTIONES_MAXIMAE
        || numerus_hospitis > HOSPITIS_SECTIONES_MAXIMAE)
    {
        _hospitis_causam_scribere(causa, capacitas_causae,
            "sectiones nimiae",
            NIHIL, NIHIL);
        redde NIHIL;
    }

    /* responsum nudum (eadem, abest, nondum) textum ferre non licet:
     * tacite abiceretur */
    per (k = ZEPHYRUM; k < numerus_hospitis; k++)
    {
        i32 p;

        si (!sh[k].eadem && !sh[k].abest && !sh[k].nondum)
        {
            perge;
        }
        per (p = sh[k].textus_i; p < sh[k].blocus_f; p++)
        {
            character littera = hospitis[p];

            si (   littera != ' ' && littera != '\n' && littera != '\t'
                && littera != '\r')
            {
                _hospitis_causam_scribere(causa, capacitas_causae,
                    "responsum nudum cum textu", hospitis, &sh[k]);
                redde NIHIL;
            }
        }
    }

    /* textus ante sectionem primam ex communi */
    {
        i32 praefatio = numerus_communis
            > ZEPHYRUM ? sc[ZEPHYRUM].blocus_i
            : mensura_communis;

        memcpy(effusio, commune, (memoriae_index)praefatio);
        longitudo = praefatio;
    }
    per (i = ZEPHYRUM; i < numerus_communis; i++)
    {
        SectioHospitis* r = NIHIL;

        per (k = ZEPHYRUM; k < numerus_hospitis; k++)
        {
            si (   sh[k].occurrentia == sc[i].occurrentia
                && _hospitis_tituli_pares(commune, &sc[i], hospitis,
                &sh[k]))
            {
                r = &sh[k];
                frange;
            }
        }
        si (r == NIHIL)
        {
            _hospitis_causam_scribere(causa, capacitas_causae,
                "sectio sine responso", commune, &sc[i]);
            redde NIHIL;
        }
        si (r->propria)
        {
            /* 'propria' dicit: textus communis hanc sectionem NON
             * habet. Mendacium est, non responsum. */
            _hospitis_causam_scribere(causa, capacitas_causae,
                "responsum proprium cum sectione communi", hospitis,
                r);
            redde NIHIL;
        }
        r->consumpta = VERUM;
        si (r->abest)
        {
            perge;
        }
        si (r->eadem || r->nondum)
        {
            i32 n = sc[i].blocus_f - sc[i].blocus_i;

            memcpy(effusio + longitudo, commune + sc[i].blocus_i,
                (memoriae_index)n);
            longitudo = longitudo + n;
            si (r->nondum)
            {
                numerata++;
            }
        }
        alioquin
        {
            i32 n = r->blocus_f - r->blocus_i;

            memcpy(effusio + longitudo, hospitis + r->blocus_i,
                (memoriae_index)n);
            longitudo = longitudo + n;
        }
    }
    /* sectiones PROPRIAE hospitis (capita quae hospes solus habet):
     * post omnes communes, ordine supplementi */
    per (k = ZEPHYRUM; k < numerus_hospitis; k++)
    {
        si (sh[k].consumpta)
        {
            perge;
        }
        si (!sh[k].propria)
        {
            _hospitis_causam_scribere(causa, capacitas_causae,
                "responsum sine sectione", hospitis, &sh[k]);
            redde NIHIL;
        }
        si (!sh[k].abest)
        {
            i32 n = sh[k].blocus_f - sh[k].blocus_i;

            memcpy(effusio + longitudo, hospitis + sh[k].blocus_i,
                (memoriae_index)n);
            longitudo = longitudo + n;
        }
    }

    /* SIGNUM ABSENTIAE: tituli sectionum quas hospes 'abest' dicit,
     * in fine textus, ut consumptor caput absens NOMINARE possit
     * (sectio ipsa omissa nihil de se relinquit). Sine absentibus
     * nihil additur - textus octetim ut olim. */
    {
        b32 apertum = FALSUM;

        per (k = ZEPHYRUM; k < numerus_hospitis; k++)
        {
            constans character* aperiens =
                "\n/* <absentia capita=\"";

            si (!sh[k].abest || sh[k].titulus_m == ZEPHYRUM)
            {
                perge;
            }
            si (!apertum)
            {
                i32 n = (i32)strlen(aperiens);

                memcpy(effusio + longitudo, aperiens,
                    (memoriae_index)n);
                longitudo  = longitudo + n;
                apertum    = VERUM;
            }
            alioquin
            {
                effusio[longitudo++] = ',';
            }
            memcpy(effusio + longitudo, hospitis + sh[k].titulus_i,
                (memoriae_index)sh[k].titulus_m);
            longitudo = longitudo + sh[k].titulus_m;
        }
        si (apertum)
        {
            constans character* claudens  = "\"/> */\n";
                           i32  n         = (i32)strlen(claudens);

            memcpy(effusio + longitudo, claudens, (memoriae_index)n);
            longitudo = longitudo + n;
        }
    }
    effusio[longitudo] = '\0';
    si (mensura_out != NIHIL)
    {
        *mensura_out = longitudo;
    }
    si (nondum != NIHIL)
    {
        *nondum = numerata;
    }
    redde effusio;
}
