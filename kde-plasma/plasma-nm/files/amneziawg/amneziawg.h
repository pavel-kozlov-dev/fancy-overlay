/*
    SPDX-FileCopyrightText: 2026 Pavel Kozlov <pkozlov.vrn@gmail.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#ifndef PLASMA_NM_AMNEZIAWG_H
#define PLASMA_NM_AMNEZIAWG_H

#include "vpnuiplugin.h"

class Q_DECL_EXPORT AmneziawgUiPlugin : public VpnUiPlugin
{
    Q_OBJECT
public:
    explicit AmneziawgUiPlugin(QObject *parent = nullptr, const QVariantList & = QVariantList());
    ~AmneziawgUiPlugin() override;

    SettingWidget *widget(const NetworkManager::VpnSetting::Ptr &setting, QWidget *parent) override;
    SettingWidget *askUser(const NetworkManager::VpnSetting::Ptr &setting, const QStringList &hints, QWidget *parent) override;
    QString suggestedFileName(const NetworkManager::ConnectionSettings::Ptr &connection) const override;
    QStringList supportedFileExtensions() const override;
    ImportResult importConnectionSettings(const QString &fileName) override;
    ExportResult exportConnectionSettings(const NetworkManager::ConnectionSettings::Ptr &connection, const QString &fileName) override;
};

#endif // PLASMA_NM_AMNEZIAWG_H
