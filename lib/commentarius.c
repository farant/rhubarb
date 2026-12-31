/* commentarius.c - vide commentarius.h et lib/commentarius.worklog.md
 *
 * ANULUS PER FILUM: scriptor unus locum implet, deinde caput publicat
 * (atomus.h). Dominus legit usque ad caput; post lectionem caput
 * iterum inspicit, et quod interim obrui potuit abicit. Nulla sera,
 * nulla exspectatio in via calida.
 *
 * PLAGULA: lineae textus, campi spatio divisi, tempora microsecundae a
 * creatione:
 *   commentarius 1 LUDUS NOTA     caput
 *   t ID NOMEN                    titulus (ante usum primum)
 *   l ID NOMEN                    linea (filum)
 *   c US_AB US_AD CAUSA           captura incipit: eventa sequuntur
 *   i LINEA US ID                 spatium incipit
 *   e LINEA US ID                 spatium exspectationis incipit
 *   f LINEA US ID                 spatium finitur
 *   v LINEA US ID VALOR           numerus
 *   m LINEA US OCTETI             in chartam missum
 *   q LINEA US QUADRUM            quadrum incipit
 *   g QUADRUM ID SUBMISSIO_US INITIUM_NS FINIS_NS   charta graphica
 *   k                             captura finita
 *   d QUADRUM US MS_US TYPICUM_US CAUSA EXCESSUS_US CHARTA_US
 *     ALIENUM PROPRIUM OCTETI STETIT_US |
 *     CAUSA EXCESSUS_US PROPRIUM_US ...
 *                                 quadrum tardum; CAUSA est ID
 *   s ...                         summae ad finem (_summam_scribere)
 */
#include "commentarius.h"
#include "atomus.h"
#include "fenestra_tempus.h"
#include "filum.h"
#include "iter_directoria.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ANULUS_DOMINI     262144u    /* potentia binaria */
#define ANULUS_ALIUS      16384u
#define ANULUS_CHARTAE    16384u
#define PROFUNDITAS       XXXII
#define TABULA_INDICUM    MXXIV      /* potentia binaria */
#define TITULUS_MAXIMUS   LXIV
#define TITULI_FIXI       CXXVIII
#define TARDA_PENDENTIA   XXXII
#define CAUSAE_NOTATAE    IV
#define CHARTAE_MEMORIA   LXIV       /* quadra, potentia binaria */
#define VASA              CD         /* dimidiae ms: ad CC ms */
#define SCRIPTURA         (LXIV * MXXIV)
#define LINEA_TEXTUS      CCLVI

#define EVENTA_PER_QUADRUM  DXII
#define QUADRA_MORAE        XII      /* donec charta responderit */
#define SECUNDAE_ANTE       1.0
#define SECUNDAE_POST       0.5
#define SECUNDAE_CAPTURAE   10.0
#define MS_SUPRA_TYPICUM    5.0
#define MS_CHARTAE_TARDA    1.3      /* pars solitae */
#define OCTETI_MULTI        (MXXIV * MXXIV)
#define ALIENUM_GRAVE       D        /* millesimae */
#define QUADRA_INITII       X

enumeratio {
    EVENTUM_INCIPIT = I,
    EVENTUM_EXSPECTAT,
    EVENTUM_FINIT,
    EVENTUM_NUMERUS,
    EVENTUM_MISSUM,
    EVENTUM_QUADRUM
};

/* tituli quos commentarius ipse addit, primi in tabula */
enumeratio {
    TITULUS_NON_NOTATUM = ZEPHYRUM,
    TITULUS_EXSPECTATIO,
    TITULUS_CHARTA,
    TITULUS_MISSA,
    TITULUS_ALIENA,
    TITULI_PROPRII
};

interior constans character* constans NOMINA_PROPRIA[TITULI_PROPRII] = {
    "non notatum",
    "exspectatio sine causa nota",
    "charta graphica occupata",
    "multa in chartam missa",
    "programmata aliena"
};

nomen structura {
                   i64  pulsus;
    constans character* titulus;
                   s32  valor;
                   i32  genus;
} Eventum;

structura CommentariiLinea {
                 Eventum* anulus;
                     i32  larva;
           volatilis i32  caput;         /* scriptor publicat */
                     i32  profunditas;   /* scriptoris */
      constans character* aperti[PROFUNDITAS];
               character  titulus[TITULUS_MAXIMUS];
    /* domini: captura quae scribitur */
                     i32 proximum;
                     i32 ultimum;
};

/* quid de titulo sciatur */
nomen structura {
    character textus[TITULUS_MAXIMUS];
          b32 exspectatio;
          i32 vocationes;
          f64 propria;       /* ms, summa */
          f64 maxima;        /* ms: vocatio longissima, cum filiis */
          f64 solita;        /* ms per quadrum, medium currens */
          i32 tarda;         /* ut causa */
          f64 excessus;
          f64 longissimum;
} Titulus;

nomen structura {
    constans character* monstrator;
                   i32  index;
} Indicium;

nomen structura {
    i32 titulus;
    f64 excessus;
    f64 propria;
} Culpa;

nomen structura {
      i32 quadrum;
      i64 initium;       /* pulsus */
      f64 ms;
      f64 typicum;
    Culpa culpae[CAUSAE_NOTATAE];
      i32 culparum;
      i32 missa;         /* octeti, hoc quadro et priore */
      i32 alienum;
      i32 proprium;
      f64 stetit;        /* ms supra solitum quibus filum principale nec
                          * exspectavit nec cucurrit */
} Tardum;

nomen structura {
      i32 quadrum;
      i32 titulus;
      i64 submissio;
      i64 initium;
      i64 finis;
} Transitus;

nomen structura {
    i32 quadrum;
    f64 ms;              /* unio transituum */
} ChartaQuadri;

