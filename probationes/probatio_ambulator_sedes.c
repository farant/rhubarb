/* probatio_ambulator_sedes.c - Probationes sedium insulae novae
 * (ambulator_sedes.h): distantia, loca servata, semen idem, et insula
 * vetus intacta */
#include "latina.h"
#include "ambulator_gigas.h"
#include "ambulator_sedes.h"
#include "ambulator_silva.h"
#include "antrum.h"
#include "castella_situs.h"
#include "credo.h"
#include "oppidum_situs.h"
#include "piscina.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SEMEN  III
#define LATUS  CCLVI
#define MULTA  CXXVIII

nomen structura {
           Piscina* piscina;
     TerrenumRegio  regio;
     OrbisTerrenum* orbis;
    AmbulatorSedes  sedes;
} Mundus;

interior b32
_mundum_parare (
    Mundus* m,
       b32  nova)
{
           OrbisMundus  mundus = orbis_mundus((s32)SEMEN);
    constans character* vitium = NIHIL;

    memset(m, ZEPHYRUM, magnitudo(*m));
    m->piscina = piscina_generare_dynamicum("probatio_sedes",
        (memoriae_index)XVI * MXXIV * MXXIV);
    si (!m->piscina)
    {
        redde FALSUM;
    }
    mundus.formula.insulae_latus = LATUS;
    m->regio = ambulator_regio(SEMEN, TERRENUM_PLAGA_PINETUM);
    m->orbis  = nova
        ? orbis_terrenum_insulam_parare(m->piscina, &mundus,
              LATUS + LATUS / VIII, &m->regio, &vitium)
        : orbis_terrenum_parare(m->piscina, &mundus, LATUS, &m->regio,
              &vitium);
    redde m->orbis != NIHIL;
}

interior b32
_gigas_stat (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    redde ambulator_gigantis_locus_aptus(
        (constans TerrenumRegio*)contextus, x, z);
}

interior b32
_procul (
    f32 d_x,
    f32 d_z,
    f32 distantia)
{
    redde sqrt((f64)(d_x * d_x + d_z * d_z))
        > (f64)distantia * 0.99;
}

