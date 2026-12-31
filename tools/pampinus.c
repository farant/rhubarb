/* pampinus.c - PAMPINUS: ornamenta vitium in imagines PNG scripta
 *
 * Tria exemplaria eiusdem artis (areolae.h, pampinus.h):
 *   ora      limbus circa chartam insulae iam pictam
 *   littera  littera initialis psalmi, vitibus circumdata
 *   lapis    lapis scriptus, vitibus circa litteram caelatis
 *
 * USUS:
 *   pampinus ora     CHARTA.png SEMEN_CHARTAE EXITUS.png [SEMEN]
 *   pampinus littera EXITUS.png [SEMEN]
 *   pampinus lapis   EXITUS.png [SEMEN]
 *
 * Fenestram nullam aperit; ludo nihil addit.
 */

/* <aedilis obiectum="build/fabrica/provenientia/pampinus.c"/> */

#include "latina.h"
#include "areolae.h"
#include "charta_stilus.h"
#include "ductus.h"
#include "filum.h"
#include "fusura.h"
#include "imago.h"
#include "imago_opus.h"
#include "imago_png.h"
#include "lapis_facies.h"
#include "lapis_statua.h"
#include "lineamenta.h"
#include "mathematica.h"
#include "pampinus.h"
#include "pampinus_charta.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "statua_structor.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FONS_LITTERARUM   "probationes/fixa/fusura/cardo.ttf"
#define PUNCTA_MAXIMA     8192
#define CONTORNI_MAXIMI   64

#define ORA_MARGO         300       /* pixela circa chartam addita */
#define ORA_LATITUDO      250.0
#define ORA_AREOLA        76.0      /* latus medium areolae */
#define ORA_INTRA         66        /* hinc charta prior manet */

#define LITTERA_LATITUDO  2200
#define LITTERA_ALTITUDO  1400

#define LAPIS_RUNA        0x3044    /* hiragana I: tractus duo */

/* contorni glyphae in rectas fracti */
nomen structura {
    f64 puncta[PUNCTA_MAXIMA * II];
    i32 primi[CONTORNI_MAXIMI + I];
    i32 contorni;
    i32 numerus;
} Contorni;

interior Contorni _contorni;


/* ==================================================
 * Communia
 * ================================================== */

interior integer
_scribere (
          constans Imago* imago,
    constans character* via,
               Piscina* piscina)
{
    si (!imago_png_scribere(imago, via, piscina).successus)
    {
        fprintf(stderr, "pampinus: scribi non potest: %s\n", via);
        redde I;
    }
    imprimere("pampinus: %s (%u x %u)\n", via,
        (insignatus integer)imago->latitudo,
        (insignatus integer)imago->altitudo);
    redde ZEPHYRUM;
}

interior vacuum
_nuntiare (
    constans Areolae* rete,
    constans Pampinus* p)
{
    imprimere("pampinus: areolae %u, caules %u, flores %u, racemi %u, "
        "folia %u, lapsa %u\n",
        (insignatus integer)rete->numerus,
        (insignatus integer)p->caules, (insignatus integer)p->flores,
        (insignatus integer)p->racemi, (insignatus integer)p->folia,
        (insignatus integer)p->lapsa);
}

interior vacuum
_quadrum (
    f64* q,
    f64  x0,
    f64  y0,
    f64  x1,
    f64  y1)
{
    q[ZEPHYRUM]  = x0;
    q[I]         = y0;
    q[II]        = x1;
    q[III]       = y0;
    q[IV]        = x1;
    q[V]         = y1;
    q[VI]        = x0;
    q[VII]       = y1;
}

/* regula: quattuor lineae rectae */
interior vacuum
_regulam (
    Charta* c,
       i32  atramentum,
       f32  latitudo,
       f32  x0,
       f32  y0,
       f32  x1,
       f32  y1)
{
    ChartaStilus s = charta_stilus(atramentum, latitudo);

    s.acumen_primum   = 1.0f;
    s.acumen_ultimum  = 1.0f;
    charta_lineam(c, &s, x0, y0, x1, y0);
    charta_lineam(c, &s, x1, y0, x1, y1);
    charta_lineam(c, &s, x1, y1, x0, y1);
    charta_lineam(c, &s, x0, y1, x0, y0);
}


