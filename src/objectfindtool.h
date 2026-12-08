/*
 * ObjectFindTool - Header-only Qt Widgets Inspector
 *
 * Version: 1.0.0
 * Updated: 2026-12-08
 *
 * Usage:
 *   #ifdef QT_DEBUG
 *   #include "objectfindtool.h"
 *   #endif
 *
 *   int main(int argc, char* argv[]) {
 *   #ifdef QT_DEBUG
 *       ObjectFinderApplication a(argc, argv);
 *       // Optional: customize shortcuts (supports single keys and combinations)
 *       // a.setShortcut(QKeySequence("Ctrl+Shift+F2"));
 *       // a.setParentShortcut(QKeySequence("Ctrl+Up"));
 *   #else
 *       QApplication a(argc, argv);
 *   #endif
 *       ...
 *       return a.exec();
 *   }
 *
 * Shortcuts:
 *   - F2 (default) : Toggle inspect mode (configurable via constructor or setShortcut)
 *   - Ctrl+C       : Copy current target's objectName to clipboard
 *   - Hold Alt     : Pin current target and measure relative distance to another target
 *   - Up (default) : Switch target to its parent QLayout or QWidget (configurable via setParentShortcut)
 *
 * MIT License
 *
 * Copyright (c) 2022 daonvshu
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#pragma once

#include <QApplication>
#include <QClipboard>
#include <QCursor>
#include <QDateTime>
#include <QEvent>
#include <QFontMetricsF>
#include <QKeyEvent>
#include <QKeySequence>
#include <QLayout>
#include <QMetaObject>
#include <QPainter>
#include <QPen>
#include <QPointer>
#include <QWidget>
#include <QtMath>

/**
 * Overlay widget used to paint target outlines, info labels, and distance guides.
 */
class ObjectFinderMaskWidget : public QWidget {
public:
    explicit ObjectFinderMaskWidget(QWidget* parent = nullptr);

protected:
    /**
     * Paint target outline, distance measurements, and info label.
     * @param event Paint event.
     */
    void paintEvent(QPaintEvent* event) override;

private:
    QPointer<QWidget> activeWindow; // Current host top-level window
    QPointer<QObject> targetObject; // Current target (QWidget or QLayout)
    QPointer<QObject> compareTargetObject; // Pinned comparison target (QWidget or QLayout)
    QColor displayColor; // Foreground color for guides and text

    qint64 lastCopiedTime; // Timestamp of last objectName copy
    QPointer<QObject> lastCopiedTag; // Last copied target object

    friend class ObjectFinderApplication;

private:
    /**
     * Return the current device pixel ratio (at least 1.0).
     * @return Device pixel ratio.
     */
    qreal pixelRatio() const;

    /**
     * Return the outline pen style for a target (DotLine for QWidget, DashLine for QLayout).
     * @param target Target object.
     * @return Pen style.
     */
    Qt::PenStyle targetPenStyle(const QPointer<QObject>& target) const;

    /**
     * Return the owning widget of a target (itself for QWidget, parentWidget for QLayout).
     * @param target Target object.
     * @return Owning widget pointer, or nullptr.
     */
    QWidget* ownerWidgetOf(const QPointer<QObject>& target) const;

    /**
     * Compute the target bounding rect in activeWindow coordinates.
     * @param target Target object.
     * @param rect Output bounding rect.
     * @return True if resolved successfully.
     */
    bool targetRectInActiveWindow(const QPointer<QObject>& target, QRectF& rect) const;

    /**
     * Recursively find the innermost QLayout directly containing the given widget.
     * @param layout Starting layout.
     * @param widget Target widget.
     * @return Containing layout pointer, or nullptr if not found.
     */
    QLayout* findContainingLayout(QLayout* layout, const QWidget* widget) const;

    /**
     * Create a DPI-aware 1-physical-pixel cosmetic pen.
     * @param style Line style.
     * @return Configured cosmetic QPen.
     */
    QPen createCosmeticPen(Qt::PenStyle style) const;

    /**
     * Snap a rectangle border to the physical pixel grid.
     * @param rect Logical rectangle.
     * @param dpr Device pixel ratio.
     * @return Pixel-aligned logical rectangle.
     */
    QRectF alignStrokeRect(const QRectF& rect, qreal dpr) const;

    /**
     * Snap a fill rectangle to the physical pixel grid within canvas bounds.
     * @param rect Logical rectangle.
     * @param dpr Device pixel ratio.
     * @return Pixel-aligned logical rectangle.
     */
    QRectF alignFillRect(const QRectF& rect, qreal dpr) const;

    /**
     * Snap line endpoints to the physical pixel grid.
     * @param line Logical line.
     * @param dpr Device pixel ratio.
     * @return Pixel-aligned logical line.
     */
    QLineF alignLine(const QLineF& line, qreal dpr) const;

    /**
     * Draw a rectangle outline aligned to physical pixels.
     * @param painter Active painter.
     * @param rect Logical rectangle.
     * @param dpr Device pixel ratio.
     */
    void drawAlignedRect(QPainter& painter, const QRectF& rect, qreal dpr) const;

    /**
     * Draw edge distances when one rectangle contains the other.
     * @param painter Active painter.
     * @param r1 First rectangle.
     * @param r2 Second rectangle.
     */
    void drawInnerRectDistance(QPainter& painter, const QRectF& r1, const QRectF& r2) const;