interior vacuum
_sectio_electio (
    CredoContextus* c)
{
    /* res magna: in piscina, non in acervo */
                Mundus* m = (Mundus*)piscina_allocare(c->piscina,
                    magnitudo(Mundus));
          AmbulatorSedesMores mores;
                CastellaSitus castella[MULTA];
               AmbulatorSedes iterum;
    hic_manens AmbulatorGigas gigas;
             hic_manens Nidus gigantes[MULTA];
                          i32 gigantum;
                          i32 n      = ZEPHYRUM;
                          i32 antra  = ZEPHYRUM;
                          i32 k;
                          i32 j;
                          s32 a;
                          s32 b;

    CREDO_NECESSE(m != NIHIL);
    CREDO_NECESSE(_mundum_parare(m, VERUM));
    mores = ambulator_sedes_mores_ordinarii((s32)SEMEN, (s32)LATUS);
    CREDO_AEQUALIS_I32(mores.tenendarum, ZEPHYRUM);
    CREDO_NECESSE(ambulator_sedes_parare(&m->sedes, m->piscina,
        m->orbis, &mores, &m->regio));
    CREDO_VERUM(m->orbis->locorum > ZEPHYRUM);

    CREDO_GRADUS("castella inter se distant, loca servata vacant");
    per (b = -X; b < X; b++)
    {
        per (a = -X; a < X; a++)
        {
            si (   castella_situs_quaerere(&m->regio, NIHIL, a, b,
                &castella[n]) && n < MULTA - I)
            {
                n++;
            }
        }
    }
    CREDO_VERUM(n > ZEPHYRUM);
    CREDO_AEQUALIS_S32((s32)n, m->sedes.genera[
        TERRENUM_SEDES_CASTELLUM].numerus);
    per (k = ZEPHYRUM; k < n; k++)
    {
        CREDO_VERUM(terrenum_sedes_vacat(&m->regio, castella[k].x,
            castella[k].z, 29.0f));
        per (j = ZEPHYRUM; j < k; j++)
        {
            f32 d_x = castella[k].x - castella[j].x;
            f32 d_z = castella[k].z - castella[j].z;

            CREDO_VERUM(sqrt((f64)(d_x * d_x + d_z * d_z))
                > (f64)mores.distantia[TERRENUM_SEDES_CASTELLUM] * 0.9);
        }
    }

    CREDO_GRADUS("antra nec in locis servatis nec in cellis negatis");
    per (b = -XV; b < XV; b++)
    {
        per (a = -XV; a < XV; a++)
        {
            Antrum os;

            si (antrum_cellae((i64)SEMEN, 1.0f, &m->regio, a, b, &os))
            {
                antra++;
                CREDO_VERUM(terrenum_sedes_licet(&m->regio,
                    TERRENUM_SEDES_ANTRUM, a, b));
                CREDO_VERUM(terrenum_sedes_vacat(&m->regio, os.x, os.z,
                    0.0f));
            }
        }
    }
    CREDO_VERUM(antra > ZEPHYRUM);

    CREDO_GRADUS("gigantes rari: inter se et a castellis distant");
    ambulator_gigas_incipere(&gigas, (i64)SEMEN);
    gigas.nidi.mores.pars = ambulator_gigantes_mores_ordinarii().pars;
    gigantum = nidi_quaerere(&gigas.nidi, 0.0f, 0.0f, 0.0f, 4096.0f,
        _gigas_stat, &m->regio, gigantes, MULTA);
    CREDO_VERUM(gigantum > ZEPHYRUM && gigantum < MULTA);
    CREDO_AEQUALIS_S32((s32)gigantum, m->sedes.genera[
        TERRENUM_SEDES_GIGAS].numerus);
    per (k = ZEPHYRUM; k < gigantum; k++)
    {
        per (j = ZEPHYRUM; j < k; j++)
        {
            CREDO_VERUM(_procul(gigantes[k].x - gigantes[j].x,
                gigantes[k].z - gigantes[j].z,
                mores.distantia[TERRENUM_SEDES_GIGAS]));
        }
        per (j = ZEPHYRUM; j < n; j++)
        {
            CREDO_VERUM(_procul(gigantes[k].x - castella[j].x,
                gigantes[k].z - castella[j].z, 149.0f));
        }
    }

    CREDO_GRADUS("in medio loci servati nihil vacat, procul vacat");
    CREDO_FALSUM(terrenum_sedes_vacat(&m->regio, m->orbis->loca[
        ZEPHYRUM].x, m->orbis->loca[ZEPHYRUM].z, 0.0f));
    CREDO_VERUM(terrenum_sedes_vacat(&m->regio, 1.0e5f, 1.0e5f,
        100.0f));

    /* Windows et Mac eadem eligant: lineae hae conferuntur */
    per (k = ZEPHYRUM; k < (i32)TERRENUM_SEDIUM_GENERA; k++)
    {
        constans AmbulatorSedesGenus* g       = &m->sedes.genera[k];
                                 i32  signum  = 2166136261u;

        per (a = ZEPHYRUM; a < g->semis * g->semis * IV; a++)
        {
            signum = (signum ^ (i32)(insignatus character)g->licet[a])
                * 16777619u;
        }
        imprimere("sedes: genus %u: %d cellae, signum %08x\n",
            (insignatus integer)k, (integer)g->numerus,
            (insignatus integer)signum);
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        imprimere("sedes: castellum %.2f %.2f\n",
            (duplex)castella[k].x, (duplex)castella[k].z);
    }
    per (k = ZEPHYRUM; k < m->sedes.oppidorum; k++)
    {
        imprimere("sedes: oppidum %d %d directio %d\n",
            (integer)m->sedes.oppida[k].x,
            (integer)m->sedes.oppida[k].z,
            (integer)m->sedes.oppida[k].directio);
    }

    CREDO_GRADUS("semen idem: cellae eaedem");
    CREDO_NECESSE(ambulator_sedes_parare(&iterum, m->piscina, m->orbis,
        &mores, &m->regio));
    per (k = ZEPHYRUM; k < (i32)TERRENUM_SEDIUM_GENERA; k++)
    {
        s32 cellae = iterum.genera[k].semis * iterum.genera[k].semis
            * IV;

        CREDO_AEQUALIS_S32(iterum.genera[k].numerus,
            m->sedes.genera[k].numerus);
        CREDO_VERUM(memcmp(iterum.genera[k].licet,
            m->sedes.genera[k].licet, (size_t)cellae) == ZEPHYRUM);
    }

    CREDO_GRADUS("locus tenendus manet, etsi peior est");
    CREDO_NECESSE(n > ZEPHYRUM);
    {
        CastellaSitus situs;
        TerrenumRegio libera   = m->regio;
                  s32 t_a      = ZEPHYRUM;
                  s32 t_b      = ZEPHYRUM;
                  b32 inventa  = FALSUM;

        libera.opera.licet = NIHIL;
        per (b = -X; b < X && !inventa; b++)
        {
            per (a = -X; a < X && !inventa; a++)
            {
                si (   castella_situs_quaerere(&libera, NIHIL, a, b,
                           &situs)
                    && !castella_situs_quaerere(&m->regio, NIHIL, a, b,
                           &situs))
                {
                    inventa  = VERUM;
                    t_a      = a;
                    t_b      = b;
                }
            }
        }
        CREDO_NECESSE(inventa);
        mores.tenendarum                = I;
        mores.tenendae[ZEPHYRUM].genus  = TERRENUM_SEDES_CASTELLUM;
        mores.tenendae[ZEPHYRUM].x = ((f32)t_a + 0.5f)
            * CASTELLA_SITUS_CELLA;
        mores.tenendae[ZEPHYRUM].z = ((f32)t_b + 0.5f)
            * CASTELLA_SITUS_CELLA;
        CREDO_NECESSE(ambulator_sedes_parare(&iterum, m->piscina,
            m->orbis, &mores, &m->regio));
        CREDO_VERUM(terrenum_sedes_licet(&m->regio,
            TERRENUM_SEDES_CASTELLUM, t_a, t_b));
    }
    piscina_destruere(m->piscina);
}

