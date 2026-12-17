/* quadratum.c - vide quadratum.h */

#include "quadratum.h"
#include "moderamen_zona.h"
#include <string.h>

#define CELERITAS          0.66666667f   /* altitudines per secundam */
#define SECUNDAE_MAXIMAE   0.1f
#define LATUS_PARS         8.0f          /* altitudo / latus */
#define MARGO_TEXTUS       VIII

#define COLOR_FUNDI        RGB(24, 24, 40)
#define COLOR_TEXTUS       RGB(150, 150, 170)

interior constans i32 COLORES[QUADRATUM_COLORES] = {
    RGB(230, 70, 70), RGB(240, 180, 50), RGB(90, 200, 90),
    RGB(70, 190, 220), RGB(90, 110, 240), RGB(210, 100, 220)
};

interior f32
_cogere (
    f32 valor,
    f32 minimum,
    f32 maximum)
{
    si (maximum < minimum)
    {
        redde (minimum + maximum) / 2.0f;   /* area quadrato minor */
    }
    redde valor < minimum ? minimum : valor > maximum ? maximum : valor;
}

interior vacuum
_intra_aream (
    Quadratum* q)
{
    f32 dimidium = q->latus / 2.0f;

    q->x = _cogere(q->x, dimidium, q->latitudo - dimidium);
    q->y = _cogere(q->y, dimidium, q->altitudo - dimidium);
}

vacuum
quadratum_initiare (
    Quadratum* q,
          i32  latitudo,
          i32  altitudo)
{
    memset(q, ZEPHYRUM, magnitudo(*q));
    q->x = (f32)latitudo / 2.0f;
    q->y = (f32)altitudo / 2.0f;
    quadratum_aream_ponere(q, latitudo, altitudo);
}

vacuum
quadratum_aream_ponere (
    Quadratum* q,
          i32  latitudo,
          i32  altitudo)
{
    q->latitudo  = (f32)latitudo;
    q->altitudo  = (f32)altitudo;
    q->latus     = (f32)(altitudo / (i32)LATUS_PARS);
    _intra_aream(q);
}

interior vacuum
_agere (
    Quadratum* q)
{
    q->color = (q->color + I) % QUADRATUM_COLORES;
}

vacuum
quadratum_notitiam_accipere (
                    Quadratum* q,
    constans ModeramenNotitia* notitia)
{
    ModeramenStatus* sedes;
    ModeramenLectio  lectio;
                i32  actiones;

    si (notitia->sedes >= MODERAMEN_SEDES_MAXIMAE)
    {
        redde;
    }
    sedes = &q->sedes[notitia->sedes];
    si (notitia->genus == MODERAMEN_NOTITIA_SEIUNCTA)
    {
        q->conexa -= sedes->conexa ? I : ZEPHYRUM;
        memset(sedes, ZEPHYRUM, magnitudo(*sedes));
        redde;
    }
    lectio = moderamen_zona_applicare(&notitia->lectio,
        MODERAMEN_ZONA_ORDINARIA);
    si (!sedes->conexa)
    {
        /* bulla iam in conexione tenta ictus non est */
        q->conexa++;
        sedes->conexa = VERUM;
        sedes->lectio = lectio;
        redde;
    }
    actiones       = moderamen_actiones(&sedes->lectio, &lectio);
    sedes->lectio  = lectio;
    si (actiones & MODERAMEN_ACTIO_AGERE)
    {
        _agere(q);
    }
    si (actiones & MODERAMEN_ACTIO_INDEX)
    {
        q->exeundum = VERUM;
    }
}

