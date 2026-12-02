// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade
#include "QuadChartWidget.hpp"
#include "IptUnifiedDiagramWidget.hpp"
#include "../language/GerenciadorTraducao.hpp"

#include <QEvent>
#include <QFileDialog>
#include <QFontMetrics>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QPageLayout>
#include <QPageSize>
#include <QPainter>
#include <QPainterPath>
#include <QPdfWriter>
#include <QPen>
#include <QPixmap>
#include <QVBoxLayout>
#include <algorithm>
#include <cmath>

namespace ConcreteMix {

namespace {
QString formatAxisNumber(double val, int decimals) {
    if (std::abs(val) < 1e-9) {
        val = 0.0;
    }
    return QString::number(val, 'f', decimals);
}
} // namespace

EngineeringPlotWidget::EngineeringPlotWidget(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(280, 210);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setAttribute(Qt::WA_OpaquePaintEvent, true);
}

void EngineeringPlotWidget::clearData() {
    m_curves.clear();
    m_scatters.clear();
    update();
}

void EngineeringPlotWidget::setTheme(bool isDark) {
    if (m_isDark != isDark) {
        m_isDark = isDark;
        update();
    }
}

void EngineeringPlotWidget::setTitles(const QString &title, const QString &xTitle, const QString &yTitle) {
    m_title = title;
    m_xTitle = xTitle;
    m_yTitle = yTitle;
    update();
}

void EngineeringPlotWidget::setAxesRanges(double xMin, double xMax, int xTicks, int xMinor, int xDecimals,
                                          double yMin, double yMax, int yTicks, int yMinor, int yDecimals) {
    m_xMin = xMin;
    m_xMax = (xMax > xMin) ? xMax : (xMin + 1.0);
    m_xTicks = std::max(2, xTicks);
    m_xMinor = std::max(0, xMinor);
    m_xDecimals = std::max(0, xDecimals);
    m_yMin = yMin;
    m_yMax = (yMax > yMin) ? yMax : (yMin + 1.0);
    m_yTicks = std::max(2, yTicks);
    m_yMinor = std::max(0, yMinor);
    m_yDecimals = std::max(0, yDecimals);
    update();
}

void EngineeringPlotWidget::addCurve(const CurveSeries &series) {
    m_curves.push_back(series);
    update();
}

void EngineeringPlotWidget::addScatter(const ScatterSeries &series) {
    m_scatters.push_back(series);
    update();
}

void EngineeringPlotWidget::paintEvent(QPaintEvent * /*event*/) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::TextAntialiasing, true);

    const QColor bgColor = m_isDark ? QColor(32, 33, 36) : Qt::white;
    const QColor fgColor = m_isDark ? QColor(232, 234, 237) : QColor(32, 33, 36);
    const QColor subColor = m_isDark ? QColor(189, 193, 198) : QColor(95, 99, 104);
    const QColor borderColor = m_isDark ? QColor(95, 99, 104) : QColor(189, 193, 198);
    const QColor majorGridColor = m_isDark ? QColor(58, 62, 68) : QColor(224, 228, 232);
    const QColor minorGridColor = m_isDark ? QColor(44, 47, 52) : QColor(242, 244, 247);

    painter.fillRect(rect(), bgColor);

    const int W = width();
    const int H = height();
    if (W < 80 || H < 80) {
        return;
    }

    QFont titleFont(QStringLiteral("Segoe UI"), 10, QFont::Bold);
    QFont axisTitleFont(QStringLiteral("Segoe UI"), 8, QFont::DemiBold);
    QFont tickFont(QStringLiteral("Segoe UI"), 8);
    QFont legendFont(QStringLiteral("Segoe UI"), 8);

    // Pre-calculate legend height (1 or 2 compact bottom rows)
    struct LegendEntry {
        QString label;
        QColor color;
        bool isScatter = false;
        Qt::PenStyle penStyle = Qt::SolidLine;
    };
    QVector<LegendEntry> legends;
    for (const auto &c : m_curves) {
        if (!c.name.isEmpty()) {
            legends.push_back({c.name, c.color, false, c.penStyle});
        }
    }
    for (const auto &s : m_scatters) {
        if (!s.name.isEmpty()) {
            legends.push_back({s.name, s.color, true, Qt::SolidLine});
        }
    }

    QFontMetrics legendFm(legendFont);
    int legendRows = 1;
    if (!legends.isEmpty()) {
        int curX = 16;
        const int maxRowW = std::max(120, W - 24);
        for (const auto &item : legends) {
            const int itemW = 20 + legendFm.horizontalAdvance(item.label) + 14;
            if (curX > 16 && curX + itemW > maxRowW) {
                ++legendRows;
                curX = 16;
            }
            curX += itemW;
        }
    } else {
        legendRows = 0;
    }

    const int marginLeft = 64;
    const int marginRight = 22;
    const int marginTop = 34;
    const int legendH = legendRows * 18;
    const int marginBottom = 42 + legendH + (legendRows > 0 ? 6 : 0);

    const QRectF plotRect(marginLeft, marginTop,
                          std::max(40, W - marginLeft - marginRight),
                          std::max(40, H - marginTop - marginBottom));

    // Title
    painter.setFont(titleFont);
    painter.setPen(fgColor);
    painter.drawText(QRectF(8, 6, W - 16, 24), Qt::AlignCenter | Qt::TextSingleLine, m_title);

    auto mapX = [&](double x) -> qreal {
        return plotRect.left() + ((x - m_xMin) / (m_xMax - m_xMin)) * plotRect.width();
    };
    auto mapY = [&](double y) -> qreal {
        return plotRect.bottom() - ((y - m_yMin) / (m_yMax - m_yMin)) * plotRect.height();
    };

    // Minor Grid
    if (m_xMinor > 0 && m_xTicks >= 2) {
        painter.setPen(QPen(minorGridColor, 1.0, Qt::DotLine));
        const int totalSubX = (m_xTicks - 1) * (m_xMinor + 1);
        for (int i = 1; i < totalSubX; ++i) {
            if (i % (m_xMinor + 1) == 0) continue;
            const double x = m_xMin + (m_xMax - m_xMin) * (static_cast<double>(i) / totalSubX);
            const qreal px = mapX(x);
            painter.drawLine(QPointF(px, plotRect.top()), QPointF(px, plotRect.bottom()));
        }
    }
    if (m_yMinor > 0 && m_yTicks >= 2) {
        painter.setPen(QPen(minorGridColor, 1.0, Qt::DotLine));
        const int totalSubY = (m_yTicks - 1) * (m_yMinor + 1);
        for (int i = 1; i < totalSubY; ++i) {
            if (i % (m_yMinor + 1) == 0) continue;
            const double y = m_yMin + (m_yMax - m_yMin) * (static_cast<double>(i) / totalSubY);
            const qreal py = mapY(y);
            painter.drawLine(QPointF(plotRect.left(), py), QPointF(plotRect.right(), py));
        }
    }

    // Major Grid + Axis Tick Labels
    painter.setFont(tickFont);
    for (int i = 0; i < m_xTicks; ++i) {
        const double frac = static_cast<double>(i) / (m_xTicks - 1);
        const double xVal = m_xMin + (m_xMax - m_xMin) * frac;
        const qreal px = mapX(xVal);
        painter.setPen(QPen(majorGridColor, 1.0, Qt::SolidLine));
        painter.drawLine(QPointF(px, plotRect.top()), QPointF(px, plotRect.bottom()));

        painter.setPen(subColor);
        const QString lbl = formatAxisNumber(xVal, m_xDecimals);
        painter.drawText(QRectF(px - 32, plotRect.bottom() + 4, 64, 16), Qt::AlignCenter, lbl);
    }

    for (int i = 0; i < m_yTicks; ++i) {
        const double frac = static_cast<double>(i) / (m_yTicks - 1);
        const double yVal = m_yMin + (m_yMax - m_yMin) * frac;
        const qreal py = mapY(yVal);
        painter.setPen(QPen(majorGridColor, 1.0, Qt::SolidLine));
        painter.drawLine(QPointF(plotRect.left(), py), QPointF(plotRect.right(), py));

        painter.setPen(subColor);
        const QString lbl = formatAxisNumber(yVal, m_yDecimals);
        painter.drawText(QRectF(4, py - 9, marginLeft - 10, 18), Qt::AlignRight | Qt::AlignVCenter, lbl);
    }

    // Axis Frame
    painter.setPen(QPen(borderColor, 1.2));
    painter.drawRect(plotRect);

    // Curves and Scatter clipped to Plot Area
    painter.save();
    painter.setClipRect(plotRect.adjusted(-1.0, -1.0, 1.0, 1.0));

    for (const auto &curve : m_curves) {
        if (curve.points.size() < 2) continue;
        QPainterPath path;
        bool started = false;
        for (const QPointF &pt : curve.points) {
            if (!std::isfinite(pt.x()) || !std::isfinite(pt.y())) continue;
            const QPointF mapped(mapX(pt.x()), mapY(pt.y()));
            if (!started) {
                path.moveTo(mapped);
                started = true;
            } else {
                path.lineTo(mapped);
            }
        }
        if (started) {
            QPen p(curve.color, curve.width, curve.penStyle, Qt::RoundCap, Qt::RoundJoin);
            painter.setPen(p);
            painter.setBrush(Qt::NoBrush);
            painter.drawPath(path);
        }
    }

    for (const auto &scatter : m_scatters) {
        painter.setPen(QPen(bgColor, 1.5));
        painter.setBrush(scatter.color);
        for (const QPointF &pt : scatter.points) {
            if (!std::isfinite(pt.x()) || !std::isfinite(pt.y())) continue;
            painter.drawEllipse(QPointF(mapX(pt.x()), mapY(pt.y())), scatter.markerRadius, scatter.markerRadius);
        }
    }

    painter.restore();

    // Axis Titles
    painter.setFont(axisTitleFont);
    painter.setPen(fgColor);
    painter.drawText(QRectF(plotRect.left(), plotRect.bottom() + 21, plotRect.width(), 18),
                     Qt::AlignCenter | Qt::TextSingleLine, m_xTitle);

    painter.save();
    painter.translate(15, plotRect.center().y());
    painter.rotate(-90.0);
    painter.drawText(QRectF(-plotRect.height() / 2.0, -12, plotRect.height(), 24),
                     Qt::AlignCenter | Qt::TextSingleLine, m_yTitle);
    painter.restore();

    // Legend Row(s)
    if (!legends.isEmpty()) {
        painter.setFont(legendFont);
        int curX = 16;
        qreal curY = plotRect.bottom() + 44;
        const int maxRowW = std::max(120, W - 24);
        for (const auto &item : legends) {
            const int textW = legendFm.horizontalAdvance(item.label);
            const int itemW = 20 + textW + 14;
            if (curX > 16 && curX + itemW > maxRowW) {
                curX = 16;
                curY += 18;
            }
            if (item.isScatter) {
                painter.setPen(QPen(fgColor, 1.0));
                painter.setBrush(item.color);
                painter.drawEllipse(QPointF(curX + 7, curY + 7), 4.0, 4.0);
            } else {
                painter.setPen(QPen(item.color, 2.2, item.penStyle));
                painter.drawLine(QPointF(curX + 1, curY + 7), QPointF(curX + 15, curY + 7));
            }
            painter.setPen(subColor);
            painter.drawText(QRectF(curX + 19, curY, textW + 4, 15), Qt::AlignLeft | Qt::AlignVCenter, item.label);
            curX += itemW;
        }
    }
}