/* opera in terra oppidi: castella, castra, antra, formae petrae */
interior s32
_opera_intra (
    constans Mundus* m,
                s32  semen)
{
    s32 intra = ZEPHYRUM;
    s32 a;
    s32 b;

    per (b = -XXIV; b < XXIV; b++)
    {
        per (a = -XXIV; a < XXIV; a++)
        {
            CastellaSitus situs;
                   Antrum os;

            si (   castella_situs_quaerere(&m->regio, NIHIL, a, b,
                       &situs)
                && !terrenum_sedes_vacat(&m->regio, situs.x, situs.z,
                       29.0f))
            {
                intra++;
            }
            si (   antrum_cellae((i64)semen, 1.0f, &m->regio, a, b,
                       &os)
                && !terrenum_sedes_vacat(&m->regio, os.x, os.z, 0.0f))
            {
                intra++;
            }
        }
    }
    redde intra;
}

/* opera quae extra terram oppidi (et XL unitates circa eam) stant */
#define OPERA_NOTANDA  M

nomen structura {
    f32 x[OPERA_NOTANDA];
    f32 z[OPERA_NOTANDA];
    i32 numerus;
} OperaNota;

interior vacuum
_opera_notare (
                 OperaNota* n,
    constans TerrenumRegio* regio,
                       s32  semen,
                       s32  o_x,
                       s32  o_z)
{
    s32 a;
    s32 b;
    s32 k;

    memset(n, ZEPHYRUM, magnitudo(*n));
    per (b = -XXIV; b < XXIV; b++)
    {
        per (a = -XXIV; a < XXIV; a++)
        {
            CastellaSitus situs;
                   Antrum os;

            per (k = ZEPHYRUM; k < II; k++)
            {
                b32 stat = k == ZEPHYRUM
                    ? castella_situs_quaerere(regio, NIHIL, a, b,
                    &situs)
                    : antrum_cellae((i64)semen, 1.0f, regio, a, b, &os);
                f32 x = k == ZEPHYRUM ? situs.x : os.x;
                f32 z = k == ZEPHYRUM ? situs.z : os.z;

                /* IV: oppidum versus x crescens descendit */
                si (   stat && n->numerus < OPERA_NOTANDA
                    && (x < (f32)(o_x - 88) || x > (f32)(o_x + 184)
                        || z < (f32)(o_z - 216)
                        || z > (f32)(o_z + 216)))
                {
                    n->x[n->numerus] = x;
                    n->z[n->numerus] = z;
                    n->numerus++;
                }
            }
        }
    }
}

