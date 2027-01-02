/* lux_resultans.c - vide lux_resultans.h */

#include "lux_resultans.h"
#include "lux_resultans_umbratores.h"
#include <string.h>

#define NUMERI_PER_TEXELLUM  VI      /* texellum (II) et valor (IV) */
#define DIRECTIONES          IV      /* latus tegulae cascadae infimae */
#define PONDUS_OCTETI        5u      /* LUX_PONDUS_SOLIDI * 255 */
#define INTERVALLUM          1.5f    /* cascadae infimae, per spatium */
#define IMMANE               1.0e4f

nomen UmbratorCascadaeCascada Truncus;

structura LuxResultans {
             Piscina* piscina;
             Pictrix* pictrix;
    PictrixApparatus  facies;
    PictrixApparatus  radii;
    PictrixApparatus  summa;
    PictrixApparatus  reticulum;
        PictrixCopia  anguli;
        PictrixCopia  indices;
        PictrixCopia  texella;
                 i32  texellorum_capacitas;
                 f32* numeri;
                 i32  numerorum_capacitas;    /* texella */
                  i8* solidi;                 /* per explorantem */
      PictrixTextura  cellae;
      PictrixTextura  proximi;
      PictrixTextura  meta_facierum;
      PictrixTextura  cascadae[LUX_CASCADAE];
      PictrixTextura  exitus;
        LuxReticulum  reticula[LUX_CASCADAE];
                 i32  mensurae[LUX_CASCADAE + II][II];  /* metarum:
                                                 * cascadae, exitus,
                                                 * facies */
             Truncus truncus;               /* partes loci */
                 b32 purgandus;             /* exitus nondum scriptus */
};

interior PictrixTextura
_nulla_textura (vacuum)
{
    PictrixTextura t;

    t.ansa = ZEPHYRUM;
    redde t;
}

interior PictrixApparatus
_apparatum (
               Pictrix* pictrix,
    constans character* titulus,
    constans character* hlsl,
    constans character* metal)
{
    PictrixApparatusDescriptio d;

    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus     = titulus;
    d.fons_hlsl   = hlsl;
    d.fons_metal  = metal;
    d.mixtio      = PICTRIX_MIXTIO_NULLA;
    d.facies      = PICTRIX_FACIES_AMBAE;
    redde pictrix_apparatum_creare(pictrix, &d);
}

/* quod a loco non pendet; FALSUM si machina negat */
interior b32
_res_creare (
    LuxResultans* r)
{
    hic_manens constans f32 ANGULI[VIII] = {
        0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f
    };
    hic_manens constans i32 INDICES[VI] = { 0, 1, 2, 2, 1, 3 };
    PictrixApparatusDescriptio  d;
                       Pictrix* pictrix = r->pictrix;

    r->facies   = _apparatum(pictrix, "lux resultans: facies",
        UMBRATOR_FACIES_HLSL, UMBRATOR_FACIES_METAL);
    r->radii    = _apparatum(pictrix, "lux resultans: radii",
        UMBRATOR_RADII_HLSL, UMBRATOR_RADII_METAL);
    r->summa    = _apparatum(pictrix, "lux resultans: summa",
        UMBRATOR_SUMMA_HLSL, UMBRATOR_SUMMA_METAL);
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus = "lux resultans: reticulum";
    d.fons_hlsl = UMBRATOR_RETICULUM_HLSL;
    d.fons_metal = UMBRATOR_RETICULUM_METAL;
    d.attributa[ZEPHYRUM].forma = PICTRIX_FORMA_F32_II;
    d.attributa[I].forma = PICTRIX_FORMA_F32_II;
    d.attributa[I].instantiae = VERUM;
    d.attributa[II].forma = PICTRIX_FORMA_F32_IV;
    d.attributa[II].offset = VIII;
    d.attributa[II].instantiae = VERUM;
    d.attributorum = III;
    d.gressus = VIII;
    d.gressus_instantiae = NUMERI_PER_TEXELLUM * IV;
    d.mixtio = PICTRIX_MIXTIO_NULLA;
    d.facies = PICTRIX_FACIES_AMBAE;
    r->reticulum = pictrix_apparatum_creare(pictrix, &d);
    r->anguli     = pictrix_copiam_creare(pictrix,
        "lux resultans: anguli", PICTRIX_COPIA_VERTICUM, ANGULI,
        (i32)magnitudo(ANGULI), FALSUM);
    r->indices    = pictrix_copiam_creare(pictrix,
        "lux resultans: indices", PICTRIX_COPIA_INDICUM, INDICES,
        (i32)magnitudo(INDICES), FALSUM);
    redde r->facies.ansa && r->radii.ansa && r->summa.ansa
        && r->reticulum.ansa && r->anguli.ansa && r->indices.ansa;
}