    /**
     * Draw relative distances and guide lines between two rectangles.
     * @param painter Active painter.
     * @param compare Pinned comparison rectangle.
     * @param target Current target rectangle.
     */
    void drawRectDistance(QPainter& painter, const QRectF& compare, const QRectF& target) const;

    /**
     * Draw target objectName, className, and geometry label.
     * @param painter Active painter.
     * @param tagRect Target bounding rectangle.
     */
    void drawControlInfo(QPainter& painter, const QRectF& tagRect) const;

    /**
     * Draw a single distance measurement line with end ticks and pixel count.
     * @param painter Active painter.
     * @param line Logical distance line.
     * @param orientation Horizontal or vertical orientation.
     */
    void drawDistanceLine(QPainter& painter, const QLineF& line, Qt::Orientation orientation) const;

    /**
     * Check whether the target belongs to the current activeWindow.
     * @param target Target object.
     * @return True if target belongs to activeWindow.
     */
    bool isActiveWindowChild(const QPointer<QObject>& target) const;

    /**
     * Copy current target's objectName to the clipboard and refresh the overlay.
     */
    void objectNameCopyToClipboard();

    /**
     * Pin or unpin the current target for relative distance comparison.
     * @param toPin True to pin current target, false to clear.
     */
    void pinToCompare(bool toPin);

    /**
     * Step the current target up to its parent layout or widget.
     */
    void switchToParent();
};

/**
 * QApplication subclass that tracks widgets and layouts under the cursor.
 */
class ObjectFinderApplication : public QApplication {
public:
    explicit ObjectFinderApplication(int& argc, char** argv, const QKeySequence& shortcut = QKeySequence(Qt::Key_F2), const QColor& color = Qt::red);
    ~ObjectFinderApplication() override;

    /**
     * Set the shortcut to toggle inspect mode (supports single keys and combinations).
     * @param shortcut Key sequence (default: F2; pass empty QKeySequence to disable).
     */
    void setShortcut(const QKeySequence& shortcut);

    /**
     * Return the current shortcut for toggling inspect mode.
     * @return Key sequence.
     */
    QKeySequence shortcut() const;

    /**
     * Set the shortcut to step up to the parent layout or widget.
     * @param shortcut Key sequence (default: Up; pass empty QKeySequence to disable).
     */
    void setParentShortcut(const QKeySequence& shortcut);

    /**
     * Return the current shortcut for stepping up to the parent object.
     * @return Key sequence.
     */
    QKeySequence parentShortcut() const;

protected:
    bool notify(QObject*, QEvent*) override;

private:
    Q_DISABLE_COPY(ObjectFinderApplication)

private:
    QPointer<ObjectFinderMaskWidget> maskWidget; // Overlay widget for painting guides

    bool findObjectMode; // Whether inspect mode is active

    QKeySequence activateShortcut; // Shortcut to toggle inspect mode

    QKeySequence parentSwitchShortcut; // Shortcut to switch to parent object

private:
    /**
     * Check whether a key event matches a key sequence (single keys, combos, and bare modifiers).
     * @param keyEvent Key press event.
     * @param sequence Target key sequence.
     * @return True if matched.
     */
    static bool matchesShortcut(const QKeyEvent* keyEvent, const QKeySequence& sequence);

    /**
     * Return the widget under the cursor, checking any active popup window first.
     * @return Hit widget pointer, or nullptr.
     */
    QWidget* widgetUnderCursor() const;

    /**
     * Resolve the top-level host window to attach the overlay to (supports popups and windows).
     * @param excluded Optional window to exclude (e.g. closing or hiding window).
     * @return Host top-level window pointer, or nullptr.
     */
    QWidget* currentHostWindow(const QObject* excluded = nullptr) const;

    /**
     * Attach and synchronize the overlay geometry to the specified host window.
     * @param hostWindow Host top-level window.
     */
    void attachMaskToWindow(QWidget* hostWindow) const;

    /**
     * Toggle inspect mode and synchronize the overlay with the current host window.
     */
    void switchFindMode();

    /**
     * Update the highlighted target to the widget currently under the cursor.
     */
    void setFocusWidget() const;

    /**
     * Synchronize overlay geometry when the host window moves or resizes.
     * @param receiver Event receiver object.
     */
    void resizeMaskWidget(QObject* receiver) const;

    /**
     * Clear the target and fall back to another visible window when the host window closes or hides.
     * @param receiver Closing or hiding window object.
     */
    void testActiveWindowClosed(QObject* receiver) const;

    /**
     * Re-attach and raise the overlay when a top-level window shows or activation changes.
     * @param receiver Optional newly shown window object.
     */
    void testActiveWindowChanged(QObject* receiver = nullptr) const;
};

inline ObjectFinderMaskWidget::ObjectFinderMaskWidget(QWidget* parent)
    : QWidget(parent)
    , activeWindow(nullptr)
    , targetObject(nullptr)
    , compareTargetObject(nullptr)
    , lastCopiedTime(0)
    , lastCopiedTag(nullptr)
{
    // Tool window: frameless, translucent, always-on-top, non-activating, mouse-transparent
    setWindowFlags(Qt::Tool | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::WindowDoesNotAcceptFocus);
    setAttribute(Qt::WA_ShowWithoutActivating);
    setAttribute(Qt::WA_AlwaysStackOnTop);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_TransparentForMouseEvents);
}