structura Commentarius {
                       Piscina* piscina;
              CommentariiLinea  lineae[COMMENTARII_LINEAE_MAXIMAE];
                           i32  linearum;
                       Titulus  tituli[COMMENTARII_TITULI_MAXIMI];
                           i32  titulorum;
                      Indicium  indicia[TABULA_INDICUM];
                           i32  indiciorum;
                     character  fixi[TITULI_FIXI][TITULUS_MAXIMUS];
                           i32  fixorum;
                           i64  origo;            /* pulsus */
                           f64  ms_per_pulsum;
    /* quadrum currens */
                           i32 quadrum;
                           i64 quadri_initium;
                           i32 quadri_index;     /* in anulo domini */
                           f64 typicum;
                           f64 propria[COMMENTARII_TITULI_MAXIMI];
                           f64 fili_ms_per_pulsum;
                           i64 fili_pulsus;     /* ad initium quadri */
                           f64 stetit;
                           f64 stetit_solita;
                           i32 missa;
                           i32 missa_priora;
                           f64 missa_solita;
    /* charta graphica */
                     Transitus* transitus;
                           i32  transituum;       /* caput anuli */
                           i32  transitus_proximus;
                  ChartaQuadri  chartae[CHARTAE_MEMORIA];
                           f64  charta_solita;
    /* tarda quae responsum chartae exspectant */
                        Tardum tarda[TARDA_PENDENTIA];
                           i32 tardorum_caput;
                           i32 tardorum_cauda;
    /* onus machinae */
                  OnusMachinae onus;
                           b32 onus_notum;
                           i32 alienum;
                           i32 proprium;
    /* captura */
                           b32 petita;
                           i64 petita_ab;
                           i64 petita_ad;
                     character petita_causa[TITULUS_MAXIMUS];
                           b32 scribitur;
                           i64 scribenda_ab;
                           i64 scribenda_ad;
                           i32 linea_scripta;
                           i64 scriptum_ad;
                           f64 captum_longissimum;
    /* plagula */
                 FilumScriptor* scriptor;
                     character  via[COMMENTARII_VIA];
                     character  scriptura[SCRIPTURA];
                           i32  scripturae;
                           i32  plagulae_octeti;
    /* summae */
                           i32 vasa[VASA + I];
                           i32 numerus;
                           i32 numerus_tardorum;
                           i32 supra_xxv;
                           i32 supra_l;
                           i32 amissa;
                           f64 longissimum;
                           f64 totum;            /* ms */
            CommentariiQuadrum novissima[COMMENTARII_NOVISSIMA];
                           i32 ultimi_titulus;   /* tardum novissime
                                                   * iudicatum */
                           f64 ultimi_ms;
                           i64 ultimi_pulsus;
};


/* ==================================================
 * Scriptura in plagulam
 * ================================================== */

interior vacuum
_evacuare (
    Commentarius* c)
{
    si (c->scriptor && c->scripturae > ZEPHYRUM)
    {
        si (   !filum_scriptor_octetos_scribere(c->scriptor,
                (constans i8*)c->scriptura, c->scripturae)
            || !filum_scriptor_sync(c->scriptor))
        {
            /* discus plenus: hic desinitur, ludus pergit */
            filum_scriptor_claudere(c->scriptor);
            c->scriptor = NIHIL;
        }
        c->plagulae_octeti += c->scripturae;
    }
    c->scripturae = ZEPHYRUM;
}

interior vacuum
_litterae (
          Commentarius* c,
    constans character* textus)
{
    i32 n = (i32)strlen(textus);

    si (!c->scriptor || n > SCRIPTURA)
    {
        redde;
    }
    si (c->scripturae + n > SCRIPTURA)
    {
        _evacuare(c);
    }
    memcpy(c->scriptura + c->scripturae, textus, (memoriae_index)n);
    c->scripturae += n;
}

/* spatium et numerus: sprintf in milibus eventorum tardius est */
interior vacuum
_numerum_scribere (
    Commentarius* c,
             s64  valor)
{
    character textus[XXXII];
          i32 k = XXXII - I;
          i64 n = valor < ZEPHYRUM ? (i64)ZEPHYRUM - (i64)valor
              : (i64)valor;

    textus[k] = '\0';
    fac
    {
        k--;
        textus[k]  = (character)('0' + (integer)(n % 10u));
        n          /= 10u;
    } dum (n > ZEPHYRUM);
    si (valor < ZEPHYRUM)
    {
        k--;
        textus[k] = '-';
    }
    k--;
    textus[k] = ' ';
    _litterae(c, textus + k);
}

interior s64
_microsecundae (
    constans Commentarius* c,
                      i64  pulsus)
{
    redde pulsus >= c->origo
        ? (s64)((f64)(pulsus - c->origo) * c->ms_per_pulsum * 1000.0)
        : -(s64)((f64)(c->origo - pulsus) * c->ms_per_pulsum * 1000.0);
}

interior f64
_ms_inter (
    constans Commentarius* c,
                      i64  ab,
                      i64  ad)
{
    redde ad > ab ? (f64)(ad - ab) * c->ms_per_pulsum : 0.0;
}

interior i64
_pulsus_ex_secundis (
    constans Commentarius* c,
                      f64  secundae)
{
    redde (i64)(secundae * 1000.0 / c->ms_per_pulsum);
}


/* ==================================================
 * Tituli
 * ================================================== */

/* textus in formam plagulae: lineam et columnas non frangit */
interior vacuum
_titulum_purgare (
             character* meta,
    constans character* textus)
{
    i32 k;

    per (k = ZEPHYRUM; k < TITULUS_MAXIMUS - I && textus[k]; k++)
    {
        meta[k] = (insignatus character)textus[k] < ' ' ? ' '
            : textus[k];
    }
    meta[k] = '\0';
}

interior i32
_titulum_addere (
          Commentarius* c,
    constans character* textus)
{
    character purus[TITULUS_MAXIMUS];
          i32 k;

    _titulum_purgare(purus, textus);
    per (k = ZEPHYRUM; k < c->titulorum; k++)
    {
        si (strcmp(c->tituli[k].textus, purus) == ZEPHYRUM)
        {
            redde k;
        }
    }
    si (c->titulorum >= COMMENTARII_TITULI_MAXIMI)
    {
        redde TITULUS_NON_NOTATUM;
    }
    strcpy(c->tituli[k].textus, purus);
    c->titulorum++;
    _litterae(c, "t");
    _numerum_scribere(c, (s64)k);
    _litterae(c, " ");
    _litterae(c, purus);
    _litterae(c, "\n");
    redde k;
}

/* index tituli ex monstratore; idem textus alibi scriptus idem index */
interior i32
_titulus (
          Commentarius* c,
    constans character* monstrator)
{
    memoriae_index locus;
               i32 index;

    si (!monstrator)
    {
        redde TITULUS_NON_NOTATUM;
    }
    locus = (memoriae_index)monstrator;
    locus = (locus ^ (locus >> VII) ^ (locus >> XVII))
        & (TABULA_INDICUM - I);
    dum (c->indicia[locus].monstrator)
    {
        si (c->indicia[locus].monstrator == monstrator)
        {
            redde c->indicia[locus].index;
        }
        locus = (locus + I) & (TABULA_INDICUM - I);
    }
    index = _titulum_addere(c, monstrator);
    /* tabula numquam impletur: pars vacua ansam finit */
    si (c->indiciorum < TABULA_INDICUM - TABULA_INDICUM / IV)
    {
        c->indicia[locus].monstrator  = monstrator;
        c->indicia[locus].index       = index;
        c->indiciorum++;
    }
    redde index;
}

