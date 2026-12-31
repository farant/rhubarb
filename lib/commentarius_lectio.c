/* commentarius_lectio.c - vide commentarius_lectio.h; forma plagulae in
 * capite lib/commentarius.c
 */
#include "commentarius_lectio.h"
#include "filum.h"
#include "iter_directoria.h"
#include <stdio.h>
#include <string.h>

#define NIDI_MAXIMI  XXXII

nomen structura {
    constans character* nunc;
    constans character* finis;
} Cursor;

interior Cursor
_ab_initio (
    chorda textus)
{
    Cursor c;

    c.nunc   = (constans character*)textus.datum;
    c.finis  = c.nunc + textus.mensura;
    redde c;
}

/* linea proxima. Redde: FALSUM ad finem */
interior b32
_lineam (
    Cursor* textus,
    Cursor* linea)
{
    constans character* p = textus->nunc;

    si (p >= textus->finis)
    {
        redde FALSUM;
    }
    dum (p < textus->finis && *p != '\n')
    {
        p++;
    }
    linea->nunc   = textus->nunc;
    linea->finis  = p;
    textus->nunc  = p < textus->finis ? p + I : p;
    redde VERUM;
}

interior character
_genus (
    Cursor* linea)
{
    character g = linea->nunc < linea->finis ? *linea->nunc : '\0';

    dum (linea->nunc < linea->finis && *linea->nunc != ' ')
    {
        linea->nunc++;
    }
    redde g;
}

/* numerus proximus; ZEPHYRUM si deest */
interior s64
_numerum (
    Cursor* linea)
{
    s64 valor      = ZEPHYRUM;
    b32 negativum  = FALSUM;

    dum (linea->nunc < linea->finis && *linea->nunc == ' ')
    {
        linea->nunc++;
    }
    si (linea->nunc < linea->finis && *linea->nunc == '-')
    {
        negativum = VERUM;
        linea->nunc++;
    }
    dum (   linea->nunc < linea->finis && *linea->nunc >= '0'
         && *linea->nunc <= '9')
    {
        valor = valor * X + (s64)(*linea->nunc - '0');
        linea->nunc++;
    }
    redde negativum ? -valor : valor;
}

interior vacuum
_reliquum (
       Cursor* linea,
    character* meta,
          i32  capacitas)
{
    i32 n;

    dum (linea->nunc < linea->finis && *linea->nunc == ' ')
    {
        linea->nunc++;
    }
    n = (i32)(linea->finis - linea->nunc);
    si (n > ZEPHYRUM && linea->finis[-1] == '\r')
    {
        n--;
    }
    n = n < capacitas ? n : capacitas - I;
    memcpy(meta, linea->nunc, (memoriae_index)n);
    meta[n] = '\0';
}

interior i32
_titulus_tutus (
    s64 id)
{
    redde id >= ZEPHYRUM && id < (s64)COMMENTARII_TITULI_MAXIMI
        ? (i32)id : ZEPHYRUM;
}

interior vacuum
_tardum_legere (
          Cursor* linea,
    LectioTardum* t)
{
    memset(t, ZEPHYRUM, magnitudo(*t));
    t->quadrum   = (i32)_numerum(linea);
    t->initium   = _numerum(linea);
    t->ms        = (f64)_numerum(linea) / 1000.0;
    t->typicum   = (f64)_numerum(linea) / 1000.0;
    t->causa     = _titulus_tutus(_numerum(linea));
    t->excessus  = (f64)_numerum(linea) / 1000.0;
    t->charta    = (f64)_numerum(linea) / 1000.0;
    t->alienum   = (f64)_numerum(linea) / 10.0;
    t->proprium  = (f64)_numerum(linea) / 10.0;
    t->missa     = (i32)_numerum(linea);
    dum (linea->nunc < linea->finis && *linea->nunc == ' ')
    {
        linea->nunc++;
    }
    /* plagulae priores stetit non habent */
    si (linea->nunc < linea->finis && *linea->nunc != '|')
    {
        t->stetit = (f64)_numerum(linea) / 1000.0;
    }
    dum (linea->nunc < linea->finis && *linea->nunc != '|')
    {
        linea->nunc++;
    }
    si (linea->nunc < linea->finis)
    {
        linea->nunc++;
    }
    dum (t->culparum < LECTIO_CULPAE && linea->nunc + I < linea->finis)
    {
        LectioCulpa* c = &t->culpae[t->culparum];

        c->titulus   = _titulus_tutus(_numerum(linea));
        c->excessus  = (f64)_numerum(linea) / 1000.0;
        c->propria   = (f64)_numerum(linea) / 1000.0;
        t->culparum++;
    }
}