inline qreal ObjectFinderMaskWidget::pixelRatio() const {
    return qMax<qreal>(1.0, devicePixelRatioF());
}

inline Qt::PenStyle ObjectFinderMaskWidget::targetPenStyle(const QPointer<QObject>& target) const {
    return qobject_cast<const QLayout*>(target.data()) != nullptr ? Qt::DashLine : Qt::DotLine;
}

inline QWidget* ObjectFinderMaskWidget::ownerWidgetOf(const QPointer<QObject>& target) const {
    if (target.isNull()) {
        return nullptr;
    }
    if (auto* widget = qobject_cast<QWidget*>(target.data())) {
        return widget;
    }
    if (auto* layout = qobject_cast<QLayout*>(target.data())) {
        return layout->parentWidget();
    }
    return nullptr;
}

inline bool ObjectFinderMaskWidget::targetRectInActiveWindow(const QPointer<QObject>& target, QRectF& rect) const {
    if (target.isNull() || activeWindow.isNull()) {
        return false;
    }
    if (const auto* widget = qobject_cast<const QWidget*>(target.data())) {
        if (widget->window() != activeWindow) {
            return false;
        }
        const QPointF topLeft(widget->mapTo(activeWindow, QPoint(0, 0)));
        rect = QRectF(widget->rect());
        rect.moveTopLeft(topLeft);
        return true;
    }
    if (const auto* layout = qobject_cast<const QLayout*>(target.data())) {
        QWidget* owner = layout->parentWidget();
        if (owner == nullptr || owner->window() != activeWindow) {
            return false;
        }
        const QRect layoutGeo = layout->geometry();
        const QPointF topLeft(owner->mapTo(activeWindow, layoutGeo.topLeft()));
        rect = QRectF(topLeft, QSizeF(layoutGeo.size()));
        return true;
    }
    return false;
}

inline QLayout* ObjectFinderMaskWidget::findContainingLayout(QLayout* layout, const QWidget* widget) const {
    if (layout == nullptr || widget == nullptr) {
        return nullptr;
    }
    const int count = layout->count();
    for (int i = 0; i < count; ++i) {
        QLayoutItem* item = layout->itemAt(i);
        if (item == nullptr) {
            continue;
        }
        if (item->widget() == widget) {
            return layout;
        }
        if (QLayout* childLayout = item->layout()) {
            if (QLayout* found = findContainingLayout(childLayout, widget)) {
                return found;
            }
        }
    }
    return nullptr;
}

inline QPen ObjectFinderMaskWidget::createCosmeticPen(Qt::PenStyle style) const {
    QPen pen(displayColor);
    pen.setWidthF(1.0);
    pen.setCosmetic(true);
    pen.setStyle(style);
    return pen;
}

inline QRectF ObjectFinderMaskWidget::alignStrokeRect(const QRectF& rect, qreal dpr) const {
    const int leftPx = qRound(rect.left() * dpr);
    const int topPx = qRound(rect.top() * dpr);
    const int rightPx = qMax(leftPx, qRound(rect.right() * dpr) - 1);
    const int bottomPx = qMax(topPx, qRound(rect.bottom() * dpr) - 1);
    return QRectF(static_cast<qreal>(leftPx) / dpr,
                  static_cast<qreal>(topPx) / dpr,
                  static_cast<qreal>(rightPx - leftPx) / dpr,
                  static_cast<qreal>(bottomPx - topPx) / dpr);
}

inline QRectF ObjectFinderMaskWidget::alignFillRect(const QRectF& rect, qreal dpr) const {
    const int maxW = qRound(static_cast<qreal>(width()) * dpr);
    const int maxH = qRound(static_cast<qreal>(height()) * dpr);
    const int wPx = qCeil(rect.width() * dpr);
    const int hPx = qCeil(rect.height() * dpr);
    const int leftPx = qBound(0, qRound(rect.left() * dpr), qMax(0, maxW - wPx));
    const int topPx = qBound(0, qRound(rect.top() * dpr), qMax(0, maxH - hPx));
    return QRectF(static_cast<qreal>(leftPx) / dpr,
                  static_cast<qreal>(topPx) / dpr,
                  static_cast<qreal>(wPx) / dpr,
                  static_cast<qreal>(hPx) / dpr);
}

inline QLineF ObjectFinderMaskWidget::alignLine(const QLineF& line, qreal dpr) const {
    const int maxX = qMax(0, qRound(static_cast<qreal>(width()) * dpr) - 1);
    const int maxY = qMax(0, qRound(static_cast<qreal>(height()) * dpr) - 1);

    auto snapX = [dpr, maxX](qreal x) -> qreal {
        int px = qRound(x * dpr);
        if (px == maxX + 1) {
            px = maxX;
        }
        return static_cast<qreal>(px) / dpr;
    };
    auto snapY = [dpr, maxY](qreal y) -> qreal {
        int py = qRound(y * dpr);
        if (py == maxY + 1) {
            py = maxY;
        }
        return static_cast<qreal>(py) / dpr;
    };

    return QLineF(snapX(line.x1()), snapY(line.y1()), snapX(line.x2()), snapY(line.y2()));
}

