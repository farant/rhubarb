/* probatio_corvi.c - corvi gyrant, sedent, fugiunt, redeunt; supra ora
 * antrorum vera sola stant */

#include "latina.h"
#include "credo.h"
#include "ambulator_corvi.h"
#include "ambulator_silva.h"
#include "antrum.h"
#include "corvi.h"
#include "corvi_pictura.h"
#include "piscina.h"
#include "statua_locatae.h"
#include <math.h>
#include <string.h>

#define TEMPUS  (1.0f / 60.0f)
#define LONGE   1000.0f
#define SEMEN   VII

interior CorviSedes
_sedes (vacuum)
{
    CorviSedes s;
           i32 k;

    memset(&s, ZEPHYRUM, magnitudo(s));
    s.medium.y    = 10.0f;
    s.foras_z     = 1.0f;
    s.cacumen     = 20.0f;
    s.perticarum  = CORVI_PERTICAE;
    per (k = ZEPHYRUM; k < CORVI_PERTICAE; k++)
    {
        s.perticae[k].x = (f32)(k % V) - 2.0f;
        s.perticae[k].y = 10.0f;
        s.perticae[k].z = 2.0f + (f32)(k / V);
    }
    redde s;
}

interior vacuum
_gradus (
                  Corvi* g,
    constans CorviMores* m,
                    b32  nox,
                    f32  persona,
                    i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        corvi_gradi(g, m, TEMPUS, nox, persona, persona);
    }
}

