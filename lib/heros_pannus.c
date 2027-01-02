/* heros_pannus.c - vide heros_pannus.h */

#include "heros_pannus.h"
#include "heros.h"
#include "heros_corpus.h"
#include "heros_unicornis.h"
#include "heros_vestiarium.h"
#include <math.h>
#include <string.h>

#define SUTURA     0.03f
/* quanta altitudine circa punctum membrum mensum sit */
#define FASCIA     0.10f
/* quanto membrum pictum tabulam superet ut ipsum valeat; genu vulpis
 * 1.075 est, et tunica eius cum tabula probata */
#define CRASSIUS   1.09f
/* quanto vestis latior ut truncus quoque latior credatur */
#define LAXIOR     1.06f
#define CINGULUM_Y 1.60f
#define COXA_Y     1.22f
#define GENU_Y     0.70f
#define GENU_LENITAS  0.30f

/* unitates fabricae (heros.h), latus sinistrum; @par: et dextrum.
 * a: y z radius; b: y z radius */
nomen structura {
    i32 articulus;
    b32 par;
    f32 x;
    f32 a[III];
    f32 b[III];
    f32 latus;
} Moles;

/* res in panno iacens, unitates fabricae; vide PannusStatuaInnixum */
nomen structura {
    i32 articulus;
    f32 medium[III];
    f32 foras[III];
    f32 dimidia_alta;
    f32 dimidia_lata;
    f32 limes;               /* 0: nulla */
} Res;

/* quae figura vestem ferat */
nomen structura {
    constans Moles* moles;
               i32  molium;
               i32  nodi[PANNUS_NODI_MAXIMI];
               i32  nodorum;
               i32  ordines;
               i32  columnae;   /* cuiusque nodi */
               f32  medium_z;
               f32  vagatio;    /* pars ordinariae: vestis brevis minus
                                 * vagatur */
               f32 recessus;   /* item */
               b32 humi;       /* vide PannusStatuaForma */
               Res res;
               f32 latitudo;   /* ad summas lacinias, ut secta est */
               b32 longa;      /* et tibias tangit, sine stola */
               b32 bracae;     /* tubi duo: femora, deinde tibiae */
               b32 togata;     /* toga unicornis: retia dantur */
} Habitus;

hic_manens constans Moles MOLES_PROCYONIS[] = {
    { HEROIS_CORPUS, FALSUM, 0.0f, { 1.62f, 0.0f, 0.35f },
        { 1.28f, 0.0f, 0.36f }, 1.28f },
    { HEROIS_CRUS_SINISTRUM, VERUM, 0.285f, { 1.28f, 0.0f, 0.345f },
        { 0.78f, 0.0f, 0.300f }, 0.80f },
    { HEROIS_TIBIA_SINISTRA, VERUM, 0.285f, { 0.76f, 0.0f, 0.336f },
        { 0.50f, 0.01f, 0.330f }, 0.95f },
    { HEROIS_CAUDA_APEX, FALSUM, 0.0f, { 1.12f, -0.37f, 0.150f },
        { 0.74f, -0.64f, 0.250f }, 1.0f },
    { HEROIS_CAUDA_APEX, FALSUM, 0.0f, { 0.74f, -0.64f, 0.250f },
        { 0.37f, -1.04f, 0.225f }, 1.0f }
};

/* lana sub tunica, deinde bracae latae */
hic_manens constans Moles MOLES_FUNGI[] = {
    { HEROIS_CORPUS, FALSUM, 0.0f, { 1.80f, 0.03f, 0.490f },
        { 1.28f, 0.02f, 0.515f }, 1.15f },
    { HEROIS_CRUS_SINISTRUM, VERUM, 0.262f, { 1.22f, 0.0f, 0.360f },
        { 0.86f, 0.0f, 0.385f }, 0.72f },
    { HEROIS_TIBIA_SINISTRA, VERUM, 0.235f, { 0.76f, 0.0f, 0.110f },
        { 0.36f, 0.0f, 0.095f }, 1.0f }
};