inline void ObjectFinderMaskWidget::drawAlignedRect(QPainter& painter, const QRectF& rect, qreal dpr) const {
    const QRectF aligned = alignStrokeRect(rect, dpr);
    if (qFuzzyIsNull(aligned.width()) || qFuzzyIsNull(aligned.height())) {
        painter.drawLine(aligned.topLeft(), aligned.bottomRight());
    } else {
        painter.drawRect(aligned);
    }
}

inline void ObjectFinderMaskWidget::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter painter(this);

    if (!targetObject.isNull() && isActiveWindowChild(targetObject)) {
        const qreal dpr = pixelRatio();
        QRectF tagRect;
        if (!targetRectInActiveWindow(targetObject, tagRect)) {
            return;
        }

        // Draw target outline (DotLine for QWidget, DashLine for QLayout)
        painter.setPen(createCosmeticPen(targetPenStyle(targetObject)));
        drawAlignedRect(painter, tagRect, dpr);

        // Draw host window outline
        painter.setPen(createCosmeticPen(Qt::DotLine));
        const QRectF parentRect(activeWindow->rect());
        drawAlignedRect(painter, parentRect, dpr);

        if (!compareTargetObject.isNull() && isActiveWindowChild(compareTargetObject)) {
            QRectF compareRect;
            if (targetRectInActiveWindow(compareTargetObject, compareRect)) {
                painter.setPen(createCosmeticPen(targetPenStyle(compareTargetObject)));
                drawAlignedRect(painter, compareRect, dpr);

                if (compareTargetObject != targetObject) { // Distance comparison
                    painter.setPen(createCosmeticPen(Qt::DotLine));
                    if (compareRect.contains(tagRect) || tagRect.contains(compareRect)) { // Contained rects
                        drawInnerRectDistance(painter, compareRect, tagRect);
                    } else {
                        drawRectDistance(painter, compareRect, tagRect);
                    }
                }
            }
        }

        if (compareTargetObject.isNull()) { // Hide info label while comparing
            painter.setPen(createCosmeticPen(Qt::DotLine));
            drawControlInfo(painter, tagRect);
        }
    }
}

inline void ObjectFinderMaskWidget::drawInnerRectDistance(QPainter& painter, const QRectF& r1, const QRectF& r2) const {

    QRectF inner, outer;
    if (r1.contains(r2)) {
        inner = r2;
        outer = r1;
    } else {
        inner = r1;
        outer = r2;
    }

    const QPointF tagCenter = inner.center();

    const QLineF leftLine(outer.left(), tagCenter.y(), inner.left(), tagCenter.y());
    drawDistanceLine(painter, leftLine, Qt::Horizontal);

    const QLineF topLine(tagCenter.x(), outer.top(), tagCenter.x(), inner.top());
    drawDistanceLine(painter, topLine, Qt::Vertical);

    const QLineF rightLine(inner.right(), tagCenter.y(), outer.right(), tagCenter.y());
    drawDistanceLine(painter, rightLine, Qt::Horizontal);

    const QLineF bottomLine(tagCenter.x(), inner.bottom(), tagCenter.x(), outer.bottom());
    drawDistanceLine(painter, bottomLine, Qt::Vertical);
}

