/* charta_viva.c - vide charta_viva.h */

#include "charta_viva.h"
#include <string.h>

/* strata: 0 charta tota, 1 propior (fenestra sola) */
#define STRATA_CHARTAE  II
#define OPERA_MAXIMA    IV
#define PROPIORES_TENENDAE LXXII
/* viator tantum progressus: notitia iterum legitur, unitates */
#define PASSUS_NOTITIAE 40.0f
/* loca visa dum fundus paratur; plena: ultimum mutatur */
#define VIA_PRIOR       CXXVIII
#define VIAE_PER_QUADRUM IV
#define PISCINA_FUNDI   (XVI * MXXIV * MXXIV)
#define PISCINA_CONSILII (IV * MXXIV * MXXIV)
#define PISCINA_OPERIS  (VIII * MXXIV * MXXIV)
#define PISCINA_SILVAE  (XVI * MXXIV)
#define PISCINA_IMAGINIS (CHARTA_TESSERA * CHARTA_TESSERA * IV + M)

nomen enumeratio {
    OPERIS_NULLUM = 0,
    OPERIS_FUNDUS,
    OPERIS_CONSILIUM,
    OPERIS_SILVA,
    OPERIS_TESSERA
} OperisGenus;

nomen structura {
    TerrenumRegio regio;
       ChartaFons fons;
} PensumFundi;

nomen structura {
    constans ChartaFundus* fundus;
                      s32  gradus;
} PensumConsilii;

nomen structura {
    constans ChartaConsilium* consilium;
               ChartaNotitia  notitia;
        constans ChartaSilva* silvae[CHARTA_VICINIA];
                         s32  tx;
                         s32  ty;
} PensumTesserae;

nomen structura {
                 Piscina* silvae_piscina;
    constans ChartaSilva* silva;
                     b32  silva_fit;
                 Piscina* imaginis_piscina;
          constans Imago* imago;
                     i32  aetas;        /* quotiens picta */
                     i32  usus;         /* pulsus quo ultimum in fenestra */
                     b32  debita;
                     b32  fit;
} Locus;

nomen structura {
                s32  gradus;
                s32  latus;
            Piscina* piscina;
    ChartaConsilium* consilium;
                b32  consilium_fit;
              Locus* loci;
      ChartaNotitia  prior;
                s32  fines[IV];      /* x0 y0 x1 y1: tesserae petitae */
                s32  pictarum;       /* imagines quae nunc tenentur */
} Stratum;

nomen structura {
    OpificisTessera opus;
        OperisGenus genus;
                s32 stratum;
                s32 index;
} Opus;

structura ChartaViva {
                 Opifices* opifices;
              PensumFundi* fons;
                     Opus  opera[OPERA_MAXIMA];
                  Piscina* fundi_piscina;
             ChartaFundus* fundus;
                      b32  fundus_fit;
                      b32  fractum;      /* fundus aut consilium
                                          * defecit: nihil porro */
                      b32 aperta;       /* fenestra petitur */
                      i32 pulsus;
                  Stratum strata[STRATA_CHARTAE];
            ChartaNotitia notitia;
           PensumTesserae pensum;       /* extra acervum */
                      f32 via[VIA_PRIOR * II];
                      s32 viae;
                      f32 x;
                      f32 z;
         ChartaVivaNumeri numeri;
};


/* ==================================================
 * Opera (in filis operariis)
 * ================================================== */

interior b32
_abruptum (
    constans vacuum* datum)
{
    redde opificis_abruptum((constans OpificisContextus*)datum);
}

interior vacuum*
_opus_fundi (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans PensumFundi* p     = (constans PensumFundi*)ingressus;
              ChartaFons  fons  = p->fons;

    fons.regio     = &p->regio;
    fons.abruptum  = _abruptum;
    fons.datum     = contextus;
    redde charta_fundum_facere(piscina, &fons);
}

interior vacuum*
_opus_consilii (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans PensumConsilii* p = (constans PensumConsilii*)ingressus;

    (vacuum)contextus;
    redde charta_consilium_facere(piscina, p->fundus, p->gradus);
}

/* res faciendae in piscina brevi: exitus solus manet */
interior vacuum*
_opus_silvae (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans PensumTesserae* p = (constans PensumTesserae*)ingressus;
                    Piscina* q = piscina_generare_dynamicum(
                        "charta_viva: silva", PISCINA_SILVAE * IV);
                ChartaSilva* s;

    (vacuum)contextus;
    si (!q)
    {
        redde NIHIL;
    }
    s = charta_silvam_transcribere(piscina, charta_silvam_facere(q,
        p->consilium, p->tx, p->ty));
    piscina_destruere(q);
    redde s;
}

