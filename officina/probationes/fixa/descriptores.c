/* descriptores.c - aedificata descriptorum et processuum (M5b II.5):
 * open, close, read, write, pipe, dup2, chmod, fcntl, poll, system.
 * Quaeque functio 0 reddit si omnia tenent, alioquin numerum gradus
 * qui cecidit. Declarationes et valores hic manu, ut lexicon eas
 * habet: Darwin, aut Linux x86-64 sub HOSPES_LINUX (quod probatio
 * demissionis ante fontem definit; aureum alterum
 * descriptores.linux.medulla) - fixurae demissionis capita systematis non
 * includunt. via_areae a probatione ante cursum impletur (directorium
 * temporarium credo).
 *
 * Aureum: descriptores.medulla (probatio_officina_demissio pingit,
 * probatio_officina_machinula currit). */

#define LEGERE_SOLUM   0x0000
#define SCRIBERE_SOLUM 0x0001
#ifdef HOSPES_LINUX
#define NON_OBSTANS    0x0800
#define CREARE         0x0040
#define TRUNCARE       0x0200
#define ERROR_ITERUM   11
#else
#define NON_OBSTANS    0x0004
#define CREARE         0x0200
#define TRUNCARE       0x0400
#define ERROR_ITERUM   35
#endif
#define VEXILLA_CAPERE 3
#define VEXILLA_PONERE 4
#define CLAUSURAM_CAPERE 1
#define CLAUSURAM_PONERE 2
#define CLAUDERE_IN_EXEC 1
#define LEGIBILE       0x0001
#define ERROR_ABEST    2
#define ERROR_FOSSA    9

struct pollfd { int fd; short events; short revents; };

extern int errno;

int  open(const char* via, int vexilla, ...);
int  close(int fossa);
long read(int fossa, void* sedes, unsigned long mensura);
long write(int fossa, const void* datum, unsigned long mensura);
int  pipe(int* fossae);
int  dup2(int fossa_vetus, int fossa_nova);
int  chmod(const char* via, unsigned short modus);
int  fcntl(int fossa, int mandatum, ...);
int  poll(struct pollfd* fossae, unsigned int numerus, int mora);
int  system(const char* mandatum);

char via_areae[512];

static int
via_componere (
          char* exitus,
    const char* titulus)
{
    int k = 0;
    int j = 0;

    while (via_areae[k] != '\0')
    {
        exitus[k] = via_areae[k];
        k++;
    }
    exitus[k++] = '/';
    while (titulus[j] != '\0')
    {
        exitus[k++] = titulus[j++];
    }
    exitus[k] = '\0';
    return k;
}

/* fistula: scriptum relegitur; clausura bis -> EBADF */
int
fistula_circuitus (void)
{
    int  fossae[2];
    char sedes[8];

    if (pipe(fossae) != 0)                          return 1;
    if (write(fossae[1], "salve", 5) != 5)          return 2;
    if (read(fossae[0], sedes, 8) != 5)             return 3;
    if (sedes[0] != 's' || sedes[4] != 'e')         return 4;
    if (close(fossae[1]) != 0)                      return 5;
    if (read(fossae[0], sedes, 8) != 0)             return 6;
    if (close(fossae[0]) != 0)                      return 7;
    errno = 0;
    if (close(fossae[0]) != -1)                     return 8;
    if (errno != ERROR_FOSSA)                       return 9;
    return 0;
}

/* plagula in area: creata (tria argumenta), scripta, relecta */
int
plagula_circuitus (void)
{
    char via[600];
    char sedes[8];
    int  fossa;

    via_componere(via, "descriptor.txt");
    fossa = open(via, SCRIBERE_SOLUM | CREARE | TRUNCARE, 0644);
    if (fossa < 0)                                  return 1;
    if (write(fossa, "ave!", 4) != 4)               return 2;
    if (close(fossa) != 0)                          return 3;
    fossa = open(via, LEGERE_SOLUM);
    if (fossa < 0)                                  return 4;
    if (read(fossa, sedes, 8) != 4)                 return 5;
    if (sedes[0] != 'a' || sedes[3] != '!')         return 6;
    if (read(fossa, sedes, 8) != 0)                 return 7;
    if (close(fossa) != 0)                          return 8;
    return 0;
}

/* plagula absens: -1 et ENOENT */
int
plagula_absens (void)
{
    char via[600];

    via_componere(via, "non_est.txt");
    errno = 0;
    if (open(via, LEGERE_SOLUM) != -1)              return 1;
    if (errno != ERROR_ABEST)                       return 2;
    return 0;
}

