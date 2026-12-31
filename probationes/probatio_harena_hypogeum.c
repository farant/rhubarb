/* probatio_harena_hypogeum.c - sola generata ut campus certaminis:
 * capsae, incolae, clavis, porta, descensus, resurrectio, automaton */

#include "latina.h"
#include "credo.h"
#include "explosio.h"
#include "harena_dolia.h"
#include "harena_hypogeum.h"
#include "harena_sedes.h"
#include "partes_forma.h"
#include "piscina.h"
#include "pugna.h"
#include "pugna_mores.h"
#include "sors.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SOLA           CC
#define CURSUS         XII
#define CURSUS_DUORUM  IV
#define GRADUS_MAXIMI  36000u          /* X minuta */

nomen structura {
    HarenaHypogeum h;
             Pugna p;
        PugnaMores m;
     HypogeumMores incolarum;
} Ludus;

interior b32
_incipere (
    Ludus* l,
      i64  semen)
{
    l->m          = pugna_mores_ordinarii();
    l->incolarum  = hypogeum_mores_ordinarii();
    redde harena_hypogeum_incipere(&l->h, &l->p, &l->m, &l->incolarum,
        I, semen);
}

interior vacuum
_gradus (
            Ludus* l,
    PugnaVoluntas  v,
              i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        harena_hypogeum_gradi(&l->h, &l->p, &l->m, &l->incolarum, &v,
            PUGNA_DT);
    }
}

interior PugnaVoluntas
_quies (vacuum)
{
    PugnaVoluntas v;

    memset(&v, ZEPHYRUM, magnitudo(v));
    redde v;
}

interior vacuum
_athletam_ponere (
    Ludus* l,
      f32  x,
      f32  z)
{
    l->p.athletae[ZEPHYRUM].x = x;
    l->p.athletae[ZEPHYRUM].z = z;
}

interior i32
_vigiles (
    constans Pugna* p)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (p->creaturae[k].adest && !p->creaturae[k].dormit)
        {
            numerus++;
        }
    }
    redde numerus;
}

interior vacuum
_sectio_capsae (
    CredoContextus* c)
{
    Ludus l;
      i64 semen;
      i32 plurimae  = ZEPHYRUM;
      i32 prava     = ZEPHYRUM;
      i32 k;

    (vacuum)c;
    CREDO_GRADUS("sola multa: capsae omnes capiuntur");
    per (semen = I; semen <= M; semen++)
    {
        si (!_incipere(&l, semen))
        {
            prava++;
            perge;
        }
        plurimae = l.h.capsarum > plurimae ? l.h.capsarum : plurimae;
        /* ultima est trochlea: si series plena esset, deesset */
        si (l.h.capsarum >= HARENA_HYPOGEUM_CAPSAE)
        {
            prava++;
        }
    }
    CREDO_AEQUALIS_I32(prava, ZEPHYRUM);
    imprimere("capsae plurimae: %u ex %u\n", plurimae,
        HARENA_HYPOGEUM_CAPSAE);

    prava = ZEPHYRUM;
    CREDO_GRADUS("latera: ostia tot quot in consilio, porta una");
    per (semen = I; semen <= SOLA; semen++)
    {
        s32 ostia   = ZEPHYRUM;
        s32 portae  = ZEPHYRUM;

        (vacuum)_incipere(&l, semen);
        per (k = ZEPHYRUM; k < HARENA_HYPOGEUM_MURI; k++)
        {
            HarenaMurus m = harena_hypogeum_murus(&l.h, k);

            ostia   += m.ostium ? I : ZEPHYRUM;
            portae  += m.porta ? I : ZEPHYRUM;
        }
        si (ostia != l.h.solum.ostiorum || portae != I)
        {
            prava++;
        }
    }
    CREDO_AEQUALIS_I32(prava, ZEPHYRUM);
}

interior vacuum
_sectio_incolae (
    CredoContextus* c)
{
    Ludus l;
      f32 x;
      f32 z;
      i32 k;

    (vacuum)c;
    CREDO_GRADUS("apud scalam nemo vigilat, nemo accedit");
    CREDO_VERUM(_incipere(&l, III));
    _gradus(&l, _quies(), DC);
    CREDO_AEQUALIS_I32(_vigiles(&l.p), ZEPHYRUM);
    CREDO_VERUM(pugna_vivae(&l.p) > ZEPHYRUM);
    CREDO_AEQUALIS_S32(l.p.athletae[ZEPHYRUM].vita, l.m.vita);

    CREDO_GRADUS("intrans incolas cubiculi excitat, solos eius");
    harena_hypogeum_medium(&l.h, l.h.solum.vestibulum, &x, &z);
    _athletam_ponere(&l, x, z);
    _gradus(&l, _quies(), II);
    CREDO_AEQUALIS_I32(_vigiles(&l.p),
        (i32)l.incolarum.fungi_soli);
    CREDO_VERUM(l.h.visa[l.h.solum.vestibulum]);

    CREDO_GRADUS("procul relicti iterum dormiunt, non pereunt");
    per (k = ZEPHYRUM; k < (i32)l.h.solum.cubiculorum; k++)
    {
        si (   !harena_hypogeum_iuncta(&l.h, l.h.solum.vestibulum,
                (s32)k)
            && (s32)k != l.h.solum.vestibulum)
        {
            harena_hypogeum_medium(&l.h, (s32)k, &x, &z);
            frange;
        }
    }
    l.m.vita                     = C;
    l.p.athletae[ZEPHYRUM].vita  = C;
    _athletam_ponere(&l, x, z);
    _gradus(&l, _quies(), II);
    harena_hypogeum_medium(&l.h, l.h.solum.vestibulum, &x, &z);
    _athletam_ponere(&l, x, z);
    _gradus(&l, _quies(), II);
    CREDO_AEQUALIS_I32(_vigiles(&l.p),
        (i32)l.incolarum.fungi_soli);
}

interior vacuum
_sectio_res (
    CredoContextus* c)
{
                      Ludus  l;
    constans HypogeumOstium* o;
                        f32  x;
                        f32  z;
                        f32  porta_x;
                        f32  porta_z;

    (vacuum)c;
    CREDO_GRADUS("porta sine clave clausa manet");
    CREDO_VERUM(_incipere(&l, III));
    o        = &l.h.solum.ostia[l.h.solum.porta];
    porta_x  = (f32)o->x - 24.0f;
    porta_z  = (f32)o->z - 18.0f;
    harena_hypogeum_medium(&l.h, l.h.solum.vestibulum, &x, &z);
    porta_x += (x - porta_x) * 0.2f;
    porta_z += (z - porta_z) * 0.2f;
    _athletam_ponere(&l, porta_x, porta_z);
    _gradus(&l, _quies(), I);
    CREDO_VERUM(l.h.obstat);
    CREDO_FALSUM(l.h.porta);
    CREDO_FALSUM(harena_hypogeum_patet(&l.h, l.h.solum.demersum));

    CREDO_GRADUS("clavis tacta capitur, portam aperit");
    harena_hypogeum_medium(&l.h, l.h.solum.clavis, &x, &z);
    _athletam_ponere(&l, x, z);
    _gradus(&l, _quies(), I);
    CREDO_VERUM(l.h.clavis);
    _athletam_ponere(&l, porta_x, porta_z);
    _gradus(&l, _quies(), I);
    CREDO_VERUM(l.h.porta);
    CREDO_FALSUM(l.h.obstat);
    CREDO_VERUM(harena_hypogeum_patet(&l.h, l.h.solum.demersum));

    CREDO_GRADUS("scala obruta donec trochlea movetur");
    harena_hypogeum_medium(&l.h, l.h.solum.demersum, &x, &z);
    _athletam_ponere(&l, x, z + 1.6f);
    _gradus(&l, _quies(), I);
    CREDO_VERUM(l.h.ruderibus);
    CREDO_AEQUALIS_I32(l.h.transitus, ZEPHYRUM);
    harena_hypogeum_medium(&l.h, l.h.solum.trochlea, &x, &z);
    _athletam_ponere(&l, x, z + 1.4f);
    _gradus(&l, _quies(), I);
    CREDO_VERUM(l.h.trochlea);

    CREDO_GRADUS("resurgens: solum idem, porta aperta, vita plena");
    l.p.athletae[ZEPHYRUM].vita = I;
    CREDO_VERUM(harena_hypogeum_resurgere(&l.h, &l.p, &l.m,
        &l.incolarum));
    CREDO_VERUM(l.h.porta && l.h.clavis && l.h.trochlea);
    CREDO_AEQUALIS_S32(l.h.descensus, I);
    CREDO_AEQUALIS_S32(l.h.solum.profunditas, I);
    CREDO_AEQUALIS_S32(l.p.athletae[ZEPHYRUM].vita, l.m.vita);

    CREDO_GRADUS("scala: profunditas crescit, vita manet et reficitur");
    l.p.athletae[ZEPHYRUM].vita = II;
    harena_hypogeum_medium(&l.h, l.h.solum.demersum, &x, &z);
    _athletam_ponere(&l, x, z);
    _gradus(&l, _quies(), HARENA_HYPOGEUM_TRANSITUS + I);
    CREDO_AEQUALIS_S32(l.h.solum.profunditas, II);
    CREDO_FALSUM(l.h.clavis);
    CREDO_FALSUM(l.h.porta);
    CREDO_AEQUALIS_S32(l.p.athletae[ZEPHYRUM].vita, IV);
}

