/* arca_orbis.h - ORBIS PROBATIONUM arcae (arca-plan-2 T5): anulus
 * fixus (octeti numerantes, numquam secretum verum), S3 fictum
 * (horreum_simulacrum.h), horreum super id cum horologio et somno
 * fictis (nihil dormit), directorium operis temporarium, et
 * ArcaSitula ex his composita.
 *
 * VECTURA INVOLUTA (T6): omnis petitio per _arca_orbis_exsequi it,
 * quae scriptiones (PUT/POST/DELETE) numerat et, si iubetur,
 *  - ante scriptionem 'uncus_ad' uncum vocat (scriptor vivus);
 *  - in scriptione 'ruina_ad' orbem NECAT: haec et omnes petitiones
 *    sequentes deficiunt (ut processus occisus), donec
 *    arca_orbis_resurgere. ruina_post: scriptio ipsa a situla
 *    PERFICITUR et solum responsum perit.
 *
 * arca_orbis_volumen: volumen temporarium cum actis et massis.
 *
 * Includens horreum_simulacrum.h NON iterum includat (hic includitur).
 * Functiones INTERIORES: includens arca_orbis_creare et
 * arca_orbis_claudere vocare debet. */
#ifndef ARCA_ORBIS_H
#define ARCA_ORBIS_H

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "filum.h"
#include "moneta.h"
#include "horreum.h"
#include "horreum_cliens.h"
#include "horreum_simulacrum.h"
#include "arca_anulus.h"
#include "arca_situla.h"
#include "volumen.h"
#include "http.h"
#include <stdio.h>
#include <string.h>

#define ARCA_ORBIS_CLAVIS_ID  "AKIDARCAEORBIS"
#define ARCA_ORBIS_SECRETUM   "SECRETUM-ORBIS-ARCAE-0123456789"
#define ARCA_ORBIS_ARCA       "01ARCA0RB1S000000000000000"

nomen structura {
     Simulacrum* simulacrum;
        Horreum* horreum;
     ArcaAnulus  anulus;
     ArcaSitula  situla;
      character  opus[CXXVIII];
    MomentumSec  tempus;
    HttpVectura  subiecta;
            i32  scripturae;
            i32  lectiones;
            i32  ruina_ad;        /* 0 = nulla */
            b32  ruina_post;
            b32  mortuus;
            i32  uncus_ad;        /* 0 = nullus */
         vacuum (*uncus)(vacuum* datum);
         vacuum* unci_datum;
} ArcaOrbis;

interior HttpResultus
_arca_orbis_exsequi (
    HttpPetitio* petitio,
        Piscina* p,
         vacuum* datum)
{
           ArcaOrbis* o      = (ArcaOrbis*)datum;
    HttpPetitioVisus  visus  = http_petitio_visus(petitio);
        HttpResultus  defectus;
                 b32  scribit = visus.methodus == HTTP_PUT
                             || visus.methodus == HTTP_POST
                             || visus.methodus == HTTP_DELETE;

    memset(&defectus, ZEPHYRUM, magnitudo(defectus));
    defectus.error             = HTTP_ERROR_CONNEXIO;
    defectus.error_descriptio  = chorda_ex_literis("orbis mortuus", p);
    si (o->mortuus)
    {
        redde defectus;
    }
    si (!scribit)
    {
        o->lectiones++;
        redde o->subiecta.exsequi(petitio, p, o->subiecta.datum);
    }
    o->scripturae++;
    si (o->uncus && o->scripturae == o->uncus_ad)
    {
        o->uncus(o->unci_datum);
    }
    si (o->ruina_ad != ZEPHYRUM && o->scripturae == o->ruina_ad)
    {
        o->mortuus = VERUM;
        si (o->ruina_post)
        {
            (vacuum)o->subiecta.exsequi(petitio, p, o->subiecta.datum);
        }
        redde defectus;
    }
    redde o->subiecta.exsequi(petitio, p, o->subiecta.datum);
}

interior vacuum
arca_orbis_resurgere (
    ArcaOrbis* o)
{
    o->mortuus   = FALSUM;
    o->ruina_ad  = ZEPHYRUM;
}

/* volumen temporarium cum 'acta' actis (cum acto creationis) et
 * 'massae' massis: massae primae per plagulas conditas (actum et
 * massa quaeque), reliqua acta nuda. NIHIL si vitium aut acta <
 * massae + I. Vocator claudit. */
interior Volumen*
arca_orbis_volumen (
    Piscina* p,
        i32  acta,
        i32  massae)
{
      Volumen* v = volumen_temporarium(p, "arca_orbis");
    character  via[LXIV];
    character  datum[LXXX];
          i32  k;
          b32  bene = v != NIHIL && acta >= massae + I;

    bene = bene && volumen_transactionem_incipere(v);
    per (k = ZEPHYRUM; bene && k < massae; k++)
    {
        sprintf(via, "massae/%u.txt", (insignatus integer)k);
        sprintf(datum, "contentum massae %u orbis arcae",
            (insignatus integer)k);
        bene = volumen_plagulam_condere(v, chorda_ex_literis(via, p),
            chorda_ex_literis(datum, p), "genita");
    }
    dum (bene && volumen_seq_ultimum(v) < (s64)acta)
    {
        sprintf(datum, "{\"n\":\"%ld\"}",
            (longus)volumen_seq_ultimum(v) + I);
        bene = volumen_actum_appendere(v, "nota.scripta",
            chorda_ex_literis(datum, p)) > ZEPHYRUM;
    }
    bene = bene && volumen_transactionem_committere(v);
    si (!bene && v)
    {
        volumen_claudere(v);
        v = NIHIL;
    }
    redde v;
}