interior vacuum
_summam_legere (
    CommentariiLectio* l,
               Cursor* linea)
{
    character verbum[XVI];
          i32 n = ZEPHYRUM;

    dum (linea->nunc < linea->finis && *linea->nunc == ' ')
    {
        linea->nunc++;
    }
    dum (   linea->nunc < linea->finis && *linea->nunc != ' '
         && n < XV)
    {
        verbum[n++] = *linea->nunc++;
    }
    verbum[n] = '\0';
    si (strcmp(verbum, "quadra") == ZEPHYRUM)
    {
        l->finita             = VERUM;
        l->summa.quadra       = (i32)_numerum(linea);
        l->summa.tarda        = (i32)_numerum(linea);
        l->summa.supra_xxv    = (i32)_numerum(linea);
        l->summa.supra_l      = (i32)_numerum(linea);
        l->summa.longissimum  = (f64)_numerum(linea) / 1000.0;
        l->summa.typicum      = (f64)_numerum(linea) / 1000.0;
        l->summa.amissa       = (i32)_numerum(linea);
        l->totum              = (f64)_numerum(linea);
    }
    alioquin si (strcmp(verbum, "titulus") == ZEPHYRUM)
    {
        LectioPars* p = &l->partes[_titulus_tutus(_numerum(linea))];

        p->vocationes  = (i32)_numerum(linea);
        p->propria     = (f64)_numerum(linea) / 1000.0;
        p->maxima      = (f64)_numerum(linea) / 1000.0;
    }
}

/* ex quadris tardis ipsis: etiam sine summa valet */
interior vacuum
_causas_computare (
    CommentariiLectio* l)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < l->tardorum; k++)
    {
        constans LectioTardum* t = &l->tarda[k];

        per (j = ZEPHYRUM; j < l->causarum
             && l->causae[j].titulus != t->causa; j++)
        {
        }
        si (j == l->causarum)
        {
            l->causae[j].titulus = t->causa;
            l->causarum++;
        }
        l->causae[j].tarda++;
        l->causae[j].excessus += t->excessus;
        si (t->ms > l->causae[j].longissimum)
        {
            l->causae[j].longissimum = t->ms;
        }
    }
    per (k = I; k < l->causarum; k++)
    {
        LectioCausa c = l->causae[k];

        per (j = k; j > ZEPHYRUM
             && l->causae[j - I].excessus < c.excessus; j--)
        {
            l->causae[j] = l->causae[j - I];
        }
        l->causae[j] = c;
    }
}

CommentariiLectio*
commentarius_legere (
    constans character* via,
               Piscina* piscina)
{
    CommentariiLectio* l;
               Cursor  textus;
               Cursor  linea;
                  i32  tardorum = ZEPHYRUM;

    si (!via || !piscina || !filum_existit(via))
    {
        redde NIHIL;
    }
    l = (CommentariiLectio*)piscina_allocare_ordinatum(piscina,
        magnitudo(CommentariiLectio), VIII);
    si (!l)
    {
        redde NIHIL;
    }
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->textus = filum_legere_totum(via, piscina);
    si (   !l->textus.datum || l->textus.mensura < XV
        || memcmp(l->textus.datum, "commentarius 1 ", XV) != ZEPHYRUM)
    {
        redde NIHIL;
    }
    textus = _ab_initio(l->textus);
    dum (_lineam(&textus, &linea))
    {
        tardorum += *linea.nunc == 'd' ? I : ZEPHYRUM;
    }
    l->tarda = (LectioTardum*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(tardorum + I) * magnitudo(LectioTardum), VIII);
    si (!l->tarda)
    {
        redde NIHIL;
    }
    textus = _ab_initio(l->textus);
    (vacuum)_lineam(&textus, &linea);
    linea.nunc += XV;
    _reliquum(&linea, l->caput, CXXVIII);
    dum (_lineam(&textus, &linea))
    {
        character g = _genus(&linea);

        si (g == 't' || g == 'l')
        {
            s64 id = _numerum(&linea);

            si (   g == 't' && id >= ZEPHYRUM
                && id < (s64)COMMENTARII_TITULI_MAXIMI)
            {
                _reliquum(&linea, l->tituli[id], LECTIO_TITULUS);
                l->titulorum = (i32)id >= l->titulorum ? (i32)id + I
                    : l->titulorum;
            }
            si (   g == 'l' && id >= ZEPHYRUM
                && id < (s64)COMMENTARII_LINEAE_MAXIMAE)
            {
                _reliquum(&linea, l->lineae[id], LECTIO_TITULUS);
                l->linearum = (i32)id >= l->linearum ? (i32)id + I
                    : l->linearum;
            }
        }
        alioquin si (g == 'd' && l->tardorum < tardorum)
        {
            _tardum_legere(&linea, &l->tarda[l->tardorum]);
            l->tardorum++;
        }
        alioquin si (g == 's')
        {
            _summam_legere(l, &linea);
        }
    }
    _causas_computare(l);
    redde l;
}

