/* heros_corpus.c - vide heros_corpus.h */

#include "heros_corpus.h"
#include <string.h>

/* corpus commune (heros.c) */
#define TALUS_Y   0.18f
#define COXA_Y    1.20f
#define UMERUS_Y  2.36f
#define COLLUM_Y  2.52f
#define PROPORTIONUM  ((i32)(magnitudo(HerosProportiones)  \
    / magnitudo(f32)))

nomen enumeratio {
    MODUS_TRUNCUS = ZEPHYRUM,
    MODUS_CAPUT,
    MODUS_BRACCHIUM,
    MODUS_MANUS,
    MODUS_CRUS,
    MODUS_PES,
    MODUS_CAUDA,
    MODUS_IN_MANU,         /* rigidum, a carpo pendet */
    MODUS_RIGIDUM          /* rigidum, a trunco */
} Modus;

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

/* @cardo: articulus cuius locus rem rigidam trahit */
interior Modus
_modus (
    s32  articulus,
    i32* cardo)
{
    *cardo = (i32)articulus;
    commutatio ((HeroisArticulus)articulus)
    {
        casus HEROIS_CAPUT:
        casus HEROIS_PILLEUS:
        casus HEROIS_OCULUS_SINISTER:
        casus HEROIS_OCULUS_DEXTER:
        casus HEROIS_AURIS_SINISTRA:
        casus HEROIS_AURIS_DEXTRA:
        casus HEROIS_MANDIBULA:
        casus HEROIS_PERSPICILLA:
        casus HEROIS_PETASI_APEX:
            redde MODUS_CAPUT;
        casus HEROIS_BRACCHIUM_SINISTRUM:
        casus HEROIS_ANTEBRACCHIUM_SINISTRUM:
        casus HEROIS_SINUS_SINISTER:
            *cardo = (i32)HEROIS_BRACCHIUM_SINISTRUM;
            redde MODUS_BRACCHIUM;
        casus HEROIS_BRACCHIUM_DEXTRUM:
        casus HEROIS_ANTEBRACCHIUM_DEXTRUM:
        casus HEROIS_SINUS_DEXTER:
            *cardo = (i32)HEROIS_BRACCHIUM_DEXTRUM;
            redde MODUS_BRACCHIUM;
        casus HEROIS_MANUS_SINISTRA:
        casus HEROIS_MANUS_DEXTRA:
            redde MODUS_MANUS;
        casus HEROIS_CRUS_SINISTRUM:
        casus HEROIS_TIBIA_SINISTRA:
            *cardo = (i32)HEROIS_CRUS_SINISTRUM;
            redde MODUS_CRUS;
        casus HEROIS_CRUS_DEXTRUM:
        casus HEROIS_TIBIA_DEXTRA:
            *cardo = (i32)HEROIS_CRUS_DEXTRUM;
            redde MODUS_CRUS;
        casus HEROIS_PES_SINISTER:
        casus HEROIS_PES_DEXTER:
            redde MODUS_PES;
        casus HEROIS_CAUDA:
        casus HEROIS_CAUDA_APEX:
        casus HEROIS_CAUDA_CUSPIS:
            *cardo = (i32)HEROIS_CAUDA;
            redde MODUS_CAUDA;
        casus HEROIS_BACULUM:
        casus HEROIS_SCINTILLA:
            *cardo = (i32)HEROIS_BACULUM;
            redde MODUS_IN_MANU;
        casus HEROIS_RUTABULUM:
            redde MODUS_IN_MANU;
        casus HEROIS_FAVILLA:
        casus HEROIS_FLAMMA:
            *cardo = (i32)HEROIS_FAVILLA;
            redde MODUS_RIGIDUM;
        casus HEROIS_SARCINA:
        casus HEROIS_SACCUS:
        casus HEROIS_PATINA:
        casus HEROIS_BACULUM_SARCINAE:
            *cardo = (i32)HEROIS_SARCINA;
            redde MODUS_RIGIDUM;
        casus HEROIS_PERA:
            redde MODUS_RIGIDUM;
        ordinarius:
            redde MODUS_TRUNCUS;
    }
}

