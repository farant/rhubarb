/* charta_viva.c - vide charta_viva.h */

#include "charta_viva.h"
#include <string.h>

#define LATUS_MAXIMUM   (CHARTA_GRADUS_MAXIMUS * CHARTA_TESSERAE_LATUS)
#define TESSERAE_MAXIMAE (LATUS_MAXIMUM * LATUS_MAXIMUM)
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
                 Piscina* imaginis_piscina;
          constans Imago* imago;
                     b32  debita;
} Locus;

structura ChartaViva {
                 Opifices* opifices;
              PensumFundi* fons;
                      s32  gradus;
                      s32  latus;
          OpificisTessera  opus;
              OperisGenus  genus;
                      s32  operis_index;
                  Piscina* fundi_piscina;
             ChartaFundus* fundus;
                  Piscina* consilii_piscina;
          ChartaConsilium* consilium;
                      b32  fractum;      /* fundus aut consilium
                                          * defecit: nihil porro */
                    Locus* loci;
            ChartaNotitia  notitia;
            ChartaNotitia  prior;
           PensumTesserae  pensum;       /* extra acervum */
                      f32  via[VIA_PRIOR * II];
                      s32  viae;
                      f32  x;
                      f32  z;
         ChartaVivaNumeri  numeri;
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
    constans PensumFundi* p    = (constans PensumFundi*)ingressus;
              ChartaFons  fons = p->fons;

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
                      Imago  picta;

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
    s32 k;

    per (k = ZEPHYRUM; k < v->latus * v->latus; k++)
    {
        Locus* l = &v->loci[k];

        si (!l->debita && charta_tessera_mutata(v->consilium, &v->prior,
            &v->notitia, k % v->latus, k / v->latus))
        {
            l->debita = VERUM;
            v->numeri.debitae++;
        }
    }
    v->prior = v->notitia;
}

