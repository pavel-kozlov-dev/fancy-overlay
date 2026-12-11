# Copyright 2024 Gentoo Authors
# Distributed under the terms of the GNU General Public License v2

EAPI=8

inherit cmake optfeature xdg

DESCRIPTION="Raspberry Pi Imaging Utility"
HOMEPAGE="
https://www.raspberrypi.com/software/
https://github.com/raspberrypi/rpi-imager
"
SRC_URI="https://github.com/raspberrypi/rpi-imager/archive/refs/tags/v${PV}.tar.gz -> ${P}.tar.gz"
S="${WORKDIR}/${P}/src"

LICENSE="Apache-2.0"
SLOT="0"

# Release tarballs have no git metadata, so teach upstream's version generator
# to take the version from the ebuild instead of reporting 0.0.0-unknown.
PATCHES=( "${FILESDIR}/${P}-version-from-pv.patch" )

KEYWORDS="~amd64"
IUSE="telemetry"

RDEPEND="
	app-arch/libarchive:=
	app-arch/xz-utils
	app-crypt/gpgme:=
	dev-libs/nettle:=
	net-dns/libidn2:=
	net-libs/gnutls:=
	sys-apps/util-linux
	sys-libs/liburing:=
	sys-libs/zlib
	virtual/libudev:=
	dev-qt/qtbase:6[concurrent,dbus,gui,network,widgets]
	dev-qt/qtdeclarative:6
	dev-qt/qtsvg:6
"
DEPEND="${RDEPEND}"
BDEPEND="
	dev-qt/qttools:6[linguist]
"

src_configure() {
	local mycmakeargs=(
		-DBUILD_TESTING=OFF
		-DRPI_IMAGER_VERSION=${PV}
		-DENABLE_TELEMETRY=$(usex telemetry)
		-DENABLE_CHECK_VERSION=NO
	)

	cmake_src_configure
}

# Upstream's test suite needs extra fixtures/tools and is not needed for
# producing the imager binary. Keep it off even when FEATURES=test is set.
src_test() { :; }

pkg_postinst() {
	xdg_pkg_postinst
	optfeature "running as a non-root user" sys-fs/udisks
}