/* interula, crura nuda; pedes longi oram stolae pulsant */
hic_manens constans Moles MOLES_CUNICULAE[] = {
    { HEROIS_CORPUS, FALSUM, 0.0f, { 1.62f, -0.01f, 0.355f },
        { 1.32f, -0.01f, 0.375f }, 1.17f },
    { HEROIS_CRUS_SINISTRUM, VERUM, 0.225f, { 1.10f, 0.0f, 0.195f },
        { 0.74f, 0.0f, 0.145f }, 0.90f },
    { HEROIS_TIBIA_SINISTRA, VERUM, 0.225f, { 0.70f, 0.0f, 0.140f },
        { 0.24f, 0.0f, 0.125f }, 0.95f },
    { HEROIS_PES_SINISTER, VERUM, 0.225f, { 0.13f, 0.0f, 0.130f },
        { 0.10f, 0.27f, 0.125f }, 1.0f }
};

/* crura nuda sub praecinctorio; cauda inter oras posteriores exit */
hic_manens constans Moles MOLES_SALAMANDRAE[] = {
    { HEROIS_CORPUS, FALSUM, 0.0f, { 1.58f, 0.0f, 0.385f },
        { 1.30f, 0.0f, 0.380f }, 1.12f },
    { HEROIS_CRUS_SINISTRUM, VERUM, 0.225f, { 1.14f, 0.0f, 0.205f },
        { 0.74f, 0.0f, 0.160f }, 0.90f },
    { HEROIS_TIBIA_SINISTRA, VERUM, 0.225f, { 0.70f, 0.0f, 0.155f },
        { 0.24f, 0.0f, 0.135f }, 0.95f },
    { HEROIS_CAUDA, FALSUM, 0.0f, { 1.45f, -0.31f, 0.290f },
        { 0.95f, -0.58f, 0.320f }, 1.0f }
};

/* crura sub bracis latis; femora ante tibias (vide heros_pannus_creare) */
hic_manens constans Moles MOLES_BRACARUM[] = {
    { HEROIS_CRUS_SINISTRUM, VERUM, 0.225f, { 1.14f, 0.0f, 0.185f },
        { 0.74f, 0.0f, 0.150f }, 0.90f },
    { HEROIS_TIBIA_SINISTRA, VERUM, 0.225f, { 0.70f, 0.0f, 0.145f },
        { 0.24f, 0.0f, 0.125f }, 0.95f }
};

/* toga ipsa sub pallio: conus quem solum pallium tangit */
hic_manens constans Moles TOGA = {
    HEROIS_CORPUS, FALSUM, 0.0f, { 1.90f, -0.01f, 0.290f },
    { 0.20f, -0.08f, 0.640f }, 1.12f
};
/* pallium latius vagatur quam ora togae */
#define PALLII_VAGATIO   2.4f

#define NUMERUS(tabula)  \
    ((i32)(magnitudo(tabula) / magnitudo((tabula)[ZEPHYRUM])))

hic_manens constans Habitus PROCYON = {
    MOLES_PROCYONIS, NUMERUS(MOLES_PROCYONIS),
    { HEROIS_LACINIA_SINISTRA, HEROIS_LACINIA_DEXTRA, 0, 0 }, II, VII,
    X, -0.05f, 1.0f, 1.0f, FALSUM,
    { 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f },
    0.61f, FALSUM, FALSUM, FALSUM
};
/* pera: facies interior (heros_fungus.c) */
hic_manens constans Habitus FUNGUS = {
    MOLES_FUNGI, NUMERUS(MOLES_FUNGI),
    { HEROIS_LACINIA_SINISTRA, HEROIS_LACINIA_DEXTRA, 0, 0 }, II, VII,
    X, -0.05f, 0.60f, 0.60f, FALSUM,
    { HEROIS_PERA, { 0.767f, 1.215f, 0.02f }, { 1.0f, 0.13f, 0.0f },
        0.20f, 0.32f, 0.25f }, 0.71f, FALSUM, FALSUM, FALSUM
};
/* columnae in ipsis rugis: inter rariores tibia exiret. Recessus
 * parvus: stola plena manet. Cauda rotunda in ea sedet */