inline void ObjectFinderMaskWidget::drawRectDistance(QPainter& painter, const QRectF& compare, const QRectF& target) const {

    // Measure horizontal axis
    const qreal baseX1 = compare.left();
    const qreal baseX2 = compare.right();
    const qreal baseY1 = compare.top();
    const qreal baseY2 = compare.bottom();

    const qreal testX1 = target.left();
    const qreal testX2 = target.right();
    const qreal testY1 = target.top();
    const qreal testY2 = target.bottom();

    QLineF lineX1, lineX2, lineY1, lineY2;
    QList<QLineF> assistLines; // Extension guide lines

    // Append extension guide line if endpoint lies outside rect projection
    const auto appendAssistLine = [&](const QPointF& testPoint, const QRectF& rect, Qt::Orientation orientation) {
        if (orientation == Qt::Horizontal) { // Horizontal guide line
            if (testPoint.x() > rect.right()) {
                assistLines.append(QLineF(testPoint.x(), testPoint.y(), rect.right(), testPoint.y()));
            } else if (testPoint.x() < rect.left()) {
                assistLines.append(QLineF(testPoint.x(), testPoint.y(), rect.left(), testPoint.y()));
            }
        } else {
            if (testPoint.y() > rect.bottom()) {
                assistLines.append(QLineF(testPoint.x(), testPoint.y(), testPoint.x(), rect.bottom()));
            } else if (testPoint.y() < rect.top()) {
                assistLines.append(QLineF(testPoint.x(), testPoint.y(), testPoint.x(), rect.top()));
            }
        }
    };

    if (baseX1 >= testX2) { // Target is to the left
        if (baseX1 > testX2) {
            const qreal y = compare.center().y();
            lineX1.setLine(testX2, y, baseX1, y);
            appendAssistLine(lineX1.p1(), target, Qt::Vertical);
        }

    } else if (baseX2 <= testX1) { // Target is to the right
        if (baseX2 < testX1) {
            const qreal y = compare.center().y();
            lineX2.setLine(testX1, y, baseX2, y);
            appendAssistLine(lineX2.p1(), target, Qt::Vertical);
        }

    } else { // Horizontally overlapping

        // Left edge distance
        if (testX1 < baseX1) {
            const qreal y = compare.center().y();
            lineX1.setLine(testX1, y, baseX1, y);
            appendAssistLine(lineX1.p1(), target, Qt::Vertical);

        } else if (testX1 > baseX1) {
            const qreal y = target.center().y();
            lineX1.setLine(baseX1, y, testX1, y);
            appendAssistLine(lineX1.p1(), compare, Qt::Vertical);
        }

        // Right edge distance
        if (testX2 < baseX2) {
            const qreal y = target.center().y();
            lineX2.setLine(baseX2, y, testX2, y);
            appendAssistLine(lineX2.p1(), compare, Qt::Vertical);

        } else if (testX2 > baseX2) {
            const qreal y = compare.center().y();
            lineX2.setLine(testX2, y, baseX2, y);
            appendAssistLine(lineX2.p1(), target, Qt::Vertical);
        }
    }

    if (baseY1 >= testY2) { // Target is above
        if (baseY1 > testY2) {
            const qreal x = compare.center().x();
            lineY1.setLine(x, testY2, x, baseY1);
            appendAssistLine(lineY1.p1(), target, Qt::Horizontal);
        }

    } else if (baseY2 <= testY1) { // Target is below
        if (baseY2 < testY1) {
            const qreal x = compare.center().x();
            lineY2.setLine(x, testY1, x, baseY2);
            appendAssistLine(lineY2.p1(), target, Qt::Horizontal);
        }

    } else { // Vertically overlapping

        // Top edge distance
        if (testY1 < baseY1) {
            const qreal x = compare.center().x();
            lineY1.setLine(x, testY1, x, baseY1);
            appendAssistLine(lineY1.p1(), target, Qt::Horizontal);

        } else if (testY1 > baseY1) {
            const qreal x = target.center().x();
            lineY1.setLine(x, baseY1, x, testY1);
            appendAssistLine(lineY1.p1(), compare, Qt::Horizontal);
        }

        // Bottom edge distance
        if (testY2 < baseY2) {
            const qreal x = target.center().x();
            lineY2.setLine(x, baseY2, x, testY2);
            appendAssistLine(lineY2.p1(), compare, Qt::Horizontal);

        } else if (testY2 > baseY2) {
            const qreal x = compare.center().x();
            lineY2.setLine(x, testY2, x, baseY2);
            appendAssistLine(lineY2.p1(), target, Qt::Horizontal);
        }
    }

    if (!lineX1.isNull()) {
        drawDistanceLine(painter, lineX1, Qt::Horizontal);
    }

    if (!lineX2.isNull()) {
        drawDistanceLine(painter, lineX2, Qt::Horizontal);
    }

    if (!lineY1.isNull()) {
        drawDistanceLine(painter, lineY1, Qt::Vertical);
    }

    if (!lineY2.isNull()) {
        drawDistanceLine(painter, lineY2, Qt::Vertical);
    }

    const qreal dpr = pixelRatio();
    for (const auto& line : assistLines) {
        painter.drawLine(alignLine(line, dpr));
    }
}

inline void ObjectFinderMaskWidget::drawDistanceLine(QPainter& painter, const QLineF& line, Qt::Orientation orientation) const {
    const qreal dpr = pixelRatio();
    const QLineF drawLine = alignLine(line, dpr);
    // Draw distance line
    painter.drawLine(drawLine);
    // Draw end ticks
    const bool isHorizontal = orientation == Qt::Horizontal;
    painter.save();
    auto pen = painter.pen();
    pen.setStyle(Qt::SolidLine);
    painter.setPen(pen);
    const qreal tickHalf = static_cast<qreal>(qMax(1, qRound(3.0 * dpr))) / dpr;
    if (isHorizontal) { // Vertical 3px end ticks for horizontal lines
        painter.drawLine(QLineF(drawLine.p1().x(), drawLine.p1().y() - tickHalf,
                                drawLine.p1().x(), drawLine.p1().y() + tickHalf));
        painter.drawLine(QLineF(drawLine.p2().x(), drawLine.p2().y() - tickHalf,
                                drawLine.p2().x(), drawLine.p2().y() + tickHalf));
    } else {
        painter.drawLine(QLineF(drawLine.p1().x() - tickHalf, drawLine.p1().y(),
                                drawLine.p1().x() + tickHalf, drawLine.p1().y()));
        painter.drawLine(QLineF(drawLine.p2().x() - tickHalf, drawLine.p2().y(),
                                drawLine.p2().x() + tickHalf, drawLine.p2().y()));
    }
    painter.restore();
    // Draw distance label
    const int distance = qRound(isHorizontal ? qAbs(line.p1().x() - line.p2().x()) : qAbs(line.p1().y() - line.p2().y()));
    const auto distanceName = QString::number(distance);
    const QFontMetricsF fm(font());
    const qreal padding = 2.0;
    QRectF textRect(0.0, 0.0,
                    qMax(fm.boundingRect(distanceName).width(), fm.horizontalAdvance(distanceName)) + padding * 2.0,
                    qMax(fm.boundingRect(distanceName).height(), fm.height()) + padding * 2.0);
    const qreal canvasWidth = static_cast<qreal>(this->width());
    const qreal canvasHeight = static_cast<qreal>(this->height());

    if (isHorizontal) { // Center horizontally along the line
        qreal left = drawLine.center().x() - textRect.width() / 2.0;
        left = qMax<qreal>(left, 0.0);
        if (left + textRect.width() > canvasWidth) { // Clamp to right edge
            textRect.moveRight(canvasWidth);
        } else {
            textRect.moveLeft(left);
        }

        const qreal centerY = drawLine.p1().y();
        if (centerY - textRect.height() > 0.0) { // Place above if space permits
            textRect.moveBottom(centerY);
        } else {
            textRect.moveTop(centerY);
        }
    } else {
        qreal top = drawLine.center().y() - textRect.height() / 2.0;
        top = qMax<qreal>(top, 0.0);
        if (top + textRect.height() > canvasHeight) { // Clamp to bottom edge
            textRect.moveBottom(canvasHeight);
        } else {
            textRect.moveTop(top);
        }

        const qreal centerX = drawLine.p1().x();
        if (centerX + textRect.width() < canvasWidth) { // Place to the right if space permits
            textRect.moveLeft(centerX);
        } else {
            textRect.moveRight(centerX);
        }
    }

    textRect = alignFillRect(textRect, dpr);
    painter.fillRect(textRect, Qt::gray);
    painter.drawText(textRect, Qt::AlignCenter, distanceName);
}

