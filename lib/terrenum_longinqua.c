/* terrenum_longinqua.c - terra longinqua: vide terrenum_longinqua.h */
#include "terrenum_longinqua.h"
#include "terrenum_statua.h"
#include "statua_copia.h"
#include "statua_textus.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

/* labor magnus est et cum opere perit; tessera statuam compactam
 * tenet (statua_copia.h), ergo piscina eius parva incipit */
#define PISCINA_LABORIS     ((memoriae_index)CXXVIII * MXXIV)
#define PISCINA_LONGINQUAE  ((memoriae_index)IV * MXXIV)

nomen structura {
                    b32  vivit;
                    b32  struitur;   /* opus in ordine */
                    s32  tx;
                    s32  t_z;
        OpificisTessera  opus;
                Piscina* piscina;
                 Statua* statua;
     StereometriaMatrix* matrices;
          StatuaSphaera* sphaerae;
} Longinqua;

/* quod opus accipit (copia: opifices.h R1; nullus index) */
nomen structura {
                TerrenumRegio regio;
    TerrenumArboresLonginquae arbores;
                          s32 tx;
                          s32 t_z;
     TerrenumLonginquaMensura mensura;
} Ingressus;

structura TerrenumLonginqua {
                TerrenumRegio  regio;
    TerrenumArboresLonginquae  arbores;
                          i32  radius;
     TerrenumLonginquaMensura  mensura;
                     Opifices* opifices;
    TerrenumLonginquaDimissio  dimissio;
                       vacuum* dimissionis_ctx;
      TerrenumLonginquaNumeri  numeri;
                TerrenumForma  formae[TERRENUM_LONGINQUA_FORMAE];
                          i32  formarum;
                    Longinqua  tesserae[TERRENUM_LONGINQUA_MAXIMAE];
};

s32
terrenum_longinqua_index (
    f32 x)
{
    redde (s32)floor((f64)(x / TERRENUM_LONGINQUA_LATUS));
}

interior s32
_distantia (
    s32 dx,
    s32 d_z)
{
    s32 a = dx < ZEPHYRUM ? -dx : dx;
    s32 b = d_z < ZEPHYRUM ? -d_z : d_z;

    redde a > b ? a : b;
}

/* sedes tesserae (viva aut in structione), aut NIHIL */
interior Longinqua*
_invenire (
    TerrenumLonginqua* t,
                  s32  tx,
                  s32  t_z)
{
    i32 k;

    per (k = ZEPHYRUM; k < TERRENUM_LONGINQUA_MAXIMAE; k++)
    {
        Longinqua* q = &t->tesserae[k];

        si ((q->vivit || q->struitur) && q->tx == tx && q->t_z == t_z)
        {
            redde q;
        }
    }
    redde NIHIL;
}

interior Longinqua*
_sedem_liberam (
    TerrenumLonginqua* t)
{
    i32 k;

    per (k = ZEPHYRUM; k < TERRENUM_LONGINQUA_MAXIMAE; k++)
    {
        si (!t->tesserae[k].vivit && !t->tesserae[k].struitur)
        {
            redde &t->tesserae[k];
        }
    }
    redde NIHIL;
}

interior vacuum
_dimittere (
    TerrenumLonginqua* t,
            Longinqua* q)
{
    si (q->struitur)
    {
        opifices_abicere(t->opifices, q->opus);
        t->numeri.pendentes--;
        memset(q, ZEPHYRUM, magnitudo(*q));
        redde;
    }
    si (!q->vivit)
    {
        redde;
    }
    si (t->dimissio)
    {
        t->dimissio(t->dimissionis_ctx, q->statua);
    }
    piscina_destruere(q->piscina);
    memset(q, ZEPHYRUM, magnitudo(*q));
    t->numeri.vivae--;
    t->numeri.dimissae++;
}

/* an forma (cum margine) quadratum tesserae tangat */
interior b32
_forma_tangit (
    constans TerrenumForma* f,
                       f32  latus,
                       s32  tx,
                       s32  t_z)
{
    f32 ambitus  = f->radius + f->margo;
    f32 x0       = (f32)tx * latus;
    f32 z0       = (f32)t_z * latus;

    redde f->altitudo
        && f->x + ambitus >= x0
        && f->x - ambitus <= x0 + latus
        && f->z + ambitus >= z0
        && f->z - ambitus <= z0 + latus;
}

