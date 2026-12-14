#include <QPaintEvent>
#include <QStyleOptionTab>
#include <QStylePainter>

#include "highlight_tab_bar.h"

HighlightTabBar::HighlightTabBar(QWidget *parent)
    : QTabBar(parent)
{
}

void HighlightTabBar::setTabHighlight(int index, const QColor &foreground, const QColor &background)
{
    if (background.isValid())
    {
        this->highlights.insert(index,{foreground,background});
    }
    else if (!this->highlights.remove(index))
    {
        return;
    }
    this->update();
}

void HighlightTabBar::paintEvent(QPaintEvent *event)
{
    this->QTabBar::paintEvent(event);

    if (this->highlights.isEmpty())
    {
        return;
    }

    // Highlighted tabs are drawn again by the style over the tabs it has already drawn,
    // only with background and text colors changed, so their shape and size stay the same.
    QStylePainter painter(this);
    for (auto iter = this->highlights.cbegin(); iter != this->highlights.cend(); ++iter)
    {
        const int index = iter.key();
        if (index < 0 || index >= this->count() || index == this->currentIndex())
        {
            continue;
        }

        QStyleOptionTab option;
        this->initStyleOption(&option,index);
        if (!option.rect.intersects(event->rect()))
        {
            continue;
        }

        option.palette.setColor(QPalette::Button,iter.value().background);
        option.palette.setColor(QPalette::Window,iter.value().background);
        option.palette.setColor(QPalette::WindowText,iter.value().foreground);
        option.palette.setColor(QPalette::ButtonText,iter.value().foreground);
        painter.drawControl(QStyle::CE_TabBarTab,option);
    }
}
