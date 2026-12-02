// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade
#include "EngineeringDisclaimerDialog.hpp"
#include "../language/GerenciadorTraducao.hpp"

#include <QCheckBox>
#include <QCoreApplication>
#include <QDateTime>
#include <QEvent>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QPushButton>
#include <QSettings>
#include <QStyleHints>
#include <QTextBrowser>
#include <QVBoxLayout>

namespace ConcreteMix::Gui {

namespace {
inline constexpr const char* kDisclaimerVersionFallback = "2026.11.22.0";
} // namespace

EngineeringDisclaimerDialog::EngineeringDisclaimerDialog(QWidget* parent)
    : QDialog(parent)
{
    setupUi();
    applyTheme();
    retranslateUi();
    resize(720, 520);
}

void EngineeringDisclaimerDialog::setupUi() {
    setModal(true);
    setWindowModality(Qt::ApplicationModal);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(18, 18, 18, 18);
    mainLayout->setSpacing(12);

    m_titleLabel = new QLabel(this);
    QFont titleFont = m_titleLabel->font();
    titleFont.setPointSize(13);
    titleFont.setBold(true);
    m_titleLabel->setFont(titleFont);
    m_titleLabel->setWordWrap(true);

    m_subtitleLabel = new QLabel(this);
    m_subtitleLabel->setWordWrap(true);

    mainLayout->addWidget(m_titleLabel);
    mainLayout->addWidget(m_subtitleLabel);

    m_bodyBrowser = new QTextBrowser(this);
    m_bodyBrowser->setReadOnly(true);
    m_bodyBrowser->setOpenExternalLinks(false);
    mainLayout->addWidget(m_bodyBrowser, 1);

    m_acceptCheckBox = new QCheckBox(this);
    QFont checkFont = m_acceptCheckBox->font();
    checkFont.setBold(true);
    m_acceptCheckBox->setFont(checkFont);
    mainLayout->addWidget(m_acceptCheckBox);

    auto* btnRow = new QHBoxLayout();
    btnRow->addStretch(1);
    m_exitButton = new QPushButton(this);
    m_exitButton->setMinimumWidth(110);
    m_continueButton = new QPushButton(this);
    m_continueButton->setMinimumWidth(150);
    m_continueButton->setEnabled(false);
    m_continueButton->setDefault(true);

    btnRow->addWidget(m_exitButton);
    btnRow->addWidget(m_continueButton);
    mainLayout->addLayout(btnRow);

    connect(m_acceptCheckBox, &QCheckBox::toggled, m_continueButton, &QPushButton::setEnabled);
    connect(m_exitButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_continueButton, &QPushButton::clicked, this, &QDialog::accept);
}

void EngineeringDisclaimerDialog::applyTheme() {
    const bool isDark = QGuiApplication::styleHints() &&
                        (QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark);
    if (isDark) {
        setStyleSheet(QStringLiteral(
            "QDialog { background-color: #1c1f26; color: #e8eaed; font-family: 'Segoe UI', sans-serif; }"
            "QLabel { color: #e8eaed; }"
            "QCheckBox { color: #f8fafc; spacing: 8px; }"
            "QTextBrowser { background-color: #14171d; color: #dfe3ea; border: 1px solid #353b48; border-radius: 6px; padding: 12px; font-size: 9.5pt; }"
            "QPushButton { background-color: #2b3342; color: #e8eaed; border: 1px solid #3f4a5e; border-radius: 4px; padding: 7px 14px; font-weight: 600; }"
            "QPushButton:hover:enabled { background-color: #364155; }"
            "QPushButton:disabled { color: #64748b; background-color: #1c212b; }"
        ));
    } else {
        setStyleSheet(QStringLiteral(
            "QDialog { background-color: #f4f6f9; color: #0f172a; font-family: 'Segoe UI', sans-serif; }"
            "QLabel { color: #1e293b; }"
            "QCheckBox { color: #0f172a; spacing: 8px; }"
            "QTextBrowser { background-color: #ffffff; color: #1e293b; border: 1px solid #cbd5e1; border-radius: 6px; padding: 12px; font-size: 9.5pt; }"
            "QPushButton { background-color: #ffffff; color: #0f172a; border: 1px solid #cbd5e1; border-radius: 4px; padding: 7px 14px; font-weight: 600; }"
            "QPushButton:hover:enabled { background-color: #e2e8f0; }"
            "QPushButton:disabled { color: #94a3b8; background-color: #f1f5f9; }"
        ));
    }
}

void EngineeringDisclaimerDialog::retranslateUi() {
    setWindowTitle(tr("Aviso Técnico e Limitação de Responsabilidade — Concrete Mix Designer"));
    m_titleLabel->setText(tr("AVISO IMPORTANTE: FERRAMENTA AUXILIAR DE DOSAGEM E ESTUDO"));
    m_subtitleLabel->setText(tr("Leia atentamente as limitações técnicas e jurídicas antes de utilizar o aplicativo:"));

    const QString html = QStringLiteral(
        "<div style='line-height:1.45;'>"
        "<p><b>%1</b></p>"
        "<ul>"
        "<li>%2</li>"
        "<li>%3</li>"
        "<li>%4</li>"
        "<li>%5</li>"
        "<li>%6</li>"
        "<li>%7</li>"
        "</ul>"
        "<p style='margin-top:10px;'>%8</p>"
        "</div>")
        .arg(
            tr("Condições essenciais de utilização gratuita do Concrete Mix Designer (fornecido \"NO ESTADO EM QUE SE ENCONTRA\" / \"AS IS\"):").toHtmlEscaped(),
            tr("Não substitui engenheiros civis, tecnologistas ou outros profissionais legalmente habilitados e credenciados (CREA/CAU/PE/CEng).").toHtmlEscaped(),
            tr("Não deve ser considerado ferramenta profissional plenamente validada, infalível ou adequada por si só para fundamentar dosagens ou decisões técnicas em obra.").toHtmlEscaped(),
            tr("Destina-se prioritariamente a estudos acadêmicos, experimentações, testes, verificações preliminares e comparações pelo Método IPT/EPUSP.").toHtmlEscaped(),
            tr("Nunca deve ser utilizado como única ferramenta de cálculo ou validação em traços destinados a centrais dosadoras, estruturas ou obras reais sem ensaios físicos de laboratório.").toHtmlEscaped(),
            tr("Pode conter erros de codificação, inconsistências matemáticas/químicas, limitações de modelagem, instabilidades e resultados incorretos.").toHtmlEscaped(),
            tr("Exige obrigatoriamente conferência independente (manual, ferramentas consolidadas e ensaios de resistência em laboratório conforme ABNT NBR 5738 e NBR 5739).").toHtmlEscaped(),
            tr("Ao prosseguir, você reconhece essas limitações, assume integralmente a responsabilidade pela conferência independente e pelos ensaios laboratoriais, e declara ciência de que o software é gratuito e sem garantias (consulte Licença, CLC e Avisos em Ajuda > Sobre).").toHtmlEscaped()
        );
    m_bodyBrowser->setHtml(html);

    m_acceptCheckBox->setText(tr("Li, compreendi e aceito que esta é uma ferramenta auxiliar que exige conferência independente e ensaios de laboratório."));
    m_exitButton->setText(tr("Sair"));
    m_continueButton->setText(tr("Aceitar e Continuar"));
}

void EngineeringDisclaimerDialog::changeEvent(QEvent* event) {
    QDialog::changeEvent(event);
    if (event && event->type() == QEvent::LanguageChange) {
        retranslateUi();
    }
}

bool EngineeringDisclaimerDialog::ensureAcceptedForInteractiveRun() {
    if (qgetenv("QT_QPA_PLATFORM").compare("offscreen", Qt::CaseInsensitive) == 0 ||
        qEnvironmentVariableIntValue("CONCRETE_MIX_SKIP_DISCLAIMER") == 1) {
        return true;
    }

    const QString appVer = QCoreApplication::applicationVersion().isEmpty()
        ? QString::fromLatin1(kDisclaimerVersionFallback)
        : QCoreApplication::applicationVersion();

    QSettings settings(QStringLiteral("AppsCpp"), QStringLiteral("ConcreteMixDesign"));
    if (settings.value(QStringLiteral("legal/disclaimerAccepted"), false).toBool() &&
        settings.value(QStringLiteral("legal/disclaimerAcceptedVersion")).toString() == appVer) {
        return true;
    }

    EngineeringDisclaimerDialog dlg;
    if (dlg.exec() != QDialog::Accepted) {
        return false;
    }

    settings.setValue(QStringLiteral("legal/disclaimerAccepted"), true);
    settings.setValue(QStringLiteral("legal/disclaimerAcceptedVersion"), appVer);
    settings.setValue(QStringLiteral("legal/acceptedAtUtc"), QDateTime::currentDateTimeUtc().toString(Qt::ISODate));
    settings.sync();
    return true;
}

} // namespace ConcreteMix::Gui
