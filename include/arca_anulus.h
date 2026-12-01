/* arca_anulus.h - ANULUS CLAVIUM arcae (arca-spec II.4; arca-plan-1
 * T2): magistrae numeratae, secretum nominum, claves derivatae, filum
 * 0600.
 *
 * Anulus = textus parvus, idem in situla (sigillatus sub phrasi,
 * arca_phrasis.h) et in filo servi (0600):
 *
 *   arca-anulus 1
 *   arca <ULID arcae>
 *   nomina <LXIV hex>
 *   magistra 1 <LXIV hex>
 *   magistra 2 <LXIV hex>
 *
 * - Magistrae: secreta fortuita INDEPENDENTIA, numerata ab I sine
 *   lacuna. Obiecta nova magistram SUMMAM adhibent; anulus solum
 *   crescit (obiectum vetus magistram suam in perpetuum poscit).
 * - Secretum nominum numquam mutatur (nomina massarum inde pendent).
 * - Identitas arcae secretum NON est.
 *
 * OMNIA HIC SECRETA: nihil in errores, acta aut exitus probationum.
 * Structura in acervo vocantis stat; arca_anulum_delere eam delet.
 * arca_anulum_scribere chordam SECRETAM in piscina vocantis relinquit
 * - vocator piscinam brevem det. */
#ifndef ARCA_ANULUS_H
#define ARCA_ANULUS_H

/* <aedilis corpus="lib/arca_anulus.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "moneta.h"

#define ARCA_CLAVIS                  XXXII
#define ARCA_MAGISTRAE_MAXIMAE       LXIV
#define ARCA_TITULUS_MASSAE_MENSURA  LXV    /* LXIV hex + terminator */
/* textus anuli maximus (LXIV magistrae): infra VI milia octetorum */
#define ARCA_ANULUS_TEXTUS_MAXIMUS (VI * MXXIV)

nomen structura {
    character arca[MONETA_ULID_MENSURA];   /* cum terminatore */
           i8 nomina[ARCA_CLAVIS];
          i32 numerus;                     /* magistrae I..numerus */
           i8 magistrae[ARCA_MAGISTRAE_MAXIMAE][ARCA_CLAVIS];
} ArcaAnulus;

/* anulus novus: identitas, secretum nominum, magistra I. FALSUM si
 * fons fortuitus deficit - anulus tunc nullus. */
b32
arca_anulum_creare (
    ArcaAnulus* anulus);

/* magistram novam (numerus + I) addere. FALSUM si anulus plenus aut
 * fons deficit - anulus immutatus. */
b32
arca_anulum_magistram_addere (
    ArcaAnulus* anulus);

/* textus anuli (forma supra): hex minusculum, '\n' post quamque
 * lineam. Vacua si anulus malus. CHORDA SECRETA. */
chorda
arca_anulum_scribere (
    constans ArcaAnulus* anulus,
                Piscina* piscina);

/* lectio STRICTA: linea prima exacta, identitas XXVI signa Crockford,
 * magistrae ordine I..n sine lacuna, hex minusculum longitudinis
 * exactae, nihil post lineam ultimam. FALSUM -> anulus nullus. */
b32
arca_anulum_legere (
        chorda  textus,
    ArcaAnulus* anulus);

/* clavis involucri magistrae 'numerus': HMAC-SHA256(magistra,
 * "arca/involucrum/1"), XXXII octeti. FALSUM si numerus extra
 * I..anulus->numerus (exitus intactus). */
b32
arca_anulum_clavem_involucri (
    constans ArcaAnulus* anulus,
                    i32  numerus,
                     i8* exitus);

/* titulus massae in situla: hex(HMAC-SHA256(nomina, "arca/massa/1:"
 * + sigillum_massae)), LXIV signa + terminator in exitus (>=
 * ARCA_TITULUS_MASSAE_MENSURA). sigillum_massae = LXIV signa hex
 * minuscula (SHA-256 contenti); aliter FALSUM, exitus vacuus. */
b32
arca_anulum_titulum_massae (
    constans ArcaAnulus* anulus,
     constans character* sigillum_massae,
              character* exitus);

/* anulum in filum scribere: '<via>.novum' (O_EXCL, O_NOFOLLOW, 0600,
 * fsync) deinde rename super 'via' - filum vetus integrum manet donec
 * novum totum scriptum est. '<via>.novum' relictum (ruina prior)
 * prius deletur. Scriptura CRUDA (secretum numquam per filum aut
 * lectiones). */
b32
arca_anulum_in_filum (
    constans ArcaAnulus* anulus,
     constans character* via);

/* anulum ex filo legere. Recusat: nexum symbolicum, non-filum
 * regulare, modum cum ullo bit in 077, mensuram nimiam, textum quem
 * arca_anulum_legere recusat. FALSUM -> anulus nullus. */
b32
arca_anulum_ex_filo (
    constans character* via,
            ArcaAnulus* anulus);

/* anulum delere (omnes octeti nulli) */
vacuum
arca_anulum_delere (
    ArcaAnulus* anulus);

#endif /* ARCA_ANULUS_H */