QuadChartWidget::QuadChartWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

void QuadChartWidget::setupUI() {
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(4, 4, 4, 4);
    mainLayout->setSpacing(6);

    // Barra de ferramentas superior dos gráficos
    auto toolbarLayout = new QHBoxLayout();
    m_btnExport = new QPushButton(tr("📷 Exportar Imagem dos Gráficos..."), this);
    connect(m_btnExport, &QPushButton::clicked, this, [this]() {
        QString file = QFileDialog::getSaveFileName(this, tr("Salvar Gráfico"), "Diagrama_Dosagem_IPT.png", tr("Imagens PNG (*.png);;PDF (*.pdf)"));
        if (!file.isEmpty()) {
            exportChartImage(file);
        }
    });

    toolbarLayout->addStretch();
    toolbarLayout->addWidget(m_btnExport);
    mainLayout->addLayout(toolbarLayout);

    m_viewTabs = new QTabWidget(this);
    m_viewTabs->setDocumentMode(true);

    m_viewAbrams = new EngineeringPlotWidget(this);
    m_viewLyse = new EngineeringPlotWidget(this);
    m_viewMolinari = new EngineeringPlotWidget(this);
    m_viewCost = new EngineeringPlotWidget(this);

    m_quadWidget = new QWidget(this);
    auto grid = new QGridLayout(m_quadWidget);
    grid->setContentsMargins(4, 4, 4, 4);
    grid->setSpacing(6);

    // [ Quadrante 1: Abrams (fcj x a/c) ] [ Quadrante 2: Lyse (m x a/c) ]
    // [ Quadrante 4: Custo/Consumo x m  ] [ Quadrante 3: Molinari (m x C) ]
    grid->addWidget(m_viewAbrams, 0, 0);
    grid->addWidget(m_viewLyse, 0, 1);
    grid->addWidget(m_viewCost, 1, 0);
    grid->addWidget(m_viewMolinari, 1, 1);

    m_viewTabs->addTab(m_quadWidget, tr("📊 Diagrama Completo de 4 Quadrantes (IPT)"));

    m_viewAbramsZoom = new EngineeringPlotWidget(this);
    auto w1 = new QWidget();
    auto l1 = new QVBoxLayout(w1);
    l1->setContentsMargins(4, 4, 4, 4);
    l1->addWidget(m_viewAbramsZoom);
    m_tabZoomWidgets[0] = w1;
    m_viewTabs->addTab(w1, tr("1º Quad: Abrams (fcj x a/c)"));

    m_viewLyseZoom = new EngineeringPlotWidget(this);
    auto w2 = new QWidget();
    auto l2 = new QVBoxLayout(w2);
    l2->setContentsMargins(4, 4, 4, 4);
    l2->addWidget(m_viewLyseZoom);
    m_tabZoomWidgets[1] = w2;
    m_viewTabs->addTab(w2, tr("2º Quad: Lyse (m x a/c)"));

    m_viewMolinariZoom = new EngineeringPlotWidget(this);
    auto w3 = new QWidget();
    auto l3 = new QVBoxLayout(w3);
    l3->setContentsMargins(4, 4, 4, 4);
    l3->addWidget(m_viewMolinariZoom);
    m_tabZoomWidgets[2] = w3;
    m_viewTabs->addTab(w3, tr("3º Quad: Molinari (m x C)"));

    m_viewCostZoom = new EngineeringPlotWidget(this);
    auto w4 = new QWidget();
    auto l4 = new QVBoxLayout(w4);
    l4->setContentsMargins(4, 4, 4, 4);
    l4->addWidget(m_viewCostZoom);
    m_tabZoomWidgets[3] = w4;
    m_viewTabs->addTab(w4, tr("4º Quad: Consumo e Custo"));

    m_iptUnifiedDiagram = new IptUnifiedDiagramWidget(this);
    m_viewTabs->addTab(m_iptUnifiedDiagram, tr("5° Abrams/Lyse/Molinari (IPT)"));

    mainLayout->addWidget(m_viewTabs);
    updateTheme(m_isDark);
}