LuxResultans*
lux_resultantem_creare (
    Piscina* piscina,
    Pictrix* pictrix)
{
    LuxResultans* r;

    si (!piscina || !pictrix)
    {
        redde NIHIL;
    }
    r = (LuxResultans*)piscina_allocare_ordinatum(piscina,
        magnitudo(*r), VIII);
    si (!r)
    {
        redde NIHIL;
    }
    memset(r, ZEPHYRUM, magnitudo(*r));
    r->piscina = piscina;
    r->pictrix = pictrix;
    si (!_res_creare(r))
    {
        lux_resultantem_destruere(r);
        redde NIHIL;
    }
    redde r;
}

interior vacuum
_texturam_solvere (
      LuxResultans* r,
    PictrixTextura* t)
{
    si (t->ansa)
    {
        pictrix_texturam_solvere(r->pictrix, *t);
    }
    t->ansa = ZEPHYRUM;
}

/* META eiusdem mensurae manet: omnes quoque quadro totae iterum
 * scribuntur, et exitus ante primam scripturam (purgandus) non legitur.
 * Ergo locus novus eiusdem formae metas novas non petit */
interior vacuum
_metam_ponere (
          LuxResultans* r,
        PictrixTextura* meta,
                   i32* mensura,
    constans character* titulus,
                   i32  latitudo,
                   i32  altitudo)
{
    si (   meta->ansa && mensura[ZEPHYRUM] == latitudo
        && mensura[I] == altitudo)
    {
        redde;
    }
    _texturam_solvere(r, meta);
    *meta = pictrix_metam_creare(r->pictrix, titulus, latitudo,
        altitudo, PICTRIX_META_RGBA16F);
    mensura[ZEPHYRUM]  = latitudo;
    mensura[I]         = altitudo;
}

interior vacuum
_locum_solvere (
    LuxResultans* r)
{
    i32 k;

    _texturam_solvere(r, &r->cellae);
    _texturam_solvere(r, &r->proximi);
    _texturam_solvere(r, &r->meta_facierum);
    _texturam_solvere(r, &r->exitus);
    per (k = ZEPHYRUM; k < LUX_CASCADAE; k++)
    {
        _texturam_solvere(r, &r->cascadae[k]);
    }
}

vacuum
lux_resultantem_destruere (
    LuxResultans* r)
{
    PictrixApparatus* apparatus[IV];
        PictrixCopia* copiae[III];
                 i32  k;

    si (!r || !r->pictrix)
    {
        redde;
    }
    _locum_solvere(r);
    apparatus[ZEPHYRUM]  = &r->facies;
    apparatus[I]         = &r->radii;
    apparatus[II]        = &r->summa;
    apparatus[III]       = &r->reticulum;
    copiae[ZEPHYRUM]     = &r->anguli;
    copiae[I]            = &r->indices;
    copiae[II]           = &r->texella;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        si (apparatus[k]->ansa)
        {
            pictrix_apparatum_solvere(r->pictrix, *apparatus[k]);
        }
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        si (copiae[k]->ansa)
        {
            pictrix_copiam_solvere(r->pictrix, *copiae[k]);
        }
    }
    r->pictrix = NIHIL;
}

