/* systema_posix.h - Supplementum POSIX/Darwin superficiei systematis
 *
 * Supplementum ad systema_c89.h. Duo modi consumptionis:
 * (1) oneratores officinae (cursor, fusor) plagulam TOTAM
 * concatenant in parsuram unam; (2) superficies iudicii tres
 * (examen, percursus, legatus - design B 2026-07-27) sectiones
 * DERIVANT ex inclusionibus plagulae iudicatae ipsius - marca
 * sectio caput= infra quam plagulam evocet dicit, semper= basim
 * omnibus dat, poscit= dependentias trahit.
 *
 * FORMAE HIC VERAE SUNT (non syntheticae!): membra structurarum
 * dereferantur ab interpretatis et monstratores hospiti VERO
 * traduntur (stat/gettimeofday aedificata scribunt per formam
 * hospitis). Ergo forma quaeque contra capita vera clang certificatur
 * - PORTA auspex_posix (officina/auspex_posix.sh). Mensurae Darwin
 * arm64, inodus 64-bit: stat 144, timeval 16, timespec 16 octeti.
 *
 * Typi iam in systema_c89.h (size_t, time_t, FILE...) NON iterantur -
 * concatenatio redefinitionem vetat.
 */


/* ==================================================
 * <sectio semper="verum"/>
 * Typi fundamentales POSIX (Darwin) - BASIS omnium sectionum
 * ================================================== */

typedef long               intptr_t;      /* stdint.h - C99, corpus */
/* stdint.h - typi latitudinis exactae (C99; vendor/bearssl_amalgama.h,
 * tls-bearssl T1 R3). LP64: 64 bit ut long (praecedens intptr_t; C89
 * 'long long' non novit). Formae per officina/auspex_posix.sh */
typedef signed char        int8_t;
typedef short              int16_t;
typedef int                int32_t;
typedef long               int64_t;
typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned int       uint32_t;
typedef unsigned long      uint64_t;
typedef int                dev_t;
typedef unsigned short     mode_t;
typedef unsigned short     nlink_t;
typedef unsigned long long ino_t;         /* inodus 64-bit */
typedef unsigned int       uid_t;
typedef unsigned int       gid_t;
typedef long long          off_t;
typedef long long          blkcnt_t;
typedef int                blksize_t;
typedef int                suseconds_t;   /* tv_usec 32-bit! */


/* ==================================================
 * <sectio caput="sys/time.h"/>
 * ================================================== */

struct timespec {
    time_t tv_sec;
    long   tv_nsec;
};

struct timeval {
    time_t      tv_sec;
    suseconds_t tv_usec;
};

int gettimeofday(struct timeval* tp, void* tzp);


/* ==================================================
 * <sectio caput="time.h" poscit="sys/time.h"/>
 * time.h POSIX (time/clock/time_t in systema_c89.h ut C89 - hae
 * solae POSIX sunt). poscit: struct timespec.
 * ================================================== */

/* Successor usleep, quod XPG7 sustulit (codex 87 usum eius flagat).
 *
 * ABERAT hinc usque ad 2026-08-13, et absentia LAQUEUS erat: codex
 * 87 usleep obsoletum dicebat et 'pro eo nanosleep' suadebat -
 * deinde lexicon nanosleep ipsum ut vocationem implicitam flagabat.
 * Instrumentum in foveam suam ducebat. Mensuratum in lib/manus.c,
 * quae monitum secuta est et alterum monitum accepit. */
int nanosleep(const struct timespec* petitum,
    struct timespec* reliquum);

/* horologium monotonum (analytica T2, tools/mensor.c: duratio cursus
 * quae horologio muri mutato non fallitur). Darwin clockid_t enum est
 * (magnitudo int); valores Darwin, auspex_posix.sh eos certificat. */
typedef int clockid_t;
#define CLOCK_REALTIME  0
#define CLOCK_MONOTONIC 6
/* horologium VIGILANS (colloquia T8d0, lib/processus_posix.c,
 * tools/mensor.c): Darwin CLOCK_MONOTONIC somnum numerat, hoc non */
#define CLOCK_UPTIME_RAW 8

int clock_gettime(clockid_t horologium, struct timespec* tempus);


/* ==================================================
 * <sectio caput="sys/stat.h" poscit="sys/time.h"/>
 * sys/stat.h (forma Darwin arm64, 144 octeti - certificata).
 * poscit: struct timespec (st_atimespec et cetera).
 * ================================================== */

struct stat {
    dev_t           st_dev;
    mode_t          st_mode;
    nlink_t         st_nlink;
    ino_t           st_ino;
    uid_t           st_uid;
    gid_t           st_gid;
    dev_t           st_rdev;
    struct timespec st_atimespec;
    struct timespec st_mtimespec;
    struct timespec st_ctimespec;
    struct timespec st_birthtimespec;
    off_t           st_size;
    blkcnt_t        st_blocks;
    blksize_t       st_blksize;
    unsigned int    st_flags;
    unsigned int    st_gen;
    int             st_lspare;
    long long       st_qspare[2];
};

#define S_IFMT  0170000
#define S_IFDIR 0040000
#define S_IFREG 0100000
#define S_IFLNK 0120000   /* iter_directoria est_nexus (2026-10-22) */
#define S_IFSOCK 0140000  /* filum_status est_socket (canalis T1) */

#define S_ISDIR(m) (((m) & S_IFMT) == S_IFDIR)
#define S_ISREG(m) (((m) & S_IFMT) == S_IFREG)
#define S_ISLNK(m) (((m) & S_IFMT) == S_IFLNK)
#define S_ISSOCK(m) (((m) & S_IFMT) == S_IFSOCK)

#define S_IRUSR 0400
#define S_IWUSR 0200
#define S_IXUSR 0100

/* nomina compatibilitatis POSIX (Darwin: macra ad timespec) */
#define st_atime st_atimespec.tv_sec
#define st_mtime st_mtimespec.tv_sec
#define st_ctime st_ctimespec.tv_sec

/* <gradus titulus="stat" genus="canalis" pro="lectiones_stat (eadem forma), filum_status, filum_existit, filum_mensura"/> (codex 96) */
int stat(const char* via, struct stat* sedes);
/* <gradus titulus="mkdir" genus="scriptura"
 *  pro="filum_directorium_creare (aut _si_necesse, _cum_modo)"/>
 * (codex 97) */
int mkdir(const char* via, mode_t modus);
/* <gradus titulus="chmod" genus="scriptura"
 *  pro="filum_modum_ponere"/> (codex 97) */
int chmod(const char* via, mode_t modus);
/* utimensat: tempora nanosecundorum, nexum ipsum si vexillum
 * AT_SYMLINK_NOFOLLOW (clonatio_posix, 2026-12-14) */
