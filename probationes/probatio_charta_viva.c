/* probatio_charta_viva.c - charta insulae per tesseras: suturae nullae,
 * exitus idem quotcumque operarii sint, tessera iterum picta ut
 * semel tota notitia data esset (charta_insulae.h, charta_viva.h) */

#include "latina.h"
#include "ambulator_silva.h"
#include "ambulator_sedes.h"
#include "ambulator_viae.h"
#include "charta_insulae.h"
#include "charta_viva.h"
#include "credo.h"
#include "fenestra_tempus.h"
#include "opifices.h"
#include "orbis.h"
#include "orbis_terrenum.h"
#include "piscina.h"
#include "terrenum.h"
#include <stdio.h>
#include <string.h>

#define INSULA_LATUS  CCLVI
#define SEMEN         XXI
#define LINEA         (CHARTA_TESSERA * IV)
#define VIAE_PUNCTA   XXIV
#define QUADRA_MAXIMA 100000
#define MEDIA         256

nomen structura {
       OrbisMundus  mundus;
     TerrenumRegio  regio;
     OrbisTerrenum* orbis;
    AmbulatorSedes  sedes;
     AmbulatorViae  viae;
        ChartaFons  fons;
} Insula;

interior b32
_insulam_parare (
     Piscina* piscina,
      Insula* i)
{
      constans character* vitium = NIHIL;
     AmbulatorSedesMores  mores;

    i->mundus = orbis_mundus(SEMEN);
    i->mundus.formula.insulae_latus = INSULA_LATUS;
    i->regio = ambulator_regio(SEMEN, TERRENUM_PLAGA_PINETUM);
    i->orbis   = orbis_terrenum_insulam_parare(piscina, &i->mundus,
        INSULA_LATUS + XXXII, &i->regio, &vitium);
    si (!i->orbis)
    {
        printf("insula: %s\n", vitium ? vitium : "deest");
        redde FALSUM;
    }
    mores = ambulator_sedes_mores_ordinarii(SEMEN, INSULA_LATUS);
    (vacuum)ambulator_sedes_parare(&i->sedes, piscina, i->orbis, &mores,
        &i->regio);
    /* viae quoque tesseras transeunt */
    si (   !ambulator_vias_parare(&i->viae, piscina, i->orbis,
               &i->regio, INSULA_LATUS, VERUM, NIHIL)
        || !ambulator_vias_regioni_dare(&i->viae, &i->regio)
        || i->viae.viae->viarum < V)
    {
        printf("insula: viae desunt\n");
        redde FALSUM;
    }
    memset(&i->fons, ZEPHYRUM, magnitudo(i->fons));
    i->fons.regio = &i->regio;
    i->fons.orbis = i->orbis;
    i->fons.semen = SEMEN;
    i->fons.latus = INSULA_LATUS;
    redde VERUM;
}

/* via per insulam, unitates: flectit, ne recta tantum probetur */
interior vacuum
_viae_punctum (
     s32  k,
     f32* x,
     f32* z)
{
    f32 u = (f32)k / (f32)(VIAE_PUNCTA - I);

    *x = -1300.0f + 2000.0f * u;
    *z = 900.0f - 1700.0f * u * u;
}

interior vacuum
_silvas_legere (
 constans ChartaSilva** omnes,
                  s32   n,
                  s32   tx,
                  s32   ty,
 constans ChartaSilva** novem)
{
    s32 k;

    per (k = ZEPHYRUM; k < (s32)CHARTA_VICINIA; k++)
    {
        s32 x = tx + k % III - I;
        s32 y = ty + k / III - I;

        novem[k] = x < ZEPHYRUM || y < ZEPHYRUM || x >= n || y >= n
            ? NIHIL : omnes[y * n + x];
    }
}

