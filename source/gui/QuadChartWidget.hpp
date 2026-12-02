// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade
#pragma once

#include <QColor>
#include <QGridLayout>
#include <QPointF>
#include <QPushButton>
#include <QTabWidget>
#include <QVector>
#include <QWidget>
#include <vector>

#include "../core/MixDesignCalculator.hpp"

namespace ConcreteMix {

class IptUnifiedDiagramWidget;

/**
 * Widget leve em QPainter puro para renderizacao de graficos tecnicos de dosagem,
 * substituindo dependencias externas GPLv3 (Qt6::Charts) mantendo fidelidade visual e tema claro/escuro.
 */
class EngineeringPlotWidget : public QWidget {
    Q_OBJECT

public:
    struct CurveSeries {
        QString name;
        QVector<QPointF> points;
        QColor color;
        qreal width = 2.5;
        Qt::PenStyle penStyle = Qt::SolidLine;
    };

    struct ScatterSeries {
        QString name;
        QVector<QPointF> points;
        QColor color;
        qreal markerRadius = 5.0;
    };

    explicit EngineeringPlotWidget(QWidget *parent = nullptr);

    void clearData();
    void setTheme(bool isDark);
    void setTitles(const QString &title, const QString &xTitle, const QString &yTitle);
    void setAxesRanges(double xMin, double xMax, int xTicks, int xMinor, int xDecimals,
                       double yMin, double yMax, int yTicks, int yMinor, int yDecimals);
    void addCurve(const CurveSeries &series);
    void addScatter(const ScatterSeries &series);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    bool m_isDark = false;
    QString m_title;
    QString m_xTitle;
    QString m_yTitle;
    double m_xMin = 0.0;
    double m_xMax = 1.0;
    int m_xTicks = 6;
    int m_xMinor = 4;
    int m_xDecimals = 2;
    double m_yMin = 0.0;
    double m_yMax = 1.0;
    int m_yTicks = 6;
    int m_yMinor = 4;
    int m_yDecimals = 1;
    QVector<CurveSeries> m_curves;
    QVector<ScatterSeries> m_scatters;
};

class QuadChartWidget : public QWidget {
    Q_OBJECT

public:
    explicit QuadChartWidget(QWidget *parent = nullptr);

    // Atualiza os gráficos com base nos resultados do cálculo
    void updateCharts(const MixDesignResult& result, const std::vector<ExperimentalMixRecord>& experimentalMixes);

    // Atualiza o tema dos gráficos (modo claro ou escuro)
    void updateTheme(bool isDark);

    // Salva imagem de todos os gráficos
    void exportChartImage(const QString& filePath);

    void retranslateUi();

protected:
    void changeEvent(QEvent *event) override;

private:
    void setupUI();
    void populateAbrams(EngineeringPlotWidget *plot, const MixDesignResult& result, const std::vector<ExperimentalMixRecord>& experimentalMixes);
    void populateLyse(EngineeringPlotWidget *plot, const MixDesignResult& result, const std::vector<ExperimentalMixRecord>& experimentalMixes);
    void populateMolinari(EngineeringPlotWidget *plot, const MixDesignResult& result, const std::vector<ExperimentalMixRecord>& experimentalMixes);
    void populateCost(EngineeringPlotWidget *plot, const MixDesignResult& result, const std::vector<ExperimentalMixRecord>& experimentalMixes);

    QPushButton *m_btnExport = nullptr;
    QTabWidget *m_viewTabs = nullptr;

    // 4 Gráficos do Diagrama 2x2
    EngineeringPlotWidget *m_viewAbrams = nullptr;
    EngineeringPlotWidget *m_viewLyse = nullptr;
    EngineeringPlotWidget *m_viewMolinari = nullptr;
    EngineeringPlotWidget *m_viewCost = nullptr;

    // 4 Gráficos individuais ampliados para abas de zoom
    EngineeringPlotWidget *m_viewAbramsZoom = nullptr;
    EngineeringPlotWidget *m_viewLyseZoom = nullptr;
    EngineeringPlotWidget *m_viewMolinariZoom = nullptr;
    EngineeringPlotWidget *m_viewCostZoom = nullptr;

    bool m_isDark = false;
    bool m_hasData = false;
    MixDesignResult m_lastResult;
    std::vector<ExperimentalMixRecord> m_lastMixes;

    // Visão combinada de 4 quadrantes
    QWidget *m_quadWidget = nullptr;
    QWidget *m_tabZoomWidgets[4] = {nullptr, nullptr, nullptr, nullptr};

    // 5º Gráfico: Composição unificada dos eixos cruzados Abrams / Lyse / Molinari (IPT)
    IptUnifiedDiagramWidget *m_iptUnifiedDiagram = nullptr;
};

} // namespace ConcreteMix
