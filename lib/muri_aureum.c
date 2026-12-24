/* muri_aureum.c - murum aureum officinae castellorum legere: vide
 * muri_aureum.h */
#include "muri_aureum.h"
#include "filum.h"
#include <string.h>

nomen structura {
    constans i8* p;
    constans i8* finis;
} Lector;

interior vacuum
_spatia (
    Lector* l)
{
    dum (   l->p < l->finis
         && (*l->p == ' ' || *l->p == '\t' || *l->p == '\r'))
    {
        l->p++;
    }
}

interior vacuum
_lineam_finire (
    Lector* l)
{
    dum (l->p < l->finis && *l->p != '\n')
    {
        l->p++;
    }
    si (l->p < l->finis)
    {
        l->p++;
    }
}

interior b32
_verbum (
       Lector* l,
    character* capsa,
          i32  capacitas)
{
    i32 n = ZEPHYRUM;

    _spatia(l);
    dum (   l->p < l->finis && *l->p != ' ' && *l->p != '\t'
         && *l->p != '\r' && *l->p != '\n' && n + I < capacitas)
    {
        capsa[n++] = (character)*l->p++;
    }
    capsa[n] = '\0';
    redde n > ZEPHYRUM;
}

/* numerus decimalis, signo permisso; valor ut i32 (semen totum
 * capit), vocans in s32 vertit */
interior b32
_numerus (
    Lector* l,
       i32* valor)
{
    b32 negativus  = FALSUM;
    b32 aliquid    = FALSUM;
    i32 v          = ZEPHYRUM;

    _spatia(l);
    si (l->p < l->finis && *l->p == '-')
    {
        negativus = VERUM;
        l->p++;
    }
    dum (l->p < l->finis && *l->p >= '0' && *l->p <= '9')
    {
        v        = v * X + (i32)(*l->p - '0');
        aliquid  = VERUM;
        l->p++;
    }
    *valor = negativus ? (i32)(-(s32)v) : v;
    redde aliquid;
}

interior s32
_signatus (
    Lector* l)
{
    i32 v = ZEPHYRUM;

    (vacuum)_numerus(l, &v);
    redde (s32)v;
}

interior i32
_hexadecimalis (
    Lector* l)
{
    i32 v = ZEPHYRUM;

    _spatia(l);
    per (;;)
    {
        i32 c;

        si (l->p >= l->finis)
        {
            frange;
        }
        c = (i32)*l->p;
        si (c >= '0' && c <= '9')
        {
            c -= '0';
        }
        alioquin si (c >= 'a' && c <= 'f')
        {
            c = c - 'a' + X;
        }
        alioquin
        {
            frange;
        }
        v = (v << IV) | c;
        l->p++;
    }
    redde v;
}

/* notas (una per locum) in seriem ad cellulas ordinis h, strati d */
interior vacuum
_notas (
             Lector* l,
    constans  Murus* m,
                 i8* series,
                s32  h,
                s32  d)
{
    s32 k;

    _spatia(l);
    per (k = ZEPHYRUM; k < m->loci && l->p < l->finis; k++)
    {
        series[muri_cellula(m, h, k, d)] = (i8)(*l->p - '0');
        l->p++;
    }
}