void QuadChartWidget::populateAbrams(EngineeringPlotWidget *plot, const MixDesignResult& result, const std::vector<ExperimentalMixRecord>& experimentalMixes) {
    if (!plot) return;
    plot->clearData();
    plot->setTitles(
        tr("1º Quadrante - Lei de Abrams (fcj x a/c)"),
        tr("Relação Água/Cimento (a/c)"),
        tr("Resistência fcj (MPa)")
    );

    bool hasData = false;
    for (const auto& mix : experimentalMixes) {
        if (mix.waterCementRatio > 0.0 && mix.compressiveStrength28d > 0.0) {
            hasData = true;
            break;
        }
    }
    if (!hasData || result.targetWaterCement <= 0.0) {
        plot->setAxesRanges(0.20, 0.80, 7, 4, 2, 0.0, 80.0, 5, 4, 0);
        return;
    }

    EngineeringPlotWidget::ScatterSeries scatter;
    scatter.name = tr("Pontos Experimentais");
    scatter.color = QColor(220, 53, 69);
    scatter.markerRadius = 5.5;

    double minAc = 1.0, maxAc = 0.0;
    double minFcj = 100.0, maxFcj = 0.0;
    for (const auto& mix : experimentalMixes) {
        scatter.points.append(QPointF(mix.waterCementRatio, mix.compressiveStrength28d));
        minAc = std::min(minAc, mix.waterCementRatio);
        maxAc = std::max(maxAc, mix.waterCementRatio);
        minFcj = std::min(minFcj, mix.compressiveStrength28d);
        maxFcj = std::max(maxFcj, mix.compressiveStrength28d);
    }
    minAc = std::min(minAc, result.targetWaterCement);
    maxAc = std::max(maxAc, result.targetWaterCement);
    minFcj = std::min(minFcj, result.fcj);
    maxFcj = std::max(maxFcj, result.fcj);

    double xMargin = (maxAc - minAc) * 0.20;
    if (xMargin < 0.05) xMargin = 0.05;
    double xStart = std::max(0.10, minAc - xMargin);
    double xEnd = maxAc + xMargin;

    EngineeringPlotWidget::CurveSeries lineAbrams;
    lineAbrams.name = tr("Curva de Regressão");
    lineAbrams.color = QColor(0, 122, 255);
    lineAbrams.width = 2.5;
    for (int i = 0; i <= 60; ++i) {
        const double x = xStart + (xEnd - xStart) * (static_cast<double>(i) / 60.0);
        lineAbrams.points.append(QPointF(x, result.abramsPoly.evaluate(x)));
    }

    EngineeringPlotWidget::CurveSeries guideH;
    guideH.name = tr("fcj de dosagem = %1 MPa").arg(result.fcj, 0, 'f', 2);
    guideH.color = QColor(40, 167, 69);
    guideH.width = 2.0;
    guideH.penStyle = Qt::DashLine;
    guideH.points = {QPointF(xStart, result.fcj), QPointF(result.targetWaterCement, result.fcj)};

    EngineeringPlotWidget::CurveSeries guideV;
    guideV.name = tr("a/c ótimo = %1").arg(result.targetWaterCement, 0, 'f', 3);
    guideV.color = QColor(40, 167, 69);
    guideV.width = 2.0;
    guideV.penStyle = Qt::DashLine;
    guideV.points = {QPointF(result.targetWaterCement, result.fcj), QPointF(result.targetWaterCement, 0.0)};

    double yEndFc = std::ceil((maxFcj * 1.25) / 10.0) * 10.0;
    if (yEndFc < 40.0) yEndFc = 40.0;
    int ticksFc = std::clamp(static_cast<int>(yEndFc / 10.0) + 1, 5, 7);

    plot->setAxesRanges(xStart, xEnd, 8, 4, 2, 0.0, yEndFc, ticksFc, 4, 0);
    plot->addCurve(lineAbrams);
    plot->addCurve(guideH);
    plot->addCurve(guideV);
    plot->addScatter(scatter);
}

