/* harena_pictura.h - PICTURA harenae: ex statu pugnae in indicem
 * scaenae
 *
 * Conclave semel struitur; personae ex plagulis GLB, limax ex figura
 * plastica. Positura quaeque ex actu et tempore eius legitur: tempus
 * cycli per partes ita aptatur, ut ictus picturae et ictus pugnae
 * semper simul cadant, quicumque numeri in tabula stent.
 *
 * ORNATUS (scintillae, pulvis, quassatio, oculus sequens) hic vivit,
 * non in pugna: harena_picturam_gradui post gradum quemque eventus
 * accipit. Cursus idem picturam eandem dat.
 */
#ifndef HARENA_PICTURA_H
#define HARENA_PICTURA_H

/* <aedilis corpus="lib/harena_pictura.c"/> */

#include "latina.h"
#include "heros_sagittarius.h"
#include "chorda.h"
#include "harena_mores.h"
#include "personae_ludi.h"
#include "piscina.h"
#include "pugna.h"
#include "statua.h"
#include "statua_glb.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"


nomen structura HarenaPictura HarenaPictura;

/* formae particularum */
nomen enumeratio {
    HARENA_FRUSTUM_LIMACIS = ZEPHYRUM,
    HARENA_FRUSTUM_SCINTILLAE,
    HARENA_FRUSTUM_STELLAE,
    HARENA_FRUSTUM_SPORAE,
    HARENA_FRUSTUM_LAPIDIS,
    HARENA_FRUSTUM_GLACIEI,
    HARENA_FRUSTUM_FLAMMAE,            /* ascendunt */
    HARENA_FRUSTUM_FULGORIS,
    HARENA_FRUSTUM_NEBULAE,            /* vapor densus erumpens */
    HARENA_FRUSTUM_FAVILLAE,           /* a rotis, iacentes */
    HARENA_FRUSTUM_PULVERIS            /* vapor, non forma */
} HarenaFrustum;

/* @personae: fructus legendi (statua NIHIL: forma prima), HARENAE_
 * PERSONAE numero, vivant dum pictura. @bestiae: textus
 * figurarum plasticarum, PUGNA_GENERA numero. NIHIL si
 * memoria deest aut figura prava est */
HarenaPictura*
harena_pictura_creare (
                   Piscina* piscina,
    constans StatuaFructus* personae,
           constans chorda* bestiae,
    constans StatuaFructus* spora);

/* creaturas, cum omnibus tincturis suis, statim in machinam fert: aliter
 * quaeque in quadro quo primum videtur feretur, quod tum haeret.
 * FALSUM: tabulae plenae (pictura tamen iterum conabitur) */
b32
harena_picturam_praeparare (
    constans HarenaPictura* pictura,
             StatuaPictrix* sp);

/* locus alius pro conclavi: res eius quoque quadro in indicem
 * addit. @mundi: secundae */
nomen vacuum (*HarenaLocator) (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi);

/* @locator NIHIL: conclave (initio) */
vacuum
harena_picturam_locum_ponere (
    HarenaPictura* pictura,
    HarenaLocator  locator,
           vacuum* datum);

/* lux scaenae ultimo mutanda, cum index iam plenus est (harena_lumen.h);
 * NIHIL (initio): lux solita */
nomen vacuum (*HarenaIlluminator) (
                    vacuum* datum,
    constans StatuaLocatae* index,
                       f32  mundi,
          StatuaPictrixLux* lux);

vacuum
harena_picturam_lucem_ponere (
        HarenaPictura* pictura,
    HarenaIlluminator  illuminator,
               vacuum* datum);
/* ex HarenaLocator, quadro quoque: manus figurae domi factae arcum
 * sequuntur. Sine vocatione: habitus nullus */
vacuum
harena_picturam_arcum_ponere (
          HarenaPictura* pictura,
                    i32  athleta,
    constans HerosArcus* arcus);

/* statua personae @athletae hoc quadro; @scala: ab unitatibus eius ad
 * mundum. NIHIL extra fines */
constans Statua*
harena_picturae_statua (
    constans HarenaPictura* pictura,
                       i32  athleta,
                       f32* scala);