b32
muri_aureum_legere (
               Piscina* piscina,
    constans character* via,
            MuriAureum* a)
{
    character  verbum[XXXII];
       chorda  textus;
       Lector  l;
        Murus* m      = NIHIL;
          s32  loci   = ZEPHYRUM;
          i32  semen  = ZEPHYRUM;

    si (!piscina || !via || !a)
    {
        redde FALSUM;
    }
    memset(a, ZEPHYRUM, magnitudo(*a));
    textus = filum_legere_totum(via, piscina);
    si (textus.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    l.p      = textus.datum;
    l.finis  = textus.datum + textus.mensura;
    dum (l.p < l.finis)
    {
        si (!_verbum(&l, verbum, XXXII) || verbum[ZEPHYRUM] == '#')
        {
            _lineam_finire(&l);
            perge;
        }
        si (!strcmp(verbum, "places"))
        {
            loci = _signatus(&l);
        }
        alioquin si (!strcmp(verbum, "courses"))
        {
            memoriae_index cellulae;

            m = muri_creare(piscina, loci, _signatus(&l));
            si (!m)
            {
                redde FALSUM;
            }
            cellulae = (memoriae_index)m->loci
                * (memoriae_index)m->ordines * MURI_STRATA;
            m->semen = semen;
            a->murus = m;
            a->imago[ZEPHYRUM]  = (i8*)piscina_conari_allocare(piscina,
                cellulae);
            a->imago[I]         = (i8*)piscina_conari_allocare(piscina,
                cellulae);
            si (!a->imago[ZEPHYRUM] || !a->imago[I])
            {
                redde FALSUM;
            }
            memset(a->imago[ZEPHYRUM], ZEPHYRUM, cellulae);
            memset(a->imago[I], ZEPHYRUM, cellulae);
        }
        alioquin si (!m)
        {
            /* "seed" ante "places" venit */
            si (!strcmp(verbum, "seed"))
            {
                (vacuum)_numerus(&l, &semen);
            }
        }
        alioquin si (!strcmp(verbum, "closed"))
        {
            m->clausus = _signatus(&l) != ZEPHYRUM;
        }
        alioquin si (!strcmp(verbum, "parapet"))
        {
            m->pinnae = _signatus(&l);
        }
        alioquin si (!strcmp(verbum, "water"))
        {
            m->aqua = _signatus(&l);
        }
        alioquin si (!strcmp(verbum, "rob"))
        {
            m->rapina = _signatus(&l);
        }
        alioquin si (!strcmp(verbum, "falls"))
        {
            m->ruinae = _signatus(&l);
        }
        alioquin si (!strcmp(verbum, "gate"))
        {
            m->porta = _signatus(&l) != ZEPHYRUM;
        }
        alioquin si (!strcmp(verbum, "brick"))
        {
            m->lateres = _signatus(&l) != ZEPHYRUM;
        }
        alioquin si (!strcmp(verbum, "place"))
        {
                  s32  par  = _signatus(&l);
                  s32  k    = _signatus(&l);
            MuriLocus* locus;

            si (   par < ZEPHYRUM || par > I || k < ZEPHYRUM
                || k >= m->loci)
            {
                redde FALSUM;
            }
            locus                 = &m->locus[par][k];
            locus->humus          = _signatus(&l);
            locus->summum         = _signatus(&l);
            locus->turris         = _signatus(&l) != ZEPHYRUM;
            locus->prope_portam   = _signatus(&l) != ZEPHYRUM;
            locus->sub[ZEPHYRUM]  = _signatus(&l);
            locus->sub[I]         = _signatus(&l);
        }
        alioquin si (   !strcmp(verbum, "kind")
                     || !strcmp(verbum, "first"))
        {
            s32 h = _signatus(&l);
            s32 d = _signatus(&l);

            si (   h < ZEPHYRUM || h >= m->ordines || d < ZEPHYRUM
                || d >= MURI_STRATA)
            {
                redde FALSUM;
            }
            _notas(&l, m, verbum[ZEPHYRUM] == 'k' ? m->genera
                : m->status, h, d);
        }
        alioquin si (!strcmp(verbum, "state"))
        {
            s32 t = _signatus(&l);
            s32 h = _signatus(&l);
            s32 d = _signatus(&l);

            si (   (t != VIII && t != XVI) || h < ZEPHYRUM
                || h >= m->ordines || d < ZEPHYRUM || d >= MURI_STRATA)
            {
                redde FALSUM;
            }
            _notas(&l, m, a->imago[t == VIII ? ZEPHYRUM : I], h, d);
        }
        alioquin si (!strcmp(verbum, "r"))
        {
            s32 cellulae = m->loci * m->ordines * MURI_STRATA;
            i32 v;

            dum (a->roboris_numerus < cellulae && _numerus(&l, &v))
            {
                m->robur[a->roboris_numerus++] = (s32)v;
            }
        }
        alioquin si (!strcmp(verbum, "round"))
        {
            s32 t = _signatus(&l);

            si (t != a->aetates_numerus || t > MURI_AETATES)
            {
                redde FALSUM;
            }
            a->aetates[t].stantes   = (i32)_signatus(&l);
            a->aetates[t].lapsae    = (i32)_signatus(&l);
            a->aetates[t].ablatae   = (i32)_signatus(&l);
            a->aetates[t].digestum  = _hexadecimalis(&l);
            a->aetates_numerus++;
        }
        _lineam_finire(&l);
    }
    redde m != NIHIL;
}
