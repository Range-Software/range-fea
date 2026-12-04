#ifndef WELCOME_WIDGET_H
#define WELCOME_WIDGET_H

#include <QWidget>

class ActionList;

//! Shown in the model area while no model is open.
class WelcomeWidget : public QWidget
{

    Q_OBJECT

    public:

        //! Constructor.
        explicit WelcomeWidget(ActionList *actionList, QWidget *parent = nullptr);

};

#endif // WELCOME_WIDGET_H
