/* vicus_applicatio.c - compositio communis hospitis (T4) */

#include "vicus_applicatio.h"
#include "pictor_applicatio.h"
#include "scriba_applicatio.h"
#include "terminale.h"
#include "kalendarium.h"
#include "conspectus_dies.h"
#include "calendarium_liturgicum.h"
#include "nomenclator.h"
#include "iussum.h"
#include "admonitiones_visus.h"
#include "admonitiones_volantes.h"
#include "colloquia_visus.h"
#include "sancti_visus.h"
#include "lector.h"
#include "navigator.h"
#include "navigator_bibliotheca.h"
#include "negotia.h"
#include "negotia_visus.h"
#include "lectiones.h"
#include "indagatio.h"
#include "indagatio_genera.h"
#include "chronica_fontes.h"
#include "chronica.h"
#include "indagatio_visus.h"
#include "multiplexor.h"
#include "fenestra_tempus.h"
#include "praeconium.h"
#include "aetherophonum.h"
#include "antiphonale.h"
#include "statuae.h"
#include "mundus_latus.h"
#include "scaena_latus.h"
#include "psalterium.h"
#include "filum.h"
#include "specula.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* dispositio ordinaria (vicus-latera decisio IX, Franus 2026-10-08):
 * decem tabulae - I scriba | terminale, II scriba | pictor, III-X
 * scriba | scriba */
#define TABULA_ORDINARIA(id, dextrum)                               \
    "<tabula id=\"" id "\" focus=\"sinistrum\">"                    \
    "<latus genus=\"scriba\"/>"                                     \
    "<acervus><latus genus=\"" dextrum "\"/></acervus></tabula>"

#define INDEX_ORDINARIUS                                            \
    "<tabulae activa=\"1\">"                                        \
    TABULA_ORDINARIA("1", "terminale")                              \
    TABULA_ORDINARIA("2", "pictor")                                 \
    TABULA_ORDINARIA("3", "scriba")                                 \
    TABULA_ORDINARIA("4", "scriba")                                 \
    TABULA_ORDINARIA("5", "scriba")                                 \
    TABULA_ORDINARIA("6", "scriba")                                 \
    TABULA_ORDINARIA("7", "scriba")                                 \
    TABULA_ORDINARIA("8", "scriba")                                 \
    TABULA_ORDINARIA("9", "scriba")                                 \
    TABULA_ORDINARIA("10", "scriba")                                \
    "</tabulae>"


/* ==================================================
 * Genera (VicusMontator, VicusDescriptor)
 * ================================================== */

/* S2b/S3b: contextus generis scribae - liber paginarum et iussa,
 * communia omnibus visibus */
nomen structura {
        ScribaLiber* liber;
    IussumRegistrum* iussa;
    /* comites P2: libri comites aperti (praefixum -> ScribaLiber*) */
      TabulaDispersa* libri;
    /* lector L5: comites pigri (praefixum -> ComesPendens*) */
      TabulaDispersa* pendentes;
             Piscina* piscina;
 InternamentumChorda* intern;
             Volumen* volumen;
                 i32  latitudo;
                 i32  altitudo;
    /* status-plan S6b: systemata repositorii vici, communia cum
     * contextu pictoris (S7b: vicus_aperire ea creat) */
    StatusSystemata* systemata;
    /* porta textus (registrum -> clipboard systematis); NIHIL nulla */
                 b32 (*porta_textus)(vacuum* ctx, chorda textus);
              vacuum* porta_textus_ctx;
} ContextusScribae;

/* lector L5: comes piger - nota (titulus, semita ultima) servatur donec
 * liber nascitur (scriptura prima), tum scribitur */
nomen structura {
    ContextusScribae* cs;
              chorda  praefixum;
              chorda  titulus;
              chorda  semita;
} ComesPendens;

/* porta textus per contextum (posita etiam post montationem) */
interior b32
textum_scribae_exportare (
     vacuum* ctx,
     chorda  textus)
{
    ContextusScribae* cs;

    cs = (ContextusScribae*)ctx;
    redde cs && cs->porta_textus
        && cs->porta_textus(cs->porta_textus_ctx, textus);
}

/* S3b: '$dies' -> dies hodiernus "MM/DD/YYYY" (forma concha vetus;
 * consumens, ut prunifex). S3b-2: '$dies(N)' = N dies ab hodie
 * (signatus: -1 heri, 7 hebdomas post); mktime menses et annos
 * normat. Argumentum non numerus aut plura: error. */
interior b32
dies_iussum (
    constans Iussum* iussum,
             vacuum* ctx,
            Piscina* piscina,
     IussumEffectus* effectus)
{
          time_t nunc;
    structura tm* tm;
    structura tm  dies;
             s32 gradus;
       character textus[XXXII];

    (vacuum)ctx;
    gradus = ZEPHYRUM;
    si (iussum->numerus_argumentorum > I)
    {
        effectus->error = chorda_ex_literis("dies: unum argumentum",
            piscina);
        redde VERUM;
    }
    si (   iussum->numerus_argumentorum == I
        && !chorda_ut_s32(iussum->argumenta[ZEPHYRUM], &gradus))
    {
        effectus->error = chorda_concatenare(chorda_ex_literis(
            "dies: numerus dierum non intellegitur: ", piscina),
            iussum->argumenta[ZEPHYRUM], piscina);
        redde VERUM;
    }
    nunc  = time(NIHIL);
    tm    = localtime(&nunc);
    si (!tm)
    {
        redde FALSUM;
    }
    dies           = *tm;
    dies.tm_mday   += gradus;
    dies.tm_isdst  = -I;
    si (mktime(&dies) == (time_t)-I)
    {
        redde FALSUM;
    }
    sprintf(textus, "%02d/%02d/%04d", dies.tm_mon + I, dies.tm_mday,
        dies.tm_year + MCM);
    effectus->textus = chorda_ex_literis(textus, piscina);
    redde VERUM;
}


/* ==================================================
 * $question<>...</> (Franus 2026-10-13): quaestio ad exemplar per
 * portam (applicatio fenestrae: vates); responsum in lineas albas
 * finales paginae, numquam ultra
 * ================================================== */

#define QUAESTIO_EXEMPLAR_NOMEN "claude-opus-5-5"
#define QUAESTIO_INITIUM        "<answer>"
#define QUAESTIO_FINIS          "</>"

nomen structura {
    VicusPortaQuaestionis porta;
                      b32 posita;   /* porta data (fenestra) */
} ContextusQuaestionis;

#define QUAESTIO_MARGO II   /* columnae vacuae utrimque (Franus) */

/* status dispositionis: exitus (NIHIL = numerare solum) */
nomen structura {
        i8* exitus;
       s32  o;
       s32  columna;
       s32  lineae;
       b32  nuda;      /* linea sine octeto adhuc (margo nondum) */
       s32  margo;
} Dispositio;

interior vacuum
dispositionem_scribere (
    Dispositio* d,
   constans i8* datum,
           s32  n)
{
    si (d->nuda && n > ZEPHYRUM)
    {
        s32 k;
        per (k = ZEPHYRUM; k < d->margo; k++)
        {
            si (d->exitus)
            {
                d->exitus[d->o] = (i8)' ';
            }
            d->o++;
        }
        d->columna  = d->margo;
        d->nuda     = FALSUM;
    }
    si (d->exitus && n > ZEPHYRUM)
    {
        memcpy(d->exitus + d->o, datum, (memoriae_index)n);
    }
    d->o        += n;
    d->columna  += n;
}

interior vacuum
dispositionis_linea_nova (
    Dispositio* d)
{
    si (d->exitus)
    {
        d->exitus[d->o] = (i8)'\n';
    }
    d->o++;
    d->lineae++;
    d->columna  = ZEPHYRUM;
    d->nuda     = VERUM;
}

/* marca lineae logicae post indentationem: "- " "* " "+ " "> " "# " aut
 * "N. " "N) "; redde longitudinem (0 = nulla) */
interior s32
marca_longitudo (
    constans i8* t,
            s32  n)
{
    s32 k = ZEPHYRUM;

    si (   n >= II && t[I] == (i8)' '
        && (t[0] == (i8)'-' || t[0] == (i8)'*' || t[0] == (i8)'+'
            || t[0] == (i8)'>' || t[0] == (i8)'#'))
    {
        redde II;
    }
    dum (k < n && k < IX && t[k] >= (i8)'0' && t[k] <= (i8)'9')
    {
        k++;
    }
    si (   k > ZEPHYRUM && k + I < n
        && (t[k] == (i8)'.' || t[k] == (i8)')') && t[k + I] == (i8)' ')
    {
        redde k + II;
    }
    redde ZEPHYRUM;
}

/* lineae logicae (quaestio.h: '\t' ducens = verbatim; aliter indentatio
 * + marca + verba refluenda; linea vacua = separatio) in lineas paginae
 * latitudinis W cum margine QUAESTIO_MARGO utrimque: "<answer>" ante
 * primam, "</>" post ultimam; textus refluit cum indentatione pendente
 * post marcam, verbatim numquam refluit (longior frangitur). ellipsis:
 * "..." post textum. Redde numerum linearum; exitus (si datus) eas '\n'
 * iunctas accipit */
interior s32
responsum_disponere (
    constans i8* t,
            s32  n,
            s32  w,
            b32  ellipsis,
             i8* exitus,
            s32* longitudo)
{
    Dispositio d;
           s32 dextra;
           s32 i              = ZEPHYRUM;
           b32 sola_marca     = VERUM;   /* linea prima: "<answer>" solum */
           b32 vacua_pendens  = FALSUM;

    d.exitus   = exitus;
    d.o        = ZEPHYRUM;
    d.columna  = ZEPHYRUM;
    d.lineae   = I;
    d.nuda     = VERUM;
    d.margo = (w - II * QUAESTIO_MARGO
        >= XX) ? QUAESTIO_MARGO : ZEPHYRUM;
    dextra = w - d.margo;
    dispositionem_scribere(&d, (constans i8*)QUAESTIO_INITIUM,
        (s32)strlen(QUAESTIO_INITIUM));
    dum (i < n)
    {
        s32 f = i;
        s32 k;
        s32 m;

        dum (f < n && t[f] != (i8)'\n')
        {
            f++;
        }
        si (f == i)
        {
            vacua_pendens  = !sola_marca;
            i              = f + I;
            perge;
        }
        si (!sola_marca || t[i] == (i8)'\t')
        {
            dispositionis_linea_nova(&d);
            si (vacua_pendens)
            {
                dispositionis_linea_nova(&d);
            }
        }
        sola_marca     = FALSUM;
        vacua_pendens  = FALSUM;
        si (t[i] == (i8)'\t')
        {
            /* verbatim: frusta latitudinis interioris */
            s32 a      = i + I;
            s32 latus  = dextra - d.margo;
            b32 prima  = VERUM;
            dum (prima || a < f)
            {
                s32 q = f - a < latus ? f - a : latus;
                si (!prima)
                {
                    dispositionis_linea_nova(&d);
                }
                dispositionem_scribere(&d, t + a, q);
                a      += q;
                prima  = FALSUM;
            }
            i = f + I;
            perge;
        }
        /* textus: indentatio + marca, deinde verba */
        k = ZEPHYRUM;
        dum (i + k < f && t[i + k] == (i8)' ')
        {
            k++;
        }
        m = marca_longitudo(t + i + k, f - i - k);
        dispositionem_scribere(&d, t + i, k + m);
        {
            s32 pendens  = k + m;
            s32 a        = i + k + m;
            b32 initium  = VERUM;   /* nullum verbum adhuc post marcam */

            dum (a < f)
            {
                s32 b;
                si (t[a] == (i8)' ')
                {
                    a++;
                    perge;
                }
                b = a;
                dum (b < f && t[b] != (i8)' ')
                {
                    b++;
                }
                dum (a < b)
                {
                    s32 spatium  = initium ? ZEPHYRUM : I;
                    s32 locus    = dextra - d.columna - spatium;
                    s32 q        = b - a;
                    si (   q > locus && (q <= dextra - d.margo - pendens
                        || locus <= ZEPHYRUM))
                    {
                        s32 r;
                        dispositionis_linea_nova(&d);
                        per (r = ZEPHYRUM; r < pendens; r++)
                        {
                            dispositionem_scribere(&d,
                                (constans i8*)" ", I);
                        }
                        si (pendens == ZEPHYRUM)
                        {
                            dispositionem_scribere(&d, (constans i8*)"",
                                ZEPHYRUM);
                        }
                        spatium = ZEPHYRUM;
                        locus = dextra - (d.nuda ? d.margo : d.columna);
                    }
                    si (q > locus)
                    {
                        q = locus;   /* verbum longius quam linea */
                    }
                    si (spatium)
                    {
                        dispositionem_scribere(&d, (constans i8*)" ",
                            I);
                    }
                    dispositionem_scribere(&d, t + a, q);
                    a        += q;
                    initium  = FALSUM;
                }
            }
        }
        i = f + I;
    }
    si (ellipsis)
    {
        si (d.columna + III > dextra)
        {
            dispositionis_linea_nova(&d);
        }
        dispositionem_scribere(&d, (constans i8*)"...", III);
    }
    si (d.nuda || d.columna + (s32)strlen(QUAESTIO_FINIS) > dextra)
    {
        dispositionis_linea_nova(&d);
    }
    dispositionem_scribere(&d, (constans i8*)QUAESTIO_FINIS,
        (s32)strlen(QUAESTIO_FINIS));
    *longitudo = d.o;
    redde d.lineae;
}

/* responsum in L lineas: totum si capit; aliter praefixum longissimum
 * quod ad finem lineae logicae aut sententiae ('.', '!', '?') desinit;
 * aliter ad verbum cum "..." */
interior chorda
responsum_aptare (
    chorda  textus,
       s32  w,
       s32  l,
   Piscina* piscina)
{
    chorda  c;
        i8* q;
       s32  n;
       s32  k;

    q = (i8*)piscina_allocare(piscina,
        (memoriae_index)((s32)textus.mensura
        * II + w * IV + LXIV));
    c.datum = q;
    si (responsum_disponere(textus.datum, (s32)textus.mensura, w,
        FALSUM,
            NIHIL, &n) <= l)
    {
        (vacuum)responsum_disponere(textus.datum, (s32)textus.mensura,
            w,
            FALSUM, q, &n);
        c.mensura = (i32)n;
        redde c;
    }
    per (k = (s32)textus.mensura - I; k > ZEPHYRUM; k--)
    {
         i8 x          = textus.datum[k];
        s32 longitudo  = -I;
        si (x == (i8)'\n')
        {
            longitudo = k;
        }
        alioquin si (   (x == (i8)'.' || x == (i8)'!' || x == (i8)'?')
                     && (k + I == (s32)textus.mensura
                         || textus.datum[k + I] == (i8)' '
                         || textus.datum[k + I] == (i8)'\n'))
        {
            longitudo = k + I;
        }
        si (   longitudo > ZEPHYRUM
            && responsum_disponere(textus.datum, longitudo, w, FALSUM,
            NIHIL,
                   &n) <= l)
        {
            (vacuum)responsum_disponere(textus.datum, longitudo, w,
                FALSUM, q,
                &n);
            c.mensura = (i32)n;
            redde c;
        }
    }
    per (k = (s32)textus.mensura - I; k > ZEPHYRUM; k--)
    {
        si (   (textus.datum[k] == (i8)' '
            || textus.datum[k] == (i8)'\n')
            && responsum_disponere(textus.datum, k, w, VERUM, NIHIL, &n)
                <= l)
        {
            (vacuum)responsum_disponere(textus.datum, k, w, VERUM, q,
                &n);
            c.mensura = (i32)n;
            redde c;
        }
    }
    (vacuum)responsum_disponere(textus.datum, ZEPHYRUM, w, VERUM, q,
        &n);
    c.mensura = (i32)n;
    redde c;
}

chorda
vicus_quaestio_disponere (
      chorda  planatum,
         s32  w,
         s32  l,
     Piscina* piscina)
{
    redde chorda_concatenare(chorda_ex_literis("\n", piscina),
        responsum_aptare(planatum, w, l, piscina), piscina);
}

/* opus $question (quaestio-rivus T8): porta pulsatur, textus planatus
 * disponitur; pagina plena -> porta abrumpitur; piscina propria in fine
 * destruitur (textus redditi in piscina pulsus) */
nomen structura {
               IussumOpus  opus;        /* primum */
    VicusPortaQuaestionis  porta;
                   vacuum* manubrium;
                  Piscina* piscina;     /* propria */
                   chorda  textus;      /* planatum ultimum */
                      s32  w;
                      s32  l;
} OpusQuaestionis;

interior chorda
quaestionis_nuntius (
     constans character* praefixum,
                 chorda  textus,
                Piscina* piscina)
{
    redde chorda_concatenare(chorda_ex_literis(praefixum, piscina),
        textus, piscina);
}

/* textus + paragraphus ultimus (marca) */
interior chorda
cum_marca (
                chorda  textus,
    constans character* marca,
               Piscina* piscina)
{
    chorda c = chorda_concatenare(chorda_ex_literis("", piscina),
        textus,
        piscina);

    si (c.mensura > ZEPHYRUM)
    {
        c = chorda_concatenare(c, chorda_ex_literis("\n\n", piscina),
            piscina);
    }
    redde chorda_concatenare(c, chorda_ex_literis(marca, piscina),
        piscina);
}

interior vacuum
opus_quaestionis_finire (
    OpusQuaestionis* opera)
{
    Piscina* p = opera->piscina;

    opera->piscina = NIHIL;
    si (p)
    {
        piscina_destruere(p);
    }
}

interior IussumOpusStatus
opus_quaestionis_pulsare (
    IussumOpus* opus,
       Piscina* piscina,
        chorda* textus,
        chorda* nuntius,
           b32* mutatum)
{
           OpusQuaestionis* opera = (OpusQuaestionis*)opus->datum;
    VicusPulsusQuaestionis  p;
                       s32  n;
                    chorda  planatum;
                 character  usus[XCVI];

    p = opera->porta.pulsare(opera->manubrium, opera->piscina);
    si (p.mutatum)
    {
        opera->textus = chorda_concatenare(chorda_ex_literis("",
            opera->piscina), p.textus, opera->piscina);
    }
    planatum = chorda_concatenare(chorda_ex_literis("", piscina),
        opera->textus, piscina);
    si (p.error.mensura > ZEPHYRUM)
    {
        *nuntius = quaestionis_nuntius("question: ", p.error, piscina);
        si (planatum.mensura == ZEPHYRUM)
        {
            opus_quaestionis_finire(opera);
            redde IUSSUM_OPUS_IRRITUM;
        }
        *textus = vicus_quaestio_disponere(cum_marca(planatum,
            chorda_ut_cstr(quaestionis_nuntius("[error: ",
            chorda_concatenare(
            p.error, chorda_ex_literis("]", piscina), piscina),
            piscina),
            piscina), piscina), opera->w, opera->l, piscina);
        opus_quaestionis_finire(opera);
        redde IUSSUM_OPUS_FINITUM;
    }
    si (p.mutatum)
    {
        /* pagina plena: rivus sistitur, praecisio ad finem
         * sententiae */
        si (responsum_disponere(planatum.datum, (s32)planatum.mensura,
                opera->w, FALSUM, NIHIL, &n) > opera->l)
        {
            opera->porta.abrumpere(opera->manubrium);
            *textus = vicus_quaestio_disponere(planatum, opera->w,
                opera->l,
                piscina);
            *nuntius = chorda_ex_literis("question: page full",
                piscina);
            opus_quaestionis_finire(opera);
            redde IUSSUM_OPUS_FINITUM;
        }
        *textus = vicus_quaestio_disponere(planatum, opera->w, opera->l,
            piscina);
        *mutatum = VERUM;
    }
    si (p.finitus)
    {
        si (planatum.mensura == ZEPHYRUM)
        {
            *nuntius = chorda_ex_literis("question: empty answer",
                piscina);
            opus_quaestionis_finire(opera);
            redde IUSSUM_OPUS_IRRITUM;
        }
        sprintf(usus, "question: %ld in, %ld out", (longus)p.input,
            (longus)p.output);
        *textus = vicus_quaestio_disponere(planatum, opera->w, opera->l,
            piscina);
        *nuntius = chorda_ex_literis(usus, piscina);
        opus_quaestionis_finire(opera);
        redde IUSSUM_OPUS_FINITUM;
    }
    redde IUSSUM_OPUS_CURRIT;
}

interior vacuum
opus_quaestionis_abrumpere (
    IussumOpus* opus,
       Piscina* piscina,
        chorda* textus,
        chorda* nuntius)
{
    OpusQuaestionis* opera = (OpusQuaestionis*)opus->datum;
             chorda  planatum;

    opera->porta.abrumpere(opera->manubrium);
    planatum = chorda_concatenare(chorda_ex_literis("", piscina),
        opera->textus, piscina);
    *textus = vicus_quaestio_disponere(cum_marca(planatum,
        "[cancelled]",
        piscina), opera->w, opera->l, piscina);
    *nuntius = chorda_ex_literis("question: cancelled", piscina);
    opus_quaestionis_finire(opera);
}

interior b32
quaestionem_iussum (
    constans Iussum* iussum,
             vacuum* ctx,
            Piscina* piscina,
     IussumEffectus* effectus)
{
    ContextusQuaestionis* cq  = (ContextusQuaestionis*)ctx;
                     s32  w   = iussum->latitudo_tabulae;
                     s32  l   = iussum->lineae_liberae;
                     s32  lineae;
                     s32  latitudo;
                 Piscina* propria;
         OpusQuaestionis* opera;
                  chorda  error;

    si (!iussum->corpus || iussum->numerus_argumentorum != I)
    {
        effectus->error = chorda_ex_literis(
            "question: write $question<>...</>", piscina);
        redde VERUM;
    }
    si (l < I)
    {
        effectus->error = chorda_ex_literis(
            "question: no free lines below", piscina);
        redde VERUM;
    }
    si (!cq || !cq->posita)
    {
        effectus->error = chorda_ex_literis(
            "question: no API port (window app only)", piscina);
        redde VERUM;
    }
    si (!iussum->iterum)
    {
        effectus->differre = VERUM;
        effectus->nuntius = chorda_ex_literis(
            "question: asking " QUAESTIO_EXEMPLAR_NOMEN "...", piscina);
        redde VERUM;
    }
    /* R8: linea "<answer>" non textus; margines non textus */
    lineae    = l - I >= I ? l - I : I;
    latitudo  = w - II * QUAESTIO_MARGO >= XX ? w - II * QUAESTIO_MARGO
                                            : w;
    propria   = piscina_generare_dynamicum("quaestio_opus", LXIV * M);
    opera        = propria ? (OpusQuaestionis*)piscina_allocare(propria,
        magnitudo(OpusQuaestionis)) : NIHIL;
    si (!opera)
    {
        si (propria)
        {
            piscina_destruere(propria);
        }
        effectus->error = chorda_ex_literis("question: out of memory",
            piscina);
        redde VERUM;
    }
    memset(opera, ZEPHYRUM, magnitudo(OpusQuaestionis));
    error.datum    = NIHIL;
    error.mensura  = ZEPHYRUM;
    opera->manubrium  = cq->porta.incipere(cq->porta.ctx,
        iussum->argumenta[ZEPHYRUM], lineae, latitudo, propria, &error);
    si (!opera->manubrium)
    {
        effectus->error = quaestionis_nuntius("question: ",
            chorda_concatenare(chorda_ex_literis("", piscina), error,
            piscina), piscina);
        piscina_destruere(propria);
        redde VERUM;
    }
    opera->porta           = cq->porta;
    opera->piscina         = propria;
    opera->textus          = chorda_ex_literis("", propria);
    opera->w               = w;
    opera->l               = l;
    opera->opus.datum      = opera;
    opera->opus.pulsare    = opus_quaestionis_pulsare;
    opera->opus.abrumpere  = opus_quaestionis_abrumpere;
    effectus->opus         = &opera->opus;
    /* "<answered>" (X) brevius quam "$question<>" (XI): linea numquam
     * crescit, ergo numquam transfluit (Franus 2026-10-14) */
    effectus->caput     = chorda_ex_literis("<answered>", piscina);
    effectus->nuntius   = chorda_ex_literis(
        "question: streaming... (Esc cancels)", piscina);
    redde VERUM;
}

/* S3c: verba aperientia ('$terminale', '$scriba(nomen)',
 * '$pictor(nomen)') - latus in acervo tabulae activae (petitio,
 * pulsu proximo applicata); signum manet (non consumunt) */
nomen structura {
                  Vicus* vicus;
     constans character* genus;
     /* A4: '$agenda' = genus calendarium cum "agenda"; NIHIL =
      * argumentum ab usore */
     constans character* argumentum_fixum;
} ContextusAperiendi;

/* S3e: contextus generis pictoris - memoria picturarum COMMUNIS omnium
 * laterum (documentum unum per spatium: latus quod picturam relinquit
 * et postea redit documentum alterius lateris recens videt, non
 * copiam veterem) */
nomen structura {
    TabulaDispersa* documenta;
    /* L5: porta imaginis (applicatio ponit; NIHIL = nulla) */
      ImagoFructus (*porta)(vacuum* ctx, Piscina* piscina);
            vacuum* porta_ctx;
    /* status-plan S3-S6: systemata repositorii vici, communia cum
     * contextu scribae (S7b: vicus_aperire ea creat) */
    StatusSystemata* systemata;
    /* negotia-paginae T4: organa vici (ContextusOrganorum*) - locus
     * ordinarius picturae bibliothecae; NIHIL = genus solum */
             vacuum* organa;
} ContextusPictoris;

/* L5: porta lateris pictoris - ad portam communem (tempore vocationis
 * lecta: latera ante portam positam montata eam quoque vident) */
interior ImagoFructus
imaginem_capere_communem (
     vacuum* ctx,
    Piscina* piscina)
{
    ContextusPictoris* cp;
         ImagoFructus  f;

    cp = (ContextusPictoris*)ctx;
    si (cp && cp->porta)
    {
        redde cp->porta(cp->porta_ctx, piscina);
    }
    memset(&f, ZEPHYRUM, magnitudo(f));
    redde f;
}

/* S3e: $pictor-next / $pictor-prev */
nomen structura {
                  Vicus* vicus;
                    s32  directio;     /* I next, -I prev */
     constans character* verbum;
} ContextusCycli;

interior b32
nomen_paginae_validum (
    chorda c)
{
          i32 i;
    character x;

    per (i = ZEPHYRUM; i < c.mensura; i++)
    {
        x = (character)c.datum[i];
        si (!(   (x >= 'a' && x <= 'z') || (x >= '0' && x <= '9')
              || x == '_' || x == '-'))
        {
            redde FALSUM;
        }
    }
    redde c.mensura > ZEPHYRUM;
}

interior b32
aperire_iussum (
    constans Iussum* iussum,
             vacuum* ctx,
            Piscina* piscina,
     IussumEffectus* effectus)
{
    constans ContextusAperiendi* ca;
                         chorda  arg;

    ca = (constans ContextusAperiendi*)ctx;
    si (iussum->numerus_argumentorum > I)
    {
        effectus->error = chorda_concatenare(chorda_ex_literis(
            ca->genus, piscina), chorda_ex_literis(": unum argumentum",
            piscina), piscina);
        redde VERUM;
    }
    arg.datum    = NIHIL;
    arg.mensura  = ZEPHYRUM;
    si (iussum->numerus_argumentorum == I)
    {
        arg = iussum->argumenta[ZEPHYRUM];
    }
    si (   arg.mensura > ZEPHYRUM
        && strcmp(ca->genus, "scriba") == ZEPHYRUM
        && !nomen_paginae_validum(arg))
    {
        effectus->error = chorda_concatenare(chorda_ex_literis(
            "scriba: nomen paginae invalidum: ", piscina), arg,
            piscina);
        redde VERUM;
    }
    si (!vicus_acervo_aperire(ca->vicus, ca->genus,
            ca->argumentum_fixum ? ca->argumentum_fixum
            : arg.mensura > ZEPHYRUM ? chorda_ut_cstr(arg, piscina)
                                     : NIHIL))
    {
        effectus->error = chorda_concatenare(chorda_ex_literis(
            ca->genus, piscina), chorda_ex_literis(
            ": aperiri non potest", piscina), piscina);
    }
    redde VERUM;
}

interior b32
aperiens_registrare (
        IussumRegistrum* r,
                  Vicus* v,
     constans character* genus,
                Piscina* piscina)
{
    ContextusAperiendi* ca;

    ca = (ContextusAperiendi*)piscina_allocare(piscina,
        magnitudo(ContextusAperiendi));
    si (!ca)
    {
        redde FALSUM;
    }
    ca->vicus             = v;
    ca->genus             = genus;
    ca->argumentum_fixum  = NIHIL;
    redde iussum_registrare(r, genus, FALSUM, aperire_iussum, ca);
}

/* A4: verbum quod genus cum argumento fixo aperit ('$agenda' =
 * calendarium "agenda") */