constans character*
commentarius_titulus (
          Commentarius* c,
    constans character* textus)
{
    character purus[TITULUS_MAXIMUS];
          i32 k;

    si (!c || !textus)
    {
        redde NIHIL;
    }
    _titulum_purgare(purus, textus);
    per (k = ZEPHYRUM; k < c->fixorum; k++)
    {
        si (strcmp(c->fixi[k], purus) == ZEPHYRUM)
        {
            redde c->fixi[k];
        }
    }
    si (c->fixorum >= TITULI_FIXI)
    {
        redde NIHIL;
    }
    strcpy(c->fixi[c->fixorum], purus);
    redde c->fixi[c->fixorum++];
}


/* ==================================================
 * Via calida
 * ================================================== */

interior vacuum
_notare (
      CommentariiLinea* linea,
                   i32  genus,
    constans character* titulus,
                   s32  valor)
{
        i32  caput  = linea->caput;
    Eventum* e      = &linea->anulus[caput & linea->larva];

    e->pulsus   = fenestra_tempus_obtinere_pulsus();
    e->titulus  = titulus;
    e->valor    = valor;
    e->genus    = genus;
    atomus_publicare(&linea->caput, caput + I);
}

interior vacuum
_aperire (
      CommentariiLinea* linea,
                   i32  genus,
    constans character* titulus)
{
    si (linea->profunditas < PROFUNDITAS)
    {
        linea->aperti[linea->profunditas] = titulus;
        _notare(linea, genus, titulus, ZEPHYRUM);
    }
    linea->profunditas++;
}

vacuum
commentarius_incipere (
      CommentariiLinea* linea,
    constans character* titulus)
{
    si (linea)
    {
        _aperire(linea, EVENTUM_INCIPIT, titulus);
    }
}

vacuum
commentarius_exspectare (
      CommentariiLinea* linea,
    constans character* titulus)
{
    si (linea)
    {
        _aperire(linea, EVENTUM_EXSPECTAT, titulus);
    }
}

vacuum
commentarius_finire (
    CommentariiLinea* linea)
{
    si (!linea || linea->profunditas == ZEPHYRUM)
    {
        redde;
    }
    linea->profunditas--;
    si (linea->profunditas < PROFUNDITAS)
    {
        _notare(linea, EVENTUM_FINIT,
            linea->aperti[linea->profunditas], ZEPHYRUM);
    }
}

vacuum
commentarius_numerus (
      CommentariiLinea* linea,
    constans character* titulus,
                   s32  valor)
{
    si (linea)
    {
        _notare(linea, EVENTUM_NUMERUS, titulus, valor);
    }
}

vacuum
commentarius_missum (
    CommentariiLinea* linea,
                 i32  octeti)
{
    si (linea)
    {
        _notare(linea, EVENTUM_MISSUM, NIHIL, (s32)octeti);
    }
}


/* ==================================================
 * Creare
 * ================================================== */

interior b32
_lineam_parare (
      CommentariiLinea* linea,
    constans character* titulus,
                   i32  capacitas,
               Piscina* piscina)
{
    memset(linea, ZEPHYRUM, magnitudo(*linea));
    linea->anulus = (Eventum*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)capacitas * magnitudo(Eventum), VIII);
    si (!linea->anulus)
    {
        redde FALSUM;
    }
    /* paginae nunc tanguntur, non in quadris */
    memset(linea->anulus, ZEPHYRUM,
        (memoriae_index)capacitas * magnitudo(Eventum));
    linea->larva = capacitas - I;
    _titulum_purgare(linea->titulus, titulus);
    redde VERUM;
}

interior integer
_titulos_conferre (
    constans vacuum* a,
    constans vacuum* b)
{
    redde strcmp((constans character*)a, (constans character*)b);
}

/* plagulae vetustissimae delentur: solum quae formam nominis nostri
 * habent ("commentarius-AAAAMMDD-..."), ergo ordo nominum ordo
 * temporum est */
interior vacuum
_veteres_delere (
    constans character* directorium,
               Piscina* piscina)
{
     DirectoriumIterator* iterator;
    DirectoriumIntroitus* introitus;
               character* tituli;
                     i32  numerus = ZEPHYRUM;
                     i32  maximus = COMMENTARII_PLAGULAE * IV;
                     i32  k;

    tituli = (character*)piscina_allocare(piscina,
        (memoriae_index)maximus * CXXVIII);
    iterator = tituli ? directorium_iterator_aperire(directorium,
        piscina) : NIHIL;
    si (!iterator)
    {
        redde;
    }
    dum (   numerus < maximus
         && (introitus = directorium_iterator_proximum(iterator)))
    {
        chorda t = introitus->titulus;

        si (   introitus->genus != INTROITUS_FILUM
            || t.mensura >= CXXVIII || t.mensura < XXX
            || memcmp(t.datum, "commentarius-", XIII) != ZEPHYRUM
            || memcmp(t.datum + t.mensura - IV, ".txt", IV)
               != ZEPHYRUM)
        {
            perge;
        }
        memcpy(tituli + numerus * CXXVIII, t.datum,
            (memoriae_index)t.mensura);
        tituli[numerus * CXXVIII + t.mensura] = '\0';
        numerus++;
    }
    directorium_iterator_claudere(iterator);
    qsort(tituli, (memoriae_index)numerus, CXXVIII, _titulos_conferre);
    /* una nova mox additur */
    per (k = ZEPHYRUM; k + COMMENTARII_PLAGULAE <= numerus; k++)
    {
        character via[COMMENTARII_VIA + CXXVIII];

        sprintf(via, "%.500s/%s", directorium, tituli + k * CXXVIII);
        (vacuum)filum_delere(via);
    }
}

interior vacuum
_plagulam_aperire (
                    Commentarius* c,
    constans CommentariiOptiones* optiones,
                         Piscina* piscina)
{
                   time_t nunc   = time(NIHIL);
    constans structura tm* hora  = localtime(&nunc);
                character dies[XXXII];
                character ludus[XXXII];
                character caput[LINEA_TEXTUS];
                character nota[LXIV];
                      i32 k;

    si (   !optiones->directorium || !optiones->directorium[ZEPHYRUM]
        || strlen(optiones->directorium) > CD || !hora
        || !filum_directorium_creare_cum_parentibus(
               optiones->directorium)
        || strftime(dies, magnitudo(dies), "%Y%m%d-%H%M%S", hora)
           == ZEPHYRUM)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < XXIV && optiones->ludus
         && optiones->ludus[k]; k++)
    {
        character z = optiones->ludus[k];

        ludus[k] = (z >= 'a' && z <= 'z') || (z >= '0' && z <= '9')
            ? z : '_';
    }
    ludus[k] = '\0';
    _veteres_delere(optiones->directorium, piscina);
    /* pulsus infimi duos ludos eiusdem secundae separant */
    sprintf(c->via, "%.400s/commentarius-%s-%s-%04x.txt",
        optiones->directorium, dies, k ? ludus : "ludus",
        (insignatus integer)(c->origo & 0xFFFFu));
    c->scriptor = filum_scriptor_aperire(c->via, FILUM_MODUS_CREARE,
        piscina);
    si (!c->scriptor)
    {
        c->via[ZEPHYRUM] = '\0';
        redde;
    }
    _titulum_purgare(nota, optiones->nota ? optiones->nota : "");
    sprintf(caput, "commentarius 1 %s %s %s\n", k ? ludus : "ludus",
        dies, nota);
    _litterae(c, caput);
}

