/* probatio_orbis_alveus.c - alvei in solo: fundus sub aqua, ripa ad
 * libram, agger, transitus lenis in solum integrum */

#include "latina.h"
#include "credo.h"
#include "orbis_alveus.h"
#include <math.h>

#define LATUS_INSULAE  128

nomen structura {
       OrbisAqua* aqua;
      OrbisLibra* libra;
    OrbisFlumina* flumina;
      OrbisAlvei* alvei;
             s32  siccae_ante;
} Res;

interior s32
_siccas_numerare (
    constans OrbisLibra* l)
{
    s32 numerus = ZEPHYRUM;
    s32 q;

    per (q = ZEPHYRUM; q < l->latus * l->latus; q++)
    {
        numerus += l->aqua[q] == ORBIS_AQUA_NULLA ? I : ZEPHYRUM;
    }
    redde numerus;
}

interior Res
_rem_parare (
    CredoContextus* c)
{
    OrbisMundus mundus = orbis_mundus(VII);
            Res r;

    mundus.formula.insulae_latus = LATUS_INSULAE;
    r.aqua = orbis_aquam_computare(c->piscina, &mundus,
        -LATUS_INSULAE / II, -LATUS_INSULAE / II, LATUS_INSULAE);
    r.libra = orbis_libram_computare(c->piscina, r.aqua,
        orbis_solum_computare(c->piscina, &mundus, r.aqua));
    r.flumina = orbis_flumina_computare(c->piscina, &mundus, r.aqua);
    r.siccae_ante = r.libra ? _siccas_numerare(r.libra) : ZEPHYRUM;
    r.alvei = orbis_alveos_parare(c->piscina, r.aqua, r.libra,
        r.flumina);
    redde r;
}

interior f32
_abs (
    f32 v)
{
    redde v < 0.0f ? -v : v;
}

