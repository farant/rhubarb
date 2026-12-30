/* officina_machinula.h - Machinula: interpres medullae (M2b)
 *
 * DECISUS (officina-m2-interview.md):
 * - LATITUDO (Q4): canonicum-in-scriptura - omnis operatio verbum
 *   PLENUM 64-bit scribit, extensum per signum suffixi (movere.s32
 *   signum extendit, legere.i8 zephyrum); f64 = figura bitorum;
 *   f32 = figura 32-bit zephyrum-extensa. Lectiones registrorum
 *   verbum UT EST sumunt (productori creditur); immediata in
 *   lectione canonicantur. Pons variadicus verba plana legit.
 * - Dispensatio commutatione (C89 -pedantic goto computatum vetat;
 *   tectum ad M5).
 * - RECORDATOR VOLATUS SEMPER ACTIVUS (Q16): anulus figurarum
 *   (functio/index planus); relatio halitus in quovis exitu
 *   abnormali: positio + stiva vocationum + cauda anuli, cum
 *   via:linea per lineas distillatas, ad stderr (registra NON in
 *   relatione - inspectio per vindicem, M3; auditum milliarii
 *   commentum mendax correxit).
 * - Probatio stivae explicita in vocare (Q10): fractura = halitus
 *   honestus.
 * - Aedificata: tabula statica interna (Q11; series publica ad M4);
 *   OMNES vocationes per CANALEM UNUM (_aedificatum_vocare - sedes
 *   memoriae/reddendi v2 nominata, Q12). Ligatio: decipulae notae
 *   in AEDIFICATUM rescribuntur (signum solum, in situ).
 * - exit = vexillum halitus (sine longjmp); redde principalis =
 *   status processus.
 * - sistere exsecutum = halitus cum causa + positione (+relatio).
 *
 * Numeratores (diagnostica #5): per-operationem, vocationes,
 * aedificata, apex stivae - statio tabularum saltus his decernitur.
 */

#ifndef OFFICINA_MACHINULA_H
#define OFFICINA_MACHINULA_H

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "officina_medulla.h"
#include "officina_regio.h"
#include "officina_conexio.h"

#include <stdio.h>   /* FILE (ansam_ponere - sutura capturae M4b) */

nomen enumeratio {
    MACHINULA_BENE = 0,       /* redde ex initio aut exit vocatum */
    MACHINULA_SISTERE,        /* sistere exsecutum (causa) */
    MACHINULA_DECIPULA,       /* symbolum insolutum vocatum */
    MACHINULA_VITIUM,         /* stiva/memoria/vocatio insana */
    MACHINULA_PAUSA,          /* punctum tactum - resumabile
                               * (pergere; positio intacta, M3) */
    MACHINULA_RECUSATIO       /* aedilis in modo sessionis recusatus
                               * (M4b - politica, non defectus) */
} MachinulaExitusGenus;

/* vexilla recusationum (M4b sessio: determinismus replicationis).
 * custos: officina.h amalgami eadem valoribus arabicis definit */
#ifndef MACHINULA_RECUSARE_SCRIPTURAS
#define MACHINULA_RECUSARE_SCRIPTURAS  I    /* fopen w/a, remove... */
#define MACHINULA_RECUSARE_TEMPUS      II   /* time/clock/gettimeofday,
                                             * nanosleep */
#define MACHINULA_RECUSARE_INITUM      IV   /* lectiones stdin */
#define MACHINULA_RECUSARE_PROCESSUS   VIII /* fork, waitpid, kill,
                                             * _exit, getpid (M5b I.3) */
#define MACHINULA_RECUSARE_DESCRIPTORES XVI /* open, close, read,
                                             * write, pipe, dup2,
                                             * fcntl, poll (M5b II.5):
                                             * descriptor crudus
                                             * status est quem
                                             * replicatio non
                                             * reddit */
#endif

nomen structura {
       s32 genus;             /* MachinulaExitusGenus */
       s64 codex;             /* valor redditus / codex exitus */
    chorda nuntius;           /* causa/titulus/vitium (vacua BENE) */
} MachinulaExitus;

nomen structura Machinula Machinula;

/* ligat aedificata (decipulae notae -> AEDIFICATUM in situ) et
 * cellas (ansae/errno) capit; NIHIL si quid deest */