/* oculus a latere, plano z obversus: x dextrorsum, y sursum */
nomen structura {
    f32 x;               /* medium picturae */
    f32 y;
    f32 z;               /* planum quod spectatur */
    f32 distantia;
    f32 inclinatio;      /* gradus sub horizonte */
    f32 campus;          /* angulus verticalis */
    b32 sine_solo;       /* locus et infra y = 0 iacet: frusta illuc
                          * cadunt, non in solo plano sistunt */
    f32 gyrus;           /* gradus circa medium: 0 a latere, 90 a tergo
                          * (x in profundum fertur, z dextrorsum) */
    f32 tenebrae;        /* 0 .. 1: longinqua in tenebris evanescunt */
} HarenaOculusLateralis;

/* pro oculo obliquo, donec NIHIL ponitur. Copiatur: ante quadrum
 * quodque iterum ponatur */
vacuum
harena_picturam_a_latere (
                     HarenaPictura* pictura,
    constans HarenaOculusLateralis* oculus);

/* oculus liber in mundo, ut post vehiculum. Gyrus radiani: directio
 * (sin, cos) in plano (x, z), ut ante_x, ante_z */
nomen structura {
    StereometriaVector locus;
                   f32 gyrus;
                   f32 inclinatio;          /* gradus sub horizonte */
                   f32 campus;
                   f32 umbrarum_distantia;
                   f32 nebula[III];         /* et caelum ipsum */
                   f32 nebulae_densitas;
} HarenaOculusLiber;

#define HARENA_PICTURAE_OCULI  II

/* pro oculo obliquo et laterali, donec @numerus ZEPHYRUM ponitur.
 * Copiantur. Duo: fenestra in partem superam et inferam dividitur */
vacuum
harena_picturam_libere (
                 HarenaPictura* pictura,
    constans HarenaOculusLiber* oculi,
                           i32  numerus);

#define HARENA_PICTURAE_SEDENTES VI

/* persona quaevis quolibet loco, stans, ex HarenaLocator vocanda.
 * @sedes: memoria positurae, 0 .. HARENA_PICTURAE_SEDENTES. @locus:
 * pedes; inclinationes licent */
vacuum
harena_picturam_personam_locare (
                  HarenaPictura* pictura,
                  StatuaLocatae* index,
                            i32  sedes,
                            i32  persona,
    constans StereometriaMatrix* locus,
                            f32  tempus);

/* EFFIGIES: persona @persona viva, caput et umeri, super quadrum iam
 * pictum in rectangulum fenestrae (pixela metae). Fundum non pingit;
 * quod rectangulum excedit praeciditur. @loquitur: caput movetur. Post
 * harena_pictura_pingere et ante pictrix_praesentare. FALSUM: pingi non
 * potest */
b32
harena_picturam_effigiem_pingere (
    HarenaPictura* pictura,
    StatuaPictrix* sp,
          Pictrix* pictrix,
              i32  persona,
              f32  tempus,
              b32  loquitur,
              i32  x,
              i32  y,
              i32  latitudo,
              i32  altitudo);

/* persona athletae in quadro ultimo picto (index personae) */
i32
harena_picturae_persona (
    constans HarenaPictura* pictura,
                       i32  athleta);

/* athletae nec pinguntur nec quidquid eorum */
vacuum
harena_picturam_athletas_celare (
    HarenaPictura* pictura,
              b32  celantur);

/* unus tantum: nec ipse nec umbra eius nec vestigium. Initio nemo */
vacuum
harena_picturam_athletam_celare (
    HarenaPictura* pictura,
              i32  athleta,
              b32  celatur);

/* foramen in solo (fauces_pictura.h): intra circulum materiae
 * perforabiles non pinguntur. @radius ZEPHYRUM (initio): nullum */
vacuum
harena_picturam_fauces_ponere (
    HarenaPictura* pictura,
              f32  x,
              f32  z,
              f32  radius);

/* VERUM: oculus athletam primum solum sequitur (alter commilito est),
 * non medium amborum */
vacuum
harena_picturam_primum_sequi (
    HarenaPictura* p,
              b32  solum);

/* oculus ad (x, z) parte @pars 0 .. I trahitur, ultra athletas; 0
 * (initio): solos athletas spectat */
vacuum
harena_picturae_focum_ponere (
    HarenaPictura* pictura,
              f32  x,
              f32  z,
              f32  pars);

/* favillae a rota in ferro: retro (-x) et sursum ab (x, y, z), motu
 * @impetus (III) eius unde exeunt pars earum additur */
vacuum
harena_picturam_favillas_iacere (
    HarenaPictura* pictura,
              f32  x,
              f32  y,
              f32  z,
              i32  numerus,
     constans f32* impetus);

