#include <QDialogButtonBox>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include <rgl_icon.h>

#include "application.h"
#include "open_model_dialog.h"
#include "session.h"
#include "solver_manager.h"

OpenModelDialog::OpenModelDialog(const QString &fileName, bool replaceEnabled, QWidget *parent)
    : QDialog(parent)
    , response(Cancel)
{
    QIcon cancelIcon = RIcon::fromFile(":/icons/action/pixmaps/range-cancel.svg");
    QIcon replaceIcon = RIcon::fromFile(":/icons/file/pixmaps/range-model_open.svg");
    QIcon addIcon = RIcon::fromFile(":/icons/file/pixmaps/range-model_new.svg");

    this->setWindowTitle(tr("Open model"));

    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->setSizeConstraint(QLayout::SetFixedSize);
    this->setLayout(mainLayout);

    QHBoxLayout *messageLayout = new QHBoxLayout;
    mainLayout->addLayout(messageLayout);

    QLabel *iconLabel = new QLabel;
    iconLabel->setPixmap(QIcon::fromTheme(QIcon::ThemeIcon::DialogQuestion).pixmap(64));
    messageLayout->addWidget(iconLabel);

    QString text = tr("The session already contains models. Do you want to replace them with <b>%1</b>, or add it to them?")
                   .arg(QFileInfo(fileName).fileName().toHtmlEscaped())
                 + "<br/><br/>";
    if (replaceEnabled)
    {
        text += tr("Replaced models are closed and their unsaved changes are lost.");
    }
    else
    {
        text += tr("Models can not be replaced while the solver is running.");
    }

    QLabel *textLabel = new QLabel(text);
    textLabel->setTextFormat(Qt::RichText);
    textLabel->setWordWrap(true);
    textLabel->setMinimumWidth(350);
    messageLayout->addWidget(textLabel);

    QDialogButtonBox *buttonBox = new QDialogButtonBox;
    mainLayout->addWidget(buttonBox);

    QPushButton *cancelButton = new QPushButton(cancelIcon, tr("Cancel"));
    buttonBox->addButton(cancelButton,QDialogButtonBox::RejectRole);

    QPushButton *replaceButton = new QPushButton(replaceIcon, tr("Replace"));
    replaceButton->setObjectName("replaceButton");
    replaceButton->setEnabled(replaceEnabled);
    buttonBox->addButton(replaceButton,QDialogButtonBox::AcceptRole);

    // Nothing is lost by adding, therefore it is the default.
    QPushButton *addButton = new QPushButton(addIcon, tr("Add"));
    addButton->setObjectName("addButton");
    buttonBox->addButton(addButton,QDialogButtonBox::AcceptRole);
    addButton->setDefault(true);
    addButton->setFocus();

    QObject::connect(replaceButton,&QPushButton::clicked,this,[this](){ this->response = Replace; });
    QObject::connect(addButton,&QPushButton::clicked,this,[this](){ this->response = Add; });
    QObject::connect(replaceButton,&QPushButton::clicked,this,&QDialog::accept);
    QObject::connect(addButton,&QPushButton::clicked,this,&QDialog::accept);
    QObject::connect(buttonBox,&QDialogButtonBox::rejected,this,&QDialog::reject);
}

OpenModelDialog::Response OpenModelDialog::ask()
{
    this->response = Cancel;
    return (this->exec() == QDialog::Accepted) ? this->response : Cancel;
}

OpenModelDialog::Response OpenModelDialog::askIfNeeded(const QString &fileName, QWidget *parent)
{
    if (Application::instance()->getSession()->getNModels() == 0)
    {
        return Add;
    }
    // Results of a running solver are not loaded if its model is closed.
    const bool solverActive = (SolverManager::getInstance().getNRunning() + SolverManager::getInstance().getNWaiting() > 0);
    return OpenModelDialog(fileName,!solverActive,parent).ask();
}