interior b32
aperiens_fixum_registrare (
        IussumRegistrum* r,
                  Vicus* v,
     constans character* verbum,
     constans character* genus,
     constans character* argumentum,
                Piscina* piscina)
{
    ContextusAperiendi* ca;

    ca = (ContextusAperiendi*)piscina_allocare(piscina,
        magnitudo(ContextusAperiendi));
    si (!ca)
    {
        redde FALSUM;
    }
    ca->vicus             = v;
    ca->genus             = genus;
    ca->argumentum_fixum  = argumentum;
    redde iussum_registrare(r, verbum, FALSUM, aperire_iussum, ca);
}

/* semitae R3: organa vici (genus -> manifestum infixum cum basi),
 * cache per genus; SemitaOrganum vici et $via */
nomen structura {
                Piscina* piscina;
    InternamentumChorda* intern;
                    Xar* genera;      /* chorda */
                    Xar* organa;      /* constans Organum* */
} ContextusOrganorum;

interior constans Organum*
organa_vici (
     vacuum* ctx,
     chorda  genus)
{
    ContextusOrganorum* co;
      constans Organum* o;
                   i32  i;

    co = (ContextusOrganorum*)ctx;
    si (!co || genus.mensura == ZEPHYRUM)
    {
        redde NIHIL;
    }
    per (i = ZEPHYRUM; i < xar_numerus(co->genera); i++)
    {
        si (chorda_aequalis(*(chorda*)xar_obtinere(co->genera, i),
            genus))
        {
            redde *(constans Organum**)xar_obtinere(co->organa, i);
        }
    }
    o = organum_legere_genus(co->piscina, co->intern, chorda_ut_cstr(
        genus, co->piscina), "vicus");
    si (o)
    {
        *(chorda*)xar_addere(co->genera) = chorda_transcribere(genus,
            co->piscina);
        *(constans Organum**)xar_addere(co->organa) = o;
    }
    redde o;
}

/* genus campos semitae habet? */
interior b32
semitas_accipit (
    constans Organum* o)
{
    i32 i;

    per (i = ZEPHYRUM; o && i < organum_numerus_camporum(o); i++)
    {
        si (organum_campus_index(o, i)->semita != ORGANUM_SEMITA_NULLA)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

nomen structura {
                 Vicus* vicus;
    ContextusOrganorum* organa;
} ContextusViae;

/* semita (URI) in latus generis sui: frons in acervo cum semita
 * (vicus_acervo_mutare - argumentum lateris = URI). Iudicium ante
 * petitionem: genus ignotum, genus sine semitis, semita mala -
 * FALSUM et *vitium (nuntius $via). ($via, porta indagationis D5) */
interior b32
semitam_aperire (
    constans ContextusViae* cv,
                    chorda  uri,
                   Piscina* piscina,
                    chorda* vitium)
{
                    chorda  genus;
                    chorda  causa;
          constans Organum* o;
                       i32  i;

    genus = uri;
    per (i = ZEPHYRUM; i < uri.mensura; i++)
    {
        si (uri.datum[i] == '/' || uri.datum[i] == '?')
        {
            genus.mensura = i;
            frange;
        }
    }
    o = organa_vici(cv->organa, genus);
    si (!o)
    {
        *vitium = chorda_concatenare(chorda_ex_literis(
            "via: genus ignotum: ", piscina), genus, piscina);
        redde FALSUM;
    }
    si (!semitas_accipit(o))
    {
        *vitium = chorda_concatenare(genus, chorda_ex_literis(
            ": semitas nondum accipit", piscina), piscina);
        redde FALSUM;
    }
    si (!semita_ex_uri(organa_vici, cv->organa, uri, piscina,
            cv->organa->intern, &causa))
    {
        *vitium = chorda_concatenare(chorda_ex_literis("via: ",
            piscina), causa, piscina);
        redde FALSUM;
    }
    si (!vicus_acervo_mutare(cv->vicus, chorda_ut_cstr(genus, piscina),
            chorda_ut_cstr(uri, piscina)))
    {
        *vitium = chorda_concatenare(genus, chorda_ex_literis(
            ": aperiri non potest", piscina), piscina);
        redde FALSUM;
    }
    redde VERUM;
}

/* $via(uri): semitam_aperire; vitium = nuntius */
interior b32
via_iussum (
    constans Iussum* iussum,
             vacuum* ctx,
            Piscina* piscina,
     IussumEffectus* effectus)
{
    chorda vitium;

    si (iussum->numerus_argumentorum != I)
    {
        effectus->error =
            chorda_ex_literis("via: unum argumentum (semita)",
            piscina);
        redde VERUM;
    }
    si (!semitam_aperire((constans ContextusViae*)ctx,
            iussum->argumenta[ZEPHYRUM], piscina, &vitium))
    {
        effectus->error = vitium;
    }
    redde VERUM;
}

/* organa vici ponere (historia laterum) et $via registrare; D5:
 * contextus viae in *exitus (porta indagationis) */
interior b32
via_registrare (
        IussumRegistrum*  r,
                  Vicus*  v,
                Piscina*  piscina,
    InternamentumChorda*  intern,
          ContextusViae** exitus)
{
    ContextusOrganorum* co;
         ContextusViae* cv;

    co = (ContextusOrganorum*)piscina_allocare(piscina,
        magnitudo(ContextusOrganorum));
    cv = (ContextusViae*)piscina_allocare(piscina,
        magnitudo(ContextusViae));
    si (!co || !cv)
    {
        redde FALSUM;
    }
    co->piscina  = piscina;
    co->intern   = intern;
    co->genera   = xar_creare(piscina, (i32)magnitudo(chorda));
    co->organa   = xar_creare(piscina, (i32)magnitudo(Organum*));
    cv->vicus    = v;
    cv->organa   = co;
    *exitus      = cv;
    vicus_organa_ponere(v, organa_vici, co);
    redde co->genera && co->organa
        && iussum_registrare(r, "via", FALSUM, via_iussum, cv);
}

/* lector L5: natale libri comitis - nota servata scribitur */
interior b32
comitem_natum_notare (
         vacuum* ctx,
    ScribaLiber* liber)
{
    ComesPendens* cp;

    (vacuum)liber;
    cp = (ComesPendens*)ctx;
    redde scriba_liber_comitem_notare(cp->cs->volumen, cp->cs->intern,
        chorda_ut_cstr(cp->praefixum, cp->cs->piscina), cp->titulus,
        cp->semita, cp->cs->piscina);
}

/* praefixum libri comitis ("comes/...")? */
interior b32
praefixum_comitis (
    chorda praefixum)
{
    redde praefixum.mensura > (i32)strlen("comes/")
        && memcmp(praefixum.datum, "comes/", VI) == ZEPHYRUM;
}

/* comites P2: porta librorum scribae - vacuum: communis; aliter
 * liber in spatio praefixi, semel apertus (TabulaDispersa). L5: libri
 * comitum ("comes/...") PIGRI - nihil scribitur ante scripturam
 * primam */
interior ScribaLiber*
librum_scribae (
     vacuum* ctx,
     chorda  praefixum)
{
    ContextusScribae* cs;
         ScribaLiber* l;
        ComesPendens* cp;
              vacuum* inventum;
              chorda  clavis;

    cs = (ContextusScribae*)ctx;
    si (!cs)
    {
        redde NIHIL;
    }
    si (praefixum.mensura == ZEPHYRUM)
    {
        redde cs->liber;
    }
    si (   cs->libri && tabula_dispersa_invenire(cs->libri, praefixum,
            &inventum))
    {
        redde (ScribaLiber*)inventum;
    }
    clavis  = chorda_transcribere(praefixum, cs->piscina);
    cp      = NIHIL;
    si (praefixum_comitis(clavis) && cs->pendentes)
    {
        cp = (ComesPendens*)piscina_allocare(cs->piscina,
            magnitudo(ComesPendens));
    }
    si (cp)
    {
        memset(cp, ZEPHYRUM, magnitudo(ComesPendens));
        cp->cs         = cs;
        cp->praefixum  = clavis;
        l = scriba_liber_aperire_pigre(cs->piscina, cs->intern,
            cs->volumen, chorda_ut_cstr(clavis, cs->piscina),
            cs->latitudo, cs->altitudo, comitem_natum_notare, cp);
        si (l)
        {
            (vacuum)tabula_dispersa_inserere(cs->pendentes, clavis, cp);
        }
    }
    alioquin
    {
        l = scriba_liber_aperire_in_spatio(cs->piscina, cs->intern,
            cs->volumen, chorda_ut_cstr(clavis, cs->piscina),
            cs->latitudo, cs->altitudo);
    }
    si (l && cs->libri)
    {
        (vacuum)tabula_dispersa_inserere(cs->libri, clavis, l);
    }
    redde l;
}

/* comites P3: facies scribae - liber comes et praefixum currens;
 * P5b: nota comitis (titulus, semita visus) in spatio libri - porta
 * librorum (ContextusScribae) volumen fert, montatio non */
interior b32
comitem_scribae_ponere (
     vacuum* ctx,
     chorda  praefixum,
     chorda  titulus,
     chorda  semita)
{
      ScribaMontatio* m;
    ContextusScribae* cs;
        ComesPendens* cp;
              vacuum* inventum;

    m = (ScribaMontatio*)ctx;
    si (!scriba_comitem_ponere(m, praefixum, titulus))
    {
        redde FALSUM;
    }
    cs = m ? (ContextusScribae*)m->libri_ctx : NIHIL;
    si (!cs || praefixum.mensura == ZEPHYRUM)
    {
        redde VERUM;
    }
    /* L5: comes piger - nota ultima servatur; scribitur in natali (aut
     * statim si liber iam natus) */
    cp = NIHIL;
    si (   cs->pendentes
        && tabula_dispersa_invenire(cs->pendentes, praefixum,
        &inventum))
    {
        cp = (ComesPendens*)inventum;
    }
    si (cp)
    {
        si (!chorda_aequalis(cp->titulus, titulus))
        {
            cp->titulus = chorda_transcribere(titulus, cs->piscina);
        }
        si (!chorda_aequalis(cp->semita, semita))
        {
            cp->semita = chorda_transcribere(semita, cs->piscina);
        }
    }
    si (!cp || scriba_liber_natus(m->liber))
    {
        (vacuum)scriba_liber_comitem_notare(cs->volumen, cs->intern,
            chorda_ut_cstr(praefixum, cs->piscina), titulus, semita,
            cs->piscina);
    }
    redde VERUM;
}

/* comites P5b: Cmd+F in comite = liber ipse (genus comitum, clavis =
 * locus); liber domus: semita manifesti (indagatio?genus=liber) */
interior chorda
iter_scribae (
                 vacuum* ctx,
     constans character* titulus,
                Piscina* piscina)
{
    ScribaMontatio* m;
            chorda  pr;

    m   = (ScribaMontatio*)ctx;
    pr  = (m && m->liber) ? scriba_liber_praefixum(m->liber)
                          : chorda_ex_literis("", piscina);
    si (   strcmp(titulus, "quaestio")    != ZEPHYRUM
        || pr.mensura                     <= (i32)strlen("comes/")
        || memcmp(pr.datum, "comes/", VI) != ZEPHYRUM)
    {
        redde chorda_ex_literis("", piscina);
    }
    pr.datum    += VI;
    pr.mensura  -= VI;
    redde chorda_concatenare(chorda_ex_literis(
        "indagatio?genus=comites&clavis=", piscina), pr, piscina);
}

interior chorda
comitem_scribae_currentem (
     vacuum* ctx,
    Piscina* piscina)
{
    ScribaMontatio* m;

    m = (ScribaMontatio*)ctx;
    redde (m && m->liber)
        ? chorda_transcribere(scriba_liber_praefixum(m->liber), piscina)
        : chorda_ex_literis("", piscina);
}

interior b32
scribam_montare (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
    ContextusScribae* cs;
      ScribaMontatio* m;

    /* S2b/S3b: ctx = contextus communis (aedificare) */
    cs  = (ContextusScribae*)ctx;
    m   = (ScribaMontatio*)sedes;
    /* S3c: '$scriba(nomen)' - pagina nominata (condita si deest) est
     * pagina PRIMA visus; visus iam servatus (reapertura, navigatio)
     * suam servat */
    si (argumentum && cs->liber)
    {
        chorda visus;
           b32 inventum;

        visus = chorda_concatenare(chorda_ex_literis("scriba/visus/",
            piscina), chorda_ex_literis(id, piscina), piscina);
        (vacuum)volumen_plagulam_promere(volumen, visus, piscina,
            &inventum);
        si (!inventum)
        {
            si (!scriba_liber_paginam_condere(cs->liber,
                    chorda_ex_literis(argumentum, piscina)))
            {
                redde FALSUM;
            }
            (vacuum)volumen_plagulam_condere(volumen, visus,
                chorda_ex_literis(argumentum, piscina), "scriba:visus");
        }
    }
    si (!scriba_montare(m, piscina, intern, volumen, repo, id,
            latitudo, altitudo, cs->liber, cs->systemata))
    {
        redde FALSUM;
    }
    m->actiones_ctx.iussa = cs->iussa;
    /* comites P2: libri comites per portam */
    scriba_libros_ponere(m, librum_scribae, cs);
    /* S7b: registrum vim unum applicationis - radix hospitis */
    m->actiones_ctx.ramus_capsae = insula_ramus_radix(repo);
    /* registrum scriptum -> clipboard systematis (porta applicationis) */
    m->actiones_ctx.textum_exportare  = textum_scribae_exportare;
    m->actiones_ctx.exportare_ctx     = cs;
    redde VERUM;
}

/* focus advenit (S2b): visus stalus PRIMUM reficitur - aliter clavis
 * prima super folium vetus scriberet et mutationem alterius visus
 * reverteret; deinde gestus */
interior vacuum
scribae_gestum (
     Motus* motus,
    vacuum* ctx)
{
    ScribaMontatio* m;

    m = (ScribaMontatio*)ctx;
    (vacuum)scriba_reficere(m);
    scriba_gestum_ponere(motus, &m->actiones_ctx);
}

/* pulsus (S2b): visus stalus reficitur (pagina ab alio visu mutata) */
interior VicusPulsus
scribam_pulsare (
    vacuum* ctx)
{
    VicusPulsus p;

    p.mutatum = scriba_reficere((ScribaMontatio*)ctx);
    p.finitus = FALSUM;
    redde p;
}

/* quies T6: pulsus crebri solum dum opus aut iussum dilatum pendet */
#define MORA_OCCUPATA  XVI

interior Mora
scribam_morari (
    vacuum* ctx)
{
    redde scriba_occupata((constans ScribaMontatio*)ctx) ? MORA_OCCUPATA
                                                         : -I;
}

/* ictus primus (Franus): ictus qui latus scribae focat iussum sub se
 * statim currit - ut si latus iam focatum esset. Pagina in spatio
 * lateris quaeritur (arbor composita); ictus extra iussum focat
 * solum */
interior b32
scribae_ictus_primus (
                 vacuum* ctx,
     InsulaRepositorium* repo,
                  Motus* motus,
              Componens* arbor,
       constans Eventus* ev)
{
    ScribaMontatio* m;
         Componens* pagina;
           Punctum  p;
            chorda  prior;
               b32  actum;

    m = (ScribaMontatio*)ctx;
    si (   !m || !arbor || ev->genus != EVENTUS_MUS_DEPRESSUS
        || ev->datum.mus.botton != MUS_SINISTER)
    {
        redde FALSUM;
    }
    pagina = componens_invenire_in_spatio(arbor, m->ramus.via,
        chorda_ex_literis("pagina", m->actiones_ctx.doc->piscina));
    p.x = ev->datum.mus.x;
    p.y = ev->datum.mus.y;
    si (   !pagina
        || !scriba_iussum_ad_punctum(&m->actiones_ctx, pagina, p))
    {
        redde FALSUM;
    }
    /* scriptor = actio paginae: domini status scribae (cursor, modus,
     * nuntius) 'pagina.clavis' solum admittunt - intra tractatorem
     * radicis vici scriptor alius est et scripturae tacite
     * recusarentur */
    prior = repo->scriptor;
    insula_scriptorem_ponere(repo, chorda_ex_literis("pagina.clavis",
        m->actiones_ctx.doc->piscina));
    actum = scriba_pagina_clavis(repo, motus, NIHIL, pagina, ev,
        &m->actiones_ctx);
    insula_scriptorem_ponere(repo, prior);
    redde actum;
}

interior vacuum
scribam_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    ScribaMontatio* m;

    m                    = (ScribaMontatio*)montatio;
    f->actiones          = m->actiones;
    f->figurae           = m->figurae;
    f->componere         = scriba_componere;
    f->componere_ctx     = &m->compositio;
    f->gestum_ponere     = scribae_gestum;
    f->gestum_ctx        = m;
    f->pulsare           = scribam_pulsare;
    f->pulsare_ctx       = m;
    f->mora              = scribam_morari;
    f->ictus_primus      = scribae_ictus_primus;
    f->ictus_primus_ctx  = m;
    /* D5 S3c: pagina = semita (scriba/<pagina>) - historia lateris,
     * $via, restitutio */
    f->ramus               = &m->ramus;
    f->semitam_secuta      = scriba_semitam_secuta;
    f->semitam_secuta_ctx  = m;
    /* comites P3: liber comes (Cmd+T, sequela) */
    f->comitem_ponere      = comitem_scribae_ponere;
    f->comitem_ponere_ctx  = m;
    f->comes_currens       = comitem_scribae_currentem;
    f->comes_currens_ctx   = m;
    /* comites P3b: liber quisque historiam suam habet */
    f->historiae_ambitus      = comitem_scribae_currentem;
    f->historiae_ambitus_ctx  = m;
    /* comites P5b: Cmd+F in comite = liber ipse */
    f->iter_semita      = iter_scribae;
    f->iter_semita_ctx  = m;
}

/* comites P1: tituli locorum laterum sine titulo proprio */
interior chorda
titulus_quaestionis (
     vacuum* ctx,
    Piscina* piscina)
{
    (vacuum)ctx;
    redde chorda_ex_literis("Search", piscina);
}

interior chorda
titulus_admonitionum (
     vacuum* ctx,
    Piscina* piscina)
{
    (vacuum)ctx;
    redde chorda_ex_literis("Notifications", piscina);
}

interior chorda
titulus_colloquiorum (
     vacuum* ctx,
    Piscina* piscina)
{
    (vacuum)ctx;
    redde chorda_ex_literis("Sessions", piscina);
}

/* negotia-paginae T4: latus pictoris in vico - montatio prima
 * (latus ut PictorMontatio legitur), contextus generis pro loco */
nomen structura {
       PictorMontatio  m;
    ContextusPictoris* cp;
} LatusPictoris;

/* T4: id paginae negotii ex pictura "negotia/<id>"; FALSUM aliter */
interior b32
pagina_picturae (
    constans PictorMontatio* m,
                     chorda* id)
{
    chorda* a;

    a = insula_ramus_attributum(&m->ramus, "pictura");
    si (   !a || a->mensura <= VIII
        || memcmp(a->datum, "negotia/", VIII) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    id->datum    = a->datum + VIII;
    id->mensura  = a->mensura - VIII;
    redde VERUM;
}

/* pictura lateris (campus 'pictura'); T4: pagina negotii -> "Mood
 * board · <id VI>" */
interior chorda
titulus_picturae (
     vacuum* ctx,
    Piscina* piscina)
{
     chorda* a;
     chorda  id;

    si (pagina_picturae((PictorMontatio*)ctx, &id))
    {
        si (id.mensura > VI)
        {
            id.datum    += id.mensura - VI;
            id.mensura  = VI;
        }
        redde chorda_concatenare(chorda_ex_literis("Mood board \302\267 ",
            piscina), id, piscina);
    }
    a = insula_ramus_attributum(&((PictorMontatio*)ctx)->ramus,
        "pictura");
    redde a ? chorda_transcribere(*a, piscina)
            : chorda_ex_literis("Picture", piscina);
}

/* comites (facies.locus): T4 pagina negotii -> "negotia/pagina/<id
 * plenum>" (liber paginae, ut adumbratio); aliter locus semitae
 * ordinarius */
interior chorda
locus_picturae (
     vacuum* ctx,
    Piscina* piscina)
{
    LatusPictoris* lp;
           chorda  id;

    lp = (LatusPictoris*)ctx;
    si (pagina_picturae(&lp->m, &id))
    {
        redde chorda_concatenare(chorda_ex_literis("negotia/pagina/",
            piscina), id, piscina);
    }
    si (lp->cp && lp->cp->organa)
    {
        redde semita_locus(organa_vici, lp->cp->organa, &lp->m.ramus,
            "pictor", piscina);
    }
    redde chorda_ex_literis("pictor", piscina);
}

interior b32
pictorem_montare (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
     PictorMontatio* m;
  ContextusPictoris* cp;
             vacuum* valor;
             chorda  clavis;

    m                            = (PictorMontatio*)sedes;
    cp                           = (ContextusPictoris*)ctx;
    ((LatusPictoris*)sedes)->cp  = cp;
    si (!pictor_montare(m, piscina, intern, volumen, repo, id,
            latitudo, altitudo, cp ? cp->systemata : NIHIL))
    {
        redde FALSUM;
    }
    /* L5: porta imaginis communis */
    m->actiones_ctx.imago_capere  = imaginem_capere_communem;
    m->actiones_ctx.imago_ctx     = cp;
    /* S3e: memoria communis - documentum spatii huius, si iam
     * apertum, idem fit */
    si (cp && cp->documenta && id && id[ZEPHYRUM])
    {
        clavis  = chorda_ex_literis(id, piscina);
        valor   = NIHIL;
        si (tabula_dispersa_invenire(cp->documenta, clavis, &valor))
        {
            m->documenta = cp->documenta;
            (vacuum)pictor_picturam_ponere(m, id);
        }
        alioquin
        {
            (vacuum)tabula_dispersa_inserere(cp->documenta, clavis,
                m->doc);
            m->documenta = cp->documenta;
        }
    }
    /* S3e: argumentum (semita aut picturam bibliothecae nominans)
     * ostenditur; aliter (S3c, identitas sola) pictura lateris ipsius;
     * semitae R4c: montatio non condit */
    si (argumentum && argumentum[ZEPHYRUM])
    {
        (vacuum)pictor_argumentum_ponere(m, argumentum, FALSUM);
    }
    redde VERUM;
}

/* S3e: facies.argumentum_ponere pictoris */
interior b32
pictoris_argumentum_ponere (
                 vacuum* ctx,
     constans character* argumentum)
{
    /* S3f: pictura ignota ($pictor-new) conditur */
    redde pictor_argumentum_ponere((PictorMontatio*)ctx, argumentum,
        VERUM);
}

interior vacuum
pictorem_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    PictorMontatio* m;

    m                         = (PictorMontatio*)montatio;
    f->actiones               = m->actiones;
    f->figurae                = m->figurae;
    f->componere              = pictor_componere;
    f->componere_ctx          = &m->compositio;
    f->fons                   = pictor_imago_fons;
    f->fons_ctx               = &m->figurae_ctx;
    f->argumentum_ponere      = pictoris_argumentum_ponere;
    f->argumentum_ponere_ctx  = m;
    /* semitae R4c: historia lateris et $via; documentum campum
     * pictura sequitur post semitam a vico applicatam */
    f->ramus               = &m->ramus;
    f->semitam_secuta      = pictor_semitam_secuta;
    f->semitam_secuta_ctx  = m;
    /* comites P1: titulus loci = pictura; T4: locus paginae negotii */
    f->locus_titulus      = titulus_picturae;
    f->locus_titulus_ctx  = montatio;
    f->locus              = locus_picturae;
    f->locus_ctx          = montatio;
}

/* S3e: pictura lateris pictoris: semitae R4c - campus pictura (verus
 * etiam post historiam); aliter argumentum si picturam bibliothecae
 * nominat, aliter id lateris */
interior chorda
pictura_lateris (
       constans VicusLatus* l,
              constans Xar* bibliotheca)
{
     chorda* pictura;
        i32  i;

    pictura = l->montata ? insula_ramus_attributum(
        &((constans PictorMontatio*)l->montatio)->ramus, "pictura")
        : NIHIL;
    si (pictura && pictura->mensura > ZEPHYRUM)
    {
        redde *pictura;
    }

    per (i = ZEPHYRUM; !chorda_vacua(l->argumentum)
                       && i < xar_numerus(bibliotheca); i++)
    {
        si (chorda_aequalis(*(chorda*)xar_obtinere(bibliotheca, i),
            l->argumentum))
        {
            redde l->argumentum;
        }
    }
    redde l->id;
}

/* S3e: $pictor-next / $pictor-prev (Franus): frons pictoris tabulae
 * activae picturam proximam bibliothecae (ordine viae, circulo)
 * ostendit - etiam in latere alio ostensam (documentum unum, memoria
 * communis: latera plura tuta; Franus regulam praeteritionis
 * removit). Nullus pictor in acervo: latus novum. PETITIO. */
interior b32
cyclus_iussum (
    constans Iussum* iussum,
             vacuum* ctx,
            Piscina* piscina,
     IussumEffectus* effectus)
{
    constans ContextusCycli* cc;
                VicusTabula* t;
                 VicusLatus* l;
                 VicusLatus* frons;
                        Xar* bibliotheca;
                     chorda  currens;
                     chorda  pictura;
                        s32  n;
                        s32  initium;
                        s32  k;
                        s32  index;
                        i32  i;

    cc = (constans ContextusCycli*)ctx;
    si (iussum->numerus_argumentorum > ZEPHYRUM)
    {
        effectus->error =
            chorda_concatenare(chorda_ex_literis(cc->verbum,
            piscina), chorda_ex_literis(": nulla argumenta", piscina),
            piscina);
        redde VERUM;
    }
    bibliotheca  = pictor_documenta_enumerare(cc->vicus->volumen,
        piscina);
    t      = vicus_activa(cc->vicus);
    frons  = NIHIL;
    per (i = ZEPHYRUM; t && i < xar_numerus(t->acervus); i++)
    {
        l = (VicusLatus*)xar_obtinere(t->acervus, i);
        si (chorda_aequalis_literis(l->genus, "pictor"))
        {
            frons = l;
        }
    }
    currens.datum    = NIHIL;
    currens.mensura  = ZEPHYRUM;
    si (frons && bibliotheca)
    {
        currens = pictura_lateris(frons, bibliotheca);
    }
    n        = bibliotheca ? (s32)xar_numerus(bibliotheca) : ZEPHYRUM;
    initium  = -I;
    per (k = ZEPHYRUM; k < n; k++)
    {
        si (chorda_aequalis(*(chorda*)xar_obtinere(bibliotheca, (i32)k),
            currens))
        {
            initium = k;
        }
    }
    per (k = I; k <= n; k++)
    {
        index = initium < ZEPHYRUM
            ? (cc->directio > ZEPHYRUM ? k - I : n - k)
            : ((initium + cc->directio * k) % n + n) % n;
        pictura = *(chorda*)xar_obtinere(bibliotheca, (i32)index);
        si (chorda_vacua(pictura) || chorda_aequalis(pictura, currens))
        {
            perge;
        }
        si (!vicus_acervo_mutare(cc->vicus, "pictor",
                chorda_ut_cstr(pictura, piscina)))
        {
            effectus->error = chorda_concatenare(chorda_ex_literis(
                cc->verbum, piscina), chorda_ex_literis(
                ": mutari non potest", piscina), piscina);
        }
        redde VERUM;
    }
    effectus->error = chorda_concatenare(chorda_ex_literis(cc->verbum,
        piscina), chorda_ex_literis(": nulla alia pictura", piscina),
        piscina);
    redde VERUM;
}

/* S3f: $pictor-new (Franus): pictura nova vacua "pictura_<n>" (n
 * primum liberum ab I) in fronte pictoris tabulae activae; nullus
 * pictor: latus novum. PETITIO. */
interior b32
novum_iussum (
    constans Iussum* iussum,
             vacuum* ctx,
            Piscina* piscina,
     IussumEffectus* effectus)
{
    constans ContextusCycli* cc;
                        Xar* bibliotheca;
                  character  titulus[XXXII];
                        s32  n;
                        i32  i;
                        b32  liberum;

    cc = (constans ContextusCycli*)ctx;
    si (iussum->numerus_argumentorum > ZEPHYRUM)
    {
        effectus->error =
            chorda_concatenare(chorda_ex_literis(cc->verbum,
            piscina), chorda_ex_literis(": nulla argumenta", piscina),
            piscina);
        redde VERUM;
    }
    bibliotheca = pictor_documenta_enumerare(cc->vicus->volumen,
        piscina);
    per (n = I; n < M; n++)
    {
        sprintf(titulus, "pictura_%d", (integer)n);
        liberum = VERUM;
        per (i = ZEPHYRUM; bibliotheca && i < xar_numerus(bibliotheca);
             i++)
        {
            si (chorda_aequalis_literis(*(chorda*)xar_obtinere(
                bibliotheca, i), titulus))
            {
                liberum = FALSUM;
            }
        }
        si (liberum)
        {
            frange;
        }
    }
    si (!vicus_acervo_mutare(cc->vicus, "pictor", titulus))
    {
        effectus->error =
            chorda_concatenare(chorda_ex_literis(cc->verbum,
            piscina), chorda_ex_literis(": condi non potest", piscina),
            piscina);
    }
    redde VERUM;
}

interior b32
cyclum_registrare (
        IussumRegistrum* r,
                  Vicus* v,
     constans character* verbum,
                    s32  directio,
                Piscina* piscina)
{
    ContextusCycli* cc;

    cc = (ContextusCycli*)piscina_allocare(piscina,
        magnitudo(ContextusCycli));
    si (!cc)
    {
        redde FALSUM;
    }
    cc->vicus     = v;
    cc->directio  = directio;
    cc->verbum    = verbum;
    redde iussum_registrare(r, verbum, FALSUM, directio == ZEPHYRUM
        ? novum_iussum : cyclus_iussum, cc);
}

/* T6: verbum pro concha citatum ('...', ' -> '\'') */
interior vacuum
citatum_appendere (
    ChordaAedificator* a,
   constans character* verbum)
{
    chorda_aedificator_appendere_literis(a, "'");
    per (; *verbum; verbum++)
    {
        si (*verbum == '\'')
        {
            chorda_aedificator_appendere_literis(a, "'\\''");
        }
        alioquin
        {
            chorda_aedificator_appendere_character(a, *verbum);
        }
    }
    chorda_aedificator_appendere_literis(a, "'");
}

/* T6b: ante 'tmux attach' terminale interrogatur (DSR 5, responsum
 * "ESC[0n" IV octeti, sine echo) donec respondet - id est donec vicus
 * terminale pulsat. tmux quaestiones suas (DA1 DA2 XTVERSION) V s
 * solum exspectat, deinde responsa ut claves in panellum mittit
 * (initium tardum, pictor 10-16: IX-XIII s). Lectio quaeque V s ad
 * summum (time 50): numquam pendet. */
hic_manens constans character exspectatio_terminalis[] =
    "s=$(stty -g); stty -echo -icanon min 0 time 50; "
    "printf '\\033[5n'; dd bs=1 count=4 >/dev/null 2>&1; stty \"$s\"";

/* negotia T6: "<sessio> <via>" (via post spatium primum: spatia licet)
 * -> {concha, "-l", "-c", "<exspectatio>; <mandatum resumendi>"};
 * NIHIL si mandatum refutatum */
interior constans character* constans*
argumenta_resumendi (
    constans character* reliquum,
               Piscina* piscina)
{
           character*  copia;
           character*  via;
              chorda   mandatum;
  constans character*  concha;
   ChordaAedificator*  a;
  constans character** v;

    copia = (character*)piscina_allocare(piscina, (memoriae_index)
        strlen(reliquum) + I);
    si (!copia)
    {
        redde NIHIL;
    }
    strcpy(copia, reliquum);
    via = strchr(copia, ' ');
    si (!via)
    {
        redde NIHIL;
    }
    *via++    = '\0';
    mandatum  = colloquia_mandatum_resumendi(copia, via, piscina);
    concha    = getenv("SHELL");
    concha    = (concha && concha[ZEPHYRUM])
        ? concha : TERMINALE_CONCHA_ORDINARIA;
    a         = chorda_aedificator_creare(piscina, CCLVI);
    v         = (constans character**)piscina_allocare(piscina,
        V * magnitudo(constans character*));
    si (mandatum.mensura == ZEPHYRUM || !a || !v)
    {
        redde NIHIL;
    }
    chorda_aedificator_appendere_literis(a, exspectatio_terminalis);
    chorda_aedificator_appendere_literis(a, "; ");
    chorda_aedificator_appendere_chorda(a, mandatum);
    v[ZEPHYRUM]  = concha;
    v[I]         = "-l";
    v[II]        = "-c";
    v[III] = chorda_ut_cstr(chorda_aedificator_finire(a),
        piscina);
    v[IV] = NIHIL;
    redde v;
}

/* T4c/T6: argumentum lateris terminalis "tmux <servitor|-> <sessio>"
 * -> "/bin/sh -c '<exspectatio>; <tmux -u [-S servitor] attach -t
 * =<sessio>>; exec $SHELL -l'" (verba citata; sessio ultima: spatia
 * licet): post detachmentum aut sessione absente concha (login)
 * manet. Aliud aut nullum -> NIHIL (concha). Servitor "-" =
 * ordinarius. */
interior constans character* constans*
argumenta_terminalis (
    constans character* argumentum,
               Piscina* piscina)
{
                 Multiplexor   mx;
                   character*  copia;
                   character*  servitor;
                   character*  sessio;
          constans character** adhaerere;
          constans character*  concha;
           ChordaAedificator*  a;
          constans character** v;
                         i32   i;

    /* negotia T6: "claude <sessio> <via>" -> concha login: tmux
     * new-session -A in via, claude --resume (colloquia.h) */
    si (argumentum && strncmp(argumentum, "claude ", VII) == ZEPHYRUM)
    {
        redde argumenta_resumendi(argumentum + VII, piscina);
    }
    si (!argumentum || strncmp(argumentum, "tmux ", V) != ZEPHYRUM)
    {
        redde NIHIL;
    }
    copia = (character*)piscina_allocare(piscina, (memoriae_index)
        strlen(argumentum) + I);
    si (!copia)
    {
        redde NIHIL;
    }
    strcpy(copia, argumentum + V);
    servitor  = copia;
    sessio    = strchr(copia, ' ');
    si (!sessio || !sessio[I])
    {
        redde NIHIL;
    }
    *sessio++ = '\0';
    memset(&mx, ZEPHYRUM, magnitudo(mx));
    si (strcmp(servitor, "-") != ZEPHYRUM)
    {
        mx.socket = servitor;
    }
    adhaerere = multiplexor_argumenta_adhaerendi(&mx,
        chorda_ex_literis(sessio, piscina), piscina);
    concha  = getenv("SHELL");
    concha  = (concha && concha[ZEPHYRUM])
        ? concha : TERMINALE_CONCHA_ORDINARIA;
    a       = chorda_aedificator_creare(piscina, CCLVI);
    v      = (constans character**)piscina_allocare(piscina,
        V * magnitudo(constans character*));
    si (!adhaerere || !a || !v)
    {
        redde NIHIL;
    }
    chorda_aedificator_appendere_literis(a, exspectatio_terminalis);
    chorda_aedificator_appendere_literis(a, "; ");
    per (i = ZEPHYRUM; adhaerere[i]; i++)
    {
        si (i > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(a, " ");
        }
        citatum_appendere(a, adhaerere[i]);
    }
    chorda_aedificator_appendere_literis(a, "; exec ");
    citatum_appendere(a, concha);
    chorda_aedificator_appendere_literis(a, " -l");
    v[ZEPHYRUM]  = "/bin/sh";
    v[I]         = "-c";
    v[II] = chorda_ut_cstr(chorda_aedificator_finire(a),
        piscina);
    v[III] = NIHIL;
    redde v;
}

/* terminale (vicus-latera S1c): concha nova in omni apertura (decisio
 * aemulatoris: nihil durabile praeter ramum); volumen non legitur.
 * T4c: argumentum "tmux <servitor> <sessio>" sessioni adhaeret (et
 * post restitutionem iterum). ctx = systemata vici (S7c-3: organum,
 * ut scriba et pictor) */
/* comites P4: latus terminalis in vico - applicatio PRIMA (casus ad
 * TerminaleApplicatio* manent), deinde locus eius: tmux - sessio et
 * fenestra activa clientis cuius tty pty lateris est; sine tmux - id
 * lateris. comites P7: locus ex MEMORIA (systema terminalium eam
 * implet sine exspectatione - nullus tmux in pulsu); sessio Claude in
 * panello activo -> "terminale/claude/<sessio>". facies.locum_renovare
 * (Cmd+T, focus sinister): lectio proxima semel synchrone interrogat
 * (servitor ex argumento "tmux <servitor> <sessio>", aliter
 * ordinarius) */

/* comites P7: quod tmux de latere dixit - servitor ("-" =
 * ordinarius), sessio, fenestra activa, panellus activus eius; nota
 * FALSUM = sine tmux (aut nondum interrogatum) */
nomen structura {
          b32 nota;
    character servitor[CCLVI];
    character sessio[C];
          s32 fenestra;
    character fenestra_titulus[LX];
    character panellus[XXXII];
} MemoriaTmux;

nomen structura {
    TerminaleApplicatio app;
              character id[LXIV];
              character servitor[CCLVI];   /* vacuus = ordinarius */
            Multiplexor mx;
              character locus[CCLVI];
              character titulus[CC];        /* sessio (C) + " / " +
                                            * fenestra (LX) */
            MemoriaTmux  memoria;
                    b32  renovandum;        /* Cmd+T: synchrone */
       ColloquiorumFons* fons;             /* sessiones Claude; NIHIL
                                            * donec systema currit */
} TerminaleInVico;

/* comites P7: memoriam ponere - sessio vacua aut panellus activus
 * absens (aut nimis longa): nota FALSUM */
interior vacuum
memoriam_tmux_ponere (
                     MemoriaTmux* m,
                          chorda  servitor,
                          chorda  sessio,
    constans MultiplexorPanellus* q)
{
    memset(m, ZEPHYRUM, magnitudo(*m));
    si (   !q || sessio.mensura == ZEPHYRUM
        || servitor.mensura >= (i32)magnitudo(m->servitor)
        || sessio.mensura   >= (i32)magnitudo(m->sessio)
        || q->fenestra_titulus.mensura >= (i32)magnitudo(
               m->fenestra_titulus)
        || q->id.mensura    >= (i32)magnitudo(m->panellus))
    {
        redde;
    }
    m->nota      = VERUM;
    m->fenestra  = q->fenestra;
    memcpy(m->servitor, servitor.datum,
        (memoriae_index)servitor.mensura);
    memcpy(m->sessio, sessio.datum, (memoriae_index)sessio.mensura);
    memcpy(m->fenestra_titulus, q->fenestra_titulus.datum,
        (memoriae_index)q->fenestra_titulus.mensura);
    memcpy(m->panellus, q->id.datum, (memoriae_index)q->id.mensura);
}

/* panellus activus fenestrae activae sessionis (Xar de
 * MultiplexorPanellus unius servitoris); NIHIL si nullus */
interior constans MultiplexorPanellus*
panellum_activum (
       Xar* panelli,
    chorda  sessio)
{
    constans MultiplexorPanellus* q;
                             i32  i;

    per (i = ZEPHYRUM; panelli && i < xar_numerus(panelli); i++)
    {
        q = (constans MultiplexorPanellus*)xar_obtinere(panelli, i);
        si (   q->fenestra_activa && q->activus
            && chorda_aequalis(q->sessio, sessio))
        {
            redde q;
        }
    }
    redde NIHIL;
}

/* comites P7: Cmd+T - memoria synchrone renovatur (servitor lateris) */
interior vacuum
memoriam_terminalis_renovare (
    TerminaleInVico* t)
{
                       Piscina* scheda;
                           Xar* clientes;
    constans MultiplexorCliens* cl;
                        chorda  tty;
                        chorda  sessio;
                           i32  i;

    tty = terminale_tty(&t->app);
    scheda = tty.mensura > ZEPHYRUM
           ? piscina_generare_dynamicum("locus_terminalis", XVI * M)
           : NIHIL;
    si (!scheda)
    {
        memset(&t->memoria, ZEPHYRUM, magnitudo(t->memoria));
        redde;
    }
    sessio.datum    = NIHIL;
    sessio.mensura  = ZEPHYRUM;
    clientes        = multiplexor_clientes(&t->mx, scheda);
    per (i = ZEPHYRUM; clientes && i < xar_numerus(clientes); i++)
    {
        cl = (constans MultiplexorCliens*)xar_obtinere(clientes, i);
        si (chorda_aequalis(cl->tty, tty))
        {
            sessio = cl->sessio;
            frange;
        }
    }
    memoriam_tmux_ponere(&t->memoria, chorda_ex_literis(
        t->servitor[ZEPHYRUM] ? t->servitor : "-", scheda), sessio,
        sessio.mensura > ZEPHYRUM
            ? panellum_activum(multiplexor_panelli(&t->mx, scheda),
                  sessio)
            : NIHIL);
    piscina_destruere(scheda);
}

/* locum et titulum terminalis ex memoria computare (Cmd+T: memoria
 * prius renovatur); sessio Claude in panello activo vincit */
interior vacuum
locum_terminalis_inspicere (
    TerminaleInVico* t)
{
                 Piscina* scheda;
     constans Colloquium* c;

    si (t->renovandum)
    {
        t->renovandum = FALSUM;
        memoriam_terminalis_renovare(t);
    }
    sprintf(t->locus, "terminale/%s", t->id);
    strcpy(t->titulus, "Terminal");
    si (!t->memoria.nota)
    {
        redde;
    }
    sprintf(t->locus, "terminale/tmux/%s/%d", t->memoria.sessio,
        (integer)t->memoria.fenestra);
    sprintf(t->titulus, "%s / %s", t->memoria.sessio,
        t->memoria.fenestra_titulus);
    scheda = t->fons
           ? piscina_generare_dynamicum("locus_claude",
           XVI * M) : NIHIL;
    si (!scheda)
    {
        redde;
    }
    c = colloquium_panelli(colloquia_visus_fontis(t->fons, scheda),
        chorda_ex_literis(t->memoria.servitor, scheda),
        chorda_ex_literis(t->memoria.panellus, scheda));
    si (   c && c->sessio.mensura < CC
        && c->sessio.mensura > ZEPHYRUM)
    {
        sprintf(t->locus, "terminale/claude/%.*s",
            (int)c->sessio.mensura,
            (constans character*)c->sessio.datum);
        sprintf(t->titulus, "%.*s", (int)(c->titulus.mensura
            < (i32)magnitudo(t->titulus) ? c->titulus.mensura
            : (i32)magnitudo(t->titulus) - I),
            (constans character*)c->titulus.datum);
    }
    piscina_destruere(scheda);
}

/* comites P4: lectio proxima tmux synchrone interrogat (P7: semel) */
interior vacuum
terminalis_locum_renovare (
    vacuum* ctx)
{
    ((TerminaleInVico*)ctx)->renovandum = VERUM;
}

/* comites P9: Ctrl+1..9 (Ctrl+0 = X) in latere cum tmux (memoria
 * nota): fenestra sessionis eligitur et locus statim renovatur;
 * fenestra absens: nihil (clavis tamen sumpta). Sine tmux aut aliis
 * modificatoribus: FALSUM - clavis ad concham */
interior b32
terminalis_clavem_sumere (
               vacuum* ctx,
     constans Eventus* ev,
                  b32  agere)
{
    TerminaleInVico* t;
        Multiplexor  mx;
            Piscina* scheda;
                s32  runa;
                b32  electa;

    t     = (TerminaleInVico*)ctx;
    runa  = ev ? ev->datum.clavis.runa : ZEPHYRUM;
    si (   !t || !ev || !t->memoria.nota || runa < '0' || runa > '9'
        || (ev->datum.clavis.modificantes
            & (MOD_SHIFT | MOD_IMPERIUM | MOD_ALT | MOD_SUPER))
           != MOD_IMPERIUM)
    {
        redde FALSUM;
    }
    si (!agere)
    {
        redde VERUM;
    }
    scheda = piscina_generare_dynamicum("clavis_terminalis", IV * M);
    si (!scheda)
    {
        redde VERUM;
    }
    mx = t->mx;
    mx.socket = strcmp(t->memoria.servitor, "-") == ZEPHYRUM
        ? NIHIL : t->memoria.servitor;
    electa = multiplexor_fenestram_eligere(&mx, chorda_ex_literis(
        t->memoria.sessio, scheda), runa == '0' ? X : runa - '0',
        scheda);
    piscina_destruere(scheda);
    si (electa)
    {
        t->renovandum = VERUM;
    }
    redde VERUM;
}

interior chorda
terminalis_locus (
     vacuum* ctx,
    Piscina* piscina)
{
    TerminaleInVico* t;

    t = (TerminaleInVico*)ctx;
    locum_terminalis_inspicere(t);
    redde chorda_transcribere(chorda_ex_literis(t->locus, piscina),
        piscina);
}

interior chorda
terminalis_locus_titulus (
     vacuum* ctx,
    Piscina* piscina)
{
    TerminaleInVico* t;

    t = (TerminaleInVico*)ctx;
    locum_terminalis_inspicere(t);
    redde chorda_transcribere(chorda_ex_literis(t->titulus, piscina),
        piscina);
}

interior b32
terminale_montare_in_vico (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
    TerminaleInVico* t;
          character* finis;

    (vacuum)volumen;
    t = (TerminaleInVico*)sedes;
    si (!terminale_montare(&t->app, piscina, intern, repo, id,
            argumenta_terminalis(argumentum, piscina),
            (StatusSystemata*)ctx, latitudo, altitudo))
    {
        redde FALSUM;
    }
    /* comites P4: id et servitor ("tmux <servitor> <sessio>"; "-" =
     * ordinarius) pro loco */
    memset(t->id, ZEPHYRUM, magnitudo(t->id));
    memset(t->servitor, ZEPHYRUM, magnitudo(t->servitor));
    memset(&t->mx, ZEPHYRUM, magnitudo(t->mx));
    memset(&t->memoria, ZEPHYRUM, magnitudo(t->memoria));
    t->renovandum  = FALSUM;
    t->fons        = NIHIL;
    strncpy(t->id, id ? id : "terminale", magnitudo(t->id) - I);
    si (   argumentum && strncmp(argumentum, "tmux ", V) == ZEPHYRUM
        && strlen(argumentum + V) < magnitudo(t->servitor))
    {
        strcpy(t->servitor, argumentum + V);
        finis = strchr(t->servitor, ' ');
        si (finis)
        {
            *finis = '\0';
        }
        si (strcmp(t->servitor, "-") == ZEPHYRUM)
        {
            t->servitor[ZEPHYRUM] = '\0';
        }
    }
    t->mx.socket = t->servitor[ZEPHYRUM] ? t->servitor : NIHIL;
    redde VERUM;
}

/* pulsus sine mora: ansa hospitis XVI ms ipsa exspectat */
/* quies T6b: mora et fossa lateris terminalis (pty) */
interior Mora
terminale_morari (
    vacuum* ctx)
{
    redde (Mora)terminale_mora((constans TerminaleApplicatio*)ctx);
}

interior s32
terminale_fossam (
    vacuum* ctx,
       i32* eventus)
{
    *eventus = REACTOR_LEGERE;
    redde terminale_fossa((constans TerminaleApplicatio*)ctx);
}

interior VicusPulsus
terminale_pulsare_in_vico (
    vacuum* ctx)
{
    AemulatorHospesPulsus ph;
              VicusPulsus p;

    ph         = terminale_pulsare((TerminaleApplicatio*)ctx, ZEPHYRUM);
    p.mutatum  = ph.mutatum;
    p.finitus  = ph.finitus;
    redde p;
}

interior vacuum
terminale_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    TerminaleApplicatio* m;

    m                  = (TerminaleApplicatio*)montatio;
    f->actiones        = m->actiones;
    f->figurae         = m->figurae;
    f->componere       = terminale_componere;
    f->componere_ctx   = m;
    f->pulsare         = terminale_pulsare_in_vico;
    f->pulsare_ctx     = m;
    f->vivit_in_fundo  = VERUM;
    /* quies T6b: pty expergefacit; XVI solum dum cauda aut messis
     * pendet */
    f->mora   = terminale_morari;
    f->fossa  = terminale_fossam;
    /* Franus: 'tmux a' statim post aperturam ad concham, non scribam */
    f->focus_in_apertura = VERUM;
    /* comites P4: locus per fenestram tmux aut latus */
    f->locus               = terminalis_locus;
    f->locus_ctx           = montatio;
    f->locus_titulus       = terminalis_locus_titulus;
    f->locus_titulus_ctx   = montatio;
    f->locum_renovare      = terminalis_locum_renovare;
    f->locum_renovare_ctx  = montatio;
    /* comites P9: Ctrl+N fenestram tmux eligit */
    f->clavem_sumere      = terminalis_clavem_sumere;
    f->clavem_sumere_ctx  = montatio;
}

