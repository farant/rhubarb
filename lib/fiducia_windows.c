/* fiducia_windows.c - fiducia certificatorum sub Windows: ancorae ex
 * REPOSITORIO SYSTEMATIS Windows + BearSSL br_x509_minimal.
 *
 * Iudicium ipsum (ordo, regulae, causae) in fiducia_catena.c est, cum
 * POSIX commune. HIC solum: ancorae systematis et hospes IP litteralis.
 *
 * Windows fasciculum PEM non habet: radices fide dignae in repositorio
 * "ROOT" sunt (usoris, machinae, et radices Microsoft "AuthRoot" quas
 * illud continet). CertOpenSystemStore + CertEnumCertificatesInStore
 * certificata DER reddunt; quodque in ancoras additur (diffisa et
 * algorithmi ignoti omittuntur, ut in fasciculo POSIX).
 *
 * MEMORIA: repositorium in quaque vocatione percurritur (numerus et
 * summa mensurarum) et ancorae solum si alterum mutatum est denuo
 * struuntur. Processus unus, fila nulla.
 *
 * RADICES PER OCCASIONEM: Windows indicem radicum Microsoft non totum
 * tenet - radicem primum arcessit cum CryptoAPI catenam ad eam
 * struit. In machina recenti repositorium paucas habet (LIX hic
 * visae) et catena ad radicem numquam requisitam "ancora ignota"
 * reiceretur (example.com sic cecidit). Ergo cum BearSSL "ancora
 * ignota" dicit et repositorium systematis iudicabat,
 * CertGetCertificateChain SEMEL vocatur ut Windows radicem arcessat
 * (RETE: obstat, ad servos Microsoft), deinde repositorium iterum
 * legitur et BearSSL ITERUM iudicat. Sententia semper BearSSL est;
 * responsum CryptoAPI ipsum non inspicitur (Franus: "yes, that step
 * makes sense"). */
#ifdef _WIN32
#include "systema_windows.h"   /* ANTE latina.h */
#include <wincrypt.h>
#endif
/* inclusiones domus EXTRA bracchium _WIN32: aedilis clausuram per
 * expansionem sine _WIN32 legit et aliter fiducia_catena.c non
 * necteret */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "fiducia.h"
#include "fiducia_catena.h"

#ifdef _WIN32
#include <string.h>

#pragma comment(lib, "crypt32")
#pragma comment(lib, "ws2_32")

#define REPOSITORIUM_SYSTEMATIS "ROOT"

hic_manens FiduciaAncorae* memoria_ancorae  = NIHIL;
hic_manens            i32  memoria_numerus  = ZEPHYRUM;
hic_manens            i64  memoria_summa    = ZEPHYRUM;

/* repositorium percurrere: numerus et summa mensurarum; si ancorae
 * dantur, quodque certificatum X.509 additur */
interior b32
_repositorium_percurrere (
    FiduciaAncorae* ancorae,
               i32* numerus,
               i64* summa)
{
        HCERTSTORE  r =
            CertOpenSystemStoreA((HCRYPTPROV_LEGACY)ZEPHYRUM,
                            REPOSITORIUM_SYSTEMATIS);
    PCCERT_CONTEXT  c = NIHIL;

    *numerus  = ZEPHYRUM;
    *summa    = ZEPHYRUM;
    si (r == NIHIL)
    {
        redde FALSUM;
    }
    dum ((c = CertEnumCertificatesInStore(r, c)) != NIHIL)
    {
        si (   c->dwCertEncodingType != X509_ASN_ENCODING
            || c->pbCertEncoded == NIHIL
                || c->cbCertEncoded == ZEPHYRUM)
        {
            perge;
        }
        (*numerus)++;
        *summa += (i64)c->cbCertEncoded;
        si (ancorae != NIHIL)
        {
            (vacuum)fiducia_ancorae_addere(ancorae,
                (constans i8*)c->pbCertEncoded, (i32)c->cbCertEncoded);
        }
    }
    (vacuum)CertCloseStore(r, ZEPHYRUM);
    redde VERUM;
}

/* fons ancorarum systematis pro fiducia_catena_iudicare */
interior constans FiduciaAncorae*
_ancorae_systematis (
     chorda* causa,
    Piscina* piscina)
{
    i32 numerus;
    i64 summa;

    si (!_repositorium_percurrere(NIHIL, &numerus, &summa)
        || numerus == ZEPHYRUM)
    {
        si (causa && piscina)
        {
            *causa = chorda_ex_literis("certificatum reiectum: "
                "repositorium certificatorum Windows (ROOT) aperiri "
                "non potest aut vacuum est", piscina);
        }
        redde NIHIL;
    }
    si (   memoria_ancorae == NIHIL || numerus != memoria_numerus
        || summa != memoria_summa)
    {
        FiduciaAncorae* novae = fiducia_ancorae_creare();

        si (   novae == NIHIL
            || !_repositorium_percurrere(novae, &numerus, &summa))
        {
            fiducia_ancorae_destruere(novae);
            si (causa && piscina)
            {
                *causa = chorda_ex_literis("certificatum reiectum: "
                    "ancorae Windows legi non possunt", piscina);
            }
            redde NIHIL;
        }
        fiducia_ancorae_destruere(memoria_ancorae);
        memoria_ancorae  = novae;
        memoria_numerus  = numerus;
        memoria_summa    = summa;
    }
    redde memoria_ancorae;
}

