/*
    SPDX-FileCopyrightText: 2026 Pavel Kozlov <pkozlov.vrn@gmail.com>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "amneziawgauthwidget.h"
#include "amneziawgkeys.h"

#include "passwordfield.h"

#include <QFormLayout>
#include <QLabel>

#include <KLocalizedString>

using namespace Amneziawg;

class AmneziawgAuthWidget::Private
{
public:
    QFormLayout *layout = nullptr;
    QList<PasswordField *> fields;
};

AmneziawgAuthWidget::AmneziawgAuthWidget(const NetworkManager::VpnSetting::Ptr &setting, const QStringList &hints, QWidget *parent)
    : SettingWidget(setting, hints, parent)
    , d(new Private)
{
    d->layout = new QFormLayout(this);

    const NMStringMap data = setting->data();
    const NMStringMap secrets = setting->secrets();

    auto addField = [this](const QString &key, const QString &label, const QString &value) {
        auto *field = new PasswordField(this);
        field->setPasswordModeEnabled(true);
        field->setText(value);
        field->setProperty("nm_secrets_key", key);
        d->layout->addRow(label, field);
        d->fields.append(field);
    };

    const QString privateFlagsKey = QLatin1String(PrivateKey) + QStringLiteral("-flags");
    const NetworkManager::Setting::SecretFlags privateFlags = static_cast<NetworkManager::Setting::SecretFlags>(data.value(privateFlagsKey).toInt());
    const QString privateKey = secrets.value(QLatin1String(PrivateKey));
    if (!privateFlags.testFlag(NetworkManager::Setting::NotRequired) && (privateKey.isEmpty() || privateFlags.testFlag(NetworkManager::Setting::NotSaved))) {
        addField(QLatin1String(PrivateKey), i18n("Private key:"), privateKey);
    }

    for (int index = 0; index < 16; ++index) {
        if (data.value(peerKey(index, PeerPublicKey)).isEmpty()) {
            break;
        }
        const QString key = peerKey(index, PeerPresharedKey);
        const NetworkManager::Setting::SecretFlags flags =
            static_cast<NetworkManager::Setting::SecretFlags>(data.value(key + QStringLiteral("-flags")).toInt());
        const QString value = secrets.value(key);
        if (!flags.testFlag(NetworkManager::Setting::NotRequired) && (value.isEmpty() || flags.testFlag(NetworkManager::Setting::NotSaved))) {
            addField(key, i18n("Peer %1 preshared key:", index + 1), value);
        }
    }

    if (d->fields.isEmpty()) {
        auto *label = new QLabel(i18n("Enter the secrets required to activate this connection."), this);
        label->setWordWrap(true);
        d->layout->addRow(label);
    }

    KAcceleratorManager::manage(this);
}

AmneziawgAuthWidget::~AmneziawgAuthWidget()
{
    delete d;
}

QVariantMap AmneziawgAuthWidget::setting() const
{
    NMStringMap secrets;
    for (PasswordField *field : d->fields) {
        if (!field->text().isEmpty()) {
            secrets.insert(field->property("nm_secrets_key").toString(), field->text());
        }
    }

    QVariantMap result;
    result.insert(QStringLiteral("secrets"), QVariant::fromValue(secrets));
    return result;
}

#include "moc_amneziawgauthwidget.cpp"
