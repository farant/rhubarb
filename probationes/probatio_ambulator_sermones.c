/* probatio_ambulator_sermones.c - vicus fictus loquitur: quaeque gens
 * lingua sua, artes notae, bullae paucae */
#include "latina.h"
#include "ambulator_sermones.h"
#include "piscina.h"
#include "credo.h"
#include <string.h>

#define NUMERUS  XX
#define SEMEN    III
#define QUADRUM  L        /* ms */

interior vacuum
_sectio_artes (
    CredoContextus* c)
{
    i32 pistores = ZEPHYRUM;
    s32 k;

    (vacuum)c;
    CREDO_LITERAE_AEQUALES(incola_vitae_ars(SEMEN, 0), "raedarius");
    CREDO_LITERAE_AEQUALES(incola_vitae_ars(SEMEN, 6), "sarcinatrix");
    CREDO_LITERAE_AEQUALES(incola_vitae_ars(SEMEN, 10), "corvus");
    CREDO_GRADUS("ars ad vestes convenit: puer parvus est");
    per (k = 0; k < NUMERUS; k++)
    {
         constans character* ars = incola_vitae_ars(SEMEN, k);
        IncolaePraescriptum  p;
                        s32  munus;

        incola_vitae_praescriptum(SEMEN, k, &p, &munus);
        pistores += strcmp(ars, "pistor") == ZEPHYRUM ? I : ZEPHYRUM;
        CREDO_VERUM((strcmp(ars, "puer") == ZEPHYRUM || k == I)
            == (p.statura < 0.78f));
    }
    CREDO_VERUM(pistores >= I);
}

interior vacuum
_sectio_tempora (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_AEQUALIS_I32(ambulator_sermonum_tempora(-1.0f, FALSUM, FALSUM,
        FALSUM), SERMO_TEMPUS_DIES);
    CREDO_AEQUALIS_I32(ambulator_sermonum_tempora(3.0f, FALSUM, FALSUM,
        VERUM), SERMO_TEMPUS_NOX | SERMO_TEMPUS_HIEMS);
    CREDO_AEQUALIS_I32(ambulator_sermonum_tempora(7.0f, FALSUM, VERUM,
        FALSUM), SERMO_TEMPUS_MANE | SERMO_TEMPUS_SERENUM);
    CREDO_AEQUALIS_I32(ambulator_sermonum_tempora(22.0f, VERUM, VERUM,
        FALSUM), SERMO_TEMPUS_NOX | SERMO_TEMPUS_PLUVIA);
}