hic_manens constans Habitus CUNICULA = {
    MOLES_CUNICULAE, NUMERUS(MOLES_CUNICULAE),
    { HEROIS_STOLA_ANTERIOR, HEROIS_LACINIA_SINISTRA,
        HEROIS_STOLA_POSTERIOR, HEROIS_LACINIA_DEXTRA }, IV, IX, IX,
    -0.04f, 1.0f, 0.50f, VERUM,
    { HEROIS_CAUDA, { 0.0f, 1.64f, -0.47f }, { 0.0f, 0.0f, -1.0f },
        0.16f, 0.17f, 0.20f }, 0.51f, FALSUM, FALSUM, FALSUM
};

/* stola eadem, sed nodi caudae tricam ferunt: nihil in panno iacet */
hic_manens constans Habitus UNICORNIS = {
    MOLES_CUNICULAE, NUMERUS(MOLES_CUNICULAE),
    { HEROIS_STOLA_ANTERIOR, HEROIS_LACINIA_SINISTRA,
        HEROIS_STOLA_POSTERIOR, HEROIS_LACINIA_DEXTRA }, IV, IX, IX,
    -0.04f, 1.0f, 0.50f, VERUM,
    { 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f },
    0.47f, FALSUM, FALSUM, VERUM
};

hic_manens constans Habitus SALAMANDRA = {
    MOLES_SALAMANDRAE, NUMERUS(MOLES_SALAMANDRAE),
    { HEROIS_LACINIA_SINISTRA, HEROIS_LACINIA_DEXTRA, 0, 0 }, II, VIII,
    X, 0.0f, 1.6f, 0.60f, VERUM,
    { 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f },
    0.49f, FALSUM, FALSUM, FALSUM
};


hic_manens constans Habitus BRACAE = {
    MOLES_BRACARUM, NUMERUS(MOLES_BRACARUM),
    { HEROIS_LACINIA_SINISTRA, HEROIS_LACINIA_DEXTRA, 0, 0 }, II, XIII,
    XI, 0.0f, 0.35f, 0.60f, FALSUM,
    { 0, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f },
    0.0f, FALSUM, VERUM, FALSUM
};

/* index nodi; nodorum si abest */
interior i32
_nodus (
    constans Statua* statua,
    constans chorda* tituli,
                i32  articulus)
{
    i32 k;

    si (!tituli)
    {
        redde statua->nodorum == (i32)HEROIS_ARTICULI ? articulus
            : statua->nodorum;
    }
    per (k = ZEPHYRUM; k < statua->nodorum; k++)
    {
        si (chorda_aequalis_literis(tituli[k],
            heros_articuli_titulus(articulus)))
        {
            redde k;
        }
    }
    redde statua->nodorum;
}

/* proportiones figurae; ordinariae si nodi alieni aut alio ordine sunt
 * (figura empta) */
interior vacuum
_corpus (
         HerosCorpus* c,
     constans Statua* statua,
     constans chorda* tituli)
{
    HerosProportiones p;
                  i32 k;

    heros_proportiones_ordinariae(&p);
    (vacuum)heros_corpus_computare(c, &p);
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        si (_nodus(statua, tituli, k) != k)
        {
            redde;
        }
    }
    (vacuum)heros_corpus_ex_statua(c, statua);
}

/* punctum corporis communis in figura quiescente, unitates statuae */
interior StereometriaVector
_punctum (
    constans HerosCorpus* c,
                     i32  articulus,
      StereometriaVector  p)
{
    redde stereometria_scalare(heros_corpus_punctum(c, (s32)articulus,
        p), c->scala);
}

