/* sigillum_instrumentum.c - vide sigillum_instrumentum.h */
#include "sigillum_instrumentum.h"
#include "chorda_aedificator.h"
#include "friatio.h"
#include "sigillum.h"
#include <string.h>

nomen enumeratio {
    MODUS_SHA256 = 0,
    MODUS_SHA1,
    MODUS_MD5
} SigillumModus;

nomen structura {
    SigillumModus modus;
    unio {
        SigillumContextus sha256;
            SHA1Contextus sha1;
             MD5Contextus md5;
    } status;
} Digestum;

interior vacuum
_incipere (
         Digestum* digestum,
    SigillumModus  modus)
{
    digestum->modus = modus;
    commutatio (modus)
    {
        casus MODUS_SHA256:
            sigillum_incipere(&digestum->status.sha256);
            frange;
        casus MODUS_SHA1:
            sha1_initiare(&digestum->status.sha1);
            frange;
        casus MODUS_MD5:
            md5_initiare(&digestum->status.md5);
            frange;
        ordinarius:
            frange;
    }
}

interior vacuum
_addere (
         vacuum* contextus,
    constans i8* datum,
            i32  mensura)
{
    Digestum* digestum;

    digestum = (Digestum*)contextus;
    commutatio (digestum->modus)
    {
        casus MODUS_SHA256:
            sigillum_addere(&digestum->status.sha256, datum,
                (memoriae_index)mensura);
            frange;
        casus MODUS_SHA1:
            sha1_addere(&digestum->status.sha1, datum, mensura);
            frange;
        casus MODUS_MD5:
            md5_addere(&digestum->status.md5, datum, mensura);
            frange;
        ordinarius:
            frange;
    }
}

interior vacuum
_finire (
             Digestum* digestum,
    ChordaAedificator* aed)
{
    hic_manens constans character DIGITI[] = "0123456789abcdef";
                         Sigillum sigillum;
                               i8 octeti[SIGILLUM_OCTETI];
                              i32 mensura;
                              i32 i;

    mensura = ZEPHYRUM;
    commutatio (digestum->modus)
    {
        casus MODUS_SHA256:
            sigillum  = sigillum_finire(&digestum->status.sha256);
            mensura   = SIGILLUM_OCTETI;
            memcpy(octeti, sigillum.octeti, (memoriae_index)mensura);
            frange;
        casus MODUS_SHA1:
            sha1_finire(&digestum->status.sha1, octeti);
            mensura = SHA1_DIGEST_MENSURA;
            frange;
        casus MODUS_MD5:
            md5_finire(&digestum->status.md5, octeti);
            mensura = MD5_DIGEST_MENSURA;
            frange;
        ordinarius:
            frange;
    }
    per (i = ZEPHYRUM; i < mensura; i++)
    {
        chorda_aedificator_appendere_character(aed,
            DIGITI[(octeti[i] >> IV) & XV]);
        chorda_aedificator_appendere_character(aed,
            DIGITI[octeti[i] & XV]);
    }
}

interior vacuum
_queri (
     ChordaAedificator* querelae,
    constans character* via,
    constans character* causa)
{
    chorda_aedificator_appendere_literis(querelae, "sigillum: ");
    chorda_aedificator_appendere_literis(querelae, via);
    chorda_aedificator_appendere_literis(querelae, ": ");
    chorda_aedificator_appendere_literis(querelae, causa);
    chorda_aedificator_appendere_character(querelae, '\n');
}

s32
sigillum_instrumentum_exsequi (
                        integer   numerus,
    constans character* constans* verba,
                 SigillumFluxus   fluxus,
                          chorda* exitus,
                          chorda* nuntius,
                         Piscina* piscina)
{
    ChordaAedificator* lineae;
    ChordaAedificator* querelae;
        SigillumModus  modus;
              integer  primum;
              integer  i;
                  b32  nudum;
                  s32  status;

    modus   = MODUS_SHA256;
    nudum   = FALSUM;
    primum  = ZEPHYRUM;
    dum (primum < numerus && verba[primum][ZEPHYRUM] == '-')
    {
        si (strcmp(verba[primum], "-256") == ZEPHYRUM)
        {
            modus = MODUS_SHA256;
        }
        alioquin si (strcmp(verba[primum], "-1") == ZEPHYRUM)
        {
            modus = MODUS_SHA1;
        }
        alioquin si (strcmp(verba[primum], "-5") == ZEPHYRUM)
        {
            modus = MODUS_MD5;
        }
        alioquin si (strcmp(verba[primum], "-nudum") == ZEPHYRUM)
        {
            nudum = VERUM;
        }
        alioquin
        {
            redde SIGILLUM_INSTRUMENTUM_USUS;
        }
        primum++;
    }

    lineae    = chorda_aedificator_creare(piscina,
        (memoriae_index)CXXVIII);
    querelae  = chorda_aedificator_creare(piscina,
        (memoriae_index)CXXVIII);
    status  = SIGILLUM_INSTRUMENTUM_BENE;
    i       = primum;
    /* sine plagulis semel: introitus ordinarius */
    fac
    {
        constans character* via;
        constans character* titulus;
        constans character* causa;
                  Digestum  digestum;

        via      = i < numerus ? verba[i] : NIHIL;
        titulus  = via != NIHIL ? via : "-";
        causa    = "legi nequit";
        i++;
        si (   !nudum
            && (   strchr(titulus, '\\') != NIHIL
                || strchr(titulus, '\n') != NIHIL))
        {
            _queri(querelae, titulus, "via '\\' aut lineam continet");
            status = SIGILLUM_INSTRUMENTUM_NON;
            perge;
        }
        _incipere(&digestum, modus);
        si (!fluxus(via, _addere, &digestum, &causa))
        {
            _queri(querelae, titulus, causa);
            status = SIGILLUM_INSTRUMENTUM_NON;
            perge;
        }
        _finire(&digestum, lineae);
        si (!nudum)
        {
            chorda_aedificator_appendere_literis(lineae, "  ");
            chorda_aedificator_appendere_literis(lineae, titulus);
        }
        chorda_aedificator_appendere_character(lineae, '\n');
    } dum (i < numerus);

    *exitus   = chorda_aedificator_finire(lineae);
    *nuntius  = chorda_aedificator_finire(querelae);
    redde status;
}