/* minuta sex: persona iuxta unum quemque deinceps stat */
interior vacuum
_sectio_vicus (
    CredoContextus* c)
{
    AmbulatorSermones* a =
        (AmbulatorSermones*)piscina_allocare_ordinatum(
        c->piscina, magnitudo(AmbulatorSermones), VIII);
             VitaRete  rete;
           IncolaVita* v;
             Eruditio  e;
        VitaSpectator  spectator;
                  i32  linguae[II];
                  i32  maxima = ZEPHYRUM;
                  b32  aliena = FALSUM;
                  i32  t;
                  i32  k;
                  i32  j;

    linguae[ZEPHYRUM]  = ZEPHYRUM;
    linguae[I]         = ZEPHYRUM;
    CREDO_NECESSE(incola_vitae_exemplar(c->piscina, &rete));
    v = incola_vitam_creare(c->piscina, &rete, SEMEN, NUMERUS);
    CREDO_NECESSE(v != NIHIL);
    CREDO_NECESSE(ambulator_sermones_parare(a, v, SEMEN, NIHIL, NIHIL,
        c->piscina));
    CREDO_AEQUALIS_I32(a->sermo.linguarum, III);
    CREDO_GRADUS("faber salamandra Cambrice, nemo alius");
    per (k = ZEPHYRUM; k < (i32)v->incolarum; k++)
    {
        b32 faber = v->incolae[k].munus == VITA_MUNUS_FABER;

        CREDO_VERUM((a->vicani[k].lingua == LINGUA_CAMBRICA) == faber);
    }
    eruditio_incipere(&e);
    spectator.adest = VERUM;
    per (t = ZEPHYRUM; t < 7200; t++)
    {
        constans VitaIncola* i = &v->incolae[t / 400 % NUMERUS];
                        i32  n = ZEPHYRUM;

        spectator.x = i->x + 2.0f;
        spectator.y = i->y;
        spectator.z = i->z;
        incola_vitam_agere(v, 0.05f, &spectator);
        (vacuum)ambulator_sermones_gradui(a, v, NIHIL,
            spectator.x, spectator.y,
            spectator.z, &e, SERMO_TEMPUS_DIES, FALSUM, QUADRUM);
        per (k = ZEPHYRUM; k < a->sermo.linguarum; k++)
        {
            per (j = ZEPHYRUM; j < SERMO_VOCES; j++)
            {
                SermoLinguae* l = &a->sermo.linguae[k];
                    SermoVox* x = &l->voces[j];

                si (x->bulla.componenda)
                {
                    (vacuum)sermo_bullam_componere(&x->bulla,
                        l->dicta.verba, l->dicta.verborum, 1280, 720);
                }
                si (!x->bulla.patet || x->bulla.evanescit > ZEPHYRUM)
                {
                    perge;
                }
                n++;
                aliena = aliena || (l->lingua == LINGUA_LATINA)
                    != (v->incolae[x->quis].praescriptum.genus
                    == INCOLAE_GENUS_CORVUS);
                linguae[l->lingua == LINGUA_LATINA ? I : ZEPHYRUM]++;
            }
        }
        maxima = n > maxima ? n : maxima;
    }
    CREDO_GRADUS("ambae gentes locutae, sua quaeque lingua");
    CREDO_VERUM(linguae[ZEPHYRUM] > C && linguae[I] > C);
    CREDO_FALSUM(aliena);
    CREDO_GRADUS("numquam plures quam duo simul");
    CREDO_VERUM(maxima >= I && maxima <= II);

    CREDO_GRADUS("procul ab oppido: omnes tacent");
    (vacuum)ambulator_sermones_gradui(a, NIHIL, NIHIL, 0.0f, 0.0f, 0.0f,
        &e,
        SERMO_TEMPUS_DIES, FALSUM, QUADRUM);
    CREDO_FALSUM(ambulator_sermones_gradui(a, NIHIL, NIHIL, 0.0f, 0.0f,
        0.0f,
        &e, SERMO_TEMPUS_DIES, FALSUM, M));
    ambulator_sermones_claudere(a);
}

#define LATUS  40       /* cellae: X unitates */

/* murus altitudinis datae trans tabulam planam, x inter 5 et 5.5 */
interior vacuum
_murum_ponere (
    MundusSolum* s,
            f32  altitudo)
{
    i32 z;

    per (z = ZEPHYRUM; z < LATUS; z++)
    {
        s->genera[z * LATUS + XX]        = MUNDUS_SOLUM_SOLIDUM;
        s->genera[z * LATUS + XXI]       = MUNDUS_SOLUM_SOLIDUM;
        s->altitudines[z * LATUS + XX]   = altitudo;
        s->altitudines[z * LATUS + XXI]  = altitudo;
    }
}

