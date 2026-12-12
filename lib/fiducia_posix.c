/* fiducia_posix.c - fiducia certificatorum sub POSIX
 * (fiducia-linux-spec II.2-II.3): fasciculus CA distributionis +
 * BearSSL br_x509_minimal.
 *
 * Iudicium ipsum (ordo, regulae, causae) in fiducia_catena.c est, cum
 * Windows commune. HIC solum: fasciculus systematis (via nota prima
 * exstans; nulla substitutio per ambitum), memoria eius, et hospes IP
 * litteralis (inet_pton). */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "fiducia.h"
#include "fiducia_catena.h"
#include "sigillum.h"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>

/* viae notae fasciculi distributionis, ordine (spec II.2) */
hic_manens constans character* constans VIAE_FASCICULI[] = {
    "/etc/ssl/certs/ca-certificates.crt",
    "/etc/pki/tls/certs/ca-bundle.crt",
    "/etc/pki/ca-trust/extracted/pem/tls-ca-bundle.pem",
    "/etc/ssl/ca-bundle.pem",
    "/etc/ssl/cert.pem",
    NIHIL
};

/* MEMORIA fasciculi systematis (fiducia-linux T3: lectio plena ~XXVIII
 * ms - horreum connexionem per partem aperit). Clavis: via + mensura +
 * SHA-256 contenti (filum_status tempus mutationis non praebet);
 * quaeque vocatio fasciculum legit et digerit (< I ms) et solum si
 * contentum mutatum est denuo struit. Processus unus, fila nulla. */
hic_manens FiduciaAncorae* memoria_repositorii = NIHIL;
hic_manens          b32  memoria_parata = FALSUM;
hic_manens    character  memoria_via[CCLVI];
hic_manens          i32  memoria_mensura = ZEPHYRUM;
hic_manens     Sigillum  memoria_sigillum;

interior constans FiduciaAncorae*
_repositorium_systematis (
    constans character* via)
{
    Piscina* lectio = piscina_generare_dynamicum("fiducia_lectio",
                          (memoriae_index)(CCLVI * MXXIV));
      chorda textus;
    Sigillum sig;

    si (lectio == NIHIL)
    {
        redde NIHIL;
    }
    textus = filum_legere_totum(via, lectio);
    si (textus.mensura == ZEPHYRUM || strlen(via) >= CCLVI)
    {
        piscina_destruere(lectio);
        redde NIHIL;
    }
    sig = sigillum_computare(textus.datum,
        (memoriae_index)textus.mensura);
    si (   !memoria_parata || strcmp(memoria_via, via) != ZEPHYRUM
        || memoria_mensura != textus.mensura
        || memcmp(memoria_sigillum.octeti, sig.octeti, SIGILLUM_OCTETI)
            != ZEPHYRUM)
    {
        FiduciaAncorae* novum = fiducia_ancorae_ex_textu(textus);

        si (novum == NIHIL)
        {
            piscina_destruere(lectio);
            redde NIHIL;
        }
        si (memoria_parata)
        {
            fiducia_ancorae_destruere(memoria_repositorii);
        }
        memoria_repositorii  = novum;
        memoria_parata       = VERUM;
        strcpy(memoria_via, via);
        memoria_mensura   = textus.mensura;
        memoria_sigillum  = sig;
    }
    piscina_destruere(lectio);
    redde memoria_repositorii;
}

interior constans character*
_via_systematis (vacuum)
{
    i32 i;

    per (i = ZEPHYRUM; VIAE_FASCICULI[i] != NIHIL; i++)
    {
        si (filum_existit(VIAE_FASCICULI[i]))
        {
            redde VIAE_FASCICULI[i];
        }
    }
    redde NIHIL;
}

/* fons ancorarum systematis pro fiducia_catena_iudicare */
interior constans FiduciaAncorae*
_ancorae_systematis (
     chorda* causa,
    Piscina* piscina)
{
         constans character* via = _via_systematis();
    constans FiduciaAncorae* rs = via ? _repositorium_systematis(via)
                                      : NIHIL;

    si (rs == NIHIL && causa && piscina)
    {
        *causa = chorda_ex_literis("certificatum reiectum: "
            "fasciculus certificatorum systematis non inventus "
            "(/etc/ssl/certs/ca-certificates.crt, "
            "/etc/pki/tls/certs/ca-bundle.crt, ...)", piscina);
    }
    redde rs;
}

b32
fiducia_iudicare (
    constans FiduciaCertificatum* catena,
                             i32  numerus,
              constans character* hospes,
              constans character* ancora_via,
                          chorda* causa,
                         Piscina* piscina)
{
     i8 ip[XVI];
    i32 ip_mensura = ZEPHYRUM;

    si (hospes != NIHIL)
    {
        si (inet_pton(AF_INET, hospes, ip) == I)
        {
            ip_mensura = IV;
        }
        alioquin si (inet_pton(AF_INET6, hospes, ip) == I)
        {
            ip_mensura = XVI;
        }
    }
    redde fiducia_catena_iudicare(catena, numerus, hospes,
        ip_mensura ? ip : NIHIL, ip_mensura, ancora_via,
        _ancorae_systematis, causa, piscina);
}

b32
fiducia_fasciculum_describere (
    constans character* via,
                   i32* ancorae,
                   i32* omissae,
                chorda* via_usa,
                chorda* causa,
               Piscina* piscina)
{
    redde fiducia_catena_fasciculum_describere(
        via ? via : _via_systematis(), ancorae, omissae, via_usa, causa,
        piscina);
}

b32
fiducia_folium_describere (
    constans FiduciaCertificatum* folium,
                   FiduciaFolium* exitus,
                         Piscina* piscina)
{
    redde fiducia_catena_folium_describere(folium, exitus, piscina);
}