/* <gradus titulus="utimensat" genus="scriptura"/> (codex 97) */
int utimensat(int fossa, const char* via,
    const struct timespec tempora[2], int vexilla);
/* lstat: nexum IPSUM describit, non destinationem
 * (filum_arborem_delere, 2026-09-14) */
/* <gradus titulus="lstat" genus="canalis" pro="filum_status"/> (codex 96) */
int lstat(const char* via, struct stat* sedes);
/* fstatat: via ad fossam directorii relativa (AT_FDCWD = cwd) -
 * oraculum effectuum eam interponit (effectus T5, 2026-10-05) */
int fstatat(int fossa, const char* via, struct stat* sedes,
    int vexilla);
/* fstat: per fossam iam apertam - via nulla, ergo non canalis
 * (custodia_secretum_parare, 2026-10-17) */
int fstat(int fossa, struct stat* sedes);


/* ==================================================
 * <sectio caput="unistd.h"/>
 * unistd.h (pars parva - Unda 1; opendir/readdir Unda 1b nomine -
 * IMPLETA in Unda 3, sectio dirent.h infra)
 * ================================================== */

char* getcwd(char* sedes, size_t mensura);
/* <gradus titulus="unlink" genus="scriptura" pro="filum_delere"/>
 * (codex 97) */
int   unlink(const char* via);
/* rmdir + symlink: filum_arborem_delere et probatio (2026-09-14) */
/* <gradus titulus="rmdir" genus="scriptura"
 *  pro="filum_delere (directorium vacuum), filum_arborem_delere"/>
 * (codex 97) */
int   rmdir(const char* via);
/* <gradus titulus="symlink" genus="scriptura"/> (codex 97;
 * fixurae probationum: tolera per sedem) */
int   symlink(const char* fons, const char* nexus);
/* link: aerarium (2026-12-09) - creatio atomica SINE superscriptione
 * (link recusat si destinatio adest; rename superscriberet) */
/* <gradus titulus="link" genus="scriptura"/> (codex 97; tolera per
 * sedem) */
int   link(const char* fons, const char* nexus);


/* ==================================================
 * UNDA 2 (tractus hospitii 2026-07-20): fossae + signa + processus.
 * Valores macrorum Darwin certificati per auspex_posix (porta eadem
 * quae formas certificat - valor falsus in syscallum verum flueret).
 * ================================================== */

/* <sectio semper="verum"/> Typi Unda 2 - BASIS: socklen_t sectionem
 * socketorum tenet, ssize_t unistd, pid_t signal/wait */
typedef int          pid_t;
typedef long         ssize_t;
typedef unsigned int socklen_t;
typedef unsigned int useconds_t;

/* <sectio caput="unistd.h"/> unistd.h - processus + I/O crudum */
pid_t   fork(void);
int     pipe(int* fossae);
ssize_t read(int fossa, void* sedes, size_t mensura);
ssize_t write(int fossa, const void* datum, size_t mensura);
int     close(int fossa);
/* fsync: datum in disco ante reditum (filum_appendere_firmiter,
 * custodia_secretum_parare) */
int     fsync(int fossa);
void    _exit(int status);
/* <gradus titulus="usleep" genus="obsoletum" pro="nanosleep"/>
 * XSI obsoletum: XPG7 sustulit - sub postulatis strictis glibc/musl
 * evanescit (sonda 2026-08-03 mensuravit). Codex 87 usum flagat. */
int     usleep(useconds_t microsecunda);
int     dup2(int fossa_vetus, int fossa_nova);
int     execvp(const char* plagula, char* const argumenta[]);
/* execv: semita EXPLICITA (execvp PATH scrutatur). Instrumentum quod
 * binarium nominatum detrahit hanc vult, non illam. */
int     execv(const char* plagula, char* const argumenta[]);
/* setsid: sessio nova - proles ab horto terminali SOLVITUR, ergo
 * instrumentum exire potest dum applicatio vivit. */
pid_t   setsid(void);
/* tcgetpgrp: grex frontalis terminalis (pseudoterminale_posix, vicus
 * quies T2b - tmux solum cum programma in fronte mutatur) */
pid_t   tcgetpgrp(int fossa);
/* execve, access, faccessat: oraculum effectuum (effectus T5,
 * 2026-10-05) eas interponit - execve cum ambitu explicito; access
 * et faccessat (sys/unistd.h, per unistd.h) exsistentiam probant */
int     execve(const char* plagula, char* const argumenta[],
               char* const ambitus[]);
/* <gradus titulus="access" genus="canalis" pro="via_existit, filum_existit"/> (codex 96) */
int     access(const char* via, int modus);
/* modi access() (Darwin = POSIX communes) */
#define F_OK 0
#define X_OK 1
#define W_OK 2
#define R_OK 4
int     faccessat(int fossa, const char* via, int modus, int vexilla);
unsigned int alarm(unsigned int secunda);
/* chdir: directorium infantis pseudoterminalis (B3, 2026-10-06) */
int     chdir(const char* via);

/* <sectio caput="stdlib.h"/> stdlib.h POSIX (getenv in systema_c89.h
 * ut C89; hae POSIX solae) */
int setenv(const char* nomen, const char* valor, int superscribere);
int unsetenv(const char* nomen);
char* realpath(const char* via, char* plena);
int putenv(char* par);

/* <sectio caput="unistd.h"/> unistd.h - fossae normales */
#define STDIN_FILENO  0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2

/* <sectio caput="signal.h"/> signal.h (valores signorum communes) */
#define SIGHUP  1
#define SIGINT  2
#define SIGQUIT 3
#define SIGKILL 9
#define SIGPIPE 13
#define SIGALRM 14
#define SIGTERM 15

int kill(pid_t processus, int signum);

/* <sectio caput="sys/wait.h"/> sys/wait.h - macrota ut functiones
 * declarata (forma sufficit; silva signaturam petit, non
 * expansionem) */
#define WNOHANG   1     /* Darwin: 0x00000001 */
#define WUNTRACED 2     /* Darwin: 0x00000002 */

pid_t waitpid(pid_t processus, int* status, int optiones);
int WIFEXITED(int status);
int WEXITSTATUS(int status);
int WIFSIGNALED(int status);
int WTERMSIG(int status);

/* <sectio caput="fcntl.h,sys/file.h"/> fcntl.h (valores Darwin;
 * sys/file.h Darwin sys/fcntl.h includit: LOCK_* et flock ibi) */
