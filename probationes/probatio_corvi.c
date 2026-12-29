/* probatio_corvi.c - corvi gyrant, sedent, fugiunt, redeunt; supra ora
 * antrorum vera sola stant */

#include "latina.h"
#include "credo.h"
#include "ambulator_corvi.h"
#include "ambulator_silva.h"
#include "antrum.h"
#include "corvi.h"
#include "corvi_duces.h"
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

/* duces et voces ad os PROXIMUM monstrant, interdiu solum */
interior vacuum
_duces_et_voces (
                  AmbulatorCorvi* a,
    constans AmbulatorCorviMores* m)
{
    constans CorviLocus* os      = NIHIL;
                    f32  optima  = LONGE;
                    f32  cosinus;
                    b32  noctu   = FALSUM;
                    b32  rectae  = VERUM;
                    b32  ad_os   = FALSUM;
                    i32  voces   = ZEPHYRUM;
                    i32  k;

    per (k = ZEPHYRUM; k < AMBULATOR_CORVI_GREGES; k++)
    {
        constans CorviLocus* p = &a->greges[k].corvi.sedes.medium;
                        f32  d = (f32)sqrt((f64)(p->x * p->x
                            + p->z * p->z));

        si (a->greges[k].vivit && d < optima)
        {
            optima  = d;
            os      = p;
        }
    }
    CREDO_NON_NIHIL(os);
    si (!os)
    {
        redde;
    }
    CREDO_GRADUS("nocte nec duces nec voces longinquae");
    a->vox = FALSUM;
    per (k = ZEPHYRUM; k < XXX * LX; k++)
    {
        (vacuum)ambulator_corvi_gradui(a, m, 0.0f, 0.0f, 23.0f, TEMPUS);
        noctu = noctu || a->vox || a->duces.numerus > ZEPHYRUM;
    }
    CREDO_FALSUM(noctu);
    CREDO_GRADUS("interdiu ad os proximum");
    per (k = ZEPHYRUM; k < XL * LX; k++)
    {
        (vacuum)ambulator_corvi_gradui(a, m, 0.0f, 0.0f, 12.0f, TEMPUS);
        ad_os = ad_os || (a->duces.praeterierunt
            && a->duces.meta.x == os->x && a->duces.meta.z == os->z);
        si (a->vox)
        {
            cosinus = (a->vox_loci.x * os->x + a->vox_loci.z * os->z)
                / (optima * (f32)sqrt((f64)(a->vox_loci.x
                    * a->vox_loci.x + a->vox_loci.z * a->vox_loci.z)));
            /* vox ducum ipsorum paulo a latere esse potest */
            rectae = rectae && cosinus > 0.7f;
            voces++;
            a->vox = FALSUM;
        }
    }
    CREDO_VERUM(ad_os);
    CREDO_VERUM(voces >= II);
    CREDO_VERUM(voces <= XII);
    CREDO_VERUM(rectae);
}

/* duces a tergo veniunt, humiles transeunt, ad metam eunt, finiunt */
interior vacuum
_sectio_duces (
    CredoContextus* c)
{
    CorviMores m = corvi_mores_ordinarii();
    CorviLocus meta;
    CorviDuces d;
           f32 sola[CORVI_DUCES];
           f32 summa    = 0.0f;
           f32 infima   = LONGE;
           f32 proxima  = LONGE;
           i32 k;
           i32 j;
           b32 transitum = FALSUM;

    (vacuum)c;
    memset(&meta, ZEPHYRUM, magnitudo(meta));
    meta.x = 200.0f;
    per (k = ZEPHYRUM; k < CORVI_DUCES; k++)
    {
        sola[k] = 5.0f;
    }
    CREDO_GRADUS("a tergo incipiunt");
    corvi_duces_evocare(&d, SEMEN, 0.0f, 0.0f, 5.0f, &meta);
    CREDO_AEQUALIS_I32(d.numerus, CORVI_DUCES);
    CREDO_VERUM(d.aves[ZEPHYRUM].x < -30.0f);
    per (k = ZEPHYRUM; k < LX * C
        && corvi_duces_gradi(&d, &m, TEMPUS, sola, 0.0f, 5.0f, 0.0f,
            NIHIL);
        k++)
    {
        transitum = transitum || d.praeterierunt;
        per (j = ZEPHYRUM; j < d.numerus; j++)
        {
            constans Corvus* a = &d.aves[j];
                        f32  r = (f32)sqrt((f64)(a->x * a->x
                            + a->z * a->z));

            proxima  = r < proxima ? r : proxima;
            infima   = a->y < infima ? a->y : infima;
            si (r < 25.0f && a->y > summa)
            {
                summa = a->y;
            }
        }
    }
    CREDO_GRADUS("prope personam et infra oculum transeunt");
    CREDO_VERUM(transitum);
    CREDO_VERUM(proxima < 6.0f);
    CREDO_VERUM(summa < 5.0f + 4.0f);
    CREDO_VERUM(infima > 5.0f + 1.0f);
    CREDO_GRADUS("ad metam perveniunt et desinunt");
    CREDO_AEQUALIS_I32(d.numerus, ZEPHYRUM);
    CREDO_VERUM(k < LX * XL);
    CREDO_VERUM(d.aves[ZEPHYRUM].x > 180.0f);
    CREDO_GRADUS("persona iam ad metam: nulli");
    corvi_duces_evocare(&d, SEMEN, 199.0f, 0.0f, 5.0f, &meta);
    CREDO_AEQUALIS_I32(d.numerus, ZEPHYRUM);
}