Commentarius*
commentarius_creare (
    constans CommentariiOptiones* optiones,
                         Piscina* piscina)
{
    Commentarius* c;
             f64  frequentia = fenestra_tempus_obtinere_frequentiam();
             i32  k;

    si (!optiones || !piscina || frequentia <= 0.0)
    {
        redde NIHIL;
    }
    c = (Commentarius*)piscina_allocare_ordinatum(piscina,
        magnitudo(Commentarius), VIII);
    si (!c)
    {
        redde NIHIL;
    }
    memset(c, ZEPHYRUM, magnitudo(*c));
    c->ms_per_pulsum       = 1000.0 / frequentia;
    c->fili_ms_per_pulsum  = onus_fili_ms_per_pulsum();
    c->origo               = fenestra_tempus_obtinere_pulsus();
    c->typicum             = 16.7;
    c->transitus      = (Transitus*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)ANULUS_CHARTAE * magnitudo(Transitus), VIII);
    si (   !c->transitus
        || !_lineam_parare(&c->lineae[ZEPHYRUM], "ludus",
               ANULUS_DOMINI, piscina))
    {
        redde NIHIL;
    }
    c->linearum  = I;
    c->piscina   = piscina;
    _plagulam_aperire(c, optiones, piscina);
    _litterae(c, "l 0 ludus\n");
    per (k = ZEPHYRUM; k < TITULI_PROPRII; k++)
    {
        (vacuum)_titulum_addere(c, NOMINA_PROPRIA[k]);
    }
    _evacuare(c);
    redde c;
}

constans character*
commentarius_via (
    constans Commentarius* c)
{
    redde c && c->via[ZEPHYRUM] ? c->via : NIHIL;
}

CommentariiLinea*
commentarius_linea_domini (
    Commentarius* c)
{
    redde c ? &c->lineae[ZEPHYRUM] : NIHIL;
}

CommentariiLinea*
commentarius_lineam_addere (
          Commentarius* c,
    constans character* titulus)
{
    CommentariiLinea* linea;

    si (!c || !titulus || c->linearum >= COMMENTARII_LINEAE_MAXIMAE)
    {
        redde NIHIL;
    }
    linea = &c->lineae[c->linearum];
    si (!_lineam_parare(linea, titulus, ANULUS_ALIUS, c->piscina))
    {
        redde NIHIL;
    }
    _litterae(c, "l");
    _numerum_scribere(c, (s64)c->linearum);
    _litterae(c, " ");
    _litterae(c, linea->titulus);
    _litterae(c, "\n");
    c->linearum++;
    redde linea;
}


/* ==================================================
 * Charta graphica
 * ================================================== */

vacuum
commentarius_chartam_addere (
                     Commentarius* c,
                              i32  quadrum,
    constans CommentariiTransitus* transitus,
                              i32  numerus)
{
    CommentariiTransitus  ordinati[COMMENTARII_TRANSITUS];
            ChartaQuadri* q;
                     i64  tectum_ad;
                     i64  tegmen = ZEPHYRUM;
                     i32  k;
                     i32  j;

    si (!c || !transitus || numerus == ZEPHYRUM)
    {
        redde;
    }
    si (numerus > COMMENTARII_TRANSITUS)
    {
        numerus = COMMENTARII_TRANSITUS;
    }
    /* ordine initii: unio intervallorum passu uno computatur */
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        per (j = k; j > ZEPHYRUM
             && ordinati[j - I].initium > transitus[k].initium; j--)
        {
            ordinati[j] = ordinati[j - I];
        }
        ordinati[j] = transitus[k];
    }
    tectum_ad = ordinati[ZEPHYRUM].initium;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans CommentariiTransitus* s = &ordinati[k];
                            Transitus* t = &c->transitus[c->transituum
                                & (ANULUS_CHARTAE - I)];
                                  i64 ab = s->initium > tectum_ad
                                      ? s->initium : tectum_ad;

        si (s->finis > ab)
        {
            tegmen     += s->finis - ab;
            tectum_ad  = s->finis;
        }
        t->quadrum    = quadrum;
        t->titulus    = _titulus(c, s->titulus);
        t->submissio  = s->submissio;
        t->initium    = s->initium;
        t->finis      = s->finis;
        c->transituum++;
    }
    q           = &c->chartae[quadrum & (CHARTAE_MEMORIA - I)];
    q->quadrum  = quadrum;
    q->ms       = (f64)tegmen / 1000000.0;
    c->charta_solita += (q->ms - c->charta_solita)
        * (c->charta_solita > 0.0 ? 0.03 : 1.0);
}

/* tempus chartae maximum quadri et duorum priorum: exspectatio
 * schirmi post opus chartae PRIORIS venit */
interior f64
_charta_circa (
    constans Commentarius* c,
                      i32  quadrum)
{
    f64 maximum = 0.0;
    i32 k;

    per (k = ZEPHYRUM; k < III && k < quadrum; k++)
    {
        constans ChartaQuadri* q = &c->chartae[(quadrum - k)
            & (CHARTAE_MEMORIA - I)];

        si (q->quadrum == quadrum - k && q->ms > maximum)
        {
            maximum = q->ms;
        }
    }
    redde maximum;
}


/* ==================================================
 * Quadrum dissolvere: tempora propria titulorum
 * ================================================== */

nomen structura {
    i32 titulus;
    i64 initium;
    i64 filii;
} Apertum;

/* Redde: ms spatiis tecta */
interior f64
_quadrum_dissolvere (
    Commentarius* c,
             i32  ab,
             i32  ad)
{
    constans CommentariiLinea* linea = &c->lineae[ZEPHYRUM];
                      Apertum  acervus[PROFUNDITAS];
                          i32  alti   = ZEPHYRUM;
                          i64  tecta  = ZEPHYRUM;
                          i32  k;

    memset(c->propria, ZEPHYRUM, magnitudo(c->propria));
    c->missa_priora  = c->missa;
    c->missa         = ZEPHYRUM;
    per (k = ab; k != ad; k++)
    {
        constans Eventum* e = &linea->anulus[k & linea->larva];

        si (   (e->genus == EVENTUM_INCIPIT
                || e->genus == EVENTUM_EXSPECTAT)
            && alti < PROFUNDITAS)
        {
            Apertum* a = &acervus[alti];

            a->titulus  = _titulus(c, e->titulus);
            a->initium  = e->pulsus;
            a->filii    = ZEPHYRUM;
            alti++;
            si (e->genus == EVENTUM_EXSPECTAT)
            {
                c->tituli[a->titulus].exspectatio = VERUM;
            }
        }
        alioquin si (e->genus == EVENTUM_FINIT && alti > ZEPHYRUM)
        {
            Apertum* a = &acervus[alti - I];
            Titulus* t = &c->tituli[a->titulus];
                i64  d = e->pulsus - a->initium;
                f64  propria;

            propria = (f64)(d - a->filii) * c->ms_per_pulsum;
            alti--;
            si (alti > ZEPHYRUM)
            {
                acervus[alti - I].filii += d;
            }
            alioquin
            {
                tecta += d;
            }
            c->propria[a->titulus]  += propria;
            t->propria              += propria;
            t->vocationes++;
            si ((f64)d * c->ms_per_pulsum > t->maxima)
            {
                t->maxima = (f64)d * c->ms_per_pulsum;
            }
        }
        alioquin si (e->genus == EVENTUM_MISSUM)
        {
            c->missa += (i32)e->valor;
        }
    }
    redde (f64)tecta * c->ms_per_pulsum;
}