void QuadChartWidget::populateLyse(EngineeringPlotWidget *plot, const MixDesignResult& result, const std::vector<ExperimentalMixRecord>& experimentalMixes) {
    if (!plot) return;
    plot->clearData();
    plot->setTitles(
        tr("2º Quadrante - Lei de Lyse (m x a/c)"),
        tr("Relação Água/Cimento (a/c)"),
        tr("Traço Seco Total m (1:m)")
    );

    bool hasData = false;
    for (const auto& mix : experimentalMixes) {
        if (mix.waterCementRatio > 0.0 && mix.dryRatioM > 0.0) {
            hasData = true;
            break;
        }
    }
    if (!hasData || result.targetWaterCement <= 0.0) {
        plot->setAxesRanges(0.20, 0.80, 7, 4, 2, 0.0, 12.0, 7, 3, 1);
        return;
    }

    EngineeringPlotWidget::ScatterSeries scatter;
    scatter.name = tr("Pontos Experimentais");
    scatter.color = QColor(220, 53, 69);
    scatter.markerRadius = 5.5;

    double minAc = 1.0, maxAc = 0.0;
    double minM = 10.0, maxM = 0.0;
    for (const auto& mix : experimentalMixes) {
        scatter.points.append(QPointF(mix.waterCementRatio, mix.dryRatioM));
        minAc = std::min(minAc, mix.waterCementRatio);
        maxAc = std::max(maxAc, mix.waterCementRatio);
        minM = std::min(minM, mix.dryRatioM);
        maxM = std::max(maxM, mix.dryRatioM);
    }
    minAc = std::min(minAc, result.targetWaterCement);
    maxAc = std::max(maxAc, result.targetWaterCement);
    minM = std::min(minM, result.targetDryMixM);
    maxM = std::max(maxM, result.targetDryMixM);

    double xMargin = (maxAc - minAc) * 0.20;
    if (xMargin < 0.05) xMargin = 0.05;
    double xStart = std::max(0.10, minAc - xMargin);
    double xEnd = maxAc + xMargin;

    EngineeringPlotWidget::CurveSeries lineLyse;
    lineLyse.name = tr("Reta de Lyse");
    lineLyse.color = QColor(40, 167, 69);
    lineLyse.width = 2.5;
    for (int i = 0; i <= 40; ++i) {
        const double x = xStart + (xEnd - xStart) * (static_cast<double>(i) / 40.0);
        lineLyse.points.append(QPointF(x, result.lyseLinear.evaluate(x)));
    }

    EngineeringPlotWidget::CurveSeries guideV;
    guideV.name = tr("a/c = %1").arg(result.targetWaterCement, 0, 'f', 3);
    guideV.color = QColor(40, 167, 69);
    guideV.width = 2.0;
    guideV.penStyle = Qt::DashLine;
    guideV.points = {QPointF(result.targetWaterCement, 0.0), QPointF(result.targetWaterCement, result.targetDryMixM)};

    EngineeringPlotWidget::CurveSeries guideH;
    guideH.name = tr("m ótimo = %1").arg(result.targetDryMixM, 0, 'f', 2);
    guideH.color = QColor(40, 167, 69);
    guideH.width = 2.0;
    guideH.penStyle = Qt::DashLine;
    guideH.points = {QPointF(result.targetWaterCement, result.targetDryMixM), QPointF(xEnd, result.targetDryMixM)};

    double yEndM = std::ceil((maxM * 1.25) / 2.0) * 2.0;
    if (yEndM < 8.0) yEndM = 8.0;
    int ticksM = std::clamp(static_cast<int>(yEndM / 2.0) + 1, 5, 7);

    plot->setAxesRanges(xStart, xEnd, 8, 4, 2, 0.0, yEndM, ticksM, 3, 1);
    plot->addCurve(lineLyse);
    plot->addCurve(guideV);
    plot->addCurve(guideH);
    plot->addScatter(scatter);
}

