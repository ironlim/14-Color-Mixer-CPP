#ifndef COLORMIXERAPP_H
#define COLORMIXERAPP_H

#include <QtWidgets/QWidget>
#include <QtWidgets/QSlider>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QDialog>
#include <QtGui/QColor>
#include <QtCore/QVector>
#include <QtCore/QParallelAnimationGroup>

class QMouseEvent;

class ColorMixerApp : public QWidget {
    Q_OBJECT

public:
    ColorMixerApp(QWidget *parent = nullptr);
    ~ColorMixerApp();

protected:
    void mousePressEvent(QMouseEvent *event) override;

private slots:
    void updateColors();
    void showAboutDialog();
    void openInstagram();

private:
    void initUI();
    void copyColorAndAnimate();

    struct ColorData {
        QString name;
        QColor color;
    };

    QVector<ColorData> m_colorData;
    QVector<QSlider*> m_sliders;
    QVector<QLabel*> m_hexLabels;

    QLabel* m_copyPromptLabel;
    QLabel* m_mixedHexLabel;
    QLabel* m_bgTextLabel;
    QPushButton* m_aboutButton;
    QPushButton* m_instaButton;
    QParallelAnimationGroup* m_animGroup;
};

#endif