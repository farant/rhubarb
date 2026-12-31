/* pampinus_charta.c - vide pampinus_charta.h */

#include "pampinus_charta.h"
#include <math.h>

#define PUNCTA_MAXIMA   DXII     /* lineae unius partis, cum utraque ora */

PampinusChartaMores
pampinus_chartae_mores (vacuum)
{
    PampinusChartaMores m;

    m.scala    = 1.0f;
    m.stilus   = 2.4f;
    m.lavatio  = 0.55f;
    m.color    = 0.62f;
    redde m;
}

/* puncta lineae k (in orbem si clausa) in charta */
interior vacuum
_punctum (
    constans PampinusLinea* l,
                       i32  k,
                       f32  scala,
                       f32  x,
                       f32  y,
                       f32* p)
{
    p[ZEPHYRUM]  = (f32)l->puncta[k * II] * scala + x;
    p[I]         = (f32)l->puncta[k * II + I] * scala + y;
}

/* linea tota extra fenestram? : quantum a punctis suis pateat */
interior b32
_extra_fenestram (
             constans Charta* c,
      constans PampinusLinea* l,
constans PampinusChartaMores* mores,
                         f32  x,
                         f32  y)
{
    f32 circa = (f32)l->prima * mores->scala + mores->stilus * 3.0f
        + 8.0f;
    f32 imum[II];
    f32 summum[II];
    f32 p[II];
    i32 k;

    imum[ZEPHYRUM]    = imum[I]   = 1.0e30f;
    summum[ZEPHYRUM]  = summum[I] = -1.0e30f;
    per (k = ZEPHYRUM; k < l->numerus * II; k++)
    {
        i32 j = k % II;

        si (j == ZEPHYRUM)
        {
            _punctum(l, k / II, mores->scala, x, y, p);
        }
        imum[j]    = p[j] < imum[j] ? p[j] : imum[j];
        summum[j]  = p[j] > summum[j] ? p[j] : summum[j];
    }
    redde summum[ZEPHYRUM] + circa < (f32)c->x0
        || summum[I] + circa < (f32)c->y0
        || imum[ZEPHYRUM] - circa > (f32)c->x0 + (f32)c->latitudo
        || imum[I] - circa > (f32)c->y0 + (f32)c->altitudo;
}

interior vacuum
_stilum_aequare (
    ChartaStilus* s,
             f32  tremor)
{
    s->tremor          = tremor;
    s->acumen_primum   = 0.9f;
    s->acumen_ultimum  = 0.85f;
    s->pressus         = 0.28f;
}

/* linea aperta, a prima crassitudine ad ultimam */
interior vacuum
_apertam_ducere (
                          Charta* c,
          constans PampinusLinea* l,
    constans PampinusChartaMores* mores,
                             f32  x,
                             f32  y)
{
             f32 p[PUNCTA_MAXIMA * II];
    ChartaStilus s = charta_stilus(CHARTA_FUSCUM,
        mores->stilus * 0.8f);
             i32 k;

    si (l->numerus < II || l->numerus > PUNCTA_MAXIMA)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < l->numerus; k++)
    {
        _punctum(l, k, mores->scala, x, y, p + k * II);
    }
    s.tremor          = 0.4f;
    s.acumen_primum   = 1.0f;
    s.acumen_ultimum  = 0.3f;
    charta_ducere(c, &s, p, (s32)l->numerus);
}

/* corpus cavum: ora utraque a media linea; per partes, ne polygonum
 * se ipsum secet */
interior vacuum
_caulem_ducere (
                          Charta* c,
          constans PampinusLinea* l,
    constans PampinusChartaMores* mores,
                             f32  x,
                             f32  y,
                             b32  corpus)
{
    f32 sinistra[PUNCTA_MAXIMA * II];
    f32 dextra[PUNCTA_MAXIMA * II];
    f32 ante[IV];
    i32 n = l->numerus;
    i32 initium;
    i32 k;

    per (initium = ZEPHYRUM; initium + I < n; initium += PUNCTA_MAXIMA
        - I)
    {
        i32 m = n - initium < PUNCTA_MAXIMA ? n - initium
            : PUNCTA_MAXIMA;

        per (k = ZEPHYRUM; k < m; k++)
        {
            i32 q = initium + k;
            f32 a[II];
            f32 b[II];
            f32 h[II];
            f32 dx;
            f32 dy;
            f32 longa;
            f32 r = (f32)(l->prima + (l->ultima - l->prima) * (f64)q
                / (f64)(n - I)) * mores->scala * 0.5f;

            _punctum(l, q > ZEPHYRUM ? q - I : q, mores->scala, x, y,
                a);
            _punctum(l, q + I < n ? q + I : q, mores->scala, x, y, b);
            _punctum(l, q, mores->scala, x, y, h);
            dx                    = b[ZEPHYRUM] - a[ZEPHYRUM];
            dy                    = b[I] - a[I];
            longa                 = (f32)sqrt((f64)(dx * dx + dy * dy));
            longa                 = longa > 0.0f ? r / longa : 0.0f;
            sinistra[k * II]      = h[ZEPHYRUM] - dy * longa;
            sinistra[k * II + I]  = h[I] + dx * longa;
            dextra[k * II]        = h[ZEPHYRUM] + dy * longa;
            dextra[k * II + I]    = h[I] - dx * longa;
            si (corpus && k > ZEPHYRUM)
            {
                f32 quadra[VIII];

                quadra[0] = ante[0];
                quadra[1] = ante[1];
                quadra[2] = sinistra[k * II];
                quadra[3] = sinistra[k * II + I];
                quadra[4] = dextra[k * II];
                quadra[5] = dextra[k * II + I];
                quadra[6] = ante[2];
                quadra[7] = ante[3];
                charta_tegere(c, quadra, IV);
            }
            ante[0] = sinistra[k * II];
            ante[1] = sinistra[k * II + I];
            ante[2] = dextra[k * II];
            ante[3] = dextra[k * II + I];
        }
        si (!corpus)
        {
            ChartaStilus s = charta_stilus(CHARTA_FUSCUM,
                mores->stilus);

            _stilum_aequare(&s, 0.35f);
            charta_ducere(c, &s, sinistra, (s32)m);
            /* ora umbrosa crassior */
            s.latitudo *= 1.35f;
            charta_ducere(c, &s, dextra, (s32)m);
        }
    }
}