interior MomentumSec
_arca_orbis_nunc (
    vacuum* datum)
{
    redde ((ArcaOrbis*)datum)->tempus;
}

interior vacuum
_arca_orbis_dormire (
    vacuum* datum,
       i32  ms)
{
    (vacuum)datum;
    (vacuum)ms;
}

/* anulus fixus cum 'magistrae' magistris: octeti numerantes */
interior vacuum
arca_orbis_anulum_fingere (
    ArcaAnulus* a,
           i32  magistrae)
{
    i32 j;
    i32 k;

    memset(a, ZEPHYRUM, magnitudo(*a));
    memcpy(a->arca, ARCA_ORBIS_ARCA, XXVI);
    per (k = ZEPHYRUM; k < ARCA_CLAVIS; k++)
    {
        a->nomina[k] = (i8)(0xA0 + k);
    }
    a->numerus = magistrae;
    per (j = ZEPHYRUM; j < magistrae; j++)
    {
        per (k = ZEPHYRUM; k < ARCA_CLAVIS; k++)
        {
            a->magistrae[j][k] = (i8)(((j + I) * XVI + k) & 0xff);
        }
    }
}

/* orbis novus; FALSUM si directorium operis non creatur */
interior b32
arca_orbis_creare (
    ArcaOrbis* o,
      Piscina* p)
{
        HorreumConfiguratio configuratio;
               HorreumError error;
    HorreumClientisOptiones optiones;
                  character signum[MONETA_NANOID_PLAGULAE_MENSURA];

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->tempus      = SIMULACRUM_TEMPUS;
    o->simulacrum  = simulacrum_creare(chorda_ex_literis(
        ARCA_ORBIS_CLAVIS_ID, p), chorda_ex_literis(ARCA_ORBIS_SECRETUM,
        p), chorda_ex_literis("us-east-1", p), p);
    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    configuratio.provisor   = "generic";
    configuratio.terminus   = chorda_ex_literis(
        "http://simulacrum.invalid", p);
    configuratio.regio   = chorda_ex_literis("us-east-1", p);
    configuratio.situla  = chorda_ex_literis(SIMULACRUM_SITULA, p);
    configuratio.clavis_id  = chorda_ex_literis(ARCA_ORBIS_CLAVIS_ID,
        p);
    configuratio.secretum  = chorda_ex_literis(ARCA_ORBIS_SECRETUM, p);
    o->horreum             = horreum_creare(&configuratio, &error, p);
    si (!o->horreum)
    {
        redde FALSUM;
    }
    /* generic nihil probatum habet: orbis omnia permittit, ne codex
     * arcae umquam periculum_accipere ponat */
    horreum_omnia_permittere(o->horreum);
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    o->subiecta               = simulacrum_vectura(o->simulacrum);
    optiones.vectura.exsequi  = _arca_orbis_exsequi;
    optiones.vectura.datum    = o;
    optiones.nunc             = _arca_orbis_nunc;
    optiones.dormire          = _arca_orbis_dormire;
    optiones.datum            = o;
    optiones.semen            = VII;
    horreum_cliens_parare(o->horreum, &optiones, p);
    arca_orbis_anulum_fingere(&o->anulus, I);
    (vacuum)moneta_nanoid_plagulae(signum);
    sprintf(o->opus, "/tmp/arca_opus_%s", signum);
    si (!filum_directorium_creare(o->opus))
    {
        redde FALSUM;
    }
    o->situla.horreum  = o->horreum;
    o->situla.situla   = chorda_ex_literis(SIMULACRUM_SITULA, p);
    o->situla.arca     = chorda_ex_literis(ARCA_ORBIS_ARCA, p);
    o->situla.anulus   = &o->anulus;
    o->situla.opus     = o->opus;
    redde VERUM;
}

/* aditus quibus non omnis includens eget (ne -Wunused-function
 * clamet): arca_orbis_claudere tabulam tangit */
nomen structura {
     vacuum (*resurgere)(ArcaOrbis* o);
    Volumen* (*volumen)(Piscina* p, i32 acta, i32 massae);
     vacuum (*anulum_fingere)(ArcaAnulus* a, i32 magistrae);
} ArcaOrbisAditus;

hic_manens constans ArcaOrbisAditus arca_orbis_aditus = {
    arca_orbis_resurgere,
    arca_orbis_volumen,
    arca_orbis_anulum_fingere
};

interior vacuum
arca_orbis_claudere (
    ArcaOrbis* o)
{
    (vacuum)arca_orbis_aditus.resurgere;
    si (o->simulacrum)
    {
        simulacrum_claudere(o->simulacrum);
    }
    si (o->opus[ZEPHYRUM])
    {
        (vacuum)filum_arborem_delere(o->opus);
    }
    arca_anulum_delere(&o->anulus);
}

#endif /* ARCA_ORBIS_H */