interior vacuum
_sectio_profunda (
    CredoContextus* c)
{
     HypogeumMores m = hypogeum_mores_ordinarii();
     HypogeumMores n = harena_hypogeum_mores_profundi(&m, I);
          Hypogeum solum;
   HypogeumIncolae incolae;
               s32 k;
               s32 j;
               i32 prava = ZEPHYRUM;

    (vacuum)c;
    CREDO_GRADUS("solum primum mores ipsos habet");
    CREDO_AEQUALIS_I32((i32)memcmp(&m, &n, magnitudo(m)), ZEPHYRUM);

    CREDO_GRADUS("inferius plures, ad solum octavum semper omnes");
    per (j = I; j <= C; j++)
    {
        per (k = I; k <= VIII; k++)
        {
            n = harena_hypogeum_mores_profundi(&m, k);
            si (   !hypogeum_struere(j, ZEPHYRUM, ZEPHYRUM, k, &solum,
                    NIHIL)
                || !hypogeum_incolas_distribuere(&solum, &n, ZEPHYRUM,
                    &incolae, NIHIL))
            {
                imprimere("semen %d profunditas %d non capitur\n", j,
                    k);
                prava++;
            }
        }
    }
    CREDO_AEQUALIS_I32(prava, ZEPHYRUM);
    n = harena_hypogeum_mores_profundi(&m, III);
    CREDO_AEQUALIS_S32(n.fungi_soli, m.fungi_soli + I);
    CREDO_AEQUALIS_S32(n.clavis.limi, m.clavis.limi + I);
    CREDO_AEQUALIS_S32(n.clavis.fungi, ZEPHYRUM);
}

/* machina a scala ad solum secundum: via semper patet, et ex eodem
 * semine cursus idem */
interior vacuum
_sectio_cursus (
    CredoContextus* c)
{
    Ludus l;
      i64 semen;
      i32 finita   = ZEPHYRUM;
      i32 maximum  = ZEPHYRUM;
      i32 casus_   = ZEPHYRUM;
      i32 prima    = ZEPHYRUM;
      i32 secunda  = ZEPHYRUM;
      i32 k;

    (vacuum)c;
    CREDO_GRADUS("automaton sola perficit");
    per (semen = I; semen <= CURSUS + I; semen++)
    {
        /* ultimus cursus primum iterat */
        i64 verum = semen > CURSUS ? I : semen;

        (vacuum)_incipere(&l, verum);
        per (k = ZEPHYRUM; k < GRADUS_MAXIMI
            && l.h.solum.profunditas < II; k++)
        {
            _gradus(&l, harena_hypogeum_automaton(&l.h, &l.p, ZEPHYRUM),
                I);
            si (l.p.exitus == PUGNA_PERDITA)
            {
                casus_++;
                (vacuum)harena_hypogeum_resurgere(&l.h, &l.p, &l.m,
                    &l.incolarum);
            }
        }
        si (l.h.solum.profunditas == II)
        {
            finita++;
        }
        alioquin
        {
            imprimere("semen %u haeret: clavis %d porta %d cubiculum %d"
                " x %.2f z %.2f\n", (insignatus)verum, l.h.clavis,
                l.h.porta, l.h.cubiculum,
                (f64)l.p.athletae[ZEPHYRUM].x,
                (f64)l.p.athletae[ZEPHYRUM].z);
        }
        maximum  = k > maximum ? k : maximum;
        prima    = semen == I ? pugna_signatura(&l.p) ^ k : prima;
        secunda  = semen > CURSUS ? pugna_signatura(&l.p) ^ k : secunda;
    }
    imprimere("gradus plurimi %u, casus %u\n", maximum, casus_);
    CREDO_AEQUALIS_I32(finita, CURSUS + I);
    CREDO_AEQUALIS_I32(prima, secunda);
}

interior vacuum
_duo_gradus (
            Ludus* l,
    PugnaVoluntas  primi,
    PugnaVoluntas  secundi,
              i32  numerus)
{
    PugnaVoluntas v[PUGNA_ATHLETAE];
              i32 k;

    v[ZEPHYRUM]  = primi;
    v[I]         = secundi;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        harena_hypogeum_gradi(&l->h, &l->p, &l->m, &l->incolarum, v,
            PUGNA_DT);
    }
}

interior f32
_distantia (
    constans Pugna* p)
{
    f32 x = p->athletae[I].x - p->athletae[ZEPHYRUM].x;
    f32 z = p->athletae[I].z - p->athletae[ZEPHYRUM].z;

    redde (f32)sqrt((f64)(x * x + z * z));
}

interior vacuum
_sectio_duo (
    CredoContextus* c)
{
            Ludus l;
    PugnaVoluntas ad;
              f32 x;
              f32 z;
              f32 ante;
              i32 k;

    (vacuum)c;
    CREDO_VERUM(_incipere(&l, V));
    _gradus(&l, _quies(), I);

    CREDO_GRADUS("secundus iuxta primum accedit, vita plena");
    CREDO_AEQUALIS_S32(l.h.cubiculum_socii, HARENA_HYPOGEUM_NULLUM);
    harena_hypogeum_socium_ponere(&l.h, &l.p, &l.m, VERUM);
    CREDO_AEQUALIS_I32(l.p.athletarum, II);
    CREDO_AEQUALIS_S32(l.p.athletae[I].vita, l.m.vita);
    CREDO_VERUM(_distantia(&l.p) > 0.5f && _distantia(&l.p) < 2.0f);
    _duo_gradus(&l, _quies(), _quies(), X);
    CREDO_AEQUALIS_S32(l.h.cubiculum_socii, l.h.solum.scala);

    CREDO_GRADUS("qui cecidit post secundas duas levatur");
    l.p.athletae[I].actus  = PUGNA_IACET;
    l.p.athletae[I].vita   = ZEPHYRUM;
    x                      = l.p.athletae[I].x;
    z                      = l.p.athletae[I].z;
    _athletam_ponere(&l, x + 1.0f, z);
    _duo_gradus(&l, _quies(), _quies(), C);
    CREDO_VERUM(l.p.athletae[I].actus == PUGNA_IACET);
    CREDO_VERUM(l.h.levatio > 1.0f);
    _athletam_ponere(&l, x + 4.0f, z);
    _duo_gradus(&l, _quies(), _quies(), II);
    CREDO_VERUM(l.h.levatio == 0.0f);
    _athletam_ponere(&l, x + 1.0f, z);
    _duo_gradus(&l, _quies(), _quies(), CXXX);
    CREDO_VERUM(l.p.athletae[I].actus == PUGNA_LIBER);
    CREDO_AEQUALIS_S32(l.p.athletae[I].vita, (s32)II);
    CREDO_VERUM(l.p.exitus == PUGNA_PUGNATUR);

    CREDO_GRADUS("ultra distantiam nemo abit, nemo trahitur");
    /* sine muris: solum unum, planum */
    l.h.capsae[ZEPHYRUM] = collisio_capsa(ZEPHYRUM, COLLISIO_SOLIDA,
        0.0f, -1.0f, 0.0f, 60.0f, 2.0f, 60.0f);
    l.h.capsarum = I;
    memset(l.p.creaturae, ZEPHYRUM, magnitudo(l.p.creaturae));
    memset(l.h.status, ZEPHYRUM, magnitudo(l.h.status));
    l.h.incolae.numerus       = ZEPHYRUM;
    l.p.athletae[I].x         = -15.0f;
    l.p.athletae[I].z         = 0.0f;
    l.p.athletae[ZEPHYRUM].x  = 0.0f;
    l.p.athletae[ZEPHYRUM].z  = 0.0f;
    ad                        = _quies();
    ad.x                      = 1.0f;
    _duo_gradus(&l, ad, _quies(), DC);
    CREDO_VERUM(_distantia(&l.p) < HARENA_HYPOGEUM_DISTANTIA + 0.05f);
    CREDO_VERUM(_distantia(&l.p) > HARENA_HYPOGEUM_DISTANTIA - 0.5f);
    CREDO_VERUM(l.p.athletae[I].x > -15.01f
        && l.p.athletae[I].x < -14.99f);
    ante = l.p.athletae[ZEPHYRUM].z;
    ad.x = 0.0f;
    ad.z = 1.0f;
    _duo_gradus(&l, ad, _quies(), XXX);
    CREDO_VERUM(l.p.athletae[ZEPHYRUM].z > ante + 0.5f);

    CREDO_GRADUS("secundus abit");
    harena_hypogeum_socium_ponere(&l.h, &l.p, &l.m, FALSUM);
    CREDO_AEQUALIS_I32(l.p.athletarum, I);
    CREDO_AEQUALIS_S32(l.h.cubiculum_socii, HARENA_HYPOGEUM_NULLUM);

    CREDO_GRADUS("duae machinae sola finiunt");
    per (k = ZEPHYRUM; k < CURSUS_DUORUM; k++)
    {
        i32 j;

        CREDO_VERUM(_incipere(&l, (i64)k + I));
        harena_hypogeum_socium_ponere(&l.h, &l.p, &l.m, VERUM);
        per (j = ZEPHYRUM; j < GRADUS_MAXIMI
            && l.h.solum.profunditas < II; j++)
        {
            _duo_gradus(&l, harena_hypogeum_automaton(&l.h, &l.p,
                ZEPHYRUM), harena_hypogeum_automaton(&l.h, &l.p, I), I);
            si (l.p.exitus == PUGNA_PERDITA)
            {
                (vacuum)harena_hypogeum_resurgere(&l.h, &l.p, &l.m,
                    &l.incolarum);
            }
        }
        CREDO_AEQUALIS_S32(l.h.solum.profunditas, (s32)II);
        CREDO_AEQUALIS_I32(l.p.athletarum, II);
    }
}

