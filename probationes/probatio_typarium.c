/* probatio_typarium.c - pictura linearum in typarium; materiae
 * scidularii */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "scidularium_materia.h"
#include "typarium.h"
#include <stdlib.h>
#include <string.h>

/* maculae secundum mensuram picturae aestimantur */
#define LATUS  DCCC
#define MEDIUM (CD * LATUS + CD)    /* pixelum longe ab oris */

interior vacuum
_quadrum (
    Imago* imago,
      i32  x0,
      i32  y0,
      i32  latitudo,
      i32  altitudo,
       i8  tonus)
{
    i32 x;
    i32 y;

    per (y = y0; y < y0 + altitudo; y++)
    {
        per (x = x0; x < x0 + latitudo; x++)
        {
            memset(imago->pixela + (y * LATUS + x) * IV, (integer)tonus,
                III);
        }
    }
}

/* charta alba, area atra lata, linea, macula una in caelo */
interior Imago
_pictura (
    Piscina* piscina)
{
    Imago imago;

    imago.latitudo = LATUS;
    imago.altitudo = LATUS;
    imago.pixela    = (i8*)piscina_allocare(piscina, LATUS * LATUS
        * IV);
    memset(imago.pixela, 255, LATUS * LATUS * IV);
    _quadrum(&imago, 160u, 360u, 240u, 240u, ZEPHYRUM);
    _quadrum(&imago, 160u, 680u, 480u, VIII, ZEPHYRUM);
    _quadrum(&imago, 600u, 80u, II, II, ZEPHYRUM);
    redde imago;
}

interior i32
_canalis (
    constans Imago* imago,
               f32  u,
               f32  v,
               i32  canalis)
{
    i32 x = (i32)(u * (f32)imago->latitudo);
    i32 y = (i32)(v * (f32)imago->altitudo);

    redde (i32)imago->pixela[(y * imago->latitudo + x) * IV + canalis];
}

interior vacuum
_sectio_typarium_solidum_et_lineare (
    CredoContextus* c)
{
               Imago fons = _pictura(c->piscina);
    TypariumOptiones o;
            Typarium t;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.altitudo  = CD;
    o.grana     = 1.0f;
    CREDO_NECESSE(typarium_facere(&fons, &o, c->piscina, &t));
    CREDO_AEQUALIS_I32(t.imago.altitudo, CD);
    CREDO_AEQUALIS_I32(t.maculae, I);
    CREDO_AEQUALIS_I32(t.areae, I);
    /* sectio ad res: macula in summo deleta, quadrum incipit supra */
    CREDO_VERUM(t.secta_altitudo < CD);
    /* medium quadri: solidum aurum, in lineari cavum */
    CREDO_VERUM(_canalis(&t.imago, 0.25f, 0.35f, ZEPHYRUM) > CC);
    CREDO_VERUM(_canalis(&t.imago, 0.25f, 0.35f, I) < L);
    /* charta */
    CREDO_VERUM(_canalis(&t.imago, 0.85f, 0.35f, ZEPHYRUM) < L);
}

interior vacuum
_sectio_typarium_grana_et_atramentum (
    CredoContextus* c)
{
               Imago fons = _pictura(c->piscina);
    TypariumOptiones o;
            Typarium t;
                 f32 pars;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.altitudo = CC;
    CREDO_NECESSE(typarium_facere(&fons, &o, c->piscina, &t));
    CREDO_AEQUALIS_I32(t.maculae, ZEPHYRUM);
    pars = t.auri_pars;
    CREDO_VERUM(pars > 0.0f);
    /* linea cinerea: solum atramento aucto numeratur */
    _quadrum(&fons, 440u, 400u, 200u, 80u, 180u);
    o.grana = 1.0f;
    CREDO_NECESSE(typarium_facere(&fons, &o, c->piscina, &t));
    pars          = t.auri_pars;
    o.atramentum  = 0.40f;
    CREDO_NECESSE(typarium_facere(&fons, &o, c->piscina, &t));
    CREDO_VERUM(t.auri_pars > pars * 1.1f);
}

/* charta alba tremula, ut in JPEG: fere tota 254, pauca 255 et 253 */
interior vacuum
_sectio_charta_tremula (
    CredoContextus* c)
{
               Imago fons = _pictura(c->piscina);
    TypariumOptiones o;
            Typarium t;
                 i32 k;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.altitudo  = CC;
    o.grana     = 1.0f;
    per (k = ZEPHYRUM; k < LATUS * LATUS; k++)
    {
        i32 tonus = k % 90001u == ZEPHYRUM ? 255u : k % 97u == ZEPHYRUM
            ? 253u : 254u;

        si (fons.pixela[k * IV] == 255u)
        {
            memset(fons.pixela + k * IV, (integer)tonus, III);
        }
    }
    CREDO_NECESSE(typarium_facere(&fons, &o, c->piscina, &t));
    CREDO_AEQUALIS_I32(t.areae, I);
    CREDO_VERUM(_canalis(&t.imago, 0.25f, 0.35f, ZEPHYRUM) > CC);
}

interior vacuum
_sectio_typarium_charta_vacua (
    CredoContextus* c)
{
               Imago fons = _pictura(c->piscina);
    TypariumOptiones o;
            Typarium t;

    memset(&o, ZEPHYRUM, magnitudo(o));
    memset(fons.pixela, 255, LATUS * LATUS * IV);
    CREDO_FALSUM(typarium_facere(&fons, &o, c->piscina, &t));
    CREDO_NON_NIHIL(t.causa);
}