/* ==================================================
 * Limbus chartae
 * ================================================== */

/* Charta prior in papyrum maiorem transfertur: quantum atramentum in ea
 * papyrum suam obscuret, tantum hic papyrum novam obscurat. Papyrus ergo
 * una est, sine sutura */
interior vacuum
_transferre (
             Imago* nova,
    constans Imago* prior,
    constans Imago* papyrus)
{
    i32 x;
    i32 y;
    i32 k;

    per (y = ORA_INTRA; y + ORA_INTRA < prior->altitudo; y++)
    {
        per (x = ORA_INTRA; x + ORA_INTRA < prior->latitudo; x++)
        {
            memoriae_index  q = ((memoriae_index)y * prior->latitudo + x)
                * IV;
                       i8* d = nova->pixela + ((memoriae_index)(y + ORA_MARGO)
                * nova->latitudo + x + ORA_MARGO) * IV;

            per (k = ZEPHYRUM; k < III; k++)
            {
                f32 p = (f32)papyrus->pixela[q + k];
                f32 v = (f32)d[k] * (f32)prior->pixela[q + k]
                    / (p < 1.0f ? 1.0f : p);

                d[k] = (i8)(v > 255.0f ? 255.0f : v);
            }
        }
    }
}

interior integer
_oram_pingere (
    constans character* fons,
                   i32  semen_chartae,
    constans character* exitus,
                   i64  semen,
               Piscina* piscina)
{
                 Imago  prior = imago_caricare_ex_file(fons, piscina).imago;
                 Imago  papyrus;
                 Imago  nova;
                Charta* c;
          AreolaeForma* forma;
               Areolae* rete;
              Pampinus* p;
          AreolaeMores  mores;
         PampinusMores  mores_pampini;
   PampinusChartaMores  mores_chartae;
                   f64  q[VIII];
                   f64  latus;
                   f64  extra;
                   f64  intra;
                   f64  area;

    si (!prior.pixela || prior.latitudo != prior.altitudo)
    {
        fprintf(stderr, "pampinus: charta legi non potest: %s\n", fons);
        redde I;
    }
    c = charta_creare(piscina, prior.latitudo, prior.altitudo,
        semen_chartae);
    si (!c)
    {
        redde I;
    }
    papyrus  = charta_imaginem_facere(c, piscina);
    latus    = (f64)(prior.latitudo + II * ORA_MARGO);
    c        = charta_creare(piscina, (i32)latus, (i32)latus, semen_chartae);
    forma    = areolae_formam_creare(piscina);
    si (!papyrus.pixela || !c || !forma)
    {
        redde I;
    }
    intra  = (f64)(ORA_MARGO + ORA_INTRA) - 14.0;
    extra  = intra - ORA_LATITUDO;
    _quadrum(q, extra, extra, latus - extra, latus - extra);
    areolae_ambitum_addere(forma, q, IV, AREOLAE_ADDIT);
    _quadrum(q, intra, intra, latus - intra, latus - intra);
    areolae_ambitum_addere(forma, q, IV, AREOLAE_TOLLIT);
    area = (latus - 2.0 * extra) * (latus - 2.0 * extra)
        - (latus - 2.0 * intra) * (latus - 2.0 * intra);

    mores          = areolae_mores_ordinarii(semen,
        (i32)(area / (ORA_AREOLA * ORA_AREOLA)));
    mores.graves   = 0.07;
    rete           = areolae_facere(piscina, forma, &mores);
    mores_pampini  = pampinus_mores_ordinarii(semen + I);
    p              = rete ? pampinus_facere(piscina, rete, &mores_pampini)
        : NIHIL;
    si (!p)
    {
        redde I;
    }
    _nuntiare(rete, p);
    mores_chartae = pampinus_chartae_mores();
    pampinum_in_charta_ducere(c, p, &mores_chartae, 0.0f, 0.0f);
    _regulam(c, CHARTA_FUSCUM, 5.0f, (f32)extra - 8.0f, (f32)extra - 8.0f,
        (f32)(latus - extra) + 8.0f, (f32)(latus - extra) + 8.0f);
    _regulam(c, CHARTA_FUSCUM, 2.0f, (f32)extra - 18.0f,
        (f32)extra - 18.0f, (f32)(latus - extra) + 18.0f,
        (f32)(latus - extra) + 18.0f);
    nova = charta_imaginem_facere(c, piscina);
    si (!nova.pixela)
    {
        redde I;
    }
    _transferre(&nova, &prior, &papyrus);
    redde _scribere(&nova, exitus, piscina);
}


