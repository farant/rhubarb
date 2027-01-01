/* scaena_sermonis_tabula.c - vide scaena_sermonis_tabula.h */

#include "scaena_sermonis_tabula.h"
#include "chorda.h"
#include <string.h>

#define MARGO            VIII
#define CAPSAE_ALTITUDO  XC
#define IMAGINIS_LATUM   XCII
#define IMAGO_EMINET     XXXIV     /* supra capsam */
#define LINEA_ALTA       XI
#define LITTERA_LATA     VI
#define LITTERA_ALTA     VIII
#define TENEBRAE_MEDIAE  60.0f
#define TENEBRAE_ORAE    205.0f

i32
scaena_sermonis_lineam_rumpere (
    constans character* textus,
                   i32  latitudo,
                   i32* proxima)
{
    i32 finis = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; textus[k] && k <= latitudo; k++)
    {
        si (textus[k] == ' ')
        {
            finis = k;
        }
    }
    si (!textus[k] && k <= latitudo)
    {
        *proxima = k;
        redde k;
    }
    si (finis == ZEPHYRUM)
    {
        *proxima = latitudo;           /* verbum linea longius */
        redde latitudo;
    }
    *proxima = finis + I;
    redde finis;
}

/* textus componitur totus, pingitur usque ad @litterae: verba dum
 * apparent non saliunt. Redde: y post ultimam lineam */
interior i32
_textum_pingere (
       TabulaPixelorum* t,
               Piscina* piscina,
    constans character* textus,
                   i32  litterae,
                   i32  x,
                   i32  y,
                   i32  latitudo,
                   i32  color)
{
    i32 initium = ZEPHYRUM;
    i32 summa   = (i32)strlen(textus);

    dum (initium < summa)
    {
              i32 proxima;
              i32 mensura = scaena_sermonis_lineam_rumpere(
                  textus + initium, latitudo / LITTERA_LATA, &proxima);
        character linea[LXIV];

        si (initium < litterae)
        {
            mensura = initium + mensura > litterae ? litterae - initium
                : mensura;
            mensura = mensura > LXIII ? LXIII : mensura;
            memcpy(linea, textus + initium, (memoriae_index)mensura);
            linea[mensura] = '\0';
            tabula_pixelorum_pingere_chordam(t, x + I, y + I,
                chorda_ex_literis(linea, piscina), RGB(VI, VIII, XIV));
            tabula_pixelorum_pingere_chordam(t, x, y,
                chorda_ex_literis(linea, piscina), color);
        }
        initium += proxima;
        y       += LINEA_ALTA;
    }
    redde y;
}

interior vacuum
_rectangulum (
    TabulaPixelorum* t,
                i32  x,
                i32  y,
                i32  latitudo,
                i32  altitudo,
                i32  color)
{
    i32 j;
    i32 k;

    per (j = y; j < y + altitudo && j < t->altitudo; j++)
    {
        per (k = x; k < x + latitudo && k < t->latitudo; k++)
        {
            tabula_pixelorum_ponere_pixelum(t, k, j, color);
        }
    }
}

/* circa medium scaena clarior manet */
interior vacuum
_tenebras (
    TabulaPixelorum* t,
                f32  vis)
{
    f32 medium_x = (f32)t->latitudo * 0.5f;
    f32 medium_y = (f32)t->altitudo * 0.42f;
    i32 x;
    i32 y;

    per (y = ZEPHYRUM; y < t->altitudo; y++)
    {
        per (x = ZEPHYRUM; x < t->latitudo; x++)
        {
            f32 d_x  = ((f32)x - medium_x) / medium_x;
            f32 d_y  = ((f32)y - medium_y) / medium_x;
            f32 d    = (d_x * d_x + d_y * d_y * 1.6f) * 1.6f;

            d = d > 1.0f ? 1.0f : d;
            tabula_pixelorum_ponere_pixelum(t, x, y, RGBA(VI, VIII, XIV,
                (i32)((TENEBRAE_MEDIAE + (TENEBRAE_ORAE
                - TENEBRAE_MEDIAE) * d) * vis)));
        }
    }
}

/* color in lucem (@pars > 0) aut umbram */
interior i32
_colorem_mutare (
    i32 color,
    f32 pars)
{
    f32 r = (f32)((color >> XVI) & 0xFFu) * pars;
    f32 g = (f32)((color >> VIII) & 0xFFu) * pars;
    f32 b = (f32)(color & 0xFFu) * pars;

    redde RGB((i32)(r > 255.0f ? 255.0f : r),
        (i32)(g > 255.0f ? 255.0f : g), (i32)(b > 255.0f ? 255.0f : b));
}

