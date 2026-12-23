/*
    SPDX-FileCopyrightText: 2026 Pavel Kozlov <pkozlov.vrn@gmail.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "amneziawgutils.h"

#include <QHostAddress>
#include <QRegularExpression>
#include <QStringList>

#include <KLocalizedString>

namespace
{
constexpr int MAX_AWG_STRING_LEN = 5 * 1024;
constexpr quint64 UINT16_MAX_VALUE = 0xffffULL;
constexpr quint64 UINT32_MAX_VALUE = 0xffffffffULL;

bool parseUnsigned(const QString &value, quint64 max, quint64 *out = nullptr)
{
    static const QRegularExpression digits(QStringLiteral("^[0-9]+$"));
    const QString trimmed = value.trimmed();
    if (trimmed.isEmpty() || !digits.match(trimmed).hasMatch()) {
        return false;
    }

    bool ok = false;
    const quint64 parsed = trimmed.toULongLong(&ok, 10);
    if (!ok || parsed > max) {
        return false;
    }

    if (out) {
        *out = parsed;
    }
    return true;
}

bool parseRange(const QString &value, quint64 max, quint64 *startOut = nullptr, quint64 *endOut = nullptr)
{
    const QString trimmed = value.trimmed();
    if (trimmed.isEmpty()) {
        return false;
    }

    const int dash = trimmed.indexOf(QLatin1Char('-'));
    if (dash == -1) {
        quint64 single = 0;
        if (!parseUnsigned(trimmed, max, &single)) {
            return false;
        }
        if (startOut) {
            *startOut = single;
        }
        if (endOut) {
            *endOut = single;
        }
        return true;
    }

    const QString startStr = trimmed.left(dash);
    const QString endStr = trimmed.mid(dash + 1);
    if (endStr.contains(QLatin1Char('-'))) {
        return false;
    }

    quint64 start = 0;
    quint64 end = 0;
    if (!parseUnsigned(startStr, max, &start) || !parseUnsigned(endStr, max, &end) || start > end) {
        return false;
    }

    if (startOut) {
        *startOut = start;
    }
    if (endOut) {
        *endOut = end;
    }
    return true;
}

bool parseMagicHeader(const QString &value, quint64 *startOut = nullptr, quint64 *endOut = nullptr)
{
    return parseRange(value, UINT32_MAX_VALUE, startOut, endOut);
}

bool isValidFqdn(const QString &host)
{
    if (host.isEmpty() || host.size() > 253 || !host.contains(QLatin1Char('.'))) {
        return false;
    }

    const QStringList labels = host.split(QLatin1Char('.'));
    if (labels.size() < 2) {
        return false;
    }

    for (const QString &label : labels) {
        if (label.isEmpty() || label.size() > 63) {
            return false;
        }
        for (const QChar ch : label) {
            if (!ch.isLetterOrNumber() && ch != QLatin1Char('-')) {
                return false;
            }
        }
    }

    return true;
}

bool isValidIpHost(const QString &host)
{
    if (host.isEmpty()) {
        return false;
    }

    QHostAddress address;
    if (address.setAddress(host)) {
        return true;
    }

    return isValidFqdn(host);
}

bool parseTag(const QString &tag, const QString &value)
{
    if (tag.isEmpty()) {
        return false;
    }

    if (tag == QLatin1String("c") || tag == QLatin1String("t")) {
        return value.isEmpty();
    }

    if (tag == QLatin1String("b")) {
        if (!value.startsWith(QLatin1String("0x")) || value.size() <= 2 || ((value.size() - 2) % 2) != 0) {
            return false;
        }
        static const QRegularExpression hex(QStringLiteral("^[0-9a-fA-F]+$"));
        return hex.match(value.mid(2)).hasMatch();
    }

    if (tag == QLatin1String("r") || tag == QLatin1String("rc") || tag == QLatin1String("rd")) {
        quint64 ignored = 0;
        return parseUnsigned(value, UINT16_MAX_VALUE, &ignored);
    }

    return false;
}
}

namespace Amneziawg
{
PasswordField::PasswordOption flagsToPasswordOption(NetworkManager::Setting::SecretFlags flags)
{
    if (flags.testFlag(NetworkManager::Setting::AgentOwned)) {
        return PasswordField::StoreForUser;
    }
    if (flags.testFlag(NetworkManager::Setting::NotSaved)) {
        return PasswordField::AlwaysAsk;
    }
    if (flags.testFlag(NetworkManager::Setting::NotRequired)) {
        return PasswordField::NotRequired;
    }
    return PasswordField::StoreForAllUsers;
}

NetworkManager::Setting::SecretFlags passwordOptionToFlags(PasswordField::PasswordOption option)
{
    switch (option) {
    case PasswordField::StoreForUser:
        return NetworkManager::Setting::AgentOwned;
    case PasswordField::StoreForAllUsers:
        return NetworkManager::Setting::None;
    case PasswordField::AlwaysAsk:
        return NetworkManager::Setting::NotSaved;
    case PasswordField::NotRequired:
        return NetworkManager::Setting::NotRequired;
    }
    return NetworkManager::Setting::None;
}

bool isValidKey(const QString &key)
{
    static const QRegularExpression re(QStringLiteral("^[0-9a-zA-Z\\+/]{42}[AEIMQUYcgkosw048]=$"));
    return re.match(key.trimmed()).hasMatch();
}

bool isValidPort(const QString &port)
{
    if (port.trimmed().isEmpty()) {
        return true;
    }
    return parseUnsigned(port, 65535);
}

bool isValidMtu(const QString &mtu)
{
    if (mtu.trimmed().isEmpty()) {
        return true;
    }

    quint64 value = 0;
    if (!parseUnsigned(mtu, 1500, &value)) {
        return false;
    }
    return value == 0 || (value >= 68 && value <= 1500);
}

bool isValidFwMark(const QString &fwmark)
{
    if (fwmark.trimmed().isEmpty()) {
        return true;
    }
    return parseUnsigned(fwmark, UINT32_MAX_VALUE);
}

bool isValidUInt16(const QString &value, quint16 max)
{
    if (value.trimmed().isEmpty()) {
        return true;
    }
    return parseUnsigned(value, max);
}

bool isValidRange(const QString &value)
{
    if (value.trimmed().isEmpty()) {
        return true;
    }
    return parseRange(value, UINT16_MAX_VALUE);
}

bool isValidMagicHeader(const QString &value)
{
    if (value.trimmed().isEmpty()) {
        return true;
    }
    return parseMagicHeader(value);
}

bool magicHeadersOverlap(const QString &h1, const QString &h2, const QString &h3, const QString &h4)
{
    const QString headers[] = {h1, h2, h3, h4};
    quint64 starts[4] = {};
    quint64 ends[4] = {};
    bool present[4] = {};

    for (int i = 0; i < 4; ++i) {
        if (!headers[i].trimmed().isEmpty()) {
            present[i] = parseMagicHeader(headers[i], &starts[i], &ends[i]);
        }
    }

    for (int i = 0; i < 4; ++i) {
        for (int j = i + 1; j < 4; ++j) {
            if (present[i] && present[j]) {
                if (!(ends[j] < starts[i] || ends[i] < starts[j])) {
                    return true;
                }
            }
        }
    }

    return false;
}

bool isValidIPacket(const QString &value)
{
    const QString trimmed = value.trimmed();
    if (trimmed.isEmpty()) {
        return true;
    }
    if (trimmed.size() > MAX_AWG_STRING_LEN) {
        return false;
    }

    const QStringList tokens = trimmed.split(QLatin1Char('<'));
    for (QString token : tokens) {
        token = token.trimmed();
        if (token.isEmpty()) {
            continue;
        }
        if (!token.endsWith(QLatin1Char('>'))) {
            return false;
        }
        token.chop(1);
        token = token.trimmed();
        if (token.isEmpty()) {
            continue;
        }

        const int space = token.indexOf(QLatin1Char(' '));
        const QString tag = space == -1 ? token : token.left(space);
        const QString tagValue = space == -1 ? QString() : token.mid(space + 1).trimmed();
        if (!parseTag(tag, tagValue)) {
            return false;
        }
    }

    return true;
}

bool isValidEndpoint(const QString &endpoint)
{
    const QString value = endpoint.trimmed();
    if (value.isEmpty()) {
        return false;
    }

    QString host;
    QString port;

    if (value.startsWith(QLatin1Char('['))) {
        const int close = value.indexOf(QLatin1Char(']'));
        if (close <= 1 || close + 1 >= value.size() || value.at(close + 1) != QLatin1Char(':')) {
            return false;
        }
        host = value.mid(1, close - 1);
        port = value.mid(close + 2);

        QHostAddress address;
        if (!address.setAddress(host) || address.protocol() != QAbstractSocket::IPv6Protocol) {
            return false;
        }
    } else {
        const int colon = value.indexOf(QLatin1Char(':'));
        if (colon <= 0 || value.indexOf(QLatin1Char(':'), colon + 1) != -1) {
            return false;
        }
        host = value.left(colon);
        port = value.mid(colon + 1);
        if (!isValidIpHost(host)) {
            return false;
        }
    }

    quint64 parsedPort = 0;
    return parseUnsigned(port, 65535, &parsedPort) && parsedPort >= 1;
}

bool isValidAllowedIps(const QString &allowedIps)
{
    const QString value = allowedIps.trimmed();
    if (value.isEmpty()) {
        return false;
    }

    const QStringList entries = value.split(QLatin1Char(','));
    for (const QString &rawEntry : entries) {
        const QString entry = rawEntry.trimmed();
        if (entry.isEmpty()) {
            return false;
        }

        const int slash = entry.indexOf(QLatin1Char('/'));
        if (slash <= 0 || slash == entry.size() - 1 || entry.indexOf(QLatin1Char('/'), slash + 1) != -1) {
            return false;
        }

        const QString addressStr = entry.left(slash);
        const QString prefixStr = entry.mid(slash + 1);
        QHostAddress address;
        if (!address.setAddress(addressStr)) {
            return false;
        }

        const quint64 maxPrefix = address.protocol() == QAbstractSocket::IPv4Protocol ? 32 : 128;
        quint64 prefix = 0;
        if (!parseUnsigned(prefixStr, maxPrefix, &prefix)) {
            return false;
        }
    }

    return true;
}

bool isValidKeepAlive(const QString &keepAlive)
{
    const QString value = keepAlive.trimmed();
    if (value.isEmpty() || value.compare(QLatin1String("off"), Qt::CaseInsensitive) == 0) {
        return true;
    }
    return parseRange(value, UINT16_MAX_VALUE);
}

bool isValidString(const QString &value)
{
    if (value.trimmed().isEmpty()) {
        return true;
    }
    return value.size() <= MAX_AWG_STRING_LEN && !value.contains(QLatin1Char('\n')) && !value.contains(QLatin1Char('\r'));
}

QString validatePeer(const Peer &peer)
{
    const QString publicKey = peer.publicKey.trimmed();
    if (publicKey.isEmpty() || !isValidKey(publicKey)) {
        return i18n("Public key must be a 32-byte base64 key.");
    }

    const QString presharedKey = peer.presharedKey.trimmed();
    if (!presharedKey.isEmpty() && !isValidKey(presharedKey)) {
        return i18n("Preshared key must be a 32-byte base64 key.");
    }

    if (!isValidEndpoint(peer.endpoint)) {
        return i18n("Endpoint must be in host:port form.");
    }

    if (!isValidAllowedIps(peer.allowedIps)) {
        return i18n("Allowed IPs must be a comma-separated list of CIDR addresses.");
    }

    if (!isValidKeepAlive(peer.keepAlive)) {
        return i18n("Persistent keepalive must be a number or a range between 0 and 65535.");
    }

    return {};
}
}
