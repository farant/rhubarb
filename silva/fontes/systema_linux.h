/* systema_linux.h - supplementum hospitis Linux (x86-64, glibc)
 *
 * Responsum sectioni CUIQUE silva/fontes/systema_posix.h, eodem
 * ordine, titulo et numero occurrentiae congruens (regula in
 * silva/fontes/silva_lexicon_hospitis.h). Signa: textus sequens
 * substituit; eadem = textus communis valet; abest = in Linux non
 * est; nondum = nondum examinata (textus communis Darwin interim
 * manet et numeratur).
 *
 * Forma aut valor hic accipitur SOLUM cum officina/auspex_posix.sh
 * in Ubuntu sub clang ET gcc certificat (officina M6 gradus 1,
 * opus 4). Opus 3 omnia 'nondum' relinquit.
 */

/* <sectio semper="verum" nondum="verum"/> */
/* <sectio caput="sys/time.h" nondum="verum"/> */
/* <sectio caput="time.h" poscit="sys/time.h" nondum="verum"/> */
/* <sectio caput="sys/stat.h" poscit="sys/time.h" nondum="verum"/> */
/* <sectio caput="unistd.h" nondum="verum"/> */
/* <sectio semper="verum" nondum="verum"/> */
/* <sectio caput="unistd.h" nondum="verum"/> */
/* <sectio caput="stdlib.h" nondum="verum"/> */
/* <sectio caput="unistd.h" nondum="verum"/> */
/* <sectio caput="signal.h" nondum="verum"/> */
/* <sectio caput="sys/wait.h" nondum="verum"/> */
/* <sectio caput="fcntl.h,sys/file.h" nondum="verum"/> */
/* <sectio caput="sys/select.h,sys/time.h" poscit="sys/time.h" nondum="verum"/> */
/* <sectio caput="errno.h" nondum="verum"/> */
/* <sectio caput="sys/socket.h,netinet/in.h,netinet/tcp.h" nondum="verum"/> */
/* <sectio caput="sys/un.h" nondum="verum"/> */
/* <sectio caput="arpa/inet.h" nondum="verum"/> */
/* <sectio caput="netdb.h" poscit="sys/socket.h" nondum="verum"/> */
/* <sectio caput="net/if.h" nondum="verum"/> */
/* <sectio caput="ifaddrs.h" poscit="sys/socket.h" nondum="verum"/> */
/* <sectio caput="poll.h" nondum="verum"/> */
/* <sectio caput="dirent.h" nondum="verum"/> */
/* <sectio caput="sys/mman.h" nondum="verum"/> */
/* <sectio caput="pthread.h" nondum="verum"/> */
/* <sectio caput="libkern/OSCacheControl.h" nondum="verum"/> */
/* <sectio caput="termios.h" nondum="verum"/> */
/* <sectio caput="sys/ioctl.h" nondum="verum"/> */
/* <sectio caput="utime.h" nondum="verum"/> */
/* <sectio caput="stdio.h" nondum="verum"/> */
/* <sectio caput="unistd.h" nondum="verum"/> */
/* <sectio caput="signal.h" nondum="verum"/> */
/* <sectio caput="setjmp.h" nondum="verum"/> */
/* <sectio caput="errno.h" nondum="verum"/> */
/* <sectio caput="sys/utsname.h" nondum="verum"/> */
/* <sectio caput="unistd.h" nondum="verum"/> */
/* <sectio caput="unistd.h" nondum="verum"/> */
/* <sectio caput="dlfcn.h" nondum="verum"/> */
/* <sectio caput="util.h" poscit="termios.h,sys/ioctl.h" nondum="verum"/> */
/* <sectio caput="sys/resource.h" poscit="sys/time.h" nondum="verum"/> */
/* <sectio caput="sys/event.h" poscit="time.h" nondum="verum"/> */
/* <sectio caput="libproc.h" poscit="sys/resource.h" nondum="verum"/> */
/* <sectio caput="postulata_atomica.h" nondum="verum"/> */
/* <sectio caput="postulata_neon.h" nondum="verum"/> */
/* <sectio caput="android/rect.h" nondum="verum"/> */
/* <sectio caput="android/asset_manager.h" nondum="verum"/> */
/* <sectio caput="android/native_window.h" poscit="android/rect.h" nondum="verum"/> */
/* <sectio caput="android/looper.h" nondum="verum"/> */
/* <sectio caput="android/input.h" poscit="android/looper.h" nondum="verum"/> */
/* <sectio caput="android/native_activity.h" poscit="android/native_window.h,android/input.h,android/asset_manager.h,android/rect.h" nondum="verum"/> */
/* <sectio caput="android/choreographer.h" nondum="verum"/> */
/* <sectio caput="android/configuration.h" poscit="android/asset_manager.h" nondum="verum"/> */
/* <sectio caput="android/log.h" nondum="verum"/> */
/* <sectio caput="sys/system_properties.h" nondum="verum"/> */