inline void ObjectFinderMaskWidget::drawControlInfo(QPainter& painter, const QRectF& tagRect) const {
    // Format objectName, className, and geometry text
    auto name = targetObject->objectName();
    if (name.isEmpty()) {
        name = "<empty>";
    }
    const auto* metaObject = targetObject->metaObject();
    auto className = metaObject != nullptr ? QString::fromLatin1(metaObject->className()) : QString();
    if (className.isEmpty()) {
        className = "<unknown>";
    }
    name += QString(" [%1]").arg(className);
    const QPointF widgetTopLeft = tagRect.topLeft();

    // Append top-left position and size
    name += QString(" (tl:%1,%2 size:%3x%4)")
            .arg(qRound(widgetTopLeft.x())).arg(qRound(widgetTopLeft.y()))
            .arg(qRound(tagRect.width())).arg(qRound(tagRect.height()));

    // Show copy confirmation for 3 seconds
    if (QDateTime::currentMSecsSinceEpoch() - lastCopiedTime < 3000 && lastCopiedTag == targetObject) {
        name += " [copied!]";
    }

    // Measure label size and keep it within overlay bounds
    const qreal dpr = pixelRatio();
    const QFontMetricsF fm(font());
    const qreal padding = 2.0;
    QRectF nameRect(0.0, 0.0,
                    qMax(fm.boundingRect(name).width(), fm.horizontalAdvance(name)) + padding * 2.0,
                    qMax(fm.boundingRect(name).height(), fm.height()) + padding * 2.0);
    const qreal canvasWidth = static_cast<qreal>(this->width());
    const qreal canvasHeight = static_cast<qreal>(this->height());
    if (targetObject == activeWindow) {
        nameRect.moveTopLeft(widgetTopLeft + QPointF(2.0, 2.0));
    } else if (widgetTopLeft.y() - nameRect.height() > 0.0) { // Place above if space permits
        nameRect.moveBottomLeft(widgetTopLeft);
    } else if (tagRect.bottom() + nameRect.height() <= canvasHeight) { // Otherwise place below
        nameRect.moveTopLeft(QPointF(widgetTopLeft.x(), tagRect.bottom()));
    } else { // Fall back to inside top-left when both above and below overflow
        nameRect.moveTopLeft(widgetTopLeft + QPointF(2.0, 2.0));
    }
    if (nameRect.right() > canvasWidth) { // Align right edge when overflowing to the right
        nameRect.moveRight(qMin(tagRect.right(), canvasWidth));
    }

    nameRect = alignFillRect(nameRect, dpr);
    painter.fillRect(nameRect, Qt::gray);
    painter.drawText(nameRect, Qt::AlignCenter, name);
}

inline bool ObjectFinderMaskWidget::isActiveWindowChild(const QPointer<QObject>& target) const {
    QWidget* owner = ownerWidgetOf(target);
    if (owner == nullptr || activeWindow.isNull()) {
        return false;
    }
    return owner->window() == activeWindow;
}

inline void ObjectFinderMaskWidget::objectNameCopyToClipboard() {
    if (targetObject.isNull()) {
        return;
    }
    qApp->clipboard()->setText(targetObject->objectName());
    lastCopiedTime = QDateTime::currentMSecsSinceEpoch();
    lastCopiedTag = targetObject;
    update();
}

inline void ObjectFinderMaskWidget::pinToCompare(bool toPin) {
    if (!toPin) {
        compareTargetObject = nullptr;
        update();
    } else {
        if (!targetObject.isNull()) { // Require a valid target
            if (compareTargetObject.isNull()) { // Pin on initial press only
                compareTargetObject = targetObject;
                update();
            }
        }
    }
}