#define O_NONBLOCK 0x0004
#define O_RDONLY   0x0000
#define O_WRONLY   0x0001
#define O_RDWR     0x0002
#define O_APPEND   0x0008
#define O_CREAT    0x0200
#define O_TRUNC    0x0400
#define O_EXCL     0x0800
#define O_NOFOLLOW 0x0100
#define O_CLOEXEC  0x01000000
/* O_EVTONLY (Darwin): descriptor solum pro notitiis kqueue - nullum
 * octetum legitur, volumen eicere non impedit (specula, vicus quies
 * T6c) */
#define O_EVTONLY  0x8000
#define F_GETFL    3
#define F_SETFL    4
#define F_SETFD    2
#define F_GETFD    1
#define FD_CLOEXEC 1

int fcntl(int fossa, int mandatum, ...);
/* <gradus titulus="open" genus="canalis" pro="filum_lector_aperire, filum_scriptor_aperire"/> (codex 96) */
int open(const char* via, int vexilla, ...);
/* openat + AT_FDCWD (Darwin -2): oraculum effectuum (effectus T5,
 * 2026-10-05); valor per auspex_posix certificatur */
#define AT_FDCWD   -2
/* *at: nexum ipsum, non destinationem (Darwin 0x0020; clonatio_posix,
 * 2026-12-14); valor per auspex_posix certificatur */
#define AT_SYMLINK_NOFOLLOW 0x0020
int openat(int fossa, const char* via, int vexilla, ...);

/* flock(2) - BSD, non POSIX (filum_seram_capere, 2026-09-29) */
#define LOCK_SH    0x01
#define LOCK_EX    0x02
#define LOCK_NB    0x04
#define LOCK_UN    0x08

int flock(int fossa, int operatio);

/* <sectio caput="sys/select.h,sys/time.h" poscit="sys/time.h"/>
 * sys/select.h - fd_set opacum (silva membra non tangit; FD_*
 * ut functiones declarata, ut sys/wait.h supra).
 * poscit: struct timeval (parametrum morae in select).
 * caput alterum sys/time.h: Darwin select/fd_set etiam per
 * sys/time.h praebet (mos BSD) - tessera_pons ita includit. */
typedef struct { int __opacum[32]; } fd_set;

void FD_ZERO(fd_set* copia);
void FD_SET(int fossa, fd_set* copia);
void FD_CLR(int fossa, fd_set* copia);
int  FD_ISSET(int fossa, fd_set* copia);

int select(int numerus, fd_set* legendi, fd_set* scribendi,
           fd_set* errantes, struct timeval* mora);

/* <sectio caput="errno.h"/> errno.h (valores Darwin communes; errno
 * ipsum in systema_c89.h) */
#define ENOENT      2
#define EINTR       4
#define EAGAIN      35
#define EWOULDBLOCK 35
#define EISCONN     56
#define EINPROGRESS 36   /* connect non-blocans pergit (http-vocatio T3) */
#define ECONNABORTED 53  /* accept: par ante acceptionem abiit (canalis T1) */

/* <sectio caput="sys/socket.h,netinet/in.h,netinet/tcp.h"/>
 * sys/socket.h + netinet/in.h + netinet/tcp.h (valores Darwin) */
#define SOL_SOCKET   0xffff
#define SO_REUSEADDR 0x0004
#define SO_KEEPALIVE 0x0008
#define SO_ERROR     0x1007  /* getsockopt: erratum connexionis pendentis */
/* <gradus titulus="SO_NOSIGPIPE" genus="vernaculum" pro="MSG_NOSIGNAL"/>
 * Darwin solum - Linux nomen nescit (sonda 2026-08-03); via Linux =
 * MSG_NOSIGNAL per send aut SIGPIPE ignorare. Codex 86 usum flagat. */
#define SO_NOSIGPIPE 0x1022
/* send() sine SIGPIPE - Darwin quoque (SDK 0x80000). Necessarium: socket
 * AF_UNIX acceptum POSTQUAM par iam clausit SO_NOSIGPIPE NON observat
 * (signum XIII; canalis T2, sonda 2026-10-21) */
#define MSG_NOSIGNAL 0x80000
#define IPPROTO_TCP  6
#define TCP_NODELAY  0x01

int getsockopt(int fossa, int gradus, int titulus, void* valor,
               socklen_t* mensura);
int setsockopt(int fossa, int gradus, int titulus, const void* valor,
               socklen_t mensura);

/* promotio ex blocis tcp_posix (01KYB2Z7XA, 2026-07-27) -
 * transcriptio verbatim, formae Darwin certificatae */
#define AF_UNSPEC   0
#define AF_UNIX     1    /* canalis localis (canalis T1) */
#define AF_INET     2
#define AF_INET6    30   /* Darwin (Linux 10) - familia IPv6, nomina.h */
#define SOCK_STREAM 1
#define SO_RCVTIMEO 0x1006
#define SO_SNDTIMEO 0x1005
#define INADDR_ANY  0u
/* 127.0.0.1 - quaeque probatio quae ansam localem ligat eo utitur
 * (probatio_manus mensuravit) */
#define INADDR_LOOPBACK 0x7f000001u

struct sockaddr {
    unsigned char sa_len;
    unsigned char sa_family;
    char          sa_data[14];
};

struct in_addr {
    unsigned int s_addr;
};

struct sockaddr_in {
    unsigned char  sin_len;
    unsigned char  sin_family;
    unsigned short sin_port;
    struct in_addr sin_addr;
    char           sin_zero[8];
};

unsigned short htons(unsigned short valor);
unsigned int   htonl(unsigned int valor);
unsigned short ntohs(unsigned short valor);

int socket(int genus, int forma, int protocollum);
int bind(int fossa, const struct sockaddr* titulus, socklen_t mensura);
int listen(int fossa, int agmen);
int accept(int fossa, struct sockaddr* titulus, socklen_t* mensura);
int connect(int fossa, const struct sockaddr* titulus,
            socklen_t mensura);
int getsockname(int fossa, struct sockaddr* titulus,
                socklen_t* mensura);
int getpeername(int fossa, struct sockaddr* titulus,
                socklen_t* mensura);
ssize_t send(int fossa, const void* buffer, size_t mensura,
             int vexilla);
ssize_t recv(int fossa, void* buffer, size_t mensura, int vexilla);
/* par fossarum connexarum (probatio_canalis: nosigpipe) */
int socketpair(int genus, int forma, int protocollum, int* fossae);
/* latus unum claudere (mcp_canalis_pons: EOF intrae -> SHUT_WR,
 * responsa adhuc leguntur; canalis T2) */
#define SHUT_RD   0
#define SHUT_WR   1
#define SHUT_RDWR 2
int shutdown(int fossa, int quomodo);

/* <sectio caput="sys/un.h"/> sys/un.h - inscriptio AF_UNIX (forma
 * Darwin: sun_len, sun_family, sun_path[104]; canalis T1) */