/* nomenclator-plan P2: nomenclator - documentum personarum UNUM per
 * volumen vici (spatium "personae"), pigre apertum, commune omnibus
 * lateribus nomenclatoris */
nomen structura {
                  Vicus* vicus;
                Volumen* volumen;
                Piscina* piscina;
    InternamentumChorda* intern;
     PersonaeDocumentum* documentum;
        StatusSystemata* systemata;
} ContextusNomenclatoris;

/* D5: documentum personarum commune, pigre apertum (nomenclator,
 * natales, indagatio); NIHIL si deficit */
interior PersonaeDocumentum*
personas_aperire (
    ContextusNomenclatoris* cn)
{
    si (cn && !cn->documentum)
    {
        cn->documentum = personae_aperire(cn->piscina, cn->intern,
            cn->volumen, "personae", ZEPHYRUM);
    }
    redde cn ? cn->documentum : NIHIL;
}

/* agenda-plan A2: calendarium - documentum agendae UNUM per volumen
 * vici (spatium "agenda"), pigre apertum, commune omnibus lateribus
 * calendarii; hodie ex horologio vici (probationes fictum ponunt) */
nomen structura {
                  Vicus* vicus;
                Volumen* volumen;
                Piscina* piscina;
    InternamentumChorda* intern;
       AgendaDocumentum* documentum;
            FastiFontes* fontes;     /* P6: natales nomenclatoris */
        StatusSystemata* systemata;
    /* proiectiones D4c: registrum conspectuum UNUM per volumen vici,
     * omnibus lateribus calendarii commune, cum agenda pigre creatum;
     * fontes diei eius hic vivunt (vivant dum registrum). D5
     * (indagatio S3b): idem registrum genera quaerenda tenet (fontes
     * quaerendi: agenda haec, personae nomenclatoris), index
     * quaestionis super eo pigre creatur (latus indagationis
     * primum) */
             DiesFontes  diei;
        IndagatioFontes  quaerendi;
    ConspectusRegistrum* conspectus;
    /* chronica C2: eventa librorum omnium, in eodem registro */
         ChronicaFontes* chronica;
 ContextusNomenclatoris* nomenclatoris;
              Indagatio* index;
    /* D5 S4: corpus sanctorum (genus quaerendum 'sancti'), pigre per
     * contextum sanctorum */
    constans SanctiCorpus* (*sancti)(vacuum* ctx);
                   vacuum* sancti_ctx;
} ContextusKalendarii;

/* porta 'hodie' calendarii: horologium vici (fons ipse lectionis
 * tempus_* radicis); nullum = FALSUM */
interior b32
hodie_vici (
    vacuum* ctx,
      Dies* hodie)
{
          Vicus* v;
    VicusTempus  t;

    v = (Vicus*)ctx;
    si (!v || !v->horologium)
    {
        redde FALSUM;
    }
    memset(&t, ZEPHYRUM, magnitudo(t));
    v->horologium(v->horologium_ctx, &t);
    *hodie = fasti_dies(t.annus, t.mensis, t.dies);
    redde fasti_dies_valida(*hodie);
}

/* registrum commune: conspectus 'dies' super agendam communem et (D5)
 * genera quaerenda (res, notae, liber, personae); NIHIL si deficit
 * (latera tum f directe vocant) */
interior vacuum
conspectum_communem_parare (
    ContextusKalendarii* ck)
{
    Xar* vitia;

    ck->quaerendi.agenda    = ck->documentum;
    ck->quaerendi.personae  = personas_aperire(ck->nomenclatoris);
    ck->quaerendi.volumen   = ck->volumen;
    ck->quaerendi.intern    = ck->intern;
    ck->quaerendi.sancti    = ck->sancti ? ck->sancti(ck->sancti_ctx)
                                         : NIHIL;
    ck->diei.agenda    = ck->documentum;
    ck->diei.fontes    = ck->fontes;
    ck->diei.liturgia  = calendarium_creare(ck->piscina);
    ck->diei.volumen   = ck->volumen;
    ck->diei.intern    = ck->intern;
    ck->conspectus     = conspectus_registrum_creare(ck->piscina,
        ck->intern, ck->volumen, ZEPHYRUM);
    ck->chronica       = chronica_fontes_creare(ck->piscina, ck->intern,
        ck->volumen);
    si (   ck->conspectus
        && (   !conspectus_dies_registrare(ck->conspectus, &ck->diei,
                   &vitia)
            || !indagatio_genera_registrare(ck->conspectus,
                   &ck->quaerendi, &vitia)
            || !chronica_registrare(ck->conspectus, ck->chronica,
                   &vitia)
            || !conspectus_parare(ck->conspectus, &vitia)))
    {
        conspectus_registrum_destruere(ck->conspectus);
        ck->conspectus  = NIHIL;
        ck->chronica    = NIHIL;
    }
}

/* agenda communis et registrum commune, pigre (calendarium,
 * indagatio) */
interior vacuum
agendam_et_registrum_parare (
    ContextusKalendarii* ck)
{
    si (!ck->documentum)
    {
        ck->documentum = agenda_aperire(ck->piscina, ck->intern,
            ck->volumen, "agenda", ZEPHYRUM);
    }
    si (ck->documentum && ck->volumen && !ck->conspectus)
    {
        conspectum_communem_parare(ck);
    }
}

interior b32
kalendarium_montare_in_vico (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
    ContextusKalendarii* ck;

    ck = (ContextusKalendarii*)ctx;
    si (!ck)
    {
        redde FALSUM;
    }
    agendam_et_registrum_parare(ck);
    si (!kalendarium_montare((KalendariumMontatio*)sedes, piscina,
            intern, repo, id, (argumentum && argumentum[ZEPHYRUM])
            ? argumentum : NIHIL, ck->documentum, ck->fontes, volumen,
            latitudo, altitudo, hodie_vici, ck->vicus, ck->systemata))
    {
        redde FALSUM;
    }
    kalendarium_conspectum_ponere((KalendariumMontatio*)sedes,
        ck->conspectus);
    redde VERUM;
}

interior b32
kalendarii_argumentum_ponere (
                 vacuum* ctx,
     constans character* argumentum)
{
    redde kalendarium_argumentum_ponere((KalendariumMontatio*)ctx,
        argumentum);
}

/* A6e: pulsus lateris calendarii - notae refectae */
interior VicusPulsus
kalendarii_pulsare (
    vacuum* ctx)
{
    VicusPulsus p;

    p.mutatum = kalendarium_reficere((KalendariumMontatio*)ctx);
    p.finitus = FALSUM;
    redde p;
}

interior Mora
kalendarium_morari (
    vacuum* ctx)
{
    redde kalendarium_occupatum((constans KalendariumMontatio*)ctx)
        ? MORA_OCCUPATA : -I;
}

interior vacuum
kalendarium_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    KalendariumMontatio* m;

    m                         = (KalendariumMontatio*)montatio;
    f->actiones               = m->actiones;
    f->figurae                = m->figurae;
    f->componere              = kalendarium_componere;
    f->componere_ctx          = m;
    f->argumentum_ponere      = kalendarii_argumentum_ponere;
    f->argumentum_ponere_ctx  = m;
    /* A6d: notae diei - gestus scribae nidificatae */
    f->gestum_ponere  = kalendarium_gestum_ponere;
    f->gestum_ctx     = m;
    /* A6e: pulsus - indicium paginae notarum */
    f->pulsare      = kalendarii_pulsare;
    f->pulsare_ctx  = m;
    f->mora         = kalendarium_morari;
    /* semitae R4: historia lateris et $via; liber notarum diem sequitur
     * post semitam a vico applicatam */
    f->ramus               = &m->ramus;
    f->semitam_secuta      = kalendarium_semitam_secuta;
    f->semitam_secuta_ctx  = m;
    /* comites P1: locus rotundatus ad unitatem visus */
    f->locus              = kalendarium_locus;
    f->locus_ctx          = m;
    f->locus_titulus      = kalendarium_locus_titulus;
    f->locus_titulus_ctx  = m;
}

/* P6c: porta diei nomenclatoris - latus calendarii in frontem acervi,
 * visus diei in eo die (vicus_acervo_mutare "YYYY-MM-DD"; petitio
 * pulsus proximi); ctx = ContextusNomenclatoris* */
interior b32
diem_in_calendario (
     vacuum* ctx,
       Dies  dies)
{
    ContextusNomenclatoris* cn;
                 character  iso[XVI];

    cn = (ContextusNomenclatoris*)ctx;
    si (!cn || !fasti_dies_valida(dies))
    {
        redde FALSUM;
    }
    sprintf(iso, "%04d-%02d-%02d", (integer)dies.annus,
        (integer)dies.mensis, (integer)dies.dies);
    redde vicus_acervo_mutare(cn->vicus, "calendarium", iso);
}