/* duces oculum undique positum vitant et tamen coram eo transeunt;
 * oculus celeriter circumactus in nullum incidit */
interior vacuum
_sectio_oculus (
    CredoContextus* c)
{
    CorviMores m = corvi_mores_ordinarii();
    CorviLocus meta;
    CorviLocus oculus;
    CorviDuces d;
           f32 sola[CORVI_DUCES];
           f32 minima    = LONGE;
           i32 visae     = ZEPHYRUM;
           i32 casus_n   = ZEPHYRUM;
           i32 perventi  = ZEPHYRUM;
           i32 k;
           i32 j;
           i32 q;

    (vacuum)c;
    memset(&meta, ZEPHYRUM, magnitudo(meta));
    meta.x = 150.0f;
    per (k = ZEPHYRUM; k < CORVI_DUCES; k++)
    {
        sola[k] = 0.0f;
    }
    /* XXIV gyri per tres altitudines; ultimi XXIV oculo rotante */
    per (q = ZEPHYRUM; q < XXIV * IV; q++)
    {
        b32 rotat    = q >= XXIV * III;
        b32 vidit    = FALSUM;
        f32 angulus  = (f32)(q % XXIV) * 0.2617994f;

        corvi_duces_evocare(&d, SEMEN + q, 0.0f, 0.0f, 0.0f, &meta);
        oculus.y = 2.0f + 1.5f * (f32)(q / XXIV);
        per (k = ZEPHYRUM; k < XXX * LX && d.numerus; k++)
        {
            angulus   += rotat ? 6.0f * TEMPUS : 0.0f;
            oculus.x  = (f32)sin((f64)angulus) * 6.0f;
            oculus.z  = (f32)cos((f64)angulus) * 6.0f;
            (vacuum)corvi_duces_gradi(&d, &m, TEMPUS, sola, 0.0f, 0.0f,
                0.0f, &oculus);
            per (j = ZEPHYRUM; j < d.numerus; j++)
            {
                f32 d_x = d.aves[j].x - oculus.x;
                f32 d_y = d.aves[j].y - oculus.y;
                f32 d_z = d.aves[j].z - oculus.z;
                f32 l    = (f32)sqrt((f64)(d_x * d_x + d_y * d_y
                    + d_z * d_z));

                minima = l < minima ? l : minima;
                vidit  = vidit || (l < 30.0f
                    && -(d_x * oculus.x + d_z * oculus.z) / 6.0f
                        > 0.85f * l);
            }
        }
        perventi  += d.numerus == ZEPHYRUM ? I : ZEPHYRUM;
        visae     += vidit ? I : ZEPHYRUM;
        casus_n++;
    }
    CREDO_GRADUS("numquam propius");
    CREDO_VERUM(minima > CORVI_AB_OCULO - 0.02f);
    CREDO_GRADUS("ab omni gyro videntur");
    CREDO_AEQUALIS_I32(visae, casus_n);
    CREDO_GRADUS("omnes tamen perveniunt");
    CREDO_AEQUALIS_I32(perventi, casus_n);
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
    _duces_et_voces(a, &m);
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
    { "duces", _sectio_duces, NIHIL, NIHIL, NIHIL, NIHIL },
    { "oculus", _sectio_oculus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ora", _sectio_ora, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("corvi", SECTIONES);
}