/* fenestra media inter quattuor tesseras eosdem octetos dat */
interior s32
_suturam_scrutari (
    constans ChartaConsilium* consilium,
      constans ChartaNotitia* notitia,
        constans ChartaSilva** silvae,
                         s32  tx,
                         s32  ty)
{
                    Piscina* p = piscina_generare_dynamicum("sutura",
                        (memoriae_index)XXXII * MXXIV * MXXIV);
       constans ChartaSilva* novem[CHARTA_VICINIA];
                      Imago  partes[IV];
                      Imago  media;
                        s32  n = charta_consilii_latus(consilium);
                        s32  discrepant = ZEPHYRUM;
                        s32  y;
                        s32  k;

    CREDO_NECESSE(p != NIHIL);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        _silvas_legere(silvae, n, tx + (k & I), ty + (k >> I), novem);
        partes[k] = charta_tesseram_facere(p, consilium, notitia, novem,
            tx + (k & I), ty + (k >> I));
        CREDO_NECESSE(partes[k].pixela != NIHIL);
    }
    _silvas_legere(silvae, n, tx, ty, novem);
    media = charta_fenestram_facere(p, consilium, notitia, novem,
        tx * CHARTA_TESSERA + MEDIA, ty * CHARTA_TESSERA + MEDIA);
    CREDO_NECESSE(media.pixela != NIHIL);
    per (y = ZEPHYRUM; y < CHARTA_TESSERA; y++)
    {
        per (k = ZEPHYRUM; k < II; k++)
        {
            constans Imago* q = &partes[(y >= MEDIA ? II : ZEPHYRUM)
                + k];
                       s32 v = (y + MEDIA) % CHARTA_TESSERA;

            s32 x;
            s32 prima   = -I;
            s32 ultima  = -I;
            s32 maxima  = ZEPHYRUM;

            per (x = ZEPHYRUM; x < MEDIA * IV; x++)
            {
                s32 a = (s32)media.pixela[(y * CHARTA_TESSERA + k
                    * MEDIA) * IV + x];
                s32 b = (s32)q->pixela[(v * CHARTA_TESSERA + (I - k)
                    * MEDIA) * IV + x];

                si (a != b)
                {
                    prima   = prima < ZEPHYRUM ? x / IV : prima;
                    ultima  = x / IV;
                    maxima  = a - b > maxima ? a - b : b - a > maxima
                        ? b - a : maxima;
                }
            }
            si (prima >= ZEPHYRUM)
            {
                /* locus differentiae in charta tota: causam ostendit */
                discrepant++;
                printf("sutura %d,%d: versus %d, a %d ad %d, maxima"
                    " %d\n", tx, ty, ty * CHARTA_TESSERA + MEDIA + y,
                    tx * CHARTA_TESSERA + MEDIA + k * MEDIA + prima,
                    tx * CHARTA_TESSERA + MEDIA + k * MEDIA + ultima,
                    maxima);
            }
        }
    }
    piscina_destruere(p);
    redde discrepant;
}

/* ambulatio tota; opera in fine finita */
interior ChartaViva*
_ambulare (
    CredoContextus* c,
           Insula*  i,
         Opifices*  o)
{
    ChartaViva* v = charta_vivam_creare(c->piscina, o, &i->fons, I);
           f32  x = 0.0f;
           f32  z = 0.0f;
           s32  quadra = ZEPHYRUM;
           s32  k;

    CREDO_NECESSE(v != NIHIL);
    per (k = ZEPHYRUM; k < VIAE_PUNCTA; k++)
    {
        _viae_punctum(k, &x, &z);
        (vacuum)charta_vivam_curare(v, x, z);
        /* ordo operum cum itinere miscetur: tesserae saepe iterantur */
        si (k % V == IV)
        {
            OpificesNumeri n;

            fac
            {
                fenestra_dormire(M);
                opifices_numeri(o, &n);
            } dum (n.exspectantia + n.laborantia > ZEPHYRUM);
        }
    }
    dum (!charta_viva_quieta(v) && quadra < QUADRA_MAXIMA)
    {
        OpificesNumeri n;

        opifices_numeri(o, &n);
        si (n.operarii > ZEPHYRUM)
        {
            fenestra_dormire(M);
        }
        (vacuum)charta_vivam_curare(v, x, z);
        quadra++;
    }
    CREDO_VERUM(charta_viva_quieta(v));
    redde v;
}

interior vacuum
_sectio_suturae (
    CredoContextus* c)
{
                    Insula   i;
              ChartaFundus*  fundus;
           ChartaConsilium*  consilium;
      constans ChartaSilva** silvae;
             ChartaNotitia   notitia;
                       s32   gradus;
                       s32   k;

    CREDO_NECESSE(_insulam_parare(c->piscina, &i));
    fundus = charta_fundum_facere(c->piscina, &i.fons);
    CREDO_NECESSE(fundus != NIHIL);
    charta_notitiam_vacare(&notitia);
    CREDO_VERUM(charta_notitia_videre(fundus, &notitia, 0.0f, 0.0f));
    /* idem locus nihil novi dat */
    CREDO_FALSUM(charta_notitia_videre(fundus, &notitia, 0.0f, 0.0f));
    per (gradus = I; gradus <= II; gradus++)
    {
        s32 n;
        s32 signa       = ZEPHYRUM;
        s32 discrepant  = ZEPHYRUM;

        consilium = charta_consilium_facere(c->piscina, fundus, gradus);
        CREDO_NECESSE(consilium != NIHIL);
        n       = charta_consilii_latus(consilium);
        silvae  = (constans ChartaSilva**)piscina_allocare(c->piscina,
            (memoriae_index)(n * n) * magnitudo(*silvae));
        CREDO_NECESSE(silvae != NIHIL);
        per (k = ZEPHYRUM; k < n * n; k++)
        {
            silvae[k] = charta_silvam_facere(c->piscina, consilium,
                k % n, k / n);
            CREDO_NECESSE(silvae[k] != NIHIL);
            signa += charta_silvae_numerus(silvae[k]);
        }
        CREDO_VERUM(signa > C);
        /* per diagonalem: angulus, ora, montes, medium */
        per (k = ZEPHYRUM; k + I < n; k++)
        {
            discrepant += _suturam_scrutari(consilium, NIHIL, silvae,
                k, k);
            discrepant += _suturam_scrutari(consilium, &notitia,
                silvae, k, k);
        }
        CREDO_AEQUALIS_S32(discrepant, ZEPHYRUM);
    }
    CREDO_NIHIL(charta_consilium_facere(c->piscina, fundus, ZEPHYRUM));
}