b32
lux_resultantem_restituere (
    LuxResultans* r)
{
    Piscina* piscina;
    Pictrix* pictrix;
        f32* numeri;
         i8* solidi;
        i32  capacitas;

    si (!r || !r->pictrix)
    {
        redde FALSUM;
    }
    /* ansae irritae: obliviscimur, non solvimus; memoria manet */
    piscina    = r->piscina;
    pictrix    = r->pictrix;
    numeri     = r->numeri;
    solidi     = r->solidi;
    capacitas  = r->numerorum_capacitas;
    memset(r, ZEPHYRUM, magnitudo(*r));
    r->piscina              = piscina;
    r->pictrix              = pictrix;
    r->numeri               = numeri;
    r->solidi               = solidi;
    r->numerorum_capacitas  = capacitas;
    redde _res_creare(r);
}

interior vacuum
_tria (
             f32* scopus,
    constans f32* fons,
             f32  quartum)
{
    scopus[ZEPHYRUM]  = fons[ZEPHYRUM];
    scopus[I]         = fons[I];
    scopus[II]        = fons[II];
    scopus[III]       = quartum;
}

interior vacuum
_numeros_ponere (
             f32* scopus,
    constans i32* numeri,
             f32  quartum)
{
    i32 j;

    per (j = ZEPHYRUM; j < III; j++)
    {
        scopus[j] = (f32)numeri[j];
    }
    scopus[III] = quartum;
}

interior i32
_latus_tegulae (
    i32 cascada)
{
    redde (i32)DIRECTIONES << cascada;
}

/* ubi explorans in solido legitur, et quomodo cellae colorantur, pixelis:
 * sine machina, ergo et operarius hoc facere potest */
LuxParatum*
lux_paratum_facere (
                  Piscina* piscina,
       constans LuxCellae* c,
    constans LuxReticulum* reticulum)
{
    LuxParatum* q;
  constans i32* n;
           i32  cellarum;
           i32  omnes;
           i32  k;
           i32  j;

    si (!piscina || !c || !reticulum)
    {
        redde NIHIL;
    }
    n         = reticulum->numeri;
    omnes     = n[ZEPHYRUM] * n[I] * n[II];
    cellarum  = c->numeri[ZEPHYRUM] * c->numeri[I] * c->numeri[II];
    q         = (LuxParatum*)piscina_allocare_ordinatum(piscina,
        magnitudo(*q), VIII);
    si (!q || n[ZEPHYRUM] >= 256u || n[I] >= 256u || n[II] >= 256u)
    {
        redde NIHIL;
    }
    q->cellae   = (i32*)piscina_allocare_ordinatum(piscina,
        cellarum * IV, IV);
    q->proximi  = (i32*)piscina_allocare_ordinatum(piscina, omnes * IV,
        IV);
    q->solidi   = (i8*)piscina_allocare(piscina, omnes);
    si (!q->cellae || !q->proximi || !q->solidi)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < cellarum; k++)
    {
        i32 v = c->plenae[k] ? 0xFF000000u : ZEPHYRUM;

        per (j = ZEPHYRUM; j < III; j++)
        {
            f32 a = c->albedo[k * III + j];

            a = a < 0.0f ? 0.0f : a > 1.0f ? 1.0f : a;
            v |= (i32)(a * 255.0f + 0.5f) << (j * VIII);
        }
        q->cellae[k] = v;
    }
    /* pro quoque explorante quis legendus sit, numeris reticuli */
    (vacuum)lux_reticulum_proximos(c, reticulum, q->proximi);
    per (k = ZEPHYRUM; k < omnes; k++)
    {
        i32 p = q->proximi[k];
        i32 a = p == k ? 255u : PONDUS_OCTETI;

        q->solidi[k]   = (i8)(p != k);
        q->proximi[k]  = p % n[ZEPHYRUM]
            | (p / n[ZEPHYRUM] % n[I]) << VIII
            | (p / (n[ZEPHYRUM] * n[I])) << XVI | a << 24;
    }
    redde q;
}