interior b32
nomenclatorem_montare_in_vico (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
    ContextusNomenclatoris* cn;

    cn = (ContextusNomenclatoris*)ctx;
    si (   !cn || !personas_aperire(cn)
        || !nomenclator_montare((NomenclatorMontatio*)sedes, piscina,
               intern, repo, id, cn->documentum, volumen, hodie_vici,
               cn->vicus, latitudo, altitudo, cn->systemata))
    {
        redde FALSUM;
    }
    nomenclator_portam_diei_ponere((NomenclatorMontatio*)sedes,
        diem_in_calendario, cn);
    /* P6b: argumentum "<id>" personam aperit (malum: index manet) */
    si (argumentum && argumentum[ZEPHYRUM])
    {
        (vacuum)nomenclator_argumentum_ponere(
            (NomenclatorMontatio*)sedes, argumentum);
    }
    redde VERUM;
}

/* P6b: argumentum lateris mutatum (vicus_acervo_mutare) */
interior b32
nomenclatoris_argumentum_ponere (
                 vacuum* ctx,
     constans character* argumentum)
{
    redde nomenclator_argumentum_ponere((NomenclatorMontatio*)ctx,
        argumentum);
}

/* P5b: pulsus lateris nomenclatoris - notae refectae */
interior VicusPulsus
nomenclatoris_pulsare (
    vacuum* ctx)
{
    VicusPulsus p;

    p.mutatum = nomenclator_reficere((NomenclatorMontatio*)ctx);
    p.finitus = FALSUM;
    redde p;
}

interior Mora
nomenclatorem_morari (
    vacuum* ctx)
{
    redde nomenclator_occupatus((constans NomenclatorMontatio*)ctx)
        ? MORA_OCCUPATA : -I;
}

interior vacuum
nomenclatorem_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    NomenclatorMontatio* m;

    m                 = (NomenclatorMontatio*)montatio;
    f->actiones       = m->actiones;
    f->figurae        = m->figurae;
    f->componere      = nomenclator_componere;
    f->componere_ctx  = m;
    /* P5b: notae personae - gestus scribae nidificatae, pulsus */
    f->gestum_ponere  = nomenclator_gestum_ponere;
    f->gestum_ctx     = m;
    f->pulsare        = nomenclatoris_pulsare;
    f->pulsare_ctx    = m;
    f->mora           = nomenclatorem_morari;
    /* P6b: "<id>" personam aperit (natalis ex calendario) */
    f->argumentum_ponere      = nomenclatoris_argumentum_ponere;
    f->argumentum_ponere_ctx  = m;
    /* semitae R4b: historia lateris et $via; liber notarum personam
     * sequitur post semitam a vico applicatam */
    f->ramus               = &m->ramus;
    f->semitam_secuta      = nomenclator_semitam_secuta;
    f->semitam_secuta_ctx  = m;
    /* comites P1: titulus loci = nomen personae */
    f->locus_titulus      = nomenclator_locus_titulus;
    f->locus_titulus_ctx  = m;
    f->advocatum          = nomenclator_quaestionem_aperire;
    f->advocatum_ctx      = m;
}

/* P6: fons dierum calendarii - natales ex documento personarum
 * communi (pigre apertum, ut nomenclatorem_montare_in_vico); ctx =
 * ContextusNomenclatoris* */
interior b32
natales_legere (
      vacuum* ctx,
        Dies  prima,
        Dies  ultima,
         Xar* exitus,
     Piscina* piscina)
{
    ContextusNomenclatoris* cn;

    cn = (ContextusNomenclatoris*)ctx;
    redde personas_aperire(cn)
        && personae_fasti_legere(cn->documentum, prima,
        ultima, exitus, piscina);
}

/* P6b: introitum natalis aperire - latus nomenclatoris in frontem
 * acervi cum persona (vicus_acervo_mutare; petitio pulsus proximi) */
interior b32
natalem_aperire (
                     vacuum* ctx,
    constans FastiIntroitus* introitus)
{
    ContextusNomenclatoris* cn;
                 character  id[XXXII];

    cn = (ContextusNomenclatoris*)ctx;
    si (   !cn || !introitus
        || introitus->referentia.mensura == ZEPHYRUM
        || introitus->referentia.mensura >= (i32)magnitudo(id))
    {
        redde FALSUM;
    }
    memcpy(id, introitus->referentia.datum,
        (memoriae_index)introitus->referentia.mensura);
    id[introitus->referentia.mensura] = '\0';
    redde vicus_acervo_mutare(cn->vicus, "nomenclator", id);
}

/* folium paginae novae (S2b): lateris sinistri cellulae (dimidium
 * cellulis rotundatum) minus margines; altitudo minus linea tabularum,
 * status, margines - minima ut scriba (XX x X) */
interior i32
folii_columnae (
    i32 latitudo)
{
    s32 n;

    n = ((s32)latitudo / II) / VICUS_CELLULA_LATITUDO - II;
    redde (i32)(n < XX ? XX : n);
}

interior i32
folii_lineae (
    i32 altitudo)
{
    s32 n;

    n = ((s32)altitudo - VICUS_ALTITUDO_TABULARUM)
        / VICUS_CELLULA_ALTITUDO - III;
    redde (i32)(n < X ? X : n);
}


/* ==================================================
 * Sonus (sonus S4 gradus IV)
 * ================================================== */

/* porta (vicus_sonus.h; posita = applicatio dedit) et mutus pulsus
 * prioris: tacere solum in transitu ad mutum */
nomen structura {
    VicusPortaSoni porta;
               b32 posita;
               b32 mutus_prior;
    /* S5c: aetherophonum - mutus in vocatione, systemata montationis */
             Vicus* vicus;
   StatusSystemata* systemata;
    /* antiphonale: porta lateris quae carmen ultimo incepit (cantor
     * unus vici) - solum comparatur, numquam legitur */
             vacuum* possessor_carminis;
} ContextusSoni;

/* campus veritatis radicis; absens = FALSUM */
interior b32
veritas_radicis_vici (
                 Vicus* v,
    constans character* titulus)
{
    chorda* a;

    a = insula_attributum(v->repo, titulus);
    redde a && chorda_aequalis_literis(*a, "verum");
}

interior b32
sonus_mutus (
    Vicus* v)
{
    redde veritas_radicis_vici(v, "sonus_mutus")
        || veritas_radicis_vici(v, "sonus_admonitionum_mutus");
}

/* admonitio nova: genus eius pulsatur nisi muta aut porta nulla
 * (genus sine cantione: porta FALSUM reddit, nihil sonat) */
interior vacuum
sonum_admonitionis (
     ContextusSoni* soni,
             Vicus* v,
            chorda  genus)
{
    si (!soni || !soni->posita || sonus_mutus(v))
    {
        redde;
    }
    (vacuum)soni->porta.pulsare(soni->porta.ctx, genus);
}

/* praeco cantus: textus MML in nuntio, genus "intactus" aut vacuum */
interior vacuum
sonum_cantus (
                 ContextusSoni* soni,
                         Vicus* v,
    constans PraeconiumEventus* e)
{
    si (!soni || !soni->posita || sonus_mutus(v))
    {
        redde;
    }
    (vacuum)soni->porta.canere(soni->porta.ctx, e->nuntius,
        chorda_aequalis_literis(e->genus, "intactus"));
}

/* comites P8: eventus generis dati inter eventus pulsus? */
interior b32
eventum_continet (
                   Xar* eventus,
    constans character* genus)
{
    i32 i;

    per (i = ZEPHYRUM; eventus && i < xar_numerus(eventus); i++)
    {
        si (chorda_aequalis_literis(((constans PraeconiumEventus*)
                xar_obtinere(eventus, i))->eventus, genus))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* eventus 'cantus' recentissimus pulsus (ultimus ordine libri); NIHIL
 * si nullus */
interior constans PraeconiumEventus*
cantum_recentissimum (
    Xar* eventus)
{
    constans PraeconiumEventus* e;
                           i32  i;

    per (i = eventus ? xar_numerus(eventus) : ZEPHYRUM; i > ZEPHYRUM;
         i--)
    {
        e = (constans PraeconiumEventus*)xar_obtinere(eventus, i - I);
        si (chorda_aequalis_literis(e->eventus, "cantus"))
        {
            redde e;
        }
    }
    redde NIHIL;
}

/* gabc pars II P8: eventus "antiphonale" recentissimus pulsus (post
 * initium vici) latus antiphonale in fronte plagulam suam aperit
 * (vicus_acervo_mutare: idem latus si adest). VERUM si petitum */
interior b32
antiphonale_eventum_tractare (
                       Vicus* v,
                         Xar* eventus,
                         s64  initium_ms,
                     Piscina* scheda)
{
    constans PraeconiumEventus* e;
                           i32  i;

    per (i = eventus ? xar_numerus(eventus) : ZEPHYRUM; i > ZEPHYRUM;
         i--)
    {
        e = (constans PraeconiumEventus*)xar_obtinere(eventus, i - I);
        si (   chorda_aequalis_literis(e->eventus, "antiphonale")
            && e->tempus >= initium_ms && e->nuntius.mensura > ZEPHYRUM)
        {
            redde vicus_acervo_mutare(v, "antiphonale",
                chorda_ut_cstr(e->nuntius, scheda));
        }
    }
    redde FALSUM;
}

/* pulsus soni: admonitio nova et cantus eodem pulsu ordine temporis -
 * posterior ultimus vocatur, ergo in tintinnabulo vincit */
interior vacuum
sonum_pulsus (
                 ContextusSoni* soni,
                         Vicus* v,
            constans Admonitio* nova,
    constans PraeconiumEventus* cantus)
{
    si (nova && cantus && cantus->tempus < nova->tempus)
    {
        sonum_cantus(soni, v, cantus);
        sonum_admonitionis(soni, v, nova->genus);
        redde;
    }
    si (nova)
    {
        sonum_admonitionis(soni, v, nova->genus);
    }
    si (cantus)
    {
        sonum_cantus(soni, v, cantus);
    }
}

/* systema "sonus" (pulsus vici, post admonitiones): mutum factum
 * (quovis scriptore) sonantem tacet SEMEL; deinde porta agit (exitus
 * piger, exspectata). Nihil pingendum. */
interior b32
systema_soni (
     Vicus* v,
    vacuum* ctx)
{
    ContextusSoni* soni;
              b32  mutus;

    soni   = (ContextusSoni*)ctx;
    mutus  = sonus_mutus(v);
    si (soni->posita)
    {
        si (mutus && !soni->mutus_prior)
        {
            soni->porta.tacere(soni->porta.ctx);
        }
        soni->porta.agere(soni->porta.ctx);
    }
    soni->mutus_prior = mutus;
    redde FALSUM;
}

/* quies T6d: mora portae (sonus, exitus apertus); sine porta nihil;
 * porta sine mora: XVI (mos vetus) */
#define MORA_SONI_IGNOTA  XVI

interior Mora
soni_morari (
    vacuum* ctx)
{
    constans ContextusSoni* soni;

    soni = (constans ContextusSoni*)ctx;
    si (!soni->posita)
    {
        redde -I;
    }
    redde soni->porta.mora ? (Mora)soni->porta.mora(soni->porta.ctx)
                           : MORA_SONI_IGNOTA;
}

/* S5c: porta aetherophoni - mutus TOTUS vocem negat (mutus
 * admonitionum non: aetherophonum admonitio non est); porta soni
 * nulla = 0 */
interior i64
aetheri_incipere (
                 vacuum* ctx,
     constans character* tibia,
                    b32  vibratus,
                    f32  nota,
                    f32  lucrum)
{
    ContextusSoni* soni = (ContextusSoni*)ctx;

    si (   !soni->posita || !soni->vicus
        || veritas_radicis_vici(soni->vicus, "sonus_mutus"))
    {
        redde ZEPHYRUM;
    }
    redde soni->porta.vocem_incipere(soni->porta.ctx, tibia, vibratus,
        nota, lucrum);
}

interior vacuum
aetheri_ponere (
    vacuum* ctx,
       i64  vox,
       f32  nota,
       f32  lucrum,
       i32  ms)
{
    ContextusSoni* soni = (ContextusSoni*)ctx;

    si (soni->posita)
    {
        soni->porta.vocem_ponere(soni->porta.ctx, vox, nota, lucrum,
            ms);
    }
}

interior vacuum
aetheri_dimittere (
    vacuum* ctx,
       i64  vox)
{
    ContextusSoni* soni = (ContextusSoni*)ctx;

    si (soni->posita)
    {
        soni->porta.vocem_dimittere(soni->porta.ctx, vox);
    }
}

interior b32
aetherophonum_montare_in_vico (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
        ContextusSoni* soni = (ContextusSoni*)ctx;
    AetherophoniPorta  porta;

    (vacuum)volumen;
    (vacuum)argumentum;
    porta.incipere   = aetheri_incipere;
    porta.ponere     = aetheri_ponere;
    porta.dimittere  = aetheri_dimittere;
    porta.ctx        = soni;
    redde soni && aetherophonum_montare((AetherophoniMontatio*)sedes,
        piscina, intern, repo, id, &porta, latitudo, altitudo,
        soni->systemata);
}

interior vacuum
aetherophonum_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    AetherophoniMontatio* m = (AetherophoniMontatio*)montatio;

    f->actiones       = m->actiones;
    f->figurae        = m->figurae;
    f->componere      = aetherophonum_componere;
    f->componere_ctx  = m;
    /* Esc sine voce tenta: latus prius */
    f->effugium_redit  = VERUM;
    /* theremin uno ictu sonat (focus et vox simul) */
    f->ictus_primus      = aetherophonum_ictus_primus;
    f->ictus_primus_ctx  = m;
}


/* ==================================================
 * Statuae (statuae-plan T9): simulacra GLB animata, $models
 * ================================================== */

/* horologium lateris: tempus fenestrae (ms, monotonicum) */
interior s64
statuarum_nunc (
    vacuum* ctx)
{
    (vacuum)ctx;
    redde fenestra_tempus_ms();
}

/* ctx = ContextusSoni (systemata vici solum inde sumuntur; latus
 * sonum non habet) */
interior b32
statuae_montare_in_vico (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
    ContextusSoni* soni = (ContextusSoni*)ctx;
     StatuaePorta  porta;

    (vacuum)argumentum;
    porta.nunc  = statuarum_nunc;
    porta.ctx   = NIHIL;
    redde statuae_montare((StatuaeMontatio*)sedes, piscina, intern,
        volumen, repo, id, &porta, latitudo, altitudo,
        soni ? soni->systemata : NIHIL);
}

interior VicusPulsus
statuae_pulsare_in_vico (
    vacuum* ctx)
{
    VicusPulsus p;

    p.mutatum = statuae_pulsare(ctx);
    p.finitus = FALSUM;
    redde p;
}

interior vacuum
statuae_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    StatuaeMontatio* m = (StatuaeMontatio*)montatio;

    f->actiones       = m->actiones;
    f->figurae        = m->figurae;
    f->componere      = statuae_componere;
    f->componere_ctx  = m;
    f->fons           = statuae_imago_fons;
    f->fons_ctx       = m;
    /* cyclus currens: pulsus XXXIII ms; quiescens: inspectio
     * voluminis sola (vicus quies) */
    f->pulsare      = statuae_pulsare_in_vico;
    f->pulsare_ctx  = m;
    f->mora         = statuae_mora;
    /* Esc: latus prius */
    f->effugium_redit     = VERUM;
    /* ictus qui latus focat iam trahit */
    f->ictus_primus       = statuae_ictus_primus;
    f->ictus_primus_ctx   = m;
    f->locus_titulus      = statuae_titulus;
    f->locus_titulus_ctx  = m;
}


/* ==================================================
 * Scaena (graphis-plan T8): pictura stans cum rebus tangendis, $scene
 * ================================================== */

/* ctx = ContextusSoni (systemata vici solum inde sumuntur) */
interior b32
scaenam_montare_in_vico (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
    ContextusSoni* soni = (ContextusSoni*)ctx;

    (vacuum)argumentum;
    redde scaena_latus_montare((ScaenaLatusMontatio*)sedes, piscina,
        intern, volumen, repo, id, latitudo, altitudo,
        soni ? soni->systemata : NIHIL);
}

interior VicusPulsus
scaenam_pulsare_in_vico (
    vacuum* ctx)
{
    VicusPulsus p;

    p.mutatum = scaena_latus_pulsare(ctx);
    p.finitus = FALSUM;
    redde p;
}

interior vacuum
scaenam_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    ScaenaLatusMontatio* m = (ScaenaLatusMontatio*)montatio;

    f->actiones       = m->actiones;
    f->figurae        = m->figurae;
    f->componere      = scaena_latus_componere;
    f->componere_ctx  = m;
    f->fons           = scaena_latus_imago_fons;
    f->fons_ctx       = m;
    /* inspectio voluminis semel per secundam (prospectus ab
     * instrumento mutatus apparet) */
    f->pulsare      = scaenam_pulsare_in_vico;
    f->pulsare_ctx  = m;
    f->mora         = scaena_latus_mora;
    /* Esc: latus prius */
    f->effugium_redit     = VERUM;
    f->locus_titulus      = scaena_latus_titulus;
    f->locus_titulus_ctx  = m;
}


/* ==================================================
 * Mundus (mundus-plan T10): persona per locum ambulat, $world
 * ================================================== */

/* ctx = ContextusSoni (systemata vici solum inde sumuntur) */
interior b32
mundum_montare_in_vico (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
       ContextusSoni* soni = (ContextusSoni*)ctx;
    MundusLatusPorta  porta;

    (vacuum)argumentum;
    porta.nunc  = statuarum_nunc;
    porta.ctx   = NIHIL;
    redde mundus_latus_montare((MundusLatusMontatio*)sedes, piscina,
        intern, volumen, repo, id, &porta, latitudo, altitudo,
        soni ? soni->systemata : NIHIL);
}

interior VicusPulsus
mundum_pulsare_in_vico (
    vacuum* ctx)
{
    VicusPulsus p;

    p.mutatum = mundus_latus_pulsare(ctx);
    p.finitus = FALSUM;
    redde p;
}

interior vacuum
mundum_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    MundusLatusMontatio* m = (MundusLatusMontatio*)montatio;

    f->actiones       = m->actiones;
    f->figurae        = m->figurae;
    f->componere      = mundus_latus_componere;
    f->componere_ctx  = m;
    f->fons           = mundus_latus_imago_fons;
    f->fons_ctx       = m;
    /* clavis tenta aut persona movens: pulsus XXXIII ms; stans:
     * inspectio voluminis sola (vicus quies) */
    f->pulsare      = mundum_pulsare_in_vico;
    f->pulsare_ctx  = m;
    f->mora         = mundus_latus_mora;
    /* Esc: latus prius */
    f->effugium_redit     = VERUM;
    /* focus amissus: claves tentae purgantur (liberatio fortasse
     * numquam venit), persona sistit */
    f->focus_amissus      = mundus_latus_focus_amissus;
    f->focus_amissus_ctx  = m;
    f->locus_titulus      = mundus_latus_titulus;
    f->locus_titulus_ctx  = m;
}


/* ==================================================
 * Antiphonale (gabc pars II P6)
 * ================================================== */

/* P7: porta antiphonalis super slotas carminis portae soni - mutus
 * TOTUS carmen negat (ut aetherophonum); porta nulla aut slota NIHIL =
 * mutum. Recensio finalis: porta PER LATUS (ctx = PortaAntiphonae) -
 * cantor unus vici, possessor = latus quod carmen ultimo incepit; solum
 * is pulsum videt, quaerit, sistit (latus alterum incipiens priorem
 * tacite sistit: pulsus eius -1) */
nomen structura {
    ContextusSoni* soni;
} PortaAntiphonae;

interior b32
antiphonae_incipere (
    vacuum* ctx,
    chorda  carmen,
       s64  pulsus)
{
    PortaAntiphonae* pa    = (PortaAntiphonae*)ctx;
      ContextusSoni* soni  = pa->soni;

    si (   !soni->posita || !soni->vicus || !soni->porta.carmen_incipere
        || veritas_radicis_vici(soni->vicus, "sonus_mutus"))
    {
        redde FALSUM;
    }
    si (!soni->porta.carmen_incipere(soni->porta.ctx, carmen, pulsus))
    {
        redde FALSUM;
    }
    soni->possessor_carminis = pa;
    redde VERUM;
}

interior vacuum
antiphonae_quaerere (
    vacuum* ctx,
       s64  pulsus)
{
    PortaAntiphonae* pa    = (PortaAntiphonae*)ctx;
      ContextusSoni* soni  = pa->soni;

    si (   soni->posita && soni->porta.carmen_quaerere
        && soni->possessor_carminis == (vacuum*)pa)
    {
        soni->porta.carmen_quaerere(soni->porta.ctx, pulsus);
    }
}

interior vacuum
antiphonae_sistere (
    vacuum* ctx)
{
    PortaAntiphonae* pa    = (PortaAntiphonae*)ctx;
      ContextusSoni* soni  = pa->soni;

    si (soni->possessor_carminis != (vacuum*)pa)
    {
        redde;
    }
    soni->possessor_carminis = NIHIL;
    si (soni->posita && soni->porta.carmen_sistere)
    {
        soni->porta.carmen_sistere(soni->porta.ctx);
    }
}

interior s64
antiphonae_pulsus (
    vacuum* ctx)
{
    PortaAntiphonae* pa    = (PortaAntiphonae*)ctx;
      ContextusSoni* soni  = pa->soni;

    si (   !soni->posita || !soni->porta.carmen_pulsus
        || soni->possessor_carminis != (vacuum*)pa)
    {
        redde -I;
    }
    redde soni->porta.carmen_pulsus(soni->porta.ctx);
}

interior b32
antiphonale_montare_in_vico (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
       ContextusSoni* soni = (ContextusSoni*)ctx;
    AntiphonalePorta  porta;
     PortaAntiphonae* pa;

    (vacuum)volumen;
    pa = soni ? (PortaAntiphonae*)piscina_allocare(piscina,
        magnitudo(PortaAntiphonae)) : NIHIL;
    si (pa == NIHIL)
    {
        redde FALSUM;
    }
    pa->soni        = soni;
    porta.incipere  = antiphonae_incipere;
    porta.quaerere  = antiphonae_quaerere;
    porta.sistere   = antiphonae_sistere;
    porta.pulsus    = antiphonae_pulsus;
    porta.ctx       = pa;
    redde antiphonale_montare((AntiphonaleMontatio*)sedes,
        piscina, intern, repo, id, argumentum, latitudo, altitudo,
        &porta,
        soni->systemata);
}

interior VicusPulsus
antiphonale_pulsare_in_vico (
    vacuum* ctx)
{
    VicusPulsus p;

    p.mutatum = antiphonale_pulsare(ctx);
    p.finitus = FALSUM;
    redde p;
}

interior b32
antiphonalis_argumentum_ponere (
                 vacuum* ctx,
     constans character* argumentum)
{
    redde antiphonale_argumentum_ponere((AntiphonaleMontatio*)ctx,
        argumentum);
}

interior vacuum
antiphonale_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    AntiphonaleMontatio* m = (AntiphonaleMontatio*)montatio;

    f->actiones               = m->actiones;
    f->figurae                = m->figurae;
    f->componere              = antiphonale_componere;
    f->componere_ctx          = m;
    f->pulsare                = antiphonale_pulsare_in_vico;
    f->pulsare_ctx            = m;
    f->mora                   = antiphonale_mora;
    f->fossa                  = antiphonale_fossa;
    f->effugium_redit         = VERUM;
    f->argumentum_ponere      = antiphonalis_argumentum_ponere;
    f->argumentum_ponere_ctx  = m;
    f->locus_titulus          = antiphonale_titulus;
    f->locus_titulus_ctx      = m;
}

/* $antiphonale(via): latus antiphonale frontale plagulam novam accipit
 * (vicus_acervo_mutare; nullum: montatur). "~/" = domus. */
interior b32
antiphonale_iussum (
    constans Iussum* iussum,
             vacuum* ctx,
            Piscina* piscina,
     IussumEffectus* effectus)
{
         ContextusSoni* soni = (ContextusSoni*)ctx;
    constans character* domus;
                chorda  via;

    si (   iussum->numerus_argumentorum        != I
        || iussum->argumenta[ZEPHYRUM].mensura == ZEPHYRUM)
    {
        effectus->error = chorda_ex_literis(
            "antiphonale: unum argumentum (via plagulae .gabc)",
            piscina);
        redde VERUM;
    }
    via    = iussum->argumenta[ZEPHYRUM];
    domus  = getenv("HOME");
    si (   via.mensura  >= II && via.datum[ZEPHYRUM] == '~'
        && via.datum[I] == '/' && domus)
    {
        chorda reliqua;

        reliqua.datum    = via.datum + I;
        reliqua.mensura  = via.mensura - I;
        via = chorda_concatenare(chorda_ex_literis(domus, piscina),
            reliqua, piscina);
    }
    si (   !soni || !soni->vicus
        || !vicus_acervo_mutare(soni->vicus, "antiphonale",
               chorda_ut_cstr(via, piscina)))
    {
        effectus->error = chorda_ex_literis(
            "antiphonale: aperiri non potest", piscina);
    }
    redde VERUM;
}


/* ==================================================
 * Psalterium (psalterium planum T7)
 * ================================================== */

/* porta soni ut antiphonale (PortaAntiphonae per latus: cantor unus
 * vici - latus alterum incipiens priorem tacite sistit) */
interior b32
psalterium_montare_in_vico (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
      ContextusSoni* soni = (ContextusSoni*)ctx;
     GabcVisusPorta  porta;
    PortaAntiphonae* pa;

    (vacuum)volumen;
    pa = soni ? (PortaAntiphonae*)piscina_allocare(piscina,
        magnitudo(PortaAntiphonae)) : NIHIL;
    si (pa == NIHIL)
    {
        redde FALSUM;
    }
    pa->soni        = soni;
    porta.incipere  = antiphonae_incipere;
    porta.quaerere  = antiphonae_quaerere;
    porta.sistere   = antiphonae_sistere;
    porta.pulsus    = antiphonae_pulsus;
    porta.ctx       = pa;
    redde psalterium_montare((PsalteriumMontatio*)sedes, piscina,
        intern,
        repo, id, argumentum, latitudo, altitudo, &porta,
        soni->systemata);
}

interior VicusPulsus
psalterium_pulsare_in_vico (
    vacuum* ctx)
{
    VicusPulsus p;

    p.mutatum = psalterium_pulsare(ctx);
    p.finitus = FALSUM;
    redde p;
}

interior b32
psalterii_argumentum_ponere (
                 vacuum* ctx,
     constans character* argumentum)
{
    redde psalterium_argumentum_ponere((PsalteriumMontatio*)ctx,
        argumentum);
}

interior vacuum
psalterium_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    PsalteriumMontatio* m = (PsalteriumMontatio*)montatio;

    f->actiones       = m->actiones;
    f->figurae        = m->figurae;
    f->componere      = psalterium_componere;
    f->componere_ctx  = m;
    f->pulsare        = psalterium_pulsare_in_vico;
    f->pulsare_ctx    = m;
    f->mora           = psalterium_mora;
    f->ramus          = &m->ramus;
    /* Esc quod index non consumpsit (visus psalmi id consumit: ad
     * indicem): latus prius */
    f->effugium_redit         = VERUM;
    f->argumentum_ponere      = psalterii_argumentum_ponere;
    f->argumentum_ponere_ctx  = m;
    f->semitam_secuta         = psalterium_semitam_secuta;
    f->semitam_secuta_ctx     = m;
    /* D5: argumentum ("109,8 G") statum ponit, non identitatem - aliter
     * initium novum argumentum iterum applicat et tonum postea
     * electum delet (recensio finalis) */
    f->argumentum_transiens  = VERUM;
    f->locus_titulus         = psalterium_titulus;
    f->locus_titulus_ctx     = m;
}

/* $psalterium, $psalterium(109), $psalterium(109, 8 G) (spec III.3):
 * argumenta "109,8 G" iuncta, psalterium_argumentum_legere iudicat
 * (vitium in linea status), latus frontale accipit
 * (vicus_acervo_mutare; nullum: montatur) */
interior b32
psalterium_iussum (
    constans Iussum* iussum,
             vacuum* ctx,
            Piscina* piscina,
     IussumEffectus* effectus)
{
        ContextusSoni* soni = (ContextusSoni*)ctx;
    ChordaAedificator* causa;
               chorda  argumentum;
               chorda  signum;
                  s32  psalmus;

    si (iussum->numerus_argumentorum > II)
    {
        effectus->error = chorda_ex_literis(
            "psalterium: psalm number 1-150 and a tone (109, 8 G)",
            piscina);
        redde VERUM;
    }
    argumentum = iussum->numerus_argumentorum >= I
        ? iussum->argumenta[ZEPHYRUM] : chorda_ex_literis("", piscina);
    si (iussum->numerus_argumentorum == II)
    {
        argumentum = chorda_concatenare(chorda_concatenare(argumentum,
            chorda_ex_literis(",", piscina), piscina),
            iussum->argumenta[I], piscina);
    }
    causa = chorda_aedificator_creare(piscina, LXIV);
    si (   !causa
        || !psalterium_argumentum_legere(argumentum, piscina, &psalmus,
               &signum, causa))
    {
        effectus->error = causa ? chorda_aedificator_finire(causa)
            : chorda_ex_literis("psalterium: psalm number 1-150",
            piscina);
        redde VERUM;
    }
    si (   !soni || !soni->vicus
        || !vicus_acervo_mutare(soni->vicus, "psalterium",
               chorda_ut_cstr(argumentum, piscina)))
    {
        effectus->error = chorda_ex_literis(
            "psalterium: aperiri non potest", piscina);
    }
    redde VERUM;
}


