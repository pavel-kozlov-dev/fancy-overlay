/*
    SPDX-FileCopyrightText: 2026 Pavel Kozlov <pkozlov.vrn@gmail.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#ifndef PLASMA_NM_AMNEZIAWG_PEERS_DIALOG_H
#define PLASMA_NM_AMNEZIAWG_PEERS_DIALOG_H

#include "amneziawgkeys.h"

#include <QDialog>
#include <QList>

class QDialogButtonBox;
class QLabel;
class QPushButton;
class QTabWidget;

class AmneziawgPeersDialog : public QDialog
{
    Q_OBJECT
public:
    explicit AmneziawgPeersDialog(const QList<Amneziawg::Peer> &peers, QWidget *parent = nullptr);
    ~AmneziawgPeersDialog() override;

    QList<Amneziawg::Peer> peers() const;

private Q_SLOTS:
    void addPeer();
    void removePeer();
    void updateState();

private:
    void addPeerTab(const Amneziawg::Peer &peer);
    void retitleTabs();

    QTabWidget *m_tabWidget = nullptr;
    QPushButton *m_addButton = nullptr;
    QPushButton *m_removeButton = nullptr;
    QLabel *m_errorLabel = nullptr;
    QDialogButtonBox *m_buttonBox = nullptr;
};

#endif // PLASMA_NM_AMNEZIAWG_PEERS_DIALOG_H
