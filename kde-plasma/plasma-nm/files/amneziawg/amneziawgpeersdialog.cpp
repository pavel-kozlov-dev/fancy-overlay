/*
    SPDX-FileCopyrightText: 2026 Pavel Kozlov <pkozlov.vrn@gmail.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "amneziawgpeersdialog.h"
#include "amneziawgpeerwidget.h"

#include <QDialogButtonBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTabWidget>
#include <QVBoxLayout>

#include <KLocalizedString>

AmneziawgPeersDialog::AmneziawgPeersDialog(const QList<Amneziawg::Peer> &peers, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(i18n("AmneziaWG Peers"));
    resize(520, 420);

    auto mainLayout = new QVBoxLayout(this);

    m_tabWidget = new QTabWidget(this);
    mainLayout->addWidget(m_tabWidget);

    auto buttonLayout = new QHBoxLayout;
    m_addButton = new QPushButton(i18n("Add Peer"), this);
    m_removeButton = new QPushButton(i18n("Remove Peer"), this);
    buttonLayout->addWidget(m_addButton);
    buttonLayout->addWidget(m_removeButton);
    buttonLayout->addStretch();
    mainLayout->addLayout(buttonLayout);

    m_errorLabel = new QLabel(this);
    m_errorLabel->setWordWrap(true);
    m_errorLabel->setVisible(false);
    mainLayout->addWidget(m_errorLabel);

    m_buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    mainLayout->addWidget(m_buttonBox);

    connect(m_addButton, &QPushButton::clicked, this, &AmneziawgPeersDialog::addPeer);
    connect(m_removeButton, &QPushButton::clicked, this, &AmneziawgPeersDialog::removePeer);
    connect(m_tabWidget, &QTabWidget::currentChanged, this, &AmneziawgPeersDialog::updateState);
    connect(m_buttonBox, &QDialogButtonBox::accepted, this, [this]() {
        if (m_tabWidget->count() > 0 && m_errorLabel->isHidden()) {
            accept();
        }
    });
    connect(m_buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    if (peers.isEmpty()) {
        addPeerTab(Amneziawg::Peer());
    } else {
        for (const Amneziawg::Peer &peer : peers) {
            addPeerTab(peer);
        }
    }

    updateState();
}

AmneziawgPeersDialog::~AmneziawgPeersDialog() = default;

QList<Amneziawg::Peer> AmneziawgPeersDialog::peers() const
{
    QList<Amneziawg::Peer> result;
    for (int i = 0; i < m_tabWidget->count(); ++i) {
        if (auto widget = qobject_cast<AmneziawgPeerWidget *>(m_tabWidget->widget(i))) {
            result.append(widget->peer());
        }
    }
    return result;
}

void AmneziawgPeersDialog::addPeer()
{
    addPeerTab(Amneziawg::Peer());
    m_tabWidget->setCurrentIndex(m_tabWidget->count() - 1);
    updateState();
}

void AmneziawgPeersDialog::removePeer()
{
    const int index = m_tabWidget->currentIndex();
    if (index < 0) {
        return;
    }

    QWidget *widget = m_tabWidget->widget(index);
    m_tabWidget->removeTab(index);
    if (widget) {
        widget->deleteLater();
    }

    retitleTabs();
    updateState();
}

void AmneziawgPeersDialog::addPeerTab(const Amneziawg::Peer &peer)
{
    auto *widget = new AmneziawgPeerWidget(peer, this);
    connect(widget, &AmneziawgPeerWidget::changed, this, &AmneziawgPeersDialog::updateState);
    m_tabWidget->addTab(widget, i18n("Peer %1", m_tabWidget->count() + 1));
}

void AmneziawgPeersDialog::retitleTabs()
{
    for (int i = 0; i < m_tabWidget->count(); ++i) {
        m_tabWidget->setTabText(i, i18n("Peer %1", i + 1));
    }
}

void AmneziawgPeersDialog::updateState()
{
    QString error;
    for (int i = 0; i < m_tabWidget->count(); ++i) {
        if (auto widget = qobject_cast<AmneziawgPeerWidget *>(m_tabWidget->widget(i))) {
            const QString peerError = widget->validationError();
            if (!peerError.isEmpty()) {
                error = i18n("Peer %1: %2", i + 1, peerError);
                break;
            }
        }
    }

    const bool valid = m_tabWidget->count() > 0 && error.isEmpty();
    m_errorLabel->setText(error);
    m_errorLabel->setVisible(!error.isEmpty());
    m_removeButton->setEnabled(m_tabWidget->count() > 1);
    if (auto *okButton = m_buttonBox->button(QDialogButtonBox::Ok)) {
        okButton->setEnabled(valid);
    }
}

#include "moc_amneziawgpeersdialog.cpp"
