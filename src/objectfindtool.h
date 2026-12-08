#pragma once

#include <qwidget.h>
#include <qapplication.h>
#include <qpointer.h>
#include <qpen.h>

/**
 * 信息标记控件，用于绘制焦点控件信息的控件
 */
class ObjectFinderMaskWidget : public QWidget {
public:
    explicit ObjectFinderMaskWidget(QWidget* parent = nullptr);

protected:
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
    qreal pixelRatio() const;

    QPen createCosmeticPen(Qt::PenStyle style) const;

    QRectF alignStrokeRect(const QRectF& rect, qreal dpr) const;

    QRectF alignFillRect(const QRectF& rect, qreal dpr) const;

    QLineF alignLine(const QLineF& line, qreal dpr) const;

    void drawAlignedRect(QPainter& painter, const QRectF& rect, qreal dpr) const;

    void drawInnerRectDistance(QPainter& painter, const QRectF& r1, const QRectF& r2) const;

    void drawRectDistance(QPainter& painter, const QRectF& compare, const QRectF& target) const;

    void drawControlInfo(QPainter& painter, const QRectF& tagRect) const;

    void drawDistanceLine(QPainter& painter, const QLineF& line, Qt::Orientation orientation) const;

    bool isActiveWindowChild(const QPointer<QWidget>& target) const;

    void objectNameCopyToClipboard();

    void pinToCompare(bool toPin);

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
    void switchFindMode();
    void setFocusWidget() const;
    void resizeMaskWidget() const;
    void testActiveWindowClosed(QObject* receiver) const;
    void testActiveWindowChanged() const;
};