interior b32
_paratum_mittere (
              LuxResultans* r,
        constans LuxCellae* c,
     constans LuxReticulum* reticulum,
       constans LuxParatum* q)
{
    constans i32* n = reticulum->numeri;

    memcpy(r->solidi, q->solidi, n[ZEPHYRUM] * n[I] * n[II]);
    r->cellae  = pictrix_texturam_creare(r->pictrix,
        "lux resultans: cellae", c->numeri[ZEPHYRUM] * c->numeri[I],
        c->numeri[II], PICTRIX_TEXTURA_RGBA8, FALSUM, q->cellae);
    r->proximi = pictrix_texturam_creare(r->pictrix,
        "lux resultans: proximi", n[ZEPHYRUM] * n[I], n[II],
        PICTRIX_TEXTURA_RGBA8, FALSUM, q->proximi);
    redde r->cellae.ansa != ZEPHYRUM && r->proximi.ansa != ZEPHYRUM;
}

interior b32
_cellas_mittere (
              LuxResultans* r,
        constans LuxCellae* c,
     constans LuxReticulum* reticulum)
{
    constans i32* n = reticulum->numeri;
    /* intra locum solum: piscina propria ne crescat */
         Piscina* p = piscina_generare_dynamicum("lux resultans: locus",
             (c->numeri[ZEPHYRUM] * c->numeri[I] * c->numeri[II]
                 + n[ZEPHYRUM] * n[I] * n[II] * II) * IV + 4096u);
      LuxParatum* q = p ? lux_paratum_facere(p, c, reticulum) : NIHIL;
             b32  bene = q && _paratum_mittere(r, c, reticulum, q);

    si (p)
    {
        piscina_destruere(p);
    }
    redde bene;
}

b32
lux_resultantis_locum_ponere (
              LuxResultans* r,
        constans LuxCellae* cellae,
     constans LuxReticulum* reticulum)
{
    redde lux_resultantis_paratum_ponere(r, cellae, reticulum, NIHIL);
}