interior vacuum
_sectio_conspectus (
    CredoContextus* c)
{
    hic_manens  i8 genera[LATUS * LATUS];
    hic_manens f32 altitudines[LATUS * LATUS];
       MundusSolum s;
               i32 k;

    (vacuum)c;
    memset(&s, ZEPHYRUM, magnitudo(s));
    s.latitudo     = LATUS;
    s.altitudo     = LATUS;
    s.genera       = genera;
    s.altitudines  = altitudines;
    per (k = ZEPHYRUM; k < LATUS * LATUS; k++)
    {
        genera[k]       = MUNDUS_SOLUM_GRESSIBILE;
        altitudines[k]  = 0.0f;
    }
    CREDO_GRADUS("in plano nihil obstat; sine tabula nihil obstat");
    CREDO_VERUM(ambulator_sermonum_conspectus(&s, 3.0f, 0.0f, 5.0f,
        8.0f, 0.0f, 5.0f));
    CREDO_VERUM(ambulator_sermonum_conspectus(NIHIL, 3.0f, 0.0f, 5.0f,
        8.0f, 0.0f, 5.0f));
    CREDO_GRADUS("paries domus obstat, utrimque");
    _murum_ponere(&s, 6.0f);
    CREDO_FALSUM(ambulator_sermonum_conspectus(&s, 3.0f, 0.0f, 5.0f,
        8.0f, 0.0f, 5.0f));
    CREDO_FALSUM(ambulator_sermonum_conspectus(&s, 8.0f, 0.0f, 5.0f,
        3.0f, 0.0f, 5.0f));
    CREDO_VERUM(ambulator_sermonum_conspectus(&s, 3.0f, 0.0f, 2.0f,
        3.0f, 0.0f, 8.0f));
    CREDO_GRADUS("supra puteum aut pluteum humilem loquuntur");
    _murum_ponere(&s, 1.2f);
    CREDO_VERUM(ambulator_sermonum_conspectus(&s, 3.0f, 0.0f, 5.0f,
        8.0f, 0.0f, 5.0f));
}

/* omnes muro circumdantur: nemo loquitur; muro sublato loquuntur */
interior vacuum
_sectio_post_parietem (
    CredoContextus* c)
{
    AmbulatorSermones* a =
        (AmbulatorSermones*)piscina_allocare_ordinatum(
        c->piscina, magnitudo(AmbulatorSermones), VIII);
     hic_manens  i8  genera[LATUS * LATUS];
     hic_manens f32  altitudines[LATUS * LATUS];
           VitaRete  rete;
         IncolaVita* v;
           Eruditio  e;
        MundusSolum  s;
         VitaIncola* i;
                i32  k;
                b32  patet = FALSUM;

    CREDO_NECESSE(incola_vitae_exemplar(c->piscina, &rete));
    v = incola_vitam_creare(c->piscina, &rete, SEMEN, NUMERUS);
    CREDO_NECESSE(v != NIHIL);
    CREDO_NECESSE(ambulator_sermones_parare(a, v, SEMEN, NIHIL, NIHIL,
        c->piscina));
    eruditio_incipere(&e);
    /* vicanus unus prope, ceteri procul; murus inter eum et lusorem */
    per (k = I; k < NUMERUS; k++)
    {
        v->incolae[k].x = 500.0f;
    }
    i          = &v->incolae[ZEPHYRUM];
    i->status  = VITA_STAT;
    i->socius  = -I;
    memset(&s, ZEPHYRUM, magnitudo(s));
    s.origo_x      = i->x - 3.0f;
    s.origo_z      = i->z - 5.0f;
    s.latitudo     = LATUS;
    s.altitudo     = LATUS;
    s.genera       = genera;
    s.altitudines  = altitudines;
    per (k = ZEPHYRUM; k < LATUS * LATUS; k++)
    {
        genera[k]       = MUNDUS_SOLUM_GRESSIBILE;
        altitudines[k]  = i->y;
    }
    _murum_ponere(&s, i->y + 6.0f);
    CREDO_GRADUS("post parietem nemo incipit");
    per (k = ZEPHYRUM; k < 200; k++)
    {
        patet = ambulator_sermones_gradui(a, v, &s, i->x + 4.0f, i->y,
            i->z, &e, SERMO_TEMPUS_DIES, FALSUM, QUADRUM) || patet;
    }
    CREDO_FALSUM(patet);
    CREDO_GRADUS("pariete sublato loquitur");
    _murum_ponere(&s, i->y);
    patet = FALSUM;
    per (k = ZEPHYRUM; k < 40; k++)
    {
        patet = ambulator_sermones_gradui(a, v, &s, i->x + 4.0f, i->y,
            i->z, &e, SERMO_TEMPUS_DIES, FALSUM, QUADRUM) || patet;
    }
    CREDO_VERUM(patet);
    ambulator_sermones_claudere(a);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "artes", _sectio_artes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tempora", _sectio_tempora, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vicus", _sectio_vicus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "conspectus", _sectio_conspectus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "post_parietem", _sectio_post_parietem, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_sermones", SECTIONES);
}