interior vacuum
_sectio_viva (
    CredoContextus* c)
{
    Piscina* p = piscina_generare_dynamicum("probatio_charta_viva",
        (memoriae_index)XXXII * MXXIV * MXXIV);
                 Insula  i;
               Opifices* sine;
               Opifices* cum;
             ChartaViva* a;
             ChartaViva* b;
             ChartaViva* d;
       ChartaVivaNumeri  numeri;
       ChartaVivaNumeri  semel;
                    s32  n;
                    s32  k;
                    s32  pictae      = ZEPHYRUM;
                    s32  discrepant  = ZEPHYRUM;
                    s32  iteratae    = ZEPHYRUM;

    CREDO_NECESSE(p != NIHIL);
    CREDO_NECESSE(_insulam_parare(p, &i));
    sine  = opifices_creare(ZEPHYRUM, p);
    cum   = opifices_creare(III, p);
    CREDO_NECESSE(sine != NIHIL && cum != NIHIL);
    a = _ambulare(c, &i, sine);
    b = _ambulare(c, &i, cum);
    /* notitia tota semel data, viator stans */
    d  = charta_vivam_creare(p, cum, &i.fons, I);
    CREDO_NECESSE(d != NIHIL);
    charta_vivae_notitiam_ponere(d, charta_vivae_notitia(a));
    k = ZEPHYRUM;
    dum ((k == ZEPHYRUM || !charta_viva_quieta(d)) && k < QUADRA_MAXIMA)
    {
        f32 x;
        f32 z;

        _viae_punctum(VIAE_PUNCTA - I, &x, &z);
        (vacuum)charta_vivam_curare(d, x, z);
        fenestra_dormire(M);
        k++;
    }
    CREDO_VERUM(memcmp(charta_vivae_notitia(a), charta_vivae_notitia(b),
        magnitudo(ChartaNotitia)) == ZEPHYRUM);
    CREDO_VERUM(memcmp(charta_vivae_notitia(a), charta_vivae_notitia(d),
        magnitudo(ChartaNotitia)) == ZEPHYRUM);
    n = charta_vivae_latus(a, ZEPHYRUM);
    per (k = ZEPHYRUM; k < n * n; k++)
    {
        constans Imago* x = charta_vivae_tessera(a, ZEPHYRUM,
            k % n, k / n, NIHIL);
        constans Imago* y = charta_vivae_tessera(b, ZEPHYRUM,
            k % n, k / n, NIHIL);
        constans Imago* z = charta_vivae_tessera(d, ZEPHYRUM,
            k % n, k / n, NIHIL);

        CREDO_VERUM((x != NIHIL) == (y != NIHIL));
        CREDO_VERUM((x != NIHIL) == (z != NIHIL));
        si (x && y && z)
        {
            memoriae_index m = CHARTA_TESSERA * CHARTA_TESSERA * IV;

            pictae++;
            discrepant  += memcmp(x->pixela, y->pixela, m) != ZEPHYRUM;
            iteratae    += memcmp(x->pixela, z->pixela, m) != ZEPHYRUM;
        }
    }
    CREDO_VERUM(pictae > IV);
    CREDO_AEQUALIS_S32(discrepant, ZEPHYRUM);
    CREDO_AEQUALIS_S32(iteratae, ZEPHYRUM);
    charta_vivae_numeri(a, &numeri);
    charta_vivae_numeri(d, &semel);
    CREDO_AEQUALIS_I32(numeri.defecerunt, ZEPHYRUM);
    CREDO_AEQUALIS_I32(semel.tesserarum, (i32)pictae);
    /* itinere aliquae iterantur, sed non omnes quoque passu */
    CREDO_VERUM(numeri.tesserarum >= semel.tesserarum);
    CREDO_VERUM(numeri.tesserarum < semel.tesserarum
        * (i32)VIAE_PUNCTA / II);
    charta_vivam_destruere(a);
    charta_vivam_destruere(b);
    charta_vivam_destruere(d);
    CREDO_NIHIL(charta_vivae_tessera(a, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM,
        NIHIL));
    opifices_destruere(sine);
    opifices_destruere(cum);
    piscina_destruere(p);
}

