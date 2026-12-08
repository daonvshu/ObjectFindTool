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
 * 信息标记控件，用于绘制焦点控件信息的控件
 */
class ObjectFinderMaskWidget : public QWidget {
public:
    explicit ObjectFinderMaskWidget(QWidget* parent = nullptr);

protected:
    /**
     * 绘制焦点控件信息
     * @param event
     */
    void paintEvent(QPaintEvent* event) override;

private:
    QPointer<QWidget> activeWindow; //当前激活窗口
    QPointer<QObject> targetObject; //当前焦点对象（控件或布局）
    QPointer<QObject> compareTargetObject; //用于位置比较的对象（控件或布局）
    QColor displayColor; //提示信息显示颜色

    qint64 lastCopiedTime; //最后进行objectName复制的时间戳
    QPointer<QObject> lastCopiedTag; //最后进行objectName复制的对象

    friend class ObjectFinderApplication;

private:
    /**
     * 获取当前绘制设备的DPI缩放比
     * @return 缩放比（至少为1.0）
     */
    qreal pixelRatio() const;

    /**
     * 获取目标对象对应的线条样式（控件用点线，布局用虚线）
     * @param target 目标对象
     * @return 线条样式
     */
    Qt::PenStyle targetPenStyle(const QPointer<QObject>& target) const;

    /**
     * 获取目标对象所属的控件（控件返回自身，布局返回其宿主控件）
     * @param target 目标对象
     * @return 所属控件指针
     */
    QWidget* ownerWidgetOf(const QPointer<QObject>& target) const;

    /**
     * 获取目标对象在当前激活窗口坐标系中的矩形区域
     * @param target 目标对象
     * @param rect 输出矩形区域
     * @return 是否成功获取
     */
    bool targetRectInActiveWindow(const QPointer<QObject>& target, QRectF& rect) const;

    /**
     * 递归查找直接包含指定控件的最内层布局
     * @param layout 起始布局
     * @param widget 目标控件
     * @return 包含该控件的布局指针，未找到返回nullptr
     */
    QLayout* findContainingLayout(QLayout* layout, const QWidget* widget) const;

    /**
     * 创建与DPI适配的1物理像素画笔
     * @param style 线条样式
     * @return 1物理像素宽的画笔
     */
    QPen createCosmeticPen(Qt::PenStyle style) const;

    /**
     * 将矩形边框坐标对齐到物理像素网格
     * @param rect 逻辑坐标矩形
     * @param dpr 设备像素比
     * @return 对齐后的逻辑坐标矩形
     */
    QRectF alignStrokeRect(const QRectF& rect, qreal dpr) const;

    /**
     * 将填充矩形对齐到物理像素网格
     * @param rect 逻辑坐标矩形
     * @param dpr 设备像素比
     * @return 对齐后的逻辑坐标矩形
     */
    QRectF alignFillRect(const QRectF& rect, qreal dpr) const;

    /**
     * 将线段端点对齐到物理像素网格
     * @param line 逻辑坐标线段
     * @param dpr 设备像素比
     * @return 对齐后的逻辑坐标线段
     */
    QLineF alignLine(const QLineF& line, qreal dpr) const;

    /**
     * 按物理像素对齐绘制矩形边框
     * @param painter
     * @param rect 逻辑坐标矩形
     * @param dpr 设备像素比
     */
    void drawAlignedRect(QPainter& painter, const QRectF& rect, qreal dpr) const;

    /**
     * 绘制矩形相交时之间的距离
     * @param painter
     * @param r1
     * @param r2
     */
    void drawInnerRectDistance(QPainter& painter, const QRectF& r1, const QRectF& r2) const;

    /**
     * 绘制两个矩形之间的距离
     * @param painter
     * @param compare
     * @param target
     */
    void drawRectDistance(QPainter& painter, const QRectF& compare, const QRectF& target) const;

