/* probatio_gigas.c - hostis ingens (gigas.h): oppugnationes tres et
 * quomodo vitentur, occasiones, gradus vitae, duo lusores, terra vera */
#include "latina.h"
#include "constitutio.h"
#include "credo.h"
#include "gigas.h"
#include "gigas_mores.h"
#include "piscina.h"
#include "pugna.h"
#include "pugna_mores.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

nomen structura {
         Gigas g;
         Pugna p;
    PugnaMores m;
    GigasMores gm;
} Certamen;

interior PugnaCreatura*
_corpus (
    Certamen* c)
{
    redde &c->p.creaturae[c->g.index];
}

interior vacuum
_incipere (
    Certamen* c,
         i32  athletarum)
{
    c->m   = pugna_mores_ordinarii();
    c->gm  = gigas_mores_ordinarii();
    gigas_incipere(&c->g, &c->p, &c->m, &c->gm, athletarum, VII);
}

/* athletas immotos; saltus lusoris primi, si petitur. Redde: quot
 * eventus generis */
interior i32
_gradus (
             Certamen* c,
                  b32  saltus,
                  i32  numerus,
    GigasEventusGenus  genus)
{
    PugnaVoluntas v[PUGNA_ATHLETAE];
              i32 visi = ZEPHYRUM;
              i32 j;
              i32 k;

    memset(v, ZEPHYRUM, magnitudo(v));
    v[ZEPHYRUM].saltus = saltus;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        gigas_gradi(&c->g, &c->p, &c->m, &c->gm, v, PUGNA_DT);
        per (j = ZEPHYRUM; j < c->g.eventuum; j++)
        {
            visi += c->g.eventus[j].genus == genus ? I : ZEPHYRUM;
        }
    }
    redde visi;
}

/* gigas in medio, ad +z spectans, actu posito; athleta ante eum */
interior vacuum
_parare (
      Certamen* c,
    GigasActus  actus,
           f32  admonitio,
           f32  distantia)
{
    PugnaCreatura* b;

    _incipere(c, I);
    b                          = _corpus(c);
    b->x                       = 0.0f;
    b->z                       = -5.0f;
    b->ante_x                  = 0.0f;
    b->ante_z                  = 1.0f;
    c->p.athletae[ZEPHYRUM].x  = 0.0f;
    c->p.athletae[ZEPHYRUM].z  = -5.0f + distantia;
    c->g.actus                 = actus;
    c->g.tempus                = 0.0f;
    c->g.admonitio             = admonitio;
    c->g.meta_x                = 0.0f;
    c->g.meta_z                = -5.0f + distantia;
}

interior vacuum
_sectio_iactus (
    CredoContextus* contextus)
{
        Certamen  c;
    PugnaAthleta* a = &c.p.athletae[ZEPHYRUM];
             s32  vita;

    (vacuum)contextus;
    CREDO_GRADUS("dormit, surgit, rugit; dum surgit laedi nequit");
    _incipere(&c, I);
    CREDO_VERUM (c.g.actus == GIGAS_DORMIT);
    CREDO_AEQUALIS_I32 (_gradus(&c, FALSUM, 90, GIGAS_EVENTUS_SURGIT),
        I);
    CREDO_FALSUM (gigas_quatere(&c.g, &c.p, V, 1.0f));
    CREDO_AEQUALIS_I32 (_gradus(&c, FALSUM, 120, GIGAS_EVENTUS_RUGIT),
        I);
    CREDO_AEQUALIS_S32 (c.g.vita, c.g.vita_summa);

    CREDO_GRADUS("saxum immotum ferit");
    _parare(&c, GIGAS_IACIT, 0.5f, 9.0f);
    vita = a->vita;
    CREDO_AEQUALIS_I32 (_gradus(&c, FALSUM, 100,
        GIGAS_EVENTUS_FRANGITUR), I);
    CREDO_AEQUALIS_S32 (a->vita, vita - c.gm.damnum);

    CREDO_GRADUS("qui a loco signato abiit salvus est");
    _parare(&c, GIGAS_IACIT, 0.5f, 9.0f);
    CREDO_AEQUALIS_I32 (_gradus(&c, FALSUM, 34, GIGAS_EVENTUS_IACIT),
        I);
    a->x += c.gm.iactus_radius + 0.2f;
    CREDO_AEQUALIS_I32 (_gradus(&c, FALSUM, 70,
        GIGAS_EVENTUS_FRANGITUR), I);
    CREDO_AEQUALIS_S32 (a->vita, vita);
}

