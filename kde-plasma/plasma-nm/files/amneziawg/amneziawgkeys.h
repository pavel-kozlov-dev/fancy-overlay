/*
    SPDX-FileCopyrightText: 2026 Pavel Kozlov <pkozlov.vrn@gmail.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#ifndef PLASMA_NM_AMNEZIAWG_KEYS_H
#define PLASMA_NM_AMNEZIAWG_KEYS_H

#include <QString>

#include <NetworkManagerQt/Setting>

namespace Amneziawg
{
inline constexpr char ServiceType[] = "org.freedesktop.NetworkManager.amneziawg";

// NetworkManager VPN data keys used by network-manager-amneziawg.
inline constexpr char PrivateKey[] = "local-private-key";
inline constexpr char PublicKey[] = "peer-public-key";
inline constexpr char ListenPort[] = "local-listen-port";
inline constexpr char FwMark[] = "interface-fw-mark";
inline constexpr char Jc[] = "connection-jc";
inline constexpr char Jmin[] = "connection-jmin";
inline constexpr char Jmax[] = "connection-jmax";
inline constexpr char S1[] = "connection-s1";
inline constexpr char S2[] = "connection-s2";
inline constexpr char S3[] = "connection-s3";
inline constexpr char S4[] = "connection-s4";
inline constexpr char H1[] = "connection-h1";
inline constexpr char H2[] = "connection-h2";
inline constexpr char H3[] = "connection-h3";
inline constexpr char H4[] = "connection-h4";
inline constexpr char I1[] = "connection-i1";
inline constexpr char I2[] = "connection-i2";
inline constexpr char I3[] = "connection-i3";
inline constexpr char I4[] = "connection-i4";
inline constexpr char I5[] = "connection-i5";
inline constexpr char HeaderProtectionKey[] = "connection-header-protection-key";
inline constexpr char ContentPaddingAddition[] = "connection-content-padding-addition";
inline constexpr char RekeyAfterTime[] = "connection-rekey-after-time";
inline constexpr char RekeyTimeout[] = "connection-rekey-timeout";
inline constexpr char RejectAfterTime[] = "connection-reject-after-time";
inline constexpr char KeepaliveTimeout[] = "connection-keepalive-timeout";
inline constexpr char MaxHandshakeAttempts[] = "connection-max-handshake-attempts";
inline constexpr char RandomTrailers[] = "connection-random-trailers";
inline constexpr char DisableCookies[] = "connection-disable-cookies";
inline constexpr char MTU[] = "interface-mtu";
inline constexpr char PreUp[] = "script-pre-up";
inline constexpr char PostUp[] = "script-post-up";
inline constexpr char PreDown[] = "script-pre-down";
inline constexpr char PostDown[] = "script-post-down";

// Peer keys are indexed: peer-<n>-<key>, starting at 0.
inline constexpr char PeerPublicKey[] = "public-key";
inline constexpr char PeerPresharedKey[] = "preshared-key";
inline constexpr char PeerAllowedIps[] = "allowed-ips";
inline constexpr char PeerEndpoint[] = "endpoint";
inline constexpr char PeerKeepAlive[] = "keep-alive";
inline constexpr char PeerAdvancedSecurity[] = "advanced-security";

inline QString peerKey(int index, const char *suffix)
{
    return QStringLiteral("peer-%1-%2").arg(index).arg(QLatin1String(suffix));
}

struct Peer {
    QString publicKey;
    QString presharedKey;
    NetworkManager::Setting::SecretFlags presharedKeyFlags = NetworkManager::Setting::NotRequired;
    QString endpoint;
    QString allowedIps;
    QString keepAlive;
    bool advancedSecurity = false;
};
}

#endif // PLASMA_NM_AMNEZIAWG_KEYS_H