void QuadChartWidget::populateMolinari(EngineeringPlotWidget *plot, const MixDesignResult& result, const std::vector<ExperimentalMixRecord>& experimentalMixes) {
    if (!plot) return;
    plot->clearData();
    plot->setTitles(
        tr("3º Quadrante - Lei de Molinari (m x C)"),
        tr("Consumo de Cimento C (kg/m³)"),
        tr("Traço Seco Total m (1:m)")
    );

    bool hasData = false;
    for (const auto& mix : experimentalMixes) {
        if (mix.cementConsumption > 0.0 && mix.dryRatioM > 0.0) {
            hasData = true;
            break;
        }
    }
    if (!hasData || result.targetCementConsumption <= 0.0) {
        plot->setAxesRanges(200.0, 600.0, 9, 4, 0, 0.0, 12.0, 7, 3, 1);
        return;
    }

    EngineeringPlotWidget::ScatterSeries scatter;
    scatter.name = tr("Pontos Experimentais");
    scatter.color = QColor(220, 53, 69);
    scatter.markerRadius = 5.5;

    double minC = 1000.0, maxC = 0.0;
    double maxM = 0.0;
    for (const auto& mix : experimentalMixes) {
        scatter.points.append(QPointF(mix.cementConsumption, mix.dryRatioM));
        minC = std::min(minC, mix.cementConsumption);
        maxC = std::max(maxC, mix.cementConsumption);
        maxM = std::max(maxM, mix.dryRatioM);
    }
    minC = std::min(minC, result.targetCementConsumption);
    maxC = std::max(maxC, result.targetCementConsumption);
    maxM = std::max(maxM, result.targetDryMixM);

    double cStart = std::max(150.0, minC - 60.0);
    double cEnd = maxC + 60.0;

    EngineeringPlotWidget::CurveSeries lineMolinari;
    lineMolinari.name = tr("Curva de Molinari");
    lineMolinari.color = QColor(255, 149, 0);
    lineMolinari.width = 2.5;
    for (int i = 0; i <= 50; ++i) {
        const double c = cStart + (cEnd - cStart) * (static_cast<double>(i) / 50.0);
        lineMolinari.points.append(QPointF(c, result.molinariPoly.evaluate(c)));
    }

    EngineeringPlotWidget::CurveSeries guideH;
    guideH.name = tr("m = %1").arg(result.targetDryMixM, 0, 'f', 2);
    guideH.color = QColor(40, 167, 69);
    guideH.width = 2.0;
    guideH.penStyle = Qt::DashLine;
    guideH.points = {QPointF(cStart, result.targetDryMixM), QPointF(result.targetCementConsumption, result.targetDryMixM)};

    EngineeringPlotWidget::CurveSeries guideV;
    guideV.name = tr("Consumo C = %1 kg/m³").arg(result.targetCementConsumption, 0, 'f', 1);
    guideV.color = QColor(40, 167, 69);
    guideV.width = 2.0;
    guideV.penStyle = Qt::DashLine;
    guideV.points = {QPointF(result.targetCementConsumption, result.targetDryMixM), QPointF(result.targetCementConsumption, 0.0)};

    double yEndMoli = std::ceil((maxM * 1.25) / 2.0) * 2.0;
    if (yEndMoli < 8.0) yEndMoli = 8.0;
    int ticksMoli = std::clamp(static_cast<int>(yEndMoli / 2.0) + 1, 5, 7);

    plot->setAxesRanges(cStart, cEnd, 9, 4, 0, 0.0, yEndMoli, ticksMoli, 3, 1);
    plot->addCurve(lineMolinari);
    plot->addCurve(guideH);
    plot->addCurve(guideV);
    plot->addScatter(scatter);
}