interior vacuum*
_opus_tesserae (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans PensumTesserae* p = (constans PensumTesserae*)ingressus;
             memoriae_index  n = CHARTA_TESSERA * CHARTA_TESSERA * IV;
                    Piscina* q = piscina_generare_dynamicum(
                        "charta_viva: tessera", PISCINA_OPERIS);
                      Imago* i = (Imago*)piscina_allocare(piscina,
                          magnitudo(Imago));
                      Imago picta;

    (vacuum)contextus;
    si (!q)
    {
        redde NIHIL;
    }
    picta = charta_tesseram_facere(q, p->consilium, &p->notitia,
        p->silvae, p->tx, p->ty);
    si (i)
    {
        *i         = picta;
        i->pixela  = picta.pixela ? (i8*)piscina_allocare(piscina, n)
            : NIHIL;
        si (i->pixela)
        {
            memcpy(i->pixela, picta.pixela, n);
        }
    }
    piscina_destruere(q);
    redde i && i->pixela ? i : NIHIL;
}


/* ==================================================
 * Notitia
 * ================================================== */

/* tesserae quas differentia tangit debentur */
interior vacuum
_debitas_notare (
    ChartaViva* v)
{
    s32 s;
    s32 k;

    per (s = ZEPHYRUM; s < STRATA_CHARTAE; s++)
    {
        Stratum* t = &v->strata[s];

        per (k = ZEPHYRUM; t->consilium && k < t->latus * t->latus; k++)
        {
            Locus* l = &t->loci[k];

            si (   !l->debita && charta_tessera_mutata(t->consilium,
                &t->prior, &v->notitia, k % t->latus, k / t->latus))
            {
                l->debita          = VERUM;
                v->numeri.debitae  += s == ZEPHYRUM ? I : ZEPHYRUM;
            }
        }
        si (t->consilium)
        {
            t->prior = v->notitia;
        }
    }
}

/* stratum novum: tesserae omnes, etiam papyrus sola */
interior vacuum
_omnes_debere (
    ChartaViva* v,
           s32  s)
{
    Stratum* t = &v->strata[s];
        s32  k;

    per (k = ZEPHYRUM; k < t->latus * t->latus; k++)
    {
        t->loci[k].debita = VERUM;
    }
    v->numeri.debitae  = s == ZEPHYRUM ? (i32)(t->latus * t->latus)
        : v->numeri.debitae;
    t->prior           = v->notitia;
}

interior vacuum
_notitiam_curare (
    ChartaViva* v,
           f32  x,
           f32  z)
{
    f32 d_x    = x - v->x;
    f32 d_z    = z - v->z;
    b32 novum  = FALSUM;
    s32 n;
    s32 k;

    si (d_x * d_x + d_z * d_z >= PASSUS_NOTITIAE * PASSUS_NOTITIAE)
    {
        v->x                       = x;
        v->z                       = z;
        v->viae                    += v->viae < VIA_PRIOR;
        v->via[v->viae * II - II]  = x;
        v->via[v->viae * II - I]   = z;
    }
    si (!v->strata[ZEPHYRUM].consilium || v->viae == ZEPHYRUM)
    {
        redde;
    }
    /* pauca per quadrum: via dum fundus parabatur longa esse potest */
    n = v->viae < VIAE_PER_QUADRUM ? v->viae : VIAE_PER_QUADRUM;
    per (k = ZEPHYRUM; k < n; k++)
    {
        novum = charta_notitia_videre(v->fundus, &v->notitia,
            v->via[k * II], v->via[k * II + I]) || novum;
    }
    v->viae -= n;
    memmove(v->via, v->via + n * II, (memoriae_index)(v->viae * II)
        * magnitudo(f32));
    si (novum)
    {
        _debitas_notare(v);
    }
}


/* ==================================================
 * Ordo
 * ================================================== */

/* opus sine exitu */
interior vacuum
_defectum_notare (
     ChartaViva* v,
    OperisGenus  genus)
{
    v->numeri.defecerunt++;
    v->fractum = v->fractum || genus == OPERIS_FUNDUS
        || genus == OPERIS_CONSILIUM || v->numeri.defecerunt > VIII;
}

