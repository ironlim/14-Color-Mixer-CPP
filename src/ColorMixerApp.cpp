#include "ColorMixerApp.h"
#include <QtWidgets/QVBoxLayout>
#include <QtGui/QFont>
#include <QtGui/QClipboard>
#include <QtGui/QDesktopServices>
#include <QtCore/QUrl>
#include <QtCore/QPropertyAnimation>
#include <QtCore/QEasingCurve>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGraphicsOpacityEffect>
#include <QtGui/QMouseEvent>

ColorMixerApp::ColorMixerApp(QWidget *parent)
    : QWidget(parent), m_animGroup(nullptr) {
    initUI();
}

ColorMixerApp::~ColorMixerApp() {
    // Qt 的父子对象模型会自动处理大部分内存释放
}

void ColorMixerApp::initUI() {
    setWindowTitle("14-Color Mixer");
    setGeometry(100, 100, 1100, 800);

    setAutoFillBackground(true);
    QPalette pal = palette();
    pal.setColor(QPalette::Window, QColor("#D3D3D3"));
    setPalette(pal);

    m_colorData = {
        {"Red",          QColor("#FF0000")},
        {"Orange",       QColor("#FF8000")},
        {"Yellow",       QColor("#FFFF00")},
        {"Yellow-Green", QColor("#80FF00")},
        {"Green",        QColor("#00FF00")},
        {"Teal",         QColor("#00FF80")},
        {"Cyan",         QColor("#00FFFF")},
        {"Blue",         QColor("#0000FF")},
        {"Indigo",       QColor("#4A0082")},
        {"Purple",       QColor("#800080")},
        {"Pink",         QColor("#FFC0CB")},
        {"Brown",        QColor("#964B00")},
        {"Gray",         QColor("#808080")},
        {"Black",        QColor("#000000")}
    };

    int y_pos = 50;
    QFont font;
    font.setPointSize(16);

    for (const auto& data : m_colorData) {
        QLabel* label = new QLabel(data.name, this);
        label->setFont(font);
        label->setGeometry(256, y_pos, 140, 30);

        QSlider* slider = new QSlider(Qt::Horizontal, this);
        slider->setGeometry(50, y_pos, 200, 30);
        slider->setRange(0, 100);
        slider->setValue(0);
        connect(slider, &QSlider::valueChanged, this, &ColorMixerApp::updateColors);
        m_sliders.append(slider);

        QLabel* hex_label = new QLabel("", this);
        hex_label->setFont(font);
        hex_label->setGeometry(420, y_pos, 100, 30);
        m_hexLabels.append(hex_label);

        y_pos += 50;
    }

    m_copyPromptLabel = new QLabel("Click the color code below to copy", this);
    QFont font_prompt("Arial", 12);
    font_prompt.setItalic(true);
    m_copyPromptLabel->setFont(font_prompt);
    QPalette prompt_pal = m_copyPromptLabel->palette();
    prompt_pal.setColor(QPalette::WindowText, QColor("dimgray"));
    m_copyPromptLabel->setPalette(prompt_pal);
    m_copyPromptLabel->adjustSize();
    int prompt_x = 487 + (300 - m_copyPromptLabel->width()) / 2;
    int prompt_y = 670 - m_copyPromptLabel->height() - 5;
    m_copyPromptLabel->move(prompt_x, prompt_y);

    m_mixedHexLabel = new QLabel("#D3D3D3", this);
    QFont font_hex("Courier", 24, QFont::Bold);
    m_mixedHexLabel->setFont(font_hex);
    m_mixedHexLabel->setGeometry(487, 670, 300, 40);
    m_mixedHexLabel->setToolTip("Click to copy color code");

    m_bgTextLabel = new QLabel("14-Color Mixer", this);
    QFont font_bg("Courier", 30, QFont::Bold, true);
    m_bgTextLabel->setFont(font_bg);
    m_bgTextLabel->setGeometry(487, 730, 400, 50);

    m_aboutButton = new QPushButton("About", this);
    m_aboutButton->setGeometry(926, 16, 100, 30);
    connect(m_aboutButton, &QPushButton::clicked, this, &ColorMixerApp::showAboutDialog);

    m_instaButton = new QPushButton("Instagram", this);
    m_instaButton->setGeometry(810, 16, 100, 30);
    connect(m_instaButton, &QPushButton::clicked, this, &ColorMixerApp::openInstagram);

    updateColors();
}

void ColorMixerApp::mousePressEvent(QMouseEvent *event) {
    if (m_mixedHexLabel->geometry().contains(event->pos())) {
        copyColorAndAnimate();
    } else {
        QWidget::mousePressEvent(event);
    }
}

