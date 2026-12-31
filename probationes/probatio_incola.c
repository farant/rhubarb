/* probatio_incola.c - incolae ex praescripto (incola.h) et motus
 * eorum communes (incola_motus.h) */

#include "latina.h"
#include "piscina.h"
#include "stereometria.h"
#include "statua.h"
#include "incola.h"
#include "incola_motus.h"
#include "credo.h"
#include <math.h>
#include <string.h>

#define EXEMPLA_PROPRIA  IX
#define EXEMPLA          (EXEMPLA_PROPRIA + INCOLAE_OPPIDANI)

interior vacuum
_exemplum (
    IncolaePraescriptum* p,
                    i32  k)
{
    commutatio (k)
    {
        casus ZEPHYRUM:  incola_ordinarius(p);          redde;
        casus I:         incola_agricola(p);            redde;
        casus II:        incola_subuculatus(p);         redde;
        casus III:       incola_olitrix(p);             redde;
        casus IV:        incola_corvus(p, FALSUM);      redde;
        casus V:         incola_corvus(p, VERUM);       redde;
        casus VI:        incola_scriba(p);              redde;
        casus VII:       incola_vidua(p);               redde;
        casus VIII:      incola_sarcinatrix(p);         redde;
        ordinarius:
            (vacuum)incola_oppidanus(p, k - EXEMPLA_PROPRIA);
            redde;
    }
}

interior vacuum
_statuam_probare (
          CredoContextus* c,
    constans IncolaePraescriptum* p)
{
    Statua* s = incola_struere(p, c->piscina);
       f32  imum;
       i32  k;

    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_I32(s->nodorum, (i32)INCOLAE_ARTICULI);
    CREDO_AEQUALIS_I32(s->texturarum, I);
    CREDO_VERUM(s->indicum > ZEPHYRUM && s->indicum % III == ZEPHYRUM);
    CREDO_AEQUALIS_I32(s->cyclorum, ZEPHYRUM);
    CREDO_VERUM(s->radius > 0.0f);
    imum = 0.0f;
    per (k = ZEPHYRUM; k < s->verticum * II; k++)
    {
        si (!(s->coordinatae[k] >= -0.001f && s->coordinatae[k]
            <= 1.001f))
        {
            imum = 1.0f;
        }
    }
    CREDO_VERUM(imum == 0.0f);
}

interior vacuum
_sectio_exempla (
    CredoContextus* c)
{
    IncolaePraescriptum p;
                    i32 k;

    CREDO_GRADUS("omnia praescripta struuntur");
    per (k = ZEPHYRUM; k < EXEMPLA; k++)
    {
        _exemplum(&p, k);
        _statuam_probare(c, &p);
    }
    incola_diarius(&p);
    _statuam_probare(c, &p);
    incola_raedarius(&p);
    _statuam_probare(c, &p);

    CREDO_GRADUS("vestis eadem utrique generi convenit");
    per (k = VI; k < VIII; k++)
    {
        _exemplum(&p, k);
        p.genus = INCOLAE_GENUS_MELES;
        _statuam_probare(c, &p);
    }

    CREDO_GRADUS("tituli intra fines soli");
    CREDO_NON_NIHIL(incola_articuli_titulus(ZEPHYRUM));
    CREDO_NIHIL(incola_articuli_titulus((i32)INCOLAE_ARTICULI));
    CREDO_NIHIL(incola_oppidanus(&p, INCOLAE_OPPIDANI));
}

interior vacuum
_sectio_constantia (
    CredoContextus* c)
{
    IncolaePraescriptum  p;
                 Statua* a;
                 Statua* b;

    CREDO_GRADUS("idem praescriptum eandem statuam dat");
    incola_raedarius(&p);
    a = incola_struere(&p, c->piscina);
    b = incola_struere(&p, c->piscina);
    CREDO_NECESSE(a != NIHIL && b != NIHIL);
    CREDO_AEQUALIS_I32(a->verticum, b->verticum);
    CREDO_AEQUALIS_I32(a->indicum, b->indicum);
    CREDO_VERUM(memcmp(a->positiones, b->positiones, (memoriae_index)(
        a->verticum * III) * magnitudo(f32)) == ZEPHYRUM);
}

