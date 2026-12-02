// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade
#pragma once

#include <QDialog>

class QCheckBox;
class QEvent;
class QLabel;
class QPushButton;
class QTextBrowser;

namespace ConcreteMix::Gui {

class EngineeringDisclaimerDialog : public QDialog {
    Q_OBJECT

public:
    explicit EngineeringDisclaimerDialog(QWidget* parent = nullptr);

    static bool ensureAcceptedForInteractiveRun();

protected:
    void changeEvent(QEvent* event) override;

private:
    void setupUi();
    void applyTheme();
    void retranslateUi();

    QLabel* m_titleLabel = nullptr;
    QLabel* m_subtitleLabel = nullptr;
    QTextBrowser* m_bodyBrowser = nullptr;
    QCheckBox* m_acceptCheckBox = nullptr;
    QPushButton* m_exitButton = nullptr;
    QPushButton* m_continueButton = nullptr;
};

} // namespace ConcreteMix::Gui
