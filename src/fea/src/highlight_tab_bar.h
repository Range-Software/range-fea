#ifndef HIGHLIGHT_TAB_BAR_H
#define HIGHLIGHT_TAB_BAR_H

#include <QColor>
#include <QMap>
#include <QTabBar>

//! Tab bar able to fill background of individual tabs with a color.
class HighlightTabBar : public QTabBar
{

    protected:

        struct Highlight
        {
            QColor foreground;
            QColor background;
        };

        //! Highlighted tabs.
        QMap<int,Highlight> highlights;

    public:

        //! Constructor.
        explicit HighlightTabBar(QWidget *parent = nullptr);

        //! Draw tab with background and text color changed, the current tab is not highlighted.
        //! Invalid background color removes highlight.
        void setTabHighlight(int index, const QColor &foreground, const QColor &background);

    protected:

        //! Paint event.
        void paintEvent(QPaintEvent *event) override;

};

#endif // HIGHLIGHT_TAB_BAR_H