interior b32
_formae_eaedem (
    constans TerrenumForma* a,
    constans TerrenumForma* b)
{
    redde a->altitudo == b->altitudo && a->datum == b->datum
        && a->x == b->x && a->z == b->z && a->radius == b->radius
        && a->margo == b->margo && a->basis == b->basis
        && a->aetas_areae == b->aetas_areae;
}

/* SILVA IN HORIZONTE: procul arbores non pinguntur; ubi silva stat
 * textura soli ad colorem comarum obscuratur (color unus, aestivus:
 * tempus anni horizon nondum sequitur) */
#define SILVAE_VIS  1.7f

interior vacuum
_silvam_tingere (
    constans Ingressus* p,
                Statua* statua)
{
    hic_manens constans f32 COMA[III]  = { 38.0f, 74.0f, 46.0f };
                        f32 x0         =
                            (f32)p->tx * p->mensura.latus;
                        f32 z0         =
                            (f32)p->t_z * p->mensura.latus;
                        i32 k;

    per (k = ZEPHYRUM; k < statua->texturarum; k++)
    {
        Imago* imago = &statua->texturae[k];
          i32  x;
          i32  y;

        si (!imago->pixela || imago->latitudo < I)
        {
            perge;
        }
        per (y = ZEPHYRUM; y < imago->altitudo; y++)
        {
            per (x = ZEPHYRUM; x < imago->latitudo; x++)
            {
                 i8* c = imago->pixela + ((memoriae_index)y
                     * (memoriae_index)imago->latitudo
                     + (memoriae_index)x) * IV;
                f32 d = terrenum_silva(&p->regio,
                    x0 + ((f32)x + 0.5f) * p->mensura.latus
                        / (f32)imago->latitudo,
                    z0 + ((f32)y + 0.5f) * p->mensura.latus
                        / (f32)imago->altitudo) * SILVAE_VIS;
                i32 j;

                d = d > 0.85f ? 0.85f : d;

                per (j = ZEPHYRUM; j < III; j++)
                {
                    c[j] = (i8)((f32)c[j] + (COMA[j] - (f32)c[j]) * d
                        + 0.5f);
                }
            }
        }
    }
}

/* OPUS (opifices.h): functio pura ingressus sui. Tessera tota in
 * piscina operis, quae in messe piscina tesserae fit. Vocat
 * terrenum_statua, terrenum, statua, stereometria (index
 * bibliothecarum in opifices.h). In filo operarii aut vocantis. */
interior vacuum*
_opus (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans Ingressus* p = (constans Ingressus*)ingressus;
             Longinqua* q = (Longinqua*)piscina_allocare(piscina,
                 magnitudo(Longinqua));
               Piscina* labor;

    (vacuum)contextus;
    si (!q)
    {
        redde NIHIL;
    }
    memset(q, ZEPHYRUM, magnitudo(*q));
    q->tx   = p->tx;
    q->t_z  = p->t_z;
    labor   = piscina_generare_dynamicum("longinqua: labor",
        PISCINA_LABORIS);
    si (!labor)
    {
        redde NIHIL;
    }
    q->statua  = statua_copiare(
        terrenum_statuam_longinquam_arboream_struere(&p->regio,
            (f32)p->tx * p->mensura.latus,
            (f32)p->t_z * p->mensura.latus, p->mensura.latus,
            p->mensura.facies, p->mensura.pixela, p->mensura.demissio,
            &p->arbores, labor),
        NIHIL, ZEPHYRUM, piscina);
    piscina_destruere(labor);
    si (!q->statua)
    {
        redde NIHIL;
    }
    si (p->mensura.horizontis)
    {
        i32 k;

        per (k = ZEPHYRUM; k < q->statua->materiarum; k++)
        {
            q->statua->materiae[k].longinqua   = FALSUM;
            q->statua->materiae[k].horizontis  = VERUM;
        }
        _silvam_tingere(p, q->statua);
    }
    q->matrices  = (StereometriaMatrix*)piscina_allocare(piscina,
        ((memoriae_index)q->statua->nodorum + I)
            * magnitudo(StereometriaMatrix));
    q->sphaerae  = statua_sphaerae_partium(q->statua, piscina);
    si (!q->matrices || !q->sphaerae)
    {
        redde NIHIL;
    }
    statua_positura(q->statua, -I, 0.0f, q->matrices);
    (vacuum)statua_texere(q->statua, piscina);
    redde q;
}