vacuum
quadratum_eventum_accipere (
           Quadratum* q,
    constans Eventus* eventus)
{
    b32 tenta;
    i32 codex;

    si (eventus->genus == EVENTUS_DEFOCUS)
    {
        memset(q->tentae, ZEPHYRUM, magnitudo(q->tentae));
        redde;
    }
    si (   eventus->genus != EVENTUS_CLAVIS_DEPRESSUS
        && eventus->genus != EVENTUS_CLAVIS_LIBERATUS)
    {
        redde;
    }
    tenta = eventus->genus == EVENTUS_CLAVIS_DEPRESSUS;
    codex = (i32)eventus->datum.clavis.codex;
    si (   codex == EVENTUS_CODEX_SAGITTA_DEXTRA
        || codex == EVENTUS_CODEX_LITTERAE + ('D' - 'A'))
    {
        q->tentae[ZEPHYRUM] = tenta;
    }
    alioquin si (   codex == EVENTUS_CODEX_SAGITTA_SINISTRA
                 || codex == EVENTUS_CODEX_LITTERAE + ('A' - 'A'))
    {
        q->tentae[I] = tenta;
    }
    alioquin si (   codex == EVENTUS_CODEX_SAGITTA_SURSUM
                 || codex == EVENTUS_CODEX_LITTERAE + ('W' - 'A'))
    {
        q->tentae[II] = tenta;
    }
    alioquin si (   codex == EVENTUS_CODEX_SAGITTA_DEORSUM
                 || codex == EVENTUS_CODEX_LITTERAE + ('S' - 'A'))
    {
        q->tentae[III] = tenta;
    }
    alioquin si (eventus->datum.clavis.actio == EVENTUS_ACTIO_PRESSA)
    {
        si (codex == EVENTUS_CODEX_SPATIUM)
        {
            _agere(q);
        }
        si (codex == EVENTUS_CODEX_EFFUGIUM)
        {
            q->exeundum = VERUM;
        }
    }
}

vacuum
quadratum_promovere (
    Quadratum* q,
          f32  secundae)
{
    ModeramenIntentum intentum;
                  f32 passus;
                  i32 k;

    intentum = moderamen_intentum_ex_partibus(q->tentae[ZEPHYRUM],
        q->tentae[I], q->tentae[II], q->tentae[III]);
    per (k = ZEPHYRUM; k < MODERAMEN_SEDES_MAXIMAE; k++)
    {
        ModeramenIntentum sedis
            = moderamen_intentum(&q->sedes[k].lectio);

        si (   moderamen_intentum_vis(sedis)
             > moderamen_intentum_vis(intentum))
        {
            intentum = sedis;
        }
    }
    passus  = CELERITAS * q->altitudo
            * _cogere(secundae, 0.0f, SECUNDAE_MAXIMAE);
    q->x += intentum.dextrorsum * passus;
    q->y -= intentum.sursum * passus;
    _intra_aream(q);
}

i32
quadratum_color (
    constans Quadratum* q)
{
    redde COLORES[q->color];
}

vacuum
quadratum_pingere (
    constans Quadratum* q,
       TabulaPixelorum* tabula)
{
    constans character* linea;
                   i32  latus  = (i32)q->latus;
                   i32  x0     = (i32)(q->x - q->latus / 2.0f + 0.5f);
                   i32  y0     = (i32)(q->y - q->latus / 2.0f + 0.5f);
                   i32  color  = quadratum_color(q);
                   i32  x;
                   i32  y;

    tabula_pixelorum_vacare(tabula, COLOR_FUNDI);
    per (y = y0; y < y0 + latus && y < tabula->altitudo; y++)
    {
        per (x = x0; x < x0 + latus && x < tabula->latitudo; x++)
        {
            tabula->pixela[y * tabula->latitudo + x] = color;
        }
    }
    linea = q->conexa > ZEPHYRUM
        ? "baculus movet   A colorem mutat   Menu exit"
        : "moderamen deest: sagittae movent   spatium colorem mutat"
          "   Esc exit";
    per (x = ZEPHYRUM; linea[x] != '\0'; x++)
    {
        tabula_pixelorum_pingere_characterem(tabula,
            MARGO_TEXTUS + x * VI, MARGO_TEXTUS, linea[x],
            COLOR_TEXTUS);
    }
}