/* Redde: tessera nova */
interior b32
_opus_metere (
    ChartaViva* v,
          Opus* o)
{
         vacuum* exitus   = NIHIL;
        Piscina* piscina  = NIHIL;
        Stratum* t        = &v->strata[o->stratum];
          Locus* l        = &t->loci[o->index];
    OperisGenus  genus    = o->genus;

    si (genus == OPERIS_NULLUM || !opifices_metere(v->opifices, o->opus,
        &exitus, &piscina))
    {
        redde FALSUM;
    }
    o->genus = OPERIS_NULLUM;
    si (!exitus)
    {
        _defectum_notare(v, genus);
        si (piscina)
        {
            piscina_destruere(piscina);
        }
    }
    commutatio (genus)
    {
        casus OPERIS_FUNDUS:
            v->fundus_fit     = FALSUM;
            v->fundus         = (ChartaFundus*)exitus;
            v->fundi_piscina  = exitus ? piscina : NIHIL;
            redde FALSUM;
        casus OPERIS_CONSILIUM:
            t->consilium_fit  = FALSUM;
            t->consilium      = (ChartaConsilium*)exitus;
            t->piscina        = exitus ? piscina : NIHIL;
            si (exitus)
            {
                v->numeri.parata = VERUM;
                _omnes_debere(v, o->stratum);
            }
            redde FALSUM;
        casus OPERIS_SILVA:
            l->silva_fit = FALSUM;
            si (exitus)
            {
                l->silva           = (constans ChartaSilva*)exitus;
                l->silvae_piscina  = piscina;
                v->numeri.silvarum++;
            }
            redde FALSUM;
        casus OPERIS_TESSERA:
            l->fit = FALSUM;
            si (!exitus)
            {
                si (!l->debita)
                {
                    l->debita = VERUM;
                    v->numeri.debitae += o->stratum == ZEPHYRUM ? I
                        : ZEPHYRUM;
                }
                redde FALSUM;
            }
            si (l->imaginis_piscina)
            {
                piscina_destruere(l->imaginis_piscina);
            }
            alioquin
            {
                t->pictarum++;
            }
            l->imago             = (constans Imago*)exitus;
            l->imaginis_piscina  = piscina;
            l->aetas++;
            v->numeri.tesserarum++;
            redde VERUM;
        casus OPERIS_NULLUM:
        ordinarius:
            redde FALSUM;
    }
}

interior b32
_in_finibus (
    constans Stratum* t,
                 s32  index)
{
    s32 x = index % t->latus;
    s32 y = index / t->latus;

    redde x >= t->fines[ZEPHYRUM] && y >= t->fines[I]
        && x < t->fines[II] && y < t->fines[III];
}

/* debita proxima: stratum primum viatori, propius mediae fenestrae
 * (extra fenestram nulla). -1: nihil */
interior s32
_proximam (
    constans ChartaViva* v,
                    s32  s)
{
    constans Stratum* t       = &v->strata[s];
                 f32  optima  = 1.0e30f;
                 s32  index   = -I;
                 f32  px;
                 f32  py;
                 s32  k;

    si (s == ZEPHYRUM)
    {
        si (v->numeri.debitae == ZEPHYRUM)
        {
            redde -I;
        }
        charta_consilii_locus(t->consilium, v->x, v->z, &px, &py);
    }
    alioquin
    {
        px  = (f32)((t->fines[ZEPHYRUM] + t->fines[II])
            * CHARTA_TESSERA) * 0.5f;
        py  = (f32)((t->fines[I] + t->fines[III]) * CHARTA_TESSERA)
            * 0.5f;
    }
    per (k = ZEPHYRUM; k < t->latus * t->latus; k++)
    {
        f32 d_x = ((f32)(k % t->latus) + 0.5f) * (f32)CHARTA_TESSERA
            - px;
        f32 d_y = ((f32)(k / t->latus) + 0.5f) * (f32)CHARTA_TESSERA
            - py;
        f32 d = d_x * d_x + d_y * d_y;

        si (   t->loci[k].debita && !t->loci[k].fit && d < optima
            && (s == ZEPHYRUM || _in_finibus(t, k)))
        {
            optima  = d;
            index   = k;
        }
    }
    redde index;
}

interior b32
_opus_ponere (
         ChartaViva* v,
               Opus* o,
        OperisGenus  genus,
                s32  stratum,
                s32  index,
    OpificisTessera  opus)
{
    si (!opus)
    {
        redde FALSUM;
    }
    (vacuum)v;
    o->opus     = opus;
    o->genus    = genus;
    o->stratum  = stratum;
    o->index    = index;
    redde VERUM;
}