Machinula*
machinula_creare (
    Piscina* piscina,
    Conexio* conexio,
      Regio* regio);

/* lineae distillatae pro relatione halitus (NIHIL licet - positio
 * tunc sine via:linea) */
vacuum
machinula_lineas_praebere (
                 Machinula* machinula,
                       s32  modulus_index,
    constans MedullaLineae* lineae);

/* M4b sessio: flumina norma redirigere (ansa 0/1/2; NIHIL =
 * flumen hospitis ordinarium restitutum). Sutura capturae actorum. */
vacuum
machinula_ansam_ponere (
    Machinula* machinula,
          s32  ansa,
         FILE* plagula);

/* M4b sessio: vexilla recusationum ponere (MACHINULA_RECUSARE_*;
 * 0 = omnia licita). Aedilis recusatus = halitus RECUSATIO. */
vacuum
machinula_recusationes_ponere (
    Machinula* machinula,
          i32  vexilla);

/* M5b I.3: VERUM in processu qui latus PROLIS fork interpretati est
 * (fork per hanc machinulam vocatum 0 reddidit). Signum numquam
 * purgatur - nec currere nec aperire id tollunt; proles prolis
 * etiam proles. Hospes eo utitur ut halitum in prole honeste finiat
 * (cursor, M5b I.4). Machinula ALTERA eiusdem processus signum non
 * habet. */
b32
machinula_est_proles (
    constans Machinula* machinula);

/* M5b I.2: etiam directoria per opendir aperta et relicta claudit. */
/* M4b: ansae 3+ (plagulae fopen programmatis) claudere - hygiene
 * demolitionis generationis (C6; fd non effluunt) */
vacuum
machinula_ansas_claudere (
    Machinula* machinula);

/* functionem nominatam currit (functio sine parametris aut
 * parametra zephyro implentur); status stivae/halitus purgatur -
 * currere iterabile, globalia region PERSISTUNT */
MachinulaExitus
machinula_currere (
    Machinula* machinula,
       chorda  titulus_functionis);

/* idem cum VALORIBUS datis: verba canonica LXIV, ordine parametrorum
 * (f64 ut figura bitorum; f32 ut figura XXXII bitorum). 'numerus'
 * numero parametrorum aequalis sit - aliter halitus VITIUM. Mundus
 * inter cursus manet: hospes functionem eandem saepe vocare potest. */
MachinulaExitus
machinula_currere_cum (
       Machinula* machinula,
          chorda  titulus_functionis,
    constans i64* argumenta,
             s32  numerus);

/* ARGUMENTA PROGRAMMATIS: posthac 'main', quotiens currit aut
 * aperitur, argc = numerus et argv = vectorem textuum accipit, fine
 * NIHIL (C89 5.1.2.2.1). Textus in globalia regionis copiantur:
 * programma eos mutare potest, liberare non potest. Vector semel hic
 * conditur - cursus alter eiusdem mundi mutata videt. Sine hac
 * vocatione argc et argv zephyra sunt. argumenta[0] titulus
 * programmatis sit. FALSUM si spatium deest (priora manent). */
b32
machinula_argumenta_programmatis_ponere (
                      Machinula* machinula,
                            i32  numerus,
    constans character* constans* argumenta);

/* MODUS: cursus quisque (currere, currere_cum, pergere) post tot
 * instructiones halitu VITIUM sistitur; numero, non tempore, ergo
 * cursus iteratus idem manet. ZEPHYRUM (ordinarius) = sine modo.
 * Functio nativa non numeratur. */
vacuum
machinula_modum_ponere (
    Machinula* machinula,
          i64  instructiones);

/* PORTA HOSPITIS: programma functionem @titulus declarat et vocat,
 * nemo definit; hospes eam hic dat. FALSUM si programma eam non vocat
 * aut ipsum definit. Porta UNA per machinulam (titulus alter eandem
 * novissimam vocat).
 * Porta argumenta ut verba canonica LXIV accipit; memoriam programmatis
 * per functiones infra SOLAS tangat, quae monstratorem pravum halitu
 * sistunt et FALSUM (NIHIL) reddunt. Reddat FALSUM post halitum -
 * alienum aut per machinula_vitium_ponere. Custodia regionis
 * (regio_custodiam_ponere) posita sit si programmati non credis. */
