/* probatio_terrenum_viae.c - via in clivo generato: plana trans, terra
 * procul intacta, bivium sine gradu, aqua non impleta */

#include "latina.h"
#include "credo.h"
#include <stdio.h>
#include "gramen.h"
#include "terrenum.h"
#include "terrenum_viae.h"
#include <math.h>
#include <string.h>

#define U ORBIS_VIARUM_UNITAS

nomen structura {
    OrbisViaePunctum puncta[XII];
            OrbisVia viae[III];
         OrbisBivium bivia[II];
           OrbisViae v;
} Rete;

/* via strata per clivum, et via minor quae in medio eius desinit */
interior vacuum
_rete (
    Rete* r)
{
    hic_manens constans s32 LOCA[IX][II] = {
        { 20, 40 }, { 60, 44 }, { 100, 60 },
        { 100, 60 }, { 140, 90 }, { 200, 100 },
        { 100, 60 }, { 90, 110 }, { 70, 160 }
    };
    s32 k;

    memset(r, ZEPHYRUM, magnitudo(*r));
    per (k = ZEPHYRUM; k < IX; k++)
    {
        r->puncta[k].x = LOCA[k][ZEPHYRUM] * U;
        r->puncta[k].z = LOCA[k][I] * U;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        r->viae[k].primum   = k * III;
        r->viae[k].numerus  = III;
        r->viae[k].genus    = k < II ? ORBIS_VIA_STRATA
            : ORBIS_VIA_COMMUNIS;
    }
    r->v.puncta     = r->puncta;
    r->v.punctorum  = IX;
    r->v.viae       = r->viae;
    r->v.viarum     = III;
}

/* clivus transversus arduus: tertia pars ascensus secundum z */
interior f32
_clivus (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)x;
    redde 40.0f + z * 0.33f;
}

/* idem, sed rivus latus VIII circa x = 80 */
interior f32
_cum_rivo (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    redde x > 76.0f && x < 84.0f ? 30.0f : _clivus(datum, x, z);
}

interior f32
_aqua (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    redde x > 76.0f && x < 84.0f ? _clivus(datum, x, z) - 1.0f
        : -1000.0f;
}

interior TerrenumRegio
_regio (
    TerrenumFormaAltitudo altitudo,
    TerrenumFormaAltitudo aqua)
{
    TerrenumRegio regio = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);

    regio.fundamentum.altitudo  = altitudo;
    regio.fundamentum.aqua      = aqua;
    regio.fundamentum.libra     = regio.aqua;
    regio.aqua                  = 0.0f;
    redde regio;
}

interior TerrenumVias*
_dare (
    CredoContextus* c,
     TerrenumRegio* regio,
              Rete* r)
{
    TerrenumVias* v;

    _rete(r);
    v = terrenum_vias_parare(c->piscina, regio, &r->v, ZEPHYRUM,
        ZEPHYRUM, 256);
    CREDO_NON_NIHIL(v);
    regio->via.quaerere  = terrenum_vias_quaerere;
    regio->via.datum     = v;
    redde v;
}

interior vacuum
_sectio_forma (
    CredoContextus* c)
{
    TerrenumRegio nuda    = _regio(_clivus, NIHIL);
    TerrenumRegio strata  = nuda;
             Rete r;
              s32 k;
              s32 aliena  = ZEPHYRUM;
              f32 ante    = 0.0f;
              f32 post    = 0.0f;

    (vacuum)_dare(c, &strata, &r);
    /* trans viam medio inter (20, 40) et (60, 44) */
    per (k = ZEPHYRUM; k < XX; k++)
    {
        f32 x = 28.0f + (f32)k;
        f32 z = 40.0f + (x - 20.0f) * 0.1f;
        f32 a = terrenum_altitudo(&nuda, x - 0.2f, z + 2.0f)
            - terrenum_altitudo(&nuda, x + 0.2f, z - 2.0f);
        f32 b = terrenum_altitudo(&strata, x - 0.2f, z + 2.0f)
            - terrenum_altitudo(&strata, x + 0.2f, z - 2.0f);

        ante += (f32)fabs((f64)a) / 20.0f;
        post += (f32)fabs((f64)b) / 20.0f;
    }
    imprimere("  trans viam: ante %.3f, post %.3f\n", (f64)ante,
        (f64)post);
    CREDO_VERUM(ante > 1.0f);
    CREDO_VERUM(post < 0.12f);
    per (k = ZEPHYRUM; k < 256 * 256; k++)
    {
        f32 x = (f32)(k % 256);
        f32 z = (f32)(k / 256);

        si (   terrenum_viae_spatium(&strata, x, z) > 1.0e8f
            && terrenum_altitudo(&strata, x, z)
                != terrenum_altitudo(&nuda, x, z))
        {
            aliena++;
        }
    }
    CREDO_AEQUALIS_S32(aliena, ZEPHYRUM);
}

