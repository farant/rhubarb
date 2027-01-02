/* ambulator_nexus_conclavia.c - vide ambulator_nexus_conclavia.h */

#include "ambulator_nexus_conclavia.h"
#include "ambulator_cursus.h"
#include "ambulator_optiones.h"
#include <stdio.h>
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-conclavia", OPTIO_LONGUS,
      offsetof(OptionesConclavium, conclavia),
      "0", "5", "1", "N",
      "open houses; 2 to 5 are tests" }
};

OptionesPars
ambulator_nexus_conclavia_optiones (
    OptionesConclavium* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    pars.titulus  = "Houses";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

vacuum
ambulator_nexus_conclavia_parare (
                     Cursus* cursus,
          constans Optiones* optiones,
               OppidumMunia* munia,
             OppidumMateria* materia)
{
    OppidumRete* rete;
            s32  k;

    cursus->conclavium_modus = (i32)optiones->conclavia.conclavia;
    si (!optiones->conclavia.conclavia || !munia)
    {
        redde;
    }
    rete = oppidum_rete_nudum_struere(cursus->piscina,
        cursus->oppidum.oppidum);
    cursus->munia         = munia;
    cursus->conclaviorum  = oppidum_conclavia_legere(
        cursus->oppidum.oppidum, rete, munia, cursus->conclavia,
        CONCLAVIA_MAXIMA);
    cursus->conclavis_texturae.lapis   = &materia->opus;
    cursus->conclavis_texturae.lignum  = &materia->lignum;
    cursus->conclavis_texturae.tectorium =
        &cursus->conclavis_tectorium;
    per (k = ZEPHYRUM; k < cursus->conclaviorum; k++)
    {
        OppidumConclave* q = &cursus->conclavia[k];
                    f32  p[III];

        oppidum_retis_locus(&cursus->oppidum, q->x, q->y, q->z, p);
        /* hinc directio ianuae in mundo est, locus adhuc in oppido */
        oppidum_loci_directionem(&cursus->oppidum, &q->d_x, &q->d_z);
        imprimere("ambulator: conclave %d: ianua %.2f %.2f %.2f, ante"
            " eam %.2f %.2f\n", (integer)k, (duplex)p[ZEPHYRUM],
            (duplex)p[I], (duplex)p[II], (duplex)p[ZEPHYRUM] + 2.0
                * (duplex)q->d_x / (duplex)OPPIDUM_RETIS_DIRECTIO,
            (duplex)p[II] + 2.0 * (duplex)q->d_z
                / (duplex)OPPIDUM_RETIS_DIRECTIO);
    }
}

vacuum
ambulator_nexus_conclavia_agere (
    Cursus* cursus,
       s64  ms)
{
    si (cursus->conclave_exeundum)
    {
        redde;
    }
    si (!ambulator_conclave_agere(cursus->conclave, ms))
    {
        cursus->conclave_exeundum  = VERUM;
        cursus->velum_celere       = VERUM;
        cursus->veli_status        = VELUM_CLAUDITUR;
    }
}

vacuum
ambulator_nexus_conclavia_texturis_fidere (
    Cursus* cursus)
{
    constans TexturaGenita* t[III];
                       s32  k;

    t[ZEPHYRUM]  = cursus->conclavis_texturae.lapis;
    t[I]         = cursus->conclavis_texturae.lignum;
    t[II]        = cursus->conclavis_texturae.tectorium;
    per (k = ZEPHYRUM; k < III; k++)
    {
        (vacuum)statua_pictrix_imagini_fidere(cursus->pro.sp,
            &t[k]->color);
        (vacuum)statua_pictrix_imagini_fidere(cursus->pro.sp,
            &t[k]->normales);
        (vacuum)statua_pictrix_imagini_fidere(cursus->pro.sp,
            &t[k]->physica);
    }
}

vacuum
ambulator_nexus_conclavia_bullam_tacere (
              Cursus* cursus,
    ModeramenNotitia* notitia)
{
    i32 signum = (i32)I << MODERAMEN_BULLA_INFERA;

    si (notitia->genus != MODERAMEN_NOTITIA_MUTATA)
    {
        redde;
    }
    si (!(notitia->lectio.bullae & signum))
    {
        cursus->bulla_intus = FALSUM;
    }
    si (cursus->bulla_intus)
    {
        notitia->lectio.bullae ^= signum;
    }
}
