/*
    SPDX-FileCopyrightText: 2026 Pavel Kozlov <pkozlov.vrn@gmail.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#ifndef PLASMA_NM_AMNEZIAWG_UTILS_H
#define PLASMA_NM_AMNEZIAWG_UTILS_H

#include <QString>

#include <NetworkManagerQt/Setting>

#include "passwordfield.h"

#include "amneziawgkeys.h"

namespace Amneziawg
{
PasswordField::PasswordOption flagsToPasswordOption(NetworkManager::Setting::SecretFlags flags);
NetworkManager::Setting::SecretFlags passwordOptionToFlags(PasswordField::PasswordOption option);

bool isValidKey(const QString &key);
bool isValidPort(const QString &port);
bool isValidMtu(const QString &mtu);
bool isValidFwMark(const QString &fwmark);
bool isValidUInt16(const QString &value, quint16 max = 65535);
bool isValidRange(const QString &value);
bool isValidMagicHeader(const QString &value);
bool magicHeadersOverlap(const QString &h1, const QString &h2, const QString &h3, const QString &h4);
bool isValidIPacket(const QString &value);
bool isValidEndpoint(const QString &endpoint);
bool isValidAllowedIps(const QString &allowedIps);
bool isValidKeepAlive(const QString &keepAlive);
bool isValidString(const QString &value);
QString validatePeer(const Peer &peer);
}

#endif // PLASMA_NM_AMNEZIAWG_UTILS_H