interior vacuum
_sectio_modus (
    CredoContextus* c)
{
    TerrenumRegio  regio = _regio(_clivus, NIHIL);
     TerrenumVias* v;
             Rete  r;
              s32  k;

    v = _dare(c, &regio, &r);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 fossum;
        f32 agger;
        f32 clivus;

        CREDO_VERUM(terrenum_vias_mensurare(v, k, &fossum, &agger,
            &clivus));
        imprimere("  via %d: fossa %.2f, agger %.2f, clivus %.2f\n",
            (integer)k, (f64)fossum, (f64)agger, (f64)clivus);
        CREDO_VERUM(fossum < 3.01f);
        CREDO_VERUM(agger < 1.61f);
    }
    CREDO_FALSUM(terrenum_vias_mensurare(v, III, NIHIL, NIHIL,
        NIHIL));
}

/* per bivium ambulare: nusquam gradus */
interior vacuum
_sectio_bivium (
    CredoContextus* c)
{
    TerrenumRegio regio = _regio(_clivus, NIHIL);
             Rete r;
              f32 maximus  = 0.0f;
              f32 prior    = 0.0f;
              s32 k;

    (vacuum)_dare(c, &regio, &r);
    per (k = -40; k <= 40; k++)
    {
        f32 t = (f32)k * 0.2f;
        f32 h = t < 0.0f
            ? terrenum_altitudo(&regio, 100.0f + t * 0.928f,
                60.0f + t * 0.371f)
            : terrenum_altitudo(&regio, 100.0f - t * 0.196f,
                60.0f + t * 0.981f);
        f32 d = (f32)fabs((f64)(h - prior));

        si (k > -40 && d > maximus)
        {
            maximus = d;
        }
        prior = h;
    }
    imprimere("  gradus maximus in bivio %.3f\n", (f64)maximus);
    CREDO_VERUM(maximus < 0.2f);
}

interior vacuum
_sectio_vacua (
    CredoContextus* c)
{
    TerrenumRegio nuda   = _regio(_clivus, NIHIL);
    TerrenumRegio regio  = nuda;
             Rete r;
              s32 k;
              s32 in_via  = ZEPHYRUM;
              s32 ibidem  = ZEPHYRUM;
              s32 picta   = ZEPHYRUM;

    (vacuum)_dare(c, &regio, &r);
    per (k = ZEPHYRUM; k < 80 * 80; k++)
    {
        TerrenumRes q;
                f32 a[III];
                f32 b[III];

        si (   terrenum_res_cellae(&regio, k % 80, k / 80, &q)
            && terrenum_viae_spatium(&regio, q.x, q.z) < 0.2f)
        {
            in_via++;
        }
        si (   terrenum_res_cellae(&nuda, k % 80, k / 80, &q)
            && terrenum_viae_spatium(&regio, q.x, q.z) < 0.2f)
        {
            ibidem++;
        }
        terrenum_color_altitudinis(&nuda, (f32)(k % 80) * 2.5f,
            (f32)(k / 80) * 2.5f, 50.0f, 0.1f, a);
        terrenum_color_altitudinis(&regio, (f32)(k % 80) * 2.5f,
            (f32)(k / 80) * 2.5f, 50.0f, 0.1f, b);
        picta += a[ZEPHYRUM] != b[ZEPHYRUM];
    }
    imprimere("  res ubi nunc via est: %d, manent %d; picta %d\n",
        (integer)ibidem, (integer)in_via, (integer)picta);
    CREDO_VERUM(ibidem > X);
    CREDO_AEQUALIS_S32(in_via, ZEPHYRUM);
    CREDO_VERUM(picta > L);
}

/* caespites tesserae ipsius (non solum gramen_copia): in via strata
 * nulli, extra eam ut ante */
interior s32
_caespites_in_via (
    constans TerrenumRegio* regio,
    constans TerrenumRegio* cum_via,
                       s32* omnes)
{
    hic_manens i8  PIXELA[XVI];
      GramenMores  mores = gramen_mores_ordinarii();
          Piscina* piscina = piscina_generare_dynamicum("gramen", 1
              << 20);
          Statua* s;
           Imago  solum;
             i32  k;
             s32  n = ZEPHYRUM;

    memset(&solum, ZEPHYRUM, magnitudo(solum));
    solum.latitudo  = II;
    solum.altitudo  = II;
    solum.pixela    = PIXELA;
    s = gramen_tesseram_struere(regio, 64.0f, 32.0f, 32.0f, 1.0f,
        &mores,
        &solum, piscina, NIHIL);
    *omnes = s ? (s32)s->verticum : ZEPHYRUM;
    per (k = ZEPHYRUM; s && k < s->verticum; k++)
    {
        n += terrenum_viae_spatium(cum_via, s->positiones[k * III],
            s->positiones[k * III + II]) < -0.7f;
    }
    piscina_destruere(piscina);
    redde n;
}