/* ==================================================
 * Admonitiones (colloquia-plan T4a)
 * ================================================== */

/* index communis (centra omnia), sequax (solum post
 * vicus_applicatio_admonitiones_aperire), systema */
nomen structura {
          Admonitiones* index;
    AdmonitionumSequax  sequax;
                   b32  sequitur;     /* sequax initiatus */
                   b32  applicatae;   /* lectae_ad radicis applicata */
                   s32  non_lectae;   /* scriptum ultimum; -1 nullum */
       StatusSystemata* systemata;
               Piscina* piscina;
                 Vicus* vicus;      /* T4c: saltus ad latus */
               Piscina* scheda;     /* T4c: per saltum vacatur */
    /* T5: fons sessionum (si sequitur); multiplexor = exemplar
     * (binarium; socket per sessionem) */
       ColloquiorumFons fons;
            Multiplexor multiplexor;
    /* T6: terminalia - inspectio ultima (ms fenestrae; quies T2b),
     * scheda sua; quies T2: quaestiones list-clients in volatu
     * (QuaestioClientium; NIHIL = nulla) - scheda solum sine
     * quaestionibus vacatur. signum = frontes ad quaestionem ultimam
     * (frontes_signare); confirmanda = quaestio altera post frontes
     * mutatas (ms fenestrae; 0 = nulla) */
                    s64 terminalia_ad;
                    i64 terminalia_signum;
                    s64 terminalia_confirmanda;
    /* comites P8: eventus "tmux" lectus (hamus tmux: fenestra aut
     * panellus mutatus) - quaestio statim, non post V s */
                    b32  terminalia_excitata;
                Piscina* scheda_terminalium;
                    Xar* terminalia_quaestiones;
    /* quies T6c: specula libri praeconii - scriptura vicum
     * expergefacit (NIHIL: platforma sine specula, XVI ms) */
                Specula* specula;
    /* sonus S4: admonitio nova pulsat */
          ContextusSoni* sonus;
    /* nuntii hospitis (toasts solae; nuntium_hospitis): index
     * proprius - centrum, numerus, sonus eos non vident; tempus
     * ultimum (stricte crescens: hora secundorum aequalis ordinem
     * non confundit) */
           Admonitiones* transientes;
                    s64  transiens_ultimum;
                    i32  transientium;
    /* gabc pars II P8: initium vici (ms ab epocha) - eventus
     * "antiphonale" priores (cauda libri in apertione) neglecti */
                    s64 initium_ms;
} ContextusAdmonitionum;

interior s64
nunc_vici (
    vacuum* ctx)
{
    (vacuum)ctx;
    redde (s64)time(NIHIL) * (s64)M;
}

/* nuntius hospitis volans ("Sounds muted"): NUNTIUS in indice
 * transientium (non in centro, non numeratus, sine sono) */
interior b32
nuntium_hospitis (
    ContextusAdmonitionum* ca,
       constans character* titulus)
{
    Admonitio x;
    character id[XXXII];
          s64 nunc;

    si (!ca || !ca->transientes || !titulus)
    {
        redde FALSUM;
    }
    nunc = nunc_vici(NIHIL);
    si (nunc <= ca->transiens_ultimum)
    {
        nunc = ca->transiens_ultimum + I;
    }
    ca->transiens_ultimum = nunc;
    sprintf(id, "vicus:%d", (integer)++ca->transientium);
    memset(&x, ZEPHYRUM, magnitudo(x));
    x.id.datum    = (i8*)id;
    x.id.mensura  = (i32)strlen(id);
    x.fons        = chorda_ex_literis("vicus", ca->piscina);
    x.titulus     = chorda_ex_literis(titulus, ca->piscina);
    x.tempus      = nunc;
    x.gradus      = ADMONITIO_NUNTIUS;
    redde admonitiones_addere(ca->transientes, &x);
}

/* '$sound' -> sonus_mutus vertitur; '$sound(notifications)' ->
 * sonus_admonitionum_mutus. Non consumens (bulla manet); status in
 * nuntio. Sine porta quoque: campi persistentes sunt. */
interior b32
sonus_iussum (
    constans Iussum* iussum,
             vacuum* ctx,
            Piscina* piscina,
     IussumEffectus* effectus)
{
    ContextusAdmonitionum* ca;
                    Vicus* v;
       constans character* campus;
       constans character* titulus;
                      b32  mutus;

    ca  = (ContextusAdmonitionum*)ctx;
    v   = ca->vicus;
    si (iussum->numerus_argumentorum > I)
    {
        effectus->error = chorda_ex_literis(
            "sound: one argument at most (notifications)", piscina);
        redde VERUM;
    }
    si (iussum->numerus_argumentorum == ZEPHYRUM)
    {
        campus   = "sonus_mutus";
        titulus  = "sound";
    }
    alioquin si (chorda_aequalis_literis(iussum->argumenta[ZEPHYRUM],
                 "notifications"))
    {
        campus   = "sonus_admonitionum_mutus";
        titulus  = "notification sounds";
    }
    alioquin
    {
        effectus->error = chorda_concatenare(chorda_ex_literis(
            "sound: unknown argument (notifications): ", piscina),
            iussum->argumenta[ZEPHYRUM], piscina);
        redde VERUM;
    }
    mutus = !veritas_radicis_vici(v, campus);
    si (!vicus_radicem_scribere(v, "sonus.agere", campus,
            mutus ? "verum" : "falsum"))
    {
        redde FALSUM;
    }
    effectus->nuntius = chorda_concatenare(chorda_ex_literis(titulus,
        piscina), chorda_ex_literis(mutus ? " off" : " on", piscina),
        piscina);
    /* nuntius volans: ictus responsum videt (Franus 2026-10-22) */
    (vacuum)nuntium_hospitis(ca, strcmp(campus, "sonus_mutus")
        == ZEPHYRUM
        ? (mutus ? "Sounds muted" : "Sounds unmuted")
        : (mutus ? "Notification sounds muted"
                 : "Notification sounds unmuted"));
    redde VERUM;
}

/* T4c: latus terminalis cuius tty cliens sessionis est; NIHIL si
 * nullum */
interior constans VicusLatus*
latus_adhaerens (
                Vicus* v,
                  Xar* clientes,
               chorda  sessio)
{
                   VicusTabula* t;
                    VicusLatus* l;
    constans MultiplexorCliens* c;
                        chorda  tty;
                           i32  i;
                           s32  k;
                           i32  j;

    per (i = ZEPHYRUM; i < (i32)vicus_numerus_tabularum(v); i++)
    {
        t = vicus_tabula(v, i);
        /* k -1 = sinistrum, deinde acervus */
        per (k = -I; t && k < (s32)xar_numerus(t->acervus); k++)
        {
            l = k < ZEPHYRUM ? &t->sinistrum
                : (VicusLatus*)xar_obtinere(t->acervus, (i32)k);
            si (   !l->montata
                || !chorda_aequalis_literis(l->genus, "terminale"))
            {
                perge;
            }
            tty = terminale_tty((constans TerminaleApplicatio*)
                l->montatio);
            per (j = ZEPHYRUM; tty.mensura > ZEPHYRUM && clientes
                               && j < xar_numerus(clientes); j++)
            {
                c = (constans MultiplexorCliens*)xar_obtinere(clientes,
                    j);
                si (   chorda_aequalis(c->tty, tty)
                    && chorda_aequalis(c->sessio, sessio))
                {
                    redde l;
                }
            }
        }
    }
    redde NIHIL;
}

/* T4c/T5: saltus ad panellum (in servitore; vacuus = ordinarius):
 * panellus in sessione sua eligitur (select-window + select-pane);
 * latus terminalis vici sessioni adhaerens (quavis tabula) ostenditur
 * et focatur; nullum -> terminale novum in acervo tabulae activae
 * "tmux <servitor|-> <sessio>" (petitio). negotia T6 (Franus 11-04):
 * in_tabula = anulus negotii - latus adhaerens alibi NON quaeritur:
 * terminale in acervo tabulae ACTIVAE (praesens in frontem, aliter
 * montatur), tabula numquam mutatur. */
interior b32
saltus_modo (
    ContextusAdmonitionum* ca,
                   chorda  panellus_id,
                   chorda  servitor,
                      b32  in_tabula)
{
                     Multiplexor  mx;
    constans MultiplexorPanellus* panellus;
             constans VicusLatus* l;
                          chorda  sessio;
                          chorda  aperiendum;

    si (   !ca || !ca->scheda || !ca->vicus
        || panellus_id.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    piscina_vacare(ca->scheda);
    memset(&mx, ZEPHYRUM, magnitudo(mx));
    si (servitor.mensura > ZEPHYRUM)
    {
        mx.socket = chorda_ut_cstr(servitor, ca->scheda);
    }
    panellus = multiplexor_panellum_invenire(multiplexor_panelli(&mx,
        ca->scheda), panellus_id);
    si (!panellus)
    {
        redde FALSUM;
    }
    sessio = panellus->sessio;
    (vacuum)multiplexor_panellum_eligere(&mx, panellus->id, ca->scheda);
    l = in_tabula ? NIHIL : latus_adhaerens(ca->vicus,
        multiplexor_clientes(&mx, ca->scheda), sessio);
    si (l)
    {
        redde vicus_latus_focare(ca->vicus, chorda_ut_cstr(l->id,
            ca->scheda));
    }
    aperiendum = chorda_concatenare(chorda_ex_literis(mx.socket
        ? "tmux " : "tmux - ", ca->scheda), chorda_ex_literis(mx.socket
        ? mx.socket : "", ca->scheda), ca->scheda);
    si (mx.socket)
    {
        aperiendum = chorda_concatenare(aperiendum, chorda_ex_literis(
            " ", ca->scheda), ca->scheda);
    }
    aperiendum = chorda_concatenare(aperiendum, sessio, ca->scheda);
    redde vicus_acervo_aperire(ca->vicus, "terminale", chorda_ut_cstr(
        aperiendum, ca->scheda));
}

interior b32
saltus (
    ContextusAdmonitionum* ca,
                   chorda  panellus_id,
                   chorda  servitor)
{
    redde saltus_modo(ca, panellus_id, servitor, FALSUM);
}

/* porta actionis admonitionum: "panellus" -> argumentum "<panellus>
 * <servitor>" -> saltus */
interior b32
admonitionem_agere (
                vacuum* ctx,
    constans Admonitio* x)
{
    chorda panellus;
    chorda servitor;
       i32 i;

    si (   !ctx || !x || !chorda_aequalis_literis(x->actio, "panellus")
        || x->argumentum.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    panellus = x->argumentum;
    per (i = ZEPHYRUM; i < panellus.mensura && panellus.datum[i] != ' ';
         i++)
    {
    }
    servitor.datum    = panellus.datum + i;
    servitor.mensura  = panellus.mensura - i;
    panellus.mensura  = i;
    si (servitor.mensura > ZEPHYRUM)
    {
        servitor.datum++;
        servitor.mensura--;
    }
    redde saltus((ContextusAdmonitionum*)ctx, panellus, servitor);
}

/* T5: porta visus sessionum -> saltus ad panellum sessionis */
interior b32
colloquium_agere (
                 vacuum* ctx,
    constans Colloquium* c)
{
    redde c && saltus((ContextusAdmonitionum*)ctx, c->panellus,
        c->servitor);
}

/* systema "admonitiones" (pulsus vici): lectae ex campo radicis semel,
 * liber omni pulsu (legere_ab: fopen et ftell solum nisi crevit), campi
 * radicis cum mutantur */
interior b32
systema_admonitionum (
     Vicus* v,
    vacuum* ctx)
{
    ContextusAdmonitionum* ca;
       constans Admonitio* nova;
                   chorda* a;
                   chorda  recentissima;
                      s64  lectae_ad;
                      s32  u;
                character  numerus[XVI];
                      b32  mutatum;

    ca       = (ContextusAdmonitionum*)ctx;
    mutatum  = FALSUM;
    nova     = NIHIL;
    si (!ca->sequitur)
    {
        redde FALSUM;
    }
    /* quies T6c: notae speculae exhauriuntur (fossa iterum quieta);
     * liber deinde legitur ut semper - lectio a positione, vilis.
     * comites P7: status sessionum Claude etiam sine latere sessionum
     * (locus terminalis 'terminale/claude/<sessio>') - eventus novi
     * soli, sine tmux */
    si (specula_exhaurire(ca->specula) || !ca->specula)
    {
        (vacuum)colloquia_visus_fontem_legere(&ca->fons);
    }
    si (!ca->applicatae)
    {
        a = insula_attributum(v->repo, "admonitiones_lectae_ad");
        si (a && chorda_ut_s64(*a, &lectae_ad))
        {
            (vacuum)admonitiones_lectas_notare_ad(ca->index, lectae_ad);
        }
        ca->applicatae = VERUM;
    }
    si (   admonitiones_sequi(&ca->sequax, &recentissima) > ZEPHYRUM
        && recentissima.mensura > ZEPHYRUM)
    {
        (vacuum)vicus_radicem_scribere(v, "admonitiones",
            "admonitio_nova", chorda_ut_cstr(recentissima,
            ca->sequax.scheda));
        mutatum = VERUM;
        /* sonus S4: recentissima sola - plures uno pulsu, sonus unus */
        nova = admonitio(ca->index, ZEPHYRUM);
    }
    /* comites P8: hamus tmux nuntiavit - terminalia statim */
    si (eventum_continet(ca->sequax.eventus, "tmux"))
    {
        ca->terminalia_excitata = VERUM;
    }
    sonum_pulsus(ca->sonus, v, nova,
        cantum_recentissimum(ca->sequax.eventus));
    si (antiphonale_eventum_tractare(v, ca->sequax.eventus,
        ca->initium_ms,
            ca->sequax.scheda))
    {
        mutatum = VERUM;
    }
    u = (s32)admonitiones_non_lectae(ca->index);
    si (u != ca->non_lectae)
    {
        sprintf(numerus, "%d", (integer)u);
        (vacuum)vicus_radicem_scribere(v, "admonitiones",
            "admonitiones_non_lectae", numerus);
        ca->non_lectae  = u;
        mutatum         = VERUM;
    }
    redde mutatum;
}

/* quies T6c: liber per speculam - nihil debitum (scriptura
 * expergefacit); sine specula (platforma) pulsus crebri ut olim */
#define MORA_SINE_SPECULA  XVI

interior Mora
admonitiones_morari (
    vacuum* ctx)
{
    constans ContextusAdmonitionum* ca;

    ca = (constans ContextusAdmonitionum*)ctx;
    si (!ca->sequitur)
    {
        redde -I;
    }
    redde ca->specula ? -I : MORA_SINE_SPECULA;
}

interior s32
admonitionum_fossa (
    vacuum* ctx,
       i32* eventus)
{
    constans ContextusAdmonitionum* ca;

    ca        = (constans ContextusAdmonitionum*)ctx;
    *eventus  = REACTOR_LEGERE;
    redde ca->sequitur ? specula_fossa(ca->specula) : -I;
}

interior b32
admonitiones_montare_in_vico (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
    ContextusAdmonitionum* ca;
     AdmonitionumMontatio* m;

    (vacuum)volumen;
    (vacuum)argumentum;
    ca  = (ContextusAdmonitionum*)ctx;
    m   = (AdmonitionumMontatio*)sedes;
    si (   !ca
        || !admonitiones_montare(m, piscina, intern, repo, id,
               ca->index, admonitionem_agere, ca, latitudo, altitudo,
               ca->systemata))
    {
        redde FALSUM;
    }
    m->nunc = nunc_vici;
    redde VERUM;
}

interior vacuum
admonitiones_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    AdmonitionumMontatio* m;

    m                 = (AdmonitionumMontatio*)montatio;
    f->actiones       = m->actiones;
    f->figurae        = m->figurae;
    f->componere      = admonitiones_componere;
    f->componere_ctx  = m;
    /* T4d: Esc ad latus prius */
    f->effugium_redit = VERUM;
    /* comites P1 */
    f->locus_titulus  = titulus_admonitionum;
}

/* T4b: volantes (toasts) - stratum vici, index et porta communes */
interior b32
volantes_montare_in_vico (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
    ContextusAdmonitionum* ca;
        VolantiumMontatio* m;

    (vacuum)volumen;
    (vacuum)argumentum;
    ca  = (ContextusAdmonitionum*)ctx;
    m   = (VolantiumMontatio*)sedes;
    si (   !ca
        || !volantes_montare(m, piscina, intern, repo, id, ca->index,
               admonitionem_agere, ca, latitudo, altitudo,
               ca->systemata))
    {
        redde FALSUM;
    }
    m->nunc         = nunc_vici;
    m->transientes  = ca->transientes;
    redde VERUM;
}

/* quies T6d: usque ad exspirationem volantis proximae */
interior Mora
volantes_morari (
    vacuum* ctx)
{
    redde (Mora)volantes_mora((constans VolantiumMontatio*)ctx);
}

interior VicusPulsus
volantes_pulsare_in_vico (
    vacuum* ctx)
{
    VicusPulsus p;

    p.mutatum = volantes_pulsare((VolantiumMontatio*)ctx);
    p.finitus = FALSUM;
    redde p;
}

interior vacuum
volantes_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    VolantiumMontatio* m;

    m                 = (VolantiumMontatio*)montatio;
    f->actiones       = m->actiones;
    f->figurae        = m->figurae;
    f->componere      = volantes_componere;
    f->componere_ctx  = m;
    f->pulsare        = volantes_pulsare_in_vico;
    f->pulsare_ctx    = m;
    f->mora           = volantes_morari;
}

/* T6: cliens tmux cum servitore suo ("-" = ordinarius) */
nomen structura {
    chorda servitor;
    chorda tty;
    chorda sessio;
} ClientisLocus;

/* comites P7: panellus cum servitore suo ("-" = ordinarius) */
nomen structura {
                 chorda servitor;
    MultiplexorPanellus panellus;
} PanellusServitoris;

/* quies T2: list-clients (comites P7: aut list-panes) unius
 * servitoris in volatu */
nomen structura {
     constans character* servitor;
              Processus* processus;
                    b32  panellorum;   /* list-panes */
} QuaestioClientium;

/* quies T2: list-clients (P7: aut list-panes) servitoris ("-" =
 * ordinarius) INCIPITUR, non exspectatur - resultus in pulsu
 * posteriore (clientes_addere, panellos_addere). tmux absens: nulla
 * quaestio (ut olim: nulli clientes) */
interior vacuum
quaestionem_incipere (
                    Xar* quaestiones,
     constans character* servitor,
                    b32  panellorum,
                Piscina* p)
{
          Multiplexor  mx;
            Processus* pr;
    QuaestioClientium* q;

    memset(&mx, ZEPHYRUM, magnitudo(mx));
    si (strcmp(servitor, "-") != ZEPHYRUM)
    {
        mx.socket = servitor;
    }
    pr  = panellorum ? multiplexor_panellos_incipere(&mx, p)
                     : multiplexor_clientes_incipere(&mx, p);
    q   = pr ? (QuaestioClientium*)xar_addere(quaestiones) : NIHIL;
    si (q)
    {
        q->servitor    = servitor;
        q->processus   = pr;
        q->panellorum  = panellorum;
    }
}

/* comites P7: servitorem semel interrogare - list-clients et
 * list-panes (quaesiti: Xar de chorda, servitores iam interrogati;
 * vacuus omittitur) */
interior vacuum
servitorem_quaerere (
         Xar* quaestiones,
         Xar* quaesiti,
      chorda  servitor,
     Piscina* p)
{
     constans character* via;
                 chorda* novus;
                    i32  i;

    si (servitor.mensura == ZEPHYRUM)
    {
        redde;
    }
    per (i = ZEPHYRUM; i < xar_numerus(quaesiti); i++)
    {
        si (chorda_aequalis(*(chorda*)xar_obtinere(quaesiti, i),
                servitor))
        {
            redde;
        }
    }
    novus = (chorda*)xar_addere(quaesiti);
    si (!novus)
    {
        redde;
    }
    *novus  = servitor;
    via     = chorda_ut_cstr(servitor, p);
    quaestionem_incipere(quaestiones, via, FALSUM, p);
    quaestionem_incipere(quaestiones, via, VERUM, p);
}

/* comites P7: quaestio panellorum PARATA metitur; panelli eius cum
 * servitore in panelli (fracta: nulli) */
interior vacuum
panellos_addere (
                           Xar* panelli,
    constans QuaestioClientium* q,
                       Piscina* p)
{
                 ProcessusResultus  r;
                               Xar* l;
                PanellusServitoris* ps;
                               i32  i;

    r = processus_metere(q->processus);
    si (!r.successus || r.codex_exitus != ZEPHYRUM)
    {
        redde;
    }
    l = multiplexor_panellos_legere(r.effusio, p);
    per (i = ZEPHYRUM; l && i < xar_numerus(l); i++)
    {
        ps = (PanellusServitoris*)xar_addere(panelli);
        si (ps)
        {
            ps->servitor  = chorda_ex_literis(q->servitor, p);
            ps->panellus  = *(constans MultiplexorPanellus*)
                xar_obtinere(l, i);
        }
    }
}

/* comites P7: panellus activus fenestrae activae sessionis in
 * servitore dato; NIHIL si nullus */
interior constans MultiplexorPanellus*
panellum_servitoris_activum (
       Xar* panelli,
    chorda  servitor,
    chorda  sessio)
{
    constans PanellusServitoris* ps;
                            i32  i;

    per (i = ZEPHYRUM; panelli && i < xar_numerus(panelli); i++)
    {
        ps = (constans PanellusServitoris*)xar_obtinere(panelli, i);
        si (   ps->panellus.fenestra_activa && ps->panellus.activus
            && chorda_aequalis(ps->servitor, servitor)
            && chorda_aequalis(ps->panellus.sessio, sessio))
        {
            redde &ps->panellus;
        }
    }
    redde NIHIL;
}

/* servitor argumenti "tmux <servitor> <sessio>" ("-" = ordinarius);
 * vacuus si argumentum tmux non est */
interior chorda
servitor_argumenti (
    chorda argumentum)
{
    i32 finis;

    si (   argumentum.mensura                   <= V
        || memcmp(argumentum.datum, "tmux ", V) != ZEPHYRUM)
    {
        redde chorda_sectio(argumentum, ZEPHYRUM, ZEPHYRUM);
    }
    finis = V;
    dum (finis < argumentum.mensura && argumentum.datum[finis] != ' ')
    {
        finis++;
    }
    redde chorda_sectio(argumentum, V, finis);
}