interior vacuum
_ingressum_implere (
    constans TerrenumLonginqua* t,
                           s32  tx,
                           s32  t_z,
                     Ingressus* ingressus)
{
    /* octeti inter campos quoque definiti: copia tota transit */
    memset(ingressus, ZEPHYRUM, magnitudo(*ingressus));
    ingressus->regio    = t->regio;
    ingressus->arbores  = t->arbores;
    ingressus->tx       = tx;
    ingressus->t_z      = t_z;
    ingressus->mensura  = t->mensura;
    /* formae positae quae tesseram tangunt */
    {
        i32 n = ZEPHYRUM;
        i32 k;

        memset(ingressus->regio.formae, ZEPHYRUM,
            magnitudo(ingressus->regio.formae));
        per (k = ZEPHYRUM; k < t->formarum
            && n < TERRENUM_FORMAE_MAXIMAE; k++)
        {
            si (_forma_tangit(&t->formae[k], t->mensura.latus, tx,
                t_z))
            {
                ingressus->regio.formae[n++] = t->formae[k];
            }
        }
    }
}

/* colores arborum longinquarum tabulae praesentis in materias
 * statuae (statua sine materiis arboreis: nihil) */
interior vacuum
_arbores_tingere (
    constans TerrenumLonginqua* t,
                        Statua* statua)
{
    i32 g;

    si (   !statua || statua->materiarum
        < TERRENUM_STATUAE_MATERIA_LONGINQUA + t->regio.specierum)
    {
        redde;
    }
    per (g = ZEPHYRUM; g < t->regio.specierum; g++)
    {
        constans TerrenumArborLonginqua* a = &t->arbores.genera[g];
                          StatuaMateria* m = &statua->materiae[
                              TERRENUM_STATUAE_MATERIA_LONGINQUA + g];

        m->nivalis          = a->nivalis;
        m->color[ZEPHYRUM]  = a->color[ZEPHYRUM];
        m->color[I]         = a->color[I];
        m->color[II]        = a->color[II];
        m->color[III]       = a->nuda ? 0.0f : 1.0f;
        m->limen_alpha      = a->nuda ? 0.5f : -1.0f;
    }
}

interior vacuum
_recipere (
     TerrenumLonginqua* t,
             Longinqua* q,
    constans Longinqua* exitus,
               Piscina* piscina)
{
    *q           = *exitus;
    q->piscina   = piscina;
    q->struitur  = FALSUM;
    q->opus      = ZEPHYRUM;
    q->vivit     = VERUM;
    /* tempus anni dum opus pendebat mutari potuit */
    _arbores_tingere(t, q->statua);
    t->numeri.vivae++;
    t->numeri.structae++;
}

/* in vocatu ipso struere */
interior b32
_struere (
    TerrenumLonginqua* t,
                  s32  tx,
                  s32  t_z)
{
    Ingressus  ingressus;
    Longinqua* q = _sedem_liberam(t);
    Longinqua* exitus;
      Piscina* piscina;

    si (!q)
    {
        redde FALSUM;
    }
    piscina = piscina_generare_dynamicum("terrenum_longinqua",
        PISCINA_LONGINQUAE);
    si (!piscina)
    {
        redde FALSUM;
    }
    _ingressum_implere(t, tx, t_z, &ingressus);
    exitus = (Longinqua*)_opus(&ingressus, piscina, NIHIL);
    si (!exitus)
    {
        piscina_destruere(piscina);
        t->numeri.defectae++;
        redde FALSUM;
    }
    _recipere(t, q, exitus, piscina);
    redde VERUM;
}

/* opera finita metere; quae extra radium plus I iacent destruuntur.
 * Redde: quot vivere coeperunt */