/* tessera proxima strati, aut silva quam ea desiderat. FALSUM: nihil
 * nunc mittendum */
interior b32
_tesseram_mittere (
    ChartaViva* v,
          Opus* o,
           s32  s)
{
           Stratum* t      = &v->strata[s];
    PensumTesserae* p      = &v->pensum;
               b32  deest  = FALSUM;
               s32  index  = _proximam(v, s);
               s32  j;

    si (index < ZEPHYRUM)
    {
        redde FALSUM;
    }
    p->consilium  = t->consilium;
    p->tx         = index % t->latus;
    p->ty         = index / t->latus;
    per (j = ZEPHYRUM; j < (s32)CHARTA_VICINIA; j++)
    {
          s32  x = index % t->latus + j % III - I;
          s32  y = index / t->latus + j / III - I;
        Locus* l;

        p->silvae[j] = NIHIL;
        si (   x < ZEPHYRUM || y < ZEPHYRUM || x >= t->latus
            || y >= t->latus)
        {
            perge;
        }
        l             = &t->loci[y * t->latus + x];
        p->silvae[j]  = l->silva;
        si (   l->silva
            || !charta_tessera_silvosa(t->consilium, &v->notitia,
            x, y))
        {
            perge;
        }
        deest = VERUM;
        si (!l->silva_fit)
        {
            p->tx = x;
            p->ty = y;
            l->silva_fit = _opus_ponere(v, o, OPERIS_SILVA, s, y
                * t->latus + x, opifices_mittere(v->opifices,
                _opus_silvae, p, magnitudo(*p), PISCINA_SILVAE));
            redde l->silva_fit;
        }
    }
    si (deest)
    {
        redde FALSUM;
    }
    p->notitia = v->notitia;
    si (!_opus_ponere(v, o, OPERIS_TESSERA, s, index, opifices_mittere(
        v->opifices, _opus_tesserae, p, magnitudo(*p),
        PISCINA_IMAGINIS)))
    {
        redde FALSUM;
    }
    t->loci[index].fit     = VERUM;
    t->loci[index].debita  = FALSUM;
    v->numeri.debitae      -= s == ZEPHYRUM ? I : ZEPHYRUM;
    redde VERUM;
}

interior b32
_mittere (
    ChartaViva* v,
          Opus* o)
{
    Stratum* propius = &v->strata[I];
        s32  s;

    si (!v->fundus)
    {
        v->fundus_fit = v->fundus_fit || _opus_ponere(v, o,
            OPERIS_FUNDUS, ZEPHYRUM, ZEPHYRUM, opifices_mittere(
            v->opifices, _opus_fundi, v->fons, magnitudo(*v->fons),
            PISCINA_FUNDI));
        redde FALSUM;
    }
    per (s = ZEPHYRUM; s < STRATA_CHARTAE; s++)
    {
        Stratum* t = &v->strata[s];

        si (   !t->consilium && !t->consilium_fit
            && (s == ZEPHYRUM || v->aperta))
        {
            PensumConsilii c;

            c.fundus = v->fundus;
            c.gradus = t->gradus;
            t->consilium_fit  = _opus_ponere(v, o, OPERIS_CONSILIUM, s,
                ZEPHYRUM, opifices_mittere(v->opifices, _opus_consilii,
                &c, magnitudo(c), PISCINA_CONSILII));
            redde t->consilium_fit;
        }
    }
    /* charta tota prima: sine ea papyrus lacera videtur */
    si (   v->strata[ZEPHYRUM].consilium
        && _tesseram_mittere(v, o, ZEPHYRUM))
    {
        redde VERUM;
    }
    redde v->aperta && propius->consilium && _tesseram_mittere(v, o, I);
}

/* imagines propiores: diutissime extra fenestram primae cedunt */
interior vacuum
_propiores_dimittere (
    ChartaViva* v)
{
    Stratum* t = &v->strata[I];

    dum (t->pictarum > PROPIORES_TENENDAE)
    {
        s32 vetus = -I;
        s32 k;

        per (k = ZEPHYRUM; k < t->latus * t->latus; k++)
        {
            si (   t->loci[k].imago && !_in_finibus(t, k)
                && (vetus < ZEPHYRUM
                || t->loci[k].usus < t->loci[vetus].usus))
            {
                vetus = k;
            }
        }
        si (vetus < ZEPHYRUM)
        {
            redde;
        }
        piscina_destruere(t->loci[vetus].imaginis_piscina);
        t->loci[vetus].imaginis_piscina  = NIHIL;
        t->loci[vetus].imago             = NIHIL;
        t->loci[vetus].debita            = VERUM;
        t->pictarum--;
    }
}


