%global debug_package %{nil}
%global _build_id_links none
%global source_date_epoch_from_changelog 0

Name:           flipclock
Version:        %{flipclock_version}
Release:        1%{?dist}
Summary:        Relógio flip para a área de trabalho
License:        LicenseRef-Flipclock AND OFL-1.1 AND (MIT OR Apache-2.0) AND MIT
ExclusiveArch:  x86_64

BuildRequires:  dbus-devel
BuildRequires:  desktop-file-utils
BuildRequires:  patchelf

Requires:       libdbus-1.so.3()(64bit)
Requires:       libvulkan.so.1()(64bit)
Requires:       libEGL.so.1()(64bit)
Requires:       libwayland-egl.so.1()(64bit)
Requires:       tzdata
Requires:       ca-certificates
Recommends:     /usr/bin/busctl
Recommends:     mesa-vulkan-drivers

%description
Relógio flip em Blood com pkg/ui. A biblioteca wgpu-native está embutida no
binário.

%install
install -Dm755 "%{flipclock_binary}" %{buildroot}%{_bindir}/flipclock
patchelf --remove-rpath %{buildroot}%{_bindir}/flipclock

install -d %{buildroot}%{_datadir}/flipclock %{buildroot}%{_licensedir}/%{name}
find "%{flipclock_source}/assets" -maxdepth 1 -type f ! -name OFL.txt \
    -exec install -m644 -t %{buildroot}%{_datadir}/flipclock {} +
install -m644 "%{flipclock_source}/assets/OFL.txt" \
    %{buildroot}%{_licensedir}/%{name}/Roboto-Condensed-OFL.txt
install -m644 -t %{buildroot}%{_licensedir}/%{name} "%{flipclock_source}"/packaging/licenses/*.txt

install -Dm644 "%{flipclock_source}/packaging/flipclock.desktop" \
    %{buildroot}%{_datadir}/applications/flipclock.desktop
for size in 32x32 128x128 256x256 512x512; do
    install -Dm644 "%{flipclock_source}/packaging/icons/$size.png" \
        %{buildroot}%{_datadir}/icons/hicolor/$size/apps/flipclock.png
done

%check
desktop-file-validate %{buildroot}%{_datadir}/applications/flipclock.desktop

%files
%{_bindir}/flipclock
%{_datadir}/flipclock
%{_datadir}/applications/flipclock.desktop
%{_datadir}/icons/hicolor/*/apps/flipclock.png
%dir %{_licensedir}/%{name}
%license %{_licensedir}/%{name}/*