b32
lux_resultantis_paratum_ponere (
              LuxResultans* r,
        constans LuxCellae* cellae,
     constans LuxReticulum* reticulum,
       constans LuxParatum* paratum)
{
    constans i32* n;
             i32  texella;
             i32  k;
             i32  j;
             f32  minimum[III];
             f32  maximum[III];
             b32  bene;

    si (!r || !r->pictrix || !cellae || !reticulum)
    {
        redde FALSUM;
    }
    _texturam_solvere(r, &r->cellae);
    _texturam_solvere(r, &r->proximi);
    n        = reticulum->numeri;
    texella  = n[ZEPHYRUM] * n[I] * n[II] * IV;
    si (texella > r->numerorum_capacitas)
    {
        r->numeri  = (f32*)piscina_allocare_ordinatum(r->piscina,
            texella * NUMERI_PER_TEXELLUM * IV, IV);
        r->solidi  = (i8*)piscina_allocare(r->piscina, texella / IV);
        r->numerorum_capacitas = r->numeri && r->solidi ? texella
            : ZEPHYRUM;
    }
    si (!r->numerorum_capacitas)
    {
        _locum_solvere(r);
        redde FALSUM;
    }
    bene     = paratum ? _paratum_mittere(r, cellae, reticulum, paratum)
        : _cellas_mittere(r, cellae, reticulum);
    _metam_ponere(r, &r->exitus, r->mensurae[LUX_CASCADAE],
        "lux resultans", n[ZEPHYRUM] * n[I], n[II] * IV);
    _metam_ponere(r, &r->meta_facierum, r->mensurae[LUX_CASCADAE + I],
        "lux resultans: facies", cellae->numeri[ZEPHYRUM]
            * cellae->numeri[I], cellae->numeri[II] * VI);
    bene = bene && r->exitus.ansa && r->meta_facierum.ansa;
    per (j = ZEPHYRUM; j < III; j++)
    {
        minimum[j] = reticulum->origo[j] - reticulum->spatium * 0.5f;
        maximum[j] = minimum[j] + reticulum->spatium * (f32)n[j];
    }
    r->reticula[ZEPHYRUM] = *reticulum;
    per (k = ZEPHYRUM; k < LUX_CASCADAE; k++)
    {
        si (k > ZEPHYRUM)
        {
            lux_reticulum_ponere(minimum, maximum, reticulum->spatium
                * (f32)((i32)I << k), &r->reticula[k]);
        }
        n = r->reticula[k].numeri;
        _metam_ponere(r, &r->cascadae[k], r->mensurae[k],
            "lux resultans: cascada",
            n[ZEPHYRUM] * n[I] * _latus_tegulae(k),
            n[II] * _latus_tegulae(k));
        bene = bene && r->cascadae[k].ansa;
    }
    si (texella > r->texellorum_capacitas)
    {
        si (r->texella.ansa)
        {
            pictrix_copiam_solvere(r->pictrix, r->texella);
        }
        r->texella = pictrix_copiam_creare(r->pictrix,
            "lux resultans: texella", PICTRIX_COPIA_VERTICUM, NIHIL,
            texella * NUMERI_PER_TEXELLUM * IV, VERUM);
        r->texellorum_capacitas = r->texella.ansa ? texella : ZEPHYRUM;
    }
    si (!bene || !r->texellorum_capacitas)
    {
        _locum_solvere(r);
        redde FALSUM;
    }
    memset(&r->truncus, ZEPHYRUM, magnitudo(r->truncus));
    _tria(r->truncus.cellae_origo, cellae->origo, cellae->latus);
    _numeros_ponere(r->truncus.cellae_numeri, cellae->numeri, 0.0f);
    _tria(r->truncus.intima_origo, reticulum->origo,
        reticulum->spatium);
    _numeros_ponere(r->truncus.intima_numeri, reticulum->numeri, 1.0f);
    r->purgandus = VERUM;
    redde VERUM;
}

b32
lux_resultantis_cellas_mutare (
              LuxResultans* r,
        constans LuxCellae* cellae,
     constans LuxReticulum* reticulum)
{
    PictrixTextura cellae_priores;
    PictrixTextura proximi_priores;
               b32 bene;
               i32 k;

    si (   !r || !r->pictrix || !cellae || !reticulum || !r->exitus.ansa
        || memcmp(&r->reticula[ZEPHYRUM], reticulum,
               magnitudo(*reticulum)) != ZEPHYRUM
        || r->truncus.cellae_origo[III] != cellae->latus)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        si (   r->truncus.cellae_origo[k]  != cellae->origo[k]
            || r->truncus.cellae_numeri[k] != (f32)cellae->numeri[k])
        {
            redde FALSUM;
        }
    }
    cellae_priores   = r->cellae;
    proximi_priores  = r->proximi;
    r->cellae        = _nulla_textura();
    r->proximi       = _nulla_textura();
    bene             = _cellas_mittere(r, cellae, reticulum);
    _texturam_solvere(r, &cellae_priores);
    _texturam_solvere(r, &proximi_priores);
    redde bene;
}