    /**
     * 绘制控件信息
     * @param painter
     * @param tagRect 控件位置
     */
    void drawControlInfo(QPainter& painter, const QRectF& tagRect) const;

    /**
     * 绘制相对距离线
     * @param painter
     * @param line
     * @param orientation 垂直线还是水平线
     */
    void drawDistanceLine(QPainter& painter, const QLineF& line, Qt::Orientation orientation) const;

    /**
     * 检查目标对象是否属于当前激活窗口
     * @param target 目标对象
     * @return 是否属于当前激活窗口
     */
    bool isActiveWindowChild(const QPointer<QObject>& target) const;

    /**
     * 复制焦点对象名到粘贴板，并刷新提示信息
     */
    void objectNameCopyToClipboard();

    /**
     * 固定当前焦点对象位置，用于比较下一个对象的相对位置
     */
    void pinToCompare(bool toPin);

    /**
     * 切换当前焦点对象到父布局或父控件
     */
    void switchToParent();
};

/**
 * 焦点控件查找类，根据鼠标位置实时查找当前位置的控件
 */
class ObjectFinderApplication : public QApplication {
public:
    explicit ObjectFinderApplication(int& argc, char** argv, const QKeySequence& shortcut = QKeySequence(Qt::Key_F2), const QColor& color = Qt::red);
    ~ObjectFinderApplication() override;

    /**
     * 设置开启/关闭查找模式的快捷键（支持单键与组合键）
     * @param shortcut 快捷键序列（默认为F2，传入空QKeySequence可禁用）
     */
    void setShortcut(const QKeySequence& shortcut);

    /**
     * 获取当前开启/关闭查找模式的快捷键
     * @return 快捷键序列
     */
    QKeySequence shortcut() const;

    /**
     * 设置切换到父对象的快捷键（支持单键、单独修饰键与组合键）
     * @param shortcut 快捷键序列（默认为Up，传入空QKeySequence可禁用）
     */
    void setParentShortcut(const QKeySequence& shortcut);

    /**
     * 获取当前切换到父对象的快捷键
     * @return 快捷键序列
     */
    QKeySequence parentShortcut() const;

protected:
    bool notify(QObject*, QEvent*) override;

private:
    Q_DISABLE_COPY(ObjectFinderApplication)

private:
    QPointer<ObjectFinderMaskWidget> maskWidget; //用于提示信息绘制

    bool findObjectMode; //是否开启了查找模式

    QKeySequence activateShortcut; //查找模式开启快捷键

    QKeySequence parentSwitchShortcut; //切换父对象快捷键

private:
    /**
     * 判断按键事件是否匹配指定快捷键（兼容单键、组合键与单独修饰键）
     * @param keyEvent 按键事件
     * @param sequence 目标快捷键序列
     * @return 是否匹配
     */
    static bool matchesShortcut(const QKeyEvent* keyEvent, const QKeySequence& sequence);

    /**
     * 获取当前鼠标位置下的控件（优先检查当前打开的Popup窗口）
     * @return 命中的控件指针，未命中返回nullptr
     */
    QWidget* widgetUnderCursor() const;

    /**
     * 获取当前应附着遮罩层的顶层宿主窗口（支持Popup与普通窗口）
     * @param excluded 排除的窗口指针（如正在关闭/隐藏的窗口）
     * @return 顶层宿主窗口指针
     */
    QWidget* currentHostWindow(const QObject* excluded = nullptr) const;

    /**
     * 将遮罩层附着并同步到指定顶层宿主窗口
     * @param hostWindow 顶层宿主窗口
     */
    void attachMaskToWindow(QWidget* hostWindow) const;

    /**
     * 切换查找模式，如果开启查找，将提示控件设置到当前宿主顶层窗口位置和大小
     */
    void switchFindMode();

    /**
     * 鼠标移动时，切换焦点控件到鼠标当前位置控件
     */
    void setFocusWidget() const;

