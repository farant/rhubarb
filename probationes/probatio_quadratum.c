/* probatio_quadratum.c - quadratum sine fenestra: inscripta vera
 * moderaminis Frani et claves id movent; pictura in tabula nuda */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "filum.h"
#include "internamentum.h"
#include "eventus.h"
#include "moderamen.h"
#include "moderamen_introitus.h"
#include "moderamen_stml.h"
#include "delineare_mandata.h"
#include "quadratum.h"
#include "credo.h"
#include <string.h>

#define LATITUDO  960u
#define ALTITUDO  540u
#define QUADRUM   0.016f   /* secundae */

#define VIA_IMPULSUS  "probationes/fixa/moderamen/impulsus.stml"
#define VIA_BULLAE    "probationes/fixa/moderamen/bullae.stml"
#define VIA_WINDOWS_QUIES \
    "probationes/fixa/moderamen/windows/quies.stml"
#define VIA_WINDOWS_REDITUS \
    "probationes/fixa/moderamen/windows/reditus.stml"

/* Inscriptum per viam totam; tempus inter capta transit. Redde:
 * mutationes coloris */
interior i32
_relegere (
        CredoContextus* c,
             Quadratum* q,
    constans character* via)
{
    Moderamen* m = (Moderamen*)piscina_allocare(c->piscina,
        magnitudo(Moderamen));
    ModeramenNotitia  n;
              chorda  textus = filum_legere_totum(via, c->piscina);
                 Xar* capta;
                 s64  prius    = ZEPHYRUM;
                 i32  mutatae  = ZEPHYRUM;
                 i32  k;

    moderamen_initiare(m);
    CREDO_NECESSE(textus.mensura > ZEPHYRUM);
    capta = moderamen_legere_stml(chorda_ut_cstr(textus, c->piscina),
        c->piscina, internamentum_creare(c->piscina));
    CREDO_NECESSE_NON_NIHIL(capta);
    per (k = ZEPHYRUM; k < xar_numerus(capta); k++)
    {
        constans ModeramenCaptum* captum
            = (constans ModeramenCaptum*)xar_obtinere(capta, k);

        quadratum_promovere(q,
            (f32)(captum->tempus_ms - prius) / 1000.0f);
        prius = captum->tempus_ms;
        (vacuum)moderamen_accipere(m, captum);
        dum (moderamen_anulus_haurire(&m->anulus, &n))
        {
            i32 color = q->color;

            quadratum_notitiam_accipere(q, &n);
            mutatae += q->color != color ? I : ZEPHYRUM;
        }
    }
    redde mutatae;
}

interior vacuum
_sectio_inscripta (
    CredoContextus* c)
{
    Quadratum q;
          f32 x;
          f32 y;
          i32 k;

    CREDO_GRADUS("impulsus: baculus ad dextram");
    quadratum_initiare(&q, LATITUDO, ALTITUDO);
    CREDO_F32_PROXIMUS(q.x, 480.0f, 0.01f);
    CREDO_AEQUALIS_I32(_relegere(c, &q, VIA_IMPULSUS), ZEPHYRUM);
    CREDO_VERUM(q.x > 480.0f);

    CREDO_GRADUS("bullae: A semel pressa, Menu exit");
    quadratum_initiare(&q, LATITUDO, ALTITUDO);
    CREDO_AEQUALIS_I32(_relegere(c, &q, VIA_BULLAE), I);
    CREDO_VERUM(q.exeundum);

    CREDO_GRADUS("Windows: baculus quietus tremit, quadratum stat");
    quadratum_initiare(&q, LATITUDO, ALTITUDO);
    (vacuum)_relegere(c, &q, VIA_WINDOWS_QUIES);
    x = q.x;
    y = q.y;
    per (k = ZEPHYRUM; k < CC; k++)
    {
        quadratum_promovere(&q, QUADRUM);
    }
    CREDO_F32_PROXIMUS(q.x, x, 0.0001f);
    CREDO_F32_PROXIMUS(q.y, y, 0.0001f);

    CREDO_GRADUS("Windows: exstinctum et redditum");
    quadratum_initiare(&q, LATITUDO, ALTITUDO);
    (vacuum)_relegere(c, &q, VIA_WINDOWS_REDITUS);
    /* inscriptum fonte clauso finit: conexiones et seiunctiones
     * pares */
    CREDO_AEQUALIS_I32(q.lusor.conexa, ZEPHYRUM);
}

interior vacuum
_notitiam (
                Quadratum* q,
    ModeramenNotitiaGenus  genus,
                      i32  sedes,
                      i32  bullae,
                      s16  x)
{
    ModeramenNotitia n;

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.genus              = genus;
    n.sedes              = sedes;
    n.lectio.bullae      = bullae;
    n.lectio.sinister_x  = x;
    quadratum_notitiam_accipere(q, &n);
}

