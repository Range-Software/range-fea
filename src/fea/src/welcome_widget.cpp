#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QToolButton>
#include <QVBoxLayout>

#include <rbl_utils.h>

#include "action.h"
#include "action_list.h"
#include "welcome_widget.h"

WelcomeWidget::WelcomeWidget(ActionList *actionList, QWidget *parent)
    : QWidget(parent)
{
    const int logoSize = 128;

    QLabel *logoLabel = new QLabel;
    logoLabel->setAlignment(Qt::AlignCenter);
    logoLabel->setPixmap(QIcon(":/icons/logos/pixmaps/range-fea.svg").pixmap(logoSize,logoSize));

    QLabel *nameLabel = new QLabel(RVendor::name());
    nameLabel->setAlignment(Qt::AlignCenter);
    QFont nameFont(nameLabel->font());
    nameFont.setPointSizeF(nameFont.pointSizeF() * 2.0);
    nameFont.setBold(true);
    nameLabel->setFont(nameFont);

    QLabel *descriptionLabel = new QLabel(tr("Finite Element Analysis") + " " + RVendor::version().toString());
    descriptionLabel->setAlignment(Qt::AlignCenter);
    descriptionLabel->setForegroundRole(QPalette::PlaceholderText);

    QHBoxLayout *buttonsLayout = new QHBoxLayout;
    buttonsLayout->setSpacing(12);
    buttonsLayout->addStretch(1);
    for (Action::Type actionType : {Action::ACTION_MODEL_NEW, Action::ACTION_MODEL_OPEN, Action::ACTION_APPLICATION_HELP})
    {
        QToolButton *button = new QToolButton;
        button->setDefaultAction(actionList->getAction(actionType));
        button->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        button->setIconSize(QSize(48,48));
        button->setMinimumWidth(110);
        button->setAutoRaise(true);
        button->setCursor(Qt::PointingHandCursor);
        buttonsLayout->addWidget(button);
    }
    buttonsLayout->addStretch(1);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addStretch(1);
    layout->addWidget(logoLabel);
    layout->addSpacing(8);
    layout->addWidget(nameLabel);
    layout->addWidget(descriptionLabel);
    layout->addSpacing(24);
    layout->addLayout(buttonsLayout);
    layout->addStretch(1);
}
