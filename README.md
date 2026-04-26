KLEE-uClibc-ng
==============

This is a draft KLEE port of uClibc-ng 1.0.57.  Please see `README` for
general information about uClibc-ng.

The KLEE build produces `lib/libc.a` as an LLVM bitcode archive.  The port is
intended for x86_64 and aarch64 targets.

To build uClibc-ng for KLEE:

1. Make sure `llvm-config` is in your `PATH`, or pass it explicitly with
   `--with-llvm-config`.  The LLVM version used by `llvm-config` should match
   the LLVM version used by the Clang bitcode compiler.

2. Make sure a Clang bitcode compiler is available.  The configure script looks
   for:

   - `clang` in `llvm-config --bindir`
   - `clang` in `PATH`

   You can force a compiler with `CC` or `--with-cc`.

3. Configure for the target.

   For native x86_64:

   ```sh
   ./configure --make-llvm-lib --target x86_64
   ```

   For aarch64 from an x86_64 host:

   ```sh
   ./configure --make-llvm-lib --target aarch64 --sysroot /usr/aarch64-linux-gnu
   ```

   If `/usr/aarch64-linux-gnu` exists, `--sysroot` is selected automatically
   for `--target aarch64`.  The generated `Makefile.klee` passes both
   `--target=aarch64-linux-gnu` and `--sysroot=/usr/aarch64-linux-gnu` to
   Clang.

   To see all options:

   ```sh
   ./configure --help
   ```

4. By default, configure generates `.config` from the target defconfig and
   applies KLEE-specific options.  Use `--disable-prebuilt-config` only if you
   want to maintain `.config` yourself with `make menuconfig` or `make config`.

5. Build:

   ```sh
   make
   ```

   If the tree was previously configured or built for another target, run
   `make clean` before configuring the new target.

Optional flags
--------------

To compile printf into the bitcode archive, use:

```sh
make KLEE_CFLAGS="-DKLEE_SYM_PRINTF"
```

or configure with:

```sh
./configure --make-llvm-lib --target x86_64 --enable-sym-printf
```

To build with release-style flags:

```sh
./configure --make-llvm-lib --target x86_64 --enable-release
```

Notes
-----

- `lib/libc.a` is the archive KLEE should link.  The KLEE build path disables
  target assembly objects in that archive so its members are LLVM bitcode.
- uClibc-ng generates target-specific header links under `include/`.  Always run
  `make clean` before switching targets, for example from `x86_64` to
  `aarch64`, so headers such as `include/jmpbuf-offsets.h` are regenerated for
  the selected target.
- The tree still builds target CRT objects such as `lib/crt1.o`, `lib/crti.o`,
  and `lib/crtn.o`; these are native ELF objects and are not part of
  `lib/libc.a`.
- Kernel headers default to `/usr/include`.  Override with
  `UCLIBC_KERNEL_HEADERS=/path/to/kernel/headers` if needed.