void ColorMixerApp::copyColorAndAnimate() {
    QApplication::clipboard()->setText(m_mixedHexLabel->text());

    QLabel* copied_label = new QLabel("Copied!", this);
    copied_label->setFont(QFont("Arial", 12, QFont::Bold));
    QPalette pal = copied_label->palette();
    pal.setColor(QPalette::WindowText, QColor(Qt::darkGreen));
    copied_label->setPalette(pal);
    copied_label->setAttribute(Qt::WA_TranslucentBackground);
    copied_label->adjustSize();

    QPoint start_pos = m_mixedHexLabel->pos();
    int x_pos = start_pos.x() + (m_mixedHexLabel->width() - copied_label->width()) / 2;
    int y_pos = start_pos.y() - copied_label->height();
    copied_label->move(x_pos, y_pos);
    copied_label->show();

    QGraphicsOpacityEffect* opacity_effect = new QGraphicsOpacityEffect(copied_label);
    copied_label->setGraphicsEffect(opacity_effect);

    QPropertyAnimation* pos_anim = new QPropertyAnimation(copied_label, "pos", this);
    pos_anim->setDuration(1200);
    pos_anim->setStartValue(copied_label->pos());
    pos_anim->setEndValue(QPoint(copied_label->x(), copied_label->y() - 50));
    pos_anim->setEasingCurve(QEasingCurve::OutCubic);

    QPropertyAnimation* opacity_anim = new QPropertyAnimation(opacity_effect, "opacity", this);
    opacity_anim->setDuration(1200);
    opacity_anim->setStartValue(1.0);
    opacity_anim->setEndValue(0.0);
    opacity_anim->setEasingCurve(QEasingCurve::InQuad);

    m_animGroup = new QParallelAnimationGroup(this);
    m_animGroup->addAnimation(pos_anim);
    m_animGroup->addAnimation(opacity_anim);

    connect(m_animGroup, &QParallelAnimationGroup::finished, copied_label, &QLabel::deleteLater);
    connect(m_animGroup, &QParallelAnimationGroup::finished, opacity_effect, &QGraphicsOpacityEffect::deleteLater);

    m_animGroup->start(QAbstractAnimation::DeleteWhenStopped);
}


void ColorMixerApp::updateColors() {
    double total_r = 0, total_g = 0, total_b = 0, total_weight = 0;

    for (int i = 0; i < m_sliders.size(); ++i) {
        double slider_value = m_sliders[i]->value() / 100.0;
        const QColor& base_color = m_colorData[i].color;

        int r = static_cast<int>(base_color.red() * slider_value);
        int g = static_cast<int>(base_color.green() * slider_value);
        int b = static_cast<int>(base_color.blue() * slider_value);
        QColor scaled_color(r, g, b);
        m_hexLabels[i]->setText(scaled_color.name().toUpper());

        total_r += base_color.red() * slider_value;
        total_g += base_color.green() * slider_value;
        total_b += base_color.blue() * slider_value;
        total_weight += slider_value;
    }

    int final_r, final_g, final_b;
    if (total_weight > 0) {
        final_r = static_cast<int>(total_r / total_weight);
        final_g = static_cast<int>(total_g / total_weight);
        final_b = static_cast<int>(total_b / total_weight);
    } else {
        final_r = 211; final_g = 211; final_b = 211;
    }
    
    QColor final_color(final_r, final_g, final_b);

    QPalette pal = palette();
    pal.setColor(QPalette::Window, final_color);
    setPalette(pal);
    
    m_mixedHexLabel->setText(final_color.name().toUpper());
}


void ColorMixerApp::showAboutDialog() {
    QDialog dialog(this);
    dialog.setWindowTitle("About");
    dialog.setFixedSize(400, 200);

    QVBoxLayout* layout = new QVBoxLayout(&dialog);
    
    QLabel* about_label = new QLabel("This is a Color Mixer App\nCreated by Ironlim_666\nCopyright © 2025 IronLim. All Rights Reserved.", &dialog);
    about_label->setAlignment(Qt::AlignCenter);
    
    QPushButton* close_button = new QPushButton("Close", &dialog);
    connect(close_button, &QPushButton::clicked, &dialog, &QDialog::close);
    
    layout->addWidget(about_label);
    layout->addWidget(close_button);
    
    dialog.setLayout(layout);
    dialog.exec();
}

void ColorMixerApp::openInstagram() {
    QDesktopServices::openUrl(QUrl("https://www.instagram.com/ironlim_666/"));
}