interior i32
_metere (
    TerrenumLonginqua* t,
                  s32  tx,
                  s32  t_z)
{
    i32 receptae = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < TERRENUM_LONGINQUA_MAXIMAE; k++)
    {
             Longinqua* q = &t->tesserae[k];
        OpificisStatus  status;
                vacuum* exitus   = NIHIL;
               Piscina* piscina  = NIHIL;
                   b32  messa;
                   b32  servare;

        si (!q->struitur)
        {
            perge;
        }
        status = opifices_status(t->opifices, q->opus);
        si (status == OPIFICIS_EXSPECTAT || status == OPIFICIS_LABORAT)
        {
            perge;
        }
        servare = _distantia(q->tx - tx, q->t_z - t_z)
            <= (s32)t->radius + I;
        messa = opifices_metere(t->opifices, q->opus, &exitus,
            &piscina);
        memset(q, ZEPHYRUM, magnitudo(*q));
        t->numeri.pendentes--;
        si (messa && exitus && piscina && servare)
        {
            _recipere(t, q, (constans Longinqua*)exitus, piscina);
            receptae++;
            perge;
        }
        si (!exitus)
        {
            t->numeri.defectae++;
        }
        si (piscina)
        {
            piscina_destruere(piscina);
        }
    }
    redde receptae;
}

/* tessera absens intra radium proxima mediae; FALSUM si nulla */
interior b32
_proximam_absentem (
    TerrenumLonginqua* t,
                  s32  tx,
                  s32  t_z,
                  s32* optima_x,
                  s32* optima_z)
{
    s32 r        = (s32)t->radius;
    s32 minima   = ZEPHYRUM;
    b32 inventa  = FALSUM;
    s32 dx;
    s32 d_z;

    per (d_z = -r; d_z <= r; d_z++)
    {
        per (dx = -r; dx <= r; dx++)
        {
            s32 d = dx * dx + d_z * d_z;

            si (inventa && d >= minima)
            {
                perge;
            }
            si (_invenire(t, tx + dx, t_z + d_z))
            {
                perge;
            }
            inventa    = VERUM;
            minima     = d;
            *optima_x  = tx + dx;
            *optima_z  = t_z + d_z;
        }
    }
    redde inventa;
}

TerrenumLonginqua*
terrenum_longinqua_creare (
    constans TerrenumRegio* regio,
                       i32  radius,
                   Piscina* piscina)
{
    TerrenumLonginquaMensura m;

    memset(&m, ZEPHYRUM, magnitudo(m));
    m.latus     = TERRENUM_LONGINQUA_LATUS;
    m.facies    = TERRENUM_LONGINQUA_FACIES;
    m.pixela    = TERRENUM_LONGINQUA_PIXELA;
    m.demissio  = TERRENUM_LONGINQUA_DEMISSIO;
    redde terrenum_longinqua_creare_mensura(regio, radius, piscina, &m);
}

f32
terrenum_longinqua_latus (
    constans TerrenumLonginqua* t)
{
    redde t ? t->mensura.latus : 0.0f;
}

TerrenumLonginqua*
terrenum_longinqua_creare_mensura (
               constans TerrenumRegio* regio,
                                  i32  radius,
                              Piscina* piscina,
    constans TerrenumLonginquaMensura* mensura)
{
    TerrenumLonginqua* t;

    si (   !regio || !piscina || radius < I
        || radius > TERRENUM_LONGINQUA_RADIUS_MAXIMUS || !mensura
        || !(mensura->latus > 0.0f) || mensura->facies < I
        || mensura->pixela < I)
    {
        redde NIHIL;
    }
    t = (TerrenumLonginqua*)piscina_allocare(piscina, magnitudo(*t));
    si (!t)
    {
        redde NIHIL;
    }
    memset(t, ZEPHYRUM, magnitudo(*t));
    t->regio    = *regio;
    t->radius   = radius;
    t->mensura  = *mensura;
    /* formae positae: perpetuae solae; situs procul nondum noti
     * (gradus IV) */
    memcpy(t->formae, t->regio.formae, magnitudo(t->regio.formae));
    t->formarum = terrenum_formas_perpetuas_tenere(t->formae,
        TERRENUM_LONGINQUA_FORMAE);
    memset(t->regio.formae, ZEPHYRUM, magnitudo(t->regio.formae));
    redde t;
}

vacuum
terrenum_longinqua_destruere (
    TerrenumLonginqua* t)
{
    i32 k;

    si (!t)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < TERRENUM_LONGINQUA_MAXIMAE; k++)
    {
        _dimittere(t, &t->tesserae[k]);
    }
}