/* tesserae propiores: solae petitae, eaedem ac sine operariis */
interior vacuum
_sectio_propior (
    CredoContextus* c)
{
        Piscina* p =
            piscina_generare_dynamicum("probatio_charta_propior",
            (memoriae_index)XXXII * MXXIV * MXXIV);
         Insula  i;
       Opifices* o[II];
     ChartaViva* v[II];
            s32  n;
            s32  j;
            s32  k;

    (vacuum)c;
    CREDO_NECESSE(p != NIHIL);
    CREDO_NECESSE(_insulam_parare(p, &i));
    per (j = ZEPHYRUM; j < II; j++)
    {
        o[j] = opifices_creare(j * IV, p);
        CREDO_NECESSE(o[j] != NIHIL);
        v[j] = charta_vivam_creare(p, o[j], &i.fons, I);
        CREDO_NECESSE(v[j] != NIHIL);
        per (k = ZEPHYRUM; k < QUADRA_MAXIMA && (k == ZEPHYRUM
            || !charta_viva_quieta(v[j])); k++)
        {
            /* aperta antequam fundus paratus est: nihil perit */
            charta_vivam_aperire(v[j], VERUM, IX, IX, XII, XI);
            (vacuum)charta_vivam_curare(v[j], 0.0f, 0.0f);
            fenestra_dormire((i32)j * M);
        }
        CREDO_VERUM(charta_viva_quieta(v[j]));
    }
    n = charta_vivae_latus(v[ZEPHYRUM], I);
    CREDO_AEQUALIS_S32(n, CHARTA_VIVAE_PROPIOR
        * (s32)CHARTA_TESSERAE_LATUS);
    per (k = ZEPHYRUM; k < n * n; k++)
    {
                 i32 aetas = ZEPHYRUM;
                 b32 in    = k % n >= IX && k % n < XII && k / n >= IX
                     && k / n < XI;
      constans Imago* x     = charta_vivae_tessera(v[ZEPHYRUM], I, k
          % n,
                                  k / n, &aetas);
      constans Imago* y     = charta_vivae_tessera(v[I], I, k % n, k
          / n,
                                  NIHIL);

        si ((x != NIHIL) != in || (y != NIHIL) != in)
        {
            CREDO_AEQUALIS_S32(k, -I);
            perge;
        }
        si (x && y)
        {
            CREDO_AEQUALIS_I32(aetas, I);
            CREDO_VERUM(memcmp(x->pixela, y->pixela, CHARTA_TESSERA
                * CHARTA_TESSERA * IV) == ZEPHYRUM);
        }
    }
    charta_vivam_destruere(v[ZEPHYRUM]);
    charta_vivam_destruere(v[I]);
    opifices_destruere(o[ZEPHYRUM]);
    opifices_destruere(o[I]);
    piscina_destruere(p);
}

/* destructio dum opus currit: nihil pendet, nihil relinquitur */
interior vacuum
_sectio_finis (
    CredoContextus* c)
{
     Piscina* p = piscina_generare_dynamicum("probatio_charta_finis",
         (memoriae_index)XXXII * MXXIV * MXXIV);
      Insula  i;
    Opifices* o;
         s32  k;

    (vacuum)c;
    CREDO_NECESSE(p != NIHIL);
    CREDO_NECESSE(_insulam_parare(p, &i));
    o = opifices_creare(I, p);
    CREDO_NECESSE(o != NIHIL);
    per (k = ZEPHYRUM; k < III; k++)
    {
        ChartaViva* v = charta_vivam_creare(p, o, &i.fons, I);

        CREDO_NECESSE(v != NIHIL);
        (vacuum)charta_vivam_curare(v, 0.0f, 0.0f);
        fenestra_dormire((i32)(k * 20000));
        (vacuum)charta_vivam_curare(v, 0.0f, 0.0f);
        charta_vivam_destruere(v);
        CREDO_FALSUM(charta_vivam_curare(v, 0.0f, 0.0f));
    }
    opifices_destruere(o);
    CREDO_NIHIL(charta_vivam_creare(p, NIHIL, &i.fons, I));
    piscina_destruere(p);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "suturae", _sectio_suturae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "viva", _sectio_viva, NIHIL, NIHIL, NIHIL, NIHIL },
    { "propior", _sectio_propior, NIHIL, NIHIL, NIHIL, NIHIL },
    { "finis", _sectio_finis, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("charta_viva", SECTIONES);
}