struct sockaddr_un {
    unsigned char sun_len;
    unsigned char sun_family;
    char          sun_path[104];
};

/* <sectio caput="arpa/inet.h"/> arpa/inet.h */
const char* inet_ntop(int genus, const void* fons, char* destinatio,
                      socklen_t mensura);

/* <sectio caput="netdb.h" poscit="sys/socket.h"/> netdb.h
 * (forma Darwin: ai_canonname ANTE ai_addr - contra Linucem!
 * certificatur; poscit: struct sockaddr) */
struct addrinfo {
    int              ai_flags;
    int              ai_family;
    int              ai_socktype;
    int              ai_protocol;
    socklen_t        ai_addrlen;
    char*            ai_canonname;
    struct sockaddr* ai_addr;
    struct addrinfo* ai_next;
};

int getaddrinfo(const char* hospes, const char* servitium,
                const struct addrinfo* consilia,
                struct addrinfo** fructus);
void freeaddrinfo(struct addrinfo* fructus);
const char* gai_strerror(int status);
/* vexilla et erratum (valores Darwin; nomina_posix.c, 2026-10-22) */
#define AI_NUMERICHOST  0x00000004
#define AI_NUMERICSERV  0x00001000
#define EAI_NONAME      8

/* <sectio caput="net/if.h"/> net/if.h - vexilla interfacierum
 * (valores Darwin; IFF_UP et IFF_LOOPBACK soli adhibentur) */
#define IFF_UP       0x1
#define IFF_LOOPBACK 0x8

/* <sectio caput="ifaddrs.h" poscit="sys/socket.h"/> ifaddrs.h -
 * enumeratio interfacierum (rete_posix.c). poscit: struct sockaddr.
 * Forma Darwin: ifa_data ULTIMUM (ut in Linuce); ifa_dstaddr in
 * Linuce 'ifa_ifu' unio est, sed campum eum non tangimus - ergo
 * mensura et offsets priores sufficiunt. */
struct ifaddrs {
    struct ifaddrs*  ifa_next;
    char*            ifa_name;
    unsigned int     ifa_flags;
    struct sockaddr* ifa_addr;
    struct sockaddr* ifa_netmask;
    struct sockaddr* ifa_dstaddr;
    void*            ifa_data;
};

int  getifaddrs(struct ifaddrs** tabulatum);
void freeifaddrs(struct ifaddrs* tabulatum);

/* <sectio caput="poll.h"/> poll.h (promotio ex bloco reactoris) */
#define POLLIN  0x0001
#define POLLOUT 0x0004
#define POLLERR 0x0008
#define POLLHUP 0x0010

typedef unsigned int nfds_t;

struct pollfd {
    int   fd;
    short events;
    short revents;
};

int poll(struct pollfd* fossae, nfds_t numerus, int mora);


/* ==================================================
 * UNDA 3 (re-pinnatio exclusionum 2026-07-27): dirent + mman +
 * termios + ioctl + utime + supplementa stdio/unistd/signal/errno.
 * Classes ex classificatione XXXVIII REICE mensuratae: dirent
 * XXIV plagulas sanat (ansa ambulationis corporis ubique eadem).
 * Formae contra capita vera per auspex_posix certificatae.
 * ================================================== */

/* <sectio caput="dirent.h"/> dirent.h (forma Darwin, inodus 64-bit;
 * DIR opacum - monstrator solus traditur, magnitudo numquam) */
typedef struct _telldir DIR;

struct dirent {
    ino_t              d_ino;
    unsigned long long d_seekoff;
    unsigned short     d_reclen;
    unsigned short     d_namlen;
    unsigned char      d_type;
    char               d_name[1024];
};

#define DT_UNKNOWN 0    /* iter_directoria est_nexus (2026-10-22) */
#define DT_DIR 4
#define DT_LNK 10

/* <gradus titulus="opendir" genus="canalis" pro="iter_directoria"/> (codex 96) */
DIR*           opendir(const char* via);
struct dirent* readdir(DIR* dir);
int            closedir(DIR* dir);

/* <sectio caput="sys/mman.h"/> sys/mman.h (valores Darwin) */
#define PROT_NONE   0x00     /* spatium absentiae (M5b II.1b) */
#define PROT_READ   0x01
#define PROT_WRITE  0x02
#define PROT_EXEC   0x04     /* memoria_exsecutabilis (M5 T4) */
#define MAP_SHARED  0x0001   /* circulus: probatio duorum processuum (sonus S3a) */
#define MAP_PRIVATE 0x0002
#define MAP_JIT     0x0800   /* memoria_exsecutabilis (M5 T4) */
#define MAP_ANON    0x1000
/* mprotect: tutela paginarum mutatur (memoria_exsecutabilis_posix,
 * 2026-12-14) */
int mprotect(void* sedes, size_t mensura, int tutela);
#define MAP_FAILED  ((void*)-1)

void* mmap(void* sedes, size_t mensura, int tutela, int vexilla,
           int fossa, off_t offset);
int   munmap(void* sedes, size_t mensura);

/* <sectio caput="pthread.h"/> pthread.h - solum scriptura JIT per
 * filum (macOS 11+; memoria_exsecutabilis, officina M5 T4). Fila
 * ipsa domus non adhibet. */
void pthread_jit_write_protect_np(int tutela);
/* status JIT per filum in filio post fork restituendus (worklog
 * memoria_exsecutabilis_macos 2026-11-10) */
int  pthread_atfork(void (*ante)(void), void (*in_parente)(void),
                    void (*in_filio)(void));

/* <sectio caput="libkern/OSCacheControl.h"/> libkern/OSCacheControl.h
 * (memoria_exsecutabilis, officina M5 T4) */
void sys_icache_invalidate(void* initium, size_t mensura);

/* <sectio caput="termios.h"/> termios.h (forma Darwin arm64:
 * tcflag_t = unsigned long, NCCS 20) */
struct termios {
    unsigned long c_iflag;
    unsigned long c_oflag;
    unsigned long c_cflag;
    unsigned long c_lflag;
    unsigned char c_cc[20];
    unsigned long c_ispeed;
    unsigned long c_ospeed;
};

#define TCSAFLUSH 2
#define ISIG      0x00000080
/* ECHO: aerarium (2026-12-09) - phrasis sine resonantia legitur */
#define ECHO      0x00000008
#define VINTR     8
#define VQUIT     9
#define VMIN      16
#define VTIME     17

#define _POSIX_VDISABLE 0xff

int  tcgetattr(int fossa, struct termios* modus);
int  tcsetattr(int fossa, int quando, const struct termios* modus);
void cfmakeraw(struct termios* modus);