/* quanto radius circa  in animali latior sit quam in communi */
interior f32
_ratio_radii (
    constans HerosCorpus* c,
                     i32  articulus,
      StereometriaVector  p)
{
    StereometriaVector q = p;

    si (c->commune)
    {
        redde 1.0f;
    }
    q.x += 0.1f;
    redde stereometria_longitudo(stereometria_subtrahere(
        heros_corpus_punctum(c, (s32)articulus, q),
        heros_corpus_punctum(c, (s32)articulus, p))) * 10.0f;
}

/* qualis vestis sit ipsae laciniae produnt; figurae alienae nodi
 * tantum. Pera in quolibet animali pannum premit */
interior vacuum
_habitus (
                  Habitus* h,
         constans  Statua* statua,
     constans HerosCorpus* corpus,
                      i32  stola,
                      i32  pera,
                      i32  rutabulum,
                      b32  trica)
{
    HerosVestisForma v;
                 f32 lata;

    heros_vestem_agnoscere(&v, statua, corpus);
    si (v.bracae)
    {
        *h           = BRACAE;
        h->latitudo  = 1.0f;
        redde;
    }
    si (!v.adest)
    {
        v.stola   = heros_nodus_pingitur(statua, stola);
        v.longa   = heros_nodus_pingitur(statua, rutabulum);
        v.clausa  = v.longa || heros_nodus_pingitur(statua, pera);
    }
    *h = v.stola ? trica ? UNICORNIS
        : CUNICULA : !v.clausa ? PROCYON : v.longa
        ? SALAMANDRA : FUNGUS;
    si (!v.stola)
    {
        h->res = heros_nodus_pingitur(statua, pera) ? FUNGUS.res
            : PROCYON.res;
    }
    lata = h->latitudo * _ratio_radii(corpus, (i32)HEROIS_CORPUS,
        stereometria_vector(0.0f, CINGULUM_Y, 0.0f));
    h->longa = v.longa && !v.stola;
    h->latitudo = v.latitudo > lata * LAXIOR ? v.latitudo / lata
        : 1.0f;
}

/* radius membri ut vere pictum est, circa @p, ut capsulae: @latus
 * ut in PannusMembrum. Os quod non pingitur: 0 */
interior f32
_radius_pictus (
    constans HerosCorpus* c,
         constans Statua* statua,
                     i32  nodus,
                     i32  articulus,
      StereometriaVector  p,
                     f32  latus)
{
    constans StatuaRete* r;
     StereometriaVector  sedes = stereometria_scalare(
         c->loci[articulus], c->scala);
                    f32 summus = 0.0f;
                    i32 j;
                    i32 k;

    si (   nodus >= statua->nodorum || statua->nodi[nodus].rete
        < ZEPHYRUM)
    {
        redde 0.0f;
    }
    r = &statua->retia[statua->nodi[nodus].rete];
    per (j = r->pars_prima; j < r->pars_prima + r->partium; j++)
    {
        per (k = ZEPHYRUM; k < statua->partes[j].indicum; k++)
        {
            constans f32* v = statua->positiones + (memoriae_index)III
                * statua->indices[statua->partes[j].index_primus + k];
                     f32 x = (v[ZEPHYRUM] + sedes.x - p.x) / latus;
                     f32 y = v[I] + sedes.y - p.y;
                     f32 z = v[II] + sedes.z - p.z;

            si (y < -FASCIA * c->scala || y > FASCIA * c->scala)
            {
                perge;
            }
            x       = (f32)sqrt((f64)(x * x + z * z));
            summus  = x > summus ? x : summus;
        }
    }
    redde summus;
}

/* quantum membrum pictum inter extrema sua ultra capsulam tumeat; I:
 * nusquam */
