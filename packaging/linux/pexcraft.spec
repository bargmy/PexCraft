Name: pexcraft
Version: %{build_version}
Release: 1
Summary: Block sandbox game for SDL2 and OpenGL
License: MIT
URL: https://github.com/bargmy/PexCraft
ExclusiveArch: x86_64
Requires: python3
Recommends: SDL2_mixer, mpg123-libs
%global _build_id_links none
%global __os_install_post %{nil}

%description
Explore and build worlds in PexCraft. The first launch offers resource setup.

%install
mkdir -p "%{buildroot}"
cp -a "%{_sourcedir}/usr" "%{buildroot}/"

%files
%{_bindir}/pexcraft
%{_datadir}/applications/pexcraft.desktop
%{_datadir}/icons/hicolor/scalable/apps/pexcraft.svg
%license %{_datadir}/licenses/pexcraft/LICENSE