/* ==================================================
 * Littera initialis
 * ================================================== */

interior vacuum
_punctum_contorni (
    f64 x,
    f64 y)
{
    si (_contorni.numerus < PUNCTA_MAXIMA)
    {
        _contorni.puncta[_contorni.numerus * II]      = x;
        _contorni.puncta[_contorni.numerus * II + I]  = y;
        _contorni.numerus++;
    }
}

/* glypham in rectas frangere: unitas fontis = @scala pixela, origo
 * (@ox, @oy), y deorsum */
interior b32
_glypham_frangere (
    constans Lineamenta* l,
                    f64  scala,
                    f64  ox,
                    f64  oy)
{
    f64 u = scala / (f64)LINEAMENTA_UNITAS;
    f64 x = 0.0;
    f64 y = 0.0;
    i32 k;
    i32 j;
    i32 i = ZEPHYRUM;

    _contorni.contorni  = ZEPHYRUM;
    _contorni.numerus   = ZEPHYRUM;
    per (k = ZEPHYRUM; k < l->iussa_numerus; k++)
    {
        constans LineamentaPunctum* a = l->puncta + i;

        commutatio ((LineamentaIussum)l->iussa[k])
        {
            casus LINEAMENTA_MOTUS:
                si (_contorni.contorni >= CONTORNI_MAXIMI)
                {
                    redde FALSUM;
                }
                _contorni.primi[_contorni.contorni++] = _contorni.numerus;
                x  = ox + (f64)a->x * u;
                y  = oy - (f64)a->y * u;
                _punctum_contorni(x, y);
                i++;
                frange;
            casus LINEAMENTA_RECTA:
                x  = ox + (f64)a->x * u;
                y  = oy - (f64)a->y * u;
                _punctum_contorni(x, y);
                i++;
                frange;
            casus LINEAMENTA_QUADRATICA:
            {
                f64 mx = ox + (f64)a->x * u;
                f64 my = oy - (f64)a->y * u;
                f64 bx = ox + (f64)a[I].x * u;
                f64 by = oy - (f64)a[I].y * u;

                per (j = I; j <= VIII; j++)
                {
                    f64 t = (f64)j / 8.0;
                    f64 s = 1.0 - t;

                    _punctum_contorni(
                        s * s * x + 2.0 * s * t * mx + t * t * bx,
                        s * s * y + 2.0 * s * t * my + t * t * by);
                }
                x   = bx;
                y   = by;
                i  += II;
                frange;
            }
            casus LINEAMENTA_CUBICA:
            ordinarius:
                redde FALSUM;
        }
    }
    /* punctum ultimum primum repetit: tollitur */
    _contorni.primi[_contorni.contorni] = _contorni.numerus;
    redde (b32)(_contorni.contorni > ZEPHYRUM
        && _contorni.numerus < PUNCTA_MAXIMA);
}

interior i32
_mensura_contorni (
    i32 k)
{
    i32 a = _contorni.primi[k];
    i32 b = _contorni.primi[k + I];

    si (b > a + I
        && fabs(_contorni.puncta[a * II]
            - _contorni.puncta[(b - I) * II]) < 1.0e-6
        && fabs(_contorni.puncta[a * II + I]
            - _contorni.puncta[(b - I) * II + I]) < 1.0e-6)
    {
        b--;
    }
    redde b - a;
}