nomen structura {
    s32 locus;         /* in spatia, aut -I */
} Nidus;

i32
commentarius_spatia_legere (
    constans CommentariiLectio* lectio,
                           s64  ab,
                           s64  ad,
                 LectioSpatium* spatia,
                           i32  capacitas)
{
     Nidus nidi[NIDI_MAXIMI];
    Cursor textus;
    Cursor linea;
       i32 alti     = ZEPHYRUM;
       s64 filum    = -I;
       i32 numerus  = ZEPHYRUM;
       b32 intra    = FALSUM;

    si (!lectio || !spatia)
    {
        redde ZEPHYRUM;
    }
    textus = _ab_initio(lectio->textus);
    dum (_lineam(&textus, &linea))
    {
        character g = _genus(&linea);
              s64 l;
              s64 us;
              i32 titulus;

        si (g == 'c')
        {
            s64 initium  = _numerum(&linea);
            s64 finis    = _numerum(&linea);

            intra  = initium <= ad && finis >= ab;
            alti   = ZEPHYRUM;
            filum  = -I;
            perge;
        }
        si (!intra || (g != 'i' && g != 'e' && g != 'f'))
        {
            perge;
        }
        l        = _numerum(&linea);
        us       = _numerum(&linea);
        titulus  = _titulus_tutus(_numerum(&linea));
        si (l != filum)
        {
            filum  = l;
            alti   = ZEPHYRUM;
        }
        si (g != 'f')
        {
            si (alti >= NIDI_MAXIMI)
            {
                perge;
            }
            nidi[alti].locus = -I;
            si (us <= ad && numerus < capacitas)
            {
                LectioSpatium* s = &spatia[numerus];

                s->linea          = (i32)l;
                s->titulus        = titulus;
                s->altitudo       = alti;
                s->initium        = us;
                s->finis          = ad;    /* donec clauditur */
                s->exspectatio    = g == 'e';
                nidi[alti].locus  = (s32)numerus;
                numerus++;
            }
            alti++;
            perge;
        }
        si (alti == ZEPHYRUM)
        {
            perge;
        }
        alti--;
        si (nidi[alti].locus >= ZEPHYRUM)
        {
            spatia[nidi[alti].locus].finis = us;
            /* ante quadrum finitum: spatium et filii eius ultimi
             * sunt, ergo locus redit */
            si (us < ab)
            {
                numerus = (i32)nidi[alti].locus;
            }
        }
    }
    redde numerus;
}

b32
commentarius_novissimum (
    constans character* directorium,
             character* via,
               Piscina* piscina)
{
     DirectoriumIterator* iterator = directorium_iterator_aperire(
         directorium, piscina);
    DirectoriumIntroitus* introitus;
               character  optimus[CXXVIII];

    optimus[ZEPHYRUM] = '\0';
    dum (   iterator
         && (introitus = directorium_iterator_proximum(iterator)))
    {
           chorda t = introitus->titulus;
        character titulus[CXXVIII];

        si (   introitus->genus != INTROITUS_FILUM
            || t.mensura >= CXXVIII || t.mensura < XXX
            || memcmp(t.datum, "commentarius-", XIII) != ZEPHYRUM
            || memcmp(t.datum + t.mensura - IV, ".txt", IV)
               != ZEPHYRUM)
        {
            perge;
        }
        memcpy(titulus, t.datum, (memoriae_index)t.mensura);
        titulus[t.mensura] = '\0';
        si (strcmp(titulus, optimus) > ZEPHYRUM)
        {
            strcpy(optimus, titulus);
        }
    }
    si (iterator)
    {
        directorium_iterator_claudere(iterator);
    }
    si (!optimus[ZEPHYRUM])
    {
        redde FALSUM;
    }
    sprintf(via, "%.380s/%s", directorium, optimus);
    redde VERUM;
}