/* gyrantes intra columnam; sedentes in perticis suis, quisque sola */
interior b32
_ordinati (
         constans Corvi* g,
    constans CorviMores* m)
{
    b32 occupatae[CORVI_PERTICAE];
    i32 k;

    memset(occupatae, ZEPHYRUM, magnitudo(occupatae));
    per (k = ZEPHYRUM; k < g->numerus; k++)
    {
        constans Corvus* a = &g->aves[k];

        si (a->status == CORVUS_SEDET)
        {
            si (   occupatae[a->pertica]
                || a->x != g->sedes.perticae[a->pertica].x
                || a->z != g->sedes.perticae[a->pertica].z)
            {
                redde FALSUM;
            }
            occupatae[a->pertica] = VERUM;
        }
        si (   a->status == CORVUS_GYRAT
            && (a->x * a->x + a->z * a->z > 900.0f
                || a->y < g->sedes.cacumen
                || a->y > g->sedes.cacumen + m->altum + m->crassum
                    + 4.0f))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_sectio_gyrus (
    CredoContextus* c)
{
    CorviMores m      = corvi_mores_ordinarii();
    CorviSedes sedes  = _sedes();
         Corvi g;
           i32 k;
           b32 bene   = VERUM;
           b32 versi  = VERUM;

    (vacuum)c;
    corvi_incipere(&g, SEMEN, &m, &sedes, FALSUM);
    CREDO_AEQUALIS_I32(g.numerus, m.numerus);
    CREDO_AEQUALIS_I32(corvi_sedentes(&g), m.sedentes);
    CREDO_GRADUS("duo minuta: in columna aut in perticis manent");
    per (k = ZEPHYRUM; k < CXX; k++)
    {
        _gradus(&g, &m, FALSUM, LONGE, LX);
        bene = bene && _ordinati(&g, &m);
    }
    CREDO_VERUM(bene);
    CREDO_GRADUS("omnes in eandem partem gyrant");
    per (k = ZEPHYRUM; k < g.numerus; k++)
    {
        constans Corvus* a = &g.aves[k];

        si (   a->status == CORVUS_GYRAT
            && a->y > sedes.cacumen + m.altum
            && (a->z * a->vx - a->x * a->vz) * g.gyrus < 0.0f)
        {
            versi = FALSUM;
        }
    }
    CREDO_VERUM(versi);
}

interior vacuum
_sectio_metus (
    CredoContextus* c)
{
    CorviMores m      = corvi_mores_ordinarii();
    CorviSedes sedes  = _sedes();
         Corvi g;
           f32 x;
           f32 z;

    (vacuum)c;
    corvi_incipere(&g, SEMEN, &m, &sedes, FALSUM);
    CREDO_GRADUS("persona venit: omnes surgunt et unus clamat");
    dum (corvi_vocem_haurire(&g, &x, &z))
    {
        ;
    }
    _gradus(&g, &m, FALSUM, 1.0f, CXX);
    CREDO_AEQUALIS_I32(corvi_sedentes(&g), ZEPHYRUM);
    CREDO_VERUM(corvi_vocem_haurire(&g, &x, &z));
    CREDO_GRADUS("persona abit: post pavorem redeunt");
    _gradus(&g, &m, FALSUM, LONGE, LX * V);
    CREDO_AEQUALIS_I32(corvi_sedentes(&g), ZEPHYRUM);
    _gradus(&g, &m, FALSUM, LONGE, LX * XC);
    CREDO_VERUM(corvi_sedentes(&g) >= II);
    CREDO_VERUM(_ordinati(&g, &m));
}

interior vacuum
_sectio_nox (
    CredoContextus* c)
{
    CorviMores m      = corvi_mores_ordinarii();
    CorviSedes sedes  = _sedes();
         Corvi g;

    (vacuum)c;
    CREDO_GRADUS("nocte omnes considunt, mane surgunt");
    corvi_incipere(&g, SEMEN, &m, &sedes, FALSUM);
    _gradus(&g, &m, VERUM, LONGE, LX * XC);
    CREDO_AEQUALIS_I32(corvi_sedentes(&g), g.numerus);
    CREDO_VERUM(_ordinati(&g, &m));
    _gradus(&g, &m, FALSUM, LONGE, LX * CC);
    CREDO_VERUM(corvi_sedentes(&g) <= m.sedentes + II);
    CREDO_GRADUS("grex nocte natus iam sedet");
    corvi_incipere(&g, SEMEN, &m, &sedes, VERUM);
    CREDO_AEQUALIS_I32(corvi_sedentes(&g), g.numerus);
}

interior vacuum
_sectio_determinatus (
    CredoContextus* c)
{
    CorviMores m      = corvi_mores_ordinarii();
    CorviSedes sedes  = _sedes();
         Corvi a;
         Corvi b;

    (vacuum)c;
    CREDO_GRADUS("semen idem, grex idem; aliud, alius");
    corvi_incipere(&a, SEMEN, &m, &sedes, FALSUM);
    corvi_incipere(&b, SEMEN, &m, &sedes, FALSUM);
    _gradus(&a, &m, FALSUM, LONGE, LX * XX);
    _gradus(&b, &m, FALSUM, LONGE, LX * XX);
    CREDO_VERUM(memcmp(a.aves, b.aves, magnitudo(a.aves)) == 0);
    corvi_incipere(&b, SEMEN + I, &m, &sedes, FALSUM);
    _gradus(&b, &m, FALSUM, LONGE, LX * XX);
    CREDO_FALSUM(memcmp(a.aves, b.aves, magnitudo(a.aves)) == 0);
    CREDO_GRADUS("scala: prope I, procul crescit ad summam");
    CREDO_VERUM(corvi_scala(10.0f, 50.0f, 4.0f) == 1.0f);
    CREDO_VERUM(corvi_scala(100.0f, 50.0f, 4.0f) == 2.0f);
    CREDO_VERUM(corvi_scala(900.0f, 50.0f, 4.0f) == 4.0f);
}

/* mundus verus: greges supra ora, neque plures neque pauciores */
interior vacuum
_sectio_ora (
    CredoContextus* c)
{
          TerrenumRegio regio    = ambulator_regio(SEMEN,
              TERRENUM_PLAGA_PINETUM);
                Piscina* piscina = piscina_generare_dynamicum("corvi",
                    M * M);
           AmbulatorCorvi* a;
      AmbulatorCorviMores  m       = ambulator_corvi_mores_ordinarii();
            StatuaLocatae* index;
    constans StatuaLocata* omnes;
                    Antra  portae;
                      s32  i;
                      s32  j;
                      i32  k;
                      i32  n;
                      i32  ora     = ZEPHYRUM;
                      b32  ubique  = VERUM;

    (vacuum)c;
    m.conspectus = 400.0f;
    a = (AmbulatorCorvi*)piscina_allocare_ordinatum(piscina,
        magnitudo(*a), VIII);
    index = statua_locatae_creare(piscina, AMBULATOR_CORVI_LOCATAE);
    si (!a || !index || !ambulator_corvi_incipere(a, piscina, SEMEN))
    {
        CREDO_VERUM(FALSUM);
        piscina_destruere(piscina);
        redde;
    }
    antra_incipere(&portae, SEMEN);
    dum (!antra_quieta(&portae))
    {
        (vacuum)antra_curare(&portae, &regio, 0.0f, 0.0f);
    }
    CREDO_GRADUS("quaestio per partes finitur");
    per (k = ZEPHYRUM; k < M * M
        && ambulator_corvi_curare(a, &regio, &portae, 0.0f, 0.0f, C);
        k++)
    {
        ;
    }
    CREDO_VERUM(k < M * M);
    per (j = -III; j < III; j++)
    {
        per (i = -III; i < III; i++)
        {
            Antrum os;

            si (   antrum_cellae((i64)SEMEN, portae.pars, &regio, i, j,
                       &os)
                && os.x * os.x + os.z * os.z
                    < m.conspectus * m.conspectus)
            {
                ora++;
            }
        }
    }
    CREDO_GRADUS("tot greges quot ora in conspectu");
    CREDO_VERUM(ora > ZEPHYRUM);
    CREDO_VERUM(ambulator_corvi_gradui(a, &m, 0.0f, 0.0f, 12.0f,
        TEMPUS));
    CREDO_AEQUALIS_I32(ambulator_corvi_greges(a), ora);
    CREDO_GRADUS("quaeque avis pingitur, materia ubique");
    ambulator_corvi_locare(a, &m, stereometria_vector(0.0f, 0.0f,
        0.0f), index);
    omnes = statua_locatae_omnes(index, &n);
    CREDO_AEQUALIS_I32(n, ora * m.grex.numerus);
    per (k = ZEPHYRUM; k < n; k++)
    {
        i32 q;

        per (q = ZEPHYRUM; q < omnes[k].statua->materiarum; q++)
        {
            ubique = ubique && omnes[k].statua->materiae[q].ubique;
        }
    }
    CREDO_VERUM(ubique);
    CREDO_GRADUS("nulli petiti: nulli adsunt");
    m.grex.numerus = ZEPHYRUM;
    CREDO_FALSUM(ambulator_corvi_gradui(a, &m, 0.0f, 0.0f, 12.0f,
        TEMPUS));
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "gyrus", _sectio_gyrus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "metus", _sectio_metus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nox", _sectio_nox, NIHIL, NIHIL, NIHIL, NIHIL },
    { "determinatus", _sectio_determinatus, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "ora", _sectio_ora, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("corvi", SECTIONES);
}