/* chorda in Xar de chorda? */
interior b32
chordam_continet (
       Xar* chordae,
    chorda  quaesita)
{
    i32 i;

    per (i = ZEPHYRUM; chordae && i < xar_numerus(chordae); i++)
    {
        si (chorda_aequalis(*(chorda*)xar_obtinere(chordae, i),
                quaesita))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* quaestio PARATA metitur; clientes eius in loci. VERUM si servitor
 * respondit (exitus 0) - fracta (exitus non 0, mora excessa) nihil
 * de clientibus dicit */
interior b32
clientes_addere (
                           Xar* loci,
    constans QuaestioClientium* q,
                       Piscina* p)
{
             ProcessusResultus  r;
                           Xar* clientes;
    constans MultiplexorCliens* k;
                 ClientisLocus* locus;
                           i32  i;

    r = processus_metere(q->processus);
    si (!r.successus || r.codex_exitus != ZEPHYRUM)
    {
        redde FALSUM;
    }
    clientes = multiplexor_clientes_legere(r.effusio, p);
    per (i = ZEPHYRUM; clientes && i < xar_numerus(clientes); i++)
    {
        k      = (constans MultiplexorCliens*)xar_obtinere(clientes, i);
        locus  = (ClientisLocus*)xar_addere(loci);
        si (locus)
        {
            locus->servitor  = chorda_ex_literis(q->servitor, p);
            locus->tty       = k->tty;
            locus->sessio    = k->sessio;
        }
    }
    redde VERUM;
}

/* T6: latus terminalis cuius tty cliens tmux est argumentum "tmux
 * <servitor|-> <sessio>" servat; detachatum (argumentum tmux sine
 * cliente) tollitur - solum si servitor eius respondit (confirmati:
 * servitores quorum list-clients prospere rediit; quaestio defecta
 * nihil probat, Franus 2026-10-27); argumentum alienum non tangitur.
 * comites P7: memoria loci cuiusque lateris (sessio, fenestra et
 * panellus activi; sine cliente vacua) et fons sessionum Claude */
interior vacuum
terminalia_applicare (
                    Vicus* v,
    ContextusAdmonitionum* ca,
                      Xar* loci,
                      Xar* panelli,
                      Xar* confirmati)
{
    constans ClientisLocus* locus;
    constans ClientisLocus* inventus;
           TerminaleInVico* ti;
               VicusTabula* t;
                VicusLatus* l;
                    chorda  tty;
                    chorda  novum;
                       i32  i;
                       i32  j;
                       s32  k;

    per (i = ZEPHYRUM; loci && i < (i32)vicus_numerus_tabularum(v); i++)
    {
        t = vicus_tabula(v, i);
        /* k -1 = sinistrum, deinde acervus */
        per (k = -I; t && k < (s32)xar_numerus(t->acervus); k++)
        {
            l = k < ZEPHYRUM ? &t->sinistrum
                : (VicusLatus*)xar_obtinere(t->acervus, (i32)k);
            si (   !l->montata || l->finita
                || !chorda_aequalis_literis(l->genus, "terminale"))
            {
                perge;
            }
            tty       = terminale_tty((constans TerminaleApplicatio*)
                l->montatio);
            novum     = chorda_ex_literis("", ca->scheda_terminalium);
            inventus  = NIHIL;
            per (j = ZEPHYRUM; tty.mensura > ZEPHYRUM
                               && j < xar_numerus(loci); j++)
            {
                locus = (constans ClientisLocus*)xar_obtinere(loci, j);
                si (chorda_aequalis(locus->tty, tty))
                {
                    inventus = locus;
                    novum = chorda_concatenare(chorda_concatenare(
                        chorda_ex_literis("tmux ",
                        ca->scheda_terminalium), locus->servitor,
                        ca->scheda_terminalium), chorda_concatenare(
                        chorda_ex_literis(" ", ca->scheda_terminalium),
                        locus->sessio, ca->scheda_terminalium),
                        ca->scheda_terminalium);
                    frange;
                }
            }
            /* comites P7: memoria loci (ante 'alienum non tangitur') */
            ti        = (TerminaleInVico*)l->montatio;
            ti->fons  = &ca->fons;
            /* sine cliente, servitore argumenti non respondente:
             * ignotum - argumentum et memoria manent */
            si (   !inventus
                && servitor_argumenti(l->argumentum).mensura > ZEPHYRUM
                && !chordam_continet(confirmati,
                       servitor_argumenti(l->argumentum)))
            {
                perge;
            }
            memoriam_tmux_ponere(&ti->memoria,
                inventus ? inventus->servitor : novum,
                inventus ? inventus->sessio : novum,
                inventus ? panellum_servitoris_activum(panelli,
                    inventus->servitor, inventus->sessio) : NIHIL);
            /* argumentum non-tmux (alienum) non tangitur */
            si (   novum.mensura == ZEPHYRUM
                && !chorda_incipit(l->argumentum, chorda_ex_literis(
                       "tmux ", ca->scheda_terminalium)))
            {
                perge;
            }
            si (!chorda_aequalis(novum, l->argumentum))
            {
                (vacuum)vicus_latus_argumentum_ponere(v, chorda_ut_cstr(
                    l->id, ca->scheda_terminalium),
                    chorda_ut_cstr(novum,
                    ca->scheda_terminalium));
            }
        }
    }
}

/* systema "terminalia" (T6, per V s): clientes tmux omnium
 * servitorum (servitores sessionum ex praeconio priores, ordinarius
 * ultimus - argumentum saltus, socket plenus, manet), deinde
 * terminalia_applicare. quies T2: nullus tmux sine latere terminali
 * (nec mora consumitur: latus novum statim inspicitur); quaestiones
 * INCIPIUNTUR et in pulsibus sequentibus pulsantur (numquam
 * exspectantur), resultus cum omnes paratae sunt applicatur */
/* quies T2b: tmux iterum per V s solum latere visibili cum tmux in
 * fronte (sessio intra tmux mutari potest sine signo nostro) */
#define TERMINALIA_MS  ((s64)V * (s64)M)
/* quaestio in volatu: processus pulsandus */
#define MORA_TERMINALIUM_VOLANTIUM  XVI
/* quaestio altera post frontes mutatas: 'tmux attach' in fronte est
 * PAULO ANTE quam cliens apud servitorem inscribitur - quaestio prima
 * eum non videt, et frons iterum non mutatur (vicus_saltus I) */
#define TERMINALIA_CONFIRMATIO_MS  ((s64)M)
/* primus FNV-1a LXIV bitorum (2^40 + 0x1B3), impar: multiplicatio
 * modulo 2^64 bijectio est */
#define MULTIPLICATOR_SIGNI  (((i64)I << XL) + (i64)0x1B3)

/* quies T2b: signum frontium - grex frontalis omnium laterum
 * terminalium vivorum (ordine tabularum); mutatur cum programma
 * incipit aut finit (tmux attach, detach) aut latus aperitur aut
 * clauditur. *numerus = latera terminalia; *tmux_visibile = latus
 * visibile cuius argumentum "tmux ..." est */
interior i64
frontes_signare (
    Vicus* v,
      i32* numerus,
      b32* tmux_visibile)
{
    VicusTabula* t;
    VicusTabula* activa;
     VicusLatus* l;
     VicusLatus* frons;
            i64  signum;
            i32  i;
            s32  k;

    signum          = ZEPHYRUM;
    *numerus        = ZEPHYRUM;
    *tmux_visibile  = FALSUM;
    activa          = vicus_activa(v);
    per (i = ZEPHYRUM; i < (i32)vicus_numerus_tabularum(v); i++)
    {
        t      = vicus_tabula(v, i);
        frons  = t ? vicus_latus(t, VICUS_DEXTRUM) : NIHIL;
        per (k = -I; t && k < (s32)xar_numerus(t->acervus); k++)
        {
            l = k < ZEPHYRUM ? &t->sinistrum
                : (VicusLatus*)xar_obtinere(t->acervus, (i32)k);
            si (   !l->montata || l->finita
                || !chorda_aequalis_literis(l->genus, "terminale"))
            {
                perge;
            }
            (*numerus)++;
            /* (signum ^ grex) * impar: gradus quisque bijectio (i64
             * insignatum, circuitio definita) - mutatio frontis
             * CUIUSVIS lateris signum mutat. Olim signum * 2^20 + grex:
             * post IV latera posteriora latus prius totum excidebat
             * (Franus 2026-10-27, X latera: tmux manu non notatum) */
            signum = (signum ^ (i64)(insignatus integer)
                terminale_grex_frontalis(
                    (constans TerminaleApplicatio*)l->montatio))
                * MULTIPLICATOR_SIGNI;
            si (   t == activa && (k < ZEPHYRUM || l == frons)
                && l->argumentum.mensura > IV
                && memcmp(l->argumentum.datum, "tmux ", V)
                   == ZEPHYRUM)
            {
                *tmux_visibile = VERUM;
            }
        }
    }
    redde signum;
}

/* quies T2b: quaestio debita? frontes mutatae (aut latus primum;
 * *mutatae), confirmatio debita, eventus "tmux" lectus (comites P8:
 * hamus tmux), aut tmux visibilis et V s elapsa. Nullum latus
 * terminale: numquam (T2) */
interior b32
terminalia_debita (
                    Vicus* v,
    ContextusAdmonitionum* ca,
                      i64* signum,
                      b32* mutatae)
{
    i32 numerus;
    b32 tmux_visibile;
    s64 nunc;

    *signum   = frontes_signare(v, &numerus, &tmux_visibile);
    *mutatae  = FALSUM;
    si (numerus == ZEPHYRUM)
    {
        ca->terminalia_signum       = ZEPHYRUM;
        ca->terminalia_confirmanda  = ZEPHYRUM;
        ca->terminalia_excitata     = FALSUM;
        redde FALSUM;
    }
    nunc      = fenestra_tempus_ms();
    *mutatae  = *signum != ca->terminalia_signum;
    redde *mutatae || ca->terminalia_excitata
        || (   ca->terminalia_confirmanda != ZEPHYRUM
            && nunc >= ca->terminalia_confirmanda)
        || (tmux_visibile && nunc - ca->terminalia_ad >= TERMINALIA_MS);
}

interior b32
systema_terminalium (
     Vicus* v,
    vacuum* ctx)
{
    ContextusAdmonitionum* ca;
                      Xar* loci;
                      Xar* panelli;
                      Xar* confirmati;
                   chorda* confirmatus;
                      Xar* quaestiones;
                      Xar* quaesiti;
                      Xar* sessiones;
        QuaestioClientium* q;
              VicusTabula* tab;
               VicusLatus* l;
                      s32  k;
                      i64  signum;
                      b32  mutatae;
                      b32  paratae;
                      i32  i;

    ca = (ContextusAdmonitionum*)ctx;
    si (!ca->sequitur || !ca->scheda_terminalium)
    {
        redde FALSUM;
    }
    quaestiones = ca->terminalia_quaestiones;
    si (quaestiones)
    {
        paratae = VERUM;
        per (i = ZEPHYRUM; i < xar_numerus(quaestiones); i++)
        {
            q = (QuaestioClientium*)xar_obtinere(quaestiones, i);
            si (processus_pulsare(q->processus) != PROCESSUS_PARATUS)
            {
                paratae = FALSUM;
            }
        }
        si (!paratae)
        {
            redde FALSUM;
        }
        loci     = xar_creare(ca->scheda_terminalium,
            (i32)magnitudo(ClientisLocus));
        panelli  = xar_creare(ca->scheda_terminalium,
            (i32)magnitudo(PanellusServitoris));
        confirmati = xar_creare(ca->scheda_terminalium,
            (i32)magnitudo(chorda));
        per (i = ZEPHYRUM; loci && panelli && confirmati
                           && i < xar_numerus(quaestiones); i++)
        {
            q = (QuaestioClientium*)xar_obtinere(quaestiones, i);
            si (q->panellorum)
            {
                panellos_addere(panelli, q, ca->scheda_terminalium);
            }
            alioquin si (clientes_addere(loci, q,
                             ca->scheda_terminalium))
            {
                confirmatus = (chorda*)xar_addere(confirmati);
                si (confirmatus)
                {
                    *confirmatus = chorda_ex_literis(q->servitor,
                        ca->scheda_terminalium);
                }
            }
        }
        ca->terminalia_quaestiones = NIHIL;
        si (loci && panelli && confirmati)
        {
            terminalia_applicare(v, ca, loci, panelli, confirmati);
        }
        redde FALSUM;
    }
    si (!terminalia_debita(v, ca, &signum, &mutatae))
    {
        redde FALSUM;
    }
    ca->terminalia_signum    = signum;
    ca->terminalia_excitata  = FALSUM;
    ca->terminalia_ad        = fenestra_tempus_ms();
    ca->terminalia_confirmanda  = mutatae
        ? ca->terminalia_ad + TERMINALIA_CONFIRMATIO_MS : ZEPHYRUM;
    piscina_vacare(ca->scheda_terminalium);
    quaestiones = xar_creare(ca->scheda_terminalium,
        (i32)magnitudo(QuaestioClientium));
    quaesiti = xar_creare(ca->scheda_terminalium,
        (i32)magnitudo(chorda));
    sessiones = colloquia_status_legere(ca->fons.status,
        ca->scheda_terminalium);
    /* servitores sessionum distincti, (P7) servitores laterum ex
     * argumentis, deinde ordinarius - quisque semel, clientes et
     * panelli */
    per (i = ZEPHYRUM; quaestiones && quaesiti && sessiones
                       && i < xar_numerus(sessiones); i++)
    {
        servitorem_quaerere(quaestiones, quaesiti, ((constans
            Colloquium*)xar_obtinere(sessiones, i))->servitor,
            ca->scheda_terminalium);
    }
    per (i = ZEPHYRUM; quaestiones && quaesiti
                       && i < (i32)vicus_numerus_tabularum(v); i++)
    {
        tab = vicus_tabula(v, i);
        per (k = -I; tab && k < (s32)xar_numerus(tab->acervus); k++)
        {
            l = k < ZEPHYRUM ? &tab->sinistrum
                : (VicusLatus*)xar_obtinere(tab->acervus, (i32)k);
            si (   l->montata && !l->finita
                && chorda_aequalis_literis(l->genus, "terminale"))
            {
                servitorem_quaerere(quaestiones, quaesiti,
                    chorda_ex_literis(((constans TerminaleInVico*)
                    l->montatio)->servitor, ca->scheda_terminalium),
                    ca->scheda_terminalium);
                /* servitor argumenti praesentis (tollendum
                 * confirmatur) */
                servitorem_quaerere(quaestiones, quaesiti,
                    chorda_transcribere(servitor_argumenti(
                    l->argumentum), ca->scheda_terminalium),
                    ca->scheda_terminalium);
            }
        }
    }
    si (quaestiones && quaesiti)
    {
        servitorem_quaerere(quaestiones, quaesiti,
            chorda_ex_literis("-", ca->scheda_terminalium),
            ca->scheda_terminalium);
    }
    ca->terminalia_quaestiones = quaestiones;
    redde FALSUM;
}

/* quies T2b: mora systematis terminalium - XVI dum quaestio volat, 0
 * si frontes mutatae, deinde minimum confirmationis et V s (si tmux
 * visibilis); aliter -1 (fossa pty mutationem frontis cum effusione
 * affert) */
interior Mora
terminalia_morari (
    vacuum* ctx)
{
    ContextusAdmonitionum* ca;
                      i64  signum;
                      i32  numerus;
                      b32  tmux_visibile;
                      s64  reliquum;
                      s64  nunc;
                     Mora  mora;

    ca = (ContextusAdmonitionum*)ctx;
    si (!ca->sequitur || !ca->scheda_terminalium || !ca->vicus)
    {
        redde -I;
    }
    si (ca->terminalia_quaestiones)
    {
        redde MORA_TERMINALIUM_VOLANTIUM;
    }
    signum = frontes_signare(ca->vicus, &numerus, &tmux_visibile);
    si (numerus == ZEPHYRUM)
    {
        redde -I;
    }
    si (signum != ca->terminalia_signum || ca->terminalia_excitata)
    {
        redde ZEPHYRUM;
    }
    nunc = fenestra_tempus_ms();
    mora = -I;
    si (ca->terminalia_confirmanda != ZEPHYRUM)
    {
        reliquum  = ca->terminalia_confirmanda - nunc;
        mora      = reliquum > ZEPHYRUM ? (Mora)reliquum : ZEPHYRUM;
    }
    si (tmux_visibile)
    {
        reliquum = ca->terminalia_ad + TERMINALIA_MS - nunc;
        si (reliquum < ZEPHYRUM)
        {
            reliquum = ZEPHYRUM;
        }
        si (mora < ZEPHYRUM || (Mora)reliquum < mora)
        {
            mora = (Mora)reliquum;
        }
    }
    redde mora;
}

/* T5: visus sessionum - fons communis, saltus. Fons SEMPER datur
 * (latus restitutum in vicus_aperire montatur, ante fontes apertos):
 * nondum initiatus = vacuus, deinde impletur (10-16) */
interior b32
colloquia_montare_in_vico (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
    ContextusAdmonitionum* ca;
     ColloquiorumMontatio* m;

    (vacuum)volumen;
    (vacuum)argumentum;
    ca  = (ContextusAdmonitionum*)ctx;
    m   = (ColloquiorumMontatio*)sedes;
    si (   !ca
        || !colloquia_visus_montare(m, piscina, intern, repo, id,
               &ca->fons, colloquium_agere, ca,
               latitudo, altitudo, ca->systemata))
    {
        redde FALSUM;
    }
    m->nunc = nunc_vici;
    redde VERUM;
}

/* quies T6d: panelli et cursus per V s dum latus visibile */
interior Mora
colloquia_morari (
    vacuum* ctx)
{
    redde (Mora)colloquia_visus_mora(
        (constans ColloquiorumMontatio*)ctx);
}

interior VicusPulsus
colloquia_pulsare_in_vico (
    vacuum* ctx)
{
    VicusPulsus p;

    p.mutatum = colloquia_visus_reficere((ColloquiorumMontatio*)ctx);
    p.finitus = FALSUM;
    redde p;
}

interior vacuum
colloquia_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    ColloquiorumMontatio* m;

    m                 = (ColloquiorumMontatio*)montatio;
    f->actiones       = m->actiones;
    f->figurae        = m->figurae;
    f->componere      = colloquia_visus_componere;
    f->componere_ctx  = m;
    f->pulsare        = colloquia_pulsare_in_vico;
    f->pulsare_ctx    = m;
    f->mora           = colloquia_morari;
    /* T4d: Esc ad latus prius */
    f->effugium_redit = VERUM;
    /* comites P1 */
    f->locus_titulus  = titulus_colloquiorum;
}

/* T10b: mensor pro cursibus currentibus - RHUBARB_MENSOR (probationes,
 * arbores), deinde ~/.bin/mensor si exstat; NIHIL = sine cursibus */
interior constans character*
mensorem_quaerere (
    Piscina* piscina)
{
    constans character* ambitus  = getenv("RHUBARB_MENSOR");
    constans character* domus    = getenv("HOME");
             character* via;

    si (ambitus && ambitus[ZEPHYRUM])
    {
        redde ambitus;
    }
    si (!domus || !domus[ZEPHYRUM])
    {
        redde NIHIL;
    }
    via = (character*)piscina_allocare(piscina, (memoriae_index)
        strlen(domus) + XVI);
    si (!via)
    {
        redde NIHIL;
    }
    sprintf(via, "%s/.bin/mensor", domus);
    redde filum_existit(via) ? via : NIHIL;
}

b32
vicus_applicatio_admonitiones_aperire (
        VicusApplicatio* app,
     constans character* via)
{
    ContextusAdmonitionum* ca;

    si (!app || !app->admonitionum || !via)
    {
        redde FALSUM;
    }
    ca = (ContextusAdmonitionum*)app->admonitionum;
    si (ca->sequitur)
    {
        redde FALSUM;
    }
    ca->sequitur = admonitiones_sequacem_initiare(&ca->sequax,
        ca->piscina, ca->index, via, CCLVI * M)
        && colloquia_visus_fontem_initiare(&ca->fons, ca->piscina, via,
               CCLVI * M, &ca->multiplexor);
    si (ca->sequitur)
    {
        ca->specula = specula_creare(ca->piscina, via);
        colloquia_visus_fontem_mensorem_ponere(&ca->fons,
            mensorem_quaerere(ca->piscina));
    }
    redde ca->sequitur;
}

vacuum
vicus_applicatio_admonitiones_claudere (
    VicusApplicatio* app)
{
    ContextusAdmonitionum* ca;

    si (!app || !app->admonitionum)
    {
        redde;
    }
    ca = (ContextusAdmonitionum*)app->admonitionum;
    si (!ca->sequitur)
    {
        redde;
    }
    colloquia_visus_fontem_finire(&ca->fons);
    specula_claudere(ca->specula);
    ca->specula   = NIHIL;
    ca->sequitur  = FALSUM;
}


/* ==================================================
 * Applicatio
 * ================================================== */

Volumen*
vicus_volumen_aperire (
       Piscina*  piscina,
           s32   argc,
     character** argv,
           b32*  fumus)
{
    constans character* via_voluminis = NIHIL;
                   s32  i;

    *fumus = FALSUM;
    per (i = I; i < argc; i++)
    {
        si (strcmp(argv[i], "-fumus") == ZEPHYRUM)
        {
            *fumus = VERUM;
        }
        alioquin si (   strcmp(argv[i], "-volumen") == ZEPHYRUM
                     && i + I < argc)
        {
            i++;
            via_voluminis = argv[i];
        }
    }
    si (*fumus)
    {
        redde volumen_temporarium(piscina, "vicus_fumus");
    }
    redde volumen_aperire_aut_creare(piscina,
        via_voluminis ? via_voluminis : "vicus.volumen");
}

vacuum
vicus_applicatio_quaestionis_portam_ponere (
                   VicusApplicatio* app,
    constans VicusPortaQuaestionis* porta)
{
    ContextusQuaestionis* cq;

    si (!app || !app->quaestionis)
    {
        redde;
    }
    cq = (ContextusQuaestionis*)app->quaestionis;
    si (   !porta || !porta->incipere || !porta->pulsare
        || !porta->abrumpere)
    {
        memset(cq, ZEPHYRUM, magnitudo(ContextusQuaestionis));
        redde;
    }
    cq->porta   = *porta;
    cq->posita  = VERUM;
}

vacuum
vicus_applicatio_soni_portam_ponere (
            VicusApplicatio* app,
    constans VicusPortaSoni* porta)
{
    ContextusSoni* soni;

    si (!app || !app->soni)
    {
        redde;
    }
    soni = (ContextusSoni*)app->soni;
    si (   !porta || !porta->pulsare || !porta->agere || !porta->tacere
        || !porta->canere || !porta->vocem_incipere
        || !porta->vocem_ponere || !porta->vocem_dimittere)
    {
        soni->posita = FALSUM;
        redde;
    }
    soni->porta   = *porta;
    soni->posita  = VERUM;
}

vacuum
vicus_applicatio_textus_portam_ponere (
     VicusApplicatio* app,
                 b32 (*porta)(vacuum* ctx, chorda textus),
              vacuum* ctx)
{
    ContextusScribae* cs;

    si (!app || !app->scribae)
    {
        redde;
    }
    cs                    = (ContextusScribae*)app->scribae;
    cs->porta_textus      = porta;
    cs->porta_textus_ctx  = ctx;
}

vacuum
vicus_applicatio_imaginis_portam_ponere (
     VicusApplicatio* app,
        ImagoFructus (*porta)(vacuum* ctx, Piscina* piscina),
              vacuum* ctx)
{
    ContextusPictoris* cp;

    si (!app || !app->pictoris)
    {
        redde;
    }
    cp             = (ContextusPictoris*)app->pictoris;
    cp->porta      = porta;
    cp->porta_ctx  = ctx;
}

/* bibliotheca sanctorum (sancti_visus): corpus UNUM per vicum, pigre
 * apertum ex RHUBARB_SANCTI aut "sancti" (radix repositorii - vicus.sh
 * ibi currit), commune omnibus lateribus; absens = latus "No saints
 * found" dicit */
nomen structura {
                  Vicus* vicus;
                Piscina* piscina;
    InternamentumChorda* intern;
           SanctiCorpus* corpus;
                    b32  temptatum;
        StatusSystemata* systemata;
} ContextusSanctorum;

/* porta hodie sanctorum: horologium vici; nullum = FALSUM */
interior b32
hodie_sanctorum (
    vacuum* ctx,
       s32* mensis,
       s32* dies)
{
          Vicus* v;
    VicusTempus  t;

    v = (Vicus*)ctx;
    si (!v || !v->horologium)
    {
        redde FALSUM;
    }
    memset(&t, ZEPHYRUM, magnitudo(t));
    v->horologium(v->horologium_ctx, &t);
    si (t.mensis < I || t.dies < I)
    {
        redde FALSUM;
    }
    *mensis  = t.mensis;
    *dies    = t.dies;
    redde VERUM;
}

/* corpus pigre apertum (semel temptatum); NIHIL si absens */
interior SanctiCorpus*
corpus_sanctorum (
    ContextusSanctorum* cs)
{
    constans character* directorium;

    si (!cs->temptatum)
    {
        directorium    = getenv("RHUBARB_SANCTI");
        cs->corpus     = sancti_corpus_aperire(directorium
            && directorium[ZEPHYRUM] ? directorium : "sancti",
            cs->piscina, cs->intern);
        cs->temptatum  = VERUM;
    }
    redde cs->corpus;
}

/* D5 S4: corpus pro registro communi (ContextusKalendarii.sancti) */
interior constans SanctiCorpus*
corpus_sanctorum_communis (
    vacuum* ctx)
{
    redde corpus_sanctorum((ContextusSanctorum*)ctx);
}

/* festum generale aut usa? (calendaria visus diei) */
interior b32
festum_diei (
    constans SanctiFestum* f)
{
    redde f->calendarium == SANCTI_CALENDARIUM_GENERALE
        || f->calendarium == SANCTI_CALENDARIUM_USA;
}

/* titulus ordinis calendarii: nomen et aetas ("Thomas Aquinas ·
 * c. 1225–1274"); aetate ignota nomen solum */
interior chorda
_titulum_sancti (
    constans Sanctus* s,
             Piscina* piscina)
{
    chorda aetas;

    aetas = sancti_aetas_textus(s, piscina);
    si (aetas.mensura == ZEPHYRUM)
    {
        redde s->titulus;
    }
    redde chorda_concatenare(chorda_concatenare(s->titulus,
        chorda_ex_literis(" \302\267 ", piscina), piscina), aetas,
        piscina);
}

/* sancti-plan V2: fons dierum calendarii - sancti quorum festum
 * (generale aut usa) in [prima, ultima] cadit;
 * titulus "Thomas Aquinas · c. 1225–1274", referentia = index in
 * corpore; ctx = ContextusSanctorum* */
interior b32
sanctos_legere (
      vacuum* ctx,
        Dies  prima,
        Dies  ultima,
         Xar* exitus,
     Piscina* piscina)
{
    ContextusSanctorum* cs;
          SanctiCorpus* corpus;
                  Dies  dies[XVI];
                   i32  i;
                   i32  j;
                   i32  k;
                   i32  n;

    cs = (ContextusSanctorum*)ctx;
    si (!cs || !exitus)
    {
        redde FALSUM;
    }
    corpus = corpus_sanctorum(cs);
    si (!corpus)
    {
        redde VERUM;   /* bibliotheca absens: dies sine sanctis */
    }
    per (i = ZEPHYRUM; i < sancti_numerus(corpus); i++)
    {
        constans Sanctus* s = sancti_ad_indicem(corpus, i);
                  chorda  titulus;

        titulus.datum    = NIHIL;
        titulus.mensura  = ZEPHYRUM;
        per (j = ZEPHYRUM; j < xar_numerus(s->festa); j++)
        {
            constans SanctiFestum* f = (constans SanctiFestum*)
                xar_obtinere(s->festa, j);

            si (!festum_diei(f))
            {
                perge;
            }
            n = fasti_annuum_expandere(f->mensis, f->dies, prima,
                ultima,
                dies, XVI);
            per (k = ZEPHYRUM; k < n; k++)
            {
                FastiIntroitus* t = (FastiIntroitus*)xar_addere(exitus);

                si (!t)
                {
                    redde FALSUM;
                }
                si (!titulus.datum)
                {
                    titulus = _titulum_sancti(s, piscina);
                }
                memset(t, ZEPHYRUM, magnitudo(FastiIntroitus));
                t->dies        = dies[k];
                t->genus       = chorda_ex_literis("sanctus", piscina);
                t->titulus     = titulus;
                t->referentia  = s->id;
            }
        }
    }
    redde VERUM;
}

/* introitum sancti aperire: latus sanctorum in frontem acervi cum
 * sancto (vicus_acervo_mutare; Esc ad indicem, Ctrl+O calendarium) */
interior b32
sanctum_aperire (
                     vacuum* ctx,
    constans FastiIntroitus* introitus)
{
    ContextusSanctorum* cs;
             character  id[CXXVIII];

    cs = (ContextusSanctorum*)ctx;
    si (   !cs || !introitus
        || introitus->referentia.mensura == ZEPHYRUM
        || introitus->referentia.mensura >= (i32)magnitudo(id))
    {
        redde FALSUM;
    }
    memcpy(id, introitus->referentia.datum,
        (memoriae_index)introitus->referentia.mensura);
    id[introitus->referentia.mensura] = '\0';
    redde vicus_acervo_mutare(cs->vicus, "sancti", id);
}

interior b32
sanctos_montare_in_vico (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
    ContextusSanctorum* cs;

    (vacuum)volumen;
    cs = (ContextusSanctorum*)ctx;
    si (!cs)
    {
        redde FALSUM;
    }
    (vacuum)corpus_sanctorum(cs);
    si (!sancti_visus_montare((SanctorumMontatio*)sedes, piscina,
        intern,
            repo, id, cs->corpus, hodie_sanctorum, cs->vicus, latitudo,
            altitudo, cs->systemata))
    {
        redde FALSUM;
    }
    /* "<id>" sanctum aperit (ignotum: index manet) */
    si (argumentum && argumentum[ZEPHYRUM])
    {
        (vacuum)sancti_visus_argumentum_ponere(
            (SanctorumMontatio*)sedes, argumentum);
    }
    redde VERUM;
}

interior b32
sanctorum_argumentum_ponere (
                 vacuum* ctx,
     constans character* argumentum)
{
    redde sancti_visus_argumentum_ponere((SanctorumMontatio*)ctx,
        argumentum);
}

interior vacuum
sanctos_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    SanctorumMontatio* m;

    m                         = (SanctorumMontatio*)montatio;
    f->actiones               = m->actiones;
    f->figurae                = m->figurae;
    f->componere              = sancti_visus_componere;
    f->componere_ctx          = m;
    f->argumentum_ponere      = sanctorum_argumentum_ponere;
    f->argumentum_ponere_ctx  = m;
    /* semitae R3: historia lateris et $via */
    f->ramus                  = &m->ramus;
    /* Esc quod index non consumpsit (quaestio nulla): latus prius */
    f->effugium_redit         = VERUM;
    /* comites P1: titulus loci = sanctus apertus */
    f->locus_titulus      = sancti_visus_locus_titulus;
    f->locus_titulus_ctx  = m;
    f->advocatum          = sancti_visus_quaestionem_aperire;
    f->advocatum_ctx      = m;
}


/* lector (lector L3): bibliotheca codicum UNA per vicum, pigre aperta
 * ex RHUBARB_CODICES aut ~/.rhubarb/codices, communis omnibus
 * lateribus; positiones in volumine vici */
nomen structura {
                  Vicus* vicus;
                Piscina* piscina;
    InternamentumChorda* intern;
                Volumen* volumen;
      LectorBibliotheca* bibliotheca;
                    b32  temptatum;
        StatusSystemata* systemata;
    /* L5: scheda quaestionis notarum (omni pictura vacatur) */
                Piscina* scheda_notarum;
} ContextusLectoris;

interior LectorBibliotheca*
bibliotheca_lectoris (
    ContextusLectoris* cl)
{
    constans character* directorium;
    constans character* domus;
             character* via;

    si (!cl->temptatum)
    {
        cl->temptatum  = VERUM;
        directorium    = lectiones_ambitus("RHUBARB_CODICES");
        si (!directorium || !directorium[ZEPHYRUM])
        {
            domus = lectiones_ambitus("HOME");
            via   = (character*)piscina_allocare(cl->piscina,
                (memoriae_index)(domus ? strlen(domus) : ZEPHYRUM)
                + XXXII);
            si (!via)
            {
                redde NIHIL;
            }
            sprintf(via, "%s/.rhubarb/codices", domus ? domus : ".");
            directorium = via;
        }
        cl->bibliotheca = lector_bibliotheca_aperire(directorium,
            cl->volumen, cl->piscina, cl->intern);
    }
    redde cl->bibliotheca;
}

/* L5: notas_habet lectoris - liber comitis loci ('comes/' + locus, ut
 * comitem_sequi) in volumine vici lineam saltem unam non vacuam habet
 * (Franus: liber vacuus - comes ante pigritiam creatus, aut notae
 * deletae - non numeratur); lectio sola. Liber absens: exstat solum
 * (via celeris, nullum documentum aperitur) */