/* <sectio caput="sys/ioctl.h"/> sys/ioctl.h (winsize + TIOCGWINSZ) */
struct winsize {
    unsigned short ws_row;
    unsigned short ws_col;
    unsigned short ws_xpixel;
    unsigned short ws_ypixel;
};

#define TIOCGWINSZ 0x40087468UL
/* pseudoterminale (B3, 2026-10-06): magnitudo ponenda; terminale
 * regens sessionis novae */
#define TIOCSWINSZ 0x80087467UL
#define TIOCSCTTY  0x20007461UL

int ioctl(int fossa, unsigned long petitio, ...);

/* <sectio caput="utime.h"/> utime.h */
struct utimbuf {
    time_t actime;
    time_t modtime;
};

/* utime tempus plagulae mutat - photographiae fabricae id comparant */
/* <gradus titulus="utime" genus="scriptura"/> (codex 97) */
int utime(const char* via, const struct utimbuf* tempora);

/* <sectio caput="stdio.h"/> stdio.h POSIX (FILE* ex fossa; snprintf
 * C99/POSIX-2001 - Darwin sub c89 permissive exponit, glibc celat
 * sine postulatis: VII plagulae nuclei 'vocatio implicita' ferebant
 * quia hic aberat - percursus glibc 2026-08-03 aperuit) */
FILE* fdopen(int fossa, const char* modus);
int   snprintf(char* effusio, size_t mensura, const char* forma, ...);
FILE* popen(const char* mandatum, const char* modus);
int   pclose(FILE* fluxus);

/* <sectio caput="unistd.h"/> unistd.h - supplementa Undae 3 */
int dup(int fossa);
int isatty(int fossa);
/* readlink: scopus nexus, SINE terminatore (clonatio_posix,
 * 2026-12-14) */
ssize_t readlink(const char* via, char* alveus, size_t capacitas);

/* <sectio caput="signal.h"/> signal.h POSIX (sigaction + signa
 * terminalia; sig_atomic_t/signal/raise in systema_c89.h ut C89) */
typedef unsigned int sigset_t;

/* forma Darwin vera: unio tractatorum + macra (officina M5 T6:
 * sa_sigaction cum SA_SIGINFO). siginfo_t forma vera (CIV octeti;
 * officina M5 T9: tractator effugii si_addr legit - inscriptio
 * vitii stivam exhaustam prodit). */
union sigval {
    int   sival_int;
    void* sival_ptr;
};

typedef struct __siginfo {
    int           si_signo;
    int           si_errno;
    int           si_code;
    int           si_pid;       /* pid_t */
    unsigned int  si_uid;       /* uid_t */
    int           si_status;
    void*         si_addr;
    union sigval  si_value;
    long          si_band;
    unsigned long __pad[7];
} siginfo_t;

union __sigaction_u {
    void (*__sa_handler)(int);
    void (*__sa_sigaction)(int, siginfo_t*, void*);
};

struct sigaction {
    union __sigaction_u __sigaction_u;
    sigset_t            sa_mask;
    int                 sa_flags;
};

#define sa_handler   __sigaction_u.__sa_handler
#define sa_sigaction __sigaction_u.__sa_sigaction

#define SIGBUS   10
#define SIGCONT  19
#define SIGTSTP  18
#define SIGWINCH 28
/* pseudoterminale (B3, 2026-10-06): infans signa ordinaria recipit */
#define SIGCHLD  20
#define SIGTTIN  21
#define SIGTTOU  22
/* reactor signa (hospitium v3 T1, 2026-10-16): signa usoris et
 * restitutio vocationum (valores Darwin, ut ceteri) */
#define SIGUSR1  30
#define SIGUSR2  31
#define SA_RESTART 0x0002
/* effugium officinae (M5 T6): tractator in acervo alterno */
#define SA_ONSTACK  0x0001
#define SA_SIGINFO  0x0040
#define SS_DISABLE  0x0004
#define MINSIGSTKSZ 32768
#define SIGSTKSZ    131072

typedef struct __darwin_sigaltstack {
    void*  ss_sp;
    size_t ss_size;
    int    ss_flags;
} stack_t;

/* contextus signi (arm64, forma non opaca): pc et fp e
 * uc_mcontext->__ss. __ns (status NEON, XVI-ordinatus) omissum -
 * magnitudo mcontext numquam sumitur; offsets certificantur. */
struct __darwin_arm_exception_state64 {
    unsigned long long __far;
    unsigned int       __esr;
    unsigned int       __exception;
};

struct __darwin_arm_thread_state64 {
    unsigned long long __x[29];
    unsigned long long __fp;
    unsigned long long __lr;
    unsigned long long __sp;
    unsigned long long __pc;
    unsigned int       __cpsr;
    unsigned int       __pad;
};

struct __darwin_mcontext64 {
    struct __darwin_arm_exception_state64 __es;
    struct __darwin_arm_thread_state64    __ss;
};

typedef struct __darwin_mcontext64* mcontext_t;

typedef struct __darwin_ucontext {
    int                       uc_onstack;
    sigset_t                  uc_sigmask;
    stack_t                   uc_stack;
    struct __darwin_ucontext* uc_link;
    size_t                    uc_mcsize;
    mcontext_t                uc_mcontext;
} ucontext_t;

int sigaction(int signum, const struct sigaction* actio,
              struct sigaction* pristina);
int sigemptyset(sigset_t* copia);
int sigaltstack(const stack_t* novus, stack_t* pristinus);

/* <sectio caput="setjmp.h"/> setjmp.h POSIX (jmp_buf/setjmp in
 * systema_c89.h; arm64 _JBLEN XLVIII, sigjmp_buf unum plus) */
typedef int sigjmp_buf[49];

int  sigsetjmp(sigjmp_buf ambitus, int signa_servare);
void siglongjmp(sigjmp_buf ambitus, int valor);

/* <sectio caput="errno.h"/> errno.h - supplementa Undae 3 */
#define EEXIST 17
/* clonatio_posix (2026-12-14): via nimis longa; res non sustenta
 * (valores Darwin) */
#define ENAMETOOLONG 63
#define ENOTSUP      45
/* pseudoterminale (B3): latus servum clausum -> lectio magistri */
#define EIO    5

/* <sectio caput="sys/utsname.h"/> sys/utsname.h - nomina systematis
 * (Unda 4, pro machina.h). Formae Darwin MENSURATAE 2026-08-13:
 * _SYS_NAMELEN CCLVI, struct utsname MCCLXXX octeti, campi quini
 * contigui (release ad 512, machine ad 1024). */
#define _SYS_NAMELEN 256