b32
lux_resultantem_mittere (
    LuxResultans* r,
    constans f32* numeri)
{
    UmbratorReticulumReticulum  propria;
                 PictrixPictio  pictio;
                  constans i32* n;
                           i32  explorantes;
                           i32  k;
                           i32  j;
                           f32* p;

    si (!r || !r->exitus.ansa || !numeri)
    {
        redde FALSUM;
    }
    n            = r->reticula[ZEPHYRUM].numeri;
    explorantes  = n[ZEPHYRUM] * n[I] * n[II];
    p            = r->numeri;
    per (k = ZEPHYRUM; k < explorantes; k++)
    {
        constans f32* q = numeri + k * LUX_MEMORIAE_NUMERI;
                 f32  a = r->solidi[k] ? LUX_PONDUS_SOLIDI : 1.0f;

        per (j = ZEPHYRUM; j < IV; j++)
        {
            p[ZEPHYRUM]  = (f32)(k % (n[ZEPHYRUM] * n[I]));
            p[I]         = (f32)(k / (n[ZEPHYRUM] * n[I]) + j * n[II]);
            p[II]        = j < III ? a * q[j * IV] : a;
            p[III]       = j < III ? a * q[j * IV + I] : 0.0f;
            p[IV]        = j < III ? a * q[j * IV + II] : 0.0f;
            p[V]         = j < III ? a * q[j * IV + III] : 0.0f;
            p            += NUMERI_PER_TEXELLUM;
        }
    }
    si (   !pictrix_copiam_renovare(r->pictrix, r->texella, r->numeri,
               explorantes * IV * NUMERI_PER_TEXELLUM * IV)
        || !pictrix_metam_ponere(r->pictrix, r->exitus,
               _nulla_textura(), NIHIL,
               FALSUM))
    {
        redde FALSUM;
    }
    memset(&propria, ZEPHYRUM, magnitudo(propria));
    propria.meta[ZEPHYRUM]  = (f32)(n[ZEPHYRUM] * n[I]);
    propria.meta[I]         = (f32)(n[II] * IV);
    memset(&pictio, ZEPHYRUM, magnitudo(pictio));
    pictio.apparatus        = r->reticulum;
    pictio.vertices         = r->anguli;
    pictio.indices          = r->indices;
    pictio.numerus          = VI;
    pictio.instantiae       = r->texella;
    pictio.instantiarum     = explorantes * IV;
    pictio.propria          = &propria;
    pictio.propria_mensura  = (i32)magnitudo(propria);
    r->purgandus            = FALSUM;
    redde pictrix_pingere(r->pictrix, &pictio, I) == I;
}

/* transitus unus triangulo toto */
interior b32
_transitum (
         LuxResultans* r,
     PictrixApparatus  apparatus,
       PictrixTextura  meta,
       PictrixTextura  prima,
       PictrixTextura  altera,
     constans Truncus* truncus)
{
     PictrixPictio pictio;

    si (!pictrix_metam_ponere(r->pictrix, meta, _nulla_textura(), NIHIL,
        FALSUM))
    {
        redde FALSUM;
    }
    memset(&pictio, ZEPHYRUM, magnitudo(pictio));
    pictio.apparatus           = apparatus;
    pictio.numerus             = III;
    pictio.texturae[ZEPHYRUM]  = r->cellae;
    pictio.texturae[I]         = prima;
    pictio.texturae[II]        = altera;
    pictio.captores[I]         = PICTRIX_CAPTOR_LINEARIS;
    pictio.captores[II]        = PICTRIX_CAPTOR_LINEARIS;
    pictio.propria             = truncus;
    pictio.propria_mensura     = (i32)magnitudo(*truncus);
    redde pictrix_pingere(r->pictrix, &pictio, I) == I;
}

