/* probatio_antrum.c - Probationes antrorum (antrum.h, antrum_statua.h,
 * ambulator_antra.h): sedes ex semine, locus aptus, porta, limen */
#include "latina.h"
#include "credo.h"
#include "ambulator_antra.h"
#include "ambulator_silva.h"
#include "antrum.h"
#include "antrum_statua.h"
#include "piscina.h"
#include <math.h>
#include <string.h>

#define SEMEN  VII

/* os primum in cellis circa originem; FALSUM: nullum */
interior b32
_primum (
    constans TerrenumRegio* regio,
                       s32* cella_x,
                       s32* cella_z,
                    Antrum* os)
{
    s32 i;
    s32 j;

    per (j = -XII; j < XII; j++)
    {
        per (i = -XII; i < XII; i++)
        {
            si (antrum_cellae((i64)SEMEN, 1.0f, regio, i, j, os))
            {
                *cella_x  = i;
                *cella_z  = j;
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

interior vacuum
_sectio_sedes (
             CredoContextus* c)
{
    TerrenumRegio regio = ambulator_regio(SEMEN,
        TERRENUM_PLAGA_PINETUM);
    Antrum os;
    Antrum iterum;
       s32 cella_x = ZEPHYRUM;
       s32 cella_z = ZEPHYRUM;
       f32 longitudo;

    (vacuum)c;
    CREDO_GRADUS("in montibus os est");
    si (!_primum(&regio, &cella_x, &cella_z, &os))
    {
        CREDO_VERUM(FALSUM);
        redde;
    }
    CREDO_GRADUS("cella eadem idem dat");
    CREDO_VERUM(antrum_cellae((i64)SEMEN, 1.0f, &regio, cella_x,
        cella_z, &iterum));
    CREDO_VERUM(iterum.x == os.x && iterum.z == os.z
        && iterum.semen == os.semen);
    CREDO_VERUM(os.semen != ZEPHYRUM);
    CREDO_GRADUS("os in solo stat, directio unitas est");
    CREDO_VERUM(fabs((f64)(os.y
        - terrenum_altitudo(&regio, os.x, os.z))) < 0.001);
    longitudo = os.foras_x * os.foras_x + os.foras_z * os.foras_z;
    CREDO_VERUM(longitudo > 0.999f && longitudo < 1.001f);
    CREDO_GRADUS("a tergo rupes, a fronte planum");
    CREDO_VERUM(terrenum_altitudo(&regio, os.x - os.foras_x * 5.0f,
        os.z - os.foras_z * 5.0f) > os.y + 3.0f);
    CREDO_VERUM(fabs((f64)(terrenum_altitudo(&regio,
        os.x + os.foras_x * 4.0f, os.z + os.foras_z * 4.0f) - os.y))
        < 1.2);
    CREDO_GRADUS("aversum non aptum est");
    CREDO_VERUM(!(antrum_locus_aptus(&regio, os.x, os.z, -os.foras_x,
        -os.foras_z) > 0.0f));
}

interior vacuum
_sectio_prope (
             CredoContextus* c)
{
      TerrenumRegio regio = ambulator_regio(SEMEN,
          TERRENUM_PLAGA_PINETUM);
            Piscina* piscina = piscina_generare_dynamicum(
                "antra", M * M);
     AmbulatorAntra a;
   TerrenumApertura viae[ANTRA_VICINA];
             Antrum os;
                s32 cella_x = ZEPHYRUM;
                s32 cella_z = ZEPHYRUM;

    (vacuum)c;
    si (   !_primum(&regio, &cella_x, &cella_z, &os)
        || !ambulator_antra_incipere(&a, piscina, (i64)SEMEN))
    {
        CREDO_VERUM(FALSUM);
        piscina_destruere(piscina);
        redde;
    }
    CREDO_GRADUS("cellis omnibus lectis os inter statuas est");
    CREDO_FALSUM(antra_circa_nota(&a.antra, os.x, os.z, 0.0f));
    ambulator_antra_omnia(&a, &regio, os.x, os.z);
    CREDO_VERUM(antra_quieta(&a.antra));
    CREDO_VERUM(antra_circa_nota(&a.antra, os.x, os.z, 2.0f
        * ANTRUM_CELLA));
    CREDO_FALSUM(antra_circa_nota(&a.antra, os.x, os.z, 3.0f
        * ANTRUM_CELLA));
    CREDO_FALSUM(antra_circa_nota(&a.antra, os.x + 9.0f * ANTRUM_CELLA,
        os.z, 0.0f));
    CREDO_VERUM(a.numerus >= I);
    CREDO_GRADUS("via una per os patens");
    CREDO_VERUM(ambulator_antra_aperturae(&a, viae, ANTRA_VICINA)
        == a.numerus);
    CREDO_VERUM(ambulator_antra_aperturae(&a, viae, ZEPHYRUM)
        == ZEPHYRUM);
    CREDO_GRADUS("nihil mutatur dum persona loco manet");
    CREDO_VERUM(!ambulator_antra_curare(&a, &regio, os.x, os.z));
    CREDO_GRADUS("limen personam accipit, longinquum aut altum non");
    CREDO_VERUM(ambulator_antra_propinquum(&a, os.x + os.foras_x,
        os.y, os.z + os.foras_z) != NIHIL);
    CREDO_VERUM(ambulator_antra_propinquum(&a,
        os.x + os.foras_x * 8.0f, os.y, os.z + os.foras_z * 8.0f)
        == NIHIL);
    CREDO_VERUM(ambulator_antra_propinquum(&a, os.x, os.y + 6.0f, os.z)
        == NIHIL);
    piscina_destruere(piscina);
}

/* altitudo in via @a loci @ante limen, @latus a medio */
interior f32
_in_via (
              constans Antrum* os,
    constans TerrenumApertura* a,
                          f32  ante,
                          f32  latus)
{
    redde terrenum_aperturae_altitudo(a,
        os->x + os->foras_x * ante + os->foras_z * latus,
        os->z + os->foras_z * ante - os->foras_x * latus);
}

interior vacuum
_sectio_via (
    CredoContextus* c)
{
              Antrum os;
    TerrenumApertura a;

    (vacuum)c;
    memset(&os, ZEPHYRUM, magnitudo(os));
    os.x        = 40.0f;
    os.z        = -20.0f;
    os.foras_x  = 0.6f;
    os.foras_z  = 0.8f;
    antrum_apertura(&os, &a);
    CREDO_GRADUS("porta tota et area libera sunt");
    CREDO_VERUM(_in_via(&os, &a, 0.0f, 0.0f) > 0.0f);
    CREDO_VERUM(_in_via(&os, &a, 0.0f, 1.9f) > 0.0f);
    CREDO_VERUM(_in_via(&os, &a, 0.0f, -1.9f) > 0.0f);
    CREDO_VERUM(_in_via(&os, &a, 8.0f, 0.0f) > 0.0f);
    CREDO_GRADUS("via foras latior fit");
    CREDO_VERUM(_in_via(&os, &a, 8.0f, 3.0f) > 0.0f);
    CREDO_VERUM(_in_via(&os, &a, 0.5f, 3.0f) < 0.0f);
    CREDO_GRADUS("rupes a lateribus, a tergo, longe manet");
    CREDO_VERUM(_in_via(&os, &a, 1.0f, 4.0f) < 0.0f);
    CREDO_VERUM(_in_via(&os, &a, 1.0f, -4.0f) < 0.0f);
    CREDO_VERUM(_in_via(&os, &a, -1.0f, 0.0f) < 0.0f);
    CREDO_VERUM(_in_via(&os, &a, 14.0f, 0.0f) < 0.0f);
    CREDO_GRADUS("quadratum tangitur aut non");
    CREDO_VERUM(terrenum_apertura_tangit(&a, 32.0f, -32.0f, 32.0f));
    CREDO_VERUM(!terrenum_apertura_tangit(&a, 96.0f, -32.0f, 32.0f));
    CREDO_VERUM(!terrenum_apertura_tangit(&a, 32.0f, 32.0f, 32.0f));
}

interior vacuum
_sectio_porta (
    CredoContextus* c)
{
               Piscina* piscina = piscina_generare_dynamicum(
                   "porta", M * M);
         AntrumStatuae s;
                Antrum os;
    StereometriaMatrix locatio;
    StereometriaVector ante;

    (vacuum)c;
    CREDO_GRADUS("porta et capsae solidae struuntur");
    si (!antrum_statuas_struere(&s, piscina, III))
    {
        CREDO_VERUM(FALSUM);
        piscina_destruere(piscina);
        redde;
    }
    CREDO_VERUM(s.pictura->nodorum >= I && s.gressus->nodorum >= I);
    CREDO_GRADUS("frons statuae foras spectat");
    memset(&os, ZEPHYRUM, magnitudo(os));
    os.x        = 10.0f;
    os.foras_x  = 1.0f;
    locatio     = antrum_locatio(&os);
    ante        = stereometria_punctum_transformare(locatio,
        stereometria_vector(0.0f, 0.0f, 2.0f), NIHIL);
    CREDO_VERUM(fabs((f64)(ante.x - 12.0f)) < 0.001);
    CREDO_VERUM(fabs((f64)ante.z) < 0.001);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "sedes", _sectio_sedes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "limen", _sectio_prope, NIHIL, NIHIL, NIHIL, NIHIL },
    { "viam", _sectio_via, NIHIL, NIHIL, NIHIL, NIHIL },
    { "portam", _sectio_porta, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("antrum", SECTIONES);
}
