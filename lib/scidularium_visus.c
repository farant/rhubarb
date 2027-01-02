/* scidularium_visus.c - vide scidularium_visus.h */

#include "scidularium_visus.h"
#include "filum.h"
#include "iter_directoria.h"
#include "scidularium_materia.h"
#include "scidularium_opera.h"
#include "typarium.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define VIA_LATINAE          "linguae/latina/latina.ttf"
#define PICTURARUM_SEDES     "scidulae/"
#define MENSARUM_SEDES       "mensae"
#define CHARTARUM_SEDES      "chartae"   /* intra tabulas */
#define CHARTAE_FINIS        ".png"
#define MENSAE_FINIS         "-color.png"
#define MENSAE_MIXTAE        "-mixta"
#define MENSA_PRIMA          "nux"     /* initio, si adest */
#define MENSAE_TITULUS       LXIV
#define LATUS_LIBRI          640u     /* textura in loculo */
#define LATUS_PROPE          1024u    /* textura ante oculum */
#define LATUS_ABSENTIS       80.0f
#define OPERA_SIMUL          VI       /* dum libri parantur */
#define PI                   3.14159265f
#define PROPE_ALTITUDO       0.84f    /* scidulae in schirmo */
#define PROPE_LATITUDO       0.86f
#define ITERATIO_PRIMA       0.34f
#define ITERATIO             0.13f
#define LIMEN_TRACTUS        0.012f   /* partes altitudinis fenestrae */
#define TYPARII_ALTITUDO_HIC 1024     /* celerius quam ordinaria */
#define ROTAE_MORA           0.25f    /* secundae ante novum typarium */
#define GYRUS_CLAUSI         (-0.42f) /* ut dorsum appareat */
#define GYRI_AMPLITUDO       1.30f