interior vacuum
_sectio_unda (
    CredoContextus* contextus)
{
        Certamen  c;
    PugnaAthleta* a = &c.p.athletae[ZEPHYRUM];
             s32  vita;
             i32  k;

    (vacuum)contextus;
    CREDO_GRADUS("unda stantem ferit, semel");
    _parare(&c, GIGAS_QUASSAT, 0.3f, 10.0f);
    vita = a->vita;
    CREDO_AEQUALIS_I32 (_gradus(&c, FALSUM, 130, GIGAS_EVENTUS_UNDA),
        I);
    CREDO_AEQUALIS_S32 (a->vita, vita - c.gm.damnum);
    CREDO_VERUM (c.g.actus == GIGAS_HAERET && gigas_apertus(&c.g));

    CREDO_GRADUS("supra undam salitur");
    _parare(&c, GIGAS_QUASSAT, 0.3f, 10.0f);
    per (k = ZEPHYRUM; k < 200; k++)
    {
        constans GigasUnda* u = &c.g.undae[ZEPHYRUM];
                       f32  l = a->z - u->z - u->radius;

        (vacuum)_gradus(&c, u->adest && l > 0.0f && l < 1.2f, I,
            GIGAS_EVENTUS_UNDA);
    }
    CREDO_AEQUALIS_S32 (a->vita, vita);

    CREDO_GRADUS("ultra muros aulae unda non ferit");
    _parare(&c, GIGAS_QUASSAT, 0.3f, 10.0f);
    CREDO_VERUM (gigas_intra_fines(&c.g, a->x, a->z));
    gigas_fines_ponere(&c.g, a->x - 40.0f, a->x + 40.0f, a->z - 40.0f,
        a->z - 0.5f);
    CREDO_FALSUM (gigas_intra_fines(&c.g, a->x, a->z));
    CREDO_VERUM (gigas_intra_fines(&c.g, a->x, a->z - 1.0f));
    CREDO_AEQUALIS_I32 (_gradus(&c, FALSUM, 130, GIGAS_EVENTUS_UNDA),
        I);
    CREDO_AEQUALIS_S32 (a->vita, vita);

    CREDO_GRADUS("pugni ipsi proximum feriunt");
    _parare(&c, GIGAS_QUASSAT, 0.3f, 3.2f);
    CREDO_AEQUALIS_I32 (_gradus(&c, FALSUM, 20, GIGAS_EVENTUS_QUATIT),
        I);
    CREDO_AEQUALIS_S32 (a->vita, vita - c.gm.damnum);
}

interior vacuum
_sectio_verrere (
    CredoContextus* contextus)
{
        Certamen  c;
    PugnaAthleta* a = &c.p.athletae[ZEPHYRUM];
             s32  vita;

    (vacuum)contextus;
    CREDO_GRADUS("bracchium frontem verrit, deinde respirat");
    _parare(&c, GIGAS_VERRIT, 0.2f, 3.0f);
    vita = a->vita;
    CREDO_AEQUALIS_I32 (_gradus(&c, FALSUM, 30, GIGAS_EVENTUS_VERRIT),
        I);
    CREDO_AEQUALIS_S32 (a->vita, vita - c.gm.damnum);
    CREDO_VERUM (c.g.actus == GIGAS_RESPIRAT);

    CREDO_GRADUS("ultra radium et a tergo tutum est");
    _parare(&c, GIGAS_VERRIT, 0.2f, 4.2f);
    (vacuum)_gradus(&c, FALSUM, 30, GIGAS_EVENTUS_VERRIT);
    CREDO_AEQUALIS_S32 (a->vita, vita);
    _parare(&c, GIGAS_VERRIT, 0.01f, -2.5f);
    (vacuum)_gradus(&c, FALSUM, 14, GIGAS_EVENTUS_VERRIT);
    CREDO_AEQUALIS_S32 (a->vita, vita);
}