/* contorni omnes polygonum UNUM: ab origine contorni primi ad quemque et
 * retro. Pons bis curritur, ergo nihil implet */
interior s32
_polygonum_facere (
    f32* q)
{
    s32 n = ZEPHYRUM;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < _contorni.contorni; k++)
    {
        i32 m = _mensura_contorni(k);

        per (j = ZEPHYRUM; j <= m; j++)
        {
            i32 a = _contorni.primi[k] + j % m;

            q[n * II]      = (f32)_contorni.puncta[a * II];
            q[n * II + I]  = (f32)_contorni.puncta[a * II + I];
            n++;
        }
        q[n * II]      = (f32)_contorni.puncta[ZEPHYRUM];
        q[n * II + I]  = (f32)_contorni.puncta[I];
        n++;
    }
    redde n;
}

interior f32 _polygonum_litterae[PUNCTA_MAXIMA * IV];

/* lineam verborum atramento scribere. Redde: x finis */
interior f64
_verba_scribere (
                 Charta* c,
             Lineamenta* l,
        constans Fusura* f,
    constans character* verba,
                   i32  atramentum,
                   f64  scala,
                   f64  x,
                   f64  y)
{
    per (; *verba; verba++)
    {
        i32 g = fusura_glypha(f, (s32)(insignatus character)*verba);

        si (lineamenta_glyphae(l, f, g) && l->iussa_numerus
            && _glypham_frangere(l, scala, x, y))
        {
            s32 n = _polygonum_facere(_polygonum_litterae);

            charta_implere(c, atramentum, 0.93f, _polygonum_litterae, n);
        }
        x += (f64)fusura_progressus(f, g) * scala;
    }
    redde x;
}