void QuadChartWidget::populateCost(EngineeringPlotWidget *plot, const MixDesignResult& result, const std::vector<ExperimentalMixRecord>& experimentalMixes) {
    if (!plot) return;
    plot->clearData();

    const QString curr = Language::GerenciadorTraducao::currencySymbol();
    plot->setTitles(
        tr("4º Quadrante - Consumo x Custo por m³"),
        tr("Consumo de Cimento C (kg/m³)"),
        tr("Custo Estimado (%1/m³)").arg(curr)
    );

    if (result.targetCementConsumption <= 0.0 || result.costPerM3Analytical.totalCost <= 0.0) {
        plot->setAxesRanges(200.0, 600.0, 9, 4, 0, 0.0, 600.0, 7, 4, 0);
        return;
    }

    double minC = 1000.0, maxC = 0.0;
    for (const auto& mix : experimentalMixes) {
        minC = std::min(minC, mix.cementConsumption);
        maxC = std::max(maxC, mix.cementConsumption);
    }
    minC = std::min(minC, result.targetCementConsumption);
    maxC = std::max(maxC, result.targetCementConsumption);

    double cStart = std::max(150.0, minC - 60.0);
    double cEnd = maxC + 60.0;

    EngineeringPlotWidget::CurveSeries lineCost;
    lineCost.name = tr("Custo Total (%1/m³) x Consumo").arg(curr);
    lineCost.color = QColor(175, 82, 222);
    lineCost.width = 2.5;
    const double costUnitRate = result.costPerM3Analytical.totalCost / (result.targetCementConsumption > 0.0 ? result.targetCementConsumption : 350.0);
    for (int i = 0; i <= 40; ++i) {
        const double c = cStart + (cEnd - cStart) * (static_cast<double>(i) / 40.0);
        lineCost.points.append(QPointF(c, c * costUnitRate));
    }

    EngineeringPlotWidget::CurveSeries guideV;
    guideV.name = tr("C = %1 kg/m³").arg(result.targetCementConsumption, 0, 'f', 1);
    guideV.color = QColor(40, 167, 69);
    guideV.width = 2.0;
    guideV.penStyle = Qt::DashLine;
    guideV.points = {QPointF(result.targetCementConsumption, 0.0), QPointF(result.targetCementConsumption, result.costPerM3Analytical.totalCost)};

    EngineeringPlotWidget::CurveSeries guideH;
    guideH.name = tr("Custo = %1 %2/m³").arg(curr).arg(result.costPerM3Analytical.totalCost, 0, 'f', 2);
    guideH.color = QColor(40, 167, 69);
    guideH.width = 2.0;
    guideH.penStyle = Qt::DashLine;
    guideH.points = {QPointF(cStart, result.costPerM3Analytical.totalCost), QPointF(result.targetCementConsumption, result.costPerM3Analytical.totalCost)};

    double maxCost = result.costPerM3Analytical.totalCost * 1.30;
    double yEndCost = std::ceil(maxCost / 100.0) * 100.0;
    if (yEndCost < 400.0) yEndCost = 400.0;
    int ticksCost = std::clamp(static_cast<int>(yEndCost / 100.0) + 1, 5, 7);

    plot->setAxesRanges(cStart, cEnd, 9, 4, 0, 0.0, yEndCost, ticksCost, 4, 0);
    plot->addCurve(lineCost);
    plot->addCurve(guideV);
    plot->addCurve(guideH);
}