vacuum
terrenum_longinqua_opifices_ponere (
    TerrenumLonginqua* t,
             Opifices* opifices)
{
    i32 k;

    si (!t)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < TERRENUM_LONGINQUA_MAXIMAE; k++)
    {
        si (t->tesserae[k].struitur)
        {
            _dimittere(t, &t->tesserae[k]);
        }
    }
    t->opifices = opifices;
    si (opifices)
    {
        opifices_opus_nominare(opifices, _opus, "longinqua struere");
    }
}

/* VERUM si mensurae (non colores) tabularum differunt */
interior b32
_arbores_formae_differunt (
    constans TerrenumArboresLonginquae* a,
    constans TerrenumArboresLonginquae* b)
{
    i32 g;

    si (a->maximae != b->maximae)
    {
        redde VERUM;
    }
    si (a->maximae == ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (g = ZEPHYRUM; g < TERRENUM_ARBORES_MAXIMAE; g++)
    {
        constans TerrenumArborLonginqua* p = &a->genera[g];
        constans TerrenumArborLonginqua* q = &b->genera[g];

        si (   !p->adest             != !q->adest
            || !p->conica            != !q->conica
            || p->altitudo[ZEPHYRUM] != q->altitudo[ZEPHYRUM]
            || p->altitudo[I]        != q->altitudo[I]
            || p->latitudo[ZEPHYRUM] != q->latitudo[ZEPHYRUM]
            || p->latitudo[I]        != q->latitudo[I])
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

vacuum
terrenum_longinqua_arbores_ponere (
                     TerrenumLonginqua* t,
    constans TerrenumArboresLonginquae* arbores)
{
    TerrenumArboresLonginquae novae;
                          i32 k;

    si (!t)
    {
        redde;
    }
    memset(&novae, ZEPHYRUM, magnitudo(novae));
    si (arbores)
    {
        i32 g;

        /* per campos: octeti inter campos definiti maneant */
        novae.maximae = arbores->maximae;
        per (g = ZEPHYRUM; g < TERRENUM_ARBORES_MAXIMAE; g++)
        {
            constans TerrenumArborLonginqua* a = &arbores->genera[g];
                     TerrenumArborLonginqua* n = &novae.genera[g];

            n->adest               = a->adest ? VERUM : FALSUM;
            n->nivalis             = a->nivalis ? VERUM : FALSUM;
            n->nuda                = a->nuda ? VERUM : FALSUM;
            n->conica              = a->conica ? VERUM : FALSUM;
            n->altitudo[ZEPHYRUM]  = a->altitudo[ZEPHYRUM];
            n->altitudo[I]         = a->altitudo[I];
            n->latitudo[ZEPHYRUM]  = a->latitudo[ZEPHYRUM];
            n->latitudo[I]         = a->latitudo[I];
            n->color[ZEPHYRUM]     = a->color[ZEPHYRUM];
            n->color[I]            = a->color[I];
            n->color[II]           = a->color[II];
        }
    }
    si (_arbores_formae_differunt(&t->arbores, &novae))
    {
        t->arbores = novae;
        per (k = ZEPHYRUM; k < TERRENUM_LONGINQUA_MAXIMAE; k++)
        {
            _dimittere(t, &t->tesserae[k]);
        }
        redde;
    }
    t->arbores = novae;
    per (k = ZEPHYRUM; k < TERRENUM_LONGINQUA_MAXIMAE; k++)
    {
        si (t->tesserae[k].vivit)
        {
            _arbores_tingere(t, t->tesserae[k].statua);
        }
    }
}

/* tesseras quas forma tangit dimittere */
interior vacuum
_formam_tangentes_dimittere (
         TerrenumLonginqua* t,
    constans TerrenumForma* f)
{
    i32 k;

    per (k = ZEPHYRUM; k < TERRENUM_LONGINQUA_MAXIMAE; k++)
    {
        Longinqua* q = &t->tesserae[k];

        si (   (q->vivit || q->struitur)
            && _forma_tangit(f, t->mensura.latus, q->tx, q->t_z))
        {
            _dimittere(t, q);
        }
    }
}

vacuum
terrenum_longinqua_formas_ponere (
         TerrenumLonginqua* t,
    constans TerrenumForma* formae,
                       i32  numerus)
{
    TerrenumForma novae[TERRENUM_LONGINQUA_FORMAE];
              i32 manent;
              i32 a;
              i32 b;

    si (!t)
    {
        redde;
    }
    /* perpetuae primae, deinde datae */
    memcpy(novae, t->formae, magnitudo(novae));
    manent = terrenum_formas_perpetuas_tenere(novae,
        TERRENUM_LONGINQUA_FORMAE);
    per (b = ZEPHYRUM; formae && b < numerus && manent
        < TERRENUM_LONGINQUA_FORMAE; b++)
    {
        novae[manent++] = formae[b];
    }
    formae   = novae;
    numerus  = manent;
    /* sublatae */
    per (a = ZEPHYRUM; a < t->formarum; a++)
    {
        b32 manet = FALSUM;

        per (b = ZEPHYRUM; b < numerus && !manet; b++)
        {
            manet = _formae_eaedem(&t->formae[a], &formae[b]);
        }
        si (!manet)
        {
            _formam_tangentes_dimittere(t, &t->formae[a]);
        }
    }
    /* additae */
    per (b = ZEPHYRUM; b < numerus; b++)
    {
        b32 nota = FALSUM;

        per (a = ZEPHYRUM; a < t->formarum && !nota; a++)
        {
            nota = _formae_eaedem(&t->formae[a], &formae[b]);
        }
        si (!nota)
        {
            _formam_tangentes_dimittere(t, &formae[b]);
        }
    }
    memset(t->formae, ZEPHYRUM, magnitudo(t->formae));
    per (b = ZEPHYRUM; b < numerus; b++)
    {
        t->formae[b] = formae[b];
    }
    t->formarum = numerus;
}

vacuum
terrenum_longinqua_dimissionem_ponere (
            TerrenumLonginqua* t,
    TerrenumLonginquaDimissio  dimissio,
                       vacuum* ctx)
{
    si (t)
    {
        t->dimissio         = dimissio;
        t->dimissionis_ctx  = ctx;
    }
}

i32
terrenum_longinqua_curare (
    TerrenumLonginqua* t,
                  f32  x,
                  f32  z)
{
    s32 tx;
    s32 t_z;
    s32 optima_x = ZEPHYRUM;
    s32 optima_z = ZEPHYRUM;
    i32 receptae = ZEPHYRUM;
    i32 k;

    si (!t)
    {
        redde ZEPHYRUM;
    }
    tx   = (s32)floor((f64)(x / t->mensura.latus));
    t_z  = (s32)floor((f64)(z / t->mensura.latus));
    per (k = ZEPHYRUM; k < TERRENUM_LONGINQUA_MAXIMAE; k++)
    {
        Longinqua* q = &t->tesserae[k];

        si (   (q->vivit || q->struitur)
            && _distantia(q->tx - tx, q->t_z - t_z)
                > (s32)t->radius + I)
        {
            _dimittere(t, q);
        }
    }
    si (!t->opifices)
    {
        si (   _proximam_absentem(t, tx, t_z, &optima_x, &optima_z)
            && _struere(t, optima_x, optima_z))
        {
            receptae++;
        }
        redde receptae;
    }
    receptae = _metere(t, tx, t_z);
    dum (   t->numeri.pendentes < TERRENUM_LONGINQUA_OPERA
         && _proximam_absentem(t, tx, t_z, &optima_x, &optima_z))
    {
              Ingressus  ingressus;
              Longinqua* q = _sedem_liberam(t);
        OpificisTessera  opus;

        si (!q)
        {
            frange;
        }
        _ingressum_implere(t, optima_x, optima_z, &ingressus);
        opus = opifices_mittere(t->opifices, _opus, &ingressus,
            magnitudo(ingressus), PISCINA_LONGINQUAE);
        si (!opus)
        {
            /* ordo plenus: vocatu proximo iterum */
            frange;
        }
        memset(q, ZEPHYRUM, magnitudo(*q));
        q->tx        = optima_x;
        q->t_z       = optima_z;
        q->struitur  = VERUM;
        q->opus      = opus;
        t->numeri.pendentes++;
    }
    redde receptae;
}

b32
terrenum_longinqua_vivit (
    constans TerrenumLonginqua* t,
                           s32  tx,
                           s32  t_z)
{
    i32 k;

    si (!t)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < TERRENUM_LONGINQUA_MAXIMAE; k++)
    {
        constans Longinqua* q = &t->tesserae[k];

        si (q->vivit && q->tx == tx && q->t_z == t_z)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

b32
terrenum_longinqua_quadratum_vivum (
    constans TerrenumLonginqua* t,
                           f32  x,
                           f32  z,
                           f32  quadratum[IV])
{
    /* tesserae vivae cuiusque anuli: plenus si VIII * d */
    s32 anuli[TERRENUM_LONGINQUA_RADIUS_MAXIMUS + I];
    s32 tx;
    s32 t_z;
    s32 r = ZEPHYRUM;
    i32 k;

    si (!t || !quadratum)
    {
        redde FALSUM;
    }
    memset(anuli, ZEPHYRUM, magnitudo(anuli));
    tx   = (s32)floor((f64)(x / t->mensura.latus));
    t_z  = (s32)floor((f64)(z / t->mensura.latus));
    per (k = ZEPHYRUM; k < TERRENUM_LONGINQUA_MAXIMAE; k++)
    {
        constans Longinqua* q = &t->tesserae[k];
                       s32  d;

        si (!q->vivit)
        {
            perge;
        }
        d = _distantia(q->tx - tx, q->t_z - t_z);
        si (d <= (s32)t->radius)
        {
            anuli[d]++;
        }
    }
    si (anuli[ZEPHYRUM] == ZEPHYRUM)
    {
        redde FALSUM;
    }
    dum (   r < (s32)t->radius
         && anuli[r + I] == (s32)VIII * (r + I))
    {
        r++;
    }
    quadratum[ZEPHYRUM]  = (f32)(tx - r) * t->mensura.latus;
    quadratum[I]         = (f32)(t_z - r) * t->mensura.latus;
    quadratum[II]        = (f32)(tx + r + I) * t->mensura.latus;
    quadratum[III]       = (f32)(t_z + r + I) * t->mensura.latus;
    redde VERUM;
}

i32
terrenum_longinqua_locatas (
    constans TerrenumLonginqua* t,
                  StatuaLocata* locatae,
                           i32  capacitas)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    si (!t || !locatae)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < TERRENUM_LONGINQUA_MAXIMAE
        && numerus < capacitas; k++)
    {
        constans Longinqua* q = &t->tesserae[k];

        si (!q->vivit)
        {
            perge;
        }
        locatae[numerus].statua    = q->statua;
        locatae[numerus].matrices  = q->matrices;
        locatae[numerus].locatio   = stereometria_identitas();
        locatae[numerus].sphaerae  = q->sphaerae;
        numerus++;
    }
    redde numerus;
}

vacuum
terrenum_longinqua_numeri (
    constans TerrenumLonginqua* t,
       TerrenumLonginquaNumeri* numeri)
{
    si (numeri)
    {
        si (t)
        {
            *numeri = t->numeri;
        }
        alioquin
        {
            memset(numeri, ZEPHYRUM, magnitudo(*numeri));
        }
    }
}

/* VERUM si quadratum (x0 z0 x1 z1) vacuum est */
interior b32
_foramen_vacuum (
    constans f32* f)
{
    redde !(f[II] > f[ZEPHYRUM]) || !(f[III] > f[I]);
}

vacuum
terrenum_longinqua_foramen_lenire (
             f32* foramen,
    constans f32* meta,
             f32  passus,
             f32  extra)
{
    i32 k;

    si (!foramen || !meta)
    {
        redde;
    }
    si (_foramen_vacuum(meta) || _foramen_vacuum(foramen))
    {
        memcpy(foramen, meta, IV * magnitudo(f32));
        redde;
    }
    si (passus < 0.0f)
    {
        passus = 0.0f;
    }
    si (extra < 0.0f)
    {
        extra = 0.0f;
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        /* latera minima (0, 1) EXTRA sunt infra metam, maxima supra */
        f32 signum = k < II ? -1.0f : 1.0f;
        f32 distat = meta[k] - foramen[k];

        si (distat > passus)
        {
            distat = passus;
        }
        si (distat < -passus)
        {
            distat = -passus;
        }
        foramen[k] += distat;
        si ((foramen[k] - meta[k]) * signum > extra)
        {
            foramen[k] = meta[k] + signum * extra;
        }
    }
    si (_foramen_vacuum(foramen))
    {
        memcpy(foramen, meta, IV * magnitudo(f32));
    }
}