interior integer
_litteram_pingere (
    constans character* exitus,
                   i64  semen,
               Piscina* piscina)
{
    hic_manens constans character* constans VERSUS[V] = {
        "EATUS VIR",
        "qui non abiit in consilio",
        "impiorum, et in via peccatorum",
        "non stetit, et in cathedra",
        "pestilentiae non sedit"
    };
                 Fusura  fons;
             Lineamenta  l;
                 chorda  octeti = filum_legere_totum(FONS_LITTERARUM,
                     piscina);
                 Charta* c;
           AreolaeForma* forma;
                Areolae* rete;
               Pampinus* p;
           AreolaeMores  mores;
          PampinusMores  mores_pampini;
    PampinusChartaMores  mores_chartae;
           ChartaStilus  s;
                  Imago  imago;
                    f64  q[VIII];
                    f32  fundus[VIII];
                    f64  scala;
                    f64  x0     = 180.0;
                    f64  y0     = 200.0;
                    f64  latus  = 1000.0;
                    f64  minx   = 1.0e9;
                    f64  maxx   = -1.0e9;
                    f64  miny   = 1.0e9;
                    f64  maxy   = -1.0e9;
                    i32  k;
                    s32  n;

    si (!octeti.mensura || fusura_aperire(&fons, octeti.datum,
        (i32)octeti.mensura, ZEPHYRUM) != FUSURA_BONA)
    {
        fprintf(stderr, "pampinus: fons deest: %s\n", FONS_LITTERARUM);
        redde I;
    }
    lineamenta_initiare(&l, piscina);
    c      = charta_creare(piscina, LITTERA_LATITUDO, LITTERA_ALTITUDO,
        (i32)semen);
    forma  = areolae_formam_creare(piscina);
    si (   !c || !forma
        || !lineamenta_glyphae(&l, &fons, fusura_glypha(&fons, 'B'))
        || !_glypham_frangere(&l, 1.0, 0.0, 0.0))
    {
        redde I;
    }
    per (k = ZEPHYRUM; k < _contorni.numerus; k++)
    {
        f64 x = _contorni.puncta[k * II];
        f64 y = _contorni.puncta[k * II + I];

        minx  = x < minx ? x : minx;
        maxx  = x > maxx ? x : maxx;
        miny  = y < miny ? y : miny;
        maxy  = y > maxy ? y : maxy;
    }
    scala = latus * 0.74 / (maxy - miny);
    si (!_glypham_frangere(&l, scala,
        x0 + latus * 0.5 - scala * (minx + maxx) * 0.5,
        y0 + latus * 0.5 - scala * (miny + maxy) * 0.5))
    {
        redde I;
    }

    /* forma: quadrum sine littera */
    _quadrum(q, x0, y0, x0 + latus, y0 + latus);
    areolae_ambitum_addere(forma, q, IV, AREOLAE_ADDIT);
    {
        f64 orbis = 0.0;
        i32 m     = _mensura_contorni(ZEPHYRUM);

        /* contornus primus exterior est: eum tollimus, ceteri secundum
         * eum aut contra */
        per (k = ZEPHYRUM; k < m; k++)
        {
            constans f64* a = _contorni.puncta + k * II;
            constans f64* b = _contorni.puncta + ((k + I) % m) * II;

            orbis += a[ZEPHYRUM] * b[I] - b[ZEPHYRUM] * a[I];
        }
        per (k = ZEPHYRUM; k < _contorni.contorni; k++)
        {
            areolae_ambitum_addere(forma,
                _contorni.puncta + _contorni.primi[k] * II,
                _mensura_contorni(k),
                orbis > 0.0 ? AREOLAE_INVERSUS : AREOLAE_UT_EST);
        }
    }
    mores          = areolae_mores_ordinarii(semen, 125);
    mores.graves   = 0.08;
    rete           = areolae_facere(piscina, forma, &mores);
    mores_pampini  = pampinus_mores_ordinarii(semen + I);
    mores_pampini.crassitudo = 0.13;
    p              = rete ? pampinus_facere(piscina, rete, &mores_pampini)
        : NIHIL;
    si (!p)
    {
        redde I;
    }
    _nuntiare(rete, p);

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        fundus[k] = (f32)q[k];
    }
    charta_implere(c, CHARTA_CAERULEUM, 0.80f, fundus, IV);
    mores_chartae           = pampinus_chartae_mores();
    mores_chartae.stilus    = 3.0f;
    mores_chartae.lavatio   = 0.22f;
    mores_chartae.color     = 0.80f;
    pampinum_in_charta_ducere(c, p, &mores_chartae, 0.0f, 0.0f);

    n = _polygonum_facere(_polygonum_litterae);
    charta_tegere(c, _polygonum_litterae, n);
    charta_implere(c, CHARTA_RUBRUM, 0.92f, _polygonum_litterae, n);
    s         = charta_stilus(CHARTA_FUSCUM, 4.0f);
    s.tremor  = 0.6f;
    per (k = ZEPHYRUM; k < _contorni.contorni; k++)
    {
        i32 m = _mensura_contorni(k);
        i32 j;

        per (j = ZEPHYRUM; j <= m; j++)
        {
            i32 a = _contorni.primi[k] + j % m;

            _polygonum_litterae[j * II]      = (f32)_contorni.puncta[a
                * II];
            _polygonum_litterae[j * II + I]  = (f32)_contorni.puncta[a
                * II + I];
        }
        charta_ducere(c, &s, _polygonum_litterae, (s32)m + I);
    }
    _regulam(c, CHARTA_FUSCUM, 5.0f, (f32)x0, (f32)y0, (f32)(x0 + latus),
        (f32)(y0 + latus));
    _regulam(c, CHARTA_RUBRUM, 3.0f, (f32)x0 - 14.0f, (f32)y0 - 14.0f,
        (f32)(x0 + latus) + 14.0f, (f32)(y0 + latus) + 14.0f);

    /* versus primus maiusculis et rubro, ceteri nigro */
    per (k = ZEPHYRUM; k < V; k++)
    {
        f64 corpus = k ? 0.0305 : 0.0560;

        corpus = corpus * 2048.0 / (f64)fons.unitates;
        _verba_scribere(c, &l, &fons, VERSUS[k],
            k ? CHARTA_FUSCUM : CHARTA_RUBRUM, corpus, x0 + latus + 62.0,
            y0 + 190.0 + (f64)k * 175.0 + (k ? 30.0 : 0.0));
    }
    imago = charta_imaginem_facere(c, piscina);
    si (!imago.pixela)
    {
        redde I;
    }
    redde _scribere(&imago, exitus, piscina);
}