interior vacuum
_clausam_ducere (
                          Charta* c,
          constans PampinusLinea* l,
    constans PampinusChartaMores* mores,
                             f32  x,
                             f32  y)
{
             f32 p[PUNCTA_MAXIMA * II + II];
    ChartaStilus s = charta_stilus(CHARTA_FUSCUM, mores->stilus);
             i32 k;

    si (l->numerus < III || l->numerus > PUNCTA_MAXIMA)
    {
        redde;
    }
    per (k = ZEPHYRUM; k <= l->numerus; k++)
    {
        _punctum(l, k % l->numerus, mores->scala, x, y, p + k * II);
    }
    charta_tegere(c, p, (s32)l->numerus);
    commutatio (l->genus)
    {
        casus PAMPINUS_FOLIUM:
            charta_implere(c, CHARTA_LAVATIO_FUSCA, mores->lavatio, p,
                (s32)l->numerus);
            frange;
        casus PAMPINUS_PETALUM:
        casus PAMPINUS_LAPSUM:
            charta_implere(c, CHARTA_RUBRUM, mores->color, p,
                (s32)l->numerus);
            frange;
        casus PAMPINUS_ACINUS:
            charta_implere(c, CHARTA_CAERULEUM, mores->color, p,
                (s32)l->numerus);
            frange;
        ordinarius:
            frange;
    }
    _stilum_aequare(&s, 0.3f);
    si (l->genus == PAMPINUS_ACINUS)
    {
        s.latitudo *= 0.62f;
    }
    charta_ducere(c, &s, p, (s32)l->numerus + I);
}

vacuum
pampinum_in_charta_ducere (
                          Charta* c,
               constans Pampinus* p,
    constans PampinusChartaMores* mores,
                             f32  x,
                             f32  y)
{
    i32 k;

    /* rami e truncis nascuntur: orae omnium primum, deinde corpora
     * vacuantur, ut commissurae apertae maneant */
    per (k = ZEPHYRUM; k < p->numerus; k++)
    {
        si (   p->lineae[k].genus == PAMPINUS_CAULIS
            && !_extra_fenestram(c, &p->lineae[k], mores, x, y))
        {
            _caulem_ducere(c, &p->lineae[k], mores, x, y, FALSUM);
        }
    }
    per (k = ZEPHYRUM; k < p->numerus; k++)
    {
        si (   p->lineae[k].genus == PAMPINUS_CAULIS
            && !_extra_fenestram(c, &p->lineae[k], mores, x, y))
        {
            PampinusLinea l = p->lineae[k];

            l.prima   -= (f64)(mores->stilus / mores->scala);
            l.ultima  -= (f64)(mores->stilus / mores->scala);
            _caulem_ducere(c, &l, mores, x, y, VERUM);
        }
    }
    per (k = ZEPHYRUM; k < p->numerus; k++)
    {
        constans PampinusLinea* l = &p->lineae[k];

        si (   l->genus != PAMPINUS_CAULIS
            && _extra_fenestram(c, l, mores, x, y))
        {
            perge;
        }
        si (l->clausa)
        {
            _clausam_ducere(c, l, mores, x, y);
        }
        alioquin si (l->genus != PAMPINUS_CAULIS)
        {
            _apertam_ducere(c, l, mores, x, y);
        }
    }
}

/* quadrum lineae rectae, a margine @m distans; pixela */
interior vacuum
_regulam (
    Charta* c,
       f32  latitudo,
       f32  m,
       f32  latus)
{
    ChartaStilus s = charta_stilus(CHARTA_FUSCUM, latitudo);

    s.acumen_primum   = 1.0f;
    s.acumen_ultimum  = 1.0f;
    charta_lineam(c, &s, m, m, latus - m, m);
    charta_lineam(c, &s, latus - m, m, latus - m, latus - m);
    charta_lineam(c, &s, latus - m, latus - m, m, latus - m);
    charta_lineam(c, &s, m, latus - m, m, m);
}

vacuum
pampinus_oram_ducere (
                          Charta* c,
               constans Pampinus* p,
       constans PampinusOraMores* ora,
    constans PampinusChartaMores* mores)
{
    f32 latus = (f32)ora->latus * mores->scala;
    f32 extra = (f32)ora->extra;

    pampinum_in_charta_ducere(c, p, mores, 0.0f, 0.0f);
    _regulam(c, mores->stilus * 5.0f / 2.4f, (extra
        - 8.0f) * mores->scala,
        latus);
    _regulam(c, mores->stilus * 2.0f / 2.4f, (extra
        - 18.0f) * mores->scala,
        latus);
}