/* figura @lusor-is demissa tenetur (sub trabe) donec FALSUM */
vacuum
harena_picturam_demittere (
    HarenaPictura* pictura,
              i32  lusor,
              b32  demissus);

/* ornatus quem vocans ipse addit, ut ex eventibus pugnae */
vacuum
harena_picturam_spargere (
    HarenaPictura* pictura,
    HarenaFrustum  genus,
              f32  x,
              f32  y,
              f32  z,
              i32  numerus,
              f32  celeritas,
              f32  mensura,
              f32  vita);

/* oculus tremit; vis 0.05 levis, 0.25 magna */
vacuum
harena_picturam_quatere (
    HarenaPictura* pictura,
              f32  vis);

/* statua eadem, materiis tinctis: @pars 0 color suus, I color datus.
 * Vertices communes sunt. @lucet: lucem neglegit. NIHIL si memoria
 * deest */
constans Statua*
harena_statuam_tingere (
            Piscina* piscina,
    constans Statua* statua,
                f32  rubrum,
                f32  viride,
                f32  caeruleum,
                f32  pars,
                b32  lucet);

/* athleta pallidus ipse lucet: creaturae eum non vident, lusor videt */
vacuum
harena_picturam_spectrum_ponere (
    HarenaPictura* pictura,
              i32  athleta,
              b32  spectrum);

/* punctum mundi in fenestra: @pars_x, @pars_y 0 .. 1 a sinistro summo.
 * Inversa harena_picturae_punctum. FALSUM: post oculum, oculus alius */
b32
harena_picturae_proiectum (
    constans HarenaPictura* pictura,
      constans HarenaMores* mores,
                       f32  x,
                       f32  y,
                       f32  z,
                       f32  aspectus,
                       f32* pars_x,
                       f32* pars_y);

/* ornatus et oculus ad initium pugnae */
vacuum
harena_picturam_incipere (
       HarenaPictura* pictura,
      constans Pugna* pugna,
constans HarenaMores* mores);

/* post gradum quemque */
vacuum
harena_picturam_gradui (
          HarenaPictura* pictura,
         constans Pugna* pugna,
    constans PugnaMores* pugnae,
   constans HarenaMores* mores);

/* directio schirmi in mundum */
vacuum
harena_directio_mundi (
     f32  dextrorsum,
     f32  sursum,
     f32* x,
     f32* z);

/* punctum schirmi (@dextrorsum, @sursum: -1 .. 1 a medio) ad planum
 * altitudinis @y in mundo, oculo obliquo ut ultimo picto. FALSUM
 * (nihil scriptum): oculus a latere, aut planum non videtur */
b32
harena_picturae_punctum (
    constans HarenaPictura* pictura,
      constans HarenaMores* mores,
                       f32  dextrorsum,
                       f32  sursum,
                       f32  aspectus,
                       f32  y,
                       f32* x,
                       f32* z);

/* athletae vestes laxas gerant (pannus_lusoris.h): sola pictura. Sine
 * hac vocatione rigidae manent */
vacuum
harena_picturam_vestire (
    HarenaPictura* pictura);

/* vestes laxas reddit; post harena_picturam_vestire, ante finem
 * pictricis. @pictura NIHIL licet */
vacuum
harena_picturam_exuere (
    HarenaPictura* pictura,
    StatuaPictrix* sp);

/* scaenam totam pingere, inter pictrix_quadrum_incipere et
 * praesentare. @prior: status gradus prioris; @pars 0 .. 1 inter
 * eos. @personae_index: index personae cuiusque athletae */
b32
harena_pictura_pingere (
          HarenaPictura* pictura,
          StatuaLocatae* index,
          StatuaPictrix* sp,
         constans Pugna* pugna,
         constans Pugna* prior,
    constans PugnaMores* pugnae,
   constans HarenaMores* mores,
           constans i32* personae_index,
                    f32  pars,
                    i32  latitudo,
                    i32  altitudo);

/* numeri quadri ultimi picti: nimiae et imparatae pictae non sunt.
 * NIHIL si pictura NIHIL */
constans StatuaPictrixNumeri*
harena_picturae_numeri (
    constans HarenaPictura* pictura);

/* oculus quadri ultimi picti: quae post scaenam super capita scribuntur.
 * NIHIL si nihil pictum est aut oculi duo erant */
constans StatuaOculus*
harena_picturae_oculus (
    constans HarenaPictura* pictura);

#endif /* HARENA_PICTURA_H */