/* ==================================================
 * Lapis
 * ================================================== */

/* tractus latus factus: latus sinistrum, finis rotundus, dextrum,
 * finis rotundus */
interior i32
_tractum_dilatare (
    constans DuctusTractus* t,
                       f64  radius,
                       f64* q)
{
    i32 n = ZEPHYRUM;
    i32 latus;
    i32 k;
    i32 j;

    per (latus = ZEPHYRUM; latus < II; latus++)
    {
        f64 angulus = 0.0;
        f32 x       = 0.0f;
        f32 y       = 0.0f;

        per (k = ZEPHYRUM; k < t->numerus; k++)
        {
            i32 hic    = latus ? t->numerus - I - k : k;
            i32 ante   = latus ? hic + I : hic - I;
            i32 post   = latus ? hic - I : hic + I;
            f32 ax;
            f32 ay;
            f32 bx;
            f32 by;
            f64 s;
            f64 c;

            ductus_punctum(t, hic, &x, &y);
            ductus_punctum(t, k ? ante : hic, &ax, &ay);
            ductus_punctum(t, k + I < t->numerus ? post : hic, &bx, &by);
            angulus = mathematica_arcus_tangens((f64)(by - ay),
                (f64)(bx - ax));
            mathematica_sinus_cosinus(angulus, &s, &c);
            q[n * II]      = (f64)x + s * radius;
            q[n * II + I]  = (f64)y - c * radius;
            n++;
        }
        per (j = I; j < VI; j++)
        {
            f64 s;
            f64 c;

            mathematica_sinus_cosinus(angulus + (f64)j * 3.14159265358979
                / 6.0, &s, &c);
            q[n * II]      = (f64)x + s * radius;
            q[n * II + I]  = (f64)y - c * radius;
            n++;
        }
    }
    redde n;
}

interior vacuum
_pampinum_caelare (
       LapisFacies* f,
    constans Pampinus* p)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < p->numerus; k++)
    {
        constans PampinusLinea* l      = &p->lineae[k];
                           i32  finis  = l->clausa ? l->numerus
                               : l->numerus - I;

        per (j = ZEPHYRUM; j < finis; j++)
        {
            i32 b       = (j + I) % l->numerus;
            f32 radius  = 0.42f;
            f32 alta    = 0.62f;

            si (l->genus == PAMPINUS_CAULIS)
            {
                f64 t = (f64)j / (f64)l->numerus;

                radius  = (f32)((l->prima + (l->ultima - l->prima) * t)
                    * 0.5);
                radius  = radius < 0.5f ? 0.5f : radius;
                alta    = 1.0f;
            }
            alioquin si (l->genus == PAMPINUS_NERVUS)
            {
                radius  = 0.32f;
                alta    = 0.45f;
            }
            lapis_faciem_caelare(f, (f32)l->puncta[j * II],
                (f32)l->puncta[j * II + I], (f32)l->puncta[b * II],
                (f32)l->puncta[b * II + I], radius, alta);
        }
    }
}

/* pictor processoris colores ut scriptos pingit (vide genitor.c) */
interior vacuum
_colores_reddere (
    Statua* statua)
{
    i32 m;
    i32 k;

    per (m = ZEPHYRUM; m < statua->materiarum; m++)
    {
        per (k = ZEPHYRUM; k < III; k++)
        {
            statua->materiae[m].color[k] = (f32)pow(
                (f64)statua->materiae[m].color[k], 1.0 / 2.2);
        }
    }
}