interior f32
_tumor (
           constans HerosCorpus* c,
                constans Statua* statua,
                            i32  nodus,
                            i32  articulus,
         constans PannusMembrum* m)
{
    constans StatuaRete* r;
     StereometriaVector  sedes = stereometria_scalare(
         c->loci[articulus], c->scala);
                    f32 summus = 1.0f;
                    i32 j;
                    i32 k;

    si (   nodus >= statua->nodorum || statua->nodi[nodus].rete
        < ZEPHYRUM || m->a.y - m->b.y < 0.0001f)
    {
        redde 1.0f;
    }
    r = &statua->retia[statua->nodi[nodus].rete];
    per (j = r->pars_prima; j < r->pars_prima + r->partium; j++)
    {
        per (k = ZEPHYRUM; k < statua->partes[j].indicum; k++)
        {
            constans f32* v = statua->positiones + (memoriae_index)III
                * statua->indices[statua->partes[j].index_primus + k];
                     f32 t = (m->a.y - v[I] - sedes.y) / (m->a.y
                         - m->b.y);
                     f32 x = (v[ZEPHYRUM] + sedes.x - m->a.x
                         + (m->a.x - m->b.x) * t) / m->latus;
                     f32 z = v[II] + sedes.z - m->a.z
                         + (m->a.z - m->b.z) * t;

            si (t > 0.0f && t < 1.0f)
            {
                x = (f32)sqrt((f64)(x * x + z * z)) / (m->radius_a
                    + (m->radius_b - m->radius_a) * t);
                summus = x > summus ? x : summus;
            }
        }
    }
    redde summus;
}

/* retia unicornis data, non secta */
nomen structura {
    StereometriaVector toga[IV][LXXXI];
    StereometriaVector pallium[LXXXI];
    StereometriaVector pendens[LXXXI];
                   f32 iacentes[PANNUS_NODI_MAXIMI * IX];
} Retia;

/* plagae togae consutae: puncta orarum ipsa eadem, ne rimae pateant */
interior vacuum
_togam_dare (
    constans HerosCorpus* c,
       PannusStatuaForma* f,
                   Retia* r)
{
    hic_manens constans i32 OSSA_TOGAE[IV] = {
        HEROIS_STOLA_ANTERIOR, HEROIS_LACINIA_SINISTRA,
        HEROIS_STOLA_POSTERIOR, HEROIS_LACINIA_DEXTRA
    };
    i32 g;
    i32 k;

    per (g = ZEPHYRUM; g < IV; g++)
    {
        per (k = ZEPHYRUM; k < LXXXI; k++)
        {
            r->toga[g][k] = _punctum(c, OSSA_TOGAE[g],
                heros_unicornis_toga(g, k / HEROIS_TOGAE_COLUMNAE, k
                    % HEROIS_TOGAE_COLUMNAE));
        }
        f->retia[g] = r->toga[g];
    }
}

/* pallium plaga ultima fit; toga membrum solius pallii */
interior vacuum
_pallium_addere (
       constans HerosCorpus* c,
          PannusStatuaForma* f,
        PannusStatuaMembrum* m,
                      Retia* r)
{
    i32 o;
    i32 k;

    per (o = ZEPHYRUM; o < f->ordines; o++)
    {
        f32 ordo = (f32)(o * (HEROIS_SYRMATIS_ORDINES - I))
            / (f32)(f->ordines - I);

        per (k = ZEPHYRUM; k < f->columnae; k++)
        {
            /* angulo crescente: a tergo sinistra dextram praecedit */
            f32 latus = 1.0f - 2.0f * (f32)k / (f32)(f->columnae - I);

            r->pallium[o * f->columnae + k] = _punctum(c,
                HEROIS_PALLIUM, heros_unicornis_syrma(ordo, latus));
            r->pendens[o * f->columnae + k] = _punctum(c,
                HEROIS_PALLIUM, heros_unicornis_syrma_pendens(ordo,
                    latus));
        }
        r->iacentes[f->nodorum * f->ordines + o] = ordo
            >= (f32)HEROIS_SYRMATIS_SOLUM ? 1.0f : 0.0f;
    }
    f->retia[f->nodorum]       = r->pallium;
    f->pendentia[f->nodorum]   = r->pendens;
    f->vagationes[f->nodorum]  = PALLII_VAGATIO;
    f->iacentes                = r->iacentes;
    m->sola                    = ++f->nodorum;
    m->forma.a = _punctum(c, TOGA.articulus, stereometria_vector(0.0f,
        TOGA.a[ZEPHYRUM], TOGA.a[I]));
    m->forma.b = _punctum(c, TOGA.articulus, stereometria_vector(0.0f,
        TOGA.b[ZEPHYRUM], TOGA.b[I]));
    m->forma.radius_a  = TOGA.a[II] * c->scala;
    m->forma.radius_b  = TOGA.b[II] * c->scala;
    m->forma.latus     = TOGA.latus;
}