void QuadChartWidget::updateCharts(const MixDesignResult& result, const std::vector<ExperimentalMixRecord>& experimentalMixes) {
    m_hasData = true;
    m_lastResult = result;
    m_lastMixes = experimentalMixes;

    populateAbrams(m_viewAbrams, result, experimentalMixes);
    populateLyse(m_viewLyse, result, experimentalMixes);
    populateMolinari(m_viewMolinari, result, experimentalMixes);
    populateCost(m_viewCost, result, experimentalMixes);

    populateAbrams(m_viewAbramsZoom, result, experimentalMixes);
    populateLyse(m_viewLyseZoom, result, experimentalMixes);
    populateMolinari(m_viewMolinariZoom, result, experimentalMixes);
    populateCost(m_viewCostZoom, result, experimentalMixes);

    if (m_iptUnifiedDiagram) {
        m_iptUnifiedDiagram->setData(result, experimentalMixes);
    }
}

void QuadChartWidget::updateTheme(bool isDark) {
    m_isDark = isDark;
    EngineeringPlotWidget *allPlots[] = {
        m_viewAbrams, m_viewLyse, m_viewMolinari, m_viewCost,
        m_viewAbramsZoom, m_viewLyseZoom, m_viewMolinariZoom, m_viewCostZoom
    };
    for (auto *p : allPlots) {
        if (p) {
            p->setTheme(isDark);
        }
    }

    if (m_quadWidget) {
        m_quadWidget->setStyleSheet(isDark ? QStringLiteral("background-color: #202124;") : QStringLiteral("background-color: #ffffff;"));
    }
    for (int i = 0; i < 4; ++i) {
        if (m_tabZoomWidgets[i]) {
            m_tabZoomWidgets[i]->setStyleSheet(isDark ? QStringLiteral("background-color: #202124;") : QStringLiteral("background-color: #ffffff;"));
        }
    }

    if (m_iptUnifiedDiagram) {
        m_iptUnifiedDiagram->setTheme(isDark);
    }

    if (m_hasData) {
        updateCharts(m_lastResult, m_lastMixes);
    }
}