/* solum primum quod cubiculum @munus habet, ab @semen */
interior i64
_solum_cum (
            Ludus* l,
    HypogeumMunus  munus,
              i64  semen)
{
    s32 k;

    per (; semen < M; semen++)
    {
        (vacuum)_incipere(l, semen);
        per (k = ZEPHYRUM; k < l->h.solum.cubiculorum; k++)
        {
            si (l->h.solum.cubicula[k].munus == munus)
            {
                redde semen;
            }
        }
    }
    redde ZEPHYRUM;
}

/* per pulpita SALTUS currit et ad oram salit, sicut lusor. Redde:
 * mercedem cepit sine lapsu */
interior b32
_saltare (
    Ludus* l)
{
    PugnaAthleta* a = &l->p.athletae[ZEPHYRUM];
    HypogeumPars  partes[HYPOGEUM_PARTES_MAXIMAE];
             s32  cubiculum  = l->h.solum.saltus;
             s32  numerus    = hypogeum_partes(&l->h.solum, cubiculum,
                 partes);
             s32 vita = a->vita;
             s32 meta = I;
             f32 medium_x;
             f32 medium_z;
             i32 k;

    harena_hypogeum_medium(&l->h, cubiculum, &medium_x, &medium_z);
    a->x = medium_x + (f32)partes[ZEPHYRUM].x * 0.25f;
    a->z = medium_z + (f32)partes[ZEPHYRUM].z * 0.25f;
    per (k = ZEPHYRUM; k < M && !l->h.merces; k++)
    {
        constans HypogeumPars* p = &partes[meta];
                PugnaVoluntas  v = _quies();
                          f32  x = medium_x + (f32)p->x * 0.25f - a->x;
                          f32  z = medium_z + (f32)p->z * 0.25f - a->z;
                          f32  d = (f32)sqrt((f64)(x * x + z * z));
                          f32  y = 0.0f;

        si (d < 0.3f && a->in_solo && meta < numerus - I)
        {
            meta++;
            perge;
        }
        si (d > 0.05f)
        {
            v.x = x / d * (d < 0.8f ? d : 1.0f);
            v.z = z / d * (d < 0.8f ? d : 1.0f);
            (vacuum)l->h.terra.solum(l->h.terra.contextus,
                a->x + x / d * 0.45f, a->z + z / d * 0.45f, &y);
            v.saltus = (a->in_solo && y != a->y)
                || (!a->in_solo && a->vy > 0.0f);
        }
        _gradus(l, v, I);
        si (a->vita < vita)
        {
            redde FALSUM;
        }
    }
    redde l->h.merces;
}

interior vacuum
_sectio_saltus (
    CredoContextus* c)
{
    Ludus l;
      b32 visae[VI][IV];
      b32 latera[IV];
      i64 semen       = I;
      i32 formae      = ZEPHYRUM;
      i32 fractae     = ZEPHYRUM;
      f32 altissima   = 0.0f;
      f32 longissima  = 0.0f;
      s32 k;
      s32 n;

    (vacuum)c;
    CREDO_GRADUS("iter quodque in directione quaque saliri potest");
    memset(visae, ZEPHYRUM, magnitudo(visae));
    per (; formae < XXIV; semen++)
    {
        semen = _solum_cum(&l, HYPOGEUM_SALTUS, semen);
        si (!semen)
        {
            frange;
        }
        (vacuum)hypogeum_ostia_cubiculi(&l.h.solum, l.h.solum.saltus,
            latera);
        k = ZEPHYRUM;
        dum (k < III && !latera[k])
        {
            k++;
        }
        n = l.h.solum.cubicula[l.h.solum.saltus].varietas;
        si (visae[n][k])
        {
            perge;
        }
        visae[n][k] = VERUM;
        formae++;
        si (!_saltare(&l))
        {
            fractae++;
            imprimere("iter %d directio %d: lapsus aut haesit\n", n, k);
        }
    }
    CREDO_AEQUALIS_I32(formae, XXIV);
    CREDO_AEQUALIS_I32(fractae, ZEPHYRUM);
    CREDO_AEQUALIS_S32(l.h.amuleta, I);

    /* salire idem omnibus personis est: mores communes sunt */
    CREDO_GRADUS("saltus ipse spatium superat quod formae poscunt");
    (vacuum)_solum_cum(&l, HYPOGEUM_SALTUS, I);
    {
         PugnaAthleta* a = &l.p.athletae[ZEPHYRUM];
                  f32  x = a->x;
        PugnaVoluntas  v = _quies();

        v.x       = 1.0f;
        v.saltus  = VERUM;
        /* campus longus sine muris */
        l.h.capsae[ZEPHYRUM] = collisio_capsa(ZEPHYRUM, COLLISIO_SOLIDA,
            0.0f, -1.0f, 0.0f, 90.0f, 2.0f, 90.0f);
        l.h.capsarum = I;
        _gradus(&l, v, I);
        per (n = ZEPHYRUM; n < C && !a->in_solo; n++)
        {
            altissima = a->y > altissima ? a->y : altissima;
            _gradus(&l, v, I);
        }
        longissima = a->x - x;
    }
    imprimere("saltus: altus %.2f, longus %.2f\n", (f64)altissima,
        (f64)longissima);
    CREDO_VERUM(altissima > 2.0f * (f32)HYPOGEUM_SALTUS_ALTUS * 0.25f);
    CREDO_VERUM(longissima
        > 1.5f * (f32)HYPOGEUM_SALTUS_LATUS * 0.25f);
}