interior Statua*
_humum_struere (
    Piscina* piscina)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  m;
               i32  k;

    si (!s)
    {
        redde NIHIL;
    }
    m = statua_structor_materia(s, 104.0f, 122.0f, 74.0f, VERUM);
    per (k = ZEPHYRUM; k < XXIV; k++)
    {
        f64 sa;
        f64 ca;
        f64 sb;
        f64 cb;

        mathematica_sinus_cosinus((f64)k * 0.2617993877991494, &sa, &ca);
        mathematica_sinus_cosinus((f64)(k + I) * 0.2617993877991494, &sb,
            &cb);
        statua_structor_triangulum(s, m,
            stereometria_vector(0.0f, 0.0f, 0.0f),
            stereometria_vector(30.0f * (f32)ca, 0.0f, 30.0f * (f32)sa),
            stereometria_vector(30.0f * (f32)cb, 0.0f, 30.0f * (f32)sb),
            stereometria_vector(0.0f, -1.0f, 0.0f), NIHIL);
    }
    redde statua_structor_finire(s);
}

interior integer
_lapidem_pingere (
    constans character* exitus,
                   i64  semen,
               Piscina* piscina)
{
     constans DuctusLittera* littera = ductus_invenire(LAPIS_RUNA);
               AreolaeForma* forma   = areolae_formam_creare(piscina);
                LapisFacies* f       = lapis_faciem_creare(piscina, VII);
                LapisStatua* lapis   = (LapisStatua*)piscina_allocare(
                    piscina, magnitudo(LapisStatua));
               StatuaLocata* locatae = (StatuaLocata*)piscina_allocare(
                   piscina, (LAPIS_TEGULARUM + II) * magnitudo(StatuaLocata));
        StatuaScaenaPictura  pictura;
               StatuaOculus  oculus;
         StereometriaVector  axis;
                    Areolae* rete;
                   Pampinus* p;
               AreolaeMores  mores;
              PampinusMores  mores_pampini;
                      Imago  imago;
                      Imago  parva;
                        f64  q[1024];
                        i32  mutatae[II];
                        i32  k;
                        i32  n;

    si (!littera || !forma || !f || !lapis || !locatae)
    {
        redde I;
    }
    _quadrum(q, 1.5, 2.5, 107.5, 108.5);
    areolae_ambitum_addere(forma, q, IV, AREOLAE_ADDIT);
    per (k = ZEPHYRUM; k < littera->numerus; k++)
    {
        constans DuctusTractus* t = &ductus_tractus[littera->primus + k];

        si (t->numerus <= 240)
        {
            n = _tractum_dilatare(t, 5.4, q);
            areolae_ambitum_addere(forma, q, n, AREOLAE_TOLLIT);
        }
    }
    mores                      = areolae_mores_ordinarii(semen, 92);
    mores.graves               = 0.06;
    rete                       = areolae_facere(piscina, forma, &mores);
    mores_pampini              = pampinus_mores_ordinarii(semen + I);
    mores_pampini.crassitudo   = 0.13;
    mores_pampini.intervallum  = 0.09;
    p = rete ? pampinus_facere(piscina, rete, &mores_pampini) : NIHIL;
    si (!p)
    {
        redde I;
    }
    _nuntiare(rete, p);
    lapis_faciei_perficere(f, littera);
    _pampinum_caelare(f, p);
    lapis_faciem_renovare(f, LAPIS_TEGULARUM, mutatae);
    si (!lapis_statuam_creare(lapis, piscina, f, VII))
    {
        redde I;
    }

    memset(locatae, ZEPHYRUM,
        (LAPIS_TEGULARUM + II) * magnitudo(StatuaLocata));
    locatae[ZEPHYRUM].statua    = lapis->saxum.statua;
    locatae[ZEPHYRUM].matrices  = lapis->saxum.matrices;
    _colores_reddere(lapis->saxum.statua);
    per (k = ZEPHYRUM; k < LAPIS_TEGULARUM; k++)
    {
        locatae[k + I].statua    = lapis->tegulae[k].statua;
        locatae[k + I].matrices  = lapis->tegulae[k].matrices;
        _colores_reddere(lapis->tegulae[k].statua);
    }
    {
        Statua*             humus = _humum_struere(piscina);
        StereometriaMatrix* m     = humus ? (StereometriaMatrix*)
            piscina_allocare(piscina, (memoriae_index)humus->nodorum
                * magnitudo(StereometriaMatrix)) : NIHIL;

        si (!m)
        {
            redde I;
        }
        _colores_reddere(humus);
        statua_positura(humus, -I, 0.0f, m);
        locatae[LAPIS_TEGULARUM + I].statua    = humus;
        locatae[LAPIS_TEGULARUM + I].matrices  = m;
    }
    per (k = ZEPHYRUM; k < LAPIS_TEGULARUM + II; k++)
    {
        locatae[k].locatio = stereometria_identitas();
    }
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.gyrus        = 14.0f;
    oculus.inclinatio   = 6.0f;
    oculus.campus       = 34.0f;
    oculus.prope        = 0.2f;
    oculus.illuminatum  = VERUM;
    oculus.lux          = stereometria_normalizare(
        stereometria_vector(-0.35f, 0.75f, 0.75f));
    axis          = statua_oculi_axis(oculus.gyrus, oculus.inclinatio);
    oculus.locus  = stereometria_subtrahere(
        stereometria_vector(0.0f, 1.08f, 0.0f),
        stereometria_scalare(axis, 4.9f));
    si (!statua_scaenam_pingere_oculo(locatae, LAPIS_TEGULARUM + II,
        &oculus, 2400, 2800, &pictura, piscina))
    {
        redde I;
    }
    per (k = ZEPHYRUM; k < pictura.latitudo * pictura.altitudo; k++)
    {
        i8* d = pictura.rgba + (memoriae_index)k * IV;

        si (!pictura.tectum[k])
        {
            f32 pars = (f32)(k / pictura.latitudo)
                / (f32)pictura.altitudo;

            d[ZEPHYRUM]  = (i8)(166.0f + 60.0f * pars);
            d[I]         = (i8)(190.0f + 40.0f * pars);
            d[II]        = (i8)(210.0f + 16.0f * pars);
        }
        d[III] = (i8)255;
    }
    imago.pixela    = pictura.rgba;
    imago.latitudo  = pictura.latitudo;
    imago.altitudo  = pictura.altitudo;
    parva = imago_scalare(&imago, 1200, 1400, IMAGO_SCALA_AREA, piscina);
    si (!parva.pixela)
    {
        redde I;
    }
    redde _scribere(&parva, exitus, piscina);
}

