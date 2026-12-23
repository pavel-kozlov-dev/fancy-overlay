/*
    SPDX-FileCopyrightText: 2026 Pavel Kozlov <pkozlov.vrn@gmail.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#ifndef PLASMA_NM_AMNEZIAWG_WIDGET_H
#define PLASMA_NM_AMNEZIAWG_WIDGET_H

#include "settingwidget.h"

#include <NetworkManagerQt/VpnSetting>

class AmneziawgSettingWidget : public SettingWidget
{
    Q_OBJECT
public:
    explicit AmneziawgSettingWidget(const NetworkManager::VpnSetting::Ptr &setting, QWidget *parent = nullptr);
    ~AmneziawgSettingWidget() override;

    void loadConfig(const NetworkManager::Setting::Ptr &setting) override;
    void loadSecrets(const NetworkManager::Setting::Ptr &setting) override;

    QVariantMap setting() const override;
    bool isValid() const override;

    QString validationError() const;

private Q_SLOTS:
    void editPeers();
    void updateValidation();

private:
    void updatePeersLabel();

    class Private;
    Private *const d;
};

#endif // PLASMA_NM_AMNEZIAWG_WIDGET_H