/* quattuor tituli qui solitum suum maxime superant */
interior vacuum
_culpas_quaerere (
    constans Commentarius* c,
                   Tardum* t)
{
    i32 k;

    per (k = ZEPHYRUM; k < c->titulorum; k++)
    {
        f64 excessus = c->propria[k] - c->tituli[k].solita;
        i32 j;

        si (excessus < 0.5)
        {
            perge;
        }
        si (t->culparum < CAUSAE_NOTATAE)
        {
            t->culparum++;
        }
        alioquin si (t->culpae[CAUSAE_NOTATAE - I].excessus >= excessus)
        {
            perge;
        }
        per (j = t->culparum - I;
             j > ZEPHYRUM && t->culpae[j - I].excessus < excessus; j--)
        {
            t->culpae[j] = t->culpae[j - I];
        }
        t->culpae[j].titulus   = k;
        t->culpae[j].excessus  = excessus;
        t->culpae[j].propria   = c->propria[k];
    }
}

/* captura circa [ab, ad] petitur; quae iam pendet extenditur */
interior vacuum
_capturam_petere (
          Commentarius* c,
                   i64  ab,
                   i64  ad,
    constans character* causa)
{
    i64 ante     = _pulsus_ex_secundis(c, SECUNDAE_ANTE);
    i64 post     = _pulsus_ex_secundis(c, SECUNDAE_POST);
    i64 maximum  = _pulsus_ex_secundis(c, SECUNDAE_CAPTURAE);

    si (!c->scriptor)
    {
        redde;
    }
    ab = ab > c->origo + ante ? ab - ante : c->origo;
    si (!c->petita)
    {
        c->petita     = VERUM;
        c->petita_ab  = ab;
        _titulum_purgare(c->petita_causa, causa);
    }
    c->petita_ad = ad + post;
    si (c->petita_ad - c->petita_ab > maximum)
    {
        c->petita_ad = c->petita_ab + maximum;
    }
}

/* cum plagula iam magna est, solum pessima capiuntur */
interior b32
_captura_digna (
    Commentarius* c,
             f64  ms)
{
    b32 digna = c->plagulae_octeti < COMMENTARII_PLAGULA_MAXIMA / II
        || (c->plagulae_octeti < COMMENTARII_PLAGULA_MAXIMA
            && ms * 2.0 > c->captum_longissimum);

    si (digna && ms > c->captum_longissimum)
    {
        c->captum_longissimum = ms;
    }
    redde digna;
}

/* quot ms filum principale nec in spatio exspectationis fuit nec
 * processorem habuit */
interior f64
_stetisse (
    Commentarius* c,
             f64  ms)
{
    i64 pulsus    = onus_fili_pulsus();
    f64 cucurrit  = (f64)(pulsus - c->fili_pulsus)
        * c->fili_ms_per_pulsum;
    i32 k;

    si (c->fili_pulsus == ZEPHYRUM || pulsus <= c->fili_pulsus)
    {
        redde 0.0;
    }
    per (k = ZEPHYRUM; k < c->titulorum; k++)
    {
        si (c->tituli[k].exspectatio)
        {
            ms -= c->propria[k];
        }
    }
    redde ms > cucurrit ? ms - cucurrit : 0.0;
}

interior vacuum
_quadrum_iudicare (
    Commentarius* c,
             i64  nunc)
{
    f64 ms = _ms_inter(c, c->quadri_initium, nunc);
    f64 tecta;
    b32 tardum;
    i32 vas;
    i32 k;

    tecta = _quadrum_dissolvere(c, c->quadri_index,
        c->lineae[ZEPHYRUM].caput);
    c->propria[TITULUS_NON_NOTATUM] += ms > tecta ? ms - tecta : 0.0;
    c->tituli[TITULUS_NON_NOTATUM].propria +=
        ms > tecta ? ms - tecta : 0.0;
    c->stetit  = _stetisse(c, ms);
    vas        = (i32)(ms * 2.0);
    c->vasa[vas < VASA ? vas : VASA]++;
    c->numerus++;
    c->totum += ms;
    si (c->numerus > QUADRA_INITII)
    {
        c->supra_xxv    += ms > 25.0 ? I : ZEPHYRUM;
        c->supra_l      += ms > 50.0 ? I : ZEPHYRUM;
        c->longissimum  = ms > c->longissimum ? ms : c->longissimum;
    }
    tardum = c->numerus > QUADRA_INITII
        && ms > c->typicum * COMMENTARII_TARDUM_PARS
        && ms > c->typicum + MS_SUPRA_TYPICUM;
    c->novissima[(c->numerus - I) % COMMENTARII_NOVISSIMA].ms = (f32)ms;
    c->novissima[(c->numerus - I) % COMMENTARII_NOVISSIMA].tardum =
        tardum;
    si (tardum)
    {
        c->numerus_tardorum++;
        si (c->tardorum_caput - c->tardorum_cauda < TARDA_PENDENTIA)
        {
            Tardum* t = &c->tarda[c->tardorum_caput
                % TARDA_PENDENTIA];

            memset(t, ZEPHYRUM, magnitudo(*t));
            t->quadrum   = c->quadrum;
            t->initium   = c->quadri_initium;
            t->ms        = ms;
            t->typicum   = c->typicum;
            t->missa     = c->missa + c->missa_priora;
            t->alienum   = c->alienum;
            t->proprium  = c->proprium;
            t->stetit    = c->stetit > c->stetit_solita
                ? c->stetit - c->stetit_solita : 0.0;
            _culpas_quaerere(c, t);
            c->tardorum_caput++;
        }
        si (_captura_digna(c, ms))
        {
            _capturam_petere(c, c->quadri_initium, nunc,
                "quadrum tardum");
        }
    }
    alioquin
    {
        per (k = ZEPHYRUM; k < c->titulorum; k++)
        {
            Titulus* t = &c->tituli[k];

            t->solita += (c->propria[k] - t->solita)
                * (c->numerus < XXXII ? 0.2 : 0.03);
        }
        c->missa_solita   += ((f64)c->missa - c->missa_solita) * 0.03;
        c->stetit_solita  += (c->stetit - c->stetit_solita) * 0.03;
    }
    /* medium currens lente it: quadra longa pauca id non movent */
    {
        f64 gradus  = (ms - c->typicum) * 0.1;
        f64 limes   = c->typicum * (c->numerus < CXX ? 0.05 : 0.01);

        gradus = gradus > limes ? limes : gradus < -limes ? -limes
            : gradus;
        c->typicum += gradus;
    }
}

