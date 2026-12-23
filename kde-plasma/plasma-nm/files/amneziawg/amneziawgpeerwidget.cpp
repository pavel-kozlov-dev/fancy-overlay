/*
    SPDX-FileCopyrightText: 2026 Pavel Kozlov <pkozlov.vrn@gmail.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "amneziawgpeerwidget.h"
#include "amneziawgutils.h"

#include "passwordfield.h"

#include <QCheckBox>
#include <QFormLayout>
#include <QLineEdit>

#include <KLocalizedString>

class AmneziawgPeerWidget::Private
{
public:
    QLineEdit *publicKeyEdit = nullptr;
    PasswordField *presharedKeyEdit = nullptr;
    QLineEdit *endpointEdit = nullptr;
    QLineEdit *allowedIpsEdit = nullptr;
    QLineEdit *keepAliveEdit = nullptr;
    QCheckBox *advancedSecurityCheck = nullptr;
};

AmneziawgPeerWidget::AmneziawgPeerWidget(const Amneziawg::Peer &peer, QWidget *parent)
    : QWidget(parent)
    , d(new Private)
{
    auto layout = new QFormLayout(this);

    d->publicKeyEdit = new QLineEdit(this);
    d->publicKeyEdit->setPlaceholderText(i18n("Base64 public key"));
    d->publicKeyEdit->setToolTip(i18n("Required. Base64-encoded public key of the peer."));
    layout->addRow(i18n("Public key:"), d->publicKeyEdit);

    d->presharedKeyEdit = new PasswordField(this);
    d->presharedKeyEdit->setPasswordModeEnabled(true);
    d->presharedKeyEdit->setPasswordOptionsEnabled(true);
    d->presharedKeyEdit->setPasswordNotRequiredEnabled(true);
    d->presharedKeyEdit->setPasswordNotSavedEnabled(false);
    d->presharedKeyEdit->setToolTip(i18n("Optional. Base64 preshared key for additional post-quantum resistance."));
    layout->addRow(i18n("Preshared key:"), d->presharedKeyEdit);

    d->endpointEdit = new QLineEdit(this);
    d->endpointEdit->setPlaceholderText(QStringLiteral("vpn.example.com:51820"));
    d->endpointEdit->setToolTip(i18n("Required. Endpoint address and port, for example host:port or [IPv6]:port."));
    layout->addRow(i18n("Endpoint:"), d->endpointEdit);

    d->allowedIpsEdit = new QLineEdit(this);
    d->allowedIpsEdit->setPlaceholderText(QStringLiteral("0.0.0.0/0, ::/0"));
    d->allowedIpsEdit->setToolTip(i18n("Required. Comma-separated list of CIDR networks routed through this peer."));
    layout->addRow(i18n("Allowed IPs:"), d->allowedIpsEdit);

    d->keepAliveEdit = new QLineEdit(this);
    d->keepAliveEdit->setPlaceholderText(QStringLiteral("25"));
    d->keepAliveEdit->setToolTip(i18n("Optional. Persistent keepalive interval or range in seconds (0-65535)."));
    layout->addRow(i18n("Persistent keepalive:"), d->keepAliveEdit);

    d->advancedSecurityCheck = new QCheckBox(this);
    d->advancedSecurityCheck->setToolTip(i18n("Enable when the peer uses an advanced security (CPS) configuration."));
    layout->addRow(i18n("Advanced security:"), d->advancedSecurityCheck);

    d->publicKeyEdit->setText(peer.publicKey);
    d->endpointEdit->setText(peer.endpoint);
    d->allowedIpsEdit->setText(peer.allowedIps);
    d->keepAliveEdit->setText(peer.keepAlive);
    d->advancedSecurityCheck->setChecked(peer.advancedSecurity);

    if (peer.presharedKey.trimmed().isEmpty()) {
        d->presharedKeyEdit->setPasswordOption(PasswordField::NotRequired);
    } else {
        PasswordField::PasswordOption option = Amneziawg::flagsToPasswordOption(peer.presharedKeyFlags);
        if (option == PasswordField::NotRequired) {
            option = PasswordField::StoreForAllUsers;
        }
        d->presharedKeyEdit->setPasswordOption(option);
        d->presharedKeyEdit->setText(peer.presharedKey);
    }

    connect(d->publicKeyEdit, &QLineEdit::textChanged, this, &AmneziawgPeerWidget::changed);
    connect(d->presharedKeyEdit, &PasswordField::textChanged, this, &AmneziawgPeerWidget::changed);
    connect(d->presharedKeyEdit, &PasswordField::passwordOptionChanged, this, &AmneziawgPeerWidget::changed);
    connect(d->endpointEdit, &QLineEdit::textChanged, this, &AmneziawgPeerWidget::changed);
    connect(d->allowedIpsEdit, &QLineEdit::textChanged, this, &AmneziawgPeerWidget::changed);
    connect(d->keepAliveEdit, &QLineEdit::textChanged, this, &AmneziawgPeerWidget::changed);
    connect(d->advancedSecurityCheck, &QCheckBox::toggled, this, &AmneziawgPeerWidget::changed);
}

AmneziawgPeerWidget::~AmneziawgPeerWidget()
{
    delete d;
}

Amneziawg::Peer AmneziawgPeerWidget::peer() const
{
    Amneziawg::Peer peer;
    peer.publicKey = d->publicKeyEdit->text().trimmed();
    peer.presharedKey = d->presharedKeyEdit->text().trimmed();
    peer.presharedKeyFlags =
        peer.presharedKey.isEmpty() ? NetworkManager::Setting::NotRequired : Amneziawg::passwordOptionToFlags(d->presharedKeyEdit->passwordOption());
    peer.endpoint = d->endpointEdit->text().trimmed();
    peer.allowedIps = d->allowedIpsEdit->text().trimmed();
    peer.keepAlive = d->keepAliveEdit->text().trimmed();
    peer.advancedSecurity = d->advancedSecurityCheck->isChecked();
    return peer;
}

QString AmneziawgPeerWidget::validationError() const
{
    return Amneziawg::validatePeer(peer());
}

bool AmneziawgPeerWidget::isValid() const
{
    return validationError().isEmpty();
}

#include "moc_amneziawgpeerwidget.cpp"