inline void ObjectFinderMaskWidget::switchToParent() {
    if (targetObject.isNull() || targetObject == activeWindow) {
        return;
    }

    QPointer<QObject> parent;
    if (auto* layout = qobject_cast<QLayout*>(targetObject.data())) {
        if (auto* parentLayout = qobject_cast<QLayout*>(layout->parent())) {
            parent = parentLayout;
        } else {
            parent = layout->parentWidget();
        }
    } else if (auto* widget = qobject_cast<QWidget*>(targetObject.data())) {
        QWidget* parentWidget = widget->parentWidget();
        if (parentWidget == widget) {
            parentWidget = nullptr;
        }
        if (parentWidget != nullptr && parentWidget->layout() != nullptr) {
            if (QLayout* containingLayout = findContainingLayout(parentWidget->layout(), widget)) {
                parent = containingLayout;
            }
        }
        if (parent.isNull()) {
            parent = parentWidget;
        }
        QObject* objectParent = widget->parent();
        while (parent.isNull() && objectParent != nullptr) {
            auto* candidateWidget = qobject_cast<QWidget*>(objectParent);
            if (candidateWidget != widget) {
                parent = candidateWidget;
            }
            objectParent = objectParent->parent();
        }
        if (parent.isNull() && widget != activeWindow && widget->window() == activeWindow) {
            parent = activeWindow;
        }
    }

    if (parent.isNull() || !isActiveWindowChild(parent)) {
        return;
    }
    targetObject = parent;
    update();
}

inline ObjectFinderApplication::ObjectFinderApplication(int& argc, char** argv, const QKeySequence& shortcut, const QColor& color)
    : QApplication(argc, argv)
    , findObjectMode(false)
    , activateShortcut(shortcut)
    , parentSwitchShortcut(Qt::Key_Up)
{
    maskWidget = new ObjectFinderMaskWidget;
    maskWidget->setObjectName("_objectFindTool_MaskWidget");
    maskWidget->setVisible(false);
    maskWidget->displayColor = color;
}

inline ObjectFinderApplication::~ObjectFinderApplication() {
    delete maskWidget;
}

inline void ObjectFinderApplication::setShortcut(const QKeySequence& shortcut) {
    activateShortcut = shortcut;
}

inline QKeySequence ObjectFinderApplication::shortcut() const {
    return activateShortcut;
}

inline void ObjectFinderApplication::setParentShortcut(const QKeySequence& shortcut) {
    parentSwitchShortcut = shortcut;
}

inline QKeySequence ObjectFinderApplication::parentShortcut() const {
    return parentSwitchShortcut;
}

inline bool ObjectFinderApplication::matchesShortcut(const QKeyEvent* keyEvent, const QKeySequence& sequence) {
    if (keyEvent == nullptr || sequence.isEmpty()) {
        return false;
    }
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const int combined = sequence[0].toCombined();
#else
    const int combined = sequence[0];
#endif
    const int expectedKey = combined & ~static_cast<int>(Qt::KeyboardModifierMask);
    if (expectedKey == 0 || expectedKey == Qt::Key_unknown) {
        return false;
    }

    const Qt::KeyboardModifiers relevantMask =
        Qt::ShiftModifier | Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier;
    const Qt::KeyboardModifiers expectedMods =
        Qt::KeyboardModifiers(combined & static_cast<int>(Qt::KeyboardModifierMask)) & relevantMask;

    int actualKey = keyEvent->key();
    if (actualKey == Qt::Key_Backtab && expectedKey == Qt::Key_Tab) {
        actualKey = Qt::Key_Tab;
    }
    if (actualKey != expectedKey) {
        return false;
    }

    Qt::KeyboardModifiers actualMods = keyEvent->modifiers() & relevantMask;
    if (expectedKey == Qt::Key_Shift) {
        actualMods &= ~Qt::ShiftModifier;
    } else if (expectedKey == Qt::Key_Control) {
        actualMods &= ~Qt::ControlModifier;
    } else if (expectedKey == Qt::Key_Alt) {
        actualMods &= ~Qt::AltModifier;
    } else if (expectedKey == Qt::Key_Meta) {
        actualMods &= ~Qt::MetaModifier;
    }
    return actualMods == expectedMods;
}

inline bool ObjectFinderApplication::notify(QObject* receiver, QEvent* e) {
    if (maskWidget.isNull()) {
        return QApplication::notify(receiver, e);
    }

    const QEvent::Type eventType = e->type();
    if (eventType == QEvent::KeyPress) {
        auto keyEvent = dynamic_cast<QKeyEvent*>(e);

        // Check inspect-mode toggle shortcut
        if (matchesShortcut(keyEvent, activateShortcut) && !keyEvent->isAutoRepeat()) {
            switchFindMode();
            return true;
        }

        // Handle shortcuts while inspect mode is active
        if (findObjectMode) {
            const Qt::KeyboardModifiers relevantMask =
                Qt::ShiftModifier | Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier;
            if (keyEvent->key() == Qt::Key_C && (keyEvent->modifiers() & relevantMask) == Qt::ControlModifier) {
                maskWidget->objectNameCopyToClipboard();
                return true;
            }
            if (keyEvent->key() == Qt::Key_Alt) {
                maskWidget->pinToCompare(true);
                return true;
            }
            if (matchesShortcut(keyEvent, parentSwitchShortcut) && !keyEvent->isAutoRepeat()) {
                maskWidget->switchToParent();
                return true;
            }
        }

    } else if (eventType == QEvent::KeyRelease) {
        auto keyEvent = dynamic_cast<QKeyEvent*>(e);
        if (findObjectMode && keyEvent->key() == Qt::Key_Alt) {
            maskWidget->pinToCompare(false);
            return true;
        }
    }

    const bool handled = QApplication::notify(receiver, e);

    if (findObjectMode && !maskWidget.isNull() && receiver != maskWidget) { // Sync window and hover state after event dispatch
        if (eventType == QEvent::MouseMove || eventType == QEvent::HoverMove) {
            setFocusWidget();
        } else if (eventType == QEvent::Move || eventType == QEvent::Resize) {
            resizeMaskWidget(receiver);
        } else if (eventType == QEvent::Hide || eventType == QEvent::Close) {
            testActiveWindowClosed(receiver);
        } else if (eventType == QEvent::Show) {
            testActiveWindowChanged(receiver);
        } else if (eventType == QEvent::ActivationChange) {
            testActiveWindowChanged();
        }
    }
    return handled;
}