interior vacuum
_sectio_vita (
    CredoContextus* contextus)
{
    Certamen c;
         s32 vita;

    (vacuum)contextus;
    CREDO_GRADUS("clausus parum laeditur, apertus multiplicatum");
    _parare(&c, GIGAS_AMBULAT, 0.0f, 8.0f);
    c.g.mora  = 9.0f;
    vita      = c.g.vita;
    CREDO_VERUM (pugna_creaturam_percutere(&c.p, &c.m, c.g.index, VI,
        0.0f, 1.0f, 3.0f));
    CREDO_AEQUALIS_I32 (_gradus(&c, FALSUM, I, GIGAS_EVENTUS_RESISTIT),
        I);
    CREDO_AEQUALIS_S32 (c.g.vita, vita - c.gm.damnum_clausi);
    _parare(&c, GIGAS_HAERET, 3.0f, 8.0f);
    CREDO_VERUM (pugna_creaturam_percutere(&c.p, &c.m, c.g.index, IV,
        0.0f, 1.0f, 3.0f));
    CREDO_AEQUALIS_I32 (_gradus(&c, FALSUM, I, GIGAS_EVENTUS_DOLET),
        I);
    CREDO_AEQUALIS_S32 (c.g.vita, vita
        - (s32)(4.0f * c.gm.damnum_aperti + 0.5f));

    CREDO_GRADUS("ictus lusoris eum inveniunt");
    _parare(&c, GIGAS_HAERET, 9.0f, 2.2f);
    c.p.athletae[ZEPHYRUM].ante_x = 0.0f;
    c.p.athletae[ZEPHYRUM].ante_z = -1.0f;
    {
        PugnaVoluntas v[PUGNA_ATHLETAE];
                  i32 k;

        memset(v, ZEPHYRUM, magnitudo(v));
        per (k = ZEPHYRUM; k < 60; k++)
        {
            v[ZEPHYRUM].ictus = k % VIII < IV;
            gigas_gradi(&c.g, &c.p, &c.m, &c.gm, v, PUGNA_DT);
        }
    }
    CREDO_VERUM (c.g.vita < vita);

    CREDO_GRADUS("vis aliena: nocet et occasionem facit");
    _parare(&c, GIGAS_AMBULAT, 0.0f, 8.0f);
    CREDO_VERUM (gigas_quatere(&c.g, &c.p, X, 2.0f));
    CREDO_VERUM (gigas_apertus(&c.g));
    CREDO_AEQUALIS_S32 (c.g.vita, vita - X);
    (vacuum)_gradus(&c, FALSUM, 125, GIGAS_EVENTUS_TITUBAT);
    CREDO_FALSUM (gigas_apertus(&c.g));

    CREDO_GRADUS("gradus novi: rugit, corda cadunt, plures undae");
    _parare(&c, GIGAS_AMBULAT, 0.0f, 8.0f);
    (vacuum)gigas_quatere(&c.g, &c.p, vita - vita / IV, 0.0f);
    (vacuum)_gradus(&c, FALSUM, I, GIGAS_EVENTUS_RUGIT);
    CREDO_AEQUALIS_I32 (c.g.gradus, III);
    CREDO_VERUM (c.g.actus == GIGAS_RUGIT && c.p.dona[ZEPHYRUM].adest);
    CREDO_FALSUM (gigas_quatere(&c.g, &c.p, I, 0.0f));
    c.g.actus      = GIGAS_QUASSAT;
    c.g.tempus     = 0.0f;
    c.g.admonitio  = 0.1f;
    CREDO_AEQUALIS_I32 (_gradus(&c, FALSUM, 100, GIGAS_EVENTUS_UNDA),
        III);

    CREDO_GRADUS("moritur: victoria");
    _parare(&c, GIGAS_AMBULAT, 0.0f, 8.0f);
    (vacuum)gigas_quatere(&c.g, &c.p, vita, 0.0f);
    CREDO_AEQUALIS_I32 (_gradus(&c, FALSUM, 200, GIGAS_EVENTUS_CADIT),
        I);
    CREDO_VERUM (c.g.cecidit && c.p.exitus == PUGNA_VICTA);
    CREDO_VERUM (_corpus(&c)->adest);
}