interior f32
_trunci_y (
    constans HerosCorpus* c,
                     f32  y)
{
    si (y <= TALUS_Y)
    {
        redde y * c->p.pedes;
    }
    si (y <= COXA_Y)
    {
        redde c->talus_y + (y - TALUS_Y) * c->p.crura;
    }
    redde c->coxa_y + (y - COXA_Y) * c->p.truncus;
}

interior StereometriaVector
_trunci (
    constans HerosCorpus* c,
      StereometriaVector  p)
{
    f32 u     = (p.y - COXA_Y) / (UMERUS_Y - COXA_Y);
    f32 lata;

    u     = u < 0.0f ? 0.0f : u > 1.0f ? 1.0f : u;
    lata  = (c->p.coxae + (c->p.umeri - c->p.coxae) * u) * c->p.ambitus;
    redde _v(p.x * lata, _trunci_y(c, p.y), p.z * c->p.ambitus);
}

/* @r ab articulo communi, per axes ductum, ad @sedem novam */
interior StereometriaVector
_circa (
    StereometriaVector sedes,
    StereometriaVector p,
    StereometriaVector r,
                   f32 x,
                   f32 y,
                   f32 z)
{
    redde _v(sedes.x + (p.x - r.x) * x, sedes.y + (p.y - r.y) * y,
        sedes.z + (p.z - r.z) * z);
}

interior StereometriaVector
_carpus (
    constans HerosCorpus* c,
                     b32  dexter)
{
    StereometriaVector u = heros_articuli_locus(dexter
        ? HEROIS_BRACCHIUM_DEXTRUM : HEROIS_BRACCHIUM_SINISTRUM);

    redde _circa(_trunci(c, u), heros_articuli_locus(dexter
        ? HEROIS_MANUS_DEXTRA : HEROIS_MANUS_SINISTRA), u, c->p.membra,
        c->p.bracchia, c->p.membra);
}

vacuum
heros_proportiones_ordinariae (
    HerosProportiones* p)
{
    p->statura         = 1.0f;
    p->crura           = 1.0f;
    p->bracchia        = 1.0f;
    p->truncus         = 1.0f;
    p->umeri           = 1.0f;
    p->coxae           = 1.0f;
    p->ambitus         = 1.0f;
    p->membra          = 1.0f;
    p->caput           = 1.0f;
    p->manus           = 1.0f;
    p->pedes           = 1.0f;
    p->cauda           = 1.0f;
    p->caudae_ambitus  = 1.0f;
}

StereometriaVector
heros_corpus_punctum (
    constans HerosCorpus* c,
                     s32  articulus,
      StereometriaVector  punctum)
{
    StereometriaVector r;
    StereometriaVector s;
                   i32 cardo;
                   f32 m = c->p.membra;

    si (   c->commune || articulus < ZEPHYRUM
        || articulus >= (s32)HEROIS_ARTICULI)
    {
        redde punctum;
    }
    commutatio (_modus(articulus, &cardo))
    {
        casus MODUS_CAPUT:
            r = heros_articuli_locus(HEROIS_CAPUT);
            redde _circa(_trunci(c, r), punctum, r, c->p.caput,
                c->p.caput, c->p.caput);
        casus MODUS_BRACCHIUM:
            r = heros_articuli_locus(cardo);
            /* umerus ipse rotundus manet, infra eum os producitur */
            redde _circa(_trunci(c, r), punctum, r, m, punctum.y > r.y
                ? m : c->p.bracchia, m);
        casus MODUS_MANUS:
            r = heros_articuli_locus(cardo);
            redde _circa(_carpus(c, articulus
                == (s32)HEROIS_MANUS_DEXTRA), punctum, r, c->p.manus,
                c->p.manus, c->p.manus);
        casus MODUS_IN_MANU:
            r = heros_articuli_locus((i32)heros_articuli_parens(cardo));
            s = heros_articuli_locus(cardo);
            s = _circa(_carpus(c, cardo == (i32)HEROIS_BACULUM), s, r,
                c->p.manus, c->p.manus, c->p.manus);
            redde _circa(s, punctum, heros_articuli_locus(cardo), 1.0f,
                1.0f, 1.0f);
        casus MODUS_CRUS:
            r = heros_articuli_locus(cardo);
            s = _trunci(c, r);
            si (punctum.y > r.y)
            {
                redde _circa(s, punctum, r, m, m, m);
            }
            redde _v(s.x + (punctum.x - r.x) * m, _trunci_y(c,
                punctum.y), s.z + (punctum.z - r.z) * m);
        casus MODUS_PES:
            r    = heros_articuli_locus(cardo);
            s    = _trunci(c, heros_articuli_locus(cardo
                == (i32)HEROIS_PES_DEXTER ? HEROIS_CRUS_DEXTRUM
                : HEROIS_CRUS_SINISTRUM));
            s.y  = c->talus_y;
            redde _circa(s, punctum, r, c->p.pedes, c->p.pedes,
                c->p.pedes);
        casus MODUS_CAUDA:
            r = heros_articuli_locus(cardo);
            redde _circa(_trunci(c, r), punctum, r, c->p.caudae_ambitus,
                c->p.cauda, c->p.cauda);
        casus MODUS_RIGIDUM:
            r = heros_articuli_locus(cardo);
            redde _circa(_trunci(c, r), punctum, r, 1.0f, 1.0f, 1.0f);
        ordinarius:   /* MODUS_TRUNCUS */
            redde _trunci(c, punctum);
    }
}