struct utsname {
    char sysname[_SYS_NAMELEN];
    char nodename[_SYS_NAMELEN];
    char release[_SYS_NAMELEN];
    char version[_SYS_NAMELEN];
    char machine[_SYS_NAMELEN];
};

int uname(struct utsname* nomina);

/* <sectio caput="unistd.h"/> unistd.h - identitas processus */
pid_t getpid(void);
/* uid effectivus; uid paris socketi AF_UNIX (Darwin/BSD; Linux
 * SO_PEERCRED) - canalis T1 */
uid_t geteuid(void);
int   getpeereid(int fossa, uid_t* uid, gid_t* gid);
/* custos cursus (colloquia T8b, tools/mensor.c): vocans incipere */
pid_t getppid(void);

/* <sectio caput="unistd.h"/> unistd.h - sysconf (Unda 4)
 * Valor _SC_NPROCESSORS_ONLN Darwin LVIII mensuratus; Linux LXXXIV
 * differt - hic shim Darwin describit, dum compilatio vera capita
 * vera adhibet. */
long sysconf(int nomen);
#define _SC_NPROCESSORS_ONLN 58

/* <sectio caput="dlfcn.h"/> dlfcn.h - bibliothecae dynamicae (runae
 * U3, 2026-09-28: tools/runae_oraculum.c ICU4C per titulos aperit).
 * Valores Darwin; auspex_posix.sh eos certificat. */
#define RTLD_LAZY   0x1
#define RTLD_NOW    0x2
#define RTLD_LOCAL  0x4
#define RTLD_GLOBAL 0x8

void* dlopen(const char* via, int modus);
void* dlsym(void* bibliotheca, const char* titulus);
int   dlclose(void* bibliotheca);
char* dlerror(void);

/* <sectio caput="util.h" poscit="termios.h,sys/ioctl.h"/> util.h
 * (BSD; Linux pty.h + -lutil) - openpty: par pseudo-terminalis una
 * vocatione (pseudoterminale B3, decisio XI). Forma Darwin: modus et
 * fenestra non constantes. */
int openpty(int* magister, int* servus, char* titulus,
            struct termios* modus, struct winsize* fenestra);

/* <sectio caput="sys/resource.h" poscit="sys/time.h"/> sys/resource.h -
 * usus processuum (analytica T2, tools/mensor.c: RSS maxima et tempus
 * CPU prolis post messem). Forma Darwin CXLIV octeti: timeval bis,
 * deinde XIV long. ru_maxrss in Darwin OCTETI sunt (Linux: KiB). */
struct rusage {
    struct timeval ru_utime;
    struct timeval ru_stime;
    long           ru_maxrss;
    long           ru_ixrss;
    long           ru_idrss;
    long           ru_isrss;
    long           ru_minflt;
    long           ru_majflt;
    long           ru_nswap;
    long           ru_inblock;
    long           ru_oublock;
    long           ru_msgsnd;
    long           ru_msgrcv;
    long           ru_nsignals;
    long           ru_nvcsw;
    long           ru_nivcsw;
};

#define RUSAGE_SELF     0
#define RUSAGE_CHILDREN (-1)

int getrusage(int quis, struct rusage* usus);

/* rlimit: aerarium (2026-12-09) - RLIMIT_CORE nullus, ne imago
 * memoriae secreta in discum effundat. Forma Darwin XVI octeti. */
struct rlimit {
    unsigned long long rlim_cur;
    unsigned long long rlim_max;
};

#define RLIMIT_CORE 4

int setrlimit(int opes, const struct rlimit* finis);

/* rusage_info_v4 (credo memoria T1, 2026-10-19: lib/memoria_processus_
 * macos.c) - forma Darwin CCXCVI octeti: uuid XVI, deinde XXXV
 * uint64_t. Lecta: ri_resident_size (LXIV), ri_phys_footprint (LXXII),
 * ri_lifetime_max_phys_footprint (CCXL) - per officina/auspex_posix.sh */
#define RUSAGE_INFO_V4  4
typedef void* rusage_info_t;
struct rusage_info_v4 {
    uint8_t  ri_uuid[16];
    uint64_t ri_user_time;
    uint64_t ri_system_time;
    uint64_t ri_pkg_idle_wkups;
    uint64_t ri_interrupt_wkups;
    uint64_t ri_pageins;
    uint64_t ri_wired_size;
    uint64_t ri_resident_size;
    uint64_t ri_phys_footprint;
    uint64_t ri_proc_start_abstime;
    uint64_t ri_proc_exit_abstime;
    uint64_t ri_child_user_time;
    uint64_t ri_child_system_time;
    uint64_t ri_child_pkg_idle_wkups;
    uint64_t ri_child_interrupt_wkups;
    uint64_t ri_child_pageins;
    uint64_t ri_child_elapsed_abstime;
    uint64_t ri_diskio_bytesread;
    uint64_t ri_diskio_byteswritten;
    uint64_t ri_cpu_time_qos_default;
    uint64_t ri_cpu_time_qos_maintenance;
    uint64_t ri_cpu_time_qos_background;
    uint64_t ri_cpu_time_qos_utility;
    uint64_t ri_cpu_time_qos_legacy;
    uint64_t ri_cpu_time_qos_user_initiated;
    uint64_t ri_cpu_time_qos_user_interactive;
    uint64_t ri_billed_system_time;
    uint64_t ri_serviced_system_time;
    uint64_t ri_logical_writes;
    uint64_t ri_lifetime_max_phys_footprint;
    uint64_t ri_instructions;
    uint64_t ri_cycles;
    uint64_t ri_billed_energy;
    uint64_t ri_serviced_energy;
    uint64_t ri_interval_max_phys_footprint;
    uint64_t ri_runnable_time;
};


/* ==================================================
 * <sectio caput="sys/event.h" poscit="time.h"/>
 * sys/event.h - kqueue (BSD/Darwin): notitiae plagularum (specula,
 * vicus quies T6c). Forma Darwin arm64 (32 octeti) per auspex_posix
 * certificatur; ident = uintptr_t (LP64: unsigned long).
 * ================================================== */

struct kevent {
    unsigned long ident;
    int16_t       filter;
    uint16_t      flags;
    uint32_t      fflags;
    intptr_t      data;
    void*         udata;
};

#define EVFILT_VNODE  (-4)
#define EV_ADD        0x0001
#define EV_DELETE     0x0002
#define EV_CLEAR      0x0020
#define NOTE_DELETE   0x00000001
#define NOTE_WRITE    0x00000002
#define NOTE_EXTEND   0x00000004
#define NOTE_ATTRIB   0x00000008
#define NOTE_RENAME   0x00000020

