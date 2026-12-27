#!/usr/bin/env bash
# Package the same tested x86-64 ELF for all three package managers.
set -euo pipefail
cd "$(dirname "$0")/.."
binary=${1:-pexcraft_sdl2}
out=${2:-dist/linux-packages}
[[ -x $binary && $(uname -m) == x86_64 ]]
LC_ALL=C readelf -h "$binary" | grep -q 'Advanced Micro Devices X86-64'
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
export PEX_VERSION="1.2.5.$(git log -1 --format=%ct).g$(git rev-parse --short=10 HEAD)"
root=$tmp/payload
install -Dm755 "$binary" "$root/usr/bin/pexcraft"
install -Dm644 LICENSE "$root/usr/share/licenses/pexcraft/LICENSE"
install -Dm644 packaging/linux/pexcraft.desktop "$root/usr/share/applications/pexcraft.desktop"
install -Dm644 packaging/linux/pexcraft.svg "$root/usr/share/icons/hicolor/scalable/apps/pexcraft.svg"
desktop-file-validate "$root/usr/share/applications/pexcraft.desktop"
mkdir -p "$tmp/packages" "$tmp/deb/DEBIAN"
cp -a "$root/usr" "$tmp/deb/"
cat >"$tmp/deb/DEBIAN/control" <<CONTROL
Package: pexcraft
Version: $PEX_VERSION-1
Architecture: amd64
Section: games
Priority: optional
Maintainer: PexCraft contributors <bargmy@users.noreply.github.com>
Homepage: https://github.com/bargmy/PexCraft
Depends: libc6 (>= $(objdump -T "$binary" | grep -oE 'GLIBC_[0-9.]+' | cut -d_ -f2 | sort -V | tail -1)), libsdl2-2.0-0, libsdl2-image-2.0-0, libgl1, libglu1-mesa, zlib1g, python3
Recommends: libsdl2-mixer-2.0-0, libmpg123-0t64 | libmpg123-0
Description: Block sandbox game for SDL2 and OpenGL
 Explore and build worlds in PexCraft. First launch offers resource setup.
CONTROL
dpkg-deb --root-owner-group --build "$tmp/deb" "$tmp/packages/"
rpmbuild -bb --define "_topdir $tmp/rpm" --define "_sourcedir $root" \
    --define "build_version $PEX_VERSION" packaging/linux/pexcraft.spec
cp "$tmp"/rpm/RPMS/x86_64/*.rpm "$tmp/packages/"
cp packaging/linux/PKGBUILD "$tmp/"
# makepkg queries installed packages for .BUILDINFO even with --nodeps.
# Ubuntu runners have pacman tools but no initialized system database.
mkdir "$tmp/pacman-db"
export PACMAN="$tmp/pacman"
cat >"$PACMAN" <<'SH'
#!/bin/sh
exec pacman --config "${PACMAN_CONF:-/etc/pacman.conf}" --dbpath "$0-db" "$@"
SH
chmod +x "$PACMAN"
cp "${MAKEPKG_CONF:-/etc/makepkg.conf}" "$tmp/makepkg.conf"
echo "PKGEXT='.pkg.tar.zst'" >> "$tmp/makepkg.conf"
(cd "$tmp" && makepkg --config "$tmp/makepkg.conf" --nodeps --nosign --noconfirm)
cp "$tmp"/*.pkg.tar.zst "$tmp/packages/"

# Compare extracted payloads, including permissions on the executable.
cd "$tmp/packages"
dpkg-deb -x ./*.deb "$tmp/deb-check"
rpmkeys -K ./*.rpm
rpm -qpR ./*.rpm | grep 'libSDL2-2.0.so.0'
mkdir "$tmp/rpm-check" "$tmp/arch-check"
rpm2cpio ./*.rpm | (cd "$tmp/rpm-check" && cpio -idm --quiet)
"$PACMAN" -Qp ./*.pkg.tar.zst
bsdtar -xf ./*.pkg.tar.zst -C "$tmp/arch-check" usr
for format in deb rpm arch; do
    test -x "$tmp/$format-check/usr/bin/pexcraft"
    diff -r "$root/usr" "$tmp/$format-check/usr"
done
sha256sum ./*.deb ./*.rpm ./*.pkg.tar.zst > SHA256SUMS
sha256sum -c SHA256SUMS
cd - >/dev/null
mkdir -p "$out"
cp "$tmp/packages/"* "$out/"