interior vacuum
_sectio_quaestio (
    CredoContextus* c)
{
          Res r           = _rem_parare(c);
          s32 absunt      = ZEPHYRUM;
          s32 extra       = ZEPHYRUM;
          s32 latae       = ZEPHYRUM;
          s32 discrepant  = ZEPHYRUM;
          s32 aperta      = ZEPHYRUM;
          s32 mediae      = ZEPHYRUM;
          s32 k;
          s32 j;
    OrbisRipa ripa;

    CREDO_NECESSE (r.alvei != NIHIL);
    CREDO_NECESSE (r.flumina->punctorum > C);

    CREDO_GRADUS ("in puncto quoque fluminis aqua est, ad libram eius");
    per (j = ZEPHYRUM; j < r.flumina->cursuum; j++)
    {
        per (k = ZEPHYRUM; k + I < r.flumina->cursus[j].numerus; k++)
        {
            constans OrbisFluminisPunctum* p =
                &r.flumina->puncta[r.flumina->cursus[j].primum + k];
            f32 x = ((f32)p->x + (f32)p[I].x) * 0.5f
                / (f32)ORBIS_FLUMINIS_UNITAS;
            f32 z = ((f32)p->z + (f32)p[I].z) * 0.5f
                / (f32)ORBIS_FLUMINIS_UNITAS;
            f32 summa   = (f32)p->libra / (f32)FIXUS_UNUM;
            f32 infima  = (f32)p[I].libra / (f32)FIXUS_UNUM;

            si (!orbis_ripam_quaerere(r.alvei, x, z, &ripa))
            {
                absunt++;
                perge;
            }
            extra       += ripa.ripa > 0.0f ? I : ZEPHYRUM;
            latae       += ripa.dimidium
                < ORBIS_ALVEI_DIMIDIUM ? I : ZEPHYRUM;
            aperta      += ripa.aperta ? I : ZEPHYRUM;
            /* prope confluentem segmentum alterius fluminis licet */
            discrepant  += ripa.libra > summa + 0.01f
                || ripa.libra < infima - 0.01f ? I : ZEPHYRUM;
            /* in medio segmento libra media est */
            mediae      += summa - infima > 0.2f
                && _abs(ripa.libra - (summa + infima) * 0.5f) > 0.05f
                ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_S32 (absunt, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (extra, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (latae, ZEPHYRUM);
    CREDO_MAIOR_S32 (aperta, ZEPHYRUM);
    CREDO_MAIOR_S32 (r.flumina->punctorum / XX, discrepant);
    CREDO_MAIOR_S32 (r.flumina->punctorum / XX, mediae);

    CREDO_GRADUS ("index idem dicit ac quaestio per omnia segmenta");
    {
        s32 mali      = ZEPHYRUM;
        s32 inventae  = ZEPHYRUM;

        per (j = ZEPHYRUM; j < 700; j++)
        {
            constans OrbisFluminisPunctum* p =
                &r.flumina->puncta[(j * 131) % r.flumina->punctorum];
            f32 x = (f32)p->x / (f32)ORBIS_FLUMINIS_UNITAS
                + (f32)(j % XXIX) - 14.0f;
            f32 z = (f32)p->z / (f32)ORBIS_FLUMINIS_UNITAS
                + (f32)(j % XXXI) - 15.0f;
            f32 optima = ORBIS_RIPAE_SPATIUM;
            s32 i;
            b32 inventa;

            per (i = ZEPHYRUM; i < r.flumina->cursuum; i++)
            {
                per (k = ZEPHYRUM; k + I < r.flumina->cursus[i].numerus;
                    k++)
                {
                    constans OrbisFluminisPunctum* u = &r.flumina
                        ->puncta[r.flumina->cursus[i].primum + k];
                    f32 a_x = (f32)u->x / (f32)ORBIS_FLUMINIS_UNITAS;
                    f32 a_z = (f32)u->z / (f32)ORBIS_FLUMINIS_UNITAS;
                    f32 v_x = (f32)u[I].x
                        / (f32)ORBIS_FLUMINIS_UNITAS - a_x;
                    f32 v_z = (f32)u[I].z
                        / (f32)ORBIS_FLUMINIS_UNITAS - a_z;
                    f32 s_a = (f32)u->latitudo / (f32)FIXUS_UNUM * 0.5f;
                    f32 s_b = (f32)u[I].latitudo / (f32)FIXUS_UNUM
                        * 0.5f;
                    f32 q = v_x * v_x + v_z * v_z;
                    f32 t = q > 1.0e-6f ? ((x - a_x) * v_x
                        + (z - a_z) * v_z) / q : 0.0f;
                    f32 d;

                    s_a = s_a < ORBIS_ALVEI_DIMIDIUM
                        ? ORBIS_ALVEI_DIMIDIUM : s_a;
                    s_b = s_b < ORBIS_ALVEI_DIMIDIUM
                        ? ORBIS_ALVEI_DIMIDIUM : s_b;
                    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
                    d = (f32)sqrt((f64)((x - a_x - v_x * t)
                        * (x - a_x - v_x * t) + (z - a_z - v_z * t)
                        * (z - a_z - v_z * t))) - s_a
                        - (s_b - s_a) * t;
                    optima = d < optima ? d : optima;
                }
            }
            inventa   = orbis_ripam_quaerere(r.alvei, x, z, &ripa);
            inventae  += inventa ? I : ZEPHYRUM;
            si (   inventa != (optima
                < ORBIS_RIPAE_SPATIUM ? VERUM : FALSUM)
                || (inventa && _abs(ripa.ripa - optima) > 0.01f))
            {
                mali++;
            }
        }
        CREDO_AEQUALIS_S32 (mali, ZEPHYRUM);
        CREDO_MAIOR_S32 (inventae, C);
        CREDO_MAIOR_S32 (700, inventae);
    }
}

interior vacuum
_sectio_forma (
    CredoContextus* c)
{
    OrbisRipa ripa;
          f32 prior;
          f32 gradus_summus = 0.0f;
          f32 solum;
          s32 casus_solum;
          s32 k;

    (vacuum)c;
    ripa.dimidium  = 5.0f;
    ripa.libra     = 10.0f;
    ripa.aperta    = FALSUM;

    CREDO_GRADUS ("fundus: in ripa libra, in medio altissimus");
    ripa.ripa = 0.0f;
    CREDO_VERUM (_abs(orbis_alvei_solum(&ripa, 30.0f, 0.0f) - 10.0f)
        < 0.001f);
    prior = 10.0f;
    per (k = I; k <= X; k++)
    {
        ripa.ripa  = -0.5f * (f32)k;
        solum      = orbis_alvei_solum(&ripa, 30.0f, 0.0f);
        CREDO_VERUM (solum < prior);
        prior = solum;
    }
    CREDO_VERUM (prior < 9.4f && prior > 7.0f);

    CREDO_GRADUS ("ripa continua est et in solum integrum venit");
    per (casus_solum = ZEPHYRUM; casus_solum < III; casus_solum++)
    {
        /* collis, planum, clivus infra flumen */
        f32 integrum = casus_solum == ZEPHYRUM ? 26.0f
            : casus_solum == I ? 10.4f : -4.0f;

        ripa.ripa  = 0.0f;
        prior      = orbis_alvei_solum(&ripa, integrum, -20.0f);
        per (k = I; k <= 120; k++)
        {
            ripa.ripa  = 0.1f * (f32)k;
            solum      = orbis_alvei_solum(&ripa, integrum, -20.0f);
            gradus_summus = _abs(solum - prior) > gradus_summus
                ? _abs(solum - prior) : gradus_summus;
            prior = solum;
        }
        CREDO_VERUM (prior == integrum);
    }
    CREDO_VERUM (gradus_summus < 0.35f);

    CREDO_GRADUS ("agger: ripa aquam tenet ubi solum infra est");
    ripa.ripa = 1.0f;
    CREDO_VERUM (orbis_alvei_solum(&ripa, -4.0f, -20.0f) > 10.0f);
    ripa.aperta = VERUM;
    CREDO_VERUM (orbis_alvei_solum(&ripa, -4.0f, -20.0f) == -4.0f);
    ripa.ripa = -5.0f;
    CREDO_VERUM (orbis_alvei_solum(&ripa, -4.0f, -20.0f) == -4.0f);
    ripa.aperta = FALSUM;

    CREDO_GRADUS ("litus lacus vicini superioris manet");
    ripa.ripa = 5.0f;
    CREDO_VERUM (orbis_alvei_solum(&ripa, 17.0f, 15.0f) >= 15.29f);
    CREDO_VERUM (orbis_alvei_solum(&ripa, 17.0f, 0.0f) < 15.29f);

    CREDO_GRADUS ("procul: solum intactum");
    ripa.ripa = ORBIS_RIPAE_SPATIUM;
    CREDO_VERUM (orbis_alvei_solum(&ripa, 99.0f, 0.0f) == 99.0f);
    CREDO_VERUM (orbis_alvei_solum(NIHIL, 99.0f, 0.0f) == 99.0f);
}

interior vacuum
_sectio_aqua (
    CredoContextus* c)
{
          Res r        = _rem_parare(c);
          s32 pendens  = ZEPHYRUM;
          s32 corpora  = ZEPHYRUM;
          s32 q;
          s32 k;
          s32 j;
    OrbisRipa ripa;

    CREDO_NECESSE (r.alvei != NIHIL);
    CREDO_GRADUS ("aqua plana super flumen inferius sublata est");
    CREDO_MAIOR_S32 (_siccas_numerare(r.libra), r.siccae_ante);
    per (q = ZEPHYRUM; q < LATUS_INSULAE * LATUS_INSULAE; q++)
    {
        corpora += r.aqua->lacus[q] != ZEPHYRUM
            && r.libra->aqua[q] == ORBIS_AQUA_NULLA ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_S32 (corpora, ZEPHYRUM);
    per (j = ZEPHYRUM; j < r.flumina->cursuum; j++)
    {
        per (k = ZEPHYRUM; k + I < r.flumina->cursus[j].numerus; k++)
        {
            constans OrbisFluminisPunctum* p =
                &r.flumina->puncta[r.flumina->cursus[j].primum + k];
            f32 x = ((f32)p->x + (f32)p[I].x) * 0.5f
                / (f32)ORBIS_FLUMINIS_UNITAS;
            f32 z = ((f32)p->z + (f32)p[I].z) * 0.5f
                / (f32)ORBIS_FLUMINIS_UNITAS;

            si (   orbis_ripam_quaerere(r.alvei, x, z, &ripa)
                && !ripa.aperta && ripa.ripa < 0.0f
                && orbis_aquae_planae_in(r.libra, x, z)
                    > ripa.libra + 0.3f)
            {
                pendens++;
            }
        }
    }
    CREDO_AEQUALIS_S32 (pendens, ZEPHYRUM);
}

interior vacuum
_sectio_vitia (
    CredoContextus* c)
{
          Res r = _rem_parare(c);
    OrbisRipa ripa;

    CREDO_NIHIL (orbis_alveos_parare(NIHIL, r.aqua, r.libra,
        r.flumina));
    CREDO_NIHIL (orbis_alveos_parare(c->piscina, NIHIL, r.libra,
        r.flumina));
    CREDO_NIHIL (orbis_alveos_parare(c->piscina, r.aqua, NIHIL,
        r.flumina));
    CREDO_NIHIL (orbis_alveos_parare(c->piscina, r.aqua, r.libra,
        NIHIL));
    CREDO_FALSUM (orbis_ripam_quaerere(NIHIL, 0.0f, 0.0f, &ripa));
    CREDO_FALSUM (orbis_ripam_quaerere(r.alvei, 0.0f, 0.0f, NIHIL));
    CREDO_FALSUM (orbis_ripam_quaerere(r.alvei, 1.0e6f, 0.0f, &ripa));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "quaestionem", _sectio_quaestio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "formam", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aquam", _sectio_aqua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vitia", _sectio_vitia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("orbis_alveus", SECTIONES);
}