int kqueue(void);
int kevent(int kq, const struct kevent* mutationes,
    int numerus_mutationum,
           struct kevent* eventus, int numerus_eventuum,
           const struct timespec* mora);


/* ==================================================
 * <sectio caput="libproc.h" poscit="sys/resource.h"/>
 * libproc.h - usus processus per pid (credo memoria T1)
 * ================================================== */

int proc_pid_rusage(int pid, int flavor, rusage_info_t* buffer);


/* ==================================================
 * <sectio caput="postulata_atomica.h"/>
 * atomica compilatoris (clang/gcc __atomic) - SOLUM plagulis quae
 * include/postulata_atomica.h citatum includunt (sonus spec X.7,
 * 2026-10-21; regula 'postulata_' in silva_lexicon.c). Valores ordinis
 * memoriae clang/gcc PRAEDEFINITI: auspex_posix certificat (redefinitio
 * aequalis sub clang tacet, alia -Werror DISSENTIT). Functiones typo
 * 'unsigned int' SOLO: atomica aliorum typorum examen recusat (atomus
 * i32 solum praebet). Sub clang (TU nostrum auspicis) declarationes
 * celantur - builtin redeclarari nequit.
 * ================================================== */

#define __ATOMIC_ACQUIRE 2
#define __ATOMIC_RELEASE 3
#ifndef __clang__
unsigned int __atomic_load_n(const volatile unsigned int* locus,
    int ordo);
void __atomic_store_n(volatile unsigned int* locus, unsigned int valor,
                      int ordo);
#endif


/* ==================================================
 * <sectio caput="postulata_neon.h"/>
 * instructiones ARMv8 SHA2 (arm_neon.h) - SOLUM plagulis quae
 * include/postulata_neon.h citatum includunt (sigillum, 2026-10-22;
 * exemplar sectionis postulata_atomica.h). __ARM_FEATURE_SHA2 hic
 * DEFINITUR ut silva ramum '#if defined(__ARM_FEATURE_SHA2)' examinet
 * (valor praedefinitus clang aequalis - auspex_posix certificat). Typi
 * vectorum ut structurae C89 (silva per valorem transit; numquam
 * compilantur), functiones eae solae quas sigillum adhibet; sub clang
 * celantur - arm_neon.h vera eas definit.
 * ================================================== */

#define __ARM_FEATURE_SHA2 1
#ifndef __clang__
typedef struct { unsigned char v[16]; } uint8x16_t;
typedef struct { unsigned int v[4]; } uint32x4_t;
uint32x4_t vld1q_u32(const unsigned int* locus);
uint8x16_t vld1q_u8(const unsigned char* locus);
void vst1q_u32(unsigned int* locus, uint32x4_t valor);
uint8x16_t vrev32q_u8(uint8x16_t a);
uint32x4_t vreinterpretq_u32_u8(uint8x16_t a);
uint32x4_t vaddq_u32(uint32x4_t a, uint32x4_t b);
uint32x4_t vsha256hq_u32(uint32x4_t abcd, uint32x4_t efgh,
                         uint32x4_t wk);
uint32x4_t vsha256h2q_u32(uint32x4_t efgh, uint32x4_t abcd,
                          uint32x4_t wk);
uint32x4_t vsha256su0q_u32(uint32x4_t w0_3, uint32x4_t w4_7);
uint32x4_t vsha256su1q_u32(uint32x4_t tw0_3, uint32x4_t w8_11,
                           uint32x4_t w12_15);
#endif


/* ==================================================
 * NDK ANDROID (testa B1 T3b, 2026-10-23; Franus optio a) - sectiones
 * quas capita "android/..." (et sys/system_properties.h) plagulae ipsius
 * evocant: lib/testa_android.c SOLA hodie. Formae et valores ex NDK
 * r27d (aarch64-linux-android30), certificatae per
 * officina/auspex_android.sh (TU verum capita NDK vera, TU nostrum hoc
 * caput - eadem tabula assertionum). Functiones EAE SOLAE quas testa
 * adhibet; typi opaci ut in NDK (monstrator solus traditur). Campi
 * Java ANativeActivity (vm, env, clazz) ut vacuum* - eadem mensura,
 * idem offset (auspex certificat), JNI nondum (B3).
 * ================================================== */

/* <sectio caput="android/rect.h"/> android/rect.h */
typedef struct ARect {
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
} ARect;

/* <sectio caput="android/asset_manager.h"/> android/asset_manager.h -
 * opacum (AConfiguration_fromAssetManager solum) */
typedef struct AAssetManager AAssetManager;

/* <sectio caput="android/native_window.h" poscit="android/rect.h"/>
 * android/native_window.h - alveus fenestrae (testa pixela transfundit) */
typedef struct ANativeWindow ANativeWindow;
typedef struct ANativeWindow_Buffer {
    int32_t  width;
    int32_t  height;
    int32_t  stride;
    int32_t  format;
    void*    bits;
    uint32_t reserved[6];
} ANativeWindow_Buffer;
enum { WINDOW_FORMAT_RGBA_8888 = 1 };
int32_t ANativeWindow_getWidth(ANativeWindow* fenestra);
int32_t ANativeWindow_getHeight(ANativeWindow* fenestra);
int32_t ANativeWindow_setBuffersGeometry(ANativeWindow* fenestra,
    int32_t latitudo, int32_t altitudo, int32_t forma);
int32_t ANativeWindow_lock(ANativeWindow* fenestra,
    ANativeWindow_Buffer* alveus, ARect* limites);
int32_t ANativeWindow_unlockAndPost(ANativeWindow* fenestra);

/* <sectio caput="android/looper.h"/> android/looper.h - ansa fili
 * principalis (cauda initus, fistula effusionis) */
typedef struct ALooper ALooper;
typedef int (*ALooper_callbackFunc)(int fossa, int eventa, void* datum);
enum { ALOOPER_POLL_CALLBACK = -2 };
enum { ALOOPER_EVENT_INPUT = 1 };
ALooper* ALooper_forThread(void);
int ALooper_addFd(ALooper* ansa, int fossa, int signum, int eventa,
    ALooper_callbackFunc revocatio, void* datum);

/* <sectio caput="android/input.h" poscit="android/looper.h"/>
 * android/input.h (+ keycodes.h, quod input.h includit) - eventus
 * initus, cauda; constantae testa_initus.h congruentes */