interior b32
comitis_notas_habere (
                Volumen* volumen,
    InternamentumChorda* intern,
                Piscina* scheda,
                 chorda  locus)
{
           Xar* lineae;
     character* praefixum;

    si (!scheda || locus.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    piscina_vacare(scheda);
    praefixum = chorda_ut_cstr(chorda_concatenare(chorda_ex_literis(
        "comes/", scheda), locus, scheda), scheda);
    si (!scriba_liber_exstat(volumen, praefixum, scheda))
    {
        redde FALSUM;
    }
    lineae = xar_creare(scheda, (i32)magnitudo(chorda));
    redde lineae && scriba_liber_lineas_legere(scheda, intern, volumen,
        praefixum, I, lineae) && xar_numerus(lineae) > ZEPHYRUM;
}

interior b32
lectoris_notas_habere (
    vacuum* ctx,
    chorda  locus)
{
    ContextusLectoris* cl = (ContextusLectoris*)ctx;

    redde cl && comitis_notas_habere(cl->volumen, cl->intern,
        cl->scheda_notarum, locus);
}

interior b32
lectorem_montare_in_vico (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
    ContextusLectoris* cl;

    (vacuum)volumen;
    cl = (ContextusLectoris*)ctx;
    si (   !cl
        || !lector_montare((LectorMontatio*)sedes, piscina, intern,
        repo,
               id, bibliotheca_lectoris(cl), latitudo, altitudo,
               cl->systemata))
    {
        redde FALSUM;
    }
    si (!cl->scheda_notarum)
    {
        cl->scheda_notarum = piscina_generare_dynamicum("lector_notae",
            IV * M);
    }
    ((LectorMontatio*)sedes)->notas_habet      = lectoris_notas_habere;
    ((LectorMontatio*)sedes)->notas_habet_ctx  = cl;
    /* URI, identitas libri (liber ad positionem suam); mala:
     * bibliotheca manet */
    si (argumentum && argumentum[ZEPHYRUM])
    {
        (vacuum)lector_argumentum_ponere((LectorMontatio*)sedes,
            argumentum);
    }
    redde VERUM;
}

interior b32
lectoris_argumentum_ponere (
                 vacuum* ctx,
     constans character* argumentum)
{
    redde lector_argumentum_ponere((LectorMontatio*)ctx, argumentum);
}

interior vacuum
lectorem_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    LectorMontatio* m;

    m                 = (LectorMontatio*)montatio;
    f->actiones       = m->actiones;
    f->figurae        = m->figurae;
    f->componere      = lector_componere;
    f->componere_ctx  = m;
    f->ramus          = &m->ramus;
    /* Esc quod bibliotheca non consumpsit: latus prius */
    f->effugium_redit = VERUM;
    /* $via, historia, restitutio: semita sine capite = positio libri */
    f->argumentum_ponere      = lectoris_argumentum_ponere;
    f->argumentum_ponere_ctx  = m;
    f->semitam_secuta         = lector_semitam_secuta;
    f->semitam_secuta_ctx     = m;
    /* comites: locus paginae (cum capite et pagina), titulus humanus */
    f->locus              = lector_locus;
    f->locus_ctx          = m;
    f->locus_titulus      = lector_locus_titulus;
    f->locus_titulus_ctx  = m;
}


/* ==================================================
 * Navigator (navigator N3.2)
 * ================================================== */

/* bibliotheca articulorum communis omnibus lateribus, in volumine vici
 * pigre aperta (ut lector) */
nomen structura {
                   Vicus* vicus;
                 Piscina* piscina;
     InternamentumChorda* intern;
                 Volumen* volumen;
    NavigatorBibliotheca* bibliotheca;
         StatusSystemata* systemata;
                 Piscina* scheda_notarum;
} ContextusNavigatoris;

interior NavigatorBibliotheca*
bibliotheca_navigatoris (
    ContextusNavigatoris* cn)
{
    si (!cn->bibliotheca && cn->volumen)
    {
        cn->bibliotheca = navigator_bibliotheca_aperire(cn->volumen,
            NIHIL, NIHIL, cn->piscina);
        /* comites sub locis vitiosis (campi alieni, versio absens) ad
         * locum canonicum semel (Franus 2026-10-30; idempotens) */
        si (cn->bibliotheca)
        {
            (vacuum)navigator_comites_sanare(cn->bibliotheca,
                cn->intern, cn->piscina, NIHIL);
        }
    }
    redde cn->bibliotheca;
}

interior b32
navigatoris_notas_habere (
    vacuum* ctx,
    chorda  locus)
{
    ContextusNavigatoris* cn = (ContextusNavigatoris*)ctx;

    redde cn && comitis_notas_habere(cn->volumen, cn->intern,
        cn->scheda_notarum, locus);
}

/* N3.3: reactor vici pro petitionibus (NIHIL ante vicus_reactor_ponere
 * - probationes sine ansa: "Offline") */
interior Reactor*
navigatoris_reactor (
    vacuum* ctx)
{
    ContextusNavigatoris* cn = (ContextusNavigatoris*)ctx;

    redde cn && cn->vicus ? cn->vicus->reactor : NIHIL;
}

interior VicusPulsus
navigatorem_pulsare (
    vacuum* ctx)
{
    VicusPulsus p;

    p.mutatum = navigator_pulsare(ctx);
    p.finitus = FALSUM;
    redde p;
}

/* -1 = nullus pulsus debitus: vicus quiescit; fossae petitionis in
 * reactore vici ansam expergefaciunt */
interior Mora
navigatorem_morari (
    vacuum* ctx)
{
    redde (Mora)navigator_mora(ctx);
}

interior b32
navigatorem_montare_in_vico (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
    ContextusNavigatoris* cn;
       NavigatorMontatio* m;

    (vacuum)volumen;
    cn  = (ContextusNavigatoris*)ctx;
    m   = (NavigatorMontatio*)sedes;
    si (   !cn
        || !navigator_montare(m, piscina, intern, repo, id,
               bibliotheca_navigatoris(cn), latitudo, altitudo,
               cn->systemata))
    {
        redde FALSUM;
    }
    si (!cn->scheda_notarum)
    {
        cn->scheda_notarum = piscina_generare_dynamicum(
            "navigator_notae", IV * M);
    }
    m->notas_habet      = navigatoris_notas_habere;
    m->notas_habet_ctx  = cn;
    m->reactor          = navigatoris_reactor;
    m->reactor_ctx      = cn;
    /* URI aut ULID articuli; mala: index manet */
    si (argumentum && argumentum[ZEPHYRUM])
    {
        (vacuum)navigator_argumentum_ponere(m, argumentum);
    }
    redde VERUM;
}

interior b32
navigatoris_argumentum_ponere (
                 vacuum* ctx,
     constans character* argumentum)
{
    redde navigator_argumentum_ponere((NavigatorMontatio*)ctx,
        argumentum);
}

interior vacuum
navigatorem_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    NavigatorMontatio* m;

    m                 = (NavigatorMontatio*)montatio;
    f->actiones       = m->actiones;
    f->figurae        = m->figurae;
    f->componere      = navigator_componere;
    f->componere_ctx  = m;
    f->ramus          = &m->ramus;
    /* Esc quod index non consumpsit: latus prius */
    f->effugium_redit         = VERUM;
    f->argumentum_ponere      = navigatoris_argumentum_ponere;
    f->argumentum_ponere_ctx  = m;
    f->semitam_secuta         = navigator_semitam_secuta;
    f->semitam_secuta_ctx     = m;
    /* comites: locus paginae cum versione (spec V.11, V.16) */
    f->locus              = navigator_locus;
    f->locus_ctx          = m;
    f->locus_titulus      = navigator_locus_titulus;
    f->locus_titulus_ctx  = m;
    /* N3.3: petitio finita -> pulsus mutatus (recompositio); mora -1
     * ceterum (vicus quies servatur) */
    f->pulsare      = navigatorem_pulsare;
    f->pulsare_ctx  = m;
    f->mora         = navigatorem_morari;
}


/* ==================================================
 * Negotia (negotia-plan T3)
 * ================================================== */

/* Negotia communia omnibus lateribus, in volumine vici pigre aperta
 * (ut navigator); porta: negotium ex indice = anulus tabulae (T5) et
 * latus novum in acervo */
nomen structura {
                 Vicus* vicus;
               Piscina* piscina;
               Volumen* volumen;
               Negotia* negotia;
       StatusSystemata* systemata;
    NegotiaVisusPortae  portae;
    /* T6: fons sessionum et saltus (admonitiones) */
 ContextusAdmonitionum* admonitionum;
    /* paginae T6: anulus renovatus pro (tabula, versio) */
                    s64 anulus_versio;
                 chorda anulus_tabula;
} ContextusNegotiorum;

interior Negotia*
negotia_communia (
    ContextusNegotiorum* cg)
{
    si (!cg->negotia && cg->volumen)
    {
        cg->negotia = negotia_aperire(cg->volumen, NIHIL, NIHIL,
            cg->piscina);
    }
    redde cg->negotia;
}

/* paginae T6: anulus tabulae activae pro negotio id - negotium,
 * colloquia eius (ordine adiunctionis), paginae activitate
 * recentissima prima: adumbratio (seq), T4 pictor (maximum seq et
 * pictor_documentum_ultimum). Positio = latus (genus_frontis,
 * argumentum_frontis) si datum, aliter latus positionis prioris in
 * anulo novo, aliter ZEPHYRUM */
interior b32
anulum_negotii_ponere (
    ContextusNegotiorum* cg,
     constans character* id,
     constans character* genus_frontis,
     constans character* argumentum_frontis)
{
                   Piscina*  scheda;
                       Xar*  cs;
                       Xar*  ps;
    constans NegotiiPagina** paginae;
                       s64*  activitates;
        constans character** genera;
        constans character** argumenta;
               VicusTabula*  t;
                    chorda   negotium;
                    chorda   genus_prius;
                    chorda   argumentum_prius;
                       b32   prius;
                       b32   ok;
                       i32   nc;
                       i32   np;
                       i32   n;
                       i32   k;
                       i32   j;
                       i32   positio;

    t = vicus_activa(cg->vicus);
    si (!t || !negotia_communia(cg))
    {
        redde FALSUM;
    }
    scheda = piscina_generare_dynamicum("anulus_negotii", XVI * M);
    si (!scheda)
    {
        redde FALSUM;
    }
    prius     = vicus_anuli_latus(cg->vicus, t->anulus_positio,
        &genus_prius, &argumentum_prius);
    negotium  = chorda_ex_literis(id, scheda);
    cs        = negotia_colloquia(cg->negotia, negotium, scheda);
    ps        = negotia_paginae(cg->negotia, negotium, scheda);
    nc        = cs ? xar_numerus(cs) : ZEPHYRUM;
    np        = ps ? xar_numerus(ps) : ZEPHYRUM;
    paginae   = (constans NegotiiPagina**)piscina_allocare(scheda,
        (memoriae_index)(np + I) * magnitudo(constans NegotiiPagina*));
    activitates = (s64*)piscina_allocare(scheda,
        (memoriae_index)(np + I) * magnitudo(s64));
    genera    = (constans character**)piscina_allocare(scheda,
        (memoriae_index)(I + nc + np) * magnitudo(constans character*));
    argumenta = (constans character**)piscina_allocare(scheda,
        (memoriae_index)(I + nc + np) * magnitudo(constans character*));
    si (!paginae || !activitates || !genera || !argumenta)
    {
        piscina_destruere(scheda);
        redde FALSUM;
    }
    /* paginae, insertione activitatis decrescente */
    n = ZEPHYRUM;
    per (k = ZEPHYRUM; k < np; k++)
    {
        constans NegotiiPagina* x;
                           s64  act;
                           s64  ultimum;

        x    = (constans NegotiiPagina*)xar_obtinere(ps, k);
        act  = x->seq;
        si (x->genus == NEGOTIA_PAGINA_PICTOR)
        {
            ultimum = pictor_documentum_ultimum(cg->volumen,
                chorda_ut_cstr(chorda_concatenare(chorda_ex_literis(
                "negotia/", scheda), x->id, scheda), scheda), scheda);
            si (ultimum > act)
            {
                act = ultimum;
            }
        }
        alioquin si (x->genus != NEGOTIA_PAGINA_ADUMBRATIO)
        {
            perge;
        }
        per (j = n; j > ZEPHYRUM && activitates[j - I] < act; j--)
        {
            paginae[j]      = paginae[j - I];
            activitates[j]  = activitates[j - I];
        }
        paginae[j]      = x;
        activitates[j]  = act;
        n++;
    }
    genera[ZEPHYRUM]     = "negotia";
    argumenta[ZEPHYRUM]  = id;
    per (k = ZEPHYRUM; k < nc; k++)
    {
        genera[I + k]     = "colloquium";
        argumenta[I + k]  = chorda_ut_cstr(*(chorda*)xar_obtinere(cs,
            k),
            scheda);
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        b32 pictoris;

        pictoris = paginae[k]->genus == NEGOTIA_PAGINA_PICTOR;
        genera[I + nc + k] = pictoris ? "pictor" : "negotia";
        argumenta[I + nc + k]  = chorda_ut_cstr(chorda_concatenare(
            chorda_ex_literis(pictoris ? "negotia/" : "adumbratio/",
            scheda), paginae[k]->id, scheda), scheda);
    }
    n        += I + nc;
    positio  = ZEPHYRUM;
    si (genus_frontis && argumentum_frontis)
    {
        prius        = VERUM;
        genus_prius  = chorda_ex_literis(genus_frontis, scheda);
        argumentum_prius  = chorda_ex_literis(argumentum_frontis,
            scheda);
    }
    per (k = ZEPHYRUM; prius && k < n; k++)
    {
        si (   chorda_aequalis_literis(genus_prius, genera[k])
            && chorda_aequalis_literis(argumentum_prius, argumenta[k]))
        {
            positio = k;
        }
    }
    ok = vicus_anulum_ponere(cg->vicus, genera, argumenta, n, positio);
    piscina_destruere(scheda);
    redde ok;
}

/* paginae T6: systema hospitis - anulus tabulae activae cuius latus
 * primum ("negotia", id) est renovatur cum negotia_versio movetur aut
 * tabula activa mutatur (frons manet: vicus positionem ex fronte
 * legit) */
interior b32
anulum_negotii_renovare (
     Vicus* v,
    vacuum* ctx)
{
    ContextusNegotiorum* cg = (ContextusNegotiorum*)ctx;
            VicusTabula* t;
                 chorda  genus;
                 chorda  argumentum;
                    s64  versio;
              character  id[CXXVIII];

    t = vicus_activa(v);
    si (   !cg || !t || !vicus_anuli_latus(v, ZEPHYRUM, &genus,
               &argumentum)
        || !chorda_aequalis_literis(genus, "negotia")
        || argumentum.mensura == ZEPHYRUM
        || argumentum.mensura >= (i32)magnitudo(id)
        || !negotia_communia(cg))
    {
        redde FALSUM;
    }
    (vacuum)negotia_renovare(cg->negotia);
    versio = negotia_versio(cg->negotia);
    si (   versio == cg->anulus_versio
        && chorda_aequalis(t->id, cg->anulus_tabula))
    {
        redde FALSUM;
    }
    cg->anulus_versio = versio;
    cg->anulus_tabula = t->id;
    memcpy(id, argumentum.datum, (memoriae_index)argumentum.mensura);
    id[argumentum.mensura] = '\0';
    (vacuum)anulum_negotii_ponere(cg, id, NIHIL, NIHIL);
    redde FALSUM;
}

/* M ms solum dum anulus tabulae activae negotii est; aliter -I
 * (otium vici non impeditur) */
interior Mora
anuli_negotii_mora (
    vacuum* ctx)
{
    ContextusNegotiorum* cg = (ContextusNegotiorum*)ctx;
                 chorda  genus;

    redde (   cg && vicus_anuli_latus(cg->vicus, ZEPHYRUM, &genus,
                  NIHIL)
           && chorda_aequalis_literis(genus, "negotia"))
        ? (Mora)M : (Mora)-I;
}

interior b32
negotium_aperire_in_vico (
     vacuum* ctx,
     chorda  negotium)
{
    ContextusNegotiorum* cg = (ContextusNegotiorum*)ctx;
              character  id[CXXVIII];

    si (   !cg || negotium.mensura == ZEPHYRUM
        || negotium.mensura >= (i32)magnitudo(id))
    {
        redde FALSUM;
    }
    memcpy(id, negotium.datum, (memoriae_index)negotium.mensura);
    id[negotium.mensura] = '\0';
    /* T5/T6: anulus tabulae = negotium, colloquia eius (genus
     * virtuale "colloquium"), paginae adumbrationis */
    (vacuum)anulum_negotii_ponere(cg, id, NIHIL, NIHIL);
    redde vicus_acervo_aperire(cg->vicus, "negotia", id);
}

/* negotia-paginae T4: $add-pictor / $add-pictor(titulus) (Franus
 * 2026-11-06) - negotium = anulus tabulae activae a ("negotia", id)
 * incipiens; pagina pictoris conditur, anulus renovatur cum positione
 * in ea, latus in fronte (montatio picturam vacuam condit).
 * Consumitur. */
interior b32
pictorem_addere_iussum (
    constans Iussum* iussum,
             vacuum* ctx,
            Piscina* piscina,
     IussumEffectus* effectus)
{
    ContextusNegotiorum* cg = (ContextusNegotiorum*)ctx;
                 chorda  genus;
                 chorda  negotium;
                 chorda  titulus;
                 chorda  pagina;
              character  id[CXXVIII];
              character  argumentum[CXL];

    si (iussum->numerus_argumentorum > I)
    {
        effectus->error = chorda_ex_literis(
            "add-pictor: one title at most", piscina);
        redde VERUM;
    }
    si (   !cg || !vicus_anuli_latus(cg->vicus, ZEPHYRUM, &genus,
               &negotium)
        || !chorda_aequalis_literis(genus, "negotia")
        || negotium.mensura == ZEPHYRUM
        || negotium.mensura >= (i32)magnitudo(id)
        || !negotia_communia(cg))
    {
        effectus->error = chorda_ex_literis(
            "add-pictor: no project in this tab", piscina);
        redde VERUM;
    }
    memcpy(id, negotium.datum, (memoriae_index)negotium.mensura);
    id[negotium.mensura] = '\0';
    titulus = (   iussum->numerus_argumentorum == I
               && iussum->argumenta[ZEPHYRUM].mensura > ZEPHYRUM)
            ? iussum->argumenta[ZEPHYRUM]
            : chorda_ex_literis("mood board", piscina);
    pagina = negotia_paginam_creare(cg->negotia, chorda_ex_literis(id,
        piscina), NEGOTIA_PAGINA_PICTOR, titulus, chorda_ex_literis("",
        piscina));
    si (   pagina.mensura        == ZEPHYRUM
        || pagina.mensura + VIII >= (i32)magnitudo(argumentum))
    {
        effectus->error = chorda_ex_literis(
            "add-pictor: page not created", piscina);
        redde VERUM;
    }
    sprintf(argumentum, "negotia/%.*s", (integer)pagina.mensura,
        (constans character*)pagina.datum);
    (vacuum)anulum_negotii_ponere(cg, id, "pictor", argumentum);
    si (!vicus_acervo_aperire(cg->vicus, "pictor", argumentum))
    {
        effectus->error = chorda_ex_literis(
            "add-pictor: page not opened", piscina);
    }
    redde VERUM;
}

/* T6: colloquium ex libro praeconii (recentissimum primum); FALSUM si
 * fons nondum apertus aut sessio ignota */