/* cycli clausi: positura finis eadem ac initii */
interior vacuum
_cyclos_probare (
          CredoContextus* c,
         constans Statua* s)
{
    StereometriaMatrix prima[INCOLAE_ARTICULI];
    StereometriaMatrix ultima[INCOLAE_ARTICULI];
                   i32 cyclus;
                   i32 n;
                   i32 k;

    (vacuum)c;
    per (cyclus = ZEPHYRUM; cyclus < (i32)INCOLAE_CYCLI; cyclus++)
    {
        f32 maxima  = 0.0f;
        f32 t       = s->cycli[cyclus].duratio;

        CREDO_VERUM(t > 0.0f);
        statua_positura(s, (s32)cyclus, 0.0f, prima);
        statua_positura(s, (s32)cyclus, t * 0.99999f, ultima);
        per (n = ZEPHYRUM; n < (i32)INCOLAE_ARTICULI; n++)
        {
            per (k = ZEPHYRUM; k < XVI; k++)
            {
                f32 d = (f32)fabs((f64)(prima[n].e[k]
                    - ultima[n].e[k]));

                si (!(d <= maxima))
                {
                    maxima = d;
                }
            }
        }
        CREDO_VERUM(maxima < 0.01f);
    }
}

/* dum pes stat, retro it quantum persona procedit. Margines partis
 * stantis omittuntur: ibi clavis pedem iam levat */
interior vacuum
_gressum_probare (
                 CredoContextus* c,
                constans Statua* s,
   constans IncolaePraescriptum* p)
{
    StereometriaMatrix m[INCOLAE_ARTICULI];
    StereometriaMatrix r[INCOLAE_ARTICULI];
                   f32 duratio
                       = s->cycli[INCOLAE_CYCLUS_GRESSUS].duratio;
                   f32 dt      = 0.02f * duratio;
                   f32 via     = incola_motus_celeritas(p) * dt;
                   f32 lapsus  = 0.0f;
                   f32 altum   = 0.0f;
                   i32 k;
                   i32 l;

    (vacuum)c;
    CREDO_VERUM(via > 0.0f);
    per (l = ZEPHYRUM; l < II; l++)
    {
        per (k = ZEPHYRUM; k < XIX; k++)
        {
            i32 n = (i32)INCOLAE_PES_SINISTER + l;
            f32 t = duratio * (0.05f + 0.02f * (f32)k + 0.5f * (f32)l);
            f32 d;

            statua_positura(s, (s32)INCOLAE_CYCLUS_GRESSUS, t, m);
            statua_positura(s, (s32)INCOLAE_CYCLUS_GRESSUS, t + dt, r);
            d       = (f32)fabs((f64)(m[n].e[XIV] - r[n].e[XIV] - via));
            lapsus  = d <= lapsus ? lapsus : d;
            d       = (f32)fabs((f64)(m[n].e[XIII] - r[n].e[XIII]));
            altum   = d <= altum ? altum : d;
        }
    }
    CREDO_VERUM(lapsus < via * 0.10f);
    CREDO_VERUM(altum < 0.004f);
}