interior vacuum
_capsam (
    TabulaPixelorum* t,
                i32  x,
                i32  y,
                i32  latitudo,
                i32  altitudo)
{
    i32 aurum = RGB(CCVIII, CLXVI, XCII);
    i32 umbra = RGB(LXXXVI, LXIV, XLIV);

    /* anguli tonsi */
    _rectangulum(t, x + II, y, latitudo - IV, altitudo, aurum);
    _rectangulum(t, x, y + II, latitudo, altitudo - IV, aurum);
    _rectangulum(t, x + II, y + II, latitudo - IV, altitudo - IV, umbra);
    _rectangulum(t, x + III, y + III, latitudo - VI, altitudo - VI,
        RGB(XXVI, XXII, XXXII));
}

vacuum
scaena_sermonis_pingere (
      constans ScaenaSermonis* s,
              TabulaPixelorum* tabula,
                      Piscina* piscina,
                          i32  color,
           constans character* monitum,
     ScaenaSermonisFenestella* fenestella)
{
    constans ScaenaSermonisPars* p      = scaena_sermonis_pars(s);
                            f32  vis    = scaena_sermonis_apertio(s);
                            i32  latum  = tabula->latitudo - II * MARGO;
                            i32  x      = MARGO;
                            i32  textus_x = x + IMAGINIS_LATUM + XII;
                            i32  textus_latum = latum - IMAGINIS_LATUM
                                - XIX;
                            i32  y;
                            i32  k;

    memset(fenestella, ZEPHYRUM, magnitudo(*fenestella));
    si (!p)
    {
        redde;
    }
    _tenebras(tabula, vis);
    /* ab imo ascendit */
    y = tabula->altitudo - VI - CAPSAE_ALTITUDO + (i32)((1.0f - vis)
        * (1.0f - vis) * (f32)(CAPSAE_ALTITUDO + VI));
    _capsam(tabula, x, y, latum, CAPSAE_ALTITUDO);
    per (k = ZEPHYRUM; k < CAPSAE_ALTITUDO - VI; k++)
    {
        _rectangulum(tabula, x + III, y + III + k, IMAGINIS_LATUM, I,
            _colorem_mutare(color, 0.55f + 0.6f * (f32)k
            / (f32)CAPSAE_ALTITUDO));
    }
    _rectangulum(tabula, x + III + IMAGINIS_LATUM, y + III, I,
        CAPSAE_ALTITUDO - VI, RGB(CCVIII, CLXVI, XCII));
    /* titulus in ora ipsa */
    k = (i32)strlen(p->titulus) * LITTERA_LATA;
    _rectangulum(tabula, textus_x - IV, y - V, k + VII, XII,
        RGB(CCVIII, CLXVI, XCII));
    _rectangulum(tabula, textus_x - III, y - IV, k + V, X,
        RGB(XXVI, XXII, XXXII));
    tabula_pixelorum_pingere_chordam(tabula, textus_x, y - III,
        chorda_ex_literis(p->titulus, piscina), RGB(CCLV, CCXX, CXX));
    k = _textum_pingere(tabula, piscina, p->textus, s->litterae,
        textus_x, y + XII, textus_latum, RGB(CCXLVI, CCXL, CCXXX));
    si (scaena_sermonis_finita(s))
    {
        (vacuum)_textum_pingere(tabula, piscina, p->additum,
            SCAENAE_SERMONIS_LITTERAE, textus_x, k + II, textus_latum,
            RGB(CXXX, CXC, CCLV));
    }
    /* monitum in ora ima: textui locus totus manet */
    k = (i32)strlen(monitum) * LITTERA_LATA;
    _rectangulum(tabula, x + latum - XIV - k, y + CAPSAE_ALTITUDO - VII,
        k + VI, LITTERA_ALTA + IV, RGB(XXVI, XXII, XXXII));
    tabula_pixelorum_pingere_chordam(tabula, x + latum - XI - k,
        y + CAPSAE_ALTITUDO - V, chorda_ex_literis(monitum, piscina),
        RGB(CLXX, CLX, CL));
    si (y + CAPSAE_ALTITUDO - III > tabula->altitudo)
    {
        redde;                         /* adhuc ascendit: nulla imago */
    }
    fenestella->x         = x + III;
    fenestella->y         = y + III - IMAGO_EMINET;
    fenestella->latitudo  = IMAGINIS_LATUM;
    fenestella->altitudo  = CAPSAE_ALTITUDO - VI + IMAGO_EMINET;
}
