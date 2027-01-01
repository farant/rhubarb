/* ambulator - mundus ($world) ut programma proprium, schirmo toto,
 * moderamine ductus (project-specs/fenestra-windows-spec.md V.5;
 * issues/00634 res VII). Regulae in lib/ambulator.c et
 * lib/mundus_latus.c; hic fenestra, fons moderaminum, horologium et
 * argumenta sola.
 *
 * Usus:
 *
 *   ambulator [-volumen V] [-fenestra] [-altitudo N] [-secundae N]
 *             [-imago VIA] [-acta DIR] [-machina] [-machina-plana]
 *             [-sine-machina] [-liber]
 *             [-terrenum SEMEN [-plaga P] [-radius N]
 *              [-initium-x X] [-initium-z Z] [-vestita]
 *              [-schistus 0..100] [-tofus 0..100]
 *              [-calor 0..100: arbores circa mare
 *               medium; cum -orbis finis per insulam it, 50 per
 *               medium, meridies calida]
 *              [-locus-tofi vallis|lingua|mons|cava|coni]
 *              [-insula 0|1: sola insulam communem veterem aut novam
 *               eligit (ambulator_mundi.h; homini sine optione NOVA
 *               datur, vetus per -insula 0); cum -terrenum et
 *               -orbis N, N >= 256: insula ex ordine saxorum
 *               (orbis_insula.h), schistus et tofus ubi ea ponit;
 *               mundo nominato sine ea 0]
 *              [-locus-graniti 1]
 *              [-oppidum SEMEN [-munia 0|1 [-conclavia 0..5]]
 *               [-vicani NUMERUS] [-fumaria 0|1]
 *               [-lumina-foris 0..3 [-foculus 0|1]]
 *               [-oculus-vici 0|1]:
 *               oppidum Italicum; ordinarie cum locis operum
 *               (munia 1), domibus apertis (conclavia 1), vicanis XX
 *               et fumo caminorum]
 *              [-operarii N] [-oves N] [-acies N] [-acies-vis N]
 *              [-pulvis 0|1]
 *              [-pugna 0|1]
 *              [-cadentia 0|1] [-aura 0..4] [-nubes 0..100]
 *              [-rogationes 0|1]
 *              [-commentarius DIR|-: ubi quadra tarda notentur; -
 *               nusquam]
 *              [-graphum: quadra novissima in schirmo; clavis F5]
 *              [-tactus: bullae in vitro, acta mensurae (telephonum)]
 *              [-additamentum VIA]... [-editiones 0|1]
 *        ambulator -rogare VERBUM
 *              [-castellum SEMEN [-castelli-genus 0..4]
 *               [-castelli-aetas 0..16] [-castelli-lapis 0..2]
 *               [-castelli-textura 0|1]]
 *              [-gramen N] [-gramen-densitas N] [-ventus N] [-lactea N]
 *              [-longinqua N]
 *              [-tempus-anni 0..3] [-tempus-dies N]
 *              [-sonus 0..200] [-soni VIA] [-res VIA]
 *              [-limen PLAGULA] [-limen-imago PLAGULA]
 *              [-suspicere GRADUS] [-specula UNITATES]
 *              [-transitus UNITATES]]
 *             [-genitor TITULUS [-tempus T] [-semen N]
 *              [-mundus PLAGULA]]
 *             [-hora H] [-dies SECUNDAE]
 *             [-passus MS [-quadra N]
 *              [-capturae N,N,... -capturae-via BASIS]
 *              [-signatura F]]
 *   ambulator -fumus N [-volumen V] [-altitudo N] [-imago VIA]
 *             [-acta DIR]
 *
 * -volumen V     loci et personae; solum legitur. Ordinarium:
 *                assets__ambulator/volumina/mundus.volumen in
 *                bibliotheca rerum (vide -res); si abest, ambulator
 *                recusat et viam nominat, volumen aliud non quaerit
 * -res V         bibliotheca rerum (statuae, soni): aliter variabilis
 *                RHUBARB_ASSETS, aliter ../rhubarb-assets iuxta
 *                arborem, postremo build/soni. Quid desit initio
 *                nominatur (vide bibliotheca_rerum.stml)
 * -soni V        plagulae soni ex V SOLA
 * -fenestra      fenestra ordinaria; aliter schirmus totus
 * -schirmus      schirmus totus, etsi memoria -fenestra dicit
 * -memora        ceteras optiones huius lineae meminisse et exire
 *                (ambulator_initium.h): postea bin/ambulator solum eas
 *                accipit, si homo ludit; optio scripta memoriam vincit.
 *                In editionibus huius arboris stat (-editiones 0 eam
 *                neglegit). Sola: memoria deletur
 * -altitudo N    pixela nostra ab imo ad summum (ordinaria DXL)
 * -secundae N    post N secundas finit
 * -fumus N       N quadra SINE fenestra: horologium fictum (XVI ms per
 *                quadrum), moderamen fictum in orbem ambulat
 * -imago VIA     quadrum ultimum ut PNG in fine scribitur
 * -acta DIR      DIR/ambulator.acta lineas accipit; dum currit, si
 *                DIR/petitio apparet, quadrum in DIR/ambulator.png
 *                scribitur et petitio deletur
 * -machina       pictor machinae graphicae cum luce ab initio (vide
 *                infra). ORDINARIUS ubi homo ludit, cum -liber;
 *                cursibus occultis, passu fixo et -imago petendus
 * -machina-plana pictor machinae sine luce (pictura programmatis)
 * -sine-machina  machina graphica non creatur: via vetus tota
 *                (tabula tremore puncti)
 * -terrenum N    SOLUM SINE FINE ex semine N (terrenum_tesserae.h):
 *                locus voluminis non legitur; tesserae circa personam
 *                struuntur (una per quadrum) et procul dimittuntur.
 *                Pictor machinae solus solum videt (-machina -liber).
 * -plaga P       pinetum (ordinarium) aut palus
 * -radius N      tesserae pictae in quamque partem (I .. V; V)
 * -hora H        DIES ET NOX (diurnum.h): hora diei initio (0 ..
 *                XXIII); horologium currit ut -dies dicit. Pictor lucis
 *                solus diem et noctem videt. Claves t et T horam
 *                unam promovent et reducunt (et horologium, si non
 *                datum, a meridie incipiunt)
 *                Clavis n lucem SPECULAREM (nitor et metallum
 *                materiarum) tollit et reddit.
 *                Clavis m TABULAS materiarum (relevum,
 *                asperitas, occlusio) tollit et reddit.
 *                Persona servata horam suam, tempus anni et dies in
 *                eo secum habet (mundus ordinarius): haec -hora et
 *                -tempus-anni vincunt, quae solum personae sine die
 *                servato initium dant. Cum -passus nihil horum
 *                legitur nec scribitur
 * -dies N        dies totus N secundas durat (0: horologium stat);
 *                sine -hora ab hora IX incipit. Ordinarie, cum homo
 *                in terra infinita ludit, "dies.secundae" tabulae
 *                communis (1200); in cursibus sine homine 0
 * -qualitas S    pictura simplicior (include/pictura_qualitas.h), ut
 *                "scala=0.5,umbrae=1024,simplex"; mundus idem manet
 * -lumen N       LUX CONCLAVIUM ET HYPOGEORUM (conclave_lumen.h,
 *                harena_lumen.h): 0 vetus; 1 .. 5
 *                umbrae lucernarum et lux reflexa, ab obscura et calida
 *                ad claram. Hunc cursum solum tenet. Sine optione valet
 *                quod homo elegit: clavis F7 (vetus aut nova) et F8
 *                (gradus claritatis), "pictura.lumen" et
 *                "pictura.claritas" tabulae communis; ordinarie nova,
 *                gradus II. Pictura simplex (tuber) in hypogeis
 *                veterem servat. F9 in hypogeis: "pictura.acumen"
 * -lumina-foris N OPPIDUM NOCTU ET FOCULUS (ambulator_lumina.h):
 *                0 nihil, 1 res fulgent, 2 lucem dant et umbras
 *                iaciunt, 3 lux a rebus redit. Sine optione
 *                "pictura.nox" tabulae communis valet (ordinarie 3)
 * -quadri-tempus 1 machina graphica quadrum TOTUM metitur, ab initio
 *                ad finem (tempora partium tum tacent; in Mac partes
 *                simul currunt, ergo summa earum falsa est); 2 et
 *                quadra singula scribit
 * -foculus 1     cum -lumina-foris: foculus ante initium ardet
 * -tuber S       PICTURA SIMPLEX ("potato"): S est series quadrorum
 *                ("0", "100,200") in quibus vertitur, ut clavis F3.
 *                Sine optione valet quod homo elegit: clavis F3
 *                ubique, aut in indice personarum Tab (View).
 *                In tabula communi "pictura.tuber" est et servatur.
 *                -qualitas eam vincit
 * -charta N      charta graphica N-ta systematis (Direct3D, a I)
 * -ficta S       MODERAMEN FICTUM in fenestra (ad imagines sine
 *                manu capiendas): S est series segmentorum puncto
 *                et virgula divisorum, quodque "sx sy dx dy bullae
 *                secundae" - baculi in [-1, 1], bullae ut larva
 *                hexadecimalis (bit = ModeramenBulla), duratio.
 *                Post ultimum segmentum omnia solvuntur.
 *                "@VIA": ITINERARIUM ex plagula (itinerarium.h):
 *                stationes nominatae, gressus ad metam, exspectatio,
 *                iudicium; imagines in -acta aut build/ambulator. In
 *                fine ludus clauditur; statio fracta: exitus I
 * -passus MS     PASSUS FIXUS (passus_fixus.h; ad comparationes):
 *                quadrum quodque tempus ludi MS promovet (I .. C; 0:
 *                ordinarius XVI), quantumcumque temporis veri fluit,
 *                et semper pingitur; cursus iterum actus easdem
 *                picturas dat. Opera terrae et castellorum sine filis
 *                in quadro ipso fiunt; claves, mus, moderamen verum,
 *                sonus et portus rogationum tacent; fenestra focum
 *                non rapit. -ficta et -secundae tempore ludi currunt
 *                (cum XVI: secunda = LXII.V quadra)
 * -umbratores V  directorium ubi umbratores versi inter cursus manent
 *                (ordinarie build/umbratores; "-": semper vertuntur).
 *                Deleri semper potest; pictura eadem est
 * -quadra N      (cum -passus) post quadrum N exit (primum est I);
 *                sine eo post capturam ultimam
 * -capturae S    (cum -passus) quadra, ut 30,60,120, quae in
 *                BASIS_NNNNNN.png scribuntur (-capturae-via BASIS;
 *                directorium iam adsit). Si qua deest, exitus I.
 * -signatura F   (cum -passus) status ludi friatus in plagulam F:
 *                linea quoque quadro LX et ultimo
 *                (ambulator_signatura.h). Duo cursus iidem easdem lineas
 *                dant; summa omnia quadra complectitur
 * -castella 0|1  CASTELLA in terra infinita (castella-spec gradus VI;
 *                ordinarie 1): cellae situum, situs terrae aptati,
 *                formae humi et muri eorum (opus operarii per situm).
 *                -ad-castellum: initium iuxta situm proximum.
 * -castellum S   CASTELLUM RUINOSUM unum (castella-spec gradus IV),
 *                semine S, prope initium: forma humi
 *                eius in terram ponitur, muri pinguntur et ambulantur.
 *                -castelli-genus: 0 anulus, I promunturium, II rupes,
 *                III litus, IV specula (aliter e semine); -castelli-
 *                aetas: 0 novum .. XVI (ordinaria X); -castelli-lapis:
 *                0 granitum, I arenarius, II calcarius; -castelli-
 *                textura 0: colores plani sine tegulis. Initium XVI
 *                unitates ANTE PORTAM stat (sine porta: extra murum);
 *                -castelli-distantia N: centrum potius N unitates
 *                ante initium (-z)
 * -longinqua N   TERRA LONGINQUA (cum -terrenum, pictor lucis): anulus
 *                tesserarum latarum (CXXVIII unitates, solum solum)
 *                usque ad N tesseras latas circa focum; sub tesseris
 *                propinquis vivis non pingitur. 0 nulla; VIII
 *                ordinarium (circa M unitates)
 * -pulvis N      PULVIS SUB PEDIBUS: I (ordinarium) glebae parvae
 *                surgunt ubi persona ambulat, currit, descendit aut
 *                icit - pulvis coloris soli, nix hieme, guttae in
 *                vado; et nebula cum guttis ad lapsus fluminum; 0
 *                nullus.
 * -antra N       ORA ANTRORUM in rupibus terrae infinitae: I
 *                (ordinarium) portae lapideae cum facibus hic illic
 *                sub rupibus patent; per tenebras portae in hypogeum
 *                itur, quod quisque locus suum habet. Ad scalas
 *                sursum E aut bulla A (aut P, deinde Q) foras
 *                ducit, ante os idem. 0 nulla; II et III probationes:
 *                prope portam intrat ipsum,
 *                et automaton pugnat (II) aut mox exit (III).
 * -castra N      CASTRA MERCATORUM in terra infinita: I (ordinarium;
 *                cum -passus 0) mercator vagus hic illic tentorium
 *                suum ponit - sub castello, ante os antri, in ripa
 *                lacus, in prato - et accedentem salutat. 0 nulla.
 *                Mercator Iaponice loquitur (linguae/iaponica):
 * -verba LISTA   verba inventa, quae glossam habent: "glans,emere"
 *                (linguae/iaponica/verba.tsv) aut "all"
 * -kana LISTA    litterae notae, quarum sonus videtur, aut "all"
 * -stelae N      LAPIDES SCRIPTI in terra infinita: I (ordinarium;
 *                cum -passus 0) saxa sub musco hic illic et iuxta
 *                quaeque castra stant; bulla ictus prope ea ludum
 *                aperit (muscum tergere, litteram sequi), et littera
 *                cum possessionibus servatur. 0 nulli.
 * -stelarum-manus I  probatio: lapidem ante quem persona stat manus
 *                ficta aperit et ducit
 * -circuli N     CIRCULI UNDAE (circuli_undae.h): I (ordinarium); 0
 *                nulli; II persona in unda eos per se petit (pelliculae,
 *                probationes); III item, sine onere
 * -pannus N      TUNICA LAXA personae (pannus.h): I (ordinarium; 0 sub
 *                passu fixo) ima pars movetur et crura vitat; 0 rigida
 * -pedes N       PEDES IN CLIVO ET SCALIS (pedes.h): I (ordinarium; 0
 *                sub passu fixo) plantae et genua lusoris solo se
 *                aptant, sola pictura; 0 positura cycli nuda
 * -corvi N       CORVI SUPRA ORA ANTRORUM: I (ordinarium ubi -antra;
 *                cum -passus 0) supra quodque os grex gyrat et e
 *                longinquo viam ad hypogeum monstrat; pauci in porta
 *                sedent, nocte omnes. Mores: corvi.*. 0 nulli.
 * -mappa N       CHARTA INSULAE manu ducta post ludum pingitur dum
 *                persona ambulat (ambulator_charta.h): homini 1, cursui
 *                occulto 0 (ordinaria). M aut bulla "view" eam aperit.
 *                0 nulla, 1 charta tota in 3584 pixelis .. 4. In
 *                fine tempus fili ludi nuntiatur
 * -aves N        AVES PARVAE: I (ordinarium; cum -passus 0) turdi et
 *                cardueles in prato, garruli, cardinales, pari in
 *                arboribus, lari ad mare, picus in truncis.
 *                Mores: aves.*. 0 nulli.
 * -pugna N       LIMACES ET CERTAMEN in terra infinita: I
 *                (ordinarium) limaces caeruleae in locis apertis
 *                habitant et personam petunt; cetera animalia ictus
 *                neglegunt. J, X (extra murum) aut bulla X ferit
 *                (ter: catena; in aere: impressio), F aut B limace
 *                petente vitat. Corda sub signis ictus; sine cordibus
 *                persona paulum iacet, deinde ibidem surgit. Tempus
 *                anni tunc crux sursum mutat (aut clavis
 *                k), aciem clavis b. Baculus dexter pressus aut U
 *                tabellam artium aperit; victi experientiam dant
 *                (artes.experientia.*). Raro, in locis solis sub rupibus,
 *                GIGAS muscosus ut acervus saxorum iacet et surgit si
 *                accedis (mores gigas.*; quam crebro: gigantes.pars).
 *                0: nulla, claves ut antea. Cum
 *                -passus ordinarie 0.
 * -moderamen N   MODERAMEN VERUM (manubrium): I legitur, 0 numquam.
 *                Sine optione: I, sed 0 cum -occulta aut -ficta (homo
 *                fortasse eodem moderamine alibi ludit). Cum -passus
 *                numquam legitur
 * -viae N        VIAE (ambulator_viae.h) in insula nova: I (ordinarium;
 *                cum -passus 0) viae inter oppida, portum, fodinas,
 *                castella in solo iacent, cum pontibus, vadis,
 *                miliariis; 0 nullae. Extra insulam nihil agit
 * -oppidum N     OPPIDUM in clivo: semen N; 0 nullum. Sine optione: in
 *                insula nova II in rupe fluminis (ut -oppidi-sedes 1),
 *                alibi et cum -passus nullum. Locus servatus qui nunc in
 *                pariete aut sub terra est ad proximum liberum movetur
 * -oppidi-sedes N  I: oppidum in loco eius in insula nova; 0: -oppidum N
 *                in mundo probationis stat
 * -viatores N    VIATORES in viis (viatores.h): quot; ordinarium XLVIII,
 *                cum -passus 0. Sine viis nulli
 * -lampyrides N  LAMPYRIDES (lampyrides.h) vesperis veris exeuntis et
 *                aestatis super prata, ripas, margines silvarum: I
 *                (ordinarium; cum -passus 0) adsunt; 0 nullae;
 *                II probatio: prata semper in concentu micant
 * -cadentia N    RES CADENTES: I (ordinarium) nix hieme cadit et
 *                folia autumno ex arboribus latifoliis; in arca
 *                circa personam vivunt et eam sequuntur; 0 nullae.
 * -defectus VIA  ACTA DEFECTUUM (ambulator_defectus.h): quid pingi
 *                non potuit (tabula plena, persona absens ...), cum
 *                hora, loco, semine, persona. Ordinarie
 *                ~/.rhubarb/ambulator/defectus.acta, sed nulla cum
 *                -occulta, -passus aut -fumus. '-': nulla.
 * -rogationes N  PORTUS ROGATIONUM: I (ordinarium) ambulator in
 *                127.0.0.1 audit et numerum portus in
 *                build/ambulator/portus.txt scribit. Verba: locus,
 *                status, castella, mandatum, imago NOMEN.png (in
 *                build/ambulator/), valores [PRAEFIXUM], valor
 *                NOMEN, explica NOMEN (tabula communis,
 *                ambulator_constitutio.h). Haec nihil in ludo mutant.
 *                'mandatum' optiones dat quibus ambulator alter
 *                eundem visum repetit. Si alius ambulator iam ex
 *                eodem directorio audit, hic id dicit et sine portu
 *                currit. 0: portus non aperitur.
 *                II: IUSSA quoque accipit, quae ludum currentem
 *                mutant (ambulator_iussum.h): i X Z, specta G [I],
 *                hora H, tempus-anni N, aura N [1], nubes N,
 *                persona G. Rogatio
 *                'status' dat 'saltus' (I dum saltus iussus
 *                pendet: tesserae circa metam per quadra struuntur)
 *                et quadra_quieta (tot quadra nihil structum est).
 * -occulta LxA   IMAGINES SINE FENESTRA VISA: fenestra creatur sed
 *                non monstratur, et pictor machinae picturam
 *                magnitudine L x A pixelorum verorum pingit (ut
 *                1920x1080; LXIV .. 8192), quantuscumque schirmus
 *                est. -fenestra et -machina secum fert. Cum -imago,
 *                -capturae aut rogatione 'imago' utendum.
 * -gyrus G       oculus liber initio G gradus spectat (0 .. 359);
 *                -inclinatio I: gradus (-80 .. 60). -minuta M: cum
 *                -hora, minutae horae (0 .. 59).
 * -rogare VERBUM  PARS ROGANTIS (solum argumentum): ambulatorem
 *                CURRENTEM rogat, responsum imprimit et exit; nulla
 *                fenestra aperitur. Ex radice repositorii vocandum.
 * -additamentum VIA  plagulam additamenti (STML, constitutio_lectio.h)
 *                legere et activare; saepius dari potest (ad VIII).
 *                Exemplum: additamenta/procella.stml. Plagula mala:
 *                causae nominantur, exitus I
 * -possessiones VIA  quidquid lusor habet (glandes, res emptae,
 *                asseclae, artes) in VIA servatur. Ordinarie
 *                DOMUS/.rhubarb/servata/ambulator/possessiones.volumen,
 *                quo vetus build/ambulator/possessiones.volumen semel
 *                transfertur. Sine hac optione nihil legitur nec
 *                scribitur cum -occulta, -ficta, -secundae, -passus
 *                aut -fumus: probationes servatum hominis non tangunt
 *                Personae ceterae iuxta eam sunt (persona-2.volumen
 *                ... persona-8.volumen: ambulator_servata.h); sine
 *                indice novissima earum luditur
 * -electio N     INITIUM LUDI: I index personarum servatarum ante
 *                mundum (persona nova ibi creatur; Menu aut Esc ex
 *                mundo eo redit; G aut Y hortum lapidum eius aperit,
 *                ubi litterae inventae iterum ducuntur); 0 statim in
 *                mundum. Ordinarie I si
 *                homo ludit et nulla optio mundum eligit (tum mundus
 *                ordinarius est, vide _electionem_iudicare), aliter 0.
 *                Cum -occulta indicem monstrat solum si -possessiones
 *                viam dat
 * -persona T     figura lusoris (fox rabbit golem raccoon giraffe
 *                mushroom aviator); nihil in servato mutat
 * -editiones N   EDITIONES HOMINIS in tabula communi: I ex
 *                build/ambulator/editiones.volumen leguntur et ibi
 *                servantur; 0 nullae. Ordinarie I, sed 0 cum -passus
 *                (cursus certus quod homo edidit nescit)
 * -aura N        AURA COACTA (terra infinita): 0 serena, I nubila,
 *                II pluvia, III imber, IV nix; statim plena et non
 *                mutatur. Sine optione aura ex semine, tempore anni
 *                et parte diei eligitur et lente mutatur: solem
 *                obscurat, caelum et nebulam griseat, ventum auget;
 *                nix cadit solum cum ningit.
 * -acies N       ACIES VISUS (pictor lucis): 0 nulla; I res procul
 *                hebetantur; II fascia media picturae sola acuta
 *                ("tilt-shift"); III (ordinarium) acies tenuis
 *                circa personam, ante et post eam hebes, ex
 *                profunditate vera (mundus ut exemplar parvum).
 *                In modis I et III, dum tormentum dirigitur, fascia.
 *                Clavis f modos in orbem commutat.
 * -acies-vis N   VIS ACIEI in centesimis (0 .. 150): C exemplar
 *                parvum; minor plus acutum relinquit; 0 nulla. Claves
 *                - et = eam per XXV mutant et in tabula communi
 *                ("acies.vis") servant, unde sine optione legitur.
 *                Cum -passus ordinarie C (imagines comparandae)
 * -specula N     oculus N unitatibus levatur et paulum deorsum
 *                spectat (pictor lucis; ad imagines terrae
 *                longinquae capiendas, non ad ludendum)
 * -transitus N   ORA inter terram propinquam et longinquam, N
 *                unitatum (ordinarius XXXII; 0: margo durus, ut
 *                ante gradum III): res propinquae per oram tremore
 *                pixelorum in longinquas transeunt, et ora super
 *                tesseras advenientes lente transit
 * -liber         oculus liber ab initio (ut clavis v semel pressa):
 *                sic -machina sine clavibus per machinam pingit
 *
 * PICTOR MACHINAE (project-specs/pictura-gpu-spec.md, gradus III): ubi
 * pictrix corpus habet (Windows, macOS), fenestra per eam
 * praesentatur, et visu libero mundus per machinam graphicam pingi
 * potest: clavis P pictores in orbem commutat (bulla B moderaminis
 * non iam: ea icit): programma, machina
 * cum luce (gradus IV et V: caelum, sol, umbrae, nebula, tonus),
 * machina plana (eadem
 * pictura ac programmatis). Visu fixo et intus pictor programmatus
 * manet. Alibi (pictrix_creare NIHIL) omnia ut antea.
 *
 * Machina cum luce: clavis O metam monstratam commutat (pictura
 * finalis, deinde quaeque meta ordinis: lux ante tonum, profunditas,
 * tabula umbrarum); claves 1 .. 5 transitus umbrarum, caeli, scaenae,
 * nebulae et toni exstinguunt et accendunt.
 *
 * INDEX PROIECTORUM: bulla selectionis moderaminis (sinistra duarum
 * mediarum) aut Tab, extra mundum probationis, indicem genitorum
 * aperit (crux aut sagittae eligunt, A aut Enter agit, B aut
 * Backspace redit, Esc claudit). Proiectum electum: 'parameters'
 * (mundus ordinarius et tabella), mundi probationis ex plagulis
 * genitores/TITULUS/mundi (.stml: vide genitor_scaena_plagula.h),
 * ELECTA ex genitores/TITULUS/electa (genitor_electa.h: electum
 * in tabellam sumitur), et reditus. Mundus probationis ex quovis
 * loco aperitur; 'back to the
 * world' in solum generatum (ubi persona stabat) aut in locum
 * voluminis reducit.
 *
 * TABELLA GENITORIS (in mundo probationis; -genitor eum ab initio
 * aperit): bulla selectionis aut Tab tabellam parametrorum aperit et
 * claudit; B (Esc) ex tabella ad indicem proiecti it. Aperta: crux
 * sursum et deorsum (sagittae) ordinem eligit,
 * sinistrorsum et dextrorsum valorem mutat (tenta iterat), trahente
 * sinistro tento dispersionem (claves [ et ]); X (r)
 * semen novum; Y (Backspace) ordinem restituit; umeri (virgula et
 * punctum) tempus anni movent; A (Enter) statum ut ELECTUM novum
 * servat (genitores/TITULUS/electa/electum_NNN.stml; nota in
 * angulo nomen dat). Persona stat dum tabella aperta est.
 * Quaeque mutatio scaenam statim restruit; persona locum
 * tenet (nisi res sub ea nascitur: tunc in locum proximum liberum
 * movetur). Plagula recusata causam in nota monstrat.
 * Status (valores, dispersiones, semen, tempus, locus, electum
 * ultimum) quaque
 * mutatione in build/genitor/status.txt scribitur; -resumere eum ab
 * initio relegit.
 *
 * Moderamen et claves: include/ambulator.h. Exitus: Esc, Menu
 * moderaminis, aut clausura fenestrae. Ex radice repositorii currendum
 * (manifestum apps/mundus/organum.stml).
 * Codex exitus: 0 bene; 1 fractum (causa nominata); 2 usus.
 *
 * Aedificatio: ./tools/ambulator_struere.sh, in Windows
 * ./tools/windows/instrumentum_struere.sh ambulator */
/* plagula provenientiae (fabrica T7): '-provenientia' respondetur */
/* <aedilis obiectum="build/fabrica/provenientia/ambulator.c"/> */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "internamentum.h"
#include "filum.h"
#include "thema.h"
#include "volumen.h"
#include "fenestra.h"
#include "fenestra_tempus.h"
#include "delineare_mandata.h"
#include "ludus_fenestra.h"
#include "moderamen.h"
#include "itinerarium.h"
#include "moderamen_fictum.h"
#include "moderamen_introitus.h"
#include "introitus.h"
#include "ambulator.h"
#include "lectiones.h"
#include "imago.h"
#include "imago_opus.h"
#include "dithering.h"
#include "imago_png.h"
#include "pictrix.h"
#include "pictura_constitutio.h"
#include "pictura_qualitas.h"
#include "proscaenium.h"
#include "statua_pictrix.h"
#include "statua_praeparatio.h"
#include "statua_locatae.h"
#include "terrenum.h"
#include "schistus.h"
#include "schistus_superficies.h"
#include "terrenum_tesserae.h"
#include "terrenum_longinqua.h"
#include "terrenum_vivum.h"
#include "orbis_taenia.h"
#include "orbis_terrenum.h"
#include "granitum_superficies.h"
#include "genitor.h"
#include "genitor_cautes.h"
#include "genitor_conus_tofi.h"
#include "genitor_schistus.h"
#include "tofus.h"
#include "tofus_superficies.h"
#include "terrenum_graniti_locus.h"
#include "terrenum_tofi_loca.h"
#include "oppidum_campana.h"
#include "oppidum_conclave.h"
#include "oppidum_cedens.h"
#include "oppidum_locus.h"
#include "oppidum_materia.h"
#include "oppidum_munia.h"
#include "oppidum_munia_statua.h"
#include "oppidum_rete.h"
#include "oppidum_statua.h"
#include "terrenum_tofi_solum.h"
#include "genitor_turris.h"
#include "ambulator_vallis.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include "genitor_acer.h"
#include "genitor_scaena.h"
#include "genitor_tabella.h"
#include "genitor_index.h"
#include "genitor_scaena_plagula.h"
#include "genitor_electum.h"
#include "genitor_electa.h"
#include "iter_directoria.h"
#include "diurnum.h"
#include "ductus.h"
#include "provenientia.h"
#include "opifices.h"
#include "commentarius.h"
#include "commentarius_graphum.h"
#include "commentarius_onus.h"
#include "grex.h"
#include "particulae.h"
#include "ambulator_antra.h"
#include "ambulator_graniti.h"
#include "ambulator_schisti.h"
#include "castella_loca.h"
#include "ambulator_artes.h"
#include "ambulator_castella.h"
#include "ambulator_castra.h"
#include "ambulator_campana.h"
#include "ambulator_oppidum.h"
#include "ambulator_conclave.h"
#include "ambulator_aves.h"
#include "sermo_mercatoris.h"
#include "ambulator_charta.h"
#include "ambulator_corvi.h"
#include "ambulator_lampyrides.h"
#include "ambulator_viae.h"
#include "ambulator_viae_opera.h"
#include "ambulator_viatores.h"
#include "ambulator_electio.h"
#include "ambulator_initium.h"
#include "ambulator_electio_scaena.h"
#include "ambulator_hypogeum.h"
#include "ambulator_mundi.h"
#include "hortus_pictura.h"
#include "praeda_pictura.h"
#include "ambulator_officina.h"
#include "ambulator_pedes.h"
#include "ambulator_pernox.h"
#include "ambulator_pugna.h"
#include "ambulator_pugna_pictura.h"
#include "ambulator_pugna_sonus.h"
#include "sonus_ignis.h"
#include "ambulator_rota.h"
#include "ambulator_sedes.h"
#include "gigas_pictura.h"
#include "gigas_sonus.h"
#include "heros_plagula.h"
#include "pannus_lusoris.h"
#include "personae_ludi.h"
#include "ambulator_servata.h"
#include "ambulator_signatura.h"
#include "ambulator_silva.h"
#include "ambulator_stelae.h"
#include "ambulator_unda.h"
#include "ambulator_circuli.h"
#include "ambulator_sermones.h"
#include "ambulator_fumaria.h"
#include "ambulator_lapides.h"
#include "ambulator_puteus.h"
#include "ambulator_lumina.h"
#include "ambulator_vicani.h"
#include "ambulator_aliger.h"
#include "ambulator_scansio.h"
#include "ambulator_tactus.h"
#include "ambulator_visor.h"
#include "ambulator_visor_pictura.h"
#include "harena_ictus_pictura.h"
#include "pugna_ictus.h"
#include "harena_elementa_pictura.h"
#include "harena_iactus_pictura.h"
#include "harena_sonus.h"
#include "ambulator_constitutio.h"
#include "acies_visus.h"
#include "harena_fenestra.h"
#include "hora_hybrida.h"
#include "arboretum.h"
#include "cadentia_viva.h"
#include "aspergo.h"
#include "statua_fluentum.h"
#include "pulvis_mundus.h"
#include "aura.h"
#include "aura_lux.h"
#include "auscultator.h"
#include "rogationes.h"
#include "bibliotheca_rerum.h"
#include "ambulator_iussum.h"
#include "ambulator_defectus.h"
#include "captura.h"
#include "horologium_ludi.h"
#include "passus_fixus.h"
#include "statua_structor.h"
#include "mundus.h"
#include "castella_situs.h"
#include "castella_terra.h"
#include "charta_visus.h"
#include "gramen.h"
#include "sonus_ambiens.h"
#include "sonus_loci.h"
#include "sonus_terrae.h"
#include "sors.h"

#include "statua_glb.h"
#include "statuae_repositorium.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* volumen ordinarium in bibliotheca rerum */
#define SARCINA_LINGUAE    "linguae/iaponica"
#define PLUVIA_SERMONIS    0.2f   /* mercator de pluvia loquitur */
#define VOLUMEN_COLLECTIO    "assets__ambulator"
#define VOLUMEN_ORDINARIUM   "volumina/mundus.volumen"
#define ALTITUDO_ORDINARIA   540
#define ALTITUDO_MINIMA      64
#define ALTITUDO_MAXIMA      4320
#define MORA_QUADRI          XVI      /* ms */
#define VIA_MAXIMA           M
#define MENSURA_PISCINAE     (XVI * MXXIV * MXXIV)
#define FENESTRA_LATITUDO    960
#define FENESTRA_ALTITUDO    540
/* partes (pictiones) per quadrum summum: locus circa MDC habet */
#define ALIENA_MAXIMA  (ANTRA_VICINA + CASTRA_VICINA \
    + AMBULATOR_STELAE_MAXIMAE + AMBULATOR_OPPIDUM_PARTES \
    + AMBULATOR_VIAE_OPERA_PROPE + AMBULATOR_SCHISTI_VICINAE \
    + AMBULATOR_GRANITI_VICINAE + AMBULATOR_GRANITI_STRUES)
#define HOSTIS_PROPE   9.0f     /* tum bulla ferit, lapis exspectat */
#define PICTIONES_MAXIMAE    16384
#define HOROLOGIUM_TABULAE   ZEPHYRUM
#define HOROLOGIUM_QUADRI    XIV     /* -quadri-tempus */
#define QUADRI_TEMPORA       4096u
#define QUADRUM_LONGUM       40      /* ms */
#define QUADRI_INITIUM       LX      /* quadra prima non numerantur */
#define COMMENTARIORUM_SEDES ".rhubarb/commentarii"
#define PICTOR_PROGRAMMA     ZEPHYRUM
#define PICTOR_LUCIS         I
#define PICTOR_PLANUS        II
#define TRANSITUS_LUCIS      VII   /* transitus viae lucis */
/* modi et vis aciei visus: acies_visus.h */
#define ACIES_LONGE_MORA     0.45f /* secundae: acies it et redit */
#define PICTORES             III
/* solum sine fine: ubi persona incipit; locatae summae quadri */
#define TERRENI_INITIUM      128.0f
#define INITIUM_MAXIMUM      100000
#define TERRENI_RADIUS       V
/* tesserae et moles earum, deinde corpora */
#define SAXA_LOCATA_MAXIMA   16384
#define ARBORES_LOCATAE_MAXIMAE  8192
/* quam umidus locus sit (aura): terra nondum loca umida et arida
 * distinguit, ergo ubique medius */
#define LOCUS_UMIDUS         0.5f
/* undae gigantis (lapides), saxa, notae, corpus */
#define GIGANTIS_LOCATAE     720
#define LOCATAE_MAXIMAE      (III * TERRENUM_TESSERAE_MAXIMAE + XXXII \
                              + PULVIS_MAXIMUS + CADENTIA_MAXIMA \
                              + UNDA_PICTURAE_LOCATAE \
                              + CASTELLA_SITUS_LOCI \
                              + SAXA_LOCATA_MAXIMA \
                              + AMBULATOR_PUGNAE_LOCATAE \
                              + GIGANTIS_LOCATAE \
                              + I \
                              + AMBULATOR_CORVI_LOCATAE \
                              + AMBULATOR_AVES_LOCATAE \
                              + ARBORES_LOCATAE_MAXIMAE \
                              + GREX_ANIMALIA_MAXIMA \
                              + TERRENUM_TESSERAE_OPERA_MAXIMA \
                              + TERRENUM_LONGINQUA_MAXIMAE \
                              + TERRENUM_LONGINQUA_MAXIMAE)
/* oves: scala ad formam personae (alta II) relata; radius circa
 * personam intra quem greges vivunt */
#define OVIS_SCALA           0.55f
#define OVIUM_RADIUS         90.0f
/* ora ulteriora quaerenda: puncta per quadrum */
#define CORVORUM_PUNCTA      VI
/* ROGATIONES: ambulator currens in portu locali (127.0.0.1 tantum)
 * rogationes textuales audit (auscultator.h); numerus portus hic
 * scribitur. Imagines rogatae in directorium idem tantum eunt */
#define ROGATIONUM_DIRECTORIUM  "build/ambulator"
/* in domo utentis; ordinaria via actorum defectuum */
#define DEFECTUUM_SEDES    ".rhubarb/ambulator"
#define DEFECTUUM_TITULUS  "defectus.acta"
#define ROGATIONUM_VIA          "build/ambulator/portus.txt"

/* tabula communis: acta editionum, additamenta lineae mandati */
#define EDITIONUM_DIRECTORIUM   "build/ambulator"
#define EDITIONUM_VIA           "build/ambulator/editiones.volumen"
/* in domo hominis: aedificia omnia idem servatum legunt */
#define ELECTIONIS_VELUM     0.35f      /* secundae */

#define POSSESSIONUM_VIA \
    ".rhubarb/servata/ambulator/possessiones.volumen"
#define ADDITAMENTA_MAXIMA      VIII
/* -inclinatio non data */
#define INCLINATIO_NULLA        (-C)
#define TRAHENS_TENTUS       AMBULATOR_OFFICINA_TRAHENS

#define CONCLAVIA_MAXIMA  OPPIDUM_AEDIFICIA_MAXIMA

nomen structura {
    /* -volumen; NIHIL = ordinarium bibliothecae rerum */
    constans character* via_voluminis;
    constans character* via_imaginis;
    constans character* acta;
                   s64  altitudo;
                   s64  secundae;
                   s64  fumus;
                   b32  in_fenestra;
                   b32  machina;
                   b32  machina_plana;
                   b32  sine_machina;
                   b32  vestita;    /* rupes vestitae in terreno */
                   s64  schistus;   /* centesimae terrae; 0 nullus */
                   s64  calor;      /* centesimae: 0 frigida, C calida */
                   s64  tofus;      /* idem */
                   i32  locus_tofi; /* TERRENUM_TOFI_*; LOCORUM: non */
                   s64  oppidum;    /* -oppidum: semen; 0: nullum */
                   s64  oppidi_directio;    /* 0 .. 15; 0: +z */
                   s64  oppidi_lapides; /* domus intra tot unitates
                                     * e lapidibus veris; 0: nullae */
                   s64  oppidi_sedes;   /* 1: in ora rupis insulae
                                    * (ambulator_sedes), non in
                                    * mundo probationis */
                   s64  munia;      /* 1: puteus et pistrinum in eo */
                   s64  oculus_vici; /* 0: oculus vetus in vicis */
                   s64  conclavia;  /* 1: domus intrantur; 2: persona
                                     * ipsa intrat et exit; 3: omnes
                                     * domus ordine; 4: prima, et manet;
                                     * 5: omnes ordine inverso
                                     * (probationes) */
                   s64  vicani;     /* -vicani: quot in oppido */
                   s64  insula;     /* I: orbis ex ordine saxorum */
                   b32  locus_graniti;
                   s64  fumaria;    /* -fumaria: camini oppidi */
                   s64  lumina_foris;  /* AMBULATOR_LUMINA_* */
                   s64  foculus;
                   s64  quadri_tempus;  /* -quadri-tempus */
                   /* fila operaria molibus rupium: -1 = quot nuclei
                    * minus unus; 0 = nulla (moles in quadro ipso) */
                   s64 operarii;
                   s64 iter;        /* -iter: unitates per secundam */
                   s64 acies;       /* -acies: ACIES_* */
                   s64 acies_vis;   /* -acies-vis: centesimae; -I e
                                      * tabula communi */
                   s64  umbrae;      /* -umbrae: radius, 0 ordinarius */
    constans character* ficta;      /* -ficta: series aut NIHIL */
    constans character* qualitas;   /* pictura_qualitas.h; NIHIL */
    constans character* tuber;      /* -tuber; NIHIL */
                   s64  lumen;      /* -lumen; -I: ex tabula */
                   s64  charta;     /* graphica; 0: ordinaria */
    constans character* umbratores; /* -umbratores: directorium */
                   s64  castellum;   /* -castellum: semen; -I nullum */
                   s64  castelli_genus;  /* -I e semine, 0 .. IV */
                   s64  castelli_aetas;  /* 0 .. XVI */
                   s64  castelli_lapis;  /* 0 .. II */
                   s64  castelli_textura;    /* 0: colores plani */
                   s64  castella;    /* -castella: situs in terra */
                   b32  ad_castellum;  /* initium iuxta proximum */
                   s64  castelli_distantia; /* ab initio, -z */
                   s64  oves;        /* -oves: 0 nullae, I greges
                                     * ordinarii, II densi (mensura) */
                   s64 pulvis;      /* -pulvis: 0 nullus, I pulvis
                                     * sub pedibus */
                   s64 antra;       /* -antra: 0 nulla, I ora;
                                     * II, III probationes */
                   s64 castra;      /* -castra: 0 nulla; -I: I nisi
                                     * passus fixus */
                   s64 stelae;      /* -stelae: ut -castra */
                   s64 stelarum_manus;
   constans character* verba;       /* -verba, -kana; NIHIL nulla */
   constans character* kana;
   constans character* programma;   /* argv[0] */
                   s64 aliger;      /* -aliger 1: volans incipit */
                   s64 scansio;     /* -scansio 1: domos, rupes manibus
                                     * scandit */
                   s64 mappa;       /* -mappa: gradus chartae; 0 nulla */
                   s64 pedes;       /* -pedes: 0 positura nuda; -I: I
                                     * nisi passus fixus */
                   s64 circuli;     /* -circuli */
                   s64 pannus;      /* -pannus: 0 tunica rigida; -I: I
                                     * nisi passus fixus */
                   s64 corvi;       /* -corvi: 0 nulli; -I: I nisi
                                     * passus fixus */
                   s64 viae;        /* -viae: 0 aut I; -I tacitum */
                   s64 viatores;    /* -viatores: quot; -I tacitum */
                   s64 lampyrides;  /* -lampyrides: 0 nullae, I, II
                                     * semper in concentu */
                   s64 aves;        /* -aves: 0 nullae; -I: I nisi
                                     * passus fixus */
                   s64 pugna;       /* -pugna: 0 nulla, I limaces;
                                      * -I: I nisi passus fixus */
                   s64 moderamen;   /* -moderamen: 0 verum non legitur;
                                     * -I: I nisi occulta aut ficta */
                   s64 cadentia;    /* -cadentia: 0 nullae, I nix et
                                     * folia cadunt */
                   s64 rogationes;  /* -rogationes: 0 portus
                                     * rogationum non aperitur; II:
                                     * iussa quoque accipit */
                   s64 gyrus;       /* -gyrus: oculi gyrus in
                                     * gradibus; -I: non datus */
                   s64 inclinatio;  /* -inclinatio: gradus;
                                     * INCLINATIO_NULLA: non data */
                   s64 minuta;      /* -minuta: cum -hora */
                   s64 occulta_latitudo;  /* -occulta LxA: fenestra
                                     * occulta, pictura hac
                                     * magnitudine; 0: non */
                   s64   occulta_altitudo;
               integer   argumentorum;   /* linea mandati tota */
             character** argumenta;
                   s64   nubes;       /* -nubes: copia nubium coacta,
                                     * centesimae; -I ex aura */
                   s64 aura;        /* -aura: genus coactum; -I ex
                                     * semine */
                   s64 longinqua;   /* -longinqua: radius terrae
                                     * longinquae; 0 nulla */
                   s64 gramen;      /* -gramen: radius in tesseris,
                                     * 0 nullum */
                   s64 gramen_densitas; /* caespites per unitatem
                                     * quadratam; 0 ordinaria */
                   s64 ventus;      /* -ventus: vis venti in
                                     * centesimis unitatis, 0 nullus */
                   s64 lactea;      /* -lactea: vis viae lacteae in
                                     * centesimis, C ordinaria */
                   s64 tempus_anni; /* -tempus-anni: 0 ver, I aestas
                                     * (ordinarium), II autumnus,
                                     * III hiems */
    constans character* via_defectuum;  /* NIHIL ordinaria */
    constans character* via_rerum;   /* -res: radix bibliothecae rerum;
                                      * NIHIL = RHUBARB_ASSETS aut
                                      * ../rhubarb-assets */
    constans character* via_sonorum; /* -soni: via plagularum soni
                                     * sola; NIHIL = bibliotheca */
    constans character* via_liminis; /* -limen: pictura dum mundus
                                     * paratur (PNG aut JPEG;
                                     * ordinaria
                                     * tools/ambulator_limen.png;
                                     * sine plagula fenestra nigra) */
    constans character* via_liminis_imaginis; /* -limen-imago:
                                     * limen ut monstratur in PNG
                                     * scribitur (inspectio) */
                   s64 sonus;       /* -sonus: volumen centesimis (0
                                     * tacet, ordinarium C, ad CC) */
                   s64 tempus_dies; /* -tempus-dies: dies per tempus
                                     * anni (0: solo iussu mutatur;
                                     * -I: "dies.tempori" tabulae
                                     * communis, III) */
                   s64 transitus;   /* -transitus: ora foraminis in
                                     * unitatibus; 0: margo durus */
                   s64 specula;     /* -specula: unitates; oculus
                                     * tot unitatibus levatur et
                                     * paulum deorsum spectat
                                     * (imagines terrae longinquae);
                                     * 0: non */
                   s64 suspicere;   /* -suspicere: gradus; oculus
                                     * supra arbores levatur et
                                     * sursum spectat (imagines
                                     * caeli); 0: non */
                   b32 visus_liber;
                   s64 terrenum;        /* semen; -1 = nullum */
                   s64 orbis;           /* latus insulae orbis in
                                         * cellis latis; 0: mundus
                                         * vetus sine orbe */
                   s64 radius;
                   s64 hora;       /* -I: non data */
                   s64 nix;        /* centesimae; -I: non data
                                     * (nix plagulae mundi valet) */
                   s64 dies;       /* secundae; -I: non datae */
                   i32 plaga;
                   s64 initium_x;  /* ubi persona in solo sine fine
                                     * incipit */
                   s64  initium_z;
    constans character* genitor;    /* scaena probationis; NIHIL:
                                     * nulla */
                   s64  tempus;     /* anni: 0 ver .. 3 hiems */
                   s64  semen;      /* rei primae */
                   b32  resumere;   /* statum tabellae ultimum */
    constans character* mundus;    /* cum -genitor: plagula
                                    * genitores/G/mundi/M.stml ab
                                    * initio; NIHIL: ordinarius */
           PassusFixus passus;    /* -passus; nullatus: tempus
                                    * verum */
    constans character* capturarum_basis;  /* -capturae-via */
    constans character* via_signaturae;    /* -signatura */
    constans character* capturae;  /* -capturae: quadra */
                   s64  quadra;    /* -quadra: ultimum; 0 non datum */
    /* tabula communis (ambulator_constitutio.h) */
    constans character* additamenta[ADDITAMENTA_MAXIMA];
                   i32  additamentorum;
    constans character* possessiones;  /* -possessiones; NIHIL: ut
                                        * editiones */
    constans character* persona;       /* -persona; NIHIL: servati */
                   s64  electio;        /* -electio; -I ordinarie */
                   s64  editiones;  /* -editiones; -I ordinarie */
                        b32  graphum;       /* -graphum */
                        b32  tactus;        /* -tactus */
                        b32  memoranda;     /* -memora */
         constans character* commentarius;  /* directorium; "-":
                                             * nullus; NIHIL: domi */
} Optiones;

/* mundus in indice personarum mutatus: cursus finitur et alius cum
 * verbis mundi (ambulator_initium.h) statim incipit */
nomen structura {
          b32 petitus;
          i32 mundus;       /* index; mundorum(): nullus nominatus */
    character via[AMBULATOR_SERVATORUM_VIA];   /* persona quae
                                                * intrabat; "": nulla */
} MundiTransitus;

/* partes indicis scaenae, ordine quo adduntur (_scaenam_implere) */
nomen enumeratio {
    PARS_SOLUM = ZEPHYRUM,
    PARS_RUPES,
    PARS_GRAMEN,
    PARS_SAXA,
    PARS_ARBORES,
    PARS_OVES,
    PARS_OPERA,
    PARS_LONGINQUA,
    PARS_CASTELLA,
    PARS_PARTICULAE,
    PARS_PERSONA,
    PARTES_INDICIS
} ParsIndicis;

nomen structura {
                Piscina* piscina;
    InternamentumChorda* intern;
                Volumen* volumen;
        TabulaPixelorum* tabula;
          LudusFenestra* ludus;
     constans character* acta;
    /* tempus ludi: verum, passus fixus (-passus), fictum (-fumus) */
         HorologiumLudi tempus;
                    b32 motus;     /* persona aut latus gradu mutata:
                                    * pingendum */
        QuadrorumCensus census;          /* quadra picta */
         QuadrorumCauda cauda;           /* ultima eorum */
         QuadrorumTardi tardi;           /* post moram */
                Captura captura;
              Ambulator ambulator;
    /* quid pingi non potuit; index quadri in partes divisus (ubi
     * quaeque pars finit) ut dicatur quid absit */
      AmbulatorDefectus defectus;
                    i32 partium_fines[PARTES_INDICIS];
                    s64 persona_visa;    /* ms; -1 nondum exspectata */
                    b32 persona_micat;   /* certamen eam hoc quadro
                                          * celat */
                    i32 vapores_omissi;
                    s64 onus_lectum;     /* ms */
                    i32 statuae_plurimae;   /* tabulae, per cursum */
                    i32 texturae_plurimae;
                    i32 onus_notatum;    /* centesima limitis */
    /* fenestra, moderamen, machina graphica (pictrix NIHIL = via
     * vetus), index scaenae quadri */
            Proscaenium pro;
                    b32 machina;         /* pictor machinae electus */
                    i32 pictor;          /* PICTOR_* */
                    f64 ms_transituum[TRANSITUS_LUCIS];
                    f64 facies_focorum;     /* summae quadrorum */
                    f64 trianguli_focorum;
                                          /* summae: umbrae, caelum,
                                           * scaena, nebula, tonus */
                    i32 generatio;       /* statuarum paratarum */
                    i32 quadra_machinae;
    StatuaPictrixNumeri numeri;          /* quadri ultimi */
    StatuaPraeparatioNumeri praeparatio; /* item */
                    f64 ms_machinae;     /* summa temporum machinae:
                                           * statuae */
                    f64 ms_tabulae;      /* tabula superposita */
                    i32 mensurae;        /* horologia lecta */
                    b32 imago_scripta;   /* -imago ex machina */
    /* solum sine fine (-terrenum): NIHIL = locus voluminis */
          TerrenumVivum terra;
      /* LACUS (orbis-spec gradus IV d): libra aquae per locum; cum
       * -orbis sola. Textura librarum pictori semel fit */
      constans OrbisLibra* orbis_libra;      /* aut NIHIL */
   constans OrbisTerrenum* orbis;            /* aut NIHIL */
          AmbulatorSedes  sedes;            /* insula nova sola */
                OrbisClima clima;            /* -calor N in insula */
             PictrixCopia  fluminum_vertices;
             PictrixCopia  fluminum_indices;
                      i32  fluminum_indicum;
           PictrixTextura  aquae_librae;
                      f32  aquae_maris;
      /* aqua scaenae probationis (statua_fluentum.h); fontes terrae
       * servantur dum scaena sua habet */
             PictrixCopia  scaenae_vertices;
             PictrixCopia  scaenae_indices;
                      i32  scaenae_indicum;
                      i32  scaenae_numerus;  /* officina.scaenarum;
                                              * 0 nulla */
                  Piscina* scaenae_aqua;     /* fontes eius */
     constans AspergoFons* terrae_fontes;
                      i32  terrae_fontium;
                      f32  transitus;      /* ora foraminis; 0 dura */
            TexturaGenita  rupis_tabulae;   /* tegula rupium terreni */
            TexturaGenita  schisti_tabulae[SCHISTUS_FACIERUM];
           TerrenumPetrae  petrae;          /* -schistus N */
                      f32  calor;           /* -calor N */
            TerrenumTofus  tofus;           /* -tofus N */
       TerrenumTofiFontes  fontes_tofi;     /* terra uda circa eos */
            TexturaGenita  tofi_tabulae[TOFUS_FACIERUM];
                    Imago  tofi_nudum;     /* dura iam tincta */
        TerrenumTofiLocus  locus_tofi;     /* regio eum monstrat */
                      b32  locus_tofi_valet;
             OppidumLocus  oppidum;        /* regio eum monstrat */
          OppidumCedentes  cedentes;       /* domus ante personam */
                      b32  oppidum_valet;
         AmbulatorLapides  oppidi_lapides; /* crustae prope oculum */
         AmbulatorOppidum  oppidi_onus;    /* partes quae accessu
                                            * veniunt */
                      b32  oppidi_texturae;    /* conclavibus datae */
                      i32  domus_quadra;   /* quadra foris picta */
                      i32  domus_nullae;   /* ex his: nulla domus */
                      i32  domus_ultimae;  /* trianguli quadri ultimi */
                      b32  oculus_vetus;   /* -oculus-vici 0 */
                      s64  secunda_prima;
                      i32  per_secundam[CXXVIII];
             OppidumMunia* oppidi_munia;   /* NIHIL: -munia 0 */
         AmbulatorCampana  campana;        /* in ecclesia oppidi */
          AmbulatorVicani  vicani;
     TerrenumGranitiLocus  locus_graniti;  /* regio eum monstrat */
                      b32  locus_graniti_valet;
          AmbulatorVallis* vallis;    /* NIHIL: nulla */
        AmbulatorSermones  sermones;       /* vicanorum */
         AmbulatorFumaria  fumaria;        /* camini oppidi */
          AmbulatorLumina  lumina;         /* -lumina-foris */
          StatuaScintilla  lumina_scintillae[AMBULATOR_LUCERNAE_MAXIMAE
                          + AMBULATOR_FOCULI];
                      i32  lumina_scintillarum;
                      b32  foculus_ponendus;
                      s32  luminum_datum;   /* -lumina-foris; -I: tabula */
                      b32  luminum_tentatum;
                      b32  quadri_tempus;
                      f32* quadri_ms;      /* QUADRI_TEMPORA */
                      i32  quadri_numerus;
                      b32  quadri_singuli;  /* -quadri-tempus 2 */
                      s64  quadri_ante;     /* ms, horologium muri */
                      i32  quadri_lecta;
                      i32  operum_fixorum;  /* post PARS_ARBORES et
                                            * oves: quae a tesseris */
                      i32  operum_primum;
                      b32  fumaria_accensa;  /* -fumaria */
                      f32  rupis_tegula;    /* latus eius in unitatibus;
                                           * ZEPHYRUM nondum genita */
                    s64 iter;         /* centrum tesserarum orientem
                                        * versus it (mensura sola) */
                    s64 iter_initium;  /* ms; 0 nondum */
    /* castellum iussum, situs terrae infinitae, situs longinqui */
       AmbulatorCastella castella;
                  Pulvis pulvis;             /* sub pedibus */
                 Aspergo aspergo;            /* lapsuum fluminum */
             StatuaVapor vapores[ASPERGO_MAXIMA];    /* lapsuum,
                                             * deinde pugnae */
                     i32 vaporum_pugnae;
           TerrenumRegio pulveris_regio;     /* color soli */
                     b32 pulveris_regio_valet;
            CadentiaViva cadentia;           /* nix, pluvia, folia */
                    Aura aura;               /* status caeli */
                     b32 aura_valet;         /* terra infinita */
                     b32 aura_coacta;        /* -aura: non mutatur */
                     i32 aurae_semen;
                     f32 ventus_basis;       /* ventus sine aura */
               AuraNubes nubes;             /* motus nubium */
              Rogationes rogationes;         /* portus */
                     b32 iussa_licent;       /* -rogationes II */
                     b32 aura_fluit;         /* iussum: aura coacta
                                              * lente ad metam it */
                    i32 quadra_quieta;      /* quadra continua sine
                                              * opere structo */
                    b32 saltus_pendet;      /* iussum 'i': tesserae
                                              * circa metam struuntur */
                    b32 saltus_fractus;     /* saltus ultimus metam
                                              * non attigit */
                    f32  saltus_x;
                    f32  saltus_z;
                    s64  saltus_initium;     /* tempus ludi, ms */
                integer  argumentorum;       /* linea mandati */
              character** argumenta;
                    f32  nubes_coactae;      /* -nubes; infra 0: ex aura */
    /* oves (grex.h): NIHIL = nullae */
                   Grex* oves;
          TerrenumRegio  regio_ovium;
        constans Statua* ovis;
            MundusForma  ovis_forma;
     StereometriaMatrix* ovis_matrices;
                    s32  ovis_cycli[VI];   /* per GrexStatus */
                    s64  oves_mora;        /* ms ad curam proximam */
                    i32  oves_pictae;      /* quadro ultimo */
                    i32  oves_maximae;
    /* dies et nox (-hora, -dies, claves t T): FALSUM = lux fixa */
                    b32 horologium;
    /* clavis n: lux specularis (materiae physicae) tollitur */
                    i32 acies;           /* ACIES_* (clavis f) */
                    f32 acies_vis;       /* optio; negativa: tabula */
                    f32 ventus;          /* vis venti, unitates */
                    f32 lactea;          /* vis viae lacteae */
    /* TEMPUS ANNI terrae infinitae (0 ver .. III hiems): formae
     * arborum quattuor temporum initio gignuntur; mutatio sub velo
     * nigro fit (bulla X, clavis k, aut dies numerati ante ortum) */
                    i32  tempus_anni;
                    i32  tempus_dies;     /* dies per tempus; 0 numquam */
            GramenMores  graminis_mores;
                    i32  graminis_radius;
    /* PICTURA SIMPLEX (pictura_constitutio.h; clavis F3, index
     * personarum, -tuber) */
                    b32  tuber;           /* nunc valet */
                    f32  acuminis_scala;  /* nunc valet; I: plena */
                    s32  luminis_datum;   /* -lumen; -I: ex tabula */
                    b32  qualitas_data;   /* -qualitas vincit */
                    i32  picturae_radius; /* -radius */
    constans character*  tuberis_series;  /* -tuber */
                    i32  dies_acti;       /* in tempore praesenti */
                    f32  hora_prior;      /* negativa: nondum lecta */
                    i32  veli_status;     /* VELUM_* */
                    f32  velum;           /* 0 apertum .. 1 nigrum */
                    i32* veli_pixela;
         memoriae_index  veli_capacitas;
        TabulaPixelorum  veli_tabula;
               Fenestra* limen_fenestra;  /* NIHIL: limen non
                                           * monstratur */
        TabulaPixelorum limen_tabula;    /* pixela propria */
                    i32 bullae_temporis; /* bullae lectionis prioris */
              Arboretum arboretum;      /* formae arborum, saxorum */
    /* via plagularum soni ("<via>/<fons>.wav") a -soni;
     * NIHIL: bibliotheca rerum, deinde build/soni */
       BibliothecaRerum bibliotheca;
    /* volumen quod cursus legit (datum aut ordinarium) */
              character  via_voluminis[BIBLIOTHECA_RERUM_VIA_MAXIMA];
     constans character* sonus_via;
           SonusAmbiens  sonus;         /* strata et balatus */
            SonusTerrae  sonus_terrae;  /* regio sua: formae castellorum */
                    f32  suspicere;       /* gradus, 0: non */
                    f32  specula;         /* unitates, 0: non */
        ModeramenFictum  fictum;         /* -ficta */
        AmbulatorTactus  tactus;         /* digiti in vitro */
       AmbulatorMensura  mensura;        /* -tactus */
                    s64  initium_ms;     /* cursus coeptus */
            Itinerarium* itinerarium;    /* -ficta @VIA, aut NIHIL */
              character  itineris_imago[LXIV];  /* petita, sine .png */
              Signatura  signatura;      /* -signatura */
          FilumScriptor* signaturae_scriptor;    /* NIHIL: nulla */
    /* ACIES LONGE: trahens sinister tentus (aut clavis l) aciem ad
     * horizontem trahit - persona hebescit, prospectus acuitur */
                    b32 longe_tenta;     /* trahens nunc tentus */
                    b32 longe_clavis;    /* clavis l commutavit */
                    f32 longe;           /* 0 prope .. 1 longe */
                    s64 longe_ms;        /* quadrum prius */
    /* numeri indicis picturae (relatio exitus): maxima per quadrum */
                    f32 umbrarum_radius; /* -umbrae; 0 ordinarius */
                    i32 saxa_maxima;
                    i32 arbores_maximae;
                    b32 sine_nitore;
                    b32 sine_tabulis;
    /* -nix: nix coacta (0 .. 1); negativa: nix plagulae mundi */
                    f32 nix_coacta;
                    f32 hora;            /* 0 .. XXIV */
                    f32 dies_secundae;   /* 0: horologium stat */
                    b32 dies_ex_tabula;      /* sine -dies; homo */
                    b32 tempora_ex_tabula;   /* sine -tempus-dies */
                    b32 dies_redditus;   /* dies personae apertae iam
                                          * positus est: nunc servari
                                          * licet */
                    f32 aquae_altitudo;  /* soli generati */
    /* tabella, index projectorum, mundi probationis (-genitor) */
              Genitores genitores;
      AmbulatorOfficina officina;
    /* tabula communis: mores modulorum et quae additamenta mutant */
    AmbulatorConstitutio constitutio;
                     b32 oves_plenae;     /* -oves 2: mensura */
    /* LIMACES ET CERTAMEN (ambulator_pugna.h; -pugna) */
                      b32  pugna_valet;
           AmbulatorPugna  pugna;
    AmbulatorPugnaPictura* pugnae_pictura;
    /* TELUM SUB CAELO (ambulator_visor.h): bulla aut clavis tenta */
            AmbulatorVisor  visor;
     AmbulatorVisorPictura* visoris_pictura;
                PugnaIctus  ictus;          /* artes ictuum */
       HarenaIctusPictura* ictuum_pictura;
               HarenaSonus  visoris_soni;
                       b32  iactus_bulla;
                       b32  iactus_clavis;
                       b32  adductus_bulla;
                       b32  adductus_clavis;
      AmbulatorPugnaSonus  pugnae_soni;
               SonusIgnis  ignis_sonus;     /* focus castrorum */
                      b32  pugnae_sonant;
             GigasPictura* gigantis_pictura;
               GigasSonus  gigantis_soni;
                      i32  gigantis_id;       /* creatura picta */
                      s32  gigantis_vita;     /* linea picta; -1 */
                      b32  gigantis_apertus;
            TerrenumRegio  regio_limacum;
    /* loca antrorum, castrorum, corvorum; NIHIL sine sitibus */
             CastellaLoca* castella_loca;
                      f32  personae_portata;    /* ad vulpem addita */
                      b32  corda_picta;
                      s32  cordum_pictorum;
    /* ORA ANTRORUM ET HYPOGEA (-antra). hypogeum primo introitu
     * struitur, deinde manet; dum in_hypogeo mundus stat */
           AmbulatorAntra antra;
    /* CASTRA MERCATORUM (-castra); cum portis antrorum traduntur */
          AmbulatorCastra castra;
           SermoMercatoris sermo;
    /* LAPIDES SCRIPTI (-stelae): dum unus luditur mundus stat */
          AmbulatorStelae stelae;
                      b32 cursor_occultus;  /* plena visio */
                      b32 cursor_lapidis;   /* interim monstratur */
    /* -verba, -kana: ad inspiciendum; non servantur */
                  Eruditio eruditio_addita;
    /* CHARTA INSULAE (-mappa) */
          AmbulatorCharta charta_insulae;
              ChartaVisus chartae_visus;
                      i32 chartae_bullae;
                      b32 charta_tacet;
    /* CORVI SUPRA ORA (-corvi) */
           AmbulatorCorvi  corvi;
      AmbulatorLampyrides  lampyrides;     /* -lampyrides */
            AmbulatorViae  viae;           /* -viae */
       AmbulatorViaeOpera  viae_opera;
        AmbulatorViatores  viatores;
    /* AVES PARVAE (-aves) */
            AmbulatorAves  aves;
             StatuaLocata  aliena[ALIENA_MAXIMA];
          constans Statua* alienorum_gressus[ALIENA_MAXIMA];
    /* PINNAE ET IUGA SCHISTI (-insula 1) */
         AmbulatorSchisti  schisti;
         AmbulatorGraniti  graniti;
                       f32  schisti_radius;   /* figurae procul */
        AmbulatorHypogeum* hypogeum;
             Possessiones  possessiones;
          AsseclaePictura* asseclarum_pictura;   /* aut NIHIL */
         AsseclaeEffectus  asseclarum_effectus;
            PraedaPictura  praedae_pictura;
                      b32  praeda_pingitur;
                      f32  nummi_conspicui;  /* secundae */
                      b32  nummi_servandi;
           AmbulatorArtes  artium;        /* tabella sub caelo */
            AmbulatorRota  rota;          /* crux sinistra, Tab */
         AmbulatorPernox  pernox;       /* castra lusoris */
     PossessionesServatae* servatae;      /* NIHIL: non servantur */
                  Piscina* piscina_servati;    /* cum eis moritur */
    /* INITIUM LUDI (ambulator_electio.h; -electio). NIHIL: ludus sine
     * indice personarum currit. Dum in_electione mundus stat */
         AmbulatorElectio* electio;
   AmbulatorElectioScaena* electionis_scaena;
           MundiTransitus* mundi_transitus;    /* vocantis */
                      i32  mundus_indicis;     /* qui nunc patet */
              GradusAequi  electionis_aequi;
                      f32  electionis_mundi;
                      b32  in_electione;
                      b32  electio_intrat;     /* velum clauditur */
    /* sarcina linguae inventa; NIHIL: mercator tacet, lapides stant sed
     * ludi non possunt, hortus clausus est */
       constans character* sarcina;
       constans character* litterae;     /* fons in ea */
    /* HORTUS LAPIDUM (hortus_pictura.h): ex indice aperitur, in
     * indicem reditur. Dum in_horto et in_electione verum manet */
                      b32  hortus_petitur;
                      b32  in_horto;
            HortusPictura* hortus;
                 Eruditio  eruditio_horti;     /* cum -kana: ficta */
                      b32  electio_lusa;       /* mundus iam ab alia
                                                * persona calcatus */
                      s32 electio_ponit;      /* sub velo nigro persona
                                                * ad locum suum it (I)
                                                * aut ad initium (II);
                                                * ZEPHYRUM: neutrum */
          AmbulatorMundus mundus_communis;    /* mundus hominis: ibi
                                                * solum locus lusoris
                                                * servatur */
                      b32 fenestra_clausa;
                      s32 servata_profunditas;
                      i32 amissionis_servata; /* ProscaeniumServata */
                      i32 antrorum_modus;
                      b32 in_hypogeo;
                      b32 intrandum;         /* velum clauditur */
    /* CONCLAVIA oppidi: mundi parvi post ianuas. Dum in_conclavi
     * mundus exterior non pingitur, tempus autem eius pergit */
        AmbulatorConclave* conclave;
             OppidumMunia* munia;
          OppidumConclave  conclavia[CONCLAVIA_MAXIMA];
                      s32  conclaviorum;
         ConclaveTexturae  conclavis_texturae;
            TexturaGenita  conclavis_tectorium;
                      i32  conclavium_modus;
                      s32  conclavis_index;
                      b32  in_conclavi;
                      b32  conclave_intrandum;
                      b32  conclave_exeundum;
                      b32  ostium_tacet;        /* modo exitum est */
                      b32  velum_celere;
                      s64  conclavis_initium;   /* verum: ianua tacta */
                      b32  conclavis_mensurandum;
                      i32  conclavis_introitus; /* quoties */
                      /* tempora inter quadra: 0 foris, 1 intus */
                      i32  loci_quadra[II];
                      i32  loci_tarda[II];     /* ultra L ms */
                      s64  loci_ms[II];
                      s64  loci_maximum[II];
                      s64  loci_ante;
                   Antrum intrandi_os;
                      b32 bulla_intus;       /* tenta cum foras itur:
                                               * tacet donec solvitur */
                      i32 altitudo_petita;   /* tabulae: -altitudo */
    /* UNDA TERRAE (ambulator_unda.h): R, aut baculus sinister
     * pressus; B quoque finit */
                      b32 undae_valet;
            AmbulatorUnda unda;
         AmbulatorCirculi circuli;    /* ante undam: puncta */
          AmbulatorPedes* pedes;      /* NIHIL: -pedes 0 */
           PannusLusoris* pannus;     /* NIHIL: -pannus 0 */
    /* SCANSIO (ambulator_scansio.h): in aere, bulla saltus tenta,
     * versus murum */
                      b32 scansio_valet;
         AmbulatorScansio scansio;
    /* MACHINA VOLANS (ambulator_aliger.h): crux dextra aut G eam
     * vocat; A aut E ascendit, B aut E in solo descendit. aliger_vocandus: -aliger 1, persona ab
     * initio vehitur */
                      b32 aliger_valet;
                      b32 aliger_vocandus;
          AmbulatorAliger aliger;
                      i32 aligeri_bullae;    /* consumptae: tacent
                                              * donec solvuntur */
    /* commentarius quadrorum: NIHIL sine -commentarius */
               Commentarius* commentarius;
           CommentariusOnus  onus;
                        b32  graphum;      /* clavis F5, -graphum */
           CommentariiLinea* notae;
} Cursus;

externus constans ProvenientiaRelatio provenientia_ambulator;

interior s32
usum_imprimere (vacuum)
{
    fprintf(stderr,
        "usus: ambulator [-volumen V] [-fenestra] [-altitudo N]\n"
        "                [-secundae N] [-imago VIA] [-acta DIR]\n"
        "                [-machina] [-machina-plana] [-sine-machina]\n"
        "                [-liber]\n"
        "                [-res VIA] [-soni VIA]\n"
        "                [-terrenum SEMEN [-plaga P] [-radius N]\n"
        "                 [-initium-x X] [-initium-z Z] [-vestita]\n"
        "                 [-schistus 0..100] [-tofus 0..100] [-calor 0..100]\n"
        "                 [-locus-tofi vallis|lingua|mons|cava|coni]\n"
        "                 [-orbis N] [-insula 0|1]\n"
        "                 [-locus-graniti 1]\n"
        "                 [-oppidum SEMEN [-munia 0|1 [-conclavia 0..5]]"
        " [-vicani NUMERUS]\n"
        "                  [-fumaria 0|1] [-lumen 0..5]]\n"
        "                 [-lumina-foris 0..3 [-foculus 0|1]]"
        " [-quadri-tempus 0|1]\n"
        "                 [-operarii N] [-oves N] [-acies N]"
        " [-acies-vis N]\n"
        "                 [-pugna 0|1] [-castra 0|1]"
        " [-stelae 0|1]"
        " [-verba LIST|all] [-kana LIST|all]"
        " [-mappa 0..4]\n"
        " [-corvi 0|1] [-aves 0|1]\n"
        "                 [-aliger 0|1] [-scansio 0|1]"
        " [-lampyrides 0|1|2]\n"
        "                 [-circuli 0|1|2|3]\n"
        "                 [-pannus 0|1] [-pedes 0|1] [-viae 0|1]\n"
        "                 [-viatores NUMERUS]\n"
        "                 [-moderamen 0|1]\n"
        "                 [-pulvis 0|1] [-cadentia 0|1]"
        " [-aura 0..4] [-nubes 0..100]\n"
        "                 [-rogationes 0|1|2] [-gyrus G]"
        " [-inclinatio I] [-minuta M]\n"
        "                 [-additamentum VIA]... [-editiones 0|1]\n"
        "                 [-possessiones VIA] [-electio N]"
        " [-persona TITULUS]\n"
        "                 [-schirmus] [-memora]\n"
        "                 [-occulta LxA] [-defectus VIA|-]\n"
        "       ambulator -rogare VERBUM  (locus, status, castella,"
        " signatura,\n                 mandatum,\n"
        "                 'imago NOMEN.png', 'valores [PRAEFIXUM]',\n"
        "                 'valor NOMEN', 'explica NOMEN';\n"
        "                 cum -rogationes 2 iussa: 'i X Z',\n"
        "                 'specta G [I]', 'hora H', 'tempus-anni N',"
        " 'aura N [1]',\n"
        "                 'nubes N')\n"
        "                 [-castellum SEMEN [-castelli-genus 0..4]\n"
        "                  [-castelli-aetas 0..16]"
        " [-castelli-lapis 0..2]\n"
        "                  [-castelli-textura 0|1]]\n"
        "                 [-castella 0|1] [-ad-castellum]\n"
        "                 [-longinqua 0..8] [-specula N]"
        " [-transitus N]\n"
        "                 [-gramen N] [-gramen-densitas N]"
        " [-ventus N] [-lactea N]]\n"
        "                [-genitor TITULUS [-tempus T] [-semen N]\n"
        "                 [-resumere] [-mundus PLAGULA]]\n"
        "                [-hora H] [-dies SECUNDAE]\n"
        "                [-passus MS [-quadra N] [-capturae N,N,..\n"
        "                 -capturae-via BASIS] [-signatura F]]\n"
        "      ambulator -fumus N [-volumen V] [-altitudo N]\n"
        "                [-imago VIA] [-acta DIR]\n"
        "%s\n", DUCTUS_AUCTOR);
    redde II;
}

/* persona in terra infinita est (non in loco voluminis nec in mundo
 * probationis) */
interior b32
_in_terra (
    constans Cursus* cursus)
{
    redde cursus->terra.tesserae != NIHIL && !cursus->officina.scaena;
}

/* vicani solum dum oppidum onustum est vivunt et pinguntur: qui longe
 * abest eos videre non potest */
interior b32
_vicani_vigent (
    constans Cursus* cursus)
{
    redde _in_terra(cursus) && (!cursus->oppidi_onus.locus
        || ambulator_oppidum_adest(&cursus->oppidi_onus));
}

interior s64
_nunc (
    vacuum* ctx)
{
    Cursus* cursus = (Cursus*)ctx;

    redde horologium_ludi_nunc(&cursus->tempus);
}

/* linea una: ms ab initio et nuntius */
interior vacuum
_notare (
                Cursus* cursus,
    constans character* nuntius)
{
    character via[VIA_MAXIMA];
    character linea[CCLVI];

    si (!cursus->acta)
    {
        redde;
    }
    sprintf(via, "%s/ambulator.acta", cursus->acta);
    sprintf(linea, "[%8lu] %.200s\n",
        (insignatus longus)horologium_ludi_transacta(&cursus->tempus),
        nuntius);
    (vacuum)filum_appendere_literis(via, linea);
}

/* quadrum ultimum ut PNG: ex machina relectum si pictrix praesentat
 * (ANTE praesentationem vocandum), aliter tabula */
interior b32
_imaginem_scribere (
                Cursus* cursus,
    constans character* via)
{
    si (!cursus->pro.pictrix)
    {
        redde ludus_fenestra_imaginem_scribere(cursus->ludus, via);
    }
    redde captura_quadrum_scribere(&cursus->captura,
        cursus->pro.pictrix, cursus->piscina, via);
}

/* CapturaScriptor */
interior b32
_quadrum_capere (
                vacuum* ctx,
    constans character* via)
{
    redde _imaginem_scribere((Cursus*)ctx, via);
}

interior vacuum
_petitioni_respondere (
    Cursus* cursus)
{
    CapturaEventus eventus;

    si (cursus->census.quadra == ZEPHYRUM)
    {
        redde;
    }
    eventus = captura_petitioni_respondere(&cursus->captura,
        _quadrum_capere, cursus);
    si (eventus != CAPTURA_NULLA)
    {
        _notare(cursus, eventus == CAPTURA_SCRIPTA
            ? "imago scripta" : "imago FRACTA");
    }
}

/* quadrum praesens, si in indice capturarum est, in plagulam
 * scribere (ANTE praesentationem, si pictrix praesentat). Fractum
 * hic nominatur; cursus exitum fractum dabit (_capturas_iudicare) */
interior vacuum
_capturam_curare (
    Cursus* cursus)
{
    si (captura_indicis_curare(&cursus->captura, &cursus->tempus.passus,
            _quadrum_capere, cursus) == CAPTURA_FRACTA)
    {
        fprintf(stderr, "ambulator: captura quadri %u scribi non"
            " potest (%s)\n",
            (insignatus integer)cursus->tempus.passus.quadrum,
            cursus->captura.basis);
    }
}

/* post cursum: captae omnes quae petitae? */
interior b32
_capturas_iudicare (
    constans Cursus* cursus)
{
    si (!cursus->tempus.passus.activus)
    {
        redde VERUM;
    }
    imprimere("ambulator: passus fixus: quadra %u, tempus ludi %ld ms,"
        " capturae %u ex %u\n",
        (insignatus integer)cursus->tempus.passus.quadrum,
        (longus)(cursus->tempus.passus.nunc
            - cursus->tempus.ludi_initium),
        (insignatus integer)cursus->captura.scriptae,
        (insignatus integer)cursus->tempus.passus.capturarum);
    redde cursus->captura.scriptae == cursus->tempus.passus.capturarum;
}

interior vacuum
_pictorem_commutare (
    Cursus* cursus)
{
    si (!cursus->pro.sp)
    {
        _notare(cursus, "pictor machinae hic deest");
        redde;
    }
    cursus->pictor   = (cursus->pictor + I) % PICTORES;
    cursus->machina  = cursus->pictor != PICTOR_PROGRAMMA;
    mundus_latus_machinam_ponere(&cursus->ambulator.latus,
        cursus->machina);
    _notare(cursus, cursus->pictor == PICTOR_LUCIS
        ? "pictor: machina cum luce"
        : cursus->pictor == PICTOR_PLANUS ? "pictor: machina plana"
        : "pictor: programma");
}

/* meta monstrata in orbem: pictura finalis, deinde quaeque meta
 * ordinis */
interior vacuum
_metam_commutare (
    Cursus* cursus)
{
            PictrixOrdo* ordo = statua_pictrix_ordo(cursus->pro.sp);
     constans character* monstrata;
              character  linea[C];
                    i32  sequens;
                    i32  k;

    si (!ordo)
    {
        redde;
    }
    monstrata  = pictrix_ordo_monstrata(ordo);
    sequens    = ZEPHYRUM;
    per (k = ZEPHYRUM; monstrata && k < pictrix_ordo_metae(ordo); k++)
    {
        si (strcmp(monstrata, pictrix_ordo_metae_titulus(ordo, k))
            == ZEPHYRUM)
        {
            sequens = k + I;
        }
    }
    /* ultra ultimam: titulus NIHIL, pictura finalis */
    (vacuum)pictrix_ordo_monstrare(ordo,
        pictrix_ordo_metae_titulus(ordo, sequens));
    monstrata = pictrix_ordo_monstrata(ordo);
    sprintf(linea, "meta monstrata: %s", monstrata ? monstrata
        : "pictura finalis");
    _notare(cursus, linea);
}

interior vacuum
_transitum_commutare (
    Cursus* cursus,
       i32  index)
{
           PictrixOrdo* ordo = statua_pictrix_ordo(cursus->pro.sp);
    constans character* titulus;
             character  linea[C];
                   b32  activus;

    titulus = pictrix_ordo_transitus_titulus(ordo, index);
    si (!titulus)
    {
        redde;
    }
    activus = !pictrix_ordo_transitus_activus(ordo, titulus);
    (vacuum)pictrix_ordo_transitum_ponere(ordo, titulus, activus);
    sprintf(linea, "transitus %s: %s", titulus, activus ? "accensus"
        : "exstinctus");
    _notare(cursus, linea);
}

interior vacuum
_arbores_temporis_ponere (
    Cursus* cursus);

interior vacuum
_gramen_temporis_ponere (
    Cursus* cursus);

#define VELUM_NULLUM      ZEPHYRUM
#define VELUM_CLAUDITUR   I
#define VELUM_APERITUR    II
#define VELI_SECUNDAE     0.6f   /* in utramque partem */
#define VELI_OSTII        0.16f  /* item, ad ianuam domus */
#define TEMPORIS_HORA     5.0f   /* dies ante ortum numeratur */
#define CASTRORUM_HOSTIS  12.0f  /* propior: castra non ponuntur */

/* tempus anni statim ponere: arbores, gramen et opera situum id
 * sequuntur. Velum transitus et iussum portus hinc */
interior vacuum
_tempus_anni_ponere (
    Cursus* cursus,
       i32  tempus_anni)
{
    cursus->tempus_anni  = tempus_anni % IV;
    cursus->dies_acti    = ZEPHYRUM;
    _arbores_temporis_ponere(cursus);
    _gramen_temporis_ponere(cursus);
    ambulator_castella_opera_dare(&cursus->castella,
        cursus->tempus_anni);
}

/* mutatio temporis anni incipit: velum clauditur, sub nigro tempus
 * proximum venit, velum aperitur. Extra terram infinitam nihil */
interior vacuum
_tempus_mutare_incipere (
    Cursus* cursus)
{
    si (   !_in_terra(cursus)
        || cursus->veli_status != VELUM_NULLUM)
    {
        redde;
    }
    cursus->veli_status = VELUM_CLAUDITUR;
}

/* unda terrae incipit aut finitur, ubi persona libera est */
interior vacuum
_undam_premere (
    Cursus* cursus)
{
    MundusLatusMontatio* m = &cursus->ambulator.latus;

    si (   !cursus->undae_valet || !_in_terra(cursus)
        || mundus_latus_intus(m) || cursus->saltus_pendet
        || cursus->veli_status        == VELUM_CLAUDITUR
        || m->iactor.tormentum.status != TORMENTUM_QUIES)
    {
        redde;
    }
    si (cursus->aliger_valet && ambulator_aliger_tenet(&cursus->aliger))
    {
        redde;
    }
    si (ambulator_scansio_tenet(&cursus->scansio))
    {
        redde;
    }
    ambulator_undam_premere(&cursus->unda, &m->lusor);
}

/* persona libera est: machina volans vocari et ascendi potest */
interior b32
_aliger_licet (
    constans Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;

    redde cursus->aliger_valet && _in_terra(cursus)
        && !mundus_latus_intus(m) && !cursus->saltus_pendet
        && cursus->veli_status        != VELUM_CLAUDITUR
        && m->iactor.tormentum.status == TORMENTUM_QUIES
        && !ambulator_unda_tenet(&cursus->unda)
        && !ambulator_scansio_tenet(&cursus->scansio);
}

/* machina a tergo ad personam venit */
interior vacuum
_aligerum_vocare (
    Cursus* cursus)
{
    MundusLusor* lusor = &cursus->ambulator.latus.lusor;

    si (   !_aliger_licet(cursus)
        || ambulator_aliger_tenet(&cursus->aliger)
        || ambulator_aliger_propinquus(&cursus->aliger, lusor))
    {
        redde;
    }
    si (ambulator_aligerum_vocare(&cursus->aliger, lusor))
    {
        _notare(cursus, "machina volans venit");
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
}

/* bulla agendi iuxta machinam ascendit (ostium propinquum praecedit);
 * vehens descendit. Redde: VERUM si bulla consumpta est */
interior b32
_aligerum_agere (
    Cursus* cursus)
{
    MundusLatusMontatio* m = &cursus->ambulator.latus;

    si (   !_aliger_licet(cursus)
        || (!ambulator_aliger_tenet(&cursus->aliger)
            && m->ostium_propinquum >= ZEPHYRUM))
    {
        redde FALSUM;
    }
    redde ambulator_aligerum_agere(&cursus->aliger, &m->lusor);
}

interior vacuum
_possessiones_condere (
    Cursus* cursus);

/* in unda, in machina volante, in muro: nec emit nec mercem spectat */
interior b32
_vehitur (
    constans Cursus* cursus)
{
    redde ambulator_unda_tenet(&cursus->unda)
        || ambulator_aliger_tenet(&cursus->aliger)
        || ambulator_scansio_tenet(&cursus->scansio);
}

interior vacuum
_telum_solvere (
    Cursus* cursus);

/* persona in solo quieto stat, nemo eam petit */
interior b32
_lapis_licet (
    Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;
           constans MundusCorpus* c = &m->lusor.corpus;
                             i32  k;

    si (   !ambulator_stelae_ad_lapidem(&cursus->stelae)
        || !_in_terra(cursus) || mundus_latus_intus(m) || c->in_aere
        || cursus->saltus_pendet
        || _vehitur(cursus)
        || cursus->veli_status != VELUM_NULLUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; cursus->pugna_valet && k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* h =
            &cursus->pugna.pugna.creaturae[k];
                           f32  d_x = h->x - c->x;
                           f32  d_z = h->z - c->z;

        si (   h->id != ZEPHYRUM && h->vita > ZEPHYRUM && h->vidit
            && d_x * d_x + d_z * d_z < HOSTIS_PROPE * HOSTIS_PROPE)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* mundus stat: quae tenentur solvuntur */
interior vacuum
_lapis_incipit (
    Cursus* cursus)
{
    _telum_solvere(cursus);
    mundus_latus_focus_amissus(&cursus->ambulator.latus);
    cursus->longe_tenta = FALSUM;
    _possessiones_condere(cursus);
    ambulator_pingendum_ponere(&cursus->ambulator);
}

/* bulla ictus: apud mercem emit, ad lapidem scriptum eum aperit, alibi
 * ferit */
interior vacuum
_ferire (
    Cursus* cursus)
{
    s32  plena  = cursus->constitutio.pugna.vita;
    s32* vita  = cursus->pugna_valet
        ? &cursus->pugna.pugna.athletae[ZEPHYRUM].vita : NIHIL;
    b32 emptum;

    si (   _vehitur(cursus) || !ambulator_castra_emere(&cursus->castra,
        &cursus->possessiones.peculium,
        &cursus->constitutio.mercium.peculium, vita, plena, &emptum))
    {
        si (_lapis_licet(cursus) && ambulator_stelam_aperire(
            &cursus->stelae, &cursus->possessiones.stelae,
            &cursus->possessiones.eruditio))
        {
            _lapis_incipit(cursus);
            redde;
        }
        ambulator_pugna_ferire(&cursus->pugna);
        redde;
    }
    si (emptum)
    {
        _possessiones_condere(cursus);
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
}

/* tabella artium sub caelo: @e aut @n (alterum NIHIL) eam aperit */
interior vacuum
_arborem_aperire (
                       Cursus* cursus,
             constans Eventus* e,
    constans ModeramenNotitia* n)
{
    si (   !cursus->pro.pictrix || !_in_terra(cursus)
        || !cursus->artium.scriptura
        || cursus->veli_status != VELUM_NULLUM)
    {
        redde;
    }
    ambulator_artes_aperire(&cursus->artium, e, n);
    _telum_solvere(cursus);
    mundus_latus_focus_amissus(&cursus->ambulator.latus);
    cursus->longe_tenta = FALSUM;
}

/* dum patet omnia capit; aliter U eam aperit. Redde: VERUM si clavis
 * consumpta */
interior b32
_clavem_artium (
              Cursus* cursus,
    constans Eventus* e)
{
    si (cursus->artium.arbor.patet)
    {
        ambulator_artes_clavis(&cursus->artium, e);
        redde VERUM;
    }
    si (   e->genus != EVENTUS_CLAVIS_DEPRESSUS || !_in_terra(cursus)
        || (e->datum.clavis.runa != 'u' && e->datum.clavis.runa != 'U')
        || (e->datum.clavis.modificantes
            & (MOD_SUPER | MOD_IMPERIUM | MOD_ALT)))
    {
        redde FALSUM;
    }
    si (e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA)
    {
        _arborem_aperire(cursus, e, NIHIL);
    }
    redde VERUM;
}

/* dum lapis luditur omnia ei dantur. Redde: VERUM si captum est */
interior b32
_clavem_lapidis (
              Cursus* cursus,
    constans Eventus* e)
{
    si (!ambulator_stelae_tenet(&cursus->stelae))
    {
        redde FALSUM;
    }
    ambulator_stelae_eventum(&cursus->stelae, e);
    redde VERUM;
}

interior b32
_notitiam_lapidis (
              Cursus* cursus,
    ModeramenNotitia* notitia)
{
    si (!ambulator_stelae_tenet(&cursus->stelae))
    {
        redde FALSUM;
    }
    ambulator_stelae_notitia(&cursus->stelae, notitia);
    /* A quae ultima lapidem clausit foris tacet donec solvitur */
    cursus->bulla_intus      = VERUM;
    cursus->bullae_temporis  = notitia->lectio.bullae;
    memset(&notitia->lectio, ZEPHYRUM, magnitudo(notitia->lectio));
    ambulator_notitiam_accipere(&cursus->ambulator, notitia);
    redde VERUM;
}

interior vacuum
_chartam_reddere (
    Cursus* cursus);

/* CHARTA: M aut bulla "view" eam aperit dum persona in terra est; dum
 * patet mundus stat */
interior b32
_charta_licet (
    constans Cursus* cursus)
{
    redde cursus->chartae_visus.ligatus
        && !cursus->chartae_visus.patet
        && ambulator_charta_potest(&cursus->charta_insulae)
        && _in_terra(cursus) && !cursus->in_electione
        && !cursus->in_hypogeo && !cursus->in_horto
        && !cursus->saltus_pendet
        && !cursus->officina.tabella.aperta
        && !cursus->officina.index.apertus
        && !cursus->artium.arbor.patet
        && !rota_patet(&cursus->rota.rota)
        && cursus->pernox.pernox.status == PERNOX_ABEST
        && !ambulator_stelae_tenet(&cursus->stelae)
        && cursus->veli_status == VELUM_NULLUM;
}

/* mus videtur dum lapis luditur aut charta patet */
interior vacuum
_cursorem_ponere (
    Cursus* cursus,
       b32  videtur)
{
    si (!cursus->cursor_occultus || videtur == cursus->cursor_lapidis)
    {
        redde;
    }
    cursus->cursor_lapidis = videtur;
    si (videtur)
    {
        fenestra_ostendere_cursorem(cursus->pro.fenestra);
    }
    alioquin
    {
        fenestra_occultare_cursorem(cursus->pro.fenestra);
    }
}

/* via UNA: clavis, bulla, aut rota iussorum */
interior b32
_chartam_aperire (
    Cursus* cursus)
{
    si (   !_charta_licet(cursus)
        || !charta_visum_aperire(&cursus->chartae_visus))
    {
        redde FALSUM;
    }
    _lapis_incipit(cursus);
    _cursorem_ponere(cursus, VERUM);
    redde VERUM;
}

interior b32
_maiuscula (
    constans Eventus* e)
{
    redde (e->datum.clavis.modificantes & (MOD_SHIFT
        | MOD_SHIFT_SINISTER | MOD_SHIFT_DEXTER)) != ZEPHYRUM;
}

/* Redde: VERUM si eventus chartae est */
interior b32
_clavem_chartae (
              Cursus* cursus,
    constans Eventus* e)
{
    si (cursus->chartae_visus.patet)
    {
        charta_visus_eventum(&cursus->chartae_visus, e);
        /* magnitudo fenestrae et focus etiam ceteris nuntiantur */
        redde e->genus == EVENTUS_CLAVIS_DEPRESSUS
            || e->genus == EVENTUS_CLAVIS_LIBERATUS
            || e->genus == EVENTUS_TEXTUS
            || (e->genus >= EVENTUS_MUS_DEPRESSUS
                && e->genus <= EVENTUS_MUS_DUPLEX);
    }
    redde e->genus == EVENTUS_CLAVIS_DEPRESSUS
        && e->datum.clavis.runa == 'm'
        && !_maiuscula(e)
        && e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA
        && _chartam_aperire(cursus);
}

interior b32
_notitiam_chartae (
              Cursus* cursus,
    ModeramenNotitia* notitia)
{
    i32 signum  = (i32)I << MODERAMEN_BULLA_SELECTIO;
    i32 bullae  = notitia->genus == MODERAMEN_NOTITIA_MUTATA
        ? notitia->lectio.bullae : ZEPHYRUM;
    b32 pressa  = (bullae & signum) != ZEPHYRUM
        && !(cursus->chartae_bullae & signum);

    cursus->chartae_bullae = bullae;
    si (cursus->chartae_visus.patet)
    {
        charta_visus_notitia(&cursus->chartae_visus, notitia);
    }
    alioquin si (!pressa || !_chartam_aperire(cursus))
    {
        /* bulla quae chartam clausit tabellam officinae non aperit */
        cursus->charta_tacet = cursus->charta_tacet && (bullae & signum);
        si (cursus->charta_tacet)
        {
            notitia->lectio.bullae ^= signum;
        }
        redde FALSUM;
    }
    /* bulla quae chartam claudit foris tacet donec solvitur */
    cursus->charta_tacet     = VERUM;
    cursus->bulla_intus      = VERUM;
    cursus->bullae_temporis  = bullae;
    ambulator_undam_exitum_tacere(&cursus->unda, (bullae
        & ((i32)I << MODERAMEN_BULLA_DEXTRA)) != ZEPHYRUM);
    memset(&notitia->lectio, ZEPHYRUM, magnitudo(notitia->lectio));
    ambulator_notitiam_accipere(&cursus->ambulator, notitia);
    redde VERUM;
}

/* dum tabella patet notitia ei datur; ambulator baculos quietos et
 * bullas solutas videt. Redde: VERUM si capta est */
interior b32
_notitiam_artium (
              Cursus* cursus,
    ModeramenNotitia* notitia)
{
    si (!cursus->artium.arbor.patet)
    {
        redde FALSUM;
    }
    ambulator_artes_notitia(&cursus->artium, notitia);
    cursus->bullae_temporis = notitia->lectio.bullae;
    ambulator_undam_exitum_tacere(&cursus->unda, (cursus->bullae_temporis
        & ((i32)I << MODERAMEN_BULLA_DEXTRA)) != ZEPHYRUM);
    memset(&notitia->lectio, ZEPHYRUM, magnitudo(notitia->lectio));
    ambulator_notitiam_accipere(&cursus->ambulator, notitia);
    redde VERUM;
}

/* ====================================================
 * ROTA IUSSUUM et CASTRA (ambulator_rota.h, ambulator_pernox.h)
 * ==================================================== */

/* FALSUM: castra in rota non offeruntur, cetera manent */
#define CASTRA_IN_ROTA  VERUM

nomen enumeratio {
    IUSSUM_CASTRA = ZEPHYRUM,
    IUSSUM_ALIGER,
    IUSSUM_TORMENTUM,
    IUSSUM_UNDA,
    IUSSUM_ARTES,
    IUSSUM_INDEX,
    IUSSUM_CHARTA
} IussumRotae;

hic_manens constans character* constans ICON_CASTRORUM[XVI] = {
    ".......#........",
    "......##........",
    "......###.......",
    ".....####.#.....",
    "....#####.##....",
    "....##o######...",
    "...##ooo##o##...",
    "...##ooo#oo##...",
    "...##oooooo##...",
    "....##oooo##....",
    ".....######.....",
    "..##........##..",
    "...####..####...",
    ".....######.....",
    "...####..####...",
    "..##........##.."
};

hic_manens constans character* constans ICON_CHARTAE[XVI] = {
    "................",
    ".###........###.",
    ".#..###..###..#.",
    ".#...o.##..o..#.",
    ".#...o..#.....#.",
    ".#..o...#..o..#.",
    ".#......#.....#.",
    ".#.oo...#.o...#.",
    ".#...o..#.....#.",
    ".#......#.#.#.#.",
    ".#..o...#..#..#.",
    ".#...o..#.#.#.#.",
    ".#..###..###..#.",
    ".###........###.",
    "................",
    "................"
};

hic_manens constans character* constans ICON_ALIGERI[XVI] = {
    "................",
    "................",
    "...##########...",
    "...##########...",
    ".....o....o.....",
    ".....o....o....#",
    "##...o.oo.o....#",
    "###..o####o....#",
    "###############.",
    "###############.",
    "##..##########.#",
    "......oooo.....#",
    ".....##..##....#",
    ".....##..##.....",
    "................",
    "................"
};

hic_manens constans character* constans ICON_TORMENTI[XVI] = {
    "................",
    "...........##...",
    "..........####..",
    ".........#####..",
    ".......######...",
    "......#####.....",
    "....######......",
    "...######.......",
    "..######........",
    "..#####.........",
    "...##.####......",
    ".....##oo##.....",
    "....##o##o##....",
    "....##o##o##....",
    ".....##oo##.....",
    "......####......"
};

hic_manens constans character* constans ICON_UNDAE[XVI] = {
    "................",
    "......#####.....",
    "....#########...",
    "...####...####..",
    "..####......##..",
    "..###........#..",
    ".####...........",
    ".####...........",
    ".#####..........",
    ".######.........",
    ".########.....##",
    "################",
    "################",
    "oooooooooooooooo",
    "................",
    "................"
};

hic_manens constans character* constans ICON_ARTIUM[XVI] = {
    "......####......",
    "......####......",
    "......####......",
    ".......##.......",
    ".......##.......",
    "...##########...",
    "...##..##..##...",
    ".####..##..####.",
    ".####.####.####.",
    ".####.####.####.",
    "...o..####..o...",
    "...o........o...",
    ".oooo......oooo.",
    ".oooo......oooo.",
    ".oooo......oooo.",
    "................"
};

hic_manens constans character* constans ICON_INDICIS[XVI] = {
    "................",
    ".##############.",
    ".##############.",
    ".#............#.",
    ".#.oo.#######.#.",
    ".#.oo.........#.",
    ".#............#.",
    ".#.oo.#######.#.",
    ".#.oo.........#.",
    ".#............#.",
    ".#.oo.#######.#.",
    ".#.oo.........#.",
    ".#............#.",
    ".##############.",
    "................",
    "................"
};

/* hostis tam prope est ut nemo dormiat */
interior b32
_hostis_prope (
    constans Cursus* cursus)
{
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
                      i32  k;

    si (!cursus->pugna_valet)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* h  = &cursus->pugna.pugna.creaturae[k];
                           f32  dx = h->x - c->x;
                           f32  dz = h->z - c->z;

        si (   h->adest && h->vita > 0
            && dx * dx + dz * dz < CASTRORUM_HOSTIS * CASTRORUM_HOSTIS)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* cur hic nunc persona libera non sit; NIHIL: libera est */
interior constans character*
_occupatio (
    constans Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;

    si (mundus_latus_intus(m))
    {
        redde "Not indoors";
    }
    si (cursus->saltus_pendet || cursus->veli_status != VELUM_NULLUM)
    {
        redde "Not right now";
    }
    si (m->iactor.tormentum.status != TORMENTUM_QUIES)
    {
        redde "Not while aiming the cannon";
    }
    redde NIHIL;
}

/* cur hic nunc castra poni non possint; NIHIL: possunt, et locus
 * in cursus->pernox iam inventus est */
interior constans character*
_castrorum_negatio (
    Cursus* cursus)
{
     constans MundusSolum* solum =
        cursus->ambulator.latus.lusor.mundus.solum;
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
      constans character* causa = _occupatio(cursus);

    si (causa)
    {
        redde causa;
    }
    si (ambulator_unda_tenet(&cursus->unda))
    {
        redde "Stop surfing first";
    }
    si (cursus->aliger_valet && ambulator_aliger_tenet(&cursus->aliger))
    {
        redde "Land first";
    }
    si (   c->status == MUNDUS_STATUS_NATAT
        || c->status == MUNDUS_STATUS_FLUITAT
        || (solum && solum->fundi && c->y < solum->aquae_altitudo))
    {
        redde "Not in the water";
    }
    si (c->scandit)
    {
        redde "Not on a wall";
    }
    si (c->in_aere)
    {
        redde "Stand on the ground first";
    }
    si (_hostis_prope(cursus))
    {
        redde "Enemies are too close";
    }
    redde ambulator_pernoctis_locum_quaerere(&cursus->pernox,
        solum, c->x, c->y, c->z, c->facies) ? NIHIL
        : "No level ground for a fire here";
}

/* iussa quae rota ostendit: linea una per iussum. Titulus brevis
 * (VIII litterae), causa cur nunc non liceat aut NIHIL */
interior vacuum
_iussa_rotae_ponere (
    Cursus* cursus)
{
            RotaIussuum* r         = &cursus->rota.rota;
    constans character* occupatio = _occupatio(cursus);
                    b32 in_unda   = ambulator_unda_tenet(&cursus->unda);

    rota_vacare(r);
    si (CASTRA_IN_ROTA)
    {
        (vacuum)rota_addere(r, "Camp", ICON_CASTRORUM,
            _castrorum_negatio(cursus), IUSSUM_CASTRA);
    }
    (vacuum)rota_addere(r, "Map", ICON_CHARTAE,
        _charta_licet(cursus) ? NIHIL : "No map of this place",
        IUSSUM_CHARTA);
    si (cursus->aliger_valet)
    {
        (vacuum)rota_addere(r, "Flyer", ICON_ALIGERI, occupatio
            ? occupatio : in_unda ? "Stop surfing first"
            : ambulator_aliger_tenet(&cursus->aliger)
                ? "You are flying already" : NIHIL, IUSSUM_ALIGER);
    }
    (vacuum)rota_addere(r, "Skills", ICON_ARTIUM, NIHIL, IUSSUM_ARTES);
    (vacuum)rota_addere(r, "Cannon", ICON_TORMENTI, occupatio
        ? occupatio : _vehitur(cursus) ? "Not while riding" : NIHIL,
        IUSSUM_TORMENTUM);
    si (cursus->undae_valet)
    {
        (vacuum)rota_addere(r, "Surf", ICON_UNDAE, occupatio
            ? occupatio : cursus->aliger_valet
                && ambulator_aliger_tenet(&cursus->aliger)
                ? "Land first" : NIHIL, IUSSUM_UNDA);
    }
    /* index mundorum et generum, quem Tab olim aperiebat */
    (vacuum)rota_addere(r, "Worlds", ICON_INDICIS, NIHIL, IUSSUM_INDEX);
}

/* mundus stabit: iussa tenta solvuntur */
interior vacuum
_personam_sistere (
    Cursus* cursus)
{
    _telum_solvere(cursus);
    mundus_latus_focus_amissus(&cursus->ambulator.latus);
    cursus->longe_tenta = FALSUM;
    ambulator_pingendum_ponere(&cursus->ambulator);
}

interior vacuum
_rotam_aperire (
    Cursus* cursus,
       b32  per_moderamen)
{
    si (   !cursus->pro.pictrix || !_in_terra(cursus)
        || cursus->chartae_visus.patet
        || cursus->veli_status != VELUM_NULLUM)
    {
        redde;
    }
    _iussa_rotae_ponere(cursus);
    si (ambulator_rotam_aperire(&cursus->rota, per_moderamen))
    {
        _personam_sistere(cursus);
    }
}

/* officina genitoris patet: Tab eam claudit, rotam non aperit */
interior b32
_index_patet (
    constans Cursus* cursus)
{
    redde cursus->officina.index.apertus
        || cursus->officina.tabella.aperta;
}

/* rota aut castra tenent: omnia eis dantur; aliter Tab rotam aperit.
 * Redde: VERUM si clavis consumpta */
interior b32
_clavem_rotae (
              Cursus* cursus,
    constans Eventus* e)
{
    si (ambulator_pernox_tenet(&cursus->pernox))
    {
        ambulator_pernoctem_clavis(&cursus->pernox, e);
        redde VERUM;
    }
    si (rota_patet(&cursus->rota.rota))
    {
        ambulator_rotam_clavis(&cursus->rota, e);
        redde VERUM;
    }
    si (   e->genus != EVENTUS_CLAVIS_DEPRESSUS || !_in_terra(cursus)
        || cursus->artium.arbor.patet || _index_patet(cursus)
        || cursus->chartae_visus.patet
        || (s32)e->datum.clavis.clavis != CLAVIS_TABULA
        || (e->datum.clavis.modificantes
            & (MOD_SUPER | MOD_IMPERIUM | MOD_ALT)))
    {
        redde FALSUM;
    }
    si (e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA)
    {
        _rotam_aperire(cursus, FALSUM);
    }
    redde VERUM;
}

/* ut _notitiam_artium */
interior b32
_notitiam_rotae (
              Cursus* cursus,
    ModeramenNotitia* notitia)
{
    si (ambulator_pernox_tenet(&cursus->pernox))
    {
        ambulator_pernoctem_notitia(&cursus->pernox, notitia);
    }
    alioquin si (rota_patet(&cursus->rota.rota))
    {
        ambulator_rotam_notitia(&cursus->rota, notitia);
    }
    alioquin
    {
        redde FALSUM;
    }
    /* A quae hic confirmavit et adhuc tenetur saltum non facit, nec
     * bulla chartae hic pressa eam postea aperit */
    cursus->bulla_intus      = VERUM;
    cursus->bullae_temporis  = notitia->lectio.bullae;
    cursus->chartae_bullae   = notitia->lectio.bullae;
    ambulator_undam_exitum_tacere(&cursus->unda, (cursus->bullae_temporis
        & ((i32)I << MODERAMEN_BULLA_DEXTRA)) != ZEPHYRUM);
    memset(&notitia->lectio, ZEPHYRUM, magnitudo(notitia->lectio));
    ambulator_notitiam_accipere(&cursus->ambulator, notitia);
    redde VERUM;
}

/* TELUM SUB CAELO: persona foris est, tormentum quiescit */
interior b32
_telum_licet (
    constans Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;

    redde cursus->pugna_valet && _in_terra(cursus)
        && !mundus_latus_intus(m)
        && m->iactor.tormentum.status == TORMENTUM_QUIES;
}

interior vacuum
_telum_solvere (
    Cursus* cursus)
{
    cursus->iactus_bulla     = FALSUM;
    cursus->iactus_clavis    = FALSUM;
    cursus->adductus_bulla   = FALSUM;
    cursus->adductus_clavis  = FALSUM;
}

interior vacuum
_telum_commutare (
    Cursus* cursus)
{
    si (!_telum_licet(cursus))
    {
        redde;
    }
    ambulator_visor_commutare(&cursus->visor);
    _telum_solvere(cursus);
    ambulator_pingendum_ponere(&cursus->ambulator);
}

/* telum in manu idem sub caelo et sub terra est: arbor artium id tenet
 * et cum ea servatur */
interior vacuum
_telum_sequi (
    Cursus* cursus)
{
    telum_mutare(&cursus->visor.manus,
        (Telum)cursus->possessiones.artes.tela[ZEPHYRUM]);
}

interior vacuum
_telum_aliud (
    Cursus* cursus,
       b32  prius)
{
    artes_telum_mutare(&cursus->possessiones.artes, ZEPHYRUM, prius);
    _telum_sequi(cursus);
    _possessiones_condere(cursus);
    ambulator_pingendum_ponere(&cursus->ambulator);
}

#define BITUM(b)  ((i32)I << MODERAMEN_BULLA_##b)

/* BULLAE SUB CAELO, quas ambulator aliter legit (@pressae: modo
 * depressae). Y telum promit et condit, LB et RB telum mutant; crux
 * deorsum tormentum est (Y ambulatori), crux dextra machinam volantem
 * vocat (_bullas_aligeri), crux sinistra rotam
 * iussuum aperit (_bullam_temporis_capere). Telo prompto RT iacit et LT
 * adducit: tum persona sponte currit nisi iacit aut adducit */
interior i32
_bullas_teli (
                     Cursus* cursus,
    constans ModeramenLectio* lectio,
                        i32  bullae,
                        i32  pressae)
{
    i32 aliae = bullae & (BITUM(SUPERA) | BITUM(UMERUS_SINISTER)
        | BITUM(UMERUS_DEXTER) | BITUM(CRUX_DEORSUM)
        | BITUM(CRUX_SINISTRA) | BITUM(CRUX_DEXTRA));
    i32 fructus = bullae ^ aliae;

    si (pressae & BITUM(SUPERA))
    {
        _telum_commutare(cursus);
    }
    si (pressae & (BITUM(UMERUS_SINISTER) | BITUM(UMERUS_DEXTER)))
    {
        _telum_aliud(cursus,
            (pressae & BITUM(UMERUS_SINISTER)) != ZEPHYRUM);
    }
    fructus |= (aliae & BITUM(CRUX_DEORSUM)) ? BITUM(SUPERA) : ZEPHYRUM;
    fructus |= (aliae & BITUM(CRUX_SINISTRA)) ? BITUM(UMERUS_SINISTER)
        : ZEPHYRUM;
    fructus |= (aliae & BITUM(CRUX_DEXTRA)) ? BITUM(UMERUS_DEXTER)
        : ZEPHYRUM;
    cursus->iactus_bulla    = FALSUM;
    cursus->adductus_bulla  = FALSUM;
    si (cursus->visor.promptum && _telum_licet(cursus))
    {
        cursus->iactus_bulla    = (bullae & BITUM(TRAHENS_DEXTER))
            != ZEPHYRUM;
        cursus->adductus_bulla  = (bullae & BITUM(TRAHENS_SINISTER))
            != ZEPHYRUM;
        fructus ^= fructus & BITUM(TRAHENS_DEXTER);
        si (   !cursus->iactus_bulla && !cursus->adductus_bulla
            && ambulator_visor_currit(lectio->sinister_x,
                lectio->sinister_y))
        {
            fructus |= BITUM(TRAHENS_DEXTER);
        }
    }
    redde fructus;
}

/* Q telum promit et condit, C iacit (conditum promit), Z adducit,
 * ',' et '.' telum mutant; H tormentum est, C ambulatori. Redde: VERUM
 * si clavis consumpta */
interior b32
_clavem_teli (
     Cursus* cursus,
    Eventus* e)
{
    b32 pressa = e->genus == EVENTUS_CLAVIS_DEPRESSUS;
    b32 nova   = pressa
        && e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA;

    si (e->genus == EVENTUS_DEFOCUS)
    {
        _telum_solvere(cursus);
        redde FALSUM;
    }
    si (   !cursus->pugna_valet || !_in_terra(cursus)
        || mundus_latus_intus(&cursus->ambulator.latus)
        || (!pressa && e->genus != EVENTUS_CLAVIS_LIBERATUS)
        || (pressa && (e->datum.clavis.modificantes
               & (MOD_SUPER | MOD_IMPERIUM | MOD_ALT))))
    {
        redde FALSUM;
    }
    commutatio (e->datum.clavis.runa)
    {
        casus 'q':
        casus 'Q':
            si (nova)
            {
                _telum_commutare(cursus);
            }
            redde VERUM;
        casus 'c':
        casus 'C':
            si (nova && !cursus->visor.promptum)
            {
                _telum_commutare(cursus);
            }
            cursus->iactus_clavis = pressa;
            redde VERUM;
        casus 'z':
        casus 'Z':
            cursus->adductus_clavis = pressa;
            redde VERUM;
        casus ',':
        casus '.':
            si (nova)
            {
                _telum_aliud(cursus, e->datum.clavis.runa == ',');
            }
            redde VERUM;
        casus 'h':
        casus 'H':
            e->datum.clavis.runa = 'c';
            redde FALSUM;
        ordinarius:
            redde FALSUM;
    }
}

/* INITIUM LUDI claves et notitias omnes capit dum patet; ligamina
 * eadem ac tabellae artium. Redde: VERUM si captum est */
interior b32
_clavem_electionis (
              Cursus* cursus,
    constans Eventus* e)
{
    si (!cursus->in_electione)
    {
        redde FALSUM;
    }
    si (cursus->in_horto)
    {
        hortus_eventum(cursus->hortus, e);
        redde VERUM;
    }
    si (e->genus == EVENTUS_CLAVIS_DEPRESSUS)
    {
        cursus->electio->per_moderamen = FALSUM;
    }
    (vacuum)ligamina_eventum_accipere(&cursus->artium.ligamina, e);
    redde VERUM;
}

interior b32
_notitiam_electionis (
                       Cursus* cursus,
    constans ModeramenNotitia* n)
{
    si (!cursus->in_electione)
    {
        redde FALSUM;
    }
    si (cursus->in_horto)
    {
        hortus_notitia(cursus->hortus, n);
        cursus->bulla_intus      = VERUM;
        cursus->bullae_temporis  = n->lectio.bullae;
        redde VERUM;
    }
    si (   n->genus         == MODERAMEN_NOTITIA_MUTATA
        && n->lectio.bullae != ZEPHYRUM)
    {
        cursus->electio->per_moderamen = VERUM;
    }
    ligamina_notitiam_accipere(&cursus->artium.ligamina, n);
    cursus->bulla_intus      = VERUM;
    cursus->bullae_temporis  = n->lectio.bullae;
    redde VERUM;
}

/* cum index patet, persona per claves [ ] non mutatur: servati est */
interior b32
_clavem_personae_tacere (
     constans Cursus* cursus,
    constans Eventus* e)
{
    redde cursus->electio && e->genus == EVENTUS_CLAVIS_DEPRESSUS
        && (e->datum.clavis.runa == '[' || e->datum.clavis.runa == ']');
}

/* A iuxta machinam ascendit, B vehentem in solo dimittit (vehens B
 * numquam ferit). Bulla consumpta ambulatori non traditur donec
 * solvitur. Crux dextra machinam vocat */
interior i32
_bullas_aligeri (
    Cursus* cursus,
       i32  bullae,
       i32  pressae)
{
    b32 vehitur = cursus->aliger_valet
        && ambulator_aliger_tenet(&cursus->aliger);

    cursus->aligeri_bullae &= bullae;
    pressae ^= pressae & cursus->aligeri_bullae;
    si (   !vehitur && (pressae & BITUM(INFERA))
        && _aligerum_agere(cursus))
    {
        cursus->aligeri_bullae |= BITUM(INFERA);
    }
    si (vehitur && (bullae & BITUM(DEXTRA)))
    {
        si (pressae & BITUM(DEXTRA))
        {
            (vacuum)_aligerum_agere(cursus);
        }
        cursus->aligeri_bullae |= BITUM(DEXTRA);
    }
    si (cursus->aliger_valet)
    {
        si (pressae & BITUM(CRUX_DEXTRA))
        {
            _aligerum_vocare(cursus);
        }
        bullae ^= bullae & BITUM(CRUX_DEXTRA);
    }
    redde bullae ^ (bullae & cursus->aligeri_bullae);
}

/* X in terra infinita: tempus anni proximum. Bulla ex notitia
 * tollitur (ambulatori non traditur: visum non mutat). Baculus dexter
 * pressus: tabella artium, ut in hypogeis */
interior vacuum
_bullam_temporis_capere (
              Cursus* cursus,
    ModeramenNotitia* notitia)
{
    i32 signum  = (i32)I << MODERAMEN_BULLA_SINISTRA;
    i32 ictus   = signum;
    i32 arbor   = (i32)I << MODERAMEN_BULLA_BACULUS_DEXTER;
    i32 rota    = (i32)I << MODERAMEN_BULLA_CRUX_SINISTRA;
    i32 exitus  = (i32)I << MODERAMEN_BULLA_DEXTRA;
    i32 capta   = ZEPHYRUM;
    i32 pressae;

    si (notitia->genus != MODERAMEN_NOTITIA_MUTATA)
    {
        cursus->iactus_bulla    = FALSUM;
        cursus->adductus_bulla  = FALSUM;
    }
    si (   notitia->genus != MODERAMEN_NOTITIA_MUTATA
        || !_in_terra(cursus))
    {
        redde;
    }
    si (   (notitia->lectio.bullae
            & ((i32)I << MODERAMEN_BULLA_BACULUS_SINISTER))
        && !(cursus->bullae_temporis
            & ((i32)I << MODERAMEN_BULLA_BACULUS_SINISTER)))
    {
        _undam_premere(cursus);
    }
    si (ambulator_undam_exitum_capere(&cursus->unda,
        (notitia->lectio.bullae & exitus) != ZEPHYRUM,
        !(cursus->bullae_temporis & exitus)))
    {
        /* B undam finit neque simul ictus fit */
        notitia->lectio.bullae  ^= exitus;
        capta                   = exitus;
    }
    si (cursus->pugna_valet)
    {
        /* X ferit; tempus anni crux sursum mutat */
        signum = (i32)I << MODERAMEN_BULLA_CRUX_SURSUM;
        si (   (notitia->lectio.bullae & ictus)
            && !(cursus->bullae_temporis & ictus)
            && !mundus_latus_intus(&cursus->ambulator.latus))
        {
            _ferire(cursus);
        }
    }
    si (   (notitia->lectio.bullae & signum)
        && !(cursus->bullae_temporis & signum))
    {
        _tempus_mutare_incipere(cursus);
    }
    si (   (notitia->lectio.bullae & arbor)
        && !(cursus->bullae_temporis & arbor))
    {
        _arborem_aperire(cursus, NIHIL, notitia);
        si (_notitiam_artium(cursus, notitia))
        {
            redde;
        }
    }
    si (   (notitia->lectio.bullae & rota)
        && !(cursus->bullae_temporis & rota))
    {
        _rotam_aperire(cursus, VERUM);
        si (_notitiam_rotae(cursus, notitia))
        {
            redde;
        }
    }
    pressae                  = notitia->lectio.bullae
        ^ (notitia->lectio.bullae & cursus->bullae_temporis);
    cursus->bullae_temporis  = notitia->lectio.bullae | capta;
    notitia->lectio.bullae   = _bullas_aligeri(cursus,
        notitia->lectio.bullae, pressae);
    notitia->lectio.bullae   ^= notitia->lectio.bullae
        & (signum | ictus | arbor | rota);
    si (cursus->pugna_valet)
    {
        notitia->lectio.bullae = _bullas_teli(cursus, &notitia->lectio,
            notitia->lectio.bullae, pressae);
    }
}

/* mercator de eis loquitur quae lusor didicit */
interior vacuum
_eruditionem_dare (
    Cursus* cursus)
{
    Eruditio e;

    si (!cursus->sermo.valet)
    {
        redde;
    }
    e = cursus->possessiones.eruditio;
    eruditio_unire(&e, &cursus->eruditio_addita);
    sermo_eruditionem_ponere(&cursus->sermo, &e);
}

interior vacuum
_hypogeum_intrare (
    Cursus* cursus);

/* sub velo nigro: in conclave aut foras */
interior vacuum
_ostium_transire (
    Cursus* cursus);

/* velum et dies per 'ms' promovet. Redde: VERUM si quadrum denuo
 * pingendum */
interior b32
_tempus_curare (
    Cursus* cursus,
       s64  ms)
{
    hic_manens constans character* constans TITULI[IV] = {
        "ver", "aestas", "autumnus", "hiems"
    };
    f32 gradus = (f32)ms / 1000.0f / (cursus->velum_celere ? VELI_OSTII
        : VELI_SECUNDAE);

    si (!_in_terra(cursus))
    {
        redde FALSUM;
    }
    /* dies numerati: hora TEMPORIS_HORAM transit */
    si (cursus->horologium && cursus->dies_secundae > 0.0f)
    {
        si (   cursus->hora_prior >= 0.0f
            && cursus->hora_prior < TEMPORIS_HORA
            && cursus->hora       >= TEMPORIS_HORA
            && cursus->hora - cursus->hora_prior < 6.0f)
        {
            cursus->dies_acti++;
            si (   cursus->tempus_dies > ZEPHYRUM
                && cursus->dies_acti >= cursus->tempus_dies)
            {
                _tempus_mutare_incipere(cursus);
            }
        }
        cursus->hora_prior = cursus->hora;
    }
    si (cursus->veli_status == VELUM_NULLUM)
    {
        redde FALSUM;
    }
    si (gradus > 0.25f)
    {
        gradus = 0.25f;     /* mora longa velum non transilit */
    }
    si (cursus->veli_status == VELUM_CLAUDITUR)
    {
        cursus->velum += gradus;
        si (cursus->velum >= 1.0f)
        {
            character linea[LXXX];

            cursus->velum        = 1.0f;
            cursus->veli_status  = VELUM_APERITUR;
            si (cursus->intrandum)
            {
                cursus->intrandum = FALSUM;
                _hypogeum_intrare(cursus);
                redde VERUM;
            }
            si (cursus->conclave_intrandum || cursus->conclave_exeundum)
            {
                _ostium_transire(cursus);
                redde VERUM;
            }
            _tempus_anni_ponere(cursus, cursus->tempus_anni + I);
            sprintf(linea, "tempus anni: %s",
                TITULI[cursus->tempus_anni]);
            _notare(cursus, linea);
        }
    }
    alioquin
    {
        cursus->velum -= gradus;
        si (cursus->velum <= 0.0f)
        {
            cursus->velum         = 0.0f;
            cursus->veli_status   = VELUM_NULLUM;
            cursus->velum_celere  = FALSUM;
        }
    }
    redde VERUM;
}

/* clavis horae: horologium, si non currit, a meridie incipit */
interior vacuum
_horam_movere (
    Cursus* cursus,
       f32  horae)
{
    character linea[LXXX];

    si (!cursus->horologium)
    {
        cursus->horologium  = VERUM;
        cursus->hora        = 12.0f;
    }
    alioquin
    {
        cursus->hora = diurnum_promovere(cursus->hora + horae, 0.0f,
            0.0f);
    }
    sprintf(linea, "hora %.2f", (f64)cursus->hora);
    _notare(cursus, linea);
}

/* horam ponere: horologium currit (si non currebat, incipit).
 * Optio -hora et iussum portus hinc */
interior vacuum
_horam_ponere (
    Cursus* cursus,
       f32  hora)
{
    cursus->horologium  = VERUM;
    cursus->hora        = hora;
    /* saltus horae diem non numerat */
    cursus->hora_prior  = hora;
}

/* oculum liberum ponere: gyrus in [0, 360), inclinatio in limitibus
 * lateris (sine @inclinatam manet). Optiones -gyrus et -inclinatio
 * et iussum portus hinc */
interior vacuum
_oculum_ponere (
    Cursus* cursus,
       f32  gyrus,
       b32  inclinatam,
       f32  inclinatio)
{
    MundusLatusMontatio* m = &cursus->ambulator.latus;

    dum (gyrus >= 360.0f)
    {
        gyrus -= 360.0f;
    }
    dum (gyrus < 0.0f)
    {
        gyrus += 360.0f;
    }
    m->lusor.oculi_gyrus = gyrus;
    si (inclinatam)
    {
        m->lusor.oculi_inclinatio
            = inclinatio > m->lusor.mores.oculi_inclinatio_maxima
            ? m->lusor.mores.oculi_inclinatio_maxima
            : inclinatio < m->lusor.mores.oculi_inclinatio_minima
            ? m->lusor.mores.oculi_inclinatio_minima : inclinatio;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
}

/* horologium per 'ms' promovet. Redde: VERUM si lux mutata est
 * (quadrum denuo pingendum) */
interior b32
_horam_curare (
    Cursus* cursus,
       s64  ms)
{
    si (cursus->pictor != PICTOR_LUCIS)
    {
        redde FALSUM;
    }
    si (!cursus->horologium || cursus->dies_secundae <= 0.0f)
    {
        /* undae aquae moventur: quadrum quoque denuo */
        redde _in_terra(cursus);
    }
    cursus->hora = diurnum_promovere(cursus->hora,
        (f32)ms / 1000.0f, cursus->dies_secundae);
    redde VERUM;
}

/* J, et X extra murum: ictus. Redde: VERUM si clavis consumpta */
interior b32
_clavem_pugnae (
              Cursus* cursus,
    constans Eventus* e)
{
    constans MundusLatusMontatio* m     = &cursus->ambulator.latus;
                             i32  runa;

    si (   !cursus->pugna_valet || mundus_latus_intus(m)
        || e->genus != EVENTUS_CLAVIS_DEPRESSUS
        || (e->datum.clavis.modificantes
            & (MOD_SUPER | MOD_IMPERIUM | MOD_ALT)))
    {
        redde FALSUM;
    }
    runa = (i32)e->datum.clavis.runa;
    si (   runa != 'j' && runa != 'J'
        && ((runa != 'x' && runa != 'X') || m->lusor.corpus.scandit))
    {
        redde FALSUM;
    }
    si (e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA)
    {
        _ferire(cursus);
    }
    redde VERUM;
}

/* R: unda terrae. Redde: VERUM si clavis consumpta */
interior b32
_clavem_undae (
              Cursus* cursus,
    constans Eventus* e)
{
    si (   !cursus->undae_valet || !_in_terra(cursus)
        || mundus_latus_intus(&cursus->ambulator.latus)
        || e->genus != EVENTUS_CLAVIS_DEPRESSUS
        || (e->datum.clavis.modificantes
            & (MOD_SUPER | MOD_IMPERIUM | MOD_ALT))
        || (e->datum.clavis.runa != 'r' && e->datum.clavis.runa != 'R'))
    {
        redde FALSUM;
    }
    si (e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA)
    {
        _undam_premere(cursus);
    }
    redde VERUM;
}

/* quid homo de pictura simplici elegerit */
interior b32
_tuber_electum (
    Cursus* cursus)
{
    ConstitutioCausa causa;

    redde !cursus->qualitas_data && cursus->constitutio.tabula
        && constitutio_veritas(cursus->constitutio.tabula,
            constitutio_ansa(cursus->constitutio.tabula,
                PICTURA_TUBERIS_VALOR, CONSTITUTIO_VERITAS, &causa));
}

/* clavis F3: editio hominis, quae manet; _picturam_curare exsequitur */
interior vacuum
_tuber_vertere (
    Cursus* cursus)
{
    ConstitutioAuctor auctor;
     ConstitutioCausa causa;
                  b32 tuber = !_tuber_electum(cursus);

    si (cursus->qualitas_data)
    {
        _notare(cursus, "pictura: -qualitas valet");
        redde;
    }
    auctor.auctor        = chorda_ex_literis("homo", cursus->piscina);
    auctor.additamentum  = chorda_ex_literis("", cursus->piscina);
    auctor.tempus        = (s64)hora_hybrida_physica();
    si (!constitutio_ponere(cursus->constitutio.tabula,
            CONSTITUTIO_MANUS, &auctor, PICTURA_TUBERIS_VALOR,
            constitutio_valor_veritas(tuber), &causa))
    {
        _notare(cursus, causa.textus);
        redde;
    }
    _notare(cursus, tuber ? "pictura: simplex (tuber)"
        : "pictura: plena");
}

/* lux conclavium: via (CONCLAVE_LUMEN_*) et claritas quae nunc valent */
interior s32
_lumen_electum (
    Cursus* cursus,
       f32* claritas)
{
    constans PicturaMores* m = &cursus->constitutio.pictura;
                      b32  lumen = m->lumen;

    *claritas = m->claritas;
    si (cursus->luminis_datum >= ZEPHYRUM)
    {
        lumen      = cursus->luminis_datum > ZEPHYRUM;
        *claritas  = lumen ? (f32)(cursus->luminis_datum - I)
            * PICTURA_CLARITATIS_GRADUS : m->claritas;
    }
    redde !lumen ? CONCLAVE_LUMEN_NULLUM : cursus->tuber
        ? CONCLAVE_LUMEN_MEMORIA : CONCLAVE_LUMEN_CASCADAE;
}

/* claves F7 (vetus aut nova) et F8 (gradus claritatis, in orbem):
 * editiones hominis, quae manent */
interior vacuum
_lumen_vertere (
    Cursus* cursus,
       b32  gradus)
{
    ConstitutioAuctor auctor;
     ConstitutioCausa causa;
            character nuntius[CXXVIII];
                  f32 claritas;
                  b32 lumen = _lumen_electum(cursus, &claritas)
                      != CONCLAVE_LUMEN_NULLUM;

    si (gradus && lumen)
    {
        claritas = claritas > 0.99f ? 0.0f : claritas
            + PICTURA_CLARITATIS_GRADUS;
        claritas = claritas > 1.0f ? 1.0f : claritas;
    }
    lumen = gradus || !lumen;
    auctor.auctor        = chorda_ex_literis("homo", cursus->piscina);
    auctor.additamentum  = chorda_ex_literis("", cursus->piscina);
    auctor.tempus        = (s64)hora_hybrida_physica();
    si (   !constitutio_ponere(cursus->constitutio.tabula,
               CONSTITUTIO_MANUS, &auctor, PICTURA_LUMINIS_VALOR,
               constitutio_valor_veritas(lumen), &causa)
        || !constitutio_ponere(cursus->constitutio.tabula,
               CONSTITUTIO_MANUS, &auctor, PICTURA_CLARITATIS_VALOR,
               constitutio_valor_fractus(claritas), &causa))
    {
        _notare(cursus, causa.textus);
        redde;
    }
    cursus->luminis_datum = -I;
    sprintf(nuntius, "lumen %s, claritas %.2f",
        lumen ? "novum" : "vetus", (f64)claritas);
    _notare(cursus, nuntius);
}

/* clavis F9: scala picturae hypogei sub lumine novo; editio hominis */
interior vacuum
_acumen_vertere (
    Cursus* cursus)
{
    ConstitutioAuctor auctor;
     ConstitutioCausa causa;
            character nuntius[CXXVIII];
                  f32 acumen = pictura_acumen_proximum(
                      cursus->constitutio.pictura.acumen);

    auctor.auctor        = chorda_ex_literis("homo", cursus->piscina);
    auctor.additamentum  = chorda_ex_literis("", cursus->piscina);
    auctor.tempus        = (s64)hora_hybrida_physica();
    si (!constitutio_ponere(cursus->constitutio.tabula,
            CONSTITUTIO_MANUS, &auctor, PICTURA_ACUMINIS_VALOR,
            constitutio_valor_fractus(acumen), &causa))
    {
        _notare(cursus, causa.textus);
        redde;
    }
    sprintf(nuntius, "acumen %.2f", (f64)acumen);
    _notare(cursus, nuntius);
}

/* ubique valet: in mundo, in hypogeis, in indice personarum */
interior b32
_clavem_picturae (
              Cursus* cursus,
    constans Eventus* e)
{
    si (   e->genus == EVENTUS_CLAVIS_DEPRESSUS && cursus->in_hypogeo
        && (i32)e->datum.clavis.clavis == (i32)CLAVIS_F9)
    {
        si (e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA)
        {
            _acumen_vertere(cursus);
        }
        redde VERUM;
    }
    si (   e->genus == EVENTUS_CLAVIS_DEPRESSUS
        && (cursus->in_conclavi || cursus->in_hypogeo)
        && ((i32)e->datum.clavis.clavis == (i32)CLAVIS_F7
               || (i32)e->datum.clavis.clavis == (i32)CLAVIS_F8))
    {
        si (e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA)
        {
            _lumen_vertere(cursus, (i32)e->datum.clavis.clavis
                == (i32)CLAVIS_F8);
        }
        redde VERUM;
    }
    si (   e->genus == EVENTUS_CLAVIS_DEPRESSUS
        && (i32)e->datum.clavis.clavis == (i32)CLAVIS_F4)
    {
        /* homo haesitationem sensit: secundae ultimae servantur */
        si (e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA)
        {
            commentarius_servare(cursus->commentarius, "clavis F4");
            _notare(cursus, cursus->commentarius
                ? "commentarius: secundae ultimae servantur"
                : "commentarius: nullus");
        }
        redde VERUM;
    }
    si (   e->genus == EVENTUS_CLAVIS_DEPRESSUS
        && (i32)e->datum.clavis.clavis == (i32)CLAVIS_F5)
    {
        si (e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA)
        {
            cursus->graphum = !cursus->graphum;
        }
        redde VERUM;
    }
    si (   e->genus != EVENTUS_CLAVIS_DEPRESSUS
        || (i32)e->datum.clavis.clavis != (i32)CLAVIS_F3)
    {
        redde FALSUM;
    }
    si (e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA)
    {
        _tuber_vertere(cursus);
    }
    redde VERUM;
}

/* G machinam volantem vocat; E ascendit et descendit. Redde: VERUM si
 * clavis consumpta */
interior b32
_clavem_aligeri (
              Cursus* cursus,
    constans Eventus* e)
{
    i32 runa;
    b32 nova;

    si (   !cursus->aliger_valet || !_in_terra(cursus)
        || mundus_latus_intus(&cursus->ambulator.latus)
        || e->genus != EVENTUS_CLAVIS_DEPRESSUS
        || (e->datum.clavis.modificantes
            & (MOD_SUPER | MOD_IMPERIUM | MOD_ALT)))
    {
        redde FALSUM;
    }
    runa  = (i32)e->datum.clavis.runa;
    nova  = e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA;
    si (runa == 'e' || runa == 'E')
    {
        /* in aere E tacet: ante descendendum est */
        redde (nova && _aligerum_agere(cursus))
            || ambulator_aliger_tenet(&cursus->aliger);
    }
    si (runa != 'g' && runa != 'G')
    {
        redde FALSUM;
    }
    si (nova)
    {
        _aligerum_vocare(cursus);
    }
    redde VERUM;
}

/* vim aciei gradu uno mutare: editio hominis, quae manet */
interior vacuum
_aciei_vim_mutare (
    Cursus* cursus,
       b32  plus)
{
    ConstitutioAuctor auctor;
     ConstitutioCausa causa;
            character nuntius[CXXVIII];
                  f32 vis = cursus->acies_vis;

    si (vis < 0.0f)
    {
        /* ex tabula, non ex moribus: mores inter passus solum
         * mutantur, et clavis bis in quadro uno premi potest */
        vis = constitutio_fractus(cursus->constitutio.tabula,
            constitutio_ansa(cursus->constitutio.tabula, "acies.vis",
                CONSTITUTIO_FRACTUS, &causa));
    }
    vis                  = acies_visus_vis_proxima(vis, plus);
    auctor.auctor        = chorda_ex_literis("homo", cursus->piscina);
    auctor.additamentum  = chorda_ex_literis("", cursus->piscina);
    auctor.tempus        = (s64)hora_hybrida_physica();
    si (!constitutio_ponere(cursus->constitutio.tabula,
            CONSTITUTIO_MANUS, &auctor, "acies.vis",
            constitutio_valor_fractus(vis), &causa))
    {
        _notare(cursus, causa.textus);
        redde;
    }
    cursus->acies_vis = -1.0f;
    sprintf(nuntius, "acies visus: vis %.2f", (f64)vis);
    _notare(cursus, nuntius);
}

/* claves pictoris machinae. Redde: VERUM si clavis consumpta */
interior b32
_clavem_pictoris (
    Cursus* cursus,
       i32  runa)
{
    /* f in certamine fugit (latus): aciem clavis b mutat */
    si (cursus->pugna_valet)
    {
        si (runa == 'f' || runa == 'F')
        {
            redde FALSUM;
        }
        si (runa == 'b' || runa == 'B')
        {
            runa = 'f';
        }
    }
    si (runa == 'p' || runa == 'P')
    {
        _pictorem_commutare(cursus);
        redde VERUM;
    }
    si (cursus->pictor != PICTOR_LUCIS)
    {
        redde FALSUM;
    }
    si (runa == 't' || runa == 'T')
    {
        _horam_movere(cursus, runa == 't' ? 1.0f : -1.0f);
        redde VERUM;
    }
    si (runa == 'n' || runa == 'N')
    {
        cursus->sine_nitore = !cursus->sine_nitore;
        _notare(cursus, cursus->sine_nitore
            ? "nitor: nullus" : "nitor: plenus");
        redde VERUM;
    }
    si (runa == 'M')      /* m sola chartae est, etiam si negatur */
    {
        cursus->sine_tabulis = !cursus->sine_tabulis;
        _notare(cursus, cursus->sine_tabulis
            ? "tabulae materiarum: nullae"
            : "tabulae materiarum: lectae");
        redde VERUM;
    }
    si (runa == 'o' || runa == 'O')
    {
        _metam_commutare(cursus);
        redde VERUM;
    }
    si (runa == 'k' || runa == 'K')
    {
        _tempus_mutare_incipere(cursus);
        redde VERUM;
    }
    si (runa == 'l' || runa == 'L')
    {
        cursus->longe_clavis = !cursus->longe_clavis;
        _notare(cursus, cursus->longe_clavis
            ? "acies visus: longe" : "acies visus: ad personam");
        redde VERUM;
    }
    si (runa == '-' || runa == '=' || runa == '+')
    {
        _aciei_vim_mutare(cursus, runa != '-');
        redde VERUM;
    }
    si (runa == 'f' || runa == 'F')
    {
        cursus->acies = (cursus->acies + I) % ACIES_MODI;
        _notare(cursus, cursus->acies == ACIES_NULLA
            ? "acies visus: nulla"
            : cursus->acies == ACIES_PROFUNDA
            ? "acies visus: procul hebes"
            : cursus->acies == ACIES_FASCIA
            ? "acies visus: fascia"
            : "acies visus: exemplar (acies tenuis)");
        redde VERUM;
    }
    si (runa >= '1' && runa < '1' + TRANSITUS_LUCIS)
    {
        _transitum_commutare(cursus, runa - '1');
        redde VERUM;
    }
    redde FALSUM;
}

interior vacuum
_bullam_intus_tentam_tacere (
              Cursus* cursus,
    ModeramenNotitia* notitia);

/* digiti in vitro eandem linguam loquuntur ac moderamen verum */
interior b32
_notitiam_haurire (
              Cursus* cursus,
    ModeramenNotitia* notitia)
{
    redde ambulator_tactum_haurire(&cursus->tactus,
            fenestra_tempus_ms(), notitia)
        || proscaenium_notitiam_haurire(&cursus->pro, notitia);
}

interior vacuum
_moderamina_haurire (
    Cursus* cursus)
{
    ModeramenNotitia notitia;

    dum (_notitiam_haurire(cursus, &notitia))
    {
        i32 bullae   = notitia.lectio.bullae;
        b32 capta    = FALSUM;
        i32 aligeri  = ZEPHYRUM;

        si (cursus->in_hypogeo)
        {
            ambulator_hypogeum_notitia(cursus->hypogeum, &notitia);
            cursus->bulla_intus      = VERUM;
            cursus->bullae_temporis  = notitia.lectio.bullae;
            perge;
        }
        si (cursus->in_conclavi)
        {
            ambulator_conclave_notitia(cursus->conclave, &notitia);
            perge;
        }
        si (   _notitiam_electionis(cursus, &notitia)
            || _notitiam_lapidis(cursus, &notitia)
            || _notitiam_rotae(cursus, &notitia)
            || _notitiam_artium(cursus, &notitia)
            || _notitiam_chartae(cursus, &notitia))
        {
            perge;
        }
        _bullam_intus_tentam_tacere(cursus, &notitia);
        si (cursus->aliger_valet)
        {
            /* vehens B, iuxta machinam stans A machinae est */
            aligeri = notitia.lectio.bullae
                & (ambulator_aliger_tenet(&cursus->aliger)
                    ? BITUM(DEXTRA)
                    : ambulator_aliger_propinquus(&cursus->aliger,
                        &cursus->ambulator.latus.lusor)
                    ? BITUM(INFERA) : ZEPHYRUM);
        }
        si (ambulator_officina_moderari(&cursus->officina, &notitia))
        {
            /* tabella notitiam cepit: ambulator lectionem vacuam
             * videt (baculi quiescunt, bullae solutae) */
            memset(&notitia.lectio, ZEPHYRUM,
                magnitudo(notitia.lectio));
            capta = VERUM;
        }
        alioquin
        {
            aligeri = ZEPHYRUM;
        }
        _bullam_temporis_capere(cursus, &notitia);
        si (capta)
        {
            ambulator_undam_exitum_tacere(&cursus->unda, (bullae
                & ((i32)I << MODERAMEN_BULLA_DEXTRA)) != ZEPHYRUM);
        }
        /* bulla quae tabellam clausit et adhuc tenetur nova non est:
         * nec vehentem dimittit nec ascendere iubet */
        cursus->aligeri_bullae |= aligeri;
        cursus->longe_tenta
            = notitia.genus == MODERAMEN_NOTITIA_MUTATA
            && (notitia.lectio.trahens_sinister > TRAHENS_TENTUS
                || (notitia.lectio.bullae
                    & ((i32)I << MODERAMEN_BULLA_TRAHENS_SINISTER)));
        ambulator_notitiam_accipere(&cursus->ambulator, &notitia);
        si (notitia.genus != MODERAMEN_NOTITIA_MUTATA)
        {
            _notare(cursus, notitia.genus == MODERAMEN_NOTITIA_CONEXA
                ? "moderamen conexum" : "moderamen seiunctum");
        }
    }
}

/* quadra cuiusque secundae primarum CXXVIII: tarditas quae serius
 * incipit in medio toto latet */
interior vacuum
_secundam_numerare (
    Cursus* cursus,
       s64  nunc)
{
    s64 secunda;

    si (cursus->secunda_prima == ZEPHYRUM)
    {
        cursus->secunda_prima = nunc;
    }
    secunda = (nunc - cursus->secunda_prima) / (s64)M;
    si (secunda >= ZEPHYRUM && secunda < (s64)CXXVIII)
    {
        cursus->per_secundam[secunda]++;
    }
}

interior vacuum
_secundas_scribere (
    constans Cursus* cursus)
{
    i32 k;

    imprimere("ambulator: per secundam:");
    per (k = ZEPHYRUM; k < CXXVIII && cursus->per_secundam[k]; k++)
    {
        imprimere(" %u", (insignatus integer)cursus->per_secundam[k]);
    }
    imprimere("\n");
}

interior vacuum
_finem_notare (
    Cursus* cursus)
{
                       character  linea[CC];
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;
          constans LudusMensurae* n = &cursus->ludus->mensurae;
        constans QuadrorumCensus* q = &cursus->census;
                          duplex  numerus = q->quadra > ZEPHYRUM
                              ? (duplex)q->quadra : 1.0;

    /* quadra picta ex pulsibus; medium = pulsus mundi + delineatio +
     * praesentatio */
    sprintf(linea, "finis: quadra %u ex %lu, quadrum medium %.2f ms"
        " (delineatio %.2f, praesentatio %.2f), maximum %lu ms,"
        " locus %.2f,%.2f%s",
        (insignatus integer)cursus->census.quadra,
        (insignatus longus)n->pulsus,
        (duplex)quadrorum_census_medium(q),
        (duplex)(n->ms_compositionis + n->ms_pingendi
            + n->ms_delineandi) / numerus,
        (duplex)quadrorum_census_medium_praesentationis(q),
        (insignatus longus)q->ms_maximum,
        (duplex)m->lusor.corpus.x, (duplex)m->lusor.corpus.z,
        mundus_latus_intus(m) ? " intus" : "");
    _notare(cursus, linea);
    imprimere("ambulator: %s\n", linea);
    imprimere("ambulator: cauda: quadra ultima %.2f ms\n",
        quadrorum_cauda_medium(&cursus->cauda));
    imprimere("ambulator: tarda: quadra %u post %d ms, supra %d ms %u,"
        " supra %d ms %u, longissimum %ld ms\n",
        (insignatus integer)cursus->tardi.quadra,
        (integer)QUADRORUM_TARDORUM_MORA, (integer)QUADRUM_TARDUM,
        (insignatus integer)cursus->tardi.tarda,
        (integer)QUADRUM_HAERENS,
        (insignatus integer)cursus->tardi.haerentia,
        (longus)cursus->tardi.ms_maximum);
    _secundas_scribere(cursus);
}

interior vacuum
_machinam_notare (
    Cursus* cursus)
{
    character linea[D];

    si (cursus->oppidi_onus.locus)
    {
        sprintf(linea, "domus: trianguli picti %u in quadro ultimo;"
            " quadra sine domibus %u ex %u",
            (insignatus integer)cursus->domus_ultimae,
            (insignatus integer)cursus->domus_nullae,
            (insignatus integer)cursus->domus_quadra);
        _notare(cursus, linea);
        imprimere("ambulator: %s\n", linea);
    }
    si (cursus->oppidi_lapides.factae > ZEPHYRUM)
    {
        sprintf(linea, "oppidum: lapides: crustae factae %u, visae %u",
            (insignatus integer)cursus->oppidi_lapides.factae,
            (insignatus integer)cursus->oppidi_lapides.visae);
        _notare(cursus, linea);
        imprimere("ambulator: %s\n", linea);
    }

    {
        duplex lecta = cursus->mensurae > ZEPHYRUM
            ? (duplex)cursus->mensurae : 1.0;

        sprintf(linea, "pictrix: quadra machinae %u ex %u; quadrum"
            " ultimum partes %u in pictionibus %u, praeteritae %u,"
            " imparatae %u, nimiae %u; tempus machinae medium:"
            " statuae %.2f ms (umbrae %.2f, caelum %.2f, scaena"
            " %.2f, aqua %.2f, nebula %.2f, acies %.2f, tonus %.2f),"
            " tabula"
            " %.2f ms;"
            " umbrantes %u; monita %u, errores %u",
            (insignatus integer)cursus->quadra_machinae,
            (insignatus integer)cursus->census.quadra,
            (insignatus integer)cursus->numeri.pictiones,
            (insignatus integer)cursus->numeri.coacervatae,
            (insignatus integer)cursus->numeri.praeteritae,
            (insignatus integer)cursus->numeri.imparatae,
            (insignatus integer)cursus->numeri.nimiae,
            cursus->ms_machinae / lecta,
            cursus->ms_transituum[ZEPHYRUM] / lecta,
            cursus->ms_transituum[I] / lecta,
            cursus->ms_transituum[II] / lecta,
            cursus->ms_transituum[III] / lecta,
            cursus->ms_transituum[IV] / lecta,
            cursus->ms_transituum[V] / lecta,
            cursus->ms_transituum[VI] / lecta,
            cursus->ms_tabulae / lecta,
            (insignatus integer)cursus->numeri.umbrantes,
            (insignatus integer)pictrix_monita(cursus->pro.pictrix),
            (insignatus integer)pictrix_errores(cursus->pro.pictrix));
        _notare(cursus, linea);
        imprimere("ambulator: %s\n", linea);
    }
    {
        PictrixMemoria m;

        pictrix_memoria(cursus->pro.pictrix, &m);
        sprintf(linea, "onus: trianguli %u, umbrarum %u; umbrae focorum per"
            " quadrum: facies %.2f, trianguli %.0f; partes parvae"
            " omissae %u; memoria machinae KiB: vertices %u indices %u"
            " mutabiles %u texturae %u metae %u fenestra %u",
            (insignatus integer)cursus->numeri.trianguli,
            (insignatus integer)cursus->numeri.trianguli_umbrarum,
            cursus->facies_focorum / (cursus->quadra_machinae > ZEPHYRUM
                ? (f64)cursus->quadra_machinae : 1.0),
            cursus->trianguli_focorum / (cursus->quadra_machinae
                > ZEPHYRUM ? (f64)cursus->quadra_machinae : 1.0),
            (insignatus integer)cursus->numeri.parvae,
            (insignatus integer)(m.vertices >> X),
            (insignatus integer)(m.indices >> X),
            (insignatus integer)(m.mutabiles >> X),
            (insignatus integer)(m.texturae >> X),
            (insignatus integer)(m.metae >> X),
            (insignatus integer)(m.fenestrae >> X));
        _notare(cursus, linea);
        imprimere("ambulator: %s\n", linea);
    }
}

/* tessera dimittitur: res eius in machina solvuntur dum statua
 * adhuc vivit */
interior vacuum
_tessera_dimissa (
             vacuum* ctx,
    constans Statua* statua)
{
    Cursus* cursus = (Cursus*)ctx;

    si (cursus->pro.sp)
    {
        statua_pictrix_dimittere(cursus->pro.sp, statua);
    }
    lumen_campi_statuam_dimittere(cursus->lumina.campi, statua);
}

/* solum sine fine parare: fenestra gressus prima statim struitur,
 * persona ponitur; reliquae tesserae per quadra sequuntur */
/* solum procul pro tormento: generator ubivis respondet */
interior b32
_solum_procul (
    vacuum* ctx,
       f32  x,
       f32  z,
       f32* y)
{
    redde terrenum_tesserae_descensus(
        (constans TerrenumTesserae*)ctx, x, z, y);
}

/* materia rupium terreni: tegula graniti ordinarii (genitor cautes),
 * SEMEL generata, in facies praeruptas omnium tesserarum proiecta.
 * Si deficit, rupes colore petrae uno manent. */
#define RUPIS_TEGULAE_LATUS  CXXVIII
#define RUPIS_MIXTIO         5.3f

/* tegulam graniti semel generare (rupes terreni et muri castelli
 * eam communicant). Redde: FALSUM si deficit */
interior b32
_rupis_tegulam_generare (
    Cursus* cursus)
{
              constans Genitor* g = genitor_cautes();
                GenitorPetitio  petitio;
    GranitumSuperficiesPetitio  superficies;

    si (cursus->rupis_tegula > 0.0f)
    {
        redde VERUM;
    }
    si (!g)
    {
        redde FALSUM;
    }
    genitor_petitio_ordinaria(g, &petitio);
    granitum_superficies_ordinaria(petitio.valores, &superficies);
    superficies.latus = RUPIS_TEGULAE_LATUS;
    si (!granitum_superficies_generare(&superficies, cursus->piscina,
        &cursus->rupis_tabulae))
    {
        redde FALSUM;
    }
    cursus->rupis_tegula = superficies.tegula / 24.0f;
    redde VERUM;
}

interior vacuum
_rupem_parare (
    Cursus* cursus)
{
    TerrenumRupesMateria rupes;

    si (!_rupis_tegulam_generare(cursus))
    {
        redde;
    }
    rupes.color     = &cursus->rupis_tabulae.color;
    rupes.normales  = &cursus->rupis_tabulae.normales;
    rupes.physica   = &cursus->rupis_tabulae.physica;
    rupes.tegula    = cursus->rupis_tegula;
    rupes.mixtio    = RUPIS_MIXTIO;
    terrenum_tesserae_rupem_ponere(cursus->terra.tesserae, &rupes);
}

/* -schistus N: N centesimae terrae schistum in rupibus vestitis habent
 * (terrenum_petra.h). Sine optione: granitum ubique, ut semper */
interior vacuum
_schistum_parare (
                Cursus* cursus,
    constans Optiones* optiones)
{
               GenitorPetitio ordinaria;
    SchistusSuperficiesPetitio petitio;
          TerrenumRupesMateria facies[SCHISTUS_FACIERUM];
                           i32 k;

    si (optiones->schistus <= ZEPHYRUM)
    {
        redde;
    }
    genitor_petitio_ordinaria(genitor_schistus(), &ordinaria);
    petitio.valores  = ordinaria.valores;
    petitio.semen    = (i32)optiones->terrenum;
    petitio.latus    = SCHISTUS_SUPERFICIES_LATUS;
    memset(facies, ZEPHYRUM, magnitudo(facies));
    per (k = ZEPHYRUM; k < SCHISTUS_FACIERUM; k++)
    {
        petitio.facies = k;
        si (!schistus_superficies_generare(&petitio, cursus->piscina,
            &cursus->schisti_tabulae[k]))
        {
            redde;
        }
        facies[k].color     = &cursus->schisti_tabulae[k].color;
        facies[k].normales  = &cursus->schisti_tabulae[k].normales;
        facies[k].physica   = &cursus->schisti_tabulae[k].physica;
        facies[k].tegula    = SCHISTUS_SUPERFICIES_TEGULA / 24.0f;
    }
    terrenum_tesserae_petras_ponere(cursus->terra.tesserae,
        &cursus->petrae,
        &facies[SCHISTUS_FACIES_LAMINA],
        &facies[SCHISTUS_FACIES_FRACTURA]);
}

/* -tofus N: N centesimae terrae tofum habent (terrenum_tofus.h) */
interior vacuum
_tofum_parare (
                Cursus* cursus,
    constans Optiones* optiones)
{
    TofusSuperficiesPetitio petitio;
       TerrenumRupesMateria facies[TOFUS_FACIERUM + I];
              TerrenumTofus tofus;
                        b32 pallidus;
                        f32 valores[TOFUS_PARAMETRA];
                        f32 color[III];
                         i8* pixela;
                        i32 n;
                        i32 k;

    si (optiones->tofus <= ZEPHYRUM)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < TOFUS_PARAMETRA; k++)
    {
        valores[k] = TOFUS_FAMILIA.parametra[k].initialis;
    }
    pallidus = cursus->locus_tofi_valet
        && cursus->locus_tofi.genus == TERRENUM_TOFI_CONI;
    si (pallidus)
    {
        valores[TOFUS_COLOR] = (f32)TOFUS_COLOR_LACTEUS;
    }
    petitio.valores  = valores;
    petitio.semen    = (i32)optiones->terrenum;
    petitio.latus    = TOFUS_SUPERFICIES_LATUS;
    memset(facies, ZEPHYRUM, magnitudo(facies));
    per (k = ZEPHYRUM; k < TOFUS_FACIERUM; k++)
    {
        petitio.facies = k;
        si (!tofus_superficies_generare(&petitio, cursus->piscina,
            &cursus->tofi_tabulae[k]))
        {
            redde;
        }
        facies[k].color     = &cursus->tofi_tabulae[k].color;
        facies[k].normales  = &cursus->tofi_tabulae[k].normales;
        facies[k].physica   = &cursus->tofi_tabulae[k].physica;
        facies[k].tegula    = TOFUS_SUPERFICIES_TEGULA;
    }
    /* solum nudum colorem in textura ipsa ferre debet */
    cursus->tofi_nudum = cursus->tofi_tabulae[ZEPHYRUM].color;
    n = cursus->tofi_nudum.latitudo * cursus->tofi_nudum.altitudo;
    pixela = (i8*)piscina_allocare(cursus->piscina, (memoriae_index)n
        * IV);
    si (!pixela)
    {
        redde;
    }
    tofus_colorem_strati(valores, ZEPHYRUM, VERUM, color);
    per (k = ZEPHYRUM; k < n * IV; k++)
    {
        pixela[k] = (k & III) == III ? cursus->tofi_nudum.pixela[k]
            : (i8)((f32)cursus->tofi_nudum.pixela[k] * color[k & III]
                * 0.7f / 255.0f);
    }
    cursus->tofi_nudum.pixela         = pixela;
    facies[TOFUS_FACIERUM]            = facies[ZEPHYRUM];
    facies[TOFUS_FACIERUM].color      = &cursus->tofi_nudum;
    /* idem quod plantas regit (_terrenum_parare) */
    tofus = cursus->tofus;
    si (pallidus)
    {
        tofus.color = TOFUS_COLOR_LACTEUS;
    }
    /* via cava trita est: ruinae amotae */
    si (   cursus->locus_tofi_valet
        && cursus->locus_tofi.genus == TERRENUM_TOFI_CAVA)
    {
        tofus.ruina = 0.12f;
    }
    terrenum_tesserae_tofum_ponere(cursus->terra.tesserae, &tofus,
        &facies[TOFUS_FACIES_DURA], &facies[TOFUS_FACIES_MOLLIS],
        &facies[TOFUS_FACIERUM]);
}

/* ==================================================
 * SONUS AMBIENS
 * ================================================== */

/* ubi plagula soni sit: -soni VIA solam illam quaerit; aliter
 * bibliotheca rerum, deinde build/soni. FALSUM: abest, et via locum
 * fert ubi esse debuit */
interior b32
_soni_viam_invenire (
       constans Cursus* cursus,
    constans character* fons,
             character* via,
                   i32  mensura)
{
    character propria[CXXVIII];
    character vetus[CXXVIII];

    via[ZEPHYRUM] = '\0';
    si (strlen(fons) > LXIV)
    {
        redde FALSUM;
    }
    si (cursus->sonus_via)
    {
        si (strlen(cursus->sonus_via) + strlen(fons) + VIII > mensura)
        {
            redde FALSUM;
        }
        sprintf(via, "%s/%s.wav", cursus->sonus_via, fons);
        redde filum_existit(via);
    }
    sprintf(propria, "soni/%s.wav", fons);
    sprintf(vetus, "build/soni/%s.wav", fons);
    redde bibliotheca_rerum_invenire(&cursus->bibliotheca,
        BIBLIOTHECA_RERUM_COMMUNIA, propria, vetus, via, mensura);
}

/* SonusAmbiensVia */
interior b32
_soni_viam_dare (
              vacuum* contextus,
  constans character* fons,
           character* via,
                 i32  mensura)
{
    redde _soni_viam_invenire((constans Cursus*)contextus, fons, via,
        mensura);
}

/* sonum ambientem terrae infinitae et balatus ovium incipere. Sine
 * exitu (suggestus sine sono, instrumentum nullum) ludus tacitus
 * pergit */
interior vacuum
_sonum_parare (
                    Cursus* cursus,
         constans Optiones* optiones,
    constans TerrenumRegio* regio)
{
    hic_manens constans character* constans CLAMORES[II] = { "ovis",
        "corvus" };
                        SonusAmbiensForma forma;

    /* passus fixus tacet: exitus soni tempore vero currit */
    si (   optiones->sonus      == ZEPHYRUM
        || cursus->tempus.genus != HOROLOGIUM_LUDI_VERUM)
    {
        redde;
    }
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.titulus      = "ambulator";
    forma.semen        = (i64)optiones->terrenum;
    forma.volumen      = (f32)optiones->sonus / 100.0f;
    forma.tempus_anni  = cursus->tempus_anni;
    forma.via          = _soni_viam_dare;
    forma.contextus    = cursus;
    forma.clamores     = CLAMORES;
    forma.clamorum     = II;
    sonus_terrae_initiare(&cursus->sonus_terrae, regio);
    (vacuum)sonus_ambiens_initiare(&cursus->sonus, &forma,
        cursus->piscina);
    (vacuum)sonus_ignis_parare(&cursus->ignis_sonus, &cursus->sonus,
        forma.semen);
    (vacuum)sonus_ambiens_aperire(&cursus->sonus);
    ambulator_campanam_sonare(&cursus->campana, &cursus->sonus);
}

/* SonusAmbiensLocus: terra circa personam, ventus, pluvia */
interior vacuum
_sonum_locum_legere (
           vacuum* contextus,
   SonusLociLocus* locus)
{
    Cursus* cursus = (Cursus*)contextus;

    si (cursus->in_hypogeo)
    {
        /* sub terra mundus tacet; aqua cisternae auditur */
        i32 k;

        per (k = ZEPHYRUM; k < SONUS_LOCI_FACTORES; k++)
        {
            locus->factores[k] = 0.0f;
        }
        locus->factores[SONUS_LOCI_AQUA]
            = ambulator_hypogeum_aqua(cursus->hypogeum);
        redde;
    }
    sonus_terrae_locum_legere(&cursus->sonus_terrae,
        cursus->ambulator.latus.lusor.corpus.x,
        cursus->ambulator.latus.lusor.corpus.z, locus);
    /* ventus ambulatoris flexio est in unitatibus: 0.4 ventus plenus */
    locus->factores[SONUS_LOCI_VENTUS]  = cursus->ventus / 0.4f;
    locus->factores[SONUS_LOCI_PLUVIA]  = cursus->aura_valet
        ? aura_effectus(&cursus->aura).pluvia : 0.0f;
    si (cursus->in_conclavi)
    {
        /* per parietes: foris omnia languent, pluvia in tecto manet */
        locus->factores[SONUS_LOCI_VENTUS]   *= 0.25f;
        locus->factores[SONUS_LOCI_SILVA]    *= 0.2f;
        locus->factores[SONUS_LOCI_AQUA]     *= 0.2f;
        locus->factores[SONUS_LOCI_SAXETUM]  *= 0.2f;
        locus->factores[SONUS_LOCI_PLUVIA]   *= 0.7f;
    }
}

/* quoque quadro: strata, deinde balatus et voces corvorum - quae ovis
 * et ubi, bibliotheca gregis dicit; auditor quo oculus spectat */
interior vacuum
_sonum_curare (
    Cursus* cursus,
       s64  ms)
{
    constans MundusLatusMontatio* m      = &cursus->ambulator.latus;
                             f32  gyrus  = MUNDUS_GYRUS;
                         GrexVox  balatus[IV];
                             f32  corvi_x;
                             f32  corvi_z;
                             i32  n;
                             i32  k;

    sonus_ignis_curare(&cursus->ignis_sonus, ms);
    si (   !sonus_ambiens_curare(&cursus->sonus, cursus->tempus_anni,
               cursus->hora, ms, _sonum_locum_legere, cursus)
        || cursus->in_hypogeo || cursus->in_conclavi)
    {
        redde;
    }
    si (mundus_latus_visus_liber(m))
    {
        gyrus = m->lusor.oculi_gyrus;
    }
    gyrus *= STEREOMETRIA_PI / 180.0f;

    n = cursus->oves ? grex_voces_haurire(cursus->oves, balatus, IV)
        : ZEPHYRUM;
    per (k = ZEPHYRUM; k < n; k++)
    {
        (vacuum)sonus_ambiens_clamare(&cursus->sonus, ZEPHYRUM,
            balatus[k].x - m->lusor.corpus.x,
            balatus[k].z - m->lusor.corpus.z,
            (f32)sin((f64)gyrus), -(f32)cos((f64)gyrus));
    }
    dum (ambulator_corvi_vocem_haurire(&cursus->corvi, &corvi_x,
        &corvi_z))
    {
        (vacuum)sonus_ambiens_clamare(&cursus->sonus, I,
            corvi_x - m->lusor.corpus.x, corvi_z - m->lusor.corpus.z,
            (f32)sin((f64)gyrus), -(f32)cos((f64)gyrus));
    }
}

/* color herbae per tempus anni (StatuaPictrixLux.herbae: linearis,
 * claritatis fere unius) et vis: ver flavovirens, aestas ut picta
 * est, autumnus aureus aridus, hiems stramen (stipulae; solum sub
 * nive) */
hic_manens constans f32 HERBAE_TEMPORIS[IV][IV] = {
    { 0.85f, 1.12f, 0.25f, 0.60f },
    { 1.00f, 1.00f, 1.00f, 0.00f },
    { 1.55f, 0.88f, 0.35f, 0.60f },
    { 1.60f, 0.86f, 0.55f, 0.90f }
};

/* quod optio dicit; pictura simplex id minuit */
interior i32
_radium_tuberis (
    constans Cursus* cursus,
                i32  radius,
                i32  tuberis)
{
    redde cursus->tuber && radius > tuberis ? tuberis : radius;
}

/* gramen temporis anni: hieme STIPULAE (rarae, breves, paucarum
 * laminarum) e nive exstant; aliter ut optiones dicunt */
interior vacuum
_gramen_temporis_ponere (
    Cursus* cursus)
{
    i32 radius = _radium_tuberis(cursus, cursus->graminis_radius,
        PICTURA_TUBERIS_GRAMEN);

    si (!cursus->terra.tesserae)
    {
        redde;
    }
    si (radius == ZEPHYRUM)
    {
        (vacuum)terrenum_tesserae_gramen_ponere(cursus->terra.tesserae,
            NIHIL, ZEPHYRUM);
    }
    alioquin si (cursus->tempus_anni == III)
    {
        GramenMores stipulae = cursus->graminis_mores;

        stipulae.densitas  *= 0.35f;
        si (stipulae.densitas < GRAMEN_DENSITAS_MINIMA)
        {
            stipulae.densitas = GRAMEN_DENSITAS_MINIMA;
        }
        stipulae.altitudo  *= 0.45f;
        si (stipulae.laminae > III)
        {
            stipulae.laminae = III;
        }
        (vacuum)terrenum_tesserae_gramen_ponere(cursus->terra.tesserae,
            &stipulae, radius);
    }
    alioquin
    {
        (vacuum)terrenum_tesserae_gramen_ponere(cursus->terra.tesserae,
            &cursus->graminis_mores, radius);
    }
}

/* hypogeum: lux vera ut in conclavibus electa, sed pictura simplex
 * veterem servat. Extra quadrum */
interior vacuum
_lumen_hypogei_curare (
    Cursus* cursus)
{
    StatuaPictrixQualitas qualitas;
                      i32 latitudo;
                      i32 altitudo;
                      f32 claritas;
                      f32 scala  = 1.0f;
                      s32 via    = _lumen_electum(cursus, &claritas);
                      b32 valet  = cursus->in_hypogeo
                          && ambulator_hypogeum_lumen_ponere(
                          cursus->hypogeum, cursus->pro.pictrix,
                          cursus->terra.opifices,
                          via == CONCLAVE_LUMEN_CASCADAE, claritas);

    si (cursus->qualitas_data || !cursus->pro.sp)
    {
        redde;
    }
    si (valet)
    {
        pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
        scala = pictura_acuminis_scala(&cursus->constitutio.pictura,
            latitudo, altitudo);
    }
    si (scala == cursus->acuminis_scala)
    {
        redde;
    }
    cursus->acuminis_scala = scala;
    qualitas = cursus->tuber ? pictura_tuberis_qualitas()
        : statua_pictrix_qualitas_ordinaria();
    si (!cursus->tuber)
    {
        qualitas.scala = scala;
    }
    statua_pictrix_qualitatem_ponere(cursus->pro.sp, &qualitas);
}

/* semel per quadrum, ante picturam: electio mutata in pictricem et
 * tesseras. Fenestra gressus eadem manet, ergo mundus idem est */
interior vacuum
_picturam_curare (
    Cursus* cursus)
{
    StatuaPictrixQualitas qualitas = pictura_tuberis_qualitas();
                character* finis;
                       b32 tuber;

    si (   cursus->tuberis_series
        && cursus->census.quadra >= (i32)strtoul(cursus->tuberis_series,
            &finis, X))
    {
        cursus->tuberis_series = *finis == ',' ? finis + I : NIHIL;
        _tuber_vertere(cursus);
    }
    tuber = _tuber_electum(cursus);
    si (tuber == cursus->tuber)
    {
        redde;
    }
    cursus->tuber = tuber;
    si (cursus->pro.sp)
    {
        statua_pictrix_qualitatem_ponere(cursus->pro.sp,
            tuber ? &qualitas : NIHIL);
        cursus->acuminis_scala = 1.0f;
    }
    si (cursus->terra.tesserae)
    {
        (vacuum)terrenum_tesserae_radium_ponere(cursus->terra.tesserae,
            _radium_tuberis(cursus, cursus->picturae_radius,
                PICTURA_TUBERIS_RADIUS));
        terrenum_tesserae_molium_limitem_ponere(cursus->terra.tesserae,
            tuber ? PICTURA_TUBERIS_MOLES : ZEPHYRUM);
        _gramen_temporis_ponere(cursus);
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
}

/* -specula: oculus tot gradibus deorsum spectat */
#define SPECULAE_INCLINATIO  8.0f
/* color arborum longinquarum tempus anni sequitur */
interior vacuum
_arbores_longinquas_ponere (
    Cursus* cursus)
{
    TerrenumArboresLonginquae tabula;
                          i32 genus;

    si (!cursus->terra.longinqua || cursus->tempus_anni >= IV)
    {
        redde;
    }
    arboretum_longinquas_legere(&cursus->arboretum,
        cursus->tempus_anni, &tabula);
    per (genus = ZEPHYRUM; genus < cursus->arboretum.specierum; genus++)
    {
        constans TerrenumArborLonginqua* a = &tabula.genera[genus];

        si (!a->adest)
        {
            perge;
        }
        fprintf(stderr, "ambulator: arbor longinqua %u: altitudo"
            " %.1f .. %.1f, coma %.1f .. %.1f, color %.3f %.3f"
            " %.3f\n", (insignatus integer)genus,
            (f64)a->altitudo[ZEPHYRUM], (f64)a->altitudo[I],
            (f64)a->latitudo[ZEPHYRUM], (f64)a->latitudo[I],
            (f64)a->color[ZEPHYRUM], (f64)a->color[I],
            (f64)a->color[II]);
    }
    terrenum_longinqua_arbores_ponere(cursus->terra.longinqua, &tabula);
}

/* formas temporis anni praesentis tesseris et terrae longinquae dare */
interior vacuum
_arbores_temporis_ponere (
    Cursus* cursus)
{
    si (!cursus->terra.tesserae || cursus->tempus_anni >= IV)
    {
        redde;
    }
    arboretum_tesseris_dare(&cursus->arboretum, cursus->tempus_anni,
        cursus->terra.tesserae);
    _arbores_longinquas_ponere(cursus);
}

/* formas omnes temporis gignere; temporis praesentis nuntiantur */
/* sine regula sua species numquam nascitur, ergo nec gignitur */
interior b32
_species_locum_habet (
    constans Cursus* cursus,
                i32  poscit)
{
    commutatio (poscit)
    {
        casus TERRENUM_POSCIT_PETRAM:
            redde cursus->petrae.schistus > 0.0f
                || cursus->tofus.pars > 0.0f;
        casus TERRENUM_POSCIT_TOFUM:
            redde cursus->tofus.pars > 0.0f;
        casus TERRENUM_POSCIT_CALOREM:
            redde cursus->calor > 0.0f;
        ordinarius:
            redde VERUM;
    }
}

interior vacuum
_arbores_parare (
    Cursus* cursus,
       i32  tempus)
{
    i32 k;

    per (k = ZEPHYRUM; k < cursus->arboretum.specierum; k++)
    {
        s64 ante = fenestra_tempus_ms();
        i32 numerus;

        /* sine regula petrae species eam poscentes numquam nascuntur */
        si (!_species_locum_habet(cursus,
                AMBULATOR_SPECIES[k].terra.petram_poscit))
        {
            perge;
        }
        numerus = arboretum_genus_gignere(&cursus->arboretum,
            cursus->piscina, k, tempus);

        si (tempus == cursus->tempus_anni)
        {
            imprimere("ambulator: %s: formae %u, %ld ms\n",
                AMBULATOR_SPECIES[k].terra.titulus,
                (insignatus integer)numerus,
                (longus)(fenestra_tempus_ms() - ante));
        }
    }
}

/* CONI tofi (-locus-tofi coni): formae paucae saepius positae, quaeque
 * a strato pileorum pendens. Opera fixa sunt: ante tesseras */
interior vacuum
_conos_parare (
    Cursus* cursus)
{
     constans Genitor* g = genitor_conus_tofi();
      TerrenumTofiConus* coni;
    TerrenumTesseraeOpus* opera;
                 Statua* formae[TERRENUM_TOFI_CONI_FORMAE];
         GenitorPetitio  petitio;
                    s64  ante = fenestra_tempus_ms();
                    i32  numerus;
                    i32  posita = ZEPHYRUM;
                    i32  k;
                    i32  i;
                    i32  j;

    si (   !cursus->locus_tofi_valet
        || cursus->locus_tofi.genus != TERRENUM_TOFI_CONI)
    {
        redde;
    }
    coni   = (TerrenumTofiConus*)piscina_allocare(cursus->piscina,
        TERRENUM_TOFI_CONI_MAXIMI * magnitudo(TerrenumTofiConus));
    opera  = (TerrenumTesseraeOpus*)piscina_allocare(cursus->piscina,
        TERRENUM_TOFI_CONI_MAXIMI * magnitudo(TerrenumTesseraeOpus));
    si (!coni || !opera)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < TERRENUM_TOFI_CONI_FORMAE; k++)
    {
        TerrenumTofiConiForma f = terrenum_tofi_coni_forma(k);

        genitor_petitio_ordinaria(g, &petitio);
        petitio.semen                    = k * XXIX + VII;
        petitio.valores[TOFUS_COLOR]     = (f32)TOFUS_COLOR_LACTEUS;
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "altitudo"), f.altitudo);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "latitudo"), f.latitudo);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "pileus"), f.pileus);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "collum"), f.collum);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "sulci"), f.sulci);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "cacumina"), f.cacumina);
        formae[k] = genitor_gignere(g, &petitio, cursus->piscina);
        /* texturae omnibus eaedem: pictor eas semel oneret */
        per (i = ZEPHYRUM; k > ZEPHYRUM && formae[k] && formae[ZEPHYRUM]
            && i < formae[k]->texturarum
            && i < formae[ZEPHYRUM]->texturarum; i++)
        {
            constans Imago* a = &formae[ZEPHYRUM]->texturae[i];
                     Imago* b = &formae[k]->texturae[i];

            si (   a->latitudo == b->latitudo
                && a->altitudo == b->altitudo
                && memcmp(a->pixela, b->pixela,
                    (memoriae_index)a->latitudo * a->altitudo * IV)
                        == ZEPHYRUM)
            {
                b->pixela = a->pixela;
            }
        }
    }
    numerus = terrenum_tofi_loci_coni(&cursus->locus_tofi, coni,
        TERRENUM_TOFI_CONI_MAXIMI);
    per (j = ZEPHYRUM; j < numerus; j++)
    {
         constans TerrenumTofiConus* c = &coni[j];
              StereometriaQuaternio  rotatio;

        si (!formae[c->forma])
        {
            perge;
        }
        rotatio.x  = 0.0f;
        rotatio.y  = (f32)sin((f64)(c->gyrus * 0.5f));
        rotatio.z  = 0.0f;
        rotatio.w  = (f32)cos((f64)(c->gyrus * 0.5f));
        opera[posita].pictura  = formae[c->forma];
        opera[posita].gressus  = formae[c->forma];
        opera[posita].locatio  = stereometria_ex_trs(
            stereometria_vector(c->x, c->libra - tofus_unitates(
                terrenum_tofi_coni_forma(c->forma).altitudo), c->z),
            rotatio, stereometria_vector(1.0f, 1.0f, 1.0f));
        posita++;
    }
    (vacuum)terrenum_tesserae_opera_ponere(cursus->terra.tesserae,
        opera, posita);
    imprimere("ambulator: coni tofi: %u, %ld ms\n",
        (insignatus integer)posita,
        (longus)(fenestra_tempus_ms() - ante));
}

/* campanae in campanili ecclesiae: horas ad horologium ludi pulsant */
interior vacuum
_campanas_suspendere (
    Cursus* cursus)
{
    i32 k;

    si (!ambulator_campanam_incipere(&cursus->campana, cursus->piscina))
    {
        redde;
    }
    per (k = ZEPHYRUM; k < OPPIDI_CAMPANAE; k++)
    {
        OppidumCampana s;

        si (oppidum_campanam_locare(cursus->oppidum.oppidum, k, &s))
        {
            StereometriaVector p = oppidum_loci_in_mundum(
                &cursus->oppidum, stereometria_vector(s.x, s.y, s.z));
            StereometriaVector d = stereometria_directionem_transformare(
                oppidum_loci_matrix(&cursus->oppidum),
                stereometria_vector(s.d_x, 0.0f, s.d_z));

            (vacuum)ambulator_campanam_suspendere(&cursus->campana, k,
                p.x, p.y, p.z, d.x, d.z, s.latitudo);
            imprimere("ambulator: campana %u: %.1f %.1f %.1f, axis %.2f "
                "%.2f\n", (insignatus integer)k, (duplex)p.x,
                (duplex)p.y, (duplex)p.z, (duplex)d.x, (duplex)d.z);
        }
    }
}

/* MUNIA oppidi (-munia 1): puteus, officinae, chors. Loca oppido dantur
 * antequam statuae eius struuntur, ne supellex aut fenestrae ibi sint */
interior OppidumMunia*
_munia_parare (
    Cursus* cursus)
{
         Oppidum* oppidum = cursus->oppidum.oppidum;
     OppidumRete* rete    = oppidum_rete_nudum_struere(cursus->piscina,
         oppidum);
    OppidumMunia* munia;
             s32  k;

    si (!rete)
    {
        redde NIHIL;
    }
    munia = oppidum_munia_struere(cursus->piscina, oppidum, rete,
        oppidum_munia_formae());
    si (!munia)
    {
        redde NIHIL;
    }
    oppidum_munia_occupare(oppidum, munia);
    per (k = ZEPHYRUM; k < munia->stationum; k++)
    {
        constans MuniaStatio* s = &munia->stationes[k].statio;
        f32 p[III];
        s32 d_x = s->d_x;
        s32 d_z = s->d_z;

        oppidum_retis_locus(&cursus->oppidum, s->x, s->y, s->z, p);
        oppidum_loci_directionem(&cursus->oppidum, &d_x, &d_z);
        imprimere("ambulator: munia: genus %d, statio %d: actio %d, "
            "%.2f %.2f %.2f, directio %.2f %.2f\n",
            (integer)munia->munia->loci[munia->stationes[k].locus].genus,
            (integer)k, (integer)s->actio,
            (duplex)p[ZEPHYRUM], (duplex)p[I], (duplex)p[II],
            (duplex)d_x / (duplex)MUNIA_DIRECTIO,
            (duplex)d_z / (duplex)MUNIA_DIRECTIO);
    }
    redde munia;
}

/* CONCLAVIA (-conclavia): quae domus intrari possint, et texturae
 * oppidi quibus et foris et intus utuntur */
interior vacuum
_conclavia_parare (
                    Cursus* cursus,
         constans Optiones* optiones,
              OppidumMunia* munia,
             OppidumMateria* materia)
{
    OppidumRete* rete;
            s32  k;

    cursus->conclavium_modus = (i32)optiones->conclavia;
    si (!optiones->conclavia || !munia)
    {
        redde;
    }
    rete = oppidum_rete_nudum_struere(cursus->piscina,
        cursus->oppidum.oppidum);
    cursus->munia         = munia;
    cursus->conclaviorum  = oppidum_conclavia_legere(
        cursus->oppidum.oppidum, rete, munia, cursus->conclavia,
        CONCLAVIA_MAXIMA);
    cursus->conclavis_texturae.lapis      = &materia->opus;
    cursus->conclavis_texturae.lignum     = &materia->lignum;
    cursus->conclavis_texturae.tectorium  = &cursus->conclavis_tectorium;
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

/* OPPIDUM in clivo (-oppidum): statuae eius opera fixa sunt, ut coni */
interior vacuum
_oppidi_statua_dimissa (
             vacuum* ctx,
    constans Statua* statua)
{
    Cursus* cursus = (Cursus*)ctx;

    si (cursus->pro.sp)
    {
        statua_pictrix_neglegere(cursus->pro.sp, statua);
    }
    _tessera_dimissa(ctx, statua);
}

/* partes oppidi longe adhuc visi machinae tradere: textura aut statua
 * una per quadrum (omnes simul 88 MB sunt et quadrum tardant) */
interior b32
_oppidi_partes_parare (
                            vacuum* ctx,
    constans AmbulatorOppidumPartes* partes)
{
    StatuaPictrix* sp = ((Cursus*)ctx)->pro.sp;
              i32  k;

    per (k = ZEPHYRUM; sp && k < partes->numerus; k++)
    {
        constans Statua* s = partes->picturae[k].statua;

        si (!s || statua_pictrix_parata(sp, s))
        {
            perge;
        }
        si (statua_pictrix_texturam_praesumere(sp, s)
            || statua_pictrix_parare(sp, s))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_oppidum_parare (
              Cursus* cursus,
    constans Optiones* optiones)
{
            OppidumMunia* munia      = cursus->oppidi_munia;
  constans TexturaGenita* rupes      = NIHIL;
                     s64  ante       = fenestra_tempus_ms();

    si (!cursus->oppidum_valet)
    {
        redde;
    }
    si (cursus->tofi_tabulae[TOFUS_FACIES_DURA].color.pixela)
    {
        rupes = &cursus->tofi_tabulae[TOFUS_FACIES_DURA];
    }
    si (!ambulator_oppidum_initiare(&cursus->oppidi_onus,
        cursus->piscina, &cursus->oppidum, munia, rupes,
        _oppidi_statua_dimissa, cursus))
    {
        redde;
    }
    cursus->oppidi_onus.praeparatio = _oppidi_partes_parare;
    si (!ambulator_lapides_initiare(&cursus->oppidi_lapides,
        cursus->piscina, &cursus->oppidi_onus,
        (f32)optiones->oppidi_lapides))
    {
        fprintf(stderr, "ambulator: oppidum: lapides desunt\n");
    }
    _conclavia_parare(cursus, optiones, munia,
        cursus->oppidi_onus.materia);
    si (cursus->fumaria_accensa
        && ambulator_fumaria_parare(&cursus->fumaria, cursus->piscina,
               &cursus->oppidum, munia))
    {
        imprimere("ambulator: fumaria: %u\n",
            (insignatus integer)cursus->fumaria.numerus);
    }
    _campanas_suspendere(cursus);
    imprimere("ambulator: oppidum: consilium et longinquum %ld ms, "
        "distantia %.0f\n", (longus)(fenestra_tempus_ms() - ante),
        (duplex)ambulator_oppidum_distantia(&cursus->oppidi_onus,
            (f32)optiones->initium_x, (f32)optiones->initium_z));
}

/* -vicani: homines in viis oppidi */
interior vacuum
_vicanos_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    s64 ante   = fenestra_tempus_ms();
    s32 genus  = -1;
    s32 k;

    si (!cursus->oppidum_valet || optiones->vicani <= ZEPHYRUM)
    {
        redde;
    }
    si (!ambulator_vicanos_parare(&cursus->vicani, cursus->piscina,
        &cursus->oppidum, cursus->oppidi_munia, (i32)optiones->oppidum,
        (s32)optiones->vicani))
    {
        imprimere("ambulator: vicani: nulli\n");
        redde;
    }
    ambulator_vicanos_curare(&cursus->vicani, cursus->terra.opifices,
        cursus->oppidi_onus.locus ? ambulator_oppidum_distantia(
            &cursus->oppidi_onus, (f32)optiones->initium_x,
            (f32)optiones->initium_z) : 0.0f);
    imprimere("ambulator: vicani: %ld, puncta %ld, stationes %ld, %ld "
        "ms\n", (longus)cursus->vicani.vita->incolarum,
        (longus)cursus->vicani.vita->rete.punctorum,
        (longus)cursus->vicani.vita->rete.stationum,
        (longus)(fenestra_tempus_ms() - ante));
    /* ubi eos quaeras: -initium-x, -initium-z */
    per (k = 0; k < cursus->vicani.vita->rete.stationum; k++)
    {
        constans VitaStatio* s
            = &cursus->vicani.vita->rete.stationes[k];

        si (s->genus != genus && (s->genus == VITA_STATIO_AREA
            || s->genus == VITA_STATIO_PORTA))
        {
            imprimere("ambulator: vicani: %s %.0f %.0f\n", s->genus
                == VITA_STATIO_AREA ? "area" : "porta",
                (duplex)s->x, (duplex)s->z);
        }
        genus = s->genus;
    }
}

interior vacuum
_limen_spirare (
    Cursus* cursus);

interior vacuum
_vallis_spirat (
    vacuum* datum)
{
    _limen_spirare((Cursus*)datum);
}

/* MOLES graniti (-locus-graniti): opera fixa ante tesseras, ut coni
 * tofi */
interior vacuum
_graniti_moles_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    s64 ante = fenestra_tempus_ms();

    si (!cursus->locus_graniti_valet)
    {
        redde;
    }
    cursus->vallis = ambulator_vallem_gignere(&cursus->locus_graniti,
        (s32)optiones->operarii, cursus->piscina, _vallis_spirat,
        cursus);
    si (!cursus->vallis)
    {
        redde;
    }
    (vacuum)terrenum_tesserae_opera_ponere(cursus->terra.tesserae,
        cursus->vallis->opera, cursus->vallis->posita);
    imprimere("ambulator: moles graniti: %u, %ld ms\n",
        (insignatus integer)cursus->vallis->posita,
        (longus)(fenestra_tempus_ms() - ante));
}

/* si nullum saxum gignitur, saxa terreni ut antea manent */
interior vacuum
_saxa_parare (
    Cursus* cursus)
{
    s64 ante     = fenestra_tempus_ms();
    i32 numerus  = arboretum_saxa_gignere(&cursus->arboretum,
        cursus->piscina);

    numerus = terrenum_tesserae_saxa_ponere(cursus->terra.tesserae,
        cursus->arboretum.saxa, numerus);
    imprimere("ambulator: saxa graniti: formae %u, %ld ms\n",
        (insignatus integer)numerus,
        (longus)(fenestra_tempus_ms() - ante));
}


/* ============================================================
 * OVES (grex.h): greges in terra infinita
 * ============================================================ */

interior s32
_ovis_cyclus (
                Cursus* cursus,
    constans character* titulus)
{
    chorda t = chorda_ex_literis(titulus, cursus->piscina);
       i32 k;

    per (k = ZEPHYRUM; k < cursus->ovis->cyclorum; k++)
    {
        si (chorda_aequalis(cursus->ovis->cycli[k].titulus, t))
        {
            redde (s32)k;
        }
    }
    redde -I;
}

/* grex domum habet in campo: non in aqua, non in silva densa, non
 * in clivo arduo aut saxeto, non iuxta formas petrae */
interior b32
_locus_ovibus_aptus (
    vacuum* contextus,
       f32  x,
       f32  z)
{
           constans Cursus* cursus  = (constans Cursus*)contextus;
    constans TerrenumRegio* r       = &cursus->regio_ovium;

    redde terrenum_altitudo(r, x, z) > r->aqua + 0.6f
        && terrenum_silva(r, x, z) < 0.35f
        && terrenum_saxetum(r, x, z) < 0.5f
        && terrenum_clivus(r, x, z) < 0.45f
        && (!r->nudum || r->nudum(r->nudi_datum, x, z)
            > cursus->constitutio.oves.radius_gregis);
}

/* mores ex tabula communi; MENSURA (-oves 2): grex plenus in omni
 * cella parva */
interior GrexMores
_mores_ovium (
    constans Cursus* cursus)
{
    GrexMores mores = cursus->constitutio.oves;

    si (cursus->oves_plenae)
    {
        mores.frequentia     = 1.0f;
        mores.spatium_sedis  = 30.0f;
        mores.minima         = XII;
        mores.maxima         = XII;
    }
    redde mores;
}

/* statua "sheep" ex volumine et copia gregum. Sine statua: nullae
 * oves (nihil monetur praeter lineam unam) */
interior vacuum
_oves_parare (
                   Cursus* cursus,
        constans Optiones* optiones,
    constans TerrenumRegio* regio)
{
       GrexMores mores;
          chorda titulus = chorda_ex_literis("sheep",
              cursus->piscina);
          chorda  octeti;
   StatuaFructus  f;
             Xar* index;
             b32  inventum = FALSUM;
             i32  k;

    si (optiones->oves <= ZEPHYRUM || !cursus->volumen)
    {
        redde;
    }
    index = statuae_enumerare(cursus->volumen, cursus->piscina);
    per (k = ZEPHYRUM; index && k < xar_numerus(index); k++)
    {
        StatuaeInscriptio* x = (StatuaeInscriptio*)xar_obtinere(index,
            k);

        si (!chorda_aequalis(x->titulus, titulus))
        {
            perge;
        }
        octeti = volumen_massam_promere(cursus->volumen,
            x->sigillum_hex, cursus->piscina, &inventum);
        si (!inventum)
        {
            frange;
        }
        f = statua_glb_legere(octeti, cursus->piscina);
        si (f.successus)
        {
            cursus->ovis = f.statua;
        }
        frange;
    }
    si (!cursus->ovis)
    {
        imprimere("ambulator: oves: statua 'sheep' in volumine"
            " deest\n");
        redde;
    }
    cursus->ovis_forma = mundus_forma(cursus->ovis, cursus->piscina);
    cursus->ovis_matrices = (StereometriaMatrix*)piscina_allocare(
        cursus->piscina, (memoriae_index)GREX_ANIMALIA_MAXIMA
            * ((memoriae_index)cursus->ovis->nodorum + I)
            * magnitudo(StereometriaMatrix));
    cursus->ovis_cycli[GREX_LATET]     = -I;
    cursus->ovis_cycli[GREX_STAT]      = _ovis_cyclus(cursus, "idle");
    cursus->ovis_cycli[GREX_PASCITUR]  = _ovis_cyclus(cursus, "graze");
    cursus->ovis_cycli[GREX_AMBULAT]   = _ovis_cyclus(cursus, "walk");
    cursus->ovis_cycli[GREX_BIBIT]     = _ovis_cyclus(cursus, "graze");
    cursus->ovis_cycli[GREX_FUGIT]     = _ovis_cyclus(cursus, "run");

    cursus->oves_plenae  = optiones->oves >= II;
    mores                = _mores_ovium(cursus);
    cursus->regio_ovium  = *regio;
    cursus->oves         = grex_creare(cursus->piscina,
        (i32)optiones->terrenum, &mores);
}


/* ====================================================
 * LIMACES ET CERTAMEN (ambulator_pugna.h): hic solum quod ludus de
 * eis scit - ubi habitent, quando persona pugnare possit, unde
 * statuae cum cyclis pugnae veniant
 * ==================================================== */

#define PERSONAE_COLLECTIO  "assets__harena"
#define ALIGERI_STATUA      "statuae/volans.glb"
#define LIMACIS_FIGURA      "plastica/figurae/limax.stml"
#define GIGANTIS_STATUA     "statuae/mossy-golem.glb"
#define GIGANTIS_SAXUM      "statuae/golem-boulder.glb"
#define FORAS_LONGE         3.4f         /* a limine, post hypogeum */
#define GIGANTIS_AUDITUS    45.0f
#define ACIES_GIGANTIS      0.6f         /* pars hebetudinis ablata */
#define NUMMI_CONSPICUI          4.0f   /* secundae post captas */
#define GIGANTIS_LINEA      320          /* vita, pixela */

/* limaces in campis apertis habitant: non in aqua, silva, saxeto,
 * clivo arduo, nec ubi castellum stat */
interior b32
_locus_limacibus_aptus (
    vacuum* contextus,
       f32  x,
       f32  z)
{
           constans Cursus* cursus  = (constans Cursus*)contextus;
    constans TerrenumRegio* r       = &cursus->regio_limacum;

    redde terrenum_altitudo(r, x, z)
            > terrenum_aqua_loci(r, x, z) + 0.4f
        && terrenum_silva(r, x, z) < 0.45f
        && terrenum_saxetum(r, x, z) < 0.4f
        && terrenum_clivus(r, x, z) < 0.35f
        && terrenum_formae_pondus(r, x, z) <= 0.0f;
}

/* gigas sub rupibus, ubi nihil aliud est (ambulator_gigas.h) */
interior b32
_locus_giganti_aptus (
    vacuum* contextus,
       f32  x,
       f32  z)
{
    constans Cursus* cursus = (constans Cursus*)contextus;

    redde ambulator_gigantis_locus_aptus(&cursus->regio_limacum, x, z);
}

/* MundusLatusFonsPersonae: eadem persona cum cyclis pugnae, si
 * bibliotheca rerum eam habet; portata eius simul legitur */
interior chorda
_personam_pugnantem_legere (
     vacuum* contextus,
     chorda  titulus,
    Piscina* piscina)
{
       Cursus* cursus = (Cursus*)contextus;
    character  propria[C];
    character  via[DXII];
       chorda  octeti;
          i32  k;

    memset(&octeti, ZEPHYRUM, magnitudo(octeti));
    cursus->personae_portata = 0.0f;
    si (titulus.mensura > LXIV)
    {
        redde octeti;
    }
    sprintf(propria, "statuae/%.*s.glb", (integer)titulus.mensura,
        (constans character*)titulus.datum);
    per (k = ZEPHYRUM; k < PERSONAE_LUDI; k++)
    {
        constans PersonaLudi* p = persona_ludi(k);

        si (strcmp(p->via, propria) == ZEPHYRUM)
        {
            cursus->personae_portata = p->portata;
        }
    }
    octeti = heros_plagula(propria, piscina);
    si (octeti.mensura == ZEPHYRUM
        && cursus->pugna_valet
        && bibliotheca_rerum_invenire(&cursus->bibliotheca,
        PERSONAE_COLLECTIO, propria, NIHIL, via, (i32)magnitudo(via)))
    {
        octeti = filum_legere_totum(via, piscina);
    }
    redde octeti;
}

/* index personae quae NUNC ambulat, etiam cum volumen ipsum eam dedit
 * (sine certamine) */
interior i32
_index_personae (
    constans Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;
                       character  propria[C];
                             i32  i;
                             i32  k;

    per (i = ZEPHYRUM; m->personae && i < xar_numerus(m->personae); i++)
    {
        constans StatuaeInscriptio* x = (constans StatuaeInscriptio*)
            xar_obtinere(m->personae, i);

        si (   x->titulus.mensura > LXIV
            || !chorda_aequalis(x->sigillum_hex, m->sigillum_personae))
        {
            perge;
        }
        sprintf(propria, "statuae/%.*s.glb",
            (integer)x->titulus.mensura,
            (constans character*)x->titulus.datum);
        per (k = ZEPHYRUM; k < PERSONAE_LUDI; k++)
        {
            si (strcmp(persona_ludi(k)->via, propria) == ZEPHYRUM)
            {
                redde k;
            }
        }
    }
    redde ZEPHYRUM;
}

/* gigas in picturam et sonum; novus picturam denuo incipit */
interior vacuum
_gigantis_gradum_ornare (
            Cursus* cursus,
    constans Pugna* pugna)
{
           constans Gigas* g = &cursus->pugna.gigas.gigas;
    constans PugnaAthleta* p = &pugna->athletae[ZEPHYRUM];
                      i32  id;

    si (!g->adest || !cursus->gigantis_pictura)
    {
        redde;
    }
    id = pugna->creaturae[g->index].id;
    si (id != cursus->gigantis_id)
    {
        gigas_picturam_incipere(cursus->gigantis_pictura, g, pugna);
        cursus->gigantis_id = id;
    }
    gigas_picturam_gradui(cursus->gigantis_pictura, g, pugna,
        &cursus->pugna.gigas.mores);
    ambulator_pugna_picturam_gigantis(cursus->pugnae_pictura, g,
        cursus->pugna.gigas.mores.moles);
    si (cursus->pugnae_sonant)
    {
        gigas_sonum_gradui(&cursus->gigantis_soni, &cursus->sonus, g,
            p->x, p->z, ambulator_gigantis_spatium(
                &cursus->pugna.gigas, GIGANTIS_AUDITUS));
    }
}

/* quod artes ictuum hoc gradu fecerunt: frusta */
interior vacuum
_ictus_ornare (
    Cursus* cursus)
{
    i32 k;

    per (k = ZEPHYRUM; k < cursus->ictus.eventuum; k++)
    {
        constans PugnaIctusEventus* e = &cursus->ictus.eventus[k];

        commutatio (e->genus)
        {
            casus PUGNA_ICTUS_EVENTUS_FALX_SECAT:
            casus PUGNA_ICTUS_EVENTUS_FALX_FRANGITUR:
                ambulator_pugna_picturam_spargere(
                    cursus->pugnae_pictura,
                    AMBULATOR_FRUSTUM_SCINTILLAE, e->x, e->y, e->z,
                    VIII, 5.0f, 0.18f, 0.35f);
                frange;
            casus PUGNA_ICTUS_EVENTUS_GYRUS:
                ambulator_pugna_picturam_spargere(
                    cursus->pugnae_pictura, AMBULATOR_FRUSTUM_PULVERIS,
                    e->x, e->y + 0.2f, e->z, XII, 6.0f, 0.4f, 0.4f);
                frange;
            casus PUGNA_ICTUS_EVENTUS_ANULUS:
                ambulator_pugna_picturam_spargere(
                    cursus->pugnae_pictura, AMBULATOR_FRUSTUM_GLACIEI,
                    e->x, e->y + 0.3f, e->z, XXIV, 9.0f, 0.24f, 0.5f);
                frange;
            casus PUGNA_ICTUS_EVENTUS_TONITRUS:
                ambulator_pugna_picturam_spargere(
                    cursus->pugnae_pictura, AMBULATOR_FRUSTUM_FULGORIS,
                    e->x, e->y + 0.5f, e->z, XXIV, 10.0f, 0.24f, 0.4f);
                frange;
            casus PUGNA_ICTUS_EVENTUS_FALX:
            ordinarius:
                frange;
        }
    }
}

interior vacuum
_pugnae_gradum_ornare (
            vacuum* contextus,
    constans Pugna* pugna)
{
    Cursus* cursus = (Cursus*)contextus;

    experientia_victos_numerare(pugna, cursus->artium.victi);
    ambulator_pugna_picturam_gradui(cursus->pugnae_pictura, pugna);
    si (cursus->pugnae_sonant)
    {
        ambulator_pugna_sonum_gradui(&cursus->pugnae_soni,
            &cursus->sonus, pugna);
        si (cursus->pugna.praeda.capti > ZEPHYRUM)
        {
            ambulator_pugna_nummum_sonare(&cursus->pugnae_soni,
                &cursus->sonus);
        }
    }
    _gigantis_gradum_ornare(cursus, pugna);
    ambulator_visor_picturam_gradui(cursus->visoris_pictura,
        &cursus->visor, cursus->pugnae_pictura);
    _ictus_ornare(cursus);
    si (cursus->pugnae_sonant)
    {
        harena_ictus_sonare(&cursus->ictus, &cursus->visoris_soni);
        harena_iactus_sonare(&cursus->visor.iactus,
            &cursus->visoris_soni);
        harena_elementa_sonare(&cursus->visor.elementa,
            &cursus->visoris_soni);
    }
}

/* in gradu pugnae ipso: quod lusor iacit */
interior vacuum
_telum_gradui (
                 vacuum* contextus,
                  Pugna* pugna,
    constans PugnaMores* mores)
{
                   Cursus* cursus = (Cursus*)contextus;
    AmbulatorVisorQuadrum  q;

    memset(&q, ZEPHYRUM, magnitudo(q));
    q.mores              = &cursus->constitutio.visor;
    q.iactuum            = &cursus->constitutio.iactuum;
    q.pugnae             = mores;
    q.modi[TELUM_GLANS]  = cursus->possessiones.artes.nodi[ZEPHYRUM];
    q.modi[TELUM_ARCUS]  = cursus->possessiones.artes.nodi[
        ARTES_ARCUS(ZEPHYRUM)];
    pugna_ictus_gradi(&cursus->ictus, pugna, mores,
        &cursus->visor.elementa.leges, PUGNA_DT);
    ambulator_visor_gradui(&cursus->visor, &q, pugna, PUGNA_DT);
}

/* pictor superior lateris: officina, deinde corda sub signis ictus */
interior vacuum
_superiora_pingere (
    vacuum* contextus,
    vacuum* mandata,
       s32  x,
       s32  y,
       s32  latitudo,
       s32  altitudo)
{
    Cursus* cursus  = (Cursus*)contextus;
       b32  nummi   = FALSUM;

    ambulator_officina_pingere(&cursus->officina, mandata, x, y,
        latitudo, altitudo);
    si (_in_terra(cursus) && !_vehitur(cursus))
    {
        nummi = ambulator_castra_pingere(&cursus->castra,
            &cursus->possessiones.peculium,
            &cursus->constitutio.mercium.peculium, (Mandata*)mandata,
            x, y, latitudo, altitudo, cursus->ambulator.per_moderamen
            ? "[X]" : "[J]");
    }
    si (!nummi && _aliger_licet(cursus))
    {
        ambulator_aligerum_signum_pingere(&cursus->aliger,
            &cursus->ambulator.latus.lusor, (Mandata*)mandata, x, y,
            latitudo, altitudo, cursus->ambulator.per_moderamen
            ? "[A]" : "[E]");
    }
    si (!nummi && cursus->nummi_conspicui > 0.0f)
    {
        ambulator_nummos_pingere(&cursus->possessiones.peculium,
            (Mandata*)mandata, x, y, latitudo);
    }
    si (_telum_licet(cursus))
    {
        ambulator_visor_signum_pingere(&cursus->visor,
            (Mandata*)mandata, x, y, latitudo, altitudo);
    }
    si (cursus->corda_picta)
    {
        ambulator_pugna_corda_pingere((Mandata*)mandata, x + X, y + XL,
            cursus->cordum_pictorum, cursus->constitutio.pugna.vita);
    }
    si (cursus->gigantis_vita >= ZEPHYRUM && latitudo > GIGANTIS_LINEA)
    {
        ambulator_pugna_gigantem_pingere((Mandata*)mandata,
            x + (latitudo - GIGANTIS_LINEA) / II, y + altitudo - XL,
            GIGANTIS_LINEA, (f32)cursus->gigantis_vita
            / (f32)cursus->pugna.gigas.gigas.vita_summa,
            cursus->constitutio.gigantis.gradus_ii,
            cursus->constitutio.gigantis.gradus_iii,
            cursus->gigantis_apertus);
    }
}

/* statuae gigantis; quae deest forma simplici pingitur */
interior StatuaFructus
_statuam_gigantis_legere (
                Cursus* cursus,
    constans character* titulus)
{
    StatuaFructus fructus;
        character via[DXII];

    memset(&fructus, ZEPHYRUM, magnitudo(fructus));
    si (bibliotheca_rerum_invenire(&cursus->bibliotheca,
        PERSONAE_COLLECTIO, titulus, NIHIL, via, (i32)magnitudo(via)))
    {
        fructus = statua_glb_legere(filum_legere_totum(via,
            cursus->piscina), cursus->piscina);
    }
    si (!fructus.successus)
    {
        fructus.statua = NIHIL;
    }
    redde fructus;
}

interior vacuum
_gigantem_parare (
    Cursus* cursus)
{
    StatuaFructus gigas = _statuam_gigantis_legere(cursus,
        GIGANTIS_STATUA);
    StatuaFructus saxum = _statuam_gigantis_legere(cursus,
        GIGANTIS_SAXUM);

    cursus->gigantis_pictura = gigas_pictura_creare(cursus->piscina,
        &gigas, &saxum);
    cursus->gigantis_vita = -I;
}

/* figurae comitum; plagula deest: forma ex codice */
interior vacuum
_asseclas_parare (
    Cursus* cursus)
{
    i32 k;

    cursus->asseclarum_pictura = (AsseclaePictura*)
        piscina_allocare_ordinatum(cursus->piscina,
            magnitudo(AsseclaePictura), VIII);
    si (   !cursus->asseclarum_pictura
        || !asseclae_picturam_struere(cursus->asseclarum_pictura,
               cursus->piscina)
        || !asseclae_effectus_struere(&cursus->asseclarum_effectus,
               cursus->piscina))
    {
        cursus->asseclarum_pictura = NIHIL;
        redde;
    }
    per (k = ZEPHYRUM; k < (i32)ASSECLAE_FORMAE; k++)
    {
        StatuaFructus f = _statuam_gigantis_legere(cursus,
            asseclae_statuae_via((AsseclaForma)k));

        (vacuum)asseclae_picturam_vestire(cursus->asseclarum_pictura,
            cursus->piscina, (AsseclaForma)k, f.statua);
    }
}

/* pugna nova, et ludi initio et cum alia persona e servatis intrat:
 * incipere omnia delet, ergo vocanda hic solum iunguntur */
interior vacuum
_pugnam_incipere (
               Cursus* cursus,
    constans Optiones* optiones)
{
    ambulator_visor_incipere(&cursus->visor,
        &cursus->constitutio.iactuum);
    ambulator_pugna_incipere(&cursus->pugna, &cursus->constitutio.pugna,
        (i64)optiones->terrenum);
    cursus->pugna.missilia     = _telum_gradui;
    cursus->pugna.post_gradum  = _pugnae_gradum_ornare;
    cursus->pugna.contextus    = cursus;
    cursus->gigantis_id        = ZEPHYRUM;
    cursus->gigantis_vita      = -I;
}

/* post solum paratum. Figura limacis deest: ludus sine certamine */
interior vacuum
_pugnam_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    si (!cursus->terra.tesserae || optiones->pugna == ZEPHYRUM)
    {
        redde;
    }
    cursus->pugnae_pictura = ambulator_pugna_pictura_creare(
        cursus->piscina, filum_legere_totum(LIMACIS_FIGURA,
            cursus->piscina));
    si (!cursus->pugnae_pictura)
    {
        imprimere("ambulator: pugna: figura limacis deest\n");
        redde;
    }
    cursus->visoris_pictura = ambulator_visor_pictura_creare(
        cursus->piscina);
    cursus->ictuum_pictura = harena_ictus_pictura_creare(
        cursus->piscina);
    pugna_ictus_incipere(&cursus->ictus);
    si (!cursus->visoris_pictura || !cursus->ictuum_pictura)
    {
        imprimere("ambulator: telum: memoria deest\n");
        redde;
    }
    _pugnam_incipere(cursus, optiones);
    _gigantem_parare(cursus);
    _asseclas_parare(cursus);
    cursus->praeda_pingitur = praedae_picturam_struere(
        &cursus->praedae_pictura, cursus->piscina);
    /* passus fixus tacet (vide _sonum_parare) */
    si (   optiones->sonus > ZEPHYRUM
        && cursus->tempus.genus == HOROLOGIUM_LUDI_VERUM)
    {
        ambulator_pugna_sonum_parare(&cursus->pugnae_soni,
            &cursus->sonus);
        gigas_sonum_parare(&cursus->gigantis_soni, &cursus->sonus);
        (vacuum)harena_sonum_in_alieno(&cursus->visoris_soni,
            &cursus->sonus);
        cursus->pugnae_sonant = VERUM;
    }
    mundus_latus_pictorem_superiorem_ponere(&cursus->ambulator.latus,
        _superiora_pingere, cursus);
    cursus->pugna_valet = VERUM;
}

/* personae domi factae omni initio eligi possunt, etiam sine certamine
 * et sine terra genita; pugna_valet iam constat */
interior vacuum
_personas_parare (
    Cursus* cursus)
{
    i32 k;

    mundus_latus_fontem_personae_ponere(&cursus->ambulator.latus,
        _personam_pugnantem_legere, cursus);
    per (k = ZEPHYRUM; heros_plagulae_titulus(k); k++)
    {
        mundus_latus_personam_propriam_addere(&cursus->ambulator.latus,
            heros_plagulae_titulus(k), heros_plagulae_vetus(k));
    }
}

/* persona pugnare potest: in solo aut in aere, non in muro, aqua,
 * ictu longo, tormento, saltu iusso */
interior b32
_pugnare_licet (
    constans Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;
           constans MundusCorpus* c = &m->lusor.corpus;

    redde !c->scandit && !(c->emersio_restat > 0.0f)
        && !(c->ictus_restat > 0.0f)
        && c->status != MUNDUS_STATUS_NATAT
        && c->status != MUNDUS_STATUS_FLUITAT
        && m->iactor.tormentum.status == TORMENTUM_QUIES
        && !ambulator_unda_tenet(&cursus->unda)
        && !ambulator_aliger_tenet(&cursus->aliger)
        && !cursus->saltus_pendet;
}

/* vita gigantis vigilantis; mutata: tabella denuo pingenda */
interior b32
_lineam_gigantis_curare (
    Cursus* cursus)
{
    constans Gigas* g        = &cursus->pugna.gigas.gigas;
               s32  vita     = ambulator_gigas_vigilat(
                   &cursus->pugna.gigas) ? g->vita : -I;
               b32 apertus  = vita >= ZEPHYRUM && gigas_apertus(g);

    si (   vita    == cursus->gigantis_vita
        && apertus == cursus->gigantis_apertus)
    {
        redde FALSUM;
    }
    cursus->gigantis_vita     = vita;
    cursus->gigantis_apertus  = apertus;
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

/* res emptae in corpus personae: eaedem ac in hypogeo */
interior vacuum
_auctus_ferre (
    Cursus* cursus)
{
    PugnaAthleta a;
    MundusAuctus m;

    memset(&a, ZEPHYRUM, magnitudo(a));
    peculium_augere(&cursus->possessiones.peculium,
        &cursus->constitutio.mercium.peculium, &a);
    m.cursus        = a.cursus_auctus;
    m.saltus        = a.saltus_auctus;
    m.saltus_aeris  = a.saltus_additi;
    m.ictus         = a.fugae_additae;
    mundus_corpus_augere(&cursus->ambulator.latus.lusor.corpus, &m);
}

/* glandes captae in peculium. Servantur cum nihil iam iacet aut
 * numerus evanuit, ne plagula ad singulas scribatur. Redde:
 * pingendum */
interior b32
_nummos_curare (
    Cursus* cursus,
       f32  secundae)
{
    s32 capti       = ambulator_praedam_tradere(&cursus->pugna.praeda);
    b32 conspicuum  = cursus->nummi_conspicui > 0.0f;

    si (capti > ZEPHYRUM)
    {
        peculium_nummos_addere(&cursus->possessiones.peculium, capti);
        cursus->nummi_conspicui  = NUMMI_CONSPICUI;
        cursus->nummi_servandi   = VERUM;
        ambulator_pingendum_ponere(&cursus->ambulator);
        redde VERUM;
    }
    si (   cursus->nummi_servandi
        && (!conspicuum || praeda_numerus(
               &cursus->pugna.praeda.praeda) == ZEPHYRUM))
    {
        cursus->nummi_servandi = FALSUM;
        _possessiones_condere(cursus);
    }
    si (!conspicuum)
    {
        redde FALSUM;
    }
    cursus->nummi_conspicui -= secundae;
    si (cursus->nummi_conspicui <= 0.0f)
    {
        ambulator_pingendum_ponere(&cursus->ambulator);
    }
    redde VERUM;
}

/* ante mundum (_personam_promovere). Redde: pingendum */
interior b32
_pugnam_curare (
    Cursus* cursus,
       s64  ms)
{
       MundusLatusMontatio* m = &cursus->ambulator.latus;
    AmbulatorPugnaeQuadrum  q;
              PugnaAthleta* a = &cursus->pugna.pugna.athletae[ZEPHYRUM];
                       b32  agitur;
                       b32  corda;

    si (   !cursus->pugna_valet || !_in_terra(cursus)
        || mundus_latus_intus(m))
    {
        redde FALSUM;
    }
    peculium_augere(&cursus->possessiones.peculium,
        &cursus->constitutio.mercium.peculium, a);
    a->portata   = cursus->personae_portata;
    q.mores      = &cursus->constitutio.pugna;
    q.solum      = terrenum_tesserae_solum(cursus->terra.tesserae);
    q.aptus      = _locus_limacibus_aptus;
    q.contextus  = cursus;
    q.licet      = _pugnare_licet(cursus);
    q.secundae   = (f32)ms / 1000.0f;
    q.gigantis   = cursus->gigantis_pictura
        ? &cursus->constitutio.gigantis : NIHIL;
    q.gigantes        = &cursus->constitutio.gigantes;
    q.gigantis_aptus  = _locus_giganti_aptus;
    q.peculium        = &cursus->possessiones.peculium;
    q.celeritas       = MUNDUS_CELERITAS_CURSUS
        * (1.0f + m->lusor.corpus.auctus.cursus);
    q.praeda          = cursus->praeda_pingitur
        ? &cursus->constitutio.praeda : NIHIL;
    _telum_sequi(cursus);
    cursus->visor.tenet    = cursus->iactus_bulla
        || cursus->iactus_clavis;
    cursus->visor.adducit  = cursus->adductus_bulla
        || cursus->adductus_clavis;
    cursus->visor.vehitur  = ambulator_unda_tenet(&cursus->unda)
        || ambulator_aliger_tenet(&cursus->aliger)
        || ambulator_scansio_tenet(&cursus->scansio);
    corda  = ambulator_visor_curare(&cursus->visor,
        &cursus->constitutio.visor, &m->lusor, &cursus->pugna.pugna,
        q.licet && cursus->veli_status == VELUM_NULLUM, q.secundae);
    cursus->ictus.lusores[ZEPHYRUM].modi =
        cursus->possessiones.artes.nodi[ARTES_ICTUS(ZEPHYRUM)];
    pugna_ictus_ante(&cursus->ictus, &cursus->pugna.pugna);
    corda = pugna_ictus_vivit(&cursus->ictus) || corda;
    si (corda)
    {
        ambulator_pingendum_ponere(&cursus->ambulator);
    }
    agitur       = ambulator_pugna_curare(&cursus->pugna, &m->lusor,
        &q) || corda;
    corda        = cursus->pugna.conspicua > 0.0f;
    si (   corda   != cursus->corda_picta
        || a->vita != cursus->cordum_pictorum)
    {
        cursus->corda_picta      = corda;
        cursus->cordum_pictorum  = a->vita;
        ambulator_pingendum_ponere(&cursus->ambulator);
        agitur = VERUM;
    }
    agitur = _nummos_curare(cursus, q.secundae) || agitur;
    redde _lineam_gigantis_curare(cursus) || agitur;
}

/* statuae quadri aliae: persona denuo legenda (priores mortuae) */
interior vacuum
_pugnae_personam_ponere (
    Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;

    si (cursus->pugna_valet)
    {
        ambulator_pugna_pictura_personam_ponere(cursus->pugnae_pictura,
            m->persona, m->momenta_personae, m->momentorum_personae);
    }
}

/* si @origo persona est, @locata in clivum undae inclinatur aut in
 * sella machinae volantis ponitur */
interior vacuum
_personam_undae_inclinare (
          constans Cursus* cursus,
    constans StatuaLocata* origo,
             StatuaLocata* locata)
{
    si (   cursus->unda.positura
        && origo->statua == cursus->ambulator.latus.persona)
    {
        unda_posituram_locare(cursus->unda.positura,
            &cursus->unda.lusor, locata);
    }
    si (   cursus->aliger_valet
        && origo->statua == cursus->ambulator.latus.persona)
    {
        ambulator_aligeri_personam(&cursus->aliger,
            cursus->ambulator.latus.lusor.corpus.facies, locata);
    }
}

/* figura in indicem; persona, in posituram ultimam iam flexa, cum
 * tunica laxa */
interior vacuum
_corpus_locare (
                   Cursus* cursus,
    constans StatuaLocata* origo,
             StatuaLocata* l)
{
    StatuaLocata velum;

    si (   origo->statua == cursus->ambulator.latus.persona
        && ambulator_pernox_sedet(&cursus->pernox))
    {
        ambulator_pernoctis_personam(&cursus->pernox, l);
    }
    alioquin si (origo->statua == cursus->ambulator.latus.persona)
    {
        ambulator_scansionis_personam(&cursus->scansio,
            &cursus->ambulator.latus.lusor, _nunc(cursus), l);
        (vacuum)ambulator_pedes_aptare(cursus->pedes,
            &cursus->ambulator.latus.lusor.corpus,
            cursus->ambulator.latus.lusor.mundus.solum,
            cursus->ambulator.latus.tituli_personae, _nunc(cursus), l);
    }
    si (   cursus->pannus
        && origo->statua == cursus->ambulator.latus.persona
        && pannus_lusoris_vestire(cursus->pannus, cursus->pro.sp,
            cursus->ambulator.latus.tituli_personae, _nunc(cursus), l,
            &velum))
    {
        (vacuum)statua_locatae_addere(cursus->pro.index, &velum);
    }
    (vacuum)statua_locatae_seriem_addere(cursus->pro.index, l, I);
}

/* corpora lateris (persona secundum pugnam), deinde limaces et cetera */
interior vacuum
_pugnam_locare (
                   Cursus* cursus,
    constans StatuaLocata* locatae,
                      i32  numerus,
       StereometriaVector  oculus)
{
    constans AmbulatorPugna* a = &cursus->pugna;
                        i32  k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        StatuaLocata l = locatae[k];

        si (ambulator_pugna_pictura_personam(cursus->pugnae_pictura,
            &a->pugna, &a->prior, &cursus->constitutio.pugna, a->pars,
            &l))
        {
            _personam_undae_inclinare(cursus, &locatae[k], &l);
            si (locatae[k].statua == cursus->ambulator.latus.persona)
            {
                ambulator_visor_personam(cursus->visoris_pictura,
                    &cursus->visor, &a->pugna, a->pars, &l);
            }
            _corpus_locare(cursus, &locatae[k], &l);
        }
        alioquin
        {
            cursus->persona_micat = VERUM;
        }
    }
    cursus->vaporum_pugnae = ambulator_pugna_pictura_locare(
        cursus->pugnae_pictura, cursus->pro.index, &a->pugna, &a->prior,
        &cursus->constitutio.pugna, a->pars);
    /* ad focum sedentes ambulator_pernox locat */
    si (   cursus->asseclarum_pictura
        && !ambulator_pernox_sedet(&cursus->pernox))
    {
        ambulator_asseclas_locare(&a->asseclae,
            cursus->asseclarum_pictura, cursus->pro.index, a->pars);
        ambulator_asseclarum_effectus_locare(&a->asseclae,
            &cursus->asseclarum_effectus, cursus->pro.index, a->pars,
            -cursus->ambulator.latus.lusor.oculi_gyrus
                * STEREOMETRIA_PI / 180.0f);
    }
    ambulator_visor_locare(cursus->visoris_pictura, &cursus->visor,
        &a->pugna, cursus->pro.index, oculus, a->pars);
    harena_ictus_locare(cursus->ictuum_pictura, &cursus->ictus,
        &a->pugna, cursus->pro.index, a->pars);
    si (cursus->praeda_pingitur)
    {
        praedam_locare(&cursus->praedae_pictura, cursus->pro.index,
            &a->praeda.prior, &a->praeda.praeda, a->pars,
            ((f32)a->pugna.passus - 1.0f + a->pars) * PUGNA_DT);
    }
    si (   a->gigas.gigas.adest && cursus->gigantis_id
        == a->pugna.creaturae[a->gigas.gigas.index].id)
    {
        gigas_picturam_locare(cursus->gigantis_pictura,
            cursus->pro.index, a->pars, ((f32)a->pugna.passus - 1.0f
            + a->pars) * PUGNA_DT);
    }
}

/* fumus oppidi post vapores lapsuum, quantum loci restat */
interior vacuum
_fumaria_addere (
              Cursus* cursus,
    StatuaPictrixLux* lux)
{
    si (cursus->fumaria.numerus == ZEPHYRUM || !_in_terra(cursus))
    {
        redde;
    }
    lux->vapores = cursus->vapores;
    lux->vaporum += fumarium_vapores(&cursus->fumaria.fumarium,
        cursus->vapores + lux->vaporum, ASPERGO_MAXIMA - lux->vaporum);
}

/* pulvis pugnae post vapores lapsuum, quantum loci restat */
interior vacuum
_pugnae_vapores_addere (
              Cursus* cursus,
    StatuaPictrixLux* lux)
{
    constans StatuaVapor* v;
                     i32  k;

    si (!cursus->pugna_valet || cursus->vaporum_pugnae == ZEPHYRUM)
    {
        redde;
    }
    v = ambulator_pugna_pictura_vapores(cursus->pugnae_pictura);
    per (k = ZEPHYRUM; k < cursus->vaporum_pugnae
        && lux->vaporum < ASPERGO_MAXIMA; k++)
    {
        cursus->vapores[lux->vaporum++] = v[k];
    }
    cursus->vapores_omissi  = cursus->vaporum_pugnae - k;
    lux->vapores            = cursus->vapores;
}


/* ====================================================
 * PULVIS SUB PEDIBUS (pulvis.h) et RES CADENTES (cadentia_viva.h):
 * hic solum quod ludus de eis scit
 * ==================================================== */

/* VERUM si scaena nunc nivalis est (-nix coacta, scaena praevia
 * nivalis, aut hiems in terra) */
interior b32
_nix_adest (
    constans Cursus* cursus)
{
    redde    cursus->nix_coacta > 0.5f
          || (cursus->nix_coacta < 0.0f && cursus->officina.scaena
              && cursus->officina.plagula_valet
              && cursus->officina.plagula.descriptio.nix > 0.5f)
          || (cursus->nix_coacta < 0.0f && _in_terra(cursus)
              && cursus->tempus_anni == III);
}

/* nix CADIT: in terra infinita solum cum aura ningit; alibi ubi nix
 * adest */
interior f32
_nix_cadens (
    constans Cursus* cursus)
{
    si (cursus->aura_valet)
    {
        f32 vis = aura_effectus(&cursus->aura).nix / 0.6f;

        redde vis > 1.0f ? 1.0f : vis;
    }
    redde _nix_adest(cursus) ? 1.0f : 0.0f;
}

/* quae pars diei nunc est (aura per partem manet) */
interior i32
_aurae_pars (
    constans Cursus* cursus)
{
    i32 pars = (i32)(cursus->hora * (f32)AURA_PARTES_DIEI / 24.0f);

    redde pars >= AURA_PARTES_DIEI ? AURA_PARTES_DIEI - I : pars;
}

/* quoque quadro: aura terrae infinitae. Genus ex semine, tempore
 * anni, die et parte diei (nisi coacta); status lente sequitur;
 * ventus cursus ex vento basis et factore aurae */
/* auram cogere (genus infra 0: aura ex semine redit et lente
 * sequitur). @statim: status statim plenus; aliter aura coacta
 * lente ad metam it. Optio -aura (statim) et iussum portus hinc */
interior vacuum
_auram_cogere (
    Cursus* cursus,
       s32  genus,
       b32  statim)
{
    si (genus < ZEPHYRUM)
    {
        cursus->aura_coacta  = FALSUM;
        cursus->aura_fluit   = FALSUM;
        redde;
    }
    cursus->aura_coacta = VERUM;
    si (statim)
    {
        aura_initiare_morum(&cursus->aura,
            &cursus->constitutio.aura, genus);
        cursus->aura_fluit = FALSUM;
    }
    alioquin
    {
        aura_metam_ponere(&cursus->aura, genus);
        cursus->aura_fluit = VERUM;
    }
}

interior vacuum
_auram_curare (
    Cursus* cursus,
       s64  ms)
{
    b32 valet = _in_terra(cursus);

    si (!valet)
    {
        cursus->aura_valet  = FALSUM;
        cursus->ventus      = cursus->ventus_basis;
        redde;
    }
    si (!cursus->aura_coacta)
    {
               s32 genus;
        AuraNumeri meta = aura_meta_partis_morum(
            &cursus->constitutio.aura, cursus->aurae_semen,
            (s32)cursus->tempus_anni, LOCUS_UMIDUS,
            cursus->dies_acti, _aurae_pars(cursus), &genus);

        si (!cursus->aura_valet)
        {
            /* initium: aura diei statim plena */
            aura_initiare_morum(&cursus->aura,
                &cursus->constitutio.aura, genus);
            aura_metam_propriam_ponere(&cursus->aura, genus, meta);
            cursus->aura.status = cursus->aura.meta;
        }
        alioquin
        {
            /* pars nova metam suam fert (dies serenus alius
             * aliam copiam nubium habet) */
            aura_metam_propriam_ponere(&cursus->aura, genus, meta);
        }
        aura_gradi(&cursus->aura, (f32)ms / 1000.0f);
    }
    alioquin si (cursus->aura_fluit)
    {
        /* iussum portus: aura coacta lente ad metam it */
        aura_gradi(&cursus->aura, (f32)ms / 1000.0f);
    }
    cursus->aura_valet  = VERUM;
    cursus->ventus      = cursus->ventus_basis
        * aura_effectus(&cursus->aura).ventus;
    aura_nubes_gradi(&cursus->nubes, cursus->ventus, ms);
}

/* 0 .. I: quantum gigas vigilans oculum removerit */
interior f32
_recessus (
    constans Cursus* cursus)
{
    redde cursus->pugna_valet && _in_terra(cursus)
        ? ambulator_gigantis_recessus(&cursus->pugna.gigas) : 0.0f;
}

/* oculus vicorum: intra oppidum et paulo extra moenia */
#define VICI_SEMI        92.0f
#define VICI_SUPRA       (-45.0f)
#define VICI_INFRA       130.0f

interior b32
_in_vico (
    constans Cursus* cursus)
{
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
       StereometriaVector  p;

    si (!cursus->oppidum_valet || cursus->oculus_vetus)
    {
        redde FALSUM;
    }
    p = oppidum_loci_in_oppidum(&cursus->oppidum, stereometria_vector(
        c->x, c->y, c->z));
    redde p.x > -VICI_SEMI && p.x < VICI_SEMI && p.z > VICI_SUPRA
        && p.z < VICI_INFRA;
}

/* semel per quadrum, ante passum: valores tabulae communis mutati in
 * mores modulorum. Aura coacta metam statim tenet; quae iussu portus
 * lente fluit, ad metam novam pergit */
interior vacuum
_constitutionem_curare (
    Cursus* cursus)
{
    (vacuum)ambulator_constitutionem_applicare(&cursus->constitutio);
    si (cursus->dies_ex_tabula)
    {
        cursus->dies_secundae = (f32)cursus->constitutio.dies.secundae;
    }
    si (cursus->tempora_ex_tabula)
    {
        cursus->tempus_dies = (i32)cursus->constitutio.dies.tempori;
    }
    castra_mores_ponere(&cursus->castra.index,
        &cursus->constitutio.castra);
    stelae_mores_ponere(&cursus->stelae.index,
        &cursus->constitutio.stelae);
    cursus->ambulator.latus.lusor.mores  = cursus->constitutio.lusor;
    cursus->ambulator.latus.lusor.mores.oculus_vicorum =
        _in_vico(cursus);
    /* gigas vigilans: oculus leniter recedit */
    cursus->ambulator.latus.lusor.mores.oculi_distantia *= 1.0f
        + (cursus->constitutio.gigantes.recessus - 1.0f)
        * _recessus(cursus);
    si (cursus->undae_valet)
    {
        cursus->ambulator.latus.lusor.mores.oculi_distantia *=
            unda_lusor_recessus(&cursus->unda.lusor);
    }
    si (cursus->aliger_valet)
    {
        cursus->ambulator.latus.lusor.mores.oculi_distantia *=
            aliger_lusor_recessus(&cursus->aliger.lusor);
    }
    si (_telum_licet(cursus))
    {
        ambulator_visor_mores_oculi(&cursus->visor,
            &cursus->constitutio.visor,
            &cursus->ambulator.latus.lusor.mores);
    }
    cursus->ambulator.latus.iactor.mores =
        cursus->constitutio.tormentum;
    si (cursus->constitutio.oves_mutatae && cursus->oves)
    {
        GrexMores mores = _mores_ovium(cursus);

        grex_mores_ponere(cursus->oves, &mores);
        cursus->oves_mora = ZEPHYRUM;
    }
    si (cursus->constitutio.aura_mutata && cursus->aura_coacta)
    {
        si (cursus->aura_fluit)
        {
            aura_metam_ponere(&cursus->aura, cursus->aura.genus);
        }
        alioquin
        {
            aura_initiare_morum(&cursus->aura,
                &cursus->constitutio.aura, cursus->aura.genus);
        }
    }
}

/* aura in lucem quadri: sol et lux caeli obscurantur, caelum pictum
 * et nebula griseantur et aequantur, nebula densatur, discus et
 * stellae teguntur */
interior vacuum
_auram_in_lucem (
     constans Cursus* cursus,
    StatuaPictrixLux* lux)
{
    si (!cursus->aura_valet)
    {
        redde;
    }
    aura_in_lucem(&cursus->aura, &cursus->nubes, lux);
    si (cursus->nubes_coactae >= 0.0f)
    {
        lux->nubes = cursus->nubes_coactae;
    }
}

/* corpus personae; NIHIL si non posita est aut intus est */
interior constans MundusCorpus*
_corpus_foris (
    constans Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;

    redde !m->lusor.positum || mundus_latus_intus(m) ? NIHIL
        : &m->lusor.corpus;
}

/* genus pulveris sub persona: nix si scaena nivalis, aqua si pedes
 * sub aqua, aliter color soli proximus */
interior s32
_pulveris_genus (
    constans Cursus* cursus,
                f32  x,
                f32  y,
                f32  z)
{
    f32 rgb[III];

    si (   _in_terra(cursus)
        && y < cursus->aquae_altitudo - 0.05f)
    {
        redde PULVIS_AQUA;
    }
    si (_nix_adest(cursus))
    {
        redde PULVIS_NIX;
    }
    si (   !_in_terra(cursus)
        || !cursus->pulveris_regio_valet)
    {
        redde PULVIS_TERRA;
    }
    terrenum_color_soli(&cursus->pulveris_regio, x, z, rgb);
    redde pulvis_genus_proximum(rgb);
}

/* circuli post undam. Redde: pingendum */
interior b32
_circulos_curare (
    Cursus* cursus,
       s64  ms)
{
    AmbulatorCirculorumQuadrum q;
                           b32 fit;

    q.mores     = &cursus->constitutio.circuli;
    q.unda      = &cursus->unda.lusor;
    q.lusor     = &cursus->ambulator.latus.lusor;
    q.nota      = &cursus->possessiones.circuli;
    q.secundae  = (f32)ms / 1000.0f;
    fit         = ambulator_circulos_curare(&cursus->circuli, &q);
    si (cursus->circuli.circuli.nota_mutata)
    {
        _possessiones_condere(cursus);
    }
    redde fit;
}

/* unda terrae, post pugnam et ante mundum. Redde: pingendum */
interior b32
_undam_curare (
    Cursus* cursus,
       s64  ms)
{
      MundusLatusMontatio* m = &cursus->ambulator.latus;
    AmbulatorUndaeQuadrum  q;
                      b32  fit;

    si (!cursus->undae_valet)
    {
        redde FALSUM;
    }
    si (!_in_terra(cursus) || mundus_latus_intus(m))
    {
        unda_lusor_purgare(&cursus->unda.lusor, &m->lusor);
        si (circuli_undae_finire(&cursus->circuli.circuli,
            &cursus->possessiones.circuli))
        {
            _possessiones_condere(cursus);
        }
        ambulator_circulos_purgare(&cursus->circuli);
        redde FALSUM;
    }
    q.mores         = &cursus->constitutio.unda;
    q.pugnae_mores  = &cursus->constitutio.pugna;
    q.pugna         = cursus->pugna_valet ? &cursus->pugna : NIHIL;
    q.nivalis       = _nix_adest(cursus);
    q.secundae      = (f32)ms / 1000.0f;
    ambulator_undam_personae(&cursus->unda, m->persona,
        m->tituli_personae, m->generatio_statuarum);
    ambulator_circulos_ducere(&cursus->circuli, &cursus->unda.lusor,
        &m->lusor);
    fit  = ambulator_undam_curare(&cursus->unda, &m->lusor, &q);
    fit  = _circulos_curare(cursus, ms) || fit;
    si (!fit)
    {
        redde FALSUM;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

/* machina volans, post undam et ante mundum. Redde: pingendum */
interior b32
_aligerum_curare (
    Cursus* cursus,
       s64  ms)
{
    MundusLatusMontatio* m = &cursus->ambulator.latus;

    si (!cursus->aliger_valet)
    {
        redde FALSUM;
    }
    si (!_in_terra(cursus) || mundus_latus_intus(m))
    {
        ambulator_aligerum_purgare(&cursus->aliger, &m->lusor);
        redde FALSUM;
    }
    ambulator_aligerum_personae(&cursus->aliger, m->persona,
        m->tituli_personae, m->generatio_statuarum);
    si (   cursus->aliger_vocandus && m->lusor.positum
        && !cursus->saltus_pendet && !cursus->in_electione)
    {
        si (_aliger_licet(cursus))
        {
            ambulator_aligerum_evocare(&cursus->aliger, &m->lusor);
        }
        cursus->aliger_vocandus =
            !ambulator_aliger_tenet(&cursus->aliger);
    }
    si (!ambulator_aligerum_curare(&cursus->aliger, &m->lusor,
            &cursus->constitutio.aliger, (f32)ms / 1000.0f))
    {
        redde FALSUM;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

/* manus in muro, post machinam et ante mundum. Redde: pingendum */
interior b32
_scansionem_curare (
    Cursus* cursus,
       s64  ms)
{
    MundusLatusMontatio* m = &cursus->ambulator.latus;
                    b32  tenuit;
                    b32  actum;

    si (!cursus->scansio_valet)
    {
        redde FALSUM;
    }
    si (   !_in_terra(cursus) || mundus_latus_intus(m)
        || cursus->saltus_pendet
        || ambulator_pernox_tenet(&cursus->pernox)
        || m->iactor.tormentum.status != TORMENTUM_QUIES)
    {
        ambulator_scansionem_purgare(&cursus->scansio, &m->lusor);
        redde FALSUM;
    }
    ambulator_scansionem_personae(&cursus->scansio, m->persona,
        m->tituli_personae, m->generatio_statuarum);
    tenuit  = ambulator_scansio_tenet(&cursus->scansio);
    actum   = ambulator_scansionem_curare(&cursus->scansio, &m->lusor,
        (f32)ms / 1000.0f);
    si (   cursus->fictum.series
        && tenuit != ambulator_scansio_tenet(&cursus->scansio))
    {
        imprimere("scansio: %s %.2f %.2f %.2f quadro %lu\n", tenuit
            ? cursus->scansio.scansor.status == SCANSOR_STAT
            ? "stat" : "solvit" : "prehendit",
            (duplex)m->lusor.corpus.x, (duplex)m->lusor.corpus.y,
            (duplex)m->lusor.corpus.z,
            (insignatus longus)cursus->census.quadra);
    }
    si (!actum)
    {
        redde FALSUM;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

/* quoque quadro. VERUM si particulae vivunt (quadrum denuo
 * pingendum) */
interior b32
_pulverem_curare (
    Cursus* cursus,
       s64  ms)
{
      constans MundusCorpus* q;
               PulvisCorpus  corpus;
                        s32  genus = PULVIS_TERRA;

    si (!cursus->pulvis.particulae)
    {
        redde FALSUM;
    }
    q = _corpus_foris(cursus);
    si (q)
    {
        genus = _pulveris_genus(cursus, q->x, q->y, q->z);
        pulvis_corpus_mundi(q, &corpus);
        ambulator_undae_pulvis(&cursus->unda, &corpus, &genus);
    }
    redde pulvis_curare(&cursus->pulvis, q ? &corpus : NIHIL, genus,
        cursus->aquae_altitudo, cursus->ventus, ms);
}

/* solum sub folio cadente: tabula gressus, aut aqua; ubi neutrum
 * notum est folium per vitam suam cadit */
interior f32
_cadentium_solum (
    vacuum* datum,
       f32  x,
       f32  z)
{
    constans Cursus* cursus = (constans Cursus*)datum;
                f32  y;

    si (!_in_terra(cursus))
    {
        redde -1e9f;
    }
    si (mundus_solum_altitudo(
            terrenum_tesserae_solum(cursus->terra.tesserae), x, z, &y))
    {
        y += 0.1f;
        redde y > cursus->aquae_altitudo ? y : cursus->aquae_altitudo;
    }
    redde cursus->aquae_altitudo;
}

/* arbor latifolia in cella a persona @a, @b cellis distante, et genus
 * folii eius */
interior b32
_cadentium_arbor (
           vacuum* datum,
              s32  a,
              s32  b,
    CadentiaArbor* arbor)
{
            constans Cursus* cursus  = (constans Cursus*)datum;
      constans MundusCorpus* q       =
          &cursus->ambulator.latus.lusor.corpus;
     constans TerrenumRegio* regio   = &cursus->pulveris_regio;
                        s32  cx      = (s32)floor((f64)(q->x
                            / TERRENUM_CELLA));
                        s32 c_z     = (s32)floor((f64)(q->z
                            / TERRENUM_CELLA));
                 TerrenumRes  res;
    constans TerrenumSpecies* species;

    si (   !terrenum_res_cellae(regio, cx + a, c_z + b, &res)
        || res.genus != TERRENUM_RES_ARBOR)
    {
        redde FALSUM;
    }
    species = terrenum_species(regio, res.arbor);
    si (!species || !species->nuda_hieme)
    {
        redde FALSUM;
    }
    arbor->x      = res.x;
    arbor->z      = res.z;
    arbor->solum  = terrenum_altitudo(regio, res.x, res.z);
    arbor->scala  = res.scala;
    arbor->genus  = (s32)(CADENS_FOLIUM + species->folium);
    arbor->varia  = species->folium_varium;
    redde VERUM;
}

/* quoque quadro: quantum nunc cadat ex aura et tempore anni. VERUM si
 * particulae vivunt (quadrum denuo pingendum) */
interior b32
_cadentia_curare (
    Cursus* cursus,
       s64  ms)
{
     constans MundusCorpus* q;
            CadentiaStatus  status;

    si (!cursus->cadentia.particulae)
    {
        redde FALSUM;
    }
    memset(&status, ZEPHYRUM, magnitudo(status));
    status.ventus  = cursus->ventus;
    q              = _corpus_foris(cursus);
    si (q)
    {
        status.adest  = VERUM;
        status.x      = q->x;
        status.y      = q->y;
        status.z      = q->z;
        status.nix    = _nix_cadens(cursus);
        status.pluvia  = cursus->aura_valet
            ? aura_effectus(&cursus->aura).pluvia : 0.0f;
        status.folia   = _in_terra(cursus)
            && cursus->pulveris_regio_valet
            && cursus->tempus_anni == II;
    }
    redde cadentia_viva_curare(&cursus->cadentia,
        &cursus->constitutio.cadentia, &status, _cadentium_arbor,
        _cadentium_solum, cursus, ms);
}

/* Redde: numerus scriptarum */
interior i32
_cadentia_locare (
          Cursus* cursus,
    StatuaLocata* locatae,
             i32  capacitas)
{
    StatuaPictrixLux lux;
    StatuaPictrixLux sub_nubibus;

    si (!cursus->cadentia.particulae)
    {
        redde ZEPHYRUM;
    }
    lux = cursus->horologium ? diurnum_status(cursus->hora).lux
        : statua_pictrix_lux_ordinaria();
    sub_nubibus = lux;
    _auram_in_lucem(cursus, &sub_nubibus);
    redde cadentia_viva_locare(&cursus->cadentia,
        &cursus->constitutio.cadentia, cursus->ventus, &lux,
        &sub_nubibus, locatae, capacitas);
}

/* quoque quadro: greges circa personam, tempus promotum. VERUM si
 * animalia adsunt (quadrum denuo pingendum) */
interior b32
_oves_curare (
    Cursus* cursus,
       s64  ms)
{
    constans MundusLatusMontatio* m        = &cursus->ambulator.latus;
                             i32  numerus  = ZEPHYRUM;

    si (!cursus->oves || !_in_terra(cursus))
    {
        redde FALSUM;
    }
    cursus->oves_mora -= ms;
    si (cursus->oves_mora <= ZEPHYRUM)
    {
        (vacuum)grex_curare(cursus->oves, m->lusor.corpus.x,
            m->lusor.corpus.z,
            OVIUM_RADIUS, _locus_ovibus_aptus, cursus);
        cursus->oves_mora = M;
    }
    grex_gradus(cursus->oves,
        terrenum_tesserae_solum(cursus->terra.tesserae),
        (f32)ms / 1000.0f, VERUM, m->lusor.corpus.x, m->lusor.corpus.z,
        cursus->horologium ? cursus->hora : -1.0f);
    (vacuum)grex_animalia(cursus->oves, &numerus);
    redde numerus > ZEPHYRUM;
}

/* oves visae ut locatae. Redde: numerus scriptarum */
interior i32
_oves_locare (
          Cursus* cursus,
    StatuaLocata* locatae,
             i32  capacitas)
{
    constans GrexAnimal* a;
                    i32  numerus  = ZEPHYRUM;
                    i32  n        = ZEPHYRUM;
                    i32  k;
                    f32  scala;

    si (!cursus->oves)
    {
        redde ZEPHYRUM;
    }
    a      = grex_animalia(cursus->oves, &numerus);
    scala  = cursus->ovis_forma.scala * OVIS_SCALA;
    per (k = ZEPHYRUM; k < numerus && n < capacitas; k++)
    {
        StereometriaMatrix* matrices;
     StereometriaQuaternio  rotatio;
                       f32  dimidium;

        si (a[k].status == GREX_LATET)
        {
            perge;
        }
        matrices = cursus->ovis_matrices + (memoriae_index)n
            * ((memoriae_index)cursus->ovis->nodorum + I);
        /* quaeque ovis in cyclo suo alibi est */
        statua_positura(cursus->ovis,
            cursus->ovis_cycli[a[k].status],
            a[k].tempus + (f32)(a[k].index * VII + a[k].grex * III)
                * 0.37f, matrices);
        dimidium             = a[k].gyrus * STEREOMETRIA_PI / 360.0f;
        rotatio.x            = 0.0f;
        rotatio.y            = (f32)sin((f64)dimidium);
        rotatio.z            = 0.0f;
        rotatio.w            = (f32)cos((f64)dimidium);
        locatae[n].statua    = cursus->ovis;
        locatae[n].matrices  = matrices;
        locatae[n].sphaerae  = NIHIL;
        locatae[n].locatio   = stereometria_multiplicare(
            stereometria_ex_trs(
                stereometria_vector(a[k].x, a[k].y, a[k].z), rotatio,
                stereometria_vector(scala, scala, scala)),
            stereometria_translatio(stereometria_vector(
                -cursus->ovis_forma.medium_x, -cursus->ovis_forma.imum,
                -cursus->ovis_forma.medium_z)));
        n++;
    }
    cursus->oves_pictae = n;
    si (n > cursus->oves_maximae)
    {
        cursus->oves_maximae = n;
    }
    redde n;
}

/* linea imaginis (ordo y, aut columna x si columna) fere tota alba:
 * margo chartae, non pictura */
interior b32
_limen_linea_alba (
    constans Imago* imago,
               i32  index,
               b32  columna)
{
    i32 n      = columna ? imago->altitudo : imago->latitudo;
    i32 albae  = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        constans i8* p = imago->pixela + ((memoriae_index)(columna
            ? k : index) * imago->latitudo + (columna ? index : k))
            * IV;

        si (p[ZEPHYRUM] >= 240 && p[I] >= 240 && p[II] >= 240)
        {
            albae++;
        }
    }
    redde albae * XX >= n * XIX;
}

/* LIMEN: pictura dum mundus paratur (pro fenestra nigra). Plagula
 * (-limen) in medio secatur ut formam tabulae habeat, ad tabulam
 * scalatur, deinde Atkinson in XVI colores domus tremulatur et
 * statim monstratur. Pixela propria tenet: tabulam ludi non tangit.
 * Sine plagula aut lectione fracta nihil fit */
interior vacuum
_limen_parare (
               Cursus* cursus,
             Fenestra* fenestra,
    constans Optiones* optiones)
{
    constans TabulaPixelorum* t = cursus->tabula;
                     Piscina* p;
                ImagoFructus  lecta;
                       Imago  aptata;
            DitheringFructus  tremula;
                         b32  activi[XVI];
                         i32* pixela;
                       Imago  monstrata;
                         i32  latitudo;
                         i32  altitudo;
                         i32  partis_latitudo;
                         i32  partis_altitudo;
                         i32  margo_x;
                         i32  margo_y;
                         i32  sinistra;
                         i32  dextra;
                         i32  supra;
                         i32  infra;
                       Imago  secta;
                         i32  x;
                         i32  y;
                         i32  k;

    si (   !t || !fenestra || !optiones->via_liminis
        || t->latitudo < I || t->altitudo < I
        || !filum_existit(optiones->via_liminis))
    {
        redde;
    }
    p = piscina_generare_dynamicum("limen", 16U * 1024U * 1024U);
    si (!p)
    {
        redde;
    }
    lecta = imago_caricare_ex_file(optiones->via_liminis, p);
    si (   !lecta.successus || !lecta.imago.pixela
        || lecta.imago.latitudo < I || lecta.imago.altitudo < I)
    {
        fprintf(stderr, "ambulator: limen legi non potest: %s\n",
            optiones->via_liminis);
        piscina_destruere(p);
        redde;
    }
    /* margo albus chartae (si quis) tollitur, ad decimam partem
     * cuiusque lateris */
    sinistra  = ZEPHYRUM;
    dextra    = ZEPHYRUM;
    supra     = ZEPHYRUM;
    infra     = ZEPHYRUM;
    dum (   sinistra < lecta.imago.latitudo / X
         && _limen_linea_alba(&lecta.imago, sinistra, VERUM))
    {
        sinistra++;
    }
    dum (   dextra < lecta.imago.latitudo / X
         && _limen_linea_alba(&lecta.imago,
                lecta.imago.latitudo - I - dextra, VERUM))
    {
        dextra++;
    }
    dum (   supra < lecta.imago.altitudo / X
         && _limen_linea_alba(&lecta.imago, supra, FALSUM))
    {
        supra++;
    }
    dum (   infra < lecta.imago.altitudo / X
         && _limen_linea_alba(&lecta.imago,
                lecta.imago.altitudo - I - infra, FALSUM))
    {
        infra++;
    }
    latitudo = lecta.imago.latitudo - sinistra - dextra;
    altitudo = lecta.imago.altitudo - supra - infra;
    /* pars media formae tabulae: tota tabula impletur, quod superest
     * supra et infra (aut a lateribus) aequaliter secatur */
    si ((f64)latitudo * (f64)t->altitudo
        > (f64)altitudo * (f64)t->latitudo)
    {
        partis_altitudo  = altitudo;
        partis_latitudo  = (i32)((f64)altitudo * (f64)t->latitudo
            / (f64)t->altitudo);
    }
    alioquin
    {
        partis_latitudo  = latitudo;
        partis_altitudo  = (i32)((f64)latitudo * (f64)t->altitudo
            / (f64)t->latitudo);
    }
    si (partis_latitudo < I)
    {
        partis_latitudo = I;
    }
    si (partis_altitudo < I)
    {
        partis_altitudo = I;
    }
    /* pars sine scalatione extrahitur, deinde ad tabulam EXACTAM
     * scalatur (extrahere_et_scalare pixelo brevior reddere solet) */
    secta = imago_extrahere_et_scalare(&lecta.imago,
        sinistra + (latitudo - partis_latitudo) / II,
        supra + (altitudo - partis_altitudo) / II,
        partis_latitudo, partis_altitudo, partis_latitudo,
        partis_altitudo, IMAGO_SCALA_PROXIMUS, p);
    memset(&aptata, ZEPHYRUM, magnitudo(aptata));
    si (secta.pixela && secta.latitudo >= I && secta.altitudo >= I)
    {
        aptata = imago_scalare(&secta, t->latitudo, t->altitudo,
            secta.latitudo >= t->latitudo ? IMAGO_SCALA_AREA
            : IMAGO_SCALA_BILINEARIS, p);
    }
    si (   !aptata.pixela || aptata.latitudo < I || aptata.altitudo < I
        || aptata.latitudo > t->latitudo
        || aptata.altitudo > t->altitudo)
    {
        piscina_destruere(p);
        redde;
    }
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        activi[k] = VERUM;
    }
    tremula = dithering_atkinson_colorum(aptata.pixela,
        aptata.latitudo, aptata.altitudo, activi, p);
    pixela = (i32*)piscina_allocare(cursus->piscina,
        (memoriae_index)t->latitudo * t->altitudo * magnitudo(i32));
    monstrata.latitudo = t->latitudo;
    monstrata.altitudo = t->altitudo;
    monstrata.pixela    = (i8*)piscina_allocare(p,
        (memoriae_index)t->latitudo * t->altitudo * IV);
    si (   !tremula.successus || !tremula.indices || !pixela
        || !monstrata.pixela)
    {
        piscina_destruere(p);
        redde;
    }
    /* scalatio una pixelo brevior esse potest: margo niger */
    margo_x = (t->latitudo - aptata.latitudo) / II;
    margo_y = (t->altitudo - aptata.altitudo) / II;
    per (y = ZEPHYRUM; y < t->altitudo; y++)
    {
        per (x = ZEPHYRUM; x < t->latitudo; x++)
        {
            i32 index = ZEPHYRUM;

            si (   x >= margo_x && x < margo_x + aptata.latitudo
                && y >= margo_y && y < margo_y + aptata.altitudo)
            {
                index = tremula.indices[(memoriae_index)(y - margo_y)
                    * aptata.latitudo + (x - margo_x)] & 0xFU;
            }
            pixela[(memoriae_index)y * t->latitudo + x]
                = color_ad_pixelum(color_ex_rgb(
                    AQUINAS_PALETTE[index][ZEPHYRUM],
                    AQUINAS_PALETTE[index][I],
                    AQUINAS_PALETTE[index][II]));
            per (k = ZEPHYRUM; k < IV; k++)
            {
                monstrata.pixela[((memoriae_index)y * t->latitudo
                    + x) * IV + k] = k < III
                    ? AQUINAS_PALETTE[index][k] : (i8)0xFF;
            }
        }
    }
    si (   optiones->via_liminis_imaginis
        && !imago_png_scribere(&monstrata,
               optiones->via_liminis_imaginis, p).successus)
    {
        fprintf(stderr, "ambulator: limen scribi non potest: %s\n",
            optiones->via_liminis_imaginis);
    }
    piscina_destruere(p);
    cursus->limen_tabula         = *t;
    cursus->limen_tabula.pixela  = pixela;
    cursus->limen_fenestra       = fenestra;
    fenestra_praesentare_pixela(fenestra, &cursus->limen_tabula);
}

/* inter gradus parationis: eventa fenestrae leguntur (ne systema
 * fenestram "non respondentem" habeat) et limen iterum monstratur */
interior vacuum
_limen_spirare (
    Cursus* cursus)
{
    si (!cursus->limen_fenestra)
    {
        redde;
    }
    fenestra_perscrutari_eventus(cursus->limen_fenestra);
    fenestra_praesentare_pixela(cursus->limen_fenestra,
        &cursus->limen_tabula);
}

/* statua situs deletur: res eius in machina solvuntur */
interior vacuum
_situs_statua_dimissa (
             vacuum* ctx,
    constans Statua* statua)
{
    Cursus* cursus = (Cursus*)ctx;

    si (cursus->pro.sp)
    {
        statua_pictrix_dimittere(cursus->pro.sp, statua);
    }
}

/* pinnae et iuga schisti: loca ex insula, formae in operariis */
interior vacuum
_schisti_parare (
           Cursus* cursus,
    TerrenumRegio* regio)
{
                 s64  ante = fenestra_tempus_ms();

    si (ambulator_schisti_incipere(&cursus->schisti, cursus->piscina,
            cursus->orbis->loca, cursus->orbis->locorum,
            cursus->orbis->cataractae, regio,
            cursus->petrae.directio,
            cursus->petrae.inclinatio,
            (f32)_radium_tuberis(cursus, cursus->picturae_radius,
                PICTURA_TUBERIS_RADIUS) * TERRENUM_TESSERAE_LATUS
                + TERRENUM_TESSERAE_LATUS,
            II, _situs_statua_dimissa, cursus))
    {
        ambulator_schisti_regioni_dare(&cursus->schisti, regio);
    }
    imprimere("insula: formae schisti: %u ex %d locis, %ld ms\n",
        (insignatus integer)cursus->schisti.locorum,
        cursus->orbis->locorum,
        (longus)(fenestra_tempus_ms() - ante));
}

/* tholi graniti: ut supra; operarius suus unus, ne solum propinquum
 * moretur */
interior vacuum
_graniti_parare (
           Cursus* cursus,
    TerrenumRegio* regio)
{
    s64 ante = fenestra_tempus_ms();

    si (ambulator_graniti_incipere(&cursus->graniti, cursus->piscina,
            cursus->orbis->loca, cursus->orbis->locorum, regio,
            (f32)_radium_tuberis(cursus, cursus->picturae_radius,
                PICTURA_TUBERIS_RADIUS) * TERRENUM_TESSERAE_LATUS
                + TERRENUM_TESSERAE_LATUS,
            I, _situs_statua_dimissa, cursus))
    {
        ambulator_graniti_regioni_dare(&cursus->graniti,
            cursus->schisti.valet ? &cursus->schisti : NIHIL, regio);
    }
    imprimere("insula: formae graniti: %u ex %d locis, %ld ms\n",
        (insignatus integer)cursus->graniti.formae.locorum,
        cursus->orbis->locorum,
        (longus)(fenestra_tempus_ms() - ante));
}

/* schistus et granitum */
interior vacuum
_formas_notare (
                      Cursus* cursus,
          constans character* saxum,
    constans AmbulatorSchisti* s)
{
    character linea[CCLVI];

    si (!s->valet)
    {
        redde;
    }
    sprintf(linea, "formae %s: prope %u (omissae %u), procul"
        " %u ex %u, pendentes %u, triangula procul %u", saxum,
        (insignatus integer)s->numerus, (insignatus integer)s->omissae,
        (insignatus integer)s->procul_numerus,
        (insignatus integer)s->locorum,
        (insignatus integer)s->procul_pendentes,
        (insignatus integer)s->procul_triangula);
    _notare(cursus, linea);
    imprimere("ambulator: %s\n", linea);
}

interior vacuum
_formas_procul_addere (
                      Cursus* cursus,
    constans AmbulatorSchisti* s)
{
             i32  liberae;
    StatuaLocata* locus = statua_locatae_spatium(cursus->pro.index,
        s->locorum, &liberae);

    (vacuum)statua_locatae_capere(cursus->pro.index,
        ambulator_schisti_procul_locare(s, locus, liberae));
}

/* VERUM: copia formarum mutata est */
interior b32
_schisti_curare (
    Cursus* cursus,
       f32  x,
       f32  z)
{
    TerrenumTesseraeNumeri n;
                       b32 quieta;
                       b32 mutata;

    si (   !cursus->schisti.valet && !cursus->graniti.formae.valet
        && !cursus->graniti.strues.valet)
    {
        redde FALSUM;
    }
    terrenum_tesserae_numeri(cursus->terra.tesserae, &n);
    quieta = n.pendentes == ZEPHYRUM && n.soli_pendentes == ZEPHYRUM
        && n.graminis_pendentes == ZEPHYRUM && n.relicta == ZEPHYRUM;
    mutata = ambulator_schisti_curare(&cursus->schisti, x, z, quieta);
    mutata = ambulator_schisti_curare(&cursus->graniti.formae, x, z,
        quieta) || mutata;
    redde ambulator_schisti_curare(&cursus->graniti.strues, x, z,
        quieta) || mutata;
}

/* castellum iussum AUT situs terrae infinitae, ante copias regionis
 * (tesserae, oves, sonus) */
interior vacuum
_castella_parare (
               Cursus* cursus,
    constans Optiones* optiones,
        TerrenumRegio* regio)
{
    AmbulatorCastella* c = &cursus->castella;

    /* fila operibus situum: una; passus fixus nulla - opus in
     * mittendo ipso perficitur (opifices.h R7), ergo semper eodem
     * quadro adest */
    ambulator_castella_initiare(c, cursus->piscina,
        &cursus->arboretum,
        cursus->tempus.passus.activus ? ZEPHYRUM : I,
        _situs_statua_dimissa, cursus);
    si (optiones->castellum < ZEPHYRUM && !optiones->castella)
    {
        redde;
    }
    si (optiones->castelli_textura)
    {
        b32 petra = _rupis_tegulam_generare(cursus);

        (vacuum)ambulator_castella_tegulas_generare(c,
            petra ? &cursus->rupis_tabulae.color : NIHIL,
            cursus->rupis_tegula,
            optiones->castellum < ZEPHYRUM ? (i32)optiones->terrenum
                : (i32)optiones->castellum);
    }
    si (optiones->castellum < ZEPHYRUM)
    {
        ambulator_castella_situs_parare(c, regio,
            (f32)optiones->initium_x, (f32)optiones->initium_z);
    }
    alioquin
    {
        AmbulatorCastellumPraecepta p;

        p.semen      = (i32)optiones->castellum;
        p.genus      = (s32)optiones->castelli_genus;
        p.aetas      = (s32)optiones->castelli_aetas;
        p.lapis      = (s32)optiones->castelli_lapis;
        p.distantia  = (s32)optiones->castelli_distantia;
        p.initium_x  = (f32)optiones->initium_x;
        p.initium_z  = (f32)optiones->initium_z;
        (vacuum)ambulator_castella_unum_ponere(c, &p, regio);
    }
}

/* cellae et muri prope focum et personam. OMNIS regio quae formas
 * castellorum tenet hic sequi debet (oves; sonus; limaces, castra,
 * corvi, antra, machina volans): quae omittitur castella deleta
 * monstrat */
interior vacuum
_castella_curare (
    Cursus* cursus,
       f32  x,
       f32  z,
       f32  alter_x,
       f32  alter_z)
{
    TerrenumRegio* regiones[III];
              s64  ante = fenestra_tempus_ms();

    regiones[ZEPHYRUM]  = &cursus->regio_ovium;
    regiones[I]         = &cursus->sonus_terrae.regio;
    regiones[II]        = &cursus->regio_limacum;
    si (ambulator_castella_cellas_curare(&cursus->castella,
        cursus->tempus_anni, x, z, alter_x, alter_z, regiones, III))
    {
        /* solum sub castello novo aliud est */
        lampyrides_oblivisci(&cursus->lampyrides.lampyrides);
        imprimere("ambulator: castella: situs mutati (%ld ms)\n",
            (longus)(fenestra_tempus_ms() - ante));
        ambulator_castella_nuntiare(&cursus->castella);
    }
    ante = fenestra_tempus_ms();
    si (ambulator_castella_muros_curare(&cursus->castella,
        cursus->tempus_anni, x, z, alter_x, alter_z))
    {
        imprimere("ambulator: castella: muri accepti (%ld ms)\n",
            (longus)(fenestra_tempus_ms() - ante));
    }
}

/* distantia qua caligo horizontis LXIII centesimas tollit */
#define HORIZONTIS_CALIGO    6000.0f
/* libra infra omnem scaenam: planum aquae non videtur */
#define AQUA_NULLA           (-4000.0f)

/* lapsus fluminum aspergini fontes dare; cum processu vivunt ut
 * insula */
interior vacuum
_lapsus_parare (
    Cursus* cursus)
{
            i32 numerus = orbis_lapsus_legere(cursus->orbis->flumina,
                NIHIL, ZEPHYRUM);
    OrbisLapsus* lapsus;
    AspergoFons* fontes;
            i32  k;

    si (!cursus->aspergo.particulae || numerus == ZEPHYRUM)
    {
        redde;
    }
    lapsus = (OrbisLapsus*)piscina_conari_allocare(cursus->piscina,
        (memoriae_index)numerus * magnitudo(OrbisLapsus));
    fontes = (AspergoFons*)piscina_conari_allocare(cursus->piscina,
        (memoriae_index)numerus * magnitudo(AspergoFons));
    si (!lapsus || !fontes)
    {
        redde;
    }
    (vacuum)orbis_lapsus_legere(cursus->orbis->flumina, lapsus,
        numerus);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        fontes[k].x          = lapsus[k].x;
        fontes[k].y          = lapsus[k].y;
        fontes[k].z          = lapsus[k].z;
        fontes[k].fluxus_x   = lapsus[k].fluxus_x;
        fontes[k].fluxus_z   = lapsus[k].fluxus_z;
        fontes[k].latitudo   = lapsus[k].latitudo;
        fontes[k].altitudo   = lapsus[k].altitudo;
        fontes[k].proiectum  = lapsus[k].proiectum;
        fontes[k].raritas    = 0.0f;
    }
    cursus->terrae_fontes   = fontes;
    cursus->terrae_fontium  = numerus;
    aspergo_fontes_ponere(&cursus->aspergo, fontes, numerus);
}

/* taenias fluminum (orbis_taenia.h) semel pictrici dare. Piscina
 * numerorum tantum hic vivit. Deest: flumina sine aqua picta sunt */
interior vacuum
_flumina_parare (
                   Cursus* cursus,
    constans OrbisFlumina* flumina)
{
         Piscina* p = piscina_generare_dynamicum("ambulator_flumina",
             (memoriae_index)IV * MXXIV * MXXIV);
    OrbisTaeniae* t = p ? orbis_taenias_facere(p,
        flumina) : NIHIL;

    si (t && t->indicum > ZEPHYRUM)
    {
        cursus->fluminum_vertices = pictrix_copiam_creare(
            cursus->pro.pictrix, "flumina: vertices",
            PICTRIX_COPIA_VERTICUM, t->vertices,
            t->verticum * STATUA_PICTRIX_FLUMINUM_GRESSUS, FALSUM);
        cursus->fluminum_indices = pictrix_copiam_creare(
            cursus->pro.pictrix, "flumina: indices",
            PICTRIX_COPIA_INDICUM, t->indices,
            t->indicum * (i32)magnitudo(i32), FALSUM);
        cursus->fluminum_indicum = t->indicum;
        si (cursus->orbis)
        {
            _lapsus_parare(cursus);
        }
        printf("orbis: flumina %d, triangula aquae %u\n",
            flumina->cursuum, t->indicum / III);
    }
    si (p)
    {
        piscina_destruere(p);
    }
}

/* rivos ex fontibus loci tofi (terrenum_tofi_loca.h) taeniis pingere;
 * locus sine rivis nihil mutat */
interior vacuum
_rivos_tofi_ponere (
              Cursus* cursus,
    StatuaPictrixLux* lux)
{
    TerrenumTofiFons     fontes[TERRENUM_TOFI_RIVI_PUNCTA];
    OrbisFluminisPunctum puncta[TERRENUM_TOFI_RIVI
        * TERRENUM_TOFI_RIVI_PUNCTA];
    OrbisCursus          rivi[TERRENUM_TOFI_RIVI];
    OrbisFlumina         flumina;
    i32                  r;
    i32                  k;

    si (!cursus->fluminum_vertices.ansa)
    {
        memset(&flumina, ZEPHYRUM, magnitudo(flumina));
        flumina.puncta  = puncta;
        flumina.cursus  = rivi;
        per (r = ZEPHYRUM; r < TERRENUM_TOFI_RIVI; r++)
        {
                     i32  numerus = terrenum_tofi_loci_rivus(
                         &cursus->locus_tofi, r, fontes);
             OrbisCursus* c       = &rivi[flumina.cursuum];

            si (numerus < II)
            {
                perge;
            }
            c->primum     = flumina.punctorum;
            c->numerus    = (s32)numerus;
            c->origo      = ORBIS_FINIS_CAPUT;
            c->finis      = ORBIS_FINIS_LACUS;
            c->in_cursum  = -I;
            per (k = ZEPHYRUM; k < numerus; k++)
            {
                OrbisFluminisPunctum* p
                    = &puncta[flumina.punctorum++];

                p->x         = (s32)(fontes[k].x
                    * (f32)ORBIS_FLUMINIS_UNITAS);
                p->z         = (s32)(fontes[k].z
                    * (f32)ORBIS_FLUMINIS_UNITAS);
                p->libra     = (s32)(fontes[k].libra
                    * (f32)FIXUS_UNUM);
                p->latitudo  = (s32)(fontes[k].latitudo
                    * (f32)FIXUS_UNUM);
                p->lapsus    = ZEPHYRUM;
            }
            flumina.cursuum++;
        }
        si (flumina.cursuum < I)
        {
            redde;
        }
        _flumina_parare(cursus, &flumina);
    }
    lux->fluminum_vertices  = cursus->fluminum_vertices;
    lux->fluminum_indices   = cursus->fluminum_indices;
    lux->fluminum_indicum   = cursus->fluminum_indicum;
}

/* aquam scaenae probationis solvere; fontes terrae redeunt */
interior vacuum
_scaenae_aquam_solvere (
    Cursus* cursus)
{
    si (cursus->scaenae_numerus == ZEPHYRUM)
    {
        redde;
    }
    aspergo_fontes_ponere(&cursus->aspergo, cursus->terrae_fontes,
        cursus->terrae_fontium);
    si (cursus->scaenae_vertices.ansa && cursus->pro.pictrix)
    {
        pictrix_copiam_solvere(cursus->pro.pictrix,
            cursus->scaenae_vertices);
        pictrix_copiam_solvere(cursus->pro.pictrix,
            cursus->scaenae_indices);
    }
    si (cursus->scaenae_aqua)
    {
        piscina_destruere(cursus->scaenae_aqua);
    }
    cursus->scaenae_vertices.ansa  = ZEPHYRUM;
    cursus->scaenae_indices.ansa   = ZEPHYRUM;
    cursus->scaenae_indicum        = ZEPHYRUM;
    cursus->scaenae_numerus        = ZEPHYRUM;
    cursus->scaenae_aqua           = NIHIL;
}

/* scaena nova: aqua rerum eius (lapsus genitus) in copias fluminum,
 * lapsus in fontes aspersionis */
interior vacuum
_scaenae_aquam_parare (
    Cursus* cursus)
{
    StatuaLocata* locatae;
             i32  numerus;
  StatuaFluentum* f = NIHIL;

    si (cursus->scaenae_numerus == cursus->officina.scaenarum)
    {
        redde;
    }
    _scaenae_aquam_solvere(cursus);
    cursus->scaenae_numerus  = cursus->officina.scaenarum;
    cursus->scaenae_aqua     = piscina_generare_dynamicum(
        "ambulator_scaenae_aqua", (memoriae_index)MXXIV * MXXIV);
    locatae = cursus->scaenae_aqua ? (StatuaLocata*)piscina_allocare(
        cursus->scaenae_aqua, (GENITOR_SCAENA_RES_MAXIMAE + I)
        * magnitudo(StatuaLocata)) : NIHIL;
    si (!locatae)
    {
        redde;
    }
    numerus = genitor_scaena_locatas(cursus->officina.scaena, locatae,
        GENITOR_SCAENA_RES_MAXIMAE + I);
    f = statua_fluentum_legere(cursus->scaenae_aqua, locatae, numerus);
    si (!f || f->indicum == ZEPHYRUM || !cursus->pro.pictrix)
    {
        redde;
    }
    cursus->scaenae_vertices = pictrix_copiam_creare(
        cursus->pro.pictrix, "scaena: aquae vertices",
        PICTRIX_COPIA_VERTICUM, f->vertices, f->verticum
            * STATUA_PICTRIX_FLUMINUM_GRESSUS, FALSUM);
    cursus->scaenae_indices = pictrix_copiam_creare(
        cursus->pro.pictrix, "scaena: aquae indices",
        PICTRIX_COPIA_INDICUM, f->indices, f->indicum
            * (i32)magnitudo(i32), FALSUM);
    cursus->scaenae_indicum = f->indicum;
    si (cursus->aspergo.particulae)
    {
        aspergo_fontes_ponere(&cursus->aspergo, f->fontes, f->fontium);
    }
    imprimere("ambulator: aqua scaenae: triangula %u, lapsus %u\n",
        (insignatus integer)(f->indicum / III),
        (insignatus integer)f->fontium);
}

/* libram aquae loci personae ponere (gressus, pulvis) et pictori
 * tabulam librarum dare; textura prima vocatione fit. Sine orbe
 * nihil mutat */
interior vacuum
_aquam_loci_ponere (
              Cursus* cursus,
    StatuaPictrixLux* lux)
{
    constans OrbisLibra* l = cursus->orbis_libra;
            MundusSolum* solum;

    si (!l)
    {
        si (   cursus->locus_tofi_valet && cursus->pro.pictrix
            && cursus->locus_tofi.genus == TERRENUM_TOFI_MONS)
        {
            _rivos_tofi_ponere(cursus, lux);
        }
        redde;
    }
    cursus->aquae_altitudo = orbis_terrenum_aqua_in(cursus->orbis,
        cursus->ambulator.latus.lusor.corpus.x,
        cursus->ambulator.latus.lusor.corpus.z);
    solum = terrenum_tesserae_solum(cursus->terra.tesserae);
    si (solum)
    {
        solum->aquae_altitudo = cursus->aquae_altitudo;
    }
    si (!cursus->aquae_librae.ansa && cursus->pro.pictrix)
    {
        Piscina* p = piscina_generare_dynamicum("ambulator_librae",
            (memoriae_index)l->latus * (memoriae_index)l->latus
            * magnitudo(i32) + MXXIV);
            i32* pixela = p ? (i32*)piscina_allocare(p,
                (memoriae_index)l->latus * (memoriae_index)l->latus
                * magnitudo(i32)) : NIHIL;
            s32 k;

        si (pixela)
        {
            per (k = ZEPHYRUM; k < l->latus * l->latus; k++)
            {
                pixela[k] = statua_pictrix_libram_scribere(
                    (f32)l->aqua[k] / (f32)FIXUS_UNUM,
                    l->stagnum[k] != ZEPHYRUM);
            }
            cursus->aquae_librae = pictrix_texturam_creare(
                cursus->pro.pictrix, "librae aquae", (i32)l->latus,
                (i32)l->latus, PICTRIX_TEXTURA_RGBA8, FALSUM, pixela);
        }
        si (p)
        {
            piscina_destruere(p);
        }
    }
    si (!cursus->fluminum_vertices.ansa && cursus->pro.pictrix)
    {
        _flumina_parare(cursus, cursus->orbis->flumina);
    }
    lux->fluminum_vertices  = cursus->fluminum_vertices;
    lux->fluminum_indices   = cursus->fluminum_indices;
    lux->fluminum_indicum   = cursus->fluminum_indicum;
    lux->vapores            = cursus->vapores;
    lux->vaporum            = aspergo_vapores(&cursus->aspergo,
        cursus->vapores, ASPERGO_MAXIMA);
    lux->aquae_altitudo     = cursus->aquae_maris;
    si (cursus->aquae_librae.ansa)
    {
        lux->aquae_librae       = cursus->aquae_librae;
        lux->aquae_tabula[0]    = (f32)l->x0 * (f32)ORBIS_CELLA;
        lux->aquae_tabula[I]    = (f32)l->z0 * (f32)ORBIS_CELLA;
        lux->aquae_tabula[II]   = (f32)ORBIS_CELLA;
        lux->aquae_tabula[III]  = (f32)l->latus;
    }
}

/* texturam librarum solvere; libra ipsa cum piscina orbis manet */
interior vacuum
_libras_solvere (
    Cursus* cursus)
{
    _scaenae_aquam_solvere(cursus);
    si (cursus->aquae_librae.ansa && cursus->pro.pictrix)
    {
        pictrix_texturam_solvere(cursus->pro.pictrix,
            cursus->aquae_librae);
    }
    cursus->aquae_librae.ansa  = ZEPHYRUM;
    si (cursus->fluminum_vertices.ansa && cursus->pro.pictrix)
    {
        pictrix_copiam_solvere(cursus->pro.pictrix,
            cursus->fluminum_vertices);
        pictrix_copiam_solvere(cursus->pro.pictrix,
            cursus->fluminum_indices);
    }
    cursus->fluminum_vertices.ansa  = ZEPHYRUM;
    cursus->fluminum_indices.ansa   = ZEPHYRUM;
    cursus->fluminum_indicum        = ZEPHYRUM;
    cursus->orbis                   = NIHIL;
    cursus->orbis_libra             = NIHIL;
    cursus->terrae_fontes           = NIHIL;
    cursus->terrae_fontium          = ZEPHYRUM;
    aspergo_fontes_ponere(&cursus->aspergo, NIHIL, ZEPHYRUM);
}

/* insulam orbis computare et regioni fundamentum dare. Piscina
 * insulae cum processu vivit (regio in operarios transcribitur et
 * datum legit dum ludus currit). */
interior b32
_orbem_parare (
               Cursus* cursus,
    constans Optiones* optiones,
        TerrenumRegio* regio)
{
         OrbisTerrenum* o;
           OrbisMundus  mundus = orbis_mundus(optiones->terrenum);
               Piscina* piscina;
    constans character* vitium  = NIHIL;
                   s32  latus   = (s32)optiones->orbis;
                   s32  p;

    mundus.formula.insulae_latus = latus;
    piscina = piscina_generare_dynamicum("ambulator_orbis",
        (memoriae_index)64 * MXXIV * MXXIV);
    si (!piscina)
    {
        redde FALSUM;
    }
    /* insula ex saxis: mare circa eam quoque computatur */
    o = optiones->insula > ZEPHYRUM
        ? orbis_terrenum_insulam_parare(piscina, &mundus, latus
              + latus / XVI * II, regio, &vitium)
        : orbis_terrenum_parare(piscina, &mundus, latus, regio, &vitium);
    si (!o)
    {
        fprintf(stderr, "ambulator: %s\n", vitium);
        redde FALSUM;
    }
    /* ubi quaeque plaga latissima sit (ad eundum: -initium-x X
     * -initium-z Z) */
    per (p = ZEPHYRUM; p < ORBIS_PLAGAE_NUMERUS; p++)
    {
        f32 x        = 0.0f;
        f32 z        = 0.0f;
        s32 numerus  = orbis_terrenum_plagam_quaerere(o, p, &x, &z);

        si (numerus > ZEPHYRUM)
        {
            printf("orbis: plaga %s latissima: %.0f %.0f"
                " (%d ex 49)\n", orbis_plagae_titulus(p), (f64)x,
                (f64)z, numerus);
        }
    }
    cursus->orbis_libra  = o->libra;
    cursus->orbis        = o;
    cursus->aquae_maris  = 0.0f;
    printf("orbis: insula %d cellarum, lacus %d, initium %.1f"
        " unitates supra mare\n", latus, o->aqua->lacuum,
        (f64)orbis_aquae_solum_in(o->aqua, (f32)optiones->initium_x,
        (f32)optiones->initium_z));
    redde VERUM;
}

interior vacuum
_superiora_pingere (
    vacuum* contextus,
    vacuum* mandata,
       s32  x,
       s32  y,
       s32  latitudo,
       s32  altitudo);

/* domus quae nunc pinguntur numerari possint (-_domus_numerare) */
interior vacuum
_oppidum_observare (
    Cursus* cursus)
{
       StatuaLocata  picturae[AMBULATOR_OPPIDUM_PARTES];
    constans Statua* gressus[AMBULATOR_OPPIDUM_PARTES];
                i32  n;
                i32  k;

    si (!cursus->pro.sp || !cursus->oppidi_onus.locus)
    {
        redde;
    }
    statua_pictrix_neglegere(cursus->pro.sp,
        cursus->oppidi_onus.longinqua.statua);
    n = ambulator_oppidum_opera(&cursus->oppidi_onus, picturae, gressus,
        AMBULATOR_OPPIDUM_PARTES);
    per (k = ZEPHYRUM; k < n; k++)
    {
        statua_pictrix_neglegere(cursus->pro.sp, picturae[k].statua);
        (vacuum)statua_pictrix_observare(cursus->pro.sp,
            picturae[k].statua);
    }
}

/* partes oppidi accessu parare, discessu mutare: a puncto propiore
 * (focus picturae aut persona). Redde: VERUM si opera iterum tradenda
 * sunt */
interior b32
_oppidum_curare (
    Cursus* cursus,
       f32  x,
       f32  z,
       f32  gressus_x,
       f32  gressus_z)
{
    AmbulatorOppidum* a    = &cursus->oppidi_onus;
                 s64  ante = fenestra_tempus_ms();

    si (!a->locus)
    {
        redde FALSUM;
    }
    si (ambulator_oppidum_distantia(a, gressus_x, gressus_z)
        < ambulator_oppidum_distantia(a, x, z))
    {
        x = gressus_x;
        z = gressus_z;
    }
    ambulator_vicanos_curare(&cursus->vicani, cursus->terra.opifices,
        ambulator_oppidum_distantia(a, x, z));
    si (!ambulator_oppidum_curare(a, cursus->terra.opifices, x, z))
    {
        redde FALSUM;
    }
    si (a->materia_parata && !cursus->oppidi_texturae)
    {
        cursus->conclavis_tectorium.color
            = a->materia->tectorium[ZEPHYRUM];
        cursus->conclavis_tectorium.normales
            = a->materia->tectorium_normales;
        cursus->conclavis_tectorium.physica
            = a->materia->tectorium_physica;
        cursus->oppidi_texturae = VERUM;
    }
    _oppidum_observare(cursus);
    imprimere("ambulator: oppidum: %s, distantia %.0f, accessus %u, "
        "triangula %u, arcus sine cuneis %u, %ld ms\n",
        ambulator_oppidum_adest(a) ? "adest" : "longinquum",
        (duplex)ambulator_oppidum_distantia(a, x, z),
        (insignatus integer)a->accessus,
        (insignatus integer)(a->partes ? a->partes->triangula
            : ZEPHYRUM),
        (insignatus integer)(a->partes ? a->partes->simplices
            : ZEPHYRUM),
        (longus)(fenestra_tempus_ms() - ante));
    redde VERUM;
}

/* partes relictae: cum nullum opus terrae eas legere potest */
interior vacuum
_oppidum_purgare (
    Cursus* cursus)
{
    TerrenumTesseraeNumeri numeri;

    si (!cursus->oppidi_onus.relictum)
    {
        redde;
    }
    terrenum_tesserae_numeri(cursus->terra.tesserae, &numeri);
    si (   numeri.pendentes          == ZEPHYRUM
        && numeri.soli_pendentes     == ZEPHYRUM
        && numeri.graminis_pendentes == ZEPHYRUM
        && numeri.relicta            == ZEPHYRUM)
    {
        ambulator_oppidum_purgare(&cursus->oppidi_onus);
        statua_pictrix_praesumptas_dimittere(cursus->pro.sp);
        imprimere("ambulator: oppidum: partes redditae\n");
    }
}

/* portae antrorum et tentoria ad opera tesserarum */
interior vacuum
_aliena_tradere (
    Cursus* cursus)
{
    TerrenumApertura viae[ANTRA_VICINA + AMBULATOR_VIAE_APERTURAE];
                 i32 n = ZEPHYRUM;
                 i32 k;
                 i32 j;

    /* rupes vestitae ostia et pontes vacuos servant */
    k = ambulator_antra_aperturae(&cursus->antra, viae, ANTRA_VICINA);
    per (j = ZEPHYRUM; j < cursus->viae_opera.aperturarum; j++)
    {
        viae[k++] = cursus->viae_opera.aperturae[j];
    }
    (vacuum)terrenum_tesserae_aperturas_mutare(cursus->terra.tesserae,
        viae, k);
    /* oppidum primum: locos suos semper habet */
    n = ambulator_oppidum_opera(&cursus->oppidi_onus, cursus->aliena,
        cursus->alienorum_gressus, AMBULATOR_OPPIDUM_PARTES);
    /* magnae quoque: ubi hae adsunt figura procul omitti potest */
    per (k = ZEPHYRUM; k < cursus->graniti.formae.numerus; k++, n++)
    {
        cursus->aliena[n] = cursus->graniti.formae.picturae[k];
        cursus->alienorum_gressus[n]
            = cursus->graniti.formae.gressus[k];
    }
    per (k = ZEPHYRUM; k < cursus->antra.numerus; k++, n++)
    {
        cursus->aliena[n]             = cursus->antra.picturae[k];
        cursus->alienorum_gressus[n]  = cursus->antra.gressus[k];
    }
    per (k = ZEPHYRUM; k < cursus->castra.numerus; k++, n++)
    {
        cursus->aliena[n]             = cursus->castra.picturae[k];
        cursus->alienorum_gressus[n]  = cursus->castra.gressus[k];
    }
    per (k = ZEPHYRUM; k < cursus->stelae.numerus; k++, n++)
    {
        cursus->aliena[n]             = cursus->stelae.picturae[k];
        cursus->alienorum_gressus[n]  = cursus->stelae.gressus[k];
    }
    per (k = ZEPHYRUM; k < cursus->viae_opera.numerus; k++, n++)
    {
        cursus->aliena[n]             = cursus->viae_opera.picturae[k];
        cursus->alienorum_gressus[n]  = cursus->viae_opera.gressus[k];
    }
    per (k = ZEPHYRUM; k < cursus->schisti.numerus; k++, n++)
    {
        cursus->aliena[n]             = cursus->schisti.picturae[k];
        cursus->alienorum_gressus[n]  = cursus->schisti.gressus[k];
    }
    per (k = ZEPHYRUM; k < cursus->graniti.strues.numerus; k++, n++)
    {
        cursus->aliena[n] = cursus->graniti.strues.picturae[k];
        cursus->alienorum_gressus[n]
            = cursus->graniti.strues.gressus[k];
    }
    ambulator_castella_aliena_ponere(&cursus->castella, cursus->aliena,
        cursus->alienorum_gressus, n);
    ambulator_castella_opera_dare(&cursus->castella,
        cursus->tempus_anni);
}

/* -kana litterae aut "all": supra ea quae lusor didicit, etiam sine
 * castris (hortus lapidum) */
interior vacuum
_kana_addere (
               Cursus* cursus,
    constans Optiones* optiones)
{
    KanaScita scita;
          i32 k;

    memset(&scita, ZEPHYRUM, magnitudo(scita));
    si (optiones->kana)
    {
        kana_textum_discere(&scita, chorda_ex_literis(optiones->kana,
            cursus->piscina));
    }
    per (k = ZEPHYRUM; k < KANA_SIGNA; k++)
    {
        si (kana_scita(&scita, k))
        {
            (vacuum)eruditio_signum_discere(&cursus->eruditio_addita,
                LINGUA_IAPONICA, k);
        }
    }
}

/* -verba "id,id" aut "all": supra ea quae lusor didicit */
interior vacuum
_eruditionem_addere (
               Cursus* cursus,
    constans Optiones* optiones)
{
     DictaTabula* dicta = &cursus->sermo.dicta;
          chorda  malum;
             i32  k;

    si (   optiones->verba
        && !dicta_verba_discere(dicta, optiones->verba, &malum))
    {
        fprintf(stderr, "ambulator: -verba: unknown word %.*s\n",
            (integer)malum.mensura, (constans character*)malum.datum);
    }
    per (k = ZEPHYRUM; k < dicta->verborum; k++)
    {
        si (dicta->verba[k].inventum)
        {
            (vacuum)eruditio_verbum_discere(&cursus->eruditio_addita,
                LINGUA_IAPONICA, dicta->verba[k].id);
        }
    }
}

/* sarcina linguae absens: ludus sine ea pergit, semel monet */
interior vacuum
_sarcinam_invenire (
               Cursus* cursus,
    constans Optiones* optiones)
{
    character* via;

    cursus->sarcina = sermo_sarcinam_invenire(SARCINA_LINGUAE,
        optiones->programma, cursus->piscina);
    si (!cursus->sarcina)
    {
        fprintf(stderr, "ambulator: folder " SARCINA_LINGUAE " not"
            " found, neither here nor beside the program: the merchant"
            " stays silent and carved stones cannot be traced\n");
        redde;
    }
    via = (character*)piscina_allocare(cursus->piscina,
        strlen(cursus->sarcina) + XXXII);
    si (via)
    {
        sprintf(via, "%s/iaponica.otf", cursus->sarcina);
        cursus->litterae = via;
    }
}

/* sarcina absens: mercator tacet, taberna patet */
interior vacuum
_sermonem_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    si (!cursus->sarcina)
    {
        redde;
    }
    si (   !sermo_mercatoris_incipere(&cursus->sermo, cursus->sarcina,
            cursus->piscina)
        || !sermo_machinam_ligare(&cursus->sermo, cursus->pro.pictrix))
    {
        fprintf(stderr, "ambulator: mercator tacet (" SARCINA_LINGUAE
            ")\n");
        redde;
    }
    _eruditionem_addere(cursus, optiones);
}

/* sarcina absens: gens eius tacet. -verba, -kana et hic valent */
interior vacuum
_sermones_vicanorum_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    i32 k;
    i32 j;

    si (!ambulator_sermones_parare(&cursus->sermones,
        cursus->vicani.vita, (i32)optiones->oppidum,
        optiones->programma, cursus->pro.pictrix, cursus->piscina))
    {
        fprintf(stderr, "ambulator: vicani tacent (linguae)\n");
        redde;
    }
    per (k = ZEPHYRUM; optiones->verba
        && k < cursus->sermones.sermo.linguarum; k++)
    {
        SermoLinguae* l = &cursus->sermones.sermo.linguae[k];
              chorda  malum;

        /* verbum linguae alterius hic ignotum est: tacetur */
        (vacuum)dicta_verba_discere(&l->dicta, optiones->verba, &malum);
        per (j = ZEPHYRUM; j < l->dicta.verborum; j++)
        {
            si (l->dicta.verba[j].inventum)
            {
                (vacuum)eruditio_verbum_discere(
                    &cursus->eruditio_addita, l->lingua,
                    l->dicta.verba[j].id);
            }
        }
    }
}

interior vacuum
_castra_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
       StatuaFructus  mercator = _statuam_gigantis_legere(cursus,
           mercator_statuae_via());
    constans Castra* proxima;

    (vacuum)ambulator_castra_incipere(&cursus->castra, cursus->piscina,
        (i64)optiones->terrenum, mercator.statua);
    cursus->castra.sedes = cursus->castella_loca;
    si (!cursus->asseclarum_pictura)
    {
        _asseclas_parare(cursus);
    }
    si (cursus->asseclarum_pictura)
    {
        cursus->castra.bestiae  = cursus->asseclarum_pictura->simulacra;
        cursus->castra.vivunt   = cursus->asseclarum_pictura->vivit;
    }
    castra_mores_ponere(&cursus->castra.index,
        &cursus->constitutio.castra);
    /* tentoria ante tesseras primas adsint (gressus) */
    ambulator_castra_omnia(&cursus->castra, &cursus->regio_limacum,
        (f32)optiones->initium_x, (f32)optiones->initium_z);
    proxima = castra_proxima(&cursus->castra.index,
        (f32)optiones->initium_x, (f32)optiones->initium_z);
    si (proxima)
    {
        imprimere("ambulator: castra proxima: %.0f %.0f, frons %.2f"
            " %.2f\n", (f64)proxima->x, (f64)proxima->z,
            (f64)proxima->frons_x, (f64)proxima->frons_z);
    }
    _aliena_tradere(cursus);
}

/* post castra: loca eorum vitantur */
interior vacuum
_stelas_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    constans Stela* proxima;

    si (!ambulator_stelas_incipere(&cursus->stelae, cursus->piscina,
        (s32)optiones->terrenum, stelae_orbis_clavis(
            (s32)optiones->orbis, optiones->insula > ZEPHYRUM)))
    {
        redde;
    }
    stelae_mores_ponere(&cursus->stelae.index,
        &cursus->constitutio.stelae);
    ambulator_stelae_automaton_ponere(&cursus->stelae,
        optiones->stelarum_manus > ZEPHYRUM);
    ambulator_stelae_omnes(&cursus->stelae, &cursus->regio_limacum,
        cursus->castra.valet ? &cursus->castra.index : NIHIL,
        (f32)optiones->initium_x, (f32)optiones->initium_z);
    proxima = stela_proxima(&cursus->stelae.index,
        (f32)optiones->initium_x, (f32)optiones->initium_z);
    si (proxima)
    {
        imprimere("ambulator: lapis scriptus proximus: %.1f %.1f"
            " (locus %u)\n", (f64)proxima->x, (f64)proxima->z,
            (insignatus integer)proxima->locus);
    }
    _aliena_tradere(cursus);
}

/* corvi ab initio etiam longe adsint: cellae omnes statim */
interior vacuum
_corvos_parare (
    Cursus* cursus,
       f32  x,
       f32  z)
{
    si (!ambulator_corvi_incipere(&cursus->corvi, cursus->piscina,
        cursus->antra.antra.semen))
    {
        redde;
    }
    cursus->corvi.sedes = cursus->castella_loca;
    dum (ambulator_corvi_curare(&cursus->corvi, &cursus->regio_limacum,
        &cursus->antra.antra, x, z, C))
    {
        /* pars cellae per vocatum */
    }
}

interior f32
_hora_initii (
    constans Optiones* optiones);

/* post vias. Proximus initio nominatur: cursibus occultis */
interior vacuum
_viatores_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    s64 ante  = fenestra_tempus_ms();
    f32 x     = 0.0f;
    f32 z     = 0.0f;
    f32 d     = 0.0f;
    i32 dies  = (i32)(optiones->tempus_dies < ZEPHYRUM
        ? (s64)cursus->constitutio.dies.tempori
        : optiones->tempus_dies);

    si (!ambulator_viatores_parare(&cursus->viatores, cursus->piscina,
        &cursus->viae, (i32)optiones->terrenum,
        (s32)optiones->viatores))
    {
        fprintf(stderr, "ambulator: viatores desunt\n");
        redde;
    }
    (vacuum)ambulator_viator_proximus(&cursus->viatores,
        ambulator_viatorum_tempus((i32)optiones->tempus_anni, ZEPHYRUM,
            dies, _hora_initii(optiones)), cursus->dies_secundae,
        dies > ZEPHYRUM ? (s32)dies * IV : (s32)VIATORES_DIES_ANNI,
        (f32)optiones->initium_x, (f32)optiones->initium_z, &x, &z, &d);
    imprimere("viatores: %d, proximus %.1f %.1f (%.0f), %ld ms\n",
        cursus->viatores.viatores->viatorum, (f64)x, (f64)z, (f64)d,
        (longus)(fenestra_tempus_ms() - ante));
}

#define OPPIDI_VIA_CADIT  LXV

/* qui ad murum speculae stat flumen videt, non parietem */
interior vacuum
_prospectum_ponere (
    Cursus* cursus)
{
    constans OppidumLocus* locus = &cursus->oppidum;
    constans OppidumSpecula* q   = &locus->oppidum->specula;
              MundusLusor* lusor = &cursus->ambulator.latus.lusor;
                      s32  x;
                      s32  z;
                      s32  f_x;
                      s32  f_z;
                      f64  g;

    si (!q->adest)
    {
        redde;
    }
    oppidum_locatio_in_mundum(&locus->locatio, q->x, q->z, &x, &z);
    oppidum_locatio_in_mundum(&locus->locatio, q->x + q->despectus_x,
        q->z + q->despectus_z, &f_x, &f_z);
    g = atan2((f64)(f_x - x), (f64)(z - f_z)) * 180.0 / 3.14159265;
    lusor->prospectus_x       = (f32)x / (f32)OPPIDUM_UNITAS;
    lusor->prospectus_z       = (f32)z / (f32)OPPIDUM_UNITAS;
    lusor->prospectus_radius      = 2.6f;
    lusor->prospectus_inclinatio  = q->aqua_visa ? 28.0f : 10.0f;
    lusor->prospectus_gyrus   = (f32)(g < 0.0 ? g + 360.0 : g);
    imprimere("ambulator: specula: %.1f %.1f, gyrus %.0f, visus %d\n",
        (duplex)lusor->prospectus_x, (duplex)lusor->prospectus_z, g,
        (integer)q->visus);
}

/* -oppidum: consilium et solum eius, antequam terra vivit. Sine
 * -oppidi-sedes mundus probationis; aliter locus oppidi primi in
 * insula (ambulator_sedes), postquam regio tota parata est */
interior b32
_oppidum_locare (
               Cursus* cursus,
    constans Optiones* optiones,
        TerrenumRegio* regio)
{
    OppidumPraecepta praecepta = oppidum_praecepta_ordinaria();

    praecepta.semen = (i32)optiones->oppidum;
    si (optiones->oppidi_sedes)
    {
        /* via carraria in planum eminens exit, non in rupem */
        constans AmbulatorSedesOppidum* sedes = cursus->sedes.oppida;
                                   s64  ante  = fenestra_tempus_ms();

        praecepta.via_cadit  = OPPIDI_VIA_CADIT;
        praecepta.specula    = VERUM;
        si (   cursus->sedes.oppidorum == ZEPHYRUM
            || !oppidum_in_terra_ponere(cursus->piscina, &praecepta,
                   sedes->x, sedes->z, sedes->directio, regio,
                   &cursus->oppidum))
        {
            fprintf(stderr, "ambulator: -oppidi-sedes: hic mundus"
                " locum oppidi non habet\n");
            redde FALSUM;
        }
        imprimere("ambulator: oppidum in insula: turris %d %d, "
            "directio %d; campi muri %d, scalae ad ripam %s, %ld ms\n",
            (integer)sedes->x, (integer)sedes->z,
            (integer)sedes->directio,
            (integer)cursus->oppidum.substructio->camporum,
            cursus->oppidum.ripa->adest ? "adsunt" : "desunt",
            (longus)(fenestra_tempus_ms() - ante));
        _prospectum_ponere(cursus);
    }
    alioquin si (!oppidum_locum_ponere(cursus->piscina, &praecepta,
        praecepta.semen, (s32)optiones->oppidi_directio, regio,
        &cursus->oppidum))
    {
        redde FALSUM;
    }
    cursus->fumaria_accensa = optiones->fumaria != ZEPHYRUM;
    redde VERUM;
}

interior b32
_terrenum_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    TerrenumRegio regio = ambulator_regio((i32)optiones->terrenum,
        optiones->plaga);
     MundusSolum* solum;
 constans Antrum* os;
             i32  k;

    si (optiones->orbis > ZEPHYRUM && !_orbem_parare(cursus, optiones,
        &regio))
    {
        redde FALSUM;
    }

    cursus->locus_tofi_valet = optiones->locus_tofi
        < TERRENUM_TOFI_LOCORUM;
    si (   cursus->locus_tofi_valet
        && !terrenum_tofi_locum_ponere(optiones->locus_tofi, &regio,
               &cursus->locus_tofi))
    {
        redde FALSUM;
    }
    cursus->oppidum_valet  = optiones->oppidum > ZEPHYRUM;
    cursus->oculus_vetus   = optiones->oculus_vici == ZEPHYRUM;
    si (   cursus->oppidum_valet && !optiones->oppidi_sedes
        && !_oppidum_locare(cursus, optiones, &regio))
    {
        redde FALSUM;
    }

    cursus->locus_graniti_valet = optiones->locus_graniti
        && !cursus->locus_tofi_valet;
    si (   cursus->locus_graniti_valet
        && !terrenum_graniti_locum_ponere(&regio,
               &cursus->locus_graniti))
    {
        redde FALSUM;
    }

    /* pictor lucis aquam ipse pingit (fundus videtur): tesserae
     * planum aquae non ferunt. Pictor planus ergo lacus siccos
     * monstrat */
    regio.sine_plano_aquae        = VERUM;
    regio.calor = (f32)optiones->calor * 0.01f;
    cursus->calor = regio.calor;
    si (cursus->orbis && optiones->calor > ZEPHYRUM)
    {
        /* insula: calor per locum, meridies calida */
        OrbisMundus mundus = orbis_mundus(optiones->terrenum);

        mundus.formula.insulae_latus = (s32)optiones->orbis;
        orbis_terrenum_clima_dare(cursus->orbis, &mundus,
            cursus->calor, &cursus->clima, &regio);
    }
    /* petra ante tesseras primas: plantas quoque regit */
    si (optiones->schistus > ZEPHYRUM)
    {
        cursus->petrae           = terrenum_petrae_ordinariae(
            (i32)optiones->terrenum);
        cursus->petrae.schistus  = (f32)optiones->schistus * 0.01f;
        si (cursus->orbis && cursus->orbis->insula)
        {
            cursus->tofus = terrenum_tofus_ordinarius(
                (i32)optiones->terrenum);
            (vacuum)orbis_terrenum_saxa_dare(cursus->orbis,
                &cursus->petrae, &cursus->tofus, &regio);
            printf("insula: laminae schisti ad %.0f gradus cadunt\n",
                (f64)cursus->petrae.directio);
        }
        terrenum_petrae_regioni_dare(&cursus->petrae, &regio);
    }
    si (optiones->tofus > ZEPHYRUM)
    {
        si (!cursus->tofus.tabula)
        {
            cursus->tofus = terrenum_tofus_ordinarius(
                (i32)optiones->terrenum);
        }
        cursus->tofus.pars  = (f32)optiones->tofus * 0.01f;
        terrenum_tofi_regioni_dare(&cursus->tofus, &regio);
        si (optiones->locus_tofi < TERRENUM_TOFI_LOCORUM)
        {
            terrenum_tofi_fontes_dare(&cursus->locus_tofi, &regio,
                &cursus->fontes_tofi);
        }
    }
    si (cursus->orbis && cursus->orbis->insula
        && optiones->schistus > ZEPHYRUM)
    {
        _schisti_parare(cursus, &regio);
    }
    si (cursus->orbis && cursus->orbis->insula)
    {
        _graniti_parare(cursus, &regio);
    }
    cursus->aquae_altitudo        = regio.aqua;
    /* antequam quidquam cellas quaerit; sine insula nihil agitur */
    {
        AmbulatorSedesMores mores = ambulator_sedes_mores_ordinarii(
            (s32)optiones->terrenum, (s32)optiones->orbis);

        /* sine oppido terra eius nemini negatur */
        si (!optiones->oppidi_sedes)
        {
            mores.oppidorum = ZEPHYRUM;
        }
        (vacuum)ambulator_sedes_parare(&cursus->sedes,
            cursus->piscina, cursus->orbis, &mores, &regio);
        si (   cursus->oppidum_valet && optiones->oppidi_sedes
            && !_oppidum_locare(cursus, optiones, &regio))
        {
            redde FALSUM;
        }
    }
    cursus->pulveris_regio        = regio;
    cursus->pulveris_regio_valet  = VERUM;
    /* post sedes (castella fines sunt), ante quam solum struitur */
    si (optiones->viae > ZEPHYRUM && cursus->orbis && cursus->orbis->insula)
    {
        character condita[CXXVIII];

        /* plagula una per insulam: mutata superscribitur */
        sprintf(condita, "build/viae_conditae/insula-%d-%d.viae",
            (integer)optiones->terrenum, (integer)optiones->orbis);
        (vacuum)filum_directorium_creare_cum_parentibus(
            "build/viae_conditae");
        si (   ambulator_vias_parare(&cursus->viae, cursus->piscina,
                cursus->orbis, &regio, (s32)optiones->orbis, VERUM,
                condita)
            && ambulator_vias_regioni_dare(&cursus->viae, &regio))
        {
            cursus->pulveris_regio.via = regio.via;
            /* regio localis hic perit; haec manet */
            cursus->viae.regio = &cursus->pulveris_regio;
            printf("viae: %d, puncta %d, %s\n",
                cursus->viae.viae->viarum,
                cursus->viae.viae->punctorum,
                cursus->viae.lecta ? "lectae" : "computatae");
        }
        alioquin
        {
            fprintf(stderr, "ambulator: viae computari non possunt\n");
        }
    }
    /* chors solum aequat: ante tesseras primas; viis cedit: post eas */
    si (cursus->oppidum_valet)
    {
        oppidum_vias_alienas_dare(&cursus->oppidum, &regio.via);
        si (optiones->munia)
        {
            cursus->oppidi_munia = _munia_parare(cursus);
        }
    }
    _castella_parare(cursus, optiones, &regio);

    si (!terrenum_vivum_parare(&cursus->terra, &regio,
        _radium_tuberis(cursus, cursus->picturae_radius,
            PICTURA_TUBERIS_RADIUS)))
    {
        redde FALSUM;
    }
    ambulator_castella_tesseris_dare(&cursus->castella,
        cursus->terra.tesserae);
    ambulator_castella_opera_dare(&cursus->castella,
        cursus->tempus_anni);
    si (optiones->longinqua > ZEPHYRUM)
    {
        /* terra longinqua: anulus tesserarum latarum (longinqua-spec
         * gradus I); deest: ambulator sine ea pergit */
        (vacuum)terrenum_vivum_longinquam_parare(&cursus->terra,
            &regio, (i32)optiones->longinqua);
        ambulator_castella_longe_parare(&cursus->castella,
            cursus->terra.longinqua, &regio, (i32)optiones->longinqua,
            (f32)optiones->initium_x, (f32)optiones->initium_z);
        cursus->schisti_radius = (f32)optiones->longinqua
            * TERRENUM_LONGINQUA_LATUS;
        si (optiones->orbis > ZEPHYRUM)
        {
            (vacuum)terrenum_vivum_horizontem_parare(&cursus->terra,
                &regio);
        }
    }
    _rupem_parare(cursus);
    _schistum_parare(cursus, optiones);
    _tofum_parare(cursus, optiones);
    _conos_parare(cursus);
    _oppidum_parare(cursus, optiones);
    si (_oppidum_curare(cursus, (f32)optiones->initium_x,
            (f32)optiones->initium_z, (f32)optiones->initium_x,
            (f32)optiones->initium_z)
        || cursus->oppidi_onus.locus)
    {
        _aliena_tradere(cursus);
    }
    _vicanos_parare(cursus, optiones);
    _graniti_moles_parare(cursus, optiones);
    _limen_spirare(cursus);
    _saxa_parare(cursus);
    _limen_spirare(cursus);
    cursus->tempus_anni        = (i32)optiones->tempus_anni;
    cursus->tempora_ex_tabula  = optiones->tempus_dies < ZEPHYRUM;
    cursus->tempus_dies        = (i32)(cursus->tempora_ex_tabula
        ? (s64)cursus->constitutio.dies.tempori
        : optiones->tempus_dies);
    /* plantae castellorum iam acceptorum tempus anni discant */
    ambulator_castella_opera_dare(&cursus->castella,
        cursus->tempus_anni);
    cursus->hora_prior   = -1.0f;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        _arbores_parare(cursus, k);
        _limen_spirare(cursus);
    }
    _arbores_temporis_ponere(cursus);
    /* formae arborum nunc adsunt: betulae castellorum poni possunt */
    ambulator_castella_opera_dare(&cursus->castella,
        cursus->tempus_anni);
    _oves_parare(cursus, optiones, &regio);
    cursus->regio_limacum = regio;
    si (cursus->viae.solum)
    {
        /* ante tesseras primas: pontes ambulantur */
        s64 ante = fenestra_tempus_ms();

        si (!ambulator_viae_opera_parare(&cursus->viae_opera,
            cursus->piscina, &cursus->viae, &cursus->regio_limacum,
            cursus->castella.texturae))
        {
            fprintf(stderr, "ambulator: opera viarum desunt\n");
        }
        (vacuum)ambulator_viae_opera_curare(&cursus->viae_opera,
            (f32)optiones->initium_x, (f32)optiones->initium_z);
        _aliena_tradere(cursus);
        printf("viae: pontes %u, vada %u, miliaria %u, %ld ms\n",
            cursus->viae_opera.pontium, cursus->viae_opera.vadorum,
            cursus->viae_opera.miliariorum,
            (longus)(fenestra_tempus_ms() - ante));
        si (optiones->viatores > ZEPHYRUM)
        {
            _viatores_parare(cursus, optiones);
        }
    }
    cursus->pedes = optiones->pedes > ZEPHYRUM
        ? ambulator_pedes_creare(cursus->piscina) : NIHIL;
    cursus->pannus = optiones->pannus > ZEPHYRUM
        ? pannus_lusoris_creare(cursus->piscina) : NIHIL;
    (vacuum)ambulator_undam_initiare(&cursus->unda, cursus->piscina,
        &cursus->regio_limacum);
    (vacuum)ambulator_circulos_initiare(&cursus->circuli,
        cursus->piscina, &cursus->regio_limacum);
    cursus->circuli.vetiti          = optiones->circuli == ZEPHYRUM;
    cursus->circuli.ducit           = optiones->circuli >= II;
    cursus->circuli.dux.sine_onere  = optiones->circuli >= III;
    cursus->undae_valet             = VERUM;
    cursus->scansio_valet = optiones->scansio > ZEPHYRUM
        && ambulator_scansionem_initiare(&cursus->scansio,
               cursus->piscina, cursus->terra.tesserae,
               optiones->passus.activus ? ZEPHYRUM : I);
    {
        StatuaFructus machina = _statuam_gigantis_legere(cursus,
            ALIGERI_STATUA);

        cursus->aliger_valet = ambulator_aligerum_initiare(
            &cursus->aliger, cursus->piscina, &cursus->regio_limacum,
            machina.statua, machina.tituli);
        cursus->aliger_vocandus = cursus->aliger_valet
            && optiones->aliger > ZEPHYRUM;
        si (!cursus->aliger_valet)
        {
            imprimere("ambulator: machina volans deest (%s)\n",
                ALIGERI_STATUA);
        }
    }
    si (cursus->castella.situs)
    {
        cursus->castella_loca = castella_loca_creare(cursus->piscina,
            &regio);
    }
    si (   cursus->schisti.valet || cursus->graniti.formae.valet
        || cursus->graniti.strues.valet)
    {
        /* formae ante tesseras primas adsint (gressus) */
        cursus->schisti.sedes         = cursus->castella_loca;
        cursus->graniti.formae.sedes  = cursus->castella_loca;
        cursus->graniti.strues.sedes  = cursus->castella_loca;
        ambulator_schisti_omnia(&cursus->schisti,
            (f32)optiones->initium_x, (f32)optiones->initium_z);
        ambulator_schisti_omnia(&cursus->graniti.formae,
            (f32)optiones->initium_x, (f32)optiones->initium_z);
        ambulator_schisti_omnia(&cursus->graniti.strues,
            (f32)optiones->initium_x, (f32)optiones->initium_z);
        _aliena_tradere(cursus);
    }
    si (optiones->antra > ZEPHYRUM && !cursus->castella.castellum)
    {
        (vacuum)ambulator_antra_incipere(&cursus->antra,
            cursus->piscina, (i64)optiones->terrenum);
        cursus->antra.sedes = cursus->castella_loca;
        /* portae ante tesseras primas adsint (gressus) */
        ambulator_antra_omnia(&cursus->antra, &cursus->regio_limacum,
            (f32)optiones->initium_x, (f32)optiones->initium_z);
        cursus->antrorum_modus = (i32)optiones->antra;
        os = antra_proximum(&cursus->antra.antra,
            (f32)optiones->initium_x, (f32)optiones->initium_z);
        si (os)
        {
            imprimere("ambulator: antrum proximum: %.1f %.1f, foras %.2f"
                " %.2f\n", (f64)os->x, (f64)os->z, (f64)os->foras_x,
                (f64)os->foras_z);
        }
        _aliena_tradere(cursus);
        mundus_latus_pictorem_superiorem_ponere(
            &cursus->ambulator.latus, _superiora_pingere, cursus);
        si (optiones->corvi > ZEPHYRUM)
        {
            _corvos_parare(cursus, (f32)optiones->initium_x,
                (f32)optiones->initium_z);
        }
    }
    si (optiones->castra > ZEPHYRUM && !cursus->castella.castellum)
    {
        _castra_parare(cursus, optiones);
    }
    si (optiones->aves > ZEPHYRUM)
    {
        (vacuum)ambulator_aves_incipere(&cursus->aves, cursus->piscina,
            (i64)optiones->terrenum);
    }
    si (optiones->stelae > ZEPHYRUM && !cursus->castella.castellum)
    {
        _stelas_parare(cursus, optiones);
    }
    terrenum_tesserae_vestitum_ponere(cursus->terra.tesserae,
        optiones->vestita);
    cursus->graminis_mores   = gramen_mores_ordinarii();
    cursus->graminis_radius  = (i32)optiones->gramen;
    si (optiones->gramen_densitas > ZEPHYRUM)
    {
        cursus->graminis_mores.densitas
            = (f32)optiones->gramen_densitas;
    }
    _gramen_temporis_ponere(cursus);
    _limen_spirare(cursus);
    _sonum_parare(cursus, optiones, &regio);
    si (   optiones->sonus > ZEPHYRUM
        && cursus->tempus.genus == HOROLOGIUM_LUDI_VERUM)
    {
        ambulator_undam_sonare(&cursus->unda, &cursus->sonus);
        ambulator_circulos_sonare(&cursus->circuli, &cursus->sonus);
        ambulator_aligerum_sonare(&cursus->aliger, &cursus->sonus);
        ambulator_aves_sonare(&cursus->aves, &cursus->sonus);
    }
    _limen_spirare(cursus);
    solum = terrenum_vivum_solum_circa(&cursus->terra,
        (f32)optiones->initium_x, (f32)optiones->initium_z);
    _limen_spirare(cursus);
    /* post initium (in vocatu ipso structum): solum, gramen et moles
     * tesserarum per ordinem
     * operum, in filis operariis (opifices.h) */
    cursus->iter = optiones->iter;
    ambulator_chartam_parare(&cursus->charta_insulae,
        (s32)optiones->mappa, (s32)optiones->terrenum,
        (s32)optiones->orbis, stelae_orbis_clavis(
            (s32)optiones->orbis, optiones->insula > ZEPHYRUM));
    _chartam_reddere(cursus);
    si (optiones->operarii != ZEPHYRUM)
    {
        /* passus fixus: ordo idem, fila nulla (vide
         * _castella_parare) */
        si (terrenum_vivum_operarios_parare(&cursus->terra,
            cursus->tempus.passus.activus ? ZEPHYRUM
                : (s32)optiones->operarii))
        {
            OpificesNumeri operum;

            opifices_numeri(cursus->terra.opifices, &operum);
            imprimere("ambulator: operarii: %u\n",
                (insignatus integer)operum.operarii);
        }
    }
    /* meta tormenti extra fenestram gressus iacere potest */
    mundus_latus_solum_procul_ponere(&cursus->ambulator.latus,
        _solum_procul, cursus->terra.tesserae);
    si (   !solum || !mundus_latus_locum_dare(&cursus->ambulator.latus,
        terrenum_tesserae_locus_vacuus(cursus->terra.tesserae), solum,
        (f32)optiones->initium_x, (f32)optiones->initium_z))
    {
        redde FALSUM;
    }
    si (cursus->castella.castellum)
    {
        /* oculus ad castellum spectat */
        constans CastellaTerra* t = cursus->castella.castellum;
                           f64  d_x = (f64)t->x
                               - (f64)optiones->initium_x;
                           f64 d_z = (f64)t->z
                               - (f64)optiones->initium_z;
                           f32 facies = (f32)(atan2(d_x, d_z)
                               * 180.0 / (f64)STEREOMETRIA_PI);

        cursus->ambulator.latus.lusor.oculi_gyrus =
            mundus_oculi_gyrus_post(
            facies < 0.0f ? facies + 360.0f : facies);
    }
    redde VERUM;
}

interior b32
_per_machinam_pingere (
    Cursus* cursus);

/* personam in solo sine fine ad locum ponere: tesserae circa locum
 * struuntur et solum gressus datur. Reditus ex mundo probationis et
 * iussum portus hinc. FALSUM: persona nusquam ibi stare potest
 * (latus tunc sine loco manet: vocans alio ponat) */
interior b32
_ad_locum_ponere (
    Cursus* cursus,
       f32  x,
       f32  z)
{
    MundusSolum* solum = terrenum_vivum_solum_circa(&cursus->terra, x,
        z);

    mundus_latus_solum_procul_ponere(&cursus->ambulator.latus,
        _solum_procul, cursus->terra.tesserae);
    redde solum && mundus_latus_locum_dare(&cursus->ambulator.latus,
        terrenum_tesserae_locus_vacuus(cursus->terra.tesserae), solum,
        x, z);
}

/* quadra QUIETA numerare: nulla tessera hoc quadro structa et nullum
 * opus pendet. Rogatio 'status' numerum dat: qui imaginem post
 * saltum vult, quietem exspectat */
interior vacuum
_quietem_numerare (
    Cursus* cursus,
       b32  structum)
{
    si (   structum
        || terrenum_vivum_opera_pendentia(&cursus->terra) > ZEPHYRUM)
    {
        cursus->quadra_quieta = ZEPHYRUM;
    }
    alioquin si (cursus->quadra_quieta < 1000000)
    {
        cursus->quadra_quieta++;
    }
}

#define SALTUS_MORA_MAXIMA   30000   /* ms: deinde saltus cadit */

/* saltus iussus (iussum 'i') quoque quadro: cum fenestra gressus
 * metam tegit, persona ibi ponitur (oculus ut erat spectat). Si
 * tesserae metae intra SALTUS_MORA_MAXIMA non adsunt, saltus cadit
 * et persona manet ubi est */
interior vacuum
_saltum_curare (
    Cursus* cursus)
{
    MundusLatusMontatio* m = &cursus->ambulator.latus;
            MundusSolum* solum;

    si (!cursus->saltus_pendet)
    {
        redde;
    }
    cursus->quadra_quieta = ZEPHYRUM;
    solum = _in_terra(cursus)
        ? terrenum_tesserae_solum(cursus->terra.tesserae) : NIHIL;
    si (   solum
        && mundus_solum_genus(solum, cursus->saltus_x,
               cursus->saltus_z) != MUNDUS_SOLUM_NIHIL)
    {
        f32 gyrus       = m->lusor.oculi_gyrus;
        f32 inclinatio  = m->lusor.oculi_inclinatio;

        si (cursus->pugna_valet)
        {
            ambulator_pugna_purgare(&cursus->pugna, &m->lusor);
            ambulator_visor_purgare(&cursus->visor);
            pugna_ictus_purgare(&cursus->ictus);
        }
        unda_lusor_purgare(&cursus->unda.lusor, &m->lusor);
        ambulator_aligerum_purgare(&cursus->aliger, &m->lusor);
        ambulator_scansionem_purgare(&cursus->scansio, &m->lusor);
        /* in oppido: locus servatus ex terra priore, aut iussus, in
         * pariete esse potest; proximus ubi stari potest */
        si (   cursus->oppidi_onus.locus
            && ambulator_oppidum_distantia(&cursus->oppidi_onus,
                   cursus->saltus_x, cursus->saltus_z) <= 0.0f)
        {
            f32 x = cursus->saltus_x;
            f32 z = cursus->saltus_z;
            constans PossessionesLocus* l = cursus->electio_ponit == I
                ? ambulator_mundi_locus(cursus->mundus_communis,
                    &cursus->possessiones) : NIHIL;

            si (   ambulator_mundi_locum_liberum(solum,
                &cursus->regio_limacum, m->lusor.corpus.radius, l && !l->oppidum,
                &x, &z)
                && (x != cursus->saltus_x || z != cursus->saltus_z))
            {
                imprimere("ambulator: locus servatus %.2f %.2f occupatus:"
                    " %.2f %.2f\n", (duplex)cursus->saltus_x,
                    (duplex)cursus->saltus_z, (duplex)x, (duplex)z);
                cursus->saltus_x  = x;
                cursus->saltus_z  = z;
            }
        }
        cursus->saltus_fractus = !mundus_latus_locum_dare(m,
            terrenum_tesserae_locus_vacuus(cursus->terra.tesserae),
            solum, cursus->saltus_x, cursus->saltus_z);
        _oculum_ponere(cursus, gyrus, VERUM, inclinatio);
        cursus->saltus_pendet = FALSUM;
        redde;
    }
    si (   !solum
        || _nunc(cursus) - cursus->saltus_initium > SALTUS_MORA_MAXIMA)
    {
        cursus->saltus_pendet   = FALSUM;
        cursus->saltus_fractus  = VERUM;
    }
}

/* IUSSUM portus perficere (-rogationes II): ludum currentem mutat,
 * per positores eosdem quibus optiones initii utuntur. Responsum
 * (aut causa recusationis) in @r */
/* via una eventus: fenestra, portus, itinerarium */
interior vacuum
_eventum_tractare (
     Cursus* cursus,
    Eventus* e);

/* via eadem ac clavis ex fenestra */
interior vacuum
_clavem_premere (
       Cursus* cursus,
    character  clavis)
{
    Eventus e;
    Eventus soluta;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus                  = EVENTUS_CLAVIS_DEPRESSUS;
    e.datum.clavis.producta  = (s32)clavis;
    e.datum.clavis.clavis    = (clavis_t)clavis;
    e.datum.clavis.runa      = (s32)clavis;
    si (clavis >= 'a' && clavis <= 'z')
    {
        e.datum.clavis.codex = (EventusCodex)(
            (s32)EVENTUS_CODEX_LITTERAE + (s32)(clavis - 'a'));
    }
    /* pressa et statim soluta */
    soluta                    = e;
    soluta.genus              = EVENTUS_CLAVIS_LIBERATUS;
    soluta.datum.clavis.actio = EVENTUS_ACTIO_SOLUTA;
    _eventum_tractare(cursus, &e);
    _eventum_tractare(cursus, &soluta);
}

/* tesserae circa metam per quadra struuntur (opera operariorum):
 * persona ponitur cum adsunt (_saltum_curare). Rogatio 'status' et
 * valor "saltus" 0 dant cum factum est */
interior vacuum
_saltum_incipere (
    Cursus* cursus,
       f32  x,
       f32  z)
{
    cursus->saltus_x        = x;
    cursus->saltus_z        = z;
    cursus->saltus_initium  = _nunc(cursus);
    cursus->saltus_pendet   = VERUM;
    cursus->saltus_fractus  = FALSUM;
    cursus->quadra_quieta   = ZEPHYRUM;
}

interior vacuum
_iussum_perficere (
                      Cursus* cursus,
    constans AmbulatorIussum* iussum,
                   character* r)
{
    MundusLatusMontatio* m = &cursus->ambulator.latus;

    si (iussum->error)
    {
        strcpy(r, iussum->error);
        redde;
    }
    si (!cursus->iussa_licent)
    {
        strcpy(r, "error: iussa non licent (ambulator cum"
            " -rogationes 2 incipiendus)\n");
        redde;
    }
    si (   !_in_terra(cursus)
        || mundus_latus_intus(m))
    {
        strcpy(r, "error: iussa in solo sine fine tantum valent\n");
        redde;
    }
    commutatio (iussum->genus)
    {
    casus AMBULATOR_IUSSUM_IRE:
        _saltum_incipere(cursus, iussum->numeri[ZEPHYRUM],
            iussum->numeri[I]);
        sprintf(r, "saltus ad %.2f %.2f coeptus\n",
            (duplex)cursus->saltus_x, (duplex)cursus->saltus_z);
        frange;
    casus AMBULATOR_IUSSUM_SPECTARE:
        _oculum_ponere(cursus, iussum->numeri[ZEPHYRUM],
            iussum->numerorum > I, iussum->numeri[I]);
        sprintf(r, "gyrus_oculi %.3f\ninclinatio_oculi %.3f\n",
            (duplex)m->lusor.oculi_gyrus,
            (duplex)m->lusor.oculi_inclinatio);
        frange;
    casus AMBULATOR_IUSSUM_HORA:
        _horam_ponere(cursus, iussum->numeri[ZEPHYRUM]);
        ambulator_pingendum_ponere(&cursus->ambulator);
        sprintf(r, "hora %.2f\n", (duplex)cursus->hora);
        frange;
    casus AMBULATOR_IUSSUM_TEMPUS_ANNI:
        _tempus_anni_ponere(cursus, (i32)iussum->numeri[ZEPHYRUM]);
        cursus->quadra_quieta = ZEPHYRUM;
        ambulator_pingendum_ponere(&cursus->ambulator);
        sprintf(r, "tempus_anni %u\n",
            (insignatus integer)cursus->tempus_anni);
        frange;
    casus AMBULATOR_IUSSUM_AURA:
        _auram_cogere(cursus, (s32)iussum->numeri[ZEPHYRUM],
            iussum->numerorum > I && iussum->numeri[I] > 0.5f);
        sprintf(r, "aura %s%s\n", cursus->aura_coacta
            ? aura_generis_titulus((s32)iussum->numeri[ZEPHYRUM])
            : "ex semine", cursus->aura_coacta
            ? (cursus->aura_fluit ? " (lente)" : " (statim)") : "");
        frange;
    casus AMBULATOR_IUSSUM_NUBES:
        cursus->nubes_coactae = iussum->numeri[ZEPHYRUM] < 0.0f
            ? -1.0f : iussum->numeri[ZEPHYRUM] / 100.0f;
        ambulator_pingendum_ponere(&cursus->ambulator);
        sprintf(r, "nubes_coactae %.2f\n",
            (duplex)cursus->nubes_coactae);
        frange;
    casus AMBULATOR_IUSSUM_PERSONA:
        _clavem_premere(cursus, iussum->numeri[ZEPHYRUM] < 0.0f
            ? '[' : ']');
        ambulator_pingendum_ponere(&cursus->ambulator);
        strcpy(r, "persona mutatur\n");
        frange;
    casus AMBULATOR_IUSSUM_CLAVIS:
        _clavem_premere(cursus, (character)(s32)
            iussum->numeri[ZEPHYRUM]);
        ambulator_pingendum_ponere(&cursus->ambulator);
        strcpy(r, "clavis pressa\n");
        frange;
    ordinarius:
        strcpy(r, "error: iussum ignotum\n");
        frange;
    }
}

/* visus praesens ut optiones initii (rogatio 'mandatum'): linea
 * 'initium' mandatum est quo hic ambulator coepit, linea 'visus'
 * optiones quae locum, oculum, horam, tempus anni et auram praesentem
 * reddunt. Posteriores priores vincunt: ambulator alter cum
 * utrisque, visu post initium, idem videt */
interior vacuum
_mandatum_scribere (
    constans Cursus* cursus,
          character* r)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;
                  AmbulatorVisus  v;
                             s32  usus;
                         integer  k;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.semen        = (s64)cursus->aurae_semen;
    v.orbis        = cursus->orbis ? cursus->orbis->aqua->latus
        : ZEPHYRUM;
    v.x            = m->lusor.corpus.x;
    v.z            = m->lusor.corpus.z;
    v.gyrus        = m->lusor.oculi_gyrus;
    v.inclinatio   = m->lusor.oculi_inclinatio;
    v.horologium   = cursus->horologium;
    v.hora         = cursus->hora;
    v.tempus_anni  = (s32)cursus->tempus_anni;
    v.aura_valet   = cursus->aura_valet;
    v.aura         = cursus->aura.genus;
    v.nubes        = cursus->nubes_coactae >= 0.0f
        ? cursus->nubes_coactae : cursus->aura.status.nubes;
    usus = sprintf(r, "initium:");
    per (k = I; k < cursus->argumentorum
        && usus < ROGATIONES_RESPONSUM - DCC; k++)
    {
        /* argumentum cum spatio (-ficta) inter signa citationis */
        usus += sprintf(r + usus, strchr(cursus->argumenta[k], ' ')
            ? " \"%.300s\"" : " %.300s", cursus->argumenta[k]);
    }
    usus += sprintf(r + usus, "\nvisus: ");
    usus += ambulator_visus_scribere(&v, r + usus,
        ROGATIONES_RESPONSUM - usus - II);
    strcpy(r + usus, "\n");
}

/* ROGATIONES (rogationes.h): verba LEGUNT tantum (imago plagulam
 * scribit, ludum non mutat); IUSSA (ambulator_iussum.h) ludum mutant
 * et solum cum -rogationes II accipiuntur */
/* locus */
interior vacuum
_locum_respondere (
                vacuum* datum,
    constans character* argumentum,
             character* r,
                   i32  capacitas)
{
                          Cursus* cursus  = (Cursus*)datum;
    constans MundusLatusMontatio* m       = &cursus->ambulator.latus;

    (vacuum)argumentum;
    (vacuum)capacitas;
    sprintf(r, "locus %.2f %.2f %.2f\ngyrus_oculi %.3f\n"
        "inclinatio_oculi %.3f\n",
        (duplex)m->lusor.corpus.x, (duplex)m->lusor.corpus.y,
        (duplex)m->lusor.corpus.z, (duplex)m->lusor.oculi_gyrus,
        (duplex)m->lusor.oculi_inclinatio);
}

/* mandatum */
interior vacuum
_mandatum_respondere (
                vacuum* datum,
    constans character* argumentum,
             character* r,
                   i32  capacitas)
{
    Cursus* cursus = (Cursus*)datum;

    (vacuum)argumentum;
    (vacuum)capacitas;
    si (!_in_terra(cursus))
    {
        sprintf(r, "error: mandatum in solo sine fine tantum"
            " valet\n");
    }
    alioquin
    {
        _mandatum_scribere(cursus, r);
    }
}

/* quadrum praesens in signaturam (ambulator_signatura.h). In antris
 * pugna antri est; possessiones foris manent donec exitur */
interior vacuum
_signaturam_addere (
    constans Cursus* cursus,
          Signatura* s)
{
    AmbulatorSignaturaeFontes f;

    f.lusor        = &cursus->ambulator.latus.lusor;
    f.hora         = cursus->hora;
    f.tempus_anni  = cursus->tempus_anni;
    f.dies         = cursus->dies_acti;
    f.pugna        = cursus->in_hypogeo
        ? ambulator_hypogeum_pugna(cursus->hypogeum)
        : cursus->pugna_valet ? &cursus->pugna.pugna : NIHIL;
    f.oves         = cursus->oves;
    f.vicani       = cursus->vicani.vita;
    f.aves         = cursus->aves.valet ? &cursus->aves.aves : NIHIL;
    f.corvi        = cursus->corvi.valet ? &cursus->corvi : NIHIL;
    f.possessiones = &cursus->possessiones;
    ambulator_signaturam_addere(s, &f);
}

/* signatura: status huius momenti (summa eius solius) */
interior vacuum
_signaturam_respondere (
                vacuum* datum,
    constans character* argumentum,
             character* r,
                   i32  capacitas)
{
    Signatura s;

    (vacuum)argumentum;
    ambulator_signaturam_incipere(&s);
    _signaturam_addere((constans Cursus*)datum, &s);
    si (signatura_scribere(&s, r, capacitas))
    {
        strcat(r, "\n");
    }
}

/* FALSUM: plagula aperiri non potest */
interior b32
_signaturam_aperire (
               Cursus* cursus,
    constans Optiones* optiones)
{
    si (!optiones->via_signaturae)
    {
        redde VERUM;
    }
    ambulator_signaturam_incipere(&cursus->signatura);
    cursus->signaturae_scriptor = filum_scriptor_aperire(
        optiones->via_signaturae, FILUM_MODUS_CREARE, cursus->piscina);
    si (!cursus->signaturae_scriptor)
    {
        fprintf(stderr, "ambulator: -signatura: '%s' scribi non"
            " potest\n", optiones->via_signaturae);
    }
    redde cursus->signaturae_scriptor != NIHIL;
}

interior vacuum
_signaturam_imprimere (
    Cursus* cursus)
{
    character linea[SIGNATURAE_LINEA];

    si (signatura_scribere(&cursus->signatura, linea,
        (i32)magnitudo(linea)))
    {
        (vacuum)filum_scriptor_lineam_scribere(
            cursus->signaturae_scriptor, linea);
    }
}

/* post gradum quemque */
interior vacuum
_signaturam_curare (
    Cursus* cursus)
{
    si (!cursus->signaturae_scriptor)
    {
        redde;
    }
    _signaturam_addere(cursus, &cursus->signatura);
    si (cursus->signatura.quadra % AMBULATOR_SIGNATURAE_INTERVALLUM
        == ZEPHYRUM)
    {
        _signaturam_imprimere(cursus);
    }
}

/* linea ultima, nisi iam scripta */
interior vacuum
_signaturam_claudere (
    Cursus* cursus)
{
    si (!cursus->signaturae_scriptor)
    {
        redde;
    }
    si (cursus->signatura.quadra % AMBULATOR_SIGNATURAE_INTERVALLUM
        != ZEPHYRUM)
    {
        _signaturam_imprimere(cursus);
    }
    filum_scriptor_claudere(cursus->signaturae_scriptor);
    cursus->signaturae_scriptor = NIHIL;
}

/* status */
interior vacuum
_statum_respondere (
                vacuum* datum,
    constans character* argumentum,
             character* r,
                   i32  capacitas)
{
    Cursus* cursus = (Cursus*)datum;
    hic_manens constans character* constans TEMPORA[IV] = {
        "ver", "aestas", "autumnus", "hiems" };
    s32 usus;

    (vacuum)argumentum;
    (vacuum)capacitas;
    /* sine horologio lux ordinaria est: hora nihil valet */
    usus = sprintf(r, "horologium %d\nhora %.2f\ndies %d\n"
        "tempus_anni %u %s\nquadra %u\nquadrum_medium_ms %.2f\n",
        cursus->horologium ? I : ZEPHYRUM,
        (duplex)cursus->hora, (integer)cursus->dies_acti,
        (insignatus integer)cursus->tempus_anni,
        TEMPORA[cursus->tempus_anni % IV],
        (insignatus integer)cursus->census.quadra,
        (duplex)quadrorum_census_medium(&cursus->census));
    si (cursus->pro.sp)
    {
        StatuaPictrixOnus o;

        statua_pictrix_onus(cursus->pro.sp, &o);
        usus += sprintf(r + usus, "statuae %u ex %u\ntexturae %u ex"
            " %u\nimparatae %u\n", (insignatus integer)o.statuae,
            (insignatus integer)o.statuae_maximae,
            (insignatus integer)o.texturae,
            (insignatus integer)o.texturae_maximae,
            (insignatus integer)cursus->numeri.imparatae);
    }
    usus += sprintf(r + usus, "iussa %d\nopera_pendentia %d\n"
        "quadra_quieta %u\nsaltus %d\nsaltus_fractus %d\n",
        cursus->iussa_licent ? I : ZEPHYRUM,
        (integer)terrenum_vivum_opera_pendentia(&cursus->terra),
        (insignatus integer)cursus->quadra_quieta,
        cursus->saltus_pendet ? I : ZEPHYRUM,
        cursus->saltus_fractus ? I : ZEPHYRUM);
    si (cursus->pugna_valet)
    {
        constans Pugna* p = &cursus->pugna.pugna;
                   i32  k;

        usus += sprintf(r + usus, "hypogeum %d\n",
            cursus->in_hypogeo ? (integer)harena_descensus_profunditas(
                ambulator_hypogeum_descensus(cursus->hypogeum))
                : ZEPHYRUM);
        usus += sprintf(r + usus, "telum %s %s glandes %d meta %d"
            " %.1f %.1f %.1f\n", telum_titulus(
            cursus->visor.manus.telum), cursus->visor.agitur ? "agitur"
            : (cursus->visor.promptum ? "promptum" : "conditum"),
            (integer)cursus->visor.manus.glandes,
            (integer)cursus->visor.meta.creatura,
            (duplex)cursus->visor.meta.x, (duplex)cursus->visor.meta.y,
            (duplex)cursus->visor.meta.z);
        usus += sprintf(r + usus, "corda %d\npugnatur %d\n"
            "limaces %u\n", (integer)p->athletae[ZEPHYRUM].vita,
            ambulator_pugna_pugnatur(&cursus->pugna) ? I : ZEPHYRUM,
            (insignatus integer)ambulator_pugna_limaces(
                &cursus->pugna));
        si (cursus->pugna.gigas.gigas.adest)
        {
            constans Gigas* g = &cursus->pugna.gigas.gigas;

            usus += sprintf(r + usus,
                "gigas %.1f %.1f actus %d vita %d/%d\n",
                (duplex)p->creaturae[g->index].x,
                (duplex)p->creaturae[g->index].z, (integer)g->actus,
                (integer)g->vita, (integer)g->vita_summa);
        }
        per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
        {
            si (p->creaturae[k].adest && !p->creaturae[k].aliena)
            {
                usus += sprintf(r + usus, "limax %.1f %.1f %.1f %d\n",
                    (duplex)p->creaturae[k].x,
                    (duplex)p->creaturae[k].z,
                    (duplex)p->creaturae[k].y,
                    (integer)p->creaturae[k].vita);
            }
        }
    }
    si (cursus->aura_valet)
    {
        sprintf(r + usus,
            "aura %s\nnubes %.2f\npraecipitatio %.2f\n"
            "umor %.2f\nventus_factor %.2f\n",
            aura_generis_titulus(cursus->aura.genus),
            (duplex)cursus->aura.status.nubes,
            (duplex)cursus->aura.status.praecipitatio,
            (duplex)cursus->aura.status.umor,
            (duplex)cursus->aura.status.ventus);
    }
}

/* imago NOMEN.png */
interior vacuum
_imaginem_respondere (
                vacuum* datum,
    constans character* argumentum,
             character* r,
                   i32  capacitas)
{
       Cursus* cursus = (Cursus*)datum;
    character  via[CXXVIII];

    (vacuum)capacitas;
    si (!captura_titulus_valet(argumentum))
    {
        sprintf(r, "error: nomen imaginis (litterae, numeri, _ - ."
            " tantum; .png in fine)\n");
    }
    alioquin
    {
        sprintf(via, "%s/%s", ROGATIONUM_DIRECTORIUM, argumentum);
        (vacuum)filum_directorium_creare_si_necesse(
            ROGATIONUM_DIRECTORIUM);
        /* quadrum denuo sine praesentatione, ut ad finem cursus */
        si (   (!cursus->pro.pictrix || _per_machinam_pingere(cursus))
            && _imaginem_scribere(cursus, via))
        {
            sprintf(r, "imago %s\n", via);
        }
        alioquin
        {
            sprintf(r, "error: imago scribi non potuit\n");
        }
    }
}

/* iussum, si linea iussum est */
interior b32
_iussum_respondere (
                vacuum* datum,
    constans character* linea,
             character* r,
                   i32  capacitas)
{
    AmbulatorIussum iussum;

    (vacuum)capacitas;
    si (!ambulator_iussum_legere(linea, &iussum))
    {
        redde FALSUM;
    }
    _iussum_perficere((Cursus*)datum, &iussum, r);
    redde VERUM;
}

interior vacuum
_castella_respondere (
                vacuum* datum,
    constans character* argumentum,
             character* r,
                   i32  capacitas)
{
    constans Cursus* cursus = (constans Cursus*)datum;

    (vacuum)argumentum;
    ambulator_castella_describere(&cursus->castella,
        cursus->ambulator.latus.lusor.corpus.x,
        cursus->ambulator.latus.lusor.corpus.z, r, capacitas);
}

hic_manens constans RogatioVerbum VERBA_ROGATIONUM[] = {
    { "locus", FALSUM, "locus", _locum_respondere },
    { "status", FALSUM, "status", _statum_respondere },
    { "castella", FALSUM, "castella", _castella_respondere },
    { "signatura", FALSUM, "signatura", _signaturam_respondere },
    { "mandatum", FALSUM, "mandatum", _mandatum_respondere },
    { "imago", VERUM, "imago NOMEN.png", _imaginem_respondere }
};

interior vacuum
_rogationes_aperire (
    Cursus* cursus)
{
    RogationesForma forma;
                s32 tenens;

    forma.verba     = VERBA_ROGATIONUM;
    forma.verborum  = (i32)(magnitudo(VERBA_ROGATIONUM)
        / magnitudo(VERBA_ROGATIONUM[ZEPHYRUM]));
    forma.iussum    = _iussum_respondere;
    forma.iussa     = "iussa (cum -rogationes 2): i X Z, specta G [I],"
        " hora H, tempus-anni N, aura N [1], nubes N, persona G,"
        " clavis N";
    forma.tabula  = cursus->constitutio.tabula;
    forma.datum   = cursus;
    tenens        = rogationes_aperire(&cursus->rogationes, &forma,
        ROGATIONUM_VIA);
    si (tenens != ZEPHYRUM)
    {
        /* prior rogationes suas servat; hic sine portu currit */
        fprintf(stderr, "ambulator: alius ambulator (processus %ld)"
            " iam ex hoc directorio currit; rogationes ei manent,"
            " huic nullae\n", (longus)tenens);
    }
}

/* quoque quadro: tesserae circa personam; una summum struitur.
 * VERUM si qua structa (quadrum denuo pingendum) */
interior b32
_terrenum_curare (
    Cursus* cursus)
{
    constans MundusLatusMontatio* m      = &cursus->ambulator.latus;
                             s64  nunc   = _nunc(cursus);
                             f32  x      = 0.0f;
                             f32  z      = 0.0f;
                             f32  motus  = 0.0f;
                             f32  gressus_x;
                             f32  gressus_z;
                             b32  aliena;
                             b32  structum;

    /* saltus fractus personam sine loco reliquit: saltus sequens metam
     * suam tamen struit, ne velum in aeternum maneat */
    si (   !_in_terra(cursus)
        || (!mundus_latus_focus(m, &x, &z) && !cursus->saltus_pendet))
    {
        redde FALSUM;
    }
    terrenum_vivum_incipere(&cursus->terra);
    si (cursus->iter > ZEPHYRUM)
    {
        /* MENSURA: centrum tesserarum sine clavibus orientem versus
         * it; persona loco manet (tesserae struuntur, parantur,
         * pinguntur et dimittuntur ut in itinere vero) */
        si (cursus->iter_initium == ZEPHYRUM)
        {
            cursus->iter_initium = nunc;
        }
        motus = (f32)cursus->iter
            * (f32)(nunc - cursus->iter_initium) / 1000.0f;
        x += motus;
    }
    gressus_x = m->lusor.corpus.x + motus;
    gressus_z = m->lusor.corpus.z;
    si (cursus->saltus_pendet)
    {
        /* saltus iussus: omnia circa METAM struuntur; fenestra
         * gressus eo transit cum tesserae eius adsunt
         * (_saltum_curare personam tunc ponit) */
        x          = cursus->saltus_x;
        z          = cursus->saltus_z;
        gressus_x  = x;
        gressus_z  = z;
    }
    commentarius_incipere(cursus->notae, "quaerere: castra");
    aliena = ambulator_castra_curare(&cursus->castra,
        &cursus->regio_limacum, gressus_x, gressus_z);
    commentarius_finire(cursus->notae);
    si (!cursus->castra.index.quaeritur)
    {
        /* quaestiones pretiosae: numquam ambae eodem quadro */
        commentarius_incipere(cursus->notae, "quaerere: antra");
        aliena = ambulator_antra_curare(&cursus->antra,
            &cursus->regio_limacum, gressus_x, gressus_z) || aliena;
        commentarius_finire(cursus->notae);
    }
    si (   !cursus->castra.index.quaeritur
        && (!cursus->antra.valet || antra_quieta(&cursus->antra.antra)))
    {
        commentarius_incipere(cursus->notae, "quaerere: stelae");
        aliena = ambulator_stelae_curare(&cursus->stelae,
            &cursus->regio_limacum, cursus->castra.valet
                ? &cursus->castra.index : NIHIL, gressus_x, gressus_z)
            || aliena;
        commentarius_finire(cursus->notae);
    }
    aliena = ambulator_viae_opera_curare(&cursus->viae_opera, gressus_x,
        gressus_z) || aliena;
    commentarius_incipere(cursus->notae, "quaerere: nidi corvorum");
    (vacuum)ambulator_corvi_curare(&cursus->corvi,
        &cursus->regio_limacum, &cursus->antra.antra, gressus_x,
        gressus_z, CORVORUM_PUNCTA);
    commentarius_finire(cursus->notae);
    commentarius_incipere(cursus->notae, "oppidum");
    aliena = _oppidum_curare(cursus, x, z, gressus_x, gressus_z)
        || aliena;
    commentarius_finire(cursus->notae);
    commentarius_incipere(cursus->notae, "schisti");
    si (_schisti_curare(cursus, x, z))
    {
        aliena = VERUM;
    }
    commentarius_finire(cursus->notae);
    si (aliena)
    {
        _aliena_tradere(cursus);
    }
    _oppidum_purgare(cursus);
    commentarius_incipere(cursus->notae, "castella");
    _castella_curare(cursus, x, z, gressus_x, gressus_z);
    commentarius_finire(cursus->notae);
    commentarius_incipere(cursus->notae, "charta");
    (vacuum)ambulator_chartam_curare(&cursus->charta_insulae,
        cursus->piscina, cursus->terra.opifices, &cursus->regio_limacum,
        cursus->orbis, gressus_x, gressus_z, !cursus->saltus_pendet
            && cursus->veli_status == VELUM_NULLUM
            && !mundus_latus_intus(m));
    commentarius_finire(cursus->notae);
    si (cursus->terra.longinqua)
    {
        commentarius_incipere(cursus->notae, "castella longe");
        ambulator_castella_longe_curare(&cursus->castella,
            cursus->terra.opifices, x, z);
        commentarius_finire(cursus->notae);
        commentarius_incipere(cursus->notae, "terra longinqua");
        terrenum_vivum_longe_curare(&cursus->terra, x, z, nunc,
            cursus->transitus);
        commentarius_finire(cursus->notae);
        commentarius_incipere(cursus->notae, "schisti longe");
        ambulator_schisti_procul_curare(&cursus->schisti, x, z,
            cursus->schisti_radius, cursus->terra.foramen_horizontis);
        ambulator_schisti_procul_curare(&cursus->graniti.formae, x, z,
            cursus->schisti_radius, cursus->terra.foramen_horizontis);
        ambulator_schisti_procul_curare(&cursus->graniti.strues, x, z,
            cursus->schisti_radius, cursus->terra.foramen_horizontis);
        commentarius_finire(cursus->notae);
    }
    /* pictura circa focum (tormentum: medium iactus), gressus circa
     * personam */
    commentarius_incipere(cursus->notae, "terra propinqua");
    structum = terrenum_vivum_prope_curare(&cursus->terra, x, z,
        gressus_x, gressus_z);
    commentarius_finire(cursus->notae);
    redde structum;
}

interior vacuum
_terrenum_notare (
    Cursus* cursus)
{
    TerrenumTesseraeNumeri n;
                 character linea[CC];

    si (!cursus->terra.tesserae)
    {
        redde;
    }
    terrenum_tesserae_numeri(cursus->terra.tesserae, &n);
    sprintf(linea, "terrenum: tesserae vivae %u, structae %u,"
        " dimissae %u, fenestrae %u; structio inter quadra: %u,"
        " media %.2f ms, maxima %lu ms",
        (insignatus integer)n.vivae, (insignatus integer)n.structae,
        (insignatus integer)n.dimissae,
        (insignatus integer)n.fenestrae,
        (insignatus integer)cursus->terra.tesserae_in_quadro,
        cursus->terra.tesserae_in_quadro > ZEPHYRUM
            ? (duplex)cursus->terra.ms_tesserarum
                / (duplex)cursus->terra.tesserae_in_quadro : 0.0,
        (insignatus longus)cursus->terra.ms_tesserae_maximum);
    _notare(cursus, linea);
    imprimere("ambulator: %s\n", linea);
    si (cursus->aura_valet)
    {
        imprimere("ambulator: aura: %s (%s), nubes %.2f,"
            " praecipitatio %.2f%s, umor %.2f, ventus x %.2f\n",
            aura_generis_titulus(cursus->aura.genus),
            cursus->aura_coacta ? "coacta" : "ex semine",
            (duplex)cursus->aura.status.nubes,
            (duplex)cursus->aura.status.praecipitatio,
            cursus->aura.nivalis ? " (nix)" : "",
            (duplex)cursus->aura.status.umor,
            (duplex)cursus->aura.status.ventus);
    }
    si (cursus->cadentia.particulae)
    {
        imprimere("ambulator: cadentia: nix %u, pluvia %u, folia %u,"
            " picta"
            " quadro ultimo %u, maxime %u ex %u, omissae %u\n",
            (insignatus integer)particulae_numerus_generis(
                cursus->cadentia.particulae, CADENS_NIX),
            (insignatus integer)particulae_numerus_generis(
                cursus->cadentia.particulae, CADENS_PLUVIA),
            (insignatus integer)(particulae_numerus(
                cursus->cadentia.particulae)
                - particulae_numerus_generis(cursus->cadentia.particulae,
                    CADENS_NIX)
                - particulae_numerus_generis(cursus->cadentia.particulae,
                    CADENS_PLUVIA)),
            (insignatus integer)cursus->cadentia.picta,
            (insignatus integer)cursus->cadentia.maxima,
            (insignatus integer)CADENTIA_MAXIMA,
            (insignatus integer)particulae_omissae(
                cursus->cadentia.particulae));
    }
    si (cursus->pulvis.particulae)
    {
        imprimere("ambulator: pulvis: particulae quadro ultimo %u,"
            " maxime %u ex %u, omissae %u\n",
            (insignatus integer)cursus->pulvis.picta,
            (insignatus integer)cursus->pulvis.maxima,
            (insignatus integer)PULVIS_MAXIMUS,
            (insignatus integer)particulae_omissae(
                cursus->pulvis.particulae));
    }
    si (cursus->fumaria.numerus > ZEPHYRUM)
    {
        imprimere("ambulator: fumaria: ardentes %u ex %u, nebulae %u,"
            " maxime %u\n", (insignatus integer)
            cursus->fumaria.fumarium.ardentes,
            (insignatus integer)cursus->fumaria.numerus,
            (insignatus integer)cursus->fumaria.fumarium.picta,
            (insignatus integer)cursus->fumaria.fumarium.maxima);
    }
    si (cursus->lumina.campi)
    {
        constans LumenCampiNumeri* n = lumen_campi_numeri(
            cursus->lumina.campi);

        imprimere("ambulator: lumina foris: foci %u, arcae %u, sine"
            " fructu %u, locatae %u, omissae %u, cellae plenae %u\n",
            (insignatus integer)n->foci,
            (insignatus integer)n->structurae,
            (insignatus integer)n->deficientes,
            (insignatus integer)n->locatae,
            (insignatus integer)n->omissae,
            (insignatus integer)n->plenarum);
    }
    si (cursus->aspergo.fontium > ZEPHYRUM)
    {
        imprimere("ambulator: aspergo: lapsus %u, particulae quadro"
            " ultimo %u, maxime %u ex %u, omissae %u\n",
            (insignatus integer)cursus->aspergo.fontium,
            (insignatus integer)cursus->aspergo.picta,
            (insignatus integer)cursus->aspergo.maxima,
            (insignatus integer)ASPERGO_MAXIMA,
            (insignatus integer)particulae_omissae(
                cursus->aspergo.particulae));
    }
    si (cursus->lampyrides.lampyrides.cellae)
    {
        imprimere("ambulator: lampyrides: adsunt %u, lucent %u, simul"
            " ad summum %u\n",
            (insignatus integer)cursus->lampyrides.lampyrides.adsunt,
            (insignatus integer)cursus->lampyrides.lampyrides.lucentes,
            (insignatus integer)cursus->lampyrides.maximae);
    }
    si (cursus->corvi.valet)
    {
        imprimere("ambulator: corvi: greges %u\n", (insignatus integer)
            ambulator_corvi_greges(&cursus->corvi));
    }
    si (cursus->aves.valet)
    {
        imprimere("ambulator: aves: turdi %u, garruli %u, rami %u,"
            " trunci %u\n",
            (insignatus integer)aves_numerus(&cursus->aves.aves,
                AVIS_TURDUS),
            (insignatus integer)aves_numerus(&cursus->aves.aves,
                AVIS_GARRULUS),
            (insignatus integer)cursus->aves.rami.numerus,
            (insignatus integer)cursus->aves.rami.truncorum);
        ambulator_aves_imprimere(&cursus->aves);
    }
    si (cursus->oves)
    {
        i32 numerus = ZEPHYRUM;

        (vacuum)grex_animalia(cursus->oves, &numerus);
        imprimere("ambulator: oves: greges %u, animalia %u, picta"
            " quadro ultimo %u, maxime %u\n",
            (insignatus integer)grex_greges(cursus->oves),
            (insignatus integer)numerus,
            (insignatus integer)cursus->oves_pictae,
            (insignatus integer)cursus->oves_maximae);
        per (numerus = ZEPHYRUM;
            numerus < grex_greges(cursus->oves); numerus++)
        {
            f32 x = 0.0f;
            f32 z = 0.0f;

            (vacuum)grex_centrum(cursus->oves, numerus, &x, &z, NIHIL,
                NIHIL);
            imprimere("ambulator: oves: grex %u circa %.0f,%.0f\n",
                (insignatus integer)numerus, (f64)x, (f64)z);
        }
    }
    si (cursus->terra.tesserae)
    {
        sprintf(linea, "index picturae: saxa maxime %u ex %u (tesserae"
            " plenae omiserunt %u), arbores maxime %u ex %u,"
            " pictiones ex %u",
            (insignatus integer)cursus->saxa_maxima,
            (insignatus integer)SAXA_LOCATA_MAXIMA,
            (insignatus integer)n.saxa_omissa,
            (insignatus integer)cursus->arbores_maximae,
            (insignatus integer)ARBORES_LOCATAE_MAXIMAE,
            (insignatus integer)PICTIONES_MAXIMAE);
        _notare(cursus, linea);
        imprimere("ambulator: %s\n", linea);
    }
    si (cursus->terra.tesserae)
    {
        sprintf(linea, "tempus anni: %u (0 ver .. 3 hiems), dies in"
            " eo %u ex %u", (insignatus integer)cursus->tempus_anni,
            (insignatus integer)cursus->dies_acti,
            (insignatus integer)cursus->tempus_dies);
        _notare(cursus, linea);
        imprimere("ambulator: %s\n", linea);
    }
    si (cursus->sonus.apertus)
    {
        constans SonusLociLocus* l = &cursus->sonus.locus;
                            i32  k;

        imprimere("ambulator: sonus: locus ventus %.2f silva %.2f aqua"
            " %.2f saxetum %.2f frondes %.2f; voces singulae sonatae"
            " %u, omissae %u; apex"
            " summae %.3f, iussa tarda %u\n",
            (duplex)l->factores[SONUS_LOCI_VENTUS],
            (duplex)l->factores[SONUS_LOCI_SILVA],
            (duplex)l->factores[SONUS_LOCI_AQUA],
            (duplex)l->factores[SONUS_LOCI_SAXETUM],
            (duplex)l->factores[SONUS_LOCI_FRONDES],
            (insignatus integer)cursus->sonus.sonatae,
            (insignatus integer)cursus->sonus.vocatae,
            (duplex)cursus->sonus.apex,
            (insignatus integer)cursus->sonus.tarda);
        imprimere("ambulator: sonus: oves: voces %u in plagula; balatus"
            " sonati %u, procul aut taciti %u\n",
            (insignatus integer)cursus->sonus.clamores[ZEPHYRUM].numerus,
            (insignatus integer)cursus->sonus.clamores[ZEPHYRUM].sonati,
            (insignatus integer)cursus->sonus.clamores[ZEPHYRUM].procul);
        per (k = ZEPHYRUM; k < cursus->sonus.loci.numerus; k++)
        {
            si (!mixtura_ansa_nulla(cursus->sonus.ansae[k]))
            {
                imprimere("ambulator: sonus: %s lucrum %.3f (missum"
                    " %.3f)\n", cursus->sonus.loci.strata[k].titulus,
                    (duplex)sonus_loci_lucrum(&cursus->sonus.loci, k),
                    (duplex)cursus->sonus.missa[k]);
            }
        }
    }
    si (cursus->terra.tesserae && n.herbosae > ZEPHYRUM)
    {
        sprintf(linea, "gramen: tesserae herbosae %u, triangula %u",
            (insignatus integer)n.herbosae,
            (insignatus integer)n.graminis_triangula);
        _notare(cursus, linea);
        imprimere("ambulator: %s\n", linea);
    }
    _formas_notare(cursus, "schisti", &cursus->schisti);
    _formas_notare(cursus, "graniti", &cursus->graniti.formae);
    _formas_notare(cursus, "struum", &cursus->graniti.strues);
    si (cursus->terra.longinqua)
    {
        TerrenumLonginquaNumeri l;

        terrenum_longinqua_numeri(cursus->terra.longinqua, &l);
        sprintf(linea, "terra longinqua: tesserae vivae %u, structae"
            " %u, dimissae %u, pendentes %u, defectae %u; cura summa"
            " %lu ms, maxima %lu ms",
            (insignatus integer)l.vivae,
            (insignatus integer)l.structae,
            (insignatus integer)l.dimissae,
            (insignatus integer)l.pendentes,
            (insignatus integer)l.defectae,
            (insignatus longus)cursus->terra.ms_longinquae,
            (insignatus longus)cursus->terra.ms_longinquae_maximum);
        _notare(cursus, linea);
        imprimere("ambulator: %s\n", linea);
        si (cursus->castella.longe)
        {
            sprintf(linea, "castella longinqua: situs %d, absentes"
                " %d, opera pendentia %d, cellae onustae %u,"
                " deletae %u",
                castella_situs_index_numerus(cursus->castella.longe),
                castella_situs_index_absentes(cursus->castella.longe),
                castella_situs_index_pendentia(cursus->castella.longe),
                (insignatus integer)cursus->castella.longe_onusti,
                (insignatus integer)cursus->castella.longe_deleti);
            _notare(cursus, linea);
            imprimere("ambulator: %s\n", linea);
        }
    }
    si (cursus->terra.moles_structae > ZEPHYRUM)
    {
        sprintf(linea, "rupes vestitae: tesserae cum mole %u; moles"
            " inter quadra structae %u, media %.0f ms, maxima %lu ms",
            (insignatus integer)n.vestitae,
            (insignatus integer)cursus->terra.moles_structae,
            (duplex)cursus->terra.ms_molium
                / (duplex)cursus->terra.moles_structae,
            (insignatus longus)cursus->terra.ms_molis_maximum);
        _notare(cursus, linea);
        imprimere("ambulator: %s\n", linea);
    }
}

/* persona, oculus, latus: FINIS gradus. Oves, aer et sonus personam
 * ergo ubi gradu priore stetit vident. Quid mutatum sit _motum_referre
 * pictioni dicit */
interior vacuum
_personam_promovere (
    Cursus* cursus)
{
    cursus->motus = ambulator_pulsare(&cursus->ambulator)
        || cursus->motus;
}

/* pulsus fenestrae ludi: gradus iam actus est, hic solum refertur an
 * quid moverit (semel) */
interior b32
_motum_referre (
    vacuum* ctx)
{
    Cursus* cursus  = (Cursus*)ctx;
       b32  motus   = cursus->motus;

    cursus->motus = FALSUM;
    redde motus;
}

/* ludum et ambulatorem super tabulam iam factam struere */
interior b32
_aedificare (
    Cursus* cursus)
{
    MundusLatusPorta porta;

    porta.nunc  = _nunc;
    porta.ctx   = cursus;
    si (!ambulator_aedificare(&cursus->ambulator, cursus->piscina,
        cursus->intern, cursus->volumen, &porta,
        cursus->tabula->latitudo, cursus->tabula->altitudo))
    {
        fprintf(stderr, "ambulator: latus mundi parari non potest"
            " (apps/mundus/organum.stml ex radice repositorii"
            " legitur)\n");
        redde FALSUM;
    }
    cursus->ludus = ludus_fenestra_creare(cursus->piscina,
        cursus->ambulator.d, cursus->ambulator.latus.figurae, ZEPHYRUM,
        mundus_latus_imago_fons, &cursus->ambulator.latus,
        cursus->tabula);
    si (!cursus->ludus)
    {
        ambulator_dimittere(&cursus->ambulator);
        fprintf(stderr, "ambulator: memoria deest\n");
        redde FALSUM;
    }
    ludus_fenestra_pulsum_ponere(cursus->ludus, _motum_referre, cursus);
    redde VERUM;
}

interior f32
_aciem_longe_movere (
    Cursus* cursus);

/* nix et color herbae: tempus anni aut quod iussum est */
interior vacuum
_annum_in_lucem (
              Cursus* cursus,
    StatuaPictrixLux* lux)
{
    si (cursus->nix_coacta >= 0.0f)
    {
        lux->nix = cursus->nix_coacta;
    }
    alioquin si (   cursus->officina.scaena
                 && cursus->officina.plagula_valet)
    {
        lux->nix = cursus->officina.plagula.descriptio.nix;
    }
    alioquin si (   _in_terra(cursus)
                 && cursus->tempus_anni == III)
    {
        /* hiems terrae infinitae: nix plena */
        lux->nix = 1.0f;
    }
    si (   _in_terra(cursus)
        && cursus->tempus_anni < IV)
    {
        constans f32* h = HERBAE_TEMPORIS[cursus->tempus_anni];

        lux->herbae[ZEPHYRUM]  = h[ZEPHYRUM];
        lux->herbae[I]         = h[I];
        lux->herbae[II]        = h[II];
        lux->herbae_vis        = h[III];
    }
}

/* ubi terra propinqua longinquam, et longinqua horizontem tegit */
interior vacuum
_foramina_in_lucem (
              Cursus* cursus,
    StatuaPictrixLux* lux)
{
    si (cursus->terra.longinqua && !cursus->officina.scaena)
    {
        memcpy(lux->foramen, cursus->terra.foramen,
            magnitudo(lux->foramen));
        lux->foraminis_ora = cursus->transitus;
    }
    si (cursus->terra.horizon && !cursus->officina.scaena)
    {
        memcpy(lux->foramen_horizontis,
            cursus->terra.foramen_horizontis,
            magnitudo(lux->foramen_horizontis));
        lux->foraminis_horizontis_ora  = TERRENUM_LONGINQUA_LATUS;
        lux->horizontis_caligo         = HORIZONTIS_CALIGO;
    }
}

/* vis aciei: optio -acies-vis vincit donec clavis valorem tabulae
 * communis mutat */
interior f32
_aciei_vis (
    constans Cursus* cursus)
{
    redde cursus->acies_vis >= 0.0f ? cursus->acies_vis
        : cursus->constitutio.acies.vis;
}

/* acies visus ad personam */
interior vacuum
_aciem_in_lucem (
                   Cursus* cursus,
    constans StatuaOculus* oculus,
         StatuaPictrixLux* lux)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;
                             f32  via_x;
                             f32  via_y;
                             f32  via_z;
                AciesVisusStatus  acies;

    /* gigas et persona ambo legendi sunt */
    acies.vis = _aciei_vis(cursus)
        * (1.0f - ACIES_GIGANTIS * _recessus(cursus))
        * (1.0f - cursus->visor.via);      /* quod petitur legendum */
    si (cursus->acies == ACIES_NULLA || !(acies.vis > 0.0f))
    {
        redde;
    }
    via_x = m->lusor.corpus.x - oculus->locus.x;
    via_y = m->lusor.corpus.y + 1.0f - oculus->locus.y;
    via_z = m->lusor.corpus.z - oculus->locus.z;
    acies.ad_personam = (f32)sqrt((f64)(via_x * via_x + via_y * via_y
        + via_z * via_z));
    acies.modus   = cursus->acies;
    acies.longe   = 0.0f;
    acies.sursum  = 0.0f;
    si (   m->iactor.tormentum.status == TORMENTUM_DIRIGIT
        || m->iactor.tormentum.status == TORMENTUM_NUMERAT)
    {
        /* oculus altus et obliquus, ubi fascia optime legitur et
         * profunditas fere una est */
        acies.modus = ACIES_FASCIA;
    }
    alioquin si (cursus->acies == ACIES_EXEMPLAR)
    {
        acies.longe   = _aciem_longe_movere(cursus);
        acies.sursum  = acies_visus_sursum(
            m->lusor.oculi_inclinatio);
    }
    acies_visus_in_lucem(&acies, lux);
}

/* aqua, ventus, caelum nocturnum terrae infinitae */
interior vacuum
_aquam_in_lucem (
              Cursus* cursus,
    StatuaPictrixLux* lux)
{
    si (_in_terra(cursus))
    {
        lux->aqua            = 1.0f;
        lux->aquae_altitudo  = cursus->aquae_altitudo;
        _aquam_loci_ponere(cursus, lux);
        _fumaria_addere(cursus, lux);
        _pugnae_vapores_addere(cursus, lux);
        lux->tempus          = (f32)((f64)(_nunc(cursus)
            - cursus->tempus.ludi_initium) / 1000.0);
        /* ventus ab occidente et paulum a septentrione, idem
         * ubique (postea: ex tempestate) */
        lux->ventus[0]   = 0.8f * cursus->ventus;
        lux->ventus[1]   = 0.6f * cursus->ventus;
        lux->via_lactea  *= cursus->lactea;
        _scaenae_aquam_solvere(cursus);
    }
    alioquin si (cursus->officina.scaena)
    {
        _scaenae_aquam_parare(cursus);
        si (cursus->scaenae_indicum > ZEPHYRUM)
        {
            /* flumina sola: planum aquae sub omni re iacet */
            lux->aqua               = 1.0f;
            lux->aquae_altitudo     = AQUA_NULLA;
            lux->fluminum_vertices  = cursus->scaenae_vertices;
            lux->fluminum_indices   = cursus->scaenae_indices;
            lux->fluminum_indicum   = cursus->scaenae_indicum;
            lux->vapores            = cursus->vapores;
            lux->vaporum            = aspergo_vapores(
                &cursus->aspergo, cursus->vapores, ASPERGO_MAXIMA);
            lux->tempus             = (f32)((f64)(_nunc(cursus)
                - cursus->tempus.ludi_initium) / 1000.0);
        }
    }
}

/* lampyrides vesperis aestivi: punctis lucentibus lux additur */
interior vacuum
_lampyrides_in_lucem (
                   Cursus* cursus,
    constans StatuaOculus* oculus,
         StatuaPictrixLux* lux)
{
    constans MundusCorpus* q = _corpus_foris(cursus);
         LampyridumCaelum  caelum;
      LampyridumSpectator  spectator;
             AuraEffectus  aura;

    si (!cursus->horologium || !_in_terra(cursus) || !q)
    {
        redde;
    }
    aura = aura_effectus(cursus->aura_valet ? &cursus->aura : NIHIL);
    caelum.hora         = cursus->hora;
    caelum.tempus_anni  = (s32)cursus->tempus_anni;
    caelum.pluvia       = aura.pluvia + aura.nix;
    caelum.ventus       = aura.ventus;
    spectator.x         = q->x;
    spectator.y         = q->y;
    spectator.z         = q->z;
    spectator.oculus_x  = oculus->locus.x;
    spectator.oculus_z  = oculus->locus.z;
    ambulator_lampyrides_in_lucem(&cursus->lampyrides,
        &cursus->regio_limacum, &caelum, &spectator,
        (f64)(_nunc(cursus) - cursus->tempus.ludi_initium) / 1000.0,
        lux);
}

/* lux quadri tota. Oculus quoque directionem lucis accipit */
interior StatuaPictrixLux
_lucem_quadri (
          Cursus* cursus,
    StatuaOculus* oculus)
{
    StatuaPictrixLux lux = statua_pictrix_lux_ordinaria();
                 i32 k;

    si (cursus->horologium)
    {
        DiurnumStatus dies = diurnum_status(cursus->hora);

        lux          = dies.lux;
        oculus->lux  = dies.ad_lucem;
    }
    _auram_in_lucem(cursus, &lux);
    si (cursus->sine_nitore)
    {
        lux.nitor = 0.0f;
    }
    lux.sine_tabulis = cursus->sine_tabulis;
    _annum_in_lucem(cursus, &lux);
    si (cursus->umbrarum_radius > 0.0f)
    {
        lux.umbrarum_distantia = cursus->umbrarum_radius;
    }
    _foramina_in_lucem(cursus, &lux);
    _aciem_in_lucem(cursus, oculus, &lux);
    _aquam_in_lucem(cursus, &lux);
    si (cursus->undae_valet && _in_terra(cursus))
    {
        constans MundusLusor* l = &cursus->ambulator.latus.lusor;

        /* oculus undae per comas arborum celeriter fertur */
        lux.frondes[ZEPHYRUM]  = l->corpus.x;
        lux.frondes[I]         = l->corpus.y + l->forma.altitudo
            * MUNDUS_OCULI_SCOPUS;
        lux.frondes[II]        = l->corpus.z;
        lux.frondes[III]       = unda_lusor_frondes(&cursus->unda.lusor);
    }
    si (cursus->ambulator.latus.lusor.oculi_locatus)
    {
        constans MundusLusor* l = &cursus->ambulator.latus.lusor;

        /* domus quae personam celat cedit */
        lux.velum[ZEPHYRUM]  = l->corpus.x;
        lux.velum[I]         = l->corpus.y + l->forma.altitudo
            * MUNDUS_OCULI_SCOPUS;
        lux.velum[II]        = l->corpus.z;
        lux.velum[III]       = cursus->cedentes.ceterum;
        /* lucernae et signa ante oculum ne vicum tegant */
        lux.parvis_cedendum = ambulator_oppidum_adest(
            &cursus->oppidi_onus);
        per (k = ZEPHYRUM; k < OPPIDUM_CEDENTES; k++)
        {
            si (oppidum_cedentem_describere(&cursus->cedentes,
                &cursus->oppidum, k, lux.cedentes[k].anguli,
                lux.cedentes[k].planum))
            {
                lux.cedentes[k].vis = cursus->cedentes.vires[k];
            }
        }
    }
    _lampyrides_in_lucem(cursus, oculus, &lux);
    redde lux;
}

/* gigas vigilans maior est quam ut in quadro sit: oculus leniter
 * sursum spectat, persona infra medium stat */
interior vacuum
_ad_gigantem_suspicere (
    constans Cursus* cursus,
       StatuaOculus* oculus)
{
    oculus->inclinatio -= cursus->constitutio.gigantes.suspectus
        * _recessus(cursus) * (1.0f - cursus->visor.via);
}

/* ictus gigantis oculum quatiunt; tempus pugnae, ut passu fixo eadem
 * pictura fiat */
interior vacuum
_oculum_quatere (
    constans Cursus* cursus,
       StatuaOculus* oculus)
{
    constans AmbulatorPugna* a = &cursus->pugna;
                        f32  vis;
                        f64  t;

    vis  = a->gigas.tremor * cursus->constitutio.gigantes.quassatio;
    t    = (f64)(((f32)a->pugna.passus + a->pars) * PUGNA_DT);
    si (!cursus->pugna_valet || !(vis > 0.002f) || !_in_terra(cursus))
    {
        redde;
    }
    oculus->locus.x += vis * 0.6f * (f32)sin(t * 71.0);
    oculus->locus.y += vis * (f32)sin(t * 93.0);
    oculus->locus.z += vis * 0.6f * (f32)sin(t * 83.0);
}

/* oculus ad caelum aut e specula (optiones imaginum) */
interior vacuum
_oculum_attollere (
    constans Cursus* cursus,
       StatuaOculus* oculus)
{
    si (cursus->suspicere > 0.0f)
    {
        oculus->locus.y     += 30.0f;
        oculus->inclinatio  = -cursus->suspicere;
    }
    si (cursus->specula > 0.0f)
    {
        oculus->locus.y     += cursus->specula;
        oculus->inclinatio  = SPECULAE_INCLINATIO;
    }
}

/* series rerum quas tesserae terrae ferunt; formam unam habent */
nomen i32 (*TesseraeSeries)(
    constans TerrenumTesserae* tesserae,
                 StatuaLocata* locatae,
                          i32  capacitas);

/* Redde: quot additae */
interior i32
_e_tesseris_addere (
            Cursus* cursus,
    TesseraeSeries  series,
               i32  maximum)
{
             i32  liberae;
    StatuaLocata* locus = statua_locatae_spatium(cursus->pro.index,
        maximum, &liberae);

    redde statua_locatae_capere(cursus->pro.index, series(
        cursus->terra.tesserae, locus, liberae));
}

interior vacuum
_longinquam_addere (
                        Cursus* cursus,
    constans TerrenumLonginqua* longinqua)
{
             i32  liberae;
    StatuaLocata* locus = statua_locatae_spatium(cursus->pro.index,
        TERRENUM_LONGINQUA_MAXIMAE, &liberae);

    (vacuum)statua_locatae_capere(cursus->pro.index,
        terrenum_longinqua_locatas(longinqua, locus, liberae));
}

/* pars indicis hic finit */
interior vacuum
_partem_finire (
         Cursus* cursus,
    ParsIndicis  pars)
{
    i32 numerus = ZEPHYRUM;

    (vacuum)statua_locatae_omnes(cursus->pro.index, &numerus);
    cursus->partium_fines[pars] = numerus;
}

/* foculus paulo ante personam primum positam, ubi solum liberum est */
interior vacuum
_foculum_ponere (
    Cursus* cursus)
{
    constans MundusLusor* l = &cursus->ambulator.latus.lusor;
      StereometriaVector  ante;
                     f32  y;
                     i32  k;

    cursus->foculus_ponendus = FALSUM;
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        f32 x;
        f32 z;

        /* ad latus, ne persona ignem tegat; si truncus obstat, paulum
         * ultra quaeritur */
        ante = statua_oculi_axis(l->oculi_gyrus + 30.0f + (f32)((k + I) / II)
            * (k & I ? 14.0f : -14.0f), 0.0f);
        x    = l->corpus.x + ante.x * 5.0f;
        z    = l->corpus.z + ante.z * 5.0f;
        si (terrenum_tesserae_descensus(cursus->terra.tesserae, x, z,
            &y))
        {
            ambulator_lumina_foculum_ponere(&cursus->lumina, x, y, z);
            imprimere("ambulator: foculus: %.2f %.2f %.2f\n", (duplex)x,
                (duplex)y, (duplex)z);
            redde;
        }
    }
}

interior f64
_secundae_ludi (
    Cursus* cursus)
{
    redde (f64)(_nunc(cursus) - cursus->tempus.ludi_initium) / 1000.0;
}

/* OPPIDUM NOCTU ET FOCULUS (-lumina-foris) */
interior vacuum
_lumina_parare (
    Cursus* cursus,
       i32  gradus)
{
    i32 k;

    si (!ambulator_lumina_parare(&cursus->lumina, cursus->piscina,
        cursus->pro.pictrix, cursus->terra.opifices,
        gradus))
    {
        fprintf(stderr, "ambulator: lumina foris parari non possunt\n");
        redde;
    }
    si (gradus > AMBULATOR_LUMINA_RES)
    {
        (vacuum)statua_pictrix_focos_praeparare(cursus->pro.sp);
    }
    si (cursus->oppidum_valet)
    {
        (vacuum)ambulator_lumina_oppidum_ponere(&cursus->lumina,
            cursus->piscina, &cursus->oppidum, cursus->oppidi_munia);
    }
    per (k = ZEPHYRUM; k < cursus->lumina.lucernarum; k++)
    {
        constans AmbulatorLucerna* l = &cursus->lumina.lucernae[k];

        imprimere("ambulator: lucerna %u: genus %d, %.2f %.2f %.2f\n",
            (insignatus integer)k, (integer)l->genus,
            (duplex)l->locus[ZEPHYRUM], (duplex)l->locus[I], (duplex)l->locus[II]);
    }
}

/* quod homo aut optio nunc vult; res parantur cum primum poscuntur */
interior vacuum
_lumina_eligere (
    Cursus* cursus)
{
    s32 gradus = cursus->luminum_datum >= ZEPHYRUM
        ? cursus->luminum_datum : pictura_noctis_gradus(
            &cursus->constitutio.pictura, cursus->tuber);

    si (   gradus > ZEPHYRUM && !cursus->luminum_tentatum
        && cursus->terra.tesserae && cursus->pro.sp)
    {
        cursus->luminum_tentatum = VERUM;
        _lumina_parare(cursus, (i32)gradus);
    }
    si (cursus->lumina.gradus != (i32)gradus)
    {
        ambulator_lumina_gradum_ponere(&cursus->lumina, (i32)gradus);
    }
}

interior vacuum
_lumina_locare (
    Cursus* cursus)
{
    f32 foculi[AMBULATOR_FOCULI][III];
    i32 foculorum;

    _lumina_eligere(cursus);
    si (cursus->lumina.gradus == AMBULATOR_LUMINA_NULLA)
    {
        redde;
    }
    si (cursus->foculus_ponendus)
    {
        _foculum_ponere(cursus);
    }
    foculorum = ambulator_castra_foci(&cursus->castra, foculi,
        AMBULATOR_FOCULI - I);
    /* castra lusoris ipsius */
    si (ambulator_pernox_sedet(&cursus->pernox))
    {
        foculi[foculorum][ZEPHYRUM]  = cursus->pernox.foci_locus.x;
        foculi[foculorum][I]         = cursus->pernox.foci_locus.y;
        foculi[foculorum][II]        = cursus->pernox.foci_locus.z;
        foculorum++;
    }
    ambulator_lumina_foculos_ponere(&cursus->lumina,
        (constans f32 (*)[III])foculi, foculorum);
    ambulator_lumina_locare(&cursus->lumina, cursus->horologium
        ? diurnum_status(cursus->hora).elevatio : 1.0f,
        (s32)(cursus->hora * 60.0f), _secundae_ludi(cursus),
        cursus->pro.index);
}

/* quod stat in cellas venit: solum, rupes, saxa, arbores, opera quae
 * tesserae ferunt */
interior vacuum
_lumina_accendere (
              Cursus* cursus,
    StatuaPictrixLux* lux)
{
    constans MundusLusor* l      = &cursus->ambulator.latus.lusor;
   constans StatuaLocata* omnes;
             LumenSeries  series[III];
                     f32  caput[III];

    si (   cursus->lumina.gradus == AMBULATOR_LUMINA_NULLA
        || !_in_terra(cursus))
    {
        redde;
    }
    omnes = statua_locatae_omnes(cursus->pro.index, NIHIL);
    series[ZEPHYRUM].locatae  = omnes;
    series[ZEPHYRUM].numerus  = cursus->partium_fines[PARS_RUPES];
    series[I].locatae         = omnes
        + cursus->partium_fines[PARS_GRAMEN];
    series[I].numerus         = cursus->partium_fines[PARS_ARBORES]
        - cursus->partium_fines[PARS_GRAMEN];
    series[II].locatae        = omnes + cursus->operum_primum;
    series[II].numerus        = cursus->operum_fixorum;
    caput[ZEPHYRUM]  = l->corpus.x;
    caput[I]         = l->corpus.y + l->forma.altitudo * 0.8f;
    caput[II]        = l->corpus.z;
    ambulator_lumina_accendere(&cursus->lumina, series, III, caput,
        lux);
    cursus->lumina_scintillarum = ambulator_lumina_scintillas(
        &cursus->lumina, caput, cursus->lumina_scintillae, ZEPHYRUM,
        AMBULATOR_LUCERNAE_MAXIMAE + AMBULATOR_FOCULI);
    si (cursus->lumina_scintillarum > ZEPHYRUM)
    {
        lux->scintillae    = cursus->lumina_scintillae;
        lux->scintillarum  = cursus->lumina_scintillarum;
    }
    si (cursus->tempus.passus.activus)
    {
        /* pictura a celeritate filorum non pendet */
        lumen_campi_exspectare(cursus->lumina.campi);
    }
}

/* index scaenae terrae infinitae: solum tesserae ferunt */
interior vacuum
_terram_locare (
    Cursus* cursus)
{
    StatuaLocata* locus;
             i32  liberae;
             i32  k;

    (vacuum)_e_tesseris_addere(cursus, terrenum_tesserae_locatas,
        TERRENUM_TESSERAE_MAXIMAE);
    _partem_finire(cursus, PARS_SOLUM);
    (vacuum)_e_tesseris_addere(cursus, terrenum_tesserae_moles_locatas,
        TERRENUM_TESSERAE_MAXIMAE);
    _partem_finire(cursus, PARS_RUPES);
    (vacuum)_e_tesseris_addere(cursus, terrenum_tesserae_gramen_locatas,
        TERRENUM_TESSERAE_MAXIMAE);
    _partem_finire(cursus, PARS_GRAMEN);
    k = _e_tesseris_addere(cursus, terrenum_tesserae_saxa_locatas,
        SAXA_LOCATA_MAXIMA);
    si (k > cursus->saxa_maxima)
    {
        cursus->saxa_maxima = k;
    }
    _partem_finire(cursus, PARS_SAXA);
    k = _e_tesseris_addere(cursus, terrenum_tesserae_arbores_locatas,
        ARBORES_LOCATAE_MAXIMAE);
    si (k > cursus->arbores_maximae)
    {
        cursus->arbores_maximae = k;
    }
    si (cursus->aliger_valet)
    {
        i32 omnes;

        constans StatuaLocata* index = statua_locatae_omnes(
            cursus->pro.index, &omnes);

        ambulator_aligerum_arbores(&cursus->aliger, index + (omnes - k),
            k);
    }
    {
        i32 omnes;

        constans StatuaLocata* index = statua_locatae_omnes(
            cursus->pro.index, &omnes);

        ambulator_aves_arbores(&cursus->aves, index + (omnes - k), k);
    }
    _partem_finire(cursus, PARS_ARBORES);
    locus = statua_locatae_spatium(cursus->pro.index,
        GREX_ANIMALIA_MAXIMA, &liberae);
    (vacuum)statua_locatae_capere(cursus->pro.index,
        _oves_locare(cursus,
        locus, liberae));
    _partem_finire(cursus, PARS_OVES);
    cursus->operum_primum   = cursus->partium_fines[PARS_OVES];
    cursus->operum_fixorum  = _e_tesseris_addere(cursus,
        terrenum_tesserae_opera_locatas, TERRENUM_TESSERAE_OPERA_MAXIMA);
    _lumina_locare(cursus);
    per (k = ZEPHYRUM; cursus->asseclarum_pictura
        && cursus->castra.proxima != ZEPHYRUM && k < ASSECLAE_FORMAE;
        k++)
    {
        asseclae_simulacrum_movere(cursus->asseclarum_pictura,
            (AsseclaForma)k, cursus->castra.mundi);
    }
    ambulator_castra_locare(&cursus->castra, cursus->pro.index);
    ambulator_stelas_locare(&cursus->stelae, cursus->pro.index);
    ambulator_lapides_locare(&cursus->oppidi_lapides, cursus->pro.index);
    _partem_finire(cursus, PARS_OPERA);
    _longinquam_addere(cursus, cursus->terra.longinqua);
    _longinquam_addere(cursus, cursus->terra.horizon);
    _partem_finire(cursus, PARS_LONGINQUA);
    locus = statua_locatae_spatium(cursus->pro.index,
        CASTELLA_SITUS_LOCI, &liberae);
    (vacuum)statua_locatae_capere(cursus->pro.index,
        ambulator_castella_longe_locare(&cursus->castella, locus,
            liberae));
    _formas_procul_addere(cursus, &cursus->schisti);
    _formas_procul_addere(cursus, &cursus->graniti.formae);
    _formas_procul_addere(cursus, &cursus->graniti.strues);
}

/* index scaenae: mundus (terra infinita aut scaena officinae), quae
 * in aere sunt, corpora lateris. Mundo praesente locatae[0] lateris
 * (humus sua) omittitur */
interior vacuum
_scaenam_implere (
                               Cursus* cursus,
    constans MundusLatusScaenaMachinae* scaena)
{
    StatuaLocatae* l = cursus->pro.index;
     StatuaLocata* locus;
     StatuaLocata* seponenda;          /* persona et quae cum ea eunt */
              i32  liberae;
              i32  ante;
              i32  post;
              i32  prima = ZEPHYRUM;

    statua_locatae_vacare(l);
    memset(cursus->partium_fines, ZEPHYRUM,
        magnitudo(cursus->partium_fines));
    si (_in_terra(cursus))
    {
        ambulator_lapides_curare(&cursus->oppidi_lapides,
            cursus->terra.opifices, cursus->pro.sp,
            scaena->oculus.locus);
        _terram_locare(cursus);
        prima = I;
    }
    alioquin si (cursus->officina.scaena)
    {
        locus = statua_locatae_spatium(l, LOCATAE_MAXIMAE - XVI
            - PULVIS_MAXIMUS - CADENTIA_MAXIMA, &liberae);
        (vacuum)statua_locatae_capere(l, genitor_scaena_locatas(
            cursus->officina.scaena, locus, liberae));
        prima = I;
    }
    _partem_finire(cursus, PARS_CASTELLA);
    si (prima > ZEPHYRUM)
    {
        locus = statua_locatae_spatium(l, PULVIS_MAXIMUS, &liberae);
        (vacuum)statua_locatae_capere(l, pulvis_locare(&cursus->pulvis,
            locus, liberae));
        locus = statua_locatae_spatium(l, CADENTIA_MAXIMA, &liberae);
        (vacuum)statua_locatae_capere(l, _cadentia_locare(cursus, locus,
            liberae));
    }
    si (cursus->undae_valet && _in_terra(cursus))
    {
        constans MundusLusor* lusor = &cursus->ambulator.latus.lusor;

        si (cursus->unda.pictura)
        {
            unda_picturam_spectare(cursus->unda.pictura,
                scaena->oculus.locus, stereometria_vector(
                    lusor->corpus.x, lusor->corpus.y
                        + lusor->forma.altitudo * 0.5f,
                    lusor->corpus.z));
        }
        (vacuum)ambulator_undam_locare(&cursus->unda, l);
        (vacuum)ambulator_circulos_locare(&cursus->circuli, l);
    }
    si (cursus->aliger_valet && _in_terra(cursus))
    {
        ambulator_aligerum_locare(&cursus->aliger, l);
    }
    si (_in_terra(cursus))
    {
        ambulator_corvi_oculum_ponere(&cursus->corvi,
            scaena->oculus.locus);
        ambulator_corvi_locare(&cursus->corvi,
            &cursus->constitutio.corvi, scaena->oculus.locus, l);
        si (_vicani_vigent(cursus))
        {
            ambulator_campanam_locare(&cursus->campana, l);
            ambulator_vicanos_locare(&cursus->vicani,
                scaena->oculus.locus, l);
        }
        ambulator_viatores_locare(&cursus->viatores,
            scaena->oculus.locus, l);
        ambulator_aves_locare(&cursus->aves,
            &cursus->constitutio.aves, scaena->oculus.locus, l);
        ambulator_pernoctem_locare(&cursus->pernox,
            &cursus->possessiones.peculium, cursus->asseclarum_pictura,
            l);
        ambulator_puteum_locare(ambulator_oppidum_puteus(
            &cursus->oppidi_onus), scaena->oculus.locus,
            l);
    }
    _partem_finire(cursus, PARS_PARTICULAE);
    seponenda = statua_locatae_spatium(l, I, &liberae);
    (vacuum)statua_locatae_omnes(l, &ante);
    si (cursus->pugna_valet && _in_terra(cursus))
    {
        ambulator_pugna_picturam_tenuare(cursus->pugnae_pictura,
            scaena->oculus.locus.x, scaena->oculus.locus.y,
            scaena->oculus.locus.z, cursus->visor.via);
        _pugnam_locare(cursus, scaena->locatae + prima,
            scaena->numerus > prima ? scaena->numerus - prima
                : ZEPHYRUM, scaena->oculus.locus);
    }
    alioquin si (scaena->numerus > prima)
    {
        i32 k;

        per (k = prima; k < scaena->numerus; k++)
        {
            StatuaLocata corpus = scaena->locatae[k];

            _personam_undae_inclinare(cursus, &scaena->locatae[k],
                &corpus);
            _corpus_locare(cursus, &scaena->locatae[k], &corpus);
        }
    }
    (vacuum)statua_locatae_omnes(l, &post);
    si (seponenda && post > ante)
    {
        ambulator_stelae_seponere(&cursus->stelae, seponenda, post
            - ante);
    }
    _partem_finire(cursus, PARS_PERSONA);
}


/* ==================================================
 * Acta defectuum (ambulator_defectus.h)
 * ================================================== */

/* persona non picta tamdiu tacetur: certamen eam micantem per gradus
 * paucos celat, persona nova quadro uno abesse potest */
#define PERSONAE_ABSENTIA  500     /* ms */

/* quid ludus nunc faciat: locus, oculus, semen, persona, tabulae */
interior vacuum
_defectus_locum_scribere (
       Cursus* cursus,
    character* r)
{
    MundusLatusMontatio* m = &cursus->ambulator.latus;
      StatuaPictrixOnus  o;
                 chorda  persona = mundus_latus_titulus(m,
                     cursus->piscina);

    statua_pictrix_onus(cursus->pro.sp, &o);
    sprintf(r, "persona %.*s, locus %.1f %.1f %.1f, oculus %.0f %.0f,"
        " semen %u, tempus-anni %u, hora %.1f, statuae %u ex %u,"
        " texturae %u ex %u, index %u",
        (integer)(persona.mensura < XL ? persona.mensura : XL),
        (constans character*)persona.datum,
        (duplex)m->lusor.corpus.x, (duplex)m->lusor.corpus.y,
        (duplex)m->lusor.corpus.z, (duplex)m->lusor.oculi_gyrus,
        (duplex)m->lusor.oculi_inclinatio,
        (insignatus integer)cursus->aurae_semen,
        (insignatus integer)cursus->tempus_anni, (duplex)cursus->hora,
        (insignatus integer)o.statuae,
        (insignatus integer)o.statuae_maximae,
        (insignatus integer)o.texturae,
        (insignatus integer)o.texturae_maximae,
        (insignatus integer)cursus->partium_fines[PARS_PERSONA]);
}

/* quot locatae cuiusque partis indicis statuam non paratam habeant */
interior vacuum
_partes_absentes_scribere (
       Cursus* cursus,
    character* r)
{
    hic_manens constans character* constans TITULI[PARTES_INDICIS] = {
        "solum", "rupes", "gramen", "saxa", "arbores", "oves", "opera",
        "longinqua", "castella", "particulae", "persona" };
    constans StatuaLocata* l;
                      i32  numerus;
                      i32  k       = ZEPHYRUM;
                      i32  pars;
                      s32  usus    = ZEPHYRUM;

    l     = statua_locatae_omnes(cursus->pro.index, &numerus);
    usus  += sprintf(r, "absunt:");
    per (pars = ZEPHYRUM; pars < PARTES_INDICIS; pars++)
    {
        i32 prima   = k;
        i32 absunt  = ZEPHYRUM;

        per (; k < cursus->partium_fines[pars] && k < numerus; k++)
        {
            si (!statua_pictrix_parata(cursus->pro.sp, l[k].statua))
            {
                absunt++;
            }
        }
        si (absunt > ZEPHYRUM)
        {
            usus += sprintf(r + usus, " %s %u ex %u", TITULI[pars],
                (insignatus integer)absunt,
                (insignatus integer)(k - prima));
        }
    }
    sprintf(r + usus, "; ");
}

interior vacuum
_defectum_iudicare (
                    Cursus* cursus,
    AmbulatorDefectusGenus  genus,
                       b32  debetur,
        constans character* causa)
{
    character additum[AMBULATOR_DEFECTUS_ADDITUM];
          s32 usus = ZEPHYRUM;

    si (!debetur)
    {
        redde;
    }
    additum[ZEPHYRUM] = '\0';
    si (genus == AMBULATOR_DEFECTUS_STATUAE)
    {
        _partes_absentes_scribere(cursus, additum);
        usus = (s32)strlen(additum);
    }
    si (causa)
    {
        usus += sprintf(additum + usus, "%.300s; ", causa);
    }
    _defectus_locum_scribere(cursus, additum + usus);
    (vacuum)ambulator_defectum_scribere(&cursus->defectus, genus,
        additum);
}

/* scaena non picta: solum si persona ipsa recusata est (aliter visus
 * alius aut tabula aperta est) */
interior vacuum
_scaenam_absentem_notare (
    Cursus* cursus)
{
    MundusLatusMontatio* m = &cursus->ambulator.latus;
              character  causa[CC];
                    b32  absens = m->causa_personae.mensura > ZEPHYRUM;

    si (!cursus->defectus.valet)
    {
        redde;
    }
    ambulator_defectus_quadrum(&cursus->defectus, _nunc(cursus));
    sprintf(causa, "%.*s", (integer)(absens
        ? (m->causa_personae.mensura < CL
            ? m->causa_personae.mensura : CL) : ZEPHYRUM),
        absens ? (constans character*)m->causa_personae.datum : "");
    _defectum_iudicare(cursus, AMBULATOR_DEFECTUS_SCAENA,
        ambulator_defectum_videre(&cursus->defectus,
            AMBULATOR_DEFECTUS_SCAENA, I, I, absens ? I : ZEPHYRUM),
        causa);
}

/* persona in indice et parata? Post PERSONAE_ABSENTIA nominatur */
interior vacuum
_personam_absentem_notare (
    Cursus* cursus)
{
    constans StatuaLocata* l;
        AmbulatorDefectus* d       = &cursus->defectus;
                      i32  prima   = cursus->partium_fines
                          [PARS_PARTICULAE];
                      i32  numerus;
       constans character* causa   = NIHIL;

    l = statua_locatae_omnes(cursus->pro.index, &numerus);
    si (prima >= cursus->partium_fines[PARS_PERSONA])
    {
        causa = cursus->persona_micat ? "certamen personam celat"
            : "persona in indice deest";
    }
    alioquin si (cursus->persona_micat)
    {
        causa = "certamen personam celat";
    }
    alioquin si (!statua_pictrix_parata(cursus->pro.sp,
                 l[prima].statua))
    {
        causa = "statua personae parata non est";
    }
    si (!causa || cursus->persona_visa < ZEPHYRUM)
    {
        cursus->persona_visa = d->nunc;
    }
    _defectum_iudicare(cursus, AMBULATOR_DEFECTUS_PERSONA,
        ambulator_defectum_videre(d, AMBULATOR_DEFECTUS_PERSONA, I, I,
            causa && d->nunc - cursus->persona_visa
                >= PERSONAE_ABSENTIA ? I : ZEPHYRUM), causa);
}

/* quam prope limitem tabulae statuarum et texturarum veniant: semel
 * per secundam legitur, linea cum plena parte tres quartas, novem
 * decimas excedit (cursus fractus lineam finis non scribit) */
interior vacuum
_onus_notare (
    Cursus* cursus)
{
    AmbulatorDefectus* d = &cursus->defectus;
    StatuaPictrixOnus  o;
                  i32  pars;
                  i32  gradus;

    si (   cursus->onus_lectum != ZEPHYRUM
        && d->nunc - cursus->onus_lectum < M)
    {
        redde;
    }
    cursus->onus_lectum = d->nunc;
    statua_pictrix_onus(cursus->pro.sp, &o);
    si (o.statuae > cursus->statuae_plurimae)
    {
        cursus->statuae_plurimae = o.statuae;
    }
    si (o.texturae > cursus->texturae_plurimae)
    {
        cursus->texturae_plurimae = o.texturae;
    }
    pars    = o.statuae * C / o.statuae_maximae;
    gradus  = o.texturae * C / o.texturae_maximae;
    pars    = gradus > pars ? gradus : pars;
    gradus  = pars >= XC ? XC : pars >= LXXV ? LXXV : ZEPHYRUM;
    si (gradus > cursus->onus_notatum)
    {
        character additum[AMBULATOR_DEFECTUS_ADDITUM];

        cursus->onus_notatum = gradus;
        _defectus_locum_scribere(cursus, additum);
        (vacuum)ambulator_defectus_notare(d, "TABULA PROPE PLENA",
            additum);
    }
}

/* tabulae pictricis et index, in terra et in hypogeo eaedem */
interior vacuum
_tabulas_iudicare (
    Cursus* cursus)
{
         AmbulatorDefectus* d = &cursus->defectus;
         StatuaPictrixOnus  onus;
     StatuaLocatarumNumeri  index;
                       i32  imparatae = cursus->numeri.imparatae;

    onus.statuae          = ZEPHYRUM;
    /* dilatae suum quadrum exspectant: defectus non sunt */
    imparatae -= cursus->praeparatio.dilatae < imparatae
        ? cursus->praeparatio.dilatae : imparatae;
    onus.statuae_maximae  = STATUA_PICTRIX_STATUAE_MAXIMAE;
    si (imparatae > ZEPHYRUM)
    {
        statua_pictrix_onus(cursus->pro.sp, &onus);
    }
    _defectum_iudicare(cursus, AMBULATOR_DEFECTUS_STATUAE,
        ambulator_defectum_videre(d, AMBULATOR_DEFECTUS_STATUAE,
            onus.statuae + imparatae, onus.statuae_maximae,
            imparatae), NIHIL);
    _defectum_iudicare(cursus, AMBULATOR_DEFECTUS_PICTIONES,
        ambulator_defectum_videre(d, AMBULATOR_DEFECTUS_PICTIONES,
            PICTIONES_MAXIMAE + cursus->numeri.nimiae,
            PICTIONES_MAXIMAE, cursus->numeri.nimiae), NIHIL);
    statua_locatae_numeri(cursus->pro.index, &index);
    _defectum_iudicare(cursus, AMBULATOR_DEFECTUS_INDEX,
        ambulator_defectus_summam_videre(d, AMBULATOR_DEFECTUS_INDEX,
            index.capacitas, index.omissae), NIHIL);
}

/* quadrum hypogei pictum: quid omissum sit */
interior vacuum
_defectus_hypogei_curare (
    Cursus* cursus)
{
    constans StatuaPictrixNumeri* numeri = ambulator_hypogeum_numeri(
        cursus->hypogeum);

    si (!cursus->defectus.valet || !numeri)
    {
        redde;
    }
    ambulator_defectus_quadrum(&cursus->defectus, _nunc(cursus));
    cursus->numeri = *numeri;
    _tabulas_iudicare(cursus);
}

/* post quadrum pictum: quid omissum sit. Sine defectu numeri pauci
 * comparantur */
interior vacuum
_defectus_curare (
    Cursus* cursus,
       b32  mutata)
{
    AmbulatorDefectus* d = &cursus->defectus;
                  b32  debetur;

    si (!d->valet)
    {
        redde;
    }
    ambulator_defectus_quadrum(d, _nunc(cursus));
    si (mutata)
    {
        character additum[AMBULATOR_DEFECTUS_ADDITUM];

        _defectus_locum_scribere(cursus, additum);
        (vacuum)ambulator_defectus_notare(d, "PERSONA AUT LOCUS NOVUS",
            additum);
    }
    _onus_notare(cursus);
    _personam_absentem_notare(cursus);
    _tabulas_iudicare(cursus);
    _defectum_iudicare(cursus, AMBULATOR_DEFECTUS_VAPORES,
        ambulator_defectum_videre(d, AMBULATOR_DEFECTUS_VAPORES,
            ASPERGO_MAXIMA + cursus->vapores_omissi, ASPERGO_MAXIMA,
            cursus->vapores_omissi), NIHIL);
    debetur = ambulator_defectus_summam_videre(d,
        AMBULATOR_DEFECTUS_MACHINA, ZEPHYRUM,
        pictrix_errores(cursus->pro.pictrix));
    _defectum_iudicare(cursus, AMBULATOR_DEFECTUS_MACHINA, debetur,
        debetur ? pictrix_error_ultimus(cursus->pro.pictrix) : NIHIL);
    si (_in_terra(cursus))
    {
         TerrenumTesseraeNumeri t;
        TerrenumLonginquaNumeri l;
        TerrenumLonginquaNumeri h;
                            i32 saxa = cursus->partium_fines[PARS_SAXA]
                                - cursus->partium_fines[PARS_GRAMEN];
                            i32 arbores = cursus->partium_fines
                                    [PARS_ARBORES]
                                - cursus->partium_fines[PARS_SAXA];
                            i32 opera = (i32)cursus->castella
                                .operum_petita;

        memset(&t, ZEPHYRUM, magnitudo(t));
        memset(&l, ZEPHYRUM, magnitudo(l));
        memset(&h, ZEPHYRUM, magnitudo(h));
        terrenum_tesserae_numeri(cursus->terra.tesserae, &t);
        terrenum_longinqua_numeri(cursus->terra.longinqua, &l);
        terrenum_longinqua_numeri(cursus->terra.horizon, &h);
        _defectum_iudicare(cursus, AMBULATOR_DEFECTUS_ARBORES,
            ambulator_defectum_videre(d, AMBULATOR_DEFECTUS_ARBORES,
                t.arborum, ARBORES_LOCATAE_MAXIMAE,
                t.arborum > arbores ? t.arborum - arbores : ZEPHYRUM),
            NIHIL);
        _defectum_iudicare(cursus, AMBULATOR_DEFECTUS_SAXA,
            ambulator_defectum_videre(d, AMBULATOR_DEFECTUS_SAXA,
                t.saxorum, SAXA_LOCATA_MAXIMA,
                t.saxorum > saxa ? t.saxorum - saxa : ZEPHYRUM),
            NIHIL);
        _defectum_iudicare(cursus, AMBULATOR_DEFECTUS_ARBORES_TESSERAE,
            ambulator_defectus_summam_videre(d,
                AMBULATOR_DEFECTUS_ARBORES_TESSERAE, ZEPHYRUM,
                t.arbores_omissae), NIHIL);
        _defectum_iudicare(cursus, AMBULATOR_DEFECTUS_SAXA_TESSERAE,
            ambulator_defectus_summam_videre(d,
                AMBULATOR_DEFECTUS_SAXA_TESSERAE, ZEPHYRUM,
                t.saxa_omissa), NIHIL);
        _defectum_iudicare(cursus, AMBULATOR_DEFECTUS_LONGINQUA,
            ambulator_defectus_summam_videre(d,
                AMBULATOR_DEFECTUS_LONGINQUA, ZEPHYRUM,
                l.defectae + h.defectae), NIHIL);
        _defectum_iudicare(cursus, AMBULATOR_DEFECTUS_OPERA,
            ambulator_defectum_videre(d, AMBULATOR_DEFECTUS_OPERA,
                opera, TERRENUM_TESSERAE_OPERA_MAXIMA,
                opera > TERRENUM_TESSERAE_OPERA_MAXIMA
                    ? opera - TERRENUM_TESSERAE_OPERA_MAXIMA
                    : ZEPHYRUM), NIHIL);
    }
}

/* bullae loquentium; nulla alteram tegit, mercator primus */
interior vacuum
_sermones_pingere (
                   Cursus* cursus,
    constans StatuaOculus* oculus,
                      i32  x,
                      i32  y,
                      i32  latitudo,
                      i32  altitudo)
{
    SermoAreae areae;

    areae.numerus = ZEPHYRUM;
    sermo_mercatoris_pingere(&cursus->sermo, oculus, x, y, latitudo,
        altitudo, &areae);
    ambulator_sermones_pingere(&cursus->sermones, oculus, x, y,
        latitudo, altitudo, &areae);
}

/* super scaenam: lux litterarum, voces, monita */
interior vacuum
_lapides_pingere (
                   Cursus* cursus,
    constans StatuaOculus* oculus,
                      i32  x,
                      i32  y,
                      i32  latitudo,
                      i32  altitudo)
{
    si (!_in_terra(cursus))
    {
        redde;
    }
    ambulator_stelas_pingere(&cursus->stelae, oculus,
        &cursus->possessiones.eruditio, x, y, latitudo, altitudo,
        cursus->ambulator.per_moderamen ? "[X]" : "[J]");
    si (cursus->undae_valet)
    {
        ambulator_circulos_pingere(&cursus->circuli, x, y, latitudo,
            altitudo);
    }
}

/* statuae novae machinae traduntur: quas quadrum petit statim, ceterae
 * paulatim */
interior vacuum
_statuas_parare (
                   Cursus* cursus,
    constans StatuaOculus* oculus,
                      i32  latitudo,
                      i32  altitudo,
                      f32  umbrarum_distantia)
{
    StatuaPraeparatioMores mores;

    mores.modus               = STATUA_PRAEPARATIO_MODUS;
    mores.umbrarum_distantia  = umbrarum_distantia;
    commentarius_incipere(cursus->notae, "statuas parare");
    (vacuum)statua_locatas_paulatim_parare(cursus->pro.index,
        cursus->pro.sp, oculus, latitudo, altitudo, &mores,
        &cursus->praeparatio);
    commentarius_finire(cursus->notae);
}

/* domus oppidi vere pictae? (positas esse non satis: alius opera posita
 * substituere potest) */
interior vacuum
_domus_numerare (
    Cursus* cursus)
{
    si (!cursus->oppidi_onus.locus)
    {
        redde;
    }
    cursus->domus_ultimae = cursus->numeri.trianguli_observati;
    cursus->domus_quadra++;
    cursus->domus_nullae += cursus->domus_ultimae == ZEPHYRUM ? I
        : ZEPHYRUM;
}

/* scaena lateris, si quadrum machinae est, in rectangulum picturae;
 * statuae ante paratae (iam paratae: nihil fit). Generatio mutata:
 * statuae priores mortuae sunt, omnes dimittuntur */
interior vacuum
_scaenam_pingere (
    Cursus* cursus)
{
    MundusLatusScaenaMachinae scaena;
                          i32 x         = ZEPHYRUM;
                          i32 y         = ZEPHYRUM;
                          i32 latitudo  = ZEPHYRUM;
                          i32 altitudo  = ZEPHYRUM;
                          b32 mutata    = FALSUM;

    si (   !cursus->machina
        || !mundus_latus_scaena_machinae(&cursus->ambulator.latus,
               &scaena)
        || !pictrix_tabulae_locus(cursus->pro.pictrix, cursus->tabula,
               (i32)scaena.pictura.x, (i32)scaena.pictura.y,
               (i32)scaena.pictura.latitudo,
               (i32)scaena.pictura.altitudo, &x, &y, &latitudo,
               &altitudo))
    {
        _scaenam_absentem_notare(cursus);
        redde;
    }
    si (scaena.generatio != cursus->generatio)
    {
        statua_pictrix_omnes_dimittere(cursus->pro.sp);
        cursus->generatio = scaena.generatio;
        ambulator_pedes_exuere(cursus->pedes);
        pannus_lusoris_exuere(cursus->pannus, cursus->pro.sp);
        _pugnae_personam_ponere(cursus);
        mutata = VERUM;
    }
    cursus->persona_micat   = FALSUM;
    cursus->vapores_omissi  = ZEPHYRUM;
    ambulator_pernoctis_oculum(&cursus->pernox, &scaena.oculus);
    commentarius_incipere(cursus->notae, "scaenam implere");
    _scaenam_implere(cursus, &scaena);
    commentarius_finire(cursus->notae);
    si (cursus->pictor == PICTOR_LUCIS)
    {
        StatuaPictrixLux lux = _lucem_quadri(cursus,
            &scaena.oculus);

        _oculum_attollere(cursus, &scaena.oculus);
        _ad_gigantem_suspicere(cursus, &scaena.oculus);
        _oculum_quatere(cursus, &scaena.oculus);
        ambulator_stelae_oculum_ponere(&cursus->stelae, &scaena.oculus,
            latitudo, altitudo);
        _statuas_parare(cursus, &scaena.oculus, latitudo, altitudo,
            lux.umbrarum_distantia);
        ambulator_stelae_lucem_ponere(&cursus->stelae, &lux);
        ambulator_pernoctis_lucem(&cursus->pernox, &lux);
        _lumina_accendere(cursus, &lux);
        commentarius_incipere(cursus->notae, "scaenam pingere");
        si (statua_locatae_scaenam_pingere(cursus->pro.index,
            cursus->pro.sp, &scaena.oculus, x, y, latitudo, altitudo,
            &lux,
            &cursus->numeri))
        {
            cursus->quadra_machinae++;
            cursus->facies_focorum     += (f64)cursus->numeri.facies_focorum;
            cursus->trianguli_focorum  += (f64)cursus->numeri
                .trianguli_focorum;
            _domus_numerare(cursus);
        }
        commentarius_finire(cursus->notae);
        _defectus_curare(cursus, mutata);
        _sermones_pingere(cursus, &scaena.oculus, x, y, latitudo,
            altitudo);
        _lapides_pingere(cursus, &scaena.oculus, x, y, latitudo,
            altitudo);
        redde;
    }
    ambulator_stelae_oculum_ponere(&cursus->stelae, &scaena.oculus,
        latitudo, altitudo);
    _statuas_parare(cursus, &scaena.oculus, latitudo, altitudo, 0.0f);
    pictrix_visum_ponere(cursus->pro.pictrix, x, y, latitudo, altitudo);
    si (statua_locatae_pingere(cursus->pro.index, cursus->pro.sp,
        &scaena.oculus, latitudo, altitudo, &cursus->numeri))
    {
        cursus->quadra_machinae++;
        _domus_numerare(cursus);
    }
    _defectus_curare(cursus, mutata);
    _sermones_pingere(cursus, &scaena.oculus, x, y, latitudo, altitudo);
    _lapides_pingere(cursus, &scaena.oculus, x, y, latitudo, altitudo);
}

/* VELUM: tabula nigra super omnia (scaenam, personam, signa), alpha
 * = velum lene; sub eo tempus anni mutatur */
interior vacuum
_velum_pingere (
    Cursus* cursus)
{
    constans TabulaPixelorum* t = cursus->tabula;
              memoriae_index  n;
              memoriae_index  k;
                         i32  latitudo;
                         i32  altitudo;
                         i32  a;
                         i32  b;
                         f32  v = cursus->velum
                             > cursus->ambulator.latus.lusor
                                 .oculi_caligo ? cursus->velum
                             : cursus->ambulator.latus.lusor
                                 .oculi_caligo;
                         i32  pixelum;

    si (!t || !(v > 0.0f))
    {
        redde;
    }
    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    si (latitudo == ZEPHYRUM || altitudo == ZEPHYRUM)
    {
        redde;
    }
    /* color unus est: tabula minima eiusdem formae satis est (plena
     * quoque quadro fieret et ferretur). Divisor communis maximus:
     * machina eam multiplo integro in fenestram totam auget */
    a = latitudo;
    b = altitudo;
    dum (b != ZEPHYRUM)
    {
        i32 r = a % b;

        a = b;
        b = r;
    }
    latitudo /= a;
    altitudo /= a;
    n = (memoriae_index)latitudo * altitudo;
    si (cursus->veli_capacitas < n)
    {
        i32* pixela = (i32*)piscina_allocare(cursus->piscina,
            n * magnitudo(i32));

        si (!pixela)
        {
            redde;
        }
        cursus->veli_pixela     = pixela;
        cursus->veli_capacitas  = n;
    }
    si (v > 1.0f)
    {
        v = 1.0f;
    }
    v                           = v * v * (3.0f - 2.0f * v);
    pixelum                     = (i32)(v * 255.0f + 0.5f) << XXIV;
    cursus->veli_tabula         = *t;
    cursus->veli_tabula.latitudo  = latitudo;
    cursus->veli_tabula.altitudo  = altitudo;
    cursus->veli_tabula.pixela    = cursus->veli_pixela;
    per (k = ZEPHYRUM; k < n; k++)
    {
        cursus->veli_pixela[k] = pixelum;
    }
    pictrix_tabulam_pingere(cursus->pro.pictrix, &cursus->veli_tabula,
        VERUM);
}

/* INITIUM LUDI: scaena ad focum, index super eam */
interior b32
_electionem_pingere (
    Cursus* cursus)
{
     AmbulatorElectioQuadrum q;
              PiscinaNotatio nota;
                         b32 bene;

    cursus->electio->pictura = cursus->qualitas_data ? NIHIL
        : cursus->tuber ? "potato" : "full";
    memset(&q, ZEPHYRUM, magnitudo(q));
    q.persona   = ambulator_electio_persona(cursus->electio);
    q.peculium  = ambulator_electio_peculium(cursus->electio);
    q.asseclae  = cursus->asseclarum_pictura;
    q.arboretum =
        cursus->terra.tesserae ? &cursus->arboretum : NIHIL;
    q.tempus_anni  = cursus->tempus_anni;
    q.mundi        = cursus->electionis_mundi;
    pictrix_magnitudo(cursus->pro.pictrix, &q.latitudo, &q.altitudo);
    bene = ambulator_electio_scaenam_pingere(cursus->electionis_scaena,
        cursus->pro.sp, cursus->pro.index, &q);
    nota = piscina_notare(cursus->piscina);
    tabula_pixelorum_vacare(cursus->artium.scriptura, ZEPHYRUM);
    ambulator_electio_pingere(cursus->electio, cursus->artium.scriptura,
        cursus->piscina);
    (vacuum)pictrix_tabulam_pingere(cursus->pro.pictrix,
        cursus->artium.scriptura, VERUM);
    piscina_reficere(cursus->piscina, nota);
    _velum_pingere(cursus);
    redde bene;
}

/* conclave sub luce huius horae oppidi, et velum */
interior b32
_conclave_pingere (
    Cursus* cursus)
{
    constans OppidumConclave* q  = &cursus->conclavia[
        cursus->conclavis_index];
              ConclaveStatus  s;
          StereometriaVector  ad = stereometria_vector(-0.45f, 0.95f,
              0.8f);
                         f32  d_x = (f32)q->d_x
                             / (f32)OPPIDUM_RETIS_DIRECTIO;
                         f32  d_z = (f32)q->d_z
                             / (f32)OPPIDUM_RETIS_DIRECTIO;
                         f32  claritas;
                         s32  via = _lumen_electum(cursus, &claritas);
                         b32  bene;

    ambulator_conclave_lumen_ponere(cursus->conclave, via, claritas);
    memset(&s, ZEPHYRUM, magnitudo(s));
    s.foris = statua_pictrix_lux_ordinaria();
    si (cursus->horologium)
    {
        DiurnumStatus dies = diurnum_status(cursus->hora);

        s.foris        = dies.lux;
        ad             = dies.ad_lucem;
        s.obscuritas   = dies.nox ? 1.0f : (0.35f - dies.elevatio)
            / 0.35f;
        s.obscuritas   = s.obscuritas < 0.0f ? 0.0f : s.obscuritas > 1.0f
            ? 1.0f : s.obscuritas;
    }
    _auram_in_lucem(cursus, &s.foris);
    s.viget   = q->locus < ZEPHYRUM
        || cursus->munia->munia->loci[q->locus].viget;
    s.tempus  = (f32)((f64)(_nunc(cursus) - cursus->tempus.ludi_initium)
        / 1000.0);
    bene = ambulator_conclave_pingere(cursus->conclave,
        cursus->pro.pictrix, cursus->pro.index, &s, stereometria_vector(
        ad.x * d_z - ad.z * d_x, ad.y, ad.x * d_x + ad.z * d_z));
    cursus->numeri = *ambulator_conclave_numeri(cursus->conclave);
    _velum_pingere(cursus);
    cursus->quadra_machinae++;
    si (cursus->conclavis_mensurandum)
    {
        cursus->conclavis_mensurandum = FALSUM;
        imprimere("ambulator: conclave: intus\n");
        imprimere("ambulator: conclave: ab ianua tacta ad quadrum primum"
            " intus %ld ms (velum %.0f ms)\n",
            (longus)(fenestra_tempus_ms() - cursus->conclavis_initium),
            (duplex)VELI_OSTII * 1000.0);
    }
    redde bene;
}

/* quadrum per machinam, sine praesentatione: fundus, scaena (si
 * pictor machinae), tabula superposita cum mixtione */
interior b32
_per_machinam_pingere (
    Cursus* cursus)
{
    f32 hora;

    si (!pictrix_quadrum_incipere(cursus->pro.pictrix, color_ad_pixelum(
        thema_color(COLOR_BACKGROUND))))
    {
        redde FALSUM;
    }
    si (cursus->quadri_tempus)
    {
        pictrix_horologium_incipere(cursus->pro.pictrix,
            HOROLOGIUM_QUADRI);
    }
    si (cursus->in_horto)
    {
        i32 latitudo;
        i32 altitudo;

        pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
        redde hortum_pingere(cursus->hortus, cursus->pro.index,
            latitudo, altitudo);
    }
    si (cursus->in_electione)
    {
        redde _electionem_pingere(cursus);
    }
    si (cursus->in_hypogeo)
    {
        b32 bene = ambulator_hypogeum_pingere(cursus->hypogeum,
            cursus->pro.pictrix, cursus->pro.index);

        _defectus_hypogei_curare(cursus);
        redde bene;
    }
    si (cursus->in_conclavi)
    {
        redde _conclave_pingere(cursus);
    }
    hora = cursus->hora;
    si (ambulator_pernox_sedet(&cursus->pernox))
    {
        cursus->hora = cursus->pernox.pernox.hora;
    }
    _scaenam_pingere(cursus);
    cursus->hora = hora;
    si (cursus->graphum)
    {
        commentarius_graphum_pingere(cursus->commentarius,
            cursus->tabula);
    }
    pictrix_horologium_incipere(cursus->pro.pictrix,
        HOROLOGIUM_TABULAE);
    pictrix_tabulam_pingere(cursus->pro.pictrix, cursus->tabula, VERUM);
    ambulator_artes_pingere(&cursus->artium,
        &cursus->possessiones.artes, cursus->pro.pictrix);
    si (cursus->chartae_visus.apertio > 0.0f)
    {
        i32 latitudo;
        i32 altitudo;

        pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
        charta_visum_pingere(&cursus->chartae_visus,
            cursus->charta_insulae.viva, latitudo, altitudo);
    }
    ambulator_rotam_pingere(&cursus->rota, cursus->pro.pictrix);
    ambulator_pernoctem_pingere(&cursus->pernox, cursus->pro.pictrix);
    _velum_pingere(cursus);
    pictrix_horologium_finire(cursus->pro.pictrix, HOROLOGIUM_TABULAE);
    redde VERUM;
}

/* tempus quadri totius a machina responsum */
interior vacuum
_quadri_tempus_legere (
    Cursus* cursus)
{
    f64 ms;

    si (!cursus->quadri_tempus || !cursus->quadri_ms)
    {
        redde;
    }
    ms = pictrix_horologium_ms(cursus->pro.pictrix, HOROLOGIUM_QUADRI);
    si (ms > 0.0 && ++cursus->quadri_lecta > QUADRI_INITIUM
        && cursus->quadri_numerus < QUADRI_TEMPORA)
    {
        cursus->quadri_ms[cursus->quadri_numerus++] = (f32)ms;
    }
}

interior integer
_tempora_conferre (
    constans vacuum* a,
    constans vacuum* b)
{
    f32 x = *(constans f32*)a;
    f32 y = *(constans f32*)b;

    redde x < y ? -1 : x > y ? 1 : 0;
}

interior vacuum
_quadri_tempus_notare (
    Cursus* cursus)
{
    duplex summa = 0.0;
       i32 n = cursus->quadri_numerus;
       i32 k;

    si (n == ZEPHYRUM)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        summa += (duplex)cursus->quadri_ms[k];
    }
    per (k = ZEPHYRUM; cursus->quadri_singuli && k < n; k++)
    {
        imprimere("quadrum %u %.2f\n", (insignatus integer)k,
            (duplex)cursus->quadri_ms[k]);
    }
    qsort(cursus->quadri_ms, n, magnitudo(f32), _tempora_conferre);
    imprimere("ambulator: quadrum totum: quadra %u, medium %.3f ms,"
        " mediana %.3f, nonagesima nona %.3f, maximum %.3f\n",
        (insignatus integer)n, summa / (duplex)n,
        (duplex)cursus->quadri_ms[n / II],
        (duplex)cursus->quadri_ms[n * 99u / C],
        (duplex)cursus->quadri_ms[n - I]);
}

/* bullae ultimae super omnia; "Simple" idem est ac clavis F3 */
interior vacuum
_tactum_pingere (
    Cursus* cursus)
{
    i32 latitudo = ZEPHYRUM;
    i32 altitudo = ZEPHYRUM;

    si (cursus->tactus.tuber_petitum)
    {
        cursus->tactus.tuber_petitum = FALSUM;
        _tuber_vertere(cursus);
    }
    fenestra_obtinere_magnitudinem(cursus->pro.fenestra, &latitudo,
        &altitudo);
    ambulator_tactum_pingere(&cursus->tactus, latitudo, altitudo,
        cursus->piscina);
}

interior vacuum
_mensuram_notare (
    Cursus* cursus)
{
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;

    ambulator_mensuram_addere(&cursus->mensura, fenestra_tempus_ms(),
        cursus->quadri_tempus ? pictrix_horologium_ms(
            cursus->pro.pictrix, HOROLOGIUM_QUADRI) : -1.0,
        cursus->tuber, c->x, c->z);
}

/* quadrum per machinam et praesentatio. Petitio imaginis hic
 * respondetur, ANTE praesentationem */
interior vacuum
_per_machinam_praesentare (
    Cursus* cursus)
{
    f64 ms;

    si (!_per_machinam_pingere(cursus))
    {
        redde;
    }
    cursus->census.quadra++;       /* petitio quadrum hoc poscit */
    _petitioni_respondere(cursus);
    _capturam_curare(cursus);
    cursus->census.quadra--;
    si (cursus->quadri_tempus)
    {
        pictrix_horologium_finire(cursus->pro.pictrix,
            HOROLOGIUM_QUADRI);
    }
    _tactum_pingere(cursus);
    (vacuum)pictrix_praesentare(cursus->pro.pictrix);
    _quadri_tempus_legere(cursus);
    _mensuram_notare(cursus);
    ms = pictrix_horologium_ms(cursus->pro.pictrix, HOROLOGIUM_TABULAE);
    si (ms >= 0.0)
    {
        /* in conclavi tabula non pingitur: horologium vetus manet */
        cursus->ms_tabulae += cursus->in_conclavi ? 0.0 : ms;
        si (cursus->pictor == PICTOR_LUCIS)
        {
            PictrixOrdo* ordo = statua_pictrix_ordo(cursus->pro.sp);
                    i32  k;

            per (k = ZEPHYRUM; k < TRANSITUS_LUCIS; k++)
            {
                ms = pictrix_ordo_transitus_ms(ordo, k);
                ms = ms > 0.0 ? ms : 0.0;
                cursus->ms_transituum[k] += ms;
                cursus->ms_machinae += ms;
            }
        }
        alioquin
        {
            ms = pictrix_horologium_ms(cursus->pro.pictrix,
                STATUA_PICTRIX_HOROLOGIUM);
            cursus->ms_machinae += ms > 0.0 ? ms : 0.0;
        }
        cursus->mensurae++;
    }
}

/* tempus ab initio quadri ad initium sequentis, intus et foris
 * seorsum: ostendit an conclave ipsum an transitus tardet */
interior vacuum
_loci_tempus_numerare (
    Cursus* cursus,
       s64  nunc)
{
    i32 k   = cursus->in_conclavi ? I : ZEPHYRUM;
    s64 ms  = nunc - cursus->loci_ante;

    si (cursus->conclavis_introitus > ZEPHYRUM && cursus->loci_ante)
    {
        cursus->loci_quadra[k]++;
        cursus->loci_ms[k]       += ms;
        cursus->loci_tarda[k]    += ms > L ? I : ZEPHYRUM;
        cursus->loci_maximum[k]  = ms > cursus->loci_maximum[k] ? ms
            : cursus->loci_maximum[k];
    }
    cursus->loci_ante = nunc;
}

interior vacuum
_loci_tempora_notare (
    constans Cursus* cursus)
{
    i32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        si (cursus->loci_quadra[k] > ZEPHYRUM)
        {
            imprimere("ambulator: conclavia: %s quadra %u, medium %.1f"
                " ms, longissimum %ld ms, ultra 50 ms %u\n", k
                ? "intus" : "foris",
                (insignatus integer)cursus->loci_quadra[k],
                (duplex)cursus->loci_ms[k]
                    / (duplex)cursus->loci_quadra[k],
                (longus)cursus->loci_maximum[k],
                (insignatus integer)cursus->loci_tarda[k]);
        }
    }
}

/* quadrum unum, si quid mutatum: pulsus, pictio, praesentatio
 * (fenestra NIHIL = nulla) */
interior vacuum
_quadrum (
      Cursus* cursus,
    Fenestra* fenestra,
         b32  eventa)
{
    s64 ante             = fenestra_tempus_ms();
    s64 nunc             = _nunc(cursus);
    s64 praesentationis  = ZEPHYRUM;

    b32 stat             = cursus->in_hypogeo || cursus->in_electione
        || cursus->in_conclavi;

    _loci_tempus_numerare(cursus, ante);
    si (cursus->quadri_singuli)
    {
        /* quadrum quod homo ut haesitationem sentiat */
        si (cursus->quadri_ante && ante - cursus->quadri_ante
            > QUADRUM_LONGUM)
        {
            imprimere("quadrum longum post %u: %ld ms, nox %.2f\n",
                (insignatus integer)cursus->quadri_lecta,
                (longus)(ante - cursus->quadri_ante),
                (duplex)cursus->lumina.nox);
        }
        cursus->quadri_ante = ante;
    }
    commentarius_incipere(cursus->notae, "picturam curare");
    _picturam_curare(cursus);
    _lumen_hypogei_curare(cursus);
    commentarius_finire(cursus->notae);
    si (   !stat
        && !ludus_fenestra_pingendum(cursus->ludus, eventa, nunc))
    {
        redde;
    }
    si (!stat)
    {
        commentarius_incipere(cursus->notae, "tabulam componere");
        ludus_quadrum(cursus->ludus, nunc);
        commentarius_finire(cursus->notae);
    }
    si (fenestra && cursus->pro.pictrix)
    {
        s64 t = fenestra_tempus_ms();

        _per_machinam_praesentare(cursus);
        praesentationis = fenestra_tempus_ms() - t;
    }
    alioquin si (fenestra)
    {
        s64 t = fenestra_tempus_ms();

        fenestra_praesentare_pixela(fenestra, cursus->tabula);
        praesentationis = fenestra_tempus_ms() - t;
    }
    quadrorum_census_addere(&cursus->census,
        fenestra_tempus_ms() - ante, praesentationis);
}

/* baculus fictus: conexio, deinde inclinatio plena quae in orbem it */
interior vacuum
_ficte_movere (
    Cursus* cursus)
{
    ModeramenNotitia n;

    moderamen_fictum_orbis(cursus->census.quadra, &n);
    ambulator_notitiam_accipere(&cursus->ambulator, &n);
}

/* acies longe: valor 0 .. 1 tempore quadri ad metam movetur, deinde
 * lenitur (initium et finis molles) */
interior f32
_aciem_longe_movere (
    Cursus* cursus)
{
    s64 nunc   = _nunc(cursus);
    f32 gradus = cursus->longe_ms
        ? (f32)(nunc - cursus->longe_ms) / 1000.0f / ACIES_LONGE_MORA
        : 0.0f;
    b32 petita = (cursus->longe_tenta && !cursus->visor.promptum)
        || cursus->longe_clavis;
    f32 p;

    cursus->longe_ms = nunc;
    si (gradus > 1.0f)
    {
        gradus = 1.0f;
    }
    cursus->longe += petita ? gradus : -gradus;
    si (cursus->longe > 1.0f)
    {
        cursus->longe = 1.0f;
    }
    si (cursus->longe < 0.0f)
    {
        cursus->longe = 0.0f;
    }
    p = cursus->longe;
    redde p * p * (3.0f - 2.0f * p);
}

/* ==================================================
 * Manus ficta (-ficta): series aut itinerarium
 * ================================================== */

/* quid nunc in schirmo sit, verbo uno */
interior constans character*
_scaenae_titulus (
    constans Cursus* cursus)
{
    si (cursus->in_horto)
    {
        redde "hortus";
    }
    si (cursus->in_electione)
    {
        redde cursus->electio_intrat
            || cursus->electio_ponit != ZEPHYRUM ? "velum" : "electio";
    }
    si (cursus->in_hypogeo)
    {
        redde "hypogeum";
    }
    si (cursus->veli_status != VELUM_NULLUM)
    {
        redde "velum";
    }
    si (cursus->in_conclavi)
    {
        redde "conclave";
    }
    si (cursus->artium.arbor.patet)
    {
        redde "artes";
    }
    si (ambulator_stelae_tenet(&cursus->stelae))
    {
        redde "lapis";
    }
    si (cursus->chartae_visus.patet)
    {
        redde "charta";
    }
    si (cursus->pernox.pernox.status == PERNOX_ROGAT)
    {
        redde "quaestio";
    }
    si (ambulator_pernox_tenet(&cursus->pernox))
    {
        redde "castra";
    }
    si (rota_patet(&cursus->rota.rota))
    {
        redde "rota";
    }
    si (_index_patet(cursus))
    {
        redde "index";
    }
    redde _in_terra(cursus) ? "terra" : "locus";
}

/* creatura proxima quae pugnare potest, aut NIHIL */
interior constans PugnaCreatura*
_hostis_proximus (
    constans Cursus* cursus)
{
            constans Pugna* pugna = cursus->in_hypogeo
        ? ambulator_hypogeum_pugna(cursus->hypogeum)
        : &cursus->pugna.pugna;
    constans PugnaCreatura* electa = NIHIL;
     constans PugnaAthleta* a      = &pugna->athletae[ZEPHYRUM];
                       f32  minima = 0.0f;
                       i32  k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[k];
                           f32  d = (c->x - a->x) * (c->x - a->x)
            + (c->z - a->z) * (c->z - a->z);

        si (c->adest && !c->aliena && (!electa || d < minima))
        {
            electa  = c;
            minima  = d;
        }
    }
    redde electa;
}

/* ItinerariumLudus.valor */
interior b32
_valorem_itineri (
                vacuum* datum,
    constans character* titulus,
             character* valor)
{
                       Cursus* cursus = (Cursus*)datum;
           constans MundusLatusMontatio* m = &cursus->ambulator.latus;
           constans Possessiones* p = &cursus->possessiones;
           constans HarenaLuminisNumeri* lumen = cursus->hypogeum
        ? ambulator_hypogeum_luminis_numeri(cursus->hypogeum) : NIHIL;
           constans Pugna* pugna = cursus->in_hypogeo
        ? ambulator_hypogeum_pugna(cursus->hypogeum)
        : &cursus->pugna.pugna;
    structura {
        constans character* titulus;
                       f64  valor;
    } numeri[XXV];
    i32 n = ZEPHYRUM;
    i32 k;

#define NUMERUM_DARE(t, v) \
    (numeri[n].titulus = (t), numeri[n].valor = (f64)(v), n++)

    si (strcmp(titulus, "scaena") == ZEPHYRUM)
    {
        strcpy(valor, _scaenae_titulus(cursus));
        redde VERUM;
    }
    si (strcmp(titulus, "persona") == ZEPHYRUM)
    {
        sprintf(valor, "%.31s", p->persona);
        redde VERUM;
    }
    NUMERUM_DARE("locus_x", m->lusor.corpus.x);
    NUMERUM_DARE("locus_y", m->lusor.corpus.y);
    NUMERUM_DARE("locus_z", m->lusor.corpus.z);
    NUMERUM_DARE("in_aere", m->lusor.corpus.in_aere ? I : ZEPHYRUM);
    NUMERUM_DARE("hora", cursus->hora);
    NUMERUM_DARE("dies", cursus->dies_acti);
    NUMERUM_DARE("tempus_anni", cursus->tempus_anni);
    NUMERUM_DARE("quadra_quieta", cursus->quadra_quieta);
    NUMERUM_DARE("saltus", cursus->saltus_pendet ? I : ZEPHYRUM);
    NUMERUM_DARE("saltus_fractus", cursus->saltus_fractus ? I
        : ZEPHYRUM);
    NUMERUM_DARE("nummi", p->peculium.nummi);
    NUMERUM_DARE("dies_servatus", p->tempus.dies);
    NUMERUM_DARE("solum", cursus->in_hypogeo
        ? harena_descensus_profunditas(ambulator_hypogeum_descensus(
            cursus->hypogeum)) : ZEPHYRUM);
    NUMERUM_DARE("lumen_fontes", lumen ? lumen->fontes : ZEPHYRUM);
    NUMERUM_DARE("lumen_electi", lumen ? lumen->electi : ZEPHYRUM);
    NUMERUM_DARE("corda", pugna->athletae[ZEPHYRUM].vita);
    NUMERUM_DARE("hostes", _hostis_proximus(cursus) ? I : ZEPHYRUM);
    NUMERUM_DARE("sermo", (cursus->sermones.valet
        && (cursus->sermones.sermo.solus.vox
        || cursus->sermones.sermo.colloquium.vox))
        || (cursus->sermo.valet && cursus->sermo.linea != SERMO_NULLA)
        ? I : ZEPHYRUM);
    NUMERUM_DARE("charta_licet", _charta_licet(cursus) ? I : ZEPHYRUM);
    NUMERUM_DARE("velum", cursus->veli_status);
    NUMERUM_DARE("nox_acta", cursus->pernox.pernox.status);
    NUMERUM_DARE("volat", ambulator_aliger_tenet(&cursus->aliger) ? I
        : ZEPHYRUM);
    NUMERUM_DARE("in_unda", ambulator_unda_tenet(&cursus->unda) ? I
        : ZEPHYRUM);
    NUMERUM_DARE("pugnatur", cursus->pugna_valet
        && ambulator_pugna_pugnatur(&cursus->pugna) ? I : ZEPHYRUM);
#undef NUMERUM_DARE
    per (k = ZEPHYRUM; k < n; k++)
    {
        si (strcmp(numeri[k].titulus, titulus) == ZEPHYRUM)
        {
            sprintf(valor, "%.2f", numeri[k].valor);
            redde VERUM;
        }
    }
    redde FALSUM;
}

#define ANTRI_FORAS   8.0f     /* a limine: via ante portam */
#define ANTRI_INTRA   -1.5f    /* post tenebras: nemo eo pervenit nisi
                                * per portam */
#define DOMUS_FORAS   3.0f
#define DOMUS_INTRA   -1.0f

/* ItinerariumLudus.locus: scala (hypogei), ianua (conclavis); os antri et ianua domus
 * proxima: "antrum_foras", "antrum_intra", "domus_foras",
 * "domus_intra"; "hostis", "mercator", "vicanus" proximi */
interior b32
_locum_itineri (
                vacuum* datum,
    constans character* titulus,
                   f32* x,
                   f32* z)
{
                          Cursus* cursus = (Cursus*)datum;
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
                             b32  intra  = strstr(titulus, "_intra")
        != NIHIL;
                             f32  minima = 0.0f;
                             b32  notus  = FALSUM;
                             s32  k;

    si (strcmp(titulus, "scala") == ZEPHYRUM)
    {
        constans HarenaHypogeum* h;

        si (!cursus->in_hypogeo)
        {
            redde FALSUM;
        }
        h = &ambulator_hypogeum_descensus(cursus->hypogeum)->hypogeum;
        harena_hypogeum_medium(h, h->solum.scala, x, z);
        redde VERUM;
    }
    si (strcmp(titulus, "ianua") == ZEPHYRUM)
    {
        si (!cursus->in_conclavi)
        {
            redde FALSUM;
        }
        ambulator_conclave_ianua(cursus->conclave, x, z);
        redde VERUM;
    }
    si (   strcmp(titulus, "antrum_foras") == ZEPHYRUM
        || strcmp(titulus, "antrum_intra") == ZEPHYRUM)
    {
        constans Antrum* os = antra_proximum(&cursus->antra.antra,
            c->x, c->z);
                    f32 longe = intra ? ANTRI_INTRA : ANTRI_FORAS;

        si (!cursus->antra.valet || !os)
        {
            redde FALSUM;
        }
        *x = os->x + os->foras_x * longe;
        *z = os->z + os->foras_z * longe;
        redde VERUM;
    }
    si (strcmp(titulus, "hostis") == ZEPHYRUM)
    {
        constans PugnaCreatura* h = _hostis_proximus(cursus);

        si (!h)
        {
            redde FALSUM;
        }
        *x = h->x;
        *z = h->z;
        redde VERUM;
    }
    si (strcmp(titulus, "mercator") == ZEPHYRUM)
    {
        constans Castra* castra = cursus->castra.valet
            ? castra_proxima(&cursus->castra.index, c->x, c->z)
            : NIHIL;

        si (!castra)
        {
            redde FALSUM;
        }
        *x = castra->x;
        *z = castra->z;
        redde VERUM;
    }
    si (strcmp(titulus, "vicanus") == ZEPHYRUM)
    {
        constans IncolaVita* vita = cursus->vicani.vita;

        per (k = ZEPHYRUM; vita && k < vita->incolarum; k++)
        {
            constans VitaIncola* q = &vita->incolae[k];
                            f32  d = (c->x - q->x) * (c->x - q->x)
                + (c->z - q->z) * (c->z - q->z);

            si (!notus || d < minima)
            {
                minima  = d;
                notus   = VERUM;
                *x      = q->x;
                *z      = q->z;
            }
        }
        redde notus;
    }
    si (   strcmp(titulus, "domus_foras") != ZEPHYRUM
        && strcmp(titulus, "domus_intra") != ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < cursus->conclaviorum; k++)
    {
        constans OppidumConclave* q = &cursus->conclavia[k];
                             f32  longe = (intra ? DOMUS_INTRA
            : DOMUS_FORAS) / (f32)OPPIDUM_RETIS_DIRECTIO;
                             f32  p[III];
                             f32  d;

        oppidum_retis_locus(&cursus->oppidum, q->x, q->y, q->z, p);
        d = (c->x - p[ZEPHYRUM]) * (c->x - p[ZEPHYRUM])
            + (c->z - p[II]) * (c->z - p[II]);
        si (!notus || d < minima)
        {
            minima  = d;
            notus   = VERUM;
            *x      = p[ZEPHYRUM] + (f32)q->d_x * longe;
            *z      = p[II] + (f32)q->d_z * longe;
        }
    }
    redde notus;
}

/* ItinerariumLudus.persona */
interior b32
_personam_itineri (
                vacuum* datum,
    ItinerariumPersona* p)
{
                 Cursus* cursus = (Cursus*)datum;
    constans MundusLusor* l = &cursus->ambulator.latus.lusor;
                    f64  gyrus  = (f64)(l->oculus_liber ? l->oculi_gyrus
        : MUNDUS_GYRUS);

    p->x = l->corpus.x;
    p->z = l->corpus.z;
    si (cursus->in_hypogeo)
    {
        constans PugnaAthleta* a = &ambulator_hypogeum_pugna(
            cursus->hypogeum)->athletae[ZEPHYRUM];

        p->x = a->x;
        p->z = a->z;
        harena_directio_mundi(1.0f, 0.0f, &p->dextra_x, &p->dextra_z);
        harena_directio_mundi(0.0f, 1.0f, &p->sursum_x, &p->sursum_z);
        redde VERUM;
    }
    si (cursus->in_conclavi)
    {
        StereometriaVector v = ambulator_conclave_locus(
            cursus->conclave);

        p->x   = v.x;
        p->z   = v.z;
        gyrus  = (f64)ambulator_conclave_gyrus(cursus->conclave);
    }
    /* ut mundus_lusor_intentum */
    gyrus        *= (f64)STEREOMETRIA_PI / 180.0;
    p->dextra_x   = (f32)cos(gyrus);
    p->dextra_z   = (f32)sin(gyrus);
    p->sursum_x   = (f32)sin(gyrus);
    p->sursum_z   = -(f32)cos(gyrus);
    redde !cursus->in_electione;
}

/* quid itinerarium hoc quadro iubeat; lectio in @lectio */
interior vacuum
_itinerarium_agere (
             Cursus* cursus,
    ModeramenLectio* lectio)
{
     ItinerariumLudus ludus;
    ItinerariumIussum iussum;

    ludus.datum    = cursus;
    ludus.valor    = _valorem_itineri;
    ludus.locus    = _locum_itineri;
    ludus.persona  = _personam_itineri;
    itinerarium_gradi(cursus->itinerarium, &ludus, _nunc(cursus),
        &iussum);
    *lectio = iussum.lectio;
    si (iussum.saltus && _in_terra(cursus))
    {
        _saltum_incipere(cursus, iussum.saltus_x, iussum.saltus_z);
    }
    si (iussum.imago)
    {
        sprintf(cursus->itineris_imago, "%.59s", iussum.imago);
    }
    si (iussum.clavis_adest)
    {
        _eventum_tractare(cursus, &iussum.clavis);
    }
    si (itinerarium_finitum(cursus->itinerarium))
    {
        cursus->fenestra_clausa     = VERUM;
        cursus->ambulator.exeundum  = VERUM;
    }
}

/* quadrum gradus huius iam pictum est: denuo, sine praesentatione */
interior vacuum
_itineris_imaginem_scribere (
    Cursus* cursus)
{
    constans character* directorium = cursus->acta ? cursus->acta
        : ROGATIONUM_DIRECTORIUM;
             character  via[VIA_MAXIMA];

    si (!cursus->itineris_imago[ZEPHYRUM])
    {
        redde;
    }
    sprintf(via, "%.800s/%s.png", directorium, cursus->itineris_imago);
    cursus->itineris_imago[ZEPHYRUM] = '\0';
    si (   !filum_directorium_creare_si_necesse(directorium)
        || (cursus->pro.pictrix && !_per_machinam_pingere(cursus))
        || !_imaginem_scribere(cursus, via))
    {
        fprintf(stderr, "ambulator: imago '%s' scribi non potest\n",
            via);
    }
}

/* -ficta @VIA. FALSUM: plagula deest aut prava */
interior b32
_itinerarium_parare (
                Cursus* cursus,
    constans character* ficta)
{
    chorda textus;
       i32 linea = ZEPHYRUM;

    si (!ficta || ficta[ZEPHYRUM] != '@')
    {
        redde VERUM;
    }
    textus               = filum_legere_totum(ficta + I,
        cursus->piscina);
    cursus->itinerarium  = itinerarium_legere(cursus->piscina, textus,
        &linea);
    si (!cursus->itinerarium)
    {
        fprintf(stderr, "ambulator: itinerarium '%s': %s %u\n",
            ficta + I, linea ? "linea prava" : "gradus nulli",
            (insignatus integer)linea);
    }
    redde cursus->itinerarium != NIHIL;
}

#define MANUBRIUM_FICTUM  1000u    /* nullus fons verus tot habet */

/* manus ficta in anulum moderaminis veri scribit: cetera facit via
 * vera (_moderamina_haurire), ergo quod homini valet et hic valet */
interior vacuum
_fictam_agere (
    Cursus* cursus)
{
    ModeramenNotitia n;
     ModeramenCaptum captum;

    si (!moderamen_fictum_legere(&cursus->fictum, _nunc(cursus), &n))
    {
        redde;
    }
    si (cursus->itinerarium)
    {
        _itinerarium_agere(cursus, &n.lectio);
    }
    memset(&captum, ZEPHYRUM, magnitudo(captum));
    captum.tempus_ms  = _nunc(cursus);
    captum.manubrium  = MANUBRIUM_FICTUM;
    captum.genus      = MODERAMEN_NOTITIA_MUTATA;
    captum.lectio     = n.lectio;
    si (n.genus == MODERAMEN_NOTITIA_CONEXA)
    {
        captum.genus = MODERAMEN_NOTITIA_CONEXA;
        (vacuum)moderamen_accipere(&cursus->pro.moderamen, &captum);
        captum.genus = MODERAMEN_NOTITIA_MUTATA;
    }
    (vacuum)moderamen_accipere(&cursus->pro.moderamen, &captum);
    _moderamina_haurire(cursus);
}

interior b32
_fumare (
    Cursus* cursus,
       s64  quadra,
       i32  altitudo)
{
    s64 k;

    horologium_ludi_fingere(&cursus->tempus);
    cursus->tabula = tabula_pixelorum_creare_nuda(cursus->piscina,
        altitudo * XVI / IX, altitudo);
    si (!cursus->tabula || !_aedificare(cursus))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < quadra; k++)
    {
        _ficte_movere(cursus);
        horologium_ludi_fictum_promovere(&cursus->tempus);
        _personam_promovere(cursus);
        _quadrum(cursus, NIHIL, VERUM);
        _petitioni_respondere(cursus);
    }
    redde VERUM;
}

/* Redde: VERUM si quid acceptum est */


/* ==================================================
 * Hypogea sub antris
 * ================================================== */

/* persona per portam in tenebras it: velum clauditur, sub nigro
 * _hypogeum_intrare. In probationibus prope stare satis est */
interior b32
_os_curare (
    Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;
           constans MundusCorpus* c = &m->lusor.corpus;
                 constans Antrum* os;

    si (   !_in_terra(cursus) || mundus_latus_intus(m)
        || cursus->saltus_pendet
        || ambulator_unda_tenet(&cursus->unda)
        || ambulator_aliger_tenet(&cursus->aliger)
        || cursus->veli_status != VELUM_NULLUM)
    {
        redde FALSUM;
    }
    os = cursus->antrorum_modus > I && cursus->census.quadra > XXX
        ? ambulator_antra_propinquum(&cursus->antra, c->x, c->y, c->z)
        : ambulator_antra_transitum(&cursus->antra, c->x, c->y, c->z);
    si (!os)
    {
        redde FALSUM;
    }
    cursus->intrandi_os  = *os;
    cursus->intrandum    = VERUM;
    cursus->veli_status  = VELUM_CLAUDITUR;
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

/* ante os ponitur, tergo ad portam: gradus proximus non statim iterum
 * introit */
interior vacuum
_ante_os_ponere (
    Cursus* cursus)
{
    constans Antrum* os  = &cursus->intrandi_os;
        MundusLusor* l   = &cursus->ambulator.latus.lusor;
                f32  longe;

    per (longe = FORAS_LONGE; longe > 1.0f; longe -= 0.4f)
    {
        si (mundus_corpus_ponere(&l->mundus, &l->corpus,
            os->x + os->foras_x * longe, os->z + os->foras_z * longe))
        {
            l->corpus.facies = (f32)(atan2((f64)os->foras_x,
                (f64)os->foras_z) * 180.0 / 3.14159265358979);
            si (l->corpus.facies < 0.0f)
            {
                l->corpus.facies += 360.0f;
            }
            redde;
        }
    }
}

/* quid in charta huius mundi notum sit; mundus alius: NIHIL */
interior ChartaMemoria*
_chartae_memoria (
    Cursus* cursus)
{
    redde cursus->mundus_communis == AMBULATOR_MUNDUS_NOVUS
        ? &cursus->possessiones.charta_insulae
        : cursus->mundus_communis == AMBULATOR_MUNDUS_VETUS
        ? &cursus->possessiones.charta : NIHIL;
}

/* quod lusor habet in plagulam, si quid mutatum est */
interior vacuum
_possessiones_condere (
    Cursus* cursus)
{
    ChartaMemoria* charta = _chartae_memoria(cursus);

    si (charta && cursus->servatae)
    {
        ambulator_chartam_condere(&cursus->charta_insulae, charta);
    }
    si (!possessiones_servare(cursus->servatae, &cursus->possessiones,
        (s64)hora_hybrida_physica()))
    {
        _notare(cursus, "possessiones scribi non potuerunt");
    }
}

/* locus personae cum possessionibus servandus */
interior vacuum
_locum_notare (
    Cursus* cursus,
       f32  x,
       f32  z)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;

    si (!cursus->mundus_communis || !cursus->servatae)
    {
        redde;
    }
    ambulator_mundi_locum_notare(cursus->mundus_communis,
        &cursus->possessiones, x, z, (s32)m->lusor.oculi_gyrus,
        cursus->oppidi_onus.locus && ambulator_oppidum_distantia(
            &cursus->oppidi_onus, x, z) <= 0.0f);
}

/* quoque quadro, ubi persona in solo stat. In aere, muro, aqua, antro:
 * locus prior manet; qui volat solum tutum sub se notat */
/* servatum altitudinem non habet: in oppido locus tantum notatur unde eadem
 * altitudo redit. Qui in tecto aut sub fornice alio strato stat, eum
 * servatum in via proxima ubi modo stetit reddit */
interior b32
_locus_redibit (
    constans Cursus* cursus,
                f32  x,
                f32  z)
{
    constans MundusLusor* l = &cursus->ambulator.latus.lusor;
                     f32  y = 0.0f;

    si (   !cursus->oppidi_onus.locus
        || ambulator_oppidum_distantia(&cursus->oppidi_onus, x, z)
            > 0.0f)
    {
        redde VERUM;
    }
    redde mundus_solum_stare(l->mundus.solum, x, z, l->corpus.radius)
        && mundus_solum_altitudo(l->mundus.solum, x, z, &y)
        && y - l->corpus.y < 0.6f && l->corpus.y - y < 0.6f;
}

interior vacuum
_locum_curare (
    Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;
           constans MundusCorpus* c = &m->lusor.corpus;
                             f32  x = c->x;
                             f32  z = c->z;

    si (   !_in_terra(cursus) || mundus_latus_intus(m)
        || cursus->in_electione || cursus->in_hypogeo
        || cursus->intrandum || cursus->saltus_pendet)
    {
        redde;
    }
    si (ambulator_aliger_tenet(&cursus->aliger)
        ? ambulator_aliger_solum_tutum(&cursus->aliger, &x, &z)
        : (   c->status == MUNDUS_STATUS_QUIES
            || c->status == MUNDUS_STATUS_AMBULAT
            || c->status == MUNDUS_STATUS_CURRIT))
    {
        si (ambulator_aliger_tenet(&cursus->aliger)
            || _locus_redibit(cursus, x, z))
        {
            _locum_notare(cursus, x, z);
        }
    }
}

/* quoque quadro, postquam dies personae positus est: dies mundi in
 * possessiones. Velo moto exspectatur: tempus anni nondum mutatum est.
 * Dies novus aut tempus novum statim in plagulam it */
interior vacuum
_diem_curare (
    Cursus* cursus)
{
    PossessionesTempus* t = &cursus->possessiones.tempus;
    PossessionesTempus  prior;
         AmbulatorDies  dies;

    si (   !cursus->dies_redditus || !cursus->horologium
        || !cursus->servatae || !_in_terra(cursus)
        || cursus->veli_status != VELUM_NULLUM)
    {
        redde;
    }
    prior             = *t;
    dies.hora         = cursus->hora;
    dies.tempus_anni  = cursus->tempus_anni;
    dies.dies_acti    = cursus->dies_acti;
    ambulator_diem_scribere(t, &dies);
    si (   prior.notus
        && (prior.dies != t->dies || prior.anni != t->anni))
    {
        _possessiones_condere(cursus);
    }
}

interior vacuum
_hypogeum_intrare (
    Cursus* cursus)
{
    AmbulatorHypogeumMores mores;

    mores.pugna        = &cursus->constitutio.pugna;
    mores.visus        = &cursus->constitutio.visus;
    mores.incolarum    = &cursus->constitutio.incolarum;
    mores.gigantis     = &cursus->constitutio.gigantis;
    mores.truces       = &cursus->constitutio.truces;
    mores.mercium      = &cursus->constitutio.mercium;
    mores.iactuum      = &cursus->constitutio.iactuum;
    mores.elementorum  = &cursus->constitutio.elementorum;
    mores.artium       = &cursus->constitutio.artes;
    si (!cursus->hypogeum && cursus->pro.pictrix)
    {
        cursus->hypogeum = ambulator_hypogeum_creare(cursus->piscina,
            cursus->pro.sp, &cursus->bibliotheca,
            cursus->sonus.apertus ? &cursus->sonus : NIHIL);
        si (cursus->hypogeum)
        {
            ambulator_hypogeum_automaton_ponere(cursus->hypogeum,
                cursus->antrorum_modus == II);
            ambulator_hypogeum_sermonem_ponere(cursus->hypogeum,
                &cursus->sermo);
        }
    }
    si (   !cursus->hypogeum
        || !ambulator_hypogeum_intrare(cursus->hypogeum,
               cursus->intrandi_os.semen,
               _index_personae(cursus), &cursus->possessiones,
               &mores))
    {
        _notare(cursus, "hypogeum parari non potest");
        redde;
    }
    _eruditionem_dare(cursus);
    unda_lusor_purgare(&cursus->unda.lusor,
        &cursus->ambulator.latus.lusor);
    ambulator_aligerum_purgare(&cursus->aliger,
        &cursus->ambulator.latus.lusor);
    ambulator_scansionem_purgare(&cursus->scansio,
        &cursus->ambulator.latus.lusor);
    mundus_latus_focus_amissus(&cursus->ambulator.latus);
    ambulator_visor_purgare(&cursus->visor);
    pugna_ictus_purgare(&cursus->ictus);
    _telum_solvere(cursus);
    cursus->longe_tenta  = FALSUM;
    /* qui intus desinit ante os incipit, non in ipso ore */
    _ante_os_ponere(cursus);
    _locum_notare(cursus, cursus->ambulator.latus.lusor.corpus.x,
        cursus->ambulator.latus.lusor.corpus.z);
    cursus->in_hypogeo   = VERUM;
    _lumen_hypogei_curare(cursus);     /* ante quadrum primum */
    cursus->velum        = 0.0f;       /* hypogeum ex tenebris venit */
    cursus->veli_status  = VELUM_NULLUM;
    _notare(cursus, "hypogeum: intus");
}

/* gradus quadri dum in hypogeo: mundus exterior stat */
interior vacuum
_hypogeum_agere (
    Cursus* cursus,
       s64  ms)
{
    constans HarenaLuminisNumeri* lumen;
                             i32  latitudo;
                             i32  altitudo;
                             b32  intus;

    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    intus = ambulator_hypogeum_agere(cursus->hypogeum, ms, latitudo,
        altitudo);
    si (harena_descensus_profunditas(ambulator_hypogeum_descensus(
        cursus->hypogeum)) != cursus->servata_profunditas)
    {
        /* solum novum: quadrum hoc iam longum est */
        cursus->servata_profunditas = harena_descensus_profunditas(
            ambulator_hypogeum_descensus(cursus->hypogeum));
        _possessiones_condere(cursus);
    }
    si (ambulator_hypogeum_artes_mutatae(cursus->hypogeum))
    {
        _possessiones_condere(cursus);
    }
    si (   cursus->antrorum_modus == III
        && ambulator_hypogeum_pugna(cursus->hypogeum)->passus > CXX)
    {
        intus = FALSUM;
    }
    si (intus)
    {
        redde;
    }
    lumen                = ambulator_hypogeum_luminis_numeri(
        cursus->hypogeum);
    si (lumen)
    {
        imprimere("ambulator: hypogeum: lumen fontes %u electi %u"
            " cellae %u structurae %u scala %.2f\n",
            (insignatus integer)lumen->fontes,
            (insignatus integer)lumen->electi,
            (insignatus integer)lumen->cellarum,
            (insignatus integer)lumen->structurae,
            (duplex)cursus->acuminis_scala);
    }
    cursus->in_hypogeo = FALSUM;
    ambulator_hypogeum_relinquere(cursus->hypogeum);
    _possessiones_condere(cursus);
    _ante_os_ponere(cursus);
    cursus->velum        = 1.0f;
    cursus->veli_status  = VELUM_APERITUR;
    si (cursus->antrorum_modus > I)
    {
        cursus->antrorum_modus = I;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    _notare(cursus, "hypogeum: foras");
}


/* ==================================================
 * Conclavia post ianuas
 * ================================================== */

#define OSTII_PARANDI        8.0f    /* ab hac distantia conclave fit */
#define OSTII_FORAS          1.5f

/* persona ante ianuam, tergo ad eam */
interior vacuum
_ante_ianuam_ponere (
    Cursus* cursus,
       s32  index)
{
    constans OppidumConclave* q = &cursus->conclavia[index];
                 MundusLusor* l = &cursus->ambulator.latus.lusor;
                         f32  d_x = (f32)q->d_x
                             / (f32)OPPIDUM_RETIS_DIRECTIO;
                         f32  d_z = (f32)q->d_z
                             / (f32)OPPIDUM_RETIS_DIRECTIO;
                         f32  p[III];
                         f32  longe;

    oppidum_retis_locus(&cursus->oppidum, q->x, q->y, q->z, p);
    per (longe = OSTII_FORAS; longe > 0.6f; longe -= 0.1f)
    {
        si (mundus_corpus_ponere(&l->mundus, &l->corpus, p[ZEPHYRUM]
            + d_x * longe, p[II] + d_z * longe))
        {
            l->corpus.facies = (f32)(atan2((f64)d_x, (f64)d_z) * 180.0
                / 3.14159265358979);
            si (l->corpus.facies < 0.0f)
            {
                l->corpus.facies += 360.0f;
            }
            redde;
        }
    }
}

interior vacuum
_ostium_tangere (
    Cursus* cursus,
       s32  index)
{
    cursus->conclavis_index     = index;
    cursus->conclave_intrandum  = VERUM;
    cursus->velum_celere        = VERUM;
    cursus->veli_status         = VELUM_CLAUDITUR;
    cursus->conclavis_initium   = fenestra_tempus_ms();
    ambulator_pingendum_ponere(&cursus->ambulator);
}

/* foris, quoque quadro: conclave propinquum paratur; persona in ianuam
 * iens intrat */
/* texturae oppidi non mutantur: semel leguntur, cum ludus incipit, ne
 * ambulans ad ianuam haereat */
interior vacuum
_texturis_conclavium_fidere (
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

interior b32
_ostium_curare (
    Cursus* cursus)
{
    constans MundusLatusMontatio* m         = &cursus->ambulator.latus;
           constans MundusCorpus* c         = &m->lusor.corpus;
                             s32  proximum  = -I;
                             f32  minima    = OSTII_PARANDI
                                 * OSTII_PARANDI;
                             f32  p[III];
                             s32  k;

    si (   cursus->conclaviorum <= ZEPHYRUM || !cursus->pro.pictrix
        || !ambulator_oppidum_adest(&cursus->oppidi_onus)
        || !_in_terra(cursus)
        || mundus_latus_intus(m) || cursus->saltus_pendet
        || ambulator_unda_tenet(&cursus->unda)
        || ambulator_aliger_tenet(&cursus->aliger)
        || cursus->veli_status != VELUM_NULLUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < cursus->conclaviorum; k++)
    {
        constans OppidumConclave* q = &cursus->conclavia[k];
                             f32  x;
                             f32  z;

        oppidum_retis_locus(&cursus->oppidum, q->x, q->y, q->z, p);
        x  = c->x - p[ZEPHYRUM];
        z  = c->z - p[II];
        si (x * x + z * z < minima)
        {
            minima    = x * x + z * z;
            proximum  = k;
        }
    }
    si (   cursus->conclavium_modus >= III && cursus->census.quadra > LX
        && (s32)cursus->conclavis_introitus < (cursus->conclavium_modus
               == IV ? I : cursus->conclaviorum))
    {
        proximum = cursus->conclavium_modus == V
            ? cursus->conclaviorum - I - (s32)cursus->conclavis_introitus
            : (s32)cursus->conclavis_introitus;
    }
    si (!cursus->conclave)
    {
        cursus->conclave = ambulator_conclave_creare(cursus->piscina,
            cursus->pro.sp, cursus->pro.pictrix,
            cursus->terra.opifices);
        si (!cursus->conclave)
        {
            cursus->conclaviorum = ZEPHYRUM;
            redde FALSUM;
        }
        _texturis_conclavium_fidere(cursus);
    }
    si (proximum < ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (ambulator_conclave_paratum(cursus->conclave) != proximum)
    {
        s64 ante = fenestra_tempus_ms();
        f32 claritas;
        s32 via = _lumen_electum(cursus, &claritas);

        ambulator_conclave_lumen_ponere(cursus->conclave, via,
            claritas);
        si (!ambulator_conclave_parare(cursus->conclave, proximum,
            &cursus->conclavia[proximum].petitio,
            &cursus->conclavis_texturae))
        {
            _notare(cursus, "conclave parari non potest");
            cursus->conclaviorum = ZEPHYRUM;
            redde FALSUM;
        }
        imprimere("ambulator: conclave %d %s: %ld ms\n",
            (integer)proximum, ambulator_conclave_paratum(
                cursus->conclave) == proximum ? "paratum" : "paratur",
            (longus)(fenestra_tempus_ms() - ante));
        redde FALSUM;
    }
    si (   cursus->conclavium_modus >= II && cursus->census.quadra > LX
        && (s32)cursus->conclavis_introitus < (cursus->conclavium_modus == II
               ? III : cursus->conclavium_modus == IV ? I
               : cursus->conclaviorum))
    {
        _ante_ianuam_ponere(cursus, proximum);
        ambulator_conclave_automaton_ponere(cursus->conclave,
            cursus->conclavium_modus == II ? 4.0f
            : cursus->conclavium_modus == IV ? 0.0f : 0.5f);
        _ostium_tangere(cursus, proximum);
        redde VERUM;
    }
    {
        constans OppidumConclave* q = &cursus->conclavia[proximum];
                             f32  corpus[III];
                             f32  x = 0.0f;
                             f32  z = 0.0f;

        oppidum_retis_locus(&cursus->oppidum, q->x, q->y, q->z, p);
        corpus[ZEPHYRUM]  = c->x;
        corpus[I]         = c->y;
        corpus[II]        = c->z;
        (vacuum)mundus_lusor_intentum(&m->lusor, &x, &z);
        si (!oppidum_conclave_intratur(q, p, corpus, x, z,
            &cursus->ostium_tacet))
        {
            redde FALSUM;
        }
    }
    _ostium_tangere(cursus, proximum);
    redde VERUM;
}

interior vacuum
_ostium_transire (
    Cursus* cursus)
{
    si (cursus->conclave_exeundum)
    {
        cursus->conclave_exeundum  = FALSUM;
        cursus->in_conclavi        = FALSUM;
        _ante_ianuam_ponere(cursus, cursus->conclavis_index);
        /* baculus adhuc tentus a domo ducit, nec statim redit; oculus
         * secundum viam, ubi locus ei est */
        {
                 MundusLusor* l = &cursus->ambulator.latus.lusor;
            MundusOculiSitus  situs = mundus_oculi_situs(
                oppidum_conclave_gyrus_foris(
                &cursus->conclavia[cursus->conclavis_index]));

            l->oculi_gyrus      = cursus->oculus_vetus ? situs.gyrus
                : mundus_oculi_gyrus_liber(&l->mundus, ZEPHYRUM,
                    l->forma.altitudo, &situs);
            l->oculi_locatus    = FALSUM;
            l->oculi_vertitur   = FALSUM;
            l->oculi_angustiae  = 0.0f;
        }
        cursus->ostium_tacet = VERUM;
        ambulator_pingendum_ponere(&cursus->ambulator);
        imprimere("ambulator: conclave: foras\n");
        _notare(cursus, "conclave: foras");
        redde;
    }
    cursus->conclave_intrandum = FALSUM;
    si (!ambulator_conclave_intrare(cursus->conclave,
        &cursus->ambulator.latus.lusor.forma))
    {
        _notare(cursus, "conclave: introitus fractus");
        redde;
    }
    unda_lusor_purgare(&cursus->unda.lusor,
        &cursus->ambulator.latus.lusor);
    ambulator_aligerum_purgare(&cursus->aliger,
        &cursus->ambulator.latus.lusor);
    mundus_latus_focus_amissus(&cursus->ambulator.latus);
    ambulator_visor_purgare(&cursus->visor);
    pugna_ictus_purgare(&cursus->ictus);
    _telum_solvere(cursus);
    cursus->longe_tenta = FALSUM;
    /* qui intus desinit ante ianuam incipit */
    _ante_ianuam_ponere(cursus, cursus->conclavis_index);
    _locum_notare(cursus, cursus->ambulator.latus.lusor.corpus.x,
        cursus->ambulator.latus.lusor.corpus.z);
    cursus->in_conclavi            = VERUM;
    cursus->conclavis_mensurandum  = VERUM;
    cursus->conclavis_introitus++;
    _notare(cursus, "conclave: intus");
}

interior vacuum
_conclave_agere (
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

/* A quae intus tenta erat (exitus) foris tacet donec solvitur */
interior vacuum
_bullam_intus_tentam_tacere (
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

/* scala tabulae ex altitudine fenestrae PRAESENTI, integra: litterae
 * eandem partem schirmi tenent. In Mac fenestra parva nascitur et
 * postea schirmum implet; scala prima servata litteras dimidias
 * reddebat */
interior vacuum
_scalam_aptare (
              Cursus* cursus,
    constans Eventus* e)
{
    s32 alta;
    s32 scala;

    si (   e->genus != EVENTUS_MUTARE_MAGNITUDINEM || !cursus->tabula
        || cursus->altitudo_petita == ZEPHYRUM)
    {
        redde;
    }
    alta   = (s32)e->datum.mutare_magnitudinem.altitudo;
    scala  = (alta + (s32)cursus->altitudo_petita / II)
        / (s32)cursus->altitudo_petita;
    cursus->tabula->scala = scala > I ? (f32)scala : 1.0f;
}

interior vacuum
_eventum_tractare (
     Cursus* cursus,
    Eventus* e)
{
    si (e->genus == EVENTUS_CLAUDERE)
    {
        cursus->fenestra_clausa     = VERUM;
        cursus->ambulator.exeundum  = VERUM;
        redde;
    }
    si (_clavem_picturae(cursus, e))
    {
        redde;
    }
    si (cursus->in_hypogeo)
    {
        ambulator_hypogeum_clavis(cursus->hypogeum, e);
        redde;
    }
    si (cursus->in_conclavi)
    {
        ambulator_conclave_clavis(cursus->conclave, e);
        redde;
    }
    si (   _clavem_electionis(cursus, e)
        || _clavem_lapidis(cursus, e)
        || _clavem_rotae(cursus, e)
        || (cursus->chartae_visus.patet
            && _clavem_chartae(cursus, e)))
    {
        redde;
    }
    si (   !cursus->artium.arbor.patet
        && ambulator_officina_clavis(&cursus->officina, e))
    {
        redde;
    }
    si (_clavem_chartae(cursus, e))
    {
        redde;
    }
    si (_clavem_artium(cursus, e))
    {
        redde;
    }
    si (_clavem_teli(cursus, e))
    {
        redde;
    }
    si (_clavem_pugnae(cursus, e))
    {
        redde;
    }
    si (_clavem_undae(cursus, e))
    {
        redde;
    }
    si (_clavem_aligeri(cursus, e))
    {
        redde;
    }
    si (   e->genus == EVENTUS_CLAVIS_DEPRESSUS
        && _clavem_pictoris(cursus,
               e->datum.clavis.runa == 'm' && _maiuscula(e)
                   ? (i32)'M' : (i32)e->datum.clavis.runa))
    {
        redde;
    }
    si (   !ambulator_eventum_accipere(&cursus->ambulator, e)
        && !_clavem_personae_tacere(cursus, e))
    {
        ludus_fenestra_tractare(cursus->ludus, e,
            _nunc(cursus));
    }
}

interior b32
_eventa_tractare (
      Cursus* cursus,
    Fenestra* fenestra)
{
    Eventus e;
        b32 eventa    = FALSUM;
        i32 latitudo  = ZEPHYRUM;
        i32 altitudo  = ZEPHYRUM;

    dum (fenestra_obtinere_eventus(fenestra, &e))
    {
        eventa = VERUM;
        fenestra_obtinere_magnitudinem(fenestra, &latitudo, &altitudo);
        si (ambulator_tactus_eventum(&cursus->tactus, &e, latitudo,
            altitudo))
        {
            perge;
        }
        _scalam_aptare(cursus, &e);
        _eventum_tractare(cursus, &e);
    }
    redde eventa;
}

/* passus fixus: claves, mus et focus NEGLEGUNTUR (homo machina
 * interim uti potest); fenestra solum claudi et mensuram suam
 * nuntiare potest, tempore ludi stampata */
interior vacuum
_eventa_fixa_tractare (
      Cursus* cursus,
    Fenestra* fenestra)
{
    Eventus e;

    fenestra_perscrutari_eventus(fenestra);
    dum (fenestra_obtinere_eventus(fenestra, &e))
    {
        si (e.genus == EVENTUS_CLAUDERE)
        {
            cursus->fenestra_clausa     = VERUM;
            cursus->ambulator.exeundum  = VERUM;
        }
        alioquin si (e.genus == EVENTUS_MUTARE_MAGNITUDINEM)
        {
            e.tempus = _nunc(cursus);
            ludus_fenestra_tractare(cursus->ludus, &e, e.tempus);
        }
    }
}

/* @retro (passus fixus): fenestra focum non rapit nec magnitudinem
 * mutari sinit */
interior b32
_fenestram_aperire (
    Cursus* cursus,
       b32  in_fenestra,
       b32  retro,
       b32  occulta)
{
    FenestraConfiguratio configuratio;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    configuratio.titulus   = "ambulator";
    configuratio.latitudo  = FENESTRA_LATITUDO;
    configuratio.altitudo  = FENESTRA_ALTITUDO;
    configuratio.vexilla   = FENESTRA_ORDINARIA | FENESTRA_CENTRATA;
    si (retro)
    {
        configuratio.vexilla = FENESTRA_CLAUDIBILIS | FENESTRA_CENTRATA
            | FENESTRA_RETRO;
    }
    si (!in_fenestra)
    {
        configuratio.vexilla |= FENESTRA_PLENA_VISIO;
    }
    si (occulta)
    {
        /* -occulta: fenestra numquam monstratur; pictrix cum meta
         * fixa in eam pingit et quadrum relegitur */
        configuratio.vexilla = FENESTRA_CLAUDIBILIS | FENESTRA_CENTRATA
            | FENESTRA_RETRO | FENESTRA_OCCULTA;
    }
    redde proscaenium_fenestram_aperire(&cursus->pro,
        cursus->piscina, &configuratio);
}

/* tabula pixelorum et ludus ipse */
interior b32
_tabulam_parare (
               Cursus* cursus,
             Fenestra* fenestra,
    constans Optiones* optiones)
{
    /* -occulta: tabula proportionem PICTURAE habet, non fenestrae */
    cursus->tabula = optiones->occulta_latitudo > ZEPHYRUM
        ? tabula_pixelorum_creare_nuda(cursus->piscina,
              (i32)(optiones->altitudo * optiones->occulta_latitudo
                  / optiones->occulta_altitudo),
              (i32)optiones->altitudo)
        : fenestra_creare_tabulam_pixelorum(cursus->piscina,
              fenestra, (i32)optiones->altitudo);
    cursus->altitudo_petita = (i32)optiones->altitudo;
    si (cursus->tabula)
    {
        _limen_parare(cursus, fenestra, optiones);
    }
    redde cursus->tabula && _aedificare(cursus);
}

interior b32
_homo_ludit (
    constans Optiones* optiones)
{
    redde optiones->occulta_latitudo == ZEPHYRUM && !optiones->ficta
        && optiones->secundae == ZEPHYRUM
        && optiones->fumus == ZEPHYRUM && !optiones->passus.activus;
}

/* hora qua incipit persona sine die servato */
interior f32
_hora_initii (
    constans Optiones* optiones)
{
    redde optiones->hora >= ZEPHYRUM
        ? (f32)optiones->hora + (f32)optiones->minuta / 60.0f : 9.0f;
}

/* mores ex optionibus: aura, ventus, umbrae, hora */
interior vacuum
_mores_ponere (
               Cursus* cursus,
    constans Optiones* optiones)
{
    cursus->acies         = (i32)optiones->acies;
    cursus->acies_vis     = (f32)optiones->acies_vis / 100.0f;
    cursus->ventus        = (f32)optiones->ventus / 100.0f;
    cursus->ventus_basis  = cursus->ventus;
    cursus->aura_coacta   = optiones->aura >= ZEPHYRUM;
    cursus->nubes_coactae = optiones->nubes >= ZEPHYRUM
        ? (f32)optiones->nubes / 100.0f : -1.0f;
    cursus->aurae_semen      = optiones->terrenum >= ZEPHYRUM
        ? (i32)optiones->terrenum : ZEPHYRUM;
    aura_initiare_morum(&cursus->aura, &cursus->constitutio.aura,
        AURA_SERENA);
    si (optiones->aura >= ZEPHYRUM)
    {
        _auram_cogere(cursus, (s32)optiones->aura, VERUM);
    }
    cursus->iussa_licent     = optiones->rogationes >= II;
    cursus->argumentorum     = optiones->argumentorum;
    cursus->argumenta        = optiones->argumenta;
    cursus->lactea           = (f32)optiones->lactea / 100.0f;
    cursus->suspicere        = (f32)optiones->suspicere;
    cursus->specula          = (f32)optiones->specula;
    cursus->transitus        = (f32)optiones->transitus;
    cursus->umbrarum_radius  = (f32)optiones->umbrae;
    cursus->picturae_radius  = (i32)optiones->radius;
    cursus->tuberis_series   = optiones->tuber;
    cursus->luminis_datum    = (s32)optiones->lumen;
    cursus->qualitas_data    = optiones->qualitas != NIHIL;
    /* ab initio: mundus plenus numquam struitur */
    cursus->tuber            = _tuber_electum(cursus);
    cursus->acuminis_scala   = 1.0f;
    /* itinerarium quoque: series non NIHIL manum fictam adesse dicit */
    moderamen_fictum_ponere(&cursus->fictum, optiones->ficta);
    cursus->pro.ficta        = optiones->ficta != NIHIL;
    cursus->nix_coacta = optiones->nix >= ZEPHYRUM
        ? (f32)optiones->nix / 100.0f : -1.0f;
    cursus->dies_ex_tabula = optiones->dies < ZEPHYRUM
        && optiones->terrenum >= ZEPHYRUM && _homo_ludit(optiones);
    si (   optiones->hora >= ZEPHYRUM || optiones->dies > ZEPHYRUM
        || cursus->dies_ex_tabula)
    {
        _horam_ponere(cursus, _hora_initii(optiones));
        cursus->dies_secundae = cursus->dies_ex_tabula
            ? (f32)cursus->constitutio.dies.secundae
            : optiones->dies > ZEPHYRUM ? (f32)optiones->dies : 0.0f;
    }
}

/* quae officina ab ambulatore petit */
interior vacuum
_officinae_notare (
                vacuum* ctx,
    constans character* nuntius)
{
    _notare((Cursus*)ctx, nuntius);
}

interior vacuum
_ex_officina_redire (
    vacuum* ctx,
       f32  x,
       f32  z)
{
    (vacuum)_ad_locum_ponere((Cursus*)ctx, x, z);
}

interior vacuum
_officinam_parare (
    Cursus* cursus)
{
    AmbulatorOfficinaHospes hospes;
    character               causa[GENITORES_CAUSA];

    /* domus omnes, deinde quae huius ludi solius sunt */
    genitores_initiare(&cursus->genitores);
    (vacuum)genitores_ordinarios_addere(&cursus->genitores);
    (vacuum)genitores_addere(&cursus->genitores, genitor_turris());
    si (!genitores_omnes(&cursus->genitores, causa))
    {
        fprintf(stderr, "ambulator: ERRATUM: %s\n", causa);
    }
    hospes.contextus  = cursus;
    hospes.genitores  = &cursus->genitores;
    hospes.nunc       = _nunc;
    hospes.notare     = _officinae_notare;
    hospes.dimittere  = _tessera_dimissa;
    hospes.redire     = _ex_officina_redire;
    ambulator_officina_initiare(&cursus->officina, cursus->piscina,
        &cursus->ambulator, &hospes);
}

/* scaena probationis ab initio (-genitor) */
interior b32
_officinam_aperire (
               Cursus* cursus,
    constans Optiones* optiones)
{
    AmbulatorOfficinaPraecepta p;

    p.genitor   = optiones->genitor;
    p.mundus    = optiones->mundus;
    p.semen     = optiones->semen;
    p.tempus    = optiones->tempus;
    p.resumere  = optiones->resumere;
    redde ambulator_officina_parare(&cursus->officina, &p);
}

/* solum generatum, oculus, scaena probationis, visus liber */
interior b32
_mundum_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    _officinam_parare(cursus);
    terrenum_vivum_initiare(&cursus->terra, cursus->piscina,
        _tessera_dimissa, cursus, fenestra_tempus_ms);
    si (   optiones->terrenum >= ZEPHYRUM
        && !_terrenum_parare(cursus, optiones))
    {
        fprintf(stderr, "ambulator: solum generatum parari non"
            " potest\n");
        redde FALSUM;
    }
    si (cursus->terra.tesserae)
    {
        ambulator_officina_terram_dare(&cursus->officina,
            TERRENI_INITIUM);
    }
    si (   optiones->gyrus      >= ZEPHYRUM
        || optiones->inclinatio != INCLINATIO_NULLA)
    {
        _oculum_ponere(cursus, optiones->gyrus >= ZEPHYRUM
            ? (f32)optiones->gyrus
            : cursus->ambulator.latus.lusor.oculi_gyrus,
            optiones->inclinatio != INCLINATIO_NULLA,
            (f32)optiones->inclinatio);
    }
    /* tabella et index projectorum super picturam: semper */
    mundus_latus_pictorem_superiorem_ponere(&cursus->ambulator.latus,
        _superiora_pingere, cursus);
    _pugnam_parare(cursus, optiones);
    _personas_parare(cursus);
    si (optiones->genitor && !_officinam_aperire(cursus, optiones))
    {
        fprintf(stderr, "ambulator: scaena probationis parari non"
            " potest\n");
        redde FALSUM;
    }
    /* terra infinita visu libero (picto per machinam) incipit: bulla X
     * ibi tempus anni mutat, ergo moderamen visum non iam commutat
     * (clavis v adhuc). Scaena probationis item: sine visu libero
     * persona sola in tabula vacua videtur */
    si (   optiones->visus_liber || cursus->terra.tesserae
        || optiones->genitor)
    {
        _clavem_premere(cursus, 'v');
    }
    redde VERUM;
}

/* pictrix et quae per eam pinguntur. Pictrix NIHIL: platforma sine
 * ea; via vetus manet. FALSUM si -occulta eam poscit */
interior b32
_pictricem_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
      ProscaeniumOptiones scaenae;
    StatuaPictrixQualitas qualitas;

    memset(&scaenae, ZEPHYRUM, magnitudo(scaenae));
    scaenae.pictrix.latitudo = (i32)optiones->occulta_latitudo;
    scaenae.pictrix.altitudo = (i32)optiones->occulta_altitudo;
    scaenae.pictrix.umbratorum_sedes = strcmp(optiones->umbratores, "-")
        == ZEPHYRUM ? NIHIL : optiones->umbratores;
    scaenae.pictrix.charta = (i32)optiones->charta;
    scaenae.pictiones  = PICTIONES_MAXIMAE;
    scaenae.locatae    = LOCATAE_MAXIMAE;
    /* quid desit partes ipsae infra dicunt */
    (vacuum)proscaenium_pictricem_aperire(&cursus->pro,
        cursus->piscina, &scaenae);
    si (optiones->qualitas
        && pictura_qualitatem_legere(optiones->qualitas, &qualitas))
    {
        statua_pictrix_qualitatem_ponere(cursus->pro.sp, &qualitas);
    }
    alioquin si (cursus->tuber && cursus->pro.sp)
    {
        qualitas = pictura_tuberis_qualitas();
        statua_pictrix_qualitatem_ponere(cursus->pro.sp, &qualitas);
    }
    si (!cursus->pro.pictrix && optiones->occulta_latitudo > ZEPHYRUM)
    {
        fprintf(stderr, "ambulator: -occulta pictricem poscit,"
            " quae hic creari non potest\n");
        redde FALSUM;
    }
    si (cursus->pro.sp && optiones->pulvis > ZEPHYRUM)
    {
        (vacuum)pulvis_initiare(&cursus->pulvis, cursus->piscina);
        (vacuum)aspergo_initiare(&cursus->aspergo, cursus->piscina);
    }
    si (cursus->pro.sp && optiones->lampyrides > ZEPHYRUM)
    {
        (vacuum)ambulator_lampyrides_initiare(&cursus->lampyrides,
            cursus->piscina);
        si (optiones->lampyrides > I)
        {
            cursus->lampyrides.mores.concentus = 1.0f;
        }
    }
    si (cursus->pro.sp && optiones->cadentia > ZEPHYRUM)
    {
        (vacuum)cadentia_viva_initiare(&cursus->cadentia,
            cursus->piscina);
    }
    si (cursus->pro.pictrix)
    {
        _sarcinam_invenire(cursus, optiones);
    }
    si (   (cursus->castra.valet || cursus->antra.valet)
        && cursus->pro.pictrix)
    {
        _sermonem_parare(cursus, optiones);
    }
    si (cursus->vicani.vita && cursus->pro.pictrix)
    {
        _sermones_vicanorum_parare(cursus, optiones);
    }
    si (   cursus->stelae.valet && cursus->pro.pictrix
        && cursus->litterae
        && !ambulator_stelas_machinae_ligare(&cursus->stelae,
               cursus->pro.pictrix, cursus->pro.sp,
               cursus->litterae,
               cursus->sonus.apertus ? &cursus->sonus : NIHIL))
    {
        fprintf(stderr, "ambulator: lapides scripti ludi non"
            " possunt\n");
    }
    si (   cursus->undae_valet && cursus->pro.pictrix
        && cursus->litterae
        && !ambulator_circulos_machinae_ligare(&cursus->circuli,
               cursus->piscina, cursus->pro.pictrix, cursus->litterae))
    {
        fprintf(stderr, "ambulator: puncta circulorum non videntur\n");
    }
    si (   cursus->pro.pictrix && cursus->litterae
        && ambulator_charta_potest(&cursus->charta_insulae)
        && !charta_visum_ligare(&cursus->chartae_visus, cursus->piscina,
               cursus->pro.pictrix, cursus->litterae))
    {
        fprintf(stderr, "ambulator: charta monstrari non potest\n");
    }
    si (cursus->stelae.valet)
    {
        imprimere("ambulator: %s\n", DUCTUS_AUCTOR);
    }
    _oppidum_observare(cursus);
    cursus->quadri_tempus  = optiones->quadri_tempus > ZEPHYRUM;
    cursus->quadri_singuli  = optiones->quadri_tempus > I;
    cursus->quadri_ms      = cursus->quadri_tempus
        ? (f32*)piscina_allocare_ordinatum(cursus->piscina,
              QUADRI_TEMPORA * magnitudo(f32), IV) : NIHIL;
    cursus->luminum_datum     = (s32)optiones->lumina_foris;
    cursus->foculus_ponendus  = optiones->foculus > ZEPHYRUM;
    _notare(cursus, !cursus->pro.pictrix ? "pictrix: deest"
        : cursus->pro.sp ? "pictrix: parata"
        : "pictrix: sine statuis");
    ambulator_tactum_initiare(&cursus->tactus, cursus->pro.pictrix);
    si (optiones->machina || optiones->machina_plana)
    {
        _pictorem_commutare(cursus);
    }
    si (optiones->machina_plana && cursus->pro.sp)
    {
        _pictorem_commutare(cursus);
    }
    redde VERUM;
}

/* INITIUM: fenestra iam aperta est */
interior b32
_initiare (
               Cursus* cursus,
             Fenestra* fenestra,
    constans Optiones* optiones)
{
    si (!_tabulam_parare(cursus, fenestra, optiones))
    {
        redde FALSUM;
    }
    _limen_spirare(cursus);
    _mores_ponere(cursus, optiones);
    si (   !_mundum_parare(cursus, optiones)
        || (!optiones->sine_machina
            && !_pictricem_parare(cursus, optiones)))
    {
        redde FALSUM;
    }
    /* lucernae nocturnae sub limine parantur, ne primum quadrum
     * exspectet */
    _lumina_eligere(cursus);
    /* mundus paratus: limen non iam monstratur */
    cursus->limen_fenestra = NIHIL;
    si (   !cursus->tempus.passus.activus
        && optiones->occulta_latitudo == ZEPHYRUM)
    {
        fenestra_focus(fenestra);
    }
    si (!optiones->in_fenestra && !cursus->tempus.passus.activus)
    {
        fenestra_occultare_cursorem(fenestra);
        cursus->cursor_occultus = VERUM;
    }
    redde VERUM;
}

/* eventus fenestrae, exspectatione inclusa. Redde: aliquid evenit */
interior b32
_eventa_curare (
      Cursus* cursus,
    Fenestra* fenestra)
{
    si (cursus->tempus.passus.activus)
    {
        /* quadrum quodque pingitur et passum unum addit */
        _eventa_fixa_tractare(cursus, fenestra);
        redde VERUM;
    }
    /* eventus expergefacit, sed quadrum suum tempus
     * exspectat */
    commentarius_exspectare(cursus->notae, "tempus quadri exspectat");
    fenestra_expectare_eventus(fenestra,
        (Mora)horologium_ludi_mora(&cursus->tempus));
    commentarius_finire(cursus->notae);
    redde _eventa_tractare(cursus, fenestra);
}

/* mercator proximus et focus eius moventur */
interior b32
_castra_curare (
    Cursus* cursus,
       s64  ms)
{
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
              SermoStatus  status;
                      b32  adsunt;

    memset(&status, ZEPHYRUM, magnitudo(status));
    adsunt = _in_terra(cursus)
        && ambulator_castra_gradui(&cursus->castra,
               &cursus->possessiones.peculium,
               &cursus->constitutio.mercium.peculium, c->x, c->z,
               (f32)ms / 1000.0f);
    si (adsunt)
    {
        ambulator_castra_sermo(&cursus->castra,
            &cursus->possessiones.peculium,
            &cursus->constitutio.mercium.peculium, &status);
        status.pluit = cursus->aura_valet
            && aura_effectus(&cursus->aura).pluvia > PLUVIA_SERMONIS;
    }
    _eruditionem_dare(cursus);
    sermo_mercatoris_gradui(&cursus->sermo, &status, (i32)ms);
    si (!adsunt)
    {
        redde FALSUM;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

/* lapides: quid prope sit, quid ductum sit. Mus solum dum lapis
 * luditur videtur */
interior vacuum
_stelas_agere (
    Cursus* cursus,
       s64  ms)
{
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
                      b32  tenuit = ambulator_stelae_tenet(
                          &cursus->stelae);
                      b32  tenet;
    AmbulatorStelaeExitus  exitus = ambulator_stelae_agere(
        &cursus->stelae, &cursus->possessiones.stelae,
        &cursus->possessiones.eruditio, c->x, c->z, ms);

    si (exitus == AMBULATOR_STELAE_GLANS)
    {
        peculium_nummos_addere(&cursus->possessiones.peculium, I);
        cursus->nummi_conspicui = NUMMI_CONSPICUI;
    }
    tenet = ambulator_stelae_tenet(&cursus->stelae);
    si (tenet && !tenuit)              /* manus ficta aperuit */
    {
        _lapis_incipit(cursus);
    }
    alioquin si (exitus != AMBULATOR_STELAE_NIHIL)
    {
        _possessiones_condere(cursus);
    }
    _cursorem_ponere(cursus, tenet || cursus->chartae_visus.patet);
    si (   cursus->stelae.modus != AMBULATOR_STELAE_QUIES
        || ambulator_stelae_ad_lapidem(&cursus->stelae))
    {
        ambulator_pingendum_ponere(&cursus->ambulator);
    }
}

/* lapis luditur: mundus stat */
interior vacuum
_lapidem_ludere (
    Cursus* cursus,
       s64  ms)
{
    _sonum_curare(cursus, ms);
    si (cursus->pro.fons)
    {
        proscaenium_moderamen_colligere(&cursus->pro);
        _moderamina_haurire(cursus);
    }
    si (cursus->fictum.series)
    {
        _fictam_agere(cursus);
    }
    _stelas_agere(cursus, ms);
    ambulator_pingendum_ponere(&cursus->ambulator);
}

/* charta spectatur, aut clausa adhuc evanescit */
interior vacuum
_chartam_agere (
    Cursus* cursus,
       s64  ms)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;

    si (cursus->charta_insulae.locus_notus)
    {
        charta_visum_viatoris_ponere(&cursus->chartae_visus,
            cursus->charta_insulae.x, cursus->charta_insulae.z,
            m->lusor.oculi_gyrus);
    }
    si (charta_visum_agere(&cursus->chartae_visus,
        cursus->charta_insulae.viva, ms))
    {
        ambulator_pingendum_ponere(&cursus->ambulator);
    }
}

/* charta patet: mundus stat, charta post ludum pingi pergit */
interior vacuum
_chartam_ludere (
    Cursus* cursus,
       s64  ms)
{
    _sonum_curare(cursus, ms);
    si (cursus->pro.fons)
    {
        proscaenium_moderamen_colligere(&cursus->pro);
        _moderamina_haurire(cursus);
    }
    si (cursus->fictum.series)
    {
        _fictam_agere(cursus);
    }
    (vacuum)ambulator_chartam_curare(&cursus->charta_insulae,
        cursus->piscina, cursus->terra.opifices, &cursus->regio_limacum,
        cursus->orbis, 0.0f, 0.0f, FALSUM);
    _chartam_agere(cursus, ms);
    si (!cursus->chartae_visus.patet)
    {
        _cursorem_ponere(cursus, FALSUM);
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
}

/* tabella artium patet: mundus stat */
interior vacuum
_artes_agere (
    Cursus* cursus,
       s64  ms)
{
    _sonum_curare(cursus, ms);
    si (cursus->pro.fons)
    {
        proscaenium_moderamen_colligere(&cursus->pro);
        _moderamina_haurire(cursus);
    }
    si (cursus->fictum.series)
    {
        _fictam_agere(cursus);
    }
    si (ambulator_artes_agere(&cursus->artium,
        &cursus->possessiones.artes, ms))
    {
        _possessiones_condere(cursus);
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
}

/* experientia sub caelo collecta; gradus novus statim servatur */
interior b32
_victoriam_curare (
    Cursus* cursus,
       b32  victus_prior,
       s64  ms)
{
    b32 patebat  = cursus->artium.experientia.restat > 0.0f;
    s32 prior    = experientia_gradus(&cursus->possessiones.artes);

    si (cursus->pugna.gigas.victus && !victus_prior)
    {
        cursus->artium.victi[EXPERIENTIA_GIGAS]++;
    }
    si (ambulator_artes_victos_curare(&cursus->artium,
        &cursus->possessiones.artes, &cursus->constitutio.artes,
        (f32)ms / 1000.0f))
    {
        _possessiones_condere(cursus);
    }
    si (   cursus->pugnae_sonant
        && experientia_gradus(&cursus->possessiones.artes) > prior)
    {
        ambulator_pugna_nummum_sonare(&cursus->pugnae_soni,
            &cursus->sonus);
    }
    si (patebat || cursus->artium.experientia.restat > 0.0f)
    {
        ambulator_pingendum_ponere(&cursus->ambulator);
    }
    redde cursus->artium.experientia.restat > 0.0f;
}

/* campanae: hora ludi, auditor quo oculus spectat (ut _sonum_curare) */
interior b32
_campanam_curare (
    Cursus* cursus,
       s64  ms)
{
    constans MundusLatusMontatio* m     = &cursus->ambulator.latus;
                             f32  gyrus = MUNDUS_GYRUS;
         AmbulatorCampanaAuditor  auditor;
           AmbulatorCampanaMores  mores = cursus->constitutio.campana;

    si (!_in_terra(cursus) || !cursus->campana.valet)
    {
        redde FALSUM;
    }
    si (mundus_latus_visus_liber(m))
    {
        gyrus = m->lusor.oculi_gyrus;
    }
    gyrus           *= STEREOMETRIA_PI / 180.0f;
    auditor.x       = m->lusor.corpus.x;
    auditor.z       = m->lusor.corpus.z;
    auditor.ante_x  = (f32)sin((f64)gyrus);
    auditor.ante_z  = -(f32)cos((f64)gyrus);
    si (cursus->in_conclavi)
    {
        /* per parietes: languet, et acuta fere pereunt */
        mores.vox  *= 0.45f;
        mores.aer  *= 4.0f;
    }
    si (ambulator_campanam_gradui(&cursus->campana,
        &mores, &auditor, cursus->hora,
        cursus->horologium ? cursus->dies_secundae : 0.0f,
        (f32)ms / 1000.0f) > ZEPHYRUM)
    {
        imprimere("ambulator: campana: hora %.2f, ictus %u, auditi "
            "%u\n", (duplex)cursus->hora,
            (insignatus integer)cursus->campana.ictus,
            (insignatus integer)cursus->campana.auditi);
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

/* corvi supra ora volant; persona proxima sedentes fugat */
interior b32
_corvos_curare (
    Cursus* cursus,
       s64  ms)
{
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;

    si (   !_in_terra(cursus)
        || !ambulator_corvi_gradui(&cursus->corvi,
               &cursus->constitutio.corvi, c->x, c->z,
               cursus->horologium ? cursus->hora : -1.0f,
               (f32)ms / 1000.0f))
    {
        redde FALSUM;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

/* tempus viatorum: annus ludi, ergo et dormientem sequitur */
interior f32
_viatorum_tempus (
    constans Cursus* cursus)
{
    redde ambulator_viatorum_tempus(cursus->tempus_anni,
        cursus->dies_acti, cursus->tempus_dies, cursus->hora);
}

interior s32
_viatorum_annus (
    constans Cursus* cursus)
{
    redde cursus->tempus_dies > ZEPHYRUM
        ? (s32)cursus->tempus_dies * IV : (s32)VIATORES_DIES_ANNI;
}

interior f32
_viatorum_dies (
    constans Cursus* cursus)
{
    redde cursus->horologium ? cursus->dies_secundae : 0.0f;
}

interior b32
_viatores_curare (
    Cursus* cursus,
       s64  ms)
{
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;

    si (   !_in_terra(cursus)
        || !ambulator_viatores_gradui(&cursus->viatores,
               cursus->ambulator.latus.lusor.mundus.solum,
               _viatorum_tempus(cursus), _viatorum_dies(cursus),
               _viatorum_annus(cursus), c->x, c->y, c->z,
               (f32)ms / 1000.0f))
    {
        redde FALSUM;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

interior b32
_vicanos_curare (
    Cursus* cursus,
       s64  ms)
{
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
               b32 prope;

    si (!_vicani_vigent(cursus))
    {
        redde FALSUM;
    }
    prope = ambulator_vicanos_gradui(&cursus->vicani, c->x, c->y, c->z,
        (f32)ms / 1000.0f);
    ambulator_puteum_gradui(ambulator_oppidum_puteus(
        &cursus->oppidi_onus), cursus->vicani.vita,
        (f32)ms / 1000.0f);
    si (!prope)
    {
        redde FALSUM;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

/* quid vicani circa personam dicant */
interior b32
_sermones_curare (
    Cursus* cursus,
       s64  ms)
{
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
                 Eruditio  e = cursus->possessiones.eruditio;
                      f32  pluvia  = cursus->aura_valet
                          ? aura_effectus(&cursus->aura).pluvia : 0.0f;
                      b32  serenum = cursus->aura_valet
                          && cursus->aura.genus == AURA_SERENA;

    si (!cursus->sermones.valet)
    {
        redde FALSUM;
    }
    eruditio_unire(&e, &cursus->eruditio_addita);
    si (!ambulator_sermones_gradui(&cursus->sermones,
        _in_terra(cursus) ? cursus->vicani.vita : NIHIL,
        terrenum_tesserae_solum(cursus->terra.tesserae), c->x, c->y,
        c->z, &e, ambulator_sermonum_tempora(cursus->horologium
        ? cursus->hora : -1.0f, pluvia > PLUVIA_SERMONIS, serenum,
        cursus->tempus_anni == III), cursus->sermo.linea != SERMO_NULLA
        && cursus->sermo.valet, (i32)ms))
    {
        redde FALSUM;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

/* aves parvae circa personam */
interior b32
_aves_curare (
    Cursus* cursus,
       s64  ms)
{
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
      AmbulatorAvesTempus tempus;

    tempus.tempus_anni  = cursus->tempus_anni;
    tempus.hora         = cursus->horologium ? cursus->hora : -1.0f;
    tempus.umor         = cursus->aura_valet
        ? cursus->aura.status.umor : 0.0f;
    tempus.pluvia       = cursus->aura_valet
        ? aura_effectus(&cursus->aura).pluvia : 0.0f;
    si (   !_in_terra(cursus)
        || !ambulator_aves_gradui(&cursus->aves,
               &cursus->constitutio.aves, &tempus,
               &cursus->regio_limacum, c->x, c->y, c->z,
               (f32)ms / 1000.0f))
    {
        redde FALSUM;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}


/* ==================================================
 * Initium ludi (ambulator_electio.h)
 * ================================================== */

interior constans character*
_servati_causa (
    LudusServatusStatus status);

/* post servatum apertum aut clausum: charta huius personae */
interior vacuum
_chartam_reddere (
    Cursus* cursus)
{
    constans ChartaMemoria* m = _chartae_memoria(cursus);
             ChartaMemoria  nulla;

    memset(&nulla, ZEPHYRUM, magnitudo(nulla));
    ambulator_chartam_reddere(&cursus->charta_insulae, m ? m : &nulla);
}

/* servatum relinquitur: conditur, clauditur, nihil habetur */
interior vacuum
_servatum_claudere (
    Cursus* cursus)
{
    si (cursus->undae_valet)
    {
        (vacuum)circuli_undae_finire(&cursus->circuli.circuli,
            &cursus->possessiones.circuli);
        ambulator_circulos_purgare(&cursus->circuli);
    }
    _possessiones_condere(cursus);
    possessiones_claudere(cursus->servatae);
    cursus->servatae = NIHIL;
    si (cursus->piscina_servati)
    {
        piscina_destruere(cursus->piscina_servati);
        cursus->piscina_servati = NIHIL;
    }
    possessiones_incipere(&cursus->possessiones);
    _chartam_reddere(cursus);
    cursus->dies_redditus = FALSUM;
}

/* plagula tenta aut laesa manet ut est: hoc cursu nihil servatur */
interior b32
_servatum_aperire (
                Cursus* cursus,
    constans character* via)
{
    LudusServatusStatus status = LUDUS_SERVATUS_INACCESSUS;

    _servatum_claudere(cursus);
    cursus->piscina_servati = piscina_generare_dynamicum("servatum",
        LXIV * M);
    cursus->servatae = cursus->piscina_servati
        ? possessiones_aperire(via, cursus->piscina_servati,
              &cursus->possessiones, &status) : NIHIL;
    si (!cursus->servatae)
    {
        fprintf(stderr, "ambulator: %s: %s; hoc cursu nihil servatur\n",
            via, _servati_causa(status));
    }
    si (possessiones_artes_ignotae(cursus->servatae))
    {
        fprintf(stderr, "ambulator: %s: artes legi non possunt (laesae"
            " aut versionis novioris): manent ut sunt, exemplar iuxta"
            " est; hoc cursu artes novae non servantur\n", via);
    }
    _chartam_reddere(cursus);
    redde cursus->servatae != NIHIL;
}

/* figura a homine electa; ignota (servatum vetus): ut erat */
interior vacuum
_personam_ludi_ponere (
                Cursus* cursus,
    constans character* titulus)
{
    constans PersonaLudi* p = persona_ludi(personam_ludi_invenire(
        titulus));

    si (   p && !mundus_latus_personam_ponere(&cursus->ambulator.latus,
        p->statua))
    {
        fprintf(stderr, "ambulator: persona '%s' in volumine deest\n",
            p->statua);
    }
}

/* locus in quo lusor ultimum stetit huius mundi est */
interior b32
_locus_valet (
    constans Cursus* cursus)
{
    redde ambulator_mundi_locus_valet(cursus->mundus_communis,
        &cursus->possessiones);
}

/* saltus sub velo nigro (_saltum_curare): tesserae loci longinqui per
 * quadra struuntur. Fenestra gressus statim moveri non potest: donec
 * tesserae adsunt vetus manet, et persona in cella eius proxima
 * staret */
interior vacuum
_positionem_incipere (
               Cursus* cursus,
    constans Optiones* optiones,
                  s32  quo)
{
    constans PossessionesLocus* l = ambulator_mundi_locus(
        cursus->mundus_communis, &cursus->possessiones);

    /* sine loco: initium */
    quo                     = l ? quo : II;
    cursus->electio_ponit   = quo;
    cursus->saltus_x        = quo == I ? (f32)l->x / 100.0f
        : (f32)optiones->initium_x;
    cursus->saltus_z        = quo == I ? (f32)l->z / 100.0f
        : (f32)optiones->initium_z;
    /* terra ex quo servatum est mutari potuit. In oppido solum nudum
     * nihil dicit: tecta, specula et scalae supra praeruptum stant */
    si (   quo == I
        && (!cursus->oppidi_onus.locus || ambulator_oppidum_distantia(
               &cursus->oppidi_onus, cursus->saltus_x, cursus->saltus_z)
               > 0.0f)
        && !ambulator_mundi_solum_tutum(&cursus->regio_limacum,
               &cursus->saltus_x, &cursus->saltus_z))
    {
        cursus->electio_ponit  = II;
        cursus->saltus_x       = (f32)optiones->initium_x;
        cursus->saltus_z       = (f32)optiones->initium_z;
    }
    cursus->saltus_initium  = _nunc(cursus);
    cursus->saltus_pendet   = VERUM;
    cursus->saltus_fractus  = FALSUM;
}

/* quoque quadro. FALSUM: tesserae adhuc exspectantur. Locus lusoris ubi
 * stari non potest: initium; hoc quoque negato persona manet ubi est */
interior b32
_positionem_curare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    s32 gyrus = cursus->electio_ponit == I
        ? ambulator_mundi_locus(cursus->mundus_communis,
            &cursus->possessiones)->gyrus : (s32)optiones->gyrus;

    _saltum_curare(cursus);
    si (cursus->saltus_pendet)
    {
        redde FALSUM;
    }
    si (cursus->saltus_fractus && cursus->electio_ponit == I)
    {
        _positionem_incipere(cursus, optiones, II);
        redde FALSUM;
    }
    si (gyrus >= ZEPHYRUM)
    {
        _oculum_ponere(cursus, (f32)gyrus, FALSUM, 0.0f);
    }
    cursus->electio_ponit = ZEPHYRUM;
    redde VERUM;
}

/* dies personae apertae in mundum: servatus, aut dies initii. Passus
 * fixus eum nescit: imagines comparandae eaedem manent */
interior vacuum
_diem_reddere (
               Cursus* cursus,
    constans Optiones* optiones)
{
    AmbulatorDies dies;
              b32 servatus;
        character linea[CXXVIII];

    si (   !cursus->mundus_communis || !cursus->terra.tesserae
        || cursus->tempus.passus.activus)
    {
        redde;
    }
    dies.hora         = _hora_initii(optiones);
    dies.tempus_anni  = (i32)optiones->tempus_anni % IV;
    dies.dies_acti    = ZEPHYRUM;
    servatus = ambulator_diem_legere(&cursus->possessiones.tempus,
        &dies);
    si (servatus || cursus->horologium)
    {
        _horam_ponere(cursus, dies.hora);
    }
    si (dies.tempus_anni != cursus->tempus_anni)
    {
        _tempus_anni_ponere(cursus, dies.tempus_anni);
        cursus->quadra_quieta = ZEPHYRUM;
    }
    cursus->dies_acti = dies.dies_acti;
    si (!cursus->aura_coacta)
    {
        cursus->aura_valet = FALSUM;     /* aura diei statim plena */
    }
    cursus->dies_redditus = VERUM;
    ambulator_pingendum_ponere(&cursus->ambulator);
    sprintf(linea, "dies personae %s: hora %.2f, tempus anni %u,"
        " dies %u", servatus ? "servatus" : "initii",
        (duplex)dies.hora, (insignatus integer)dies.tempus_anni,
        (insignatus integer)dies.dies_acti);
    _notare(cursus, linea);
    imprimere("ambulator: %s\n", linea);
}

/* mundus ut initio: limaces, vita, tabernae. Diem _diem_reddere
 * ponit */
interior vacuum
_mundum_renovare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    si (!cursus->terra.tesserae)
    {
        redde;
    }
    si (cursus->pugna_valet)
    {
        _pugnam_incipere(cursus, optiones);
    }
    memset(cursus->castra.tabernae, ZEPHYRUM,
        magnitudo(cursus->castra.tabernae));
    cursus->castra.tabernarum = ZEPHYRUM;
}

/* index patet: quae tenentur ictus non sunt */
interior vacuum
_electionem_monstrare (
                Cursus* cursus,
    constans character* via)
{
    i32 k;

    cursus->in_electione = ambulator_electio_aperire(cursus->electio,
        cursus->electio->servata.prima, via);
    ligamina_liberare(&cursus->artium.ligamina);
    per (k = ZEPHYRUM; k < (i32)HARENA_ACTIONES; k++)
    {
        ligamina_bullam_tacere(&cursus->artium.ligamina, k);
    }
    gradus_aequi_initiare(&cursus->electionis_aequi, LX, V);
    cursus->hortus_petitur  = FALSUM;
    cursus->in_horto        = FALSUM;
    cursus->electio_intrat  = FALSUM;
    cursus->velum           = 0.0f;
    cursus->veli_status     = VELUM_NULLUM;
    cursus->intrandum       = FALSUM;
}

/* e mundo in indicem: servatum conditum est et liberum */
interior vacuum
_ad_electionem_redire (
    Cursus* cursus)
{
    _servatum_claudere(cursus);
    ambulator_stelas_dimittere(&cursus->stelae);
    charta_visum_claudere(&cursus->chartae_visus);
    _cursorem_ponere(cursus, FALSUM);
    unda_lusor_purgare(&cursus->unda.lusor,
        &cursus->ambulator.latus.lusor);
    ambulator_aligerum_purgare(&cursus->aliger,
        &cursus->ambulator.latus.lusor);
    ambulator_scansionem_purgare(&cursus->scansio,
        &cursus->ambulator.latus.lusor);
    mundus_latus_focus_amissus(&cursus->ambulator.latus);
    ambulator_visor_purgare(&cursus->visor);
    pugna_ictus_purgare(&cursus->ictus);
    _telum_solvere(cursus);
    cursus->longe_tenta = FALSUM;
    _electionem_monstrare(cursus, cursus->electio->via);
    _notare(cursus, "initium ludi");
}

interior vacuum
_velum_electi_aperire (
    Cursus* cursus)
{
    cursus->electio_lusa    = VERUM;
    cursus->electio_intrat  = FALSUM;
    cursus->in_electione    = FALSUM;
    cursus->velum           = 1.0f;
    cursus->veli_status     = VELUM_APERITUR;
    ambulator_pingendum_ponere(&cursus->ambulator);
    _notare(cursus, "persona intrat");
}

/* persona in mundum alium it quam qui patet: cursus finiendus. FALSUM:
 * idem mundus */
interior b32
_mundum_mutare (
    Cursus* cursus)
{
    constans AmbulatorElectio* e = cursus->electio;

    si (e->mundorum == ZEPHYRUM || e->mundus == cursus->mundus_indicis)
    {
        redde FALSUM;
    }
    cursus->mundi_transitus->petitus  = VERUM;
    cursus->mundi_transitus->mundus   = e->mundus;
    strcpy(cursus->mundi_transitus->via, e->via);
    cursus->ambulator.exeundum = VERUM;
    _notare(cursus, "mundus mutatur");
    redde VERUM;
}

/* mundi qui in indice offeruntur, et persona ex mundo priore veniens */
interior vacuum
_mundos_offerre (
    Cursus* cursus)
{
    AmbulatorElectio* e = cursus->electio;
                 i32  n = ambulator_initii_mundorum();
                 i32  k;

    si (cursus->mundus_indicis < n && n <= AMBULATOR_ELECTIONIS_MUNDI)
    {
        per (k = ZEPHYRUM; k < n; k++)
        {
            e->mundi[k] = ambulator_initii_mundus(k)->titulus;
        }
        e->mundorum  = n;
        e->mundus    = cursus->mundus_indicis;
    }
    si (cursus->in_electione && cursus->mundi_transitus->via[ZEPHYRUM])
    {
        strcpy(e->via, cursus->mundi_transitus->via);
        cursus->mundi_transitus->via[ZEPHYRUM]  = '\0';
        cursus->electio_intrat                  = VERUM;
        cursus->velum                           = 1.0f;
    }
}

/* sub velo nigro: servatum aperitur, mundus eius personae incipit;
 * velum aperitur cum persona in loco suo stat */
interior vacuum
_electum_intrare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    character via[AMBULATOR_SERVATORUM_VIA];

    si (_mundum_mutare(cursus))
    {
        redde;
    }
    strcpy(via, cursus->electio->via);
    si (!_servatum_aperire(cursus, via))
    {
        /* interim ab alio ludo capta: index causam dicit */
        _electionem_monstrare(cursus, via);
        redde;
    }
    si (cursus->electio_lusa)
    {
        _mundum_renovare(cursus, optiones);
    }
    _personam_ludi_ponere(cursus, cursus->possessiones.persona);
    _diem_reddere(cursus, optiones);
    si (cursus->terra.tesserae && _locus_valet(cursus))
    {
        _positionem_incipere(cursus, optiones, I);
        redde;
    }
    si (cursus->terra.tesserae && cursus->electio_lusa)
    {
        _positionem_incipere(cursus, optiones, II);
        redde;
    }
    _velum_electi_aperire(cursus);
}

/* sub velo nigro: servatum personae electae aperitur, hortus lapidum
 * eius patet. Cum -kana hortus litteras quoque additas monstrat, sed
 * tum nihil horti servatur */
interior vacuum
_hortum_intrare (
    Cursus* cursus)
{
    character via[AMBULATOR_SERVATORUM_VIA];
          i32 persona;

    strcpy(via, cursus->electio->via);
    persona = ambulator_electio_persona(cursus->electio);
    si (!cursus->hortus && cursus->litterae)
    {
        cursus->hortus = hortus_picturam_creare(cursus->piscina,
            cursus->pro.pictrix, cursus->pro.sp, &cursus->bibliotheca,
            cursus->sonus.apertus ? &cursus->sonus : NIHIL,
            cursus->litterae);
    }
    si (!cursus->hortus || !_servatum_aperire(cursus, via))
    {
        si (!cursus->hortus)
        {
            fprintf(stderr, "ambulator: hortus parari non potest\n");
        }
        _servatum_claudere(cursus);
        _electionem_monstrare(cursus, via);
        redde;
    }
    cursus->eruditio_horti = cursus->possessiones.eruditio;
    eruditio_unire(&cursus->eruditio_horti, &cursus->eruditio_addita);
    hortum_intrare(cursus->hortus,
        eruditio_signa_numerare(&cursus->eruditio_addita,
            LINGUA_IAPONICA) > ZEPHYRUM ? &cursus->eruditio_horti
            : &cursus->possessiones.eruditio, persona);
    cursus->electio_intrat  = FALSUM;
    cursus->hortus_petitur  = FALSUM;
    cursus->in_horto        = VERUM;
    cursus->velum           = 0.0f;    /* hortus velum suum habet */
    _notare(cursus, "hortus: intus");
}

interior vacuum
_hortum_agere (
    Cursus* cursus,
       s64  ms)
{
    i32 latitudo;
    i32 altitudo;
    b32 intus;

    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    intus = hortum_agere(cursus->hortus, ms, latitudo, altitudo);
    si (hortum_mutatum(cursus->hortus))
    {
        _possessiones_condere(cursus);
    }
    si (intus)
    {
        redde;
    }
    _servatum_claudere(cursus);
    _electionem_monstrare(cursus, cursus->electio->via);
    cursus->velum = 1.0f;              /* _electionem_agere aperit */
    _notare(cursus, "hortus: foras");
}

/* gradus quadri dum index patet; terra circa locum initii interim
 * struitur */
interior vacuum
_electionem_agere (
               Cursus* cursus,
    constans Optiones* optiones,
                  s64  ms)
{
    i32 gradus;

    _sonum_curare(cursus, ms);
    si (cursus->pro.fons)
    {
        proscaenium_moderamen_colligere(&cursus->pro);
        _moderamina_haurire(cursus);
    }
    si (cursus->fictum.series)
    {
        _fictam_agere(cursus);
    }
    _quietem_numerare(cursus, _terrenum_curare(cursus));
    si (cursus->in_horto)
    {
        _hortum_agere(cursus, ms);
        redde;
    }
    cursus->electionis_mundi += (f32)ms / 1000.0f;
    si (cursus->electio_ponit != ZEPHYRUM)
    {
        cursus->velum = 1.0f;
        si (_positionem_curare(cursus, optiones))
        {
            _velum_electi_aperire(cursus);
        }
        redde;
    }
    si (cursus->electio_intrat)
    {
        cursus->velum += (f32)ms / 1000.0f / ELECTIONIS_VELUM;
        si (cursus->velum >= 1.0f && cursus->hortus_petitur)
        {
            _hortum_intrare(cursus);
        }
        alioquin si (cursus->velum >= 1.0f)
        {
            _electum_intrare(cursus, optiones);
        }
        redde;
    }
    si (cursus->velum > 0.0f)
    {
        /* ex horto reditum est */
        cursus->velum -= (f32)ms / 1000.0f / ELECTIONIS_VELUM;
        si (cursus->velum < 0.0f)
        {
            cursus->velum = 0.0f;
        }
    }
    per (gradus = gradus_aequi_quot(&cursus->electionis_aequi, ms);
         gradus > ZEPHYRUM && !cursus->electio_intrat; gradus--)
    {
        AmbulatorElectioExitus exitus = ambulator_electio_curare(
            cursus->electio, &cursus->artium.ligamina,
            (s64)hora_hybrida_physica());

        cursus->hortus_petitur
            = exitus == AMBULATOR_ELECTIO_HORTUM_INTRAT;
        cursus->electio_intrat = cursus->hortus_petitur
            || exitus == AMBULATOR_ELECTIO_INTRAT;
        si (exitus == AMBULATOR_ELECTIO_PICTURAM_MUTAT)
        {
            _tuber_vertere(cursus);
        }
        si (exitus == AMBULATOR_ELECTIO_EXIT)
        {
            cursus->ambulator.exeundum = VERUM;
            redde;
        }
    }
}

/* post mundum et pictricem paratam. Index sine pictrice monstrari non
 * potest: tum novissima persona statim luditur */
interior vacuum
_electionem_incipere (
    Cursus* cursus)
{
    constans AmbulatorServata* s;

    si (!cursus->electio)
    {
        redde;
    }
    si (   cursus->pro.pictrix && cursus->pro.sp
        && cursus->artium.scriptura)
    {
        cursus->electionis_scaena = ambulator_electio_scaena_creare(
            cursus->piscina, &cursus->bibliotheca);
    }
    si (cursus->electionis_scaena)
    {
        si (!cursus->asseclarum_pictura)
        {
            _asseclas_parare(cursus);
        }
        _electionem_monstrare(cursus,
            cursus->mundi_transitus->via[ZEPHYRUM]
                ? cursus->mundi_transitus->via : NIHIL);
        _mundos_offerre(cursus);
    }
    si (cursus->in_electione)
    {
        redde;
    }
    fprintf(stderr, "ambulator: index personarum pingi non potest\n");
    s = &cursus->electio->servata;
    (vacuum)_servatum_aperire(cursus, s->novissimum < s->numerus
        ? s->servata[s->novissimum].via : s->prima);
    _personam_ludi_ponere(cursus, cursus->possessiones.persona);
    cursus->electio = NIHIL;
}

/* ludus finiendus? Ex mundo in indicem reditur, ex indice exitur */
interior b32
_exeundum (
    Cursus* cursus)
{
    si (!cursus->ambulator.exeundum)
    {
        redde FALSUM;
    }
    si (   !cursus->electio || cursus->in_electione
        || cursus->fenestra_clausa)
    {
        redde VERUM;
    }
    cursus->ambulator.exeundum = FALSUM;
    _ad_electionem_redire(cursus);
    redde FALSUM;
}

interior vacuum
_iussum_rotae_perficere (
    Cursus* cursus,
       s32  iussum)
{
    Eventus e;

    commutatio (iussum)
    {
    casus IUSSUM_CASTRA:
        /* locus dum rota patebat inventus est; mundus interim stetit */
        ambulator_pernoctem_rogare(&cursus->pernox,
            cursus->rota.per_moderamen);
        _personam_sistere(cursus);
        frange;
    casus IUSSUM_ALIGER:
        _aligerum_vocare(cursus);
        frange;
    casus IUSSUM_TORMENTUM:
        (vacuum)mundus_latus_tormentum_incipere(
            &cursus->ambulator.latus);
        frange;
    casus IUSSUM_UNDA:
        _undam_premere(cursus);
        frange;
    casus IUSSUM_ARTES:
        _arborem_aperire(cursus, NIHIL, NIHIL);
        frange;
    casus IUSSUM_CHARTA:
        si (_chartam_aperire(cursus))
        {
            /* index clavium statim is quo rota aperta est */
            cursus->chartae_visus.per_moderamen
                = cursus->rota.per_moderamen;
        }
        frange;
    casus IUSSUM_INDEX:
        memset(&e, ZEPHYRUM, magnitudo(e));
        e.genus               = EVENTUS_CLAVIS_DEPRESSUS;
        e.datum.clavis.codex  = EVENTUS_CODEX_TABULA;
        (vacuum)ambulator_officina_clavis(&cursus->officina, &e);
        frange;
    ordinarius:
        frange;
    }
}

/* moderamen et sonus dum mundus stat */
interior vacuum
_mundum_stantem_curare (
    Cursus* cursus,
       s64  ms)
{
    _sonum_curare(cursus, ms);
    si (cursus->pro.fons)
    {
        proscaenium_moderamen_colligere(&cursus->pro);
        _moderamina_haurire(cursus);
    }
    si (cursus->fictum.series)
    {
        _fictam_agere(cursus);
    }
}

/* Redde: VERUM si rota patebat (mundus stat) */
interior b32
_rotam_curare (
    Cursus* cursus,
       s64  ms)
{
    b32 patebat = rota_patet(&cursus->rota.rota);
    s32 iussum;

    si (patebat)
    {
        _mundum_stantem_curare(cursus, ms);
    }
    si (patebat || ambulator_rota_videtur(&cursus->rota))
    {
        ambulator_pingendum_ponere(&cursus->ambulator);
    }
    iussum = ambulator_rotam_agere(&cursus->rota, ms);
    si (iussum != ROTA_NULLA)
    {
        _iussum_rotae_perficere(cursus, iussum);
    }
    redde patebat;
}

/* NOX TRANSIIT, semel, sub velo nigro: hora, dies (ut cum hora
 * TEMPORIS_HORAM transit), tempus anni si debetur, aura diei novi;
 * statim in plagulam */
interior vacuum
_noctem_transire (
    Cursus* cursus)
{
    i32 dies = pernoctis_dies(&cursus->pernox.pernox);

    _horam_ponere(cursus, PERNOCTIS_MANE);
    cursus->dies_acti += dies;
    si (   dies > ZEPHYRUM && cursus->tempus_dies > ZEPHYRUM
        && cursus->dies_acti >= cursus->tempus_dies)
    {
        _tempus_anni_ponere(cursus, cursus->tempus_anni + I);
    }
    si (dies > ZEPHYRUM && !cursus->aura_coacta)
    {
        /* aura diei novi statim plena, non lente */
        cursus->aura_valet = FALSUM;
    }
    si (cursus->pugna_valet)
    {
        ambulator_pugna_corda_implere(&cursus->pugna,
            &cursus->constitutio.pugna);
    }
    _notare(cursus, "castra: mane");
    _diem_curare(cursus);
}

/* castra. Redde: VERUM si mundus hoc gradu stat */
interior b32
_pernoctem_curare (
    Cursus* cursus,
       s64  ms)
{
    AmbulatorPernox* v     = &cursus->pernox;
                 b32  tenet = ambulator_pernox_tenet(v);
                 f32  hora  = cursus->hora;

    si (v->pernox.status == PERNOX_ABEST)
    {
        redde FALSUM;
    }
    si (tenet)
    {
        si (ambulator_pernox_sedet(v))
        {
            cursus->hora = v->pernox.hora;     /* soni noctis */
            sonus_ignis_ponere(&cursus->ignis_sonus,
                1.0f - v->pernox.velum, 0.0f);
        }
        _mundum_stantem_curare(cursus, ms);
        cursus->hora = hora;
    }
    alioquin si (cursus->veli_status != VELUM_NULLUM)
    {
        /* mane aliud velum coepit (os antri): illi cedit */
        v->pernox.status = PERNOX_ABEST;
        redde FALSUM;
    }
    commutatio (ambulator_pernoctem_agere(v, cursus->hora, ms))
    {
    casus PERNOX_SEDERE_INCIPIT:
        si (!cursus->horologium)
        {
            _horam_ponere(cursus, 12.0f);
        }
        cursus->ambulator.latus.lusor.corpus.facies = v->facies;
        si (cursus->visor.promptum)
        {
            _telum_commutare(cursus);
        }
        _notare(cursus, "castra: ad focum");
        frange;
    casus PERNOX_MANE_FIT:
        _noctem_transire(cursus);
        frange;
    ordinarius:
        frange;
    }
    cursus->velum = v->pernox.status == PERNOX_ROGAT ? 0.0f
        : v->pernox.velum;
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde tenet;
}

/* GRADUS: ludus per @ms promovetur, nihil pingitur. @fons NIHIL:
 * sine moderamine. Redde: aliquid mutatum est */
interior b32
_gradum_facere (
               Cursus* cursus,
    constans Optiones* optiones,
                  s64  ms)
{
    b32 eventa;
    b32 structum;
    b32 victus;

    si (cursus->in_electione)
    {
        _electionem_agere(cursus, optiones, ms);
        redde VERUM;
    }
    si (cursus->in_hypogeo)
    {
        _constitutionem_curare(cursus);     /* antra eosdem legunt */
        _sonum_curare(cursus, ms);
        si (cursus->pro.fons)
        {
            proscaenium_moderamen_colligere(&cursus->pro);
            _moderamina_haurire(cursus);
        }
        si (cursus->fictum.series)
        {
            _fictam_agere(cursus);
        }
        _hypogeum_agere(cursus, ms);
        redde VERUM;
    }
    si (cursus->in_conclavi)
    {
        /* dies, tempus anni et aura foris pergunt */
        (vacuum)_horam_curare(cursus, ms);
        (vacuum)_tempus_curare(cursus, ms);
        _constitutionem_curare(cursus);
        _auram_curare(cursus, ms);
        _sonum_curare(cursus, ms);
        (vacuum)_campanam_curare(cursus, ms);
        si (cursus->pro.fons)
        {
            proscaenium_moderamen_colligere(&cursus->pro);
            _moderamina_haurire(cursus);
        }
        si (cursus->fictum.series)
        {
            _fictam_agere(cursus);
        }
        si (cursus->in_conclavi)
        {
            _conclave_agere(cursus, ms);
        }
        _diem_curare(cursus);
        redde VERUM;
    }
    si (cursus->artium.arbor.patet)
    {
        _artes_agere(cursus, ms);
        redde VERUM;
    }
    si (ambulator_stelae_tenet(&cursus->stelae))
    {
        _lapidem_ludere(cursus, ms);
        redde VERUM;
    }
    si (cursus->chartae_visus.patet)
    {
        _chartam_ludere(cursus, ms);
        redde VERUM;
    }
    _chartam_agere(cursus, ms);
    si (_pernoctem_curare(cursus, ms) || _rotam_curare(cursus, ms))
    {
        redde VERUM;
    }
    commentarius_incipere(cursus->notae, "hora");
    eventa = _horam_curare(cursus, ms);
    commentarius_finire(cursus->notae);
    commentarius_incipere(cursus->notae, "tempus anni");
    eventa = _tempus_curare(cursus, ms) || eventa;
    commentarius_finire(cursus->notae);
    commentarius_incipere(cursus->notae, "oves");
    eventa = _oves_curare(cursus, ms) || eventa;
    commentarius_finire(cursus->notae);
    eventa = _pulverem_curare(cursus, ms) || eventa;
    eventa = aspergo_curare(&cursus->aspergo,
        cursus->ambulator.latus.lusor.corpus.x,
        cursus->ambulator.latus.lusor.corpus.z, cursus->ventus, ms)
        || eventa;
    _constitutionem_curare(cursus);
    si (artes_initium_ponere(&cursus->possessiones.artes,
        cursus->constitutio.artes.initium))
    {
        _possessiones_condere(cursus);
    }
    commentarius_incipere(cursus->notae, "sonus");
    _auram_curare(cursus, ms);
    eventa = _cadentia_curare(cursus, ms) || eventa;
    _sonum_curare(cursus, ms);
    commentarius_finire(cursus->notae);
    si (cursus->pro.fons)
    {
        proscaenium_moderamen_colligere(&cursus->pro);
        _moderamina_haurire(cursus);
    }
    si (cursus->fictum.series)
    {
        _fictam_agere(cursus);
        eventa = VERUM;
    }
    commentarius_incipere(cursus->notae, "terra: omnia");
    structum = _terrenum_curare(cursus);
    commentarius_finire(cursus->notae);
    si (structum)
    {
        lumen_campi_mutatum(cursus->lumina.campi);
    }
    _quietem_numerare(cursus, structum);
    _saltum_curare(cursus);
    eventa = structum || eventa;
    eventa = ambulator_officina_curare(&cursus->officina) || eventa;
    _auctus_ferre(cursus);
    commentarius_incipere(cursus->notae, "castra");
    eventa = _castra_curare(cursus, ms) || eventa;
    commentarius_finire(cursus->notae);
    si (_in_terra(cursus))
    {
        commentarius_incipere(cursus->notae, "stelae");
        _stelas_agere(cursus, ms);
        commentarius_finire(cursus->notae);
    }
    commentarius_incipere(cursus->notae, "corvi");
    eventa = _corvos_curare(cursus, ms) || eventa;
    commentarius_finire(cursus->notae);
    commentarius_incipere(cursus->notae, "vicani");
    eventa = _campanam_curare(cursus, ms) || eventa;
    /* sine horologio lux meridiana fere manet */
    eventa = (_in_terra(cursus) && ambulator_fumaria_curare(
        &cursus->fumaria, cursus->horologium ? cursus->hora : 10.0f,
        cursus->ambulator.latus.lusor.corpus.x,
        cursus->ambulator.latus.lusor.corpus.z, cursus->ventus, ms))
        || eventa;
    eventa = _vicanos_curare(cursus, ms) || eventa;
    eventa = _viatores_curare(cursus, ms) || eventa;
    eventa = _sermones_curare(cursus, ms) || eventa;
    commentarius_finire(cursus->notae);
    commentarius_incipere(cursus->notae, "aves");
    eventa = _aves_curare(cursus, ms) || eventa;
    commentarius_finire(cursus->notae);
    si (_in_terra(cursus)
        && cursus->lampyrides.lampyrides.adsunt > ZEPHYRUM)
    {
        ambulator_pingendum_ponere(&cursus->ambulator);
        eventa = VERUM;
    }
    victus = cursus->pugna.gigas.victus;
    commentarius_incipere(cursus->notae, "pugna");
    eventa = _pugnam_curare(cursus, ms) || eventa;
    commentarius_finire(cursus->notae);
    eventa = _victoriam_curare(cursus, victus, ms) || eventa;
    eventa = _undam_curare(cursus, ms) || eventa;
    eventa = _aligerum_curare(cursus, ms) || eventa;
    eventa = _scansionem_curare(cursus, ms) || eventa;
    commentarius_incipere(cursus->notae, "persona");
    _personam_promovere(cursus);
    si (   cursus->oppidum_valet
        && cursus->ambulator.latus.lusor.oculi_locatus)
    {
        oppidum_cedentes_curare(&cursus->cedentes, &cursus->oppidum,
            cursus->ambulator.latus.lusor.mundus.solum,
            cursus->ambulator.latus.lusor.oculi_locus,
            &cursus->ambulator.latus.lusor.corpus,
            cursus->ambulator.latus.lusor.forma.altitudo, (f32)ms
            / 1000.0f);
    }
    si (_in_terra(cursus))
    {
        (vacuum)ambulator_vicanis_cedere(&cursus->vicani,
            cursus->ambulator.latus.lusor.mundus.solum,
            &cursus->ambulator.latus.lusor.corpus);
        (vacuum)ambulator_viatoribus_cedere(&cursus->viatores,
            cursus->ambulator.latus.lusor.mundus.solum,
            &cursus->ambulator.latus.lusor.corpus);
    }
    _locum_curare(cursus);
    commentarius_finire(cursus->notae);
    _diem_curare(cursus);
    eventa = _os_curare(cursus) || eventa;
    eventa = _ostium_curare(cursus) || eventa;
    redde eventa;
}

/* imagines petitae quas quadrum ipsum non reddidit */
interior vacuum
_petita_curare (
    Cursus* cursus)
{
    _itineris_imaginem_scribere(cursus);
    si (!cursus->pro.pictrix)
    {
        _petitioni_respondere(cursus);
        _capturam_curare(cursus);
    }
    alioquin si (captura_petita(&cursus->captura))
    {
        /* nihil mutatum, sed imago petita: quadrum denuo */
        _per_machinam_praesentare(cursus);
    }
}

/* FINIS: imago ultima, mensurae, omnia praeter fenestram solvuntur */
interior vacuum
_finire (
               Cursus* cursus,
    constans Optiones* optiones)
{
    _loci_tempora_notare(cursus);
    si (cursus->pro.pictrix)
    {
        i32 relictae;

        si (optiones->via_imaginis)
        {
            /* quadrum ultimum denuo, sine praesentatione */
            cursus->imago_scripta = _per_machinam_pingere(cursus)
                && _imaginem_scribere(cursus, optiones->via_imaginis);
        }
        _machinam_notare(cursus);
        _quadri_tempus_notare(cursus);
        _terrenum_notare(cursus);
        ambulator_lumina_claudere(&cursus->lumina);
        _libras_solvere(cursus);
        sermo_mercatoris_claudere(&cursus->sermo);
        ambulator_sermones_claudere(&cursus->sermones);
        ambulator_stelas_solvere(&cursus->stelae);
        ambulator_circulos_solvere(&cursus->circuli);
        charta_visum_solvere(&cursus->chartae_visus);
        si (cursus->hortus)
        {
            hortus_picturam_solvere(cursus->hortus);
        }
        ambulator_chartam_claudere(&cursus->charta_insulae);
        terrenum_vivum_claudere(&cursus->terra);
        ambulator_schisti_finire(&cursus->schisti);
        ambulator_schisti_finire(&cursus->graniti.formae);
        ambulator_schisti_finire(&cursus->graniti.strues);
        relictae = proscaenium_pictricem_claudere(&cursus->pro);
        si (relictae > ZEPHYRUM)
        {
            fprintf(stderr, "ambulator: res machinae relictae: %u\n",
                (insignatus integer)relictae);
        }
    }
    /* sine machina: tesserae hic solvuntur (iam solutae: nihil) */
    _libras_solvere(cursus);
    ambulator_chartam_claudere(&cursus->charta_insulae);
    terrenum_vivum_claudere(&cursus->terra);
    ambulator_schisti_finire(&cursus->schisti);
    ambulator_schisti_finire(&cursus->graniti.formae);
    ambulator_schisti_finire(&cursus->graniti.strues);
    /* statuae scaenae: machina iam destructa */
    ambulator_vicanos_finire(&cursus->vicani, NIHIL);
    ambulator_oppidum_finire(&cursus->oppidi_onus, NIHIL);
    ambulator_officina_claudere(&cursus->officina);
    castella_loca_destruere(cursus->castella_loca);
    cursus->castella_loca = NIHIL;
    sonus_ambiens_claudere(&cursus->sonus);
}

/* COMMENTARIUS QUADRORUM (commentarius.h): semper apertus cum homo
 * ludit et cum cursus occultus mensuratur; passus fixus sine tempore
 * vero est. Cursus occulti directorium suum habent, ne plagulas
 * hominis extrudant */
interior vacuum
_commentarium_aperire (
               Cursus* cursus,
    constans Optiones* optiones)
{
    CommentariiOptiones  c;
              character  via[DXII];
     constans character* domus;

    si (   cursus->tempus.passus.activus
        || (optiones->commentarius
            && strcmp(optiones->commentarius, "-") == ZEPHYRUM))
    {
        redde;
    }
    memset(&c, ZEPHYRUM, magnitudo(c));
    c.ludus        = "ambulator";
    c.nota         = optiones->occulta_latitudo > ZEPHYRUM ? "occulta"
        : "visa";
    c.directorium  = optiones->commentarius;
    si (!c.directorium)
    {
        domus = lectiones_ambitus("HOME");
        domus = domus && domus[ZEPHYRUM] ? domus
            : lectiones_ambitus("USERPROFILE");
        si (domus && domus[ZEPHYRUM])
        {
            sprintf(via, "%.300s/%s%s", domus, COMMENTARIORUM_SEDES,
                optiones->occulta_latitudo > ZEPHYRUM ? "/occulti"
                    : "");
            c.directorium = via;
        }
    }
    cursus->commentarius  = commentarius_creare(&c, cursus->piscina);
    cursus->notae         = commentarius_linea_domini(
        cursus->commentarius);
    cursus->graphum       = optiones->graphum;
}

/* partes quae operarios aut machinam tenent commentarium accipiunt */
interior vacuum
_commentarium_dare (
    Cursus* cursus)
{
    si (!cursus->commentarius)
    {
        redde;
    }
    pictrix_horologium_nominare(cursus->pro.pictrix, HOROLOGIUM_TABULAE,
        "tabula");
    pictrix_commentarium_ponere(cursus->pro.pictrix,
        cursus->commentarius);
    opifices_commentarium_ponere(cursus->terra.opifices,
        cursus->commentarius, "terra");
    ambulator_castella_commentarium_ponere(&cursus->castella,
        cursus->commentarius);
}

/* ubi persona sit: quid circa quadrum tardum structum sit locus
 * explicat */
interior vacuum
_locum_commentari (
    Cursus* cursus)
{
    si (cursus->notae && _in_terra(cursus))
    {
        commentarius_numerus(cursus->notae, "locus x",
            (s32)cursus->ambulator.latus.lusor.corpus.x);
        commentarius_numerus(cursus->notae, "locus z",
            (s32)cursus->ambulator.latus.lusor.corpus.z);
    }
}

/* linea finis et index causarum */
interior vacuum
_commentarium_notare (
    Cursus* cursus)
{
           CommentariiSumma  s;
           CommentariiCausa  causa;
                  character  linea[D];
                        i32  k;

    commentarius_summa(cursus->commentarius, &s);
    si (s.quadra == ZEPHYRUM)
    {
        redde;
    }
    sprintf(linea, "tarda: quadra %u ex %u; supra 25 ms %u, supra 50 ms"
        " %u, longissimum %.1f ms; typicum %.1f, 99 ex 100 infra %.1f",
        (insignatus integer)s.tarda, (insignatus integer)s.quadra,
        (insignatus integer)s.supra_xxv,
        (insignatus integer)s.supra_l, s.longissimum, s.typicum,
        s.nonagesimum_nonum);
    _notare(cursus, linea);
    imprimere("ambulator: %s\n", linea);
    per (k = ZEPHYRUM; k < V
         && commentarius_causa(cursus->commentarius, k, &causa); k++)
    {
        imprimere("ambulator:   %5.1f%%  %s (%u quadra, pessimum %.1f"
            " ms)\n", 100.0 * (f64)causa.tarda / (f64)s.tarda,
            causa.titulus, (insignatus integer)causa.tarda,
            causa.longissimum);
    }
    si (commentarius_via(cursus->commentarius))
    {
        imprimere("ambulator: commentarius: %s\n",
            commentarius_via(cursus->commentarius));
    }
}

/* machina amissa: persona STATIM servatur, antequam quidquam machinae
 * solvitur; homini in fine principalis dicitur */
interior vacuum
_amissionem_curare (
    Cursus* cursus)
{
    b32 servatum = possessiones_servare(cursus->servatae,
        &cursus->possessiones, (s64)hora_hybrida_physica());

    _notare(cursus, "machina graphica amissa");
    /* quid ultimis secundis factum sit: chartam non tangit */
    (vacuum)commentarius_effundere(cursus->commentarius,
        "charta amissa");
    cursus->amissionis_servata = !cursus->servatae
        ? PROSCAENIUM_SERVATA_NULLA : servatum
        ? PROSCAENIUM_SERVATA_BENE : PROSCAENIUM_SERVATA_FRACTA;
}

interior b32
_vivere (
               Cursus* cursus,
    constans Optiones* optiones)
{
    Fenestra* fenestra;
         s64  ms;
         b32  eventa = FALSUM;

    si (!_signaturam_aperire(cursus, optiones))
    {
        redde FALSUM;
    }
    si (!_fenestram_aperire(cursus, optiones->in_fenestra,
        cursus->tempus.passus.activus,
        optiones->occulta_latitudo > ZEPHYRUM))
    {
        fprintf(stderr, "ambulator: fenestra aperiri non potest\n");
        redde FALSUM;
    }
    fenestra = cursus->pro.fenestra;
    fenestra_perscrutari_eventus(fenestra);
    _commentarium_aperire(cursus, optiones);
    si (!_initiare(cursus, fenestra, optiones))
    {
        commentarius_claudere(cursus->commentarius);
        (vacuum)proscaenium_claudere(&cursus->pro);
        redde FALSUM;
    }
    _commentarium_dare(cursus);
    _personam_ludi_ponere(cursus, optiones->persona ? optiones->persona
        : cursus->possessiones.persona);
    _electionem_incipere(cursus);
    si (!cursus->in_electione)
    {
        _diem_reddere(cursus, optiones);
    }
    /* platforma sine fonte: claves manent. Passus fixus moderamen
     * verum non legit, nec cursus occultus aut fictus */
    si (   !cursus->tempus.passus.activus
        && optiones->moderamen > ZEPHYRUM)
    {
        (vacuum)proscaenium_moderamen_aperire(&cursus->pro,
            cursus->piscina);
    }
    si (   optiones->rogationes > ZEPHYRUM
        && !cursus->tempus.passus.activus)
    {
        _rogationes_aperire(cursus);
    }
    si (optiones->tactus)
    {
        cursus->tactus.activus = VERUM;
        ambulator_mensuram_initiare(&cursus->mensura,
            cursus->initium_ms, fenestra_tempus_ms());
    }
    horologium_ludi_incipere(&cursus->tempus, optiones->secundae);
    dum (   !_exeundum(cursus)
         && !horologium_ludi_finitum(&cursus->tempus))
    {
        eventa = _eventa_curare(cursus, fenestra) || eventa;
        si (!horologium_ludi_quadrum(&cursus->tempus, &ms))
        {
            perge;
        }
        commentarius_quadrum(cursus->commentarius);
        commentarius_onus_curare(&cursus->onus, cursus->commentarius,
            cursus->terra.opifices);
        _locum_commentari(cursus);
        commentarius_incipere(cursus->notae, "gradus");
        eventa = _gradum_facere(cursus, optiones, ms) || eventa;
        _signaturam_curare(cursus);
        commentarius_finire(cursus->notae);
        commentarius_incipere(cursus->notae, "pictura");
        _quadrum(cursus, fenestra, eventa);
        commentarius_finire(cursus->notae);
        quadrorum_caudam_addere(&cursus->cauda, fenestra_tempus_ms());
        quadrorum_tardos_addere(&cursus->tardi, fenestra_tempus_ms());
        _secundam_numerare(cursus, fenestra_tempus_ms());
        eventa = FALSUM;
        rogationes_curare(&cursus->rogationes);
        _petita_curare(cursus);
        si (proscaenium_machina_amissa(&cursus->pro))
        {
            _amissionem_curare(cursus);
            frange;
        }
    }
    _signaturam_claudere(cursus);
    si (cursus->pro.fons)
    {
        proscaenium_moderamen_claudere(&cursus->pro);
        _moderamina_haurire(cursus);
    }
    rogationes_claudere(&cursus->rogationes);
    _commentarium_notare(cursus);
    _finire(cursus, optiones);
    si (cursus->scansio_valet)
    {
        constans AmbulatorScansioNumeri* n = &cursus->scansio.numeri;

        imprimere("scansio: finis: prehensiones %u, emersiones %u,"
            " lapsus %u, regiones %u, frustra %u, collectio"
            " maxima %ld ms, opus maximum %ld ms\n",
            (insignatus integer)n->prehensiones,
            (insignatus integer)n->emersiones,
            (insignatus integer)n->lapsus,
            (insignatus integer)n->regiones,
            (insignatus integer)n->frustra,
            (longus)n->collectio_summa,
            (longus)n->opus_summum);
    }
    ambulator_scansionem_destruere(&cursus->scansio);
    ambulator_pedes_destruere(cursus->pedes);
    pannus_lusoris_destruere(cursus->pannus, cursus->pro.sp);
    ambulator_tactum_solvere(&cursus->tactus);
    (vacuum)proscaenium_claudere(&cursus->pro);
    commentarius_claudere(cursus->commentarius);
    redde VERUM;
}

/* numerus positivus intra fines; aliter FALSUM */
interior b32
_numerum_legere (
    constans character* textus,
                   s64  minimum,
                   s64  maximum,
                   s64* valor)
{
    character* finis;

    *valor = (s64)strtol(textus, &finis, X);
    redde finis != textus && *finis == '\0' && *valor >= minimum
        && *valor <= maximum;
}

/* magnitudo "LxA" (ut 1920x1080), utrumque LXIV ..
 * PICTRIX_META_FIXA_MAXIMA */
interior b32
_magnitudinem_legere (
    constans character* textus,
                   s64* latitudo,
                   s64* altitudo)
{
    character* finis;

    *latitudo = (s64)strtol(textus, &finis, X);
    si (finis == textus || *finis != 'x')
    {
        redde FALSUM;
    }
    textus     = finis + I;
    *altitudo  = (s64)strtol(textus, &finis, X);
    redde finis != textus && *finis == '\0'
        && *latitudo >= LXIV && *altitudo >= LXIV
        && *latitudo <= PICTRIX_META_FIXA_MAXIMA
        && *altitudo <= PICTRIX_META_FIXA_MAXIMA;
}

/* OPPIDUM in rupe fluminis in insula nova ordinarium est (ut viae); cum
 * -passus tacet, et ubi optiones moles alias poscunt. Dictum vincit */
interior vacuum
_oppidum_iudicare (
    Optiones* optiones)
{
    constans AmbulatorMundusDatum* d = ambulator_mundus_datum(
        ambulator_mundus_notus(optiones->terrenum, optiones->orbis,
            optiones->insula > ZEPHYRUM));

    si (optiones->oppidum < ZEPHYRUM)
    {
        optiones->oppidum = d && !optiones->passus.activus
            && !optiones->locus_graniti && !optiones->genitor
            && optiones->oppidi_sedes != ZEPHYRUM
            && optiones->locus_tofi >= TERRENUM_TOFI_LOCORUM
            ? (s64)d->oppidum : ZEPHYRUM;
        si (optiones->oppidi_sedes < ZEPHYRUM)
        {
            optiones->oppidi_sedes = optiones->oppidum > ZEPHYRUM ? I
                : ZEPHYRUM;
        }
    }
    /* -oppidum N sine sede: mundus probationis, ut semper */
    si (optiones->oppidi_sedes < ZEPHYRUM)
    {
        optiones->oppidi_sedes = ZEPHYRUM;
    }
}

/* homo aut mandatum mundum ipse nominat? -insula sola non nominat */
interior b32
_mundus_dictus (
    constans Optiones* optiones)
{
    redde optiones->terrenum >= ZEPHYRUM || optiones->genitor
        || optiones->mundus || optiones->castellum >= ZEPHYRUM
        || optiones->via_voluminis || optiones->ad_castellum
        || optiones->sine_machina || optiones->machina_plana;
}

/* optiones passus fixi inter se: sine -passus ceterae nihil valent,
 * et quae tempus verum aut fila poscunt cum eo recusantur (causa
 * nominatur). VERUM si concordant */
interior b32
_passum_iudicare (
    Optiones* optiones)
{
    constans character* causa = NIHIL;

    /* coni tofi opera tesserarum sola tenent (_conos_parare): portae
     * antrorum et castra ea tollerent */
    /* castella etiam opera tenent: sedes eorum moles tollerent */
    si (optiones->locus_graniti)
    {
        optiones->castella = ZEPHYRUM;
    }
    si (   optiones->locus_tofi == TERRENUM_TOFI_CONI
        || optiones->locus_graniti)
    {
        optiones->antra   = ZEPHYRUM;
        optiones->castra  = ZEPHYRUM;
    }
    /* oppidum: idem, et castella alia in clivo eius non stent */
    si (optiones->oppidum > ZEPHYRUM)
    {
        si (!optiones->oppidi_sedes)
        {
            optiones->antra     = ZEPHYRUM;
            optiones->castra    = ZEPHYRUM;
            optiones->castella  = ZEPHYRUM;
        }
        /* moles et domus eandem tabulam operum implerent */
        si (optiones->locus_graniti)
        {
            causa = "-oppidum et -locus-graniti simul non stant";
        }
    }
    si (optiones->insula > ZEPHYRUM)
    {
        /* sola: mundus communis novus (_electionem_iudicare) */
        b32 sola = !_mundus_dictus(optiones)
            && optiones->orbis == ZEPHYRUM;

        si (   (!sola && (optiones->terrenum < ZEPHYRUM
                || optiones->orbis < ORBIS_INSULAE_LATUS_MINIMUM))
            || optiones->locus_tofi < TERRENUM_TOFI_LOCORUM)
        {
            causa = "-insula -terrenum et -orbis non minorem quam 256"
                " poscit, sine -locus-tofi";
        }
        /* ubi quodque saxum sit insula ipsa dicit */
        optiones->schistus  = C;
        optiones->tofus     = C;
    }
    si (optiones->antra < ZEPHYRUM)
    {
        optiones->antra = optiones->passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->castra < ZEPHYRUM)
    {
        optiones->castra = optiones->passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->pedes < ZEPHYRUM)
    {
        optiones->pedes = optiones->passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->viae < ZEPHYRUM)
    {
        optiones->viae = optiones->passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->viatores < ZEPHYRUM)
    {
        optiones->viatores = optiones->passus.activus ? ZEPHYRUM
            : XLVIII;
    }
    si (optiones->pannus < ZEPHYRUM)
    {
        optiones->pannus = optiones->passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->stelae < ZEPHYRUM)
    {
        optiones->stelae = optiones->passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->lampyrides < ZEPHYRUM)
    {
        optiones->lampyrides = optiones->passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->corvi < ZEPHYRUM)
    {
        optiones->corvi = optiones->passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->aves < ZEPHYRUM)
    {
        optiones->aves = optiones->passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->pugna < ZEPHYRUM)
    {
        /* imagines comparandae sine limacibus manent */
        optiones->pugna = optiones->passus.activus ? ZEPHYRUM : I;
    }
    si (optiones->acies_vis < ZEPHYRUM && optiones->passus.activus)
    {
        /* imagines comparandae vim priorem tenent */
        optiones->acies_vis = C;
    }
    si (optiones->moderamen < ZEPHYRUM)
    {
        /* cursus sine homine: manubrium hominis non audit */
        optiones->moderamen = (   optiones->occulta_latitudo > ZEPHYRUM
            || optiones->ficta) ? ZEPHYRUM : I;
    }
    si (!optiones->passus.activus)
    {
        si (   optiones->capturae || optiones->capturarum_basis
            || optiones->quadra > ZEPHYRUM
            || optiones->via_signaturae)
        {
            causa = "-capturae, -capturae-via, -quadra et -signatura"
                " -passus poscunt";
        }
    }
    alioquin si (optiones->fumus > ZEPHYRUM)
    {
        causa = "-fumus et -passus simul non dantur";
    }
    alioquin si (optiones->operarii > ZEPHYRUM)
    {
        causa = "-passus sine filis currit: -operarii N recusatur";
    }
    alioquin si ((optiones->capturae != NIHIL)
                 != (optiones->capturarum_basis != NIHIL))
    {
        causa = "-capturae et -capturae-via simul dentur";
    }
    alioquin si (   optiones->capturae
                 && !passus_fixus_capturas_legere(&optiones->passus,
                        optiones->capturae))
    {
        causa = "-capturae: quadra crescentia, ut 30,60,120";
    }
    alioquin si (   optiones->quadra > ZEPHYRUM
                 && !passus_fixus_finem_ponere(&optiones->passus,
                        optiones->quadra))
    {
        causa = "-quadra: ante capturam ultimam";
    }
    si (causa)
    {
        fprintf(stderr, "ambulator: %s\n", causa);
    }
    redde causa == NIHIL;
}

interior b32
_optiones_legere (
      integer   argc,
    character** argv,
     Optiones*  optiones)
{
    integer k;

    memset(optiones, ZEPHYRUM, magnitudo(*optiones));
    optiones->programma           = argc > ZEPHYRUM ? argv[ZEPHYRUM]
        : NIHIL;
    optiones->altitudo            = ALTITUDO_ORDINARIA;
    optiones->via_voluminis       = NIHIL;
    optiones->umbratores          = "build/umbratores";
    optiones->terrenum            = -I;
    optiones->orbis               = ZEPHYRUM;
    optiones->insula              = AMBULATOR_INSULA_TACITA;
    optiones->locus_tofi          = TERRENUM_TOFI_LOCORUM;
    optiones->munia               = I;
    optiones->oculus_vici         = I;
    optiones->conclavia           = I;
    optiones->vicani              = XX;
    optiones->fumaria             = I;
    optiones->lumina_foris        = -1;
    optiones->foculus             = ZEPHYRUM;
    optiones->quadri_tempus       = ZEPHYRUM;
    optiones->tempus              = I;
    optiones->hora                = -I;
    optiones->lumen               = -I;
    optiones->dies                = -I;
    optiones->gyrus               = -I;
    optiones->inclinatio          = INCLINATIO_NULLA;
    optiones->argumentorum        = argc;
    optiones->argumenta           = argv;
    optiones->nix                 = -I;
    optiones->radius              = TERRENI_RADIUS;
    optiones->operarii            = -I;
    optiones->oves                = I;
    optiones->antra               = -I;
    optiones->castra              = -I;
    optiones->pedes               = -I;
    optiones->circuli             = I;
    optiones->pannus              = -I;
    optiones->viae                = -I;
    optiones->oppidum             = -I;
    optiones->oppidi_sedes        = -I;
    optiones->viatores            = -I;
    optiones->stelae              = -I;
    optiones->stelarum_manus      = ZEPHYRUM;
    optiones->corvi               = -I;
    optiones->lampyrides          = -I;
    optiones->aves                = -I;
    optiones->pugna               = -I;
    optiones->moderamen           = -I;
    optiones->pulvis              = I;
    optiones->cadentia            = I;
    optiones->rogationes          = I;
    optiones->editiones           = -I;
    optiones->electio             = -I;
    optiones->mappa               = -I;
    optiones->aura                = -I;
    optiones->nubes               = -I;
    optiones->castellum           = -I;
    optiones->castelli_genus      = -I;
    optiones->castelli_aetas      = X;
    optiones->castelli_lapis      = ZEPHYRUM;
    optiones->castelli_textura    = I;
    optiones->castella            = I;
    optiones->castelli_distantia  = -I;
    optiones->gramen              = II;
    optiones->longinqua           = TERRENUM_LONGINQUA_RADIUS_MAXIMUS;
    optiones->transitus           = XXXII;
    optiones->ventus              = XVI;
    optiones->lactea              = C;
    optiones->tempus_anni         = I;
    optiones->tempus_dies         = -I;
    optiones->sonus               = C;
    optiones->via_sonorum         = NIHIL;
    optiones->via_liminis         = "tools/ambulator_limen.png";
    optiones->acies               = ACIES_EXEMPLAR;
    optiones->acies_vis           = -I;
    optiones->plaga               = TERRENUM_PLAGA_PINETUM;
    optiones->initium_x           = (s64)TERRENI_INITIUM;
    optiones->initium_z           = (s64)TERRENI_INITIUM;
    per (k = I; k < argc; k++)
    {
        constans character* valor  = k + I < argc ? argv[k + I] : NIHIL;
                       b32  bene   = FALSUM;

        si (strcmp(argv[k], "-fenestra") == ZEPHYRUM)
        {
            optiones->in_fenestra = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-schirmus") == ZEPHYRUM)
        {
            optiones->in_fenestra = FALSUM;
            perge;
        }
        si (strcmp(argv[k], "-memora") == ZEPHYRUM)
        {
            optiones->memoranda = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-machina") == ZEPHYRUM)
        {
            optiones->machina = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-machina-plana") == ZEPHYRUM)
        {
            optiones->machina_plana = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-sine-machina") == ZEPHYRUM)
        {
            optiones->sine_machina = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-vestita") == ZEPHYRUM)
        {
            optiones->vestita = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-ad-castellum") == ZEPHYRUM)
        {
            optiones->ad_castellum  = VERUM;
            optiones->castella      = I;
            perge;
        }
        si (strcmp(argv[k], "-graphum") == ZEPHYRUM)
        {
            optiones->graphum = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-tactus") == ZEPHYRUM)
        {
            optiones->tactus = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-liber") == ZEPHYRUM)
        {
            optiones->visus_liber = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-resumere") == ZEPHYRUM)
        {
            optiones->resumere = VERUM;
            perge;
        }
        si (!valor)
        {
            redde FALSUM;
        }
        si (strcmp(argv[k], "-altitudo") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ALTITUDO_MINIMA,
                ALTITUDO_MAXIMA, &optiones->altitudo);
        }
        alioquin si (strcmp(argv[k], "-umbratores") == ZEPHYRUM)
        {
            optiones->umbratores  = valor;
            bene                  = VERUM;
        }
        alioquin si (strcmp(argv[k], "-secundae") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, I, 1000000,
                &optiones->secundae);
        }
        alioquin si (strcmp(argv[k], "-passus") == ZEPHYRUM)
        {
            s64 ms = ZEPHYRUM;

            bene = _numerum_legere(valor, ZEPHYRUM,
                    PASSUS_FIXUS_MAXIMUS, &ms)
                && passus_fixus_initiare(&optiones->passus,
                    ms > ZEPHYRUM ? ms : PASSUS_FIXUS_ORDINARIUS);
        }
        alioquin si (strcmp(argv[k], "-capturae") == ZEPHYRUM)
        {
            optiones->capturae  = valor;
            bene                = VERUM;
        }
        alioquin si (strcmp(argv[k], "-capturae-via") == ZEPHYRUM)
        {
            optiones->capturarum_basis = valor;
            bene = strlen(valor) < VIA_MAXIMA - XXXII;
        }
        alioquin si (strcmp(argv[k], "-signatura") == ZEPHYRUM)
        {
            optiones->via_signaturae  = valor;
            bene                      = VERUM;
        }
        alioquin si (strcmp(argv[k], "-quadra") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, I,
                PASSUS_FIXUS_QUADRUM_MAXIMUM, &optiones->quadra);
        }
        alioquin si (strcmp(argv[k], "-fumus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, I, 1000000,
                &optiones->fumus);
        }
        alioquin si (strcmp(argv[k], "-terrenum") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, 2000000000,
                &optiones->terrenum);
        }
        alioquin si (strcmp(argv[k], "-genitor") == ZEPHYRUM)
        {
            bene               = VERUM;
            optiones->genitor  = valor;
        }
        alioquin si (strcmp(argv[k], "-mundus") == ZEPHYRUM)
        {
            bene              = VERUM;
            optiones->mundus  = valor;
        }
        alioquin si (strcmp(argv[k], "-tempus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, III,
                &optiones->tempus);
        }
        alioquin si (strcmp(argv[k], "-semen") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM,
                GENITOR_SEMEN_MAXIMUM, &optiones->semen);
        }
        alioquin si (strcmp(argv[k], "-nix") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, C,
                &optiones->nix);
        }
        alioquin si (strcmp(argv[k], "-hora") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, XXIII,
                &optiones->hora);
        }
        alioquin si (strcmp(argv[k], "-dies") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, 1000000,
                &optiones->dies);
        }
        alioquin si (strcmp(argv[k], "-iter") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, M, &optiones->iter);
        }
        alioquin si (strcmp(argv[k], "-ficta") == ZEPHYRUM)
        {
            optiones->ficta  = valor;
            bene             = valor != NIHIL;
        }
        alioquin si (strcmp(argv[k], "-longinqua") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM,
                TERRENUM_LONGINQUA_RADIUS_MAXIMUS,
                &optiones->longinqua);
        }
        alioquin si (strcmp(argv[k], "-umbrae") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, M,
                &optiones->umbrae);
        }
        alioquin si (strcmp(argv[k], "-acies") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, ACIES_MODI - I,
                &optiones->acies);
        }
        alioquin si (strcmp(argv[k], "-acies-vis") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM,
                (s64)(ACIES_VIS_MAXIMA * 100.0f),
                &optiones->acies_vis);
        }
        alioquin si (strcmp(argv[k], "-gramen") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, V,
                &optiones->gramen);
        }
        alioquin si (strcmp(argv[k], "-transitus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, CXXVIII,
                &optiones->transitus);
        }
        alioquin si (strcmp(argv[k], "-specula") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, D,
                &optiones->specula);
        }
        alioquin si (strcmp(argv[k], "-suspicere") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, XC,
                &optiones->suspicere);
        }
        alioquin si (strcmp(argv[k], "-tempus-anni") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, III,
                &optiones->tempus_anni);
        }
        alioquin si (strcmp(argv[k], "-sonus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, CC,
                &optiones->sonus);
        }
        alioquin si (strcmp(argv[k], "-tempus-dies") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, M,
                &optiones->tempus_dies);
        }
        alioquin si (strcmp(argv[k], "-lactea") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, M,
                &optiones->lactea);
        }
        alioquin si (strcmp(argv[k], "-ventus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, C,
                &optiones->ventus);
        }
        alioquin si (strcmp(argv[k], "-gramen-densitas") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, XVI,
                &optiones->gramen_densitas);
        }
        alioquin si (strcmp(argv[k], "-castellum") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, 2000000000,
                &optiones->castellum);
        }
        alioquin si (strcmp(argv[k], "-castelli-genus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, IV,
                &optiones->castelli_genus);
        }
        alioquin si (strcmp(argv[k], "-castelli-aetas") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, XVI,
                &optiones->castelli_aetas);
        }
        alioquin si (strcmp(argv[k], "-castelli-distantia")
                     == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, 2000,
                &optiones->castelli_distantia);
        }
        alioquin si (strcmp(argv[k], "-castelli-lapis") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, II,
                &optiones->castelli_lapis);
        }
        alioquin si (strcmp(argv[k], "-castella") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->castella);
        }
        alioquin si (strcmp(argv[k], "-castelli-textura") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->castelli_textura);
        }
        alioquin si (strcmp(argv[k], "-pulvis") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->pulvis);
        }
        alioquin si (strcmp(argv[k], "-aura") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, AURA_GENERA - I,
                &optiones->aura);
        }
        alioquin si (strcmp(argv[k], "-nubes") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, C,
                &optiones->nubes);
        }
        alioquin si (strcmp(argv[k], "-cadentia") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->cadentia);
        }
        alioquin si (strcmp(argv[k], "-additamentum") == ZEPHYRUM)
        {
            bene = valor
                && optiones->additamentorum < ADDITAMENTA_MAXIMA;
            si (bene)
            {
                optiones->additamenta[optiones->additamentorum++] =
                    valor;
            }
        }
        alioquin si (strcmp(argv[k], "-possessiones") == ZEPHYRUM)
        {
            optiones->possessiones  = valor;
            bene                    = valor != NIHIL;
        }
        alioquin si (strcmp(argv[k], "-electio") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->electio);
        }
        alioquin si (strcmp(argv[k], "-persona") == ZEPHYRUM)
        {
            optiones->persona = valor;
            bene = personam_ludi_invenire(valor) < PERSONAE_LUDI;
        }
        alioquin si (strcmp(argv[k], "-editiones") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->editiones);
        }
        alioquin si (strcmp(argv[k], "-commentarius") == ZEPHYRUM)
        {
            optiones->commentarius  = valor;
            bene                    = VERUM;
        }
        alioquin si (strcmp(argv[k], "-rogationes") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, II,
                &optiones->rogationes);
        }
        alioquin si (strcmp(argv[k], "-occulta") == ZEPHYRUM)
        {
            /* pictura per machinam in fenestra quae non monstratur */
            bene = _magnitudinem_legere(valor,
                &optiones->occulta_latitudo,
                &optiones->occulta_altitudo);
            optiones->in_fenestra  = VERUM;
            optiones->machina      = VERUM;
        }
        alioquin si (strcmp(argv[k], "-gyrus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, CCCLIX,
                &optiones->gyrus);
        }
        alioquin si (strcmp(argv[k], "-inclinatio") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, -LXXX, LX,
                &optiones->inclinatio);
        }
        alioquin si (strcmp(argv[k], "-minuta") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, LIX,
                &optiones->minuta);
        }
        alioquin si (strcmp(argv[k], "-antra") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, III,
                &optiones->antra);
        }
        alioquin si (strcmp(argv[k], "-castra") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->castra);
        }
        alioquin si (strcmp(argv[k], "-stelae") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->stelae);
        }
        alioquin si (strcmp(argv[k], "-stelarum-manus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->stelarum_manus);
        }
        alioquin si (strcmp(argv[k], "-aliger") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->aliger);
        }
        alioquin si (strcmp(argv[k], "-scansio") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->scansio);
        }
        alioquin si (strcmp(argv[k], "-lampyrides") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, II,
                &optiones->lampyrides);
        }
        alioquin si (strcmp(argv[k], "-viatores") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM,
                (s64)VIATORES_MAXIMI, &optiones->viatores);
        }
        alioquin si (strcmp(argv[k], "-viae") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->viae);
        }
        alioquin si (strcmp(argv[k], "-mappa") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM,
                CHARTA_GRADUS_MAXIMUS, &optiones->mappa);
        }
        alioquin si (strcmp(argv[k], "-circuli") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, III,
                &optiones->circuli);
        }
        alioquin si (strcmp(argv[k], "-pannus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->pannus);
        }
        alioquin si (strcmp(argv[k], "-pedes") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->pedes);
        }
        alioquin si (strcmp(argv[k], "-corvi") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->corvi);
        }
        alioquin si (strcmp(argv[k], "-aves") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->aves);
        }
        alioquin si (strcmp(argv[k], "-pugna") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->pugna);
        }
        alioquin si (strcmp(argv[k], "-moderamen") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->moderamen);
        }
        alioquin si (strcmp(argv[k], "-oves") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, II,
                &optiones->oves);
        }
        alioquin si (strcmp(argv[k], "-operarii") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, -I, OPIFICES_OPERARII_MAXIMI,
                &optiones->operarii);
        }
        alioquin si (strcmp(argv[k], "-radius") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, I,
                TERRENUM_TESSERAE_RADIUS_MAXIMUS, &optiones->radius);
        }
        alioquin si (strcmp(argv[k], "-orbis") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, 4096,
                &optiones->orbis);
        }
        alioquin si (strcmp(argv[k], "-insula") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->insula);
        }
        alioquin si (strcmp(argv[k], "-plaga") == ZEPHYRUM)
        {
            bene = VERUM;
            si (strcmp(valor, "palus") == ZEPHYRUM)
            {
                optiones->plaga = TERRENUM_PLAGA_PALUS;
            }
            alioquin si (strcmp(valor, "pinetum") == ZEPHYRUM)
            {
                optiones->plaga = TERRENUM_PLAGA_PINETUM;
            }
            alioquin
            {
                bene = FALSUM;
            }
        }
        alioquin si (strcmp(argv[k], "-volumen") == ZEPHYRUM)
        {
            optiones->via_voluminis  = valor;
            bene                     = VERUM;
        }
        alioquin si (strcmp(argv[k], "-defectus") == ZEPHYRUM)
        {
            optiones->via_defectuum  = valor;
            bene                     = VERUM;
        }
        alioquin si (strcmp(argv[k], "-verba") == ZEPHYRUM)
        {
            optiones->verba  = valor;
            bene             = VERUM;
        }
        alioquin si (strcmp(argv[k], "-kana") == ZEPHYRUM)
        {
            optiones->kana  = valor;
            bene            = VERUM;
        }
        alioquin si (strcmp(argv[k], "-tuber") == ZEPHYRUM)
        {
            optiones->tuber  = valor;
            bene             = valor && *valor >= '0' && *valor <= '9';
        }
        alioquin si (strcmp(argv[k], "-qualitas") == ZEPHYRUM)
        {
            StatuaPictrixQualitas q;

            optiones->qualitas  = valor;
            bene                = valor != NIHIL
                && pictura_qualitatem_legere(valor, &q);
        }
        alioquin si (strcmp(argv[k], "-charta") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, XV,
                &optiones->charta);
        }
        alioquin si (strcmp(argv[k], "-res") == ZEPHYRUM)
        {
            optiones->via_rerum  = valor;
            bene                 = VERUM;
        }
        alioquin si (strcmp(argv[k], "-soni") == ZEPHYRUM)
        {
            optiones->via_sonorum  = valor;
            bene                   = VERUM;
        }
        alioquin si (strcmp(argv[k], "-limen-imago") == ZEPHYRUM)
        {
            optiones->via_liminis_imaginis  = valor;
            bene                            = VERUM;
        }
        alioquin si (strcmp(argv[k], "-limen") == ZEPHYRUM)
        {
            optiones->via_liminis  = valor;
            bene                   = VERUM;
        }
        alioquin si (strcmp(argv[k], "-imago") == ZEPHYRUM)
        {
            optiones->via_imaginis  = valor;
            bene                    = VERUM;
        }
        alioquin si (strcmp(argv[k], "-schistus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, C,
                &optiones->schistus);
        }
        alioquin si (strcmp(argv[k], "-calor") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, C,
                &optiones->calor);
        }
        alioquin si (strcmp(argv[k], "-locus-tofi") == ZEPHYRUM)
        {
            optiones->locus_tofi = terrenum_tofi_locus_ex_titulo(valor);
            bene = optiones->locus_tofi < TERRENUM_TOFI_LOCORUM;
        }
        alioquin si (strcmp(argv[k], "-vicani") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, INCOLA_VITA_MAXIMI,
                &optiones->vicani);
        }
        alioquin si (strcmp(argv[k], "-lumina-foris") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM,
                AMBULATOR_LUMINA_RESULTANTIA, &optiones->lumina_foris);
        }
        alioquin si (strcmp(argv[k], "-quadri-tempus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, II,
                &optiones->quadri_tempus);
        }
        alioquin si (strcmp(argv[k], "-foculus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->foculus);
        }
        alioquin si (strcmp(argv[k], "-fumaria") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->fumaria);
        }
        alioquin si (strcmp(argv[k], "-oppidum") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, 9999,
                &optiones->oppidum);
        }
        alioquin si (strcmp(argv[k], "-oppidi-directio") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, XV,
                &optiones->oppidi_directio);
        }
        alioquin si (strcmp(argv[k], "-oppidi-lapides") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, 200,
                &optiones->oppidi_lapides);
        }
        alioquin si (strcmp(argv[k], "-oppidi-sedes") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->oppidi_sedes);
        }
        alioquin si (strcmp(argv[k], "-oculus-vici") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->oculus_vici);
        }
        alioquin si (strcmp(argv[k], "-munia") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->munia);
        }
        alioquin si (strcmp(argv[k], "-conclavia") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, V,
                &optiones->conclavia);
        }
        alioquin si (strcmp(argv[k], "-lumen") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, V,
                &optiones->lumen);
        }
        alioquin si (strcmp(argv[k], "-locus-graniti") == ZEPHYRUM)
        {
            s64 locus = ZEPHYRUM;

            bene = _numerum_legere(valor, ZEPHYRUM, I, &locus);
            optiones->locus_graniti = locus > ZEPHYRUM;
        }
        alioquin si (strcmp(argv[k], "-tofus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, C,
                &optiones->tofus);
        }
        alioquin si (strcmp(argv[k], "-initium-x") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, -INITIUM_MAXIMUM,
                INITIUM_MAXIMUM, &optiones->initium_x);
        }
        alioquin si (strcmp(argv[k], "-initium-z") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, -INITIUM_MAXIMUM,
                INITIUM_MAXIMUM, &optiones->initium_z);
        }
        alioquin si (strcmp(argv[k], "-acta") == ZEPHYRUM)
        {
            optiones->acta  = valor;
            bene            = strlen(valor) < VIA_MAXIMA - XXXII;
        }
        si (!bene)
        {
            redde FALSUM;
        }
        k++;
    }
    redde VERUM;
}

/* RES ABSENTES statim initio nominantur (etiam ubi sonus tacet): soni
 * quorum plagula deest et personae quae in volumine desunt. Ludus
 * pergit. Cum omnia adsunt linea una est */
interior vacuum
_res_nuntiare (
    Cursus* cursus)
{
    /* personae domus: index bibliotheca_rerum.stml. Vulpes, cunicula,
     * procyon, fungus ex codice fiunt (heros_plagula.h) */
    hic_manens constans character* constans PERSONAE[] = {
        "child-aviator", "dragon-giraffe", "sheep",
        "stone-golem"
    };
    constans SonusLociStratum* strata;
                          Xar* inscriptae;
                    character  via[DXII];
                          i32  soni    = ZEPHYRUM;
                          i32  desunt  = ZEPHYRUM;
                          i32  n;
                          i32  k;
                          i32  m;

    si (   cursus->bibliotheca.origo != BIBLIOTHECA_RERUM_NULLA
        && !cursus->bibliotheca.adest)
    {
        imprimere("ambulator: res: BIBLIOTHECA ABEST: %s (%s)\n",
            cursus->bibliotheca.radix,
            bibliotheca_rerum_originis_titulus(
                cursus->bibliotheca.origo));
    }
    strata = sonus_loci_strata_ordinaria(&n);
    per (k = ZEPHYRUM; k <= n; k++)
    {
        constans character* fons = k < n ? strata[k].fons : "ovis";

        /* fons idem in stratis pluribus semel numeratur */
        per (m = ZEPHYRUM; m < k; m++)
        {
            si (strcmp(strata[m].fons, fons) == ZEPHYRUM)
            {
                frange;
            }
        }
        si (m < k)
        {
            perge;
        }
        soni++;
        si (!_soni_viam_invenire(cursus, fons, via,
                (i32)magnitudo(via)))
        {
            desunt++;
            imprimere("ambulator: res: SONUS DEEST: %s (%s)\n", fons,
                via);
        }
    }
    imprimere("ambulator: res: soni %u ex %u, bibliotheca %s%s%s\n",
        (insignatus integer)(soni - desunt), (insignatus integer)soni,
        bibliotheca_rerum_originis_titulus(cursus->bibliotheca.origo),
        cursus->bibliotheca.adest ? " " : "",
        cursus->bibliotheca.adest ? cursus->bibliotheca.radix : "");
    inscriptae  = statuae_enumerare(cursus->volumen, cursus->piscina);
    desunt      = ZEPHYRUM;
    n           = (i32)(magnitudo(PERSONAE) / magnitudo(PERSONAE[0]));
    per (k = ZEPHYRUM; k < n; k++)
    {
        b32 adest = FALSUM;

        per (m = ZEPHYRUM; inscriptae && m < xar_numerus(inscriptae);
            m++)
        {
            constans StatuaeInscriptio* x = (constans
                StatuaeInscriptio*)xar_obtinere(inscriptae, m);

            si (   x->genus == STATUAE_GENUS_STATUA
                && chorda_aequalis_literis(x->titulus, PERSONAE[k]))
            {
                adest = VERUM;
                frange;
            }
        }
        si (!adest)
        {
            desunt++;
            imprimere("ambulator: res: PERSONA DEEST: %s\n",
                PERSONAE[k]);
        }
    }
    imprimere("ambulator: res: personae %u ex %u in %s\n",
        (insignatus integer)(n - desunt), (insignatus integer)n,
        cursus->via_voluminis);
    si (desunt > ZEPHYRUM)
    {
        imprimere("ambulator: res: volumen plenum strue:"
            " ./tools/ambulator_volumen.sh VIA, deinde -volumen VIA\n");
    }
}

/* volumen datum (-volumen) aut ordinarium bibliothecae rerum aperire.
 * Quod deest nominatur; volumen vetus (build/mundus.volumen) eius loco
 * NUMQUAM tacite legitur: personas sine cyclis saltus fert */
interior b32
_volumen_cursus_aperire (
               Cursus* cursus,
    constans Optiones* optiones)
{
    character* via  = cursus->via_voluminis;
          b32  adest;

    via[ZEPHYRUM] = '\0';
    si (optiones->via_voluminis)
    {
        adest = strlen(optiones->via_voluminis)
            < magnitudo(cursus->via_voluminis);
        si (adest)
        {
            strcpy(via, optiones->via_voluminis);
            adest = filum_existit(via);
        }
    }
    alioquin
    {
        adest = bibliotheca_rerum_invenire(&cursus->bibliotheca,
            VOLUMEN_COLLECTIO, VOLUMEN_ORDINARIUM, NIHIL, via,
            (i32)magnitudo(cursus->via_voluminis));
    }
    cursus->volumen = adest ? volumen_aperire(cursus->piscina, via)
        : NIHIL;
    si (cursus->volumen)
    {
        redde VERUM;
    }
    si (adest)
    {
        fprintf(stderr, "ambulator: volumen aperiri non potest: %s\n",
            via);
        redde FALSUM;
    }
    si (optiones->via_voluminis)
    {
        fprintf(stderr, "ambulator: volumen datum deest: %s\n",
            optiones->via_voluminis);
        redde FALSUM;
    }
    fprintf(stderr, "ambulator: volumen ordinarium deest: %s\n"
        "ambulator: da aliud (-volumen VIA), aut bibliothecam rerum"
        " (-res VIA), aut novum strue:"
        " ./tools/ambulator_volumen.sh VIA\n",
        via[ZEPHYRUM] != '\0' ? via
        : BIBLIOTHECA_RERUM_VICINA "/" VOLUMEN_COLLECTIO "/"
          VOLUMEN_ORDINARIUM);
    redde FALSUM;
}

/* acta defectuum: -defectus, aut plagula domus cum homo ludit */
interior vacuum
_defectus_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
              character  sedes[AMBULATOR_DEFECTUS_VIA / II];
              character  via[AMBULATOR_DEFECTUS_VIA];
              character  additum[CC];
     constans character* data   = optiones->via_defectuum;
     constans character* domus;

    cursus->persona_visa = -I;
    si (data && strcmp(data, "-") == ZEPHYRUM)
    {
        redde;
    }
    si (!data)
    {
        si (   optiones->fumus > ZEPHYRUM
            || optiones->occulta_latitudo > ZEPHYRUM
            || cursus->tempus.genus != HOROLOGIUM_LUDI_VERUM)
        {
            redde;
        }
        domus = lectiones_ambitus("HOME");
        domus = domus && domus[ZEPHYRUM] ? domus
            : lectiones_ambitus("USERPROFILE");
        si (!domus || !domus[ZEPHYRUM])
        {
            redde;
        }
        sprintf(sedes, "%.400s/" DEFECTUUM_SEDES, domus);
        si (!filum_directorium_creare_cum_parentibus(sedes))
        {
            fprintf(stderr, "ambulator: directorium '%s' creari non"
                " potest: acta defectuum nulla\n", sedes);
            redde;
        }
        sprintf(via, "%s/" DEFECTUUM_TITULUS, sedes);
        data = via;
    }
    si (!ambulator_defectus_initiare(&cursus->defectus, data))
    {
        redde;
    }
    sprintf(additum, "terrenum %ld, orbis %ld%s, initium %ld %ld",
        (longus)optiones->terrenum, (longus)optiones->orbis,
        optiones->insula > ZEPHYRUM ? " insula" : "",
        (longus)optiones->initium_x, (longus)optiones->initium_z);
    si (!ambulator_defectus_notare(&cursus->defectus,
        "CURSUS NOVUS", additum))
    {
        fprintf(stderr, "ambulator: acta defectuum '%s' scribi non"
            " possunt\n", data);
    }
    alioquin
    {
        imprimere("ambulator: acta defectuum in %s\n", data);
    }
}

interior b32
_currere (
               Cursus* cursus,
    constans Optiones* optiones)
{
    b32 bene;

    (vacuum)bibliotheca_rerum_aperire(&cursus->bibliotheca,
        optiones->via_rerum,
        lectiones_ambitus(BIBLIOTHECA_RERUM_AMBITUS), NIHIL);
    si (!_volumen_cursus_aperire(cursus, optiones))
    {
        redde FALSUM;
    }
    cursus->sonus_via = optiones->via_sonorum;
    _res_nuntiare(cursus);
    thema_initiare();
    moderamen_initiare(&cursus->pro.moderamen);
    _notare(cursus, "initium");
    _defectus_parare(cursus, optiones);
    bene = optiones->fumus > ZEPHYRUM
        ? _fumare(cursus, optiones->fumus, (i32)optiones->altitudo)
        : _vivere(cursus, optiones);
    si (bene)
    {
        _finem_notare(cursus);
    }
    si (cursus->defectus.valet)
    {
        character additum[CC];

        sprintf(additum, "statuae maxime %u ex %u, texturae maxime %u"
            " ex %u", (insignatus integer)cursus->statuae_plurimae,
            (insignatus integer)STATUA_PICTRIX_STATUAE_MAXIMAE,
            (insignatus integer)cursus->texturae_plurimae,
            (insignatus integer)STATUA_PICTRIX_TEXTURAE_MAXIMAE);
        (vacuum)ambulator_defectus_notare(&cursus->defectus,
            "FINIS CURSUS", additum);
    }
    bene = _capturas_iudicare(cursus) && bene;
    si (   bene && optiones->via_imaginis && !cursus->imago_scripta
        && !ludus_fenestra_imaginem_scribere(cursus->ludus,
               optiones->via_imaginis))
    {
        fprintf(stderr, "ambulator: imago '%s' scribi non potest\n",
            optiones->via_imaginis);
        bene = FALSUM;
    }
    si (cursus->ludus)
    {
        ambulator_dimittere(&cursus->ambulator);
    }
    volumen_claudere(cursus->volumen);
    redde bene;
}

interior constans character*
_servati_causa (
    LudusServatusStatus status)
{
    commutatio (status)
    {
        casus LUDUS_SERVATUS_OCCUPATUS:
            redde "alius ambulator tenet";
        casus LUDUS_SERVATUS_NOVIOR:
            redde "a versione noviore scripta";
        casus LUDUS_SERVATUS_LAESUS:
        casus LUDUS_SERVATUS_ALIENUS:
            redde "laesa aut aliena est";
        casus LUDUS_SERVATUS_VACUUS:
        casus LUDUS_SERVATUS_BONUS:
        casus LUDUS_SERVATUS_INACCESSUS:
        ordinarius:
            redde "legi aut scribi non potest";
    }
}

/* homo mundum LUCE pictum et oculo libero accipit: tabula tremore
 * puncti (via vetus) solum petita datur (-sine-machina, aut clavis P).
 * Cursus occulti, passus fixi et imagines scriptae ut dicti manent */
interior vacuum
_pictorem_iudicare (
    Optiones* optiones)
{
    si (   !_homo_ludit(optiones) || optiones->via_imaginis
        || optiones->machina || optiones->machina_plana
        || optiones->sine_machina)
    {
        redde;
    }
    optiones->machina      = VERUM;
    optiones->visus_liber  = VERUM;
}

/* an index personarum ante mundum pateat. Homo qui nihil de mundo
 * dicit mundum ordinarium accipit; quaevis optio mundi recta ducit */
interior vacuum
_electionem_iudicare (
    Optiones* optiones)
{
    b32 dictus         = _mundus_dictus(optiones);
    b32 insula_petita = optiones->insula >= ZEPHYRUM;
    constans AmbulatorMundusDatum* d;

    si (optiones->mappa < ZEPHYRUM)
    {
        /* homini semper; mensurae et cursus occulti eam petunt. Sine
         * operariis filum ludi eam pingeret */
        optiones->mappa = _homo_ludit(optiones)
            && optiones->operarii != ZEPHYRUM ? I : ZEPHYRUM;
    }
    si (optiones->electio < ZEPHYRUM)
    {
        optiones->electio = _homo_ludit(optiones) && !dictus
            && !optiones->possessiones && !optiones->persona
            ? I : ZEPHYRUM;
    }
    /* -electio I cursus occulti eundem mundum accipit: sic via hominis
     * sine fenestra probatur */
    si (dictus || (optiones->electio == ZEPHYRUM && !insula_petita))
    {
        /* mundus nominatus sine -insula: vetus, ut semper */
        optiones->insula = insula_petita ? optiones->insula : ZEPHYRUM;
        redde;
    }
    d = ambulator_mundus_datum(ambulator_mundus_petitus(
        optiones->insula));
    optiones->terrenum     = d->semen;
    optiones->orbis        = d->latus;
    optiones->insula       = d->ex_saxis ? I : ZEPHYRUM;
    optiones->calor        = optiones->calor > ZEPHYRUM
        ? optiones->calor : d->calor;
    si (d->ex_saxis)
    {
        optiones->schistus  = C;
        optiones->tofus     = C;
    }
    optiones->vestita      = VERUM;
    optiones->machina      = VERUM;
    optiones->visus_liber  = VERUM;
    optiones->hora         = optiones->hora >= ZEPHYRUM
        ? optiones->hora : XI;
    optiones->initium_x = d->initium_x;
    optiones->initium_z = d->initium_z;
    optiones->gyrus        = optiones->gyrus >= ZEPHYRUM
        ? optiones->gyrus : d->gyrus;
}

/* servatum hominis, solum si homo ludit. FALSUM: hoc cursu nullum */
interior b32
_possessionum_via (
               Cursus* cursus,
    constans Optiones* optiones,
            character  via[M])
{
    LudusServatusStatus status;

    /* servata ante domum: primum quod adest semel transfertur */
    hic_manens constans character* constans VETERA[] = {
        "build/ambulator/possessiones-plenae.volumen",
        "build/ambulator/possessiones.volumen"
    };
    constans character* domus;
                   i32  k;

    /* officina genitoris servatum lusoris non aperit nec mutat */
    si (!_homo_ludit(optiones) || optiones->genitor)
    {
        redde FALSUM;
    }
    domus = lectiones_ambitus("HOME");
    domus = domus && domus[ZEPHYRUM] ? domus
        : lectiones_ambitus("USERPROFILE");
    si (!domus || !domus[ZEPHYRUM])
    {
        fprintf(stderr, "ambulator: domus ignota; nihil servatur\n");
        redde FALSUM;
    }
    sprintf(via, "%.800s/%s", domus, POSSESSIONUM_VIA);
    si (ambulator_servata_prima_seposita(via))
    {
        redde VERUM;         /* homo eam seposuit: vetera non redeunt */
    }
    per (k = ZEPHYRUM; k < (i32)(magnitudo(VETERA)
        / magnitudo(VETERA[ZEPHYRUM])); k++)
    {
        /* translato uno cetera nihil agunt: 'via' iam est. Fracta
         * translatione plagula nova NON creatur, ne vetus relinquatur:
         * cursus proximus iterum temptat */
        commutatio (possessiones_transferre(VETERA[k], via,
            cursus->piscina, (s64)hora_hybrida_physica(), &status))
        {
            casus POSSESSIONES_TRANSLATAE:
                fprintf(stderr, "ambulator: %s in %s translatum\n",
                    VETERA[k], via);
                frange;
            casus POSSESSIONES_TRANSLATIO_FRACTA:
                fprintf(stderr, "ambulator: servata vetera (%s) in %s"
                    " transferri non possunt: %s; hoc cursu nihil"
                    " servatur, proximo iterum temptabitur\n",
                    VETERA[k], via, _servati_causa(status));
                redde FALSUM;
            casus POSSESSIONES_NIHIL_TRANSFERENDUM:
            ordinarius:
                frange;
        }
    }
    redde VERUM;
}

/* via data ipsa aperitur; servata hominis: novissimum, aut index */
interior vacuum
_possessiones_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    constans character* via = optiones->possessiones;
             character  ordinaria[M];

    possessiones_incipere(&cursus->possessiones);
    _kana_addere(cursus, optiones);
    (vacuum)ambulator_artes_creare(&cursus->artium, cursus->piscina);
    (vacuum)ambulator_rotam_creare(&cursus->rota, cursus->piscina);
    (vacuum)ambulator_pernoctem_creare(&cursus->pernox,
        cursus->piscina);
    si (via && optiones->electio == ZEPHYRUM)
    {
        (vacuum)_servatum_aperire(cursus, via);
        redde;
    }
    si (!via && _possessionum_via(cursus, optiones, ordinaria))
    {
        via = ordinaria;
    }
    si (!via)
    {
        redde;
    }
    cursus->electio = (AmbulatorElectio*)piscina_allocare_ordinatum(
        cursus->piscina, magnitudo(AmbulatorElectio), VIII);
    si (!cursus->electio)
    {
        redde;
    }
    memset(cursus->electio, ZEPHYRUM, magnitudo(*cursus->electio));
    (vacuum)ambulator_servata_legere(&cursus->electio->servata, via);
    si (optiones->electio == ZEPHYRUM)
    {
        constans AmbulatorServata* s = &cursus->electio->servata;

        (vacuum)_servatum_aperire(cursus, s->novissimum < s->numerus
            ? s->servata[s->novissimum].via : via);
        cursus->electio = NIHIL;
    }
}

/* tabula communis cum additamentis et editionibus. Vitia nominantur;
 * FALSUM si modulus aut additamentum recusatur */
interior b32
_constitutionem_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    AmbulatorConstitutioOptiones  o;
                             Xar* vitia;
                             b32  bene;
                             b32  editiones;
                             i32  i;

    editiones = optiones->editiones >= ZEPHYRUM
        ? optiones->editiones > ZEPHYRUM
        : cursus->tempus.genus == HOROLOGIUM_LUDI_VERUM
            && optiones->fumus == ZEPHYRUM;
    o.viae    = optiones->additamenta;
    o.viarum  = optiones->additamentorum;
    o.via_editionum  = editiones
        && filum_directorium_creare_si_necesse(EDITIONUM_DIRECTORIUM)
        ? EDITIONUM_VIA : NIHIL;
    bene = ambulator_constitutionem_creare(&cursus->constitutio, &o,
        cursus->piscina, &vitia);
    per (i = ZEPHYRUM; i < xar_numerus(vitia); i++)
    {
        chorda* v = (chorda*)xar_obtinere(vitia, i);

        fprintf(stderr, "ambulator: %.*s\n", (integer)v->mensura,
            (character*)v->datum);
    }
    redde bene;
}

/* -rogare: ambulatorem currentem rogare et responsum imprimere */
interior integer
_rogare (
    constans character* verbum)
{
    hic_manens character responsum[ROGATIONES_RESPONSUM * II];

    si (auscultator_rogare(ROGATIONUM_VIA, verbum, responsum,
            ROGATIONES_RESPONSUM * II) < ZEPHYRUM)
    {
        fprintf(stderr, "ambulator: nullus ambulator respondet (%s)\n",
            ROGATIONUM_VIA);
        redde I;
    }
    imprimere("%s", responsum);
    redde ZEPHYRUM;
}

/* memoria initii in editionibus huius arboris (ambulator_initium.h).
 * @memoranda: lineam mandati meminisse; aliter verba in @verba, "" si
 * nulla. FALSUM: editiones legi aut scribi non possunt */
interior b32
_memoriam_curare (
               integer   argc,
             character** argv,
                   b32   memoranda,
               Piscina*  piscina,
    constans character** verba)
{
    AmbulatorConstitutioOptiones  o;
            AmbulatorConstitutio* a;
                ConstitutioCausa  causa;
                             Xar* vitia;
                             b32  bene;

    *verba = "";
    si (!memoranda && !filum_existit(EDITIONUM_VIA))
    {
        redde VERUM;
    }
    a = (AmbulatorConstitutio*)piscina_allocare_ordinatum(piscina,
        magnitudo(AmbulatorConstitutio), VIII);
    si (   !a
        || !filum_directorium_creare_si_necesse(EDITIONUM_DIRECTORIUM))
    {
        redde FALSUM;
    }
    memset(&o, ZEPHYRUM, magnitudo(o));
    memset(&causa, ZEPHYRUM, magnitudo(causa));
    o.via_editionum = EDITIONUM_VIA;
    bene = ambulator_constitutionem_creare(a, &o, piscina, &vitia)
        && a->acta;
    si (bene && memoranda)
    {
        bene = ambulator_initium_memorare(a->tabula, argc, argv,
            (s64)hora_hybrida_physica(), piscina, &causa);
    }
    si (bene)
    {
        *verba = ambulator_initii_verba(a->tabula, piscina);
    }
    alioquin
    {
        fprintf(stderr, "ambulator: memoria initii (%s) legi aut scribi"
            " non potest %s\n", EDITIONUM_VIA, causa.textus);
    }
    ambulator_constitutionem_destruere(a);
    redde bene;
}

/* -memora: linea servatur, nihil luditur */
interior integer
_meminisse (
               integer   argc,
             character** argv,
     constans Optiones*  optiones)
{
    constans character* verba;
               Piscina* piscina;
                   b32  bene;

    si (!_homo_ludit(optiones) || optiones->editiones == ZEPHYRUM)
    {
        fprintf(stderr, "ambulator: -memora: solum optiones quibus homo"
            " ludit\n");
        redde II;
    }
    piscina  = piscina_generare_dynamicum("memoria", MENSURA_PISCINAE);
    bene     = piscina && _memoriam_curare(argc, argv, VERUM, piscina,
        &verba);
    si (bene)
    {
        imprimere("ambulator: memoria initii:%s%s\n",
            verba[ZEPHYRUM] ? "\n" : " nulla", verba);
    }
    si (piscina)
    {
        piscina_destruere(piscina);
    }
    redde bene ? ZEPHYRUM : I;
}

/* optiones scriptae; ante eas memoria (si homo ludit) et mundus in
 * indice electus. Sine utroque linea intacta manet.
 * ZEPHYRUM: parata; aliter exitus programmatis */
interior integer
_optiones_colligere (
                    integer   argc,
                  character** argv,
    constans MundiTransitus*  transitus,
                    Piscina*  piscina,
                   Optiones*  optiones)
{
    constans AmbulatorInitiiMundus* mundus = transitus->petitus
        ? ambulator_initii_mundus(transitus->mundus) : NIHIL;
         AmbulatorInitiumDilatatum  d;
                constans character* memoria = "";

    si (!_optiones_legere(argc, argv, optiones))
    {
        redde usum_imprimere();
    }
    /* memoria illegibilis non tacetur: servatum aliud aperiretur */
    si (   _homo_ludit(optiones) && optiones->editiones != ZEPHYRUM
        && !_memoriam_curare(argc, argv, FALSUM, piscina, &memoria)
        && !optiones->possessiones)
    {
        redde I;
    }
    si (!mundus && !memoria[ZEPHYRUM])
    {
        redde ZEPHYRUM;
    }
    redde ambulator_initium_dilatare(&d, mundus, memoria, argc, argv,
            piscina)
        && _optiones_legere(d.argc, d.argv, optiones) ? ZEPHYRUM
        : usum_imprimere();
}

/* cursus unus in mundo uno */
interior integer
_cursum_facere (
           integer   argc,
         character** argv,
    MundiTransitus*  transitus)
{
    Optiones  optiones;
     Piscina* piscina;
      Cursus* cursus;
     integer  exitus;
         i32  mundus_indicis;
         b32  bene;

    piscina = piscina_generare_dynamicum("ambulator",
        MENSURA_PISCINAE);
    si (!piscina)
    {
        fprintf(stderr, "ambulator: memoria deest\n");
        redde I;
    }
    exitus = _optiones_colligere(argc, argv, transitus, piscina,
        &optiones);
    si (exitus == ZEPHYRUM && !_passum_iudicare(&optiones))
    {
        exitus = usum_imprimere();
    }
    si (exitus != ZEPHYRUM)
    {
        piscina_destruere(piscina);
        redde exitus;
    }
    mundus_indicis = transitus->petitus ? transitus->mundus
        : _mundus_dictus(&optiones) ? ambulator_initii_mundorum()
        : ambulator_initii_mundus_insulae(optiones.insula);
    transitus->petitus = FALSUM;
    _electionem_iudicare(&optiones);
    _oppidum_iudicare(&optiones);
    _pictorem_iudicare(&optiones);
    si (optiones.ad_castellum && optiones.terrenum >= ZEPHYRUM)
    {
        TerrenumRegio regio = ambulator_regio((i32)optiones.terrenum,
            optiones.plaga);

        si (!ambulator_castella_proximum(&regio,
            (f32)optiones.initium_x, (f32)optiones.initium_z,
            &optiones.initium_x, &optiones.initium_z))
        {
            fprintf(stderr, "ambulator: -ad-castellum: nullus situs"
                " prope\n");
        }
    }
    si (   optiones.acta
        && !filum_directorium_creare_si_necesse(optiones.acta))
    {
        fprintf(stderr, "ambulator: directorium '%s' creari non"
            " potest\n", optiones.acta);
        piscina_destruere(piscina);
        redde I;
    }
    cursus = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(Cursus), VIII);
    si (!cursus)
    {
        fprintf(stderr, "ambulator: memoria deest\n");
        piscina_destruere(piscina);
        redde I;
    }
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->initium_ms       = fenestra_tempus_ms();
    cursus->mundi_transitus  = transitus;
    cursus->mundus_indicis   = mundus_indicis;
    cursus->gigantis_vita    = -I;
    arboretum_initiare(&cursus->arboretum, AMBULATOR_SPECIES,
        AMBULATOR_SPECIERUM);
    cursus->piscina  = piscina;
    cursus->intern   = internamentum_creare(piscina);
    cursus->acta     = optiones.acta;
    horologium_ludi_initiare(&cursus->tempus, &optiones.passus,
        MORA_QUADRI, NIHIL);

    cursus->captura.basis        = optiones.capturarum_basis;
    cursus->captura.directorium  = optiones.acta;
    cursus->captura.titulus      = "ambulator.png";

    bene = _constitutionem_parare(cursus, &optiones);
    si (bene)
    {
        _possessiones_parare(cursus, &optiones);
        cursus->mundus_communis
            = ambulator_mundus_notus(optiones.terrenum,
                optiones.orbis, optiones.insula > ZEPHYRUM);
        bene = _itinerarium_parare(cursus, optiones.ficta)
            && _currere(cursus, &optiones);
        si (cursus->itinerarium)
        {
            itinerarium_abrumpere(cursus->itinerarium,
                "ludus ante finem clausus est");
            bene = bene
                && itinerarium_fractae(cursus->itinerarium) == ZEPHYRUM;
        }
        _servatum_claudere(cursus);
        ambulator_vallem_destruere(cursus->vallis);
        si (proscaenium_amissionem_nuntiare(&cursus->pro, "Ambulator",
            cursus->amissionis_servata))
        {
            bene = FALSUM;
        }
    }
    ambulator_constitutionem_destruere(&cursus->constitutio);
    piscina_destruere(piscina);
    redde bene ? ZEPHYRUM : I;
}

interior integer
_ludum_agere (
      integer   argc,
    character** argv)
{
    hic_manens MundiTransitus transitus;
                     Optiones optiones;
                      integer exitus;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_ambulator))
    {
        redde ZEPHYRUM;
    }
    si (argc == III && strcmp(argv[I], "-rogare") == ZEPHYRUM)
    {
        redde _rogare(argv[II]);
    }
    si (!_optiones_legere(argc, argv, &optiones))
    {
        redde usum_imprimere();
    }
    si (optiones.memoranda)
    {
        redde _meminisse(argc, argv, &optiones);
    }
    fac
    {
        exitus = _cursum_facere(argc, argv, &transitus);
    } dum (exitus == ZEPHYRUM && transitus.petitus);
    redde exitus;
}

s32
principale (
      integer   argc,
    character** argv)
{
    redde introitus_currere(argc, argv, _ludum_agere);
}