nomen b32 (*MachinulaPorta)(
       Machinula* machinula,
          vacuum* contextus,
    constans i64* argumenta,
             s32  numerus,
             i64* fructus);

b32
machinula_portam_ponere (
         Machinula* machinula,
            chorda  titulus,
    MachinulaPorta  porta,
            vacuum* contextus);
vacuum
machinula_vitium_ponere (
             Machinula* machinula,
    constans character* nuntius);
b32
machinula_memoriam_legere (
         Machinula* machinula,
               i64  inscriptio,
            vacuum* finis,
    memoriae_index  numerus);
b32
machinula_memoriam_scribere (
          Machinula* machinula,
                i64  inscriptio,
    constans vacuum* fons,
     memoriae_index  numerus);
/* catena NUL finita, in memoria programmatis ipsa */
constans character*
machinula_textum_legere (
    Machinula* machinula,
          i64  inscriptio);

/* M5 T6: functionem nominatam in signum NATIVUM vertit - vocationes
 * eius (directae et per monstratorem) ad introitum datum per
 * officina_effugium eunt; FALSUM si titulus ignotus aut non functio.
 * Vocans codicem ad introitum iam scripsit (officina_effugium_parare
 * + area). Argumenta ex typis loci vocationis per legem AAPCS64
 * Apple (integra in x, f32/f64 in d, ultra octavum classis in stiva
 * magnitudine naturali; aggregata et %reditus per legem B5,
 * aggregata fluitantia homogenea membratim in d); variadicae ->
 * halitus VITIUM nominans. Saltus aut vitium codicis nativi -> halitus VITIUM;
 * machinula post halitum iterum utilis. Functio principalis nativa:
 * aperire eam statim perficit (FALSUM, halitus BENE - non gradibilis). */
b32
machinula_nativum_ponere (
    Machinula* machinula,
       chorda  titulus_functionis,
       vacuum* introitus);

/* M5 T7: functionem nominatam per dorsum nativum compilat et in
 * NATIVAM vertit (dorsum machinulae proprium, primo usu creatum;
 * officina_effugium paratur). FALSUM + causa nominata si dorsum
 * recusat - functio interpretata manet et currit ut ante. Iam
 * nativa: VERUM. Halitus codicis compilati (sistere, divisio) idem
 * ac interpretati sunt: genus, nuntius, positio inspecta.
 * Dorsum UNUM vivum per processum (area una): machinula altera
 * compilans codicem prioris superscribit. */
b32
machinula_nativum_compilare (
    Machinula* machinula,
       chorda  titulus_functionis,
       chorda* causa_out);

/* M5 T8: pons publicus (D11). Aedificata = functiones libc quas
 * machinula codici interpretato praebet. PURUM: pons statum
 * machinulae non tangit - dorsum functionem libc ipsam vocat
 * (inscriptio). Cum statu (malloc in regione, printf per ansas, errno
 * in cella, recusationes sessionis): dorsum machinula_pons_nativus
 * vocat. */
s32
machinula_aedificatum_quaerere (
    chorda titulus);                 /* index; -I si ignotum */

/* TABULA PRO HOSPITE (M6 II.5). Tabula aedificatorum per hospitem
 * differt: in Windows XXI nomina POSIX absunt (fork, waitpid, kill,
 * W*, pipe, fcntl, poll, lstat, symlink, opendir / readdir /
 * closedir, setenv / unsetenv, nanosleep, gettimeofday,
 * clock_gettime, fsync) - bibliotheca C ibi responsum non habet.
 * Nomen absens ut decipula nectitur: programma quod id vocat NOMINE
 * sistitur. Haec functio tabulam hospitis NOMINATI ponit (processus
 * totus; machinulae POSTEA creatae eam vident): "windows" in omni
 * hospite valet (nomina celantur - porta domus videt quod Windows
 * videt); "macos" / "linux" in hospite POSIX solo (in Windows pontes
 * non exstant: FALSUM); NIHIL = hospes nativus. Hospes ignotus:
 * FALSUM, nihil mutatur. */
b32
machinula_tabulam_hospitis_ponere (
    constans character* hospes);
/* enumeratio: titulus aedificati per indicem; NIHIL ultra finem */
constans character*
machinula_aedificatum_titulus (
    s32 aedificatum);
