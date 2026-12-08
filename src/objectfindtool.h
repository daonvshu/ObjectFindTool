#pragma once

#include <QApplication>
#include <QClipboard>
#include <QCursor>
#include <QDateTime>
#include <QEvent>
#include <QFontMetricsF>
#include <QKeyEvent>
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
    QPointer<QWidget> targetWidget; //当前焦点控件
    QPointer<QWidget> compareTargetWidget; //用于位置比较的控件
    QColor displayColor; //提示信息显示颜色

    qint64 lastCopiedTime; //最后进行objectName复制的时间戳
    QPointer<QWidget> lastCopiedTag; //最后进行objectName复制的控件对象

    friend class ObjectFinderApplication;

private:
    /**
     * 获取当前绘制设备的DPI缩放比
     * @return 缩放比（至少为1.0）
     */
    qreal pixelRatio() const;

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
     * 检查是否是当前激活窗口的子控件
     * @return 顶级父控件对象指针
     */
    bool isActiveWindowChild(const QPointer<QWidget>& target) const;

    /**
     * 复制焦点控件对象名到粘贴板，并刷新提示信息
     */
    void objectNameCopyToClipboard();

    /**
     * 固定当前焦点控件位置，用于比较下一个控件的相对位置
     */
    void pinToCompare(bool toPin);

    /**
     * 切换当前焦点控件到父控件
     */
    void switchToParentWidget();
};

/**
 * 焦点控件查找类，根据鼠标位置实时查找当前位置的控件
 */
class ObjectFinderApplication : public QApplication {
public:
    explicit ObjectFinderApplication(int& argc, char** argv, const Qt::Key& shortcut = Qt::Key_F2, const QColor& color = Qt::red);
    ~ObjectFinderApplication() override;

protected:
    bool notify(QObject*, QEvent*) override;

private:
    Q_DISABLE_COPY(ObjectFinderApplication)

private:
    QPointer<ObjectFinderMaskWidget> maskWidget; //用于提示信息绘制

    bool findObjectMode; //是否开启了查找模式

    Qt::Key shortcut; //查找模式开启快捷键

private:
    /**
     * 切换查找模式，如果开启查找，将提示控件设置到当前激活顶级窗口位置和大小
     */
    void switchFindMode();

    /**
     * 鼠标移动时，切换焦点控件到鼠标当前位置控件
     */
    void setFocusWidget() const;

    /**
     * 窗口发生移动和大小变化，重新设置提示控件大小
     */
    void resizeMaskWidget() const;

    /**
     * 如果当前窗口关闭，提示控件清除标记
     * @param receiver
     */
    void testActiveWindowClosed(QObject* receiver) const;

    /**
     * 激活窗口发生变化，重置提示控件位置
     */
    void testActiveWindowChanged() const;
};

inline ObjectFinderMaskWidget::ObjectFinderMaskWidget(QWidget* parent)
    : QWidget(parent)
    , activeWindow(nullptr)
    , targetWidget(nullptr)
    , compareTargetWidget(nullptr)
    , lastCopiedTime(0)
    , lastCopiedTag(nullptr)
{
    //Tool类型 + 无边框 + 透明 + 置顶显示 + 鼠标事件穿透
    setWindowFlags(Qt::Tool | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_AlwaysStackOnTop);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_TransparentForMouseEvents);
}