interior vacuum
_sectio_duo (
    CredoContextus* contextus)
{
    Certamen c;
         s32 vita;

    (vacuum)contextus;
    CREDO_GRADUS("duobus plus vitae; abeunte pars eadem manet");
    _incipere(&c, I);
    vita = c.g.vita_summa;
    gigas_socium_ponere(&c.g, &c.p, &c.m, &c.gm, VERUM);
    CREDO_AEQUALIS_I32 (c.p.athletarum, II);
    CREDO_VERUM (c.g.vita == c.g.vita_summa && c.g.vita > vita);
    gigas_socium_ponere(&c.g, &c.p, &c.m, &c.gm, FALSUM);
    CREDO_AEQUALIS_S32 (c.g.vita, vita);

    CREDO_GRADUS("stans iuxta iacentem eum levat");
    _incipere(&c, II);
    c.p.athletae[I].actus  = PUGNA_IACET;
    c.p.athletae[I].vita   = ZEPHYRUM;
    c.p.athletae[I].x      = c.p.athletae[ZEPHYRUM].x + 1.0f;
    c.p.athletae[I].z      = c.p.athletae[ZEPHYRUM].z;
    (vacuum)_gradus(&c, FALSUM, 100, GIGAS_EVENTUS_SURGIT);
    CREDO_VERUM (c.p.athletae[I].actus != PUGNA_IACET);
    CREDO_VERUM (c.p.athletae[I].vita > ZEPHYRUM);

    CREDO_GRADUS("ambo iacent: pugna perdita");
    c.p.athletae[ZEPHYRUM].actus  = PUGNA_IACET;
    c.p.athletae[I].actus         = PUGNA_IACET;
    (vacuum)_gradus(&c, FALSUM, I, GIGAS_EVENTUS_SURGIT);
    CREDO_VERUM (c.p.exitus == PUGNA_PERDITA);
}

/* clivus: altitudo x / 2; ad x > 20 solum deest */
interior b32
_clivi_solum (
    vacuum* contextus,
       f32  x,
       f32  z,
       f32* y)
{
    (vacuum)contextus;
    (vacuum)z;
    si (x > 20.0f)
    {
        redde FALSUM;
    }
    *y = x * 0.5f;
    redde VERUM;
}

interior b32
_clivi_movere (
    vacuum* contextus,
       b32  athleta,
       f32* x,
       f32* y,
       f32* z,
       f32  radius,
       f32  altitudo,
       f32  motus_x,
       f32  motus_y,
       f32  motus_z)
{
    (vacuum)athleta;
    (vacuum)radius;
    (vacuum)altitudo;
    (vacuum)motus_y;
    si (*x + motus_x <= 20.0f)
    {
        *x += motus_x;
    }
    *z += motus_z;
    redde _clivi_solum(contextus, *x, *z, y);
}

