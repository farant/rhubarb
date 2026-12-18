/*
 * statua_pictrix.h - statuae locatae per machinam graphicam: eadem
 * pictura quam statua_scaenam_pingere_oculo programmate facit
 * (project-specs/pictura-gpu-spec.md, gradus III)
 *
 * INTROITUS idem est ac pictoris programmati: tabula StatuaLocata et
 * StatuaOculus. Ex eis quoque quadro tabula pictionum fit (data
 * plana) quae pictrici datur.
 *
 * PICTURA EADEM: claritas plana per triangulum ex normali faciei
 * (STATUA_LUX_FUNDI, lux oculi), pixelum texturae proximum, involutio
 * materiae, limen alpha, tergum excisum nisi materia bilateralis,
 * matrix speculans. Margines triangulorum pixelo uno differre possunt
 * (machina aliter rotundat); fundus non pingitur - vocans metam
 * purgat.
 *
 * PRAEPARATIO (regula VIII): statua ante picturam paratur
 * (statua_pictrix_parare): vertices et indices in machinam eunt,
 * texturae quoque. Res per CONTENTUM agnoscuntur (friatio): duae
 * statuae cum eisdem verticibus copias communes habent, duae cum
 * eadem textura texturam unam. Locata cuius statua parata non est
 * NON pingitur et numeratur (imparatae) - error non est: sic statua
 * dum paratur abesse potest.
 *
 * Statua parata vivere et immutata manere debet donec dimittitur:
 * materiae, nodi et partes eius quoque quadro leguntur.
 *
 * Ubi pictrix corpus non habet (pictrix_creare NIHIL),
 * statua_pictrix_creare NIHIL reddit.
 */

#ifndef STATUA_PICTRIX_H
#define STATUA_PICTRIX_H

/* <aedilis corpus="lib/statua_pictrix.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "pictrix.h"

#define STATUA_PICTRIX_STATUAE_MAXIMAE   CCLVI
#define STATUA_PICTRIX_TEXTURAE_MAXIMAE  DXII
#define STATUA_PICTRIX_HOROLOGIUM        XV    /* locus horologii
                                                * pictricis quem
                                                * pingere occupat */

nomen structura StatuaPictrix StatuaPictrix;

nomen structura {
    i32 pictiones;      /* partes machinae datae */
    i32 pictae;         /* quas pictrix pinxit (minus: error usus) */
    i32 praeteritae;    /* partes extra visum (sphaerae locatae) */
    i32 imparatae;      /* locatae quarum statua parata non est */
    i32 nimiae;         /* partes ultra pictionum maximum omissae */
} StatuaPictrixNumeri;

/*
 * statua_pictrix_creare - apparatus et truncos semel creare
 *
 * @pictionum_maximum: partes per quadrum summum; ultra id omittuntur
 *                     et numerantur
 *
 * Redde: NIHIL si pictrix aut piscina NIHIL, maximum ZEPHYRUM, memoria
 * deficit aut machina res negat
 */
StatuaPictrix*
statua_pictrix_creare (
    Piscina* piscina,
    Pictrix* pictrix,
        i32  pictionum_maximum);

/* Omnes res suas in machina solvit (statuas paratas quoque). Ante
 * pictrix_destruere vocanda. */
vacuum
statua_pictrix_destruere (
    StatuaPictrix* sp);

/*
 * statua_pictrix_parare - statuam finitam in machinam ferre
 *
 * Iam parata: nihil fit, VERUM. Statua sine verticibus aut sine
 * indicibus paratur sine copiis (nihil pinget).
 *
 * Redde: FALSUM si argumenta NIHIL, tabulae plenae aut machina negat
 * (tunc nihil huius statuae manet)
 */
b32
statua_pictrix_parare (
      StatuaPictrix* sp,
    constans Statua* statua);

/* Statuam dimittere: res quas nulla alia statua parata tenet
 * solvuntur. Non parata: nihil fit. */
vacuum
statua_pictrix_dimittere (
      StatuaPictrix* sp,
    constans Statua* statua);

/* Omnes statuas paratas dimittere, statuis ipsis NON lectis: pro
 * vocante cuius statuae iam mortuae sunt (piscina earum vacata) */
vacuum
statua_pictrix_omnes_dimittere (
    StatuaPictrix* sp);

b32
statua_pictrix_parata (
    constans StatuaPictrix* sp,
           constans Statua* statua);

/* Res in machina vivae post communionem: paria copiarum (vertices et
 * indices) et texturae */
i32
statua_pictrix_geometriae (
    constans StatuaPictrix* sp);

i32
statua_pictrix_texturae (
    constans StatuaPictrix* sp);

/*
 * statua_pictrix_pingere - locatas oculo dato in visum currentem
 * pictricis pingere (inter pictrix_quadrum_incipere et
 * pictrix_praesentare; visus per pictrix_visum_ponere)
 *
 * @latitudo, @altitudo: mensura visus in pixelis - ratio proiectionis
 *                       et iudicium partium extra visum
 * @numeri: NIHIL licet
 *
 * Redde: FALSUM (nihil pingitur) si argumenta NIHIL, oculus
 * invalidus, mensura ZEPHYRUM, aut locata sine statua aut sine
 * matricibus
 */
b32
statua_pictrix_pingere (
            StatuaPictrix* sp,
    constans StatuaLocata* locatae,
                      i32  numerus,
    constans StatuaOculus* oculus,
                      i32  latitudo,
                      i32  altitudo,
      StatuaPictrixNumeri* numeri);

#endif /* STATUA_PICTRIX_H */
