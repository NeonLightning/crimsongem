# Component sources for v0.1.1

The project sources and release tooling are in this tag. Use a recursive Git checkout for the pinned [pspdecrypt source](https://github.com/John-K/pspdecrypt/tree/c156627db7634d395c380c0a9589130f603307fc). The kits also include project sources under `.support/source`. No original game files are available from this project.

## Linux

The table links to packaging history and upstream projects. Select the listed version in the package history and use its PKGBUILD source array and patches. For CachyOS builds also consult the [CachyOS packaging tree](https://github.com/CachyOS/CachyOS-PKGBUILDS) and [CachyOS build tooling](https://github.com/CachyOS). Distro rebuild suffixes can differ from the Arch base revision. The [AppImage runtime](https://github.com/AppImage/type2-runtime/tree/fedfad5) is revision fedfad5.

| Package | Version | Source |
| --- | --- | --- |
| aom | 3.15.3-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/aom/-/commits/main) · [upstream](https://aomedia.org/) |
| binutils | 2.47-2 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/binutils/-/commits/main) · [upstream](https://www.gnu.org/software/binutils/) |
| brotli | 1.2.1-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/brotli/-/commits/main) · [upstream](https://github.com/google/brotli) |
| bzip2 | 1.0.8-6.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/bzip2/-/commits/main) · [upstream](https://sourceware.org/bzip2/) |
| cairo | 1.18.6-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/cairo/-/commits/main) · [upstream](https://cairographics.org/) |
| cjson | 1.7.19-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/cjson/-/commits/main) · [upstream](https://github.com/DaveGamble/cJSON) |
| curl | 8.24.0-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/curl/-/commits/main) · [upstream](https://curl.se/) |
| dav1d | 1.5.5-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/dav1d/-/commits/main) · [upstream](https://code.videolan.org/videolan/dav1d) |
| dbus | 1.16.6-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/dbus/-/commits/main) · [upstream](https://www.freedesktop.org/wiki/Software/dbus/) |
| double-conversion | 3.4.0-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/double-conversion/-/commits/main) · [upstream](https://github.com/google/double-conversion) |
| e2fsprogs | 1.47.4-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/e2fsprogs/-/commits/main) · [upstream](http://e2fsprogs.sourceforge.net) |
| expat | 2.11.0-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/expat/-/commits/main) · [upstream](https://libexpat.github.io/) |
| ffmpeg | 2:9.1-2.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/ffmpeg/-/commits/main) · [upstream](https://ffmpeg.org) |
| fontconfig | 2:2.18.4-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/fontconfig/-/commits/main) · [upstream](https://www.freedesktop.org/wiki/Software/fontconfig/) |
| freetype2 | 2.15.0-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/freetype2/-/commits/main) · [upstream](https://www.freetype.org/) |
| fribidi | 1.0.18-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/fribidi/-/commits/main) · [upstream](https://github.com/fribidi/fribidi) |
| gcc | 16.2.1+r501+g4c5507b1d4e9-1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/gcc/-/commits/main) · [upstream](https://gcc.gnu.org) |
| gcc-libs | 16.2.1+r501+g4c5507b1d4e9-1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/gcc/-/commits/main) · [upstream](https://gcc.gnu.org) |
| gdk-pixbuf2 | 2.44.8-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/gdk-pixbuf2/-/commits/main) · [upstream](https://gitlab.gnome.org/GNOME/gdk-pixbuf) |
| glib2 | 2.90.2-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/glib2/-/commits/main) · [upstream](https://gitlab.gnome.org/GNOME/glib) |
| glibc | 2.44+r78+gfcfb867c58ab-1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/glibc/-/commits/main) · [upstream](https://www.gnu.org/software/libc) |
| glycin | 2.2.6-2.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/glycin/-/commits/main) · [upstream](https://gnome.pages.gitlab.gnome.org/glycin/) |
| gmp | 6.3.0-3.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/gmp/-/commits/main) · [upstream](https://gmplib.org/) |
| gnutls | 3.8.14-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/gnutls/-/commits/main) · [upstream](https://www.gnutls.org/) |
| graphite | 1:1.3.15-1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/graphite/-/commits/main) · [upstream](https://graphite.sil.org/) |
| gsm | 1.0.24-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/gsm/-/commits/main) · [upstream](https://www.quut.com/gsm/) |
| harfbuzz | 15.2.0-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/harfbuzz/-/commits/main) · [upstream](https://harfbuzz.github.io/) |
| highway | 1.4.0-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/highway/-/commits/main) · [upstream](https://github.com/google/highway/) |
| icu | 78.3-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/icu/-/commits/main) · [upstream](https://icu.unicode.org) |
| jansson | 2.15.1-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/jansson/-/commits/main) · [upstream](https://www.digip.org/jansson/) |
| jbigkit | 2.2-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/jbigkit/-/commits/main) · [upstream](https://www.cl.cam.ac.uk/~mgk25/jbigkit/) |
| keyutils | 1.6.3-4.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/keyutils/-/commits/main) · [upstream](https://www.kernel.org/) |
| krb5 | 1.22.2-2.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/krb5/-/commits/main) · [upstream](https://web.mit.edu/kerberos/) |
| lame | 4.0-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/lame/-/commits/main) · [upstream](http://lame.sourceforge.net/) |
| lcms2 | 2.20-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/lcms2/-/commits/main) · [upstream](http://www.littlecms.com/) |
| leancrypto | 1.9.1-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/leancrypto/-/commits/main) · [upstream](https://leancrypto.org) |
| libavif | 1.4.2-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libavif/-/commits/main) · [upstream](https://github.com/AOMediaCodec/libavif) |
| libb2 | 0.98.1-3.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libb2/-/commits/main) · [upstream](https://blake2.net/) |
| libbluray | 1.5.1-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libbluray/-/commits/main) · [upstream](https://www.videolan.org/developers/libbluray.html) |
| libdatrie | 0.2.14-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libdatrie/-/commits/main) · [upstream](https://linux.thai.net/projects/datrie) |
| libdeflate | 1.26-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libdeflate/-/commits/main) · [upstream](https://github.com/ebiggers/libdeflate) |
| libdrm | 2.4.134-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libdrm/-/commits/main) · [upstream](https://dri.freedesktop.org/) |
| libdvdnav | 7.0.0-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libdvdnav/-/commits/main) · [upstream](https://www.videolan.org/developers/libdvdnav.html) |
| libdvdread | 7.1.1-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libdvdread/-/commits/main) · [upstream](https://www.videolan.org/developers/libdvdnav.html) |
| libffi | 3.8.3-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libffi/-/commits/main) · [upstream](https://sourceware.org/libffi/) |
| libgcc | 16.2.1+r501+g4c5507b1d4e9-1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/gcc/-/commits/main) · [upstream](https://gcc.gnu.org) |
| libglvnd | 1.7.0-3.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libglvnd/-/commits/main) · [upstream](https://gitlab.freedesktop.org/glvnd/libglvnd) |
| libgomp | 16.2.1+r501+g4c5507b1d4e9-1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/gcc/-/commits/main) · [upstream](https://gcc.gnu.org) |
| libice | 1.1.2-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libice/-/commits/main) · [upstream](https://xorg.freedesktop.org/) |
| libidn2 | 2.3.8-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libidn2/-/commits/main) · [upstream](https://www.gnu.org/software/libidn/#libidn2) |
| libisl | 0.28-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libisl/-/commits/main) · [upstream](https://libisl.sourceforge.io) |
| libjpeg-turbo | 3.2.1-1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libjpeg-turbo/-/commits/main) · [upstream](https://libjpeg-turbo.org/) |
| libjxl | 0.13.0-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libjxl/-/commits/main) · [upstream](https://jpeg.org/jpegxl/) |
| libmodplug | 0.8.9.2-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libmodplug/-/commits/main) · [upstream](https://github.com/Konstanty/libmodplug) |
| libmpc | 1.4.1-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libmpc/-/commits/main) · [upstream](http://www.multiprecision.org/) |
| libnghttp2 | 1.71.0-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libnghttp2/-/commits/main) · [upstream](https://nghttp2.org/) |
| libnghttp3 | 1.19.0-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libnghttp3/-/commits/main) · [upstream](https://github.com/ngtcp2/nghttp3) |
| libngtcp2 | 1.26.0-2.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libngtcp2/-/commits/main) · [upstream](https://github.com/ngtcp2/ngtcp2) |
| libogg | 1.3.6-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libogg/-/commits/main) · [upstream](https://www.xiph.org/ogg/) |
| libopenmpt | 0.8.10-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libopenmpt/-/commits/main) · [upstream](https://lib.openmpt.org/libopenmpt/) |
| libp11-kit | 0.26.6-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/p11-kit/-/commits/main) · [upstream](https://p11-glue.freedesktop.org) |
| libpgm | 5.3.128-4.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libpgm/-/commits/main) · [upstream](https://github.com/steve-o/openpgm) |
| libpng | 1.6.59-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libpng/-/commits/main) · [upstream](http://www.libpng.org/pub/png/libpng.html) |
| libpsl | 0.21.5-2.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libpsl/-/commits/main) · [upstream](https://github.com/rockdaboot/libpsl) |
| librist | 0.2.20-1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/librist/-/commits/main) · [upstream](https://code.videolan.org/rist/librist/) |
| librsvg | 2:2.63.4-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/librsvg/-/commits/main) · [upstream](https://gitlab.gnome.org/GNOME/librsvg) |
| libseccomp | 2.6.2-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libseccomp/-/commits/main) · [upstream](https://github.com/seccomp/libseccomp) |
| libsm | 1.2.6-1.2 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libsm/-/commits/main) · [upstream](https://xorg.freedesktop.org/) |
| libsodium | 1.0.22-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libsodium/-/commits/main) · [upstream](https://github.com/jedisct1/libsodium) |
| libsoxr | 0.1.3-5.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libsoxr/-/commits/main) · [upstream](https://sourceforge.net/p/soxr/wiki/Home/) |
| libssh | 0.12.2-2.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libssh/-/commits/main) · [upstream](https://www.libssh.org/) |
| libssh2 | 1.11.1-8.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libssh2/-/commits/main) · [upstream](https://www.libssh2.org/) |
| libstdc++ | 16.2.1+r501+g4c5507b1d4e9-1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/gcc/-/commits/main) · [upstream](https://gcc.gnu.org) |
| libtasn1 | 4.21.0-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libtasn1/-/commits/main) · [upstream](https://www.gnu.org/software/libtasn1/) |
| libthai | 0.1.30-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libthai/-/commits/main) · [upstream](https://linux.thai.net/projects/libthai) |
| libtheora | 1.2.0-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libtheora/-/commits/main) · [upstream](https://www.theora.org/) |
| libtiff | 4.7.2-2.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libtiff/-/commits/main) · [upstream](http://www.simplesystems.org/libtiff/) |
| libunistring | 1.5-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libunistring/-/commits/main) · [upstream](https://www.gnu.org/software/libunistring/) |
| liburing | 2.15-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/liburing/-/commits/main) · [upstream](https://github.com/axboe/liburing) |
| libva | 2.24.1-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libva/-/commits/main) · [upstream](https://intel.github.io/libva/) |
| libvdpau | 1.5-4.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libvdpau/-/commits/main) · [upstream](https://www.freedesktop.org/wiki/Software/VDPAU/) |
| libvorbis | 1.3.7-4.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libvorbis/-/commits/main) · [upstream](https://www.xiph.org/vorbis/) |
| libvpl | 2.17.0-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libvpl/-/commits/main) · [upstream](https://intel.github.io/libvpl/) |
| libvpx | 1.17.0-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libvpx/-/commits/main) · [upstream](https://www.webmproject.org/) |
| libwebp | 1.6.0-2.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libwebp/-/commits/main) · [upstream](https://developers.google.com/speed/webp/) |
| libx11 | 1.8.14-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libx11/-/commits/main) · [upstream](https://gitlab.freedesktop.org/xorg/lib/libx11) |
| libxau | 1.0.12-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libxau/-/commits/main) · [upstream](https://xorg.freedesktop.org/) |
| libxcb | 1.17.0-1.2 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libxcb/-/commits/main) · [upstream](https://gitlab.freedesktop.org/xorg/lib/libxcb) |
| libxdmcp | 1.1.5-2.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libxdmcp/-/commits/main) · [upstream](https://gitlab.freedesktop.org/xorg/lib/libxdmcp) |
| libxext | 1.3.7-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libxext/-/commits/main) · [upstream](https://gitlab.freedesktop.org/xorg/lib/libxext) |
| libxfixes | 6.0.2-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libxfixes/-/commits/main) · [upstream](https://xorg.freedesktop.org/) |
| libxkbcommon | 1.13.3-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libxkbcommon/-/commits/main) · [upstream](https://xkbcommon.org/) |
| libxkbcommon-x11 | 1.13.3-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libxkbcommon/-/commits/main) · [upstream](https://xkbcommon.org/) |
| libxml2 | 2.15.4-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libxml2/-/commits/main) · [upstream](https://gitlab.gnome.org/GNOME/libxml2/-/wikis/home) |
| libxrender | 0.9.13-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libxrender/-/commits/main) · [upstream](https://xorg.freedesktop.org/) |
| libyuv | r2921+644251f25-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/libyuv/-/commits/main) · [upstream](https://chromium.googlesource.com/libyuv/libyuv/) |
| lz4 | 1:1.11.1-3 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/lz4/-/commits/main) · [upstream](https://lz4.github.io/lz4/) |
| mbedtls3 | 3.6.8-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/mbedtls3/-/commits/main) · [upstream](https://tls.mbed.org) |
| md4c | 0.6.0-2.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/md4c/-/commits/main) · [upstream](https://github.com/mity/md4c) |
| mingw-w64-sdl2 | 2.32.10-1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/mingw-w64-sdl2/-/commits/main) · [upstream](http://libsdl.org) |
| mpfr | 4.2.2-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/mpfr/-/commits/main) · [upstream](https://www.mpfr.org/) |
| mpg123 | 1.34.1-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/mpg123/-/commits/main) · [upstream](https://mpg123.de/) |
| nettle | 4.0-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/nettle/-/commits/main) · [upstream](https://www.lysator.liu.se/~nisse/nettle) |
| ocl-icd | 2.3.5-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/ocl-icd/-/commits/main) · [upstream](https://github.com/OCL-dev/ocl-icd) |
| opencore-amr | 0.1.6-2.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/opencore-amr/-/commits/main) · [upstream](https://sourceforge.net/projects/opencore-amr/) |
| openjpeg2 | 2.5.4-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/openjpeg2/-/commits/main) · [upstream](https://github.com/uclouvain/openjpeg) |
| openssl | 4.1.1-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/openssl/-/commits/main) · [upstream](https://www.openssl.org) |
| opus | 1.6.1-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/opus/-/commits/main) · [upstream](https://www.opus-codec.org/) |
| pango | 1:1.59.0-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/pango/-/commits/main) · [upstream](https://www.pango.org/) |
| pcre2 | 10.49-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/pcre2/-/commits/main) · [upstream](https://github.com/PCRE2Project/pcre2) |
| pixman | 0.46.4-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/pixman/-/commits/main) · [upstream](https://gitlab.freedesktop.org/pixman/pixman) |
| qt6-base | 6.12.1-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/qt6-base/-/commits/main) · [upstream](https://www.qt.io) |
| rav1e | 0.8.1-3.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/rav1e/-/commits/main) · [upstream](https://github.com/xiph/rav1e/) |
| sdl2-compat | 2.32.74-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/sdl2-compat/-/commits/main) · [upstream](https://github.com/libsdl-org/sdl2-compat) |
| sdl2_image | 2.8.12-3.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/sdl2_image/-/commits/main) · [upstream](https://github.com/libsdl-org/SDL_image) |
| sdl2_ttf | 2.24.0-2.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/sdl2_ttf/-/commits/main) · [upstream](https://github.com/libsdl-org/SDL_ttf) |
| sdl3 | 3.4.22-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/sdl3/-/commits/main) · [upstream](https://www.libsdl.org) |
| snappy | 1.3.1-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/snappy/-/commits/main) · [upstream](https://github.com/google/snappy) |
| speex | 1.2.1-3.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/speex/-/commits/main) · [upstream](https://www.speex.org/) |
| srt | 1.5.7-3.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/srt/-/commits/main) · [upstream](https://www.srtalliance.org/) |
| svt-av1 | 4.3.0-1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/svt-av1/-/commits/main) · [upstream](https://gitlab.com/AOMediaCodec/SVT-AV1) |
| systemd-libs | 262.2-1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/systemd/-/commits/main) · [upstream](https://www.github.com/systemd/systemd) |
| ttf-dejavu | 2.37+18+g9b5d1b2f-8 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/ttf-dejavu/-/commits/main) · [upstream](https://dejavu-fonts.github.io) |
| util-linux-libs | 2.42.4-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/util-linux/-/commits/main) · [upstream](https://github.com/util-linux/util-linux) |
| x264 | 3:0.165.r3222.b35605a-2.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/x264/-/commits/main) · [upstream](https://www.videolan.org/developers/x264.html) |
| x265 | 4.3-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/x265/-/commits/main) · [upstream](https://www.x265.org/) |
| xcb-util | 0.4.1-2.2 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/xcb-util/-/commits/main) · [upstream](https://xcb.freedesktop.org) |
| xcb-util-cursor | 0.1.6-1.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/xcb-util-cursor/-/commits/main) · [upstream](https://cgit.freedesktop.org/xcb/util-cursor) |
| xcb-util-image | 0.4.1-3.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/xcb-util-image/-/commits/main) · [upstream](https://xcb.freedesktop.org) |
| xcb-util-keysyms | 0.4.1-5.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/xcb-util-keysyms/-/commits/main) · [upstream](https://xcb.freedesktop.org) |
| xcb-util-renderutil | 0.3.10-2.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/xcb-util-renderutil/-/commits/main) · [upstream](https://xcb.freedesktop.org) |
| xcb-util-wm | 0.4.2-2.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/xcb-util-wm/-/commits/main) · [upstream](https://xcb.freedesktop.org) |
| xvidcore | 1.3.7-4.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/xvidcore/-/commits/main) · [upstream](https://www.xvid.com/) |
| xz | 5.8.5-2 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/xz/-/commits/main) · [upstream](https://tukaani.org/xz/) |
| zeromq | 4.3.5-3.1 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/zeromq/-/commits/main) · [upstream](http://www.zeromq.org) |
| zlib-ng-compat | 2.3.3-2 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/zlib-ng/-/commits/main) · [upstream](https://github.com/zlib-ng/zlib-ng) |
| zstd | 1.6.0-2 | [recipe history](https://gitlab.archlinux.org/archlinux/packaging/packages/zstd/-/commits/main) · [upstream](https://facebook.github.io/zstd/) |

## Windows

For each MSYS2 package use the matching version from the [MSYS2 source package archive](https://repo.msys2.org/mingw/sources/) or the linked recipe history. SDL2 for Windows is built from mingw-w64-sdl2 in the table above. Additional components are [SDL_image 2.8.8](https://github.com/libsdl-org/SDL_image/tree/release-2.8.8), [SDL_ttf 2.24.0](https://github.com/libsdl-org/SDL_ttf/tree/release-2.24.0), [FFmpeg 8.1](https://ffmpeg.org/releases/ffmpeg-8.1.tar.xz) with [BtbN LGPL shared build recipes](https://github.com/BtbN/FFmpeg-Builds), and [7-Zip 26.06](https://www.7-zip.org/a/7z2606-src.7z).

| Package | Recipe |
| --- | --- |
| mingw-w64-x86_64-binutils-2.47-5-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-binutils) |
| mingw-w64-x86_64-brotli-1.2.1-2-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-brotli) |
| mingw-w64-x86_64-bzip2-1.0.8-4-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-bzip2) |
| mingw-w64-x86_64-crt-14.0.0.r777.g38da246f8-2-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-crt) |
| mingw-w64-x86_64-double-conversion-3.4.0-1-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-double-conversion) |
| mingw-w64-x86_64-freetype-2.15.0-1-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-freetype) |
| mingw-w64-x86_64-gcc-16.2.0-7-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-gcc) |
| mingw-w64-x86_64-gcc-libs-16.2.0-7-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-gcc) |
| mingw-w64-x86_64-gettext-runtime-1.0-1-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-gettext) |
| mingw-w64-x86_64-glib2-2.90.2-2-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-glib2) |
| mingw-w64-x86_64-gmp-6.3.0-3-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-gmp) |
| mingw-w64-x86_64-graphite2-1.3.15-1-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-graphite2) |
| mingw-w64-x86_64-harfbuzz-15.2.0-2-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-harfbuzz) |
| mingw-w64-x86_64-headers-14.0.0.r777.g38da246f8-2-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-headers) |
| mingw-w64-x86_64-icu-79.1-1-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-icu) |
| mingw-w64-x86_64-isl-0.28-1-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-isl) |
| mingw-w64-x86_64-libb2-0.98.1-3-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-libb2) |
| mingw-w64-x86_64-libffi-3.8.3-1-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-libffi) |
| mingw-w64-x86_64-libgcc-16.2.0-7-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-gcc) |
| mingw-w64-x86_64-libgomp-16.2.0-7-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-gcc) |
| mingw-w64-x86_64-libiconv-1.19.1-1-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-libiconv) |
| mingw-w64-x86_64-libjpeg-turbo-3.2.1-1-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-libjpeg-turbo) |
| mingw-w64-x86_64-libpng-1.6.59-2-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-libpng) |
| mingw-w64-x86_64-libstdc++-16.2.0-7-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-gcc) |
| mingw-w64-x86_64-libwinpthread-14.0.0.r777.g38da246f8-2-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-winpthreads) |
| mingw-w64-x86_64-md4c-0.6.0-1-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-md4c) |
| mingw-w64-x86_64-mpc-1.4.1-1-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-mpc) |
| mingw-w64-x86_64-mpfr-4.2.2-4-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-mpfr) |
| mingw-w64-x86_64-openssl-4.1.1-2-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-openssl) |
| mingw-w64-x86_64-pcre2-10.50-2-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-pcre2) |
| mingw-w64-x86_64-qt6-base-6.12.1-3-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-qt6-base) |
| mingw-w64-x86_64-windows-default-manifest-20260815-1-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-windows-default-manifest) |
| mingw-w64-x86_64-winpthreads-14.0.0.r777.g38da246f8-2-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-winpthreads) |
| mingw-w64-x86_64-zlib-1.4-3-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-zlib) |
| mingw-w64-x86_64-zstd-1.6.0-1-any | [history](https://github.com/msys2/MINGW-packages/commits/master/mingw-w64-zstd) |