interior vacuum
_sectio_moderamina (
    CredoContextus* c)
{
    Quadratum q;
          i32 k;

    (vacuum)c;
    quadratum_initiare(&q, LATITUDO, ALTITUDO);

    CREDO_GRADUS("bulla in conexione tenta ictus non est");
    _notitiam(&q, MODERAMEN_NOTITIA_CONEXA, ZEPHYRUM, I, ZEPHYRUM);
    CREDO_AEQUALIS_I32(q.color, ZEPHYRUM);
    CREDO_AEQUALIS_I32(q.lusor.conexa, I);

    CREDO_GRADUS("ictus duo intra quadrum unum ambo numerantur");
    per (k = ZEPHYRUM; k < II; k++)
    {
        _notitiam(&q, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, ZEPHYRUM,
            ZEPHYRUM);
        _notitiam(&q, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, I, ZEPHYRUM);
    }
    CREDO_AEQUALIS_I32(q.color, II);

    CREDO_GRADUS("umbra tacens moderamen verum non impedit");
    _notitiam(&q, MODERAMEN_NOTITIA_CONEXA, I, ZEPHYRUM, ZEPHYRUM);
    _notitiam(&q, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, ZEPHYRUM, 32767);
    quadratum_promovere(&q, QUADRUM);
    CREDO_F32_PROXIMUS(q.x, 480.0f + 5.76f, 0.01f);

    CREDO_GRADUS("seiunctum in cursu: quadratum stat");
    _notitiam(&q, MODERAMEN_NOTITIA_SEIUNCTA, ZEPHYRUM, ZEPHYRUM,
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(q.lusor.conexa, I);
    quadratum_promovere(&q, QUADRUM);
    CREDO_F32_PROXIMUS(q.x, 480.0f + 5.76f, 0.01f);
}

interior vacuum
_clavem (
       Quadratum* q,
    EventusCodex  codex,
             b32  depressa)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus                 = depressa ? EVENTUS_CLAVIS_DEPRESSUS
                                       : EVENTUS_CLAVIS_LIBERATUS;
    e.datum.clavis.codex    = codex;
    e.datum.clavis.actio    = depressa ? EVENTUS_ACTIO_PRESSA
                                       : EVENTUS_ACTIO_SOLUTA;
    quadratum_eventum_accipere(q, &e);
}

interior vacuum
_sectio_claves (
    CredoContextus* c)
{
    Quadratum q;
      Eventus e;
          i32 k;

    (vacuum)c;
    quadratum_initiare(&q, LATITUDO, ALTITUDO);

    CREDO_GRADUS("sagitta tenta usque ad marginem, non ultra");
    _clavem(&q, EVENTUS_CODEX_SAGITTA_SURSUM, VERUM);
    per (k = ZEPHYRUM; k < CC; k++)
    {
        quadratum_promovere(&q, QUADRUM);
    }
    CREDO_F32_PROXIMUS(q.y, q.latus / 2.0f, 0.01f);
    CREDO_F32_PROXIMUS(q.x, 480.0f, 0.01f);
    _clavem(&q, EVENTUS_CODEX_SAGITTA_SURSUM, FALSUM);

    CREDO_GRADUS("DEFOCUS claves solvit; saltus temporis cogitur");
    _clavem(&q, (EventusCodex)(EVENTUS_CODEX_LITTERAE + 3), VERUM);
    quadratum_promovere(&q, 60.0f);
    CREDO_F32_PROXIMUS(q.x, 480.0f + 36.0f, 0.01f);
    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus = EVENTUS_DEFOCUS;
    quadratum_eventum_accipere(&q, &e);
    quadratum_promovere(&q, QUADRUM);
    CREDO_F32_PROXIMUS(q.x, 480.0f + 36.0f, 0.01f);

    CREDO_GRADUS("spatium colorem mutat, Esc exit");
    _clavem(&q, EVENTUS_CODEX_SPATIUM, VERUM);
    CREDO_AEQUALIS_I32(q.color, I);
    CREDO_FALSUM(q.exeundum);
    _clavem(&q, EVENTUS_CODEX_EFFUGIUM, VERUM);
    CREDO_VERUM(q.exeundum);
}

interior vacuum
_sectio_pictura (
    CredoContextus* c)
{
    TabulaPixelorum* t = tabula_pixelorum_creare_nuda(c->piscina,
        LATITUDO, ALTITUDO);
    Quadratum q;

    CREDO_NECESSE_NON_NIHIL(t);
    quadratum_initiare(&q, LATITUDO, ALTITUDO);
    quadratum_pingere(&q, t);
    CREDO_AEQUALIS_I32(t->pixela[270 * 960 + 480], quadratum_color(&q));
    CREDO_INAEQUALITAS_I32(t->pixela[270 * 960 + 400],
        quadratum_color(&q));

    CREDO_GRADUS("area minuta: quadratum intra eam, pictura tuta");
    q.x  = 900.0f;
    t    = tabula_pixelorum_creare_nuda(c->piscina, CC, C);
    quadratum_aream_ponere(&q, CC, C);
    CREDO_VERUM(q.x + q.latus / 2.0f <= 200.01f);
    quadratum_pingere(&q, t);
    CREDO_AEQUALIS_I32(t->pixela[94 * 200 + 198], quadratum_color(&q));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "inscripta", _sectio_inscripta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "moderamina", _sectio_moderamina, NIHIL, NIHIL, NIHIL, NIHIL },
    { "claves", _sectio_claves, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pictura", _sectio_pictura, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("quadratum", SECTIONES);
}