interior vacuum
_notitiam_curare (
    ChartaViva* v,
           f32  x,
           f32  z)
{
    f32 d_x   = x - v->x;
    f32 d_z   = z - v->z;
    b32 novum = FALSUM;
    s32 n;
    s32 k;

    si (d_x * d_x + d_z * d_z >= PASSUS_NOTITIAE * PASSUS_NOTITIAE)
    {
        v->x  = x;
        v->z  = z;
        v->viae += v->viae < VIA_PRIOR;
        v->via[v->viae * II - II]  = x;
        v->via[v->viae * II - I]   = z;
    }
    si (!v->consilium || v->viae == ZEPHYRUM)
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

interior b32
_metere (
    ChartaViva* v)
{
     vacuum* exitus  = NIHIL;
    Piscina* piscina = NIHIL;
      Locus* l       = &v->loci[v->operis_index];

    si (v->genus == OPERIS_NULLUM || !opifices_metere(v->opifices,
        v->opus, &exitus, &piscina))
    {
        redde FALSUM;
    }
    si (!exitus)
    {
        v->numeri.defecerunt++;
        v->fractum = v->fractum || v->genus == OPERIS_FUNDUS
            || v->genus == OPERIS_CONSILIUM || v->numeri.defecerunt
            > VIII;
        si (piscina)
        {
            piscina_destruere(piscina);
        }
        si (v->genus == OPERIS_TESSERA && !l->debita)
        {
            l->debita = VERUM;
            v->numeri.debitae++;
        }
        v->genus = OPERIS_NULLUM;
        redde FALSUM;
    }
    commutatio (v->genus)
    {
        casus OPERIS_FUNDUS:
            v->fundus         = (ChartaFundus*)exitus;
            v->fundi_piscina  = piscina;
            frange;
        casus OPERIS_CONSILIUM:
            v->consilium         = (ChartaConsilium*)exitus;
            v->consilii_piscina  = piscina;
            v->numeri.parata     = VERUM;
            _debitas_notare(v);
            frange;
        casus OPERIS_SILVA:
            l->silva           = (constans ChartaSilva*)exitus;
            l->silvae_piscina  = piscina;
            v->numeri.silvarum++;
            frange;
        casus OPERIS_TESSERA:
            si (l->imaginis_piscina)
            {
                piscina_destruere(l->imaginis_piscina);
            }
            l->imago             = (constans Imago*)exitus;
            l->imaginis_piscina  = piscina;
            v->numeri.tesserarum++;
            v->genus = OPERIS_NULLUM;
            redde VERUM;
        casus OPERIS_NULLUM:
        ordinarius:
            frange;
    }
    v->genus = OPERIS_NULLUM;
    redde FALSUM;
}

/* debita proxima viatori, aut -1 */
interior s32
_proximam (
    constans ChartaViva* v)
{
    f32 optima = 1.0e30f;
    s32 index  = -I;
    f32 px;
    f32 py;
    s32 k;

    si (v->numeri.debitae == ZEPHYRUM)
    {
        redde -I;
    }
    charta_consilii_locus(v->consilium, v->x, v->z, &px, &py);
    per (k = ZEPHYRUM; k < v->latus * v->latus; k++)
    {
        f32 d_x = ((f32)(k % v->latus) + 0.5f) * (f32)CHARTA_TESSERA - px;
        f32 d_y = ((f32)(k / v->latus) + 0.5f) * (f32)CHARTA_TESSERA - py;
        f32 d   = d_x * d_x + d_y * d_y;

        si (v->loci[k].debita && d < optima)
        {
            optima  = d;
            index   = k;
        }
    }
    redde index;
}

interior vacuum
_mittere (
    ChartaViva* v)
{
    PensumTesserae* p = &v->pensum;
               s32  index;
               s32  j;

    si (v->genus != OPERIS_NULLUM || v->fractum)
    {
        redde;
    }
    v->operis_index = ZEPHYRUM;
    si (!v->fundus)
    {
        v->opus   = opifices_mittere(v->opifices, _opus_fundi, v->fons,
            magnitudo(*v->fons), PISCINA_FUNDI);
        v->genus  = v->opus ? OPERIS_FUNDUS : OPERIS_NULLUM;
        redde;
    }
    si (!v->consilium)
    {
        PensumConsilii c;

        c.fundus  = v->fundus;
        c.gradus  = v->gradus;
        v->opus   = opifices_mittere(v->opifices, _opus_consilii, &c,
            magnitudo(c), PISCINA_CONSILII);
        v->genus  = v->opus ? OPERIS_CONSILIUM : OPERIS_NULLUM;
        redde;
    }
    index = _proximam(v);
    si (index < ZEPHYRUM)
    {
        redde;
    }
    p->consilium  = v->consilium;
    p->tx         = index % v->latus;
    p->ty         = index / v->latus;
    per (j = ZEPHYRUM; j < (s32)CHARTA_VICINIA; j++)
    {
        s32 x = p->tx + j % III - I;
        s32 y = p->ty + j / III - I;

        p->silvae[j] = NIHIL;
        si (x < ZEPHYRUM || y < ZEPHYRUM || x >= v->latus
            || y >= v->latus)
        {
            perge;
        }
        p->silvae[j] = v->loci[y * v->latus + x].silva;
        si (!p->silvae[j])
        {
            p->tx            = x;
            p->ty            = y;
            v->operis_index  = y * v->latus + x;
            v->opus          = opifices_mittere(v->opifices,
                _opus_silvae, p, magnitudo(*p), PISCINA_SILVAE);
            v->genus         = v->opus ? OPERIS_SILVA : OPERIS_NULLUM;
            redde;
        }
    }
    p->notitia       = v->notitia;
    v->operis_index  = index;
    v->opus          = opifices_mittere(v->opifices, _opus_tesserae, p,
        magnitudo(*p), PISCINA_IMAGINIS);
    si (v->opus)
    {
        v->genus               = OPERIS_TESSERA;
        v->loci[index].debita  = FALSUM;
        v->numeri.debitae--;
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

    si (   !piscina || !opifices || !fons || !fons->regio || !fons->orbis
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
    v->loci  = (Locus*)piscina_allocare(piscina, TESSERAE_MAXIMAE
        * magnitudo(Locus));
    si (!v->fons || !v->loci)
    {
        redde NIHIL;
    }
    memset(v->loci, ZEPHYRUM, TESSERAE_MAXIMAE * magnitudo(Locus));
    v->fons->regio  = *fons->regio;
    v->fons->fons   = *fons;
    v->opifices     = opifices;
    v->gradus       = gradus;
    v->latus        = gradus * CHARTA_TESSERAE_LATUS;
    v->x            = 1.0e9f;
    redde v;
}

vacuum
charta_vivam_destruere (
    ChartaViva* v)
{
    s32 k;

    si (!v)
    {
        redde;
    }
    si (v->genus != OPERIS_NULLUM)
    {
        /* opus currens fundum, consilium, silvas legit: ergo finem eius
         * exspectamus antequam solvuntur; fundus solus nihil nostrum
         * legit et longus est */
        si (v->genus != OPERIS_FUNDUS)
        {
            (vacuum)opifices_exspectare(v->opifices, v->opus, ZEPHYRUM);
        }
        opifices_abicere(v->opifices, v->opus);
        v->genus = OPERIS_NULLUM;
    }
    per (k = ZEPHYRUM; k < TESSERAE_MAXIMAE; k++)
    {
        si (v->loci[k].silvae_piscina)
        {
            piscina_destruere(v->loci[k].silvae_piscina);
        }
        si (v->loci[k].imaginis_piscina)
        {
            piscina_destruere(v->loci[k].imaginis_piscina);
        }
    }
    si (v->consilii_piscina)
    {
        piscina_destruere(v->consilii_piscina);
    }
    si (v->fundi_piscina)
    {
        piscina_destruere(v->fundi_piscina);
    }
    memset(v->loci, ZEPHYRUM, TESSERAE_MAXIMAE * magnitudo(Locus));
    v->consilii_piscina  = NIHIL;
    v->fundi_piscina     = NIHIL;
    v->consilium         = NIHIL;
    v->fundus            = NIHIL;
    v->fractum           = VERUM;
}

b32
charta_vivam_curare (
    ChartaViva* v,
           f32  x,
           f32  z)
{
    b32 nova;

    si (!v || v->fractum)
    {
        redde FALSUM;
    }
    nova = _metere(v);
    _notitiam_curare(v, x, z);
    _mittere(v);
    redde nova;
}

s32
charta_vivae_latus (
    constans ChartaViva* v)
{
    redde v ? v->latus : ZEPHYRUM;
}

constans Imago*
charta_vivae_tessera (
    constans ChartaViva* v,
                    s32  tx,
                    s32  ty)
{
    si (!v || tx < ZEPHYRUM || ty < ZEPHYRUM || tx >= v->latus
        || ty >= v->latus)
    {
        redde NIHIL;
    }
    redde v->loci[ty * v->latus + tx].imago;
}

b32
charta_viva_quieta (
    constans ChartaViva* v)
{
    redde !v || v->fractum || (v->consilium && v->genus == OPERIS_NULLUM
        && v->numeri.debitae == ZEPHYRUM && v->viae == ZEPHYRUM);
}

vacuum
charta_vivae_numeri (
    constans ChartaViva* v,
       ChartaVivaNumeri* numeri)
{
    *numeri = v->numeri;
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
    v->notitia = *notitia;
    si (v->consilium)
    {
        _debitas_notare(v);
    }
}