interior vacuum
_sectio_oppidum (
    CredoContextus* c)
{
                 Mundus* m = (Mundus*)piscina_allocare(c->piscina,
                     magnitudo(Mundus));
    AmbulatorSedesMores mores = ambulator_sedes_mores_ordinarii(
        (s32)SEMEN, (s32)LATUS);
          CastellaSitus  situs;
                    b32  inventum = FALSUM;
                    s32  a;
                    s32  b;
              OperaNota* ante = (OperaNota*)piscina_allocare(c->piscina,
                  magnitudo(OperaNota));
              OperaNota* post = (OperaNota*)piscina_allocare(c->piscina,
                  magnitudo(OperaNota));

    CREDO_NECESSE(ante != NIHIL && post != NIHIL);
    CREDO_NECESSE(m != NIHIL);
    CREDO_GRADUS("in insula communi oppidum servatur, alibi nullum");
    CREDO_AEQUALIS_I32(mores.oppidorum, ZEPHYRUM);
    CREDO_AEQUALIS_I32(ambulator_sedes_mores_ordinarii((s32)I,
        (s32)DXII)
        .oppidorum, I);

    CREDO_GRADUS("castellum cedit ubi oppidum stabit");
    CREDO_NECESSE(_mundum_parare(m, VERUM));
    CREDO_NECESSE(ambulator_sedes_parare(&m->sedes, m->piscina,
        m->orbis, &mores, &m->regio));
    per (b = -X; b < X && !inventum; b++)
    {
        per (a = -X; a < X && !inventum; a++)
        {
            inventum = castella_situs_quaerere(&m->regio, NIHIL, a, b,
                &situs);
        }
    }
    CREDO_NECESSE(inventum);
    CREDO_VERUM(terrenum_sedes_vacat(&m->regio, situs.x, situs.z,
        0.0f));
    mores.oppidorum                  = I;
    mores.oppida[ZEPHYRUM].x         = (s32)situs.x;
    mores.oppida[ZEPHYRUM].z         = (s32)situs.z;
    mores.oppida[ZEPHYRUM].directio  = IV;
    _opera_notare(ante, &m->regio, SEMEN, (s32)situs.x, (s32)situs.z);
    CREDO_NECESSE(ambulator_sedes_parare(&m->sedes, m->piscina,
        m->orbis, &mores, &m->regio));
    CREDO_AEQUALIS_S32(_opera_intra(m, SEMEN), ZEPHYRUM);

    CREDO_GRADUS("cetera insulae eadem manent");
    _opera_notare(post, &m->regio, SEMEN, (s32)situs.x, (s32)situs.z);
    CREDO_VERUM(ante->numerus > X);
    CREDO_AEQUALIS_I32(post->numerus, ante->numerus);
    CREDO_VERUM(memcmp(ante, post, magnitudo(OperaNota)) == ZEPHYRUM);

    CREDO_GRADUS("terra ad directionem vertitur: IV est x crescens");
    CREDO_FALSUM(terrenum_sedes_vacat(&m->regio, situs.x + 140.0f,
        situs.z, 0.0f));
    CREDO_FALSUM(terrenum_sedes_vacat(&m->regio, situs.x + 50.0f,
        situs.z + 170.0f, 0.0f));
    CREDO_FALSUM(terrenum_sedes_vacat(&m->regio, situs.x + 150.0f,
        situs.z, 20.0f));
    piscina_destruere(m->piscina);
}

interior vacuum
_sectio_vetus (
    CredoContextus* c)
{
                 Mundus* m = (Mundus*)piscina_allocare(c->piscina,
                     magnitudo(Mundus));
    AmbulatorSedesMores mores = ambulator_sedes_mores_ordinarii(
        (s32)SEMEN, (s32)LATUS);
    TerrenumRegio* prior = (TerrenumRegio*)piscina_allocare(c->piscina,
        magnitudo(TerrenumRegio));

    CREDO_NECESSE(m != NIHIL && prior != NIHIL);
    CREDO_NECESSE(_mundum_parare(m, FALSUM));
    memcpy(prior, &m->regio, magnitudo(*prior));
    CREDO_GRADUS("sine insula regio eadem, omnia licent");
    CREDO_FALSUM(ambulator_sedes_parare(&m->sedes, m->piscina,
        m->orbis, &mores, &m->regio));
    CREDO_FALSUM(ambulator_sedes_parare(&m->sedes, m->piscina,
        NIHIL, &mores, &m->regio));
    CREDO_VERUM(memcmp(prior, &m->regio, magnitudo(*prior))
        == ZEPHYRUM);
    CREDO_VERUM(terrenum_sedes_licet(&m->regio,
        TERRENUM_SEDES_CASTRA, ZEPHYRUM, ZEPHYRUM));
    CREDO_VERUM(terrenum_sedes_vacat(&m->regio, 0.0f, 0.0f, 1.0e6f));
    piscina_destruere(m->piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "electio", _sectio_electio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "oppidum", _sectio_oppidum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vetus", _sectio_vetus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_sedes", SECTIONES);
}
