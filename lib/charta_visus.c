/* charta_visus.c - vide charta_visus.h */

#include "charta_visus.h"
#include "charta_insulae.h"
#include <math.h>
#include <string.h>

/* charta tota altitudinem metae paene implet */
#define PARS_ALTITUDINIS   0.95f
#define MAGNITUDO_MAXIMA   9.0f
/* hinc propius petitur, illinc remittitur: non vacillat */
#define PROPIUS_AB         5.0f
#define PROPIUS_USQUE      4.3f
#define APERTIONIS_SECUNDAE 0.22f
#define APPARITIONIS_SECUNDAE 0.35f
#define ONERIS_TESSERAE    II     /* in machinam per quadrum */
#define VIATORIS_LATUS     LXIV
#define PRAEVISA_X         IV     /* tesserae propiores circa viatorem */
#define PRAEVISA_Y         II
/* infra hanc magnitudinem medium schirmi nihil dicit: qui propius it ad
 * viatorem it */
#define MAGNITUDO_TOTIUS   1.6f
#define ROTULAE_GRADUS     16.0f  /* rota: quisque gradus */
#define ROTULAE_PRAECISAE  70.0f  /* tabella tactilis: pixela */
#define STRATORUM          II

nomen enumeratio {
    ACTIO_SURSUM = ZEPHYRUM,
    ACTIO_DEORSUM,
    ACTIO_SINISTRORSUM,
    ACTIO_DEXTRORSUM,
    ACTIO_PROPIUS,
    ACTIO_LONGIUS,
    ACTIO_AD_ME,
    ACTIO_CLAUDE,
    ACTIONES
} Actio;