/* cuspis umbellae in terra manet dum persona praeterit */
interior vacuum
_sectio_umbella (
    CredoContextus* c)
{
    IncolaePraescriptum  p;
     StereometriaMatrix  m[INCOLAE_ARTICULI];
        IncolaeMensurae  mensurae;
                 Statua* s;
                    f32  duratio;
                    f32  via;
                    f32  prior   = 0.0f;
                    f32  lapsus  = 0.0f;
                    f32  altum   = 0.0f;
                    i32  k;

    incola_vidua(&p);
    incola_mensurae(&p, &mensurae);
    s = incola_struere(&p, c->piscina);
    CREDO_NECESSE(s != NIHIL);
    CREDO_NECESSE(incola_motus_addere(s, &p, c->piscina));
    duratio  = s->cycli[INCOLAE_CYCLUS_GRESSUS].duratio;
    via      = incola_motus_celeritas(&p) * 0.02f * duratio;
    per (k = ZEPHYRUM; k < XX; k++)
    {
        StereometriaVector cuspis;

        statua_positura(s, (s32)INCOLAE_CYCLUS_GRESSUS, duratio * (0.55f
            + 0.02f * (f32)k), m);
        cuspis = stereometria_punctum_transformare(
            m[INCOLAE_MANUS_SINISTRA], stereometria_vector(0.0f, -0.95f
                * mensurae.scala, 0.03f * mensurae.scala), NIHIL);
        altum = (f32)fabs((f64)cuspis.y) > altum
            ? (f32)fabs((f64)cuspis.y) : altum;
        si (k)
        {
            f32 d = (f32)fabs((f64)(prior - cuspis.z - via));

            lapsus = d <= lapsus ? lapsus : d;
        }
        prior = cuspis.z;
    }
    CREDO_GRADUS("cuspis terram tangit nec labitur");
    CREDO_VERUM(altum < 0.02f);
    CREDO_VERUM(lapsus < via * 0.15f);
}

/* bucina ad os venit; aliter in manu non apparet */
interior vacuum
_sectio_bucina (
    CredoContextus* c)
{
    IncolaePraescriptum  p;
     StereometriaMatrix  m[INCOLAE_ARTICULI];
        IncolaeMensurae  mensurae;
     StereometriaVector  a;
     StereometriaVector  b;
                 Statua* s;

    incola_raedarius(&p);
    incola_mensurae(&p, &mensurae);
    s = incola_struere(&p, c->piscina);
    CREDO_NECESSE(s != NIHIL);
    CREDO_NECESSE(incola_motus_addere(s, &p, c->piscina));

    CREDO_GRADUS("cyclus quartus");
    CREDO_AEQUALIS_I32(s->cyclorum, (i32)INCOLAE_CYCLUS_BUCINA + I);

    CREDO_GRADUS("in gressu a tergo sola");
    statua_positura(s, (s32)INCOLAE_CYCLUS_GRESSUS, 0.2f, m);
    CREDO_VERUM(m[INCOLAE_MANUS_DEXTRA].e[ZEPHYRUM] == 0.0f);

    CREDO_GRADUS("dum canit, summum bucinae ad os est");
    statua_positura(s, (s32)INCOLAE_CYCLUS_BUCINA, 3.0f, m);
    CREDO_VERUM(m[INCOLAE_SACCUS].e[ZEPHYRUM] == 0.0f);
    a = stereometria_punctum_transformare(m[INCOLAE_MANUS_DEXTRA],
        stereometria_vector(0.0f, 0.0f, -INCOLAE_BUCINAE_PREHENSIO
            * mensurae.scala), NIHIL);
    /* caput ad collum vertitur: 2.24 */
    b = stereometria_punctum_transformare(m[INCOLAE_CAPUT],
        stereometria_vector(0.0f, (mensurae.os.y - 2.24f)
            * mensurae.scala, mensurae.os.z * mensurae.scala), NIHIL);
    CREDO_VERUM(stereometria_longitudo(stereometria_subtrahere(a, b))
        < 0.03f);
}

interior vacuum
_sectio_motus (
    CredoContextus* c)
{
    IncolaePraescriptum  p;
                 Statua* s;
                    i32  k;

    CREDO_GRADUS("cycli tres, clausi; pes stans non labitur");
    per (k = ZEPHYRUM; k < EXEMPLA_PROPRIA; k++)
    {
        _exemplum(&p, k);
        s = incola_struere(&p, c->piscina);
        CREDO_NECESSE(s != NIHIL);
        CREDO_NECESSE(incola_motus_addere(s, &p, c->piscina));
        CREDO_AEQUALIS_I32(s->cyclorum, (i32)INCOLAE_CYCLI);
        _cyclos_probare(c, s);
        _gressum_probare(c, s, &p);
    }
}