interior b32
_continet (
                 chorda  c,
     constans character* fragmentum)
{
    i32 k = (i32)strlen(fragmentum);
    i32 i;

    per (i = ZEPHYRUM; i + k <= c.mensura; i++)
    {
        si (memcmp(c.datum + i, fragmentum, (size_t)k) == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* Windows catenam struere iubetur ut radicem absentem arcessat (vide
 * caput). Folium primum; cetera certificata catenae in repositorio
 * temporario dantur. Responsum non inspicitur. */
interior vacuum
_radicem_arcessere (
    constans FiduciaCertificatum* catena,
                             i32  numerus)
{
              HCERTSTORE  r;
          PCCERT_CONTEXT  folium;
    PCCERT_CHAIN_CONTEXT  structa = NIHIL;
         CERT_CHAIN_PARA  petitio;
                     i32  k;

    r = CertOpenStore(CERT_STORE_PROV_MEMORY, ZEPHYRUM,
        (HCRYPTPROV_LEGACY)ZEPHYRUM, ZEPHYRUM, NIHIL);
    si (r == NIHIL)
    {
        redde;
    }
    per (k = I; k < numerus; k++)
    {
        (vacuum)CertAddEncodedCertificateToStore(r, X509_ASN_ENCODING,
            (constans BYTE*)catena[k].octeti, (DWORD)catena[k].mensura,
            CERT_STORE_ADD_ALWAYS, NIHIL);
    }
    folium = CertCreateCertificateContext(X509_ASN_ENCODING,
        (constans BYTE*)catena[ZEPHYRUM].octeti,
        (DWORD)catena[ZEPHYRUM].mensura);
    si (folium != NIHIL)
    {
        memset(&petitio, ZEPHYRUM, magnitudo(petitio));
        petitio.cbSize = (DWORD)magnitudo(petitio);
        si (CertGetCertificateChain(NIHIL, folium, NIHIL, r, &petitio,
                ZEPHYRUM, NIHIL, &structa) && structa != NIHIL)
        {
            CertFreeCertificateChain(structa);
        }
        (vacuum)CertFreeCertificateContext(folium);
    }
    (vacuum)CertCloseStore(r, ZEPHYRUM);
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

    /* inet_pton Winsock initiatum non requirit */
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
    si (fiducia_catena_iudicare(catena, numerus, hospes,
            ip_mensura ? ip : NIHIL, ip_mensura, ancora_via,
            _ancorae_systematis, causa, piscina))
    {
        redde VERUM;
    }
    /* radix fortasse nondum arcessita: semel, repositorio systematis
     * solo (ancora sola numquam) */
    si (   ancora_via != NIHIL || causa == NIHIL
        || !_continet(*causa, "ancora ignota"))
    {
        redde FALSUM;
    }
    _radicem_arcessere(catena, numerus);
    redde fiducia_catena_iudicare(catena, numerus, hospes,
        ip_mensura ? ip : NIHIL, ip_mensura, ancora_via,
        _ancorae_systematis, causa, piscina);
}

/* via NIHIL: repositorium Windows numeratur (via_usa id nominat); via
 * data: fasciculus PEM, ut sub POSIX */
b32
fiducia_fasciculum_describere (
    constans character* via,
                   i32* ancorae,
                   i32* omissae,
                chorda* via_usa,
                chorda* causa,
               Piscina* piscina)
{
    FiduciaAncorae* r;
               i32  numerus;
               i64  summa;

    si (via != NIHIL)
    {
        redde fiducia_catena_fasciculum_describere(via, ancorae,
            omissae, via_usa, causa, piscina);
    }
    si (ancorae)
    {
        *ancorae = ZEPHYRUM;
    }
    si (omissae)
    {
        *omissae = ZEPHYRUM;
    }
    si (via_usa)
    {
        via_usa->datum    = NIHIL;
        via_usa->mensura  = ZEPHYRUM;
    }
    r = fiducia_ancorae_creare();
    si (r == NIHIL || !_repositorium_percurrere(r, &numerus, &summa))
    {
        fiducia_ancorae_destruere(r);
        si (causa && piscina)
        {
            *causa = chorda_ex_literis("repositorium certificatorum "
                "Windows (ROOT) aperiri non potest", piscina);
        }
        redde FALSUM;
    }
    si (ancorae)
    {
        *ancorae = fiducia_ancorae_numerus(r);
    }
    si (omissae)
    {
        *omissae = fiducia_ancorae_omissae(r);
    }
    si (via_usa && piscina)
    {
        *via_usa = chorda_ex_literis("repositorium Windows ROOT",
            piscina);
    }
    fiducia_ancorae_destruere(r);
    redde VERUM;
}

b32
fiducia_folium_describere (
    constans FiduciaCertificatum* folium,
                   FiduciaFolium* exitus,
                         Piscina* piscina)
{
    redde fiducia_catena_folium_describere(folium, exitus, piscina);
}

#else
nomen integer fiducia_windows_vacuum;
#endif