hic_manens constans Ligamen LIGAMINA[] = {
    { ACTIO_SURSUM, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { ACTIO_SURSUM, LIGAMEN_RUNA, 'w' },
    { ACTIO_DEORSUM, LIGAMEN_CLAVIS, CLAVIS_DEORSUM },
    { ACTIO_DEORSUM, LIGAMEN_RUNA, 's' },
    { ACTIO_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { ACTIO_SINISTRORSUM, LIGAMEN_RUNA, 'a' },
    { ACTIO_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { ACTIO_DEXTRORSUM, LIGAMEN_RUNA, 'd' },
    { ACTIO_PROPIUS, LIGAMEN_RUNA, '=' },
    { ACTIO_PROPIUS, LIGAMEN_RUNA, '+' },
    { ACTIO_PROPIUS, LIGAMEN_RUNA, 'e' },
    { ACTIO_PROPIUS, LIGAMEN_BULLA, MODERAMEN_BULLA_TRAHENS_DEXTER },
    { ACTIO_PROPIUS, LIGAMEN_BULLA, MODERAMEN_BULLA_CRUX_SURSUM },
    { ACTIO_LONGIUS, LIGAMEN_RUNA, '-' },
    { ACTIO_LONGIUS, LIGAMEN_RUNA, 'q' },
    { ACTIO_LONGIUS, LIGAMEN_BULLA, MODERAMEN_BULLA_TRAHENS_SINISTER },
    { ACTIO_LONGIUS, LIGAMEN_BULLA, MODERAMEN_BULLA_CRUX_DEORSUM },
    { ACTIO_AD_ME, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { ACTIO_AD_ME, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { ACTIO_CLAUDE, LIGAMEN_CLAVIS, CLAVIS_EFFUGIUM },
    { ACTIO_CLAUDE, LIGAMEN_RUNA, 'm' },
    { ACTIO_CLAUDE, LIGAMEN_BULLA, MODERAMEN_BULLA_DEXTRA },
    { ACTIO_CLAUDE, LIGAMEN_BULLA, MODERAMEN_BULLA_SELECTIO }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

interior f32
_in_finibus (
    f32 v,
    f32 imum,
    f32 summum)
{
    redde v < imum ? imum : v > summum ? summum : v;
}

/* pixela lateris chartae */
interior f32
_latus (
    constans ChartaVisus* v)
{
    redde (f32)v->altitudo * PARS_ALTITUDINIS * v->scala;
}

interior s32
_tesserarum (
    s32 stratum)
{
    redde (stratum == ZEPHYRUM ? I : CHARTA_VIVAE_PROPIOR)
        * CHARTA_TESSERAE_LATUS;
}


/* ==================================================
 * Machina
 * ================================================== */

b32
charta_visum_ligare (
           ChartaVisus* v,
               Piscina* piscina,
               Pictrix* pictrix,
    constans character* fons)
{
    s32 s;
    b32 bona;

    memset(v, ZEPHYRUM, magnitudo(*v));
    v->scala     = 1.0f;
    v->petita    = 1.0f;
    v->medium_x  = 0.5f;
    v->medium_y  = 0.5f;
    si (!piscina || (pictrix && !fons))
    {
        redde FALSUM;
    }
    per (s = ZEPHYRUM; s < STRATORUM; s++)
    {
        memoriae_index n = (memoriae_index)(_tesserarum(s)
            * _tesserarum(s)) * magnitudo(ChartaVisusTessera);

        v->tesserae[s] = (ChartaVisusTessera*)piscina_allocare(piscina,
            n);
        si (!v->tesserae[s])
        {
            redde FALSUM;
        }
        memset(v->tesserae[s], ZEPHYRUM, n);
    }
    si (!pictrix)
    {
        v->ligatus = ligamina_initiare(&v->ligamina, LIGAMINA,
            LIGAMINUM,
            ACTIONES);
        redde v->ligatus;
    }
    v->pictrix  = pictrix;
    v->quadri   = piscina_generare_dynamicum("charta_visus.quadri",
        CCLVI * M);
    si (!v->quadri)
    {
        redde FALSUM;
    }
    bona = ligamina_initiare(&v->ligamina, LIGAMINA, LIGAMINUM,
            ACTIONES)
        && tituli_schirmi_initiare(&v->tituli, piscina, v->quadri,
        fons);
    si (bona)
    {
        bona = imagines_schirmi_initiare(&v->imagines, pictrix);
        tituli_schirmi_ligare(&v->tituli, &v->imagines);
    }
    v->ligatus = bona;
    si (!bona)
    {
        charta_visum_solvere(v);
    }
    redde bona;
}

interior vacuum
_tesseram_solvere (
           ChartaVisus* v,
    ChartaVisusTessera* t)
{
    s32 k;

    per (k = ZEPHYRUM; t->parata && k < CHARTA_VISUS_SUBTILITATES; k++)
    {
        pictrix_texturam_solvere(v->pictrix, t->textura[k]);
    }
    memset(t, ZEPHYRUM, magnitudo(*t));
}

interior vacuum
_stratum_solvere (
    ChartaVisus* v,
            s32  s)
{
    s32 n = _tesserarum(s) * _tesserarum(s);
    s32 k;

    per (k = ZEPHYRUM; v->tesserae[s] && k < n; k++)
    {
        _tesseram_solvere(v, &v->tesserae[s][k]);
    }
}

vacuum
charta_visum_solvere (
    ChartaVisus* v)
{
    s32 k;

    si (!v->quadri)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < STRATORUM; k++)
    {
        _stratum_solvere(v, k);
    }
    per (k = ZEPHYRUM; k < CHARTA_VISUS_PLAGAE; k++)
    {
        si (v->viatoris[k])
        {
            pictrix_texturam_solvere(v->pictrix, v->viator[k]);
            v->viatoris[k] = FALSUM;
        }
    }
    si (v->imagines.pictrix)
    {
        per (k = ZEPHYRUM; k < CHARTA_VISUS_MONITA; k++)
        {
            titulum_schirmi_solvere(&v->tituli, &v->monita[k]);
        }
        imagines_schirmi_solvere(&v->imagines);
    }
    tituli_schirmi_destruere(&v->tituli);
    piscina_destruere(v->quadri);
    v->quadri   = NIHIL;
    v->ligatus  = FALSUM;
    v->patet    = FALSUM;
}

b32
charta_visum_restituere (
    ChartaVisus* v)
{
    s32 k;

    si (!v->ligatus || !v->pictrix)
    {
        redde VERUM;
    }
    per (k = ZEPHYRUM; k < STRATORUM; k++)
    {
        memset(v->tesserae[k], ZEPHYRUM, (memoriae_index)(
            _tesserarum(k) * _tesserarum(k))
            * magnitudo(ChartaVisusTessera));
    }
    memset(v->viatoris, ZEPHYRUM, magnitudo(v->viatoris));
    per (k = ZEPHYRUM; k < CHARTA_VISUS_MONITA; k++)
    {
        titulum_schirmi_oblivisci(&v->monita[k]);
    }
    si (!imagines_schirmi_restituere(&v->imagines))
    {
        charta_visum_solvere(v);
        redde FALSUM;
    }
    redde VERUM;
}

/* media quattuor vicinorum */
interior vacuum
_dimidiare (
    constans i8* fons,
            s32  n,
             i8* meta)
{
    s32 x;
    s32 y;
    s32 k;

    per (y = ZEPHYRUM; y < n / II; y++)
    {
        constans i8* a = fons + (memoriae_index)(y * II * n * IV);
        constans i8* b = a + (memoriae_index)(n * IV);
                 i8* m = meta + (memoriae_index)(y * (n / II) * IV);

        per (x = ZEPHYRUM; x < n / II; x++)
        {
            per (k = ZEPHYRUM; k < IV; k++)
            {
                m[k] = (i8)(((i32)a[k] + (i32)a[IV + k] + (i32)b[k]
                    + (i32)b[IV + k] + II) / IV);
            }
            a += VIII;
            b += VIII;
            m += IV;
        }
    }
}

/* imago in subtilitatibus tribus: diminuta sine vermiculis */
interior vacuum
_tesseram_ferre (
           ChartaVisus* v,
    ChartaVisusTessera* t,
        constans Imago* imago,
                   i32  aetas)
{
    /* i32: pixela machinae ad fines suos ordinata */
    f32  apparitio  = t->parata ? t->apparitio : 0.0f;
    s32  n          = CHARTA_TESSERA;
    i32* fons;
    s32  k;

    piscina_vacare(v->quadri);
    fons = (i32*)piscina_allocare(v->quadri, (memoriae_index)(n * n)
        * magnitudo(i32));
    si (!fons)
    {
        redde;
    }
    memcpy(fons, imago->pixela, (memoriae_index)(n * n)
        * magnitudo(i32));
    _tesseram_solvere(v, t);
    per (k = ZEPHYRUM; k < CHARTA_VISUS_SUBTILITATES; k++)
    {
        t->textura[k] = imagines_schirmi_imaginem(&v->imagines,
            "charta", (i32)n, (i32)n, fons);
        si (k + I < CHARTA_VISUS_SUBTILITATES)
        {
            /* in loco ipso: meta fontem numquam praecurrit */
            _dimidiare((constans i8*)fons, n, (i8*)fons);
            n /= II;
        }
    }
    t->parata     = VERUM;
    t->aetas      = aetas;
    t->apparitio  = apparitio;
}


/* ==================================================
 * Signum viatoris: cuspis in atramento rubro
 * ================================================== */

interior b32
_in_cuspide (
    f32 x,
    f32 y,
    f32 scala)
{
    hic_manens constans f32 P[IV][II] = {
        { 0.0f, -0.88f }, { 0.62f, 0.70f }, { 0.0f, 0.34f },
        { -0.62f, 0.70f }
    };
    b32 intus = FALSUM;
    s32 k;

    y = (y - 0.12f) / scala + 0.12f;
    x = x / scala;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        constans f32* a = P[k];
        constans f32* b = P[(k + I) % IV];

        si (   (a[I] > y) != (b[I] > y) && x < a[ZEPHYRUM] + (y - a[I])
            / (b[I] - a[I]) * (b[ZEPHYRUM] - a[ZEPHYRUM]))
        {
            intus = !intus;
        }
    }
    redde intus;
}

interior b32
_signum_parare (
    ChartaVisus* v,
            s32  plaga)
{
     f64 angulus = 6.283185307179586 * (f64)plaga
         / (f64)CHARTA_VISUS_PLAGAE;
     f32  c = (f32)cos(angulus);
     f32  s = (f32)sin(angulus);
     i32* pixela;
     s32  k;
     s32  j;

    si (v->viatoris[plaga])
    {
        redde VERUM;
    }
    pixela = (i32*)piscina_allocare(v->quadri, VIATORIS_LATUS
        * VIATORIS_LATUS * magnitudo(i32));
    si (!pixela)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < VIATORIS_LATUS * VIATORIS_LATUS; k++)
    {
        s32  ora    = ZEPHYRUM;
        s32  intus  = ZEPHYRUM;
         i8* p      = (i8*)&pixela[k];
        f32  u;

        per (j = ZEPHYRUM; j < XVI; j++)
        {
            f32 x = ((f32)(k % VIATORIS_LATUS) + ((f32)(j % IV) + 0.5f)
                * 0.25f) * 2.0f / (f32)VIATORIS_LATUS - 1.0f;
            f32 y = ((f32)(k / VIATORIS_LATUS) + ((f32)(j / IV) + 0.5f)
                * 0.25f) * 2.0f / (f32)VIATORIS_LATUS - 1.0f;
            f32 a = x * c + y * s;
            f32 b = y * c - x * s;

            ora    += _in_cuspide(a, b, 1.0f) ? I : ZEPHYRUM;
            intus  += _in_cuspide(a, b, 0.66f) ? I : ZEPHYRUM;
        }
        u            = (f32)intus / 16.0f;
        p[ZEPHYRUM]  = (i8)(48.0f + 128.0f * u);
        p[I]         = (i8)(30.0f + 12.0f * u);
        p[II]        = (i8)(20.0f + 8.0f * u);
        p[III]       = (i8)(ora * 255 / XVI);
    }
    v->viator[plaga] = imagines_schirmi_imaginem(&v->imagines,
        "viator", VIATORIS_LATUS, VIATORIS_LATUS, pixela);
    v->viatoris[plaga] = VERUM;
    redde VERUM;
}


/* ==================================================
 * Manus
 * ================================================== */

b32
charta_visum_aperire (
    ChartaVisus* v)
{
    si (!v->ligatus || v->patet)
    {
        redde FALSUM;
    }
    ligamina_liberare(&v->ligamina);
    ligamina_bullam_tacere(&v->ligamina, ACTIO_CLAUDE);
    ligamina_bullam_tacere(&v->ligamina, ACTIO_AD_ME);
    v->patet        = VERUM;
    v->trahitur     = FALSUM;
    v->ad_viatorem  = FALSUM;
    memset(v->digiti, ZEPHYRUM, magnitudo(v->digiti));
    redde VERUM;
}

vacuum
charta_visum_claudere (
    ChartaVisus* v)
{
    v->patet     = FALSUM;
    v->trahitur  = FALSUM;
    si (v->ligatus)
    {
        ligamina_liberare(&v->ligamina);
    }
}

/* magnitudo per @ratio, id quod in (x, y) est manet */
interior vacuum
_petere (
    ChartaVisus* v,
            f32  ratio,
            f32  x,
            f32  y)
{
    v->petita    = _in_finibus(v->petita * ratio, 1.0f,
        MAGNITUDO_MAXIMA);
    v->ancora_x = x;
    v->ancora_y = y;
}

/* medium digitorum tentorum et distantia eorum (0: unus). Redde:
 * numerum eorum */
interior i32
_digitos_metiri (
    constans ChartaVisus* v,
                     f32* x,
                     f32* y,
                     f32* longe)
{
    constans ChartaVisusDigitus* a = &v->digiti[ZEPHYRUM];
    constans ChartaVisusDigitus* b = &v->digiti[I];
                            f32  dx;
                            f32  dy;

    *longe = 0.0f;
    si (!a->tentus || !b->tentus)
    {
        a   = a->tentus ? a : b;
        *x  = a->x;
        *y  = a->y;
        redde a->tentus ? I : ZEPHYRUM;
    }
    dx      = a->x - b->x;
    dy      = a->y - b->y;
    *x      = (a->x + b->x) * 0.5f;
    *y      = (a->y + b->y) * 0.5f;
    *longe  = (f32)sqrt((f64)(dx * dx + dy * dy));
    redde II;
}

/* quod sub digitis erat sub eis manet, statim: magnitudo digitos sine
 * mora sequitur */
interior vacuum
_digitum_movere (
           ChartaVisus* v,
    ChartaVisusDigitus* d,
                   f32  x,
                   f32  y)
{
    f32 ante_x;
    f32 ante_y;
    f32 ante_longe;
    f32 post_x;
    f32 post_y;
    f32 post_longe;
    f32 u;
    f32 w;

    (vacuum)_digitos_metiri(v, &ante_x, &ante_y, &ante_longe);
    d->x = x;
    d->y = y;
    (vacuum)_digitos_metiri(v, &post_x, &post_y, &post_longe);
    si (v->altitudo == ZEPHYRUM)
    {
        redde;
    }
    u = v->medium_x + (ante_x - (f32)v->latitudo * 0.5f) / _latus(v);
    w = v->medium_y + (ante_y - (f32)v->altitudo * 0.5f) / _latus(v);
    si (ante_longe > 1.0f && post_longe > 1.0f)
    {
        v->scala   = _in_finibus(v->scala * post_longe / ante_longe,
            1.0f, MAGNITUDO_MAXIMA);
        v->petita  = v->scala;
    }
    v->medium_x = u - (post_x - (f32)v->latitudo * 0.5f) / _latus(v);
    v->medium_y = w - (post_y - (f32)v->altitudo * 0.5f) / _latus(v);
}

interior vacuum
_digitum_accipere (
         ChartaVisus* v,
    constans Eventus* e)
{
    s32 indicator  = e->datum.mus.indicator;
    f32 x          = (f32)e->datum.mus.x;
    f32 y          = (f32)e->datum.mus.y;
    s32 k;

    per (k = ZEPHYRUM; k < CHARTA_VISUS_DIGITI; k++)
    {
        ChartaVisusDigitus* d = &v->digiti[k];

        si (e->genus == EVENTUS_MUS_DEPRESSUS && !d->tentus)
        {
            d->tentus         = VERUM;
            d->indicator      = indicator;
            d->x              = x;
            d->y              = y;
            v->per_digitum    = VERUM;
            v->per_moderamen  = FALSUM;
            v->ad_viatorem    = FALSUM;
            redde;
        }
        si (   e->genus != EVENTUS_MUS_DEPRESSUS && d->tentus
            && d->indicator == indicator)
        {
            _digitum_movere(v, d, x, y);
            d->tentus = e->genus == EVENTUS_MUS_MOTUS;
            redde;
        }
    }
}

vacuum
charta_visus_eventum (
         ChartaVisus* v,
    constans Eventus* e)
{
    si (!v->patet)
    {
        redde;
    }
    si (   (e->genus == EVENTUS_MUS_DEPRESSUS
            || e->genus == EVENTUS_MUS_MOTUS
            || e->genus == EVENTUS_MUS_LIBERATUS)
        && e->datum.mus.indicator_genus == EVENTUS_INDICATOR_TACTUS)
    {
        _digitum_accipere(v, e);
        redde;
    }
    (vacuum)ligamina_eventum_accipere(&v->ligamina, e);
    commutatio (e->genus)
    {
        casus EVENTUS_CLAVIS_DEPRESSUS:
            v->per_moderamen  = FALSUM;
            v->per_digitum    = FALSUM;
            frange;
        casus EVENTUS_DEFOCUS:
            memset(v->digiti, ZEPHYRUM, magnitudo(v->digiti));
            v->trahitur = FALSUM;
            frange;
        casus EVENTUS_MUS_DEPRESSUS:
            si (e->datum.mus.botton == MUS_SINISTER)
            {
                v->per_moderamen  = FALSUM;
                v->ad_viatorem    = FALSUM;
                v->trahitur       = VERUM;
                v->mus_x          = e->datum.mus.x;
                v->mus_y          = e->datum.mus.y;
            }
            frange;
        casus EVENTUS_MUS_LIBERATUS:
            si (e->datum.mus.botton == MUS_SINISTER)
            {
                v->trahitur = FALSUM;
            }
            frange;
        casus EVENTUS_MUS_MOTUS:
            si (v->trahitur && v->altitudo > ZEPHYRUM)
            {
                v->medium_x -= (f32)(e->datum.mus.x - v->mus_x)
                    / _latus(v);
                v->medium_y -= (f32)(e->datum.mus.y - v->mus_y)
                    / _latus(v);
                v->mus_x = e->datum.mus.x;
                v->mus_y = e->datum.mus.y;
            }
            frange;
        casus EVENTUS_MUS_ROTULA:
            v->per_moderamen  = FALSUM;
            v->ad_viatorem    = FALSUM;
            _petere(v, (f32)exp((f64)_in_finibus((f32)
                e->datum.rotula.dy / (e->datum.rotula.genus
                    == EVENTUS_ROTULA_PRAECISA ? ROTULAE_PRAECISAE
                    : ROTULAE_GRADUS), -3.0f, 3.0f)
                * 0.22), (f32)e->datum.rotula.x,
                (f32)e->datum.rotula.y);
            frange;
        ordinarius:
            frange;
    }
}

vacuum
charta_visus_notitia (
                   ChartaVisus* v,
     constans ModeramenNotitia* notitia)
{
    si (!v->patet)
    {
        redde;
    }
    si (   notitia->genus == MODERAMEN_NOTITIA_MUTATA
        && (notitia->lectio.bullae != ZEPHYRUM
            || notitia->lectio.sinister_x != ZEPHYRUM
            || notitia->lectio.sinister_y != ZEPHYRUM))
    {
        v->per_moderamen = VERUM;
    }
    ligamina_notitiam_accipere(&v->ligamina, notitia);
}

vacuum
charta_visum_viatoris_ponere (
    ChartaVisus* v,
            f32  x,
            f32  z,
            f32  gyrus)
{
    v->notus     = VERUM;
    v->viator_x  = x;
    v->viator_z  = z;
    v->gyrus     = gyrus;
}


/* ==================================================
 * Agere
 * ================================================== */

/* charta visum numquam relinquit; minor quam meta media stat */
interior vacuum
_medium_tenere (
    ChartaVisus* v)
{
    f32 l = _latus(v);
    f32 x = (f32)v->latitudo * 0.5f / l - 0.02f;
    f32 y = (f32)v->altitudo * 0.5f / l - 0.02f;

    v->medium_x  = x >= 0.5f ? 0.5f : _in_finibus(v->medium_x, x,
        1.0f - x);
    v->medium_y  = y >= 0.5f ? 0.5f : _in_finibus(v->medium_y, y,
        1.0f - y);
}

interior vacuum
_moderari (
    ChartaVisus* v,
     ChartaViva* viva,
            f32  dt)
{
    ModeramenIntentum b = ligamina_baculus(&v->ligamina);
    f32 dextrorsum = ligamina_axis(&v->ligamina, ACTIO_SINISTRORSUM,
        ACTIO_DEXTRORSUM, b.dextrorsum);
    f32 sursum     = ligamina_axis(&v->ligamina, ACTIO_DEORSUM,
        ACTIO_SURSUM, b.sursum);
    f32 magis      = ligamina_axis(&v->ligamina, ACTIO_LONGIUS,
        ACTIO_PROPIUS, 0.0f);
    f32 l          = _latus(v);
    f32 u;
    f32 w;

    si (ligamina_ictum(&v->ligamina, ACTIO_CLAUDE))
    {
        charta_visum_claudere(v);
        redde;
    }
    si (dextrorsum != 0.0f || sursum != 0.0f)
    {
        /* semper eadem pars metae per secundam */
        f32 passus = (f32)v->altitudo * 0.9f * dt / l;

        v->medium_x     += dextrorsum * passus;
        v->medium_y     -= sursum * passus;
        v->ad_viatorem  = FALSUM;
    }
    si (magis != 0.0f)
    {
        v->ad_viatorem = v->ad_viatorem || (magis > 0.0f
            && v->scala < MAGNITUDO_TOTIUS);
        _petere(v, (f32)exp((f64)(magis * dt) * 1.6),
            (f32)v->latitudo * 0.5f, (f32)v->altitudo * 0.5f);
    }
    si (ligamina_ictum(&v->ligamina, ACTIO_AD_ME))
    {
        v->ad_viatorem = VERUM;
        si (v->petita < 3.0f)
        {
            _petere(v, 3.0f / v->petita, (f32)v->latitudo * 0.5f,
                (f32)v->altitudo * 0.5f);
        }
    }
    si (   v->ad_viatorem && v->notus && charta_vivae_locus(viva,
        v->viator_x, v->viator_z, &u, &w))
    {
        f32 t = 1.0f - (f32)exp(-(f64)dt * 7.0);

        v->medium_x += (u - v->medium_x) * t;
        v->medium_y += (w - v->medium_y) * t;
    }
}

/* magnitudo ad petitam tendit; quod sub ancora est manet */
interior vacuum
_magnitudinem_movere (
    ChartaVisus* v,
            f32  dt)
{
    f32 a_x = v->ancora_x - (f32)v->latitudo * 0.5f;
    f32 a_y = v->ancora_y - (f32)v->altitudo * 0.5f;
    f32 ante;
    f32 post;

    si (v->scala == v->petita)
    {
        redde;
    }
    ante           = _latus(v);
    v->scala  += (v->petita - v->scala)
        * (1.0f - (f32)exp(-(f64)dt * 14.0));
    si (fabs((f64)(v->scala / v->petita - 1.0f)) < 0.0015)
    {
        v->scala = v->petita;
    }
    post         = _latus(v);
    v->medium_x  += a_x / ante - a_x / post;
    v->medium_y  += a_y / ante - a_y / post;
}

/* tesserae strati quae in meta sunt, margine @margo auctae */
interior vacuum
_visibiles (
    constans ChartaVisus* v,
                     s32  s,
                     s32  margo,
                     s32* fines)
{
    f32 l = _latus(v);
    f32 n = (f32)_tesserarum(s);
    f32 x = (f32)v->latitudo * 0.5f / l;
    f32 y = (f32)v->altitudo * 0.5f / l;
    s32 k;

    fines[ZEPHYRUM]  = (s32)floor((f64)((v->medium_x - x) * n)) - margo;
    fines[I]         = (s32)floor((f64)((v->medium_y - y) * n)) - margo;
    fines[II]        = (s32)ceil((f64)((v->medium_x + x) * n)) + margo;
    fines[III]       = (s32)ceil((f64)((v->medium_y + y) * n)) + margo;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        fines[k] = fines[k] < ZEPHYRUM ? ZEPHYRUM : fines[k]
            > _tesserarum(s) ? _tesserarum(s) : fines[k];
    }
}

/* tesserae paratae in machinam, paucae; dimissae solvuntur */
interior vacuum
_tesseras_curare (
            ChartaVisus* v,
    constans ChartaViva* viva,
                    f32  dt)
{
    s32 onus = ONERIS_TESSERAE;
    s32 s;

    si (!v->pictrix)
    {
        redde;
    }

    per (s = v->propinqua ? I : ZEPHYRUM; s >= ZEPHYRUM; s--)
    {
        s32 n = _tesserarum(s);
        s32 f[IV];
        s32 k;

        _visibiles(v, s, ZEPHYRUM, f);
        per (k = ZEPHYRUM; k < n * n; k++)
        {
            ChartaVisusTessera* t      = &v->tesserae[s][k];
                           i32  aetas  = ZEPHYRUM;
                constans Imago* imago = charta_vivae_tessera(viva, s,
                    k % n, k / n, &aetas);

            si (t->parata)
            {
                t->apparitio = _in_finibus(t->apparitio + dt
                    / APPARITIONIS_SECUNDAE, 0.0f, 1.0f);
            }
            si (!imago)
            {
                _tesseram_solvere(v, t);
                perge;
            }
            si (   onus > ZEPHYRUM && (!t->parata || t->aetas != aetas)
                && k % n >= f[ZEPHYRUM] && k % n < f[II]
                && k / n >= f[I] && k / n < f[III])
            {
                _tesseram_ferre(v, t, imago, aetas);
                onus--;
            }
        }
    }
}

b32
charta_visum_agere (
    ChartaVisus* v,
     ChartaViva* viva,
            s64  ms)
{
    f32 dt = _in_finibus((f32)ms / 1000.0f, 0.0f, 0.1f);

    si (!v->patet && v->apertio <= 0.0f)
    {
        redde FALSUM;
    }
    v->tempus += ms;
    si (v->patet && v->altitudo > ZEPHYRUM)
    {
        _moderari(v, viva, dt);
    }
    v->apertio = _in_finibus(v->apertio + (v->patet ? dt : -dt)
        / APERTIONIS_SECUNDAE, 0.0f, 1.0f);
    si (!v->patet)
    {
        charta_vivam_aperire(viva, FALSUM, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM,
            ZEPHYRUM);
        si (v->apertio <= 0.0f)
        {
            _stratum_solvere(v, I);
            v->propinqua     = FALSUM;
            v->propinquitas  = 0.0f;
        }
        redde VERUM;
    }
    si (v->altitudo > ZEPHYRUM)
    {
        s32 f[IV];
        f32 u;
        f32 w;

        _magnitudinem_movere(v, dt);
        _medium_tenere(v);
        v->propinqua     = v->scala > (v->propinqua ? PROPIUS_USQUE
            : PROPIUS_AB);
        v->propinquitas  = _in_finibus(v->propinquitas + (v->propinqua
            ? dt : -dt) / APPARITIONIS_SECUNDAE, 0.0f, 1.0f);
        memset(f, ZEPHYRUM, magnitudo(f));
        si (v->propinqua)
        {
            _visibiles(v, I, ZEPHYRUM, f);
        }
        alioquin si (v->notus && charta_vivae_locus(viva, v->viator_x,
                     v->viator_z, &u, &w))
        {
            /* quod plerumque proximum spectabitur: circa viatorem */
            f[ZEPHYRUM]  = (s32)(u * (f32)_tesserarum(I)) - PRAEVISA_X;
            f[I]         = (s32)(w * (f32)_tesserarum(I)) - PRAEVISA_Y;
            f[II]        = f[ZEPHYRUM] + II * PRAEVISA_X + I;
            f[III]       = f[I] + II * PRAEVISA_Y + I;
        }
        charta_vivam_aperire(viva, VERUM, f[ZEPHYRUM], f[I], f[II],
            f[III]);
        _tesseras_curare(v, viva, dt);
    }
    redde VERUM;
}


/* ==================================================
 * Pingere
 * ================================================== */

interior vacuum
_colorem (
    f32* c,
    f32  r,
    f32  g,
    f32  b,
    f32  a)
{
    c[ZEPHYRUM]  = r;
    c[I]         = g;
    c[II]        = b;
    c[III]       = a;
}

/* tesserae ad pixela integra: nec hiatus nec bis tectum */
interior vacuum
_stratum_pingere (
    ChartaVisus* v,
            s32  s,
            f32  vis)
{
    f32 l   = _latus(v);
    s32 n   = _tesserarum(s);
    f32 x0  = (f32)v->latitudo * 0.5f - v->medium_x * l;
    f32 y0  = (f32)v->altitudo * 0.5f - v->medium_y * l;
    f32 d   = l / (f32)n;
    s32 m   = ZEPHYRUM;
    s32 f[IV];
    s32 x;
    s32 y;

    dum (   m + I < CHARTA_VISUS_SUBTILITATES
         && (f32)(CHARTA_TESSERA >> m) > d * 1.8f)
    {
        m++;
    }
    _visibiles(v, s, ZEPHYRUM, f);
    per (y = f[I]; y < f[III]; y++)
    {
        per (x = f[ZEPHYRUM]; x < f[II]; x++)
        {
            constans ChartaVisusTessera* t = &v->tesserae[s][y * n + x];
                                    f32  a = (f32)floor((f64)(x0
                                        + (f32)x * d) + 0.5);
                                    f32 b = (f32)floor((f64)(y0
                                        + (f32)y * d) + 0.5);
                                    f32 c[IV];

            si (!t->parata)
            {
                perge;
            }
            _colorem(c, 1.0f, 1.0f, 1.0f, vis * t->apparitio);
            imagines_schirmi_rectangulum(&v->imagines, t->textura[m], a,
                b, (f32)floor((f64)(x0 + (f32)(x + I) * d) + 0.5) - a,
                (f32)floor((f64)(y0 + (f32)(y + I) * d) + 0.5) - b, c,
                FALSUM);
        }
    }
}

interior vacuum
_viatorem_pingere (
             ChartaVisus* v,
     constans ChartaViva* viva,
                     f32  vis)
{
    f32 l      = _latus(v);
    f32 g      = v->gyrus / 360.0f * (f32)CHARTA_VISUS_PLAGAE + 0.5f;
    s32 plaga  = (s32)floor((f64)g) % CHARTA_VISUS_PLAGAE;
    /* lente spirat, ut oculus eum inveniat */
    f32 a     = (f32)v->altitudo * (0.040f + 0.004f
        * (f32)sin((f64)v->tempus * 0.004));
    f32 c[IV];
    f32 u;
    f32 w;

    plaga = plaga < ZEPHYRUM ? plaga + CHARTA_VISUS_PLAGAE : plaga;
    si (   !v->notus
        || !charta_vivae_locus(viva, v->viator_x, v->viator_z, &u, &w)
        || !_signum_parare(v, plaga))
    {
        redde;
    }
    _colorem(c, 1.0f, 1.0f, 1.0f, vis);
    imagines_schirmi_rectangulum(&v->imagines, v->viator[plaga],
        (f32)v->latitudo * 0.5f + (u - v->medium_x) * l - a * 0.5f,
        (f32)v->altitudo * 0.5f + (w - v->medium_y) * l - a * 0.5f, a,
        a,
        c, FALSUM);
}

interior vacuum
_monitum_pingere (
           ChartaVisus* v,
                   s32  index,
    constans character* textus,
                   f32  y,
                   f32  vis)
{
    TitulusSchirmi* t = &v->monita[index];
               f32  c[IV];
               f32  scala;

    si (!titulum_schirmi_parare(&v->tituli, t, textus, v->altitudo
        / XXXVI))
    {
        redde;
    }
    scala = (f32)t->latitudo > 0.94f * (f32)v->latitudo
        ? 0.94f * (f32)v->latitudo / (f32)t->latitudo : 1.0f;
    titulum_schirmi_taenia(&v->tituli, t, (f32)v->latitudo * 0.5f, y,
        scala, 0.62f * vis);
    _colorem(c, 1.0f, 0.95f, 0.82f, vis);
    titulum_schirmi_pingere(&v->tituli, t, (f32)v->latitudo * 0.5f, y,
        scala, c);
}

vacuum
charta_visum_pingere (
             ChartaVisus* v,
     constans ChartaViva* viva,
                     i32  latitudo,
                     i32  altitudo)
{
    ChartaVivaNumeri numeri;
                 f32 vis = v->apertio * v->apertio * (3.0f - 2.0f
                     * v->apertio);
                 f32 l;
                 f32 c[IV];

    v->latitudo = latitudo;
    v->altitudo = altitudo;
    si (   !v->pictrix || !v->ligatus || v->apertio <= 0.0f
        || altitudo < LXIV)
    {
        redde;
    }
    _medium_tenere(v);
    piscina_vacare(v->quadri);
    si (!imagines_schirmi_incipere(&v->imagines, latitudo, altitudo))
    {
        redde;
    }
    pictrix_visum_ponere(v->pictrix, ZEPHYRUM, ZEPHYRUM, latitudo,
        altitudo);
    _colorem(c, 0.03f, 0.025f, 0.02f, 0.62f * vis);
    imagines_schirmi_rectangulum(&v->imagines, v->imagines.alba, 0.0f,
        0.0f, (f32)latitudo, (f32)altitudo, c, FALSUM);
    l = _latus(v);
    _colorem(c, 0.90f, 0.84f, 0.70f, vis);
    imagines_schirmi_rectangulum(&v->imagines, v->imagines.alba,
        (f32)latitudo * 0.5f - v->medium_x * l,
        (f32)altitudo * 0.5f - v->medium_y * l, l, l, c, FALSUM);
    _stratum_pingere(v, ZEPHYRUM, vis);
    si (v->propinquitas > 0.0f)
    {
        _stratum_pingere(v, I, vis * v->propinquitas);
    }
    _viatorem_pingere(v, viva, vis);
    memset(&numeri, ZEPHYRUM, magnitudo(numeri));
    si (viva)
    {
        charta_vivae_numeri(viva, &numeri);
    }
    si (!numeri.parata)
    {
        _monitum_pingere(v, II, "Unrolling the map...",
            (f32)altitudo * 0.5f, vis);
    }
    si (v->per_digitum)
    {
        _monitum_pingere(v, III, "One finger  move      Two fingers"
            "  closer, farther", (f32)altitudo * 0.935f, vis);
    }
    alioquin si (v->per_moderamen)
    {
        _monitum_pingere(v, ZEPHYRUM, "Stick  move      RT LT  closer,"
            " farther      A  find me      B  close",
            (f32)altitudo * 0.965f, vis);
    }
    alioquin
    {
        _monitum_pingere(v, I, "Drag or WASD  move      Wheel or"
            " + -  closer, farther      Space  find me      M  close",
            (f32)altitudo * 0.965f, vis);
    }
}