/* modus plagulae 0640 ponitur (probatio per stat hospitis legit) */
int
modus_ponere (void)
{
    char via[600];

    via_componere(via, "descriptor.txt");
    if (chmod(via, 0640) != 0)                      return 1;
    via_componere(via, "non_est.txt");
    errno = 0;
    if (chmod(via, 0640) != -1)                     return 2;
    if (errno != ERROR_ABEST)                       return 3;
    return 0;
}

/* poll: fistula vacua 0, cum dato 1 et POLLIN */
int
fistula_parata (void)
{
    struct pollfd p;
              int fossae[2];

    if (pipe(fossae) != 0)                          return 1;
    p.fd       = fossae[0];
    p.events   = LEGIBILE;
    p.revents  = 0;
    if (poll(&p, 1, 0) != 0)                        return 2;
    if (write(fossae[1], "x", 1) != 1)              return 3;
    if (poll(&p, 1, 0) != 1)                        return 4;
    if ((p.revents & LEGIBILE) == 0)                return 5;
    close(fossae[0]);
    close(fossae[1]);
    return 0;
}

/* fcntl: O_NONBLOCK -> lectio fistulae vacuae EAGAIN; FD_CLOEXEC */
int
vexilla_fossae (void)
{
    char sedes[4];
    int  fossae[2];
    int  vexilla;

    if (pipe(fossae) != 0)                          return 1;
    vexilla = fcntl(fossae[0], VEXILLA_CAPERE);
    if (vexilla < 0)                                return 2;
    if (fcntl(fossae[0], VEXILLA_PONERE, vexilla | NON_OBSTANS) != 0)
    {
        return 3;
    }
    if ((fcntl(fossae[0], VEXILLA_CAPERE) & NON_OBSTANS) == 0)
    {
        return 4;
    }
    errno = 0;
    if (read(fossae[0], sedes, 4) != -1)            return 5;
    if (errno != ERROR_ITERUM)                      return 6;
    if (fcntl(fossae[0], CLAUSURAM_CAPERE) != 0)    return 7;
    if (fcntl(fossae[0], CLAUSURAM_PONERE, CLAUDERE_IN_EXEC) != 0)
    {
        return 8;
    }
    if (fcntl(fossae[0], CLAUSURAM_CAPERE) != CLAUDERE_IN_EXEC)
    {
        return 9;
    }
    close(fossae[0]);
    close(fossae[1]);
    return 0;
}

/* mandatum fcntl extra quattuor sustenta: halitus nominatus */
int
mandatum_ignotum (void)
{
    return fcntl(0, 99);
}

/* dup2: scriptura per copiam in fistulam eandem pervenit */
int
fossa_duplicata (void)
{
    char sedes[4];
    int  fossae[2];
    int  copia;

    if (pipe(fossae) != 0)                          return 1;
    copia = dup2(fossae[1], 200);
    if (copia != 200)                               return 2;
    if (write(copia, "ab", 2) != 2)                 return 3;
    if (read(fossae[0], sedes, 4) != 2)             return 4;
    if (sedes[0] != 'a' || sedes[1] != 'b')         return 5;
    close(copia);
    close(fossae[0]);
    close(fossae[1]);
    return 0;
}

/* system: status mandati (exitus VII in octeto alto) */
int
mandatum_systematis (void)
{
    if (system("exit 0") != 0)                      return 1;
    if (((system("exit 7") >> 8) & 0xff) != 7)      return 2;
    return 0;
}

/* sedes insana: vitium memoriae ANTE vocationem hospitis */
int
lectio_in_nihilum (void)
{
    int fossae[2];

    if (pipe(fossae) != 0)                          return 1;
    write(fossae[1], "x", 1);
    return (int)read(fossae[0], (void*)8, 1);
}

/* singula pro recusationibus sessionis */
int claudit (void)   { return close(-1); }
int aperit (void)    { return open("/dev/null", LEGERE_SOLUM); }
int legit (void)     { char s[1]; return (int)read(-1, s, 1); }
int scribit (void)   { return (int)write(-1, "x", 1); }
int fistulat (void)  { int f[2]; return pipe(f); }
int duplicat (void)  { return dup2(-1, -1); }
int vexillat (void)  { return fcntl(-1, VEXILLA_CAPERE); }
int exspectat (void) { return poll((struct pollfd*)0, 0, 0); }
int modum_mutat (void) { return chmod("/non/est", 0600); }
int mandat (void)    { return system("exit 0"); }