interior b32
colloquium_legere_in_vico (
        vacuum* ctx,
        chorda  sessio,
       Piscina* p,
    Colloquium* out)
{
    ContextusNegotiorum* cg = (ContextusNegotiorum*)ctx;
                    Xar* l;
                    i32  i;

    si (!cg || !cg->admonitionum)
    {
        redde FALSUM;
    }
    l = colloquia_visus_fontis(&cg->admonitionum->fons, p);
    per (i = ZEPHYRUM; l && i < xar_numerus(l); i++)
    {
        constans Colloquium* c = (constans Colloquium*)xar_obtinere(l,
            i);

        si (chorda_aequalis(c->sessio, sessio))
        {
            *out = *c;
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* T6: Resume - terminale "claude <sessio> <via>" (argumenta_terminalis
 * -> tmux new-session -A in via); mandatum malum: nihil */
interior b32
colloquium_resumere_in_vico (
     vacuum* ctx,
     chorda  sessio,
     chorda  via)
{
    ContextusNegotiorum* cg = (ContextusNegotiorum*)ctx;
                 chorda  argumentum;

    si (   !cg || colloquia_mandatum_resumendi(chorda_ut_cstr(sessio,
               cg->piscina), chorda_ut_cstr(via, cg->piscina),
               cg->piscina).mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    argumentum = chorda_concatenare(chorda_ex_literis("claude ",
        cg->piscina), sessio, cg->piscina);
    argumentum = chorda_concatenare(argumentum, chorda_ex_literis(" ",
        cg->piscina), cg->piscina);
    argumentum = chorda_concatenare(argumentum, via, cg->piscina);
    redde vicus_acervo_aperire(cg->vicus, "terminale", chorda_ut_cstr(
        argumentum, cg->piscina));
}

/* T6: aperitor generis virtualis "colloquium" (anulus): panellus tmux
 * notus -> saltus IN TABULA ACTIVA (Franus 11-04: latus dextrum
 * tabulae negotii, numquam tabula alia; saltus ipse tmux interrogat,
 * panellus mortuus FALSUM); aliter charta colloquii */
interior b32
colloquium_aperire_in_vico (
                 vacuum* ctx,
     constans character* argumentum)
{
    ContextusNegotiorum* cg = (ContextusNegotiorum*)ctx;
             Colloquium  c;
                 chorda  sessio;
                 chorda  charta;

    si (!cg || !argumentum || !argumentum[ZEPHYRUM])
    {
        redde FALSUM;
    }
    sessio = chorda_ex_literis(argumentum, cg->piscina);
    si (   colloquium_legere_in_vico(cg, sessio, cg->piscina, &c)
        && c.panellus.mensura > ZEPHYRUM
        && saltus_modo(cg->admonitionum, c.panellus, c.servitor, VERUM))
    {
        redde VERUM;
    }
    charta = chorda_concatenare(chorda_ex_literis("colloquium/",
        cg->piscina), sessio, cg->piscina);
    redde vicus_acervo_aperire(cg->vicus, "negotia", chorda_ut_cstr(
        charta, cg->piscina));
}

interior b32
negotia_montare_in_vico (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
    ContextusNegotiorum* cg;
        NegotiaMontatio* m;

    (vacuum)volumen;
    cg  = (ContextusNegotiorum*)ctx;
    m   = (NegotiaMontatio*)sedes;
    si (   !cg
        || !negotia_visus_montare(m, piscina, intern, repo, id,
               negotia_communia(cg), &cg->portae, latitudo, altitudo,
               cg->systemata))
    {
        redde FALSUM;
    }
    /* id aut suffixum negotii; ignotum: index manet */
    si (argumentum && argumentum[ZEPHYRUM])
    {
        (vacuum)negotia_visus_argumentum_ponere(m, argumentum);
    }
    redde VERUM;
}

interior b32
negotiorum_argumentum_ponere (
                 vacuum* ctx,
     constans character* argumentum)
{
    redde negotia_visus_argumentum_ponere((NegotiaMontatio*)ctx,
        argumentum);
}

/* pulsus per M ms: scripturae aliorum processuum (bin/negotia) */
interior VicusPulsus
negotia_pulsare_in_vico (
    vacuum* ctx)
{
    VicusPulsus p;

    p.mutatum = negotia_visus_reficere((NegotiaMontatio*)ctx);
    p.finitus = FALSUM;
    redde p;
}

interior Mora
negotia_morari (
    vacuum* ctx)
{
    redde (Mora)negotia_visus_mora((constans NegotiaMontatio*)ctx);
}

interior vacuum
negotia_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    NegotiaMontatio* m;

    m                 = (NegotiaMontatio*)montatio;
    f->actiones       = m->actiones;
    f->figurae        = m->figurae;
    f->componere      = negotia_visus_componere;
    f->componere_ctx  = m;
    f->ramus          = &m->ramus;
    /* Esc quod latus non consumpsit (index; negotium ab argumento):
     * latus prius */
    f->effugium_redit         = VERUM;
    f->argumentum_ponere      = negotiorum_argumentum_ponere;
    f->argumentum_ponere_ctx  = m;
    f->locus_titulus          = negotia_visus_locus_titulus;
    f->locus_titulus_ctx      = m;
    /* T6: charta colloquii -> notae colloquii ipsius */
    f->locus        = negotia_visus_locus;
    f->locus_ctx    = m;
    f->pulsare      = negotia_pulsare_in_vico;
    f->pulsare_ctx  = m;
    f->mora         = negotia_morari;
    /* T3b: Cmd+J / Cmd+K in pagina adumbrationis (etiam foco
     * sinistro) */
    f->clavem_sumere      = negotia_visus_clavem_sumere;
    f->clavem_sumere_ctx  = m;
}


/* ==================================================
 * Indagatio (genera-datorum D5, S3b)
 * ================================================== */

/* latus indagationis: index super registro communi calendarii (pigre,
 * latere primo); porta per semitas vici */
nomen structura {
      ContextusKalendarii* kalendarii;
            ContextusViae* via;
                    Vicus* vicus;
                  Piscina* piscina;
} ContextusIndagationis;

/* porta inventi: semita ut $via (vitium omissum: latus manet); liber
 * communis "scriba/<nomen>" nondum semita (S3c): pagina in latere
 * sinistro tabulae activae (Franus 2026-10-22), focus ibi; sinistrum
 * non scriba - ut '$scriba(nomen)' in acervo */
/* comites P5b: inventum comitis ("scriba/<pagina>?liber=comes/..."):
 * visus comitatus dexter ex nota comitis (petitio; semita nulla aut
 * mala - dexter manet), comes in sinistro ad paginam, focus sinister
 * post petitiones (vicus_comitem_ostendere) */
interior b32
comitem_inventum_aperire (
    ContextusIndagationis* ci,
               VicusLatus* sinistrum,
                   chorda  liber,
                   chorda  pagina,
                      i32  linea,
                      i32  columna,
                  Piscina* scheda)
{
      ScribaMontatio* m;
    ContextusScribae* cs;
              chorda  titulus;
              chorda  semita;
              chorda  vitium;

    si (   !sinistrum || !sinistrum->montata
        || !chorda_aequalis_literis(sinistrum->genus, "scriba"))
    {
        redde FALSUM;
    }
    m   = (ScribaMontatio*)sinistrum->montatio;
    cs  = (ContextusScribae*)m->libri_ctx;
    si (!cs)
    {
        redde FALSUM;
    }
    (vacuum)scriba_liber_comitem_legere(scheda, cs->intern, cs->volumen,
        chorda_ut_cstr(liber, scheda), &titulus, &semita);
    si (semita.mensura > ZEPHYRUM)
    {
        (vacuum)semitam_aperire(ci->via, semita, scheda, &vitium);
    }
    redde vicus_comitem_ostendere(ci->vicus, liber, titulus, semita)
        && scriba_paginam_ostendere_ad_cellulam(m, pagina, linea,
               columna);
}

interior b32
inventum_aperire (
     vacuum* ctx,
     chorda  semita)
{
    ContextusIndagationis* ci;
                  Piscina* scheda;
               VicusLatus* sinistrum;
                   chorda  titulus;
                   chorda  vitium;
                   chorda  liber;
                      i32  i;
                      i32  linea;
                      i32  columna;

    ci = (ContextusIndagationis*)ctx;
    si (!ci || !ci->via)
    {
        redde FALSUM;
    }
    scheda = ci->vicus->scheda_semitarum ? ci->vicus->scheda_semitarum
                                         : ci->piscina;
    si (   semita.mensura > VII
        && memcmp(semita.datum, "scriba/", VII) == ZEPHYRUM)
    {
        titulus.datum    = semita.datum + VII;
        titulus.mensura  = semita.mensura - VII;
        /* P5b: "?liber=<praefixum>" - pagina libri comitis; chronica
         * C4b: "?linea=<n>" ante (liber ultimus: praefixum '?' et '&'
         * continere potest) */
        liber.datum    = NIHIL;
        liber.mensura  = ZEPHYRUM;
        linea          = ZEPHYRUM;
        columna        = ZEPHYRUM;
        per (i = ZEPHYRUM; i < titulus.mensura; i++)
        {
            si (titulus.datum[i] == '?')
            {
                liber.datum      = titulus.datum + i + I;
                liber.mensura    = titulus.mensura - i - I;
                titulus.mensura  = i;
                frange;
            }
        }
        si (   liber.mensura > VI
            && memcmp(liber.datum, "linea=", VI) == ZEPHYRUM)
        {
            liber.datum    += VI;
            liber.mensura  -= VI;
            dum (   liber.mensura > ZEPHYRUM
                 && liber.datum[ZEPHYRUM] >= '0'
                 && liber.datum[ZEPHYRUM] <= '9')
            {
                linea = linea * X + (i32)(liber.datum[ZEPHYRUM] - '0');
                liber.datum++;
                liber.mensura--;
            }
            si (   liber.mensura > ZEPHYRUM
                && liber.datum[ZEPHYRUM] == '&')
            {
                liber.datum++;
                liber.mensura--;
            }
        }
        /* chronica C6: "columna=<n>&" post lineam (cellula eventus) */
        si (   liber.mensura > VIII
            && memcmp(liber.datum, "columna=", VIII) == ZEPHYRUM)
        {
            liber.datum    += VIII;
            liber.mensura  -= VIII;
            dum (   liber.mensura > ZEPHYRUM
                 && liber.datum[ZEPHYRUM] >= '0'
                 && liber.datum[ZEPHYRUM] <= '9')
            {
                columna = columna * X + (i32)(liber.datum[ZEPHYRUM]
                    - '0');
                liber.datum++;
                liber.mensura--;
            }
            si (   liber.mensura > ZEPHYRUM
                && liber.datum[ZEPHYRUM] == '&')
            {
                liber.datum++;
                liber.mensura--;
            }
        }
        si (   liber.mensura > VI
            && memcmp(liber.datum, "liber=", VI) == ZEPHYRUM)
        {
            liber.datum    += VI;
            liber.mensura  -= VI;
        }
        alioquin
        {
            liber.mensura = ZEPHYRUM;
        }
        si (!nomen_paginae_validum(titulus))
        {
            redde FALSUM;
        }
        sinistrum = vicus_latus(vicus_activa(ci->vicus),
            VICUS_SINISTRUM);
        si (liber.mensura > ZEPHYRUM)
        {
            redde comitem_inventum_aperire(ci, sinistrum, liber,
                titulus, linea, columna, scheda);
        }
        si (   sinistrum && sinistrum->montata
            && chorda_aequalis_literis(sinistrum->genus, "scriba")
            && scriba_paginam_ostendere_ad_cellulam(
                   (ScribaMontatio*)sinistrum->montatio, titulus,
                   linea, columna))
        {
            redde vicus_focum_ponere(ci->vicus, VICUS_SINISTRUM);
        }
        redde vicus_acervo_aperire(ci->vicus, "scriba",
            chorda_ut_cstr(titulus, scheda));
    }
    redde semitam_aperire(ci->via, semita, scheda, &vitium);
}

interior b32
indagationem_montare_in_vico (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
    ContextusIndagationis* ci;
      ContextusKalendarii* ck;

    (vacuum)volumen;
    ci = (ContextusIndagationis*)ctx;
    ck = ci ? ci->kalendarii : NIHIL;
    si (!ck)
    {
        redde FALSUM;
    }
    agendam_et_registrum_parare(ck);
    si (!ck->index && ck->conspectus)
    {
        ck->index = indagatio_creare(ck->piscina, ck->conspectus);
    }
    si (   !ck->index
        || !indagatio_visus_montare((IndagatioMontatio*)sedes, piscina,
               intern, repo, id, ck->index, inventum_aperire, ci,
               latitudo, altitudo, ck->systemata))
    {
        redde FALSUM;
    }
    si (argumentum && argumentum[ZEPHYRUM])
    {
        (vacuum)indagatio_visus_argumentum_ponere(
            (IndagatioMontatio*)sedes, argumentum);
    }
    redde VERUM;
}

interior b32
indagationis_argumentum_ponere (
                 vacuum* ctx,
     constans character* argumentum)
{
    redde indagatio_visus_argumentum_ponere((IndagatioMontatio*)ctx,
        argumentum);
}

/* advocatum (Cmd+Shift+F, '$search'): prompta cum q currente */
interior b32
indagationem_advocare (
    vacuum* ctx)
{
    redde indagatio_visus_quaestionem_aperire((IndagatioMontatio*)ctx);
}

interior vacuum
indagationem_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    IndagatioMontatio* m;

    m                         = (IndagatioMontatio*)montatio;
    f->actiones               = m->actiones;
    f->figurae                = m->figurae;
    f->componere              = indagatio_visus_componere;
    f->componere_ctx          = m;
    f->argumentum_ponere      = indagationis_argumentum_ponere;
    f->argumentum_ponere_ctx  = m;
    f->ramus                  = &m->ramus;
    /* Esc quod latus non consumpsit (q vacua): latus prius */
    f->effugium_redit         = VERUM;
    /* quaestio in semita servata, non in identitate: latus unum */
    f->argumentum_transiens  = VERUM;
    f->advocatum             = indagationem_advocare;
    f->advocatum_ctx         = m;
    /* comites P1 */
    f->locus_titulus  = titulus_quaestionis;
}

/* '$search': latus advocatur (prompta); '$search(verba)': ut $via,
 * verba in latus (vicus_acervo_mutare; latus novum focum capit,
 * praesens non). Argumenta plura (commata in verbis) iunguntur. */
interior b32
quaerere_iussum (
    constans Iussum* iussum,
             vacuum* ctx,
            Piscina* piscina,
     IussumEffectus* effectus)
{
     Vicus* v;
    chorda  verba;
       i32  i;
       b32  bene;

    v = (Vicus*)ctx;
    si (iussum->numerus_argumentorum == ZEPHYRUM)
    {
        bene = vicus_advocare(v, "indagatio");
    }
    alioquin
    {
        verba = iussum->argumenta[ZEPHYRUM];
        per (i = I; i < (i32)iussum->numerus_argumentorum; i++)
        {
            verba = chorda_concatenare(chorda_concatenare(verba,
                chorda_ex_literis(", ", piscina), piscina),
                iussum->argumenta[i], piscina);
        }
        bene = vicus_acervo_mutare(v, "indagatio",
            chorda_ut_cstr(verba, piscina));
    }
    si (!bene)
    {
        effectus->error = chorda_ex_literis(
            "search: aperiri non potest", piscina);
    }
    redde VERUM;
}


/* ==================================================
 * Chronica (chronica C3)
 * ================================================== */

/* tabula temporum super fontes registri communis (pigre, ut
 * indagatio); hodie ex horologio vici; ctx = ContextusIndagationis
 * (kalendarii fontes, porta domum) */
interior b32
chronicam_montare_in_vico (
                 vacuum* sedes,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
     InsulaRepositorium* repo,
     constans character* id,
     constans character* argumentum,
                    i32  latitudo,
                    i32  altitudo,
                 vacuum* ctx)
{
  ContextusIndagationis* ci;
    ContextusKalendarii* ck;
       ChronicaMontatio* m;

    ci  = (ContextusIndagationis*)ctx;
    ck  = ci ? ci->kalendarii : NIHIL;
    m   = (ChronicaMontatio*)sedes;
    si (!ck)
    {
        redde FALSUM;
    }
    agendam_et_registrum_parare(ck);
    si (   !ck->chronica
        || !chronica_montare(m, piscina, intern, repo, id, ck->chronica,
               volumen, latitudo, altitudo, ck->systemata))
    {
        redde FALSUM;
    }
    m->hodie      = hodie_vici;
    m->hodie_ctx  = ck->vicus;
    /* C4b: domum per portam indagationis (comes: visus comitatus;
     * communis: pagina in sinistro) */
    m->aperire      = inventum_aperire;
    m->aperire_ctx  = ci;
    /* annus aut semita; mala: positio servata manet */
    si (argumentum && argumentum[ZEPHYRUM])
    {
        (vacuum)chronica_argumentum_ponere(m, argumentum);
    }
    redde VERUM;
}

interior b32
chronicae_argumentum_ponere (
                 vacuum* ctx,
     constans character* argumentum)
{
    redde chronica_argumentum_ponere((ChronicaMontatio*)ctx,
        argumentum);
}

interior vacuum
chronicam_describere (
         vacuum* montatio,
    VicusFacies* f)
{
    ChronicaMontatio* m;

    m                         = (ChronicaMontatio*)montatio;
    f->actiones               = m->actiones;
    f->figurae                = m->figurae;
    f->componere              = chronica_componere;
    f->componere_ctx          = m;
    f->ramus                  = &m->ramus;
    f->effugium_redit         = VERUM;
    f->argumentum_ponere      = chronicae_argumentum_ponere;
    f->argumentum_ponere_ctx  = m;
    f->semitam_secuta         = chronica_semitam_secuta;
    f->semitam_secuta_ctx     = m;
    /* comites: liber notarum per annum */
    f->locus              = chronica_locus;
    f->locus_ctx          = m;
    f->locus_titulus      = chronica_locus_titulus;
    f->locus_titulus_ctx  = m;
}


/* chronica C5b: $people / $places (index), $people(Moses) /
 * $places(Egypt) (pagina nominis, nomen effugitum) */
nomen structura {
    Vicus* vicus;
      b32  personae;
} ContextusNominum;

interior b32
nomina_iussum (
    constans Iussum* iussum,
             vacuum* ctx,
            Piscina* piscina,
     IussumEffectus* effectus)
{
    ContextusNominum* cn;
              chorda  titulus;
              chorda  semita;
                 i32  i;

    cn = (ContextusNominum*)ctx;
    si (iussum->numerus_argumentorum == ZEPHYRUM)
    {
        semita = chorda_ex_literis(cn->personae
            ? "chronica/personae" : "chronica/loca", piscina);
    }
    alioquin
    {
        titulus = iussum->argumenta[ZEPHYRUM];
        per (i = I; i < (i32)iussum->numerus_argumentorum; i++)
        {
            titulus = chorda_concatenare(chorda_concatenare(titulus,
                chorda_ex_literis(", ", piscina), piscina),
                iussum->argumenta[i], piscina);
        }
        semita = chronica_locus_nominis(cn->personae,
            chorda_praecidere(titulus), piscina);
    }
    si (!vicus_acervo_mutare(cn->vicus, "chronica",
            chorda_ut_cstr(semita, piscina)))
    {
        effectus->error = chorda_ex_literis(cn->personae
            ? "people: aperiri non potest"
            : "places: aperiri non potest", piscina);
    }
    redde VERUM;
}

interior b32
nomina_registrare (
        IussumRegistrum* r,
                  Vicus* v,
     constans character* verbum,
                    b32  personae,
                Piscina* piscina)
{
    ContextusNominum* cn;

    cn = (ContextusNominum*)piscina_allocare(piscina,
        magnitudo(ContextusNominum));
    si (!cn)
    {
        redde FALSUM;
    }
    cn->vicus     = v;
    cn->personae  = personae;
    redde iussum_registrare(r, verbum, FALSUM, nomina_iussum, cn);
}

/* T4f (colloquia-plan): Cmd+] / Cmd+[ - domus -> admonitiones ->
 * colloquia -> agenda -> indagatio (D5) -> domus */
hic_manens constans character* cyclus_dexter[] = {
    "admonitiones", "colloquia", "calendarium", "indagatio" };
hic_manens constans character* argumenta_cycli[] = {
    NIHIL, NIHIL, "agenda", NIHIL };

b32
vicus_applicatio_aedificare (
        VicusApplicatio* app,
                Piscina* piscina,
    InternamentumChorda* intern,
                Volumen* volumen,
                    i32  latitudo,
                    i32  altitudo)
{
                chorda  causa;
      ContextusScribae* cs;
     ContextusPictoris* cp;
   ContextusKalendarii* ck;
ContextusNomenclatoris* cn;
  ContextusQuaestionis* cq;
 ContextusAdmonitionum* cad;
         ContextusSoni* soni;
    ContextusSanctorum* sanctorum;
     ContextusLectoris* lectoris;
  ContextusNavigatoris* navigatoris;
   ContextusNegotiorum* negotiorum;
 ContextusIndagationis* ci;
       StatusSystemata* systemata;

    si (!app || !piscina || !intern || !volumen)
    {
        redde FALSUM;
    }
    memset(app, ZEPHYRUM, magnitudo(VicusApplicatio));
    app->piscina  = piscina;
    app->intern   = intern;
    app->volumen  = volumen;
    app->vicus    = vicus_creare(piscina, intern, volumen,
        latitudo, altitudo);
    /* S6b: systemata repositorii, communia radici et omnibus
     * lateribus; S7b: vicus_aperire ea creat */
    systemata = (StatusSystemata*)piscina_allocare(piscina,
        magnitudo(StatusSystemata));
    memset(systemata, ZEPHYRUM, magnitudo(StatusSystemata));
    vicus_systemata_ponere(app->vicus, systemata);
    /* S2b: liber paginarum UNUS pro omnibus visibus scribae; paginae
     * novae magnitudine lateris (dimidium cellulis rotundatum, minus
     * margines et status - ut folium S2c) */
    /* S3e: memoria picturarum communis */
    cp = (ContextusPictoris*)piscina_allocare(piscina,
        magnitudo(ContextusPictoris));
    si (cp)
    {
        cp->documenta  = tabula_dispersa_creare_chorda(piscina, XVI);
        cp->porta      = NIHIL;
        cp->porta_ctx  = NIHIL;
        cp->systemata  = systemata;
    }
    app->pictoris = cp;
    /* A2: calendarium - documentum agendae commune */
    ck = (ContextusKalendarii*)piscina_allocare(piscina,
        magnitudo(ContextusKalendarii));
    si (ck)
    {
        memset(ck, ZEPHYRUM, magnitudo(ContextusKalendarii));
        ck->vicus      = app->vicus;
        ck->volumen    = volumen;
        ck->piscina    = piscina;
        ck->intern     = intern;
        ck->systemata  = systemata;
    }
    /* P2: nomenclator - documentum personarum commune */
    cn = (ContextusNomenclatoris*)piscina_allocare(piscina,
        magnitudo(ContextusNomenclatoris));
    si (cn)
    {
        memset(cn, ZEPHYRUM, magnitudo(ContextusNomenclatoris));
        cn->vicus      = app->vicus;
        cn->volumen    = volumen;
        cn->piscina    = piscina;
        cn->intern     = intern;
        cn->systemata  = systemata;
    }
    /* bibliotheca sanctorum - corpus commune, pigre apertum */
    sanctorum = (ContextusSanctorum*)piscina_allocare(piscina,
        magnitudo(ContextusSanctorum));
    si (sanctorum)
    {
        memset(sanctorum, ZEPHYRUM, magnitudo(ContextusSanctorum));
        sanctorum->vicus      = app->vicus;
        sanctorum->piscina    = piscina;
        sanctorum->intern     = intern;
        sanctorum->systemata  = systemata;
    }
    /* lector: bibliotheca codicum communis, pigre aperta */
    lectoris = (ContextusLectoris*)piscina_allocare(piscina,
        magnitudo(ContextusLectoris));
    si (lectoris)
    {
        memset(lectoris, ZEPHYRUM, magnitudo(ContextusLectoris));
        lectoris->vicus      = app->vicus;
        lectoris->piscina    = piscina;
        lectoris->intern     = intern;
        lectoris->volumen    = volumen;
        lectoris->systemata  = systemata;
    }
    /* navigator: bibliotheca articulorum communis, pigre aperta */
    navigatoris = (ContextusNavigatoris*)piscina_allocare(piscina,
        magnitudo(ContextusNavigatoris));
    si (navigatoris)
    {
        memset(navigatoris, ZEPHYRUM, magnitudo(ContextusNavigatoris));
        navigatoris->vicus      = app->vicus;
        navigatoris->piscina    = piscina;
        navigatoris->intern     = intern;
        navigatoris->volumen    = volumen;
        navigatoris->systemata  = systemata;
    }
    /* negotia (T3): communia, pigre aperta in volumine vici */
    negotiorum = (ContextusNegotiorum*)piscina_allocare(piscina,
        magnitudo(ContextusNegotiorum));
    si (negotiorum)
    {
        memset(negotiorum, ZEPHYRUM, magnitudo(ContextusNegotiorum));
        negotiorum->vicus                    = app->vicus;
        negotiorum->piscina                  = piscina;
        negotiorum->volumen                  = volumen;
        negotiorum->systemata                = systemata;
        negotiorum->portae.ctx               = negotiorum;
        negotiorum->portae.negotium_aperire  = negotium_aperire_in_vico;
        negotiorum->portae.colloquium_legere =
            colloquium_legere_in_vico;
        negotiorum->portae.colloquium_resumere =
            colloquium_resumere_in_vico;
    }
    /* D5 S4: registrum commune sanctos quaerit (corpus pigre) */
    si (ck && sanctorum)
    {
        ck->sancti      = corpus_sanctorum_communis;
        ck->sancti_ctx  = sanctorum;
    }
    /* P6: fontes dierum calendarii (natales nomenclatoris) */
    si (ck)
    {
        ck->fontes         = fasti_fontes_creare(piscina);
        /* D5: registrum commune personas nomenclatoris legit */
        ck->nomenclatoris  = cn;
    }
    /* D5: indagatio - index super registro communi calendarii; via
     * (porta) a via_registrare */
    ci = (ContextusIndagationis*)piscina_allocare(piscina,
        magnitudo(ContextusIndagationis));
    si (ci)
    {
        memset(ci, ZEPHYRUM, magnitudo(ContextusIndagationis));
        ci->kalendarii  = ck;
        ci->vicus       = app->vicus;
        ci->piscina     = piscina;
    }
    /* $question: porta nulla donec applicatio fenestrae ponit */
    cq = (ContextusQuaestionis*)piscina_allocare(piscina,
        magnitudo(ContextusQuaestionis));
    si (cq)
    {
        memset(cq, ZEPHYRUM, magnitudo(ContextusQuaestionis));
    }
    app->quaestionis = cq;
    /* T4a: admonitiones - index communis; sequax post
     * vicus_applicatio_admonitiones_aperire */
    cad = (ContextusAdmonitionum*)piscina_allocare(piscina,
        magnitudo(ContextusAdmonitionum));
    si (cad)
    {
        memset(cad, ZEPHYRUM, magnitudo(ContextusAdmonitionum));
        cad->index        = admonitiones_creare(piscina, CC);
        cad->transientes  = admonitiones_creare(piscina, XVI);
        cad->non_lectae   = -I;
        cad->initium_ms   = (s64)time(NIHIL) * M;
        cad->systemata    = systemata;
        cad->piscina      = piscina;
        cad->vicus        = app->vicus;
        cad->scheda      = piscina_generare_dynamicum(
            "admonitiones_saltus", XVI * M);
        cad->scheda_terminalium = piscina_generare_dynamicum(
            "terminalia", XVI * M);
    }
    app->admonitionum = cad;
    si (negotiorum)
    {
        negotiorum->admonitionum = cad;
    }
    /* sonus S4: porta nulla donec applicatio ponit */
    soni = (ContextusSoni*)piscina_allocare(piscina,
        magnitudo(ContextusSoni));
    si (soni)
    {
        memset(soni, ZEPHYRUM, magnitudo(ContextusSoni));
        soni->vicus      = app->vicus;
        soni->systemata  = systemata;
    }
    si (cad)
    {
        cad->sonus = soni;
    }
    app->soni = soni;
    cs = (ContextusScribae*)piscina_allocare(piscina,
        magnitudo(ContextusScribae));
    memset(cs, ZEPHYRUM, magnitudo(ContextusScribae));
    app->scribae   = cs;
    cs->systemata  = systemata;
    cs->liber = scriba_liber_aperire(piscina, intern, volumen,
        folii_columnae(latitudo), folii_lineae(altitudo));
    /* comites P2: libri comites (porta librum_scribae) */
    cs->libri      = tabula_dispersa_creare_chorda(piscina, XVI);
    cs->pendentes  = tabula_dispersa_creare_chorda(piscina, XVI);
    cs->piscina    = piscina;
    cs->intern     = intern;
    cs->volumen    = volumen;
    cs->latitudo   = folii_columnae(latitudo);
    cs->altitudo   = folii_lineae(altitudo);
    /* S3b: iussa omnium visuum scribae */
    cs->iussa = iussum_registrum_creare(piscina);
    si (   !app->vicus || !cs->liber || !cs->iussa
        || !cq
        || !iussum_registrare(cs->iussa, "question", FALSUM,
               quaestionem_iussum, cq)
        || !iussum_registrare(cs->iussa, "dies", VERUM, dies_iussum,
               NIHIL)
        || !soni || !cad || !cad->transientes
        || !iussum_registrare(cs->iussa, "sound", FALSUM, sonus_iussum,
               cad)
        || !aperiens_registrare(cs->iussa, app->vicus, "terminale",
               piscina)
        || !aperiens_registrare(cs->iussa, app->vicus, "scriba",
               piscina)
        || !aperiens_registrare(cs->iussa, app->vicus, "pictor",
               piscina)
        || !aperiens_registrare(cs->iussa, app->vicus, "calendarium",
               piscina)
        || !aperiens_fixum_registrare(cs->iussa, app->vicus, "agenda",
               "calendarium", "agenda", piscina)
        || !aperiens_fixum_registrare(cs->iussa, app->vicus, "contacts",
               "nomenclator", NIHIL, piscina)
        || !cad || !cad->index || !cad->scheda
        || !aperiens_fixum_registrare(cs->iussa, app->vicus,
               "notifications", "admonitiones", NIHIL, piscina)
        || !aperiens_fixum_registrare(cs->iussa, app->vicus,
               "sessions", "colloquia", NIHIL, piscina)
        || !aperiens_fixum_registrare(cs->iussa, app->vicus,
               "theremin", "aetherophonum", NIHIL, piscina)
        /* statuae-plan T9: $models */
        || !aperiens_fixum_registrare(cs->iussa, app->vicus,
               "models", "statuae", NIHIL, piscina)
        /* mundus-plan T10: $world */
        || !aperiens_fixum_registrare(cs->iussa, app->vicus,
               "world", "mundus", NIHIL, piscina)
        /* graphis-plan T8: $scene */
        || !aperiens_fixum_registrare(cs->iussa, app->vicus,
               "scene", "scaena", NIHIL, piscina)
        /* gabc pars II P6: $antiphonale(via) */
        || !iussum_registrare(cs->iussa, "antiphonale", FALSUM,
               antiphonale_iussum, soni)
        /* psalterium planum T7: $psalterium(109, 8 G) */
        || !iussum_registrare(cs->iussa, "psalterium", FALSUM,
               psalterium_iussum, soni)
        || !sanctorum
        || !aperiens_fixum_registrare(cs->iussa, app->vicus, "saints",
               "sancti", NIHIL, piscina)
        /* lector L6: $epubs (bibliotheca), $epubs(id aut URI) */
        || !aperiens_fixum_registrare(cs->iussa, app->vicus, "epubs",
               "lector", NIHIL, piscina)
        /* navigator N3.2: $nav (index), $nav(ULID aut URI) */
        || !navigatoris
        || !aperiens_fixum_registrare(cs->iussa, app->vicus, "nav",
               "navigator", NIHIL, piscina)
        /* negotia T3: $projects (index), $projects(id aut suffixum) */
        || !negotiorum
        || !aperiens_fixum_registrare(cs->iussa, app->vicus, "projects",
               "negotia", NIHIL, piscina)
        /* negotia-paginae T4: $add-pictor(titulus) */
        || !iussum_registrare(cs->iussa, "add-pictor", VERUM,
               pictorem_addere_iussum, negotiorum)
        /* chronica C3: $timeline (annus servatus), $timeline(1274) */
        || !aperiens_fixum_registrare(cs->iussa, app->vicus, "timeline",
               "chronica", NIHIL, piscina)
        || !nomina_registrare(cs->iussa, app->vicus, "people", VERUM,
               piscina)
        || !nomina_registrare(cs->iussa, app->vicus, "places", FALSUM,
               piscina)
        || !ci
        || !via_registrare(cs->iussa, app->vicus, piscina, intern,
               &ci->via)
        || !iussum_registrare(cs->iussa, "search", FALSUM,
               quaerere_iussum, app->vicus)
        || !cyclum_registrare(cs->iussa, app->vicus, "pictor-next", I,
               piscina)
        || !cyclum_registrare(cs->iussa, app->vicus, "pictor-prev", -I,
               piscina)
        || !cyclum_registrare(cs->iussa, app->vicus, "pictor-new",
               ZEPHYRUM, piscina)
        || !vicus_genus_addere(app->vicus, "scriba",
               magnitudo(ScribaMontatio), scribam_montare,
               scribam_describere, cs)
        || !vicus_genus_addere(app->vicus, "pictor",
               magnitudo(LatusPictoris), pictorem_montare,
               pictorem_describere, cp)
        || !vicus_genus_addere(app->vicus, "terminale",
               magnitudo(TerminaleInVico),
               terminale_montare_in_vico, terminale_describere,
               systemata)
        || !ck
        || !vicus_genus_addere(app->vicus, "calendarium",
               magnitudo(KalendariumMontatio),
               kalendarium_montare_in_vico, kalendarium_describere, ck)
        || !cn
        || !ck->fontes
        || !fasti_fontes_addere(ck->fontes, "nomenclator",
               natales_legere, natalem_aperire, cn)
        || !sanctorum
        || !fasti_fontes_addere(ck->fontes, "sancti", sanctos_legere,
               sanctum_aperire, sanctorum)
        || !vicus_genus_addere(app->vicus, "nomenclator",
               magnitudo(NomenclatorMontatio),
               nomenclatorem_montare_in_vico, nomenclatorem_describere,
               cn)
        || !vicus_genus_addere(app->vicus, "admonitiones",
               magnitudo(AdmonitionumMontatio),
               admonitiones_montare_in_vico, admonitiones_describere,
               cad)
        || !vicus_genus_addere(app->vicus, "aetherophonum",
               magnitudo(AetherophoniMontatio),
               aetherophonum_montare_in_vico, aetherophonum_describere,
               soni)
        || !vicus_genus_addere(app->vicus, "antiphonale",
               magnitudo(AntiphonaleMontatio),
               antiphonale_montare_in_vico, antiphonale_describere,
               soni)
        || !vicus_genus_addere(app->vicus, "statuae",
               magnitudo(StatuaeMontatio), statuae_montare_in_vico,
               statuae_describere, soni)
        || !vicus_genus_addere(app->vicus, "mundus",
               magnitudo(MundusLatusMontatio), mundum_montare_in_vico,
               mundum_describere, soni)
        || !vicus_genus_addere(app->vicus, "scaena",
               magnitudo(ScaenaLatusMontatio), scaenam_montare_in_vico,
               scaenam_describere, soni)
        || !vicus_genus_addere(app->vicus, "psalterium",
               magnitudo(PsalteriumMontatio),
               psalterium_montare_in_vico, psalterium_describere,
               soni)
        || !vicus_genus_addere(app->vicus, "sancti",
               magnitudo(SanctorumMontatio), sanctos_montare_in_vico,
               sanctos_describere, sanctorum)
        || !vicus_genus_addere(app->vicus, "lector",
               magnitudo(LectorMontatio), lectorem_montare_in_vico,
               lectorem_describere, lectoris)
        || !vicus_genus_addere(app->vicus, "navigator",
               magnitudo(NavigatorMontatio),
               navigatorem_montare_in_vico,
               navigatorem_describere, navigatoris)
        || !vicus_genus_addere(app->vicus, "negotia",
               magnitudo(NegotiaMontatio), negotia_montare_in_vico,
               negotia_describere, negotiorum)
        || !vicus_aperitorem_addere(app->vicus, "colloquium",
               colloquium_aperire_in_vico, negotiorum)
        || !vicus_genus_addere(app->vicus, "chronica",
               magnitudo(ChronicaMontatio), chronicam_montare_in_vico,
               chronicam_describere, ci)
        || !vicus_genus_addere(app->vicus, "colloquia",
               magnitudo(ColloquiorumMontatio),
               colloquia_montare_in_vico,
               colloquia_describere, cad)
        || !vicus_genus_addere(app->vicus, "indagatio",
               magnitudo(IndagatioMontatio),
               indagationem_montare_in_vico, indagationem_describere,
               ci)
        || !vicus_brevitatem_addere(app->vicus, 'f', (i32)MOD_SHIFT,
               "indagatio")
        || !vicus_cyclum_ponere(app->vicus, cyclus_dexter,
               argumenta_cycli, IV)
        || !vicus_genus_addere(app->vicus, "volantes",
               magnitudo(VolantiumMontatio), volantes_montare_in_vico,
               volantes_describere, cad)
        || !vicus_systema_cum_mora_addere(app->vicus, "admonitiones",
               systema_admonitionum, admonitiones_morari, cad)
        || !vicus_systema_fossam_ponere(app->vicus, "admonitiones",
               admonitionum_fossa)
        || !vicus_systema_cum_mora_addere(app->vicus, "terminalia",
               systema_terminalium, terminalia_morari, cad)
        || !vicus_systema_cum_mora_addere(app->vicus, "sonus",
               systema_soni, soni_morari, soni)
        || !vicus_systema_cum_mora_addere(app->vicus, "anulus_negotii",
               anulum_negotii_renovare, anuli_negotii_mora, negotiorum)
        || !vicus_aperire(app->vicus, INDEX_ORDINARIUS)
        || !vicus_stratum_addere(app->vicus, "volantes"))
    {
        causa = app->vicus ? vicus_causa(app->vicus)
                           : chorda_ex_literis("vicus_creare", piscina);
        fprintf(stderr, "vicus: aperiri non potuit: %.*s\n",
            (int)causa.mensura, causa.datum);
        redde FALSUM;
    }
    /* T4: locus picturae bibliothecae per organa vici (via_registrare
     * ea creavit) */
    cp->organa = ci->via ? (vacuum*)ci->via->organa : NIHIL;
    /* tabula praeterita (genus ignotum, montatio deficiens): nominatur,
     * ceterae currunt */
    causa = vicus_causa(app->vicus);
    si (causa.mensura > ZEPHYRUM)
    {
        fprintf(stderr, "vicus: %.*s\n", (int)causa.mensura,
            causa.datum);
    }
    app->d = dispensator_creare(piscina, intern, app->vicus->repo,
        vicus_actiones(app->vicus), vicus_componere, app->vicus, CCC);
    si (!app->d)
    {
        redde FALSUM;
    }
    vicus_dispensatorem_ligare(app->vicus, app->d);
    /* S5c: dimissio in via eventus */
    si (systemata->dimissio)
    {
        dimissio_dispensatori_ligare(systemata->dimissio, app->d);
    }
    redde VERUM;
}