void QuadChartWidget::retranslateUi() {
    if (m_btnExport) {
        m_btnExport->setText(tr("📷 Exportar Imagem dos Gráficos..."));
    }

    if (m_viewTabs) {
        m_viewTabs->setTabText(0, tr("📊 Diagrama Completo de 4 Quadrantes (IPT)"));
        m_viewTabs->setTabText(1, tr("1º Quad: Abrams (fcj x a/c)"));
        m_viewTabs->setTabText(2, tr("2º Quad: Lyse (m x a/c)"));
        m_viewTabs->setTabText(3, tr("3º Quad: Molinari (m x C)"));
        m_viewTabs->setTabText(4, tr("4º Quad: Consumo e Custo"));
        m_viewTabs->setTabText(5, tr("5° Abrams/Lyse/Molinari (IPT)"));
    }

    if (m_iptUnifiedDiagram) {
        m_iptUnifiedDiagram->retranslateUi();
    }

    if (m_hasData) {
        updateCharts(m_lastResult, m_lastMixes);
    }
}

void QuadChartWidget::changeEvent(QEvent *event) {
    if (event->type() == QEvent::LanguageChange) {
        retranslateUi();
    }
    QWidget::changeEvent(event);
}

void QuadChartWidget::exportChartImage(const QString& filePath) {
    if (m_viewTabs && m_viewTabs->currentWidget() == m_iptUnifiedDiagram && m_iptUnifiedDiagram) {
        m_iptUnifiedDiagram->exportImage(filePath);
        return;
    }

    QWidget *targetWidget = (m_viewTabs && m_viewTabs->currentWidget()) ? m_viewTabs->currentWidget() : m_quadWidget;
    if (!targetWidget) return;

    auto showModelessMsg = [this](QMessageBox::Icon icon, const QString &title, const QString &text) {
        auto *box = new QMessageBox(icon, title, text, QMessageBox::Ok, nullptr);
        box->setWindowFlags(Qt::Window | Qt::WindowTitleHint | Qt::WindowSystemMenuHint | Qt::WindowCloseButtonHint);
        box->setWindowModality(Qt::NonModal);
        box->setModal(false);
        box->setAttribute(Qt::WA_DeleteOnClose, true);
        box->setPalette(palette());
        if (window()) {
            box->setWindowIcon(window()->windowIcon());
        }
        box->show();
        box->raise();
        box->activateWindow();
    };

    if (filePath.endsWith(QStringLiteral(".pdf"), Qt::CaseInsensitive)) {
        QPdfWriter pdfWriter(filePath);
        pdfWriter.setPageSize(QPageSize(QPageSize::A4));
        pdfWriter.setPageOrientation(QPageLayout::Landscape);
        pdfWriter.setResolution(300);
        QPainter painter(&pdfWriter);
        const QRect pageRect = pdfWriter.pageLayout().paintRectPixels(pdfWriter.resolution());
        double scale = std::min(double(pageRect.width()) / std::max(1, targetWidget->width()),
                                double(pageRect.height()) / std::max(1, targetWidget->height()));
        painter.scale(scale, scale);
        targetWidget->render(&painter);
        painter.end();
        showModelessMsg(QMessageBox::Information, tr("Sucesso"), tr("Gráficos exportados com sucesso para:\n%1").arg(filePath));
        return;
    }

    const int scale = 2;
    QPixmap pixmap(targetWidget->size() * scale);
    pixmap.setDevicePixelRatio(scale);
    pixmap.fill(m_isDark ? QColor(32, 33, 36) : Qt::white);
    targetWidget->render(&pixmap);

    if (pixmap.save(filePath)) {
        showModelessMsg(QMessageBox::Information, tr("Sucesso"), tr("Gráficos exportados com sucesso para:\n%1").arg(filePath));
    } else {
        showModelessMsg(QMessageBox::Warning, tr("Erro"), tr("Não foi possível salvar o arquivo de imagem."));
    }
}

} // namespace ConcreteMix