StereometriaVector
heros_corpus_deformator (
        constans vacuum* ctx,
                    s32  articulus,
     StereometriaVector  punctum)
{
    redde heros_corpus_punctum((constans HerosCorpus*)ctx, articulus,
        punctum);
}

b32
heros_corpus_computare (
                HerosCorpus* c,
constans HerosProportiones* p)
{
    HerosMensurae m;
              f32 v[XX];
              b32 bene = VERUM;
              i32 k;

    heros_mensurae(&m);
    memset(c, ZEPHYRUM, magnitudo(*c));
    c->p = *p;
    memcpy(v, p, magnitudo(*p));
    c->commune = VERUM;
    per (k = ZEPHYRUM; k < PROPORTIONUM; k++)
    {
        /* NaN quoque recusatur */
        si (!(   v[k] >= HEROS_PROPORTIO_MINIMA
              && v[k] <= HEROS_PROPORTIO_MAXIMA))
        {
            bene = FALSUM;
        }
        si (k && (v[k] < 1.0f || v[k] > 1.0f))
        {
            c->commune = FALSUM;
        }
    }
    si (!bene)
    {
        heros_proportiones_ordinariae(&c->p);
        c->commune = VERUM;
    }
    c->scala     = m.scala * c->p.statura;
    c->talus_y   = TALUS_Y * c->p.pedes;
    c->coxa_y    = c->talus_y + (COXA_Y - TALUS_Y) * c->p.crura;
    c->collum_y  = c->coxa_y + (COLLUM_Y - COXA_Y) * c->p.truncus;
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        c->loci[k] = heros_corpus_punctum(c, (s32)k,
            heros_articuli_locus(k));
    }
    redde bene;
}

interior f32
_ratio (
    f32 a,
    f32 b)
{
    redde b > 0.0001f || b < -0.0001f ? a / b : 1.0f;
}