integer
principale (
      integer  argc,
    character** argv)
{
    Piscina* piscina = piscina_generare_dynamicum("pampinus", 64u << 20);
    integer  exitus  = II;

    si (!piscina)
    {
        redde I;
    }
    si (argc >= V && !strcmp(argv[I], "ora"))
    {
        exitus = _oram_pingere(argv[II], (i32)strtoul(argv[III], NIHIL,
            X), argv[IV], argc > V ? (i64)strtoul(argv[V], NIHIL, X) : I,
            piscina);
    }
    alioquin si (argc >= III && !strcmp(argv[I], "littera"))
    {
        exitus = _litteram_pingere(argv[II],
            argc > III ? (i64)strtoul(argv[III], NIHIL, X) : I, piscina);
    }
    alioquin si (argc >= III && !strcmp(argv[I], "lapis"))
    {
        exitus = _lapidem_pingere(argv[II],
            argc > III ? (i64)strtoul(argv[III], NIHIL, X) : I, piscina);
    }
    alioquin
    {
        fprintf(stderr, "usus: pampinus ora CHARTA.png SEMEN_CHARTAE "
            "EXITUS.png [SEMEN]\n"
            "      pampinus littera EXITUS.png [SEMEN]\n"
            "      pampinus lapis EXITUS.png [SEMEN]\n");
    }
    piscina_destruere(piscina);
    redde exitus;
}
