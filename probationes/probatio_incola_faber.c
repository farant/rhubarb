/* probatio_incola_faber.c - faber ferrarius vici: inter fornacem et
 * incudem laborat, malleus ferrum tangit, pedes haerent; vide
 * incola_faber.h */

#include "latina.h"
#include "credo.h"
#include "ambulator_sermones.h"
#include "incola_faber.h"
#include "incola_motus.h"
#include "incola_vita.h"
#include "incola_vita_pictura.h"
#include "piscina.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define INCOLARUM   XX
#define STATIONUM   XX
#define DT          (1.0f / 30.0f)
#define QUADRUM     L          /* ms */

/* oppidum_munia_statua.c: incudis summum, et quantum medium eius a
 * pedibus stantis absit (munia.c) */
#define INCUS_SUMMA   0.85f
#define INCUS_ANTE    0.811f

/* vicus fictus cum ferraria in locis duabus ianuarum */
interior b32
_ferrariam_addere (
     Piscina* piscina,
    VitaRete* rete)
{
    VitaStatio* s;

    si (!incola_vitae_exemplar(piscina, rete))
    {
        redde FALSUM;
    }
    s = (VitaStatio*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(rete->stationum + II) * magnitudo(VitaStatio),
        IV);
    si (!s)
    {
        redde FALSUM;
    }
    memcpy(s, rete->stationes, (size_t)rete->stationum
        * magnitudo(VitaStatio));
    s[rete->stationum]           = s[XVI];
    s[rete->stationum].genus     = VITA_STATIO_IANUA;
    s[rete->stationum].x         = -9.5f;
    s[rete->stationum].opus      = VITA_OPUS_CALEFACIT;
    s[rete->stationum + 1]       = s[rete->stationum];
    s[rete->stationum + 1].x     = -11.0f;
    s[rete->stationum + 1].opus  = VITA_OPUS_TUNDIT;
    rete->stationes   = s;
    rete->stationum  += II;
    redde VERUM;
}

