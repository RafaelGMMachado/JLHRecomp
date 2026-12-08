# Origem: newlib 1.8.2

- URL: https://sourceware.org/pub/newlib/newlib-1.8.2.tar.gz
- SHA-256 do tarball: `e52667ed78595dd1919f4a303f8b658b1d57b926e085e8021851b279143cf3ef`
- Licença: `COPYING.NEWLIB` (e o aviso no topo de cada arquivo).
- **Nenhum arquivo foi editado.** São cópias byte a byte do tarball; só entram os `.c` com ao menos uma
  função promovida e os headers que o pré-processador abre para eles. `libc/...` aqui corresponde a
  `newlib-1.8.2/newlib/libc/...` no tarball; `COPYING.NEWLIB` está na raiz dele.
- Headers que vinham do GCC (`stddef.h`, `stdarg.h`, `float.h`, `limits.h`) não são do newlib: os shims
  deste projeto ficam em `../newlib-1.8.2-shim/`.

## Arquivos (56)

- `COPYING.NEWLIB`
- `libc/ctype/tolower.c`
- `libc/errno/errno.c`
- `libc/include/_ansi.h`
- `libc/include/_syslist.h`
- `libc/include/ctype.h`
- `libc/include/errno.h`
- `libc/include/fcntl.h`
- `libc/include/ieeefp.h`
- `libc/include/locale.h`
- `libc/include/machine/ieeefp.h`
- `libc/include/machine/time.h`
- `libc/include/machine/types.h`
- `libc/include/math.h`
- `libc/include/reent.h`
- `libc/include/stdio.h`
- `libc/include/stdlib.h`
- `libc/include/string.h`
- `libc/include/sys/_types.h`
- `libc/include/sys/config.h`
- `libc/include/sys/errno.h`
- `libc/include/sys/fcntl.h`
- `libc/include/sys/reent.h`
- `libc/include/sys/stat.h`
- `libc/include/sys/types.h`
- `libc/include/sys/unistd.h`
- `libc/include/time.h`
- `libc/include/unistd.h`
- `libc/locale/locale.c`
- `libc/reent/closer.c`
- `libc/reent/fstatr.c`
- `libc/reent/lseekr.c`
- `libc/reent/readr.c`
- `libc/reent/sbrkr.c`
- `libc/reent/writer.c`
- `libc/stdio/fflush.c`
- `libc/stdio/findfp.c`
- `libc/stdio/floatio.h`
- `libc/stdio/fwalk.c`
- `libc/stdio/local.h`
- `libc/stdio/sprintf.c`
- `libc/stdio/sscanf.c`
- `libc/stdio/stdio.c`
- `libc/stdio/vfscanf.c`
- `libc/stdlib/atof.c`
- `libc/stdlib/atoff.c`
- `libc/stdlib/atoi.c`
- `libc/stdlib/mallocr.c`
- `libc/stdlib/mprec.c`
- `libc/stdlib/mprec.h`
- `libc/stdlib/qsort.c`
- `libc/stdlib/rand.c`
- `libc/stdlib/strtod.c`
- `libc/stdlib/strtol.c`
- `libc/stdlib/strtoul.c`
- `libc/string/strrchr.c`