b32
lux_resultantem_currere (
             LuxResultans* r,
      constans LuxPetitio* petitio,
      constans LuxColores* colores)
{
         Truncus  t;
    constans i32* n;
             i32  k;
             b32  bene = VERUM;

    si (!r || !r->exitus.ansa || !petitio || !colores)
    {
        redde FALSUM;
    }
    t = r->truncus;
    per (k = ZEPHYRUM; k < petitio->focorum && k < LUX_PETITIONIS_FOCI;
         k++)
    {
        _tria(t.foci[k], petitio->foci[k].locus,
            petitio->foci[k].radius);
        _tria(t.luces[k], colores->foci[k], 0.0f);
    }
    t.cellae_numeri[III] = (f32)k;
    _tria(t.ad_solem, petitio->ad_solem, 0.0f);
    _tria(t.sol, colores->sol, 0.0f);
    _tria(t.caelum, colores->caelum, 0.0f);
    /* quadro primo exitus prior non est: sine repercussione */
    t.intima_numeri[III] = r->purgandus ? 0.0f : 1.0f;
    t.meta[ZEPHYRUM]  = r->truncus.cellae_numeri[ZEPHYRUM]
        * r->truncus.cellae_numeri[I];
    t.meta[I]         = r->truncus.cellae_numeri[II] * 6.0f;
    bene = _transitum(r, r->facies, r->meta_facierum, r->purgandus
        ? r->cellae : r->exitus, r->cellae, &t);
    per (k = LUX_CASCADAE; k > ZEPHYRUM && bene; k--)
    {
        i32 c = k - I;
        f32 s = r->reticula[ZEPHYRUM].spatium * INTERVALLUM;
        f32 a = 0.0f;
        i32 i;

        /* intervallum c: longitudo s * II^c; initium summa priorum */
        per (i = ZEPHYRUM; i < c; i++)
        {
            a += s * (f32)((i32)I << i);
        }
        n = r->reticula[c].numeri;
        _tria(t.origo, r->reticula[c].origo, r->reticula[c].spatium);
        _numeros_ponere(t.numeri, n, (f32)_latus_tegulae(c));
        t.meta[ZEPHYRUM]         = (f32)(n[ZEPHYRUM] * n[I]
            * _latus_tegulae(c));
        t.meta[I]                = (f32)(n[II] * _latus_tegulae(c));
        t.intervallum[ZEPHYRUM]  = a;
        t.intervallum[I]         = k < LUX_CASCADAE
            ? a + s * (f32)((i32)I << c) : IMMANE;
        t.intervallum[II]        = k < LUX_CASCADAE ? 1.0f : 0.0f;
        si (k < LUX_CASCADAE)
        {
            n = r->reticula[k].numeri;
            _tria(t.superior_origo, r->reticula[k].origo,
                r->reticula[k].spatium);
            _numeros_ponere(t.superior_numeri, n, 0.0f);
            t.meta[II]   = (f32)(n[ZEPHYRUM] * n[I]
                * _latus_tegulae(k));
            t.meta[III]  = (f32)(n[II] * _latus_tegulae(k));
        }
        bene = _transitum(r, r->radii, r->cascadae[c],
            r->meta_facierum, k < LUX_CASCADAE ? r->cascadae[k]
                : r->cellae, &t);
    }
    n                 = r->reticula[ZEPHYRUM].numeri;
    t.meta[ZEPHYRUM]  = (f32)(n[ZEPHYRUM] * n[I]);
    t.meta[I]         = (f32)(n[II] * IV);
    bene = bene && _transitum(r, r->summa, r->exitus,
        r->cascadae[ZEPHYRUM], r->proximi, &t);
    r->purgandus = r->purgandus && !bene;
    redde bene;
}

vacuum
lux_resultantem_tradere (
    constans LuxResultans* r,
                      f32  vis,
         StatuaPictrixLux* lux)
{
    si (!r || !lux || !r->exitus.ansa || r->purgandus)
    {
        redde;
    }
    lux->resultus = r->exitus;
    memcpy(lux->resultus_origo, r->reticula[ZEPHYRUM].origo,
        magnitudo(lux->resultus_origo));
    memcpy(lux->resultus_numeri, r->reticula[ZEPHYRUM].numeri,
        magnitudo(lux->resultus_numeri));
    lux->resultus_spatium  = r->reticula[ZEPHYRUM].spatium;
    lux->resultus_vis      = vis;
}
