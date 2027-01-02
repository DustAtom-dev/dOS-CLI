FROM ubuntu:24.04 AS builder

RUN apt-get update && apt-get install -y build-essential bison flex \
	libgmp-dev libmpc-dev libmpfr-dev texinfo wget xz-utils ca-certificates

ENV TARGET=x86_64-elf PREFIX=/opt/cross BINUTILS=2.47 GCC=16.2.0
ENV PATH=/opt/cross/bin:$PATH

WORKDIR /Sources
RUN wget https://ftp.gnu.org/gnu/binutils/binutils-$BINUTILS.tar.xz \
 && wget https://ftp.gnu.org/gnu/gcc/gcc-$GCC/gcc-$GCC.tar.xz \
 && tar xf binutils-$BINUTILS.tar.xz && tar xf gcc-$GCC.tar.xz

RUN mkdir Build-BinUtils && cd Build-BinUtils \
 && ../binutils-$BINUTILS/configure --target=$TARGET --prefix=$PREFIX \
	  --with-sysroot --disable-nls --disable-werror \
 && make -j$(nproc) && make install

RUN mkdir Build-GCC && cd Build-GCC \
 && ../gcc-$GCC/configure --target=$TARGET --prefix=$PREFIX \
	  --disable-nls --enable-languages=c,c++ --without-headers \
 && make -j$(nproc) all-gcc all-target-libgcc \
 && make install-gcc install-target-libgcc

FROM ubuntu:24.04
RUN apt-get update && apt-get install -y make nasm git libgmp10 libmpc3 libmpfr6 \
	grub-pc-bin grub-efi-amd64-bin grub-common ovmf xorriso mtools \
	qemu-system-x86 imagemagick
COPY --from=builder /opt/cross /opt/cross
ENV PATH=/opt/cross/bin:$PATH