/* manus res mundi tangunt, sive magnus sive parvus incola est; pes in
 * gressu onusto terram tenet */
interior vacuum
_sectio_opera (
    CredoContextus* c)
{
    i32 k;

    CREDO_GRADUS("cycli operum; bis addi non possunt");
    per (k = ZEPHYRUM; k < EXEMPLA_PROPRIA; k++)
    {
        IncolaePraescriptum  p;
         StereometriaMatrix  m[INCOLAE_ARTICULI];
          constans      f32* a = m[INCOLAE_MANUS_SINISTRA].e;
          constans      f32* b = m[INCOLAE_MANUS_DEXTRA].e;
                     Statua* s;
                        f32  summum  = 0.0f;
                        f32  imum    = 9.0f;
                        i32  j;

        _exemplum(&p, k);
        s = incola_struere(&p, c->piscina);
        CREDO_NECESSE(s != NIHIL);
        CREDO_VERUM(!incola_opera_addere(s, &p, c->piscina));
        CREDO_NECESSE(incola_motus_addere(s, &p, c->piscina));
        CREDO_NECESSE(incola_opera_addere(s, &p, c->piscina));
        CREDO_VERUM(!incola_opera_addere(s, &p, c->piscina));
        CREDO_AEQUALIS_I32(s->cyclorum, (i32)INCOLAE_CYCLUS_OPUS_PRIMUM
            + (i32)INCOLAE_OPERUM);
        _cyclos_probare(c, s);

        per (j = ZEPHYRUM; j < XX; j++)
        {
            f32 u = (f32)j / 20.0f;
            f32 d = 0.0f;
            i32 l;

            /* in fune semper una saltem manus est */
            statua_positura(s, incola_opus_cyclus(INCOLAE_OPUS_HAURIT),
                u * 1.9f, m);
            d = 9.0f;
            per (l = ZEPHYRUM; l < II; l++)
            {
                constans f32* e = l ? b : a;
                f32 extra = (f32)fabs((f64)(e[XII])) + (f32)fabs((f64)(
                    e[XIV] - INCOLAE_FUNIS_Z(e[XIII])));

                d       = extra < d ? extra : d;
                summum  = e[XIII] > summum ? e[XIII] : summum;
                imum    = e[XIII] < imum ? e[XIII] : imum;
            }
            CREDO_VERUM(d < 0.05f);
            statua_positura(s, incola_opus_cyclus(INCOLAE_OPUS_PORTAT),
                u, m);
            CREDO_VERUM(fabs((f64)(b[XIII] - INCOLAE_ONERIS_ALTITUDO))
                < 0.02);
            statua_positura(s, incola_opus_cyclus(INCOLAE_OPUS_SUBIGIT),
                u * 1.5f, m);
            CREDO_VERUM(a[XIII] > INCOLAE_MENSAE_ALTITUDO && b[XIII]
                > INCOLAE_MENSAE_ALTITUDO);
        }
        CREDO_VERUM(summum - imum > 0.35f);
    }
    CREDO_GRADUS("opus ignotum quies est");
    CREDO_AEQUALIS_S32(incola_opus_cyclus(-I),
        (s32)INCOLAE_CYCLUS_QUIES);
    CREDO_AEQUALIS_S32(incola_opus_cyclus((s32)INCOLAE_OPERUM),
        (s32)INCOLAE_CYCLUS_QUIES);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "exempla", _sectio_exempla, NIHIL, NIHIL, NIHIL, NIHIL },
    { "constantia", _sectio_constantia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "motus", _sectio_motus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "umbella", _sectio_umbella, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bucina", _sectio_bucina, NIHIL, NIHIL, NIHIL, NIHIL },
    { "opera", _sectio_opera, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("incola", SECTIONES);
}