/* margo dexter sinistro continuatur: saltus non maior quam intus */
interior b32
_repetit (
    constans Imago* imago)
{
    f64 intus   = 0.0;
    f64 sutura  = 0.0;
    i32 y;

    per (y = ZEPHYRUM; y < imago->altitudo; y++)
    {
        constans i8* r = imago->pixela + y * imago->latitudo * IV;
                 s32 a = (s32)r[ZEPHYRUM] - (s32)r[(imago->latitudo - I)
                     * IV];
                 s32 b = (s32)r[C * IV] - (s32)r[XCIX * IV];

        sutura  += (f64)(a * a);
        intus   += (f64)(b * b);
    }
    redde sutura < intus * 4.0 + (f64)imago->altitudo * 4.0;
}

interior vacuum
_sectio_materiae_repetunt (
    CredoContextus* c)
{
    ScidulariumMateria m;
                 Imago corium;

    CREDO_NECESSE(scidularium_corium_generare(c->piscina, &corium));
    CREDO_AEQUALIS_I32(corium.latitudo, SCIDULARII_MATERIAE_LATUS);
    CREDO_VERUM(_repetit(&corium));
    CREDO_NECESSE(scidularium_lignum_generare(c->piscina, &m));
    CREDO_VERUM(_repetit(&m.color));
    CREDO_VERUM(_repetit(&m.normales));
    CREDO_NECESSE(scidularium_tofum_generare(c->piscina, &m));
    CREDO_VERUM(_repetit(&m.color));
}

/* pictura inclinata et pallida: medium planum fit, vis communis, et
 * asperitas in spatium suum premitur */
interior vacuum
_sectio_materia_ex_picturis (
    CredoContextus* c)
{
                 Imago color  = _pictura(c->piscina);
                 Imago n      = _pictura(c->piscina);
                 Imago minor  = _pictura(c->piscina);
    ScidulariumMateria m;
                   i32 k;

    per (k = ZEPHYRUM; k < LATUS * LATUS; k++)
    {
        n.pixela[k * IV]      = (i8)(k % IV == ZEPHYRUM ? 110u
            : k % IV == II ? 90u : C);
        n.pixela[k * IV + I]  = 80u;
    }
    CREDO_NECESSE(scidularium_materiam_componere(c->piscina, &color, &n,
        &color, &m));
    CREDO_AEQUALIS_I32((i32)m.normales.pixela[(MEDIUM + I) * IV], 128u);
    CREDO_AEQUALIS_I32((i32)m.normales.pixela[MEDIUM * IV + I], 128u);
    CREDO_VERUM(m.normales.pixela[MEDIUM * IV] > CL);
    CREDO_VERUM(m.normales.pixela[(MEDIUM + II) * IV] < CV);
    /* charta alba hebes, area atra nitidior */
    CREDO_AEQUALIS_I32((i32)m.color.pixela[III], 242u);
    CREDO_AEQUALIS_I32((i32)m.color.pixela[(400u * LATUS + CC) * IV
        + III], 140u);
    /* clivus per totam latitudinem: in sutura orae fere pares */
    per (k = ZEPHYRUM; k < LATUS * LATUS; k++)
    {
        n.pixela[k * IV] = (i8)(60u + k % LATUS * C / LATUS);
    }
    CREDO_NECESSE(scidularium_materiam_componere(c->piscina, &color, &n,
        NIHIL, &m));
    k = (MEDIUM / LATUS) * LATUS * IV;
    CREDO_VERUM(abs((integer)m.normales.pixela[k]
        - (integer)m.normales.pixela[k + (LATUS - I) * IV]) < III);
    CREDO_VERUM(m.normales.pixela[k + CC * IV] + XX
        < m.normales.pixela[k + DC * IV]);
    CREDO_VERUM(scidularium_materiam_componere(c->piscina, &color,
        NIHIL, NIHIL, &m));
    CREDO_AEQUALIS_I32((i32)m.normales.pixela[ZEPHYRUM], 128u);
    minor.altitudo = C;
    CREDO_FALSUM(scidularium_materiam_componere(c->piscina, &color,
        &minor, NIHIL, &m));
}

interior vacuum
_sectio_ornamenta_duas_cellas_implent (
    CredoContextus* c)
{
    Imago o;
      i32 summae[II];
      i32 k;

    CREDO_NECESSE(scidularium_ornamenta_pingere(c->piscina, &o));
    summae[ZEPHYRUM]  = ZEPHYRUM;
    summae[I]         = ZEPHYRUM;
    per (k = ZEPHYRUM; k < o.latitudo * o.altitudo; k++)
    {
        summae[k % o.latitudo / SCIDULARII_ORNAMENTI_LATUS]
            += o.pixela[k * IV + III] > C ? I : ZEPHYRUM;
    }
    CREDO_VERUM(summae[ZEPHYRUM] > 50000u);
    CREDO_VERUM(summae[I] > 50000u);
    CREDO_VERUM(summae[ZEPHYRUM] < 500000u && summae[I] < 500000u);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "formae", _sectio_typarium_solidum_et_lineare, NIHIL, NIHIL,
      NIHIL, NIHIL },
    { "optiones", _sectio_typarium_grana_et_atramentum, NIHIL, NIHIL,
      NIHIL, NIHIL },
    { "tremula", _sectio_charta_tremula, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "vacua", _sectio_typarium_charta_vacua, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "materiae", _sectio_materiae_repetunt, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "picturae", _sectio_materia_ex_picturis, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "ornamenta", _sectio_ornamenta_duas_cellas_implent, NIHIL, NIHIL,
      NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("typarium", SECTIONES);
}