/* ==================================================
 * Publica
 * ================================================== */

ChartaViva*
charta_vivam_creare (
                Piscina* piscina,
               Opifices* opifices,
    constans ChartaFons* fons,
                    s32  gradus)
{
    ChartaViva* v;
           s32  s;

    si (   !piscina || !opifices || !fons || !fons->regio
        || !fons->orbis
        || gradus < I || gradus > (s32)CHARTA_GRADUS_MAXIMUS)
    {
        redde NIHIL;
    }
    v = (ChartaViva*)piscina_allocare(piscina, magnitudo(ChartaViva));
    si (!v)
    {
        redde NIHIL;
    }
    memset(v, ZEPHYRUM, magnitudo(*v));
    v->fons  = (PensumFundi*)piscina_allocare(piscina,
        magnitudo(PensumFundi));
    si (!v->fons)
    {
        redde NIHIL;
    }
    per (s = ZEPHYRUM; s < STRATA_CHARTAE; s++)
    {
           Stratum* t = &v->strata[s];
    memoriae_index  n;

        t->gradus  = s == ZEPHYRUM ? gradus : CHARTA_VIVAE_PROPIOR;
        t->latus   = t->gradus * CHARTA_TESSERAE_LATUS;
        n          = (memoriae_index)(t->latus * t->latus)
            * magnitudo(Locus);
        t->loci    = (Locus*)piscina_allocare(piscina, n);
        si (!t->loci)
        {
            redde NIHIL;
        }
        memset(t->loci, ZEPHYRUM, n);
    }
    v->fons->regio  = *fons->regio;
    v->fons->fons   = *fons;
    v->opifices     = opifices;
    v->x            = 1.0e9f;
    redde v;
}

vacuum
charta_vivam_destruere (
    ChartaViva* v)
{
    s32 s;
    s32 k;

    si (!v)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < OPERA_MAXIMA; k++)
    {
        si (v->opera[k].genus == OPERIS_NULLUM)
        {
            perge;
        }
        /* opus currens fundum, consilium, silvas legit: ergo finem eius
         * exspectamus antequam solvuntur; fundus solus nihil nostrum
         * legit et longus est */
        si (v->opera[k].genus != OPERIS_FUNDUS)
        {
            (vacuum)opifices_exspectare(v->opifices, v->opera[k].opus,
                ZEPHYRUM);
        }
        opifices_abicere(v->opifices, v->opera[k].opus);
        v->opera[k].genus = OPERIS_NULLUM;
    }
    per (s = ZEPHYRUM; s < STRATA_CHARTAE; s++)
    {
        Stratum* t = &v->strata[s];

        per (k = ZEPHYRUM; k < t->latus * t->latus; k++)
        {
            si (t->loci[k].silvae_piscina)
            {
                piscina_destruere(t->loci[k].silvae_piscina);
            }
            si (t->loci[k].imaginis_piscina)
            {
                piscina_destruere(t->loci[k].imaginis_piscina);
            }
        }
        si (t->piscina)
        {
            piscina_destruere(t->piscina);
        }
        memset(t->loci, ZEPHYRUM, (memoriae_index)(t->latus * t->latus)
            * magnitudo(Locus));
        t->piscina    = NIHIL;
        t->consilium  = NIHIL;
        t->pictarum   = ZEPHYRUM;
    }
    si (v->fundi_piscina)
    {
        piscina_destruere(v->fundi_piscina);
    }
    v->fundi_piscina  = NIHIL;
    v->fundus         = NIHIL;
    v->fractum        = VERUM;
}

