# Copyright 1999-2026 Gentoo Authors
# Distributed under the terms of the GNU General Public License v2

EAPI=8

inherit cmake

if [[ ${PV} == 9999 ]]; then
	inherit git-r3
	EGIT_REPO_URI="https://github.com/vovochka404/network-manager-amneziawg.git"
	EGIT_BRANCH="master"
else
	SRC_URI="https://github.com/vovochka404/network-manager-amneziawg/archive/refs/tags/v${PV}.tar.gz -> ${P}.tar.gz"
	S="${WORKDIR}/network-manager-amneziawg-${PV}"
	KEYWORDS="~amd64"
fi

DESCRIPTION="NetworkManager VPN plugin for AmneziaWG"
HOMEPAGE="https://github.com/vovochka404/network-manager-amneziawg"

LICENSE="GPL-2+"
SLOT="0"
IUSE="gtk gtk4 test"
RESTRICT="!test? ( test )"

COMMON_DEPEND="
	>=dev-libs/glib-2.32:2
	>=net-misc/networkmanager-1.14
	gtk? (
		>=net-libs/libnma-1.8.0
		>=x11-libs/gtk+-3.16:3
	)
	gtk4? (
		>=gui-libs/gtk-4.6:4
		>=net-libs/libnma-1.8.36
	)
"
DEPEND="${COMMON_DEPEND}"
RDEPEND="${COMMON_DEPEND}
	net-vpn/amneziawg-tools
"
BDEPEND="
	dev-util/intltool
	>=sys-devel/gettext-0.19
	virtual/pkgconfig
"

src_configure() {
	local mycmakeargs=(
		-DDIST_VERSION="${PV}"
		-DWITH_GTK3=$(usex gtk ON OFF)
		-DWITH_GTK4=$(usex gtk4 ON OFF)
	)

	cmake_src_configure
}
