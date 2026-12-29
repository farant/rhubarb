/* probatio_harena_hypogeum.c - sola generata ut campus certaminis:
 * capsae, incolae, clavis, porta, descensus, resurrectio, automaton */

#include "latina.h"
#include "credo.h"
#include "harena_hypogeum.h"
#include "harena_sedes.h"
#include "pugna.h"
#include "pugna_mores.h"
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
        plurimae = l.p.capsarum > plurimae ? l.p.capsarum : plurimae;
        /* ultima est trochlea: si series plena esset, deesset */
        si (l.p.capsarum >= PUGNA_CAPSAE)
        {
            prava++;
        }
    }
    CREDO_AEQUALIS_I32(prava, ZEPHYRUM);
    imprimere("capsae plurimae: %u ex %u\n", plurimae, PUGNA_CAPSAE);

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
               i32 prava = ZEPHYRUM;

    (vacuum)c;
    CREDO_GRADUS("solum primum mores ipsos habet");
    CREDO_AEQUALIS_I32((i32)memcmp(&m, &n, magnitudo(m)), ZEPHYRUM);

    CREDO_GRADUS("inferius plures, et adhuc capiuntur");
    per (k = I; k <= XL; k++)
    {
        n = harena_hypogeum_mores_profundi(&m, k);
        si (   !hypogeum_struere(VII, ZEPHYRUM, ZEPHYRUM, k, &solum,
                NIHIL)
            || !hypogeum_incolas_distribuere(&solum, &n, ZEPHYRUM,
                &incolae, NIHIL))
        {
            prava++;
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
    l.p.capsarum = I;            /* sine muris */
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

hic_manens constans CredoSectio SECTIONES[] = {
    { "capsae", _sectio_capsae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "incolae", _sectio_incolae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "res", _sectio_res, NIHIL, NIHIL, NIHIL, NIHIL },
    { "profunda", _sectio_profunda, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cursus", _sectio_cursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "duo", _sectio_duo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sedes", _sectio_sedes, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_hypogeum", SECTIONES);
}