interior vacuum
_sectio_vita (
    CredoContextus* c)
{
      VitaRete  rete;
      VitaRete  sine;
    IncolaVita* v;
    IncolaVita* w;
           i32  calefacit  = ZEPHYRUM;
           i32  tundit     = ZEPHYRUM;
           i32  ambulat    = ZEPHYRUM;
           i32  alibi      = ZEPHYRUM;
           i32  mali       = ZEPHYRUM;
           i32  alii       = ZEPHYRUM;
           s32  q;
           s32  k;

    CREDO_NECESSE(_ferrariam_addere(c->piscina, &rete));
    CREDO_NECESSE(incola_vitae_exemplar(c->piscina, &sine));
    v  = incola_vitam_creare(c->piscina, &rete, III, INCOLARUM);
    w  = incola_vitam_creare(c->piscina, &sine, III, INCOLARUM);
    CREDO_NECESSE(v != NIHIL && w != NIHIL);
    CREDO_GRADUS("faber accedit, ceteri iidem; sine ferraria nullus");
    CREDO_AEQUALIS_S32(w->incolarum, INCOLARUM);
    CREDO_AEQUALIS_S32(v->incolarum, INCOLARUM + I);
    CREDO_AEQUALIS_S32(v->incolae[INCOLARUM].munus, VITA_MUNUS_FABER);
    per (k = 0; k < INCOLARUM; k++)
    {
        alii += v->incolae[k].praescriptum.semen
            != w->incolae[k].praescriptum.semen || v->incolae[k].munus
            == VITA_MUNUS_FABER ? (i32)I : (i32)ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(alii, ZEPHYRUM);
    per (q = 0; q < 36000; q++)
    {
        constans VitaIncola* a = &v->incolae[INCOLARUM];

        incola_vitam_agere(v, DT, NIHIL);
        per (k = 0; k < INCOLARUM; k++)
        {
            /* fabri cyclos nemo alius habet */
            mali += v->incolae[k].cyclus >= VITA_CYCLUS_CALEFACIT;
        }
        si (a->status == VITA_OPERATUR)
        {
            s32 opus = v->rete.stationes[a->statio].opus;

            calefacit  += a->cyclus == VITA_CYCLUS_CALEFACIT;
            tundit     += a->cyclus == VITA_CYCLUS_TUNDIT;
            mali       += opus != (a->cyclus == VITA_CYCLUS_TUNDIT
                ? VITA_OPUS_TUNDIT : VITA_OPUS_CALEFACIT);
        }
        alioquin
        {
            ambulat  += a->status == VITA_AMBULAT;
            alibi    += a->status == VITA_STAT;
        }
    }
    imprimere("  calefacit %u, tundit %u, ambulat %u, stat %u\n",
        (insignatus integer)calefacit, (insignatus integer)tundit,
        (insignatus integer)ambulat, (insignatus integer)alibi);
    CREDO_GRADUS("plerumque laborat, interdum ambulatum it");
    CREDO_VERUM(calefacit > M && tundit > calefacit);
    CREDO_VERUM(calefacit + tundit > 18000);
    CREDO_VERUM(ambulat > C && alibi > C);
    CREDO_AEQUALIS_I32(mali, ZEPHYRUM);
}

/* heros_salamandra.c: facies mallei 0.60 supra manum, 0.265 retro */
interior StereometriaVector
_facies_mallei (
    constans StereometriaMatrix* m,
                            f32  scala)
{
    redde stereometria_punctum_transformare(m[HEROIS_BACULUM],
        stereometria_vector(0.0f, 0.60f * scala, -0.265f * scala),
        NIHIL);
}

/* medium soleae, 0.845 a manu secundum forcipem */
interior StereometriaVector
_solea (
    constans StereometriaMatrix* m,
                            f32  scala)
{
    redde stereometria_punctum_transformare(m[HEROIS_RUTABULUM],
        stereometria_scalare(stereometria_normalizare(
            stereometria_vector(HEROIS_RUTABULI_DIRECTIO)), 0.845f
            * scala), NIHIL);
}

interior vacuum
_sectio_figura (
    CredoContextus* c)
{
    StereometriaMatrix  m[HEROIS_ARTICULI];
           IncolaFaber  f;
         HerosMensurae  mensurae;
                Statua* s;
            VitaIncola  a;
                   f32  labes   = 0.0f;
                   f32  z       = 0.0f;
                   f32  t;
                   i32  k;

    memset(&f, ZEPHYRUM, magnitudo(f));
    memset(&a, ZEPHYRUM, magnitudo(a));
    s = incola_fabrum_struere(c->piscina);
    CREDO_NECESSE(s != NIHIL);
    incola_fabrum_parare(&f, s);
    CREDO_NECESSE(f.statua == s);
    imprimere("  vertices %u, triangula %u, texturae %u, %lux%lu,"
        " celeritas %.2f, radius %.2f\n", (insignatus integer)s->verticum,
        (insignatus integer)(s->indicum / III),
        (insignatus integer)s->texturarum,
        (insignatus longus)s->texturae[ZEPHYRUM].latitudo,
        (insignatus longus)s->texturae[ZEPHYRUM].altitudo,
        (duplex)f.celeritas, (duplex)s->radius);
    CREDO_VERUM(f.celeritas > 0.5f && f.celeritas < 4.0f);

    heros_mensurae(&mensurae);
    CREDO_GRADUS("malleus et solea in incude conveniunt");
    incola_raedarius(&a.praescriptum);
    a.cyclus  = VITA_CYCLUS_TUNDIT;
    a.mixtio  = 1.0f;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        StereometriaVector p;
        StereometriaVector q;

        a.tempus = 1.52f + 0.9f * (f32)k;
        incola_fabrum_ponere(&f, &a, m);
        p = _facies_mallei(m, mensurae.scala);
        q = _solea(m, mensurae.scala);
        imprimere("  malleus %.3f %.3f %.3f, solea %.3f %.3f %.3f\n",
            (duplex)p.x, (duplex)p.y, (duplex)p.z, (duplex)q.x,
            (duplex)q.y, (duplex)q.z);
        CREDO_VERUM(fabs((f64)(p.y - INCUS_SUMMA - 0.035f)) < 0.03);
        CREDO_VERUM(fabs((f64)(q.y - INCUS_SUMMA - 0.020f)) < 0.03);
        CREDO_VERUM(fabs((f64)(p.z - INCUS_ANTE)) < 0.07);
        CREDO_VERUM(fabs((f64)(q.z - INCUS_ANTE)) < 0.07);
        CREDO_VERUM(fabs((f64)(p.x - q.x)) < 0.07);
    }

    CREDO_GRADUS("solea inter carbones est");
    a.cyclus = VITA_CYCLUS_CALEFACIT;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        StereometriaVector q;

        a.tempus = 1.2f + 0.8f * (f32)k;
        incola_fabrum_ponere(&f, &a, m);
        q = _solea(m, mensurae.scala);
        imprimere("  solea %.3f %.3f %.3f\n", (duplex)q.x, (duplex)q.y,
            (duplex)q.z);
        CREDO_VERUM(q.y > 0.91f && q.y < 1.05f);
        CREDO_VERUM(q.z > 0.66f && q.z < 0.94f);
    }

    CREDO_GRADUS("ambulantis pes in terra haeret");
    a.cyclus = INCOLAE_CYCLUS_GRESSUS;
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 x;
        f32 celeritas = incola_motus_celeritas(&a.praescriptum);

        /* tempus vitae: via per celeritatem; hic via ipsa */
        t         = 0.10f + 0.03f * (f32)k;
        a.tempus  = t * f.celeritas / celeritas;
        incola_fabrum_ponere(&f, &a, m);
        x = m[HEROIS_PES_SINISTER].e[XIV]
            + a.tempus * celeritas;
        labes  = k && fabs((f64)(x - z)) > (f64)labes
            ? (f32)fabs((f64)(x - z)) : labes;
        z      = k ? z : x;
    }
    imprimere("  labes %.3f\n", (duplex)labes);
    CREDO_VERUM(labes < 0.05f);
}