typedef struct AInputEvent AInputEvent;
typedef struct AInputQueue AInputQueue;
enum { AINPUT_EVENT_TYPE_KEY = 1, AINPUT_EVENT_TYPE_MOTION = 2 };
enum { AKEY_EVENT_ACTION_UP = 1 };
enum { AKEYCODE_BACK = 4 };
enum {
    AMOTION_EVENT_ACTION_MASK = 0xff,
    AMOTION_EVENT_ACTION_POINTER_INDEX_MASK = 0xff00,
    AMOTION_EVENT_ACTION_DOWN = 0,
    AMOTION_EVENT_ACTION_UP = 1,
    AMOTION_EVENT_ACTION_MOVE = 2,
    AMOTION_EVENT_ACTION_CANCEL = 3,
    AMOTION_EVENT_ACTION_POINTER_DOWN = 5,
    AMOTION_EVENT_ACTION_POINTER_UP = 6
};
#define AMOTION_EVENT_ACTION_POINTER_INDEX_SHIFT 8
enum {
    AMOTION_EVENT_TOOL_TYPE_FINGER = 1,
    AMOTION_EVENT_TOOL_TYPE_STYLUS = 2,
    AMOTION_EVENT_TOOL_TYPE_MOUSE = 3,
    AMOTION_EVENT_TOOL_TYPE_ERASER = 4
};
int32_t AInputEvent_getType(const AInputEvent* eventus);
int32_t AKeyEvent_getAction(const AInputEvent* eventus);
int32_t AKeyEvent_getKeyCode(const AInputEvent* eventus);
int32_t AMotionEvent_getAction(const AInputEvent* eventus);
int64_t AMotionEvent_getEventTime(const AInputEvent* eventus);
size_t  AMotionEvent_getPointerCount(const AInputEvent* eventus);
int32_t AMotionEvent_getPointerId(const AInputEvent* eventus,
    size_t index);
int32_t AMotionEvent_getToolType(const AInputEvent* eventus,
    size_t index);
float   AMotionEvent_getX(const AInputEvent* eventus, size_t index);
float   AMotionEvent_getY(const AInputEvent* eventus, size_t index);
size_t  AMotionEvent_getHistorySize(const AInputEvent* eventus);
int64_t AMotionEvent_getHistoricalEventTime(const AInputEvent* eventus,
    size_t historia);
float   AMotionEvent_getHistoricalX(const AInputEvent* eventus,
    size_t index, size_t historia);
float   AMotionEvent_getHistoricalY(const AInputEvent* eventus,
    size_t index, size_t historia);
void    AInputQueue_attachLooper(AInputQueue* cauda, ALooper* ansa,
    int signum, ALooper_callbackFunc revocatio, void* datum);
void    AInputQueue_detachLooper(AInputQueue* cauda);
int32_t AInputQueue_getEvent(AInputQueue* cauda, AInputEvent** eventus);
int32_t AInputQueue_preDispatchEvent(AInputQueue* cauda,
    AInputEvent* eventus);
void    AInputQueue_finishEvent(AInputQueue* cauda,
    AInputEvent* eventus,
    int tractatum);

/* <sectio caput="android/native_activity.h" poscit="android/native_window.h,android/input.h,android/asset_manager.h,android/rect.h"/>
 * android/native_activity.h - activitas et vocationes eius (testa
 * Android: filum principale solum) */
struct ANativeActivityCallbacks;
typedef struct ANativeActivity {
    struct ANativeActivityCallbacks* callbacks;
    void*          vm;
    void*          env;
    void*          clazz;
    const char*    internalDataPath;
    const char*    externalDataPath;
    int32_t        sdkVersion;
    void*          instance;
    AAssetManager* assetManager;
    const char*    obbPath;
} ANativeActivity;
typedef struct ANativeActivityCallbacks {
    void  (*onStart)(ANativeActivity* activitas);
    void  (*onResume)(ANativeActivity* activitas);
    void* (*onSaveInstanceState)(ANativeActivity* activitas,
        size_t* mensura);
    void  (*onPause)(ANativeActivity* activitas);
    void  (*onStop)(ANativeActivity* activitas);
    void  (*onDestroy)(ANativeActivity* activitas);
    void  (*onWindowFocusChanged)(ANativeActivity* activitas,
        int focus);
    void  (*onNativeWindowCreated)(ANativeActivity* activitas,
        ANativeWindow* fenestra);
    void  (*onNativeWindowResized)(ANativeActivity* activitas,
        ANativeWindow* fenestra);
    void  (*onNativeWindowRedrawNeeded)(ANativeActivity* activitas,
        ANativeWindow* fenestra);
    void  (*onNativeWindowDestroyed)(ANativeActivity* activitas,
        ANativeWindow* fenestra);
    void  (*onInputQueueCreated)(ANativeActivity* activitas,
        AInputQueue* cauda);
    void  (*onInputQueueDestroyed)(ANativeActivity* activitas,
        AInputQueue* cauda);
    void  (*onContentRectChanged)(ANativeActivity* activitas,
        const ARect* area);
    void  (*onConfigurationChanged)(ANativeActivity* activitas);
    void  (*onLowMemory)(ANativeActivity* activitas);
} ANativeActivityCallbacks;
void ANativeActivity_finish(ANativeActivity* activitas);
/* punctum ingressus: plagula ipsa DEFINIT, prototypum ut consentiat */
void ANativeActivity_onCreate(ANativeActivity* activitas, void* status,
    size_t mensura);

/* <sectio caput="android/choreographer.h"/> android/choreographer.h -
 * quadra ad vsync (API XXIX+) */
typedef struct AChoreographer AChoreographer;
typedef void (*AChoreographer_frameCallback64)(int64_t tempus_ns,
    void* datum);
AChoreographer* AChoreographer_getInstance(void);
void AChoreographer_postFrameCallback64(AChoreographer* chorographus,
    AChoreographer_frameCallback64 revocatio, void* datum);
void AChoreographer_postFrameCallbackDelayed64(
    AChoreographer* chorographus,
        AChoreographer_frameCallback64 revocatio,
    void* datum, uint32_t mora_ms);

/* <sectio caput="android/configuration.h" poscit="android/asset_manager.h"/>
 * android/configuration.h - densitas schirmi */
typedef struct AConfiguration AConfiguration;
AConfiguration* AConfiguration_new(void);
void    AConfiguration_delete(AConfiguration* configuratio);
void    AConfiguration_fromAssetManager(AConfiguration* configuratio,
    AAssetManager* res);
int32_t AConfiguration_getDensity(AConfiguration* configuratio);

/* <sectio caput="android/log.h"/> android/log.h - logcat (effusio
 * testae) */
enum { ANDROID_LOG_INFO = 4 };
int __android_log_write(int gradus, const char* signum,
    const char* textus);

/* <sectio caput="sys/system_properties.h"/> sys/system_properties.h -
 * proprietates (debug.rhubarb.fumus / .scala) */
#define PROP_VALUE_MAX 92
int __system_property_get(const char* titulus, char* valor);

/* FINIS NDK ANDROID */
