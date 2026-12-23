/*
    SPDX-FileCopyrightText: 2026 Pavel Kozlov <pkozlov.vrn@gmail.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "amneziawg.h"
#include "amneziawgauthwidget.h"
#include "amneziawgkeys.h"
#include "amneziawgwidget.h"

#include <QSaveFile>
#include <QTextStream>
#include <QUrl>

#include <KLocalizedString>
#include <KPluginFactory>

#include <NetworkManager.h>
#include <NetworkManagerQt/ConnectionSettings>
#include <NetworkManagerQt/Ipv4Setting>
#include <NetworkManagerQt/Ipv6Setting>
#include <NetworkManagerQt/VpnSetting>

using namespace Amneziawg;

namespace
{
QStringList connectionAddresses(const NetworkManager::ConnectionSettings::Ptr &connection)
{
    QStringList result;

    auto ipv4 = connection->setting(NetworkManager::Setting::Ipv4).dynamicCast<NetworkManager::Ipv4Setting>();
    if (ipv4) {
        for (const NetworkManager::IpAddress &address : ipv4->addresses()) {
            result.append(QStringLiteral("%1/%2").arg(address.ip().toString()).arg(address.prefixLength()));
        }
    }

    auto ipv6 = connection->setting(NetworkManager::Setting::Ipv6).dynamicCast<NetworkManager::Ipv6Setting>();
    if (ipv6) {
        for (const NetworkManager::IpAddress &address : ipv6->addresses()) {
            result.append(QStringLiteral("[%1]/%2").arg(address.ip().toString()).arg(address.prefixLength()));
        }
    }

    return result;
}

QStringList connectionDnsServers(const NetworkManager::ConnectionSettings::Ptr &connection)
{
    QStringList result;

    auto ipv4 = connection->setting(NetworkManager::Setting::Ipv4).dynamicCast<NetworkManager::Ipv4Setting>();
    if (ipv4) {
        for (const QHostAddress &address : ipv4->dns()) {
            result.append(address.toString());
        }
    }

    auto ipv6 = connection->setting(NetworkManager::Setting::Ipv6).dynamicCast<NetworkManager::Ipv6Setting>();
    if (ipv6) {
        for (const QHostAddress &address : ipv6->dns()) {
            result.append(address.toString());
        }
    }

    return result;
}

bool isEnabledValue(const QString &value)
{
    return value.compare(QLatin1String("on"), Qt::CaseInsensitive) == 0 || value.compare(QLatin1String("true"), Qt::CaseInsensitive) == 0;
}

bool isDisabledKeepAlive(const QString &value)
{
    const QString trimmed = value.trimmed();
    return trimmed.isEmpty() || trimmed == QLatin1String("0") || trimmed.compare(QLatin1String("off"), Qt::CaseInsensitive) == 0;
}
}

K_PLUGIN_CLASS_WITH_JSON(AmneziawgUiPlugin, "plasmanetworkmanagement_amneziawgui.json")

AmneziawgUiPlugin::AmneziawgUiPlugin(QObject *parent, const QVariantList &)
    : VpnUiPlugin(parent)
{
}

AmneziawgUiPlugin::~AmneziawgUiPlugin() = default;

SettingWidget *AmneziawgUiPlugin::widget(const NetworkManager::VpnSetting::Ptr &setting, QWidget *parent)
{
    return new AmneziawgSettingWidget(setting, parent);
}

SettingWidget *AmneziawgUiPlugin::askUser(const NetworkManager::VpnSetting::Ptr &setting, const QStringList &hints, QWidget *parent)
{
    return new AmneziawgAuthWidget(setting, hints, parent);
}

QString AmneziawgUiPlugin::suggestedFileName(const NetworkManager::ConnectionSettings::Ptr &connection) const
{
    QString name = connection->id();
    name.replace(QLatin1Char('/'), QLatin1Char('_'));
    return name + QStringLiteral(".conf");
}

QStringList AmneziawgUiPlugin::supportedFileExtensions() const
{
    return {QStringLiteral("*.conf"), QStringLiteral("*.awg"), QStringLiteral("*.amneziawg"), QStringLiteral("*.cnf")};
}

VpnUiPlugin::ImportResult AmneziawgUiPlugin::importConnectionSettings(const QString &fileName)
{
    GError *error = nullptr;
    GSList *plugins = nm_vpn_plugin_info_list_load();
    NMVpnPluginInfo *pluginInfo = nm_vpn_plugin_info_list_find_by_service(plugins, ServiceType);
    if (!pluginInfo) {
        g_slist_free_full(plugins, g_object_unref);
        return VpnUiPlugin::ImportResult::fail(i18n("NetworkManager is missing support for AmneziaWG"));
    }

    NMVpnEditorPlugin *plugin = nm_vpn_plugin_info_load_editor_plugin(pluginInfo, &error);
    if (!plugin) {
        const QString errorMessage = error ? QString::fromUtf8(error->message) : i18n("Could not load the AmneziaWG editor plugin");
        if (error) {
            g_error_free(error);
        }
        g_slist_free_full(plugins, g_object_unref);
        return VpnUiPlugin::ImportResult::fail(errorMessage);
    }

    NMConnection *connection = nm_vpn_editor_plugin_import(plugin, fileName.toUtf8().constData(), &error);
    g_slist_free_full(plugins, g_object_unref);

    if (!connection) {
        const QString errorMessage = error ? QString::fromUtf8(error->message) : i18n("Could not import the AmneziaWG configuration");
        if (error) {
            g_error_free(error);
        }
        return VpnUiPlugin::ImportResult::fail(errorMessage);
    }

    return VpnUiPlugin::ImportResult::pass(connection);
}

VpnUiPlugin::ExportResult AmneziawgUiPlugin::exportConnectionSettings(const NetworkManager::ConnectionSettings::Ptr &connection, const QString &fileName)
{
    NetworkManager::VpnSetting::Ptr vpnSetting = connection->setting(NetworkManager::Setting::Vpn).dynamicCast<NetworkManager::VpnSetting>();
    if (!vpnSetting) {
        return VpnUiPlugin::ExportResult::fail(i18n("Missing VPN setting"));
    }

    const NMStringMap data = vpnSetting->data();
    const NMStringMap secrets = vpnSetting->secrets();

    QStringList lines;
    auto appendItem = [&lines](const QString &key, const QString &value) {
        const QString trimmed = value.trimmed();
        if (!trimmed.isEmpty()) {
            lines.append(QStringLiteral("%1 = %2").arg(key, trimmed));
        }
    };
    auto dataValue = [&data](const char *key) {
        return data.value(QLatin1String(key));
    };

    lines.append(QStringLiteral("[Interface]"));
    appendItem(QStringLiteral("PrivateKey"), secrets.value(QLatin1String(PrivateKey)));
    appendItem(QStringLiteral("#_PublicKey"), dataValue(PublicKey));
    appendItem(QStringLiteral("Address"), connectionAddresses(connection).join(QStringLiteral(", ")));
    appendItem(QStringLiteral("ListenPort"), dataValue(ListenPort));
    appendItem(QStringLiteral("DNS"), connectionDnsServers(connection).join(QStringLiteral(", ")));
    appendItem(QStringLiteral("FwMark"), dataValue(FwMark));
    appendItem(QStringLiteral("MTU"), dataValue(MTU));

    auto valueOrZero = [&data](const char *key) {
        const QString value = data.value(QLatin1String(key));
        return value.isEmpty() ? QStringLiteral("0") : value;
    };
    lines.append(QStringLiteral("Jc = %1").arg(valueOrZero(Jc)));
    lines.append(QStringLiteral("Jmin = %1").arg(valueOrZero(Jmin)));
    lines.append(QStringLiteral("Jmax = %1").arg(valueOrZero(Jmax)));
    lines.append(QStringLiteral("S1 = %1").arg(valueOrZero(S1)));
    lines.append(QStringLiteral("S2 = %1").arg(valueOrZero(S2)));
    lines.append(QStringLiteral("S3 = %1").arg(valueOrZero(S3)));
    lines.append(QStringLiteral("S4 = %1").arg(valueOrZero(S4)));
    appendItem(QStringLiteral("H1"), dataValue(H1));
    appendItem(QStringLiteral("H2"), dataValue(H2));
    appendItem(QStringLiteral("H3"), dataValue(H3));
    appendItem(QStringLiteral("H4"), dataValue(H4));
    appendItem(QStringLiteral("I1"), dataValue(I1));
    appendItem(QStringLiteral("I2"), dataValue(I2));
    appendItem(QStringLiteral("I3"), dataValue(I3));
    appendItem(QStringLiteral("I4"), dataValue(I4));
    appendItem(QStringLiteral("I5"), dataValue(I5));
    appendItem(QStringLiteral("HeaderProtectionKey"), dataValue(HeaderProtectionKey));
    appendItem(QStringLiteral("ContentPaddingAddition"), dataValue(ContentPaddingAddition));
    appendItem(QStringLiteral("RekeyAfterTime"), dataValue(RekeyAfterTime));
    appendItem(QStringLiteral("RekeyTimeout"), dataValue(RekeyTimeout));
    appendItem(QStringLiteral("RejectAfterTime"), dataValue(RejectAfterTime));
    appendItem(QStringLiteral("KeepaliveTimeout"), dataValue(KeepaliveTimeout));
    appendItem(QStringLiteral("MaxHandshakeAttempts"), dataValue(MaxHandshakeAttempts));
    if (isEnabledValue(dataValue(RandomTrailers))) {
        lines.append(QStringLiteral("RandomTrailers = on"));
    }
    if (isEnabledValue(dataValue(DisableCookies))) {
        lines.append(QStringLiteral("DisableCookies = on"));
    }
    appendItem(QStringLiteral("PreUp"), dataValue(PreUp));
    appendItem(QStringLiteral("PostUp"), dataValue(PostUp));
    appendItem(QStringLiteral("PreDown"), dataValue(PreDown));
    appendItem(QStringLiteral("PostDown"), dataValue(PostDown));

    for (int index = 0; index < 16; ++index) {
        const QString publicKey = data.value(peerKey(index, PeerPublicKey));
        if (publicKey.isEmpty()) {
            break;
        }

        lines.append(QString());
        lines.append(QStringLiteral("[Peer]"));
        appendItem(QStringLiteral("PublicKey"), publicKey);
        appendItem(QStringLiteral("PresharedKey"), secrets.value(peerKey(index, PeerPresharedKey)));
        appendItem(QStringLiteral("Endpoint"), data.value(peerKey(index, PeerEndpoint)));
        const QString keepAlive = data.value(peerKey(index, PeerKeepAlive));
        if (!isDisabledKeepAlive(keepAlive)) {
            appendItem(QStringLiteral("PersistentKeepalive"), keepAlive);
        }
        appendItem(QStringLiteral("AllowedIPs"), data.value(peerKey(index, PeerAllowedIps)));
        if (isEnabledValue(data.value(peerKey(index, PeerAdvancedSecurity)))) {
            lines.append(QStringLiteral("AdvancedSecurity = on"));
        }
    }

    QSaveFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return VpnUiPlugin::ExportResult::fail(i18n("Could not open file for writing: %1", file.errorString()));
    }

    QTextStream out(&file);
    out << lines.join(QLatin1Char('\n')) << QLatin1Char('\n');
    if (!file.commit()) {
        return VpnUiPlugin::ExportResult::fail(i18n("Could not write file: %1", file.errorString()));
    }

    return VpnUiPlugin::ExportResult::pass();
}

#include "amneziawg.moc"

#include "moc_amneziawg.cpp"