/* causa vera: si filum exspectavit, cur? */
interior i32
_causam_eligere (
    constans Commentarius* c,
          constans Tardum* t,
                      f64  charta)
{
    i32 causa = t->culparum > ZEPHYRUM ? t->culpae[ZEPHYRUM].titulus
        : TITULUS_NON_NOTATUM;

    /* filum nucleum amisit dum alii machinam tenent: pars in qua id
     * accidit casu nominatur, culpam non habet */
    si (   t->alienum > ALIENUM_GRAVE
        && t->stetit > (t->ms - t->typicum) * 0.5)
    {
        redde TITULUS_ALIENA;
    }
    /* non notatum numquam alii imputatur, etiam machina onerata */
    si (causa == TITULUS_NON_NOTATUM || !c->tituli[causa].exspectatio)
    {
        redde causa;
    }
    si (   charta > t->typicum * 0.8
        && charta > c->charta_solita * MS_CHARTAE_TARDA)
    {
        redde TITULUS_CHARTA;
    }
    si (   t->missa > OCTETI_MULTI
        && (f64)t->missa > c->missa_solita * 8.0)
    {
        redde TITULUS_MISSA;
    }
    si (t->alienum > ALIENUM_GRAVE)
    {
        redde TITULUS_ALIENA;
    }
    redde TITULUS_EXSPECTATIO;
}

interior vacuum
_tardum_finire (
       Commentarius* c,
    constans Tardum* t)
{
        f64  charta    = _charta_circa(c, t->quadrum);
        i32  causa     = _causam_eligere(c, t, charta);
        f64  excessus  = t->ms - t->typicum;
    Titulus* titulus   = &c->tituli[causa];
        i32  k;

    c->ultimi_titulus  = causa;
    c->ultimi_ms       = t->ms;
    c->ultimi_pulsus   = t->initium;
    titulus->tarda++;
    titulus->excessus += excessus;
    si (t->ms > titulus->longissimum)
    {
        titulus->longissimum = t->ms;
    }
    si (c->plagulae_octeti >= COMMENTARII_PLAGULA_MAXIMA)
    {
        redde;
    }
    _litterae(c, "d");
    _numerum_scribere(c, (s64)t->quadrum);
    _numerum_scribere(c, _microsecundae(c, t->initium));
    _numerum_scribere(c, (s64)(t->ms * 1000.0));
    _numerum_scribere(c, (s64)(t->typicum * 1000.0));
    _numerum_scribere(c, (s64)causa);
    _numerum_scribere(c, (s64)(excessus * 1000.0));
    _numerum_scribere(c, (s64)(charta * 1000.0));
    _numerum_scribere(c, (s64)t->alienum);
    _numerum_scribere(c, (s64)t->proprium);
    _numerum_scribere(c, (s64)t->missa);
    _numerum_scribere(c, (s64)(t->stetit * 1000.0));
    _litterae(c, " |");
    per (k = ZEPHYRUM; k < t->culparum; k++)
    {
        _numerum_scribere(c, (s64)t->culpae[k].titulus);
        _numerum_scribere(c, (s64)(t->culpae[k].excessus * 1000.0));
        _numerum_scribere(c, (s64)(t->culpae[k].propria * 1000.0));
    }
    _litterae(c, "\n");
}

interior vacuum
_tarda_curare (
    Commentarius* c,
             b32  omnia)
{
    dum (c->tardorum_cauda != c->tardorum_caput)
    {
        constans Tardum* t = &c->tarda[c->tardorum_cauda
            % TARDA_PENDENTIA];

        si (!omnia && c->quadrum < t->quadrum + QUADRA_MORAE)
        {
            redde;
        }
        _tardum_finire(c, t);
        c->tardorum_cauda++;
    }
}


/* ==================================================
 * Captura
 * ================================================== */

/* index primus in [ab, ad) cuius pulsus >= @pulsus; anulus ordine
 * temporis crescit */
interior i32
_indicem_quaerere (
    constans CommentariiLinea* linea,
                          i32  ab,
                          i32  ad,
                          i64  pulsus)
{
    dum (ab != ad)
    {
        i32 medius = ab + (ad - ab) / II;

        si (linea->anulus[medius & linea->larva].pulsus < pulsus)
        {
            ab = medius + I;
        }
        alioquin
        {
            ad = medius;
        }
    }
    redde ab;
}

/* index vetustissimus quem scriptor nondum obruit, cum margine */
interior i32
_vetustissimus (
    constans CommentariiLinea* linea,
                          i32  caput)
{
    i32 capacitas = linea->larva + I;

    redde caput > capacitas - CCLVI ? caput - (capacitas - CCLVI)
        : ZEPHYRUM;
}

interior vacuum
_capturam_incipere (
    Commentarius* c)
{
    i32 k;

    c->scribitur  = VERUM;
    c->petita     = FALSUM;
    c->scribenda_ab  = c->petita_ab > c->scriptum_ad ? c->petita_ab
        : c->scriptum_ad;
    c->scribenda_ad   = c->petita_ad;
    c->linea_scripta  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < c->linearum; k++)
    {
        CommentariiLinea* linea  = &c->lineae[k];
                     i32  caput  = atomus_legere(&linea->caput);
                     i32  imus   = _vetustissimus(linea, caput);

        linea->proximum  = _indicem_quaerere(linea, imus, caput,
            c->scribenda_ab);
        linea->ultimum   = _indicem_quaerere(linea, linea->proximum,
            caput, c->scribenda_ad);
    }
    _litterae(c, "c");
    _numerum_scribere(c, _microsecundae(c, c->scribenda_ab));
    _numerum_scribere(c, _microsecundae(c, c->scribenda_ad));
    _litterae(c, " ");
    _litterae(c, c->petita_causa);
    _litterae(c, "\n");
}