hic_manens constans Ligamen LIGAMINA[] = {
    { SCIDULARII_ACTIO_AGE, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { SCIDULARII_ACTIO_AGE, LIGAMEN_CLAVIS, CLAVIS_REDITUS },
    { SCIDULARII_ACTIO_AGE, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { SCIDULARII_ACTIO_RETRO, LIGAMEN_CLAVIS, CLAVIS_EFFUGIUM },
    { SCIDULARII_ACTIO_RETRO, LIGAMEN_BULLA, MODERAMEN_BULLA_DEXTRA },
    { SCIDULARII_ACTIO_VERTE, LIGAMEN_RUNA, 'f' },
    { SCIDULARII_ACTIO_VERTE, LIGAMEN_BULLA, MODERAMEN_BULLA_SINISTRA },
    { SCIDULARII_ACTIO_VARIA, LIGAMEN_RUNA, 'v' },
    { SCIDULARII_ACTIO_VARIA, LIGAMEN_BULLA, MODERAMEN_BULLA_SUPERA },
    { SCIDULARII_ACTIO_PRIOR, LIGAMEN_CLAVIS, CLAVIS_PAGINA_SURSUM },
    { SCIDULARII_ACTIO_PRIOR, LIGAMEN_RUNA, 'a' },
    { SCIDULARII_ACTIO_PRIOR, LIGAMEN_BULLA,
        MODERAMEN_BULLA_UMERUS_SINISTER },
    { SCIDULARII_ACTIO_PROXIMA, LIGAMEN_CLAVIS, CLAVIS_PAGINA_DEORSUM },
    { SCIDULARII_ACTIO_PROXIMA, LIGAMEN_RUNA, 'd' },
    { SCIDULARII_ACTIO_PROXIMA, LIGAMEN_BULLA,
        MODERAMEN_BULLA_UMERUS_DEXTER },
    { SCIDULARII_ACTIO_LIBER, LIGAMEN_CLAVIS, CLAVIS_TABULA },
    { SCIDULARII_ACTIO_LIBER, LIGAMEN_BULLA, MODERAMEN_BULLA_SELECTIO },
    { SCIDULARII_ACTIO_LIBER, LIGAMEN_BULLA, MODERAMEN_BULLA_INITIUM },
    { SCIDULARII_ACTIO_SURSUM, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { SCIDULARII_ACTIO_SURSUM, LIGAMEN_BULLA,
        MODERAMEN_BULLA_CRUX_SURSUM },
    { SCIDULARII_ACTIO_DEORSUM, LIGAMEN_CLAVIS, CLAVIS_DEORSUM },
    { SCIDULARII_ACTIO_DEORSUM, LIGAMEN_BULLA,
        MODERAMEN_BULLA_CRUX_DEORSUM },
    { SCIDULARII_ACTIO_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { SCIDULARII_ACTIO_SINISTRORSUM, LIGAMEN_BULLA,
        MODERAMEN_BULLA_CRUX_SINISTRA },
    { SCIDULARII_ACTIO_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { SCIDULARII_ACTIO_DEXTRORSUM, LIGAMEN_BULLA,
        MODERAMEN_BULLA_CRUX_DEXTRA },
    { SCIDULARII_ACTIO_RELEGE, LIGAMEN_RUNA, 'r' },
    { SCIDULARII_ACTIO_MENSA, LIGAMEN_RUNA, 't' },
    { SCIDULARII_ACTIO_MENSA, LIGAMEN_BULLA,
        MODERAMEN_BULLA_BACULUS_DEXTER },
    { SCIDULARII_ACTIO_CHARTA, LIGAMEN_RUNA, 'p' },
    { SCIDULARII_ACTIO_CHARTA, LIGAMEN_BULLA,
      MODERAMEN_BULLA_BACULUS_SINISTER },
    { SCIDULARII_ACTIO_ROTA, LIGAMEN_RUNA, '1' },
    { SCIDULARII_ACTIO_ROTA + I, LIGAMEN_RUNA, '2' },
    { SCIDULARII_ACTIO_ROTA + II, LIGAMEN_RUNA, '3' },
    { SCIDULARII_ACTIO_ROTA + III, LIGAMEN_RUNA, '4' },
    { SCIDULARII_ACTIO_ROTA + IV, LIGAMEN_RUNA, '5' },
    { SCIDULARII_ACTIO_ROTA + V, LIGAMEN_RUNA, '6' },
    { SCIDULARII_ACTIO_ROTA + VI, LIGAMEN_RUNA, '7' },
    { SCIDULARII_ACTIO_ROTA + VII, LIGAMEN_RUNA, '8' },
    { SCIDULARII_ACTIO_ROTAS_REDDE, LIGAMEN_RUNA, '0' },
    { SCIDULARII_ACTIO_EXI, LIGAMEN_RUNA, 'q' }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

/* chartae et pelliculae: strepitus breves. Campi ordine sonitus.h:
 * forma, impetus, mora, ictus, remissio, frequentia, clivus,
 * acceleratio, vibratus, celeritas, saltus, tempus, officium, clivus,
 * gravia, acuta, gradus, retentio, amplitudo, varietas */
constans ScidulariumSonusForma
    SCIDULARII_SONORUM_FORMAE[SCIDULARII_SONI] = {
    { "folium_surgit", 0.34f, { 4.0f, 0.05f, 0.06f, 0.0f, 0.22f,
        5200.0f, 1.2f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        900.0f, 6800.0f, 0.0f, 0.0f, 0.5f, 0.25f } },
    { "folium_cadit", 0.42f, { 4.0f, 0.004f, 0.02f, 0.5f, 0.11f,
        2600.0f, -3.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        160.0f, 3600.0f, 0.0f, 0.0f, 0.6f, 0.25f } },
    { "tegumentum", 0.60f, { 4.0f, 0.003f, 0.03f, 0.6f, 0.16f, 900.0f,
        -3.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 60.0f,
        1300.0f, 0.0f, 0.0f, 0.8f, 0.15f } },
    { "scidula_extrahitur", 0.30f, { 4.0f, 0.03f, 0.05f, 0.0f, 0.10f,
        6800.0f, 2.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        1800.0f, 9000.0f, 0.0f, 0.0f, 0.5f, 0.2f } },
    { "scidula_conditur", 0.30f, { 4.0f, 0.02f, 0.05f, 0.0f, 0.08f,
        6200.0f, -2.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        1400.0f, 8000.0f, 0.0f, 0.0f, 0.5f, 0.2f } },
    { "scidula_vertitur", 0.26f, { 4.0f, 0.02f, 0.02f, 0.3f, 0.06f,
        4200.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        1100.0f, 7000.0f, 0.0f, 0.0f, 0.5f, 0.2f } }
};

hic_manens constans character* constans
    TEXTUS_MONITORUM[II][SCIDULARII_MONITA] = { {
    "Click to open      V  other cover      F  solid or outlined gold"
        "      T  other table      Tab  other binder",
    "A  open      Y  other cover      X  solid or outlined gold      "
        "Menu  other binder",
    "Drag a page or roll the wheel      Click a card      "
        "V  other picture      P  other paper      Tab  other binder",
    "LB, RB  turn      A  take a card      Y  other picture      "
        "Menu  other binder",
    "Click the card to turn it over      V  other picture      "
        "Click beside it to put it back",
    "A  turn over      Stick  tilt      Y  other picture      "
        "B  put back"
}, {
    "Click to open      Tab  other binder      V  other cover      "
        "T  other table      Esc  back to the game",
    "A  open      Menu  other binder      Y  other cover      "
        "B  back to the game",
    "Drag a page or roll the wheel      Click a card      "
        "Tab  other binder      Esc  close",
    "LB, RB  turn      A  take a card      Menu  other binder      "
        "B  close",
    "Click the card to turn it over      "
        "Click beside it to put it back",
    "A  turn over      Stick  tilt      B  put back"
} };

hic_manens constans f32 ROTARUM_INITIA[SCIDULARII_ROTAE] = {
    0.0f, 1.0f, 3.0f, 1.0f
};
hic_manens constans f32 ROTARUM_GRADUS[SCIDULARII_ROTAE] = {
    0.05f, 0.5f, 0.5f, 0.25f
};
hic_manens constans f32 ROTARUM_FINES[SCIDULARII_ROTAE][II] = {
    { -0.45f, 0.45f }, { 0.0f, 20.0f }, { 1.0f, 12.0f }, { 0.0f, 4.0f }
};


interior vacuum
_texturam_solvere (
            ScidulariumVisus* v,
              PictrixTextura* t)
{
    si (t->ansa != ZEPHYRUM)
    {
        pictrix_texturam_solvere(v->pictrix, *t);
    }
    t->ansa = ZEPHYRUM;
}

/* octeti plagulae ex bibliotheca in officinam; mensura 0: deest */
interior chorda
_plagulam_legere (
      ScidulariumVisus* v,
    constans character* via)
{
    character relativa[SCIDULARII_VIA + LXIV];
    character tota[BIBLIOTHECA_RERUM_VIA_MAXIMA];
       chorda nulla;

    nulla.datum    = NIHIL;
    nulla.mensura  = ZEPHYRUM;
    sprintf(relativa, PICTURARUM_SEDES "%s", via);
    si (   !via[ZEPHYRUM] || !bibliotheca_rerum_invenire(v->bibliotheca,
        BIBLIOTHECA_RERUM_COMMUNIA, relativa, NIHIL, tota,
        (i32)magnitudo(tota)))
    {
        redde nulla;
    }
    redde filum_legere_totum(tota, v->officina);
}

interior PictrixTextura
_texturam_mittere (
      ScidulariumVisus* v,
                   i32  latitudo,
                   i32  altitudo,
                    i8* pixela)
{
    redde pictrix_texturam_creare(v->pictrix, "scidula",
        latitudo, altitudo, PICTRIX_TEXTURA_RGBA8_SRGB, VERUM,
        (constans i32*)(constans vacuum*)pixela);
}

interior i8*
_pixela_parare (
    ScidulariumVisus* v,
                 i32  latitudo,
                 i32  altitudo)
{
    redde (i8*)piscina_conari_allocare(v->officina,
        (memoriae_index)latitudo * altitudo * IV);
}

/* quae pictura in loculo ante sit, quae post eam */
interior vacuum
_locum_ordinare (
    ScidulariumVisusLiber* s,
                      i32  locus)
{
    constans Scidula* scidula = scidularium_scidula(&s->index, locus);
                 i32  n       = scidula ? scidula->picturarum
                     : ZEPHYRUM;
                 i32 a       = s->ante[locus];

    s->pictus.frontes[locus]           = s->frontes[locus][a];
    s->pictus.posteriores[locus].ansa  = ZEPHYRUM;
    s->pictus.laminae[locus]           = scidula && scidula->lamina;
    si (n > I)
    {
        s->pictus.posteriores[locus] = s->frontes[locus][(a + I) % n];
    }
}


/* ==================================================
 * Opera in filis (scidularium_opera.h)
 * ================================================== */

/* scidula tota ex pictura iam aptata (NIHIL: deest). @lux: color in
 * lucem vertitur (in scaena); FALSUM: ut in plagula est, pro
 * imaginibus schirmi */
interior PictrixTextura
_frontem_facere (
         ScidulariumVisus* v,
    ScidulariumVisusLiber* s,
         constans Scidula* scidula,
           constans Imago* pictura,
                      i32  latus,
                      b32  lux)
{
    PictrixTextura  t;
                i8* pixela;

    piscina_vacare(v->officina);
    t.ansa = ZEPHYRUM;
    pixela = _pixela_parare(v, latus, latus * III / II);
    si (!pixela)
    {
        redde t;
    }
    /* littera deficiens scidulam non tollit: pictura manet */
    (vacuum)scidulae_frontem_componere(&s->typi, &s->index, scidula,
        pictura, latus, pixela, v->officina);
    redde lux ? _texturam_mittere(v, latus, latus * III / II, pixela)
        : pictrix_texturam_creare(v->pictrix, "scidula plana", latus,
            latus * III / II, PICTRIX_TEXTURA_RGBA8, VERUM,
            (constans i32*)(constans vacuum*)pixela);
}

interior vacuum
_vacuam_facere (
         ScidulariumVisus* v,
    ScidulariumVisusLiber* s,
                      i32  locus,
           constans Imago* umbra)
{
    i8* pixela;

    piscina_vacare(v->officina);
    pixela = _pixela_parare(v, LATUS_LIBRI, LATUS_LIBRI * III / II);
    si (   pixela && scidulae_vacuam_componere(&s->index, umbra,
        LATUS_LIBRI, pixela, v->officina))
    {
        _texturam_solvere(v, &s->pictus.vacuae[locus]);
        s->pictus.vacuae[locus] = _texturam_mittere(v, LATUS_LIBRI,
            LATUS_LIBRI * III / II, pixela);
    }
}

interior vacuum
_mensam_accipere (
                  ScidulariumVisus* v,
                constans character* titulus,
       constans ScidulariumFructus* f)
{
    ScidulariumMateria m;
                   i32 k = (i32)strlen(titulus);

    si (!f)
    {
        fprintf(stderr, "scidularium: table %s: the pictures must be "
            "readable PNG files of one size\n", titulus);
        redde;
    }
    si (strcmp(titulus, MENSA_PRIMA) == ZEPHYRUM)
    {
        v->mensa_prima = v->pictura.mensarum;
    }
    m.color     = f->imago;
    m.normales  = f->normales;
    (vacuum)scidularium_mensam_addere(&v->pictura, &m,
        k > (i32)strlen(MENSAE_MIXTAE) && strcmp(titulus + k
        - strlen(MENSAE_MIXTAE), MENSAE_MIXTAE) == ZEPHYRUM);
}

interior vacuum
_typarium_eligere (
    ScidulariumVisusLiber* s,
                      i32  k)
{
    s->typarium              = k;
    s->pictus.typarium       = s->typaria[k];
    s->pictus.typarii_ratio  = s->rationes[k];
}

interior vacuum
_typarium_accipere (
                     ScidulariumVisus* v,
       constans ScidulariumOpusMissum* m,
          constans ScidulariumFructus* f)
{
    ScidulariumVisusLiber* s = v->libri[m->liber];
                      i32  k = m->k == SCIDULARII_TYPARIA
                          ? s->typariorum : m->k;

    si (!f || k >= SCIDULARII_TYPARIA)
    {
        redde;
    }
    _texturam_solvere(v, &s->typaria[k]);
    s->typaria[k] = pictrix_texturam_creare(v->pictrix, "typarium",
        f->imago.latitudo, f->imago.altitudo, PICTRIX_TEXTURA_RGBA8,
        VERUM, (constans i32*)(constans vacuum*)f->imago.pixela);
    s->rationes[k]              = (f32)f->imago.latitudo
        / (f32)f->imago.altitudo;
    s->pictus.typarii_altitudo  = f->imago.altitudo;
    si (m->k == SCIDULARII_TYPARIA)
    {
        s->typariorum_fontes[k] = m->locus;
        s->typariorum++;
    }
    alioquin si (s->typarium == k)
    {
        _typarium_eligere(s, k);
    }
}

/* exitus operis in locum suum. @f NIHIL: defecit */
interior vacuum
_fructum_accipere (
                    ScidulariumVisus* v,
      constans ScidulariumOpusMissum* m,
         constans ScidulariumFructus* f)
{
    ScidulariumVisusLiber* s       = v->libri[m->liber];
         constans Scidula* scidula = scidularium_scidula(&s->index,
             m->locus);
           constans Imago* imago   = f ? &f->imago : NIHIL;
           PictrixTextura  t;

    commutatio (m->meta)
    {
        casus SCIDULARII_META_LOCI:
        {
            s->frontes[m->locus][m->k] = _frontem_facere(v, s, scidula,
                imago, m->latus, VERUM);
            _locum_ordinare(s, m->locus);
            frange;
        }
        casus SCIDULARII_META_UMBRAE:
        {
            _vacuam_facere(v, s, m->locus, imago);
            frange;
        }
        casus SCIDULARII_META_PROPINQUAE:
        {
            _texturam_solvere(v, &v->propinqua.frons);
            v->propinqua.frons = _frontem_facere(v, s, scidula, imago,
                m->latus, VERUM);
            frange;
        }
        casus SCIDULARII_META_VOCANTIS:
        {
            t = _frontem_facere(v, s, scidula, imago, m->latus, FALSUM);
            v->optiones.frons_parata(v->optiones.contextus, m->liber,
                m->locus, t);
            frange;
        }
        casus SCIDULARII_META_CORII:
        {
            si (f)
            {
                scidularium_corium_ponere(&v->pictura, &f->imago);
            }
            v->fractum = v->fractum || !f;
            frange;
        }
        casus SCIDULARII_META_MENSAE:
        {
            si (f)
            {
                ScidulariumMateria materia;

                materia.color     = f->imago;
                materia.normales  = f->normales;
                scidularium_mensam_ponere(&v->pictura, m->k, &materia);
            }
            v->fractum = v->fractum || !f;
            frange;
        }
        casus SCIDULARII_META_MENSAE_ADDITAE:
        {
            _mensam_accipere(v, m->via, f);
            frange;
        }
        casus SCIDULARII_META_CHARTAE:
        {
            t.ansa = ZEPHYRUM;
            si (f && v->chartarum < SCIDULARII_CHARTAE)
            {
                t = _texturam_mittere(v, f->imago.latitudo,
                    f->imago.altitudo, f->imago.pixela);
            }
            si (t.ansa != ZEPHYRUM)
            {
                v->chartae[v->chartarum]             = t;
                v->chartarum_rationes[v->chartarum]  = (f32)
                    f->imago.latitudo / (f32)f->imago.altitudo;
                v->chartarum++;
            }
            frange;
        }
        casus SCIDULARII_META_TITULI:
        casus SCIDULARII_META_ORNAMENTORUM:
        {
            PictrixTextura* locus = m->meta == SCIDULARII_META_TITULI
                ? &s->pictus.titulus : &s->pictus.ornamenta;

            si (f)
            {
                _texturam_solvere(v, locus);
                *locus = pictrix_texturam_creare(v->pictrix, "campus",
                    f->imago.latitudo, f->imago.altitudo,
                    PICTRIX_TEXTURA_RGBA8, VERUM, (constans i32*)
                    (constans vacuum*)f->imago.pixela);
            }
            frange;
        }
        casus SCIDULARII_META_TYPARII:
        {
            _typarium_accipere(v, m, f);
            frange;
        }
        ordinarius:
        {
            frange;
        }
    }
}

/* Opus VETERRIMUM metere, si finitum est (@exspecta: quamdiu opus est).
 * Redde: FALSUM si nihil messum */
interior b32
_opus_metere (
    ScidulariumVisus* v,
                 b32  exspecta)
{
      ScidulariumOpusMissum  m;
                     vacuum* exitus   = NIHIL;
                    Piscina* piscina  = NIHIL;
         ScidulariumFructus* f;

    dum (   v->operum > ZEPHYRUM
         && v->opera[v->operum_primum].mortuum)
    {
        v->operum_primum = (v->operum_primum + I) % SCIDULARII_OPERA;
        v->operum--;
    }
    si (v->operum == ZEPHYRUM)
    {
        redde FALSUM;
    }
    m = v->opera[v->operum_primum];
    si (m.tessera != ZEPHYRUM)
    {
        si (exspecta)
        {
            (vacuum)opifices_exspectare(v->opifices, m.tessera,
                ZEPHYRUM);
        }
        si (!opifices_metere(v->opifices, m.tessera, &exitus, &piscina))
        {
            redde FALSUM;
        }
    }
    /* ante acceptum: accipiens ipse petere potest */
    v->operum_primum = (v->operum_primum + I) % SCIDULARII_OPERA;
    v->operum--;
    f = (ScidulariumFructus*)exitus;
    si ((f && f->causa) || (m.adfuit && (!f || !f->imago.pixela)))
    {
        fprintf(stderr, "scidularium: %s: %s\n", m.via, f && f->causa
            ? f->causa : "cannot read the picture");
    }
    _fructum_accipere(v, &m, f && f->imago.pixela ? f : NIHIL);
    si (piscina)
    {
        piscina_destruere(piscina);
    }
    redde VERUM;
}

/* @fontes in officina legi solent; eam hic non vacamus */
interior vacuum
_opus_mittere (
               ScidulariumVisus* v,
                ScidulariumMeta  meta,
                            i32  liber,
                            i32  locus,
                            i32  k,
             constans character* via,
    constans ScidulariumPetitio* petitio,
                constans chorda  fontes[SCIDULARII_OPERIS_FONTES])
{
    ScidulariumOpusMissum m;

    memset(&m, ZEPHYRUM, magnitudo(m));
    si (!v->opifices)
    {
        scidularium_opera_initiare();
        v->opifices = opifices_creare((s32)v->optiones.operarii,
            v->piscina);
    }
    m.tessera  = v->opifices ? scidularium_opus_mittere(v->opifices,
        petitio, fontes, v->officina) : ZEPHYRUM;
    m.meta    = meta;
    m.liber   = liber;
    m.locus   = locus;
    m.k       = k;
    m.adfuit  = fontes[ZEPHYRUM].mensura > ZEPHYRUM;
    m.latus   = petitio->latitudo;
    sprintf(m.via, "%.120s", via);
    /* plenum vix umquam fit: vetera tum exspectantur */
    dum (v->operum >= SCIDULARII_OPERA && _opus_metere(v, VERUM))
    {
    }
    v->opera[(v->operum_primum + v->operum) % SCIDULARII_OPERA] = m;
    v->operum++;
}

/* pictura @k scidulae (umbra, si meta umbra est) */
interior vacuum
_frontem_petere (
    ScidulariumVisus* v,
     ScidulariumMeta  meta,
                 i32  liber,
                 i32  locus,
                 i32  k,
                 i32  latus)
{
     constans Scidula* scidula = scidularium_scidula(
         &v->libri[liber]->index, locus);
   ScidulariumPetitio  petitio;
               chorda  fontes[SCIDULARII_OPERIS_FONTES];
   constans character* via;

    si (!scidula)
    {
        redde;
    }
    via = meta == SCIDULARII_META_UMBRAE ? scidula->umbra
        : scidula->picturae[k];
    memset(&petitio, ZEPHYRUM, magnitudo(petitio));
    memset(fontes, ZEPHYRUM, magnitudo(fontes));
    petitio.genus     = meta == SCIDULARII_META_UMBRAE
        ? SCIDULARII_OPUS_UMBRAE : SCIDULARII_OPUS_FRONTIS;
    petitio.latitudo  = latus;
    piscina_vacare(v->officina);
    fontes[ZEPHYRUM]  = _plagulam_legere(v, via);
    _opus_mittere(v, meta, liber, locus, k, via, &petitio, fontes);
}

interior vacuum
_opus_abicere (
         ScidulariumVisus* v,
    ScidulariumOpusMissum* m)
{
    si (!m->mortuum && m->tessera != ZEPHYRUM)
    {
        opifices_abicere(v->opifices, m->tessera);
    }
    m->mortuum = VERUM;
}

interior vacuum
_opera_abicere (
    ScidulariumVisus* v,
     ScidulariumMeta  meta,
                 i32  liber,
                 i32  locus)
{
    i32 k;

    per (k = ZEPHYRUM; k < v->operum; k++)
    {
        ScidulariumOpusMissum* m = &v->opera[(v->operum_primum + k)
            % SCIDULARII_OPERA];

        si (m->meta == meta && m->liber == liber && m->locus == locus)
        {
            _opus_abicere(v, m);
        }
    }
}

interior vacuum
_opera_omnia_abicere (
    ScidulariumVisus* v)
{
    i32 k;

    per (k = ZEPHYRUM; k < v->operum; k++)
    {
        _opus_abicere(v, &v->opera[(v->operum_primum + k)
            % SCIDULARII_OPERA]);
    }
    v->operum = ZEPHYRUM;
}

/* scidula una solum prope oculum est */
interior vacuum
_propinquam_abicere (
    ScidulariumVisus* v)
{
    i32 k;

    per (k = ZEPHYRUM; k < v->operum; k++)
    {
        ScidulariumOpusMissum* m = &v->opera[(v->operum_primum + k)
            % SCIDULARII_OPERA];

        si (m->meta == SCIDULARII_META_PROPINQUAE)
        {
            _opus_abicere(v, m);
        }
    }
}

/* restatne quod ad libros aperiendos opus est? */
interior b32
_onerantur (
    constans ScidulariumVisus* v)
{
    i32 k;

    per (k = ZEPHYRUM; k < v->operum; k++)
    {
        constans ScidulariumOpusMissum* m = &v->opera[(v->operum_primum
            + k) % SCIDULARII_OPERA];

        si (!m->mortuum && m->meta >= SCIDULARII_META_CORII)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* locus unus petitur: picturae eius omnes aut loculus vacuus */
interior vacuum
_locum_petere (
         ScidulariumVisus* v,
                      i32  liber,
                      i32  locus)
{
    ScidulariumVisusLiber* s       = v->libri[liber];
         constans Scidula* scidula = scidularium_scidula(&s->index,
             locus);
                 i32 k;

    s->temptatae[locus] = VERUM;
    si (!scidula)
    {
        redde;
    }
    si (scidula->status == SCIDULA_INVENTA)
    {
        per (k = ZEPHYRUM; k < scidula->picturarum; k++)
        {
            _frontem_petere(v, SCIDULARII_META_LOCI, liber, locus, k,
                LATUS_LIBRI);
        }
        si (scidula->picturarum == ZEPHYRUM)
        {
            s->frontes[locus][ZEPHYRUM] = _frontem_facere(v, s, scidula,
                NIHIL, LATUS_LIBRI, VERUM);
        }
    }
    si (scidula->status == SCIDULA_VISA)
    {
        _frontem_petere(v, SCIDULARII_META_UMBRAE, liber, locus,
            ZEPHYRUM, LATUS_LIBRI);
    }
    alioquin
    {
        _vacuam_facere(v, s, locus, NIHIL);
    }
    _locum_ordinare(s, locus);
}

interior i32
_distantia_paginae (
    constans ScidulariumVisusLiber* s,
                               i32  locus)
{
    i32 a = (locus / SCIDULARII_LOCULI + I) / II;

    redde a > s->liber.apertura ? a - s->liber.apertura
        : s->liber.apertura - a;
}

/* locus unus per quadrum, proximus aperturae primum. Redde: VERUM si
 * aliquid lectum est */
interior b32
_texturas_curare (
    ScidulariumVisus* v)
{
    i32 b;
    i32 k;

    /* paucae simul: quae paginae proximae sint interea mutatur */
    si (v->operum >= XII)
    {
        redde FALSUM;
    }
    per (b = ZEPHYRUM; b < SCIDULARII_LIBRI; b++)
    {
        ScidulariumVisusLiber* s       = v->libri[(v->activus + b)
            % SCIDULARII_LIBRI];
                i32 optimus  = SCIDULARII_LOCI_LIBRI;
                i32 n        = s->index.paginarum * SCIDULARII_LOCULI;

        per (k = ZEPHYRUM; k < n; k++)
        {
            si (   !s->temptatae[k] && (optimus == SCIDULARII_LOCI_LIBRI
                || _distantia_paginae(s, k) < _distantia_paginae(s,
                    optimus)))
            {
                optimus = k;
            }
        }
        si (optimus < SCIDULARII_LOCI_LIBRI)
        {
            _locum_petere(v, (v->activus + b) % SCIDULARII_LIBRI,
                optimus);
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_loci_texturas_solvere (
         ScidulariumVisus* v,
    ScidulariumVisusLiber* s,
                      i32  locus)
{
    i32 k;

    per (k = ZEPHYRUM; k < SCIDULARII_LIBRI; k++)
    {
        si (v->libri[k] == s)
        {
            _opera_abicere(v, SCIDULARII_META_LOCI, k, locus);
            _opera_abicere(v, SCIDULARII_META_UMBRAE, k, locus);
        }
    }
    per (k = ZEPHYRUM; k < SCIDULARII_PICTURAE; k++)
    {
        _texturam_solvere(v, &s->frontes[locus][k]);
    }
    _texturam_solvere(v, &s->pictus.vacuae[locus]);
    s->pictus.frontes[locus].ansa      = ZEPHYRUM;
    s->pictus.posteriores[locus].ansa  = ZEPHYRUM;
    s->temptatae[locus]                = FALSUM;
}

/* pictura cuius titulus verbo indicis respondet sponte apparet,
 * etiam si index scidulam nondum inventam dicit: picturae catervatim
 * veniunt */
interior vacuum
_picturas_quaerere (
    constans ScidulariumVisus* v,
        ScidulariumVisusLiber* s)
{
    character relativa[SCIDULARII_VIA + XXXII];
    character tota[BIBLIOTHECA_RERUM_VIA_MAXIMA];
    character via[SCIDULARII_VIA];
          i32 locus;
          i32 n;
          i32 k;

    per (locus = ZEPHYRUM; locus < SCIDULARII_LOCI_LIBRI; locus++)
    {
        Scidula* scidula = &s->index.loculi[locus
            / SCIDULARII_LOCULI][locus % SCIDULARII_LOCULI];

        per (n = I; n <= SCIDULARII_PICTURAE; n++)
        {
            si (!scidularium_viam_picturae(&s->index, scidula, n, via))
            {
                frange;
            }
            per (k = ZEPHYRUM; k < scidula->picturarum
                && strcmp(scidula->picturae[k], via) != ZEPHYRUM; k++)
            {
            }
            sprintf(relativa, PICTURARUM_SEDES "%s", via);
            si (   k == scidula->picturarum && k < SCIDULARII_PICTURAE
                && bibliotheca_rerum_invenire(v->bibliotheca,
                    BIBLIOTHECA_RERUM_COMMUNIA, relativa, NIHIL, tota,
                    (i32)magnitudo(tota)))
            {
                strcpy(scidula->picturae[scidula->picturarum++], via);
                si (!v->optiones.inventa)
                {
                    scidula->status = SCIDULA_INVENTA;
                }
            }
        }
    }
}

/* clavis R: picturae mutatae sine novo cursu videntur */
interior vacuum
_picturas_relegere (
    ScidulariumVisus* v)
{
    i32 b;
    i32 k;

    per (b = ZEPHYRUM; b < SCIDULARII_LIBRI; b++)
    {
        per (k = ZEPHYRUM; k < SCIDULARII_LOCI_LIBRI; k++)
        {
            _loci_texturas_solvere(v, v->libri[b], k);
        }
        _picturas_quaerere(v, v->libri[b]);
    }
}


/* ==================================================
 * Scidula ante oculum
 * ================================================== */

interior f32
_coerce (
    f32 x,
    f32 a,
    f32 b)
{
    redde x < a ? a : x > b ? b : x;
}

interior f32
_lenis (
    f32 t)
{
    t = _coerce(t, 0.0f, 1.0f);
    redde t * t * (3.0f - 2.0f * t);
}

/* elastrum sine oscillatione */
interior vacuum
_ad_metam (
    f32* valor,
    f32* celeritas,
    f32  meta,
    f32  vis,
    f32  secundae)
{
    f32 a = (meta - *valor) * vis * vis - *celeritas * 2.0f * vis;

    *celeritas  += a * secundae;
    *valor      += *celeritas * secundae;
}

interior ScidulariumVisusLiber*
_liber (
    constans ScidulariumVisus* v)
{
    redde v->libri[v->activus];
}

interior vacuum
_sonare (
    ScidulariumVisus* v,
                 i32  sonus,
                 f32  lucrum,
                 f32  positio)
{
    si (v->optiones.sonare)
    {
        v->optiones.sonare(v->optiones.contextus,
            (ScidulariumSonus)sonus, lucrum, positio);
    }
}

interior vacuum
_propinquam_solvere (
    ScidulariumVisus* v)
{
    _propinquam_abicere(v);
    _texturam_solvere(v, &v->propinqua.frons);
    _texturam_solvere(v, &v->propinqua.tergum);
    v->propinqua.adest        = FALSUM;
    _liber(v)->pictus.absens  = SCIDULARII_LOCUS_NULLUS;
}

interior vacuum
_extrahere (
    ScidulariumVisus* v,
       i32  locus)
{
    ScidulariumVisusLiber* s = _liber(v);

    si (   locus >= SCIDULARII_LOCI_LIBRI || v->propinqua.adest
        || !liber_locus_patet(&s->liber, locus)
        || s->pictus.frontes[locus].ansa == ZEPHYRUM)
    {
        redde;
    }
    memset(&v->propinqua, ZEPHYRUM, magnitudo(v->propinqua));
    v->propinqua.adest      = VERUM;
    v->propinqua.lamina     = s->pictus.laminae[locus];
    v->locus                = locus;
    v->redit                = FALSUM;
    v->prope_celeritas      = 0.0f;
    v->versio               = 0.0f;
    v->versionis_celeritas  = 0.0f;
    v->versa                = FALSUM;
    v->inclinatio_x         = 0.0f;
    v->inclinatio_y         = 0.0f;
    v->prope_petitur        = VERUM;
    s->pictus.absens        = locus;
    _sonare(v, SCIDULARII_SONUS_EXTRAHIT, 1.0f, 0.0f);
}

interior vacuum
_reponere (
    ScidulariumVisus* v)
{
    si (v->propinqua.adest && !v->redit)
    {
        v->redit = VERUM;
        v->versa = FALSUM;
        _sonare(v, SCIDULARII_SONUS_CONDIT, 1.0f, 0.0f);
    }
}

/* tergum statim, textura magna frontis post volatum */
interior vacuum
_propinquam_componere (
    ScidulariumVisus* v)
{
    ScidulariumVisusLiber* s = _liber(v);
         constans Scidula* scidula;
                       i8* pixela;

    scidula = scidularium_scidula(&s->index, v->locus);

    si (!v->prope_petitur || !v->propinqua.adest || !scidula)
    {
        redde;
    }
    si (v->propinqua.tergum.ansa != ZEPHYRUM)
    {
        /* pictura magna tarde legitur: cum scidula iam paene stat,
         * ne volatus haereat; interim parva ostenditur */
        si (v->propinqua.prope > 0.97f)
        {
            v->prope_petitur = FALSUM;
            si (s->ante[v->locus] < scidula->picturarum)
            {
                _frontem_petere(v, SCIDULARII_META_PROPINQUAE,
                    v->activus, v->locus, s->ante[v->locus],
                    LATUS_PROPE);
            }
            alioquin
            {
                v->propinqua.frons = _frontem_facere(v, s, scidula,
                    NIHIL, LATUS_PROPE, VERUM);
            }
        }
        redde;
    }
    piscina_vacare(v->officina);
    pixela = _pixela_parare(v, LATUS_PROPE, LATUS_PROPE * III
        / II);
    si (pixela)
    {
        (vacuum)scidulae_tergum_componere(&s->typi, &s->index, scidula,
            LATUS_PROPE, pixela, v->officina);
        v->propinqua.tergum = _texturam_mittere(v,
            LATUS_PROPE, LATUS_PROPE * III / II, pixela);
    }
}

interior vacuum
_rotam_movere (
    ScidulariumVisus* v,
                 i32  rota,
                 f32  gradus)
{
    i32 k;

    si (_liber(v)->liber.apertus || v->mutatur)
    {
        redde;
    }
    v->tempta       = VERUM;
    v->rotae[rota]  = _coerce(v->rotae[rota] + gradus
        * ROTARUM_GRADUS[rota], ROTARUM_FINES[rota][ZEPHYRUM],
        ROTARUM_FINES[rota][I]);
    si (rota != SCIDULARII_ROTA_PRESSURA)
    {
        v->rotarum_mora = ROTAE_MORA;
    }
    per (k = ZEPHYRUM; k < SCIDULARII_LIBRI; k++)
    {
        v->libri[k]->pictus.pressura
            = v->rotae[SCIDULARII_ROTA_PRESSURA];
    }
}

/* picturae directorii quae @finis habent, sine eo, ordine litterarum;
 * redde numerum */
interior i32
_titulos_quaerere (
                ScidulariumVisus* v,
              constans character* sedes,
              constans character* finis,
                       character  tituli[SCIDULARII_MENSAE_ADDITAE]
                              [MENSAE_TITULUS])
{
               character  tota[BIBLIOTHECA_RERUM_VIA_MAXIMA];
     DirectoriumIterator* iter;
    DirectoriumIntroitus* e;
                     i32  n = ZEPHYRUM;
                     i32  f = (i32)strlen(finis);
                     i32  k;

    (vacuum)bibliotheca_rerum_invenire(v->bibliotheca,
        BIBLIOTHECA_RERUM_COMMUNIA, sedes, NIHIL, tota,
        (i32)magnitudo(tota));
    piscina_vacare(v->officina);
    iter = tota[ZEPHYRUM] && directorium_existit(tota)
        ? directorium_iterator_aperire(tota, v->officina) : NIHIL;
    si (!iter)
    {
        redde ZEPHYRUM;
    }
    dum ((e = directorium_iterator_proximum(iter)) != NIHIL)
    {
        character titulus[MENSAE_TITULUS];
              i32 m = e->titulus.mensura;

        si (   m <= f || m - f >= MENSAE_TITULUS
            || n >= SCIDULARII_MENSAE_ADDITAE
            || e->titulus.datum[ZEPHYRUM] == (i8)'.'
            || memcmp(e->titulus.datum + m - f, finis, f) != ZEPHYRUM)
        {
            perge;
        }
        memcpy(titulus, e->titulus.datum, m - f);
        titulus[m - f] = '\0';
        per (k = n; k > ZEPHYRUM && strcmp(tituli[k - I], titulus)
            > ZEPHYRUM; k--)
        {
            strcpy(tituli[k], tituli[k - I]);
        }
        strcpy(tituli[k], titulus);
        n++;
    }
    directorium_iterator_claudere(iter);
    redde n;
}

/* Mensae ex picturis: scidulae/mensae/TITULUS-color.png, et si adsunt
 * TITULUS-normal.png, TITULUS-roughness.png; secundum litteras */
interior vacuum
_mensas_petere (
    ScidulariumVisus* v)
{
    hic_manens constans character* constans PARTES[III] = { "color",
        "normal", "roughness" };
          character tituli[SCIDULARII_MENSAE_ADDITAE][MENSAE_TITULUS];
          character via[SCIDULARII_VIA];
 ScidulariumPetitio petitio;
             chorda fontes[SCIDULARII_OPERIS_FONTES];
                i32 n;
                i32 k;
                i32 j;

    scidularium_mensas_additas_solvere(&v->pictura);
    n = _titulos_quaerere(v, PICTURARUM_SEDES MENSARUM_SEDES,
        MENSAE_FINIS, tituli);
    memset(&petitio, ZEPHYRUM, magnitudo(petitio));
    petitio.genus = SCIDULARII_OPUS_MENSAE;
    per (k = ZEPHYRUM; k < n; k++)
    {
        piscina_vacare(v->officina);
        per (j = ZEPHYRUM; j < III; j++)
        {
            sprintf(via, MENSARUM_SEDES "/%s-%s.png", tituli[k],
                PARTES[j]);
            fontes[j] = _plagulam_legere(v, via);
        }
        _opus_mittere(v, SCIDULARII_META_MENSAE_ADDITAE, ZEPHYRUM,
            ZEPHYRUM, k, tituli[k], &petitio, fontes);
    }
}

/* charta @k ante alias; numerus ultra chartas: color planus */
interior vacuum
_chartam_eligere (
         ScidulariumVisus* v,
    ScidulariumVisusLiber* s,
                      i32  k)
{
    s->charta = k % (v->chartarum + I);
    memset(&s->pictus.charta, ZEPHYRUM, magnitudo(s->pictus.charta));
    si (s->charta < v->chartarum)
    {
        s->pictus.charta         = v->chartae[s->charta];
        s->pictus.chartae_ratio  = v->chartarum_rationes[
            s->charta];
    }
}

interior vacuum
_chartas_solvere (
    ScidulariumVisus* v)
{
    i32 k;

    per (k = ZEPHYRUM; k < v->chartarum; k++)
    {
        _texturam_solvere(v, &v->chartae[k]);
    }
    v->chartarum = ZEPHYRUM;
}

interior vacuum
_chartas_petere (
    ScidulariumVisus* v)
{
          character tituli[SCIDULARII_MENSAE_ADDITAE][MENSAE_TITULUS];
          character via[SCIDULARII_VIA];
 ScidulariumPetitio petitio;
             chorda fontes[SCIDULARII_OPERIS_FONTES];
                i32 n;
                i32 k;

    _chartas_solvere(v);
    n = _titulos_quaerere(v, PICTURARUM_SEDES CHARTARUM_SEDES,
        CHARTAE_FINIS, tituli);
    memset(&petitio, ZEPHYRUM, magnitudo(petitio));
    memset(fontes, ZEPHYRUM, magnitudo(fontes));
    petitio.genus = SCIDULARII_OPUS_CHARTAE;
    per (k = ZEPHYRUM; k < n; k++)
    {
        piscina_vacare(v->officina);
        sprintf(via, CHARTARUM_SEDES "/%s" CHARTAE_FINIS, tituli[k]);
        fontes[ZEPHYRUM] = _plagulam_legere(v, via);
        _opus_mittere(v, SCIDULARII_META_CHARTAE, ZEPHYRUM, ZEPHYRUM,
            k, via, &petitio, fontes);
    }
}

interior vacuum
_ornamenta_petere (
    ScidulariumVisus* v,
                 i32  liber)
{
    hic_manens constans character* constans PARTES[II] = { "angulus",
        "dorsum" };
 ScidulariumPetitio petitio;
             chorda fontes[SCIDULARII_OPERIS_FONTES];
          character via[SCIDULARII_VIA];
                i32 k;

    piscina_vacare(v->officina);
    memset(&petitio, ZEPHYRUM, magnitudo(petitio));
    memset(fontes, ZEPHYRUM, magnitudo(fontes));
    petitio.genus = SCIDULARII_OPUS_ORNAMENTORUM;
    per (k = ZEPHYRUM; k < II; k++)
    {
        sprintf(via, "tegumenta/%s-%s.png",
            v->libri[liber]->index.lingua, PARTES[k]);
        fontes[k] = _plagulam_legere(v, via);
    }
    _opus_mittere(v, SCIDULARII_META_ORNAMENTORUM, liber, ZEPHYRUM,
        ZEPHYRUM, "tegumenta", &petitio, fontes);
}

/* Picturae linearum: primum quas Franus nominavit, deinde
 * scidulae/tegumenta/LINGUA-N. Novum petitur typarium unum (@solum,
 * et vetus interim manet) aut omnia (SCIDULARII_TYPARIA) */
interior vacuum
_typaria_petere (
    ScidulariumVisus* v,
                 i32  liber,
                 i32  solum)
{
 ScidulariumVisusLiber* s = v->libri[liber];
    ScidulariumPetitio  petitio;
                chorda  fontes[SCIDULARII_OPERIS_FONTES];
             character  relativa[SCIDULARII_VIA];
    constans character* via;
                   i32  k;

    memset(&petitio, ZEPHYRUM, magnitudo(petitio));
    memset(fontes, ZEPHYRUM, magnitudo(fontes));
    petitio.genus                = SCIDULARII_OPUS_TYPARII;
    petitio.typarium.altitudo    = TYPARII_ALTITUDO_HIC;
    petitio.typarium.linea       = v->rotae[SCIDULARII_ROTA_LINEA];
    petitio.typarium.grana       = v->rotae[SCIDULARII_ROTA_GRANA];
    petitio.typarium.atramentum  = v->rotae[SCIDULARII_ROTA_ATRAMENTUM];
    si (solum == SCIDULARII_TYPARIA)
    {
        s->typariorum = ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < SCIDULARII_TYPARIA; k++)
    {
        piscina_vacare(v->officina);
        si (k < v->optiones.picturarum)
        {
            via               = v->optiones.picturae[k];
            fontes[ZEPHYRUM]  = filum_legere_totum(via, v->officina);
        }
        alioquin
        {
            sprintf(relativa, "tegumenta/%s-%u.png", s->index.lingua,
                k - v->optiones.picturarum + I);
            via               = relativa;
            fontes[ZEPHYRUM]  = _plagulam_legere(v, via);
            si (fontes[ZEPHYRUM].mensura == ZEPHYRUM)
            {
                redde;           /* series finita */
            }
        }
        /* series numerata in ordine sumitur; quae secari non potuit
         * locum non tenet, sed fons eius memoratur */
        si (   solum == SCIDULARII_TYPARIA || s->typariorum_fontes[
            solum] == k)
        {
            _opus_mittere(v, SCIDULARII_META_TYPARII, liber, k, solum,
                via, &petitio, fontes);
        }
    }
}

/* rotis quietis typarium visum novum secatur; cetera cum eliguntur */
interior vacuum
_rotas_curare (
    ScidulariumVisus* v,
                 f32  secundae)
{
    si (v->rotarum_mora <= 0.0f)
    {
        redde;
    }
    v->rotarum_mora -= secundae;
    si (v->rotarum_mora <= 0.0f)
    {
        ScidulariumVisusLiber* s = _liber(v);

        si (s->typariorum > ZEPHYRUM)
        {
            _typaria_petere(v, v->activus, s->typarium);
        }
    }
}

interior vacuum
_typaria_solvere (
         ScidulariumVisus* v,
    ScidulariumVisusLiber* s)
{
    i32 k;

    per (k = ZEPHYRUM; k < SCIDULARII_TYPARIA; k++)
    {
        _texturam_solvere(v, &s->typaria[k]);
    }
    s->pictus.typarium = s->typaria[ZEPHYRUM];
    _texturam_solvere(v, &s->pictus.ornamenta);
}

interior vacuum
_variare (
    ScidulariumVisus* v,
       i32  locus)
{
          ScidulariumVisusLiber* s = _liber(v);
               constans Scidula* scidula;

    si (!s->liber.apertus)
    {
        si (s->typariorum > ZEPHYRUM)
        {
            _typarium_eligere(s, (s->typarium + I) % s->typariorum);
            /* rotae interea motae: hoc quoque secundum eas */
            si (v->tempta)
            {
                v->rotarum_mora = ROTAE_MORA;
            }
        }
        redde;
    }
    si (   locus >= SCIDULARII_LOCI_LIBRI
        || !liber_locus_patet(&s->liber, locus))
    {
        redde;
    }
    scidula = scidularium_scidula(&s->index, locus);
    si (   !scidula || scidula->status != SCIDULA_INVENTA
        || scidula->picturarum < II)
    {
        redde;
    }
    s->ante[locus] = (s->ante[locus] + I) % scidula->picturarum;
    _locum_ordinare(s, locus);
    s->pictus.permutatus = locus;
    s->pictus.permutatio = 1.0f;
    si (v->propinqua.adest && v->locus == locus)
    {
        _propinquam_abicere(v);
        _texturam_solvere(v, &v->propinqua.frons);
        v->prope_petitur = VERUM;
    }
    _sonare(v, SCIDULARII_SONUS_EXTRAHIT, 0.8f, 0.0f);
}

interior StereometriaQuaternio
_rotatio (
    f32 x,
    f32 y,
    f32 z,
    f32 angulus)
{
    redde stereometria_quaternio_ex_axe(stereometria_vector(x, y, z),
        angulus);
}

interior vacuum
_propinquam_gradi (
    ScidulariumVisus* v,
                 f32  secundae)
{
              ScidulariumPropinqua* p = &v->propinqua;
             ScidulariumVisusLiber* s = _liber(v);
                StereometriaMatrix  in_loculo;
                StereometriaMatrix  ante;
                StereometriaVector  locus_a;
                StereometriaVector  locus_b;
                StereometriaVector  scala;
             StereometriaQuaternio  rotatio_a;
             StereometriaQuaternio  rotatio_b;
                               f32  ix;
                               f32  iy;
                               f32  t;
                               f32  ratio;
                               f32  visum;
                               f32  longe;

    si (!p->adest)
    {
        redde;
    }
    _ad_metam(&p->prope, &v->prope_celeritas, v->redit ? 0.0f
        : 1.0f, v->redit ? 9.5f : 7.5f, secundae);
    _ad_metam(&v->versio, &v->versionis_celeritas,
        v->versa ? 1.0f : 0.0f, 9.0f, secundae);
    si (v->redit && p->prope < 0.008f)
    {
        _propinquam_solvere(v);
        redde;
    }
    si (v->baculo)
    {
        /* sine manu lente nutat, ut lux videatur */
        ix = v->axis_x * 0.62f
            + 0.07f * (f32)sin((f64)v->mundi
            * 0.9);
        iy = v->axis_y * 0.50f
            + 0.05f * (f32)cos((f64)v->mundi
            * 0.7);
    }
    alioquin
    {
        ix = (v->mus_x - 0.5f) * 1.25f;
        iy = (v->mus_y - 0.5f) * 0.95f;
    }
    t = _coerce(secundae * 9.0f, 0.0f, 1.0f);
    v->inclinatio_x += ((v->redit ? 0.0f : ix)
        - v->inclinatio_x) * t;
    v->inclinatio_y += ((v->redit ? 0.0f : iy)
        - v->inclinatio_y) * t;

    in_loculo = scidularium_scidulae_mundus(&s->liber, s->pictus.latus,
        v->locus);
    stereometria_in_trs(in_loculo, &locus_a, &rotatio_a, &scala);
    ante              = stereometria_identitas();
    ante.e[ZEPHYRUM]  = v->oculus.dexter.x;
    ante.e[I]         = v->oculus.dexter.y;
    ante.e[II]        = v->oculus.dexter.z;
    ante.e[IV]        = v->oculus.retro.x;
    ante.e[V]         = v->oculus.retro.y;
    ante.e[VI]        = v->oculus.retro.z;
    ante.e[VIII]      = -v->oculus.sursum.x;
    ante.e[IX]        = -v->oculus.sursum.y;
    ante.e[X]         = -v->oculus.sursum.z;
    stereometria_in_trs(ante, &locus_b, &rotatio_b, &scala);
    rotatio_b = stereometria_quaternio_multiplicare(rotatio_b,
        _rotatio(0.0f, 0.0f, 1.0f, -v->inclinatio_x));
    rotatio_b = stereometria_quaternio_multiplicare(rotatio_b,
        _rotatio(1.0f, 0.0f, 0.0f, -v->inclinatio_y));
    rotatio_b = stereometria_quaternio_multiplicare(rotatio_b,
        _rotatio(0.0f, 0.0f, 1.0f, PI * v->versio));
    /* distantia qua scidula schirmum paene implet */
    ratio   = v->altitudo > ZEPHYRUM ? (f32)v->latitudo
        / (f32)v->altitudo : 1.0f;
    visum = 2.0f * (f32)tan((f64)SCIDULARII_CAMPUS * 0.5);
    longe = LIBRI_SCIDULAE_ALTITUDO / (PROPE_ALTITUDO * visum);
    t       = LIBRI_SCIDULAE_LATITUDO / (PROPE_LATITUDO * visum
        * ratio);
    longe   = t > longe ? t : longe;
    locus_b = stereometria_subtrahere(v->oculus.locus,
        stereometria_scalare(v->oculus.retro, longe));
    t = p->prope;
    p->mundus = stereometria_ex_trs(stereometria_miscere(locus_a,
        locus_b, t), stereometria_quaternio_slerp(rotatio_a, rotatio_b,
        _coerce(t, 0.0f, 1.0f)), stereometria_vector(1.0f, 1.0f, 1.0f));
}


/* ==================================================
 * Libri
 * ================================================== */

interior vacuum
_paginam_petere (
    ScidulariumVisus* v,
                 s32  passus)
{
    ScidulariumVisusLiber* s = _liber(v);

    si (v->propinqua.adest || v->mutatur)
    {
        redde;
    }
    si (!s->liber.apertus)
    {
        si (passus > ZEPHYRUM)
        {
            liber_petere(&s->liber, s->apertura);
        }
        redde;
    }
    si (passus < ZEPHYRUM && s->liber.apertura == ZEPHYRUM)
    {
        s->apertura = ZEPHYRUM;
        liber_claudere(&s->liber);
        redde;
    }
    liber_petere(&s->liber, (i32)((s32)s->liber.apertura + passus));
    s->electus = liber_locum_accommodare(&s->liber, s->electus);
}

interior vacuum
_librum_mutare (
    ScidulariumVisus* v)
{
    ScidulariumVisusLiber* s = _liber(v);

    si (   v->mutatur || v->propinqua.adest
        || liber_trahitur(&s->liber))
    {
        redde;
    }
    si (s->liber.apertus)
    {
        s->apertura = s->liber.apertura;
    }
    s->patebat       = s->liber.apertus;
    liber_claudere(&s->liber);
    v->mutatur  = VERUM;
}

interior vacuum
_libros_gradi (
    ScidulariumVisus* v,
                 f32  secundae)
{
    ScidulariumVisusLiber* s = _liber(v);
                      i32  k;

    per (k = ZEPHYRUM; k < SCIDULARII_LIBRI; k++)
    {
        liber_gradi(&v->libri[k]->liber, secundae);
    }
    per (k = ZEPHYRUM; k < s->liber.eventuum; k++)
    {
        constans LiberEventus* e = &s->liber.eventus[k];

        _sonare(v, e->genus == LIBRI_EVENTUS_VERTITUR
            ? SCIDULARII_SONUS_SURGIT : e->genus == LIBRI_EVENTUS_CADIT
            ? SCIDULARII_SONUS_CADIT : SCIDULARII_SONUS_TEGUMENTUM,
            0.35f + 0.65f * e->vis,
            e->positio * 0.6f);
    }
    per (k = ZEPHYRUM; k < SCIDULARII_LIBRI; k++)
    {
        v->libri[k]->liber.eventuum = ZEPHYRUM;
    }
    si (v->mutatur && liber_quiescit(&s->liber))
    {
        v->lapsus += secundae * 1.7f;
        si (v->lapsus >= 1.0f)
        {
            s->pictus.latus  = LATUS_ABSENTIS;
            v->activus       = (v->activus + I) % SCIDULARII_LIBRI;
            v->lapsus        = 0.0f;
            v->mutatur       = FALSUM;
            si (v->tempta)
            {
                v->rotarum_mora = ROTAE_MORA;
            }
            s                = _liber(v);
            s->pictus.latus  = 0.0f;
            si (s->patebat)
            {
                liber_petere(&s->liber, s->apertura);
            }
        }
        alioquin
        {
            f32 u = _lenis(v->lapsus);

            s->pictus.latus = -LATUS_ABSENTIS * u;
            v->libri[(v->activus + I) % SCIDULARII_LIBRI]->pictus.latus
                = LATUS_ABSENTIS * (1.0f - u);
        }
    }
    si (s->pictus.permutatio > 0.0f)
    {
        s->pictus.permutatio = _coerce(s->pictus.permutatio - secundae
            * 3.4f, 0.0f, 1.0f);
    }
}


/* ==================================================
 * Mus
 * ================================================== */

/* punctum mensae (altitudine folii) sub indicatore; FALSUM si radius
 * mensam non tangit */
interior b32
_sub_indicatore (
    constans ScidulariumVisus* v,
                          f32  mx,
                          f32  my,
                          f32* x,
                          f32* z)
{
    f32 ratio   = v->altitudo > ZEPHYRUM ? (f32)v->latitudo
        / (f32)v->altitudo : 1.0f;
                   f32 tangens = (f32)tan((f64)SCIDULARII_CAMPUS * 0.5);
    StereometriaVector d = stereometria_subtrahere(stereometria_addere(
        stereometria_scalare(v->oculus.dexter, (mx * 2.0f - 1.0f)
        * tangens * ratio), stereometria_scalare(v->oculus.sursum,
        (1.0f - my * 2.0f) * tangens)), v->oculus.retro);
    f32 t;

    si (!(d.y < -0.01f))
    {
        redde FALSUM;
    }
    t   = (1.0f - v->oculus.locus.y) / d.y;
    *x  = v->oculus.locus.x + d.x * t;
    *z  = v->oculus.locus.z + d.z * t;
    redde VERUM;
}

/* s in folio patente sub x; @dextrum: pagina dextra */
interior f32
_folii_s (
    constans ScidulariumVisusLiber* s,
                               f32  x,
                               b32  dextrum)
{
    i32 a = s->liber.apertura;
    i32 k = dextrum ? (a < s->liber.foliorum ? a : a - I)
        : (a > ZEPHYRUM ? a - I : ZEPHYRUM);
    LiberPunctum p = liber_punctum(&s->liber, k, 9.0f, 0.0f);

    redde dextrum ? 9.0f + x - p.x : 9.0f - x + p.x;
}

/* loculus sub indicatore; SCIDULARII_LOCI_LIBRI: nullus */
interior i32
_locus_sub_indicatore (
    constans ScidulariumVisus* v)
{
    constans ScidulariumVisusLiber* s = _liber(v);
                               f32  x;
                               f32  z;
                               f32  u;
                               b32  dextrum;
                               i32  k;

    si (   !s->liber.apertus || !_sub_indicatore(v, v->mus_x,
            v->mus_y, &x, &z))
    {
        redde SCIDULARII_LOCI_LIBRI;
    }
    dextrum = x > 0.0f;
    si (dextrum ? s->liber.apertura >= s->liber.foliorum
        : s->liber.apertura == ZEPHYRUM)
    {
        redde SCIDULARII_LOCI_LIBRI;
    }
    u = _folii_s(s, x, dextrum);
    per (k = ZEPHYRUM; k < SCIDULARII_LOCULI; k++)
    {
        f32 s0;
        f32 s1;
        f32 z0;
        f32 z1;

        liber_loculus(!dextrum, k, &s0, &s1, &z0, &z1);
        si (u >= s0 && u <= s1 && z >= z0 && z <= z1)
        {
            redde (dextrum ? s->liber.apertura * II
                : s->liber.apertura * II - I) * SCIDULARII_LOCULI + k;
        }
    }
    redde SCIDULARII_LOCI_LIBRI;
}

/* estne indicator super scidulam quae ante oculum est? */
interior b32
_super_propinquam (
    constans ScidulariumVisus* v)
{
    f32 ratio = (f32)v->latitudo / (f32)v->altitudo;
    f32 dimidia = PROPE_ALTITUDO * 0.5f * (LIBRI_SCIDULAE_LATITUDO
        / LIBRI_SCIDULAE_ALTITUDO) / ratio;
    f32 dx = v->mus_x - 0.5f;
    f32 dy = v->mus_y - 0.5f;

    dimidia = dimidia > PROPE_LATITUDO * 0.5f ? PROPE_LATITUDO * 0.5f
        : dimidia;
    redde dx > -dimidia && dx < dimidia && dy > -PROPE_ALTITUDO * 0.5f
        && dy < PROPE_ALTITUDO * 0.5f;
}

interior vacuum
_murem_movere (
    ScidulariumVisus* v)
{
    ScidulariumVisusLiber* s      = _liber(v);
                      f32  ratio  = (f32)v->latitudo
                          / (f32)v->altitudo;
                      f32 x;
                      f32 z;
                      f32 ax;
                      f32 ay;
                      f32 radius;

    si (v->tractus == SCIDULARII_TRACTUS_PRESSUS)
    {
        f32 dx = (v->mus_x - v->pressus_x) * ratio;
        f32 dy = v->mus_y - v->pressus_y;

        si (   dx * dx + dy * dy > LIMEN_TRACTUS * LIMEN_TRACTUS
            && !v->propinqua.adest && !v->mutatur
            && _sub_indicatore(v, v->pressus_x,
                v->pressus_y, &x, &z)
            && liber_prehendere(&s->liber, x > 0.0f, z > 0.0f))
        {
            v->tractus    = SCIDULARII_TRACTUS_FOLII;
            v->tractus_s  = _coerce(x > 0.0f ? x : -x, 5.0f,
                19.0f);
        }
    }
    si (   v->tractus == SCIDULARII_TRACTUS_FOLII && _sub_indicatore(v,
            v->mus_x, v->mus_y, &x, &z))
    {
        /* quasi desuper: folium stans medium tenet */
        liber_anulus(&s->liber, &ax, &ay, &radius);
        liber_trahere(&s->liber, (f32)acos((f64)_coerce((x - ax)
            / v->tractus_s, -1.0f, 1.0f)) / PI);
    }
}

interior vacuum
_murem_premere (
    ScidulariumVisus* v)
{
    v->tractus    = SCIDULARII_TRACTUS_PRESSUS;
    v->pressus_x  = v->mus_x;
    v->pressus_y  = v->mus_y;
}

interior vacuum
_murem_solvere (
    ScidulariumVisus* v)
{
    ScidulariumVisusLiber* s        = _liber(v);
       ScidulariumTractus  tractus  = v->tractus;
                      i32  locus;
                      f32  x;
                      f32  z;

    v->tractus = SCIDULARII_TRACTUS_NULLUS;
    si (tractus == SCIDULARII_TRACTUS_FOLII)
    {
        liber_demittere(&s->liber);
        s->electus = liber_locum_accommodare(&s->liber, s->electus);
        redde;
    }
    si (tractus == SCIDULARII_TRACTUS_NULLUS || v->mutatur)
    {
        redde;
    }
    si (v->propinqua.adest)
    {
        si (_super_propinquam(v) && !v->redit)
        {
            v->versa = !v->versa;
            _sonare(v, SCIDULARII_SONUS_VERTIT, 1.0f, 0.0f);
        }
        alioquin
        {
            _reponere(v);
        }
        redde;
    }
    si (!s->liber.apertus)
    {
        _paginam_petere(v, I);
        redde;
    }
    locus = _locus_sub_indicatore(v);
    si (locus < SCIDULARII_LOCI_LIBRI)
    {
        s->electus = locus;
        _extrahere(v, locus);
    }
    alioquin si (   _sub_indicatore(v, v->mus_x, v->mus_y,
                 &x, &z) && (x > 17.0f || x < -17.0f))
    {
        /* ora folii aut mensa iuxta librum */
        _paginam_petere(v, x > 0.0f ? I : -1);
    }
}

interior vacuum
_murem_accipere (
              ScidulariumVisus* v,
              constans Eventus* e,
                           i32  latitudo,
                           i32  altitudo)
{
    si (e->genus == EVENTUS_MUS_ROTULA)
    {
        v->rotula += e->datum.rotula.genus
            == EVENTUS_ROTULA_GRADATA ? (e->datum.rotula.dy > ZEPHYRUM
            ? -1.0f : e->datum.rotula.dy < ZEPHYRUM ? 1.0f : 0.0f)
            : -(f32)e->datum.rotula.dy / 90.0f;
        v->baculo = FALSUM;
        redde;
    }
    si (   e->genus != EVENTUS_MUS_MOTUS
        && e->genus != EVENTUS_MUS_DEPRESSUS
        && e->genus != EVENTUS_MUS_LIBERATUS)
    {
        redde;
    }
    si (latitudo == ZEPHYRUM || altitudo == ZEPHYRUM)
    {
        redde;
    }
    v->mus_x      = (f32)e->datum.mus.x / (f32)latitudo;
    v->mus_y      = (f32)e->datum.mus.y / (f32)altitudo;
    v->mus_adest  = VERUM;
    v->baculo     = FALSUM;
    _murem_movere(v);
    si (e->datum.mus.botton != MUS_SINISTER)
    {
        redde;
    }
    si (e->genus == EVENTUS_MUS_DEPRESSUS)
    {
        _murem_premere(v);
    }
    alioquin si (e->genus == EVENTUS_MUS_LIBERATUS)
    {
        _murem_solvere(v);
    }
}


/* ==================================================
 * Claves et moderamen
 * ================================================== */

interior vacuum
_age (
    ScidulariumVisus* v)
{
    ScidulariumVisusLiber* s = _liber(v);

    si (v->propinqua.adest)
    {
        si (!v->redit)
        {
            v->versa = !v->versa;
            _sonare(v, SCIDULARII_SONUS_VERTIT, 1.0f, 0.0f);
        }
    }
    alioquin si (!s->liber.apertus)
    {
        _paginam_petere(v, I);
    }
    alioquin
    {
        _extrahere(v, s->electus);
    }
}

interior vacuum
_retro (
    ScidulariumVisus* v)
{
    ScidulariumVisusLiber* s = _liber(v);

    si (v->propinqua.adest)
    {
        _reponere(v);
    }
    alioquin si (s->liber.apertus && !v->mutatur)
    {
        s->apertura = s->liber.apertura;
        liber_claudere(&s->liber);
    }
    alioquin si (v->optiones.in_ludo && !s->liber.apertus)
    {
        v->exeundum = VERUM;
    }
}

interior vacuum
_actionem_iteratam_agere (
    ScidulariumVisus* v,
                 i32  actio)
{
    ScidulariumVisusLiber* s = _liber(v);

    si (   actio == SCIDULARII_ACTIO_PRIOR
        || actio == SCIDULARII_ACTIO_PROXIMA)
    {
        _paginam_petere(v, actio == SCIDULARII_ACTIO_PROXIMA ? I : -1);
        redde;
    }
    si (v->propinqua.adest || v->mutatur)
    {
        redde;
    }
    si (!s->liber.apertus)
    {
        si (actio == SCIDULARII_ACTIO_DEXTRORSUM)
        {
            _paginam_petere(v, I);
        }
        redde;
    }
    s->electus = liber_locum_movere(&s->liber, s->electus, actio
        == SCIDULARII_ACTIO_DEXTRORSUM ? I : actio
        == SCIDULARII_ACTIO_SINISTRORSUM ? -1
        : ZEPHYRUM, actio == SCIDULARII_ACTIO_DEORSUM ? I : actio
            == SCIDULARII_ACTIO_SURSUM
        ? -1 : ZEPHYRUM);
}

/* actio tenta iteratur: folia celeriter percurruntur */
interior vacuum
_iterata_curare (
    ScidulariumVisus* v,
                 f32  secundae)
{
    constans Ligamina* l      = &v->ligamina;
                  i32  tenta  = SCIDULARII_ACTIONES;
                  i32  k;

    per (k = SCIDULARII_ACTIO_PRIOR; k
        <= SCIDULARII_ACTIO_DEXTRORSUM; k++)
    {
        si (k != SCIDULARII_ACTIO_LIBER && ligamina_tenta(l, k))
        {
            tenta = k;
        }
    }
    si (tenta == SCIDULARII_ACTIONES)
    {
        f32 x = v->axis_x < 0.0f ? -v->axis_x
            : v->axis_x;
        f32 y = v->axis_y < 0.0f ? -v->axis_y
            : v->axis_y;

        si (x > 0.6f || y > 0.6f)
        {
            tenta = x >= y ? (v->axis_x
                > 0.0f ? SCIDULARII_ACTIO_DEXTRORSUM
                : SCIDULARII_ACTIO_SINISTRORSUM) : (v->axis_y > 0.0f
                ? SCIDULARII_ACTIO_DEORSUM : SCIDULARII_ACTIO_SURSUM);
        }
    }
    si (tenta != v->iterata)
    {
        v->iterata   = tenta;
        v->iteratio  = ITERATIO_PRIMA;
        si (tenta != SCIDULARII_ACTIONES)
        {
            _actionem_iteratam_agere(v, tenta);
        }
        redde;
    }
    si (tenta == SCIDULARII_ACTIONES)
    {
        redde;
    }
    v->iteratio -= secundae;
    si (v->iteratio <= 0.0f)
    {
        v->iteratio = ITERATIO;
        _actionem_iteratam_agere(v, tenta);
    }
}

interior vacuum
_actionem_agere (
    ScidulariumVisus* v,
                 i32  k)
{
    si (   v->optiones.in_ludo && (k == SCIDULARII_ACTIO_RELEGE
        || k == SCIDULARII_ACTIO_EXI || (k >= SCIDULARII_ACTIO_ROTA
        && k <= SCIDULARII_ACTIO_ROTAS_REDDE)))
    {
        redde;
    }
    si (k >= SCIDULARII_ACTIO_PRIOR && k <= SCIDULARII_ACTIO_DEXTRORSUM
        && k != SCIDULARII_ACTIO_LIBER)
    {
        redde;                   /* per _iterata_curare */
    }
    commutatio (k)
    {
        casus SCIDULARII_ACTIO_AGE:
        {
            v->baculo = VERUM;
            _age(v);
            frange;
        }
        casus SCIDULARII_ACTIO_RETRO:
        {
            _retro(v);
            frange;
        }
        casus SCIDULARII_ACTIO_VERTE:
        {
            si (v->propinqua.adest)
            {
                _age(v);
            }
            alioquin si (!_liber(v)->liber.apertus)
            {
                _liber(v)->pictus.lineare = !_liber(v)
                    ->pictus.lineare;
            }
            frange;
        }
        casus SCIDULARII_ACTIO_VARIA:
        {
            _variare(v, v->propinqua.adest ? v->locus
                : _liber(v)->electus);
            frange;
        }
        casus SCIDULARII_ACTIO_LIBER:
        {
            _librum_mutare(v);
            frange;
        }
        casus SCIDULARII_ACTIO_MENSA:
        {
            v->pictura.mensa = (v->pictura.mensa + I)
                % v->pictura.mensarum;
            frange;
        }
        casus SCIDULARII_ACTIO_CHARTA:
        {
            _chartam_eligere(v, _liber(v), _liber(v)->charta + I);
            frange;
        }
        casus SCIDULARII_ACTIO_ROTAS_REDDE:
        {
            memcpy(v->rotae, ROTARUM_INITIA,
                magnitudo(v->rotae));
            _rotam_movere(v, SCIDULARII_ROTA_PRESSURA, 0.0f);
            _rotam_movere(v, SCIDULARII_ROTA_LINEA, 0.0f);
            frange;
        }
        casus SCIDULARII_ACTIO_RELEGE:
        {
            i32 mensa = v->pictura.mensa;

            _mensas_petere(v);
            _picturas_relegere(v);
            _chartas_petere(v);
            per (k = ZEPHYRUM; k < SCIDULARII_LIBRI; k++)
            {
                _typaria_solvere(v, v->libri[k]);
                _typaria_petere(v, k, SCIDULARII_TYPARIA);
                _ornamenta_petere(v, k);
            }
            dum (_opus_metere(v, VERUM))
            {
            }
            v->pictura.mensa = mensa % v->pictura.mensarum;
            per (k = ZEPHYRUM; k < SCIDULARII_LIBRI; k++)
            {
                _chartam_eligere(v, v->libri[k], v->libri[k]->charta);
                _typarium_eligere(v->libri[k], v->libri[k]->typarium
                    < v->libri[k]->typariorum ? v->libri[k]->typarium
                    : ZEPHYRUM);
            }
            redde;
        }
        casus SCIDULARII_ACTIO_EXI:
        {
            v->exeundum = VERUM;
            frange;
        }
        ordinarius:
        {
            si (   k >= SCIDULARII_ACTIO_ROTA
                && k <= SCIDULARII_ACTIO_ROTA_ULTIMA)
            {
                _rotam_movere(v, (k - SCIDULARII_ACTIO_ROTA) / II,
                    (k - SCIDULARII_ACTIO_ROTA) % II == ZEPHYRUM ? -1.0f
                    : 1.0f);
            }
            frange;     /* cetera per _iterata_curare */
        }
    }
}

interior vacuum
_actiones_curare (
    ScidulariumVisus* v)
{
             Ligamina* l = &v->ligamina;
    ModeramenIntentum  sinister;
    ModeramenIntentum  dexter;
                  i32  k;

    sinister  = ligamina_baculus(l);
    dexter    = moderamen_lusor_intentum_dexter(&l->lusor);
    v->axis_x  = ligamina_axis(l, SCIDULARII_ACTIO_SINISTRORSUM,
        SCIDULARII_ACTIO_DEXTRORSUM, _coerce(sinister.dextrorsum
        + dexter.dextrorsum, -1.0f, 1.0f));
    v->axis_y  = ligamina_axis(l, SCIDULARII_ACTIO_SURSUM,
        SCIDULARII_ACTIO_DEORSUM,
        _coerce(-sinister.sursum - dexter.sursum, -1.0f, 1.0f));
    si (v->axis_x * v->axis_x + v->axis_y
        * v->axis_y > 0.05f)
    {
        v->baculo = VERUM;
    }
    per (k = ZEPHYRUM; k < SCIDULARII_ACTIONES; k++)
    {
        si (!ligamina_ictum(l, k))
        {
            perge;
        }
        _actionem_agere(v, k);
    }
}


/* ==================================================
 * Gradus
 * ================================================== */

interior vacuum
_gradi (
    ScidulariumVisus* v,
       f32  secundae)
{
    ScidulariumVisusLiber* s       = _liber(v);
                      i32  gradus  = (i32)(secundae / 0.01f) + I;
                      b32  meta;
                      i32  k;

    dum (v->rotula >= 1.0f || v->rotula <= -1.0f)
    {
        _paginam_petere(v, v->rotula > 0.0f ? I : -1);
        v->rotula += v->rotula > 0.0f ? -1.0f : 1.0f;
    }
    _propinquam_componere(v);
    _libros_gradi(v, secundae);
    _rotas_curare(v, secundae);
    per (k = ZEPHYRUM; k < gradus; k++)
    {
        _propinquam_gradi(v, secundae / (f32)gradus);
    }
    s = _liber(v);
    si (!v->baculo && v->mus_adest)
    {
        i32 sub = _locus_sub_indicatore(v);

        si (sub < SCIDULARII_LOCI_LIBRI && !v->propinqua.adest)
        {
            s->electus = sub;
        }
        meta = sub < SCIDULARII_LOCI_LIBRI;
    }
    alioquin
    {
        meta = v->baculo;
    }
    meta = meta && liber_locus_patet(&s->liber, s->electus)
        && s->liber.apertus && s->liber.tegumentum >= 1.0f
        && !v->propinqua.adest && !v->mutatur
        && liber_quiescit(&s->liber);
    s->pictus.electus     = s->electus;
    s->pictus.electi_vis  = _coerce(s->pictus.electi_vis + (meta ? 6.0f
        : -9.0f) * secundae, 0.0f, 0.85f);
}


interior vacuum
_monita_pingere (
    ScidulariumVisus* v,
                 f32  secundae)
{
    constans ScidulariumVisusLiber* s = _liber(v);
                               i32  petitum;
                               f32  c[IV];

    petitum = (v->propinqua.adest ? SCIDULARII_MONITUM_SCIDULA
        : s->liber.apertus ? SCIDULARII_MONITUM_PAGINAE
        : SCIDULARII_MONITUM_CLAUSUM)
        + (v->baculo ? I : ZEPHYRUM);
    si (petitum != v->monitum || v->mutatur)
    {
        v->moniti_vis -= secundae * 5.0f;
        si (v->moniti_vis <= 0.0f)
        {
            v->moniti_vis  = 0.0f;
            v->monitum     = petitum;
        }
    }
    alioquin
    {
        v->moniti_vis = _coerce(v->moniti_vis + secundae
            * 3.0f, 0.0f, 1.0f);
    }
    si (   v->moniti_vis > 0.0f && titulum_schirmi_parare(
        &v->tituli, &v->monita[v->monitum],
        TEXTUS_MONITORUM[v->optiones.in_ludo ? I
            : ZEPHYRUM][v->monitum], v->altitudo / XLV))
    {
        c[ZEPHYRUM]  = 0.95f;
        c[I]         = 0.91f;
        c[II]        = 0.82f;
        c[III]       = 0.8f * v->moniti_vis;
        titulum_schirmi_pingere(&v->tituli,
            &v->monita[v->monitum], (f32)v->latitudo
            * 0.5f, (f32)v->altitudo * 0.968f, 1.0f, c);
    }
}

/* rotae super monitum, dum liber clausus est */
interior vacuum
_rotas_pingere (
    ScidulariumVisus* v)
{
    character textus[CCLVI];
          f32 c[IV];

    si (   !v->tempta || v->mutatur
        || _liber(v)->liber.apertus)
    {
        redde;
    }
    sprintf(textus, "1 2  ink %+.2f      3 4  specks %.1f      "
        "5 6  outline %.1f      7 8  depth %.2f      0  reset      "
        "R  read again", (f64)v->rotae[SCIDULARII_ROTA_ATRAMENTUM],
        (f64)v->rotae[SCIDULARII_ROTA_GRANA],
        (f64)v->rotae[SCIDULARII_ROTA_LINEA],
        (f64)v->rotae[SCIDULARII_ROTA_PRESSURA]);
    /* titulus textum per locum suum agnoscit: mutatus solvendus est */
    si (strcmp(textus, v->textus_rotarum) != ZEPHYRUM)
    {
        titulum_schirmi_solvere(&v->tituli,
            &v->titulus_rotarum);
        strcpy(v->textus_rotarum, textus);
    }
    si (titulum_schirmi_parare(&v->tituli,
        &v->titulus_rotarum, v->textus_rotarum,
        v->altitudo / XLV))
    {
        c[ZEPHYRUM]  = 0.98f;
        c[I]         = 0.86f;
        c[II]        = 0.58f;
        c[III]       = 0.95f;
        titulum_schirmi_pingere(&v->tituli,
            &v->titulus_rotarum, (f32)v->latitudo * 0.5f,
            (f32)v->altitudo * 0.925f, 1.0f, c);
    }
}

interior vacuum
_scaenam_pingere (
    ScidulariumVisus* v,
                 f32  secundae)
{
    ScidulariumLiberPictus* visi = (ScidulariumLiberPictus*)
        piscina_allocare(v->quadri, SCIDULARII_LIBRI * magnitudo(
        ScidulariumLiberPictus));
                     ScidulariumPropinqua  p = v->propinqua;
                    ScidulariumVisusLiber* s = _liber(v);
                                      i32  n = ZEPHYRUM;

    visi[n++] = s->pictus;
    si (v->lapsus > 0.0f)
    {
        visi[n++] = v->libri[(v->activus + I) % SCIDULARII_LIBRI]
            ->pictus;
    }
    /* dum textura magna legitur, parva ostenditur */
    si (p.adest && p.frons.ansa == ZEPHYRUM)
    {
        p.frons = s->pictus.frontes[v->locus];
    }
    si (!scidularium_pingere(&v->pictura, visi, n, &p,
        &v->oculus, v->latitudo, v->altitudo))
    {
        v->fractum = VERUM;
    }
    si (imagines_schirmi_incipere(&v->imagines, v->latitudo,
        v->altitudo))
    {
        _monita_pingere(v, secundae);
        _rotas_pingere(v);
    }
}


/* ==================================================
 * Paratio
 * ================================================== */

/* via ex radice vocantis */
interior constans character*
_ex_radice (
       ScidulariumVisus* v,
     constans character* via)
{
    character* tota;

    si (!v->optiones.radix)
    {
        redde via;
    }
    tota = (character*)piscina_allocare(v->piscina,
        strlen(v->optiones.radix) + strlen(via) + II);
    sprintf(tota, "%s/%s", v->optiones.radix, via);
    redde tota;
}

constans ScidulariumLingua SCIDULARII_LINGUAE[SCIDULARII_LIBRI] = {
    { "latina", "New Latin card" },
    { "iaponica", "New Japanese card" },
    { "cambrica", "New Welsh card" }
};

interior b32
_libros_legere (
    ScidulariumVisus* v)
{
    constans character* latina = v->optiones.fontes[ZEPHYRUM]
        ? v->optiones.fontes[ZEPHYRUM]
        : _ex_radice(v, VIA_LATINAE);
             character via[BIBLIOTHECA_RERUM_VIA_MAXIMA];
             character index[SCIDULARII_VIA];
                   i32 k;

    per (k = ZEPHYRUM; k < SCIDULARII_LIBRI; k++)
    {
        ScidulariumVisusLiber* s = (ScidulariumVisusLiber*)
            piscina_allocare_ordinatum(v->piscina, magnitudo(*s), VIII);
        constans character* fons = v->optiones.fontes[k];

        si (!s)
        {
            redde FALSUM;
        }
        memset(s, ZEPHYRUM, magnitudo(*s));
        v->libri[k] = s;
        sprintf(index, "scidulae/%s.stml",
            SCIDULARII_LINGUAE[k].lingua);
        si (!scidularium_indicem_legere(&s->index,
            _ex_radice(v, index), v->piscina))
        {
            fprintf(stderr, "scidularium: %s: %s\n", index,
                s->index.causa);
            redde FALSUM;
        }
        si (!fons)
        {
            /* fons plenus extra arborem est; sine eo sectus, cui
             * litterae quaedam desunt */
            constans character* sectus = _ex_radice(v, s->index.fons);

            fons = s->index.fons_plenus[ZEPHYRUM] != ZEPHYRUM
                && bibliotheca_rerum_invenire(v->bibliotheca,
                    BIBLIOTHECA_RERUM_COMMUNIA, s->index.fons_plenus,
                    sectus, via, (i32)magnitudo(via)) ? via : sectus;
        }
        si (!scidularii_typos_aperire(&s->typi, fons, latina,
            v->piscina))
        {
            fprintf(stderr, "scidularium: cannot read the font %s (run"
                " from the repository root)\n", fons);
            redde FALSUM;
        }
        _picturas_quaerere(v, s);
        (vacuum)liber_initiare(&s->liber, s->index.foliorum);
        s->pictus.liber       = &s->liber;
        s->pictus.latus       = k == ZEPHYRUM ? 0.0f : LATUS_ABSENTIS;
        s->pictus.absens      = SCIDULARII_LOCUS_NULLUS;
        s->pictus.permutatus  = SCIDULARII_LOCUS_NULLUS;
        memcpy(s->pictus.corium, s->index.corium,
            magnitudo(s->index.corium));
    }
    redde VERUM;
}

vacuum
scidularium_visum_destruere (
    ScidulariumVisus* v)
{
    i32 k;

    opifices_destruere(v->opifices);
    per (k = ZEPHYRUM; k < SCIDULARII_LIBRI; k++)
    {
        si (v->libri[k])
        {
            scidularii_typos_claudere(&v->libri[k]->typi);
        }
    }
    tituli_schirmi_destruere(&v->tituli);
    si (v->officina)
    {
        piscina_destruere(v->officina);
    }
    si (v->quadri)
    {
        piscina_destruere(v->quadri);
    }
    memset(v, ZEPHYRUM, magnitudo(*v));
}

b32
scidularium_visum_creare (
                     ScidulariumVisus* v,
    constans ScidulariumVisusOptiones* optiones,
                              Piscina* piscina)
{
    memset(v, ZEPHYRUM, magnitudo(*v));
    v->optiones     = *optiones;
    v->piscina      = piscina;
    v->pictrix      = optiones->pictrix;
    v->bibliotheca  = optiones->bibliotheca;
    v->iterata      = SCIDULARII_ACTIONES;
    v->tempta       = optiones->tempta;
    v->quadri       = piscina_generare_dynamicum("scidularium.quadri",
        CCLVI * M);
    v->officina     = piscina_generare_dynamicum("scidularium.officina",
        IV * M * M);
    memcpy(v->rotae, ROTARUM_INITIA, magnitudo(v->rotae));
    si (   !v->quadri || !v->officina
        || !ligamina_initiare(&v->ligamina, LIGAMINA, LIGAMINUM,
               SCIDULARII_ACTIONES)
        || !_libros_legere(v)
        || !tituli_schirmi_initiare(&v->tituli, v->piscina, v->quadri,
               optiones->fontes[ZEPHYRUM] ? optiones->fontes[ZEPHYRUM]
               : _ex_radice(v, VIA_LATINAE)))
    {
        scidularium_visum_destruere(v);
        redde FALSUM;
    }
    scidularium_visum_inventa_ponere(v);
    redde VERUM;
}

interior vacuum
_titulum_petere (
    ScidulariumVisus* v,
                 i32  liber)
{
 ScidulariumVisusLiber* s = v->libri[liber];
    ScidulariumPetitio  petitio;
                chorda  fontes[SCIDULARII_OPERIS_FONTES];

    piscina_vacare(v->officina);
    memset(&petitio, ZEPHYRUM, magnitudo(petitio));
    memset(fontes, ZEPHYRUM, magnitudo(fontes));
    petitio.genus             = SCIDULARII_OPUS_TITULI;
    petitio.latitudo          = 2048u;
    petitio.altitudo          = 512u;
    fontes[ZEPHYRUM].mensura  = 2048u * 512u * IV;
    fontes[ZEPHYRUM].datum    = _pixela_parare(v, 2048u, 512u);
    si (   !fontes[ZEPHYRUM].datum || !scidularii_titulum_componere(
        &s->typi, s->index.titulus, 2048u, 512u,
            fontes[ZEPHYRUM].datum, v->officina))
    {
        redde;
    }
    _opus_mittere(v, SCIDULARII_META_TITULI, liber, ZEPHYRUM, ZEPHYRUM,
        s->index.titulus, &petitio, fontes);
}

/* partes: imagines, machina, deinde quae in fila mittuntur: materiae,
 * mensae, chartae, cuiusque libri titulus, ornamenta, tegumenta;
 * ultima exspectat donec omnia messa sint */
#define PARS_IMAGINUM   ZEPHYRUM
#define PARS_MACHINAE   I
#define PARS_MATERIAE   II
#define PARS_MENSARUM   III
#define PARS_CHARTARUM  IV
#define PARS_LIBRORUM   V
#define PARTES_LIBRI    III
#define PARS_ULTIMA     (PARS_LIBRORUM \
    + PARTES_LIBRI * SCIDULARII_LIBRI)
#define PARTIUM         (PARS_ULTIMA + I)

b32
scidularium_visum_paratum (
    constans ScidulariumVisus* v)
{
    redde v->paratio >= PARTIUM;
}

b32
scidularium_visum_imagines_licent (
    constans ScidulariumVisus* v)
{
    redde v->paratio > PARS_IMAGINUM && !v->fractum;
}

vacuum
scidularium_visum_frontem_petere (
    ScidulariumVisus* v,
                 i32  liber,
                 i32  locus,
                 i32  latus)
{
    _frontem_petere(v, SCIDULARII_META_VOCANTIS, liber, locus, ZEPHYRUM,
        latus);
}

vacuum
scidularium_visum_opera_curare (
    ScidulariumVisus* v)
{
    (vacuum)_opus_metere(v, FALSUM);
}

interior vacuum
_partem_libri_petere (
    ScidulariumVisus* v,
                 i32  liber,
                 i32  pars)
{
    si (pars == ZEPHYRUM)
    {
        _titulum_petere(v, liber);
    }
    alioquin si (pars == I)
    {
        _ornamenta_petere(v, liber);
    }
    alioquin
    {
        _typaria_petere(v, liber, SCIDULARII_TYPARIA);
    }
}

/* corium et mensae domus: generantur, non leguntur */
interior vacuum
_materias_petere (
    ScidulariumVisus* v)
{
    ScidulariumPetitio petitio;
                chorda fontes[SCIDULARII_OPERIS_FONTES];
                   i32 k;

    memset(&petitio, ZEPHYRUM, magnitudo(petitio));
    memset(fontes, ZEPHYRUM, magnitudo(fontes));
    petitio.genus = SCIDULARII_OPUS_CORII;
    _opus_mittere(v, SCIDULARII_META_CORII, ZEPHYRUM, ZEPHYRUM,
        ZEPHYRUM, "corium", &petitio, fontes);
    per (k = ZEPHYRUM; k < SCIDULARII_MENSAE; k++)
    {
        petitio.genus = k == SCIDULARII_MENSA_LIGNUM
            ? SCIDULARII_OPUS_LIGNI : SCIDULARII_OPUS_TOFI;
        _opus_mittere(v, SCIDULARII_META_MENSAE, ZEPHYRUM, ZEPHYRUM, k,
            "mensa", &petitio, fontes);
    }
}

/* omnia adsunt: quid initio eligatur */
interior vacuum
_initia_eligere (
    ScidulariumVisus* v)
{
    i32 k;

    si (v->refectum)
    {
        v->pictura.mensa = v->mensa_electa % v->pictura.mensarum;
        per (k = ZEPHYRUM; k < SCIDULARII_LIBRI; k++)
        {
            ScidulariumVisusLiber* s = v->libri[k];

            _typarium_eligere(s, s->typarium < s->typariorum
                ? s->typarium : ZEPHYRUM);
            _chartam_eligere(v, s, s->charta);
        }
        redde;
    }
    v->pictura.mensa = v->optiones.mensa == SCIDULARII_MENSA_NULLA
        ? v->mensa_prima : v->optiones.mensa % v->pictura.mensarum;
    per (k = ZEPHYRUM; k < SCIDULARII_LIBRI; k++)
    {
        ScidulariumVisusLiber* s = v->libri[k];

        _typarium_eligere(s, v->optiones.tegumentum < s->typariorum
            ? v->optiones.tegumentum : ZEPHYRUM);
        /* suum cuique libro initium */
        _chartam_eligere(v, s, v->optiones.charta > ZEPHYRUM
            ? v->optiones.charta - I : k == ZEPHYRUM ? ZEPHYRUM : I);
        s->pictus.lineare   = v->optiones.lineare;
        s->pictus.pressura  = v->rotae[SCIDULARII_ROTA_PRESSURA];
    }
}

b32
scidularium_visum_parare (
    ScidulariumVisus* v)
{
    si (v->fractum || scidularium_visum_paratum(v))
    {
        redde FALSUM;
    }
    (vacuum)_opus_metere(v, FALSUM);
    si (v->fractum)
    {
        redde FALSUM;
    }
    /* exitus nondum messi memoriam tenent: pauci simul */
    si (v->operum >= OPERA_SIMUL && v->paratio < PARS_ULTIMA)
    {
        redde VERUM;
    }
    commutatio (v->paratio)
    {
        casus PARS_IMAGINUM:
        {
            v->fractum = !imagines_schirmi_initiare(&v->imagines,
                v->pictrix);
            tituli_schirmi_ligare(&v->tituli, &v->imagines);
            frange;
        }
        casus PARS_MACHINAE:
        {
            v->fractum = !scidularium_picturam_creare(&v->pictura,
                v->pictrix, v->piscina);
            frange;
        }
        casus PARS_MATERIAE:
        {
            _materias_petere(v);
            si (v->opifices)
            {
                /* lusor solum limen videt: operarii gradu ordinario */
                opifices_summittere(v->opifices, FALSUM);
            }
            frange;
        }
        casus PARS_MENSARUM:
        {
            _mensas_petere(v);
            frange;
        }
        casus PARS_CHARTARUM:
        {
            _chartas_petere(v);
            frange;
        }
        casus PARS_ULTIMA:
        {
            si (_onerantur(v))
            {
                redde !v->fractum;
            }
            _initia_eligere(v);
            si (v->opifices)
            {
                opifices_summittere(v->opifices, VERUM);
            }
            frange;
        }
        ordinarius:
        {
            _partem_libri_petere(v, (v->paratio - PARS_LIBRORUM)
                / PARTES_LIBRI, (v->paratio - PARS_LIBRORUM)
                % PARTES_LIBRI);
            frange;
        }
    }
    v->paratio++;
    piscina_vacare(v->officina);
    redde !v->fractum && !scidularium_visum_paratum(v);
}

vacuum
scidularium_visum_inventa_ponere (
    ScidulariumVisus* v)
{
    i32 b;
    i32 k;

    si (!v->optiones.inventa)
    {
        redde;
    }
    per (b = ZEPHYRUM; b < SCIDULARII_LIBRI; b++)
    {
        per (k = ZEPHYRUM; k < SCIDULARII_LOCI_LIBRI; k++)
        {
            Scidula* scidula = &v->libri[b]->index.loculi[k
                / SCIDULARII_LOCULI][k % SCIDULARII_LOCULI];
      ScidulaStatus status;

            si (scidula->id[ZEPHYRUM] == '\0')
            {
                perge;
            }
            status = v->optiones.inventa(v->optiones.contextus, b,
                scidula) ? SCIDULA_INVENTA : SCIDULA_IGNOTA;
            si (status != scidula->status)
            {
                scidula->status = status;
                _loci_texturas_solvere(v, v->libri[b], k);
            }
        }
    }
}

vacuum
scidularium_visum_librum_ponere (
    ScidulariumVisus* v,
                 i32  liber)
{
    i32 k;

    v->activus  = liber % SCIDULARII_LIBRI;
    v->mutatur  = FALSUM;
    v->lapsus   = 0.0f;
    per (k = ZEPHYRUM; k < SCIDULARII_LIBRI; k++)
    {
        v->libri[k]->pictus.latus = k == v->activus ? 0.0f
            : LATUS_ABSENTIS;
    }
}

vacuum
scidularium_visum_aperturam_ponere (
    ScidulariumVisus* v,
                 i32  apertura)
{
    ScidulariumVisusLiber* s = _liber(v);

    liber_ponere(&s->liber, apertura, VERUM);
    s->electus = liber_locum_accommodare(&s->liber, ZEPHYRUM);
}


/* ==================================================
 * Iussa vocantis
 * ================================================== */

vacuum
scidularium_visum_eventum (
    ScidulariumVisus* v,
    constans Eventus* e,
                 i32  latitudo,
                 i32  altitudo)
{
    (vacuum)ligamina_eventum_accipere(&v->ligamina, e);
    si (v->latitudo > ZEPHYRUM)          /* oculus iam positus est */
    {
        _murem_accipere(v, e, latitudo, altitudo);
    }
}

vacuum
scidularium_visum_notitiam (
             ScidulariumVisus* v,
    constans ModeramenNotitia* notitia)
{
    ligamina_notitiam_accipere(&v->ligamina, notitia);
}

vacuum
scidularium_visum_murem_ponere (
    ScidulariumVisus* v,
                 f32  x,
                 f32  y)
{
    v->mus_x = x;
    v->mus_y = y;
    _murem_movere(v);
}

vacuum
scidularium_visum_murem_premere (
    ScidulariumVisus* v)
{
    _murem_premere(v);
}

vacuum
scidularium_visum_murem_solvere (
    ScidulariumVisus* v)
{
    _murem_solvere(v);
}

vacuum
scidularium_visum_actionem (
    ScidulariumVisus* v,
    ScidulariumActio  actio)
{
    si (   actio >= SCIDULARII_ACTIO_PRIOR
        && actio <= SCIDULARII_ACTIO_DEXTRORSUM
        && actio != SCIDULARII_ACTIO_LIBER)
    {
        _actionem_iteratam_agere(v, (i32)actio);
        redde;
    }
    _actionem_agere(v, (i32)actio);
}

i32
scidularium_visum_locus (
    constans ScidulariumVisus* v)
{
    redde _locus_sub_indicatore(v);
}

/* liber clausus a dextra dorsi iacet: oculus eum sequitur */
interior vacuum
_oculum_ponere (
    ScidulariumVisus* v,
                 f32  secundae)
{
    f32 apertum = v->mutatur && v->lapsus > 0.0f ? 0.0f
        : _lenis(_liber(v)->liber.tegumentum);
    f32 clausum = 1.0f - apertum;

    /* manus librum clausum paulum gyrat, ut lux in auro currat */
    v->gyrus  += ((v->baculo ? v->axis_x * 0.5f : v->mus_adest
        ? v->mus_x - 0.5f : 0.0f) * GYRI_AMPLITUDO - v->gyrus)
        * _coerce(secundae * 5.0f, 0.0f, 1.0f);
    v->oculus  = scidularium_oculum_ponere(stereometria_vector(11.5f
        * clausum, 2.0f * clausum, 0.4f + 0.9f * clausum),
        (GYRUS_CLAUSI + v->optiones.gyrus + v->gyrus) * clausum, 0.36f
        + (0.30f + (v->mus_adest ? (v->mus_y - 0.5f) * 0.45f : 0.0f))
        * clausum, v->latitudo, v->altitudo);
}

vacuum
scidularium_visum_agere (
    ScidulariumVisus* v,
                 f32  secundae,
                 i32  latitudo,
                 i32  altitudo)
{
    f32 x = v->axis_x;
    f32 y = v->axis_y;

    _actiones_curare(v);
    si (v->optiones.ipse)
    {
        v->axis_x = x;
        v->axis_y = y;
        v->baculo = VERUM;
    }
    piscina_vacare(v->quadri);
    v->mundi     += secundae;
    v->latitudo  = latitudo;
    v->altitudo  = altitudo;
    (vacuum)_opus_metere(v, FALSUM);
    (vacuum)_texturas_curare(v);
    _oculum_ponere(v, secundae);
    si (!v->optiones.ipse)
    {
        _iterata_curare(v, secundae);
    }
    _gradi(v, secundae);
}

vacuum
scidularium_visum_pingere (
    ScidulariumVisus* v,
                 f32  secundae)
{
    _scaenam_pingere(v, secundae);
}

vacuum
scidularium_visum_scidulas_solvere (
    ScidulariumVisus* v)
{
    i32 b;
    i32 k;

    _propinquam_solvere(v);
    per (b = ZEPHYRUM; b < SCIDULARII_LIBRI; b++)
    {
        per (k = ZEPHYRUM; k < SCIDULARII_LOCI_LIBRI; k++)
        {
            _loci_texturas_solvere(v, v->libri[b], k);
        }
    }
}

vacuum
scidularium_visum_solvere (
    ScidulariumVisus* v)
{
    i32 k;

    si (!v->pictrix || !v->libri[ZEPHYRUM])
    {
        redde;
    }
    _opera_omnia_abicere(v);
    scidularium_visum_scidulas_solvere(v);
    _chartas_solvere(v);
    titulum_schirmi_solvere(&v->tituli, &v->titulus_rotarum);
    per (k = ZEPHYRUM; k < SCIDULARII_MONITA; k++)
    {
        titulum_schirmi_solvere(&v->tituli, &v->monita[k]);
    }
    per (k = ZEPHYRUM; k < SCIDULARII_LIBRI; k++)
    {
        _texturam_solvere(v, &v->libri[k]->pictus.titulus);
        _typaria_solvere(v, v->libri[k]);
    }
    scidularium_picturam_solvere(&v->pictura);
    imagines_schirmi_solvere(&v->imagines);
    v->paratio = ZEPHYRUM;
}

vacuum
scidularium_visum_restituere (
    ScidulariumVisus* v)
{
    si (scidularium_visum_paratum(v))
    {
        v->refectum      = VERUM;
        v->mensa_electa  = v->pictura.mensa;
    }
    scidularium_visum_solvere(v);
}

vacuum
scidularium_visum_locum_ponere (
    ScidulariumVisus* v,
                 i32  liber,
                 i32  locus)
{
    ScidulariumVisusLiber* s;
                      i32  apertura = (locus / SCIDULARII_LOCULI + I)
                          / II;

    _propinquam_solvere(v);
    v->propinqua.adest = FALSUM;
    si (v->activus != liber % SCIDULARII_LIBRI)
    {
        scidularium_visum_librum_ponere(v, liber);
    }
    s            = _liber(v);
    s->apertura  = apertura;
    liber_ponere(&s->liber, apertura, VERUM);
    s->electus = liber_locum_accommodare(&s->liber, locus);
}