interior vacuum
_sectio_terra (
    CredoContextus* contextus)
{
         Certamen  c;
       PugnaTerra  terra;
    PugnaVoluntas  v[PUGNA_ATHLETAE];
     PugnaAthleta* a = &c.p.athletae[ZEPHYRUM];
              i32  k;
              i32  saxa = ZEPHYRUM;

    (vacuum)contextus;
    memset(v, ZEPHYRUM, magnitudo(v));
    terra.contextus  = NIHIL;
    terra.movere     = _clivi_movere;
    terra.solum      = _clivi_solum;
    c.m              = pugna_mores_ordinarii();
    c.gm             = gigas_mores_ordinarii();
    pugna_in_terra_incipere(&c.p, &c.m, &terra, I, VII);
    a->x      = -40.0f;
    a->y      = -20.0f;
    a->solum  = -20.0f;
    CREDO_GRADUS("in clivo: dormit donec quis prope venit");
    CREDO_VERUM (gigas_ponere(&c.g, &c.p, &c.m, &c.gm, 8.0f, 0.0f,
        -1.0f, 0.0f));
    c.g.visus        = 12.0f;
    c.g.visus_finis  = 30.0f;
    CREDO_VERUM (_corpus(&c)->y == 4.0f);
    per (k = ZEPHYRUM; k < 300; k++)
    {
        pugna_gradi(&c.p, &c.m, v, PUGNA_DT);
        gigas_curare(&c.g, &c.p, &c.m, &c.gm, PUGNA_DT);
    }
    CREDO_VERUM (c.g.actus == GIGAS_DORMIT);

    CREDO_GRADUS("ambulans et iaciens clivum sequitur");
    a->x      = -2.0f;
    a->y      = -1.0f;
    a->solum  = -1.0f;
    per (k = ZEPHYRUM; k < 1200; k++)
    {
        constans PugnaCreatura* b = _corpus(&c);
                           i32  j;

        a->vita   = c.m.vita;
        a->actus  = PUGNA_LIBER;
        pugna_gradi(&c.p, &c.m, v, PUGNA_DT);
        gigas_curare(&c.g, &c.p, &c.m, &c.gm, PUGNA_DT);
        CREDO_VERUM (fabs((f64)(b->y - b->x * 0.5f)) < 0.01);
        per (j = ZEPHYRUM; j < c.g.eventuum; j++)
        {
            constans GigasEventus* e = &c.g.eventus[j];

            si (e->genus == GIGAS_EVENTUS_FRANGITUR)
            {
                saxa++;
                CREDO_VERUM (fabs((f64)(e->y - e->x * 0.5f)) < 0.01);
            }
        }
    }
    CREDO_VERUM (saxa > ZEPHYRUM && _corpus(&c)->x < 7.0f);
    CREDO_VERUM (c.p.exitus == PUGNA_PUGNATUR);

    CREDO_GRADUS("relictus redormit; sublatus locum reddit");
    c.g.actus  = GIGAS_AMBULAT;
    a->x       = -60.0f;
    pugna_gradi(&c.p, &c.m, v, PUGNA_DT);
    gigas_curare(&c.g, &c.p, &c.m, &c.gm, PUGNA_DT);
    CREDO_VERUM (c.g.actus == GIGAS_DORMIT);
    gigas_tollere(&c.g, &c.p);
    CREDO_AEQUALIS_I32 (pugna_vivae(&c.p), ZEPHYRUM);
    CREDO_FALSUM (c.g.adest);
}

interior vacuum
_sectio_cursus (
    CredoContextus* contextus)
{
         Certamen c;
              i32 signaturae[II];
              i32 k;
              i32 n;
    PugnaVoluntas v[PUGNA_ATHLETAE];

    (vacuum)contextus;
    CREDO_GRADUS("pugna tota: finem habet, et bis eundem");
    per (n = ZEPHYRUM; n < II; n++)
    {
        _incipere(&c, II);
        per (k = ZEPHYRUM; k < 12000 && c.p.exitus == PUGNA_PUGNATUR;
            k++)
        {
            v[ZEPHYRUM]  = gigas_automaton(&c.g, &c.p, &c.gm, ZEPHYRUM);
            v[I]         = gigas_automaton(&c.g, &c.p, &c.gm, I);
            gigas_gradi(&c.g, &c.p, &c.m, &c.gm, v, PUGNA_DT);
        }
        signaturae[n] = gigas_signatura(&c.g) ^ pugna_signatura(&c.p);
    }
    CREDO_VERUM (c.p.exitus != PUGNA_PUGNATUR);
    CREDO_AEQUALIS_I32 (signaturae[ZEPHYRUM], signaturae[I]);
}