    /**
     * 宿主窗口发生移动和大小变化时，重新设置提示控件大小
     * @param receiver 发生变化的窗口对象
     */
    void resizeMaskWidget(QObject* receiver) const;

    /**
     * 如果当前宿主窗口关闭或隐藏，清除标记并回退到其他可见宿主窗口
     * @param receiver 关闭或隐藏的窗口对象
     */
    void testActiveWindowClosed(QObject* receiver) const;

    /**
     * 顶层窗口显示或激活变化时，重置提示控件位置并保持置顶
     * @param receiver 触发事件的窗口对象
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
    //Tool类型 + 无边框 + 透明 + 置顶显示 + 不抢焦点 + 鼠标事件穿透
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

        //绘制目标对象相对顶级父控件位置（控件用点线，布局用虚线）
        painter.setPen(createCosmeticPen(targetPenStyle(targetObject)));
        drawAlignedRect(painter, tagRect, dpr);

        //绘制顶级父控件在当前屏幕上的位置
        painter.setPen(createCosmeticPen(Qt::DotLine));
        const QRectF parentRect(activeWindow->rect());
        drawAlignedRect(painter, parentRect, dpr);

        if (!compareTargetObject.isNull() && isActiveWindowChild(compareTargetObject)) {
            QRectF compareRect;
            if (targetRectInActiveWindow(compareTargetObject, compareRect)) {
                painter.setPen(createCosmeticPen(targetPenStyle(compareTargetObject)));
                drawAlignedRect(painter, compareRect, dpr);

                if (compareTargetObject != targetObject) { //位置比较
                    painter.setPen(createCosmeticPen(Qt::DotLine));
                    if (compareRect.contains(tagRect) || tagRect.contains(compareRect)) { //位置相交
                        drawInnerRectDistance(painter, compareRect, tagRect);
                    } else {
                        drawRectDistance(painter, compareRect, tagRect);
                    }
                }
            }
        }

        if (compareTargetObject.isNull()) { //比较模式下不绘制提示信息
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

    //测试x轴方向
    const qreal baseX1 = compare.left();
    const qreal baseX2 = compare.right();
    const qreal baseY1 = compare.top();
    const qreal baseY2 = compare.bottom();

    const qreal testX1 = target.left();
    const qreal testX2 = target.right();
    const qreal testY1 = target.top();
    const qreal testY2 = target.bottom();

    QLineF lineX1, lineX2, lineY1, lineY2;
    QList<QLineF> assistLines; //辅助线

    //添加Y方向辅助线
    const auto appendAssistLine = [&](const QPointF& testPoint, const QRectF& rect, Qt::Orientation orientation) {
        if (orientation == Qt::Horizontal) { //水平辅助线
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

    if (baseX1 >= testX2) { //左边
        if (baseX1 > testX2) {
            //x设置为两个端点x，y设置为compare中心
            const qreal y = compare.center().y();
            lineX1.setLine(testX2, y, baseX1, y);
            //测试是否需要垂直辅助线
            appendAssistLine(lineX1.p1(), target, Qt::Vertical);
        }

    } else if (baseX2 <= testX1) { //右边
        if (baseX2 < testX1) {
            const qreal y = compare.center().y();
            lineX2.setLine(testX1, y, baseX2, y);
            //测试是否需要垂直辅助线
            appendAssistLine(lineX2.p1(), target, Qt::Vertical);
        }

    } else { //其他情况

        //判断左边距离线位置
        if (testX1 < baseX1) { //左端点在左边，y为compare中心
            const qreal y = compare.center().y();
            lineX1.setLine(testX1, y, baseX1, y);

            //测试是否需要垂直辅助线
            appendAssistLine(lineX1.p1(), target, Qt::Vertical);

        } else if (testX1 > baseX1) { //左端点在右边，y为target中心
            const qreal y = target.center().y();
            lineX1.setLine(baseX1, y, testX1, y);

            //测试是否需要垂直辅助线
            appendAssistLine(lineX1.p1(), compare, Qt::Vertical);

        } //x1坐标相同，不绘制左边距离

        //判断右边距离线位置，与左边同理
        if (testX2 < baseX2) {
            const qreal y = target.center().y();
            lineX2.setLine(baseX2, y, testX2, y);

            //测试是否需要垂直辅助线
            appendAssistLine(lineX2.p1(), compare, Qt::Vertical);

        } else if (testX2 > baseX2) {
            const qreal y = compare.center().y();
            lineX2.setLine(testX2, y, baseX2, y);

            //测试是否需要垂直辅助线
            appendAssistLine(lineX2.p1(), target, Qt::Vertical);

        } //x2坐标相同，不绘制右边距离
    }

    if (baseY1 >= testY2) { //上边
        if (baseY1 > testY2) {
            //y设置为两个端点y，x设置为compare中心
            const qreal x = compare.center().x();
            lineY1.setLine(x, testY2, x, baseY1);
            //测试是否需要水平辅助线
            appendAssistLine(lineY1.p1(), target, Qt::Horizontal);
        }

    } else if (baseY2 <= testY1) { //下边
        if (baseY2 < testY1) {
            const qreal x = compare.center().x();
            lineY2.setLine(x, testY1, x, baseY2);
            //测试是否需要水平辅助线
            appendAssistLine(lineY2.p1(), target, Qt::Horizontal);
        }

    } else { //其他情况

        //判断上边距离线位置
        if (testY1 < baseY1) {
            const qreal x = compare.center().x();
            lineY1.setLine(x, testY1, x, baseY1);

            //测试是否需要水平辅助线
            appendAssistLine(lineY1.p1(), target, Qt::Horizontal);

        } else if (testY1 > baseY1) {
            const qreal x = target.center().x();
            lineY1.setLine(x, baseY1, x, testY1);

            //测试是否需要水平辅助线
            appendAssistLine(lineY1.p1(), compare, Qt::Horizontal);

        } //y1坐标相同，不绘制左边距离

        //判断下边距离线位置，与上边同理
        if (testY2 < baseY2) {
            const qreal x = target.center().x();
            lineY2.setLine(x, baseY2, x, testY2);

            //测试是否需要水平辅助线
            appendAssistLine(lineY2.p1(), compare, Qt::Horizontal);

        } else if (testY2 > baseY2) {
            const qreal x = compare.center().x();
            lineY2.setLine(x, testY2, x, baseY2);

            //测试是否需要水平辅助线
            appendAssistLine(lineY2.p1(), target, Qt::Horizontal);

        } //y2坐标相同，不绘制右边距离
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
    //绘制线
    painter.drawLine(drawLine);
    //绘制端点
    const bool isHorizontal = orientation == Qt::Horizontal;
    painter.save();
    auto pen = painter.pen();
    pen.setStyle(Qt::SolidLine);
    painter.setPen(pen);
    const qreal tickHalf = static_cast<qreal>(qMax(1, qRound(3.0 * dpr))) / dpr;
    if (isHorizontal) { //水平线绘制垂直上下3px端点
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
    //绘制距离文字
    const int distance = qRound(isHorizontal ? qAbs(line.p1().x() - line.p2().x()) : qAbs(line.p1().y() - line.p2().y()));
    const auto distanceName = QString::number(distance);
    const QFontMetricsF fm(font());
    const qreal padding = 2.0;
    QRectF textRect(0.0, 0.0,
                    qMax(fm.boundingRect(distanceName).width(), fm.horizontalAdvance(distanceName)) + padding * 2.0,
                    qMax(fm.boundingRect(distanceName).height(), fm.height()) + padding * 2.0);
    const qreal canvasWidth = static_cast<qreal>(this->width());
    const qreal canvasHeight = static_cast<qreal>(this->height());

    if (isHorizontal) { //水平方向上，在线中间绘制
        qreal left = drawLine.center().x() - textRect.width() / 2.0;
        left = qMax<qreal>(left, 0.0);
        if (left + textRect.width() > canvasWidth) { //超出右边界对齐右边
            textRect.moveRight(canvasWidth);
        } else {
            textRect.moveLeft(left);
        }

        const qreal centerY = drawLine.p1().y();
        if (centerY - textRect.height() > 0.0) { //上方空间足够
            textRect.moveBottom(centerY);
        } else {
            textRect.moveTop(centerY);
        }
    } else {
        qreal top = drawLine.center().y() - textRect.height() / 2.0;
        top = qMax<qreal>(top, 0.0);
        if (top + textRect.height() > canvasHeight) { //超出下边界对齐下边
            textRect.moveBottom(canvasHeight);
        } else {
            textRect.moveTop(top);
        }

        const qreal centerX = drawLine.p1().x();
        if (centerX + textRect.width() < canvasWidth) { //右边空间足够
            textRect.moveLeft(centerX);
        } else {
            textRect.moveRight(centerX);
        }
    }

    textRect = alignFillRect(textRect, dpr);
    painter.fillRect(textRect, Qt::gray); //背景灰色
    painter.drawText(textRect, Qt::AlignCenter, distanceName); //区域居中绘制提示信息
}

inline void ObjectFinderMaskWidget::drawControlInfo(QPainter& painter, const QRectF& tagRect) const {
    //绘制对象名、类名和大小信息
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

    //左上角位置和对象大小
    name += QString(" (tl:%1,%2 size:%3x%4)")
            .arg(qRound(widgetTopLeft.x())).arg(qRound(widgetTopLeft.y()))
            .arg(qRound(tagRect.width())).arg(qRound(tagRect.height()));

    //3s内进行了复制，加上一个提示信息
    if (QDateTime::currentMSecsSinceEpoch() - lastCopiedTime < 3000 && lastCopiedTag == targetObject) {
        name += " [copied!]";
    }

    //测量绘制提示信息需要的大小，如果超出绘制边界，将其移动到绘制区域内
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
    } else if (widgetTopLeft.y() - nameRect.height() > 0.0) { //检测上方是否有足够空间绘制
        nameRect.moveBottomLeft(widgetTopLeft);
    } else if (tagRect.bottom() + nameRect.height() <= canvasHeight) { //上方不够移动到下方绘制
        nameRect.moveTopLeft(QPointF(widgetTopLeft.x(), tagRect.bottom()));
    } else { //上下空间都不足时绘制在目标内部左上角
        nameRect.moveTopLeft(widgetTopLeft + QPointF(2.0, 2.0));
    }
    if (nameRect.right() > canvasWidth) { //如果右方没有足够空间绘制，则对齐到控件右边绘制
        nameRect.moveRight(qMin(tagRect.right(), canvasWidth));
    }

    nameRect = alignFillRect(nameRect, dpr);
    painter.fillRect(nameRect, Qt::gray); //背景灰色
    painter.drawText(nameRect, Qt::AlignCenter, name); //区域居中绘制提示信息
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
        if (!targetObject.isNull()) { //前提是当前位置有焦点对象
            if (compareTargetObject.isNull()) { //只管第一次标记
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

        //检查是否激活快捷键
        if (matchesShortcut(keyEvent, activateShortcut) && !keyEvent->isAutoRepeat()) {
            switchFindMode();
            return true;
        }

        //ctrl+c复制焦点控件对象名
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

    if (findObjectMode && !maskWidget.isNull() && receiver != maskWidget) { //在事件分发完成后同步窗口和悬停状态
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
            maskWidget->raise(); //Popup或置顶窗口打开/切换时，拉起遮罩层到顶层
        }
    }
}

inline void ObjectFinderApplication::switchFindMode() {
    findObjectMode = !findObjectMode;

    maskWidget->targetObject = nullptr; //清除焦点对象
    maskWidget->compareTargetObject = nullptr; //清除比较对象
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
