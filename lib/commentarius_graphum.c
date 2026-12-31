/* commentarius_graphum.c - vide commentarius_graphum.h */
#include "commentarius_graphum.h"
#include <stdio.h>
#include <string.h>

#define MARGO            II
#define LINEA_TEXTUS     X
#define COLUMNAE_ALTAE   36          /* pixela pro L ms */
#define MS_PLENA         50.0f
#define SECUNDAE_CAUSAE  6.0

#define COLOR_FUNDI      RGB(24, 24, 24)
#define COLOR_BONI       RGB(120, 170, 220)
#define COLOR_TARDI      RGB(235, 80, 70)
#define COLOR_LINEAE     RGB(80, 80, 80)
#define COLOR_LITTERARUM RGB(230, 230, 230)

interior i32
_altitudo_columnae (
    f32 ms)
{
    f32 a = ms / MS_PLENA * (f32)COLUMNAE_ALTAE;

    redde a > (f32)COLUMNAE_ALTAE ? COLUMNAE_ALTAE
        : a < 1.0f ? I : (i32)a;
}

interior vacuum
_scribere (
    TabulaPixelorum* tabula,
                i32  x,
                i32  y,
          character* textus,
                i32  color)
{
    chorda s;
       i32 latitudo;
       i32 altitudo;
       i32 capiunt;

    tabula_pixelorum_cellula_textus(&latitudo, &altitudo);
    capiunt    = (COMMENTARII_GRAPHI_LATITUDO - II * MARGO) / latitudo;
    s.datum    = (i8*)textus;
    s.mensura  = (i32)strlen(textus);
    s.mensura  = s.mensura > capiunt ? capiunt : s.mensura;
    tabula_pixelorum_pingere_chordam(tabula, x, y, s, color);
}

vacuum
commentarius_graphum_pingere (
    constans Commentarius* c,
          TabulaPixelorum* tabula)
{
    CommentariiQuadrum quadra[COMMENTARII_GRAPHI_LATITUDO];
     CommentariiTardum tardum;
             character textus[C];
                   i32 capacitas = COMMENTARII_GRAPHI_LATITUDO
                       - II * MARGO;
                   i32 numerus;
                   i32 x0;
                   i32 pes;
                   i32 x;
                   i32 y;
                   f32 maximum  = 0.0f;
                   f32 summa    = 0.0f;

    si (   !c || !tabula || !tabula->pixela
        || tabula->latitudo < COMMENTARII_GRAPHI_LATITUDO + II * MARGO
        || tabula->altitudo < COMMENTARII_GRAPHI_ALTITUDO + II * MARGO)
    {
        redde;
    }
    x0   = tabula->latitudo - COMMENTARII_GRAPHI_LATITUDO - MARGO;
    pes  = MARGO + LINEA_TEXTUS + COLUMNAE_ALTAE;
    per (y = MARGO; y < MARGO + COMMENTARII_GRAPHI_ALTITUDO; y++)
    {
        i32* linea = tabula->pixela + y * tabula->latitudo + x0;

        per (x = ZEPHYRUM; x < COMMENTARII_GRAPHI_LATITUDO; x++)
        {
            linea[x] = COLOR_FUNDI;
        }
    }
    numerus = commentarius_quadra_novissima(c, quadra, capacitas);
    per (x = ZEPHYRUM; x < numerus; x++)
    {
        i32 altitudo  = _altitudo_columnae(quadra[x].ms);
        i32 locus     = x0 + MARGO + capacitas - numerus + x;
        i32 color     = quadra[x].tardum ? COLOR_TARDI : COLOR_BONI;

        per (y = ZEPHYRUM; y < altitudo; y++)
        {
            tabula->pixela[(pes - I - y) * tabula->latitudo + locus] =
                color;
        }
        maximum  = quadra[x].ms > maximum ? quadra[x].ms : maximum;
        summa    += quadra[x].ms;
    }
    per (y = I; y <= II; y++)
    {
        i32  altitudo = _altitudo_columnae((f32)y * 16.7f);
        i32* linea   = tabula->pixela + (pes - altitudo)
            * tabula->latitudo + x0;

        per (x = MARGO; x < COMMENTARII_GRAPHI_LATITUDO - MARGO;
             x += III)
        {
            linea[x] = COLOR_LINEAE;
        }
    }
    sprintf(textus, "%.1f ms  max %.0f",
        numerus ? (f64)summa / (f64)numerus : 0.0, (f64)maximum);
    _scribere(tabula, x0 + MARGO, MARGO + I, textus, COLOR_LITTERARUM);
    si (   commentarius_ultimum_tardum(c, &tardum)
        && tardum.secundae < SECUNDAE_CAUSAE)
    {
        sprintf(textus, "%.0f ms: %.60s", tardum.ms, tardum.titulus);
        _scribere(tabula, x0 + MARGO, pes + II, textus, COLOR_TARDI);
    }
}
