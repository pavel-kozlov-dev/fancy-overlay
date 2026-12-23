/*
    SPDX-FileCopyrightText: 2026 Pavel Kozlov <pkozlov.vrn@gmail.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#ifndef PLASMA_NM_AMNEZIAWG_AUTH_WIDGET_H
#define PLASMA_NM_AMNEZIAWG_AUTH_WIDGET_H

#include "settingwidget.h"

#include <NetworkManagerQt/VpnSetting>

class AmneziawgAuthWidget : public SettingWidget
{
    Q_OBJECT
public:
    explicit AmneziawgAuthWidget(const NetworkManager::VpnSetting::Ptr &setting, const QStringList &hints, QWidget *parent = nullptr);
    ~AmneziawgAuthWidget() override;

    QVariantMap setting() const override;

private:
    class Private;
    Private *const d;
};

#endif // PLASMA_NM_AMNEZIAWG_AUTH_WIDGET_H