interior vacuum
_sectio_gramen (
    CredoContextus* c)
{
    TerrenumRegio nuda   = _regio(_clivus, NIHIL);
    TerrenumRegio regio  = nuda;
             Rete r;
              s32 ante;
              s32 post;
              s32 omnes_ante;
              s32 omnes_post;

    (vacuum)_dare(c, &regio, &r);
    ante = _caespites_in_via(&nuda, &regio, &omnes_ante);
    post = _caespites_in_via(&regio, &regio, &omnes_post);
    imprimere("  vertices graminis in via: %d, manent %d; omnes %d, %d\n",
        (integer)ante, (integer)post, (integer)omnes_ante,
        (integer)omnes_post);
    CREDO_VERUM(ante > C);
    CREDO_VERUM(post * XX < ante);
    CREDO_VERUM(omnes_post * II > omnes_ante);
}

interior vacuum
_sectio_aqua (
    CredoContextus* c)
{
    TerrenumRegio nuda   = _regio(_cum_rivo, _aqua);
    TerrenumRegio regio  = nuda;
             Rete r;
              s32 k;
              s32 impleta = ZEPHYRUM;

    (vacuum)_dare(c, &regio, &r);
    per (k = ZEPHYRUM; k < 200; k++)
    {
        f32 z = 30.0f + (f32)k * 0.2f;

        si (terrenum_altitudo(&regio, 80.0f, z)
            > terrenum_altitudo(&nuda, 80.0f, z) + 0.01f)
        {
            impleta++;
        }
    }
    CREDO_AEQUALIS_S32(impleta, ZEPHYRUM);
}

/* amnis latus X circa x = 80, II infra ripas, I altus */
interior f32
_cum_amne (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    redde x > 75.0f && x < 85.0f ? _clivus(datum, x, z) - 2.0f
        : _clivus(datum, x, z);
}

interior f32
_aqua_amnis (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    redde x > 75.0f && x < 85.0f ? _clivus(datum, x, z) - 1.0f
        : -1000.0f;
}

/* rivus latus IV, vix altus */
interior f32
_cum_rivulo (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    redde x > 78.0f && x < 82.0f ? _clivus(datum, x, z) - 0.6f
        : _clivus(datum, x, z);
}

interior f32
_aqua_rivuli (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    redde x > 78.0f && x < 82.0f ? _clivus(datum, x, z) - 0.3f
        : -1000.0f;
}

interior vacuum
_sectio_pons (
    CredoContextus* c)
{
                     TerrenumRegio nuda   = _regio(_cum_amne,
                         _aqua_amnis);
                     TerrenumRegio  regio  = nuda;
                 TerrenumViaeLocus  locus;
                      TerrenumVias* v;
    constans TerrenumViaeTransitus* t;
                              Rete  r;
                               f32  x;
                               f32  z;
                               f32  d_x;
                               f32  d_z;
                               s32  n;

    v = _dare(c, &regio, &r);
    t = terrenum_vias_transitus(v, &n);
    CREDO_AEQUALIS_S32(n, II);
    CREDO_NECESSE(t != NIHIL);
    CREDO_AEQUALIS_I32(t->genus, (i32)ORBIS_TRANSITUS_PONS);
    CREDO_GRADUS("caput et finis in ripa sicca, pons supra aquam");
    CREDO_VERUM(t->x0 <= 75.0f && t->x1 >= 85.0f);
    CREDO_VERUM(t->x0 > 60.0f && t->x1 < 100.0f);
    CREDO_VERUM(t->y0 > t->aqua + 1.0f && t->y1 > t->aqua + 1.0f);
    CREDO_VERUM(t->imum < t->aqua);
    CREDO_GRADUS("sub ponte solum manet, sed saxa et plantae absunt");
    x = (t->x0 + t->x1) * 0.5f;
    z = (t->z0 + t->z1) * 0.5f;
    CREDO_NECESSE(terrenum_vias_quaerere(v, x, z, &locus));
    CREDO_AEQUALIS_I32(locus.genus, (i32)TERRENUM_VIAE_PONS);
    CREDO_VERUM(locus.pondus <= 0.0f);
    CREDO_VERUM(terrenum_viae_spatium(&regio, x, z) < 0.0f);
    CREDO_VERUM(fabs((f64)(terrenum_altitudo_nuda(&regio, x, z)
        - terrenum_altitudo_nuda(&nuda, x, z))) < 0.001);
    CREDO_GRADUS("in capite pontis solum ad libram pontis est");
    CREDO_VERUM(fabs((f64)(terrenum_altitudo_nuda(&regio, t->x0, t->z0)
        - t->y0)) < 0.3);
    CREDO_GRADUS("lapis in ponte non ponitur, in via ponitur");
    x = t->x0 + 6.0f - 20.0f;
    CREDO_FALSUM(terrenum_vias_punctum(v, ZEPHYRUM, x, &x, &z, &d_x,
        &d_z));
    CREDO_VERUM(terrenum_vias_punctum(v, ZEPHYRUM, 20.0f, &x, &z, &d_x,
        &d_z));
    CREDO_VERUM(fabs((f64)(d_x * d_x + d_z * d_z - 1.0f)) < 0.001);
    CREDO_VERUM(terrenum_vias_longitudo(v, ZEPHYRUM) > 80.0f);
    /* quod charta legit */
    CREDO_VERUM(terrenum_vias_genus(v, ZEPHYRUM) >= ZEPHYRUM);
    CREDO_AEQUALIS_S32(terrenum_vias_genus(v, -I), -I);
    CREDO_AEQUALIS_S32(terrenum_vias_genus(v, M), -I);
    CREDO_AEQUALIS_S32(terrenum_vias_genus(NIHIL, ZEPHYRUM), -I);
}