/* bis structus (etiam in opifice) idem est: nihil ex memoria prioris
 * pendet */
interior vacuum
_sectio_eadem (
    CredoContextus* c)
{
    constans Statua* a = incola_fabrum_struere(c->piscina);
    constans Statua* b = incola_fabrum_struere(c->piscina);
                i32  cyclorum  = ZEPHYRUM;
                i32  pixela    = ZEPHYRUM;
                i32  k;
                i32  j;

    CREDO_NECESSE(a != NIHIL && b != NIHIL);
    CREDO_AEQUALIS_I32(a->verticum, b->verticum);
    CREDO_AEQUALIS_I32(a->indicum, b->indicum);
    CREDO_VERUM(a->radius == b->radius);
    CREDO_VERUM(memcmp(a->positiones, b->positiones, (size_t)a->verticum
        * III * magnitudo(f32)) == ZEPHYRUM);
    CREDO_VERUM(memcmp(a->normales, b->normales, (size_t)a->verticum
        * III * magnitudo(f32)) == ZEPHYRUM);
    CREDO_VERUM(memcmp(a->indices, b->indices, (size_t)a->indicum
        * magnitudo(i32)) == ZEPHYRUM);
    per (k = ZEPHYRUM; k < (i32)a->texturae[ZEPHYRUM].latitudo
        * (i32)a->texturae[ZEPHYRUM].altitudo * IV; k++)
    {
        pixela += a->texturae[ZEPHYRUM].pixela[k]
            != b->texturae[ZEPHYRUM].pixela[k];
    }
    CREDO_AEQUALIS_I32(pixela, ZEPHYRUM);
    per (k = ZEPHYRUM; k < a->cyclorum; k++)
    {
        per (j = ZEPHYRUM; j < a->cycli[k].canalium; j++)
        {
            constans StatuaCanalis* p = &a->cycli[k].canales[j];
            constans StatuaCanalis* q = &b->cycli[k].canales[j];

            cyclorum += p->clavium != q->clavium
                || memcmp(p->valores, q->valores, (size_t)p->clavium
                    * (p->proprietas == STATUA_ROTATIO ? IV : III)
                    * magnitudo(f32)) != ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_I32(cyclorum, ZEPHYRUM);
}

interior vacuum
_sectio_pictura (
    CredoContextus* c)
{
                Piscina* p;
             IncolaVita* v;
      IncolaVitaPictura* q;
          StatuaLocatae* index;
  constans StatuaLocata* l;
               VitaRete  rete;
                    i32  n      = ZEPHYRUM;
                    i32  fabri  = ZEPHYRUM;
                    i32  k;

    CREDO_NECESSE(_ferrariam_addere(c->piscina, &rete));
    v = incola_vitam_creare(c->piscina, &rete, III, II);
    CREDO_NECESSE(v != NIHIL);
    p = piscina_generare_dynamicum("faber pictus", M * M);
    CREDO_NECESSE(p != NIHIL);
    q      = incola_vitae_picturam_creare(p, v);
    index  = statua_locatae_creare(p, C);
    CREDO_NECESSE(q != NIHIL && index != NIHIL);
    incola_vitam_locare(q, index, v->incolae[II].x, v->incolae[II].z
        + 5.0f);
    l = statua_locatae_omnes(index, &n);
    per (k = ZEPHYRUM; k < n; k++)
    {
        si (l[k].statua == q->faber.statua)
        {
            fabri++;
            CREDO_VERUM(fabs((f64)(l[k].locatio.e[XII]
                - v->incolae[II].x)) < 0.001);
        }
    }
    CREDO_AEQUALIS_I32(fabri, I);
    piscina_destruere(p);
}

/* spectator iuxta fabrum stat: Cambrice loquitur, et solus */
interior vacuum
_sectio_lingua (
    CredoContextus* c)
{
    AmbulatorSermones* a =
        (AmbulatorSermones*)piscina_allocare_ordinatum(c->piscina,
        magnitudo(AmbulatorSermones), VIII);
             VitaRete  rete;
           IncolaVita* v;
             Eruditio  e;
        VitaSpectator  spectator;
                  i32  locutus  = ZEPHYRUM;
                  i32  mali     = ZEPHYRUM;
                  i32  t;
                  i32  j;
                  s32  k;

    CREDO_NECESSE(a && _ferrariam_addere(c->piscina, &rete));
    v = incola_vitam_creare(c->piscina, &rete, III, INCOLARUM);
    CREDO_NECESSE(v != NIHIL);
    CREDO_NECESSE(ambulator_sermones_parare(a, v, III, NIHIL, NIHIL,
        c->piscina));
    per (k = 0; k < v->incolarum; k++)
    {
        mali += (a->vicani[k].lingua == LINGUA_CAMBRICA)
            != (k == INCOLARUM);
    }
    CREDO_AEQUALIS_I32(mali, ZEPHYRUM);
    eruditio_incipere(&e);
    spectator.adest = VERUM;
    per (t = ZEPHYRUM; t < 6000; t++)
    {
        constans VitaIncola* i = &v->incolae[INCOLARUM];

        spectator.x  = i->x + 1.5f;
        spectator.y  = i->y;
        spectator.z  = i->z;
        incola_vitam_agere(v, 0.05f, &spectator);
        (vacuum)ambulator_sermones_gradui(a, v, NIHIL, spectator.x,
            spectator.y, spectator.z, &e, SERMO_TEMPUS_DIES, FALSUM,
            QUADRUM);
        per (k = 0; k < (s32)a->sermo.linguarum; k++)
        {
            SermoLinguae* l = &a->sermo.linguae[k];

            per (j = ZEPHYRUM; j < SERMO_VOCES; j++)
            {
                SermoVox* x = &l->voces[j];

                si (x->bulla.componenda)
                {
                    (vacuum)sermo_bullam_componere(&x->bulla,
                        l->dicta.verba, l->dicta.verborum, 1280, 720);
                }
                si (x->bulla.patet && l->lingua == LINGUA_CAMBRICA)
                {
                    locutus++;
                    mali += x->quis != INCOLARUM;
                }
            }
        }
    }
    CREDO_GRADUS("faber loquitur, lingua Cambrica eius solius est");
    CREDO_VERUM(locutus > C);
    CREDO_AEQUALIS_I32(mali, ZEPHYRUM);
    ambulator_sermones_claudere(a);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "vita", _sectio_vita, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lingua", _sectio_lingua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "figura", _sectio_figura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "eadem", _sectio_eadem, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pictura", _sectio_pictura, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("incola_faber", SECTIONES);
}