b32
machinula_aedificatum_purum (
    s32 aedificatum);
vacuum*
machinula_aedificatum_inscriptio (
    s32 aedificatum);                /* purum: functio libc; NIHIL */
/* M5b I.1: aedificatum quod tabulata INTERPRETIS mutat (setjmp,
 * longjmp) - a codice nativo vocari non potest, ne per pontem
 * quidem; dorsum functionem vocantem recusat. */
b32
machinula_aedificatum_interpretis (
    s32 aedificatum);

/* pons: codex nativus aedificatum cum statu vocat - argumenta verba
 * canonica LXIV (f64 ut figura bitorum), pc et fp vocantis (halitus
 * positionem inde sumit). Machinula currens ex locello statico, quem
 * machinula ipsa circa omnem vocationem nativam ponit. */
s64
machinula_pons_nativus (
               s64  aedificatum,
      constans i64* argumenta,
               s64  numerus,
    memoriae_index  pc,
    memoriae_index  fp);
vacuum
machinula_nativum_machinulam_ponere (
    Machinula* machinula);

/* M3 chunk 4: gressus + puncta + inspectio (superficies vindicis).
 * aperire = status purgatus + tabulatum primum (VERUM si paratum);
 * gradus = instructio UNA (VERUM = pergendum); pergere = usque ad
 * halitum aut pausam, genus halitus redditur; resumptio ex pausa
 * punctum sub cursore transit (restitue-grade-repone). currere =
 * involucrum compatibile (aperire + pergere + relatio + exitus). */
b32
machinula_aperire (
    Machinula* machinula,
       chorda  titulus_functionis);
b32
machinula_gradus (
    Machinula* machinula);
s32
machinula_pergere (
    Machinula* machinula);

/* puncta: patching exemplaris CONGELATI (proprium machinulae - IR
 * intactum; nullum pretium in via calida). Sedes = (index functionis
 * conexionis, index instructionis planus) - indicium easdem
 * coordinatas dat. */
b32
machinula_punctum_ponere (
    Machinula* machinula,
          s32  functio_index,
          i32  instructio);
b32
machinula_punctum_tollere (
    Machinula* machinula,
          s32  functio_index,
          i32  instructio);

/* inspectio (VM pausata): tabulatum_index 0 = imum,
 * numerus - I = cacumen */
s64
machinula_halitus_codex (
    constans Machinula* machinula);
i32
machinula_tabulata_numerus (
    constans Machinula* machinula);
b32
machinula_positionem_inspicere (
    constans Machinula* machinula,
                   i32  tabulatum_index,
                   s32* functio_index_out,
                   i32* instructio_out);
/* via et linea fontis ubi tabulatum stat (post halitum quoque);
 * FALSUM si lineae non praebitae aut ignotae */
b32
machinula_locum_inspicere (
    constans Machinula* machinula,
                   i32  tabulatum_index,
                chorda* via_out,
                   i32* linea_out);
b32
machinula_registrum_legere (
    constans Machinula* machinula,
                   i32  tabulatum_index,
                   i32  index_registri,
                   i64* valor_out);
/* anulus volatus: retro_index 0 = novissima figura, crescens =
 * vetustior; FALSUM ultra caudam (tabula anuli vindicis) */
b32
machinula_anulum_inspicere (
    constans Machinula* machinula,
                   i32  retro_index,
                   s32* functio_index_out,
                   i32* instructio_out);

/* census */
i64
machinula_numerus_instructionum (
    constans Machinula* machinula);
i64
machinula_numerus_op (
    constans Machinula* machinula,
                   s32  op);
/* numerus instructionum in exemplari CONGELATO functionis (index =
 * index functionis conexionis; 0 si extra fines). Probatio figens
 * pacti ambulationis canonicae (M3): numerus indicii ex ambulatione
 * collectionis == hic ex ambulatione congelationis. */
i32
machinula_numerus_instructionum_planarum (
    constans Machinula* machinula,
                   s32  functio_index);
i64
machinula_numerus_vocationum (
    constans Machinula* machinula);
i64
machinula_numerus_aedificatorum (
    constans Machinula* machinula);
memoriae_index
machinula_stiva_apex (
    constans Machinula* machinula);

#endif /* OFFICINA_MACHINULA_H */