interior vacuum
_sectio_vadum (
    CredoContextus* c)
{
                     TerrenumRegio regio = _regio(_cum_rivulo,
                         _aqua_rivuli);
    constans TerrenumViaeTransitus* t;
                              Rete  r;
                               s32  n;

    t = terrenum_vias_transitus(_dare(c, &regio, &r), &n);
    CREDO_AEQUALIS_S32(n, II);
    CREDO_NECESSE(t != NIHIL);
    CREDO_AEQUALIS_I32(t->genus, (i32)ORBIS_TRANSITUS_VADUM);
    CREDO_GRADUS("sine aqua transitus nullus");
    regio = _regio(_clivus, NIHIL);
    CREDO_NIHIL(terrenum_vias_transitus(_dare(c, &regio, &r), &n));
    CREDO_AEQUALIS_S32(n, ZEPHYRUM);
}

interior vacuum
_sectio_loca (
    CredoContextus* c)
{
                    TerrenumRegio regio = _regio(_clivus, NIHIL);
                             Rete r;
                     TerrenumVias* v = _dare(c, &regio, &r);
    constans TerrenumViarumLocus* l;
                              s32 n = V;
                              s32 k;

    CREDO_NIHIL(terrenum_vias_loca(v, &n));
    CREDO_AEQUALIS_S32(n, ZEPHYRUM);
    per (k = ZEPHYRUM; k < (s32)TERRENUM_VIARUM_LOCI_MAXIMI; k++)
    {
        CREDO_VERUM(terrenum_vias_locum_addere(v, (f32)k, 2.0f,
            TERRENUM_VIARUM_PORTUS));
    }
    CREDO_FALSUM(terrenum_vias_locum_addere(v, 0.0f, 0.0f,
        TERRENUM_VIARUM_PORTUS));
    l = terrenum_vias_loca(v, &n);
    CREDO_NECESSE(l != NIHIL);
    CREDO_AEQUALIS_S32(n, (s32)TERRENUM_VIARUM_LOCI_MAXIMI);
    CREDO_VERUM(l[III].x > 2.5f && l[III].x < 3.5f);
    CREDO_AEQUALIS_I32(l[III].genus, (i32)TERRENUM_VIARUM_PORTUS);
    CREDO_NIHIL(terrenum_vias_loca(NIHIL, &n));
}

interior vacuum
_sectio_prava (
    CredoContextus* c)
{
        TerrenumRegio regio = _regio(_clivus, NIHIL);
    TerrenumViaeLocus locus;
                 Rete r;

    _rete(&r);
    CREDO_NIHIL(terrenum_vias_parare(NIHIL, &regio, &r.v, ZEPHYRUM,
        ZEPHYRUM, 256));
    CREDO_NIHIL(terrenum_vias_parare(c->piscina, &regio, NIHIL,
        ZEPHYRUM, ZEPHYRUM, 256));
    CREDO_FALSUM(terrenum_vias_quaerere(NIHIL, 0.0f, 0.0f, &locus));
    CREDO_VERUM(terrenum_viae_spatium(&regio, 60.0f, 44.0f)
        > 1.0e8f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "modus", _sectio_modus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bivium", _sectio_bivium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vacua", _sectio_vacua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gramen", _sectio_gramen, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aqua", _sectio_aqua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pons", _sectio_pons, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vadum", _sectio_vadum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "loca", _sectio_loca, NIHIL, NIHIL, NIHIL, NIHIL },
    { "prava", _sectio_prava, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("terrenum_viae", SECTIONES);
}