b32
heros_corpus_ex_statua (
         HerosCorpus* c,
     constans Statua* statua)
{
    StereometriaVector l[HEROIS_ARTICULI];
    StereometriaVector o;
     HerosProportiones p;
                   f32 scala;
                   i32 k;
                   s32 parens;
                   b32 trica;

    heros_proportiones_ordinariae(&p);
    (vacuum)heros_corpus_computare(c, &p);
    si (!statua || statua->nodorum != (i32)HEROIS_ARTICULI)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        si (statua->nodi[k].parens != heros_articuli_parens(k))
        {
            redde FALSUM;
        }
    }
    /* virga rigida est: longitudo eius unitatem prodit */
    scala = stereometria_longitudo(
        statua->nodi[HEROIS_SCINTILLA].translatio)
        / HEROIS_VIRGAE_LONGITUDO;
    si (scala <= 0.0f)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        l[k] = _v(0.0f, 0.0f, 0.0f);
        per (parens = (s32)k; parens >= ZEPHYRUM;
            parens = statua->nodi[parens].parens)
        {
            l[k] = stereometria_addere(l[k], stereometria_scalare(
                statua->nodi[parens].translatio, 1.0f / scala));
        }
    }
    o          = heros_articuli_locus(HEROIS_CAUDA);
    /* trica supra umeros nascitur et ambitum mentitur: tum focale, quod
     * truncum sequitur */
    trica      = l[HEROIS_CAUDA].y > l[HEROIS_BRACCHIUM_SINISTRUM].y;
    p.ambitus  = trica ? _ratio(l[HEROIS_FOCALE].z,
        heros_articuli_locus(HEROIS_FOCALE).z)
        : _ratio(l[HEROIS_CAUDA].z, o.z);
    p.statura  = scala / c->scala;
    p.pedes    = l[HEROIS_PES_SINISTER].y / TALUS_Y;
    p.crura    = (l[HEROIS_CRUS_SINISTRUM].y - l[HEROIS_PES_SINISTER].y)
        / (COXA_Y - TALUS_Y);
    p.truncus  = (l[HEROIS_CAPUT].y - l[HEROIS_CRUS_SINISTRUM].y)
        / (COLLUM_Y - COXA_Y);
    p.coxae    = _ratio(l[HEROIS_CRUS_SINISTRUM].x,
        heros_articuli_locus(
        HEROIS_CRUS_SINISTRUM).x) / p.ambitus;
    p.umeri = _ratio(l[HEROIS_BRACCHIUM_SINISTRUM].x,
        heros_articuli_locus(HEROIS_BRACCHIUM_SINISTRUM).x) / p.ambitus;
    p.bracchia = _ratio(l[HEROIS_BRACCHIUM_SINISTRUM].y
        - l[HEROIS_MANUS_SINISTRA].y, heros_articuli_locus(
            HEROIS_BRACCHIUM_SINISTRUM).y - heros_articuli_locus(
                HEROIS_MANUS_SINISTRA).y);
    p.caput = _ratio(l[HEROIS_PILLEUS].y - l[HEROIS_CAPUT].y,
        heros_articuli_locus(HEROIS_PILLEUS).y - COLLUM_Y);
    p.manus = _ratio(l[HEROIS_MANUS_DEXTRA].y - l[HEROIS_BACULUM].y,
        heros_articuli_locus(HEROIS_MANUS_DEXTRA).y
            - heros_articuli_locus(HEROIS_BACULUM).y);
    p.cauda = trica ? 1.0f : _ratio(l[HEROIS_CAUDA].y
        - l[HEROIS_CAUDA_APEX].y, o.y
        - heros_articuli_locus(HEROIS_CAUDA_APEX).y);
    {
        /* rotunda ad millesimas: divisio et additio corpus commune
         * paulum turbant */
        f32 v[XX];

        memcpy(v, &p, magnitudo(p));
        per (k = ZEPHYRUM; k < PROPORTIONUM; k++)
        {
            si (v[k] > 0.0f && v[k] < 100.0f)
            {
                v[k] = (f32)(i32)(v[k] * 1000.0f + 0.5f) / 1000.0f;
            }
        }
        memcpy(&p, v, magnitudo(p));
    }
    si (!heros_corpus_computare(c, &p))
    {
        redde FALSUM;
    }
    si (!c->commune)
    {
        /* cauda longa flexus suos ubi vult habet */
        si (trica)
        {
            c->loci[HEROIS_CAUDA] = l[HEROIS_CAUDA];
        }
        c->loci[HEROIS_CAUDA_APEX]    = l[HEROIS_CAUDA_APEX];
        c->loci[HEROIS_CAUDA_CUSPIS]  = l[HEROIS_CAUDA_CUSPIS];
    }
    redde VERUM;
}