b32
charta_vivam_curare (
    ChartaViva* v,
           f32  x,
           f32  z)
{
    b32 nova = FALSUM;
    s32 n;
    s32 k;

    si (!v || v->fractum)
    {
        redde FALSUM;
    }
    v->pulsus++;
    per (k = ZEPHYRUM; k < OPERA_MAXIMA; k++)
    {
        nova = _opus_metere(v, &v->opera[k]) || nova;
    }
    si (v->fractum)
    {
        redde nova;
    }
    _notitiam_curare(v, x, z);
    _propiores_dimittere(v);
    /* dum homo ambulat opus UNUM; dum chartam spectat mundus stat et
     * operarii omnes vacant */
    n = v->aperta ? OPERA_MAXIMA : I;
    per (k = ZEPHYRUM; k < OPERA_MAXIMA; k++)
    {
        n -= v->opera[k].genus != OPERIS_NULLUM ? I : ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < OPERA_MAXIMA && n > ZEPHYRUM; k++)
    {
        si (v->opera[k].genus == OPERIS_NULLUM)
        {
            si (!_mittere(v, &v->opera[k]))
            {
                frange;
            }
            n--;
        }
    }
    redde nova;
}

vacuum
charta_vivam_aperire (
    ChartaViva* v,
           b32  aperta,
           s32  x0,
           s32  y0,
           s32  x1,
           s32  y1)
{
    Stratum* t;
        s32  x;
        s32  y;

    si (!v)
    {
        redde;
    }
    t                   = &v->strata[I];
    v->aperta           = aperta;
    t->fines[ZEPHYRUM]  = x0 < ZEPHYRUM ? ZEPHYRUM : x0;
    t->fines[I]         = y0 < ZEPHYRUM ? ZEPHYRUM : y0;
    t->fines[II]        = !aperta ? ZEPHYRUM : x1 > t->latus ? t->latus
        : x1;
    t->fines[III]       = !aperta ? ZEPHYRUM : y1 > t->latus ? t->latus
        : y1;
    per (y = t->fines[I]; y < t->fines[III]; y++)
    {
        per (x = t->fines[ZEPHYRUM]; x < t->fines[II]; x++)
        {
            t->loci[y * t->latus + x].usus = v->pulsus;
        }
    }
}

s32
charta_vivae_latus (
    constans ChartaViva* v,
                    s32  stratum)
{
    redde v && stratum >= ZEPHYRUM && stratum < STRATA_CHARTAE
        ? v->strata[stratum].latus : ZEPHYRUM;
}

constans Imago*
charta_vivae_tessera (
    constans ChartaViva* v,
                    s32  stratum,
                    s32  tx,
                    s32  ty,
                    i32* aetas)
{
               s32  n = charta_vivae_latus(v, stratum);
    constans Locus* l;

    si (tx < ZEPHYRUM || ty < ZEPHYRUM || tx >= n || ty >= n)
    {
        redde NIHIL;
    }
    l = &v->strata[stratum].loci[ty * n + tx];
    si (aetas)
    {
        *aetas = l->aetas;
    }
    redde l->imago;
}

b32
charta_viva_quieta (
    constans ChartaViva* v)
{
    s32 k;

    si (!v || v->fractum)
    {
        redde VERUM;
    }
    per (k = ZEPHYRUM; k < OPERA_MAXIMA; k++)
    {
        si (v->opera[k].genus != OPERIS_NULLUM)
        {
            redde FALSUM;
        }
    }
    si (!v->strata[ZEPHYRUM].consilium || v->numeri.debitae > ZEPHYRUM
        || v->viae > ZEPHYRUM)
    {
        redde FALSUM;
    }
    redde !v->aperta || (v->strata[I].consilium && _proximam(v, I)
        < ZEPHYRUM);
}

vacuum
charta_vivae_numeri (
    constans ChartaViva* v,
       ChartaVivaNumeri* numeri)
{
    *numeri = v->numeri;
}

b32
charta_vivae_locus (
    constans ChartaViva* v,
                    f32  x,
                    f32  z,
                    f32* u,
                    f32* w)
{
    constans Stratum* t = v ? &v->strata[ZEPHYRUM] : NIHIL;

    si (!t || !t->consilium)
    {
        redde FALSUM;
    }
    charta_consilii_locus(t->consilium, x, z, u, w);
    *u /= (f32)(t->latus * CHARTA_TESSERA);
    *w /= (f32)(t->latus * CHARTA_TESSERA);
    redde VERUM;
}

constans ChartaNotitia*
charta_vivae_notitia (
    constans ChartaViva* v)
{
    redde v ? &v->notitia : NIHIL;
}

vacuum
charta_vivae_notitiam_ponere (
                ChartaViva* v,
    constans ChartaNotitia* notitia)
{
    si (!v || !notitia)
    {
        redde;
    }
    v->notitia  = *notitia;
    v->viae     = ZEPHYRUM;
    v->x        = 1.0e9f;
    _debitas_notare(v);
}