/* maior: spatia et morae crescunt, vita et unda non */
interior vacuum
_sectio_moles (
    CredoContextus* contextus)
{
      Certamen c;
    GigasMores minor = gigas_mores_ordinarii();
    GigasMores maior;

    (vacuum)contextus;
    CREDO_GRADUS("moles una nihil mutat");
    gigas_mores_augere(&minor, 1.0f, &maior);
    CREDO_AEQUALIS_S32((s32)memcmp(&minor, &maior, magnitudo(minor)),
        ZEPHYRUM);

    CREDO_GRADUS("bis maior");
    gigas_mores_augere(&minor, 2.0f, &maior);
    CREDO_F32_PROXIMUS(maior.altitudo, 2.0f * minor.altitudo, 0.001f);
    CREDO_F32_PROXIMUS(maior.verrendi_radius,
        2.0f * minor.verrendi_radius, 0.001f);
    CREDO_VERUM(maior.verrendi_admonitio > minor.verrendi_admonitio);
    CREDO_AEQUALIS_S32(maior.vita, minor.vita);
    CREDO_F32_PROXIMUS(maior.undae_altitudo, minor.undae_altitudo,
        0.0001f);

    CREDO_GRADUS("verrens longius attingit, nec ultra circulum suum");
    _parare(&c, GIGAS_VERRIT, 0.3f, minor.verrendi_radius + 1.0f);
    c.gm = maior;
    (vacuum)_gradus(&c, FALSUM, XL, GIGAS_EVENTUS_VERRIT);
    CREDO_VERUM(c.p.athletae[ZEPHYRUM].vita < c.m.vita);
    _parare(&c, GIGAS_VERRIT, 0.3f, maior.verrendi_radius + 0.5f);
    c.gm = maior;
    (vacuum)_gradus(&c, FALSUM, XL, GIGAS_EVENTUS_VERRIT);
    CREDO_AEQUALIS_S32(c.p.athletae[ZEPHYRUM].vita, c.m.vita);
}

interior vacuum
_sectio_constitutio (
    CredoContextus* c)
{
          Constitutio* tabula = constitutio_creare(c->piscina);
    ConstitutioAuctor  auctor;
     ConstitutioCausa  causa;
           GigasMores  m      = gigas_mores_ordinarii();

    CREDO_GRADUS("mores in tabula communi");
    causa.textus[ZEPHYRUM] = '\0';
    si (!gigas_mores_instituere(tabula, &m, &causa))
    {
        imprimere("  causa: %s\n", causa.textus);
        CREDO_VERUM (FALSUM);
        constitutio_destruere(tabula);
        redde;
    }
    memset(&auctor, ZEPHYRUM, magnitudo(auctor));
    auctor.auctor = chorda_ex_literis("probatio", c->piscina);
    CREDO_VERUM (constitutio_ponere(tabula, CONSTITUTIO_MANUS, &auctor,
        "gigas.altitudo", constitutio_valor_fractus(6.0), &causa));
    (vacuum)constitutio_ligata_scribere(tabula, FALSUM);
    CREDO_VERUM (m.altitudo == 6.0f);
    constitutio_destruere(tabula);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "iactum", _sectio_iactus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "undam", _sectio_unda, NIHIL, NIHIL, NIHIL, NIHIL },
    { "verrere", _sectio_verrere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vitam", _sectio_vita, NIHIL, NIHIL, NIHIL, NIHIL },
    { "duos", _sectio_duo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "terram", _sectio_terra, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cursum", _sectio_cursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "molem", _sectio_moles, NIHIL, NIHIL, NIHIL, NIHIL },
    { "constitutio", _sectio_constitutio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("gigas", SECTIONES);
}