inline qreal ObjectFinderMaskWidget::pixelRatio() const {
    return qMax<qreal>(1.0, devicePixelRatioF());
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

    if (!targetWidget.isNull() && isActiveWindowChild(targetWidget)) {
        const qreal dpr = pixelRatio();
        painter.setPen(createCosmeticPen(Qt::DotLine)); //用1物理像素虚线绘制焦点控件位置

        //绘制目标控件相对顶级父控件位置
        const QPointF widgetTopLeft(targetWidget->mapTo(activeWindow, QPoint(0, 0)));
        QRectF tagRect(targetWidget->rect());
        tagRect.moveTopLeft(widgetTopLeft);
        drawAlignedRect(painter, tagRect, dpr);

        //绘制顶级父控件在当前屏幕上的位置
        const QRectF parentRect(activeWindow->rect());
        drawAlignedRect(painter, parentRect, dpr);

        if (!compareTargetWidget.isNull() && isActiveWindowChild(compareTargetWidget)) {
            QRectF compareRect(compareTargetWidget->rect());
            compareRect.moveTopLeft(QPointF(compareTargetWidget->mapTo(activeWindow, QPoint(0, 0))));
            drawAlignedRect(painter, compareRect, dpr);

            if (compareTargetWidget != targetWidget) { //位置比较
                if (compareRect.contains(tagRect) || tagRect.contains(compareRect)) { //位置相交
                    drawInnerRectDistance(painter, compareRect, tagRect);
                } else {
                    drawRectDistance(painter, compareRect, tagRect);
                }
            }
        }

        if (compareTargetWidget.isNull()) { //比较模式下不绘制提示信息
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
    auto name = targetWidget->objectName();
    if (name.isEmpty()) {
        name = "<empty>";
    }
    const auto* metaObject = targetWidget->metaObject();
    auto className = metaObject != nullptr ? QString::fromLatin1(metaObject->className()) : QString();
    if (className.isEmpty()) {
        className = "<unknown>";
    }
    name += QString(" [%1]").arg(className);
    const QPointF widgetTopLeft = tagRect.topLeft();

    //左上角位置和控件大小
    name += QString(" (tl:%1,%2 size:%3x%4)")
            .arg(qRound(widgetTopLeft.x())).arg(qRound(widgetTopLeft.y()))
            .arg(qRound(tagRect.width())).arg(qRound(tagRect.height()));

    //3s内进行了复制，加上一个提示信息
    if (QDateTime::currentMSecsSinceEpoch() - lastCopiedTime < 3000 && lastCopiedTag == targetWidget) {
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
    if (targetWidget == activeWindow) {
        nameRect.moveTopLeft(widgetTopLeft + QPointF(2.0, 2.0));
    } else if (widgetTopLeft.y() - nameRect.height() > 0.0) { //检测上方是否有足够空间绘制
        nameRect.moveBottomLeft(widgetTopLeft);
    } else { //上方不够移动到下方绘制
        nameRect.moveTopLeft(QPointF(widgetTopLeft.x(), tagRect.bottom()));
    }
    if (nameRect.right() > canvasWidth) { //如果右方没有足够空间绘制，则对齐到控件右边绘制
        nameRect.moveRight(qMin(tagRect.right(), canvasWidth));
    }

    nameRect = alignFillRect(nameRect, dpr);
    painter.fillRect(nameRect, Qt::gray); //背景灰色
    painter.drawText(nameRect, Qt::AlignCenter, name); //区域居中绘制提示信息
}

inline bool ObjectFinderMaskWidget::isActiveWindowChild(const QPointer<QWidget>& target) const {
    if (target.isNull() || activeWindow.isNull()) {
        return false;
    }
    if (target == activeWindow) {
        return true;
    }
    QWidget* parent = target.data();
    while (parent->parentWidget() != nullptr) {
        parent = parent->parentWidget();
        if (parent == activeWindow) {
            return true;
        }
    }
    return false;
}

inline void ObjectFinderMaskWidget::objectNameCopyToClipboard() {
    if (targetWidget.isNull()) {
        return;
    }
    qApp->clipboard()->setText(targetWidget->objectName());
    lastCopiedTime = QDateTime::currentMSecsSinceEpoch();
    lastCopiedTag = targetWidget;
    update();
}

inline void ObjectFinderMaskWidget::pinToCompare(bool toPin) {
    if (!toPin) {
        compareTargetWidget = nullptr;
        update();
    } else {
        if (!targetWidget.isNull()) { //前提是当前位置有焦点控件
            if (compareTargetWidget.isNull()) { //只管第一次标记
                compareTargetWidget = targetWidget;
                update();
            }
        }
    }
}

inline void ObjectFinderMaskWidget::switchToParentWidget() {
    if (targetWidget.isNull()) {
        return;
    }
    QPointer<QWidget> parent = targetWidget->parentWidget();
    if (parent == targetWidget) {
        parent = nullptr;
    }
    QObject* objectParent = targetWidget->parent();
    while (parent.isNull() && objectParent != nullptr) {
        auto parentWidget = qobject_cast<QWidget*>(objectParent);
        if (parentWidget != targetWidget) {
            parent = parentWidget;
        }
        objectParent = objectParent->parent();
    }
    if (parent.isNull() && targetWidget != activeWindow && targetWidget->window() == activeWindow) {
        parent = activeWindow;
    }
    if (parent.isNull() || !isActiveWindowChild(parent)) {
        return;
    }
    targetWidget = parent;
    update();
}

inline ObjectFinderApplication::ObjectFinderApplication(int& argc, char** argv, const Qt::Key& shortcut, const QColor& color)
    : QApplication(argc, argv)
    , findObjectMode(false)
    , shortcut(shortcut)
{
    maskWidget = new ObjectFinderMaskWidget;
    maskWidget->setObjectName("_objectFindTool_MaskWidget");
    maskWidget->setVisible(false);
    maskWidget->displayColor = color;
}

inline ObjectFinderApplication::~ObjectFinderApplication() {
    delete maskWidget;
}

inline bool ObjectFinderApplication::notify(QObject* receiver, QEvent* e) {
    if (e->type() == QEvent::KeyPress) {
        auto keyEvent = dynamic_cast<QKeyEvent*>(e);

        //检查是否激活快捷键
        if (keyEvent->key() == shortcut) {
            switchFindMode();
            return true;
        }

        //ctrl+c复制焦点控件对象名
        if (findObjectMode) {
            if (keyEvent->key() == Qt::Key_C && keyEvent->modifiers() & Qt::ControlModifier) {
                maskWidget->objectNameCopyToClipboard();
            }

            if (keyEvent->key() == Qt::Key_Alt) {
                maskWidget->pinToCompare(true);
            }

            if (keyEvent->key() == Qt::Key_Shift && !keyEvent->isAutoRepeat()) {
                maskWidget->switchToParentWidget();
                return true;
            }
        }

    } else if (e->type() == QEvent::KeyRelease) {
        auto keyEvent = dynamic_cast<QKeyEvent*>(e);
        if (findObjectMode) {
            if (keyEvent->key() == Qt::Key_Alt) {
                maskWidget->pinToCompare(false);
            }
        }

    } else {
        if (findObjectMode) { //检查窗口和鼠标事件
            if (e->type() == QEvent::MouseMove) {
                setFocusWidget();
            } else if (e->type() == QEvent::Move || e->type() == QEvent::Resize) {
                resizeMaskWidget();
            } else if (e->type() == QEvent::Close) {
                testActiveWindowClosed(receiver);
            } else if (e->type() == QEvent::ActivationChange) {
                testActiveWindowChanged();
            }
        }
    }
    return QApplication::notify(receiver, e);
}

inline void ObjectFinderApplication::switchFindMode() {
    findObjectMode = !findObjectMode;

    if (findObjectMode) {
        auto curWidget = activeWindow();
        maskWidget->activeWindow = curWidget;
        maskWidget->setGeometry(curWidget->geometry()); //设置标记控件到当前主窗口大小
    }
    maskWidget->targetWidget = nullptr; //清除焦点控件
    maskWidget->setVisible(findObjectMode);
}

inline void ObjectFinderApplication::setFocusWidget() const {
    QPointer<QWidget> target = widgetAt(QCursor::pos());
    if (maskWidget->isActiveWindowChild(target)) {
        maskWidget->targetWidget = target;
        maskWidget->update();
    }
}

inline void ObjectFinderApplication::resizeMaskWidget() const {
    auto curWidget = activeWindow();
    if (curWidget != nullptr) {
        maskWidget->setGeometry(curWidget->geometry());
    }
}

inline void ObjectFinderApplication::testActiveWindowClosed(QObject* receiver) const {
    if (receiver == maskWidget->activeWindow) {
        maskWidget->targetWidget = nullptr;
        maskWidget->update();
    }
}

inline void ObjectFinderApplication::testActiveWindowChanged() const {
    auto curWidget = activeWindow();
    if (curWidget != nullptr && curWidget->objectName() != maskWidget->objectName()) {
        maskWidget->activeWindow = curWidget;
        maskWidget->setGeometry(curWidget->geometry());
        if (curWidget->windowFlags().testFlag(Qt::WindowStaysOnTopHint)) {
            maskWidget->raise(); //提示窗口具有置顶属性，再次拉起提示控件到顶层
        }
    }
}