interior vacuum
_eventum_scribere (
        Commentarius* c,
                 i32  linea,
    constans Eventum* e)
{
    /* titulus novus lineam suam ANTE eventum scribit */
    i32 titulus = e->genus == EVENTUM_MISSUM
        || e->genus == EVENTUM_QUADRUM ? ZEPHYRUM
        : _titulus(c, e->titulus);

    _litterae(c, e->genus == EVENTUM_INCIPIT ? "i"
        : e->genus == EVENTUM_EXSPECTAT ? "e"
        : e->genus == EVENTUM_FINIT ? "f"
        : e->genus == EVENTUM_NUMERUS ? "v"
        : e->genus == EVENTUM_MISSUM ? "m" : "q");
    _numerum_scribere(c, (s64)linea);
    _numerum_scribere(c, _microsecundae(c, e->pulsus));
    si (e->genus == EVENTUM_MISSUM || e->genus == EVENTUM_QUADRUM)
    {
        _numerum_scribere(c, (s64)e->valor);
    }
    alioquin
    {
        _numerum_scribere(c, (s64)titulus);
        si (e->genus == EVENTUM_NUMERUS)
        {
            _numerum_scribere(c, (s64)e->valor);
        }
    }
    _litterae(c, "\n");
}

interior vacuum
_transitus_scribere (
    Commentarius* c)
{
    i32 k = c->transitus_proximus;

    si (c->transituum - k > ANULUS_CHARTAE)
    {
        k = c->transituum - ANULUS_CHARTAE;
    }
    per (; k != c->transituum; k++)
    {
        constans Transitus* t = &c->transitus[k
            & (ANULUS_CHARTAE - I)];

        si (t->submissio >= c->scribenda_ad)
        {
            frange;
        }
        si (t->submissio < c->scribenda_ab)
        {
            perge;
        }
        _litterae(c, "g");
        _numerum_scribere(c, (s64)t->quadrum);
        _numerum_scribere(c, (s64)t->titulus);
        _numerum_scribere(c, _microsecundae(c, t->submissio));
        _numerum_scribere(c, (s64)t->initium);
        _numerum_scribere(c, (s64)t->finis);
        _litterae(c, "\n");
    }
    c->transitus_proximus = k;
}

/* summum @limes eventorum scribere */
interior vacuum
_capturam_promovere (
    Commentarius* c,
             i32  limes)
{
    dum (limes > ZEPHYRUM && c->linea_scripta < c->linearum)
    {
        CommentariiLinea* linea = &c->lineae[c->linea_scripta];
                 Eventum  e;
                     i32  caput;

        si (linea->proximum == linea->ultimum)
        {
            c->linea_scripta++;
            perge;
        }
        e      = linea->anulus[linea->proximum & linea->larva];
        caput  = atomus_legere(&linea->caput);
        /* scriptor locum caput + I iam implere potest */
        si (caput - linea->proximum >= linea->larva)
        {
            linea->proximum++;
            c->amissa++;
            perge;
        }
        _eventum_scribere(c, c->linea_scripta, &e);
        linea->proximum++;
        limes--;
    }
    si (c->linea_scripta >= c->linearum)
    {
        _transitus_scribere(c);
        _litterae(c, "k\n");
        c->scribitur    = FALSUM;
        c->scriptum_ad  = c->scribenda_ad;
    }
}

interior vacuum
_capturam_curare (
    Commentarius* c,
             i64  nunc)
{
    si (!c->scriptor)
    {
        c->petita     = FALSUM;
        c->scribitur  = FALSUM;
        redde;
    }
    /* transitus chartae capturae aliquot quadra post adsunt */
    si (   !c->scribitur && c->petita
        && nunc > c->petita_ad + _pulsus_ex_secundis(c, 0.25))
    {
        _capturam_incipere(c);
    }
    si (c->scribitur)
    {
        _capturam_promovere(c, EVENTA_PER_QUADRUM);
    }
    _evacuare(c);
}

vacuum
commentarius_onus_dare (
             Commentarius* c,
    constans OnusMachinae* lectum)
{
    OnusMachinae onus;
             i64 totum;
             i64 occupatum;
             i64 proprium;

    si (!c || !lectum)
    {
        redde;
    }
    onus = *lectum;
    si (!c->onus_notum)
    {
        c->onus        = onus;
        c->onus_notum  = VERUM;
        redde;
    }
    /* systema numeros non semper renovavit */
    si (onus.totum <= c->onus.totum)
    {
        redde;
    }
    totum      = onus.totum - c->onus.totum;
    occupatum  = onus.occupatum > c->onus.occupatum
        ? onus.occupatum - c->onus.occupatum : ZEPHYRUM;
    proprium   = onus.proprium > c->onus.proprium
        ? onus.proprium - c->onus.proprium : ZEPHYRUM;
    c->proprium  = (i32)(proprium * M / totum);
    c->alienum   = occupatum > proprium
        ? (i32)((occupatum - proprium) * M / totum) : ZEPHYRUM;
    c->onus      = onus;
    _notare(&c->lineae[ZEPHYRUM], EVENTUM_NUMERUS,
        "onus alienum, millesimae", (s32)c->alienum);
    _notare(&c->lineae[ZEPHYRUM], EVENTUM_NUMERUS,
        "onus proprium, millesimae", (s32)c->proprium);
}

vacuum
commentarius_quadrum (
    Commentarius* c)
{
    CommentariiLinea* linea;
                 i64  nunc;

    si (!c)
    {
        redde;
    }
    linea  = &c->lineae[ZEPHYRUM];
    nunc   = fenestra_tempus_obtinere_pulsus();
    si (c->quadrum > ZEPHYRUM)
    {
        _quadrum_iudicare(c, nunc);
    }
    c->quadrum++;
    c->quadri_initium  = nunc;
    c->fili_pulsus     = onus_fili_pulsus();
    c->quadri_index    = linea->caput;
    _notare(linea, EVENTUM_QUADRUM, NIHIL, (s32)c->quadrum);
    commentarius_incipere(linea, "commentarius ipse");
    _tarda_curare(c, FALSUM);
    _capturam_curare(c, nunc);
    commentarius_finire(linea);
}

i32
commentarius_quadri_numerus (
    constans Commentarius* c)
{
    redde c ? c->quadrum : ZEPHYRUM;
}

vacuum
commentarius_servare (
          Commentarius* c,
    constans character* causa)
{
    i64 nunc;

    si (!c)
    {
        redde;
    }
    nunc = fenestra_tempus_obtinere_pulsus();
    /* homo sero premit: quod sensit iam praeteriit */
    _capturam_petere(c, nunc - _pulsus_ex_secundis(c, 3.0) > c->origo
        && nunc > _pulsus_ex_secundis(c, 3.0)
        ? nunc - _pulsus_ex_secundis(c, 3.0) : c->origo, nunc,
        causa ? causa : "petitum");
}

/* quae pendent omnia usque nunc */
interior vacuum
_pendentia_scribere (
    Commentarius* c)
{
    _tarda_curare(c, VERUM);
    si (c->scribitur)
    {
        _capturam_promovere(c, 0xFFFFFFFFu);
    }
    si (c->petita && c->scriptor)
    {
        _capturam_incipere(c);
        _capturam_promovere(c, 0xFFFFFFFFu);
    }
}