/* radius tabulae, nisi membrum pictum manifeste crassius est */
interior f32
_radius (
    f32 tabulae,
    f32 pictus)
{
    redde pictus > tabulae * CRASSIUS ? pictus : tabulae;
}

PannusStatua*
heros_pannus_creare (
            Piscina* piscina,
    constans Statua* statua,
    constans chorda* tituli)
{
    PannusStatuaMembrum membra[PANNUS_MEMBRA_MAXIMA];
      PannusStatuaForma f;
                Habitus h;
            HerosCorpus c;
                    f32 s;
                    i32 k;
                    i32 j;
                    i32 n = ZEPHYRUM;
                    i32 pallium;
                  Retia retia;

    si (!piscina || !statua)
    {
        redde NIHIL;
    }
    _corpus(&c, statua, tituli);
    s = c.scala;
    memset(&f, ZEPHYRUM, magnitudo(f));
    _habitus(&h, statua, &c, _nodus(statua, tituli,
        (i32)HEROIS_STOLA_ANTERIOR), _nodus(statua, tituli,
            (i32)HEROIS_PERA), _nodus(statua, tituli,
                (i32)HEROIS_RUTABULUM), heros_tricam_gerit(
                    statua, _nodus(statua, tituli, (i32)HEROIS_CAUDA),
                    _nodus(statua, tituli, (i32)HEROIS_CAUDA_CUSPIS),
                    _nodus(statua, tituli,
                        (i32)HEROIS_BRACCHIUM_SINISTRUM)));
    si (h.res.limes > 0.0f)
    {
        constans Res* q = &h.res;

        f.innixum.nodus   = _nodus(statua, tituli, q->articulus);
        f.innixum.medium  = _punctum(&c, q->articulus,
            stereometria_vector(q->medium[ZEPHYRUM], q->medium[I],
                q->medium[II]));
        f.innixum.foras = stereometria_normalizare(stereometria_vector(
            q->foras[ZEPHYRUM], q->foras[I], q->foras[II]));
        f.innixum.dimidia_alta  = q->dimidia_alta * s;
        f.innixum.dimidia_lata  = q->dimidia_lata * s;
        f.innixum.limes         = q->limes * s;
    }
    per (k = ZEPHYRUM; k < h.molium; k++)
    {
        constans Moles* o = &h.moles[k];

        per (j = ZEPHYRUM; j < (o->par ? II : I)
            && n < PANNUS_MEMBRA_MAXIMA; j++)
        {
                           f32 x   = j ? -o->x : o->x;
                           i32 os  = o->articulus + j;
            StereometriaVector a = stereometria_vector(x,
                o->a[ZEPHYRUM],
                o->a[I]);
            StereometriaVector b = stereometria_vector(x,
                o->b[ZEPHYRUM],
                o->b[I]);

            /* os dextrum sinistrum sequitur (heros.h) */
            membra[n].nodus    = _nodus(statua, tituli, os);
            membra[n].sola     = h.bracae ? I + j : ZEPHYRUM;
            membra[n].forma.a  = _punctum(&c, os, a);
            membra[n].forma.b  = _punctum(&c, os, b);
            membra[n].forma.radius_a  = o->a[II] * s
                * _ratio_radii(&c, os, a);
            membra[n].forma.radius_b  = o->b[II] * s
                * _ratio_radii(&c, os, b);
            membra[n].forma.latus     = o->latus;
            /* truncus tabulae manet: caro sub veste latet */
            si (os == (i32)HEROIS_CORPUS)
            {
                membra[n].forma.radius_a *= h.latitudo;
                membra[n].forma.radius_b *= h.latitudo;
            }
            /* pes longus est, non crassus: tabulae manet */
            si (   os != (i32)HEROIS_CORPUS && os
                != (i32)HEROIS_CAUDA_APEX && o->articulus
                != (i32)HEROIS_PES_SINISTER)
            {
                membra[n].forma.radius_a = _radius(
                    membra[n].forma.radius_a, _radius_pictus(&c,
                        statua, membra[n].nodus, os, membra[n].forma.a,
                            o->latus));
                membra[n].forma.radius_b = _radius(
                    membra[n].forma.radius_b, _radius_pictus(&c,
                        statua, membra[n].nodus, os, membra[n].forma.b,
                            o->latus));
                si (h.longa)
                {
                    f32 tumor = _tumor(&c, statua, membra[n].nodus, os,
                        &membra[n].forma);

                    membra[n].forma.radius_a *= tumor;
                    membra[n].forma.radius_b *= tumor;
                }
            }
            n++;
        }
    }
    per (k = ZEPHYRUM; k < h.nodorum; k++)
    {
        f.nodi[k] = _nodus(statua, tituli, h.nodi[k]);
    }
    f.tubi = h.bracae;
    per (k = ZEPHYRUM; h.bracae && k < II; k++)
    {
        f.superius[k] = k;
        f.inferius[k] = II + k;
    }
    f.flexus   = _punctum(&c, (i32)HEROIS_TIBIA_SINISTRA,
        stereometria_vector(0.0f, GENU_Y, 0.0f)).y;
    f.coxa     = _punctum(&c, (i32)HEROIS_CRUS_SINISTRUM,
        stereometria_vector(0.0f, COXA_Y, 0.0f)).y;
    f.lenitas   = GENU_LENITAS * s;
    f.nodorum   = h.nodorum;
    f.sedes     = _nodus(statua, tituli, (i32)HEROIS_CORPUS);
    f.ordines   = h.ordines;
    f.columnae  = h.columnae;
    f.medium = stereometria_vector(0.0f, 0.0f,
        h.medium_z * s);
    f.sutura     = SUTURA * s;
    f.humi       = h.humi;
    f.membra     = membra;
    f.membrorum  = n;
    f.mores      = pannus_mores_ordinarii();
    /* vestis infra coxas cum cruribus crescit: et via eius */
    f.mores.vagatio   *= h.vagatio * (c.p.crura > 1.0f ? c.p.crura
        : 1.0f);
    f.mores.recessus  *= h.recessus;
    pallium           = _nodus(statua, tituli, (i32)HEROIS_PALLIUM);
    si (h.togata)
    {
        _togam_dare(&c, &f, &retia);
        f.consuta     = VERUM;
        f.margo_soli  = 0.035f * s;
    }
    si (   h.togata && heros_nodus_pingitur(statua, pallium)
        && n < PANNUS_MEMBRA_MAXIMA)
    {
        memset(retia.iacentes, ZEPHYRUM, magnitudo(retia.iacentes));
        f.nodi[f.nodorum]  = pallium;
        membra[n].nodus    = f.sedes;
        _pallium_addere(&c, &f, &membra[n], &retia);
        f.membrorum = ++n;
    }
    /* nodus qui abest ibi agnoscitur */
    redde pannus_statua_creare(piscina, statua, &f);
}

b32
heros_pannus_sine_solo (
    constans Statua* statua,
                s32  cyclus)
{
    hic_manens constans character* constans AERII[] = {
        "fall", "tread_water", "breaststroke", "wall_hang", "wall_grab",
        "climb", "wall_shuffle_left", "wall_shuffle_right",
        "wall_lunge_up", "ledge_climb"
    };
    i32 k;

    si (!statua || cyclus < 0 || (i32)cyclus >= statua->cyclorum)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < (i32)(magnitudo(AERII) / magnitudo(
        AERII[ZEPHYRUM])); k++)
    {
        si (chorda_aequalis_literis(statua->cycli[cyclus].titulus,
            AERII[k]))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}