inline QWidget* ObjectFinderApplication::widgetUnderCursor() const {
    const QPoint globalPos = QCursor::pos();
    if (QWidget* popup = activePopupWidget()) {
        if (popup != maskWidget && popup->isVisible()) {
            const QPoint localPos = popup->mapFromGlobal(globalPos);
            if (popup->rect().contains(localPos)) {
                QWidget* child = popup->childAt(localPos);
                return child != nullptr ? child : popup;
            }
        }
    }
    QWidget* target = widgetAt(globalPos);
    if (target == maskWidget) {
        return nullptr;
    }
    return target;
}

inline QWidget* ObjectFinderApplication::currentHostWindow(const QObject* excluded) const {
    if (QWidget* hovered = widgetUnderCursor()) {
        QWidget* hoveredWindow = hovered->window();
        if (hoveredWindow != nullptr && hoveredWindow != maskWidget && hoveredWindow != excluded && hoveredWindow->isVisible()) {
            return hoveredWindow;
        }
    }
    if (QWidget* popup = activePopupWidget()) {
        if (popup != maskWidget && popup != excluded && popup->isVisible()) {
            return popup;
        }
    }
    if (QWidget* active = activeWindow()) {
        if (active != maskWidget && active != excluded && active->isVisible()) {
            return active;
        }
    }
    return nullptr;
}

inline void ObjectFinderApplication::attachMaskToWindow(QWidget* hostWindow) const {
    if (hostWindow == nullptr || hostWindow == maskWidget || !hostWindow->isVisible()) {
        return;
    }
    const bool windowChanged = (maskWidget->activeWindow != hostWindow);
    if (windowChanged) {
        maskWidget->activeWindow = hostWindow;
        maskWidget->targetObject = nullptr;
        maskWidget->compareTargetObject = nullptr;
    }
    const QRect targetGeo(hostWindow->mapToGlobal(QPoint(0, 0)), hostWindow->size());
    if (maskWidget->geometry() != targetGeo) {
        maskWidget->setGeometry(targetGeo);
    }
    if (findObjectMode) {
        if (!maskWidget->isVisible()) {
            maskWidget->show();
        }
        if (windowChanged ||
            hostWindow->windowFlags().testFlag(Qt::WindowStaysOnTopHint) ||
            hostWindow->windowFlags().testFlag(Qt::Popup)) {
            maskWidget->raise(); // Keep overlay above popup or always-on-top windows
        }
    }
}

inline void ObjectFinderApplication::switchFindMode() {
    findObjectMode = !findObjectMode;

    maskWidget->targetObject = nullptr; // Clear target object
    maskWidget->compareTargetObject = nullptr; // Clear comparison target
    if (findObjectMode) {
        if (QWidget* hostWindow = currentHostWindow()) {
            attachMaskToWindow(hostWindow);
            setFocusWidget();
        } else {
            maskWidget->activeWindow = nullptr;
            maskWidget->hide();
        }
    } else {
        maskWidget->hide();
    }
}

inline void ObjectFinderApplication::setFocusWidget() const {
    QWidget* target = widgetUnderCursor();
    if (target == nullptr) {
        return;
    }
    QWidget* hostWindow = target->window();
    if (hostWindow == nullptr || hostWindow == maskWidget || !hostWindow->isVisible()) {
        return;
    }
    if (maskWidget->activeWindow != hostWindow) {
        attachMaskToWindow(hostWindow);
    }
    if (maskWidget->isActiveWindowChild(target) && maskWidget->targetObject != target) {
        maskWidget->targetObject = target;
        maskWidget->update();
    }
}

inline void ObjectFinderApplication::resizeMaskWidget(QObject* receiver) const {
    if (maskWidget->activeWindow.isNull() || receiver != maskWidget->activeWindow) {
        return;
    }
    attachMaskToWindow(maskWidget->activeWindow);
}

inline void ObjectFinderApplication::testActiveWindowClosed(QObject* receiver) const {
    if (receiver != maskWidget->activeWindow) {
        return;
    }
    maskWidget->targetObject = nullptr;
    maskWidget->compareTargetObject = nullptr;
    if (QWidget* fallbackWindow = currentHostWindow(receiver)) {
        attachMaskToWindow(fallbackWindow);
        setFocusWidget();
    } else {
        maskWidget->activeWindow = nullptr;
        maskWidget->hide();
    }
}

inline void ObjectFinderApplication::testActiveWindowChanged(QObject* receiver) const {
    auto* receiverWidget = qobject_cast<QWidget*>(receiver);
    if (receiverWidget != nullptr && receiverWidget != maskWidget && receiverWidget->isWindow() && receiverWidget->isVisible()) {
        attachMaskToWindow(receiverWidget);
        setFocusWidget();
        return;
    }
    if (QWidget* hostWindow = currentHostWindow()) {
        attachMaskToWindow(hostWindow);
    }
}
