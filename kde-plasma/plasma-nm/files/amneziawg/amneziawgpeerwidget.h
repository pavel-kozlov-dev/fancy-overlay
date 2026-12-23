/*
    SPDX-FileCopyrightText: 2026 Pavel Kozlov <pkozlov.vrn@gmail.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#ifndef PLASMA_NM_AMNEZIAWG_PEER_WIDGET_H
#define PLASMA_NM_AMNEZIAWG_PEER_WIDGET_H

#include "amneziawgkeys.h"

#include <QWidget>

class AmneziawgPeerWidget : public QWidget
{
    Q_OBJECT
public:
    explicit AmneziawgPeerWidget(const Amneziawg::Peer &peer, QWidget *parent = nullptr);
    ~AmneziawgPeerWidget() override;

    Amneziawg::Peer peer() const;
    QString validationError() const;
    bool isValid() const;

Q_SIGNALS:
    void changed();

private:
    class Private;
    Private *const d;
};

#endif // PLASMA_NM_AMNEZIAWG_PEER_WIDGET_H