interior vacuum
_sectio_hiatus (
    CredoContextus* c)
{
            Ludus  l;
     PugnaAthleta* a = &l.p.athletae[ZEPHYRUM];
              f32  x;
              f32  z;
              f32  tutus_x;
              f32  tutus_z;
              i32  k;
              i32  intus = ZEPHYRUM;

    (vacuum)c;
    CREDO_GRADUS("lapsus cor adimit et in locum tutum reddit");
    CREDO_VERUM(_solum_cum(&l, HYPOGEUM_SALTUS, I) > ZEPHYRUM);
    harena_hypogeum_medium(&l.h, l.h.solum.scala, &x, &z);
    _gradus(&l, _quies(), V);
    tutus_x = a->x;
    tutus_z = a->z;
    /* infra solum, sub nullo pulpito: sicut iam lapsus */
    a->y     = -5.0f;
    _gradus(&l, _quies(), I);
    CREDO_AEQUALIS_S32(a->vita, l.m.vita - I);
    CREDO_VERUM(a->x == tutus_x && a->z == tutus_z && a->y > -0.1f);
    CREDO_VERUM(a->actus == PUGNA_LIBER);

    CREDO_GRADUS("ultimum cor: iacet, et cursus finitur");
    a->vita  = I;
    a->y     = -5.0f;
    _gradus(&l, _quies(), II);
    CREDO_VERUM(a->actus == PUGNA_IACET);
    CREDO_VERUM(l.p.exitus == PUGNA_PERDITA);

    CREDO_GRADUS("amuletum semel erigit");
    CREDO_VERUM(harena_hypogeum_resurgere(&l.h, &l.p, &l.m,
        &l.incolarum));
    l.h.amuleta  = I;
    a->vita      = I;
    a->y         = -5.0f;
    _gradus(&l, _quies(), II);
    CREDO_VERUM(a->actus == PUGNA_LIBER);
    CREDO_VERUM(l.p.exitus == PUGNA_PUGNATUR);
    CREDO_AEQUALIS_S32(l.h.amuleta, ZEPHYRUM);

    CREDO_GRADUS("creatura in hiatum non cadit");
    per (k = ZEPHYRUM; k < XX; k++)
    {
        PugnaCreatura* s;
                  i32  n;
                  s32  pontes = HARENA_HYPOGEUM_NULLUM;
                  s32  j;

        (vacuum)_incipere(&l, (i64)k + I);
        per (j = ZEPHYRUM; j < l.h.solum.cubiculorum; j++)
        {
            si (l.h.solum.cubicula[j].forma == HYPOGEUM_PONTES)
            {
                pontes = j;
            }
        }
        si (pontes == HARENA_HYPOGEUM_NULLUM)
        {
            perge;
        }
        harena_hypogeum_medium(&l.h, pontes, &x, &z);
        _athletam_ponere(&l, x, z);
        l.p.athletae[ZEPHYRUM].tutum = 100.0f;
        _gradus(&l, _quies(), M);
        per (n = ZEPHYRUM; n < PUGNA_CREATURAE; n++)
        {
            s      = &l.p.creaturae[n];
            intus  += s->adest && s->y < -0.1f ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_I32(intus, ZEPHYRUM);
}

/* cella semiunitatis: aqua natantem, solum stantem tenet */
#define CAMPI_X        96
#define CAMPI_Z        72
#define CAMPUS         (CAMPI_X * CAMPI_Z)

interior b32
_cisterna (
    Ludus* l,
      i64  semen,
      s32  profunditas)
{
    HarenaViaticum v;

    (vacuum)_incipere(l, semen);
    harena_hypogeum_viaticum(&l->h, &l->p, &v);
    v.profunditas = profunditas;
    redde harena_hypogeum_ex_viatico(&l->h, &l->p, &l->m, &l->incolarum,
        &v);
}

interior f32
_campi_x (
    s32 k)
{
    redde ((f32)(k % CAMPI_X) + 0.5f) * 0.5f - (f32)CAMPI_X * 0.25f;
}

interior f32
_campi_z (
    s32 k)
{
    redde ((f32)(k / CAMPI_X) + 0.5f) * 0.5f - (f32)CAMPI_Z * 0.25f;
}

interior b32
_aqua_est (
    constans Ludus* l,
               f32  x,
               f32  z,
               f32* y)
{
    (vacuum)l->p.terra->solum(l->p.terra->contextus, x, z, y);
    si (*y < HARENA_HYPOGEUM_NATANS)
    {
        *y = HARENA_HYPOGEUM_NATANS;
        redde VERUM;
    }
    redde FALSUM;
}

/* magna: non in acervo */
hic_manens s32 _agmen[CAMPUS];
hic_manens i8 _visae[CAMPUS];
hic_manens Ludus _natans;

interior vacuum
_aquam_parare (
    CredoContextus* c)
{
    (vacuum)c;
    memset(_agmen, ZEPHYRUM, magnitudo(_agmen));
    memset(_visae, ZEPHYRUM, magnitudo(_visae));
    memset(&_natans, ZEPHYRUM, magnitudo(_natans));
}

/* quo lusor a scala natans, scandens, ambulans pervenire possit;
 * altitudines humiles omnes ascendi posse sumit */
interior vacuum
_inundare (
    constans Ludus* l,
                i8* visae)
{
               s32 caput = ZEPHYRUM;
               s32 cauda = ZEPHYRUM;
               s32 k;
               s32 j;

    memset(visae, ZEPHYRUM, CAMPUS);
    k = (s32)((l->p.athletae[ZEPHYRUM].z + (f32)CAMPI_Z * 0.25f) * 2.0f)
        * CAMPI_X + (s32)((l->p.athletae[ZEPHYRUM].x
            + (f32)CAMPI_X * 0.25f) * 2.0f);
    visae[k]         = I;
    _agmen[cauda++]  = k;
    dum (caput < cauda)
    {
        f32 y;

        k = _agmen[caput++];
        (vacuum)_aqua_est(l, _campi_x(k), _campi_z(k), &y);
        per (j = ZEPHYRUM; j < IV; j++)
        {
            s32 d_x  = j == ZEPHYRUM ? I : (j == I ? -I : ZEPHYRUM);
            s32 d_z  = j == II ? I : (j == III ? -I : ZEPHYRUM);
            s32 n    = k + d_z * CAMPI_X + d_x;
            f32 x    = _campi_x(k);
            f32 z    = _campi_z(k);
            f32 altum;

            si (   k % CAMPI_X + d_x < ZEPHYRUM
                || k % CAMPI_X + d_x >= CAMPI_X
                || n < ZEPHYRUM || n >= CAMPUS || visae[n])
            {
                perge;
            }
            (vacuum)_aqua_est(l, _campi_x(n), _campi_z(n), &altum);
            altum = altum > y ? altum : y;
            (vacuum)l->p.terra->movere(l->p.terra->contextus, VERUM, &x,
                &altum, &z, 0.35f, 1.6f, (f32)d_x * 0.5f, 0.0f,
                (f32)d_z * 0.5f);
            si (   fabs((f64)(x - _campi_x(n))) < 0.02
                && fabs((f64)(z - _campi_z(n))) < 0.02)
            {
                visae[n]         = I;
                _agmen[cauda++]  = n;
            }
        }
    }
}

interior b32
_attingitur (
    constans Ludus* l,
       constans i8* visae,
               s32  cubiculum)
{
    s32 k;

    per (k = ZEPHYRUM; k < CAMPUS; k++)
    {
        si (   visae[k] && harena_hypogeum_cubiculum(&l->h, _campi_x(k),
            _campi_z(k), 0.5f) == cubiculum)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* directionem unam ex IV tenens, aut medium cubiculi petens, ex aqua
 * exit, sine saltu */
interior b32
_ex_aqua_exire (
    constans Ludus* initium,
               f32  x,
               f32  z)
{
               i32 j;
               i32 k;

    per (j = ZEPHYRUM; j <= IV; j++)
    {
        PugnaVoluntas v = _quies();

        v.x      = j == ZEPHYRUM ? 1.0f : (j == I ? -1.0f : 0.0f);
        v.z      = j == II ? 1.0f : (j == III ? -1.0f : 0.0f);
        _natans  = *initium;
        si (j == IV)
        {
            f32 d;

            harena_hypogeum_medium(&_natans.h,
                harena_hypogeum_cubiculum(&_natans.h,
                x, z, 0.0f), &v.x, &v.z);
            v.x  -= x;
            v.z  -= z;
            d    = (f32)sqrt((f64)(v.x * v.x + v.z * v.z)) + 0.001f;
            v.x  /= d;
            v.z  /= d;
        }
        _athletam_ponere(&_natans, x, z);
        _natans.p.athletae[ZEPHYRUM].y = HARENA_HYPOGEUM_NATANS;
        per (k = ZEPHYRUM; k < CCC; k++)
        {
            _gradus(&_natans, v, I);
            si (   _natans.p.athletae[ZEPHYRUM].in_solo
                && _natans.p.athletae[ZEPHYRUM].y > -0.01f)
            {
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

interior vacuum
_sectio_natat (
    CredoContextus* c)
{
    hic_manens constans s32  SOLA_AQUOSA[III] = { 3, 7, 12 };
                      Ludus  l;
               PugnaAthleta* a = &l.p.athletae[ZEPHYRUM];
              PugnaVoluntas  v = _quies();
                        f32  x = 0.0f;
                        f32  z = 0.0f;
                        f32  y;
                        f32  altissima   = -9.0f;
                        i32  lacus       = ZEPHYRUM;
                        i32  clausi      = ZEPHYRUM;
                        i32  transiti    = ZEPHYRUM;
                        i32  sine_clave  = ZEPHYRUM;
                        i32  sine_fine   = ZEPHYRUM;
                        i32  vigiles     = ZEPHYRUM;
                        i32  laesi       = ZEPHYRUM;
                        i32  haerent     = ZEPHYRUM;
                        i32  k;
                        s32  j;

    (vacuum)c;
    CREDO_GRADUS("sola aquosa: III, VII, XII; cetera non");
    CREDO_VERUM(_cisterna(&l, I, (s32)III));
    CREDO_VERUM(harena_hypogeum_aquosum(&l.h));
    CREDO_VERUM(HARENA_HYPOGEUM_AQUA == PARTES_AQUAE_LIBRA);
    l.h.solum.profunditas = I;
    CREDO_FALSUM(harena_hypogeum_aquosum(&l.h));
    l.h.solum.profunditas = IV;
    CREDO_FALSUM(harena_hypogeum_aquosum(&l.h));

    CREDO_GRADUS("portam clausam nemo natando transit; exitus ubique");
    per (k = ZEPHYRUM; k < CL; k++)
    {
        CREDO_VERUM(_cisterna(&l, (i64)k + I,
            SOLA_AQUOSA[k % III]));
        l.h.gigantis = NIHIL;
        _inundare(&l, _visae);
        transiti    += _attingitur(&l, _visae, l.h.solum.trochlea) ? I
            : ZEPHYRUM;
        sine_clave  += _attingitur(&l, _visae, l.h.solum.clavis)
            ? ZEPHYRUM : I;
        per (j = ZEPHYRUM; j < CAMPUS; j += 7)
        {
            si (!_visae[j] || !_aqua_est(&l, _campi_x(j), _campi_z(j),
                &y))
            {
                perge;
            }
            lacus++;
            x = _campi_x(j);
            z = _campi_z(j);
            si (k < XXX && !_ex_aqua_exire(&l, x, z))
            {
                clausi++;
                imprimere("semen %u: (%.2f, %.2f) exitu caret\n", k + I,
                    (f64)x, (f64)z);
            }
        }
        /* porta aperta: totum solum patet */
        harena_hypogeum_medium(&l.h, l.h.solum.clavis, &x, &z);
        l.h.clavis = VERUM;
        {
            constans HypogeumOstium* o =
                &l.h.solum.ostia[l.h.solum.porta];
            f32 tutus_x = a->x;
            f32 tutus_z = a->z;

            _athletam_ponere(&l, (f32)o->x - (f32)CAMPI_X * 0.25f,
                (f32)o->z - (f32)CAMPI_Z * 0.25f);
            _gradus(&l, _quies(), I);
            _athletam_ponere(&l, tutus_x, tutus_z);
        }
        _inundare(&l, _visae);
        sine_fine += l.h.porta && _attingitur(&l, _visae,
            l.h.solum.trochlea) ? ZEPHYRUM : I;
    }
    imprimere("natatio: %u loci in aqua\n", lacus);
    CREDO_VERUM(lacus > C);
    CREDO_AEQUALIS_I32(clausi, ZEPHYRUM);
    CREDO_AEQUALIS_I32(transiti, ZEPHYRUM);
    CREDO_AEQUALIS_I32(sine_clave, ZEPHYRUM);
    CREDO_AEQUALIS_I32(sine_fine, ZEPHYRUM);

    CREDO_GRADUS("natans nihil perdit, nec ferit nec fugit");
    per (k = I, j = CAMPUS; k < C && j == CAMPUS; k++)
    {
        (vacuum)_cisterna(&l, (i64)k, (s32)III);
        _inundare(&l, _visae);
        per (j = ZEPHYRUM; j < CAMPUS; j++)
        {
            si (   _visae[j]
                && _aqua_est(&l, _campi_x(j), _campi_z(j), &y))
            {
                frange;
            }
        }
    }
    CREDO_VERUM(j < CAMPUS);
    x = _campi_x(j);
    z = _campi_z(j);
    _athletam_ponere(&l, x, z);
    a->y  = 1.0f;
    k     = (i32)a->vita;
    _gradus(&l, _quies(), CC);
    CREDO_AEQUALIS_S32(a->vita, (s32)k);
    CREDO_VERUM(a->natat && a->in_solo);
    CREDO_VERUM(a->x == x && a->z == z);
    CREDO_VERUM(fabs((f64)(a->y - HARENA_HYPOGEUM_NATANS)) < 0.001);
    v.ictus  = VERUM;
    v.fuga   = VERUM;
    _gradus(&l, v, I);
    CREDO_VERUM(a->actus == PUGNA_LIBER);

    CREDO_GRADUS("creaturae e ponte natantem non laedunt");
    per (k = I; k <= XXX; k++)
    {
        i32 n;

        (vacuum)_cisterna(&l, (i64)k, (s32)III);
        per (j = ZEPHYRUM; j < l.h.solum.cubiculorum; j++)
        {
            si (l.h.solum.cubicula[j].forma == HYPOGEUM_PONTES)
            {
                frange;
            }
        }
        si (j == l.h.solum.cubiculorum)
        {
            perge;
        }
        harena_hypogeum_medium(&l.h, j, &x, &z);
        /* ad angulum ipsum soli medii: contactus attingeret */
        _athletam_ponere(&l, x + 2.4f, z + 2.4f);
        a->y  = HARENA_HYPOGEUM_NATANS;
        j     = a->vita;
        per (n = ZEPHYRUM; n < CCC; n++)
        {
            i32 q;

            /* limaces vigiles in angulo ipso tenentur */
            per (q = ZEPHYRUM; n % LX == ZEPHYRUM
                && q < PUGNA_CREATURAE; q++)
            {
                PugnaCreatura* s = &l.p.creaturae[q];

                si (   s->adest && !s->dormit && !s->aliena
                    && s->genus == PUGNA_LIMAX)
                {
                    s->x = x + 1.7f;
                    s->z = z + 1.7f;
                }
            }
            _gradus(&l, _quies(), I);
        }
        CREDO_FALSUM(pugna_athletam_ferire(&l.p, &l.m, ZEPHYRUM, I,
            1.0f, 0.0f));
        vigiles  += _vigiles(&l.p) > ZEPHYRUM ? I : ZEPHYRUM;
        laesi    += a->vita < j ? I : ZEPHYRUM;
        CREDO_VERUM(a->natat);
    }
    imprimere("natatio: vigiles in %u cubiculis, laesi %u\n", vigiles,
        laesi);
    CREDO_VERUM(vigiles > ZEPHYRUM);
    CREDO_AEQUALIS_I32(laesi, ZEPHYRUM);

    CREDO_GRADUS("automaton ex aqua integrum exit, et paulum tutum");
    per (k = I; k <= XXX; k++)
    {
        i32 n;

        (vacuum)_cisterna(&l, (i64)k, (s32)III);
        per (j = ZEPHYRUM; j < l.h.solum.cubiculorum; j++)
        {
            si (l.h.solum.cubicula[j].forma == HYPOGEUM_PONTES)
            {
                frange;
            }
        }
        si (j == l.h.solum.cubiculorum)
        {
            perge;
        }
        harena_hypogeum_medium(&l.h, j, &x, &z);
        _athletam_ponere(&l, x + 4.0f, z + 4.0f);
        a->y  = HARENA_HYPOGEUM_NATANS;
        j     = a->vita;
        _gradus(&l, _quies(), CCC);
        per (n = ZEPHYRUM; n < DC && a->natat; n++)
        {
            _gradus(&l, harena_hypogeum_automaton(&l.h, &l.p,
                ZEPHYRUM), I);
        }
        haerent += a->natat || a->vita < j || a->tutum < 0.9f ? I
            : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(haerent, ZEPHYRUM);

    per (k = I, j = CAMPUS; k < C && j == CAMPUS; k++)
    {
        (vacuum)_cisterna(&l, (i64)k, (s32)III);
        _inundare(&l, _visae);
        per (j = ZEPHYRUM; j < CAMPUS; j++)
        {
            si (   _visae[j]
                && _aqua_est(&l, _campi_x(j), _campi_z(j), &y))
            {
                frange;
            }
        }
    }
    _athletam_ponere(&l, _campi_x(j), _campi_z(j));
    a->y = HARENA_HYPOGEUM_NATANS;
    CREDO_GRADUS("saltus ex aqua super oram fert");
    _gradus(&l, _quies(), XXX);
    v         = _quies();
    v.saltus  = VERUM;
    per (k = ZEPHYRUM; k < LX; k++)
    {
        _gradus(&l, v, I);
        altissima = a->y > altissima ? a->y : altissima;
    }
    CREDO_VERUM(altissima > 0.4f);
    CREDO_VERUM(a->actus == PUGNA_LIBER);

    CREDO_GRADUS("qui altissime mersus est emergit");
    a->y = -10.0f;
    _gradus(&l, _quies(), CC);
    CREDO_VERUM(fabs((f64)(a->y - HARENA_HYPOGEUM_NATANS)) < 0.001);
}

interior vacuum
_sectio_addita (
    CredoContextus* c)
{
             Ludus  l;
      PugnaAthleta* a = &l.p.athletae[ZEPHYRUM];
    HarenaViaticum  v;
               f32  x;
               f32  z;
               s32  k;

    (vacuum)c;
    CREDO_GRADUS("sacellum integris servatur, laesos semel sanat");
    CREDO_VERUM(_solum_cum(&l, HYPOGEUM_SACELLUM, I) > ZEPHYRUM);
    harena_hypogeum_medium(&l.h, l.h.solum.sacellum, &x, &z);
    _athletam_ponere(&l, x, z + 1.5f);
    _gradus(&l, _quies(), I);
    CREDO_FALSUM(l.h.sacellum);
    CREDO_VERUM(l.h.ad_sacellum);
    a->vita = I;
    _gradus(&l, _quies(), I);
    CREDO_VERUM(l.h.sacellum);
    CREDO_AEQUALIS_S32(a->vita, l.m.vita);
    a->vita = I;
    _gradus(&l, _quies(), II);
    CREDO_AEQUALIS_S32(a->vita, (s32)I);

    CREDO_GRADUS("arca custodibus victis cor addit");
    CREDO_VERUM(_solum_cum(&l, HYPOGEUM_THESAURUS, I) > ZEPHYRUM);
    harena_hypogeum_medium(&l.h, l.h.solum.thesaurus, &x, &z);
    _athletam_ponere(&l, x, z + 1.5f);
    a->tutum = 100.0f;
    _gradus(&l, _quies(), I);
    CREDO_VERUM(l.h.custodes);
    CREDO_FALSUM(l.h.thesaurus);
    per (k = ZEPHYRUM; k < l.h.incolae.numerus; k++)
    {
        l.h.status[k].victa  = VERUM;
        l.h.status[k].id     = ZEPHYRUM;
    }
    memset(l.p.creaturae, ZEPHYRUM, magnitudo(l.p.creaturae));
    _athletam_ponere(&l, x, z + 1.5f);
    _gradus(&l, _quies(), I);
    CREDO_VERUM(l.h.thesaurus);
    CREDO_AEQUALIS_S32(a->vita, l.m.vita + I);

    CREDO_GRADUS("solum alienum: exspectat, viaticum redit");
    l.h.alia_per  = II;
    l.h.amuleta   = II;
    l.h.trochlea  = VERUM;
    a->vita       = II;
    harena_hypogeum_medium(&l.h, l.h.solum.demersum, &x, &z);
    _athletam_ponere(&l, x, z);
    l.h.capsae[l.h.ruderum_capsa].minimum[COLLISIO_Y] = -20.0f;
    l.h.capsae[l.h.ruderum_capsa].maximum[COLLISIO_Y] = -18.0f;
    _gradus(&l, _quies(), HARENA_HYPOGEUM_TRANSITUS + X);
    CREDO_VERUM(l.h.exspectat);
    CREDO_AEQUALIS_S32(l.h.solum.profunditas, (s32)I);
    harena_hypogeum_viaticum(&l.h, &l.p, &v);
    CREDO_AEQUALIS_S32(v.profunditas, (s32)II);
    CREDO_AEQUALIS_S32(v.vita[ZEPHYRUM], (s32)II);
    CREDO_AEQUALIS_S32(v.vita_addita, (s32)I);
    v.profunditas++;
    CREDO_VERUM(harena_hypogeum_ex_viatico(&l.h, &l.p, &l.m,
        &l.incolarum, &v));
    CREDO_FALSUM(l.h.exspectat);
    CREDO_AEQUALIS_S32(l.h.solum.profunditas, (s32)III);
    CREDO_AEQUALIS_S32(a->vita, (s32)II + HARENA_HYPOGEUM_REFECTIO);
    CREDO_AEQUALIS_S32(l.h.amuleta, (s32)II);
    CREDO_AEQUALIS_I32(l.h.alia_per, (i32)II);
    CREDO_VERUM(l.h.solum.arena != HYPOGEUM_ABEST);
}

interior HarenaNotitiaFructus
_notitia (
              HarenaSedes* s,
                      i32  sedes,
    ModeramenNotitiaGenus  genus,
                      i32  bullae)
{
    ModeramenNotitia n;

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.sedes          = sedes;
    n.genus          = genus;
    n.lectio.bullae  = bullae;
    redde harena_sedes_accipere(s, &n, VERUM);
}

interior vacuum
_sectio_sedes (
    CredoContextus* c)
{
    HarenaSedes s;
            i32 initium  = I << MODERAMEN_BULLA_INITIUM;
            i32 ictus    = I << MODERAMEN_BULLA_SINISTRA;

    (vacuum)c;
    CREDO_GRADUS("moderamen solum: initium ludum sistit");
    harena_sedes_initiare(&s);
    CREDO_VERUM(_notitia(&s, ZEPHYRUM, MODERAMEN_NOTITIA_CONEXA,
        ZEPHYRUM) == HARENA_NOTITIA_PRIMI);
    CREDO_VERUM(_notitia(&s, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA,
        initium) == HARENA_NOTITIA_PRIMI);
    CREDO_VERUM(_notitia(&s, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA, ictus)
        == HARENA_NOTITIA_PRIMI);
    CREDO_AEQUALIS_S32(s.prima, (s32)ZEPHYRUM);
    CREDO_VERUM(_notitia(&s, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA,
        initium) == HARENA_NOTITIA_PRIMI);

    CREDO_GRADUS("moderamen alterum initio accedit");
    CREDO_VERUM(_notitia(&s, I, MODERAMEN_NOTITIA_CONEXA, ZEPHYRUM)
        == HARENA_NOTITIA_PRIMI);
    CREDO_VERUM(_notitia(&s, I, MODERAMEN_NOTITIA_MUTATA, initium)
        == HARENA_NOTITIA_ACCEDIT);
    CREDO_VERUM(_notitia(&s, I, MODERAMEN_NOTITIA_MUTATA, ictus)
        == HARENA_NOTITIA_SECUNDI);
    CREDO_VERUM(_notitia(&s, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA, ictus)
        == HARENA_NOTITIA_PRIMI);

    CREDO_GRADUS("seiunctum redit");
    CREDO_VERUM(_notitia(&s, I, MODERAMEN_NOTITIA_SEIUNCTA, ZEPHYRUM)
        == HARENA_NOTITIA_ABEST);
    CREDO_VERUM(s.exspectat);
    CREDO_VERUM(_notitia(&s, II, MODERAMEN_NOTITIA_MUTATA, initium)
        == HARENA_NOTITIA_ACCEDIT);
    harena_sedes_dimittere(&s);
    CREDO_VERUM(_notitia(&s, II, MODERAMEN_NOTITIA_MUTATA, ictus)
        == HARENA_NOTITIA_PRIMI);

    CREDO_GRADUS("primus clavibus: moderamen unum secundi est");
    harena_sedes_initiare(&s);
    s.claviatura = VERUM;
    CREDO_VERUM(_notitia(&s, ZEPHYRUM, MODERAMEN_NOTITIA_MUTATA,
        initium) == HARENA_NOTITIA_ACCEDIT);
}

/* solum ubi dolia bina iuxta stant et in latere x muro clausa; index
 * prioris, creaturis remotis */
interior s32
_dolia_bina (
    Ludus* l)
{
    i64 semen;
    i32 k;

    per (semen = I; semen < M; semen++)
    {
        (vacuum)_incipere(l, semen);
        per (k = ZEPHYRUM; k + I < l->h.doliorum; k++)
        {
                 constans HarenaDolium* d = &l->h.dolia[k];
            constans HypogeumCubiculum* q
                = &l->h.solum.cubicula[d->cubiculum];

            si (   q->forma       == HYPOGEUM_PLANA && q->dolia == II
                && q->dolii_locus == ZEPHYRUM
                && q->munus       == HYPOGEUM_COMMUNE)
            {
                i32 j;
                b32 amplum = FALSUM;

                per (j = ZEPHYRUM; j < HARENA_HYPOGEUM_MURI; j++)
                {
                    HarenaMurus m = harena_hypogeum_murus(&l->h, j);

                    amplum = amplum || (m.amplum && (m.a
                        == d->cubiculum || m.b == d->cubiculum));
                }
                si (!amplum)
                {
                    l->h.incolae.numerus = ZEPHYRUM;
                    redde (s32)k;
                }
            }
        }
    }
    redde -I;
}

interior vacuum
_sectio_dolia (
    CredoContextus* c)
{
             Ludus  l;
           Piscina* piscina  = piscina_generare_dynamicum("dolia",
               M * CCLVI);
       HarenaDolia* corpora  = harena_dolia_creare(piscina);
      PugnaAthleta* a        = &l.p.athletae[ZEPHYRUM];
      HarenaDolium* d;
     PugnaVoluntas  ferit = _quies();
    ExplosioTactus  tacti[EXPLOSIO_TACTI];
               s32  hic;
               i32  prope;
               i32  trans;
               i32  k;
               s32  vita;

    (vacuum)c;
    CREDO_GRADUS("vis cum distantia decrescit");
    CREDO_VERUM(explosio_pars(0.0f, 3.0f) == 1.0f);
    CREDO_VERUM(explosio_pars(3.1f, 3.0f) == 0.0f);
    CREDO_VERUM(explosio_pars(2.0f, 3.0f) < explosio_pars(1.0f, 3.0f));

    CREDO_GRADUS("ictus accendit, mora numeratur, deinde explodit");
    hic = _dolia_bina(&l);
    CREDO_NECESSE(hic >= ZEPHYRUM);
    CREDO_NECESSE(corpora != NIHIL);
    CREDO_VERUM(harena_hypogeum_dolia_dare(&l.h, corpora));
    d = &l.h.dolia[hic];
    _athletam_ponere(&l, d->x, d->z + 1.1f);
    a->ante_x    = 0.0f;
    a->ante_z    = -1.0f;
    ferit.ictus  = VERUM;
    _gradus(&l, ferit, I);
    per (k = ZEPHYRUM; k < XXX && d->status == HARENA_DOLIUM_STAT; k++)
    {
        _gradus(&l, _quies(), I);
    }
    CREDO_AEQUALIS_S32((s32)d->status, (s32)HARENA_DOLIUM_ARDET);
    CREDO_AEQUALIS_S32(d->mora, l.incolarum.dolii_mora);
    /* prope: moritur; trans murum: intacta */
    prope = pugna_creaturam_addere(&l.p, &l.m, PUGNA_LIMAX, 1.0f,
        d->x + 1.5f, d->z);
    trans = pugna_creaturam_addere(&l.p, &l.m, PUGNA_LIMAX, 1.0f,
        d->x - 4.0f, d->z);
    CREDO_NECESSE(prope != PUGNA_NEMO && trans != PUGNA_NEMO);
    l.p.creaturae[prope].y  = 0.0f;
    l.p.creaturae[trans].y  = 0.0f;
    d->mora                 = I;
    vita                    = a->vita;
    CREDO_VERUM(explosio_tangere(&l.p, d->x, 0.0f, d->z, 5.0f, 1.0f,
        tacti) == III);
    l.incolarum.dolii_radius = XX;
    _gradus(&l, _quies(), I);
    CREDO_AEQUALIS_S32((s32)d->status, (s32)HARENA_DOLIUM_ABEST);
    CREDO_VERUM(l.h.capsae[d->capsa].maximum[COLLISIO_Y] < -10.0f);
    CREDO_VERUM(l.p.creaturae[prope].vita <= ZEPHYRUM);
    CREDO_AEQUALIS_S32(l.p.creaturae[trans].vita, l.m.limax_vita);
    CREDO_AEQUALIS_S32(a->vita, vita - I);

    CREDO_GRADUS("dolium vicinum paulo post sequitur");
    CREDO_AEQUALIS_S32((s32)l.h.dolia[hic + I].status,
        (s32)HARENA_DOLIUM_ARDET);
    _gradus(&l, _quies(), XXX);
    CREDO_AEQUALIS_S32((s32)l.h.dolia[hic + I].status,
        (s32)HARENA_DOLIUM_ABEST);

    CREDO_GRADUS("damnum athletae 0: tutus");
    hic                                = _dolia_bina(&l);
    CREDO_VERUM(harena_hypogeum_dolia_dare(&l.h, corpora));
    d                                  = &l.h.dolia[hic];
    l.incolarum.dolii_damnum_athletae  = ZEPHYRUM;
    _athletam_ponere(&l, d->x, d->z + 1.1f);
    vita       = a->vita;
    d->status  = HARENA_DOLIUM_ARDET;
    d->mora    = I;
    _gradus(&l, _quies(), I);
    CREDO_AEQUALIS_S32((s32)d->status, (s32)HARENA_DOLIUM_ABEST);
    CREDO_AEQUALIS_S32(a->vita, vita);
    piscina_destruere(piscina);
}

/* regula prior (explosio.h et linea supra res humiles) oraculum est:
 * in solis planis eadem vis eosdem tangit. Redde: discrepantiae */
interior i32
_regulam_priorem_conferre (
            Ludus* l,
      HarenaDolia* corpora,
             Sors* sors,
              i32* collata)
{
    i32 prava = ZEPHYRUM;
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < l->h.doliorum; j++)
    {
         ExplosioTactus  tacti[EXPLOSIO_TACTI];
         ExplosioTactus  boni[EXPLOSIO_TACTI];
           HarenaDolium* d = &l->h.dolia[j];
                    i32  numerus;
                    i32  bonorum = ZEPHYRUM;

        si (l->h.solum.cubicula[d->cubiculum].forma >= HYPOGEUM_PULPITA)
        {
            perge;
        }
        CREDO_VERUM(harena_hypogeum_dolia_dare(&l->h, corpora));
        per (k = ZEPHYRUM; k < X; k++)
        {
            PugnaCreatura* c = &l->p.creaturae[k];

            memset(c, ZEPHYRUM, magnitudo(*c));
            c->adest  = VERUM;
            c->vita   = M;
            c->scala  = k % II ? 1.0f : 0.6f;
            c->x      = d->x + (sors_f32(sors) - 0.5f) * 9.0f;
            c->z      = d->z + (sors_f32(sors) - 0.5f) * 9.0f;
        }
        l->p.athletae[ZEPHYRUM].x  = d->x + (sors_f32(sors) - 0.5f)
            * 6.0f;
        l->p.athletae[ZEPHYRUM].z  = d->z + (sors_f32(sors) - 0.5f)
            * 6.0f;
        l->p.athletae[ZEPHYRUM].y  = 0.0f;
        numerus = explosio_tangere(&l->p, d->x, 0.0f, d->z, 3.5f, 1.0f,
            tacti);
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            f32 x = tacti[k].athleta
                ? l->p.athletae[tacti[k].index].x
                : l->p.creaturae[tacti[k].index].x;
            f32 z = tacti[k].athleta
                ? l->p.athletae[tacti[k].index].z
                : l->p.creaturae[tacti[k].index].z;

            si (harena_hypogeum_linea_patet(&l->h, d->x, d->z, x, z))
            {
                boni[bonorum++] = tacti[k];
            }
        }
        d->status  = HARENA_DOLIUM_ARDET;
        d->mora    = I;
        si (harena_dolia_gradi(corpora, l->h.dolia, l->h.doliorum,
            l->h.capsae, 3.5f, XII, &l->p) != I)
        {
            prava++;
            perge;
        }
        numerus   = harena_dolia_explosio(corpora, ZEPHYRUM)->tactorum;
        *collata  += bonorum;
        si (numerus != bonorum)
        {
            prava++;
            perge;
        }
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            constans ExplosioTactus* t = harena_dolia_tactus(corpora,
                harena_dolia_explosio(corpora, ZEPHYRUM)->primus + k);

            si (   t->athleta != boni[k].athleta
                || t->index   != boni[k].index
                || t->ad_x    != boni[k].ad_x || t->ad_z != boni[k].ad_z
                || fabs((f64)(t->vis - boni[k].vis)) > 0.001)
            {
                prava++;
            }
        }
    }
    redde prava;
}

interior vacuum
_sectio_dolia_mota (
    CredoContextus* c)
{
        Ludus  l;
      Piscina* piscina  = piscina_generare_dynamicum("dolia mota",
          M * CCLVI);
  HarenaDolia* corpora  = harena_dolia_creare(piscina);
  HarenaDolia* altera   = harena_dolia_creare(piscina);
         Sors  sors;
          i64  semen;
          i32  collata  = ZEPHYRUM;
          i32  prava    = ZEPHYRUM;
          i32  sola     = ZEPHYRUM;
          i32  mota     = ZEPHYRUM;
          i32  manent   = ZEPHYRUM;
          i32  k;

    (vacuum)c;
    CREDO_NECESSE(corpora != NIHIL && altera != NIHIL);
    sors_seminare(&sors, VII, ZEPHYRUM);

    CREDO_GRADUS("vis in plano eadem ac regula prior");
    per (semen = I; semen <= SOLA; semen++)
    {
        (vacuum)_incipere(&l, semen);
        prava += _regulam_priorem_conferre(&l, corpora, &sors,
            &collata);
    }
    imprimere("tactus collati: %u, discrepantiae: %u\n", collata,
        prava);
    CREDO_MAIOR_I32(collata, D);
    /* radius nunc ad latus proximum tendit, non ad medium: iuxta
     * columnas et angulos murorum discrepant, alibi non */
    CREDO_VERUM(prava * XX <= collata);

    CREDO_GRADUS("dolium pulsum: capsa et cellae sequuntur; quod manet"
        " iterum accenditur; mundus iam usus et novus idem dant");
    prava = ZEPHYRUM;
    per (semen = I; semen <= SOLA; semen++)
    {
        HarenaDolium finis[HARENA_HYPOGEUM_DOLIA];
                 i32 cursus;

        per (cursus = ZEPHYRUM; cursus < II; cursus++)
        {
            HarenaDolia* hic = cursus ? altera : corpora;

            (vacuum)_incipere(&l, semen);
            l.h.incolae.numerus = ZEPHYRUM;
            si (l.h.doliorum == ZEPHYRUM)
            {
                frange;
            }
            CREDO_VERUM(harena_hypogeum_dolia_dare(&l.h, hic));
            per (k = ZEPHYRUM; k < l.h.doliorum; k += II)
            {
                l.h.dolia[k].status  = HARENA_DOLIUM_ARDET;
                l.h.dolia[k].mora    = (s32)(I + k * III);
            }
            _gradus(&l, _quies(), CCC);
            si (cursus == ZEPHYRUM)
            {
                memcpy(finis, l.h.dolia, magnitudo(finis));
                sola++;
                perge;
            }
            prava += memcmp(finis, l.h.dolia, magnitudo(finis))
                != ZEPHYRUM;
        }
        per (k = ZEPHYRUM; k < l.h.doliorum; k++)
        {
            HarenaDolium* d = &l.h.dolia[k];
           CollisioCapsa* q = &l.h.capsae[d->capsa];

            mota += d->motum ? I : ZEPHYRUM;
            si (d->status != HARENA_DOLIUM_STAT)
            {
                prava += q->maximum[COLLISIO_Y] > -10.0f;
                perge;
            }
            manent++;
            prava += q->minimum[COLLISIO_X] != d->x - 0.5f
                || q->maximum[COLLISIO_Z] != d->z + 0.5f;
            harena_hypogeum_dolia_accendere(&l.h, &l.p, &l.incolarum,
                d->x, d->z, 0.1f);
            prava += d->status != HARENA_DOLIUM_ARDET;
        }
    }
    imprimere("sola: %u, mota: %u, manent: %u\n", sola, mota, manent);
    CREDO_AEQUALIS_I32(prava, ZEPHYRUM);
    CREDO_MAIOR_I32(mota, ZEPHYRUM);
    CREDO_MAIOR_I32(manent, ZEPHYRUM);

    CREDO_GRADUS("sine corporibus dolia non accenduntur");
    CREDO_NECESSE(_dolia_bina(&l) >= ZEPHYRUM);
    harena_hypogeum_dolia_accendere(&l.h, &l.p, &l.incolarum,
        l.h.dolia[ZEPHYRUM].x, l.h.dolia[ZEPHYRUM].z, 1.0f);
    CREDO_VERUM(l.h.dolia[ZEPHYRUM].status == HARENA_DOLIUM_STAT);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_gigas (
    CredoContextus* c)
{
      GigasMores  gigantis = gigas_mores_ordinarii();
           Ludus  l;
    PugnaAthleta* a = &l.p.athletae[ZEPHYRUM];
             f32  x;
             f32  z;
             i32  k;

    (vacuum)c;
    CREDO_GRADUS("in arena dormit, incolae alii absunt");
    (vacuum)_incipere(&l, VII);
    l.h.gigantis = &gigantis;
    CREDO_NECESSE(hypogeum_struere(VII, ZEPHYRUM, ZEPHYRUM, III,
        &l.h.solum, NIHIL));
    CREDO_NECESSE(harena_hypogeum_resurgere(&l.h, &l.p, &l.m,
        &l.incolarum));
    _gradus(&l, _quies(), CC);
    CREDO_VERUM(l.h.gigantes.singuli[ZEPHYRUM].adest);
    CREDO_AEQUALIS_S32((s32)l.h.gigantes.singuli[ZEPHYRUM].actus,
        (s32)GIGAS_DORMIT);
    /* fines undarum: tota aula, ubicumque in hypogeo est, nec ultra */
    per (k = ZEPHYRUM; (s32)k < l.h.solum.cubiculorum; k++)
    {
        f32 m_x;
        f32 m_z;

        harena_hypogeum_medium(&l.h, (s32)k, &m_x, &m_z);
        CREDO_AEQUALIS_I32((i32)gigas_intra_fines(&l.h.gigantes.singuli[ZEPHYRUM],
            m_x, m_z),
            (i32)((s32)k == l.h.solum.arena
            || (s32)k == l.h.solum.trochlea));
    }
    CREDO_AEQUALIS_S32(harena_hypogeum_cubiculum(&l.h,
        l.p.creaturae[l.h.gigantes.singuli[ZEPHYRUM].index].x,
        l.p.creaturae[l.h.gigantes.singuli[ZEPHYRUM].index].z, 0.0f),
        l.h.solum.arena);

    CREDO_GRADUS("lusor intrat: surgit; trochlea clausa est");
    harena_hypogeum_medium(&l.h, l.h.solum.trochlea, &x, &z);
    _athletam_ponere(&l, x, z);
    _gradus(&l, _quies(), II);
    CREDO_VERUM(l.h.ad_gigantem);
    CREDO_FALSUM(l.h.trochlea);
    per (k = ZEPHYRUM; k < CC; k++)
    {
        a->vita = V;
        _gradus(&l, _quies(), I);
    }
    CREDO_VERUM(l.h.gigantes.singuli[ZEPHYRUM].actus != GIGAS_DORMIT);
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        CREDO_VERUM(!l.p.creaturae[k].adest
            || k == l.h.gigantes.singuli[ZEPHYRUM].index
            || !(harena_hypogeum_cubiculum(&l.h, l.p.creaturae[k].x,
                l.p.creaturae[k].z, 0.0f) == l.h.solum.arena));
    }

    CREDO_GRADUS("qui abit tutus est, et gigas redormit in aula");
    harena_hypogeum_medium(&l.h, l.h.solum.scala, &x, &z);
    per (k = ZEPHYRUM; k < M; k++)
    {
        si (k == ZEPHYRUM)
        {
            _athletam_ponere(&l, x, z + 3.0f);
        }
        _gradus(&l, _quies(), I);
    }
    CREDO_AEQUALIS_S32((s32)l.h.gigantes.singuli[ZEPHYRUM].actus,
        (s32)GIGAS_DORMIT);
    CREDO_VERUM(harena_hypogeum_cubiculum(&l.h,
        l.p.creaturae[l.h.gigantes.singuli[ZEPHYRUM].index].x,
        l.p.creaturae[l.h.gigantes.singuli[ZEPHYRUM].index].z, 0.0f)
            == l.h.solum.arena
        || harena_hypogeum_cubiculum(&l.h,
        l.p.creaturae[l.h.gigantes.singuli[ZEPHYRUM].index].x,
        l.p.creaturae[l.h.gigantes.singuli[ZEPHYRUM].index].z, 0.0f)
            == l.h.solum.trochlea);

    CREDO_GRADUS("victus: trochlea movetur");
    l.h.gigantes.singuli[ZEPHYRUM].vita = ZEPHYRUM;
    _gradus(&l, _quies(), II);
    CREDO_VERUM(l.h.gigas_victus);
    CREDO_AEQUALIS_S32((s32)l.h.nuntius, (s32)HARENA_NUNTIUS_GIGAS);
    harena_hypogeum_medium(&l.h, l.h.solum.trochlea, &x, &z);
    _athletam_ponere(&l, x, z);
    _gradus(&l, _quies(), II);
    CREDO_VERUM(l.h.trochlea);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "capsae", _sectio_capsae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "incolae", _sectio_incolae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "res", _sectio_res, NIHIL, NIHIL, NIHIL, NIHIL },
    { "profunda", _sectio_profunda, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cursus", _sectio_cursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "duo", _sectio_duo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "saltus", _sectio_saltus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "hiatus", _sectio_hiatus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "natatio", _sectio_natat, _aquam_parare, NIHIL, NIHIL,
        NIHIL },
    { "addita", _sectio_addita, NIHIL, NIHIL, NIHIL, NIHIL },
    { "dolia", _sectio_dolia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "dolia mota", _sectio_dolia_mota, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gigas", _sectio_gigas, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sedes", _sectio_sedes, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_hypogeum", SECTIONES);
}