b32
commentarius_effundere (
          Commentarius* c,
    constans character* causa)
{
    i64 nunc;

    si (!c || !c->scriptor)
    {
        redde FALSUM;
    }
    nunc = fenestra_tempus_obtinere_pulsus();
    _pendentia_scribere(c);
    c->petita     = VERUM;
    c->petita_ab  = c->scriptum_ad > c->origo ? c->scriptum_ad
        : c->origo;
    c->petita_ad  = nunc + I;
    _titulum_purgare(c->petita_causa, causa ? causa : "periculum");
    _pendentia_scribere(c);
    _evacuare(c);
    redde c->scriptor != NIHIL;
}


/* ==================================================
 * Summa
 * ================================================== */

/* ms infra quam pars @pars quadrorum iacet */
interior f64
_centesima (
    constans Commentarius* c,
                      f64  pars)
{
    f64 meta     = (f64)c->numerus * pars;
    f64 summata  = 0.0;
    i32 k;

    per (k = ZEPHYRUM; k < VASA; k++)
    {
        summata += (f64)c->vasa[k];
        si (summata >= meta && summata > 0.0)
        {
            redde ((f64)k + 1.0) / 2.0;
        }
    }
    redde c->longissimum;
}

vacuum
commentarius_summa (
    constans Commentarius* c,
         CommentariiSumma* summa)
{
    si (!summa)
    {
        redde;
    }
    memset(summa, ZEPHYRUM, magnitudo(*summa));
    si (!c || c->numerus == ZEPHYRUM)
    {
        redde;
    }
    summa->quadra             = c->numerus;
    summa->tarda              = c->numerus_tardorum;
    summa->supra_xxv          = c->supra_xxv;
    summa->supra_l            = c->supra_l;
    summa->typicum            = c->typicum;
    summa->medianum           = _centesima(c, 0.5);
    summa->nonagesimum_nonum  = _centesima(c, 0.99);
    summa->longissimum        = c->longissimum;
    summa->amissa             = c->amissa;
}

b32
commentarius_causa (
    constans Commentarius* c,
                      i32  index,
         CommentariiCausa* causa)
{
    i32 k;

    si (!c || !causa)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < c->titulorum; k++)
    {
        constans Titulus* t     = &c->tituli[k];
                     i32  ante  = ZEPHYRUM;
                     i32  j;

        si (t->tarda == ZEPHYRUM)
        {
            perge;
        }
        per (j = ZEPHYRUM; j < c->titulorum; j++)
        {
            constans Titulus* u = &c->tituli[j];

            si (   u->tarda > ZEPHYRUM && j != k
                && (u->excessus > t->excessus
                    || (u->excessus >= t->excessus && j < k)))
            {
                ante++;
            }
        }
        si (ante == index)
        {
            causa->titulus      = t->textus;
            causa->tarda        = t->tarda;
            causa->excessus     = t->excessus;
            causa->longissimum  = t->longissimum;
            redde VERUM;
        }
    }
    redde FALSUM;
}

/*   s quadra N TARDA XXV L LONGISSIMUM_US TYPICUM_US AMISSA
 *     TOTUM_MS
 *   s vasa INDEX NUMERUS ...           (vas = dimidia ms)
 *   s titulus ID VOCATIONES PROPRIA_US MAXIMA_US
 *   s causa ID TARDA EXCESSUS_US LONGISSIMUM_US */
interior vacuum
_summam_scribere (
    Commentarius* c)
{
    i32 k;

    _litterae(c, "s quadra");
    _numerum_scribere(c, (s64)c->numerus);
    _numerum_scribere(c, (s64)c->numerus_tardorum);
    _numerum_scribere(c, (s64)c->supra_xxv);
    _numerum_scribere(c, (s64)c->supra_l);
    _numerum_scribere(c, (s64)(c->longissimum * 1000.0));
    _numerum_scribere(c, (s64)(c->typicum * 1000.0));
    _numerum_scribere(c, (s64)c->amissa);
    _numerum_scribere(c, (s64)c->totum);
    _litterae(c, "\ns vasa");
    per (k = ZEPHYRUM; k <= VASA; k++)
    {
        si (c->vasa[k] > ZEPHYRUM)
        {
            _numerum_scribere(c, (s64)k);
            _numerum_scribere(c, (s64)c->vasa[k]);
        }
    }
    _litterae(c, "\n");
    per (k = ZEPHYRUM; k < c->titulorum; k++)
    {
        constans Titulus* t = &c->tituli[k];

        si (t->vocationes > ZEPHYRUM || t->propria > 0.0)
        {
            _litterae(c, "s titulus");
            _numerum_scribere(c, (s64)k);
            _numerum_scribere(c, (s64)t->vocationes);
            _numerum_scribere(c, (s64)(t->propria * 1000.0));
            _numerum_scribere(c, (s64)(t->maxima * 1000.0));
            _litterae(c, "\n");
        }
        si (t->tarda > ZEPHYRUM)
        {
            _litterae(c, "s causa");
            _numerum_scribere(c, (s64)k);
            _numerum_scribere(c, (s64)t->tarda);
            _numerum_scribere(c, (s64)(t->excessus * 1000.0));
            _numerum_scribere(c, (s64)(t->longissimum * 1000.0));
            _litterae(c, "\n");
        }
    }
}

vacuum
commentarius_claudere (
    Commentarius* c)
{
    si (!c || !c->scriptor)
    {
        redde;
    }
    _pendentia_scribere(c);
    _summam_scribere(c);
    _evacuare(c);
    si (c->scriptor)
    {
        filum_scriptor_claudere(c->scriptor);
        c->scriptor = NIHIL;
    }
}

i32
commentarius_quadra_novissima (
    constans Commentarius* c,
       CommentariiQuadrum* quadra,
                      i32  capacitas)
{
    i32 numerus;
    i32 k;

    si (!c || !quadra)
    {
        redde ZEPHYRUM;
    }
    numerus = c->numerus < COMMENTARII_NOVISSIMA ? c->numerus
        : COMMENTARII_NOVISSIMA;
    numerus = numerus < capacitas ? numerus : capacitas;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        quadra[k] = c->novissima[(c->numerus - numerus + k)
            % COMMENTARII_NOVISSIMA];
    }
    redde numerus;
}

b32
commentarius_ultimum_tardum (
    constans Commentarius* c,
        CommentariiTardum* tardum)
{
    si (!c || !tardum || c->ultimi_ms <= 0.0)
    {
        redde FALSUM;
    }
    tardum->titulus  = c->tituli[c->ultimi_titulus].textus;
    tardum->ms       = c->ultimi_ms;
    tardum->secundae  = _ms_inter(c, c->ultimi_pulsus,
        c->quadri_initium) / 1000.0;
    redde VERUM;
}
